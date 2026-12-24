// Functions of Havok/common/serialize/util/hkBuiltinTypeRegistry in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include "BSTArray.h"

// @f4 0x141506040
namespace ns_hkArray_hkClass_hkContainerHeapAllocator_expandOne {
struct QwordArray {
    uint64_t* data;
    int32_t size;
    uint32_t flags;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, QwordArray* array, uint32_t itemSize);

uint64_t* hkArray_hkClass_hkContainerHeapAllocator_expandOne(QwordArray* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace ns_hkArray_hkClass_hkContainerHeapAllocator_expandOne

// @f4 0x1415060a0
namespace ns_hkDynamicClassNameRegistry_getClassByName {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void hkCachedHashMap_getWithDefault_hkStringMap(void*, void*, int);

void hkDynamicClassNameRegistry_getClassByName(Object* apArg1, void* apArg2)
{
    hkCachedHashMap_getWithDefault_hkStringMap(&apArg1->m18, apArg2, 0);
}
}   // namespace ns_hkDynamicClassNameRegistry_getClassByName

// @f4 0x1415060b0
namespace ns_hkVtableClassRegistry_getClassFromVirtualInstance {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void hkMapBase_getWithDefault_u_int64_u_int64(void*, void*, int);

void hkVtableClassRegistry_getClassFromVirtualInstance(Object2* apArg1, Object* apArg2)
{
    hkMapBase_getWithDefault_u_int64_u_int64(&apArg1->m10, apArg2->m0, 0);
}
}   // namespace ns_hkVtableClassRegistry_getClassFromVirtualInstance

// @f4 0x1415060c0
namespace ns_hkVtableClassRegistry_getClassFromVtable {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void hkMapBase_getWithDefault_u_int64_u_int64(void*, void*, int);

void hkVtableClassRegistry_getClassFromVtable(Object* apArg1, void* apArg2)
{
    hkMapBase_getWithDefault_u_int64_u_int64(&apArg1->m10, apArg2, 0);
}
}   // namespace ns_hkVtableClassRegistry_getClassFromVtable

// @f4 0x1415060d0
namespace ns_hkDefaultBuiltinTypeRegistry_getClassNameRegistry {
extern void* hkSingleton_hkDefaultClassNameRegistry_s_instance;

void* hkDefaultBuiltinTypeRegistry_getClassNameRegistry()
{
    return hkSingleton_hkDefaultClassNameRegistry_s_instance;
}
}   // namespace ns_hkDefaultBuiltinTypeRegistry_getClassNameRegistry

// @f4 0x1415060e0
namespace ns_hkDynamicClassNameRegistry_getClasses {
// Havok 2014.1 hkCachedHashMap.h
struct hkStringMapOperations {};

template <typename Operations, typename Allocator = hkContainerHeapAllocator>
class hkCachedHashMap
{
public:
    typedef class Dummy* Iterator;

    Iterator getIterator() const;
    hkUlong getValue(Iterator i) const;
    Iterator getNext(Iterator i) const;
    hkBool isValid(Iterator i) const;

protected:
    struct Elem
    {
        hkUlong hash;
        hkUlong key;
        hkUlong value;
    };
    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    Operations m_ops;
};

// Havok 2014.1 hkStringMap.h
template <typename V, typename Allocator = hkContainerHeapAllocator>
class hkStringMap
{
public:
    typedef typename hkCachedHashMap<hkStringMapOperations, Allocator>::Iterator Iterator;

    Iterator getIterator() const
    {
        return m_map.getIterator();
    }
    V getValue(Iterator i) const
    {
        return (V)m_map.getValue(i);
    }
    Iterator getNext(Iterator i) const
    {
        return m_map.getNext(i);
    }
    hkBool isValid(Iterator i) const
    {
        return m_map.isValid(i);
    }

protected:
    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

// Havok 2014.1 hkClassNameRegistry.h
class hkClassNameRegistry : public hkReferencedObject
{
public:
    virtual const char* getName() const = 0;
    virtual const hkClass* getClassByName(const char* className) const = 0;
    virtual void getClasses(hkArray<const hkClass*>& classes) const = 0;
};

// Havok 2014.1 hkDynamicClassNameRegistry.h
class hkDynamicClassNameRegistry : public hkClassNameRegistry
{
public:
    virtual const char* getName() const;
    virtual const hkClass* getClassByName(const char* className) const;
    virtual void getClasses(hkArray<const hkClass*>& classes) const;

protected:
    const char* m_name;
    hkStringMap<const hkClass*> m_map;
};

// src: PC_PDB_2019 0x1415060e0
void hkDynamicClassNameRegistry::getClasses(hkArray<const hkClass*>& classes) const
{
    hkStringMap<const hkClass*>::Iterator iter = m_map.getIterator();
    while (m_map.isValid(iter))
    {
        classes.expandOne() = m_map.getValue(iter);
        iter = m_map.getNext(iter);
    }
}
}   // namespace ns_hkDynamicClassNameRegistry_getClasses

// @f4 0x1415061a0
namespace ns_hkVtableClassRegistry_getClasses {
class hkVtableClassRegistry : public hkReferencedObject, public hkSingleton<hkVtableClassRegistry>
{
public:
    virtual void registerVtable(const void* vtable, const hkClass* klass);
    virtual const hkClass* getClassFromVtable(const void* vtable);
    virtual const hkClass* getClassFromVirtualInstance(const void* obj) const;
    virtual void getClasses(hkArray<const hkClass*>& classes) const;

protected:
    hkPointerMap<const void*, const hkClass*> m_map;
};

// Appends every registered class to classes.
// src: PC_PDB_2019 0x1415061a0
void hkVtableClassRegistry::getClasses(hkArray<const hkClass*>& classes) const
{
    hkPointerMap<const void*, const hkClass*>::Iterator iter = m_map.getIterator();
    while (m_map.isValid(iter))
    {
        classes.pushBack(m_map.getValue(iter));
        iter = m_map.getNext(iter);
    }
}
}   // namespace ns_hkVtableClassRegistry_getClasses

// @f4 0x141506330
namespace ns_hkDynamicClassNameRegistry_getName {
// hkDynamicClassNameRegistry_getName: returns the 64-bit value stored at offset 0x10 of its object.
struct Scaleform_ArrayDataBase_GetCapacity_GFx_ButtonDef_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t hkDynamicClassNameRegistry_getName(Scaleform_ArrayDataBase_GetCapacity_GFx_ButtonDef_Object *object)
{
    return object->unk10;
}
}   // namespace ns_hkDynamicClassNameRegistry_getName

// @f4 0x141506340
namespace ns_hkMapBase_getNext {
struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

struct Container
{
    Entry* entries;
    uint8_t unknown008[0x4];
    int32_t count;
};

int64_t hkMapBase_getNext(Container* object, int32_t startIndex)
{
    int64_t count = object->count;
    int32_t nextIndex = startIndex + 1;
    int64_t index = nextIndex;
    if (index <= count)
    {
        Entry* entry = object->entries + index;
        do
        {
            if (entry->value != -1)
                break;
            ++index;
            ++nextIndex;
            ++entry;
        } while (index <= count);
    }
    return nextIndex;
}
}   // namespace ns_hkMapBase_getNext

// @f4 0x141506380
namespace ns_hkPointerMap_void_hkClass_hkContainerHeapAllocator_getNext {
struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

struct Container
{
    Entry* entries;
    uint8_t unknown008[0x4];
    int32_t count;
};

int64_t hkPointerMap_void_hkClass_hkContainerHeapAllocator_getNext(Container* object, int32_t startIndex)
{
    int64_t count = object->count;
    int32_t nextIndex = startIndex + 1;
    int64_t index = nextIndex;
    if (index <= count)
    {
        Entry* entry = object->entries + index;
        do
        {
            if (entry->value != -1)
                break;
            ++index;
            ++nextIndex;
            ++entry;
        } while (index <= count);
    }
    return nextIndex;
}
}   // namespace ns_hkPointerMap_void_hkClass_hkContainerHeapAllocator_getNext

// @f4 0x1415063c0
namespace ns_hkStringMap_hkClass_hkContainerHeapAllocator_getNext {
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getNext();

void hkStringMap_hkClass_hkContainerHeapAllocator_getNext(void)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getNext();
    return;
}
}   // namespace ns_hkStringMap_hkClass_hkContainerHeapAllocator_getNext

// @f4 0x1415063d0
namespace ns_hkArrayBase_hkClass_getSize {
// src: PC_PDB_2019 0x1415063d0  int hkArrayBase<hkClass const*>::getSize() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int getSize() const;
};

int hkArrayBase::getSize() const
{
    return size;
}
}   // namespace ns_hkArrayBase_hkClass_getSize

// @f4 0x1415063e0
namespace ns_hkDefaultBuiltinTypeRegistry_getTypeInfoRegistry {
extern void* hkSingleton_hkTypeInfoRegistry_s_instance;

void* hkDefaultBuiltinTypeRegistry_getTypeInfoRegistry()
{
    return hkSingleton_hkTypeInfoRegistry_s_instance;
}
}   // namespace ns_hkDefaultBuiltinTypeRegistry_getTypeInfoRegistry

// @f4 0x1415063f0
namespace ns_hkMapBase_getValue {
struct Table
{
    void** entries;
};

void* hkMapBase_getValue(Table* table, int index)
{
    return table->entries[index * 2 + 1];
}
}   // namespace ns_hkMapBase_getValue

// @f4 0x141506400
namespace ns_hkPointerMap_void_hkClass_hkContainerHeapAllocator_getValue {
struct Table
{
    void** entries;
};

void* hkPointerMap_void_hkClass_hkContainerHeapAllocator_getValue(Table* table, int index)
{
    return table->entries[index * 2 + 1];
}
}   // namespace ns_hkPointerMap_void_hkClass_hkContainerHeapAllocator_getValue

// @f4 0x141506410
namespace ns_hkStringMap_hkClass_hkContainerHeapAllocator_getValue {
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getValue();

void hkStringMap_hkClass_hkContainerHeapAllocator_getValue(void)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getValue();
    return;
}
}   // namespace ns_hkStringMap_hkClass_hkContainerHeapAllocator_getValue

