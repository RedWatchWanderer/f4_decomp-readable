// Functions of gamebryo/corelibs/nianimation/NiBSplineInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "NiObject.h"
#include <new>
#include "BSFixedString.h"

// @f4 0x141c558f0
namespace ns_NiBSplineInterpolator_CopyMembers {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x18];
    int m18; // +0x18
    int m1c; // +0x1c
    Object3* m20; // +0x20
    void* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x18];
    int m18; // +0x18
    int m1c; // +0x1c
    Object4* m20; // +0x20
    Object6* m28; // +0x28
};

struct Object3
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object5
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


Object5* NiObject_CreateSharedClone(void*, void*);
void* NiInterpolator_CopyMembers(void*, void*, void*);

void NiBSplineInterpolator_CopyMembers(Object* apArg1, Object2* apArg2, void* apArg3)
{
    NiInterpolator_CopyMembers(apArg1, apArg2, apArg3);
    apArg2->m1c = apArg1->m1c;
    (&apArg2->m18)[0] = apArg1->m18;
    if ((void*)apArg2->m20 != (void*)apArg1->m20)
    {
        void* value4 = apArg1->m20;
        Object4* value5 = apArg2->m20;
        if (apArg1->m20 != 0)
        {
            void* value2 = apArg1->m20;
            void* value3 = apArg2->m20;
            _InterlockedIncrement((long*)&apArg1->m20->m8);
            value4 = value2;
            value5 = (Object4*)value3;
        }
        apArg2->m20 = (Object4*)value4;
        if (value5 != 0)
        {
            long count0 = _InterlockedDecrement((long*)&value5->m8);
            if (count0 == 0)
            {
                value5->vf1();
            }
        }
    }
    if (apArg1->m28 != 0)
    {
        Object5* result3 = (Object5*)(NiObject_CreateSharedClone(apArg1->m28, apArg3));
        if ((void*)apArg2->m28 != (void*)result3)
        {
            Object6* value9 = apArg2->m28;
            if (result3 != 0)
            {
                void* value8 = apArg2->m28;
                _InterlockedIncrement((long*)&result3->m8);
                value9 = (Object6*)value8;
            }
            apArg2->m28 = (Object6*)result3;
            if (value9 != 0)
            {
                if (_InterlockedDecrement((long*)&value9->m8) == 0)
                {
                    value9->vf1();
                }
            }
        }
    }
}
}   // namespace ns_NiBSplineInterpolator_CopyMembers

// @f4 0x141c559a0
namespace ns_NiBSplineInterpolator_LoadBinary {
// src: PC_PDB_2019 0x141c559a0 (declaration types; members are read and written at byte offsets)

bool NiInterpolator_LoadBinary(uint8_t*, uint8_t*);
uint8_t* NiStream_ResolveLinkID(uint8_t*);

void NiBSplineInterpolator_LoadBinary(uint8_t* self, uint8_t* a1)
{
    uint8_t* v0;
    uint8_t* v1;
    uint64_t t0;
    uint64_t t1;
    uint64_t r2;
    uint64_t t3;
    uint64_t t4;
    uint64_t r5;
    uint8_t* r6;
    uint64_t t7;
    int32_t r8;
    uint8_t* r9;
    uint64_t t10;
    int32_t r11;
    NiInterpolator_LoadBinary(self, a1);
    t0 = *(uint64_t*)(a1 + 0x398);
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0);
    r2 = ((uint64_t (*)(uint64_t, uint8_t*, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x28))(t0, (self + 0x18), 4);
    *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x8) = (*(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x8) + r2);
    t3 = *(uint64_t*)(a1 + 0x398);
    t4 = *(uint64_t*)((uint8_t*)(uint8_t*)t3);
    r5 = ((uint64_t (*)(uint64_t, uint8_t*, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t4 + 0x28))(t3, (self + 0x1c), 4);
    *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x8) = (*(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x8) + r5);
    r6 = NiStream_ResolveLinkID(a1);
    t7 = *(uint64_t*)(self + 0x20);
    if ((t7 != (uint64_t)r6)) {
        if (((uint64_t)r6 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(r6 + 0x8));
            v0 = r6;
        } else {
            v0 = 0;
        }
        *(uint64_t*)(self + 0x20) = (uint64_t)v0;
        if ((t7 != (uint64_t)0)) {
            r8 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t7 + 0x8));
            if ((r8 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t7) + 0x8))();
            }
        }
    }
    r9 = NiStream_ResolveLinkID(a1);
    t10 = *(uint64_t*)(self + 0x28);
    if ((t10 != (uint64_t)r9)) {
        if (((uint64_t)r9 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(r9 + 0x8));
            v1 = r9;
        } else {
            v1 = 0;
        }
        *(uint64_t*)(self + 0x28) = (uint64_t)v1;
        if ((t10 != (uint64_t)0)) {
            r11 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t10 + 0x8));
            if ((r11 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t10) + 0x8))();
            }
        }
    }
}
}   // namespace ns_NiBSplineInterpolator_LoadBinary

