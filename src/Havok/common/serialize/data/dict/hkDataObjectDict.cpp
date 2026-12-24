// Functions of Havok/common/serialize/data/dict/hkDataObjectDict in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <limits.h>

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
extern "C" const char str_typeName[];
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
const hkClass* hkClass_getParent(const hkClass*);
const hkClassMember* hkClass_getDeclaredMember(const hkClass*, int);
int hkClass_getNumDeclaredMembers(const hkClass*);
const void* hkClass_getAttribute(const hkClass*, const char*);
const hkClass* hkClassMember_getClass(const hkClassMember*);
int hkClassMember_getCstyleArraySize(const hkClassMember*);
const void* hkClassMember_getAttribute(const hkClassMember*, const char*);
void* hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(void*, const char*, int);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(void*, const char*, unsigned __int64);
hkDataClassDict* hkDataClassDict_ctor(hkDataClassDict*, hkDataWorldDict*, const char*, int);
void hkDataWorldDict_ObjectTracker_trackClass(void*, hkDataClassDict*);
hkTypeManager::Type* hkDataObjectUtil_getTypeFromMemberTypeClassName(hkTypeManager*, int, int, const char*, int);
void hkClassMemberAccessor_ctor_hkVariant(hkClassMemberAccessor*, const void*, const char*);
const char** hkClassMemberAccessor_asCstring(hkClassMemberAccessor*, int);
void hkArrayUtil_reserveMore(hkMemoryAllocator*, void*, int);
__int64 hkString_strDup(const char*);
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
    if (hkClass_getParent(classInfo) != 0)
    {
        const hkClass* parentClass = hkClass_getParent(classInfo);
        const char* parentName = hkClass_getName(parentClass);
        hkDataWorldDict::ObjectTracker* tracker = m_tracker;
        hkDataClassDict* found = parentName != 0 ? static_cast<hkDataClassDict*>(hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(&tracker->m_classes.m_map, parentName, 0)) : 0;
        hkDataClassDict* parent = found ? found : static_cast<hkDataClassDict*>(wrapClass(*hkClass_getParent(classInfo)));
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
                        hkClassMemberAccessor_ctor_hkVariant(&attrTypeName, attribute, str_typeName);
                        typeName = *hkClassMemberAccessor_asCstring(&attrTypeName, 0);
                    }
                    else
                    {
                        attribute = hkClass_getAttribute(memberClass, s_hkDataObjectTypeAttributeID);
                        if (attribute != 0)
                        {
                            hkClassMemberAccessor_ctor_hkVariant(&classAttrTypeName, attribute, str_typeName);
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
                cachedName = static_cast<const char*>(hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(&tracker[5], name, 0));
                if (cachedName == 0)
                {
                    cachedName = reinterpret_cast<const char*>(hkString_strDup(name));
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

// @f4 0x1417cb140
namespace ns_hkDataWorldDict_renameClass {
// src: PC_PDB_2019 0x1417cb140
// hkDataWorldDict::renameClass, Havok/Common/Serialize/Data/Dict/hkDataObjectDict.cpp

typedef unsigned long long hkUint64;

class hkDataClassImpl {
public:
    virtual void unk00();
    virtual void unk08();
    virtual const char* getName() const;
};

class hkDataClass {
public:
    const char* getName() const { return m_impl->getName(); }

    hkDataClassImpl* m_impl;
};

class ObjectTracker;

class hkTypeManager {
public:
    void* unk00;
};

class hkDataWorldDict {
public:
    virtual void renameClass(hkDataClass& klass, char const* newName);

    void* m_unk08;
    ObjectTracker* m_tracker;
    void* m_allocator;
    hkTypeManager m_typeManager;
};

class ObjectTracker {
public:
    void* m_unk00;
    void* m_unk08;
    void* m_unk10;
    void* m_unk18;
    void* m_unk20;
    void* m_unk28;
    void* m_unk30;
    void* m_unk38;
    void* m_unk40;
    void* m_unk48;
    void* m_unk50;
    void* m_unk58;
    void* m_unk60;
    void* m_unk68;
    void* m_unk70;
    hkUint64 m_nameMap;
};

hkUint64 hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(void const* map, hkUint64 key, hkUint64 def);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(void* map, hkUint64 key, hkUint64 value);
char* hkString_strDup(char const* string);
void* hkTypeManager_getClass(void const* typeManager, char const* name);
void hkTypeManager_renameClass(void* typeManager, char const* oldName, char const* newName);
void hkDataWorldDict_ObjectTracker_retrackRenamedClass(ObjectTracker* tracker, char const* oldName, char const* newName);

void hkDataWorldDict::renameClass(hkDataClass& klass, char const* newName)
{
    char const* const oldName = klass.getName();
    ObjectTracker* tracker = m_tracker;
    char const* current;

    if (oldName)
    {
        current = (char const*)hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(&tracker->m_nameMap, (hkUint64)oldName, 0);
        if (!current)
        {
            current = hkString_strDup(oldName);
            hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(&tracker->m_nameMap, (hkUint64)current, (hkUint64)current);
        }
    }
    else
    {
        current = 0;
    }

    if (hkTypeManager_getClass(&m_typeManager, current))
    {
        hkTypeManager_renameClass(&m_typeManager, current, newName);
    }

    hkDataWorldDict_ObjectTracker_retrackRenamedClass(m_tracker, current, newName);
}
}   // namespace ns_hkDataWorldDict_renameClass

// @f4 0x1417cb200
namespace ns_hkDataWorldDict_removeClass {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0(int);
    virtual void vf1();
    virtual void* vf2(Object*);
    uint8_t pad8[0x4];
    int mc; // +0xc
};

struct Object3
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    uint8_t pad18[0x8];
    unsigned char m20; // +0x20
};

void hkDataWorldDict_ObjectTracker_untrackClass(void*, void*);
void hkTypeManager_removeClass(void*, void*);
void* hkTypeManager_getClass(void*, void*);

void hkDataWorldDict_removeClass(Object3* apArg1, Object* apArg2)
{
    void* result = apArg2->m0->vf2(apArg2);
    void* result2 = hkTypeManager_getClass(&apArg1->m20, result);
    if (result2 != 0)
    {
        hkTypeManager_removeClass(&apArg1->m20, result2);
    }
    Object2* value4 = apArg2->m0;
    apArg2->m0 = 0;
    hkDataWorldDict_ObjectTracker_untrackClass(apArg1->m10, value4);
    if (--value4->mc == 0)
    {
        value4->vf0(1);
    }
}
}   // namespace ns_hkDataWorldDict_removeClass

// @f4 0x1417cb280
namespace ns_hkDataWorldDict_setClassVersion {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};


void* hkDataWorldDict_setClassVersion(void* apArg1, Object* apArg2, int apArg3)
{
    void* value = apArg2->m0;
    apArg2->m0->m20 = apArg3;
    return value;
}
}   // namespace ns_hkDataWorldDict_setClassVersion

// @f4 0x1417cb290
namespace ns_hkDataWorldDict_setClassParent {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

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
    virtual void* vf4(Object*, void*);
    uint8_t pad8[0x20];
    Object5* m28; // +0x28
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};

struct Object5
{
    virtual void vf0(int);
    uint8_t pad8[0x4];
    int mc; // +0xc
};

struct Object6
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkDataWorldDict_ObjectTracker_retrackDerivedClass(void*, void*, void*);

void hkDataWorldDict_setClassParent(Object6* apArg1, Object* apArg2, Object3* apArg3)
{
    void* result = apArg2->m0->vf4(apArg2, apArg3);
    void* value4 = apArg3->m0;
    Object2* value5 = apArg2->m0;
    if (apArg3->m0 != 0)
    {
        void* value2 = apArg3->m0;
        void* value3 = apArg2->m0;
        ++apArg3->m0->mc;
        value4 = value2;
        value5 = (Object2*)value3;
    }
    if (value5->m28 != 0)
    {
        Object5* value6 = value5->m28;
        if (--value5->m28->mc == 0)
        {
            value6->vf0(1);
        }
    }
    value5->m28 = (Object5*)value4;
    hkDataWorldDict_ObjectTracker_retrackDerivedClass(apArg1->m10, result, apArg2->m0);
}
}   // namespace ns_hkDataWorldDict_setClassParent

// @f4 0x1417cb320
namespace ns_hkDataWorldDict_addClassMember {
struct Result
{
    uint64_t unk00;
};

struct LookupContainer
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

struct Outer
{
    uint64_t unk00;
    uint64_t unk08;
    LookupContainer* unk10;
};

struct TargetObject
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual int unk40(void* arg) = 0;
};

struct LocalValue
{
    uint64_t value;
};

Result* hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(uint64_t* entry, void* arg, int flags);
Result* hkString_strDup(void* arg);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(uint64_t* entry, Result* first, Result* second);
void hkDataClassDict_removeMember(TargetObject* object, LocalValue* local, Result* result);
void hkDataClassDict_addMember(TargetObject* object, Result* result, void* arg4, void* arg5);

void hkDataWorldDict_addClassMember(Outer* outer, TargetObject** objectHolder, void* arg3, void* arg4, void* arg5)
{
    TargetObject* object = *objectHolder;
    LookupContainer* container = outer->unk10;
    Result* result;

    if (arg3 != 0) {
        result = hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(&container->unk78, arg3, 0);
        if (result == nullptr) {
            result = hkString_strDup(arg3);
            hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(&container->unk78, result, result);
        }
    } else {
        result = nullptr;
    }

    if (object->unk40(arg3) != -1) {
        LocalValue local;
        hkDataClassDict_removeMember(object, &local, result);
    }

    hkDataClassDict_addMember(object, result, arg4, arg5);
}
}   // namespace ns_hkDataWorldDict_addClassMember

// @f4 0x1417cb9f0
namespace ns_hkDataWorldDict_setClassMemberDefault {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

struct Object4
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
    int m48; // +0x48
};

struct Object5
{
    void* m0; // +0x0
};

void* hkString_strDup(void*);
void* hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(void*, void*, int, void*);
void* hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(void*, void*, void*);

void* hkDataWorldDict_setClassMemberDefault(Object2* apArg1, Object* apArg2, void* apArg3, void* apArg4)
{
    Object3* tracker = apArg1->m10;
    void* arg2Value = (&apArg2->m0)[0];
    void* result2;
    void* value7;
    void* result;
    Object4* value11;
    void* value19;
    void* value10;
    if (apArg3)
    {
        result = hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(&tracker->m78, apArg3, 0, apArg4);
        if (result != 0)
        {
            value10 = result;
            value11 = (Object4*)arg2Value;
            goto L_61;
        }
        result2 = hkString_strDup(apArg3);
        hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(&tracker->m78, result2, result2);
        value7 = result2;
    }
    else
    {
        value7 = 0;
    }
    value10 = value7;
    value11 = (Object4*)arg2Value;
    L_61: ;
    int value18;
    for (value18 = value11->m48 - 1; value18 >= 0; --value18)
    {
        if (*(void**)((uint8_t*)value11->m40 + ((__int64)value18 << 5)) == value10)
            goto L_93;
    }
    value18 = -1;
    L_93: ;
    value19 = (&value11->m40)[0];
    (*(void**)((uint8_t*)value11->m40 + ((__int64)value18 << 5) + 0x18)) = apArg4;
    return value19;
}
}   // namespace ns_hkDataWorldDict_setClassMemberDefault

// @f4 0x1417cbab0
namespace ns_hkDataWorldDict_findObject {
int64_t * hkDataWorldDict_findObject(uint64_t argument1,int64_t *argument2,int64_t *argument3)
{
  int64_t value1;

  value1 = *argument3;
  *argument2 = value1;
  if (value1 != 0) {
    *(short *)(value1 + 8) = *(short *)(value1 + 8) + 1;
    *(int *)(value1 + 0xc) = *(int *)(value1 + 0xc) + 1;
  }
  return argument2;
}
}   // namespace ns_hkDataWorldDict_findObject

// @f4 0x1417cbad0
namespace ns_hkDataWorldDict_castObject {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkDataWorldDict_ObjectTracker_retractCastedObject(void*, void*, void*);

void hkDataWorldDict_castObject(Object3* apArg1, Object2* apArg2, Object* apArg3)
{
    hkDataWorldDict_ObjectTracker_retractCastedObject(apArg1->m10, apArg2->m0, apArg3->m0);
}
}   // namespace ns_hkDataWorldDict_castObject

// @f4 0x1417cbaf0
namespace ns_hkDataWorldDict_findObjectsByBaseClass {
struct OutArray {
    void* data;
    int size;
    int capacity;
};

// src: PC_PDB_2019 0x1417cbaf0 (hkDataWorldDict::findObjectsByExactClass; name unverified)
extern "C" void hkDataWorldDict_ObjectTracker_findTrackedObjectsByBase(void* tracker, const char* className, int a, int b, OutArray* out);

void hkDataWorldDict_findObjectsByBaseClass(void* self, const char* className, OutArray* out)
{
    void* tracker = *(void**)((char*)self + 0x10);
    out->size = 0;
    hkDataWorldDict_ObjectTracker_findTrackedObjectsByBase(tracker, className, 1, 1, out);
}
}   // namespace ns_hkDataWorldDict_findObjectsByBaseClass

// @f4 0x1417cbb20
namespace ns_hkDataWorldDict_findObjectsByExactClass {
struct ObjectTracker {
    unsigned long long opaque;
};

struct DataArray {
    void* data;   // +0x00
    int count;    // +0x08
};

struct DataWorldDict {
    unsigned long long pad00;  // +0x00
    unsigned long long pad08;  // +0x08
    ObjectTracker* m_tracker;  // +0x10
};

extern void hkDataWorldDict_ObjectTracker_findTrackedObjectsByBase(ObjectTracker* tracker, const char* className,
                          int zero, int one, DataArray* objectsOut);

// src: PC_PDB_2019 0x1417cbb20
void hkDataWorldDict_findObjectsByExactClass(const DataWorldDict* self, const char* className,
                   DataArray* objectsOut)
{
    ObjectTracker* tracker = self->m_tracker;
    DataArray* out = objectsOut;
    out->count = 0;
    hkDataWorldDict_ObjectTracker_findTrackedObjectsByBase(tracker, className, 0, 1, out);
}
}   // namespace ns_hkDataWorldDict_findObjectsByExactClass

// @f4 0x1417cbb50
namespace ns_hkDataArrayDict_create {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Creates the dictionary-world array implementation that stores elements of a given type.

extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int32_t numBytes);
};

// Per-thread allocator set: the stack allocator object, then the temp and heap allocators.
struct hkMemoryRouter
{
    char stackAllocator[0x50];
    hkMemoryAllocator* temp;
    hkMemoryAllocator* heap;
};

inline void* AllocateBlock(int32_t numBytes)
{
    hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    return router->heap->BlockAlloc(numBytes);
}

enum SubType
{
    kSubType_Void = 0,
    kSubType_Invalid = 1,
    kSubType_Byte = 2,
    kSubType_Real = 3,
    kSubType_Int = 4,
    kSubType_Cstring = 5,
    kSubType_Class = 6,
    kSubType_Pointer = 7,
    kSubType_Array = 8,
    kSubType_Tuple = 9
};

struct DataType
{
    int32_t subType;
    DataType* parent;
};

int32_t hkTypeManager_Type_getTupleSize(const DataType* type);
const char* hkTypeManager_Type_getTypeName(const DataType* type);

class hkDataClassImpl;
class hkDataObjectImpl;

class hkDataWorldDict
{
public:
    virtual ~hkDataWorldDict();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual hkDataClassImpl* FindClass(const char* name);
};

template <typename T>
struct hkArray
{
    T* data;
    int32_t size;
    int32_t capacityAndFlags;

    hkArray() : data(0), size(0), capacityAndFlags(0x80000000) {}
};

class hkDataRefCounted
{
public:
    hkDataRefCounted() : memSizeAndRefCount(0xffff0000), externalCount(0) {}
    virtual ~hkDataRefCounted();

    uint32_t memSizeAndRefCount;
    int32_t externalCount;
};

class hkDataArrayImpl : public hkDataRefCounted
{
public:
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void SetSize(int32_t size);
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void SetArray(int32_t index, hkDataArrayImpl* value);
};

template <typename T>
struct BasicArrayImplementation : public hkDataArrayImpl
{
    BasicArrayImplementation(hkDataWorldDict* world, const DataType* type) : world(world), type(type) {}

    hkArray<T> values;
    hkDataWorldDict* world;
    const DataType* type;
};

struct ArrayArrayImplementation : public BasicArrayImplementation<hkDataArrayImpl*>
{
    ArrayArrayImplementation(hkDataWorldDict* world, const DataType* type) : BasicArrayImplementation(world, type) {}
};

struct ByteArrayImplementation : public BasicArrayImplementation<unsigned char>
{
    ByteArrayImplementation(hkDataWorldDict* world, const DataType* type) : BasicArrayImplementation(world, type) {}
};

struct RealArrayImplementation : public BasicArrayImplementation<float>
{
    RealArrayImplementation(hkDataWorldDict* world, const DataType* type) : BasicArrayImplementation(world, type) {}
};

struct CstringArrayImplementation : public BasicArrayImplementation<char*>
{
    CstringArrayImplementation(hkDataWorldDict* world, const DataType* type) : BasicArrayImplementation(world, type) {}
};

struct PointerArrayImplementation : public BasicArrayImplementation<hkDataObjectImpl*>
{
    PointerArrayImplementation(hkDataWorldDict* world, const DataType* type) : BasicArrayImplementation(world, type) {}
};

struct VecArrayImplementation : public hkDataArrayImpl
{
    VecArrayImplementation(hkDataWorldDict* world, const DataType* type) : world(world), type(type) {}

    hkArray<float> values;
    hkDataWorldDict* world;
    const DataType* type;
};

struct VariableIntArrayImplementation : public hkDataArrayImpl
{
    VariableIntArrayImplementation(hkDataWorldDict* world) : world(world), lastIndex(0), wide(false) {}

    hkDataWorldDict* world;
    int32_t lastIndex;
    hkArray<int32_t> narrowValues;
    hkArray<int64_t> wideValues;
    bool wide;
};

hkDataArrayImpl* ArrayOfTuplesImplementation_ctor(void* memory, hkDataWorldDict* world, hkDataArrayImpl* elements, int32_t tupleSize);
hkDataArrayImpl* StructArrayImplementation_ctor(void* memory, hkDataWorldDict* world, const DataType* type, hkDataClassImpl* klass,
                               int32_t size);

hkDataArrayImpl* hkDataArrayDict_create(hkDataWorldDict* world, const DataType* type, int32_t size)
{
    switch (type->subType)
    {
    case kSubType_Array:
    {
        void* memory = AllocateBlock(sizeof(ArrayArrayImplementation));
        ArrayArrayImplementation* arrays = memory ? new (memory) ArrayArrayImplementation(world, type) : 0;
        arrays->SetSize(size);
        for (int32_t i = 0; i < size; ++i)
        {
            hkDataArrayImpl* element = hkDataArrayDict_create(world, type->parent, 0);
            arrays->SetArray(i, element);
        }
        return arrays;
    }
    case kSubType_Tuple:
    {
        const DataType* elementType = type->parent;
        if (elementType->subType == kSubType_Real)
        {
            void* memory = AllocateBlock(sizeof(VecArrayImplementation));
            return memory ? new (memory) VecArrayImplementation(world, type) : 0;
        }
        hkDataArrayImpl* elements = hkDataArrayDict_create(world, elementType, 0);
        void* memory = AllocateBlock(0x30);
        return memory ? ArrayOfTuplesImplementation_ctor(memory, world, elements, hkTypeManager_Type_getTupleSize(type)) : 0;
    }
    case kSubType_Int:
    {
        void* memory = AllocateBlock(sizeof(VariableIntArrayImplementation));
        return memory ? new (memory) VariableIntArrayImplementation(world) : 0;
    }
    case kSubType_Cstring:
    {
        void* memory = AllocateBlock(sizeof(CstringArrayImplementation));
        return memory ? new (memory) CstringArrayImplementation(world, type) : 0;
    }
    case kSubType_Real:
    {
        void* memory = AllocateBlock(sizeof(RealArrayImplementation));
        return memory ? new (memory) RealArrayImplementation(world, type) : 0;
    }
    case kSubType_Byte:
    {
        void* memory = AllocateBlock(sizeof(ByteArrayImplementation));
        return memory ? new (memory) ByteArrayImplementation(world, type) : 0;
    }
    case kSubType_Pointer:
    {
        const DataType* targetType = type->parent;
        if (hkTypeManager_Type_getTypeName(targetType) && !world->FindClass(hkTypeManager_Type_getTypeName(targetType)))
            return 0;
        void* memory = AllocateBlock(sizeof(PointerArrayImplementation));
        return memory ? new (memory) PointerArrayImplementation(world, type) : 0;
    }
    case kSubType_Class:
    {
        hkDataClassImpl* klass = world->FindClass(hkTypeManager_Type_getTypeName(type));
        if (!klass)
            return 0;
        void* memory = AllocateBlock(0x40);
        return memory ? StructArrayImplementation_ctor(memory, world, type, klass, size) : 0;
    }
    }
    return 0;
}
}   // namespace ns_hkDataArrayDict_create

// @f4 0x1417cbf70
namespace ns_hkRealArrayImplementation_getReals {
uint64_t hkRealArrayImplementation_getReals(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x18);
    if (!(static_cast<int32_t>(value1) < static_cast<int32_t>(static_cast<uint32_t>(arg2)))) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        return value2;
    }
    return static_cast<uint64_t>(0);
}
}   // namespace ns_hkRealArrayImplementation_getReals

// @f4 0x1417cc7f0
namespace ns_hkMemoryAllocator_bufAlloc_hkDataClass_MemberInfo {
struct Object {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int* value);
};

void* hkMemoryAllocator_bufAlloc_hkDataClass_MemberInfo(Object* object, uint32_t& value)
{
    int scaled = value << 5;
    void* result = object->unknown018(&scaled);
    value = scaled / 32;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkDataClass_MemberInfo

// @f4 0x1417ccbf0
namespace ns_hkAllocateStack_hkDataClassDict {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* allocateFromNewSlab(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void slowBlockFree(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return allocateFromNewSlab(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// src: RTTI (class key)
class hkDataClassDict;

// Takes numElements Ts from the thread's Havok stack allocator; what names the use.  src: modding community (Buffout 4 PDB)
template <>
hkDataClassDict** hkAllocateStack<hkDataClassDict*>(int numElements, const char* what)
{
    return hkAllocateStackInline<hkDataClassDict*>(numElements);
}
}   // namespace ns_hkAllocateStack_hkDataClassDict

// @f4 0x1417ccc40
namespace ns_hkAllocateStack_hkDataObjectDict {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* allocateFromNewSlab(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void slowBlockFree(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return allocateFromNewSlab(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// src: RTTI (class key)
class hkDataObjectDict;

// Takes numElements Ts from the thread's Havok stack allocator; what names the use.  src: modding community (Buffout 4 PDB)
template <>
hkDataObjectDict** hkAllocateStack<hkDataObjectDict*>(int numElements, const char* what)
{
    return hkAllocateStackInline<hkDataObjectDict*>(numElements);
}
}   // namespace ns_hkAllocateStack_hkDataObjectDict

// @f4 0x1417ccc90
namespace ns_hkDeallocateStack_hkDataClassDict {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void slowBlockFree(void* block, int numBytes);

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    uint8_t pad20[0x8];
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// src: RTTI (class key)
class hkDataClassDict;

// Frees numElements Ts taken from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
void hkDeallocateStack(T* elements, int numElements);

template <>
void hkDeallocateStack<hkDataClassDict*>(hkDataClassDict** elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(hkDataClassDict*)) + 127) & ~127;
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator.blockFree(elements, numBytes);
}
}   // namespace ns_hkDeallocateStack_hkDataClassDict

// @f4 0x1417ccd00
namespace ns_hkDeallocateStack_hkDataObjectDict {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void slowBlockFree(void* block, int numBytes);

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    uint8_t pad20[0x8];
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// src: RTTI (class key)
class hkDataObjectDict;

// Frees numElements Ts taken from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
void hkDeallocateStack(T* elements, int numElements);

template <>
void hkDeallocateStack<hkDataObjectDict*>(hkDataObjectDict** elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(hkDataObjectDict*)) + 127) & ~127;
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator.blockFree(elements, numBytes);
}
}   // namespace ns_hkDeallocateStack_hkDataObjectDict

// @f4 0x1417cd200
namespace ns_hkLocalArray_hkDataClassDict_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

struct ScratchAllocator
{
    void* dispatch;
    void* slab;
    int32_t maximumInlineSize;
    uintptr_t cursor;
    uintptr_t limit;
};

void* hkLifoAllocator_allocateFromNewSlab(ScratchAllocator* allocator, int32_t bytes);

inline void* AllocateScratch(uint32_t count)
{
    ScratchAllocator* allocator = static_cast<ScratchAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    const int32_t bytes = (count * sizeof(void*) + 127u) & ~127u;
    const uintptr_t cursor = allocator->cursor;
    const uintptr_t next = cursor + bytes;
    if (bytes > allocator->maximumInlineSize || next > allocator->limit)
        return hkLifoAllocator_allocateFromNewSlab(allocator, bytes);
    allocator->cursor = next;
    return reinterpret_cast<void*>(cursor);
}

struct ScratchArray
{
    void* data;
    uint32_t size;
    int32_t capacityAndFlags;
    void* allocation;
    uint32_t initialCapacity;
};

ScratchArray* hkLocalArray_hkDataClassDict_ctor(ScratchArray* array, int32_t capacity)
{
    const int32_t externalStorage = INT32_MIN;
    array->capacityAndFlags = externalStorage;
    array->initialCapacity = capacity;
    array->data = 0;
    array->size = 0;

    void* storage = capacity ? AllocateScratch(capacity) : 0;
    array->data = storage;
    array->allocation = storage;
    array->capacityAndFlags = capacity | externalStorage;
    return array;
}
}   // namespace ns_hkLocalArray_hkDataClassDict_ctor

// @f4 0x1417cd290
namespace ns_hkLocalArray_hkDataObjectDict_ctor {
extern void* (__stdcall *imp_TlsGetValue)(unsigned long idx);
extern unsigned long hkMemoryRouter_s_memoryRouter;

struct ScratchHeap {
    char pad[0x10];
    int limit;
    char* cursor;
    char* end;
};

void* hkLifoAllocator_allocateFromNewSlab(ScratchHeap* heap, int size);

enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

struct ScratchArray {
    void* data;
    int size;
    int capacityAndFlags;
    void* data2;
    int count;
};

ScratchArray* hkLocalArray_hkDataObjectDict_ctor(ScratchArray* t, int n) {
    t->capacityAndFlags = DONT_DEALLOCATE_FLAG;
    t->count = n;
    t->data = 0;
    t->size = 0;
    void* mem = 0;
    if (n != 0) {
        ScratchHeap* heap = (ScratchHeap*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
        int bytes = (n * 8 + 0x7f) & ~0x7f;
        char* newCursor = heap->cursor + bytes;
        if (bytes <= heap->limit && newCursor <= heap->end) {
            mem = heap->cursor;
            heap->cursor = newCursor;
        } else {
            mem = hkLifoAllocator_allocateFromNewSlab(heap, bytes);
        }
    }
    t->data = mem;
    t->data2 = mem;
    t->capacityAndFlags = n | DONT_DEALLOCATE_FLAG;
    return t;
}
}   // namespace ns_hkLocalArray_hkDataObjectDict_ctor

// @f4 0x1417cd450
namespace ns_hkStringMap_char_hkContainerHeapAllocator_ctor_hkDataObjectDict {
// An empty tag passed by value.
struct Tag {
};
struct Object {
    Object* hkStringMap_char_hkContainerHeapAllocator_ctor();
};
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(Object* object, Tag tag);

Object* Object::hkStringMap_char_hkContainerHeapAllocator_ctor()
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(this, Tag());
    return this;
}
}   // namespace ns_hkStringMap_char_hkContainerHeapAllocator_ctor_hkDataObjectDict

// @f4 0x1417cd470
namespace ns_hkStringMap_InternedStringRefCounted_hkContainerHeapAllocator_ctor {
// An empty tag passed by value.
struct Tag {
};
struct Object {
    Object* hkStringMap_InternedStringRefCounted_hkContainerHeapAllocator_ctor();
};
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(Object* object, Tag tag);

Object* Object::hkStringMap_InternedStringRefCounted_hkContainerHeapAllocator_ctor()
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(this, Tag());
    return this;
}
}   // namespace ns_hkStringMap_InternedStringRefCounted_hkContainerHeapAllocator_ctor

// @f4 0x1417cd490
namespace ns_hkStringMap_hkDataClassDict_hkContainerHeapAllocator_ctor {
// An empty tag passed by value.
struct Tag {
};
struct Object {
    Object* hkStringMap_hkDataClassDict_hkContainerHeapAllocator_ctor();
};
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(Object* object, Tag tag);

Object* Object::hkStringMap_hkDataClassDict_hkContainerHeapAllocator_ctor()
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(this, Tag());
    return this;
}
}   // namespace ns_hkStringMap_hkDataClassDict_hkContainerHeapAllocator_ctor

// @f4 0x1417cd4e0
namespace ns_ArrayOfTuplesImplementation_ctor {
// ArrayOfTuplesImplementation_ctor: 54 bytes.
// Real name (PC_PDB_2019): ArrayOfTuplesImplementation::ArrayOfTuplesImplementation
// Declaration: ArrayOfTuplesImplementation::ArrayOfTuplesImplementation(hkDataWorldDict* world, hkDataArrayImpl* arr, int tc)
// Decorated: ??0ArrayOfTuplesImplementation@@QEAA@PEAVhkDataWorldDict@@PEAVhkDataArrayImpl@@H@Z
// Original source file: Havok/Common/Serialize/Data/Dict/hkDataObjectDict.cpp
// Tag it: // src: PC_PDB_2019 0x1417cd4e0   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x1417cd4e0` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`

// src: PC_PDB_2019 0x1417cd4e0

class hkDataWorldDict;

class hkDataRefCounted
{
public:
    hkDataRefCounted() : m_externalCount(0), m_memSize(0xffff), m_count(0) {}
    virtual ~hkDataRefCounted() {}

    void addReference() const { ++m_count; }

    unsigned short m_externalCount;
    unsigned short m_memSize;
    mutable int m_count;
};

class hkDataArrayImpl : public hkDataRefCounted
{
public:
    virtual ~hkDataArrayImpl() {}
};

struct ArrayOfTuplesImplementation : public hkDataArrayImpl
{
    ArrayOfTuplesImplementation(hkDataWorldDict* world, hkDataArrayImpl* arr, int tc);
    virtual ~ArrayOfTuplesImplementation();

    hkDataWorldDict* m_world;
    hkDataArrayImpl* m_impl;
    int m_tupleCount;
    ArrayOfTuplesImplementation* m_swizzle;
};

ArrayOfTuplesImplementation::ArrayOfTuplesImplementation(hkDataWorldDict* world, hkDataArrayImpl* arr, int tc) :
    m_world(world), m_impl(arr), m_tupleCount(tc), m_swizzle(0)
{
    if (m_impl)
        m_impl->addReference();
}
}   // namespace ns_ArrayOfTuplesImplementation_ctor

// @f4 0x1417cd520
namespace ns_ByteArrayImplementation_ctor {
struct Cinfo;

struct Cinfo
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    int mc; // +0xc
    void* m10; // +0x10
    int m18; // +0x18
    unsigned int m1c; // +0x1c
    void* m20; // +0x20
    void* m28; // +0x28
};

extern unsigned char ByteArrayImplementation_vftable[];

Cinfo* ByteArrayImplementation_ctor(Cinfo* apThis, void* apArg1, void* apArg2)
{
    apThis->m8 = 0xffff0000;
    apThis->mc = 0;
    apThis->m10 = 0;
    apThis->m18 = 0;
    (&apThis->m1c)[0] = 0x80000000;
    apThis->m20 = apArg1;
    apThis->m0 = ByteArrayImplementation_vftable;
    apThis->m28 = apArg2;
    return apThis;
}
}   // namespace ns_ByteArrayImplementation_ctor

// @f4 0x1417cd550
namespace ns_hkDataClass_Cinfo_ctor {
struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
	unsigned int u20;
	unsigned int u24;
};


Object* hkDataClass_Cinfo_ctor(Object* apThis)
{
	apThis->u24 = 0x80000000;
	apThis->u18 = 0;
	apThis->u20 = 0;
	return apThis;
}
}   // namespace ns_hkDataClass_Cinfo_ctor

// @f4 0x1417cd570
namespace ns_CstringArrayImplementation_ctor {
extern uint8_t CstringArrayImplementation_vftable[];

uint64_t * CstringArrayImplementation_ctor(uint64_t *argument1,uint64_t argument2,uint64_t argument3)
{
  *(uint32_t *)(argument1 + 1) = 0xffff0000;
  *(uint32_t *)((int64_t)argument1 + 0xc) = 0;
  argument1[2] = 0;
  *(uint32_t *)(argument1 + 3) = 0;
  *(uint32_t *)((int64_t)argument1 + 0x1c) = 0x80000000;
  argument1[4] = argument2;
  ((void **)argument1)[0] = (void *)&CstringArrayImplementation_vftable;
  argument1[5] = argument3;
  return argument1;
}
}   // namespace ns_CstringArrayImplementation_ctor

// @f4 0x1417cd5a0
namespace ns_InternedString_ctor_char {
void* InternedString_ctor_char(void** self, void* value) { *self = value; return self; }
}   // namespace ns_InternedString_ctor_char

