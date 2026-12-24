// Functions of bshavok/bhkCharRigidBodyController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <emmintrin.h>
#include "havok_base.h"

// @f4 0x141dcd070
namespace ns_hkLocalArray_hknpCharacterRigidBody_ContactPointInfo_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* allocateFromNewSlab(int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return allocateFromNewSlab(numBytes);
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
inline T* hkAllocateStack(int numElements)
{
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// src: RTTI (class key)
class hknpCharacterRigidBody {
public:
    // class key unknown (no RTTI)
    struct ContactPointInfo {
        uint8_t data[0x40];  // src: reasoned (the size the code uses)
    };
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// Reserves room for capacity items on the thread's Havok stack.  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hknpCharacterRigidBody::ContactPointInfo>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hknpCharacterRigidBody::ContactPointInfo>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkLocalArray_hknpCharacterRigidBody_ContactPointInfo_ctor

// @f4 0x141dcd130
namespace ns_bhkCharacterRigidBody_ctor {
class NiObject;
void NiObject_ctor(NiObject* object);

// The base of the scene objects.  src: modding community (base class name)
// Its own constructor is out of line in the game; here it is the one call.
class __declspec(novtable) NiObject {
public:
    NiObject() { NiObject_ctor(this); }

    virtual void Unknown0();

    uint64_t unk08;
};

// How many character rigid bodies have been created.
extern uint32_t bhkCharacterRigidBody_uiCountS;

// The rigid body of a character controller.  src: RTTI
class bhkCharacterRigidBody : public NiObject {
public:
    bhkCharacterRigidBody();

    virtual void Unknown0();

    void* unk10;
};

// src: RTTI (the vtable this constructor installs)
bhkCharacterRigidBody::bhkCharacterRigidBody() : unk10(0)
{
    ++bhkCharacterRigidBody_uiCountS;
}
}   // namespace ns_bhkCharacterRigidBody_ctor

// @f4 0x141dcd160
namespace ns_bhkCharacterRigidBodyCinfo_ctor {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void hknpCharacterRigidBodyCinfo_ctor_void(ConstructedObject* object);

extern const char bhkCharacterRigidBodyCinfo_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* bhkCharacterRigidBodyCinfo_ctor(ConstructedObject* object)
{
    hknpCharacterRigidBodyCinfo_ctor_void(object);
    object->vtable = &bhkCharacterRigidBodyCinfo_vftable;
    return object;
}
}   // namespace ns_bhkCharacterRigidBodyCinfo_ctor

// @f4 0x141dcd1c0
namespace ns_hkLocalArray_hknpCharacterRigidBody_ContactPointInfo_dtor {
struct SolverBlock
{
    float coefficients[16];
};

struct ScratchSlab;

struct ThreadScratchAllocator
{
    void** dispatch;
    ScratchSlab* activeSlab;
    int32_t smallAllocationLimit;
    char* cursor;
    char* slabLimit;
    char* slabStart;
};

struct HeapAllocator
{
    virtual ~HeapAllocator();
    virtual void* BlockAllocate(int32_t bytes);
    virtual void BlockFree(void* memory, int32_t bytes);
    virtual void* BufferAllocate(int32_t& bytes);
    virtual void BufferFree(void* memory, int32_t bytes);
};

extern unsigned long hkMemoryRouter_s_memoryRouter;
extern HeapAllocator hkContainerHeapAllocator_s_alloc;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
void hkLifoAllocator_slowBlockFree(ThreadScratchAllocator* allocator, char* memory, int32_t bytes);

struct SolverBuffer
{
    SolverBlock* blocks;
    int32_t count;
    int32_t capacityAndFlags;
    SolverBlock* scratchBlocks;
    int32_t scratchCount;

    void hkLocalArray_hknpCharacterRigidBody_ContactPointInfo_dtor();
};

void SolverBuffer::hkLocalArray_hknpCharacterRigidBody_ContactPointInfo_dtor()
{
    SolverBlock* scratch = scratchBlocks;
    if (scratch == blocks)
        count = 0;

    const int32_t bytes = (scratchCount * static_cast<int32_t>(sizeof(SolverBlock)) + 127) & ~127;
    ThreadScratchAllocator* allocator = static_cast<ThreadScratchAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    const int32_t alignedBytes = (bytes + 15) & ~15;
    char* memory = reinterpret_cast<char*>(scratch);
    if (bytes <= allocator->smallAllocationLimit && memory + alignedBytes == allocator->cursor && allocator->slabStart != memory)
        allocator->cursor = memory;
    else
        hkLifoAllocator_slowBlockFree(allocator, memory, alignedBytes);

    const int32_t capacity = capacityAndFlags;
    count = 0;
    if (capacity >= 0)
    {
        HeapAllocator* heap = &hkContainerHeapAllocator_s_alloc;
        heap->BufferFree(blocks, (capacity & 0x3fffffff) * sizeof(SolverBlock));
    }
    blocks = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkLocalArray_hknpCharacterRigidBody_ContactPointInfo_dtor

// @f4 0x141dcd2a0
namespace ns_hkSignal2_MemberSlot_operator_new_bhkCharRigidBodyController {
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

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkSignal2_MemberSlot_operator_new_bhkCharRigidBodyController()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x28);
}
}   // namespace ns_hkSignal2_MemberSlot_operator_new_bhkCharRigidBodyController

// @f4 0x141dcd2d0
namespace ns_hkSignal2_MemberSlot_operator_delete_bhkCharRigidBodyController {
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal2_MemberSlot_operator_delete_bhkCharRigidBodyController(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x28);
    }
}
}   // namespace ns_hkSignal2_MemberSlot_operator_delete_bhkCharRigidBodyController

// @f4 0x141dcd310
namespace ns_bhkCharRigidBodyController_operator_delete {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void bhkCharRigidBodyController_operator_delete(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, true);
}
}   // namespace ns_bhkCharRigidBodyController_operator_delete

