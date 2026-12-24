// Functions of Havok/common/serialize/data/native/hkDataObjectNative in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include <windows.h>

// @f4 0x1417d8c20
namespace ns_hkDataWorldNative_getContents {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x58];
    Object2* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual Object3* vf1(int);
};

struct Object3
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    int mc; // +0xc
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    void* m20; // +0x20
    unsigned char m28; // +0x28
};

struct Object4
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object5
{
    void* m0; // +0x0
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkDataObjectNative_vftable[];
void hkClassAccessor_ctor_hkVariant(void*, void*);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int, void*);

void* hkDataWorldNative_getContents(Object4* apArg1, Object5* apArg2)
{
    Object* result = (Object*)(TlsGetValue(hkMemoryRouter_s_memoryRouter, apArg2));
    Object3* result2 = (Object3*)result->m58->vf1(0x30);
    Object3* value5;
    if (result2 != 0)
    {
        result2->m8 = 0xffff0000;
        result2->mc = 0;
        result2->m0 = hkDataObjectNative_vftable;
        hkClassAccessor_ctor_hkVariant(&result2->m10, &apArg1->m40);
        result2->m20 = apArg1;
        result2->m28 = 0;
        value5 = result2;
    }
    else
    {
        value5 = 0;
    }
    apArg2->m0 = value5;
    if (value5 != 0)
    {
        ++(*(unsigned short*)&value5->m8);
        ++value5->mc;
    }
    return apArg2;
}
}   // namespace ns_hkDataWorldNative_getContents

// @f4 0x1417d8cc0
namespace ns_hkDataWorldNative_newObject {
struct Target;
struct Provider;
struct Item;
struct Registry;
struct Factory;
struct GlobalObject;

struct Context {
    void* unk00;
    void* unk08;
    Target* unk10;
};

struct Source {
    Provider* unk00;
};

struct Provider {
    virtual void unk00();
    virtual void unk08();
    virtual void* unk10();
};

struct Target {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual Item* unk28(void* arg);
};

struct Item {
};

struct Registry {
    virtual void unk00();
    virtual void* unk08(uint32_t key);
};

struct TlsBlock {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    Registry* unk58;
};

struct GlobalObject {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Factory* unk20();
};

struct Factory {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void* unk40(void* arg);
};

struct Local {
    void* unk00;
    void* unk08;
};

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void* hkSingleton_hkBuiltinTypeRegistry_s_instance;
extern "C" {

uint32_t hkClass_getObjectSize(Item* item);
void hkString_memSet(void* target, void* arg, uint32_t flags);
void hkTypeInfo_finishLoadedObject(void* target, void* context, uint32_t flags);
void hkNativeDataObjectImplCreate_hkDataObjectNative(Local* out, Context* context, uint32_t flags);
}

void hkDataWorldNative_newObject(Context* context, Source* source)
{
    Target* target = context->unk10;
    void* value = source->unk00->unk10();
    Item* item = target->unk28(value);
    uint32_t key = hkClass_getObjectSize(item);
    TlsBlock* tls = static_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    void* result = tls->unk58->unk08(key);
    Local local;
    local.unk08 = item;
    local.unk00 = result;
    if (result != 0) {
        uint32_t code = hkClass_getObjectSize(item);
        hkString_memSet(local.unk00, nullptr, code);
        Factory* factory = (*reinterpret_cast<GlobalObject**>(&hkSingleton_hkBuiltinTypeRegistry_s_instance))->unk20();
        void* value2 = source->unk00->unk10();
        void* derived = factory->unk40(value2);
        if (derived != 0)
            hkTypeInfo_finishLoadedObject(derived, local.unk00, 0);
    }
    hkNativeDataObjectImplCreate_hkDataObjectNative(&local, context, 0);
}
}   // namespace ns_hkDataWorldNative_newObject

// @f4 0x1417d8db0
namespace ns_hkDataWorldNative_newClass {
// The native data world has no array storage of its own.
// src: PC_PDB_2019 0x1417d8db0
extern "C" void* hkDataWorldNative_newClass()
{
    return NULL;
}
}   // namespace ns_hkDataWorldNative_newClass

// @f4 0x1417d8dc0
namespace ns_hkDataWorldNative_newArray {
struct Obj
{
    void* hkDataWorldNative_newArray();
};

void* Obj::hkDataWorldNative_newArray()
{
    return 0;
}
}   // namespace ns_hkDataWorldNative_newArray

