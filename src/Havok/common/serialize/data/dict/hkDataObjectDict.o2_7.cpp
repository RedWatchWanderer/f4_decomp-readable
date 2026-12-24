// Functions of Havok/common/serialize/data/dict/hkDataObjectDict in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417d2be0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkDataObjectDict_assign_hkDataObject_MemberHandle_float_int {
// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 0x1417d2be0, hkDataObjectDict::assign(handle, const float*, nreal), hkDataObjectDict.cpp:1204-1227); layout via Geiger-1 hklayout, trimmed to the types used.
// hkRealArrayImplementation_getReals_hkDataObjectDict is hkRealArrayImplementation_getReals (13 bytes), ported from its listing: the game compiles it as a static helper in this unit.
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

hkDataArrayImpl* hkDataArrayDict_create_hkDataObjectDict(hkDataWorldDict* world, hkTypeManager::Type* t, int size);   // hkDataArrayDict_create (0x1417cbb50)
int hkTypeManager_Type_getTupleSize(hkTypeManager::Type* t);   // hkTypeManager::Type::getTupleSize (0x141935b60)
void hkString_memCpy(void* dst, const void* src, int nbytes);   // the game's folded memcpy body (0x1416550a0)

// the trailing ... only keeps the compiler from inlining this one-use helper (the game calls it out of line)
static float* hkRealArrayImplementation_getReals_hkDataObjectDict(hkDataArrayImpl* arrayIn, int numReals, ...)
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
            u = hkDataArrayDict_create_hkDataObjectDict(m_class->m_world, type->getParent(), 0);
            u->setSize(hkTypeManager_Type_getTupleSize(type));
            u->addReference();
        }

        float* dst = hkRealArrayImplementation_getReals_hkDataObjectDict(u, nreal);
        hkString_memCpy(dst, r, sizeof(float) * nreal);
    }
}


}   // namespace ns_hkDataObjectDict_assign_hkDataObject_MemberHandle_float_int
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417d54c0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkDataClassDict_isSuperClass {
// src: PDB facts layouts (hkDataObjectDict.cpp:462-474, PDB lines); shape follows the 2014 SDK-era design (InternedString value type, tracker intern)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

struct hkStringMapOperations { };
template<class T0, class T1> class hkCachedHashMap
{
public:
    unsigned __int64 getWithDefault(unsigned __int64 key, unsigned __int64 def) const;
    void insert(unsigned __int64 key, unsigned __int64 val);
    void* m_elem; int m_numElems; int m_hashMod; T0 m_ops;
};
extern "C" char* hkString_strDup_char(char const* src);   // hkString::strDup

struct InternedString
{
    InternedString() : m_cachedString(0) {}
    explicit InternedString(const char* s) : m_cachedString(s) {}
    const char* getString() const { return m_cachedString; }
    const char* m_cachedString;
};

class hkDataRefCounted { public: virtual ~hkDataRefCounted(); unsigned int m_memSizeAndExternalCount; int m_count; };
class hkDataClassImpl : public hkDataRefCounted
{
public:
    virtual void v1();
    virtual const char* getName() const;
    virtual void v3();
    virtual hkDataClassImpl* getSuperClass() const;
};
struct ObjectTracker
{
    char pad[0x78]; hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_interns;
    InternedString intern(const char* sin)
    {
        if (sin != 0)
        {
            char* s = (char*)m_interns.getWithDefault((unsigned __int64)sin, 0);
            if (s == 0)
            {
                s = hkString_strDup_char(sin);
                m_interns.insert((unsigned __int64)s, (unsigned __int64)s);
            }
            return InternedString(s);
        }
        else
        {
            return InternedString();
        }
    }
};
class hkDataWorldDict { public: virtual ~hkDataWorldDict(); virtual void a(); char pad[8]; ObjectTracker* m_tracker; };
struct InternedStringRefCountedX { char pad[0x10]; const char* m_str; const char* getString() const { return m_str; } };
class hkDataClassDict : public hkDataClassImpl
{
public:
    hkDataWorldDict* m_world;               // 0x10
    InternedStringRefCountedX* m_name;      // 0x18
    InternedString intern(const char* in) const { return m_world->m_tracker->intern(in); }
    virtual hkBool isSuperClass(const hkDataClassImpl* k) const;
};

hkBool hkDataClassDict::isSuperClass(const hkDataClassImpl* k) const
{
    const hkDataClassImpl* c = k;
    while (c)
    {
        InternedString internedClassName = intern(c->getName());
        if (internedClassName.getString() == m_name->getString())
        {
            return true;
        }
        c = c->getSuperClass();
    }
    return false;
}
}   // namespace ns_hkDataClassDict_isSuperClass
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417d61a0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkDataObjectDict_removeMember {
// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 0x1417d61a0, hkDataObjectDict::removeMember(name, destroyStructs), hkDataObjectDict.cpp:820-830); hkArrayBase::removeAt is the kit prelude port of SDK Common/Base/Container/Array/hkArray.inl:195-205 (HK_FORCE_INLINE)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkTypeManager
{
public:
    struct Type
    {
        int m_subType;   // 0x0
        hkTypeManager::Type* m_parent;   // 0x8
        __declspec(align(8)) unsigned char m_extra[0x8];   // 0x10
    };
};

namespace
{
    struct InternedString
    {
        const void* m_handle;
        bool operator==(const InternedString& o) const { return m_handle == o.m_handle; }
    };
    // The callee's mangled name (?clearArray@Union@...@SAXPEAUType@hkTypeManager@@PEAT12@HI@Z) records Union as a union (T), not a struct.
    union Union
    {
        void* m_object;
        static void clearArray(hkTypeManager::Type* type, Union* u, int n, unsigned int destroyStructs);
    };
}

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();   // vptr at 0x0
    mutable unsigned int m_memSizeAndExternalCount;   // 0x8
    mutable int m_count;   // 0xc
};