// @f4 0x141dcd350
namespace ns_hknpCharacterRigidBodyListener_operator_delete {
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
void hknpCharacterRigidBodyListener_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hknpCharacterRigidBodyListener_operator_delete

// @f4 0x141dcd3d0
namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_bhkCharRigidBodyController {
extern const void* const hkSlot_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI MemberSlotOfbhkCharRigidBodyController; REASONED destroys the object and conditionally releases its storage.
void* DeleteMemberSlotOfbhkCharRigidBodyController(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkSlot_vftable;
    if (flags & 1) {
        const uint32_t size = 40;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_bhkCharRigidBodyController

// @f4 0x141dcd410
namespace ns_bhkCharRigidBodyController_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void bhkCharRigidBodyController_dtor(void*, int);

void* bhkCharRigidBodyController_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bhkCharRigidBodyController_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}
}   // namespace ns_bhkCharRigidBodyController_scalar_deleting_dtor

// @f4 0x141dcd470
namespace ns_bhkCharRigidBodyControllerCinfo_scalar_deleting_dtor {
// A rigid body controller setup with two vtables.  src: RTTI
struct RigidBodyControllerCinfo {
    void* vtbl;             // 0x000
    unsigned char pad008[0x98];  // 0x008
    void* vtblA0;           // 0x0a0
};

extern "C" void* bhkCharRigidBodyControllerCinfo_vftable;  // ??_7bhkCharRigidBodyControllerCinfo@@6B@
extern "C" void* hkBaseObject_vftable;  // ??_7hkBaseObject@@6B@
extern "C" void bhkCharacterControllerCinfo_dtor(RigidBodyControllerCinfo* self);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(void* once, void* state);
extern "C" void MemoryManager_Deallocate(void* manager, void* memory, bool zero);

// Scalar deleting destructor of the controller setup.  src: RTTI
void* bhkCharRigidBodyControllerCinfo_scalar_deleting_dtor(RigidBodyControllerCinfo* self, unsigned int flags)
{
    self->vtbl = &bhkCharRigidBodyControllerCinfo_vftable;
    self->vtblA0 = &hkBaseObject_vftable;
    bhkCharacterControllerCinfo_dtor(self);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, true);
    }
    return self;
}
}   // namespace ns_bhkCharRigidBodyControllerCinfo_scalar_deleting_dtor

// @f4 0x141dcd4e0
namespace ns_bhkCharacterRigidBody_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void bhkCharacterRigidBody_dtor(void*, int);

void* bhkCharacterRigidBody_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bhkCharacterRigidBody_dtor(apArg1, apArg2);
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
}   // namespace ns_bhkCharacterRigidBody_scalar_deleting_dtor