// @f4 0x141506420
namespace ns_hkTypeInfo_getVtable {
// Stand-in for the object whose layout is not yet in the shared headers:
// the only known member is a pointer at offset 0x20.
class Object20
{
public:
    char unk00;
    char unk01;
    char unk02;
    char unk03;
    char unk04;
    char unk05;
    char unk06;
    char unk07;
    char unk08;
    char unk09;
    char unk0A;
    char unk0B;
    char unk0C;
    char unk0D;
    char unk0E;
    char unk0F;
    char unk10;
    char unk11;
    char unk12;
    char unk13;
    char unk14;
    char unk15;
    char unk16;
    char unk17;
    char unk18;
    char unk19;
    char unk1A;
    char unk1B;
    char unk1C;
    char unk1D;
    char unk1E;
    char unk1F;
    void * unk20;

    void * hkTypeInfo_getVtable();
};

// hkTypeInfo_getVtable: returns the pointer stored at offset 0x20 of the object.
void * Object20::hkTypeInfo_getVtable()
{
    return this->unk20;
}
}   // namespace ns_hkTypeInfo_getVtable

// @f4 0x141506430
namespace ns_hkDefaultBuiltinTypeRegistry_getVtableClassRegistry {
extern void* hkSingleton_hkVtableClassRegistry_s_instance;

void* hkDefaultBuiltinTypeRegistry_getVtableClassRegistry()
{
    return hkSingleton_hkVtableClassRegistry_s_instance;
}
}   // namespace ns_hkDefaultBuiltinTypeRegistry_getVtableClassRegistry

