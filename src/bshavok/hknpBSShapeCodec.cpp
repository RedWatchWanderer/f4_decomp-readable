// Functions of bshavok/hknpBSShapeCodec in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "types/hknpBSShapeCodec.h"
#include "types/hkRefCountedProperties.h"

// @f4 0x141dd76e0
struct hknpShape;
struct hknpBody;
struct hknpQueryFilterData;
struct Object4;
struct Object5;
struct Object6;

struct hknpShape
{
    uint8_t pad0[0x20];
    hkRefCountedProperties* m_properties; // +0x20
};

struct hknpBody
{
    uint8_t pad0[0x44];
    int m_collisionFilterInfo; // +0x44
};

struct hknpQueryFilterData
{
    uint8_t pad0[0x4];
    int m_collisionFilterInfo; // +0x4
    void* m_userData; // +0x8
};

struct Object4
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    int m18; // +0x18
};

struct Object5
{
    uint8_t pad0[0x10];
    int m10; // +0x10
};

struct Object6
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

Object4* hkRefCountedProperties_accessProperty(void*, int, void*, void*);

void hknpBSShapeCodec_decode(const hknpBSShapeCodec* apArg1, unsigned short apArg2, void* apArg3, hknpBody* apArg4, const hknpShape* apArg5, hknpShape* apArg6, void* apArg7, Object6* apArg8, hknpQueryFilterData* apArg9)
{
    Object4* value2;
    if (apArg6->m_properties == 0)
    {
        value2 = 0;
    }
    else
    {
        Object4* result = (Object4*)(hkRefCountedProperties_accessProperty(apArg6->m_properties, 0xf601, apArg3, apArg4));
        value2 = result;
    }
    if (apArg4 != 0)
    {
        apArg9->m_collisionFilterInfo = apArg4->m_collisionFilterInfo;
    }
    if ((value2 != 0 && value2->m18 > 0) && apArg2 != 0xffff)
    {
        Object5* value4 = (Object5*)((uint8_t*)value2->m10 + (((unsigned __int64)(unsigned int)apArg2) * 3) * 8);
        apArg9->m_userData = (void*)(unsigned __int64)(unsigned int)(*(int*)((uint8_t*)value2->m10 + (((unsigned __int64)(unsigned int)apArg2) * 3) * 8 + 0x14));
        if ((apArg9->m_collisionFilterInfo & 0x7f) != 0x1e)
        {
            return;
        }
        apArg9->m_collisionFilterInfo = value4->m10;
        return;
    }
    if (apArg8 != 0)
    {
        apArg9->m_userData = apArg8->m18;
    }
}
