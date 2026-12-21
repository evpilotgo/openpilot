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
void err_fun(double *nom_x, double *delta_x, double *out_4805718863805464091) {
   out_4805718863805464091[0] = delta_x[0] + nom_x[0];
   out_4805718863805464091[1] = delta_x[1] + nom_x[1];
   out_4805718863805464091[2] = delta_x[2] + nom_x[2];
   out_4805718863805464091[3] = delta_x[3] + nom_x[3];
   out_4805718863805464091[4] = delta_x[4] + nom_x[4];
   out_4805718863805464091[5] = delta_x[5] + nom_x[5];
   out_4805718863805464091[6] = delta_x[6] + nom_x[6];
   out_4805718863805464091[7] = delta_x[7] + nom_x[7];
   out_4805718863805464091[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_4089331821464003557) {
   out_4089331821464003557[0] = -nom_x[0] + true_x[0];
   out_4089331821464003557[1] = -nom_x[1] + true_x[1];
   out_4089331821464003557[2] = -nom_x[2] + true_x[2];
   out_4089331821464003557[3] = -nom_x[3] + true_x[3];
   out_4089331821464003557[4] = -nom_x[4] + true_x[4];
   out_4089331821464003557[5] = -nom_x[5] + true_x[5];
   out_4089331821464003557[6] = -nom_x[6] + true_x[6];
   out_4089331821464003557[7] = -nom_x[7] + true_x[7];
   out_4089331821464003557[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_6746387580596489155) {
   out_6746387580596489155[0] = 1.0;
   out_6746387580596489155[1] = 0.0;
   out_6746387580596489155[2] = 0.0;
   out_6746387580596489155[3] = 0.0;
   out_6746387580596489155[4] = 0.0;
   out_6746387580596489155[5] = 0.0;
   out_6746387580596489155[6] = 0.0;
   out_6746387580596489155[7] = 0.0;
   out_6746387580596489155[8] = 0.0;
   out_6746387580596489155[9] = 0.0;
   out_6746387580596489155[10] = 1.0;
   out_6746387580596489155[11] = 0.0;
   out_6746387580596489155[12] = 0.0;
   out_6746387580596489155[13] = 0.0;
   out_6746387580596489155[14] = 0.0;
   out_6746387580596489155[15] = 0.0;
   out_6746387580596489155[16] = 0.0;
   out_6746387580596489155[17] = 0.0;
   out_6746387580596489155[18] = 0.0;
   out_6746387580596489155[19] = 0.0;
   out_6746387580596489155[20] = 1.0;
   out_6746387580596489155[21] = 0.0;
   out_6746387580596489155[22] = 0.0;
   out_6746387580596489155[23] = 0.0;
   out_6746387580596489155[24] = 0.0;
   out_6746387580596489155[25] = 0.0;
   out_6746387580596489155[26] = 0.0;
   out_6746387580596489155[27] = 0.0;
   out_6746387580596489155[28] = 0.0;
   out_6746387580596489155[29] = 0.0;
   out_6746387580596489155[30] = 1.0;
   out_6746387580596489155[31] = 0.0;
   out_6746387580596489155[32] = 0.0;
   out_6746387580596489155[33] = 0.0;
   out_6746387580596489155[34] = 0.0;
   out_6746387580596489155[35] = 0.0;
   out_6746387580596489155[36] = 0.0;
   out_6746387580596489155[37] = 0.0;
   out_6746387580596489155[38] = 0.0;
   out_6746387580596489155[39] = 0.0;
   out_6746387580596489155[40] = 1.0;
   out_6746387580596489155[41] = 0.0;
   out_6746387580596489155[42] = 0.0;
   out_6746387580596489155[43] = 0.0;
   out_6746387580596489155[44] = 0.0;
   out_6746387580596489155[45] = 0.0;
   out_6746387580596489155[46] = 0.0;
   out_6746387580596489155[47] = 0.0;
   out_6746387580596489155[48] = 0.0;
   out_6746387580596489155[49] = 0.0;
   out_6746387580596489155[50] = 1.0;
   out_6746387580596489155[51] = 0.0;
   out_6746387580596489155[52] = 0.0;
   out_6746387580596489155[53] = 0.0;
   out_6746387580596489155[54] = 0.0;
   out_6746387580596489155[55] = 0.0;
   out_6746387580596489155[56] = 0.0;
   out_6746387580596489155[57] = 0.0;
   out_6746387580596489155[58] = 0.0;
   out_6746387580596489155[59] = 0.0;
   out_6746387580596489155[60] = 1.0;
   out_6746387580596489155[61] = 0.0;
   out_6746387580596489155[62] = 0.0;
   out_6746387580596489155[63] = 0.0;
   out_6746387580596489155[64] = 0.0;
   out_6746387580596489155[65] = 0.0;
   out_6746387580596489155[66] = 0.0;
   out_6746387580596489155[67] = 0.0;
   out_6746387580596489155[68] = 0.0;
   out_6746387580596489155[69] = 0.0;
   out_6746387580596489155[70] = 1.0;
   out_6746387580596489155[71] = 0.0;
   out_6746387580596489155[72] = 0.0;
   out_6746387580596489155[73] = 0.0;
   out_6746387580596489155[74] = 0.0;
   out_6746387580596489155[75] = 0.0;
   out_6746387580596489155[76] = 0.0;
   out_6746387580596489155[77] = 0.0;
   out_6746387580596489155[78] = 0.0;
   out_6746387580596489155[79] = 0.0;
   out_6746387580596489155[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_4121246591274272363) {
   out_4121246591274272363[0] = state[0];
   out_4121246591274272363[1] = state[1];
   out_4121246591274272363[2] = state[2];
   out_4121246591274272363[3] = state[3];
   out_4121246591274272363[4] = state[4];
   out_4121246591274272363[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_4121246591274272363[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_4121246591274272363[7] = state[7];
   out_4121246591274272363[8] = state[8];
}
void F_fun(double *state, double dt, double *out_8477453807723335442) {
   out_8477453807723335442[0] = 1;
   out_8477453807723335442[1] = 0;
   out_8477453807723335442[2] = 0;
   out_8477453807723335442[3] = 0;
   out_8477453807723335442[4] = 0;
   out_8477453807723335442[5] = 0;
   out_8477453807723335442[6] = 0;
   out_8477453807723335442[7] = 0;
   out_8477453807723335442[8] = 0;
   out_8477453807723335442[9] = 0;
   out_8477453807723335442[10] = 1;
   out_8477453807723335442[11] = 0;
   out_8477453807723335442[12] = 0;
   out_8477453807723335442[13] = 0;
   out_8477453807723335442[14] = 0;
   out_8477453807723335442[15] = 0;
   out_8477453807723335442[16] = 0;
   out_8477453807723335442[17] = 0;
   out_8477453807723335442[18] = 0;
   out_8477453807723335442[19] = 0;
   out_8477453807723335442[20] = 1;
   out_8477453807723335442[21] = 0;
   out_8477453807723335442[22] = 0;
   out_8477453807723335442[23] = 0;
   out_8477453807723335442[24] = 0;
   out_8477453807723335442[25] = 0;
   out_8477453807723335442[26] = 0;
   out_8477453807723335442[27] = 0;
   out_8477453807723335442[28] = 0;
   out_8477453807723335442[29] = 0;
   out_8477453807723335442[30] = 1;
   out_8477453807723335442[31] = 0;
   out_8477453807723335442[32] = 0;
   out_8477453807723335442[33] = 0;
   out_8477453807723335442[34] = 0;
   out_8477453807723335442[35] = 0;
   out_8477453807723335442[36] = 0;
   out_8477453807723335442[37] = 0;
   out_8477453807723335442[38] = 0;
   out_8477453807723335442[39] = 0;
   out_8477453807723335442[40] = 1;
   out_8477453807723335442[41] = 0;
   out_8477453807723335442[42] = 0;
   out_8477453807723335442[43] = 0;
   out_8477453807723335442[44] = 0;
   out_8477453807723335442[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_8477453807723335442[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_8477453807723335442[47] = -dt*stiffness_front*state[0]/state[1];
   out_8477453807723335442[48] = -dt*stiffness_front*state[0]/state[1];
   out_8477453807723335442[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_8477453807723335442[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_8477453807723335442[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_8477453807723335442[52] = dt*stiffness_front*state[0]/state[1];
   out_8477453807723335442[53] = -9.8100000000000005*dt;
   out_8477453807723335442[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_8477453807723335442[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_8477453807723335442[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_8477453807723335442[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_8477453807723335442[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_8477453807723335442[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_8477453807723335442[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_8477453807723335442[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_8477453807723335442[62] = 0;
   out_8477453807723335442[63] = 0;
   out_8477453807723335442[64] = 0;
   out_8477453807723335442[65] = 0;
   out_8477453807723335442[66] = 0;
   out_8477453807723335442[67] = 0;
   out_8477453807723335442[68] = 0;
   out_8477453807723335442[69] = 0;
   out_8477453807723335442[70] = 1;
   out_8477453807723335442[71] = 0;
   out_8477453807723335442[72] = 0;
   out_8477453807723335442[73] = 0;
   out_8477453807723335442[74] = 0;
   out_8477453807723335442[75] = 0;
   out_8477453807723335442[76] = 0;
   out_8477453807723335442[77] = 0;
   out_8477453807723335442[78] = 0;
   out_8477453807723335442[79] = 0;
   out_8477453807723335442[80] = 1;
}
void h_25(double *state, double *unused, double *out_3452602576330680602) {
   out_3452602576330680602[0] = state[6];
}
void H_25(double *state, double *unused, double *out_2446800645315748082) {
   out_2446800645315748082[0] = 0;
   out_2446800645315748082[1] = 0;
   out_2446800645315748082[2] = 0;
   out_2446800645315748082[3] = 0;
   out_2446800645315748082[4] = 0;
   out_2446800645315748082[5] = 0;
   out_2446800645315748082[6] = 1;
   out_2446800645315748082[7] = 0;
   out_2446800645315748082[8] = 0;
}
void h_24(double *state, double *unused, double *out_1055310877598272665) {
   out_1055310877598272665[0] = state[4];
   out_1055310877598272665[1] = state[5];
}
void H_24(double *state, double *unused, double *out_4619450244321247648) {
   out_4619450244321247648[0] = 0;
   out_4619450244321247648[1] = 0;
   out_4619450244321247648[2] = 0;
   out_4619450244321247648[3] = 0;
   out_4619450244321247648[4] = 1;
   out_4619450244321247648[5] = 0;
   out_4619450244321247648[6] = 0;
   out_4619450244321247648[7] = 0;
   out_4619450244321247648[8] = 0;
   out_4619450244321247648[9] = 0;
   out_4619450244321247648[10] = 0;
   out_4619450244321247648[11] = 0;
   out_4619450244321247648[12] = 0;
   out_4619450244321247648[13] = 0;
   out_4619450244321247648[14] = 1;
   out_4619450244321247648[15] = 0;
   out_4619450244321247648[16] = 0;
   out_4619450244321247648[17] = 0;
}
void h_30(double *state, double *unused, double *out_2626950470542837746) {
   out_2626950470542837746[0] = state[4];
}
void H_30(double *state, double *unused, double *out_71532313191500545) {
   out_71532313191500545[0] = 0;
   out_71532313191500545[1] = 0;
   out_71532313191500545[2] = 0;
   out_71532313191500545[3] = 0;
   out_71532313191500545[4] = 1;
   out_71532313191500545[5] = 0;
   out_71532313191500545[6] = 0;
   out_71532313191500545[7] = 0;
   out_71532313191500545[8] = 0;
}
void h_26(double *state, double *unused, double *out_2374722797118007899) {
   out_2374722797118007899[0] = state[7];
}
void H_26(double *state, double *unused, double *out_857725324445052519) {
   out_857725324445052519[0] = 0;
   out_857725324445052519[1] = 0;
   out_857725324445052519[2] = 0;
   out_857725324445052519[3] = 0;
   out_857725324445052519[4] = 0;
   out_857725324445052519[5] = 0;
   out_857725324445052519[6] = 0;
   out_857725324445052519[7] = 1;
   out_857725324445052519[8] = 0;
}
void h_27(double *state, double *unused, double *out_4055918461007158119) {
   out_4055918461007158119[0] = state[3];
}
void H_27(double *state, double *unused, double *out_2295126384375443762) {
   out_2295126384375443762[0] = 0;
   out_2295126384375443762[1] = 0;
   out_2295126384375443762[2] = 0;
   out_2295126384375443762[3] = 1;
   out_2295126384375443762[4] = 0;
   out_2295126384375443762[5] = 0;
   out_2295126384375443762[6] = 0;
   out_2295126384375443762[7] = 0;
   out_2295126384375443762[8] = 0;
}
void h_29(double *state, double *unused, double *out_7693367989261180469) {
   out_7693367989261180469[0] = state[1];
}
void H_29(double *state, double *unused, double *out_581763657505892729) {
   out_581763657505892729[0] = 0;
   out_581763657505892729[1] = 1;
   out_581763657505892729[2] = 0;
   out_581763657505892729[3] = 0;
   out_581763657505892729[4] = 0;
   out_581763657505892729[5] = 0;
   out_581763657505892729[6] = 0;
   out_581763657505892729[7] = 0;
   out_581763657505892729[8] = 0;
}
void h_28(double *state, double *unused, double *out_9057591728668003764) {
   out_9057591728668003764[0] = state[0];
}
void H_28(double *state, double *unused, double *out_4500635359563637845) {
   out_4500635359563637845[0] = 1;
   out_4500635359563637845[1] = 0;
   out_4500635359563637845[2] = 0;
   out_4500635359563637845[3] = 0;
   out_4500635359563637845[4] = 0;
   out_4500635359563637845[5] = 0;
   out_4500635359563637845[6] = 0;
   out_4500635359563637845[7] = 0;
   out_4500635359563637845[8] = 0;
}
void h_31(double *state, double *unused, double *out_409080900097821050) {
   out_409080900097821050[0] = state[8];
}
void H_31(double *state, double *unused, double *out_2416154683438787654) {
   out_2416154683438787654[0] = 0;
   out_2416154683438787654[1] = 0;
   out_2416154683438787654[2] = 0;
   out_2416154683438787654[3] = 0;
   out_2416154683438787654[4] = 0;
   out_2416154683438787654[5] = 0;
   out_2416154683438787654[6] = 0;
   out_2416154683438787654[7] = 0;
   out_2416154683438787654[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_4805718863805464091) {
  err_fun(nom_x, delta_x, out_4805718863805464091);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_4089331821464003557) {
  inv_err_fun(nom_x, true_x, out_4089331821464003557);
}
void car_H_mod_fun(double *state, double *out_6746387580596489155) {
  H_mod_fun(state, out_6746387580596489155);
}
void car_f_fun(double *state, double dt, double *out_4121246591274272363) {
  f_fun(state,  dt, out_4121246591274272363);
}
void car_F_fun(double *state, double dt, double *out_8477453807723335442) {
  F_fun(state,  dt, out_8477453807723335442);
}
void car_h_25(double *state, double *unused, double *out_3452602576330680602) {
  h_25(state, unused, out_3452602576330680602);
}
void car_H_25(double *state, double *unused, double *out_2446800645315748082) {
  H_25(state, unused, out_2446800645315748082);
}
void car_h_24(double *state, double *unused, double *out_1055310877598272665) {
  h_24(state, unused, out_1055310877598272665);
}
void car_H_24(double *state, double *unused, double *out_4619450244321247648) {
  H_24(state, unused, out_4619450244321247648);
}
void car_h_30(double *state, double *unused, double *out_2626950470542837746) {
  h_30(state, unused, out_2626950470542837746);
}
void car_H_30(double *state, double *unused, double *out_71532313191500545) {
  H_30(state, unused, out_71532313191500545);
}
void car_h_26(double *state, double *unused, double *out_2374722797118007899) {
  h_26(state, unused, out_2374722797118007899);
}
void car_H_26(double *state, double *unused, double *out_857725324445052519) {
  H_26(state, unused, out_857725324445052519);
}
void car_h_27(double *state, double *unused, double *out_4055918461007158119) {
  h_27(state, unused, out_4055918461007158119);
}
void car_H_27(double *state, double *unused, double *out_2295126384375443762) {
  H_27(state, unused, out_2295126384375443762);
}
void car_h_29(double *state, double *unused, double *out_7693367989261180469) {
  h_29(state, unused, out_7693367989261180469);
}
void car_H_29(double *state, double *unused, double *out_581763657505892729) {
  H_29(state, unused, out_581763657505892729);
}
void car_h_28(double *state, double *unused, double *out_9057591728668003764) {
  h_28(state, unused, out_9057591728668003764);
}
void car_H_28(double *state, double *unused, double *out_4500635359563637845) {
  H_28(state, unused, out_4500635359563637845);
}
void car_h_31(double *state, double *unused, double *out_409080900097821050) {
  h_31(state, unused, out_409080900097821050);
}
void car_H_31(double *state, double *unused, double *out_2416154683438787654) {
  H_31(state, unused, out_2416154683438787654);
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