class hkDataClassDict : public hkDataRefCounted
{
public:
    struct MemberInfo
    {
        InternedString m_name;   // 0x0
        __declspec(align(8)) unsigned char m_default[0x8];   // 0x8
        hkTypeManager::Type* m_type;   // 0x10
        const void* m_valuePtr;   // 0x18
    };

    const MemberInfo* findMember(InternedString name) const
    {
        for (const hkDataClassDict* c = this; c; c = c->m_parent)
        {
            for (int i = 0; i < c->m_memberInfo.getSize(); i++)
            {
                if (c->m_memberInfo[i].m_name == name)
                {
                    return &c->m_memberInfo[i];
                }
            }
        }
        return 0;
    }

    void* m_world;   // 0x10
    InternedString m_name;   // 0x18
    int m_version;   // 0x20
    const hkDataClassDict* m_parent;   // 0x28
    hkArrayBase<void*> m_enums;   // 0x30
    hkArrayBase<hkDataClassDict::MemberInfo> m_memberInfo;   // 0x40
};

class hkDataObjectDict : public hkDataRefCounted
{
public:
    struct MemberData
    {
        InternedString m_memberName;   // 0x0
        Union m_value;   // 0x8
    };
    void removeMember(InternedString name, bool destroyStructs);
    const hkDataClassDict* m_class;   // 0x10
    hkArrayBase<hkDataObjectDict::MemberData> m_memberData;   // 0x18
};

void hkDataObjectDict::removeMember(InternedString name, bool destroyStructs)
{
    for (int i = 0; i < m_memberData.getSize(); i++)
    {
        if (m_memberData[i].m_memberName == name)
        {
            const hkDataClassDict::MemberInfo* info = m_class->findMember(m_memberData[i].m_memberName);
            if (info)
            {
                Union::clearArray(info->m_type, &m_memberData[i].m_value, 1, destroyStructs);
            }
            m_memberData.removeAt(i);
            return;
        }
    }
}
}   // namespace ns_hkDataObjectDict_removeMember
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
