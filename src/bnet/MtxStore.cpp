// Functions of bnet/MtxStore in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <algorithm>

// @f4 0x1425acbd0
namespace ns_bnet_MtxStore_LanguageStringToEnum {
// src: PC_PDB_2019 0x1425acbd0 (declaration types; members are read and written at byte offsets)

extern uint8_t str_zh_cn[];
extern uint8_t str_zh_tw[];
extern uint8_t bnet_MtxStore_LanguageStringToEnum_data[];
extern uint8_t bnet_MtxStore_LanguageStringToEnum_data_2[];
extern uint8_t bnet_MtxStore_LanguageStringToEnum_data_3[];
extern uint8_t bnet_MtxStore_LanguageStringToEnum_data_4[];
extern uint8_t bnet_MtxStore_LanguageStringToEnum_data_5[];
extern uint8_t bnet_MtxStore_LanguageStringToEnum_data_6[];
extern uint8_t str_es_mx[];
extern uint8_t bnet_MtxStore_LanguageStringToEnum_data_7[];
extern uint8_t bnet_MtxStore_LanguageStringToEnum_data_8[];
extern uint8_t str_pt_br[];
extern uint8_t bnet_MtxStore_LanguageStringToEnum_data_9[];
extern uint8_t bnet_MtxStore_LanguageStringToEnum_data_10[];
extern uint8_t bnet_MtxStore_LanguageStringToEnum_data_11[];
uint64_t bnet_impl_StringUtil_AsciiCaseCompare_char_char(uint64_t, uint8_t*);

uint32_t bnet_MtxStore_LanguageStringToEnum(uint64_t a0)
{
    uint64_t r0;
    uint64_t r1;
    uint64_t r2;
    uint64_t r3;
    uint64_t r4;
    uint64_t r5;
    uint64_t r6;
    uint64_t r7;
    uint64_t r8;
    uint64_t r9;
    uint64_t r10;
    uint64_t r11;
    uint64_t r12;
    uint64_t r13;
    uint64_t r14;
    r0 = bnet_impl_StringUtil_AsciiCaseCompare_char_char(a0, str_zh_cn);
    if (((uint32_t)r0 == 0)) {
        return (uint32_t)(uint64_t)0;
    } else {
        r1 = bnet_impl_StringUtil_AsciiCaseCompare_char_char(a0, str_zh_tw);
        if (((uint32_t)r1 == 0)) {
            return 1;
        } else {
            r2 = bnet_impl_StringUtil_AsciiCaseCompare_char_char(a0, bnet_MtxStore_LanguageStringToEnum_data);
            if (((uint32_t)r2 == 0)) {
                return 2;
            } else {
                r3 = bnet_impl_StringUtil_AsciiCaseCompare_char_char(a0, bnet_MtxStore_LanguageStringToEnum_data_2);
                if (((uint32_t)r3 == 0)) {
                    return 3;
                } else {
                    r4 = bnet_impl_StringUtil_AsciiCaseCompare_char_char(a0, bnet_MtxStore_LanguageStringToEnum_data_3);
                    if (((uint32_t)r4 == 0)) {
                        return 4;
                    } else {
                        r5 = bnet_impl_StringUtil_AsciiCaseCompare_char_char(a0, bnet_MtxStore_LanguageStringToEnum_data_4);
                        if (((uint32_t)r5 == 0)) {
                            return 5;
                        } else {
                            r6 = bnet_impl_StringUtil_AsciiCaseCompare_char_char(a0, bnet_MtxStore_LanguageStringToEnum_data_5);
                            if (((uint32_t)r6 == 0)) {
                                return 6;
                            } else {
                                r7 = bnet_impl_StringUtil_AsciiCaseCompare_char_char(a0, bnet_MtxStore_LanguageStringToEnum_data_6);
                                if (((uint32_t)r7 == 0)) {
                                    return 7;
                                } else {
                                    r8 = bnet_impl_StringUtil_AsciiCaseCompare_char_char(a0, str_es_mx);
                                    if (((uint32_t)r8 == 0)) {
                                        return 8;
                                    } else {
                                        r9 = bnet_impl_StringUtil_AsciiCaseCompare_char_char(a0, bnet_MtxStore_LanguageStringToEnum_data_7);
                                        if (((uint32_t)r9 == 0)) {
                                            return 9;
                                        } else {
                                            r10 = bnet_impl_StringUtil_AsciiCaseCompare_char_char(a0, bnet_MtxStore_LanguageStringToEnum_data_8);
                                            if (((uint32_t)r10 == 0)) {
                                                return 0xa;
                                            } else {
                                                r11 = bnet_impl_StringUtil_AsciiCaseCompare_char_char(a0, str_pt_br);
                                                if (((uint32_t)r11 == 0)) {
                                                    return 0xb;
                                                } else {
                                                    r12 = bnet_impl_StringUtil_AsciiCaseCompare_char_char(a0, bnet_MtxStore_LanguageStringToEnum_data_9);
                                                    if (((uint32_t)r12 == 0)) {
                                                        return 0xc;
                                                    } else {
                                                        r13 = bnet_impl_StringUtil_AsciiCaseCompare_char_char(a0, bnet_MtxStore_LanguageStringToEnum_data_10);
                                                        if (((uint32_t)r13 == 0)) {
                                                            return 0xd;
                                                        } else {
                                                            r14 = bnet_impl_StringUtil_AsciiCaseCompare_char_char(a0, bnet_MtxStore_LanguageStringToEnum_data_11);
                                                            return ((uint32_t)((uint32_t)r14 != 0) + 0xe);
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_bnet_MtxStore_LanguageStringToEnum