// @f4 0x1417cd5b0
namespace ns_InternedString_ctor_hkDataObjectDict {
struct Pointer {
    void* ptr;
};

Pointer* InternedString_ctor_hkDataObjectDict(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_InternedString_ctor_hkDataObjectDict

// @f4 0x1417cd5c0
namespace ns_InternedStringHandle_ctor_hkDataObjectDict {
class Shared
{
public:
    char pad00[8];
    union
    {
        volatile long state;        // 0x08
        struct
        {
            uint16_t count;
            uint16_t extra;
        };
    };

    void AddRef() throw()
    {
        if (extra)
        {
            long old, desired;
            do
            {
                old = state;
                desired = old ^ (((old + 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange(&state, desired, old) != old);
        }
    }
};

struct Ref
{
    Shared* object;
};

Ref* InternedStringHandle_ctor_hkDataObjectDict(Ref* self, Ref* other)
{
    Shared* p = other->object;
    if (p)
        p->AddRef();
    self->object = other->object;
    return self;
}
}   // namespace ns_InternedStringHandle_ctor_hkDataObjectDict

// @f4 0x1417cd600
namespace ns_InternedStringHandle_ctor_hkDataObjectDict_2 {
// src: PC_PDB_2019 0x1417cd600
// `anonymous namespace'::InternedStringHandle::InternedStringHandle()

extern "C" {
    extern short InternedNullRefCounted_at_a;
    extern long InternedNullRefCounted_m_memSizeAndRefCount;
    extern char InternedNullRefCounted[];
}

struct InternedStringRefCounted
{
    void* vftable;      // +0x0
    union {
        long refCount;  // +0x8
        struct { short countLo; short flagsHi; };  // +0x8 / +0xa
    };
};

namespace {
struct InternedStringHandle
{
    InternedStringRefCounted* m_ptr;
    InternedStringHandle();
};

InternedStringHandle::InternedStringHandle()
{
    m_ptr = 0;
    if (InternedNullRefCounted_at_a)
    {
        long old, n;
        do {
            old = InternedNullRefCounted_m_memSizeAndRefCount;
            long t = (old + 1) ^ old;
            n = (t & 0xffff) ^ old;
        } while (_InterlockedCompareExchange(&InternedNullRefCounted_m_memSizeAndRefCount, n, old) != old);
    }
    InternedStringRefCounted* p = m_ptr;
    if (p && p->flagsHi)
    {
        long old, n;
        do {
            old = p->refCount;
            long t = (old - 1) ^ old;
            n = (t & 0xffff) ^ old;
        } while (_InterlockedCompareExchange(&p->refCount, n, old) != old);
        if ((short)n == 0)
        {
            typedef void (*Fn)(void*);
            Fn* vt = *(Fn**)p;
            vt[3](p);
        }
    }
    m_ptr = (InternedStringRefCounted*)InternedNullRefCounted;
}
}
}   // namespace ns_InternedStringHandle_ctor_hkDataObjectDict_2

// @f4 0x1417cda10
namespace ns_hkDataClassDict_ctor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    int mc; // +0xc
    void* m10; // +0x10
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    int m20; // +0x20
    uint8_t pad24[0x4];
    void* m28; // +0x28
    void* m30; // +0x30
    int m38; // +0x38
    int m3c; // +0x3c
    void* m40; // +0x40
    uint32_t m48; // +0x48
    uint32_t m4c; // +0x4c
    void* __restrict m50; // +0x50
    int m58; // +0x58
    unsigned int m5c; // +0x5c
};

struct Object2
{
    uint8_t pad0[0x10];
    void* __restrict m10; // +0x10
};

extern unsigned char hkDataClassDict_vftable[];
void hkDataWorldDict_ObjectTracker_internClassNameHandle(void*, void*, void*, int) throw();
void* hkDataClassDict_ctor(Object* apArg1, Object2* apArg2, void* apArg3, uint32_t apArg4)
{
    apArg1->m8 = 0xffff0000;
    apArg1->mc = 0;
    apArg1->m0 = hkDataClassDict_vftable;
    apArg1->m10 = apArg2;
    auto t1 = apArg2->m10;
    hkDataWorldDict_ObjectTracker_internClassNameHandle(((t1)), &apArg1->m18, apArg3, apArg4);
    apArg1->m20 = apArg4;
    apArg1->m28 = 0;
    apArg1->m30 = 0;
    apArg1->m38 = 0;
    (&apArg1->m3c)[0] = 0x80000000;
    apArg1->m40 = 0;
    (&apArg1->m48)[0] = 0;
    (&apArg1->m4c)[0] = 0x80000000;
    apArg1->m50 = 0;
    apArg1->m58 = 0;
    apArg1->m5c = 0x80000000;
    return apArg1;
}
}   // namespace ns_hkDataClassDict_ctor

// @f4 0x1417cdb90
namespace ns_BasicArrayImplementation_unsigned_char_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* __restrict m0; // +0x0
    bool pad8[0x8];
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[24];
    Object3* __restrict m18; // +0x18
};

struct Object3
{
    virtual void vf1() throw();
    virtual void vf0() throw();
    virtual void vf2();
    virtual void vf3() throw();
    virtual void vf4(void*, unsigned int);
};

extern bool hkDataRefCounted_vftable[];
extern unsigned char BasicArrayImplementation_unsigned_char_vftable[];

void* BasicArrayImplementation_unsigned_char_dtor(Object* apArg1)
{
    apArg1->m0 = BasicArrayImplementation_unsigned_char_vftable;
    int value2;
    Object3* value3;
    value3 = apArg1->m20->m18;
    value2 = (&apArg1->m1c)[0];
    (&apArg1->m18)[0] = 0;
    if (0 <= value2)
    {
        value3->vf4((apArg1->m10), value2 & 0x3fffffff);
    }
    apArg1->m10 = 0;
    apArg1->m1c = 0x80000000;
    (&apArg1->m0)[0] = hkDataRefCounted_vftable;
    return hkDataRefCounted_vftable;
}
}   // namespace ns_BasicArrayImplementation_unsigned_char_dtor

// @f4 0x1417cdcb0
namespace ns_BasicArrayImplementation_hkDataArrayImpl_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x18];
    Object3* m18; // +0x18
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3() throw();
    virtual void* vf4(void*, int);
};

extern unsigned char hkDataRefCounted_vftable[];
extern unsigned char BasicArrayImplementation_hkDataArrayImpl_vftable[];

void* BasicArrayImplementation_hkDataArrayImpl_dtor(Object* apArg1)
{
    apArg1->m0 = BasicArrayImplementation_hkDataArrayImpl_vftable;
    Object3* value3 = apArg1->m20->m18;
    int value2 = (&apArg1->m1c)[0];
    (&apArg1->m18)[0] = 0;
    if (value2 >= 0)
    {
        auto t1 = apArg1->m10;
        value3->vf4(t1, 8 * (value2 & 0x3fffffff));
    }
    apArg1->m10 = 0;
    apArg1->m1c = 0x80000000;
    apArg1->m0 = hkDataRefCounted_vftable;
    return hkDataRefCounted_vftable;
}
}   // namespace ns_BasicArrayImplementation_hkDataArrayImpl_dtor

// @f4 0x1417cdd10
namespace ns_BasicArrayImplementation_hkDataObjectImpl_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x18];
    Object3* m18; // +0x18
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3() throw();
    virtual void* vf4(void*, int);
};

extern unsigned char hkDataRefCounted_vftable[];
extern unsigned char BasicArrayImplementation_hkDataObjectImpl_vftable[];

void* BasicArrayImplementation_hkDataObjectImpl_dtor(Object* apArg1)
{
    apArg1->m0 = BasicArrayImplementation_hkDataObjectImpl_vftable;
    Object3* value3 = apArg1->m20->m18;
    int value2 = (&apArg1->m1c)[0];
    (&apArg1->m18)[0] = 0;
    if (value2 >= 0)
    {
        auto t1 = apArg1->m10;
        value3->vf4(t1, 8 * (value2 & 0x3fffffff));
    }
    apArg1->m10 = 0;
    apArg1->m1c = 0x80000000;
    apArg1->m0 = hkDataRefCounted_vftable;
    return hkDataRefCounted_vftable;
}
}   // namespace ns_BasicArrayImplementation_hkDataObjectImpl_dtor

// @f4 0x1417cdd70
namespace ns_hkArray_hkDataArrayImpl_hkContainerTempAllocator_dtor {
extern unsigned __int64 hkContainerTempAllocator_s_alloc;

// Havok array: data buffer, element count, capacity/flags word.
struct HkArrayDataArrayImpl
{
    void* m_data;             // 0x0
    int m_size;               // 0x8
    int m_capacityAndFlags;   // 0xc
};

struct HkContainerTempAllocatorVtable
{
    void* reserved[4];        // 0x00 .. 0x1f
    void (*bufFree)(void* allocator, void* data, unsigned int byteCount); // 0x20
};

// hkArray<hkDataArrayImpl *, hkContainerTempAllocator>::~hkArray  // src: PDB 1.10.155
void hkArray_hkDataArrayImpl_hkContainerTempAllocator_dtor(HkArrayDataArrayImpl* array)
{
    int capacityAndFlags = array->m_capacityAndFlags;
    array->m_size = 0;
    if (capacityAndFlags >= 0)
    {
        ((HkContainerTempAllocatorVtable*)hkContainerTempAllocator_s_alloc)->bufFree(
            &hkContainerTempAllocator_s_alloc, array->m_data, (capacityAndFlags & 0x3fffffff) * 8);
        array->m_data = nullptr;
        array->m_capacityAndFlags = 0x80000000;
    }
    else
    {
        array->m_data = nullptr;
        array->m_capacityAndFlags = 0x80000000;
    }
}
}   // namespace ns_hkArray_hkDataArrayImpl_hkContainerTempAllocator_dtor

// @f4 0x1417cddd0
namespace ns_hkArray_hkDataClassDict_hkContainerHeapAllocator_dtor {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_hkDataClassDict_hkContainerHeapAllocator_dtor();
};

void BufferStub::hkArray_hkDataClassDict_hkContainerHeapAllocator_dtor()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace ns_hkArray_hkDataClassDict_hkContainerHeapAllocator_dtor

// @f4 0x1417cde30
namespace ns_hkArray_hkDataObjectDict_hkContainerHeapAllocator_dtor {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_hkDataObjectDict_hkContainerHeapAllocator_dtor();
};

void BufferStub::hkArray_hkDataObjectDict_hkContainerHeapAllocator_dtor()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace ns_hkArray_hkDataObjectDict_hkContainerHeapAllocator_dtor

// @f4 0x1417cde90
namespace ns_hkArray_hkDataObjectImpl_hkContainerTempAllocator_dtor {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerTempAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_hkDataObjectImpl_hkContainerTempAllocator_dtor();
};

void BufferStub::hkArray_hkDataObjectImpl_hkContainerTempAllocator_dtor()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerTempAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace ns_hkArray_hkDataObjectImpl_hkContainerTempAllocator_dtor

// @f4 0x1417cdef0
namespace ns_hkArray_hkDataClass_Cinfo_Member_hkContainerHeapAllocator_dtor {
struct Alloc {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void __fastcall Free(void* p, uint32_t bytes) = 0;
};

extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

struct Arr {
    void* data;
    uint32_t size;
    int32_t capAndFlags;

    // src: reasoned name
    void Clear();
};

void Arr::Clear() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((Alloc*)hkContainerHeapAllocator_s_alloc)->Free(data, (uint32_t)(cap & 0x3fffffff) * 0x18);
    }
    data = 0;
    capAndFlags = (int32_t)0x80000000u;
}
}   // namespace ns_hkArray_hkDataClass_Cinfo_Member_hkContainerHeapAllocator_dtor

// @f4 0x1417cdf50
namespace ns_hkArray_dtor_hkSerializeMultiMap_hkDataClassDict {
struct ScratchAllocator
{
    virtual ~ScratchAllocator();
    virtual void* Allocate(uint32_t bytes);
    virtual void Reset();
    virtual void Trim();
    virtual void Release(void* memory, uint32_t bytes);
};

extern ScratchAllocator hkContainerHeapAllocator_s_alloc;

struct ScratchArray
{
    void* entries;
    uint32_t size;
    int32_t capacityAndFlags;

    void hkArray_dtor_hkSerializeMultiMap_hkDataClassDict();
};

inline void ReleaseScratchBuffer(void* buffer, uint32_t bytes)
{
    ScratchAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
    allocator->Release(buffer, bytes);
}

void ScratchArray::hkArray_dtor_hkSerializeMultiMap_hkDataClassDict()
{
    int32_t capacity = capacityAndFlags;
    size = 0;
    if (capacity >= 0)
    {
        ReleaseScratchBuffer(entries, (capacity & 0x3fffffff) * 16u);
    }
    entries = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_dtor_hkSerializeMultiMap_hkDataClassDict

// @f4 0x1417cdfb0
namespace ns_hkArray_dtor_hkDataObjectDict {
// The Havok container heap allocator; slot 4 frees a buffer.
struct HeapAllocator {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char hkContainerHeapAllocator_s_alloc[];

// A 16-byte element.
struct LocalItem {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray {
    LocalItem* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void hkArray_dtor_hkDataObjectDict();
};

// hkArray::clearAndDeallocate.
void HavokArray::hkArray_dtor_hkDataObjectDict()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<HeapAllocator*>(hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(LocalItem)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace ns_hkArray_dtor_hkDataObjectDict

// @f4 0x1417ce010
namespace ns_hkArray_hkDataClass_MemberInfo_hkContainerTempAllocator_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerTempAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hkDataClass_MemberInfo_hkContainerTempAllocator_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerTempAllocator_s_alloc[4](&hkContainerTempAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hkDataClass_MemberInfo_hkContainerTempAllocator_dtor

// @f4 0x1417ce2d0
namespace ns_hkPointerMap_hkDataArrayImpl_int_hkContainerHeapAllocator_dtor {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkPointerMap_hkDataArrayImpl_int_hkContainerHeapAllocator_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}
}   // namespace ns_hkPointerMap_hkDataArrayImpl_int_hkContainerHeapAllocator_dtor

// @f4 0x1417ce300
namespace ns_hkPointerMap_hkDataClassDict_int_hkContainerHeapAllocator_dtor {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkPointerMap_hkDataClassDict_int_hkContainerHeapAllocator_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}
}   // namespace ns_hkPointerMap_hkDataClassDict_int_hkContainerHeapAllocator_dtor

// @f4 0x1417ce330
namespace ns_hkPointerMap_dtor_hkDataClassDict {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkPointerMap_dtor_hkDataClassDict(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}
}   // namespace ns_hkPointerMap_dtor_hkDataClassDict

// @f4 0x1417ce360
namespace ns_hkRefPtr_hkDataClassDict_dtor_hkDataObjectDict {
struct VirtualObject
{
    virtual void unknown000(int value);
    uint8_t unknown008[0x4];
    uint32_t refCount;
};

struct ObjectHolder
{
    VirtualObject* object;
};

void hkRefPtr_hkDataClassDict_dtor_hkDataObjectDict(ObjectHolder* holder)
{
    VirtualObject* object = holder->object;
    if (object != NULL)
    {
        if (--object->refCount == 0)
            object->unknown000(1);
    }
    holder->object = NULL;
}
}   // namespace ns_hkRefPtr_hkDataClassDict_dtor_hkDataObjectDict

// @f4 0x1417ce390
namespace ns_hkRefPtr_InternedStringRefCounted_dtor {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void hkRefPtr_InternedStringRefCounted_dtor(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}
}   // namespace ns_hkRefPtr_InternedStringRefCounted_dtor

// @f4 0x1417ce3f0
namespace ns_hkRefPtr_hkDataClassDict_dtor_hkDataObjectDict_2 {
struct VirtualObject
{
    virtual void unknown000(int value);
    uint8_t unknown008[0x4];
    uint32_t refCount;
};

struct ObjectHolder
{
    VirtualObject* object;
};

void hkRefPtr_hkDataClassDict_dtor_hkDataObjectDict_2(ObjectHolder* holder)
{
    VirtualObject* object = holder->object;
    if (object != NULL)
    {
        if (--object->refCount == 0)
            object->unknown000(1);
    }
    holder->object = NULL;
}
}   // namespace ns_hkRefPtr_hkDataClassDict_dtor_hkDataObjectDict_2

// @f4 0x1417ce420
namespace ns_hkSerializeMultiMap_dtor_hkDataClassDict_hkPointerMap {
extern unsigned __int64 hkContainerHeapAllocator_s_alloc;

extern void hkMapBase_clearAndDeallocate_uint64(void* map, void* allocator);   // src: PDB 1.10.155 hkMapBase::clearAndDeallocate
extern void hkMapBase_dtor_uint64(void* map);                    // src: PDB 1.10.155 hkMapBase::~hkMapBase

typedef long long (*BufFreeFn)(void* self, void* data, unsigned int byteCount);

struct HkSerializeMultiMap {
    void* m_valueChainData;         // 0x00
    int m_valueChainSize;           // 0x08
    int m_valueChainCapacity;       // 0x0c
    char m_indexMap[0x10];          // 0x10
};

// hkSerializeMultiMap<hkDataClassDict*, hkDataClassDict*, hkPointerMap<hkDataClassDict*, int> >::~hkSerializeMultiMap  // src: PDB 1.10.155
void hkSerializeMultiMap_dtor_hkDataClassDict(HkSerializeMultiMap* self)
{
    hkMapBase_clearAndDeallocate_uint64(&self->m_indexMap, (void*)&hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(&self->m_indexMap);

    int capacity = self->m_valueChainCapacity;
    self->m_valueChainSize = 0;
    if (capacity >= 0) {
        long long vtable = *(long long*)&hkContainerHeapAllocator_s_alloc;
        ((BufFreeFn*)vtable)[4]((void*)&hkContainerHeapAllocator_s_alloc, self->m_valueChainData,
                                (unsigned int)((capacity & 0x3FFFFFFF) * 16));
    }
    self->m_valueChainData = nullptr;
    self->m_valueChainCapacity = (int)0x80000000;
}
}   // namespace ns_hkSerializeMultiMap_dtor_hkDataClassDict_hkPointerMap

// @f4 0x1417ce530
namespace ns_ArrayArrayImplementation_dtor {
struct ArrayDispatch;
extern const ArrayDispatch ArrayArrayImplementation_vftable;
extern const ArrayDispatch BasicArrayImplementation_hkDataArrayImpl_vftable;
extern const ArrayDispatch hkDataRefCounted_vftable;

struct Heap
{
    virtual ~Heap();
    virtual void* AllocateBlock(int32_t bytes);
    virtual void FreeBlock(void* block, int32_t bytes);
    virtual void* AllocateBuffer(int32_t& bytes);
    virtual void Release(void* block, int32_t bytes);
};

struct AllocationContext
{
    void* temporaryHeap;
    void* debugHeap;
    void* stackHeap;
    Heap* heap;
};

struct DataArray
{
    virtual ~DataArray();
    uint32_t referenceFlags;
    int32_t references;
};

struct ArrayStorage
{
    DataArray** entries;
    int32_t count;
    int32_t capacityAndFlags;

    void Release(Heap* heap)
    {
        const int32_t capacity = capacityAndFlags;
        count = 0;
        if (capacity >= 0)
            heap->Release(entries, (capacity & 0x3fffffff) * int32_t(sizeof(*entries)));
        entries = 0;
        capacityAndFlags = INT_MIN;
    }
};

struct NestedArray
{
    const ArrayDispatch* dispatch;
    uint64_t referenceState;
    ArrayStorage storage;
    AllocationContext* context;

    void ClearStorage()
    {
        dispatch = &BasicArrayImplementation_hkDataArrayImpl_vftable;
        storage.Release(context->heap);
        dispatch = &hkDataRefCounted_vftable;
    }
};

void ArrayArrayImplementation_dtor(NestedArray* array)
{
    array->dispatch = &ArrayArrayImplementation_vftable;
    int32_t index = 0;
    if (index < array->storage.count)
    {
        size_t offset = 0;
        do
        {
            DataArray* const* slot = reinterpret_cast<DataArray* const*>(
                reinterpret_cast<const uint8_t*>(array->storage.entries) + offset);
            DataArray* entry = *slot;
            if (entry && --entry->references == 0)
                delete entry;
            ++index;
            offset += sizeof(*slot);
        } while (index < array->storage.count);
    }
    array->ClearStorage();
}
}   // namespace ns_ArrayArrayImplementation_dtor

// @f4 0x1417ce5f0
namespace ns_ArrayOfTuplesImplementation_dtor {
struct DataImplementation
{
    virtual void Delete(uint32_t flags) = 0;
    uint32_t dataFlags;
    uint32_t referenceCount;

    void Release()
    {
        if (--referenceCount == 0)
        {
            Delete(1);
        }
    }
};

struct HeldData
{
    DataImplementation* implementation;
    size_t elementOffset;

    void Release()
    {
        if (implementation)
        {
            implementation->Release();
        }
    }
};

struct ArrayOfTuplesImplementation
{
    const void* vtable;
    uint32_t dataFlags;
    uint32_t referenceCount;
    size_t tupleWidth;
    HeldData values;
    HeldData indices;
};

extern const void* ArrayOfTuplesImplementation_vftable;
extern const void* hkDataRefCounted_vftable;

void ArrayOfTuplesImplementation_dtor(ArrayOfTuplesImplementation* array)
{
    array->vtable = &ArrayOfTuplesImplementation_vftable;
    array->values.Release();
    array->indices.Release();
    array->vtable = &hkDataRefCounted_vftable;
}
}   // namespace ns_ArrayOfTuplesImplementation_dtor

// @f4 0x1417ce650
namespace ns_ByteArrayImplementation_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* __restrict m0; // +0x0
    bool pad8[0x8];
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[24];
    Object3* __restrict m18; // +0x18
};

struct Object3
{
    virtual void vf1() throw();
    virtual void vf0() throw();
    virtual void vf2();
    virtual void vf3() throw();
    virtual void vf4(void*, unsigned int);
};

extern bool hkDataRefCounted_vftable[];
extern unsigned char BasicArrayImplementation_unsigned_char_vftable[];

void* ByteArrayImplementation_dtor(Object* apArg1)
{
    apArg1->m0 = BasicArrayImplementation_unsigned_char_vftable;
    int value2;
    Object3* value3;
    value3 = apArg1->m20->m18;
    value2 = (&apArg1->m1c)[0];
    (&apArg1->m18)[0] = 0;
    if (0 <= value2)
    {
        value3->vf4((apArg1->m10), value2 & 0x3fffffff);
    }
    apArg1->m10 = 0;
    apArg1->m1c = 0x80000000;
    (&apArg1->m0)[0] = hkDataRefCounted_vftable;
    return hkDataRefCounted_vftable;
}
}   // namespace ns_ByteArrayImplementation_dtor

// @f4 0x1417ce6b0
namespace ns_hkDataClass_Cinfo_dtor {
struct ScratchAllocator
{
    virtual ~ScratchAllocator();
    virtual void* Allocate(uint32_t bytes);
    virtual void Reset();
    virtual void Trim();
    virtual void Release(void* memory, uint32_t bytes);
};

extern ScratchAllocator hkContainerHeapAllocator_s_alloc;

struct ScratchArray
{
    const void* dispatch;
    uint64_t referenceState;
    void* allocationContext;
    void* entries;
    uint32_t size;
    int32_t capacityAndFlags;

    void hkDataClass_Cinfo_dtor();
};

inline void ReleaseScratchBuffer(void* buffer, uint32_t bytes)
{
    ScratchAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
    allocator->Release(buffer, bytes);
}

void ScratchArray::hkDataClass_Cinfo_dtor()
{
    const int32_t capacity = capacityAndFlags;
    size = 0;
    if (capacity >= 0)
        ReleaseScratchBuffer(entries, (capacity & 0x3fffffff) * 24u);
    entries = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkDataClass_Cinfo_dtor

// @f4 0x1417ce720
namespace ns_CstringArrayImplementation_dtor {
struct ArrayDispatch;
extern const ArrayDispatch CstringArrayImplementation_vftable;
extern const ArrayDispatch BasicArrayImplementation_char_vftable;
extern const ArrayDispatch hkDataRefCounted_vftable;

struct Heap
{
    virtual ~Heap();
    virtual void* AllocateBlock(int32_t bytes);
    virtual void FreeBlock(void* block, int32_t bytes);
    virtual void* AllocateBuffer(int32_t& bytes);
    virtual void Release(void* block, int32_t bytes);
};

struct AllocationContext
{
    void* temporaryHeap;
    void* debugHeap;
    void* stackHeap;
    Heap* heap;
};

struct StringStorage
{
    char** entries;
    int32_t count;
    int32_t capacityAndFlags;

    void Release(Heap* heap)
    {
        const int32_t capacity = capacityAndFlags;
        count = 0;
        if (capacity >= 0)
            heap->Release(entries, (capacity & 0x3fffffff) * int32_t(sizeof(*entries)));
        entries = 0;
        capacityAndFlags = INT_MIN;
    }
};

struct CStringArray
{
    const ArrayDispatch* dispatch;
    uint64_t referenceState;
    StringStorage storage;
    AllocationContext* context;

    void ClearStorage()
    {
        dispatch = &BasicArrayImplementation_char_vftable;
        storage.Release(context->heap);
        dispatch = &hkDataRefCounted_vftable;
    }
};
void hkString_strFree(char* text);

void CstringArrayImplementation_dtor(CStringArray* array)
{
    array->dispatch = &CstringArrayImplementation_vftable;
    int32_t index = 0;
    if (index < array->storage.count)
    {
        size_t offset = 0;
        do
        {
            char* const* entry = reinterpret_cast<char* const*>(
                reinterpret_cast<const uint8_t*>(array->storage.entries) + offset);
            hkString_strFree(*entry);
            ++index;
            offset += sizeof(*entry);
        }
        while (index < array->storage.count);
    }
    array->ClearStorage();
}
}   // namespace ns_CstringArrayImplementation_dtor

// @f4 0x1417ce7e0
namespace ns_InternedStringHandle_dtor {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void InternedStringHandle_dtor(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}
}   // namespace ns_InternedStringHandle_dtor

// @f4 0x1417ce860
namespace ns_PointerArrayImplementation_dtor {
struct ArrayDispatch;
extern const ArrayDispatch PointerArrayImplementation_vftable;
extern const ArrayDispatch BasicArrayImplementation_hkDataObjectImpl_vftable;
extern const ArrayDispatch hkDataRefCounted_vftable;

struct Heap
{
    virtual ~Heap();
    virtual void* AllocateBlock(int32_t bytes);
    virtual void FreeBlock(void* block, int32_t bytes);
    virtual void* AllocateBuffer(int32_t& bytes);
    virtual void Release(void* block, int32_t bytes);
};

struct AllocationContext
{
    void* temporaryHeap;
    void* debugHeap;
    void* stackHeap;
    Heap* heap;
};

struct DataArray
{
    virtual ~DataArray();
    uint32_t referenceFlags;
    int32_t references;
};

struct ArrayStorage
{
    DataArray** entries;
    int32_t count;
    int32_t capacityAndFlags;

    void Release(Heap* heap)
    {
        const int32_t capacity = capacityAndFlags;
        count = 0;
        if (capacity >= 0)
            heap->Release(entries, (capacity & 0x3fffffff) * int32_t(sizeof(*entries)));
        entries = 0;
        capacityAndFlags = INT_MIN;
    }
};

struct NestedArray
{
    const ArrayDispatch* dispatch;
    uint64_t referenceState;
    ArrayStorage storage;
    AllocationContext* context;

    void ClearStorage()
    {
        dispatch = &BasicArrayImplementation_hkDataObjectImpl_vftable;
        storage.Release(context->heap);
        dispatch = &hkDataRefCounted_vftable;
    }
};

void PointerArrayImplementation_dtor(NestedArray* array)
{
    array->dispatch = &PointerArrayImplementation_vftable;
    int32_t index = 0;
    if (index < array->storage.count)
    {
        size_t offset = 0;
        do
        {
            DataArray* const* slot = reinterpret_cast<DataArray* const*>(
                reinterpret_cast<const uint8_t*>(array->storage.entries) + offset);
            DataArray* entry = *slot;
            if (entry && --entry->references == 0)
                delete entry;
            ++index;
            offset += sizeof(*slot);
        } while (index < array->storage.count);
    }
    array->ClearStorage();
}
}   // namespace ns_PointerArrayImplementation_dtor

// @f4 0x1417ce920
namespace ns_RealArrayImplementation_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() throw() {}

    void operator delete(void* p, size_t nbytes)
    {
        hkDataRefCounted* object = static_cast<hkDataRefCounted*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags == 0xFFFF ? (int)nbytes : object->m_memSizeAndFlags);
    }

    uint16_t m_referenceCount;          // 0x08
    uint16_t m_memSizeAndFlags;         // 0x0A
};

class hkDataAllocator
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Free(void* p, uint32_t count);     // 0x20
};

struct hkDataWorldHolder
{
    char pad00[0x18];
    hkDataAllocator* allocator;         // 0x18
};

template <class T>
struct hkArrayBase
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void _clearAndDeallocate(hkDataAllocator& alloc)
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc.Free(m_data, getCapacity() * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    T* m_data;                          // 0x10
    int m_size;                         // 0x18
    int m_capacityAndFlags;             // 0x1C
};

template <class T>
class BasicArrayImplementation : public hkDataRefCounted
{
public:
    virtual ~BasicArrayImplementation() throw()
    {
        m_array._clearAndDeallocate(*m_world->allocator);
    }

    hkArrayBase<T> m_array;   // 0x10
    hkDataWorldHolder* m_world;         // 0x20
    char pad28[0x8];
};

struct RealArrayImplementation : public BasicArrayImplementation<float>
{
    virtual ~RealArrayImplementation() throw();
};

// src: PC_PDB_2019 0x1417ce920
RealArrayImplementation::~RealArrayImplementation() throw()
{
}
}   // namespace ns_RealArrayImplementation_dtor

// @f4 0x1417ce990
namespace ns_StructArrayImplementation_dtor {
// src: PC_PDB_2019 0x1417ce990
// StructArrayImplementation::~StructArrayImplementation() (Havok/Common/Serialize/Data/Dict/hkDataObjectDict.cpp):
// releases each member's value array, takes this array out of the world tracker's per-class array set, frees the
// member table through the world's allocator and releases the class.

// src: Havok (hkResult)
struct hkResult
{
    int m_enum;
};

// src: Havok (hkMemoryAllocator: slot 4 bufFree)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// src: Havok (hkMapOperations / hkMapBase<hkUlong,hkUlong>)
template <class KEY>
struct hkMapOperations
{
};

template <class KEY, class VAL, class OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    VAL getWithDefault(KEY key, VAL def) const;
    hkResult remove(KEY key);

    void* m_elem;      // 00
    int m_numElems;    // 08
    int m_hashMod;     // 0c
};

typedef hkMapBase<unsigned __int64, unsigned __int64> hkUlongMap;

// src: Havok (hkDataRefCounted)
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() {}

    void removeReference() const
    {
        if (--m_count == 0)
            delete this;
    }

    int m_externalCount;           // 08
    mutable int m_count;           // 0c
};

class hkDataClassImpl;

// src: Havok (hkDataArrayImpl, slot 6 getClass)
class hkDataArrayImpl : public hkDataRefCounted
{
public:
    virtual int getType() const = 0;
    virtual void clear() = 0;
    virtual void reserve(int n) = 0;
    virtual void setSize(int size) = 0;
    virtual int getSize() const = 0;
    virtual const hkDataClassImpl* getClass() const = 0;
};

// src: Havok (hkDataClassDict, reduced)
class hkDataClassDict : public hkDataRefCounted
{
};

// src: Havok (hkRefPtr<T>)
template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// src: Havok (the world's object tracker, reduced: per-class sets of the arrays made for that class)
struct hkDataObjectTracker
{
    void removeArray(hkDataArrayImpl* arr)
    {
        hkUlongMap* arrays = (hkUlongMap*)m_arraysFromClass.getWithDefault((unsigned __int64)arr->getClass(), 0);
        arrays->remove((unsigned __int64)arr);
    }

    char m_unk00[0xa8];
    hkUlongMap m_arraysFromClass;   // a8
};

// src: Havok (hkDataWorldDict, reduced)
class hkDataWorldDict
{
public:
    char m_unk00[0x10];
    hkDataObjectTracker* m_tracker;    // 10
    hkMemoryAllocator* m_allocator;    // 18
};

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: PC_PDB_2019 (StructArrayImplementation, 64 bytes)
struct StructArrayImplementation : public hkDataArrayImpl
{
    struct MemberData
    {
        const char* m_name;           // 00
        hkDataArrayImpl* m_values;    // 08
    };

    virtual ~StructArrayImplementation() throw();
    virtual const hkDataClassImpl* getClass() const;

    hkArrayBase<MemberData> m_memberData;   // 10
    hkRefPtr<const hkDataClassDict> m_class;  // 20
    void* m_type;                           // 28 hkTypeManager::Type*
    int m_size;                             // 30
    hkDataWorldDict* m_world;               // 38
};

StructArrayImplementation::~StructArrayImplementation() throw()
{
    for (int i = 0; i < m_memberData.getSize(); ++i)
        m_memberData[i].m_values->removeReference();
    m_world->m_tracker->removeArray(this);
    m_memberData._clearAndDeallocate(*m_world->m_allocator);
}
}   // namespace ns_StructArrayImplementation_dtor

// @f4 0x1417cea90
namespace ns_VariableIntArrayImplementation_dtor {
// Havok memory allocator; slot 4 frees a block of a known size.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void Function02();
    virtual void Function03();
    virtual void blockFree(void* p, int numBytes) throw();
};

// Owner of the data objects; holds their allocator.
struct hkDataWorld
{
    uint8_t pad00[0x18];
    hkMemoryAllocator* allocator;  // 0x18
};

// Havok array: data, size and capacity with the "don't deallocate" flag in bit 31.
template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate(hkMemoryAllocator* allocator)
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            allocator->blockFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }
};

// Reference-counted Havok data object.  src: RTTI
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() {}

    uint32_t m_memSizeAndFlags;  // 0x08
};

// Variable-size integer array of a Havok data world.  src: RTTI
class VariableIntArrayImplementation : public hkDataRefCounted
{
public:
    __forceinline ~VariableIntArrayImplementation() throw()
    {
        m_small.clearAndDeallocate(m_world->allocator);
        m_large.clearAndDeallocate(m_world->allocator);
    }

    void VariableIntArrayImplementation_dtor();

    hkDataWorld* m_world;              // 0x10
    uint8_t pad18[8];
    hkArray<int32_t> m_small;          // 0x20
    hkArray<int64_t> m_large;          // 0x30
};

// Destructor: frees both arrays, then tears down to the reference-counted base.
void VariableIntArrayImplementation::VariableIntArrayImplementation_dtor()
{
    this->VariableIntArrayImplementation::~VariableIntArrayImplementation();
}
}   // namespace ns_VariableIntArrayImplementation_dtor

// @f4 0x1417ceb30
namespace ns_VecArrayImplementation_dtor {
class HavokAllocator
{
public:
    virtual ~HavokAllocator();
    virtual void* BlockAllocate(int size);
    virtual void BlockFree(void* memory, int size);
    virtual void* BufferAllocate(int& size);
    virtual void BufferFree(void* memory, int size);
};

struct AllocatorRouter
{
    void* stackAllocator;
    HavokAllocator* debug;
    HavokAllocator* temporary;
    HavokAllocator* heap;
};

struct HavokIndexArray
{
    uint32_t* entries;
    int32_t count;
    int32_t capacityAndFlags;

    void ClearAndDeallocate(HavokAllocator* heap)
    {
        const int32_t capacity = capacityAndFlags;
        count = 0;
        if (capacity >= 0)
            heap->BufferFree(entries, (capacity & 0x3fffffff) * 4);
        entries = 0;
        capacityAndFlags = INT_MIN;
    }
};

struct VecArrayImplementation
{
    const void* const* dispatch;
    uint32_t referenceCount;
    uint32_t memoryFlags;
    HavokIndexArray indices;
    AllocatorRouter* router;
};

extern const void* const VecArrayImplementation_vftable[];
extern const void* const hkDataRefCounted_vftable[];

void VecArrayImplementation_dtor(VecArrayImplementation* array)
{
    array->dispatch = VecArrayImplementation_vftable;
    array->indices.ClearAndDeallocate(array->router->heap);
    array->dispatch = hkDataRefCounted_vftable;
}
}   // namespace ns_VecArrayImplementation_dtor

// @f4 0x1417cebe0
namespace ns_hkDataClassDict_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    uint8_t pad20[0x8];
    Object2* m28; // +0x28
};

struct Object2
{
    virtual void vf0(int);
    uint8_t pad8[0x4];
    int mc; // +0xc
};


extern unsigned char hkDataRefCounted_vftable[];
extern unsigned char hkDataClassDict_vftable[];
void hkDataClassDict_selfDestruct(Object*);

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

void* hkDataClassDict_dtor(Object* apArg1)
{
    apArg1->m0 = hkDataClassDict_vftable;
    hkDataClassDict_selfDestruct(apArg1);
    if (apArg1->m28 != 0)
    {
        Object2* value2 = apArg1->m28;
        if (--apArg1->m28->mc == 0)
        {
            value2->vf0(1);
        }
    }
    (&apArg1->m28)[0] = 0;
    if (apArg1->m18 != 0)
    {
        HkRemoveReference(apArg1->m18);
    }
    apArg1->m18 = 0;
    apArg1->m0 = hkDataRefCounted_vftable;
    return hkDataRefCounted_vftable;
}
}   // namespace ns_hkDataClassDict_dtor

// @f4 0x1417cec80
namespace ns_hkDataObjectDict_dtor {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
extern uint8_t hkDataRefCounted_vftable[];
extern uint8_t hkDataObjectDict_vftable[];
void hkDataObjectDict_selfDestruct();

void hkDataObjectDict_dtor(uint64_t *argument1)

{
  int *destination1;
  uint64_t *value2;

  *argument1 = (uint64_t)hkDataObjectDict_vftable;
  hkDataObjectDict_selfDestruct();
  value2 = (uint64_t *)argument1[2];
  if (value2 != (uint64_t *)0x0) {
    destination1 = (int *)((int64_t)value2 + 0xc);
    *destination1 = *destination1 + -1;
    if (*destination1 == 0) {
      (*reinterpret_cast<const StoredCallback1*>(*value2))((uint64_t)(value2), (uint64_t)(1));
    }
  }
  argument1[2] = 0;
  *argument1 = (uint64_t)hkDataRefCounted_vftable;
  return;
}
}   // namespace ns_hkDataObjectDict_dtor

