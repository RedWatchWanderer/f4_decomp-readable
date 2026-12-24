// Functions of bsscript/BSScriptObjectTypeInfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <atomic>
#include <stdint.h>
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include <string.h>
#include "MemoryManager.h"
#include <new>
#include <utility>
#include <stddef.h>
#include "BSScrapArray.h"
#include <stdlib.h>

// @f4 0x1426f3140
namespace ns_BSScript_ObjectTypeInfo_dtor {
struct Object;
class Type1_18;

class BSFixedString
{
public:
	~BSFixedString();

	void* data;
};

struct Member28_Object
{
	char data[0x10];
};

struct Member38_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	BSFixedString k10;
	Type1_18* p18;
	BSFixedString k20;
	Member28_Object k28;
	Member38_Object k38;
};

class Type1_18
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

extern void* BSScript_ObjectTypeInfo_vftable[];
void BSScript_ObjectTypeInfo_Clear(Object*, unsigned int);
void BSTArray_Clear_TESScriptFunctions_Console_4(void*, unsigned char);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);
void BSScript_IComplexType_dtor(Object*);

void BSScript_ObjectTypeInfo_dtor(Object* apThis)
{
	apThis->pVtable = BSScript_ObjectTypeInfo_vftable;
	BSScript_ObjectTypeInfo_Clear(apThis, 0);
	BSTArray_Clear_TESScriptFunctions_Console_4(&apThis->k28, 1);
	BSTArrayBase_dtor(&apThis->k38);
	BSTArrayHeapAllocator_dtor(&apThis->k28);
	apThis->k20.~BSFixedString();
	Type1_18* v0 = apThis->p18;
	if (v0)
	{
	if (!_InterlockedDecrement(&v0->u8))
	{
	v0->V0(1);
	}
	}
	apThis->k10.~BSFixedString();
	BSScript_IComplexType_dtor(apThis);
}
}   // namespace ns_BSScript_ObjectTypeInfo_dtor

// @f4 0x1426f31c0
namespace ns_BSScript_ObjectTypeInfo_GetRawType {
namespace BSScript {
class ObjectTypeInfo;
class TypeInfo {
public:
    enum class RawType : uint32_t { kObject = 1, kStruct = 7 };
};

// src: RTTI and the modding community script type interface.
TypeInfo::RawType GetRawType(const ObjectTypeInfo*)
{
    return TypeInfo::RawType::kObject;
}
}
}   // namespace ns_BSScript_ObjectTypeInfo_GetRawType

// @f4 0x1426f31d0
namespace ns_BSScript_ObjectTypeInfo_HasUserFlag {
namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
    const char* QString() const;

private:
    BSStringPool::Entry* entry;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
    T* ptr;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

struct BSIntrusiveRefCounted {
    mutable volatile uint32_t refCount;
};

namespace BSScript {
class TypeInfo {
public:
    enum RawType : uint32_t;

private:
    uintptr_t type;
};

class IComplexType : public BSIntrusiveRefCounted {
public:
    virtual ~IComplexType();
    virtual TypeInfo::RawType GetRawType() const = 0;
};

class PropertyGroupInfo;

class ObjectTypeInfo : public IComplexType {
public:
    bool HasUserFlag(const BSFixedString& name, bool requireValid) const;
    bool GetVariableIsConst(const BSFixedString& name, bool requireValid) const;

private:
    class UserFlagInfo {
    public:
        // The flag value occupies the low bit of the interned name pointer.
        union {
            BSFixedString name;
            bool isSet : 1;
        };
    };

    struct VariableInfo {
        BSFixedString name;
        TypeInfo type;
        bool isConst;
    };

    template <class T>
    const T* LinearSearch(const T* entries, unsigned count, const char* name) const;
    template <class T>
    const T* BinarySearch(const T* entries, unsigned count, const char* name) const;

    enum { kLinkedInvalid = 2, kLinkedValid = 3 };
    BSFixedString name;
    BSTSmartPointer<ObjectTypeInfo> parent;
    BSFixedString docString;
    BSTArray<BSTSmartPointer<PropertyGroupInfo> > propertyGroups;
    uint32_t linkState : 2;
    uint32_t isConst : 1;
    uint32_t userFlagCount : 5;
    uint32_t variableCount : 10;
    uint32_t variableUserFlagBits : 6;
    uint32_t initialValueCount : 10;
    uint32_t propertyCount : 10;
    uint32_t staticFunctionCount : 9;
    uint32_t emptyStateFunctionCount : 11;
    uint32_t namedStateCount : 7;
    uint32_t initialStateIndex : 7;
    void* data;
};

// src: PC_PDB_2019 0x1426f31d0
bool ObjectTypeInfo::HasUserFlag(const BSFixedString& name, bool requireValid) const
{
    bool result = false;
    if (linkState == kLinkedValid || (!requireValid && linkState == kLinkedInvalid)) {
        const UserFlagInfo* flag = LinearSearch(static_cast<const UserFlagInfo*>(data), userFlagCount, name.QString());
        if (flag)
            result = flag->isSet;
    }
    return result;
}
}
}   // namespace ns_BSScript_ObjectTypeInfo_HasUserFlag

// @f4 0x1426f3240
namespace ns_BSScript_ObjectTypeInfo_GetUserFlagValue {
struct Object;

struct Object
{
    bool pad0[0x40];
    int m40;
    char pad44[0xc];
    void* __restrict m50;
};

void* BSFixedString_QString(void*, void*, unsigned char, int32_t);
void* BSScript_ObjectTypeInfo_LinearSearch(Object*, void*, uint32_t, void*) throw();
uint32_t BSScript_ObjectTypeInfo_GetUserFlagValue(Object* apArg1, void* apArg2, unsigned char apArg3)
{
    void* result;
    void* result2;
    if ((3 & apArg1->m40) != 3)
    {
        if (!(apArg3 == 0 && (apArg1->m40 & 3) == 2))
        {
            goto L_60;
        }
    }
    result = BSFixedString_QString(apArg2, apArg2, apArg3, 3 & apArg1->m40);
    result2 = BSScript_ObjectTypeInfo_LinearSearch(apArg1, (&apArg1->m50)[0], ((unsigned int)apArg1->m40 >> 3) & 0x1fu, result);
    if (result2)
    {
        int64_t ecx = (int32_t)result2 - (int)apArg1->m50;
        int eax = 0x1;
        eax <<= (ecx >> 3);
        return eax;
        L_60: ;
    }
    return 0;
}
}   // namespace ns_BSScript_ObjectTypeInfo_GetUserFlagValue

// @f4 0x1426f32b0
namespace ns_BSScript_ObjectTypeInfo_HasVariable {
// src: PC_PDB_2019 0x1426f32b0

class BSFixedString {
public:
    void* pData;
    char const* QString() const;
};

namespace BSScript {
    class ObjectTypeInfo {
    public:
        struct VariableInfo {
            char pad[24];
        };

        char pad00[64];

        unsigned int eLinkedValid : 2;
        unsigned int bConst : 1;
        unsigned int uiUserFlagCount : 5;
        unsigned int uiVariableCount : 10;
        unsigned int uiVariableUserFlagCount : 6;
        unsigned int pad40_rest : 8;

        unsigned int uiInitialValueCount : 10;
        unsigned int uiPropertyCount : 10;
        unsigned int uiStaticFunctionCount : 9;
        unsigned int pad44_rest : 3;

        unsigned int uiEmptyStateMemberFunctionCount : 11;
        unsigned int uiNamedStateCount : 7;
        unsigned int uiInitialState : 7;
        unsigned int pad48_rest : 7;

        void* pData;

        // src: PC_PDB_2019 0x1426f32b0
        bool HasVariable(BSFixedString const& asName, bool abCheckValid) const;

    private:
        template <class T>
        T const* BinarySearch(T const* a_data, unsigned int a_count, char const* a_name) const;
    };

    // src: PC_PDB_2019 0x1426f32b0
    bool ObjectTypeInfo::HasVariable(BSFixedString const& asName, bool abCheckValid) const
    {
        if (eLinkedValid == 3 || (!abCheckValid && eLinkedValid == 2)) {
            char const* name = asName.QString();
            uint64_t const* flags = (uint64_t const*)pData;
            VariableInfo const* pVars = (VariableInfo const*)(flags + uiUserFlagCount);
            if (BinarySearch(pVars, uiVariableCount, name))
                return true;
        }
        return false;
    }
}
}   // namespace ns_BSScript_ObjectTypeInfo_HasVariable

// @f4 0x1426f3320
namespace ns_BSScript_ObjectTypeInfo_HasVariableRecurse {
__int64 BSFixedString_QString(__int64);
__int64 BSScript_ObjectTypeInfo_BinarySearch_BSScript_ObjectTypeInfo_VariableInfo_u_int_char(__int64, __int64, int, __int64);

bool BSScript_ObjectTypeInfo_HasVariableRecurse(__int64 a0, __int64 a1, bool a2)
{
    unsigned int v1004;
    ;
    ;
    unsigned int v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1014;
    unsigned int v1023;
    __int64 v1024;
    __int64 v1025;
    __int64 v1026;
    __int64 v1027;
    unsigned int v1028;
    __int64 v1029;
    unsigned int v1030;
    __int64 v1031;
    __int64 v1032;
    __int64 v1037;
    __int64 v1046;
    ;
    __int64 v1048;
    unsigned char v1053;
    unsigned char v1062;
    unsigned char v1068;
    __int64 t5; bool vret = true;
    v1004 = (unsigned int)(*(int*)((char*)((__int64)(a0)) + 64));
    ;
    ;
    v1007 = (unsigned int)(v1004 & (unsigned int)3);
    v1008 = (__int64)((__int64)(a0));
    if (v1007 != (unsigned int)3) {
        if ((unsigned char)(a2) != (unsigned char)0) goto L1426f3387;
        if (v1007 != (unsigned int)2) goto L1426f3387;
    }
    v1009 = (__int64)((__int64)(a1));
    v1014 = (__int64)BSFixedString_QString((__int64)(v1009));
    v1023 = (unsigned int)(*(int*)((char*)(v1008) + 64));
    v1024 = (unsigned int)(v1023);
    v1025 = (__int64)(v1014);
    v1026 = (__int64)(*(__int64*)((char*)(v1008) + 80));
    v1027 = (__int64)((unsigned __int64)(v1024) >> (unsigned char)3);
    v1028 = (unsigned int)(v1023 >> (unsigned char)8);
    v1029 = (unsigned int)((unsigned int)(v1027) & (unsigned int)31);
    v1030 = (unsigned int)(v1028 & (unsigned int)1023);
    t5 = (__int64)(v1029 << (int)3);
    v1031 = (__int64)(v1026 + t5);
    v1032 = (__int64)(v1008);
    v1037 = (__int64)BSScript_ObjectTypeInfo_BinarySearch_BSScript_ObjectTypeInfo_VariableInfo_u_int_char((__int64)(v1032), (__int64)(v1031), (int)((int)(v1030)), (__int64)(v1025));
    if (v1037 != (__int64)0) goto L1426f33b2;
    L1426f3387:;
    v1046 = (__int64)(*(__int64*)((char*)(v1008) + 24));
    if (v1046 != (__int64)0) {
        ;
        v1048 = (__int64)((a1));
        v1053 = ((((unsigned char)BSScript_ObjectTypeInfo_HasVariableRecurse((__int64)(v1046), (__int64)(v1048), (int)((int)(((unsigned char)(a2)))))) != 0) != 0) != 0;
        if (v1053 != (unsigned char)0) goto L1426f33b2;
    }
    v1062 = (unsigned char)((unsigned char)0);
    vret = false; goto L_ret;
    L1426f33b2:;
    v1068 = (unsigned char)((unsigned char)1);
    L_ret:; return vret;
}
}   // namespace ns_BSScript_ObjectTypeInfo_HasVariableRecurse

// @f4 0x1426f33d0
namespace ns_BSScript_ObjectTypeInfo_GetVariable {
struct BSFixedString
{
	const void* BSFixedString_QString() const;  // the interned string key

	const char* data;  // 00
};

namespace BSScript
{
	struct TypeInfo
	{
		TypeInfo() : raw(0) { rawType = 0; }

		union
		{
			uint64_t raw;      // 00
			uint32_t rawType;  // 00
		};
	};

	struct NamedTypeEntry
	{
		const void* name;  // 00
		uint64_t    type;  // 08
	};

	// src: reasoned - looks a member's type up by name in the type's member table.
	struct ObjectTypeInfo
	{
		NamedTypeEntry* BSScript_ObjectTypeInfo_BinarySearch_BSScript_ObjectTypeInfo_VariableInfo_u_int_char(void** a_first, uint32_t a_count, const void* a_key);
		TypeInfo GetVariable(const BSFixedString& a_name, bool a_allowPartial);

		uint64_t unk00;  // 00
		uint64_t unk08;  // 08
		uint64_t unk10;  // 10
		uint64_t unk18;  // 18
		uint64_t unk20;  // 20
		uint64_t unk28;  // 28
		uint64_t unk30;  // 30
		uint64_t unk38;  // 38
		uint32_t linkState : 2;     // 40
		uint32_t unk40_2 : 1;
		uint32_t firstEntry : 5;
		uint32_t entryCount : 10;
		uint32_t unk40_18 : 14;
		uint32_t unk44;             // 44
		uint64_t unk48;             // 48
		void**   members;           // 50
	};

	TypeInfo ObjectTypeInfo::GetVariable(const BSFixedString& a_name, bool a_allowPartial)
	{
		TypeInfo result;
		uint32_t state = linkState;
		if (state == 3 || (!a_allowPartial && state == 2)) {
			const void* key = a_name.BSFixedString_QString();
			void** first = members + firstEntry;
			uint32_t count = entryCount;
			NamedTypeEntry* entry = BSScript_ObjectTypeInfo_BinarySearch_BSScript_ObjectTypeInfo_VariableInfo_u_int_char(first, count, key);
			if (entry)
				result.raw = entry->type;
		}
		return result;
	}
}
}   // namespace ns_BSScript_ObjectTypeInfo_GetVariable

// @f4 0x1426f3620
namespace ns_BSScript_ObjectTypeInfo_GetVariableIsConst_BSFixedString_bool {
namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
    const char* QString() const;

private:
    BSStringPool::Entry* entry;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
    T* ptr;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

struct BSIntrusiveRefCounted {
    mutable volatile uint32_t refCount;
};

namespace BSScript {
class TypeInfo {
public:
    enum RawType : uint32_t;

private:
    uintptr_t type;
};

class IComplexType : public BSIntrusiveRefCounted {
public:
    virtual ~IComplexType();
    virtual TypeInfo::RawType GetRawType() const = 0;
};

class PropertyGroupInfo;

class ObjectTypeInfo : public IComplexType {
public:
    bool HasUserFlag(const BSFixedString& name, bool requireValid) const;
    bool GetVariableIsConst(const BSFixedString& name, bool requireValid) const;

private:
    class UserFlagInfo {
    public:
        // The flag value occupies the low bit of the interned name pointer.
        union {
            BSFixedString name;
            bool isSet : 1;
        };
    };

    struct VariableInfo {
        BSFixedString name;
        TypeInfo type;
        bool isConst;
    };

    template <class T>
    const T* LinearSearch(const T* entries, unsigned count, const char* name) const;
    template <class T>
    const T* BinarySearch(const T* entries, unsigned count, const char* name) const;

    enum { kLinkedInvalid = 2, kLinkedValid = 3 };
    BSFixedString name;
    BSTSmartPointer<ObjectTypeInfo> parent;
    BSFixedString docString;
    BSTArray<BSTSmartPointer<PropertyGroupInfo> > propertyGroups;
    uint32_t linkState : 2;
    uint32_t isConst : 1;
    uint32_t userFlagCount : 5;
    uint32_t variableCount : 10;
    uint32_t variableUserFlagBits : 6;
    uint32_t initialValueCount : 10;
    uint32_t propertyCount : 10;
    uint32_t staticFunctionCount : 9;
    uint32_t emptyStateFunctionCount : 11;
    uint32_t namedStateCount : 7;
    uint32_t initialStateIndex : 7;
    void* data;
};

// src: PC_PDB_2019 0x1426f3620
bool ObjectTypeInfo::GetVariableIsConst(const BSFixedString& name, bool requireValid) const
{
    bool result = false;
    if (linkState == kLinkedValid || (!requireValid && linkState == kLinkedInvalid)) {
        // In linked data the variable records immediately follow the user flags.
        const char* key = name.QString();
        const UserFlagInfo* flags = static_cast<const UserFlagInfo*>(data);
        const VariableInfo* variables = reinterpret_cast<const VariableInfo*>(flags + userFlagCount);
        const VariableInfo* variable = BinarySearch(variables, variableCount, key);
        if (variable)
            result = variable->isConst;
    }
    return result;
}
}
}   // namespace ns_BSScript_ObjectTypeInfo_GetVariableIsConst_BSFixedString_bool

// @f4 0x1426f36a0
namespace ns_BSScript_ObjectTypeInfo_GetVariableIsConst_u_int_bool {
struct Entry
{
    uint8_t unk00[0x10];
    bool    value; // 0x10
};

struct Object;
Entry* BSScript_ObjectTypeInfo_GetVariableFromIndex(Object* object, void* key, bool flag, uint32_t mode);

struct Object
{
    bool BSScript_ObjectTypeInfo_GetVariableIsConst(void* key, bool flag);

    uint8_t  unk00[0x40];
    uint32_t mode; // 0x40, low two bits
};

bool Object::BSScript_ObjectTypeInfo_GetVariableIsConst(void* key, bool flag)
{
    uint32_t m = mode & 3;
    if (m == 3 || (!flag && m == 2))
    {
        Entry* entry = BSScript_ObjectTypeInfo_GetVariableFromIndex(this, key, flag, m);
        if (entry)
        {
            return entry->value;
        }
    }
    return false;
}
}   // namespace ns_BSScript_ObjectTypeInfo_GetVariableIsConst_u_int_bool

// @f4 0x1426f36e0
namespace ns_BSScript_ObjectTypeInfo_VariableHasUserFlag {
struct Node;

struct Container {
    uint8_t unk00[0x40];
    uint32_t flags;
    uint8_t unk44[0xc];
    void* base;
};

void* BSFixedString_QString(void* arg);
void* BSScript_ObjectTypeInfo_LinearSearch(Container* container, void* base, uint32_t index, void* arg);
uint32_t BSScript_ObjectTypeInfo_GetVariableUserFlags(Container* container, Node* node, uint8_t flag);

bool BSScript_ObjectTypeInfo_VariableHasUserFlag(Container* container, Node* node, void* arg, bool flag)
{
    uint32_t mode = container->flags & 3;
    uint32_t mask = 0;

    if (mode == 3 || (!flag && mode == 2)) {
        void* result = BSFixedString_QString(arg);
        uint32_t index = (container->flags >> 3) & 0x1f;
        void* found = BSScript_ObjectTypeInfo_LinearSearch(container, container->base, index, result);
        if (found != 0) {
            int64_t diff = (int64_t)((uintptr_t)found - (uintptr_t)container->base);
            int shift = (int)(diff >> 3);
            mask = 1u << shift;
        }
    }

    uint32_t result = BSScript_ObjectTypeInfo_GetVariableUserFlags(container, node, flag);
    return (mask & result) != 0;
}
}   // namespace ns_BSScript_ObjectTypeInfo_VariableHasUserFlag

// @f4 0x1426f3790
namespace ns_BSScript_ObjectTypeInfo_GetVariableInitialValue_BSFixedString_BSScript_Variable_bool {
uint32_t BSScript_ObjectTypeInfo_GetVariableIndex(void* object, void* key);
void BSScript_ObjectTypeInfo_GetVariableInitialValue_u_int_BSScript_Variable_bool(void* object, uint32_t index, void* value, bool flag);

// Looks up the key's index (BSScript_ObjectTypeInfo_GetVariableIndex) and runs BSScript_ObjectTypeInfo_GetVariableInitialValue_u_int_BSScript_Variable_bool with it.
void BSScript_ObjectTypeInfo_GetVariableInitialValue_BSFixedString_BSScript_Variable_bool(void* object, void* key, void* value, bool flag)
{
    BSScript_ObjectTypeInfo_GetVariableInitialValue_u_int_BSScript_Variable_bool(object, BSScript_ObjectTypeInfo_GetVariableIndex(object, key), value, flag);
}
}   // namespace ns_BSScript_ObjectTypeInfo_GetVariableInitialValue_BSFixedString_BSScript_Variable_bool

// @f4 0x1426f37e0
namespace ns_BSScript_ObjectTypeInfo_GetVariableInitialValue_u_int_BSScript_Variable_bool {
// Linked state of a script type inside its type hierarchy.  src: PDB 1.10.155
enum LinkValidState
{
    kNotLinked = 0,
    kCurrentlyLinking = 1,
    kLinkedInvalid = 2,
    kLinkedValid = 3
};

// Reference count of an object several owners may share.  src: PDB 1.10.155
struct BSIntrusiveRefCounted
{
    uint32_t uiRefCount;  // 0x00
};

// A counted string handle.  src: PDB 1.10.155
struct BSFixedString
{
    const char* pStr;  // 0x00
};

// Refcount policy of a smart pointer that counts through the object.  src: PDB 1.10.155
struct BSTSmartPointerIntrusiveRefCount
{
};

// A pointer that keeps the object it points at alive.  src: PDB 1.10.155
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* pPtr;  // 0x00
};

// A dynamic array: the allocator's block, and the element count.  src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

namespace BSScript
{
    class IComplexType;
    class ObjectTypeInfo;
    class PropertyGroupInfo;
    class Variable;

    // The type of a script value.  src: PDB 1.10.155
    class TypeInfo
    {
    public:
        union
        {
            uint32_t eRawType;             // 0x00
            IComplexType* pComplexTypeInfo;
        } uData;
    };

    // A script value: its type and its payload.  src: PDB 1.10.155
    class Variable
    {
        friend class ObjectTypeInfo;

    private:
        void Assign(const Variable& arOther);

        TypeInfo VarType;    // 0x00
        uint64_t uiValue;    // 0x08
    };