// @f4 0x141506440
namespace ns_hkPointerMap_void_hkClass_hkContainerHeapAllocator_getWithDefault {
void hkMapBase_getWithDefault_u_int64_u_int64();

void hkPointerMap_void_hkClass_hkContainerHeapAllocator_getWithDefault(void)
{
    hkMapBase_getWithDefault_u_int64_u_int64();
    return;
}
}   // namespace ns_hkPointerMap_void_hkClass_hkContainerHeapAllocator_getWithDefault

// @f4 0x141506450
namespace ns_hkStringMap_hkClass_hkContainerHeapAllocator_getWithDefault {
void hkCachedHashMap_getWithDefault_hkStringMap();

void hkStringMap_hkClass_hkContainerHeapAllocator_getWithDefault(void)
{
    hkCachedHashMap_getWithDefault_hkStringMap();
    return;
}
}   // namespace ns_hkStringMap_hkClass_hkContainerHeapAllocator_getWithDefault

// @f4 0x141506460
namespace ns_hkDefaultBuiltinTypeRegistry_init {
// src: reasoned (stand-in types)
class hkTypeInfo;
class hkClass;
class hkVtableClassRegistry {
public:
    void registerList(const hkTypeInfo* const* typeInfos, const hkClass* const* classes);
};
class hkTypeInfoRegistry {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9();
    virtual void registerClassList(const hkClass* const* classes);  // slot 10, 0x50
};
class hkDumbRegistry {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void addType(const hkTypeInfo* info);  // slot 4, 0x20
};

extern hkTypeInfoRegistry* hkSingleton_hkDefaultClassNameRegistry_s_instance;      // src: reasoned
extern hkDumbRegistry* hkSingleton_hkTypeInfoRegistry_s_instance;          // src: reasoned
extern hkVtableClassRegistry* hkSingleton_hkVtableClassRegistry_s_instance;   // src: reasoned
extern const hkClass* hkHavokCurrentClasses_hkHavokDefaultClassRegistry[];         // src: reasoned
extern const hkTypeInfo* hkBuiltinTypeRegistry_StaticLinkedTypeInfos[];      // src: reasoned
extern const hkClass* hkBuiltinTypeRegistry_StaticLinkedClasses[];         // src: reasoned

class hkBuiltinTypeRegistry {
public:
    virtual void init();
};

// src: PC_PDB_2019 0x141506460
class hkDefaultBuiltinTypeRegistry : public hkBuiltinTypeRegistry {
public:
    virtual void init();
};

void hkDefaultBuiltinTypeRegistry::init() {
    hkSingleton_hkDefaultClassNameRegistry_s_instance->registerClassList((const hkClass* const*)hkHavokCurrentClasses_hkHavokDefaultClassRegistry);
    hkDumbRegistry* reg = hkSingleton_hkTypeInfoRegistry_s_instance;
    for (const hkTypeInfo* const* p = hkBuiltinTypeRegistry_StaticLinkedTypeInfos; *p; ++p) {
        reg->addType(*p);
    }
    hkSingleton_hkVtableClassRegistry_s_instance->registerList(hkBuiltinTypeRegistry_StaticLinkedTypeInfos, hkBuiltinTypeRegistry_StaticLinkedClasses);
}
}   // namespace ns_hkDefaultBuiltinTypeRegistry_init

