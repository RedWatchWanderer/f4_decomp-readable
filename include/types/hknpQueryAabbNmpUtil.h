// hknpQueryAabbNmpUtil: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkAabb;

class hknpQueryAabbNmpUtil
{
public:
    static void resetNmp(hkAabb *);
    static bool checkNmpStillValid(unsigned char *);
    static bool checkNmpStillValid(const hkAabb &, const hkAabb &, unsigned char *);
    static unsigned int checkOverlapWithNmp(const hkAabb &, const hkAabb &, hkAabb *);
    static void clearNmp(hkAabb *);
};   // 0x1
