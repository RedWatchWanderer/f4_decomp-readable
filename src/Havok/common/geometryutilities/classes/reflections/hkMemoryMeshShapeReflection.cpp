// Functions of Havok/common/geometryutilities/classes/reflections/hkMemoryMeshShapeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141df0320
namespace ns_finishLoadedObjecthkMemoryMeshShapeSection {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkMemoryMeshShapeSection() {
}
}   // namespace ns_finishLoadedObjecthkMemoryMeshShapeSection

// @f4 0x141df0330
namespace ns_cleanupLoadedObjecthkMemoryMeshShapeSection {
void hkMemoryMeshShape_Section_dtor();

void cleanupLoadedObjecthkMemoryMeshShapeSection(void)
{
    hkMemoryMeshShape_Section_dtor();
    return;
}
}   // namespace ns_cleanupLoadedObjecthkMemoryMeshShapeSection

// @f4 0x141df0340
namespace ns_finishLoadedObjecthkMemoryMeshShape {
void hkMemoryMeshShape_ctor(void* object);

void finishLoadedObjecthkMemoryMeshShape(void* object)
{
    if (object != 0)
        hkMemoryMeshShape_ctor(object);
}
}   // namespace ns_finishLoadedObjecthkMemoryMeshShape

// @f4 0x141df0360
namespace ns_cleanupLoadedObjecthkMemoryMeshShape {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkMemoryMeshShape(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkMemoryMeshShape

// @f4 0x141df0370
namespace ns_getVtablehkMemoryMeshShape {
// src: PC_PDB_2019 0x141df0370
// getVtablehkMemoryMeshShape
// Returns the vtable pointer a freshly constructed memory mesh shape carries in its
// first word.

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_finishLoadedObject(0) {}

    int m_finishLoadedObject;
};

class hkMemoryMeshShape
{
public:
    hkMemoryMeshShape(hkFinishLoadedObjectFlag flag);

    void* m_vtable;                  // 0x00, set by the constructor
    unsigned char m_data[0x48];      // 0x08
};

void* getVtablehkMemoryMeshShape()
{
    hkMemoryMeshShape u((hkFinishLoadedObjectFlag()));
    return u.m_vtable;
}
}   // namespace ns_getVtablehkMemoryMeshShape

// @f4 0x141df03c0
namespace ns_hkRefPtr_hkMeshMaterial_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hkMeshMaterial_dtor

// @f4 0x141df0420
namespace ns_hkRefPtr_hkMeshVertexBuffer_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hkMeshVertexBuffer_dtor

// @f4 0x141df0480
namespace ns_hkMemoryMeshShape_Section_dtor {
class Allocator;

struct RefObject
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void release();

    union
    {
        uint32_t packed;
        struct
        {
            uint16_t refCount;
            uint16_t latch;
        } halves;
    };
};

struct TaskVTable
{
    void (*unk00)();
    void (*unk08)();
    void (*unk10)();
    void (*unk18)();
    void (*unk20)(void* self, void* ptr, uint32_t count);
};

struct TaskManager
{
    TaskVTable* vtable;
};

extern Allocator hkContainerHeapAllocator_s_alloc;

struct Handle
{
    RefObject* first;
    RefObject* second;
    void* context;
    uint32_t count;
    uint32_t flags;
};

static inline void ReleaseRef(RefObject* object)
{
    if (object == 0)
        return;
    if (object->halves.latch == 0)
        return;

    uint32_t oldCount;
    uint32_t newCount;
    do
    {
        oldCount = object->packed;
        newCount = (((oldCount - 1) ^ oldCount) & 0xffffu) ^ oldCount;
    } while (_InterlockedCompareExchange((long*)&object->packed, (long)newCount, (long)oldCount) != (long)oldCount);

    if ((newCount & 0xffffu) == 0)
        object->release();
}

void hkMemoryMeshShape_Section_dtor(Handle* handle)
{
    uint32_t flags = handle->flags;
    handle->count = 0;

    if ((flags & 0x80000000u) == 0)
        (*reinterpret_cast<TaskManager*>(&hkContainerHeapAllocator_s_alloc)).vtable->unk20(reinterpret_cast<TaskManager*>(&hkContainerHeapAllocator_s_alloc), handle->context, (flags & 0x3fffffffu) * 2u);

    handle->context = 0;
    (&handle->flags)[0] = 0x80000000u;

    ReleaseRef(handle->second);
    (&handle->second)[0] = 0;

    ReleaseRef(handle->first);
    handle->first = 0;
}
}   // namespace ns_hkMemoryMeshShape_Section_dtor

