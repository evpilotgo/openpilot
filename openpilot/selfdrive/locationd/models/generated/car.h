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
void car_err_fun(double *nom_x, double *delta_x, double *out_4898126841922314775);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_4026731541656110854);
void car_H_mod_fun(double *state, double *out_3061418501392442892);
void car_f_fun(double *state, double dt, double *out_9219617792685373805);
void car_F_fun(double *state, double dt, double *out_6979076731736378042);
void car_h_25(double *state, double *unused, double *out_4643813510307842301);
void car_H_25(double *state, double *unused, double *out_7833961841481955187);
void car_h_24(double *state, double *unused, double *out_3681945211809361342);
void car_H_24(double *state, double *unused, double *out_8304419323525293911);
void car_h_30(double *state, double *unused, double *out_4801000178658971446);
void car_H_30(double *state, double *unused, double *out_7963300788625195257);
void car_h_26(double *state, double *unused, double *out_1764214127214638761);
void car_H_26(double *state, double *unused, double *out_6871278913353540205);
void car_h_27(double *state, double *unused, double *out_5587323363209504736);
void car_H_27(double *state, double *unused, double *out_8308679973283931448);
void car_h_29(double *state, double *unused, double *out_6989287821359961704);
void car_H_29(double *state, double *unused, double *out_7453069444310803073);
void car_h_28(double *state, double *unused, double *out_2262808615983621948);
void car_H_28(double *state, double *unused, double *out_1512918229344849841);
void car_h_31(double *state, double *unused, double *out_6844601518829308737);
void car_H_31(double *state, double *unused, double *out_7803315879604994759);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}