// @f4 0x141dcd540
namespace ns_bhkCharacterRigidBodyCinfo_scalar_deleting_dtor {
extern "C" unsigned int hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned int index);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator() {}
    virtual void deallocate(void* object) = 0;
    virtual void allocate(void* object, unsigned int size) = 0;
};

struct hkThreadMemory {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* allocator;
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
    uint16_t unk08;
    uint16_t count;

    hkBaseObject(unsigned char initialize);
};

// src: RTTI (hkBaseObject vftable stored in the constructor)
hkBaseObject::hkBaseObject(unsigned char initialize)
{
    if (initialize & 1) {
        unsigned int size = 0xa0;
        if (count != 0xffff) {
            size = count;
        }
        hkThreadMemory* memory = static_cast<hkThreadMemory*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        hkMemoryAllocator* allocator = memory->allocator;
        allocator->allocate(this, size);
    }
}
}   // namespace ns_bhkCharacterRigidBodyCinfo_scalar_deleting_dtor

// @f4 0x141dcd5a0
namespace ns_hknpCharacterRigidBodyListener_scalar_deleting_dtor {
extern "C" void* (__stdcall* imp_TlsGetValue)(unsigned long dwTlsIndex);   // TlsGetValue import
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(imp_TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* m_heap;   // 58
};
template <typename T>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
class hkBaseObject { public: virtual ~hkBaseObject() {} };
class hkReferencedObject : public hkBaseObject {
public:
    static void operator delete(void* p, size_t nbytes) {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, b->m_memSize == 0xffff ? static_cast<int>(nbytes) : b->m_memSize);
    }
    uint16_t m_referenceCount;   // 08
    uint16_t m_memSize;          // 0a
    uint32_t m_pad0c;
};
class __declspec(novtable) hknpCharacterRigidBodyListener : public hkReferencedObject {
public:
    virtual ~hknpCharacterRigidBodyListener() {}
    void* hknpCharacterRigidBodyListener_scalar_deleting_dtor(unsigned flags);   // scalar deleting destructor
};

// unnamed: hknpCharacterRigidBodyListener scalar deleting destructor
void* hknpCharacterRigidBodyListener::hknpCharacterRigidBodyListener_scalar_deleting_dtor(unsigned flags) {
    this->hknpCharacterRigidBodyListener::~hknpCharacterRigidBodyListener();
    if (flags & 1)
        hknpCharacterRigidBodyListener::operator delete(this, sizeof(hknpCharacterRigidBodyListener));
    return this;
}
}   // namespace ns_hknpCharacterRigidBodyListener_scalar_deleting_dtor

// @f4 0x141dcd610
namespace ns_BSTArray_Add_bhkCharRigidBodyManager_HandleBumpedCharacterCmd {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0;
    uint32_t m8;
    uint8_t padc[0x4];
    uint8_t m10;
};

struct Object2
{
    __m128 m0;
    __m128 m10;
    void* m20;
    void* m28;
};

struct Object3
{
    __m128 m0;
    __m128 m10;
    void* m20;
    void* m28;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

extern unsigned char BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];
uint32_t BSTArrayBase_AddUninitialized(void*, void*, uint32_t, uint32_t);

uint32_t BSTArray_Add_bhkCharRigidBodyManager_HandleBumpedCharacterCmd(Object* aValue, Object2* apArg1)
{
    StackObj20 tmp;
    uint32_t value = aValue->m8;
    tmp.m8 = aValue;
    tmp.m0 = BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable;
    uint32_t result = BSTArrayBase_AddUninitialized((uint8_t*)aValue + 0x10, &tmp, value, 0x30);
    if (result != 0xFFFFFFFF)
    {
        uint64_t offset = ((uint64_t)result + (uint64_t)result * 2) * 16;
        void* dst = (uint8_t*)aValue->m0 + offset;
        if (dst != 0)
        {
            Object3* sub = (Object3*)dst;
            sub->m0 = apArg1->m0;
            sub->m10 = apArg1->m10;
            sub->m20 = apArg1->m20;
            sub->m28 = apArg1->m28;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_Add_bhkCharRigidBodyManager_HandleBumpedCharacterCmd

// @f4 0x141dcd690
namespace ns_BSTArray_AddUninitialized_bhkCharRigidBodyController {
uint32_t BSTArrayBase_AddUninitialized(char*, void*, uint32_t, uint32_t);
extern char BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTArray_AddUninitialized_bhkCharRigidBodyController(char* arg0)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x8));
    out1.f8 = arg0;
    out1.f0 = BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable;
    uint32_t result2 = BSTArrayBase_AddUninitialized((arg0 + 0x10), &out1, value1, 0x30);
    return result2;
}
}   // namespace ns_BSTArray_AddUninitialized_bhkCharRigidBodyController

