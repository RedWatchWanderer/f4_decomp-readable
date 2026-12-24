// Functions of Havok/common/serialize/data/dict/hkDataObjectDict in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "havok_base.h"

// @f4 0x1417d4030
namespace ns_hkDataObjectDict_getClass {
// hkDataObjectDict_getClass: returns the 64-bit value stored at offset 0x10 of its object.
struct Scaleform_ArrayDataBase_GetCapacity_GFx_ButtonDef_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t hkDataObjectDict_getClass(Scaleform_ArrayDataBase_GetCapacity_GFx_ButtonDef_Object *object)
{
    return object->unk10;
}
}   // namespace ns_hkDataObjectDict_getClass

// @f4 0x1417d4040
namespace ns_hkDataClassDict_getDeclaredMemberIndexByName {
// src: Havok 2013.2.0 SDK, Common/Serialize/Data/Dict/hkDataObjectDict.cpp

class hkDataObjectDict;
class hkDataObjectImpl;
class hkDataArrayImpl;
class hkDataClassImpl;
class hkDataClassDict;
class hkDataWorldDict;

// hkCachedHashMap.h, hkStringMap.h (declarations; the shared map names the out-of-line members)
template <typename MapOps, typename MapAlloc>
class hkCachedHashMap
{
public:
    typedef class Dummy* Iterator;

    Iterator findKey(hkUlong key) const;
    hkBool isValid(Iterator i) const;
    void insert(hkUlong key, hkUlong val);
    hkUlong getWithDefault(hkUlong key, hkUlong def) const;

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
    MapOps m_ops;
};

struct hkStringMapOperations
{
};

template <typename StoredData, typename MapAlloc = hkContainerHeapAllocator>
class hkStringMap
{
public:
    void insert(const char* key, StoredData val) { m_map.insert(hkUlong(key), hkUlong(val)); }
    StoredData getWithDefault(const char* key, StoredData def) const { return (StoredData)m_map.getWithDefault(hkUlong(key), hkUlong(def)); }

private:
    hkCachedHashMap<hkStringMapOperations, MapAlloc> m_map;
};

// hkTypeManager.h
class hkTypeManager : public hkReferencedObject
{
public:
    enum SubType
    {
        SUB_TYPE_INVALID,
        SUB_TYPE_VOID,
        SUB_TYPE_BYTE,
        SUB_TYPE_REAL,
        SUB_TYPE_INT,
        SUB_TYPE_CSTRING,
        SUB_TYPE_CLASS,
        SUB_TYPE_POINTER,
        SUB_TYPE_ARRAY,
        SUB_TYPE_TUPLE,
        SUB_TYPE_COUNT_OF
    };

    struct Type
    {
        hkBool isClass() const { return m_subType == SUB_TYPE_CLASS; }
        hkBool isTuple() const { return m_subType == SUB_TYPE_TUPLE; }
        hkBool isArray() const { return m_subType == SUB_TYPE_ARRAY; }
        hkBool isPointer() const { return m_subType == SUB_TYPE_POINTER; }
        hkBool isReal() const { return m_subType == SUB_TYPE_REAL; }
        Type* getParent() const { return m_parent; }
        int getTupleSize() const;
        SubType getSubType() const { return m_subType; }

        SubType m_subType;
        Type* m_parent;
        union
        {
            const char* m_name;
            int m_size;
        } m_extra;
    };
};

// hkDataObjectDeclarations.h
struct _hkDataObject_MemberHandle;
typedef const _hkDataObject_MemberHandle* hkDataObject_MemberHandle;
typedef hkTypeManager::Type* hkDataObject_Type;

class hkDataObject
{
public:
    typedef hkDataObject_Type Type;
    typedef hkDataObject_MemberHandle MemberHandle;
};

// hkDataObjectImpl.h
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();

    mutable hkUint16 m_memSize;
    mutable hkInt16 m_externalCount;
    mutable hkInt32 m_count;
};

class hkDataClassImpl : public hkDataRefCounted
{
public:
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    typedef hkDataObject_MemberHandle MemberHandle;
};

class hkDataWorld : public hkReferencedObject
{
};

class hkDataWorldDict : public hkDataWorld
{
public:
    class ObjectTracker;

    ObjectTracker* m_tracker;
    hkMemoryAllocator* m_allocator;
};

namespace
{
    struct InternedString
    {
        InternedString() : m_cachedString(0) {}
        explicit InternedString(const char* s) : m_cachedString(s) {}
        inline hkBool32 operator==(const InternedString& o) const { return m_cachedString == o.m_cachedString; }
        const char* m_cachedString;
    };

    class InternedStringRefCounted : public hkReferencedObject
    {
    public:
        const char* m_cachedString;
    };

    struct InternedStringHandle
    {
        hkRefPtr<InternedStringRefCounted> m_cached;
    };

    union Union
    {
        hkInt64 i;
        void* p;
        hkReal r;
        char* s;
        hkDataObjectImpl* o;
        hkDataArrayImpl* a;

        void clear(hkDataObject::Type typeIn, hkBool32 destroyStructs = false);
    };
}

// `anonymous namespace'::Union::clearArray (Union::clear's one-element call). Its name in the shared map carries the
// game's anonymous-namespace hash, which no compile of ours reproduces: called through its placeholder, declared with
// external linkage and not defined.
void Union_clearArray(hkTypeManager::Type* typeIn, Union* u, int n, hkBool32 destroyStructs);

inline void Union::clear(hkDataObject::Type typeIn, hkBool32 destroyStructs)
{
    Union_clearArray(typeIn, this, 1, destroyStructs);
}

class hkDataArrayImpl : public hkDataRefCounted
{
public:
    typedef hkDataObject_Type Type;

    virtual Type getType() const = 0;
    virtual void clear() = 0;
    virtual void reserve(int n) = 0;
    virtual void setSize(int size) = 0;
};

class hkDataClassDict : public hkDataClassImpl
{
public:
    struct MemberInfo
    {
        InternedString m_name;
        Union m_default;
        hkDataObject::Type m_type;
        const void* m_valuePtr;
    };

    struct Enum;

    hkDataWorldDict* m_world;
    InternedStringHandle m_name;
    int m_version;
    hkRefPtr<hkDataClassDict> m_parent;
    hkArrayBase<Enum*> m_enums;
    hkArrayBase<MemberInfo> m_memberInfo;
    hkArrayBase<MemberInfo> m_hiddenMemberInfo;

    inline InternedString intern(const char* in) const;
    virtual int getDeclaredMemberIndexByName(const char* nameIn) const;
};

class hkDataWorldDict::ObjectTracker
{
public:
    inline InternedString intern(const char*);

private:
    hkMemoryAllocator* m_allocator;
    hkStringMap<hkDataClassDict*> m_classes;
    char m_pad[0x78 - 0x20];
    hkStringMap<char*> m_interns;
};

// hkString::strDup (the shared map has no name at this address).
char* hkString_strDup_char(const char* s);

inline InternedString hkDataWorldDict::ObjectTracker::intern(const char* sin)
{
    if (sin != 0)
    {
        char* s = m_interns.getWithDefault(sin, 0);
        if (s == 0)
        {
            s = hkString_strDup_char(sin);
            m_interns.insert(s, s);
        }
        return InternedString(s);
    }
    else
    {
        return InternedString();
    }
}

inline InternedString hkDataClassDict::intern(const char* in) const
{
    return m_world->m_tracker->intern(in);
}

int hkDataClassDict::getDeclaredMemberIndexByName(const char* nameIn) const
{
    InternedString internedMemberName = intern(nameIn);
    for (int i = 0; i < m_memberInfo.getSize(); ++i)
    {
        if (m_memberInfo[i].m_name == internedMemberName)
        {
            return i;
        }
    }
    return -1;
}
}   // namespace ns_hkDataClassDict_getDeclaredMemberIndexByName

// @f4 0x1417d4100
namespace ns_hkDataClassDict_getDeclaredMemberInfo {
void hkDataClassDict_getDeclaredMemberInfo(int64_t argument1,int argument2,uint64_t *argument3)
{
  uint64_t value1;
  uint64_t *value2;

  value2 = (uint64_t *)((int64_t)argument2 * 0x20 + *(int64_t *)(argument1 + 0x40));
  value1 = *value2;
  argument3[1] = argument1;
  *argument3 = value1;
  argument3[2] = value2[2];
  argument3[3] = value2[3];
  return;
}
}   // namespace ns_hkDataClassDict_getDeclaredMemberInfo

// @f4 0x1417d4130
namespace ns_hkDataRefCounted_getExternalReferenceCount {
struct UnkObject {
    uint64_t unk00;
    uint16_t unk08;
};

unsigned int hkDataRefCounted_getExternalReferenceCount(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_hkDataRefCounted_getExternalReferenceCount

// @f4 0x1417d4140
namespace ns_hkSerializeMultiMap_getFirstIndex_hkDataObjectDict {
void* hkMapBase_getWithDefault_u_int64_u_int64(void* string, const char* text, unsigned long long length);

// src: reasoned layout: a string member at +0x10
struct Owner {
    void* unk00;     // 00
    void* unk08;     // 08
    char text[8];    // 10
};

// src: reasoned; hkMapBase_getWithDefault_u_int64_u_int64 on the +0x10 member with the whole text (length -1). Name unknown.
void* hkSerializeMultiMap_getFirstIndex_hkDataObjectDict(Owner* owner, const char* text)
{
    return hkMapBase_getWithDefault_u_int64_u_int64(owner->text, text, (unsigned long long)-1);
}
}   // namespace ns_hkSerializeMultiMap_getFirstIndex_hkDataObjectDict

// @f4 0x1417d4150
namespace ns_hkSerializeMultiMap_getFirstIndex_hkDataObjectDict_2 {
void* hkMapBase_getWithDefault_u_int64_u_int64(void* string, const char* text, unsigned long long length);

// src: reasoned layout: a string member at +0x10
struct Owner {
    void* unk00;     // 00
    void* unk08;     // 08
    char text[8];    // 10
};

// src: reasoned; hkMapBase_getWithDefault_u_int64_u_int64 on the +0x10 member with the whole text (length -1), a second copy. Name unknown.
void* hkSerializeMultiMap_getFirstIndex_hkDataObjectDict_2(Owner* owner, const char* text)
{
    return hkMapBase_getWithDefault_u_int64_u_int64(owner->text, text, (unsigned long long)-1);
}
}   // namespace ns_hkSerializeMultiMap_getFirstIndex_hkDataObjectDict_2

// @f4 0x1417d4160
namespace ns_hkSerializeMultiMap_getFreeIndex_hkDataObjectDict {
extern "C" void hkArrayUtil_reserveMore(void* a, void* b, uint32_t c);
extern "C" char hkContainerHeapAllocator_s_alloc;

struct Cls {
    void* data;
    uint32_t size;
    uint32_t capacity;
    uint8_t unk10[0x10];
    int32_t index;
};

extern "C" int32_t hkSerializeMultiMap_getFreeIndex_hkDataObjectDict(Cls* self)
{
    int32_t idx = self->index;
    if (idx != -1) {
        uint8_t* base = static_cast<uint8_t*>(self->data);
        int32_t next = *reinterpret_cast<int32_t*>(base + static_cast<int64_t>(idx) * 16 + 8);
        self->index = next;
        return idx;
    }
    uint32_t size = self->size;
    uint32_t cap = self->capacity & 0x3FFFFFFF;
    if (size == cap) {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, self, 0x10);
    }
    ++self->size;
    return static_cast<int32_t>(size);
}
}   // namespace ns_hkSerializeMultiMap_getFreeIndex_hkDataObjectDict

// @f4 0x1417d41d0
namespace ns_hkSerializeMultiMap_getFreeIndex_hkDataObjectDict_2 {
extern "C" void hkArrayUtil_reserveMore(void* a, void* b, uint32_t c);
extern "C" char hkContainerHeapAllocator_s_alloc;

struct Cls {
    void* data;
    uint32_t size;
    uint32_t capacity;
    uint8_t unk10[0x10];
    int32_t index;
};

extern "C" int32_t hkSerializeMultiMap_getFreeIndex_hkDataObjectDict_2(Cls* self)
{
    int32_t idx = self->index;
    if (idx != -1) {
        uint8_t* base = static_cast<uint8_t*>(self->data);
        int32_t next = *reinterpret_cast<int32_t*>(base + static_cast<int64_t>(idx) * 16 + 8);
        self->index = next;
        return idx;
    }
    uint32_t size = self->size;
    uint32_t cap = self->capacity & 0x3FFFFFFF;
    if (size == cap) {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, self, 0x10);
    }
    ++self->size;
    return static_cast<int32_t>(size);
}
}   // namespace ns_hkSerializeMultiMap_getFreeIndex_hkDataObjectDict_2

// @f4 0x1417d4240
namespace ns_StructArrayImplementation_Object_getHandle {
// src: reasoned; an (object, index) cursor returned by value
struct Cursor {
    void* object;              // 00
    unsigned long long index;  // 08
};

class Container {
public:
    Cursor StructArrayImplementation_Object_getHandle();
};

// src: reasoned; a cursor at the start of this container. Name unknown.
Cursor Container::StructArrayImplementation_Object_getHandle()
{
    Cursor cursor;
    cursor.object = this;
    cursor.index = 0;
    return cursor;
}
}   // namespace ns_StructArrayImplementation_Object_getHandle

// @f4 0x1417d4250
namespace ns_hkDataObjectDict_getHandle {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* hkDataObjectDict_getHandle(void* apArg1, Object* apArg2)
{
    apArg2->m0 = apArg1;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace ns_hkDataObjectDict_getHandle

// @f4 0x1417d4260
namespace ns_hkDataArray_getImplementation {
__int64 hkDataArray_getImplementation(const __int64* value)
{
    return *value;
}
}   // namespace ns_hkDataArray_getImplementation

// @f4 0x1417d4270
namespace ns_hkDataClass_getImplementation_hkDataObjectDict {
__int64 hkDataClass_getImplementation_hkDataObjectDict(const __int64* value)
{
    return *value;
}
}   // namespace ns_hkDataClass_getImplementation_hkDataObjectDict

// @f4 0x1417d4280
namespace ns_hkDataClass_getImplementation_hkDataObjectDict_2 {
struct Object
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t hkDataClass_getImplementation_hkDataObjectDict_2(const Object* object)
{
    return object->value;
}
}   // namespace ns_hkDataClass_getImplementation_hkDataObjectDict_2

// @f4 0x1417d4290
namespace ns_hkDataObject_getImplementation {
__int64 hkDataObject_getImplementation(const __int64* value)
{
    return *value;
}
}   // namespace ns_hkDataObject_getImplementation

// @f4 0x1417d42a0
namespace ns_hkDataObjectDict_getInnerWorld {
struct Inner
{
    uint8_t unk00[0x10];
    void* value; // 0x10
};

struct Object
{
    void* hkDataObjectDict_getInnerWorld() const;

