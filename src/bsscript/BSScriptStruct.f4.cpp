// Functions of bsscript/BSScriptStruct in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <BSSpinLock.h>
#include <string.h>
#include "BSSpinLock.h"
#include <functional>
#include "shared/FixedLengthMemoryManagementPol.h"
#include "enums/BSStorageDefs.h"

// @f4 0x14271b860  bsscript/BSScriptStruct.cpp:45
namespace ns_BSScript_Struct_CastToString {
extern "C" {
    extern size_t uiTerminatorLenC;
    extern size_t uiSeparatorLenC;
    extern size_t uiVarSeparatorLenC;
    extern size_t uiEllipsisLenC;
}

class MemoryManager {
public:
    class AutoScrapBuffer {
    public:
        void* pPtr;
        AutoScrapBuffer(size_t aSize, size_t aAlign = 8);
        ~AutoScrapBuffer();
    };
};

class BSFixedString {
public:
    const char* pData;
    BSFixedString();
    ~BSFixedString();
    unsigned int QLength() const;
    const char* QString() const;
};

namespace BSScript {

class Variable {
public:
    uint64_t m_type;
    uint64_t m_value;
    void CastToString(char* asBuffer, unsigned int auiBufferSize, bool abQuoteStringType, bool abObjectHandleOnly) const;
};

class StructTypeInfo {
public:
    uint64_t m_header[6];
    unsigned int VariablesA_iSize;
    bool GetNameForVariable(BSFixedString& arName, unsigned int auiIndex) const;
};

// src: PC_PDB_2019 0x14271b860
class Struct {
public:
    int32_t m_refCount;
    mutable BSSpinLock StructLock;
    StructTypeInfo* pType;
    bool bConstructed;
    bool bValid;
    Variable m_vars[1];

    void CastToString(char* asBuffer, unsigned int auiBufferSize, bool abObjectHandleOnly) const;
};

// src: PC_PDB_2019 0x14271b860
void Struct::CastToString(char* asBuffer, unsigned int auiBufferSize, bool abObjectHandleOnly) const {
    size_t uiSpaceLeft = static_cast<size_t>(auiBufferSize - 1) - uiTerminatorLenC;
    if (auiBufferSize > uiSpaceLeft) {
        BSAutoLock<BSSpinLock> lock(StructLock);

        *asBuffer = '[';
        ++asBuffer;
        *asBuffer = '\0';

        MemoryManager::AutoScrapBuffer valueBufferMemory(auiBufferSize, 8);
        char* svalueBuffer = static_cast<char*>(valueBufferMemory.pPtr);

        unsigned int uivarCount = pType->VariablesA_iSize;
        bool bdone = false;

        for (unsigned int i = 0; i < uivarCount && !bdone; ++i) {
            m_vars[i].CastToString(svalueBuffer, auiBufferSize, true, abObjectHandleOnly);
            size_t uivalueLen = strlen(svalueBuffer);

            BSFixedString svarName;
            pType->GetNameForVariable(svarName, i);
            unsigned int uinameLen = svarName.QLength();

            size_t uiNeeded = ((i != 0) ? uiSeparatorLenC : 0) + uinameLen + uiVarSeparatorLenC + uivalueLen;

            size_t uiAvail = (i == uivarCount - 1) ? (uiSpaceLeft - 2) : (uiSpaceLeft - uiSeparatorLenC - uiTerminatorLenC);

            bdone = (uiNeeded >= uiAvail);

            if (i != 0) {
                strcpy_s(asBuffer, uiSpaceLeft, ", ");
                uiSpaceLeft -= uiSeparatorLenC;
                asBuffer += uiSeparatorLenC;
            }

            if (!bdone) {
                strcpy_s(asBuffer, uiSpaceLeft, svarName.QString());
                uiSpaceLeft -= uinameLen;
                asBuffer += uinameLen;

                strcpy_s(asBuffer, uiSpaceLeft, " = ");
                uiSpaceLeft -= uiVarSeparatorLenC;
                asBuffer += uiVarSeparatorLenC;

                strcpy_s(asBuffer, uiSpaceLeft, svalueBuffer);
                uiSpaceLeft -= uivalueLen;
                asBuffer += uivalueLen;
            } else {
                strcpy_s(asBuffer, uiSpaceLeft, "...");
                uiSpaceLeft -= uiEllipsisLenC;
                asBuffer += uiEllipsisLenC;
            }
        }

        asBuffer[0] = ']';
        asBuffer[1] = '\0';
    } else if (auiBufferSize == uiSpaceLeft) {
        strcpy_s(asBuffer, auiBufferSize, "[...]");
    }
}

} // namespace BSScript
}   // namespace ns_BSScript_Struct_CastToString

