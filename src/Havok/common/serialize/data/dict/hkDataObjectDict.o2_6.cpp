// Functions of Havok/common/serialize/data/dict/hkDataObjectDict in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1417ca660
namespace ns_hkDataWorldDict_ctor_hkMemoryAllocator {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    void* m18; // +0x18
    unsigned char m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1(int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkDataWorldDict_vftable[];
void* hkDataWorldDict_ObjectTracker_ctor(void*, void*);
void hkTypeManager_ctor(void*, void*);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void* hkDataWorldDict_ctor(Object* apArg1, void* apArg2)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hkDataWorldDict_vftable;
    hkTypeManager_ctor(&apArg1->m20, apArg2);
    apArg1->m18 = apArg2;
    Object2* result2 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* result3 = result2->m58->vf1(0xb8);
    if (result3 != 0)
    {
        void* result4 = hkDataWorldDict_ObjectTracker_ctor(result3, apArg1->m18);
        apArg1->m10 = result4;
        return apArg1;
    }
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace ns_hkDataWorldDict_ctor_hkMemoryAllocator

// @f4 0x1417ca6f0
namespace ns_hkDataWorldDict_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkBaseObject_vftable[];
extern uint8_t hkDataWorldDict_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkDataWorldDict_ObjectTracker_dtor(uint64_t);
extern void hkTypeManager_dtor(uint64_t);

void hkDataWorldDict_dtor(uint64_t *argument1)
{
  int64_t value1;
  int64_t value2;

  value1 = argument1[2];
  *argument1 = reinterpret_cast<uint64_t>(hkDataWorldDict_vftable);
  if (value1 != 0) {
    hkDataWorldDict_ObjectTracker_dtor((uint64_t)(value1));
    value2 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value2 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value2 + 0x58)), (uint64_t)(value1), (uint64_t)(0xb8));
  }
  hkTypeManager_dtor((uint64_t)(argument1 + 4));
  *argument1 = reinterpret_cast<uint64_t>(hkBaseObject_vftable);
  return;
}
}   // namespace ns_hkDataWorldDict_dtor

// @f4 0x1417ca760
namespace ns_hkDataWorldDict_getContents {
int64_t * hkDataWorldDict_getContents(int64_t argument1,int64_t *argument2)
{
  int64_t value1;

  value1 = *(int64_t *)(*(int64_t *)(argument1 + 0x10) + 0x48);
  *argument2 = value1;
  if (value1 != 0) {
    *(short *)(value1 + 8) = *(short *)(value1 + 8) + 1;
    *(int *)(value1 + 0xc) = *(int *)(value1 + 0xc) + 1;
  }
  return argument2;
}
}   // namespace ns_hkDataWorldDict_getContents

// @f4 0x1417caa00
namespace ns_hkDataWorldDict_newObject {
extern DWORD hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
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
    hkMemoryAllocator* m_heap;
};

class hkDataRefCounted
{
public:
    hkDataRefCounted() : m_memSizeAndRefCount(0xffff0000), m_count(0) {}
    virtual ~hkDataRefCounted();

    void addExternalReference() const { ++m_count; }

    static void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }
    static void operator delete(void* p);

    uint32_t m_memSizeAndRefCount;
    mutable int m_count;
};

class hkDataClassImpl : public hkDataRefCounted
{
};

class hkDataClassDict : public hkDataClassImpl
{
};

// A counted reference: adds one when set.
template <class T>
class hkDataRefPtr
{
public:
    hkDataRefPtr(T* p)
    {
        if (p)
            p->addExternalReference();
        m_pntr = p;
    }

    T* m_pntr;
};

class hkDataClass
{
public:
    hkDataClassImpl* getImpl() const { return m_impl; }

    hkDataClassImpl* m_impl;
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    virtual void v08();
    virtual hkDataClassImpl* getClass() const = 0;
};

class hkDataObjectDict : public hkDataObjectImpl
{
public:
    struct MemberData;

    hkDataObjectDict(hkDataClassDict* klass, bool createdDuringPatching)
        : m_class(klass), m_memberData(0), m_size(0), m_capacityAndFlags(0x80000000), m_createdDuringPatching(createdDuringPatching)
    {
    }

    virtual hkDataClassImpl* getClass() const;

