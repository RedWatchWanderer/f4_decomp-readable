// Functions of Havok/common/serialize/util/hkLoader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "shared/HashSlot.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1417487e0  Havok/common/serialize/util/hkLoader.cpp:35
namespace ns_hkLoader_load_char {
struct hkBuiltinTypeRegistry
{
    virtual void unk00();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void* getTypeInfoRegistry();
};

struct hkLoader
{
    virtual void unk00();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void load(void* arg, void* result);
};

extern hkBuiltinTypeRegistry* hkSingleton_hkBuiltinTypeRegistry_s_instance;

void hkLoader_load_char(hkLoader* self, void* filename)
{
    void* result = hkSingleton_hkBuiltinTypeRegistry_s_instance->getTypeInfoRegistry();
    self->load(filename, result);
}
}   // namespace ns_hkLoader_load_char

// @f4 0x141748820  Havok/common/serialize/util/hkLoader.cpp:40
namespace ns_hkLoader_load_hkStreamReader {
class hkStreamReader;
struct hkBuiltinTypeRegistry
{
    virtual void unk00();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void* getTypeInfoRegistry();
};

struct hkLoader
{
    virtual void unk00();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void load(void* arg, void* value);
};

extern hkBuiltinTypeRegistry* hkSingleton_hkBuiltinTypeRegistry_s_instance;

void hkLoader_load_hkStreamReader(hkLoader* handler, hkStreamReader* streamIn)
{
    void* value = hkSingleton_hkBuiltinTypeRegistry_s_instance->getTypeInfoRegistry();
    handler->load(streamIn, value);
}
}   // namespace ns_hkLoader_load_hkStreamReader

// @f4 0x141748860  Havok/common/serialize/util/hkLoader.cpp:45
namespace ns_hkLoader_load_char_hkTypeInfoRegistry {
class hkTypeInfoRegistry;
struct hkLoader;

struct hkLoader
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void vf4();
    virtual void load(void*, void*, void*);
};

extern unsigned char hkRootLevelContainerClass[];

void hkLoader_load_char_hkTypeInfoRegistry(hkLoader* apArg1, void* filename, hkTypeInfoRegistry* finish)
{
    apArg1->load(filename, hkRootLevelContainerClass, finish);
}
}   // namespace ns_hkLoader_load_char_hkTypeInfoRegistry

// @f4 0x141748880  Havok/common/serialize/util/hkLoader.cpp:50
namespace ns_hkLoader_load_hkStreamReader_hkTypeInfoRegistry {
class hkStreamReader;
class hkTypeInfoRegistry;
struct hkLoader;

struct hkLoader
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void load(void*, void*, void*);
};

extern unsigned char hkRootLevelContainerClass[];

void hkLoader_load_hkStreamReader_hkTypeInfoRegistry(hkLoader* apArg1, hkStreamReader* streamIn, hkTypeInfoRegistry* finish)
{
    apArg1->load(streamIn, hkRootLevelContainerClass, finish);
}
}   // namespace ns_hkLoader_load_hkStreamReader_hkTypeInfoRegistry

// @f4 0x1417488a0  Havok/common/serialize/util/hkLoader.cpp:55
namespace ns_hkLoader_load_char_hkClass {
struct GlobalObject;

extern GlobalObject* hkSingleton_hkBuiltinTypeRegistry_s_instance;

struct ManagerVtbl
{
    uint8_t unk00[0x20];
    void* (*getTypeInfoRegistry)(void* self, void* key, void* arg);
};

struct Manager
{
    ManagerVtbl* vtbl;
};

struct TargetVtbl
{
    uint8_t unk00[0x28];
    void* (*load)(void* self, void* key, void* arg, void* resolved);
};

struct hkLoader
{
    TargetVtbl* vtbl;
};

void* hkLoader_load_char_hkClass(hkLoader* target, void* filename, void* expectedTopLevelClass)
{
    Manager* manager = (Manager*)hkSingleton_hkBuiltinTypeRegistry_s_instance;
    void* resolved = manager->vtbl->getTypeInfoRegistry(manager, filename, expectedTopLevelClass);

    return target->vtbl->load(target, filename, expectedTopLevelClass, resolved);
}
}   // namespace ns_hkLoader_load_char_hkClass

