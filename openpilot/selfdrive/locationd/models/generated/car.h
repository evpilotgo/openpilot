#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_err_fun(double *nom_x, double *delta_x, double *out_8412691006969585958);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_5243707071376149002);
void car_H_mod_fun(double *state, double *out_6074462000004540938);
void car_f_fun(double *state, double dt, double *out_3283645755369338641);
void car_F_fun(double *state, double dt, double *out_5430520439792361920);
void car_h_25(double *state, double *unused, double *out_4228611539623184234);
void car_H_25(double *state, double *unused, double *out_1279631157076671829);
void car_h_24(double *state, double *unused, double *out_1943859227188300060);
void car_H_24(double *state, double *unused, double *out_7939047730563684562);
void car_h_30(double *state, double *unused, double *out_591162011369161884);
void car_H_30(double *state, double *unused, double *out_3248065173050936369);
void car_h_26(double *state, double *unused, double *out_3009907624437015910);
void car_H_26(double *state, double *unused, double *out_2461872161797384395);
void car_h_27(double *state, double *unused, double *out_7265397591067516919);
void car_H_27(double *state, double *unused, double *out_5422828484851361280);
void car_h_29(double *state, double *unused, double *out_6990203528783011030);
void car_H_29(double *state, double *unused, double *out_2737833828736544185);
void car_h_28(double *state, double *unused, double *out_2643211561611408605);
void car_H_28(double *state, double *unused, double *out_7820232845806074759);
void car_h_31(double *state, double *unused, double *out_6336859883332318197);
void car_H_31(double *state, double *unused, double *out_3088080264030735871);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}