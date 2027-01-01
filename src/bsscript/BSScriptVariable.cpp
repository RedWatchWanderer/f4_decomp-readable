// Functions of bsscript/BSScriptVariable in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include "Setting.h"
#include <functional>
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <atomic>
#include <stdlib.h>
#include "MemoryManager.h"
#include "shared/BlockTree.h"
#include "shared/FixedString.h"
#include "shared/TreeBlock.h"
#include "BSFixedString.h"
#include "shared/StringHandle.h"
#include "BSScript_ErrorLogger.h"
#include "enums/BSScript_TypeInfo_RawType.h"
#include "layout/BSTBTreePolicy_unsigned_int64_unsigned_int64.h"

// @f4 0x1426eee40  bsscript/BSScriptVariable.cpp:47
namespace ns_BSScript_Variable_SetToNone {
// src: PC_PDB_2019 0x1426eee40 (BSScript::Variable::SetToNone, BSScript/BSScriptVariable.cpp)

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T, RefCountPolicy>)
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}

    T* pObject;
};


namespace BSScript
{
    class Object;
    class Struct;
    class Array;

    // src: PC_PDB_2019
    class TypeInfo
    {
    public:
        enum RawType
        {
            NONE = 0,
            OBJECT = 1,
            STRING = 2,
            INT = 3,
            FLOAT = 4,
            BOOL = 5,
            VAR = 6,
            STRUCT = 7,
            ARRAY_OBJECT = 11,
            ARRAY_STRUCT = 17,
            kArraysEnd = 18
        };

        TypeInfo() : uiRawType(0) { eRawType = NONE; }

        RawType GetRawType() const;

        bool IsArray() const
        {
            unsigned int type = (unsigned int)uiRawType;
            if (type >= ARRAY_OBJECT && type <= ARRAY_STRUCT)
                return true;
            return type >= kArraysEnd && (type & 1);
        }

        union
        {
            RawType eRawType;            // 00
            unsigned __int64 uiRawType;  // 00
        };
    };

    // src: PC_PDB_2019
    class Variable
    {
    public:
        Variable() : uiValue(0) {}
        ~Variable() { Cleanup(); }

        void FromObject(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& arObject);
        void FromStruct(const BSTSmartPointer<Struct, BSTSmartPointerIntrusiveRefCount>& arStruct);
        void FromString(const BSFixedString& arString);
        void FromVar(const Variable& arVar);
        void SetToNone() throw();

        void SetInt(int aiValue)
        {
            if (VarType.GetRawType() == TypeInfo::INT)
                uiValue = aiValue;
        }

        void SetFloat(float afValue)
        {
            if (VarType.GetRawType() == TypeInfo::FLOAT)
                uiValue = *(unsigned int*)&afValue;
        }

        void SetBool(bool abValue)
        {
            if (VarType.GetRawType() == TypeInfo::BOOL)
                uiValue = abValue;
        }

        void ClearArray()
        {
            if (VarType.IsArray())
            {
                MemoryContextScope scope(0x12);
                Cleanup();
                new (&uiValue) BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount>();
            }
        }

        TypeInfo VarType;            // 00
        unsigned __int64 uiValue;    // 08

    private:
        void Cleanup() throw();
    };

    void Variable::SetToNone() throw()
    {
        if (VarType.IsArray())
        {
            ClearArray();
            return;
        }

        switch (VarType.GetRawType())
        {
        case TypeInfo::OBJECT:
            {
                BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> spObject;
                FromObject(spObject);
            }
            break;
        case TypeInfo::STRUCT:
            {
                BSTSmartPointer<Struct, BSTSmartPointerIntrusiveRefCount> spStruct;
                FromStruct(spStruct);
            }
            break;
        case TypeInfo::STRING:
            FromString(BSFixedString::QEmptyString());
            break;
        case TypeInfo::INT:
            SetInt(0);
            break;
        case TypeInfo::FLOAT:
            SetFloat(0.0f);
            break;
        case TypeInfo::BOOL:
            SetBool(false);
            break;
        case TypeInfo::VAR:
            FromVar(Variable());
            break;
        }
    }
}
}   // namespace ns_BSScript_Variable_SetToNone

// @f4 0x1426ef000  bsscript/BSScriptVariable.cpp:92
namespace ns_BSScript_Variable_AsStringPointer {
class BSFixedString;
int32_t BSScript_TypeInfo_GetRawType(void* value);

// The payload at +8 when the value's type is 2, otherwise null.
void* BSScript_Variable_AsStringPointer(char* value)
{
    if (BSScript_TypeInfo_GetRawType(value) == BSScript::TypeInfo_RawType::STRING) {
        return value + 8;
    }
    return 0;
}
}   // namespace ns_BSScript_Variable_AsStringPointer

// @f4 0x1426ef030  bsscript/BSScriptVariable.cpp:103
namespace ns_BSScript_Variable_AsStringReference {
extern char sInvalidStringValueC[];
int32_t BSScript_TypeInfo_GetRawType(void* value);

// The payload at +8 when the value has type 2 and a non-null payload, otherwise the shared empty value.
void* BSScript_Variable_AsStringReference(char* value)
{
    if (BSScript_TypeInfo_GetRawType(value) == BSScript::TypeInfo_RawType::STRING && *reinterpret_cast<void**>(value + 8)) {
        return value + 8;
    }
    return sInvalidStringValueC;
}
}   // namespace ns_BSScript_Variable_AsStringReference

// @f4 0x1426ef0f0  bsscript/BSScriptVariable.cpp:127
namespace ns_BSScript_Variable_AsObjectReference {
uint64_t BSScript_TypeInfo_GetRawType();

extern unsigned char pInvalidObjValueC[];

uint64_t BSScript_Variable_AsObjectReference(uint64_t self)
{
    const uint64_t callResult1 = BSScript_TypeInfo_GetRawType();
    if (static_cast<uint32_t>(callResult1) == 1) {
        return self + 0x8;
    }
    return reinterpret_cast<uintptr_t>(pInvalidObjValueC);
}
}   // namespace ns_BSScript_Variable_AsObjectReference

// @f4 0x1426ef120  bsscript/BSScriptVariable.cpp:138
namespace ns_BSScript_Variable_FromObject_BSScriptVariable {
extern __declspec(thread) uint32_t etMemContextS; // the calling thread's current memory context

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }

    uint32_t previous;
};

struct Object;

void BSScript_Object_IncRef(Object* object) throw(); // takes a reference

// A script variable.
struct Variable
{
    void BSScript_Variable_FromObject_BSScriptVariable(Object* const& object);

    uint32_t BSScript_TypeInfo_GetRawType() throw(); // the stored type's kind
    void     BSScript_Variable_Cleanup() throw(); // clears the value

    uint64_t          VarType;   // 0x00
    Object* uiValue; // 0x08
};

// Stores the object when the variable holds an object type, taking a reference to it.
void Variable::BSScript_Variable_FromObject_BSScriptVariable(Object* const& apValue)
{
    if (BSScript_TypeInfo_GetRawType() == BSScript::TypeInfo_RawType::OBJECT)
    {
        MemoryContextScope scope(0x12);
        BSScript_Variable_Cleanup();
        Object** slot = &uiValue;
        if (slot)
        {
            *slot = apValue;
            if (apValue)
            {
                BSScript_Object_IncRef(apValue);
            }
        }
    }
}
}   // namespace ns_BSScript_Variable_FromObject_BSScriptVariable

// @f4 0x1426ef250  bsscript/BSScriptVariable.cpp:163
namespace ns_BSScript_Variable_AsStructReference {
uint64_t BSScript_TypeInfo_GetRawType();

extern unsigned char pInvalidStructValueC[];

uint64_t BSScript_Variable_AsStructReference(uint64_t self)
{
    const uint64_t callResult1 = BSScript_TypeInfo_GetRawType();
    if (static_cast<uint32_t>(callResult1) == 7) {
        return self + 0x8;
    }
    return reinterpret_cast<uintptr_t>(pInvalidStructValueC);
}
}   // namespace ns_BSScript_Variable_AsStructReference

// @f4 0x1426ef280  bsscript/BSScriptVariable.cpp:174
namespace ns_BSScript_Variable_FromStruct {
// src: PC_PDB_2019 0x1426ef280
// BSScript::Variable::FromStruct

struct TypeInfo {
    unsigned char reserved[8];
};

struct Struct {
    volatile long uiRefCount;
};

struct BSTSmartPointer_BSScript_Struct {
    Struct* pPtr;
};

struct Variable {
    TypeInfo VarType;
    uint64_t uiValue;
    void FromStruct(const BSTSmartPointer_BSScript_Struct* apValue);
};

extern __declspec(thread) int etMemContextS[1];

extern "C" int BSScript_TypeInfo_GetRawType(const TypeInfo* self);
extern "C" void BSScript_Variable_Cleanup(Variable* self);

struct GuardHolder { int saved; };

void Variable::FromStruct(const BSTSmartPointer_BSScript_Struct* apValue)
{
    if (BSScript_TypeInfo_GetRawType(&VarType) == BSScript::TypeInfo_RawType::STRUCT) {
        GuardHolder holder;
        holder.saved = etMemContextS[0];
        etMemContextS[0] = 0x12;
        BSScript_Variable_Cleanup(this);
        if (&uiValue) {
            uiValue = reinterpret_cast<uint64_t>(apValue->pPtr);
            Struct* value = apValue->pPtr;
            if (value)
                _InterlockedIncrement(&value->uiRefCount);
        }
        etMemContextS[0] = holder.saved;
    }
}
}   // namespace ns_BSScript_Variable_FromStruct

// @f4 0x1426ef310  bsscript/BSScriptVariable.cpp:187
namespace ns_BSScript_Variable_AsVar {
int BSScript_TypeInfo_GetRawType(void* arg, void* result);
void BSScript_Variable_Assign(void* result, const char* text);

extern const char InvalidVarValueC[];

struct SourceInfo {
    uint64_t reserved;
    const char* uiValue;
};

struct BSScript_Variable {
    union {
        uint64_t whole;
        uint32_t part;
    };
    uint64_t uiValue;
};

BSScript_Variable* BSScript_Variable_AsVar(SourceInfo* source, BSScript_Variable* result) {
    int code = BSScript_TypeInfo_GetRawType(source, result);
    const char* text;
    if (code == 6 && source->uiValue != nullptr)
        text = source->uiValue;
    else
        text = InvalidVarValueC;
    result->whole = 0;
    result->part = 0;
    result->uiValue = 0;
    BSScript_Variable_Assign(result, text);
    return result;
}
}   // namespace ns_BSScript_Variable_AsVar

// @f4 0x1426ef470  bsscript/BSScriptVariable.cpp:217
namespace ns_BSScript_Variable_AsArrayReference {
extern unsigned char pInvalidArrayValueC[];

uint64_t BSScript_Variable_AsArrayReference(uint64_t self)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self);
    if (!(static_cast<uint32_t>(static_cast<uint64_t>(value1) - 0xb) <= 6)) {
        if (!(value1 < 0x12)) {
            if (!((static_cast<uint8_t>(value1) & 1) != 0)) {
                return reinterpret_cast<uintptr_t>(pInvalidArrayValueC);
            }
            return self + 0x8;
        }
        return reinterpret_cast<uintptr_t>(pInvalidArrayValueC);
    }
    return self + 0x8;
}
}   // namespace ns_BSScript_Variable_AsArrayReference

