// Functions of bsscript/BSScriptVariable in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1426ef070
namespace ns_BSScript_Variable_FromString {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& rhs);

    const char* data;
};

extern __declspec(thread) uint32_t etMemContextS_2;

struct SavedContext
{
    uint32_t value;
};

struct ScriptTypeInfo
{
    uint32_t BSScript_TypeInfo_GetRawType() const;

    uint64_t raw;
};

struct ScriptVariable
{
    void BSScript_Variable_Cleanup();
    void BSScript_Variable_FromString(const BSFixedString& text);

    ScriptTypeInfo type;
    void* value;
};

void ScriptVariable::BSScript_Variable_FromString(const BSFixedString& text)
{
    if (type.BSScript_TypeInfo_GetRawType() == 2)
    {
        SavedContext saved = { etMemContextS_2 };
        etMemContextS_2 = 0x12;
        BSScript_Variable_Cleanup();
        new (&value) BSFixedString(text);
        etMemContextS_2 = saved.value;
    }
}
}   // namespace ns_BSScript_Variable_FromString

// @f4 0x1426ef370
namespace ns_BSScript_Variable_FromVar {
class MemoryManager;
namespace BSScript {
class TypeInfo;
class Variable;
}
namespace BSScript {
class TypeInfo {
public:
    enum RawType {};
public:
    BSScript::TypeInfo::RawType GetRawType() const;
};
class Variable {
public:
    void FromVar(BSScript::Variable const & apValue);
private:
    void Cleanup();
    void Assign(BSScript::Variable const &);
};
}
class MemoryManager {
    friend class BSScript::Variable;
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern __declspec(thread) uint32_t etMemContextS_2;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x1426ef370
void BSScript::Variable::FromVar(BSScript::Variable const & apValue)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)&apValue;
    uint32_t RVar2;
    uint8_t *this_00;

    RVar2 = ((uint32_t)(((BSScript::TypeInfo *)((uint8_t *)self))->GetRawType()));
    if ((RVar2 == 6) && (RVar2 = ((uint32_t)(((BSScript::TypeInfo *)((uint8_t *)a1))->GetRawType())), RVar2 != 6)) {
        MemoryContextScope ctx0(0x12);
        ((BSScript::Variable *)(self))->Cleanup();
        RVar2 = ((uint32_t)(((BSScript::TypeInfo *)((uint8_t *)a1))->GetRawType()));
        if (RVar2 == 0) {
            *(uint64_t *)(self + 8) = 0;
        }
        else {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
            }
            uint8_t *mem = ((uint8_t *)(((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x10, 0, false)));
            if (mem != (uint8_t *)0x0) {
                *(uint64_t *)mem = 0;
                *(uint32_t *)mem = 0;
                *(uint64_t *)(mem + 8) = 0;
                ((BSScript::Variable *)(mem))->Assign(*(BSScript::Variable const *)(a1));
                this_00 = mem;
            }
            else {
                this_00 = 0;
            }
            *(uint8_t **)(self + 8) = this_00;
        }
    }
    return;
}
}   // namespace ns_BSScript_Variable_FromVar

// @f4 0x1426ef530
namespace ns_BSScript_Variable_PreSave {
// src: PC_PDB_2019 0x1426ef530

// src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    void* pData;
};

namespace BSScript {
// src: PC_PDB_2019 (class name)
class ObjectTypeInfo {
public:
    const BSFixedString& GetName() const { return sName; }

    char pad00[0x10];
    BSFixedString sName;
};

// src: PC_PDB_2019 (class name)
class StructTypeInfo {
public:
    const BSFixedString& GetName() const { return sName; }

    char pad00[0x10];
    BSFixedString sName;
};

namespace Internal {
// src: PC_PDB_2019 (class name)
class WritableStringTable {
public:
    void AddToStringTable(const BSFixedString& aString);
};
}

// src: PC_PDB_2019 (class name)
class IVMSaveLoadInterface {
public:
    virtual ~IVMSaveLoadInterface();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual Internal::WritableStringTable& GetWritableStringTable();
};

// src: PC_PDB_2019 (class name)
class IComplexType {
public:
    virtual ~IComplexType();
    virtual unsigned int GetRawType() const;
};

// src: PC_PDB_2019 (class name)
class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5,
        kVar = 6,
        kStruct = 7,
        kArrayStart = 11,
        kArrayEnd = 17,
        kComplexStart = 18
    };

    TypeInfo() : uiRawType(0) { SetRawType(kNone); }
    void SetRawType(RawType aeType) { *reinterpret_cast<uint32_t*>(&uiRawType) = static_cast<uint32_t>(aeType); }

    RawType GetRawType() const;
    ObjectTypeInfo* GetObjectTypeInfo() const;
    StructTypeInfo* GetStructTypeInfo() const;
    ObjectTypeInfo* GetArrayObjectTypeInfo() const;
    StructTypeInfo* GetArrayStructTypeInfo() const;

    bool IsArray() const
    {
        uint32_t uiType = static_cast<uint32_t>(uiRawType);
        return (uiType >= kArrayStart && uiType <= kArrayEnd) || (uiType >= kComplexStart && (uiRawType & 1) != 0);
    }

    IComplexType* GetComplexType() const
    {
        return reinterpret_cast<IComplexType*>(IsArray() ? (uiRawType & ~1ui64) : uiRawType);
    }

    __forceinline unsigned int GetUnmangledRawType() const
    {
        if (static_cast<uint32_t>(uiRawType) < kComplexStart) {
            return static_cast<uint32_t>(uiRawType);
        }
        return GetComplexType()->GetRawType() + (IsArray() ? 10 : 0);
    }

    unsigned __int64 uiRawType;
};

class Variable;
extern Variable InvalidVarValueC;

// src: PC_PDB_2019 (class name)
class Variable {
public:
    Variable() : VarType(), uiValue(0) {}
    Variable(const Variable& arOther) : VarType(), uiValue(0) { Assign(arOther); }
    ~Variable() { Cleanup(); }

    bool IsArray() const { return VarType.IsArray(); }
    bool IsVar() const { return VarType.GetRawType() == TypeInfo::kVar; }

    const BSFixedString& AsStringReference() const;
    Variable AsVar() const
    {
        if (IsVar() && uiValue) {
            return *reinterpret_cast<const Variable*>(uiValue);
        }
        return InvalidVarValueC;
    }

    void PreSave(IVMSaveLoadInterface& arSaveLoadInterface) const;

private:
    void Assign(const Variable& arOther);
    void Cleanup();

public:
    TypeInfo VarType;
    unsigned __int64 uiValue;
};

