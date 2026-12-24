// Functions of Havok/common/serialize/data/dict/hkDataObjectDict in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkMultiMap.h"

// @f4 0x1417ca790
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkDataWorldDict_newClass {
// src: Havok 2013.2 Common/Serialize/Data/Dict/hkDataObjectDict.cpp:3240-3266 + PC_PDB_2019 0x1417ca790
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

extern "C" char* hkString_strDup_char(const char* src);   // hkString::strDup (unbound in kit symbol map)

template<class T0, class T1> class hkStringMap;
template<class T0, class T1> class hkCachedHashMap;
template<class T0, class T1, class T2> class hkSerializeMultiMap;
template<class T0, class T1> class hkStorageStringMap;
class hkDataArrayImpl;
class hkDataClass;
class hkDataClassDict;
class hkDataClassImpl;
class hkDataObjectDict;
class hkDataWorld;
class hkDataWorldDict;
class hkFreeList;
struct hkStringMapOperations;
class hkTypeManager;

namespace
{
    // src: Havok 2013.2 Common/Serialize/Data/Dict/hkDataObjectDict.cpp:42-59
    struct InternedString
    {
        InternedString() : m_cachedString(0) {}
        explicit InternedString(const char* s) : m_cachedString(s) {}
        const char* m_cachedString;
    };
}

// src: PC_PDB_2019 0x1417ca790 (hkFreeList layout)
class hkFreeList
{
public:
    struct Block;
    struct Element;
    hkFreeList::Element* m_free;   // 0x0
    unsigned __int64 m_elementSize;   // 0x8
    hkFreeList::Block* m_lastIncrementalBlock;   // 0x10
    hkFreeList::Block* m_activeBlocks;   // 0x18
    hkFreeList::Block* m_freeBlocks;   // 0x20
    unsigned __int64 m_blockSize;   // 0x28
    unsigned __int64 m_align;   // 0x30
    unsigned __int64 m_numBlockElements;   // 0x38
    unsigned char* m_top;   // 0x40
    unsigned char* m_blockEnd;   // 0x48
    hkMemoryAllocator* m_elementAllocator;   // 0x50
    hkMemoryAllocator* m_blockAllocator;   // 0x58
    unsigned __int64 m_totalNumElements;   // 0x60
    unsigned __int64 m_numFreeElements;   // 0x68
};

struct hkStringMapOperations
{
};

// src: Havok 2013.2 Common/Base/Container/StringMap/hkCachedHashMap.h:12-66
template<class Operations, class Allocator> class hkCachedHashMap
{
public:
    struct Elem;
    hkUlong getWithDefault(hkUlong key, hkUlong def) const;
    void insert(hkUlong key, hkUlong val);
    Elem* m_elem;   // 0x0
    int m_numElems;   // 0x8
    int m_hashMod;   // 0xc
    Operations m_ops;   // 0x10
};

// src: Havok 2013.2 Common/Base/Container/StringMap/hkStringMap.h:35-89
template<class V, class Allocator> class hkStringMap
{
public:
    __forceinline void insert(const char* key, V val)
    {
        m_map.insert(hkUlong(key), hkUlong(val));
    }
    __forceinline V getWithDefault(const char* key, V def) const
    {
        return (V)m_map.getWithDefault(hkUlong(key), hkUlong(def));
    }
    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;   // 0x0
};

template<class V, class Allocator> class hkStorageStringMap : public hkStringMap<V, Allocator>
{
public:
};

// src: PC_PDB_2019 0x1417ca790 (hkTypeManager layout)
class hkTypeManager : public hkReferencedObject
{
public:
    struct Type;
    enum SubType {};
    struct Type
    {
        hkTypeManager::SubType m_subType;   // 0x0
        hkTypeManager::Type* m_parent;   // 0x8
        __declspec(align(8)) unsigned char m_extra[0x8];   // 0x10
    };
    virtual ~hkTypeManager();   // slot 0 (+0x0)
    hkTypeManager::Type* addClass(const char* clsName);
    hkTypeManager::Type* m_homogenousClass;   // 0x10
    hkTypeManager::Type* m_builtInTypes[10];   // 0x18
    hkStorageStringMap<hkTypeManager::Type*, hkContainerHeapAllocator> m_classMap;   // 0x68
    hkPointerMultiMap<unsigned int, hkTypeManager::Type*> m_typeMultiMap;   // 0x80
    hkFreeList m_typeFreeList;   // 0x90
};

// src: Havok 2013.2 Common/Serialize/Data/hkDataObject.h:343-373
class hkDataClass
{
public:
    struct Cinfo
    {
        struct Member
        {
            const char* name;   // 0x0
            hkTypeManager::Type* type;   // 0x8
            const void* valuePtr;   // 0x10
        };
        const char* name;   // 0x0
        int version;   // 0x8
        const char* parent;   // 0x10
        hkArray<hkDataClass::Cinfo::Member, hkContainerHeapAllocator> members;   // 0x18
    };
    hkDataClassImpl* m_impl;   // 0x0
};

class hkDataWorld : public hkReferencedObject
{
public:
};

// src: Havok 2013.2 Common/Serialize/Util/hkSerializeMultiMap.h:18-45
template<class T0, class T1, class T2> class hkSerializeMultiMap
{
public:
    struct Value { T1 m_value; int m_next; };
    hkArray<Value, hkContainerHeapAllocator> m_valueChain;   // 0x0
    T2 m_indexMap;   // 0x10
    int m_freeChainStart;   // 0x20
};

// src: Havok 2013.2 Common/Serialize/Data/Dict/hkDataObjectDict.cpp:237-289,3160-3176
class hkDataWorldDict : public hkDataWorld
{
public:
    class ObjectTracker
    {
    public:
        inline void trackClass(hkDataClassDict* klass);
        inline hkDataClassDict* findTrackedClass(const char* name) const
        {
            return name ? m_classes.getWithDefault(name, 0) : 0;
        }
        inline InternedString intern(const char* sin)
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
        hkMemoryAllocator* m_allocator;   // 0x0
        hkStringMap<hkDataClassDict*, hkContainerHeapAllocator> m_classes;   // 0x8
        hkSerializeMultiMap<hkDataClassDict*, hkDataClassDict*, hkPointerMap<hkDataClassDict*, int, hkContainerHeapAllocator> > m_derivedFromParent;   // 0x20
        hkDataObjectDict* m_topLevelObject;   // 0x48
        hkSerializeMultiMap<hkDataClassDict*, hkDataObjectDict*, hkPointerMap<hkDataClassDict*, int, hkContainerHeapAllocator> > m_objectsFromClass;   // 0x50
        hkStringMap<char*, hkContainerHeapAllocator> m_interns;   // 0x78
        __declspec(align(8)) unsigned char m_internedClassNames[0x18];   // 0x90
        hkPointerMap<hkDataClassDict*, hkPointerMap<hkDataArrayImpl*, int, hkContainerHeapAllocator>*, hkContainerHeapAllocator> m_arraysFromClass;   // 0xa8
    };
    virtual hkDataClassImpl* newClass(const hkDataClass::Cinfo& cinfo);   // the target
    hkDataWorldDict::ObjectTracker* m_tracker;   // 0x10
    hkMemoryAllocator* m_allocator;   // 0x18
    hkTypeManager m_typeManager;   // 0x20
};

// src: Havok 2013.2 Common/Serialize/Data/hkDataObjectImpl.h:49-100
class hkDataRefCounted
{
public:
    __forceinline void* __cdecl operator new(hk_size_t nbytes)
    {
        hkDataRefCounted* b = static_cast<hkDataRefCounted*>(hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes)));
        return b;
    }
    __forceinline void __cdecl operator delete(void*, hk_size_t) {}
    __forceinline void* __cdecl operator new(hk_size_t, void* p) { return p; }
    __forceinline void __cdecl operator delete(void*, void*) {}
    virtual ~hkDataRefCounted();   // slot 0 (+0x0)
    void addReference() const { ++m_count; }
    void removeReference() const { if (--m_count == 0) delete this; }
    mutable hkUint16 m_memSize;   // 0x8
    mutable hkInt16 m_externalCount;   // 0xa
    mutable hkInt32 m_count;   // 0xc
};