    uint8_t unk00[0x10];
    Inner* inner; // 0x10
};

// Returns the inner object's value.
void* Object::hkDataObjectDict_getInnerWorld() const
{
    return inner->value;
}
}   // namespace ns_hkDataObjectDict_getInnerWorld

// @f4 0x1417d42b0
namespace ns_VariableIntArrayImplementation_getIntType {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
};
int VariableIntArrayImplementation_getIntType(const UnknownRecord* record)
{
    return record->unk18;
}
}   // namespace ns_VariableIntArrayImplementation_getIntType

// @f4 0x1417d42c0
namespace ns_hkPointerMap_hkDataArrayImpl_int_hkContainerHeapAllocator_getIterator {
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

int64_t hkPointerMap_hkDataArrayImpl_int_hkContainerHeapAllocator_getIterator(Container* object)
{
    int64_t count = object->count;
    int32_t index = 0;
    int64_t i = 0;
    if (count >= 0)
    {
        Entry* entry = object->entries;
        do
        {
            if (entry->value != -1)
                break;
            ++i;
            ++index;
            ++entry;
        } while (i <= count);
    }
    return index;
}
}   // namespace ns_hkPointerMap_hkDataArrayImpl_int_hkContainerHeapAllocator_getIterator

// @f4 0x1417d42f0
namespace ns_hkPointerMap_getIterator {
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

int64_t hkPointerMap_getIterator(Container* object)
{
    int64_t count = object->count;
    int32_t index = 0;
    int64_t i = 0;
    if (count >= 0)
    {
        Entry* entry = object->entries;
        do
        {
            if (entry->value != -1)
                break;
            ++i;
            ++index;
            ++entry;
        } while (i <= count);
    }
    return index;
}
}   // namespace ns_hkPointerMap_getIterator

// @f4 0x1417d4320
namespace ns_hkStringMap_char_hkContainerHeapAllocator_getIterator {
void hkCachedHashMap_getIterator_hkStringMap();

void hkStringMap_char_hkContainerHeapAllocator_getIterator(void)
{
    hkCachedHashMap_getIterator_hkStringMap();
    return;
}
}   // namespace ns_hkStringMap_char_hkContainerHeapAllocator_getIterator

// @f4 0x1417d4330
namespace ns_hkStringMap_getIterator_hkDataObjectDict {
void hkCachedHashMap_getIterator_hkStringMap();

void hkStringMap_getIterator_hkDataObjectDict(void)
{
    hkCachedHashMap_getIterator_hkStringMap();
    return;
}
}   // namespace ns_hkStringMap_getIterator_hkDataObjectDict

// @f4 0x1417d4340
namespace ns_hkStringMap_hkDataClassDict_hkContainerHeapAllocator_getIterator {
void hkCachedHashMap_getIterator_hkStringMap();

void hkStringMap_hkDataClassDict_hkContainerHeapAllocator_getIterator(void)
{
    hkCachedHashMap_getIterator_hkStringMap();
    return;
}
}   // namespace ns_hkStringMap_hkDataClassDict_hkContainerHeapAllocator_getIterator

// @f4 0x1417d4350
namespace ns_hkPointerMap_hkDataArrayImpl_int_hkContainerHeapAllocator_getKey {
// src: reasoned; a 16-byte entry (pointer, then a 32-bit value)
struct Entry {
    void* pointer;       // 00
    unsigned int value;  // 08
    unsigned int unk0c;  // 0c
};

struct Array {
    Entry* entries;  // 00
};

// src: reasoned; the pointer of entry i. Name unknown.
void* hkPointerMap_hkDataArrayImpl_int_hkContainerHeapAllocator_getKey(const Array* array, int i)
{
    return array->entries[i].pointer;
}
}   // namespace ns_hkPointerMap_hkDataArrayImpl_int_hkContainerHeapAllocator_getKey

// @f4 0x1417d4360
namespace ns_hkDataClassDict_getMemberIndexByName {
typedef uint64_t hkUlong;

struct hkStringMapOperations
{
    void* m_unused;
};

struct hkContainerHeapAllocator;

template <typename Operations, typename Allocator>
class hkCachedHashMap
{
public:
    hkUlong getWithDefault(hkUlong key, hkUlong def) const;
    void insert(hkUlong key, hkUlong val);

    struct Elem;
    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    Operations m_ops;
};

// hkString::strDup; the allocator argument is not passed at this call site
char* hkString_strDup_char(const char* src);

namespace
{
    struct InternedStringHandle
    {
        const char* m_cachedString;
        bool operator==(const InternedStringHandle& o) const { return m_cachedString == o.m_cachedString; }
    };
}

struct hkDataObjectDictTracker_hkDataClassDict_getMemberIndexByName
{
    char pad0[0x78];
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_interned;  // +0x78

    InternedStringHandle intern(const char* s)
    {
        InternedStringHandle h;
        if (s)
        {
            const char* r = (const char*)m_interned.getWithDefault((hkUlong)s, 0);
            if (r == 0)
            {
                r = hkString_strDup_char(s);
                m_interned.insert((hkUlong)r, (hkUlong)r);
            }
            h.m_cachedString = r;
        }
        else
        {
            h.m_cachedString = 0;
        }
        return h;
    }
};

class hkDataWorldDict
{
public:
    char pad0[0x10];
    hkDataObjectDictTracker_hkDataClassDict_getMemberIndexByName* m_tracker;  // +0x10
};

template <typename T>
class hkArrayBase
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    int getSize() const { return m_size; }
    const T& operator[](int i) const { return m_data[i]; }
};

class hkDataClassImpl
{
public:
    virtual ~hkDataClassImpl();
    virtual void* getWorld() const;
    virtual const char* getName() const;
    virtual int getVersion() const;
    virtual hkDataClassImpl* getParent() const;
    virtual bool isSuperClass(const hkDataClassImpl* k) const;
    virtual int getNumDeclaredMembers() const;
    virtual void getDeclaredMemberInfo(int i, void* info) const;
    virtual int getDeclaredMemberIndexByName(const char* name) const;
    virtual int getNumMembers() const;
    virtual void getMemberInfo(int i, void* info) const;
    virtual int getMemberIndexByName(const char* nameIn) const;

    unsigned short m_memSizeAndFlags;
    unsigned short m_referenceCount;
};

template <typename T>
class hkRefPtr
{
public:
    T* m_pntr;
    T* val() const { return m_pntr; }
    operator T*() const { return m_pntr; }
};

class hkDataClassDict : public hkDataClassImpl
{
public:
    struct Enum;
    struct MemberInfo
    {
        InternedStringHandle m_name;
        char pad[0x18];
    };

    virtual int getMemberIndexByName(const char* nameIn) const;

    hkDataWorldDict* m_world;                       // +0x10
    const char* m_name;                             // +0x18
    int m_version;                                  // +0x20
    hkRefPtr<hkDataClassDict> m_parent;             // +0x28
    hkArrayBase<Enum*> m_enums;                     // +0x30
    hkArrayBase<MemberInfo> m_memberInfo;           // +0x40
    hkArrayBase<MemberInfo> m_hiddenMemberInfo;     // +0x50
};

// src: PC_PDB_2019 0x1417d4360
int hkDataClassDict::getMemberIndexByName(const char* nameIn) const
{
    InternedStringHandle name = m_world->m_tracker->intern(nameIn);
    for (const hkDataClassDict* c = this; c != 0; c = c->m_parent)
    {
        for (int i = 0; i < c->m_memberInfo.getSize(); ++i)
        {
            if (c->m_memberInfo[i].m_name == name)
            {
                return i - c->getNumDeclaredMembers() + c->getNumMembers();
            }
        }
    }
    return -1;
}
}   // namespace ns_hkDataClassDict_getMemberIndexByName

// @f4 0x1417d4440
namespace ns_StructArrayImplementation_Object_getMemberInfo {
// StructArrayImplementation::Object, virtual function slot 25.  src: RTTI
struct StructArrayObject {
    uint64_t data0;  // 0x00
    uint64_t data1;  // 0x08
    uint64_t data2;  // 0x10
    uint64_t data3;  // 0x18

    void copyInto(const StructArrayObject* src, StructArrayObject* dst) const;
};

// Copy the object's fields into the destination, leaving the second field clear.
void StructArrayObject::copyInto(const StructArrayObject* src, StructArrayObject* dst) const {
    dst->data0 = src->data0;
    dst->data1 = 0;
    dst->data2 = src->data2;
    dst->data3 = src->data3;
}
}   // namespace ns_StructArrayImplementation_Object_getMemberInfo

// @f4 0x1417d4460
namespace ns_hkDataClassDict_getMemberInfo {
// src: PC_PDB_2019 0x1417d4460

struct hkDataClass_MemberInfo
{
    const char* m_name;
    const void* m_owner;
    void* m_type;
    const void* m_valuePtr;
};

struct hkMemberInfoArray
{
    hkDataClass_MemberInfo* m_data;
    int m_size;
    int m_capacity;
};

struct hkDataClassDict;

struct hkDataClassImplVTable
{
    void* m_slots[9];
    int (*m_getNumMembers)(const hkDataClassDict*);
};

struct hkDataClassDict
{
    const hkDataClassImplVTable* m_vtable;  // 0
    char m_pad0[32];                        // 8
    hkDataClassDict* m_parent;              // 40
    char m_pad1[16];                        // 48
    hkMemberInfoArray m_memberInfo;         // 64
};

void hkDataClassDict_getMemberInfo(const hkDataClassDict* self, int memberIndex, hkDataClass_MemberInfo& info)
{
    int index = memberIndex - self->m_vtable->m_getNumMembers(self);
    const hkDataClassDict* dict = self;
    while (dict)
    {
        index += dict->m_memberInfo.m_size;
        if (index >= 0)
            break;
        dict = dict->m_parent;
    }
    if (!dict)
        return;
    const hkDataClass_MemberInfo& member = dict->m_memberInfo.m_data[index];
    info.m_name = member.m_name;
    info.m_owner = dict;
    info.m_type = member.m_type;
    info.m_valuePtr = member.m_valuePtr;
}
}   // namespace ns_hkDataClassDict_getMemberInfo

// @f4 0x1417d44e0
namespace ns_hkDataObjectDict_getMemberInfo {
void hkDataObjectDict_getMemberInfo(uint64_t argument1,uint64_t *argument2,uint64_t *argument3)
{
  uint64_t value1;

  value1 = *argument2;
  argument3[1] = 0;
  *argument3 = value1;
  argument3[2] = argument2[2];
  argument3[3] = argument2[3];
  return;
}
}   // namespace ns_hkDataObjectDict_getMemberInfo

// @f4 0x1417d45b0
namespace ns_StructArrayImplementation_Object_getMemberIterator {
int StructArrayImplementation_Object_getMemberIterator()
{
    return 0;
}
}   // namespace ns_StructArrayImplementation_Object_getMemberIterator

// @f4 0x1417d45c0
namespace ns_hkDataObjectDict_getMemberIterator {
// src: PC_PDB_2019 (hkDataObjectDict), 48 bytes
class hkDataObjectDict {
public:
    virtual int getMemberIterator() const;
};

// No member iterator is available for the base dictionary.
// src: PC_PDB_2019 0x1417d45c0
int hkDataObjectDict::getMemberIterator() const
{
    return 0;
}
}   // namespace ns_hkDataObjectDict_getMemberIterator

// @f4 0x1417d45d0
namespace ns_StructArrayImplementation_Object_getMemberName {
// StructArrayImplementation::Object, virtual function slot 8.  src: RTTI
// Reads the first word of the element at the given index.  src: reasoned name
struct StructArrayElement {
    uint64_t value;  // 0x00
    uint64_t unk08;  // 0x08
};

struct StructArrayStorage {
    uint64_t unk00;  // 0x00
    uint64_t unk08;  // 0x08
    StructArrayElement* elements;  // 0x10
};

struct StructArrayObject {
    uint64_t unk00;  // 0x00
    uint64_t unk08;  // 0x08
    StructArrayStorage* storage;  // 0x10

    uint64_t getElement(int index) const;
};

uint64_t StructArrayObject::getElement(int index) const {
    return storage->elements[index].value;
}
}   // namespace ns_StructArrayImplementation_Object_getMemberName

// @f4 0x1417d45f0
namespace ns_hkDataObjectDict_getMemberName {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct MemberData
{
    char const* m_name;
    uint8_t unknown008[8];
};

struct hkArrayBase
{
    MemberData* m_data;
    uint32_t m_size;
    uint32_t m_capacity;
};

struct hkDataObjectDict
{
    uint8_t unknown000[0x18];
    hkArrayBase m_memberData;
    uint32_t m_createdDuringPatching;
};

char const* hkDataObjectDict_getMemberName(hkDataObjectDict const* object, int it)
{
    return object->m_memberData.m_data[it].m_name;
}
}   // namespace ns_hkDataObjectDict_getMemberName

// @f4 0x1417d4600
namespace ns_StructArrayImplementation_Object_getMemberValue {
struct StructInstance;

struct ArrayElement
{
    StructInstance* value;
    uint64_t metadata;
};

struct StructArrayStorage
{
    uint64_t size;
    uint64_t capacity;
    const ArrayElement* entries;
};

struct ElementHandle;

struct StructArrayObject
{
    const void* dispatch;
    uint64_t arrayType;
    const StructArrayStorage* storage;

    ElementHandle StructArrayImplementation_Object_getMemberValue(int32_t index) const;
};

struct ElementHandle
{
    const StructArrayObject* owner;
    StructInstance* value;
};

ElementHandle StructArrayObject::StructArrayImplementation_Object_getMemberValue(int32_t index) const
{
    ElementHandle result = { this, storage->entries[index].value };
    return result;
}
}   // namespace ns_StructArrayImplementation_Object_getMemberValue

// @f4 0x1417d4620
namespace ns_hkDataObjectDict_getMemberValue {
struct Pair {
    void* first;
    void* second;
};

struct Owner {
    char m_space[0x18];
    void** m_table;
    Pair hkDataObjectDict_getMemberValue(int index);
};

Pair Owner::hkDataObjectDict_getMemberValue(int index) {
    Pair result = {this, m_table[index * 2]};
    return result;
}
}   // namespace ns_hkDataObjectDict_getMemberValue

// @f4 0x1417d4640
namespace ns_hkDataClassDict_getName {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};


void* hkDataClassDict_getName(Object* apArg1)
{
    return apArg1->m18->m10;
}
}   // namespace ns_hkDataClassDict_getName

// @f4 0x1417d4650
namespace ns_hkPointerMap_hkDataArrayImpl_int_hkContainerHeapAllocator_getNext {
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

int64_t hkPointerMap_hkDataArrayImpl_int_hkContainerHeapAllocator_getNext(Container* object, int32_t startIndex)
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
}   // namespace ns_hkPointerMap_hkDataArrayImpl_int_hkContainerHeapAllocator_getNext

// @f4 0x1417d4690
namespace ns_hkPointerMap_getNext {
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

int64_t hkPointerMap_getNext(Container* object, int32_t startIndex)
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
}   // namespace ns_hkPointerMap_getNext

// @f4 0x1417d46d0
namespace ns_hkStringMap_char_hkContainerHeapAllocator_getNext {
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getNext();

void hkStringMap_char_hkContainerHeapAllocator_getNext(void)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getNext();
    return;
}
}   // namespace ns_hkStringMap_char_hkContainerHeapAllocator_getNext

// @f4 0x1417d46e0
namespace ns_hkStringMap_InternedStringRefCounted_hkContainerHeapAllocator_getNext {
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getNext();

void hkStringMap_InternedStringRefCounted_hkContainerHeapAllocator_getNext(void)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getNext();
    return;
}
}   // namespace ns_hkStringMap_InternedStringRefCounted_hkContainerHeapAllocator_getNext

// @f4 0x1417d46f0
namespace ns_hkStringMap_hkDataClassDict_hkContainerHeapAllocator_getNext {
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getNext();

void hkStringMap_hkDataClassDict_hkContainerHeapAllocator_getNext(void)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getNext();
    return;
}
}   // namespace ns_hkStringMap_hkDataClassDict_hkContainerHeapAllocator_getNext

// @f4 0x1417d4700
namespace ns_hkSerializeMultiMap_getNextIndex_hkDataObjectDict {
// src: reasoned; a 16-byte entry (pointer, then a 32-bit value)
struct Entry {
    void* pointer;       // 00
    unsigned int value;  // 08
    unsigned int unk0c;  // 0c
};

struct Array {
    Entry* entries;  // 00
};

// src: reasoned; the 32-bit value of entry i. Name unknown.
unsigned int hkSerializeMultiMap_getNextIndex_hkDataObjectDict(const Array* array, int i)
{
    return array->entries[i].value;
}
}   // namespace ns_hkSerializeMultiMap_getNextIndex_hkDataObjectDict

// @f4 0x1417d4710
namespace ns_hkSerializeMultiMap_getNextIndex_hkDataObjectDict_2 {
// src: reasoned; a 16-byte entry (pointer, then a 32-bit value)
struct Entry {
    void* pointer;       // 00
    unsigned int value;  // 08
    unsigned int unk0c;  // 0c
};

struct Array {
    Entry* entries;  // 00
};

// src: reasoned; the 32-bit value of entry i, a second accessor. Name unknown.
unsigned int hkSerializeMultiMap_getNextIndex_hkDataObjectDict_2(const Array* array, int i)
{
    return array->entries[i].value;
}
}   // namespace ns_hkSerializeMultiMap_getNextIndex_hkDataObjectDict_2

// @f4 0x1417d4720
namespace ns_StructArrayImplementation_Object_getNextMember {
unsigned int StructArrayImplementation_Object_getNextMember(const void* context, unsigned int value)
{
    return value + 1;
}
}   // namespace ns_StructArrayImplementation_Object_getNextMember

// @f4 0x1417d4730
namespace ns_hkDataObjectDict_getNextMember {
// src: PC_PDB_2019 0x1417d4730  StructArrayImplementation::Object::getNextMember
struct Object
{
    void** vtbl;              // 0x00
    int getNextMember(int it) const;
};

int Object::getNextMember(int it) const
{
    return it + 1;
}
}   // namespace ns_hkDataObjectDict_getNextMember