// @f4 0x14271bb70  bsscript/BSScriptStruct.cpp:144
namespace ns_BSScript_Struct_SaveStruct {
int FormatTextBuffer(char* buffer, uint64_t bufferSize, const char* format, ...);

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const char* string);
    ~BSFixedString();

    const char* QString() const;

    const char* pData;
};

namespace BSStorageDefs {
enum ErrorCode {
    kSuccess = 0
};
}

class BSStorage {
public:
    struct StreamBuffer {
        char* Capacity;
        uint64_t Buffer;
        char* pHead;
    };

    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(uint64_t offset, int origin) const;
    virtual BSStorageDefs::ErrorCode Read(uint64_t numBytes, char* bytes) const;
    virtual BSStorageDefs::ErrorCode Write(uint64_t numBytes, const char* bytes);

    template <class T>
    BSStorageDefs::ErrorCode Write(T value) {
        BSStorageDefs::ErrorCode result;
        if (UseStreamBuffer && upStreamBuffer) {
            result = PrepareStreamBuffer(sizeof(T));
            if (result == BSStorageDefs::kSuccess) {
                StreamBuffer* buffer = upStreamBuffer;
                *reinterpret_cast<T*>(buffer->pHead) = value;
                buffer->pHead += sizeof(T);
            }
        } else {
            result = Write(sizeof(T), reinterpret_cast<const char*>(&value));
        }
        return result;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(uint64_t size);

    uint64_t unknown08;
    StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;
};

template <>
BSStorageDefs::ErrorCode BSStorage::Write<uint32_t>(uint32_t value);

template <class T>
class BSTSmartPointer {
public:
    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace BSScript {

namespace ErrorLogger {
enum Severity {
    kInfo = 0,
    kWarning = 1,
    kError = 2,
    kFatal = 3
};
}

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& message) const = 0;
};

namespace Internal {
template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    CachedErrorMessageImpl(T message) : errorMessage(message) {}
    virtual void GetErrorMsg(BSFixedString& message) const;

private:
    T errorMessage;
    BSFixedString cachedMessage;
};
}

class IVMSaveLoadInterface;