// @f4 0x1417ced00
namespace ns_hkPointerMap_hkDataArrayImpl_int_hkContainerHeapAllocator_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkPointerMap_hkDataArrayImpl_int_hkContainerHeapAllocator_operator_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace ns_hkPointerMap_hkDataArrayImpl_int_hkContainerHeapAllocator_operator_new

// @f4 0x1417ced30
namespace ns_InternedStringRefCounted_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* InternedStringRefCounted_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_InternedStringRefCounted_operator_new

// @f4 0x1417ced60
namespace ns_hkDataWorldDict_ObjectTracker_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkDataWorldDict_ObjectTracker_operator_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0xb8);
}
}   // namespace ns_hkDataWorldDict_ObjectTracker_operator_new

// @f4 0x1417ced90
namespace ns_hkDataRefCounted_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkDataRefCounted_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hkDataRefCounted_operator_new

// @f4 0x1417cedc0
namespace ns_hkPointerMap_operator_delete_hkDataArrayImpl {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkPointerMap_operator_delete_hkDataArrayImpl(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x10);
    }
}
}   // namespace ns_hkPointerMap_operator_delete_hkDataArrayImpl

// @f4 0x1417cee00
namespace ns_hkDataClassDict_Enum_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkDataClassDict_Enum_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkDataClassDict_Enum_operator_delete

// @f4 0x1417cee40
namespace ns_InternedStringRefCounted_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void InternedStringRefCounted_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_InternedStringRefCounted_operator_delete

// @f4 0x1417cee90
namespace ns_hkDataWorldDict_ObjectTracker_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkDataWorldDict_ObjectTracker_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0xb8);
    }
}
}   // namespace ns_hkDataWorldDict_ObjectTracker_operator_delete

// @f4 0x1417ceed0
namespace ns_hkDataRefCounted_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkDataRefCounted_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkDataRefCounted_operator_delete

// @f4 0x1417cef20
namespace ns_hkDataWorld_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkDataWorld_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkDataWorld_operator_delete

// @f4 0x1417cef70
namespace ns_hkDataWorldDict_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkDataWorldDict_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkDataWorldDict_operator_delete

// @f4 0x1417cefc0
namespace ns_hkRefPtr_InternedStringRefCounted_operator_assign {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void hkRefPtr_InternedStringRefCounted_operator_assign(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace ns_hkRefPtr_InternedStringRefCounted_operator_assign

// @f4 0x1417cf050
namespace ns_hkRefPtr_hkDataClassDict_operator_assign {
typedef void (*StoredCallback1)(uint64_t, uint64_t);

void hkRefPtr_hkDataClassDict_operator_assign(int64_t *argument1,int64_t argument2)

{

  int *destination1;

  uint64_t *value2;

  if (argument2 != 0) {

    *(int *)(argument2 + 0xc) = *(int *)(argument2 + 0xc) + 1;

  }

  value2 = (uint64_t *)*argument1;

  if (value2 != (uint64_t *)0x0) {

    destination1 = (int *)((int64_t)value2 + 0xc);

    *destination1 = *destination1 + -1;

    if (*destination1 == 0) {

      (*reinterpret_cast<const StoredCallback1*>(*value2))((uint64_t)(value2), (uint64_t)(1));

      *argument1 = argument2;

      return;

    }

  }

  *argument1 = argument2;

  return;

}
}   // namespace ns_hkRefPtr_hkDataClassDict_operator_assign

// @f4 0x1417cf280
namespace ns_BasicArrayImplementation_unsigned_char_scalar_deleting_dtor {
// G030 (havok): referenced-array re-seat, 165 B. The object opens as the
// basic-array view, borrows the referenced block's resize operation while
// its count word is unflagged (the capacity field uses bit 31 as the
// "never allocated" sentinel, so the signed high-bit test guards the
// resize and CAPACITY_MASK 0x3fffffff strips the flag bits), then
// re-stamps as the data-ref object with buffers and counters cleared,
// and frees through the referenced-object class delete when the
// deleting flag is on.
// Field layout verified from the pack of the claim: vft +0x00, u64 word
// +0x08, data +0x10, dword flag field +0x18 (32-bit zero before the
// branch), signed count/capacity word +0x1c, block +0x20. The byte span
// keeps its own mask and multiply: (cf & 0x3fffffff) stays and+shl,
// while (x & 0x3fffffff) << 2 gets folded into a scaled lea by the
// compiler. m_block is a volatile member (property of the stand-in type,
// cf. R1510/L520 — not a volatile local) which pins the count read and
// the ops dereference at their shipped positions.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;    // hkMemoryRouter::s_memoryRouter TLS index
extern unsigned char BasicArrayImplementation_unsigned_char_vftable[]; // BasicArrayImplementation<char> vftable
extern unsigned char hkDataRefCounted_vftable[]; // hkDataRefCounted vftable

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;
typedef int hkInt32;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int nbytes);                   // vft slot +0x8
    virtual void blockFree(void* objectMemory, unsigned int nbytes);  // vft slot +0x10
};

class hkArrayOps {
public:
    virtual ~hkArrayOps();
    virtual void vslot1(); virtual void vslot2(); virtual void vslot3();
    virtual void resizeBytes(void* data, unsigned int nbytes);       // vft slot +0x20
};

struct hkDataRefCountedStub {
    void** volatile m_vft;      // +0x00
    void* m_reserved0;          // +0x08
    void* m_data;               // +0x10
    hkUint32 m_extra;           // +0x18 (dword zero store before the branch)
    hkInt32 m_countFlag;        // +0x1c capacity word with the flag bits
    void* volatile m_block;     // +0x20
};

void* BasicArrayImplementation_unsigned_char_scalar_deleting_dtor(void* self, hkUint32 flags)
{
    hkDataRefCountedStub* o = static_cast<hkDataRefCountedStub*>(self);
    o->m_vft = reinterpret_cast<void**>(BasicArrayImplementation_unsigned_char_vftable);                 // base-view ctor vft
    hkUptr blk = reinterpret_cast<hkUptr>(o->m_block);
    hkArrayOps* ops = *reinterpret_cast<hkArrayOps**>(reinterpret_cast<char*>(blk) + 0x18);
    hkInt32 cf = o->m_countFlag;
    o->m_extra = 0;
    if (cf >= 0) {                                                      // signed: high bit set = no resize
        ops->resizeBytes(o->m_data, (cf & 0x3fffffff));             // strip flags, elements * sizeof(elem)
    }
    o->m_data = 0;
    o->m_countFlag = static_cast<hkInt32>(0x80000000);                  // sentinel: re-stamped object owns nothing
    o->m_vft = reinterpret_cast<void**>(hkDataRefCounted_vftable);                 // data-ref vft
    if (flags & 1) {                                                    // deleting destructor
        hkUint32 n = 0x30;
        const unsigned short stored = *reinterpret_cast<unsigned short*>(
            static_cast<char*>(self) + 0xa);                            // memSizeAndRefCount high half
        if (stored != 0xffff) {
            n = stored;
        }
        hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
            static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)) + 0x58);
        heap->blockFree(self, n);
    }
    return self;
}
}   // namespace ns_BasicArrayImplementation_unsigned_char_scalar_deleting_dtor

// @f4 0x1417cf330
namespace ns_BasicArrayImplementation_float_scalar_deleting_dtor {
// G030 (havok): referenced-array re-seat, 165 B. The object opens as the
// basic-array view, borrows the referenced block's resize operation while
// its count word is unflagged (the capacity field uses bit 31 as the
// "never allocated" sentinel, so the signed high-bit test guards the
// resize and CAPACITY_MASK 0x3fffffff strips the flag bits), then
// re-stamps as the data-ref object with buffers and counters cleared,
// and frees through the referenced-object class delete when the
// deleting flag is on.
// Field layout verified from the pack of the claim: vft +0x00, u64 word
// +0x08, data +0x10, dword flag field +0x18 (32-bit zero before the
// branch), signed count/capacity word +0x1c, block +0x20. The byte span
// keeps its own mask and multiply: (cf & 0x3fffffff) * 4 stays and+shl,
// while (x & 0x3fffffff) << 2 gets folded into a scaled lea by the
// compiler. m_block is a volatile member (property of the stand-in type,
// cf. R1510/L520 — not a volatile local) which pins the count read and
// the ops dereference at their shipped positions.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;    // hkMemoryRouter::s_memoryRouter TLS index
extern unsigned char BasicArrayImplementation_float_vftable[]; // BasicArrayImplementation<char> vftable
extern unsigned char hkDataRefCounted_vftable[]; // hkDataRefCounted vftable

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;
typedef int hkInt32;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int nbytes);                   // vft slot +0x8
    virtual void blockFree(void* objectMemory, unsigned int nbytes);  // vft slot +0x10
};

class hkArrayOps {
public:
    virtual ~hkArrayOps();
    virtual void vslot1(); virtual void vslot2(); virtual void vslot3();
    virtual void resizeBytes(void* data, unsigned int nbytes);       // vft slot +0x20
};

struct hkDataRefCountedStub {
    void** volatile m_vft;      // +0x00
    void* m_reserved0;          // +0x08
    void* m_data;               // +0x10
    hkUint32 m_extra;           // +0x18 (dword zero store before the branch)
    hkInt32 m_countFlag;        // +0x1c capacity word with the flag bits
    void* volatile m_block;     // +0x20
};

void* BasicArrayImplementation_float_scalar_deleting_dtor(void* self, hkUint32 flags)
{
    hkDataRefCountedStub* o = static_cast<hkDataRefCountedStub*>(self);
    o->m_vft = reinterpret_cast<void**>(BasicArrayImplementation_float_vftable);                 // base-view ctor vft
    hkUptr blk = reinterpret_cast<hkUptr>(o->m_block);
    hkArrayOps* ops = *reinterpret_cast<hkArrayOps**>(reinterpret_cast<char*>(blk) + 0x18);
    hkInt32 cf = o->m_countFlag;
    o->m_extra = 0;
    if (cf >= 0) {                                                      // signed: high bit set = no resize
        ops->resizeBytes(o->m_data, (cf & 0x3fffffff) * 4);             // strip flags, elements * sizeof(elem)
    }
    o->m_data = 0;
    o->m_countFlag = static_cast<hkInt32>(0x80000000);                  // sentinel: re-stamped object owns nothing
    o->m_vft = reinterpret_cast<void**>(hkDataRefCounted_vftable);                 // data-ref vft
    if (flags & 1) {                                                    // deleting destructor
        hkUint32 n = 0x30;
        const unsigned short stored = *reinterpret_cast<unsigned short*>(
            static_cast<char*>(self) + 0xa);                            // memSizeAndRefCount high half
        if (stored != 0xffff) {
            n = stored;
        }
        hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
            static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)) + 0x58);
        heap->blockFree(self, n);
    }
    return self;
}
}   // namespace ns_BasicArrayImplementation_float_scalar_deleting_dtor

// @f4 0x1417cf490
namespace ns_BasicArrayImplementation_hkDataArrayImpl_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() throw() {}

    void operator delete(void* p, size_t nbytes)
    {
        hkDataRefCounted* object = static_cast<hkDataRefCounted*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags == 0xFFFF ? (int)nbytes : object->m_memSizeAndFlags);
    }

    uint16_t m_referenceCount;          // 0x08
    uint16_t m_memSizeAndFlags;         // 0x0A
};

class hkDataArrayImpl;

class hkDataAllocator
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Free(void* p, uint32_t count);     // 0x20
};

struct hkDataWorldHolder
{
    char pad00[0x18];
    hkDataAllocator* allocator;         // 0x18
};

template <class T>
struct hkArrayBase
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void _clearAndDeallocate(hkDataAllocator& alloc)
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc.Free(m_data, getCapacity() * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    T* m_data;                          // 0x10
    int m_size;                         // 0x18
    int m_capacityAndFlags;             // 0x1C
};

template <class T>
class BasicArrayImplementation : public hkDataRefCounted
{
public:
    virtual ~BasicArrayImplementation() throw()
    {
        m_array._clearAndDeallocate(*m_world->allocator);
    }
    void* BasicArrayImplementation_hkDataArrayImpl_scalar_deleting_dtor(uint32_t flags);
    hkArrayBase<T> m_array;   // 0x10
    hkDataWorldHolder* m_world;         // 0x20
    char pad28[0x8];
};
template <class T>
void* BasicArrayImplementation<T>::BasicArrayImplementation_hkDataArrayImpl_scalar_deleting_dtor(uint32_t flags)
{
    this->BasicArrayImplementation<T>::~BasicArrayImplementation();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
template class BasicArrayImplementation<hkDataArrayImpl*>;
}   // namespace ns_BasicArrayImplementation_hkDataArrayImpl_scalar_deleting_dtor

// @f4 0x1417cf540
namespace ns_BasicArrayImplementation_hkDataObjectImpl_scalar_deleting_dtor {
// G030 (havok): referenced-array re-seat, 165 B. The object opens as the
// basic-array view, borrows the referenced block's resize operation while
// its count word is unflagged (the capacity field uses bit 31 as the
// "never allocated" sentinel, so the signed high-bit test guards the
// resize and CAPACITY_MASK 0x3fffffff strips the flag bits), then
// re-stamps as the data-ref object with buffers and counters cleared,
// and frees through the referenced-object class delete when the
// deleting flag is on.
// Field layout verified from the pack of the claim: vft +0x00, u64 word
// +0x08, data +0x10, dword flag field +0x18 (32-bit zero before the
// branch), signed count/capacity word +0x1c, block +0x20. The byte span
// keeps its own mask and multiply: (cf & 0x3fffffff) * 8 stays and+shl,
// while (x & 0x3fffffff) << 2 gets folded into a scaled lea by the
// compiler. m_block is a volatile member (property of the stand-in type,
// cf. R1510/L520 — not a volatile local) which pins the count read and
// the ops dereference at their shipped positions.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;    // hkMemoryRouter::s_memoryRouter TLS index
extern unsigned char BasicArrayImplementation_hkDataObjectImpl_vftable[]; // BasicArrayImplementation<char> vftable
extern unsigned char hkDataRefCounted_vftable[]; // hkDataRefCounted vftable

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;
typedef int hkInt32;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int nbytes);                   // vft slot +0x8
    virtual void blockFree(void* objectMemory, unsigned int nbytes);  // vft slot +0x10
};

class hkArrayOps {
public:
    virtual ~hkArrayOps();
    virtual void vslot1(); virtual void vslot2(); virtual void vslot3();
    virtual void resizeBytes(void* data, unsigned int nbytes);       // vft slot +0x20
};

struct hkDataRefCountedStub {
    void** volatile m_vft;      // +0x00
    void* m_reserved0;          // +0x08
    void* m_data;               // +0x10
    hkUint32 m_extra;           // +0x18 (dword zero store before the branch)
    hkInt32 m_countFlag;        // +0x1c capacity word with the flag bits
    void* volatile m_block;     // +0x20
};

void* BasicArrayImplementation_hkDataObjectImpl_scalar_deleting_dtor(void* self, hkUint32 flags)
{
    hkDataRefCountedStub* o = static_cast<hkDataRefCountedStub*>(self);
    o->m_vft = reinterpret_cast<void**>(BasicArrayImplementation_hkDataObjectImpl_vftable);                 // base-view ctor vft
    hkUptr blk = reinterpret_cast<hkUptr>(o->m_block);
    hkArrayOps* ops = *reinterpret_cast<hkArrayOps**>(reinterpret_cast<char*>(blk) + 0x18);
    hkInt32 cf = o->m_countFlag;
    o->m_extra = 0;
    if (cf >= 0) {                                                      // signed: high bit set = no resize
        ops->resizeBytes(o->m_data, (cf & 0x3fffffff) * 8);             // strip flags, elements * sizeof(elem)
    }
    o->m_data = 0;
    o->m_countFlag = static_cast<hkInt32>(0x80000000);                  // sentinel: re-stamped object owns nothing
    o->m_vft = reinterpret_cast<void**>(hkDataRefCounted_vftable);                 // data-ref vft
    if (flags & 1) {                                                    // deleting destructor
        hkUint32 n = 0x30;
        const unsigned short stored = *reinterpret_cast<unsigned short*>(
            static_cast<char*>(self) + 0xa);                            // memSizeAndRefCount high half
        if (stored != 0xffff) {
            n = stored;
        }
        hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
            static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)) + 0x58);
        heap->blockFree(self, n);
    }
    return self;
}
}   // namespace ns_BasicArrayImplementation_hkDataObjectImpl_scalar_deleting_dtor

// @f4 0x1417cf5f0
namespace ns_hkPointerMap_scalar_deleting_dtor_hkDataArrayImpl {
struct Result2;
class Type1_58;

struct Result2
{
	char pad00[0x58];
	Type1_58* p58;
};

class Type1_58
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2(unsigned __int64, unsigned int);
};

extern unsigned int hkMemoryRouter_s_memoryRouter;
extern char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_clearAndDeallocate_uint64(unsigned __int64, void*);
void hkMapBase_dtor_uint64(unsigned __int64);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

unsigned __int64 hkPointerMap_scalar_deleting_dtor_hkDataArrayImpl(unsigned __int64 auiArg0, unsigned int auiArg1)
{
	hkMapBase_clearAndDeallocate_uint64(auiArg0, hkContainerHeapAllocator_s_alloc);
	hkMapBase_dtor_uint64(auiArg0);
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	if (auiArg0)
	{
	Result2* r2 = (Result2*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	r2->p58->V2(auiArg0, 0x10);
	}
	}
	return auiArg0;
}
}   // namespace ns_hkPointerMap_scalar_deleting_dtor_hkDataArrayImpl

// @f4 0x1417cf650
namespace ns_ArrayArrayImplementation_scalar_deleting_dtor {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

extern void ArrayArrayImplementation_dtor(hkReferencedObject* self);   // the class's destructor, out of line

// scalar deleting destructor of a Havok referenced object (HK_DECLARE_CLASS_ALLOCATOR delete)
void* ArrayArrayImplementation_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    ArrayArrayImplementation_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x30);
    }
    return self;
}
}   // namespace ns_ArrayArrayImplementation_scalar_deleting_dtor

// @f4 0x1417cf6b0
namespace ns_ArrayOfTuplesImplementation_scalar_deleting_dtor {
extern const void* const ArrayOfTuplesImplementation_vftable[];
extern const void* const hkDataRefCounted_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void* (__stdcall* imp_TlsGetValue)(uint32_t index);

struct RefCounted {
    virtual void unk00(int flags);
    uint32_t unk08;
    uint32_t refCount;
};

struct ArrayOfTuples {
    const void* const* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t field10;
    uint32_t unk14;
    RefCounted* unk18;
    uint64_t unk20;
    RefCounted* unk28;
};

struct Object {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* memory, uint32_t size);
};

struct TlsBlock {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t field10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    Object* allocator;
};

void* ArrayOfTuplesImplementation_scalar_deleting_dtor(ArrayOfTuples* object, uint32_t flags)
{
    object->vtable = ArrayOfTuplesImplementation_vftable;

    RefCounted* first = object->unk18;
    if (first != 0 && --first->refCount == 0)
        first->unk00(1);

    RefCounted* second = object->unk28;
    if (second != 0 && --second->refCount == 0)
        second->unk00(1);

    object->vtable = hkDataRefCounted_vftable;

    if (flags & 1)
    {
        uint32_t size = 0x30;
        uint16_t stored = *(uint16_t*)((uint8_t*)object + 0xa);
        if (stored != 0xffff)
            size = stored;

        TlsBlock* tls = (TlsBlock*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
        Object* allocator = tls->allocator;
        allocator->unk10(object, size);
    }

    return object;
}
}   // namespace ns_ArrayOfTuplesImplementation_scalar_deleting_dtor

// @f4 0x1417cf750
namespace ns_ByteArrayImplementation_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() throw() {}

    void operator delete(void* p, size_t nbytes)
    {
        hkDataRefCounted* object = static_cast<hkDataRefCounted*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags == 0xFFFF ? (int)nbytes : object->m_memSizeAndFlags);
    }

    uint16_t m_referenceCount;          // 0x08
    uint16_t m_memSizeAndFlags;         // 0x0A
};

class hkDataAllocator
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Free(void* p, uint32_t count);     // 0x20
};

struct hkDataWorldHolder
{
    char pad00[0x18];
    hkDataAllocator* allocator;         // 0x18
};

template <class T>
struct hkArrayBase
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void _clearAndDeallocate(hkDataAllocator& alloc)
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc.Free(m_data, getCapacity() * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    T* m_data;                          // 0x10
    int m_size;                         // 0x18
    int m_capacityAndFlags;             // 0x1C
};

template <class T>
class BasicArrayImplementation : public hkDataRefCounted
{
public:
    virtual ~BasicArrayImplementation() throw()
    {
        m_array._clearAndDeallocate(*m_world->allocator);
    }
    void* ByteArrayImplementation_scalar_deleting_dtor(uint32_t flags);
    hkArrayBase<T> m_array;   // 0x10
    hkDataWorldHolder* m_world;         // 0x20
    char pad28[0x8];
};
template <class T>
void* BasicArrayImplementation<T>::ByteArrayImplementation_scalar_deleting_dtor(uint32_t flags)
{
    this->BasicArrayImplementation<T>::~BasicArrayImplementation();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
template class BasicArrayImplementation<unsigned char>;
}   // namespace ns_ByteArrayImplementation_scalar_deleting_dtor

// @f4 0x1417cf800
namespace ns_CstringArrayImplementation_scalar_deleting_dtor {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

extern void CstringArrayImplementation_dtor(hkReferencedObject* self);   // the class's destructor, out of line

// scalar deleting destructor of a Havok referenced object (HK_DECLARE_CLASS_ALLOCATOR delete)
void* CstringArrayImplementation_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    CstringArrayImplementation_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x30);
    }
    return self;
}
}   // namespace ns_CstringArrayImplementation_scalar_deleting_dtor

// @f4 0x1417cf860
namespace ns_hkDataClassDict_Enum_scalar_deleting_dtor {
class DispatchInterface_2f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

extern uint32_t hkMemoryRouter_s_memoryRouter;

uint64_t hkDataClassDict_Enum_scalar_deleting_dtor(uint64_t arg1, uint64_t arg2)
{
    if (!((static_cast<uint8_t>(arg2) & 1) == 0)) {
        if (!(arg1 == 0)) {
            const uint32_t value191 = hkMemoryRouter_s_memoryRouter;
            const uint64_t callResult251 = reinterpret_cast<uintptr_t>(TlsGetValue(static_cast<DWORD>(value191)));
            const uint64_t value401 = *reinterpret_cast<const uint64_t*>(callResult251 + 0x58);
            const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value401);
            reinterpret_cast<DispatchInterface_2f*>(value401)->Invoke(arg1, 0x18);
        }
    }
    return arg1;
}
}   // namespace ns_hkDataClassDict_Enum_scalar_deleting_dtor

// @f4 0x1417cf8a0
namespace ns_InternedStringRefCounted_scalar_deleting_dtor {
struct Object;
struct Result0;
class Type2_58;

struct Object
{
	void** pVtable;
	char pad08[0x2];
	unsigned short ua;
};

struct Result0
{
	char pad00[0x58];
	Type2_58* p58;
};

class Type2_58
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2(Object*, unsigned int);
};

extern unsigned int hkMemoryRouter_s_memoryRouter;
extern void* hkBaseObject_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

Object* InternedStringRefCounted_scalar_deleting_dtor(Object* apThis, unsigned char auiArg1)
{
	apThis->pVtable = hkBaseObject_vftable;
	if (((unsigned char)auiArg1 & 1))
	{
	unsigned short v0 = apThis->ua;
	unsigned int v1;
	v1 = 0x18;
	if ((unsigned short)v0 != 0xffff)
	{
	v1 = (unsigned short)v0;
	}
	Result0* r0 = (Result0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	r0->p58->V2(apThis, v1);
	}
	return apThis;
}
}   // namespace ns_InternedStringRefCounted_scalar_deleting_dtor

// @f4 0x1417cf900
namespace ns_StructArrayImplementation_Object_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter (TLS slot of the thread's router)

// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// src: Havok (hkMemoryRouter, one per thread, found through a TLS slot)
class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    void* m_stack[11];          // 00 hkMemoryRouter::Stack, not used here
    hkMemoryAllocator* m_heap;  // 58
};

// src: RTTI (hkDataRefCounted)
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() {}

    uint16_t m_externalCount;  // 08
    uint16_t m_memSize;        // 0a 0xffff: allocated with the class size
    int m_count;               // 0c
};


// src: RTTI (StructArrayImplementation::Object, the hkDataObject view of one element of a struct array)
class StructArrayImplementation
{
public:
    class Object : public hkDataRefCounted
    {
    public:
        Object* ScalarDeletingDestructor(unsigned int flags);

        static void operator delete(void* p)
        {
            Object* object = static_cast<Object*>(p);
            int size = object->m_memSize == 0xffff ? sizeof(Object) : object->m_memSize;
            hkMemoryRouter::getInstance().heap().blockFree(p, size);
        }

        StructArrayImplementation* m_impl;  // 10
        int m_index;                        // 18
    };
};

// src: RTTI, virtual slot 0 (scalar deleting destructor)
StructArrayImplementation::Object* StructArrayImplementation::Object::ScalarDeletingDestructor(unsigned int flags)
{
    this->Object::~Object();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_StructArrayImplementation_Object_scalar_deleting_dtor

// @f4 0x1417cf960
namespace ns_hkDataWorldDict_ObjectTracker_scalar_deleting_dtor {
struct Result1;
class Type1_58;

struct Result1
{
	char pad00[0x58];
	Type1_58* p58;
};

class Type1_58
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2(unsigned __int64, unsigned int);
};

extern unsigned int hkMemoryRouter_s_memoryRouter;
void hkDataWorldDict_ObjectTracker_dtor();
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

unsigned __int64 hkDataWorldDict_ObjectTracker_scalar_deleting_dtor(unsigned __int64 auiArg0, unsigned int auiArg1)
{
	hkDataWorldDict_ObjectTracker_dtor();
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	if (auiArg0)
	{
	Result1* r1 = (Result1*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	r1->p58->V2(auiArg0, 0xb8);
	}
	}
	return auiArg0;
}
}   // namespace ns_hkDataWorldDict_ObjectTracker_scalar_deleting_dtor

// @f4 0x1417cf9b0
namespace ns_PointerArrayImplementation_scalar_deleting_dtor {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

extern void PointerArrayImplementation_dtor(hkReferencedObject* self);   // the class's destructor, out of line

// scalar deleting destructor of a Havok referenced object (HK_DECLARE_CLASS_ALLOCATOR delete)
void* PointerArrayImplementation_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    PointerArrayImplementation_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x30);
    }
    return self;
}
}   // namespace ns_PointerArrayImplementation_scalar_deleting_dtor

// @f4 0x1417cfa10
namespace ns_RealArrayImplementation_scalar_deleting_dtor {
// G030 (havok): referenced-array re-seat, 165 B. The object opens as the
// basic-array view, borrows the referenced block's resize operation while
// its count word is unflagged (the capacity field uses bit 31 as the
// "never allocated" sentinel, so the signed high-bit test guards the
// resize and CAPACITY_MASK 0x3fffffff strips the flag bits), then
// re-stamps as the data-ref object with buffers and counters cleared,
// and frees through the referenced-object class delete when the
// deleting flag is on.
// Field layout verified from the pack of the claim: vft +0x00, u64 word
// +0x08, data +0x10, dword flag field +0x18 (32-bit zero before the
// branch), signed count/capacity word +0x1c, block +0x20. The byte span
// keeps its own mask and multiply: (cf & 0x3fffffff) * 4 stays and+shl,
// while (x & 0x3fffffff) << 2 gets folded into a scaled lea by the
// compiler. m_block is a volatile member (property of the stand-in type,
// cf. R1510/L520 — not a volatile local) which pins the count read and
// the ops dereference at their shipped positions.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;    // hkMemoryRouter::s_memoryRouter TLS index
extern unsigned char BasicArrayImplementation_float_vftable[]; // BasicArrayImplementation<char> vftable
extern unsigned char hkDataRefCounted_vftable[]; // hkDataRefCounted vftable

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;
typedef int hkInt32;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int nbytes);                   // vft slot +0x8
    virtual void blockFree(void* objectMemory, unsigned int nbytes);  // vft slot +0x10
};

class hkArrayOps {
public:
    virtual ~hkArrayOps();
    virtual void vslot1(); virtual void vslot2(); virtual void vslot3();
    virtual void resizeBytes(void* data, unsigned int nbytes);       // vft slot +0x20
};

struct hkDataRefCountedStub {
    void** volatile m_vft;      // +0x00
    void* m_reserved0;          // +0x08
    void* m_data;               // +0x10
    hkUint32 m_extra;           // +0x18 (dword zero store before the branch)
    hkInt32 m_countFlag;        // +0x1c capacity word with the flag bits
    void* volatile m_block;     // +0x20
};

void* RealArrayImplementation_scalar_deleting_dtor(void* self, hkUint32 flags)
{
    hkDataRefCountedStub* o = static_cast<hkDataRefCountedStub*>(self);
    o->m_vft = reinterpret_cast<void**>(BasicArrayImplementation_float_vftable);                 // base-view ctor vft
    hkUptr blk = reinterpret_cast<hkUptr>(o->m_block);
    hkArrayOps* ops = *reinterpret_cast<hkArrayOps**>(reinterpret_cast<char*>(blk) + 0x18);
    hkInt32 cf = o->m_countFlag;
    o->m_extra = 0;
    if (cf >= 0) {                                                      // signed: high bit set = no resize
        ops->resizeBytes(o->m_data, (cf & 0x3fffffff) * 4);             // strip flags, elements * sizeof(elem)
    }
    o->m_data = 0;
    o->m_countFlag = static_cast<hkInt32>(0x80000000);                  // sentinel: re-stamped object owns nothing
    o->m_vft = reinterpret_cast<void**>(hkDataRefCounted_vftable);                 // data-ref vft
    if (flags & 1) {                                                    // deleting destructor
        hkUint32 n = 0x30;
        const unsigned short stored = *reinterpret_cast<unsigned short*>(
            static_cast<char*>(self) + 0xa);                            // memSizeAndRefCount high half
        if (stored != 0xffff) {
            n = stored;
        }
        hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
            static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)) + 0x58);
        heap->blockFree(self, n);
    }
    return self;
}
}   // namespace ns_RealArrayImplementation_scalar_deleting_dtor

// @f4 0x1417cfac0
namespace ns_RealArrayView_scalar_deleting_dtor {
struct Object;
struct Result0;
class Type2_58;

struct Object
{
	void** pVtable;
	char pad08[0x2];
	unsigned short ua;
};

struct Result0
{
	char pad00[0x58];
	Type2_58* p58;
};

class Type2_58
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2(Object*, unsigned int);
};

extern unsigned int hkMemoryRouter_s_memoryRouter;
extern void* hkDataRefCounted_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

Object* RealArrayView_scalar_deleting_dtor(Object* apThis, unsigned char auiArg1)
{
	apThis->pVtable = hkDataRefCounted_vftable;
	if (((unsigned char)auiArg1 & 1))
	{
	unsigned short v0 = apThis->ua;
	unsigned int v1;
	v1 = 0x28;
	if ((unsigned short)v0 != 0xffff)
	{
	v1 = (unsigned short)v0;
	}
	Result0* r0 = (Result0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	r0->p58->V2(apThis, v1);
	}
	return apThis;
}
}   // namespace ns_RealArrayView_scalar_deleting_dtor

// @f4 0x1417cfb20
namespace ns_StructArrayImplementation_scalar_deleting_dtor {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

extern void StructArrayImplementation_dtor(hkReferencedObject* self);   // the class's destructor, out of line

// scalar deleting destructor of a Havok referenced object (HK_DECLARE_CLASS_ALLOCATOR delete)
void* StructArrayImplementation_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    StructArrayImplementation_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x40);
    }
    return self;
}
}   // namespace ns_StructArrayImplementation_scalar_deleting_dtor

// @f4 0x1417cfb80
namespace ns_VariableIntArrayImplementation_scalar_deleting_dtor {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

extern void VariableIntArrayImplementation_dtor(hkReferencedObject* self);   // the class's destructor, out of line

// scalar deleting destructor of a Havok referenced object (HK_DECLARE_CLASS_ALLOCATOR delete)
void* VariableIntArrayImplementation_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    VariableIntArrayImplementation_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x48);
    }
    return self;
}
}   // namespace ns_VariableIntArrayImplementation_scalar_deleting_dtor

// @f4 0x1417cfbe0
namespace ns_VecArrayImplementation_scalar_deleting_dtor {
// G030 (havok): referenced-array re-seat, 165 B. The object opens as the
// basic-array view, borrows the referenced block's resize operation while
// its count word is unflagged (the capacity field uses bit 31 as the
// "never allocated" sentinel, so the signed high-bit test guards the
// resize and CAPACITY_MASK 0x3fffffff strips the flag bits), then
// re-stamps as the data-ref object with buffers and counters cleared,
// and frees through the referenced-object class delete when the
// deleting flag is on.
// Field layout verified from the pack of the claim: vft +0x00, u64 word
// +0x08, data +0x10, dword flag field +0x18 (32-bit zero before the
// branch), signed count/capacity word +0x1c, block +0x20. The byte span
// keeps its own mask and multiply: (cf & 0x3fffffff) * 4 stays and+shl,
// while (x & 0x3fffffff) << 2 gets folded into a scaled lea by the
// compiler. m_block is a volatile member (property of the stand-in type,
// cf. R1510/L520 — not a volatile local) which pins the count read and
// the ops dereference at their shipped positions.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;    // hkMemoryRouter::s_memoryRouter TLS index
extern unsigned char VecArrayImplementation_vftable[]; // BasicArrayImplementation<char> vftable
extern unsigned char hkDataRefCounted_vftable[]; // hkDataRefCounted vftable

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;
typedef int hkInt32;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int nbytes);                   // vft slot +0x8
    virtual void blockFree(void* objectMemory, unsigned int nbytes);  // vft slot +0x10
};

class hkArrayOps {
public:
    virtual ~hkArrayOps();
    virtual void vslot1(); virtual void vslot2(); virtual void vslot3();
    virtual void resizeBytes(void* data, unsigned int nbytes);       // vft slot +0x20
};

struct hkDataRefCountedStub {
    void** volatile m_vft;      // +0x00
    void* m_reserved0;          // +0x08
    void* m_data;               // +0x10
    hkUint32 m_extra;           // +0x18 (dword zero store before the branch)
    hkInt32 m_countFlag;        // +0x1c capacity word with the flag bits
    void* volatile m_block;     // +0x20
};

void* VecArrayImplementation_scalar_deleting_dtor(void* self, hkUint32 flags)
{
    hkDataRefCountedStub* o = static_cast<hkDataRefCountedStub*>(self);
    o->m_vft = reinterpret_cast<void**>(VecArrayImplementation_vftable);                 // base-view ctor vft
    hkUptr blk = reinterpret_cast<hkUptr>(o->m_block);
    hkArrayOps* ops = *reinterpret_cast<hkArrayOps**>(reinterpret_cast<char*>(blk) + 0x18);
    hkInt32 cf = o->m_countFlag;
    o->m_extra = 0;
    if (cf >= 0) {                                                      // signed: high bit set = no resize
        ops->resizeBytes(o->m_data, (cf & 0x3fffffff) * 4);             // strip flags, elements * sizeof(elem)
    }
    o->m_data = 0;
    o->m_countFlag = static_cast<hkInt32>(0x80000000);                  // sentinel: re-stamped object owns nothing
    o->m_vft = reinterpret_cast<void**>(hkDataRefCounted_vftable);                 // data-ref vft
    if (flags & 1) {                                                    // deleting destructor
        hkUint32 n = 0x30;
        const unsigned short stored = *reinterpret_cast<unsigned short*>(
            static_cast<char*>(self) + 0xa);                            // memSizeAndRefCount high half
        if (stored != 0xffff) {
            n = stored;
        }
        hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
            static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)) + 0x58);
        heap->blockFree(self, n);
    }
    return self;
}
}   // namespace ns_VecArrayImplementation_scalar_deleting_dtor