    hkDataRefPtr<hkDataClassDict> m_class;
    MemberData* m_memberData;
    int m_size;
    int m_capacityAndFlags;
    int m_createdDuringPatching;
};

template <class K, class V, class Map>
class hkSerializeMultiMap
{
public:
    unsigned int insert(K k, const V& v);
};

template <class K, class V, class Allocator>
class hkPointerMap;
struct hkContainerHeapAllocator;

class hkTypeManager
{
public:
    uint64_t m_data[32];
};

class hkDataWorld
{
public:
    virtual ~hkDataWorld();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual hkDataObjectImpl* newObject(const hkDataClass& klass, bool createdDuringPatching) const = 0;

    uint64_t unk08;
};

class hkDataWorldDict : public hkDataWorld
{
public:
    // Keeps every object made in the world, by class, and the first one made.
    class ObjectTracker
    {
    public:
        void trackObject(hkDataObjectImpl* obj)
        {
            m_objectsFromClass.insert(static_cast<hkDataClassDict*>(obj->getClass()), static_cast<hkDataObjectDict*>(obj));
            if (!m_topLevelObject)
                m_topLevelObject = obj;
        }

        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
        hkDataObjectImpl* m_topLevelObject;
        hkSerializeMultiMap<hkDataClassDict*, hkDataObjectDict*, hkPointerMap<hkDataClassDict*, int, hkContainerHeapAllocator> > m_objectsFromClass;
    };

    virtual hkDataObjectImpl* newObject(const hkDataClass& klass, bool createdDuringPatching) const;

    ObjectTracker* m_tracker;
    hkMemoryAllocator* m_allocator;
    hkTypeManager m_typeManager;
};

// src: PC_PDB_2019 0x1417caa00
hkDataObjectImpl* hkDataWorldDict::newObject(const hkDataClass& klass, bool createdDuringPatching) const
{
    hkDataObjectDict* obj = new hkDataObjectDict(static_cast<hkDataClassDict*>(klass.getImpl()), createdDuringPatching);
    obj->addExternalReference();
    m_tracker->trackObject(obj);
    return obj;
}
}   // namespace ns_hkDataWorldDict_newObject

