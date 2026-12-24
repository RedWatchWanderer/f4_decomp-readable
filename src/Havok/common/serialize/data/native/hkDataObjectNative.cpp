// Functions of Havok/common/serialize/data/native/hkDataObjectNative in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include <windows.h>
#include <intrin.h>
#include <stdint.h>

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
void hkNativeDataObjectImplCreate(Local* out, Context* context, uint32_t flags);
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
    hkNativeDataObjectImplCreate(&local, context, 0);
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

extern "C" uint8_t* hkClass_getFlags(void* element);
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
        if (*hkClass_getFlags(local[i]) & 1)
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
void* hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(void*, void*, int);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(void*, void*, Object5*);
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

void* hkDataWorldNative_findClass(Object* apArg1, void* apArg2)
{
    void* value3;
    if (apArg2 != 0)
    {
        void* result = hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(&apArg1->m28, apArg2, 0);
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

// @f4 0x1417d9040
namespace ns_hkDataWorldNative_wrapObject {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void hkNativeDataObjectImplCreate(void*, void*, int);

void hkDataWorldNative_wrapObject(void* apArg1, void* apArg2, void* apArg3)
{
    StackObj20 tmp;
    tmp.m0 = apArg2;
    tmp.m8 = apArg3;
    hkNativeDataObjectImplCreate(&tmp, apArg1, 0);
}
}   // namespace ns_hkDataWorldNative_wrapObject

// @f4 0x1417d9070
namespace ns_hkDataWorldNative_setContents {
class hkClass;
class hkClassNameRegistry;
class hkDataWorldNative;
class hkVariantDataUtil;
class hkVtableClassRegistry;
class hkClass {
public:
    char const * getName() const;
};
class hkDataWorldNative {
public:
    void setContents(void * object, hkClass const & klass);
};
class hkVariantDataUtil {
public:
    static hkClass const * findMostDerivedClass(void const *, hkVtableClassRegistry const *, hkClassNameRegistry const *);
};

uint8_t * hkClass_hasVtable(uint8_t *, uint8_t *);

// src: PC_PDB_2019 0x1417d9070
void hkDataWorldNative::setContents(void * object, hkClass const & klass)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)object;
    uint8_t * a2 = (uint8_t *)&klass;
    int64_t *v1;
    int64_t v2;
    char *v3;
    uint64_t v4;
    uint8_t *v5;
    uint8_t *v6;
    uint64_t home_8;

    *(uint8_t **)(self + 0x40) = a1;
    v1 = *(int64_t **)(self + 0x10);
    v2 = *v1;
    v3 = ((char *)(((hkClass *)(a2))->getName()));
    v4 = (*(uint64_t (**)(int64_t *, char *))(v2 + 0x28))(v1,v3);
    v5 = hkClass_hasVtable(a2,(uint8_t *)(&home_8));
    if (*v5 != (uint8_t)0x0) {
        v6 = ((uint8_t *)(hkVariantDataUtil::findMostDerivedClass((void const *)(a1), (hkVtableClassRegistry const *)(*(uint8_t **)(self + 0x18)), (hkClassNameRegistry const *)(*(uint8_t **)(self + 0x10)))));
        *(uint8_t **)(self + 0x48) = v6;
    }
    else {
        *(uint64_t *)(self + 0x48) = v4;
    }
    if (*(int64_t *)(self + 0x48) == 0) {
        *(uint64_t *)(self + 0x40) = 0;
    }
    return;
}
}   // namespace ns_hkDataWorldNative_setContents

// @f4 0x1417d9100
namespace ns_hkDataWorldNative_setClassRegistry {
struct Object;

struct Object
{
    char pad0[0x10];
    void* m10; // +0x10
};

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf2();
    virtual void vf1();
    virtual void vf3();
    int m8; // +0x8
};

static inline void HkAddReference(void* __restrict p)
{
    HkReferencedObject* __restrict o = (HkReferencedObject*)p;
    if ((((&o->m8)[0] >> 16) & 0xffff) != 0)
    {
        long oldVal, newVal;
        long* word = (long*)&o->m8;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* __restrict p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if ((((&o->m8)[0] >> 16) & 0xffff) != 0)
    {
        long* __restrict word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | (0xffff & (oldVal - 1));
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hkDataWorldNative_setClassRegistry(Object* apArg1, void* apArg2)
{
    if (0 != apArg2)
    {
        HkAddReference(apArg2);
    }
    if (0 != (&apArg1->m10)[0])
    {
        HkRemoveReference((&apArg1->m10)[0]);
    }
    (&apArg1->m10)[0] = apArg2;
}
}   // namespace ns_hkDataWorldNative_setClassRegistry

// @f4 0x1417d9190
namespace ns_hkDataWorldNative_setVtableRegistry {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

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

void hkDataWorldNative_setVtableRegistry(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        HkAddReference(apArg2);
    }
    if (apArg1->m18)
    {
        HkRemoveReference(apArg1->m18);
    }
    apArg1->m18 = apArg2;
}
}   // namespace ns_hkDataWorldNative_setVtableRegistry

// @f4 0x1417d9220
namespace ns_hkDataWorldNative_getTypeFromMemberType {
struct Object;

struct Object
{
    uint8_t pad0[0x58];
    unsigned char m58; // +0x58
};

void hkDataObjectUtil_getTypeFromMemberType(void*);

void hkDataWorldNative_getTypeFromMemberType(Object* apArg1)
{
    hkDataObjectUtil_getTypeFromMemberType(&apArg1->m58);
}
}   // namespace ns_hkDataWorldNative_getTypeFromMemberType

// @f4 0x1417d9390
namespace ns_hkDataArrayNative_setObject {
class hkDataObjectImpl {
public:
    void* unk00;
    void* unk08;
    void* field10;
    void* field18;
};

extern "C" void hkVariantDataUtil_setPointer(void* a, void* b, void* address, bool flag);

// src: PC_PDB_2019 0x1417d9390
class hkDataArrayNative {
public:
    virtual void setObject(int index, hkDataObjectImpl* val);

private:
    void* unk08;
    void* m_world;
    void* m_address;
    int m_arraySize;
    int m_elementStride;
    int m_nativeType;
};

void hkDataArrayNative::setObject(int index, hkDataObjectImpl* val)
{
    if (m_nativeType == 0x19) return;
    int offset = m_elementStride * index;
    char* target = (char*)m_address + offset;
    hkVariantDataUtil_setPointer(val->field18, val->field10, target, true);
}
}   // namespace ns_hkDataArrayNative_setObject

// @f4 0x1417d93c0
namespace ns_hkRefPtr_hkClassNameRegistry_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};


Object* hkRefPtr_hkClassNameRegistry_ctor(Object* apArg1)
{
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace ns_hkRefPtr_hkClassNameRegistry_ctor

// @f4 0x1417d93d0
namespace ns_hkRefPtr_hkTypeInfoRegistry_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};


Object* hkRefPtr_hkTypeInfoRegistry_ctor(Object* apArg1)
{
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace ns_hkRefPtr_hkTypeInfoRegistry_ctor

// @f4 0x1417d93e0
namespace ns_hkRefPtr_hkVtableClassRegistry_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};


Object* hkRefPtr_hkVtableClassRegistry_ctor(Object* apArg1)
{
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace ns_hkRefPtr_hkVtableClassRegistry_ctor

// @f4 0x1417d93f0
namespace ns_hkStringMap_hkDataClassNative_hkContainerHeapAllocator_ctor {
// src: PC_PDB_2019 0x1417d93f0
// hkStringMap<hkDataClassNative*, hkContainerHeapAllocator>::hkStringMap
// Starts the map empty.

class hkDataClassNative;

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator
{
};

// The hash table a string map is built on.
template <typename OPS, typename ALLOC>
struct hkCachedHashMap
{
public:
	hkCachedHashMap(OPS a_ops);
};

template <typename KEY, typename ALLOC>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, ALLOC>
{
public:
	hkStringMap();
};

template <typename KEY, typename ALLOC>
hkStringMap<KEY, ALLOC>::hkStringMap()
	: hkCachedHashMap<hkStringMapOperations, ALLOC>(hkStringMapOperations())
{
}

template class hkStringMap<hkDataClassNative*, hkContainerHeapAllocator>;
}   // namespace ns_hkStringMap_hkDataClassNative_hkContainerHeapAllocator_ctor

// @f4 0x1417d9410
namespace ns_hkDataArrayNative_ctor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    int mc; // +0xc
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
    int m2c; // +0x2c
    void* m30; // +0x30
    void* m38; // +0x38
    int m40; // +0x40
    uint8_t pad44[0x4];
    void* m48; // +0x48
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void* vf25(int, int, void*, int);
};

extern unsigned char hkDataArrayNative_vftable[];

Object* hkDataArrayNative_ctor(Object* apArg1, Object2* apArg2, void* apArg3, int apArg4, int apArg5, int apArg6, int apArg7, void* apArg8, int apArg9, void* apArg10)
{
    apArg1->m10 = apArg2;
    apArg1->m18 = apArg3;
    apArg1->m20 = apArg4;
    apArg1->m8 = 0xffff0000;
    apArg1->mc = 0;
    apArg1->m2c = apArg7;
    apArg1->m30 = apArg8;
    apArg1->m28 = apArg6;
    apArg1->m0 = hkDataArrayNative_vftable;
    apArg1->m24 = apArg5;
    apArg1->m40 = apArg9;
    apArg1->m48 = apArg10;
    apArg1->m38 = apArg2->vf25(apArg6, apArg7, apArg8, apArg9);
    return apArg1;
}
}   // namespace ns_hkDataArrayNative_ctor

// @f4 0x1417d94d0
namespace ns_hkDataObjectNative_ctor_hkDataObject_Handle {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint8_t hkDataObjectNative_vftable[];
extern void hkClassAccessor_ctor_hkClass(uint64_t, uint64_t, uint64_t);

uint64_t * hkDataObjectNative_ctor(uint64_t *argument1,uint64_t *argument2,int64_t argument3)
{
  int64_t value1;

  *(uint32_t *)(argument1 + 1) = 0xffff0000;
  *(uint32_t *)((int64_t)argument1 + 0xc) = 0;
  *argument1 = reinterpret_cast<uint64_t>(hkDataObjectNative_vftable);
  value1 = argument2[1];
  if (value1 == 0) {
    value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(argument3 + 0x18) + 0x30)))((uint64_t)(*(int64_t **)(argument3 + 0x18)), (uint64_t)(*argument2));
  }
  hkClassAccessor_ctor_hkClass((uint64_t)(argument1 + 2), (uint64_t)(*argument2), (uint64_t)(value1));
  argument1[4] = argument3;
  *(uint8_t *)(argument1 + 5) = 0;
  return argument1;
}
}   // namespace ns_hkDataObjectNative_ctor_hkDataObject_Handle

// @f4 0x1417d9540
namespace ns_hkDataObjectNative_ctor_hkVariant {
extern const void* const hkDataObjectNative_vftable;

struct hkVariant {
    void* m_object;
    const void* m_class;
};

struct hkClassAccessor_7d9540 {
    uint64_t data[2];
};

struct hkBool_7d9540 {
    char m_bool;
};

struct hkDataWorldNative;

struct hkDataObjectImpl {
    const void* vtable;
    uint32_t field08;
    uint32_t field0c;
};

struct hkDataObjectNative_7d9540 : hkDataObjectImpl {
    hkClassAccessor_7d9540 m_object;
    hkDataWorldNative* m_world;
    hkBool_7d9540 m_hasOwnedRef;

    hkDataObjectNative_7d9540(hkVariant const& v, hkDataWorldNative* world, hkBool_7d9540 hasOwnedRef);
};

void hkClassAccessor_ctor_hkVariant(hkClassAccessor_7d9540* accessor, const hkVariant* v);

// src: PC_PDB_2019 0x1417d9540
hkDataObjectNative_7d9540::hkDataObjectNative_7d9540(hkVariant const& v, hkDataWorldNative* world, hkBool_7d9540 hasOwnedRef)
{
    this->field08 = 0xffff0000;
    this->field0c = 0;
    this->vtable = &hkDataObjectNative_vftable;
    hkClassAccessor_ctor_hkVariant(&this->m_object, &v);
    this->m_world = world;
    this->m_hasOwnedRef = hasOwnedRef;
}
}   // namespace ns_hkDataObjectNative_ctor_hkVariant

// @f4 0x1417d9590
namespace ns_hkRefPtr_hkTypeInfoRegistry_dtor {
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
}   // namespace ns_hkRefPtr_hkTypeInfoRegistry_dtor