class IVirtualMachine {
public:
    virtual void VirtualFunction000();
    virtual void VirtualFunction001();
    virtual void VirtualFunction002();
    virtual void VirtualFunction003();
    virtual void VirtualFunction004();
    virtual void VirtualFunction005();
    virtual void VirtualFunction006();
    virtual void VirtualFunction007();
    virtual void VirtualFunction008();
    virtual void VirtualFunction009();
    virtual void VirtualFunction010();
    virtual void VirtualFunction011();
    virtual void VirtualFunction012();
    virtual void VirtualFunction013();
    virtual void VirtualFunction014();
    virtual void VirtualFunction015();
    virtual void VirtualFunction016();
    virtual void VirtualFunction017();
    virtual void VirtualFunction018();
    virtual void VirtualFunction019();
    virtual void VirtualFunction020();
    virtual void VirtualFunction021();
    virtual void VirtualFunction022();
    virtual void VirtualFunction023();
    virtual void VirtualFunction024();
    virtual void VirtualFunction025();
    virtual void VirtualFunction026();
    virtual void VirtualFunction027();
    virtual void VirtualFunction028();
    virtual void VirtualFunction029();
    virtual void VirtualFunction030();
    virtual void VirtualFunction031();
    virtual void VirtualFunction032();
    virtual void VirtualFunction033();
    virtual void VirtualFunction034();
    virtual void VirtualFunction035();
    virtual void VirtualFunction036();
    virtual void VirtualFunction037();
    virtual void VirtualFunction038();
    virtual void VirtualFunction039();
    virtual void VirtualFunction040();
    virtual void VirtualFunction041();
    virtual void VirtualFunction042();
    virtual void VirtualFunction043();
    virtual void VirtualFunction044();
    virtual void VirtualFunction045();
    virtual void VirtualFunction046();
    virtual void VirtualFunction047();
    virtual void VirtualFunction048();
    virtual void VirtualFunction049();
    virtual void VirtualFunction050();
    virtual void VirtualFunction051();
    virtual void VirtualFunction052();
    virtual void VirtualFunction053();
    virtual void VirtualFunction054();
    virtual void VirtualFunction055();
    virtual void VirtualFunction056();
    virtual void VirtualFunction057();
    virtual void VirtualFunction058();
    virtual void VirtualFunction059();
    virtual void VirtualFunction060();
    virtual void PostCachedErrorToLogger(const ICachedErrorMessage& message, ErrorLogger::Severity severity) const;
};

class Variable {
public:
    bool WriteVariable(BSStorage& storage, const IVMSaveLoadInterface& saveLoad) const;

    uint64_t varType;
    uint64_t value;
};

class StructTypeInfo {
public:
    bool GetNameForVariable(BSFixedString& name, uint32_t index) const;

    uint64_t unknown00;
    uint32_t refCount;
    BSFixedString name;          // 10
    uint64_t containingObject;   // 18
    Variable* variablesData;     // 20
    uint64_t variablesCapacity;  // 28
    uint32_t variablesSize;      // 30
};

class Struct {
public:
    bool SaveStruct(BSStorage& storage, const IVMSaveLoadInterface& saveLoad, const IVirtualMachine& vm) const;

    uint32_t refCount;                    // 00
    uint32_t lockThread;                  // 04
    uint32_t lockCount;                   // 08
    BSTSmartPointer<StructTypeInfo> type; // 10
    bool constructed;                     // 18
    bool valid;                           // 19
    Variable variables[1];                // 20
};

// src: PC_PDB_2019 0x14271bb70
bool Struct::SaveStruct(BSStorage& arStorage, const IVMSaveLoadInterface& aSaveLoadInterface, const IVirtualMachine& aVM) const
{
    uint8_t flags = 0;
    if (constructed) {
        flags |= 1;
    }
    if (valid) {
        flags |= 2;
    }
    bool bretVal = arStorage.Write(flags) == ::BSStorageDefs::NONE;
    if (constructed) {
        uint32_t uivarCount = type->variablesSize;
        bretVal = bretVal && arStorage.Write(uivarCount) == ::BSStorageDefs::NONE;
        for (uint32_t uicurVar = 0; bretVal && uicurVar < uivarCount; ++uicurVar) {
            bretVal = bretVal && variables[uicurVar].WriteVariable(arStorage, aSaveLoadInterface);
            if (!bretVal) {
                BSFixedString svarName("<unknown variable>");
                type->GetNameForVariable(svarName, uicurVar);
                char serrorText[1024];
                FormatTextBuffer(serrorText, sizeof(serrorText), "Failed to write variable %s on struct %s to save game",
                                 svarName.QString(), type->name.QString());
                aVM.PostCachedErrorToLogger(Internal::CachedErrorMessageImpl<char*>(serrorText), ErrorLogger::kError);
            }
        }
    } else {
        bretVal = bretVal && arStorage.Write(0) == ::BSStorageDefs::NONE;
    }
    return bretVal;
}

}  // namespace BSScript
}   // namespace ns_BSScript_Struct_SaveStruct

