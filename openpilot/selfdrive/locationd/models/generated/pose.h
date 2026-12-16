#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_7860836737506847387);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_1750645416775848842);
void pose_H_mod_fun(double *state, double *out_4813133001218466311);
void pose_f_fun(double *state, double dt, double *out_8237992611002640968);
void pose_F_fun(double *state, double dt, double *out_1786857435396678198);
void pose_h_4(double *state, double *unused, double *out_7030652480349736891);
void pose_H_4(double *state, double *unused, double *out_2115389678472254495);
void pose_h_10(double *state, double *unused, double *out_3859337295269942464);
void pose_H_10(double *state, double *unused, double *out_8316798681515176411);
void pose_h_13(double *state, double *unused, double *out_3408171329779222571);
void pose_H_13(double *state, double *unused, double *out_5327663503804587296);
void pose_h_14(double *state, double *unused, double *out_3117184806136148451);
void pose_H_14(double *state, double *unused, double *out_967398753823117801);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}