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
void car_err_fun(double *nom_x, double *delta_x, double *out_8771012009790102278);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_4425424483341798724);
void car_H_mod_fun(double *state, double *out_4018088525938434467);
void car_f_fun(double *state, double dt, double *out_4434661283431265915);
void car_F_fun(double *state, double dt, double *out_3630889080873556042);
void car_h_25(double *state, double *unused, double *out_3576888799984469873);
void car_H_25(double *state, double *unused, double *out_5235467321858879912);
void car_h_24(double *state, double *unused, double *out_5064427576282377779);
void car_H_24(double *state, double *unused, double *out_3062817722853380346);
void car_h_30(double *state, double *unused, double *out_3301694737699963984);
void car_H_30(double *state, double *unused, double *out_6294586410359054949);
void car_h_26(double *state, double *unused, double *out_3097346779713885162);
void car_H_26(double *state, double *unused, double *out_1493964002984823688);
void car_h_27(double *state, double *unused, double *out_4520398652886132308);
void car_H_27(double *state, double *unused, double *out_8469349722159479860);
void car_h_29(double *state, double *unused, double *out_1843195325415683553);
void car_H_29(double *state, double *unused, double *out_8264031624680520723);
void car_h_28(double *state, double *unused, double *out_6923582717030353529);
void car_H_28(double *state, double *unused, double *out_3181632607610990149);
void car_h_31(double *state, double *unused, double *out_5062988676734072011);
void car_H_31(double *state, double *unused, double *out_5266113283735840340);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}