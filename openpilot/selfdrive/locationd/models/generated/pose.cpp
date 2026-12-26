#include "pose.h"

namespace {
#define DIM 18
#define EDIM 18
#define MEDIM 18
typedef void (*Hfun)(double *, double *, double *);
const static double MAHA_THRESH_4 = 7.814727903251177;
const static double MAHA_THRESH_10 = 7.814727903251177;
const static double MAHA_THRESH_13 = 7.814727903251177;
const static double MAHA_THRESH_14 = 7.814727903251177;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_6397418813047381617) {
   out_6397418813047381617[0] = delta_x[0] + nom_x[0];
   out_6397418813047381617[1] = delta_x[1] + nom_x[1];
   out_6397418813047381617[2] = delta_x[2] + nom_x[2];
   out_6397418813047381617[3] = delta_x[3] + nom_x[3];
   out_6397418813047381617[4] = delta_x[4] + nom_x[4];
   out_6397418813047381617[5] = delta_x[5] + nom_x[5];
   out_6397418813047381617[6] = delta_x[6] + nom_x[6];
   out_6397418813047381617[7] = delta_x[7] + nom_x[7];
   out_6397418813047381617[8] = delta_x[8] + nom_x[8];
   out_6397418813047381617[9] = delta_x[9] + nom_x[9];
   out_6397418813047381617[10] = delta_x[10] + nom_x[10];
   out_6397418813047381617[11] = delta_x[11] + nom_x[11];
   out_6397418813047381617[12] = delta_x[12] + nom_x[12];
   out_6397418813047381617[13] = delta_x[13] + nom_x[13];
   out_6397418813047381617[14] = delta_x[14] + nom_x[14];
   out_6397418813047381617[15] = delta_x[15] + nom_x[15];
   out_6397418813047381617[16] = delta_x[16] + nom_x[16];
   out_6397418813047381617[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_766636689638972749) {
   out_766636689638972749[0] = -nom_x[0] + true_x[0];
   out_766636689638972749[1] = -nom_x[1] + true_x[1];
   out_766636689638972749[2] = -nom_x[2] + true_x[2];
   out_766636689638972749[3] = -nom_x[3] + true_x[3];
   out_766636689638972749[4] = -nom_x[4] + true_x[4];
   out_766636689638972749[5] = -nom_x[5] + true_x[5];
   out_766636689638972749[6] = -nom_x[6] + true_x[6];
   out_766636689638972749[7] = -nom_x[7] + true_x[7];
   out_766636689638972749[8] = -nom_x[8] + true_x[8];
   out_766636689638972749[9] = -nom_x[9] + true_x[9];
   out_766636689638972749[10] = -nom_x[10] + true_x[10];
   out_766636689638972749[11] = -nom_x[11] + true_x[11];
   out_766636689638972749[12] = -nom_x[12] + true_x[12];
   out_766636689638972749[13] = -nom_x[13] + true_x[13];
   out_766636689638972749[14] = -nom_x[14] + true_x[14];
   out_766636689638972749[15] = -nom_x[15] + true_x[15];
   out_766636689638972749[16] = -nom_x[16] + true_x[16];
   out_766636689638972749[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_3095396806067235660) {
   out_3095396806067235660[0] = 1.0;
   out_3095396806067235660[1] = 0.0;
   out_3095396806067235660[2] = 0.0;
   out_3095396806067235660[3] = 0.0;
   out_3095396806067235660[4] = 0.0;
   out_3095396806067235660[5] = 0.0;
   out_3095396806067235660[6] = 0.0;
   out_3095396806067235660[7] = 0.0;
   out_3095396806067235660[8] = 0.0;
   out_3095396806067235660[9] = 0.0;
   out_3095396806067235660[10] = 0.0;
   out_3095396806067235660[11] = 0.0;
   out_3095396806067235660[12] = 0.0;
   out_3095396806067235660[13] = 0.0;
   out_3095396806067235660[14] = 0.0;
   out_3095396806067235660[15] = 0.0;
   out_3095396806067235660[16] = 0.0;
   out_3095396806067235660[17] = 0.0;
   out_3095396806067235660[18] = 0.0;
   out_3095396806067235660[19] = 1.0;
   out_3095396806067235660[20] = 0.0;
   out_3095396806067235660[21] = 0.0;
   out_3095396806067235660[22] = 0.0;
   out_3095396806067235660[23] = 0.0;
   out_3095396806067235660[24] = 0.0;
   out_3095396806067235660[25] = 0.0;
   out_3095396806067235660[26] = 0.0;
   out_3095396806067235660[27] = 0.0;
   out_3095396806067235660[28] = 0.0;
   out_3095396806067235660[29] = 0.0;
   out_3095396806067235660[30] = 0.0;
   out_3095396806067235660[31] = 0.0;
   out_3095396806067235660[32] = 0.0;
   out_3095396806067235660[33] = 0.0;
   out_3095396806067235660[34] = 0.0;
   out_3095396806067235660[35] = 0.0;
   out_3095396806067235660[36] = 0.0;
   out_3095396806067235660[37] = 0.0;
   out_3095396806067235660[38] = 1.0;
   out_3095396806067235660[39] = 0.0;
   out_3095396806067235660[40] = 0.0;
   out_3095396806067235660[41] = 0.0;
   out_3095396806067235660[42] = 0.0;
   out_3095396806067235660[43] = 0.0;
   out_3095396806067235660[44] = 0.0;
   out_3095396806067235660[45] = 0.0;
   out_3095396806067235660[46] = 0.0;
   out_3095396806067235660[47] = 0.0;
   out_3095396806067235660[48] = 0.0;
   out_3095396806067235660[49] = 0.0;
   out_3095396806067235660[50] = 0.0;
   out_3095396806067235660[51] = 0.0;
   out_3095396806067235660[52] = 0.0;
   out_3095396806067235660[53] = 0.0;
   out_3095396806067235660[54] = 0.0;
   out_3095396806067235660[55] = 0.0;
   out_3095396806067235660[56] = 0.0;
   out_3095396806067235660[57] = 1.0;
   out_3095396806067235660[58] = 0.0;
   out_3095396806067235660[59] = 0.0;
   out_3095396806067235660[60] = 0.0;
   out_3095396806067235660[61] = 0.0;
   out_3095396806067235660[62] = 0.0;
   out_3095396806067235660[63] = 0.0;
   out_3095396806067235660[64] = 0.0;
   out_3095396806067235660[65] = 0.0;
   out_3095396806067235660[66] = 0.0;
   out_3095396806067235660[67] = 0.0;
   out_3095396806067235660[68] = 0.0;
   out_3095396806067235660[69] = 0.0;
   out_3095396806067235660[70] = 0.0;
   out_3095396806067235660[71] = 0.0;
   out_3095396806067235660[72] = 0.0;
   out_3095396806067235660[73] = 0.0;
   out_3095396806067235660[74] = 0.0;
   out_3095396806067235660[75] = 0.0;
   out_3095396806067235660[76] = 1.0;
   out_3095396806067235660[77] = 0.0;
   out_3095396806067235660[78] = 0.0;
   out_3095396806067235660[79] = 0.0;
   out_3095396806067235660[80] = 0.0;
   out_3095396806067235660[81] = 0.0;
   out_3095396806067235660[82] = 0.0;
   out_3095396806067235660[83] = 0.0;
   out_3095396806067235660[84] = 0.0;
   out_3095396806067235660[85] = 0.0;
   out_3095396806067235660[86] = 0.0;
   out_3095396806067235660[87] = 0.0;
   out_3095396806067235660[88] = 0.0;
   out_3095396806067235660[89] = 0.0;
   out_3095396806067235660[90] = 0.0;
   out_3095396806067235660[91] = 0.0;
   out_3095396806067235660[92] = 0.0;
   out_3095396806067235660[93] = 0.0;
   out_3095396806067235660[94] = 0.0;
   out_3095396806067235660[95] = 1.0;
   out_3095396806067235660[96] = 0.0;
   out_3095396806067235660[97] = 0.0;
   out_3095396806067235660[98] = 0.0;
   out_3095396806067235660[99] = 0.0;
   out_3095396806067235660[100] = 0.0;
   out_3095396806067235660[101] = 0.0;
   out_3095396806067235660[102] = 0.0;
   out_3095396806067235660[103] = 0.0;
   out_3095396806067235660[104] = 0.0;
   out_3095396806067235660[105] = 0.0;
   out_3095396806067235660[106] = 0.0;
   out_3095396806067235660[107] = 0.0;
   out_3095396806067235660[108] = 0.0;
   out_3095396806067235660[109] = 0.0;
   out_3095396806067235660[110] = 0.0;
   out_3095396806067235660[111] = 0.0;
   out_3095396806067235660[112] = 0.0;
   out_3095396806067235660[113] = 0.0;
   out_3095396806067235660[114] = 1.0;
   out_3095396806067235660[115] = 0.0;
   out_3095396806067235660[116] = 0.0;
   out_3095396806067235660[117] = 0.0;
   out_3095396806067235660[118] = 0.0;
   out_3095396806067235660[119] = 0.0;
   out_3095396806067235660[120] = 0.0;
   out_3095396806067235660[121] = 0.0;
   out_3095396806067235660[122] = 0.0;
   out_3095396806067235660[123] = 0.0;
   out_3095396806067235660[124] = 0.0;
   out_3095396806067235660[125] = 0.0;
   out_3095396806067235660[126] = 0.0;
   out_3095396806067235660[127] = 0.0;
   out_3095396806067235660[128] = 0.0;
   out_3095396806067235660[129] = 0.0;
   out_3095396806067235660[130] = 0.0;
   out_3095396806067235660[131] = 0.0;
   out_3095396806067235660[132] = 0.0;
   out_3095396806067235660[133] = 1.0;
   out_3095396806067235660[134] = 0.0;
   out_3095396806067235660[135] = 0.0;
   out_3095396806067235660[136] = 0.0;
   out_3095396806067235660[137] = 0.0;
   out_3095396806067235660[138] = 0.0;
   out_3095396806067235660[139] = 0.0;
   out_3095396806067235660[140] = 0.0;
   out_3095396806067235660[141] = 0.0;
   out_3095396806067235660[142] = 0.0;
   out_3095396806067235660[143] = 0.0;
   out_3095396806067235660[144] = 0.0;
   out_3095396806067235660[145] = 0.0;
   out_3095396806067235660[146] = 0.0;
   out_3095396806067235660[147] = 0.0;
   out_3095396806067235660[148] = 0.0;
   out_3095396806067235660[149] = 0.0;
   out_3095396806067235660[150] = 0.0;
   out_3095396806067235660[151] = 0.0;
   out_3095396806067235660[152] = 1.0;
   out_3095396806067235660[153] = 0.0;
   out_3095396806067235660[154] = 0.0;
   out_3095396806067235660[155] = 0.0;
   out_3095396806067235660[156] = 0.0;
   out_3095396806067235660[157] = 0.0;
   out_3095396806067235660[158] = 0.0;
   out_3095396806067235660[159] = 0.0;
   out_3095396806067235660[160] = 0.0;
   out_3095396806067235660[161] = 0.0;
   out_3095396806067235660[162] = 0.0;
   out_3095396806067235660[163] = 0.0;
   out_3095396806067235660[164] = 0.0;
   out_3095396806067235660[165] = 0.0;
   out_3095396806067235660[166] = 0.0;
   out_3095396806067235660[167] = 0.0;
   out_3095396806067235660[168] = 0.0;
   out_3095396806067235660[169] = 0.0;
   out_3095396806067235660[170] = 0.0;
   out_3095396806067235660[171] = 1.0;
   out_3095396806067235660[172] = 0.0;
   out_3095396806067235660[173] = 0.0;
   out_3095396806067235660[174] = 0.0;
   out_3095396806067235660[175] = 0.0;
   out_3095396806067235660[176] = 0.0;
   out_3095396806067235660[177] = 0.0;
   out_3095396806067235660[178] = 0.0;
   out_3095396806067235660[179] = 0.0;
   out_3095396806067235660[180] = 0.0;
   out_3095396806067235660[181] = 0.0;
   out_3095396806067235660[182] = 0.0;
   out_3095396806067235660[183] = 0.0;
   out_3095396806067235660[184] = 0.0;
   out_3095396806067235660[185] = 0.0;
   out_3095396806067235660[186] = 0.0;
   out_3095396806067235660[187] = 0.0;
   out_3095396806067235660[188] = 0.0;
   out_3095396806067235660[189] = 0.0;
   out_3095396806067235660[190] = 1.0;
   out_3095396806067235660[191] = 0.0;
   out_3095396806067235660[192] = 0.0;
   out_3095396806067235660[193] = 0.0;
   out_3095396806067235660[194] = 0.0;
   out_3095396806067235660[195] = 0.0;
   out_3095396806067235660[196] = 0.0;
   out_3095396806067235660[197] = 0.0;
   out_3095396806067235660[198] = 0.0;
   out_3095396806067235660[199] = 0.0;
   out_3095396806067235660[200] = 0.0;
   out_3095396806067235660[201] = 0.0;
   out_3095396806067235660[202] = 0.0;
   out_3095396806067235660[203] = 0.0;
   out_3095396806067235660[204] = 0.0;
   out_3095396806067235660[205] = 0.0;
   out_3095396806067235660[206] = 0.0;
   out_3095396806067235660[207] = 0.0;
   out_3095396806067235660[208] = 0.0;
   out_3095396806067235660[209] = 1.0;
   out_3095396806067235660[210] = 0.0;
   out_3095396806067235660[211] = 0.0;
   out_3095396806067235660[212] = 0.0;
   out_3095396806067235660[213] = 0.0;
   out_3095396806067235660[214] = 0.0;
   out_3095396806067235660[215] = 0.0;
   out_3095396806067235660[216] = 0.0;
   out_3095396806067235660[217] = 0.0;
   out_3095396806067235660[218] = 0.0;
   out_3095396806067235660[219] = 0.0;
   out_3095396806067235660[220] = 0.0;
   out_3095396806067235660[221] = 0.0;
   out_3095396806067235660[222] = 0.0;
   out_3095396806067235660[223] = 0.0;
   out_3095396806067235660[224] = 0.0;
   out_3095396806067235660[225] = 0.0;
   out_3095396806067235660[226] = 0.0;
   out_3095396806067235660[227] = 0.0;
   out_3095396806067235660[228] = 1.0;
   out_3095396806067235660[229] = 0.0;
   out_3095396806067235660[230] = 0.0;
   out_3095396806067235660[231] = 0.0;
   out_3095396806067235660[232] = 0.0;
   out_3095396806067235660[233] = 0.0;
   out_3095396806067235660[234] = 0.0;
   out_3095396806067235660[235] = 0.0;
   out_3095396806067235660[236] = 0.0;
   out_3095396806067235660[237] = 0.0;
   out_3095396806067235660[238] = 0.0;
   out_3095396806067235660[239] = 0.0;
   out_3095396806067235660[240] = 0.0;
   out_3095396806067235660[241] = 0.0;
   out_3095396806067235660[242] = 0.0;
   out_3095396806067235660[243] = 0.0;
   out_3095396806067235660[244] = 0.0;
   out_3095396806067235660[245] = 0.0;
   out_3095396806067235660[246] = 0.0;
   out_3095396806067235660[247] = 1.0;
   out_3095396806067235660[248] = 0.0;
   out_3095396806067235660[249] = 0.0;
   out_3095396806067235660[250] = 0.0;
   out_3095396806067235660[251] = 0.0;
   out_3095396806067235660[252] = 0.0;
   out_3095396806067235660[253] = 0.0;
   out_3095396806067235660[254] = 0.0;
   out_3095396806067235660[255] = 0.0;
   out_3095396806067235660[256] = 0.0;
   out_3095396806067235660[257] = 0.0;
   out_3095396806067235660[258] = 0.0;
   out_3095396806067235660[259] = 0.0;
   out_3095396806067235660[260] = 0.0;
   out_3095396806067235660[261] = 0.0;
   out_3095396806067235660[262] = 0.0;
   out_3095396806067235660[263] = 0.0;
   out_3095396806067235660[264] = 0.0;
   out_3095396806067235660[265] = 0.0;
   out_3095396806067235660[266] = 1.0;
   out_3095396806067235660[267] = 0.0;
   out_3095396806067235660[268] = 0.0;
   out_3095396806067235660[269] = 0.0;
   out_3095396806067235660[270] = 0.0;
   out_3095396806067235660[271] = 0.0;
   out_3095396806067235660[272] = 0.0;
   out_3095396806067235660[273] = 0.0;
   out_3095396806067235660[274] = 0.0;
   out_3095396806067235660[275] = 0.0;
   out_3095396806067235660[276] = 0.0;
   out_3095396806067235660[277] = 0.0;
   out_3095396806067235660[278] = 0.0;
   out_3095396806067235660[279] = 0.0;
   out_3095396806067235660[280] = 0.0;
   out_3095396806067235660[281] = 0.0;
   out_3095396806067235660[282] = 0.0;
   out_3095396806067235660[283] = 0.0;
   out_3095396806067235660[284] = 0.0;
   out_3095396806067235660[285] = 1.0;
   out_3095396806067235660[286] = 0.0;
   out_3095396806067235660[287] = 0.0;
   out_3095396806067235660[288] = 0.0;
   out_3095396806067235660[289] = 0.0;
   out_3095396806067235660[290] = 0.0;
   out_3095396806067235660[291] = 0.0;
   out_3095396806067235660[292] = 0.0;
   out_3095396806067235660[293] = 0.0;
   out_3095396806067235660[294] = 0.0;
   out_3095396806067235660[295] = 0.0;
   out_3095396806067235660[296] = 0.0;
   out_3095396806067235660[297] = 0.0;
   out_3095396806067235660[298] = 0.0;
   out_3095396806067235660[299] = 0.0;
   out_3095396806067235660[300] = 0.0;
   out_3095396806067235660[301] = 0.0;
   out_3095396806067235660[302] = 0.0;
   out_3095396806067235660[303] = 0.0;
   out_3095396806067235660[304] = 1.0;
   out_3095396806067235660[305] = 0.0;
   out_3095396806067235660[306] = 0.0;
   out_3095396806067235660[307] = 0.0;
   out_3095396806067235660[308] = 0.0;
   out_3095396806067235660[309] = 0.0;
   out_3095396806067235660[310] = 0.0;
   out_3095396806067235660[311] = 0.0;
   out_3095396806067235660[312] = 0.0;
   out_3095396806067235660[313] = 0.0;
   out_3095396806067235660[314] = 0.0;
   out_3095396806067235660[315] = 0.0;
   out_3095396806067235660[316] = 0.0;
   out_3095396806067235660[317] = 0.0;
   out_3095396806067235660[318] = 0.0;
   out_3095396806067235660[319] = 0.0;
   out_3095396806067235660[320] = 0.0;
   out_3095396806067235660[321] = 0.0;
   out_3095396806067235660[322] = 0.0;
   out_3095396806067235660[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_4819082018847461076) {
   out_4819082018847461076[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_4819082018847461076[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_4819082018847461076[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_4819082018847461076[3] = dt*state[12] + state[3];
   out_4819082018847461076[4] = dt*state[13] + state[4];
   out_4819082018847461076[5] = dt*state[14] + state[5];
   out_4819082018847461076[6] = state[6];
   out_4819082018847461076[7] = state[7];
   out_4819082018847461076[8] = state[8];
   out_4819082018847461076[9] = state[9];
   out_4819082018847461076[10] = state[10];
   out_4819082018847461076[11] = state[11];
   out_4819082018847461076[12] = state[12];
   out_4819082018847461076[13] = state[13];
   out_4819082018847461076[14] = state[14];
   out_4819082018847461076[15] = state[15];
   out_4819082018847461076[16] = state[16];
   out_4819082018847461076[17] = state[17];
}
void F_fun(double *state, double dt, double *out_2551043500201602029) {
   out_2551043500201602029[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2551043500201602029[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2551043500201602029[2] = 0;
   out_2551043500201602029[3] = 0;
   out_2551043500201602029[4] = 0;
   out_2551043500201602029[5] = 0;
   out_2551043500201602029[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2551043500201602029[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2551043500201602029[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2551043500201602029[9] = 0;
   out_2551043500201602029[10] = 0;
   out_2551043500201602029[11] = 0;
   out_2551043500201602029[12] = 0;
   out_2551043500201602029[13] = 0;
   out_2551043500201602029[14] = 0;
   out_2551043500201602029[15] = 0;
   out_2551043500201602029[16] = 0;
   out_2551043500201602029[17] = 0;
   out_2551043500201602029[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2551043500201602029[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2551043500201602029[20] = 0;
   out_2551043500201602029[21] = 0;
   out_2551043500201602029[22] = 0;
   out_2551043500201602029[23] = 0;
   out_2551043500201602029[24] = 0;
   out_2551043500201602029[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2551043500201602029[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2551043500201602029[27] = 0;
   out_2551043500201602029[28] = 0;
   out_2551043500201602029[29] = 0;
   out_2551043500201602029[30] = 0;
   out_2551043500201602029[31] = 0;
   out_2551043500201602029[32] = 0;
   out_2551043500201602029[33] = 0;
   out_2551043500201602029[34] = 0;
   out_2551043500201602029[35] = 0;
   out_2551043500201602029[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2551043500201602029[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2551043500201602029[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2551043500201602029[39] = 0;
   out_2551043500201602029[40] = 0;
   out_2551043500201602029[41] = 0;
   out_2551043500201602029[42] = 0;
   out_2551043500201602029[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2551043500201602029[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2551043500201602029[45] = 0;
   out_2551043500201602029[46] = 0;
   out_2551043500201602029[47] = 0;
   out_2551043500201602029[48] = 0;
   out_2551043500201602029[49] = 0;
   out_2551043500201602029[50] = 0;
   out_2551043500201602029[51] = 0;
   out_2551043500201602029[52] = 0;
   out_2551043500201602029[53] = 0;
   out_2551043500201602029[54] = 0;
   out_2551043500201602029[55] = 0;
   out_2551043500201602029[56] = 0;
   out_2551043500201602029[57] = 1;
   out_2551043500201602029[58] = 0;
   out_2551043500201602029[59] = 0;
   out_2551043500201602029[60] = 0;
   out_2551043500201602029[61] = 0;
   out_2551043500201602029[62] = 0;
   out_2551043500201602029[63] = 0;
   out_2551043500201602029[64] = 0;
   out_2551043500201602029[65] = 0;
   out_2551043500201602029[66] = dt;
   out_2551043500201602029[67] = 0;
   out_2551043500201602029[68] = 0;
   out_2551043500201602029[69] = 0;
   out_2551043500201602029[70] = 0;
   out_2551043500201602029[71] = 0;
   out_2551043500201602029[72] = 0;
   out_2551043500201602029[73] = 0;
   out_2551043500201602029[74] = 0;
   out_2551043500201602029[75] = 0;
   out_2551043500201602029[76] = 1;
   out_2551043500201602029[77] = 0;
   out_2551043500201602029[78] = 0;
   out_2551043500201602029[79] = 0;
   out_2551043500201602029[80] = 0;
   out_2551043500201602029[81] = 0;
   out_2551043500201602029[82] = 0;
   out_2551043500201602029[83] = 0;
   out_2551043500201602029[84] = 0;
   out_2551043500201602029[85] = dt;
   out_2551043500201602029[86] = 0;
   out_2551043500201602029[87] = 0;
   out_2551043500201602029[88] = 0;
   out_2551043500201602029[89] = 0;
   out_2551043500201602029[90] = 0;
   out_2551043500201602029[91] = 0;
   out_2551043500201602029[92] = 0;
   out_2551043500201602029[93] = 0;
   out_2551043500201602029[94] = 0;
   out_2551043500201602029[95] = 1;
   out_2551043500201602029[96] = 0;
   out_2551043500201602029[97] = 0;
   out_2551043500201602029[98] = 0;
   out_2551043500201602029[99] = 0;
   out_2551043500201602029[100] = 0;
   out_2551043500201602029[101] = 0;
   out_2551043500201602029[102] = 0;
   out_2551043500201602029[103] = 0;
   out_2551043500201602029[104] = dt;
   out_2551043500201602029[105] = 0;
   out_2551043500201602029[106] = 0;
   out_2551043500201602029[107] = 0;
   out_2551043500201602029[108] = 0;
   out_2551043500201602029[109] = 0;
   out_2551043500201602029[110] = 0;
   out_2551043500201602029[111] = 0;
   out_2551043500201602029[112] = 0;
   out_2551043500201602029[113] = 0;
   out_2551043500201602029[114] = 1;
   out_2551043500201602029[115] = 0;
   out_2551043500201602029[116] = 0;
   out_2551043500201602029[117] = 0;
   out_2551043500201602029[118] = 0;
   out_2551043500201602029[119] = 0;
   out_2551043500201602029[120] = 0;
   out_2551043500201602029[121] = 0;
   out_2551043500201602029[122] = 0;
   out_2551043500201602029[123] = 0;
   out_2551043500201602029[124] = 0;
   out_2551043500201602029[125] = 0;
   out_2551043500201602029[126] = 0;
   out_2551043500201602029[127] = 0;
   out_2551043500201602029[128] = 0;
   out_2551043500201602029[129] = 0;
   out_2551043500201602029[130] = 0;
   out_2551043500201602029[131] = 0;
   out_2551043500201602029[132] = 0;
   out_2551043500201602029[133] = 1;
   out_2551043500201602029[134] = 0;
   out_2551043500201602029[135] = 0;
   out_2551043500201602029[136] = 0;
   out_2551043500201602029[137] = 0;
   out_2551043500201602029[138] = 0;
   out_2551043500201602029[139] = 0;
   out_2551043500201602029[140] = 0;
   out_2551043500201602029[141] = 0;
   out_2551043500201602029[142] = 0;
   out_2551043500201602029[143] = 0;
   out_2551043500201602029[144] = 0;
   out_2551043500201602029[145] = 0;
   out_2551043500201602029[146] = 0;
   out_2551043500201602029[147] = 0;
   out_2551043500201602029[148] = 0;
   out_2551043500201602029[149] = 0;
   out_2551043500201602029[150] = 0;
   out_2551043500201602029[151] = 0;
   out_2551043500201602029[152] = 1;
   out_2551043500201602029[153] = 0;
   out_2551043500201602029[154] = 0;
   out_2551043500201602029[155] = 0;
   out_2551043500201602029[156] = 0;
   out_2551043500201602029[157] = 0;
   out_2551043500201602029[158] = 0;
   out_2551043500201602029[159] = 0;
   out_2551043500201602029[160] = 0;
   out_2551043500201602029[161] = 0;
   out_2551043500201602029[162] = 0;
   out_2551043500201602029[163] = 0;
   out_2551043500201602029[164] = 0;
   out_2551043500201602029[165] = 0;
   out_2551043500201602029[166] = 0;
   out_2551043500201602029[167] = 0;
   out_2551043500201602029[168] = 0;
   out_2551043500201602029[169] = 0;
   out_2551043500201602029[170] = 0;
   out_2551043500201602029[171] = 1;
   out_2551043500201602029[172] = 0;
   out_2551043500201602029[173] = 0;
   out_2551043500201602029[174] = 0;
   out_2551043500201602029[175] = 0;
   out_2551043500201602029[176] = 0;
   out_2551043500201602029[177] = 0;
   out_2551043500201602029[178] = 0;
   out_2551043500201602029[179] = 0;
   out_2551043500201602029[180] = 0;
   out_2551043500201602029[181] = 0;
   out_2551043500201602029[182] = 0;
   out_2551043500201602029[183] = 0;
   out_2551043500201602029[184] = 0;
   out_2551043500201602029[185] = 0;
   out_2551043500201602029[186] = 0;
   out_2551043500201602029[187] = 0;
   out_2551043500201602029[188] = 0;
   out_2551043500201602029[189] = 0;
   out_2551043500201602029[190] = 1;
   out_2551043500201602029[191] = 0;
   out_2551043500201602029[192] = 0;
   out_2551043500201602029[193] = 0;
   out_2551043500201602029[194] = 0;
   out_2551043500201602029[195] = 0;
   out_2551043500201602029[196] = 0;
   out_2551043500201602029[197] = 0;
   out_2551043500201602029[198] = 0;
   out_2551043500201602029[199] = 0;
   out_2551043500201602029[200] = 0;
   out_2551043500201602029[201] = 0;
   out_2551043500201602029[202] = 0;
   out_2551043500201602029[203] = 0;
   out_2551043500201602029[204] = 0;
   out_2551043500201602029[205] = 0;
   out_2551043500201602029[206] = 0;
   out_2551043500201602029[207] = 0;
   out_2551043500201602029[208] = 0;
   out_2551043500201602029[209] = 1;
   out_2551043500201602029[210] = 0;
   out_2551043500201602029[211] = 0;
   out_2551043500201602029[212] = 0;
   out_2551043500201602029[213] = 0;
   out_2551043500201602029[214] = 0;
   out_2551043500201602029[215] = 0;
   out_2551043500201602029[216] = 0;
   out_2551043500201602029[217] = 0;
   out_2551043500201602029[218] = 0;
   out_2551043500201602029[219] = 0;
   out_2551043500201602029[220] = 0;
   out_2551043500201602029[221] = 0;
   out_2551043500201602029[222] = 0;
   out_2551043500201602029[223] = 0;
   out_2551043500201602029[224] = 0;
   out_2551043500201602029[225] = 0;
   out_2551043500201602029[226] = 0;
   out_2551043500201602029[227] = 0;
   out_2551043500201602029[228] = 1;
   out_2551043500201602029[229] = 0;
   out_2551043500201602029[230] = 0;
   out_2551043500201602029[231] = 0;
   out_2551043500201602029[232] = 0;
   out_2551043500201602029[233] = 0;
   out_2551043500201602029[234] = 0;
   out_2551043500201602029[235] = 0;
   out_2551043500201602029[236] = 0;
   out_2551043500201602029[237] = 0;
   out_2551043500201602029[238] = 0;
   out_2551043500201602029[239] = 0;
   out_2551043500201602029[240] = 0;
   out_2551043500201602029[241] = 0;
   out_2551043500201602029[242] = 0;
   out_2551043500201602029[243] = 0;
   out_2551043500201602029[244] = 0;
   out_2551043500201602029[245] = 0;
   out_2551043500201602029[246] = 0;
   out_2551043500201602029[247] = 1;
   out_2551043500201602029[248] = 0;
   out_2551043500201602029[249] = 0;
   out_2551043500201602029[250] = 0;
   out_2551043500201602029[251] = 0;
   out_2551043500201602029[252] = 0;
   out_2551043500201602029[253] = 0;
   out_2551043500201602029[254] = 0;
   out_2551043500201602029[255] = 0;
   out_2551043500201602029[256] = 0;
   out_2551043500201602029[257] = 0;
   out_2551043500201602029[258] = 0;
   out_2551043500201602029[259] = 0;
   out_2551043500201602029[260] = 0;
   out_2551043500201602029[261] = 0;
   out_2551043500201602029[262] = 0;
   out_2551043500201602029[263] = 0;
   out_2551043500201602029[264] = 0;
   out_2551043500201602029[265] = 0;
   out_2551043500201602029[266] = 1;
   out_2551043500201602029[267] = 0;
   out_2551043500201602029[268] = 0;
   out_2551043500201602029[269] = 0;
   out_2551043500201602029[270] = 0;
   out_2551043500201602029[271] = 0;
   out_2551043500201602029[272] = 0;
   out_2551043500201602029[273] = 0;
   out_2551043500201602029[274] = 0;
   out_2551043500201602029[275] = 0;
   out_2551043500201602029[276] = 0;
   out_2551043500201602029[277] = 0;
   out_2551043500201602029[278] = 0;
   out_2551043500201602029[279] = 0;
   out_2551043500201602029[280] = 0;
   out_2551043500201602029[281] = 0;
   out_2551043500201602029[282] = 0;
   out_2551043500201602029[283] = 0;
   out_2551043500201602029[284] = 0;
   out_2551043500201602029[285] = 1;
   out_2551043500201602029[286] = 0;
   out_2551043500201602029[287] = 0;
   out_2551043500201602029[288] = 0;
   out_2551043500201602029[289] = 0;
   out_2551043500201602029[290] = 0;
   out_2551043500201602029[291] = 0;
   out_2551043500201602029[292] = 0;
   out_2551043500201602029[293] = 0;
   out_2551043500201602029[294] = 0;
   out_2551043500201602029[295] = 0;
   out_2551043500201602029[296] = 0;
   out_2551043500201602029[297] = 0;
   out_2551043500201602029[298] = 0;
   out_2551043500201602029[299] = 0;
   out_2551043500201602029[300] = 0;
   out_2551043500201602029[301] = 0;
   out_2551043500201602029[302] = 0;
   out_2551043500201602029[303] = 0;
   out_2551043500201602029[304] = 1;
   out_2551043500201602029[305] = 0;
   out_2551043500201602029[306] = 0;
   out_2551043500201602029[307] = 0;
   out_2551043500201602029[308] = 0;
   out_2551043500201602029[309] = 0;
   out_2551043500201602029[310] = 0;
   out_2551043500201602029[311] = 0;
   out_2551043500201602029[312] = 0;
   out_2551043500201602029[313] = 0;
   out_2551043500201602029[314] = 0;
   out_2551043500201602029[315] = 0;
   out_2551043500201602029[316] = 0;
   out_2551043500201602029[317] = 0;
   out_2551043500201602029[318] = 0;
   out_2551043500201602029[319] = 0;
   out_2551043500201602029[320] = 0;
   out_2551043500201602029[321] = 0;
   out_2551043500201602029[322] = 0;
   out_2551043500201602029[323] = 1;
}
void h_4(double *state, double *unused, double *out_2847846743372523084) {
   out_2847846743372523084[0] = state[6] + state[9];
   out_2847846743372523084[1] = state[7] + state[10];
   out_2847846743372523084[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_8943478612819194381) {
   out_8943478612819194381[0] = 0;
   out_8943478612819194381[1] = 0;
   out_8943478612819194381[2] = 0;
   out_8943478612819194381[3] = 0;
   out_8943478612819194381[4] = 0;
   out_8943478612819194381[5] = 0;
   out_8943478612819194381[6] = 1;
   out_8943478612819194381[7] = 0;
   out_8943478612819194381[8] = 0;
   out_8943478612819194381[9] = 1;
   out_8943478612819194381[10] = 0;
   out_8943478612819194381[11] = 0;
   out_8943478612819194381[12] = 0;
   out_8943478612819194381[13] = 0;
   out_8943478612819194381[14] = 0;
   out_8943478612819194381[15] = 0;
   out_8943478612819194381[16] = 0;
   out_8943478612819194381[17] = 0;
   out_8943478612819194381[18] = 0;
   out_8943478612819194381[19] = 0;
   out_8943478612819194381[20] = 0;
   out_8943478612819194381[21] = 0;
   out_8943478612819194381[22] = 0;
   out_8943478612819194381[23] = 0;
   out_8943478612819194381[24] = 0;
   out_8943478612819194381[25] = 1;
   out_8943478612819194381[26] = 0;
   out_8943478612819194381[27] = 0;
   out_8943478612819194381[28] = 1;
   out_8943478612819194381[29] = 0;
   out_8943478612819194381[30] = 0;
   out_8943478612819194381[31] = 0;
   out_8943478612819194381[32] = 0;
   out_8943478612819194381[33] = 0;
   out_8943478612819194381[34] = 0;
   out_8943478612819194381[35] = 0;
   out_8943478612819194381[36] = 0;
   out_8943478612819194381[37] = 0;
   out_8943478612819194381[38] = 0;
   out_8943478612819194381[39] = 0;
   out_8943478612819194381[40] = 0;
   out_8943478612819194381[41] = 0;
   out_8943478612819194381[42] = 0;
   out_8943478612819194381[43] = 0;
   out_8943478612819194381[44] = 1;
   out_8943478612819194381[45] = 0;
   out_8943478612819194381[46] = 0;
   out_8943478612819194381[47] = 1;
   out_8943478612819194381[48] = 0;
   out_8943478612819194381[49] = 0;
   out_8943478612819194381[50] = 0;
   out_8943478612819194381[51] = 0;
   out_8943478612819194381[52] = 0;
   out_8943478612819194381[53] = 0;
}
void h_10(double *state, double *unused, double *out_2749775090552806505) {
   out_2749775090552806505[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_2749775090552806505[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_2749775090552806505[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_6627199252122755395) {
   out_6627199252122755395[0] = 0;
   out_6627199252122755395[1] = 9.8100000000000005*cos(state[1]);
   out_6627199252122755395[2] = 0;
   out_6627199252122755395[3] = 0;
   out_6627199252122755395[4] = -state[8];
   out_6627199252122755395[5] = state[7];
   out_6627199252122755395[6] = 0;
   out_6627199252122755395[7] = state[5];
   out_6627199252122755395[8] = -state[4];
   out_6627199252122755395[9] = 0;
   out_6627199252122755395[10] = 0;
   out_6627199252122755395[11] = 0;
   out_6627199252122755395[12] = 1;
   out_6627199252122755395[13] = 0;
   out_6627199252122755395[14] = 0;
   out_6627199252122755395[15] = 1;
   out_6627199252122755395[16] = 0;
   out_6627199252122755395[17] = 0;
   out_6627199252122755395[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_6627199252122755395[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_6627199252122755395[20] = 0;
   out_6627199252122755395[21] = state[8];
   out_6627199252122755395[22] = 0;
   out_6627199252122755395[23] = -state[6];
   out_6627199252122755395[24] = -state[5];
   out_6627199252122755395[25] = 0;
   out_6627199252122755395[26] = state[3];
   out_6627199252122755395[27] = 0;
   out_6627199252122755395[28] = 0;
   out_6627199252122755395[29] = 0;
   out_6627199252122755395[30] = 0;
   out_6627199252122755395[31] = 1;
   out_6627199252122755395[32] = 0;
   out_6627199252122755395[33] = 0;
   out_6627199252122755395[34] = 1;
   out_6627199252122755395[35] = 0;
   out_6627199252122755395[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_6627199252122755395[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_6627199252122755395[38] = 0;
   out_6627199252122755395[39] = -state[7];
   out_6627199252122755395[40] = state[6];
   out_6627199252122755395[41] = 0;
   out_6627199252122755395[42] = state[4];
   out_6627199252122755395[43] = -state[3];
   out_6627199252122755395[44] = 0;
   out_6627199252122755395[45] = 0;
   out_6627199252122755395[46] = 0;
   out_6627199252122755395[47] = 0;
   out_6627199252122755395[48] = 0;
   out_6627199252122755395[49] = 0;
   out_6627199252122755395[50] = 1;
   out_6627199252122755395[51] = 0;
   out_6627199252122755395[52] = 0;
   out_6627199252122755395[53] = 1;
}
void h_13(double *state, double *unused, double *out_918720707509204595) {
   out_918720707509204595[0] = state[3];
   out_918720707509204595[1] = state[4];
   out_918720707509204595[2] = state[5];
}
void H_13(double *state, double *unused, double *out_5731204787486861580) {
   out_5731204787486861580[0] = 0;
   out_5731204787486861580[1] = 0;
   out_5731204787486861580[2] = 0;
   out_5731204787486861580[3] = 1;
   out_5731204787486861580[4] = 0;
   out_5731204787486861580[5] = 0;
   out_5731204787486861580[6] = 0;
   out_5731204787486861580[7] = 0;
   out_5731204787486861580[8] = 0;
   out_5731204787486861580[9] = 0;
   out_5731204787486861580[10] = 0;
   out_5731204787486861580[11] = 0;
   out_5731204787486861580[12] = 0;
   out_5731204787486861580[13] = 0;
   out_5731204787486861580[14] = 0;
   out_5731204787486861580[15] = 0;
   out_5731204787486861580[16] = 0;
   out_5731204787486861580[17] = 0;
   out_5731204787486861580[18] = 0;
   out_5731204787486861580[19] = 0;
   out_5731204787486861580[20] = 0;
   out_5731204787486861580[21] = 0;
   out_5731204787486861580[22] = 1;
   out_5731204787486861580[23] = 0;
   out_5731204787486861580[24] = 0;
   out_5731204787486861580[25] = 0;
   out_5731204787486861580[26] = 0;
   out_5731204787486861580[27] = 0;
   out_5731204787486861580[28] = 0;
   out_5731204787486861580[29] = 0;
   out_5731204787486861580[30] = 0;
   out_5731204787486861580[31] = 0;
   out_5731204787486861580[32] = 0;
   out_5731204787486861580[33] = 0;
   out_5731204787486861580[34] = 0;
   out_5731204787486861580[35] = 0;
   out_5731204787486861580[36] = 0;
   out_5731204787486861580[37] = 0;
   out_5731204787486861580[38] = 0;
   out_5731204787486861580[39] = 0;
   out_5731204787486861580[40] = 0;
   out_5731204787486861580[41] = 1;
   out_5731204787486861580[42] = 0;
   out_5731204787486861580[43] = 0;
   out_5731204787486861580[44] = 0;
   out_5731204787486861580[45] = 0;
   out_5731204787486861580[46] = 0;
   out_5731204787486861580[47] = 0;
   out_5731204787486861580[48] = 0;
   out_5731204787486861580[49] = 0;
   out_5731204787486861580[50] = 0;
   out_5731204787486861580[51] = 0;
   out_5731204787486861580[52] = 0;
   out_5731204787486861580[53] = 0;
}
void h_14(double *state, double *unused, double *out_428470918586592655) {
   out_428470918586592655[0] = state[6];
   out_428470918586592655[1] = state[7];
   out_428470918586592655[2] = state[8];
}
void H_14(double *state, double *unused, double *out_4980237756479709852) {
   out_4980237756479709852[0] = 0;
   out_4980237756479709852[1] = 0;
   out_4980237756479709852[2] = 0;
   out_4980237756479709852[3] = 0;
   out_4980237756479709852[4] = 0;
   out_4980237756479709852[5] = 0;
   out_4980237756479709852[6] = 1;
   out_4980237756479709852[7] = 0;
   out_4980237756479709852[8] = 0;
   out_4980237756479709852[9] = 0;
   out_4980237756479709852[10] = 0;
   out_4980237756479709852[11] = 0;
   out_4980237756479709852[12] = 0;
   out_4980237756479709852[13] = 0;
   out_4980237756479709852[14] = 0;
   out_4980237756479709852[15] = 0;
   out_4980237756479709852[16] = 0;
   out_4980237756479709852[17] = 0;
   out_4980237756479709852[18] = 0;
   out_4980237756479709852[19] = 0;
   out_4980237756479709852[20] = 0;
   out_4980237756479709852[21] = 0;
   out_4980237756479709852[22] = 0;
   out_4980237756479709852[23] = 0;
   out_4980237756479709852[24] = 0;
   out_4980237756479709852[25] = 1;
   out_4980237756479709852[26] = 0;
   out_4980237756479709852[27] = 0;
   out_4980237756479709852[28] = 0;
   out_4980237756479709852[29] = 0;
   out_4980237756479709852[30] = 0;
   out_4980237756479709852[31] = 0;
   out_4980237756479709852[32] = 0;
   out_4980237756479709852[33] = 0;
   out_4980237756479709852[34] = 0;
   out_4980237756479709852[35] = 0;
   out_4980237756479709852[36] = 0;
   out_4980237756479709852[37] = 0;
   out_4980237756479709852[38] = 0;
   out_4980237756479709852[39] = 0;
   out_4980237756479709852[40] = 0;
   out_4980237756479709852[41] = 0;
   out_4980237756479709852[42] = 0;
   out_4980237756479709852[43] = 0;
   out_4980237756479709852[44] = 1;
   out_4980237756479709852[45] = 0;
   out_4980237756479709852[46] = 0;
   out_4980237756479709852[47] = 0;
   out_4980237756479709852[48] = 0;
   out_4980237756479709852[49] = 0;
   out_4980237756479709852[50] = 0;
   out_4980237756479709852[51] = 0;
   out_4980237756479709852[52] = 0;
   out_4980237756479709852[53] = 0;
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

void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_4, H_4, NULL, in_z, in_R, in_ea, MAHA_THRESH_4);
}
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_10, H_10, NULL, in_z, in_R, in_ea, MAHA_THRESH_10);
}
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_13, H_13, NULL, in_z, in_R, in_ea, MAHA_THRESH_13);
}
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_14, H_14, NULL, in_z, in_R, in_ea, MAHA_THRESH_14);
}
void pose_err_fun(double *nom_x, double *delta_x, double *out_6397418813047381617) {
  err_fun(nom_x, delta_x, out_6397418813047381617);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_766636689638972749) {
  inv_err_fun(nom_x, true_x, out_766636689638972749);
}
void pose_H_mod_fun(double *state, double *out_3095396806067235660) {
  H_mod_fun(state, out_3095396806067235660);
}
void pose_f_fun(double *state, double dt, double *out_4819082018847461076) {
  f_fun(state,  dt, out_4819082018847461076);
}
void pose_F_fun(double *state, double dt, double *out_2551043500201602029) {
  F_fun(state,  dt, out_2551043500201602029);
}
void pose_h_4(double *state, double *unused, double *out_2847846743372523084) {
  h_4(state, unused, out_2847846743372523084);
}
void pose_H_4(double *state, double *unused, double *out_8943478612819194381) {
  H_4(state, unused, out_8943478612819194381);
}
void pose_h_10(double *state, double *unused, double *out_2749775090552806505) {
  h_10(state, unused, out_2749775090552806505);
}
void pose_H_10(double *state, double *unused, double *out_6627199252122755395) {
  H_10(state, unused, out_6627199252122755395);
}
void pose_h_13(double *state, double *unused, double *out_918720707509204595) {
  h_13(state, unused, out_918720707509204595);
}
void pose_H_13(double *state, double *unused, double *out_5731204787486861580) {
  H_13(state, unused, out_5731204787486861580);
}
void pose_h_14(double *state, double *unused, double *out_428470918586592655) {
  h_14(state, unused, out_428470918586592655);
}
void pose_H_14(double *state, double *unused, double *out_4980237756479709852) {
  H_14(state, unused, out_4980237756479709852);
}
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
}

const EKF pose = {
  .name = "pose",
  .kinds = { 4, 10, 13, 14 },
  .feature_kinds = {  },
  .f_fun = pose_f_fun,
  .F_fun = pose_F_fun,
  .err_fun = pose_err_fun,
  .inv_err_fun = pose_inv_err_fun,
  .H_mod_fun = pose_H_mod_fun,
  .predict = pose_predict,
  .hs = {
    { 4, pose_h_4 },
    { 10, pose_h_10 },
    { 13, pose_h_13 },
    { 14, pose_h_14 },
  },
  .Hs = {
    { 4, pose_H_4 },
    { 10, pose_H_10 },
    { 13, pose_H_13 },
    { 14, pose_H_14 },
  },
  .updates = {
    { 4, pose_update_4 },
    { 10, pose_update_10 },
    { 13, pose_update_13 },
    { 14, pose_update_14 },
  },
  .Hes = {
  },
  .sets = {
  },
  .extra_routines = {
  },
};

ekf_lib_init(pose)