// @f4 0x141dcd720
namespace ns_bhkCharacterRigidBody_GetRTTI {
struct NiRTTI;
extern const NiRTTI bhkCharacterRigidBody_ms_RTTI;

class bhkCharacterRigidBody {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* bhkCharacterRigidBody::GetRTTI() const
{
    return &bhkCharacterRigidBody_ms_RTTI;
}
}   // namespace ns_bhkCharacterRigidBody_GetRTTI

// @f4 0x141dcd730
namespace ns_bhkCharacterRigidBody_GetSimulatedBody {
class hknpThreadSafetyCheck
{
	public:
		void acquireReadAccess();
		void releaseReadAccess();
};

struct hknpBodyId
{
	int m_serialAndIndex;   // 00
	int value() const { return m_serialAndIndex; }
};

struct hknpMotionId
{
	int m_value;   // 00
	int value() const { return m_value; }
};

class hknpReadAccessScope
{
	public:
		hknpReadAccessScope( hknpThreadSafetyCheck& arCheck ) : m_check( arCheck ) { m_check.acquireReadAccess(); }
		~hknpReadAccessScope() { m_check.releaseReadAccess(); }

		hknpThreadSafetyCheck& m_check;
};

class hknpBody
{
	public:
		uint8_t unk00[0x68];         // 00
		hknpMotionId m_motionId;     // 68
		uint8_t unk6c[0x24];         // 6c
};

class hknpMotion
{
	public:
		uint8_t unk00[0x40];         // 00
		hkVector4f m_linearVelocity; // 40
		uint8_t unk50[0x30];         // 50
};

class hknpWorld
{
	public:
		const hknpBody& getBody( hknpBodyId aId ) const
		{
			hknpReadAccessScope scope( m_threadSafetyCheck );
			return m_bodies[aId.value()];
		}
		const hknpMotion& getMotion( hknpMotionId aId ) const
		{
			hknpReadAccessScope scope( m_threadSafetyCheck );
			return m_motions[aId.value()];
		}

		uint8_t unk000[0x20];                            // 000
		hknpBody* m_bodies;                              // 020
		uint8_t unk028[0xb8];                            // 028
		hknpMotion* m_motions;                           // 0e0
		uint8_t unk0e8[0x5a8];                           // 0e8
		mutable hknpThreadSafetyCheck m_threadSafetyCheck; // 690
};

class hknpCharacterRigidBody
{
	public:
		void* vtable;               // 00
		uint8_t unk08[0x8];         // 08
		hknpBodyId m_bodyId;        // 10
		uint8_t unk14[0x4];         // 14
		const void* m_shape;        // 18
		hknpWorld* m_world;         // 20
};

class bhkCharacterRigidBody
{
	public:
		const hknpBody* GetSimulatedBody() const;

		void* vtable;                                   // 00
		uint8_t unk08[0x8];                             // 08
		hknpCharacterRigidBody* spCharRigidObject;      // 10 (hkRefPtr<hkReferencedObject>)
};

// src: PC_PDB_2019 0x141dcd730
// Q14: hknpReadAccessScope is a guard shaped to reproduce the read-access acquire/release pair around the body lookup.
const hknpBody* bhkCharacterRigidBody::GetSimulatedBody() const
{
	if ( spCharRigidObject )
	{
		return &spCharRigidObject->m_world->getBody( spCharRigidObject->m_bodyId );
	}
	return 0;
}
}   // namespace ns_bhkCharacterRigidBody_GetSimulatedBody

// @f4 0x141dcd7b0
namespace ns_bhkCharacterRigidBody_GethkLinearVelocity {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x10];
    Object2* __restrict m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x10];
    int m10; // +0x10
    uint8_t pad14[0xc];
    Object3* m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
    uint8_t pad28[0xb8];
    void* me0; // +0xe0
    uint8_t pade8[0x5a8];
    bool m690; // +0x690
};

