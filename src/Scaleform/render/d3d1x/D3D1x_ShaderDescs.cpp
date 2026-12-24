// Functions of Scaleform/render/d3d1x/D3D1x_ShaderDescs in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x142340de0
namespace ns_Scaleform_Render_D3D1x_ComputeShaderDesc_GetDesc {
struct Entry24 { int value; char pad[20]; };
extern Entry24 ShaderIndexingData_0_0_ComputeIndex[][4];
extern void* Scaleform_Render_D3D1x_ComputeShaderDesc_Descs[];
int Scaleform_Render_D3D1x_ShaderDesc_GetShaderIndex(void* self);
void* LookupTablePointer(void* self, int i) { int k = Scaleform_Render_D3D1x_ShaderDesc_GetShaderIndex(self); return Scaleform_Render_D3D1x_ComputeShaderDesc_Descs[ShaderIndexingData_0_0_ComputeIndex[k][i].value]; }
}   // namespace ns_Scaleform_Render_D3D1x_ComputeShaderDesc_GetDesc

// @f4 0x142340e20
namespace ns_Scaleform_Render_D3D1x_DomainShaderDesc_GetDesc {
struct Entry24 { int value; char pad[20]; };
extern Entry24 ShaderIndexingData_0_0_DomainIndex[][4];
extern void* Scaleform_Render_D3D1x_DomainShaderDesc_Descs[];
int Scaleform_Render_D3D1x_ShaderDesc_GetShaderIndex(void* self);
void* LookupTablePointer(void* self, int i) { int k = Scaleform_Render_D3D1x_ShaderDesc_GetShaderIndex(self); return Scaleform_Render_D3D1x_DomainShaderDesc_Descs[ShaderIndexingData_0_0_DomainIndex[k][i].value]; }
}   // namespace ns_Scaleform_Render_D3D1x_DomainShaderDesc_GetDesc

// @f4 0x142340e60
namespace ns_Scaleform_Render_D3D1x_FragShaderDesc_GetDesc {
struct Entry24 { int value; char pad[20]; };
extern Entry24 ShaderIndexingData_0_0_FragIndex[][4];
extern void* Scaleform_Render_D3D1x_FragShaderDesc_Descs[];
int Scaleform_Render_D3D1x_ShaderDesc_GetShaderIndex(void* self);
void* LookupTablePointer(void* self, int i) { int k = Scaleform_Render_D3D1x_ShaderDesc_GetShaderIndex(self); return Scaleform_Render_D3D1x_FragShaderDesc_Descs[ShaderIndexingData_0_0_FragIndex[k][i].value]; }
}   // namespace ns_Scaleform_Render_D3D1x_FragShaderDesc_GetDesc

// @f4 0x142340ea0
namespace ns_Scaleform_Render_D3D1x_GeometryShaderDesc_GetDesc {
struct Entry24 { int value; char pad[20]; };
extern Entry24 ShaderIndexingData_0_0_GeometryIndex[][4];
extern void* Scaleform_Render_D3D1x_GeometryShaderDesc_Descs[];
int Scaleform_Render_D3D1x_ShaderDesc_GetShaderIndex(void* self);
void* LookupTablePointer(void* self, int i) { int k = Scaleform_Render_D3D1x_ShaderDesc_GetShaderIndex(self); return Scaleform_Render_D3D1x_GeometryShaderDesc_Descs[ShaderIndexingData_0_0_GeometryIndex[k][i].value]; }
}   // namespace ns_Scaleform_Render_D3D1x_GeometryShaderDesc_GetDesc

// @f4 0x142340ee0
namespace ns_Scaleform_Render_D3D1x_HullShaderDesc_GetDesc {
struct Entry24 { int value; char pad[20]; };
extern Entry24 ShaderIndexingData_0_0_HullIndex[][4];
extern void* Scaleform_Render_D3D1x_HullShaderDesc_Descs[];
int Scaleform_Render_D3D1x_ShaderDesc_GetShaderIndex(void* self);
void* LookupTablePointer(void* self, int i) { int k = Scaleform_Render_D3D1x_ShaderDesc_GetShaderIndex(self); return Scaleform_Render_D3D1x_HullShaderDesc_Descs[ShaderIndexingData_0_0_HullIndex[k][i].value]; }
}   // namespace ns_Scaleform_Render_D3D1x_HullShaderDesc_GetDesc

// @f4 0x142340f20
namespace ns_Scaleform_Render_D3D1x_VertexShaderDesc_GetDesc {
struct Entry24 { int value; char pad[20]; };
extern Entry24 ShaderIndexingData[][4];
extern void* Scaleform_Render_D3D1x_VertexShaderDesc_Descs[];
int Scaleform_Render_D3D1x_ShaderDesc_GetShaderIndex(void* self);
void* LookupTablePointer(void* self, int i) { int k = Scaleform_Render_D3D1x_ShaderDesc_GetShaderIndex(self); return Scaleform_Render_D3D1x_VertexShaderDesc_Descs[ShaderIndexingData[k][i].value]; }
}   // namespace ns_Scaleform_Render_D3D1x_VertexShaderDesc_GetDesc

// @f4 0x142340fc0
namespace ns_Scaleform_Render_D3D1x_ComputeShaderDesc_GetShaderIndex {
struct Entry24 { int value; char pad[20]; };
extern Entry24 ShaderIndexingData_0_0_ComputeIndex[][4];
int Scaleform_Render_D3D1x_ShaderDesc_GetShaderIndex(void* self);
int LookupTableValue(void* self, int i) { int k = Scaleform_Render_D3D1x_ShaderDesc_GetShaderIndex(self); return ShaderIndexingData_0_0_ComputeIndex[k][i].value; }
}   // namespace ns_Scaleform_Render_D3D1x_ComputeShaderDesc_GetShaderIndex

// @f4 0x142340ff0
namespace ns_Scaleform_Render_D3D1x_DomainShaderDesc_GetShaderIndex {
struct Entry24 { int value; char pad[20]; };
extern Entry24 ShaderIndexingData_0_0_DomainIndex[][4];
int Scaleform_Render_D3D1x_ShaderDesc_GetShaderIndex(void* self);
int LookupTableValue(void* self, int i) { int k = Scaleform_Render_D3D1x_ShaderDesc_GetShaderIndex(self); return ShaderIndexingData_0_0_DomainIndex[k][i].value; }
}   // namespace ns_Scaleform_Render_D3D1x_DomainShaderDesc_GetShaderIndex

// @f4 0x142341020
namespace ns_Scaleform_Render_D3D1x_FragShaderDesc_GetShaderIndex {
struct Entry24 { int value; char pad[20]; };
extern Entry24 ShaderIndexingData_0_0_FragIndex[][4];
int Scaleform_Render_D3D1x_ShaderDesc_GetShaderIndex(void* self);
int LookupTableValue(void* self, int i) { int k = Scaleform_Render_D3D1x_ShaderDesc_GetShaderIndex(self); return ShaderIndexingData_0_0_FragIndex[k][i].value; }
}   // namespace ns_Scaleform_Render_D3D1x_FragShaderDesc_GetShaderIndex

// @f4 0x142341050
namespace ns_Scaleform_Render_D3D1x_GeometryShaderDesc_GetShaderIndex {
struct Entry24 { int value; char pad[20]; };
extern Entry24 ShaderIndexingData_0_0_GeometryIndex[][4];
int Scaleform_Render_D3D1x_ShaderDesc_GetShaderIndex(void* self);
int LookupTableValue(void* self, int i) { int k = Scaleform_Render_D3D1x_ShaderDesc_GetShaderIndex(self); return ShaderIndexingData_0_0_GeometryIndex[k][i].value; }
}   // namespace ns_Scaleform_Render_D3D1x_GeometryShaderDesc_GetShaderIndex

// @f4 0x142341080
namespace ns_Scaleform_Render_D3D1x_HullShaderDesc_GetShaderIndex {
struct Entry24 { int value; char pad[20]; };
extern Entry24 ShaderIndexingData_0_0_HullIndex[][4];
int Scaleform_Render_D3D1x_ShaderDesc_GetShaderIndex(void* self);
int LookupTableValue(void* self, int i) { int k = Scaleform_Render_D3D1x_ShaderDesc_GetShaderIndex(self); return ShaderIndexingData_0_0_HullIndex[k][i].value; }
}   // namespace ns_Scaleform_Render_D3D1x_HullShaderDesc_GetShaderIndex