// @f4 0x1417cfc90
namespace ns_ArrayOfTuplesImplementation_View_scalar_deleting_dtor {
// ArrayOfTuplesImplementation::View::`scalar deleting destructor'  // src: PDB 1.10.155

extern const unsigned char hkDataRefCounted_vftable[];  // hkDataRefCounted::`vftable'
extern unsigned hkMemoryRouter_s_memoryRouter;               // hkMemoryRouter::s_memoryRouter.m_slotID

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

// src: PDB 1.10.155 hkMemoryAllocator
struct hkMemoryAllocator
{
    virtual void* blockAlloc(int numBytes);
    virtual void* fastBlockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// src: PDB 1.10.155 hkMemoryRouter
struct hkMemoryRouter
{
    unsigned char stack[0x50];
    hkMemoryAllocator* m_temp;
    hkMemoryAllocator* m_heap;
};

// src: PDB 1.10.155 hkDataRefCounted (the base whose fields this destructor uses)
struct View
{
    const unsigned char* vftable;              // 0x00
    unsigned char padding[2];                  // 0x08
    unsigned short m_memSizeAndExternalCount;  // 0x0a (high half of the dword)
};

// Restores the base vtable, then frees the object's storage when the flags ask for it.
View* ArrayOfTuplesImplementation_View_scalar_deleting_dtor(View* self, char flags)
{
    self->vftable = hkDataRefCounted_vftable;
    if ((flags & 1) != 0)
    {
        unsigned int size = 32;
        if (self->m_memSizeAndExternalCount != (unsigned short)0xffff)
            size = self->m_memSizeAndExternalCount;

        hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        router->m_heap->blockFree(self, (int)size);
    }
    return self;
}
}   // namespace ns_ArrayOfTuplesImplementation_View_scalar_deleting_dtor

// @f4 0x1417cfcf0
namespace ns_hkDataArrayImpl_scalar_deleting_dtor {
// src: PC_PDB_2019 0x1417cfcf0
// hkbLayerGeneratorInternalState's scalar deleting destructor: frees the layer state array, then (when asked)
// returns the object to the thread's Havok heap using its recorded allocation size.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkContainerHeapAllocator
{
    class Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get();
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
};

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
extern unsigned long hkMemoryRouter_s_memoryRouter;                         // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryAllocator& hkContainerHeapAllocator::get()
{
    return hkContainerHeapAllocator_s_alloc;
}

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

template <typename T, typename Allocator>
class hkArray
{
public:
    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() {}

    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class __declspec(novtable) hkDataArrayImpl : public hkDataRefCounted
{
public:
    virtual ~hkDataArrayImpl() {}

    void operator delete(void* p)
    {
        hkDataRefCounted* b = static_cast<hkDataRefCounted*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hkDataArrayImpl) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* hkDataArrayImpl_scalar_deleting_dtor(unsigned int auiFlags);
};

// The compiler-generated deleting destructor, written out under the placeholder name.
void* hkDataArrayImpl::hkDataArrayImpl_scalar_deleting_dtor(unsigned int auiFlags)
{
    this->hkDataArrayImpl::~hkDataArrayImpl();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_hkDataArrayImpl_scalar_deleting_dtor

// @f4 0x1417cfd50
namespace ns_hkDataClassDict_scalar_deleting_dtor {
// src: PC_PDB_2019 0x1417cfd50
// hkDataClassDict's vector deleting destructor: runs the destructor, then (when asked) returns the object to the thread's
// Havok heap using its recorded allocation size (or the class size when none was recorded).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class __declspec(novtable) hkDataClassDict : public hkReferencedObject
{
public:
    virtual ~hkDataClassDict();

    void operator delete(void* p)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hkDataClassDict) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* hkDataClassDict_scalar_deleting_dtor(unsigned int auiFlags);

    uint8_t unk10[0x60 - 0x10];
};

// The compiler-generated vector deleting destructor, written out under the placeholder name.
void* hkDataClassDict::hkDataClassDict_scalar_deleting_dtor(unsigned int auiFlags)
{
    this->hkDataClassDict::~hkDataClassDict();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_hkDataClassDict_scalar_deleting_dtor

// @f4 0x1417cfdb0
namespace ns_hkDataClassImpl_scalar_deleting_dtor {
// src: PC_PDB_2019 0x1417cfdb0
// hkbLayerGeneratorInternalState's scalar deleting destructor: frees the layer state array, then (when asked)
// returns the object to the thread's Havok heap using its recorded allocation size.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkContainerHeapAllocator
{
    class Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get();
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
};

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
extern unsigned long hkMemoryRouter_s_memoryRouter;                         // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryAllocator& hkContainerHeapAllocator::get()
{
    return hkContainerHeapAllocator_s_alloc;
}

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

template <typename T, typename Allocator>
class hkArray
{
public:
    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() {}

    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class __declspec(novtable) hkDataClassImpl : public hkDataRefCounted
{
public:
    virtual ~hkDataClassImpl() {}

    void operator delete(void* p)
    {
        hkDataRefCounted* b = static_cast<hkDataRefCounted*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hkDataClassImpl) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* hkDataClassImpl_scalar_deleting_dtor(unsigned int auiFlags);
};

// The compiler-generated deleting destructor, written out under the placeholder name.
void* hkDataClassImpl::hkDataClassImpl_scalar_deleting_dtor(unsigned int auiFlags)
{
    this->hkDataClassImpl::~hkDataClassImpl();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_hkDataClassImpl_scalar_deleting_dtor

// @f4 0x1417cfe10
namespace ns_hkDataObjectDict_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0x4];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0(int);
    uint8_t pad8[0x4];
    int mc; // +0xc
};

struct Object3
{
    uint8_t pad0[0x58];
    Object4* m58; // +0x58
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkDataRefCounted_vftable[];
extern unsigned char hkDataObjectDict_vftable[];
void hkDataObjectDict_selfDestruct(Object*, int);
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

void* hkDataObjectDict_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = hkDataObjectDict_vftable;
    hkDataObjectDict_selfDestruct(apArg1, apArg2);
    if (apArg1->m10 != 0)
    {
        Object2* value2 = apArg1->m10;
        if (--apArg1->m10->mc == 0)
        {
            value2->vf0(1);
        }
    }
    apArg1->m10 = 0;
    apArg1->m0 = hkDataRefCounted_vftable;
    if ((apArg2 & 1) != 0)
    {
        int value4 = 0x30;
        if (apArg1->ma != 0xffff)
        {
            value4 = apArg1->ma;
        }
        Object3* result3 = (Object3*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result3->m58->vf2(apArg1, value4);
    }
    return apArg1;
}
}   // namespace ns_hkDataObjectDict_scalar_deleting_dtor

// @f4 0x1417cfea0
namespace ns_hkDataObjectImpl_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)

class hkMemoryAllocatorR
{
public:
    virtual ~hkMemoryAllocatorR();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocatorR& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocatorR* m_heap;          // 0x58
};

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() throw() {}
    uint16_t m_pad08;                   // 0x08
    uint16_t m_memSizeAndFlags;         // 0x0A
    char pad0C[4];
};

// src: PC_PDB_2019 0x1417cfea0
class __declspec(novtable) hkDataObjectImpl : public hkDataRefCounted
{
public:
    virtual ~hkDataObjectImpl() throw() {}

    void operator delete(void* p, size_t nbytes)
    {
        hkDataObjectImpl* object = static_cast<hkDataObjectImpl*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags == 0xFFFF ? (int)nbytes : object->m_memSizeAndFlags);
    }

    void* hkDataObjectImpl_scalar_deleting_dtor(uint32_t flags);
};

void* hkDataObjectImpl::hkDataObjectImpl_scalar_deleting_dtor(uint32_t flags)
{
    this->hkDataObjectImpl::~hkDataObjectImpl();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
}   // namespace ns_hkDataObjectImpl_scalar_deleting_dtor

// @f4 0x1417cff00
namespace ns_hkDataRefCounted_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)

// src: Havok SDK (hkMemoryAllocator virtual order)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

// src: RTTI
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() throw() {}

    // HK_DECLARE_CLASS_ALLOCATOR: frees through the thread's Havok heap.
    void operator delete(void* p, size_t nbytes)
    {
        hkDataRefCounted* object = static_cast<hkDataRefCounted*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_count == 0xFFFF ? (int)nbytes : object->m_count);
    }

    void* hkDataRefCounted_scalar_deleting_dtor(uint32_t flags);

    uint16_t m_memSize;     // 0x08
    uint16_t m_count;       // 0x0a
    uint32_t pad0c;
};

void* hkDataRefCounted::hkDataRefCounted_scalar_deleting_dtor(uint32_t flags)
{
    this->hkDataRefCounted::~hkDataRefCounted();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
}   // namespace ns_hkDataRefCounted_scalar_deleting_dtor