struct Object4
{
    uint8_t pad0[0x68u];
    int m68; // +0x68
};

struct Object5
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

extern uint8_t g_vectorfConstants_2_m128_f32_0[];
void hknpThreadSafetyCheck_acquireReadAccess(void*);
void hknpThreadSafetyCheck_releaseReadAccess(void*);

void* bhkCharacterRigidBody_GethkLinearVelocity(Object* apArg1)
{
    if ((&apArg1->m10)[0])
    {
        Object2* value = (&apArg1->m10)[0];
        Object3* value3 = (&apArg1->m10->m20)[0];
        auto t3 = (&apArg1->m10->m10)[0];
        hknpThreadSafetyCheck_acquireReadAccess(&apArg1->m10->m20->m690);
        Object4* value4 = (Object4*)((uint8_t*)value3->m20 + (((__int64)(t3)) * 144));
        hknpThreadSafetyCheck_releaseReadAccess(&value3->m690);
        Object5* value7;
        Object3* value6 = (&value->m20)[0];
        auto t2 = (&value4->m68)[0];
        hknpThreadSafetyCheck_acquireReadAccess(&value->m20->m690);
        auto t1 = (char*)value6->me0;
        value7 = (Object5*)((t1) + (((__int64)t2) << 7));
        hknpThreadSafetyCheck_releaseReadAccess(&value6->m690);
        return &value7->m40;
    }
    return g_vectorfConstants_2_m128_f32_0;
}
}   // namespace ns_bhkCharacterRigidBody_GethkLinearVelocity

