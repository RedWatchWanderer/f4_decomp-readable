// Functions of Havok/behavior/behavior/transitioneffect/hkbTransitionEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <atomic>
#include <windows.h>

// @f4 0x1419be0a0
namespace ns_hkbTransitionEffect_getEventMode {
int hkbTransitionEffect_getEventMode(int64_t argument1)
{
  if (*(char *)(argument1 + 0x89) == '\0') {
    return (int)*(char *)(argument1 + 0x8a);
  }
  return (int)*(char *)(argument1 + 0x89);
}
}   // namespace ns_hkbTransitionEffect_getEventMode

// @f4 0x1419be4c0
namespace ns_BindingInfo_prepare {
// Sets the object's description (+0x10, 0x50 bytes, 16-aligned) from a copy, then puts back the parts the object
// owns: four pointers and two counts kept elsewhere in the object. Real names unknown.

struct Description
{
    __m128 header;            // 00
    union
    {
        __m128 block1;        // 10
        struct
        {
            void* first;      // 10
            void* second;     // 18
        };
    };
    union
    {
        __m128 block2;        // 20
        struct
        {
            void* third;      // 20
            void* fourth;     // 28
        };
    };
    union
    {
        __m128 block3;        // 30
        struct
        {
            void* unk30;      // 30
            uint32_t firstCount;    // 38
            uint32_t secondCount;   // 3c
        };
    };
    __m128 block4;            // 40
};

struct Owner
{
    void SetDescription(const Description& description);

    char unk00[0x10];
    Description description;   // 10
    char unk60[0x88 - 0x60];
    void* first;            // 88
    char unk90[0x98 - 0x90];
    void* second;           // 98
    char unka0[0xa8 - 0xa0];
    void* third;            // a8
    uint32_t firstCount;    // b0
    void* fourth;           // b8
    uint32_t secondCount;   // c0
};

void Owner::SetDescription(const Description& newDescription)
{
    description = newDescription;
    description.first = first;
    description.second = second;
    description.third = third;
    description.firstCount = firstCount;
    description.fourth = fourth;
    description.secondCount = secondCount;
}
}   // namespace ns_BindingInfo_prepare

// @f4 0x1419be530
namespace ns_hkArray_hkbVariableBindingSet_Binding_hkContainerHeapAllocator_ctor_void {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    int32_t unk08;
    uint32_t unk0c;
};

extern "C" TargetStruct* hkArray_hkbVariableBindingSet_Binding_hkContainerHeapAllocator_ctor_void(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk0c = static_cast<int32_t>(0x80000000);

    return self;
}
}   // namespace ns_hkArray_hkbVariableBindingSet_Binding_hkContainerHeapAllocator_ctor_void

// @f4 0x1419be550
namespace ns_hkArrayBase_hkbVariableBindingSet_Binding_ctor_void {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    int32_t unk08;
    uint32_t unk0c;
};

extern "C" TargetStruct* hkArrayBase_hkbVariableBindingSet_Binding_ctor_void(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk0c = static_cast<int32_t>(0x80000000);

    return self;
}
}   // namespace ns_hkArrayBase_hkbVariableBindingSet_Binding_ctor_void

// @f4 0x1419be570
namespace ns_BindingInfo_ctor {
extern void* BindingInfo_vftable[];extern void* hkbVariableBindingSet_vftable[];struct Array{void* data;unsigned count,capacity;void Init(){data=0;count=0;capacity=0x80000000u;}};struct BasePart{void* vtable;unsigned flags,field0c;void Init(){flags=0xffff0001;vtable=hkbVariableBindingSet_vftable;}};struct Object{void* vtable;unsigned flags08,field0c;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;BasePart part;Array first;int field80;unsigned short field84,field86;Array second,third,fourth,fifth;Object* BindingInfo_ctor();};Object* Object::BindingInfo_ctor(){flags08=0xffff0001;vtable=BindingInfo_vftable;part.Init();first.Init();field80=-1;field84=0;second.Init();third.Init();fourth.Init();fifth.Init();return this;}
}   // namespace ns_BindingInfo_ctor

// @f4 0x1419be610
namespace ns_hkbVariableBindingSet_ctor {
extern "C" uint8_t hkbVariableBindingSet_vftable[];

struct hkbVariableBindingSet {
    void* vftable;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint16_t unk24;
};

extern "C" hkbVariableBindingSet* hkbVariableBindingSet_ctor(hkbVariableBindingSet* self)
{
    self->unk08 = 0xffff0001U;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    void* vt = hkbVariableBindingSet_vftable;
    self->vftable = vt;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->unk1c = 0x80000000U;
    self->unk20 = 0xffffffffU;
    self->unk10 = nullptr;
    self->unk18 = 0;
    self->unk24 = 0;
    return self;
}
}   // namespace ns_hkbVariableBindingSet_ctor

// @f4 0x1419be640
namespace ns_BindingInfo_dtor {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator hkContainerHeapAllocator_s_alloc;
extern void* hkBaseObject_vftable[];
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)hkContainerHeapAllocator_s_alloc.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
struct BaseStorage {unsigned char storage[0x28];void hkbVariableBindingSet_dtor();};
struct ArrayOwner {void** vtable;unsigned char prefix[0x58];BaseStorage base;ArrayStorage d,c,b,a;void BindingInfo_dtor();};
void ArrayOwner::BindingInfo_dtor(){a.release(6);b.release(6);c.release(4);d.release(4);base.hkbVariableBindingSet_dtor();vtable=hkBaseObject_vftable;}
}   // namespace ns_BindingInfo_dtor

// @f4 0x1419be790
namespace ns_BindingInfo_operator_new {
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
void* BindingInfo_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_BindingInfo_operator_new

// @f4 0x1419be7c0
namespace ns_BindingInfo_operator_delete {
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
void BindingInfo_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_BindingInfo_operator_delete

// @f4 0x1419be840
namespace ns_BindingInfo_scalar_deleting_dtor {
void BindingInfo_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BindingInfo; REASONED destroys the object and conditionally releases its storage.
void* DeleteBindingInfo(void* object, uint32_t flags) {
    BindingInfo_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 208 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_BindingInfo_scalar_deleting_dtor
