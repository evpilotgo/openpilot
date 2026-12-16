#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_1963574870199243998);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_2545170934396116245);
void pose_H_mod_fun(double *state, double *out_5600875184942003283);
void pose_f_fun(double *state, double dt, double *out_7903864425850275230);
void pose_F_fun(double *state, double dt, double *out_167663056026311819);
void pose_h_4(double *state, double *unused, double *out_4564608297381198939);
void pose_H_4(double *state, double *unused, double *out_2400465283840533259);
void pose_h_10(double *state, double *unused, double *out_6876047836504073704);
void pose_H_10(double *state, double *unused, double *out_5460145180307113484);
void pose_h_13(double *state, double *unused, double *out_8548667666729308967);
void pose_H_13(double *state, double *unused, double *out_8435647581552317428);
void pose_h_14(double *state, double *unused, double *out_9059715222311638935);
void pose_H_14(double *state, double *unused, double *out_6363706140180017788);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}