// src: PC_PDB_2019 0x1426ef530
void Variable::PreSave(IVMSaveLoadInterface& arSaveLoadInterface) const
{
    TypeInfo::RawType eType = VarType.GetRawType();
    if (IsArray()) {
        if (VarType.IsArray()) {
            unsigned int uiElement = VarType.GetUnmangledRawType();
            if (uiElement >= TypeInfo::kArrayStart && uiElement <= TypeInfo::kArrayEnd) {
                uiElement -= 10;
            }
            if (uiElement == TypeInfo::kObject) {
                ObjectTypeInfo* pInfo = VarType.GetArrayObjectTypeInfo();
                if (pInfo) {
                    arSaveLoadInterface.GetWritableStringTable().AddToStringTable(pInfo->GetName());
                }
            } else if (uiElement == TypeInfo::kStruct) {
                StructTypeInfo* pInfo = VarType.GetArrayStructTypeInfo();
                if (pInfo) {
                    arSaveLoadInterface.GetWritableStringTable().AddToStringTable(pInfo->GetName());
                }
            }
        }
    } else if (eType == TypeInfo::kObject) {
        ObjectTypeInfo* pInfo = VarType.GetObjectTypeInfo();
        if (pInfo) {
            arSaveLoadInterface.GetWritableStringTable().AddToStringTable(pInfo->GetName());
        }
    } else if (eType == TypeInfo::kStruct) {
        StructTypeInfo* pInfo = VarType.GetStructTypeInfo();
        if (pInfo) {
            arSaveLoadInterface.GetWritableStringTable().AddToStringTable(pInfo->GetName());
        }
    } else if (eType == TypeInfo::kString) {
        const BSFixedString& sString = AsStringReference();
        arSaveLoadInterface.GetWritableStringTable().AddToStringTable(sString);
    } else if (eType == TypeInfo::kVar) {
        Variable kVar = AsVar();
        kVar.PreSave(arSaveLoadInterface);
    }
}
}
}   // namespace ns_BSScript_Variable_PreSave

// @f4 0x1426ef6f0
namespace ns_BSScript_Variable_WriteVariable {
// src: PC_PDB_2019 0x1426ef6f0

// src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    void* pData;
};

namespace BSStorageDefs {
// src: PC_PDB_2019 (enum name)
enum ErrorCode {
    kSuccess = 0
};
// src: PC_PDB_2019 (class name)
struct StreamBuffer {
    char pad00[0x10];
    char* pPos;
};
}

// src: PC_PDB_2019 (class name)
class BSStorage {
public:
    virtual ~BSStorage();
    virtual void Vf08();
    virtual void Vf10();
    virtual void Vf18();
    virtual void Vf20();
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiSize, const char* apData);

    template <class T>
    BSStorageDefs::ErrorCode Write(T aValue);

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiSize);

public:
    unsigned int uiRefCount;
    BSStorageDefs::StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;
};

// src: PC_PDB_2019 (class name)
template <>
__forceinline BSStorageDefs::ErrorCode BSStorage::Write<unsigned char>(unsigned char aValue)
    {
        BSStorageDefs::ErrorCode eResult;
        if (UseStreamBuffer && upStreamBuffer) {
            eResult = PrepareStreamBuffer(sizeof(aValue));
            if (eResult == BSStorageDefs::kSuccess) {
                BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer;
                *reinterpret_cast<unsigned char*>(pBuffer->pPos) = aValue;
                pBuffer->pPos += sizeof(aValue);
            }
        } else {
            eResult = Write(sizeof(aValue), reinterpret_cast<const char*>(&aValue));
        }
        return eResult;
    }

namespace BSScript {
// src: PC_PDB_2019 (class name)
class Object {
public:
    ~Object();
    void IncRef();
    unsigned int DecRef();
    void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }
};

// src: PC_PDB_2019 (class name)
class Struct {
public:
    ~Struct();
    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }
    void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }
    unsigned int uiRefCount;
};

// src: PC_PDB_2019 (class name)
class Array;

// src: PC_PDB_2019 (class name)
template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& o) : pPtr(o.pPtr) { if (pPtr) pPtr->IncRef(); }
    ~BSTSmartPointer() { if (pPtr && pPtr->DecRef() == 0) delete pPtr; }
    T* get() const { return pPtr; }
    operator T*() const { return pPtr; }
    T* pPtr;
};

// src: PC_PDB_2019 (class name)
class ObjectTypeInfo {
public:
    const BSFixedString& GetName() const { return sName; }
    char pad00[0x10];
    BSFixedString sName;
};

// src: PC_PDB_2019 (class name)
class StructTypeInfo {
public:
    const BSFixedString& GetName() const { return sName; }
    char pad00[0x10];
    BSFixedString sName;
};

namespace Internal {
// src: PC_PDB_2019 (class name)
class WritableStringTable {
public:
    bool WriteString(BSStorage& arStorage, const BSFixedString& aString) const;
};
}

// src: PC_PDB_2019 (class name)
class IVMSaveLoadInterface {
public:
    virtual ~IVMSaveLoadInterface();
    virtual void unk01() const;
    virtual void unk02() const;
    virtual void unk03() const;
    virtual void unk04() const;
    virtual void unk05() const;
    virtual void unk06() const;
    virtual void unk07() const;
    virtual unsigned __int64 GetObjectSaveID(Object* apObject) const;
    virtual void unk09() const;
    virtual void unk10() const;
    virtual void unk11() const;
    virtual unsigned __int64 GetStructSaveID(Struct* apStruct) const;
    virtual void unk13() const;
    virtual void unk14() const;
    virtual unsigned __int64 GetArraySaveID(Array* apArray) const;
    virtual void unk16() const;
    virtual void unk17() const;
    virtual void unk18() const;
    virtual const Internal::WritableStringTable& GetWritableStringTable() const;
};

// src: PC_PDB_2019 (class name)
class IComplexType {
public:
    virtual ~IComplexType();
    virtual unsigned int GetRawType() const;
};

// src: PC_PDB_2019 (class name)
class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5,
        kVar = 6,
        kStruct = 7,
        kArrayStart = 11,
        kArrayEnd = 17,
        kComplexStart = 18
    };

    TypeInfo() : uiRawType(0) { SetRawType(kNone); }
    void SetRawType(RawType aeType) { *reinterpret_cast<uint32_t*>(&uiRawType) = static_cast<uint32_t>(aeType); }

    RawType GetRawType() const;
    ObjectTypeInfo* GetObjectTypeInfo() const;
    StructTypeInfo* GetStructTypeInfo() const;
    ObjectTypeInfo* GetArrayObjectTypeInfo() const;
    StructTypeInfo* GetArrayStructTypeInfo() const;

    bool IsArray() const
    {
        uint32_t uiType = static_cast<uint32_t>(uiRawType);
        return (uiType >= kArrayStart && uiType <= kArrayEnd) || (uiType >= kComplexStart && (uiRawType & 1) != 0);
    }

    IComplexType* GetComplexType() const
    {
        return reinterpret_cast<IComplexType*>(IsArray() ? (uiRawType & ~1ui64) : uiRawType);
    }

    __forceinline unsigned int GetUnmangledRawType() const
    {
        if (static_cast<uint32_t>(uiRawType) < kComplexStart) {
            return static_cast<uint32_t>(uiRawType);
        }
        return GetComplexType()->GetRawType() + (IsArray() ? 10 : 0);
    }

    unsigned __int64 uiRawType;
};