// @f4 0x1417cff60
namespace ns_hkDataWorld_scalar_deleting_dtor {
// src: PC_PDB_2019 0x1417cff60
// hkbLayerGeneratorInternalState's scalar deleting destructor: frees the layer state array, then (when asked)
// returns the object to the thread's Havok heap using its recorded allocation size.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkContainerHeapAllocator
{
    class Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get();
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
};

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
extern unsigned long hkMemoryRouter_s_memoryRouter;                         // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryAllocator& hkContainerHeapAllocator::get()
{
    return hkContainerHeapAllocator_s_alloc;
}

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

template <typename T, typename Allocator>
class hkArray
{
public:
    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class __declspec(novtable) hkDataWorld : public hkReferencedObject
{
public:
    virtual ~hkDataWorld() {}

    void operator delete(void* p)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hkDataWorld) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* hkDataWorld_scalar_deleting_dtor(unsigned int auiFlags);
};

// The compiler-generated deleting destructor, written out under the placeholder name.
void* hkDataWorld::hkDataWorld_scalar_deleting_dtor(unsigned int auiFlags)
{
    this->hkDataWorld::~hkDataWorld();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_hkDataWorld_scalar_deleting_dtor

// @f4 0x1417cffc0
namespace ns_hkDataWorldDict_scalar_deleting_dtor {
// src: PC_PDB_2019 0x1417cffc0
// hkDataWorldDict's vector deleting destructor: runs the destructor, then (when asked) returns the object to the thread's
// Havok heap using its recorded allocation size (or the class size when none was recorded).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class __declspec(novtable) hkDataWorldDict : public hkReferencedObject
{
public:
    virtual ~hkDataWorldDict();

    void operator delete(void* p)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hkDataWorldDict) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* hkDataWorldDict_scalar_deleting_dtor(unsigned int auiFlags);

    uint8_t unk10[0x120 - 0x10];
};

// The compiler-generated vector deleting destructor, written out under the placeholder name.
void* hkDataWorldDict::hkDataWorldDict_scalar_deleting_dtor(unsigned int auiFlags)
{
    this->hkDataWorldDict::~hkDataWorldDict();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_hkDataWorldDict_scalar_deleting_dtor

// @f4 0x1417d02c0
namespace ns_hkArrayBase_hkDataClassDict_Enum_clearAndDeallocate {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hkDataClassDict_Enum_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hkDataClassDict_Enum_clearAndDeallocate(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkDataClassDict_Enum_clearAndDeallocate

// @f4 0x1417d0320
namespace ns_hkArrayBase_hkDataArrayImpl_clearAndDeallocate {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// A Havok array of pointer-sized elements.
struct hkPointerArray {
    enum {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = (int)0x80000000
    };

    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: reasoned name (Havok hkArrayBase::_clearAndDeallocate)
void hkPointerArray::clearAndDeallocate(hkMemoryAllocator& alloc)
{
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * (int)sizeof(void*));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hkDataArrayImpl_clearAndDeallocate

// @f4 0x1417d0380
namespace ns_hkArrayBase_hkDataClassDict_clearAndDeallocate {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hkDataClassDict_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hkDataClassDict_clearAndDeallocate(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkDataClassDict_clearAndDeallocate

// @f4 0x1417d03e0
namespace ns_hkArrayBase_hkDataObjectDict_clearAndDeallocate {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hkDataObjectDict_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hkDataObjectDict_clearAndDeallocate(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkDataObjectDict_clearAndDeallocate

// @f4 0x1417d0440
namespace ns_hkArrayBase_hkDataObjectImpl_clearAndDeallocate {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hkDataObjectImpl_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hkDataObjectImpl_clearAndDeallocate(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkDataObjectImpl_clearAndDeallocate

// @f4 0x1417d04a0
namespace ns_hkArrayBase_hkDataClassDict_Enum_Item_clearAndDeallocate {
struct Element { void* agent; void* collidable; };
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hkDataClassDict_Enum_Item_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hkDataClassDict_Enum_Item_clearAndDeallocate(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkDataClassDict_Enum_Item_clearAndDeallocate

// @f4 0x1417d0500
namespace ns_hkArrayBase_hkDataClass_Cinfo_Member_clearAndDeallocate {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// A 24-byte array element; its fields are not used here.
struct hkArrayElement {
    void* first;
    void* second;
    void* third;
};

template <typename T>
struct hkArray {
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: reasoned name (hkArray::_clearAndDeallocate for a 24-byte element)
void hkArray_ClearAndDeallocate(hkArray<hkArrayElement>* array, hkMemoryAllocator& alloc)
{
    array->_clearAndDeallocate(alloc);
}
}   // namespace ns_hkArrayBase_hkDataClass_Cinfo_Member_clearAndDeallocate

// @f4 0x1417d0550
namespace ns_hkArrayBase_StructArrayImplementation_MemberData_clearAndDeallocate {
struct Element { void* agent; void* collidable; };
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_StructArrayImplementation_MemberData_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_StructArrayImplementation_MemberData_clearAndDeallocate(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_StructArrayImplementation_MemberData_clearAndDeallocate

// @f4 0x1417d05b0
namespace ns_hkArrayBase_hkDataObjectDict_MemberData_clearAndDeallocate {
struct Element { void* agent; void* collidable; };
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hkDataObjectDict_MemberData_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hkDataObjectDict_MemberData_clearAndDeallocate(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkDataObjectDict_MemberData_clearAndDeallocate

// @f4 0x1417d0610
namespace ns_hkArrayBase_hkDataClassDict_MemberInfo_clearAndDeallocate {
struct Element { const char* name; int type; const char* valueClass; int flags; };
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hkDataClassDict_MemberInfo_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hkDataClassDict_MemberInfo_clearAndDeallocate(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkDataClassDict_MemberInfo_clearAndDeallocate

// @f4 0x1417d0670
namespace ns_hkArrayBase_clearAndDeallocate_hkSerializeMultiMap_hkDataClassDict {
struct Element { void* agent; void* collidable; };
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_hkSerializeMultiMap_hkDataClassDict(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate_hkSerializeMultiMap_hkDataClassDict(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkSerializeMultiMap_hkDataClassDict

// @f4 0x1417d06d0
namespace ns_hkArrayBase_clearAndDeallocate_hkDataObjectDict {
struct Element { void* agent; void* collidable; };
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_hkDataObjectDict(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate_hkDataObjectDict(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkDataObjectDict

// @f4 0x1417d0730
namespace ns_hkArrayBase_hkDataClass_MemberInfo_clearAndDeallocate {
struct Element { const char* name; int type; const char* valueClass; int flags; };
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hkDataClass_MemberInfo_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hkDataClass_MemberInfo_clearAndDeallocate(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkDataClass_MemberInfo_clearAndDeallocate

// @f4 0x1417d0790
namespace ns_hkArrayBase_int64_clearAndDeallocate {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_int64_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_int64_clearAndDeallocate(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_int64_clearAndDeallocate

// @f4 0x1417d07f0
namespace ns_hkArrayBase_hkDataArrayImpl_expandBy {
struct PodArray;

// The stateless allocator of a POD array.
struct ArrayAllocator {
    void hkArrayUtil_reserve(void* heap, PodArray* array, int32_t capacity, int32_t elementSize);
};

struct PodArray {
    void** hkArrayBase_hkDataArrayImpl_expandBy(void* heap, int32_t count);

    void** data;
    int32_t size;
    uint32_t capacityAndFlags;
};

// Makes room for count more elements (at least doubling) and returns the first new one.
void** PodArray::hkArrayBase_hkDataArrayImpl_expandBy(void* heap, int32_t count) {
    int32_t oldSize = size;
    int32_t capacity = capacityAndFlags & 0x3FFFFFFF;
    int32_t needed = oldSize + count;
    if (capacity < needed) {
        int32_t doubled = capacity * 2;
        ArrayAllocator allocator;
        allocator.hkArrayUtil_reserve(heap, this, needed < doubled ? doubled : needed, 8);
    }
    size += count;
    return data + oldSize;
}
}   // namespace ns_hkArrayBase_hkDataArrayImpl_expandBy

// @f4 0x1417d0860
namespace ns_hkArrayBase_StructArrayImplementation_MemberData_expandOne {
struct Entry
{
    uint64_t unknown000;
    uint8_t unknown008[8];
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacity;
};

void hkArrayUtil_reserveMore(void* source, Array* array, int entrySize);

Entry* hkArrayBase_StructArrayImplementation_MemberData_expandOne(Array* array, void* source)
{
    if (array->count == (array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(source, array, sizeof(Entry));
    Entry* entry = array->entries + array->count;
    if (entry != nullptr)
        entry->unknown000 = 0;
    return array->entries + array->count++;
}
}   // namespace ns_hkArrayBase_StructArrayImplementation_MemberData_expandOne

// @f4 0x1417d08c0
namespace ns_hkArrayBase_hkDataObjectDict_MemberData_expandOne {
struct ArrayAllocator;
struct ArrayEntry
{
    void* object;
    uint64_t metadata;

    ArrayEntry() : object(0) {}
};

struct EntryArray
{
    ArrayEntry* entries;
    int32_t count;
    int32_t capacityAndFlags;

    ArrayEntry* hkArrayBase_hkDataObjectDict_MemberData_expandOne(ArrayAllocator* allocator);
};

void hkArrayUtil_reserveMore(ArrayAllocator* allocator, EntryArray* array, int32_t entrySize);

ArrayEntry* EntryArray::hkArrayBase_hkDataObjectDict_MemberData_expandOne(ArrayAllocator* allocator)
{
    if (count == (capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(allocator, this, sizeof(ArrayEntry));

    new (&entries[count]) ArrayEntry;
    return &entries[count++];
}
}   // namespace ns_hkArrayBase_hkDataObjectDict_MemberData_expandOne

// @f4 0x1417d0920
namespace ns_hkArrayBase_expandOne_hkDataClassDict_hkPointerMap {
struct Entry
{
    uint8_t data[0x10];
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacity;
};

void hkArrayUtil_reserveMore(void* source, Array* array, int entrySize);

Entry* hkArrayBase_expandOne_hkDataClassDict_hkPointerMap(Array* array, void* source)
{
    if (array->count == (array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(source, array, sizeof(Entry));
    return array->entries + array->count++;
}
}   // namespace ns_hkArrayBase_expandOne_hkDataClassDict_hkPointerMap

// @f4 0x1417d0970
namespace ns_hkArrayBase_expandOne_hkDataObjectDict {
struct Element { void* object; void* context; };
struct Allocator;
struct Array;
void hkArrayUtil_reserveMore(Allocator& allocator, Array* array, int elementSize);
struct Array
{
    Element* data;
    int count;
    int capacity;
    Element& hkArrayBase_expandOne_hkDataObjectDict(Allocator& allocator);
};

// src: New Vegas Havok array expansion reference.
Element& Array::hkArrayBase_expandOne_hkDataObjectDict(Allocator& allocator)
{
    if (count == (capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(allocator, this, sizeof(Element));
    return data[count++];
}
}   // namespace ns_hkArrayBase_expandOne_hkDataObjectDict

// @f4 0x1417d0b20
namespace ns_StructArrayImplementation_findOrAdd {
struct Elem
{
    void* key;
    void* value;
};

class Container
{
public:
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual int GetNext();          // 0x28

    int Find(void* const* item) const
    {
        for (int i = 0; i < count; ++i)
        {
            if (entries[i].key == *item)
                return i;
        }
        return -1;
    }

    int StructArrayImplementation_addMember_hkDataClassDict(void* const* item, int index) throw();
    int StructArrayImplementation_findOrAdd(void* const* item);

    char pad08[8];
    Elem* entries;        // 0x10
    int count;                      // 0x18
};

int Container::StructArrayImplementation_findOrAdd(void* const* item)
{
    int index = Find(item);
    if (index != -1)
        return index;
    return StructArrayImplementation_addMember_hkDataClassDict(item, GetNext());
}
}   // namespace ns_StructArrayImplementation_findOrAdd

// @f4 0x1417d0c10
namespace ns_hkDataObjectDict_hasMember_InternedString {
namespace
{
struct InternedString
{
    const char* m_str;
};
}

class hkDataObjectImpl
{
public:
    virtual ~hkDataObjectImpl() {}
    int32_t m_memSizeAndFlags;
    int32_t m_refCount;
};

class hkDataClassDict
{
public:
    struct Member
    {
        InternedString m_name;
        uint64_t m_unk08;
        uint64_t m_unk10;
        const void* m_defaultValue;
    };

    const Member* findMember(InternedString name) const
    {
        for (const hkDataClassDict* cls = this; cls; cls = cls->m_parent)
        {
            for (int i = 0; i < cls->m_membersCount; ++i)
            {
                if (cls->m_members[i].m_name.m_str == name.m_str)
                {
                    return &cls->m_members[i];
                }
            }
        }
        return 0;
    }

    uint64_t m_unk00;
    uint64_t m_unk08;
    uint64_t m_unk10;
    uint64_t m_unk18;
    uint64_t m_unk20;
    const hkDataClassDict* m_parent;
    uint64_t m_unk30;
    uint64_t m_unk38;
    const Member* m_members;
    int32_t m_membersCount;
};

// src: PC_PDB_2019 0x1417d0c10
class hkDataObjectDict : public hkDataObjectImpl
{
public:
    struct MemberData
    {
        InternedString m_name;
        uint64_t m_unk08;
    };

    unsigned int _hasMember(InternedString name) const;

    const hkDataClassDict* m_class;
    const MemberData* m_memberData;
    int32_t m_memberDataCount;
    int32_t m_memberDataCapacity;
    uint32_t m_createdDuringPatching;
};

unsigned int hkDataObjectDict::_hasMember(InternedString name) const
{
    for (int i = 0; i < m_memberDataCount; ++i)
    {
        if (m_memberData[i].m_name.m_str == name.m_str)
        {
            return 1;
        }
    }
    if (m_class)
    {
        const hkDataClassDict::Member* m = m_class->findMember(name);
        if (m)
        {
            return m->m_defaultValue != 0;
        }
    }
    return 0;
}
}   // namespace ns_hkDataObjectDict_hasMember_InternedString

// @f4 0x1417d0c90
namespace ns_hkArrayBase_hkDataClassDict_pushBack {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_hkDataClassDict_pushBack(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_hkDataClassDict_pushBack(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace ns_hkArrayBase_hkDataClassDict_pushBack

// @f4 0x1417d0ce0
namespace ns_hkArrayBase_hkDataObjectDict_pushBack {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_hkDataObjectDict_pushBack(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_hkDataObjectDict_pushBack(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace ns_hkArrayBase_hkDataObjectDict_pushBack

// @f4 0x1417d0d30
namespace ns_hkArrayBase_hkDataObjectImpl_pushBack {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_hkDataObjectImpl_pushBack(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_hkDataObjectImpl_pushBack(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace ns_hkArrayBase_hkDataObjectImpl_pushBack

// @f4 0x1417d0d80
namespace ns_hkArrayBase_hkDataClassDict_MemberInfo_pushBack {
struct Item32 {
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
};

struct ItemArray {
    Item32* data;
    int32_t size;
    uint32_t capacityAndFlags;

    void hkArrayBase_hkDataClassDict_MemberInfo_pushBack(void* context, const Item32* item);
};

void hkArrayUtil_reserveMore(void* context, ItemArray* array, uint32_t elementSize);

void ItemArray::hkArrayBase_hkDataClassDict_MemberInfo_pushBack(void* context, const Item32* item)
{
    if (size == (int32_t)(capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(context, this, 0x20);
    Item32* slot = data + size;
    if (slot) {
        slot->a = item->a;
        slot->b = item->b;
        slot->c = item->c;
        slot->d = item->d;
    }
    ++size;
}
}   // namespace ns_hkArrayBase_hkDataClassDict_MemberInfo_pushBack

// @f4 0x1417d0df0
namespace ns_hkDataObjectDict_readAccess {
class hkTypeManager {
public:
  enum SubType {
    TYPE_BYTE = 2,
    TYPE_REAL = 3,
    TYPE_INT = 4,
    TYPE_CSTRING = 5,
    TYPE_CLASS = 6,
    TYPE_POINTER = 7,
    TYPE_ARRAY = 8,
    TYPE_TUPLE = 9
  };
  struct Type {
    SubType m_subType;
    const Type *m_parent;
  };
};
struct _hkDataObject_MemberHandle {
  const char *name;
  void *owner;
  const hkTypeManager::Type *type;
  const void *defaultValue;
};
class hkDataRefCounted {
public:
  virtual ~hkDataRefCounted();
  unsigned short m_externalCount, m_memSize;
  int m_count;
};
class hkDataObject {
public:
  hkDataRefCounted *m_impl;
  hkDataObject(hkDataRefCounted *impl) : m_impl(impl) {
    if (m_impl) {
      ++m_impl->m_externalCount;
      ++m_impl->m_count;
    }
  }
  ~hkDataObject() {
    if (m_impl) {
      --m_impl->m_externalCount;
      if (!--m_impl->m_count)
        delete m_impl;
    }
  }
};
class hkDataClassImpl;
class hkDataWorld;
struct hkDataClass_MemberInfo;
struct hkStridedBasicArray;
class hkDataClass {
public:
  struct Cinfo;
  hkDataClassImpl *m_impl;
};
class hkDataArrayImpl : public hkDataRefCounted {
public:
  virtual hkTypeManager::Type *getType() const = 0;
  virtual void clear() = 0;
  virtual void reserve(int) = 0;
  virtual void setSize(int) = 0;
  virtual int getSize() const = 0;
  virtual hkDataClassImpl *getClass() const = 0;
  virtual hkDataWorld *getWorld() const = 0;
  virtual hkResult asStridedBasicArray(hkStridedBasicArray &) = 0;
  virtual int getUnderlyingIntegerSize() const;
  virtual hkDataArrayImpl *swizzleObjectMember(const char *) const;
  virtual const float *asVec(int) const;
  virtual void setVec(int, const float *);
  virtual const char *asString(int) const;
  virtual void setString(int, const char *);
  virtual float asReal(int) const;
  virtual void setReal(int, float);
};
class hkDataWorld : public hkReferencedObject {
public:
  enum DataWorldType { WORLD_DICT };
  virtual hkDataClassImpl *newClass(const hkDataClass::Cinfo &) = 0;
  virtual hkDataRefCounted *newObject(const hkDataClass &, bool) const = 0;
  virtual hkDataArrayImpl *newArray(hkDataObject &,
                                    const _hkDataObject_MemberHandle *,
                                    const hkDataClass_MemberInfo &) const = 0;
  virtual hkEnum<DataWorldType, int> getType() const = 0;
  virtual hkDataObject getContents() const = 0;
  virtual void findAllClasses(
      hkArray<hkDataClassImpl *, hkContainerTempAllocator> &) const = 0;
  virtual hkDataClassImpl *findClass(const char *) const = 0;
};
class hkDataWorldDict : public hkDataWorld {
public:
  void *m_tracker;
  hkMemoryAllocator *m_allocator;
};
class hkDataClassDict {
public:
  hkDataRefCounted m_base;
  hkDataWorldDict *m_world;
  hkDataWorldDict *getWorld() const { return m_world; }
};
extern hkDataArrayImpl *hkDataArrayDict_create(hkDataWorldDict *,
                                      const hkTypeManager::Type *, int);
extern int hkTypeManager_Type_getTupleSize(const hkTypeManager::Type *);
extern const char *hkTypeManager_Type_getTypeName(const hkTypeManager::Type *);
extern char *hkString_strDup(const char *);

class hkDataObjectDict {
public:
  struct MemberData {
    const char *m_name;
    union {
      hkDataArrayImpl *array;
      hkDataRefCounted *object;
      hkInt64 integer;
      float real;
      char *string;
    } m_value;
    MemberData() : m_name(0) {}
  };
  struct MemberAccess {
    const _hkDataObject_MemberHandle *handle;
    int index;
  };
  hkDataRefCounted m_base;
  hkDataClassDict *m_class;
  hkArrayBase<MemberData> m_memberData;
  unsigned m_createdDuringPatching;
  MemberAccess _readAccess(const _hkDataObject_MemberHandle *,
                           hkTypeManager::SubType);
};
// src: PC_PDB_2019 0x1417d0df0
hkDataObjectDict::MemberAccess
hkDataObjectDict::_readAccess(const _hkDataObject_MemberHandle *handle,
                              hkTypeManager::SubType subType) {
  int index = -1;
  for (int i = 0; i < m_memberData.getSize(); ++i)
    if (m_memberData[i].m_name == handle->name)
      index = i;
  if (index == -1) {
    index = m_memberData.getSize();
    MemberData &member =
        m_memberData._expandOne(*m_class->getWorld()->m_allocator);
    member.m_name = handle->name;
    const hkTypeManager::Type *type = handle->type;
    if (type->m_subType == hkTypeManager::TYPE_ARRAY) {
      member.m_value.array =
          hkDataArrayDict_create(m_class->getWorld(), type->m_parent, 0u);
      ++member.m_value.array->m_count;
    } else if (type->m_subType == hkTypeManager::TYPE_TUPLE) {
      const hkTypeManager::Type *element = type->m_parent;
      member.m_value.array = hkDataArrayDict_create(m_class->getWorld(), element, 0);
      member.m_value.array->setSize(hkTypeManager_Type_getTupleSize(type));
      ++member.m_value.array->m_count;
      if (handle->defaultValue &&
          element->m_subType == hkTypeManager::TYPE_REAL) {
        int size = hkTypeManager_Type_getTupleSize(type);
        const float *values = static_cast<const float *>(handle->defaultValue);
        for (int i = 0; i < size; ++i)
          member.m_value.array->setReal(i, values[i]);
      }
    } else if (type->m_subType == hkTypeManager::TYPE_POINTER)
      member.m_value.object = 0;
    else if (type->m_subType == hkTypeManager::TYPE_CLASS) {
      hkDataClass dataClass = {
          m_class->getWorld()->findClass(hkTypeManager_Type_getTypeName(type))};
      hkDataObject object(m_class->getWorld()->newObject(dataClass, true));
      member.m_value.object = object.m_impl;
      ++member.m_value.object->m_count;
    } else if (handle->defaultValue) {
      if (type->m_subType == hkTypeManager::TYPE_BYTE ||
          type->m_subType == hkTypeManager::TYPE_INT)
        member.m_value.integer =
            *static_cast<const hkInt64 *>(handle->defaultValue);
      else if (type->m_subType == hkTypeManager::TYPE_REAL)
        member.m_value.real = *static_cast<const float *>(handle->defaultValue);
      else if (type->m_subType == hkTypeManager::TYPE_CSTRING)
        member.m_value.string =
            hkString_strDup(static_cast<const char *>(handle->defaultValue));
    } else
      member.m_value.object = 0;
  }
  MemberAccess result = {handle, index};
  return result;
}
}   // namespace ns_hkDataObjectDict_readAccess

// @f4 0x1417d11a0
namespace ns_hkArrayBase_float_reserve_hkDataObjectDict {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator;

// Success or failure.  src: modding community (Buffout 4 PDB)
enum hkResultEnum {
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

// src: modding community (Buffout 4 PDB)
struct hkResult {
    hkResult(hkResultEnum value) : m_enum(value) {}

    hkResultEnum m_enum;
};

// Havok's untyped array growth.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // hkArrayUtil::_reserve  // src: modding community (Buffout 4 PDB)
    static hkResult hkArrayUtil_reserve(hkMemoryAllocator& allocator, void* array, int requestedCapacity, int elementSize);
    // hkArrayUtil::_reserveMore  // src: modding community (Buffout 4 PDB)
    static void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    hkResult _reserve(hkMemoryAllocator& allocator, int n);
    T& _expandOne(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Grows the block to room for at least n items (doubling).  src: modding community (Buffout 4 PDB)
template <>
hkResult hkArrayBase<float>::_reserve(hkMemoryAllocator& allocator, int n)
{
    int capacity = getCapacity();
    if (capacity < n) {
        int doubled = capacity * 2;
        int newCapacity = n < doubled ? doubled : n;
        return hkArrayUtil::hkArrayUtil_reserve(allocator, this, newCapacity, sizeof(float));
    }
    return HK_SUCCESS;
}
}   // namespace ns_hkArrayBase_float_reserve_hkDataObjectDict

// @f4 0x1417d11f0
namespace ns_hkArrayBase_char_reserve_hkDataObjectDict {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_char_reserve_hkDataObjectDict(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_char_reserve_hkDataObjectDict

// @f4 0x1417d1240
namespace ns_hkArrayBase_hkDataArrayImpl_reserve {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_hkDataArrayImpl_reserve(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_hkDataArrayImpl_reserve

// @f4 0x1417d1290
namespace ns_hkArrayBase_hkDataClassImpl_reserve {
struct ArrayAllocator;

struct ArrayResult
{
    enum Status { Success, Failure };
    Status status;
};

struct PointerArray
{
    void** entries;
    int32_t size;
    int32_t capacityAndFlags;

    ArrayResult* hkArrayBase_hkDataClassImpl_reserve(ArrayResult* result, ArrayAllocator* allocator, int32_t requestedCapacity);
};

void hkArrayUtil_reserve(ArrayResult* result, ArrayAllocator* allocator, PointerArray* array,
                   int32_t capacity, int32_t elementSize);

ArrayResult* PointerArray::hkArrayBase_hkDataClassImpl_reserve(ArrayResult* result, ArrayAllocator* allocator, int32_t requestedCapacity)
{
    const int32_t capacity = capacityAndFlags & 0x3fffffff;
    if (capacity < requestedCapacity)
    {
        const int32_t doubledCapacity = capacity * 2;
        hkArrayUtil_reserve(result, allocator, this,
            requestedCapacity < doubledCapacity ? doubledCapacity : requestedCapacity, sizeof(void*));
    }
    else
    {
        result->status = ArrayResult::Success;
    }
    return result;
}
}   // namespace ns_hkArrayBase_hkDataClassImpl_reserve

// @f4 0x1417d12e0
namespace ns_hkArrayBase_hkDataObjectImpl_reserve {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_hkDataObjectImpl_reserve(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_hkDataObjectImpl_reserve

// @f4 0x1417d1330
namespace ns_hkArrayBase_hkDataClass_Cinfo_Member_reserve {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_hkDataClass_Cinfo_Member_reserve(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x18);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_hkDataClass_Cinfo_Member_reserve

// @f4 0x1417d1380
namespace ns_hkArrayBase_int64_reserve {
struct MemoryAllocator;

// Success (0) or failure result of an operation.
struct OperationResult
{
    int value;

    OperationResult() {}
    explicit OperationResult(int v) : value(v) {}
};

struct DynamicArray;

OperationResult hkArrayUtil_reserve(MemoryAllocator* allocator, DynamicArray* array, int capacity, int elementSize);

// Dynamic array of 8-byte elements; the top two bits of the capacity word are flags.
struct DynamicArray
{
    void* data;
    int size;                // 0x08
    int capacityAndFlags;    // 0x0c

    OperationResult hkArrayBase_int64_reserve(MemoryAllocator* allocator, int capacity);
};

// Makes room for at least capacity elements, at least doubling when it has to grow.
OperationResult DynamicArray::hkArrayBase_int64_reserve(MemoryAllocator* allocator, int capacity)
{
    int current = capacityAndFlags & 0x3fffffff;
    if (current < capacity)
    {
        int doubled = current * 2;
        int newCapacity = capacity < doubled ? doubled : capacity;
        return hkArrayUtil_reserve(allocator, this, newCapacity, 8);
    }
    return OperationResult(0);
}
}   // namespace ns_hkArrayBase_int64_reserve

// @f4 0x1417d13e0
namespace ns_hkArrayBase_int_setSize_hkDataObjectDict {
// Grows an int list to the given length (reserving at least double its capacity when it must grow) and fills the
// new slots with the given value.

struct GrowResult
{
    void* data;
    uint32_t capacity;
};

struct IntList
{
    int32_t* data;                  // 0x00
    int32_t  size;                  // 0x08
    uint32_t capacityAndFlags;      // 0x0c

    void hkArrayBase_int_setSize(void* context, int32_t newSize, const int32_t* value);
};

void hkArrayUtil_reserve(uint32_t* result, void* context, IntList* list, int32_t capacity, int32_t itemSize);

void IntList::hkArrayBase_int_setSize(void* context, int32_t newSize, const int32_t* value)
{
    int32_t capacity = capacityAndFlags & 0x3fffffff;
    if (capacity < newSize)
    {
        uint32_t result;
        int32_t doubled = capacity + capacity;
        hkArrayUtil_reserve(&result, context, this, newSize < doubled ? doubled : newSize, 4);
    }
    int32_t count = newSize - size;
    int32_t* slot = data + size;
    for (int32_t i = 0; i < count; ++i)
        slot[i] = *value;
    size = newSize;
}
}   // namespace ns_hkArrayBase_int_setSize_hkDataObjectDict

// @f4 0x1417d1470
namespace ns_hkArrayBase_float_setSize_hkDataObjectDict {
// The container the count belongs to: the count is packed with flags at +0xC,
// the live count at +0x8.  src: reasoned name
struct CountedStore {
    char pad00[8];
    uint32_t count;      // +0x08
    uint32_t packed;     // +0x0C (low 30 bits are the capacity)
};

// Reallocates the store's backing block.  src: reasoned name
extern "C" void hkArrayUtil_reserve(uint32_t* context, void* owner, CountedStore* store,
                              uint32_t capacity, uint32_t itemSize);

// Sets the store's count, growing the backing block when needed.
// src: reasoned name
void hkArrayBase_float_setSize_hkDataObjectDict(CountedStore* self, void* owner, int count)
{
    int capacity = static_cast<int>(self->packed & 0x3FFFFFFF);
    if (capacity < count)
    {
        int doubled = capacity + capacity;
        uint32_t context;
        int target = count < doubled ? doubled : count;
        hkArrayUtil_reserve(&context, owner, self, static_cast<uint32_t>(target), 4);
    }

    self->count = static_cast<uint32_t>(count);
}
}   // namespace ns_hkArrayBase_float_setSize_hkDataObjectDict

// @f4 0x1417d14d0
namespace ns_hkArrayBase_float_setSize_hkDataObjectDict_2 {
class hkMemoryAllocator;

// Havok's success-or-failure value, returned through memory.  src: Havok SDK naming
struct hkResult {
    hkResult();

    int m_enum;
};

// Grows an array's storage to hold at least the given number of elements of the given size.
hkResult hkArrayUtil_reserve(hkMemoryAllocator& allocator, void* array, int numElements, int elementSize);

// Havok's array storage for float elements: the elements, their count, and the capacity with its flags.
struct hkRealArray {
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & static_cast<int>(CAPACITY_MASK); }

    void hkArrayBase_float_setSize_hkDataObjectDict_2(hkMemoryAllocator& allocator, int newSize, const float& fill);

    float* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Sets the number of elements, growing the storage when needed (to at least double the capacity) and giving every
// new element the fill value.
void hkRealArray::hkArrayBase_float_setSize_hkDataObjectDict_2(hkMemoryAllocator& allocator, int newSize, const float& fill)
{
    int capacity = getCapacity();
    if (capacity < newSize) {
        int doubled = 2 * capacity;
        int newCapacity = (newSize < doubled) ? doubled : newSize;
        hkArrayUtil_reserve(allocator, this, newCapacity, sizeof(float));
    }

    float* added = m_data + m_size;
    int count = newSize - m_size;
    for (int i = 0; i < count; ++i) {
        added[i] = fill;
    }
    m_size = newSize;
}
}   // namespace ns_hkArrayBase_float_setSize_hkDataObjectDict_2

// @f4 0x1417d15a0
namespace ns_hkArrayBase_char_setSize_hkDataObjectDict {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { uint64_t* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArrayBase_char_setSize(hkArray8* self, void* alloc, int numElem, const uint64_t& fill) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
    }
    int oldSize = self->m_size;
    int count = numElem - oldSize;
    uint64_t* dst = &self->m_data[oldSize];
    for (int i = 0; i < count; ++i) {
        dst[i] = fill;
    }
    self->m_size = numElem;
}
}   // namespace ns_hkArrayBase_char_setSize_hkDataObjectDict

// @f4 0x1417d1630
namespace ns_hkArrayBase_hkDataArrayImpl_setSize {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { uint64_t* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArrayBase_hkDataArrayImpl_setSize(hkArray8* self, void* alloc, int numElem, const uint64_t& fill) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
    }
    int oldSize = self->m_size;
    int count = numElem - oldSize;
    uint64_t* dst = &self->m_data[oldSize];
    for (int i = 0; i < count; ++i) {
        dst[i] = fill;
    }
    self->m_size = numElem;
}
}   // namespace ns_hkArrayBase_hkDataArrayImpl_setSize

// @f4 0x1417d16c0
namespace ns_hkArrayBase_hkDataObjectImpl_setSize {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { uint64_t* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArrayBase_hkDataObjectImpl_setSize(hkArray8* self, void* alloc, int numElem, const uint64_t& fill) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
    }
    int oldSize = self->m_size;
    int count = numElem - oldSize;
    uint64_t* dst = &self->m_data[oldSize];
    for (int i = 0; i < count; ++i) {
        dst[i] = fill;
    }
    self->m_size = numElem;
}
}   // namespace ns_hkArrayBase_hkDataObjectImpl_setSize

// @f4 0x1417d1750
namespace ns_hkArrayBase_int64_setSize_hkDataObjectDict {
class hkMemoryAllocator;

struct hkResult {
    int value;
};

struct HavokPointerArray {
    void** data;
    int size;
    int capacityAndFlags;
};

hkResult* hkArrayUtil_reserve(hkResult* result, hkMemoryAllocator* allocator, HavokPointerArray* array,
                      int capacity, int elementSize);

// src: reasoned name from growing the Havok array and setting its logical size.
void ResizeHavokPointerArray(HavokPointerArray* array, hkMemoryAllocator* allocator, int size)
{
    const int capacityMask = 0x3fffffff;
    const int capacity = array->capacityAndFlags & capacityMask;
    if (capacity < size) {
        const int doubledCapacity = capacity * 2;
        const int newCapacity = size < doubledCapacity ? doubledCapacity : size;
        hkResult result;
        hkArrayUtil_reserve(&result, allocator, array, newCapacity, sizeof(*array->data));
    }
    array->size = size;
}
}   // namespace ns_hkArrayBase_int64_setSize_hkDataObjectDict

// @f4 0x1417d17b0
namespace ns_hkArrayBase_int64_setSize_hkDataObjectDict_2 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { uint64_t* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArrayBase_int64_setSize(hkArray8* self, void* alloc, int numElem, const uint64_t& fill) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
    }
    int oldSize = self->m_size;
    int count = numElem - oldSize;
    uint64_t* dst = &self->m_data[oldSize];
    for (int i = 0; i < count; ++i) {
        dst[i] = fill;
    }
    self->m_size = numElem;
}
}   // namespace ns_hkArrayBase_int64_setSize_hkDataObjectDict_2

// @f4 0x1417d1840
namespace ns_hkDataObjectDict_writeAccess {
namespace hkTypeManager
{
    class Type;
    enum SubType
    {
        SUB_TYPE_VOID = 0
    };
}

struct _hkDataObject_MemberHandle;

class hkDataWorldDict : public hkReferencedObject
{
public:
    void* m_tracker;
    hkMemoryAllocator* m_allocator;

    hkMemoryAllocator& getAllocator() const { return *m_allocator; }
};

class hkDataClassDict : public hkReferencedObject
{
public:
    struct MemberInfo
    {
        const char* m_name;
        const void* m_valuePtr;
        hkTypeManager::Type* m_type;
    };

    hkDataWorldDict* m_world;
};

class hkDataObjectImpl : public hkReferencedObject
{
};

union hkDataObjectValueUnion
{
    hkInt64 i;
    double r;
    void* p;
};

void Union_clearArray(hkTypeManager::Type* type, hkDataObjectValueUnion* value, int count, int start);

class hkDataObjectDict : public hkDataObjectImpl
{
public:
    struct MemberData
    {
        MemberData() : m_memberName(0) {}
        const char* m_memberName;
        hkDataObjectValueUnion m_value;
    };

    struct MemberAccess
    {
        const hkDataClassDict::MemberInfo* info;
        int index;
    };

    MemberAccess _writeAccess(const _hkDataObject_MemberHandle* handle, hkTypeManager::SubType subType);

    hkRefPtr<const hkDataClassDict> m_class;
    hkArrayBase<MemberData> m_memberData;
    unsigned int m_createdDuringPatching;
};

// src: PC_PDB_2019 0x1417d1840
hkDataObjectDict::MemberAccess hkDataObjectDict::_writeAccess(const _hkDataObject_MemberHandle* handle, hkTypeManager::SubType subType)
{
    const hkDataClassDict::MemberInfo* minfo = reinterpret_cast<const hkDataClassDict::MemberInfo*>(handle);
    MemberAccess access;
    for (int i = 0; i < m_memberData.getSize(); ++i)
    {
        if (m_memberData[i].m_memberName == minfo->m_name)
        {
            Union_clearArray(minfo->m_type, &m_memberData[i].m_value, 1, 0);
            access.info = minfo;
            access.index = i;
            return access;
        }
    }
    int index = m_memberData.getSize();
    MemberData& d = m_memberData._expandOne(m_class->m_world->getAllocator());
    d.m_memberName = minfo->m_name;
    d.m_value.p = 0;
    access.info = minfo;
    access.index = index;
    return access;
}
}   // namespace ns_hkDataObjectDict_writeAccess

// @f4 0x1417d1930
namespace ns_StructArrayImplementation_Object_accessByName {
// src: PC_PDB_2019 0x1417d1930 StructArrayImplementation::Object::accessByName (layouts from disasm)
struct hkDataObject_Value { void* m_impl; void* m_handle; };
struct Member { const char* name; char pad[0x18]; };
struct ClassDecl { char pad0[0x28]; ClassDecl* next; char pad1[0x10]; Member* members; int numMembers; };
struct World { char pad[0x78]; char map[1]; };
struct L3 { char pad[0x10]; World* world; };
struct L2 { char pad[0x10]; L3* l3; };
const char* hkString_strDup(const char* s);
const char* hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(void* map, const char* key, const char* def);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(void* map, const char* key, const char* val);
struct Obj { char pad[0x10]; struct Impl* m_impl; };
struct Impl { char pad[0x20]; ClassDecl* cls; };
struct ImplA { char pad[0x20]; struct ImplB* b; };
struct ImplB { char pad[0x10]; L3* l3; };
struct ObjA { char pad[0x10]; ImplA* m_impl; };
hkDataObject_Value* StructArrayImplementation_Object_accessByName(ObjA* self, hkDataObject_Value* ret, const char* nameIn)
{
  World* world = self->m_impl->b->l3->world;
  const char* key;
  if (nameIn) {
    key = hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(&world->map, nameIn, 0);
    if (!key) {
      key = hkString_strDup(nameIn);
      hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(&world->map, key, key);
    }
  } else {
    key = 0;
  }
  for (ClassDecl* c = (ClassDecl*)self->m_impl->b; c; c = c->next) {
    int idx = 0;
    for (int64_t i = 0; i < c->numMembers; i++) {
      if (c->members[i].name == key) {
        Member* m = (Member*)((char*)c->members + (int64_t)idx * 32);
        if (m) { ret->m_handle = m; ret->m_impl = self; return ret; }
        goto fail;
      }
      idx++;
    }
  }
fail:
  ret->m_impl = 0;
  ret->m_handle = 0;
  return ret;
}
}   // namespace ns_StructArrayImplementation_Object_accessByName

// @f4 0x1417d1a40
namespace ns_hkDataObjectDict_accessByName {
__int64 hkString_strDup(__int64);
__int64 hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(__int64, __int64, int, __int64);
__int64 hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(__int64, __int64, __int64);

__int64 hkDataObjectDict_accessByName(__int64 obj, __int64 obj2, __int64 value)
{
    __int64 ptr;
    __int64 ptr2;
    __int64 value2;
    __int64 value3;
    __int64 value4;
    __int64 value5;
    __int64 value6;
    __int64 value7;
    __int64 ptr3;
    __int64 value8;
    unsigned int index;
    __int64 index2;
    __int64 cursor;
    __int64 value9;
    ptr = *(__int64*)((char*)obj + 0x10);
    ptr2 = *(__int64*)((char*)ptr + 0x10);
    value2 = *(__int64*)((char*)ptr2 + 0x10);
    if (value != 0) {
        ptr = hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(value2 + 120, value, 0, ptr2);
        value3 = ptr;
        if (ptr != 0) goto done;
        value4 = hkString_strDup(value);
        value5 = value2 + 120;
        value6 = value4;
        value7 = value4;
        value3 = value4;
        ptr = hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(value5, value7, value6);
        goto done;
    }
    value3 = 0;
    done:
    ptr3 = *(__int64*)((char*)obj + 0x10);
    if (ptr3 != 0) {
        do {
            value8 = *(int*)((char*)ptr3 + 0x48);
            index = 0;
            index2 = 0;
            if (value8 > 0) {
                cursor = *(__int64*)((char*)ptr3 + 0x40);
                do {
                    if (*(__int64*)cursor == value3) goto done2;
                    ++index2;
                    ++index;
                    cursor += 32;
                } while (index2 < value8);
            }
            ptr3 = *(__int64*)((char*)ptr3 + 0x28);
        } while (ptr3 != 0);
    }
    again:
    *(__int64*)obj2 = 0;
    *(__int64*)((char*)obj2 + 8) = 0;
    return obj2;
    done2:
    value9 = ((__int64)(int)index << 5) + *(__int64*)((char*)ptr3 + 0x40);
    if (value9 == 0) goto again;
    *(__int64*)((char*)obj2 + 8) = value9;
    *(__int64*)obj2 = obj;
    return obj2;
}
}   // namespace ns_hkDataObjectDict_accessByName

// @f4 0x1417d1b40
namespace ns_StructArrayImplementation_addMember_hkDataObject_MemberHandle {
class DispatchInterface_13 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t StructArrayImplementation_addMember_hkDataClassDict(uint64_t, uint64_t, uint32_t);

uint64_t StructArrayImplementation_addMember_hkDataObject_MemberHandle(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_13*>(arg1)->Invoke();
    return StructArrayImplementation_addMember_hkDataClassDict(arg1, arg2, static_cast<uint32_t>(callResult1));
}
}   // namespace ns_StructArrayImplementation_addMember_hkDataObject_MemberHandle

// @f4 0x1417d1b70
namespace ns_hkDataClassDict_addMember {
struct hkDataWorldDict;

namespace hkTypeManager
{
    struct Type;
}

namespace
{
    struct InternedString
    {
        void* m0;
    };
}

class hkDataClassDict
{
public:
    struct MemberInfo
    {
        InternedString m_name;
        void* m4;
        hkTypeManager::Type* m_type;
        const void* m_valuePtr;
    };

    void addMember(InternedString name, hkTypeManager::Type* type, const void* valuePtr);

private:
    char pad00[16];
    hkDataWorldDict* m_world;
    char pad18[40];
    struct Array
    {
        MemberInfo* m_data;
        int m_size;
        int m_capacityAndFlags;
    } m_memberInfo;
    Array m_hiddenMemberInfo;
};

extern "C" void hkArrayUtil_reserveMore(void*, void*, int);

// src: PC_PDB_2019 0x1417d1b70
void hkDataClassDict::addMember(InternedString name, hkTypeManager::Type* type, const void* valuePtr)
{
    int capacity = m_memberInfo.m_capacityAndFlags & 0x3fffffff;
    Array* members = &m_memberInfo;
    InternedString memberName = name;
    hkTypeManager::Type* memberType = type;
    const void* memberValue = valuePtr;
    if (members->m_size == capacity)
    {
        void* allocator = *(void**)((char*)m_world + 0x18);
        hkArrayUtil_reserveMore(allocator, members, 0x20);
    }
    MemberInfo* slot = &members->m_data[members->m_size];
    if (slot)
    {
        slot->m_name = memberName;
        slot->m4 = 0;
        slot->m_type = memberType;
        slot->m_valuePtr = memberValue;
    }
    ++members->m_size;
}
}   // namespace ns_hkDataClassDict_addMember

// @f4 0x1417d1bf0
namespace ns_ArrayArrayImplementation_asArray {
struct hkDataWorldImpl;
struct hkDataTypeInfo { void* pad; void* typeData; };

class hkDataArrayImpl
{
public:
    virtual ~hkDataArrayImpl();
    int pad08;
    int m_refCount;     // 0x0c (inc dword [+0xc])
};
extern "C" hkDataArrayImpl* hkDataArrayDict_create(hkDataWorldImpl* world, void* type, int a);

struct BaseArr
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22();
    virtual hkDataArrayImpl* asArray(int i) const;
    void* pad08;
    hkDataArrayImpl** m_data;                 // 0x10
    int m_size, m_cap;
    hkDataWorldImpl* m_world;       // 0x20
    hkDataTypeInfo* m_type;         // 0x28
};

// src: PC_PDB_2019 0x1417d1bf0
hkDataArrayImpl* BaseArr::asArray(int i) const
{
    hkDataArrayImpl* a = m_data[i];
    if (!a)
    {
        void* t = m_type->typeData; a = hkDataArrayDict_create(m_world, t, 0);
        a->m_refCount++;
        m_data[i] = a;
    }
    return a;
}
}   // namespace ns_ArrayArrayImplementation_asArray

// @f4 0x1417d1c50
namespace ns_ArrayOfTuplesImplementation_asArray {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter TLS index

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

class hkDataRefCounted
{
public:
    hkDataRefCounted() : m_memSizeAndRefCount(0xFFFF0000), pad0c(0) {}
    virtual ~hkDataRefCounted() throw();

    void* operator new(size_t nbytes)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc((int)nbytes);
    }

    void* operator new(size_t, void* p) { return p; }

    uint32_t m_memSizeAndRefCount;      // 0x08
    uint32_t pad0c;
};

class ArrayOfTuplesImplementation
{
public:
    class View : public hkDataRefCounted
    {
    public:
        View(ArrayOfTuplesImplementation* i, uint32_t idx) : impl(i), index(idx) {}
        virtual ~View();
        virtual void Dummy10();
        virtual void Dummy18();
        virtual void Dummy20();
        virtual void Dummy28();
        virtual void Dummy30();
        virtual void Dummy38();
        virtual void Dummy40();
        virtual void Dummy48();
        virtual void Dummy50();
        virtual void Dummy58();

        ArrayOfTuplesImplementation* impl;  // 0x10
        uint32_t index;                     // 0x18
    };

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
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual View* asArray(uint32_t n);    // slot 23

    char pad08[0x18];
    uint32_t stride;                    // 0x20
};

ArrayOfTuplesImplementation::View* ArrayOfTuplesImplementation::asArray(uint32_t n)
{
    void* memory = hkDataRefCounted::operator new(sizeof(View));
    if (memory)
        return new (memory) View(this, stride * n);
    return (View*)memory;
}
}   // namespace ns_ArrayOfTuplesImplementation_asArray

// @f4 0x1417d1cc0
namespace ns_StructArrayImplementation_Object_asArray {
extern "C" int StructArrayImplementation_findOrAdd(void* self);

struct StructArrayImplementation_Object_asArray_Struct {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" void StructArrayImplementation_Object_asArray(StructArrayImplementation_Object_asArray_Struct* self)
{
    int index = StructArrayImplementation_findOrAdd(self->unk10);
    uint8_t* base = reinterpret_cast<uint8_t*>(self->unk10);
    uint8_t* table = *reinterpret_cast<uint8_t**>(base + 0x10);
    void* entry = *reinterpret_cast<void**>(table + (static_cast<int64_t>(index) * 2) * 8 + 8);
    uint32_t arg = self->unk18;
    void** vtable = *reinterpret_cast<void***>(entry);
    typedef void (*Func)(void*, uint32_t);
    Func func = reinterpret_cast<Func>(vtable[0x17]);
    func(entry, arg);
}
}   // namespace ns_StructArrayImplementation_Object_asArray

// @f4 0x1417d1d00
namespace ns_VecArrayImplementation_asArray {
extern "C" int hkTypeManager_Type_getTupleSize(void* self);
extern "C" void* (__stdcall *imp_TlsGetValue)(uint32_t);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" uint8_t RealArrayView_vftable[];

struct Cls {
    uint8_t unk00[0x10];
    void* unk10;
    uint8_t unk18[8];
    void* unk20;
    void* unk28;
};

struct Tls {
    uint8_t unk00[0x58];
    void* unk58;
};

struct Alloc {
    void** vtbl;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
    void* unk18;
    uint32_t unk20;
};

extern "C" void* VecArrayImplementation_asArray(Cls* self, int count)
{
    void* owner = self->unk28;
    int stride = hkTypeManager_Type_getTupleSize(owner);
    void* tls = imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Tls* t = static_cast<Tls*>(tls);
    void* obj = t->unk58;
    void** vtbl = *reinterpret_cast<void***>(obj);
    Alloc* mem = static_cast<Alloc*>(
        reinterpret_cast<void*(*)(void*, uint32_t)>(vtbl[1])(obj, 0x28));
    if (mem != nullptr) {
        int total = stride * count;
        void* end = reinterpret_cast<uint8_t*>(self->unk10) + static_cast<int64_t>(total) * 4;
        void* src = self->unk20;
        mem->unk08 = 0xffff0000U;
        mem->unk0c = 0;
        mem->vtbl = reinterpret_cast<void**>(RealArrayView_vftable);
        mem->unk10 = src;
        mem->unk18 = end;
        mem->unk20 = static_cast<uint32_t>(stride);
        return mem;
    }
    return nullptr;
}
}   // namespace ns_VecArrayImplementation_asArray

// @f4 0x1417d1da0
namespace ns_ArrayOfTuplesImplementation_View_asArray {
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
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void* Slot23(int index);
};

struct Owner {
    char unk00[0x18];
    Target* target;  // 18
};

struct View {
    void* unk00;            // 00
    void* unk08;            // 08
    Owner* owner; // 10
    int base;               // 18
};

// src: reasoned; slot 23 of the owner's target with the index offset by this view's base. Name unknown.
void* ArrayOfTuplesImplementation_View_asArray(const View* view, int index)
{
    return view->owner->target->Slot23(index + view->base);
}
}   // namespace ns_ArrayOfTuplesImplementation_View_asArray

// @f4 0x1417d1dc0
namespace ns_hkDataArrayImpl_asArray {
class hkDataArrayImpl
{
public:
    virtual hkDataArrayImpl* asArray(int index) const;
};

// src: PC_PDB_2019 0x1417d1dc0
hkDataArrayImpl* hkDataArrayImpl::asArray(int index) const
{
    return NULL;
}
}   // namespace ns_hkDataArrayImpl_asArray

// @f4 0x1417d1dd0
namespace ns_hkDataObjectDict_asArray {
struct SearchResult {
    uint64_t unk00;
    int32_t index;
};

struct Entry {
    uint64_t unk00;
    void* unk08;
};

struct Container {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Entry* entries;
};

void hkDataObjectDict_readAccess(Container* self, SearchResult* result, void* arg, uint32_t count);

void* hkDataObjectDict_asArray(Container* self, void* arg)
{
    SearchResult result;
    hkDataObjectDict_readAccess(self, &result, arg, 8);
    return self->entries[result.index].unk08;
}
}   // namespace ns_hkDataObjectDict_asArray

// @f4 0x1417d1e10
namespace ns_StructArrayImplementation_Object_asHalf {
struct Value {
    Value(const Value& other);

    uint64_t data[2];
};

class Source {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual Value GetValue(uint32_t key);
};

struct SourceEntry {
    uint64_t unk00;
    Source* source;
};

struct SourceList {
    int32_t StructArrayImplementation_findOrAdd(void* id);

    uint8_t unk00[0x10];
    SourceEntry* entries;
};

struct SourceRef {
    Value StructArrayImplementation_Object_asHalf(void* id);

    uint8_t unk00[0x10];
    SourceList* list;
    uint32_t key;
};

// Reads the value from the source registered for id.
Value SourceRef::StructArrayImplementation_Object_asHalf(void* id) {
    int32_t index = list->StructArrayImplementation_findOrAdd(id);
    return list->entries[index].source->GetValue(key);
}
}   // namespace ns_StructArrayImplementation_Object_asHalf

// @f4 0x1417d1e60
namespace ns_VariableIntArrayImplementation_asHalf {
// src: reasoned; a 4-byte entry whose first 16 bits are returned
struct Entry {
    unsigned short id;    // 00
    unsigned short unk02; // 02
};

struct Table {
    char unk00[0x20];
    Entry* entries;  // 20
};

// src: reasoned; writes entry i's id to *result and returns result. Name unknown.
unsigned short* VariableIntArrayImplementation_asHalf(const Table* table, unsigned short* result, int i)
{
    *result = table->entries[i].id;
    return result;
}
}   // namespace ns_VariableIntArrayImplementation_asHalf

// @f4 0x1417d1e80
namespace ns_hkDataArrayImpl_asHalf {
// hkDataArrayImpl::asHalf, from the PDB 1.10.155 symbol.

class hkHalf
{
public:
    hkHalf() {}
    uint16_t m_value;
};

class hkDataArrayImpl
{
public:
    hkHalf* asHalf(hkHalf* dst);
};

hkHalf* hkDataArrayImpl::asHalf(hkHalf* dst)
{
    hkHalf value;
    *dst = value;
    return dst;
}
}   // namespace ns_hkDataArrayImpl_asHalf

// @f4 0x1417d1e90
namespace ns_ByteArrayImplementation_asInt64 {
uint32_t ByteArrayImplementation_asInt64(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg2)))));
    return static_cast<uint32_t>(value2);
}
}   // namespace ns_ByteArrayImplementation_asInt64

// @f4 0x1417d1ed0
namespace ns_ArrayOfTuplesImplementation_View_asInt64 {
// src: reasoned; the object the view forwards to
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
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void* Slot19(int index);
};

struct Owner {
    char unk00[0x18];
    Target* target;  // 18
};

struct View {
    void* unk00;          // 00
    void* unk08;          // 08
    Owner* owner;      // 10
    int base;             // 18
};

// src: reasoned; slot 19 of the owner target with the index offset by this view base. Name unknown.
void* ArrayOfTuplesImplementation_View_asInt64(const View* view, int index)
{
    return view->owner->target->Slot19(index + view->base);
}
}   // namespace ns_ArrayOfTuplesImplementation_View_asInt64

// @f4 0x1417d1ef0
namespace ns_hkDataArrayImpl_asInt64 {
// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual __int64 asInt64(int index) const;
};

// The base data array holds no typed values.
// src: PC_PDB_2019 0x1417d1ef0
__int64 hkDataArrayImpl::asInt64(int index) const
{
    return 0;
}
}   // namespace ns_hkDataArrayImpl_asInt64

// @f4 0x1417d1f00
namespace ns_ByteArrayImplementation_asInt {
uint32_t ByteArrayImplementation_asInt(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg2)))));
    return static_cast<uint32_t>(value2);
}
}   // namespace ns_ByteArrayImplementation_asInt

// @f4 0x1417d1f10
namespace ns_StructArrayImplementation_Object_asInt {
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
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void* Slot19(int index);
};

struct Entry {
    void* unk00;            // 00
    Target* target;      // 08
};

struct Inner {
    void* unk00;              // 00
    void* unk08;              // 08
    Entry* entries;        // 10
};

int StructArrayImplementation_findOrAdd(void* inner);

struct View {
    void* unk00;           // 00
    void* unk08;           // 08
    Inner* inner;       // 10
    int index;             // 18
};

// src: reasoned; slot 19 of the current entry target (StructArrayImplementation_findOrAdd picks it) with this view index. Name unknown.
void* StructArrayImplementation_Object_asInt(const View* view)
{
    int current = StructArrayImplementation_findOrAdd(view->inner);
    return view->inner->entries[current].target->Slot19(view->index);
}
}   // namespace ns_StructArrayImplementation_Object_asInt

// @f4 0x1417d1f80
namespace ns_ArrayOfTuplesImplementation_View_asInt {
// src: reasoned; the object the view forwards to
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
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void* Slot17(int index);
};

struct Owner {
    char unk00[0x18];
    Target* target;  // 18
};

struct View {
    void* unk00;          // 00
    void* unk08;          // 08
    Owner* owner;      // 10
    int base;             // 18
};

// src: reasoned; slot 17 of the owner target with the index offset by this view base. Name unknown.
void* ArrayOfTuplesImplementation_View_asInt(const View* view, int index)
{
    return view->owner->target->Slot17(index + view->base);
}
}   // namespace ns_ArrayOfTuplesImplementation_View_asInt

// @f4 0x1417d1fa0
namespace ns_hkDataArrayImpl_asInt {
// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual int asInt(int index) const;
};

// The base data array holds no typed values.
// src: PC_PDB_2019 0x1417d1fa0
int hkDataArrayImpl::asInt(int index) const
{
    return 0;
}
}   // namespace ns_hkDataArrayImpl_asInt

// @f4 0x1417d1fb0
namespace ns_hkDataObjectDict_asInt {
class hkTypeManager
{
public:
    enum SubType
    {
        SUB_TYPE_VOID = 1,
        SUB_TYPE_BYTE = 2,
        SUB_TYPE_REAL = 3,
        SUB_TYPE_INT = 4
    };

    struct Type
    {
        SubType m_subType;
    };
};

struct _hkDataObject_MemberHandle
{
    const char* m_name;
    const char* m_description;
    const hkTypeManager::Type* m_type;
    const void* m_defaultValue;
};

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();

protected:
    hkUint16 m_externalCount;
    hkUint16 m_memSize;
    int m_count;
};

class hkDataClassDict;

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    virtual hkInt64 asInt(const _hkDataObject_MemberHandle* handle) = 0;
};

class hkDataObjectDict : public hkDataObjectImpl
{
public:
    virtual hkInt64 asInt(const _hkDataObject_MemberHandle* handle);

    struct MemberAccess
    {
        const _hkDataObject_MemberHandle* m_member;
        int m_index;
    };

    MemberAccess _readAccess(const _hkDataObject_MemberHandle* handle, hkTypeManager::SubType type);

private:
    struct MemberValue
    {
        const char* m_name;
        union
        {
            hkInt64 m_int;
            hkReal m_real;
            const void* m_ptr;
        };
    };

    hkDataClassDict* m_class;
    hkArrayBase<MemberValue> m_members;
};

// src: PC_PDB_2019 0x1417d1fb0
hkInt64 hkDataObjectDict::asInt(const _hkDataObject_MemberHandle* handle)
{
    const MemberAccess access = _readAccess(handle, hkTypeManager::SUB_TYPE_VOID);
    const hkInt64& integer = m_members[access.m_index].m_int;
    switch (access.m_member->m_type->m_subType) {
    case hkTypeManager::SUB_TYPE_BYTE:
    case hkTypeManager::SUB_TYPE_INT:
        return integer;
    default:
        return 0;
    }
}
}   // namespace ns_hkDataObjectDict_asInt

// @f4 0x1417d2000
namespace ns_StructArrayImplementation_Object_asObject {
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
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void* Slot21(int index);
};

struct Entry {
    void* unk00;            // 00
    Target* target;      // 08
};

struct Inner {
    void* unk00;              // 00
    void* unk08;              // 08
    Entry* entries;        // 10
};

int StructArrayImplementation_findOrAdd(void* inner);

struct View {
    void* unk00;           // 00
    void* unk08;           // 08
    Inner* inner;       // 10
    int index;             // 18
};

// src: reasoned; slot 21 of the current entry target (StructArrayImplementation_findOrAdd picks it) with this view index. Name unknown.
void* StructArrayImplementation_Object_asObject(const View* view)
{
    int current = StructArrayImplementation_findOrAdd(view->inner);
    return view->inner->entries[current].target->Slot21(view->index);
}
}   // namespace ns_StructArrayImplementation_Object_asObject

// @f4 0x1417d2040
namespace ns_PointerArrayImplementation_asObject {
// src: reasoned layout: an element array at +0x10
struct Array {
    void* unk00;  // 00
    void* unk08;  // 08
    void** elements;  // 10
};

// src: reasoned; pointer element i. Name unknown.
void* PointerArrayImplementation_asObject(const Array* array, int i)
{
    return array->elements[i];
}
}   // namespace ns_PointerArrayImplementation_asObject

// @f4 0x1417d2050
namespace ns_StructArrayImplementation_asObject {
extern "C" void* (__stdcall* imp_TlsGetValue)(unsigned long dwTlsIndex);   // TlsGetValue import
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(imp_TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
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
    hkMemoryAllocator* m_heap;   // 58
};
class hkReferencedObject {
public:
    hkReferencedObject() : m_memSizeAndRefCount(0xffff0000) {}
    virtual ~hkReferencedObject() {}
    uint32_t m_memSizeAndRefCount;   // 08 (low 16: reference count, high 16: memory size)
    int m_externalCount;             // 0c (hkDataObjectImpl's count, packed into the base's tail)
};
class hkDataObjectImpl : public hkReferencedObject {
public:
    hkDataObjectImpl() { m_externalCount = 0; }
    virtual ~hkDataObjectImpl() {}
};
class StructArrayImplementation {
public:
    virtual hkDataObjectImpl* asObject(int i) const;
    class Object : public hkDataObjectImpl {
    public:
        static void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes)); }
        static void operator delete(void* p, size_t nbytes);
        Object(const StructArrayImplementation* impl, int index) : m_impl(impl), m_index(index) {}
        virtual ~Object();
        const StructArrayImplementation* m_impl;   // 10
        int m_index;                               // 18
    };
};

// src: PC_PDB_2019 0x1417d2050
hkDataObjectImpl* StructArrayImplementation::asObject(int i) const {
    return new Object(this, i);
}
}   // namespace ns_StructArrayImplementation_asObject

// @f4 0x1417d20c0
namespace ns_ArrayOfTuplesImplementation_View_asObject {
// src: reasoned; the object the view forwards to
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
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void* Slot21(int index);
};

struct Owner {
    char unk00[0x18];
    Target* target;  // 18
};

struct View {
    void* unk00;          // 00
    void* unk08;          // 08
    Owner* owner;      // 10
    int base;             // 18
};

// src: reasoned; slot 21 of the owner target with the index offset by this view base. Name unknown.
void* ArrayOfTuplesImplementation_View_asObject(const View* view, int index)
{
    return view->owner->target->Slot21(index + view->base);
}
}   // namespace ns_ArrayOfTuplesImplementation_View_asObject

// @f4 0x1417d20e0
namespace ns_hkDataArrayImpl_asObject {
class hkDataObjectImpl;

// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual hkDataObjectImpl* asObject(int index) const;
};

// The base data array holds no objects.
// src: PC_PDB_2019 0x1417d20e0
hkDataObjectImpl* hkDataArrayImpl::asObject(int index) const
{
    return NULL;
}
}   // namespace ns_hkDataArrayImpl_asObject

// @f4 0x1417d20f0
namespace ns_hkDataObjectDict_asObject {
struct LookupResult {
    uint64_t unk00;
    int32_t index;
};

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void** table;
};

void hkDataObjectDict_readAccess(Owner* owner, LookupResult* result, void* key, int count);

void* hkDataObjectDict_asObject(Owner* owner, void* key)
{
    LookupResult result;
    hkDataObjectDict_readAccess(owner, &result, key, 6);
    int64_t index = result.index;
    return owner->table[index * 2 + 1];
}
}   // namespace ns_hkDataObjectDict_asObject

// @f4 0x1417d2130
namespace ns_StructArrayImplementation_Object_asReal {
struct PropertyColumn
{
    const uintptr_t* dispatch;

    void AccessValue(uint32_t index)
    {
        typedef void (*AccessValueFn)(PropertyColumn*, uint32_t);
        return reinterpret_cast<AccessValueFn>(dispatch[15])(this, index);
    }
};

struct Property
{
    const char* name;
    PropertyColumn* column;
};

struct PropertyName
{
    const char* data;
};

struct StructArray
{
    void* context;
    void* schema;
    Property* properties;
};

struct ArrayObject
{
    const void* dispatch;
    void* owner;
    StructArray* array;
    uint32_t index;
};

int32_t StructArrayImplementation_findOrAdd(StructArray* array, const PropertyName& name);

void StructArrayImplementation_Object_asReal(ArrayObject* object, const PropertyName& name)
{
    const int32_t property = StructArrayImplementation_findOrAdd(object->array, name);
    return object->array->properties[property].column->AccessValue(object->index);
}
}   // namespace ns_StructArrayImplementation_Object_asReal

// @f4 0x1417d2170
namespace ns_RealArrayImplementation_asReal {
// src: reasoned layout: an element array at +0x10
struct Array {
    void* unk00;  // 00
    void* unk08;  // 08
    float* elements;  // 10
};

// src: reasoned; float element i. Name unknown.
float RealArrayImplementation_asReal(const Array* array, int i)
{
    return array->elements[i];
}
}   // namespace ns_RealArrayImplementation_asReal

// @f4 0x1417d2180
namespace ns_RealArrayView_asReal {
// src: reasoned layout: an element array at +0x18
struct Array {
    void* unk00;  // 00
    void* unk08;  // 08
    void* unk10;  // 10
    float* elements;  // 18
};

// src: reasoned; float element i. Name unknown.
float RealArrayView_asReal(const Array* array, int i)
{
    return array->elements[i];
}
}   // namespace ns_RealArrayView_asReal

// @f4 0x1417d2190
namespace ns_ArrayOfTuplesImplementation_View_asReal {
struct IndexedStore;


struct IndexedStoreDispatch
{
    void (*otherOperations[15])();
    void (*SelectEntry)(IndexedStore* store, uint32_t index);
};

struct IndexedStore
{
    const IndexedStoreDispatch* dispatch;
};

struct StoreBinding
{
    void* owner;
    void* source;
    void* runtime;
    IndexedStore* store;
};

struct StoreRange
{
    void* owner;
    void* descriptor;
    StoreBinding* binding;
    uint32_t firstIndex;
};

void ArrayOfTuplesImplementation_View_asReal(StoreRange* range, uint32_t index)
{
    StoreBinding* binding = range->binding;
    index += range->firstIndex;
    IndexedStore* store = binding->store;
    return store->dispatch->SelectEntry(store, index);
}
}   // namespace ns_ArrayOfTuplesImplementation_View_asReal

// @f4 0x1417d21b0
namespace ns_hkDataArrayImpl_asReal {
// src: PC_PDB_2019 0x1417d21b0  hkDataArrayImpl::asReal
struct hkDataArrayImpl
{
    void** vtbl;              // 0x00
    float asReal(int index) const;
};

float hkDataArrayImpl::asReal(int index) const
{
    return 0.0f;
}
}   // namespace ns_hkDataArrayImpl_asReal

// @f4 0x1417d21c0
namespace ns_hkDataObjectDict_asReal {
struct LookupResult;
struct Owner;

struct MatchResult {
    uint64_t unk00;
    int32_t index;
    uint32_t unk0c;
};

struct Element {
    uint64_t unk00;
    float value;
    uint32_t unk0c;
};

struct Object {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Element* elements;
};
void hkDataObjectDict_readAccess(Owner*,LookupResult*,void*,int);

float hkDataObjectDict_asReal(Object* self, void* arg)
{
    MatchResult result;
    hkDataObjectDict_readAccess((Owner*)self, (LookupResult*)&result, arg, 3);
    int64_t index = result.index;
    return self->elements[index].value;
}
}   // namespace ns_hkDataObjectDict_asReal

// @f4 0x1417d2200
namespace ns_ArrayArrayImplementation_asStridedBasicArray {
// A four-byte result returned through memory.
struct Result
{
    Result(uint32_t value) : value(value) {}

    uint32_t value;
};

struct Object
{
    Result ArrayArrayImplementation_asStridedBasicArray();
};

// Always returns 1.
Result Object::ArrayArrayImplementation_asStridedBasicArray()
{
    return Result(1);
}
}   // namespace ns_ArrayArrayImplementation_asStridedBasicArray

// @f4 0x1417d2210
namespace ns_ArrayOfTuplesImplementation_asStridedBasicArray {
// A four-byte result returned through memory.
struct Result
{
    Result(uint32_t value) : value(value) {}

    uint32_t value;
};

struct Object
{
    Result ArrayOfTuplesImplementation_asStridedBasicArray();
};

// Always returns 1.
Result Object::ArrayOfTuplesImplementation_asStridedBasicArray()
{
    return Result(1);
}
}   // namespace ns_ArrayOfTuplesImplementation_asStridedBasicArray

// @f4 0x1417d2220
namespace ns_ByteArrayImplementation_asStridedBasicArray {
struct Arg2;
struct Object;
struct Arg1;

struct Arg2
{
	unsigned int u0;
	unsigned int u4;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned int u14;
};

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned int u18;
};

struct Arg1
{
	unsigned int u0;
};

Arg1* ByteArrayImplementation_asStridedBasicArray(Object* apThis, Arg1* apArg1, Arg2* apArg2)
{
	apArg2->u0 = 4;
	unsigned int v0 = apThis->u18;
	apArg1->u0 = 0;
	apArg2->u10 = v0;
	unsigned __int64 v1 = apThis->u10;
	apArg2->u4 = 1;
	apArg2->u8 = v1;
	apArg2->u14 = 1;
	return apArg1;
}
}   // namespace ns_ByteArrayImplementation_asStridedBasicArray

// @f4 0x1417d2250
namespace ns_CstringArrayImplementation_asStridedBasicArray {
// A four-byte result returned through memory.
struct Result
{
    Result(uint32_t value) : value(value) {}

    uint32_t value;
};

struct Object
{
    Result CstringArrayImplementation_asStridedBasicArray();
};

// Always returns 1.
Result Object::CstringArrayImplementation_asStridedBasicArray()
{
    return Result(1);
}
}   // namespace ns_CstringArrayImplementation_asStridedBasicArray

// @f4 0x1417d2260
namespace ns_PointerArrayImplementation_asStridedBasicArray {
// A four-byte result returned through memory.
struct Result
{
    Result(uint32_t value) : value(value) {}

    uint32_t value;
};

struct Object
{
    Result PointerArrayImplementation_asStridedBasicArray();
};

// Always returns 1.
Result Object::PointerArrayImplementation_asStridedBasicArray()
{
    return Result(1);
}
}   // namespace ns_PointerArrayImplementation_asStridedBasicArray

// @f4 0x1417d2270
namespace ns_RealArrayImplementation_asStridedBasicArray {
struct Object;
struct Arg1;
struct Arg2;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned int u18;
};

struct Arg1
{
	unsigned int u0;
};

struct Arg2
{
	unsigned int u0;
	unsigned int u4;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned int u14;
};

Arg1* RealArrayImplementation_asStridedBasicArray(Object* apThis, Arg1* apArg1, Arg2* apArg2)
{
	unsigned __int64 v0 = apThis->u10;
	apArg1->u0 = 0;
	apArg2->u8 = v0;
	unsigned int v1 = apThis->u18;
	apArg2->u14 = 4;
	apArg2->u10 = v1;
	apArg2->u0 = 0xb;
	apArg2->u4 = 1;
	return apArg1;
}
}   // namespace ns_RealArrayImplementation_asStridedBasicArray

// @f4 0x1417d22a0
namespace ns_RealArrayView_asStridedBasicArray {
struct Object;
struct Arg1;
struct Arg2;

struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
	unsigned int u20;
};

struct Arg1
{
	unsigned int u0;
};

struct Arg2
{
	unsigned int u0;
	unsigned int u4;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned int u14;
};

Arg1* RealArrayView_asStridedBasicArray(Object* apThis, Arg1* apArg1, Arg2* apArg2)
{
	unsigned __int64 v0 = apThis->u18;
	apArg1->u0 = 0;
	apArg2->u8 = v0;
	unsigned int v1 = apThis->u20;
	apArg2->u14 = 4;
	apArg2->u10 = v1;
	apArg2->u4 = 1;
	apArg2->u0 = 0xb;
	return apArg1;
}
}   // namespace ns_RealArrayView_asStridedBasicArray

// @f4 0x1417d22d0
namespace ns_StructArrayImplementation_asStridedBasicArray {
// A four-byte result returned through memory.
struct Result
{
    Result(uint32_t value) : value(value) {}

    uint32_t value;
};

struct Object
{
    Result StructArrayImplementation_asStridedBasicArray();
};

// Always returns 1.
Result Object::StructArrayImplementation_asStridedBasicArray()
{
    return Result(1);
}
}   // namespace ns_StructArrayImplementation_asStridedBasicArray

// @f4 0x1417d22e0
namespace ns_VariableIntArrayImplementation_asStridedBasicArray {
struct Source {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint64_t unk20;
    uint32_t unk28;
    uint32_t unk2c;
    uint64_t unk30;
    uint32_t unk38;
};

struct Result {
    uint32_t unk00;
    uint32_t unk04;
    uint64_t value;
    uint32_t unk10;
    uint32_t unk14;
};

Result* VariableIntArrayImplementation_asStridedBasicArray(Source* source, Result* out, Result* result)
{
    if (source->unk18 == 0) {
        result->unk00 = 7;
        result->unk10 = source->unk28;
        result->value = source->unk20;
        result->unk14 = 4;
    } else {
        result->unk00 = 9;
        result->unk10 = source->unk38;
        result->value = source->unk30;
        result->unk14 = 8;
    }
    result->unk04 = 1;
    out->unk00 = 0;
    return out;
}
}   // namespace ns_VariableIntArrayImplementation_asStridedBasicArray

// @f4 0x1417d2340
namespace ns_VecArrayImplementation_asStridedBasicArray {
struct Source_VecArrayImplementation_asStridedBasicArray {
    void* field00;
    void* field08;
    void* data10;
    int32_t total18;
    uint32_t field1c;
    void* field20;
    void* group28;
};

struct Info_VecArrayImplementation_asStridedBasicArray {
    uint32_t kind00;
    uint32_t count04;
    void* data08;
    uint32_t perItem10;
    uint32_t bytes14;
};

int32_t hkTypeManager_Type_getTupleSize(void* group) throw();

uint32_t* VecArrayImplementation_asStridedBasicArray(Source_VecArrayImplementation_asStridedBasicArray* self, uint32_t* result, Info_VecArrayImplementation_asStridedBasicArray* info)
{
    info->data08 = self->data10;
    int32_t total = self->total18;
    info->perItem10 = total / hkTypeManager_Type_getTupleSize(self->group28);
    info->bytes14 = hkTypeManager_Type_getTupleSize(self->group28) << 2;
    info->kind00 = 0xb;
    info->count04 = hkTypeManager_Type_getTupleSize(self->group28);
    *result = 0;
    return result;
}
}   // namespace ns_VecArrayImplementation_asStridedBasicArray

// @f4 0x1417d23c0
namespace ns_ArrayOfTuplesImplementation_View_asStridedBasicArray {
// A four-byte result returned through memory.
struct Result
{
    Result(uint32_t value) : value(value) {}

    uint32_t value;
};

struct Object
{
    Result ArrayOfTuplesImplementation_View_asStridedBasicArray();
};

// Always returns 1.
Result Object::ArrayOfTuplesImplementation_View_asStridedBasicArray()
{
    return Result(1);
}
}   // namespace ns_ArrayOfTuplesImplementation_View_asStridedBasicArray

// @f4 0x1417d23d0
namespace ns_CstringArrayImplementation_asString {
// src: reasoned layout: an element array at +0x10
struct Array {
    void* unk00;  // 00
    void* unk08;  // 08
    void** elements;  // 10
};

// src: reasoned; pointer element i. Name unknown.
void* CstringArrayImplementation_asString(const Array* array, int i)
{
    return array->elements[i];
}
}   // namespace ns_CstringArrayImplementation_asString

// @f4 0x1417d23e0
namespace ns_StructArrayImplementation_Object_asString {
struct PropertyColumn
{
    const uintptr_t* dispatch;

    void AccessValue(uint32_t index)
    {
        typedef void (*AccessValueFn)(PropertyColumn*, uint32_t);
        return reinterpret_cast<AccessValueFn>(dispatch[13])(this, index);
    }
};

struct Property
{
    const char* name;
    PropertyColumn* column;
};

struct PropertyName
{
    const char* data;
};

struct StructArray
{
    void* context;
    void* schema;
    Property* properties;
};

struct ArrayObject
{
    const void* dispatch;
    void* owner;
    StructArray* array;
    uint32_t index;
};

int32_t StructArrayImplementation_findOrAdd(StructArray* array, const PropertyName& name);

void StructArrayImplementation_Object_asString(ArrayObject* object, const PropertyName& name)
{
    const int32_t property = StructArrayImplementation_findOrAdd(object->array, name);
    return object->array->properties[property].column->AccessValue(object->index);
}
}   // namespace ns_StructArrayImplementation_Object_asString

// @f4 0x1417d2420
namespace ns_ArrayOfTuplesImplementation_View_asString {
// A tuple-access interface.  src: RTTI (ArrayOfTuplesImplementation vtable)
struct TupleAccess {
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
    virtual void unk60();
    virtual void GetTuple(int index);
};

// Holds the tuple-access interface.  src: reasoned layout (tuple array implementation)
struct TupleAccessHolder {
    void* unk00;
    void* unk08;
    void* unk10;
    TupleAccess* access;
};

struct ArrayOfTuplesImplementation {
    // A bounded view over the tuple array.  src: RTTI (??_7View@ArrayOfTuplesImplementation@@6B@)
    struct View {
        void* vtable;
        void* unk08;
        TupleAccessHolder* holder;
        int firstIndex;

        void GetTuple(int index);
    };
};

// Forwards a tuple lookup to the underlying array, shifted by the view's start.
// src: RTTI (View vtable slot 13), reasoned name from the forwarded tuple index.
void ArrayOfTuplesImplementation::View::GetTuple(int index)
{
    holder->access->GetTuple(index + firstIndex);
}
}   // namespace ns_ArrayOfTuplesImplementation_View_asString

// @f4 0x1417d2440
namespace ns_hkDataArrayImpl_asString {
// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual const char* asString(int index) const;
};

// The base data array holds no strings.
// src: PC_PDB_2019 0x1417d2440
const char* hkDataArrayImpl::asString(int index) const
{
    return NULL;
}
}   // namespace ns_hkDataArrayImpl_asString

// @f4 0x1417d2450
namespace ns_hkDataObjectDict_asString {
struct Result {
    uint64_t unk00;
    int32_t index;
};

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t* entries;
};

void hkDataObjectDict_readAccess(Owner* self, Result* result, void* arg, int count);

uint64_t hkDataObjectDict_asString(Owner* self, void* arg)
{
    Result result;
    hkDataObjectDict_readAccess(self, &result, arg, 5);
    int64_t index = result.index;
    uint64_t* entries = self->entries;
    return entries[index * 2 + 1];
}
}   // namespace ns_hkDataObjectDict_asString

// @f4 0x1417d2490
namespace ns_StructArrayImplementation_Object_asVec {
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
    virtual void* Slot11(int index);
};

struct Entry {
    void* unk00;            // 00
    Target* target;      // 08
};

struct Inner {
    void* unk00;              // 00
    void* unk08;              // 08
    Entry* entries;        // 10
};

int StructArrayImplementation_findOrAdd(void* inner);

struct View {
    void* unk00;           // 00
    void* unk08;           // 08
    Inner* inner;       // 10
    int index;             // 18
};

// src: reasoned; slot 11 of the current entry target (StructArrayImplementation_findOrAdd picks it) with this view index. Name unknown.
void* StructArrayImplementation_Object_asVec(const View* view)
{
    int current = StructArrayImplementation_findOrAdd(view->inner);
    return view->inner->entries[current].target->Slot11(view->index);
}
}   // namespace ns_StructArrayImplementation_Object_asVec

// @f4 0x1417d24d0
namespace ns_VecArrayImplementation_asVec {
int hkTypeManager_Type_getTupleSize(void* layout);

// Vector array: element data at 0x10, layout description at 0x28.
struct VecArrayImplementation
{
    virtual void Unk00();
    void* unk08;
    float* data;    // 0x10
    void* unk18;
    void* unk20;
    void* layout;   // 0x28

    float* asVec(int index);
};

// Returns the first component of the vector at index.
float* VecArrayImplementation::asVec(int index)
{
    return &data[hkTypeManager_Type_getTupleSize(layout) * index];
}
}   // namespace ns_VecArrayImplementation_asVec

// @f4 0x1417d2510
namespace ns_ArrayOfTuplesImplementation_View_asVec {
// src: reasoned; the object the view forwards to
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
    virtual void* Slot11(int index);
};

struct Owner {
    char unk00[0x18];
    Target* target;  // 18
};

struct View {
    void* unk00;          // 00
    void* unk08;          // 08
    Owner* owner;      // 10
    int base;             // 18
};

// src: reasoned; slot 11 of the owner target with the index offset by this view base. Name unknown.
void* ArrayOfTuplesImplementation_View_asVec(const View* view, int index)
{
    return view->owner->target->Slot11(index + view->base);
}
}   // namespace ns_ArrayOfTuplesImplementation_View_asVec

// @f4 0x1417d2530
namespace ns_hkDataArrayImpl_asVec {
// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual const float* asVec(int index) const;
};

// The base data array holds no vectors.
// src: PC_PDB_2019 0x1417d2530
const float* hkDataArrayImpl::asVec(int index) const
{
    return NULL;
}
}   // namespace ns_hkDataArrayImpl_asVec

// @f4 0x1417d2540
namespace ns_hkDataObjectDict_asVec {
// addr: 0x1417d2540
// src: reasoned; reads vector member handle from dictionary object and returns vector data pointer

struct MemberAccess
{
    uint64_t unk00;
    int32_t index;
    int32_t unk0C;
};

struct MemberEntry
{
    uint64_t unk00;
    uintptr_t value;
};

struct ObjectDict
{
    uint8_t unk00[0x18];
    MemberEntry* entries;
};

extern "C" void hkDataObjectDict_readAccess(ObjectDict* self, MemberAccess* out, const void* handle, int32_t subType);
extern "C" __declspec(noalias) const float* hkRealArrayImplementation_getReals(uintptr_t value, int32_t count);

const float* hkDataObjectDict_asVec(ObjectDict* self, const void* handle, int32_t count)
{
    MemberAccess access;
    hkDataObjectDict_readAccess(self, &access, handle, 9);
    return hkRealArrayImplementation_getReals(self->entries[access.index].value, count);
}
}   // namespace ns_hkDataObjectDict_asVec

// @f4 0x1417d2590
namespace ns_StructArrayImplementation_Object_assign_hkDataObject_Value {
extern "C" int32_t StructArrayImplementation_findOrAdd(void* self);
extern "C" void hkDataArrayImpl_set(void* self, uint32_t index, void* out);

struct StructArrayImplementation_Object_assign_hkDataObject_Value_Struct {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" void StructArrayImplementation_Object_assign_hkDataObject_Value(StructArrayImplementation_Object_assign_hkDataObject_Value_Struct* self, void* unused, void* out)
{
    int32_t index = StructArrayImplementation_findOrAdd(self->unk10);
    uint32_t count = self->unk18;
    void* target = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->unk10) + 0x10);
    void* entry = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(target) + (static_cast<int64_t>(index) * 2) * 8 + 8);
    hkDataArrayImpl_set(entry, count, out);
}
}   // namespace ns_StructArrayImplementation_Object_assign_hkDataObject_Value

// @f4 0x1417d25e0
namespace ns_StructArrayImplementation_Object_assign_signed {
extern "C" int32_t StructArrayImplementation_findOrAdd(void* self);

struct StructArrayImplementation_Object_assign_signed_Struct {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" void StructArrayImplementation_Object_assign_signed(StructArrayImplementation_Object_assign_signed_Struct* self, int32_t unused, int8_t flag)
{
    int32_t index = StructArrayImplementation_findOrAdd(self->unk10);
    uint8_t* table = *reinterpret_cast<uint8_t**>(reinterpret_cast<uint8_t*>(self->unk10) + 0x10);
    int64_t idx = static_cast<int64_t>(index);
    void* obj = *reinterpret_cast<void**>(table + (idx * 2) * 8 + 8);
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void (*Func)(void*, int32_t, int32_t);
    Func func = reinterpret_cast<Func>(vtable[0x90 / 8]);
    func(obj, self->unk18, flag);
}
}   // namespace ns_StructArrayImplementation_Object_assign_signed

// @f4 0x1417d2630
namespace ns_StructArrayImplementation_Object_assign_short {
extern "C" int StructArrayImplementation_findOrAdd(void* self);

struct Cls {
    uint8_t unk00[0x10];
    void* ptr10;
    uint32_t unk18;
};

extern "C" void StructArrayImplementation_Object_assign_short(Cls* self, uint32_t a2, int16_t a3)
{
    int idx = StructArrayImplementation_findOrAdd(self->ptr10);
    void* p = self->ptr10;
    void** table = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(p) + 0x10);
    void* obj = table[idx * 2 + 1];
    uint32_t edx = self->unk18;
    void** vtbl = *reinterpret_cast<void***>(obj);
    void (*fn)(void*, uint32_t, int) = reinterpret_cast<void (*)(void*, uint32_t, int)>(vtbl[0x90 / 8]);
    fn(obj, edx, a3);
}
}   // namespace ns_StructArrayImplementation_Object_assign_short

// @f4 0x1417d2680
namespace ns_StructArrayImplementation_Object_assign_int {
typedef void (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
uint64_t StructArrayImplementation_findOrAdd(uint64_t);

void StructArrayImplementation_Object_assign_int(int64_t argument1,uint64_t argument2,uint32_t argument3)

{
  int64_t *value1;
  int value2;

  value2 = (int)(StructArrayImplementation_findOrAdd((uint64_t)(*(uint64_t *)(argument1 + 0x10))));
  value1 = *(int64_t **)
            (*(int64_t *)(*(int64_t *)(argument1 + 0x10) + 0x10) + 8 + (int64_t)value2 * 0x10);


  (*reinterpret_cast<const StoredCallback1*>((*value1 + 0x90)))((uint64_t)(value1), (uint64_t)(*(uint32_t *)(argument1 + 0x18)), (uint64_t)(argument3));
  return;
}
}   // namespace ns_StructArrayImplementation_Object_assign_int

// @f4 0x1417d26d0
namespace ns_StructArrayImplementation_Object_assign_float {
struct Elem {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void Apply(uint32_t a, float c);
};

struct Pair { void* a; Elem* e; };

struct Inner {
    char pad[0x10];
    Pair* items;
};

int StructArrayImplementation_findOrAdd(Inner* p);

struct Outer {
    char pad[0x8];
    Inner* inner;
    uint32_t value;
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void StructArrayImplementation_Object_assign_float(uint64_t unused, float x);
};

void Outer::StructArrayImplementation_Object_assign_float(uint64_t unused, float x)
{
    int idx = StructArrayImplementation_findOrAdd(inner);
    inner->items[idx].e->Apply(value, x);
}
}   // namespace ns_StructArrayImplementation_Object_assign_float

// @f4 0x1417d2720
namespace ns_StructArrayImplementation_Object_assign_hkDataArrayImpl {
extern "C" int32_t StructArrayImplementation_findOrAdd(void* self);

struct StructArrayImplementation_Object_assign_hkDataArrayImpl_Struct {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" void StructArrayImplementation_Object_assign_hkDataArrayImpl(StructArrayImplementation_Object_assign_hkDataArrayImpl_Struct* self, void* param_rdx, void* param_r8)
{
    int32_t index = StructArrayImplementation_findOrAdd(self->unk10);
    uint8_t* base = *reinterpret_cast<uint8_t**>(reinterpret_cast<uint8_t*>(self->unk10) + 0x10);
    void* obj = *reinterpret_cast<void**>(base + (static_cast<int64_t>(index) * 2) * 8 + 8);
    void** vtable = *reinterpret_cast<void***>(obj);
    uint32_t value = self->unk18;
    reinterpret_cast<void(*)(void*, uint32_t, void*)>(vtable[0x18])(obj, value, param_r8);
}
}   // namespace ns_StructArrayImplementation_Object_assign_hkDataArrayImpl

// @f4 0x1417d2770
namespace ns_StructArrayImplementation_Object_assign_hkDataObjectImpl {
typedef void (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
uint64_t StructArrayImplementation_findOrAdd(uint64_t);

void StructArrayImplementation_Object_assign_hkDataObjectImpl(int64_t argument1,uint64_t argument2,uint64_t argument3)

{
  int64_t *value1;
  int value2;

  value2 = (int)(StructArrayImplementation_findOrAdd((uint64_t)(*(uint64_t *)(argument1 + 0x10))));
  value1 = *(int64_t **)
            (*(int64_t *)(*(int64_t *)(argument1 + 0x10) + 0x10) + 8 + (int64_t)value2 * 0x10);


  (*reinterpret_cast<const StoredCallback1*>((*value1 + 0xb0)))((uint64_t)(value1), (uint64_t)(*(uint32_t *)(argument1 + 0x18)), (uint64_t)(argument3));
  return;
}
}   // namespace ns_StructArrayImplementation_Object_assign_hkDataObjectImpl

// @f4 0x1417d27c0
namespace ns_StructArrayImplementation_Object_assign_char {
struct MemberValue;

// One column of a struct array: slot 14 writes the value of one element.
class MemberColumn
{
public:
    virtual ~MemberColumn();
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
    virtual void Slot12();
    virtual void Slot13();
    virtual bool SetElementValue(uint32_t element, MemberValue* value);
};

// Column table entry: name key, column.
struct ColumnEntry
{
    uint64_t key;
    MemberColumn* column;  // 0x08
};

// Shared implementation of a struct array: the column table.
struct StructArrayData
{
    uint8_t unk00[0x10];
    ColumnEntry* columns;  // 0x10
};

// One element of a struct array (StructArrayImplementation::Object).
struct StructArrayObject
{
    void* vtable;
    uint64_t unk08;
    StructArrayData* array;  // 0x10
    uint32_t element;        // 0x18

    bool StructArrayImplementation_Object_assign_char(const char* name, MemberValue* value);
};

int StructArrayImplementation_findOrAdd(StructArrayData* array, const char* name);

// Sets the named member of this element.
bool StructArrayObject::StructArrayImplementation_Object_assign_char(const char* name, MemberValue* value)
{
    int column = StructArrayImplementation_findOrAdd(array, name);
    return array->columns[column].column->SetElementValue(element, value);
}
}   // namespace ns_StructArrayImplementation_Object_assign_char

// @f4 0x1417d2810
namespace ns_StructArrayImplementation_Object_assign_float_int {
typedef void (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
uint64_t StructArrayImplementation_findOrAdd(uint64_t);

void StructArrayImplementation_Object_assign_float_int(int64_t argument1,uint64_t argument2,uint64_t argument3)

{
  int64_t *value1;
  int value2;

  value2 = (int)(StructArrayImplementation_findOrAdd((uint64_t)(*(uint64_t *)(argument1 + 0x10))));
  value1 = *(int64_t **)
            (*(int64_t *)(*(int64_t *)(argument1 + 0x10) + 0x10) + 8 + (int64_t)value2 * 0x10);


  (*reinterpret_cast<const StoredCallback1*>((*value1 + 0x60)))((uint64_t)(value1), (uint64_t)(*(uint32_t *)(argument1 + 0x18)), (uint64_t)(argument3));
  return;
}
}   // namespace ns_StructArrayImplementation_Object_assign_float_int

// @f4 0x1417d2860
namespace ns_StructArrayImplementation_Object_assign_hkHalf {
struct Options { uint16_t value; };

class Element
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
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
    virtual void Apply(uint32_t index, Options options);
};

struct Slot { uint64_t pad; Element* element; };

struct Table
{
    char pad[0x10];
    Slot* slots;      // 0x10
};

int StructArrayImplementation_findOrAdd(Table* table);

class Object
{
public:
    char pad[0x10];
    Table* table;     // 0x10
    uint32_t index;             // 0x18
    void StructArrayImplementation_Object_assign_hkHalf(void* unused, Options options);
};

void Object::StructArrayImplementation_Object_assign_hkHalf(void* unused, Options options)
{
    int slot = StructArrayImplementation_findOrAdd(table);
    table->slots[slot].element->Apply(index, options);
}
}   // namespace ns_StructArrayImplementation_Object_assign_hkHalf

// @f4 0x1417d28b0
namespace ns_StructArrayImplementation_Object_assign_int64 {
struct DispatchTable
{
    uint8_t unk00[0x10];
    void* entries;
};

struct DispatchEntry
{
    uint8_t unk00[8];
    void* object;
};

struct DispatchObjectVtbl
{
    uint8_t unk00[0xa0];
    void* (*dispatch)(void* self, uint32_t value, void* arg);
};

struct DispatchObject
{
    DispatchObjectVtbl* vtbl;
};

struct DispatchHolder
{
    uint8_t unk00[0x10];
    DispatchTable* table;
    uint32_t value;
};

int StructArrayImplementation_findOrAdd(void* table, void* key);

void* StructArrayImplementation_Object_assign_int64(DispatchHolder* self, void* key, void* arg)
{
    int index = StructArrayImplementation_findOrAdd(self->table, key);

    DispatchEntry* entries = (DispatchEntry*)self->table->entries;
    DispatchObject* object = (DispatchObject*)entries[index].object;

    return object->vtbl->dispatch(object, self->value, arg);
}
}   // namespace ns_StructArrayImplementation_Object_assign_int64

// @f4 0x1417d2900
namespace ns_hkDataObjectDict_assign_hkDataObject_Value {
// src: PC_PDB_2019 0x1417d2900

struct _hkDataObject_MemberHandle;
class hkDataObject_Value;

namespace hkTypeManager
{
    enum SubType
    {
        SUB_TYPE_INVALID = 0,
        SUB_TYPE_VOID = 1,
        SUB_TYPE_BYTE = 2,
        SUB_TYPE_REAL = 3,
        SUB_TYPE_INT = 4,
        SUB_TYPE_CSTRING = 5,
        SUB_TYPE_CLASS = 6,
        SUB_TYPE_POINTER = 7,
        SUB_TYPE_ARRAY = 8,
        SUB_TYPE_TUPLE = 9
    };

    struct Type
    {
        SubType m_subtype;                         // 0x00
    };
}

// hkDataClass::MemberDecl: declared member type lives at +0x10.
struct hkDataClass_MemberDecl
{
    void* unk00;                                   // 0x00
    void* unk08;                                   // 0x08
    hkTypeManager::Type* m_type;                   // 0x10
};

// Reference-counted base of Havok data dictionary objects and arrays.
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();
    void addReference() const { m_referenceCount++; }

    unsigned short m_externalReferenceCount;       // 0x08
    unsigned short unk0A;                          // 0x0A
    mutable int m_referenceCount;                  // 0x0C
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    virtual ~hkDataObjectImpl();
    virtual void assign(const _hkDataObject_MemberHandle* handle, const hkDataObject_Value& value);
};

class hkDataObject_Value
{
public:
    hkDataObjectImpl* m_impl;                      // 0x00
    const _hkDataObject_MemberHandle* m_handle;    // 0x08
};

class hkDataObjectDict : public hkDataObjectImpl
{
public:
    struct MemberAccess
    {
        const hkDataClass_MemberDecl* m_decl;      // 0x00
        int m_offset;                              // 0x08
    };

    // Tagged-union payload stored in each member slot (Havok Union in hkDataObjectDict.cpp).
    union MemberValue
    {
        hkInt64 i;
        hkReal r;
        const char* s;
        hkDataRefCounted* rc;
    };

    struct MemberData
    {
        const _hkDataObject_MemberHandle* m_handle; // 0x00
        MemberValue m_value;                        // 0x08
    };

    // Q14: In hkDataObjectDict.cpp, _readAccess and _writeAccess are defined in the same translation unit, so the
    // compiler knows their hidden return-value buffers (&src and &dst) do not escape. Declaring them noalias here
    // preserves that intra-TU non-escape information (and drops out once all three share a unit).
    __declspec(noalias) MemberAccess _readAccess(const _hkDataObject_MemberHandle* handle, hkTypeManager::SubType subType); // Q14:
    __declspec(noalias) MemberAccess _writeAccess(const _hkDataObject_MemberHandle* handle, hkTypeManager::SubType subType); // Q14:
    virtual void assign(const _hkDataObject_MemberHandle* handle, const hkDataObject_Value& value);

    void* m_class;                                 // 0x10 hkRefPtr<hkDataClassDict const>
    hkArrayBase<MemberData> m_memberData;          // 0x18
    unsigned int m_createdDuringPatching;          // 0x28
};

// src: PC_PDB_2019 0x1417d2900
void hkDataObjectDict::assign(const _hkDataObject_MemberHandle* handle, const hkDataObject_Value& value)
{
    hkDataObjectDict* srcObject = static_cast<hkDataObjectDict*>(value.m_impl);
    MemberAccess src = srcObject->_readAccess(value.m_handle, hkTypeManager::SUB_TYPE_VOID);
    MemberAccess dst = _writeAccess(handle, hkTypeManager::SUB_TYPE_VOID);

    // Q14: Reading the source union value before the type pointers keeps it in rax while the member decls use rcx.
    MemberValue srcValue = srcObject->m_memberData[src.m_offset].m_value;
    hkTypeManager::Type* srcType = src.m_decl->m_type;
    hkTypeManager::Type* dstType = dst.m_decl->m_type;

    if (srcType->m_subtype == hkTypeManager::SUB_TYPE_ARRAY || srcType->m_subtype == hkTypeManager::SUB_TYPE_TUPLE)
    {
        if (dstType->m_subtype == hkTypeManager::SUB_TYPE_ARRAY || dstType->m_subtype == hkTypeManager::SUB_TYPE_TUPLE)
        {
            if (srcValue.rc)
            {
                srcValue.rc->addReference();
            }
        }
    }
    else if (srcType->m_subtype == hkTypeManager::SUB_TYPE_POINTER && dstType->m_subtype == hkTypeManager::SUB_TYPE_POINTER)
    {
        if (srcValue.rc)
        {
            srcValue.rc->addReference();
        }
    }
    else if (srcType->m_subtype == hkTypeManager::SUB_TYPE_CLASS && srcType == dstType)
    {
        if (srcValue.rc)
        {
            srcValue.rc->addReference();
        }
    }

    m_memberData[dst.m_offset].m_value = srcObject->m_memberData[src.m_offset].m_value;
}
}   // namespace ns_hkDataObjectDict_assign_hkDataObject_Value

// @f4 0x1417d29d0
namespace ns_hkDataObjectDict_assign_int {
// src: PC_PDB_2019 0x1417d29d0

struct _hkDataObject_MemberHandle;
struct hkDataClassDict;

namespace hkTypeManager
{
	enum SubType
	{
		SUB_TYPE_INVALID = 0,
	};
}

class hkDataObjectImpl
{
public:
	virtual ~hkDataObjectImpl();
	void* m_impl;
};

template <typename T>
class hkRefPtr
{
public:
	T* m_p;
};

class hkDataObjectDict : public hkDataObjectImpl
{
public:
	struct MemberData
	{
		void* m_member;
		uint64_t m_value;
	};

	struct MemberAccess
	{
		_hkDataObject_MemberHandle* m_handle;
		int m_index;
		int _pad;
	};

	hkRefPtr<const hkDataClassDict> m_class;      // +0x10
	MemberData* m_memberData;                       // +0x18
	int m_memberDataSize;                           // +0x20
	int m_memberDataCapacity;                       // +0x24
	uint32_t m_createdDuringPatching;               // +0x28
	uint32_t _pad2c;                                // +0x2C

	virtual void assign(const _hkDataObject_MemberHandle* handle, int valueIn);
	MemberAccess _writeAccess(const _hkDataObject_MemberHandle* handle, hkTypeManager::SubType subType);
};

void hkDataObjectDict::assign(const _hkDataObject_MemberHandle* handle, int valueIn)
{
	MemberAccess mem = _writeAccess(handle, (hkTypeManager::SubType)1);
	int subType = *(int*)(*(uintptr_t*)((char*)mem.m_handle + 0x10));
	MemberData* data = &m_memberData[mem.m_index];
	switch (subType)
	{
	case 2:
	case 4:
		data->m_value = (int64_t)valueIn;
		break;
	case 3:
		*(float*)&data->m_value = (float)valueIn;
		break;
	}
}
}   // namespace ns_hkDataObjectDict_assign_int

// @f4 0x1417d2a40
namespace ns_hkDataObjectDict_assign_float {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkTypeManager {
enum SubType {
    TYPE_FLOAT = 3
};
}

struct _hkDataObject_MemberHandle;

struct Entry {
    uint64_t unknown000;
    float value;
};

class hkDataObjectDict {
public:
    struct MemberAccess {
        uint8_t unknown000[0x8];
        int index;
    };

    MemberAccess _writeAccess(const _hkDataObject_MemberHandle* handle, hkTypeManager::SubType type);

    uint8_t unknown000[0x18];
    Entry* unknown018;

    void assign(const _hkDataObject_MemberHandle* handle, float value);
};

void hkDataObjectDict_assign_float(hkDataObjectDict* object, const _hkDataObject_MemberHandle* handle, float value)
{
    hkDataObjectDict::MemberAccess access = object->_writeAccess(handle, hkTypeManager::TYPE_FLOAT);
    object->unknown018[access.index].value = value;
}
}   // namespace ns_hkDataObjectDict_assign_float

// @f4 0x1417d2a90
namespace ns_hkDataObjectDict_assign_hkDataArrayImpl {
struct hkTypeManager {
    enum SubType { SUB_TYPE_ARRAY = 1 };
    struct Type {
        int m_subType;
        hkBool isEqual(const Type* other) const;
    };
};
const char* hkTypeManager_Type_getTypeName(const hkTypeManager::Type* t);   // hkTypeManager::Type::getTypeName (not in the symbol map)

struct hkDataRefCounted {
    virtual void dtor0();
    virtual const hkTypeManager::Type* getType();
    int pad;
    int m_refCount;
    void addReference() { ++m_refCount; }
};
struct hkDataArrayImpl : hkDataRefCounted {};
struct _hkDataObject_MemberHandle;

struct MemberInfo { void* a; const hkTypeManager::Type* type; };
struct MemberEntry { void* a; void* b; MemberInfo* info; };

struct hkDataObjectImpl { virtual void v0(); char pad[8]; };

struct hkDataObjectDict : hkDataObjectImpl {
    struct MemberAccess { MemberEntry* entry; int index; };
    struct MemberData { void* name; hkDataRefCounted* value; };
    void* m_class;
    MemberData* m_memberData;
    MemberAccess _writeAccess(const _hkDataObject_MemberHandle* handle, hkTypeManager::SubType st);
    virtual void assign(const _hkDataObject_MemberHandle* handle, hkDataArrayImpl* value);
};

// src: PC_PDB_2019 0x1417d2a90
void hkDataObjectDict::assign(const _hkDataObject_MemberHandle* handle, hkDataArrayImpl* value)
{
    value->addReference();
    MemberAccess mem = _writeAccess(handle, hkTypeManager::SUB_TYPE_ARRAY);
    const hkTypeManager::Type* vt = value->getType();
    const hkTypeManager::Type* mt = mem.entry->info->type;
    if (mt->isEqual(vt))
    {
        m_memberData[mem.index].value = value;
    }
    else if (mt->m_subType == 6 && hkTypeManager_Type_getTypeName(mt) == 0 && vt->m_subType == 6)
    {
        m_memberData[mem.index].value = value;
    }
}
}   // namespace ns_hkDataObjectDict_assign_hkDataArrayImpl

// @f4 0x1417d2b30
namespace ns_hkDataObjectDict_assign_hkDataObjectImpl {
struct RefCounter
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t count;
};

struct MatchResult
{
    uint64_t unk00;
    int32_t index;
};

struct Owner
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void** entries;
};

void hkDataObjectDict_writeAccess(Owner* self, MatchResult* result, void* value, int mode);

void hkDataObjectDict_assign_hkDataObjectImpl(Owner* self, void* value, RefCounter* counted)
{
    if (counted != 0)
        ++counted->count;

    MatchResult result;
    hkDataObjectDict_writeAccess(self, &result, value, 6);

    int index = result.index;
    self->entries[index * 2 + 1] = counted;
}
}   // namespace ns_hkDataObjectDict_assign_hkDataObjectImpl

// @f4 0x1417d2be0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkDataObjectDict_assign_float_int {
// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 0x1417d2be0, hkDataObjectDict::assign(handle, const float*, nreal), hkDataObjectDict.cpp:1204-1227); layout via Geiger-1 hklayout, trimmed to the types used.
// hkRealArrayImplementation_getReals is hkRealArrayImplementation_getReals (13 bytes), ported from its listing: the game compiles it as a static helper in this unit.
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

struct _hkDataObject_MemberHandle;
class hkDataObjectImpl;
class hkDataWorldDict;
class hkDataArrayImpl;

namespace hkString
{
    void __cdecl memCpy(void* dst, const void* src, int nbytes);   // callee 0x1417cb... (the game's folded memcpy body)
}

// Havok 2014 SDK Common/Serialize/Data/hkDataObjectImpl.h
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();   // slot 0 (+0x0)
    void addReference() const { ++m_count; }
    mutable unsigned int m_memSizeAndExternalCount;   // 0x8
    mutable int m_count;   // 0xc
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
};

// Havok 2014 SDK hkDataObjectImpl.h hkDataArrayImpl virtual order: getType, clear, reserve, setSize (slot 4, +0x20)
class hkDataArrayImpl : public hkDataRefCounted
{
public:
    virtual int getType() const = 0;   // slot 1
    virtual void clear() = 0;   // slot 2
    virtual void reserve(int n) = 0;   // slot 3
    virtual void setSize(int size) = 0;   // slot 4
};

// Havok 2014 SDK Common/Serialize/TypeManager/hkTypeManager.h:109-175
class hkTypeManager
{
public:
    enum SubType
    {
        SUB_TYPE_INVALID, SUB_TYPE_VOID, SUB_TYPE_BYTE, SUB_TYPE_REAL, SUB_TYPE_INT, SUB_TYPE_CSTRING,
        SUB_TYPE_CLASS, SUB_TYPE_POINTER, SUB_TYPE_ARRAY, SUB_TYPE_TUPLE, SUB_TYPE_COUNT_OF
    };
    struct Type
    {
        __forceinline hkBool isTuple() const { return m_subType == SUB_TYPE_TUPLE; }   // SDK hkTypeManager.h:132
        __forceinline hkBool isReal() const { return m_subType == SUB_TYPE_REAL; }   // :154
        __forceinline Type* getParent() const { return m_parent; }   // SDK hkTypeManager.h:169 HK_FORCE_INLINE
        int getTupleSize() const;   // callee 0x141935b60
        hkTypeManager::SubType m_subType;   // 0x0
        hkTypeManager::Type* m_parent;   // 0x8
        __declspec(align(8)) unsigned char m_extra[0x8];   // 0x10
    };
};

class hkDataWorldDict
{
public:
    unsigned char m_pad[0x120];
};

class hkDataClassDict
{
public:
    struct MemberInfo
    {
        __declspec(align(8)) unsigned char m_name[0x8];   // 0x0
        __declspec(align(8)) unsigned char m_default[0x8];   // 0x8
        hkTypeManager::Type* m_type;   // 0x10
        const void* m_valuePtr;   // 0x18
    };
    unsigned char m_pad[0x10];
    hkDataWorldDict* m_world;   // 0x10
};

// the game's RealArrayImplementation: hkDataArrayImpl base then m_data (data pointer 0x10, size 0x18)
struct RealArrayImplementation : public hkDataArrayImpl
{
    hkArray<float,hkContainerHeapAllocator> m_data;   // 0x10
};

hkDataArrayImpl* hkDataArrayDict_create(hkDataWorldDict* world, hkTypeManager::Type* t, int size);   // hkDataArrayDict_create (0x1417cbb50)
int hkTypeManager_Type_getTupleSize(hkTypeManager::Type* t);   // hkTypeManager::Type::getTupleSize (0x141935b60)
void hkString_memCpy(void* dst, const void* src, int nbytes);   // the game's folded memcpy body (0x1416550a0)

// the trailing ... only keeps the compiler from inlining this one-use helper (the game calls it out of line)
static float* hkRealArrayImplementation_getReals(hkDataArrayImpl* arrayIn, int numReals, ...)
{
    RealArrayImplementation* array = static_cast<RealArrayImplementation*>(arrayIn);

    if (array->m_data.getSize() >= numReals)
    {
        return array->m_data.begin();
    }
    return 0;
}

class hkDataObjectDict : public hkDataObjectImpl
{
public:
    struct MemberAccess
    {
        const hkDataClassDict::MemberInfo* info;
        int index;
    };
    struct MemberData
    {
        __declspec(align(8)) unsigned char m_memberName[0x8];   // 0x0
        hkDataArrayImpl* m_value;   // 0x8: the game's Union (array pointer member used here)
    };
    virtual void assign(const _hkDataObject_MemberHandle* handle, const float* r, int nreal);
    hkDataObjectDict::MemberAccess _writeAccess(const _hkDataObject_MemberHandle* handle, hkTypeManager::SubType subType);   // callee 0x1417d1840
    const hkDataClassDict* m_class;   // 0x10
    hkArrayBase<hkDataObjectDict::MemberData> m_memberData;   // 0x18
    unsigned int m_createdDuringPatching;   // 0x28
};

void hkDataObjectDict::assign(const _hkDataObject_MemberHandle* handle, const float* r, int nreal)
{
    MemberAccess mem = _writeAccess(handle, hkTypeManager::SUB_TYPE_VOID);

    hkTypeManager::Type* type = mem.info->m_type;
    if (type->isTuple() && type->getParent()->isReal())
    {
        hkDataArrayImpl*& u = m_memberData[mem.index].m_value;
        if (u == 0)
        {
            u = hkDataArrayDict_create(m_class->m_world, type->getParent(), 0);
            u->setSize(hkTypeManager_Type_getTupleSize(type));
            u->addReference();
        }

        float* dst = hkRealArrayImplementation_getReals(u, nreal);
        hkString_memCpy(dst, r, sizeof(float) * nreal);
    }
}


}   // namespace ns_hkDataObjectDict_assign_float_int
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417d2cb0
namespace ns_hkDataObjectDict_assign_hkHalf {
class hkTypeManager
{
public:
    enum SubType
    {
        SUB_TYPE_REAL = 3
    };
};

struct _hkDataObject_MemberHandle;
class hkDataClassDict;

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
    virtual void assign(const _hkDataObject_MemberHandle* handle, hkHalf value) = 0;
};

class hkDataObjectDict : public hkDataObjectImpl
{
public:
    virtual void assign(const _hkDataObject_MemberHandle* handle, hkHalf value);

    struct MemberAccess
    {
        const _hkDataObject_MemberHandle* m_member;
        int m_index;
    };

    MemberAccess _writeAccess(const _hkDataObject_MemberHandle* handle, hkTypeManager::SubType type);

private:
    struct MemberValue
    {
        const char* m_name;
        union
        {
            hkInt64 m_int;
            hkReal m_real;
            const void* m_ptr;
        };
    };

    hkDataClassDict* m_class;
    hkArrayBase<MemberValue> m_members;
};

// src: PC_PDB_2019 0x1417d2cb0
void hkDataObjectDict::assign(const _hkDataObject_MemberHandle* handle, hkHalf value)
{
    const MemberAccess access = _writeAccess(handle, hkTypeManager::SUB_TYPE_REAL);
    hkReal real;
    value.store(&real);
    m_members[access.m_index].m_real = real;
}
}   // namespace ns_hkDataObjectDict_assign_hkHalf

// @f4 0x1417d2d00
namespace ns_hkDataObjectDict_assign_int64 {
struct MatchResult;
struct Owner;

struct TypeInfo
{
    int32_t type;
};

struct Node
{
    uint64_t unk00;
    uint64_t unk08;
    TypeInfo* typeInfo;
};

struct LookupResult
{
    Node* node;
    int32_t index;
};

struct Object
{
    uint64_t unk00;
    uint64_t value;
};

struct LocalOwner
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Object* entries;
};
void hkDataObjectDict_writeAccess(Owner*,MatchResult*,void*,int);

void hkDataObjectDict_assign_int64(LocalOwner* owner, void* arg, int64_t value)
{
    LookupResult result;
    hkDataObjectDict_writeAccess((Owner*)owner, (MatchResult*)&result, arg, 1);

    int32_t type = result.node->typeInfo->type;
    Object* entry = &owner->entries[result.index];

    switch (type)
    {
    case 2:
    case 4:
        entry->value = (uint64_t)value;
        break;
    case 3:
        *(float*)&entry->value = (float)value;
        break;
    }
}
}   // namespace ns_hkDataObjectDict_assign_int64

// @f4 0x1417d2d90
namespace ns_BasicArrayImplementation_unsigned_char_clear {
struct Obj {
    char m_pad_0x0[0x18];
    int m_value;
};

void BasicArrayImplementation_unsigned_char_clear(Obj* self) { self->m_value = 0; }
}   // namespace ns_BasicArrayImplementation_unsigned_char_clear

// @f4 0x1417d2da0
namespace ns_BasicArrayImplementation_float_clear {
struct Obj {
    char m_pad_0x0[0x18];
    int m_value;
};

void BasicArrayImplementation_float_clear(Obj* self) { self->m_value = 0; }
}   // namespace ns_BasicArrayImplementation_float_clear

// @f4 0x1417d2db0
namespace ns_BasicArrayImplementation_char_clear {
struct Obj {
    char m_pad_0x0[0x18];
    int m_value;
};

void BasicArrayImplementation_char_clear(Obj* self) { self->m_value = 0; }
}   // namespace ns_BasicArrayImplementation_char_clear

// @f4 0x1417d2dc0
namespace ns_BasicArrayImplementation_hkDataArrayImpl_clear {
struct Obj {
    char m_pad_0x0[0x18];
    int m_value;
};

void BasicArrayImplementation_hkDataArrayImpl_clear(Obj* self) { self->m_value = 0; }
}   // namespace ns_BasicArrayImplementation_hkDataArrayImpl_clear

// @f4 0x1417d2dd0
namespace ns_BasicArrayImplementation_hkDataObjectImpl_clear {
struct Obj {
    char m_pad_0x0[0x18];
    int m_value;
};

void BasicArrayImplementation_hkDataObjectImpl_clear(Obj* self) { self->m_value = 0; }
}   // namespace ns_BasicArrayImplementation_hkDataObjectImpl_clear

// @f4 0x1417d2de0
namespace ns_hkArrayBase_hkDataClassDict_Enum_clear {
// src: REASONED sets the field to the observed constant.
void hkArrayBase_hkDataClassDict_Enum_clear(uint32_t* fields) {
    fields[2] = 0x0;
}
}   // namespace ns_hkArrayBase_hkDataClassDict_Enum_clear

// @f4 0x1417d2df0
namespace ns_hkArrayBase_hkDataArrayImpl_clear {
struct Object
{
    void hkArrayBase_hkDataArrayImpl_clear();

    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Sets the field at 0x8 to 0.
void Object::hkArrayBase_hkDataArrayImpl_clear()
{
    value = 0;
}
}   // namespace ns_hkArrayBase_hkDataArrayImpl_clear

// @f4 0x1417d2e00
namespace ns_hkArrayBase_hkDataClassDict_clear {
// src: REASONED sets the field to the observed constant.
void SetDwordAt8To0(uint32_t* fields) {
    fields[2] = 0x0;
}
}   // namespace ns_hkArrayBase_hkDataClassDict_clear

// @f4 0x1417d2e10
namespace ns_hkArrayBase_hkDataObjectDict_clear {
// hkArrayBase_hkDataObjectDict_clear: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_hkDataObjectDict_clear();
};

void Object::hkArrayBase_hkDataObjectDict_clear()
{
    value = 0;
}
}   // namespace ns_hkArrayBase_hkDataObjectDict_clear

// @f4 0x1417d2e20
namespace ns_hkArrayBase_hkDataObjectImpl_clear {
// hkArrayBase_hkDataObjectImpl_clear: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_hkDataObjectImpl_clear();
};

void Object::hkArrayBase_hkDataObjectImpl_clear()
{
    value = 0;
}
}   // namespace ns_hkArrayBase_hkDataObjectImpl_clear

// @f4 0x1417d2e30
namespace ns_hkArrayBase_hkDataClassDict_Enum_Item_clear {
// hkArrayBase_hkDataClassDict_Enum_Item_clear: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_hkDataClassDict_Enum_Item_clear();
};

void Object::hkArrayBase_hkDataClassDict_Enum_Item_clear()
{
    value = 0;
}
}   // namespace ns_hkArrayBase_hkDataClassDict_Enum_Item_clear

// @f4 0x1417d2e40
namespace ns_hkArrayBase_hkDataClass_Cinfo_Member_clear {
struct Object
{
    void hkArrayBase_hkDataClass_Cinfo_Member_clear();

    uint64_t unk00;
    uint32_t count; // 0x08
};

// Resets the count.
void Object::hkArrayBase_hkDataClass_Cinfo_Member_clear()
{
    count = 0;
}
}   // namespace ns_hkArrayBase_hkDataClass_Cinfo_Member_clear

// @f4 0x1417d2e50
namespace ns_hkArrayBase_StructArrayImplementation_MemberData_clear {
// hkArrayBase_StructArrayImplementation_MemberData_clear: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_StructArrayImplementation_MemberData_clear();
};

void Object::hkArrayBase_StructArrayImplementation_MemberData_clear()
{
    value = 0;
}
}   // namespace ns_hkArrayBase_StructArrayImplementation_MemberData_clear

// @f4 0x1417d2e60
namespace ns_hkArrayBase_hkDataObjectDict_MemberData_clear {
// hkArrayBase_hkDataObjectDict_MemberData_clear: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_hkDataObjectDict_MemberData_clear();
};

void Object::hkArrayBase_hkDataObjectDict_MemberData_clear()
{
    value = 0;
}
}   // namespace ns_hkArrayBase_hkDataObjectDict_MemberData_clear

// @f4 0x1417d2e70
namespace ns_hkArrayBase_hkDataClassDict_MemberInfo_clear {
// hkArrayBase_hkDataClassDict_MemberInfo_clear: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_hkDataClassDict_MemberInfo_clear();
};

void Object::hkArrayBase_hkDataClassDict_MemberInfo_clear()
{
    value = 0;
}
}   // namespace ns_hkArrayBase_hkDataClassDict_MemberInfo_clear

// @f4 0x1417d2e80
namespace ns_hkArrayBase_clear_hkSerializeMultiMap_hkDataClassDict {
// hkArrayBase_clear_hkSerializeMultiMap_hkDataClassDict: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_clear_hkSerializeMultiMap_hkDataClassDict();
};

void Object::hkArrayBase_clear_hkSerializeMultiMap_hkDataClassDict()
{
    value = 0;
}
}   // namespace ns_hkArrayBase_clear_hkSerializeMultiMap_hkDataClassDict

// @f4 0x1417d2e90
namespace ns_hkArrayBase_clear_hkDataObjectDict {
// hkArrayBase_clear_hkDataObjectDict: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_clear_hkDataObjectDict();
};

void Object::hkArrayBase_clear_hkDataObjectDict()
{
    value = 0;
}
}   // namespace ns_hkArrayBase_clear_hkDataObjectDict

// @f4 0x1417d2ea0
namespace ns_hkArrayBase_hkDataClass_MemberInfo_clear {
struct Object
{
    void hkArrayBase_hkDataClass_MemberInfo_clear();

    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Sets the field at 0x8 to 0.
void Object::hkArrayBase_hkDataClass_MemberInfo_clear()
{
    value = 0;
}
}   // namespace ns_hkArrayBase_hkDataClass_MemberInfo_clear

// @f4 0x1417d2eb0
namespace ns_hkArrayBase_int64_clear {
// hkArrayBase_int64_clear: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_int64_clear();
};

void Object::hkArrayBase_int64_clear()
{
    value = 0;
}
}   // namespace ns_hkArrayBase_int64_clear

// @f4 0x1417d2ec0
namespace ns_hkPointerMap_hkDataClassDict_int_hkContainerHeapAllocator_clear {
void hkMapBase_clear_uint64();

void hkPointerMap_hkDataClassDict_int_hkContainerHeapAllocator_clear(void)
{
    hkMapBase_clear_uint64();
    return;
}
}   // namespace ns_hkPointerMap_hkDataClassDict_int_hkContainerHeapAllocator_clear

// @f4 0x1417d2ed0
namespace ns_hkSerializeMultiMap_clear_hkDataClassDict {
struct Member10
{
	char data[0x10];
};

struct Object
{
	char pad00[0x8];
	unsigned int u8;
	char pad0c[0x4];
	Member10 k10;
	unsigned int u20;
};
void hkMapBase_clear_uint64(void* apThis);

void hkSerializeMultiMap_clear_hkDataClassDict(Object* apThis)
{
	apThis->u8 = 0;
	hkMapBase_clear_uint64(&apThis->k10);
	apThis->u20 = 0xffffffff;
}
}   // namespace ns_hkSerializeMultiMap_clear_hkDataClassDict

// @f4 0x1417d2f00
namespace ns_ArrayArrayImplementation_clear {
struct Cls {
    uint8_t unk00[0x10];
    void** items;
    int32_t count;
};

struct RefObj {
    void** vtable;
    uint32_t unk08;
    uint32_t refCount;
};

extern "C" void ArrayArrayImplementation_clear(Cls* self)
{
    int32_t i = 0;
    if (self->count <= 0) {
        return;
    }
    do {
        RefObj* obj = static_cast<RefObj*>(self->items[i]);
        if (obj != nullptr) {
            if (--obj->refCount == 0) {
                void** vt = obj->vtable;
                typedef void (*DtorFn)(RefObj*, int);
                reinterpret_cast<DtorFn>(vt[0])(obj, 1);
            }
        }
        ++i;
    } while (i < self->count);
}
}   // namespace ns_ArrayArrayImplementation_clear

// @f4 0x1417d2f60
namespace ns_ArrayOfTuplesImplementation_clear {
// ArrayOfTuplesImplementation_clear: calls virtual function 2 of the object held at +0x18.
// src: reasoned (name unknown)
class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();  // 10
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    Inner* inner;  // 18

    void ArrayOfTuplesImplementation_clear();
};

void Object::ArrayOfTuplesImplementation_clear()
{
    inner->Unk02();
}
}   // namespace ns_ArrayOfTuplesImplementation_clear

// @f4 0x1417d2f70
namespace ns_InternedStringHandle_clear {
// The reference word: a 16-bit count with 16 bits of flags.  src: reasoned name
union RefWord
{
    volatile long m_iWord;
    struct
    {
        unsigned short m_uCount;
        unsigned short m_uFlags;
    };
};

// A reference-counted object.  src: reasoned name
struct RefObject
{
    virtual void m_vfunc00();
    virtual void m_vfunc08();
    virtual void m_vfunc10();
    virtual void m_vfunc18();

    RefWord m_uRef;  // 0x08
};

// The object holding the reference.  src: reasoned name
struct RefHolder
{
    RefObject* m_pField0;  // 0x00
};

extern "C" RefObject InternedNullRefCounted;

// Adds one to the low 16 bits, preserving the high 16.  src: reasoned name
inline void IncrementRef(volatile long* word)
{
    long old;
    long next;
    do
    {
        old = *word;
        next = (old & ~0xFFFFL) | ((old + 1) & 0xFFFFL);
    } while (_InterlockedCompareExchange(word, next, old) != old);
}

// Subtracts one from the low 16 bits, preserving the high 16.  src: reasoned name
inline long DecrementRef(volatile long* word)
{
    long old;
    long next;
    do
    {
        old = *word;
        next = (old & ~0xFFFFL) | ((old - 1) & 0xFFFFL);
    } while (_InterlockedCompareExchange(word, next, old) != old);
    return next;
}

// src: reasoned name — releases the held object and stores the empty sentinel.
void InternedStringHandle_clear(RefHolder* self)
{
    if (InternedNullRefCounted.m_uRef.m_uFlags != 0)
        IncrementRef(&InternedNullRefCounted.m_uRef.m_iWord);

    RefObject* target = self->m_pField0;
    if (target && target->m_uRef.m_uFlags != 0)
    {
        long next = DecrementRef(&target->m_uRef.m_iWord);
        if ((unsigned short)next == 0)
            target->m_vfunc18();
    }

    self->m_pField0 = &InternedNullRefCounted;
}
}   // namespace ns_InternedStringHandle_clear

// @f4 0x1417d3010
namespace ns_RealArrayView_clear {
class RealArrayView;

void RealArrayView_clear(RealArrayView*)
{
}
}   // namespace ns_RealArrayView_clear

// @f4 0x1417d3020
namespace ns_StructArrayImplementation_clear {
struct Entry {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
};

struct EntryPair {
    uint64_t unk00;
    Entry* entry;
};

struct Notifier {
    uint64_t unk00;
    uint64_t unk08;
    EntryPair* entries;
    int count;
    int unk1c;
    uint64_t unk20;
    uint64_t unk28;
    int state;
};

void StructArrayImplementation_clear(Notifier* notifier)
{
    int i = 0;
    if (notifier->count > 0) {
        do {
            notifier->entries[i].entry->unk10();
            ++i;
        } while (i < notifier->count);
    }
    notifier->state = 0;
}
}   // namespace ns_StructArrayImplementation_clear

// @f4 0x1417d30a0
namespace ns_VariableIntArrayImplementation_clear {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
    int m18; // +0x18
    uint8_t pad1c[0xc];
    int m28; // +0x28
    uint8_t pad2c[0x4];
    void* m30; // +0x30
    int m38; // +0x38
    int m3c; // +0x3c
    unsigned char m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x18];
    Object3* m18; // +0x18
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};


void VariableIntArrayImplementation_clear(Object* apArg1)
{
    Object2* value = apArg1->m10;
    apArg1->m28 = 0;
    Object3* value3 = value->m18;
    int value2 = (&apArg1->m3c)[0];
    apArg1->m38 = 0;
    if (value2 >= 0)
    {
        value3->vf4(apArg1->m30, (value2 & 0x3fffffff) * 8);
    }
    apArg1->m30 = 0;
    apArg1->m3c = 0x80000000;
    apArg1->m18 = 0;
    apArg1->m40 = 0;
}
}   // namespace ns_VariableIntArrayImplementation_clear

// @f4 0x1417d3100
namespace ns_VecArrayImplementation_clear {
struct Obj {
    char m_pad_0x0[0x18];
    int m_value;
};

void VecArrayImplementation_clear(Obj* self) { self->m_value = 0; }
}   // namespace ns_VecArrayImplementation_clear

// @f4 0x1417d3110
namespace ns_ArrayOfTuplesImplementation_View_clear {
// The inner object only needs the virtual slot at +0x10.  src: reasoned name
struct Target
{
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void* Call();   // vtable +0x10
};

struct Middle { unsigned char pad18[0x18]; Target* target; };
struct Outer { unsigned char pad10[0x10]; Middle* middle; };

// Calls the target's virtual method through the two levels of indirection.
extern "C" void* ArrayOfTuplesImplementation_View_clear(Outer* self)
{
    return self->middle->target->Call();
}
}   // namespace ns_ArrayOfTuplesImplementation_View_clear

// @f4 0x1417d3120
namespace ns_hkDataObjectDict_clear {
// src: Havok 2013.2.0 SDK, Common/Serialize/Data/Dict/hkDataObjectDict.cpp

class hkDataArrayImpl;
class hkDataObjectImpl;
class hkDataWorldDict;

struct hkTypeManager
{
    struct Type;
};

namespace
{
    struct InternedString
    {
        InternedString() : m_cachedString(0) {}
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

        void clear(hkTypeManager::Type* typeIn, hkBool32 destroyStructs = false);
    };
}

// `anonymous namespace'::Union::clearArray (Union::clear's one-element call). Its name in the shared map carries the
// game's anonymous-namespace hash, which no compile of ours reproduces: called through its placeholder, declared with
// external linkage and not defined.
void Union_clearArray(hkTypeManager::Type* typeIn, Union* u, int n, hkBool32 destroyStructs);

inline void Union::clear(hkTypeManager::Type* typeIn, hkBool32 destroyStructs)
{
    Union_clearArray(typeIn, this, 1, destroyStructs);
}

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();
    mutable hkUint16 m_memSize;
    mutable hkInt16 m_externalCount;
    mutable hkInt32 m_count;
};

class hkDataObjectImpl : public hkDataRefCounted
{
};

class hkDataClassImpl : public hkDataRefCounted
{
};

class hkDataClassDict : public hkDataClassImpl
{
public:
    struct MemberInfo
    {
        InternedString m_name;
        Union m_default;
        hkTypeManager::Type* m_type;
        const void* m_valuePtr;
    };

    struct Enum;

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

    hkDataWorldDict* m_world;
    InternedStringHandle m_name;
    int m_version;
    hkRefPtr<hkDataClassDict> m_parent;
    hkArrayBase<Enum*> m_enums;
    hkArrayBase<MemberInfo> m_memberInfo;
    hkArrayBase<MemberInfo> m_hiddenMemberInfo;
};

class hkDataObjectDict : public hkDataObjectImpl
{
public:
    struct MemberData
    {
        InternedString m_memberName;
        Union m_value;
    };
    typedef hkDataClassDict::MemberInfo MemberInfo;

    void clear(int oindex, hkBool32 destroyStructs = false);

    hkRefPtr<const hkDataClassDict> m_class;
    hkArrayBase<MemberData> m_memberData;
    hkBool32 m_createdDuringPatching;
};

void hkDataObjectDict::clear(int oindex, hkBool32 destroyStructs)
{
    if (const MemberInfo* minfo = m_class->getMemberInfoByName(m_memberData[oindex].m_memberName))
    {
        Union& value = m_memberData[oindex].m_value;
        value.clear(minfo->m_type, destroyStructs);
    }
}
}   // namespace ns_hkDataObjectDict_clear

// @f4 0x1417d31b0
namespace ns_hkArray_hkDataArrayImpl_hkContainerTempAllocator_clearAndDeallocate {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerTempAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_hkDataArrayImpl_hkContainerTempAllocator_clearAndDeallocate();
};

void BufferStub::hkArray_hkDataArrayImpl_hkContainerTempAllocator_clearAndDeallocate()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerTempAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace ns_hkArray_hkDataArrayImpl_hkContainerTempAllocator_clearAndDeallocate

// @f4 0x1417d3210
namespace ns_hkArray_hkDataClassDict_hkContainerHeapAllocator_clearAndDeallocate {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_hkDataClassDict_hkContainerHeapAllocator_clearAndDeallocate();
};

void BufferStub::hkArray_hkDataClassDict_hkContainerHeapAllocator_clearAndDeallocate()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace ns_hkArray_hkDataClassDict_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1417d3270
namespace ns_hkArray_hkDataObjectDict_hkContainerHeapAllocator_clearAndDeallocate {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_hkDataObjectDict_hkContainerHeapAllocator_clearAndDeallocate();
};

void BufferStub::hkArray_hkDataObjectDict_hkContainerHeapAllocator_clearAndDeallocate()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace ns_hkArray_hkDataObjectDict_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1417d32d0
namespace ns_hkArray_hkDataObjectImpl_hkContainerTempAllocator_clearAndDeallocate {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerTempAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_hkDataObjectImpl_hkContainerTempAllocator_clearAndDeallocate();
};

void BufferStub::hkArray_hkDataObjectImpl_hkContainerTempAllocator_clearAndDeallocate()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerTempAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace ns_hkArray_hkDataObjectImpl_hkContainerTempAllocator_clearAndDeallocate

// @f4 0x1417d3330
namespace ns_hkArray_clearAndDeallocate_hkDataClass {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_clearAndDeallocate_hkDataClass(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 24);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkDataClass

// @f4 0x1417d3390
namespace ns_hkArray_clearAndDeallocate_hkSerializeMultiMap_hkDataClassDict {
// The Havok container heap allocator; slot 4 frees a buffer.
struct HeapAllocator {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char hkContainerHeapAllocator_s_alloc[];

// A 16-byte element.
struct LocalItem {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray {
    LocalItem* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void hkArray_clearAndDeallocate_hkSerializeMultiMap_hkDataClassDict();
};

// hkArray::clearAndDeallocate.
void HavokArray::hkArray_clearAndDeallocate_hkSerializeMultiMap_hkDataClassDict()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<HeapAllocator*>(hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(LocalItem)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace ns_hkArray_clearAndDeallocate_hkSerializeMultiMap_hkDataClassDict

// @f4 0x1417d33f0
namespace ns_hkArray_clearAndDeallocate_hkDataObjectDict {
// The Havok container heap allocator; slot 4 frees a buffer.
struct HeapAllocator {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char hkContainerHeapAllocator_s_alloc[];

// A 16-byte element.
struct LocalItem {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray {
    LocalItem* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void hkArray_clearAndDeallocate_hkDataObjectDict();
};

// hkArray::clearAndDeallocate.
void HavokArray::hkArray_clearAndDeallocate_hkDataObjectDict()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<HeapAllocator*>(hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(LocalItem)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace ns_hkArray_clearAndDeallocate_hkDataObjectDict

// @f4 0x1417d3450
namespace ns_hkArray_clearAndDeallocate_hkDataClass_MemberInfo_hkContainerTempAllocator {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerTempAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_hkDataClass_MemberInfo(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerTempAllocator_s_alloc[4](&hkContainerTempAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkDataClass_MemberInfo_hkContainerTempAllocator

// @f4 0x1417d34b0
namespace ns_Union_clearArray {
// src: PC_PDB_2019 0x1417d34b0
// Havok/Common/Serialize/Data/Dict/hkDataObjectDict.cpp

void hkString_strFree(char* s);

namespace hkTypeManager {

enum SubType
{
	SUBTYPE_VOID = 0,
	SUBTYPE_BYTE,
	SUBTYPE_INT,
	SUBTYPE_REAL,
	SUBTYPE_VEC_4,
	SUBTYPE_VEC_8,
	SUBTYPE_VEC_12,
	SUBTYPE_VEC_16,
	SUBTYPE_OBJECT,
	SUBTYPE_STRUCT,
	SUBTYPE_CSTRING,
	SUBTYPE_CLASS,
	SUBTYPE_POINTER,
	SUBTYPE_TUPLE
};

struct Type
{
	int m_subType;
	Type* m_parent;
	void* m_extra;
};

}

struct DictRefObject
{
	void** vfptr;
	int memSizeAndFlags;
	int referenceCount;
};

static void releaseOne(DictRefObject* obj)
{
	if (!obj)
		return;
	if (--obj->referenceCount == 0)
	{
		typedef void (__fastcall *DtorFn)(DictRefObject*, int);
		(*(DtorFn*)obj->vfptr)(obj, 1);
	}
}

namespace {

class Union
{
public:
	static void clearArray(hkTypeManager::Type* typeIn, Union* u, int n, unsigned int destroyStructs);
};

// src: PC_PDB_2019 0x1417d34b0
void Union::clearArray(hkTypeManager::Type* typeIn, Union* u, int n, unsigned int destroyStructs)
{
	int subType = typeIn->m_subType;
	if ((unsigned)(subType - 8) > 1u)
	{
		switch (subType)
		{
		case 7:
			for (int i = 0; i < n; ++i)
			{
				DictRefObject* obj = *((DictRefObject**)u + i);
				*((void**)u + i) = 0;
				if (obj)
				{
					if (--obj->referenceCount == 0)
					{
						typedef void (__fastcall *DtorFn)(DictRefObject*, int);
						(*(DtorFn*)obj->vfptr)(obj, 1);
					}
				}
			}
			break;
		case 6:
		{
			for (int i = 0; i < n; ++i)
			{
				DictRefObject* obj = *((DictRefObject**)u + i);
				*((void**)u + i) = 0;
				if (obj)
				{
					if (destroyStructs)
					{
						typedef void (__fastcall *DestroyFn)(DictRefObject*);
						(*(DestroyFn*)((char*)obj->vfptr + 0xe0))(obj);
					}
					if (--obj->referenceCount == 0)
					{
						typedef void (__fastcall *DtorFn)(DictRefObject*, int);
						(*(DtorFn*)obj->vfptr)(obj, 1);
					}
				}
			}
			break;
		}
		case 5:
			for (int i = 0; i < n; ++i)
			{
				char** slot = (char**)u + i;
				hkString_strFree(*slot);
				*slot = 0;
			}
			break;
		default:
			break;
		}
	}
	else
	{
		releaseOne(*(DictRefObject**)u);
		*(void**)u = 0;
	}
}

}
}   // namespace ns_Union_clearArray

// @f4 0x1417d35e0
namespace ns_StructArrayImplementation_Object_createdDuringPatching {
int StructArrayImplementation_Object_createdDuringPatching()
{
    return 0;
}
}   // namespace ns_StructArrayImplementation_Object_createdDuringPatching

// @f4 0x1417d35f0
namespace ns_hkDataObjectDict_createdDuringPatching {
// src: PC_PDB_2019 0x1417d35f0  virtual unsigned int hkDataObjectDict::createdDuringPatching() const
struct hkDataObjectDict_createdDuringPatching
{
    uint8_t pad0[0x28];   // 0x00
    int value;                // 0x28
    int get() const;
};

int hkDataObjectDict_createdDuringPatching::get() const
{
    return value;
}
}   // namespace ns_hkDataObjectDict_createdDuringPatching

// @f4 0x1417d3600
namespace ns_StructArrayImplementation_Object_destroy {
// Does nothing (an empty override or callback).
void StructArrayImplementation_Object_destroy()
{
}
}   // namespace ns_StructArrayImplementation_Object_destroy

// @f4 0x1417d3610
namespace ns_hkDataObjectDict_destroy {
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
    inline InternedString intern(const char*);

private:
    hkMemoryAllocator* m_allocator;
    hkStringMap<hkDataClassDict*> m_classes;
    char m_pad[0x78 - 0x20];
    hkStringMap<char*> m_interns;
};

// hkString::strDup (the shared map has no name at this address).
char* hkString_strDup(const char* s);

inline InternedString hkDataWorldDict::ObjectTracker::intern(const char* sin)
{
    if (sin != 0)
    {
        char* s = m_interns.getWithDefault(sin, 0);
        if (s == 0)
        {
            s = hkString_strDup(sin);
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

class hkDataObject_Value
{
public:
    hkDataObjectImpl* m_impl;
    hkDataObject_MemberHandle m_handle;
};

class hkDataObjectDict : public hkDataObjectImpl
{
public:
    inline hkMemoryAllocator& getAllocator() { return *m_class->m_world->m_allocator; }

    struct MemberData
    {
        InternedString m_memberName;
        Union m_value;
    };
    typedef hkDataClassDict::MemberInfo MemberInfo;

    hkRefPtr<const hkDataClassDict> m_class;
    hkArrayBase<MemberData> m_memberData;
    hkBool32 m_createdDuringPatching;

    struct MemberAccess
    {
        MemberAccess(const MemberInfo* m, int i) : info(m), index(i) {}
        const MemberInfo* info;
        int index;
    };

    virtual void destroy();

    void clear(int oindex, hkBool32 destroyStructs = false)
    {
        if (const MemberInfo* minfo = m_class->getMemberInfoByName(m_memberData[oindex].m_memberName))
        {
            Union& value = m_memberData[oindex].m_value;
            value.clear(minfo->m_type, destroyStructs);
        }
    }

    MemberAccess _readAccess(MemberHandle handle, hkTypeManager::SubType subType);
    MemberAccess _writeAccess(MemberHandle handle, hkTypeManager::SubType subType);
};

void hkDataObjectDict::destroy()
{
    for (int i = 0; i < m_memberData.getSize(); ++i)
    {
        clear(i, true);
    }
    m_memberData._clearAndDeallocate(getAllocator());
}
}   // namespace ns_hkDataObjectDict_destroy

// @f4 0x1417d3700
namespace ns_StructArrayImplementation_Object_destroyMember {
// Does nothing (an empty override or callback).
void StructArrayImplementation_Object_destroyMember()
{
}
}   // namespace ns_StructArrayImplementation_Object_destroyMember

// @f4 0x1417d3710
namespace ns_hkDataObjectDict_destroyMember {
struct Container;

struct Inner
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
    uint8_t unk78;
};

struct Intermediate
{
    uint64_t unk00;
    uint64_t unk08;
    Inner* inner;
};

struct Mid
{
    uint64_t unk00;
    uint64_t unk08;
    Intermediate* intermediate;
};

struct Outer
{
    uint64_t unk00;
    uint64_t unk08;
    Mid* mid;
};
void* hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(Container*,void*,void*);
void* hkString_strDup(void* key);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(Container*,void*,void*);
void hkDataObjectDict_removeMember(Outer* self, void* entry, bool flag);

void hkDataObjectDict_destroyMember(Outer* self, void* key)
{
    Inner* inner = self->mid->intermediate->inner;
    void* entry;

    if (key != 0)
    {
        entry = hkCachedHashMap_getWithDefault_hkContainerHeapAllocator((Container*)&inner->unk78, key, (void*)0);
        if (entry == 0)
        {
            void* created = hkString_strDup(key);
            entry = created;
            hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert((Container*)&inner->unk78, created, created);
        }
    }
    else
    {
        entry = 0;
    }

    hkDataObjectDict_removeMember(self, entry, true);
}
}   // namespace ns_hkDataObjectDict_destroyMember

// @f4 0x1417d37b0
namespace ns_hkArray_hkDataArrayImpl_hkContainerTempAllocator_expandBy {
// src: Havok (hkArray<T>::expandBy -> hkArrayBase<T>::_expandBy for a 8-byte element): grows the array by n elements (reserving
// max(new size, twice the capacity) through hkArrayUtil::_reserve when needed) and returns the first new element.

class hkMemoryAllocator;

// src: Havok (hkResult)
class hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

struct Element
{
    char data[0x8];
};

// src: Havok (hkArrayBase<T>)
template <class T>
class LocalHkArrayBase
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    T* _expandBy(hkMemoryAllocator& alloc, int n);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkArrayUtil::_reserve)
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

template <class T>
T* LocalHkArrayBase<T>::_expandBy(hkMemoryAllocator& alloc, int n)
{
    int oldSize = m_size;
    int newSize = oldSize + n;
    if (getCapacity() < newSize) {
        int capacity2 = 2 * getCapacity();
        int newCapacity = (newSize < capacity2) ? capacity2 : newSize;
        hkArrayUtil_reserve(alloc, this, newCapacity, sizeof(T));
    }
    m_size += n;
    return m_data + oldSize;
}

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

// src: Havok (hkArray<T, hkContainerHeapAllocator>::expandBy)
template <class T>
class LocalHkArray : public LocalHkArrayBase<T>
{
public:
    T* expandBy(int n) { return this->_expandBy(hkContainerTempAllocator_s_alloc, n); }
};

template class LocalHkArray<Element>;
}   // namespace ns_hkArray_hkDataArrayImpl_hkContainerTempAllocator_expandBy

// @f4 0x1417d3820
namespace ns_hkArray_expandOne_hkDataClassDict_hkPointerMap {
struct Entry
{
    uint8_t data[0x10];
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacity;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserveMore(void* source, Array* array, int entrySize);

Entry* hkArray_expandOne_hkDataClassDict_hkPointerMap(Array* array)
{
    if (array->count == (array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, sizeof(Entry));
    return array->entries + array->count++;
}
}   // namespace ns_hkArray_expandOne_hkDataClassDict_hkPointerMap

// @f4 0x1417d3870
namespace ns_hkArray_expandOne_hkDataObjectDict {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserveMore(const void** alloc, void* arr, int elemSize);
struct Elem16 { uint64_t a, b; };
struct hkArray16 { Elem16* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
Elem16* hkArray_expandOne_hkDataObjectDict(hkArray16* self) {
    if (self->m_size == (self->m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, self, (int)sizeof(Elem16));
    }
    return &self->m_data[self->m_size++];
}
}   // namespace ns_hkArray_expandOne_hkDataObjectDict

// @f4 0x1417d38f0
namespace ns_hkDataWorldDict_ObjectTracker_findTrackedClasses {
extern unsigned char hkContainerTempAllocator_s_alloc[];
void hkArrayUtil_reserve(__int64, __int64, __int64, int, int);
__int64 hkCachedHashMap_getIterator_hkContainerHeapAllocator(__int64);
__int64 hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getNext(__int64, __int64);
__int64 hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getValue(__int64, __int64);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(__int64, __int64, __int64);

void hkDataWorldDict_ObjectTracker_findTrackedClasses(__int64 a0, __int64 a1)
{
    unsigned char valid;
    unsigned int cap = *(unsigned int*)((char*)a1 + 12) & (unsigned int)0x3fffffff;
    unsigned int rsrv = *(unsigned int*)((char*)a0 + 16);
    if ((int)cap < (int)rsrv) {
        unsigned int doubled = cap + cap;
        if ((int)rsrv < (int)doubled) {
            rsrv = doubled;
        }
        hkArrayUtil_reserve((__int64)&valid, (__int64)hkContainerTempAllocator_s_alloc, a1, (int)rsrv, 8);
    }
    __int64 map = a0 + 8;
    __int64 iter = hkCachedHashMap_getIterator_hkContainerHeapAllocator(map);
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(map, (__int64)&valid, iter);
    if (valid != 0) {
        do {
            __int64 value = hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getValue(map, iter);
            __int64* data = *(__int64**)a1;
            int index = *(int*)((char*)a1 + 8);
            data[index] = value;
            ++*(int*)((char*)a1 + 8);
            iter = hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getNext(map, iter);
            hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(map, (__int64)&valid, iter);
        } while (valid != 0);
    }
    return;
}
}   // namespace ns_hkDataWorldDict_ObjectTracker_findTrackedClasses

// @f4 0x1417d39b0
namespace ns_hkDataWorldDict_ObjectTracker_findTrackedObjectsByBase {
// src: Havok 2013.2.0 SDK, Common/Serialize/Data/Dict/hkDataObjectDict.cpp

class hkDataObjectDict;
class hkDataObjectImpl;
class hkDataArrayImpl;
class hkDataClassImpl;
class hkDataClassDict;
class hkDataWorldDict;
class hkStridedBasicArray;
class hkDataWorld;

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
    virtual const hkDataWorld* getWorld() const = 0;
    virtual const char* getName() const = 0;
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
    virtual int getSize() const = 0;
    virtual const hkDataClassImpl* getClass() const = 0;
    virtual hkDataWorld* getWorld() const = 0;
    virtual hkResult asStridedBasicArray(hkStridedBasicArray& arrOut) = 0;
    virtual int getUnderlyingIntegerSize() const { return 0; }
    virtual hkDataArrayImpl* swizzleObjectMember(const char* name) const { return 0; }
    virtual const hkReal* asVec(int index) const { return 0; }
    virtual void setVec(int index, const hkReal* val) {}
    virtual const char* asString(int index) const { return 0; }
    virtual void setString(int index, const char* val) {}
    virtual hkReal asReal(int index) const { return (hkReal)0; }
    virtual void setReal(int index, hkReal val) {}
    virtual int asInt(int index) const { return 0; }
    virtual void setInt(int index, int val) {}
    virtual hkInt64 asInt64(int index) const { return 0; }
    virtual void setInt64(int index, hkInt64 val) {}
    virtual hkDataObjectImpl* asObject(int index) const { return 0; }
};

class hkDataObjectDict : public hkDataObjectImpl
{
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
    void findTrackedObjectsByBase(const char* className, hkBool32 baseClass, hkBool32 addStructs, hkArray<hkDataObjectImpl*>::Temp& objectsOut) const;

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
char* hkString_strDup(const char* s);

inline InternedString hkDataWorldDict::ObjectTracker::intern(const char* sin)
{
    if (sin != 0)
    {
        char* s = m_interns.getWithDefault(sin, 0);
        if (s == 0)
        {
            s = hkString_strDup(sin);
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

// hkSerializeMultiMap<hkDataClassDict*, hkDataClassDict*>::getFirstIndex and
// hkSerializeMultiMap<hkDataClassDict*, hkDataObjectDict*>::getFirstIndex (the shared map has no name at these addresses).
int hkSerializeMultiMap_getFirstIndex_hkDataClassDict_hkPointerMap(const hkDataWorldDict::ObjectTracker::DerivedClassFromParentMap* map, hkDataClassDict* k);
int hkSerializeMultiMap_getFirstIndex_hkDataObjectDict(const hkDataWorldDict::ObjectTracker::ObjectsFromClassMap* map, hkDataClassDict* k);

void hkDataWorldDict::ObjectTracker::findTrackedObjectsByBase(const char* className, hkBool32 baseClass, hkBool32 addStructs, hkArray<hkDataObjectImpl*>::Temp& objectsOut) const
{
    hkDataClassDict* c = findTrackedClass(className);
    if (c)
    {
        for (int i = hkSerializeMultiMap_getFirstIndex_hkDataObjectDict(&m_objectsFromClass, c); i != -1; i = m_objectsFromClass.getNextIndex(i))
        {
            objectsOut.pushBack(m_objectsFromClass.getValue(i));
        }
        if (addStructs)
        {
            ArrayMap* map = m_arraysFromClass.getWithDefault(c, 0);
            if (map && map->getSize() > 0)
            {
                ArrayMap::Iterator iter = map->getIterator();
                for (; map->isValid(iter); iter = map->getNext(iter))
                {
                    hkDataArrayImpl* a = map->getKey(iter);

                    for (int j = 0; j < a->getSize(); ++j)
                    {
                        objectsOut.pushBack(a->asObject(j));
                    }
                }
            }
        }
        if (baseClass)
        {
            for (int i = hkSerializeMultiMap_getFirstIndex_hkDataClassDict_hkPointerMap(&m_derivedFromParent, c); i != -1; i = m_derivedFromParent.getNextIndex(i))
            {
                findTrackedObjectsByBase(m_derivedFromParent.getValue(i)->getName(), baseClass, addStructs, objectsOut);
            }
        }
    }
}
}   // namespace ns_hkDataWorldDict_ObjectTracker_findTrackedObjectsByBase

// @f4 0x1417d3c30
namespace ns_StructArrayImplementation_Object_getAllMemberHandles {
void StructArrayImplementation_Object_getAllMemberHandles(int64_t argument1,int64_t *argument2)

{

  int64_t value1;

  int64_t value2;

  int64_t value3;

  int64_t value4;

  int64_t value5;

  value1 = *argument2 + (int64_t)(int)argument2[1] * 8;

  for (value2 = *(int64_t *)(*(int64_t *)(argument1 + 0x10) + 0x20); value2 != 0;

      value2 = *(int64_t *)(value2 + 0x28)) {

    value5 = (int64_t)*(int *)(value2 + 0x48);

    value4 = *(int64_t *)(value2 + 0x40);

    value1 = value1 + value5 * -8;

    value3 = 0;

    if (0 < value5) {

      do {

        *(int64_t *)(value1 + value3 * 8) = value4;

        value3 = value3 + 1;

        value4 = value4 + 0x20;

      } while (value3 < value5);

    }

  }

  return;

}
}   // namespace ns_StructArrayImplementation_Object_getAllMemberHandles

// @f4 0x1417d3c90
namespace ns_hkDataObjectDict_getAllMemberHandles {
void hkDataObjectDict_getAllMemberHandles(int64_t argument1,int64_t *argument2)
{
  int64_t value1;
  int64_t value2;
  int64_t value3;
  int64_t value4;
  int64_t value5;

  value1 = *argument2 + (int64_t)(int)argument2[1] * 8;
  for (value2 = *(int64_t *)(argument1 + 0x10); value2 != 0; value2 = *(int64_t *)(value2 + 0x28)) {
    value5 = (int64_t)*(int *)(value2 + 0x48);
    value4 = *(int64_t *)(value2 + 0x40);
    value1 = value1 + value5 * -8;
    value3 = 0;
    if (0 < value5) {
      do {
        *(int64_t *)(value1 + value3 * 8) = value4;
        value3 = value3 + 1;
        value4 = value4 + 0x20;
      } while (value3 < value5);
    }
  }
  return;
}
}   // namespace ns_hkDataObjectDict_getAllMemberHandles

// @f4 0x1417d3cf0
namespace ns_hkDataClassDict_getAllMemberInfo {
struct Record
{
    uint64_t unk00;
    void* owner;
    uint64_t unk10;
    uint64_t unk18;
};

struct Node
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Node* next;
    uint64_t unk30;
    uint64_t unk38;
    Record* records;
    int32_t count;
};

struct Context
{
    Record* records;
    int32_t index;
};

void hkDataClassDict_getAllMemberInfo(Node* head, Context* context)
{
    Record* dest = context->records + context->index;
    Node* current = head;
    while (current != 0)
    {
        int32_t count = current->count;
        Record* source = current->records;
        dest -= count;
        for (int32_t i = 0; i < count; ++i)
        {
            dest[i].unk00 = source[i].unk00;
            dest[i].owner = head;
            dest[i].unk10 = source[i].unk10;
            dest[i].unk18 = source[i].unk18;
        }
        current = current->next;
    }
}
}   // namespace ns_hkDataClassDict_getAllMemberInfo

// @f4 0x1417d3d80
namespace ns_BasicArrayImplementation_unsigned_char_getAllocator {
// src: reasoned - chained pointer 0x20 -> 0x18
void* BasicArrayImplementation_unsigned_char_getAllocator(void* self)
{
    void* inner = *(void**)((char*)self + 0x20);
    return *(void**)((char*)inner + 0x18);
}
}   // namespace ns_BasicArrayImplementation_unsigned_char_getAllocator

// @f4 0x1417d3d90
namespace ns_BasicArrayImplementation_float_getAllocator {
struct Inner {
    uint8_t unk00[0x18];
    void *value;             // 0x18
};

struct Self {
    uint8_t unk00[0x20];
    Inner *inner;   // 0x20
};

void *BasicArrayImplementation_float_getAllocator(Self *self)
{
    return self->inner->value;
}
}   // namespace ns_BasicArrayImplementation_float_getAllocator

// @f4 0x1417d3da0
namespace ns_BasicArrayImplementation_char_getAllocator {
// BasicArrayImplementation_char_getAllocator: returns the pointer at +0x18 of the object held at +0x20.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    void*    value;  // 18
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    Inner* inner;  // 20

    void* BasicArrayImplementation_char_getAllocator();
};

void* Object::BasicArrayImplementation_char_getAllocator()
{
    return inner->value;
}
}   // namespace ns_BasicArrayImplementation_char_getAllocator

// @f4 0x1417d3db0
namespace ns_BasicArrayImplementation_hkDataArrayImpl_getAllocator {
// BasicArrayImplementation_hkDataArrayImpl_getAllocator: returns the pointer at +0x18 of the object held at +0x20.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    void*    value;  // 18
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    Inner* inner;  // 20

    void* BasicArrayImplementation_hkDataArrayImpl_getAllocator();
};

void* Object::BasicArrayImplementation_hkDataArrayImpl_getAllocator()
{
    return inner->value;
}
}   // namespace ns_BasicArrayImplementation_hkDataArrayImpl_getAllocator

// @f4 0x1417d3dc0
namespace ns_BasicArrayImplementation_hkDataObjectImpl_getAllocator {
// BasicArrayImplementation_hkDataObjectImpl_getAllocator: returns the pointer at +0x18 of the object held at +0x20.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    void*    value;  // 18
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    Inner* inner;  // 20

    void* BasicArrayImplementation_hkDataObjectImpl_getAllocator();
};

void* Object::BasicArrayImplementation_hkDataObjectImpl_getAllocator()
{
    return inner->value;
}
}   // namespace ns_BasicArrayImplementation_hkDataObjectImpl_getAllocator

// @f4 0x1417d3dd0
namespace ns_StructArrayImplementation_getAllocator {
// StructArrayImplementation_getAllocator: returns the pointer at +0x18 of the object held at +0x38.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    void*    value;  // 18
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    Inner* inner;  // 38

    void* StructArrayImplementation_getAllocator();
};

void* Object::StructArrayImplementation_getAllocator()
{
    return inner->value;
}
}   // namespace ns_StructArrayImplementation_getAllocator

// @f4 0x1417d3de0
namespace ns_VecArrayImplementation_getAllocator {
// VecArrayImplementation_getAllocator: returns the pointer at +0x18 of the object held at +0x20.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    void*    value;  // 18
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    Inner* inner;  // 20

    void* VecArrayImplementation_getAllocator();
};

void* Object::VecArrayImplementation_getAllocator()
{
    return inner->value;
}
}   // namespace ns_VecArrayImplementation_getAllocator

// @f4 0x1417d3df0
namespace ns_hkDataClassDict_getAllocator {
// hkDataClassDict_getAllocator: returns the pointer at +0x18 of the object held at +0x10.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    void*    value;  // 18
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner* inner;  // 10

    void* hkDataClassDict_getAllocator();
};

void* Object::hkDataClassDict_getAllocator()
{
    return inner->value;
}
}   // namespace ns_hkDataClassDict_getAllocator

// @f4 0x1417d3e00
namespace ns_hkDataObjectDict_getAllocator {
// src: REASONED follows the stored pointers and returns the final field.
uint64_t ReadNestedQwordAt10And10And18(const void* const* fields) {
    const void* const* level1 = static_cast<const void* const*>(fields[2]);
    const uint64_t* level2 = static_cast<const uint64_t*>(level1[2]);
    return level2[3];
}
}   // namespace ns_hkDataObjectDict_getAllocator

// @f4 0x1417d3e10
namespace ns_hkArrayBase_hkDataClassDict_Enum_getCapacity {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_hkDataClassDict_Enum_getCapacity(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_hkDataClassDict_Enum_getCapacity

// @f4 0x1417d3e20
namespace ns_hkArrayBase_hkDataArrayImpl_getCapacity {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_hkDataArrayImpl_getCapacity(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_hkDataArrayImpl_getCapacity

// @f4 0x1417d3e30
namespace ns_hkArrayBase_hkDataClassDict_getCapacity {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_hkDataClassDict_getCapacity(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_hkDataClassDict_getCapacity

// @f4 0x1417d3e40
namespace ns_hkArrayBase_hkDataObjectDict_getCapacity {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_hkDataObjectDict_getCapacity(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_hkDataObjectDict_getCapacity

// @f4 0x1417d3e50
namespace ns_hkArrayBase_hkDataObjectImpl_getCapacity {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_hkDataObjectImpl_getCapacity(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_hkDataObjectImpl_getCapacity

// @f4 0x1417d3e60
namespace ns_hkArrayBase_hkDataClassDict_Enum_Item_getCapacity {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_hkDataClassDict_Enum_Item_getCapacity(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_hkDataClassDict_Enum_Item_getCapacity

// @f4 0x1417d3e70
namespace ns_hkArrayBase_hkDataClass_Cinfo_Member_getCapacity {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_hkDataClass_Cinfo_Member_getCapacity(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_hkDataClass_Cinfo_Member_getCapacity

// @f4 0x1417d3e80
namespace ns_hkArrayBase_StructArrayImplementation_MemberData_getCapacity {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_StructArrayImplementation_MemberData_getCapacity(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_StructArrayImplementation_MemberData_getCapacity

// @f4 0x1417d3e90
namespace ns_hkArrayBase_hkDataObjectDict_MemberData_getCapacity {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_hkDataObjectDict_MemberData_getCapacity(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_hkDataObjectDict_MemberData_getCapacity

// @f4 0x1417d3ea0
namespace ns_hkArrayBase_hkDataClassDict_MemberInfo_getCapacity {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_hkDataClassDict_MemberInfo_getCapacity(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_hkDataClassDict_MemberInfo_getCapacity

// @f4 0x1417d3eb0
namespace ns_hkArrayBase_getCapacity_hkDataObjectDict_2 {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_getCapacity_hkDataObjectDict_2(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_getCapacity_hkDataObjectDict_2

// @f4 0x1417d3ec0
namespace ns_hkArrayBase_getCapacity_hkDataObjectDict {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_getCapacity_hkDataObjectDict(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_getCapacity_hkDataObjectDict

// @f4 0x1417d3ed0
namespace ns_hkArrayBase_hkDataClass_MemberInfo_getCapacity {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_hkDataClass_MemberInfo_getCapacity(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_hkDataClass_MemberInfo_getCapacity

// @f4 0x1417d3ee0
namespace ns_hkArrayBase_int64_getCapacity {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_int64_getCapacity(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_int64_getCapacity

// @f4 0x1417d3ef0
namespace ns_BasicArrayImplementation_unsigned_char_getClass {
class ByteArrayImplementation;

int BasicArrayImplementation_unsigned_char_getClass(const ByteArrayImplementation*)
{
    return 0;
}
}   // namespace ns_BasicArrayImplementation_unsigned_char_getClass

// @f4 0x1417d3f00
namespace ns_BasicArrayImplementation_float_getClass {
class RealArrayImplementation;

int BasicArrayImplementation_float_getClass(const RealArrayImplementation*)
{
    return 0;
}
}   // namespace ns_BasicArrayImplementation_float_getClass

// @f4 0x1417d3f10
namespace ns_BasicArrayImplementation_char_getClass {
class CstringArrayImplementation;

int BasicArrayImplementation_char_getClass(const CstringArrayImplementation*)
{
    return 0;
}
}   // namespace ns_BasicArrayImplementation_char_getClass

// @f4 0x1417d3f20
namespace ns_BasicArrayImplementation_hkDataArrayImpl_getClass {
class ArrayArrayImplementation;

int BasicArrayImplementation_hkDataArrayImpl_getClass(const ArrayArrayImplementation*)
{
    return 0;
}
}   // namespace ns_BasicArrayImplementation_hkDataArrayImpl_getClass

// @f4 0x1417d3f30
namespace ns_BasicArrayImplementation_hkDataObjectImpl_getClass {
class PointerArrayImplementation;

int BasicArrayImplementation_hkDataObjectImpl_getClass(const PointerArrayImplementation*)
{
    return 0;
}
}   // namespace ns_BasicArrayImplementation_hkDataObjectImpl_getClass

// @f4 0x1417d3f40
namespace ns_ArrayOfTuplesImplementation_getClass {
// Tuple metadata returned by the slot-1 accessor.  src: RTTI
struct TupleHeader {
    uint32_t elementCount;   // 6 selects the handled case
};

// Explicit callback table; the accept entry lives at offset 0x50.  src: RTTI
struct CallbackTable {
    void* slot00;
    void* slot01;
    void* slot02;
    void* slot03;
    void* slot04;
    void* slot05;
    void* slot06;
    void* slot07;
    void* slot08;
    void* slot09;
    void* (*accept)(void* self, void* value);
};

// A consumer whose first member points at its callback table.  src: RTTI
struct TupleConsumer {
    CallbackTable* callbacks;
};

// ArrayOfTuplesImplementation, virtual function slot 6.  src: RTTI
class ArrayOfTuplesImplementation {
public:
    virtual void* slot0();
    virtual TupleHeader* slot1();
    virtual void* slot2();
    virtual void* slot3();
    virtual void* slot4();
    virtual void* slot5();
    void* getClass();

private:
    void* m_ownedNode;
    TupleConsumer* m_consumer;
};

void* hkTypeManager_Type_getTypeName(void* tuple, TupleConsumer* consumer);

void* ArrayOfTuplesImplementation::getClass()
{
    TupleHeader* header = slot1();
    if (header->elementCount == 6) {
        CallbackTable* table = m_consumer->callbacks;
        void* value = hkTypeManager_Type_getTypeName(header, m_consumer);
        return table->accept(m_consumer, value);
    }
    return nullptr;
}
}   // namespace ns_ArrayOfTuplesImplementation_getClass

// @f4 0x1417d3f90
namespace ns_StructArrayImplementation_Object_getClass {
// StructArrayImplementation_Object_getClass: calls virtual function 6 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();  // 30
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner* inner;  // 10

    void StructArrayImplementation_Object_getClass();
};

void Object::StructArrayImplementation_Object_getClass()
{
    inner->Unk06();
}
}   // namespace ns_StructArrayImplementation_Object_getClass

// @f4 0x1417d3fa0
namespace ns_RealArrayView_getClass {
class RealArrayView;

int RealArrayView_getClass(const RealArrayView*)
{
    return 0;
}
}   // namespace ns_RealArrayView_getClass

// @f4 0x1417d3fb0
namespace ns_StructArrayImplementation_getClass {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* StructArrayImplementation_getClass(UnkObject* self) {
    return self->unk20;
}
}   // namespace ns_StructArrayImplementation_getClass

// @f4 0x1417d3fc0
namespace ns_VariableIntArrayImplementation_getClass {
class VariableIntArrayImplementation;

int VariableIntArrayImplementation_getClass(const VariableIntArrayImplementation*)
{
    return 0;
}
}   // namespace ns_VariableIntArrayImplementation_getClass

// @f4 0x1417d3fd0
namespace ns_VecArrayImplementation_getClass {
class VecArrayImplementation;

int VecArrayImplementation_getClass(const VecArrayImplementation*)
{
    return 0;
}
}   // namespace ns_VecArrayImplementation_getClass

// @f4 0x1417d3fe0
namespace ns_ArrayOfTuplesImplementation_View_getClass {
typedef uint64_t (*StoredCallback1)();
typedef uint64_t (*StoredCallback2)(uint64_t, uint64_t);
uint64_t hkTypeManager_Type_getTypeName(uint64_t);

uint64_t ArrayOfTuplesImplementation_View_getClass(int64_t *argument1)

{
  int64_t value1;
  int *destination2;
  uint64_t value3;

  destination2 = (int *)(*reinterpret_cast<const StoredCallback1*>((*argument1 + 8)))();
  if (*destination2 == 6) {
    value1 = **(int64_t **)(argument1[2] + 0x10);
    value3 = hkTypeManager_Type_getTypeName((uint64_t)(destination2));


    value3 = (*reinterpret_cast<const StoredCallback2*>((value1 + 0x50)))((uint64_t)(*(uint64_t *)(argument1[2] + 0x10)), (uint64_t)(value3));
    return value3;
  }
  return 0;
}
}   // namespace ns_ArrayOfTuplesImplementation_View_getClass

// @f4 0x1417d4030
namespace ns_hkDataObjectDict_getClass {
// hkDataObjectDict_getClass: returns the 64-bit value stored at offset 0x10 of its object.
struct Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t hkDataObjectDict_getClass(Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object *object)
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
char* hkString_strDup(const char* s);

inline InternedString hkDataWorldDict::ObjectTracker::intern(const char* sin)
{
    if (sin != 0)
    {
        char* s = m_interns.getWithDefault(sin, 0);
        if (s == 0)
        {
            s = hkString_strDup(sin);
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
namespace ns_hkSerializeMultiMap_getFirstIndex_hkDataClassDict_hkPointerMap {
void* hkMapBase_getWithDefault_uint64(void* string, const char* text, unsigned long long length);

// src: reasoned layout: a string member at +0x10
struct Owner {
    void* unk00;     // 00
    void* unk08;     // 08
    char text[8];    // 10
};

// src: reasoned; hkMapBase_getWithDefault_uint64 on the +0x10 member with the whole text (length -1). Name unknown.
void* hkSerializeMultiMap_getFirstIndex_hkDataClassDict_hkPointerMap(Owner* owner, const char* text)
{
    return hkMapBase_getWithDefault_uint64(owner->text, text, (unsigned long long)-1);
}
}   // namespace ns_hkSerializeMultiMap_getFirstIndex_hkDataClassDict_hkPointerMap

// @f4 0x1417d4150
namespace ns_hkSerializeMultiMap_getFirstIndex_hkDataObjectDict {
void* hkMapBase_getWithDefault_uint64(void* string, const char* text, unsigned long long length);

// src: reasoned layout: a string member at +0x10
struct Owner {
    void* unk00;     // 00
    void* unk08;     // 08
    char text[8];    // 10
};

// src: reasoned; hkMapBase_getWithDefault_uint64 on the +0x10 member with the whole text (length -1), a second copy. Name unknown.
void* hkSerializeMultiMap_getFirstIndex_hkDataObjectDict(Owner* owner, const char* text)
{
    return hkMapBase_getWithDefault_uint64(owner->text, text, (unsigned long long)-1);
}
}   // namespace ns_hkSerializeMultiMap_getFirstIndex_hkDataObjectDict

// @f4 0x1417d4160
namespace ns_hkSerializeMultiMap_getFreeIndex_hkDataClassDict_hkPointerMap {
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
}   // namespace ns_hkSerializeMultiMap_getFreeIndex_hkDataClassDict_hkPointerMap

// @f4 0x1417d41d0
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
void hkCachedHashMap_getIterator_hkContainerHeapAllocator();

void hkStringMap_char_hkContainerHeapAllocator_getIterator(void)
{
    hkCachedHashMap_getIterator_hkContainerHeapAllocator();
    return;
}
}   // namespace ns_hkStringMap_char_hkContainerHeapAllocator_getIterator

// @f4 0x1417d4330
namespace ns_hkStringMap_getIterator_InternedStringRefCounted {
void hkCachedHashMap_getIterator_hkContainerHeapAllocator();

void hkStringMap_getIterator_InternedStringRefCounted(void)
{
    hkCachedHashMap_getIterator_hkContainerHeapAllocator();
    return;
}
}   // namespace ns_hkStringMap_getIterator_InternedStringRefCounted

// @f4 0x1417d4340
namespace ns_hkStringMap_hkDataClassDict_hkContainerHeapAllocator_getIterator {
void hkCachedHashMap_getIterator_hkContainerHeapAllocator();

void hkStringMap_hkDataClassDict_hkContainerHeapAllocator_getIterator(void)
{
    hkCachedHashMap_getIterator_hkContainerHeapAllocator();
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
char* hkString_strDup(const char* src);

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
                r = hkString_strDup(s);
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

// src: reasoned; the 32-bit value of entry i. Name unknown.
unsigned int hkSerializeMultiMap_getNextIndex_hkDataObjectDict_2(const Array* array, int i)
{
    return array->entries[i].value;
}
}   // namespace ns_hkSerializeMultiMap_getNextIndex_hkDataObjectDict_2

// @f4 0x1417d4710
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

// src: reasoned; the 32-bit value of entry i, a second accessor. Name unknown.
unsigned int hkSerializeMultiMap_getNextIndex_hkDataObjectDict(const Array* array, int i)
{
    return array->entries[i].value;
}
}   // namespace ns_hkSerializeMultiMap_getNextIndex_hkDataObjectDict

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
namespace ns_hkArrayBase_getSize_hkSerializeMultiMap_hkDataClassDict {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_getSize_hkSerializeMultiMap_hkDataClassDict(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_hkArrayBase_getSize_hkSerializeMultiMap_hkDataClassDict

// @f4 0x1417d48b0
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
char* hkString_strDup(const char* s);

inline InternedString hkDataWorldDict::ObjectTracker::intern(const char* sin)
{
    if (sin != 0)
    {
        char* s = m_interns.getWithDefault(sin, 0);
        if (s == 0)
        {
            s = hkString_strDup(sin);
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
int hkSerializeMultiMap_getFirstIndex_hkDataClassDict_hkPointerMap(const hkDataWorldDict::ObjectTracker::DerivedClassFromParentMap* map, hkDataClassDict* k);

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
        for (int i = hkSerializeMultiMap_getFirstIndex_hkDataClassDict_hkPointerMap(&m_derivedFromParent, c); i != -1; i = m_derivedFromParent.getNextIndex(i))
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