// @f4 0x1417d8dd0
namespace ns_hkDataWorldNative_getType {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkDataWorldNative_getType(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_hkDataWorldNative_getType

// @f4 0x1417d8de0
namespace ns_hkDataWorldNative_findAllClasses {
struct LocalArray {
    void** data;
    int32_t count;
    int32_t capacity;
    inline void*& operator[](int i) { return data[i]; }
    inline int getSize() const { return count; }
};

struct Output {
    void** data;
    int32_t count;
    int32_t capacity;
};

struct Source {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30(LocalArray* out);
};

struct Object {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void* unk50(void* value);
    uint64_t unk08Pad;
    Source* source;
};

struct AllocatorVtable {
    void (*unk00)();
    void (*unk08)();
    void (*unk10)();
    void (*unk18)();
    void (*unk20)(void* self, void* data, uint32_t sizeBytes);
};

struct AllocatorObject {
    AllocatorVtable* vtable;
};

extern "C" uint8_t hkContainerTempAllocator_s_alloc;
extern "C" AllocatorObject hkContainerHeapAllocator_s_alloc;

extern "C" uint8_t* hkClass_getFlags_hkClass(void* element);
extern "C" void* hkClass_getName(void* element);
extern "C" void hkArrayUtil_reserveMore(void* manager, Output* output, uint32_t itemSize);

void hkDataWorldNative_findAllClasses(Object* object, Output* output)
{
    Source* source = object->source;
    if (source == 0)
        return;

    LocalArray local;
    local.data = 0;
    local.count = 0;
    local.capacity = (int32_t)0x80000000;
    source->unk30(&local);

    for (int i = 0; i < local.getSize(); i++) {
        if (*hkClass_getFlags_hkClass(local[i]) & 1)
            continue;
        void* result = object->unk50(hkClass_getName(local[i]));
        int32_t maxCount = output->capacity & 0x3fffffff;
        if (output->count == maxCount)
            hkArrayUtil_reserveMore(&hkContainerTempAllocator_s_alloc, output, 8);
        output->data[output->count] = result;
        output->count++;
    }

    int32_t capacity = local.capacity;
    local.count = 0;
    if (capacity >= 0) {
        AllocatorVtable* vtable = hkContainerHeapAllocator_s_alloc.vtable;
        int numBytes = (capacity & 0x3fffffff) * 8;
        vtable->unk20(&hkContainerHeapAllocator_s_alloc, local.data, numBytes);
    }
}
}   // namespace ns_hkDataWorldNative_findAllClasses

// @f4 0x1417d8f10
namespace ns_hkDataWorldNative_findClass {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10;
    uint8_t pad18[0x10];
    unsigned char m28;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void* vf5(void*);
};

struct Object3
{
    uint8_t pad0[0x58];
    Object4* m58;
};

struct Object4
{
    virtual void vf0();
    virtual Object5* vf1(int);
};

struct Object5
{
    void* m0;
    unsigned int m8;
    int mc;
    void* m10;
    void* m18;
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkDataClassNative_vftable[];
void* hkCachedHashMap_getWithDefault_hkStringMap(void*, void*, int);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(void*, void*, Object5*);
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

void* hkDataWorldNative_findClass(Object* apArg1, void* apArg2)
{
    void* value3;
    if (apArg2 != 0)
    {
        void* result = hkCachedHashMap_getWithDefault_hkStringMap(&apArg1->m28, apArg2, 0);
        if (result != 0)
        {
            return result;
        }
        void* result2 = apArg1->m10->vf5(apArg2);
        value3 = result2;
    }
    else
    {
        value3 = 0;
    }
    Object3* result3 = (Object3*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Object5* result4 = (Object5*)result3->m58->vf1(0x20);
    Object5* value7;
    if (result4 != 0)
    {
        result4->m8 = 0xffff0000;
        result4->mc = 0;
        result4->m0 = hkDataClassNative_vftable;
        result4->m10 = value3;
        result4->m18 = apArg1;
        value7 = result4;
    }
    else
    {
        value7 = 0;
    }
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(&apArg1->m28, apArg2, value7);
    return value7;
}
}   // namespace ns_hkDataWorldNative_findClass

// @f4 0x1417d8fd0
namespace ns_hkDataWorldNative_findObject {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x58];
    Object2* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1(int);
};

struct Object3
{
    void* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x8];
    unsigned short m8; // +0x8
    uint8_t pada[0x2];
    int mc; // +0xc
};

extern int hkMemoryRouter_s_memoryRouter;
Object4* hkDataObjectNative_ctor(void*, void*, void*);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int, void*, void*);

void* hkDataWorldNative_findObject(void* apArg1, Object3* apArg2, void* apArg3)
{
    Object* result = (Object*)(TlsGetValue(hkMemoryRouter_s_memoryRouter, apArg2, apArg3));
    void* result2 = result->m58->vf1(0x30);
    Object4* value4 = (Object4*)result2;
    if (result2 != 0)
    {
        Object4* result3 = (Object4*)(hkDataObjectNative_ctor(result2, apArg3, apArg1));
        value4 = result3;
    }
    apArg2->m0 = value4;
    if (value4 != 0)
    {
        ++value4->m8;
        ++value4->mc;
    }
    return apArg2;
}
}   // namespace ns_hkDataWorldNative_findObject
