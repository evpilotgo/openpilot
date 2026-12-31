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
void err_fun(double *nom_x, double *delta_x, double *out_7726226485518722167) {
   out_7726226485518722167[0] = delta_x[0] + nom_x[0];
   out_7726226485518722167[1] = delta_x[1] + nom_x[1];
   out_7726226485518722167[2] = delta_x[2] + nom_x[2];
   out_7726226485518722167[3] = delta_x[3] + nom_x[3];
   out_7726226485518722167[4] = delta_x[4] + nom_x[4];
   out_7726226485518722167[5] = delta_x[5] + nom_x[5];
   out_7726226485518722167[6] = delta_x[6] + nom_x[6];
   out_7726226485518722167[7] = delta_x[7] + nom_x[7];
   out_7726226485518722167[8] = delta_x[8] + nom_x[8];
   out_7726226485518722167[9] = delta_x[9] + nom_x[9];
   out_7726226485518722167[10] = delta_x[10] + nom_x[10];
   out_7726226485518722167[11] = delta_x[11] + nom_x[11];
   out_7726226485518722167[12] = delta_x[12] + nom_x[12];
   out_7726226485518722167[13] = delta_x[13] + nom_x[13];
   out_7726226485518722167[14] = delta_x[14] + nom_x[14];
   out_7726226485518722167[15] = delta_x[15] + nom_x[15];
   out_7726226485518722167[16] = delta_x[16] + nom_x[16];
   out_7726226485518722167[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_5961834738447191298) {
   out_5961834738447191298[0] = -nom_x[0] + true_x[0];
   out_5961834738447191298[1] = -nom_x[1] + true_x[1];
   out_5961834738447191298[2] = -nom_x[2] + true_x[2];
   out_5961834738447191298[3] = -nom_x[3] + true_x[3];
   out_5961834738447191298[4] = -nom_x[4] + true_x[4];
   out_5961834738447191298[5] = -nom_x[5] + true_x[5];
   out_5961834738447191298[6] = -nom_x[6] + true_x[6];
   out_5961834738447191298[7] = -nom_x[7] + true_x[7];
   out_5961834738447191298[8] = -nom_x[8] + true_x[8];
   out_5961834738447191298[9] = -nom_x[9] + true_x[9];
   out_5961834738447191298[10] = -nom_x[10] + true_x[10];
   out_5961834738447191298[11] = -nom_x[11] + true_x[11];
   out_5961834738447191298[12] = -nom_x[12] + true_x[12];
   out_5961834738447191298[13] = -nom_x[13] + true_x[13];
   out_5961834738447191298[14] = -nom_x[14] + true_x[14];
   out_5961834738447191298[15] = -nom_x[15] + true_x[15];
   out_5961834738447191298[16] = -nom_x[16] + true_x[16];
   out_5961834738447191298[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_2124898882480126220) {
   out_2124898882480126220[0] = 1.0;
   out_2124898882480126220[1] = 0.0;
   out_2124898882480126220[2] = 0.0;
   out_2124898882480126220[3] = 0.0;
   out_2124898882480126220[4] = 0.0;
   out_2124898882480126220[5] = 0.0;
   out_2124898882480126220[6] = 0.0;
   out_2124898882480126220[7] = 0.0;
   out_2124898882480126220[8] = 0.0;
   out_2124898882480126220[9] = 0.0;
   out_2124898882480126220[10] = 0.0;
   out_2124898882480126220[11] = 0.0;
   out_2124898882480126220[12] = 0.0;
   out_2124898882480126220[13] = 0.0;
   out_2124898882480126220[14] = 0.0;
   out_2124898882480126220[15] = 0.0;
   out_2124898882480126220[16] = 0.0;
   out_2124898882480126220[17] = 0.0;
   out_2124898882480126220[18] = 0.0;
   out_2124898882480126220[19] = 1.0;
   out_2124898882480126220[20] = 0.0;
   out_2124898882480126220[21] = 0.0;
   out_2124898882480126220[22] = 0.0;
   out_2124898882480126220[23] = 0.0;
   out_2124898882480126220[24] = 0.0;
   out_2124898882480126220[25] = 0.0;
   out_2124898882480126220[26] = 0.0;
   out_2124898882480126220[27] = 0.0;
   out_2124898882480126220[28] = 0.0;
   out_2124898882480126220[29] = 0.0;
   out_2124898882480126220[30] = 0.0;
   out_2124898882480126220[31] = 0.0;
   out_2124898882480126220[32] = 0.0;
   out_2124898882480126220[33] = 0.0;
   out_2124898882480126220[34] = 0.0;
   out_2124898882480126220[35] = 0.0;
   out_2124898882480126220[36] = 0.0;
   out_2124898882480126220[37] = 0.0;
   out_2124898882480126220[38] = 1.0;
   out_2124898882480126220[39] = 0.0;
   out_2124898882480126220[40] = 0.0;
   out_2124898882480126220[41] = 0.0;
   out_2124898882480126220[42] = 0.0;
   out_2124898882480126220[43] = 0.0;
   out_2124898882480126220[44] = 0.0;
   out_2124898882480126220[45] = 0.0;
   out_2124898882480126220[46] = 0.0;
   out_2124898882480126220[47] = 0.0;
   out_2124898882480126220[48] = 0.0;
   out_2124898882480126220[49] = 0.0;
   out_2124898882480126220[50] = 0.0;
   out_2124898882480126220[51] = 0.0;
   out_2124898882480126220[52] = 0.0;
   out_2124898882480126220[53] = 0.0;
   out_2124898882480126220[54] = 0.0;
   out_2124898882480126220[55] = 0.0;
   out_2124898882480126220[56] = 0.0;
   out_2124898882480126220[57] = 1.0;
   out_2124898882480126220[58] = 0.0;
   out_2124898882480126220[59] = 0.0;
   out_2124898882480126220[60] = 0.0;
   out_2124898882480126220[61] = 0.0;
   out_2124898882480126220[62] = 0.0;
   out_2124898882480126220[63] = 0.0;
   out_2124898882480126220[64] = 0.0;
   out_2124898882480126220[65] = 0.0;
   out_2124898882480126220[66] = 0.0;
   out_2124898882480126220[67] = 0.0;
   out_2124898882480126220[68] = 0.0;
   out_2124898882480126220[69] = 0.0;
   out_2124898882480126220[70] = 0.0;
   out_2124898882480126220[71] = 0.0;
   out_2124898882480126220[72] = 0.0;
   out_2124898882480126220[73] = 0.0;
   out_2124898882480126220[74] = 0.0;
   out_2124898882480126220[75] = 0.0;
   out_2124898882480126220[76] = 1.0;
   out_2124898882480126220[77] = 0.0;
   out_2124898882480126220[78] = 0.0;
   out_2124898882480126220[79] = 0.0;
   out_2124898882480126220[80] = 0.0;
   out_2124898882480126220[81] = 0.0;
   out_2124898882480126220[82] = 0.0;
   out_2124898882480126220[83] = 0.0;
   out_2124898882480126220[84] = 0.0;
   out_2124898882480126220[85] = 0.0;
   out_2124898882480126220[86] = 0.0;
   out_2124898882480126220[87] = 0.0;
   out_2124898882480126220[88] = 0.0;
   out_2124898882480126220[89] = 0.0;
   out_2124898882480126220[90] = 0.0;
   out_2124898882480126220[91] = 0.0;
   out_2124898882480126220[92] = 0.0;
   out_2124898882480126220[93] = 0.0;
   out_2124898882480126220[94] = 0.0;
   out_2124898882480126220[95] = 1.0;
   out_2124898882480126220[96] = 0.0;
   out_2124898882480126220[97] = 0.0;
   out_2124898882480126220[98] = 0.0;
   out_2124898882480126220[99] = 0.0;
   out_2124898882480126220[100] = 0.0;
   out_2124898882480126220[101] = 0.0;
   out_2124898882480126220[102] = 0.0;
   out_2124898882480126220[103] = 0.0;
   out_2124898882480126220[104] = 0.0;
   out_2124898882480126220[105] = 0.0;
   out_2124898882480126220[106] = 0.0;
   out_2124898882480126220[107] = 0.0;
   out_2124898882480126220[108] = 0.0;
   out_2124898882480126220[109] = 0.0;
   out_2124898882480126220[110] = 0.0;
   out_2124898882480126220[111] = 0.0;
   out_2124898882480126220[112] = 0.0;
   out_2124898882480126220[113] = 0.0;
   out_2124898882480126220[114] = 1.0;
   out_2124898882480126220[115] = 0.0;
   out_2124898882480126220[116] = 0.0;
   out_2124898882480126220[117] = 0.0;
   out_2124898882480126220[118] = 0.0;
   out_2124898882480126220[119] = 0.0;
   out_2124898882480126220[120] = 0.0;
   out_2124898882480126220[121] = 0.0;
   out_2124898882480126220[122] = 0.0;
   out_2124898882480126220[123] = 0.0;
   out_2124898882480126220[124] = 0.0;
   out_2124898882480126220[125] = 0.0;
   out_2124898882480126220[126] = 0.0;
   out_2124898882480126220[127] = 0.0;
   out_2124898882480126220[128] = 0.0;
   out_2124898882480126220[129] = 0.0;
   out_2124898882480126220[130] = 0.0;
   out_2124898882480126220[131] = 0.0;
   out_2124898882480126220[132] = 0.0;
   out_2124898882480126220[133] = 1.0;
   out_2124898882480126220[134] = 0.0;
   out_2124898882480126220[135] = 0.0;
   out_2124898882480126220[136] = 0.0;
   out_2124898882480126220[137] = 0.0;
   out_2124898882480126220[138] = 0.0;
   out_2124898882480126220[139] = 0.0;
   out_2124898882480126220[140] = 0.0;
   out_2124898882480126220[141] = 0.0;
   out_2124898882480126220[142] = 0.0;
   out_2124898882480126220[143] = 0.0;
   out_2124898882480126220[144] = 0.0;
   out_2124898882480126220[145] = 0.0;
   out_2124898882480126220[146] = 0.0;
   out_2124898882480126220[147] = 0.0;
   out_2124898882480126220[148] = 0.0;
   out_2124898882480126220[149] = 0.0;
   out_2124898882480126220[150] = 0.0;
   out_2124898882480126220[151] = 0.0;
   out_2124898882480126220[152] = 1.0;
   out_2124898882480126220[153] = 0.0;
   out_2124898882480126220[154] = 0.0;
   out_2124898882480126220[155] = 0.0;
   out_2124898882480126220[156] = 0.0;
   out_2124898882480126220[157] = 0.0;
   out_2124898882480126220[158] = 0.0;
   out_2124898882480126220[159] = 0.0;
   out_2124898882480126220[160] = 0.0;
   out_2124898882480126220[161] = 0.0;
   out_2124898882480126220[162] = 0.0;
   out_2124898882480126220[163] = 0.0;
   out_2124898882480126220[164] = 0.0;
   out_2124898882480126220[165] = 0.0;
   out_2124898882480126220[166] = 0.0;
   out_2124898882480126220[167] = 0.0;
   out_2124898882480126220[168] = 0.0;
   out_2124898882480126220[169] = 0.0;
   out_2124898882480126220[170] = 0.0;
   out_2124898882480126220[171] = 1.0;
   out_2124898882480126220[172] = 0.0;
   out_2124898882480126220[173] = 0.0;
   out_2124898882480126220[174] = 0.0;
   out_2124898882480126220[175] = 0.0;
   out_2124898882480126220[176] = 0.0;
   out_2124898882480126220[177] = 0.0;
   out_2124898882480126220[178] = 0.0;
   out_2124898882480126220[179] = 0.0;
   out_2124898882480126220[180] = 0.0;
   out_2124898882480126220[181] = 0.0;
   out_2124898882480126220[182] = 0.0;
   out_2124898882480126220[183] = 0.0;
   out_2124898882480126220[184] = 0.0;
   out_2124898882480126220[185] = 0.0;
   out_2124898882480126220[186] = 0.0;
   out_2124898882480126220[187] = 0.0;
   out_2124898882480126220[188] = 0.0;
   out_2124898882480126220[189] = 0.0;
   out_2124898882480126220[190] = 1.0;
   out_2124898882480126220[191] = 0.0;
   out_2124898882480126220[192] = 0.0;
   out_2124898882480126220[193] = 0.0;
   out_2124898882480126220[194] = 0.0;
   out_2124898882480126220[195] = 0.0;
   out_2124898882480126220[196] = 0.0;
   out_2124898882480126220[197] = 0.0;
   out_2124898882480126220[198] = 0.0;
   out_2124898882480126220[199] = 0.0;
   out_2124898882480126220[200] = 0.0;
   out_2124898882480126220[201] = 0.0;
   out_2124898882480126220[202] = 0.0;
   out_2124898882480126220[203] = 0.0;
   out_2124898882480126220[204] = 0.0;
   out_2124898882480126220[205] = 0.0;
   out_2124898882480126220[206] = 0.0;
   out_2124898882480126220[207] = 0.0;
   out_2124898882480126220[208] = 0.0;
   out_2124898882480126220[209] = 1.0;
   out_2124898882480126220[210] = 0.0;
   out_2124898882480126220[211] = 0.0;
   out_2124898882480126220[212] = 0.0;
   out_2124898882480126220[213] = 0.0;
   out_2124898882480126220[214] = 0.0;
   out_2124898882480126220[215] = 0.0;
   out_2124898882480126220[216] = 0.0;
   out_2124898882480126220[217] = 0.0;
   out_2124898882480126220[218] = 0.0;
   out_2124898882480126220[219] = 0.0;
   out_2124898882480126220[220] = 0.0;
   out_2124898882480126220[221] = 0.0;
   out_2124898882480126220[222] = 0.0;
   out_2124898882480126220[223] = 0.0;
   out_2124898882480126220[224] = 0.0;
   out_2124898882480126220[225] = 0.0;
   out_2124898882480126220[226] = 0.0;
   out_2124898882480126220[227] = 0.0;
   out_2124898882480126220[228] = 1.0;
   out_2124898882480126220[229] = 0.0;
   out_2124898882480126220[230] = 0.0;
   out_2124898882480126220[231] = 0.0;
   out_2124898882480126220[232] = 0.0;
   out_2124898882480126220[233] = 0.0;
   out_2124898882480126220[234] = 0.0;
   out_2124898882480126220[235] = 0.0;
   out_2124898882480126220[236] = 0.0;
   out_2124898882480126220[237] = 0.0;
   out_2124898882480126220[238] = 0.0;
   out_2124898882480126220[239] = 0.0;
   out_2124898882480126220[240] = 0.0;
   out_2124898882480126220[241] = 0.0;
   out_2124898882480126220[242] = 0.0;
   out_2124898882480126220[243] = 0.0;
   out_2124898882480126220[244] = 0.0;
   out_2124898882480126220[245] = 0.0;
   out_2124898882480126220[246] = 0.0;
   out_2124898882480126220[247] = 1.0;
   out_2124898882480126220[248] = 0.0;
   out_2124898882480126220[249] = 0.0;
   out_2124898882480126220[250] = 0.0;
   out_2124898882480126220[251] = 0.0;
   out_2124898882480126220[252] = 0.0;
   out_2124898882480126220[253] = 0.0;
   out_2124898882480126220[254] = 0.0;
   out_2124898882480126220[255] = 0.0;
   out_2124898882480126220[256] = 0.0;
   out_2124898882480126220[257] = 0.0;
   out_2124898882480126220[258] = 0.0;
   out_2124898882480126220[259] = 0.0;
   out_2124898882480126220[260] = 0.0;
   out_2124898882480126220[261] = 0.0;
   out_2124898882480126220[262] = 0.0;
   out_2124898882480126220[263] = 0.0;
   out_2124898882480126220[264] = 0.0;
   out_2124898882480126220[265] = 0.0;
   out_2124898882480126220[266] = 1.0;
   out_2124898882480126220[267] = 0.0;
   out_2124898882480126220[268] = 0.0;
   out_2124898882480126220[269] = 0.0;
   out_2124898882480126220[270] = 0.0;
   out_2124898882480126220[271] = 0.0;
   out_2124898882480126220[272] = 0.0;
   out_2124898882480126220[273] = 0.0;
   out_2124898882480126220[274] = 0.0;
   out_2124898882480126220[275] = 0.0;
   out_2124898882480126220[276] = 0.0;
   out_2124898882480126220[277] = 0.0;
   out_2124898882480126220[278] = 0.0;
   out_2124898882480126220[279] = 0.0;
   out_2124898882480126220[280] = 0.0;
   out_2124898882480126220[281] = 0.0;
   out_2124898882480126220[282] = 0.0;
   out_2124898882480126220[283] = 0.0;
   out_2124898882480126220[284] = 0.0;
   out_2124898882480126220[285] = 1.0;
   out_2124898882480126220[286] = 0.0;
   out_2124898882480126220[287] = 0.0;
   out_2124898882480126220[288] = 0.0;
   out_2124898882480126220[289] = 0.0;
   out_2124898882480126220[290] = 0.0;
   out_2124898882480126220[291] = 0.0;
   out_2124898882480126220[292] = 0.0;
   out_2124898882480126220[293] = 0.0;
   out_2124898882480126220[294] = 0.0;
   out_2124898882480126220[295] = 0.0;
   out_2124898882480126220[296] = 0.0;
   out_2124898882480126220[297] = 0.0;
   out_2124898882480126220[298] = 0.0;
   out_2124898882480126220[299] = 0.0;
   out_2124898882480126220[300] = 0.0;
   out_2124898882480126220[301] = 0.0;
   out_2124898882480126220[302] = 0.0;
   out_2124898882480126220[303] = 0.0;
   out_2124898882480126220[304] = 1.0;
   out_2124898882480126220[305] = 0.0;
   out_2124898882480126220[306] = 0.0;
   out_2124898882480126220[307] = 0.0;
   out_2124898882480126220[308] = 0.0;
   out_2124898882480126220[309] = 0.0;
   out_2124898882480126220[310] = 0.0;
   out_2124898882480126220[311] = 0.0;
   out_2124898882480126220[312] = 0.0;
   out_2124898882480126220[313] = 0.0;
   out_2124898882480126220[314] = 0.0;
   out_2124898882480126220[315] = 0.0;
   out_2124898882480126220[316] = 0.0;
   out_2124898882480126220[317] = 0.0;
   out_2124898882480126220[318] = 0.0;
   out_2124898882480126220[319] = 0.0;
   out_2124898882480126220[320] = 0.0;
   out_2124898882480126220[321] = 0.0;
   out_2124898882480126220[322] = 0.0;
   out_2124898882480126220[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_236500621058746976) {
   out_236500621058746976[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_236500621058746976[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_236500621058746976[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_236500621058746976[3] = dt*state[12] + state[3];
   out_236500621058746976[4] = dt*state[13] + state[4];
   out_236500621058746976[5] = dt*state[14] + state[5];
   out_236500621058746976[6] = state[6];
   out_236500621058746976[7] = state[7];
   out_236500621058746976[8] = state[8];
   out_236500621058746976[9] = state[9];
   out_236500621058746976[10] = state[10];
   out_236500621058746976[11] = state[11];
   out_236500621058746976[12] = state[12];
   out_236500621058746976[13] = state[13];
   out_236500621058746976[14] = state[14];
   out_236500621058746976[15] = state[15];
   out_236500621058746976[16] = state[16];
   out_236500621058746976[17] = state[17];
}
void F_fun(double *state, double dt, double *out_6446214207559353645) {
   out_6446214207559353645[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6446214207559353645[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6446214207559353645[2] = 0;
   out_6446214207559353645[3] = 0;
   out_6446214207559353645[4] = 0;
   out_6446214207559353645[5] = 0;
   out_6446214207559353645[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6446214207559353645[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6446214207559353645[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6446214207559353645[9] = 0;
   out_6446214207559353645[10] = 0;
   out_6446214207559353645[11] = 0;
   out_6446214207559353645[12] = 0;
   out_6446214207559353645[13] = 0;
   out_6446214207559353645[14] = 0;
   out_6446214207559353645[15] = 0;
   out_6446214207559353645[16] = 0;
   out_6446214207559353645[17] = 0;
   out_6446214207559353645[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6446214207559353645[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6446214207559353645[20] = 0;
   out_6446214207559353645[21] = 0;
   out_6446214207559353645[22] = 0;
   out_6446214207559353645[23] = 0;
   out_6446214207559353645[24] = 0;
   out_6446214207559353645[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6446214207559353645[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6446214207559353645[27] = 0;
   out_6446214207559353645[28] = 0;
   out_6446214207559353645[29] = 0;
   out_6446214207559353645[30] = 0;
   out_6446214207559353645[31] = 0;
   out_6446214207559353645[32] = 0;
   out_6446214207559353645[33] = 0;
   out_6446214207559353645[34] = 0;
   out_6446214207559353645[35] = 0;
   out_6446214207559353645[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6446214207559353645[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6446214207559353645[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6446214207559353645[39] = 0;
   out_6446214207559353645[40] = 0;
   out_6446214207559353645[41] = 0;
   out_6446214207559353645[42] = 0;
   out_6446214207559353645[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6446214207559353645[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6446214207559353645[45] = 0;
   out_6446214207559353645[46] = 0;
   out_6446214207559353645[47] = 0;
   out_6446214207559353645[48] = 0;
   out_6446214207559353645[49] = 0;
   out_6446214207559353645[50] = 0;
   out_6446214207559353645[51] = 0;
   out_6446214207559353645[52] = 0;
   out_6446214207559353645[53] = 0;
   out_6446214207559353645[54] = 0;
   out_6446214207559353645[55] = 0;
   out_6446214207559353645[56] = 0;
   out_6446214207559353645[57] = 1;
   out_6446214207559353645[58] = 0;
   out_6446214207559353645[59] = 0;
   out_6446214207559353645[60] = 0;
   out_6446214207559353645[61] = 0;
   out_6446214207559353645[62] = 0;
   out_6446214207559353645[63] = 0;
   out_6446214207559353645[64] = 0;
   out_6446214207559353645[65] = 0;
   out_6446214207559353645[66] = dt;
   out_6446214207559353645[67] = 0;
   out_6446214207559353645[68] = 0;
   out_6446214207559353645[69] = 0;
   out_6446214207559353645[70] = 0;
   out_6446214207559353645[71] = 0;
   out_6446214207559353645[72] = 0;
   out_6446214207559353645[73] = 0;
   out_6446214207559353645[74] = 0;
   out_6446214207559353645[75] = 0;
   out_6446214207559353645[76] = 1;
   out_6446214207559353645[77] = 0;
   out_6446214207559353645[78] = 0;
   out_6446214207559353645[79] = 0;
   out_6446214207559353645[80] = 0;
   out_6446214207559353645[81] = 0;
   out_6446214207559353645[82] = 0;
   out_6446214207559353645[83] = 0;
   out_6446214207559353645[84] = 0;
   out_6446214207559353645[85] = dt;
   out_6446214207559353645[86] = 0;
   out_6446214207559353645[87] = 0;
   out_6446214207559353645[88] = 0;
   out_6446214207559353645[89] = 0;
   out_6446214207559353645[90] = 0;
   out_6446214207559353645[91] = 0;
   out_6446214207559353645[92] = 0;
   out_6446214207559353645[93] = 0;
   out_6446214207559353645[94] = 0;
   out_6446214207559353645[95] = 1;
   out_6446214207559353645[96] = 0;
   out_6446214207559353645[97] = 0;
   out_6446214207559353645[98] = 0;
   out_6446214207559353645[99] = 0;
   out_6446214207559353645[100] = 0;
   out_6446214207559353645[101] = 0;
   out_6446214207559353645[102] = 0;
   out_6446214207559353645[103] = 0;
   out_6446214207559353645[104] = dt;
   out_6446214207559353645[105] = 0;
   out_6446214207559353645[106] = 0;
   out_6446214207559353645[107] = 0;
   out_6446214207559353645[108] = 0;
   out_6446214207559353645[109] = 0;
   out_6446214207559353645[110] = 0;
   out_6446214207559353645[111] = 0;
   out_6446214207559353645[112] = 0;
   out_6446214207559353645[113] = 0;
   out_6446214207559353645[114] = 1;
   out_6446214207559353645[115] = 0;
   out_6446214207559353645[116] = 0;
   out_6446214207559353645[117] = 0;
   out_6446214207559353645[118] = 0;
   out_6446214207559353645[119] = 0;
   out_6446214207559353645[120] = 0;
   out_6446214207559353645[121] = 0;
   out_6446214207559353645[122] = 0;
   out_6446214207559353645[123] = 0;
   out_6446214207559353645[124] = 0;
   out_6446214207559353645[125] = 0;
   out_6446214207559353645[126] = 0;
   out_6446214207559353645[127] = 0;
   out_6446214207559353645[128] = 0;
   out_6446214207559353645[129] = 0;
   out_6446214207559353645[130] = 0;
   out_6446214207559353645[131] = 0;
   out_6446214207559353645[132] = 0;
   out_6446214207559353645[133] = 1;
   out_6446214207559353645[134] = 0;
   out_6446214207559353645[135] = 0;
   out_6446214207559353645[136] = 0;
   out_6446214207559353645[137] = 0;
   out_6446214207559353645[138] = 0;
   out_6446214207559353645[139] = 0;
   out_6446214207559353645[140] = 0;
   out_6446214207559353645[141] = 0;
   out_6446214207559353645[142] = 0;
   out_6446214207559353645[143] = 0;
   out_6446214207559353645[144] = 0;
   out_6446214207559353645[145] = 0;
   out_6446214207559353645[146] = 0;
   out_6446214207559353645[147] = 0;
   out_6446214207559353645[148] = 0;
   out_6446214207559353645[149] = 0;
   out_6446214207559353645[150] = 0;
   out_6446214207559353645[151] = 0;
   out_6446214207559353645[152] = 1;
   out_6446214207559353645[153] = 0;
   out_6446214207559353645[154] = 0;
   out_6446214207559353645[155] = 0;
   out_6446214207559353645[156] = 0;
   out_6446214207559353645[157] = 0;
   out_6446214207559353645[158] = 0;
   out_6446214207559353645[159] = 0;
   out_6446214207559353645[160] = 0;
   out_6446214207559353645[161] = 0;
   out_6446214207559353645[162] = 0;
   out_6446214207559353645[163] = 0;
   out_6446214207559353645[164] = 0;
   out_6446214207559353645[165] = 0;
   out_6446214207559353645[166] = 0;
   out_6446214207559353645[167] = 0;
   out_6446214207559353645[168] = 0;
   out_6446214207559353645[169] = 0;
   out_6446214207559353645[170] = 0;
   out_6446214207559353645[171] = 1;
   out_6446214207559353645[172] = 0;
   out_6446214207559353645[173] = 0;
   out_6446214207559353645[174] = 0;
   out_6446214207559353645[175] = 0;
   out_6446214207559353645[176] = 0;
   out_6446214207559353645[177] = 0;
   out_6446214207559353645[178] = 0;
   out_6446214207559353645[179] = 0;
   out_6446214207559353645[180] = 0;
   out_6446214207559353645[181] = 0;
   out_6446214207559353645[182] = 0;
   out_6446214207559353645[183] = 0;
   out_6446214207559353645[184] = 0;
   out_6446214207559353645[185] = 0;
   out_6446214207559353645[186] = 0;
   out_6446214207559353645[187] = 0;
   out_6446214207559353645[188] = 0;
   out_6446214207559353645[189] = 0;
   out_6446214207559353645[190] = 1;
   out_6446214207559353645[191] = 0;
   out_6446214207559353645[192] = 0;
   out_6446214207559353645[193] = 0;
   out_6446214207559353645[194] = 0;
   out_6446214207559353645[195] = 0;
   out_6446214207559353645[196] = 0;
   out_6446214207559353645[197] = 0;
   out_6446214207559353645[198] = 0;
   out_6446214207559353645[199] = 0;
   out_6446214207559353645[200] = 0;
   out_6446214207559353645[201] = 0;
   out_6446214207559353645[202] = 0;
   out_6446214207559353645[203] = 0;
   out_6446214207559353645[204] = 0;
   out_6446214207559353645[205] = 0;
   out_6446214207559353645[206] = 0;
   out_6446214207559353645[207] = 0;
   out_6446214207559353645[208] = 0;
   out_6446214207559353645[209] = 1;
   out_6446214207559353645[210] = 0;
   out_6446214207559353645[211] = 0;
   out_6446214207559353645[212] = 0;
   out_6446214207559353645[213] = 0;
   out_6446214207559353645[214] = 0;
   out_6446214207559353645[215] = 0;
   out_6446214207559353645[216] = 0;
   out_6446214207559353645[217] = 0;
   out_6446214207559353645[218] = 0;
   out_6446214207559353645[219] = 0;
   out_6446214207559353645[220] = 0;
   out_6446214207559353645[221] = 0;
   out_6446214207559353645[222] = 0;
   out_6446214207559353645[223] = 0;
   out_6446214207559353645[224] = 0;
   out_6446214207559353645[225] = 0;
   out_6446214207559353645[226] = 0;
   out_6446214207559353645[227] = 0;
   out_6446214207559353645[228] = 1;
   out_6446214207559353645[229] = 0;
   out_6446214207559353645[230] = 0;
   out_6446214207559353645[231] = 0;
   out_6446214207559353645[232] = 0;
   out_6446214207559353645[233] = 0;
   out_6446214207559353645[234] = 0;
   out_6446214207559353645[235] = 0;
   out_6446214207559353645[236] = 0;
   out_6446214207559353645[237] = 0;
   out_6446214207559353645[238] = 0;
   out_6446214207559353645[239] = 0;
   out_6446214207559353645[240] = 0;
   out_6446214207559353645[241] = 0;
   out_6446214207559353645[242] = 0;
   out_6446214207559353645[243] = 0;
   out_6446214207559353645[244] = 0;
   out_6446214207559353645[245] = 0;
   out_6446214207559353645[246] = 0;
   out_6446214207559353645[247] = 1;
   out_6446214207559353645[248] = 0;
   out_6446214207559353645[249] = 0;
   out_6446214207559353645[250] = 0;
   out_6446214207559353645[251] = 0;
   out_6446214207559353645[252] = 0;
   out_6446214207559353645[253] = 0;
   out_6446214207559353645[254] = 0;
   out_6446214207559353645[255] = 0;
   out_6446214207559353645[256] = 0;
   out_6446214207559353645[257] = 0;
   out_6446214207559353645[258] = 0;
   out_6446214207559353645[259] = 0;
   out_6446214207559353645[260] = 0;
   out_6446214207559353645[261] = 0;
   out_6446214207559353645[262] = 0;
   out_6446214207559353645[263] = 0;
   out_6446214207559353645[264] = 0;
   out_6446214207559353645[265] = 0;
   out_6446214207559353645[266] = 1;
   out_6446214207559353645[267] = 0;
   out_6446214207559353645[268] = 0;
   out_6446214207559353645[269] = 0;
   out_6446214207559353645[270] = 0;
   out_6446214207559353645[271] = 0;
   out_6446214207559353645[272] = 0;
   out_6446214207559353645[273] = 0;
   out_6446214207559353645[274] = 0;
   out_6446214207559353645[275] = 0;
   out_6446214207559353645[276] = 0;
   out_6446214207559353645[277] = 0;
   out_6446214207559353645[278] = 0;
   out_6446214207559353645[279] = 0;
   out_6446214207559353645[280] = 0;
   out_6446214207559353645[281] = 0;
   out_6446214207559353645[282] = 0;
   out_6446214207559353645[283] = 0;
   out_6446214207559353645[284] = 0;
   out_6446214207559353645[285] = 1;
   out_6446214207559353645[286] = 0;
   out_6446214207559353645[287] = 0;
   out_6446214207559353645[288] = 0;
   out_6446214207559353645[289] = 0;
   out_6446214207559353645[290] = 0;
   out_6446214207559353645[291] = 0;
   out_6446214207559353645[292] = 0;
   out_6446214207559353645[293] = 0;
   out_6446214207559353645[294] = 0;
   out_6446214207559353645[295] = 0;
   out_6446214207559353645[296] = 0;
   out_6446214207559353645[297] = 0;
   out_6446214207559353645[298] = 0;
   out_6446214207559353645[299] = 0;
   out_6446214207559353645[300] = 0;
   out_6446214207559353645[301] = 0;
   out_6446214207559353645[302] = 0;
   out_6446214207559353645[303] = 0;
   out_6446214207559353645[304] = 1;
   out_6446214207559353645[305] = 0;
   out_6446214207559353645[306] = 0;
   out_6446214207559353645[307] = 0;
   out_6446214207559353645[308] = 0;
   out_6446214207559353645[309] = 0;
   out_6446214207559353645[310] = 0;
   out_6446214207559353645[311] = 0;
   out_6446214207559353645[312] = 0;
   out_6446214207559353645[313] = 0;
   out_6446214207559353645[314] = 0;
   out_6446214207559353645[315] = 0;
   out_6446214207559353645[316] = 0;
   out_6446214207559353645[317] = 0;
   out_6446214207559353645[318] = 0;
   out_6446214207559353645[319] = 0;
   out_6446214207559353645[320] = 0;
   out_6446214207559353645[321] = 0;
   out_6446214207559353645[322] = 0;
   out_6446214207559353645[323] = 1;
}
void h_4(double *state, double *unused, double *out_4982881910982811474) {
   out_4982881910982811474[0] = state[6] + state[9];
   out_4982881910982811474[1] = state[7] + state[10];
   out_4982881910982811474[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_3027619502558954515) {
   out_3027619502558954515[0] = 0;
   out_3027619502558954515[1] = 0;
   out_3027619502558954515[2] = 0;
   out_3027619502558954515[3] = 0;
   out_3027619502558954515[4] = 0;
   out_3027619502558954515[5] = 0;
   out_3027619502558954515[6] = 1;
   out_3027619502558954515[7] = 0;
   out_3027619502558954515[8] = 0;
   out_3027619502558954515[9] = 1;
   out_3027619502558954515[10] = 0;
   out_3027619502558954515[11] = 0;
   out_3027619502558954515[12] = 0;
   out_3027619502558954515[13] = 0;
   out_3027619502558954515[14] = 0;
   out_3027619502558954515[15] = 0;
   out_3027619502558954515[16] = 0;
   out_3027619502558954515[17] = 0;
   out_3027619502558954515[18] = 0;
   out_3027619502558954515[19] = 0;
   out_3027619502558954515[20] = 0;
   out_3027619502558954515[21] = 0;
   out_3027619502558954515[22] = 0;
   out_3027619502558954515[23] = 0;
   out_3027619502558954515[24] = 0;
   out_3027619502558954515[25] = 1;
   out_3027619502558954515[26] = 0;
   out_3027619502558954515[27] = 0;
   out_3027619502558954515[28] = 1;
   out_3027619502558954515[29] = 0;
   out_3027619502558954515[30] = 0;
   out_3027619502558954515[31] = 0;
   out_3027619502558954515[32] = 0;
   out_3027619502558954515[33] = 0;
   out_3027619502558954515[34] = 0;
   out_3027619502558954515[35] = 0;
   out_3027619502558954515[36] = 0;
   out_3027619502558954515[37] = 0;
   out_3027619502558954515[38] = 0;
   out_3027619502558954515[39] = 0;
   out_3027619502558954515[40] = 0;
   out_3027619502558954515[41] = 0;
   out_3027619502558954515[42] = 0;
   out_3027619502558954515[43] = 0;
   out_3027619502558954515[44] = 1;
   out_3027619502558954515[45] = 0;
   out_3027619502558954515[46] = 0;
   out_3027619502558954515[47] = 1;
   out_3027619502558954515[48] = 0;
   out_3027619502558954515[49] = 0;
   out_3027619502558954515[50] = 0;
   out_3027619502558954515[51] = 0;
   out_3027619502558954515[52] = 0;
   out_3027619502558954515[53] = 0;
}
void h_10(double *state, double *unused, double *out_1615753588813983655) {
   out_1615753588813983655[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_1615753588813983655[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_1615753588813983655[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_4159333537290713790) {
   out_4159333537290713790[0] = 0;
   out_4159333537290713790[1] = 9.8100000000000005*cos(state[1]);
   out_4159333537290713790[2] = 0;
   out_4159333537290713790[3] = 0;
   out_4159333537290713790[4] = -state[8];
   out_4159333537290713790[5] = state[7];
   out_4159333537290713790[6] = 0;
   out_4159333537290713790[7] = state[5];
   out_4159333537290713790[8] = -state[4];
   out_4159333537290713790[9] = 0;
   out_4159333537290713790[10] = 0;
   out_4159333537290713790[11] = 0;
   out_4159333537290713790[12] = 1;
   out_4159333537290713790[13] = 0;
   out_4159333537290713790[14] = 0;
   out_4159333537290713790[15] = 1;
   out_4159333537290713790[16] = 0;
   out_4159333537290713790[17] = 0;
   out_4159333537290713790[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_4159333537290713790[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_4159333537290713790[20] = 0;
   out_4159333537290713790[21] = state[8];
   out_4159333537290713790[22] = 0;
   out_4159333537290713790[23] = -state[6];
   out_4159333537290713790[24] = -state[5];
   out_4159333537290713790[25] = 0;
   out_4159333537290713790[26] = state[3];
   out_4159333537290713790[27] = 0;
   out_4159333537290713790[28] = 0;
   out_4159333537290713790[29] = 0;
   out_4159333537290713790[30] = 0;
   out_4159333537290713790[31] = 1;
   out_4159333537290713790[32] = 0;
   out_4159333537290713790[33] = 0;
   out_4159333537290713790[34] = 1;
   out_4159333537290713790[35] = 0;
   out_4159333537290713790[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_4159333537290713790[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_4159333537290713790[38] = 0;
   out_4159333537290713790[39] = -state[7];
   out_4159333537290713790[40] = state[6];
   out_4159333537290713790[41] = 0;
   out_4159333537290713790[42] = state[4];
   out_4159333537290713790[43] = -state[3];
   out_4159333537290713790[44] = 0;
   out_4159333537290713790[45] = 0;
   out_4159333537290713790[46] = 0;
   out_4159333537290713790[47] = 0;
   out_4159333537290713790[48] = 0;
   out_4159333537290713790[49] = 0;
   out_4159333537290713790[50] = 1;
   out_4159333537290713790[51] = 0;
   out_4159333537290713790[52] = 0;
   out_4159333537290713790[53] = 1;
}
void h_13(double *state, double *unused, double *out_8248403222222140695) {
   out_8248403222222140695[0] = state[3];
   out_8248403222222140695[1] = state[4];
   out_8248403222222140695[2] = state[5];
}
void H_13(double *state, double *unused, double *out_6239893327891287316) {
   out_6239893327891287316[0] = 0;
   out_6239893327891287316[1] = 0;
   out_6239893327891287316[2] = 0;
   out_6239893327891287316[3] = 1;
   out_6239893327891287316[4] = 0;
   out_6239893327891287316[5] = 0;
   out_6239893327891287316[6] = 0;
   out_6239893327891287316[7] = 0;
   out_6239893327891287316[8] = 0;
   out_6239893327891287316[9] = 0;
   out_6239893327891287316[10] = 0;
   out_6239893327891287316[11] = 0;
   out_6239893327891287316[12] = 0;
   out_6239893327891287316[13] = 0;
   out_6239893327891287316[14] = 0;
   out_6239893327891287316[15] = 0;
   out_6239893327891287316[16] = 0;
   out_6239893327891287316[17] = 0;
   out_6239893327891287316[18] = 0;
   out_6239893327891287316[19] = 0;
   out_6239893327891287316[20] = 0;
   out_6239893327891287316[21] = 0;
   out_6239893327891287316[22] = 1;
   out_6239893327891287316[23] = 0;
   out_6239893327891287316[24] = 0;
   out_6239893327891287316[25] = 0;
   out_6239893327891287316[26] = 0;
   out_6239893327891287316[27] = 0;
   out_6239893327891287316[28] = 0;
   out_6239893327891287316[29] = 0;
   out_6239893327891287316[30] = 0;
   out_6239893327891287316[31] = 0;
   out_6239893327891287316[32] = 0;
   out_6239893327891287316[33] = 0;
   out_6239893327891287316[34] = 0;
   out_6239893327891287316[35] = 0;
   out_6239893327891287316[36] = 0;
   out_6239893327891287316[37] = 0;
   out_6239893327891287316[38] = 0;
   out_6239893327891287316[39] = 0;
   out_6239893327891287316[40] = 0;
   out_6239893327891287316[41] = 1;
   out_6239893327891287316[42] = 0;
   out_6239893327891287316[43] = 0;
   out_6239893327891287316[44] = 0;
   out_6239893327891287316[45] = 0;
   out_6239893327891287316[46] = 0;
   out_6239893327891287316[47] = 0;
   out_6239893327891287316[48] = 0;
   out_6239893327891287316[49] = 0;
   out_6239893327891287316[50] = 0;
   out_6239893327891287316[51] = 0;
   out_6239893327891287316[52] = 0;
   out_6239893327891287316[53] = 0;
}
void h_14(double *state, double *unused, double *out_5567704548513585308) {
   out_5567704548513585308[0] = state[6];
   out_5567704548513585308[1] = state[7];
   out_5567704548513585308[2] = state[8];
}
void H_14(double *state, double *unused, double *out_6990860358898439044) {
   out_6990860358898439044[0] = 0;
   out_6990860358898439044[1] = 0;
   out_6990860358898439044[2] = 0;
   out_6990860358898439044[3] = 0;
   out_6990860358898439044[4] = 0;
   out_6990860358898439044[5] = 0;
   out_6990860358898439044[6] = 1;
   out_6990860358898439044[7] = 0;
   out_6990860358898439044[8] = 0;
   out_6990860358898439044[9] = 0;
   out_6990860358898439044[10] = 0;
   out_6990860358898439044[11] = 0;
   out_6990860358898439044[12] = 0;
   out_6990860358898439044[13] = 0;
   out_6990860358898439044[14] = 0;
   out_6990860358898439044[15] = 0;
   out_6990860358898439044[16] = 0;
   out_6990860358898439044[17] = 0;
   out_6990860358898439044[18] = 0;
   out_6990860358898439044[19] = 0;
   out_6990860358898439044[20] = 0;
   out_6990860358898439044[21] = 0;
   out_6990860358898439044[22] = 0;
   out_6990860358898439044[23] = 0;
   out_6990860358898439044[24] = 0;
   out_6990860358898439044[25] = 1;
   out_6990860358898439044[26] = 0;
   out_6990860358898439044[27] = 0;
   out_6990860358898439044[28] = 0;
   out_6990860358898439044[29] = 0;
   out_6990860358898439044[30] = 0;
   out_6990860358898439044[31] = 0;
   out_6990860358898439044[32] = 0;
   out_6990860358898439044[33] = 0;
   out_6990860358898439044[34] = 0;
   out_6990860358898439044[35] = 0;
   out_6990860358898439044[36] = 0;
   out_6990860358898439044[37] = 0;
   out_6990860358898439044[38] = 0;
   out_6990860358898439044[39] = 0;
   out_6990860358898439044[40] = 0;
   out_6990860358898439044[41] = 0;
   out_6990860358898439044[42] = 0;
   out_6990860358898439044[43] = 0;
   out_6990860358898439044[44] = 1;
   out_6990860358898439044[45] = 0;
   out_6990860358898439044[46] = 0;
   out_6990860358898439044[47] = 0;
   out_6990860358898439044[48] = 0;
   out_6990860358898439044[49] = 0;
   out_6990860358898439044[50] = 0;
   out_6990860358898439044[51] = 0;
   out_6990860358898439044[52] = 0;
   out_6990860358898439044[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_7726226485518722167) {
  err_fun(nom_x, delta_x, out_7726226485518722167);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_5961834738447191298) {
  inv_err_fun(nom_x, true_x, out_5961834738447191298);
}
void pose_H_mod_fun(double *state, double *out_2124898882480126220) {
  H_mod_fun(state, out_2124898882480126220);
}
void pose_f_fun(double *state, double dt, double *out_236500621058746976) {
  f_fun(state,  dt, out_236500621058746976);
}
void pose_F_fun(double *state, double dt, double *out_6446214207559353645) {
  F_fun(state,  dt, out_6446214207559353645);
}
void pose_h_4(double *state, double *unused, double *out_4982881910982811474) {
  h_4(state, unused, out_4982881910982811474);
}
void pose_H_4(double *state, double *unused, double *out_3027619502558954515) {
  H_4(state, unused, out_3027619502558954515);
}
void pose_h_10(double *state, double *unused, double *out_1615753588813983655) {
  h_10(state, unused, out_1615753588813983655);
}
void pose_H_10(double *state, double *unused, double *out_4159333537290713790) {
  H_10(state, unused, out_4159333537290713790);
}
void pose_h_13(double *state, double *unused, double *out_8248403222222140695) {
  h_13(state, unused, out_8248403222222140695);
}
void pose_H_13(double *state, double *unused, double *out_6239893327891287316) {
  H_13(state, unused, out_6239893327891287316);
}
void pose_h_14(double *state, double *unused, double *out_5567704548513585308) {
  h_14(state, unused, out_5567704548513585308);
}
void pose_H_14(double *state, double *unused, double *out_6990860358898439044) {
  H_14(state, unused, out_6990860358898439044);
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