// @f4 0x1426ef4a0  bsscript/BSScriptVariable.cpp:228
namespace ns_BSScript_Variable_FromArray {
// Sets the thread's memory context for as long as it lives.
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPreviousContext(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount: the count is the object's first word)
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObject) { _InterlockedIncrement(reinterpret_cast<long*>(apObject)); }
};

// src: PC_PDB_2019 (BSTSmartPointer)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& arRhs) : pPtr(arRhs.pPtr)
    {
        if (arRhs.pPtr)
            RefManager::Acquire(arRhs.pPtr);
    }

    T* pPtr;
};

namespace BSScript
{
    class Array;

    // src: PC_PDB_2019 (BSScript::TypeInfo: one word, a raw type below kTypeCount or a complex type pointer whose low
    // bit marks an array of it)
    class TypeInfo
    {
    public:
        enum RawType : unsigned int
        {
            NONE = 0,
            OBJECT = 1,
            STRING = 2,
            INT = 3,
            FLOAT = 4,
            BOOL = 5,
            VAR = 6,
            STRUCT = 7,
            ARRAY_OBJECT = 11,
            ARRAY_STRING = 12,
            ARRAY_INT = 13,
            ARRAY_FLOAT = 14,
            ARRAY_BOOL = 15,
            ARRAY_VAR = 16,
            ARRAY_STRUCT = 17,
            kTypeCount = 18,
        };

        bool IsArray() const
        {
            return (eRawType >= ARRAY_OBJECT && eRawType <= ARRAY_STRUCT) || (eRawType >= kTypeCount && (uiData & 1) != 0);
        }

        union
        {
            RawType eRawType;
            uintptr_t uiData;
        };
    };

    // src: PC_PDB_2019 (BSScript::Variable: its type, then its value at 0x08)
    class Variable
    {
    public:
        void FromArray(const BSTSmartPointer<Array>& apValue);

    private:
        void Cleanup() throw();

        TypeInfo VarType;    // 0x00
        void* uiValue;         // 0x08
    };
}

// Makes an array variable hold the given array (other variables are left alone).
// src: PC_PDB_2019 0x1426ef4a0
void BSScript::Variable::FromArray(const BSTSmartPointer<Array>& apValue)
{
    if (VarType.IsArray())
    {
        ScopedMemoryContext kContext(0x12);
        Cleanup();
        new (&uiValue) BSTSmartPointer<Array>(apValue);
    }
}
}   // namespace ns_BSScript_Variable_FromArray

// @f4 0x1426f0740  bsscript/BSScriptVariable.cpp:684
namespace ns_BSScript_Variable_DumpToLogIfObjIs {
namespace BSScript {
class Object;
class Struct;
class Array;

struct TypeInfo {
    union {
        uint64_t raw;
        uint32_t kind;
    };

    TypeInfo(uint32_t rawType) : raw(0) { kind = rawType; }

    bool IsArray() const
    {
        uint32_t type = kind;
        return type - 11 <= 6 || (type >= 18 && (type & 1));
    }
};

class Variable;
}

extern BSScript::Object* pInvalidObjValueC;
extern BSScript::Struct* pInvalidStructValueC;
extern BSScript::Array* pInvalidArrayValueC;
extern BSScript::Variable InvalidVarValueC;

namespace BSScript {
class Variable {
public:
    TypeInfo VarType;
    union {
        Object* object;
        Struct* structure;
        Array* array;
        Variable* variable;
        uint64_t raw;
    } uiValue;

    Variable() : VarType(0) { uiValue.raw = 0; }

    uint32_t BSScript_TypeInfo_GetRawType() const;
    Variable& BSScript_Variable_Assign(const Variable& other);
    void BSScript_Variable_Cleanup();

    Object* const& GetObject() const { return BSScript_TypeInfo_GetRawType() == ::BSScript::TypeInfo_RawType::OBJECT ? uiValue.object : pInvalidObjValueC; }
    Struct* const& GetStruct() const { return BSScript_TypeInfo_GetRawType() == ::BSScript::TypeInfo_RawType::STRUCT ? uiValue.structure : pInvalidStructValueC; }
    Array* const& GetArray() const { return VarType.IsArray() ? uiValue.array : pInvalidArrayValueC; }
    const Variable& GetVariable() const
    {
        return BSScript_TypeInfo_GetRawType() == ::BSScript::TypeInfo_RawType::VAR && uiValue.variable ? *uiValue.variable : InvalidVarValueC;
    }
};
}

namespace BSScript {
struct ErrorLogger;
}
struct CollectContext;

typedef std::function<bool(const BSScript::Object&)> ObjectFilter;

void BSScript_ErrorLogger_PostError_std_function_void_cdecl_BSFixedString(BSScript::ErrorLogger* collection, CollectContext* context, uint32_t flags);
void BSScript_Struct_DumpToLogIfObjIs(BSScript::Struct* structure, BSScript::ErrorLogger* collection, const ObjectFilter& filter, CollectContext* context);
void BSScript_Array_DumpToLogIfObjIs(BSScript::Array* array, BSScript::ErrorLogger* collection, const ObjectFilter& filter, CollectContext* context);

void BSScript_Variable_DumpToLogIfObjIs(const BSScript::Variable* variable, BSScript::ErrorLogger* arLogger, const ObjectFilter& aPredicate, CollectContext* aNameGenerator)
{
    uint32_t erawType = variable->BSScript_TypeInfo_GetRawType();
    if (erawType == 1) {
        BSScript::Object* const& object = variable->GetObject();
        if (object && aPredicate(*object))
            BSScript_ErrorLogger_PostError_std_function_void_cdecl_BSFixedString(arLogger, aNameGenerator, ::BSScript::ErrorLogger::ERR_INFO);
    } else if (erawType == 7) {
        BSScript::Struct* const& structure = variable->GetStruct();
        if (structure)
            BSScript_Struct_DumpToLogIfObjIs(structure, arLogger, aPredicate, aNameGenerator);
    } else if (erawType == 6) {
        const BSScript::Variable& inner = variable->GetVariable();
        BSScript::Variable copy;
        copy.BSScript_Variable_Assign(inner);
        BSScript_Variable_DumpToLogIfObjIs(&copy, arLogger, aPredicate, aNameGenerator);
        copy.BSScript_Variable_Cleanup();
    } else if (variable->VarType.IsArray()) {
        BSScript::Array* const& array = variable->GetArray();
        if (array)
            BSScript_Array_DumpToLogIfObjIs(array, arLogger, aPredicate, aNameGenerator);
    }
}
}   // namespace ns_BSScript_Variable_DumpToLogIfObjIs

// @f4 0x1426f08c0  bsscript/BSScriptVariable.cpp:723
namespace ns_BSScript_Variable_ClearRefVariables {
// The type code the first check runs against.  src: reasoned name
struct Variable {
    uint32_t VarType_uData_eRawType;   // 0x00
    uint32_t pad004;
    void* uiValue;   // 0x08
    void ClearRefVariables();
};

// Resolves the descriptor's kind.  src: reasoned name
extern "C" int32_t BSScript_TypeInfo_GetRawType(Variable* self);
// Fills the temporary descriptor from the selected source.  src: reasoned name
extern "C" void BSScript_Variable_Assign(Variable* local, void* selected);
// Releases a descriptor.  src: reasoned name
extern "C" void BSScript_Variable_Cleanup(Variable* self);

// The fallback source block.  src: reasoned name
extern "C" char InvalidVarValueC[];

// A temporary descriptor: the kind (overlaid on a qword) and the pointer.  src: reasoned name
union TempValue {
    uint64_t qword;
    uint32_t type;
};

struct TempDescriptor {
    TempValue value;    // 0x00
    void* pointer;      // 0x08
};

// Processes the descriptor's kind and, for the six-kind case, resolves the source block
// through a temporary descriptor.  src: PDB 1.10.155 (name)
void Variable::ClearRefVariables()
{
    int32_t erawType = BSScript_TypeInfo_GetRawType(this);
    uint32_t VarType_uData_eRawType = this->VarType_uData_eRawType;

    if ((uint32_t)(VarType_uData_eRawType - 0xb) <= 6)
        goto cleanup;
    if (VarType_uData_eRawType >= 0x12 && (VarType_uData_eRawType & 1) != 0)
        goto cleanup;

    if (erawType == 1 || erawType == 7)
        goto cleanup;
    if (erawType != 6)
        return;

    {
        void* selected;
        if (BSScript_TypeInfo_GetRawType(this) == BSScript::TypeInfo_RawType::VAR && uiValue != NULL)
            selected = uiValue;
        else
            selected = InvalidVarValueC;

        TempDescriptor local;
        local.value.qword = 0;
        local.value.type = 0;
        local.pointer = NULL;

        BSScript_Variable_Assign((Variable*)&local, selected);
        ((Variable*)&local)->ClearRefVariables();
        BSScript_Variable_Cleanup((Variable*)&local);
    }
    return;

cleanup:
    BSScript_Variable_Cleanup(this);
}
}   // namespace ns_BSScript_Variable_ClearRefVariables