class Variable;
extern Variable InvalidVarValueC;
extern BSTSmartPointer<Object> pInvalidObjValueC;
extern BSTSmartPointer<Struct> pInvalidStructValueC;
extern BSTSmartPointer<Array> pInvalidArrayValueC;

// src: PC_PDB_2019 (class name)
class Variable {
public:
    Variable() : VarType(), uiValue(0) {}
    Variable(const Variable& arOther) : VarType(), uiValue(0) { Assign(arOther); }
    ~Variable() { Cleanup(); }

    bool IsArray() const { return VarType.IsArray(); }
    bool IsObject() const { return VarType.GetRawType() == TypeInfo::kObject; }
    bool IsStruct() const { return VarType.GetRawType() == TypeInfo::kStruct; }
    bool IsVar() const { return VarType.GetRawType() == TypeInfo::kVar; }

    const BSTSmartPointer<Object>& GetObject() const
    {
        return *(IsObject() ? reinterpret_cast<const BSTSmartPointer<Object>*>(&uiValue) : &pInvalidObjValueC);
    }
    const BSTSmartPointer<Struct>& GetStruct() const
    {
        return *(IsStruct() ? reinterpret_cast<const BSTSmartPointer<Struct>*>(&uiValue) : &pInvalidStructValueC);
    }
    const BSTSmartPointer<Array>& GetArray() const
    {
        return *(IsArray() ? reinterpret_cast<const BSTSmartPointer<Array>*>(&uiValue) : &pInvalidArrayValueC);
    }

    const BSFixedString& AsStringReference() const;
    Variable AsVar() const
    {
        if (IsVar() && uiValue) {
            return *reinterpret_cast<const Variable*>(uiValue);
        }
        return InvalidVarValueC;
    }

    bool WriteVariable(BSStorage& arStorage, const IVMSaveLoadInterface& aSaveLoadInterface) const;

private:
    void Assign(const Variable& arOther);
    void Cleanup();

public:
    TypeInfo VarType;
    unsigned __int64 uiValue;
};

// src: PC_PDB_2019 0x1426ef6f0
bool Variable::WriteVariable(BSStorage& arStorage, const IVMSaveLoadInterface& aSaveLoadInterface) const
{
    bool bResult = arStorage.Write<unsigned char>(static_cast<unsigned char>(VarType.GetRawType())) == BSStorageDefs::kSuccess;
    if (IsArray()) {
        if (VarType.IsArray()) {
            unsigned int uiElement = VarType.GetUnmangledRawType();
            if (uiElement >= TypeInfo::kArrayStart && uiElement <= TypeInfo::kArrayEnd) {
                uiElement -= 10;
            }
            if (uiElement == TypeInfo::kObject) {
                ObjectTypeInfo* pInfo = VarType.GetArrayObjectTypeInfo();
                bResult = pInfo && bResult && aSaveLoadInterface.GetWritableStringTable().WriteString(arStorage, pInfo->GetName());
            } else if (uiElement == TypeInfo::kStruct) {
                StructTypeInfo* pInfo = VarType.GetArrayStructTypeInfo();
                bResult = pInfo && bResult && aSaveLoadInterface.GetWritableStringTable().WriteString(arStorage, pInfo->GetName());
            }
        }
        unsigned __int64 uiID = 0;
        Array* pArray = GetArray().get();
        if (pArray) {
            uiID = aSaveLoadInterface.GetArraySaveID(pArray);
        }
        bResult = bResult && arStorage.Write<unsigned __int64>(uiID) == BSStorageDefs::kSuccess;
    } else {
        switch (VarType.GetRawType()) {
        case TypeInfo::kObject: {
            ObjectTypeInfo* pInfo = VarType.GetObjectTypeInfo();
            bResult = pInfo && bResult && aSaveLoadInterface.GetWritableStringTable().WriteString(arStorage, pInfo->GetName());
            Object* pObject = GetObject().get();
            if (pObject) {
                pObject->IncRef();
            }
            unsigned __int64 uiID = 0;
            if (pObject) {
                uiID = aSaveLoadInterface.GetObjectSaveID(pObject);
            }
            bResult = bResult && arStorage.Write<unsigned __int64>(uiID) == BSStorageDefs::kSuccess;
            if (pObject && pObject->DecRef() == 0) {
                delete pObject;
            }
        } break;
        case TypeInfo::kString:
            bResult = bResult && aSaveLoadInterface.GetWritableStringTable().WriteString(arStorage, AsStringReference());
            break;
        case TypeInfo::kVar:
            bResult = bResult && AsVar().WriteVariable(arStorage, aSaveLoadInterface);
            break;
        case TypeInfo::kStruct: {
            StructTypeInfo* pInfo = VarType.GetStructTypeInfo();
            bResult = pInfo && bResult && aSaveLoadInterface.GetWritableStringTable().WriteString(arStorage, pInfo->GetName());
            Struct* pStruct = GetStruct().get();
            if (pStruct) {
                pStruct->IncRef();
            }
            unsigned __int64 uiID = 0;
            if (pStruct) {
                uiID = aSaveLoadInterface.GetStructSaveID(pStruct);
            }
            bResult = bResult && arStorage.Write<unsigned __int64>(uiID) == BSStorageDefs::kSuccess;
            if (pStruct && pStruct->DecRef() == 0) {
                delete pStruct;
            }
        } break;
        default:
            bResult = bResult && arStorage.Write<unsigned int>(static_cast<unsigned int>(uiValue)) == BSStorageDefs::kSuccess;
            break;
        }
    }
    return bResult;
}
}
}   // namespace ns_BSScript_Variable_WriteVariable

// @f4 0x1426efb50
namespace ns_BSScript_Variable_ReadVariable {
// src: PC_PDB_2019 0x1426efb50 BSScript::Variable::ReadVariable (BSScript/BSScriptVariable.cpp)

extern __declspec(thread) int32_t etMemContextS_2;
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    void Restore() { etMemContextS_2 = saved; }
    int32_t saved;
};

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* data;
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RC = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { if (T* p = pPtr) { if (p->DecRef() == 0) delete p; } }
    operator T*() const { return pPtr; }
    T* pPtr;
};

class BSIntrusiveRefCounted {
public:
    uint32_t DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }
    uint32_t uiRefCount;
};

class BSStorage {
public:
    virtual ~BSStorage();
    virtual void Unk_08() const;
    virtual void Unk_10() const;
    virtual void Unk_18() const;
    virtual int Read(uint64_t auiBytes, void* apBuffer) const;
};

template <class T> inline bool ReadValue(const BSStorage& aStorage, T& arValue)
{
    __declspec(align(8)) T temp;
    if (aStorage.Read(sizeof(T), &temp) != 0)
        return false;
    arValue = temp;
    return true;
}

extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_4db643e3_vftable;
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_e0c11438_vftable;
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_659ba9f0_vftable;
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_37f85511_vftable;
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_312354d4_vftable;

namespace BSScript {
class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
};
class StructTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~StructTypeInfo();
};
class Object {
public:
    ~Object();
    uint32_t DecRef();
    void IncRef();
    static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }
};
class Struct {
public:
    ~Struct();
    uint32_t DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }
    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }
    uint32_t uiRefCount;
};
class Array {
public:
    ~Array();
    uint32_t DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }
    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }
    uint32_t uiRefCount;
};

class TypeInfo {
public:
    enum RawType {
        kNoType, kObject, kString, kInt, kFloat, kBool, kVar, kStruct,
        kArrayStart = 11, kObjectArray = 11, kStringArray, kIntArray, kFloatArray, kBoolArray, kVarArray, kStructArray,
        kArrayEnd
    };
    TypeInfo() { data.pComplexType = 0; data.eRawType = kNoType; }
    TypeInfo(RawType aType) { data.pComplexType = 0; data.eRawType = aType; }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& apType, bool abArray);
    TypeInfo(const BSTSmartPointer<StructTypeInfo>& apType, bool abArray);
    void Clear() { data.pComplexType = 0; data.eRawType = kNoType; }
    RawType GetRawType() const;
    bool IsArray() const
    {
        const uint32_t uiType = data.eRawType;
        if (uiType - kArrayStart <= kStructArray - kArrayStart)
            return true;
        if (uiType >= kArrayEnd && (uiType & 1))
            return true;
        return false;
    }
    union {
        RawType eRawType;
        void* pComplexType;
    } data;
};

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& arMsg) const = 0;
};

class ErrorLogger {
public:
    enum Severity { kInfo, kWarning, kError, kFatal };
};

namespace Internal {
class ReadableStringTable {
public:
    bool ReadString(const BSStorage& aStorage, BSFixedString& arString) const;
};
class __declspec(novtable) LambdaErrorMessage : public ICachedErrorMessage {
public:
    LambdaErrorMessage(const void* const* apVtable, const void* apLambda)
        : pLambda((*reinterpret_cast<const void* const**>(this) = apVtable, apLambda)) {}
    virtual void GetErrorMsg(BSFixedString& arMsg) const;
    const void* pLambda;
    BSFixedString sMessage;
};
}

class IVMSaveLoadInterface {
public:
    virtual ~IVMSaveLoadInterface();
    virtual void Unk_01() const; virtual void Unk_02() const; virtual void Unk_03() const;
    virtual void Unk_04() const; virtual void Unk_05() const; virtual void Unk_06() const;
    virtual void Unk_07() const; virtual void Unk_08() const; virtual void Unk_09() const;
    virtual bool GetObject(uint64_t auiHandle, const TypeInfo& aType, BSTSmartPointer<Object>& arObject) const;
    virtual void Unk_0B() const; virtual void Unk_0C() const; virtual void Unk_0D() const;
    virtual bool GetStruct(uint64_t auiHandle, BSTSmartPointer<Struct>& arStruct) const;
    virtual void Unk_0F() const; virtual void Unk_10() const;
    virtual bool GetArray(uint64_t auiHandle, BSTSmartPointer<Array>& arArray) const;
    virtual void Unk_12() const; virtual void Unk_13() const; virtual void Unk_14() const;
    virtual const Internal::ReadableStringTable& GetReadableStringTable() const;
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void Unk_01(); virtual void Unk_02(); virtual void Unk_03(); virtual void Unk_04();
    virtual void Unk_05(); virtual void Unk_06(); virtual void Unk_07();
    virtual bool GetScriptObjectType(const BSFixedString& asName, BSTSmartPointer<ObjectTypeInfo>& arType);
    virtual void Unk_09(); virtual void Unk_0A(); virtual void Unk_0B(); virtual void Unk_0C();
    virtual void Unk_0D(); virtual void Unk_0E(); virtual void Unk_0F(); virtual void Unk_10();
    virtual void Unk_11(); virtual void Unk_12();
    virtual bool GetScriptStructType(const BSFixedString& asName, BSTSmartPointer<StructTypeInfo>& arType);
    virtual void Unk_14(); virtual void Unk_15(); virtual void Unk_16(); virtual void Unk_17();
    virtual void Unk_18(); virtual void Unk_19(); virtual void Unk_1A(); virtual void Unk_1B();
    virtual void Unk_1C(); virtual void Unk_1D(); virtual void Unk_1E(); virtual void Unk_1F();
    virtual void Unk_20(); virtual void Unk_21(); virtual void Unk_22(); virtual void Unk_23();
    virtual void Unk_24(); virtual void Unk_25(); virtual void Unk_26(); virtual void Unk_27();
    virtual void Unk_28(); virtual void Unk_29(); virtual void Unk_2A(); virtual void Unk_2B();
    virtual void Unk_2C(); virtual void Unk_2D(); virtual void Unk_2E(); virtual void Unk_2F();
    virtual void Unk_30(); virtual void Unk_31(); virtual void Unk_32(); virtual void Unk_33();
    virtual void Unk_34(); virtual void Unk_35(); virtual void Unk_36(); virtual void Unk_37();
    virtual void Unk_38(); virtual void Unk_39(); virtual void Unk_3A(); virtual void Unk_3B();
    virtual void Unk_3C();
    virtual void PostCachedErrorToLogger(const ICachedErrorMessage& arMessage, ErrorLogger::Severity aeSeverity);
};

class Variable {
public:
    Variable() : uiValue(0) {}
    ~Variable() { Cleanup(); }
    bool ReadVariable(const BSStorage& aStorage, const IVMSaveLoadInterface& aSaveLoadInterface, IVirtualMachine& arVM, bool& arbDataValid);
    void FromObject(const BSTSmartPointer<Object>& apObject);
    void FromString(const BSFixedString& asString);
    void FromVar(const Variable& aVar);
    void FromStruct(const BSTSmartPointer<Struct>& apStruct);
    void FromArray(const BSTSmartPointer<Array>& apArray);
    void SetToNone();
private:
    void Cleanup();
public:
    TypeInfo VarType;
    uint64_t uiValue;
};

void Variable::FromObject(const BSTSmartPointer<Object>& apObject)
{
    if (VarType.GetRawType() == TypeInfo::kObject) {
        MemoryContextScope scope(0x12);
        Cleanup();
        Object* p = apObject.pPtr;
        uiValue = reinterpret_cast<uint64_t>(p);
        if (p)
            p->IncRef();
        scope.Restore();
    }
}

void Variable::FromStruct(const BSTSmartPointer<Struct>& apStruct)
{
    if (VarType.GetRawType() == TypeInfo::kStruct) {
        MemoryContextScope scope(0x12);
        Cleanup();
        Struct* p = apStruct.pPtr;
        uiValue = reinterpret_cast<uint64_t>(p);
        if (p)
            p->IncRef();
        scope.Restore();
    }
}