// @f4 0x141c55a70
namespace ns_NiBSplineInterpolator_LinkObject {
void NiInterpolator_LinkObject();

void NiBSplineInterpolator_LinkObject(void)
{
    NiInterpolator_LinkObject();
    return;
}
}   // namespace ns_NiBSplineInterpolator_LinkObject

// @f4 0x141c55a80
namespace ns_NiBSplineInterpolator_RegisterStreamables {
struct Object;
class Type1_20;
class Type2_28;

struct Object
{
	char pad00[0x20];
	Type1_20* p20;
	Type2_28* p28;
};

class Type1_20
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29(unsigned __int64);
};

class Type2_28
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29(unsigned __int64);
};

unsigned char NiInterpolator_RegisterStreamables();

unsigned char NiBSplineInterpolator_RegisterStreamables(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned char r0 = NiInterpolator_RegisterStreamables();
	if (!(unsigned char)r0)
	{
	return (unsigned char)r0;
	}
	Type1_20* v0 = apThis->p20;
	if (v0)
	{
	v0->V29(auiArg1);
	}
	Type2_28* v1 = apThis->p28;
	if (v1)
	{
	v1->V29(auiArg1);
	}
	return 1;
}
}   // namespace ns_NiBSplineInterpolator_RegisterStreamables

// @f4 0x141c55af0
namespace ns_NiBSplineInterpolator_SaveBinary {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class SplineBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t bytesDone;  // 08
};

// src: Gamebryo (NiStream: slot 11 saves an object's link ID; its input stream at +0x398, output stream at +0x3A0)
class SplineStream {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10();
    virtual void SaveLinkID(const void* object);   // slot 11

    uint8_t unk008[0x390];
    SplineBinaryStream* input;    // 398
    SplineBinaryStream* output;   // 3A0
};

// src: modding community (NiStreamSaveBinary, inlined)
template <class T>
inline void SplineSaveBinary(SplineStream& stream, const T& value)
{
    SplineBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

// src: RTTI (.?AVNiBSplineInterpolator@@); the fields this function streams
struct NiBSplineInterpolatorStreamView {
    uint8_t unk00[0x18];
    float startTime;      // 18
    float endTime;        // 1C
    void* splineData;     // 20
    void* basisData;      // 28
};

void NiInterpolator_SaveBinary(NiBSplineInterpolatorStreamView* interpolator, SplineStream& stream);  // NiInterpolator::SaveBinary

// src: RTTI (slot 30 of NiBSplineInterpolator's vtable) and Gamebryo (NiBSplineInterpolator::SaveBinary): the base
// interpolator, the start and end times, then the links to the spline data and the basis data.
void SaveBinary(NiBSplineInterpolatorStreamView* interpolator, SplineStream& stream)
{
    NiInterpolator_SaveBinary(interpolator, stream);
    SplineSaveBinary(stream, interpolator->startTime);
    SplineSaveBinary(stream, interpolator->endTime);
    stream.SaveLinkID(interpolator->splineData);
    stream.SaveLinkID(interpolator->basisData);
}
}   // namespace ns_NiBSplineInterpolator_SaveBinary