// @f4 0x1423410b0
namespace ns_Scaleform_Render_D3D1x_ShaderDesc_GetShaderIndex {
// Index into the glyph atlas records. Record zero is the fallback glyph.
int32_t Scaleform_Render_D3D1x_ShaderDesc_GetShaderIndex(int32_t glyphCode)
{
    switch (glyphCode) {
    case 0x0001: return 1;
    case 0x0002: return 2;
    case 0x0003: return 3;
    case 0x0004: return 4;
    case 0x0005: return 5;
    case 0x0006: return 6;
    case 0x0009: return 7;
    case 0x000A: return 8;
    case 0x000B: return 9;
    case 0x000C: return 10;
    case 0x000D: return 11;
    case 0x000E: return 12;
    case 0x0011: return 13;
    case 0x0012: return 14;
    case 0x0013: return 15;
    case 0x0014: return 16;
    case 0x0015: return 17;
    case 0x0016: return 18;
    case 0x0019: return 19;
    case 0x001A: return 20;
    case 0x001B: return 21;
    case 0x001C: return 22;
    case 0x001D: return 23;
    case 0x001E: return 24;
    case 0x0021: return 25;
    case 0x0022: return 26;
    case 0x0023: return 27;
    case 0x0024: return 28;
    case 0x0025: return 29;
    case 0x0026: return 30;
    case 0x0029: return 31;
    case 0x002A: return 32;
    case 0x002B: return 33;
    case 0x002C: return 34;
    case 0x002D: return 35;
    case 0x002E: return 36;
    case 0x0031: return 37;
    case 0x0032: return 38;
    case 0x0033: return 39;
    case 0x0034: return 40;
    case 0x0035: return 41;
    case 0x0036: return 42;
    case 0x0039: return 43;
    case 0x003A: return 44;
    case 0x003B: return 45;
    case 0x003C: return 46;
    case 0x003D: return 47;
    case 0x003E: return 48;
    case 0x0041: return 49;
    case 0x0043: return 50;
    case 0x0045: return 51;
    case 0x0049: return 52;
    case 0x004B: return 53;
    case 0x004D: return 54;
    case 0x0051: return 55;
    case 0x0053: return 56;
    case 0x0055: return 57;
    case 0x0059: return 58;
    case 0x005B: return 59;
    case 0x005D: return 60;
    case 0x0061: return 61;
    case 0x0063: return 62;
    case 0x0065: return 63;
    case 0x0069: return 64;
    case 0x006B: return 65;
    case 0x006D: return 66;
    case 0x0071: return 67;
    case 0x0073: return 68;
    case 0x0075: return 69;
    case 0x0079: return 70;
    case 0x007B: return 71;
    case 0x007D: return 72;
    case 0x0081: return 73;
    case 0x0083: return 74;
    case 0x0085: return 75;
    case 0x0089: return 76;
    case 0x008B: return 77;
    case 0x008D: return 78;
    case 0x00A1: return 79;
    case 0x00A3: return 80;
    case 0x00A5: return 81;
    case 0x00A9: return 82;
    case 0x00AB: return 83;
    case 0x00AD: return 84;

    case 0x0101: return 85;
    case 0x0102: return 86;
    case 0x0103: return 87;
    case 0x0104: return 88;
    case 0x0105: return 89;
    case 0x0106: return 90;
    case 0x0109: return 91;
    case 0x010A: return 92;
    case 0x010B: return 93;
    case 0x010C: return 94;
    case 0x010D: return 95;
    case 0x010E: return 96;
    case 0x0121: return 97;
    case 0x0122: return 98;
    case 0x0123: return 99;
    case 0x0124: return 100;
    case 0x0125: return 101;
    case 0x0126: return 102;
    case 0x0129: return 103;
    case 0x012A: return 104;
    case 0x012B: return 105;
    case 0x012C: return 106;
    case 0x012D: return 107;
    case 0x012E: return 108;
    case 0x0141: return 109;
    case 0x0143: return 110;
    case 0x0145: return 111;
    case 0x0149: return 112;
    case 0x014B: return 113;
    case 0x014D: return 114;
    case 0x0161: return 115;
    case 0x0163: return 116;
    case 0x0165: return 117;
    case 0x0169: return 118;
    case 0x016B: return 119;
    case 0x016D: return 120;

    case 0x0201: return 121;
    case 0x0202: return 122;
    case 0x0203: return 123;
    case 0x0204: return 124;
    case 0x0205: return 125;
    case 0x0206: return 126;
    case 0x0209: return 127;
    case 0x020A: return 128;
    case 0x020B: return 129;
    case 0x020C: return 130;
    case 0x020D: return 131;
    case 0x020E: return 132;
    case 0x0211: return 133;
    case 0x0212: return 134;
    case 0x0213: return 135;
    case 0x0214: return 136;
    case 0x0215: return 137;
    case 0x0216: return 138;
    case 0x0219: return 139;
    case 0x021A: return 140;
    case 0x021B: return 141;
    case 0x021C: return 142;
    case 0x021D: return 143;
    case 0x021E: return 144;
    case 0x0221: return 145;
    case 0x0222: return 146;
    case 0x0223: return 147;
    case 0x0224: return 148;
    case 0x0225: return 149;
    case 0x0226: return 150;
    case 0x0229: return 151;
    case 0x022A: return 152;
    case 0x022B: return 153;
    case 0x022C: return 154;
    case 0x022D: return 155;
    case 0x022E: return 156;
    case 0x0231: return 157;
    case 0x0232: return 158;
    case 0x0233: return 159;
    case 0x0234: return 160;
    case 0x0235: return 161;
    case 0x0236: return 162;
    case 0x0239: return 163;
    case 0x023A: return 164;
    case 0x023B: return 165;
    case 0x023C: return 166;
    case 0x023D: return 167;
    case 0x023E: return 168;
    case 0x0241: return 169;
    case 0x0243: return 170;
    case 0x0245: return 171;
    case 0x0249: return 172;
    case 0x024B: return 173;
    case 0x024D: return 174;
    case 0x0251: return 175;
    case 0x0253: return 176;
    case 0x0255: return 177;
    case 0x0259: return 178;
    case 0x025B: return 179;
    case 0x025D: return 180;
    case 0x0261: return 181;
    case 0x0263: return 182;
    case 0x0265: return 183;
    case 0x0269: return 184;
    case 0x026B: return 185;
    case 0x026D: return 186;
    case 0x0271: return 187;
    case 0x0273: return 188;
    case 0x0275: return 189;
    case 0x0279: return 190;
    case 0x027B: return 191;
    case 0x027D: return 192;
    case 0x0281: return 193;
    case 0x0283: return 194;
    case 0x0285: return 195;
    case 0x0289: return 196;
    case 0x028B: return 197;
    case 0x028D: return 198;
    case 0x02A1: return 199;
    case 0x02A3: return 200;
    case 0x02A5: return 201;
    case 0x02A9: return 202;
    case 0x02AB: return 203;
    case 0x02AD: return 204;

    case 0x0301: return 205;
    case 0x0302: return 206;
    case 0x0303: return 207;
    case 0x0304: return 208;
    case 0x0305: return 209;
    case 0x0306: return 210;
    case 0x0309: return 211;
    case 0x030A: return 212;
    case 0x030B: return 213;
    case 0x030C: return 214;
    case 0x030D: return 215;
    case 0x030E: return 216;
    case 0x0321: return 217;
    case 0x0322: return 218;
    case 0x0323: return 219;
    case 0x0324: return 220;
    case 0x0325: return 221;
    case 0x0326: return 222;
    case 0x0329: return 223;
    case 0x032A: return 224;
    case 0x032B: return 225;
    case 0x032C: return 226;
    case 0x032D: return 227;
    case 0x032E: return 228;
    case 0x0341: return 229;
    case 0x0343: return 230;
    case 0x0345: return 231;
    case 0x0349: return 232;
    case 0x034B: return 233;
    case 0x034D: return 234;
    case 0x0361: return 235;
    case 0x0363: return 236;
    case 0x0365: return 237;
    case 0x0369: return 238;
    case 0x036B: return 239;
    case 0x036D: return 240;

    case 0x0401: return 241;
    case 0x0402: return 242;
    case 0x0403: return 243;
    case 0x0404: return 244;
    case 0x0405: return 245;
    case 0x0406: return 246;
    case 0x0409: return 247;
    case 0x040A: return 248;
    case 0x040B: return 249;
    case 0x040C: return 250;
    case 0x040D: return 251;
    case 0x040E: return 252;
    case 0x0411: return 253;
    case 0x0412: return 254;
    case 0x0413: return 255;
    case 0x0414: return 256;
    case 0x0415: return 257;
    case 0x0416: return 258;
    case 0x0419: return 259;
    case 0x041A: return 260;
    case 0x041B: return 261;
    case 0x041C: return 262;
    case 0x041D: return 263;
    case 0x041E: return 264;
    case 0x0421: return 265;
    case 0x0422: return 266;
    case 0x0423: return 267;
    case 0x0424: return 268;
    case 0x0425: return 269;
    case 0x0426: return 270;
    case 0x0429: return 271;
    case 0x042A: return 272;
    case 0x042B: return 273;
    case 0x042C: return 274;
    case 0x042D: return 275;
    case 0x042E: return 276;
    case 0x0431: return 277;
    case 0x0432: return 278;
    case 0x0433: return 279;
    case 0x0434: return 280;
    case 0x0435: return 281;
    case 0x0436: return 282;
    case 0x0439: return 283;
    case 0x043A: return 284;
    case 0x043B: return 285;
    case 0x043C: return 286;
    case 0x043D: return 287;
    case 0x043E: return 288;
    case 0x0441: return 289;
    case 0x0443: return 290;
    case 0x0445: return 291;
    case 0x0449: return 292;
    case 0x044B: return 293;
    case 0x044D: return 294;
    case 0x0451: return 295;
    case 0x0453: return 296;
    case 0x0455: return 297;
    case 0x0459: return 298;
    case 0x045B: return 299;
    case 0x045D: return 300;
    case 0x0461: return 301;
    case 0x0463: return 302;
    case 0x0465: return 303;
    case 0x0469: return 304;
    case 0x046B: return 305;
    case 0x046D: return 306;
    case 0x0471: return 307;
    case 0x0473: return 308;
    case 0x0475: return 309;
    case 0x0479: return 310;
    case 0x047B: return 311;
    case 0x047D: return 312;
    case 0x0481: return 313;
    case 0x0483: return 314;
    case 0x0485: return 315;
    case 0x0489: return 316;
    case 0x048B: return 317;
    case 0x048D: return 318;
    case 0x04A1: return 319;
    case 0x04A3: return 320;
    case 0x04A5: return 321;
    case 0x04A9: return 322;
    case 0x04AB: return 323;
    case 0x04AD: return 324;

    case 0x0501: return 325;
    case 0x0502: return 326;
    case 0x0503: return 327;
    case 0x0504: return 328;
    case 0x0505: return 329;
    case 0x0506: return 330;
    case 0x0509: return 331;
    case 0x050A: return 332;
    case 0x050B: return 333;
    case 0x050C: return 334;
    case 0x050D: return 335;
    case 0x050E: return 336;
    case 0x0521: return 337;
    case 0x0522: return 338;
    case 0x0523: return 339;
    case 0x0524: return 340;
    case 0x0525: return 341;
    case 0x0526: return 342;
    case 0x0529: return 343;
    case 0x052A: return 344;
    case 0x052B: return 345;
    case 0x052C: return 346;
    case 0x052D: return 347;
    case 0x052E: return 348;
    case 0x0541: return 349;
    case 0x0543: return 350;
    case 0x0545: return 351;
    case 0x0549: return 352;
    case 0x054B: return 353;
    case 0x054D: return 354;
    case 0x0561: return 355;
    case 0x0563: return 356;
    case 0x0565: return 357;
    case 0x0569: return 358;
    case 0x056B: return 359;
    case 0x056D: return 360;

    case 0x8001: return 361;
    case 0x8002: return 362;
    case 0x8003: return 363;
    case 0x8004: return 364;
    case 0x8005: return 365;
    case 0x8006: return 366;
    case 0x8009: return 367;
    case 0x800A: return 368;
    case 0x800B: return 369;
    case 0x800C: return 370;
    case 0x800D: return 371;
    case 0x800E: return 372;
    case 0x8011: return 373;
    case 0x8012: return 374;
    case 0x8013: return 375;
    case 0x8014: return 376;
    case 0x8015: return 377;
    case 0x8016: return 378;
    case 0x8019: return 379;
    case 0x801A: return 380;
    case 0x801B: return 381;
    case 0x801C: return 382;
    case 0x801D: return 383;
    case 0x801E: return 384;
    case 0x8021: return 385;
    case 0x8022: return 386;
    case 0x8023: return 387;
    case 0x8024: return 388;
    case 0x8025: return 389;
    case 0x8026: return 390;
    case 0x8029: return 391;
    case 0x802A: return 392;
    case 0x802B: return 393;
    case 0x802C: return 394;
    case 0x802D: return 395;
    case 0x802E: return 396;
    case 0x8031: return 397;
    case 0x8032: return 398;
    case 0x8033: return 399;
    case 0x8034: return 400;
    case 0x8035: return 401;
    case 0x8036: return 402;
    case 0x8039: return 403;
    case 0x803A: return 404;
    case 0x803B: return 405;
    case 0x803C: return 406;
    case 0x803D: return 407;
    case 0x803E: return 408;
    case 0x8041: return 409;
    case 0x8043: return 410;
    case 0x8045: return 411;
    case 0x8049: return 412;
    case 0x804B: return 413;
    case 0x804D: return 414;
    case 0x8051: return 415;
    case 0x8053: return 416;
    case 0x8055: return 417;
    case 0x8059: return 418;
    case 0x805B: return 419;
    case 0x805D: return 420;
    case 0x8061: return 421;
    case 0x8063: return 422;
    case 0x8065: return 423;
    case 0x8069: return 424;
    case 0x806B: return 425;
    case 0x806D: return 426;
    case 0x8071: return 427;
    case 0x8073: return 428;
    case 0x8075: return 429;
    case 0x8079: return 430;
    case 0x807B: return 431;
    case 0x807D: return 432;

    case 0x8101: return 433;
    case 0x8102: return 434;
    case 0x8103: return 435;
    case 0x8104: return 436;
    case 0x8105: return 437;
    case 0x8106: return 438;
    case 0x8109: return 439;
    case 0x810A: return 440;
    case 0x810B: return 441;
    case 0x810C: return 442;
    case 0x810D: return 443;
    case 0x810E: return 444;
    case 0x8121: return 445;
    case 0x8122: return 446;
    case 0x8123: return 447;
    case 0x8124: return 448;
    case 0x8125: return 449;
    case 0x8126: return 450;
    case 0x8129: return 451;
    case 0x812A: return 452;
    case 0x812B: return 453;
    case 0x812C: return 454;
    case 0x812D: return 455;
    case 0x812E: return 456;
    case 0x8141: return 457;
    case 0x8143: return 458;
    case 0x8145: return 459;
    case 0x8149: return 460;
    case 0x814B: return 461;
    case 0x814D: return 462;
    case 0x8161: return 463;
    case 0x8163: return 464;
    case 0x8165: return 465;
    case 0x8169: return 466;
    case 0x816B: return 467;
    case 0x816D: return 468;

    case 0x20000: return 469;
    case 0x20001: return 470;
    case 0x20002: return 471;
    case 0x20003: return 472;
    case 0x20004: return 473;
    case 0x20005: return 474;
    case 0x20008: return 475;
    case 0x20009: return 476;
    case 0x2000A: return 477;
    case 0x2000B: return 478;
    case 0x2000C: return 479;
    case 0x2000D: return 480;
    case 0x20040: return 481;
    case 0x20042: return 482;
    case 0x20044: return 483;
    case 0x20048: return 484;
    case 0x2004A: return 485;
    case 0x2004C: return 486;

    case 0x20800: return 487;
    case 0x20801: return 488;
    case 0x20802: return 489;
    case 0x20803: return 490;
    case 0x20804: return 491;
    case 0x20805: return 492;
    case 0x20808: return 493;
    case 0x20809: return 494;
    case 0x2080A: return 495;
    case 0x2080B: return 496;
    case 0x2080C: return 497;
    case 0x2080D: return 498;
    case 0x20840: return 499;
    case 0x20842: return 500;
    case 0x20844: return 501;
    case 0x20848: return 502;
    case 0x2084A: return 503;
    case 0x2084C: return 504;
    case 0x20880: return 505;
    case 0x20882: return 506;
    case 0x20884: return 507;
    case 0x20888: return 508;
    case 0x2088A: return 509;
    case 0x2088C: return 510;

    case 0x21000: return 511;
    case 0x21001: return 512;
    case 0x21002: return 513;
    case 0x21003: return 514;
    case 0x21004: return 515;
    case 0x21005: return 516;
    case 0x21008: return 517;
    case 0x21009: return 518;
    case 0x2100A: return 519;
    case 0x2100B: return 520;
    case 0x2100C: return 521;
    case 0x2100D: return 522;
    case 0x21010: return 523;
    case 0x21011: return 524;
    case 0x21012: return 525;
    case 0x21013: return 526;
    case 0x21014: return 527;
    case 0x21015: return 528;
    case 0x21018: return 529;
    case 0x21019: return 530;
    case 0x2101A: return 531;
    case 0x2101B: return 532;
    case 0x2101C: return 533;
    case 0x2101D: return 534;
    case 0x21040: return 535;
    case 0x21042: return 536;
    case 0x21044: return 537;
    case 0x21048: return 538;
    case 0x2104A: return 539;
    case 0x2104C: return 540;
    case 0x21050: return 541;
    case 0x21052: return 542;
    case 0x21054: return 543;
    case 0x21058: return 544;
    case 0x2105A: return 545;
    case 0x2105C: return 546;
    case 0x21080: return 547;
    case 0x21082: return 548;
    case 0x21084: return 549;
    case 0x21088: return 550;
    case 0x2108A: return 551;
    case 0x2108C: return 552;

    case 0x40000: return 553;
    case 0x40001: return 554;
    case 0x40002: return 555;
    case 0x40003: return 556;
    case 0x40004: return 557;
    case 0x40005: return 558;
    case 0x40008: return 559;
    case 0x40009: return 560;
    case 0x4000A: return 561;
    case 0x4000B: return 562;
    case 0x4000C: return 563;
    case 0x4000D: return 564;
    case 0x40010: return 565;
    case 0x40011: return 566;
    case 0x40012: return 567;
    case 0x40013: return 568;
    case 0x40014: return 569;
    case 0x40015: return 570;
    case 0x40018: return 571;
    case 0x40019: return 572;
    case 0x4001A: return 573;
    case 0x4001B: return 574;
    case 0x4001C: return 575;
    case 0x4001D: return 576;
    case 0x40020: return 577;
    case 0x40021: return 578;
    case 0x40022: return 579;
    case 0x40023: return 580;
    case 0x40024: return 581;
    case 0x40025: return 582;
    case 0x40028: return 583;
    case 0x40029: return 584;
    case 0x4002A: return 585;
    case 0x4002B: return 586;
    case 0x4002C: return 587;
    case 0x4002D: return 588;
    case 0x40030: return 589;
    case 0x40031: return 590;
    case 0x40032: return 591;
    case 0x40033: return 592;
    case 0x40034: return 593;
    case 0x40035: return 594;
    case 0x40038: return 595;
    case 0x40039: return 596;
    case 0x4003A: return 597;
    case 0x4003B: return 598;
    case 0x4003C: return 599;
    case 0x4003D: return 600;
    case 0x40080: return 601;
    case 0x40082: return 602;
    case 0x40084: return 603;
    case 0x40088: return 604;
    case 0x4008A: return 605;
    case 0x4008C: return 606;
    case 0x400A0: return 607;
    case 0x400A2: return 608;
    case 0x400A4: return 609;
    case 0x400A8: return 610;
    case 0x400AA: return 611;
    case 0x400AC: return 612;

    case 0x40100: return 613;
    case 0x40101: return 614;
    case 0x40102: return 615;
    case 0x40103: return 616;
    case 0x40104: return 617;
    case 0x40105: return 618;
    case 0x40108: return 619;
    case 0x40109: return 620;
    case 0x4010A: return 621;
    case 0x4010B: return 622;
    case 0x4010C: return 623;
    case 0x4010D: return 624;
    case 0x40120: return 625;
    case 0x40121: return 626;
    case 0x40122: return 627;
    case 0x40123: return 628;
    case 0x40124: return 629;
    case 0x40125: return 630;
    case 0x40128: return 631;
    case 0x40129: return 632;
    case 0x4012A: return 633;
    case 0x4012B: return 634;
    case 0x4012C: return 635;
    case 0x4012D: return 636;

    case 0x42000: return 637;
    case 0x42001: return 638;
    case 0x42002: return 639;
    case 0x42003: return 640;
    case 0x42004: return 641;
    case 0x42005: return 642;
    case 0x42008: return 643;
    case 0x42009: return 644;
    case 0x4200A: return 645;
    case 0x4200B: return 646;
    case 0x4200C: return 647;
    case 0x4200D: return 648;
    case 0x42010: return 649;
    case 0x42011: return 650;
    case 0x42012: return 651;
    case 0x42013: return 652;
    case 0x42014: return 653;
    case 0x42015: return 654;
    case 0x42018: return 655;
    case 0x42019: return 656;
    case 0x4201A: return 657;
    case 0x4201B: return 658;
    case 0x4201C: return 659;
    case 0x4201D: return 660;
    case 0x42020: return 661;
    case 0x42021: return 662;
    case 0x42022: return 663;
    case 0x42023: return 664;
    case 0x42024: return 665;
    case 0x42025: return 666;
    case 0x42028: return 667;
    case 0x42029: return 668;
    case 0x4202A: return 669;
    case 0x4202B: return 670;
    case 0x4202C: return 671;
    case 0x4202D: return 672;
    case 0x42030: return 673;
    case 0x42031: return 674;
    case 0x42032: return 675;
    case 0x42033: return 676;
    case 0x42034: return 677;
    case 0x42035: return 678;
    case 0x42038: return 679;
    case 0x42039: return 680;
    case 0x4203A: return 681;
    case 0x4203B: return 682;
    case 0x4203C: return 683;
    case 0x4203D: return 684;
    case 0x42040: return 685;
    case 0x42042: return 686;
    case 0x42044: return 687;
    case 0x42048: return 688;
    case 0x4204A: return 689;
    case 0x4204C: return 690;
    case 0x42050: return 691;
    case 0x42052: return 692;
    case 0x42054: return 693;
    case 0x42058: return 694;
    case 0x4205A: return 695;
    case 0x4205C: return 696;
    case 0x42060: return 697;
    case 0x42062: return 698;
    case 0x42064: return 699;
    case 0x42068: return 700;
    case 0x4206A: return 701;
    case 0x4206C: return 702;
    case 0x42070: return 703;
    case 0x42072: return 704;
    case 0x42074: return 705;
    case 0x42078: return 706;
    case 0x4207A: return 707;
    case 0x4207C: return 708;
    case 0x42080: return 709;
    case 0x42082: return 710;
    case 0x42084: return 711;
    case 0x42088: return 712;
    case 0x4208A: return 713;
    case 0x4208C: return 714;
    case 0x420A0: return 715;
    case 0x420A2: return 716;
    case 0x420A4: return 717;
    case 0x420A8: return 718;
    case 0x420AA: return 719;
    case 0x420AC: return 720;

    case 0x42100: return 721;
    case 0x42101: return 722;
    case 0x42102: return 723;
    case 0x42103: return 724;
    case 0x42104: return 725;
    case 0x42105: return 726;
    case 0x42108: return 727;
    case 0x42109: return 728;
    case 0x4210A: return 729;
    case 0x4210B: return 730;
    case 0x4210C: return 731;
    case 0x4210D: return 732;
    case 0x42120: return 733;
    case 0x42121: return 734;
    case 0x42122: return 735;
    case 0x42123: return 736;
    case 0x42124: return 737;
    case 0x42125: return 738;
    case 0x42128: return 739;
    case 0x42129: return 740;
    case 0x4212A: return 741;
    case 0x4212B: return 742;
    case 0x4212C: return 743;
    case 0x4212D: return 744;
    case 0x42140: return 745;
    case 0x42142: return 746;
    case 0x42144: return 747;
    case 0x42148: return 748;
    case 0x4214A: return 749;
    case 0x4214C: return 750;
    case 0x42160: return 751;
    case 0x42162: return 752;
    case 0x42164: return 753;
    case 0x42168: return 754;
    case 0x4216A: return 755;
    case 0x4216C: return 756;

    case 0x60000: return 757;
    case 0x60001: return 758;
    case 0x60020: return 759;
    case 0x60021: return 760;

    case 0x80000: return 761;
    case 0x80001: return 762;

    case 0x84000: return 763;
    case 0x84001: return 764;

    case 0xA0000: return 765;
    case 0xA0001: return 766;

    case 0xA0200: return 767;
    case 0xA0201: return 768;

    case 0xA4000: return 769;
    case 0xA4001: return 770;

    case 0xA8400: return 771;
    case 0xA8401: return 772;

    case 0xA8800: return 773;
    case 0xA8801: return 774;

    case 0xA9000: return 775;
    case 0xA9001: return 776;

    case 0xA9200: return 777;
    case 0xA9201: return 778;

    case 0xAA000: return 779;
    case 0xAA001: return 780;

    case 0xAA200: return 781;
    case 0xAA201: return 782;

    case 0xB0000: return 783;
    case 0xB0001: return 784;

    case 0xB0200: return 785;
    case 0xB0201: return 786;

    case 0xC0000: return 787;

    case 0xC0100: return 788;

    case 0xC8000: return 789;

    case 0xE0000: return 790;
    case 0xE0020: return 791;
    case 0xE0040: return 792;
    case 0xE0080: return 793;
    case 0xE00A0: return 794;
    case 0xE00C0: return 795;

    case 0x100000: return 796;

    case 0x120000: return 797;

    case 0x140000: return 798;

    case 0x160000: return 799;
    case 0x160001: return 800;
    case 0x160002: return 801;
    case 0x160004: return 802;
    case 0x160008: return 803;
    case 0x160010: return 804;
    default: return 0;
    }
}
}   // namespace ns_Scaleform_Render_D3D1x_ShaderDesc_GetShaderIndex

