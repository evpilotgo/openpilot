#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_6397418813047381617);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_766636689638972749);
void pose_H_mod_fun(double *state, double *out_3095396806067235660);
void pose_f_fun(double *state, double dt, double *out_4819082018847461076);
void pose_F_fun(double *state, double dt, double *out_2551043500201602029);
void pose_h_4(double *state, double *unused, double *out_2847846743372523084);
void pose_H_4(double *state, double *unused, double *out_8943478612819194381);
void pose_h_10(double *state, double *unused, double *out_2749775090552806505);
void pose_H_10(double *state, double *unused, double *out_6627199252122755395);
void pose_h_13(double *state, double *unused, double *out_918720707509204595);
void pose_H_13(double *state, double *unused, double *out_5731204787486861580);
void pose_h_14(double *state, double *unused, double *out_428470918586592655);
void pose_H_14(double *state, double *unused, double *out_4980237756479709852);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}