// @f4 0x1417d4740
namespace ns_hkDataClass_getNumDeclaredMembers {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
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
};


void hkDataClass_getNumDeclaredMembers(Object* apArg1)
{
    apArg1->m0->vf6();
}
}   // namespace ns_hkDataClass_getNumDeclaredMembers

// @f4 0x1417d4750
namespace ns_hkDataClassDict_getNumDeclaredMembers {
// src: PC_PDB_2019 0x1417d4750  virtual int hkDataClassDict::getNumDeclaredMembers() const
struct hkDataClassDict_getNumDeclaredMembers
{
    uint8_t pad0[0x48];   // 0x00
    int value;                // 0x48
    int get() const;
};

int hkDataClassDict_getNumDeclaredMembers::get() const
{
    return value;
}
}   // namespace ns_hkDataClassDict_getNumDeclaredMembers

// @f4 0x1417d4760
namespace ns_hkDataClassDict_getNumMembers {
struct Node {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Node* next;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint32_t value;
};

uint32_t hkDataClassDict_getNumMembers(Node* node)
{
    Node* child = node->next;
    uint32_t total = node->value;
    while (child)
    {
        total += child->value;
        child = child->next;
    }
    return total;
}
}   // namespace ns_hkDataClassDict_getNumMembers

// @f4 0x1417d4780
namespace ns_hkTypeManager_Type_getParent {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *hkTypeManager_Type_getParent();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::hkTypeManager_Type_getParent()
{
    return form;
}
}   // namespace ns_hkTypeManager_Type_getParent

// @f4 0x1417d4790
namespace ns_hkDataClass_getParent {
class hkDataClassImpl;

class hkDataClass {
public:
    hkDataClass(hkDataClassImpl* impl) : m_impl(impl) {}

    hkDataClass getParent() const;

private:
    hkDataClassImpl* m_impl;   // +0x00
};

class hkDataClassImpl {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();

    virtual hkDataClassImpl* getParent() const;   // slot 4
};

// src: PC_PDB_2019 0x1417d4790
hkDataClass hkDataClass::getParent() const
{
    return hkDataClass(m_impl->getParent());
}
}   // namespace ns_hkDataClass_getParent

// @f4 0x1417d47b0
namespace ns_hkDataClassDict_getParent {
// An object whose 8-byte field at offset 0x28 is read and returned.
struct Word28Holder
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
    uint64_t unk10; // 010
    uint64_t unk18; // 018
    uint64_t unk20; // 020
    uint64_t unk28; // 028
};

uint64_t hkDataClassDict_getParent(Word28Holder* object)
{
    return object->unk28;
}
}   // namespace ns_hkDataClassDict_getParent

// @f4 0x1417d47c0
namespace ns_BasicArrayImplementation_unsigned_char_getSize {
struct Object
{
    uint8_t unk00[0x18];
    uint32_t value; // 0x18
};

// Returns the 32-bit field at offset 0x18.
uint32_t BasicArrayImplementation_unsigned_char_getSize(const Object* object)
{
    return object->value;
}
}   // namespace ns_BasicArrayImplementation_unsigned_char_getSize

// @f4 0x1417d47d0
namespace ns_BasicArrayImplementation_float_getSize {
struct Object
{
    uint8_t unk00[0x18];
    uint32_t value; // 0x18
};

// Returns the 32-bit field at offset 0x18.
uint32_t BasicArrayImplementation_float_getSize(const Object* object)
{
    return object->value;
}
}   // namespace ns_BasicArrayImplementation_float_getSize

// @f4 0x1417d47e0
namespace ns_BasicArrayImplementation_char_getSize {
struct Object
{
    uint8_t unk00[0x18];
    uint32_t value; // 0x18
};

// Returns the 32-bit field at offset 0x18.
uint32_t BasicArrayImplementation_char_getSize(const Object* object)
{
    return object->value;
}
}   // namespace ns_BasicArrayImplementation_char_getSize

// @f4 0x1417d47f0
namespace ns_BasicArrayImplementation_hkDataArrayImpl_getSize {
struct Object
{
    uint8_t unk00[0x18];
    uint32_t value; // 0x18
};

// Returns the 32-bit field at offset 0x18.
uint32_t BasicArrayImplementation_hkDataArrayImpl_getSize(const Object* object)
{
    return object->value;
}
}   // namespace ns_BasicArrayImplementation_hkDataArrayImpl_getSize

// @f4 0x1417d4800
namespace ns_BasicArrayImplementation_hkDataObjectImpl_getSize {
struct Object
{
    uint8_t unk00[0x18];
    uint32_t value; // 0x18
};

// Returns the 32-bit field at offset 0x18.
uint32_t BasicArrayImplementation_hkDataObjectImpl_getSize(const Object* object)
{
    return object->value;
}
}   // namespace ns_BasicArrayImplementation_hkDataObjectImpl_getSize

