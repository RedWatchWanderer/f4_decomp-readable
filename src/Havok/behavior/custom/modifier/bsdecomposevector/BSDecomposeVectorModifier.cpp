// Functions of Havok/behavior/custom/modifier/bsdecomposevector/BSDecomposeVectorModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <emmintrin.h>
#include <stdint.h>
#include <atomic>
#include <xmmintrin.h>

// @f4 0x141f64fa0
namespace ns_BSDecomposeVectorModifier_ctor {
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
    void* m70; // +0x70
    void* m78; // +0x78
};


extern unsigned char BSDecomposeVectorModifier_vftable[];
void hkbNode_ctor_hkbNodeType(void*, int);

void* BSDecomposeVectorModifier_ctor(Object* apArg1)
{
    hkbNode_ctor_hkbNodeType(apArg1, 0x69);
    apArg1->m50 = 1;
    apArg1->m0 = BSDecomposeVectorModifier_vftable;
    (&apArg1->m60)[0] = _mm_setzero_ps();
    apArg1->m70 = 0;
    apArg1->m30 |= 2;
    (&apArg1->m78)[0] = 0;
    return apArg1;
}
}   // namespace ns_BSDecomposeVectorModifier_ctor

// @f4 0x141f64ff0
namespace ns_BSDecomposeVectorModifier_ctor_hkFinishLoadedObjectFlag {
// src: RTTI (??_7BSDecomposeVectorModifier@@6B@ at BSDecomposeVectorModifier_vftable, the vtable installed here).
extern const void* const BSDecomposeVectorModifier_vftable;

// hkbModifier as far as this constructor touches it: vtable, the node flags at 0x30 and the node type byte at 0x43.
struct HavokModifierBase
{
	const void* const* m_vtable;  // 00
	uint64_t m_unk08;             // 08
	uint64_t m_unk10;             // 10
	uint64_t m_unk18;             // 18
	uint32_t m_unk20;             // 20
	uint32_t m_unk24;             // 24
	uint64_t m_unk28;             // 28
	uint64_t m_flags;             // 30
	uint64_t m_unk38;             // 38
	uint8_t m_unk40;              // 40
	uint8_t m_unk41;              // 41
	uint8_t m_unk42;              // 42
	uint8_t m_type;               // 43
};

// hkFinishLoadingFlag: Havok's finish-loading constructor tag (m_finishing is non-zero when an object loaded in place
// is being finished).
struct HavokFinishLoadingFlag
{
	int m_finishing;  // 00
};

// The base constructor taking the finish-loading flag.
void hkbNode_ctor_hkFinishLoadedObjectFlag(HavokModifierBase* a_modifier, HavokFinishLoadingFlag a_flag);

// BSDecomposeVectorModifier: the modifier with nothing of its own touched here.
struct DecomposeVectorModifier : HavokModifierBase
{
	DecomposeVectorModifier* BSDecomposeVectorModifier_ctor_hkFinishLoadedObjectFlag(HavokFinishLoadingFlag a_flag);
};

// The finish-loading constructor: builds the base, sets this class's flag bits, installs this class's vtable and, when
// finishing, writes the node type.
DecomposeVectorModifier* DecomposeVectorModifier::BSDecomposeVectorModifier_ctor_hkFinishLoadedObjectFlag(HavokFinishLoadingFlag a_flag)
{
	hkbNode_ctor_hkFinishLoadedObjectFlag(this, a_flag);
	m_flags |= 2;
	m_vtable = &BSDecomposeVectorModifier_vftable;
	if (a_flag.m_finishing)
		m_type = 0x69;
	return this;
}
}   // namespace ns_BSDecomposeVectorModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f65030
namespace ns_BSDecomposeVectorModifier_cloneNode {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* BSDecomposeVectorModifier_ctor_2(void* mem, void* arg);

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
    void* mem = router->m_heap->blockAlloc(0x80);
    return mem ? BSDecomposeVectorModifier_ctor_2(mem, arg) : 0;
}
}   // namespace ns_BSDecomposeVectorModifier_cloneNode

// @f4 0x141f65080
namespace ns_BSDecomposeVectorModifier_update {
// Four floats (a colour or a vector of four).
struct Float4
{
	float m_x;
	float m_y;
	float m_z;
	float m_w;
};

// An object keeping a present and a previous value of four floats.
struct Float4History
{
	uint64_t m_unk00;
	uint64_t m_unk08;
	uint64_t m_unk10;
	uint64_t m_unk18;
	uint64_t m_unk20;
	uint64_t m_unk28;
	uint64_t m_unk30;
	uint64_t m_unk38;
	uint64_t m_unk40;
	uint64_t m_unk48;
	uint64_t m_unk50;
	uint64_t m_unk58;
	Float4 m_current;
	Float4 m_previous;

	void BSDecomposeVectorModifier_update();
};

// Keeps the present value as the previous one.
void Float4History::BSDecomposeVectorModifier_update()
{
	m_previous = m_current;
}
}   // namespace ns_BSDecomposeVectorModifier_update

// @f4 0x141f650a0
namespace ns_BSDecomposeVectorModifier_ctor_2 {
uint64_t hkbNode_ctor();

extern unsigned char hkbModifier_vftable[];
extern unsigned char BSDecomposeVectorModifier_vftable[];

uint64_t BSDecomposeVectorModifier_ctor_2(uint64_t arg1, uint64_t arg2)
{
    hkbNode_ctor();
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(hkbModifier_vftable);
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(arg2 + 0x50);
    *reinterpret_cast<uint8_t*>(arg1 + 0x50) = static_cast<uint8_t>(static_cast<uint32_t>(value3));
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(BSDecomposeVectorModifier_vftable);
    const __m128 value6 = _mm_load_ps(reinterpret_cast<const float*>(arg2 + 0x60));
    _mm_store_ps(reinterpret_cast<float*>(arg1 + 0x60), value6);
    const uint32_t value8 = *reinterpret_cast<const uint32_t*>(arg2 + 0x70);
    *reinterpret_cast<uint32_t*>(arg1 + 0x70) = value8;
    const uint32_t value10 = *reinterpret_cast<const uint32_t*>(arg2 + 0x74);
    *reinterpret_cast<uint32_t*>(arg1 + 0x74) = value10;
    const uint32_t value12 = *reinterpret_cast<const uint32_t*>(arg2 + 0x78);
    *reinterpret_cast<uint32_t*>(arg1 + 0x78) = value12;
    const uint32_t value14 = *reinterpret_cast<const uint32_t*>(arg2 + 0x7c);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x30) | 2);
    *reinterpret_cast<uint32_t*>(arg1 + 0x7c) = value14;
    return arg1;
}
}   // namespace ns_BSDecomposeVectorModifier_ctor_2

// @f4 0x141f65120
namespace ns_BSDecomposeVectorModifier_operator_new {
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
void* BSDecomposeVectorModifier_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_BSDecomposeVectorModifier_operator_new

// @f4 0x141f65150
namespace ns_BSDecomposeVectorModifier_operator_delete {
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
void BSDecomposeVectorModifier_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_BSDecomposeVectorModifier_operator_delete

// @f4 0x141f651a0
namespace ns_BSDecomposeVectorModifier_scalar_deleting_dtor {
void hkbNode_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSDecomposeVectorModifier; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSDecomposeVectorModifier(void* object, uint32_t flags) {
    hkbNode_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 128 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_BSDecomposeVectorModifier_scalar_deleting_dtor