// @f4 0x1417d95f0
namespace ns_hkRefPtr_hkVtableClassRegistry_dtor {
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
}   // namespace ns_hkRefPtr_hkVtableClassRegistry_dtor

// @f4 0x1417d9700
namespace ns_hkDataWorldNative_operator_delete {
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

void hkDataWorldNative_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkDataWorldNative_operator_delete

// @f4 0x1417d9750
namespace ns_hkRefPtr_hkClassNameRegistry_operator_assign {
class hkReferencedObject {
public:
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

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x1417d9750
template <>
void hkRefPtr<Obj>::operator=(Obj* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkClassNameRegistry_operator_assign

// @f4 0x1417d97e0
namespace ns_hkRefPtr_hkTypeInfoRegistry_operator_assign {
class hkReferencedObject {
public:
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

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x1417d97e0
template <>
void hkRefPtr<Obj>::operator=(Obj* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkTypeInfoRegistry_operator_assign

// @f4 0x1417d9870
namespace ns_hkRefPtr_hkVtableClassRegistry_operator_assign {
class hkReferencedObject {
public:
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

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x1417d9870
template <>
void hkRefPtr<Obj>::operator=(Obj* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkVtableClassRegistry_operator_assign

// @f4 0x1417d9950
namespace ns_hkDataArrayNative_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkDataRefCounted_vftable;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkDataRefCounted_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x50 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkDataArrayNative_scalar_deleting_dtor

// @f4 0x1417d99b0
namespace ns_hkDataClassNative_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkDataRefCounted_vftable;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkDataRefCounted_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x20 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkDataClassNative_scalar_deleting_dtor

// @f4 0x1417d9a10
namespace ns_hkDataObjectNative_scalar_deleting_dtor {
// src: PC_PDB_2019 0x1417d9a10

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern int hkMemoryRouter_s_memoryRouter;

extern void hkDataObjectNative_dtor(void* self);

class FreeAllocator {
public:
    virtual void Method0();
    virtual void Method1();
    virtual void Free(void* p, unsigned int size);
};

class MemoryRouter {
public:
    char m_pad[0x58];
    FreeAllocator* m_allocator;
};

class DataObject {
public:
    char m_pad[0xa];
    unsigned short m_memSizeAndFlags;
    char m_rest[48 - 0xc];
};

void* hkDataObjectNative_scalar_deleting_dtor(DataObject* self, unsigned int flags) {
    hkDataObjectNative_dtor(self);
    if (flags & 1) {
        unsigned long long size = sizeof(DataObject);
        unsigned short stored = self->m_memSizeAndFlags;
        if (stored != 0xffff)
            size = stored;
        MemoryRouter* router = static_cast<MemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->m_allocator->Free(self, static_cast<unsigned int>(size));
    }
    return self;
}
}   // namespace ns_hkDataObjectNative_scalar_deleting_dtor

// @f4 0x1417d9a70
namespace ns_hkDataWorldNative_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkDataWorldNative_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkDataWorldNative_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x168 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkDataWorldNative_scalar_deleting_dtor

// @f4 0x1417d9ad0
namespace ns_hkDataClassNative_fillMemberInfo_hkDataClassImpl {
extern void* s_hkDataObjectTupeAttributeID;

void* hkClassMember_getClass(void* arg);
void* hkClassMember_getAttribute(void* arg, void* global);
void hkClassMemberAccessor_ctor_hkVariant(void* key, void* found, const char* name);
void* hkClassMemberAccessor_asCstring(void* key, int index);
void* hkClass_getName(void* obj);
int hkString_strCmp(void* obj, const char* name);
uint32_t hkClassMember_getCstyleArraySize(void* arg);

struct Motion
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct Factory
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void* byName(void* name);
};

struct Arg3
{
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
    uint8_t unk19;
    uint16_t unk1a;
    uint16_t flags;
};

struct Arg4
{
    void* unk00;
    void* unk08;
    void* unk10;
};

struct LocalKey
{
    __m128 unk00;
};

struct Arg2
{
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
    virtual void unk50();
    virtual void unk58();
    virtual Motion* getMotion();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void* apply(uint32_t mode, uint32_t kind, void* object, uint32_t extra);

    uint64_t unk08Data;
    Factory* factory;
    uint64_t unk18Data;
    uint64_t unk20Data;
    uint64_t unk28Data;
    uint64_t unk30Data;
    uint64_t unk38Data;
    uint64_t unk40Data;
    uint64_t unk48Data;
    uint8_t unk50Flag;
};

void* hkDataClassNative_fillMemberInfo_hkDataClassImpl(void* arg1, Arg2* arg2, Arg3* arg3, Arg4* arg4)
{
    Motion* motion = arg2->getMotion();

    void* head = arg3->unk00;
    arg4->unk08 = arg1;
    arg4->unk00 = head;

    void* result;
    if (((uint8_t)(arg3->flags >> 10) & 1) != 0 && arg2->unk50Flag == 0)
    {
        result = motion->unk20;
    }
    else
    {
        void* object = hkClassMember_getClass(arg3);
        void* target = object;

        if (object != nullptr)
        {
            void* found = hkClassMember_getAttribute(arg3, s_hkDataObjectTupeAttributeID);
            if (found != nullptr)
            {
                LocalKey key;
                hkClassMemberAccessor_ctor_hkVariant(&key, found, "typeName");
                Factory* factory = arg2->factory;
                void** vtable = *(void***)factory;
                void* entry = hkClassMemberAccessor_asCstring(&key, 0);
                target = ((void* (*)(void*, void*))vtable[5])(factory, *(void**)entry);
            }
            else
            {
                void* typed = hkClass_getName(object);
                if (hkString_strCmp(typed, "hkpMaxSizeMotion") == 0)
                    target = arg2->factory->byName((void*)"hkpMotion");
            }
        }

        uint32_t kind = arg3->unk19;
        uint32_t mode = arg3->unk18;
        void** vtable = *(void***)arg2;
        uint32_t extra = hkClassMember_getCstyleArraySize(arg3);
        result = ((void* (*)(Arg2*, uint32_t, uint32_t, void*, uint32_t))vtable[25])(arg2, mode, kind, target, extra);
    }

    arg4->unk10 = result;
    return result;
}
}   // namespace ns_hkDataClassNative_fillMemberInfo_hkDataClassImpl

// @f4 0x1417d9c00
namespace ns_hkDataClassNative_getAllMemberHandles {
struct NodeList {
    void** items;
    int32_t count;
};

struct Container {
    uint8_t unk00[0x10];
    void* head;
};

int hkClass_getNumDeclaredMembers(void* node);
void* hkClass_getMember(void*,uint32_t);
void* hkClass_getParent(void* node);

void hkDataClassNative_getAllMemberHandles(Container* container, NodeList* list)
{
    void** end = list->items + list->count;
    void* node = container->head;
    while (node != 0)
    {
        int count = hkClass_getNumDeclaredMembers(node);
        end -= count;
        for (int i = 0; i < count; ++i)
            end[i] = hkClass_getMember(node, i);
        node = hkClass_getParent(node);
    }
}
}   // namespace ns_hkDataClassNative_getAllMemberHandles

// @f4 0x1417d9cb0
namespace ns_hkArrayBase_hkDataClassImpl_pushBack {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hkDataClassImpl;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x1417d9cb0
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkDataClassImpl*>::_pushBack(hkMemoryAllocator& alloc, hkDataClassImpl* const& t);
}   // namespace ns_hkArrayBase_hkDataClassImpl_pushBack

// @f4 0x1417d9d00
namespace ns_hkDataArrayNative_setAll_hkClassMember {
struct Info {
    int16_t unk00;
    uint8_t unk02[0xe];
    int16_t value;
};

struct Object {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void getInfo(int mode);
    uint64_t unk08_data;
    uint64_t unk10_data;
    void* target;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t mode;
};
uint16_t* hkClassMember_getClassMemberTypeProperties(uint32_t);
void hkString_memCpy(void*, const uint16_t*, int32_t);

void hkDataArrayNative_setAll_hkClassMember(Object* object, int mode, void* data, int count)
{
    int effectiveMode = mode;
    if (mode == 4)
    {
        uint32_t current = object->mode;
        if (current == 1)
            effectiveMode = 1;
        else if (current == 2)
            effectiveMode = 2;
    }

    if (effectiveMode == object->mode)
    {
        object->getInfo(count);
        Info* info = reinterpret_cast<Info*>(hkClassMember_getClassMemberTypeProperties(effectiveMode));
        hkString_memCpy(object->target, reinterpret_cast<const uint16_t*>(data), info->value * count);
    }
}
}   // namespace ns_hkDataArrayNative_setAll_hkClassMember

// @f4 0x1417d9d80
namespace ns_hkDataObjectNative_accessByName {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class hkClassMember;
struct _hkDataObject_MemberHandle;
class hkDataObjectImpl;

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) : m_bool(b) {}
    char m_bool;
};

class hkClassAccessor
{
public:
    void* m_object;
    const void* m_class;
};

class hkDataObject_Value
{
public:
    hkDataObject_Value(hkDataObjectImpl* impl, const _hkDataObject_MemberHandle* handle) : m_impl(impl), m_handle(handle) {}
    hkDataObjectImpl* m_impl;
    const _hkDataObject_MemberHandle* m_handle;
};

class hkDataObjectNative
{
public:
    hkDataObject_Value accessByName(const char* name);
    void* vtable;
    uint8_t pad8[0x8];
    hkClassAccessor m_object;
};

void hkClassMemberAccessor_ctor_hkVariant(void*, hkClassAccessor*, const char*);
hkBool* hkClassMemberAccessor_isOk(void*, hkBool*);
const _hkDataObject_MemberHandle* hkClassMemberAccessor_getClassMember(void*);

// src: PC_PDB_2019 0x1417d9d80
hkDataObject_Value hkDataObjectNative::accessByName(const char* name)
{
    unsigned char mem[16]; // hkClassMemberAccessor
    hkClassMemberAccessor_ctor_hkVariant(mem, &m_object, name);
    hkBool ok;
    if (hkClassMemberAccessor_isOk(mem, &ok)->m_bool != 0)
    {
        return hkDataObject_Value(reinterpret_cast<hkDataObjectImpl*>(this), hkClassMemberAccessor_getClassMember(mem));
    }
    return hkDataObject_Value(0, 0);
}
}   // namespace ns_hkDataObjectNative_accessByName

// @f4 0x1417d9e00
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkDataArrayNative_asArray {
// src: rebuilt from the listing and PDB layouts; hkDataRefCounted from Havok 2014 SDK Common/Serialize/Data/hkDataObjectImpl.h:23-71 (fields/ctor); asArray(int) virtual name from the ARRAY macro at hkDataObjectImpl.h:105; calcElementSize signature from Common/Base/Reflection/Util/hkVariantDataUtil.h:132
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

class hkClass
{
public:
    const hkClassMember* getMemberByName(const char* name) const;
    int getObjectSize() const throw();
};
class hkVariantDataUtil { public: static hk_size_t calcElementSize(hkClassMember::Type type, hkClassMember::Type subType, const hkClass* klass, int tupleSize) throw(); };
class hkDataClassImpl;
class hkDataObjectImpl;
class hkDataClass;
class hkDataObject;
class hkDataWorld;
class hkDataWorldNative;

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() {}
    hkDataRefCounted() : m_memSizeAndExternalCount(0xffff0000), m_count(0) {}
    mutable hkUint32 m_memSizeAndExternalCount;
    mutable hkInt32 m_count;
};

class hkDataArrayImpl : public hkDataRefCounted
{
public:
    virtual hkDataArrayImpl* swizzleObjectMember(const char* name) const { return 0; }
    virtual hkDataArrayImpl* asArray(int index) const { return 0; }
};

class hkDataWorld : public hkReferencedObject
{
public:
    virtual void newClass() = 0;
    virtual void newObject() const = 0;
    virtual void newArray() const = 0;
    virtual void getType() const = 0;
    virtual void getContents() const = 0;
    virtual void findAllClasses() const = 0;
    virtual void findClass() const = 0;
    virtual void findObject() const = 0;
    virtual void getTypeManager() = 0;
    virtual void renameClass();
    virtual void removeClass();
    virtual void setClassVersion();
    virtual void setClassParent();
    virtual void addClassMember();
    virtual void setClassMemberDefault();
    virtual void renameClassMember();
    virtual void removeClassMember();
    virtual void findObjectsByBaseClass() const;
    virtual void findObjectsByExactClass() const;
    virtual void castObject();
    virtual void copyClassFromWorld();
};

class hkDataWorldNative : public hkDataWorld
{
public:
    virtual void* getTypeFromMemberType(hkClassMember::Type mtype, hkClassMember::Type stype, const hkClass* klass, int count) throw();
};

class hkDataArrayNative : public hkDataArrayImpl
{
public:
    hkDataArrayNative(hkDataWorldNative* world, void* address, int arraySize, int elementStride,
                      hkClassMember::Type type, hkClassMember::Type subType, const hkClass* klass, int tupleCount) throw()
        : m_world(world), m_address(address), m_arraySize(arraySize), m_elementStride(elementStride),
          m_nativeType(type), m_nativeSubType(subType), m_class(klass), m_tupleCount(tupleCount), m_arrayObject(0)
    {
        m_dataType = (hkTypeManager_Type*)world->getTypeFromMemberType(type, subType, klass, tupleCount);
    }
    virtual hkDataArrayImpl* swizzleObjectMember(const char* name) const;
    virtual hkDataArrayImpl* asArray(int index) const;

    typedef void hkTypeManager_Type;
    hkDataWorldNative* m_world;   // 0x10
    void* m_address;   // 0x18
    int m_arraySize;   // 0x20
    int m_elementStride;   // 0x24
    hkClassMember::Type m_nativeType;   // 0x28
    hkClassMember::Type m_nativeSubType;   // 0x2c
    const hkClass* m_class;   // 0x30
    hkTypeManager_Type* m_dataType;   // 0x38
    int m_tupleCount;   // 0x40
    void* m_arrayObject;   // 0x48
    void* operator new(size_t n) throw() { return hkMemoryRouter::getInstance().heap().blockAlloc((int)n); }
};

hkDataArrayImpl* hkDataArrayNative::asArray(int index) const
{
    void* addr = (char*)m_address + index * m_elementStride;
    if (m_tupleCount)
    {
        int size;
        if (m_nativeType == 0x19) size = m_class->getObjectSize();
        else size = hkClassMember::getClassMemberTypeProperties(m_nativeType).m_size;
        return new hkDataArrayNative(m_world, addr, m_tupleCount, size, m_nativeType, m_nativeSubType, m_class, 0);
    }
    else if (m_nativeType == 0x16)
    {
        struct Array { void* p; int s; };
        const Array* a = (Array*)addr;
        int size = (int)hkVariantDataUtil::calcElementSize(m_nativeSubType, (hkClassMember::Type)0, m_class, 0);
        return new hkDataArrayNative(m_world, a->p, a->s, size, m_nativeSubType, (hkClassMember::Type)0, m_class, 0);
    }
    return 0;
}
}   // namespace ns_hkDataArrayNative_asArray
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417da270
namespace ns_hkDataArrayNative_asInt64 {
extern void hkVariantDataUtil_getInt(uint64_t, uint64_t, uint64_t);

void hkDataArrayNative_asInt64(int64_t argument1,int argument2)
{
  hkVariantDataUtil_getInt((uint64_t)(*(uint32_t *)(argument1 + 0x28)), (uint64_t)(*(uint32_t *)(argument1 + 0x2c)), (uint64_t)((int64_t)(*(int *)(argument1 + 0x24) * argument2) + *(int64_t *)(argument1 + 0x18)));
  return;
}
}   // namespace ns_hkDataArrayNative_asInt64

// @f4 0x1417da290
namespace ns_hkDataArrayNative_asInt {
extern void hkVariantDataUtil_getInt(uint64_t, uint64_t, uint64_t);

void hkDataArrayNative_asInt(int64_t argument1,int argument2)
{
  hkVariantDataUtil_getInt((uint64_t)(*(uint32_t *)(argument1 + 0x28)), (uint64_t)(*(uint32_t *)(argument1 + 0x2c)), (uint64_t)((int64_t)(*(int *)(argument1 + 0x24) * argument2) + *(int64_t *)(argument1 + 0x18)));
  return;
}
}   // namespace ns_hkDataArrayNative_asInt

// @f4 0x1417da2b0
namespace ns_hkDataObjectNative_asInt {
extern void hkVariantDataUtil_getInt(uint64_t, uint64_t, uint64_t);
extern void hkClassMemberAccessor_ctor_hkClassMember(uint64_t, uint64_t, uint64_t);
extern uint64_t hkClassMemberAccessor_getAddress(uint64_t);

void hkDataObjectNative_asInt(int64_t argument1,int64_t argument2)
{
  uint8_t value1;
  uint8_t value2;
  uint64_t value3;
  uint8_t buffer18 [16];

  hkClassMemberAccessor_ctor_hkClassMember((uint64_t)(buffer18), (uint64_t)(*(uint64_t *)(argument1 + 0x10)), (uint64_t)(argument2));
  value1 = *(uint8_t *)(argument2 + 0x19);
  value2 = *(uint8_t *)(argument2 + 0x18);
  value3 = hkClassMemberAccessor_getAddress((uint64_t)(buffer18));
  hkVariantDataUtil_getInt((uint64_t)(value2), (uint64_t)(value1), (uint64_t)(value3));
  return;
}
}   // namespace ns_hkDataObjectNative_asInt

// @f4 0x1417da300
namespace ns_hkDataArrayNative_asObject {
class hkClass;
class hkVtableClassRegistry;
class hkClassNameRegistry;
class hkDataObjectImpl;

class hkClassMember {
public:
    enum Type { TYPE_VOID };
};

struct hkVariant {
    void* m_object;
    const hkClass* m_class;
};

class hkVariantDataUtil {
public:
    static hkVariant getObject(hkClassMember::Type, const hkClass*, const hkVtableClassRegistry*, const hkClassNameRegistry*, const void*);
};

class hkDataWorldNative_7da300 {
public:
    const hkClassNameRegistry* getNameRegistry() const { return m_names; }
    const hkVtableClassRegistry* getVtableRegistry() const { return m_vtables; }

    void* m_methods;
    void* m_classRegistry;
    const hkClassNameRegistry* m_names;
    const hkVtableClassRegistry* m_vtables;
};

hkDataObjectImpl* hkNativeDataObjectImplCreate(const hkVariant&, hkDataWorldNative_7da300*, bool);

class hkDataArrayNative_7da300 {
public:
    virtual hkDataObjectImpl* asObject(int index) const;
    unsigned long long referenceState;
    hkDataWorldNative_7da300* m_world;
    void* m_address;
    int m_arraySize;
    int m_elementStride;
    hkClassMember::Type m_nativeType;
    hkClassMember::Type m_nativeSubType;
    const hkClass* m_class;
};

template <typename T>
static inline T* hkAddByteOffset(T* base, intptr_t offset)
{
    return reinterpret_cast<T*>(reinterpret_cast<char*>(base) + offset);
}

// src: PC_PDB_2019 0x1417da300
hkDataObjectImpl* hkDataArrayNative_7da300::asObject(int index) const
{
    hkVariant v = hkVariantDataUtil::getObject(
        m_nativeType,
        m_class,
        m_world->getVtableRegistry(),
        m_world->getNameRegistry(),
        hkAddByteOffset(m_address, index * m_elementStride));
    if (v.m_object && v.m_class) {
        return hkNativeDataObjectImplCreate(v, m_world, false);
    }
    return 0;
}
}   // namespace ns_hkDataArrayNative_asObject

// @f4 0x1417da380
namespace ns_hkDataObjectNative_asObject {
// hkDataObjectNative::asObject(const _hkDataObject_MemberHandle* handle)
// src: PC_PDB_2019 0x1417da380 (Havok/Common/Serialize/Data/Native/hkDataObjectNative.cpp)
// Reads the object pointed to by a member and wraps it as a native data object (null if empty).

class hkClass;
class hkVtableClassRegistry;
class hkClassNameRegistry;
struct _hkDataObject_MemberHandle;

// src: Havok (hkClassMember)
class hkClassMember
{
public:
    enum Type
    {
        TYPE_VOID = 0
    };

    Type getType() const { return (Type)m_type; }
    const hkClass* getClass() const;

    const char* m_name;             // 00
    const hkClass* m_class;         // 08
    const void* m_enum;             // 10
    unsigned char m_type;           // 18
};

// src: Havok (hkVariant)
struct hkVariant
{
    void* m_object;
    const hkClass* m_class;
};

// src: Havok (hkVariantDataUtil)
class hkVariantDataUtil
{
public:
    static hkVariant getObject(hkClassMember::Type type, const hkClass* klass, const hkVtableClassRegistry* vtableReg,
                               const hkClassNameRegistry* classReg, const void* data);
};

// src: Havok (hkClassMemberAccessor)
class hkClassMemberAccessor;
void* hkClassMemberAccessor_asRaw(const hkClassMemberAccessor* accessor);    // hkClassMemberAccessor::getAddress (not bound yet)

class hkClassMemberAccessor
{
public:
    hkClassMemberAccessor(void* object, const hkClassMember* member);
    void* getAddress() const { return hkClassMemberAccessor_asRaw(this); }

    // Reads the object the member points to (inline accessor helper; the member's type and the registries are
    // fetched by the caller).
    hkVariant getObject(hkClassMember::Type type, const hkClassMember* member, const hkVtableClassRegistry* vtableReg, const hkClassNameRegistry* classReg) const
    {
        return hkVariantDataUtil::getObject(type, member->getClass(), vtableReg, classReg, getAddress());
    }

    void* m_address;
    const hkClassMember* m_member;
};

// src: Havok (hkClassAccessor)
class hkClassAccessor
{
public:
    void* m_object;                 // 00
    const hkClass* m_klass;         // 08
};

class hkDataObjectImpl;

// src: PC_PDB_2019 (hkDataWorldNative, fields used here)
class hkDataWorldNative
{
public:
    void* m_vtable;                                 // 00
    unsigned int m_memSizeAndRefCount;              // 08
    const hkClassNameRegistry* m_classReg;          // 10
    const hkVtableClassRegistry* m_vtables;         // 18
};

// hkNativeDataObjectImplCreate (not bound yet)
hkDataObjectImpl* hkNativeDataObjectImplCreate(hkVariant& v, hkDataWorldNative* world, bool isOwned);

// src: PC_PDB_2019
class hkDataObjectNative
{
public:
    virtual hkDataObjectImpl* asObject(const _hkDataObject_MemberHandle* handle);

    unsigned int m_externalCount;   // 08
    hkClassAccessor m_object;       // 10
    hkDataWorldNative* m_world;     // 20
    bool m_hasOwnedRef;             // 28
};

hkDataObjectImpl* hkDataObjectNative::asObject(const _hkDataObject_MemberHandle* handle)
{
    const hkClassMember* member = reinterpret_cast<const hkClassMember*>(handle);
    hkClassMemberAccessor acc(m_object.m_object, member);
    hkVariant v = acc.getObject(member->getType(), member, m_world->m_vtables, m_world->m_classReg);
    if (v.m_object && v.m_class)
        return hkNativeDataObjectImplCreate(v, m_world, false);
    return 0;
}
}   // namespace ns_hkDataObjectNative_asObject

// @f4 0x1417da440
namespace ns_hkDataArrayNative_asReal {
extern void hkVariantDataUtil_getReal(uint64_t, uint64_t);

void hkDataArrayNative_asReal(int64_t argument1,int argument2)
{
  hkVariantDataUtil_getReal((uint64_t)(*(uint32_t *)(argument1 + 0x28)), (uint64_t)((int64_t)(*(int *)(argument1 + 0x24) * argument2) + *(int64_t *)(argument1 + 0x18)));
  return;
}
}   // namespace ns_hkDataArrayNative_asReal

// @f4 0x1417da460
namespace ns_hkDataObjectNative_asReal {
struct LockGuard {
    uint64_t unk00;
    uint64_t unk08;
};

struct Config {
    uint64_t unk00;
    uint64_t unk08;
    void* value;
    uint8_t flag;
};

void hkClassMemberAccessor_ctor_hkClassMember(LockGuard* guard, void* value, void* config);
void* hkClassMemberAccessor_getAddress(LockGuard* guard);
void hkVariantDataUtil_getReal(uint32_t flag, void* result);

void hkDataObjectNative_asReal(Config* owner, Config* config)
{
    LockGuard guard;
    hkClassMemberAccessor_ctor_hkClassMember(&guard, owner->value, config);
    uint8_t flag = config->flag;
    void* result = hkClassMemberAccessor_getAddress(&guard);
    hkVariantDataUtil_getReal(flag, result);
}
}   // namespace ns_hkDataObjectNative_asReal

// @f4 0x1417da4a0
namespace ns_hkDataArrayNative_asStridedBasicArray {
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) { m_enum = b; }
    hkResultEnum m_enum;
};

struct hkClassMember
{
    enum Type
    {
        TYPE_VOID, TYPE_BOOL, TYPE_CHAR, TYPE_INT8, TYPE_UINT8, TYPE_INT16, TYPE_UINT16,
        TYPE_INT32, TYPE_UINT32, TYPE_INT64, TYPE_UINT64, TYPE_REAL, TYPE_VECTOR4,
        TYPE_QUATERNION, TYPE_MATRIX3, TYPE_ROTATION, TYPE_QSTRANSFORM, TYPE_MATRIX4,
        TYPE_TRANSFORM, TYPE_ZERO, TYPE_POINTER, TYPE_FUNCTIONPOINTER, TYPE_ARRAY,
        TYPE_INPLACEARRAY, TYPE_ENUM, TYPE_STRUCT, TYPE_SIMPLEARRAY, TYPE_HOMOGENEOUSARRAY,
        TYPE_VARIANT, TYPE_CSTRING, TYPE_ULONG, TYPE_FLAGS, TYPE_HALF, TYPE_STRINGPTR,
        TYPE_RELARRAY, TYPE_MAX
    };
};

struct hkStridedBasicArray
{
    hkClassMember::Type m_type;
    int m_tupleSize;
    void* m_data;
    int m_size;
    int m_stride;
};

class hkDataArrayImpl
{
public:
    virtual ~hkDataArrayImpl();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int getSize() const;
    virtual hkResult asStridedBasicArray(hkStridedBasicArray& arrOut);
    int m_count;
};

class hkDataArrayNative : public hkDataArrayImpl
{
public:
    virtual hkResult asStridedBasicArray(hkStridedBasicArray& arrOut);
    void* m_world;
    void* m_address;
    int m_arraySize;
    int m_elementStride;
    hkClassMember::Type m_nativeType;
    hkClassMember::Type m_nativeSubType;
    const void* m_class;
    void* m_dataType;
    int m_tupleCount;
    void* m_arrayObject;
};

// src: PC_PDB_2019 0x1417da4a0
hkResult hkDataArrayNative::asStridedBasicArray(hkStridedBasicArray& arrOut)
{
    arrOut.m_tupleSize = 1;
    arrOut.m_type = m_nativeType;
    switch (m_nativeType)
    {
        case hkClassMember::TYPE_ENUM:
        case hkClassMember::TYPE_FLAGS:
            arrOut.m_type = m_nativeSubType;
            arrOut.m_tupleSize = 1;
            break;
        case hkClassMember::TYPE_VECTOR4:
        case hkClassMember::TYPE_QUATERNION:
            arrOut.m_tupleSize = 4;
            arrOut.m_type = hkClassMember::TYPE_REAL;
            break;
        case hkClassMember::TYPE_MATRIX3:
        case hkClassMember::TYPE_ROTATION:
        case hkClassMember::TYPE_QSTRANSFORM:
            arrOut.m_tupleSize = 12;
            arrOut.m_type = hkClassMember::TYPE_REAL;
            break;
        case hkClassMember::TYPE_MATRIX4:
        case hkClassMember::TYPE_TRANSFORM:
            arrOut.m_tupleSize = 16;
            arrOut.m_type = hkClassMember::TYPE_REAL;
            break;
        default:
            break;
    }
    arrOut.m_size = getSize();
    arrOut.m_stride = m_elementStride;
    arrOut.m_data = m_address;
    return HK_SUCCESS;
}
}   // namespace ns_hkDataArrayNative_asStridedBasicArray

// @f4 0x1417da580
namespace ns_hkDataArrayNative_asString {
extern void hkVariantDataUtil_getString(uint64_t, uint64_t);

void hkDataArrayNative_asString(int64_t argument1,int argument2)
{
  hkVariantDataUtil_getString((uint64_t)(*(uint32_t *)(argument1 + 0x28)), (uint64_t)((int64_t)(*(int *)(argument1 + 0x24) * argument2) + *(int64_t *)(argument1 + 0x18)));
  return;
}
}   // namespace ns_hkDataArrayNative_asString

// @f4 0x1417da5a0
namespace ns_hkDataObjectNative_asString {
extern void hkVariantDataUtil_getString(uint64_t, uint64_t);
extern void hkClassMemberAccessor_ctor_hkClassMember(uint64_t, uint64_t, uint64_t);
extern uint64_t hkClassMemberAccessor_getAddress(uint64_t);

void hkDataObjectNative_asString(int64_t argument1,int64_t argument2)
{
  uint8_t value1;
  uint64_t value2;
  uint8_t buffer18 [16];

  hkClassMemberAccessor_ctor_hkClassMember((uint64_t)(buffer18), (uint64_t)(*(uint64_t *)(argument1 + 0x10)), (uint64_t)(argument2));
  value1 = *(uint8_t *)(argument2 + 0x18);
  value2 = hkClassMemberAccessor_getAddress((uint64_t)(buffer18));
  hkVariantDataUtil_getString((uint64_t)(value1), (uint64_t)(value2));
  return;
}
}   // namespace ns_hkDataObjectNative_asString

// @f4 0x1417da5e0
namespace ns_hkDataArrayNative_asVec {
extern void hkVariantDataUtil_getReals(uint64_t, uint64_t, uint64_t, uint64_t);

void hkDataArrayNative_asVec(int64_t argument1,int argument2)
{
  hkVariantDataUtil_getReals((uint64_t)(*(uint32_t *)(argument1 + 0x28)), (uint64_t)(*(uint32_t *)(argument1 + 0x40)), (uint64_t)((int64_t)(*(int *)(argument1 + 0x24) * argument2) + *(int64_t *)(argument1 + 0x18)), (uint64_t)(*(int64_t *)(argument1 + 0x10) + 0x158));
  return;
}
}   // namespace ns_hkDataArrayNative_asVec

// @f4 0x1417da610
namespace ns_hkDataObjectNative_asVec {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    uint8_t pad18[0x8];
    Object3* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x158];
    unsigned char m158; // +0x158
};

int hkClassMember_getCstyleArraySize(void*);
void hkVariantDataUtil_getReals(int, int, void*, void*);
void hkClassMemberAccessor_ctor_hkClassMember(void*, void*, void*);
void* hkClassMemberAccessor_getAddress(void*);

void hkDataObjectNative_asVec(Object* apArg1, Object2* apArg2)
{
    unsigned char tmp[16];
    hkClassMemberAccessor_ctor_hkClassMember(tmp, apArg1->m10, apArg2);
    int value2 = apArg2->m18;
    Object3* value3 = apArg1->m20;
    void* result2 = hkClassMemberAccessor_getAddress(tmp);
    int result3 = hkClassMember_getCstyleArraySize(apArg2);
    hkVariantDataUtil_getReals(value2, result3, result2, &value3->m158);
}
}   // namespace ns_hkDataObjectNative_asVec

// @f4 0x1417da680
namespace ns_hkDataObjectNative_assign_hkDataObject_Value {
void hkDataObjectImpl_assignValueImpl();

void hkDataObjectNative_assign_hkDataObject_Value(void)
{
    hkDataObjectImpl_assignValueImpl();
    return;
}
}   // namespace ns_hkDataObjectNative_assign_hkDataObject_Value

// @f4 0x1417da690
namespace ns_hkDataObjectNative_assign_int {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
    unsigned char m19; // +0x19
};

void* hkVariantDataUtil_setInt_2(int, int, void*, __int64);
void* hkClassMemberAccessor_ctor_hkClassMember(void*, void*, void*);
void* hkClassMemberAccessor_getAddress(void*);

void hkDataObjectNative_assign_int(Object* apArg1, Object2* apArg2, int apArg3)
{
    unsigned char tmp[16];
    hkClassMemberAccessor_ctor_hkClassMember(tmp, apArg1->m10, apArg2);
    int value2 = apArg2->m19;
    int value3 = apArg2->m18;
    hkVariantDataUtil_setInt_2(value3, value2, (hkClassMemberAccessor_getAddress(tmp)), (__int64)apArg3);
}
}   // namespace ns_hkDataObjectNative_assign_int

// @f4 0x1417da700
namespace ns_hkDataObjectNative_assign_float {
struct Self {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

struct Arg {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

struct Local {
    uint64_t unk00;
    uint64_t unk08;
};

void hkClassMemberAccessor_ctor_hkClassMember(Local* local, void* data, Arg* arg);
void* hkClassMemberAccessor_getAddress(Local* local);
void hkVariantDataUtil_setReal(int flag, void* result, float value);

void hkDataObjectNative_assign_float(Self* self, Arg* arg, float value)
{
    Local local;
    hkClassMemberAccessor_ctor_hkClassMember(&local, self->unk10, arg);
    uint8_t flag = arg->unk18;
    void* result = hkClassMemberAccessor_getAddress(&local);
    hkVariantDataUtil_setReal(flag, result, value);
}
}   // namespace ns_hkDataObjectNative_assign_float

// @f4 0x1417da750
namespace ns_hkDataObjectNative_assign_hkDataArrayImpl {
struct Obj
{
    void hkDataObjectNative_assign_hkDataArrayImpl();
};

void Obj::hkDataObjectNative_assign_hkDataArrayImpl()
{
}
}   // namespace ns_hkDataObjectNative_assign_hkDataArrayImpl

// @f4 0x1417da760
namespace ns_hkDataObjectNative_assign_hkDataObjectImpl {
struct Context
{
    uint8_t unk00[0x10];
    void* source;
};

struct Item
{
    uint8_t unk00[0x1c];
    uint16_t flags;
};

struct Holder
{
    uint8_t unk00[0x10];
    void* first;
    void* second;
};

struct Local
{
    uint64_t unk00;
    uint64_t unk08;
};

void hkClassMemberAccessor_ctor_hkClassMember(Local* local, void* source, Item* item);
void* hkClassMemberAccessor_getAddress(Local* local);
void* hkClassMember_getClass(Item* item);
void* hkVariantDataUtil_setPointer(void* first, void* second, void* value, bool flag);

void* hkDataObjectNative_assign_hkDataObjectImpl(Context* context, Item* item, Holder* holder)
{
    bool flag = ((item->flags >> 9) & 1) == 0;
    Local local;
    hkClassMemberAccessor_ctor_hkClassMember(&local, context->source, item);

    if (holder != 0) {
        void* first = holder->first;
        void* second = holder->second;
        void* value = hkClassMemberAccessor_getAddress(&local);
        return hkVariantDataUtil_setPointer(second, first, value, flag);
    }

    void* found = hkClassMember_getClass(item);
    if (found == 0)
        return 0;

    void* value = hkClassMemberAccessor_getAddress(&local);
    void* owner = hkClassMember_getClass(item);
    return hkVariantDataUtil_setPointer(owner, 0, value, flag);
}
}   // namespace ns_hkDataObjectNative_assign_hkDataObjectImpl

// @f4 0x1417da810
namespace ns_hkDataObjectNative_assign_char {
struct StringHolder
{
    uint64_t unk00;
    uint64_t unk08;
    void* text;
};

struct ByteRecord
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t flag;
};

void hkClassMemberAccessor_ctor_hkClassMember(void* local, void* text, void* source);
uint64_t hkClassMemberAccessor_getAddress(void* local);
void hkVariantDataUtil_setString(uint32_t flag, uint64_t value, void* output);

void hkDataObjectNative_assign_char(StringHolder* holder, ByteRecord* record, void* output)
{
    uint64_t local[2];
    hkClassMemberAccessor_ctor_hkClassMember(local, holder->text, record);
    uint32_t flag = record->flag;
    uint64_t value = hkClassMemberAccessor_getAddress(local);
    hkVariantDataUtil_setString(flag, value, output);
}
}   // namespace ns_hkDataObjectNative_assign_char

// @f4 0x1417da860
namespace ns_hkDataObjectNative_assign_float_int {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

int hkClassMember_getCstyleArraySize(void*);
void hkVariantDataUtil_setReals(int, int, void*, void*, int);
void hkClassMemberAccessor_ctor_hkClassMember(void*, void*, void*, int);
void* hkClassMemberAccessor_getAddress(void*);

void hkDataObjectNative_assign_float_int(Object* apArg1, Object2* apArg2, void* apArg3, int apArg4)
{
    unsigned char tmp[16];
    hkClassMemberAccessor_ctor_hkClassMember(tmp, apArg1->m10, apArg2, apArg4);
    int value2 = apArg2->m18;
    void* result2 = hkClassMemberAccessor_getAddress(tmp);
    int result3 = hkClassMember_getCstyleArraySize(apArg2);
    hkVariantDataUtil_setReals(value2, result3, apArg3, result2, apArg4);
}
}   // namespace ns_hkDataObjectNative_assign_float_int

// @f4 0x1417da8e0
namespace ns_hkDataObjectNative_assign_hkHalf {
struct hkClassMember {
    enum Type {
        TYPE_VOID = 0
    };
};

struct hkDataWorldNative;
struct _hkDataObject_MemberHandle;

struct hkClassAccessor_7da8e0 {
    uint8_t unk00[0x10];
};

struct hkDataObjectImpl {
    uint8_t unk00[0x10];
};

struct hkHalf {
    short m_value;
};

struct hkClassMemberAccessor {
    uint8_t unk00[0x10];
};

struct hkVariantDataUtil {
    static void setReal(hkClassMember::Type type, void* data, float value);
};

class hkDataObjectNative_7da8e0 : public hkDataObjectImpl {
public:
    hkClassAccessor_7da8e0 m_object;
    hkDataWorldNative* m_world;
    uint8_t m_hasOwnedRef;

