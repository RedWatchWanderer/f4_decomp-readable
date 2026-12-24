// Functions of Havok/behavior/custom/modifier/bspassbytargettrigger/BSPassByTargetTriggerModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141f71630
namespace ns_hkMath_quadReciprocalSquareRoot_BSPassByTargetTriggerModifier {
struct Vector4
{
    __m128 value;
};

// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 hkMath_quadReciprocalSquareRoot_BSPassByTargetTriggerModifier(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}
}   // namespace ns_hkMath_quadReciprocalSquareRoot_BSPassByTargetTriggerModifier

// @f4 0x141f71660
namespace ns_BSPassByTargetTriggerModifier_ctor_void {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    __int64 m30; // +0x30
    uint8_t pad38[0x18];
    unsigned char m50; // +0x50
    uint8_t pad51[0xf];
    __m128 m60; // +0x60
    int m70; // +0x70
    uint8_t pad74[0xc];
    __m128 m80; // +0x80
    unsigned int m90; // +0x90
    uint8_t pad94[0x4];
    void* m98; // +0x98
    unsigned char ma0; // +0xa0
};


extern unsigned char BSPassByTargetTriggerModifier_vftable[];
void hkbNode_ctor_hkbNodeType(void*, int);

void* BSPassByTargetTriggerModifier_ctor_void(Object* apArg1)
{
    hkbNode_ctor_hkbNodeType(apArg1, 0x76);
    apArg1->m50 = 1;
    apArg1->m0 = BSPassByTargetTriggerModifier_vftable;
    apArg1->m60 = _mm_setzero_ps();
    apArg1->m70 = 0;
    (&apArg1->m80)[0] = _mm_setzero_ps();
    apArg1->m98 = 0;
    (&apArg1->m90)[0] = 0xffffffff;
    apArg1->m30 |= 1;
    (&apArg1->ma0)[0] = 1;
    return apArg1;
}
}   // namespace ns_BSPassByTargetTriggerModifier_ctor_void

// @f4 0x141f716c0
namespace ns_BSPassByTargetTriggerModifier_ctor_hkFinishLoadedObjectFlag {
// The modifier's virtual table.  src: reasoned name
extern "C" char BSPassByTargetTriggerModifier_vftable[];

// Initialises the base modifier.  src: reasoned name
extern "C" void hkbNode_ctor_hkFinishLoadedObjectFlag(void* aSelf, int a2);

// The mode passed by value.  src: reasoned name
struct IntRef
{
    int m_value;  // 0x00
};

// The modifier object.  src: reasoned name
struct Self
{
    void* m_pVtbl;           // 0x00
    char pad008[0x28];
    unsigned long long m_u30; // 0x30
    char pad038[0x0b];
    unsigned char m_b43;      // 0x43
};

// Initialises the modifier.
// src: reasoned name
Self* BSPassByTargetTriggerModifier_ctor_hkFinishLoadedObjectFlag(Self* self, IntRef a2)
{
    hkbNode_ctor_hkFinishLoadedObjectFlag(self, a2.m_value);
    self->m_u30 |= 1;
    self->m_pVtbl = BSPassByTargetTriggerModifier_vftable;
    if (a2.m_value != 0)
        self->m_b43 = 0x76;
    return self;
}
}   // namespace ns_BSPassByTargetTriggerModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f71700
namespace ns_BSPassByTargetTriggerModifier_isValid {
class BSPassByTargetTriggerModifier;

bool BSPassByTargetTriggerModifier_isValid(const BSPassByTargetTriggerModifier*)
{
    return true;
}
}   // namespace ns_BSPassByTargetTriggerModifier_isValid

// @f4 0x141f71710
namespace ns_BSPassByTargetTriggerModifier_cloneNode {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* BSPassByTargetTriggerModifier_ctor_BSPassByTargetTriggerModifier(void* mem, void* arg);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* mem = router->m_heap->blockAlloc(0xb0);
    return mem ? BSPassByTargetTriggerModifier_ctor_BSPassByTargetTriggerModifier(mem, arg) : 0;
}
}   // namespace ns_BSPassByTargetTriggerModifier_cloneNode

// @f4 0x141f71760
namespace ns_BSPassByTargetTriggerModifier_activate {
// src: REASONED sets the field to the observed constant.
void SetByteAtA0To1(uint8_t* fields) {
    fields[160] = 0x1;
}
}   // namespace ns_BSPassByTargetTriggerModifier_activate

