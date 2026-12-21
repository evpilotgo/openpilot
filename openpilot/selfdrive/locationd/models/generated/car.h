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
void car_err_fun(double *nom_x, double *delta_x, double *out_4805718863805464091);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_4089331821464003557);
void car_H_mod_fun(double *state, double *out_6746387580596489155);
void car_f_fun(double *state, double dt, double *out_4121246591274272363);
void car_F_fun(double *state, double dt, double *out_8477453807723335442);
void car_h_25(double *state, double *unused, double *out_3452602576330680602);
void car_H_25(double *state, double *unused, double *out_2446800645315748082);
void car_h_24(double *state, double *unused, double *out_1055310877598272665);
void car_H_24(double *state, double *unused, double *out_4619450244321247648);
void car_h_30(double *state, double *unused, double *out_2626950470542837746);
void car_H_30(double *state, double *unused, double *out_71532313191500545);
void car_h_26(double *state, double *unused, double *out_2374722797118007899);
void car_H_26(double *state, double *unused, double *out_857725324445052519);
void car_h_27(double *state, double *unused, double *out_4055918461007158119);
void car_H_27(double *state, double *unused, double *out_2295126384375443762);
void car_h_29(double *state, double *unused, double *out_7693367989261180469);
void car_H_29(double *state, double *unused, double *out_581763657505892729);
void car_h_28(double *state, double *unused, double *out_9057591728668003764);
void car_H_28(double *state, double *unused, double *out_4500635359563637845);
void car_h_31(double *state, double *unused, double *out_409080900097821050);
void car_H_31(double *state, double *unused, double *out_2416154683438787654);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}