class hkDataClassImpl : public hkDataRefCounted
{
public:
};

// src: Havok 2013.2 Common/Serialize/Data/Dict/hkDataObjectDict.cpp:295-726
class hkDataClassDict : public hkDataClassImpl
{
public:
    struct Enum;
    struct MemberInfo
    {
        MemberInfo() : m_type(0)
        {
            m_default = 0;
        }
        MemberInfo(const MemberInfo& other)
            : m_name(other.m_name), m_default(other.m_default), m_type(other.m_type), m_valuePtr(other.m_valuePtr)
        {
        }
        InternedString m_name;   // 0x0
        void* m_default;   // 0x8
        hkTypeManager::Type* m_type;   // 0x10
        const void* m_valuePtr;   // 0x18
    };
    hkDataClassDict(hkDataWorldDict* root, const char* name, int version);
    inline hkMemoryAllocator& getAllocator() const { return *m_world->m_allocator; }
    void setParent(hkDataClassDict* newParent) { m_parent = newParent; }
    void addMember(InternedString name, hkTypeManager::Type* type, const void* valuePtr)
    {
        MemberInfo m;
        m.m_name = name;
        m.m_type = type;
        m.m_default = 0;
        m.m_valuePtr = valuePtr;
        m_memberInfo._pushBack(getAllocator(), m);
    }
    hkDataWorldDict* m_world;   // 0x10
    __declspec(align(8)) unsigned char m_name[0x8];   // 0x18
    int m_version;   // 0x20
    hkRefPtr<hkDataClassDict> m_parent;   // 0x28
    hkArrayBase<hkDataClassDict::Enum*> m_enums;   // 0x30
    hkArrayBase<hkDataClassDict::MemberInfo> m_memberInfo;   // 0x40
    hkArrayBase<hkDataClassDict::MemberInfo> m_hiddenMemberInfo;   // 0x50
};