// @f4 0x142343c30
namespace ns_Scaleform_Render_D3D1x_VertexShaderDesc_GetShaderIndex {
struct Entry24 { int value; char pad[20]; };
extern Entry24 ShaderIndexingData[][4];
int Scaleform_Render_D3D1x_ShaderDesc_GetShaderIndex(void* self);
int LookupTableValue(void* self, int i) { int k = Scaleform_Render_D3D1x_ShaderDesc_GetShaderIndex(self); return ShaderIndexingData[k][i].value; }
}   // namespace ns_Scaleform_Render_D3D1x_VertexShaderDesc_GetShaderIndex

// @f4 0x142343cd0
namespace ns_Scaleform_Render_D3D1x_ShaderDesc_IsShaderVersionSupported {
// Reasoned: whether a kind is one of 0-3.
bool Scaleform_Render_D3D1x_ShaderDesc_IsShaderVersionSupported(int32_t kind)
{
    bool result = false;
    switch (kind)
    {
    case 0: result = true; break;
    case 1: result = true; break;
    case 2: result = true; break;
    case 3: result = true; break;
    }
    return result;
}
}   // namespace ns_Scaleform_Render_D3D1x_ShaderDesc_IsShaderVersionSupported

// @f4 0x142343d50
namespace ns_find_error_text {
extern const char pcre_error_texts[];
extern const char str_Error_text_not_found_please_report[];

// src: PC_PDB_2019 0x142343d50
static inline void Help_1(int8_t& ch, const char*& p)
{
    ch = *p++;
}

const char* find_error_text(int errorCode)
{
    const char* p = pcre_error_texts;
    for (; errorCode > 0; --errorCode)
    {
        int8_t ch;
        do
        {
            {
                int8_t& ch_in1 = ch;
                const char*& p_in1 = p;
                ch_in1 = *p_in1++;
            }
        } while (ch != '\0');
        if (*p == '\0')
        {
            return str_Error_text_not_found_please_report;
        }
    }
    return p;
}
}   // namespace ns_find_error_text