    // One member variable of a script type.  src: PDB 1.10.155
    struct VariableInfo
    {
        BSFixedString name;  // 0x00
        TypeInfo type;       // 0x08
        bool isConst;        // 0x10
    };

    // One user flag word of a script type.  src: PDB 1.10.155
    struct UserFlagInfo
    {
        uint64_t uiData;  // 0x00
    };

    // The initial value of one member variable.  src: PDB 1.10.155
    struct InitialValueInfo
    {
        uint32_t uiVariableIndex;  // 0x00
        Variable initialValue;     // 0x08
    };
}

namespace BSScript
{
    // Base of every script type object.  src: PDB 1.10.155
    class IComplexType : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IComplexType();
    };

    // A script object type: its variables, properties and parent type.  src: PDB 1.10.155
    class ObjectTypeInfo : public IComplexType
    {
    public:
        // Finds the initial value the type (or one of its parents) gives a member variable.
        bool GetVariableInitialValue(uint32_t auiVarIndex, Variable& arInitialValue, bool abCheckValid) const;

        BSFixedString sName;                                                       // 0x10
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pParentTypeInfo;  // 0x18
        BSFixedString sDocString;                                                  // 0x20
        BSTArray<BSTSmartPointer<PropertyGroupInfo, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> kPropertyGroups;  // 0x28
        uint32_t eLinkedValid : 2;             // 0x40: LinkValidState
        uint32_t bConst : 1;
        uint32_t uiUserFlagCount : 5;
        uint32_t uiVariableCount : 10;
        uint32_t uiVariableUserFlagCount : 6;
        uint32_t uiInitialValueCount : 10;     // 0x44
        uint32_t uiPropertyCount : 10;
        uint32_t uiStaticFunctionCount : 9;
        uint32_t uiEmptyStateMemberFunctionCount : 11;  // 0x48
        uint32_t uiNamedStateCount : 7;
        uint32_t uiInitialState : 7;
        void* pData;                           // 0x50: the user flags, then the variables, then the initial values
    };
}

// src: PC_PDB_2019 0x1426f37e0
bool BSScript::ObjectTypeInfo::GetVariableInitialValue(uint32_t auiVarIndex, BSScript::Variable& arInitialValue, bool abCheckValid) const
{
    bool bFound = false;
    if (eLinkedValid == kLinkedValid || (!abCheckValid && eLinkedValid == kLinkedInvalid))
    {
        const BSScript::InitialValueInfo* pInfo = reinterpret_cast<const BSScript::InitialValueInfo*>(
            reinterpret_cast<const char*>(pData) + uiVariableCount * sizeof(BSScript::VariableInfo) + uiUserFlagCount * sizeof(BSScript::UserFlagInfo));
        const BSScript::InitialValueInfo* pEnd = pInfo + uiInitialValueCount;

        while (pInfo != pEnd && !bFound)
        {
            if (pInfo->uiVariableIndex == auiVarIndex)
            {
                bFound = true;
                arInitialValue.Assign(pInfo->initialValue);
            }
            ++pInfo;
        }

        if (!bFound && pParentTypeInfo.pPtr != nullptr)
            bFound = pParentTypeInfo.pPtr->GetVariableInitialValue(auiVarIndex, arInitialValue, abCheckValid);
    }
    return bFound;
}
}   // namespace ns_BSScript_ObjectTypeInfo_GetVariableInitialValue_u_int_BSScript_Variable_bool

// @f4 0x1426f38d0
namespace ns_BSScript_ObjectTypeInfo_HasProperty {
// src: PC_PDB_2019 0x1426f38d0
struct PropertyInfoX;
void* BSScript_ObjectTypeInfo_BinarySearch_BSScript_ObjectTypeInfo_PropertyInfo_u_int_char(const void* self, void* base, unsigned int count, const char* name);
class BSFixedString {
public:
    const char* QString() const;
    void* pData;
};
namespace BSScript {
class IComplexType { public: virtual ~IComplexType(); int pad; };
class ObjectTypeInfo : public IComplexType {
public:
    struct PropertyInfo { char pad[0x18]; };
    bool HasProperty(const BSFixedString& asName, bool abCheckValid) const;
    BSFixedString sName; void* pParent; BSFixedString sDoc; void* kPG[3];
    unsigned int eLinkedValid : 2;
    unsigned int bConst : 1;
    unsigned int uiUserFlagCount : 5;
    unsigned int uiVariableCount : 10;
    unsigned int uiVariableUserFlagCount : 6;
    unsigned int uiInitialValueCount : 10;
    unsigned int uiPropertyCount : 10;
    unsigned int uiStaticFunctionCount : 9;
    unsigned int pad2;
    void* pData;
};
bool ObjectTypeInfo::HasProperty(const BSFixedString& asName, bool abCheckValid) const {
    if (eLinkedValid == 3 || (!abCheckValid && eLinkedValid == 2)) {
        const char* n = asName.QString();
        size_t idx = (size_t)uiInitialValueCount + (size_t)uiVariableCount;
        PropertyInfo* base = (PropertyInfo*)((char*)pData + 8 * (idx * 3 + (size_t)uiUserFlagCount));
        if (BSScript_ObjectTypeInfo_BinarySearch_BSScript_ObjectTypeInfo_PropertyInfo_u_int_char(this, base, uiPropertyCount, n)) return true;
    }
    return false;
}
}
}   // namespace ns_BSScript_ObjectTypeInfo_HasProperty

// @f4 0x1426f3970
namespace ns_BSScript_ObjectTypeInfo_GetProperty {
struct Result_BSScript_ObjectTypeInfo_GetProperty {
	void* unk00;
};

struct Entry_BSScript_ObjectTypeInfo_GetProperty {
	uint64_t unk00;
	uint64_t value;
};

struct Grid_BSScript_ObjectTypeInfo_GetProperty {
	uint8_t unk00[0x40];
	uint32_t packedA;
	uint32_t packedB;
	uint8_t unk48[8];
	uint64_t* cells;

	Entry_BSScript_ObjectTypeInfo_GetProperty* BSScript_ObjectTypeInfo_BinarySearch_BSScript_ObjectTypeInfo_PropertyInfo_u_int_char(uint64_t* cell, uint32_t level, void* extra);
	Result_BSScript_ObjectTypeInfo_GetProperty* BSScript_ObjectTypeInfo_GetProperty(Result_BSScript_ObjectTypeInfo_GetProperty* out, void* key, bool strict);
};

void BSScript_PropertyTypeInfo_ctor_void(Result_BSScript_ObjectTypeInfo_GetProperty* out);
void* BSFixedString_QString(void* key);
void BSScript_PropertyTypeInfo_operator_assign(Result_BSScript_ObjectTypeInfo_GetProperty* out, void* value);

Result_BSScript_ObjectTypeInfo_GetProperty* Grid_BSScript_ObjectTypeInfo_GetProperty::BSScript_ObjectTypeInfo_GetProperty(Result_BSScript_ObjectTypeInfo_GetProperty* out, void* key, bool strict)
{
	BSScript_PropertyTypeInfo_ctor_void(out);
	uint32_t kind = packedA & 3;
	if (kind == 3 || (!strict && kind == 2)) {
		void* extra = BSFixedString_QString(key);
		size_t index = ((packedB & 0x3ff) + (((uint64_t)packedA >> 8) & 0x3ff)) * 3;
		index += ((uint64_t)packedA >> 3) & 0x1f;
		Entry_BSScript_ObjectTypeInfo_GetProperty* found = BSScript_ObjectTypeInfo_BinarySearch_BSScript_ObjectTypeInfo_PropertyInfo_u_int_char(&cells[index], (packedB >> 10) & 0x3ff, extra);
		if (found)
			BSScript_PropertyTypeInfo_operator_assign(out, &found->value);
	}
	return out;
}
}   // namespace ns_BSScript_ObjectTypeInfo_GetProperty

// @f4 0x1426f3a40
namespace ns_BSScript_ObjectTypeInfo_PropertyHasUserFlag {
// src: PC_PDB_2019 0x1426f3a40

class BSFixedString {
public:
    const char* QString() const;
    void* pData;
};

namespace BSScript {

class ObjectTypeInfo {
private:
    struct UserFlagInfo {
        uint64_t padding;
    };

    struct VariableInfo {
        uint64_t padding[3];
    };

    struct InitialValueInfo {
        uint64_t padding[3];
    };

public:
    struct PropertyInfo {
        uint8_t padding[0x3c];
        uint32_t uiUserFlags;
    };

private:
    uint8_t pad00[0x40];
    unsigned int eLinkedValid : 2;
    unsigned int bConst : 1;
    unsigned int uiUserFlagCount : 5;
    unsigned int uiVariableCount : 10;
    unsigned int uiVariableUserFlagCount : 6;
    unsigned int uiInitialValueCount : 10;
    unsigned int uiPropertyCount : 10;
    unsigned int uiStaticFunctionCount : 9;
    unsigned int uiEmptyStateMemberFunctionCount : 11;
    unsigned int uiNamedStateCount : 7;
    unsigned int uiInitialState : 7;
    void* pData;

    template <class T>
    const T* BinarySearch(const T* apArray, unsigned int auiCount, const char* apName) const;

    const UserFlagInfo* GetUserFlagIter() const {
        return reinterpret_cast<const UserFlagInfo*>(pData);
    }

    const VariableInfo* GetVariableIter() const {
        return reinterpret_cast<const VariableInfo*>(GetUserFlagIter() + uiUserFlagCount);
    }

    const InitialValueInfo* GetInitialValueIter() const {
        return reinterpret_cast<const InitialValueInfo*>(GetVariableIter() + uiVariableCount);
    }

    const PropertyInfo* GetPropertyIter() const {
        return reinterpret_cast<const PropertyInfo*>(GetInitialValueIter() + uiInitialValueCount);
    }

public:
    unsigned int GetUserFlagValue(const BSFixedString& asFlagName, bool abCheckValid) const;
    bool PropertyHasUserFlag(const BSFixedString& asName, const BSFixedString& asFlagName, bool abCheckValid) const;
};

bool ObjectTypeInfo::PropertyHasUserFlag(
    const BSFixedString& asName,
    const BSFixedString& asFlagName,
    bool abCheckValid) const {
    bool bRet = false;
    if (eLinkedValid == 3 || (!abCheckValid && eLinkedValid == 2)) {
        const char* pName = asName.QString();
        const PropertyInfo* pProp = BinarySearch<PropertyInfo>(GetPropertyIter(), uiPropertyCount, pName);
        if (pProp) {
            uint32_t uiFlags = pProp->uiUserFlags;
            if (uiFlags != 0) {
                bRet = (uiFlags & GetUserFlagValue(asFlagName, abCheckValid)) != 0;
            }
        }
    }
    return bRet;
}

}
}   // namespace ns_BSScript_ObjectTypeInfo_PropertyHasUserFlag

// @f4 0x1426f3b30
namespace ns_BSScript_ObjectTypeInfo_HasStaticFunction {
namespace BSStringPool { struct Entry; }
class BSFixedString {
public:
    BSStringPool::Entry* pData;
    const char* QString() const;
    bool operator==(const BSFixedString& other) const { return pData == other.pData; }
};

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer;

namespace BSScript {
class IFunction {
public:
    virtual ~IFunction();
    virtual const BSFixedString& GetName() const = 0;
    virtual const BSFixedString& GetObjectTypeName() const = 0;
    virtual const BSFixedString& GetStateName() const = 0;
    virtual void GetReturnType() const = 0;
    virtual void GetParamCount() const = 0;
    virtual void GetParam() const = 0;
    virtual void GetStackFrameSize() const = 0;
    virtual bool IsNative() const = 0;
    virtual bool IsStatic() const = 0;
};

class ObjectTypeInfo {
    struct FunctionNode { FunctionNode* next; IFunction* function; };
    char typeInfoAndMetadata[64];
    unsigned eLinkedValid : 2;
    unsigned counts[2];
    void* pData;
    const BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>* FindLinkedStaticFunction(const char*) const;
    IFunction* FindUnlinkedFunction(bool wantStatic, const BSFixedString& state, const BSFixedString& name) const {
        IFunction* found = 0;
        FunctionNode* node = static_cast<FunctionNode*>(pData);
        while (node && !found) {
            IFunction* fn = node->function;
            if (fn && fn->GetName() == name &&
                (wantStatic ? fn->IsStatic() : !fn->IsStatic() && fn->GetStateName() == state))
                found = fn;
            else
                node = node->next;
        }
        return found;
    }
public:
    bool HasStaticFunction(const BSFixedString& asName, bool abCheckValid) const;
};

// src: PC_PDB_2019 0x1426f3b30
bool ObjectTypeInfo::HasStaticFunction(const BSFixedString& asName, bool abCheckValid) const {
    // Q14: The shared result local preserves the original register allocation.
    bool hasFunction = false;
    if (eLinkedValid == 3 || (!abCheckValid && eLinkedValid == 2))
        hasFunction = FindLinkedStaticFunction(asName.QString()) != 0;
    else if (eLinkedValid == 0 && !abCheckValid)
        hasFunction = FindUnlinkedFunction(true, asName, asName) != 0;
    return hasFunction;
}
}
}   // namespace ns_BSScript_ObjectTypeInfo_HasStaticFunction

// @f4 0x1426f3c20
namespace ns_BSScript_ObjectTypeInfo_GetStaticFunction {
class BSFixedString {public: const void* pData;const char* QString() const; inline bool operator==(const BSFixedString& other) const {return pData==other.pData;}};
struct BSTSmartPointerIntrusiveRefCount {};
namespace BSScript {class IFunction;}
template<class T,class P> class BSTSmartPointer {
public:T* pPtr;
 inline BSTSmartPointer& operator=(const BSTSmartPointer& other) {
  T* incoming=other.pPtr;T* previous=pPtr;
  if(incoming!=previous) {
   if(incoming) _InterlockedIncrement(&incoming->m_refCount);
   pPtr=incoming;
   if(previous && _InterlockedDecrement(&previous->m_refCount)==0) previous->vtable->Destroy(previous,1);
  }
  return *this;
 }
};
typedef BSTSmartPointer<BSScript::IFunction,BSTSmartPointerIntrusiveRefCount> FunctionPointer;
extern void BSTSmartPointer_operator_assign_BSScript_IFunction(FunctionPointer*,BSScript::IFunction*);
namespace BSScript {
struct FunctionVTable {
 void (*Destroy)(IFunction*,unsigned int);
 const BSFixedString& (*GetName)(const IFunction*);
 void* reserved[7];
 bool (*GetIsStatic)(const IFunction*);
};
class IFunction {public:FunctionVTable* vtable;volatile long m_refCount;};
struct StaticFunctionMatcher {
 const BSFixedString& name;
 inline int operator()(IFunction* function) const {
  if(function && function->vtable->GetName(function)==name)
   return function->vtable->GetIsStatic(function);
  return 0;
 }
};
struct UnlinkedFunctionNode {UnlinkedFunctionNode* next;IFunction* function;};
class ObjectTypeInfo {
 unsigned char base[0x40];
 unsigned int eLinkedValid;
 unsigned char packedCounts[12];
 void* pData;
 const FunctionPointer* FindLinkedStaticFunction(const char*) const;
public:bool GetStaticFunction(const BSFixedString&,FunctionPointer&,bool) const;
};
// src: PC_PDB_2019 0x1426f3c20
bool ObjectTypeInfo::GetStaticFunction(const BSFixedString& name,FunctionPointer& output,bool checkValid) const
{
 unsigned int state=eLinkedValid&3;
 bool result=false;
 if(state==3 || (!checkValid && state==2)) {
  const FunctionPointer* linked=FindLinkedStaticFunction(name.QString());
  if(linked) { output=*linked; result=true; }
 }
 else if(state==0 && !checkValid) {
  UnlinkedFunctionNode* node=static_cast<UnlinkedFunctionNode*>(pData);
  IFunction* found=0;
  StaticFunctionMatcher matches={name};
  while(node) {
   if(found) break;
   IFunction* function=node->function;
   if(matches(function)) found=function;
   else node=node->next;
  }
  if(found) {BSTSmartPointer_operator_assign_BSScript_IFunction(&output,found);result=true;}
 }
 return result;
}
}
}   // namespace ns_BSScript_ObjectTypeInfo_GetStaticFunction

// @f4 0x1426f3d70
namespace ns_BSScript_ObjectTypeInfo_StaticFunctionHasUserFlag {
// src: PC_PDB_2019 0x1426f3d70

class BSFixedString {
public:
    const char* QString() const;
    void* pData;
};

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct SmartPtrSlot {
    T* pObject;
};

namespace BSScript {

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual void Destroy(uint32_t aFlags) = 0;
    virtual void vf01() = 0;
    virtual void vf02() = 0;
    virtual void vf03() = 0;
    virtual void vf04() = 0;
    virtual void vf05() = 0;
    virtual void vf06() = 0;
    virtual void vf07() = 0;
    virtual void vf08() = 0;
    virtual void vf09() = 0;
    virtual void vf0A() = 0;
    virtual void vf0B() = 0;
    virtual uint32_t GetUserFlags() const = 0;
};

class ObjectTypeInfo {
public:
    struct UserFlagInfo {
        BSFixedString sName;
    };

    bool StaticFunctionHasUserFlag(BSFixedString const& asName, BSFixedString const& asFlagName, bool abCheckValid) const;

    uint8_t pad00[0x40];
    uint32_t eLinkedValid : 2;
    uint32_t bConst : 1;
    uint32_t uiUserFlagCount : 5;
    uint32_t uiVariableCount : 10;
    uint32_t uiVariableUserFlagCount : 6;
    uint32_t uiInitialValueCount : 10;
    uint32_t uiPropertyCount : 10;
    uint32_t uiStaticFunctionCount : 9;
    uint32_t uiEmptyStateMemberFunctionCount : 11;
    uint32_t uiNamedStateCount : 7;
    uint32_t uiInitialState : 7;
    uint8_t pad4C[4];
    void* pData;
};

} // namespace BSScript

extern "C" {
bool BSScript_ObjectTypeInfo_GetStaticFunction(const BSScript::ObjectTypeInfo* apThis, const BSFixedString& asName, SmartPtrSlot<BSScript::IFunction>& arFunction, bool abCheckValid);
const char* BSFixedString_QString(const BSFixedString* apStr);
const BSScript::ObjectTypeInfo::UserFlagInfo* BSScript_ObjectTypeInfo_LinearSearch(const BSScript::ObjectTypeInfo* apThis, const BSScript::ObjectTypeInfo::UserFlagInfo* apBase, uint32_t auiCount, const char* apName);
}

// src: PC_PDB_2019 0x1426f3d70
bool BSScript::ObjectTypeInfo::StaticFunctionHasUserFlag(BSFixedString const& asName, BSFixedString const& asFlagName, bool abCheckValid) const {
    bool bResult = false;
    SmartPtrSlot<IFunction> spfunc;
    spfunc.pObject = nullptr;
    bool bFound = BSScript_ObjectTypeInfo_GetStaticFunction(this, asName, spfunc, abCheckValid);
    IFunction* pFunc = spfunc.pObject;
    if (bFound) {
        uint32_t uiFlags = pFunc->GetUserFlags();
        if (uiFlags != 0) {
            uint32_t uiFlagMask = 0;
            if (eLinkedValid == 3) {
                const char* pFlagName = BSFixedString_QString(&asFlagName);
                const UserFlagInfo* pFound = BSScript_ObjectTypeInfo_LinearSearch(this, static_cast<const UserFlagInfo*>(pData), uiUserFlagCount, pFlagName);
                if (pFound != nullptr) {
                    uiFlagMask = 1 << (pFound - static_cast<const UserFlagInfo*>(pData));
                }
            }
            bResult = (uiFlags & uiFlagMask) != 0;
        }
    }
    if (pFunc) {
        if (_InterlockedDecrement(&pFunc->uiRefCount) == 0) {
            spfunc.pObject->Destroy(1);
        }
    }
    return bResult;
}
}   // namespace ns_BSScript_ObjectTypeInfo_StaticFunctionHasUserFlag

// @f4 0x1426f3e50
namespace ns_BSScript_ObjectTypeInfo_HasState {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    int m40; // +0x40
};

struct Object2
{
    void* m0; // +0x0
};

extern void* sEmptyStateNameC_BSScriptObjectTypeInfo;
void* BSFixedString_QString(Object2*, Object2*, unsigned char, int);
void* BSScript_ObjectTypeInfo_FindLinkedState(Object*, void*);

bool BSScript_ObjectTypeInfo_HasState(Object* apArg1, Object2* apArg2, unsigned char apArg3)
{
    if ((apArg1->m40 & 3) != 3)
    {
        if (apArg3 != 0 || (apArg1->m40 & 3) != 2)
        {
            return false;
        }
    }
    if ((void*)sEmptyStateNameC_BSScriptObjectTypeInfo == (void*)apArg2->m0)
    {
        return true;
    }
    void* result = BSFixedString_QString(apArg2, apArg2, apArg3, apArg1->m40 & 3);
    void* result2 = BSScript_ObjectTypeInfo_FindLinkedState(apArg1, result);
    return (result2 != 0);
}
}   // namespace ns_BSScript_ObjectTypeInfo_HasState

// @f4 0x1426f3ec0
namespace ns_BSScript_ObjectTypeInfo_HasStateFunction {
// src: PDB 1.10.155
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PDB 1.10.155
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* pPtr;  // 00
};

// src: PDB 1.10.155
namespace BSStringPool { class Entry; }

class BSFixedString
{
public:
    const char* QString() const;
    bool operator==(const BSFixedString& other) const { return pData == other.pData; }

    BSStringPool::Entry* pData;
};

// BSTArray<BSTSmartPointer<PropertyGroupInfo, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct PropertyGroupArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

extern const BSFixedString sEmptyStateNameC_BSScriptObjectTypeInfo;  // src: PDB 1.10.155 (the empty state's name)