// @f4 0x1417488f0  Havok/common/serialize/util/hkLoader.cpp:62
namespace ns_hkLoader_load_hkStreamReader_hkClass {
class hkStreamReader;
struct ServiceVtbl
{
    uint8_t unk00[0x20];
    void* (*getTypeInfoRegistry)(void* self);
};

struct Service
{
    ServiceVtbl* vtbl;
};

struct CallerVtbl
{
    uint8_t unk00[0x20];
    void* (*load)(void* self, void* arg1, void* arg2, void* value);
};

struct hkLoader
{
    CallerVtbl* vtbl;
};

extern Service* hkSingleton_hkBuiltinTypeRegistry_s_instance;

void* hkLoader_load_hkStreamReader_hkClass(hkLoader* caller, hkStreamReader* reader, void* expectedTopLevelClass)
{
    void* value = hkSingleton_hkBuiltinTypeRegistry_s_instance->vtbl->getTypeInfoRegistry(hkSingleton_hkBuiltinTypeRegistry_s_instance);
    return caller->vtbl->load(caller, reader, expectedTopLevelClass, value);
}
}   // namespace ns_hkLoader_load_hkStreamReader_hkClass

// @f4 0x141748940  Havok/common/serialize/util/hkLoader.cpp:69
namespace ns_hkLoader_load_char_hkClass_hkTypeInfoRegistry {
class hkTypeInfoRegistry;
struct hkBool;
struct hkLoader;

struct hkBool
{
    unsigned char m_bool; // +0x0
};

struct hkLoader
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void* load(void*, void*, void*);
};

struct hkIstream
{
    uint8_t pad0[0x10];
    void* m_streamReader; // +0x10
};

void* hkIstream_ctor_char(void*, void*, void*, void*);
void* hkIstream_dtor(void*);
hkBool* hkIstream_isOk(void*, void*);

void* hkLoader_load_char_hkClass_hkTypeInfoRegistry(hkLoader* apArg1, void* filename, void* expectedClass, hkTypeInfoRegistry* finish)
{
    hkIstream fileIn;
    unsigned char tmp2[8];
    hkIstream_ctor_char(&fileIn, filename, expectedClass, finish);
    hkBool* result2 = (hkBool*)(hkIstream_isOk(&fileIn, tmp2));
    void* value5;
    if (result2->m_bool != 0)
    {
        void* result3 = apArg1->load(fileIn.m_streamReader, expectedClass, finish);
        value5 = result3;
    }
    else
    {
        value5 = 0;
    }
    hkIstream_dtor(&fileIn);
    return value5;
}
}   // namespace ns_hkLoader_load_char_hkClass_hkTypeInfoRegistry

// @f4 0x141748ad0  Havok/common/serialize/util/hkSerializeUtil.h:37
struct ErrorDetails;

struct ErrorDetails
{
    int id; // +0x0
    uint8_t pad4[0x4];
    void* defaultMessage; // +0x8
};

void hkStringPtr_ctor(void*);

void* hkSerializeUtil_ErrorDetails_ctor(ErrorDetails* apArg1)
{
    apArg1->id = 0;
    hkStringPtr_ctor(&apArg1->defaultMessage);
    return apArg1;
}

// @f4 0x141748b20  Havok/common/base/container/array/hkarray.inl:76
struct HashTable
{
    int unk00;
    int unk04;
    int m_size;
    uint32_t m_capacityAndFlags;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArrayBase_hkResource_reserve(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->m_capacityAndFlags & 0x3FFFFFFF;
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

// @f4 0x141748b70  Havok/common/base/container/array/hkarray.inl:310
class hkResource;
template void hkArrayBase<hkResource*>::_setSize(hkMemoryAllocator&, int);

// @f4 0x141748be0  Havok/common/base/container/array/hkarray.h:348
class hkResource;
template void hkArray<hkResource*, hkContainerHeapAllocator>::setSize(int);