// @f4 0x1417d4810
namespace ns_hkArrayBase_hkDataClassDict_Enum_getSize {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_hkDataClassDict_Enum_getSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_hkArrayBase_hkDataClassDict_Enum_getSize

// @f4 0x1417d4820
namespace ns_hkArrayBase_hkDataArrayImpl_getSize {
struct Object
{
    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Returns the 32-bit field at offset 0x8.
uint32_t hkArrayBase_hkDataArrayImpl_getSize(const Object* object)
{
    return object->value;
}
}   // namespace ns_hkArrayBase_hkDataArrayImpl_getSize

// @f4 0x1417d4830
namespace ns_hkArrayBase_hkDataClassDict_getSize {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_hkDataClassDict_getSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_hkArrayBase_hkDataClassDict_getSize

// @f4 0x1417d4840
namespace ns_hkArrayBase_hkDataObjectDict_getSize {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_hkDataObjectDict_getSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_hkArrayBase_hkDataObjectDict_getSize

// @f4 0x1417d4850
namespace ns_hkArrayBase_hkDataObjectImpl_getSize {
struct Object
{
    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Returns the 32-bit field at offset 0x8.
uint32_t hkArrayBase_hkDataObjectImpl_getSize(const Object* object)
{
    return object->value;
}
}   // namespace ns_hkArrayBase_hkDataObjectImpl_getSize

// @f4 0x1417d4860
namespace ns_hkArrayBase_hkDataClass_Cinfo_Member_getSize {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_hkDataClass_Cinfo_Member_getSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_hkArrayBase_hkDataClass_Cinfo_Member_getSize

// @f4 0x1417d4870
namespace ns_hkArrayBase_StructArrayImplementation_MemberData_getSize {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_StructArrayImplementation_MemberData_getSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_hkArrayBase_StructArrayImplementation_MemberData_getSize

// @f4 0x1417d4880
namespace ns_hkArrayBase_hkDataObjectDict_MemberData_getSize {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_hkDataObjectDict_MemberData_getSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_hkArrayBase_hkDataObjectDict_MemberData_getSize

// @f4 0x1417d4890
namespace ns_hkArrayBase_hkDataClassDict_MemberInfo_getSize {
struct Object
{
    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Returns the 32-bit field at offset 0x8.
uint32_t hkArrayBase_hkDataClassDict_MemberInfo_getSize(const Object* object)
{
    return object->value;
}
}   // namespace ns_hkArrayBase_hkDataClassDict_MemberInfo_getSize

// @f4 0x1417d48a0
namespace ns_hkArrayBase_getSize_hkDataObjectDict {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_getSize_hkDataObjectDict(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_hkArrayBase_getSize_hkDataObjectDict

// @f4 0x1417d48b0
namespace ns_hkArrayBase_getSize_hkDataObjectDict_2 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_getSize_hkDataObjectDict_2(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_hkArrayBase_getSize_hkDataObjectDict_2

// @f4 0x1417d48c0
namespace ns_hkArrayBase_hkDataClass_MemberInfo_getSize {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_hkDataClass_MemberInfo_getSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_hkArrayBase_hkDataClass_MemberInfo_getSize

// @f4 0x1417d48d0
namespace ns_hkArrayBase_int64_getSize {
struct Object
{
    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Returns the 32-bit field at offset 0x8.
uint32_t hkArrayBase_int64_getSize(const Object* object)
{
    return object->value;
}
}   // namespace ns_hkArrayBase_int64_getSize

// @f4 0x1417d48e0
namespace ns_hkPointerMap_hkDataArrayImpl_int_hkContainerHeapAllocator_getSize {
// Object whose flags word lives at offset 8.
struct Unk {
    void* unk00;
    uint32_t unk08;
};

// Returns the flags word with the top bit cleared.
uint32_t hkPointerMap_hkDataArrayImpl_int_hkContainerHeapAllocator_getSize(Unk* obj) {
    return obj->unk08 & ~(1u << 31);
}
}   // namespace ns_hkPointerMap_hkDataArrayImpl_int_hkContainerHeapAllocator_getSize

// @f4 0x1417d48f0
namespace ns_hkStringMap_hkDataClassDict_hkContainerHeapAllocator_getSize {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkStringMap_hkDataClassDict_hkContainerHeapAllocator_getSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_hkStringMap_hkDataClassDict_hkContainerHeapAllocator_getSize

// @f4 0x1417d4900
namespace ns_ArrayOfTuplesImplementation_getSize {
class Source {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual int Slot05();
};

// src: reasoned layout from this function
struct View {
    void* unk00;               // 00
    void* unk08;               // 08
    void* unk10;               // 10
    Source* source;  // 18
    int stride;                // 20
};

// src: reasoned; the source slot 5 size divided by the stride (an element count). Name unknown.
int ArrayOfTuplesImplementation_getSize(const View* view)
{
    return view->source->Slot05() / view->stride;
}
}   // namespace ns_ArrayOfTuplesImplementation_getSize

// @f4 0x1417d4920
namespace ns_RealArrayView_getSize {
struct UnknownRecord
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
};
int RealArrayView_getSize(const UnknownRecord* record)
{
    return record->unk20;
}
}   // namespace ns_RealArrayView_getSize

// @f4 0x1417d4930
namespace ns_StructArrayImplementation_getSize {
struct UnknownRecord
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
};
int StructArrayImplementation_getSize(const UnknownRecord* record)
{
    return record->unk30;
}
}   // namespace ns_StructArrayImplementation_getSize

// @f4 0x1417d4940
namespace ns_VariableIntArrayImplementation_getSize {
// src: reasoned layout from this function
struct View {
    char unk00[0x18];
    int kind;          // 18
    int unk1c;         // 1c
    void* unk20;       // 20
    int first;         // 28
    int unk2c;         // 2c
    void* unk30;       // 30
    int second;        // 38
};

// src: reasoned; the value that goes with the kind (0: +0x28, 1: +0x38, otherwise 0). Name unknown.
int VariableIntArrayImplementation_getSize(const View* view)
{
    switch (view->kind) {
    case 0:
        return view->first;
    case 1:
        return view->second;
    }
    return 0;
}
}   // namespace ns_VariableIntArrayImplementation_getSize

// @f4 0x1417d4960
namespace ns_VecArrayImplementation_getSize {
int hkTypeManager_Type_getTupleSize(void* format);

// src: reasoned layout from this function
struct View {
    char unk00[0x18];
    int size;         // 18
    int unk1c;        // 1c
    void* unk20;      // 20
    void* format;     // 28
};

// src: reasoned; the size divided by hkTypeManager_Type_getTupleSize of the format (an element count). Name unknown.
int VecArrayImplementation_getSize(const View* view)
{
    int size = view->size;
    return size / hkTypeManager_Type_getTupleSize(view->format);
}
}   // namespace ns_VecArrayImplementation_getSize

// @f4 0x1417d4980
namespace ns_ArrayOfTuplesImplementation_View_getSize {
int hkTypeManager_Type_getTupleSize(void* format);

class Source {
public:
    virtual void Slot00();
    virtual void* Slot01();
};

struct View {
    void* unk00;               // 00
    void* unk08;               // 08
    Source* source;  // 10
};

// src: reasoned; hkTypeManager_Type_getTupleSize of the source slot 1 result. Name unknown.
int ArrayOfTuplesImplementation_View_getSize(const View* view)
{
    return hkTypeManager_Type_getTupleSize(view->source->Slot01());
}
}   // namespace ns_ArrayOfTuplesImplementation_View_getSize

// @f4 0x1417d4a20
namespace ns_hkDataWorldDict_ObjectTracker_getTrackedStructArrays {
// src: Havok 2013.2.0 SDK, Common/Serialize/Data/Dict/hkDataObjectDict.cpp

class hkDataObjectDict;
class hkDataObjectImpl;
class hkDataArrayImpl;
class hkDataClassImpl;
class hkDataClassDict;
class hkDataWorldDict;

// hkCachedHashMap.h, hkStringMap.h (declarations; the shared map names the out-of-line members)
template <typename MapOps, typename MapAlloc>
class hkCachedHashMap
{
public:
    typedef class Dummy* Iterator;

    Iterator findKey(hkUlong key) const;
    hkBool isValid(Iterator i) const;
    void insert(hkUlong key, hkUlong val);
    hkUlong getWithDefault(hkUlong key, hkUlong def) const;
    hkResult remove(hkUlong key);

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
    MapOps m_ops;
};

struct hkStringMapOperations
{
};

template <typename StoredData, typename MapAlloc = hkContainerHeapAllocator>
class hkStringMap
{
public:
    void insert(const char* key, StoredData val) { m_map.insert(hkUlong(key), hkUlong(val)); }
    hkResult remove(const char* key) { return m_map.remove(hkUlong(key)); }
    StoredData getWithDefault(const char* key, StoredData def) const { return (StoredData)m_map.getWithDefault(hkUlong(key), hkUlong(def)); }

private:
    hkCachedHashMap<hkStringMapOperations, MapAlloc> m_map;
};

// hkSerializeMultiMap.h
template <typename KeyType, typename ItemType, typename IndexMapType = hkPointerMap<KeyType, int> >
class hkSerializeMultiMap
{
public:
    struct Value
    {
        ItemType value;
        int next;
    };

    int getFirstIndex(KeyType k) const;
    const ItemType& getValue(int i) const { return m_valueChain[i].value; }
    int getNextIndex(int i) const { return m_valueChain[i].next; }
    hkBool32 insert(KeyType k, const ItemType& v);

    hkArray<Value> m_valueChain;
    IndexMapType m_indexMap;
    int m_freeChainStart;
};

// hkTypeManager.h
class hkTypeManager : public hkReferencedObject
{
public:
    enum SubType
    {
        SUB_TYPE_INVALID,
        SUB_TYPE_VOID,
        SUB_TYPE_BYTE,
        SUB_TYPE_REAL,
        SUB_TYPE_INT,
        SUB_TYPE_CSTRING,
        SUB_TYPE_CLASS,
        SUB_TYPE_POINTER,
        SUB_TYPE_ARRAY,
        SUB_TYPE_TUPLE,
        SUB_TYPE_COUNT_OF
    };

    struct Type
    {
        hkBool isClass() const { return m_subType == SUB_TYPE_CLASS; }
        hkBool isTuple() const { return m_subType == SUB_TYPE_TUPLE; }
        hkBool isArray() const { return m_subType == SUB_TYPE_ARRAY; }
        hkBool isPointer() const { return m_subType == SUB_TYPE_POINTER; }
        hkBool isReal() const { return m_subType == SUB_TYPE_REAL; }
        Type* getParent() const { return m_parent; }
        int getTupleSize() const;
        SubType getSubType() const { return m_subType; }

        SubType m_subType;
        Type* m_parent;
        union
        {
            const char* m_name;
            int m_size;
        } m_extra;
    };
};

// hkDataObjectDeclarations.h
struct _hkDataObject_MemberHandle;
typedef const _hkDataObject_MemberHandle* hkDataObject_MemberHandle;
typedef hkTypeManager::Type* hkDataObject_Type;

class hkDataObject_Value;

class hkDataObject
{
public:
    typedef hkDataObject_Value Value;
    typedef hkDataObject_Type Type;
    typedef hkDataObject_MemberHandle MemberHandle;
};

// hkDataObjectImpl.h
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();
    void addReference() const { ++m_count; }

    mutable hkUint16 m_memSize;
    mutable hkInt16 m_externalCount;
    mutable hkInt32 m_count;
};

class hkDataClassImpl : public hkDataRefCounted
{
public:
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    typedef hkDataObject_MemberHandle MemberHandle;
};

class hkDataWorld : public hkReferencedObject
{
};

class hkDataWorldDict : public hkDataWorld
{
public:
    class ObjectTracker;

    ObjectTracker* m_tracker;
    hkMemoryAllocator* m_allocator;
};

namespace
{
    struct InternedString
    {
        InternedString() : m_cachedString(0) {}
        explicit InternedString(const char* s) : m_cachedString(s) {}
        inline hkBool32 operator==(const InternedString& o) const { return m_cachedString == o.m_cachedString; }
        inline const char* getString() const { return m_cachedString; }
        const char* m_cachedString;
    };

    class InternedStringRefCounted : public hkReferencedObject
    {
    public:
        const char* m_cachedString;
    };

    struct InternedStringHandle
    {
        hkRefPtr<InternedStringRefCounted> m_cached;
    };

    union Union
    {
        hkInt64 i;
        void* p;
        hkReal r;
        char* s;
        hkDataObjectImpl* o;
        hkDataArrayImpl* a;

        void clear(hkDataObject::Type typeIn, hkBool32 destroyStructs = false);
    };
}

// `anonymous namespace'::Union::clearArray (Union::clear's one-element call). Its name in the shared map carries the
// game's anonymous-namespace hash, which no compile of ours reproduces: called through its placeholder, declared with
// external linkage and not defined.
void Union_clearArray(hkTypeManager::Type* typeIn, Union* u, int n, hkBool32 destroyStructs);

inline void Union::clear(hkDataObject::Type typeIn, hkBool32 destroyStructs)
{
    Union_clearArray(typeIn, this, 1, destroyStructs);
}

class hkDataArrayImpl : public hkDataRefCounted
{
public:
    typedef hkDataObject_Type Type;

    virtual Type getType() const = 0;
    virtual void clear() = 0;
    virtual void reserve(int n) = 0;
    virtual void setSize(int size) = 0;
};

class hkDataClassDict : public hkDataClassImpl
{
public:
    struct MemberInfo
    {
        InternedString m_name;
        Union m_default;
        hkDataObject::Type m_type;
        const void* m_valuePtr;
    };

    struct Enum;

    hkDataWorldDict* m_world;
    InternedStringHandle m_name;
    int m_version;
    hkRefPtr<hkDataClassDict> m_parent;
    hkArrayBase<Enum*> m_enums;
    hkArrayBase<MemberInfo> m_memberInfo;
    hkArrayBase<MemberInfo> m_hiddenMemberInfo;

    inline InternedString intern(const char* in) const;

    const MemberInfo* getMemberInfoByName(InternedString name) const
    {
        const hkDataClassDict* cur = this;
        while (cur)
        {
            for (int i = 0; i < cur->m_memberInfo.getSize(); ++i)
            {
                if (cur->m_memberInfo[i].m_name == name)
                {
                    return cur->m_memberInfo.begin() + i;
                }
            }
            cur = cur->m_parent;
        }
        return 0;
    }

    virtual int getDeclaredMemberIndexByName(const char* nameIn) const;
};

class hkDataWorldDict::ObjectTracker
{
public:
    typedef hkSerializeMultiMap<hkDataClassDict*, hkDataObjectDict*> ObjectsFromClassMap;
    typedef hkSerializeMultiMap<hkDataClassDict*, hkDataClassDict*> DerivedClassFromParentMap;

    inline hkDataClassDict* findTrackedClass(const char* name) const
    {
        return name ? m_classes.getWithDefault(name, 0) : 0;
    }
    void retrackRenamedClass(const char* oldName, const char* newName);
    inline InternedString intern(const char*);
    void getTrackedStructArrays(hkDataClassDict* c, hkBool32 baseClass, hkArray<hkDataArrayImpl*>::Temp& arraysOut);

private:
    inline void replaceClassNameInInternHandle(const char* oldName, const char* newName);

    hkMemoryAllocator* m_allocator;
    hkStringMap<hkDataClassDict*> m_classes;
    DerivedClassFromParentMap m_derivedFromParent;
    hkDataObjectDict* m_topLevelObject;
    ObjectsFromClassMap m_objectsFromClass;
    hkStringMap<char*> m_interns;
    hkStringMap<InternedStringRefCounted*> m_internedClassNames;

    typedef hkPointerMap<hkDataArrayImpl*, int> ArrayMap;
    typedef hkPointerMap<hkDataClassDict*, ArrayMap*> ClassToArraysMap;

    ClassToArraysMap m_arraysFromClass;
};

// hkString::strDup (the shared map has no name at this address).
char* hkString_strDup_char(const char* s);

inline InternedString hkDataWorldDict::ObjectTracker::intern(const char* sin)
{
    if (sin != 0)
    {
        char* s = m_interns.getWithDefault(sin, 0);
        if (s == 0)
        {
            s = hkString_strDup_char(sin);
            m_interns.insert(s, s);
        }
        return InternedString(s);
    }
    else
    {
        return InternedString();
    }
}

inline InternedString hkDataClassDict::intern(const char* in) const
{
    return m_world->m_tracker->intern(in);
}

inline void hkDataWorldDict::ObjectTracker::replaceClassNameInInternHandle(const char* oldName, const char* newName)
{
    if (oldName != newName)
    {
        InternedStringRefCounted* interned = m_internedClassNames.getWithDefault(oldName, 0);
        m_internedClassNames.remove(oldName);
        interned->m_cachedString = newName;
        m_internedClassNames.insert(newName, interned);
    }
}

// hkSerializeMultiMap<hkDataClassDict*, hkDataClassDict*>::getFirstIndex (the shared map has no name at this address).
int hkSerializeMultiMap_getFirstIndex_hkDataObjectDict(const hkDataWorldDict::ObjectTracker::DerivedClassFromParentMap* map, hkDataClassDict* k);

void hkDataWorldDict::ObjectTracker::getTrackedStructArrays(hkDataClassDict* c, hkBool32 baseClass, hkArray<hkDataArrayImpl*>::Temp& arraysOut)
{
    {
        ArrayMap* map = m_arraysFromClass.getWithDefault(c, 0);
        if (map && map->getSize() > 0)
        {
            hkDataArrayImpl** dst = arraysOut.expandBy(map->getSize());
            ArrayMap::Iterator iter = map->getIterator();
            for (; map->isValid(iter); iter = map->getNext(iter))
            {
                *dst++ = map->getKey(iter);
            }
        }
    }

    if (baseClass)
    {
        for (int i = hkSerializeMultiMap_getFirstIndex_hkDataObjectDict(&m_derivedFromParent, c); i != -1; i = m_derivedFromParent.getNextIndex(i))
        {
            getTrackedStructArrays(m_derivedFromParent.getValue(i), baseClass, arraysOut);
        }
    }
}
}   // namespace ns_hkDataWorldDict_ObjectTracker_getTrackedStructArrays

// @f4 0x1417d4b90
namespace ns_BasicArrayImplementation_unsigned_char_getType {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* BasicArrayImplementation_unsigned_char_getType(UnkObject* self) {
    return self->unk28;
}
}   // namespace ns_BasicArrayImplementation_unsigned_char_getType

// @f4 0x1417d4ba0
namespace ns_BasicArrayImplementation_float_getType {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* BasicArrayImplementation_float_getType(UnkObject* self) {
    return self->unk28;
}
}   // namespace ns_BasicArrayImplementation_float_getType

// @f4 0x1417d4bb0
namespace ns_BasicArrayImplementation_char_getType {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* BasicArrayImplementation_char_getType(UnkObject* self) {
    return self->unk28;
}
}   // namespace ns_BasicArrayImplementation_char_getType

// @f4 0x1417d4bc0
namespace ns_BasicArrayImplementation_hkDataArrayImpl_getType {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* BasicArrayImplementation_hkDataArrayImpl_getType(UnkObject* self) {
    return self->unk28;
}
}   // namespace ns_BasicArrayImplementation_hkDataArrayImpl_getType

// @f4 0x1417d4bd0
namespace ns_BasicArrayImplementation_hkDataObjectImpl_getType {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* BasicArrayImplementation_hkDataObjectImpl_getType(UnkObject* self) {
    return self->unk28;
}
}   // namespace ns_BasicArrayImplementation_hkDataObjectImpl_getType

// @f4 0x1417d4be0
namespace ns_ArrayOfTuplesImplementation_getType {
void* hkTypeManager_makeTuple(void* target, void* source, int value);

class Source {
public:
    virtual void Slot00();
    virtual void* Slot01();
};

class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void* Slot12();
};

struct View {
    void* unk00;                 // 00
    void* unk08;                 // 08
    Target* target;    // 10
    Source* source;    // 18
    int value;                   // 20
};

// src: reasoned; hkTypeManager_makeTuple on the target slot 12 result with the source slot 1 result and the +0x20 value. Name unknown.
void* ArrayOfTuplesImplementation_getType(const View* view)
{
    void* source = view->source->Slot01();
    return hkTypeManager_makeTuple(view->target->Slot12(), source, view->value);
}
}   // namespace ns_ArrayOfTuplesImplementation_getType

// @f4 0x1417d4c20
namespace ns_RealArrayView_getType {
// src: reasoned; the record slot 12 returns keeps its value at +0x30
struct Record {
    char unk00[0x30];
    void* value;  // 30
};

class Source {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual Record* Slot12();
};

struct View {
    void* unk00;               // 00
    void* unk08;               // 08
    Source* source;  // 10
};

// src: reasoned; the +0x30 value of the record the source slot 12 returns. Name unknown.
void* RealArrayView_getType(const View* view)
{
    return view->source->Slot12()->value;
}
}   // namespace ns_RealArrayView_getType

// @f4 0x1417d4c40
namespace ns_StructArrayImplementation_getType {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* StructArrayImplementation_getType(UnkObject* self) {
    return self->unk28;
}
}   // namespace ns_StructArrayImplementation_getType

// @f4 0x1417d4c50
namespace ns_VariableIntArrayImplementation_getType {
struct Inner
{
    uint8_t unk00[0x58];
    void* value; // 0x58
};

struct Object
{
    void* VariableIntArrayImplementation_getType() const;

    uint8_t unk00[0x10];
    Inner* inner; // 0x10
};

// Returns the inner object's value.
void* Object::VariableIntArrayImplementation_getType() const
{
    return inner->value;
}
}   // namespace ns_VariableIntArrayImplementation_getType

// @f4 0x1417d4c60
namespace ns_VecArrayImplementation_getType {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* VecArrayImplementation_getType(UnkObject* self) {
    return self->unk28;
}
}   // namespace ns_VecArrayImplementation_getType

// @f4 0x1417d4c70
namespace ns_ArrayOfTuplesImplementation_View_getType {
// src: RTTI (ArrayOfTuplesImplementation::View, virtual function slot 1)

namespace ArrayOfTuplesImplementation {

// The tuple-array accessor held by a View.  Its second virtual slot returns
// the array object.  src: RTTI
class TupleArrayAccess {
public:
    virtual void* First() = 0;
    virtual void* GetArray() = 0;
};

// Header of a tuple array: the element store is kept at +8.  src: RTTI
struct TupleArray {
    char reserved[8];
    void* storage;
};

class View {
public:
    void* GetStorage();

private:
    char reserved[0x10];
    TupleArrayAccess* access;
};

void* View::GetStorage() {
    TupleArray* const array = static_cast<TupleArray*>(access->GetArray());
    return array->storage;
}

} // namespace ArrayOfTuplesImplementation
}   // namespace ns_ArrayOfTuplesImplementation_View_getType

// @f4 0x1417d4c90
namespace ns_hkDataWorldDict_getTypeManager {
// src: PC_PDB_2019 0x1417d4c90
class hkTypeManager;
class hkDataWorldDict {
public:
    virtual class hkTypeManager & getTypeManager();
};

class hkTypeManager & hkDataWorldDict::getTypeManager()
{
    return *reinterpret_cast<class hkTypeManager*>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x20);
}
}   // namespace ns_hkDataWorldDict_getTypeManager

// @f4 0x1417d4ca0
namespace ns_VariableIntArrayImplementation_getUnderlyingIntegerSize {
// src: reasoned layout: a flag at +0x18
struct View {
    char unk00[0x18];
    int wide;  // 18
};

// src: reasoned; 8 when the flag is set, else 4 (an element size). Name unknown.
int VariableIntArrayImplementation_getUnderlyingIntegerSize(const View* view)
{
    return view->wide == 0 ? 4 : 8;
}
}   // namespace ns_VariableIntArrayImplementation_getUnderlyingIntegerSize

// @f4 0x1417d4cc0
namespace ns_hkDataArrayImpl_getUnderlyingIntegerSize {
class hkDataArrayImpl
{
public:
    virtual int getUnderlyingIntegerSize() const;
};

// src: PC_PDB_2019 0x1417d4cc0
int hkDataArrayImpl::getUnderlyingIntegerSize() const
{
    return 0;
}
}   // namespace ns_hkDataArrayImpl_getUnderlyingIntegerSize

// @f4 0x1417d4cd0
namespace ns_hkPointerMap_hkDataClassDict_int_hkContainerHeapAllocator_getValue {
struct MapStorage
{
    uint8_t unknown000[0x8];
    int32_t value;
    uint8_t unknown00c[0x4];
};

struct PointerMap
{
    MapStorage* storage;
};

int32_t hkPointerMap_hkDataClassDict_int_hkContainerHeapAllocator_getValue(const PointerMap* object, int32_t index)
{
    return object->storage[index].value;
}
}   // namespace ns_hkPointerMap_hkDataClassDict_int_hkContainerHeapAllocator_getValue

// @f4 0x1417d4ce0
namespace ns_hkPointerMap_getValue {
struct Table
{
    void** entries;
};

void* hkPointerMap_getValue(Table* table, int index)
{
    return table->entries[index * 2 + 1];
}
}   // namespace ns_hkPointerMap_getValue

// @f4 0x1417d4cf0
namespace ns_hkSerializeMultiMap_getValue_hkDataObjectDict {
struct Table
{
    void* data;
};

void* hkSerializeMultiMap_getValue_hkDataObjectDict(Table* table, int32_t index)
{
    return (uint8_t*)table->data + (int64_t)index * 16;
}
}   // namespace ns_hkSerializeMultiMap_getValue_hkDataObjectDict

// @f4 0x1417d4d00
namespace ns_hkSerializeMultiMap_getValue_hkDataObjectDict_2 {
struct Table
{
    void* data;
};

void* hkSerializeMultiMap_getValue_hkDataObjectDict_2(Table* table, int32_t index)
{
    return (uint8_t*)table->data + (int64_t)index * 16;
}
}   // namespace ns_hkSerializeMultiMap_getValue_hkDataObjectDict_2

// @f4 0x1417d4d10
namespace ns_hkStringMap_char_hkContainerHeapAllocator_getValue {
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getValue();

void hkStringMap_char_hkContainerHeapAllocator_getValue(void)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getValue();
    return;
}
}   // namespace ns_hkStringMap_char_hkContainerHeapAllocator_getValue

// @f4 0x1417d4d20
namespace ns_hkStringMap_InternedStringRefCounted_hkContainerHeapAllocator_getValue {
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getValue();

void hkStringMap_InternedStringRefCounted_hkContainerHeapAllocator_getValue(void)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getValue();
    return;
}
}   // namespace ns_hkStringMap_InternedStringRefCounted_hkContainerHeapAllocator_getValue

// @f4 0x1417d4d30
namespace ns_hkStringMap_hkDataClassDict_hkContainerHeapAllocator_getValue {
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getValue();

void hkStringMap_hkDataClassDict_hkContainerHeapAllocator_getValue(void)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getValue();
    return;
}
}   // namespace ns_hkStringMap_hkDataClassDict_hkContainerHeapAllocator_getValue

// @f4 0x1417d4d40
namespace ns_hkDataClass_getVersion {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
};


void hkDataClass_getVersion(Object* apArg1)
{
    apArg1->m0->vf3();
}
}   // namespace ns_hkDataClass_getVersion

// @f4 0x1417d4d50
namespace ns_hkDataClassDict_getVersion {
// src: PC_PDB_2019 0x1417d4d50  virtual int hkDataClassDict::getVersion() const
struct hkDataClassDict_getVersion
{
    uint8_t pad0[0x20];   // 0x00
    int value;                // 0x20
    int get() const;
};

int hkDataClassDict_getVersion::get() const
{
    return value;
}
}   // namespace ns_hkDataClassDict_getVersion

// @f4 0x1417d4d60
namespace ns_hkPointerMap_hkDataClassDict_int_hkContainerHeapAllocator_getWithDefault {
void hkMapBase_getWithDefault_u_int64_u_int64(void* a, void* b, int64_t value);

// Forwards with the value widened.
void hkPointerMap_hkDataClassDict_int_hkContainerHeapAllocator_getWithDefault(void* a, void* b, int32_t value)
{
    hkMapBase_getWithDefault_u_int64_u_int64(a, b, value);
}
}   // namespace ns_hkPointerMap_hkDataClassDict_int_hkContainerHeapAllocator_getWithDefault

// @f4 0x1417d4d70
namespace ns_hkPointerMap_getWithDefault_hkDataObjectDict {
void hkMapBase_getWithDefault_u_int64_u_int64();

void hkPointerMap_getWithDefault_hkDataObjectDict(void)
{
    hkMapBase_getWithDefault_u_int64_u_int64();
    return;
}
}   // namespace ns_hkPointerMap_getWithDefault_hkDataObjectDict

// @f4 0x1417d4d80
namespace ns_hkStringMap_char_hkContainerHeapAllocator_getWithDefault {
void hkCachedHashMap_getWithDefault_hkStringMap();

void hkStringMap_char_hkContainerHeapAllocator_getWithDefault(void)
{
    hkCachedHashMap_getWithDefault_hkStringMap();
    return;
}
}   // namespace ns_hkStringMap_char_hkContainerHeapAllocator_getWithDefault

// @f4 0x1417d4d90
namespace ns_hkStringMap_getWithDefault {
void hkCachedHashMap_getWithDefault_hkStringMap();

void hkStringMap_getWithDefault(void)
{
    hkCachedHashMap_getWithDefault_hkStringMap();
    return;
}
}   // namespace ns_hkStringMap_getWithDefault

// @f4 0x1417d4da0
namespace ns_hkStringMap_hkDataClassDict_hkContainerHeapAllocator_getWithDefault {
// src: PC_PDB_2019 0x1417d4da0
class hkDataClassDict;
struct hkStringMapOperations;

template <typename Operations, typename Allocator>
class hkCachedHashMap
{
public:
    hkUlong getWithDefault(hkUlong key, hkUlong def) const;
};

template <typename Value, typename Allocator>
class hkStringMap
{
public:
    Value getWithDefault(const char* key, Value def) const;

private:
    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

// src: PC_PDB_2019 0x1417d4da0
template <>
hkDataClassDict* hkStringMap<hkDataClassDict*, hkContainerHeapAllocator>::getWithDefault(
    const char* key, hkDataClassDict* def) const
{
    return reinterpret_cast<hkDataClassDict*>(
        m_map.getWithDefault(reinterpret_cast<hkUlong>(key), reinterpret_cast<hkUlong>(def)));
}
}   // namespace ns_hkStringMap_hkDataClassDict_hkContainerHeapAllocator_getWithDefault

// @f4 0x1417d4db0
namespace ns_BasicArrayImplementation_unsigned_char_getWorld {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* BasicArrayImplementation_unsigned_char_getWorld(UnkObject* self) {
    return self->unk20;
}
}   // namespace ns_BasicArrayImplementation_unsigned_char_getWorld

// @f4 0x1417d4dc0
namespace ns_BasicArrayImplementation_float_getWorld {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* BasicArrayImplementation_float_getWorld(UnkObject* self) {
    return self->unk20;
}
}   // namespace ns_BasicArrayImplementation_float_getWorld

// @f4 0x1417d4dd0
namespace ns_BasicArrayImplementation_char_getWorld {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* BasicArrayImplementation_char_getWorld(UnkObject* self) {
    return self->unk20;
}
}   // namespace ns_BasicArrayImplementation_char_getWorld

// @f4 0x1417d4de0
namespace ns_BasicArrayImplementation_hkDataArrayImpl_getWorld {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* BasicArrayImplementation_hkDataArrayImpl_getWorld(UnkObject* self) {
    return self->unk20;
}
}   // namespace ns_BasicArrayImplementation_hkDataArrayImpl_getWorld

// @f4 0x1417d4df0
namespace ns_BasicArrayImplementation_hkDataObjectImpl_getWorld {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* BasicArrayImplementation_hkDataObjectImpl_getWorld(UnkObject* self) {
    return self->unk20;
}
}   // namespace ns_BasicArrayImplementation_hkDataObjectImpl_getWorld

// @f4 0x1417d4e00
namespace ns_ArrayOfTuplesImplementation_getWorld {
struct StructArrayStorage;

struct StructArrayObject {
    const void* dispatch;
    uint64_t arrayType;
    const StructArrayStorage* storage;