    virtual void assign(const _hkDataObject_MemberHandle* handle, hkHalf r);
};

extern "C" void hkClassMemberAccessor_ctor_hkClassMember(hkClassMemberAccessor* acc, void* data, const hkClassMember* member);
extern "C" void* hkClassMemberAccessor_getAddress(hkClassMemberAccessor* acc);
extern "C" void hkVariantDataUtil_setReal(hkClassMember::Type type, void* data, float value);

// src: PC_PDB_2019 0x1417da8e0
void hkDataObjectNative_7da8e0::assign(const _hkDataObject_MemberHandle* handle, hkHalf r)
{
    hkClassMemberAccessor acc;
    hkClassMemberAccessor_ctor_hkClassMember(&acc, *(void**)((uint8_t*)this + 0x10), (const hkClassMember*)handle);
    int bits = (int)r.m_value << 16;
    hkClassMember::Type type = (hkClassMember::Type)(uint8_t)((const uint8_t*)handle + 0x18)[0];
    void* address = hkClassMemberAccessor_getAddress(&acc);
    hkVariantDataUtil_setReal(type, address, *(float*)&bits);
}
}   // namespace ns_hkDataObjectNative_assign_hkHalf

// @f4 0x1417da930
namespace ns_hkDataObjectNative_assign_int64 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    void* m10;
};

struct Object2
{
    uint8_t pad0[0x18];
    unsigned char m18;
    unsigned char m19;
};

void hkVariantDataUtil_setInt_2(int, int, void*, void*);
void hkClassMemberAccessor_ctor_hkClassMember(void*, void*, void*);
void* hkClassMemberAccessor_getAddress(void*);

void hkDataObjectNative_assign_int64(Object* apArg1, Object2* apArg2, void* apArg3)
{
    unsigned char tmp[16];
    auto t1 = apArg1->m10;
    hkClassMemberAccessor_ctor_hkClassMember(tmp, t1, apArg2);
    int value3 = apArg2->m19;
    int value2 = apArg2->m18;
    void* result2 = hkClassMemberAccessor_getAddress(tmp);
    hkVariantDataUtil_setInt_2(value2, value3, result2, apArg3);
}
}   // namespace ns_hkDataObjectNative_assign_int64