// @f4 0x14271c590  bsscript/BSScriptStruct.cpp:347
namespace ns_BSScript_Struct_CountRefsToRef {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct Variable
{
    char pad00[0x10];
};

struct BSScript_StructTypeInfo
{
    char pad00[0x30];
    uint32_t VariablesA_iSize;     // 0x30
};

uint32_t BSScript_Variable_CountRefsToRef(Variable* child, void* a, void* b, uint32_t depth);

struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* l) throw() : lock(l) { BSSpinLock_Lock(l, 0); }
    ~BSAutoLock() throw() { if (lock) lock->Unlock(); }

    BSSpinLock* lock;
};

class Node
{
public:
    uint32_t BSScript_Struct_CountRefsToRef(void* a, void* b, uint32_t depth);

    uint32_t pad00;
    BSSpinLock lock;                // 0x04
    char pad0c[0x10 - 0xc];
    BSScript_StructTypeInfo* header;       // 0x10
    char pad18[0x20 - 0x18];
    Variable children[1];    // 0x20
};

uint32_t Node::BSScript_Struct_CountRefsToRef(void* auiRef, void* arCountedRefs, uint32_t auiRecursionLeft)
{
    uint32_t uirefsToRef = 0;
    if (auiRecursionLeft != 0)
    {
        BSAutoLock guard(&lock);
        uint32_t n = header->VariablesA_iSize;
        for (uint32_t i = 0; i < n; ++i)
            uirefsToRef += BSScript_Variable_CountRefsToRef(&children[i], auiRef, arCountedRefs, auiRecursionLeft - 1);
    }
    return uirefsToRef;
}
}   // namespace ns_BSScript_Struct_CountRefsToRef

// @f4 0x14271c950  bsscript/BSScriptStruct.cpp:389
namespace ns_BSScriptStruct_lambda_7f4e4e03_operator_call {

namespace BSStringPool
{
    class Entry;
}

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const char* text);
    const char* QString() const;

private:
    BSStringPool::Entry* pData;
};


template <class Char, unsigned int Capacity, class Policy>
class BSStringT
{
public:
    BSStringT() : pString(nullptr), sLen(0), sMaxLen(0) {}
    ~BSStringT() { pString = nullptr; }

    int SPrintF(const Char* format, ...);
    const Char* QString() const { return pString ? pString : ""; }

private:
    Char pMemberString[Capacity];
    const Char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

namespace BSScript
{
    class StructTypeInfo
    {
    public:
        bool GetNameForVariable(BSFixedString& name, unsigned int index) const;
    };

    struct Struct
    {
        char header[0x10];
        const StructTypeInfo* pType;
    };
}

struct lambda_7f4e4e03826a9abe37163875e4a1e5f3
{
    const BSScript::Struct* __this;
    const unsigned int& curVar;
    const std::function<void(BSFixedString&)>& aNameGenerator;

    void operator()(BSFixedString& arName) const;
};

// src: PC_PDB_2019 0x14271c950
void lambda_7f4e4e03826a9abe37163875e4a1e5f3::operator()(BSFixedString& arName) const
{
    BSFixedString namePrefix;
    aNameGenerator(namePrefix);

    BSFixedString varName;
    __this->pType->GetNameForVariable(varName, curVar);

    BSStringT<char, 1024, FixedLengthMemoryManagementPol> buffer;
    const char* name = varName.QString();
    const char* prefix = namePrefix.QString();
    buffer.SPrintF("%s.%s", prefix, name);
    arName = buffer.QString();
}
}   // namespace ns_BSScriptStruct_lambda_7f4e4e03_operator_call