// @f4 0x142343d80
namespace ns_expand_workspace {
typedef uint64_t vfunc_t(...);

extern uint8_t * pcre_malloc;
extern uint8_t * pcre_free;

uint32_t expand_workspace(int64_t a1)
{
    int v1;
    int64_t v2;
    struct { int v; } w_v3;

    v1 = *(int *)(a1 + 0x60);
    w_v3.v = v1 * 2;
    if (0x64000 < w_v3.v) {
        w_v3.v = 0x64000;
    }
    if ((v1 < 0x64000) && (100 <= w_v3.v - v1)) {
        v2 = ((int64_t (*)(int64_t))((vfunc_t *)pcre_malloc))((int64_t)w_v3.v);
        if (v2 == 0) {
            return 0x15;
        }
        memcpy((void *)(v2),(const void *)(*(uint64_t *)(a1 + 0x20)),(int64_t)*(int *)(a1 + 0x60));
        *(int64_t *)(a1 + 0x48) = *(int64_t *)(a1 + 0x48) + (v2 - *(int64_t *)(a1 + 0x20));
        if (0x1000 < *(int *)(a1 + 0x60)) {
            ((void (*)(int64_t))((vfunc_t *)pcre_free))(*(int64_t *)(a1 + 0x20));
        }
        *(int64_t *)(a1 + 0x20) = v2;
        *(int *)(a1 + 0x60) = w_v3.v;
        return 0;
    }
    return 0x48;
}
}   // namespace ns_expand_workspace

// @f4 0x142343e30
namespace f4m_142343e30 {
// PCRE 8.21 digitab (pcre_compile.c): character class table; bit 0x04 (ctype_digit) marks the decimal digits
extern const unsigned char pcre_digitab[];

// src: PCRE 8.21 (pcre_compile.c); static there
// checks whether the text after a { is a counted repeat: {n}, {n,} or {n,m}
int is_counted_repeat(const unsigned char* p)
{
    if ((pcre_digitab[*p++] & 0x04) == 0) return 0;
    while ((pcre_digitab[*p] & 0x04) != 0) p++;
    if (*p == '}') return 1;

    if (*p++ != ',') return 0;
    if (*p == '}') return 1;

    if ((pcre_digitab[*p++] & 0x04) == 0) return 0;
    while ((pcre_digitab[*p] & 0x04) != 0) p++;

    return (*p == '}');
}
}   // namespace f4m_142343e30

// @f4 0x142345c00
namespace f4m_142345c00 {
// PCRE 8.21 (pcre_internal.h): a capturing group that is still open while compiling (only used through a pointer here)
struct open_capitem;

// PCRE 8.21 (pcre_internal.h): the state shared by the compile functions
struct compile_data {
    const unsigned char* lcc;              // lower casing table
    const unsigned char* fcc;              // case flipping table
    const unsigned char* cbits;            // character type table
    const unsigned char* ctypes;           // table of type maps
    const unsigned char* start_workspace;
    const unsigned char* start_code;
    const unsigned char* start_pattern;
    const unsigned char* end_pattern;
    open_capitem* open_caps;
    unsigned char* hwm;                    // high watermark of the workspace
    unsigned char* name_table;
    int names_found;
    int name_entry_size;
    int workspace_size;
    int bracount;
    int final_bracount;
    int top_backref;
    unsigned int backref_map;
    int assert_depth;
    int external_options;
    int external_flags;
    int req_varyopt;
    int had_accept;
    int check_lookbehind;
    int nltype;
    int nllen;
    unsigned char nl[4];
};

// src: PCRE 8.21 (pcre_compile.c); static there
// writes an automatic callout (OP_CALLOUT, number 255) with the pattern offset and a length still to be filled in
unsigned char* auto_callout(unsigned char* code, const unsigned char* ptr, compile_data* cd)
{
    *code++ = 112;  // OP_CALLOUT
    *code++ = 255;
    // PUT(code, 0, pattern offset): a 2-byte big-endian link (LINK_SIZE 2); the macro evaluates its value twice
    code[0] = (unsigned char)((int)(ptr - cd->start_pattern) >> 8);
    code[1] = (unsigned char)((int)(ptr - cd->start_pattern) & 255);
    // PUT(code, LINK_SIZE, 0): default length
    code[2] = 0 >> 8;
    code[3] = 0 & 255;
    return code + 2 * 2;
}
}   // namespace f4m_142345c00

// @f4 0x142345c30
namespace f4m_142345c30 {
// PCRE 8.21 (pcre_internal.h): a capturing group that is still open while compiling (only used through a pointer here)
struct open_capitem;

// PCRE 8.21 (pcre_internal.h): the state shared by the compile functions
struct compile_data {
    const unsigned char* lcc;              // lower casing table
    const unsigned char* fcc;              // case flipping table
    const unsigned char* cbits;            // character type table
    const unsigned char* ctypes;           // table of type maps
    const unsigned char* start_workspace;
    const unsigned char* start_code;
    const unsigned char* start_pattern;
    const unsigned char* end_pattern;
    open_capitem* open_caps;
    unsigned char* hwm;                    // high watermark of the workspace
    unsigned char* name_table;
    int names_found;
    int name_entry_size;
    int workspace_size;
    int bracount;
    int final_bracount;
    int top_backref;
    unsigned int backref_map;
    int assert_depth;
    int external_options;
    int external_flags;
    int req_varyopt;
    int had_accept;
    int check_lookbehind;
    int nltype;
    int nllen;
    unsigned char nl[4];
};

// src: PCRE 8.21 (pcre_compile.c); static there
// fills in the length of the pattern item that follows a callout, now that its end is known
void complete_callout(unsigned char* previous_callout, const unsigned char* ptr, compile_data* cd)
{
    // GET(previous_callout, 2): the 2-byte big-endian pattern offset stored by the callout
    int length = (int)(ptr - cd->start_pattern - ((previous_callout[2] << 8) | previous_callout[2 + 1]));
    // PUT(previous_callout, 2 + LINK_SIZE, length)
    previous_callout[2 + 2] = (unsigned char)(length >> 8);
    previous_callout[2 + 2 + 1] = (unsigned char)(length & 255);
}
}   // namespace f4m_142345c30