void Variable::FromArray(const BSTSmartPointer<Array>& apArray)
{
    if (VarType.IsArray()) {
        MemoryContextScope scope(0x12);
        Cleanup();
        Array* p = apArray.pPtr;
        uiValue = reinterpret_cast<uint64_t>(p);
        if (p)
            p->IncRef();
        scope.Restore();
    }
}

bool Variable::ReadVariable(const BSStorage& aStorage, const IVMSaveLoadInterface& aSaveLoadInterface, IVirtualMachine& arVM, bool& arbDataValid)
{
    MemoryContextScope scope(0x12);
    Cleanup();

    bool bthisVariableIsValid;
    unsigned char ucType = 0;
    bool bresult = ReadValue(aStorage, ucType)
        && (ucType <= TypeInfo::kStruct || (ucType >= TypeInfo::kArrayStart && ucType < TypeInfo::kArrayEnd));
    bool bdataValid = true;
    bthisVariableIsValid = true;
    if (bresult)
        VarType = TypeInfo(static_cast<TypeInfo::RawType>(ucType));
    else
        VarType.Clear();

    if (ucType == TypeInfo::kObject || ucType == TypeInfo::kObjectArray) {
        BSTSmartPointer<ObjectTypeInfo> pobjType;
        BSFixedString stypeName;
        bresult = bresult && aSaveLoadInterface.GetReadableStringTable().ReadString(aStorage, stypeName);
        if (arVM.GetScriptObjectType(stypeName, pobjType) && pobjType) {
            VarType = TypeInfo(pobjType, ucType == TypeInfo::kObjectArray);
        } else {
            bthisVariableIsValid = false;
            const BSFixedString* const pname = &stypeName;
            Internal::LambdaErrorMessage msg(&BSScript_Internal_CachedErrorMessageImpl_lambda_e0c11438_vftable, &pname);
            arVM.PostCachedErrorToLogger(msg, ErrorLogger::kError);
        }
    } else if (ucType == TypeInfo::kStruct || ucType == TypeInfo::kStructArray) {
        BSTSmartPointer<StructTypeInfo> pstructType;
        BSFixedString stypeName;
        bresult = bresult && aSaveLoadInterface.GetReadableStringTable().ReadString(aStorage, stypeName);
        if (arVM.GetScriptStructType(stypeName, pstructType) && pstructType) {
            VarType = TypeInfo(pstructType, ucType == TypeInfo::kStructArray);
        } else {
            bthisVariableIsValid = false;
            const BSFixedString* const pname = &stypeName;
            Internal::LambdaErrorMessage msg(&BSScript_Internal_CachedErrorMessageImpl_lambda_4db643e3_vftable, &pname);
            arVM.PostCachedErrorToLogger(msg, ErrorLogger::kError);
        }
    }

    if (VarType.IsArray()) {
        uint64_t uiobjHandle = 0;
        bresult = bresult && ReadValue(aStorage, uiobjHandle);
        if (bresult) {
            if (!uiobjHandle) {
                FromArray(BSTSmartPointer<Array>());
            } else {
                BSTSmartPointer<Array> parray;
                if (aSaveLoadInterface.GetArray(uiobjHandle, parray) && parray) {
                    FromArray(parray);
                } else {
                    bdataValid = false;
                    const uint64_t* const phandle = &uiobjHandle;
                    Internal::LambdaErrorMessage msg(&BSScript_Internal_CachedErrorMessageImpl_lambda_312354d4_vftable, &phandle);
                    arVM.PostCachedErrorToLogger(msg, ErrorLogger::kError);
                }
            }
        }
    } else {
        switch (VarType.GetRawType()) {
        case TypeInfo::kObject: {
            uint64_t uiobjHandle = 0;
            bresult = bresult && ReadValue(aStorage, uiobjHandle);
            if (bresult) {
                if (!uiobjHandle) {
                    FromObject(BSTSmartPointer<Object>());
                } else {
                    BSTSmartPointer<Object> pobj;
                    if (aSaveLoadInterface.GetObject(uiobjHandle, VarType, pobj) && pobj) {
                        FromObject(pobj);
                    } else {
                        bdataValid = false;
                        const uint64_t* const phandle = &uiobjHandle;
                        Internal::LambdaErrorMessage msg(&BSScript_Internal_CachedErrorMessageImpl_lambda_37f85511_vftable, &phandle);
                        arVM.PostCachedErrorToLogger(msg, ErrorLogger::kError);
                    }
                }
            }
            break;
        }
        case TypeInfo::kString: {
            BSFixedString sstring;
            bresult = bresult && aSaveLoadInterface.GetReadableStringTable().ReadString(aStorage, sstring);
            if (bresult)
                FromString(sstring);
            break;
        }
        case TypeInfo::kVar: {
            Variable internalVar;
            bresult = bresult && internalVar.ReadVariable(aStorage, aSaveLoadInterface, arVM, bdataValid);
            if (bresult)
                FromVar(internalVar);
            break;
        }
        case TypeInfo::kStruct: {
            uint64_t uistructHandle = 0;
            bresult = bresult && ReadValue(aStorage, uistructHandle);
            if (bresult) {
                if (!uistructHandle) {
                    FromStruct(BSTSmartPointer<Struct>());
                } else {
                    BSTSmartPointer<Struct> pstruct;
                    if (aSaveLoadInterface.GetStruct(uistructHandle, pstruct) && pstruct) {
                        FromStruct(pstruct);
                    } else {
                        bdataValid = false;
                        const uint64_t* const phandle = &uistructHandle;
                        Internal::LambdaErrorMessage msg(&BSScript_Internal_CachedErrorMessageImpl_lambda_659ba9f0_vftable, &phandle);
                        arVM.PostCachedErrorToLogger(msg, ErrorLogger::kError);
                    }
                }
            }
            break;
        }
        default: {
            uint32_t uiData = 0;
            bresult = bresult && ReadValue(aStorage, uiData);
            uiValue = uiData;
            break;
        }
        }
    }

    if (!bthisVariableIsValid)
        VarType = TypeInfo();
    if (!bresult || !bdataValid || !bthisVariableIsValid)
        SetToNone();
    arbDataValid = arbDataValid && bdataValid && bthisVariableIsValid;
    scope.Restore();
    return bresult;
}
}
}   // namespace ns_BSScript_Variable_ReadVariable

// @f4 0x1426f0960
namespace ns_BSScript_Variable_Cleanup {
extern __declspec(thread) uint32_t etMemContextS_2;

class BSFixedString {
public:
    ~BSFixedString();
    void* pData;
};

void* BSTSmartPointer_scalar_deleting_dtor_BGSGameScriptBroadcastEventMgr(void* apPointer, uint32_t auiFlags);
void* BSTSmartPointer_scalar_deleting_dtor_BSScriptVariable(void* apPointer, uint32_t auiFlags);
void* BSTSmartPointer_scalar_deleting_dtor_BSScriptVariable_2(void* apPointer, uint32_t auiFlags);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }
    uint32_t uiPrevious;
};

