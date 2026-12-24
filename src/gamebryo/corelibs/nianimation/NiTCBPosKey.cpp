// Functions of gamebryo/corelibs/nianimation/NiTCBPosKey in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <new>

// @f4 0x141c52d50
namespace ns_NiTCBPosKey_RegisterLoader {
typedef void (*Handler)();

extern char bRegistered_NiTCBPosKey;
extern char NiAnimationKey_ms_keysizes_9;
extern Handler NiAnimationKey_ms_loaders_9;
extern Handler NiAnimationKey_ms_saves_9;
extern Handler NiAnimationKey_ms_copies_9;
extern Handler NiAnimationKey_ms_arrays_9;
extern Handler NiAnimationKey_ms_deletes_9;
extern Handler NiAnimationKey_ms_curves_9;
extern Handler NiAnimationKey_ms_interps_9;
extern Handler NiAnimationKey_ms_interpd1s_9;
extern Handler NiAnimationKey_ms_interpd2s_9;
extern Handler NiAnimationKey_ms_equals_9;
extern Handler NiAnimationKey_ms_fillderived_9;
extern Handler NiAnimationKey_ms_inserts_9;

void NiTCBPosKey_CreateFromStream();
void NiTCBPosKey_SaveToStream();
void NiTCBPosKey_Copy();
void NiTCBPosKey_CreateArray();
void NiTCBPosKey_DeleteArray();
void NiTCBPosKey_ComputeMaxCurvature();
void NiTCBPosKey_Interpolate();
void NiTCBPosKey_InterpolateD1();
void NiTCBPosKey_InterpolateD2();
void NiTCBPosKey_Equal();
void NiTCBPosKey_FillDerivedVals();
void NiTCBPosKey_Insert();

int NiTCBPosKey_RegisterLoader()
{
    if (bRegistered_NiTCBPosKey) {
        return 0;
    }
    bRegistered_NiTCBPosKey = 1;
    NiAnimationKey_ms_keysizes_9 = 0x4c;
    NiAnimationKey_ms_loaders_9 = NiTCBPosKey_CreateFromStream;
    NiAnimationKey_ms_saves_9 = NiTCBPosKey_SaveToStream;
    NiAnimationKey_ms_copies_9 = NiTCBPosKey_Copy;
    NiAnimationKey_ms_arrays_9 = NiTCBPosKey_CreateArray;
    NiAnimationKey_ms_deletes_9 = NiTCBPosKey_DeleteArray;
    NiAnimationKey_ms_curves_9 = NiTCBPosKey_ComputeMaxCurvature;
    NiAnimationKey_ms_interps_9 = NiTCBPosKey_Interpolate;
    NiAnimationKey_ms_interpd1s_9 = NiTCBPosKey_InterpolateD1;
    NiAnimationKey_ms_interpd2s_9 = NiTCBPosKey_InterpolateD2;
    NiAnimationKey_ms_equals_9 = NiTCBPosKey_Equal;
    NiAnimationKey_ms_fillderived_9 = NiTCBPosKey_FillDerivedVals;
    NiAnimationKey_ms_inserts_9 = NiTCBPosKey_Insert;
    return 1;
}
}   // namespace ns_NiTCBPosKey_RegisterLoader

