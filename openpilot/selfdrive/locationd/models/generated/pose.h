#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_7726226485518722167);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_5961834738447191298);
void pose_H_mod_fun(double *state, double *out_2124898882480126220);
void pose_f_fun(double *state, double dt, double *out_236500621058746976);
void pose_F_fun(double *state, double dt, double *out_6446214207559353645);
void pose_h_4(double *state, double *unused, double *out_4982881910982811474);
void pose_H_4(double *state, double *unused, double *out_3027619502558954515);
void pose_h_10(double *state, double *unused, double *out_1615753588813983655);
void pose_H_10(double *state, double *unused, double *out_4159333537290713790);
void pose_h_13(double *state, double *unused, double *out_8248403222222140695);
void pose_H_13(double *state, double *unused, double *out_6239893327891287316);
void pose_h_14(double *state, double *unused, double *out_5567704548513585308);
void pose_H_14(double *state, double *unused, double *out_6990860358898439044);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}