// @f4 0x1426f0cc0  bsscript/BSScriptVariable.cpp:787
namespace ns_BSScript_Variable_CountRefsToRef {
struct IComplexType {
  virtual ~IComplexType();
  virtual unsigned rawType() const = 0;
};
struct TypeInfo {
  union {
    unsigned code;
    uintptr_t bits;
  };
  bool isArray() const {
    return (code >= 11 && code <= 17) || (code >= 18 && (bits & 1));
  }
  unsigned rawType() const {
    if (code < 18)
      return code;
    const IComplexType *type = reinterpret_cast<const IComplexType *>(
        isArray() ? bits & ~uintptr_t(1) : bits);
    unsigned array = isArray();
    unsigned raw = type->rawType();
    return raw + (array ? 10 : 0);
  }
};
struct BSTScrapSet_unsigned___int64 {
  struct Node {
    uintptr_t Entries[6];
    Node *pNodes[7];
    unsigned uiUsedEntries;
  };
  char allocatorState[16];
  Node *Map_pRoot;
  Node *lookup(const uintptr_t &key) const {
    Node *node = Map_pRoot;
    while (node) {
      const unsigned size = node->uiUsedEntries;
      unsigned low = 0, high = size;
      if (low < high) {
        do {
          const unsigned mid = (high + low) / 2;
          if (key <= node->Entries[mid])
            high = mid;
          else
            low = mid + 1;
        } while (low < high);
        if (high < size && node->Entries[high] == key)
          break;
      }
      node = node->pNodes[high];
    }
    return node;
  }
  void BSTBTreePolicy_SetAtImpl_uint64_BSTScrapSet(const uintptr_t &, const uintptr_t &);
};
struct ScriptObject {
  unsigned BSScript_Object_CountRefsToRef(const void *, BSTScrapSet_unsigned___int64 &, unsigned) const;
};
struct ScriptStruct {
  unsigned BSScript_Struct_CountRefsToRef(const void *, BSTScrapSet_unsigned___int64 &, unsigned) const;
};
struct ScriptArray {
  unsigned BSScript_Array_CountRefsToRef(const void *, BSTScrapSet_unsigned___int64 &, unsigned) const;
};
extern ScriptObject *pInvalidObjValueC;
extern ScriptStruct *pInvalidStructValueC;
extern ScriptArray *pInvalidArrayValueC;
struct Variable {
  TypeInfo type;
  union {
    const void *data;
    ScriptObject *object;
    ScriptStruct *record;
    ScriptArray *array;
  };
  unsigned BSScript_TypeInfo_GetRawType() const;
  bool isNone() const {
    unsigned raw = BSScript_TypeInfo_GetRawType();
    return !raw ||
           ((type.isArray() || raw == 1 || raw == 6 || raw == 7) && !data);
  }
    unsigned CountRefsToRef(const void *target, BSTScrapSet_unsigned___int64 &visited, unsigned depth) const;
};
// src: Script variable reference traversal through objects, structures and
// arrays.
unsigned Variable::CountRefsToRef(const void *auiRef,
                       BSTScrapSet_unsigned___int64 &arCountedRefs, unsigned auiRecursionLeft) const {
  const Variable &value = *this;
  unsigned uirefsToRef = 0;
  if (!value.isNone()) {
    unsigned raw = value.type.rawType();
    if (!value.type.isArray()) {
      if (raw == 1) {
        ScriptObject *const &entry =
            value.BSScript_TypeInfo_GetRawType() == BSScript::TypeInfo_RawType::OBJECT ? value.object : pInvalidObjValueC;
        uintptr_t key = reinterpret_cast<uintptr_t>(entry);
        if (entry == auiRef)
          uirefsToRef = 1;
        if (!arCountedRefs.lookup(key)) {
          arCountedRefs.BSTBTreePolicy_SetAtImpl_uint64_BSTScrapSet(key, key);
          uirefsToRef += entry->BSScript_Object_CountRefsToRef(auiRef, arCountedRefs, auiRecursionLeft);
        }
      } else if (raw == 7) {
        ScriptStruct *const &entry =
            value.BSScript_TypeInfo_GetRawType() == BSScript::TypeInfo_RawType::STRUCT ? value.record : pInvalidStructValueC;
        uintptr_t key = reinterpret_cast<uintptr_t>(entry);
        if (entry == auiRef)
          uirefsToRef = 1;
        if (!arCountedRefs.lookup(key)) {
          arCountedRefs.BSTBTreePolicy_SetAtImpl_uint64_BSTScrapSet(key, key);
          uirefsToRef += entry->BSScript_Struct_CountRefsToRef(auiRef, arCountedRefs, auiRecursionLeft);
        }
      }
    } else {
      ScriptArray *const &entry =
          value.type.isArray() ? value.array : pInvalidArrayValueC;
      uintptr_t key = reinterpret_cast<uintptr_t>(entry);
      if (entry == auiRef)
        uirefsToRef = 1;
      if (!arCountedRefs.lookup(key)) {
        arCountedRefs.BSTBTreePolicy_SetAtImpl_uint64_BSTScrapSet(key, key);
        uirefsToRef += entry->BSScript_Array_CountRefsToRef(auiRef, arCountedRefs, auiRecursionLeft);
      }
    }
  }
  return uirefsToRef;
}
}   // namespace ns_BSScript_Variable_CountRefsToRef