namespace BSScript
{
class PropertyGroupInfo;

// src: CommonLibF4 (vtable order: destructor, GetName, GetObjectTypeName, GetStateName, ...)
class IFunction
{
public:
    virtual ~IFunction();                                                               // 00
    virtual const BSFixedString& GetName() const = 0;                                             // 01
    virtual const BSFixedString& GetObjectTypeName() const = 0;                                   // 02
    virtual const BSFixedString& GetStateName() const = 0;                                        // 03
    virtual unsigned int GetReturnType() const = 0;                                               // 04
    virtual unsigned int GetParamCount() const = 0;                                               // 05
    virtual void GetParam(unsigned int auiParam, BSFixedString& arName, void* apType) const = 0;  // 06
    virtual unsigned int GetStackFrameSize() const = 0;                                           // 07
    virtual bool GetIsNative() const = 0;                                                         // 08
    virtual bool GetIsStatic() const = 0;                                                         // 09
};

// src: PDB 1.10.155
class IComplexType
{
public:
    virtual ~IComplexType();  // 00

    unsigned int uiRefCount;  // 08
};

// src: PDB 1.10.155
class ObjectTypeInfo : public IComplexType
{
public:
    typedef BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> FunctionPtr;

    // src: PDB 1.10.155
    struct NamedStateInfo
    {
        BSFixedString name;                      // 00
        unsigned int uiMemberFunctionCount : 9;  // 08
        unsigned int uiMemberFunctionOffset : 23;

        unsigned int GetMemberFunctions(const FunctionPtr*& functions) const
        {
            functions = reinterpret_cast<const FunctionPtr*>(
                reinterpret_cast<const char*>(this) + uiMemberFunctionOffset);
            return uiMemberFunctionCount;
        }
    };

    // src: PDB 1.10.155
    struct UnlinkedNativeFunction
    {
        UnlinkedNativeFunction* pNext;                                        // 00
        BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> spFunc;  // 08
    };

    // src: PDB 1.10.155
    enum LinkValidState
    {
        NOT_LINKED = 0x0,
        CURRENTLY_LINKING = 0x1,
        LINKED_INVALID = 0x2,
        LINKED_VALID = 0x3
    };

    // src: PC_PDB_2019 0x1426f3ec0
    bool HasStateFunction(const BSFixedString& asStateName, const BSFixedString& asFunctionName, bool abCheckValid) const;

private:
    const FunctionPtr* FindLinkedEmptyStateMemberFunction(const char* apcFunctionName) const;
    const NamedStateInfo* FindLinkedState(const char* apcStateName) const;

    template <class T>
    const T* BinarySearch(const T* apEntries, unsigned int auiCount, const char* apcName) const;

public:
    BSFixedString sName;                                                                // 10
    BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pParentTypeInfo;   // 18
    BSFixedString sDocString;                                                           // 20
    PropertyGroupArray kPropertyGroups;                                                 // 28
    unsigned int eLinkedValid : 2;                                                      // 40
    unsigned int bConst : 1;
    unsigned int uiUserFlagCount : 5;
    unsigned int uiVariableCount : 10;
    unsigned int uiVariableUserFlagCount : 6;
    unsigned int uiInitialValueCount : 10;                                              // 44
    unsigned int uiPropertyCount : 10;
    unsigned int uiStaticFunctionCount : 9;
    unsigned int uiEmptyStateMemberFunctionCount : 11;                                  // 48
    unsigned int uiNamedStateCount : 7;
    unsigned int uiInitialState : 7;
    void* pData;                                                                        // 50
};

// src: PC_PDB_2019 0x1426f3ec0
bool ObjectTypeInfo::HasStateFunction(const BSFixedString& asStateName, const BSFixedString& asFunctionName, bool abCheckValid) const
{
    const unsigned int linkedValid = eLinkedValid;
    bool result = false;

    if (linkedValid == LINKED_VALID || (!abCheckValid && linkedValid == LINKED_INVALID)) {
        if (sEmptyStateNameC_BSScriptObjectTypeInfo.pData == asStateName.pData) {
            result = FindLinkedEmptyStateMemberFunction(asFunctionName.QString()) != 0;
        } else {
            const NamedStateInfo* pLinkedState = FindLinkedState(asStateName.QString());
            if (pLinkedState) {
                const char* pcFunctionName = asFunctionName.QString();
                const FunctionPtr* functions;
                const unsigned int count = pLinkedState->GetMemberFunctions(functions);
                result = BinarySearch(functions, count, pcFunctionName) != 0;
            }
        }
    } else if (linkedValid == NOT_LINKED && !abCheckValid) {
        const UnlinkedNativeFunction* pNode = static_cast<const UnlinkedNativeFunction*>(pData);
        const IFunction* pFound = 0;
        while (pNode && !pFound) {
            const IFunction* pFunc = pNode->spFunc.pPtr;
            if (pFunc && pFunc->GetName() == asFunctionName && !pFunc->GetIsStatic()
                && pFunc->GetStateName() == asStateName) {
                pFound = pFunc;
            } else {
                pNode = pNode->pNext;
            }
        }
        result = pFound != 0;
    }

    return result;
}
}
}   // namespace ns_BSScript_ObjectTypeInfo_HasStateFunction

// @f4 0x1426f4010
namespace ns_BSScript_ObjectTypeInfo_GetStateFunction {
struct BSFixedString {
    const char* data;

    bool operator==(const BSFixedString& other) const { return data == other.data; }
};

const char* BSFixedString_QString(const BSFixedString* string);

// Script function interface; reference count at +8.
class IFunction {
public:
    virtual void* Destroy(uint32_t flags);
    virtual const BSFixedString& GetName();
    virtual const BSFixedString& GetObjectTypeName();
    virtual const BSFixedString& GetStateName();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual bool Unk09();

    long refCount;
};

// Intrusive strong reference to a script function.
struct FunctionPointer {
    IFunction* object;

    void Reset()
    {
        if (object) {
            IFunction* old = object;
            object = 0;
            if (_InterlockedDecrement(&old->refCount) == 0)
                old->Destroy(1);
        }
    }
    FunctionPointer& operator=(const FunctionPointer& other)
    {
        IFunction* incoming = other.object;
        IFunction* old = object;
        if (incoming != old) {
            if (incoming)
                _InterlockedIncrement(&incoming->refCount);
            object = incoming;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->Destroy(1);
        }
        return *this;
    }
    FunctionPointer& BSTSmartPointer_operator_assign_BSScript_IFunction(IFunction* function);
    FunctionPointer& BSTSmartPointer_operator_assign_TESScriptFunctions_Console(const FunctionPointer& other);
};

struct FunctionNode {
    FunctionNode* next;
    IFunction* function;
};

// Named state: the low 9 bits count its functions, the rest is the offset of its function array.
struct StateInfo {
    void* unk00;
    uint32_t functionCount : 9;
    uint32_t functionOffset : 23;

    uint32_t GetFunctionCount() const { return functionCount; }
    void* GetFunctions() { return reinterpret_cast<uint8_t*>(this) + functionOffset; }
};

struct ObjectTypeInfo {
    uint8_t unk00[0x40];
    uint32_t linkState : 2;
    uint32_t unk40 : 30;
    uint8_t unk44[0xc];
    FunctionNode* pendingFunctions;

    FunctionPointer* FindLinkedEmptyStateMemberFunction(const char* name);
    StateInfo* FindLinkedState(const char* name);
    FunctionPointer* BinarySearch(void* functions, uint32_t count, const char* name);
    bool BSScript_ObjectTypeInfo_GetStateFunction(const BSFixedString& stateName, const BSFixedString& functionName, FunctionPointer& function,
                       bool linkedOnly);
};

extern BSFixedString sEmptyStateNameC_BSScriptObjectTypeInfo;

// Looks up a function by state and name, from the linked tables or from the functions still waiting to be linked.
bool ObjectTypeInfo::BSScript_ObjectTypeInfo_GetStateFunction(const BSFixedString& stateName, const BSFixedString& functionName,
                                   FunctionPointer& function, bool linkedOnly)
{
    bool result = false;
    function.Reset();
    uint32_t state = linkState;
    if (state == 3 || (!linkedOnly && state == 2)) {
        if (sEmptyStateNameC_BSScriptObjectTypeInfo == stateName) {
            FunctionPointer* found = FindLinkedEmptyStateMemberFunction(BSFixedString_QString(&functionName));
            if (found) {
                function = *found;
                result = true;
            }
        } else {
            StateInfo* info = FindLinkedState(BSFixedString_QString(&stateName));
            if (info) {
                const char* name = BSFixedString_QString(&functionName);
                void* functions = info->GetFunctions();
                uint32_t count = info->GetFunctionCount();
                FunctionPointer* found = BinarySearch(functions, count, name);
                if (found) {
                    function.BSTSmartPointer_operator_assign_TESScriptFunctions_Console(*found);
                    result = true;
                }
            }
        }
    } else if (state == 0 && !linkedOnly) {
        IFunction* match = 0;
        FunctionNode* node = pendingFunctions;
        while (node && !match) {
            IFunction* candidate = node->function;
            if (candidate && candidate->GetName() == functionName && !candidate->Unk09() &&
                candidate->GetStateName() == stateName)
                match = candidate;
            else
                node = node->next;
        }
        if (match) {
            function.BSTSmartPointer_operator_assign_BSScript_IFunction(match);
            result = true;
        }
    }
    return result;
}
}   // namespace ns_BSScript_ObjectTypeInfo_GetStateFunction

// @f4 0x1426f41e0
namespace ns_BSScript_ObjectTypeInfo_StateFunctionHasUserFlag {
// A reference-counted game object.  Its vtable's first slot destroys the object
// and slot twelve reports its flags; the reference count follows the vtable
// pointer.  src: virtual calls at [vtable] and [vtable+0x60], lock dec at +8.
class RefItem
{
public:
    virtual void Release(int);
    virtual void unused01();
    virtual void unused02();
    virtual void unused03();
    virtual void unused04();
    virtual void unused05();
    virtual void unused06();
    virtual void unused07();
    virtual void unused08();
    virtual void unused09();
    virtual void unused10();
    virtual void unused11();
    virtual int GetFlags();

    volatile long refs; // +8
};

// The handle returned by the lookup: one object pointer.
struct ItemHandle
{
    RefItem* item;
};

extern bool BSScript_ObjectTypeInfo_GetStateFunction(void* owner, void* key1, void* key2, ItemHandle* out, bool exact);
extern int BSScript_ObjectTypeInfo_GetUserFlagValue(void* owner, void* key, bool exact);

// Looks up the item for the two keys and reports whether the flags of the item
// include the mask computed for the caller's key.  The handle holds a reference
// until the query is done.  src: BSScript_ObjectTypeInfo_StateFunctionHasUserFlag
bool BSScript_ObjectTypeInfo_StateFunctionHasUserFlag(void* owner, void* key1, void* key2, void* key3, bool exact)
{
    bool found = false;
    ItemHandle handle;
    handle.item = nullptr;
    BSScript_ObjectTypeInfo_GetStateFunction(owner, key1, key2, &handle, true);
    RefItem* item = handle.item;
    if (item)
    {
        int flags = item->GetFlags();
        if (flags)
            found = (flags & BSScript_ObjectTypeInfo_GetUserFlagValue(owner, key3, exact)) != 0;
        if (_InterlockedDecrement(&item->refs) == 0)
            handle.item->Release(1);
        found ^= (item == nullptr);
    }
    return found;
}
}   // namespace ns_BSScript_ObjectTypeInfo_StateFunctionHasUserFlag

// @f4 0x1426f4290
namespace ns_BSScript_ObjectTypeInfo_GetVariableCount {
struct Node
{
    char pad00[0x18];
    Node* next;       // 0x18
    char pad20[0x40 - 0x20];
    uint32_t flags;             // 0x40
};

uint32_t BSScript_ObjectTypeInfo_GetVariableCount(Node* node)
{
    uint32_t total = 0;
    while (node && (node->flags & 3) == 3)
    {
        total += (node->flags >> 8) & 0x3ff;
        node = node->next;
    }
    return total;
}
}   // namespace ns_BSScript_ObjectTypeInfo_GetVariableCount

// @f4 0x1426f42d0
namespace ns_BSScript_ObjectTypeInfo_GetVariableHash {
extern "C" {
void BSTScatterTableBase_ReserveImpl_BSScriptObjectTypeInfo(void* target, uint32_t count);
void BSScript_ObjectTypeInfo_ForEachVariable_BSScriptObjectTypeInfo_3(void* self, void* info, int start);
}

// A node in the intrusive chain; the second word is the link and the
// flagged header at +0x40 carries a ten-bit weight in bits 8..17.
struct ChainNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    ChainNode* next;     // +0x18
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t flags;      // +0x40
};

struct ChainInfo {
    void* owner;         // +0x00
    int weight;          // +0x08
};

// Totals the valid weights of a chain and reports them to the two helpers.
void BSScript_ObjectTypeInfo_GetVariableHash(ChainNode* self, void* target, bool includeSelf)
{
    int total = 0;
    int count;
    int start;
    if (includeSelf)
    {
        count = total;
        for (ChainNode* node = self; node != nullptr; node = node->next)
        {
            uint32_t bits = node->flags;
            if ((bits & 3u) != 3u)
                break;
            count += (int)((bits >> 8) & 0x3ffu);
        }
        start = total;
    }
    else
    {
        for (ChainNode* node = self->next; node != nullptr; node = node->next)
        {
            uint32_t bits = node->flags;
            if ((bits & 3u) != 3u)
                break;
            total += (int)((bits >> 8) & 0x3ffu);
        }
        uint32_t bits = self->flags;
        count = (int)((bits >> 8) & 0x3ffu);
        start = 1;
    }
    BSTScatterTableBase_ReserveImpl_BSScriptObjectTypeInfo((char*)target + 8, (uint32_t)count);
    ChainInfo info;
    info.owner = target;
    info.weight = total;
    BSScript_ObjectTypeInfo_ForEachVariable_BSScriptObjectTypeInfo_3(self, &info, start);
}
}   // namespace ns_BSScript_ObjectTypeInfo_GetVariableHash

// @f4 0x1426f43a0
namespace ns_BSScript_ObjectTypeInfo_GetVariableNameArray {
// src: PC_PDB_2019 0x1426f43a0

class BSFixedString {
    const void* entry;
};

class BSScrapArrayAllocator {
public:
    void* unk00;
    void* pData;
    uint32_t capacity;
};

template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    T* elems() const { return static_cast<T*>(pData); }
};

enum ForEachResult { kStop, kContinue };

extern "C" {
    void BSTArrayBase_ctor(void*);
    bool BSTArrayBase_InitialReserve(BSTArrayBase*, const BSTArrayBase::IAllocatorFunctor*, unsigned int, unsigned int);
    void BSTArrayBase_dtor(void*);
    void BSScrapArrayAllocator_Deallocate(void*);
    void BSFixedString_dtor(void*);
    unsigned int BSTArray_BSFixedString_BSScrapArrayAllocator_Add_BGSAnimationSubGraphDataSingleton(BSScrapArray<BSFixedString>*, const BSFixedString&);
    uint32_t BSScript_ObjectTypeInfo_ForEachVariable_BSScriptObjectTypeInfo_2(const void*, BSScrapArray<BSFixedString>*, unsigned int);
}


namespace BSScript {

class ObjectTypeInfo {
public:
    void GetVariableNameArray(BSScrapArray<BSFixedString>& arOut) const;

private:
    struct VariableInfo {
        BSFixedString name;
        uint64_t type;
        uint32_t index;
    };

    struct MemberArrayBuilderFunctor {
        BSScrapArray<BSFixedString>* names;
        ForEachResult operator()(const VariableInfo& variable, size_t) const
        {
            BSTArray_BSFixedString_BSScrapArrayAllocator_Add_BGSAnimationSubGraphDataSingleton(names, variable.name);
            return kContinue;
        }
    };

    struct BitReader {
        const uint64_t* words;
        size_t bitOffset;
        size_t consumed;
    };

    size_t ReadVariableUserFlags(BitReader& reader, unsigned int requestedWidth) const
    {
        const size_t wordIndex = reader.consumed / 64;
        const size_t oldOffset = reader.bitOffset;
        uint64_t bits = reader.words[wordIndex] >> oldOffset;
        size_t nextOffset = oldOffset;
        if (requestedWidth < 32) {
            const size_t count = uiVariableUserFlagCount;
            nextOffset += count;
            reader.consumed += count;
        } else {
            nextOffset += 32;
            reader.consumed += 32;
        }
        if (nextOffset > 64) {
            bits |= reader.words[wordIndex + 1] << (64 - oldOffset);
        }
        reader.bitOffset = nextOffset % 64;
        return requestedWidth < 32 ? static_cast<uint32_t>(bits) & ((1u << requestedWidth) - 1) : static_cast<uint32_t>(bits);
    }

    void* vtable;
    uint32_t refCount;
    BSFixedString sName;
    const ObjectTypeInfo* pParentTypeInfo;
    BSFixedString sDocString;
    struct {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase array;
    } kPropertyGroups;
    unsigned int eLinkedValid : 2;
    unsigned int bConst : 1;
    unsigned int uiUserFlagCount : 5;
    unsigned int uiVariableCount : 10;
    unsigned int uiVariableUserFlagCount : 6;
    unsigned int uiInitialValueCount : 10;
    unsigned int uiPropertyCount : 10;
    unsigned int uiStaticFunctionCount : 9;
    unsigned int uiEmptyStateMemberFunctionCount : 11;
    unsigned int uiNamedStateCount : 7;
    unsigned int uiInitialState : 7;
    void* pData;
};

void ObjectTypeInfo::GetVariableNameArray(BSScrapArray<BSFixedString>& arOut) const
{
    uint32_t total = 0;
    const ObjectTypeInfo* parent = this;
    while (parent) {
        if (parent->eLinkedValid != 3)
            break;
        total += parent->uiVariableCount;
        parent = parent->pParentTypeInfo;
    }

    BSScrapArray<BSFixedString> builder;
    builder.unk00 = 0;
    builder.pData = 0;
    builder.capacity = 0;
    BSTArrayBase_ctor(&builder.size);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&builder);
    BSTArrayBase_InitialReserve(&builder, &functor, total, 8);

    ForEachResult result = kContinue;
    if (eLinkedValid == 3) {
        if (pParentTypeInfo)
            result = static_cast<ForEachResult>(BSScript_ObjectTypeInfo_ForEachVariable_BSScriptObjectTypeInfo_2(pParentTypeInfo, &builder, 0));

        VariableInfo* variable = reinterpret_cast<VariableInfo*>(static_cast<BSFixedString*>(pData) + uiUserFlagCount);
        VariableInfo* end = variable + uiVariableCount;
        BitReader reader = {reinterpret_cast<const uint64_t*>(end), 0, 0};
        MemberArrayBuilderFunctor collector = {&builder};
        for (; variable != end && result == kContinue; ++variable) {
            const unsigned int flagCount = uiVariableUserFlagCount;
            size_t flags = 0;
            if (flagCount > 0)
                flags = ReadVariableUserFlags(reader, flagCount);
            result = collector(*variable, flags);
        }
    }

    uint32_t oldSize = arOut.size;
    arOut.size = builder.size;
    builder.size = oldSize;
    void* oldUnk = (&arOut.unk00)[0];
    arOut.unk00 = builder.unk00;
    builder.unk00 = oldUnk;
    void* oldData = arOut.pData;
    arOut.pData = builder.pData;
    builder.pData = oldData;
    uint32_t oldCapacity = arOut.capacity;
    arOut.capacity = builder.capacity;
    builder.capacity = oldCapacity;

    if (builder.pData) {
        BSFixedString* item = static_cast<BSFixedString*>(builder.pData);
        if (builder.size) {
            for (size_t i = builder.size; i; --i) {
                BSFixedString_dtor(item);
                ++item;
            }
        }
        BSScrapArrayAllocator_Deallocate(&builder);
        builder.size = 0;
    }
    BSTArrayBase_dtor(&builder.size);
}

}
}   // namespace ns_BSScript_ObjectTypeInfo_GetVariableNameArray

// @f4 0x1426f4590
namespace ns_BSScript_ObjectTypeInfo_GetNameForVariable {
uint64_t BSScript_ObjectTypeInfo_GetVariableFromIndex(uint64_t, uint32_t);
uint64_t BSFixedString_operator_assign_BSFixedString(uint64_t, uint64_t);

bool BSScript_ObjectTypeInfo_GetNameForVariable(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t callResult161 = BSScript_ObjectTypeInfo_GetVariableFromIndex(arg1, static_cast<uint32_t>(arg3));
    if (!(callResult161 == 0)) {
        BSFixedString_operator_assign_BSFixedString(arg2, callResult161);
    }
    return callResult161 != 0;
}
}   // namespace ns_BSScript_ObjectTypeInfo_GetNameForVariable

// @f4 0x1426f48c0
namespace ns_BSScript_ObjectTypeInfo_MergePropertyGroups {
void BSTArray_Clear_TESScriptFunctions_Console_4(void*, unsigned char, int);
void BSScript_ObjectTypeInfo_MergePropertyGroupsImpl(void*, void*, int);

void BSScript_ObjectTypeInfo_MergePropertyGroups(void* apArg1, void* apArg2, int apArg3)
{
    BSTArray_Clear_TESScriptFunctions_Console_4(apArg2, 1, apArg3);
    BSScript_ObjectTypeInfo_MergePropertyGroupsImpl(apArg1, apArg2, apArg3);
}
}   // namespace ns_BSScript_ObjectTypeInfo_MergePropertyGroups

// @f4 0x1426f4950
namespace ns_BSScript_ObjectTypeInfo_PropertyGroupHasUserFlag {
class BSFixedString;

namespace BSScript {

class ObjectTypeInfo {
public:
    // The link state kept in the low two bits of the flags.  src: reasoned name
    enum LinkValidState {
        kNotLinked = 0,
        kCurrentlyLinking = 1,
        kLinkedInvalid = 2,
        kLinkedValid = 3
    };