// @f4 0x141c55c40
namespace ns_NiBSplineInterpolator_dtor {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiObject_Stub
{
public:
    virtual ~NiObject_Stub();
    char pad[8];
};

struct NiRefObj
{
    virtual ~NiRefObj();
    virtual void DeleteThis();
    volatile long refCount;
};

template <class T>
struct NiPtr
{
    T* p;
    NiPtr() throw() : p(0) {}
    ~NiPtr() throw()
    {
        T* object = p;
        if (object && AtomicDecrement(&object->refCount) == 0)
            object->DeleteThis();
    }
};

class NiBSplineData : public NiRefObj {};
class NiBSplineBasisData : public NiRefObj {};

// src: RTTI
class NiInterpolator_dtor_ : public NiObject_Stub
{
public:
    virtual ~NiInterpolator_dtor_();
    char pad2[8];
};

// src: PC_PDB_2019 0x141c55c40
class NiBSplineInterpolator : public NiInterpolator_dtor_
{
public:
    virtual ~NiBSplineInterpolator();

    float m_fStartTime;
    float m_fEndTime;
    NiPtr<NiBSplineData> m_spData;
    NiPtr<NiBSplineBasisData> m_spBasisData;
};

NiBSplineInterpolator::~NiBSplineInterpolator()
{
}
}   // namespace ns_NiBSplineInterpolator_dtor

// @f4 0x141c55ca0
namespace ns_NiBSplineInterpolator_GetControlPointCount {
typedef uint64_t (*StoredCallback1)(uint64_t);
typedef uint64_t (*StoredCallback2)(uint64_t, uint64_t);
uint64_t NiBSplineBasisData_GetDegree3Basis(uint64_t);

uint32_t NiBSplineInterpolator_GetControlPointCount(int64_t *argument1,uint16_t argument2)

{
  uint16_t value1;
  int value2;
  uint32_t *value3;

  value1 = (uint16_t)((*reinterpret_cast<const StoredCallback1*>((*argument1 + 0x1e0)))((uint64_t)(argument1)));
  if ((argument2 < value1) && (argument1[4] != 0)) {
    value2 = (int)((*reinterpret_cast<const StoredCallback2*>((*argument1 + 0x218)))((uint64_t)(argument1), (uint64_t)(argument2)));
    if (value2 != 0xffff) {
      value3 = (uint32_t *)NiBSplineBasisData_GetDegree3Basis((uint64_t)(argument1[5]));
      return *value3;
    }
  }
  return 0;
}
}   // namespace ns_NiBSplineInterpolator_GetControlPointCount

// @f4 0x141c55d10
namespace ns_NiBSplineInterpolator_UsesCompressedControlPoints {
class NiBSplineColorInterpolator;

bool NiBSplineInterpolator_UsesCompressedControlPoints(const NiBSplineColorInterpolator*)
{
    return false;
}
}   // namespace ns_NiBSplineInterpolator_UsesCompressedControlPoints