// @f4 0x141c52e20
namespace ns_NiTCBPosKey_RegisterSupportedFunctions {
extern void* NiAnimationKey_ms_curves[];
extern void* NiAnimationKey_ms_interps[];
extern char NiTCBPosKey_Interpolate[];
extern void* NiAnimationKey_ms_interpd1s[];
extern void* NiAnimationKey_ms_interpd2s[];
extern void* NiAnimationKey_ms_equals[];
extern void* NiAnimationKey_ms_fillderived[];
extern void* NiAnimationKey_ms_inserts[];
void NiTCBPosKey_ComputeMaxCurvature();
void NiTCBPosKey_InterpolateD1();
void NiTCBPosKey_InterpolateD2();
void NiTCBPosKey_Equal();
void NiTCBPosKey_FillDerivedVals();
void NiTCBPosKey_Insert();

void NiTCBPosKey_RegisterSupportedFunctions(unsigned int auiArg0, unsigned int auiArg1)
{
	NiAnimationKey_ms_curves[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = (void*)NiTCBPosKey_ComputeMaxCurvature;
	NiAnimationKey_ms_interps[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = NiTCBPosKey_Interpolate;
	NiAnimationKey_ms_interpd1s[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = (void*)NiTCBPosKey_InterpolateD1;
	NiAnimationKey_ms_interpd2s[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = (void*)NiTCBPosKey_InterpolateD2;
	NiAnimationKey_ms_equals[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = (void*)NiTCBPosKey_Equal;
	NiAnimationKey_ms_fillderived[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = (void*)NiTCBPosKey_FillDerivedVals;
	NiAnimationKey_ms_inserts[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = (void*)NiTCBPosKey_Insert;
}
}   // namespace ns_NiTCBPosKey_RegisterSupportedFunctions

// @f4 0x141c53000
namespace ns_NiTCBPosKey_LoadBinary {
struct BinaryStream {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual __int64 Read(void* dst, unsigned __int64 size);
    __int64 position;
};
inline void ReadValue(BinaryStream* s, void* dst) { s->position += s->Read(dst, 4); }
struct NiStream { char pad[0x398]; BinaryStream* input; };
struct Obj {
    char pad[0x10]; float a; float b; float c;
    void NiPosKey_LoadBinary(NiStream*);
    void NiTCBPosKey_LoadBinary(NiStream* stream);
};
void Obj::NiTCBPosKey_LoadBinary(NiStream* stream) {
    NiPosKey_LoadBinary(stream);
    ReadValue(stream->input, &a);
    ReadValue(stream->input, &b);
    ReadValue(stream->input, &c);
}
}   // namespace ns_NiTCBPosKey_LoadBinary

// @f4 0x141c53090
namespace ns_NiTCBPosKey_SaveToStream {
class Stream {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual uint64_t Read(void* destination, uint32_t size);

    uint64_t position;
};

struct Loader {
    uint8_t unk00[0x3a0];
    Stream* stream;
};

struct Record {
    uint8_t unk00[0x10];
    uint32_t first;
    uint32_t second;
    uint32_t third;
    uint8_t unk1c[0x30];
};

void NiPosKey_SaveBinary(Loader* loader, Record* record);

void NiTCBPosKey_SaveToStream(Loader* loader, Record* records, uint32_t count)
{
    for (uint32_t i = 0; i < count; i++)
    {
        Record* record = &records[i];
        NiPosKey_SaveBinary(loader, record);
        Stream* stream = loader->stream;
        stream->position += stream->Read(&record->first, 4);
        stream = loader->stream;
        stream->position += stream->Read(&record->second, 4);
        stream = loader->stream;
        stream->position += stream->Read(&record->third, 4);
    }
}
}   // namespace ns_NiTCBPosKey_SaveToStream

// @f4 0x141c53150
namespace ns_NiTCBPosKey_SaveBinary {
uint64_t NiPosKey_SaveBinary();
class DispatchInterface_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_4f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_6d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t NiTCBPosKey_SaveBinary(uint64_t arg1, uint64_t arg2)
{
    NiPosKey_SaveBinary();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x3a0);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface_31*>(value2)->Invoke(arg2 + 0x10, 4);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x3a0);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface_4f*>(value6)->Invoke(arg2 + 0x14, 4);
    *reinterpret_cast<uint64_t*>(value6 + 0x8) = (*reinterpret_cast<const uint64_t*>(value6 + 0x8) + callResult3);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg1 + 0x3a0);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface_6d*>(value10)->Invoke(arg2 + 0x18, 4);
    *reinterpret_cast<uint64_t*>(value10 + 0x8) = (*reinterpret_cast<const uint64_t*>(value10 + 0x8) + callResult4);
    return callResult4;
}
}   // namespace ns_NiTCBPosKey_SaveBinary

// @f4 0x141c531e0
namespace ns_NiTCBPosKey_Copy {
class NiAnimationKey;
struct TCBPositionKeyData
{
    TCBPositionKeyData& operator=(const TCBPositionKeyData& other)
    {
        time = other.time;
        positionX = other.positionX;
        positionY = other.positionY;
        positionZ = other.positionZ;
        tension = other.tension;
        continuity = other.continuity;
        bias = other.bias;
        unk1c = other.unk1c;
        unk20 = other.unk20;
        unk24 = other.unk24;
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
    float tension;     // 0x10
    float continuity;     // 0x14
    float bias;     // 0x18
    float unk1c;     // 0x1c
    float unk20;     // 0x20
    float unk24;     // 0x24
    float firstCoefficientX;     // 0x28
    float firstCoefficientY;     // 0x2c
    float firstCoefficientZ;     // 0x30
    float secondCoefficientX;     // 0x34
    float secondCoefficientY;     // 0x38
    float secondCoefficientZ;     // 0x3c
    float thirdCoefficientX;     // 0x40
    float thirdCoefficientY;     // 0x44
    float thirdCoefficientZ;     // 0x48
};

// Copy function in the table of the animation keys: assigns one position key with tension, continuity and bias to another.
void NiTCBPosKey_Copy(NiAnimationKey* target, const NiAnimationKey* source)
{
    *reinterpret_cast<TCBPositionKeyData*>(target) = *reinterpret_cast<const TCBPositionKeyData*>(source);
}
}   // namespace ns_NiTCBPosKey_Copy

// @f4 0x141c53300
namespace ns_NiTCBPosKey_DeleteArray {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void NiTCBPosKey_DeleteArray(void* apArg1)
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
}   // namespace ns_NiTCBPosKey_DeleteArray

// @f4 0x141c53780
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NiTCBPosKey_Interpolate {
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
class NiTCBPosKey : public NiPosKey
{
protected:
    float tension;              // 0x10
    float continuity;           // 0x14
    float bias;                 // 0x18
    NiPoint3 unk1c;
    NiPoint3 firstCoefficient;  // 0x28
    NiPoint3 secondCoefficient; // 0x34
    NiPoint3 thirdCoefficient;  // 0x40
    static void Interpolate(float fraction, const NiAnimationKey* startKey, const NiAnimationKey* endKey, void* result);
};

// src: TABLE (Interpolate slot of the interpolation table of the animation keys; the other functions of the class are in the same row)
void NiTCBPosKey::Interpolate(float fraction, const NiAnimationKey* startKey, const NiAnimationKey* /*endKey*/, void* result)
{
    const NiTCBPosKey& start = *static_cast<const NiTCBPosKey*>(startKey);
    *static_cast<NiPoint3*>(result) = ((start.thirdCoefficient * fraction + start.secondCoefficient) * fraction + start.firstCoefficient) * fraction + start.position;
}
}   // namespace ns_NiTCBPosKey_Interpolate
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141c53800
namespace ns_NiTCBPosKey_InterpolateD1 {
struct NiPoint3
{
    float x, y, z;

    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator*(float s) const { return NiPoint3(x * s, y * s, z * s); }
    NiPoint3 operator+(const NiPoint3& o) const { return NiPoint3(x + o.x, y + o.y, z + o.z); }
};

class NiAnimationKey
{
public:
    float m_fTime;
};

class NiTCBPosKey
{
public:
    static void InterpolateD1(float fTime, const NiAnimationKey* pKey0, const NiAnimationKey* pKey1, void* pResult);

    char pad00[0x28];
    NiPoint3 m_DD;    // 0x28
    NiPoint3 m_A;     // 0x34
    NiPoint3 m_B;     // 0x40
};

// src: PC_PDB_2019 0x141c53800
void NiTCBPosKey::InterpolateD1(float fTime, const NiAnimationKey* pKey0, const NiAnimationKey* pKey1, void* pResult)
{
    const NiTCBPosKey* key = (const NiTCBPosKey*)pKey0;
    NiPoint3* result = (NiPoint3*)pResult;
    *result = (key->m_A * 2.0f + key->m_B * (fTime * 3.0f)) * fTime + key->m_DD;
}
}   // namespace ns_NiTCBPosKey_InterpolateD1

// @f4 0x141c538a0
namespace ns_NiTCBPosKey_InterpolateD2 {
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

class NiTCBPosKey : public NiPosKey {
public:
    static void InterpolateD2(float fTime, const NiAnimationKey* pKey0, const NiAnimationKey*, void* pResult);
    float m_fTension;
    float m_fContinuity;
    float m_fBias;
    NiPoint3 m_DS;
    NiPoint3 m_DD;
    NiPoint3 m_A;
    NiPoint3 m_B;
};

// src: PC_PDB_2019 0x141c538a0
void NiTCBPosKey::InterpolateD2(float fTime, const NiAnimationKey* pKey0, const NiAnimationKey*, void* pResult)
{
    NiTCBPosKey* pTCB0 = (NiTCBPosKey*)pKey0;
    *(NiPoint3*)pResult = pTCB0->m_A * 2.0f + pTCB0->m_B * (6.0f * fTime);
}
}   // namespace ns_NiTCBPosKey_InterpolateD2

// @f4 0x141c53a20
namespace ns_NiTCBPosKey_FillDerivedVals {
struct CurveVector {
    float x, y, z;

    CurveVector(float a, float b, float c) : x(a), y(b), z(c) {}
    CurveVector(const CurveVector &other) : x(other.x), y(other.y), z(other.z) {}

    CurveVector &operator=(const CurveVector &other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    CurveVector operator-(const CurveVector &other) const {
        return CurveVector(x - other.x, y - other.y, z - other.z);
    }

    CurveVector operator+(const CurveVector &other) const {
        return CurveVector(x + other.x, y + other.y, z + other.z);
    }

    CurveVector operator*(float scale) const { return CurveVector(scale * x, scale * y, scale * z); }
};

struct TCBPositionKey {
    float time;
    CurveVector position;
    float tension, continuity, bias;
    CurveVector incoming, outgoing, quadratic, cubic;
};

void NiTCBPosKey_CalculateDVals(TCBPositionKey *key, const CurveVector &previous, const CurveVector &next,
                   float previousInterval, float nextInterval);

// src: reasoned from the registered TCB position-key tangent and coefficient calculations.
void FillTCBPositionCoefficients(TCBPositionKey *keys, unsigned count) {
    const unsigned last = count - 1;
    if (count >= 2) {
        NiTCBPosKey_CalculateDVals(keys, keys[0].position * 2.0f - keys[1].position, keys[1].position, 1.0f, 1.0f);
        for (unsigned i = 1, previousIndex = 0; i < last; ++i, ++previousIndex) {
            TCBPositionKey &center = keys[i];
            const TCBPositionKey &previous = keys[previousIndex];
            const TCBPositionKey &following = keys[i + 1];
            NiTCBPosKey_CalculateDVals(&center, previous.position, following.position, center.time - previous.time,
                          following.time - center.time);
        }
        const unsigned penultimate = count - 2;
        NiTCBPosKey_CalculateDVals(&keys[last], keys[penultimate].position,
                      keys[last].position * 2.0f - keys[penultimate].position, 1.0f, 1.0f);
    }
    for (unsigned i = 0; i < last; ++i) {
        TCBPositionKey &left = keys[i];
        const TCBPositionKey &right = keys[i + 1];
        const CurveVector &start = left.position;
        left.quadratic = (right.position - start) * 3.0f - (left.outgoing * 2.0f + right.incoming);
        left.cubic = (left.outgoing + right.incoming) - (right.position - start) * 2.0f;
    }
}
}   // namespace ns_NiTCBPosKey_FillDerivedVals

// @f4 0x141c53cb0
namespace ns_NiTCBPosKey_CalculateDVals {
struct CurveVector {
    float x, y, z;

    CurveVector(float a, float b, float c) : x(a), y(b), z(c) {}
    CurveVector(const CurveVector& other) : x(other.x), y(other.y), z(other.z) {}

    CurveVector& operator=(const CurveVector& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    CurveVector& operator+=(const CurveVector& other) {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }

    CurveVector operator-(const CurveVector& other) const {
        return CurveVector(x - other.x, y - other.y, z - other.z);
    }

    CurveVector operator+(const CurveVector& other) const {
        CurveVector result = *this;
        result += other;
        return result;
    }

    CurveVector operator*(float scale) const {
        return CurveVector(scale * x, scale * y, scale * z);
    }

    CurveVector& operator*=(float scale) {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }
};

struct TCBPositionKey {
    float time;
    CurveVector position;
    float tension, continuity, bias;
    CurveVector incoming, outgoing;
};

void NiTCBPosKey_CalculateDVals(TCBPositionKey* key, const CurveVector& previous, const CurveVector& next,
                   float previousInterval, float nextInterval)
{
    CurveVector before = key->position - previous;
    CurveVector after = next - key->position;

    float plusBias = 1.0f + key->bias;
    float minusBias = 1.0f - key->bias;
    float tension = (1.0f - key->tension) * 0.5f;
    float plusContinuity = (1.0f + key->continuity) * tension;
    float minusContinuity = (1.0f - key->continuity) * tension;

    key->incoming = before * (minusContinuity * plusBias) + after * (plusContinuity * minusBias);
    key->outgoing = before * (plusContinuity * plusBias) + after * (minusContinuity * minusBias);

    float invTime = 2.0f / (previousInterval + nextInterval);
    key->incoming *= previousInterval * invTime;
    key->outgoing *= nextInterval * invTime;
}
}   // namespace ns_NiTCBPosKey_CalculateDVals

// @f4 0x141c53f00
namespace ns_NiTCBPosKeyautoloader_ctor {
extern int NiTCBPosKeyautoloaderresult;
int NiTCBPosKey_RegisterLoader(void*);

void* NiTCBPosKeyautoloader_ctor(void* apArg1)
{
    NiTCBPosKeyautoloaderresult = NiTCBPosKey_RegisterLoader(apArg1);
    return apArg1;
}
}   // namespace ns_NiTCBPosKeyautoloader_ctor

// @f4 0x141c53f30
namespace ns_NiTCBPosKey_vector_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NiTCBPosKey_vector_deleting_dtor(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 2) != 0)
    {
        if ((apArg2 & 1) != 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, (void*)((uintptr_t)apArg1 - 4), 0);
        }
        return (void*)((uintptr_t)apArg1 - 4);
    }
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_NiTCBPosKey_vector_deleting_dtor

// @f4 0x142af2240
namespace ns_init_theNiTCBPosKeyautoloader {
// Static initializer: caches the result of NiTCBPosKey_RegisterLoader in NiTCBPosKeyautoloaderresult.

uint32_t NiTCBPosKey_RegisterLoader();

extern uint32_t NiTCBPosKeyautoloaderresult;

void init_theNiTCBPosKeyautoloader()
{
	NiTCBPosKeyautoloaderresult = NiTCBPosKey_RegisterLoader();
}
}   // namespace ns_init_theNiTCBPosKeyautoloader