// @f4 0x1426f1290  bsscript/BSScriptVariable.cpp:407
namespace ns_BSScriptVariable_lambda_e0c11438_operator_call {
struct NamedHandle {
    void* stypeName;
};

struct FixedNameString;

const char* BSFixedString_QString(void* name);
int BSsprintf_char_uint64(char* buffer, size_t bufferSize, const char* format, ...);
void BSFixedString_operator_shl(FixedNameString* out, const char* text);

// Formats the handle's name into a fixed string
// src: reasoned name
void BSScriptVariable_lambda_e0c11438_operator_call(NamedHandle* handle, FixedNameString* arsError)
{
    char serrorText[0x400];
    BSsprintf_char_uint64(serrorText, sizeof(serrorText), "Variable object type %s is unknown - data will be ignored", BSFixedString_QString(handle->stypeName));
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptVariable_lambda_e0c11438_operator_call

// @f4 0x1426f12f0  bsscript/BSScriptVariable.cpp:428
namespace ns_BSScriptVariable_lambda_4db643e3_operator_call {
extern "C" int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);
extern "C" void* BSFixedString_QString(void* self);
extern "C" void* BSFixedString_operator_shl(void* self, const char* str);

struct BSScriptVariable_lambda_4db643e3_operator_call_Struct
{
    void* stypeName;
};

extern "C" void* BSScriptVariable_lambda_4db643e3_operator_call(BSScriptVariable_lambda_4db643e3_operator_call_Struct* self, void* arsError)
{
    char serrorText[0x400];
    void* name = BSFixedString_QString(self->stypeName);
    BSsprintf_char_uint64(serrorText, 0x400, "Variable struct type %s is unknown - data will be ignored", name);
    return BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptVariable_lambda_4db643e3_operator_call

// @f4 0x1426f1350  bsscript/BSScriptVariable.cpp:458
namespace ns_BSScriptVariable_lambda_312354d4_operator_call {
struct lambda_312354d4 { unsigned __int64* uiobjHandle; };   // the members used here

int __stdcall FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
void BSFixedString_operator_shl(void*, const char*);

void BSScriptVariable_lambda_312354d4_operator_call(lambda_312354d4* apArg1, void* arsError)
{
    void* v1 = apArg1->uiobjHandle;
    void* v2 = *(void**)v1;
    char serrorText[1024];
    FormatTextBuffer(serrorText, sizeof(serrorText), "Array handle 0x%016I64X is missing from the array table - variable value will be cleared", v2);
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptVariable_lambda_312354d4_operator_call

// @f4 0x1426f13b0  bsscript/BSScriptVariable.cpp:499
namespace ns_BSScriptVariable_lambda_37f85511_operator_call {
struct lambda_37f85511 { unsigned __int64* uiobjHandle; };   // the members used here

int __stdcall FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
void BSFixedString_operator_shl(void*, const char*);

void BSScriptVariable_lambda_37f85511_operator_call(lambda_37f85511* apArg1, void* arsError)
{
    void* v1 = apArg1->uiobjHandle;
    void* v2 = *(void**)v1;
    char serrorText[1024];
    FormatTextBuffer(serrorText, sizeof(serrorText), "Object handle 0x%016I64X is missing from the object table - variable value will be cleared", v2);
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptVariable_lambda_37f85511_operator_call

// @f4 0x1426f1410  bsscript/BSScriptVariable.cpp:529
namespace ns_BSScriptVariable_lambda_659ba9f0_operator_call {
struct lambda_659ba9f0 { unsigned __int64* uistructHandle; };   // the members used here

int __stdcall FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
void BSFixedString_operator_shl(void*, const char*);

void BSScriptVariable_lambda_659ba9f0_operator_call(lambda_659ba9f0* apArg1, void* arsError)
{
    void* v1 = apArg1->uistructHandle;
    void* v2 = *(void**)v1;
    char serrorText[1024];
    FormatTextBuffer(serrorText, sizeof(serrorText), "Struct handle 0x%016I64X is missing from the struct table - variable value will be cleared", v2);
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptVariable_lambda_659ba9f0_operator_call

// @f4 0x1426f1450  bscore/bstbtree.h:359
namespace ns_BSTBTreePolicy_ClearEachImpl_uint64_BSTScrapSet {
extern void BSTBTreePolicy_ClearNode_uint64_BSTScrapSet(void* self, void* a2, void* arg, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearEachImpl_uint64_BSTScrapSet(void* self, void* arFunctor, bool abFreeMemory)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    BSTBTreePolicy_ClearNode_uint64_BSTScrapSet(self, base + 0x10, arFunctor, abFreeMemory);
    if (abFreeMemory) {
        for (uint8_t* pavail = *reinterpret_cast<uint8_t**>(base + 0x18); pavail != nullptr; ) {
            uint8_t* pcurr = pavail;
            pavail = *reinterpret_cast<uint8_t**>(pavail + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, pcurr);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearEachImpl_uint64_BSTScrapSet

// @f4 0x1426f14b0  bscore/bstbtree.h:1145
namespace ns_BSTBTreePolicy_ClearNode_uint64_BSTScrapSet {
struct BSTBTreePolicy_Node;

struct BSTBTreePolicy {
    char field_00[0xc];
    int uiAllocatedSize;
    char field_10[8];
    BSTBTreePolicy_Node* pAvailNodes;
};

struct BSTBTreePolicy_Node {
    char field_00[0x30];
    BSTBTreePolicy_Node* pNodes[7];
    unsigned int uiUsedEntries;
};

extern void BSTObjectArenaScrapAlloc_Deallocate(BSTBTreePolicy* owner, BSTBTreePolicy_Node* node);

// Recursively releases a node and its children, either freeing or recycling it.
void BSTBTreePolicy_ClearNode_uint64_BSTScrapSet(BSTBTreePolicy* owner, BSTBTreePolicy_Node** appNode, void* arFunctor, bool abFreeMemory)
{
    BSTBTreePolicy_Node* pnode = *appNode;
    if (pnode != 0) {
        unsigned int uientry = pnode->uiUsedEntries;
        if (uientry != 0) {
            BSTBTreePolicy_Node** ppcurr = pnode->pNodes;
            do {
                BSTBTreePolicy_ClearNode_uint64_BSTScrapSet(owner, ppcurr, arFunctor, abFreeMemory);
                ++ppcurr;
                --uientry;
            } while (uientry != 0);
            BSTBTreePolicy_ClearNode_uint64_BSTScrapSet(owner, ppcurr, arFunctor, abFreeMemory);
        }
        if (abFreeMemory) {
            BSTObjectArenaScrapAlloc_Deallocate(owner, pnode);
            owner->uiAllocatedSize -= 6;
        } else {
            pnode->pNodes[0] = owner->pAvailNodes;
            pnode->uiUsedEntries = 0;
            owner->pAvailNodes = pnode;
        }
    }
    *appNode = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearNode_uint64_BSTScrapSet

// @f4 0x1426f1590  bscore/bstbtree.h:531
struct BSTObjectArenaScrapAlloc;
template <class Key> struct BSTScrapSet {
  struct Entry {
    Key key;
    Entry() {}
    Entry(const Entry &other) : key(other.key) {}
  };
};
template <class Key, class Value, class Entry, class Allocator,
          unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<unsigned __int64, unsigned __int64,
                       BSTScrapSet<unsigned __int64>::Entry,
                       BSTObjectArenaScrapAlloc, 128, false>
    UInt64ScrapTree;

template <>
class BSTBTreePolicy<unsigned __int64, unsigned __int64,
                     BSTScrapSet<unsigned __int64>::Entry,
                     BSTObjectArenaScrapAlloc, 128, false> {
  typedef unsigned __int64 Key;
  typedef BSTScrapSet<Key>::Entry Entry;
  enum { Half = 3, Capacity = 2 * Half };
  struct Node {
    Entry keys[Capacity];
    Node *children[Capacity + 1];
    unsigned size;
    void BSTBTreePolicy_ShiftRight_uint64_BSTScrapSet(unsigned, unsigned);
    void BSTBTreePolicy_MoveToNode_uint64_BSTScrapSet(unsigned, Node *, unsigned, unsigned);
  };
  struct EntryAccum {
    Entry entry;
    Node *right;
    void AdoptNodeEntry(Node *, unsigned);
  };
  struct NoOpFunctor {};
  template <class Functor> struct PreviousValueInvokedDetect {
    Functor *visitor;
    unsigned countAdded;
  };
  Node *NewNode();
  template <class Visitor>
  bool InsertEntry(Node *, unsigned &, EntryAccum &, const Key &, const Key &,
                   Visitor &, bool);
};

// src: PDB, BSTBTreePolicy::InsertEntry for the unsigned __int64 scrap set.
template <>
bool UInt64ScrapTree::InsertEntry(
    Node *node, unsigned &split, EntryAccum &result, const Key &key,
    const Key &value, PreviousValueInvokedDetect<NoOpFunctor> &existing,
    bool unique) {
  const unsigned uiused = node->size;
  unsigned uileft = 0, hi = uiused;
  while (uileft < hi) {
    const unsigned mid = (uileft + hi) >> 1;
    if (key <= node->keys[mid].key)
      hi = mid;
    else
      uileft = mid + 1;
  }
  if (hi < uiused && node->keys[hi].key == key) {
    if (!unique) {
      existing.countAdded = 0;
      return true;
    }
    existing.countAdded = 0;
    return false;
  }
  EntryAccum accum;
  accum.right = 0;
  Node *pnextNode = node->children[hi];
  if (pnextNode) {
    bool ok = InsertEntry(pnextNode, split, accum, key, value, existing, unique);
    if (!split)
      return ok;
  } else {
    accum.entry.key = key;
    split = 1;
  }
  if (uiused < Capacity) {
    node->BSTBTreePolicy_ShiftRight_uint64_BSTScrapSet(hi, uiused);
    new (node->keys + hi) Entry(accum.entry);
    node->children[hi + 1] = accum.right;
    node->size = uiused + 1;
    split = 0;
    return true;
  }
  Node *right = NewNode();
  if (hi < Half) {
    result.AdoptNodeEntry(node, Half - 1);
    const unsigned moveCount = Half - 1 - hi;
    if (moveCount) {
      size_t bytes = moveCount * sizeof(Entry);
      memmove_s(node->keys + hi + 1, bytes, node->keys + hi, bytes);
      bytes = moveCount * sizeof(Node *);
      memmove_s(node->children + 2 + hi, bytes, node->children + 1 + hi, bytes);
    }
    new (node->keys + hi) Entry(accum.entry);
    node->children[hi + 1] = accum.right;
    memcpy_s(right->keys, Half * sizeof(Entry), node->keys + Half,
             Half * sizeof(Entry));
    memcpy_s(right->children + 1, Half * sizeof(Node *),
             node->children + Half + 1, Half * sizeof(Node *));
  } else {
    unsigned dest = 0;
    const unsigned shift = hi - Half;
    if (shift) {
      result.AdoptNodeEntry(node, Half);
      const unsigned prefix = shift - 1;
      right->BSTBTreePolicy_MoveToNode_uint64_BSTScrapSet(0, node, Half + 1, prefix);
      new (right->keys + prefix) Entry(accum.entry);
      right->children[prefix + 1] = accum.right;
      dest = shift;
    } else {
      result.entry.key = accum.entry.key;
      result.right = accum.right;
    }
    if (dest < Half)
      right->BSTBTreePolicy_MoveToNode_uint64_BSTScrapSet(dest, node, Half + dest, Half - dest);
  }
  node->size = Half;
  right->size = Half;
  right->children[0] = result.right;
  result.right = right;
  return true;
}

// @f4 0x1426f1870  bscore/bstbtree.h:461
namespace ns_BSTBTreePolicy_InsertEntry_uint64_BSTScrapSet {
// Stand-ins (Q5 flagged until include/ has these).
struct Node {
    void* f00;            // +0x00
    char pad08[0x28];     // +0x08 .. +0x2f (Q4 debt)
    Node* f30;    // +0x30
    void* f38;            // +0x38
    char pad40[0x28];     // +0x40 .. +0x67 (Q4 debt)
    int uiUsedEntries;              // +0x68
};

struct BSTBTreePolicy {
    char pad00[0x08];     // Q4 debt
    int uiActiveEntry;               // +0x08
    int uiAllocatedSize;               // +0x0c
    char pad10[0x08];     // Q4 debt
    Node* pAvailNodes;   // +0x18
};

struct BSTBTreePolicy_EntryAccum {
    void* Entry;
    void* pNode;
};

struct BSTBTreePolicy_PreviousValueInvokedDetect {
    uint64_t rHandler;
    int uiUniqueKey;
};

extern bool BSTBTreePolicy_InsertEntry_uint64_PreviousValueInvokedDetect(BSTBTreePolicy*, Node*, int*, BSTBTreePolicy_EntryAccum*, void*, void*, BSTBTreePolicy_PreviousValueInvokedDetect*, bool);
extern void* BSTObjectArenaScrapAlloc_Allocate(BSTBTreePolicy*, int);

bool BSTBTreePolicy_InsertEntry_uint64_BSTScrapSet(BSTBTreePolicy* self, Node** arpNode, void* arKey, void* arValue, uint64_t arPreviousValue, bool abRequireUnique)
{
    Node* pnode = *arpNode;
    BSTBTreePolicy_EntryAccum accum;
    accum.pNode = 0;
    int uiheightModified = 0;
    BSTBTreePolicy_PreviousValueInvokedDetect pvhid;
    pvhid.rHandler = arPreviousValue;
    pvhid.uiUniqueKey = 1;
    bool bresult = BSTBTreePolicy_InsertEntry_uint64_PreviousValueInvokedDetect(self, pnode, &uiheightModified, &accum, arKey, arValue, &pvhid, abRequireUnique);
    if (uiheightModified != 0) {
        Node* n = self->pAvailNodes;
        if (n != 0) {
            self->pAvailNodes = n->f30;
        } else {
            n = (Node*)BSTObjectArenaScrapAlloc_Allocate(self, 0x80);
            self->uiAllocatedSize += 6;
        }
        n->uiUsedEntries = 1;
        n->f30 = pnode;
        n->f00 = accum.Entry;
        n->f38 = accum.pNode;
        *arpNode = n;
    }
    self->uiActiveEntry += pvhid.uiUniqueKey;
    return bresult;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_uint64_BSTScrapSet

// @f4 0x1426f1950  bscore/bstbtree.h:507
namespace ns_BSTBTreePolicy_InsertEntryAtRoot_uint64_BSTScrapSet {
struct Node {
    char field_00[0x30];
    Node* next;
    char field_38[0x30];
    uint32_t uiUsedEntries;
};

struct BSTBTreePolicy {
    char field_00[0xc];
    uint32_t uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;
};

Node* BSTObjectArenaScrapAlloc_Allocate(BSTBTreePolicy* pool, uint32_t size);
bool BSTBTreePolicy_InsertEntry_uint64_BSTScrapSet(BSTBTreePolicy* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool BSTBTreePolicy_InsertEntryAtRoot_uint64_BSTScrapSet(BSTBTreePolicy* pool, void* arKey, void* arValue, void* arPreviousValue, bool abRequireUnique)
{
    if (!pool->pRoot) {
        Node* node = pool->pAvailNodes;
        if (node) {
            pool->pAvailNodes = node->next;
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
            pool->uiAllocatedSize += 6;
        }
        node->uiUsedEntries = 0;
        pool->pRoot = node;
        node->next = 0;
    }
    return BSTBTreePolicy_InsertEntry_uint64_BSTScrapSet(pool, &pool->pRoot, arKey, arValue, arPreviousValue, abRequireUnique);
}
}   // namespace ns_BSTBTreePolicy_InsertEntryAtRoot_uint64_BSTScrapSet

// @f4 0x1426f19f0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_std_function_void_cdecl_BSFixedString {
extern char BSScript_Internal_CachedErrorMessageImpl_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_std_function_void_cdecl_BSFixedString(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_std_function_void_cdecl_BSFixedString

// @f4 0x1426f1a70  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_312354d4 {
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Slot16();
    virtual void Slot17();
    virtual void CreateStruct();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void BindNativeMethod();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Slot25();
    virtual void Slot26();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void GetSavePatcherInterface();
    virtual void RegisterForLogEvent();
    virtual void UnregisterForLogEvent();
    virtual void RegisterForStatsEvent();
    virtual void UnregisterForStatsEvent();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
public:
    void PostErrorToLogger(char* text, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_312354d4_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_312354d4_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_312354d4

// @f4 0x1426f1af0  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_37f85511 {
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Slot16();
    virtual void Slot17();
    virtual void CreateStruct();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void BindNativeMethod();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Slot25();
    virtual void Slot26();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void GetSavePatcherInterface();
    virtual void RegisterForLogEvent();
    virtual void UnregisterForLogEvent();
    virtual void RegisterForStatsEvent();
    virtual void UnregisterForStatsEvent();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
public:
    void PostErrorToLogger(char* text, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_37f85511_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_37f85511_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_37f85511

// @f4 0x1426f1b70  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_4db643e3 {
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Slot16();
    virtual void Slot17();
    virtual void CreateStruct();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void BindNativeMethod();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Slot25();
    virtual void Slot26();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void GetSavePatcherInterface();
    virtual void RegisterForLogEvent();
    virtual void UnregisterForLogEvent();
    virtual void RegisterForStatsEvent();
    virtual void UnregisterForStatsEvent();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
public:
    void PostErrorToLogger(char* text, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_4db643e3_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_4db643e3_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_4db643e3

// @f4 0x1426f1bf0  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_659ba9f0 {
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Slot16();
    virtual void Slot17();
    virtual void CreateStruct();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void BindNativeMethod();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Slot25();
    virtual void Slot26();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void GetSavePatcherInterface();
    virtual void RegisterForLogEvent();
    virtual void UnregisterForLogEvent();
    virtual void RegisterForStatsEvent();
    virtual void UnregisterForStatsEvent();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
public:
    void PostErrorToLogger(char* text, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_659ba9f0_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_659ba9f0_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_659ba9f0

// @f4 0x1426f1c70  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_e0c11438 {
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Slot16();
    virtual void Slot17();
    virtual void CreateStruct();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void BindNativeMethod();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Slot25();
    virtual void Slot26();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void GetSavePatcherInterface();
    virtual void RegisterForLogEvent();
    virtual void UnregisterForLogEvent();
    virtual void RegisterForStatsEvent();
    virtual void UnregisterForStatsEvent();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
public:
    void PostErrorToLogger(char* text, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_e0c11438_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_e0c11438_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_e0c11438

// @f4 0x1426f1cf0  bscore/bstbtree.h:966
// addr: 0x140063c60
// src: reasoned from disassembly
class TESObjectREFR;

struct NoOpSearchFunctor
{
};

// Node of the b-tree: up to 6 keys and 7 child pointers, the key count at the end.
struct BTreeSearchNode
{
    TESObjectREFR * Entries[6];
    BTreeSearchNode * pNodes[7];
    unsigned int uiUsedEntries;
};

// Descends the tree from apNode following the key arKey refers to, binary
// searching each level; true if a key compares equal, false at a null child.
bool BSTBTreePolicy_Search_uint64(BTreeSearchNode const * apNode, TESObjectREFR * const & arKey, NoOpSearchFunctor & arFunctor)
{
    BTreeSearchNode const * pnode = apNode;
    bool bResult = false;
    for (;;)
    {
        unsigned int uiCount = pnode->uiUsedEntries;
        unsigned int uiLow = 0;
        unsigned int uiright = uiCount;
        if (uiCount)
        {
            TESObjectREFR * pKey = arKey;
            while (uiLow < uiright)
            {
                unsigned int uiindex = (uiLow + uiright) >> 1;
                if (pKey <= pnode->Entries[uiindex])
                    uiright = uiindex;
                else
                    uiLow = uiindex + 1;
            }
            if (uiright < uiCount && pnode->Entries[uiright] == pKey)
            {
                bResult = true;
                break;
            }
        }
        pnode = pnode->pNodes[uiright];
        if (!pnode)
            break;
    }
    return bResult;
}

// @f4 0x1426f1d70  bscore/bstbtree.h:251
namespace ns_BSTBTreePolicy_SetAtImpl_uint64_NoOpFunctor {
struct Arg;
void BSTBTreePolicy_InsertEntryAtRoot_uint64_BSTScrapSet(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void BSTBTreePolicy_SetAtImpl_uint64_NoOpFunctor(Arg* a, Arg* arKey, Arg* arValue, Arg* arPreviousValue)
{
    BSTBTreePolicy_InsertEntryAtRoot_uint64_BSTScrapSet(a, arKey, arValue, arPreviousValue, false);
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_uint64_NoOpFunctor

// @f4 0x1426f1d90  bscore/bstbtree.h:1212
namespace ns_BSTBTree_ctor_uint64_BSTScrapSet {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTree_ctor_uint64_BSTScrapSet(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTBTree_ctor_uint64_BSTScrapSet

// @f4 0x1426f1de0  bscore/bstbtree.h:212
namespace ns_BSTBTreePolicy_ctor_uint64_BSTScrapSet {
// One block handed out by the allocator.
struct BSTBTreePolicy_Node {
    uint8_t unk00[0x30];
    void* next;     // 30
    uint8_t unk38[0x30];
    uint32_t uiUsedEntries; // 68
};

// An allocator that keeps a current block.
struct BSTBTreePolicy {
    uint64_t pScrapHeap;                 // 00
    uint32_t uiActiveEntry;                 // 08
    uint32_t uiAllocatedSize;                // 0c
    BSTBTreePolicy_Node* pRoot; // 10
    void* pAvailNodes;                // 18
};

void BSTObjectArenaScrapAllocBase_ctor(BSTBTreePolicy* allocator);
BSTBTreePolicy_Node* BSTObjectArenaScrapAlloc_Allocate(BSTBTreePolicy* allocator, uint32_t size);

// Constructor: initializes the allocator and takes its first block; its name is not known yet.
BSTBTreePolicy* BSTBTreePolicy_ctor_uint64_BSTScrapSet(BSTBTreePolicy* allocator)
{
    BSTObjectArenaScrapAllocBase_ctor(allocator);
    allocator->uiAllocatedSize = 6;
    allocator->uiActiveEntry = 0;
    allocator->pRoot = 0;
    allocator->pAvailNodes = 0;
    BSTBTreePolicy_Node* block = BSTObjectArenaScrapAlloc_Allocate(allocator, 0x80);
    block->uiUsedEntries = 0;
    block->next = 0;
    allocator->pRoot = block;
    return allocator;
}
}   // namespace ns_BSTBTreePolicy_ctor_uint64_BSTScrapSet

// @f4 0x1426f1e30  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_uint64_BSTScrapSet {
struct BTreeNode;

// A node pool for a six-slot search tree.
struct BSTHashMapBase {
    void* pScrapHeap;             // 0x00
    uint32_t uiActiveEntry;           // 0x08
    uint32_t uiAllocatedSize;           // 0x0C
    BTreeNode* pRoot;          // 0x10
    BTreeNode* pAvailNodes;      // 0x18
};

// One tree node: six keys, six child links, its parent and its count.
struct BTreeNode {
    uint64_t keys[6];         // 0x00
    BTreeNode* children[6];   // 0x30
    BTreeNode* parent;        // 0x60
    uint32_t count;           // 0x68
    uint32_t flags;           // 0x6C
    uint64_t unk70;           // 0x70
    uint64_t unk78;           // 0x78
};

void BSTObjectArenaScrapAllocBase_ctor(BSTHashMapBase* self);
void* BSTObjectArenaScrapAlloc_Allocate(BSTHashMapBase* self, uint32_t bytes);

BSTHashMapBase* BSTHashMapBase_ctor_uint64_BSTScrapSet(BSTHashMapBase* self)
{
    BSTObjectArenaScrapAllocBase_ctor(self);
    self->uiAllocatedSize = 6;
    self->uiActiveEntry = 0;
    self->pRoot = 0;
    self->pAvailNodes = 0;
    BTreeNode* node = (BTreeNode*)BSTObjectArenaScrapAlloc_Allocate(self, 0x80);
    node->count = 0;
    node->children[0] = 0;
    self->pRoot = node;
    return self;
}
}   // namespace ns_BSTHashMapBase_ctor_uint64_BSTScrapSet

// @f4 0x1426f1e80  bscore/bstscrapset.h:48
namespace ns_BSTScrapSet_unsigned_int64_ctor {
struct ScratchHeap;
struct WorkBlock
{
    void*& Next()
    {
        const size_t nextOffset = 0x30;
        return *reinterpret_cast<void**>(reinterpret_cast<char*>(this) + nextOffset);
    }

    uint32_t& Used()
    {
        const size_t usedOffset = 0x68;
        return *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(this) + usedOffset);
    }
};

struct BSTScrapSet_unsigned___int64
{
    ScratchHeap* Map_pScrapHeap;
    uint32_t Map_uiActiveEntry;
    uint32_t Map_uiAllocatedSize;
    WorkBlock* Map_pRoot;
    WorkBlock* Map_pAvailNodes;
};

BSTScrapSet_unsigned___int64* BSTObjectArenaScrapAllocBase_ctor(BSTScrapSet_unsigned___int64* pool);
WorkBlock* BSTObjectArenaScrapAlloc_Allocate(BSTScrapSet_unsigned___int64* pool, uint32_t bytes);

BSTScrapSet_unsigned___int64* BSTScrapSet_unsigned_int64_ctor(BSTScrapSet_unsigned___int64* pool)
{
    BSTObjectArenaScrapAllocBase_ctor(pool);
    pool->Map_uiAllocatedSize = 6;
    pool->Map_uiActiveEntry = 0;
    pool->Map_pRoot = 0;
    pool->Map_pAvailNodes = 0;
    WorkBlock* first = BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
    first->Used() = 0;
    first->Next() = 0;
    pool->Map_pRoot = first;
    return pool;
}
}   // namespace ns_BSTScrapSet_unsigned_int64_ctor

// @f4 0x1426f1f10  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_312354d4_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_312354d4_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* Functor;
    void* sCachedValue;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_312354d4_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->Functor = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_312354d4_vftable;
    BSFixedString_ctor(&object->sCachedValue);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_312354d4_ctor

// @f4 0x1426f1f50  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_37f85511_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_37f85511_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* Functor;
    void* sCachedValue;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_37f85511_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->Functor = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_37f85511_vftable;
    BSFixedString_ctor(&object->sCachedValue);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_37f85511_ctor

// @f4 0x1426f1f90  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4db643e3_ctor {
// vftable of BSScript::Internal::CachedErrorMessageImpl<lambda>.  src: RTTI
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_4db643e3_vftable[];

// BSFixedString default constructor.
void BSFixedString_ctor(FixedString* string);

// BSScript::Internal::CachedErrorMessageImpl<lambda>: base, the lambda's capture, the cached string.
struct ErrorMessage {
    const void* const* vftable;   // 00
    void* Functor;                // 08
    FixedString sCachedValue;  // 10

    ErrorMessage* BSScript_Internal_CachedErrorMessageImpl_lambda_4db643e3_ctor(void* lambdaCapture);
};
// ICachedErrorMessage constructor.
void BSScript_ICachedErrorMessage_ctor(ErrorMessage* message);

// src: RTTI - CachedErrorMessageImpl<lambda> constructor.
ErrorMessage* ErrorMessage::BSScript_Internal_CachedErrorMessageImpl_lambda_4db643e3_ctor(void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(this);
    Functor = aFunctor;
    vftable = BSScript_Internal_CachedErrorMessageImpl_lambda_4db643e3_vftable;
    BSFixedString_ctor(&sCachedValue);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4db643e3_ctor

// @f4 0x1426f1fd0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_659ba9f0_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_659ba9f0_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_659ba9f0_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_659ba9f0_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_659ba9f0_ctor

// @f4 0x1426f2010  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e0c11438_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_e0c11438_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_e0c11438_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_e0c11438_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e0c11438_ctor

// @f4 0x1426f2050  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_ctor {
struct CachedErrorMessageImpl { char pad00[0x8]; const void* Functor; BSFixedString sCachedValue; };   // the members used here

extern void* BSScript_Internal_CachedErrorMessageImpl_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_ctor(CachedErrorMessageImpl* apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis->Functor = reinterpret_cast<const void*>(aFunctor);
	*reinterpret_cast<void**>(apThis) = BSScript_Internal_CachedErrorMessageImpl_vftable;
	BSFixedString_ctor(&apThis->sCachedValue);
	return reinterpret_cast<void**>(apThis);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_ctor

// @f4 0x1426f20e0  bscore/bstbtree.h:237
namespace ns_BSTBTreePolicy_dtor_uint64_BSTScrapSet {
struct Node {
    uint8_t unk00[0x30];
    union {
        void* children[7];
        Node* next;
    };
    uint32_t uiUsedEntries;
};

struct BSTBTreePolicy;
extern "C" void BSTBTreePolicy_ClearNode_uint64_BSTScrapSet(BSTBTreePolicy* self, void** child, void* scratch, bool flag);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(BSTBTreePolicy* self, void* node);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(BSTBTreePolicy* self);

struct BSTBTreePolicy {
    uint64_t pScrapHeap;
    uint32_t uiActiveEntry;
    int32_t uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;

    void BSTBTreePolicy_dtor_uint64_BSTScrapSet();
};

void BSTBTreePolicy::BSTBTreePolicy_dtor_uint64_BSTScrapSet() {
    Node* r = pRoot;
    if (r != nullptr) {
        uint32_t n = r->uiUsedEntries;
        if (n != 0) {
            void** p = r->children;
            uint32_t scratch;
            do {
                BSTBTreePolicy_ClearNode_uint64_BSTScrapSet(this, p, &scratch, true);
                ++p;
            } while (--n != 0);
            BSTBTreePolicy_ClearNode_uint64_BSTScrapSet(this, p, &scratch, true);
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, r);
        uiAllocatedSize -= 6;
    }
    pRoot = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    for (Node* cur = pAvailNodes; cur != nullptr; ) {
        Node* p = cur;
        cur = cur->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, p);
    }
    uiActiveEntry = 0;
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTBTreePolicy_dtor_uint64_BSTScrapSet

// @f4 0x1426f21c0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_312354d4_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString sCachedValue;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_312354d4_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_312354d4_dtor()
{
    BSFixedString_dtor(&sCachedValue);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_312354d4_dtor

// @f4 0x1426f21e0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_37f85511_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString sCachedValue;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_37f85511_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_37f85511_dtor()
{
    BSFixedString_dtor(&sCachedValue);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_37f85511_dtor

// @f4 0x1426f2200
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4db643e3_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString sCachedValue;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_4db643e3_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_4db643e3_dtor()
{
    BSFixedString_dtor(&sCachedValue);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4db643e3_dtor

// @f4 0x1426f2220
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_659ba9f0_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString sCachedValue;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_659ba9f0_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_659ba9f0_dtor()
{
    BSFixedString_dtor(&sCachedValue);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_659ba9f0_dtor

// @f4 0x1426f2240
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e0c11438_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString sCachedValue;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_e0c11438_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_e0c11438_dtor()
{
    BSFixedString_dtor(&sCachedValue);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e0c11438_dtor

// @f4 0x1426f2260
namespace ns_BSScript_Internal_CachedErrorMessageImpl_dtor {

struct BSScript_Internal_CachedErrorMessageImpl {
    char unknown000[0x10];
    BSFixedString sCachedValue;

    void BSScript_Internal_CachedErrorMessageImpl_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(BSScript_Internal_CachedErrorMessageImpl* holder);

// Tears down the member, then the object itself.
void BSScript_Internal_CachedErrorMessageImpl::BSScript_Internal_CachedErrorMessageImpl_dtor()
{
    BSFixedString_dtor(&sCachedValue);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_dtor

// @f4 0x1426f2350  VC/functional:515
namespace ns_std_Func_class_operator_call_bool_Object {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void _Copy();
	virtual void _Move();
	virtual void _Do_call();
};

void std_Func_class_operator_call_bool_Object(char* apThis)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->_Do_call();
}
}   // namespace ns_std_Func_class_operator_call_bool_Object

// @f4 0x1426f2390
namespace ns_BSTSmartPointer_scalar_deleting_dtor_Array {
// Releases the object held by a smart pointer and reports the release to the
// allocation tracker.  The tracker is bypassed while its state is 2.

extern "C" {
void BSScript_Array_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* tracker, void* state);
void MemoryManager_Deallocate(void* tracker, void* ptr, void* tag);
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
}

extern "C" long _InterlockedDecrement(volatile long* value);

struct Array {
    long uiRefCount;
};

struct BSTSmartPointer_BSScript_Array {
    Array* pPtr;

    BSTSmartPointer_BSScript_Array* BSTSmartPointer_scalar_deleting_dtor_Array(unsigned int flags);
};

BSTSmartPointer_BSScript_Array* BSTSmartPointer_BSScript_Array::BSTSmartPointer_scalar_deleting_dtor_Array(unsigned int flags) {
    Array* object = this->pPtr;
    if (object) {
        if (_InterlockedDecrement(&object->uiRefCount) == 0) {
            BSScript_Array_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
        }
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_scalar_deleting_dtor_Array

// @f4 0x1426f2430
namespace ns_BSTSmartPointer_scalar_deleting_dtor_Struct {
// Releases the object held by a smart pointer and reports the release to the
// allocation tracker.  The tracker is bypassed while its state is 2.

extern "C" {
void BSScript_Struct_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* tracker, void* state);
void MemoryManager_Deallocate(void* tracker, void* ptr, void* tag);
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
}

extern "C" long _InterlockedDecrement(volatile long* value);

struct Struct {
    long uiRefCount;
};

struct BSTSmartPointer_BSScript_Struct {
    Struct* pPtr;

    BSTSmartPointer_BSScript_Struct* BSTSmartPointer_scalar_deleting_dtor_Struct(unsigned int flags);
};

BSTSmartPointer_BSScript_Struct* BSTSmartPointer_BSScript_Struct::BSTSmartPointer_scalar_deleting_dtor_Struct(unsigned int flags) {
    Struct* object = this->pPtr;
    if (object) {
        if (_InterlockedDecrement(&object->uiRefCount) == 0) {
            BSScript_Struct_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
        }
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_scalar_deleting_dtor_Struct

// @f4 0x1426f24d0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_312354d4 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_312354d4 {
    const void* const* vtable;
    void* Functor;
    void* sCachedValue;

    CachedErrorMessageImpl_312354d4* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_312354d4* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_312354d4* CachedErrorMessageImpl_312354d4::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&sCachedValue);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_312354d4

// @f4 0x1426f2540
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_37f85511 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_37f85511 {
    const void* const* vtable;
    void* Functor;
    void* sCachedValue;

    CachedErrorMessageImpl_37f85511* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_37f85511* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_37f85511* CachedErrorMessageImpl_37f85511::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&sCachedValue);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_37f85511

// @f4 0x1426f25b0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_4db643e3 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_4db643e3 {
    const void* const* vtable;
    void* Functor;
    void* sCachedValue;

    CachedErrorMessageImpl_4db643e3* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_4db643e3* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_4db643e3* CachedErrorMessageImpl_4db643e3::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&sCachedValue);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_4db643e3

// @f4 0x1426f2620
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_659ba9f0 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_659ba9f0 {
    const void* const* vtable;
    void* Functor;
    void* sCachedValue;

    CachedErrorMessageImpl_659ba9f0* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_659ba9f0* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_659ba9f0* CachedErrorMessageImpl_659ba9f0::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&sCachedValue);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_659ba9f0

// @f4 0x1426f2690
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_e0c11438 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_e0c11438 {
    const void* const* vtable;
    void* Functor;
    void* sCachedValue;

    CachedErrorMessageImpl_e0c11438* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_e0c11438* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_e0c11438* CachedErrorMessageImpl_e0c11438::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&sCachedValue);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_e0c11438

// @f4 0x1426f2700
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_function {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct BSScript_Internal_CachedErrorMessageImpl {
    const void* const* vtable;
    void* Functor;
    void* sCachedValue;

    BSScript_Internal_CachedErrorMessageImpl* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(BSScript_Internal_CachedErrorMessageImpl* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<std::function<void(BSFixedString&)>>, virtual slot 0 (scalar deleting destructor)
BSScript_Internal_CachedErrorMessageImpl* BSScript_Internal_CachedErrorMessageImpl::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&sCachedValue);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_function

// @f4 0x1426f2770
namespace ns_BSTScrapSet_Entry_scalar_deleting_dtor_uint64 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScrapSet_Entry_scalar_deleting_dtor_uint64(void* apArg1, unsigned char apArg2)
{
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
}   // namespace ns_BSTScrapSet_Entry_scalar_deleting_dtor_uint64

// @f4 0x1426f27e0  bscore/bstbtree.h:151
namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_uint64_BSTScrapSet {
extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* destination, uint64_t destinationSize, const void* source, uint64_t byteCount);

struct Output
{
    uint64_t Entry;
    uint64_t pNode;
};

struct BSTBTreePolicy_Node
{
    uint64_t Entries[6];
    uint64_t unknown030[2];
};

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_uint64_BSTScrapSet(Output* output, BSTBTreePolicy_Node* apNode, uint32_t auiIndex)
{
    memcpy_s(output, 8, &apNode->Entries[auiIndex], 8);
    output->pNode = apNode->unknown030[auiIndex + 1];
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_uint64_BSTScrapSet

// @f4 0x1426f2830  bscore/bstbtree.h:401
namespace ns_BSTBTreePolicy_ClearImpl_uint64_BSTScrapSet {
struct BSTBTreePolicy_Node {
    uint64_t Entries[6];
    BSTBTreePolicy_Node* pNodes[7];
    uint32_t uiUsedEntries;
};

struct BSTBTreePolicy {
    void* pScrapHeap;
    uint32_t uiActiveEntry;
    uint32_t uiAllocatedSize;
    BSTBTreePolicy_Node* pRoot;
    BSTBTreePolicy_Node* pAvailNodes;

    void Clear(bool abFreeMemory);
};

extern void BSTBTreePolicy_ClearNode_uint64_BSTScrapSet(BSTBTreePolicy* tree, BSTBTreePolicy_Node** root,
                         uint32_t* scratch, bool releaseNodes);
extern void BSTObjectArenaScrapAlloc_Deallocate(BSTBTreePolicy* tree, BSTBTreePolicy_Node* node);

// src: reasoned name from recursive tree clearing and cached-node release.
void BSTBTreePolicy::Clear(bool abFreeMemory) {
    uint32_t scratch;
    BSTBTreePolicy_ClearNode_uint64_BSTScrapSet(this, &pRoot, &scratch, abFreeMemory);
    if (abFreeMemory) {
        BSTBTreePolicy_Node* node = pAvailNodes;
        while (node) {
            BSTBTreePolicy_Node* removed = node;
            node = node->pNodes[0];
            BSTObjectArenaScrapAlloc_Deallocate(this, removed);
        }
    }
    uiActiveEntry = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearImpl_uint64_BSTScrapSet

// @f4 0x1426f2890  bscore/bstbtree.h:1122
namespace ns_BSTBTreePolicy_DeleteNode_uint64_BSTScrapSet {
struct Node { char pad00[0x30]; Node* pNodes[7]; unsigned int uiUsedEntries; };   // the members used here

void BSTObjectArenaScrapAlloc_Deallocate(void);

void BSTBTreePolicy_DeleteNode_uint64_BSTScrapSet(layout::BSTBTreePolicy_unsigned_int64_unsigned_int64* apArg1, Node* apNode, uint8_t abFreeMemory)
{
    layout::BSTBTreePolicy_unsigned_int64_unsigned_int64* obj = apArg1;
    if (abFreeMemory != 0)
    {
        BSTObjectArenaScrapAlloc_Deallocate();
        obj->uiAllocatedSize -= 6;
    }
    else
    {
        void* value = obj->pAvailNodes;
        apNode->uiUsedEntries = 0;
        apNode->pNodes[0] = reinterpret_cast<Node*>(value);
        obj->pAvailNodes = apNode;
    }
}
}   // namespace ns_BSTBTreePolicy_DeleteNode_uint64_BSTScrapSet

// @f4 0x1426f28d0  bsscript/BSScriptTypeInfo.h:137
namespace ns_BSScript_TypeInfo_GetArrayRawType {
namespace BSScript
{
    // src: PC_PDB_2019 (BSScript::IComplexType: its raw type in vtable slot 1)
    class IComplexType
    {
    public:
        virtual ~IComplexType();
        virtual int GetRawType() const;
    };

    // src: PC_PDB_2019 (BSScript::TypeInfo: one word, a raw type below kTypeCount or a complex type pointer whose low bit
    // marks an array of it)
    class TypeInfo
    {
    public:
        enum RawType : unsigned int
        {
            NONE = 0,
            OBJECT = 1,
            STRING = 2,
            INT = 3,
            FLOAT = 4,
            BOOL = 5,
            VAR = 6,
            STRUCT = 7,
            ARRAY_OBJECT = 11,
            ARRAY_STRING = 12,
            ARRAY_INT = 13,
            ARRAY_FLOAT = 14,
            ARRAY_BOOL = 15,
            ARRAY_VAR = 16,
            ARRAY_STRUCT = 17,
            kTypeCount = 18,
        };

        enum
        {
            kArrayOffset = ARRAY_OBJECT - OBJECT,
        };

        bool IsArray() const
        {
            return (eRawType >= ARRAY_OBJECT && eRawType <= ARRAY_STRUCT) || (eRawType >= kTypeCount && (uiData & 1) != 0);
        }

        IComplexType* GetComplexType() const
        {
            return reinterpret_cast<IComplexType*>(IsArray() ? uiData & ~(uintptr_t)1 : uiData);
        }

        RawType GetRawType() const
        {
            if (eRawType < kTypeCount)
                return eRawType;
            return (RawType)(GetComplexType()->GetRawType() + (IsArray() ? kArrayOffset : 0));
        }

        static RawType GetElementType(RawType aeType)
        {
            return (unsigned int)(aeType - ARRAY_OBJECT) <= ARRAY_STRUCT - ARRAY_OBJECT ? (RawType)(aeType - kArrayOffset) : aeType;
        }

        RawType GetArrayRawType() const;

        union
        {
            RawType eRawType;
            uintptr_t uiData;
        };
    };

    // The raw type of the elements of an array type (NONE when it is not an array).
    // src: PC_PDB_2019 0x1426f28d0
    TypeInfo::RawType TypeInfo::GetArrayRawType() const
    {
        return IsArray() ? GetElementType(GetRawType()) : NONE;
    }
}
}   // namespace ns_BSScript_TypeInfo_GetArrayRawType

// @f4 0x1426f2960  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_312354d4_GetErrorMsg {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return pData == other.pData; }
    const char* pData;
};

int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
extern void BSFixedString_operator_assign(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty();
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;

// Lazily formatted script error message, cached in a BSFixedString.  src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda_312354d41c9d53b3e3cca87bbffefe1f>
class CachedErrorMessage {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    const uint64_t** Functor;
    BSFixedString sCachedValue;
};

// src: RTTI (virtual slot 1 of CachedErrorMessageImpl<lambda_312354d4...>; format "Array handle 0x%016I64X is missing from the array table -...")
void CachedErrorMessage::GetMessage(BSFixedString* arMessage)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_QEmptyString_empty.BSFixedString::BSFixedString("");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (sCachedValue == BSFixedString_QEmptyString_empty) {
        char buffer[0x400];
        FormatTextBuffer(buffer, 0x400, "Array handle 0x%016I64X is missing from the array table - variable value will be cleared", **Functor);
        sCachedValue = buffer;
    }
    BSFixedString_operator_assign(arMessage, &sCachedValue);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_312354d4_GetErrorMsg

// @f4 0x1426f2a10  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_37f85511_GetErrorMsg {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return pData == other.pData; }
    const char* pData;
};

int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
extern void BSFixedString_operator_assign(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty();
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;

// Lazily formatted script error message, cached in a BSFixedString.  src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda_37f85511682b6eea3f9aa523eb769f40>
class CachedErrorMessage {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    const uint64_t** Functor;
    BSFixedString sCachedValue;
};

// src: RTTI (virtual slot 1 of CachedErrorMessageImpl<lambda_37f85511...>; format "Object handle 0x%016I64X is missing from the object table...")
void CachedErrorMessage::GetMessage(BSFixedString* arMessage)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_QEmptyString_empty.BSFixedString::BSFixedString("");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (sCachedValue == BSFixedString_QEmptyString_empty) {
        char buffer[0x400];
        FormatTextBuffer(buffer, 0x400, "Object handle 0x%016I64X is missing from the object table - variable value will be cleared", **Functor);
        sCachedValue = buffer;
    }
    BSFixedString_operator_assign(arMessage, &sCachedValue);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_37f85511_GetErrorMsg

// @f4 0x1426f2b70  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_659ba9f0_GetErrorMsg {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return pData == other.pData; }
    const char* pData;
};

int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
extern void BSFixedString_operator_assign(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty();
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;

// Lazily formatted script error message, cached in a BSFixedString.  src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda_659ba9f00f15e9e5bf969b0686b6d7f5>
class CachedErrorMessage {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    const uint64_t** Functor;
    BSFixedString sCachedValue;
};

// src: RTTI (virtual slot 1 of CachedErrorMessageImpl<lambda_659ba9f0...>; format "Struct handle 0x%016I64X is missing from the struct table...")
void CachedErrorMessage::GetMessage(BSFixedString* arMessage)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_QEmptyString_empty.BSFixedString::BSFixedString("");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (sCachedValue == BSFixedString_QEmptyString_empty) {
        char buffer[0x400];
        FormatTextBuffer(buffer, 0x400, "Struct handle 0x%016I64X is missing from the struct table - variable value will be cleared", **Functor);
        sCachedValue = buffer;
    }
    BSFixedString_operator_assign(arMessage, &sCachedValue);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_659ba9f0_GetErrorMsg

// @f4 0x1426f2cd0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_GetErrorMsg {
struct BSFixedString {
    const char* pData;
    bool operator==(const BSFixedString& rhs) const { return pData == rhs.pData; }
};

struct Provider {
    void (**vtbl)(...);
    void GetMsg(BSFixedString* dst) {
        reinterpret_cast<void (*)(Provider*, BSFixedString*)>(vtbl[2])(this, dst);
    }
};

struct std_function_void_BSFixedString {
    uint8_t pad0[0x18];
    Provider* _Impl;
};

extern "C" {
    extern uint32_t BSFixedString_QEmptyString_local_static_guard;
    extern BSFixedString BSFixedString_QEmptyString_empty;
    extern void (__cdecl *imp_Xbad_function_call_std_YAXXZ)();
    void atexit_BSFixedString_QEmptyString_empty();
    int atexit(void (*fn)());
    BSFixedString* BSFixedString_ctor_char(BSFixedString* self, const char* s);
    BSFixedString* BSFixedString_operator_assign(BSFixedString* self, const BSFixedString& rhs);
}

__declspec(noreturn) static inline void NoreturnCall() {
    imp_Xbad_function_call_std_YAXXZ();
}

struct CachedErrorMessageImpl {
    void* vtbl;
    std_function_void_BSFixedString* Functor;
    BSFixedString sCachedValue;
    void GetErrorMsg(BSFixedString* arMessage) const;
};

// Formats and caches the error message string from the provider on first query.
// src: PC_PDB_2019 0x1426f2cd0
void CachedErrorMessageImpl::GetErrorMsg(BSFixedString* arMessage) const {
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (sCachedValue == BSFixedString_QEmptyString_empty) {
        Provider* p = Functor->_Impl;
        if (!p) {
            NoreturnCall();
        }
        p->GetMsg(const_cast<BSFixedString*>(&sCachedValue));
    }
    BSFixedString_operator_assign(arMessage, sCachedValue);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_GetErrorMsg

// @f4 0x1426f2d90  bscore/bstbtree.h:952
namespace ns_BSTBTreePolicy_MoveToNode_uint64_BSTScrapSet {
// Copies a run of elements to the destination, then the matching run seven elements further on.
void BSTBTreePolicy_MoveToNode_uint64_BSTScrapSet(uint64_t* apDestNode, uint32_t auiDestIndex, const uint64_t* apSourceNode, uint32_t auiSourceIndex, uint32_t auiCount)
{
    if (auiCount != 0) {
        size_t bytes = auiCount * sizeof(uint64_t);
        size_t to = auiDestIndex;
        size_t from = auiSourceIndex;
        memcpy_s(&apDestNode[to], bytes, &apSourceNode[from], bytes);
        memcpy_s(&apDestNode[to + 7], bytes, &apSourceNode[from + 7], bytes);
    }
}
}   // namespace ns_BSTBTreePolicy_MoveToNode_uint64_BSTScrapSet

// @f4 0x1426f2e10  bscore/bstbtree.h:1100
namespace ns_BSTBTreePolicy_NewNode_uint64_BSTScrapSet {
struct Node;

extern void* BSTObjectArenaScrapAlloc_Allocate(void* pool, uint32_t size);

void* BSTBTreePolicy_NewNode_uint64_BSTScrapSet(layout::BSTBTreePolicy_unsigned_int64_unsigned_int64* pool)
{
    uint8_t* presult = reinterpret_cast<uint8_t*>(pool->pAvailNodes);
    if (presult != nullptr) {
        pool->pAvailNodes = reinterpret_cast<Node*>(*reinterpret_cast<void**>(presult + 0x30));
    } else {
        presult = static_cast<uint8_t*>(BSTObjectArenaScrapAlloc_Allocate(pool, 0x80));
        pool->uiAllocatedSize += 6;
    }
    *reinterpret_cast<void**>(presult + 0x30) = nullptr;
    *reinterpret_cast<uint32_t*>(presult + 0x68) = 0;
    return presult;
}
}   // namespace ns_BSTBTreePolicy_NewNode_uint64_BSTScrapSet

// @f4 0x1426f2e70  bscore/bstbtree.h:347
namespace ns_BSTBTreePolicy_QContainsKeyImpl_uint64 {
struct BSTBTreePolicy_Node
{
    uint64_t Entries[6];
    BSTBTreePolicy_Node* pNodes[7];
    uint32_t uiUsedEntries;
};

struct BSTBTreePolicy
{
    uint64_t pScrapHeap;
    uint64_t unk08;
    BSTBTreePolicy_Node* pRoot;
};
bool BSTBTreePolicy_QContainsKeyImpl_uint64(BSTBTreePolicy* set, const uint64_t& arKey)
{
    if (set->pRoot)
    {
        bool found = false;
        BSTBTreePolicy_Node* node = set->pRoot;
        do
        {
            uint32_t count = node->uiUsedEntries;
            uint32_t lo = 0;
            uint32_t hi = count;
            while (lo < hi)
            {
                uint32_t mid = (lo + hi) >> 1;
                if (arKey <= node->Entries[mid])
                    hi = mid;
                else
                    lo = mid + 1;
            }
            if (hi < count && node->Entries[hi] == arKey)
            {
                found = true;
                break;
            }
            node = node->pNodes[hi];
        } while (node);
        return found;
    }
    return false;
}
}   // namespace ns_BSTBTreePolicy_QContainsKeyImpl_uint64

// @f4 0x1426f2f60  bscore/bstbtree.h:259
namespace ns_BSTBTreePolicy_SetAtImpl_uint64_BSTScrapSet {
struct BSTBTreePolicy_Node {
    uint64_t Entries[6];
    BSTBTreePolicy_Node* pNodes[7];
    uint32_t uiUsedEntries;
};

struct BSTBTreePolicy {
    void* pScrapHeap;
    uint32_t uiActiveEntry;
    uint32_t uiAllocatedSize;
    BSTBTreePolicy_Node* pRoot;
    BSTBTreePolicy_Node* pAvailNodes;
};

struct BSTBTreePolicy_EntryAccum {
    uint64_t Entry;
    BSTBTreePolicy_Node* pNode;
};

struct BSTBTreePolicy_PreviousValueInvokedDetect {
    bool* rHandler;
    uint32_t uiUniqueKey;
};

BSTBTreePolicy_Node* BSTObjectArenaScrapAlloc_Allocate(BSTBTreePolicy* tree, uint32_t size);
bool BSTBTreePolicy_InsertEntry_uint64_PreviousValueInvokedDetect(BSTBTreePolicy* tree, BSTBTreePolicy_Node* node, int* split, BSTBTreePolicy_EntryAccum* result, const uint64_t* key, void* value,
                   BSTBTreePolicy_PreviousValueInvokedDetect* state, bool replace);

bool BSTBTreePolicy_SetAtImpl_uint64_BSTScrapSet(BSTBTreePolicy* tree, const uint64_t* arKey, void* arValue)
{
    if (!tree->pRoot) {
        BSTBTreePolicy_Node* node = tree->pAvailNodes;
        if (node) {
            tree->pAvailNodes = node->pNodes[0];
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
            tree->uiAllocatedSize += 6;
        }
        node->uiUsedEntries = 0;
        tree->pRoot = node;
        node->pNodes[0] = 0;
    }
    BSTBTreePolicy_Node* root = tree->pRoot;
    bool seen;
    BSTBTreePolicy_EntryAccum result;
    result.pNode = 0;
    int split = 0;
    BSTBTreePolicy_PreviousValueInvokedDetect state = { &seen, 1 };
    bool added = BSTBTreePolicy_InsertEntry_uint64_PreviousValueInvokedDetect(tree, root, &split, &result, arKey, arValue, &state, false);
    if (split) {
        BSTBTreePolicy_Node* node = tree->pAvailNodes;
        if (node) {
            tree->pAvailNodes = node->pNodes[0];
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
            tree->uiAllocatedSize += 6;
        }
        node->uiUsedEntries = 1;
        node->pNodes[0] = root;
        node->Entries[0] = result.Entry;
        node->pNodes[1] = result.pNode;
        tree->pRoot = node;
    }
    tree->uiActiveEntry += state.uiUniqueKey;
    return added;
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_uint64_BSTScrapSet

// @f4 0x1426f30d0  bscore/bstbtree.h:883
namespace ns_BSTBTreePolicy_ShiftRight_uint64_BSTScrapSet {
// Shifts the slots above index up by one in both 64-bit arrays.
void BSTBTreePolicy_ShiftRight_uint64_BSTScrapSet(uint64_t* apNode, uint32_t auiStart, uint32_t auiEnd)
{
    uint32_t count = auiEnd - auiStart;
    if (count == 0)
        return;

    memmove_s(apNode + auiStart + 1, count * sizeof(uint64_t), apNode + auiStart, count * sizeof(uint64_t));
    memmove_s(apNode + auiStart + 8, count * sizeof(uint64_t), apNode + auiStart + 7, count * sizeof(uint64_t));
}
}   // namespace ns_BSTBTreePolicy_ShiftRight_uint64_BSTScrapSet

// @f4 0x142b47680  bsscript/BSScriptVariable.cpp:33
namespace ns_init_BSScript_InvalidVarValueC {
void atexit_atonexit(void (*)());
void atexit_BSScript_InvalidVarValueC();

void init_BSScript_InvalidVarValueC()
{
    atexit_atonexit(atexit_BSScript_InvalidVarValueC);
}
}   // namespace ns_init_BSScript_InvalidVarValueC

// @f4 0x142b47690  bsscript/BSScriptVariable.cpp:32
namespace ns_init_BSScript_pInvalidArrayValueC {
void atexit_atonexit(void (*)());
void atexit_BSScript_pInvalidArrayValueC();

void init_BSScript_pInvalidArrayValueC()
{
    atexit_atonexit(atexit_BSScript_pInvalidArrayValueC);
}
}   // namespace ns_init_BSScript_pInvalidArrayValueC

// @f4 0x142b476a0  bsscript/BSScriptVariable.cpp:30
namespace ns_init_BSScript_pInvalidObjValueC {
void atexit_atonexit(void (*)());
void atexit_BSScript_pInvalidObjValueC();

void init_BSScript_pInvalidObjValueC()
{
    atexit_atonexit(atexit_BSScript_pInvalidObjValueC);
}
}   // namespace ns_init_BSScript_pInvalidObjValueC

// @f4 0x142b476b0  bsscript/BSScriptVariable.cpp:31
namespace ns_init_BSScript_pInvalidStructValueC {
void atexit_atonexit(void (*)());
void atexit_BSScript_pInvalidStructValueC();

void init_BSScript_pInvalidStructValueC()
{
    atexit_atonexit(atexit_BSScript_pInvalidStructValueC);
}
}   // namespace ns_init_BSScript_pInvalidStructValueC

// @f4 0x142b476c0  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BSScriptVariable {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BSScriptVariable;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BSScriptVariable();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BSScriptVariable()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BSScriptVariable, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BSScriptVariable);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BSScriptVariable

// @f4 0x142b476f0  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BSScriptVariable {
extern unsigned char sEmptyStateNameC_BSScriptVariable[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BSScriptVariable();

void init_BSScript_Constants_sEmptyStateNameC_BSScriptVariable()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BSScriptVariable, "");
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BSScriptVariable);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BSScriptVariable

// @f4 0x142b47720  bsscript/BSScriptVariable.cpp:29
namespace ns_init_BSScript_sInvalidStringValueC {
extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char BSFixedString_QEmptyString_empty[];
extern unsigned char sInvalidStringValueC[];
void BSFixedString_ctor_char(void*, void*);
void BSFixedString_ctor_2(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();
void atexit_BSScript_sInvalidStringValueC();

void init_BSScript_sInvalidStringValueC()
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
        BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    BSFixedString_ctor_2(sInvalidStringValueC, BSFixedString_QEmptyString_empty);
    atexit_atonexit(atexit_BSScript_sInvalidStringValueC);
}
}   // namespace ns_init_BSScript_sInvalidStringValueC

// @f4 0x142b47780  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BSScriptVariable {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BSScriptVariable;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BSScriptVariable();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BSScriptVariable()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BSScriptVariable, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BSScriptVariable);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BSScriptVariable

// @f4 0x142b477b0  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BSScriptVariable {
class BSFixedString;

extern BSFixedString sStateVarNameC_BSScriptVariable;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BSScriptVariable();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BSScriptVariable()
{
    BSFixedString_ctor_char(&sStateVarNameC_BSScriptVariable, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BSScriptVariable);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BSScriptVariable

// @f4 0x142b477e0  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptVariable {
extern unsigned char sUngroupedPropertyGroupNameC_BSScriptVariable[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptVariable();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptVariable()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BSScriptVariable, "");
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptVariable);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptVariable

// @f4 0x142c07210
namespace ns_atexit_BSScript_InvalidVarValueC {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::(anonymous namespace)::InvalidVarValueC'

extern char InvalidVarValueC;
void BSScript_Variable_Cleanup(void *object);

void atexit_BSScript_InvalidVarValueC() { BSScript_Variable_Cleanup(&InvalidVarValueC); }
}   // namespace ns_atexit_BSScript_InvalidVarValueC

// @f4 0x142c07220
namespace ns_atexit_BSScript_pInvalidArrayValueC {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

class Shared_BSScript_Array_dtor
{
public:
    ~Shared_BSScript_Array_dtor() throw();

    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }

    volatile long refCount;     // 0x00
};

extern Shared_BSScript_Array_dtor* pInvalidArrayValueC;

void atexit_BSScript_pInvalidArrayValueC()
{
    Shared_BSScript_Array_dtor* p = pInvalidArrayValueC;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
        delete p;
}
}   // namespace ns_atexit_BSScript_pInvalidArrayValueC

// @f4 0x142c07280
namespace ns_atexit_BSScript_pInvalidObjValueC {
namespace BSScript {
struct Object;
}
struct MemoryManager;

extern BSScript::Object* pInvalidObjValueC;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

uint32_t BSScript_Object_DecRef(BSScript::Object* object);
void BSScript_Object_dtor(BSScript::Object* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* object, bool aligned);

void atexit_BSScript_pInvalidObjValueC()
{
    BSScript::Object* object = pInvalidObjValueC;
    if (object && BSScript_Object_DecRef(object) == 0)
    {
        BSScript_Object_dtor(object);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
}
}   // namespace ns_atexit_BSScript_pInvalidObjValueC

// @f4 0x142c072e0
namespace ns_atexit_BSScript_pInvalidStructValueC {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed
struct BSScript_Struct {
    long uiRefCount;  // 00
};
extern BSScript_Struct* pInvalidStructValueC;
void BSScript_Struct_dtor(BSScript_Struct* object);

// Drops the reference held at 0x14671e5e8; on the last one destroys the object (BSScript_Struct_dtor) and frees it on the engine heap.
void atexit_BSScript_pInvalidStructValueC()
{
    BSScript_Struct* object = pInvalidStructValueC;
    if (object && _InterlockedDecrement(&object->uiRefCount) == 0) {
        BSScript_Struct_dtor(object);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
}
}   // namespace ns_atexit_BSScript_pInvalidStructValueC

// @f4 0x142c07340
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sBaseObjectNameC'

extern char sBaseObjectNameC_BSScriptVariable;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BSScriptVariable() { BSFixedString_dtor(&sBaseObjectNameC_BSScriptVariable); }

// @f4 0x142c07350
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BSScriptVariable {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sEmptyStateNameC'

extern char sEmptyStateNameC_BSScriptVariable;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BSScriptVariable() { BSFixedString_dtor(&sEmptyStateNameC_BSScriptVariable); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BSScriptVariable

// @f4 0x142c07360
namespace ns_atexit_BSScript_sInvalidStringValueC {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::(anonymous namespace)::sInvalidStringValueC'

extern char sInvalidStringValueC;
void BSFixedString_dtor(void *object);

void atexit_BSScript_sInvalidStringValueC() { BSFixedString_dtor(&sInvalidStringValueC); }
}   // namespace ns_atexit_BSScript_sInvalidStringValueC

// @f4 0x142c07370
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BSScriptVariable {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sSelfVarNameC'

extern char sSelfVarNameC_BSScriptVariable;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BSScriptVariable() { BSFixedString_dtor(&sSelfVarNameC_BSScriptVariable); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BSScriptVariable

// @f4 0x142c07380
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BSScriptVariable {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sStateVarNameC'

extern char sStateVarNameC_BSScriptVariable;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BSScriptVariable() { BSFixedString_dtor(&sStateVarNameC_BSScriptVariable); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BSScriptVariable

// @f4 0x142c07390
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptVariable {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sUngroupedPropertyGroupNameC'

extern char sUngroupedPropertyGroupNameC_BSScriptVariable;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptVariable() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BSScriptVariable); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptVariable
