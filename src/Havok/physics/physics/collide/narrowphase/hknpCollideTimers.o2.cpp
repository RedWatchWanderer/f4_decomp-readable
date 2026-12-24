// Functions of Havok/physics/physics/collide/narrowphase/hknpCollideTimers in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x1419d2140
namespace ns_hknpCompositeCompositeTimers_exportTimers {
struct Object;
struct Object2;
struct Object3;

struct Object3
{
    const char* m0;
    uint64_t m8;
    uint64_t m10;
};

struct Object
{
    uint8_t pad0[0x8];
    void* m8;
    int m10;
    uint8_t pad14[0xc];
    void* m20;
    void* m28;
    Object3 m30;
    Object3 m48;
    int m60;
    uint8_t pad64[0x4];
    Object3 m68;
    int m80;
    int m84;
    unsigned char m88;
    uint8_t pad89[0xff];
    Object3 m188;
    int m1a0;
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8;
    uint8_t pad10[0x8];
    Object3* m18;
};

extern const char string_1640[];
void hknpCvxCompositeKeysTimers_exportTimers(void*, void*);

void hknpCompositeCompositeTimers_exportTimers(Object* apArg1, Object2* apArg2)
{
    if (apArg1->m10 != 0)
    {
        Object3* value = apArg2->m8;
        Object3* value3 = apArg2->m18;
        if ((void*)value < (void*)value3)
        {
            apArg2->m8->m0 = "YtCompositeVsComposite";
            apArg2->m8 = (Object3*)((uint8_t*)value + 8);
        }
        if ((void*)apArg2->m8 < (void*)value3)
        {
            Object3* value4 = apArg2->m8;
            apArg2->m8->m0 = "YtCheckAndQueryAabb";
            apArg2->m8 = (Object3*)((uint8_t*)value4 + 8);
        }
        if ((void*)apArg2->m8 < (void*)value3)
        {
            Object3* value5 = apArg2->m8;
            apArg2->m8->m0 = "YtQueryAabb";
            apArg2->m8 = (Object3*)((uint8_t*)value5 + 8);
        }
        if (apArg1->m60 != 0 && (void*)apArg2->m8 < (void*)value3)
        {
            Object3* value6 = apArg2->m8;
            apArg2->m8->m0 = "MinumHits";
            float value7 = (float)((__int64)((unsigned int)apArg1->m60));
            apArg2->m8 = (Object3*)&value6->m10;
            *(float*)&value6->m8 = value7;
        }
        if (*(int*)&apArg1->m48.m10 != 0)
        {
            if ((void*)apArg2->m8 < (void*)value3)
            {
                Object3* value8 = apArg2->m8;
                apArg2->m8->m0 = "Ytsort";
                apArg2->m8 = (Object3*)((uint8_t*)value8 + 8);
            }
            if ((void*)apArg2->m8 < (void*)value3)
            {
                Object3* value9 = apArg2->m8;
                *value9 = apArg1->m48;
                value9->m0 = string_1640;
                apArg2->m8 = value9 + 1;
            }
        }
        if ((void*)apArg2->m8 < (void*)value3)
        {
            Object3* value10 = apArg2->m8;
            *value10 = apArg1->m30;
            value10->m0 = string_1640;
            apArg2->m8 = value10 + 1;
        }
        if ((void*)apArg2->m8 < (void*)value3)
        {
            Object3* value11 = apArg2->m8;
            (*(void**)&value11->m8) = apArg1->m20;
            value11->m10 = (uint64_t)apArg1->m28;
            (&value11->m0)[0] = string_1640;
            apArg2->m8 = (Object3*)((uint8_t*)value11 + 0x18);
        }
        if (*(int*)&apArg1->m188.m10 != 0)
        {
            if ((void*)apArg2->m8 < (void*)value3)
            {
                Object3* value12 = apArg2->m8;
                apArg2->m8->m0 = "YtreuseContactCache";
                apArg2->m8 = (Object3*)((uint8_t*)value12 + 8);
            }
            if (apArg1->m1a0 != 0 && (void*)apArg2->m8 < (void*)value3)
            {
                Object3* value13 = apArg2->m8;
                apArg2->m8->m0 = "MicompositeNumCachesReused";
                float value14 = (float)((__int64)((unsigned int)apArg1->m1a0));
                apArg2->m8 = (Object3*)&value13->m10;
                *(float*)&value13->m8 = value14;
            }
            if ((void*)apArg2->m8 < (void*)value3)
            {
                Object3* value15 = apArg2->m8;
                *value15 = apArg1->m188;
                value15->m0 = string_1640;
                apArg2->m8 = value15 + 1;
            }
        }
        if ((void*)apArg2->m8 < (void*)value3)
        {
            Object3* value16 = apArg2->m8;
            apArg2->m8->m0 = "YtcheckContactCache";
            apArg2->m8 = (Object3*)((uint8_t*)value16 + 8);
        }
        if (apArg1->m80 != 0 && (void*)apArg2->m8 < (void*)value3)
        {
            Object3* value17 = apArg2->m8;
            apArg2->m8->m0 = "MimaxRotationExceeded";
            float value18 = (float)((__int64)((unsigned int)apArg1->m80));
            apArg2->m8 = (Object3*)&value17->m10;
            *(float*)&value17->m8 = value18;
        }
        if (apArg1->m84 != 0 && (void*)apArg2->m8 < (void*)value3)
        {
            Object3* value19 = apArg2->m8;
            apArg2->m8->m0 = "MimaxPositionExceeded";
            float value20 = (float)((__int64)((unsigned int)apArg1->m84));
            apArg2->m8 = (Object3*)&value19->m10;
            *(float*)&value19->m8 = value20;
        }
        if ((void*)apArg2->m8 < (void*)value3)
        {
            Object3* value21 = apArg2->m8;
            *value21 = apArg1->m68;
            value21->m0 = string_1640;
            apArg2->m8 = value21 + 1;
        }
        hknpCvxCompositeKeysTimers_exportTimers(&apArg1->m88, apArg2);
        if ((void*)apArg2->m8 < (void*)apArg2->m18)
        {
            Object3* value23 = apArg2->m8;
            (*(void**)&value23->m8) = apArg1->m8;
            value23->m10 = (uint64_t)(*(void**)&apArg1->m10);
            (&value23->m0)[0] = string_1640;
            apArg2->m8 = (Object3*)((uint8_t*)value23 + 0x18);
        }
    }
}
}   // namespace ns_hknpCompositeCompositeTimers_exportTimers

