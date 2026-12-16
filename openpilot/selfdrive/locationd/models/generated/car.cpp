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
void err_fun(double *nom_x, double *delta_x, double *out_4898126841922314775) {
   out_4898126841922314775[0] = delta_x[0] + nom_x[0];
   out_4898126841922314775[1] = delta_x[1] + nom_x[1];
   out_4898126841922314775[2] = delta_x[2] + nom_x[2];
   out_4898126841922314775[3] = delta_x[3] + nom_x[3];
   out_4898126841922314775[4] = delta_x[4] + nom_x[4];
   out_4898126841922314775[5] = delta_x[5] + nom_x[5];
   out_4898126841922314775[6] = delta_x[6] + nom_x[6];
   out_4898126841922314775[7] = delta_x[7] + nom_x[7];
   out_4898126841922314775[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_4026731541656110854) {
   out_4026731541656110854[0] = -nom_x[0] + true_x[0];
   out_4026731541656110854[1] = -nom_x[1] + true_x[1];
   out_4026731541656110854[2] = -nom_x[2] + true_x[2];
   out_4026731541656110854[3] = -nom_x[3] + true_x[3];
   out_4026731541656110854[4] = -nom_x[4] + true_x[4];
   out_4026731541656110854[5] = -nom_x[5] + true_x[5];
   out_4026731541656110854[6] = -nom_x[6] + true_x[6];
   out_4026731541656110854[7] = -nom_x[7] + true_x[7];
   out_4026731541656110854[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_3061418501392442892) {
   out_3061418501392442892[0] = 1.0;
   out_3061418501392442892[1] = 0.0;
   out_3061418501392442892[2] = 0.0;
   out_3061418501392442892[3] = 0.0;
   out_3061418501392442892[4] = 0.0;
   out_3061418501392442892[5] = 0.0;
   out_3061418501392442892[6] = 0.0;
   out_3061418501392442892[7] = 0.0;
   out_3061418501392442892[8] = 0.0;
   out_3061418501392442892[9] = 0.0;
   out_3061418501392442892[10] = 1.0;
   out_3061418501392442892[11] = 0.0;
   out_3061418501392442892[12] = 0.0;
   out_3061418501392442892[13] = 0.0;
   out_3061418501392442892[14] = 0.0;
   out_3061418501392442892[15] = 0.0;
   out_3061418501392442892[16] = 0.0;
   out_3061418501392442892[17] = 0.0;
   out_3061418501392442892[18] = 0.0;
   out_3061418501392442892[19] = 0.0;
   out_3061418501392442892[20] = 1.0;
   out_3061418501392442892[21] = 0.0;
   out_3061418501392442892[22] = 0.0;
   out_3061418501392442892[23] = 0.0;
   out_3061418501392442892[24] = 0.0;
   out_3061418501392442892[25] = 0.0;
   out_3061418501392442892[26] = 0.0;
   out_3061418501392442892[27] = 0.0;
   out_3061418501392442892[28] = 0.0;
   out_3061418501392442892[29] = 0.0;
   out_3061418501392442892[30] = 1.0;
   out_3061418501392442892[31] = 0.0;
   out_3061418501392442892[32] = 0.0;
   out_3061418501392442892[33] = 0.0;
   out_3061418501392442892[34] = 0.0;
   out_3061418501392442892[35] = 0.0;
   out_3061418501392442892[36] = 0.0;
   out_3061418501392442892[37] = 0.0;
   out_3061418501392442892[38] = 0.0;
   out_3061418501392442892[39] = 0.0;
   out_3061418501392442892[40] = 1.0;
   out_3061418501392442892[41] = 0.0;
   out_3061418501392442892[42] = 0.0;
   out_3061418501392442892[43] = 0.0;
   out_3061418501392442892[44] = 0.0;
   out_3061418501392442892[45] = 0.0;
   out_3061418501392442892[46] = 0.0;
   out_3061418501392442892[47] = 0.0;
   out_3061418501392442892[48] = 0.0;
   out_3061418501392442892[49] = 0.0;
   out_3061418501392442892[50] = 1.0;
   out_3061418501392442892[51] = 0.0;
   out_3061418501392442892[52] = 0.0;
   out_3061418501392442892[53] = 0.0;
   out_3061418501392442892[54] = 0.0;
   out_3061418501392442892[55] = 0.0;
   out_3061418501392442892[56] = 0.0;
   out_3061418501392442892[57] = 0.0;
   out_3061418501392442892[58] = 0.0;
   out_3061418501392442892[59] = 0.0;
   out_3061418501392442892[60] = 1.0;
   out_3061418501392442892[61] = 0.0;
   out_3061418501392442892[62] = 0.0;
   out_3061418501392442892[63] = 0.0;
   out_3061418501392442892[64] = 0.0;
   out_3061418501392442892[65] = 0.0;
   out_3061418501392442892[66] = 0.0;
   out_3061418501392442892[67] = 0.0;
   out_3061418501392442892[68] = 0.0;
   out_3061418501392442892[69] = 0.0;
   out_3061418501392442892[70] = 1.0;
   out_3061418501392442892[71] = 0.0;
   out_3061418501392442892[72] = 0.0;
   out_3061418501392442892[73] = 0.0;
   out_3061418501392442892[74] = 0.0;
   out_3061418501392442892[75] = 0.0;
   out_3061418501392442892[76] = 0.0;
   out_3061418501392442892[77] = 0.0;
   out_3061418501392442892[78] = 0.0;
   out_3061418501392442892[79] = 0.0;
   out_3061418501392442892[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_9219617792685373805) {
   out_9219617792685373805[0] = state[0];
   out_9219617792685373805[1] = state[1];
   out_9219617792685373805[2] = state[2];
   out_9219617792685373805[3] = state[3];
   out_9219617792685373805[4] = state[4];
   out_9219617792685373805[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_9219617792685373805[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_9219617792685373805[7] = state[7];
   out_9219617792685373805[8] = state[8];
}
void F_fun(double *state, double dt, double *out_6979076731736378042) {
   out_6979076731736378042[0] = 1;
   out_6979076731736378042[1] = 0;
   out_6979076731736378042[2] = 0;
   out_6979076731736378042[3] = 0;
   out_6979076731736378042[4] = 0;
   out_6979076731736378042[5] = 0;
   out_6979076731736378042[6] = 0;
   out_6979076731736378042[7] = 0;
   out_6979076731736378042[8] = 0;
   out_6979076731736378042[9] = 0;
   out_6979076731736378042[10] = 1;
   out_6979076731736378042[11] = 0;
   out_6979076731736378042[12] = 0;
   out_6979076731736378042[13] = 0;
   out_6979076731736378042[14] = 0;
   out_6979076731736378042[15] = 0;
   out_6979076731736378042[16] = 0;
   out_6979076731736378042[17] = 0;
   out_6979076731736378042[18] = 0;
   out_6979076731736378042[19] = 0;
   out_6979076731736378042[20] = 1;
   out_6979076731736378042[21] = 0;
   out_6979076731736378042[22] = 0;
   out_6979076731736378042[23] = 0;
   out_6979076731736378042[24] = 0;
   out_6979076731736378042[25] = 0;
   out_6979076731736378042[26] = 0;
   out_6979076731736378042[27] = 0;
   out_6979076731736378042[28] = 0;
   out_6979076731736378042[29] = 0;
   out_6979076731736378042[30] = 1;
   out_6979076731736378042[31] = 0;
   out_6979076731736378042[32] = 0;
   out_6979076731736378042[33] = 0;
   out_6979076731736378042[34] = 0;
   out_6979076731736378042[35] = 0;
   out_6979076731736378042[36] = 0;
   out_6979076731736378042[37] = 0;
   out_6979076731736378042[38] = 0;
   out_6979076731736378042[39] = 0;
   out_6979076731736378042[40] = 1;
   out_6979076731736378042[41] = 0;
   out_6979076731736378042[42] = 0;
   out_6979076731736378042[43] = 0;
   out_6979076731736378042[44] = 0;
   out_6979076731736378042[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_6979076731736378042[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_6979076731736378042[47] = -dt*stiffness_front*state[0]/state[1];
   out_6979076731736378042[48] = -dt*stiffness_front*state[0]/state[1];
   out_6979076731736378042[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_6979076731736378042[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_6979076731736378042[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_6979076731736378042[52] = dt*stiffness_front*state[0]/state[1];
   out_6979076731736378042[53] = -9.8100000000000005*dt;
   out_6979076731736378042[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_6979076731736378042[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_6979076731736378042[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6979076731736378042[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6979076731736378042[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_6979076731736378042[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_6979076731736378042[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_6979076731736378042[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6979076731736378042[62] = 0;
   out_6979076731736378042[63] = 0;
   out_6979076731736378042[64] = 0;
   out_6979076731736378042[65] = 0;
   out_6979076731736378042[66] = 0;
   out_6979076731736378042[67] = 0;
   out_6979076731736378042[68] = 0;
   out_6979076731736378042[69] = 0;
   out_6979076731736378042[70] = 1;
   out_6979076731736378042[71] = 0;
   out_6979076731736378042[72] = 0;
   out_6979076731736378042[73] = 0;
   out_6979076731736378042[74] = 0;
   out_6979076731736378042[75] = 0;
   out_6979076731736378042[76] = 0;
   out_6979076731736378042[77] = 0;
   out_6979076731736378042[78] = 0;
   out_6979076731736378042[79] = 0;
   out_6979076731736378042[80] = 1;
}
void h_25(double *state, double *unused, double *out_4643813510307842301) {
   out_4643813510307842301[0] = state[6];
}
void H_25(double *state, double *unused, double *out_7833961841481955187) {
   out_7833961841481955187[0] = 0;
   out_7833961841481955187[1] = 0;
   out_7833961841481955187[2] = 0;
   out_7833961841481955187[3] = 0;
   out_7833961841481955187[4] = 0;
   out_7833961841481955187[5] = 0;
   out_7833961841481955187[6] = 1;
   out_7833961841481955187[7] = 0;
   out_7833961841481955187[8] = 0;
}
void h_24(double *state, double *unused, double *out_3681945211809361342) {
   out_3681945211809361342[0] = state[4];
   out_3681945211809361342[1] = state[5];
}
void H_24(double *state, double *unused, double *out_8304419323525293911) {
   out_8304419323525293911[0] = 0;
   out_8304419323525293911[1] = 0;
   out_8304419323525293911[2] = 0;
   out_8304419323525293911[3] = 0;
   out_8304419323525293911[4] = 1;
   out_8304419323525293911[5] = 0;
   out_8304419323525293911[6] = 0;
   out_8304419323525293911[7] = 0;
   out_8304419323525293911[8] = 0;
   out_8304419323525293911[9] = 0;
   out_8304419323525293911[10] = 0;
   out_8304419323525293911[11] = 0;
   out_8304419323525293911[12] = 0;
   out_8304419323525293911[13] = 0;
   out_8304419323525293911[14] = 1;
   out_8304419323525293911[15] = 0;
   out_8304419323525293911[16] = 0;
   out_8304419323525293911[17] = 0;
}
void h_30(double *state, double *unused, double *out_4801000178658971446) {
   out_4801000178658971446[0] = state[4];
}
void H_30(double *state, double *unused, double *out_7963300788625195257) {
   out_7963300788625195257[0] = 0;
   out_7963300788625195257[1] = 0;
   out_7963300788625195257[2] = 0;
   out_7963300788625195257[3] = 0;
   out_7963300788625195257[4] = 1;
   out_7963300788625195257[5] = 0;
   out_7963300788625195257[6] = 0;
   out_7963300788625195257[7] = 0;
   out_7963300788625195257[8] = 0;
}
void h_26(double *state, double *unused, double *out_1764214127214638761) {
   out_1764214127214638761[0] = state[7];
}
void H_26(double *state, double *unused, double *out_6871278913353540205) {
   out_6871278913353540205[0] = 0;
   out_6871278913353540205[1] = 0;
   out_6871278913353540205[2] = 0;
   out_6871278913353540205[3] = 0;
   out_6871278913353540205[4] = 0;
   out_6871278913353540205[5] = 0;
   out_6871278913353540205[6] = 0;
   out_6871278913353540205[7] = 1;
   out_6871278913353540205[8] = 0;
}
void h_27(double *state, double *unused, double *out_5587323363209504736) {
   out_5587323363209504736[0] = state[3];
}
void H_27(double *state, double *unused, double *out_8308679973283931448) {
   out_8308679973283931448[0] = 0;
   out_8308679973283931448[1] = 0;
   out_8308679973283931448[2] = 0;
   out_8308679973283931448[3] = 1;
   out_8308679973283931448[4] = 0;
   out_8308679973283931448[5] = 0;
   out_8308679973283931448[6] = 0;
   out_8308679973283931448[7] = 0;
   out_8308679973283931448[8] = 0;
}
void h_29(double *state, double *unused, double *out_6989287821359961704) {
   out_6989287821359961704[0] = state[1];
}
void H_29(double *state, double *unused, double *out_7453069444310803073) {
   out_7453069444310803073[0] = 0;
   out_7453069444310803073[1] = 1;
   out_7453069444310803073[2] = 0;
   out_7453069444310803073[3] = 0;
   out_7453069444310803073[4] = 0;
   out_7453069444310803073[5] = 0;
   out_7453069444310803073[6] = 0;
   out_7453069444310803073[7] = 0;
   out_7453069444310803073[8] = 0;
}
void h_28(double *state, double *unused, double *out_2262808615983621948) {
   out_2262808615983621948[0] = state[0];
}
void H_28(double *state, double *unused, double *out_1512918229344849841) {
   out_1512918229344849841[0] = 1;
   out_1512918229344849841[1] = 0;
   out_1512918229344849841[2] = 0;
   out_1512918229344849841[3] = 0;
   out_1512918229344849841[4] = 0;
   out_1512918229344849841[5] = 0;
   out_1512918229344849841[6] = 0;
   out_1512918229344849841[7] = 0;
   out_1512918229344849841[8] = 0;
}
void h_31(double *state, double *unused, double *out_6844601518829308737) {
   out_6844601518829308737[0] = state[8];
}
void H_31(double *state, double *unused, double *out_7803315879604994759) {
   out_7803315879604994759[0] = 0;
   out_7803315879604994759[1] = 0;
   out_7803315879604994759[2] = 0;
   out_7803315879604994759[3] = 0;
   out_7803315879604994759[4] = 0;
   out_7803315879604994759[5] = 0;
   out_7803315879604994759[6] = 0;
   out_7803315879604994759[7] = 0;
   out_7803315879604994759[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_4898126841922314775) {
  err_fun(nom_x, delta_x, out_4898126841922314775);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_4026731541656110854) {
  inv_err_fun(nom_x, true_x, out_4026731541656110854);
}
void car_H_mod_fun(double *state, double *out_3061418501392442892) {
  H_mod_fun(state, out_3061418501392442892);
}
void car_f_fun(double *state, double dt, double *out_9219617792685373805) {
  f_fun(state,  dt, out_9219617792685373805);
}
void car_F_fun(double *state, double dt, double *out_6979076731736378042) {
  F_fun(state,  dt, out_6979076731736378042);
}
void car_h_25(double *state, double *unused, double *out_4643813510307842301) {
  h_25(state, unused, out_4643813510307842301);
}
void car_H_25(double *state, double *unused, double *out_7833961841481955187) {
  H_25(state, unused, out_7833961841481955187);
}
void car_h_24(double *state, double *unused, double *out_3681945211809361342) {
  h_24(state, unused, out_3681945211809361342);
}
void car_H_24(double *state, double *unused, double *out_8304419323525293911) {
  H_24(state, unused, out_8304419323525293911);
}
void car_h_30(double *state, double *unused, double *out_4801000178658971446) {
  h_30(state, unused, out_4801000178658971446);
}
void car_H_30(double *state, double *unused, double *out_7963300788625195257) {
  H_30(state, unused, out_7963300788625195257);
}
void car_h_26(double *state, double *unused, double *out_1764214127214638761) {
  h_26(state, unused, out_1764214127214638761);
}
void car_H_26(double *state, double *unused, double *out_6871278913353540205) {
  H_26(state, unused, out_6871278913353540205);
}
void car_h_27(double *state, double *unused, double *out_5587323363209504736) {
  h_27(state, unused, out_5587323363209504736);
}
void car_H_27(double *state, double *unused, double *out_8308679973283931448) {
  H_27(state, unused, out_8308679973283931448);
}
void car_h_29(double *state, double *unused, double *out_6989287821359961704) {
  h_29(state, unused, out_6989287821359961704);
}
void car_H_29(double *state, double *unused, double *out_7453069444310803073) {
  H_29(state, unused, out_7453069444310803073);
}
void car_h_28(double *state, double *unused, double *out_2262808615983621948) {
  h_28(state, unused, out_2262808615983621948);
}
void car_H_28(double *state, double *unused, double *out_1512918229344849841) {
  H_28(state, unused, out_1512918229344849841);
}
void car_h_31(double *state, double *unused, double *out_6844601518829308737) {
  h_31(state, unused, out_6844601518829308737);
}
void car_H_31(double *state, double *unused, double *out_7803315879604994759) {
  H_31(state, unused, out_7803315879604994759);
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