// @f4 0x141f71a20
namespace ns_BSPassByTargetTriggerModifier_ctor_BSPassByTargetTriggerModifier {
typedef volatile long vlong;
typedef volatile uint16_t vu16;

// The target is the protected copy constructor of BSPassByTargetTriggerModifier.
// src: RTTI / vtable symbols in the executable; the base copy ctor is hkbNode_ctor_hkbNode.

class hkbNode {
public:
    virtual void nodeVirtual();
protected:
    hkbNode(const hkbNode& other);
    unsigned char _nodeReserved[0x28];
    uint64_t m_nodeFlags;
    unsigned char _nodeTail[0x18];
};

class hkbModifier : public hkbNode {
public:
    hkbModifier(const hkbModifier& other) : hkbNode(other), m_enabled(other.m_enabled) {}
protected:
    unsigned char m_enabled;
    unsigned char _modReserved[7];
};

struct RefCountedObject {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void releaseRef();
    vu16 m_count;
    uint16_t m_flags;
};

struct SmartPtr {
    RefCountedObject* m_ptr;
};

class BSPassByTargetTriggerModifier : public hkbModifier {
protected:
    BSPassByTargetTriggerModifier(const BSPassByTargetTriggerModifier& other);
private:
    unsigned char _pad58[8];
    __m128 m_vec60;
    uint32_t m_dword70;
    unsigned char _pad74[12];
    __m128 m_vec80;
    uint32_t m_dword90;
    unsigned char _pad94[4];
    SmartPtr m_ptr98;
    unsigned char m_byteA0;
};

BSPassByTargetTriggerModifier::BSPassByTargetTriggerModifier(const BSPassByTargetTriggerModifier& other)
    : hkbModifier(other)
{
    m_vec60 = other.m_vec60;
    m_dword70 = other.m_dword70;
    m_vec80 = other.m_vec80;
    m_dword90 = other.m_dword90;
    m_ptr98.m_ptr = 0;

    RefCountedObject* src = other.m_ptr98.m_ptr;
    if (src && src->m_flags != 0) {
        for (;;) {
            uint32_t oldVal = *(vlong*)&src->m_count;
            uint32_t newVal = oldVal ^ (((oldVal + 1) ^ oldVal) & 0xffffu);
            if (_InterlockedCompareExchange((vlong*)&src->m_count, (long)newVal, (long)oldVal) == (long)oldVal)
                break;
        }
    }
    RefCountedObject* dst = m_ptr98.m_ptr;
    if (dst && dst->m_flags) {
        for (;;) {
            uint32_t oldVal = *(vlong*)&dst->m_count;
            uint32_t newVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xffffu);
            if (_InterlockedCompareExchange((vlong*)&dst->m_count, (long)newVal, (long)oldVal) == (long)oldVal) {
                if ((uint16_t)newVal == 0)
                    dst->releaseRef();
                break;
            }
        }
    }
    m_ptr98.m_ptr = src;

    m_byteA0 = other.m_byteA0;
    m_nodeFlags |= 1;
}
}   // namespace ns_BSPassByTargetTriggerModifier_ctor_BSPassByTargetTriggerModifier

// @f4 0x141f71b30
namespace ns_BSPassByTargetTriggerModifier_dtor {
class Shared
{
public:
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void Destroy();

	union
	{
		volatile long state;        // 0x08
		struct
		{
			uint16_t count;
			uint16_t extra;
		};
	};

	void Release() throw()
	{
		if (extra)
		{
			long old, desired;
			do
			{
				old = state;
				desired = old ^ (((old - 1) ^ old) & 0xffff);
			} while (_InterlockedCompareExchange(&state, desired, old) != old);
			if ((uint16_t)desired == 0)
				Destroy();
		}
	}
};

struct Holder
{
	char pad00[0x98];
	Shared* shared;   // 0x98
};

void hkbNode_dtor(Holder* self) throw();

void BSPassByTargetTriggerModifier_dtor(Holder* self)
{
	Shared* s = self->shared;
	if (s)
		s->Release();
	self->shared = 0;
	hkbNode_dtor(self);
}
}   // namespace ns_BSPassByTargetTriggerModifier_dtor

// @f4 0x141f71b90
namespace ns_BSPassByTargetTriggerModifier_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* BSPassByTargetTriggerModifier_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_BSPassByTargetTriggerModifier_operator_new

// @f4 0x141f71bc0
namespace ns_BSPassByTargetTriggerModifier_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void BSPassByTargetTriggerModifier_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_BSPassByTargetTriggerModifier_operator_delete