// @f4 0x141df0580
namespace ns_hkMemoryMeshShape_Section_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkMemoryMeshShape_Section_operator_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x38));
  }
  return;
}
}   // namespace ns_hkMemoryMeshShape_Section_operator_delete

// @f4 0x141df05c0
namespace ns_hkMemoryMeshShape_Section_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkMemoryMeshShape_Section_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hkMemoryMeshShape_Section_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x38);
    }
    return self;
}
}   // namespace ns_hkMemoryMeshShape_Section_scalar_deleting_dtor

// @f4 0x142b05f00
namespace ns_init_hkMemoryMeshShapeClass {
extern unsigned char hkMemoryMeshShape_Members[];
extern unsigned char hkMeshShapeClass[];
extern unsigned char hkMemoryMeshShapeClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkMemoryMeshShapeClass()
{
    hkClass_ctor(hkMemoryMeshShapeClass, "hkMemoryMeshShape", hkMeshShapeClass, 72, 0, 0, 0, 0, hkMemoryMeshShape_Members, 4, 0, 0, 0, 1);
}
}   // namespace ns_init_hkMemoryMeshShapeClass

// @f4 0x142b05f70
namespace ns_init_hkMemoryMeshShapeSectionClass {
extern unsigned char hkMemoryMeshShape_SectionClass_Members[];
extern unsigned char hkMemoryMeshShapeSectionClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkMemoryMeshShapeSectionClass()
{
    hkClass_ctor(hkMemoryMeshShapeSectionClass, "hkMemoryMeshShapeSection", 0, 56, 0, 0, 0, 0, hkMemoryMeshShape_SectionClass_Members, 9, 0, 0, 0, 0);
}
}   // namespace ns_init_hkMemoryMeshShapeSectionClass

// @f4 0x142b05fd0
namespace ns_init_hkMemoryMeshShapeTypeInfo {
extern const void* hkMemoryMeshShapeTypeInfo;
extern const void* hkMemoryMeshShapeTypeInfo_m_scopedName;
extern void (*hkMemoryMeshShapeTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkMemoryMeshShapeTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkMemoryMeshShapeTypeInfo_m_vtable;
extern unsigned __int64 hkMemoryMeshShapeTypeInfo_m_size;
extern char string_2110[];
extern char string_2111[];
void* getVtablehkMemoryMeshShape_hkMemoryMeshShapeReflection();
void finishLoadedObjecthkMemoryMeshShape();
void cleanupLoadedObjecthkMemoryMeshShape();

void init_hkMemoryMeshShapeTypeInfo()
{
	void* pResult = getVtablehkMemoryMeshShape_hkMemoryMeshShapeReflection();
	hkMemoryMeshShapeTypeInfo = string_2110;
	hkMemoryMeshShapeTypeInfo_m_scopedName = string_2111;
	hkMemoryMeshShapeTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkMemoryMeshShape;
	hkMemoryMeshShapeTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkMemoryMeshShape;
	hkMemoryMeshShapeTypeInfo_m_vtable = pResult;
	hkMemoryMeshShapeTypeInfo_m_size = 0x48;
}
}   // namespace ns_init_hkMemoryMeshShapeTypeInfo

// @f4 0x142b06030
namespace ns_init_hkMemoryMeshShape_SectionClass_Members {
extern uint64_t hkMeshSectionPrimitiveTypeEnum;
extern uint64_t hkMemoryMeshShape_SectionClass_Members_3_m_enum;
extern uint64_t hkMeshSectionMeshSectionIndexTypeEnum;
extern uint64_t hkMemoryMeshShape_SectionClass_Members_5_m_enum;

// src: REASONED; Copies two static values in order.
void init_hkMemoryMeshShape_SectionClass_Members() {
    hkMemoryMeshShape_SectionClass_Members_3_m_enum = hkMeshSectionPrimitiveTypeEnum;
    hkMemoryMeshShape_SectionClass_Members_5_m_enum = hkMeshSectionMeshSectionIndexTypeEnum;
}
}   // namespace ns_init_hkMemoryMeshShape_SectionClass_Members