// @f4 0x141dcd850
namespace ns_BSTArray_InitialReserve_bhkCharRigidBodyController {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve_bhkCharRigidBodyController(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_InitialReserve_bhkCharRigidBodyController(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_InitialReserve_bhkCharRigidBodyController

// @f4 0x141dcd8e0
namespace ns_bhkCharacterRigidBody_SetPosition {
// src: RTTI (bhkWorld); its BSReadWriteLock sits at +0x6D8.
class bhkWorld;
class hkTransform;

void hknpBSWorld_markForWrite(bhkWorld* world) throw();  // bhkWorld: lock for writing
void hknpBSWorld_unmarkForWrite(bhkWorld* world) throw();  // bhkWorld: unlock after writing
void hknpBSWorld_unmarkForRead(bhkWorld* world) throw();  // bhkWorld: unlock after reading
void hknpWorld_rebuildBodyCollisionCaches(bhkWorld* world, uint32_t bodyIndex) throw();

// Set while this thread already holds the Havok world, so the world is not locked again.
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// Locks a bhkWorld for the lifetime of the object, unless this thread already holds it.
struct bhkWorldLockScope {
    enum Mode {
        MODE_READ = 0,
        MODE_WRITE = 1,
        MODE_NONE = 2
    };

    bhkWorldLockScope(bhkWorld* world) : world(world), mode(MODE_WRITE)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            if (world)
                hknpBSWorld_markForWrite(world);
        } else {
            this->world = 0;
            mode = MODE_NONE;
        }
    }

    ~bhkWorldLockScope()
    {
        if (world) {
            if (mode == MODE_READ)
                hknpBSWorld_unmarkForRead(world);
            else
                hknpBSWorld_unmarkForWrite(world);
        }
    }

    bhkWorld* world;
    int mode;
};

// A body registered in a bhkWorld's body table (only the fields used here).
struct bhkWorldBody {
    void* vtable;        // 00
    void* owner;         // 08
    uint32_t index;      // 10
    void* shape;         // 18
    bhkWorld* world;     // 20
    char unknown28[0x48];
    uint32_t stateWords[2];  // 70
};

void hknpCharacterRigidBody_setPosition(bhkWorldBody* body, const hkTransform& transform) throw();  // writes the transform into the table

struct bhkWorldBodyHolder {
    void bhkCharacterRigidBody_SetPosition(const hkTransform& transform);

    void* vtable;        // 00
    void* owner;         // 08
    bhkWorldBody* body;  // 10
};

// src: reasoned; no name is known, so the placeholder stays.
// Moves the held body to a new transform under the world's write lock and tells the world it moved.
void bhkWorldBodyHolder::bhkCharacterRigidBody_SetPosition(const hkTransform& transform)
{
    bhkWorldBody* body = this->body;
    if (body) {
        bhkWorldLockScope lock(body->world);
        hknpCharacterRigidBody_setPosition(body, transform);
        body->stateWords[0] = 0;
        if (body->world)
            hknpWorld_rebuildBodyCollisionCaches(body->world, body->index);
    }
}
}   // namespace ns_bhkCharacterRigidBody_SetPosition

// @f4 0x141dcd9a0
namespace ns_hkSignal2_MemberSlot_call_bhkCharRigidBodyController {
struct Obj {
    char m_pad_0[0x10];
    unsigned __int64 m_q;
    void (*m_fn)(unsigned __int64);
    int m_off;
};

void hkSignal2_MemberSlot_call_bhkCharRigidBodyController(Obj* self) { self->m_fn(self->m_off + self->m_q); }
}   // namespace ns_hkSignal2_MemberSlot_call_bhkCharRigidBodyController

// @f4 0x141dcd9b0
namespace ns_hkArrayBase_hknpCharacterRigidBody_ContactPointInfo_end {
struct Item {
    char bytes[0x40];
};

struct Array {
    Item* data;
    int size;
};

// Returns the end of the array of 0x40-byte items (the address just past its last item).
Item* hkArrayBase_hknpCharacterRigidBody_ContactPointInfo_end(const Array* array)
{
    return array->data + array->size;
}
}   // namespace ns_hkArrayBase_hknpCharacterRigidBody_ContactPointInfo_end

// @f4 0x141dcd9c0
namespace ns_hknpCharacterRigidBodyListener_filterContactPoint {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int hknpCharacterRigidBodyListener_filterContactPoint()
{
    return 1;
}
}   // namespace ns_hknpCharacterRigidBodyListener_filterContactPoint

// @f4 0x141dcd9d0
namespace ns_hknpBSCharacterRigidBody_getDeferredCommandsBuffer {
struct Obj {
    char m_pad_0x0[0xb0];
    void* m_value;
};

void* hknpBSCharacterRigidBody_getDeferredCommandsBuffer(Obj* self) { return self->m_value; }
}   // namespace ns_hknpBSCharacterRigidBody_getDeferredCommandsBuffer

// @f4 0x141dcd9e0
namespace ns_hknpCharacterRigidBody_getSimulatedBody {
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    char data[8];
};

class hknpBody
{
public:
    char pad[0x90];
};

struct hknpBodyId
{
    int m_serialAndIndex;
    int value() const { return m_serialAndIndex; }
};

class hknpBodyManager
{
public:
    const hknpBody& getBody(hknpBodyId id) const { return m_bodies[id.value()]; }
    hknpBody* m_bodies;     // 0x00 (world+0x20)
};

class hknpWorld
{
public:
    char pad00[0x20];
    hknpBodyManager m_bodyManager;                  // 0x20
    char pad28[0x690 - 0x28];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;  // 0x690

    const hknpBody& getSimulatedBody(hknpBodyId id) const;
};

class hknpCharacterRigidBody
{
public:
    const hknpBody& getSimulatedBody() const;

    char pad00[0x10];
    hknpBodyId m_bodyId;    // 0x10
    char pad14[0x20 - 0x14];
    hknpWorld* m_world;     // 0x20
};

struct ReadAccess
{
    ReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
    ~ReadAccess() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};

inline const hknpBody& hknpWorld::getSimulatedBody(hknpBodyId id) const
{
    ReadAccess access(m_threadSafetyCheck);
    return m_bodyManager.getBody(id);
}

// src: PC_PDB_2019 0x141dcd9e0
const hknpBody& hknpCharacterRigidBody::getSimulatedBody() const
{
    return m_world->getSimulatedBody(m_bodyId);
}
}   // namespace ns_hknpCharacterRigidBody_getSimulatedBody

