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
void err_fun(double *nom_x, double *delta_x, double *out_8412691006969585958) {
   out_8412691006969585958[0] = delta_x[0] + nom_x[0];
   out_8412691006969585958[1] = delta_x[1] + nom_x[1];
   out_8412691006969585958[2] = delta_x[2] + nom_x[2];
   out_8412691006969585958[3] = delta_x[3] + nom_x[3];
   out_8412691006969585958[4] = delta_x[4] + nom_x[4];
   out_8412691006969585958[5] = delta_x[5] + nom_x[5];
   out_8412691006969585958[6] = delta_x[6] + nom_x[6];
   out_8412691006969585958[7] = delta_x[7] + nom_x[7];
   out_8412691006969585958[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_5243707071376149002) {
   out_5243707071376149002[0] = -nom_x[0] + true_x[0];
   out_5243707071376149002[1] = -nom_x[1] + true_x[1];
   out_5243707071376149002[2] = -nom_x[2] + true_x[2];
   out_5243707071376149002[3] = -nom_x[3] + true_x[3];
   out_5243707071376149002[4] = -nom_x[4] + true_x[4];
   out_5243707071376149002[5] = -nom_x[5] + true_x[5];
   out_5243707071376149002[6] = -nom_x[6] + true_x[6];
   out_5243707071376149002[7] = -nom_x[7] + true_x[7];
   out_5243707071376149002[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_6074462000004540938) {
   out_6074462000004540938[0] = 1.0;
   out_6074462000004540938[1] = 0.0;
   out_6074462000004540938[2] = 0.0;
   out_6074462000004540938[3] = 0.0;
   out_6074462000004540938[4] = 0.0;
   out_6074462000004540938[5] = 0.0;
   out_6074462000004540938[6] = 0.0;
   out_6074462000004540938[7] = 0.0;
   out_6074462000004540938[8] = 0.0;
   out_6074462000004540938[9] = 0.0;
   out_6074462000004540938[10] = 1.0;
   out_6074462000004540938[11] = 0.0;
   out_6074462000004540938[12] = 0.0;
   out_6074462000004540938[13] = 0.0;
   out_6074462000004540938[14] = 0.0;
   out_6074462000004540938[15] = 0.0;
   out_6074462000004540938[16] = 0.0;
   out_6074462000004540938[17] = 0.0;
   out_6074462000004540938[18] = 0.0;
   out_6074462000004540938[19] = 0.0;
   out_6074462000004540938[20] = 1.0;
   out_6074462000004540938[21] = 0.0;
   out_6074462000004540938[22] = 0.0;
   out_6074462000004540938[23] = 0.0;
   out_6074462000004540938[24] = 0.0;
   out_6074462000004540938[25] = 0.0;
   out_6074462000004540938[26] = 0.0;
   out_6074462000004540938[27] = 0.0;
   out_6074462000004540938[28] = 0.0;
   out_6074462000004540938[29] = 0.0;
   out_6074462000004540938[30] = 1.0;
   out_6074462000004540938[31] = 0.0;
   out_6074462000004540938[32] = 0.0;
   out_6074462000004540938[33] = 0.0;
   out_6074462000004540938[34] = 0.0;
   out_6074462000004540938[35] = 0.0;
   out_6074462000004540938[36] = 0.0;
   out_6074462000004540938[37] = 0.0;
   out_6074462000004540938[38] = 0.0;
   out_6074462000004540938[39] = 0.0;
   out_6074462000004540938[40] = 1.0;
   out_6074462000004540938[41] = 0.0;
   out_6074462000004540938[42] = 0.0;
   out_6074462000004540938[43] = 0.0;
   out_6074462000004540938[44] = 0.0;
   out_6074462000004540938[45] = 0.0;
   out_6074462000004540938[46] = 0.0;
   out_6074462000004540938[47] = 0.0;
   out_6074462000004540938[48] = 0.0;
   out_6074462000004540938[49] = 0.0;
   out_6074462000004540938[50] = 1.0;
   out_6074462000004540938[51] = 0.0;
   out_6074462000004540938[52] = 0.0;
   out_6074462000004540938[53] = 0.0;
   out_6074462000004540938[54] = 0.0;
   out_6074462000004540938[55] = 0.0;
   out_6074462000004540938[56] = 0.0;
   out_6074462000004540938[57] = 0.0;
   out_6074462000004540938[58] = 0.0;
   out_6074462000004540938[59] = 0.0;
   out_6074462000004540938[60] = 1.0;
   out_6074462000004540938[61] = 0.0;
   out_6074462000004540938[62] = 0.0;
   out_6074462000004540938[63] = 0.0;
   out_6074462000004540938[64] = 0.0;
   out_6074462000004540938[65] = 0.0;
   out_6074462000004540938[66] = 0.0;
   out_6074462000004540938[67] = 0.0;
   out_6074462000004540938[68] = 0.0;
   out_6074462000004540938[69] = 0.0;
   out_6074462000004540938[70] = 1.0;
   out_6074462000004540938[71] = 0.0;
   out_6074462000004540938[72] = 0.0;
   out_6074462000004540938[73] = 0.0;
   out_6074462000004540938[74] = 0.0;
   out_6074462000004540938[75] = 0.0;
   out_6074462000004540938[76] = 0.0;
   out_6074462000004540938[77] = 0.0;
   out_6074462000004540938[78] = 0.0;
   out_6074462000004540938[79] = 0.0;
   out_6074462000004540938[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_3283645755369338641) {
   out_3283645755369338641[0] = state[0];
   out_3283645755369338641[1] = state[1];
   out_3283645755369338641[2] = state[2];
   out_3283645755369338641[3] = state[3];
   out_3283645755369338641[4] = state[4];
   out_3283645755369338641[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_3283645755369338641[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_3283645755369338641[7] = state[7];
   out_3283645755369338641[8] = state[8];
}
void F_fun(double *state, double dt, double *out_5430520439792361920) {
   out_5430520439792361920[0] = 1;
   out_5430520439792361920[1] = 0;
   out_5430520439792361920[2] = 0;
   out_5430520439792361920[3] = 0;
   out_5430520439792361920[4] = 0;
   out_5430520439792361920[5] = 0;
   out_5430520439792361920[6] = 0;
   out_5430520439792361920[7] = 0;
   out_5430520439792361920[8] = 0;
   out_5430520439792361920[9] = 0;
   out_5430520439792361920[10] = 1;
   out_5430520439792361920[11] = 0;
   out_5430520439792361920[12] = 0;
   out_5430520439792361920[13] = 0;
   out_5430520439792361920[14] = 0;
   out_5430520439792361920[15] = 0;
   out_5430520439792361920[16] = 0;
   out_5430520439792361920[17] = 0;
   out_5430520439792361920[18] = 0;
   out_5430520439792361920[19] = 0;
   out_5430520439792361920[20] = 1;
   out_5430520439792361920[21] = 0;
   out_5430520439792361920[22] = 0;
   out_5430520439792361920[23] = 0;
   out_5430520439792361920[24] = 0;
   out_5430520439792361920[25] = 0;
   out_5430520439792361920[26] = 0;
   out_5430520439792361920[27] = 0;
   out_5430520439792361920[28] = 0;
   out_5430520439792361920[29] = 0;
   out_5430520439792361920[30] = 1;
   out_5430520439792361920[31] = 0;
   out_5430520439792361920[32] = 0;
   out_5430520439792361920[33] = 0;
   out_5430520439792361920[34] = 0;
   out_5430520439792361920[35] = 0;
   out_5430520439792361920[36] = 0;
   out_5430520439792361920[37] = 0;
   out_5430520439792361920[38] = 0;
   out_5430520439792361920[39] = 0;
   out_5430520439792361920[40] = 1;
   out_5430520439792361920[41] = 0;
   out_5430520439792361920[42] = 0;
   out_5430520439792361920[43] = 0;
   out_5430520439792361920[44] = 0;
   out_5430520439792361920[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_5430520439792361920[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_5430520439792361920[47] = -dt*stiffness_front*state[0]/state[1];
   out_5430520439792361920[48] = -dt*stiffness_front*state[0]/state[1];
   out_5430520439792361920[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_5430520439792361920[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_5430520439792361920[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_5430520439792361920[52] = dt*stiffness_front*state[0]/state[1];
   out_5430520439792361920[53] = -9.8100000000000005*dt;
   out_5430520439792361920[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_5430520439792361920[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_5430520439792361920[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_5430520439792361920[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_5430520439792361920[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_5430520439792361920[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_5430520439792361920[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_5430520439792361920[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_5430520439792361920[62] = 0;
   out_5430520439792361920[63] = 0;
   out_5430520439792361920[64] = 0;
   out_5430520439792361920[65] = 0;
   out_5430520439792361920[66] = 0;
   out_5430520439792361920[67] = 0;
   out_5430520439792361920[68] = 0;
   out_5430520439792361920[69] = 0;
   out_5430520439792361920[70] = 1;
   out_5430520439792361920[71] = 0;
   out_5430520439792361920[72] = 0;
   out_5430520439792361920[73] = 0;
   out_5430520439792361920[74] = 0;
   out_5430520439792361920[75] = 0;
   out_5430520439792361920[76] = 0;
   out_5430520439792361920[77] = 0;
   out_5430520439792361920[78] = 0;
   out_5430520439792361920[79] = 0;
   out_5430520439792361920[80] = 1;
}
void h_25(double *state, double *unused, double *out_4228611539623184234) {
   out_4228611539623184234[0] = state[6];
}
void H_25(double *state, double *unused, double *out_1279631157076671829) {
   out_1279631157076671829[0] = 0;
   out_1279631157076671829[1] = 0;
   out_1279631157076671829[2] = 0;
   out_1279631157076671829[3] = 0;
   out_1279631157076671829[4] = 0;
   out_1279631157076671829[5] = 0;
   out_1279631157076671829[6] = 1;
   out_1279631157076671829[7] = 0;
   out_1279631157076671829[8] = 0;
}
void h_24(double *state, double *unused, double *out_1943859227188300060) {
   out_1943859227188300060[0] = state[4];
   out_1943859227188300060[1] = state[5];
}
void H_24(double *state, double *unused, double *out_7939047730563684562) {
   out_7939047730563684562[0] = 0;
   out_7939047730563684562[1] = 0;
   out_7939047730563684562[2] = 0;
   out_7939047730563684562[3] = 0;
   out_7939047730563684562[4] = 1;
   out_7939047730563684562[5] = 0;
   out_7939047730563684562[6] = 0;
   out_7939047730563684562[7] = 0;
   out_7939047730563684562[8] = 0;
   out_7939047730563684562[9] = 0;
   out_7939047730563684562[10] = 0;
   out_7939047730563684562[11] = 0;
   out_7939047730563684562[12] = 0;
   out_7939047730563684562[13] = 0;
   out_7939047730563684562[14] = 1;
   out_7939047730563684562[15] = 0;
   out_7939047730563684562[16] = 0;
   out_7939047730563684562[17] = 0;
}
void h_30(double *state, double *unused, double *out_591162011369161884) {
   out_591162011369161884[0] = state[4];
}
void H_30(double *state, double *unused, double *out_3248065173050936369) {
   out_3248065173050936369[0] = 0;
   out_3248065173050936369[1] = 0;
   out_3248065173050936369[2] = 0;
   out_3248065173050936369[3] = 0;
   out_3248065173050936369[4] = 1;
   out_3248065173050936369[5] = 0;
   out_3248065173050936369[6] = 0;
   out_3248065173050936369[7] = 0;
   out_3248065173050936369[8] = 0;
}
void h_26(double *state, double *unused, double *out_3009907624437015910) {
   out_3009907624437015910[0] = state[7];
}
void H_26(double *state, double *unused, double *out_2461872161797384395) {
   out_2461872161797384395[0] = 0;
   out_2461872161797384395[1] = 0;
   out_2461872161797384395[2] = 0;
   out_2461872161797384395[3] = 0;
   out_2461872161797384395[4] = 0;
   out_2461872161797384395[5] = 0;
   out_2461872161797384395[6] = 0;
   out_2461872161797384395[7] = 1;
   out_2461872161797384395[8] = 0;
}
void h_27(double *state, double *unused, double *out_7265397591067516919) {
   out_7265397591067516919[0] = state[3];
}
void H_27(double *state, double *unused, double *out_5422828484851361280) {
   out_5422828484851361280[0] = 0;
   out_5422828484851361280[1] = 0;
   out_5422828484851361280[2] = 0;
   out_5422828484851361280[3] = 1;
   out_5422828484851361280[4] = 0;
   out_5422828484851361280[5] = 0;
   out_5422828484851361280[6] = 0;
   out_5422828484851361280[7] = 0;
   out_5422828484851361280[8] = 0;
}
void h_29(double *state, double *unused, double *out_6990203528783011030) {
   out_6990203528783011030[0] = state[1];
}
void H_29(double *state, double *unused, double *out_2737833828736544185) {
   out_2737833828736544185[0] = 0;
   out_2737833828736544185[1] = 1;
   out_2737833828736544185[2] = 0;
   out_2737833828736544185[3] = 0;
   out_2737833828736544185[4] = 0;
   out_2737833828736544185[5] = 0;
   out_2737833828736544185[6] = 0;
   out_2737833828736544185[7] = 0;
   out_2737833828736544185[8] = 0;
}
void h_28(double *state, double *unused, double *out_2643211561611408605) {
   out_2643211561611408605[0] = state[0];
}
void H_28(double *state, double *unused, double *out_7820232845806074759) {
   out_7820232845806074759[0] = 1;
   out_7820232845806074759[1] = 0;
   out_7820232845806074759[2] = 0;
   out_7820232845806074759[3] = 0;
   out_7820232845806074759[4] = 0;
   out_7820232845806074759[5] = 0;
   out_7820232845806074759[6] = 0;
   out_7820232845806074759[7] = 0;
   out_7820232845806074759[8] = 0;
}
void h_31(double *state, double *unused, double *out_6336859883332318197) {
   out_6336859883332318197[0] = state[8];
}
void H_31(double *state, double *unused, double *out_3088080264030735871) {
   out_3088080264030735871[0] = 0;
   out_3088080264030735871[1] = 0;
   out_3088080264030735871[2] = 0;
   out_3088080264030735871[3] = 0;
   out_3088080264030735871[4] = 0;
   out_3088080264030735871[5] = 0;
   out_3088080264030735871[6] = 0;
   out_3088080264030735871[7] = 0;
   out_3088080264030735871[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_8412691006969585958) {
  err_fun(nom_x, delta_x, out_8412691006969585958);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_5243707071376149002) {
  inv_err_fun(nom_x, true_x, out_5243707071376149002);
}
void car_H_mod_fun(double *state, double *out_6074462000004540938) {
  H_mod_fun(state, out_6074462000004540938);
}
void car_f_fun(double *state, double dt, double *out_3283645755369338641) {
  f_fun(state,  dt, out_3283645755369338641);
}
void car_F_fun(double *state, double dt, double *out_5430520439792361920) {
  F_fun(state,  dt, out_5430520439792361920);
}
void car_h_25(double *state, double *unused, double *out_4228611539623184234) {
  h_25(state, unused, out_4228611539623184234);
}
void car_H_25(double *state, double *unused, double *out_1279631157076671829) {
  H_25(state, unused, out_1279631157076671829);
}
void car_h_24(double *state, double *unused, double *out_1943859227188300060) {
  h_24(state, unused, out_1943859227188300060);
}
void car_H_24(double *state, double *unused, double *out_7939047730563684562) {
  H_24(state, unused, out_7939047730563684562);
}
void car_h_30(double *state, double *unused, double *out_591162011369161884) {
  h_30(state, unused, out_591162011369161884);
}
void car_H_30(double *state, double *unused, double *out_3248065173050936369) {
  H_30(state, unused, out_3248065173050936369);
}
void car_h_26(double *state, double *unused, double *out_3009907624437015910) {
  h_26(state, unused, out_3009907624437015910);
}
void car_H_26(double *state, double *unused, double *out_2461872161797384395) {
  H_26(state, unused, out_2461872161797384395);
}
void car_h_27(double *state, double *unused, double *out_7265397591067516919) {
  h_27(state, unused, out_7265397591067516919);
}
void car_H_27(double *state, double *unused, double *out_5422828484851361280) {
  H_27(state, unused, out_5422828484851361280);
}
void car_h_29(double *state, double *unused, double *out_6990203528783011030) {
  h_29(state, unused, out_6990203528783011030);
}
void car_H_29(double *state, double *unused, double *out_2737833828736544185) {
  H_29(state, unused, out_2737833828736544185);
}
void car_h_28(double *state, double *unused, double *out_2643211561611408605) {
  h_28(state, unused, out_2643211561611408605);
}
void car_H_28(double *state, double *unused, double *out_7820232845806074759) {
  H_28(state, unused, out_7820232845806074759);
}
void car_h_31(double *state, double *unused, double *out_6336859883332318197) {
  h_31(state, unused, out_6336859883332318197);
}
void car_H_31(double *state, double *unused, double *out_3088080264030735871) {
  H_31(state, unused, out_3088080264030735871);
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