    const StructArrayStorage* ArrayOfTuplesImplementation_getWorld() const;
};

const StructArrayStorage* StructArrayObject::ArrayOfTuplesImplementation_getWorld() const
{
    return storage;
}
}   // namespace ns_ArrayOfTuplesImplementation_getWorld

// @f4 0x1417d4e10
namespace ns_RealArrayView_getWorld {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* RealArrayView_getWorld(UnkObject* self) {
    return self->unk10;
}
}   // namespace ns_RealArrayView_getWorld

// @f4 0x1417d4e20
namespace ns_StructArrayImplementation_getWorld {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
};

void* StructArrayImplementation_getWorld(UnkObject* self) {
    return self->unk38;
}
}   // namespace ns_StructArrayImplementation_getWorld

// @f4 0x1417d4e30
namespace ns_VariableIntArrayImplementation_getWorld {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* VariableIntArrayImplementation_getWorld(UnkObject* self) {
    return self->unk10;
}
}   // namespace ns_VariableIntArrayImplementation_getWorld

// @f4 0x1417d4e40
namespace ns_VecArrayImplementation_getWorld {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* VecArrayImplementation_getWorld(UnkObject* self) {
    return self->unk20;
}
}   // namespace ns_VecArrayImplementation_getWorld

// @f4 0x1417d4e50
namespace ns_ArrayOfTuplesImplementation_View_getWorld {
// ArrayOfTuplesImplementation_View_getWorld: calls virtual function 7 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();  // 38
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner* inner;  // 10

    void ArrayOfTuplesImplementation_View_getWorld();
};

void Object::ArrayOfTuplesImplementation_View_getWorld()
{
    inner->Unk07();
}
}   // namespace ns_ArrayOfTuplesImplementation_View_getWorld

// @f4 0x1417d4e60
namespace ns_hkDataClassDict_getWorld {
// hkDataClassDict_getWorld: returns the 64-bit value stored at offset 0x10 of its object.
struct Scaleform_ArrayDataBase_GetCapacity_GFx_ButtonDef_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t hkDataClassDict_getWorld(Scaleform_ArrayDataBase_GetCapacity_GFx_ButtonDef_Object *object)
{
    return object->unk10;
}
}   // namespace ns_hkDataClassDict_getWorld

// @f4 0x1417d4e70
namespace ns_hkStringMap_hkDataClassDict_hkContainerHeapAllocator_hasKey {
unsigned __int64 hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_findKey(unsigned __int64, unsigned __int64);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned __int64 hkStringMap_hkDataClassDict_hkContainerHeapAllocator_hasKey(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	unsigned __int64 r0 = hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_findKey(auiArg0, auiArg2);
	hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(auiArg0, auiArg1, r0);
	return auiArg1;
}
}   // namespace ns_hkStringMap_hkDataClassDict_hkContainerHeapAllocator_hasKey

// @f4 0x1417d4eb0
namespace ns_StructArrayImplementation_Object_hasMember {
struct _hkDataObject_MemberHandle;
struct hkDataObject_Handle;
struct hkDataClass_MemberInfo;
class hkDataObject_Value;
class hkDataClassImpl;
class hkDataArrayImpl;

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();

protected:
    hkUint16 m_externalCount;
    hkUint16 m_memSize;
    int m_count;
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    virtual hkDataObject_Handle getHandle() const = 0;
    virtual const hkDataClassImpl* getClass() const = 0;
    virtual hkDataObject_Value accessByName(const char* name) = 0;
    virtual unsigned hasMember(const char* name) const = 0;
    virtual int getMemberIterator() const = 0;
    virtual unsigned isValid(int iterator) const = 0;
    virtual int getNextMember(int iterator) const = 0;
    virtual const char* getMemberName(int iterator) const = 0;
    virtual const hkDataObject_Value getMemberValue(int iterator) const = 0;
    virtual hkDataArrayImpl* asArray(const _hkDataObject_MemberHandle* handle) = 0;
    virtual const char* asString(const _hkDataObject_MemberHandle* handle) = 0;
    virtual hkInt64 asInt(const _hkDataObject_MemberHandle* handle) = 0;
    virtual hkDataObjectImpl* asObject(const _hkDataObject_MemberHandle* handle) = 0;
    virtual const hkReal* asVec(const _hkDataObject_MemberHandle* handle, int size) = 0;
    virtual hkReal asReal(const _hkDataObject_MemberHandle* handle) = 0;
    virtual void assign(const _hkDataObject_MemberHandle* handle, hkInt64 value) = 0;
    virtual void assign(const _hkDataObject_MemberHandle* handle, int value) = 0;
    virtual void assign(const _hkDataObject_MemberHandle* handle, const hkReal* value, int size) = 0;
    virtual void assign(const _hkDataObject_MemberHandle* handle, hkHalf value) = 0;
    virtual void assign(const _hkDataObject_MemberHandle* handle, hkReal value) = 0;
    virtual void assign(const _hkDataObject_MemberHandle* handle, const char* value) = 0;
    virtual void assign(const _hkDataObject_MemberHandle* handle, hkDataArrayImpl* value) = 0;
    virtual void assign(const _hkDataObject_MemberHandle* handle, hkDataObjectImpl* value) = 0;
    virtual void assign(const _hkDataObject_MemberHandle* handle, const hkDataObject_Value& value) = 0;
    virtual void getMemberInfo(const _hkDataObject_MemberHandle* handle, hkDataClass_MemberInfo& info) = 0;
    virtual unsigned isSet(const _hkDataObject_MemberHandle* handle) = 0;
    virtual unsigned createdDuringPatching() const = 0;
    virtual void destroy() = 0;
    virtual void destroyMember(const char* name) = 0;
    virtual void getAllMemberHandles(hkArrayBase<const _hkDataObject_MemberHandle*>& handles) const = 0;
};

namespace
{
struct InternedString
{
    const char* m_string;
};
}

class hkDataArrayImpl : public hkDataRefCounted
{};

struct StructArrayImplementation : hkDataArrayImpl
{
    struct Object : hkDataObjectImpl
    {
        virtual unsigned hasMember(const char* name) const;
        virtual InternedString internString(const char* name) const;

        StructArrayImplementation* m_array;
    };

    struct Member
    {
        InternedString m_name;
        hkDataArrayImpl* m_values;
    };

    hkArrayBase<Member> m_members;
};

// src: PC_PDB_2019 0x1417d4eb0
unsigned StructArrayImplementation::Object::hasMember(const char* name) const
{
    const InternedString key = internString(name);
    for (int i = 0; i < m_array->m_members.getSize(); ++i)
    {
        if (key.m_string == m_array->m_members[i].m_name.m_string)
            return 1;
    }
    return 0;
}
}   // namespace ns_StructArrayImplementation_Object_hasMember

// @f4 0x1417d4f10
namespace ns_hkDataObjectDict_hasMember_char {
struct Inner
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

struct Middle
{
    uint64_t unk00;
    uint64_t unk08;
    Inner* unk10;
};

struct Outer
{
    uint64_t unk00;
    uint64_t unk08;
    Middle* unk10;
};

struct Container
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
};

void* hkCachedHashMap_getWithDefault_hkStringMap(Container* container, void* key, void* unused);
void* hkString_strDup_char(void* key);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(Container* container, void* key, void* value);
void hkDataObjectDict_hasMember_InternedString(Outer* outer, void* value);

void hkDataObjectDict_hasMember_char(Outer* outer, void* key)
{
    Middle* middle = outer->unk10;
    Inner* inner = middle->unk10;
    Container* container = (Container*)inner->unk10;

    void* value;
    if (key != 0)
    {
        value = hkCachedHashMap_getWithDefault_hkStringMap((Container*)((uint8_t*)container + 0x78), key, 0);
        if (value == 0)
        {
            void* created = hkString_strDup_char(key);
            value = created;
            hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert((Container*)((uint8_t*)container + 0x78), created, created);
        }
    }
    else
    {
        value = 0;
    }

    hkDataObjectDict_hasMember_InternedString(outer, value);
}
}   // namespace ns_hkDataObjectDict_hasMember_char

// @f4 0x1417d4ff0
namespace ns_hkSerializeMultiMap_insert_hkDataClassDict_hkDataClassDict {
struct hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// Open-addressing pointer map: key -> chain head index.
struct IndexMap {
    void* elem;
    int numElems;
    int hashMod;

    uint64_t hkMapBase_getWithDefault_u_int64_u_int64(uint64_t key, uint64_t defaultValue) const;
    int hkMapBase_insert_hkMemoryAllocator_u_int64_u_int64(hkMemoryAllocator* allocator, uint64_t key, uint64_t value);
};

// One value in a key's chain; next is the index of the following value or -1.
struct ChainValue {
    uint64_t value;
    int next;
};

// A multi-map: each key owns a linked chain of values stored in one array.
struct MultiMap {
    ChainValue* valueChain;
    int size;
    int capacityAndFlags;
    IndexMap indexMap;
    int freeChainStart;

    int hkSerializeMultiMap_getFreeIndex_hkDataObjectDict();
    int hkSerializeMultiMap_insert_hkDataClassDict_hkDataClassDict(uint64_t key, const uint64_t& value);
};

// Adds value to the front of key's chain.
int MultiMap::hkSerializeMultiMap_insert_hkDataClassDict_hkDataClassDict(uint64_t key, const uint64_t& value)
{
    int next = static_cast<int>(indexMap.hkMapBase_getWithDefault_u_int64_u_int64(key, static_cast<uint64_t>(-1)));
    int index = hkSerializeMultiMap_getFreeIndex_hkDataObjectDict();
    ChainValue& entry = valueChain[index];
    entry.value = value;
    entry.next = next;
    return indexMap.hkMapBase_insert_hkMemoryAllocator_u_int64_u_int64(&hkContainerHeapAllocator_s_alloc, key, index);
}
}   // namespace ns_hkSerializeMultiMap_insert_hkDataClassDict_hkDataClassDict

// @f4 0x1417d6000
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_StructArrayImplementation_removeMember {
// StructArrayImplementation_removeMember: 156 bytes.
// Real name (PC_PDB_2019): StructArrayImplementation::removeMember
// Declaration: void StructArrayImplementation::removeMember(`anonymous namespace'::InternedString s)
// Original source file: Havok/Common/Serialize/Data/Dict/hkDataObjectDict.cpp
// Tag it: // src: PC_PDB_2019 0x1417d6000   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x1417d6000` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`


#define HK_FORCE_INLINE __forceinline

// src: Havok (hkMemUtil::memCpy<ELEMENT_SIZE>: copies whole aligned words, front to back)
namespace hkMemUtil {
template <int ELEMENT_SIZE, class T>
HK_FORCE_INLINE void memCpy(void* dst, const void* src, int nbytes)
{
    T* dstTyped = static_cast<T*>(dst);
    const T* srcTyped = static_cast<const T*>(src);
    for (int i = 0, j = 0; i < nbytes; i += ELEMENT_SIZE, j++)
    {
        dstTyped[j] = srcTyped[j];
    }
}
}

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }

    HK_FORCE_INLINE void removeAtAndCopy(int index)
    {
        m_size--;
        hkMemUtil::memCpy<8, unsigned __int64>(m_data + index, m_data + index + 1, (m_size - index) * sizeof(T));
    }

    T* m_data;                  // 00
    int m_size;                 // 08
    int m_capacityAndFlags;     // 0c
};

// src: Havok (hkDataRefCounted: reference counted, deleted through its virtual destructor)
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();

    void removeReference() const
    {
        if (--m_count == 0)
        {
            delete this;
        }
    }

    int m_externalCount;        // 08
    mutable int m_count;        // 0c
};

class hkDataArrayImpl : public hkDataRefCounted
{
};

namespace {
// src: PC_PDB_2019 (`anonymous namespace'::InternedString: a pooled name, equal when the pointers are)
struct InternedString
{
    bool operator==(const InternedString& other) const { return m_string == other.m_string; }

    const char* m_string;
};
}

// src: PC_PDB_2019 0x1417d6000
struct StructArrayImplementation : public hkDataArrayImpl
{
    struct MemberData
    {
        InternedString m_name;              // 00
        hkDataArrayImpl* m_values;          // 08
    };

    void removeMember(InternedString s);