// @f4 0x141c55d20
namespace ns_NiBSplineInterpolator_GetAllocatedSize {
// src: PC_PDB_2019 0x141c55d20
class NiBSplineInterpolator
{
private:
    // src: Virtual slot order inferred from the calls below.
    virtual void UnidentifiedVirtualSlot00();
    virtual void UnidentifiedVirtualSlot01();
    virtual void UnidentifiedVirtualSlot02();
    virtual void UnidentifiedVirtualSlot03();
    virtual void UnidentifiedVirtualSlot04();
    virtual void UnidentifiedVirtualSlot05();
    virtual void UnidentifiedVirtualSlot06();
    virtual void UnidentifiedVirtualSlot07();
    virtual void UnidentifiedVirtualSlot08();
    virtual void UnidentifiedVirtualSlot09();
    virtual void UnidentifiedVirtualSlot10();
    virtual void UnidentifiedVirtualSlot11();
    virtual void UnidentifiedVirtualSlot12();
    virtual void UnidentifiedVirtualSlot13();
    virtual void UnidentifiedVirtualSlot14();
    virtual void UnidentifiedVirtualSlot15();
    virtual void UnidentifiedVirtualSlot16();
    virtual void UnidentifiedVirtualSlot17();
    virtual void UnidentifiedVirtualSlot18();
    virtual void UnidentifiedVirtualSlot19();
    virtual void UnidentifiedVirtualSlot20();
    virtual void UnidentifiedVirtualSlot21();
    virtual void UnidentifiedVirtualSlot22();
    virtual void UnidentifiedVirtualSlot23();
    virtual void UnidentifiedVirtualSlot24();
    virtual void UnidentifiedVirtualSlot25();
    virtual void UnidentifiedVirtualSlot26();
    virtual void UnidentifiedVirtualSlot27();
    virtual void UnidentifiedVirtualSlot28();
    virtual void UnidentifiedVirtualSlot29();
    virtual void UnidentifiedVirtualSlot30();
    virtual void UnidentifiedVirtualSlot31();
    virtual void UnidentifiedVirtualSlot32();
    virtual void UnidentifiedVirtualSlot33();
    virtual void UnidentifiedVirtualSlot34();
    virtual void UnidentifiedVirtualSlot35();
    virtual void UnidentifiedVirtualSlot36();
    virtual void UnidentifiedVirtualSlot37();
    virtual void UnidentifiedVirtualSlot38();
    virtual void UnidentifiedVirtualSlot39();
    virtual void UnidentifiedVirtualSlot40();
    virtual void UnidentifiedVirtualSlot41();
    virtual void UnidentifiedVirtualSlot42();
    virtual void UnidentifiedVirtualSlot43();
    virtual void UnidentifiedVirtualSlot44();
    virtual void UnidentifiedVirtualSlot45();
    virtual void UnidentifiedVirtualSlot46();
    virtual void UnidentifiedVirtualSlot47();
    virtual void UnidentifiedVirtualSlot48();
    virtual void UnidentifiedVirtualSlot49();
    virtual void UnidentifiedVirtualSlot50();
    virtual void UnidentifiedVirtualSlot51();
    virtual void UnidentifiedVirtualSlot52();
    virtual void UnidentifiedVirtualSlot53();
    virtual void UnidentifiedVirtualSlot54();
    virtual void UnidentifiedVirtualSlot55();
    virtual void UnidentifiedVirtualSlot56();
    virtual void UnidentifiedVirtualSlot57();
    virtual void UnidentifiedVirtualSlot58();
    virtual void UnidentifiedVirtualSlot59();
    virtual void UnidentifiedVirtualSlot60();

    // src: Reasoned names for the factors in the channel size.
    virtual unsigned int GetControlPointDimension(unsigned short usChannel) const;
    virtual unsigned int GetControlPointCount(unsigned short usChannel) const;

    virtual void UnidentifiedVirtualSlot63();
    virtual void UnidentifiedVirtualSlot64();

    // src: Reasoned name for the choice of control point storage.
    virtual bool IsCompressed() const;

public:
    virtual unsigned int GetAllocatedSize(unsigned short usChannel) const;
};

// src: PC_PDB_2019 0x141c55d20
unsigned int NiBSplineInterpolator::GetAllocatedSize(unsigned short usChannel) const
{
    if (IsCompressed())
    {
        return static_cast<unsigned int>(sizeof(short) * (GetControlPointCount(usChannel) * GetControlPointDimension(usChannel)));
    }

    return static_cast<unsigned int>(sizeof(float) * (GetControlPointCount(usChannel) * GetControlPointDimension(usChannel)));
}
}   // namespace ns_NiBSplineInterpolator_GetAllocatedSize

// @f4 0x141c55dc0
namespace ns_NiBSplineInterpolator_Collapse {
class NiBSplineColorInterpolator;

void NiBSplineInterpolator_Collapse(NiBSplineColorInterpolator*)
{
}
}   // namespace ns_NiBSplineInterpolator_Collapse

// @f4 0x141c55dd0
namespace ns_NiBSplineInterpolator_GetData {
struct Self {
    long long unk00, unk08, unk10, unk18;
    long long value;
};

// src: reasoned - trivial 8-byte field getter at offset 0x20
long long NiBSplineInterpolator_GetData(Self* self)
{
    return self->value;
}
}   // namespace ns_NiBSplineInterpolator_GetData

