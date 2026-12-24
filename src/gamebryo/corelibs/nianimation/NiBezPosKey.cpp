// Functions of gamebryo/corelibs/nianimation/NiBezPosKey in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <stdint.h>

// @f4 0x141c4b570
namespace ns_NiBezPosKey_RegisterLoader {
typedef void (*ObjectCallback)();
void NiBezPosKey_CreateFromStream();
void NiBezPosKey_SaveToStream();
void NiBezPosKey_Copy_address();
void NiBezPosKey_CreateArray();
void NiBezPosKey_DeleteArray();
void NiBezPosKey_ComputeMaxCurvature();
void NiBezPosKey_Interpolate();
void NiBezPosKey_InterpolateD1();
void NiBezPosKey_InterpolateD2();
void NiBezPosKey_Equal();
void NiBezPosKey_FillDerivedVals();
void NiBezPosKey_Insert();

extern bool bRegistered_NiBezPosKey;
extern uint8_t NiAnimationKey_ms_keysizes_8;
extern ObjectCallback NiAnimationKey_ms_loaders_8;
extern ObjectCallback NiAnimationKey_ms_saves_8;
extern ObjectCallback NiAnimationKey_ms_copies_8;
extern ObjectCallback NiAnimationKey_ms_arrays_8;
extern ObjectCallback NiAnimationKey_ms_deletes_8;
extern ObjectCallback NiAnimationKey_ms_curves_8;
extern ObjectCallback NiAnimationKey_ms_interps_8;
extern ObjectCallback NiAnimationKey_ms_interpd1s_8;
extern ObjectCallback NiAnimationKey_ms_interpd2s_8;
extern ObjectCallback NiAnimationKey_ms_equals_8;
extern ObjectCallback NiAnimationKey_ms_fillderived_8;
extern ObjectCallback NiAnimationKey_ms_inserts_8;

int NiBezPosKey_RegisterLoader()
{
    if (bRegistered_NiBezPosKey)
        return 0;

    bRegistered_NiBezPosKey = true;
    NiAnimationKey_ms_keysizes_8 = 0x40;
    NiAnimationKey_ms_loaders_8 = NiBezPosKey_CreateFromStream;
    NiAnimationKey_ms_saves_8 = NiBezPosKey_SaveToStream;
    NiAnimationKey_ms_copies_8 = NiBezPosKey_Copy_address;
    NiAnimationKey_ms_arrays_8 = NiBezPosKey_CreateArray;
    NiAnimationKey_ms_deletes_8 = NiBezPosKey_DeleteArray;
    NiAnimationKey_ms_curves_8 = NiBezPosKey_ComputeMaxCurvature;
    NiAnimationKey_ms_interps_8 = NiBezPosKey_Interpolate;
    NiAnimationKey_ms_interpd1s_8 = NiBezPosKey_InterpolateD1;
    NiAnimationKey_ms_interpd2s_8 = NiBezPosKey_InterpolateD2;
    NiAnimationKey_ms_equals_8 = NiBezPosKey_Equal;
    NiAnimationKey_ms_fillderived_8 = NiBezPosKey_FillDerivedVals;
    NiAnimationKey_ms_inserts_8 = NiBezPosKey_Insert;
    return 1;
}
}   // namespace ns_NiBezPosKey_RegisterLoader