// @f4 0x141dcda40
namespace ns_hkSignal2_MemberSlot_matchMethod_bhkCharRigidBodyController {
// addr: 0x141dcda40
// src: RTTI (Havok MemberSlot< bhkCharRigidBodyController, EventMethod >::matchMethod, slot 1)

struct hknpEventHandlerInput;
struct hknpEvent;

// Two bases so the member function pointer is 16 bytes, as in the game.
class BaseA {};
class BaseB {};
class bhkCharRigidBodyController : public BaseA, public BaseB
{
};

typedef int hkBool32;

// Havok signal slot bound to a member function.
template <class T, class Method>
class MemberSlot_141dcda40
{
public:
    virtual void Unk00();
    virtual hkBool32 matchMethod(const void* method, int sizeOfMethod);
    void* m_next;
    void* m_userData;
    Method m_method;
    T* m_object;
};

typedef void (bhkCharRigidBodyController::*EventMethod_141dcda40)(const hknpEventHandlerInput&, const hknpEvent&);

// MSVC represents a member function pointer as { function, adjustment }; equality
// compares the function word, then (unless it is null) the low 32 bits of the adjustment.
struct Rep { void* p; int d; };

template <>
hkBool32 MemberSlot_141dcda40<bhkCharRigidBodyController, EventMethod_141dcda40>::matchMethod(const void* method, int sizeOfMethod)
{
    const Rep* a = (const Rep*)method;
    const Rep* b = (const Rep*)&m_method;
    bool sz = sizeOfMethod == sizeof(EventMethod_141dcda40);
    bool mm = a->p == b->p && (a->p == 0 || a->d == b->d);
    return sz && mm;
}
}   // namespace ns_hkSignal2_MemberSlot_matchMethod_bhkCharRigidBodyController

// @f4 0x141dcda80
namespace ns_hknpCharacterRigidBodyListener_onPostCollide {
// Empty stub: returns immediately without touching any state.
void hknpCharacterRigidBodyListener_onPostCollide() {
}
}   // namespace ns_hknpCharacterRigidBodyListener_onPostCollide

// @f4 0x141dcda90
namespace ns_hknpCharacterRigidBodyListener_onPostSolve {
// Empty stub: returns immediately without touching any state.
void hknpCharacterRigidBodyListener_onPostSolve() {
}
}   // namespace ns_hknpCharacterRigidBodyListener_onPostSolve

// @f4 0x141dcdaa0
namespace ns_hknpBSCharacterRigidBody_setBodyId {
// src: PC_PDB_2019 0x141dcdaa0  void hknpBSCharacterRigidBody::setBodyId(hknpBodyId aBodyId)
struct hknpBSCharacterRigidBody_setBodyId
{
    uint8_t pad0[0x10];   // 0x00
    int value;                // 0x10
    void set(int v);
};

void hknpBSCharacterRigidBody_setBodyId::set(int v)
{
    value = v;
}
}   // namespace ns_hknpBSCharacterRigidBody_setBodyId