// @f4 0x141c55de0
namespace ns_NiBSplineInterpolator_SetData {
// The engine's reference-counted base: a private stand-in.
// src: PDB 1.10.155 (class name, member names)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    uint32_t IncRefCount() { return _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    uint32_t DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0)
        {
            DeleteThis();
        }
        return newRefCount;
    }

    uint32_t m_uiRefCount;
};

// The engine's counted pointer: a private stand-in. It releases its object through its own Release member.
// src: PDB 1.10.155 (class name, member names, Acquire, Release and their parameter name)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(NULL) {}
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        if (m_pObject)
        {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer() { Release(m_pObject); }

    T* Acquire(T* apObject)
    {
        if (apObject)
        {
            apObject->IncRefCount();
        }
        return apObject;
    }
    void Release(T* apObject)
    {
        if (apObject)
        {
            apObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOld);
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

struct NiBSplineInterpolator;
class NiBSplineData;
class NiBSplineBasisData;

struct NiBSplineInterpolator
{
    void SetData(NiBSplineData*, NiBSplineBasisData*);

    uint8_t unknown000[0x20];
    NiPointer<NiBSplineData> m_spData;
    NiPointer<NiBSplineBasisData> m_spBasisData;
};

class NiBSplineData : public NiRefObject
{
public:
};

class NiBSplineBasisData : public NiRefObject
{
public:
};

// src: PC_PDB_2019 0x141c55de0 (function name)
// src: PDB 1.10.155 (parameter names, class names, member names, member types)
void NiBSplineInterpolator::SetData(NiBSplineData* data, NiBSplineBasisData* basisData)
{
    this->m_spData = data;
    this->m_spBasisData = basisData;
}
}   // namespace ns_NiBSplineInterpolator_SetData

// @f4 0x141c55e90
namespace ns_NiBSplineInterpolator_GuaranteeTimeRange {
class NiBSplineColorInterpolator;

void NiBSplineInterpolator_GuaranteeTimeRange(NiBSplineColorInterpolator*)
{
}
}   // namespace ns_NiBSplineInterpolator_GuaranteeTimeRange

// @f4 0x141c55ea0
namespace ns_NiBSplineInterpolator_GetSequenceInterpolator {
class NiBSplineColorInterpolator;

int NiBSplineInterpolator_GetSequenceInterpolator(const NiBSplineColorInterpolator*)
{
    return 0;
}
}   // namespace ns_NiBSplineInterpolator_GetSequenceInterpolator

// @f4 0x141c55eb0
namespace ns_NiBSplineInterpolator_ctor {
void NiInterpolator_ctor(void* self);

extern char NiBSplineInterpolator_vftable;

struct Object {
    void* vtable;
    long refCount;
};

// src: RTTI
struct NiBSplineInterpolator {
    void* vtable;
    char unk08[0x10];
    float minValue;
    float maxValue;
    Object* first;
    Object* second;
};

NiBSplineInterpolator* NiBSplineInterpolator_ctor(NiBSplineInterpolator* self, Object* first, Object* second)
{
    NiInterpolator_ctor(self);
    self->vtable = &NiBSplineInterpolator_vftable;
    self->minValue = 3.402823466e+38f;
    self->maxValue = -3.402823466e+38f;
    self->first = first;
    if (first)
        _InterlockedIncrement(&first->refCount);
    self->second = second;
    if (second)
        _InterlockedIncrement(&second->refCount);
    return self;
}
}   // namespace ns_NiBSplineInterpolator_ctor

// @f4 0x141c55f20
namespace ns_NiBSplineInterpolator_GetActiveTimeRangeImpl {
struct Object;
struct Arg1;
struct Arg2;

struct Object
{
	char pad00[0x18];
	unsigned int u18;
	unsigned int u1c;
};

struct Arg1
{
	unsigned int u0;
};

struct Arg2
{
	unsigned int u0;
};

void NiBSplineInterpolator_GetActiveTimeRangeImpl(Object* apThis, Arg1* apArg1, Arg2* apArg2)
{
	apArg1->u0 = apThis->u18;
	unsigned int v0 = apThis->u1c;
	apArg2->u0 = v0;
}
}   // namespace ns_NiBSplineInterpolator_GetActiveTimeRangeImpl

// @f4 0x141c55f30
namespace ns_NiPointer_NiBSplineBasisData_ctor {
struct RefObject
{
    void* m_vtable;
    long m_refCount;
};

RefObject** NiPointer_NiBSplineBasisData_ctor(RefObject** slot, RefObject* object)
{
    *slot = object;
    if (object)
        _InterlockedIncrement(&object->m_refCount);
    return slot;
}
}   // namespace ns_NiPointer_NiBSplineBasisData_ctor

// @f4 0x141c55f50
namespace ns_NiPointer_NiBSplineData_ctor {
struct RefObj { void* vt; volatile long refCount; };
struct RefCountedPtr { RefObj* p; RefCountedPtr(RefObj* o); };
RefCountedPtr::RefCountedPtr(RefObj* o) : p(o) { if (p) _InterlockedIncrement(&p->refCount); }
}   // namespace ns_NiPointer_NiBSplineData_ctor

// @f4 0x141c55f70
namespace ns_NiPointer_NiBSplineBasisData_dtor {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void NiPointer_NiBSplineBasisData_dtor(RefCounted** apObject)
{
	RefCounted* pObject = *apObject;
	if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
		pObject->DeleteThis();
}
}   // namespace ns_NiPointer_NiBSplineBasisData_dtor

// @f4 0x141c55f90
namespace ns_NiPointer_NiBSplineData_dtor {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void NiPointer_NiBSplineData_dtor(RefCounted** apObject)
{
	RefCounted* pObject = *apObject;
	if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
		pObject->DeleteThis();
}
}   // namespace ns_NiPointer_NiBSplineData_dtor

// @f4 0x141c55fb0
namespace ns_NiPointer_NiBSplineBasisData_operator_assign {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_NiBSplineBasisData_operator_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_NiBSplineBasisData_operator_assign

// @f4 0x141c55ff0
namespace ns_NiPointer_NiBSplineData_operator_assign_NiPointer_NiBSplineData {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_NiBSplineData_operator_assign_NiPointer_NiBSplineData(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace ns_NiPointer_NiBSplineData_operator_assign_NiPointer_NiBSplineData

// @f4 0x141c56050
namespace ns_NiBSplineInterpolator_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    Object3* m20; // +0x20
    Object2* m28; // +0x28
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char NiBSplineInterpolator_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* NiInterpolator_dtor(void*);

void* NiBSplineInterpolator_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = NiBSplineInterpolator_vftable;
    if (apArg1->m28 != 0)
    {
        Object2* value = apArg1->m28;
        long count0 = _InterlockedDecrement((long*)&apArg1->m28->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    if (apArg1->m20 != 0)
    {
        Object3* value3 = apArg1->m20;
        if (_InterlockedDecrement((long*)&apArg1->m20->m8) == 0)
        {
            value3->vf1();
        }
    }
    NiInterpolator_dtor(apArg1);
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
}   // namespace ns_NiBSplineInterpolator_scalar_deleting_dtor

// @f4 0x141c56110
namespace ns_NiBSplineInterpolator_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiBSplineInterpolator_ms_RTTI;

class NiBSplineInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBSplineInterpolator::GetRTTI() const
{
    return &NiBSplineInterpolator_ms_RTTI;
}
}   // namespace ns_NiBSplineInterpolator_GetRTTI

// @f4 0x141c56120
namespace ns_NiPointer_NiBSplineBasisData_Release {
// NiPointer_NiBSplineBasisData_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object {
    uint64_t unk00;  // 00

    void NiPointer_NiBSplineBasisData_Release(Inner* a_object);
};

void Object::NiPointer_NiBSplineBasisData_Release(Inner* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace ns_NiPointer_NiBSplineBasisData_Release

// @f4 0x142af2310
namespace ns_init_NiBSplineInterpolator_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBSplineInterpolator_ms_RTTI;
extern TypeInfo NiInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBSplineInterpolator type by name.  src: STRING "NiBSplineInterpolator"
void init_NiBSplineInterpolator_ms_RTTI()
{
    NiRTTI_ctor(&NiBSplineInterpolator_ms_RTTI, "NiBSplineInterpolator", &NiInterpolator_ms_RTTI);
}
}   // namespace ns_init_NiBSplineInterpolator_ms_RTTI
