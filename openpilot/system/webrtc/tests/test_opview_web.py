import functools
import io
import json
import os
import threading
import time
import urllib.error
import urllib.request
import zipfile
from http.server import SimpleHTTPRequestHandler, ThreadingHTTPServer

import pytest

from openpilot.system.webrtc import opview_web


def _zip(files: dict[str, str]) -> bytes:
  buf = io.BytesIO()
  with zipfile.ZipFile(buf, "w") as z:
    for name, text in files.items():
      z.writestr(name, text)
  return buf.getvalue()


@pytest.fixture
def served(tmp_path):
  """a local web server for downloads: put files in the returned folder, fetch them at the returned url"""
  folder = tmp_path / "srv"
  folder.mkdir()
  server = ThreadingHTTPServer(("127.0.0.1", 0), functools.partial(SimpleHTTPRequestHandler, directory=str(folder)))
  threading.Thread(target=server.serve_forever, daemon=True).start()
  yield folder, f"http://127.0.0.1:{server.server_address[1]}"
  server.shutdown()


def test_installs_and_replaces_the_app(tmp_path, served):
  folder, url = served
  web_dir = str(tmp_path / "opview-web")
  assert opview_web.installed_version(web_dir) is None

  (folder / "a.zip").write_bytes(_zip({"index.html": "one", "version.json": json.dumps({"version": "0.2.2"})}))
  opview_web.install(f"{url}/a.zip", web_dir)
  assert opview_web.installed_version(web_dir) == "0.2.2"

  (folder / "b.zip").write_bytes(_zip({"index.html": "two", "assets/x.txt": "x"}))
  opview_web.install(f"{url}/b.zip", web_dir)
  assert opview_web.installed_version(web_dir) == ""  # an app without a version.json
  assert open(os.path.join(web_dir, "web", "index.html")).read() == "two"
  assert not os.path.exists(os.path.join(web_dir, "web", "version.json"))  # nothing left from the old app
  assert sorted(os.listdir(web_dir)) == ["web"]


@pytest.mark.parametrize("files", [{"../evil.html": "x", "index.html": "y"}, {"readme.txt": "no app here"}])
def test_a_bad_zip_leaves_the_installed_app(tmp_path, served, files):
  folder, url = served
  web_dir = str(tmp_path / "opview-web")
  (folder / "good.zip").write_bytes(_zip({"index.html": "good"}))
  opview_web.install(f"{url}/good.zip", web_dir)

  (folder / "bad.zip").write_bytes(_zip(files))
  with pytest.raises(ValueError):
    opview_web.install(f"{url}/bad.zip", web_dir)
  assert open(os.path.join(web_dir, "web", "index.html")).read() == "good"
  assert not (tmp_path / "evil.html").exists()


def test_finds_the_web_app_in_a_release(served):
  folder, url = served
  (folder / "release.json").write_text(json.dumps({"tag_name": "v0.2.3", "assets": [
    {"name": "RiView-0.2.3.apk", "browser_download_url": "https://example.com/app.apk"},
    {"name": "RiView-web-0.2.3.zip", "browser_download_url": "https://example.com/web.zip"},
  ]}))
  assert opview_web.latest_release(f"{url}/release.json") == ("v0.2.3", "https://example.com/web.zip")

  (folder / "apk-only.json").write_text(json.dumps({"tag_name": "v0.2.2", "assets": [{"name": "RiView-0.2.2.apk"}]}))
  with pytest.raises(ValueError):
    opview_web.latest_release(f"{url}/apk-only.json")


def test_serves_the_app_or_says_it_is_missing(tmp_path):
  root = tmp_path / "web"
  root.mkdir()
  server = ThreadingHTTPServer(("127.0.0.1", 0), functools.partial(opview_web.Handler, directory=str(root)))
  threading.Thread(target=server.serve_forever, daemon=True).start()
  base = f"http://127.0.0.1:{server.server_address[1]}"
  try:
    with urllib.request.urlopen(f"{base}/") as resp:
      assert b"isn't on this comma yet" in resp.read()

    (root / "index.html").write_text("riview")
    with urllib.request.urlopen(f"{base}/") as resp:
      assert resp.read() == b"riview"
      assert resp.headers["Cache-Control"] == "no-cache"

    with pytest.raises(urllib.error.HTTPError) as e:
      urllib.request.urlopen(urllib.request.Request(f"{base}/other", data=b"{}"))
    assert e.value.code == 404
  finally:
    server.shutdown()


def test_app_url():
  assert opview_web.app_url("192.168.1.20") == "http://192.168.1.20:5050"


def test_installer_reports_how_the_download_went(tmp_path, served, monkeypatch):
  folder, url = served
  (folder / "web.zip").write_bytes(_zip({"index.html": "app"}))
  monkeypatch.setattr(opview_web, "latest_release", lambda: ("v0.2.3", f"{url}/web.zip"))
  installer = opview_web.Installer(str(tmp_path / "opview-web"))
  installer.start()
  while installer.busy:
    time.sleep(0.01)
  assert installer.status == "Downloaded RiView v0.2.3"

  monkeypatch.setattr(opview_web, "latest_release", lambda: (_ for _ in ()).throw(ValueError("no web app in the release")))
  installer.start()
  while installer.busy:
    time.sleep(0.01)
  assert installer.status == "Download failed: no web app in the release"