// @f4 0x141506580
namespace ns_hkStringMap_hkClass_hkContainerHeapAllocator_isValid {
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(void*, void*);

void* hkStringMap_hkClass_hkContainerHeapAllocator_isValid(void* apArg1, void* apArg2)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_hkStringMap_hkClass_hkContainerHeapAllocator_isValid

// @f4 0x1415065a0
namespace ns_hkDynamicClassNameRegistry_merge_hkStringMap_hkClass_hkContainerHeapAllocator {
// Havok 2014.1 hkCachedHashMap.h
struct hkStringMapOperations {};

template <typename Operations, typename Allocator = hkContainerHeapAllocator>
class hkCachedHashMap
{
public:
    typedef class Dummy* Iterator;

    Iterator getIterator() const;
    hkUlong getValue(Iterator i) const;
    Iterator getNext(Iterator i) const;
    hkBool isValid(Iterator i) const;

protected:
    struct Elem
    {
        hkUlong hash;
        hkUlong key;
        hkUlong value;
    };
    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    Operations m_ops;
};

// Havok 2014.1 hkStringMap.h
template <typename V, typename Allocator = hkContainerHeapAllocator>
class hkStringMap
{
public:
    typedef typename hkCachedHashMap<hkStringMapOperations, Allocator>::Iterator Iterator;