// @f4 0x142b24c10
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_D3D1x_ShaderDescs {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Scaleform_Render_Matrix3x4_float_Identity;

// Sets the global matrix to identity.
void init_Scaleform_Render_Matrix3x4_float_Identity_D3D1x_ShaderDescs()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_D3D1x_ShaderDescs

// @f4 0x142b24c50
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchSolid {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FSolid_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchSolid_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchSolid()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchSolid_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FSolid_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchSolid

// @f4 0x142b24c60
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchSolidInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FSolidInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchSolidInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchSolidInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchSolidInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FSolidInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchSolidInv

// @f4 0x142b24c70
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchSolidMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FSolidMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchSolidMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchSolidMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchSolidMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FSolidMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchSolidMul

// @f4 0x142b24c80
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTG {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTG_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTG_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTG()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTG_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTG_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTG

// @f4 0x142b24c90
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxform {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxform_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxform_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxform()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxform_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxform_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxform

// @f4 0x142b24ca0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformAc {
extern uint32_t Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAc_size;
extern uint32_t ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformAc_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformAc() { ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformAc_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAc_size; }
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformAc

// @f4 0x142b24cb0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformAcEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformAcEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformAcEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformAcEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformAcEAlpha

// @f4 0x142b24cc0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformAcEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformAcEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformAcEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformAcEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformAcEAlphaInv

// @f4 0x142b24cd0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformAcEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformAcEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformAcEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformAcEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformAcEAlphaMul

// @f4 0x142b24ce0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformAcInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformAcInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformAcInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformAcInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformAcInv

// @f4 0x142b24cf0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformAcMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformAcMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformAcMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformAcMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformAcMul

// @f4 0x142b24d00
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformEAlpha

// @f4 0x142b24d10
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformEAlphaInv

// @f4 0x142b24d20
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformEAlphaMul

// @f4 0x142b24d30
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformInv

// @f4 0x142b24d40
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformMul

// @f4 0x142b24d50
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGEAlpha

// @f4 0x142b24d60
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGEAlphaInv

// @f4 0x142b24d70
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGEAlphaMul

// @f4 0x142b24d80
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGEAlphaTexDensity {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGEAlphaTexDensity_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGEAlphaTexDensity_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGEAlphaTexDensity()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGEAlphaTexDensity_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGEAlphaTexDensity_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGEAlphaTexDensity

// @f4 0x142b24d90
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGInv

// @f4 0x142b24da0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGMul

// @f4 0x142b24db0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexDensity {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexDensity_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexDensity_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexDensity()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexDensity_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexDensity_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexDensity

// @f4 0x142b24dc0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTG {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTG_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTG_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTG()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTG_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTG_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTG

// @f4 0x142b24dd0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxform {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxform_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxform_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxform()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxform_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxform_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxform

// @f4 0x142b24de0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformAc {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAc_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformAc_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformAc()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformAc_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAc_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformAc

// @f4 0x142b24df0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformAcEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformAcEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformAcEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformAcEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformAcEAlpha

// @f4 0x142b24e00
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformAcEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformAcEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformAcEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformAcEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformAcEAlphaInv

// @f4 0x142b24e10
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformAcEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformAcEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformAcEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformAcEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformAcEAlphaMul

// @f4 0x142b24e20
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformAcInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformAcInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformAcInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformAcInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformAcInv

// @f4 0x142b24e30
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformAcMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformAcMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformAcMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformAcMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformAcMul

// @f4 0x142b24e40
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformEAlpha

// @f4 0x142b24e50
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformEAlphaInv

// @f4 0x142b24e60
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformEAlphaMul

// @f4 0x142b24e70
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformInv

// @f4 0x142b24e80
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformMul()
{
    ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformMul

// @f4 0x142b24e90
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGEAlpha

// @f4 0x142b24ea0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGEAlphaInv

// @f4 0x142b24eb0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGEAlphaMul

// @f4 0x142b24ec0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGEAlphaTexDensity {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGEAlphaTexDensity_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGEAlphaTexDensity_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGEAlphaTexDensity()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGEAlphaTexDensity_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGEAlphaTexDensity_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGEAlphaTexDensity

// @f4 0x142b24ed0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGInv

// @f4 0x142b24ee0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGMul

// @f4 0x142b24ef0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGTexDensity {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGTexDensity_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGTexDensity_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGTexDensity()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGTexDensity_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGTexDensity_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGTexDensity

// @f4 0x142b24f00
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertex {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertex_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertex_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertex()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertex_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertex_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertex

// @f4 0x142b24f10
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxform {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxform_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxform_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxform()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxform_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxform_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxform

// @f4 0x142b24f20
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformAc {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAc_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformAc_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformAc()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformAc_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAc_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformAc

// @f4 0x142b24f30
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformAcEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformAcEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformAcEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformAcEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformAcEAlpha

// @f4 0x142b24f40
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformAcEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformAcEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformAcEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformAcEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformAcEAlphaInv

// @f4 0x142b24f50
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformAcEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformAcEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformAcEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformAcEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformAcEAlphaMul

// @f4 0x142b24f60
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformAcInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformAcInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformAcInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformAcInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformAcInv

// @f4 0x142b24f70
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformAcMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformAcMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformAcMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformAcMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformAcMul

// @f4 0x142b24f80
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformEAlpha

// @f4 0x142b24f90
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformEAlphaInv

// @f4 0x142b24fa0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformEAlphaMul

// @f4 0x142b24fb0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformInv

// @f4 0x142b24fc0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformMul

// @f4 0x142b24fd0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexEAlpha

// @f4 0x142b24fe0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexEAlphaInv

// @f4 0x142b24ff0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexEAlphaMul

// @f4 0x142b25000
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexEAlphaTexDensity {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexEAlphaTexDensity_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexEAlphaTexDensity_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexEAlphaTexDensity()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexEAlphaTexDensity_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexEAlphaTexDensity_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexEAlphaTexDensity

// @f4 0x142b25010
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexInv

// @f4 0x142b25020
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexMul

// @f4 0x142b25030
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexTexDensity {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexTexDensity_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexTexDensity_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexTexDensity()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexTexDensity_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexTexDensity_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexTexDensity

// @f4 0x142b25040
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchText {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FText_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchText_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchText()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchText_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FText_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchText

// @f4 0x142b25050
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTextInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTextInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTextInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTextInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTextInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTextInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTextInv

// @f4 0x142b25060
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTextMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTextMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTextMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTextMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTextMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTextMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTextMul

// @f4 0x142b25070
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTextTexDensity {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTextTexDensity_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTextTexDensity_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTextTexDensity()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTextTexDensity_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTextTexDensity_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTextTexDensity

// @f4 0x142b25080
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertex {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertex_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchVertex_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertex()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchVertex_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertex_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertex

// @f4 0x142b25090
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxform {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxform_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxform_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxform()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxform_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxform_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxform

// @f4 0x142b250a0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformAc {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAc_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformAc_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformAc()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformAc_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAc_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformAc

// @f4 0x142b250b0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformAcEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformAcEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformAcEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformAcEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformAcEAlpha

// @f4 0x142b250c0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformAcEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformAcEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformAcEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformAcEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformAcEAlphaInv

// @f4 0x142b250d0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformAcEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformAcEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformAcEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformAcEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformAcEAlphaMul

// @f4 0x142b250e0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformAcInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformAcInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformAcInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformAcInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformAcInv

// @f4 0x142b250f0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformAcMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformAcMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformAcMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformAcMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformAcMul

// @f4 0x142b25100
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformEAlpha

// @f4 0x142b25110
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformEAlphaInv

// @f4 0x142b25120
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformEAlphaMul

// @f4 0x142b25130
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformInv

// @f4 0x142b25140
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformMul

// @f4 0x142b25150
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchVertexEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchVertexEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexEAlpha

// @f4 0x142b25160
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchVertexEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchVertexEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexEAlphaInv

// @f4 0x142b25170
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchVertexEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchVertexEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexEAlphaMul

// @f4 0x142b25180
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchVertexInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchVertexInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexInv

// @f4 0x142b25190
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchVertexMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchVertexMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexMul

// @f4 0x142b251a0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUV {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUV_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUV_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUV()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUV_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUV_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUV

// @f4 0x142b251b0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVA {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVA_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVA_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVA()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVA_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVA_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVA

// @f4 0x142b251c0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxform {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxform_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxform_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxform()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxform_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxform_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxform

// @f4 0x142b251d0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformAc {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAc_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformAc_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformAc()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformAc_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAc_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformAc

// @f4 0x142b251e0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformAcEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformAcEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformAcEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformAcEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformAcEAlpha

// @f4 0x142b251f0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformAcEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformAcEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformAcEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformAcEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformAcEAlphaInv

// @f4 0x142b25200
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformAcEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformAcEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformAcEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformAcEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformAcEAlphaMul

// @f4 0x142b25210
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformAcInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformAcInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformAcInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformAcInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformAcInv

// @f4 0x142b25220
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformAcMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformAcMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformAcMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformAcMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformAcMul

// @f4 0x142b25230
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformEAlpha

// @f4 0x142b25240
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformEAlphaInv

// @f4 0x142b25250
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformEAlphaMul

// @f4 0x142b25260
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformInv

// @f4 0x142b25270
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformMul

// @f4 0x142b25280
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVAEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVAEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVAEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVAEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVAEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVAEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVAEAlpha

// @f4 0x142b25290
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVAEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVAEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVAEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVAEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVAEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVAEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVAEAlphaInv

// @f4 0x142b252a0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVAEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVAEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVAEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVAEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVAEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVAEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVAEAlphaMul

// @f4 0x142b252b0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVAEAlphaTexDensity {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVAEAlphaTexDensity_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVAEAlphaTexDensity_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVAEAlphaTexDensity()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVAEAlphaTexDensity_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVAEAlphaTexDensity_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVAEAlphaTexDensity

// @f4 0x142b252c0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVAInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVAInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVAInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVAInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVAInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVAInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVAInv

// @f4 0x142b252d0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVAMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVAMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVAMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVAMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVAMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVAMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVAMul

// @f4 0x142b252e0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVATexDensity {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVATexDensity_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVATexDensity_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVATexDensity()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVATexDensity_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVATexDensity_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVATexDensity

// @f4 0x142b252f0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxform {
extern uint32_t Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxform_size;
extern uint32_t ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxform_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxform() { ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxform_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxform_size; }
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxform

// @f4 0x142b25300
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformAc {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxformAc_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformAc_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformAc()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformAc_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxformAc_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformAc

// @f4 0x142b25310
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformAcEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxformAcEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformAcEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformAcEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformAcEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxformAcEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformAcEAlpha

// @f4 0x142b25320
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformAcEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxformAcEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformAcEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformAcEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformAcEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxformAcEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformAcEAlphaMul

// @f4 0x142b25330
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformAcMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxformAcMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformAcMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformAcMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformAcMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxformAcMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformAcMul

// @f4 0x142b25340
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxformEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxformEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformEAlpha

// @f4 0x142b25350
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxformEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxformEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformEAlphaMul

// @f4 0x142b25360
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxformMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxformMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformMul

// @f4 0x142b25370
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVEAlpha

// @f4 0x142b25380
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVEAlphaMul

// @f4 0x142b25390
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVEAlphaTexDensity {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVEAlphaTexDensity_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVEAlphaTexDensity_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVEAlphaTexDensity()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVEAlphaTexDensity_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVEAlphaTexDensity_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVEAlphaTexDensity

// @f4 0x142b253a0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVMul

// @f4 0x142b253b0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVTexDensity {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVTexDensity_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVTexDensity_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVTexDensity()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVTexDensity_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVTexDensity_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVTexDensity

// @f4 0x142b253c0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBlendDarken {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBlendDarken_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBlendDarken_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBlendDarken()
{
	ShaderDesc_FS_D3D1xFL10X_FBlendDarken_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBlendDarken_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBlendDarken

// @f4 0x142b253d0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBlendDifference {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBlendDifference_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBlendDifference_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBlendDifference()
{
	ShaderDesc_FS_D3D1xFL10X_FBlendDifference_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBlendDifference_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBlendDifference

// @f4 0x142b253e0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBlendHardlight {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBlendHardlight_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBlendHardlight_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBlendHardlight()
{
	ShaderDesc_FS_D3D1xFL10X_FBlendHardlight_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBlendHardlight_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBlendHardlight

// @f4 0x142b253f0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBlendLayer {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBlendLayer_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBlendLayer_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBlendLayer()
{
	ShaderDesc_FS_D3D1xFL10X_FBlendLayer_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBlendLayer_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBlendLayer

// @f4 0x142b25400
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBlendLighten {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBlendLighten_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBlendLighten_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBlendLighten()
{
	ShaderDesc_FS_D3D1xFL10X_FBlendLighten_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBlendLighten_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBlendLighten

// @f4 0x142b25410
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBlendOverlay {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBlendOverlay_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBlendOverlay_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBlendOverlay()
{
	ShaderDesc_FS_D3D1xFL10X_FBlendOverlay_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBlendOverlay_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBlendOverlay

// @f4 0x142b25420
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox1Blur {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox1Blur_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBox1Blur_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox1Blur()
{
	ShaderDesc_FS_D3D1xFL10X_FBox1Blur_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox1Blur_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox1Blur

// @f4 0x142b25430
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox1BlurMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox1BlurMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBox1BlurMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox1BlurMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBox1BlurMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox1BlurMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox1BlurMul

// @f4 0x142b25440
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2Blur {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2Blur_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBox2Blur_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2Blur()
{
	ShaderDesc_FS_D3D1xFL10X_FBox2Blur_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2Blur_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2Blur

// @f4 0x142b25450
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2BlurMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2BlurMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBox2BlurMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2BlurMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBox2BlurMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2BlurMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2BlurMul

// @f4 0x142b25460
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2FullShadowHighlight {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2FullShadowHighlight_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBox2FullShadowHighlight_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2FullShadowHighlight()
{
	ShaderDesc_FS_D3D1xFL10X_FBox2FullShadowHighlight_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2FullShadowHighlight_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2FullShadowHighlight

// @f4 0x142b25470
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2FullShadowHighlightMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2FullShadowHighlightMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBox2FullShadowHighlightMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2FullShadowHighlightMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBox2FullShadowHighlightMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2FullShadowHighlightMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2FullShadowHighlightMul

// @f4 0x142b25480
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadow {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2InnerShadow_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadow_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadow()
{
	ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadow_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2InnerShadow_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadow

// @f4 0x142b25490
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadowHighlight {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2InnerShadowHighlight_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadowHighlight_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadowHighlight()
{
	ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadowHighlight_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2InnerShadowHighlight_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadowHighlight

// @f4 0x142b254a0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadowHighlightKnockout {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2InnerShadowHighlightKnockout_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadowHighlightKnockout_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadowHighlightKnockout()
{
	ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadowHighlightKnockout_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2InnerShadowHighlightKnockout_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadowHighlightKnockout

// @f4 0x142b254b0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadowHighlightKnockoutMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2InnerShadowHighlightKnockoutMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadowHighlightKnockoutMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadowHighlightKnockoutMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadowHighlightKnockoutMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2InnerShadowHighlightKnockoutMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadowHighlightKnockoutMul

// @f4 0x142b254c0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadowHighlightMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2InnerShadowHighlightMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadowHighlightMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadowHighlightMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadowHighlightMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2InnerShadowHighlightMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadowHighlightMul

// @f4 0x142b254d0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadowKnockout {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2InnerShadowKnockout_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadowKnockout_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadowKnockout()
{
	ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadowKnockout_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2InnerShadowKnockout_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadowKnockout

// @f4 0x142b254e0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadowKnockoutMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2InnerShadowKnockoutMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadowKnockoutMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadowKnockoutMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadowKnockoutMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2InnerShadowKnockoutMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadowKnockoutMul

// @f4 0x142b254f0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadowMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2InnerShadowMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadowMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadowMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadowMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2InnerShadowMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadowMul

// @f4 0x142b25500
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2Shadow {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2Shadow_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBox2Shadow_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2Shadow()
{
	ShaderDesc_FS_D3D1xFL10X_FBox2Shadow_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2Shadow_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2Shadow

// @f4 0x142b25510
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2ShadowHighlight {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2ShadowHighlight_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBox2ShadowHighlight_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2ShadowHighlight()
{
	ShaderDesc_FS_D3D1xFL10X_FBox2ShadowHighlight_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2ShadowHighlight_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2ShadowHighlight

// @f4 0x142b25520
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2ShadowHighlightKnockout {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2ShadowHighlightKnockout_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBox2ShadowHighlightKnockout_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2ShadowHighlightKnockout()
{
	ShaderDesc_FS_D3D1xFL10X_FBox2ShadowHighlightKnockout_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2ShadowHighlightKnockout_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2ShadowHighlightKnockout

// @f4 0x142b25530
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2ShadowHighlightKnockoutMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2ShadowHighlightKnockoutMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBox2ShadowHighlightKnockoutMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2ShadowHighlightKnockoutMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBox2ShadowHighlightKnockoutMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2ShadowHighlightKnockoutMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2ShadowHighlightKnockoutMul

// @f4 0x142b25540
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2ShadowHighlightMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2ShadowHighlightMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBox2ShadowHighlightMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2ShadowHighlightMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBox2ShadowHighlightMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2ShadowHighlightMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2ShadowHighlightMul

// @f4 0x142b25550
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2ShadowKnockout {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2ShadowKnockout_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBox2ShadowKnockout_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2ShadowKnockout()
{
	ShaderDesc_FS_D3D1xFL10X_FBox2ShadowKnockout_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2ShadowKnockout_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2ShadowKnockout

// @f4 0x142b25560
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2ShadowKnockoutMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2ShadowKnockoutMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBox2ShadowKnockoutMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2ShadowKnockoutMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBox2ShadowKnockoutMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2ShadowKnockoutMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2ShadowKnockoutMul

// @f4 0x142b25570
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2ShadowMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2ShadowMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBox2ShadowMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2ShadowMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBox2ShadowMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2ShadowMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2ShadowMul

// @f4 0x142b25580
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2Shadowonly {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2Shadowonly_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBox2Shadowonly_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2Shadowonly()
{
	ShaderDesc_FS_D3D1xFL10X_FBox2Shadowonly_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2Shadowonly_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2Shadowonly

// @f4 0x142b25590
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2ShadowonlyHighlight {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2ShadowonlyHighlight_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBox2ShadowonlyHighlight_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2ShadowonlyHighlight()
{
	ShaderDesc_FS_D3D1xFL10X_FBox2ShadowonlyHighlight_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2ShadowonlyHighlight_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2ShadowonlyHighlight

// @f4 0x142b255a0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2ShadowonlyHighlightMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2ShadowonlyHighlightMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBox2ShadowonlyHighlightMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2ShadowonlyHighlightMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBox2ShadowonlyHighlightMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2ShadowonlyHighlightMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2ShadowonlyHighlightMul

// @f4 0x142b255b0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2ShadowonlyMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2ShadowonlyMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBox2ShadowonlyMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2ShadowonlyMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBox2ShadowonlyMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2ShadowonlyMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2ShadowonlyMul

// @f4 0x142b255c0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FDisplacementMap {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FDisplacementMap_size;
extern int ShaderDesc_FS_D3D1xFL10X_FDisplacementMap_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FDisplacementMap()
{
	ShaderDesc_FS_D3D1xFL10X_FDisplacementMap_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FDisplacementMap_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FDisplacementMap

// @f4 0x142b255d0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FDisplacementMapDMColor {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FDisplacementMapDMColor_size;
extern int ShaderDesc_FS_D3D1xFL10X_FDisplacementMapDMColor_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FDisplacementMapDMColor()
{
	ShaderDesc_FS_D3D1xFL10X_FDisplacementMapDMColor_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FDisplacementMapDMColor_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FDisplacementMapDMColor

// @f4 0x142b255e0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FDisplacementMapDMIgnore {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FDisplacementMapDMIgnore_size;
extern int ShaderDesc_FS_D3D1xFL10X_FDisplacementMapDMIgnore_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FDisplacementMapDMIgnore()
{
	ShaderDesc_FS_D3D1xFL10X_FDisplacementMapDMIgnore_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FDisplacementMapDMIgnore_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FDisplacementMapDMIgnore

// @f4 0x142b255f0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FDrawableCompare {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FDrawableCompare_size;
extern int ShaderDesc_FS_D3D1xFL10X_FDrawableCompare_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FDrawableCompare()
{
	ShaderDesc_FS_D3D1xFL10X_FDrawableCompare_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FDrawableCompare_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FDrawableCompare

// @f4 0x142b25600
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FDrawableCopyPixels {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FDrawableCopyPixels_size;
extern int ShaderDesc_FS_D3D1xFL10X_FDrawableCopyPixels_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FDrawableCopyPixels()
{
	ShaderDesc_FS_D3D1xFL10X_FDrawableCopyPixels_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FDrawableCopyPixels_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FDrawableCopyPixels

// @f4 0x142b25610
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FDrawableCopyPixelsAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FDrawableCopyPixelsAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FDrawableCopyPixelsAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FDrawableCopyPixelsAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FDrawableCopyPixelsAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FDrawableCopyPixelsAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FDrawableCopyPixelsAlpha

// @f4 0x142b25620
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FDrawableCopyPixelsAlphaMergeAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FDrawableCopyPixelsAlphaMergeAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FDrawableCopyPixelsAlphaMergeAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FDrawableCopyPixelsAlphaMergeAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FDrawableCopyPixelsAlphaMergeAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FDrawableCopyPixelsAlphaMergeAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FDrawableCopyPixelsAlphaMergeAlpha

// @f4 0x142b25630
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FDrawableCopyPixelsAlphaNoDestAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FDrawableCopyPixelsAlphaNoDestAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FDrawableCopyPixelsAlphaNoDestAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FDrawableCopyPixelsAlphaNoDestAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FDrawableCopyPixelsAlphaNoDestAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FDrawableCopyPixelsAlphaNoDestAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FDrawableCopyPixelsAlphaNoDestAlpha

// @f4 0x142b25640
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FDrawableCopyPixelsMergeAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FDrawableCopyPixelsMergeAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FDrawableCopyPixelsMergeAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FDrawableCopyPixelsMergeAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FDrawableCopyPixelsMergeAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FDrawableCopyPixelsMergeAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FDrawableCopyPixelsMergeAlpha

// @f4 0x142b25650
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FDrawableCopyPixelsNoDestAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FDrawableCopyPixelsNoDestAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FDrawableCopyPixelsNoDestAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FDrawableCopyPixelsNoDestAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FDrawableCopyPixelsNoDestAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FDrawableCopyPixelsNoDestAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FDrawableCopyPixelsNoDestAlpha

// @f4 0x142b25660
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FDrawableMerge {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FDrawableMerge_size;
extern int ShaderDesc_FS_D3D1xFL10X_FDrawableMerge_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FDrawableMerge()
{
	ShaderDesc_FS_D3D1xFL10X_FDrawableMerge_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FDrawableMerge_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FDrawableMerge

// @f4 0x142b25670
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FDrawablePaletteMap {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FDrawablePaletteMap_size;
extern int ShaderDesc_FS_D3D1xFL10X_FDrawablePaletteMap_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FDrawablePaletteMap()
{
	ShaderDesc_FS_D3D1xFL10X_FDrawablePaletteMap_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FDrawablePaletteMap_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FDrawablePaletteMap

// @f4 0x142b25680
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedSolid {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FSolid_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedSolid_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedSolid()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedSolid_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FSolid_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedSolid

// @f4 0x142b25690
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedSolidInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FSolidInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedSolidInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedSolidInv()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedSolidInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FSolidInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedSolidInv

// @f4 0x142b256a0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedSolidMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FSolidMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedSolidMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedSolidMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedSolidMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FSolidMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedSolidMul

// @f4 0x142b256b0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTG {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTG_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTG_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTG()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTG_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTG_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTG

// @f4 0x142b256c0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxform {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxform_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxform_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxform()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxform_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxform_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxform

// @f4 0x142b256d0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformAc {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAc_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformAc_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformAc()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformAc_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAc_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformAc

// @f4 0x142b256e0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformAcEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformAcEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformAcEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformAcEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformAcEAlpha

// @f4 0x142b256f0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformAcEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformAcEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformAcEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformAcEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformAcEAlphaInv

// @f4 0x142b25700
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformAcEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformAcEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformAcEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformAcEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformAcEAlphaMul

// @f4 0x142b25710
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformAcInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformAcInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformAcInv()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformAcInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformAcInv

// @f4 0x142b25720
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformAcMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformAcMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformAcMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformAcMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformAcMul

// @f4 0x142b25730
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformEAlpha

// @f4 0x142b25740
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformEAlphaInv

// @f4 0x142b25750
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformEAlphaMul

// @f4 0x142b25760
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformInv()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformInv

// @f4 0x142b25770
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformMul

// @f4 0x142b25780
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGEAlpha

// @f4 0x142b25790
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGEAlphaInv

// @f4 0x142b257a0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGEAlphaMul

// @f4 0x142b257b0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGEAlphaTexDensity {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGEAlphaTexDensity_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGEAlphaTexDensity_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGEAlphaTexDensity()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGEAlphaTexDensity_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGEAlphaTexDensity_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGEAlphaTexDensity

// @f4 0x142b257c0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGInv()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGInv

// @f4 0x142b257d0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGMul

// @f4 0x142b257e0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexDensity {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexDensity_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexDensity_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexDensity()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexDensity_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexDensity_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexDensity

// @f4 0x142b257f0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTG {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTG_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTG_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTG()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTG_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTG_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTG

// @f4 0x142b25800
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxform {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxform_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxform_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxform()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxform_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxform_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxform

// @f4 0x142b25810
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformAc {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAc_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformAc_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformAc()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformAc_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAc_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformAc

// @f4 0x142b25820
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformAcEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformAcEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformAcEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformAcEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformAcEAlpha

// @f4 0x142b25830
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformAcEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformAcEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformAcEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformAcEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformAcEAlphaInv

// @f4 0x142b25840
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformAcEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformAcEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformAcEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformAcEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformAcEAlphaMul

// @f4 0x142b25850
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformAcInv {
// init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformAcInv: 13 bytes.
// src: disasm analysis - global copy
extern "C" uint32_t Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcInv_size;
extern "C" uint32_t ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformAcInv_BinarySize;

uint32_t init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformAcInv(void)
{
    uint32_t eax = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcInv_size;
    ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformAcInv_BinarySize = eax;
    return eax;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformAcInv

// @f4 0x142b25860
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformAcMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformAcMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformAcMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformAcMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformAcMul

// @f4 0x142b25870
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformEAlpha

// @f4 0x142b25880
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformEAlphaInv

// @f4 0x142b25890
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformEAlphaMul

// @f4 0x142b258a0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformInv()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformInv

// @f4 0x142b258b0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformMul

// @f4 0x142b258c0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGEAlpha

// @f4 0x142b258d0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGEAlphaInv

// @f4 0x142b258e0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGEAlphaMul {
extern "C" uint32_t Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGEAlphaMul_size;
extern "C" uint32_t ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGEAlphaMul()
{
    ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGEAlphaMul

// @f4 0x142b258f0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGEAlphaTexDensity {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGEAlphaTexDensity_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGEAlphaTexDensity_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGEAlphaTexDensity()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGEAlphaTexDensity_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGEAlphaTexDensity_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGEAlphaTexDensity

// @f4 0x142b25900
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGInv()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGInv

// @f4 0x142b25910
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGMul

// @f4 0x142b25920
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGTexDensity {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGTexDensity_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGTexDensity_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGTexDensity()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGTexDensity_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGTexDensity_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGTexDensity

// @f4 0x142b25930
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertex {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertex_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertex_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertex()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertex_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertex_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertex

// @f4 0x142b25940
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxform {
extern uint32_t Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxform_size;
extern uint32_t ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxform_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxform() { ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxform_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxform_size; }
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxform

// @f4 0x142b25950
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformAc {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAc_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformAc_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformAc()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformAc_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAc_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformAc

// @f4 0x142b25960
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformAcEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformAcEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformAcEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformAcEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformAcEAlpha

// @f4 0x142b25970
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformAcEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformAcEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformAcEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformAcEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformAcEAlphaInv

// @f4 0x142b25980
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformAcEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformAcEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformAcEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformAcEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformAcEAlphaMul

// @f4 0x142b25990
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformAcInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformAcInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformAcInv()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformAcInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformAcInv

// @f4 0x142b259a0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformAcMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformAcMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformAcMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformAcMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformAcMul

// @f4 0x142b259b0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformEAlpha

// @f4 0x142b259c0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformEAlphaInv

// @f4 0x142b259d0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformEAlphaMul

// @f4 0x142b259e0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformInv()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformInv

// @f4 0x142b259f0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformMul

// @f4 0x142b25a00
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexEAlpha

// @f4 0x142b25a10
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexEAlphaInv

// @f4 0x142b25a20
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexEAlphaMul

// @f4 0x142b25a30
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexEAlphaTexDensity {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexEAlphaTexDensity_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexEAlphaTexDensity_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexEAlphaTexDensity()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexEAlphaTexDensity_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexEAlphaTexDensity_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexEAlphaTexDensity

// @f4 0x142b25a40
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexInv()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexInv

// @f4 0x142b25a50
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexMul

// @f4 0x142b25a60
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexTexDensity {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexTexDensity_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexTexDensity_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexTexDensity()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexTexDensity_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexTexDensity_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexTexDensity

// @f4 0x142b25a70
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedText {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FText_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedText_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedText()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedText_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FText_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedText

// @f4 0x142b25a80
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTextInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTextInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTextInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTextInv()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTextInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTextInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTextInv

// @f4 0x142b25a90
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTextMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTextMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTextMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTextMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTextMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTextMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTextMul

// @f4 0x142b25aa0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTextTexDensity {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTextTexDensity_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTextTexDensity_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTextTexDensity()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTextTexDensity_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTextTexDensity_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTextTexDensity

// @f4 0x142b25ab0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertex {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertex_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedVertex_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertex()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedVertex_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertex_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertex

// @f4 0x142b25ac0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxform {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxform_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxform_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxform()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxform_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxform_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxform

// @f4 0x142b25ad0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformAc {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAc_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformAc_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformAc()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformAc_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAc_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformAc

// @f4 0x142b25ae0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformAcEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformAcEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformAcEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformAcEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformAcEAlpha

// @f4 0x142b25af0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformAcEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformAcEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformAcEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformAcEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformAcEAlphaInv

// @f4 0x142b25b00
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformAcEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformAcEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformAcEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformAcEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformAcEAlphaMul

// @f4 0x142b25b10
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformAcInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformAcInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformAcInv()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformAcInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformAcInv

// @f4 0x142b25b20
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformAcMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformAcMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformAcMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformAcMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformAcMul

// @f4 0x142b25b30
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformEAlpha

// @f4 0x142b25b40
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformEAlphaInv {
// Dynamic initializer: copies the embedded shader binary size into the descriptor.
// src: PDB 1.10.155
extern const unsigned Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformEAlphaInv_size;
extern unsigned ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformEAlphaInv_BinarySize;

unsigned init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformEAlphaInv()
{
    return ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformEAlphaInv

// @f4 0x142b25b50
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformEAlphaMul

// @f4 0x142b25b60
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformInv {
extern unsigned int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformInv_size;
extern unsigned int ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformInv_BinarySize;
// src: reasoned name; initializes a global word from its stored default.
void InitializeGlobalWordDefault()
{
    ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformInv

// @f4 0x142b25b70
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformMul

// @f4 0x142b25b80
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedVertexEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedVertexEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexEAlpha

// @f4 0x142b25b90
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedVertexEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedVertexEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexEAlphaInv

// @f4 0x142b25ba0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexEAlphaMul {
extern uint32_t Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexEAlphaMul_size;
extern uint32_t ShaderDesc_FS_D3D1xFL10X_FInstancedVertexEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexEAlphaMul()
{
    ShaderDesc_FS_D3D1xFL10X_FInstancedVertexEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexEAlphaMul

// @f4 0x142b25bb0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedVertexInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexInv()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedVertexInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexInv

// @f4 0x142b25bc0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedVertexMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedVertexMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexMul

// @f4 0x142b25bd0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUV {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUV_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUV_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUV()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUV_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUV_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUV

// @f4 0x142b25be0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVA {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVA_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVA_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVA()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVA_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVA_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVA

// @f4 0x142b25bf0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxform {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxform_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxform_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxform()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxform_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxform_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxform

// @f4 0x142b25c00
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformAc {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAc_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformAc_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformAc()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformAc_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAc_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformAc

// @f4 0x142b25c10
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformAcEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformAcEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformAcEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformAcEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformAcEAlpha

// @f4 0x142b25c20
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformAcEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformAcEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformAcEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformAcEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformAcEAlphaInv

// @f4 0x142b25c30
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformAcEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformAcEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformAcEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformAcEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformAcEAlphaMul

// @f4 0x142b25c40
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformAcInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformAcInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformAcInv()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformAcInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformAcInv

// @f4 0x142b25c50
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformAcMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformAcMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformAcMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformAcMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformAcMul

// @f4 0x142b25c60
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformEAlpha {
// Copies the 32-bit global at 0x142f3973c into the 32-bit global at 0x14389add0.
extern uint32_t Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformEAlpha_size;
extern uint32_t ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformEAlpha()
{
    ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformEAlpha

// @f4 0x142b25c70
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformEAlphaInv

// @f4 0x142b25c80
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformEAlphaMul

// @f4 0x142b25c90
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformInv()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformInv

// @f4 0x142b25ca0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformMul {
extern uint32_t Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformMul_size;
extern uint32_t ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformMul()
{
    ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformMul

// @f4 0x142b25cb0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVAEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVAEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVAEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVAEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVAEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVAEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVAEAlpha

// @f4 0x142b25cc0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVAEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVAEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVAEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVAEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVAEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVAEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVAEAlphaInv

// @f4 0x142b25cd0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVAEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVAEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVAEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVAEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVAEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVAEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVAEAlphaMul

// @f4 0x142b25ce0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVAEAlphaTexDensity {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVAEAlphaTexDensity_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVAEAlphaTexDensity_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVAEAlphaTexDensity()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVAEAlphaTexDensity_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVAEAlphaTexDensity_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVAEAlphaTexDensity

// @f4 0x142b25cf0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVAInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVAInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVAInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVAInv()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVAInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVAInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVAInv

// @f4 0x142b25d00
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVAMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVAMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVAMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVAMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVAMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVAMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVAMul

// @f4 0x142b25d10
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVATexDensity {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVATexDensity_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVATexDensity_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVATexDensity()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVATexDensity_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVATexDensity_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVATexDensity

// @f4 0x142b25d20
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxform {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxform_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxform_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxform()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxform_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxform_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxform

// @f4 0x142b25d30
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformAc {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxformAc_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformAc_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformAc()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformAc_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxformAc_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformAc

// @f4 0x142b25d40
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformAcEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxformAcEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformAcEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformAcEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformAcEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxformAcEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformAcEAlpha

// @f4 0x142b25d50
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformAcEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxformAcEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformAcEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformAcEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformAcEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxformAcEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformAcEAlphaMul

// @f4 0x142b25d60
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformAcMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxformAcMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformAcMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformAcMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformAcMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxformAcMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformAcMul

// @f4 0x142b25d70
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxformEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxformEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformEAlpha

// @f4 0x142b25d80
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxformEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxformEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformEAlphaMul

// @f4 0x142b25d90
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxformMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxformMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformMul

// @f4 0x142b25da0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVEAlpha

// @f4 0x142b25db0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVEAlphaMul

// @f4 0x142b25dc0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVEAlphaTexDensity {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVEAlphaTexDensity_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVEAlphaTexDensity_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVEAlphaTexDensity()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVEAlphaTexDensity_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVEAlphaTexDensity_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVEAlphaTexDensity

// @f4 0x142b25dd0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVMul

// @f4 0x142b25de0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVTexDensity {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVTexDensity_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVTexDensity_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVTexDensity()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVTexDensity_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVTexDensity_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVTexDensity

// @f4 0x142b25df0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FSolid {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FSolid_size;
extern int ShaderDesc_FS_D3D1xFL10X_FSolid_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FSolid()
{
	ShaderDesc_FS_D3D1xFL10X_FSolid_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FSolid_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FSolid

// @f4 0x142b25e00
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FSolidInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FSolidInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FSolidInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FSolidInv()
{
	ShaderDesc_FS_D3D1xFL10X_FSolidInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FSolidInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FSolidInv

// @f4 0x142b25e10
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FSolidMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FSolidMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FSolidMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FSolidMul()
{
	ShaderDesc_FS_D3D1xFL10X_FSolidMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FSolidMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FSolidMul

// @f4 0x142b25e20
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTG {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTG_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTG_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTG()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTG_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTG_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTG

// @f4 0x142b25e30
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCMatrixAc {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCMatrixAc_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGCMatrixAc_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCMatrixAc()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGCMatrixAc_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCMatrixAc_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCMatrixAc

// @f4 0x142b25e40
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCMatrixAcEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCMatrixAcEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGCMatrixAcEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCMatrixAcEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGCMatrixAcEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCMatrixAcEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCMatrixAcEAlpha

// @f4 0x142b25e50
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCMatrixAcEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCMatrixAcEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGCMatrixAcEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCMatrixAcEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGCMatrixAcEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCMatrixAcEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCMatrixAcEAlphaMul

// @f4 0x142b25e60
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCMatrixAcMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCMatrixAcMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGCMatrixAcMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCMatrixAcMul()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGCMatrixAcMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCMatrixAcMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCMatrixAcMul

// @f4 0x142b25e70
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxform {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxform_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGCxform_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxform()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGCxform_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxform_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxform

// @f4 0x142b25e80
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxformAc {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAc_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGCxformAc_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxformAc()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGCxformAc_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAc_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxformAc

// @f4 0x142b25e90
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxformAcEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGCxformAcEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxformAcEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGCxformAcEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxformAcEAlpha

// @f4 0x142b25ea0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxformAcEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGCxformAcEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxformAcEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGCxformAcEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxformAcEAlphaInv

// @f4 0x142b25eb0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxformAcEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGCxformAcEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxformAcEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGCxformAcEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxformAcEAlphaMul

// @f4 0x142b25ec0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxformAcInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGCxformAcInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxformAcInv()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGCxformAcInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxformAcInv

// @f4 0x142b25ed0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxformAcMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGCxformAcMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxformAcMul()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGCxformAcMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxformAcMul

// @f4 0x142b25ee0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxformEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGCxformEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxformEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGCxformEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxformEAlpha

// @f4 0x142b25ef0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxformEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGCxformEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxformEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGCxformEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxformEAlphaInv

// @f4 0x142b25f00
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxformEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGCxformEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxformEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGCxformEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxformEAlphaMul

// @f4 0x142b25f10
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxformInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGCxformInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxformInv()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGCxformInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxformInv

// @f4 0x142b25f20
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxformMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGCxformMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxformMul()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGCxformMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxformMul

// @f4 0x142b25f30
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGEAlpha

// @f4 0x142b25f40
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGEAlphaInv

// @f4 0x142b25f50
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGEAlphaMul

// @f4 0x142b25f60
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGEAlphaTexDensity {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGEAlphaTexDensity_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGEAlphaTexDensity_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGEAlphaTexDensity()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGEAlphaTexDensity_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGEAlphaTexDensity_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGEAlphaTexDensity

// @f4 0x142b25f70
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGInv()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGInv

// @f4 0x142b25f80
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGMul()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGMul

// @f4 0x142b25f90
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexDensity {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexDensity_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGTexDensity_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexDensity()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGTexDensity_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexDensity_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexDensity

// @f4 0x142b25fa0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTG {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTG_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGTexTG_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTG()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGTexTG_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTG_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTG

// @f4 0x142b25fb0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxform {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxform_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxform_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxform()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxform_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxform_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxform

// @f4 0x142b25fc0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformAc {
extern uint32_t Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAc_size;
extern uint32_t ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformAc_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformAc() { ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformAc_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAc_size; }
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformAc

// @f4 0x142b25fd0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformAcEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformAcEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformAcEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformAcEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformAcEAlpha

// @f4 0x142b25fe0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformAcEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformAcEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformAcEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformAcEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformAcEAlphaInv

// @f4 0x142b25ff0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformAcEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformAcEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformAcEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformAcEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformAcEAlphaMul

// @f4 0x142b26000
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformAcInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformAcInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformAcInv()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformAcInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformAcInv

// @f4 0x142b26010
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformAcMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformAcMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformAcMul()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformAcMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformAcMul

// @f4 0x142b26020
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformEAlpha

// @f4 0x142b26030
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformEAlphaInv

// @f4 0x142b26040
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformEAlphaMul

// @f4 0x142b26050
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformInv()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformInv

// @f4 0x142b26060
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformMul()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformMul

// @f4 0x142b26070
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGEAlpha

// @f4 0x142b26080
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGEAlphaInv

// @f4 0x142b26090
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGEAlphaMul

// @f4 0x142b260a0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGEAlphaTexDensity {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGEAlphaTexDensity_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGEAlphaTexDensity_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGEAlphaTexDensity()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGEAlphaTexDensity_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGEAlphaTexDensity_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGEAlphaTexDensity

// @f4 0x142b260b0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGInv()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGInv

// @f4 0x142b260c0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGMul()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGMul

// @f4 0x142b260d0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGTexDensity {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGTexDensity_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGTexDensity_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGTexDensity()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGTexDensity_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGTexDensity_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGTexDensity

// @f4 0x142b260e0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertex {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertex_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGVertex_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertex()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGVertex_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertex_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertex

// @f4 0x142b260f0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxform {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxform_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxform_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxform()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxform_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxform_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxform

// @f4 0x142b26100
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformAc {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAc_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformAc_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformAc()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformAc_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAc_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformAc

// @f4 0x142b26110
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformAcEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformAcEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformAcEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformAcEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformAcEAlpha

// @f4 0x142b26120
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformAcEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformAcEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformAcEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformAcEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformAcEAlphaInv

// @f4 0x142b26130
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformAcEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformAcEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformAcEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformAcEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformAcEAlphaMul

// @f4 0x142b26140
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformAcInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformAcInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformAcInv()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformAcInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformAcInv

// @f4 0x142b26150
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformAcMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformAcMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformAcMul()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformAcMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformAcMul

// @f4 0x142b26160
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformEAlpha

// @f4 0x142b26170
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformEAlphaInv

// @f4 0x142b26180
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformEAlphaMul

// @f4 0x142b26190
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformInv()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformInv

// @f4 0x142b261a0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformMul()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformMul

// @f4 0x142b261b0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGVertexEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGVertexEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexEAlpha

// @f4 0x142b261c0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGVertexEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGVertexEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexEAlphaInv

// @f4 0x142b261d0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGVertexEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGVertexEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexEAlphaMul

// @f4 0x142b261e0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexEAlphaTexDensity {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexEAlphaTexDensity_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGVertexEAlphaTexDensity_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexEAlphaTexDensity()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGVertexEAlphaTexDensity_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexEAlphaTexDensity_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexEAlphaTexDensity

// @f4 0x142b261f0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGVertexInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexInv()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGVertexInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexInv

// @f4 0x142b26200
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGVertexMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexMul()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGVertexMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexMul

// @f4 0x142b26210
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexTexDensity {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexTexDensity_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGVertexTexDensity_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexTexDensity()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGVertexTexDensity_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexTexDensity_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexTexDensity

// @f4 0x142b26220
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FText {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FText_size;
extern int ShaderDesc_FS_D3D1xFL10X_FText_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FText()
{
	ShaderDesc_FS_D3D1xFL10X_FText_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FText_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FText

// @f4 0x142b26230
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTextInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTextInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTextInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTextInv()
{
	ShaderDesc_FS_D3D1xFL10X_FTextInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTextInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTextInv

// @f4 0x142b26240
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTextMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTextMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTextMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTextMul()
{
	ShaderDesc_FS_D3D1xFL10X_FTextMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTextMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTextMul

// @f4 0x142b26250
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTextTexDensity {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTextTexDensity_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTextTexDensity_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTextTexDensity()
{
	ShaderDesc_FS_D3D1xFL10X_FTextTexDensity_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTextTexDensity_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTextTexDensity

// @f4 0x142b26260
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertex {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertex_size;
extern int ShaderDesc_FS_D3D1xFL10X_FVertex_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertex()
{
	ShaderDesc_FS_D3D1xFL10X_FVertex_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertex_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertex

// @f4 0x142b26270
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxform {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxform_size;
extern int ShaderDesc_FS_D3D1xFL10X_FVertexCxform_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxform()
{
	ShaderDesc_FS_D3D1xFL10X_FVertexCxform_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxform_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxform

// @f4 0x142b26280
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxformAc {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAc_size;
extern int ShaderDesc_FS_D3D1xFL10X_FVertexCxformAc_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxformAc()
{
	ShaderDesc_FS_D3D1xFL10X_FVertexCxformAc_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAc_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxformAc

// @f4 0x142b26290
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxformAcEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FVertexCxformAcEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxformAcEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FVertexCxformAcEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxformAcEAlpha

// @f4 0x142b262a0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxformAcEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FVertexCxformAcEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxformAcEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FVertexCxformAcEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxformAcEAlphaInv

// @f4 0x142b262b0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxformAcEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FVertexCxformAcEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxformAcEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FVertexCxformAcEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxformAcEAlphaMul

// @f4 0x142b262c0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxformAcInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FVertexCxformAcInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxformAcInv()
{
	ShaderDesc_FS_D3D1xFL10X_FVertexCxformAcInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxformAcInv

// @f4 0x142b262d0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxformAcMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FVertexCxformAcMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxformAcMul()
{
	ShaderDesc_FS_D3D1xFL10X_FVertexCxformAcMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxformAcMul

// @f4 0x142b262e0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxformEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FVertexCxformEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxformEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FVertexCxformEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxformEAlpha

// @f4 0x142b262f0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxformEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FVertexCxformEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxformEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FVertexCxformEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxformEAlphaInv

// @f4 0x142b26300
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxformEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FVertexCxformEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxformEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FVertexCxformEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxformEAlphaMul

// @f4 0x142b26310
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxformInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FVertexCxformInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxformInv()
{
	ShaderDesc_FS_D3D1xFL10X_FVertexCxformInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxformInv

// @f4 0x142b26320
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxformMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FVertexCxformMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxformMul()
{
	ShaderDesc_FS_D3D1xFL10X_FVertexCxformMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxformMul

// @f4 0x142b26330
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FVertexEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FVertexEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexEAlpha

// @f4 0x142b26340
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FVertexEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FVertexEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexEAlphaInv

// @f4 0x142b26350
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FVertexEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FVertexEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexEAlphaMul

// @f4 0x142b26360
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FVertexInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexInv()
{
	ShaderDesc_FS_D3D1xFL10X_FVertexInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexInv

// @f4 0x142b26370
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FVertexMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexMul()
{
	ShaderDesc_FS_D3D1xFL10X_FVertexMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexMul

// @f4 0x142b26380
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FYUV {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUV_size;
extern int ShaderDesc_FS_D3D1xFL10X_FYUV_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FYUV()
{
	ShaderDesc_FS_D3D1xFL10X_FYUV_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUV_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FYUV

// @f4 0x142b26390
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FYUVA {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVA_size;
extern int ShaderDesc_FS_D3D1xFL10X_FYUVA_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FYUVA()
{
	ShaderDesc_FS_D3D1xFL10X_FYUVA_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVA_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FYUVA

// @f4 0x142b263a0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FYUVACxform {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxform_size;
extern int ShaderDesc_FS_D3D1xFL10X_FYUVACxform_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FYUVACxform()
{
	ShaderDesc_FS_D3D1xFL10X_FYUVACxform_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxform_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FYUVACxform

// @f4 0x142b263b0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FYUVACxformAc {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAc_size;
extern int ShaderDesc_FS_D3D1xFL10X_FYUVACxformAc_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FYUVACxformAc()
{
	ShaderDesc_FS_D3D1xFL10X_FYUVACxformAc_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAc_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FYUVACxformAc

// @f4 0x142b263c0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FYUVACxformAcEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FYUVACxformAcEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FYUVACxformAcEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FYUVACxformAcEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FYUVACxformAcEAlpha

// @f4 0x142b263d0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FYUVACxformAcEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FYUVACxformAcEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FYUVACxformAcEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FYUVACxformAcEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FYUVACxformAcEAlphaInv

// @f4 0x142b263e0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FYUVACxformAcEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FYUVACxformAcEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FYUVACxformAcEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FYUVACxformAcEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FYUVACxformAcEAlphaMul

// @f4 0x142b263f0
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FYUVACxformAcInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FYUVACxformAcInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FYUVACxformAcInv()
{
	ShaderDesc_FS_D3D1xFL10X_FYUVACxformAcInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FYUVACxformAcInv

// @f4 0x142b26400
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FYUVACxformAcMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FYUVACxformAcMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FYUVACxformAcMul()
{
	ShaderDesc_FS_D3D1xFL10X_FYUVACxformAcMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FYUVACxformAcMul