    bool PropertyGroupHasUserFlag(const BSFixedString& groupName, const BSFixedString& flagName, bool checkParent) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    ObjectTypeInfo* parentTypeInfo;            // src: reasoned name
    uint64_t unk20;
    BSTArrayHeapAllocator propertyGroups;      // src: reasoned name
    BSTArrayBase propertyGroupCount;           // src: reasoned name
    uint32_t unk3C;
    uint32_t linkValid : 2;                    // src: reasoned name
    uint32_t unk40Bits : 30;
};

// Looks for the named property group and reads one of its user flags.  src: reasoned name
struct PropertyGroupUserFlagFunctor {
    bool& found;
    const BSFixedString& groupName;
    bool& result;
    const ObjectTypeInfo* typeInfo;
    const BSFixedString& flagName;
    bool& checkParent;
};

}  // namespace BSScript

// Walks the property groups with the functor; true when it went through all of them.
bool BSTArray_ForEach_lambda_35d1acc0(const BSTArrayHeapAllocator* groups, BSScript::PropertyGroupUserFlagFunctor& functor);

namespace BSScript {

// src: PC_PDB_2019 0x1426f4950
bool ObjectTypeInfo::PropertyGroupHasUserFlag(const BSFixedString& groupName, const BSFixedString& flagName, bool checkParent) const
{
    bool result = false;
    const uint32_t state = linkValid;
    if (state == kLinkedValid || (!checkParent && state == kLinkedInvalid)) {
        bool found = false;
        PropertyGroupUserFlagFunctor functor = { found, groupName, result, this, flagName, checkParent };
        if (state == kLinkedValid) {
            BSTArray_ForEach_lambda_35d1acc0(&propertyGroups, functor);
        }
        if (!found && parentTypeInfo) {
            result = parentTypeInfo->PropertyGroupHasUserFlag(groupName, flagName, checkParent);
        }
    }
    return result;
}

}  // namespace BSScript
}   // namespace ns_BSScript_ObjectTypeInfo_PropertyGroupHasUserFlag

// @f4 0x1426f78d0
namespace ns_BSScript_ObjectTypeInfo_GetVariableFromIndex {
class BSFixedString {public:const char* pData;};
class BSIntrusiveRefCounted {public:unsigned int uiRefCount;};
template<class T> class BSTSmartPointer {public:T* pObject;T* get()const{return pObject;}};
template<class T> class BSTArray:public BSTArrayHeapAllocator,public BSTArrayBase {};
namespace BSScript {
class IComplexType:public BSIntrusiveRefCounted {public:virtual ~IComplexType();};
class TypeInfo {union {unsigned __int64 uiRawType;IComplexType* pComplexType;}uData;};
class PropertyGroupInfo;
class ObjectTypeInfo:public IComplexType {
public:
    struct VariableInfo {BSFixedString name;TypeInfo type;bool isConst;};
    class UserFlagInfo {public:unsigned __int64 uiData;};
private:
    BSFixedString sName;
    BSTSmartPointer<ObjectTypeInfo> pParentTypeInfo;
    BSFixedString sDocString;
    BSTArray<BSTSmartPointer<PropertyGroupInfo> > kPropertyGroups;
    unsigned int eLinkedValid:2;
    unsigned int bConst:1;
    unsigned int uiUserFlagCount:5;
    unsigned int uiVariableCount:10;
    unsigned int uiVariableUserFlagCount:6;
    unsigned int uiInitialValueCount:10;
    unsigned int uiPropertyCount:10;
    unsigned int uiStaticFunctionCount:9;
    unsigned int uiEmptyStateMemberFunctionCount:11;
    unsigned int uiNamedStateCount:7;
    unsigned int uiInitialState:7;
    void* pData;
    const VariableInfo* GetVariableFromIndex(unsigned int auiIndex)const;
};
// src: PC_PDB_2019 0x1426f78d0
const ObjectTypeInfo::VariableInfo* ObjectTypeInfo::GetVariableFromIndex(unsigned int auiIndex)const {
    const VariableInfo* result=0;
    unsigned int inheritedCount=0;
    const ObjectTypeInfo* parent=pParentTypeInfo.get();
    if(parent){
        for(const ObjectTypeInfo* p=parent;p && p->eLinkedValid==3;p=p->pParentTypeInfo.get())inheritedCount+=p->uiVariableCount;
    }
    if(parent && auiIndex<inheritedCount)result=parent->GetVariableFromIndex(auiIndex);
    else if(auiIndex<inheritedCount+uiVariableCount) {
        const UserFlagInfo* flags=static_cast<const UserFlagInfo*>(pData);
        const VariableInfo* variables=reinterpret_cast<const VariableInfo*>(flags+uiUserFlagCount);
        result=variables+(auiIndex-inheritedCount);
    }
    return result;
}
static_assert(sizeof(ObjectTypeInfo)==88,"Object type layout");
static_assert(sizeof(ObjectTypeInfo::VariableInfo)==24,"Variable layout");
}
}   // namespace ns_BSScript_ObjectTypeInfo_GetVariableFromIndex

// @f4 0x1426f7970
namespace ns_BSScript_ObjectTypeInfo_FindUnlinkedFunction {
// src: PC_PDB_2019 0x1426f7970
namespace BSScript {
class IFunction {
public:
    virtual ~IFunction();
    virtual BSFixedString const* GetName() const;
    virtual void* slot02();
    virtual BSFixedString const* GetState() const;
    virtual void* slot04(); virtual void* slot05(); virtual void* slot06(); virtual void* slot07(); virtual void* slot08();
    virtual bool IsStatic() const;
};
struct FuncNode { FuncNode* next; IFunction* func; };
class ObjectTypeInfo {
public:
    char pad[0x50]; FuncNode* pData;
private:
    IFunction* FindUnlinkedFunction(bool abStatic, BSFixedString const& asState, BSFixedString const& asName) const;
};

IFunction* ObjectTypeInfo::FindUnlinkedFunction(bool abStatic, BSFixedString const& asState, BSFixedString const& asName) const
{
    IFunction* result = 0;
    FuncNode* node = pData;
    if (node) {
        while (node) {
            if (result) break;
            IFunction* f = node->func;
            if (f && f->GetName()->pData == asName.pData) {
                bool st = f->IsStatic();
                if (abStatic ? st : (!st && f->GetState()->pData == asState.pData)) {
                    result = f;
                    continue;
                }
            }
            node = node->next;
        }
    }
    return result;
}
}
}   // namespace ns_BSScript_ObjectTypeInfo_FindUnlinkedFunction

// @f4 0x1426f7a30
namespace ns_BSScript_SignaturesMatch {
// src: modding community, interned string handle
class BSFixedString;
void BSFixedString_ctor_void(BSFixedString* string);
void BSFixedString_dtor(BSFixedString* string);

class BSFixedString {
    const char* data;
};

namespace BSScript {

class IComplexType;

// src: modding community, encoded script type
class TypeInfo {
public:
    enum class RawType : uint32_t { None };

    TypeInfo() : bits(0) { rawType = RawType::None; }

    union {
        uintptr_t bits;
        RawType rawType;
        IComplexType* complexType;
    };
};

// src: RTTI, virtual interface names from the modding community
class IFunction {
public:
    virtual ~IFunction();
    virtual const BSFixedString& GetName() const = 0;
    virtual const BSFixedString& GetObjectTypeName() const = 0;
    virtual const BSFixedString& GetStateName() const = 0;
    virtual TypeInfo GetReturnType() const = 0;
    virtual uint32_t GetParamCount() const = 0;
    virtual void GetParam(uint32_t index, BSFixedString& name, TypeInfo& type) const = 0;
    virtual uint32_t GetStackFrameSize() const = 0;
    virtual bool GetIsNative() const = 0;
    virtual bool GetIsStatic() const = 0;

    bool HasSameSignature(const IFunction& other) const;
};

// src: reasoned name, compares the calling convention and script types
bool IFunction::HasSameSignature(const IFunction& other) const
{
    const bool isStatic = GetIsStatic();
    uint32_t count;
    bool same = isStatic == other.GetIsStatic() &&
                (count = GetParamCount(), count == other.GetParamCount());
    for (uint32_t index = 0; same && index < GetParamCount(); ++index) {
        TypeInfo type;
        TypeInfo otherType;
        BSFixedString name;
        BSFixedString_ctor_void(&name);
        GetParam(index, name, type);
        other.GetParam(index, name, otherType);
        same = otherType.bits == type.bits;
        BSFixedString_dtor(&name);
    }
    if (same && other.GetReturnType().bits == GetReturnType().bits) {
        return true;
    }
    return false;
}

} // namespace BSScript
}   // namespace ns_BSScript_SignaturesMatch

// @f4 0x1426f7ce0
namespace ns_lambda_97faa5de_operator_call {
struct Target;
void BSTArray_BSFixedString_BSTArrayHeapAllocator_Add_BGSPluginsFile(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_97faa5de_operator_call(Target** slot)
{
    BSTArray_BSFixedString_BSTArrayHeapAllocator_Add_BGSPluginsFile(*slot);
    return 1;
}
}   // namespace ns_lambda_97faa5de_operator_call

// @f4 0x1426f7d00
namespace ns_lambda_6288de46_operator_call {
const char* BSFixedString_QString(void*);

int lambda_6288de46_operator_call(void*, void* object, void* object2)
{
    return _stricmp(BSFixedString_QString(object), BSFixedString_QString(object2));
}
}   // namespace ns_lambda_6288de46_operator_call

// @f4 0x1426f7d40
namespace ns_lambda_6288de46_helper_func_cdecl {
const char* BSFixedString_QString(void*);

int lambda_6288de46_helper_func_cdecl(void* object, void* object2)
{
    return _stricmp(BSFixedString_QString(object), BSFixedString_QString(object2));
}
}   // namespace ns_lambda_6288de46_helper_func_cdecl

// @f4 0x1426f7db0
namespace ns_lambda_9091a531_operator_call {
struct Item {
    char pad00[8];
    uint64_t key;  // 08
};
struct Context {
    uint64_t* key;     // 00
    void** result;     // 08
};
void BSTSmartPointer_operator_assign_TESScriptFunctions_Console_2(void** result, Item** item);

// Takes the item when its key matches; true while nothing has been taken.
bool lambda_9091a531_operator_call(Context* context, Item** item)
{
    if (*item && (*item)->key == *context->key) {
        BSTSmartPointer_operator_assign_TESScriptFunctions_Console_2(context->result, item);
    }
    return *context->result == 0;
}
}   // namespace ns_lambda_9091a531_operator_call

// @f4 0x1426f7e20
namespace ns_lambda_35d1acc0_operator_call {
// Element data reached through the search argument.  src: reasoned from field accesses
struct MatchData
{
    uint64_t unk00;      // +0x00
    uint64_t key;        // +0x08
    uint64_t unk10;      // +0x10
    uint32_t mask;       // +0x18
};

// The search argument: a pointer to the element data.
struct SearchArg
{
    MatchData* data;     // +0x00
};

// Captured state of the search predicate.
struct SearchState
{
    bool* flag;          // +0x00  set to whether the keys matched
    uint64_t* keyPtr;    // +0x08  pointer to the key being searched for
    bool* flag2;         // +0x10  set by the secondary test
    void* arg1;          // +0x18
    void* arg2;          // +0x20
    uint8_t* bytePtr;    // +0x28
};

uint32_t BSScript_ObjectTypeInfo_GetUserFlagValue(void* a1, void* a2, uint8_t a3);

bool lambda_35d1acc0_operator_call(SearchState* state, SearchArg* arg)
{
    uint64_t key = *state->keyPtr;

    *state->flag = (arg->data->key == key);

    if (*state->flag)
    {
        MatchData* data = arg->data;
        if (data->mask)
        {
            uint32_t r = BSScript_ObjectTypeInfo_GetUserFlagValue(state->arg1, state->arg2, *state->bytePtr);
            *state->flag2 = (data->mask & r) != 0;
        }
    }

    return *state->flag == 0;
}
}   // namespace ns_lambda_35d1acc0_operator_call

// @f4 0x1426f7f90
namespace ns_ArrayPartitionRecursive_BSScriptObjectTypeInfo {
// A string from the global string pool: one pointer to its pool entry.
class BSFixedString {
public:
    const char* QString() const;

    void* pData;
};

// The engine's dynamic array: the allocator's block at +0, the element count at +0x10.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(this->data); }
    T& operator[](uint32_t auiIndex) { return QData()[auiIndex]; }
};

// Exchanges two 8-byte elements bit for bit, without copying them as objects.
template <class T>
inline void ArraySwap(T& arA, T& arB) {
    static_assert(sizeof(T) == sizeof(uint64_t), "ArraySwap exchanges 8-byte elements");
    uint64_t* pA = reinterpret_cast<uint64_t*>(&arA);
    uint64_t* pB = reinterpret_cast<uint64_t*>(&arB);
    uint64_t temp = *pA;
    *pA = *pB;
    *pB = temp;
}

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex,
                                     unsigned int aiHighIndex);

// BSScriptObjectTypeInfo sorts names case-insensitively.
static auto CompareNames = [](const BSFixedString& arA, const BSFixedString& arB) {
    return _stricmp(arA.QString(), arB.QString());
};

// src: PC_PDB_2019 0x1426f7f90
template <>
unsigned int ArrayPartitionRecursive<BSFixedString, decltype(CompareNames), BSTArrayHeapAllocator>(
    BSTArray<BSFixedString, BSTArrayHeapAllocator>& arArray, const decltype(CompareNames)& arFunctor,
    unsigned int aiLowIndex, unsigned int aiHighIndex) {
    const BSFixedString& pivot = arArray[aiLowIndex];
    unsigned int low = aiLowIndex;
    unsigned int high = aiHighIndex;
    while (low < high) {
        while (low < high && arFunctor(arArray[high], pivot) > 0) {
            --high;
        }
        while (low < high && arFunctor(arArray[low], pivot) <= 0) {
            ++low;
        }
        if (low < high) {
            ArraySwap(arArray[low], arArray[high]);
        }
    }
    ArraySwap(arArray[aiLowIndex], arArray[high]);
    return high;
}
}   // namespace ns_ArrayPartitionRecursive_BSScriptObjectTypeInfo

// @f4 0x1426f8090
namespace ns_ArrayQuickSortRecursive_BSScriptObjectTypeInfo {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int ArrayPartitionRecursive_BSScriptObjectTypeInfo(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_BSScriptObjectTypeInfo(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = ArrayPartitionRecursive_BSScriptObjectTypeInfo(range, items, low, high);
        if (split != 0) {
            ArrayQuickSortRecursive_BSScriptObjectTypeInfo(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace ns_ArrayQuickSortRecursive_BSScriptObjectTypeInfo

// @f4 0x1426f8120
namespace ns_BSSwap_BSScript_ObjectTypeInfo_NamedStateInfo {
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& other);

    const char* data;
};

extern "C" void BSFixedString_operator_assign_BSFixedString(BSFixedString* dst, const BSFixedString* src);

inline BSFixedString& BSFixedString::operator=(const BSFixedString& other) {
    BSFixedString_operator_assign_BSFixedString(this, &other);
    return *this;
}

struct NamedStateInfo {
    BSFixedString name;
    uint32_t numFuncs : 9;
    uint32_t memberFunctionOffset : 23;
};

// src: reasoned
void SwapNamedStateInfo(NamedStateInfo& lhs, NamedStateInfo& rhs) {
    NamedStateInfo temp(rhs);
    rhs = lhs;
    lhs = temp;
}
}   // namespace ns_BSSwap_BSScript_ObjectTypeInfo_NamedStateInfo

// @f4 0x1426f8270
namespace ns_BSSwap_BSScript_ObjectTypeInfo_VariableInfo {
struct Base
{
    void* data;
};

struct Entry
{
    Base base;    // 0x00
    uint64_t value;         // 0x08
    uint8_t flag;           // 0x10
};

void BSFixedString_ctor_BSFixedString(Base* self, const Base* source) throw();
void BSFixedString_operator_assign_BSFixedString(Base* self, const Base* source) throw();
void BSFixedString_dtor(Base* self) throw();

// Swaps two entries through a temporary.
void BSSwap_BSScript_ObjectTypeInfo_VariableInfo(Entry* a, Entry* b)
{
    Entry temp;
    BSFixedString_ctor_BSFixedString(&temp.base, &b->base);
    temp.value = b->value;
    temp.flag = b->flag;
    BSFixedString_operator_assign_BSFixedString(&b->base, &a->base);
    b->value = a->value;
    b->flag = a->flag;
    BSFixedString_operator_assign_BSFixedString(&a->base, &temp.base);
    a->value = temp.value;
    a->flag = temp.flag;
    BSFixedString_dtor(&temp.base);
}
}   // namespace ns_BSSwap_BSScript_ObjectTypeInfo_VariableInfo

// @f4 0x1426f8330
namespace ns_BSScript_ObjectTypeInfo_BinarySearch_BSScript_ObjectTypeInfo_NamedStateInfo_u_int_char {
struct NamedEntry
{
    const char* name;
    void* value;
};
const char* BSFixedString_QString(const NamedEntry* entry);

struct NameIndex
{
    NamedEntry* BSScript_ObjectTypeInfo_BinarySearch_BSScript_ObjectTypeInfo_NamedStateInfo_u_int_char(NamedEntry* entries, uint32_t count, const char* name);
};

NamedEntry* NameIndex::BSScript_ObjectTypeInfo_BinarySearch_BSScript_ObjectTypeInfo_NamedStateInfo_u_int_char(NamedEntry* entries, uint32_t count, const char* name)
{
    NamedEntry* found = 0;
    if (count != 0)
    {
        uint32_t lower = 0;
        uint32_t upper = count;
        do
        {
            const uint32_t midpoint = (lower + upper) / 2;
            NamedEntry* entry = entries + midpoint;
            const char* entryName = BSFixedString_QString(entry);
            const int order = _stricmp(name, entryName);
            if (order < 0)
                upper = midpoint;
            else if (order > 0)
                lower = midpoint + 1;
            else
                found = entry;
        } while (lower < upper && !found);
    }
    return found;
}
}   // namespace ns_BSScript_ObjectTypeInfo_BinarySearch_BSScript_ObjectTypeInfo_NamedStateInfo_u_int_char

// @f4 0x1426f83d0
namespace ns_BSScript_ObjectTypeInfo_BinarySearch_BSScript_ObjectTypeInfo_PropertyInfo_u_int_char {
struct BSFixedString { void* p; };
const char* BSFixedString_QString(const BSFixedString*);
struct Entry { BSFixedString name; char pad[0x40]; };
struct Finder {
    Entry* BSScript_ObjectTypeInfo_BinarySearch_BSScript_ObjectTypeInfo_PropertyInfo_u_int_char(Entry* entries, unsigned int count, const char* name);
};
Entry* Finder::BSScript_ObjectTypeInfo_BinarySearch_BSScript_ObjectTypeInfo_PropertyInfo_u_int_char(Entry* entries, unsigned int count, const char* name) {
    Entry* found = 0;
    if (count) {
        unsigned int lo = 0, hi = count;
        do {
            unsigned int mid = (hi + lo) >> 1;
            Entry* e = &entries[mid];
            int c = _stricmp(name, BSFixedString_QString(&e->name));
            if (c < 0) hi = mid;
            else if (c > 0) lo = mid + 1;
            else found = e;
        } while (lo < hi && !found);
    }
    return found;
}
}   // namespace ns_BSScript_ObjectTypeInfo_BinarySearch_BSScript_ObjectTypeInfo_PropertyInfo_u_int_char

// @f4 0x1426f8460
namespace ns_BSScript_ObjectTypeInfo_BinarySearch_BSScript_ObjectTypeInfo_VariableInfo_u_int_char {
// One 24-byte element of the sorted name table.  The helper at 0x141b41fe0 reads
// the display name from the record the first pointer refers to.
struct NameEntry {
    void* record;       // +0x00
    uint64_t field08;   // +0x08
    uint64_t field10;   // +0x10
};

// src: called helper at 0x141b41fe0
const char* BSFixedString_QString(NameEntry* entry);

// Case-insensitive binary search of the name table; returns the matching entry
// or null.  The exact game-side name of this routine is not known.
NameEntry* BSScript_ObjectTypeInfo_BinarySearch_BSScript_ObjectTypeInfo_VariableInfo_u_int_char(void* owner, NameEntry* entries, uint32_t count, const char* name)
{
    uint32_t lo = 0;
    NameEntry* found = nullptr;
    uint32_t hi = count;
    if (count != 0)
    {
        lo = 0;
        do
        {
            uint32_t mid = (lo + hi) >> 1;
            NameEntry* entry = &entries[mid];
            int cmp = _stricmp(name, BSFixedString_QString(entry));
            if (cmp < 0)
                hi = mid;
            else if (cmp > 0)
                lo = mid + 1;
            else
                found = entry;
        } while (lo < hi && found == nullptr);
    }
    return found;
}
}   // namespace ns_BSScript_ObjectTypeInfo_BinarySearch_BSScript_ObjectTypeInfo_VariableInfo_u_int_char

// @f4 0x1426f84f0
namespace ns_BSScript_ObjectTypeInfo_BinarySearch_BSScriptObjectTypeInfo {
typedef uint64_t code_t(...);

extern "C" __declspec(dllimport) int __stdcall _stricmp(const char *, const char *);

void *BSFixedString_QString(void *);

uint64_t *BSScript_ObjectTypeInfo_BinarySearch_BSScriptObjectTypeInfo(uint64_t a1, int64_t a2, uint32_t a3, char *a4)
{
    uint64_t *result = 0;
    if (a3 != 0)
    {
        uint32_t low = 0;
        uint32_t high = a3;
        do
        {
            uint32_t mid = (high + low) >> 1;
            uint64_t *item = (uint64_t *)(a2 + (uint64_t)mid * 8);
            uint64_t obj = *item;
            uint64_t vtable = *(uint64_t *)obj;
            uint64_t nameObj = ((code_t **)vtable)[1](obj);
            char *name = (char *)BSFixedString_QString((void *)nameObj);
            int cmp = _stricmp(a4, name);
            if (cmp < 0)
            {
                high = mid;
            }
            else if (cmp > 0)
            {
                low = mid + 1;
            }
            else
            {
                result = item;
            }
        } while (low < high && result == 0);
    }
    return result;
}
}   // namespace ns_BSScript_ObjectTypeInfo_BinarySearch_BSScriptObjectTypeInfo

// @f4 0x1426f85d0
namespace ns_BSTArray_CopyTo_BSScriptObjectTypeInfo {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A script property group with an intrusive reference count at 0x00.
class Unknown_Object {
public:
    uint32_t refCount;
};

void BSScript_PropertyGroupInfo_dtor(Unknown_Object* object);

// A BSTSmartPointer with an intrusive reference count.
class Unknown_Ptr {
public:
    static void Acquire(Unknown_Object* object) { _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount)); }
    static void Release(Unknown_Object* object)
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0) {
            BSScript_PropertyGroupInfo_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(object, false);
        }
    }