    Iterator getIterator() const
    {
        return m_map.getIterator();
    }
    V getValue(Iterator i) const
    {
        return (V)m_map.getValue(i);
    }
    Iterator getNext(Iterator i) const
    {
        return m_map.getNext(i);
    }
    hkBool isValid(Iterator i) const
    {
        return m_map.isValid(i);
    }

protected:
    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

// Havok 2014.1 hkClassNameRegistry.h
class hkClassNameRegistry : public hkReferencedObject
{
public:
    virtual const char* getName() const = 0;
    virtual const hkClass* getClassByName(const char* className) const = 0;
    virtual void getClasses(hkArray<const hkClass*>& classes) const = 0;
};

// Havok 2014.1 hkDynamicClassNameRegistry.h
class hkDynamicClassNameRegistry : public hkClassNameRegistry
{
public:
    virtual const char* getName() const;
    virtual void setName(const char* name);
    virtual const hkClass* getClassByName(const char* className) const;
    virtual void getClasses(hkArray<const hkClass*>& classes) const;
    virtual void registerClass(const hkClass* klass, const char* name = 0);
    virtual void registerList(const hkClass* const* classes);
    virtual void merge(const hkStringMap<const hkClass*>& mergeFromMap);
    virtual void merge(const hkClassNameRegistry& mergeFrom);

protected:
    const char* m_name;
    hkStringMap<const hkClass*> m_map;
};

// src: PC_PDB_2019 0x1415065a0
void hkDynamicClassNameRegistry::merge(const hkStringMap<const hkClass*>& mergeFromMap)
{
    hkStringMap<const hkClass*>::Iterator iter = mergeFromMap.getIterator();
    while (mergeFromMap.isValid(iter))
    {
        registerClass(mergeFromMap.getValue(iter));
        iter = mergeFromMap.getNext(iter);
    }
}
}   // namespace ns_hkDynamicClassNameRegistry_merge_hkStringMap_hkClass_hkContainerHeapAllocator

// @f4 0x141506630
namespace ns_hkDynamicClassNameRegistry_merge_hkClassNameRegistry {
class Allocator_1415036a0;

class Source {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30(void* out);
};

class Target {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40(void* item, void* unused);
};

class Allocator_141506630 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

struct PtrArray {
    void** data;
    uint32_t size;
    uint32_t capacity;
};

extern Allocator_1415036a0 hkContainerHeapAllocator_s_alloc;

void hkDynamicClassNameRegistry_merge(Target* target, Source* source)
{
    PtrArray collected;
    collected.data = 0;
    collected.size = 0;
    collected.capacity = 0x80000000;

    source->unk30(&collected);

    for (int index = 0; index < (int)collected.size; ++index) {
        void* item = collected.data[index];
        target->unk40(item, 0);
    }

    uint32_t capacity = collected.capacity;
    collected.size = 0;
    if ((int)capacity >= 0) {
        Allocator_141506630* allocator = reinterpret_cast<Allocator_141506630*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc));
        allocator->unk20(collected.data, (capacity & 0x3fffffff) * 8);
    }
}
}   // namespace ns_hkDynamicClassNameRegistry_merge_hkClassNameRegistry

// @f4 0x1415066f0
namespace ns_hkArray_hkClass_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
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
}   // namespace ns_hkArray_hkClass_hkContainerHeapAllocator_pushBack

// @f4 0x141506750
namespace ns_hkDynamicClassNameRegistry_registerClass {
struct Object
{
    void* unk00;
    void* unk08;
    void* unk10;
};

void* hkClass_getName(void* self);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(void* self, void* arg1, void* arg2);

void hkDynamicClassNameRegistry_registerClass(Object* self, void* arg1, void* arg2)
{
    if (arg2 == 0)
        arg2 = hkClass_getName(arg1);

    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert((char*)self + 0x18, arg2, arg1);
}
}   // namespace ns_hkDynamicClassNameRegistry_registerClass

// @f4 0x141506790
namespace ns_hkDynamicClassNameRegistry_registerList {
struct Object;

struct Processor
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40(Object* entry, int flags);
};

void hkDynamicClassNameRegistry_registerList(Processor* processor, Object** entries)
{
    Object** current = entries;
    Object* entry = *current;
    while (entry != 0) {
        processor->unk40(entry, 0);
        entry = *(++current);
    }
}
}   // namespace ns_hkDynamicClassNameRegistry_registerList

// @f4 0x1415067e0
namespace ns_hkTypeInfoRegistry_registerList {
struct ItemLink
{
    void* value;
    ItemLink* next;
};

struct Receiver
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* item);
};

void hkTypeInfoRegistry_registerList(Receiver* receiver, ItemLink* item)
{
    void* value = item->value;
    while (value != 0) {
        receiver->unk20(value);
        item = (ItemLink*)((char*)item + 8);
        value = *(void**)((char*)item + 0);
    }
}
}   // namespace ns_hkTypeInfoRegistry_registerList

