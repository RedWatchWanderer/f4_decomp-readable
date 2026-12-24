// Functions of gamebryo/corelibs/nianimation/NiBSplineData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include "NiRefObject.h"
#include <stddef.h>
#include <float.h>

// @f4 0x141c35240
namespace ns_NiBSplineData_LoadBinary {
typedef uint64_t (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback2)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback3)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback4)(uint64_t, uint64_t, uint64_t);
void NiObject_LoadBinary();
uint64_t NiMalloc_uint64(uint64_t);

void NiBSplineData_LoadBinary(int64_t argument1,int64_t argument2)

{
  int64_t *value1;
  int64_t value2;
  uint64_t value3;

  NiObject_LoadBinary();
  value1 = *(int64_t **)(argument2 + 0x398);
  value2 = (*reinterpret_cast<const StoredCallback1*>((*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(argument1 + 0x20), (uint64_t)(4));
  value1[1] = value1[1] + value2;
  if (*(uint32_t *)(argument1 + 0x20) != 0) {
    value3 = NiMalloc_uint64((uint64_t)((uint64_t)*(uint32_t *)(argument1 + 0x20) << 2));
    *(uint64_t *)(argument1 + 0x10) = value3;
    value1 = *(int64_t **)(argument2 + 0x398);
    value2 = (*reinterpret_cast<const StoredCallback2*>((*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(value3), (uint64_t)((uint64_t)*(uint32_t *)(argument1 + 0x20) << 2));
    value1[1] = value1[1] + value2;
  }
  value1 = *(int64_t **)(argument2 + 0x398);
  value2 = (*reinterpret_cast<const StoredCallback3*>((*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(argument1 + 0x24), (uint64_t)(4));
  value1[1] = value1[1] + value2;
  if (*(uint32_t *)(argument1 + 0x24) != 0) {
    value3 = NiMalloc_uint64((uint64_t)((uint64_t)*(uint32_t *)(argument1 + 0x24) * 2));
    *(uint64_t *)(argument1 + 0x18) = value3;
    value1 = *(int64_t **)(argument2 + 0x398);
    value2 = (*reinterpret_cast<const StoredCallback4*>((*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(value3), (uint64_t)((uint64_t)*(uint32_t *)(argument1 + 0x24) * 2));
    value1[1] = value1[1] + value2;
  }
  return;
}
}   // namespace ns_NiBSplineData_LoadBinary

// @f4 0x141c35320
namespace ns_NiBSplineData_LinkObject {
void NiObject_LinkObject();

void NiBSplineData_LinkObject(void)
{
    NiObject_LinkObject();
    return;
}
}   // namespace ns_NiBSplineData_LinkObject

// @f4 0x141c35330
namespace ns_NiBSplineData_RegisterStreamables {
void NiObject_RegisterStreamables();

void NiBSplineData_RegisterStreamables(void)
{
    NiObject_RegisterStreamables();
    return;
}
}   // namespace ns_NiBSplineData_RegisterStreamables

// @f4 0x141c35340
namespace ns_NiBSplineData_SaveBinary {
// src: PC_PDB_2019 0x141c35340

class NiBinaryStream
{
public:
    struct BufferInfo;
    virtual ~NiBinaryStream();
    virtual operator bool() const;
    virtual void Seek(ptrdiff_t offset);
    virtual size_t GetPosition() const;
    virtual void GetBufferInfo(BufferInfo& info);
    virtual size_t DoRead(void* buffer, size_t bytes);

    virtual size_t DoWrite(const void* buffer, size_t bytes);
    template<class T> void Write(const T& value) { absoluteCurrentPos += DoWrite(&value, sizeof(T)); }
    template<class T> void WriteArray(const T* values, unsigned int count) { absoluteCurrentPos += DoWrite(values, count * static_cast<unsigned int>(sizeof(T))); }
    size_t absoluteCurrentPos;
};

class NiStream
{
public:
    unsigned char prefix[8];
    struct { unsigned int version; } m_BSStreamHeader;
    unsigned char state[0x38c];
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
    unsigned char remaining[0x350];
};

class NiObject
{
public:
    virtual ~NiObject();
    virtual void SaveBinary(NiStream& stream);
    unsigned int refCount;
};
class NiBSplineData : public NiObject
{
public:
    virtual void SaveBinary(NiStream& kStream);
    float* m_pafControlPoints;
    short* m_pasCompactControlPoints;
    unsigned int m_uiControlPointCount;
    unsigned int m_uiCompactControlPointCount;
};
static_assert(sizeof(NiBSplineData) == 40, "packet layout");

void NiBSplineData::SaveBinary(NiStream& kStream)
{
    NiObject::SaveBinary(kStream);
    kStream.m_pkOstr->Write(m_uiControlPointCount);
    if (m_uiControlPointCount)
        kStream.m_pkOstr->WriteArray(m_pafControlPoints, m_uiControlPointCount);
    kStream.m_pkOstr->Write(m_uiCompactControlPointCount);
    if (m_uiCompactControlPointCount)
        kStream.m_pkOstr->WriteArray(m_pasCompactControlPoints, m_uiCompactControlPointCount);
}
}   // namespace ns_NiBSplineData_SaveBinary

// @f4 0x141c35410
namespace ns_NiBSplineData_IsEqual {
// src: RTTI (.?AVNiBSplineData@@); compared fields from this function
class NiBSplineData {
public:
    virtual ~NiBSplineData();

    uint32_t unk8;
    uint32_t unkC;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
    uint32_t value20;  // 20
    uint32_t value24;  // 24
};

bool NiObject_IsEqual(NiBSplineData* object, NiBSplineData* other);  // the base class's IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by NiBSplineData) and RTTI. Equal when the base class part is
// equal and each of the class's own compared fields match.
bool IsEqual(NiBSplineData* object, NiBSplineData* other)
{
    if (!NiObject_IsEqual(object, other)) {
        return false;
    }
    if (other->value20 != object->value20 ||
        other->value24 != object->value24) {
        return false;
    }
    return true;
}
}   // namespace ns_NiBSplineData_IsEqual

// @f4 0x141c35520
namespace ns_NiBSplineData_ctor {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
};
extern void* NiBSplineData_vftable[];
void NiObject_ctor(Object* apThis);

Object* NiBSplineData_ctor(Object* apThis)
{
	NiObject_ctor(apThis);
	apThis->pVtable = NiBSplineData_vftable;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	return apThis;
}
}   // namespace ns_NiBSplineData_ctor

// @f4 0x141c35560
namespace ns_NiBSplineData_dtor {
extern "C" void* NiBSplineData_vftable;
extern "C" void* NiRefObject_vftable;
extern "C" void NiFree_NiMemoryDefines(void* ptr);
extern "C" volatile long NiRefObject_ms_uiObjects;

struct NiBSplineData {
    void* vtable;
    uint64_t unk08;
    void* ptr10;
    void* ptr18;
};

extern "C" void NiBSplineData_dtor(NiBSplineData* self)
{
    self->vtable = &NiBSplineData_vftable;
    NiFree_NiMemoryDefines(self->ptr10);
    NiFree_NiMemoryDefines(self->ptr18);
    self->vtable = &NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
}
}   // namespace ns_NiBSplineData_dtor

// @f4 0x141c355b0
namespace ns_NiBSplineData_InsertControlPoints {
extern "C" void* NiMalloc_uint64(uint64_t size);
extern "C" void NiFree_NiMemoryDefines(void* ptr);
extern "C" int (__stdcall* imp_memcpy_s)(void* dest, uint64_t destSize, const void* src, uint64_t count);

struct Cls {
    uint8_t unk00[0x10];
    void* data;
    uint8_t unk18[8];
    uint32_t count;
};

extern "C" uint32_t NiBSplineData_InsertControlPoints(Cls* self, const void* src, uint32_t a, uint32_t b)
{
    uint32_t newCount = a * b + self->count;
    void* buf = NiMalloc_uint64(static_cast<uint64_t>(newCount) * 4);
    uint32_t oldCount = self->count;
    void* oldData = self->data;
    uint32_t newBytes = newCount * 4;
    uint32_t oldBytes = oldCount * 4;
    void* r14 = buf;
    imp_memcpy_s(buf, newBytes, oldData, oldBytes);
    uint32_t cnt = self->count;
    uint8_t* rsi = static_cast<uint8_t*>(r14) + static_cast<uint64_t>(cnt) * 4;
    uint32_t remain = newBytes - oldBytes;
    imp_memcpy_s(rsi, remain, src, remain);
    void* old = self->data;
    self->count = newCount;
    NiFree_NiMemoryDefines(old);
    uint32_t result = static_cast<uint32_t>((rsi - static_cast<uint8_t*>(r14)) >> 2);
    self->data = r14;
    return result;
}
}   // namespace ns_NiBSplineData_InsertControlPoints

// @f4 0x141c35670
namespace ns_NiBSplineData_InsertAndCompactControlPoints {
// Converted block returned by value: the 16-bit data plus two float extents.
struct ConvertedBlock
{
	unsigned short* data;
	float width;
	float height;
	void* extra;
};

void* NiMalloc_uint64(size_t size);
void NiFree_NiMemoryDefines(void* memory);
ConvertedBlock NiCompUtility_CompressFloatArray(const void* source, unsigned int count);

// Owner of a growable buffer of 16-bit values.
struct ShortBufferOwner
{
	char pad00[0x18];
	unsigned short* buffer;	// 18
	char pad20[0x4];
	unsigned int count;		// 24

	unsigned int NiBSplineData_InsertAndCompactControlPoints(const void* source, unsigned int rows, unsigned int columns, float* widthOut, float* heightOut);
};

// Converts rows * columns entries of source, appends them to the buffer and
// returns the index where the new entries start.
unsigned int ShortBufferOwner::NiBSplineData_InsertAndCompactControlPoints(const void* source, unsigned int rows, unsigned int columns, float* widthOut, float* heightOut)
{
	unsigned int newCount = count + rows * columns;
	unsigned short* newBuffer = (unsigned short*)NiMalloc_uint64((size_t)newCount * sizeof(unsigned short));
	ConvertedBlock block = NiCompUtility_CompressFloatArray(source, rows * columns);
	*heightOut = block.height;
	*widthOut = block.width;
	unsigned int newBytes = newCount * sizeof(unsigned short);
	unsigned int oldBytes = count * sizeof(unsigned short);
	memcpy_s(newBuffer, newBytes, buffer, oldBytes);
	unsigned short* appended = newBuffer + count;
	memcpy_s(appended, newBytes - oldBytes, block.data, newBytes - oldBytes);
	unsigned short* oldBuffer = buffer;
	count = newCount;
	NiFree_NiMemoryDefines(oldBuffer);
	buffer = newBuffer;
	NiFree_NiMemoryDefines(block.data);
	return (unsigned int)(appended - newBuffer);
}
}   // namespace ns_NiBSplineData_InsertAndCompactControlPoints

// @f4 0x141c357c0
namespace ns_NiBSplineData_GetValueDegree3 {
// Cubic B-spline basis: the weights of the four control points around one time.
class CubicSplineBasis
{
public:
    void ComputeBasisWeights(float t, int& minIndex, int& maxIndex);

    int quantity;
    float values[4];
};

class NiBSplineBasisData;
CubicSplineBasis* NiBSplineBasisData_GetDegree3Basis(NiBSplineBasisData* basisData);

// B-spline control point data (an NiObject): control point floats after the ref count.
class NiBSplineData
{
public:
    void* vtable;
    unsigned int refCount;
    float* controlPoints;
};

// Evaluates a degree 3 B-spline of `dimension` floats at time t into out.
// handle is the offset of this curve's control points in the shared float array.
void NiBSplineData_GetValueDegree3(NiBSplineData* self, float t, float* out, unsigned int dimension,
                   NiBSplineBasisData* basisData, unsigned int handle)
{
    int minIndex = 0;
    int maxIndex = 0;
    CubicSplineBasis* basis = NiBSplineBasisData_GetDegree3Basis(basisData);
    basis->ComputeBasisWeights(t, minIndex, maxIndex);

    const float* src = self->controlPoints + handle + minIndex * dimension;
    float weight = basis->values[0];
    for (unsigned int i = 0; i < dimension; ++i)
        out[i] = weight * *src++;

    for (int k = minIndex + 1, j = 1; k <= maxIndex; ++k, ++j)
    {
        weight = basis->values[j];
        for (unsigned int i = 0; i < dimension; ++i)
            out[i] += weight * *src++;
    }
}
}   // namespace ns_NiBSplineData_GetValueDegree3

// @f4 0x141c359d0
namespace ns_NiBSplineData_GetCompactedValueDegree3 {
// src: Gamebryo 2.6 CoreLibs/NiAnimation/NiBSplineData.cpp:166, NiBSplineBasis.inl:162
// src: PC_PDB_2019 0x141c359d0 (NiBSplineData::GetCompactedValueDegree3)
// src: PC_PDB_2019 0x141c35d40 (NiBSplineBasis<float, 3>::Compute)

class NiObject : public NiRefObject
{
public:
};

template <class REAL, int DEGREE>
class NiBSplineBasis
{
public:
    inline void Compute(REAL fTime, int& iMin, int& iMax) const;
    inline REAL GetValue(int i) const { return m_afValue[i]; }

private:
    int m_iQuantity;
    mutable REAL m_afValue[DEGREE + 1];
    mutable REAL m_fLastTime;
    mutable int m_iMin;
    mutable int m_iMax;
};

// @f4-second-body 0x141c35d40
template <>
inline void NiBSplineBasis<float, 3>::Compute(float fTime, int& iMin, int& iMax) const
{
    int iQm3 = m_iQuantity - 3;
    int i;

    if (fTime == m_fLastTime)
    {
        iMin = m_iMin;
        iMax = m_iMax;
        return;
    }
    m_fLastTime = fTime;

    if (fTime < 1.0f)
    {
        i = 3 + (int)(fTime * (float)iQm3);
    }
    else
    {
        i = m_iQuantity - 1;
    }

    m_iMin = iMin = i - 3;
    m_iMax = iMax = i;

    float fQm3 = (float)iQm3;
    float fT = fQm3 * fTime;

    const float fOneThird = 1.0f / 3.0f;

    if (m_iQuantity >= 7)
    {
        int iQm2 = iQm3 + 1, iQm1 = iQm2 + 1;

        float fG0 = (i > 5 ? (float)(i - 5) : 0.0f);
        float fG1 = (i > 4 ? (float)(i - 4) : 0.0f);
        float fG2 = (float)(i - 3);
        float fG3 = (float)(i - 2);
        float fG4 = (i < iQm2 ? (float)(i - 1) : (float)iQm3);
        float fG5 = (i < iQm3 ? (float)i : (float)iQm3);

        float fInvG3mG1 = (i == 3 ? 1.0f : 0.5f);
        float fInvG4mG2 = (i == iQm1 ? 1.0f : 0.5f);
        float fInvG3mG0 = (i == 3 ? 1.0f : (i == 4 ? 0.5f : fOneThird));
        float fInvG4mG1 = (i == 3 || i == iQm1 ? 0.5f : fOneThird);
        float fInvG5mG2 = (i == iQm1 ? 1.0f : (i == iQm2 ? 0.5f : fOneThird));

        float fTmG0 = fT - fG0;
        float fTmG1 = fT - fG1;
        float fTmG2 = fT - fG2;
        float fG3mT = fG3 - fT;
        float fG4mT = fG4 - fT;
        float fG5mT = fG5 - fT;

        float fExpr0 = fG3mT * fInvG3mG1;
        float fExpr1 = fTmG2 * fInvG4mG2;
        float fExpr2 = fInvG3mG0 * fG3mT * fExpr0;
        float fExpr3 = fInvG4mG1 * (fTmG1 * fExpr0 + fG4mT * fExpr1);
        float fExpr4 = fInvG5mG2 * fTmG2 * fExpr1;

        m_afValue[0] = fG3mT * fExpr2;
        m_afValue[1] = fTmG0 * fExpr2 + fG4mT * fExpr3;
        m_afValue[2] = fTmG1 * fExpr3 + fG5mT * fExpr4;
        m_afValue[3] = fTmG2 * fExpr4;
        return;
    }

    if (m_iQuantity == 6)
    {
        if (i == 3)
        {
            float f1mT = 1.0f - fT;
            float f2mT = 2.0f - fT;
            float f3mT = 3.0f - fT;
            float fHalfT = 0.5f * fT;
            float f1mTSqr = f1mT * f1mT;
            float fExpr0 = 0.5f * (fT * f1mT + f2mT * fHalfT);
            float fExpr1 = fOneThird * fT * fHalfT;

            m_afValue[0] = f1mT * f1mTSqr;
            m_afValue[1] = fT * f1mTSqr + f2mT * fExpr0;
            m_afValue[2] = fT * fExpr0 + f3mT * fExpr1;
            m_afValue[3] = fT * fExpr1;
        }
        else if (i == 4)
        {
            float fTm1 = fT - 1.0f;
            float f2mT = 2.0f - fT;
            float f3mT = 3.0f - fT;
            float fHalfT = 0.5f * fT;
            float f1mHalfT = 1.0f - fHalfT;
            float fHalfTm1 = 0.5f * fTm1;
            float f1mHalfTSqr = f1mHalfT * f1mHalfT;
            float fExpr = fOneThird * (fT * f1mHalfT + f3mT * fHalfTm1);
            float fHalfTm1Sqr = fHalfTm1 * fHalfTm1;

            m_afValue[0] = f2mT * f1mHalfTSqr;
            m_afValue[1] = fT * f1mHalfTSqr + f3mT * fExpr;
            m_afValue[2] = fT * fExpr + f3mT * fHalfTm1Sqr;
            m_afValue[3] = fTm1 * fHalfTm1Sqr;
        }
        else
        {
            float fTm1 = fT - 1.0f;
            float fTm2 = fT - 2.0f;
            float f3mT = 3.0f - fT;
            float fHalf3mT = 0.5f * f3mT;
            float fTm2Sqr = fTm2 * fTm2;
            float fExpr0 = fOneThird * f3mT * fHalf3mT;
            float fExpr1 = 0.5f * (fTm1 * fHalf3mT + f3mT * fTm2);

            m_afValue[0] = f3mT * fExpr0;
            m_afValue[1] = fT * fExpr0 + f3mT * fExpr1;
            m_afValue[2] = fTm1 * fExpr1 + f3mT * fTm2Sqr;
            m_afValue[3] = fTm2 * fTm2Sqr;
        }
        return;
    }

    if (m_iQuantity == 5)
    {
        if (i == 3)
        {
            float f1mT = 1.0f - fT;
            float f2mT = 2.0f - fT;
            float fHalfT = 0.5f * fT;
            float f1mTSqr = f1mT * f1mT;
            float fExpr = 0.5f * (fT * f1mT + f2mT * fHalfT);
            float fHalfTSqr = fHalfT * fHalfT;

            m_afValue[0] = f1mT * f1mTSqr;
            m_afValue[1] = fT * f1mTSqr + f2mT * fExpr;
            m_afValue[2] = fT * fExpr + f2mT * fHalfTSqr;
            m_afValue[3] = fT * fHalfTSqr;
        }
        else
        {
            float fTm1 = fT - 1.0f;
            float f2mT = 2.0f - fT;
            float fHalfT = 0.5f * fT;
            float fTm1Sqr = fTm1 * fTm1;
            float f1mHalfT = 1.0f - fHalfT;
            float f1mHalfTSqr = f1mHalfT * f1mHalfT;
            float fExpr = f1mHalfT * (fHalfT + fTm1);

            m_afValue[0] = f2mT * f1mHalfTSqr;
            m_afValue[1] = fT * f1mHalfTSqr + f2mT * fExpr;
            m_afValue[2] = fT * fExpr + f2mT * fTm1Sqr;
            m_afValue[3] = fTm1 * fTm1Sqr;
        }
        return;
    }

    if (m_iQuantity == 4)
    {
        float f1mT = 1.0f - fT;
        float fTSqr = fT * fT;
        float f1mTSqr = f1mT * f1mT;

        m_afValue[0] = f1mT * f1mTSqr;
        m_afValue[1] = 3.0f * fT * f1mTSqr;
        m_afValue[2] = 3.0f * fTSqr * f1mT;
        m_afValue[3] = fT * fTSqr;
        return;
    }
}

class NiBSplineBasisData : public NiObject
{
public:
    NiBSplineBasis<float, 3>& NiBSplineBasisData_GetDegree3Basis_();

protected:
    NiBSplineBasis<float, 3> m_kBasisDegree3;
};

class NiCompUtility
{
public:
    static void DecompressFloatArray(const short* pasSource,
        unsigned int uiSourceCount, float fOffset, float fHalfRange,
        float* pafDest, unsigned int uiDestCount);
};

class NiBSplineData : public NiObject
{
public:
    typedef unsigned int Handle;

    const short* GetCompactControlPoint(Handle kHandle,
        unsigned int uiIndex, unsigned int uiDimension) const
    {
        return &((m_pasCompactControlPoints + kHandle)[uiIndex * uiDimension]);
    }

    void GetCompactedValueDegree3(float fTime, float* afPos,
        unsigned int uiDimension, NiBSplineBasisData* pkBasisData,
        Handle kControlPointHandle, float fOffset, float fHalfRange) const;

protected:
    float* m_pafControlPoints;
    short* m_pasCompactControlPoints;
    unsigned int m_uiControlPointCount;
    unsigned int m_uiCompactControlPointCount;
};

void NiBSplineData::GetCompactedValueDegree3(float fTime, float* afPos,
    unsigned int uiDimension, NiBSplineBasisData* pkBasisData,
    Handle kControlPointHandle, float fOffset, float fHalfRange) const
{
    int iMin, iMax;
    NiBSplineBasis<float, 3>& kBasis = pkBasisData->NiBSplineBasisData_GetDegree3Basis_();
    kBasis.Compute(fTime, iMin, iMax);

    const short* psSource = GetCompactControlPoint(kControlPointHandle,
        iMin, uiDimension);

    unsigned int uiNumItems = uiDimension * 4;
    float afSource[16];

    NiCompUtility::DecompressFloatArray(psSource, uiNumItems,
        fOffset, fHalfRange, afSource, uiNumItems);

    float fBasisValue = kBasis.GetValue(0);
    unsigned int srcIdx = 0;
    unsigned int j;
    for (j = 0; j < uiDimension; j++)
        afPos[j] = fBasisValue * afSource[srcIdx++];

    for (int i = iMin + 1, iIndex = 1; i <= iMax; i++, iIndex++)
    {
        fBasisValue = kBasis.GetValue(iIndex);
        for (j = 0; j < uiDimension; j++)
            afPos[j] += fBasisValue * afSource[srcIdx++];
    }
}
}   // namespace ns_NiBSplineData_GetCompactedValueDegree3

// @f4 0x141c35c50
namespace ns_CreateNS_NiBSplineData_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiBSplineData_CreateObject();

void CreateNS_NiBSplineData_Create(void)
{
    NiBSplineData_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiBSplineData_Create

// @f4 0x141c35c60
namespace ns_NiStreamLoadBinary_short_uint {
// A Gamebryo byte stream.  src: RTTI
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    // src: reasoned (stream slots 1-4)
    virtual bool IsValid() const;
    virtual void Seek(int offset);
    virtual uint32_t GetPosition() const;
    virtual void GetBufferInfo(void* info);
    // src: reasoned (reads or writes raw bytes and returns the count)
    virtual uint64_t DoRead(void* buffer, uint64_t bytes);
    virtual uint64_t DoWrite(const void* buffer, uint64_t bytes);

    uint64_t Read(void* buffer, uint64_t bytes)
    {
        uint64_t read = DoRead(buffer, bytes);
        absolutePosition += read;
        return read;
    }

    uint64_t Write(const void* buffer, uint64_t bytes)
    {
        uint64_t written = DoWrite(buffer, bytes);
        absolutePosition += written;
        return written;
    }

    uint64_t absolutePosition;
};

// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;
};

// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Reads count values from the object file's input stream.  src: modding community (Buffout 4 PDB)
template <>
void NiStreamLoadBinary<short>(NiStream& stream, short* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}
}   // namespace ns_NiStreamLoadBinary_short_uint

// @f4 0x141c35c90
namespace ns_NiStreamSaveBinary_short_uint {
// A Gamebryo byte stream.  src: RTTI
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    // src: reasoned (stream slots 1-4)
    virtual bool IsValid() const;
    virtual void Seek(int offset);
    virtual uint32_t GetPosition() const;
    virtual void GetBufferInfo(void* info);
    // src: reasoned (reads or writes raw bytes and returns the count)
    virtual uint64_t DoRead(void* buffer, uint64_t bytes);
    virtual uint64_t DoWrite(const void* buffer, uint64_t bytes);

    uint64_t Read(void* buffer, uint64_t bytes)
    {
        uint64_t read = DoRead(buffer, bytes);
        absolutePosition += read;
        return read;
    }

    uint64_t Write(const void* buffer, uint64_t bytes)
    {
        uint64_t written = DoWrite(buffer, bytes);
        absolutePosition += written;
        return written;
    }

    uint64_t absolutePosition;
};

// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;
};

// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Writes count values to the object file's output stream.  src: modding community (Buffout 4 PDB)
template <>
void NiStreamSaveBinary<short>(NiStream& stream, short* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}
}   // namespace ns_NiStreamSaveBinary_short_uint

// @f4 0x141c35cc0
namespace ns_NiBSplineData_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern long NiRefObject_ms_uiObjects;

void NiFree_NiMemoryDefines(void* buffer) throw();
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

class NiRefObject
{
public:
    virtual ~NiRefObject() throw()
    {
        _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    }

    uint32_t referenceCount;
};

class NiBSplineData : public NiRefObject
{
public:
    virtual __forceinline ~NiBSplineData() throw()
    {
        NiFree_NiMemoryDefines(controlPoints);
        NiFree_NiMemoryDefines(compactControlPoints);
    }

    NiBSplineData* NiBSplineData_scalar_deleting_dtor(uint32_t flags);

    void* controlPoints;
    void* compactControlPoints;
};

NiBSplineData* NiBSplineData::NiBSplineData_scalar_deleting_dtor(uint32_t flags)
{
    this->NiBSplineData::~NiBSplineData();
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
}   // namespace ns_NiBSplineData_scalar_deleting_dtor

// @f4 0x141c35d40
namespace ns_NiBSplineBasis_float_3_Compute {
struct CubicSplineBasis
{
    int count;
    float weight0, weight1, weight2, weight3;
    float lastTime;
    int first, last;
    void ComputeBasisWeights(float time, int& start, int& end);
};
// Caches the span for a time value and computes the four cubic spline basis weights, handling counts from 4 to 7 and above.
// src: Fallout New Vegas CubicSplineBasis::ComputeBasisWeights reference.
void CubicSplineBasis::ComputeBasisWeights(float time, int& start, int& end)
{
    if (*reinterpret_cast<unsigned int*>(&time) == *reinterpret_cast<unsigned int*>(&lastTime))
    {
        start = first;
        end = last;
        return;
    }
    *reinterpret_cast<unsigned int*>(&lastTime) = *reinterpret_cast<unsigned int*>(&time);
    int iSpanCount = count - 3;
    int span = !(time >= 1.0f) ? int(time * iSpanCount) + 3 : count - 1;
    first = start = span - 3;
    last = end = span;
    float scaledTime = float(iSpanCount) * time;
    const float third = 1.0f / 3.0f;
    if (count >= 7)
    {
        int n1 = iSpanCount + 1;
        int n2 = n1 + 1;
        float a = span > 5 ? float(span - 5) : 0.0f;
        float b = span > 4 ? float(span - 4) : 0.0f;
        float c = float(span - 3);
        float d = float(span - 2);
        float e = span < n1 ? float(span - 1) : float(iSpanCount);
        float f = span < iSpanCount ? float(span) : float(iSpanCount);
        float invDB = span == 3 ? 1.0f : 0.5f;
        float invEC = span == n2 ? 1.0f : 0.5f;
        float invDA = span == 3 ? 1.0f : span == 4 ? 0.5f : third;
        float invEB = span == 3 || span == n2 ? 0.5f : third;
        float invFC = span == n2 ? 1.0f : span == n1 ? 0.5f : third;
        float tb = scaledTime - b;
        float tc = scaledTime - c;
        float dt = d - scaledTime;
        float et = e - scaledTime;
        float lower = dt * invDB;
        float upper = tc * invEC;
        float left = dt * invDA * lower;
        float middle = (lower * tb + upper * et) * invEB;
        float right = upper * (tc * invFC);
        weight0 = dt * left;
        float ta = scaledTime - a;
        weight1 = et * middle + left * ta;
        float ft = f - scaledTime;
        weight2 = middle * tb + ft * right;
        weight3 = tc * right;
    }
    else if (count == 6)
    {
        if (span == 3)
        {
            float dt = 1.0f - scaledTime;
            float et = 2.0f - scaledTime;
            float upper = scaledTime * 0.5f;
            float left = dt * dt;
            float middle = 0.5f * (upper * et + dt * scaledTime);
            float right = upper * (scaledTime * third);
            weight0 = dt * left;
            weight1 = left * scaledTime + et * middle;
            float ft = 3.0f - scaledTime;
            weight2 = middle * scaledTime + ft * right;
            weight3 = scaledTime * right;
        }
        else if (span == 4)
        {
            float tc = scaledTime - 1.0f;
            float et = 3.0f - scaledTime;
            float halfTime = scaledTime * 0.5f;
            float lower = 1.0f - halfTime;
            float upper = 0.5f * tc;
            float left = lower * lower;
            float middle = (lower * scaledTime + upper * et) * third;
            float right = upper * upper;
            float dt = 2.0f - scaledTime;
            weight0 = dt * left;
            weight1 = left * scaledTime + middle * et;
            weight2 = scaledTime * middle + et * right;
            weight3 = right * tc;
        }
        else
        {
            float tb = scaledTime - 1.0f;
            float tc = scaledTime - 2.0f;
            float dt = 3.0f - scaledTime;
            float lower = dt * 0.5f;
            float right = tc * tc;
            float left = (dt * third) * lower;
            float middle = 0.5f * (lower * tb + dt * tc);
            weight0 = left * dt;
            weight1 = scaledTime * left + middle * dt;
            weight2 = tb * middle + dt * right;
            weight3 = right * tc;
        }
    }
    else if (count == 5)
    {
        if (span == 3)
        {
            float dt = 1.0f - scaledTime;
            float et = 2.0f - scaledTime;
            float upper = scaledTime * 0.5f;
            float left = dt * dt;
            float middle = 0.5f * (upper * et + dt * scaledTime);
            float right = upper * upper;
            weight0 = dt * left;
            weight1 = left * scaledTime + middle * et;
            weight2 = middle * scaledTime + et * right;
            weight3 = scaledTime * right;
        }
        else
        {
            float tc = scaledTime - 1.0f;
            float dt = 2.0f - scaledTime;
            float halfTime = scaledTime * 0.5f;
            float right = tc * tc;
            float lower = 1.0f - halfTime;
            float left = lower * lower;
            float middle = (halfTime + tc) * lower;
            weight0 = left * dt;
            weight1 = left * scaledTime + middle * dt;
            weight2 = scaledTime * middle + dt * right;
            weight3 = right * tc;
        }
    }
    else if (count == 4)
    {
        float lower = 1.0f - scaledTime;
        float right = scaledTime * scaledTime;
        float left = lower * lower;
        weight0 = left * lower;
        weight1 = left * (scaledTime * 3.0f);
        weight2 = lower * (3.0f * right);
        weight3 = scaledTime * right;
    }
}
}   // namespace ns_NiBSplineBasis_float_3_Compute

// @f4 0x141c362f0
namespace ns_NiBSplineData_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiBSplineData_ms_RTTI;

class NiBSplineData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBSplineData::GetRTTI() const
{
    return &NiBSplineData_ms_RTTI;
}
}   // namespace ns_NiBSplineData_GetRTTI

// @f4 0x141c36300
namespace ns_NiBSplineBasis_float_3_GetValue {
struct Floats
{
    float pad;
    float values[1];

    float NiBSplineBasis_float_3_GetValue(int i) const;
};

float Floats::NiBSplineBasis_float_3_GetValue(int i) const
{
    return values[i];
}
}   // namespace ns_NiBSplineBasis_float_3_GetValue

// @f4 0x142af15f0
namespace ns_init_NiBSplineData_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBSplineData_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBSplineData type by name.  src: STRING "NiBSplineData"
void init_NiBSplineData_ms_RTTI()
{
    NiRTTI_ctor(&NiBSplineData_ms_RTTI, "NiBSplineData", &NiObject_ms_RTTI);
}
}   // namespace ns_init_NiBSplineData_ms_RTTI
