// Functions of Havok/behavior/utilities/classes/reflections/hkbPhysicsBaseTypesReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x1419b54e0
namespace ns_finishLoadedObjecthkbCharacterControllerSetup {
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* ptr);

void finishLoadedObjecthkbCharacterControllerSetup(void* object)
{
    if (object != 0)
        hkStringPtr_ctor_hkFinishLoadedObjectFlag((uint8_t*)object + 0x10);
}
}   // namespace ns_finishLoadedObjecthkbCharacterControllerSetup

// @f4 0x1419b5500
namespace ns_cleanupLoadedObjecthkbCharacterControllerSetup {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    void* m20; // +0x20
};


void hkStringPtr_dtor(void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void cleanupLoadedObjecthkbCharacterControllerSetup(Object* apArg1)
{
    if (apArg1->m20 != 0)
    {
        HkRemoveReference(apArg1->m20);
    }
    apArg1->m20 = 0;
    hkStringPtr_dtor(&apArg1->m10);
}
}   // namespace ns_cleanupLoadedObjecthkbCharacterControllerSetup

// @f4 0x1419b5560
namespace ns_cleanupLoadedObjecthkbConstraintSetup {
// Nothing to unload for a ragdoll controller setup.
// src: PC_PDB_2019 0x1419b5560
void cleanupLoadedObjecthkbRagdollControllerSetup()
{
}
}   // namespace ns_cleanupLoadedObjecthkbConstraintSetup

// @f4 0x1419b5570
namespace ns_cleanupLoadedObjecthkbRagdollControllerSetup {
void cleanupLoadedObjecthkbRagdollControllerSetup_hkbPhysicsBaseTypesReflection()
{
}
}   // namespace ns_cleanupLoadedObjecthkbRagdollControllerSetup

// @f4 0x1419b5580
namespace ns_finishLoadedObjecthkbRigidBodySetup {
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* ptr);

void finishLoadedObjecthkbRigidBodySetup(void* object)
{
    if (object != 0)
        hkStringPtr_ctor_hkFinishLoadedObjectFlag((uint8_t*)object + 0x10);
}
}   // namespace ns_finishLoadedObjecthkbRigidBodySetup

// @f4 0x1419b55a0
namespace ns_cleanupLoadedObjecthkbRigidBodySetup {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void hkStringPtr_dtor(void*);

void cleanupLoadedObjecthkbRigidBodySetup(Object* apArg1)
{
    hkStringPtr_dtor(&apArg1->m10);
}
}   // namespace ns_cleanupLoadedObjecthkbRigidBodySetup

// @f4 0x1419b55b0
namespace ns_finishLoadedObjecthkbShapeSetup {
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* ptr);

void finishLoadedObjecthkbShapeSetup(void* object)
{
    if (object != 0)
        hkStringPtr_ctor_hkFinishLoadedObjectFlag((uint8_t*)object + 8);
}
}   // namespace ns_finishLoadedObjecthkbShapeSetup

// @f4 0x1419b55d0
namespace ns_cleanupLoadedObjecthkbShapeSetup {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hkStringPtr_dtor(void*);

void cleanupLoadedObjecthkbShapeSetup(Object* apArg1)
{
    hkStringPtr_dtor(&apArg1->m8);
}
}   // namespace ns_cleanupLoadedObjecthkbShapeSetup

// @f4 0x1419b55e0
namespace ns_hkbCharacterControllerSetup_operator_new {
// src: PC_PDB_2019 0x1419b55e0  static void* hkbShapeSetup::operator new(unsigned __int64, void* p)
void* hkbCharacterControllerSetup_operator_new(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace ns_hkbCharacterControllerSetup_operator_new

// @f4 0x1419b55f0
namespace ns_hkbRigidBodySetup_operator_new {
// src: PC_PDB_2019 0x1419b55f0  static void* hkbRigidBodySetup::operator new(unsigned __int64, void* p)
void* hkbRigidBodySetup_operator_new(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace ns_hkbRigidBodySetup_operator_new

// @f4 0x1419b5600
namespace ns_hkbShapeSetup_operator_new {
// src: PC_PDB_2019 0x1419b5600  static void* hkbShapeSetup::operator new(unsigned __int64, void* p)
void* hkbShapeSetup_operator_new(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace ns_hkbShapeSetup_operator_new

// @f4 0x1419b5610
namespace ns_hkbCharacterControllerSetup_operator_delete {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadData
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

struct AllocatorVtable
{
    void* unk00;
    void* unk08;
    void (*deallocate)(void* allocator, void* object, uint32_t size);
};

void hkbCharacterControllerSetup_operator_delete(void* object)
{
    if (object != 0)
    {
        ThreadData* threadData = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable*)*(void**)allocator)->deallocate(allocator, object, 0x28);
    }
}
}   // namespace ns_hkbCharacterControllerSetup_operator_delete

// @f4 0x1419b5650
namespace ns_hkbRigidBodySetup_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkbRigidBodySetup_operator_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x20));
  }
  return;
}
}   // namespace ns_hkbRigidBodySetup_operator_delete