namespace BSScript {

class Object;
class Struct;
class Array;

class IComplexType {
public:
    virtual ~IComplexType();
    virtual uint32_t GetRawType() const;
};

class TypeInfo {
public:
    enum RawType {
        kNoneType = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5,
        kVar = 6,
        kStruct = 7,
        kArrayStart = 11,
        kArrayEnd = 17,
        kTypeEnd = 18
    };
    union Data {
        RawType eRawType;
        uint64_t uiValue;
        IComplexType* pComplex;
    };

    bool IsArray() const
    {
        uint32_t t = uData.eRawType;
        if (t >= kArrayStart && t <= kArrayEnd)
            return true;
        return t >= kTypeEnd && (t & 1);
    }
    bool IsComplexArray() const
    {
        uint32_t t = uData.eRawType;
        return (t >= kArrayStart && t <= kArrayEnd) || (uData.uiValue & 1);
    }

    __forceinline RawType GetRawTypeInl() const
    {
        uint32_t t = uData.eRawType;
        if (t < kTypeEnd)
            return (RawType)t;
        IComplexType* p = IsComplexArray() ? (IComplexType*)(uData.uiValue & ~(uint64_t)1) : uData.pComplex;
        return (RawType)(p->GetRawType() + (IsComplexArray() ? 10 : 0));

    }
    RawType GetRawType() const;

    Data uData;
};

class Variable {
public:
    ~Variable() { Cleanup(); }
    void Cleanup();

    TypeInfo VarType;
    uint64_t uiValue;

    void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }
};

}

// src: PC_PDB_2019 0x1426f0960
void BSScript::Variable::Cleanup()
{
    MemoryContextScope ctx(0x12);
    if (VarType.IsArray()) {
        BSTSmartPointer_scalar_deleting_dtor_BSScriptVariable(&uiValue, 0);
    } else {
        TypeInfo::RawType t = VarType.GetRawTypeInl();
        if (t == TypeInfo::kString) {
            reinterpret_cast<BSFixedString*>(&uiValue)->~BSFixedString();
        } else if (VarType.GetRawType() == TypeInfo::kObject) {
        BSTSmartPointer_scalar_deleting_dtor_BGSGameScriptBroadcastEventMgr(&uiValue, 0);
    } else if (VarType.GetRawType() == TypeInfo::kStruct) {
        BSTSmartPointer_scalar_deleting_dtor_BSScriptVariable_2(&uiValue, 0);
    } else if (VarType.GetRawType() == TypeInfo::kVar) {
        delete reinterpret_cast<Variable*>(uiValue);
    }
    }

    uiValue = 0;
}
}   // namespace ns_BSScript_Variable_Cleanup

// @f4 0x1426f0ad0
namespace ns_BSScript_Variable_ClearIfRefTo {
// src: PC_PDB_2019 0x1426f0ad0

// src: PC_PDB_2019 (class name)
class BSTObjectArenaScrapAllocBase {
public:
    BSTObjectArenaScrapAllocBase();

    void* pScrapHeap;
};

// src: PC_PDB_2019 (class name)
struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
    BSTObjectArenaScrapAlloc() : uiUsed(0), uiShift(6) {}
    void* Allocate(unsigned int auiSize) const;

    uint32_t uiUsed;
    uint32_t uiShift;
};

// src: PC_PDB_2019 (class name)
template <class K, class V, class E, class A, unsigned int N, unsigned int M>
class BSTBTreePolicy : public A {
public:
    struct Node {
        char pad00[0x30];
        Node* pChild;
        char pad38[0x30];
        uint32_t uiCount;
        char pad6c[0x14];
    };

    BSTBTreePolicy() : pRoot(0), pFree(0)
    {
        Node* pNode = static_cast<Node*>(this->Allocate(N));
        pNode->uiCount = 0;
        pNode->pChild = 0;
        pRoot = pNode;
    }
    ~BSTBTreePolicy();

    Node* pRoot;
    void* pFree;
};

// src: PC_PDB_2019 (class name)
template <class K>
class BSTScrapSet {
public:
    struct Entry {
        K key;
    };

    BSTBTreePolicy<K, K, Entry, BSTObjectArenaScrapAlloc, 128, 0> kTree;
};

namespace BSScript {
class Variable;

// src: PC_PDB_2019 (class name)
class Object {
    friend class Variable;
    unsigned int CountRefsToRef(unsigned __int64 auiRef, BSTScrapSet<unsigned __int64>& arCountedObjects, unsigned int auiDepth) const;
};

// src: PC_PDB_2019 (class name)
class Struct {
    friend class Variable;
    unsigned int CountRefsToRef(unsigned __int64 auiRef, BSTScrapSet<unsigned __int64>& arCountedObjects, unsigned int auiDepth) const;
};

// src: PC_PDB_2019 (class name)
class Array {
    friend class Variable;
    unsigned int CountRefsToRef(unsigned __int64 auiRef, BSTScrapSet<unsigned __int64>& arCountedObjects, unsigned int auiDepth) const;
};

// src: PC_PDB_2019 (class name)
class IComplexType {
public:
    virtual ~IComplexType();
    virtual unsigned int GetRawType() const;
};

// src: PC_PDB_2019 (class name)
class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5,
        kVar = 6,
        kStruct = 7,
        kArrayStart = 11,
        kArrayEnd = 17,
        kComplexStart = 18
    };

    RawType GetRawType() const;

    bool IsArray() const
    {
        uint32_t uiType = static_cast<uint32_t>(uiRawType);
        return (uiType >= kArrayStart && uiType <= kArrayEnd) || (uiType >= kComplexStart && (uiRawType & 1) != 0);
    }

    IComplexType* GetComplexType() const
    {
        return reinterpret_cast<IComplexType*>(IsArray() ? (uiRawType & ~1ui64) : uiRawType);
    }

    unsigned int GetUnmangledRawType() const
    {
        if (static_cast<uint32_t>(uiRawType) < kComplexStart) {
            return static_cast<uint32_t>(uiRawType);
        }
        return GetComplexType()->GetRawType() + (IsArray() ? 10 : 0);
    }

    unsigned __int64 uiRawType;
};

// src: PC_PDB_2019 (class name)
template <class T>
class BSTSmartPointer {
public:
    T* get() const { return pObject; }
    T* pObject;
};

extern BSTSmartPointer<Object> pInvalidObjValueC;
extern BSTSmartPointer<Struct> pInvalidStructValueC;
extern BSTSmartPointer<Array> pInvalidArrayValueC;

// src: PC_PDB_2019 (class name)
class Variable {
public:
    bool IsArray() const { return VarType.IsArray(); }
    bool IsObject() const { return VarType.GetRawType() == TypeInfo::kObject; }
    bool IsStruct() const { return VarType.GetRawType() == TypeInfo::kStruct; }