// @f4 0x1417da9a0
namespace ns_hkDataArrayNative_clear {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
    uint8_t pad18[0x10];
    int m28; // +0x28
    uint8_t pad2c[0x4];
    void* m30; // +0x30
    uint8_t pad38[0x10];
    void* m48; // +0x48
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

void hkVariantDataUtil_clearArray(void*, void*, int, void*);

void hkDataArrayNative_clear(Object* apArg1)
{
    hkVariantDataUtil_clearArray(apArg1->m10->m20, apArg1->m48, apArg1->m28, apArg1->m30);
}
}   // namespace ns_hkDataArrayNative_clear

// @f4 0x1417da9c0
namespace ns_hkDataObjectNative_createdDuringPatching {
// src: PC_PDB_2019 0x1417da9c0
extern "C" void* hkDataObjectNative_createdDuringPatching()
{
    return NULL;
}
}   // namespace ns_hkDataObjectNative_createdDuringPatching

// @f4 0x1417da9d0
namespace ns_hkDataObjectNative_destroy {
struct Obj
{
    void hkDataObjectNative_destroy();
};

void Obj::hkDataObjectNative_destroy()
{
}
}   // namespace ns_hkDataObjectNative_destroy

// @f4 0x1417da9e0
namespace ns_hkDataObjectNative_destroyMember {
struct Obj
{
    void hkDataObjectNative_destroyMember();
};

void Obj::hkDataObjectNative_destroyMember()
{
}
}   // namespace ns_hkDataObjectNative_destroyMember

