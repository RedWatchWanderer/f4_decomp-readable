// Functions of Havok/physics/physics/classes/reflections/hknpVehicleDefaultSuspensionReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>

// @f4 0x141e08df0
namespace ns_cleanupLoadedObjecthknpVehicleDefaultSuspensionWheelSpringSuspensionParameters {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthknpVehicleDefaultSuspensionWheelSpringSuspensionParameters() {
}
}   // namespace ns_cleanupLoadedObjecthknpVehicleDefaultSuspensionWheelSpringSuspensionParameters

// @f4 0x141e08e00
namespace ns_finishLoadedObjecthknpVehicleDefaultSuspension {
extern uint8_t hknpVehicleDefaultSuspension_vftable;

void finishLoadedObjecthknpVehicleDefaultSuspension(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hknpVehicleDefaultSuspension_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthknpVehicleDefaultSuspension

// @f4 0x141e08e20
namespace ns_cleanupLoadedObjecthknpVehicleDefaultSuspension {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpVehicleDefaultSuspension(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpVehicleDefaultSuspension

// @f4 0x141e08e30
namespace ns_getVtablehknpVehicleDefaultSuspension {
extern unsigned char hknpVehicleDefaultSuspension_vftable[];

void* getVtablehknpVehicleDefaultSuspension()
{
    return hknpVehicleDefaultSuspension_vftable;
}
}   // namespace ns_getVtablehknpVehicleDefaultSuspension

// @f4 0x141e08e40
namespace ns_hkArrayUtil_destruct_hknpVehicleSuspension_SuspensionWheelParameters {
// Empty stub: returns immediately without touching any state.
void hkArrayUtil_destruct_hknpVehicleSuspension_SuspensionWheelParameters() {
}
}   // namespace ns_hkArrayUtil_destruct_hknpVehicleSuspension_SuspensionWheelParameters

// @f4 0x141e08e50
namespace ns_hkArrayUtil_destruct_hknpVehicleDefaultSuspensionReflection {
// Empty stub: returns immediately without touching any state.
void hkArrayUtil_destruct_hknpVehicleDefaultSuspensionReflection() {
}
}   // namespace ns_hkArrayUtil_destruct_hknpVehicleDefaultSuspensionReflection

// @f4 0x141e08e60
namespace ns_hkArray_ctor_hknpVehicleDefaultSuspensionReflection {
struct Obj
{
    void* hkArray_ctor_hknpVehicleDefaultSuspensionReflection();
};

void* Obj::hkArray_ctor_hknpVehicleDefaultSuspensionReflection()
{
    return this;
}
}   // namespace ns_hkArray_ctor_hknpVehicleDefaultSuspensionReflection

// @f4 0x141e08e70
namespace ns_hkArray_ctor_hknpVehicleDefaultSuspensionReflection_2 {
struct Obj
{
    void* hkArray_ctor_hknpVehicleDefaultSuspensionReflection_2();
};

void* Obj::hkArray_ctor_hknpVehicleDefaultSuspensionReflection_2()
{
    return this;
}
}   // namespace ns_hkArray_ctor_hknpVehicleDefaultSuspensionReflection_2

// @f4 0x141e08e80
namespace ns_hkArrayBase_hknpVehicleSuspension_SuspensionWheelParameters_ctor {
struct Obj
{
    void* hkArrayBase_hknpVehicleSuspension_SuspensionWheelParameters_ctor();
};

void* Obj::hkArrayBase_hknpVehicleSuspension_SuspensionWheelParameters_ctor()
{
    return this;
}
}   // namespace ns_hkArrayBase_hknpVehicleSuspension_SuspensionWheelParameters_ctor

// @f4 0x141e08e90
namespace ns_hkArrayBase_ctor {
struct Obj
{
    void* hkArrayBase_ctor();
};

void* Obj::hkArrayBase_ctor()
{
    return this;
}
}   // namespace ns_hkArrayBase_ctor

// @f4 0x141e08ea0
namespace ns_hknpVehicleDefaultSuspension_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hknpVehicleDefaultSuspension_vftable[];

Object* hknpVehicleDefaultSuspension_ctor(Object* apArg1)
{
    apArg1->m0 = hknpVehicleDefaultSuspension_vftable;
    return apArg1;
}
}   // namespace ns_hknpVehicleDefaultSuspension_ctor

// @f4 0x141e08eb0
namespace ns_hknpVehicleSuspension_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hknpVehicleSuspension_vftable[];

Object* hknpVehicleSuspension_ctor(Object* apArg1)
{
    apArg1->m0 = hknpVehicleSuspension_vftable;
    return apArg1;
}
}   // namespace ns_hknpVehicleSuspension_ctor

// @f4 0x141e08ec0
namespace ns_hkArray_dtor_hknpVehicleDefaultSuspensionReflection {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141e08ec0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[6];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_dtor_hknpVehicleDefaultSuspensionReflection

// @f4 0x141e08f20
namespace ns_hkArray_dtor_hknpVehicleDefaultSuspensionReflection_2 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141e08f20)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f[3];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_dtor_hknpVehicleDefaultSuspensionReflection_2

// @f4 0x141e08fa0
namespace ns_hknpVehicleDefaultSuspension_dtor {
class Allocator;

class Allocator_141e08fa0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;
extern char hkBaseObject_vftable;

struct BufferBlock {
    void* data;
    uint32_t field08;
    int32_t count;
};

struct DoubleBuffer {
    const void* const* vtable;
    uint64_t unk08;
    BufferBlock blockA;
    BufferBlock blockB;
};

static void FreeBlock(BufferBlock* block, uint32_t itemSize)
{
    int32_t count = block->count;
    block->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * itemSize;
        Allocator_141e08fa0* allocator = reinterpret_cast<Allocator_141e08fa0*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(block->data, bytes);
    }
    block->data = 0;
    block->count = static_cast<int32_t>(0x80000000u);
}

void hknpVehicleDefaultSuspension_dtor(DoubleBuffer* object)
{
    FreeBlock(&object->blockB, 12);
    FreeBlock(&object->blockA, 48);
    object->vtable = reinterpret_cast<const void* const*>(&hkBaseObject_vftable);
}
}   // namespace ns_hknpVehicleDefaultSuspension_dtor

// @f4 0x141e09040
namespace ns_hknpVehicleSuspension_dtor {
class Allocator;

class Allocator_141e09040 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;
extern char hkBaseObject_vftable;

struct EntryBuffer {
    uint8_t unk00[16];
};

struct BufferEntry {
    const void* const* vtable;
    uint64_t unk08;
    EntryBuffer* entries;
    uint32_t unk18;
    int32_t count;
};

void hknpVehicleSuspension_dtor(BufferEntry* object)
{
    object->unk18 = 0;
    if (object->count >= 0)
    {
        uint32_t entryCount = static_cast<uint32_t>(object->count) & 0x3fffffffu;
        uint32_t bytes = entryCount * 48;
        Allocator_141e09040* allocator = reinterpret_cast<Allocator_141e09040*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(object->entries, bytes);
    }
    object->entries = 0;
    object->count = static_cast<int32_t>(0x80000000u);
    object->vtable = reinterpret_cast<const void* const*>(&hkBaseObject_vftable);
}
}   // namespace ns_hknpVehicleSuspension_dtor

// @f4 0x141e090b0
namespace ns_hknpVehicleDefaultSuspension_operator_delete {
// src: PC_PDB_2019 0x141e090b0
// Havok's memory router keeps its heap allocator in a thread-local router; the allocator hands
// out and takes back raw blocks of memory. The object records the size it was allocated with in
// its header, so delete can return the right number of bytes.

extern unsigned int hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter's thread-local slot index
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int numBytes);               // +0x08
    virtual void blockFree(void* memory, unsigned int numBytes);    // +0x10
};