// @f4 0x1419b5690
namespace ns_hkbShapeSetup_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void hkbShapeSetup_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkbShapeSetup_operator_delete

// @f4 0x1419b56d0
namespace ns_hkbCharacterControllerSetup_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    void* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(Object*, int);
};


extern int hkMemoryRouter_s_memoryRouter;
void hkStringPtr_dtor(void*);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

Object* hkbCharacterControllerSetup_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->m20 != 0)
    {
        HkRemoveReference(apArg1->m20);
    }
    apArg1->m20 = 0;
    hkStringPtr_dtor(&apArg1->m10);
    if ((apArg2 & 1) != 0)
    {
        Object2* result2 = (Object2*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result2->m58->vf2(apArg1, 0x28);
    }
    return apArg1;
}
}   // namespace ns_hkbCharacterControllerSetup_scalar_deleting_dtor

// @f4 0x1419b5770
namespace ns_hkbRigidBodySetup_scalar_deleting_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void hkStringPtr_dtor(void* context);

struct ArgContext
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct TaskObject
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(ArgContext* arg, uint32_t size);
};

struct ThreadContext
{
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
    TaskObject* task;
};

ArgContext* hkbRigidBodySetup_scalar_deleting_dtor(ArgContext* arg, uint32_t flags)
{
    hkStringPtr_dtor(&arg->unk10);
    if ((flags & 1) != 0 && arg != 0)
    {
        ThreadContext* context = (ThreadContext*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        context->task->unk10(arg, 0x20);
    }
    return arg;
}
}   // namespace ns_hkbRigidBodySetup_scalar_deleting_dtor

// @f4 0x1419b57c0
namespace ns_hkbShapeSetup_scalar_deleting_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void* imp_TlsGetValue;

struct ThreadData
{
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
    void* allocator;
};

struct AllocatorBase
{
    void* vtable;
};

struct AllocatorVtable
{
    void* unk00;
    void* unk08;
    void (*free)(void* allocator, void* pointer, uint32_t size);
};

void hkStringPtr_dtor(void* object);

void* hkbShapeSetup_scalar_deleting_dtor(void* object, uint32_t flags)
{
    hkStringPtr_dtor((uint8_t*)object + 8);

    if ((flags & 1) != 0 && object != 0)
    {
        void* tls = ((void* (*)(uint32_t))imp_TlsGetValue)(hkMemoryRouter_s_memoryRouter);
        ThreadData* threadData = (ThreadData*)tls;
        AllocatorBase* allocator = (AllocatorBase*)threadData->allocator;
        AllocatorVtable* vtable = (AllocatorVtable*)allocator->vtable;
        vtable->free(allocator, object, 0x18);
    }

    return object;
}
}   // namespace ns_hkbShapeSetup_scalar_deleting_dtor