// @f4 0x141c4b640
namespace ns_NiBezPosKey_RegisterSupportedFunctions {
extern void* NiAnimationKey_ms_curves[];
extern void* NiAnimationKey_ms_interps[];
extern char NiBezPosKey_Interpolate[];
extern void* NiAnimationKey_ms_interpd1s[];
extern void* NiAnimationKey_ms_interpd2s[];
extern void* NiAnimationKey_ms_equals[];
extern void* NiAnimationKey_ms_fillderived[];
extern void* NiAnimationKey_ms_inserts[];
void NiBezPosKey_ComputeMaxCurvature();
void NiBezPosKey_InterpolateD1();
void NiBezPosKey_InterpolateD2();
void NiBezPosKey_Equal();
void NiBezPosKey_FillDerivedVals();
void NiBezPosKey_Insert();

void NiBezPosKey_RegisterSupportedFunctions(unsigned int auiArg0, unsigned int auiArg1)
{
	NiAnimationKey_ms_curves[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = (void*)NiBezPosKey_ComputeMaxCurvature;
	NiAnimationKey_ms_interps[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = NiBezPosKey_Interpolate;
	NiAnimationKey_ms_interpd1s[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = (void*)NiBezPosKey_InterpolateD1;
	NiAnimationKey_ms_interpd2s[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = (void*)NiBezPosKey_InterpolateD2;
	NiAnimationKey_ms_equals[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = (void*)NiBezPosKey_Equal;
	NiAnimationKey_ms_fillderived[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = (void*)NiBezPosKey_FillDerivedVals;
	NiAnimationKey_ms_inserts[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = (void*)NiBezPosKey_Insert;
}
}   // namespace ns_NiBezPosKey_RegisterSupportedFunctions

// @f4 0x141c4b7d0
namespace ns_NiBezPosKey_LoadBinary {
struct Object;

struct Member10_Object
{
	char data[0xc];
};

struct Member1c_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
	Member1c_Object k1c;
};

void NiPosKey_LoadBinary();
void NiPoint3_LoadBinary(void*, unsigned __int64);

void NiBezPosKey_LoadBinary(Object* apThis, unsigned __int64 auiArg1)
{
	NiPosKey_LoadBinary();
	NiPoint3_LoadBinary(&apThis->k10, auiArg1);
	NiPoint3_LoadBinary(&apThis->k1c, auiArg1);
}
}   // namespace ns_NiBezPosKey_LoadBinary

// @f4 0x141c4b810
namespace ns_NiBezPosKey_SaveToStream {
class NiStream;

// One 0x40-byte record of the streamed array; only the fields this function touches.
struct StreamedRecord {
    uint8_t header[0x10];
    NiPoint3 first;
    NiPoint3 second;
    uint8_t tail[0x18];
};

void NiPosKey_SaveBinary(NiStream* stream, StreamedRecord* record);
void NiPoint3_SaveBinary(NiPoint3* point, NiStream* stream);

// src: reasoned name (streams each record's header and two points through the NiStream)
void StreamRecordArray(NiStream* stream, StreamedRecord* records, uint32_t count)
{
    for (uint32_t i = 0; i < count; ++i) {
        NiPosKey_SaveBinary(stream, &records[i]);
        NiPoint3_SaveBinary(&records[i].first, stream);
        NiPoint3_SaveBinary(&records[i].second, stream);
    }
}
}   // namespace ns_NiBezPosKey_SaveToStream

// @f4 0x141c4b880
namespace ns_NiBezPosKey_SaveBinary {
struct Arg1;

struct Member10_Arg1
{
	char data[0xc];
};

struct Member1c_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x10];
	Member10_Arg1 k10;
	Member1c_Arg1 k1c;
};

void NiPosKey_SaveBinary();
void NiPoint3_SaveBinary(void*, unsigned __int64);

void NiBezPosKey_SaveBinary(unsigned __int64 auiArg0, Arg1* apArg1)
{
	NiPosKey_SaveBinary();
	NiPoint3_SaveBinary(&apArg1->k10, auiArg0);
	NiPoint3_SaveBinary(&apArg1->k1c, auiArg0);
}
}   // namespace ns_NiBezPosKey_SaveBinary

// @f4 0x141c4b8c0
namespace ns_NiBezPosKey_Copy {
class NiAnimationKey;
struct BezierPositionKeyData
{
    BezierPositionKeyData& operator=(const BezierPositionKeyData& other)
    {
        time = other.time;
        positionX = other.positionX;
        positionY = other.positionY;
        positionZ = other.positionZ;
        inTangentX = other.inTangentX;
        inTangentY = other.inTangentY;
        inTangentZ = other.inTangentZ;
        firstCoefficientX = other.firstCoefficientX;
        firstCoefficientY = other.firstCoefficientY;
        firstCoefficientZ = other.firstCoefficientZ;
        secondCoefficientX = other.secondCoefficientX;
        secondCoefficientY = other.secondCoefficientY;
        secondCoefficientZ = other.secondCoefficientZ;
        thirdCoefficientX = other.thirdCoefficientX;
        thirdCoefficientY = other.thirdCoefficientY;
        thirdCoefficientZ = other.thirdCoefficientZ;
        return *this;
    }

    float time;     // 0x00
    float positionX;     // 0x04
    float positionY;     // 0x08
    float positionZ;     // 0x0c
    float inTangentX;     // 0x10
    float inTangentY;     // 0x14
    float inTangentZ;     // 0x18
    float firstCoefficientX;     // 0x1c
    float firstCoefficientY;     // 0x20
    float firstCoefficientZ;     // 0x24
    float secondCoefficientX;     // 0x28
    float secondCoefficientY;     // 0x2c
    float secondCoefficientZ;     // 0x30
    float thirdCoefficientX;     // 0x34
    float thirdCoefficientY;     // 0x38
    float thirdCoefficientZ;     // 0x3c
};

// Copy function in the table of the animation keys: assigns one cubic position key to another.
void NiBezPosKey_Copy(NiAnimationKey* target, const NiAnimationKey* source)
{
    *reinterpret_cast<BezierPositionKeyData*>(target) = *reinterpret_cast<const BezierPositionKeyData*>(source);
}
}   // namespace ns_NiBezPosKey_Copy

// @f4 0x141c4b9d0
namespace ns_NiBezPosKey_DeleteArray {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void NiBezPosKey_DeleteArray(void* apArg1)
{
    if (apArg1 != 0)
    {
        void* rbx = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) - 4);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, rbx, 0);
    }
}
}   // namespace ns_NiBezPosKey_DeleteArray

// @f4 0x141c4c140
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NiBezPosKey_Interpolate {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class NiAnimationKey
{
protected:
    float time;         // 0x00
};
class NiPosKey : public NiAnimationKey
{
protected:
    NiPoint3 position;  // 0x04
};
class NiBezPosKey : public NiPosKey
{
protected:
    NiPoint3 inTangent;         // 0x10
    NiPoint3 firstCoefficient;  // 0x1c
    NiPoint3 secondCoefficient; // 0x28
    NiPoint3 thirdCoefficient;  // 0x34
    static void Interpolate(float fraction, const NiAnimationKey* startKey, const NiAnimationKey* endKey, void* result);
};

// src: TABLE (Interpolate slot of the interpolation table of the animation keys; the other functions of the class are in the same row)
void NiBezPosKey::Interpolate(float fraction, const NiAnimationKey* startKey, const NiAnimationKey* /*endKey*/, void* result)
{
    const NiBezPosKey& start = *static_cast<const NiBezPosKey*>(startKey);
    *static_cast<NiPoint3*>(result) = ((start.thirdCoefficient * fraction + start.secondCoefficient) * fraction + start.firstCoefficient) * fraction + start.position;
}
}   // namespace ns_NiBezPosKey_Interpolate
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141c4c1c0
namespace ns_NiBezPosKey_InterpolateD1 {
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3 operator+(const NiPoint3& pt) const { return NiPoint3(x + pt.x, y + pt.y, z + pt.z); }
    NiPoint3 operator*(float fScalar) const { return NiPoint3(fScalar * x, fScalar * y, fScalar * z); }
    NiPoint3& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }
    float x, y, z;
};