    Unknown_Ptr(const Unknown_Ptr& other) : object(other.object)
    {
        if (other.object) {
            Acquire(other.object);
        }
    }
    void Assign(const Unknown_Ptr& other)
    {
        Unknown_Object* old = object;
        Unknown_Object* newObject = other.object;
        if (newObject != old) {
            if (newObject) {
                Acquire(newObject);
            }
            object = newObject;
            if (old) {
                Release(old);
            }
        }
    }

    Unknown_Object* object;
};

Unknown_Ptr& BSTSmartPointer_operator_assign_TESScriptFunctions_Console_2(Unknown_Ptr* self, const Unknown_Ptr& other);

// A position in an array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(Unknown_Ptr* item) : item(item) {}
    Unknown_Ptr& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    Unknown_Ptr* item;
};

class Unknown_Array;

void BSTArray_SetSize_BSScriptObjectTypeInfo(Unknown_Array* array, uint32_t size);

// A BSTArray of property groups on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Ptr& operator[](uint32_t index) { return static_cast<Unknown_Ptr*>(data)[index]; }
};

// The scrap-heap block of a BSTArray.
class Unknown_ScrapAllocator {
public:
    void* scrapHeap;
    void* data;
    uint32_t capacity;
};

// A BSTArray of property groups on the scrap allocator.
class Unknown_ScrapArray : public Unknown_ScrapAllocator, public BSTArrayBase {
public:
    Unknown_Iterator begin()
    {
        Unknown_Ptr* first = nullptr;
        if (size) {
            first = static_cast<Unknown_Ptr*>(data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end()
    {
        Unknown_Ptr* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown_Ptr*>(data) + size;
        }
        return Unknown_Iterator(last);
    }

    // Copies every property group of this array into other; false when other cannot grow.
    bool BSTArray_CopyTo_BSScriptObjectTypeInfo(Unknown_Array& other);
};

bool Unknown_ScrapArray::BSTArray_CopyTo_BSScriptObjectTypeInfo(Unknown_Array& other)
{
    if (other.size >= size) {
        uint32_t index = 0;
        for (auto& item : *this) {
            other[index++].Assign(item);
        }
        BSTArray_SetSize_BSScriptObjectTypeInfo(&other, size);
        return true;
    } else {
        if (other.capacity < size) {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            functor.allocator = &other;
            if (!BSTArrayBase_SetAllocSize(&other, functor, other.capacity, size, sizeof(Unknown_Ptr))) {
                return false;
            }
        }
        uint32_t index = 0;
        uint32_t oldSize = other.size;
        for (auto& item : *this) {
            if (index < oldSize) {
                Unknown_Ptr& slot = other[index++];
                BSTSmartPointer_operator_assign_TESScriptFunctions_Console_2(&slot, item);
            } else {
                Unknown_Functor functor;
                functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
                functor.allocator = &other;
                uint32_t added = other.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), other.capacity, sizeof(Unknown_Ptr));
                functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
                if (added != 0xffffffff) {
                    new (&other[added]) Unknown_Ptr(item);
                }
            }
        }
    }
    return true;
}
}   // namespace ns_BSTArray_CopyTo_BSScriptObjectTypeInfo

// @f4 0x1426f87b0
namespace ns_BSTArray_ForEach_lambda_35d1acc0 {
const char* BSFixedString_QString(const BSFixedString* apString);

namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef T value_type;

    class const_iterator {
    public:
        explicit const_iterator(T* apCurrent) : pCurrent(apCurrent) {}

        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }

    private:
        T* pCurrent;
    };

    const_iterator begin() const
    {
        T* pFirst;
        if (!size)
            pFirst = 0;
        else
            pFirst = QData();
        return const_iterator(pFirst);
    }

    const_iterator end() const
    {
        T* pLast;
        if (!size)
            pLast = 0;
        else
            pLast = QData() + size;
        return const_iterator(pLast);
    }

    T* QData() const { return static_cast<T*>(data); }

    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& functor) const;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class BSIntrusiveRefCounted {
public:
    volatile unsigned int uiRefCount;
};

namespace BSScript {

class PropertyGroupInfo : public BSIntrusiveRefCounted {
public:
    BSFixedString sGroupName;
    BSFixedString sDocString;
    unsigned int uiUserFlags;
};

class ObjectTypeInfo {
public:
    class UserFlagInfo {
    public:
        BSFixedString sName;
    };

    enum LinkValidState {
        kNotLinked = 0,
        kCurrentlyLinking = 1,
        kLinkedInvalid = 2,
        kLinkedValid = 3
    };

    const UserFlagInfo* GetUserFlags() const { return static_cast<const UserFlagInfo*>(pData); }

    __forceinline unsigned int GetUserFlagMask(const BSFixedString& asFlagName, bool abAllowInvalid) const
    {
        unsigned int uiMask = 0;
        if (eLinkedValid == kLinkedValid || (!abAllowInvalid && eLinkedValid == kLinkedInvalid)) {
            const char* pFlagName = BSFixedString_QString(&asFlagName);
            const UserFlagInfo* pFlag = LinearSearch<UserFlagInfo>(GetUserFlags(), uiUserFlagCount, pFlagName);
            if (pFlag)
                uiMask = 1 << static_cast<unsigned char>(pFlag - GetUserFlags());
        }
        return uiMask;
    }

    bool PropertyGroupHasUserFlag(const BSFixedString& asGroupName, const BSFixedString& asFlagName, bool abAllowInvalid) const;

private:
    template <class T>
    const T* LinearSearch(const T* apArray, unsigned int auiCount, const char* apName) const;

public:
    char pad00[0x28];
    BSTArray<BSTSmartPointer<PropertyGroupInfo>, BSTArrayHeapAllocator> kPropertyGroups;
    unsigned int eLinkedValid : 2;
    unsigned int bConst : 1;
    unsigned int uiUserFlagCount : 5;
    unsigned int uiVariableCount : 10;
    unsigned int uiVariableUserFlagCount : 6;
    unsigned int pad44[3];
    void* pData;
};

}

struct lambda_35d1acc042f17d463c383fc1615b6c90 {
    bool& bFound;
    const BSFixedString& asGroupName;
    bool& bHasFlag;
    const BSScript::ObjectTypeInfo* pThis;
    const BSFixedString& asFlagName;
    bool& abAllowInvalid;

    __forceinline BSContainer::ForEachResult operator()(const BSTSmartPointer<BSScript::PropertyGroupInfo>& arGroup) const
    {
        bFound = arGroup->sGroupName.pData == asGroupName.pData;
        if (bFound && arGroup->uiUserFlags)
            bHasFlag = (arGroup->uiUserFlags & pThis->GetUserFlagMask(asFlagName, abAllowInvalid)) != 0;
        return bFound ? BSContainer::kStop : BSContainer::kContinue;
    }
};


// src: PC_PDB_2019 0x1426f87b0
template <>
template <>
BSContainer::ForEachResult BSTArray<BSTSmartPointer<BSScript::PropertyGroupInfo>, BSTArrayHeapAllocator>::ForEach<lambda_35d1acc042f17d463c383fc1615b6c90>(lambda_35d1acc042f17d463c383fc1615b6c90& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (auto& rElement : *this) {
        eResult = functor(rElement);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace ns_BSTArray_ForEach_lambda_35d1acc0

// @f4 0x1426f88e0
namespace ns_BSTArray_ForEach_lambda_9091a531 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class BSIntrusiveRefCounted
{
public:
    unsigned int uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* ptr)
    {
        if (ptr)
        {
            _InterlockedIncrement(reinterpret_cast<long*>(&ptr->uiRefCount));
        }
    }

    static void Release(T* ptr)
    {
        if (ptr && _InterlockedDecrement(reinterpret_cast<long*>(&ptr->uiRefCount)) == 0)
        {
            delete ptr;
        }
    }
};

template <class T, template <class> class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;

    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* pNew = other.pPtr;
        if (pNew != pPtr)
        {
            T* pOld = pPtr;
            Policy<T>::Acquire(pNew);
            pPtr = pNew;
            Policy<T>::Release(pOld);
        }
        return *this;
    }
};

namespace BSScript
{
    class PropertyGroupInfo : public BSIntrusiveRefCounted
    {
    public:
        BSFixedString sGroupName;
        BSFixedString sDocString;
        unsigned int uiUserFlags;
        BSTArrayHeapAllocator kPropertyNamesAlloc;
        BSTArrayBase kPropertyNamesBase;

        ~PropertyGroupInfo();

        static void operator delete(void* ptr)
        {
            MemoryManager::Instance().Deallocate(ptr, false);
        }
    };
}

// Functor matching a property group by its interned group name and storing the match.
struct FindPropertyGroupFunctor
{
    const BSFixedString* groupName;
    BSTSmartPointer<BSScript::PropertyGroupInfo>* foundGroup;

    BSContainer::ForEachResult operator()(BSTSmartPointer<BSScript::PropertyGroupInfo>& group) const
    {
        if (group.pPtr && group.pPtr->sGroupName.pData == groupName->pData)
        {
            *foundGroup = group;
        }
        return static_cast<BSContainer::ForEachResult>(foundGroup->pPtr == 0);
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        T* ptr;

        explicit iterator(T* entry) : ptr(entry) {}
        T& operator*() const { return *ptr; }
        iterator& operator++() { ++ptr; return *this; }
        bool operator!=(const iterator& other) const { return ptr != other.ptr; }
    };

    iterator begin()
    {
        return iterator(!size ? 0 : static_cast<T*>(data));
    }

    iterator end()
    {
        return iterator(!size ? 0 : static_cast<T*>(data) + size);
    }

    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& functor);
};