// src: Havok 2013.2 Common/Serialize/Data/Dict/hkDataObjectDict.cpp:3240-3266
hkDataClassImpl* hkDataWorldDict::newClass(const hkDataClass::Cinfo& cinfo)
{
    hkDataClassDict* c = new hkDataClassDict(this, cinfo.name, cinfo.version);

    if (cinfo.parent)
    {
        hkDataClassImpl* parent = m_tracker->findTrackedClass(cinfo.parent);
        c->setParent(static_cast<hkDataClassDict*>(parent));
    }
    c->addReference();
    m_tracker->trackClass(c);

    for (int i = 0; i < cinfo.members.getSize(); ++i)
    {
        const hkDataClass::Cinfo::Member& m = cinfo.members[i];
        c->addMember(m_tracker->intern(m.name), m.type, 0);
    }

    m_typeManager.addClass(cinfo.name);

    return c;
}
}   // namespace ns_hkDataWorldDict_newClass
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417cae10
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkDataWorldDict_copyClassFromWorld {
// src: PDB facts layouts + line map (PC_PDB_2019 0x1417cae10, hkDataWorldDict::copyClassFromWorld, hkDataObjectDict.cpp:3355-3399); layout via Geiger-1 hklayout; class/MemberInfo/Cinfo shapes from Havok 2014 SDK Common/Serialize/Data/hkDataObject.h:344-399 and hkDataObjectDeclarations.h:32-41; hkDataWorld virtual order from hkDataObject.h:439-508 (slots 4..24); the game's parent branch also copies the parent class first

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

struct InternedString { InternedString() : m_cachedString(0) {} explicit InternedString(const char* s) : m_cachedString(s) {} const char* m_cachedString; };
template<class T0, class T1> class hkStringMap;
template<class T0, class T1> class hkCachedHashMap;
template<class T0, class T1, class T2> class hkSerializeMultiMap;
template<class T0, class T1> class hkStorageStringMap;
class hkDataArrayImpl;
class hkDataClass;
class hkDataClassDict;
class hkDataClassImpl;
class hkDataObjectDict;
class hkDataObjectImpl;
class hkDataRefCounted;
class hkDataWorld;
class hkDataClass;
class hkDataWorldDict;
class hkFreeList;
struct hkStringMapOperations;
class hkTypeManager;

template<class T0, class T1, class T2> class hkSerializeMultiMap
{
public:
    struct Value { Value() : m_next(-1) {} T1 m_value; int m_next; };
    hkArray<Value,hkContainerHeapAllocator> m_valueChain;   // 0x0
    T2 m_indexMap;   // 0x10
    int m_freeChainStart;   // 0x20
};
template<class T0, class T1> class hkCachedHashMap
{
public:
    struct Elem;
    typename hkCachedHashMap::Elem* m_elem;   // 0x0
    int m_numElems;   // 0x8
    int m_hashMod;   // 0xc
    T0 m_ops;   // 0x10
};
struct hkStringMapOperations
{
};
template<class T0, class T1> class hkStringMap
{
public:
    hkCachedHashMap<hkStringMapOperations,T1> m_map;   // 0x0
};
class hkFreeList
{
public:
    struct Block;
    struct Element;
    // havok/source/common/base/memory/allocator/freelist/hkfreelist.h:44  (size 0x8)
    struct Element
    {
        hkFreeList::Element* m_next;   // 0x0
    };
    // havok/source/common/base/memory/allocator/freelist/hkfreelist.h:52  (size 0x20)
    struct Block
    {
        hkFreeList::Block* m_next;   // 0x0
        unsigned char* m_elementsAlloc;   // 0x8
        unsigned char* m_elements;   // 0x10
        unsigned __int64 m_numElements;   // 0x18
    };
    hkFreeList::Element* m_free;   // 0x0
    unsigned __int64 m_elementSize;   // 0x8
    hkFreeList::Block* m_lastIncrementalBlock;   // 0x10
    hkFreeList::Block* m_activeBlocks;   // 0x18
    hkFreeList::Block* m_freeBlocks;   // 0x20
    unsigned __int64 m_blockSize;   // 0x28
    unsigned __int64 m_align;   // 0x30
    unsigned __int64 m_numBlockElements;   // 0x38
    unsigned char* m_top;   // 0x40
    unsigned char* m_blockEnd;   // 0x48
    hkMemoryAllocator* m_elementAllocator;   // 0x50
    hkMemoryAllocator* m_blockAllocator;   // 0x58
    unsigned __int64 m_totalNumElements;   // 0x60
    unsigned __int64 m_numFreeElements;   // 0x68
};
template<class T0, class T1> class hkStorageStringMap : public hkStringMap<T0,T1>
{
public:
};
class hkTypeManager : public hkReferencedObject
{
public:
    struct Type;
    enum SubType { SUB_TYPE_CLASS = 6 };
    // havok/source/common/serialize/typemanager/hktypemanager.h:125  (size 0x18)
    struct Type
    {
        hkTypeManager::Type * findTerminal();   // callee 0x141935b30
        hkBool isClass() const { return m_subType == SUB_TYPE_CLASS; }
        hkTypeManager::SubType m_subType;   // 0x0
        hkTypeManager::Type* m_parent;   // 0x8
        __declspec(align(8)) unsigned char m_extra[0x8];   // 0x10: unnamed type in the PDB (no record); its bytes up to the next field
    };
    // virtual functions in vftable order (the overrides and new slots of this class)
    virtual ~hkTypeManager();   // slot 0 (+0x0)
    hkTypeManager::Type * copyType(hkTypeManager::Type * type);   // callee 0x1419366d0
    hkTypeManager::Type* m_homogenousClass;   // 0x10
    hkTypeManager::Type* m_builtInTypes[10];   // 0x18
    hkStorageStringMap<hkTypeManager::Type *,hkContainerHeapAllocator> m_classMap;   // 0x68
    hkPointerMultiMap<unsigned int,hkTypeManager::Type *> m_typeMultiMap;   // 0x80
    hkFreeList m_typeFreeList;   // 0x90
};
struct hkDataClass_MemberInfo
{
    hkDataClass_MemberInfo() : m_name(0), m_owner(0), m_type(0), m_valuePtr(0) {}
    const char* m_name;
    const hkDataClassImpl* m_owner;
    hkTypeManager::Type* m_type;
    const void* m_valuePtr;
};
struct hkDataClassCinfo
{
    struct Member { const char* name; hkTypeManager::Type* type; const void* valuePtr; };
    const char* name;
    int version;
    const char* parent;
    hkArray<Member> members;
};
class hkDataWorld : public hkReferencedObject
{
public:
    virtual hkDataClassImpl* newClass(const hkDataClassCinfo& cinfo) = 0;   // slot 4
    virtual void newObject() = 0;
    virtual void newArray() = 0;
    virtual void getType() = 0;
    virtual void getContents() = 0;
    virtual void findAllClasses() = 0;
    virtual hkDataClassImpl* findClass(const char* name) const = 0;   // slot 10
    virtual void findObject() = 0;
    virtual void getTypeManager() = 0;
    virtual void renameClass() ;
    virtual void removeClass() ;
    virtual void setClassVersion() ;
    virtual void setClassParent() ;
    virtual void addClassMember(hkDataClass& klass, const char* name, hkTypeManager::Type* type, const void* valuePtr);   // slot 17
    virtual void setClassMemberDefault();
    virtual void renameClassMember();
    virtual void removeClassMember();
    virtual void findObjectsByBaseClass();
    virtual void findObjectsByExactClass();
    virtual void castObject();
    virtual hkDataClassImpl* copyClassFromWorld(const char* name, const hkDataWorld& worldFrom);   // slot 24
};
class hkDataWorldDict : public hkDataWorld
{
public:
    class ObjectTracker;
    // Havok/common/serialize/data/dict/hkdataobjectdict.cpp:238  (size 0xb8)
    class ObjectTracker
    {
    public:
        hkMemoryAllocator* m_allocator;   // 0x0
        hkStringMap<hkDataClassDict *,hkContainerHeapAllocator> m_classes;   // 0x8
        hkSerializeMultiMap<hkDataClassDict *,hkDataClassDict *,hkPointerMap<hkDataClassDict *,int,hkContainerHeapAllocator> > m_derivedFromParent;   // 0x20
        hkDataObjectDict* m_topLevelObject;   // 0x48
        hkSerializeMultiMap<hkDataClassDict *,hkDataObjectDict *,hkPointerMap<hkDataClassDict *,int,hkContainerHeapAllocator> > m_objectsFromClass;   // 0x50
        hkStringMap<char *,hkContainerHeapAllocator> m_interns;   // 0x78
        __declspec(align(8)) unsigned char m_internedClassNames[0x18];   // 0x90: unnamed type in the PDB (no record); its bytes up to the next field
        hkPointerMap<hkDataClassDict *,hkPointerMap<hkDataArrayImpl *,int,hkContainerHeapAllocator> *,hkContainerHeapAllocator> m_arraysFromClass;   // 0xa8
    };
    // virtual list not emitted: base hkDataWorld: slot 4 (+0x20) holds __atonexitinit, not a hkDataWorld member (folded code or pure virtual)
    virtual hkDataClassImpl * copyClassFromWorld(char const * name, hkDataWorld const & worldFrom);   // the target
    hkDataWorldDict::ObjectTracker* m_tracker;   // 0x10
    hkMemoryAllocator* m_allocator;   // 0x18
    hkTypeManager m_typeManager;   // 0x20
};
class hkDataRefCounted
{
public:
    // virtual functions in vftable order (the overrides and new slots of this class)
    virtual ~hkDataRefCounted();   // slot 0 (+0x0)
    unsigned int m_memSizeAndExternalCount;   // 0x8
    int m_count;   // 0xc
};
class hkDataClassImpl : public hkDataRefCounted
{
public:
    virtual void v1();
    virtual const char* getName() const;
    virtual int getVersion() const;
    virtual hkDataClassImpl* getParent() const;
    virtual void isSuperClass();
    virtual int getNumDeclaredMembers() const;
    // virtual list not emitted: slot 1 (+0x8) holds __atonexitinit, not a hkDataClassImpl member (folded code or pure virtual)
};
class hkDataClassDict : public hkDataClassImpl
{
public:
    struct Enum;
    struct MemberInfo;
    hkDataWorldDict* m_world;   // 0x10
    __declspec(align(8)) unsigned char m_name[0x8];   // 0x18: unnamed type in the PDB (no record); its bytes up to the next field
    int m_version;   // 0x20
    hkRefPtr<hkDataClassDict> m_parent;   // 0x28
    hkArrayBase<hkDataClassDict::Enum *> m_enums;   // 0x30
    hkArrayBase<hkDataClassDict::MemberInfo> m_memberInfo;   // 0x40
    hkArrayBase<hkDataClassDict::MemberInfo> m_hiddenMemberInfo;   // 0x50
};
class hkDataObjectImpl : public hkDataRefCounted
{
public:
};
class hkDataObjectDict : public hkDataObjectImpl
{
public:
    struct MemberData;
    hkRefPtr<hkDataClassDict const > m_class;   // 0x10
    hkArrayBase<hkDataObjectDict::MemberData> m_memberData;   // 0x18
    unsigned int m_createdDuringPatching;   // 0x28
};
class hkDataArrayImpl : public hkDataRefCounted
{
public:
};
class hkDataClass
{
public:
    hkDataClass(hkDataClassImpl* impl) : m_impl(impl) {}
    hkBool32 isNull() const { return m_impl == 0; }
    const char* getName() const { return m_impl->getName(); }
    int getVersion() const { return m_impl->getVersion(); }
    hkDataClass getParent() const { return hkDataClass(m_impl->getParent()); }
    int getNumDeclaredMembers() const { return m_impl->getNumDeclaredMembers(); }
    void getAllDeclaredMemberInfo(hkArrayBase<hkDataClass_MemberInfo> & minfos) const;   // callee 0x141938550
    hkDataClassImpl* m_impl;   // 0x0
};
extern "C" char const * hkTypeManager_Type_getTypeName(const hkTypeManager::Type* self);   // hkTypeManager::Type::getTypeName (its decorated name ?getTypeName@Type@hkTypeManager@@QEBAPEBDXZ is not in the checker's symbol map, so the call binds by address)


hkDataClassImpl* hkDataWorldDict::copyClassFromWorld(const char* name, const hkDataWorld& worldFrom)
{
    hkDataClassImpl* copied = findClass(name);
    if (copied)
    {
        return copied;
    }
    hkDataClass c = worldFrom.findClass(name);
    hkDataClassCinfo cinfo;
    cinfo.name = c.getName();
    cinfo.version = c.getVersion();
    hkDataClass parent = c.getParent();
    if (parent.isNull())
    {
        cinfo.parent = 0;
    }
    else
    {
        cinfo.parent = parent.getName();
        copyClassFromWorld(parent.getName(), worldFrom);
        copied = findClass(cinfo.name);
        if (copied)
        {
            return copied;
        }
    }

    copied = newClass(cinfo);
    hkArray<hkDataClass_MemberInfo, hkContainerTempAllocator> members(c.getNumDeclaredMembers());
    c.getAllDeclaredMemberInfo(members);
    cinfo.members.reserve(members.getSize());
    hkDataClass classToAddMembers(copied);
    for (int i = 0; i < members.getSize(); ++i)
    {
        hkDataClass_MemberInfo& minfoFrom = members[i];

        hkTypeManager::Type* dstType = m_typeManager.copyType(minfoFrom.m_type);

        hkTypeManager::Type* terminalType = dstType->findTerminal();
        if (terminalType->isClass() && worldFrom.findClass(hkTypeManager_Type_getTypeName(dstType)))
        {
            copyClassFromWorld(hkTypeManager_Type_getTypeName(terminalType), worldFrom);
        }

        addClassMember(classToAddMembers, minfoFrom.m_name, dstType, 0);
    }
    return copied;
}
}   // namespace ns_hkDataWorldDict_copyClassFromWorld
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417cb3d0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkDataWorldDict_renameClassMember {
// src: PDB facts layouts + line map (PC_PDB_2019 0x1417cb3d0, hkDataWorldDict::renameClassMember, hkDataObjectDict.cpp:3488-3509); layout via Geiger-1 hklayout; renameMember bodies (hkDataObjectDict/StructArrayImplementation/hkDataClassDict) inlined as in the game; getTrackedObjects expanded one level (findTrackedObjectsByBase called, not defined)

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

namespace {
struct InternedString { InternedString() : m_cachedString(0) {} explicit InternedString(const char* s) : m_cachedString(s) {} bool operator==(const InternedString& o) const { return m_cachedString == o.m_cachedString; } const char* m_cachedString; };
}
extern "C" char * hkString_strDup_char(char const * src);
template<class T0, class T1> class hkStringMap;
template<class T0, class T1> class hkCachedHashMap;
template<class T0, class T1, class T2> class hkSerializeMultiMap;
template<class T0, class T1> class hkStorageStringMap;
struct StructArrayImplementation;
class hkDataArrayImpl;
class hkDataClass;
class hkDataClassDict;
class hkDataClassImpl;
class hkDataObjectDict;
class hkDataObjectImpl;
class hkDataRefCounted;
class hkDataWorld;
class hkDataWorldDict;
class hkFreeList;
struct hkStringMapOperations;
class hkTypeManager;
class hkDataWorld : public hkReferencedObject
{
public:
    // virtual list not emitted: slot 4 (+0x20) holds __atonexitinit, not a hkDataWorld member (folded code or pure virtual)
};
template<class T0, class T1, class T2> class hkSerializeMultiMap
{
public:
    struct Value { Value() : m_next(-1) {} T1 m_value; int m_next; };
    hkArray<Value,hkContainerHeapAllocator> m_valueChain;   // 0x0
    T2 m_indexMap;   // 0x10
    int m_freeChainStart;   // 0x20
};
template<class T0, class T1> class hkCachedHashMap
{
public:
    struct Elem;
    unsigned __int64 getWithDefault(unsigned __int64 key, unsigned __int64 def) const;   // callee 0x1417c8e30
    void insert(unsigned __int64 key, unsigned __int64 val);   // callee 0x1417c8ee0
    typename hkCachedHashMap::Elem* m_elem;   // 0x0
    int m_numElems;   // 0x8
    int m_hashMod;   // 0xc
    T0 m_ops;   // 0x10
};
struct hkStringMapOperations
{
};
template<class T0, class T1> class hkStringMap
{
public:
    T0 getWithDefault(const char* key, T0 def) const { return (T0)m_map.getWithDefault((unsigned __int64)key, (unsigned __int64)def); }
    hkCachedHashMap<hkStringMapOperations,T1> m_map;   // 0x0
};
class hkFreeList
{
public:
    struct Block;
    struct Element;
    // havok/source/common/base/memory/allocator/freelist/hkfreelist.h:44  (size 0x8)
    struct Element
    {
        hkFreeList::Element* m_next;   // 0x0
    };
    // havok/source/common/base/memory/allocator/freelist/hkfreelist.h:52  (size 0x20)
    struct Block
    {
        hkFreeList::Block* m_next;   // 0x0
        unsigned char* m_elementsAlloc;   // 0x8
        unsigned char* m_elements;   // 0x10
        unsigned __int64 m_numElements;   // 0x18
    };
    hkFreeList::Element* m_free;   // 0x0
    unsigned __int64 m_elementSize;   // 0x8
    hkFreeList::Block* m_lastIncrementalBlock;   // 0x10
    hkFreeList::Block* m_activeBlocks;   // 0x18
    hkFreeList::Block* m_freeBlocks;   // 0x20
    unsigned __int64 m_blockSize;   // 0x28
    unsigned __int64 m_align;   // 0x30
    unsigned __int64 m_numBlockElements;   // 0x38
    unsigned char* m_top;   // 0x40
    unsigned char* m_blockEnd;   // 0x48
    hkMemoryAllocator* m_elementAllocator;   // 0x50
    hkMemoryAllocator* m_blockAllocator;   // 0x58
    unsigned __int64 m_totalNumElements;   // 0x60
    unsigned __int64 m_numFreeElements;   // 0x68
};
template<class T0, class T1> class hkStorageStringMap : public hkStringMap<T0,T1>
{
public:
};
class hkTypeManager : public hkReferencedObject
{
public:
    struct Type;
    enum SubType {};   // enumerators are not in the PDB facts
    // havok/source/common/serialize/typemanager/hktypemanager.h:125  (size 0x18)
    struct Type
    {
        hkTypeManager::SubType m_subType;   // 0x0
        hkTypeManager::Type* m_parent;   // 0x8
        __declspec(align(8)) unsigned char m_extra[0x8];   // 0x10: unnamed type in the PDB (no record); its bytes up to the next field
    };
    // virtual functions in vftable order (the overrides and new slots of this class)
    virtual ~hkTypeManager();   // slot 0 (+0x0)
    hkTypeManager::Type* m_homogenousClass;   // 0x10
    hkTypeManager::Type* m_builtInTypes[10];   // 0x18
    hkStorageStringMap<hkTypeManager::Type *,hkContainerHeapAllocator> m_classMap;   // 0x68
    hkPointerMultiMap<unsigned int,hkTypeManager::Type *> m_typeMultiMap;   // 0x80
    hkFreeList m_typeFreeList;   // 0x90
};
class hkDataWorldDict : public hkDataWorld
{
public:
    class ObjectTracker;
    // Havok/common/serialize/data/dict/hkdataobjectdict.cpp:238  (size 0xb8)
    class ObjectTracker
    {
    public:
        void findTrackedObjectsByBase(char const * className, unsigned int baseClass, unsigned int addStructs, hkArray<hkDataObjectImpl *,hkContainerTempAllocator> & objectsOut) const;   // callee 0x1417d39b0
        void getTrackedStructArrays(hkDataClassDict * c, unsigned int baseClass, hkArray<hkDataArrayImpl *,hkContainerTempAllocator> & arraysOut);   // callee 0x1417d4a20
        hkDataClassDict* findTrackedClass(const char* name) const { if (name == 0) { return 0; } return m_classes.getWithDefault(name, 0); }
        InternedString intern(const char* sin)
        {
            if (sin != 0)
            {
                char* s = m_interns.getWithDefault(sin, 0);
                if (s == 0)
                {
                    s = hkString_strDup_char(sin);
                    m_interns.m_map.insert((unsigned __int64)s, (unsigned __int64)s);
                }
                return InternedString(s);
            }
            else
            {
                return InternedString();
            }
        }
        hkMemoryAllocator* m_allocator;   // 0x0
        hkStringMap<hkDataClassDict *,hkContainerHeapAllocator> m_classes;   // 0x8
        hkSerializeMultiMap<hkDataClassDict *,hkDataClassDict *,hkPointerMap<hkDataClassDict *,int,hkContainerHeapAllocator> > m_derivedFromParent;   // 0x20
        hkDataObjectDict* m_topLevelObject;   // 0x48
        hkSerializeMultiMap<hkDataClassDict *,hkDataObjectDict *,hkPointerMap<hkDataClassDict *,int,hkContainerHeapAllocator> > m_objectsFromClass;   // 0x50
        hkStringMap<char *,hkContainerHeapAllocator> m_interns;   // 0x78
        __declspec(align(8)) unsigned char m_internedClassNames[0x18];   // 0x90: unnamed type in the PDB (no record); its bytes up to the next field
        hkPointerMap<hkDataClassDict *,hkPointerMap<hkDataArrayImpl *,int,hkContainerHeapAllocator> *,hkContainerHeapAllocator> m_arraysFromClass;   // 0xa8
    };
    // virtual list not emitted: base hkDataWorld: slot 4 (+0x20) holds __atonexitinit, not a hkDataWorld member (folded code or pure virtual)
    virtual void renameClassMember(hkDataClass & klass, char const * oldName, char const * newName);   // the target
    hkDataWorldDict::ObjectTracker* m_tracker;   // 0x10
    hkMemoryAllocator* m_allocator;   // 0x18
    hkTypeManager m_typeManager;   // 0x20
};
class hkDataRefCounted
{
public:
    // virtual functions in vftable order (the overrides and new slots of this class)
    virtual ~hkDataRefCounted();   // slot 0 (+0x0)
    unsigned int m_memSizeAndExternalCount;   // 0x8
    int m_count;   // 0xc
};
class hkDataClassImpl : public hkDataRefCounted
{
public:
    virtual void v1();
    virtual const char* getName() const;
    // virtual list not emitted: slot 1 (+0x8) holds __atonexitinit, not a hkDataClassImpl member (folded code or pure virtual)
};
class hkDataClassDict : public hkDataClassImpl
{
public:
    struct Enum;
    struct MemberInfo;
    // Havok/common/serialize/data/dict/hkdataobjectdict.cpp:334  (size 0x18)
    struct Enum
    {
        struct Item;
        __declspec(align(8)) unsigned char m_name[0x8];   // 0x0: unnamed type in the PDB (no record); its bytes up to the next field
        hkArrayBase<hkDataClassDict::Enum::Item> m_items;   // 0x8
    };
    // Havok/common/serialize/data/dict/hkdataobjectdict.cpp:300  (size 0x20)
    struct MemberInfo
    {
        InternedString m_name;   // 0x0
        unsigned __int64 m_default;   // 0x8
        hkTypeManager::Type* m_type;   // 0x10
        const void* m_valuePtr;   // 0x18
    };
    // virtual list not emitted: base hkDataClassImpl: slot 1 (+0x8) holds __atonexitinit, not a hkDataClassImpl member (folded code or pure virtual)
    hkResult removeMember(InternedString name);   // callee 0x1417d60a0
    void renameMember(InternedString oldName, InternedString newName)
    {
        int idx = _findDeclaredMemberByName(oldName, m_memberInfo);
        m_memberInfo[idx].m_name = newName;
    }
    static int _findDeclaredMemberByName(InternedString name, hkArrayBase<MemberInfo>& info)
    {
        for (int i = info.getSize() - 1; i >= 0; --i)
        {
            if (info[i].m_name == name)
            {
                return i;
            }
        }
        return -1;
    }
    hkDataWorldDict* m_world;   // 0x10
    __declspec(align(8)) unsigned char m_name[0x8];   // 0x18: unnamed type in the PDB (no record); its bytes up to the next field
    int m_version;   // 0x20
    hkRefPtr<hkDataClassDict> m_parent;   // 0x28
    hkArrayBase<hkDataClassDict::Enum *> m_enums;   // 0x30
    hkArrayBase<hkDataClassDict::MemberInfo> m_memberInfo;   // 0x40
    hkArrayBase<hkDataClassDict::MemberInfo> m_hiddenMemberInfo;   // 0x50
};
class hkDataObjectImpl : public hkDataRefCounted
{
public:
    // virtual list not emitted: slot 1 (+0x8) holds __atonexitinit, not a hkDataObjectImpl member (folded code or pure virtual)
};
class hkDataObjectDict : public hkDataObjectImpl
{
public:
    struct MemberData;
    // Havok/common/serialize/data/dict/hkdataobjectdict.cpp:743  (size 0x10)
    struct MemberData
    {
        InternedString m_memberName;   // 0x0
        unsigned __int64 m_value;   // 0x8
    };
    // virtual list not emitted: base hkDataObjectImpl: slot 1 (+0x8) holds __atonexitinit, not a hkDataObjectImpl member (folded code or pure virtual)
    void removeMember(InternedString name, bool destroyStructs);   // callee 0x1417d61a0
    void renameMember(InternedString oldname, InternedString newname)
    {
        for (int i = 0; i < m_memberData.getSize(); ++i)
        {
            if (m_memberData[i].m_memberName == oldname)
            {
                m_memberData[i].m_memberName = newname;
                return;
            }
        }
    }
    hkRefPtr<hkDataClassDict const > m_class;   // 0x10
    hkArrayBase<hkDataObjectDict::MemberData> m_memberData;   // 0x18
    unsigned int m_createdDuringPatching;   // 0x28
};
class hkDataArrayImpl : public hkDataRefCounted
{
public:
    // virtual list not emitted: slot 1 (+0x8) holds __atonexitinit, not a hkDataArrayImpl member (folded code or pure virtual)
};
class hkDataClass
{
public:
    const char* getName() const { return m_impl->getName(); }
    hkDataClassImpl* getImplementation() const { return m_impl; }
    hkDataClassImpl* m_impl;   // 0x0
};
struct StructArrayImplementation : public hkDataArrayImpl
{
    struct MemberData;
    // Havok/common/serialize/data/dict/hkdataobjectdict.cpp:2192  (size 0x10)
    struct MemberData
    {
        InternedString m_memberName;   // 0x0
        hkDataArrayImpl* m_values;   // 0x8
    };
    // virtual list not emitted: base hkDataArrayImpl: slot 1 (+0x8) holds __atonexitinit, not a hkDataArrayImpl member (folded code or pure virtual)
    void removeMember(InternedString s);   // callee 0x1417d6000
    void renameMember(InternedString oldName, InternedString newName)
    {
        for (int i = 0; i < m_memberData.getSize(); ++i)
        {
            MemberData& md = m_memberData[i];
            if (md.m_memberName == oldName)
            {
                md.m_memberName = newName;
                break;
            }
        }
    }
    hkArrayBase<StructArrayImplementation::MemberData> m_memberData;   // 0x10
    hkRefPtr<hkDataClassDict const > m_class;   // 0x20
    hkTypeManager::Type* m_type;   // 0x28
    int m_size;   // 0x30
    hkDataWorldDict* m_world;   // 0x38
};
extern "C" char * hkString_strDup_char(char const * src);   // hkString::strDup (its decorated name ?strDup@hkString@@YAPEADPEBD@Z is not in the checker's symbol map, so the call binds by address)
extern "C" int hkSerializeMultiMap_getFirstIndex_hkDataObjectDict_2(const hkSerializeMultiMap<hkDataClassDict * ,hkDataObjectDict * ,hkPointerMap<hkDataClassDict * ,int,hkContainerHeapAllocator> >* self, hkDataClassDict * k);
extern "C" int hkSerializeMultiMap_getFirstIndex_hkDataObjectDict(const hkSerializeMultiMap<hkDataClassDict * ,hkDataClassDict * ,hkPointerMap<hkDataClassDict * ,int,hkContainerHeapAllocator> >* self, hkDataClassDict * k);


void hkDataWorldDict::renameClassMember(hkDataClass& klass, const char* oldName, const char* newName)
{
    hkArray<char> sibpad0; hkArray<char> sibpad1;
    hkDataClassDict* c = static_cast<hkDataClassDict*>(klass.getImplementation());
    InternedString internedOldName = m_tracker->intern(oldName);
    InternedString internedNewName = m_tracker->intern(newName);
    hkArray<hkDataObjectImpl*, hkContainerTempAllocator> objs;
    // getTrackedObjects(klass.getName(), true, false, objs) with findTrackedObjectsByBase expanded one level
    const char* className = klass.getName();
    ObjectTracker* t = m_tracker;
    objs.clear();
    hkDataClassDict* k = t->findTrackedClass(className);
    if (k)
    {
        for (int i = hkSerializeMultiMap_getFirstIndex_hkDataObjectDict_2(&t->m_objectsFromClass, k); i != -1; i = t->m_objectsFromClass.m_valueChain[i].m_next)
        {
            objs.pushBack(t->m_objectsFromClass.m_valueChain[i].m_value);
        }
        for (int i = hkSerializeMultiMap_getFirstIndex_hkDataObjectDict(&t->m_derivedFromParent, k); i != -1; i = t->m_derivedFromParent.m_valueChain[i].m_next)
        {
            t->findTrackedObjectsByBase(t->m_derivedFromParent.m_valueChain[i].m_value->getName(), 1, 0, objs);
        }
    }
    for (int index = 0; index < objs.getSize(); ++index)
    {
        static_cast<hkDataObjectDict*>(objs[index])->renameMember(internedOldName, internedNewName);
    }
    hkArray<hkDataArrayImpl*, hkContainerTempAllocator> arrays;
    m_tracker->getTrackedStructArrays(c, true, arrays);
    for (int i = 0; i < arrays.getSize(); ++i)
    {
        static_cast<StructArrayImplementation*>(arrays[i])->renameMember(internedOldName, internedNewName);
    }
    c->renameMember(internedOldName, internedNewName);
}
}   // namespace ns_hkDataWorldDict_renameClassMember
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417cb750
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkDataWorldDict_removeClassMember {
// src: PDB facts layouts + line map (PC_PDB_2019 0x1417cb750, hkDataWorldDict::removeClassMember, hkDataObjectDict.cpp:3525-3544); layout via Geiger-1 hklayout; getTrackedObjects(klass.getName(), true, false, objs) hand-expanded one level (findTrackedObjectsByBase is an out-of-line game function, called not defined); InternedString in an anonymous namespace as in the game's mangled callee names

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

namespace {
struct InternedString { InternedString() : m_cachedString(0) {} explicit InternedString(const char* s) : m_cachedString(s) {} const char* m_cachedString; };
}
extern "C" char * hkString_strDup_char(char const * src);
template<class T0, class T1> class hkStringMap;
template<class T0, class T1> class hkCachedHashMap;
template<class T0, class T1, class T2> class hkSerializeMultiMap;
template<class T0, class T1> class hkStorageStringMap;
struct StructArrayImplementation;
class hkDataArrayImpl;
class hkDataClass;
class hkDataClassDict;
class hkDataClassImpl;
class hkDataObjectDict;
class hkDataObjectImpl;
class hkDataRefCounted;
class hkDataWorld;
class hkDataWorldDict;
class hkFreeList;
struct hkStringMapOperations;
class hkTypeManager;
class hkDataWorld : public hkReferencedObject
{
public:
    // virtual list not emitted: slot 4 (+0x20) holds __atonexitinit, not a hkDataWorld member (folded code or pure virtual)
};
template<class T0, class T1, class T2> class hkSerializeMultiMap
{
public:
    struct Value { Value() : m_next(-1) {} T1 m_value; int m_next; };
    hkArray<Value,hkContainerHeapAllocator> m_valueChain;   // 0x0
    T2 m_indexMap;   // 0x10
    int m_freeChainStart;   // 0x20
};
template<class T0, class T1> class hkCachedHashMap
{
public:
    struct Elem;
    unsigned __int64 getWithDefault(unsigned __int64 key, unsigned __int64 def) const;   // callee 0x1417c8e30
    void insert(unsigned __int64 key, unsigned __int64 val);   // callee 0x1417c8ee0
    typename hkCachedHashMap::Elem* m_elem;   // 0x0
    int m_numElems;   // 0x8
    int m_hashMod;   // 0xc
    T0 m_ops;   // 0x10
};
struct hkStringMapOperations
{
};
template<class T0, class T1> class hkStringMap
{
public:
    T0 getWithDefault(const char* key, T0 def) const { return (T0)m_map.getWithDefault((unsigned __int64)key, (unsigned __int64)def); }
    hkCachedHashMap<hkStringMapOperations,T1> m_map;   // 0x0
};
class hkFreeList
{
public:
    struct Block;
    struct Element;
    // havok/source/common/base/memory/allocator/freelist/hkfreelist.h:44  (size 0x8)
    struct Element
    {
        hkFreeList::Element* m_next;   // 0x0
    };
    // havok/source/common/base/memory/allocator/freelist/hkfreelist.h:52  (size 0x20)
    struct Block
    {
        hkFreeList::Block* m_next;   // 0x0
        unsigned char* m_elementsAlloc;   // 0x8
        unsigned char* m_elements;   // 0x10
        unsigned __int64 m_numElements;   // 0x18
    };
    hkFreeList::Element* m_free;   // 0x0
    unsigned __int64 m_elementSize;   // 0x8
    hkFreeList::Block* m_lastIncrementalBlock;   // 0x10
    hkFreeList::Block* m_activeBlocks;   // 0x18
    hkFreeList::Block* m_freeBlocks;   // 0x20
    unsigned __int64 m_blockSize;   // 0x28
    unsigned __int64 m_align;   // 0x30
    unsigned __int64 m_numBlockElements;   // 0x38
    unsigned char* m_top;   // 0x40
    unsigned char* m_blockEnd;   // 0x48
    hkMemoryAllocator* m_elementAllocator;   // 0x50
    hkMemoryAllocator* m_blockAllocator;   // 0x58
    unsigned __int64 m_totalNumElements;   // 0x60
    unsigned __int64 m_numFreeElements;   // 0x68
};
template<class T0, class T1> class hkStorageStringMap : public hkStringMap<T0,T1>
{
public:
};
class hkTypeManager : public hkReferencedObject
{
public:
    struct Type;
    enum SubType {};   // enumerators are not in the PDB facts
    // havok/source/common/serialize/typemanager/hktypemanager.h:125  (size 0x18)
    struct Type
    {
        hkTypeManager::SubType m_subType;   // 0x0
        hkTypeManager::Type* m_parent;   // 0x8
        __declspec(align(8)) unsigned char m_extra[0x8];   // 0x10: unnamed type in the PDB (no record); its bytes up to the next field
    };
    // virtual functions in vftable order (the overrides and new slots of this class)
    virtual ~hkTypeManager();   // slot 0 (+0x0)
    hkTypeManager::Type* m_homogenousClass;   // 0x10
    hkTypeManager::Type* m_builtInTypes[10];   // 0x18
    hkStorageStringMap<hkTypeManager::Type *,hkContainerHeapAllocator> m_classMap;   // 0x68
    hkPointerMultiMap<unsigned int,hkTypeManager::Type *> m_typeMultiMap;   // 0x80
    hkFreeList m_typeFreeList;   // 0x90
};
class hkDataWorldDict : public hkDataWorld
{
public:
    class ObjectTracker;
    // Havok/common/serialize/data/dict/hkdataobjectdict.cpp:238  (size 0xb8)
    class ObjectTracker
    {
    public:
        void findTrackedObjectsByBase(char const * className, unsigned int baseClass, unsigned int addStructs, hkArray<hkDataObjectImpl *,hkContainerTempAllocator> & objectsOut) const;   // callee 0x1417d39b0
        void getTrackedStructArrays(hkDataClassDict * c, unsigned int baseClass, hkArray<hkDataArrayImpl *,hkContainerTempAllocator> & arraysOut);   // callee 0x1417d4a20
        hkDataClassDict* findTrackedClass(const char* name) const { if (name == 0) { return 0; } return m_classes.getWithDefault(name, 0); }
        InternedString intern(const char* sin)
        {
            if (sin != 0)
            {
                char* s = m_interns.getWithDefault(sin, 0);
                if (s == 0)
                {
                    s = hkString_strDup_char(sin);
                    m_interns.m_map.insert((unsigned __int64)s, (unsigned __int64)s);
                }
                return InternedString(s);
            }
            else
            {
                return InternedString();
            }
        }
        hkMemoryAllocator* m_allocator;   // 0x0
        hkStringMap<hkDataClassDict *,hkContainerHeapAllocator> m_classes;   // 0x8
        hkSerializeMultiMap<hkDataClassDict *,hkDataClassDict *,hkPointerMap<hkDataClassDict *,int,hkContainerHeapAllocator> > m_derivedFromParent;   // 0x20
        hkDataObjectDict* m_topLevelObject;   // 0x48
        hkSerializeMultiMap<hkDataClassDict *,hkDataObjectDict *,hkPointerMap<hkDataClassDict *,int,hkContainerHeapAllocator> > m_objectsFromClass;   // 0x50
        hkStringMap<char *,hkContainerHeapAllocator> m_interns;   // 0x78
        __declspec(align(8)) unsigned char m_internedClassNames[0x18];   // 0x90: unnamed type in the PDB (no record); its bytes up to the next field
        hkPointerMap<hkDataClassDict *,hkPointerMap<hkDataArrayImpl *,int,hkContainerHeapAllocator> *,hkContainerHeapAllocator> m_arraysFromClass;   // 0xa8
    };
    // virtual list not emitted: base hkDataWorld: slot 4 (+0x20) holds __atonexitinit, not a hkDataWorld member (folded code or pure virtual)
    virtual void removeClassMember(hkDataClass & klass, char const * name);   // the target
    hkDataWorldDict::ObjectTracker* m_tracker;   // 0x10
    hkMemoryAllocator* m_allocator;   // 0x18
    hkTypeManager m_typeManager;   // 0x20
};
class hkDataRefCounted
{
public:
    // virtual functions in vftable order (the overrides and new slots of this class)
    virtual ~hkDataRefCounted();   // slot 0 (+0x0)
    unsigned int m_memSizeAndExternalCount;   // 0x8
    int m_count;   // 0xc
};
class hkDataClassImpl : public hkDataRefCounted
{
public:
    virtual void v1();
    virtual const char* getName() const;
    // virtual list not emitted: slot 1 (+0x8) holds __atonexitinit, not a hkDataClassImpl member (folded code or pure virtual)
};
class hkDataClassDict : public hkDataClassImpl
{
public:
    struct Enum;
    struct MemberInfo;
    // Havok/common/serialize/data/dict/hkdataobjectdict.cpp:334  (size 0x18)
    struct Enum
    {
        struct Item;
        __declspec(align(8)) unsigned char m_name[0x8];   // 0x0: unnamed type in the PDB (no record); its bytes up to the next field
        hkArrayBase<hkDataClassDict::Enum::Item> m_items;   // 0x8
    };
    // Havok/common/serialize/data/dict/hkdataobjectdict.cpp:300  (size 0x20)
    struct MemberInfo
    {
        __declspec(align(8)) unsigned char m_name[0x8];   // 0x0: unnamed type in the PDB (no record); its bytes up to the next field
        __declspec(align(8)) unsigned char m_default[0x8];   // 0x8: unnamed type in the PDB (no record); its bytes up to the next field
        hkTypeManager::Type* m_type;   // 0x10
        const void* m_valuePtr;   // 0x18
    };
    // virtual list not emitted: base hkDataClassImpl: slot 1 (+0x8) holds __atonexitinit, not a hkDataClassImpl member (folded code or pure virtual)
    hkResult removeMember(InternedString name);   // callee 0x1417d60a0
    hkDataWorldDict* m_world;   // 0x10
    __declspec(align(8)) unsigned char m_name[0x8];   // 0x18: unnamed type in the PDB (no record); its bytes up to the next field
    int m_version;   // 0x20
    hkRefPtr<hkDataClassDict> m_parent;   // 0x28
    hkArrayBase<hkDataClassDict::Enum *> m_enums;   // 0x30
    hkArrayBase<hkDataClassDict::MemberInfo> m_memberInfo;   // 0x40
    hkArrayBase<hkDataClassDict::MemberInfo> m_hiddenMemberInfo;   // 0x50
};
class hkDataObjectImpl : public hkDataRefCounted
{
public:
    // virtual list not emitted: slot 1 (+0x8) holds __atonexitinit, not a hkDataObjectImpl member (folded code or pure virtual)
};
class hkDataObjectDict : public hkDataObjectImpl
{
public:
    struct MemberData;
    // Havok/common/serialize/data/dict/hkdataobjectdict.cpp:743  (size 0x10)
    struct MemberData
    {
        __declspec(align(8)) unsigned char m_memberName[0x8];   // 0x0: unnamed type in the PDB (no record); its bytes up to the next field
        __declspec(align(8)) unsigned char m_value[0x8];   // 0x8: unnamed type in the PDB (no record); its bytes up to the next field
    };
    // virtual list not emitted: base hkDataObjectImpl: slot 1 (+0x8) holds __atonexitinit, not a hkDataObjectImpl member (folded code or pure virtual)
    void removeMember(InternedString name, bool destroyStructs);   // callee 0x1417d61a0
    hkRefPtr<hkDataClassDict const > m_class;   // 0x10
    hkArrayBase<hkDataObjectDict::MemberData> m_memberData;   // 0x18
    unsigned int m_createdDuringPatching;   // 0x28
};
class hkDataArrayImpl : public hkDataRefCounted
{
public:
    // virtual list not emitted: slot 1 (+0x8) holds __atonexitinit, not a hkDataArrayImpl member (folded code or pure virtual)
};
class hkDataClass
{
public:
    const char* getName() const { return m_impl->getName(); }
    hkDataClassImpl* getImplementation() const { return m_impl; }
    hkDataClassImpl* m_impl;   // 0x0
};
struct StructArrayImplementation : public hkDataArrayImpl
{
    struct MemberData;
    // Havok/common/serialize/data/dict/hkdataobjectdict.cpp:2192  (size 0x10)
    struct MemberData
    {
        __declspec(align(8)) unsigned char m_memberName[0x8];   // 0x0: unnamed type in the PDB (no record); its bytes up to the next field
        hkDataArrayImpl* m_values;   // 0x8
    };
    // virtual list not emitted: base hkDataArrayImpl: slot 1 (+0x8) holds __atonexitinit, not a hkDataArrayImpl member (folded code or pure virtual)
    void removeMember(InternedString s);   // callee 0x1417d6000
    hkArrayBase<StructArrayImplementation::MemberData> m_memberData;   // 0x10
    hkRefPtr<hkDataClassDict const > m_class;   // 0x20
    hkTypeManager::Type* m_type;   // 0x28
    int m_size;   // 0x30
    hkDataWorldDict* m_world;   // 0x38
};
extern "C" char * hkString_strDup_char(char const * src);   // hkString::strDup (its decorated name ?strDup@hkString@@YAPEADPEBD@Z is not in the checker's symbol map, so the call binds by address)
extern "C" int hkSerializeMultiMap_getFirstIndex_hkDataObjectDict_2(const hkSerializeMultiMap<hkDataClassDict * ,hkDataObjectDict * ,hkPointerMap<hkDataClassDict * ,int,hkContainerHeapAllocator> >* self, hkDataClassDict * k);
extern "C" int hkSerializeMultiMap_getFirstIndex_hkDataObjectDict(const hkSerializeMultiMap<hkDataClassDict * ,hkDataClassDict * ,hkPointerMap<hkDataClassDict * ,int,hkContainerHeapAllocator> >* self, hkDataClassDict * k);


void hkDataWorldDict::removeClassMember(hkDataClass& klass, const char* name)
{
    hkDataClassDict* c = static_cast<hkDataClassDict*>(klass.getImplementation());
    InternedString internedName = m_tracker->intern(name);
    hkArray<hkDataObjectImpl*, hkContainerTempAllocator> objs;
    // getTrackedObjects(klass.getName(), true, false, objs) with findTrackedObjectsByBase expanded one level
    const char* className = klass.getName();
    ObjectTracker* t = m_tracker;
    objs.clear();
    hkDataClassDict* k = t->findTrackedClass(className);
    if (k)
    {
        for (int i = hkSerializeMultiMap_getFirstIndex_hkDataObjectDict_2(&t->m_objectsFromClass, k); i != -1; i = t->m_objectsFromClass.m_valueChain[i].m_next)
        {
            objs.pushBack(t->m_objectsFromClass.m_valueChain[i].m_value);
        }
        for (int i = hkSerializeMultiMap_getFirstIndex_hkDataObjectDict(&t->m_derivedFromParent, k); i != -1; i = t->m_derivedFromParent.m_valueChain[i].m_next)
        {
            t->findTrackedObjectsByBase(t->m_derivedFromParent.m_valueChain[i].m_value->getName(), 1, 0, objs);
        }
    }
    for (int index = 0; index < objs.getSize(); ++index)
    {
        static_cast<hkDataObjectDict*>(objs[index])->removeMember(internedName, false);
    }
    hkArray<hkDataArrayImpl*, hkContainerTempAllocator> arrays;
    m_tracker->getTrackedStructArrays(c, true, arrays);
    for (int i = 0; i < arrays.getSize(); ++i)
    {
        static_cast<StructArrayImplementation*>(arrays[i])->removeMember(internedName);
    }
    c->removeMember(internedName);
}
}   // namespace ns_hkDataWorldDict_removeClassMember
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
