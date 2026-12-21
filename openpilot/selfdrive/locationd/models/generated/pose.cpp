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
void err_fun(double *nom_x, double *delta_x, double *out_3290974577681992244) {
   out_3290974577681992244[0] = delta_x[0] + nom_x[0];
   out_3290974577681992244[1] = delta_x[1] + nom_x[1];
   out_3290974577681992244[2] = delta_x[2] + nom_x[2];
   out_3290974577681992244[3] = delta_x[3] + nom_x[3];
   out_3290974577681992244[4] = delta_x[4] + nom_x[4];
   out_3290974577681992244[5] = delta_x[5] + nom_x[5];
   out_3290974577681992244[6] = delta_x[6] + nom_x[6];
   out_3290974577681992244[7] = delta_x[7] + nom_x[7];
   out_3290974577681992244[8] = delta_x[8] + nom_x[8];
   out_3290974577681992244[9] = delta_x[9] + nom_x[9];
   out_3290974577681992244[10] = delta_x[10] + nom_x[10];
   out_3290974577681992244[11] = delta_x[11] + nom_x[11];
   out_3290974577681992244[12] = delta_x[12] + nom_x[12];
   out_3290974577681992244[13] = delta_x[13] + nom_x[13];
   out_3290974577681992244[14] = delta_x[14] + nom_x[14];
   out_3290974577681992244[15] = delta_x[15] + nom_x[15];
   out_3290974577681992244[16] = delta_x[16] + nom_x[16];
   out_3290974577681992244[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_6438250906168994600) {
   out_6438250906168994600[0] = -nom_x[0] + true_x[0];
   out_6438250906168994600[1] = -nom_x[1] + true_x[1];
   out_6438250906168994600[2] = -nom_x[2] + true_x[2];
   out_6438250906168994600[3] = -nom_x[3] + true_x[3];
   out_6438250906168994600[4] = -nom_x[4] + true_x[4];
   out_6438250906168994600[5] = -nom_x[5] + true_x[5];
   out_6438250906168994600[6] = -nom_x[6] + true_x[6];
   out_6438250906168994600[7] = -nom_x[7] + true_x[7];
   out_6438250906168994600[8] = -nom_x[8] + true_x[8];
   out_6438250906168994600[9] = -nom_x[9] + true_x[9];
   out_6438250906168994600[10] = -nom_x[10] + true_x[10];
   out_6438250906168994600[11] = -nom_x[11] + true_x[11];
   out_6438250906168994600[12] = -nom_x[12] + true_x[12];
   out_6438250906168994600[13] = -nom_x[13] + true_x[13];
   out_6438250906168994600[14] = -nom_x[14] + true_x[14];
   out_6438250906168994600[15] = -nom_x[15] + true_x[15];
   out_6438250906168994600[16] = -nom_x[16] + true_x[16];
   out_6438250906168994600[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_8200593711862495972) {
   out_8200593711862495972[0] = 1.0;
   out_8200593711862495972[1] = 0.0;
   out_8200593711862495972[2] = 0.0;
   out_8200593711862495972[3] = 0.0;
   out_8200593711862495972[4] = 0.0;
   out_8200593711862495972[5] = 0.0;
   out_8200593711862495972[6] = 0.0;
   out_8200593711862495972[7] = 0.0;
   out_8200593711862495972[8] = 0.0;
   out_8200593711862495972[9] = 0.0;
   out_8200593711862495972[10] = 0.0;
   out_8200593711862495972[11] = 0.0;
   out_8200593711862495972[12] = 0.0;
   out_8200593711862495972[13] = 0.0;
   out_8200593711862495972[14] = 0.0;
   out_8200593711862495972[15] = 0.0;
   out_8200593711862495972[16] = 0.0;
   out_8200593711862495972[17] = 0.0;
   out_8200593711862495972[18] = 0.0;
   out_8200593711862495972[19] = 1.0;
   out_8200593711862495972[20] = 0.0;
   out_8200593711862495972[21] = 0.0;
   out_8200593711862495972[22] = 0.0;
   out_8200593711862495972[23] = 0.0;
   out_8200593711862495972[24] = 0.0;
   out_8200593711862495972[25] = 0.0;
   out_8200593711862495972[26] = 0.0;
   out_8200593711862495972[27] = 0.0;
   out_8200593711862495972[28] = 0.0;
   out_8200593711862495972[29] = 0.0;
   out_8200593711862495972[30] = 0.0;
   out_8200593711862495972[31] = 0.0;
   out_8200593711862495972[32] = 0.0;
   out_8200593711862495972[33] = 0.0;
   out_8200593711862495972[34] = 0.0;
   out_8200593711862495972[35] = 0.0;
   out_8200593711862495972[36] = 0.0;
   out_8200593711862495972[37] = 0.0;
   out_8200593711862495972[38] = 1.0;
   out_8200593711862495972[39] = 0.0;
   out_8200593711862495972[40] = 0.0;
   out_8200593711862495972[41] = 0.0;
   out_8200593711862495972[42] = 0.0;
   out_8200593711862495972[43] = 0.0;
   out_8200593711862495972[44] = 0.0;
   out_8200593711862495972[45] = 0.0;
   out_8200593711862495972[46] = 0.0;
   out_8200593711862495972[47] = 0.0;
   out_8200593711862495972[48] = 0.0;
   out_8200593711862495972[49] = 0.0;
   out_8200593711862495972[50] = 0.0;
   out_8200593711862495972[51] = 0.0;
   out_8200593711862495972[52] = 0.0;
   out_8200593711862495972[53] = 0.0;
   out_8200593711862495972[54] = 0.0;
   out_8200593711862495972[55] = 0.0;
   out_8200593711862495972[56] = 0.0;
   out_8200593711862495972[57] = 1.0;
   out_8200593711862495972[58] = 0.0;
   out_8200593711862495972[59] = 0.0;
   out_8200593711862495972[60] = 0.0;
   out_8200593711862495972[61] = 0.0;
   out_8200593711862495972[62] = 0.0;
   out_8200593711862495972[63] = 0.0;
   out_8200593711862495972[64] = 0.0;
   out_8200593711862495972[65] = 0.0;
   out_8200593711862495972[66] = 0.0;
   out_8200593711862495972[67] = 0.0;
   out_8200593711862495972[68] = 0.0;
   out_8200593711862495972[69] = 0.0;
   out_8200593711862495972[70] = 0.0;
   out_8200593711862495972[71] = 0.0;
   out_8200593711862495972[72] = 0.0;
   out_8200593711862495972[73] = 0.0;
   out_8200593711862495972[74] = 0.0;
   out_8200593711862495972[75] = 0.0;
   out_8200593711862495972[76] = 1.0;
   out_8200593711862495972[77] = 0.0;
   out_8200593711862495972[78] = 0.0;
   out_8200593711862495972[79] = 0.0;
   out_8200593711862495972[80] = 0.0;
   out_8200593711862495972[81] = 0.0;
   out_8200593711862495972[82] = 0.0;
   out_8200593711862495972[83] = 0.0;
   out_8200593711862495972[84] = 0.0;
   out_8200593711862495972[85] = 0.0;
   out_8200593711862495972[86] = 0.0;
   out_8200593711862495972[87] = 0.0;
   out_8200593711862495972[88] = 0.0;
   out_8200593711862495972[89] = 0.0;
   out_8200593711862495972[90] = 0.0;
   out_8200593711862495972[91] = 0.0;
   out_8200593711862495972[92] = 0.0;
   out_8200593711862495972[93] = 0.0;
   out_8200593711862495972[94] = 0.0;
   out_8200593711862495972[95] = 1.0;
   out_8200593711862495972[96] = 0.0;
   out_8200593711862495972[97] = 0.0;
   out_8200593711862495972[98] = 0.0;
   out_8200593711862495972[99] = 0.0;
   out_8200593711862495972[100] = 0.0;
   out_8200593711862495972[101] = 0.0;
   out_8200593711862495972[102] = 0.0;
   out_8200593711862495972[103] = 0.0;
   out_8200593711862495972[104] = 0.0;
   out_8200593711862495972[105] = 0.0;
   out_8200593711862495972[106] = 0.0;
   out_8200593711862495972[107] = 0.0;
   out_8200593711862495972[108] = 0.0;
   out_8200593711862495972[109] = 0.0;
   out_8200593711862495972[110] = 0.0;
   out_8200593711862495972[111] = 0.0;
   out_8200593711862495972[112] = 0.0;
   out_8200593711862495972[113] = 0.0;
   out_8200593711862495972[114] = 1.0;
   out_8200593711862495972[115] = 0.0;
   out_8200593711862495972[116] = 0.0;
   out_8200593711862495972[117] = 0.0;
   out_8200593711862495972[118] = 0.0;
   out_8200593711862495972[119] = 0.0;
   out_8200593711862495972[120] = 0.0;
   out_8200593711862495972[121] = 0.0;
   out_8200593711862495972[122] = 0.0;
   out_8200593711862495972[123] = 0.0;
   out_8200593711862495972[124] = 0.0;
   out_8200593711862495972[125] = 0.0;
   out_8200593711862495972[126] = 0.0;
   out_8200593711862495972[127] = 0.0;
   out_8200593711862495972[128] = 0.0;
   out_8200593711862495972[129] = 0.0;
   out_8200593711862495972[130] = 0.0;
   out_8200593711862495972[131] = 0.0;
   out_8200593711862495972[132] = 0.0;
   out_8200593711862495972[133] = 1.0;
   out_8200593711862495972[134] = 0.0;
   out_8200593711862495972[135] = 0.0;
   out_8200593711862495972[136] = 0.0;
   out_8200593711862495972[137] = 0.0;
   out_8200593711862495972[138] = 0.0;
   out_8200593711862495972[139] = 0.0;
   out_8200593711862495972[140] = 0.0;
   out_8200593711862495972[141] = 0.0;
   out_8200593711862495972[142] = 0.0;
   out_8200593711862495972[143] = 0.0;
   out_8200593711862495972[144] = 0.0;
   out_8200593711862495972[145] = 0.0;
   out_8200593711862495972[146] = 0.0;
   out_8200593711862495972[147] = 0.0;
   out_8200593711862495972[148] = 0.0;
   out_8200593711862495972[149] = 0.0;
   out_8200593711862495972[150] = 0.0;
   out_8200593711862495972[151] = 0.0;
   out_8200593711862495972[152] = 1.0;
   out_8200593711862495972[153] = 0.0;
   out_8200593711862495972[154] = 0.0;
   out_8200593711862495972[155] = 0.0;
   out_8200593711862495972[156] = 0.0;
   out_8200593711862495972[157] = 0.0;
   out_8200593711862495972[158] = 0.0;
   out_8200593711862495972[159] = 0.0;
   out_8200593711862495972[160] = 0.0;
   out_8200593711862495972[161] = 0.0;
   out_8200593711862495972[162] = 0.0;
   out_8200593711862495972[163] = 0.0;
   out_8200593711862495972[164] = 0.0;
   out_8200593711862495972[165] = 0.0;
   out_8200593711862495972[166] = 0.0;
   out_8200593711862495972[167] = 0.0;
   out_8200593711862495972[168] = 0.0;
   out_8200593711862495972[169] = 0.0;
   out_8200593711862495972[170] = 0.0;
   out_8200593711862495972[171] = 1.0;
   out_8200593711862495972[172] = 0.0;
   out_8200593711862495972[173] = 0.0;
   out_8200593711862495972[174] = 0.0;
   out_8200593711862495972[175] = 0.0;
   out_8200593711862495972[176] = 0.0;
   out_8200593711862495972[177] = 0.0;
   out_8200593711862495972[178] = 0.0;
   out_8200593711862495972[179] = 0.0;
   out_8200593711862495972[180] = 0.0;
   out_8200593711862495972[181] = 0.0;
   out_8200593711862495972[182] = 0.0;
   out_8200593711862495972[183] = 0.0;
   out_8200593711862495972[184] = 0.0;
   out_8200593711862495972[185] = 0.0;
   out_8200593711862495972[186] = 0.0;
   out_8200593711862495972[187] = 0.0;
   out_8200593711862495972[188] = 0.0;
   out_8200593711862495972[189] = 0.0;
   out_8200593711862495972[190] = 1.0;
   out_8200593711862495972[191] = 0.0;
   out_8200593711862495972[192] = 0.0;
   out_8200593711862495972[193] = 0.0;
   out_8200593711862495972[194] = 0.0;
   out_8200593711862495972[195] = 0.0;
   out_8200593711862495972[196] = 0.0;
   out_8200593711862495972[197] = 0.0;
   out_8200593711862495972[198] = 0.0;
   out_8200593711862495972[199] = 0.0;
   out_8200593711862495972[200] = 0.0;
   out_8200593711862495972[201] = 0.0;
   out_8200593711862495972[202] = 0.0;
   out_8200593711862495972[203] = 0.0;
   out_8200593711862495972[204] = 0.0;
   out_8200593711862495972[205] = 0.0;
   out_8200593711862495972[206] = 0.0;
   out_8200593711862495972[207] = 0.0;
   out_8200593711862495972[208] = 0.0;
   out_8200593711862495972[209] = 1.0;
   out_8200593711862495972[210] = 0.0;
   out_8200593711862495972[211] = 0.0;
   out_8200593711862495972[212] = 0.0;
   out_8200593711862495972[213] = 0.0;
   out_8200593711862495972[214] = 0.0;
   out_8200593711862495972[215] = 0.0;
   out_8200593711862495972[216] = 0.0;
   out_8200593711862495972[217] = 0.0;
   out_8200593711862495972[218] = 0.0;
   out_8200593711862495972[219] = 0.0;
   out_8200593711862495972[220] = 0.0;
   out_8200593711862495972[221] = 0.0;
   out_8200593711862495972[222] = 0.0;
   out_8200593711862495972[223] = 0.0;
   out_8200593711862495972[224] = 0.0;
   out_8200593711862495972[225] = 0.0;
   out_8200593711862495972[226] = 0.0;
   out_8200593711862495972[227] = 0.0;
   out_8200593711862495972[228] = 1.0;
   out_8200593711862495972[229] = 0.0;
   out_8200593711862495972[230] = 0.0;
   out_8200593711862495972[231] = 0.0;
   out_8200593711862495972[232] = 0.0;
   out_8200593711862495972[233] = 0.0;
   out_8200593711862495972[234] = 0.0;
   out_8200593711862495972[235] = 0.0;
   out_8200593711862495972[236] = 0.0;
   out_8200593711862495972[237] = 0.0;
   out_8200593711862495972[238] = 0.0;
   out_8200593711862495972[239] = 0.0;
   out_8200593711862495972[240] = 0.0;
   out_8200593711862495972[241] = 0.0;
   out_8200593711862495972[242] = 0.0;
   out_8200593711862495972[243] = 0.0;
   out_8200593711862495972[244] = 0.0;
   out_8200593711862495972[245] = 0.0;
   out_8200593711862495972[246] = 0.0;
   out_8200593711862495972[247] = 1.0;
   out_8200593711862495972[248] = 0.0;
   out_8200593711862495972[249] = 0.0;
   out_8200593711862495972[250] = 0.0;
   out_8200593711862495972[251] = 0.0;
   out_8200593711862495972[252] = 0.0;
   out_8200593711862495972[253] = 0.0;
   out_8200593711862495972[254] = 0.0;
   out_8200593711862495972[255] = 0.0;
   out_8200593711862495972[256] = 0.0;
   out_8200593711862495972[257] = 0.0;
   out_8200593711862495972[258] = 0.0;
   out_8200593711862495972[259] = 0.0;
   out_8200593711862495972[260] = 0.0;
   out_8200593711862495972[261] = 0.0;
   out_8200593711862495972[262] = 0.0;
   out_8200593711862495972[263] = 0.0;
   out_8200593711862495972[264] = 0.0;
   out_8200593711862495972[265] = 0.0;
   out_8200593711862495972[266] = 1.0;
   out_8200593711862495972[267] = 0.0;
   out_8200593711862495972[268] = 0.0;
   out_8200593711862495972[269] = 0.0;
   out_8200593711862495972[270] = 0.0;
   out_8200593711862495972[271] = 0.0;
   out_8200593711862495972[272] = 0.0;
   out_8200593711862495972[273] = 0.0;
   out_8200593711862495972[274] = 0.0;
   out_8200593711862495972[275] = 0.0;
   out_8200593711862495972[276] = 0.0;
   out_8200593711862495972[277] = 0.0;
   out_8200593711862495972[278] = 0.0;
   out_8200593711862495972[279] = 0.0;
   out_8200593711862495972[280] = 0.0;
   out_8200593711862495972[281] = 0.0;
   out_8200593711862495972[282] = 0.0;
   out_8200593711862495972[283] = 0.0;
   out_8200593711862495972[284] = 0.0;
   out_8200593711862495972[285] = 1.0;
   out_8200593711862495972[286] = 0.0;
   out_8200593711862495972[287] = 0.0;
   out_8200593711862495972[288] = 0.0;
   out_8200593711862495972[289] = 0.0;
   out_8200593711862495972[290] = 0.0;
   out_8200593711862495972[291] = 0.0;
   out_8200593711862495972[292] = 0.0;
   out_8200593711862495972[293] = 0.0;
   out_8200593711862495972[294] = 0.0;
   out_8200593711862495972[295] = 0.0;
   out_8200593711862495972[296] = 0.0;
   out_8200593711862495972[297] = 0.0;
   out_8200593711862495972[298] = 0.0;
   out_8200593711862495972[299] = 0.0;
   out_8200593711862495972[300] = 0.0;
   out_8200593711862495972[301] = 0.0;
   out_8200593711862495972[302] = 0.0;
   out_8200593711862495972[303] = 0.0;
   out_8200593711862495972[304] = 1.0;
   out_8200593711862495972[305] = 0.0;
   out_8200593711862495972[306] = 0.0;
   out_8200593711862495972[307] = 0.0;
   out_8200593711862495972[308] = 0.0;
   out_8200593711862495972[309] = 0.0;
   out_8200593711862495972[310] = 0.0;
   out_8200593711862495972[311] = 0.0;
   out_8200593711862495972[312] = 0.0;
   out_8200593711862495972[313] = 0.0;
   out_8200593711862495972[314] = 0.0;
   out_8200593711862495972[315] = 0.0;
   out_8200593711862495972[316] = 0.0;
   out_8200593711862495972[317] = 0.0;
   out_8200593711862495972[318] = 0.0;
   out_8200593711862495972[319] = 0.0;
   out_8200593711862495972[320] = 0.0;
   out_8200593711862495972[321] = 0.0;
   out_8200593711862495972[322] = 0.0;
   out_8200593711862495972[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_8267097320133083761) {
   out_8267097320133083761[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_8267097320133083761[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_8267097320133083761[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_8267097320133083761[3] = dt*state[12] + state[3];
   out_8267097320133083761[4] = dt*state[13] + state[4];
   out_8267097320133083761[5] = dt*state[14] + state[5];
   out_8267097320133083761[6] = state[6];
   out_8267097320133083761[7] = state[7];
   out_8267097320133083761[8] = state[8];
   out_8267097320133083761[9] = state[9];
   out_8267097320133083761[10] = state[10];
   out_8267097320133083761[11] = state[11];
   out_8267097320133083761[12] = state[12];
   out_8267097320133083761[13] = state[13];
   out_8267097320133083761[14] = state[14];
   out_8267097320133083761[15] = state[15];
   out_8267097320133083761[16] = state[16];
   out_8267097320133083761[17] = state[17];
}
void F_fun(double *state, double dt, double *out_7400122468993955752) {
   out_7400122468993955752[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7400122468993955752[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7400122468993955752[2] = 0;
   out_7400122468993955752[3] = 0;
   out_7400122468993955752[4] = 0;
   out_7400122468993955752[5] = 0;
   out_7400122468993955752[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7400122468993955752[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7400122468993955752[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7400122468993955752[9] = 0;
   out_7400122468993955752[10] = 0;
   out_7400122468993955752[11] = 0;
   out_7400122468993955752[12] = 0;
   out_7400122468993955752[13] = 0;
   out_7400122468993955752[14] = 0;
   out_7400122468993955752[15] = 0;
   out_7400122468993955752[16] = 0;
   out_7400122468993955752[17] = 0;
   out_7400122468993955752[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7400122468993955752[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7400122468993955752[20] = 0;
   out_7400122468993955752[21] = 0;
   out_7400122468993955752[22] = 0;
   out_7400122468993955752[23] = 0;
   out_7400122468993955752[24] = 0;
   out_7400122468993955752[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7400122468993955752[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7400122468993955752[27] = 0;
   out_7400122468993955752[28] = 0;
   out_7400122468993955752[29] = 0;
   out_7400122468993955752[30] = 0;
   out_7400122468993955752[31] = 0;
   out_7400122468993955752[32] = 0;
   out_7400122468993955752[33] = 0;
   out_7400122468993955752[34] = 0;
   out_7400122468993955752[35] = 0;
   out_7400122468993955752[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7400122468993955752[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7400122468993955752[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7400122468993955752[39] = 0;
   out_7400122468993955752[40] = 0;
   out_7400122468993955752[41] = 0;
   out_7400122468993955752[42] = 0;
   out_7400122468993955752[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7400122468993955752[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7400122468993955752[45] = 0;
   out_7400122468993955752[46] = 0;
   out_7400122468993955752[47] = 0;
   out_7400122468993955752[48] = 0;
   out_7400122468993955752[49] = 0;
   out_7400122468993955752[50] = 0;
   out_7400122468993955752[51] = 0;
   out_7400122468993955752[52] = 0;
   out_7400122468993955752[53] = 0;
   out_7400122468993955752[54] = 0;
   out_7400122468993955752[55] = 0;
   out_7400122468993955752[56] = 0;
   out_7400122468993955752[57] = 1;
   out_7400122468993955752[58] = 0;
   out_7400122468993955752[59] = 0;
   out_7400122468993955752[60] = 0;
   out_7400122468993955752[61] = 0;
   out_7400122468993955752[62] = 0;
   out_7400122468993955752[63] = 0;
   out_7400122468993955752[64] = 0;
   out_7400122468993955752[65] = 0;
   out_7400122468993955752[66] = dt;
   out_7400122468993955752[67] = 0;
   out_7400122468993955752[68] = 0;
   out_7400122468993955752[69] = 0;
   out_7400122468993955752[70] = 0;
   out_7400122468993955752[71] = 0;
   out_7400122468993955752[72] = 0;
   out_7400122468993955752[73] = 0;
   out_7400122468993955752[74] = 0;
   out_7400122468993955752[75] = 0;
   out_7400122468993955752[76] = 1;
   out_7400122468993955752[77] = 0;
   out_7400122468993955752[78] = 0;
   out_7400122468993955752[79] = 0;
   out_7400122468993955752[80] = 0;
   out_7400122468993955752[81] = 0;
   out_7400122468993955752[82] = 0;
   out_7400122468993955752[83] = 0;
   out_7400122468993955752[84] = 0;
   out_7400122468993955752[85] = dt;
   out_7400122468993955752[86] = 0;
   out_7400122468993955752[87] = 0;
   out_7400122468993955752[88] = 0;
   out_7400122468993955752[89] = 0;
   out_7400122468993955752[90] = 0;
   out_7400122468993955752[91] = 0;
   out_7400122468993955752[92] = 0;
   out_7400122468993955752[93] = 0;
   out_7400122468993955752[94] = 0;
   out_7400122468993955752[95] = 1;
   out_7400122468993955752[96] = 0;
   out_7400122468993955752[97] = 0;
   out_7400122468993955752[98] = 0;
   out_7400122468993955752[99] = 0;
   out_7400122468993955752[100] = 0;
   out_7400122468993955752[101] = 0;
   out_7400122468993955752[102] = 0;
   out_7400122468993955752[103] = 0;
   out_7400122468993955752[104] = dt;
   out_7400122468993955752[105] = 0;
   out_7400122468993955752[106] = 0;
   out_7400122468993955752[107] = 0;
   out_7400122468993955752[108] = 0;
   out_7400122468993955752[109] = 0;
   out_7400122468993955752[110] = 0;
   out_7400122468993955752[111] = 0;
   out_7400122468993955752[112] = 0;
   out_7400122468993955752[113] = 0;
   out_7400122468993955752[114] = 1;
   out_7400122468993955752[115] = 0;
   out_7400122468993955752[116] = 0;
   out_7400122468993955752[117] = 0;
   out_7400122468993955752[118] = 0;
   out_7400122468993955752[119] = 0;
   out_7400122468993955752[120] = 0;
   out_7400122468993955752[121] = 0;
   out_7400122468993955752[122] = 0;
   out_7400122468993955752[123] = 0;
   out_7400122468993955752[124] = 0;
   out_7400122468993955752[125] = 0;
   out_7400122468993955752[126] = 0;
   out_7400122468993955752[127] = 0;
   out_7400122468993955752[128] = 0;
   out_7400122468993955752[129] = 0;
   out_7400122468993955752[130] = 0;
   out_7400122468993955752[131] = 0;
   out_7400122468993955752[132] = 0;
   out_7400122468993955752[133] = 1;
   out_7400122468993955752[134] = 0;
   out_7400122468993955752[135] = 0;
   out_7400122468993955752[136] = 0;
   out_7400122468993955752[137] = 0;
   out_7400122468993955752[138] = 0;
   out_7400122468993955752[139] = 0;
   out_7400122468993955752[140] = 0;
   out_7400122468993955752[141] = 0;
   out_7400122468993955752[142] = 0;
   out_7400122468993955752[143] = 0;
   out_7400122468993955752[144] = 0;
   out_7400122468993955752[145] = 0;
   out_7400122468993955752[146] = 0;
   out_7400122468993955752[147] = 0;
   out_7400122468993955752[148] = 0;
   out_7400122468993955752[149] = 0;
   out_7400122468993955752[150] = 0;
   out_7400122468993955752[151] = 0;
   out_7400122468993955752[152] = 1;
   out_7400122468993955752[153] = 0;
   out_7400122468993955752[154] = 0;
   out_7400122468993955752[155] = 0;
   out_7400122468993955752[156] = 0;
   out_7400122468993955752[157] = 0;
   out_7400122468993955752[158] = 0;
   out_7400122468993955752[159] = 0;
   out_7400122468993955752[160] = 0;
   out_7400122468993955752[161] = 0;
   out_7400122468993955752[162] = 0;
   out_7400122468993955752[163] = 0;
   out_7400122468993955752[164] = 0;
   out_7400122468993955752[165] = 0;
   out_7400122468993955752[166] = 0;
   out_7400122468993955752[167] = 0;
   out_7400122468993955752[168] = 0;
   out_7400122468993955752[169] = 0;
   out_7400122468993955752[170] = 0;
   out_7400122468993955752[171] = 1;
   out_7400122468993955752[172] = 0;
   out_7400122468993955752[173] = 0;
   out_7400122468993955752[174] = 0;
   out_7400122468993955752[175] = 0;
   out_7400122468993955752[176] = 0;
   out_7400122468993955752[177] = 0;
   out_7400122468993955752[178] = 0;
   out_7400122468993955752[179] = 0;
   out_7400122468993955752[180] = 0;
   out_7400122468993955752[181] = 0;
   out_7400122468993955752[182] = 0;
   out_7400122468993955752[183] = 0;
   out_7400122468993955752[184] = 0;
   out_7400122468993955752[185] = 0;
   out_7400122468993955752[186] = 0;
   out_7400122468993955752[187] = 0;
   out_7400122468993955752[188] = 0;
   out_7400122468993955752[189] = 0;
   out_7400122468993955752[190] = 1;
   out_7400122468993955752[191] = 0;
   out_7400122468993955752[192] = 0;
   out_7400122468993955752[193] = 0;
   out_7400122468993955752[194] = 0;
   out_7400122468993955752[195] = 0;
   out_7400122468993955752[196] = 0;
   out_7400122468993955752[197] = 0;
   out_7400122468993955752[198] = 0;
   out_7400122468993955752[199] = 0;
   out_7400122468993955752[200] = 0;
   out_7400122468993955752[201] = 0;
   out_7400122468993955752[202] = 0;
   out_7400122468993955752[203] = 0;
   out_7400122468993955752[204] = 0;
   out_7400122468993955752[205] = 0;
   out_7400122468993955752[206] = 0;
   out_7400122468993955752[207] = 0;
   out_7400122468993955752[208] = 0;
   out_7400122468993955752[209] = 1;
   out_7400122468993955752[210] = 0;
   out_7400122468993955752[211] = 0;
   out_7400122468993955752[212] = 0;
   out_7400122468993955752[213] = 0;
   out_7400122468993955752[214] = 0;
   out_7400122468993955752[215] = 0;
   out_7400122468993955752[216] = 0;
   out_7400122468993955752[217] = 0;
   out_7400122468993955752[218] = 0;
   out_7400122468993955752[219] = 0;
   out_7400122468993955752[220] = 0;
   out_7400122468993955752[221] = 0;
   out_7400122468993955752[222] = 0;
   out_7400122468993955752[223] = 0;
   out_7400122468993955752[224] = 0;
   out_7400122468993955752[225] = 0;
   out_7400122468993955752[226] = 0;
   out_7400122468993955752[227] = 0;
   out_7400122468993955752[228] = 1;
   out_7400122468993955752[229] = 0;
   out_7400122468993955752[230] = 0;
   out_7400122468993955752[231] = 0;
   out_7400122468993955752[232] = 0;
   out_7400122468993955752[233] = 0;
   out_7400122468993955752[234] = 0;
   out_7400122468993955752[235] = 0;
   out_7400122468993955752[236] = 0;
   out_7400122468993955752[237] = 0;
   out_7400122468993955752[238] = 0;
   out_7400122468993955752[239] = 0;
   out_7400122468993955752[240] = 0;
   out_7400122468993955752[241] = 0;
   out_7400122468993955752[242] = 0;
   out_7400122468993955752[243] = 0;
   out_7400122468993955752[244] = 0;
   out_7400122468993955752[245] = 0;
   out_7400122468993955752[246] = 0;
   out_7400122468993955752[247] = 1;
   out_7400122468993955752[248] = 0;
   out_7400122468993955752[249] = 0;
   out_7400122468993955752[250] = 0;
   out_7400122468993955752[251] = 0;
   out_7400122468993955752[252] = 0;
   out_7400122468993955752[253] = 0;
   out_7400122468993955752[254] = 0;
   out_7400122468993955752[255] = 0;
   out_7400122468993955752[256] = 0;
   out_7400122468993955752[257] = 0;
   out_7400122468993955752[258] = 0;
   out_7400122468993955752[259] = 0;
   out_7400122468993955752[260] = 0;
   out_7400122468993955752[261] = 0;
   out_7400122468993955752[262] = 0;
   out_7400122468993955752[263] = 0;
   out_7400122468993955752[264] = 0;
   out_7400122468993955752[265] = 0;
   out_7400122468993955752[266] = 1;
   out_7400122468993955752[267] = 0;
   out_7400122468993955752[268] = 0;
   out_7400122468993955752[269] = 0;
   out_7400122468993955752[270] = 0;
   out_7400122468993955752[271] = 0;
   out_7400122468993955752[272] = 0;
   out_7400122468993955752[273] = 0;
   out_7400122468993955752[274] = 0;
   out_7400122468993955752[275] = 0;
   out_7400122468993955752[276] = 0;
   out_7400122468993955752[277] = 0;
   out_7400122468993955752[278] = 0;
   out_7400122468993955752[279] = 0;
   out_7400122468993955752[280] = 0;
   out_7400122468993955752[281] = 0;
   out_7400122468993955752[282] = 0;
   out_7400122468993955752[283] = 0;
   out_7400122468993955752[284] = 0;
   out_7400122468993955752[285] = 1;
   out_7400122468993955752[286] = 0;
   out_7400122468993955752[287] = 0;
   out_7400122468993955752[288] = 0;
   out_7400122468993955752[289] = 0;
   out_7400122468993955752[290] = 0;
   out_7400122468993955752[291] = 0;
   out_7400122468993955752[292] = 0;
   out_7400122468993955752[293] = 0;
   out_7400122468993955752[294] = 0;
   out_7400122468993955752[295] = 0;
   out_7400122468993955752[296] = 0;
   out_7400122468993955752[297] = 0;
   out_7400122468993955752[298] = 0;
   out_7400122468993955752[299] = 0;
   out_7400122468993955752[300] = 0;
   out_7400122468993955752[301] = 0;
   out_7400122468993955752[302] = 0;
   out_7400122468993955752[303] = 0;
   out_7400122468993955752[304] = 1;
   out_7400122468993955752[305] = 0;
   out_7400122468993955752[306] = 0;
   out_7400122468993955752[307] = 0;
   out_7400122468993955752[308] = 0;
   out_7400122468993955752[309] = 0;
   out_7400122468993955752[310] = 0;
   out_7400122468993955752[311] = 0;
   out_7400122468993955752[312] = 0;
   out_7400122468993955752[313] = 0;
   out_7400122468993955752[314] = 0;
   out_7400122468993955752[315] = 0;
   out_7400122468993955752[316] = 0;
   out_7400122468993955752[317] = 0;
   out_7400122468993955752[318] = 0;
   out_7400122468993955752[319] = 0;
   out_7400122468993955752[320] = 0;
   out_7400122468993955752[321] = 0;
   out_7400122468993955752[322] = 0;
   out_7400122468993955752[323] = 1;
}
void h_4(double *state, double *unused, double *out_3314132450461943687) {
   out_3314132450461943687[0] = state[6] + state[9];
   out_3314132450461943687[1] = state[7] + state[10];
   out_3314132450461943687[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_4926371633071546719) {
   out_4926371633071546719[0] = 0;
   out_4926371633071546719[1] = 0;
   out_4926371633071546719[2] = 0;
   out_4926371633071546719[3] = 0;
   out_4926371633071546719[4] = 0;
   out_4926371633071546719[5] = 0;
   out_4926371633071546719[6] = 1;
   out_4926371633071546719[7] = 0;
   out_4926371633071546719[8] = 0;
   out_4926371633071546719[9] = 1;
   out_4926371633071546719[10] = 0;
   out_4926371633071546719[11] = 0;
   out_4926371633071546719[12] = 0;
   out_4926371633071546719[13] = 0;
   out_4926371633071546719[14] = 0;
   out_4926371633071546719[15] = 0;
   out_4926371633071546719[16] = 0;
   out_4926371633071546719[17] = 0;
   out_4926371633071546719[18] = 0;
   out_4926371633071546719[19] = 0;
   out_4926371633071546719[20] = 0;
   out_4926371633071546719[21] = 0;
   out_4926371633071546719[22] = 0;
   out_4926371633071546719[23] = 0;
   out_4926371633071546719[24] = 0;
   out_4926371633071546719[25] = 1;
   out_4926371633071546719[26] = 0;
   out_4926371633071546719[27] = 0;
   out_4926371633071546719[28] = 1;
   out_4926371633071546719[29] = 0;
   out_4926371633071546719[30] = 0;
   out_4926371633071546719[31] = 0;
   out_4926371633071546719[32] = 0;
   out_4926371633071546719[33] = 0;
   out_4926371633071546719[34] = 0;
   out_4926371633071546719[35] = 0;
   out_4926371633071546719[36] = 0;
   out_4926371633071546719[37] = 0;
   out_4926371633071546719[38] = 0;
   out_4926371633071546719[39] = 0;
   out_4926371633071546719[40] = 0;
   out_4926371633071546719[41] = 0;
   out_4926371633071546719[42] = 0;
   out_4926371633071546719[43] = 0;
   out_4926371633071546719[44] = 1;
   out_4926371633071546719[45] = 0;
   out_4926371633071546719[46] = 0;
   out_4926371633071546719[47] = 1;
   out_4926371633071546719[48] = 0;
   out_4926371633071546719[49] = 0;
   out_4926371633071546719[50] = 0;
   out_4926371633071546719[51] = 0;
   out_4926371633071546719[52] = 0;
   out_4926371633071546719[53] = 0;
}
void h_10(double *state, double *unused, double *out_1356980150504861038) {
   out_1356980150504861038[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_1356980150504861038[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_1356980150504861038[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_2379335625788386419) {
   out_2379335625788386419[0] = 0;
   out_2379335625788386419[1] = 9.8100000000000005*cos(state[1]);
   out_2379335625788386419[2] = 0;
   out_2379335625788386419[3] = 0;
   out_2379335625788386419[4] = -state[8];
   out_2379335625788386419[5] = state[7];
   out_2379335625788386419[6] = 0;
   out_2379335625788386419[7] = state[5];
   out_2379335625788386419[8] = -state[4];
   out_2379335625788386419[9] = 0;
   out_2379335625788386419[10] = 0;
   out_2379335625788386419[11] = 0;
   out_2379335625788386419[12] = 1;
   out_2379335625788386419[13] = 0;
   out_2379335625788386419[14] = 0;
   out_2379335625788386419[15] = 1;
   out_2379335625788386419[16] = 0;
   out_2379335625788386419[17] = 0;
   out_2379335625788386419[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_2379335625788386419[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_2379335625788386419[20] = 0;
   out_2379335625788386419[21] = state[8];
   out_2379335625788386419[22] = 0;
   out_2379335625788386419[23] = -state[6];
   out_2379335625788386419[24] = -state[5];
   out_2379335625788386419[25] = 0;
   out_2379335625788386419[26] = state[3];
   out_2379335625788386419[27] = 0;
   out_2379335625788386419[28] = 0;
   out_2379335625788386419[29] = 0;
   out_2379335625788386419[30] = 0;
   out_2379335625788386419[31] = 1;
   out_2379335625788386419[32] = 0;
   out_2379335625788386419[33] = 0;
   out_2379335625788386419[34] = 1;
   out_2379335625788386419[35] = 0;
   out_2379335625788386419[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_2379335625788386419[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_2379335625788386419[38] = 0;
   out_2379335625788386419[39] = -state[7];
   out_2379335625788386419[40] = state[6];
   out_2379335625788386419[41] = 0;
   out_2379335625788386419[42] = state[4];
   out_2379335625788386419[43] = -state[3];
   out_2379335625788386419[44] = 0;
   out_2379335625788386419[45] = 0;
   out_2379335625788386419[46] = 0;
   out_2379335625788386419[47] = 0;
   out_2379335625788386419[48] = 0;
   out_2379335625788386419[49] = 0;
   out_2379335625788386419[50] = 1;
   out_2379335625788386419[51] = 0;
   out_2379335625788386419[52] = 0;
   out_2379335625788386419[53] = 1;
}
void h_13(double *state, double *unused, double *out_9046221915928507363) {
   out_9046221915928507363[0] = state[3];
   out_9046221915928507363[1] = state[4];
   out_9046221915928507363[2] = state[5];
}
void H_13(double *state, double *unused, double *out_5909741232321303968) {
   out_5909741232321303968[0] = 0;
   out_5909741232321303968[1] = 0;
   out_5909741232321303968[2] = 0;
   out_5909741232321303968[3] = 1;
   out_5909741232321303968[4] = 0;
   out_5909741232321303968[5] = 0;
   out_5909741232321303968[6] = 0;
   out_5909741232321303968[7] = 0;
   out_5909741232321303968[8] = 0;
   out_5909741232321303968[9] = 0;
   out_5909741232321303968[10] = 0;
   out_5909741232321303968[11] = 0;
   out_5909741232321303968[12] = 0;
   out_5909741232321303968[13] = 0;
   out_5909741232321303968[14] = 0;
   out_5909741232321303968[15] = 0;
   out_5909741232321303968[16] = 0;
   out_5909741232321303968[17] = 0;
   out_5909741232321303968[18] = 0;
   out_5909741232321303968[19] = 0;
   out_5909741232321303968[20] = 0;
   out_5909741232321303968[21] = 0;
   out_5909741232321303968[22] = 1;
   out_5909741232321303968[23] = 0;
   out_5909741232321303968[24] = 0;
   out_5909741232321303968[25] = 0;
   out_5909741232321303968[26] = 0;
   out_5909741232321303968[27] = 0;
   out_5909741232321303968[28] = 0;
   out_5909741232321303968[29] = 0;
   out_5909741232321303968[30] = 0;
   out_5909741232321303968[31] = 0;
   out_5909741232321303968[32] = 0;
   out_5909741232321303968[33] = 0;
   out_5909741232321303968[34] = 0;
   out_5909741232321303968[35] = 0;
   out_5909741232321303968[36] = 0;
   out_5909741232321303968[37] = 0;
   out_5909741232321303968[38] = 0;
   out_5909741232321303968[39] = 0;
   out_5909741232321303968[40] = 0;
   out_5909741232321303968[41] = 1;
   out_5909741232321303968[42] = 0;
   out_5909741232321303968[43] = 0;
   out_5909741232321303968[44] = 0;
   out_5909741232321303968[45] = 0;
   out_5909741232321303968[46] = 0;
   out_5909741232321303968[47] = 0;
   out_5909741232321303968[48] = 0;
   out_5909741232321303968[49] = 0;
   out_5909741232321303968[50] = 0;
   out_5909741232321303968[51] = 0;
   out_5909741232321303968[52] = 0;
   out_5909741232321303968[53] = 0;
}
void h_14(double *state, double *unused, double *out_8049180129587821240) {
   out_8049180129587821240[0] = state[6];
   out_8049180129587821240[1] = state[7];
   out_8049180129587821240[2] = state[8];
}
void H_14(double *state, double *unused, double *out_8889612489411031248) {
   out_8889612489411031248[0] = 0;
   out_8889612489411031248[1] = 0;
   out_8889612489411031248[2] = 0;
   out_8889612489411031248[3] = 0;
   out_8889612489411031248[4] = 0;
   out_8889612489411031248[5] = 0;
   out_8889612489411031248[6] = 1;
   out_8889612489411031248[7] = 0;
   out_8889612489411031248[8] = 0;
   out_8889612489411031248[9] = 0;
   out_8889612489411031248[10] = 0;
   out_8889612489411031248[11] = 0;
   out_8889612489411031248[12] = 0;
   out_8889612489411031248[13] = 0;
   out_8889612489411031248[14] = 0;
   out_8889612489411031248[15] = 0;
   out_8889612489411031248[16] = 0;
   out_8889612489411031248[17] = 0;
   out_8889612489411031248[18] = 0;
   out_8889612489411031248[19] = 0;
   out_8889612489411031248[20] = 0;
   out_8889612489411031248[21] = 0;
   out_8889612489411031248[22] = 0;
   out_8889612489411031248[23] = 0;
   out_8889612489411031248[24] = 0;
   out_8889612489411031248[25] = 1;
   out_8889612489411031248[26] = 0;
   out_8889612489411031248[27] = 0;
   out_8889612489411031248[28] = 0;
   out_8889612489411031248[29] = 0;
   out_8889612489411031248[30] = 0;
   out_8889612489411031248[31] = 0;
   out_8889612489411031248[32] = 0;
   out_8889612489411031248[33] = 0;
   out_8889612489411031248[34] = 0;
   out_8889612489411031248[35] = 0;
   out_8889612489411031248[36] = 0;
   out_8889612489411031248[37] = 0;
   out_8889612489411031248[38] = 0;
   out_8889612489411031248[39] = 0;
   out_8889612489411031248[40] = 0;
   out_8889612489411031248[41] = 0;
   out_8889612489411031248[42] = 0;
   out_8889612489411031248[43] = 0;
   out_8889612489411031248[44] = 1;
   out_8889612489411031248[45] = 0;
   out_8889612489411031248[46] = 0;
   out_8889612489411031248[47] = 0;
   out_8889612489411031248[48] = 0;
   out_8889612489411031248[49] = 0;
   out_8889612489411031248[50] = 0;
   out_8889612489411031248[51] = 0;
   out_8889612489411031248[52] = 0;
   out_8889612489411031248[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_3290974577681992244) {
  err_fun(nom_x, delta_x, out_3290974577681992244);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_6438250906168994600) {
  inv_err_fun(nom_x, true_x, out_6438250906168994600);
}
void pose_H_mod_fun(double *state, double *out_8200593711862495972) {
  H_mod_fun(state, out_8200593711862495972);
}
void pose_f_fun(double *state, double dt, double *out_8267097320133083761) {
  f_fun(state,  dt, out_8267097320133083761);
}
void pose_F_fun(double *state, double dt, double *out_7400122468993955752) {
  F_fun(state,  dt, out_7400122468993955752);
}
void pose_h_4(double *state, double *unused, double *out_3314132450461943687) {
  h_4(state, unused, out_3314132450461943687);
}
void pose_H_4(double *state, double *unused, double *out_4926371633071546719) {
  H_4(state, unused, out_4926371633071546719);
}
void pose_h_10(double *state, double *unused, double *out_1356980150504861038) {
  h_10(state, unused, out_1356980150504861038);
}
void pose_H_10(double *state, double *unused, double *out_2379335625788386419) {
  H_10(state, unused, out_2379335625788386419);
}
void pose_h_13(double *state, double *unused, double *out_9046221915928507363) {
  h_13(state, unused, out_9046221915928507363);
}
void pose_H_13(double *state, double *unused, double *out_5909741232321303968) {
  H_13(state, unused, out_5909741232321303968);
}
void pose_h_14(double *state, double *unused, double *out_8049180129587821240) {
  h_14(state, unused, out_8049180129587821240);
}
void pose_H_14(double *state, double *unused, double *out_8889612489411031248) {
  H_14(state, unused, out_8889612489411031248);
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