// Iterates over property group entries until the functor signals stop or the end is reached.
// src: PC_PDB_2019 0x1426f88e0
template <> template <>
BSContainer::ForEachResult BSTArray<BSTSmartPointer<BSScript::PropertyGroupInfo, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ForEach<FindPropertyGroupFunctor>(const FindPropertyGroupFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    iterator it = begin();
    iterator last = end();
    for (iterator& cur = it; cur != last; ++cur)
    {
        result = functor(*cur);
        if (result != BSContainer::kContinue)
        {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_9091a531

// @f4 0x1426f89e0
namespace ns_BSTArray_ForEach_lambda_dfe4d123 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int lambda_dfe4d123_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_lambda_dfe4d123(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = lambda_dfe4d123_operator_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_dfe4d123

// @f4 0x1426f8a50
namespace ns_BSScript_ObjectTypeInfo_ForEachProperty_lambda_97faa5de {
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }

namespace BSScript
{
    class IComplexType
    {
    public:
        virtual ~IComplexType();
        uint32_t uiRefCount;
    };

    class ObjectTypeInfo : public IComplexType
    {
    public:
        struct UserFlagInfo { BSFixedString sName; };
        struct VariableInfo { BSFixedString sName; BSFixedString sTypeName; void* pType; };
        struct InitialValueInfo { uint32_t uiVariableIndex; uint32_t uiPad; uint64_t uiType; uint64_t uiValue; };
        struct PropertyInfo { BSFixedString sName; BSFixedString sGroup; BSFixedString sDoc; uint64_t uiInfo[6]; };
        const UserFlagInfo* GetUserFlagIter() const { return static_cast<const UserFlagInfo*>(pData); }
        const VariableInfo* GetVariableIter() const { return reinterpret_cast<const VariableInfo*>(GetUserFlagIter() + uiUserFlagCount); }
        const InitialValueInfo* GetInitialValueIter() const { return reinterpret_cast<const InitialValueInfo*>(GetVariableIter() + uiVariableCount); }
        const PropertyInfo* GetPropertyIter() const { return reinterpret_cast<const PropertyInfo*>(GetInitialValueIter() + uiInitialValueCount); }
        enum ParentTraversalOrder { kParentsFirst, kSkipParents, kParentsLast };
        template<class F> BSContainer::ForEachResult ForEachProperty(F& visitor, ParentTraversalOrder order) const;

        BSFixedString sName;
        ObjectTypeInfo* pParentTypeInfo;
        BSFixedString sDocString;
        void* pPropertyGroups;
        uint32_t uiPropertyGroupsCapacity;
        uint32_t uiPropertyGroupsPad;
        uint32_t uiPropertyGroupsSize;
        uint32_t uiPropertyGroupsSizePad;
        uint32_t eLinkedValid : 2;
        uint32_t bConst : 1;
        uint32_t uiUserFlagCount : 5;
        uint32_t uiVariableCount : 10;
        uint32_t uiVariableUserFlagCount : 6;
        uint32_t uiInitialValueCount : 10;
        uint32_t uiPropertyCount : 10;
        uint32_t uiStaticFunctionCount : 9;
        uint32_t uiEmptyStateMemberFunctionCount : 11;
        uint32_t uiNamedStateCount : 7;
        uint32_t uiInitialState : 7;
        void* pData;
    };
}

struct lambda_97faa5deb677ac3050ba9713194352dc { void* names; };
void BSTArray_BSFixedString_BSTArrayHeapAllocator_Add_BGSPluginsFile(void* names, const BSFixedString& name);

template<>
BSContainer::ForEachResult BSScript::ObjectTypeInfo::ForEachProperty<lambda_97faa5deb677ac3050ba9713194352dc>(lambda_97faa5deb677ac3050ba9713194352dc& visitor, ParentTraversalOrder order) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (eLinkedValid == 3) {
        if (order == kParentsFirst && pParentTypeInfo)
            result = pParentTypeInfo->ForEachProperty(visitor, order);
        const PropertyInfo* property = GetPropertyIter();
        const PropertyInfo* end = property + uiPropertyCount;
        while (property != end && result == BSContainer::kContinue) {
            BSTArray_BSFixedString_BSTArrayHeapAllocator_Add_BGSPluginsFile(visitor.names, property->sName);
            ++property;
            result = BSContainer::kContinue;
        }
        if (order == kParentsLast && pParentTypeInfo && result == BSContainer::kContinue)
            result = pParentTypeInfo->ForEachProperty(visitor, order);
    }
    return result;
}
}   // namespace ns_BSScript_ObjectTypeInfo_ForEachProperty_lambda_97faa5de

// @f4 0x1426f8b60
namespace ns_BSScript_ObjectTypeInfo_ForEachPropertyGroup_lambda_35d1acc0 {
namespace BSContainer {
    enum ForEachResult {
        FER_STOP = 0,
        FER_CONTINUE = 1,
    };
}

// Stand-in for the lambda type the original instantiates this template with.
struct PropertyGroupFunctor;

class PropertyGroupArray {
public:
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
};

BSContainer::ForEachResult BSTArray_ForEach_lambda_35d1acc0(const PropertyGroupArray* apArray, PropertyGroupFunctor& arFunctor);   // BSTArray<...>::ForEach<lambda>

namespace BSScript {
    class ObjectTypeInfo {
    public:
        enum LinkValidState {
            LVS_NOT_LINKED = 0,
            LVS_CURRENTLY_LINKING = 1,
            LVS_LINKED_INVALID = 2,
            LVS_LINKED_VALID = 3,
        };

        enum ParentTraversalOrder {
            PTO_PARENTS_FIRST = 0,
            PTO_NO_PARENTS = 1,
            PTO_PARENTS_LAST = 2,
        };

        BSContainer::ForEachResult ForEachPropertyGroup(PropertyGroupFunctor& arFunctor, ParentTraversalOrder aeTraverseParents) const;

        void* __vftable;
        uint32_t uiRefCount;
        uint32_t pad0c;
        void* sName;                       // 0x10
        ObjectTypeInfo* pParentTypeInfo;   // 0x18
        void* sDocString;                  // 0x20
        PropertyGroupArray kPropertyGroups; // 0x28
        unsigned int eLinkedValid : 2;     // 0x40
    };
}

// src: PC_PDB_2019 0x1426f8b60 (ObjectTypeInfo::ForEachPropertyGroup<lambda>)
BSContainer::ForEachResult BSScript::ObjectTypeInfo::ForEachPropertyGroup(PropertyGroupFunctor& arFunctor, ParentTraversalOrder aeTraverseParents) const
{
    BSContainer::ForEachResult eResult = BSContainer::FER_CONTINUE;
    if (eLinkedValid == LVS_LINKED_VALID) {
        if (aeTraverseParents == PTO_PARENTS_FIRST && pParentTypeInfo)
            eResult = pParentTypeInfo->ForEachPropertyGroup(arFunctor, aeTraverseParents);
        if (eResult == BSContainer::FER_CONTINUE) {
            eResult = BSTArray_ForEach_lambda_35d1acc0(&kPropertyGroups, arFunctor);
            if (aeTraverseParents == PTO_PARENTS_LAST && pParentTypeInfo && eResult == BSContainer::FER_CONTINUE)
                eResult = pParentTypeInfo->ForEachPropertyGroup(arFunctor, aeTraverseParents);
        }
    }
    return eResult;
}
}   // namespace ns_BSScript_ObjectTypeInfo_ForEachPropertyGroup_lambda_35d1acc0

// @f4 0x1426f8d20
namespace ns_BSScript_ObjectTypeInfo_ForEachVariable_BSScriptObjectTypeInfo_2 {
// Appends the name of one member variable to the array the builder holds.
// src: PDB 1.10.155 (BSTArray<BSFixedString, BSScrapArrayAllocator>::Add)
void BSTArray_BSFixedString_BSScrapArrayAllocator_Add_BGSAnimationSubGraphDataSingleton(void* apArray, const void* apVariable);

// src: PDB 1.10.155 (BSScript::ObjectTypeInfo::LinkValidState)
enum LinkValidState
{
    kNotLinked = 0,
    kCurrentlyLinking = 1,
    kLinkedInvalid = 2,
    kLinkedValid = 3
};

// src: PDB 1.10.155 (BSScript::ObjectTypeInfo::ParentTraversalOrder)
enum ParentTraversalOrder
{
    kParentsFirst = 0,
    kThisTypeOnly = 1,
    kParentsLast = 2
};

// One member variable of a script type: its name and its value.  src: PDB 1.10.155
struct VariableInfo
{
    void* pName;  // 0x00
    void* unk08;  // 0x08
    void* unk10;  // 0x10
};

// Collects the names of a type's member variables into an array.  src: PDB 1.10.155
struct MemberArrayBuilderFunctor
{
    int32_t operator()(VariableInfo* apVariable, uint32_t auiUserFlags)
    {
        (void)auiUserFlags;
        BSTArray_BSFixedString_BSScrapArrayAllocator_Add_BGSAnimationSubGraphDataSingleton(this, apVariable);
        return 1;
    }

    void* pMemberVariableArray;  // 0x00
};

// A script object type: the fields this visitor reads.  src: PDB 1.10.155
class ObjectTypeInfo
{
public:
    // Hands every member variable of this type to the builder, and the parent type's
    // variables before or after this type's own.
    int32_t ForEachVariable(MemberArrayBuilderFunctor* apFunctor, ParentTraversalOrder aeTraverseParents);

    int32_t unk00;
    int32_t unk04;
    int32_t unk08;
    int32_t unk0C;
    int32_t unk10;
    int32_t unk14;
    ObjectTypeInfo* pParentTypeInfo;  // 0x18
    int32_t unk20;
    int32_t unk24;
    int32_t unk28;
    int32_t unk2C;
    int32_t unk30;
    int32_t unk34;
    int32_t unk38;
    int32_t unk3C;
    uint32_t eLinkedValid : 2;             // 0x40: LinkValidState
    uint32_t bUnk2 : 1;
    uint32_t uiUserFlagCount : 5;          // the user flag words stored before the variables
    uint32_t uiVariableCount : 10;
    uint32_t uiVariableUserFlagCount : 6;  // user flag bits declared per variable
    int32_t unk44;
    int32_t unk48;
    int32_t unk4C;
    uint64_t* pData;  // 0x50: the user flag words, then the variables
};

int32_t ObjectTypeInfo::ForEachVariable(MemberArrayBuilderFunctor* apFunctor, ParentTraversalOrder aeTraverseParents)
{
    int32_t iResult = 1;  // ForEachResult: keep going

    if (eLinkedValid == kLinkedValid)
    {
        if (aeTraverseParents == kParentsFirst && pParentTypeInfo != nullptr)
            iResult = pParentTypeInfo->ForEachVariable(apFunctor, kParentsFirst);

        VariableInfo* pVariable = (VariableInfo*)&pData[uiUserFlagCount];
        VariableInfo* pEnd = pVariable + uiVariableCount;
        uint64_t* pUserFlagWord = pData;
        uint64_t uiFlagSlot = 0;

        for (; pVariable != pEnd; ++pVariable)
        {
            if (iResult != 1)
                break;

            uint32_t uiUserFlags = 0;
            if (uiVariableUserFlagCount > 0)
            {
                uint64_t uiBits;

                if (uiVariableUserFlagCount < 0x20)
                {
                    uint64_t uiSum = uiFlagSlot + uiVariableUserFlagCount;
                    uiBits = pUserFlagWord[0] >> uiFlagSlot;
                    if (uiSum > 0x40)
                        uiBits |= pUserFlagWord[1] << (0x40 - uiFlagSlot);
                    pUserFlagWord += uiSum >> 6;
                    uiFlagSlot = uiSum & 0x3F;
                    uiUserFlags = (uint32_t)uiBits & ((1u << uiVariableUserFlagCount) - 1);
                }
                else
                {
                    uint64_t uiSum = uiFlagSlot + 32;
                    uiBits = pUserFlagWord[0] >> uiFlagSlot;
                    if (uiSum > 0x40)
                        uiBits |= pUserFlagWord[1] << (0x40 - uiFlagSlot);
                    pUserFlagWord += uiSum >> 6;
                    uiFlagSlot = uiSum & 0x3F;
                    uiUserFlags = (uint32_t)uiBits;
                }
            }

            iResult = apFunctor->operator()(pVariable, uiUserFlags);
        }

        if (aeTraverseParents == kParentsLast && pParentTypeInfo != nullptr && iResult == 1)
            iResult = pParentTypeInfo->ForEachVariable(apFunctor, kParentsLast);
    }

    return iResult;
}
}   // namespace ns_BSScript_ObjectTypeInfo_ForEachVariable_BSScriptObjectTypeInfo_2

// @f4 0x1426f8e30
namespace ns_BSScript_ObjectTypeInfo_ForEachVariable_BSScriptObjectTypeInfo_3 {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

namespace BSStringPool { class Entry; }
class BSTSmartPointerIntrusiveRefCount;
template <class T, class Manager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

class BSBitReader {
public:
    BSBitReader(uint64_t* apPtr) : pPtr(apPtr), uiBitOffset(0) {}

    uint64_t Read(uint64_t auiBits)
    {
        uint64_t uiEnd = uiBitOffset + auiBits;
        uint64_t uiValue = *pPtr >> uiBitOffset;
        if (uiEnd > 64)
            uiValue += pPtr[1] << (64 - uiBitOffset);
        uiBitOffset = uiEnd & 63;
        pPtr += uiEnd >> 6;
        return uiValue & ((uint64_t(1) << auiBits) - 1);
    }

private:
    uint64_t* pPtr;
    uint64_t uiBitOffset;
};

namespace BSScript {
class PropertyGroupInfo;
class IComplexType;

class TypeInfo {
    IComplexType* pComplexType;
};

class IComplexType {
public:
    virtual ~IComplexType();
    unsigned int uiRefCount;
};

namespace {
struct MemberHashBuilderFunctor;
}

class ObjectTypeInfo : public IComplexType {
public:
    enum ParentTraversalOrder { kParentsFirst, kNoParents, kParentsLast };

    template <class F>
    BSContainer::ForEachResult ForEachVariable(F& arFunctor, ParentTraversalOrder aeTraverseParents) const;

private:
    struct VariableInfo {
        BSFixedString sName;
        TypeInfo kType;
        bool bConst;    // name is a guess: passed straight to the functor
    };

    struct NamedStateInfo {
        BSFixedString sName;
        unsigned int uiFunctionCount : 9;
        unsigned int uiFunctionOffset : 23;
    };

    BSFixedString sName;
    BSTSmartPointer<ObjectTypeInfo> pParentTypeInfo;
    BSFixedString sDocString;
    BSTArray<BSTSmartPointer<PropertyGroupInfo> > kPropertyGroups;
    unsigned int eLinkedValid : 2;
    unsigned int bConst : 1;
    unsigned int uiUserFlagCount : 5;
    unsigned int uiVariableCount : 10;
    unsigned int uiVariableUserFlagCount : 6;
    unsigned int uiInitialValueCount : 10;
    unsigned int uiPropertyCount : 10;
    unsigned int uiStaticFunctionCount : 9;
    unsigned int uiEmptyStateMemberFunctionCount : 11;
    unsigned int uiNamedStateCount : 7;
    void* pData;
};

}

// BSScript::`anonymous namespace'::MemberHashBuilderFunctor::operator()
BSContainer::ForEachResult BSScript_MemberHashBuilderFunctor_operator_call(BSScript::MemberHashBuilderFunctor& arFunctor, const BSFixedString& asName,
    const BSScript::TypeInfo& aType, uint32_t auiUserFlags, bool abConst);

namespace BSScript {
// src: PC_PDB_2019 0x1426f8e30
template <class F>
BSContainer::ForEachResult ObjectTypeInfo::ForEachVariable(
    F& arFunctor, ParentTraversalOrder aeTraverseParents) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (eLinkedValid == 3) {
        if (aeTraverseParents == kParentsFirst && pParentTypeInfo.pPtr)
            result = pParentTypeInfo.pPtr->ForEachVariable(arFunctor, kParentsFirst);

        const size_t flagOffset = sizeof(void*) * uiUserFlagCount + sizeof(VariableInfo) * uiVariableCount
            + 24 * size_t(uiInitialValueCount) + 72 * size_t(uiPropertyCount)
            + sizeof(void*) * uiStaticFunctionCount + sizeof(void*) * uiEmptyStateMemberFunctionCount
            + sizeof(NamedStateInfo) * uiNamedStateCount;
        BSBitReader kReader(reinterpret_cast<uint64_t*>(static_cast<char*>(pData) + flagOffset));
        const VariableInfo* var = reinterpret_cast<const VariableInfo*>(
            static_cast<const char*>(pData) + sizeof(void*) * uiUserFlagCount);
        const VariableInfo* end = var + uiVariableCount;
        for (; var != end && result == BSContainer::kContinue; ++var) {
            uint32_t uiUserFlags = 0;
            if (uiVariableUserFlagCount > 0) {
                if (uiVariableUserFlagCount < 32) {
                    const uint64_t uiBits = uiVariableUserFlagCount;
                    uiUserFlags = (uint32_t)kReader.Read(uiBits);
                } else {
                    uiUserFlags = (uint32_t)kReader.Read(32);
                }
            }
            result = BSScript_MemberHashBuilderFunctor_operator_call(arFunctor, var->sName, var->kType, uiUserFlags, var->bConst);
        }

        if (aeTraverseParents == kParentsLast && pParentTypeInfo.pPtr && result == BSContainer::kContinue)
            result = pParentTypeInfo.pPtr->ForEachVariable(arFunctor, kParentsLast);
    }
    return result;
}

template BSContainer::ForEachResult ObjectTypeInfo::ForEachVariable(
    MemberHashBuilderFunctor&, ParentTraversalOrder) const;
}
}   // namespace ns_BSScript_ObjectTypeInfo_ForEachVariable_BSScriptObjectTypeInfo_3

// @f4 0x1426f9030
namespace ns_BSTScatterTableKernel_GetAt_BSScriptObjectTypeInfo {
struct TableEntry {
    void* key;
    uint32_t value;
    TableEntry* next;
};

struct Table {
    uint32_t field_00;
    uint32_t size;
    uint64_t field_08;
    TableEntry* end;
};

// Looks up a key in a chained table and copies the found value out.
bool BSTScatterTableKernel_GetAt_BSScriptObjectTypeInfo(Table* table, TableEntry* entries, uint32_t hash, void** key, uint32_t* result)
{
    TableEntry* found = 0;
    if (entries) {
        TableEntry* node = &entries[(table->size - 1) & hash];
        if (node && node->next) {
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node && node != table->end);
        }
    }
    bool hit = found != 0;
    if (hit) {
        *result = found->value;
    }
    return hit;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSScriptObjectTypeInfo

// @f4 0x1426f90a0
namespace ns_BSTScatterTableKernel_GetAt_BSScriptObjectTypeInfo_2 {
struct BucketNode {
    unsigned long long key;                   // +0x00
    unsigned long long value;                 // +0x08
    BucketNode* next;                         // +0x10
};

struct HashMapCtl {
    unsigned int f0;                          // +0x00
    unsigned int bucketCount;                 // +0x04
    unsigned int pad0;                        // +0x08
    unsigned int pad1;                        // +0x0c
    BucketNode* end;                          // +0x10
};

bool BSTScatterTableKernel_GetAt_BSScriptObjectTypeInfo_2(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSScriptObjectTypeInfo_2

// @f4 0x1426f9110
namespace ns_BSScript_ObjectTypeInfo_LinearSearch {
extern "C" char* BSFixedString_QString(void* self);
extern "C" int (__cdecl* imp_stricmp)(const char*, const char*);

extern "C" void* BSScript_ObjectTypeInfo_LinearSearch(void* a, uint64_t* begin, uint32_t count, const char* name)
{
    uint64_t* end = begin + count;
    uint64_t* it = begin;
    void* result = nullptr;
    while (it != end && result == nullptr) {
        uint64_t val = *it & 0xfffffffffffffffeULL;
        char* str = BSFixedString_QString(&val);
        if (imp_stricmp(str, name) == 0) {
            result = it;
        }
        ++it;
    }
    return result;
}
}   // namespace ns_BSScript_ObjectTypeInfo_LinearSearch

// @f4 0x1426f9190
namespace ns_BSScript_ErrorLogger_PostError_char_1024 {
extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable_2;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor_void(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_char_1024(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable_2;
    message.lambda = lambda;
    BSFixedString_ctor_void(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_1024

// @f4 0x1426f9210
namespace ns_QuickSort_BSFixedString_lambda_6288de46_BSTArrayHeapAllocator {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_BSScriptObjectTypeInfo(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_BSScriptObjectTypeInfo(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_BSFixedString_lambda_6288de46_BSTArrayHeapAllocator(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_BSScriptObjectTypeInfo(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_BSScriptObjectTypeInfo(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_BSScriptObjectTypeInfo(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace ns_QuickSort_BSFixedString_lambda_6288de46_BSTArrayHeapAllocator

// @f4 0x1426f9450
namespace ns_BSScript_ObjectTypeInfo_QuickSortRecursive_BSScript_ObjectTypeInfo_PropertyInfo_u_int {
extern char const* BSFixedString_QString(BSFixedString const* self);
extern void BSSwap_BSScript_ObjectTypeInfo_PropertyInfo(void* at1, void* at2);

namespace BSScript {
class ObjectTypeInfo {
public:
    struct PropertyInfo {
        BSFixedString name;
        char info[64];
    };

private:
    template <class T> void QuickSortRecursive(T* apBase, unsigned auiCount);
};

template <>
// src: PC_PDB_2019 0x1426f9450
void ObjectTypeInfo::QuickSortRecursive(PropertyInfo* apBase, unsigned auiCount)
{
    if (auiCount == 2) {
        const char* left = BSFixedString_QString(&apBase[0].name);
        const char* right = BSFixedString_QString(&apBase[1].name);
        if (_stricmp(left, right) > 0)
            BSSwap_BSScript_ObjectTypeInfo_PropertyInfo(apBase, apBase + 1);
        return;
    }
    int midpoint = static_cast<int>(auiCount / 2);

    const char* pivot = BSFixedString_QString(&apBase[midpoint].name);
    BSSwap_BSScript_ObjectTypeInfo_PropertyInfo(apBase, &apBase[midpoint]);
    PropertyInfo* left = apBase + 1;
    PropertyInfo* right = apBase + auiCount - 1;
    for (;;) {
        while (_stricmp(pivot, BSFixedString_QString(&right->name)) < 0)
            --right;
        while (left < right && _stricmp(pivot, BSFixedString_QString(&left->name)) > 0)
            ++left;
        if (left >= right)
            break;
        BSSwap_BSScript_ObjectTypeInfo_PropertyInfo(left, right);
    }
    BSSwap_BSScript_ObjectTypeInfo_PropertyInfo(apBase, right);
    unsigned partition = static_cast<unsigned>(right - apBase);
    if (partition >= 2)
        QuickSortRecursive(apBase, partition);
    if (auiCount - partition > 2)
        QuickSortRecursive(apBase + partition + 1, auiCount - partition - 1);
}
}
}   // namespace ns_BSScript_ObjectTypeInfo_QuickSortRecursive_BSScript_ObjectTypeInfo_PropertyInfo_u_int

// @f4 0x1426f97c0
namespace ns_BSScript_ObjectTypeInfo_QuickSortRecursive_BSScriptObjectTypeInfo {
struct ScriptName;
extern const char *BSFixedString_QString(const ScriptName *name);
namespace BSScript {
struct IFunction {
  virtual ~IFunction();
  virtual const ScriptName &GetName() const;
  long references;
  const char *name() const { return BSFixedString_QString(&GetName()); }
  void release() {
    if (_InterlockedDecrement(&references) == 0)
      delete this;
  }
};
} // namespace BSScript
struct FunctionRef {
  BSScript::IFunction *ptr;
  FunctionRef(FunctionRef &&other) : ptr(other.ptr) { other.ptr = 0; }
  FunctionRef &operator=(FunctionRef &&other) {
    if (ptr != other.ptr) {
      BSScript::IFunction *previous = ptr;
      ptr = other.ptr;
      other.ptr = previous;
    }
    return *this;
  }
  ~FunctionRef() {
    if (ptr)
      ptr->release();
  }
  void swap(FunctionRef &rhs) {
    FunctionRef saved(std::move(rhs));
    rhs = std::move(*this);
    *this = std::move(saved);
  }
};
struct ScriptFunctionSorter;
void BSScript_ObjectTypeInfo_QuickSortRecursive(ScriptFunctionSorter *sorter, FunctionRef *first,
                   unsigned int count) {
  if (count == 2) {
    const char *left = first[0].ptr->name();
    const char *right = first[1].ptr->name();
    if (_stricmp(left, right) > 0)
      first[0].swap(first[1]);
    return;
  }
  int midpoint = static_cast<int>(count / 2);
  FunctionRef *middle = first + midpoint;
  const char *pivot = middle->ptr->name();
  first->swap(*middle);
  FunctionRef *left = first + 1;
  FunctionRef *right = first + count - 1;
  for (;;) {
    while (_stricmp(pivot, right->ptr->name()) < 0)
      --right;
    while (left < right && _stricmp(pivot, left->ptr->name()) > 0)
      ++left;
    if (left >= right)
      break;
    left->swap(*right);
  }
  first->swap(*right);
  unsigned int partition = static_cast<unsigned int>(right - first);
  if (partition >= 2)
    BSScript_ObjectTypeInfo_QuickSortRecursive(sorter, first, partition);
  if (count - partition > 2)
    BSScript_ObjectTypeInfo_QuickSortRecursive(sorter, first + partition + 1, count - partition - 1);
}
}   // namespace ns_BSScript_ObjectTypeInfo_QuickSortRecursive_BSScriptObjectTypeInfo

// @f4 0x1426f9a50
namespace ns_BSTScatterTableKernel_SetAt_BSScriptObjectTypeInfo {
struct FixedStr {
    void* pData;
};

extern "C" {
void BSFixedString_ctor_BSFixedString(FixedStr* dst, const FixedStr* src);
}

struct ScatterEntry;
extern "C" void BSTScatterTableKernel_ConstructEntry_BSScriptObjectTypeInfo(ScatterEntry* dst, ScatterEntry* next, const FixedStr* key, const uint32_t* value);

struct ScatterEntry {
    FixedStr key;
    uint32_t value;
    ScatterEntry* next;

    ScatterEntry(ScatterEntry* nextEntry, const FixedStr& newKey, const uint32_t& newValue) {
        BSFixedString_ctor_BSFixedString(&key, &newKey);
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSScriptObjectTypeInfo(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const FixedStr* key, const uint32_t* value);
};

// src: PC_PDB_2019 0x1426f9a50
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const FixedStr* key, const uint32_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSScriptObjectTypeInfo(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, entry->key.pData, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_BSScriptObjectTypeInfo(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_BSScriptObjectTypeInfo(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSScriptObjectTypeInfo

// @f4 0x1426f9bc0
namespace ns_BSTScatterTableBase_SetAtImpl_BSScriptObjectTypeInfo {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_BSScriptObjectTypeInfo(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSScriptObjectTypeInfo(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSScriptObjectTypeInfo(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSScriptObjectTypeInfo(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BSScriptObjectTypeInfo(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSScriptObjectTypeInfo

// @f4 0x1426f9e20
namespace ns_BSScript_MemberArrayBuilderFunctor_ctor {
class BSScrapArrayAllocator {
public:
    const void* vtable;
    void* owner;
    uint32_t scratch;
};

struct BSScrapArray {
    BSScrapArrayAllocator allocator;
    uint32_t size;
    uint32_t capacity;
};

void BSTArrayBase_ctor(void* arrayBase);

void BSTArrayBase_InitialReserve(void* arrayBase, BSTArrayBase::IAllocatorFunctor* functor, uint32_t capacity, uint32_t itemSize);

void* BSScript_MemberArrayBuilderFunctor_ctor(BSScrapArray* array, uint32_t capacity)
{
    array->allocator.vtable = 0;
    array->allocator.owner = 0;
    array->allocator.scratch = 0;

    BSTArrayBase_ctor(&array->size);

    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    BSTArrayBase::IAllocatorFunctor* baseFunctor = &functor;
    BSTArrayBase_InitialReserve(&array->size, baseFunctor, capacity, 8);
    return array;
}
}   // namespace ns_BSScript_MemberArrayBuilderFunctor_ctor

// @f4 0x1426f9ea0
namespace ns_BSScript_ObjectTypeInfo_NamedStateInfo_ctor_BSScript_ObjectTypeInfo_NamedStateInfo {
struct Object_1426f9f70 {
    char head[8];
    char value[1];  // 08
};
struct Bits {
    uint32_t low : 9;
    uint32_t high : 23;
};
struct Object_1426f9ea0 {
    char head[8];
    Bits bits;  // 08
};
void BSFixedString_ctor_BSFixedString(Object_1426f9f70* object);

// Copy-constructs the object: its head through BSFixedString_ctor_BSFixedString, then both bit fields at +8.
Object_1426f9ea0* BSScript_ObjectTypeInfo_NamedStateInfo_ctor_BSScript_ObjectTypeInfo_NamedStateInfo(Object_1426f9ea0* object, const Object_1426f9ea0* other)
{
    BSFixedString_ctor_BSFixedString(reinterpret_cast<Object_1426f9f70*>(object));
    object->bits.low = other->bits.low;
    object->bits.high = other->bits.high;
    return object;
}
}   // namespace ns_BSScript_ObjectTypeInfo_NamedStateInfo_ctor_BSScript_ObjectTypeInfo_NamedStateInfo

// @f4 0x1426f9ef0
namespace ns_BSScript_ObjectTypeInfo_NamedStateInfo_ctor_void {
void BSFixedString_ctor_void(void* apThis);

void* BSScript_ObjectTypeInfo_NamedStateInfo_ctor_void(void* apThis)
{
	BSFixedString_ctor_void(apThis);
	return apThis;
}
}   // namespace ns_BSScript_ObjectTypeInfo_NamedStateInfo_ctor_void

// @f4 0x1426f9f10
namespace ns_BSScript_PropertyGroupInfo_ctor {
extern "C" void BSFixedString_ctor_BSFixedString(void* self, void* src);
extern "C" void BSTArrayHeapAllocator_ctor(void* self);
extern "C" void BSTArrayBase_ctor(void* self);

struct Cls {
    uint32_t unk00;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
};

extern "C" Cls* BSScript_PropertyGroupInfo_ctor(Cls* self, void* a2, void* a3, uint32_t a4)
{
    self->unk00 = 0;
    BSFixedString_ctor_BSFixedString(&self->unk08, a2);
    BSFixedString_ctor_BSFixedString(&self->unk10, a3);
    self->unk18 = a4;
    BSTArrayHeapAllocator_ctor(&self->unk20);
    BSTArrayBase_ctor(&self->unk30);
    return self;
}
}   // namespace ns_BSScript_PropertyGroupInfo_ctor

// @f4 0x1426f9f70
namespace ns_BSScript_ObjectTypeInfo_PropertyInfo_ctor_BSScript_ObjectTypeInfo_PropertyInfo {
struct Object_1426f9f70 {
    char head[8];
    char value[1];  // 08
};
void BSFixedString_ctor_BSFixedString(Object_1426f9f70* object);
void BSScript_PropertyTypeInfo_ctor_BSScript_PropertyTypeInfo(void* value, void* source);

// Copy-constructs the object: its head through BSFixedString_ctor_BSFixedString, its value at +8 through BSScript_PropertyTypeInfo_ctor_BSScript_PropertyTypeInfo.
Object_1426f9f70* BSScript_ObjectTypeInfo_PropertyInfo_ctor_BSScript_ObjectTypeInfo_PropertyInfo(Object_1426f9f70* object, Object_1426f9f70* other)
{
    BSFixedString_ctor_BSFixedString(object);
    BSScript_PropertyTypeInfo_ctor_BSScript_PropertyTypeInfo(object->value, other->value);
    return object;
}
}   // namespace ns_BSScript_ObjectTypeInfo_PropertyInfo_ctor_BSScript_ObjectTypeInfo_PropertyInfo

// @f4 0x1426f9fa0
namespace ns_BSScript_ObjectTypeInfo_PropertyInfo_ctor_void {
// BSScript_ObjectTypeInfo_PropertyInfo_ctor_void: runs BSFixedString_ctor_void on itself and BSScript_PropertyTypeInfo_ctor_void on its part at +0x08; returns itself.
// src: reasoned (name unknown)
struct Part {
    uint64_t unk00;  // 00

    void BSScript_PropertyTypeInfo_ctor_void();
};

struct Object {
    uint64_t unk00;  // 00
    Part part;  // 08

    void BSFixedString_ctor_void();
    Object* BSScript_ObjectTypeInfo_PropertyInfo_ctor_void();
};

Object* Object::BSScript_ObjectTypeInfo_PropertyInfo_ctor_void()
{
    BSFixedString_ctor_void();
    part.BSScript_PropertyTypeInfo_ctor_void();
    return this;
}
}   // namespace ns_BSScript_ObjectTypeInfo_PropertyInfo_ctor_void

// @f4 0x1426f9fc0
namespace ns_BSScript_PropertyTypeInfo_ctor_BSScript_PropertyTypeInfo {
void BSFixedString_ctor_BSFixedString(BSFixedString* string, const BSFixedString* other);

struct SharedRefObject {
    void* vtable;
    volatile long refCount;
};

class FixedStringRecord
{
public:
    FixedStringRecord(const FixedStringRecord& other);

    BSFixedString name;      // 00
    BSFixedString path;      // 08
    uint64_t value10;        // 10
    uint32_t value18;        // 18
    SharedRefObject* first;  // 20
    SharedRefObject* second; // 28
    uint32_t value30;        // 30
    uint32_t value34;        // 34
    BSFixedString extra;     // 38
};

// src: reasoned name (copy constructor: copies the strings and adds references to both shared objects)
FixedStringRecord::FixedStringRecord(const FixedStringRecord& other)
{
    BSFixedString_ctor_BSFixedString(&name, &other.name);
    BSFixedString_ctor_BSFixedString(&path, &other.path);
    value10 = other.value10;
    value18 = other.value18;
    first = other.first;
    if (other.first) {
        _InterlockedIncrement(&other.first->refCount);
    }
    second = other.second;
    if (other.second) {
        _InterlockedIncrement(&other.second->refCount);
    }
    value30 = other.value30;
    value34 = other.value34;
    BSFixedString_ctor_BSFixedString(&extra, &other.extra);
}
}   // namespace ns_BSScript_PropertyTypeInfo_ctor_BSScript_PropertyTypeInfo

// @f4 0x1426fa070
namespace ns_BSScript_ObjectTypeInfo_UserFlagInfo_ctor {
struct Object {
    char head[8];
    char value[1];  // 08
};
void BSFixedString_ctor_BSFixedString(Object* object);

// Constructs the object (when there is one) through BSFixedString_ctor_BSFixedString, then sets the flag bit in its first word.
Object* BSScript_ObjectTypeInfo_UserFlagInfo_ctor(Object* object, void* other, bool flag)
{
    if (object) {
        BSFixedString_ctor_BSFixedString(object);
    }
    *reinterpret_cast<uint64_t*>(object->head) |= static_cast<uint8_t>(flag);
    return object;
}
}   // namespace ns_BSScript_ObjectTypeInfo_UserFlagInfo_ctor

// @f4 0x1426fa0a0
namespace ns_BSScript_ObjectTypeInfo_VariableInfo_ctor_BSScript_ObjectTypeInfo_VariableInfo {
extern "C" void BSFixedString_ctor_BSFixedString(void* self, const void* other);

struct BSFixedString {
    void* unk00;
    uint64_t unk08;
    uint8_t unk10;
};

extern "C" BSFixedString* BSScript_ObjectTypeInfo_VariableInfo_ctor_BSScript_ObjectTypeInfo_VariableInfo(BSFixedString* self, const BSFixedString* other)
{
    BSFixedString_ctor_BSFixedString(self, other);
    self->unk08 = other->unk08;
    self->unk10 = other->unk10;
    return self;
}
}   // namespace ns_BSScript_ObjectTypeInfo_VariableInfo_ctor_BSScript_ObjectTypeInfo_VariableInfo

// @f4 0x1426fa0e0
namespace ns_BSScript_ObjectTypeInfo_VariableInfo_ctor_void {
uint64_t BSFixedString_ctor_void();

uint64_t BSScript_ObjectTypeInfo_VariableInfo_ctor_void(uint64_t arg1)
{
    BSFixedString_ctor_void();
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 0;
    return arg1;
}
}   // namespace ns_BSScript_ObjectTypeInfo_VariableInfo_ctor_void

// @f4 0x1426fa190
namespace ns_BSScript_MemberArrayBuilderFunctor_dtor {
extern void BSFixedString_dtor(void* elem);
extern void BSScrapArrayAllocator_Deallocate(void* self);
extern void BSTArrayBase_dtor(void* base);

void BSScript_MemberArrayBuilderFunctor_dtor(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* data = *reinterpret_cast<uint8_t**>(base + 0x8);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(base + 0x18);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSFixedString_dtor(data);
                data += 0x8;
                --n;
            } while (n != 0);
        }
        BSScrapArrayAllocator_Deallocate(self);
        *reinterpret_cast<uint32_t*>(base + 0x18) = 0;
    }
    BSTArrayBase_dtor(base + 0x18);
}
}   // namespace ns_BSScript_MemberArrayBuilderFunctor_dtor

// @f4 0x1426fa2c0
namespace ns_BSTSmartPointer_operator_assign_BSScript_IFunction {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_operator_assign_BSScript_IFunction(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_operator_assign_BSScript_IFunction(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSScript_IFunction

// @f4 0x1426fa300
namespace ns_BSTSmartPointer_operator_assign_BSScript_ObjectTypeInfo {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_operator_assign_BSScript_ObjectTypeInfo(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_operator_assign_BSScript_ObjectTypeInfo(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSScript_ObjectTypeInfo

// @f4 0x1426fa360
namespace ns_BSTSmartPointer_operator_assign_BSScript_PropertyGroupInfo {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSScript_PropertyGroupInfo_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void** BSTSmartPointer_operator_assign_BSScript_PropertyGroupInfo(void** self, long* rhs) {
    long* old = static_cast<long*>(*self);
    if (rhs != old) {
        if (rhs != nullptr) {
            _InterlockedIncrement(rhs);
        }
        *self = rhs;
        if (old != nullptr && _InterlockedDecrement(old) == 0) {
            BSScript_PropertyGroupInfo_dtor(old);
            HeapFree(old);
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSScript_PropertyGroupInfo

// @f4 0x1426fa3d0
namespace ns_BSScript_ObjectTypeInfo_NamedStateInfo_operator_assign {
struct Object_1426fa430 {
    char head[8];
    char value[1];  // 08
};
struct Bits {
    uint32_t low : 9;
    uint32_t high : 23;
};
struct Object_1426fa3d0 {
    char head[8];
    Bits bits;  // 08
};
void BSFixedString_operator_assign_BSFixedString(Object_1426fa430* object);

// Copy-constructs the object: its head through BSFixedString_operator_assign_BSFixedString, then both bit fields at +8.
Object_1426fa3d0* BSScript_ObjectTypeInfo_NamedStateInfo_operator_assign(Object_1426fa3d0* object, const Object_1426fa3d0* other)
{
    BSFixedString_operator_assign_BSFixedString(reinterpret_cast<Object_1426fa430*>(object));
    object->bits.low = other->bits.low;
    object->bits.high = other->bits.high;
    return object;
}
}   // namespace ns_BSScript_ObjectTypeInfo_NamedStateInfo_operator_assign

// @f4 0x1426fa430
namespace ns_BSScript_ObjectTypeInfo_PropertyInfo_operator_assign {
struct Object_1426fa430 {
    char head[8];
    char value[1];  // 08
};
void BSFixedString_operator_assign_BSFixedString(Object_1426fa430* object);
void BSScript_PropertyTypeInfo_operator_assign(void* value, void* source);

// Copy-constructs the object: its head through BSFixedString_operator_assign_BSFixedString, its value at +8 through BSScript_PropertyTypeInfo_operator_assign.
Object_1426fa430* BSScript_ObjectTypeInfo_PropertyInfo_operator_assign(Object_1426fa430* object, Object_1426fa430* other)
{
    BSFixedString_operator_assign_BSFixedString(object);
    BSScript_PropertyTypeInfo_operator_assign(object->value, other->value);
    return object;
}
}   // namespace ns_BSScript_ObjectTypeInfo_PropertyInfo_operator_assign

// @f4 0x1426fa460
namespace ns_BSScript_ObjectTypeInfo_VariableInfo_operator_assign {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned char u10;
};

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned char u10;
};

void BSFixedString_operator_assign_BSFixedString();

Object* BSScript_ObjectTypeInfo_VariableInfo_operator_assign(Object* apThis, Arg1* apArg1)
{
	BSFixedString_operator_assign_BSFixedString();
	apThis->u8 = apArg1->u8;
	apThis->u10 = (unsigned char)apArg1->u10;
	return apThis;
}
}   // namespace ns_BSScript_ObjectTypeInfo_VariableInfo_operator_assign

// @f4 0x1426fa6b0
namespace ns_BSScript_MemberArrayBuilderFunctor_operator_call {
void BSTArray_BSFixedString_BSScrapArrayAllocator_Add_BGSAnimationSubGraphDataSingleton();

int BSScript_MemberArrayBuilderFunctor_operator_call()
{
    BSTArray_BSFixedString_BSScrapArrayAllocator_Add_BGSAnimationSubGraphDataSingleton();
    return 1;
}
}   // namespace ns_BSScript_MemberArrayBuilderFunctor_operator_call

// @f4 0x1426fa6d0
namespace ns_BSScript_MemberHashBuilderFunctor_operator_call {
// BSScript_MemberHashBuilderFunctor_operator_call: assigns the key the next sequential id and inserts the pair into the owner's
// hash table, growing the table until the insert succeeds. Returns 1.

struct IdHash
{
    unsigned int value;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(IdHash* a_out, void* a_key, unsigned int a_seed);

struct IdTable
{
    bool BSTScatterTableKernel_SetAt_BSScriptObjectTypeInfo(void* a_entries, unsigned int a_hash, void** a_key, unsigned int* a_value, void** a_slot);
    void BSTScatterTableBase_Rehash_BSScriptObjectTypeInfo();

    unsigned char pad00[0x20];
    void* entries;
};

struct IdTableOwner
{
    void* unk00;
    IdTable table;
};

struct IdAssigner
{
    unsigned int BSScript_MemberHashBuilderFunctor_operator_call(void** a_key);

    IdTableOwner* owner;
    unsigned int nextID;
};

struct PendingInsert
{
    unsigned int id;
    IdHash hash;
    unsigned long long unused;
};

unsigned int IdAssigner::BSScript_MemberHashBuilderFunctor_operator_call(void** a_key)
{
    PendingInsert pending;
    pending.id = nextID;
    nextID = pending.id + 1;
    IdTable* table = &owner->table;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&pending.hash, *a_key, 0);
    unsigned int hashValue = pending.hash.value;
    void* slot;
    while (!table->BSTScatterTableKernel_SetAt_BSScriptObjectTypeInfo(table->entries, hashValue, a_key, &pending.id, &slot)) {
        table->BSTScatterTableBase_Rehash_BSScriptObjectTypeInfo();
    }
    return 1;
}
}   // namespace ns_BSScript_MemberHashBuilderFunctor_operator_call

// @f4 0x1426fa780
namespace ns_BSTSmartPointer_scalar_deleting_dtor_BSScriptObjectTypeInfo {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTSmartPointer_scalar_deleting_dtor_BSScriptObjectTypeInfo(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_scalar_deleting_dtor_BSScriptObjectTypeInfo

// @f4 0x1426fa7f0
namespace ns_BSScript_ObjectTypeInfo_InitialValueInfo_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_Variable_Cleanup(void*, int);

void* BSScript_ObjectTypeInfo_InitialValueInfo_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_Variable_Cleanup((char*)apArg1 + 8, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_ObjectTypeInfo_InitialValueInfo_scalar_deleting_dtor

// @f4 0x1426fa850
namespace ns_BSScript_ObjectTypeInfo_NamedStateInfo_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSScript_ObjectTypeInfo_NamedStateInfo_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSFixedString_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_ObjectTypeInfo_NamedStateInfo_scalar_deleting_dtor

// @f4 0x1426fa8b0
namespace ns_BSScript_ObjectTypeInfo_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_ObjectTypeInfo_dtor(void*, int);

void* BSScript_ObjectTypeInfo_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_ObjectTypeInfo_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_ObjectTypeInfo_scalar_deleting_dtor

// @f4 0x1426fa910
namespace ns_BSScript_ObjectTypeInfo_PropertyInfo_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_ObjectTypeInfo_PropertyInfo_dtor(void*, int);

void* BSScript_ObjectTypeInfo_PropertyInfo_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_ObjectTypeInfo_PropertyInfo_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_ObjectTypeInfo_PropertyInfo_scalar_deleting_dtor

// @f4 0x1426fa970
namespace ns_BSScript_ObjectTypeInfo_UnlinkedNativeFunction_scalar_deleting_dtor {
// Releases a held reference-counted object and optionally frees the holder.

extern MemoryManager MemoryManager_Instance_cbuffer;

struct RefCountedObject
{
    virtual void DeleteThis(unsigned int a_flags);
    long refCount;
};

struct RefHolder
{
    void* owner;
    RefCountedObject* object;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* a_manager, unsigned int* a_state);

RefHolder* BSScript_ObjectTypeInfo_UnlinkedNativeFunction_scalar_deleting_dtor(RefHolder* a_this, unsigned int a_flags)
{
    RefCountedObject* object = a_this->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0)
        object->DeleteThis(1);
    if (a_flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(a_this, false);
    }
    return a_this;
}
}   // namespace ns_BSScript_ObjectTypeInfo_UnlinkedNativeFunction_scalar_deleting_dtor

// @f4 0x1426fa9e0
namespace ns_BSScript_ObjectTypeInfo_UserFlagInfo_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap's start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* heap, int32_t* state);  // starts the heap on first use

// A pooled, reference-counted string.  src: modding community
class BSFixedString {
public:
    ~BSFixedString();

    uintptr_t data;
};

// An object that starts with a string whose lowest pointer bit is used as a mark.
struct MarkedName {
    BSFixedString name;
};

// Deleting destructor: releases the string and, when bit 0 of flags is set, returns the object's memory to the heap.
void* BSScript_ObjectTypeInfo_UserFlagInfo_scalar_deleting_dtor(MarkedName* object, uint32_t flags)
{
    object->name.data &= ~(uintptr_t)1;
    object->name.~BSFixedString();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSScript_ObjectTypeInfo_UserFlagInfo_scalar_deleting_dtor

// @f4 0x1426faa40
namespace ns_BSScript_ObjectTypeInfo_VariableInfo_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSScript_ObjectTypeInfo_VariableInfo_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSFixedString_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_ObjectTypeInfo_VariableInfo_scalar_deleting_dtor

// @f4 0x1426faaa0
namespace ns_BSTArray_Add_BSScriptObjectTypeInfo {
// The reference count that BSTSmartPointerIntrusiveRefCount uses.  src: modding community (Buffout 4 PDB)
class BSIntrusiveRefCounted {
public:
    long refCount;
};

namespace BSScript {
// src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class PropertyGroupInfo : public BSIntrusiveRefCounted {
};
}

// The policy of BSTSmartPointer for objects that carry their own count.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* object) { _InterlockedIncrement(&object->refCount); }
};

// A counted reference.  src: modding community (Buffout 4 PDB)
template <class T, template <class> class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other)
        : object(other.object)
    {
        if (other.object) {
            RefManager<T>::Acquire(other.object);
        }
    }

    T* object;
};

typedef BSTSmartPointer<BSScript::PropertyGroupInfo, BSTSmartPointerIntrusiveRefCount> BSScript_PropertyGroupInfoPtr;

// BSTArray<BSTSmartPointer<BSScript::PropertyGroupInfo, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSScript_PropertyGroupInfoPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSScript_PropertyGroupInfoPtr& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t BSScript_PropertyGroupInfoPtrArray::Add(const BSScript_PropertyGroupInfoPtr& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSScript_PropertyGroupInfoPtr));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSScript_PropertyGroupInfoPtr*>(data)[index]) BSScript_PropertyGroupInfoPtr(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSScriptObjectTypeInfo

// @f4 0x1426fab80
namespace ns_BSTArray_AddUninitialized_BSScriptObjectTypeInfo {
struct BSTSmartPointerBSScript_PropertyGroupInfoBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BSScript::PropertyGroupInfo,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<BSScript::PropertyGroupInfo,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerBSScript_PropertyGroupInfoBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerBSScript_PropertyGroupInfoBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<BSScript::PropertyGroupInfo,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSScriptObjectTypeInfo

// @f4 0x1426fb010
namespace ns_BSTScatterTableKernel_ConstructEntry_BSScriptObjectTypeInfo {
extern "C" void BSFixedString_ctor_BSFixedString(void* self, const void* other);

struct BSFixedString_1405cf000 {
    void* unk00;
    uint32_t unk08;
    uint32_t pad0c;
    void* unk10;
};

extern "C" void BSTScatterTableKernel_ConstructEntry_BSScriptObjectTypeInfo(BSFixedString_1405cf000* self, void* a2, const void* a3, uint32_t* a4)
{
    if (self == nullptr) {
        return;
    }
    BSFixedString_ctor_BSFixedString(self, a3);
    uint32_t value = *a4;
    self->unk10 = a2;
    self->unk08 = value;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BSScriptObjectTypeInfo

// @f4 0x1426fb360
namespace ns_BSScript_ObjectTypeInfo_FindLinkedEmptyStateMemberFunction_BSScriptObjectTypeInfo {
struct Obj {
    uint8_t unk00[0x40];
    uint32_t f40;
    uint32_t f44;
    uint32_t f48;
    uint32_t unk4C;
    uint64_t* table;
};

extern "C" void* BSScript_ObjectTypeInfo_BinarySearch_BSScriptObjectTypeInfo(Obj* self, uint64_t* slot, uint32_t c, void* arg);

void* target(Obj* self, void* arg) {
    uint64_t a = (self->f44 >> 10) & 0x3FF;
    uint64_t b = (self->f40 >> 8) & 0x3FF;
    uint64_t c = self->f44 & 0x3FF;
    uint64_t d = (self->f44 >> 20) & 0x1FF;
    uint64_t e = (self->f40 >> 3) & 0x1F;
    uint64_t idx = (a * 3 + b + c) * 3 + d + e;
    return BSScript_ObjectTypeInfo_BinarySearch_BSScriptObjectTypeInfo(self, &self->table[idx], self->f48 & 0x7FF, arg);
}
}   // namespace ns_BSScript_ObjectTypeInfo_FindLinkedEmptyStateMemberFunction_BSScriptObjectTypeInfo

// @f4 0x1426fb3e0
namespace ns_BSScript_ObjectTypeInfo_FindLinkedEmptyStateMemberFunction_BSScriptObjectTypeInfo_2 {
struct Obj {
    uint8_t unk00[0x40];
    uint32_t f40;
    uint32_t f44;
    uint32_t f48;
    uint32_t unk4C;
    uint64_t* table;
};

extern "C" void* BSScript_ObjectTypeInfo_BinarySearch_BSScriptObjectTypeInfo(Obj* self, uint64_t* slot, uint32_t c, void* arg);

void* BSScript_ObjectTypeInfo_FindLinkedEmptyStateMemberFunction_BSScriptObjectTypeInfo_2(Obj* self, void* arg) {
    uint64_t a = (self->f44 >> 10) & 0x3FF;
    uint64_t b = (self->f40 >> 8) & 0x3FF;
    uint64_t c = self->f44 & 0x3FF;
    uint64_t d = (self->f44 >> 20) & 0x1FF;
    uint64_t e = (self->f40 >> 3) & 0x1F;
    uint64_t idx = (a * 3 + b + c) * 3 + d + e;
    return BSScript_ObjectTypeInfo_BinarySearch_BSScriptObjectTypeInfo(self, &self->table[idx], self->f48 & 0x7FF, arg);
}
}   // namespace ns_BSScript_ObjectTypeInfo_FindLinkedEmptyStateMemberFunction_BSScriptObjectTypeInfo_2

// @f4 0x1426fb4b0
namespace ns_BSScript_ObjectTypeInfo_FindLinkedState {
namespace BSScript
{
    class IComplexType
    {
    public:
        virtual ~IComplexType();
        uint32_t uiRefCount;
    };

    class ObjectTypeInfo : public IComplexType
    {
    public:
        struct UserFlagInfo { BSFixedString sName; };
        struct VariableInfo { BSFixedString sName; BSFixedString sTypeName; void* pType; };
        struct InitialValueInfo { uint32_t uiVariableIndex; uint32_t uiPad; uint64_t uiType; uint64_t uiValue; };
        struct PropertyInfo { BSFixedString sName; BSFixedString sGroup; BSFixedString sDoc; uint64_t uiInfo[6]; };
        struct StaticFunctionInfo { void* pFunction; };
        struct EmptyStateMemberFunctionInfo { void* pFunction; };
        struct NamedStateInfo
        {
            BSFixedString name;
            uint32_t uiMemberFunctionCount : 9;
            uint32_t uiMemberFunctionOffset : 23;
        };

        const UserFlagInfo* GetUserFlagIter() const { return static_cast<const UserFlagInfo*>(pData); }
        const VariableInfo* GetVariableIter() const { return reinterpret_cast<const VariableInfo*>(GetUserFlagIter() + uiUserFlagCount); }
        const InitialValueInfo* GetInitialValueIter() const { return reinterpret_cast<const InitialValueInfo*>(GetVariableIter() + uiVariableCount); }
        const PropertyInfo* GetPropertyIter() const { return reinterpret_cast<const PropertyInfo*>(GetInitialValueIter() + uiInitialValueCount); }
        const StaticFunctionInfo* GetStaticFunctionIter() const { return reinterpret_cast<const StaticFunctionInfo*>(GetPropertyIter() + uiPropertyCount); }
        const EmptyStateMemberFunctionInfo* GetEmptyStateMemberFunctionIter() const { return reinterpret_cast<const EmptyStateMemberFunctionInfo*>(GetStaticFunctionIter() + uiStaticFunctionCount); }
        const NamedStateInfo* GetNamedStateIter() const { return reinterpret_cast<const NamedStateInfo*>(GetEmptyStateMemberFunctionIter() + uiEmptyStateMemberFunctionCount); }

        const NamedStateInfo* BinarySearch(const NamedStateInfo* apFirst, uint32_t auiCount, const char* aspName) const;
        const NamedStateInfo* FindLinkedState(const char* aspName) const;

        BSFixedString sName;
        void* pParentTypeInfo;
        BSFixedString sDocString;
        BSTArrayHeapAllocator kPropertyGroupsAllocator;
        BSTArrayBase kPropertyGroupsBase;
        uint32_t uiPropertyGroupsPad;
        uint32_t eLinkedValid : 2;
        uint32_t bConst : 1;
        uint32_t uiUserFlagCount : 5;
        uint32_t uiVariableCount : 10;
        uint32_t uiVariableUserFlagCount : 6;
        uint32_t uiInitialValueCount : 10;
        uint32_t uiPropertyCount : 10;
        uint32_t uiStaticFunctionCount : 9;
        uint32_t uiEmptyStateMemberFunctionCount : 11;
        uint32_t uiNamedStateCount : 7;
        uint32_t uiInitialState : 7;
        void* pData;
    };
}

// src: PC_PDB_2019 0x1426fb4b0
const BSScript::ObjectTypeInfo::NamedStateInfo* BSScript::ObjectTypeInfo::FindLinkedState(const char* aspName) const
{
    return BinarySearch(GetNamedStateIter(), uiNamedStateCount, aspName);
}
}   // namespace ns_BSScript_ObjectTypeInfo_FindLinkedState

// @f4 0x1426fb590
namespace ns_BSScript_ObjectTypeInfo_FindLinkedStaticFunction_BSScriptObjectTypeInfo {
struct Obj {
    uint8_t unk00[0x40];
    uint32_t f40;
    uint32_t f44;
    uint32_t f48;
    uint32_t unk4C;
    uint64_t* table;
};

extern "C" void* BSScript_ObjectTypeInfo_BinarySearch_BSScriptObjectTypeInfo(Obj* self, uint64_t* slot, uint32_t d, void* arg);

void* BSScript_ObjectTypeInfo_FindLinkedStaticFunction(Obj* self, void* arg) {
    uint64_t a = (self->f44 >> 10) & 0x3FF;
    uint64_t b = (self->f40 >> 8) & 0x3FF;
    uint64_t e = (self->f40 >> 3) & 0x1F;
    uint64_t c = self->f44 & 0x3FF;
    uint64_t idx = (a * 3 + b + c) * 3 + e;
    return BSScript_ObjectTypeInfo_BinarySearch_BSScriptObjectTypeInfo(self, &self->table[idx], (self->f44 >> 20) & 0x1FF, arg);
}
}   // namespace ns_BSScript_ObjectTypeInfo_FindLinkedStaticFunction_BSScriptObjectTypeInfo

// @f4 0x1426fb600
namespace ns_BSScript_ObjectTypeInfo_FindLinkedStaticFunction_BSScriptObjectTypeInfo_2 {
struct Obj {
    uint8_t unk00[0x40];
    uint32_t f40;
    uint32_t f44;
    uint32_t f48;
    uint32_t unk4C;
    uint64_t* table;
};

extern "C" void* BSScript_ObjectTypeInfo_BinarySearch_BSScriptObjectTypeInfo(Obj* self, uint64_t* slot, uint32_t d, void* arg);

void* target(Obj* self, void* arg) {
    uint64_t a = (self->f44 >> 10) & 0x3FF;
    uint64_t b = (self->f40 >> 8) & 0x3FF;
    uint64_t e = (self->f40 >> 3) & 0x1F;
    uint64_t c = self->f44 & 0x3FF;
    uint64_t idx = (a * 3 + b + c) * 3 + e;
    return BSScript_ObjectTypeInfo_BinarySearch_BSScriptObjectTypeInfo(self, &self->table[idx], (self->f44 >> 20) & 0x1FF, arg);
}
}   // namespace ns_BSScript_ObjectTypeInfo_FindLinkedStaticFunction_BSScriptObjectTypeInfo_2

// @f4 0x1426fb6e0
namespace ns_BSTHashMapBase_GetAt_BSScriptObjectTypeInfo {
extern "C" void BSFixedString_operator_assign_BSFixedString(void* self, void* ptr);
extern "C" void BSScript_PropertyTypeInfo_operator_assign(void* self, void* ptr);

extern "C" void BSTHashMapBase_GetAt_BSScriptObjectTypeInfo(void* self, void** ptrPtr, void* r8, void* r9)
{
    void* ptr = *ptrPtr;
    if (ptr != nullptr) {
        BSFixedString_operator_assign_BSFixedString(r8, ptr);
        BSScript_PropertyTypeInfo_operator_assign(r9, reinterpret_cast<uint8_t*>(*ptrPtr) + 8);
    }
}
}   // namespace ns_BSTHashMapBase_GetAt_BSScriptObjectTypeInfo

// @f4 0x1426fb720
namespace ns_BSTHashMapBase_GetAt_BSScriptObjectTypeInfo_2 {
void BSFixedString_operator_assign_BSFixedString(void* source, void* target);

struct TargetData
{
    uint8_t unknown000[8];
    void* unknown008;
};

struct HandleData
{
    TargetData* target;
};

void BSTHashMapBase_GetAt_BSScriptObjectTypeInfo_2(void* object, HandleData* handle, void* source, void** result)
{
    if (handle->target != NULL)
    {
        BSFixedString_operator_assign_BSFixedString(source, handle->target);
        *result = handle->target->unknown008;
    }
}
}   // namespace ns_BSTHashMapBase_GetAt_BSScriptObjectTypeInfo_2

// @f4 0x1426fb760
namespace ns_BSTScatterTableKernel_GetAt_BSScriptObjectTypeInfo_3 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSScriptObjectTypeInfo_3(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSScriptObjectTypeInfo_3(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSScriptObjectTypeInfo_3

// @f4 0x1426fb7c0
namespace ns_BSTScatterTableKernel_GetAt_BSScriptObjectTypeInfo_4 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSScriptObjectTypeInfo_4(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSScriptObjectTypeInfo_4(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSScriptObjectTypeInfo_4

// @f4 0x1426fb820
namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_u_int_BSScriptObjectTypeInfo {
extern "C" {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTableBase_GetAtImpl_BSFixedString_u_int_BSScriptObjectTypeInfo(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_u_int_BSScriptObjectTypeInfo

// @f4 0x1426fb8c0
namespace ns_BSTScatterTableBase_GetAtImpl_BSScriptObjectTypeInfo {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_BSScriptObjectTypeInfo(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSScriptObjectTypeInfo

// @f4 0x1426fb960
namespace ns_BSTScatterTableBase_GetAtImpl_BSScriptObjectTypeInfo_2 {
extern "C" void BSFixedString_operator_assign_BSFixedString(void* self, void* ptr);
extern "C" void BSScript_PropertyTypeInfo_operator_assign(void* self, void* ptr);

extern "C" void BSTScatterTableBase_GetAtImpl_BSScriptObjectTypeInfo_2(void* self, void** ptrPtr, void* r8, void* r9)
{
    void* ptr = *ptrPtr;
    if (ptr != nullptr) {
        BSFixedString_operator_assign_BSFixedString(r8, ptr);
        BSScript_PropertyTypeInfo_operator_assign(r9, reinterpret_cast<uint8_t*>(*ptrPtr) + 8);
    }
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSScriptObjectTypeInfo_2

// @f4 0x1426fb9a0
namespace ns_BSTScatterTableBase_GetAtImpl_BSScriptObjectTypeInfo_3 {
struct Obj
{
    uint64_t pad;
    uint64_t value;     // 0x8
};

void BSFixedString_operator_assign_BSFixedString(void* dst, Obj* src) throw();

void BSTScatterTableBase_GetAtImpl_BSScriptObjectTypeInfo_3(void* self, Obj** pp, void* dst, uint64_t* out) throw()
{
    if (*pp)
    {
        BSFixedString_operator_assign_BSFixedString(dst, *pp);
        *out = (*pp)->value;
    }
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSScriptObjectTypeInfo_3

// @f4 0x1426fba10
namespace ns_BSScript_ObjectTypeInfo_GetItemName_BSScriptObjectTypeInfo {
class Source {
public:
    virtual void Unk00();
    virtual void* Get();  // slot 1
};
void BSFixedString_QString(void* object);

// Passes what the source returns (slot 1) to BSFixedString_QString.
void BSScript_ObjectTypeInfo_GetItemName_BSScriptObjectTypeInfo(void* context, Source** holder)
{
    BSFixedString_QString((*holder)->Get());
}
}   // namespace ns_BSScript_ObjectTypeInfo_GetItemName_BSScriptObjectTypeInfo

// @f4 0x1426fba30
namespace ns_BSScript_ObjectTypeInfo_GetItemName_BSScript_ObjectTypeInfo_UserFlagInfo {
uint64_t BSFixedString_QString(uint64_t);

uint64_t BSScript_ObjectTypeInfo_GetItemName_BSScript_ObjectTypeInfo_UserFlagInfo(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    outputValue1 = (value1 & 0xfffffffffffffffeULL);
    const uint64_t callResult1 = BSFixedString_QString(reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult1;
}
}   // namespace ns_BSScript_ObjectTypeInfo_GetItemName_BSScript_ObjectTypeInfo_UserFlagInfo

// @f4 0x1426fbb10
namespace ns_BSTScatterTableKernel_GetNewEntry_BSScriptObjectTypeInfo {
// BSTScatterTableEntry<BSFixedString, uint>: one slot of the hash table.
struct BSFixedStringUintEntry {
    void* key;
    uint32_t value;
    BSFixedStringUintEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values uint: the counts of a hash table.
struct BSFixedStringUintEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringUintEntry* BSTScatterTableKernel_GetNewEntry_BSScriptObjectTypeInfo(BSFixedStringUintEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringUintEntry* BSFixedStringUintEntryKernel::BSTScatterTableKernel_GetNewEntry_BSScriptObjectTypeInfo(BSFixedStringUintEntry* entries)
{
    BSFixedStringUintEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSScriptObjectTypeInfo

// @f4 0x1426fbfe0
namespace ns_BSScript_ObjectTypeInfo_UserFlagInfo_QName {
uint64_t BSFixedString_QString(uint64_t);

uint64_t BSScript_ObjectTypeInfo_UserFlagInfo_QName(uint64_t arg1)
{
    uint64_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    outputValue1 = (value1 & 0xfffffffffffffffeULL);
    const uint64_t callResult1 = BSFixedString_QString(reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult1;
}
}   // namespace ns_BSScript_ObjectTypeInfo_UserFlagInfo_QName

// @f4 0x1426fc330
namespace ns_BSTScatterTableBase_Rehash_BSScriptObjectTypeInfo {
struct Entry {
    void* key;
    void* field_08;
    void* value;
};

struct Table {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, int flags);
extern Entry* ScrapHeap_Allocate_u_int64_u_int64(void* allocator, size_t bytes, int alignment);
extern void ScrapHeap_Deallocate(void* allocator, void* memory);
extern void BSTScatterTableKernel_SetAt_BSScriptObjectTypeInfo_2(Table* table, Entry* entries, uint32_t hash, Entry* entry);

// Grows a hash table's entry array and reinserts the old entries.
void BSTScatterTableBase_Rehash_BSScriptObjectTypeInfo(Table* table) {
    uint32_t oldCount = table->capacity;
    Entry* oldEntries = table->entries;
    uint32_t newCount = oldCount != 0 ? oldCount * 2 : 8;
    Entry* fresh = ScrapHeap_Allocate_u_int64_u_int64(table->allocator, newCount * sizeof(Entry), 16);
    table->capacity = newCount;
    table->field_08 = newCount;
    table->entries = fresh;
    table->field_0c = newCount;
    if (fresh != 0 && newCount != 0) {
        Entry* entry = fresh;
        uint32_t remaining = newCount;
        do {
            entry->value = 0;
            ++entry;
            --remaining;
        } while (remaining != 0);
    }
    if (oldEntries != 0) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCount;
        while (remaining != 0) {
            --remaining;
            if (entry->value != 0) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BSScriptObjectTypeInfo_2(table, table->entries, hash, entry);
            }
            ++entry;
        }
        ScrapHeap_Deallocate(table->allocator, oldEntries);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSScriptObjectTypeInfo

// @f4 0x1426fc410
namespace ns_BSTScatterTableBase_ReserveImpl_BSScriptObjectTypeInfo {
struct ScrapHeap;

void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t size, uint32_t alignment);

// One 24-byte slot of the table; next is null while the slot is free.
struct ScrapEntry
{
    uint64_t key;
    uint64_t value;
    ScrapEntry* next;  // 0x10
};

// Scatter table whose slots live on a scrap heap.
struct ScrapHashMap
{
    uint32_t unk00;
    uint32_t capacity;    // 0x04
    uint32_t freeCount;   // 0x08
    uint32_t freeIndex;   // 0x0c
    void* sentinel;       // 0x10
    ScrapHeap* heap;      // 0x18
    ScrapEntry* entries;  // 0x20

    void BSTScatterTableBase_ReserveImpl_BSScriptObjectTypeInfo(uint32_t minCapacity);
};

// Allocates room for at least minCapacity entries (rounded up to a power of two) when the table has none yet.
void ScrapHashMap::BSTScatterTableBase_ReserveImpl_BSScriptObjectTypeInfo(uint32_t minCapacity)
{
    if (minCapacity && !entries && !capacity)
    {
        uint32_t size = 1;
        uint32_t shifts = 31;
        while (size < minCapacity && shifts--)
            size += size;
        entries = static_cast<ScrapEntry*>(ScrapHeap_Allocate_u_int64_u_int64(heap, size * sizeof(ScrapEntry), 16));
        if (entries)
        {
            capacity = size;
            freeCount = size;
            freeIndex = size;
            ScrapEntry* entry = entries;
            for (uint32_t remaining = size; remaining; --remaining)
            {
                entry->next = 0;
                ++entry;
            }
        }
    }
}
}   // namespace ns_BSTScatterTableBase_ReserveImpl_BSScriptObjectTypeInfo

// @f4 0x1426fc4e0
namespace ns_BSTArray_SetAllocSize_BSScriptObjectTypeInfo {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_BSScriptObjectTypeInfo(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_BSScriptObjectTypeInfo(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace ns_BSTArray_SetAllocSize_BSScriptObjectTypeInfo

// @f4 0x1426fc530
namespace ns_BSTScatterTableKernel_SetAt_BSScriptObjectTypeInfo_2 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSScriptObjectTypeInfo(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSScriptObjectTypeInfo_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSScriptObjectTypeInfo(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSScriptObjectTypeInfo_2

// @f4 0x1426fc680
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_u_int_BSScriptObjectTypeInfo {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSScriptObjectTypeInfo(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSScriptObjectTypeInfo(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSFixedString_u_int_BSScriptObjectTypeInfo(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSScriptObjectTypeInfo(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BSScriptObjectTypeInfo(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_u_int_BSScriptObjectTypeInfo

// @f4 0x1426fc710
namespace ns_BSTArray_SetSize_BSScriptObjectTypeInfo {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void __fastcall MemoryManager_UpdateInitState(char*, uint32_t*);
void __fastcall MemoryManager_Deallocate(void*, void*, bool);
void __fastcall BSScript_PropertyGroupInfo_dtor(void*);
bool __fastcall BSTArrayHeapAllocator_Allocate(void*, uint32_t, uint32_t);
bool __fastcall BSTArrayHeapAllocator_Reallocate(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
void __fastcall BSTArray_DestructItems_TESScriptFunctions_Console_2(void*, uint32_t, uint32_t);
}

struct RefObj {
    volatile long refCount;
};

struct SmartPtr {
    RefObj* ptr;
    __forceinline SmartPtr() : ptr(0) {}
    __forceinline ~SmartPtr() {
        RefObj* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                BSScript_PropertyGroupInfo_dtor(p);
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, p, false);
            }
        }
    }
};

struct SmartPtrHeapAlloc {
    SmartPtr* data;
    uint32_t capacity;
    uint32_t pad;
};

struct SmartPtrArray : public SmartPtrHeapAlloc {
    uint32_t size;

    __forceinline void ConstructItems(uint32_t start, uint32_t count) {
        SmartPtr* p = &data[start];
        if (count != 0) {
            size_t i = count;
            do {
                new (p) SmartPtr();
                ++p;
            } while (--i);
        }
    }

    __forceinline void Clear() {
        if (data) {
            SmartPtr* p = data;
            uint32_t count = size;
            if (count != 0) {
                size_t i = count;
                do {
                    p->~SmartPtr();
                    ++p;
                } while (--i);
            }
            size = 0;
        }
    }

    // src: PC_PDB_2019 0x1426fc710
    bool BSTArray_SetSize_BSScriptObjectTypeInfo(uint32_t newSize);
};

bool SmartPtrArray::BSTArray_SetSize_BSScriptObjectTypeInfo(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        Clear();
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(this, newSize, sizeof(SmartPtr));
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, sizeof(SmartPtr));
        }
        if (ok) {
            ConstructItems(size, newSize - size);
        }
    } else if (newSize < size) {
        BSTArray_DestructItems_TESScriptFunctions_Console_2(this, newSize, size - newSize);
    } else {
        ConstructItems(size, newSize - size);
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_SetSize_BSScriptObjectTypeInfo

// @f4 0x1426fc980
namespace ns_BSBitWriter_Write {
// src: PC_PDB_2019 0x1426fc980

class BSBitWriter {
public:
    uint64_t* m_buf;
    uint64_t m_bitOffset;

    void Write(uint64_t aBits, uint64_t aCount);
};

void BSBitWriter::Write(uint64_t aBits, uint64_t aCount) {
    uint64_t offset = m_bitOffset;
    uint64_t newOffset = offset + aCount;
    uint64_t mask = (1ULL << aCount) - 1;
    aBits &= mask;

    *m_buf = (*m_buf & ~(mask << offset)) | (aBits << offset);
    if (newOffset > 64) {
        uint64_t rem = 64 - m_bitOffset;
        m_buf[1] = (m_buf[1] & ~(mask >> rem)) | (aBits >> rem);
    }

    m_bitOffset = newOffset & 63;
    m_buf += newOffset >> 6;
}
}   // namespace ns_BSBitWriter_Write

// @f4 0x1426fca10
namespace ns_BSBitWriter_ZeroToAlignment {
// src: PC_PDB_2019 0x1426fca10
// BSBitWriter::ZeroToAlignment
class BSBitWriter
{
public:
    void ZeroToAlignment(uint64_t auiBitAlign);

private:
    uint64_t* m_puiData;     // +0x00: current qword in the output buffer
    uint64_t m_uiBitOffset;  // +0x08: bit position inside that qword
};

void BSBitWriter::ZeroToAlignment(uint64_t auiBitAlign)
{
    uint64_t uiBitOffset = m_uiBitOffset;
    uint64_t uiRemainder = (auiBitAlign - 1) & uiBitOffset;
    if (!uiRemainder)
        return;

    uint64_t uiBitCount = auiBitAlign - uiRemainder;
    uint64_t uiNewOffset = uiBitOffset + uiBitCount;
    uint64_t uiMask = (static_cast<uint64_t>(1) << uiBitCount) - 1;
    uint64_t uiZero = 0;

    m_puiData[0] = (m_puiData[0] & ~(uiMask << uiBitOffset)) | (uiZero << uiBitOffset);
    if (uiNewOffset > 64)
    {
        uint64_t uiShift = 64 - m_uiBitOffset;
        m_puiData[1] = (m_puiData[1] & ~(uiMask >> uiShift)) | (uiZero >> uiShift);
    }

    m_uiBitOffset = uiNewOffset & 0x3F;
    m_puiData += uiNewOffset >> 6;
}
}   // namespace ns_BSBitWriter_ZeroToAlignment

// @f4 0x142b47810
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BSScriptObjectTypeInfo {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BSScriptObjectTypeInfo;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BSScriptObjectTypeInfo();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BSScriptObjectTypeInfo()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BSScriptObjectTypeInfo, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BSScriptObjectTypeInfo);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BSScriptObjectTypeInfo

// @f4 0x142b47840
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BSScriptObjectTypeInfo {
class BSFixedString;
extern BSFixedString sEmptyStateNameC_BSScriptObjectTypeInfo;
extern void BSFixedString_ctor_char(BSFixedString* string, const char* value);
extern void atexit_BSScript_Constants_sEmptyStateNameC_BSScriptObjectTypeInfo();
extern int atexit_atonexit(void (*callback)());

// src: reasoned static initialization of an empty BSFixedString.
void InitializeEmptyInternedString() {
    BSFixedString_ctor_char(&sEmptyStateNameC_BSScriptObjectTypeInfo, "");
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BSScriptObjectTypeInfo);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BSScriptObjectTypeInfo

// @f4 0x142b47870
namespace ns_init_BSScript_Constants_sSelfVarNameC_BSScriptObjectTypeInfo {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BSScriptObjectTypeInfo;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BSScriptObjectTypeInfo();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BSScriptObjectTypeInfo()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BSScriptObjectTypeInfo, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BSScriptObjectTypeInfo);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BSScriptObjectTypeInfo

// @f4 0x142b478a0
namespace ns_init_BSScript_Constants_sStateVarNameC_BSScriptObjectTypeInfo {
class BSFixedString;

extern BSFixedString sStateVarNameC_BSScriptObjectTypeInfo;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BSScriptObjectTypeInfo();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BSScriptObjectTypeInfo()
{
    BSFixedString_ctor_char(&sStateVarNameC_BSScriptObjectTypeInfo, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BSScriptObjectTypeInfo);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BSScriptObjectTypeInfo

// @f4 0x142b478d0
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptObjectTypeInfo {
extern unsigned char string_2[];
extern unsigned char sUngroupedPropertyGroupNameC_BSScriptObjectTypeInfo[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptObjectTypeInfo();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptObjectTypeInfo()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BSScriptObjectTypeInfo, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptObjectTypeInfo);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptObjectTypeInfo

// @f4 0x142c073a0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BSScriptObjectTypeInfo {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BSScriptObjectTypeInfo;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BSScriptObjectTypeInfo() { BSFixedString_dtor(&sBaseObjectNameC_BSScriptObjectTypeInfo); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BSScriptObjectTypeInfo

// @f4 0x142c073b0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BSScriptObjectTypeInfo {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BSScriptObjectTypeInfo;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BSScriptObjectTypeInfo() { BSFixedString_dtor(&sEmptyStateNameC_BSScriptObjectTypeInfo); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BSScriptObjectTypeInfo

// @f4 0x142c073c0
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BSScriptObjectTypeInfo {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BSScriptObjectTypeInfo;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BSScriptObjectTypeInfo() { BSFixedString_dtor(&sSelfVarNameC_BSScriptObjectTypeInfo); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BSScriptObjectTypeInfo

// @f4 0x142c073d0
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BSScriptObjectTypeInfo {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BSScriptObjectTypeInfo;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BSScriptObjectTypeInfo() { BSFixedString_dtor(&sStateVarNameC_BSScriptObjectTypeInfo); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BSScriptObjectTypeInfo

// @f4 0x142c073e0
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptObjectTypeInfo {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BSScriptObjectTypeInfo;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptObjectTypeInfo() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BSScriptObjectTypeInfo); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptObjectTypeInfo
