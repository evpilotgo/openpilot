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
void car_err_fun(double *nom_x, double *delta_x, double *out_9184165909452991106);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_3757917213354497746);
void car_H_mod_fun(double *state, double *out_3132935917901038089);
void car_f_fun(double *state, double dt, double *out_4224063205833996827);
void car_F_fun(double *state, double dt, double *out_7191440982869996409);
void car_h_25(double *state, double *unused, double *out_3403093812559750494);
void car_H_25(double *state, double *unused, double *out_1770755907283626751);
void car_h_24(double *state, double *unused, double *out_8969594753602107920);
void car_H_24(double *state, double *unused, double *out_6609924627098509275);
void car_h_30(double *state, double *unused, double *out_8272815034799450186);
void car_H_30(double *state, double *unused, double *out_4289088865790875378);
void car_h_26(double *state, double *unused, double *out_3271141767138604541);
void car_H_26(double *state, double *unused, double *out_1970747411590429473);
void car_h_27(double *state, double *unused, double *out_4346603665461412929);
void car_H_27(double *state, double *unused, double *out_2114325553990450467);
void car_h_29(double *state, double *unused, double *out_709154137207390579);
void car_H_29(double *state, double *unused, double *out_4799320210105267562);
void car_h_28(double *state, double *unused, double *out_655069602199432716);
void car_H_28(double *state, double *unused, double *out_283078806964263012);
void car_h_31(double *state, double *unused, double *out_5236783664158791390);
void car_H_31(double *state, double *unused, double *out_2596955513823780949);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}