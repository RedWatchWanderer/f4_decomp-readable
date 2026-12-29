// hkaSignedQuaternion: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkQuaternionf;

class hkaSignedQuaternion
{
public:
    static void packSignedQuaternion16(const hkQuaternionf *, unsigned char *);
    static void packSignedQuaternion24(const hkQuaternionf *, unsigned char *);
    static void packSignedQuaternion32(const hkQuaternionf *, unsigned char *);
    static void packSignedQuaternion40(const hkQuaternionf *, unsigned char *);
    static void packSignedQuaternion48(const hkQuaternionf *, unsigned char *);
    static void unpackSignedQuaternion16(const unsigned char *, hkQuaternionf *);
    static void unpackSignedQuaternion24(const unsigned char *, hkQuaternionf *);
    static void unpackSignedQuaternion32(const unsigned char *, hkQuaternionf *);
    static void unpackSignedQuaternion40(const unsigned char *, hkQuaternionf *);
    static void unpackSignedQuaternion48(const unsigned char *, hkQuaternionf *);
    static void unpackSignedQuaternion128(const unsigned char *, hkQuaternionf *);
    static float getApproximateAccuracySignedQuaternion24();
    static float getApproximateAccuracySignedQuaternion40();
};   // 0x1
