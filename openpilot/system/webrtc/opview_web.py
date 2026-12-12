"""RiView on a phone: the RiView web app served from the comma, and its download.

Browsers block a page from calling webrtcd on another origin, so this serves the app and proxies /stream to webrtcd from one
origin. It runs whenever opview streaming is on, so the app opens offroad too (it waits for the drive to connect). The app's
files come from RiView's latest GitHub release: Developer settings call install_latest() and show a QR code of app_url().
Standard library only.
"""
import functools
import json
import os
import shutil
import socket
import tempfile
import threading
import urllib.error
import urllib.request
import zipfile
from http.server import SimpleHTTPRequestHandler, ThreadingHTTPServer

PORT = 5050
WEBRTCD = "http://127.0.0.1:5001/stream"
RELEASES = "https://api.github.com/repos/gerrylum/RiView/releases/latest"
ASSET_PREFIX = "RiView-web-"
WEB_DIR = "/data/opview-web" if os.path.isdir("/data") else os.path.expanduser("~/.comma/opview-web")

NOT_INSTALLED = ("<!doctype html><meta name=viewport content='width=device-width'><title>RiView</title>" +
                 "<body style='font:17px -apple-system,sans-serif;background:#0e0f10;color:#fff;padding:24px'>" +
                 "<h2>RiView isn't on this comma yet</h2><p>On the comma: Settings &rsaquo; Developer &rsaquo; RiView on your phone " +
                 "&rsaquo; Download. Then reload this page.</p>").encode()


def web_root(web_dir: str = WEB_DIR) -> str:
  return os.path.join(web_dir, "web")


def installed_version(web_dir: str = WEB_DIR) -> str | None:
  """the downloaded app's version, '' if it has none, None if there's no app"""
  root = web_root(web_dir)
  if not os.path.isfile(os.path.join(root, "index.html")):
    return None
  try:
    with open(os.path.join(root, "version.json")) as f:
      return str(json.load(f).get("version", ""))
  except (OSError, ValueError, AttributeError):
    return ""


def latest_release(url: str = RELEASES, timeout: float = 10) -> tuple[str, str]:
  """(tag, download url) of the web app in RiView's latest release; ValueError if that release has none"""
  req = urllib.request.Request(url, headers={"Accept": "application/vnd.github+json"})
  with urllib.request.urlopen(req, timeout=timeout) as resp:
    release = json.load(resp)
  for asset in release.get("assets", []):
    name = asset.get("name", "")
    if name.startswith(ASSET_PREFIX) and name.endswith(".zip"):
      return release.get("tag_name", ""), asset["browser_download_url"]
  raise ValueError(f"release {release.get('tag_name', '?')} has no {ASSET_PREFIX}*.zip")


def install(zip_url: str, web_dir: str = WEB_DIR, timeout: float = 120) -> None:
  """download the app's zip and swap it in whole: a failed download leaves the installed app as it was"""
  os.makedirs(web_dir, exist_ok=True)
  new, old, root = os.path.join(web_dir, "web.new"), os.path.join(web_dir, "web.old"), web_root(web_dir)
  shutil.rmtree(new, ignore_errors=True)
  with tempfile.TemporaryFile(dir=web_dir) as tmp:
    with urllib.request.urlopen(zip_url, timeout=timeout) as resp:
      shutil.copyfileobj(resp, tmp)
    with zipfile.ZipFile(tmp) as z:
      for name in z.namelist():
        # a name like ../../etc would land outside the app's folder
        if not os.path.realpath(os.path.join(new, name)).startswith(os.path.realpath(new) + os.sep):
          raise ValueError(f"unsafe path in the zip: {name}")
      z.extractall(new)
  if not os.path.isfile(os.path.join(new, "index.html")):
    shutil.rmtree(new, ignore_errors=True)
    raise ValueError("the zip has no index.html")
  shutil.rmtree(old, ignore_errors=True)
  if os.path.isdir(root):
    os.rename(root, old)
  os.rename(new, root)
  shutil.rmtree(old, ignore_errors=True)


def install_latest(web_dir: str = WEB_DIR) -> str:
  """download RiView's latest web app; returns its release tag"""
  tag, url = latest_release()
  install(url, web_dir)
  return tag


class Installer:
  """install_latest() in the background, for a settings screen: [status] is what to show while it runs and after"""
  def __init__(self, web_dir: str = WEB_DIR):
    self.web_dir = web_dir
    self.busy = False
    self.status = ""

  def start(self) -> None:
    if self.busy:
      return
    self.busy, self.status = True, "Downloading RiView..."
    threading.Thread(target=self._run, daemon=True).start()

  def _run(self) -> None:
    try:
      self.status = f"Downloaded RiView {install_latest(self.web_dir)}"
    except Exception as e:  # shown on the comma's screen: no internet, no release, a bad zip
      self.status = f"Download failed: {e}"
    finally:
      self.busy = False


def local_ip() -> str | None:
  """the comma's address on its network (Wi-Fi or a phone's hotspot), None if it has none"""
  try:
    with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as s:
      s.connect(("8.8.8.8", 80))  # UDP: picks the route, sends nothing
      return s.getsockname()[0]
  except OSError:
    return None


def app_url(ip: str | None = None) -> str | None:
  ip = ip or local_ip()
  return f"http://{ip}:{PORT}" if ip else None


class Handler(SimpleHTTPRequestHandler):
  def end_headers(self):
    # check for a new app on every launch (an unchanged file is a quick 304): without this, Safari keeps an old app for hours
    self.send_header("Cache-Control", "no-cache")
    super().end_headers()

  def do_GET(self):
    if not os.path.isfile(os.path.join(self.directory, "index.html")):
      self.send_response(200)
      self.send_header("Content-Type", "text/html; charset=utf-8")
      self.send_header("Content-Length", str(len(NOT_INSTALLED)))
      self.end_headers()
      self.wfile.write(NOT_INSTALLED)
      return
    super().do_GET()

  def do_POST(self):
    if self.path != "/stream":
      self.send_error(404)
      return
    body = self.rfile.read(int(self.headers.get("Content-Length", 0)))
    req = urllib.request.Request(WEBRTCD, data=body, headers={"Content-Type": "application/json"})
    try:
      with urllib.request.urlopen(req, timeout=10) as resp:
        status, payload = resp.status, resp.read()
    except urllib.error.HTTPError as e:
      status, payload = e.code, e.read()
    except OSError as e:  # webrtcd not running: offroad
      status, payload = 502, f"webrtcd unreachable: {e}".encode()
    self.send_response(status)
    self.send_header("Content-Type", "application/json")
    self.send_header("Content-Length", str(len(payload)))
    self.end_headers()
    self.wfile.write(payload)

  def log_message(self, *args):
    pass  # one line per file request; nobody reads it


def main():
  os.makedirs(web_root(), exist_ok=True)
  server = ThreadingHTTPServer(("0.0.0.0", PORT), functools.partial(Handler, directory=web_root()))
  server.serve_forever()


if __name__ == "__main__":
  main()