// @f4 0x141dcdab0
namespace ns_bhkCharacterPointCollector_setCharBody {
struct Record
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
    int unk74;
    int unk78;
    int unk7c;
    int unk80;
    int unk84;
    int unk88;
    int unk8c;
    int unk90;
    int unk94;
    int unk98;
    int unk9c;
    int unka0;
    int unka4;
    int unka8;
    int unkac;
    int unkb0;
    int unkb4;
    int unkb8;
    int unkbc;
    int unkc0;
    int unkc4;
    int unkc8;
    int unkcc;
    int unkd0;
    int unkd4;
    int unkd8;
    int unkdc;
    int unke0;
    int unke4;
    int unke8;
    int unkec;
    int unkf0;
    int unkf4;
    int unkf8;
    int unkfc;
    int unk100;
    int unk104;
    int unk108;
    int unk10c;
    int unk110;
    int unk114;
    int unk118;
    int unk11c;
    int unk120;
    int unk124;
    int unk128;
    int unk12c;
    int unk130;
    int unk134;
    int unk138;
    int unk13c;
    int unk140;
    int unk144;
    int unk148;
    int unk14c;
    int unk150;
    int unk154;
    int unk158;
    int unk15c;
    int unk160;
    int unk164;
    int unk168;
    int unk16c;
    int unk170;
    int unk174;
    int unk178;
    int unk17c;
    int unk180;
    int unk184;
    int unk188;
    int unk18c;
    int unk190;
    int unk194;
    int unk198;
    int unk19c;
    int unk1a0;
    int unk1a4;
    int unk1a8;
    int unk1ac;
    int unk1b0;
    int unk1b4;
    int unk1b8;
    int unk1bc;
    int unk1c0;
    int unk1c4;
    int unk1c8;
    int unk1cc;
    int unk1d0;
    int unk1d4;
    int unk1d8;
    int unk1dc;
    int unk1e0;
    int unk1e4;
    int unk1e8;
    int unk1ec;
    int unk1f0;
    int unk1f4;
    int unk1f8;
    int unk1fc;
    int unk200;
    int unk204;
    int unk208;
    int unk20c;
    int unk210;
    int unk214;
    int unk218;
    int unk21c;
    int unk220;
    int unk224;
    int unk228;
    int unk22c;
    int unk230;
    int unk234;
    int unk238;
    int unk23c;
    int unk240;
    int unk244;
    int unk248;
    int unk24c;
    int unk250;
    int unk254;
    int unk258;
    int unk25c;
    int unk260;
    int unk264;
    int unk268;
    int unk26c;
    int unk270;
    int unk274;
    int unk278;
    int unk27c;
    int unk280;
    int unk284;
    int unk288;
    int unk28c;
    int unk290;
    int unk294;
    int unk298;
    int unk29c;
    int unk2a0;
    int unk2a4;
    int unk2a8;
    int unk2ac;
    int unk2b0;
    int unk2b4;
    int unk2b8;
    int unk2bc;
    int unk2c0;
    int unk2c4;
    int unk2c8;
    int unk2cc;
    int unk2d0;
    int unk2d4;
    int unk2d8;
    int unk2dc;
    int unk2e0;
    int unk2e4;
    int unk2e8;
    int unk2ec;
    int unk2f0;
    int unk2f4;
    int unk2f8;
    int unk2fc;
    int unk300;
    int unk304;
    int unk308;
    int unk30c;
    int unk310;
    int unk314;
    int unk318;
    int unk31c;
    int unk320;
    int unk324;
    int unk328;
    int unk32c;
    int unk330;
    int unk334;
    int unk338;
    int unk33c;
    int unk340;
    int unk344;
    int unk348;
    int unk34c;
    int unk350;
    int unk354;
    int unk358;
    int unk35c;
    int unk360;
    int unk364;
    int unk368;
    int unk36c;
    int unk370;
    int unk374;
    int unk378;
    int unk37c;
    int unk380;
    int unk384;
    int unk388;
    int unk38c;
    int unk390;
    int unk394;
    int unk398;
    int unk39c;
    int unk3a0;
    int unk3a4;
    int unk3a8;
    int unk3ac;
    int unk3b0;
    int unk3b4;
    int unk3b8;
    int unk3bc;
    int unk3c0;
    int unk3c4;
    int unk3c8;
    int unk3cc;
    int unk3d0;
    int unk3d4;
    int unk3d8;
    int unk3dc;
    int unk3e0;
    int unk3e4;
    int unk3e8;
    int unk3ec;
    int unk3f0;
};
void bhkCharacterPointCollector_setCharBody(Record* record, int value)
{
    record->unk3f0 = value;
}
}   // namespace ns_bhkCharacterPointCollector_setCharBody

// @f4 0x141dcdac0
namespace ns_hkContactPoint_setNormalOnly {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkVector4f;

class hkContactPoint
{
public:
    void setNormalOnly(const hkVector4f& normal);
    uint8_t unknown000[0x10];
    __m128 normal;
};

void hkContactPoint::setNormalOnly(const hkVector4f& normal)
{
    __m128 value = _mm_load_ps((const float*)&normal);
    __m128 mixed = _mm_unpackhi_ps(value, *(__m128*)((const float*)this + 4));
    value = _mm_shuffle_ps(value, mixed, 0xc4);
    _mm_store_ps((float*)this + 4, value);
}
}   // namespace ns_hkContactPoint_setNormalOnly

// @f4 0x141dcdae0
namespace ns_hkLocalArray_hknpCharacterRigidBody_ContactPointInfo_wasReallocated {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* hkLocalArray_hknpCharacterRigidBody_ContactPointInfo_wasReallocated(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = (apArg1->m10 != apArg1->m0);
    return apArg2;
}
}   // namespace ns_hkLocalArray_hknpCharacterRigidBody_ContactPointInfo_wasReallocated