    const BSTSmartPointer<Object>& GetObject() const
    {
        return *(IsObject() ? reinterpret_cast<const BSTSmartPointer<Object>*>(&uiValue) : &pInvalidObjValueC);
    }
    const BSTSmartPointer<Struct>& GetStruct() const
    {
        return *(IsStruct() ? reinterpret_cast<const BSTSmartPointer<Struct>*>(&uiValue) : &pInvalidStructValueC);
    }
    const BSTSmartPointer<Array>& GetArray() const
    {
        return *(IsArray() ? reinterpret_cast<const BSTSmartPointer<Array>*>(&uiValue) : &pInvalidArrayValueC);
    }

    void SetToNone();

private:
    void ClearIfRefTo(unsigned __int64 auiRef);

public:
    TypeInfo VarType;
    unsigned __int64 uiValue;
};

// src: PC_PDB_2019 0x1426f0ad0
void Variable::ClearIfRefTo(unsigned __int64 auiRef)
{
    TypeInfo::RawType eType = VarType.GetRawType();
    if (eType != TypeInfo::kNone) {
        if ((VarType.IsArray() || eType == TypeInfo::kObject || eType == TypeInfo::kVar || eType == TypeInfo::kStruct) && !uiValue) {
            return;
        }
        unsigned int uiType = VarType.GetUnmangledRawType();
        BSTScrapSet<unsigned __int64> countedObjects;
        if (IsArray()) {
            Array* pArray = GetArray().get();
            if ((unsigned __int64)pArray == auiRef || pArray->CountRefsToRef(auiRef, countedObjects, 4)) {
                SetToNone();
            }
        } else if (uiType == TypeInfo::kObject) {
            Object* pObject = GetObject().get();
            if ((unsigned __int64)pObject == auiRef || pObject->CountRefsToRef(auiRef, countedObjects, 4)) {
                SetToNone();
            }
        } else if (uiType == TypeInfo::kStruct) {
            Struct* pStruct = GetStruct().get();
            if ((unsigned __int64)pStruct == auiRef || pStruct->CountRefsToRef(auiRef, countedObjects, 4)) {
                SetToNone();
            }
        }
    }
}
}
}   // namespace ns_BSScript_Variable_ClearIfRefTo

// @f4 0x1426f0fb0
namespace ns_BSScript_Variable_Assign {
// src: PC_PDB_2019 0x1426f0fb0

extern __declspec(thread) uint32_t etMemContextS_2;

struct AutoMemContext {
    uint32_t uiOldContext;

    AutoMemContext(uint32_t uiNewContext) : uiOldContext(etMemContextS_2) {
        etMemContextS_2 = uiNewContext;
    }

    ~AutoMemContext() {
        etMemContextS_2 = uiOldContext;
    }
};

namespace BSStringPool {
    class Entry;
}

class BSFixedString {
public:
    BSFixedString(const BSFixedString& arOther);
    ~BSFixedString();
    BSStringPool::Entry* pData;
};

namespace BSScript {
    class Object {
    public:
        ~Object();
        void IncRef();
        uint32_t DecRef();

        static void operator delete(void* apMem) {
            MemoryManager::Instance().Deallocate(apMem, false);
        }
    };

    class Struct {
    public:
        ~Struct();

        static void operator delete(void* apMem) {
            MemoryManager::Instance().Deallocate(apMem, false);
        }

        long iRefCount;
    };

    class Array {
    public:
        ~Array();

        static void operator delete(void* apMem) {
            MemoryManager::Instance().Deallocate(apMem, false);
        }

        long iRefCount;
    };

    template <class T>
    struct BSTSmartPointerIntrusiveRefCount {
        static void Acquire(T* apObj) {
            _InterlockedIncrement(&apObj->iRefCount);
        }
        static void Release(T* apObj) {
            if (_InterlockedDecrement(&apObj->iRefCount) == 0) {
                delete apObj;
            }
        }
    };

    struct ObjectRefCountPolicy {
        static void Acquire(Object* apObj) {
            apObj->IncRef();
        }
        static void Release(Object* apObj) {
            if (apObj->DecRef() == 0) {
                delete apObj;
            }
        }
    };

    template <class T, class Policy = BSTSmartPointerIntrusiveRefCount<T> >
    class BSTSmartPointer {
    public:
        BSTSmartPointer(T* apObj) : pPointer(apObj) {
            if (pPointer) {
                Policy::Acquire(pPointer);
            }
        }

        BSTSmartPointer(const BSTSmartPointer& arOther) {
            T* p = arOther.pPointer;
            pPointer = p;
            if (p) {
                Policy::Acquire(p);
            }
        }

        ~BSTSmartPointer() {
            if (pPointer) {
                Policy::Release(pPointer);
            }
        }

        T* GetPtr() const { return pPointer; }

        T* pPointer;
    };

    class TypeInfo {
    public:
        enum RawType {
            kType_None = 0,
            kType_Object = 1,
            kType_String = 2,
            kType_Int = 3,
            kType_Float = 4,
            kType_Bool = 5,
            kType_Var = 6,
            kType_Struct = 7,
            kType_ArrayStart = 11,
            kType_ArrayEnd = 17,
            kType_DynamicStart = 18
        };

        TypeInfo() : uiRawType(0) {
            SetRawType(kType_None);
        }

        void SetRawType(RawType aeType) {
            *reinterpret_cast<uint32_t*>(&uiRawType) = static_cast<uint32_t>(aeType);
        }

        RawType GetRawType() const;

        bool IsArray() const {
            uint32_t uiType = static_cast<uint32_t>(uiRawType);
            return (uiType >= kType_ArrayStart && uiType <= kType_ArrayEnd) ||
                   (uiType >= kType_DynamicStart && (uiType & 1) != 0);
        }

        uint64_t uiRawType;
    };

    class Variable {
    public:
        Variable() : VarType(), uiValue(0) {}

        Variable(const Variable& arOther) : VarType(), uiValue(0) {
            Assign(arOther);
        }

        ~Variable() {
            Cleanup();
        }

        bool IsArray() const { return VarType.IsArray(); }
        bool IsString() const { return VarType.GetRawType() == TypeInfo::kType_String; }
        bool IsObject() const { return VarType.GetRawType() == TypeInfo::kType_Object; }
        bool IsStruct() const { return VarType.GetRawType() == TypeInfo::kType_Struct; }
        bool IsVar() const { return VarType.GetRawType() == TypeInfo::kType_Var; }
        bool IsNone() const { return VarType.GetRawType() == TypeInfo::kType_None; }

        const BSFixedString& GetString() const;
        BSTSmartPointer<Object, ObjectRefCountPolicy> GetObject() const;
        BSTSmartPointer<Struct> GetStruct() const;
        BSTSmartPointer<Array> GetArray() const;
        Variable AsVar() const;

        void SetObjectValue(const BSTSmartPointer<Object, ObjectRefCountPolicy>& arObj) {
            new (&uiValue) BSTSmartPointer<Object, ObjectRefCountPolicy>(arObj);
        }
        void SetStructValue(const BSTSmartPointer<Struct>& arStruct) {
            new (&uiValue) BSTSmartPointer<Struct>(arStruct);
        }
        void SetArrayValue(const BSTSmartPointer<Array>& arArray) {
            new (&uiValue) BSTSmartPointer<Array>(arArray);
        }