class NiAnimationKey {
public:
    float m_fTime;
};

class NiPosKey : public NiAnimationKey {
public:
    NiPoint3 m_Pos;
};

class NiBezPosKey : public NiPosKey {
public:
    static void InterpolateD1(float fTime, const NiAnimationKey* pKey0, const NiAnimationKey*, void* pResult);
    NiPoint3 m_InTan;
    NiPoint3 m_OutTan;
    NiPoint3 m_A;
    NiPoint3 m_B;
};

// src: PC_PDB_2019 0x141c4c1c0
void NiBezPosKey::InterpolateD1(float fTime, const NiAnimationKey* pKey0, const NiAnimationKey*, void* pResult)
{
    NiBezPosKey* pBez0 = (NiBezPosKey*)pKey0;
    *(NiPoint3*)pResult = (pBez0->m_A * 2.0f + pBez0->m_B * (3.0f * fTime)) * fTime + pBez0->m_OutTan;
}
}   // namespace ns_NiBezPosKey_InterpolateD1

// @f4 0x141c4c260
namespace ns_NiBezPosKey_InterpolateD2 {
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3 operator+(const NiPoint3& pt) const { return NiPoint3(x + pt.x, y + pt.y, z + pt.z); }
    NiPoint3 operator*(float fScalar) const { return NiPoint3(fScalar * x, fScalar * y, fScalar * z); }
    NiPoint3& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }
    float x, y, z;
};

class NiAnimationKey {
public:
    float m_fTime;
};

class NiPosKey : public NiAnimationKey {
public:
    NiPoint3 m_Pos;
};