    hkArrayBase<MemberData> m_memberData;   // 10
};

void StructArrayImplementation::removeMember(InternedString s)
{
    for (int i = 0; i < m_memberData.getSize(); ++i)
    {
        MemberData& member = m_memberData[i];
        if (member.m_name == s)
        {
            member.m_values->removeReference();
            m_memberData.removeAtAndCopy(i);
            return;
        }
    }
}
}   // namespace ns_StructArrayImplementation_removeMember
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x1417d60a0
namespace ns_hkDataClassDict_removeMember {
namespace {
typedef const char* InternedStringHandle;
struct InternedString { InternedStringHandle m_handle; };
}

class hkDataWorldDict;
class hkDataClassImpl {
public:
    virtual ~hkDataClassImpl();
    void removeReference() const;
    void addReference() const;
private:
    int m_externalCount;
    int m_count;
};

class hkDataClassDict : public hkDataClassImpl {
    struct Enum;
    struct MemberInfo {
        InternedStringHandle m_name;
        const hkDataClassDict* m_owner;
        const void* m_type;
        const void* m_valuePtr;
    };
    hkDataWorldDict* m_world;
    InternedStringHandle m_name;
    int m_version;
    hkRefPtr<hkDataClassDict> m_parent;
    hkArrayBase<Enum*> m_enums;
    hkArrayBase<MemberInfo> m_memberInfo;
    hkArrayBase<MemberInfo> m_hiddenMemberInfo;

    // Q14: Pass the array to the reverse lookup so its size is reused for removal.
    static int findDeclaredMemberIndex(const hkArrayBase<MemberInfo>& members, InternedString name) {
        for (int i = members.getSize() - 1; i >= 0; --i) {
            if (members[i].m_name == name.m_handle)
                return i;
        }
        return -1;
    }

    const MemberInfo* findMember(InternedString name) const {
        const hkDataClassDict* cls = this;
        do {
            for (int i = 0; i < cls->m_memberInfo.getSize(); ++i) {
                if (cls->m_memberInfo[i].m_name == name.m_handle)
                    return &cls->m_memberInfo[i];
            }
            cls = cls->m_parent;
        } while (cls);
        return 0;
    }
public:
    hkResult removeMember(InternedString name);
};

// src: PC_PDB_2019 0x1417d60a0
hkResult hkDataClassDict::removeMember(InternedString name)
{
    const int index = findDeclaredMemberIndex(m_memberInfo, name);
    m_memberInfo.removeAtAndCopy(index);
    return findMember(name) ? HK_FAILURE : HK_SUCCESS;
}
}   // namespace ns_hkDataClassDict_removeMember

// @f4 0x1417d6380
namespace ns_hkDataWorldDict_ObjectTracker_replaceClassNameInInternHandle {
struct Object;
struct Local10;
struct Result0;

struct Member90_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x90];
	Member90_Object k90;
};

struct Local10
{
	char pad00[0x8];
};

struct Result0
{
	char pad00[0x10];
	unsigned __int64 u10;
};

Result0* hkCachedHashMap_getWithDefault_hkStringMap(void*, unsigned __int64, unsigned int);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_remove_u_int64(void*, void*, unsigned __int64);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(void*, unsigned __int64, Result0*);

void hkDataWorldDict_ObjectTracker_replaceClassNameInInternHandle(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Local10 kLocal10;
	if (auiArg1 != auiArg2)
	{
	Result0* r0 = hkCachedHashMap_getWithDefault_hkStringMap(&apThis->k90, auiArg1, 0);
	hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_remove_u_int64(&apThis->k90, &kLocal10, auiArg1);
	r0->u10 = auiArg2;
	hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(&apThis->k90, auiArg2, r0);
	}
}
}   // namespace ns_hkDataWorldDict_ObjectTracker_replaceClassNameInInternHandle

// @f4 0x1417d63f0
namespace ns_BasicArrayImplementation_unsigned_char_reserve {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h, Common/Base/Types/hkBaseTypes.h

class hkMemoryAllocator;

enum hkResultEnum
{
    HK_SUCCESS = 0,
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) { m_enum = b; }

    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    // src: PC_PDB_2019 0x1414d7140
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int reqElem, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    hkResult _reserve(hkMemoryAllocator& alloc, int n);

    uint8_t unknown000[0xc];
    int m_capacityAndFlags;
};

template <typename T>
hkResult hkArrayBase<T>::_reserve(hkMemoryAllocator& alloc, int n)
{
    const int capacity = getCapacity();
    if (capacity < n)
    {
        int cap2 = 2 * capacity;
        int newSize = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
    }

    return HK_SUCCESS;
}

struct Entry
{
    uint8_t unknown000[0x18];
    hkMemoryAllocator* unknown018;
};

// src: PDB 1.10.155 (member layout: the array's element type)
struct Object
{
    uint8_t unknown000[0x10];
    hkArrayBase<unsigned char> unknown010;
    Entry* unknown020;
};

void BasicArrayImplementation_unsigned_char_reserve(Object* object, int value)
{
    object->unknown010._reserve(*object->unknown020->unknown018, value);
}
}   // namespace ns_BasicArrayImplementation_unsigned_char_reserve

// @f4 0x1417d6430
namespace ns_BasicArrayImplementation_float_reserve {
struct hkArray
{
    float* data;                // 0x00
    int size;                   // 0x08
    int capacityAndFlags;       // 0x0c
};

struct Impl_Inner
{
    char pad[0x18];
    void* allocator;            // 0x18
};

void hkArrayUtil_reserve(int* result, void* allocator, hkArray* array, int newCapacity, int elemSize);

class BasicArrayImplementation
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Reserve(int n);

    char pad08[0x10 - 0x8];
    hkArray array;    // 0x10
    Impl_Inner* owner;   // 0x20
};

void BasicArrayImplementation::Reserve(int n)
{
    hkArray* arr = &array;
    int cap = arr->capacityAndFlags & 0x3fffffff;
    if (cap < n)
    {
        int result;
        int doubled = cap * 2;
        int newCap = n < doubled ? doubled : n;
        hkArrayUtil_reserve(&result, owner->allocator, arr, newCap, 4);
    }
}
}   // namespace ns_BasicArrayImplementation_float_reserve

// @f4 0x1417d6470
namespace ns_BasicArrayImplementation_char_reserve {
struct hkMemoryAllocator;
void hkArrayUtil_reserve(void* result, hkMemoryAllocator* allocator, void* array, int32_t capacity, int32_t elementSize);

struct hkMemoryRouter {
    uint8_t unk00[0x18];
    hkMemoryAllocator* heap;
};

template <class T>
struct hkArray {
    __forceinline void reserve(hkMemoryAllocator* allocator, int32_t count) {
        int32_t capacity = capacityAndFlags & 0x3fffffff;
        if (capacity < count) {
            int32_t doubled = capacity * 2;
            int32_t result;
            hkArrayUtil_reserve(&result, allocator, this, count < doubled ? doubled : count, sizeof(T));
        }
    }

    T* data;
    int32_t size;
    int32_t capacityAndFlags;
};

struct Container {
    void BasicArrayImplementation_char_reserve(int32_t count);

    uint8_t unk00[0x10];
    hkArray<void*> items;
    hkMemoryRouter* router;
};

// Makes room for count items.
void Container::BasicArrayImplementation_char_reserve(int32_t count) {
    items.reserve(router->heap, count);
}
}   // namespace ns_BasicArrayImplementation_char_reserve

// @f4 0x1417d64b0
namespace ns_BasicArrayImplementation_hkDataArrayImpl_reserve {
class hkMemoryAllocator;

struct hkResult
{
	hkResult() {}

	int m_enum;
};

struct hkArrayUtil
{
	static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int elemSize);
};

template <class T>
class hkArray
{
public:
	int getCapacity() const { return m_capacityAndFlags & 0x3FFFFFFF; }

	void reserve(hkMemoryAllocator& alloc, int n)
	{
		const int capacity = getCapacity();
		if (capacity < n)
		{
			int doubled = capacity * 2;
			int newCapacity = n < doubled ? doubled : n;
			hkArrayUtil::_reserve(alloc, this, newCapacity, sizeof(T));
		}
	}

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

class hkDataWorldDict
{
public:
	hkMemoryAllocator& getAllocator() const { return *m_allocator; }

	const void* const* vtable;
	uint32_t m_memSizeAndFlags;
	uint32_t m_referenceCount;
	void* m_unk10;
	hkMemoryAllocator* m_allocator;
};

class hkDataArrayImpl
{
public:
	virtual ~hkDataArrayImpl();
	virtual void V01();
	virtual void V02();
	virtual void reserve(int n);

	uint32_t m_memSizeAndFlags;
	uint32_t m_referenceCount;
};

template <class T>
class BasicArrayImplementation : public hkDataArrayImpl
{
public:
	virtual void reserve(int n);

	hkArray<T> m_data;
	hkDataWorldDict* m_world;
};

// src: PC_PDB_2019 0x1417d64b0
template <>
void BasicArrayImplementation<hkDataArrayImpl*>::reserve(int n)
{
	m_data.reserve(m_world->getAllocator(), n);
}
}   // namespace ns_BasicArrayImplementation_hkDataArrayImpl_reserve

// @f4 0x1417d64f0
namespace ns_BasicArrayImplementation_hkDataObjectImpl_reserve {
struct hkArray
{
    void* data;                 // 0x00
    int size;                   // 0x08
    int capacityAndFlags;       // 0x0c
};

struct Impl_Inner
{
    char pad[0x18];
    void* allocator;            // 0x18
};

void hkArrayUtil_reserve(int* result, void* allocator, hkArray* array, int newCapacity, int elemSize);

class BasicArrayImplementation
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Reserve(int n);

    char pad08[0x10 - 0x8];
    hkArray array;    // 0x10
    Impl_Inner* owner;   // 0x20
};

void BasicArrayImplementation::Reserve(int n)
{
    hkArray* arr = &array;
    int cap = arr->capacityAndFlags & 0x3fffffff;
    if (cap < n)
    {
        int result;
        int doubled = cap * 2;
        int newCap = n < doubled ? doubled : n;
        hkArrayUtil_reserve(&result, owner->allocator, arr, newCap, 8);
    }
}
}   // namespace ns_BasicArrayImplementation_hkDataObjectImpl_reserve

// @f4 0x1417d6530
namespace ns_hkArray_hkDataClassImpl_hkContainerTempAllocator_reserve {
extern "C" extern const void* hkContainerTempAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArray_hkDataClassImpl_hkContainerTempAllocator_reserve(hkArray32* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, hkContainerTempAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArray_hkDataClassImpl_hkContainerTempAllocator_reserve

// @f4 0x1417d6590
namespace ns_hkArray_hkDataClass_Cinfo_Member_hkContainerHeapAllocator_reserve {
struct ArrayAllocator;
extern ArrayAllocator hkContainerHeapAllocator_s_alloc;

struct ArrayResult
{
    enum Status { Success, Failure };
    Status status;
};

struct ArrayRecord
{
    uintptr_t key;
    void* value;
    void* context;
};

struct RecordArray
{
    ArrayRecord* entries;
    int32_t size;
    int32_t capacityAndFlags;
};

void hkArrayUtil_reserve(ArrayResult* result, ArrayAllocator* allocator, RecordArray* array,
                   int32_t capacity, int32_t elementSize);

ArrayResult* hkArray_hkDataClass_Cinfo_Member_hkContainerHeapAllocator_reserve(RecordArray* array, ArrayResult* result, int32_t requestedCapacity)
{
    const int32_t capacity = array->capacityAndFlags & 0x3fffffff;
    if (capacity < requestedCapacity)
    {
        const int32_t doubledCapacity = capacity * 2;
        hkArrayUtil_reserve(result, &hkContainerHeapAllocator_s_alloc, array,
                       requestedCapacity < doubledCapacity ? doubledCapacity : requestedCapacity,
                       sizeof(ArrayRecord));
    }
    else
    {
        result->status = ArrayResult::Success;
    }
    return result;
}
}   // namespace ns_hkArray_hkDataClass_Cinfo_Member_hkContainerHeapAllocator_reserve

// @f4 0x1417d65f0
namespace ns_ArrayOfTuplesImplementation_reserve {
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void* Slot03(int offset);
};

struct View {
    char unk00[0x18];
    Target* target;  // 18
    int stride;                // 20
};

// src: reasoned; slot 3 of the target with the index scaled by the stride. Name unknown.
void* ArrayOfTuplesImplementation_reserve(const View* view, int index)
{
    return view->target->Slot03(view->stride * index);
}
}   // namespace ns_ArrayOfTuplesImplementation_reserve

// @f4 0x1417d6610
namespace ns_RealArrayView_reserve {
class RealArrayView;

void RealArrayView_reserve(RealArrayView*)
{
}
}   // namespace ns_RealArrayView_reserve

// @f4 0x1417d6620
namespace ns_StructArrayImplementation_reserve {
struct Handler {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18(uint32_t arg);
};

struct HandlerEntry {
    uint64_t unk00;
    Handler* handler;
};

struct HandlerList {
    uint64_t unk00;
    uint64_t unk08;
    HandlerEntry* entries;
    uint32_t unk18;
};

void StructArrayImplementation_reserve(HandlerList* list, uint32_t arg)
{
    for (int32_t i = 0; i < (int32_t)list->unk18; ++i) {
        list->entries[i].handler->unk18(arg);
    }
}
}   // namespace ns_StructArrayImplementation_reserve

// @f4 0x1417d6680
namespace ns_VariableIntArrayImplementation_reserve {
class hkDataWorldDict {
public:
    hkMemoryAllocator& getAllocator() const
    {
        return **reinterpret_cast<hkMemoryAllocator* const*>(reinterpret_cast<const char*>(this) + 0x18);
    }
};

class hkDataArrayImpl : public hkReferencedObject {};

struct VariableIntArrayImplementation : public hkDataArrayImpl {
    virtual void reserve(int n);

    hkDataWorldDict* m_world;
    int m_arrayType;
    hkArrayBase<int> m_int32Array;
    hkArrayBase<hkInt64> m_int64Array;
    hkBool m_assigned;
};

// src: PC_PDB_2019 0x1417d6680
void VariableIntArrayImplementation::reserve(int n)
{
    switch (m_arrayType) {
    case 0:
        m_int32Array._reserve(m_world->getAllocator(), n);
        break;
    case 1:
        m_int64Array._reserve(m_world->getAllocator(), n);
        break;
    }
}
}   // namespace ns_VariableIntArrayImplementation_reserve

// @f4 0x1417d66f0
namespace ns_VecArrayImplementation_reserve {
// src: PDB 1.10.155
class hkTypeManager
{
public:
    struct Type
    {
        // The type query gives the number of floats in each tuple.
        int getTupleSize() const;
    };
};

// src: RTTI. The two counts track internal and external references.
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();

protected:
    mutable int m_count;
    mutable int m_externalCount;
};

// src: RTTI
class hkDataArrayImpl : public hkDataRefCounted
{
public:
    virtual void reserve(int n) = 0;
};

// src: PDB 1.10.155
class hkDataWorldDict : public hkReferencedObject
{
public:
    class ObjectTracker;
    ObjectTracker* m_tracker;
    hkMemoryAllocator* m_allocator;

    // src: reasoned. Access to the allocator shared by arrays in this world.
    hkMemoryAllocator& getAllocator() const
    {
        return *m_allocator;
    }
};

// src: PC_PDB_2019 0x1417d66f0
struct VecArrayImplementation : hkDataArrayImpl
{
    hkArrayBase<float> m_data;
    hkDataWorldDict* m_world;
    hkTypeManager::Type* m_type;

    virtual void reserve(int n);
};

// src: PC_PDB_2019 0x1417d66f0
void VecArrayImplementation::reserve(int n)
{
    const int tupleSize = m_type->getTupleSize();
    m_data._reserve(m_world->getAllocator(), n * tupleSize);
}
}   // namespace ns_VecArrayImplementation_reserve

// @f4 0x1417d6750
namespace ns_ArrayOfTuplesImplementation_View_reserve {
// Does nothing (an empty override or callback).
void ArrayOfTuplesImplementation_View_reserve()
{
}
}   // namespace ns_ArrayOfTuplesImplementation_View_reserve