// @f4 0x1417da9f0
namespace ns_hkDataClassNative_fillMemberInfo_hkDataObjectNative {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void hkDataClassNative_fillMemberInfo_hkDataClassImpl(Object*, void*, void*, void*);

void hkDataClassNative_fillMemberInfo_hkDataObjectNative(Object* apArg1, void* apArg2, void* apArg3)
{
    hkDataClassNative_fillMemberInfo_hkDataClassImpl(apArg1, apArg1->m18, apArg2, apArg3);
}
}   // namespace ns_hkDataClassNative_fillMemberInfo_hkDataObjectNative

// @f4 0x1417daa00
namespace ns_hkClassAccessor_getAddress {
// src: PC_PDB_2019 0x1417daa00  hkClassAccessor::getAddress
struct hkClassAccessor
{
    void* addr;               // 0x00
    void* getAddress() const;
};

void* hkClassAccessor::getAddress() const
{
    return addr;
}
}   // namespace ns_hkClassAccessor_getAddress

// @f4 0x1417daa10
namespace ns_hkDataObjectNative_getAllMemberHandles {
typedef uint64_t (*Callback0R)(void);
extern void hkDataClassNative_getAllMemberHandles(uint64_t, uint64_t);

void hkDataObjectNative_getAllMemberHandles(int64_t *argument1,uint64_t argument2)
{
  uint64_t value1;

  value1 = ((Callback0R)(*(uint64_t *)(*argument1 + 0x10)))();
  hkDataClassNative_getAllMemberHandles((uint64_t)(value1), (uint64_t)(argument2));
  return;
}
}   // namespace ns_hkDataObjectNative_getAllMemberHandles

// @f4 0x1417daa30
namespace ns_hkDataClassNative_getAllMemberInfo {
struct Worker;

struct Element {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

struct OutputArray {
    Element* elements;
    int32_t count;
};

struct Context {
    void* unk00;
    void* unk08;
    Worker* worker;
    void* unk18;
};
int hkClass_getNumDeclaredMembers(void*);
void* hkClass_getDeclaredMember(Worker* worker, int index);
void hkDataClassNative_fillMemberInfo_hkDataClassImpl(Context* context, void* arg, void* value, Element* element);
void* hkClass_getDeclaredDefault(Worker* worker, int index);
void* hkClass_getParent(void*);

void hkDataClassNative_getAllMemberInfo(Context* context, OutputArray* output)
{
    Element* end = output->elements + output->count;
    Worker* worker = context->worker;
    if (!worker)
        return;

    do {
        int n = hkClass_getNumDeclaredMembers(worker);
        end -= n;
        for (int i = 0; i < n; ++i) {
            Element* element = end + i;
            void* value = hkClass_getDeclaredMember(worker, i);
            hkDataClassNative_fillMemberInfo_hkDataClassImpl(context, context->unk18, value, element);
            element->unk18 = hkClass_getDeclaredDefault(worker, i);
        }
        worker = reinterpret_cast<Worker*>(hkClass_getParent(worker));
    } while (worker != 0);
}
}   // namespace ns_hkDataClassNative_getAllMemberInfo

// @f4 0x1417dab00
namespace ns_hkDataArrayNative_getClass {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class hkClass;
class hkDataClassImpl;
const char* hkClass_getName(const hkClass*);

class hkDataWorldNative
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual hkDataClassImpl* findClass(const char* name);
};

class hkDataArrayNative
{
public:
    const hkDataClassImpl* getClass() const;
    uint8_t pad0[0x10];
    hkDataWorldNative* m_world;
    void* m_address;
    int m_arraySize;
    int m_elementStride;
    int m_nativeType;
    int m_nativeSubType;
    const hkClass* m_class;
};

// src: PC_PDB_2019 0x1417dab00
const hkDataClassImpl* hkDataArrayNative::getClass() const
{
    if (m_class != 0)
    {
        return m_world->findClass(hkClass_getName(m_class));
    }
    return 0;
}
}   // namespace ns_hkDataArrayNative_getClass

// @f4 0x1417dab50
namespace ns_hkDataObjectNative_getClass {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
    Object2* m20; // +0x20
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
};

void* hkClass_getName(void*);

int hkDataObjectNative_getClass(Object* apArg1)
{
    if (apArg1->m18 != 0)
    {
        Object3* value = apArg1->m20->m0;
        void* result = hkClass_getName(apArg1->m18);
        return ((int (*)(void*, void*))value->m50)(apArg1->m20, result);
    }
    return 0;
}
}   // namespace ns_hkDataObjectNative_getClass

// @f4 0x1417daba0
namespace ns_hkDataClassNative_getDeclaredMemberIndexByName {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkClass_getDeclaredMemberIndexByName(void*);

void hkDataClassNative_getDeclaredMemberIndexByName(Object* apArg1)
{
    hkClass_getDeclaredMemberIndexByName(apArg1->m10);
}
}   // namespace ns_hkDataClassNative_getDeclaredMemberIndexByName

// @f4 0x1417dabb0
namespace ns_hkDataClassNative_getDeclaredMemberInfo {
extern uint64_t hkClass_getDeclaredMember(uint64_t);
extern uint64_t hkClass_getDeclaredDefault(uint64_t, uint64_t);
extern void hkDataClassNative_fillMemberInfo_hkDataClassImpl(uint64_t, uint64_t, uint64_t, uint64_t);

void hkDataClassNative_getDeclaredMemberInfo(int64_t argument1,uint32_t argument2,int64_t argument3)
{
  uint64_t value1;

  value1 = hkClass_getDeclaredMember((uint64_t)(*(uint64_t *)(argument1 + 0x10)));
  hkDataClassNative_fillMemberInfo_hkDataClassImpl((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument1 + 0x18)), (uint64_t)(value1), (uint64_t)(argument3));
  value1 = hkClass_getDeclaredDefault((uint64_t)(*(uint64_t *)(argument1 + 0x10)), (uint64_t)(argument2));
  *(uint64_t *)(argument3 + 0x18) = value1;
  return;
}
}   // namespace ns_hkDataClassNative_getDeclaredMemberInfo

// @f4 0x1417dac10
namespace ns_hkDataObjectNative_getHandle {
struct SourceObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* value;
    void* source;
};

struct OutputObject
{
    void* first;
    void* second;
};

struct LocalState
{
    uint8_t status;
};

LocalState* hkClass_hasVtable(void* source, LocalState* local);

OutputObject* hkDataObjectNative_getHandle(SourceObject* source, OutputObject* output)
{
    void* value = source->value;
    void* sourcePtr = source->source;
    output->first = value;

    LocalState local;
    LocalState* state = hkClass_hasVtable(sourcePtr, &local);
    output->second = (state->status != 0) ? 0 : sourcePtr;
    return output;
}
}   // namespace ns_hkDataObjectNative_getHandle

// @f4 0x1417dac60
namespace ns_hkDataClassNative_getMemberIndexByName {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkClass_getMemberIndexByName(void*);

void hkDataClassNative_getMemberIndexByName(Object* apArg1)
{
    hkClass_getMemberIndexByName(apArg1->m10);
}
}   // namespace ns_hkDataClassNative_getMemberIndexByName