// @f4 0x141506aa0
namespace ns_hkSingleton_hkTypeInfoRegistry_replaceInstance {
// src: PC_PDB_2019 0x141506aa0
class hkReferencedObject
{
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void deleteThisReferencedObject() const; // slot 3
    void removeReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            long updated;
            for (;;)
            {
                long old = m_countAndSize;
                updated = ((old - 1) ^ old) & 0xFFFF ^ old;
                if (_InterlockedCompareExchange(&m_countAndSize, updated, old) == old)
                    break;
            }
            if ((unsigned short)updated == 0)
                deleteThisReferencedObject();
        }
    }
    union
    {
        mutable volatile long m_countAndSize;
        struct
        {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

class hkTypeInfoRegistry : public hkReferencedObject
{
};

extern hkTypeInfoRegistry* hkSingleton_hkTypeInfoRegistry_s_instance; // hkSingleton<hkTypeInfoRegistry>::s_instance

template <class T> class hkSingleton
{
public:
    static void replaceInstance(T* t)
    {
        if (hkSingleton_hkTypeInfoRegistry_s_instance)
            hkSingleton_hkTypeInfoRegistry_s_instance->removeReference();
        hkSingleton_hkTypeInfoRegistry_s_instance = t;
    }
};

template void hkSingleton<hkTypeInfoRegistry>::replaceInstance(hkTypeInfoRegistry*);
}   // namespace ns_hkSingleton_hkTypeInfoRegistry_replaceInstance

// @f4 0x141506b00
namespace ns_hkSingleton_hkVtableClassRegistry_replaceInstance {
// src: PC_PDB_2019 0x141506b00
// Havok/Common/Serialize/Util/hkBuiltinTypeRegistry.cpp: swaps the vtable class registry singleton, dropping
// the reference the old instance held.

// src: Havok (hkReferencedObject, reduced: 16-bit reference count in the low half of the word at +8, memory size
// and flags in the high half; a size of 0 marks an object that is never freed)
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void deleteThisReferencedObject() const;   // slot 3

    void removeReference() const
    {
        if (m_memSizeAndFlags != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_countAndSize;
                newValue = ((oldValue - 1) ^ oldValue) & 0xffff ^ oldValue;
            } while (_InterlockedCompareExchange(&m_countAndSize, newValue, oldValue) != oldValue);
            if ((short)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        mutable volatile long m_countAndSize;   // 08
        struct
        {
            short m_referenceCount;             // 08
            unsigned short m_memSizeAndFlags;   // 0a
        };
    };
};

// src: PC_PDB_2019 (hkSingleton<T>)
template <class T>
class hkSingleton
{
public:
    static void replaceInstance(T* t);
};

// src: PC_PDB_2019 (hkVtableClassRegistry, reduced)
class hkVtableClassRegistry : public hkReferencedObject, public hkSingleton<hkVtableClassRegistry>
{
};

extern hkVtableClassRegistry* hkSingleton_hkVtableClassRegistry_s_instance;   // hkSingleton<hkVtableClassRegistry>::s_instance

template <>
void hkSingleton<hkVtableClassRegistry>::replaceInstance(hkVtableClassRegistry* t)
{
    if (hkSingleton_hkVtableClassRegistry_s_instance)
    {
        hkSingleton_hkVtableClassRegistry_s_instance->removeReference();
    }
    hkSingleton_hkVtableClassRegistry_s_instance = t;
}
}   // namespace ns_hkSingleton_hkVtableClassRegistry_replaceInstance

// @f4 0x141506b60
namespace ns_hkDynamicClassNameRegistry_setName {
// src: PC_PDB_2019 0x141506b60
class hkDynamicClassNameRegistry {
public:
    virtual void setName(char const *);
};

void hkDynamicClassNameRegistry::setName(char const * value)
{
    *reinterpret_cast<char const **>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x10) = value;
}
}   // namespace ns_hkDynamicClassNameRegistry_setName

// @f4 0x142bfc080
namespace ns_atexit_hkHavokCurrentClasses_hkHavokDefaultClassRegistry {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char hkBaseObject_vftable;
extern void* hkHavokCurrentClasses_hkHavokDefaultClassRegistry;

void atexit_hkHavokCurrentClasses_hkHavokDefaultClassRegistry()
{
    hkHavokCurrentClasses_hkHavokDefaultClassRegistry = &hkBaseObject_vftable;
}
}   // namespace ns_atexit_hkHavokCurrentClasses_hkHavokDefaultClassRegistry