// @f4 0x1417d6760
namespace ns_hkDataWorldDict_ObjectTracker_retrackDerivedClass {
struct hkDataClassDict
{
    virtual void unusedSlot0() = 0;
    virtual void unusedSlot1() = 0;
    virtual void unusedSlot2() = 0;
    virtual void unusedSlot3() = 0;
    virtual hkDataClassDict* getParent() = 0;
};

struct hkDataWorldDict;

struct hkPointerMapNode
{
    hkDataClassDict* m_value;
    int m_next;
};

int hkSerializeMultiMap_getFirstIndex_hkDataObjectDict(void* map, hkDataClassDict* key);
__declspec(noalias) int hkSerializeMultiMap_insert_hkDataClassDict_hkDataClassDict(void* map, hkDataClassDict* key, hkDataClassDict* const& value);
int hkSerializeMultiMap_removeByIndex_hkDataObjectDict(void* map, hkDataClassDict* key, int index);

struct hkSerializeMultiMap
{
    hkPointerMapNode* m_data;
    int m_count;

    int getFirstIndex(hkDataClassDict* key)
    {
        return hkSerializeMultiMap_getFirstIndex_hkDataObjectDict(this, key);
    }

    void removeByIndex(hkDataClassDict* key, int index)
    {
        hkSerializeMultiMap_removeByIndex_hkDataObjectDict(this, key, index);
    }

    void insert(hkDataClassDict* key, hkDataClassDict* const& value)
    {
        hkSerializeMultiMap_insert_hkDataClassDict_hkDataClassDict(this, key, value);
    }
};

struct hkDataWorldDict
{
    struct ObjectTracker
    {
        hkMemoryAllocator* m_allocator;
        char pad08[24];
        hkSerializeMultiMap m_derivedFromParent;

        void retrackDerivedClass(hkDataClassDict* oldParent, hkDataClassDict* klass);
    };
};

// src: PC_PDB_2019 0x1417d6760
void hkDataWorldDict::ObjectTracker::retrackDerivedClass(hkDataClassDict* oldParent, hkDataClassDict* klass)
{
    if (oldParent)
    {
        int index = m_derivedFromParent.getFirstIndex(oldParent);
        if (index != -1)
        {
            hkPointerMapNode* entries = m_derivedFromParent.m_data;
            do
            {
                if (entries[index].m_value == klass)
                {
                    m_derivedFromParent.removeByIndex(oldParent, index);
                    break;
                }
                index = entries[index].m_next;
            } while (index != -1);
        }
    }
    hkDataClassDict* parent = klass->getParent();
    if (parent)
        m_derivedFromParent.insert(parent, klass);
}
}   // namespace ns_hkDataWorldDict_ObjectTracker_retrackDerivedClass

// @f4 0x1417d6800
namespace ns_hkDataWorldDict_ObjectTracker_retrackRenamedClass {
// src: Havok 2013.2.0 SDK, Common/Serialize/Data/Dict/hkDataObjectDict.cpp

class hkDataObjectDict;
class hkDataObjectImpl;
class hkDataArrayImpl;
class hkDataClassImpl;
class hkDataClassDict;
class hkDataWorldDict;

// hkCachedHashMap.h, hkStringMap.h (declarations; the shared map names the out-of-line members)
template <typename MapOps, typename MapAlloc>
class hkCachedHashMap
{
public:
    typedef class Dummy* Iterator;

    Iterator findKey(hkUlong key) const;
    hkBool isValid(Iterator i) const;
    void insert(hkUlong key, hkUlong val);
    hkUlong getWithDefault(hkUlong key, hkUlong def) const;
    hkResult remove(hkUlong key);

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
    MapOps m_ops;
};

struct hkStringMapOperations
{
};

template <typename StoredData, typename MapAlloc = hkContainerHeapAllocator>
class hkStringMap
{
public:
    void insert(const char* key, StoredData val) { m_map.insert(hkUlong(key), hkUlong(val)); }
    hkResult remove(const char* key) { return m_map.remove(hkUlong(key)); }
    StoredData getWithDefault(const char* key, StoredData def) const { return (StoredData)m_map.getWithDefault(hkUlong(key), hkUlong(def)); }

private:
    hkCachedHashMap<hkStringMapOperations, MapAlloc> m_map;
};

// hkSerializeMultiMap.h
template <typename KeyType, typename ItemType, typename IndexMapType = hkPointerMap<KeyType, int> >
class hkSerializeMultiMap
{
public:
    struct Value
    {
        ItemType value;
        int next;
    };

    int getFirstIndex(KeyType k) const;
    const ItemType& getValue(int i) const { return m_valueChain[i].value; }
    int getNextIndex(int i) const { return m_valueChain[i].next; }
    hkBool32 insert(KeyType k, const ItemType& v);

    hkArray<Value> m_valueChain;
    IndexMapType m_indexMap;
    int m_freeChainStart;
};

// hkTypeManager.h
class hkTypeManager : public hkReferencedObject
{
public:
    enum SubType
    {
        SUB_TYPE_INVALID,
        SUB_TYPE_VOID,
        SUB_TYPE_BYTE,
        SUB_TYPE_REAL,
        SUB_TYPE_INT,
        SUB_TYPE_CSTRING,
        SUB_TYPE_CLASS,
        SUB_TYPE_POINTER,
        SUB_TYPE_ARRAY,
        SUB_TYPE_TUPLE,
        SUB_TYPE_COUNT_OF
    };

    struct Type
    {
        hkBool isClass() const { return m_subType == SUB_TYPE_CLASS; }
        hkBool isTuple() const { return m_subType == SUB_TYPE_TUPLE; }
        hkBool isArray() const { return m_subType == SUB_TYPE_ARRAY; }
        hkBool isPointer() const { return m_subType == SUB_TYPE_POINTER; }
        hkBool isReal() const { return m_subType == SUB_TYPE_REAL; }
        Type* getParent() const { return m_parent; }
        int getTupleSize() const;
        SubType getSubType() const { return m_subType; }

        SubType m_subType;
        Type* m_parent;
        union
        {
            const char* m_name;
            int m_size;
        } m_extra;
    };
};

// hkDataObjectDeclarations.h
struct _hkDataObject_MemberHandle;
typedef const _hkDataObject_MemberHandle* hkDataObject_MemberHandle;
typedef hkTypeManager::Type* hkDataObject_Type;

class hkDataObject_Value;

class hkDataObject
{
public:
    typedef hkDataObject_Value Value;
    typedef hkDataObject_Type Type;
    typedef hkDataObject_MemberHandle MemberHandle;
};

// hkDataObjectImpl.h
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();
    void addReference() const { ++m_count; }

    mutable hkUint16 m_memSize;
    mutable hkInt16 m_externalCount;
    mutable hkInt32 m_count;
};

class hkDataClassImpl : public hkDataRefCounted
{
public:
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    typedef hkDataObject_MemberHandle MemberHandle;
};

class hkDataWorld : public hkReferencedObject
{
};

class hkDataWorldDict : public hkDataWorld
{
public:
    class ObjectTracker;

    ObjectTracker* m_tracker;
    hkMemoryAllocator* m_allocator;
};

namespace
{
    struct InternedString
    {
        InternedString() : m_cachedString(0) {}
        explicit InternedString(const char* s) : m_cachedString(s) {}
        inline hkBool32 operator==(const InternedString& o) const { return m_cachedString == o.m_cachedString; }
        inline const char* getString() const { return m_cachedString; }
        const char* m_cachedString;
    };

    class InternedStringRefCounted : public hkReferencedObject
    {
    public:
        const char* m_cachedString;
    };

    struct InternedStringHandle
    {
        hkRefPtr<InternedStringRefCounted> m_cached;
    };

    union Union
    {
        hkInt64 i;
        void* p;
        hkReal r;
        char* s;
        hkDataObjectImpl* o;
        hkDataArrayImpl* a;

        void clear(hkDataObject::Type typeIn, hkBool32 destroyStructs = false);
    };
}

// `anonymous namespace'::Union::clearArray (Union::clear's one-element call). Its name in the shared map carries the
// game's anonymous-namespace hash, which no compile of ours reproduces: called through its placeholder, declared with
// external linkage and not defined.
void Union_clearArray(hkTypeManager::Type* typeIn, Union* u, int n, hkBool32 destroyStructs);

inline void Union::clear(hkDataObject::Type typeIn, hkBool32 destroyStructs)
{
    Union_clearArray(typeIn, this, 1, destroyStructs);
}

class hkDataArrayImpl : public hkDataRefCounted
{
public:
    typedef hkDataObject_Type Type;

    virtual Type getType() const = 0;
    virtual void clear() = 0;
    virtual void reserve(int n) = 0;
    virtual void setSize(int size) = 0;
};

class hkDataClassDict : public hkDataClassImpl
{
public:
    struct MemberInfo
    {
        InternedString m_name;
        Union m_default;
        hkDataObject::Type m_type;
        const void* m_valuePtr;
    };

    struct Enum;

    hkDataWorldDict* m_world;
    InternedStringHandle m_name;
    int m_version;
    hkRefPtr<hkDataClassDict> m_parent;
    hkArrayBase<Enum*> m_enums;
    hkArrayBase<MemberInfo> m_memberInfo;
    hkArrayBase<MemberInfo> m_hiddenMemberInfo;

    inline InternedString intern(const char* in) const;

    const MemberInfo* getMemberInfoByName(InternedString name) const
    {
        const hkDataClassDict* cur = this;
        while (cur)
        {
            for (int i = 0; i < cur->m_memberInfo.getSize(); ++i)
            {
                if (cur->m_memberInfo[i].m_name == name)
                {
                    return cur->m_memberInfo.begin() + i;
                }
            }
            cur = cur->m_parent;
        }
        return 0;
    }

    virtual int getDeclaredMemberIndexByName(const char* nameIn) const;
};

class hkDataWorldDict::ObjectTracker
{
public:
    typedef hkSerializeMultiMap<hkDataClassDict*, hkDataObjectDict*> ObjectsFromClassMap;
    typedef hkSerializeMultiMap<hkDataClassDict*, hkDataClassDict*> DerivedClassFromParentMap;

    inline hkDataClassDict* findTrackedClass(const char* name) const
    {
        return name ? m_classes.getWithDefault(name, 0) : 0;
    }
    void retrackRenamedClass(const char* oldName, const char* newName);
    inline InternedString intern(const char*);

private:
    inline void replaceClassNameInInternHandle(const char* oldName, const char* newName);

    hkMemoryAllocator* m_allocator;
    hkStringMap<hkDataClassDict*> m_classes;
    DerivedClassFromParentMap m_derivedFromParent;
    hkDataObjectDict* m_topLevelObject;
    ObjectsFromClassMap m_objectsFromClass;
    hkStringMap<char*> m_interns;
    hkStringMap<InternedStringRefCounted*> m_internedClassNames;

    typedef hkPointerMap<hkDataArrayImpl*, int> ArrayMap;
    typedef hkPointerMap<hkDataClassDict*, ArrayMap*> ClassToArraysMap;

    ClassToArraysMap m_arraysFromClass;
};

// hkString::strDup (the shared map has no name at this address).
char* hkString_strDup_char(const char* s);

inline InternedString hkDataWorldDict::ObjectTracker::intern(const char* sin)
{
    if (sin != 0)
    {
        char* s = m_interns.getWithDefault(sin, 0);
        if (s == 0)
        {
            s = hkString_strDup_char(sin);
            m_interns.insert(s, s);
        }
        return InternedString(s);
    }
    else
    {
        return InternedString();
    }
}

inline InternedString hkDataClassDict::intern(const char* in) const
{
    return m_world->m_tracker->intern(in);
}

inline void hkDataWorldDict::ObjectTracker::replaceClassNameInInternHandle(const char* oldName, const char* newName)
{
    if (oldName != newName)
    {
        InternedStringRefCounted* interned = m_internedClassNames.getWithDefault(oldName, 0);
        m_internedClassNames.remove(oldName);
        interned->m_cachedString = newName;
        m_internedClassNames.insert(newName, interned);
    }
}

void hkDataWorldDict::ObjectTracker::retrackRenamedClass(const char* oldName, const char* newName)
{
    hkDataClassDict* c = findTrackedClass(oldName);
    const char* newNameIntern = intern(newName).getString();
    replaceClassNameInInternHandle(oldName, newNameIntern);
    m_classes.remove(oldName);
    m_classes.insert(newNameIntern, c);
}
}   // namespace ns_hkDataWorldDict_ObjectTracker_retrackRenamedClass

// @f4 0x1417d68f0
namespace ns_hkDataWorldDict_ObjectTracker_retractCastedObject {
// src: RTTI
class hkDataClassDict;

// src: RTTI
class hkDataObjectDict {
public:
    virtual void unk00();
    virtual void unk08();
    virtual hkDataClassDict* unk10() const;
};

// src: symbol map
struct hkContainerHeapAllocator;

// src: symbol map
template <class K, class V, class A>
class hkPointerMap;

// src: symbol map
template <class K, class V, class M>
class hkSerializeMultiMap {
public:
    // src: symbol map
    struct Entry {
        V value;
        int next;
    };

    int getNextIndex(int index) const { return m_entries[index].next; }
    V getValue(int index) const { return m_entries[index].value; }
    int removeByIndex(K key, int index);
    unsigned int insert(K key, const V& value);

    Entry* m_entries;
};

// The map's getFirstIndex(key): the map is the first argument.
int hkSerializeMultiMap_getFirstIndex_hkDataObjectDict_2(void* map, hkDataClassDict* key);

// src: RTTI
class hkDataWorldDict {
public:
    // src: PC_PDB_2019 hkDataWorldDict::ObjectTracker
    class ObjectTracker {
    public:
        void retractCastedObject(hkDataObjectDict* obj, hkDataClassDict* newClass);

        char unk00[0x50];
        hkSerializeMultiMap<hkDataClassDict*, hkDataObjectDict*,
                            hkPointerMap<hkDataClassDict*, int, hkContainerHeapAllocator> > m_objectsFromClass;
    };
};

// src: PC_PDB_2019 0x1417d68f0
void hkDataWorldDict::ObjectTracker::retractCastedObject(hkDataObjectDict* obj, hkDataClassDict* newClass)
{
    // The object being looked for; insert() below takes the parameter itself by reference.
    hkDataObjectDict* const target = obj;
    hkDataClassDict* oldClass = obj->unk10();
    for (int i = hkSerializeMultiMap_getFirstIndex_hkDataObjectDict_2(&m_objectsFromClass, oldClass); oldClass && i != -1;
         i = m_objectsFromClass.getNextIndex(i)) {
        if (target == m_objectsFromClass.getValue(i)) {
            m_objectsFromClass.removeByIndex(oldClass, i);
            m_objectsFromClass.insert(newClass, obj);
            oldClass = 0;
        }
    }
}
}   // namespace ns_hkDataWorldDict_ObjectTracker_retractCastedObject

// @f4 0x1417d6990
namespace ns_StructArrayImplementation_Object_selfDestruct {
// Does nothing (an empty override or callback).
void StructArrayImplementation_Object_selfDestruct()
{
}
}   // namespace ns_StructArrayImplementation_Object_selfDestruct

// @f4 0x1417d69a0
namespace ns_hkDataClassDict_selfDestruct {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10;
    unsigned char m18;
    uint8_t pad19[0x17];
    void* m30;
    int m38;
    int m3c;
    void* m40;
    int m48;
    int m4c;
};

struct Object2
{
    uint8_t pad0[0x18];
    Object3* m18;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, int);
};

struct Object4
{
    uint8_t pad0[0x8];
    void* m8;
    int m10;
    int m14;
};