// @f4 0x1417dac70
namespace ns_hkDataClassNative_getMemberInfo {
extern uint64_t hkClass_getMember(uint64_t);
extern uint64_t hkClass_getDefault(uint64_t, uint64_t);
extern void hkDataClassNative_fillMemberInfo_hkDataClassImpl(uint64_t, uint64_t, uint64_t, uint64_t);

void hkDataClassNative_getMemberInfo(int64_t argument1,uint32_t argument2,int64_t argument3)
{
  uint64_t value1;

  value1 = hkClass_getMember((uint64_t)(*(uint64_t *)(argument1 + 0x10)));
  hkDataClassNative_fillMemberInfo_hkDataClassImpl((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument1 + 0x18)), (uint64_t)(value1), (uint64_t)(argument3));
  value1 = hkClass_getDefault((uint64_t)(*(uint64_t *)(argument1 + 0x10)), (uint64_t)(argument2));
  *(uint64_t *)(argument3 + 0x18) = value1;
  return;
}
}   // namespace ns_hkDataClassNative_getMemberInfo

// @f4 0x1417dacd0
namespace ns_hkDataObjectNative_getMemberInfo {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

void hkDataClassNative_fillMemberInfo_hkDataClassImpl(int, void*, void*, void*);

void hkDataObjectNative_getMemberInfo(Object* apArg1, void* apArg2, void* apArg3)
{
    hkDataClassNative_fillMemberInfo_hkDataClassImpl(0, apArg1->m20, apArg2, apArg3);
}
}   // namespace ns_hkDataObjectNative_getMemberInfo

// @f4 0x1417dacf0
namespace ns_hkDataObjectNative_getMemberIterator {
// src: PC_PDB_2019 (hkDataObjectNative), 48 bytes
class hkDataObjectNative {
public:
    virtual int getMemberIterator() const;
};

// The base native object exposes no member iterator.
// src: PC_PDB_2019 0x1417dacf0
int hkDataObjectNative::getMemberIterator() const
{
    return 0;
}
}   // namespace ns_hkDataObjectNative_getMemberIterator

// @f4 0x1417dad00
namespace ns_hkDataObjectNative_getMemberName {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

struct Object2
{
    void* m0; // +0x0
};

Object2* hkClass_getMember(void*);

void* hkDataObjectNative_getMemberName(Object* apArg1)
{
    return hkClass_getMember(apArg1->m18)->m0;
}
}   // namespace ns_hkDataObjectNative_getMemberName

// @f4 0x1417dad20
namespace ns_hkDataObjectNative_getMemberValue {
struct SourceObject {
    void* unk00;
    void* unk08;
    void* unk10;
    void* field18;
};

struct ResultPair {
    SourceObject* owner;
    void* value;
};

void* hkClass_getMember(void* arg, uint32_t flags);

ResultPair* hkDataObjectNative_getMemberValue(SourceObject* self, ResultPair* result, uint32_t flags)
{
    void* value = hkClass_getMember(self->field18, flags);
    result->owner = self;
    result->value = value;
    return result;
}
}   // namespace ns_hkDataObjectNative_getMemberValue

// @f4 0x1417dad60
namespace ns_hkDataClassNative_getName {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkClass_getName(void*);

void hkDataClassNative_getName(Object* apArg1)
{
    hkClass_getName(apArg1->m10);
}
}   // namespace ns_hkDataClassNative_getName

// @f4 0x1417dad70
namespace ns_hkStringMap_hkDataClassNative_hkContainerHeapAllocator_getNext {
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getNext();

void hkStringMap_hkDataClassNative_hkContainerHeapAllocator_getNext(void)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getNext();
    return;
}
}   // namespace ns_hkStringMap_hkDataClassNative_hkContainerHeapAllocator_getNext

// @f4 0x1417dad80
namespace ns_hkDataObjectNative_getNextMember {
// src: PC_PDB_2019 0x1417dad80  hkDataObjectNative::getNextMember
struct hkDataObjectNative
{
    void** vtbl;              // 0x00
    int getNextMember(int it) const;
};

int hkDataObjectNative::getNextMember(int it) const
{
    return it + 1;
}
}   // namespace ns_hkDataObjectNative_getNextMember

// @f4 0x1417dad90
namespace ns_hkDataClassNative_getNumDeclaredMembers {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkClass_getNumDeclaredMembers(void*);

void hkDataClassNative_getNumDeclaredMembers(Object* apArg1)
{
    hkClass_getNumDeclaredMembers(apArg1->m10);
}
}   // namespace ns_hkDataClassNative_getNumDeclaredMembers

// @f4 0x1417dada0
namespace ns_hkDataClassNative_getNumMembers {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkClass_getNumMembers(void*);

void hkDataClassNative_getNumMembers(Object* apArg1)
{
    hkClass_getNumMembers(apArg1->m10);
}
}   // namespace ns_hkDataClassNative_getNumMembers

// @f4 0x1417dadb0
namespace ns_hkClassMember_getOffset {
// src: PC_PDB_2019 0x1417dadb0
class hkClassMember {
public:
    int getOffset() const;
};

int hkClassMember::getOffset() const
{
    return *reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this) + 0x1e);
}
}   // namespace ns_hkClassMember_getOffset

// @f4 0x1417dadc0
namespace ns_hkDataClassNative_getParent {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    Object2* m18; // +0x18
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
};

void* hkClass_getName(void*, void*);
void* hkClass_getParent(void*);

void* hkDataClassNative_getParent(Object* apArg1)
{
    void* result = hkClass_getParent(apArg1->m10);
    if (result != 0)
    {
        Object3* value2 = apArg1->m18->m0;
        void* result2 = hkClass_getName(result, apArg1->m18);
        return ((void* (*)(void*, void*))value2->m50)(apArg1->m18, result2);
    }
    return result;
}
}   // namespace ns_hkDataClassNative_getParent

// @f4 0x1417dae20
namespace ns_hkDataArrayNative_getSize {
struct Object
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* unk48;
};

uint32_t hkVariantDataUtil_getArraySize(void* obj);

uint32_t hkDataArrayNative_getSize(Object* obj)
{
    void* other = obj->unk48;
    if (other != 0)
        return hkVariantDataUtil_getArraySize(other);
    return obj->unk20;
}
}   // namespace ns_hkDataArrayNative_getSize

// @f4 0x1417dae40
namespace ns_hkDataArrayNative_getType {
struct Obj
{
    char pad[56];
    __int64 f;
};

__int64 hkDataArrayNative_getType(Obj* p)
{
    return p->f;
}
}   // namespace ns_hkDataArrayNative_getType

// @f4 0x1417dae50
namespace ns_hkDataWorldNative_getTypeManager {
// src: PC_PDB_2019 0x1417dae50
class hkTypeManager;
class hkDataWorldNative {
public:
    virtual class hkTypeManager & getTypeManager();
};

class hkTypeManager & hkDataWorldNative::getTypeManager()
{
    return *reinterpret_cast<class hkTypeManager*>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x58);
}
}   // namespace ns_hkDataWorldNative_getTypeManager

// @f4 0x1417dae60
namespace ns_hkDataArrayNative_getUnderlyingIntegerSize {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    int m28; // +0x28
};


int hkDataArrayNative_getUnderlyingIntegerSize(Object* apArg1)
{
    return (((unsigned int)(apArg1->m28 - 9)) > 1 ? 4 : 8);
}
}   // namespace ns_hkDataArrayNative_getUnderlyingIntegerSize

// @f4 0x1417dae80
namespace ns_hkStringMap_hkDataClassNative_hkContainerHeapAllocator_getValue {
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getValue();

void hkStringMap_hkDataClassNative_hkContainerHeapAllocator_getValue(void)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getValue();
    return;
}
}   // namespace ns_hkStringMap_hkDataClassNative_hkContainerHeapAllocator_getValue

// @f4 0x1417dae90
namespace ns_hkDataClassNative_getVersion {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkClass_getDescribedVersion(void*);

void hkDataClassNative_getVersion(Object* apArg1)
{
    hkClass_getDescribedVersion(apArg1->m10);
}
}   // namespace ns_hkDataClassNative_getVersion

// @f4 0x1417daea0
namespace ns_hkStringMap_hkDataClassNative_hkContainerHeapAllocator_getWithDefault {
void hkCachedHashMap_getWithDefault_hkContainerHeapAllocator();

void hkStringMap_hkDataClassNative_hkContainerHeapAllocator_getWithDefault(void)
{
    hkCachedHashMap_getWithDefault_hkContainerHeapAllocator();
    return;
}
}   // namespace ns_hkStringMap_hkDataClassNative_hkContainerHeapAllocator_getWithDefault

// @f4 0x1417daeb0
namespace ns_hkDataArrayNative_getWorld {
// hkDataArrayNative_getWorld: returns the 64-bit value stored at offset 0x10 of its object.
struct Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t hkDataArrayNative_getWorld(Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object *object)
{
    return object->unk10;
}
}   // namespace ns_hkDataArrayNative_getWorld

// @f4 0x1417daec0
namespace ns_hkDataClassNative_getWorld {
// Accessor for the callback object (RTTI: bnet::Callback<bnet_std::void_t,
// bnet::HttpResponseInfo>, virtual slot 3): returns the pointer held at offset 0x18.
class Unk {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* hkDataClassNative_getWorld();
};

void* Unk::hkDataClassNative_getWorld() {
    return unk18;
}
}   // namespace ns_hkDataClassNative_getWorld

// @f4 0x1417daed0
namespace ns_hkDataObjectNative_hasMember {
struct LookupKey;
struct LookupResult;

struct Source
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct Work
{
    uint64_t unk00;
    uint64_t unk08;
};

struct Scratch
{
    uint64_t unk00;
};

void hkClassMemberAccessor_ctor_hkVariant(void* output, void* input, void* arg);
uint8_t* hkClassMemberAccessor_isOk(LookupKey*,LookupResult*);

int hkDataObjectNative_hasMember(Source* source, void* arg)
{
    Work work;
    Scratch scratch;
    hkClassMemberAccessor_ctor_hkVariant(&work, &source->unk10, arg);
    uint8_t* result = hkClassMemberAccessor_isOk((LookupKey*)&work, (LookupResult*)&scratch);
    return *result != 0;
}
}   // namespace ns_hkDataObjectNative_hasMember