    private:
        void Cleanup();
        void Assign(const Variable& arOther);

    public:
        TypeInfo VarType;
        uint64_t uiValue;
    };
}

extern BSFixedString sInvalidStringValueC;
extern BSScript::BSTSmartPointer<BSScript::Object, BSScript::ObjectRefCountPolicy> pInvalidObjValueC;
extern BSScript::BSTSmartPointer<BSScript::Struct> pInvalidStructValueC;
extern BSScript::BSTSmartPointer<BSScript::Array> pInvalidArrayValueC;

inline const BSFixedString& BSScript::Variable::GetString() const {
    if (IsString() && uiValue != 0) {
        return *reinterpret_cast<const BSFixedString*>(&uiValue);
    }
    return sInvalidStringValueC;
}

inline BSScript::BSTSmartPointer<BSScript::Object, BSScript::ObjectRefCountPolicy> BSScript::Variable::GetObject() const {
    return *(IsObject() ? reinterpret_cast<const BSTSmartPointer<Object, ObjectRefCountPolicy>*>(&uiValue) : &pInvalidObjValueC);
}

inline BSScript::BSTSmartPointer<BSScript::Struct> BSScript::Variable::GetStruct() const {
    return *(IsStruct() ? reinterpret_cast<const BSTSmartPointer<Struct>*>(&uiValue) : &pInvalidStructValueC);
}

inline BSScript::BSTSmartPointer<BSScript::Array> BSScript::Variable::GetArray() const {
    return *(IsArray() ? reinterpret_cast<const BSTSmartPointer<Array>*>(&uiValue) : &pInvalidArrayValueC);
}

void BSScript::Variable::Assign(const Variable& arOther) {
    AutoMemContext memContext(0x12);
    Cleanup();

    if (arOther.IsArray()) {
        SetArrayValue(arOther.GetArray());
    } else if (arOther.IsString()) {
        BSFixedString sother(arOther.GetString());
        if (arOther.uiValue) { if (arOther.VarType.uiRawType) new (&uiValue) BSFixedString(sother); else new (&uiValue) BSFixedString(sother); } else new (&uiValue) BSFixedString(sother);
    } else if (arOther.IsObject()) {
        SetObjectValue(arOther.GetObject());
    } else if (arOther.IsStruct()) {
        SetStructValue(arOther.GetStruct());
    } else if (arOther.IsVar()) {
        Variable otherVar(arOther.AsVar());
        if (otherVar.IsNone()) {
            uiValue = 0;
        } else {
            uiValue = reinterpret_cast<uint64_t>(new Variable(otherVar));
        }
    } else {
        uiValue = arOther.uiValue;
    }

    VarType = arOther.VarType;
}
}   // namespace ns_BSScript_Variable_Assign

// @f4 0x1426f2ac0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4db643e3_GetErrorMsg {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_Internal_CachedErrorMessageImpl_lambda_4db643e3_GetErrorMsg: when the value's text is still the empty string (a static built on first use), replaces it with a
// message formatted from the name of the value's owner; then hands the text to BSFixedString_operator_assign_BSFixedString with the destination. The
// value, its owner and the destination are private stand-ins in own words; BSFixedString's members and
// FormatTextBuffer are bound by name, the format text is a placeholder global.

class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();
    BSFixedString& operator=(const char* text);

    bool operator==(const BSFixedString& other) const { return data == other.data; }

    const void* data;
};

extern const char string_2[];   // an empty text

extern uint32_t BSFixedString_QEmptyString_local_static_guard;        // guard bit of the empty text
extern BSFixedString BSFixedString_QEmptyString_empty;   // the empty text
void atexit_BSFixedString_QEmptyString_empty();                  // its destructor, run at exit
int atexit_atonexit(void (*function)()); // atexit

static inline const BSFixedString& EmptyString()
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString(string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}

class Owner;

struct OwnerLink
{
    Owner* owner;
};

struct ErrorValue
{
    uint8_t unknown000[0x8];
    OwnerLink* link;
    BSFixedString text;
};

class Destination;

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
extern const char string_3175[];   // the message format
const char* BSFixedString_QString(Owner* owner);
void BSFixedString_operator_assign_BSFixedString(Destination* destination, const BSFixedString* text);

void BSScript_Internal_CachedErrorMessageImpl_lambda_4db643e3_GetErrorMsg(ErrorValue* value, Destination* destination)
{
    if (value->text == EmptyString())
    {
        char buffer[0x400];
        Owner* owner = value->link->owner;
        FormatTextBuffer(buffer, sizeof(buffer), string_3175, BSFixedString_QString(owner));
        value->text = buffer;
    }
    BSFixedString_operator_assign_BSFixedString(destination, &value->text);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4db643e3_GetErrorMsg

// @f4 0x1426f2c20
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e0c11438_GetErrorMsg {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_Internal_CachedErrorMessageImpl_lambda_e0c11438_GetErrorMsg: when the value's text is still the empty string (a static built on first use), replaces it with a
// message formatted from the name of the value's owner; then hands the text to BSFixedString_operator_assign_BSFixedString with the destination. The
// value, its owner and the destination are private stand-ins in own words; BSFixedString's members and
// FormatTextBuffer are bound by name, the format text is a placeholder global.

class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();
    BSFixedString& operator=(const char* text);

    bool operator==(const BSFixedString& other) const { return data == other.data; }

    const void* data;
};

extern const char string_2[];   // an empty text

extern uint32_t BSFixedString_QEmptyString_local_static_guard;        // guard bit of the empty text
extern BSFixedString BSFixedString_QEmptyString_empty;   // the empty text
void atexit_BSFixedString_QEmptyString_empty();                  // its destructor, run at exit
int atexit_atonexit(void (*function)()); // atexit

static inline const BSFixedString& EmptyString()
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString(string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}

class Owner;

struct OwnerLink
{
    Owner* owner;
};

struct ErrorValue
{
    uint8_t unknown000[0x8];
    OwnerLink* link;
    BSFixedString text;
};

class Destination;

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
extern const char string_3174[];   // the message format
const char* BSFixedString_QString(Owner* owner);
void BSFixedString_operator_assign_BSFixedString(Destination* destination, const BSFixedString* text);

void BSScript_Internal_CachedErrorMessageImpl_lambda_e0c11438_GetErrorMsg(ErrorValue* value, Destination* destination)
{
    if (value->text == EmptyString())
    {
        char buffer[0x400];
        Owner* owner = value->link->owner;
        FormatTextBuffer(buffer, sizeof(buffer), string_3174, BSFixedString_QString(owner));
        value->text = buffer;
    }
    BSFixedString_operator_assign_BSFixedString(destination, &value->text);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e0c11438_GetErrorMsg