struct Object5
{
    uint8_t pad0[0x58];
    Object6* m58;
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(Object4*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
void InternedStringHandle_clear(void*);
extern "C" __declspec(dllimport) Object5* __stdcall TlsGetValue(int);

void hkDataClassDict_selfDestruct(Object* apArg1)
{
    int value2 = apArg1->m4c;
    Object3* value3 = apArg1->m10->m18;
    int value4 = 0;
    apArg1->m48 = value4;
    if (value2 >= 0)
    {
        value3->vf4(apArg1->m40, (value2 & 0x3fffffff) * 0x20);
    }
    apArg1->m40 = 0;
    apArg1->m4c = 0x80000000;
    int value13 = 0;
    if (apArg1->m38 > 0)
    {
        __int64 cur = 0;
        Object4* sub;
        do
        {
            sub = (Object4*)(*(void**)((uint8_t*)apArg1->m30 + cur));
            int value9 = sub->m14;
            sub->m10 = 0;
            if (value9 >= 0)
            {
                value3->vf4(sub->m8, (value9 & 0x3fffffff) * 0x10);
            }
            sub->m8 = 0;
            sub->m14 = 0x80000000;
            Object5* result3 = (Object5*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
            result3->m58->vf2(sub, 0x18);
            cur = cur + 8;
            value13 = value13 + 1;
        } while (value13 < apArg1->m38);
    }
    int value14 = apArg1->m3c;
    apArg1->m38 = 0;
    if (value14 >= 0)
    {
        value3->vf4(apArg1->m30, (value14 & 0x3fffffff) * 8);
    }
    apArg1->m30 = 0;
    apArg1->m3c = 0x80000000;
    InternedStringHandle_clear(&apArg1->m18);
}
}   // namespace ns_hkDataClassDict_selfDestruct

// @f4 0x1417d6ad0
namespace ns_hkDataObjectDict_selfDestruct {
// Stand-ins for the Havok 2014 data-dictionary classes (hkDataObjectDict.cpp); layouts from PC_PDB_2019 and the
// game's field accesses.
namespace hkTypeManager
{
	struct Type;
}

class hkDataWorldDict : public hkReferencedObject
{
public:
	hkMemoryAllocator& getAllocator() const { return *m_allocator; }

	void* m_typeManager;               // 10
	hkMemoryAllocator* m_allocator;    // 18
};

class hkDataClassDict : public hkReferencedObject
{
public:
	struct MemberInfo
	{
		const char* m_name;            // 00
		const char* m_typeName;        // 08
		hkTypeManager::Type* m_type;   // 10
		const void* m_valuePtr;        // 18
	};

	hkDataWorldDict* getWorld() const { return m_world; }

	const MemberInfo* getMemberInfoByName(const char* name) const
	{
		for (const hkDataClassDict* c = this; c != 0; c = c->m_parent)
		{
			for (int i = 0; i < c->m_memberInfo.getSize(); i++)
			{
				if (c->m_memberInfo[i].m_name == name)
					return &c->m_memberInfo[i];
			}
		}
		return 0;
	}

	hkDataWorldDict* m_world;                   // 10
	const char* m_name;                         // 18
	int m_version;                              // 20
	hkRefPtr<hkDataClassDict> m_parent;         // 28
	hkArray<const char*> m_interfaces;          // 30
	hkArray<MemberInfo> m_memberInfo;           // 40
};

// Q14: hand-shaped. A by-value aggregate around the member name; it stands for the original's name handle/inline
// layer and makes MSVC colour the name first (rax), as the game's search loop does.
struct NameKey
{
	const char* m_name;
};

namespace
{
	class Union
	{
	public:
		void* m_p;
	};
}

// `anonymous namespace'::Union::clearArray(hkTypeManager::Type*, Union*, int, unsigned int)
void Union_clearArray(hkTypeManager::Type* type, Union* values, int count, unsigned int stride);

class hkDataObjectImpl : public hkReferencedObject
{
};

class hkDataObjectDict : public hkDataObjectImpl
{
public:
	struct MemberData
	{
		const char* m_memberName;   // 00
		Union m_value;              // 08
	};

	void selfDestruct();

	hkRefPtr<const hkDataClassDict> m_class;    // 10
	hkArrayBase<MemberData> m_memberData;       // 18
	hkUint32 m_createdDuringPatching;           // 28
};

// src: PC_PDB_2019 0x1417d6ad0
// hkDataObjectDict::selfDestruct
void hkDataObjectDict::selfDestruct()
{
	for (int i = 0; i < m_memberData.getSize(); i++)
	{
		const NameKey key = { m_memberData[i].m_memberName };
		const hkDataClassDict::MemberInfo* minfo = m_class->getMemberInfoByName(key.m_name);
		if (minfo)
		{
			Union_clearArray(minfo->m_type, &m_memberData[i].m_value, 1, 0);
		}
	}
	m_memberData._clearAndDeallocate(m_class->getWorld()->getAllocator());
}
}   // namespace ns_hkDataObjectDict_selfDestruct

// @f4 0x1417d6bc0
namespace ns_ByteArrayImplementation_setAll {
class hkMemoryAllocator;

struct hkByteArray
{
    uint8_t* data;
    int32_t size;
    uint32_t capacityAndFlags;
};

void hkArrayUtil_reserve(hkResult* result, hkMemoryAllocator* allocator, void* array, int32_t capacity, int32_t itemSize);

class ByteArrayImplementation
{
public:
    virtual ~ByteArrayImplementation();
    virtual void setAll(const uint8_t* vals, int n);

    uint8_t pad00[0x8];
    hkByteArray bytes;
    void* owner;
};

void hkString_memCpy(void* destination, const void* source, int count);

// src: PC_PDB_2019 0x1417d6bc0
void ByteArrayImplementation::setAll(const uint8_t* vals, int n)
{
    hkByteArray& array = bytes;
    int32_t capacity = static_cast<int32_t>(array.capacityAndFlags & 0x3FFFFFFFu);
    if (capacity < n)
    {
        hkResult result;
        int32_t doubled = capacity + capacity;
        int32_t newCapacity = n < doubled ? doubled : n;
        hkArrayUtil_reserve(&result, *reinterpret_cast<hkMemoryAllocator**>(reinterpret_cast<uint8_t*>(owner) + 0x18), &array, newCapacity, 1);
    }
    (&array.size)[0] = n;
    hkString_memCpy(array.data, vals, n);
}
}   // namespace ns_ByteArrayImplementation_setAll

// @f4 0x1417d6c30
namespace ns_RealArrayImplementation_setAll {
struct hkResult
{
	hkResult() {}
	int m_enum;
};

class hkMemoryAllocator;

struct hkContainerAllocator
{
	char pad00[0x18];
	hkMemoryAllocator* m_allocator;   // 0x18
};

namespace hkArrayUtil
{
	hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int capacity, int sizeElem);   // hkArrayUtil::_reserve
}

namespace hkString
{
	void hkString_memCpy(void* dst, const void* src, int n);
}

template <class T>
struct hkArray
{
	int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

	void _setSize(hkMemoryAllocator& alloc, int n)
	{
		int cap = getCapacity();
		if (cap < n)
		{
			int cap2 = 2 * cap;
			int newCap = (n < cap2) ? cap2 : n;
			hkArrayUtil::hkArrayUtil_reserve(alloc, this, newCap, sizeof(T));
		}
		m_size = n;
	}

	T* m_data;                  // 0x00
	int m_size;                 // 0x08
	int m_capacityAndFlags;     // 0x0c
};

// src: RTTI (class name)
class RealArrayImplementation
{
public:
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual void v4();
	virtual void v5();
	virtual void v6();
	virtual void v7();
	virtual void v8();
	virtual void v9();
	virtual void v10();
	virtual void v11();
	virtual void v12();
	virtual void v13();
	virtual void v14();
	virtual void v15();
	virtual void v16();
	virtual void v17();
	virtual void v18();
	virtual void v19();
	virtual void v20();
	virtual void v21();
	virtual void v22();
	virtual void v23();
	virtual void v24();
	virtual void v25();
	virtual void v26();
	virtual void v27();
	virtual void setAll(const float* vals, int n);

	char pad08[8];
	hkArray<float> m_data;            // 0x10
	hkContainerAllocator* m_world;    // 0x20
};

// src: PC_PDB_2019 0x1417d6c30
void RealArrayImplementation::setAll(const float* vals, int n)
{
	m_data._setSize(*m_world->m_allocator, n);
	hkString::hkString_memCpy(m_data.m_data, vals, n * sizeof(float));
}
}   // namespace ns_RealArrayImplementation_setAll

// @f4 0x1417d6cb0
namespace ns_RealArrayView_setAll {
void* hkString_memCpy(void* target, void* data, int bytes);

struct View {
    char unk00[0x18];
    void* target;  // 18
};

// src: reasoned; hkString_memCpy on the target with the count scaled to bytes (4 per element). Name unknown.
void* RealArrayView_setAll(const View* view, void* data, int count)
{
    return hkString_memCpy(view->target, data, count * 4);
}
}   // namespace ns_RealArrayView_setAll

// @f4 0x1417d6cd0
namespace ns_VariableIntArrayImplementation_setAll_short_int {
// Allocator interface used by the arrays below.
class IMemoryAllocator {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void* Allocate(uint32_t* size);
    virtual void Free(void* data, uint32_t size);
    virtual void* Reallocate(void* data, uint32_t oldSize, uint32_t* size);
};

struct AllocatorOwner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    IMemoryAllocator* allocator;
};

// Status returned by the array growth helper.
struct ArrayResult {
    ArrayResult() : failed(0) {}
    int32_t failed;
};

struct ArrayStorage;
ArrayResult hkArrayUtil_reserve(IMemoryAllocator* allocator, ArrayStorage* array, int32_t capacity, int32_t itemSize);

// Array storage whose capacity carries flags in its top bits; a negative capacity means the buffer is not owned.
struct ArrayStorage {
    void* data;
    int32_t size;
    int32_t capacity;
};

template <class T>
struct FlaggedArray {
    int32_t GetCapacity() const { return storage.capacity & 0x3FFFFFFF; }
    T* GetData() const { return static_cast<T*>(storage.data); }

    void Free(IMemoryAllocator* allocator)
    {
        storage.size = 0;
        if (storage.capacity >= 0) {
            allocator->Free(storage.data, GetCapacity() * sizeof(T));
        }
        storage.data = nullptr;
        storage.capacity = (int32_t)0x80000000;
    }

    void Reserve(IMemoryAllocator* allocator, int32_t count)
    {
        int32_t current = GetCapacity();
        if (current < count) {
            int32_t grown = current * 2;
            hkArrayUtil_reserve(allocator, &storage, count < grown ? grown : count, sizeof(T));
        }
    }

    ArrayStorage storage;
};

class ShortValueList {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void SetValue(int32_t index, int32_t value);

    void VariableIntArrayImplementation_setAll_short_int(const int16_t* values, int32_t count);

    uint64_t unk08;
    AllocatorOwner* owner;
    int32_t pending;
    FlaggedArray<int32_t> values;
    FlaggedArray<uint64_t> extra;
};

void ShortValueList::VariableIntArrayImplementation_setAll_short_int(const int16_t* source, int32_t count)
{
    if (pending != 0) {
        pending = 0;
        extra.Free(owner->allocator);
    }
    FlaggedArray<int32_t>& array = values;
    array.Reserve(owner->allocator, count);
    int32_t size = array.storage.size;
    int32_t n = count - size;
    int32_t* p = array.GetData() + size;
    for (int32_t i = 0; i < n; ++i) {
        p[i] = 0;
    }
    array.storage.size = count;
    for (int32_t i = 0; i < count; ++i) {
        SetValue(i, source[i]);
    }
}
}   // namespace ns_VariableIntArrayImplementation_setAll_short_int

// @f4 0x1417d6dd0
namespace ns_VariableIntArrayImplementation_setAll_u_short_int {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
struct hkResult {
    hkResult() {}
    int m_enum;
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int reqCapacity, int sizeElem);
};
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc.bufFree(m_data, getCapacity() * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    void _reserve(hkMemoryAllocator& alloc, int n) {
        const int capacity = getCapacity();
        if (capacity < n) {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill) {
        _reserve(alloc, n);
        const int numToFill = n - m_size;
        T* dst = m_data + m_size;
        for (int i = 0; i < numToFill; ++i)
            dst[i] = fill;
        m_size = n;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
class hkDataWorldDict {
public:
    hkMemoryAllocator& getAllocator() const { return *m_allocator; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    hkMemoryAllocator* m_allocator;   // 18
};
class hkDataArrayImpl {
public:
    virtual void VUnk000();
    virtual void VUnk001();
    virtual void VUnk002();
    virtual void VUnk003();
    virtual void VUnk004();
    virtual void VUnk005();
    virtual void VUnk006();
    virtual void VUnk007();
    virtual void VUnk008();
    virtual void VUnk009();
    virtual void VUnk010();
    virtual void VUnk011();
    virtual void VUnk012();
    virtual void VUnk013();
    virtual void VUnk014();
    virtual void VUnk015();
    virtual void VUnk016();
    virtual void VUnk017();
    virtual void setInt(int index, int val);

    uint64_t m_externalCount;   // 08
};
struct VariableIntArrayImplementation : public hkDataArrayImpl {
    virtual void setAll(const uint16_t* in, int size);
    hkDataWorldDict* m_world;            // 10
    int m_arrayType;                     // 18
    hkArrayBase<int> m_int32Array;       // 20
    hkArrayBase<int64_t> m_int64Array;   // 30
    bool m_assigned;                     // 40
};

// src: PC_PDB_2019 0x1417d6dd0
void VariableIntArrayImplementation::setAll(const uint16_t* in, int size) {
    if (m_arrayType != 0) {
        m_arrayType = 0;
        m_int64Array._clearAndDeallocate(m_world->getAllocator());
    }
    m_int32Array._setSize(m_world->getAllocator(), size, 0);
    for (int i = 0; i < size; ++i)
        setInt(i, in[i]);
}
}   // namespace ns_VariableIntArrayImplementation_setAll_u_short_int

// @f4 0x1417d6ed0
namespace ns_VariableIntArrayImplementation_setAll_int_int {
struct hkResult
{
    hkResult()
    {
    }
    int m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Deallocate(void* p, int size);
};

struct hkResult hkArrayUtil_reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elemSize);
void hkString_memCpy(void* dst, const void* src, int size);

template <class T>
struct hkArrayBase
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void Clear(hkMemoryAllocator& allocator)
    {
        int flags = m_capacityAndFlags;
        m_size = 0;
        if (flags >= 0)
        {
            void** vtbl = *(void***)&allocator;
            ((void(__cdecl*)(hkMemoryAllocator*, void*, int))vtbl[4])(&allocator, m_data, (flags & 0x3fffffff) * 8);
        }
    }
};

class hkDataWorldDict
{
public:
    char pad00[0x18];
    hkMemoryAllocator* m_allocator;
};

class hkDataArrayImpl
{
};

class VariableIntArrayImplementation : public hkDataArrayImpl
{
public:
    char pad08[8];
    hkDataWorldDict* m_world;
    int m_arrayType;
    char pad1c[4];
    hkArrayBase<int> m_int32Array;
    hkArrayBase<int64_t> m_int64Array;
    char m_assigned;

    // src: PC_PDB_2019 0x1417d6ed0
    virtual void setAll(const int* in, int size);
};

// src: PC_PDB_2019 0x1417d6ed0
void VariableIntArrayImplementation::setAll(const int* in, int size)
{
    if (m_arrayType)
    {
        hkDataWorldDict* world = m_world;
        m_arrayType = 0;
        hkMemoryAllocator* allocator = world->m_allocator;
        int capacity = m_int64Array.m_capacityAndFlags;
        m_int64Array.Clear(*allocator);
        m_int64Array.m_data = 0;
        m_int64Array.m_capacityAndFlags = 0x80000000;
    }

    hkArrayBase<int>& array = m_int32Array;
    int capacity = array.m_capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        int newCapacity = size;
        if (size < capacity * 2)
            newCapacity = capacity * 2;
        hkMemoryAllocator* allocator = m_world->m_allocator;
        hkArrayUtil_reserve(*allocator, &array, newCapacity, 4);
    }

    int oldSize = array.m_size;
    int remaining = size - oldSize;
    int* end = array.m_data + oldSize;
    for (int i = 0; i < remaining; ++i)
        end[i] = 0;
    int& stored = array.m_size;
    stored = size;
    hkString_memCpy(array.m_data, in, size * 4);
}
}   // namespace ns_VariableIntArrayImplementation_setAll_int_int

// @f4 0x1417d6fb0
namespace ns_VariableIntArrayImplementation_setAll_u_int_int {
struct Object;

struct Object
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
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
};


void VariableIntArrayImplementation_setAll_u_int_int(Object* apArg1)
{
    apArg1->vf32();
}
}   // namespace ns_VariableIntArrayImplementation_setAll_u_int_int

// @f4 0x1417d6fc0
namespace ns_VariableIntArrayImplementation_setAll_int64_int {
class VariableIntArrayImplementation_setAll_int64_int_Writer {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Reserve(int count);
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void WriteItem(int index, uint64_t value);

    void VariableIntArrayImplementation_setAll_int64_int(const uint64_t* values, int count);
};

// Reserves room for the values, then writes each one in order.
void VariableIntArrayImplementation_setAll_int64_int_Writer::VariableIntArrayImplementation_setAll_int64_int(const uint64_t* values, int count)
{
    Reserve(count);
    for (int index = 0; index < count; index++) {
        WriteItem(index, *values);
        values++;
    }
}
}   // namespace ns_VariableIntArrayImplementation_setAll_int64_int