struct hkMemoryRouter
{
    static hkMemoryRouter& getInstance()
    {
        return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    }

    hkMemoryAllocator& heap() { return *m_heap; }

    char m_stack[0x58];
    hkMemoryAllocator* m_heap;   // +0x58
};

class hknpVehicleDefaultSuspension
{
public:
    static void operator delete(void* p, unsigned __int64 nbytes);

    void* m_vtable;             // +0x00
    unsigned short m_refCount;  // +0x08
    unsigned short m_memSize;   // +0x0a
};

void hknpVehicleDefaultSuspension::operator delete(void* p, unsigned __int64 nbytes)
{
    unsigned int numBytes = (unsigned int)nbytes;
    unsigned short recorded = ((hknpVehicleDefaultSuspension*)p)->m_memSize;
    if (recorded != 0xFFFF)
        numBytes = recorded;
    hkMemoryRouter::getInstance().heap().blockFree(p, numBytes);
}
}   // namespace ns_hknpVehicleDefaultSuspension_operator_delete

// @f4 0x141e09100
namespace ns_hknpVehicleSuspension_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hknpVehicleSuspension_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hknpVehicleSuspension_operator_delete

// @f4 0x141e09150
namespace ns_hknpVehicleDefaultSuspension_scalar_deleting_dtor {
// hknpVehicleDefaultSuspension::`scalar deleting destructor'  // src: PC_PDB_2019 0x141e09150

extern unsigned hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter.m_slotID

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

// Allocator vtable (Havok memory allocator interface)
struct AllocatorVtable
{
    void* reserved;
    void* (__fastcall* allocate)(void* allocator, unsigned __int64 size);
    void (__fastcall* deallocate)(void* allocator, void* p, unsigned __int64 size);
};

// Allocator object (vtable pointer + implementation data)
struct Allocator
{
    AllocatorVtable* vtable;
};

// hknpVehicleDefaultSuspension base layout  // src: PDB 1.10.155
struct hknpVehicleDefaultSuspension
{
    const unsigned char* vftable;           // +0x00
    char pad[2];                            // +0x08
    unsigned short m_memSizeAndFlags;       // +0x0a (high word of the dword at 0x8)
};

hknpVehicleDefaultSuspension* hknpVehicleDefaultSuspension_dtor(hknpVehicleDefaultSuspension* self);  // hknpVehicleDefaultSuspension::~hknpVehicleDefaultSuspension  // src: PDB 1.10.155

// Calls the destructor, then frees the object's storage when the flags ask for it.
hknpVehicleDefaultSuspension* hknpVehicleDefaultSuspension_scalar_deleting_dtor(hknpVehicleDefaultSuspension* self, unsigned int flags)
{
    hknpVehicleDefaultSuspension_dtor(self);
    if ((flags & 1) != 0)
    {
        unsigned int size = 0x30;
        if (self->m_memSizeAndFlags != (unsigned short)0xffff)
            size = self->m_memSizeAndFlags;

        Allocator** router = (Allocator**)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        Allocator* allocator = router[11];
        allocator->vtable->deallocate(allocator, self, size);
    }
    return self;
}
}   // namespace ns_hknpVehicleDefaultSuspension_scalar_deleting_dtor

