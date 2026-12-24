// Functions of Havok/common/serialize/util/hkLoader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1417487e0
namespace ns_hkLoader_load_char {
struct GlobalObject
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void* unk20();
};

struct SelfObject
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
    virtual void unk48(void* arg, void* result);
};

extern GlobalObject* hkSingleton_hkBuiltinTypeRegistry_s_instance;

void hkLoader_load_char(SelfObject* self, void* arg)
{
    void* result = hkSingleton_hkBuiltinTypeRegistry_s_instance->unk20();
    self->unk48(arg, result);
}
}   // namespace ns_hkLoader_load_char

// @f4 0x141748820
namespace ns_hkLoader_load_hkStreamReader {
struct Service
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void* acquire();
};

struct Handler
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void invoke(void* arg, void* value);
};

extern Service* hkSingleton_hkBuiltinTypeRegistry_s_instance;

void hkLoader_load_hkStreamReader(Handler* handler, void* arg)
{
    void* value = hkSingleton_hkBuiltinTypeRegistry_s_instance->acquire();
    handler->invoke(arg, value);
}
}   // namespace ns_hkLoader_load_hkStreamReader

// @f4 0x141748860
namespace ns_hkLoader_load_char_hkTypeInfoRegistry {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5(void*, void*, void*);
};

extern unsigned char hkRootLevelContainerClass_2[];

void hkLoader_load_char_hkTypeInfoRegistry(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->vf5(apArg2, hkRootLevelContainerClass_2, apArg3);
}
}   // namespace ns_hkLoader_load_char_hkTypeInfoRegistry

// @f4 0x141748880
namespace ns_hkLoader_load_hkStreamReader_hkTypeInfoRegistry {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, void*, void*);
};

extern unsigned char hkRootLevelContainerClass_2[];

void hkLoader_load_hkStreamReader_hkTypeInfoRegistry(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->vf4(apArg2, hkRootLevelContainerClass_2, apArg3);
}
}   // namespace ns_hkLoader_load_hkStreamReader_hkTypeInfoRegistry

// @f4 0x1417488a0
namespace ns_hkLoader_load_char_hkClass {
struct GlobalObject;

extern GlobalObject* hkSingleton_hkBuiltinTypeRegistry_s_instance;

struct ManagerVtbl
{
    uint8_t unk00[0x20];
    void* (*resolve)(void* self, void* key, void* arg);
};

struct Manager
{
    ManagerVtbl* vtbl;
};

struct TargetVtbl
{
    uint8_t unk00[0x28];
    void* (*apply)(void* self, void* key, void* arg, void* resolved);
};

struct Target
{
    TargetVtbl* vtbl;
};

void* hkLoader_load_char_hkClass(Target* target, void* key, void* arg)
{
    Manager* manager = (Manager*)hkSingleton_hkBuiltinTypeRegistry_s_instance;
    void* resolved = manager->vtbl->resolve(manager, key, arg);

    return target->vtbl->apply(target, key, arg, resolved);
}
}   // namespace ns_hkLoader_load_char_hkClass

// @f4 0x1417488f0
namespace ns_hkLoader_load_hkStreamReader_hkClass {
struct ServiceVtbl
{
    uint8_t unk00[0x20];
    void* (*get)(void* self);
};

struct Service
{
    ServiceVtbl* vtbl;
};

struct CallerVtbl
{
    uint8_t unk00[0x20];
    void* (*dispatch)(void* self, void* arg1, void* arg2, void* value);
};

struct Caller
{
    CallerVtbl* vtbl;
};

extern Service* hkSingleton_hkBuiltinTypeRegistry_s_instance;

void* hkLoader_load_hkStreamReader_hkClass(Caller* caller, void* arg1, void* arg2)
{
    void* value = hkSingleton_hkBuiltinTypeRegistry_s_instance->vtbl->get(hkSingleton_hkBuiltinTypeRegistry_s_instance);
    return caller->vtbl->dispatch(caller, arg1, arg2, value);
}
}   // namespace ns_hkLoader_load_hkStreamReader_hkClass

// @f4 0x141748940
namespace ns_hkLoader_load_char_hkClass_hkTypeInfoRegistry {
struct Object;
struct Object2;

struct Object
{
    unsigned char m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, void*, void*);
};

struct StackObj28
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void* hkIstream_ctor_char(void*, void*, void*, void*);
void* hkIstream_dtor(void*);
Object* hkIstream_isOk(void*, void*);

void* hkLoader_load_char_hkClass_hkTypeInfoRegistry(Object2* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    StackObj28 tmp;
    unsigned char tmp2[8];
    hkIstream_ctor_char(&tmp, apArg2, apArg3, apArg4);
    Object* result2 = (Object*)(hkIstream_isOk(&tmp, tmp2));
    void* value5;
    if (result2->m0 != 0)
    {
        void* result3 = apArg1->vf4(tmp.m10, apArg3, apArg4);
        value5 = result3;
    }
    else
    {
        value5 = 0;
    }
    hkIstream_dtor(&tmp);
    return value5;
}
}   // namespace ns_hkLoader_load_char_hkClass_hkTypeInfoRegistry

// @f4 0x141748ad0
namespace ns_hkSerializeUtil_ErrorDetails_ctor {
struct Object;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};

void hkStringPtr_ctor_void(void*);

void* hkSerializeUtil_ErrorDetails_ctor(Object* apArg1)
{
    apArg1->m0 = 0;
    hkStringPtr_ctor_void(&apArg1->m8);
    return apArg1;
}
}   // namespace ns_hkSerializeUtil_ErrorDetails_ctor

// @f4 0x141748b20
namespace ns_hkArrayBase_hkResource_reserve {
struct HashSlot
{
    uint32_t value;
};

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArrayBase_hkResource_reserve(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkResource_reserve

// @f4 0x141748b70
namespace ns_hkArrayBase_hkResource_setSize {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141748b70
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_hkResource_setSize

// @f4 0x141748be0
namespace ns_hkArray_hkResource_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141748be0 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141748be0
template <>
void hkArray<Elem, Alloc_141748be0>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141748be0::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArray_hkResource_hkContainerHeapAllocator_setSize
