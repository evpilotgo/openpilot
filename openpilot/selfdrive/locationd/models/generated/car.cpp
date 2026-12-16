#include "car.h"

namespace {
#define DIM 9
#define EDIM 9
#define MEDIM 9
typedef void (*Hfun)(double *, double *, double *);

double rotational_inertia;

void set_rotational_inertia(double x){ rotational_inertia = x;}

double center_to_front;

void set_center_to_front(double x){ center_to_front = x;}

double center_to_rear;

void set_center_to_rear(double x){ center_to_rear = x;}

double stiffness_front;

void set_stiffness_front(double x){ stiffness_front = x;}

double stiffness_rear;

void set_stiffness_rear(double x){ stiffness_rear = x;}
const static double MAHA_THRESH_25 = 3.8414588206941227;
const static double MAHA_THRESH_24 = 5.991464547107981;
const static double MAHA_THRESH_30 = 3.8414588206941227;
const static double MAHA_THRESH_26 = 3.8414588206941227;
const static double MAHA_THRESH_27 = 3.8414588206941227;
const static double MAHA_THRESH_29 = 3.8414588206941227;
const static double MAHA_THRESH_28 = 3.8414588206941227;
const static double MAHA_THRESH_31 = 3.8414588206941227;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_8771012009790102278) {
   out_8771012009790102278[0] = delta_x[0] + nom_x[0];
   out_8771012009790102278[1] = delta_x[1] + nom_x[1];
   out_8771012009790102278[2] = delta_x[2] + nom_x[2];
   out_8771012009790102278[3] = delta_x[3] + nom_x[3];
   out_8771012009790102278[4] = delta_x[4] + nom_x[4];
   out_8771012009790102278[5] = delta_x[5] + nom_x[5];
   out_8771012009790102278[6] = delta_x[6] + nom_x[6];
   out_8771012009790102278[7] = delta_x[7] + nom_x[7];
   out_8771012009790102278[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_4425424483341798724) {
   out_4425424483341798724[0] = -nom_x[0] + true_x[0];
   out_4425424483341798724[1] = -nom_x[1] + true_x[1];
   out_4425424483341798724[2] = -nom_x[2] + true_x[2];
   out_4425424483341798724[3] = -nom_x[3] + true_x[3];
   out_4425424483341798724[4] = -nom_x[4] + true_x[4];
   out_4425424483341798724[5] = -nom_x[5] + true_x[5];
   out_4425424483341798724[6] = -nom_x[6] + true_x[6];
   out_4425424483341798724[7] = -nom_x[7] + true_x[7];
   out_4425424483341798724[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_4018088525938434467) {
   out_4018088525938434467[0] = 1.0;
   out_4018088525938434467[1] = 0.0;
   out_4018088525938434467[2] = 0.0;
   out_4018088525938434467[3] = 0.0;
   out_4018088525938434467[4] = 0.0;
   out_4018088525938434467[5] = 0.0;
   out_4018088525938434467[6] = 0.0;
   out_4018088525938434467[7] = 0.0;
   out_4018088525938434467[8] = 0.0;
   out_4018088525938434467[9] = 0.0;
   out_4018088525938434467[10] = 1.0;
   out_4018088525938434467[11] = 0.0;
   out_4018088525938434467[12] = 0.0;
   out_4018088525938434467[13] = 0.0;
   out_4018088525938434467[14] = 0.0;
   out_4018088525938434467[15] = 0.0;
   out_4018088525938434467[16] = 0.0;
   out_4018088525938434467[17] = 0.0;
   out_4018088525938434467[18] = 0.0;
   out_4018088525938434467[19] = 0.0;
   out_4018088525938434467[20] = 1.0;
   out_4018088525938434467[21] = 0.0;
   out_4018088525938434467[22] = 0.0;
   out_4018088525938434467[23] = 0.0;
   out_4018088525938434467[24] = 0.0;
   out_4018088525938434467[25] = 0.0;
   out_4018088525938434467[26] = 0.0;
   out_4018088525938434467[27] = 0.0;
   out_4018088525938434467[28] = 0.0;
   out_4018088525938434467[29] = 0.0;
   out_4018088525938434467[30] = 1.0;
   out_4018088525938434467[31] = 0.0;
   out_4018088525938434467[32] = 0.0;
   out_4018088525938434467[33] = 0.0;
   out_4018088525938434467[34] = 0.0;
   out_4018088525938434467[35] = 0.0;
   out_4018088525938434467[36] = 0.0;
   out_4018088525938434467[37] = 0.0;
   out_4018088525938434467[38] = 0.0;
   out_4018088525938434467[39] = 0.0;
   out_4018088525938434467[40] = 1.0;
   out_4018088525938434467[41] = 0.0;
   out_4018088525938434467[42] = 0.0;
   out_4018088525938434467[43] = 0.0;
   out_4018088525938434467[44] = 0.0;
   out_4018088525938434467[45] = 0.0;
   out_4018088525938434467[46] = 0.0;
   out_4018088525938434467[47] = 0.0;
   out_4018088525938434467[48] = 0.0;
   out_4018088525938434467[49] = 0.0;
   out_4018088525938434467[50] = 1.0;
   out_4018088525938434467[51] = 0.0;
   out_4018088525938434467[52] = 0.0;
   out_4018088525938434467[53] = 0.0;
   out_4018088525938434467[54] = 0.0;
   out_4018088525938434467[55] = 0.0;
   out_4018088525938434467[56] = 0.0;
   out_4018088525938434467[57] = 0.0;
   out_4018088525938434467[58] = 0.0;
   out_4018088525938434467[59] = 0.0;
   out_4018088525938434467[60] = 1.0;
   out_4018088525938434467[61] = 0.0;
   out_4018088525938434467[62] = 0.0;
   out_4018088525938434467[63] = 0.0;
   out_4018088525938434467[64] = 0.0;
   out_4018088525938434467[65] = 0.0;
   out_4018088525938434467[66] = 0.0;
   out_4018088525938434467[67] = 0.0;
   out_4018088525938434467[68] = 0.0;
   out_4018088525938434467[69] = 0.0;
   out_4018088525938434467[70] = 1.0;
   out_4018088525938434467[71] = 0.0;
   out_4018088525938434467[72] = 0.0;
   out_4018088525938434467[73] = 0.0;
   out_4018088525938434467[74] = 0.0;
   out_4018088525938434467[75] = 0.0;
   out_4018088525938434467[76] = 0.0;
   out_4018088525938434467[77] = 0.0;
   out_4018088525938434467[78] = 0.0;
   out_4018088525938434467[79] = 0.0;
   out_4018088525938434467[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_4434661283431265915) {
   out_4434661283431265915[0] = state[0];
   out_4434661283431265915[1] = state[1];
   out_4434661283431265915[2] = state[2];
   out_4434661283431265915[3] = state[3];
   out_4434661283431265915[4] = state[4];
   out_4434661283431265915[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_4434661283431265915[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_4434661283431265915[7] = state[7];
   out_4434661283431265915[8] = state[8];
}
void F_fun(double *state, double dt, double *out_3630889080873556042) {
   out_3630889080873556042[0] = 1;
   out_3630889080873556042[1] = 0;
   out_3630889080873556042[2] = 0;
   out_3630889080873556042[3] = 0;
   out_3630889080873556042[4] = 0;
   out_3630889080873556042[5] = 0;
   out_3630889080873556042[6] = 0;
   out_3630889080873556042[7] = 0;
   out_3630889080873556042[8] = 0;
   out_3630889080873556042[9] = 0;
   out_3630889080873556042[10] = 1;
   out_3630889080873556042[11] = 0;
   out_3630889080873556042[12] = 0;
   out_3630889080873556042[13] = 0;
   out_3630889080873556042[14] = 0;
   out_3630889080873556042[15] = 0;
   out_3630889080873556042[16] = 0;
   out_3630889080873556042[17] = 0;
   out_3630889080873556042[18] = 0;
   out_3630889080873556042[19] = 0;
   out_3630889080873556042[20] = 1;
   out_3630889080873556042[21] = 0;
   out_3630889080873556042[22] = 0;
   out_3630889080873556042[23] = 0;
   out_3630889080873556042[24] = 0;
   out_3630889080873556042[25] = 0;
   out_3630889080873556042[26] = 0;
   out_3630889080873556042[27] = 0;
   out_3630889080873556042[28] = 0;
   out_3630889080873556042[29] = 0;
   out_3630889080873556042[30] = 1;
   out_3630889080873556042[31] = 0;
   out_3630889080873556042[32] = 0;
   out_3630889080873556042[33] = 0;
   out_3630889080873556042[34] = 0;
   out_3630889080873556042[35] = 0;
   out_3630889080873556042[36] = 0;
   out_3630889080873556042[37] = 0;
   out_3630889080873556042[38] = 0;
   out_3630889080873556042[39] = 0;
   out_3630889080873556042[40] = 1;
   out_3630889080873556042[41] = 0;
   out_3630889080873556042[42] = 0;
   out_3630889080873556042[43] = 0;
   out_3630889080873556042[44] = 0;
   out_3630889080873556042[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_3630889080873556042[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_3630889080873556042[47] = -dt*stiffness_front*state[0]/state[1];
   out_3630889080873556042[48] = -dt*stiffness_front*state[0]/state[1];
   out_3630889080873556042[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_3630889080873556042[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_3630889080873556042[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_3630889080873556042[52] = dt*stiffness_front*state[0]/state[1];
   out_3630889080873556042[53] = -9.8100000000000005*dt;
   out_3630889080873556042[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_3630889080873556042[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_3630889080873556042[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_3630889080873556042[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_3630889080873556042[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_3630889080873556042[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_3630889080873556042[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_3630889080873556042[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_3630889080873556042[62] = 0;
   out_3630889080873556042[63] = 0;
   out_3630889080873556042[64] = 0;
   out_3630889080873556042[65] = 0;
   out_3630889080873556042[66] = 0;
   out_3630889080873556042[67] = 0;
   out_3630889080873556042[68] = 0;
   out_3630889080873556042[69] = 0;
   out_3630889080873556042[70] = 1;
   out_3630889080873556042[71] = 0;
   out_3630889080873556042[72] = 0;
   out_3630889080873556042[73] = 0;
   out_3630889080873556042[74] = 0;
   out_3630889080873556042[75] = 0;
   out_3630889080873556042[76] = 0;
   out_3630889080873556042[77] = 0;
   out_3630889080873556042[78] = 0;
   out_3630889080873556042[79] = 0;
   out_3630889080873556042[80] = 1;
}
void h_25(double *state, double *unused, double *out_3576888799984469873) {
   out_3576888799984469873[0] = state[6];
}
void H_25(double *state, double *unused, double *out_5235467321858879912) {
   out_5235467321858879912[0] = 0;
   out_5235467321858879912[1] = 0;
   out_5235467321858879912[2] = 0;
   out_5235467321858879912[3] = 0;
   out_5235467321858879912[4] = 0;
   out_5235467321858879912[5] = 0;
   out_5235467321858879912[6] = 1;
   out_5235467321858879912[7] = 0;
   out_5235467321858879912[8] = 0;
}
void h_24(double *state, double *unused, double *out_5064427576282377779) {
   out_5064427576282377779[0] = state[4];
   out_5064427576282377779[1] = state[5];
}
void H_24(double *state, double *unused, double *out_3062817722853380346) {
   out_3062817722853380346[0] = 0;
   out_3062817722853380346[1] = 0;
   out_3062817722853380346[2] = 0;
   out_3062817722853380346[3] = 0;
   out_3062817722853380346[4] = 1;
   out_3062817722853380346[5] = 0;
   out_3062817722853380346[6] = 0;
   out_3062817722853380346[7] = 0;
   out_3062817722853380346[8] = 0;
   out_3062817722853380346[9] = 0;
   out_3062817722853380346[10] = 0;
   out_3062817722853380346[11] = 0;
   out_3062817722853380346[12] = 0;
   out_3062817722853380346[13] = 0;
   out_3062817722853380346[14] = 1;
   out_3062817722853380346[15] = 0;
   out_3062817722853380346[16] = 0;
   out_3062817722853380346[17] = 0;
}
void h_30(double *state, double *unused, double *out_3301694737699963984) {
   out_3301694737699963984[0] = state[4];
}
void H_30(double *state, double *unused, double *out_6294586410359054949) {
   out_6294586410359054949[0] = 0;
   out_6294586410359054949[1] = 0;
   out_6294586410359054949[2] = 0;
   out_6294586410359054949[3] = 0;
   out_6294586410359054949[4] = 1;
   out_6294586410359054949[5] = 0;
   out_6294586410359054949[6] = 0;
   out_6294586410359054949[7] = 0;
   out_6294586410359054949[8] = 0;
}
void h_26(double *state, double *unused, double *out_3097346779713885162) {
   out_3097346779713885162[0] = state[7];
}
void H_26(double *state, double *unused, double *out_1493964002984823688) {
   out_1493964002984823688[0] = 0;
   out_1493964002984823688[1] = 0;
   out_1493964002984823688[2] = 0;
   out_1493964002984823688[3] = 0;
   out_1493964002984823688[4] = 0;
   out_1493964002984823688[5] = 0;
   out_1493964002984823688[6] = 0;
   out_1493964002984823688[7] = 1;
   out_1493964002984823688[8] = 0;
}
void h_27(double *state, double *unused, double *out_4520398652886132308) {
   out_4520398652886132308[0] = state[3];
}
void H_27(double *state, double *unused, double *out_8469349722159479860) {
   out_8469349722159479860[0] = 0;
   out_8469349722159479860[1] = 0;
   out_8469349722159479860[2] = 0;
   out_8469349722159479860[3] = 1;
   out_8469349722159479860[4] = 0;
   out_8469349722159479860[5] = 0;
   out_8469349722159479860[6] = 0;
   out_8469349722159479860[7] = 0;
   out_8469349722159479860[8] = 0;
}
void h_29(double *state, double *unused, double *out_1843195325415683553) {
   out_1843195325415683553[0] = state[1];
}
void H_29(double *state, double *unused, double *out_8264031624680520723) {
   out_8264031624680520723[0] = 0;
   out_8264031624680520723[1] = 1;
   out_8264031624680520723[2] = 0;
   out_8264031624680520723[3] = 0;
   out_8264031624680520723[4] = 0;
   out_8264031624680520723[5] = 0;
   out_8264031624680520723[6] = 0;
   out_8264031624680520723[7] = 0;
   out_8264031624680520723[8] = 0;
}
void h_28(double *state, double *unused, double *out_6923582717030353529) {
   out_6923582717030353529[0] = state[0];
}
void H_28(double *state, double *unused, double *out_3181632607610990149) {
   out_3181632607610990149[0] = 1;
   out_3181632607610990149[1] = 0;
   out_3181632607610990149[2] = 0;
   out_3181632607610990149[3] = 0;
   out_3181632607610990149[4] = 0;
   out_3181632607610990149[5] = 0;
   out_3181632607610990149[6] = 0;
   out_3181632607610990149[7] = 0;
   out_3181632607610990149[8] = 0;
}
void h_31(double *state, double *unused, double *out_5062988676734072011) {
   out_5062988676734072011[0] = state[8];
}
void H_31(double *state, double *unused, double *out_5266113283735840340) {
   out_5266113283735840340[0] = 0;
   out_5266113283735840340[1] = 0;
   out_5266113283735840340[2] = 0;
   out_5266113283735840340[3] = 0;
   out_5266113283735840340[4] = 0;
   out_5266113283735840340[5] = 0;
   out_5266113283735840340[6] = 0;
   out_5266113283735840340[7] = 0;
   out_5266113283735840340[8] = 1;
}
#include <eigen3/Eigen/Dense>
#include <iostream>

typedef Eigen::Matrix<double, DIM, DIM, Eigen::RowMajor> DDM;
typedef Eigen::Matrix<double, EDIM, EDIM, Eigen::RowMajor> EEM;
typedef Eigen::Matrix<double, DIM, EDIM, Eigen::RowMajor> DEM;

void predict(double *in_x, double *in_P, double *in_Q, double dt) {
  typedef Eigen::Matrix<double, MEDIM, MEDIM, Eigen::RowMajor> RRM;

  double nx[DIM] = {0};
  double in_F[EDIM*EDIM] = {0};

  // functions from sympy
  f_fun(in_x, dt, nx);
  F_fun(in_x, dt, in_F);


  EEM F(in_F);
  EEM P(in_P);
  EEM Q(in_Q);

  RRM F_main = F.topLeftCorner(MEDIM, MEDIM);
  P.topLeftCorner(MEDIM, MEDIM) = (F_main * P.topLeftCorner(MEDIM, MEDIM)) * F_main.transpose();
  P.topRightCorner(MEDIM, EDIM - MEDIM) = F_main * P.topRightCorner(MEDIM, EDIM - MEDIM);
  P.bottomLeftCorner(EDIM - MEDIM, MEDIM) = P.bottomLeftCorner(EDIM - MEDIM, MEDIM) * F_main.transpose();

  P = P + dt*Q;

  // copy out state
  memcpy(in_x, nx, DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
}

// note: extra_args dim only correct when null space projecting
// otherwise 1
template <int ZDIM, int EADIM, bool MAHA_TEST>
void update(double *in_x, double *in_P, Hfun h_fun, Hfun H_fun, Hfun Hea_fun, double *in_z, double *in_R, double *in_ea, double MAHA_THRESHOLD) {
  typedef Eigen::Matrix<double, ZDIM, ZDIM, Eigen::RowMajor> ZZM;
  typedef Eigen::Matrix<double, ZDIM, DIM, Eigen::RowMajor> ZDM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, EDIM, Eigen::RowMajor> XEM;
  //typedef Eigen::Matrix<double, EDIM, ZDIM, Eigen::RowMajor> EZM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, 1> X1M;
  typedef Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor> XXM;

  double in_hx[ZDIM] = {0};
  double in_H[ZDIM * DIM] = {0};
  double in_H_mod[EDIM * DIM] = {0};
  double delta_x[EDIM] = {0};
  double x_new[DIM] = {0};


  // state x, P
  Eigen::Matrix<double, ZDIM, 1> z(in_z);
  EEM P(in_P);
  ZZM pre_R(in_R);

  // functions from sympy
  h_fun(in_x, in_ea, in_hx);
  H_fun(in_x, in_ea, in_H);
  ZDM pre_H(in_H);

  // get y (y = z - hx)
  Eigen::Matrix<double, ZDIM, 1> pre_y(in_hx); pre_y = z - pre_y;
  X1M y; XXM H; XXM R;
  if (Hea_fun){
    typedef Eigen::Matrix<double, ZDIM, EADIM, Eigen::RowMajor> ZAM;
    double in_Hea[ZDIM * EADIM] = {0};
    Hea_fun(in_x, in_ea, in_Hea);
    ZAM Hea(in_Hea);
    XXM A = Hea.transpose().fullPivLu().kernel();


    y = A.transpose() * pre_y;
    H = A.transpose() * pre_H;
    R = A.transpose() * pre_R * A;
  } else {
    y = pre_y;
    H = pre_H;
    R = pre_R;
  }
  // get modified H
  H_mod_fun(in_x, in_H_mod);
  DEM H_mod(in_H_mod);
  XEM H_err = H * H_mod;

  // Do mahalobis distance test
  if (MAHA_TEST){
    XXM a = (H_err * P * H_err.transpose() + R).inverse();
    double maha_dist = y.transpose() * a * y;
    if (maha_dist > MAHA_THRESHOLD){
      R = 1.0e16 * R;
    }
  }

  // Outlier resilient weighting
  double weight = 1;//(1.5)/(1 + y.squaredNorm()/R.sum());

  // kalman gains and I_KH
  XXM S = ((H_err * P) * H_err.transpose()) + R/weight;
  XEM KT = S.fullPivLu().solve(H_err * P.transpose());
  //EZM K = KT.transpose(); TODO: WHY DOES THIS NOT COMPILE?
  //EZM K = S.fullPivLu().solve(H_err * P.transpose()).transpose();
  //std::cout << "Here is the matrix rot:\n" << K << std::endl;
  EEM I_KH = Eigen::Matrix<double, EDIM, EDIM>::Identity() - (KT.transpose() * H_err);

  // update state by injecting dx
  Eigen::Matrix<double, EDIM, 1> dx(delta_x);
  dx  = (KT.transpose() * y);
  memcpy(delta_x, dx.data(), EDIM * sizeof(double));
  err_fun(in_x, delta_x, x_new);
  Eigen::Matrix<double, DIM, 1> x(x_new);

  // update cov
  P = ((I_KH * P) * I_KH.transpose()) + ((KT.transpose() * R) * KT);

  // copy out state
  memcpy(in_x, x.data(), DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
  memcpy(in_z, y.data(), y.rows() * sizeof(double));
}




}
extern "C" {

void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_25, H_25, NULL, in_z, in_R, in_ea, MAHA_THRESH_25);
}
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<2, 3, 0>(in_x, in_P, h_24, H_24, NULL, in_z, in_R, in_ea, MAHA_THRESH_24);
}
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_30, H_30, NULL, in_z, in_R, in_ea, MAHA_THRESH_30);
}
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_26, H_26, NULL, in_z, in_R, in_ea, MAHA_THRESH_26);
}
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_27, H_27, NULL, in_z, in_R, in_ea, MAHA_THRESH_27);
}
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_29, H_29, NULL, in_z, in_R, in_ea, MAHA_THRESH_29);
}
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_28, H_28, NULL, in_z, in_R, in_ea, MAHA_THRESH_28);
}
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_31, H_31, NULL, in_z, in_R, in_ea, MAHA_THRESH_31);
}
void car_err_fun(double *nom_x, double *delta_x, double *out_8771012009790102278) {
  err_fun(nom_x, delta_x, out_8771012009790102278);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_4425424483341798724) {
  inv_err_fun(nom_x, true_x, out_4425424483341798724);
}
void car_H_mod_fun(double *state, double *out_4018088525938434467) {
  H_mod_fun(state, out_4018088525938434467);
}
void car_f_fun(double *state, double dt, double *out_4434661283431265915) {
  f_fun(state,  dt, out_4434661283431265915);
}
void car_F_fun(double *state, double dt, double *out_3630889080873556042) {
  F_fun(state,  dt, out_3630889080873556042);
}
void car_h_25(double *state, double *unused, double *out_3576888799984469873) {
  h_25(state, unused, out_3576888799984469873);
}
void car_H_25(double *state, double *unused, double *out_5235467321858879912) {
  H_25(state, unused, out_5235467321858879912);
}
void car_h_24(double *state, double *unused, double *out_5064427576282377779) {
  h_24(state, unused, out_5064427576282377779);
}
void car_H_24(double *state, double *unused, double *out_3062817722853380346) {
  H_24(state, unused, out_3062817722853380346);
}
void car_h_30(double *state, double *unused, double *out_3301694737699963984) {
  h_30(state, unused, out_3301694737699963984);
}
void car_H_30(double *state, double *unused, double *out_6294586410359054949) {
  H_30(state, unused, out_6294586410359054949);
}
void car_h_26(double *state, double *unused, double *out_3097346779713885162) {
  h_26(state, unused, out_3097346779713885162);
}
void car_H_26(double *state, double *unused, double *out_1493964002984823688) {
  H_26(state, unused, out_1493964002984823688);
}
void car_h_27(double *state, double *unused, double *out_4520398652886132308) {
  h_27(state, unused, out_4520398652886132308);
}
void car_H_27(double *state, double *unused, double *out_8469349722159479860) {
  H_27(state, unused, out_8469349722159479860);
}
void car_h_29(double *state, double *unused, double *out_1843195325415683553) {
  h_29(state, unused, out_1843195325415683553);
}
void car_H_29(double *state, double *unused, double *out_8264031624680520723) {
  H_29(state, unused, out_8264031624680520723);
}
void car_h_28(double *state, double *unused, double *out_6923582717030353529) {
  h_28(state, unused, out_6923582717030353529);
}
void car_H_28(double *state, double *unused, double *out_3181632607610990149) {
  H_28(state, unused, out_3181632607610990149);
}
void car_h_31(double *state, double *unused, double *out_5062988676734072011) {
  h_31(state, unused, out_5062988676734072011);
}
void car_H_31(double *state, double *unused, double *out_5266113283735840340) {
  H_31(state, unused, out_5266113283735840340);
}
void car_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
void car_set_rotational_inertia(double x) {
  set_rotational_inertia(x);
}
void car_set_center_to_front(double x) {
  set_center_to_front(x);
}
void car_set_center_to_rear(double x) {
  set_center_to_rear(x);
}
void car_set_stiffness_front(double x) {
  set_stiffness_front(x);
}
void car_set_stiffness_rear(double x) {
  set_stiffness_rear(x);
}
}

const EKF car = {
  .name = "car",
  .kinds = { 25, 24, 30, 26, 27, 29, 28, 31 },
  .feature_kinds = {  },
  .f_fun = car_f_fun,
  .F_fun = car_F_fun,
  .err_fun = car_err_fun,
  .inv_err_fun = car_inv_err_fun,
  .H_mod_fun = car_H_mod_fun,
  .predict = car_predict,
  .hs = {
    { 25, car_h_25 },
    { 24, car_h_24 },
    { 30, car_h_30 },
    { 26, car_h_26 },
    { 27, car_h_27 },
    { 29, car_h_29 },
    { 28, car_h_28 },
    { 31, car_h_31 },
  },
  .Hs = {
    { 25, car_H_25 },
    { 24, car_H_24 },
    { 30, car_H_30 },
    { 26, car_H_26 },
    { 27, car_H_27 },
    { 29, car_H_29 },
    { 28, car_H_28 },
    { 31, car_H_31 },
  },
  .updates = {
    { 25, car_update_25 },
    { 24, car_update_24 },
    { 30, car_update_30 },
    { 26, car_update_26 },
    { 27, car_update_27 },
    { 29, car_update_29 },
    { 28, car_update_28 },
    { 31, car_update_31 },
  },
  .Hes = {
  },
  .sets = {
    { "rotational_inertia", car_set_rotational_inertia },
    { "center_to_front", car_set_center_to_front },
    { "center_to_rear", car_set_center_to_rear },
    { "stiffness_front", car_set_stiffness_front },
    { "stiffness_rear", car_set_stiffness_rear },
  },
  .extra_routines = {
  },
};

ekf_lib_init(car)