class NiBezPosKey : public NiPosKey {
public:
    static void InterpolateD2(float fTime, const NiAnimationKey* pKey0, const NiAnimationKey*, void* pResult);
    NiPoint3 m_InTan;
    NiPoint3 m_OutTan;
    NiPoint3 m_A;
    NiPoint3 m_B;
};

// src: PC_PDB_2019 0x141c4c260
void NiBezPosKey::InterpolateD2(float fTime, const NiAnimationKey* pKey0, const NiAnimationKey*, void* pResult)
{
    NiBezPosKey* pBez0 = (NiBezPosKey*)pKey0;
    *(NiPoint3*)pResult = pBez0->m_A * 2.0f + pBez0->m_B * (6.0f * fTime);
}
}   // namespace ns_NiBezPosKey_InterpolateD2

// @f4 0x141c4c370
namespace ns_NiBezPosKey_FillDerivedVals {
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3 operator+(const NiPoint3& pt) const { return NiPoint3(x + pt.x, y + pt.y, z + pt.z); }
    NiPoint3 operator-(const NiPoint3& pt) const { return NiPoint3(x - pt.x, y - pt.y, z - pt.z); }
    NiPoint3 operator*(float fScalar) const { return NiPoint3(fScalar * x, fScalar * y, fScalar * z); }
    NiPoint3& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }
    float x, y, z;
};

class NiAnimationKey {
public:
    float m_fTime;
};

class NiPosKey : public NiAnimationKey {
public:
    NiPoint3 m_Pos;
};

class NiBezPosKey : public NiPosKey {
public:
protected:
    static void FillDerivedVals(NiAnimationKey* pkKeys, unsigned int uiNumKeys, unsigned char ucSize);
public:
    NiPoint3 m_InTan;
    NiPoint3 m_OutTan;
    NiPoint3 m_A;
    NiPoint3 m_B;
};

// src: PC_PDB_2019 0x141c4c370
void NiBezPosKey::FillDerivedVals(NiAnimationKey* pkKeys, unsigned int uiNumKeys, unsigned char)
{
    NiBezPosKey* pkBezKeys = (NiBezPosKey*)pkKeys;
    for (unsigned int i = 0; i < uiNumKeys - 1; i++) {
        NiBezPosKey* pkBez0 = &pkBezKeys[i];
        NiBezPosKey* pkBez1 = &pkBezKeys[i + 1];
        pkBez0->m_A = (pkBez1->m_Pos - pkBez0->m_Pos) * 3.0f - (pkBez0->m_OutTan * 2.0f + pkBez1->m_InTan);
        pkBez0->m_B = pkBez0->m_OutTan + pkBez1->m_InTan - (pkBez1->m_Pos - pkBez0->m_Pos) * 2.0f;
    }
}
}   // namespace ns_NiBezPosKey_FillDerivedVals

// @f4 0x141c4c4a0
namespace ns_NiBezPosKeyautoloader_ctor {
extern int NiBezPosKeyautoloaderresult;
int NiBezPosKey_RegisterLoader(void*);

void* NiBezPosKeyautoloader_ctor(void* apArg1)
{
    NiBezPosKeyautoloaderresult = NiBezPosKey_RegisterLoader(apArg1);
    return apArg1;
}
}   // namespace ns_NiBezPosKeyautoloader_ctor

// @f4 0x141c4c4f0
namespace ns_NiBezPosKey_vector_deleting_dtor {
struct HeapManager;
extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(HeapManager* manager, int* initState);
void MemoryManager_Deallocate(HeapManager* manager, void* block, bool aligned);

struct HeapObject
{
    int unk00;

    void* NiBezPosKey_vector_deleting_dtor(unsigned int flags);
};

// Frees the object (or the array block that starts 4 bytes before it) on the game heap and returns the block.
void* HeapObject::NiBezPosKey_vector_deleting_dtor(unsigned int flags)
{
    if (flags & 2)
    {
        void* block = reinterpret_cast<char*>(this) - 4;
        if (flags & 1)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
        }
        return block;
    }
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_NiBezPosKey_vector_deleting_dtor

// @f4 0x142af1f40
namespace ns_init_theNiBezPosKeyautoloader {
extern uint32_t NiBezPosKeyautoloaderresult;
uint32_t NiBezPosKey_RegisterLoader();

void init_theNiBezPosKeyautoloader()
{
    NiBezPosKeyautoloaderresult = NiBezPosKey_RegisterLoader();
}
}   // namespace ns_init_theNiBezPosKeyautoloader