// @f4 0x1417caad0
namespace ns_hkDataWorldDict_getType {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkDataWorldDict_getType(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace ns_hkDataWorldDict_getType

// @f4 0x1417caae0
namespace ns_hkDataWorldDict_findAllClasses {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkDataWorldDict_ObjectTracker_findTrackedClasses(void*);

void hkDataWorldDict_findAllClasses(Object* apArg1)
{
    hkDataWorldDict_ObjectTracker_findTrackedClasses(apArg1->m10);
}
}   // namespace ns_hkDataWorldDict_findAllClasses

// @f4 0x1417caaf0
namespace ns_hkDataWorldDict_findClass {
// src: PC_PDB_2019 0x1417caaf0

class hkDataClassImpl;

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator
{
};

template <typename Ops, typename Alloc>
class hkCachedHashMap
{
public:
    unsigned __int64 getWithDefault(unsigned __int64 key, unsigned __int64 defaultValue) const;

private:
    void* m_elem;
    int m_numElems;
    int m_hashMod;
    Ops m_ops;
};

class ObjectTracker
{
public:
    void* m_unknown;
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_classMap;
};

class hkDataWorld
{
public:
    virtual ~hkDataWorld();

private:
    unsigned __int64 m_reserved;
};

class hkDataWorldDict : public hkDataWorld
{
public:
    virtual hkDataClassImpl* findClass(const char* name) const;

private:
    ObjectTracker* m_tracker;
};

hkDataClassImpl* hkDataWorldDict::findClass(const char* name) const
{
    ObjectTracker* tracker = m_tracker;
    return name ? (hkDataClassImpl*)tracker->m_classMap.getWithDefault((unsigned __int64)name, 0) : 0;
}
}   // namespace ns_hkDataWorldDict_findClass

// @f4 0x1417cab10
namespace ns_hkDataWorldDict_wrapClass {
extern "C" const char string_1490[];
extern "C" const char* s_hkDataObjectTypeAttributeID;

class hkClass {};

struct hkTypeManager
{
    void* m_vtable;
    unsigned int m_memSizeAndExternalCount;
    int m_count;
    void* m_homogenousClass;
    struct Type {};
    Type* m_builtInTypes[10];
};

struct hkDataRefCounted
{
    void** m_vtable;
    unsigned int m_memSizeAndExternalCount;
    int m_count;
};

struct hkDataClassImpl : hkDataRefCounted {};
struct hkDataWorld
{
    void* m_vtable;
    unsigned int m_memSizeAndExternalCount;
    int m_count;
};
struct hkDataWorldDict;

struct hkCachedHashMap
{
    void* m_elem;
    int m_numElems;
    int m_hashMod;
    void* m_operations;
};
struct hkStringMap
{
    hkCachedHashMap m_map;
};
struct hkInternedString
{
    const char* m_cachedString;
};
struct hkDataClassDict : hkDataClassImpl
{
    struct MemberInfo
    {
        hkInternedString m_name;
        union { void* m_default; __int64 m_defaultInt; };
        hkTypeManager::Type* m_type;
        const void* m_valuePtr;
    };
    struct Array
    {
        MemberInfo* m_data;
        int m_size;
        int m_capacityAndFlags;
    };
    hkDataWorldDict* m_world;
    hkInternedString m_name;
    int m_version;
    struct Ref { hkDataClassImpl* m_pntr; } m_parent;
    struct PointerArray { void** m_data; int m_size; int m_capacityAndFlags; } m_enums;
    Array m_memberInfo;
    Array m_hiddenMemberInfo;
};

struct hkDataWorldDict : hkDataWorld
{
    struct ObjectTracker
    {
        void* m_allocator;
        hkStringMap m_classes;
        struct MultiMap
        {
            struct Array { void* m_data; int m_size; int m_capacityAndFlags; } m_values;
            struct Map { void* m_data; int m_size; int m_capacityAndFlags; } m_index;
            int m_freeChainStart;
        } m_derivedFromParent;
        void* m_topLevelObject;
        MultiMap m_objectsFromClass;
        hkStringMap m_interns;
        hkStringMap m_internedClassNames;
        struct Map { void* m_data; int m_size; int m_capacityAndFlags; } m_arraysFromClass;
    };
    ObjectTracker* m_tracker;
    hkMemoryAllocator* m_allocator;
    hkTypeManager m_typeManager;

    hkDataClassImpl* wrapClass(const hkClass& klass);
};

struct hkClassMemberAccessor
{
    void* m_address;
    const hkClassMember* m_member;
};

extern "C"
{
int hkClass_getDescribedVersion(const hkClass*);
const char* hkClass_getName(const hkClass*);
const hkClass* hkClass_getParent_hkClass(const hkClass*);
const hkClassMember* hkClass_getDeclaredMember(const hkClass*, int);
int hkClass_getNumDeclaredMembers(const hkClass*);
const void* hkClass_getAttribute(const hkClass*, const char*);
const hkClass* hkClassMember_getClass(const hkClassMember*);
int hkClassMember_getCstyleArraySize(const hkClassMember*);
const void* hkClassMember_getAttribute(const hkClassMember*, const char*);
void* hkCachedHashMap_getWithDefault_hkStringMap(void*, const char*, int);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(void*, const char*, unsigned __int64);
hkDataClassDict* hkDataClassDict_ctor(hkDataClassDict*, hkDataWorldDict*, const char*, int);
void hkDataWorldDict_ObjectTracker_trackClass(void*, hkDataClassDict*);
hkTypeManager::Type* hkDataObjectUtil_getTypeFromMemberTypeClassName(hkTypeManager*, int, int, const char*, int);
void hkClassMemberAccessor_ctor_hkVariant_char(hkClassMemberAccessor*, const void*, const char*);
const char** hkClassMemberAccessor_asCstring(hkClassMemberAccessor*, int);
void hkArrayUtil_reserveMore(hkMemoryAllocator*, void*, int);
__int64 hkString_strDup_char(const char*);
}

// src: PC_PDB_2019 0x1417cab10
hkDataClassImpl* hkDataWorldDict::wrapClass(const hkClass& klass)
{
    hkClass* classInfo = const_cast<hkClass*>(&klass);
    hkDataClassDict* allocation = static_cast<hkDataClassDict*>(hkMemoryRouter::getInstance().heap().blockAlloc(96));
    hkDataClassDict* result;
    if (allocation != 0)
        result = hkDataClassDict_ctor(allocation, this, hkClass_getName(classInfo), hkClass_getDescribedVersion(classInfo));
    else
        result = 0;
    if (hkClass_getParent_hkClass(classInfo) != 0)
    {
        const hkClass* parentClass = hkClass_getParent_hkClass(classInfo);
        const char* parentName = hkClass_getName(parentClass);
        hkDataWorldDict::ObjectTracker* tracker = m_tracker;
        hkDataClassDict* found = parentName != 0 ? static_cast<hkDataClassDict*>(hkCachedHashMap_getWithDefault_hkStringMap(&tracker->m_classes.m_map, parentName, 0)) : 0;
        hkDataClassDict* parent = found ? found : static_cast<hkDataClassDict*>(wrapClass(*hkClass_getParent_hkClass(classInfo)));
        if (parent != 0)
            ++parent->m_count;
        hkDataClassImpl* oldParent = result->m_parent.m_pntr;
        if (oldParent != 0 && --oldParent->m_count == 0)
            reinterpret_cast<void (__fastcall *)(hkDataClassImpl*, int)>(oldParent->m_vtable[0])(oldParent, 1);
        result->m_parent.m_pntr = parent;
    }
    ++result->m_count;
    hkDataWorldDict_ObjectTracker_trackClass(m_tracker, result);
    int memberIndex = 0;
    if (hkClass_getNumDeclaredMembers(classInfo) > 0)
    {
        hkDataClassDict::Array* members = &result->m_memberInfo;
        hkClassMemberAccessor attrTypeName;
        hkClassMemberAccessor classAttrTypeName;
        for (;;)
        {
            const hkClassMember* member = hkClass_getDeclaredMember(classInfo, memberIndex);
            unsigned short memberFlags = member->getFlags().get();
            hkTypeManager::Type* type = m_typeManager.m_builtInTypes[1];
            if (((unsigned char)((unsigned int)memberFlags >> 10) & 1) == 0)
            {
                const hkClass* memberClass = hkClassMember_getClass(member);
                const char* typeName = 0;
                if (memberClass != 0)
                {
                    typeName = hkClass_getName(memberClass);
                    const void* attribute = hkClassMember_getAttribute(member, s_hkDataObjectTypeAttributeID);
                    if (attribute != 0)
                    {
                        hkClassMemberAccessor_ctor_hkVariant_char(&attrTypeName, attribute, string_1490);
                        typeName = *hkClassMemberAccessor_asCstring(&attrTypeName, 0);
                    }
                    else
                    {
                        attribute = hkClass_getAttribute(memberClass, s_hkDataObjectTypeAttributeID);
                        if (attribute != 0)
                        {
                            hkClassMemberAccessor_ctor_hkVariant_char(&classAttrTypeName, attribute, string_1490);
                            typeName = *hkClassMemberAccessor_asCstring(&classAttrTypeName, 0);
                        }
                    }
                }
                type = hkDataObjectUtil_getTypeFromMemberTypeClassName(&m_typeManager, member->getType(), member->getSubType(), typeName, hkClassMember_getCstyleArraySize(member));
            }
            const char* name = member->getName();
            hkCachedHashMap* tracker = reinterpret_cast<hkCachedHashMap*>(m_tracker);
            const char* cachedName;
            if (name != 0)
            {
                cachedName = static_cast<const char*>(hkCachedHashMap_getWithDefault_hkStringMap(&tracker[5], name, 0));
                if (cachedName == 0)
                {
                    cachedName = reinterpret_cast<const char*>(hkString_strDup_char(name));
                    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(&tracker[5], cachedName, reinterpret_cast<unsigned __int64>(cachedName));
                }
            }
            else
                cachedName = 0;
            if (members->m_size == (members->m_capacityAndFlags & 0x3FFFFFFF))
                hkArrayUtil_reserveMore(result->m_world->m_allocator, &members->m_data, 32);
            const char** cachedString = &members->m_data[members->m_size].m_name.m_cachedString;
            if (cachedString != 0)
            {
                cachedString[0] = cachedName;
                cachedString[1] = 0;
                cachedString[2] = reinterpret_cast<const char*>(type);
                cachedString[3] = 0;
            }
            ++members->m_size;
            ++memberIndex;
            if (memberIndex >= hkClass_getNumDeclaredMembers(&klass))
                return result;
        }
    }
    return result;
}
}   // namespace ns_hkDataWorldDict_wrapClass
