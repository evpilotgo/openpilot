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
void err_fun(double *nom_x, double *delta_x, double *out_7860836737506847387) {
   out_7860836737506847387[0] = delta_x[0] + nom_x[0];
   out_7860836737506847387[1] = delta_x[1] + nom_x[1];
   out_7860836737506847387[2] = delta_x[2] + nom_x[2];
   out_7860836737506847387[3] = delta_x[3] + nom_x[3];
   out_7860836737506847387[4] = delta_x[4] + nom_x[4];
   out_7860836737506847387[5] = delta_x[5] + nom_x[5];
   out_7860836737506847387[6] = delta_x[6] + nom_x[6];
   out_7860836737506847387[7] = delta_x[7] + nom_x[7];
   out_7860836737506847387[8] = delta_x[8] + nom_x[8];
   out_7860836737506847387[9] = delta_x[9] + nom_x[9];
   out_7860836737506847387[10] = delta_x[10] + nom_x[10];
   out_7860836737506847387[11] = delta_x[11] + nom_x[11];
   out_7860836737506847387[12] = delta_x[12] + nom_x[12];
   out_7860836737506847387[13] = delta_x[13] + nom_x[13];
   out_7860836737506847387[14] = delta_x[14] + nom_x[14];
   out_7860836737506847387[15] = delta_x[15] + nom_x[15];
   out_7860836737506847387[16] = delta_x[16] + nom_x[16];
   out_7860836737506847387[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_1750645416775848842) {
   out_1750645416775848842[0] = -nom_x[0] + true_x[0];
   out_1750645416775848842[1] = -nom_x[1] + true_x[1];
   out_1750645416775848842[2] = -nom_x[2] + true_x[2];
   out_1750645416775848842[3] = -nom_x[3] + true_x[3];
   out_1750645416775848842[4] = -nom_x[4] + true_x[4];
   out_1750645416775848842[5] = -nom_x[5] + true_x[5];
   out_1750645416775848842[6] = -nom_x[6] + true_x[6];
   out_1750645416775848842[7] = -nom_x[7] + true_x[7];
   out_1750645416775848842[8] = -nom_x[8] + true_x[8];
   out_1750645416775848842[9] = -nom_x[9] + true_x[9];
   out_1750645416775848842[10] = -nom_x[10] + true_x[10];
   out_1750645416775848842[11] = -nom_x[11] + true_x[11];
   out_1750645416775848842[12] = -nom_x[12] + true_x[12];
   out_1750645416775848842[13] = -nom_x[13] + true_x[13];
   out_1750645416775848842[14] = -nom_x[14] + true_x[14];
   out_1750645416775848842[15] = -nom_x[15] + true_x[15];
   out_1750645416775848842[16] = -nom_x[16] + true_x[16];
   out_1750645416775848842[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_4813133001218466311) {
   out_4813133001218466311[0] = 1.0;
   out_4813133001218466311[1] = 0.0;
   out_4813133001218466311[2] = 0.0;
   out_4813133001218466311[3] = 0.0;
   out_4813133001218466311[4] = 0.0;
   out_4813133001218466311[5] = 0.0;
   out_4813133001218466311[6] = 0.0;
   out_4813133001218466311[7] = 0.0;
   out_4813133001218466311[8] = 0.0;
   out_4813133001218466311[9] = 0.0;
   out_4813133001218466311[10] = 0.0;
   out_4813133001218466311[11] = 0.0;
   out_4813133001218466311[12] = 0.0;
   out_4813133001218466311[13] = 0.0;
   out_4813133001218466311[14] = 0.0;
   out_4813133001218466311[15] = 0.0;
   out_4813133001218466311[16] = 0.0;
   out_4813133001218466311[17] = 0.0;
   out_4813133001218466311[18] = 0.0;
   out_4813133001218466311[19] = 1.0;
   out_4813133001218466311[20] = 0.0;
   out_4813133001218466311[21] = 0.0;
   out_4813133001218466311[22] = 0.0;
   out_4813133001218466311[23] = 0.0;
   out_4813133001218466311[24] = 0.0;
   out_4813133001218466311[25] = 0.0;
   out_4813133001218466311[26] = 0.0;
   out_4813133001218466311[27] = 0.0;
   out_4813133001218466311[28] = 0.0;
   out_4813133001218466311[29] = 0.0;
   out_4813133001218466311[30] = 0.0;
   out_4813133001218466311[31] = 0.0;
   out_4813133001218466311[32] = 0.0;
   out_4813133001218466311[33] = 0.0;
   out_4813133001218466311[34] = 0.0;
   out_4813133001218466311[35] = 0.0;
   out_4813133001218466311[36] = 0.0;
   out_4813133001218466311[37] = 0.0;
   out_4813133001218466311[38] = 1.0;
   out_4813133001218466311[39] = 0.0;
   out_4813133001218466311[40] = 0.0;
   out_4813133001218466311[41] = 0.0;
   out_4813133001218466311[42] = 0.0;
   out_4813133001218466311[43] = 0.0;
   out_4813133001218466311[44] = 0.0;
   out_4813133001218466311[45] = 0.0;
   out_4813133001218466311[46] = 0.0;
   out_4813133001218466311[47] = 0.0;
   out_4813133001218466311[48] = 0.0;
   out_4813133001218466311[49] = 0.0;
   out_4813133001218466311[50] = 0.0;
   out_4813133001218466311[51] = 0.0;
   out_4813133001218466311[52] = 0.0;
   out_4813133001218466311[53] = 0.0;
   out_4813133001218466311[54] = 0.0;
   out_4813133001218466311[55] = 0.0;
   out_4813133001218466311[56] = 0.0;
   out_4813133001218466311[57] = 1.0;
   out_4813133001218466311[58] = 0.0;
   out_4813133001218466311[59] = 0.0;
   out_4813133001218466311[60] = 0.0;
   out_4813133001218466311[61] = 0.0;
   out_4813133001218466311[62] = 0.0;
   out_4813133001218466311[63] = 0.0;
   out_4813133001218466311[64] = 0.0;
   out_4813133001218466311[65] = 0.0;
   out_4813133001218466311[66] = 0.0;
   out_4813133001218466311[67] = 0.0;
   out_4813133001218466311[68] = 0.0;
   out_4813133001218466311[69] = 0.0;
   out_4813133001218466311[70] = 0.0;
   out_4813133001218466311[71] = 0.0;
   out_4813133001218466311[72] = 0.0;
   out_4813133001218466311[73] = 0.0;
   out_4813133001218466311[74] = 0.0;
   out_4813133001218466311[75] = 0.0;
   out_4813133001218466311[76] = 1.0;
   out_4813133001218466311[77] = 0.0;
   out_4813133001218466311[78] = 0.0;
   out_4813133001218466311[79] = 0.0;
   out_4813133001218466311[80] = 0.0;
   out_4813133001218466311[81] = 0.0;
   out_4813133001218466311[82] = 0.0;
   out_4813133001218466311[83] = 0.0;
   out_4813133001218466311[84] = 0.0;
   out_4813133001218466311[85] = 0.0;
   out_4813133001218466311[86] = 0.0;
   out_4813133001218466311[87] = 0.0;
   out_4813133001218466311[88] = 0.0;
   out_4813133001218466311[89] = 0.0;
   out_4813133001218466311[90] = 0.0;
   out_4813133001218466311[91] = 0.0;
   out_4813133001218466311[92] = 0.0;
   out_4813133001218466311[93] = 0.0;
   out_4813133001218466311[94] = 0.0;
   out_4813133001218466311[95] = 1.0;
   out_4813133001218466311[96] = 0.0;
   out_4813133001218466311[97] = 0.0;
   out_4813133001218466311[98] = 0.0;
   out_4813133001218466311[99] = 0.0;
   out_4813133001218466311[100] = 0.0;
   out_4813133001218466311[101] = 0.0;
   out_4813133001218466311[102] = 0.0;
   out_4813133001218466311[103] = 0.0;
   out_4813133001218466311[104] = 0.0;
   out_4813133001218466311[105] = 0.0;
   out_4813133001218466311[106] = 0.0;
   out_4813133001218466311[107] = 0.0;
   out_4813133001218466311[108] = 0.0;
   out_4813133001218466311[109] = 0.0;
   out_4813133001218466311[110] = 0.0;
   out_4813133001218466311[111] = 0.0;
   out_4813133001218466311[112] = 0.0;
   out_4813133001218466311[113] = 0.0;
   out_4813133001218466311[114] = 1.0;
   out_4813133001218466311[115] = 0.0;
   out_4813133001218466311[116] = 0.0;
   out_4813133001218466311[117] = 0.0;
   out_4813133001218466311[118] = 0.0;
   out_4813133001218466311[119] = 0.0;
   out_4813133001218466311[120] = 0.0;
   out_4813133001218466311[121] = 0.0;
   out_4813133001218466311[122] = 0.0;
   out_4813133001218466311[123] = 0.0;
   out_4813133001218466311[124] = 0.0;
   out_4813133001218466311[125] = 0.0;
   out_4813133001218466311[126] = 0.0;
   out_4813133001218466311[127] = 0.0;
   out_4813133001218466311[128] = 0.0;
   out_4813133001218466311[129] = 0.0;
   out_4813133001218466311[130] = 0.0;
   out_4813133001218466311[131] = 0.0;
   out_4813133001218466311[132] = 0.0;
   out_4813133001218466311[133] = 1.0;
   out_4813133001218466311[134] = 0.0;
   out_4813133001218466311[135] = 0.0;
   out_4813133001218466311[136] = 0.0;
   out_4813133001218466311[137] = 0.0;
   out_4813133001218466311[138] = 0.0;
   out_4813133001218466311[139] = 0.0;
   out_4813133001218466311[140] = 0.0;
   out_4813133001218466311[141] = 0.0;
   out_4813133001218466311[142] = 0.0;
   out_4813133001218466311[143] = 0.0;
   out_4813133001218466311[144] = 0.0;
   out_4813133001218466311[145] = 0.0;
   out_4813133001218466311[146] = 0.0;
   out_4813133001218466311[147] = 0.0;
   out_4813133001218466311[148] = 0.0;
   out_4813133001218466311[149] = 0.0;
   out_4813133001218466311[150] = 0.0;
   out_4813133001218466311[151] = 0.0;
   out_4813133001218466311[152] = 1.0;
   out_4813133001218466311[153] = 0.0;
   out_4813133001218466311[154] = 0.0;
   out_4813133001218466311[155] = 0.0;
   out_4813133001218466311[156] = 0.0;
   out_4813133001218466311[157] = 0.0;
   out_4813133001218466311[158] = 0.0;
   out_4813133001218466311[159] = 0.0;
   out_4813133001218466311[160] = 0.0;
   out_4813133001218466311[161] = 0.0;
   out_4813133001218466311[162] = 0.0;
   out_4813133001218466311[163] = 0.0;
   out_4813133001218466311[164] = 0.0;
   out_4813133001218466311[165] = 0.0;
   out_4813133001218466311[166] = 0.0;
   out_4813133001218466311[167] = 0.0;
   out_4813133001218466311[168] = 0.0;
   out_4813133001218466311[169] = 0.0;
   out_4813133001218466311[170] = 0.0;
   out_4813133001218466311[171] = 1.0;
   out_4813133001218466311[172] = 0.0;
   out_4813133001218466311[173] = 0.0;
   out_4813133001218466311[174] = 0.0;
   out_4813133001218466311[175] = 0.0;
   out_4813133001218466311[176] = 0.0;
   out_4813133001218466311[177] = 0.0;
   out_4813133001218466311[178] = 0.0;
   out_4813133001218466311[179] = 0.0;
   out_4813133001218466311[180] = 0.0;
   out_4813133001218466311[181] = 0.0;
   out_4813133001218466311[182] = 0.0;
   out_4813133001218466311[183] = 0.0;
   out_4813133001218466311[184] = 0.0;
   out_4813133001218466311[185] = 0.0;
   out_4813133001218466311[186] = 0.0;
   out_4813133001218466311[187] = 0.0;
   out_4813133001218466311[188] = 0.0;
   out_4813133001218466311[189] = 0.0;
   out_4813133001218466311[190] = 1.0;
   out_4813133001218466311[191] = 0.0;
   out_4813133001218466311[192] = 0.0;
   out_4813133001218466311[193] = 0.0;
   out_4813133001218466311[194] = 0.0;
   out_4813133001218466311[195] = 0.0;
   out_4813133001218466311[196] = 0.0;
   out_4813133001218466311[197] = 0.0;
   out_4813133001218466311[198] = 0.0;
   out_4813133001218466311[199] = 0.0;
   out_4813133001218466311[200] = 0.0;
   out_4813133001218466311[201] = 0.0;
   out_4813133001218466311[202] = 0.0;
   out_4813133001218466311[203] = 0.0;
   out_4813133001218466311[204] = 0.0;
   out_4813133001218466311[205] = 0.0;
   out_4813133001218466311[206] = 0.0;
   out_4813133001218466311[207] = 0.0;
   out_4813133001218466311[208] = 0.0;
   out_4813133001218466311[209] = 1.0;
   out_4813133001218466311[210] = 0.0;
   out_4813133001218466311[211] = 0.0;
   out_4813133001218466311[212] = 0.0;
   out_4813133001218466311[213] = 0.0;
   out_4813133001218466311[214] = 0.0;
   out_4813133001218466311[215] = 0.0;
   out_4813133001218466311[216] = 0.0;
   out_4813133001218466311[217] = 0.0;
   out_4813133001218466311[218] = 0.0;
   out_4813133001218466311[219] = 0.0;
   out_4813133001218466311[220] = 0.0;
   out_4813133001218466311[221] = 0.0;
   out_4813133001218466311[222] = 0.0;
   out_4813133001218466311[223] = 0.0;
   out_4813133001218466311[224] = 0.0;
   out_4813133001218466311[225] = 0.0;
   out_4813133001218466311[226] = 0.0;
   out_4813133001218466311[227] = 0.0;
   out_4813133001218466311[228] = 1.0;
   out_4813133001218466311[229] = 0.0;
   out_4813133001218466311[230] = 0.0;
   out_4813133001218466311[231] = 0.0;
   out_4813133001218466311[232] = 0.0;
   out_4813133001218466311[233] = 0.0;
   out_4813133001218466311[234] = 0.0;
   out_4813133001218466311[235] = 0.0;
   out_4813133001218466311[236] = 0.0;
   out_4813133001218466311[237] = 0.0;
   out_4813133001218466311[238] = 0.0;
   out_4813133001218466311[239] = 0.0;
   out_4813133001218466311[240] = 0.0;
   out_4813133001218466311[241] = 0.0;
   out_4813133001218466311[242] = 0.0;
   out_4813133001218466311[243] = 0.0;
   out_4813133001218466311[244] = 0.0;
   out_4813133001218466311[245] = 0.0;
   out_4813133001218466311[246] = 0.0;
   out_4813133001218466311[247] = 1.0;
   out_4813133001218466311[248] = 0.0;
   out_4813133001218466311[249] = 0.0;
   out_4813133001218466311[250] = 0.0;
   out_4813133001218466311[251] = 0.0;
   out_4813133001218466311[252] = 0.0;
   out_4813133001218466311[253] = 0.0;
   out_4813133001218466311[254] = 0.0;
   out_4813133001218466311[255] = 0.0;
   out_4813133001218466311[256] = 0.0;
   out_4813133001218466311[257] = 0.0;
   out_4813133001218466311[258] = 0.0;
   out_4813133001218466311[259] = 0.0;
   out_4813133001218466311[260] = 0.0;
   out_4813133001218466311[261] = 0.0;
   out_4813133001218466311[262] = 0.0;
   out_4813133001218466311[263] = 0.0;
   out_4813133001218466311[264] = 0.0;
   out_4813133001218466311[265] = 0.0;
   out_4813133001218466311[266] = 1.0;
   out_4813133001218466311[267] = 0.0;
   out_4813133001218466311[268] = 0.0;
   out_4813133001218466311[269] = 0.0;
   out_4813133001218466311[270] = 0.0;
   out_4813133001218466311[271] = 0.0;
   out_4813133001218466311[272] = 0.0;
   out_4813133001218466311[273] = 0.0;
   out_4813133001218466311[274] = 0.0;
   out_4813133001218466311[275] = 0.0;
   out_4813133001218466311[276] = 0.0;
   out_4813133001218466311[277] = 0.0;
   out_4813133001218466311[278] = 0.0;
   out_4813133001218466311[279] = 0.0;
   out_4813133001218466311[280] = 0.0;
   out_4813133001218466311[281] = 0.0;
   out_4813133001218466311[282] = 0.0;
   out_4813133001218466311[283] = 0.0;
   out_4813133001218466311[284] = 0.0;
   out_4813133001218466311[285] = 1.0;
   out_4813133001218466311[286] = 0.0;
   out_4813133001218466311[287] = 0.0;
   out_4813133001218466311[288] = 0.0;
   out_4813133001218466311[289] = 0.0;
   out_4813133001218466311[290] = 0.0;
   out_4813133001218466311[291] = 0.0;
   out_4813133001218466311[292] = 0.0;
   out_4813133001218466311[293] = 0.0;
   out_4813133001218466311[294] = 0.0;
   out_4813133001218466311[295] = 0.0;
   out_4813133001218466311[296] = 0.0;
   out_4813133001218466311[297] = 0.0;
   out_4813133001218466311[298] = 0.0;
   out_4813133001218466311[299] = 0.0;
   out_4813133001218466311[300] = 0.0;
   out_4813133001218466311[301] = 0.0;
   out_4813133001218466311[302] = 0.0;
   out_4813133001218466311[303] = 0.0;
   out_4813133001218466311[304] = 1.0;
   out_4813133001218466311[305] = 0.0;
   out_4813133001218466311[306] = 0.0;
   out_4813133001218466311[307] = 0.0;
   out_4813133001218466311[308] = 0.0;
   out_4813133001218466311[309] = 0.0;
   out_4813133001218466311[310] = 0.0;
   out_4813133001218466311[311] = 0.0;
   out_4813133001218466311[312] = 0.0;
   out_4813133001218466311[313] = 0.0;
   out_4813133001218466311[314] = 0.0;
   out_4813133001218466311[315] = 0.0;
   out_4813133001218466311[316] = 0.0;
   out_4813133001218466311[317] = 0.0;
   out_4813133001218466311[318] = 0.0;
   out_4813133001218466311[319] = 0.0;
   out_4813133001218466311[320] = 0.0;
   out_4813133001218466311[321] = 0.0;
   out_4813133001218466311[322] = 0.0;
   out_4813133001218466311[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_8237992611002640968) {
   out_8237992611002640968[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_8237992611002640968[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_8237992611002640968[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_8237992611002640968[3] = dt*state[12] + state[3];
   out_8237992611002640968[4] = dt*state[13] + state[4];
   out_8237992611002640968[5] = dt*state[14] + state[5];
   out_8237992611002640968[6] = state[6];
   out_8237992611002640968[7] = state[7];
   out_8237992611002640968[8] = state[8];
   out_8237992611002640968[9] = state[9];
   out_8237992611002640968[10] = state[10];
   out_8237992611002640968[11] = state[11];
   out_8237992611002640968[12] = state[12];
   out_8237992611002640968[13] = state[13];
   out_8237992611002640968[14] = state[14];
   out_8237992611002640968[15] = state[15];
   out_8237992611002640968[16] = state[16];
   out_8237992611002640968[17] = state[17];
}
void F_fun(double *state, double dt, double *out_1786857435396678198) {
   out_1786857435396678198[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1786857435396678198[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1786857435396678198[2] = 0;
   out_1786857435396678198[3] = 0;
   out_1786857435396678198[4] = 0;
   out_1786857435396678198[5] = 0;
   out_1786857435396678198[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1786857435396678198[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1786857435396678198[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1786857435396678198[9] = 0;
   out_1786857435396678198[10] = 0;
   out_1786857435396678198[11] = 0;
   out_1786857435396678198[12] = 0;
   out_1786857435396678198[13] = 0;
   out_1786857435396678198[14] = 0;
   out_1786857435396678198[15] = 0;
   out_1786857435396678198[16] = 0;
   out_1786857435396678198[17] = 0;
   out_1786857435396678198[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1786857435396678198[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1786857435396678198[20] = 0;
   out_1786857435396678198[21] = 0;
   out_1786857435396678198[22] = 0;
   out_1786857435396678198[23] = 0;
   out_1786857435396678198[24] = 0;
   out_1786857435396678198[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1786857435396678198[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1786857435396678198[27] = 0;
   out_1786857435396678198[28] = 0;
   out_1786857435396678198[29] = 0;
   out_1786857435396678198[30] = 0;
   out_1786857435396678198[31] = 0;
   out_1786857435396678198[32] = 0;
   out_1786857435396678198[33] = 0;
   out_1786857435396678198[34] = 0;
   out_1786857435396678198[35] = 0;
   out_1786857435396678198[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1786857435396678198[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1786857435396678198[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1786857435396678198[39] = 0;
   out_1786857435396678198[40] = 0;
   out_1786857435396678198[41] = 0;
   out_1786857435396678198[42] = 0;
   out_1786857435396678198[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1786857435396678198[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1786857435396678198[45] = 0;
   out_1786857435396678198[46] = 0;
   out_1786857435396678198[47] = 0;
   out_1786857435396678198[48] = 0;
   out_1786857435396678198[49] = 0;
   out_1786857435396678198[50] = 0;
   out_1786857435396678198[51] = 0;
   out_1786857435396678198[52] = 0;
   out_1786857435396678198[53] = 0;
   out_1786857435396678198[54] = 0;
   out_1786857435396678198[55] = 0;
   out_1786857435396678198[56] = 0;
   out_1786857435396678198[57] = 1;
   out_1786857435396678198[58] = 0;
   out_1786857435396678198[59] = 0;
   out_1786857435396678198[60] = 0;
   out_1786857435396678198[61] = 0;
   out_1786857435396678198[62] = 0;
   out_1786857435396678198[63] = 0;
   out_1786857435396678198[64] = 0;
   out_1786857435396678198[65] = 0;
   out_1786857435396678198[66] = dt;
   out_1786857435396678198[67] = 0;
   out_1786857435396678198[68] = 0;
   out_1786857435396678198[69] = 0;
   out_1786857435396678198[70] = 0;
   out_1786857435396678198[71] = 0;
   out_1786857435396678198[72] = 0;
   out_1786857435396678198[73] = 0;
   out_1786857435396678198[74] = 0;
   out_1786857435396678198[75] = 0;
   out_1786857435396678198[76] = 1;
   out_1786857435396678198[77] = 0;
   out_1786857435396678198[78] = 0;
   out_1786857435396678198[79] = 0;
   out_1786857435396678198[80] = 0;
   out_1786857435396678198[81] = 0;
   out_1786857435396678198[82] = 0;
   out_1786857435396678198[83] = 0;
   out_1786857435396678198[84] = 0;
   out_1786857435396678198[85] = dt;
   out_1786857435396678198[86] = 0;
   out_1786857435396678198[87] = 0;
   out_1786857435396678198[88] = 0;
   out_1786857435396678198[89] = 0;
   out_1786857435396678198[90] = 0;
   out_1786857435396678198[91] = 0;
   out_1786857435396678198[92] = 0;
   out_1786857435396678198[93] = 0;
   out_1786857435396678198[94] = 0;
   out_1786857435396678198[95] = 1;
   out_1786857435396678198[96] = 0;
   out_1786857435396678198[97] = 0;
   out_1786857435396678198[98] = 0;
   out_1786857435396678198[99] = 0;
   out_1786857435396678198[100] = 0;
   out_1786857435396678198[101] = 0;
   out_1786857435396678198[102] = 0;
   out_1786857435396678198[103] = 0;
   out_1786857435396678198[104] = dt;
   out_1786857435396678198[105] = 0;
   out_1786857435396678198[106] = 0;
   out_1786857435396678198[107] = 0;
   out_1786857435396678198[108] = 0;
   out_1786857435396678198[109] = 0;
   out_1786857435396678198[110] = 0;
   out_1786857435396678198[111] = 0;
   out_1786857435396678198[112] = 0;
   out_1786857435396678198[113] = 0;
   out_1786857435396678198[114] = 1;
   out_1786857435396678198[115] = 0;
   out_1786857435396678198[116] = 0;
   out_1786857435396678198[117] = 0;
   out_1786857435396678198[118] = 0;
   out_1786857435396678198[119] = 0;
   out_1786857435396678198[120] = 0;
   out_1786857435396678198[121] = 0;
   out_1786857435396678198[122] = 0;
   out_1786857435396678198[123] = 0;
   out_1786857435396678198[124] = 0;
   out_1786857435396678198[125] = 0;
   out_1786857435396678198[126] = 0;
   out_1786857435396678198[127] = 0;
   out_1786857435396678198[128] = 0;
   out_1786857435396678198[129] = 0;
   out_1786857435396678198[130] = 0;
   out_1786857435396678198[131] = 0;
   out_1786857435396678198[132] = 0;
   out_1786857435396678198[133] = 1;
   out_1786857435396678198[134] = 0;
   out_1786857435396678198[135] = 0;
   out_1786857435396678198[136] = 0;
   out_1786857435396678198[137] = 0;
   out_1786857435396678198[138] = 0;
   out_1786857435396678198[139] = 0;
   out_1786857435396678198[140] = 0;
   out_1786857435396678198[141] = 0;
   out_1786857435396678198[142] = 0;
   out_1786857435396678198[143] = 0;
   out_1786857435396678198[144] = 0;
   out_1786857435396678198[145] = 0;
   out_1786857435396678198[146] = 0;
   out_1786857435396678198[147] = 0;
   out_1786857435396678198[148] = 0;
   out_1786857435396678198[149] = 0;
   out_1786857435396678198[150] = 0;
   out_1786857435396678198[151] = 0;
   out_1786857435396678198[152] = 1;
   out_1786857435396678198[153] = 0;
   out_1786857435396678198[154] = 0;
   out_1786857435396678198[155] = 0;
   out_1786857435396678198[156] = 0;
   out_1786857435396678198[157] = 0;
   out_1786857435396678198[158] = 0;
   out_1786857435396678198[159] = 0;
   out_1786857435396678198[160] = 0;
   out_1786857435396678198[161] = 0;
   out_1786857435396678198[162] = 0;
   out_1786857435396678198[163] = 0;
   out_1786857435396678198[164] = 0;
   out_1786857435396678198[165] = 0;
   out_1786857435396678198[166] = 0;
   out_1786857435396678198[167] = 0;
   out_1786857435396678198[168] = 0;
   out_1786857435396678198[169] = 0;
   out_1786857435396678198[170] = 0;
   out_1786857435396678198[171] = 1;
   out_1786857435396678198[172] = 0;
   out_1786857435396678198[173] = 0;
   out_1786857435396678198[174] = 0;
   out_1786857435396678198[175] = 0;
   out_1786857435396678198[176] = 0;
   out_1786857435396678198[177] = 0;
   out_1786857435396678198[178] = 0;
   out_1786857435396678198[179] = 0;
   out_1786857435396678198[180] = 0;
   out_1786857435396678198[181] = 0;
   out_1786857435396678198[182] = 0;
   out_1786857435396678198[183] = 0;
   out_1786857435396678198[184] = 0;
   out_1786857435396678198[185] = 0;
   out_1786857435396678198[186] = 0;
   out_1786857435396678198[187] = 0;
   out_1786857435396678198[188] = 0;
   out_1786857435396678198[189] = 0;
   out_1786857435396678198[190] = 1;
   out_1786857435396678198[191] = 0;
   out_1786857435396678198[192] = 0;
   out_1786857435396678198[193] = 0;
   out_1786857435396678198[194] = 0;
   out_1786857435396678198[195] = 0;
   out_1786857435396678198[196] = 0;
   out_1786857435396678198[197] = 0;
   out_1786857435396678198[198] = 0;
   out_1786857435396678198[199] = 0;
   out_1786857435396678198[200] = 0;
   out_1786857435396678198[201] = 0;
   out_1786857435396678198[202] = 0;
   out_1786857435396678198[203] = 0;
   out_1786857435396678198[204] = 0;
   out_1786857435396678198[205] = 0;
   out_1786857435396678198[206] = 0;
   out_1786857435396678198[207] = 0;
   out_1786857435396678198[208] = 0;
   out_1786857435396678198[209] = 1;
   out_1786857435396678198[210] = 0;
   out_1786857435396678198[211] = 0;
   out_1786857435396678198[212] = 0;
   out_1786857435396678198[213] = 0;
   out_1786857435396678198[214] = 0;
   out_1786857435396678198[215] = 0;
   out_1786857435396678198[216] = 0;
   out_1786857435396678198[217] = 0;
   out_1786857435396678198[218] = 0;
   out_1786857435396678198[219] = 0;
   out_1786857435396678198[220] = 0;
   out_1786857435396678198[221] = 0;
   out_1786857435396678198[222] = 0;
   out_1786857435396678198[223] = 0;
   out_1786857435396678198[224] = 0;
   out_1786857435396678198[225] = 0;
   out_1786857435396678198[226] = 0;
   out_1786857435396678198[227] = 0;
   out_1786857435396678198[228] = 1;
   out_1786857435396678198[229] = 0;
   out_1786857435396678198[230] = 0;
   out_1786857435396678198[231] = 0;
   out_1786857435396678198[232] = 0;
   out_1786857435396678198[233] = 0;
   out_1786857435396678198[234] = 0;
   out_1786857435396678198[235] = 0;
   out_1786857435396678198[236] = 0;
   out_1786857435396678198[237] = 0;
   out_1786857435396678198[238] = 0;
   out_1786857435396678198[239] = 0;
   out_1786857435396678198[240] = 0;
   out_1786857435396678198[241] = 0;
   out_1786857435396678198[242] = 0;
   out_1786857435396678198[243] = 0;
   out_1786857435396678198[244] = 0;
   out_1786857435396678198[245] = 0;
   out_1786857435396678198[246] = 0;
   out_1786857435396678198[247] = 1;
   out_1786857435396678198[248] = 0;
   out_1786857435396678198[249] = 0;
   out_1786857435396678198[250] = 0;
   out_1786857435396678198[251] = 0;
   out_1786857435396678198[252] = 0;
   out_1786857435396678198[253] = 0;
   out_1786857435396678198[254] = 0;
   out_1786857435396678198[255] = 0;
   out_1786857435396678198[256] = 0;
   out_1786857435396678198[257] = 0;
   out_1786857435396678198[258] = 0;
   out_1786857435396678198[259] = 0;
   out_1786857435396678198[260] = 0;
   out_1786857435396678198[261] = 0;
   out_1786857435396678198[262] = 0;
   out_1786857435396678198[263] = 0;
   out_1786857435396678198[264] = 0;
   out_1786857435396678198[265] = 0;
   out_1786857435396678198[266] = 1;
   out_1786857435396678198[267] = 0;
   out_1786857435396678198[268] = 0;
   out_1786857435396678198[269] = 0;
   out_1786857435396678198[270] = 0;
   out_1786857435396678198[271] = 0;
   out_1786857435396678198[272] = 0;
   out_1786857435396678198[273] = 0;
   out_1786857435396678198[274] = 0;
   out_1786857435396678198[275] = 0;
   out_1786857435396678198[276] = 0;
   out_1786857435396678198[277] = 0;
   out_1786857435396678198[278] = 0;
   out_1786857435396678198[279] = 0;
   out_1786857435396678198[280] = 0;
   out_1786857435396678198[281] = 0;
   out_1786857435396678198[282] = 0;
   out_1786857435396678198[283] = 0;
   out_1786857435396678198[284] = 0;
   out_1786857435396678198[285] = 1;
   out_1786857435396678198[286] = 0;
   out_1786857435396678198[287] = 0;
   out_1786857435396678198[288] = 0;
   out_1786857435396678198[289] = 0;
   out_1786857435396678198[290] = 0;
   out_1786857435396678198[291] = 0;
   out_1786857435396678198[292] = 0;
   out_1786857435396678198[293] = 0;
   out_1786857435396678198[294] = 0;
   out_1786857435396678198[295] = 0;
   out_1786857435396678198[296] = 0;
   out_1786857435396678198[297] = 0;
   out_1786857435396678198[298] = 0;
   out_1786857435396678198[299] = 0;
   out_1786857435396678198[300] = 0;
   out_1786857435396678198[301] = 0;
   out_1786857435396678198[302] = 0;
   out_1786857435396678198[303] = 0;
   out_1786857435396678198[304] = 1;
   out_1786857435396678198[305] = 0;
   out_1786857435396678198[306] = 0;
   out_1786857435396678198[307] = 0;
   out_1786857435396678198[308] = 0;
   out_1786857435396678198[309] = 0;
   out_1786857435396678198[310] = 0;
   out_1786857435396678198[311] = 0;
   out_1786857435396678198[312] = 0;
   out_1786857435396678198[313] = 0;
   out_1786857435396678198[314] = 0;
   out_1786857435396678198[315] = 0;
   out_1786857435396678198[316] = 0;
   out_1786857435396678198[317] = 0;
   out_1786857435396678198[318] = 0;
   out_1786857435396678198[319] = 0;
   out_1786857435396678198[320] = 0;
   out_1786857435396678198[321] = 0;
   out_1786857435396678198[322] = 0;
   out_1786857435396678198[323] = 1;
}
void h_4(double *state, double *unused, double *out_7030652480349736891) {
   out_7030652480349736891[0] = state[6] + state[9];
   out_7030652480349736891[1] = state[7] + state[10];
   out_7030652480349736891[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_2115389678472254495) {
   out_2115389678472254495[0] = 0;
   out_2115389678472254495[1] = 0;
   out_2115389678472254495[2] = 0;
   out_2115389678472254495[3] = 0;
   out_2115389678472254495[4] = 0;
   out_2115389678472254495[5] = 0;
   out_2115389678472254495[6] = 1;
   out_2115389678472254495[7] = 0;
   out_2115389678472254495[8] = 0;
   out_2115389678472254495[9] = 1;
   out_2115389678472254495[10] = 0;
   out_2115389678472254495[11] = 0;
   out_2115389678472254495[12] = 0;
   out_2115389678472254495[13] = 0;
   out_2115389678472254495[14] = 0;
   out_2115389678472254495[15] = 0;
   out_2115389678472254495[16] = 0;
   out_2115389678472254495[17] = 0;
   out_2115389678472254495[18] = 0;
   out_2115389678472254495[19] = 0;
   out_2115389678472254495[20] = 0;
   out_2115389678472254495[21] = 0;
   out_2115389678472254495[22] = 0;
   out_2115389678472254495[23] = 0;
   out_2115389678472254495[24] = 0;
   out_2115389678472254495[25] = 1;
   out_2115389678472254495[26] = 0;
   out_2115389678472254495[27] = 0;
   out_2115389678472254495[28] = 1;
   out_2115389678472254495[29] = 0;
   out_2115389678472254495[30] = 0;
   out_2115389678472254495[31] = 0;
   out_2115389678472254495[32] = 0;
   out_2115389678472254495[33] = 0;
   out_2115389678472254495[34] = 0;
   out_2115389678472254495[35] = 0;
   out_2115389678472254495[36] = 0;
   out_2115389678472254495[37] = 0;
   out_2115389678472254495[38] = 0;
   out_2115389678472254495[39] = 0;
   out_2115389678472254495[40] = 0;
   out_2115389678472254495[41] = 0;
   out_2115389678472254495[42] = 0;
   out_2115389678472254495[43] = 0;
   out_2115389678472254495[44] = 1;
   out_2115389678472254495[45] = 0;
   out_2115389678472254495[46] = 0;
   out_2115389678472254495[47] = 1;
   out_2115389678472254495[48] = 0;
   out_2115389678472254495[49] = 0;
   out_2115389678472254495[50] = 0;
   out_2115389678472254495[51] = 0;
   out_2115389678472254495[52] = 0;
   out_2115389678472254495[53] = 0;
}
void h_10(double *state, double *unused, double *out_3859337295269942464) {
   out_3859337295269942464[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_3859337295269942464[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_3859337295269942464[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_8316798681515176411) {
   out_8316798681515176411[0] = 0;
   out_8316798681515176411[1] = 9.8100000000000005*cos(state[1]);
   out_8316798681515176411[2] = 0;
   out_8316798681515176411[3] = 0;
   out_8316798681515176411[4] = -state[8];
   out_8316798681515176411[5] = state[7];
   out_8316798681515176411[6] = 0;
   out_8316798681515176411[7] = state[5];
   out_8316798681515176411[8] = -state[4];
   out_8316798681515176411[9] = 0;
   out_8316798681515176411[10] = 0;
   out_8316798681515176411[11] = 0;
   out_8316798681515176411[12] = 1;
   out_8316798681515176411[13] = 0;
   out_8316798681515176411[14] = 0;
   out_8316798681515176411[15] = 1;
   out_8316798681515176411[16] = 0;
   out_8316798681515176411[17] = 0;
   out_8316798681515176411[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_8316798681515176411[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_8316798681515176411[20] = 0;
   out_8316798681515176411[21] = state[8];
   out_8316798681515176411[22] = 0;
   out_8316798681515176411[23] = -state[6];
   out_8316798681515176411[24] = -state[5];
   out_8316798681515176411[25] = 0;
   out_8316798681515176411[26] = state[3];
   out_8316798681515176411[27] = 0;
   out_8316798681515176411[28] = 0;
   out_8316798681515176411[29] = 0;
   out_8316798681515176411[30] = 0;
   out_8316798681515176411[31] = 1;
   out_8316798681515176411[32] = 0;
   out_8316798681515176411[33] = 0;
   out_8316798681515176411[34] = 1;
   out_8316798681515176411[35] = 0;
   out_8316798681515176411[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_8316798681515176411[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_8316798681515176411[38] = 0;
   out_8316798681515176411[39] = -state[7];
   out_8316798681515176411[40] = state[6];
   out_8316798681515176411[41] = 0;
   out_8316798681515176411[42] = state[4];
   out_8316798681515176411[43] = -state[3];
   out_8316798681515176411[44] = 0;
   out_8316798681515176411[45] = 0;
   out_8316798681515176411[46] = 0;
   out_8316798681515176411[47] = 0;
   out_8316798681515176411[48] = 0;
   out_8316798681515176411[49] = 0;
   out_8316798681515176411[50] = 1;
   out_8316798681515176411[51] = 0;
   out_8316798681515176411[52] = 0;
   out_8316798681515176411[53] = 1;
}
void h_13(double *state, double *unused, double *out_3408171329779222571) {
   out_3408171329779222571[0] = state[3];
   out_3408171329779222571[1] = state[4];
   out_3408171329779222571[2] = state[5];
}
void H_13(double *state, double *unused, double *out_5327663503804587296) {
   out_5327663503804587296[0] = 0;
   out_5327663503804587296[1] = 0;
   out_5327663503804587296[2] = 0;
   out_5327663503804587296[3] = 1;
   out_5327663503804587296[4] = 0;
   out_5327663503804587296[5] = 0;
   out_5327663503804587296[6] = 0;
   out_5327663503804587296[7] = 0;
   out_5327663503804587296[8] = 0;
   out_5327663503804587296[9] = 0;
   out_5327663503804587296[10] = 0;
   out_5327663503804587296[11] = 0;
   out_5327663503804587296[12] = 0;
   out_5327663503804587296[13] = 0;
   out_5327663503804587296[14] = 0;
   out_5327663503804587296[15] = 0;
   out_5327663503804587296[16] = 0;
   out_5327663503804587296[17] = 0;
   out_5327663503804587296[18] = 0;
   out_5327663503804587296[19] = 0;
   out_5327663503804587296[20] = 0;
   out_5327663503804587296[21] = 0;
   out_5327663503804587296[22] = 1;
   out_5327663503804587296[23] = 0;
   out_5327663503804587296[24] = 0;
   out_5327663503804587296[25] = 0;
   out_5327663503804587296[26] = 0;
   out_5327663503804587296[27] = 0;
   out_5327663503804587296[28] = 0;
   out_5327663503804587296[29] = 0;
   out_5327663503804587296[30] = 0;
   out_5327663503804587296[31] = 0;
   out_5327663503804587296[32] = 0;
   out_5327663503804587296[33] = 0;
   out_5327663503804587296[34] = 0;
   out_5327663503804587296[35] = 0;
   out_5327663503804587296[36] = 0;
   out_5327663503804587296[37] = 0;
   out_5327663503804587296[38] = 0;
   out_5327663503804587296[39] = 0;
   out_5327663503804587296[40] = 0;
   out_5327663503804587296[41] = 1;
   out_5327663503804587296[42] = 0;
   out_5327663503804587296[43] = 0;
   out_5327663503804587296[44] = 0;
   out_5327663503804587296[45] = 0;
   out_5327663503804587296[46] = 0;
   out_5327663503804587296[47] = 0;
   out_5327663503804587296[48] = 0;
   out_5327663503804587296[49] = 0;
   out_5327663503804587296[50] = 0;
   out_5327663503804587296[51] = 0;
   out_5327663503804587296[52] = 0;
   out_5327663503804587296[53] = 0;
}
void h_14(double *state, double *unused, double *out_3117184806136148451) {
   out_3117184806136148451[0] = state[6];
   out_3117184806136148451[1] = state[7];
   out_3117184806136148451[2] = state[8];
}
void H_14(double *state, double *unused, double *out_967398753823117801) {
   out_967398753823117801[0] = 0;
   out_967398753823117801[1] = 0;
   out_967398753823117801[2] = 0;
   out_967398753823117801[3] = 0;
   out_967398753823117801[4] = 0;
   out_967398753823117801[5] = 0;
   out_967398753823117801[6] = 1;
   out_967398753823117801[7] = 0;
   out_967398753823117801[8] = 0;
   out_967398753823117801[9] = 0;
   out_967398753823117801[10] = 0;
   out_967398753823117801[11] = 0;
   out_967398753823117801[12] = 0;
   out_967398753823117801[13] = 0;
   out_967398753823117801[14] = 0;
   out_967398753823117801[15] = 0;
   out_967398753823117801[16] = 0;
   out_967398753823117801[17] = 0;
   out_967398753823117801[18] = 0;
   out_967398753823117801[19] = 0;
   out_967398753823117801[20] = 0;
   out_967398753823117801[21] = 0;
   out_967398753823117801[22] = 0;
   out_967398753823117801[23] = 0;
   out_967398753823117801[24] = 0;
   out_967398753823117801[25] = 1;
   out_967398753823117801[26] = 0;
   out_967398753823117801[27] = 0;
   out_967398753823117801[28] = 0;
   out_967398753823117801[29] = 0;
   out_967398753823117801[30] = 0;
   out_967398753823117801[31] = 0;
   out_967398753823117801[32] = 0;
   out_967398753823117801[33] = 0;
   out_967398753823117801[34] = 0;
   out_967398753823117801[35] = 0;
   out_967398753823117801[36] = 0;
   out_967398753823117801[37] = 0;
   out_967398753823117801[38] = 0;
   out_967398753823117801[39] = 0;
   out_967398753823117801[40] = 0;
   out_967398753823117801[41] = 0;
   out_967398753823117801[42] = 0;
   out_967398753823117801[43] = 0;
   out_967398753823117801[44] = 1;
   out_967398753823117801[45] = 0;
   out_967398753823117801[46] = 0;
   out_967398753823117801[47] = 0;
   out_967398753823117801[48] = 0;
   out_967398753823117801[49] = 0;
   out_967398753823117801[50] = 0;
   out_967398753823117801[51] = 0;
   out_967398753823117801[52] = 0;
   out_967398753823117801[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_7860836737506847387) {
  err_fun(nom_x, delta_x, out_7860836737506847387);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_1750645416775848842) {
  inv_err_fun(nom_x, true_x, out_1750645416775848842);
}
void pose_H_mod_fun(double *state, double *out_4813133001218466311) {
  H_mod_fun(state, out_4813133001218466311);
}
void pose_f_fun(double *state, double dt, double *out_8237992611002640968) {
  f_fun(state,  dt, out_8237992611002640968);
}
void pose_F_fun(double *state, double dt, double *out_1786857435396678198) {
  F_fun(state,  dt, out_1786857435396678198);
}
void pose_h_4(double *state, double *unused, double *out_7030652480349736891) {
  h_4(state, unused, out_7030652480349736891);
}
void pose_H_4(double *state, double *unused, double *out_2115389678472254495) {
  H_4(state, unused, out_2115389678472254495);
}
void pose_h_10(double *state, double *unused, double *out_3859337295269942464) {
  h_10(state, unused, out_3859337295269942464);
}
void pose_H_10(double *state, double *unused, double *out_8316798681515176411) {
  H_10(state, unused, out_8316798681515176411);
}
void pose_h_13(double *state, double *unused, double *out_3408171329779222571) {
  h_13(state, unused, out_3408171329779222571);
}
void pose_H_13(double *state, double *unused, double *out_5327663503804587296) {
  H_13(state, unused, out_5327663503804587296);
}
void pose_h_14(double *state, double *unused, double *out_3117184806136148451) {
  h_14(state, unused, out_3117184806136148451);
}
void pose_H_14(double *state, double *unused, double *out_967398753823117801) {
  H_14(state, unused, out_967398753823117801);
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