// @f4 0x1417daf20
namespace ns_hkDataObjectNative_isSet {
struct LookupSource {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct LookupKey {
    uint64_t unk00;
    uint64_t unk08;
};

struct LookupResult {
    uint8_t present;
};

void hkClassMemberAccessor_ctor_hkClassMember(LookupKey* key, uint64_t value, void* auxiliary);
uint8_t* hkClassMemberAccessor_isOk(LookupKey* key, LookupResult* result);

uint32_t hkDataObjectNative_isSet(LookupSource* source, void* auxiliary)
{
    LookupKey key;
    LookupResult result;
    hkClassMemberAccessor_ctor_hkClassMember(&key, source->unk10, auxiliary);
    return *hkClassMemberAccessor_isOk(&key, &result) != 0;
}
}   // namespace ns_hkDataObjectNative_isSet

// @f4 0x1417daf60
namespace ns_hkDataClassNative_isSuperClass {
typedef uint64_t (*Callback1R)(uint64_t);
extern uint64_t hkString_strCmp(uint64_t, uint64_t);

uint8_t * hkDataClassNative_isSuperClass(int64_t *argument1,uint8_t *argument2,int64_t *argument3)
{
  int value1;
  uint64_t value2;
  uint64_t value3;

  while( true ) {
    if (argument3 == (int64_t *)0x0) {
      *argument2 = 0;
      return argument2;
    }
    value2 = ((Callback1R)(*(uint64_t *)(*argument1 + 0x10)))((uint64_t)(argument1));
    value3 = ((Callback1R)(*(uint64_t *)(*argument3 + 0x10)))((uint64_t)(argument3));
    value1 = (int)hkString_strCmp((uint64_t)(value3), (uint64_t)(value2));
    if (value1 == 0) break;
    argument3 = (int64_t *)((Callback1R)(*(uint64_t *)(*argument3 + 0x20)))((uint64_t)(argument3));
  }
  *argument2 = 1;
  return argument2;
}
}   // namespace ns_hkDataClassNative_isSuperClass

// @f4 0x1417dafe0
namespace ns_hkStringMap_hkDataClassNative_hkContainerHeapAllocator_isValid {
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(void*, void*);

void* hkStringMap_hkDataClassNative_hkContainerHeapAllocator_isValid(void* apArg1, void* apArg2)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_hkStringMap_hkDataClassNative_hkContainerHeapAllocator_isValid

// @f4 0x1417db000
namespace ns_hkDataObjectNative_isValid {
// src: PC_PDB_2019 0x1417db000
// hkDataObjectNative::isValid

class hkClass
{
public:
    int getNumMembers() const;
};

struct hkClassAccessor
{
    void* m_pObject;            // 0x00
    const hkClass* m_pClass;    // 0x08
};

class hkDataObjectNative
{
public:
    virtual unsigned int reservedSlot();
    virtual unsigned int isValid(int it) const;

private:
    unsigned char m_state[0x08];    // 0x08
    hkClassAccessor m_object;       // 0x10
    unsigned char m_tail[0x10];     // 0x20
};

unsigned int hkDataObjectNative::isValid(int it) const
{
    return static_cast<unsigned int>(it < m_object.m_pClass->getNumMembers());
}
}   // namespace ns_hkDataObjectNative_isValid

// @f4 0x1417db020
namespace ns_hkClassAccessor_member_char {
void hkClassMemberAccessor_ctor_hkVariant(void*, void*);

void* hkClassAccessor_member_char(void* apArg1, void* apArg2)
{
    hkClassMemberAccessor_ctor_hkVariant(apArg2, apArg1);
    return apArg2;
}
}   // namespace ns_hkClassAccessor_member_char

// @f4 0x1417db040
namespace ns_hkClassAccessor_member_hkClassMember {
extern void hkClassMemberAccessor_ctor_hkClassMember(uint64_t, uint64_t);

uint64_t hkClassAccessor_member_hkClassMember(uint64_t *argument1,uint64_t argument2)
{
  hkClassMemberAccessor_ctor_hkClassMember((uint64_t)(argument2), (uint64_t)(*argument1));
  return argument2;
}
}   // namespace ns_hkClassAccessor_member_hkClassMember

// @f4 0x1417db060
namespace ns_hkArray_hkDataClassImpl_hkContainerTempAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerTempAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hkDataClassImpl_hkContainerTempAllocator_pushBack

// @f4 0x1417db0c0
namespace ns_hkDataArrayNative_reserve {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
    uint8_t pad20[0x8];
    int m28; // +0x28
    uint8_t pad2c[0x4];
    void* m30; // +0x30
    uint8_t pad38[0x10];
    void* m48; // +0x48
};

void* hkVariantDataUtil_reserveArray(void*, int, void*, int);

void hkDataArrayNative_reserve(Object* apArg1, int apArg2)
{
    apArg1->m18 = hkVariantDataUtil_reserveArray(apArg1->m48, apArg1->m28, apArg1->m30, apArg2);
}
}   // namespace ns_hkDataArrayNative_reserve

// @f4 0x1417db0f0
namespace ns_hkDataArrayNative_setAll_signed {
struct FormatInfo {
    int16_t unk00;
    int16_t unk02;
    int16_t unk04;
    int16_t unk06;
    int16_t unk08;
    int16_t unk0a;
    int16_t unk0c;
    int16_t unk0e;
    int16_t elementSize;
};

struct Object {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(int count);
    char unk08pad[0x10];
    void* buffer;
    char unk20pad[0x08];
    int state;
};
uint16_t* hkClassMember_getClassMemberTypeProperties(uint32_t);
void hkString_memCpy(void*, const uint16_t*, int32_t);

void hkDataArrayNative_setAll_signed(Object* object, void* source, int count)
{
    if (object->state == 3) {
        object->unk20(count);
        FormatInfo* info = reinterpret_cast<FormatInfo*>(hkClassMember_getClassMemberTypeProperties(3));
        hkString_memCpy(object->buffer, reinterpret_cast<const uint16_t*>(source), info->elementSize * count);
    }
}
}   // namespace ns_hkDataArrayNative_setAll_signed

// @f4 0x1417db150
namespace ns_hkDataArrayNative_setAll_char {
// src: PC_PDB_2019 0x1417db150

class hkClassMember
{
public:
    enum Type
    {
        TYPE_VOID = 0,
        TYPE_BOOL,
        TYPE_CHAR
    };

    struct TypeProperties
    {
        char m_pad0[0x10];
        short m_size;
    };

    static const TypeProperties& getClassMemberTypeProperties(Type type);
};

// hkString::memSet at 0x1416550a0, called with the source bytes and a length.
void hkString_memCpy(void* p, const void* source, int numBytes);

class hkDataArrayImpl
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void setSize(int n);

    void* m_owner;
};

class hkDataArrayNative : public hkDataArrayImpl
{
public:
    void* m_world;
    void* m_address;
    int m_arraySize;
    int m_elementStride;
    hkClassMember::Type m_nativeType;
    hkClassMember::Type m_nativeSubType;
    const void* m_class;
    void* m_dataType;
    int m_tupleCount;
    void* m_arrayObject;

    virtual void setAll(char const* v, int n);
};

void hkDataArrayNative::setAll(char const* v, int n)
{
    if (m_nativeType == hkClassMember::TYPE_CHAR)
    {
        setSize(n);
        hkString_memCpy(m_address, v,
            hkClassMember::getClassMemberTypeProperties(hkClassMember::TYPE_CHAR).m_size * n);
    }
}
}   // namespace ns_hkDataArrayNative_setAll_char

// @f4 0x1417db1b0
namespace ns_hkDataArrayNative_setAll_uchar {
struct hkClassMember
{
    enum Type
    {
        TYPE_VOID = 0,
        TYPE_BOOL = 1,
        TYPE_CHAR = 2,
        TYPE_INT8 = 3,
        TYPE_UINT8 = 4
    };
    struct TypeProperties
    {
        char pad[0x10];
        short m_size;
    };
    static const TypeProperties& getClassMemberTypeProperties(Type type);
};

void hkString_memCpy(void* dst, const unsigned char* src, int n);

struct hkDataWorldNative;
struct hkClass;
namespace hkTypeManager { struct Type; }

class hkDataArrayImpl
{
public:
    unsigned int m_memSizeAndFlags;
    int m_referenceCount;

    virtual void dummy0();
    virtual void dummy1();
    virtual void dummy2();
    virtual void dummy3();
    virtual void setSize(int n);
    virtual void dummy5();
    virtual void dummy6();
    virtual void dummy7();
    virtual void dummy8();
    virtual void dummy9();
    virtual void dummy10();
    virtual void dummy11();
    virtual void dummy12();
    virtual void dummy13();
    virtual void dummy14();
    virtual void dummy15();
    virtual void dummy16();
    virtual void dummy17();
    virtual void dummy18();
    virtual void dummy19();
    virtual void dummy20();
    virtual void dummy21();
    virtual void dummy22();
    virtual void dummy23();
    virtual void dummy24();
    virtual void dummy25();
    virtual void dummy26();
    virtual void dummy27();
    virtual void dummy28();
    virtual void dummy29();
    virtual void dummy30();
    virtual void dummy31();
    virtual void dummy32();
    virtual void dummy33();
    virtual void dummy34();
    virtual void setAll(const unsigned char* v, int n);
};

class hkDataArrayNative : public hkDataArrayImpl
{
public:
    virtual void setAll(const unsigned char* v, int n);

    hkDataWorldNative* m_world;
    void* m_address;
    int m_arraySize;
    int m_elementStride;
    hkClassMember::Type m_nativeType;
    hkClassMember::Type m_nativeSubType;
    const hkClass* m_class;
    hkTypeManager::Type* m_dataType;
    int m_tupleCount;
    void* m_arrayObject;
};

// src: PC_PDB_2019 0x1417db1b0
void hkDataArrayNative::setAll(const unsigned char* v, int n)
{
    hkClassMember::Type type = hkClassMember::TYPE_UINT8;
    if (m_nativeType == hkClassMember::TYPE_BOOL)
    {
        type = hkClassMember::TYPE_BOOL;
    }
    else if (m_nativeType == hkClassMember::TYPE_CHAR)
    {
        type = hkClassMember::TYPE_CHAR;
    }
    if (type == m_nativeType)
    {
        setSize(n);
        hkString_memCpy(m_address, v, hkClassMember::getClassMemberTypeProperties(type).m_size * n);
    }
}
}   // namespace ns_hkDataArrayNative_setAll_uchar

// @f4 0x1417db230
namespace ns_hkDataArrayNative_setAll_short {
struct ItemContext {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual uint16_t* unk20(uint32_t arg);
    char unk08pad[0x20];
    uint32_t type;
    char unk2c[4];
    void* unk30;
    void* receiver;
};

struct ScaleData {
    char unk00[0x10];
    uint16_t scale;
};

uint16_t* hkClassMember_getClassMemberTypeProperties(uint32_t index);
void hkString_memCpy(void* receiver, const uint16_t* source, int32_t scale);

void hkDataArrayNative_setAll_short(ItemContext* context, const uint16_t* source, uint32_t factor)
{
    if (context->type == 5)
    {
        uint16_t* base = context->unk20(factor);
        uint16_t* scaled = hkClassMember_getClassMemberTypeProperties(5);
        hkString_memCpy(*(void**)((char*)context + 0x18), source, (int32_t)*(int16_t*)((char*)scaled + 0x10) * (int32_t)factor);
    }
}
}   // namespace ns_hkDataArrayNative_setAll_short

// @f4 0x1417db290
namespace ns_hkDataArrayNative_setAll_ushort {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(int, int);
    uint8_t pad8[0x10];
    void* m18; // +0x18
    uint8_t pad20[0x8];
    int m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x10];
    short m10; // +0x10
};

void hkString_memCpy(void*, void*, int);
Object2* hkClassMember_getClassMemberTypeProperties(int);

void hkDataArrayNative_setAll_ushort(Object* apArg1, void* apArg2, int apArg3)
{
    if (apArg1->m28 == 6)
    {
        apArg1->vf4(apArg3, apArg3);
        hkString_memCpy(apArg1->m18, apArg2, hkClassMember_getClassMemberTypeProperties(6)->m10 * apArg3);
    }
}
}   // namespace ns_hkDataArrayNative_setAll_ushort

// @f4 0x1417db2f0
namespace ns_hkDataArrayNative_setAll_hkDataObjectNative {
struct FormatInfo {
    char unk00[0x10];
    int16_t elementSize;
};

struct Vtable {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    int (*unk20)(void* self, int count);
};

struct Object {
    Vtable* vtable;
    char unk08[0x10];
    void* buffer;
    uint64_t unk20;
    int unk28;
};
uint16_t* hkClassMember_getClassMemberTypeProperties(uint32_t);
void hkString_memCpy(void*,const uint16_t*,int32_t);

void hkDataArrayNative_setAll_hkDataObjectNative(Object* object, void* src, int count)
{
    if (object->unk28 != 7)
        return;

    Vtable* vtable = object->vtable;
    vtable->unk20(object, count);

    FormatInfo* info = (FormatInfo*)hkClassMember_getClassMemberTypeProperties(7);
    int size = info->elementSize * count;
    hkString_memCpy(object->buffer, (const uint16_t*)src, size);
}
}   // namespace ns_hkDataArrayNative_setAll_hkDataObjectNative

// @f4 0x1417db350
namespace ns_hkDataArrayNative_setAll_uint {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(int);
    uint8_t pad8[0x10];
    void* m18; // +0x18
    uint8_t pad20[0x8];
    int m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x10];
    short m10; // +0x10
};

void hkString_memCpy(void*, void*, int);
Object2* hkClassMember_getClassMemberTypeProperties(int);

// src: PC_PDB_2019 names this hkDataArrayNative::setAll(const unsigned int*, int); that member name is already bound to
// another overload's address in the shared map, so the placeholder stays
void hkDataArrayNative_setAll_uint(Object* apArg1, void* apArg2, int apArg3)
{
    if (apArg1->m28 == 8)
    {
        apArg1->vf4(apArg3);
        hkString_memCpy(apArg1->m18, apArg2, hkClassMember_getClassMemberTypeProperties(8)->m10 * apArg3);
    }
}
}   // namespace ns_hkDataArrayNative_setAll_uint

// @f4 0x1417db3b0
namespace ns_hkDataArrayNative_setAll_float {
struct Source {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual uint16_t* unk20(uint32_t value);
    char unk08pad[8];
    void* target;
};

struct Mesh {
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
    int kind;
};
void hkString_memCpy(void*,const uint16_t*,int32_t);
uint16_t* hkClassMember_getClassMemberTypeProperties(uint32_t);

void hkDataArrayNative_setAll_float(Source* source, void* target, uint32_t scale)
{
    Mesh* mesh = (Mesh*)source;
    if (mesh->kind == 0xb) {
        uint16_t* table = source->unk20(scale);
        void* lookup = hkClassMember_getClassMemberTypeProperties(0xb);
        hkString_memCpy(*(void**)((char*)source + 0x18), (const uint16_t*)target, (int16_t)((uint16_t*)lookup)[8] * (int)scale);
    }
}
}   // namespace ns_hkDataArrayNative_setAll_float

