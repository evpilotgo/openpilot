#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_3290974577681992244);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_6438250906168994600);
void pose_H_mod_fun(double *state, double *out_8200593711862495972);
void pose_f_fun(double *state, double dt, double *out_8267097320133083761);
void pose_F_fun(double *state, double dt, double *out_7400122468993955752);
void pose_h_4(double *state, double *unused, double *out_3314132450461943687);
void pose_H_4(double *state, double *unused, double *out_4926371633071546719);
void pose_h_10(double *state, double *unused, double *out_1356980150504861038);
void pose_H_10(double *state, double *unused, double *out_2379335625788386419);
void pose_h_13(double *state, double *unused, double *out_9046221915928507363);
void pose_H_13(double *state, double *unused, double *out_5909741232321303968);
void pose_h_14(double *state, double *unused, double *out_8049180129587821240);
void pose_H_14(double *state, double *unused, double *out_8889612489411031248);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}