// @f4 0x141e09250
namespace ns_hkArrayBase_clearAndDeallocate_hknpVehicleDefaultSuspensionReflection {
// src: PC_PDB_2019 0x141e09250

struct hkMemoryAllocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target(hkArrayBase* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 48u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hknpVehicleDefaultSuspensionReflection

// @f4 0x141e092a0
namespace ns_hkArrayBase_clearAndDeallocate_hknpVehicleDefaultSuspensionReflection_2 {
// src: PC_PDB_2019 0x141e092a0

struct hkMemoryAllocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target(hkArrayBase* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 12u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hknpVehicleDefaultSuspensionReflection_2

// @f4 0x141e09310
namespace ns_hkArray_clearAndDeallocate_hknpVehicleDefaultSuspensionReflection {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141e09310)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[6];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hknpVehicleDefaultSuspensionReflection

// @f4 0x141e09370
namespace ns_hkArray_clearAndDeallocate_hknpVehicleDefaultSuspensionReflection_2 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141e09370)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f[3];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hknpVehicleDefaultSuspensionReflection_2

// @f4 0x142b128c0
namespace ns_init_hknpVehicleDefaultSuspensionClass {
extern unsigned char hknpVehicleDefaultSuspensionClass_Members[];
extern unsigned char hknpVehicleDefaultSuspensionClass[];
extern unsigned char hknpVehicleSuspensionClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpVehicleDefaultSuspensionClass()
{
    hkClass_ctor(hknpVehicleDefaultSuspensionClass, "hknpVehicleDefaultSuspension", hknpVehicleSuspensionClass, 48, 0, 0, 0, 0, hknpVehicleDefaultSuspensionClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpVehicleDefaultSuspensionClass

// @f4 0x142b12930
namespace ns_init_hknpVehicleDefaultSuspensionTypeInfo {
void finishLoadedObjecthknpVehicleDefaultSuspension(void* object);
void cleanupLoadedObjecthknpVehicleDefaultSuspension(void* object);
void* getVtablehknpVehicleDefaultSuspension();

struct TypeInfo
{
    const char* name;                     // 0x00
    const char* scopedName;               // 0x08
    void (*finishLoaded)(void* object);   // 0x10
    void (*cleanupLoaded)(void* object);  // 0x18
    void* classInfo;                      // 0x20
    uint64_t size;                        // 0x28
};

extern TypeInfo hknpVehicleDefaultSuspensionTypeInfo;

// Registers the Havok type info for hknpVehicleDefaultSuspension (src: STRING "hknpVehicleDefaultSuspension").
void init_hknpVehicleDefaultSuspensionTypeInfo()
{
    void* classInfo = getVtablehknpVehicleDefaultSuspension();
    hknpVehicleDefaultSuspensionTypeInfo.name = "hknpVehicleDefaultSuspension";
    hknpVehicleDefaultSuspensionTypeInfo.scopedName = "!hknpVehicleDefaultSuspension";
    hknpVehicleDefaultSuspensionTypeInfo.finishLoaded = finishLoadedObjecthknpVehicleDefaultSuspension;
    hknpVehicleDefaultSuspensionTypeInfo.cleanupLoaded = cleanupLoadedObjecthknpVehicleDefaultSuspension;
    hknpVehicleDefaultSuspensionTypeInfo.classInfo = classInfo;
    hknpVehicleDefaultSuspensionTypeInfo.size = 0x30;
}
}   // namespace ns_init_hknpVehicleDefaultSuspensionTypeInfo

// @f4 0x142b12990
namespace ns_init_hknpVehicleDefaultSuspensionWheelSpringSuspensionParametersClass {
extern unsigned char hknpVehicleDefaultSuspension_WheelSpringSuspensionParametersClass_Members[];
extern unsigned char hknpVehicleDefaultSuspensionWheelSpringSuspensionParametersClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpVehicleDefaultSuspensionWheelSpringSuspensionParametersClass()
{
    hkClass_ctor(hknpVehicleDefaultSuspensionWheelSpringSuspensionParametersClass, "hknpVehicleDefaultSuspensionWheelSpringSuspensionParameters", 0, 12, 0, 0, 0, 0, hknpVehicleDefaultSuspension_WheelSpringSuspensionParametersClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpVehicleDefaultSuspensionWheelSpringSuspensionParametersClass