// @f4 0x1417db410
namespace ns_hkDataArrayNative_setAll_hkBool {
struct hkClassMember
{
    enum Type
    {
        TYPE_VOID = 0,
        TYPE_BOOL = 1,
        TYPE_CHAR = 2,
        TYPE_INT8 = 3,
        TYPE_UINT8 = 4
    };
    struct TypeProperties
    {
        char pad[0x10];
        short m_size;
    };
    static const TypeProperties& getClassMemberTypeProperties(Type type);
};

void hkString_memCpy(void* dst, const uint16_t* src, int32_t n);
struct hkBool { char m_bool; };

struct hkDataWorldNative;
struct hkClass;
namespace hkTypeManager { struct Type; }

class hkDataArrayImpl
{
public:
    unsigned int m_memSizeAndFlags;
    int m_referenceCount;

    virtual void dummy0();
    virtual void dummy1();
    virtual void dummy2();
    virtual void dummy3();
    virtual void setSize(int n);
    virtual void dummy5();
    virtual void dummy6();
    virtual void dummy7();
    virtual void dummy8();
    virtual void dummy9();
    virtual void dummy10();
    virtual void dummy11();
    virtual void dummy12();
    virtual void dummy13();
    virtual void dummy14();
    virtual void dummy15();
    virtual void dummy16();
    virtual void dummy17();
    virtual void dummy18();
    virtual void dummy19();
    virtual void dummy20();
    virtual void dummy21();
    virtual void dummy22();
    virtual void dummy23();
    virtual void dummy24();
    virtual void dummy25();
    virtual void dummy26();
    virtual void dummy27();
    virtual void dummy28();
    virtual void dummy29();
    virtual void dummy30();
    virtual void dummy31();
    virtual void dummy32();
    virtual void dummy33();
    virtual void dummy34();
    virtual void setAll(const hkBool* v, int n);
};

class hkDataArrayNative : public hkDataArrayImpl
{
public:
    virtual void setAll(const hkBool* v, int n);

    hkDataWorldNative* m_world;
    void* m_address;
    int m_arraySize;
    int m_elementStride;
    hkClassMember::Type m_nativeType;
    hkClassMember::Type m_nativeSubType;
    const hkClass* m_class;
    hkTypeManager::Type* m_dataType;
    int m_tupleCount;
    void* m_arrayObject;
};

// src: PC_PDB_2019 0x1417db410
void hkDataArrayNative::setAll(const hkBool* v, int n)
{
    if (m_nativeType == hkClassMember::TYPE_BOOL)
    {
        setSize(n);
        hkString_memCpy(m_address, (const uint16_t*)v, hkClassMember::getClassMemberTypeProperties(hkClassMember::TYPE_BOOL).m_size * n);
    }
}
}   // namespace ns_hkDataArrayNative_setAll_hkBool

// @f4 0x1417db470
namespace ns_hkDataArrayNative_setAll_hkHalf {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(int);
    uint8_t pad8[0x10];
    void* m18; // +0x18
    uint8_t pad20[0x8];
    int m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x10];
    short m10; // +0x10
};

void hkString_memCpy(void*, void*, int);
Object2* hkClassMember_getClassMemberTypeProperties(int);

// src: PC_PDB_2019 names this hkDataArrayNative::setAll(const hkHalf*, int); that member name is already bound to
// another overload's address in the shared map, so the placeholder stays
void hkDataArrayNative_setAll_hkHalf(Object* apArg1, void* apArg2, int apArg3)
{
    if (apArg1->m28 == 0x20)
    {
        apArg1->vf4(apArg3);
        hkString_memCpy(apArg1->m18, apArg2, hkClassMember_getClassMemberTypeProperties(0x20)->m10 * apArg3);
    }
}
}   // namespace ns_hkDataArrayNative_setAll_hkHalf

// @f4 0x1417db4d0
namespace ns_hkDataArrayNative_setAll_int64 {
struct Obj {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(uint32_t value);
    char pad08[0x10];
    void* target;
    char pad20[0x08];
    uint32_t kind;
};

struct TypeInfo {
    char unk00[0x10];
    int16_t scale;
};
uint16_t* hkClassMember_getClassMemberTypeProperties(uint32_t);
void hkString_memCpy(void*, const uint16_t*, int32_t);

void hkDataArrayNative_setAll_int64(Obj* obj, void* context, uint32_t multiplier)
{
    if (obj->kind == 9) {
        obj->unk20(multiplier);
        TypeInfo* info = reinterpret_cast<TypeInfo*>(hkClassMember_getClassMemberTypeProperties(9));
        hkString_memCpy(obj->target, reinterpret_cast<const uint16_t*>(context), (int32_t)info->scale * (int32_t)multiplier);
    }
}
}   // namespace ns_hkDataArrayNative_setAll_int64

// @f4 0x1417db530
namespace ns_hkDataArrayNative_setAll_uint64 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(int, int);
    uint8_t pad8[0x10];
    void* m18; // +0x18
    uint8_t pad20[0x8];
    int m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x10];
    short m10; // +0x10
};

void hkString_memCpy(void*, void*, int);
Object2* hkClassMember_getClassMemberTypeProperties(int);

void hkDataArrayNative_setAll_uint64(Object* apArg1, void* apArg2, int apArg3)
{
    if (apArg1->m28 == 0xa)
    {
        apArg1->vf4(apArg3, apArg3);
        hkString_memCpy(apArg1->m18, apArg2, hkClassMember_getClassMemberTypeProperties(0xa)->m10 * apArg3);
    }
}
}   // namespace ns_hkDataArrayNative_setAll_uint64

// @f4 0x1417db590
namespace ns_hkDataArrayNative_setArray {
class hkDataArrayImpl;

// src: PC_PDB_2019 (hkDataArrayNative), 80 bytes
class hkDataArrayNative {
public:
    virtual void setArray(int index, hkDataArrayImpl* val);
};

// The base native array stores nothing.
// src: PC_PDB_2019 0x1417db590
void hkDataArrayNative::setArray(int index, hkDataArrayImpl* val)
{
}
}   // namespace ns_hkDataArrayNative_setArray

// @f4 0x1417db5a0
namespace ns_hkDataArrayNative_setHalf {
// src: PC_PDB_2019 0x1417db5a0

class hkClass;
class hkDataWorldNative;

namespace hkTypeManager
{
struct Type;
}

// The member kinds of the reflection classes.
class hkClassMember
{
public:
    enum Type
    {
        TYPE_VOID
    };
};

// A 16-bit floating point value.
class hkHalf
{
public:
    short m_value; // 0x00
};

// The reflection helpers that write one element of a native array.
class hkVariantDataUtil
{
public:
    static void setHalf(hkClassMember::Type type, void* p, hkHalf val);
};

class hkDataArrayNative
{
public:
    virtual void setHalf(int index, hkHalf val);

private:
    unsigned char unknown_08[8];      // 0x00: native array implementation state
    hkDataWorldNative* m_world;       // 0x10
    void* m_address;                  // 0x18
    int m_arraySize;                  // 0x20
    int m_elementStride;              // 0x24
    hkClassMember::Type m_nativeType; // 0x28
    hkClassMember::Type m_nativeSubType; // 0x2c
    const hkClass* m_class;           // 0x30
    hkTypeManager::Type* m_dataType;  // 0x38
    int m_tupleCount;                 // 0x40
    void* m_arrayObject;              // 0x48
};

// Writes the half at an index of the array with the array's own element kind.
void hkDataArrayNative::setHalf(int index, hkHalf val)
{
    hkVariantDataUtil::setHalf(m_nativeType, static_cast<char*>(m_address) + index * m_elementStride, val);
}
}   // namespace ns_hkDataArrayNative_setHalf

// @f4 0x1417db5c0
namespace ns_hkDataArrayNative_setInt64 {
extern void hkVariantDataUtil_setInt(uint64_t, uint64_t);

void hkDataArrayNative_setInt64(int64_t argument1,int argument2)
{
  hkVariantDataUtil_setInt((uint64_t)(*(uint32_t *)(argument1 + 0x28)), (uint64_t)((int64_t)(*(int *)(argument1 + 0x24) * argument2) + *(int64_t *)(argument1 + 0x18)));
  return;
}
}   // namespace ns_hkDataArrayNative_setInt64

// @f4 0x1417db5e0
namespace ns_hkDataArrayNative_setInt {
extern void hkVariantDataUtil_setInt(uint64_t, uint64_t, uint64_t);

void hkDataArrayNative_setInt(int64_t argument1,int argument2,int argument3)
{
  hkVariantDataUtil_setInt((uint64_t)(*(uint32_t *)(argument1 + 0x28)), (uint64_t)((int64_t)(*(int *)(argument1 + 0x24) * argument2) + *(int64_t *)(argument1 + 0x18)), (uint64_t)((int64_t)argument3));
  return;
}
}   // namespace ns_hkDataArrayNative_setInt

// @f4 0x1417db600
namespace ns_hkDataArrayNative_setReal {
extern void hkVariantDataUtil_setReal(uint64_t, uint64_t);

void hkDataArrayNative_setReal(int64_t argument1,int argument2)
{
  hkVariantDataUtil_setReal((uint64_t)(*(uint32_t *)(argument1 + 0x28)), (uint64_t)((int64_t)(*(int *)(argument1 + 0x24) * argument2) + *(int64_t *)(argument1 + 0x18)));
  return;
}
}   // namespace ns_hkDataArrayNative_setReal

// @f4 0x1417db620
namespace ns_hkDataArrayNative_setSize {
// addr: 0x1417db620
// src: reasoned from the variant array resize call and member layout

struct Registry;
struct Class;

enum MemberType
{
    MEMBERTYPE_VOID = 0
};

void* hkVariantDataUtil_setArraySize(const Registry* reg, void* arr, MemberType type, const Class* cls, int size);

struct ArrayOwner
{
    char pad00[0x20];
    const Registry* registry;
};

class ArrayImpl
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual int getSize();

    void* unk08_;
    ArrayOwner* owner;
    void* data;
    void* unk20_;
    MemberType type;
    const Class* cls;
    void* unk38_;
    void* unk40_;
    void* arrayPtr;
};

void hkDataArrayNative_setSize(ArrayImpl* self, int size)
{
    if (size != self->getSize())
    {
        const Registry* reg = self->owner->registry;
        self->data = hkVariantDataUtil_setArraySize(reg, self->arrayPtr, self->type, self->cls, size);
    }
}
}   // namespace ns_hkDataArrayNative_setSize

// @f4 0x1417db670
namespace ns_hkDataArrayNative_setString {
extern void hkVariantDataUtil_setString(uint64_t, uint64_t);

void hkDataArrayNative_setString(int64_t argument1,int argument2)
{
  hkVariantDataUtil_setString((uint64_t)(*(uint32_t *)(argument1 + 0x28)), (uint64_t)((int64_t)(*(int *)(argument1 + 0x24) * argument2) + *(int64_t *)(argument1 + 0x18)));
  return;
}
}   // namespace ns_hkDataArrayNative_setString

// @f4 0x1417db690
namespace ns_hkDataArrayNative_setVec {
class hkClass;
class hkDataWorldNative;

class hkClassMember
{
public:
    enum Type
    {
        TYPE_VOID = 0
    };
};

namespace hkTypeManager
{
    struct Type;
}

class hkVariantDataUtil
{
public:
    static void setReals(hkClassMember::Type type, int tupleSize, const float* src, void* dst, int numReals = -1);
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint32_t m_memSizeAndRefCount;
};

class hkDataArrayImpl : public hkReferencedObject
{
public:
    virtual void setVec(int index, const float* val) = 0;
};

class hkDataArrayNative : public hkDataArrayImpl
{
public:
    virtual void setVec(int index, const float* val);

    hkDataWorldNative*  m_world;
    void*               m_address;
    int                 m_arraySize;
    int                 m_elementStride;
    hkClassMember::Type m_nativeType;
    hkClassMember::Type m_nativeSubType;
    const hkClass*      m_class;
    hkTypeManager::Type* m_dataType;
    int                 m_tupleCount;
    void*               m_arrayObject;
};

// src: PC_PDB_2019 0x1417db690
void hkDataArrayNative::setVec(int index, const float* val)
{
    void* addr = static_cast<char*>(m_address) + index * m_elementStride;
    hkVariantDataUtil::setReals(m_nativeType, m_tupleCount, val, addr);
}
}   // namespace ns_hkDataArrayNative_setVec