// @f4 0x142ae53c0
namespace ns_init_hkbCharacterControllerSetupClass {
extern unsigned char hkbCharacterControllerSetupClass_Members[];
extern unsigned char hkbCharacterControllerSetupClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbCharacterControllerSetupClass()
{
    hkClass_ctor(hkbCharacterControllerSetupClass, "hkbCharacterControllerSetup", 0, 40, 0, 0, 0, 0, hkbCharacterControllerSetupClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbCharacterControllerSetupClass

// @f4 0x142ae5420
namespace ns_init_hkbConstraintSetupClass {
extern unsigned char hkbConstraintSetupEnums[];
extern unsigned char hkbConstraintSetupClass_Members[];
extern unsigned char hkbConstraintSetupClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbConstraintSetupClass()
{
    hkClass_ctor(hkbConstraintSetupClass, "hkbConstraintSetup", 0, 1, 0, 0, hkbConstraintSetupEnums, 1, hkbConstraintSetupClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbConstraintSetupClass

// @f4 0x142ae5490
namespace ns_init_hkbConstraintSetupClass_Members {
extern uint64_t hkbConstraintSetupTypeEnum;
extern uint64_t hkbConstraintSetupClass_Members_0_m_enum;

void init_hkbConstraintSetupClass_Members()
{
    hkbConstraintSetupClass_Members_0_m_enum = hkbConstraintSetupTypeEnum;
}
}   // namespace ns_init_hkbConstraintSetupClass_Members

// @f4 0x142ae54a0
namespace ns_init_hkbRagdollControllerSetupClass {
extern unsigned char hkbRagdollControllerSetupEnums[];
extern unsigned char hkbRagdollControllerSetupClass_Members[];
extern unsigned char hkbRagdollControllerSetupClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbRagdollControllerSetupClass()
{
    hkClass_ctor(hkbRagdollControllerSetupClass, "hkbRagdollControllerSetup", 0, 1, 0, 0, hkbRagdollControllerSetupEnums, 1, hkbRagdollControllerSetupClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbRagdollControllerSetupClass

// @f4 0x142ae5510
namespace ns_init_hkbRagdollControllerSetupClass_Members {
extern uint64_t hkbRagdollControllerSetupTypeEnum;
extern uint64_t hkbRagdollControllerSetupClass_Members_0_m_enum;

void init_hkbRagdollControllerSetupClass_Members()
{
    hkbRagdollControllerSetupClass_Members_0_m_enum = hkbRagdollControllerSetupTypeEnum;
}
}   // namespace ns_init_hkbRagdollControllerSetupClass_Members

// @f4 0x142ae5520
namespace ns_init_hkbRigidBodySetupClass {
extern unsigned char hkbRigidBodySetupEnums[];
extern unsigned char hkbRigidBodySetup_Default[];
extern unsigned char hkbRigidBodySetupClass_Members[];
extern unsigned char hkbRigidBodySetupClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, int);

void init_hkbRigidBodySetupClass()
{
    hkClass_ctor(hkbRigidBodySetupClass, "hkbRigidBodySetup", 0, 32, 0, 0, hkbRigidBodySetupEnums, 1, hkbRigidBodySetupClass_Members, 3, hkbRigidBodySetup_Default, 0, 0, 0);
}
}   // namespace ns_init_hkbRigidBodySetupClass

// @f4 0x142ae5590
namespace ns_init_hkbRigidBodySetupClass_Members {
extern uint64_t hkbRigidBodySetupTypeEnum;
extern uint64_t hkbRigidBodySetupClass_Members_1_m_enum;

void init_hkbRigidBodySetupClass_Members()
{
    hkbRigidBodySetupClass_Members_1_m_enum = hkbRigidBodySetupTypeEnum;
}
}   // namespace ns_init_hkbRigidBodySetupClass_Members

// @f4 0x142ae55a0
namespace ns_init_hkbShapeSetupClass {
extern unsigned char hkbShapeSetupEnums[];
extern unsigned char hkbShapeSetup_Default[];
extern unsigned char hkbShapeSetupClass_Members[];
extern unsigned char hkbShapeSetupClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, int);

void init_hkbShapeSetupClass()
{
    hkClass_ctor(hkbShapeSetupClass, "hkbShapeSetup", 0, 24, 0, 0, hkbShapeSetupEnums, 1, hkbShapeSetupClass_Members, 4, hkbShapeSetup_Default, 0, 0, 0);
}
}   // namespace ns_init_hkbShapeSetupClass

// @f4 0x142ae5610
namespace ns_init_hkbShapeSetupClass_Members {
extern uint64_t hkbShapeSetupTypeEnum;
extern uint64_t hkbShapeSetupClass_Members_3_m_enum;

void init_hkbShapeSetupClass_Members()
{
    hkbShapeSetupClass_Members_3_m_enum = hkbShapeSetupTypeEnum;
}
}   // namespace ns_init_hkbShapeSetupClass_Members
