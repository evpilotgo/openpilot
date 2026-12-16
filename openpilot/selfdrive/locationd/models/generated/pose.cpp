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
void err_fun(double *nom_x, double *delta_x, double *out_1963574870199243998) {
   out_1963574870199243998[0] = delta_x[0] + nom_x[0];
   out_1963574870199243998[1] = delta_x[1] + nom_x[1];
   out_1963574870199243998[2] = delta_x[2] + nom_x[2];
   out_1963574870199243998[3] = delta_x[3] + nom_x[3];
   out_1963574870199243998[4] = delta_x[4] + nom_x[4];
   out_1963574870199243998[5] = delta_x[5] + nom_x[5];
   out_1963574870199243998[6] = delta_x[6] + nom_x[6];
   out_1963574870199243998[7] = delta_x[7] + nom_x[7];
   out_1963574870199243998[8] = delta_x[8] + nom_x[8];
   out_1963574870199243998[9] = delta_x[9] + nom_x[9];
   out_1963574870199243998[10] = delta_x[10] + nom_x[10];
   out_1963574870199243998[11] = delta_x[11] + nom_x[11];
   out_1963574870199243998[12] = delta_x[12] + nom_x[12];
   out_1963574870199243998[13] = delta_x[13] + nom_x[13];
   out_1963574870199243998[14] = delta_x[14] + nom_x[14];
   out_1963574870199243998[15] = delta_x[15] + nom_x[15];
   out_1963574870199243998[16] = delta_x[16] + nom_x[16];
   out_1963574870199243998[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_2545170934396116245) {
   out_2545170934396116245[0] = -nom_x[0] + true_x[0];
   out_2545170934396116245[1] = -nom_x[1] + true_x[1];
   out_2545170934396116245[2] = -nom_x[2] + true_x[2];
   out_2545170934396116245[3] = -nom_x[3] + true_x[3];
   out_2545170934396116245[4] = -nom_x[4] + true_x[4];
   out_2545170934396116245[5] = -nom_x[5] + true_x[5];
   out_2545170934396116245[6] = -nom_x[6] + true_x[6];
   out_2545170934396116245[7] = -nom_x[7] + true_x[7];
   out_2545170934396116245[8] = -nom_x[8] + true_x[8];
   out_2545170934396116245[9] = -nom_x[9] + true_x[9];
   out_2545170934396116245[10] = -nom_x[10] + true_x[10];
   out_2545170934396116245[11] = -nom_x[11] + true_x[11];
   out_2545170934396116245[12] = -nom_x[12] + true_x[12];
   out_2545170934396116245[13] = -nom_x[13] + true_x[13];
   out_2545170934396116245[14] = -nom_x[14] + true_x[14];
   out_2545170934396116245[15] = -nom_x[15] + true_x[15];
   out_2545170934396116245[16] = -nom_x[16] + true_x[16];
   out_2545170934396116245[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_5600875184942003283) {
   out_5600875184942003283[0] = 1.0;
   out_5600875184942003283[1] = 0.0;
   out_5600875184942003283[2] = 0.0;
   out_5600875184942003283[3] = 0.0;
   out_5600875184942003283[4] = 0.0;
   out_5600875184942003283[5] = 0.0;
   out_5600875184942003283[6] = 0.0;
   out_5600875184942003283[7] = 0.0;
   out_5600875184942003283[8] = 0.0;
   out_5600875184942003283[9] = 0.0;
   out_5600875184942003283[10] = 0.0;
   out_5600875184942003283[11] = 0.0;
   out_5600875184942003283[12] = 0.0;
   out_5600875184942003283[13] = 0.0;
   out_5600875184942003283[14] = 0.0;
   out_5600875184942003283[15] = 0.0;
   out_5600875184942003283[16] = 0.0;
   out_5600875184942003283[17] = 0.0;
   out_5600875184942003283[18] = 0.0;
   out_5600875184942003283[19] = 1.0;
   out_5600875184942003283[20] = 0.0;
   out_5600875184942003283[21] = 0.0;
   out_5600875184942003283[22] = 0.0;
   out_5600875184942003283[23] = 0.0;
   out_5600875184942003283[24] = 0.0;
   out_5600875184942003283[25] = 0.0;
   out_5600875184942003283[26] = 0.0;
   out_5600875184942003283[27] = 0.0;
   out_5600875184942003283[28] = 0.0;
   out_5600875184942003283[29] = 0.0;
   out_5600875184942003283[30] = 0.0;
   out_5600875184942003283[31] = 0.0;
   out_5600875184942003283[32] = 0.0;
   out_5600875184942003283[33] = 0.0;
   out_5600875184942003283[34] = 0.0;
   out_5600875184942003283[35] = 0.0;
   out_5600875184942003283[36] = 0.0;
   out_5600875184942003283[37] = 0.0;
   out_5600875184942003283[38] = 1.0;
   out_5600875184942003283[39] = 0.0;
   out_5600875184942003283[40] = 0.0;
   out_5600875184942003283[41] = 0.0;
   out_5600875184942003283[42] = 0.0;
   out_5600875184942003283[43] = 0.0;
   out_5600875184942003283[44] = 0.0;
   out_5600875184942003283[45] = 0.0;
   out_5600875184942003283[46] = 0.0;
   out_5600875184942003283[47] = 0.0;
   out_5600875184942003283[48] = 0.0;
   out_5600875184942003283[49] = 0.0;
   out_5600875184942003283[50] = 0.0;
   out_5600875184942003283[51] = 0.0;
   out_5600875184942003283[52] = 0.0;
   out_5600875184942003283[53] = 0.0;
   out_5600875184942003283[54] = 0.0;
   out_5600875184942003283[55] = 0.0;
   out_5600875184942003283[56] = 0.0;
   out_5600875184942003283[57] = 1.0;
   out_5600875184942003283[58] = 0.0;
   out_5600875184942003283[59] = 0.0;
   out_5600875184942003283[60] = 0.0;
   out_5600875184942003283[61] = 0.0;
   out_5600875184942003283[62] = 0.0;
   out_5600875184942003283[63] = 0.0;
   out_5600875184942003283[64] = 0.0;
   out_5600875184942003283[65] = 0.0;
   out_5600875184942003283[66] = 0.0;
   out_5600875184942003283[67] = 0.0;
   out_5600875184942003283[68] = 0.0;
   out_5600875184942003283[69] = 0.0;
   out_5600875184942003283[70] = 0.0;
   out_5600875184942003283[71] = 0.0;
   out_5600875184942003283[72] = 0.0;
   out_5600875184942003283[73] = 0.0;
   out_5600875184942003283[74] = 0.0;
   out_5600875184942003283[75] = 0.0;
   out_5600875184942003283[76] = 1.0;
   out_5600875184942003283[77] = 0.0;
   out_5600875184942003283[78] = 0.0;
   out_5600875184942003283[79] = 0.0;
   out_5600875184942003283[80] = 0.0;
   out_5600875184942003283[81] = 0.0;
   out_5600875184942003283[82] = 0.0;
   out_5600875184942003283[83] = 0.0;
   out_5600875184942003283[84] = 0.0;
   out_5600875184942003283[85] = 0.0;
   out_5600875184942003283[86] = 0.0;
   out_5600875184942003283[87] = 0.0;
   out_5600875184942003283[88] = 0.0;
   out_5600875184942003283[89] = 0.0;
   out_5600875184942003283[90] = 0.0;
   out_5600875184942003283[91] = 0.0;
   out_5600875184942003283[92] = 0.0;
   out_5600875184942003283[93] = 0.0;
   out_5600875184942003283[94] = 0.0;
   out_5600875184942003283[95] = 1.0;
   out_5600875184942003283[96] = 0.0;
   out_5600875184942003283[97] = 0.0;
   out_5600875184942003283[98] = 0.0;
   out_5600875184942003283[99] = 0.0;
   out_5600875184942003283[100] = 0.0;
   out_5600875184942003283[101] = 0.0;
   out_5600875184942003283[102] = 0.0;
   out_5600875184942003283[103] = 0.0;
   out_5600875184942003283[104] = 0.0;
   out_5600875184942003283[105] = 0.0;
   out_5600875184942003283[106] = 0.0;
   out_5600875184942003283[107] = 0.0;
   out_5600875184942003283[108] = 0.0;
   out_5600875184942003283[109] = 0.0;
   out_5600875184942003283[110] = 0.0;
   out_5600875184942003283[111] = 0.0;
   out_5600875184942003283[112] = 0.0;
   out_5600875184942003283[113] = 0.0;
   out_5600875184942003283[114] = 1.0;
   out_5600875184942003283[115] = 0.0;
   out_5600875184942003283[116] = 0.0;
   out_5600875184942003283[117] = 0.0;
   out_5600875184942003283[118] = 0.0;
   out_5600875184942003283[119] = 0.0;
   out_5600875184942003283[120] = 0.0;
   out_5600875184942003283[121] = 0.0;
   out_5600875184942003283[122] = 0.0;
   out_5600875184942003283[123] = 0.0;
   out_5600875184942003283[124] = 0.0;
   out_5600875184942003283[125] = 0.0;
   out_5600875184942003283[126] = 0.0;
   out_5600875184942003283[127] = 0.0;
   out_5600875184942003283[128] = 0.0;
   out_5600875184942003283[129] = 0.0;
   out_5600875184942003283[130] = 0.0;
   out_5600875184942003283[131] = 0.0;
   out_5600875184942003283[132] = 0.0;
   out_5600875184942003283[133] = 1.0;
   out_5600875184942003283[134] = 0.0;
   out_5600875184942003283[135] = 0.0;
   out_5600875184942003283[136] = 0.0;
   out_5600875184942003283[137] = 0.0;
   out_5600875184942003283[138] = 0.0;
   out_5600875184942003283[139] = 0.0;
   out_5600875184942003283[140] = 0.0;
   out_5600875184942003283[141] = 0.0;
   out_5600875184942003283[142] = 0.0;
   out_5600875184942003283[143] = 0.0;
   out_5600875184942003283[144] = 0.0;
   out_5600875184942003283[145] = 0.0;
   out_5600875184942003283[146] = 0.0;
   out_5600875184942003283[147] = 0.0;
   out_5600875184942003283[148] = 0.0;
   out_5600875184942003283[149] = 0.0;
   out_5600875184942003283[150] = 0.0;
   out_5600875184942003283[151] = 0.0;
   out_5600875184942003283[152] = 1.0;
   out_5600875184942003283[153] = 0.0;
   out_5600875184942003283[154] = 0.0;
   out_5600875184942003283[155] = 0.0;
   out_5600875184942003283[156] = 0.0;
   out_5600875184942003283[157] = 0.0;
   out_5600875184942003283[158] = 0.0;
   out_5600875184942003283[159] = 0.0;
   out_5600875184942003283[160] = 0.0;
   out_5600875184942003283[161] = 0.0;
   out_5600875184942003283[162] = 0.0;
   out_5600875184942003283[163] = 0.0;
   out_5600875184942003283[164] = 0.0;
   out_5600875184942003283[165] = 0.0;
   out_5600875184942003283[166] = 0.0;
   out_5600875184942003283[167] = 0.0;
   out_5600875184942003283[168] = 0.0;
   out_5600875184942003283[169] = 0.0;
   out_5600875184942003283[170] = 0.0;
   out_5600875184942003283[171] = 1.0;
   out_5600875184942003283[172] = 0.0;
   out_5600875184942003283[173] = 0.0;
   out_5600875184942003283[174] = 0.0;
   out_5600875184942003283[175] = 0.0;
   out_5600875184942003283[176] = 0.0;
   out_5600875184942003283[177] = 0.0;
   out_5600875184942003283[178] = 0.0;
   out_5600875184942003283[179] = 0.0;
   out_5600875184942003283[180] = 0.0;
   out_5600875184942003283[181] = 0.0;
   out_5600875184942003283[182] = 0.0;
   out_5600875184942003283[183] = 0.0;
   out_5600875184942003283[184] = 0.0;
   out_5600875184942003283[185] = 0.0;
   out_5600875184942003283[186] = 0.0;
   out_5600875184942003283[187] = 0.0;
   out_5600875184942003283[188] = 0.0;
   out_5600875184942003283[189] = 0.0;
   out_5600875184942003283[190] = 1.0;
   out_5600875184942003283[191] = 0.0;
   out_5600875184942003283[192] = 0.0;
   out_5600875184942003283[193] = 0.0;
   out_5600875184942003283[194] = 0.0;
   out_5600875184942003283[195] = 0.0;
   out_5600875184942003283[196] = 0.0;
   out_5600875184942003283[197] = 0.0;
   out_5600875184942003283[198] = 0.0;
   out_5600875184942003283[199] = 0.0;
   out_5600875184942003283[200] = 0.0;
   out_5600875184942003283[201] = 0.0;
   out_5600875184942003283[202] = 0.0;
   out_5600875184942003283[203] = 0.0;
   out_5600875184942003283[204] = 0.0;
   out_5600875184942003283[205] = 0.0;
   out_5600875184942003283[206] = 0.0;
   out_5600875184942003283[207] = 0.0;
   out_5600875184942003283[208] = 0.0;
   out_5600875184942003283[209] = 1.0;
   out_5600875184942003283[210] = 0.0;
   out_5600875184942003283[211] = 0.0;
   out_5600875184942003283[212] = 0.0;
   out_5600875184942003283[213] = 0.0;
   out_5600875184942003283[214] = 0.0;
   out_5600875184942003283[215] = 0.0;
   out_5600875184942003283[216] = 0.0;
   out_5600875184942003283[217] = 0.0;
   out_5600875184942003283[218] = 0.0;
   out_5600875184942003283[219] = 0.0;
   out_5600875184942003283[220] = 0.0;
   out_5600875184942003283[221] = 0.0;
   out_5600875184942003283[222] = 0.0;
   out_5600875184942003283[223] = 0.0;
   out_5600875184942003283[224] = 0.0;
   out_5600875184942003283[225] = 0.0;
   out_5600875184942003283[226] = 0.0;
   out_5600875184942003283[227] = 0.0;
   out_5600875184942003283[228] = 1.0;
   out_5600875184942003283[229] = 0.0;
   out_5600875184942003283[230] = 0.0;
   out_5600875184942003283[231] = 0.0;
   out_5600875184942003283[232] = 0.0;
   out_5600875184942003283[233] = 0.0;
   out_5600875184942003283[234] = 0.0;
   out_5600875184942003283[235] = 0.0;
   out_5600875184942003283[236] = 0.0;
   out_5600875184942003283[237] = 0.0;
   out_5600875184942003283[238] = 0.0;
   out_5600875184942003283[239] = 0.0;
   out_5600875184942003283[240] = 0.0;
   out_5600875184942003283[241] = 0.0;
   out_5600875184942003283[242] = 0.0;
   out_5600875184942003283[243] = 0.0;
   out_5600875184942003283[244] = 0.0;
   out_5600875184942003283[245] = 0.0;
   out_5600875184942003283[246] = 0.0;
   out_5600875184942003283[247] = 1.0;
   out_5600875184942003283[248] = 0.0;
   out_5600875184942003283[249] = 0.0;
   out_5600875184942003283[250] = 0.0;
   out_5600875184942003283[251] = 0.0;
   out_5600875184942003283[252] = 0.0;
   out_5600875184942003283[253] = 0.0;
   out_5600875184942003283[254] = 0.0;
   out_5600875184942003283[255] = 0.0;
   out_5600875184942003283[256] = 0.0;
   out_5600875184942003283[257] = 0.0;
   out_5600875184942003283[258] = 0.0;
   out_5600875184942003283[259] = 0.0;
   out_5600875184942003283[260] = 0.0;
   out_5600875184942003283[261] = 0.0;
   out_5600875184942003283[262] = 0.0;
   out_5600875184942003283[263] = 0.0;
   out_5600875184942003283[264] = 0.0;
   out_5600875184942003283[265] = 0.0;
   out_5600875184942003283[266] = 1.0;
   out_5600875184942003283[267] = 0.0;
   out_5600875184942003283[268] = 0.0;
   out_5600875184942003283[269] = 0.0;
   out_5600875184942003283[270] = 0.0;
   out_5600875184942003283[271] = 0.0;
   out_5600875184942003283[272] = 0.0;
   out_5600875184942003283[273] = 0.0;
   out_5600875184942003283[274] = 0.0;
   out_5600875184942003283[275] = 0.0;
   out_5600875184942003283[276] = 0.0;
   out_5600875184942003283[277] = 0.0;
   out_5600875184942003283[278] = 0.0;
   out_5600875184942003283[279] = 0.0;
   out_5600875184942003283[280] = 0.0;
   out_5600875184942003283[281] = 0.0;
   out_5600875184942003283[282] = 0.0;
   out_5600875184942003283[283] = 0.0;
   out_5600875184942003283[284] = 0.0;
   out_5600875184942003283[285] = 1.0;
   out_5600875184942003283[286] = 0.0;
   out_5600875184942003283[287] = 0.0;
   out_5600875184942003283[288] = 0.0;
   out_5600875184942003283[289] = 0.0;
   out_5600875184942003283[290] = 0.0;
   out_5600875184942003283[291] = 0.0;
   out_5600875184942003283[292] = 0.0;
   out_5600875184942003283[293] = 0.0;
   out_5600875184942003283[294] = 0.0;
   out_5600875184942003283[295] = 0.0;
   out_5600875184942003283[296] = 0.0;
   out_5600875184942003283[297] = 0.0;
   out_5600875184942003283[298] = 0.0;
   out_5600875184942003283[299] = 0.0;
   out_5600875184942003283[300] = 0.0;
   out_5600875184942003283[301] = 0.0;
   out_5600875184942003283[302] = 0.0;
   out_5600875184942003283[303] = 0.0;
   out_5600875184942003283[304] = 1.0;
   out_5600875184942003283[305] = 0.0;
   out_5600875184942003283[306] = 0.0;
   out_5600875184942003283[307] = 0.0;
   out_5600875184942003283[308] = 0.0;
   out_5600875184942003283[309] = 0.0;
   out_5600875184942003283[310] = 0.0;
   out_5600875184942003283[311] = 0.0;
   out_5600875184942003283[312] = 0.0;
   out_5600875184942003283[313] = 0.0;
   out_5600875184942003283[314] = 0.0;
   out_5600875184942003283[315] = 0.0;
   out_5600875184942003283[316] = 0.0;
   out_5600875184942003283[317] = 0.0;
   out_5600875184942003283[318] = 0.0;
   out_5600875184942003283[319] = 0.0;
   out_5600875184942003283[320] = 0.0;
   out_5600875184942003283[321] = 0.0;
   out_5600875184942003283[322] = 0.0;
   out_5600875184942003283[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_7903864425850275230) {
   out_7903864425850275230[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_7903864425850275230[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_7903864425850275230[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_7903864425850275230[3] = dt*state[12] + state[3];
   out_7903864425850275230[4] = dt*state[13] + state[4];
   out_7903864425850275230[5] = dt*state[14] + state[5];
   out_7903864425850275230[6] = state[6];
   out_7903864425850275230[7] = state[7];
   out_7903864425850275230[8] = state[8];
   out_7903864425850275230[9] = state[9];
   out_7903864425850275230[10] = state[10];
   out_7903864425850275230[11] = state[11];
   out_7903864425850275230[12] = state[12];
   out_7903864425850275230[13] = state[13];
   out_7903864425850275230[14] = state[14];
   out_7903864425850275230[15] = state[15];
   out_7903864425850275230[16] = state[16];
   out_7903864425850275230[17] = state[17];
}
void F_fun(double *state, double dt, double *out_167663056026311819) {
   out_167663056026311819[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_167663056026311819[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_167663056026311819[2] = 0;
   out_167663056026311819[3] = 0;
   out_167663056026311819[4] = 0;
   out_167663056026311819[5] = 0;
   out_167663056026311819[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_167663056026311819[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_167663056026311819[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_167663056026311819[9] = 0;
   out_167663056026311819[10] = 0;
   out_167663056026311819[11] = 0;
   out_167663056026311819[12] = 0;
   out_167663056026311819[13] = 0;
   out_167663056026311819[14] = 0;
   out_167663056026311819[15] = 0;
   out_167663056026311819[16] = 0;
   out_167663056026311819[17] = 0;
   out_167663056026311819[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_167663056026311819[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_167663056026311819[20] = 0;
   out_167663056026311819[21] = 0;
   out_167663056026311819[22] = 0;
   out_167663056026311819[23] = 0;
   out_167663056026311819[24] = 0;
   out_167663056026311819[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_167663056026311819[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_167663056026311819[27] = 0;
   out_167663056026311819[28] = 0;
   out_167663056026311819[29] = 0;
   out_167663056026311819[30] = 0;
   out_167663056026311819[31] = 0;
   out_167663056026311819[32] = 0;
   out_167663056026311819[33] = 0;
   out_167663056026311819[34] = 0;
   out_167663056026311819[35] = 0;
   out_167663056026311819[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_167663056026311819[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_167663056026311819[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_167663056026311819[39] = 0;
   out_167663056026311819[40] = 0;
   out_167663056026311819[41] = 0;
   out_167663056026311819[42] = 0;
   out_167663056026311819[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_167663056026311819[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_167663056026311819[45] = 0;
   out_167663056026311819[46] = 0;
   out_167663056026311819[47] = 0;
   out_167663056026311819[48] = 0;
   out_167663056026311819[49] = 0;
   out_167663056026311819[50] = 0;
   out_167663056026311819[51] = 0;
   out_167663056026311819[52] = 0;
   out_167663056026311819[53] = 0;
   out_167663056026311819[54] = 0;
   out_167663056026311819[55] = 0;
   out_167663056026311819[56] = 0;
   out_167663056026311819[57] = 1;
   out_167663056026311819[58] = 0;
   out_167663056026311819[59] = 0;
   out_167663056026311819[60] = 0;
   out_167663056026311819[61] = 0;
   out_167663056026311819[62] = 0;
   out_167663056026311819[63] = 0;
   out_167663056026311819[64] = 0;
   out_167663056026311819[65] = 0;
   out_167663056026311819[66] = dt;
   out_167663056026311819[67] = 0;
   out_167663056026311819[68] = 0;
   out_167663056026311819[69] = 0;
   out_167663056026311819[70] = 0;
   out_167663056026311819[71] = 0;
   out_167663056026311819[72] = 0;
   out_167663056026311819[73] = 0;
   out_167663056026311819[74] = 0;
   out_167663056026311819[75] = 0;
   out_167663056026311819[76] = 1;
   out_167663056026311819[77] = 0;
   out_167663056026311819[78] = 0;
   out_167663056026311819[79] = 0;
   out_167663056026311819[80] = 0;
   out_167663056026311819[81] = 0;
   out_167663056026311819[82] = 0;
   out_167663056026311819[83] = 0;
   out_167663056026311819[84] = 0;
   out_167663056026311819[85] = dt;
   out_167663056026311819[86] = 0;
   out_167663056026311819[87] = 0;
   out_167663056026311819[88] = 0;
   out_167663056026311819[89] = 0;
   out_167663056026311819[90] = 0;
   out_167663056026311819[91] = 0;
   out_167663056026311819[92] = 0;
   out_167663056026311819[93] = 0;
   out_167663056026311819[94] = 0;
   out_167663056026311819[95] = 1;
   out_167663056026311819[96] = 0;
   out_167663056026311819[97] = 0;
   out_167663056026311819[98] = 0;
   out_167663056026311819[99] = 0;
   out_167663056026311819[100] = 0;
   out_167663056026311819[101] = 0;
   out_167663056026311819[102] = 0;
   out_167663056026311819[103] = 0;
   out_167663056026311819[104] = dt;
   out_167663056026311819[105] = 0;
   out_167663056026311819[106] = 0;
   out_167663056026311819[107] = 0;
   out_167663056026311819[108] = 0;
   out_167663056026311819[109] = 0;
   out_167663056026311819[110] = 0;
   out_167663056026311819[111] = 0;
   out_167663056026311819[112] = 0;
   out_167663056026311819[113] = 0;
   out_167663056026311819[114] = 1;
   out_167663056026311819[115] = 0;
   out_167663056026311819[116] = 0;
   out_167663056026311819[117] = 0;
   out_167663056026311819[118] = 0;
   out_167663056026311819[119] = 0;
   out_167663056026311819[120] = 0;
   out_167663056026311819[121] = 0;
   out_167663056026311819[122] = 0;
   out_167663056026311819[123] = 0;
   out_167663056026311819[124] = 0;
   out_167663056026311819[125] = 0;
   out_167663056026311819[126] = 0;
   out_167663056026311819[127] = 0;
   out_167663056026311819[128] = 0;
   out_167663056026311819[129] = 0;
   out_167663056026311819[130] = 0;
   out_167663056026311819[131] = 0;
   out_167663056026311819[132] = 0;
   out_167663056026311819[133] = 1;
   out_167663056026311819[134] = 0;
   out_167663056026311819[135] = 0;
   out_167663056026311819[136] = 0;
   out_167663056026311819[137] = 0;
   out_167663056026311819[138] = 0;
   out_167663056026311819[139] = 0;
   out_167663056026311819[140] = 0;
   out_167663056026311819[141] = 0;
   out_167663056026311819[142] = 0;
   out_167663056026311819[143] = 0;
   out_167663056026311819[144] = 0;
   out_167663056026311819[145] = 0;
   out_167663056026311819[146] = 0;
   out_167663056026311819[147] = 0;
   out_167663056026311819[148] = 0;
   out_167663056026311819[149] = 0;
   out_167663056026311819[150] = 0;
   out_167663056026311819[151] = 0;
   out_167663056026311819[152] = 1;
   out_167663056026311819[153] = 0;
   out_167663056026311819[154] = 0;
   out_167663056026311819[155] = 0;
   out_167663056026311819[156] = 0;
   out_167663056026311819[157] = 0;
   out_167663056026311819[158] = 0;
   out_167663056026311819[159] = 0;
   out_167663056026311819[160] = 0;
   out_167663056026311819[161] = 0;
   out_167663056026311819[162] = 0;
   out_167663056026311819[163] = 0;
   out_167663056026311819[164] = 0;
   out_167663056026311819[165] = 0;
   out_167663056026311819[166] = 0;
   out_167663056026311819[167] = 0;
   out_167663056026311819[168] = 0;
   out_167663056026311819[169] = 0;
   out_167663056026311819[170] = 0;
   out_167663056026311819[171] = 1;
   out_167663056026311819[172] = 0;
   out_167663056026311819[173] = 0;
   out_167663056026311819[174] = 0;
   out_167663056026311819[175] = 0;
   out_167663056026311819[176] = 0;
   out_167663056026311819[177] = 0;
   out_167663056026311819[178] = 0;
   out_167663056026311819[179] = 0;
   out_167663056026311819[180] = 0;
   out_167663056026311819[181] = 0;
   out_167663056026311819[182] = 0;
   out_167663056026311819[183] = 0;
   out_167663056026311819[184] = 0;
   out_167663056026311819[185] = 0;
   out_167663056026311819[186] = 0;
   out_167663056026311819[187] = 0;
   out_167663056026311819[188] = 0;
   out_167663056026311819[189] = 0;
   out_167663056026311819[190] = 1;
   out_167663056026311819[191] = 0;
   out_167663056026311819[192] = 0;
   out_167663056026311819[193] = 0;
   out_167663056026311819[194] = 0;
   out_167663056026311819[195] = 0;
   out_167663056026311819[196] = 0;
   out_167663056026311819[197] = 0;
   out_167663056026311819[198] = 0;
   out_167663056026311819[199] = 0;
   out_167663056026311819[200] = 0;
   out_167663056026311819[201] = 0;
   out_167663056026311819[202] = 0;
   out_167663056026311819[203] = 0;
   out_167663056026311819[204] = 0;
   out_167663056026311819[205] = 0;
   out_167663056026311819[206] = 0;
   out_167663056026311819[207] = 0;
   out_167663056026311819[208] = 0;
   out_167663056026311819[209] = 1;
   out_167663056026311819[210] = 0;
   out_167663056026311819[211] = 0;
   out_167663056026311819[212] = 0;
   out_167663056026311819[213] = 0;
   out_167663056026311819[214] = 0;
   out_167663056026311819[215] = 0;
   out_167663056026311819[216] = 0;
   out_167663056026311819[217] = 0;
   out_167663056026311819[218] = 0;
   out_167663056026311819[219] = 0;
   out_167663056026311819[220] = 0;
   out_167663056026311819[221] = 0;
   out_167663056026311819[222] = 0;
   out_167663056026311819[223] = 0;
   out_167663056026311819[224] = 0;
   out_167663056026311819[225] = 0;
   out_167663056026311819[226] = 0;
   out_167663056026311819[227] = 0;
   out_167663056026311819[228] = 1;
   out_167663056026311819[229] = 0;
   out_167663056026311819[230] = 0;
   out_167663056026311819[231] = 0;
   out_167663056026311819[232] = 0;
   out_167663056026311819[233] = 0;
   out_167663056026311819[234] = 0;
   out_167663056026311819[235] = 0;
   out_167663056026311819[236] = 0;
   out_167663056026311819[237] = 0;
   out_167663056026311819[238] = 0;
   out_167663056026311819[239] = 0;
   out_167663056026311819[240] = 0;
   out_167663056026311819[241] = 0;
   out_167663056026311819[242] = 0;
   out_167663056026311819[243] = 0;
   out_167663056026311819[244] = 0;
   out_167663056026311819[245] = 0;
   out_167663056026311819[246] = 0;
   out_167663056026311819[247] = 1;
   out_167663056026311819[248] = 0;
   out_167663056026311819[249] = 0;
   out_167663056026311819[250] = 0;
   out_167663056026311819[251] = 0;
   out_167663056026311819[252] = 0;
   out_167663056026311819[253] = 0;
   out_167663056026311819[254] = 0;
   out_167663056026311819[255] = 0;
   out_167663056026311819[256] = 0;
   out_167663056026311819[257] = 0;
   out_167663056026311819[258] = 0;
   out_167663056026311819[259] = 0;
   out_167663056026311819[260] = 0;
   out_167663056026311819[261] = 0;
   out_167663056026311819[262] = 0;
   out_167663056026311819[263] = 0;
   out_167663056026311819[264] = 0;
   out_167663056026311819[265] = 0;
   out_167663056026311819[266] = 1;
   out_167663056026311819[267] = 0;
   out_167663056026311819[268] = 0;
   out_167663056026311819[269] = 0;
   out_167663056026311819[270] = 0;
   out_167663056026311819[271] = 0;
   out_167663056026311819[272] = 0;
   out_167663056026311819[273] = 0;
   out_167663056026311819[274] = 0;
   out_167663056026311819[275] = 0;
   out_167663056026311819[276] = 0;
   out_167663056026311819[277] = 0;
   out_167663056026311819[278] = 0;
   out_167663056026311819[279] = 0;
   out_167663056026311819[280] = 0;
   out_167663056026311819[281] = 0;
   out_167663056026311819[282] = 0;
   out_167663056026311819[283] = 0;
   out_167663056026311819[284] = 0;
   out_167663056026311819[285] = 1;
   out_167663056026311819[286] = 0;
   out_167663056026311819[287] = 0;
   out_167663056026311819[288] = 0;
   out_167663056026311819[289] = 0;
   out_167663056026311819[290] = 0;
   out_167663056026311819[291] = 0;
   out_167663056026311819[292] = 0;
   out_167663056026311819[293] = 0;
   out_167663056026311819[294] = 0;
   out_167663056026311819[295] = 0;
   out_167663056026311819[296] = 0;
   out_167663056026311819[297] = 0;
   out_167663056026311819[298] = 0;
   out_167663056026311819[299] = 0;
   out_167663056026311819[300] = 0;
   out_167663056026311819[301] = 0;
   out_167663056026311819[302] = 0;
   out_167663056026311819[303] = 0;
   out_167663056026311819[304] = 1;
   out_167663056026311819[305] = 0;
   out_167663056026311819[306] = 0;
   out_167663056026311819[307] = 0;
   out_167663056026311819[308] = 0;
   out_167663056026311819[309] = 0;
   out_167663056026311819[310] = 0;
   out_167663056026311819[311] = 0;
   out_167663056026311819[312] = 0;
   out_167663056026311819[313] = 0;
   out_167663056026311819[314] = 0;
   out_167663056026311819[315] = 0;
   out_167663056026311819[316] = 0;
   out_167663056026311819[317] = 0;
   out_167663056026311819[318] = 0;
   out_167663056026311819[319] = 0;
   out_167663056026311819[320] = 0;
   out_167663056026311819[321] = 0;
   out_167663056026311819[322] = 0;
   out_167663056026311819[323] = 1;
}
void h_4(double *state, double *unused, double *out_4564608297381198939) {
   out_4564608297381198939[0] = state[6] + state[9];
   out_4564608297381198939[1] = state[7] + state[10];
   out_4564608297381198939[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_2400465283840533259) {
   out_2400465283840533259[0] = 0;
   out_2400465283840533259[1] = 0;
   out_2400465283840533259[2] = 0;
   out_2400465283840533259[3] = 0;
   out_2400465283840533259[4] = 0;
   out_2400465283840533259[5] = 0;
   out_2400465283840533259[6] = 1;
   out_2400465283840533259[7] = 0;
   out_2400465283840533259[8] = 0;
   out_2400465283840533259[9] = 1;
   out_2400465283840533259[10] = 0;
   out_2400465283840533259[11] = 0;
   out_2400465283840533259[12] = 0;
   out_2400465283840533259[13] = 0;
   out_2400465283840533259[14] = 0;
   out_2400465283840533259[15] = 0;
   out_2400465283840533259[16] = 0;
   out_2400465283840533259[17] = 0;
   out_2400465283840533259[18] = 0;
   out_2400465283840533259[19] = 0;
   out_2400465283840533259[20] = 0;
   out_2400465283840533259[21] = 0;
   out_2400465283840533259[22] = 0;
   out_2400465283840533259[23] = 0;
   out_2400465283840533259[24] = 0;
   out_2400465283840533259[25] = 1;
   out_2400465283840533259[26] = 0;
   out_2400465283840533259[27] = 0;
   out_2400465283840533259[28] = 1;
   out_2400465283840533259[29] = 0;
   out_2400465283840533259[30] = 0;
   out_2400465283840533259[31] = 0;
   out_2400465283840533259[32] = 0;
   out_2400465283840533259[33] = 0;
   out_2400465283840533259[34] = 0;
   out_2400465283840533259[35] = 0;
   out_2400465283840533259[36] = 0;
   out_2400465283840533259[37] = 0;
   out_2400465283840533259[38] = 0;
   out_2400465283840533259[39] = 0;
   out_2400465283840533259[40] = 0;
   out_2400465283840533259[41] = 0;
   out_2400465283840533259[42] = 0;
   out_2400465283840533259[43] = 0;
   out_2400465283840533259[44] = 1;
   out_2400465283840533259[45] = 0;
   out_2400465283840533259[46] = 0;
   out_2400465283840533259[47] = 1;
   out_2400465283840533259[48] = 0;
   out_2400465283840533259[49] = 0;
   out_2400465283840533259[50] = 0;
   out_2400465283840533259[51] = 0;
   out_2400465283840533259[52] = 0;
   out_2400465283840533259[53] = 0;
}
void h_10(double *state, double *unused, double *out_6876047836504073704) {
   out_6876047836504073704[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_6876047836504073704[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_6876047836504073704[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_5460145180307113484) {
   out_5460145180307113484[0] = 0;
   out_5460145180307113484[1] = 9.8100000000000005*cos(state[1]);
   out_5460145180307113484[2] = 0;
   out_5460145180307113484[3] = 0;
   out_5460145180307113484[4] = -state[8];
   out_5460145180307113484[5] = state[7];
   out_5460145180307113484[6] = 0;
   out_5460145180307113484[7] = state[5];
   out_5460145180307113484[8] = -state[4];
   out_5460145180307113484[9] = 0;
   out_5460145180307113484[10] = 0;
   out_5460145180307113484[11] = 0;
   out_5460145180307113484[12] = 1;
   out_5460145180307113484[13] = 0;
   out_5460145180307113484[14] = 0;
   out_5460145180307113484[15] = 1;
   out_5460145180307113484[16] = 0;
   out_5460145180307113484[17] = 0;
   out_5460145180307113484[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_5460145180307113484[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_5460145180307113484[20] = 0;
   out_5460145180307113484[21] = state[8];
   out_5460145180307113484[22] = 0;
   out_5460145180307113484[23] = -state[6];
   out_5460145180307113484[24] = -state[5];
   out_5460145180307113484[25] = 0;
   out_5460145180307113484[26] = state[3];
   out_5460145180307113484[27] = 0;
   out_5460145180307113484[28] = 0;
   out_5460145180307113484[29] = 0;
   out_5460145180307113484[30] = 0;
   out_5460145180307113484[31] = 1;
   out_5460145180307113484[32] = 0;
   out_5460145180307113484[33] = 0;
   out_5460145180307113484[34] = 1;
   out_5460145180307113484[35] = 0;
   out_5460145180307113484[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_5460145180307113484[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_5460145180307113484[38] = 0;
   out_5460145180307113484[39] = -state[7];
   out_5460145180307113484[40] = state[6];
   out_5460145180307113484[41] = 0;
   out_5460145180307113484[42] = state[4];
   out_5460145180307113484[43] = -state[3];
   out_5460145180307113484[44] = 0;
   out_5460145180307113484[45] = 0;
   out_5460145180307113484[46] = 0;
   out_5460145180307113484[47] = 0;
   out_5460145180307113484[48] = 0;
   out_5460145180307113484[49] = 0;
   out_5460145180307113484[50] = 1;
   out_5460145180307113484[51] = 0;
   out_5460145180307113484[52] = 0;
   out_5460145180307113484[53] = 1;
}
void h_13(double *state, double *unused, double *out_8548667666729308967) {
   out_8548667666729308967[0] = state[3];
   out_8548667666729308967[1] = state[4];
   out_8548667666729308967[2] = state[5];
}
void H_13(double *state, double *unused, double *out_8435647581552317428) {
   out_8435647581552317428[0] = 0;
   out_8435647581552317428[1] = 0;
   out_8435647581552317428[2] = 0;
   out_8435647581552317428[3] = 1;
   out_8435647581552317428[4] = 0;
   out_8435647581552317428[5] = 0;
   out_8435647581552317428[6] = 0;
   out_8435647581552317428[7] = 0;
   out_8435647581552317428[8] = 0;
   out_8435647581552317428[9] = 0;
   out_8435647581552317428[10] = 0;
   out_8435647581552317428[11] = 0;
   out_8435647581552317428[12] = 0;
   out_8435647581552317428[13] = 0;
   out_8435647581552317428[14] = 0;
   out_8435647581552317428[15] = 0;
   out_8435647581552317428[16] = 0;
   out_8435647581552317428[17] = 0;
   out_8435647581552317428[18] = 0;
   out_8435647581552317428[19] = 0;
   out_8435647581552317428[20] = 0;
   out_8435647581552317428[21] = 0;
   out_8435647581552317428[22] = 1;
   out_8435647581552317428[23] = 0;
   out_8435647581552317428[24] = 0;
   out_8435647581552317428[25] = 0;
   out_8435647581552317428[26] = 0;
   out_8435647581552317428[27] = 0;
   out_8435647581552317428[28] = 0;
   out_8435647581552317428[29] = 0;
   out_8435647581552317428[30] = 0;
   out_8435647581552317428[31] = 0;
   out_8435647581552317428[32] = 0;
   out_8435647581552317428[33] = 0;
   out_8435647581552317428[34] = 0;
   out_8435647581552317428[35] = 0;
   out_8435647581552317428[36] = 0;
   out_8435647581552317428[37] = 0;
   out_8435647581552317428[38] = 0;
   out_8435647581552317428[39] = 0;
   out_8435647581552317428[40] = 0;
   out_8435647581552317428[41] = 1;
   out_8435647581552317428[42] = 0;
   out_8435647581552317428[43] = 0;
   out_8435647581552317428[44] = 0;
   out_8435647581552317428[45] = 0;
   out_8435647581552317428[46] = 0;
   out_8435647581552317428[47] = 0;
   out_8435647581552317428[48] = 0;
   out_8435647581552317428[49] = 0;
   out_8435647581552317428[50] = 0;
   out_8435647581552317428[51] = 0;
   out_8435647581552317428[52] = 0;
   out_8435647581552317428[53] = 0;
}
void h_14(double *state, double *unused, double *out_9059715222311638935) {
   out_9059715222311638935[0] = state[6];
   out_9059715222311638935[1] = state[7];
   out_9059715222311638935[2] = state[8];
}
void H_14(double *state, double *unused, double *out_6363706140180017788) {
   out_6363706140180017788[0] = 0;
   out_6363706140180017788[1] = 0;
   out_6363706140180017788[2] = 0;
   out_6363706140180017788[3] = 0;
   out_6363706140180017788[4] = 0;
   out_6363706140180017788[5] = 0;
   out_6363706140180017788[6] = 1;
   out_6363706140180017788[7] = 0;
   out_6363706140180017788[8] = 0;
   out_6363706140180017788[9] = 0;
   out_6363706140180017788[10] = 0;
   out_6363706140180017788[11] = 0;
   out_6363706140180017788[12] = 0;
   out_6363706140180017788[13] = 0;
   out_6363706140180017788[14] = 0;
   out_6363706140180017788[15] = 0;
   out_6363706140180017788[16] = 0;
   out_6363706140180017788[17] = 0;
   out_6363706140180017788[18] = 0;
   out_6363706140180017788[19] = 0;
   out_6363706140180017788[20] = 0;
   out_6363706140180017788[21] = 0;
   out_6363706140180017788[22] = 0;
   out_6363706140180017788[23] = 0;
   out_6363706140180017788[24] = 0;
   out_6363706140180017788[25] = 1;
   out_6363706140180017788[26] = 0;
   out_6363706140180017788[27] = 0;
   out_6363706140180017788[28] = 0;
   out_6363706140180017788[29] = 0;
   out_6363706140180017788[30] = 0;
   out_6363706140180017788[31] = 0;
   out_6363706140180017788[32] = 0;
   out_6363706140180017788[33] = 0;
   out_6363706140180017788[34] = 0;
   out_6363706140180017788[35] = 0;
   out_6363706140180017788[36] = 0;
   out_6363706140180017788[37] = 0;
   out_6363706140180017788[38] = 0;
   out_6363706140180017788[39] = 0;
   out_6363706140180017788[40] = 0;
   out_6363706140180017788[41] = 0;
   out_6363706140180017788[42] = 0;
   out_6363706140180017788[43] = 0;
   out_6363706140180017788[44] = 1;
   out_6363706140180017788[45] = 0;
   out_6363706140180017788[46] = 0;
   out_6363706140180017788[47] = 0;
   out_6363706140180017788[48] = 0;
   out_6363706140180017788[49] = 0;
   out_6363706140180017788[50] = 0;
   out_6363706140180017788[51] = 0;
   out_6363706140180017788[52] = 0;
   out_6363706140180017788[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_1963574870199243998) {
  err_fun(nom_x, delta_x, out_1963574870199243998);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_2545170934396116245) {
  inv_err_fun(nom_x, true_x, out_2545170934396116245);
}
void pose_H_mod_fun(double *state, double *out_5600875184942003283) {
  H_mod_fun(state, out_5600875184942003283);
}
void pose_f_fun(double *state, double dt, double *out_7903864425850275230) {
  f_fun(state,  dt, out_7903864425850275230);
}
void pose_F_fun(double *state, double dt, double *out_167663056026311819) {
  F_fun(state,  dt, out_167663056026311819);
}
void pose_h_4(double *state, double *unused, double *out_4564608297381198939) {
  h_4(state, unused, out_4564608297381198939);
}
void pose_H_4(double *state, double *unused, double *out_2400465283840533259) {
  H_4(state, unused, out_2400465283840533259);
}
void pose_h_10(double *state, double *unused, double *out_6876047836504073704) {
  h_10(state, unused, out_6876047836504073704);
}
void pose_H_10(double *state, double *unused, double *out_5460145180307113484) {
  H_10(state, unused, out_5460145180307113484);
}
void pose_h_13(double *state, double *unused, double *out_8548667666729308967) {
  h_13(state, unused, out_8548667666729308967);
}
void pose_H_13(double *state, double *unused, double *out_8435647581552317428) {
  H_13(state, unused, out_8435647581552317428);
}
void pose_h_14(double *state, double *unused, double *out_9059715222311638935) {
  h_14(state, unused, out_9059715222311638935);
}
void pose_H_14(double *state, double *unused, double *out_6363706140180017788) {
  H_14(state, unused, out_6363706140180017788);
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