// @f4 0x1419d2420
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpCollideTimers_clear {
#define g_vectorfConstants g_vectorfConstants_2
#undef g_vectorfConstants

class hkMonitorStream;

struct hknpCvxCvxDetectorTimers {
    void exportTimers(hkMonitorStream* stream);
    hkUint32 m_timerWords[42];
};

struct hknpSdfDetectorTimers {
    void exportTimers(hkMonitorStream* stream);
    hkUint32 m_timerWords[12];
};

struct hknpCvxCompositeTimers {
    void exportTimers(hkMonitorStream* stream);
    hkUint32 m_timerWords[100];
};

struct hknpCompositeCompositeTimers {
    void exportTimers(hkMonitorStream* stream);
    hkUint32 m_timerWords[106];
};

class __declspec(align(16)) hknpCollideTimers {
public:
    void clear(bool enabled);

private:
    hknpCvxCvxDetectorTimers m_cvxCvx;
    hknpSdfDetectorTimers m_sdf;
    hknpCvxCompositeTimers m_cvxComposite;
    hknpCompositeCompositeTimers m_compositeComposite;
    bool m_enabled;
};

// src: PC_PDB_2019 0x1419d2420
void hknpCollideTimers::clear(bool enabled)
{
    if (enabled)
        hkString::memClear16(this, sizeof(*this) / 16);
    else
        hkString::memSet4(this, 1, sizeof(*this) / sizeof(hkUint32));
    m_enabled = enabled;
}
}   // namespace ns_hknpCollideTimers_clear
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1419d24c0
namespace ns_hknpCollideTimers_exportTimers {
struct Object;

struct Object
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
    uint8_t pada9[0x2f];
    unsigned char md8; // +0xd8
    uint8_t padd9[0x18f];
    unsigned char m268; // +0x268
    uint8_t pad269[0x1a7];
    unsigned char m410; // +0x410
};

void hknpCvxCvxDetectorTimers_exportTimers(Object*, void*);
void hknpSdfDetectorTimers_exportTimers(void*, void*);
void hknpCvxCompositeTimers_exportTimers(void*, void*);
void hknpCompositeCompositeTimers_exportTimers(void*, void*);

void hknpCollideTimers_exportTimers(Object* apArg1, void* apArg2)
{
    if (apArg1->m410 != 0)
    {
        hknpCvxCvxDetectorTimers_exportTimers(apArg1, apArg2);
        hknpSdfDetectorTimers_exportTimers(&apArg1->ma8, apArg2);
        hknpCvxCompositeTimers_exportTimers(&apArg1->md8, apArg2);
        hknpCompositeCompositeTimers_exportTimers(&apArg1->m268, apArg2);
    }
}
}   // namespace ns_hknpCollideTimers_exportTimers
