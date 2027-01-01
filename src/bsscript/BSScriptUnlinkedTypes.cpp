// Functions of bsscript/BSScriptUnlinkedTypes in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <algorithm>
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "shared/ArrayCount.h"
#include "shared/BSFixedString_dtor_.h"
#include "shared/DatabaseHandles.h"
#include "shared/FixedString.h"
#include "shared/InitObject.h"
#include "shared/MessageObject.h"
#include "shared/SetEntry.h"
#include "shared/SetTable.h"
#include "shared/StringHandle.h"
#include "BSFixedString.h"
#include "shared/BSTArrayIterator.h"
#include "BSTArray_inst.h"
#include "types/ScrapHeap.h"
#include "enums/BSContainer.h"
#include "enums/BSScript_ByteCode.h"
#include "BSScript_ErrorLogger.h"
#include "enums/BSStorageDefs.h"
#include "layout/BSTScatterTableKernel_unsigned_int_unsigned_int.h"

// @f4 0x14278aa00  bsscript/BSScriptUnlinkedTypes.cpp:459
namespace ns_BSScript_UnlinkedTypes_InstructionStream_ctor_uint {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* manager, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void MemoryManager_AutoScrapBuffer_ctor_uint64(void* array, uint64_t count, uint32_t itemSize);

struct InstructionStream
{
    void* pScrapHeap;
    uint32_t uiNumInstructions;
    uint32_t uiNumArguments;
    uint32_t uiLocalVarBitCount;
    uint32_t uiMemberVarBitCount;
    void* ScrapBuffer;
    void* pBaseIntruction;
    void* pCurrentInstruction;
    uint64_t pHead;
    uint64_t pCurrent;
    void* ppTail;
};

InstructionStream* BSScript_UnlinkedTypes_InstructionStream_ctor_uint(InstructionStream* container, uint32_t auiNumInstructions)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);

    container->pScrapHeap = heap;
    container->uiNumInstructions = auiNumInstructions;
    container->uiNumArguments = 0;
    container->uiLocalVarBitCount = 0;
    container->uiMemberVarBitCount = 0;

    MemoryManager_AutoScrapBuffer_ctor_uint64(&container->ScrapBuffer, (uint64_t)auiNumInstructions * 12, 8);

    void* data = container->ScrapBuffer;
    container->pBaseIntruction = data;
    container->pCurrentInstruction = data;
    container->pCurrent = 0;
    container->pHead = 0;
    container->ppTail = &container->pHead;

    return container;
}
}   // namespace ns_BSScript_UnlinkedTypes_InstructionStream_ctor_uint

// @f4 0x14278aaa0  bsscript/BSScriptUnlinkedTypes.cpp:479
namespace ns_BSScript_UnlinkedTypes_InstructionStream_ctor_BSTArray {
class ScrapHeap;


struct InstructionInfo
{
    uint32_t unk00;
    uint16_t unk04;
    uint16_t unk06;
    uint32_t uiBitStart;
};

struct SourceArray
{
    InstructionInfo* data;
    uint64_t unk08;
    uint32_t count;
};

struct Node
{
    uint64_t pHead;
    uint64_t pCurrent;
};

struct InstructionStream
{
    ScrapHeap* heap;
    uint32_t uiNumArguments;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    InstructionInfo* buffer;
    InstructionInfo* begin;
    InstructionInfo* current;
    Node node;
    void* head;
};

extern "C" {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_AutoScrapBuffer_ctor_uint64(InstructionInfo** buffer, uint64_t size, uint32_t alignment);
ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
void BSScript_UnlinkedTypes_InstructionStream_AddArgument(InstructionStream* object, const InstructionInfo* entry);
}

// src: PC_PDB_2019 0x14278aaa0
InstructionStream* BSScript_UnlinkedTypes_InstructionStream_ctor_BSTArray(InstructionStream* result,
                                     const SourceArray* akInstructions,
                                     const SourceArray* akArguments)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    result->heap = heap;
    result->uiNumArguments = akInstructions->count;
    result->unk0c = 0;
    result->unk10 = 0;
    result->unk14 = 0;

    uint64_t size = (uint64_t)akInstructions->count * 12;
    MemoryManager_AutoScrapBuffer_ctor_uint64(&result->buffer, size, 8);

    InstructionInfo* buffer = result->buffer;
    result->begin = buffer;
    result->current = buffer;
    result->node.pHead = 0;
    result->node.pCurrent = 0;
    result->head = &result->node;

    for (uint32_t i = 0; i < akInstructions->count; ++i) {
        const InstructionInfo* src = &akInstructions->data[i];
        InstructionInfo* dst = result->current;
        dst->unk00 = src->unk00;
        dst->unk04 = src->unk04;
        dst->uiBitStart = src->uiBitStart;
        ++result->current;
    }

    for (uint32_t j = 0; j < akArguments->count; ++j)
        BSScript_UnlinkedTypes_InstructionStream_AddArgument(result, &akArguments->data[j]);

    return result;
}
}   // namespace ns_BSScript_UnlinkedTypes_InstructionStream_ctor_BSTArray

// @f4 0x14278aca0  bsscript/BSScriptUnlinkedTypes.cpp:511
namespace ns_BSScript_UnlinkedTypes_InstructionStream_Swap {
namespace BSScript
{
namespace UnlinkedTypes
{
struct InstructionStream
{
	void* pScrapHeap;
	unsigned int uiNumInstructions;
	unsigned int uiNumArguments;
	unsigned int uiLocalVarBitCount;
	unsigned int uiMemberVarBitCount;
	unsigned __int64 ScrapBuffer;
	void* pBaseIntruction;
	void* pCurrentInstruction;
	void* pHead;
	void* pCurrent;
	void* ppTail;

	void Swap(InstructionStream& arOther);
};
}
}

template<class T> inline void SwapValues(T& a, T& b)
{
	T t = a;
	a = b;
	b = t;
}

// src: PC_PDB_2019 0x14278aca0
void BSScript::UnlinkedTypes::InstructionStream::Swap(InstructionStream& arOther)
{
	SwapValues(arOther.pScrapHeap, pScrapHeap);
	SwapValues(arOther.uiNumInstructions, uiNumInstructions);
	SwapValues(arOther.uiNumArguments, uiNumArguments);
	SwapValues(arOther.ScrapBuffer, ScrapBuffer);
	SwapValues(arOther.pBaseIntruction, pBaseIntruction);
	SwapValues(arOther.pCurrentInstruction, pCurrentInstruction);
	SwapValues(arOther.pHead, pHead);
	SwapValues(arOther.pCurrent, pCurrent);
	SwapValues(arOther.ppTail, ppTail);
}
}   // namespace ns_BSScript_UnlinkedTypes_InstructionStream_Swap

// @f4 0x14278ad40  bsscript/BSScriptUnlinkedTypes.cpp:525
namespace ns_BSScript_UnlinkedTypes_InstructionStream_Clear {
// src: PC_PDB_2019 0x14278ad40

extern "C" __declspec(thread) unsigned int etMemContextS;

extern "C" {
    extern char   MemoryManager_Instance_cbuffer[];
    extern unsigned int MemoryManager_Instance_uiinitFence;
    void MemoryManager_UpdateInitState(char* cbuffer, unsigned int* fence);
    void MemoryManager_AutoScrapBuffer_ctor_uint64(void* output, size_t count, size_t itemSize);
    void* MemoryManager_GetThreadScrapHeap(void* self);
    void BSScript_UnlinkedTypes_InstructionStream_dtor(void* self);
}

namespace BSScript {
namespace UnlinkedTypes {

struct ArgumentSeqElem;

class InstructionStream {
public:
    void Clear() throw();

    void*       pScrapHeap;
    uint32_t    uiNumInstructions;
    uint32_t    uiNumArguments;
    uint32_t    uiLocalVarBitCount;
    uint32_t    uiMemberVarBitCount;
    void*       ScrapBuffer;
    void*       pBaseIntruction;
    void*       pCurrentInstruction;
    ArgumentSeqElem* pHead;
    ArgumentSeqElem* pCurrent;
    ArgumentSeqElem** ppTail;
};

} // namespace UnlinkedTypes
} // namespace BSScript

struct TlsGuard {
    unsigned int prev;
    TlsGuard() throw() { prev = etMemContextS; etMemContextS = 0x15; }
    ~TlsGuard() throw() { etMemContextS = prev; }
};

void BSScript::UnlinkedTypes::InstructionStream::Clear() throw()
{
    TlsGuard guard;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    BSScript::UnlinkedTypes::InstructionStream emptyToBeDestructed;
    emptyToBeDestructed.pScrapHeap = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    emptyToBeDestructed.uiNumInstructions = 0;
    emptyToBeDestructed.uiNumArguments = 0;
    emptyToBeDestructed.uiLocalVarBitCount = 0;
    emptyToBeDestructed.uiMemberVarBitCount = 0;
    MemoryManager_AutoScrapBuffer_ctor_uint64(&emptyToBeDestructed.ScrapBuffer, 0, 8);
    emptyToBeDestructed.pBaseIntruction = emptyToBeDestructed.ScrapBuffer;
    emptyToBeDestructed.pCurrentInstruction = emptyToBeDestructed.ScrapBuffer;
    emptyToBeDestructed.pHead = 0;
    emptyToBeDestructed.pCurrent = 0;
    emptyToBeDestructed.ppTail = &emptyToBeDestructed.pHead;

    std::swap(emptyToBeDestructed.pScrapHeap, pScrapHeap);
    std::swap(emptyToBeDestructed.uiNumInstructions, uiNumInstructions);
    std::swap(emptyToBeDestructed.uiNumArguments, uiNumArguments);
    std::swap(emptyToBeDestructed.ScrapBuffer, ScrapBuffer);
    std::swap(emptyToBeDestructed.pBaseIntruction, pBaseIntruction);
    std::swap(emptyToBeDestructed.pCurrentInstruction, pCurrentInstruction);
    std::swap(emptyToBeDestructed.pHead, pHead);
    std::swap(emptyToBeDestructed.pCurrent, pCurrent);
    std::swap(emptyToBeDestructed.ppTail, ppTail);

    BSScript_UnlinkedTypes_InstructionStream_dtor(&emptyToBeDestructed);
}
}   // namespace ns_BSScript_UnlinkedTypes_InstructionStream_Clear

// @f4 0x14278ae70  bsscript/BSScriptUnlinkedTypes.cpp:547
namespace ns_BSScript_UnlinkedTypes_InstructionStream_LookupVariables {
namespace BSStringPool {
class Entry;
}

// src: PC_PDB_2019 0x141b41ca0
class BSFixedString {
public:
    BSFixedString() throw(); // Q14: The caller has no exception frame.
    ~BSFixedString() throw(); // Q14: The caller has no exception frame.

    bool operator==(const BSFixedString& other) const { return pData == other.pData; }

    BSStringPool::Entry* pData;
};

namespace BSCRC32 {
// src: PC_PDB_2019 0x141b10830
void GenerateCRC(unsigned int& crc, uint64_t key, unsigned int seed) throw(); // Q14: The caller has no exception frame.
}

// src: reasoned scatter-table layout and chained lookup
template <class Key, class Value>
class BSTScrapHashMap {
public:
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    bool GetAt(const Key& key, Value& value) const
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(key.pData), 0);

        const Entry* entry = FindEntry(key, crc);
        const bool found = entry != nullptr;
        if (found)
            value = entry->value;
        return found;
    }

private:
    const Entry* FindEntry(const Key& key, unsigned int crc) const
    {
        const Entry* match = nullptr;
        const Entry* entry = pEntries ? &pEntries[(uiCapacity - 1) & crc] : nullptr;
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    match = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != pEnd);
        }
        return match;
    }

    uint64_t tablePolicy;
    unsigned int uiGrowthCount;
    unsigned int uiCapacity;
    unsigned int uiFreeCount;
    unsigned int uiFreeOffset;
    const Entry* pEnd;
    ScrapHeap* pScrapHeap;
    Entry* pEntries;
};

namespace BSScript {

// src: RTTI identifies the cached diagnostic specialization.
struct CachedErrorMessageVTable;
extern const CachedErrorMessageVTable BSScript_Internal_CachedErrorMessageImpl_lambda_642ffada_vftable;

class ICachedErrorMessage;
void BSScript_ICachedErrorMessage_ctor(ICachedErrorMessage* message) throw();
void BSScript_ICachedErrorMessage_dtor(ICachedErrorMessage* message) throw();

// src: PC_PDB_2019 0x14270a120
class ICachedErrorMessage {
public:
    explicit ICachedErrorMessage(const CachedErrorMessageVTable& dispatch)
    {
        BSScript_ICachedErrorMessage_ctor(this);
        pDispatch = &dispatch;
    }
    ~ICachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

private:
    const CachedErrorMessageVTable* pDispatch;
};

// src: PC_PDB_2019 0x14270a8f0
class ErrorLogger {
public:
    enum Severity { kInfo, kWarning, kError };

    template <class Formatter>
    void PostError(const Formatter& formatter, Severity severity);

private:
    void PostCachedError(const ICachedErrorMessage& message, Severity severity) throw(); // Q14: The caller has no exception frame.
};

namespace Internal {

// src: PC_PDB_2019 0x14278ae70
class VDescTable {
public:
    struct Entry;
    Entry* pEntries;
    unsigned short usParamCount;
    unsigned short usTotalEntries;
};

// src: PC_PDB_2019 0x1427943f0
class StackIndexMap {
public:
    bool GetIndex(const VDescTable& desc, const BSFixedString& name, unsigned int& index) const throw(); // Q14: The caller has no exception frame.
};

// src: RTTI
template <class Formatter>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    // Q14: Use the original diagnostic specialization for dispatch.
    explicit CachedErrorMessageImpl(const Formatter& formatter)
        : ICachedErrorMessage(BSScript_Internal_CachedErrorMessageImpl_lambda_642ffada_vftable), formatter(formatter)
    {}

private:
    const Formatter& formatter;
    BSFixedString message;
};

} // namespace Internal

template <class Formatter>
inline void ErrorLogger::PostError(const Formatter& formatter, Severity severity)
{
    Internal::CachedErrorMessageImpl<Formatter> message(formatter);
    PostCachedError(message, severity);
}

namespace ByteCode {

// src: reasoned argument kinds and packed payload layout
#pragma pack(push, 4)
class Argument {
public:
    enum Kind {
        kVariable = 1,
        kString = 2,
        kTypeName = 8
    };

    ~Argument()
    {
        if (kType == kVariable || kType == kString || kType == kTypeName)
            reinterpret_cast<BSFixedString&>(cValBuffer).~BSFixedString();
    }

    void Swap(Argument& other) throw(); // Q14: The caller has no exception frame.
    void GetVarName(BSFixedString& name) const throw(); // Q14: The caller has no exception frame.

    Kind kType;
    union Payload {
        BSStringPool::Entry* pName;
        uint64_t data;
    } cValBuffer;
};
#pragma pack(pop)

class PackedInstructionStream {
public:
    struct InstructionInfo;
};

// src: PC_PDB_2019 identifies the argument factories
Argument BSScript_ByteCode_Argument_CreateLocalVariable(unsigned int index) throw(); // Q14: The caller has no exception frame.
Argument BSScript_ByteCode_Argument_CreateMemberVariable(unsigned int index) throw(); // Q14: The caller has no exception frame.

} // namespace ByteCode

namespace UnlinkedTypes {

// src: PC_PDB_2019 0x14278ae70
class InstructionStream {
public:
    void LookupVariables(const Internal::VDescTable& arLocalDesc,
                         const Internal::StackIndexMap& arLocalMap,
                         const BSTScrapHashMap<BSFixedString, unsigned int>* apMemberVariableLookup,
                         ErrorLogger& arErrorLogger, const BSFixedString& asTypeName,
                         const BSFixedString& asFunctionName);

private:
    // src: reasoned argument block layout
    struct ArgumentSeqElem {
        ScrapHeap* pHeap;
        ArgumentSeqElem* pNext;
        unsigned int uiNumUsed;
        ByteCode::Argument* pArgumentsA;
    };

    ScrapHeap* pScrapHeap;
    unsigned int uiNumInstructions;
    unsigned int uiNumArguments;
    unsigned int uiLocalVarBitCount;
    unsigned int uiMemberVarBitCount;
    MemoryManager::AutoScrapBuffer ScrapBuffer;
    ByteCode::PackedInstructionStream::InstructionInfo* pBaseIntruction;
    ByteCode::PackedInstructionStream::InstructionInfo* pCurrentInstruction;
    ArgumentSeqElem* pHead;
    ArgumentSeqElem* pCurrent;
    ArgumentSeqElem** ppTail;
};

} // namespace UnlinkedTypes
} // namespace BSScript

// src: reasoned captures for the executable's missing-variable diagnostic
struct MissingVariableFormatter {
    const BSFixedString& name;
    const BSFixedString& type;
    const BSFixedString& function;
};

extern const BSFixedString sStateVarNameC_BSScriptUnlinkedTypes; // src: PC_PDB_2019 state variable name
extern const BSFixedString sSelfVarNameC_BSScriptUnlinkedTypes; // src: PC_PDB_2019 self variable name

// src: PC_PDB_2019 0x14278ae70
void BSScript::UnlinkedTypes::InstructionStream::LookupVariables(
    const Internal::VDescTable& arLocalDesc, const Internal::StackIndexMap& arLocalMap,
    const BSTScrapHashMap<BSFixedString, unsigned int>* apMemberVariableLookup,
    ErrorLogger& arErrorLogger, const BSFixedString& asTypeName, const BSFixedString& asFunctionName)
{
    ArgumentSeqElem* pargBlock = pHead;
    unsigned int uimaxStackIndex = 0;
    unsigned int maxMemberIndex = 0;

    for (; pargBlock; pargBlock = pargBlock->pNext) {
        for (unsigned int uiarg = 0; uiarg < pargBlock->uiNumUsed; ++uiarg) {
            ByteCode::Argument& argument = pargBlock->pArgumentsA[uiarg];
            if (argument.kType != ByteCode::Argument::kVariable)
                continue;

            BSFixedString svarName;
            argument.GetVarName(svarName);

            if (svarName == sSelfVarNameC_BSScriptUnlinkedTypes) {
                argument.Swap(ByteCode::BSScript_ByteCode_Argument_CreateMemberVariable(0));
            } else if (svarName == sStateVarNameC_BSScriptUnlinkedTypes) {
                argument.Swap(ByteCode::BSScript_ByteCode_Argument_CreateMemberVariable(1));
            } else {
                unsigned int uistackIndex = 0;
                unsigned int memberIndex;
                if (arLocalMap.GetIndex(arLocalDesc, svarName, uistackIndex)) {
                    uimaxStackIndex = uimaxStackIndex > uistackIndex ? uimaxStackIndex : uistackIndex;
                    argument.Swap(ByteCode::BSScript_ByteCode_Argument_CreateLocalVariable(uistackIndex));
                } else if (apMemberVariableLookup && apMemberVariableLookup->GetAt(svarName, memberIndex)) {
                    memberIndex += 2;
                    maxMemberIndex = maxMemberIndex > memberIndex ? maxMemberIndex : memberIndex;
                    argument.Swap(ByteCode::BSScript_ByteCode_Argument_CreateMemberVariable(memberIndex));
                } else {
                    const MissingVariableFormatter formatter = {svarName, asTypeName, asFunctionName};
                    arErrorLogger.PostError(formatter, ErrorLogger::kError);
                }
            }
        }
    }

    uiLocalVarBitCount = 0;
    uiMemberVarBitCount = 0;
    if (arLocalDesc.usTotalEntries != 0) {
        const unsigned int count = uimaxStackIndex + 1;
        unsigned int bits = 0;
        do {
            ++bits;
        } while ((1u << bits) < count);
        uiLocalVarBitCount = bits;
    }
    if (apMemberVariableLookup) {
        const unsigned int count = maxMemberIndex + 1;
        unsigned int bits = 0;
        do {
            ++bits;
        } while ((1u << bits) < count);
        uiMemberVarBitCount = bits;
    }
}
}   // namespace ns_BSScript_UnlinkedTypes_InstructionStream_LookupVariables

// @f4 0x14278b1b0  bsscript/BSScriptUnlinkedTypes.cpp:650
namespace ns_BSScript_UnlinkedTypes_InstructionStream_UnpackVariableIndices {
// BSScript::UnpackVariableIndices (0x14278b1b0): walks the instruction stream's argument lists and rewrites each
// identifier argument naming a member or local variable into its index literal; posts a cached error when a name
// resolves to neither.
// Q14: the two CachedErrorMessageImpl<lambda_...> vtables (0x143082720 for the member-variable error, 0x143082738
// for the local-variable error) cannot bind by name (VC2012 lambda hashes depend on the source path), so a novtable
// stand-in installs extern DAT_<vtable> as the vptr, as in the 0x14279b790 draft (user OK 2026-12-03).

class BSFixedString {
public:
    BSFixedString() throw();
    BSFixedString(const char* asString) throw();
    BSFixedString(const BSFixedString& arOther) throw();
    ~BSFixedString() throw();
    bool operator!=(const BSFixedString& arOther) const { return pData != arOther.pData; }

    const char* pData;
};

template <class T>
struct BSScrapArray : BSScrapArrayAllocator, BSTArrayBase {
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
};

namespace BSScript {

class ErrorLogger {
public:
    enum Severity { kInfo, kWarning, kError };
    void PostCachedError(const class ICachedErrorMessage& arMsg, Severity aeSeverity) throw();
};

class ICachedErrorMessage {
public:
    ICachedErrorMessage() throw();
    virtual ~ICachedErrorMessage() throw();
    virtual void GetErrorMsg(BSFixedString& arMsg) const = 0;
};

namespace Internal {
template <class T>
class __declspec(novtable) CachedErrorMessageVtable : public ICachedErrorMessage {
protected:
    // Q14: stand-in vptr store for the lambda-named vtable (see file header)
    CachedErrorMessageVtable() { *reinterpret_cast<const void* const**>(this) = T::Vtable(); }
};

template <class T>
class __declspec(novtable) CachedErrorMessageImpl : public CachedErrorMessageVtable<T> {
public:
    CachedErrorMessageImpl(const T& aFunctor) : m_functor(aFunctor), m_msg() {}
    virtual void GetErrorMsg(BSFixedString& arMsg) const;

    const T& m_functor;
    BSFixedString m_msg;
};

class VDescTable {
public:
    struct Entry {
        BSFixedString First;
        uint64_t Second;
    };
    Entry* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

namespace ByteCode {
#pragma pack(push, 4)
class Argument {
public:
    ~Argument() throw()
    {
        if (kType == 1 || kType == 2 || kType == 8)
            reinterpret_cast<BSFixedString*>(&cValBuffer)->~BSFixedString();
    }
    void Swap(Argument& arOther) throw();
    void GetMemberVarIndex(uint32_t& auiIndex) const throw();
    void GetLocalVarIndex(uint32_t& auiIndex) const throw();
    static Argument CreateVariable(const BSFixedString& asString) throw();

    uint32_t kType;
    uint64_t cValBuffer;
};
#pragma pack(pop)
}

namespace UnlinkedTypes {
class InstructionStream {
public:
    struct ArgumentSeqElem {
        void* pPrev;
        ArgumentSeqElem* pNext;
        uint32_t uiNumUsed;
        ByteCode::Argument* pArgumentsA;
    };

    void UnpackVariableIndices(const Internal::VDescTable& arLocalDesc, const BSScrapArray<BSFixedString>* apReverseMemberVariableLookup, ErrorLogger& arErrorLogger, const BSFixedString& asTypeName, const BSFixedString& asFunctionName);

    uint8_t unk00[0x30];
    ArgumentSeqElem* pHead;
};
}
}

namespace {
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_101df2fa_vftable[];   // CachedErrorMessageImpl<lambda> vtable (MemberVarError's)
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_2941130b_vftable[];   // CachedErrorMessageImpl<lambda_2941130b797500212f7c3f53a9c0c1a2> vtable
struct MemberVarError { uint32_t& idx; const BSFixedString& type; const BSFixedString& func; static const void* const* Vtable() { return BSScript_Internal_CachedErrorMessageImpl_lambda_101df2fa_vftable; } };
struct LocalVarError { uint32_t& idx; const BSFixedString& type; const BSFixedString& func; static const void* const* Vtable() { return BSScript_Internal_CachedErrorMessageImpl_lambda_2941130b_vftable; } };
}
inline const BSFixedString& BSShaderDataEmptyPath()
{
    static BSFixedString empty("");
    return empty;
}

extern BSFixedString sStateVarNameC_BSScriptUnlinkedTypes;
extern BSFixedString sSelfVarNameC_BSScriptUnlinkedTypes;

// src: PC_PDB_2019 0x14278b1b0
void BSScript::UnlinkedTypes::InstructionStream::UnpackVariableIndices(const Internal::VDescTable& arLocalDesc, const BSScrapArray<BSFixedString>* apReverseMemberVariableLookup, ErrorLogger& arErrorLogger, const BSFixedString& asTypeName, const BSFixedString& asFunctionName)
{
    for (ArgumentSeqElem* pElem = pHead; pElem; pElem = pElem->pNext) {
        for (uint32_t i = 0; i < pElem->uiNumUsed; ++i) {
            ByteCode::Argument& arg = pElem->pArgumentsA[i];
            if (arg.kType == 7 && apReverseMemberVariableLookup) {
                bool bDone = false;
                uint32_t uiIndex = 0;
                arg.GetMemberVarIndex(uiIndex);
                if (uiIndex == 0) {
                    arg.Swap(ByteCode::Argument::CreateVariable(sSelfVarNameC_BSScriptUnlinkedTypes));
                } else if (uiIndex == 1) {
                    arg.Swap(ByteCode::Argument::CreateVariable(sStateVarNameC_BSScriptUnlinkedTypes));
                } else {
                    if (uiIndex >= 2 && uiIndex - 2 < apReverseMemberVariableLookup->size) {
                        BSFixedString svarName((*apReverseMemberVariableLookup)[uiIndex - 2]);
                        if (svarName != BSShaderDataEmptyPath()) {
                            arg.Swap(ByteCode::Argument::CreateVariable(svarName));
                            bDone = true;
                        }
                    }
                    if (!bDone) {
                        const MemberVarError f = { uiIndex, asTypeName, asFunctionName };
                        Internal::CachedErrorMessageImpl<MemberVarError> msg(f);
                        arErrorLogger.PostCachedError(msg, ErrorLogger::kError);
                    }
                }
            } else if (arg.kType == 6) {
                uint32_t uiIndex = 0;
                arg.GetLocalVarIndex(uiIndex);
                if (uiIndex < arLocalDesc.usTotalEntries) {
                    const Internal::VDescTable::Entry& kEntry = arLocalDesc.pEntries[uiIndex];
                    arg.Swap(ByteCode::Argument::CreateVariable(kEntry.First));
                } else {
                    const LocalVarError f = { uiIndex, asTypeName, asFunctionName };
                    Internal::CachedErrorMessageImpl<LocalVarError> msg(f);
                    arErrorLogger.PostCachedError(msg, ErrorLogger::kError);
                }
            }
        }
    }
}
}   // namespace ns_BSScript_UnlinkedTypes_InstructionStream_UnpackVariableIndices

// @f4 0x14278bca0  bsscript/BSScriptUnlinkedTypes.cpp:876
namespace ns_BSScript_UnlinkedTypes_InstructionStream_UnpackStream {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_uint_BSTScatterTableScrapAllocator;
extern uint8_t BSScript_UnlinkedTypes_UnpackInstructionsFunctor_vftable;
extern uint8_t BSScript_UnlinkedTypes_BuildInstructionOffsetMapFunctor_vftable;


extern ScrapHeap* MemoryManager_GetThreadScrapHeap(void* manager);
extern void MemoryManager_UpdateInitState(void* allocator, int* state);
extern void BSScript_ByteCode_PackedInstructionStream_ForEachInstruction(void* packed, void* functor);
extern void BSScript_UnlinkedTypes_InstructionBuilder_RevertAllArguments(void* instruction);
extern void BSTArray_BSScript_ByteCode_Argument_BSTArrayHeapAllocator_dtor(void* array);
extern void ScrapHeap_Deallocate(void* heap, void* instruction);
extern void BSScript_ByteCode_PackedInstructionStream_InstructionFunctor_dtor(void* functor);
extern void BSTScatterTableBase_dtor_uint_BSTScatterTableScrapAllocator(void* table);

struct InstructionFunctor {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
};

struct ScatterTable {
    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pTerminator;
};

static inline void SwapScatterTables(ScatterTable& first, ScatterTable& second)
{
    uint32_t count = first.uiSize;
    first.uiSize = second.uiSize;
    second.uiSize = count;
    count = first.uiFree;
    first.uiFree = second.uiFree;
    second.uiFree = count;
    count = first.uiLastFree;
    first.uiLastFree = second.uiLastFree;
    second.uiLastFree = count;
    void* allocator = first.pTerminator;
    first.pTerminator = second.pTerminator;
    second.pTerminator = allocator;
}

struct BSTScrapHashMap_unsigned_int_unsigned_int {
    uint64_t unk00;
    ScatterTable offsetMap;
    ScrapHeap* pThreadScrapHeap;
    uint64_t pTable;
};

struct BuildInstructionOffsetMapFunctor {
    void* vtable;
    uint32_t uiCurrentInstruction;
    uint32_t unk0c;
    uint64_t unk10;
    ScatterTable offsetMap;
    ScrapHeap* InstructionMap_pThreadScrapHeap;
    uint64_t InstructionMap_pTable;
};

struct BSScript_ByteCode_PackedInstructionStream_InstructionInfo {
    uint32_t eOpcode;
    uint16_t uiNumArguments;
    uint16_t unk06;
};

struct BSScript_UnlinkedTypes_InstructionBuilder {
    uint64_t rBuilder;
    uint32_t eOpcode;
    uint16_t field0c;
    uint16_t unk0e;
    BSScript_ByteCode_PackedInstructionStream_InstructionInfo* pInstruction;
    uint8_t bAllArgsValid;
    uint8_t unk19;
    uint16_t unk1a;
    uint32_t unk1c;
    BSTArrayHeapAllocator argsAllocator;
    BSTArrayBase argsBase;
};

struct UnpackInstructionsFunctor {
    void* vtable;
    void* rOutputStream;
    BSTScrapHashMap_unsigned_int_unsigned_int* InstructionOffsetMap;
    uint32_t uiNumInstructionsC;
    uint32_t unk1c;
    ScrapHeap* pScrapHeap;
    BSScript_UnlinkedTypes_InstructionBuilder* pCurrentBuilder;
    uint64_t unk30;
    uint64_t unk38;
};

struct InstructionStream {
    uint64_t pScrapHeap;
    uint32_t uiNumInstructions;
    uint32_t uiNumArguments;
    uint32_t uiLocalVarBitCount;
    uint32_t uiMemberVarBitCount;
};

struct PackedInstructionStream {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t ubLocalVariableBitCount;
    uint8_t ubMemberVariableBitCount;
};

void BSScript_UnlinkedTypes_InstructionStream_UnpackStream(InstructionStream* stream, PackedInstructionStream* arSource)
{
    BuildInstructionOffsetMapFunctor buildFunctor;
    buildFunctor.vtable = &BSScript_UnlinkedTypes_BuildInstructionOffsetMapFunctor_vftable;
    buildFunctor.uiCurrentInstruction = 0;
    buildFunctor.offsetMap.uiSize = 0;
    buildFunctor.offsetMap.uiFree = 0;
    buildFunctor.offsetMap.uiLastFree = 0;
    buildFunctor.offsetMap.pTerminator = &BSTScatterTableKernel_deadbeef_uint_BSTScatterTableScrapAllocator;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    buildFunctor.InstructionMap_pThreadScrapHeap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    buildFunctor.InstructionMap_pTable = 0;

    BSScript_ByteCode_PackedInstructionStream_ForEachInstruction(arSource, &buildFunctor);

    BSTScrapHashMap_unsigned_int_unsigned_int offsetToInstructionMap;
    offsetToInstructionMap.offsetMap.uiSize = 0;
    offsetToInstructionMap.offsetMap.uiFree = 0;
    offsetToInstructionMap.offsetMap.uiLastFree = 0;
    offsetToInstructionMap.offsetMap.pTerminator = &BSTScatterTableKernel_deadbeef_uint_BSTScatterTableScrapAllocator;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    offsetToInstructionMap.pThreadScrapHeap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);

    SwapScatterTables(offsetToInstructionMap.offsetMap, buildFunctor.offsetMap);

    UnpackInstructionsFunctor unpackFunctor;
    unpackFunctor.rOutputStream = stream;
    offsetToInstructionMap.pTable = buildFunctor.InstructionMap_pTable;
    unpackFunctor.InstructionOffsetMap = &offsetToInstructionMap;
    unpackFunctor.uiNumInstructionsC = stream->uiNumInstructions;
    buildFunctor.InstructionMap_pTable = 0;
    unpackFunctor.vtable = &BSScript_UnlinkedTypes_UnpackInstructionsFunctor_vftable;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    unpackFunctor.pScrapHeap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    unpackFunctor.pCurrentBuilder = 0;
    unpackFunctor.unk30 = 0;
    unpackFunctor.unk38 = 0;

    BSScript_ByteCode_PackedInstructionStream_ForEachInstruction(arSource, &unpackFunctor);

    stream->uiLocalVarBitCount = arSource->ubLocalVariableBitCount;
    stream->uiMemberVarBitCount = arSource->ubMemberVariableBitCount;
    unpackFunctor.vtable = &BSScript_UnlinkedTypes_UnpackInstructionsFunctor_vftable;

    if (unpackFunctor.pScrapHeap != 0 && unpackFunctor.pCurrentBuilder != 0)
    {
        BSScript_UnlinkedTypes_InstructionBuilder* instruction = unpackFunctor.pCurrentBuilder;
        if (instruction->bAllArgsValid == 0)
        {
            instruction->eOpcode = 0;
            BSScript_UnlinkedTypes_InstructionBuilder_RevertAllArguments(instruction);
        }
        instruction->pInstruction->eOpcode = instruction->eOpcode;
        instruction->pInstruction->uiNumArguments = instruction->field0c;
        BSTArray_BSScript_ByteCode_Argument_BSTArrayHeapAllocator_dtor(&instruction->argsAllocator);
        ScrapHeap_Deallocate(unpackFunctor.pScrapHeap, unpackFunctor.pCurrentBuilder);
        unpackFunctor.pCurrentBuilder = 0;
    }

    BSScript_ByteCode_PackedInstructionStream_InstructionFunctor_dtor(&unpackFunctor);
    BSTScatterTableBase_dtor_uint_BSTScatterTableScrapAllocator(&offsetToInstructionMap.offsetMap);
    BSTScatterTableBase_dtor_uint_BSTScatterTableScrapAllocator(&buildFunctor.offsetMap);
    BSScript_ByteCode_PackedInstructionStream_InstructionFunctor_dtor(&buildFunctor);
}
}   // namespace ns_BSScript_UnlinkedTypes_InstructionStream_UnpackStream

// @f4 0x14278bed0  bsscript/BSScriptUnlinkedTypes.cpp:906
namespace ns_BSScript_UnlinkedTypes_InstructionStream_ForEachInstruction {
namespace BSScript {
namespace ByteCode {

// One instruction argument (12 bytes).
struct Argument {
    uint32_t kType;
    uint32_t unk04;
    uint32_t unk08;
};

class PackedInstructionStream {
public:
    // One opcode with its argument count (12 bytes).
    struct InstructionInfo {
        uint32_t eOpcode;
        uint16_t uiNumArguments;
        uint16_t unk06;
        uint32_t uiBitStart;
    };
};

}  // namespace ByteCode

namespace UnlinkedTypes {

class InstructionStream {
public:

    // A block of arguments in the chained argument storage.
    struct ArgumentBlock {
        uint64_t pPrev;
        ArgumentBlock* pNext;
        uint32_t uiNumUsed;
        uint32_t unk14;
        ByteCode::Argument* pArgumentsA;
    };

    class InstructionFunctor {
    public:
        virtual ~InstructionFunctor();
        virtual uint32_t VisitArgument(const ByteCode::Argument& argument) = 0;
        virtual uint32_t VisitInstruction(uint32_t opcode, uint16_t argCount) = 0;
    };

    void ForEachInstruction(InstructionFunctor& functor) const;

    uint64_t pScrapHeap;
    uint32_t uiNumInstructions;
    uint32_t uiNumArguments;
    uint64_t unk10;
    uint64_t ScrapBuffer;
    ByteCode::PackedInstructionStream::InstructionInfo* pBaseIntruction;
    uint64_t pCurrentInstruction;
    ArgumentBlock* pHead;
};

// src: PC_PDB_2019 0x14278bed0
void InstructionStream::ForEachInstruction(InstructionFunctor& apFunctor) const
{
    ArgumentBlock* pargBlock = pHead;
    uint32_t uiargInBlock = 0;
    bool stop = false;
    for (uint32_t uicurInst = 0; uicurInst < uiNumInstructions && !stop; ++uicurInst) {
        const ByteCode::PackedInstructionStream::InstructionInfo& rcurInstruction = pBaseIntruction[uicurInst];
        stop = apFunctor.VisitInstruction(rcurInstruction.eOpcode, rcurInstruction.uiNumArguments) == 0;
        if (!stop) {
            bool stopArgs = false;
            for (uint32_t uiarg = 0; uiarg < rcurInstruction.uiNumArguments; ++uiarg) {
                if (!stopArgs) {
                    stopArgs = apFunctor.VisitArgument(pargBlock->pArgumentsA[uiargInBlock]) == 0;
                }
                ++uiargInBlock;
                if (uiargInBlock >= pargBlock->uiNumUsed) {
                    pargBlock = pargBlock->pNext;
                    uiargInBlock = 0;
                }
            }
        }
    }
}

}  // namespace UnlinkedTypes
}  // namespace BSScript
}   // namespace ns_BSScript_UnlinkedTypes_InstructionStream_ForEachInstruction

// @f4 0x14278bfd0  bsscript/BSScriptUnlinkedTypes.cpp:897
namespace ns_BSScript_UnlinkedTypes_InstructionStream_AddToStringTable {
extern void* BSScript_UnlinkedTypes_CollectStringsFunctor_vftable[];

// Reasoned: BSScript::UnlinkedTypes CollectStringsFunctor: vtable plus the captured string set.
struct BSScript_UnlinkedTypes_InstructionStream_AddToStringTable_Functor
{
    void** vtable;  // 0x00
    void*  rStringTable; // 0x08
};

struct InstructionStream;
void BSScript_UnlinkedTypes_InstructionStream_ForEachInstruction(InstructionStream* types, BSScript_UnlinkedTypes_InstructionStream_AddToStringTable_Functor* functor);

// Reasoned: collects the strings of the types into the set.
struct InstructionStream
{
    void BSScript_UnlinkedTypes_InstructionStream_AddToStringTable(void* strings);
};

void InstructionStream::BSScript_UnlinkedTypes_InstructionStream_AddToStringTable(void* arStringTable)
{
    BSScript_UnlinkedTypes_InstructionStream_AddToStringTable_Functor kfunctor;
    kfunctor.vtable = BSScript_UnlinkedTypes_CollectStringsFunctor_vftable;
    kfunctor.rStringTable = arStringTable;
    BSScript_UnlinkedTypes_InstructionStream_ForEachInstruction(this, &kfunctor);
}
}   // namespace ns_BSScript_UnlinkedTypes_InstructionStream_AddToStringTable

// @f4 0x14278c000  bsscript/BSScriptUnlinkedTypes.cpp:938
namespace ns_BSScript_UnlinkedTypes_InstructionStream_WriteToStorage {
extern "C" void* BSScript_UnlinkedTypes_WriteInstructionsFunctor_vftable;
extern "C" void BSScript_UnlinkedTypes_InstructionStream_ForEachInstruction(void* self, void* functor);

struct WriteInstructionsFunctor {
    void* vtable;
    void* StringTable;
    void* rOutput;
    uint64_t unk18;
    uint32_t uiNumArguments;
    uint8_t bValid;
};

extern "C" uint8_t BSScript_UnlinkedTypes_InstructionStream_WriteToStorage(void* self, void* aStringTable, void* arOutput)
{
    WriteInstructionsFunctor functor;
    functor.vtable = &BSScript_UnlinkedTypes_WriteInstructionsFunctor_vftable;
    functor.StringTable = aStringTable;
    functor.rOutput = arOutput;
    functor.unk18 = 0;
    functor.uiNumArguments = 0;
    functor.bValid = 1;
    BSScript_UnlinkedTypes_InstructionStream_ForEachInstruction(self, &functor);
    return functor.bValid;
}
}   // namespace ns_BSScript_UnlinkedTypes_InstructionStream_WriteToStorage

// @f4 0x14278c800  bsscript/BSScriptUnlinkedTypes.cpp:1202
namespace ns_BSScript_UnlinkedTypes_InstructionStream_AddArgument {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

class ScrapHeap
{
public:
    void* Allocate(size_t aSize, size_t aAlignment) throw();
};

namespace BSScript {

namespace ByteCode {
class Argument
{
public:
    Argument(const Argument& arOther) throw();

    uint32_t kType;             // 0x00
    char cValBuffer[8];         // 0x04
};
}

namespace UnlinkedTypes {

class InstructionStream
{
public:
    struct ArgumentSeqElem
    {
        ArgumentSeqElem* pPrev;                 // 0x00
        ArgumentSeqElem* pNext;                 // 0x08
        uint32_t uiCount;                       // 0x10
        ByteCode::Argument* pArguments;         // 0x18
        char storage[32 * sizeof(ByteCode::Argument)];  // 0x20
    };

    void AddArgument(const ByteCode::Argument& arArgument);

    ScrapHeap* pScrapHeap;                      // 0x00
    uint32_t uiNumInstructions;                 // 0x08
    uint32_t uiNumArguments;                    // 0x0c
    char pad10[0x30 - 0x10];
    ArgumentSeqElem* pHead;                     // 0x30
    ArgumentSeqElem* pCurrent;                  // 0x38
    ArgumentSeqElem** ppTail;                   // 0x40
};

// src: PC_PDB_2019 0x14278c800
void InstructionStream::AddArgument(const ByteCode::Argument& arArgument)
{
    ScopedMemoryContext scope(0x15);
    if (!pCurrent || pCurrent->uiCount == 32)
    {
        ArgumentSeqElem* pnewElem = (ArgumentSeqElem*)pScrapHeap->Allocate(sizeof(ArgumentSeqElem), 8);
        pnewElem->pNext = 0;
        pnewElem->pArguments = (ByteCode::Argument*)pnewElem->storage;
        pnewElem->uiCount = 0;
        pnewElem->pPrev = pCurrent;
        *ppTail = pnewElem;
        ppTail = &pnewElem->pNext;
        pCurrent = pnewElem;
    }
    if (!pHead)
        pHead = pCurrent;
    ArgumentSeqElem* current = pCurrent;
    new (&current->pArguments[current->uiCount++]) ByteCode::Argument(arArgument);
    ++uiNumArguments;
}

}
}
}   // namespace ns_BSScript_UnlinkedTypes_InstructionStream_AddArgument

// @f4 0x14278c950  bsscript/BSScriptUnlinkedTypes.cpp:1241
namespace ns_BSScript_UnlinkedTypes_InstructionBuilder_dtor {
struct InstructionInfo {
    uint32_t eOpcode;  // 00
    uint16_t uiNumArguments;  // 04
};
struct InstructionBuilder {
    char pad00[8];
    uint32_t eOpcode;           // 08
    uint16_t b;           // 0C
    char pad0e[2];
    InstructionInfo* pInstruction;   // 10
    bool bAllArgsValid;           // 18
    char pad19[7];
    char AllArgumentsA_pBuffer[8];       // 20
};
void BSScript_UnlinkedTypes_InstructionBuilder_RevertAllArguments(InstructionBuilder* object);
void BSTArray_BSScript_ByteCode_Argument_BSTArrayHeapAllocator_dtor(void* member);

// Computes the values when not ready (BSScript_UnlinkedTypes_InstructionBuilder_RevertAllArguments), copies them out, then runs BSTArray_BSScript_ByteCode_Argument_BSTArrayHeapAllocator_dtor on +0x20.
void BSScript_UnlinkedTypes_InstructionBuilder_dtor(InstructionBuilder* object)
{
    if (!object->bAllArgsValid) {
        object->eOpcode = 0;
        BSScript_UnlinkedTypes_InstructionBuilder_RevertAllArguments(object);
    }
    object->pInstruction->eOpcode = object->eOpcode;
    object->pInstruction->uiNumArguments = object->b;
    BSTArray_BSScript_ByteCode_Argument_BSTArrayHeapAllocator_dtor(object->AllArgumentsA_pBuffer);
}
}   // namespace ns_BSScript_UnlinkedTypes_InstructionBuilder_dtor

// @f4 0x14278c9a0  bsscript/BSScriptUnlinkedTypes.cpp:1258
namespace ns_BSScript_UnlinkedTypes_InstructionBuilder_AddArgument {
struct InstructionBuilder {
    void* target;    // 00
    char pad08[4];
    uint32_t uiNumArguments;  // 0C
    void AddArgument();
};
void BSScript_UnlinkedTypes_InstructionStream_AddArgument(void* target);

// Runs BSScript_UnlinkedTypes_InstructionStream_AddArgument on the target and counts the call.
void InstructionBuilder::AddArgument()
{
    BSScript_UnlinkedTypes_InstructionStream_AddArgument(target);
    ++uiNumArguments;
}
}   // namespace ns_BSScript_UnlinkedTypes_InstructionBuilder_AddArgument

// @f4 0x14278c9c0  bsscript/BSScriptUnlinkedTypes.cpp:1265
namespace ns_BSScript_UnlinkedTypes_InstructionBuilder_RevertAllArguments {
struct BSScript_ByteCode_Argument
{
    uint32_t kType;
    uint32_t cValBuffer[2];
};

struct BSScript_UnlinkedTypes_InstructionStream_ArgumentSeqElem
{
    BSScript_UnlinkedTypes_InstructionStream_ArgumentSeqElem* pPrev;
    BSScript_UnlinkedTypes_InstructionStream_ArgumentSeqElem* pNext;
    uint32_t uiNumUsed;
    BSScript_ByteCode_Argument* pArgumentsA;
};

struct BlockAllocator;
struct InstructionStream
{
    BlockAllocator* pScrapHeap;
    uint32_t uiNumInstructions;
    uint32_t uiNumArguments;
    void* storage;
    void* ScrapBuffer;
    BSScript_UnlinkedTypes_InstructionStream_ArgumentSeqElem* pBaseIntruction;
    BSScript_UnlinkedTypes_InstructionStream_ArgumentSeqElem* pCurrentInstruction;
    BSScript_UnlinkedTypes_InstructionStream_ArgumentSeqElem* pHead;
    BSScript_UnlinkedTypes_InstructionStream_ArgumentSeqElem* pCurrent;
    BSScript_UnlinkedTypes_InstructionStream_ArgumentSeqElem** ppTail;
};

void ScrapHeap_Deallocate(BlockAllocator* allocator, BSScript_UnlinkedTypes_InstructionStream_ArgumentSeqElem* block);
void BSFixedString_dtor(uint32_t* payload);

struct InstructionBuilder
{
    InstructionStream* rBuilder;
    uint32_t eOpcode;
    uint32_t uiNumArguments;
    void RevertAllArguments();
};

void InstructionBuilder::RevertAllArguments()
{
    BSScript_UnlinkedTypes_InstructionStream_ArgumentSeqElem* pcurrElem = rBuilder->pCurrent;
    if (!pcurrElem)
        return;

    rBuilder->uiNumArguments -= uiNumArguments;
    BSScript_UnlinkedTypes_InstructionStream_ArgumentSeqElem* pfreeElem = 0;
    while (uiNumArguments)
    {
        if (pfreeElem)
        {
            pcurrElem = pfreeElem->pPrev;
            pcurrElem->pNext = 0;
            rBuilder->ppTail = &pcurrElem->pNext;
            ScrapHeap_Deallocate(rBuilder->pScrapHeap, pfreeElem);
            rBuilder->pCurrent = pcurrElem;
        }

        uint32_t uinumdestruct = uiNumArguments;
        uint32_t oldCount = pcurrElem->uiNumUsed;
        if (uinumdestruct >= oldCount)
        {
            pfreeElem = pcurrElem;
            uinumdestruct = oldCount;
        }

        BSScript_ByteCode_Argument* pcurrArg = pcurrElem->pArgumentsA + (oldCount - 1);
        pcurrElem->uiNumUsed = oldCount - uinumdestruct;
        uiNumArguments -= uinumdestruct;
        if (uinumdestruct)
        {
            do
            {
                const uint32_t type = pcurrArg->kType;
                --uinumdestruct;
                if (type - 1 <= 1 || type == 8)
                    BSFixedString_dtor(pcurrArg->cValBuffer);
                --pcurrArg;
            } while (uinumdestruct);
        }
    }
}
}   // namespace ns_BSScript_UnlinkedTypes_InstructionBuilder_RevertAllArguments

// @f4 0x14278cab0  bsscript/BSScriptUnlinkedTypes.cpp:1312
namespace ns_BSScript_UnlinkedTypes_Function_Clear {
extern "C" void __cdecl BSScrapArrayAllocator_Deallocate(void* allocator);
extern "C" void __cdecl BSFixedString_ctor_char(void* str, const char* src);
extern "C" void __cdecl BSFixedString_dtor(void* str);
extern "C" void* __cdecl BSFixedString_operator_assign(void* dst, const void* src);
extern "C" void __cdecl BSScript_UnlinkedTypes_InstructionStream_Clear(void* stream);
extern "C" int __cdecl atexit_atonexit(void(__cdecl* func)());
extern "C" void __cdecl atexit_BSFixedString_QEmptyString_empty();

extern unsigned char BSFixedString_QEmptyString_empty[];
extern unsigned BSFixedString_QEmptyString_local_static_guard;

struct BSFixedString {  // src: PC_PDB_2019 0x14278cab0
    void* pData;        // src: PDB 1.10.155

    BSFixedString(const char* src) { BSFixedString_ctor_char(this, src); }
    ~BSFixedString() { BSFixedString_dtor(this); }
    BSFixedString& operator=(const BSFixedString& rhs) {
        BSFixedString_operator_assign(this, &rhs);
        return *this;
    }

    static const BSFixedString& QEmptyString() {  // src: PDB 1.10.155
        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, "");
            atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
        }
        return *reinterpret_cast<const BSFixedString*>(BSFixedString_QEmptyString_empty);
    }
};

class ScrapHeap;
struct BSScrapArrayAllocator {  // src: PDB 1.10.155
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;

    void Deallocate() { BSScrapArrayAllocator_Deallocate(this); }
};

template <class T>
struct BSScrapArray : public BSScrapArrayAllocator {  // src: PDB 1.10.155
    uint32_t iSize;

    void Clear() {
        T* p = static_cast<T*>(pBuffer);
        if (p != nullptr) {
            uint32_t count = iSize;
            if (count != 0) {
                uint64_t i = count;
                do {
                    p->~T();
                    ++p;
                } while (--i != 0);
            }
            Deallocate();
            iSize = 0;
        }
    }
};

namespace BSScript {
namespace IFunction {
enum FunctionType {  // src: PC_PDB_2019 0x14278cab0
    kFunctionType_Normal = 0
};
}  // namespace IFunction

namespace UnlinkedTypes {
struct InstructionStream {  // src: PC_PDB_2019 0x14278cab0
    uint8_t pad[0x48];

    void Clear() { BSScript_UnlinkedTypes_InstructionStream_Clear(this); }
};

class Function {  // src: PC_PDB_2019 0x14278cab0
public:
    BSFixedString sReturnType;
    BSFixedString sDocString;
    bool bNative;
    bool bStatic;
    BSScript::IFunction::FunctionType eFunctionType;
    uint32_t uiUserFlags;
    BSScrapArray<BSFixedString> ArgumentNamesA;
    BSScrapArray<BSFixedString> ArgumentTypesA;
    BSScrapArray<BSFixedString> LocalNamesA;
    BSScrapArray<BSFixedString> LocalTypesA;
    InstructionStream FunctionCode;

    void Clear();
};
}  // namespace UnlinkedTypes
}  // namespace BSScript

extern "C" __declspec(thread) int etMemContextS;  // src: reasoned

namespace {
struct ScopedMemContext {  // src: reasoned
    int saved;
    ScopedMemContext(int ctx) : saved(etMemContextS) { etMemContextS = ctx; }
    ~ScopedMemContext() { etMemContextS = saved; }
};
}  // namespace

// src: PC_PDB_2019 0x14278cab0
void BSScript::UnlinkedTypes::Function::Clear() {
    ScopedMemContext memContext(21);
    sReturnType = BSFixedString::QEmptyString();
    sDocString = BSFixedString::QEmptyString();
    uiUserFlags = 0;
    ArgumentNamesA.Clear();
    ArgumentTypesA.Clear();
    LocalNamesA.Clear();
    LocalTypesA.Clear();
    bNative = false;
    bStatic = false;
    FunctionCode.Clear();
}
}   // namespace ns_BSScript_UnlinkedTypes_Function_Clear

// @f4 0x14278cc90  bsscript/BSScriptUnlinkedTypes.cpp:1331
namespace ns_BSScript_UnlinkedTypes_Function_GetArgument {

struct FixedStringArray
{
    FixedString* entries;
    uint32_t capacity;
    uint32_t count;
    void* allocator;
    uint64_t allocationState;
};

void BSFixedString_operator_assign(FixedString* output, const FixedString* source);

struct Function
{
    uint8_t tableState[0x28];
    FixedStringArray keys;
    FixedStringArray values;

    void BSScript_UnlinkedTypes_Function_GetArgument(uint32_t index, FixedString* key, FixedString* value) const;
};

void Function::BSScript_UnlinkedTypes_Function_GetArgument(uint32_t auiIndex, FixedString* arsName, FixedString* arsType) const
{
    BSFixedString_operator_assign(arsName, &keys.entries[auiIndex]);
    BSFixedString_operator_assign(arsType, &values.entries[auiIndex]);
}
}   // namespace ns_BSScript_UnlinkedTypes_Function_GetArgument

// @f4 0x14278ccf0  bsscript/BSScriptUnlinkedTypes.cpp:1342
namespace ns_BSScript_UnlinkedTypes_Function_SetArgument {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void BSFixedString_operator_assign(void* dest, void* value) throw();

struct Function
{
    char pad00[0x28];
    char* ArgumentNamesA_pBuffer;            // 0x28
    char pad30[0x18];
    char* ArgumentTypesA_pBuffer;           // 0x48

    void BSScript_UnlinkedTypes_Function_SetArgument(uint32_t index, void* a, void* b);
};

void Function::BSScript_UnlinkedTypes_Function_SetArgument(uint32_t auiIndex, void* arsName, void* arsType)
{
    ScopedMemoryContext scope(0x15);
    BSFixedString_operator_assign(ArgumentNamesA_pBuffer + (uint64_t)auiIndex * 8, arsName);
    BSFixedString_operator_assign(ArgumentTypesA_pBuffer + (uint64_t)auiIndex * 8, arsType);
}
}   // namespace ns_BSScript_UnlinkedTypes_Function_SetArgument

// @f4 0x14278cd80  bsscript/BSScriptUnlinkedTypes.cpp:1353
namespace ns_BSScript_UnlinkedTypes_Function_GetLocal {
extern uint64_t BSFixedString_operator_assign(uint64_t, uint64_t);

uint64_t BSScript_UnlinkedTypes_Function_GetLocal(int64_t self,uint64_t auiIndex,uint64_t arsName,uint64_t arsType)
{
  BSFixedString_operator_assign((uint64_t)(arsName), (uint64_t)(*(int64_t *)(self + 0x68) + (auiIndex & 0xffffffff) * 8));
  return BSFixedString_operator_assign((uint64_t)(arsType), (uint64_t)(*(int64_t *)(self + 0x88) + (auiIndex & 0xffffffff) * 8));
}
}   // namespace ns_BSScript_UnlinkedTypes_Function_GetLocal

// @f4 0x14278cde0  bsscript/BSScriptUnlinkedTypes.cpp:1364
namespace ns_BSScript_UnlinkedTypes_Function_SetLocal {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

// src: modding community (shared symbol map)
class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& other) throw();

    const char* pData;
};

struct ScrapArray
{
    void* allocator;            // 0x00
    BSFixedString* data;        // 0x08
    uint32_t capacity;          // 0x10
    uint32_t size;              // 0x14
    char pad18[8];
};

namespace BSScript { namespace UnlinkedTypes {

// src: PC_PDB_2019 0x14278cde0
class Function
{
public:
    void SetLocal(unsigned int auiIndex, const BSFixedString& arsName, const BSFixedString& arsType);

    char pad00[0x60];
    ScrapArray LocalNamesA;       // 0x60
    ScrapArray LocalTypesA;       // 0x80
};

void Function::SetLocal(unsigned int auiIndex, const BSFixedString& arsName, const BSFixedString& arsType)
{
    ScopedMemoryContext scope(0x15);
    LocalNamesA.data[auiIndex] = arsName;
    LocalTypesA.data[auiIndex] = arsType;
}

}}
}   // namespace ns_BSScript_UnlinkedTypes_Function_SetLocal

// @f4 0x14278ce80  bsscript/BSScriptUnlinkedTypes.cpp:1374
namespace ns_BSScript_UnlinkedTypes_Function_SignatureMatches {
void BSFixedString_ctor(BSFixedString_dtor_* self) throw();

struct FixedStringDefault : BSFixedString_dtor_
{
    FixedStringDefault() throw() { BSFixedString_ctor(this); }
};

struct Function
{
    void* sReturnType;                  // 0x00
    char pad08[9];
    uint8_t bStatic;               // 0x11
    char pad12[0x26];
    uint32_t ArgumentNamesA_iSize;             // 0x38
    char pad3c[0xc];
    void** ArgumentTypesA_pBuffer;               // 0x48

    bool BSScript_UnlinkedTypes_Function_SignatureMatches(const Function& other) const;
};

bool Function::BSScript_UnlinkedTypes_Function_SignatureMatches(const Function& other) const
{
    bool equal = sReturnType == other.sReturnType && bStatic == other.bStatic && ArgumentNamesA_iSize == other.ArgumentNamesA_iSize;
    FixedStringDefault sname;
    FixedStringDefault b;
    FixedStringDefault stypeB;
    for (uint32_t uicurParam = 0; equal && uicurParam < ArgumentNamesA_iSize; ++uicurParam)
        equal = equal && ArgumentTypesA_pBuffer[uicurParam] == other.ArgumentTypesA_pBuffer[uicurParam];
    return equal;
}
}   // namespace ns_BSScript_UnlinkedTypes_Function_SignatureMatches

// @f4 0x14278dc00  bsscript/BSScriptUnlinkedTypes.cpp:1576
namespace ns_BSScript_UnlinkedTypes_Function_AddToStringTable {

struct BSScrapArray_BSFixedString
{
    void* pScrapHeap;
    FixedString* pBuffer;
    uint32_t uiAllocSize;
    uint32_t pad14;
    uint32_t iSize;
};

struct Function
{
    FixedString sReturnType;
    FixedString sDocString;
    uint8_t bNative;
    uint8_t bStatic;
    uint16_t pad12;
    uint32_t eFunctionType;
    uint32_t uiUserFlags;
    uint32_t pad1c;
    BSScrapArray_BSFixedString ArgumentNamesA;
    BSScrapArray_BSFixedString ArgumentTypesA;
    BSScrapArray_BSFixedString LocalNamesA;
    BSScrapArray_BSFixedString LocalTypesA;
    uint8_t FunctionCode;
    void AddToStringTable(void* arStringTable);
};

struct Functor
{
    void* vftable;
    void* stringTable;
};

extern unsigned char BSScript_UnlinkedTypes_CollectStringsFunctor_vftable[];
void BSFixedString_ctor(void*);
void BSFixedString_dtor(void*);
void BSFixedString_operator_assign(void*, void*);
extern "C" void BSScript_Internal_WritableStringTable_AddToStringTable(void* a, void* b);
void BSScript_UnlinkedTypes_InstructionStream_ForEachInstruction(void*, void*);

void Function::AddToStringTable(void* arStringTable)
{
    FixedString sname;
    FixedString stype;

    BSScript_Internal_WritableStringTable_AddToStringTable(arStringTable, this);
    BSScript_Internal_WritableStringTable_AddToStringTable(arStringTable, &sDocString);

    for (uint32_t i = 0; i < ArgumentNamesA.iSize; i++)
    {
        BSFixedString_ctor(&sname);
        BSFixedString_ctor(&stype);
        BSFixedString_operator_assign(&sname, &ArgumentNamesA.pBuffer[i]);
        BSFixedString_operator_assign(&stype, &ArgumentTypesA.pBuffer[i]);
        BSScript_Internal_WritableStringTable_AddToStringTable(arStringTable, &sname);
        BSScript_Internal_WritableStringTable_AddToStringTable(arStringTable, &stype);
        BSFixedString_dtor(&stype);
        BSFixedString_dtor(&sname);
    }

    if (bNative == 0)
    {
        for (uint32_t uicurLocal = 0; uicurLocal < LocalNamesA.iSize; uicurLocal++)
        {
            BSFixedString_ctor(&sname);
            BSFixedString_ctor(&stype);
            BSFixedString_operator_assign(&sname, &LocalNamesA.pBuffer[uicurLocal]);
            BSFixedString_operator_assign(&stype, &LocalTypesA.pBuffer[uicurLocal]);
            BSScript_Internal_WritableStringTable_AddToStringTable(arStringTable, &sname);
            BSScript_Internal_WritableStringTable_AddToStringTable(arStringTable, &stype);
            BSFixedString_dtor(&stype);
            BSFixedString_dtor(&sname);
        }
        Functor functor;
        functor.vftable = BSScript_UnlinkedTypes_CollectStringsFunctor_vftable;
        functor.stringTable = arStringTable;
        BSScript_UnlinkedTypes_InstructionStream_ForEachInstruction(&FunctionCode, &functor);
    }
}
}   // namespace ns_BSScript_UnlinkedTypes_Function_AddToStringTable

// @f4 0x14278eb00  bsscript/BSScriptUnlinkedTypes.cpp:1798
namespace ns_BSScript_UnlinkedTypes_Property_Clear {
// The function-local static empty BSFixedString and its guard bits.
extern FixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
// BSFixedString constructor from a C string, and assignment.
void BSFixedString_ctor_char(FixedString* string, const char* text);
FixedString* BSFixedString_operator_assign(FixedString* string, const FixedString* source);
// At-exit destructor of the static string.
void atexit_BSFixedString_QEmptyString_empty();
int atexit_atonexit(void (*function)());

inline const FixedString* EmptyString()
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return &BSFixedString_QEmptyString_empty;
}

struct LocalEntry;
// Entry destructor; entries are allocated with an 8-byte header holding their heap.
void BSScript_UnlinkedTypes_Function_dtor(LocalEntry* entry);
void ScrapHeap_Deallocate(void* heap, void* block);

inline void FreeEntry(LocalEntry* entry)
{
    if (entry != NULL)
    {
        BSScript_UnlinkedTypes_Function_dtor(entry);
        void** header = reinterpret_cast<void**>(entry) - 1;
        ScrapHeap_Deallocate(*header, header);
    }
}

struct Property {
    void* vftable;               // 00
    FixedString sType;   // 08
    LocalEntry* pGetFunction;       // 10
    LocalEntry* pSetFunction;      // 18
    FixedString sAutoVar;   // 20
    FixedString sDocString;  // 28
    uint32_t uiUserFlags;              // 30

    void BSScript_UnlinkedTypes_Property_Clear();
};

// Clear the record: empty names, no count, free both entries.
void Property::BSScript_UnlinkedTypes_Property_Clear()
{
    BSFixedString_operator_assign(&sType, BSFixedString_operator_assign(&sAutoVar, EmptyString()));
    BSFixedString_operator_assign(&sDocString, EmptyString());
    uiUserFlags = 0;
    FreeEntry(pGetFunction);
    FreeEntry(pSetFunction);
    pSetFunction = NULL;
    pGetFunction = NULL;
}
}   // namespace ns_BSScript_UnlinkedTypes_Property_Clear

// @f4 0x14278ed20  bsscript/BSScriptUnlinkedTypes.cpp:1821
namespace ns_BSScript_UnlinkedTypes_Object_dtor {
extern void BSFixedString_dtor(uint64_t);
extern void BSTScatterTableBase_dtor_ObjStruct(uint64_t);
extern void BSTScatterTableBase_dtor_Property(uint64_t);
extern void BSTScatterTableBase_dtor_BSTScrapHashMap_Function(uint64_t);
extern void BSTScatterTableBase_dtor_UnlinkedTypes_Function(uint64_t);
extern void BSTScatterTableBase_dtor_ObjVariable(uint64_t);
extern void BSTScatterTableBase_dtor_ByteCode(uint64_t);
extern void BSScript_UnlinkedTypes_Object_ClearClassInfo(void);
extern void BSTScatterTableBase_dtor_uchar_BSTScatterTableScrapAllocator(uint64_t);
extern void BSScript_UnlinkedTypes_DebugInfo_dtor(uint64_t);

void BSScript_UnlinkedTypes_Object_dtor(int64_t self)
{
  BSScript_UnlinkedTypes_Object_ClearClassInfo();
  BSFixedString_dtor((uint64_t)(self + 0x238));
  BSTScatterTableBase_dtor_ByteCode((uint64_t)(self + 0x210));
  BSTScatterTableBase_dtor_BSTScrapHashMap_Function((uint64_t)(self + 0x1d8));
  BSTScatterTableBase_dtor_UnlinkedTypes_Function((uint64_t)(self + 0x1a8));
  BSTScatterTableBase_dtor_ObjStruct((uint64_t)(self + 0x178));
  BSTScatterTableBase_dtor_UnlinkedTypes_Function((uint64_t)(self + 0x148));
  BSTScatterTableBase_dtor_Property((uint64_t)(self + 0x118));
  BSTScatterTableBase_dtor_ObjVariable((uint64_t)(self + 0xe8));
  BSFixedString_dtor((uint64_t)(self + 0xd0));
  BSFixedString_dtor((uint64_t)(self + 200));
  BSFixedString_dtor((uint64_t)(self + 0xc0));
  BSTScatterTableBase_dtor_uchar_BSTScatterTableScrapAllocator((uint64_t)(self + 0x98));
  BSScript_UnlinkedTypes_DebugInfo_dtor((uint64_t)(self + 0x28));
  BSFixedString_dtor((uint64_t)(self + 0x18));
  BSFixedString_dtor((uint64_t)(self + 0x10));
  BSFixedString_dtor((uint64_t)(self));
  return;
}
}   // namespace ns_BSScript_UnlinkedTypes_Object_dtor

// @f4 0x14278f290  bsscript/BSScriptUnlinkedTypes.cpp:68
uint32_t BSScript_UnlinkedTypes_CountInstructionInfo_operator_call(uint64_t arg1, uint64_t aeOpcode, uint64_t auiNumArguments)
{
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x8) + 6);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = static_cast<uint32_t>(auiNumArguments);
    *reinterpret_cast<uint32_t*>(arg1 + 0x14) = 0;
    if (!(static_cast<int32_t>(static_cast<uint32_t>(aeOpcode)) < static_cast<int32_t>(0x14))) {
        if (!(static_cast<int32_t>(static_cast<uint32_t>(aeOpcode)) <= static_cast<int32_t>(0x16))) {
            if (!(static_cast<int32_t>(static_cast<uint32_t>(aeOpcode)) > static_cast<int32_t>(0x19))) {
                *reinterpret_cast<uint32_t*>(arg1 + 0x8) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x8) + 9);
                return BSContainer::Continue;
            }
            return BSContainer::Continue;
        }
        *reinterpret_cast<uint32_t*>(arg1 + 0xc) = (*reinterpret_cast<const uint32_t*>(arg1 + 0xc) + 1);
        *reinterpret_cast<uint32_t*>(arg1 + 0x10) = static_cast<uint32_t>(auiNumArguments - 0x1);
        return BSContainer::Continue;
    }
    return BSContainer::Continue;
}

// @f4 0x14278f2d0  bsscript/BSScriptUnlinkedTypes.cpp:106
namespace ns_BSScript_UnlinkedTypes_CountInstructionInfo_operator_call_Argument {
namespace BSScript {
namespace ByteCode {

class Argument {
public:
    unsigned int GetBitStreamSize(unsigned int aFirst, unsigned int aSecond) const;
};

}  // namespace ByteCode

namespace BSContainer {

enum class ForEachResult : unsigned int {
    kContinue = 1,
};

}  // namespace BSContainer

namespace UnlinkedTypes {

// Accumulates bit-stream sizes while the unlinked-type walker visits bytecode.
class CountInstructionInfo {
public:
    unsigned int vptrLow;         // +0x0
    unsigned int vptrHigh;        // +0x4
    unsigned int totalSize;       // +0x8
    unsigned int reservedC;       // +0xc
    unsigned int instructionLimit;// +0x10
    unsigned int instructionIndex;// +0x14
    unsigned int firstArg;        // +0x18
    unsigned int secondArg;       // +0x1c

    BSContainer::ForEachResult operator()(ByteCode::Argument const& aArgument);
};

}  // namespace UnlinkedTypes
}  // namespace BSScript

namespace BSScript {

// src: PC_PDB_2019 0x14278f2d0
BSContainer::ForEachResult UnlinkedTypes::CountInstructionInfo::operator()(ByteCode::Argument const& aArgument)
{
    if (instructionIndex < instructionLimit) {
        totalSize += aArgument.GetBitStreamSize(firstArg, secondArg);
    }
    ++instructionIndex;
    return BSContainer::ForEachResult::kContinue;
}

}  // namespace BSScript
}   // namespace ns_BSScript_UnlinkedTypes_CountInstructionInfo_operator_call_Argument

// @f4 0x14278f3c0  bsscript/BSScriptUnlinkedTypes.cpp:175
namespace ns_BSScript_UnlinkedTypes_WriteInstructionsFunctor_operator_call_Opcode {
namespace BSStorageDefs
{
    enum ErrorCode
    {
        kSuccess = 0,
    };

    // The buffer a streaming storage writes into (its write position at 0x10; name assumed).
    struct StreamBuffer
    {
        char cData00[0x10];
        char* pHead;   // 0x10
    };
}

// src: PC_PDB_2019 (BSStorage, 32 bytes: its BSIntrusiveRefCounted base at 0x08, the stream buffer at 0x10)
class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual BSStorageDefs::ErrorCode WriteBytes(unsigned __int64 auiNumBytes, const void* apBuffer);   // slot 5 (name assumed)

    // Writes one value: straight into the stream buffer when streaming, else through the storage.
    template <class T>
    BSStorageDefs::ErrorCode WriteValue(const T& arValue)
    {
        BSStorageDefs::ErrorCode eError;
        if (UseStreamBuffer && upStreamBuffer)
        {
            eError = PrepareStreamBuffer(sizeof(T));
            if (eError == BSStorageDefs::kSuccess)
            {
                BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer;
                *pBuffer->pHead = arValue;
                pBuffer->pHead += sizeof(T);
            }
        }
        else
        {
            eError = WriteBytes(sizeof(T), &arValue);
        }
        return eError;
    }

    // Writes one value; true when it was written.
    template <class T>
    bool Write(const T& arValue)
    {
        bool bWritten = true;
        if (UseStreamBuffer && upStreamBuffer)
        {
            if (PrepareStreamBuffer(sizeof(T)) != ::BSStorageDefs::NONE)
                bWritten = false;
            else
            {
                BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer;
                *reinterpret_cast<T*>(pBuffer->pHead) = arValue;
                pBuffer->pHead += sizeof(T);
            }
        }
        else if (WriteBytes(sizeof(T), &arValue) != BSStorageDefs::kSuccess)
            bWritten = false;
        return bWritten;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiSize);

public:
    unsigned int uiRefCount;                       // 0x08 (BSIntrusiveRefCounted)
    BSStorageDefs::StreamBuffer* upStreamBuffer;   // 0x10
    bool UseStreamBuffer;                          // 0x18
};

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

namespace BSScript
{
    namespace ByteCode
    {
        enum Opcode
        {
        };
    }

    namespace UnlinkedTypes
    {
        namespace
        {
            // Writes each instruction's opcode to the storage (the storage at 0x10, the current opcode and its argument
            // counters at 0x18-0x20, the success flag at 0x24).
            class WriteInstructionsFunctor
            {
            public:
                virtual BSContainer::ForEachResult operator()(ByteCode::Opcode aeOpcode, unsigned int auiNumArguments);

                char cFunctorData[0x10 - 0x08];
                BSStorage* pStorage;               // 0x10
                ByteCode::Opcode eOpcode;          // 0x18
                unsigned int uiArgIndex;           // 0x1c
                unsigned int uiArgCount;           // 0x20
                bool bSuccess;                     // 0x24
            };

            // src: PC_PDB_2019 0x14278f3c0
            BSContainer::ForEachResult WriteInstructionsFunctor::operator()(ByteCode::Opcode aeOpcode, unsigned int auiNumArguments)
            {
                eOpcode = aeOpcode;
                uiArgIndex = 0;
                uiArgCount = auiNumArguments;
                bSuccess = bSuccess && pStorage->Write(static_cast<unsigned char>(aeOpcode));
                return bSuccess ? BSContainer::Continue : BSContainer::Stop;
            }
        }
    }
}
}   // namespace ns_BSScript_UnlinkedTypes_WriteInstructionsFunctor_operator_call_Opcode

// @f4 0x14278f470  bsscript/BSScriptUnlinkedTypes.cpp:190
namespace ns_BSScript_UnlinkedTypes_WriteInstructionsFunctor_operator_call_Argument {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1,
};
}  // namespace BSContainer

namespace BSScript {
namespace ByteCode {
enum Opcode : int32_t {
    CallMethod = 0x17,
    CallParent = 0x18,
    CallStatic = 0x19,
};

struct Argument {
    enum Type : int32_t {
        Var = 0x1,
        StringLit = 0x2,
        IntLit = 0x3,
        FloatLit = 0x4,
        BoolLit = 0x5,
        LocalVar = 0x6,
        MemberVar = 0x7,
        TypeName = 0x8,
    };

    Type kType;
    char cValBuffer[8];
};
}  // namespace ByteCode

namespace Internal {
struct WritableStringTable;
}  // namespace Internal
}  // namespace BSScript

struct BSStorage;

// src: PDB 1.10.155
void BSFixedString_dtor(void* string);

// src: PDB 1.10.155
BSScript::ByteCode::Argument* BSScript_ByteCode_Argument_CreateIntLiteral(BSScript::ByteCode::Argument* aArg, int aVal);

// src: PDB 1.10.155
bool BSScript_ByteCode_Argument_WriteToStorage(const BSScript::ByteCode::Argument* aArgument,
                   const BSScript::Internal::WritableStringTable* aStringTable,
                   BSStorage* aOutput);

namespace BSScript {
namespace UnlinkedTypes {

struct InstructionFunctor {  // src: PDB 1.10.155
    virtual ~InstructionFunctor();
    virtual BSContainer::ForEachResult operator()(const ByteCode::Argument* aArgument);
    virtual BSContainer::ForEachResult operator()(ByteCode::Opcode aOpcode, unsigned int aNumArgs);
};

struct WriteInstructionsFunctor : InstructionFunctor {  // src: PDB 1.10.155
    const Internal::WritableStringTable* StringTable;
    BSStorage* rOutput;
    ByteCode::Opcode eOpcode;
    uint32_t uiCurArgument;
    uint32_t uiNumArguments;
    bool bValid;

    BSContainer::ForEachResult BSScript_UnlinkedTypes_WriteInstructionsFunctor_operator_call(const ByteCode::Argument* aArgument);
};

}  // namespace UnlinkedTypes
}  // namespace BSScript

// BSScript::UnlinkedTypes::WriteInstructionsFunctor::operator()  // src: PDB 1.10.155
BSContainer::ForEachResult BSScript::UnlinkedTypes::WriteInstructionsFunctor::BSScript_UnlinkedTypes_WriteInstructionsFunctor_operator_call(
    const ByteCode::Argument* aArgument)
{
    BSContainer::ForEachResult result = BSContainer::kStop;

    this->bValid = this->bValid && BSScript_ByteCode_Argument_WriteToStorage(aArgument, this->StringTable, this->rOutput);

    if (this->bValid) {
        int count;
        if (this->eOpcode == ByteCode::CallParent) {
            if (this->uiCurArgument != 1) {
                goto done;
            }
            count = this->uiNumArguments - 2;
        } else {
            if ((this->eOpcode != ByteCode::CallMethod && this->eOpcode != ByteCode::CallStatic) || this->uiCurArgument != 2) {
                goto done;
            }
            count = this->uiNumArguments - 3;
        }

        ByteCode::Argument arg;
        ByteCode::Argument* literal = BSScript_ByteCode_Argument_CreateIntLiteral(&arg, count);
        this->bValid = BSScript_ByteCode_Argument_WriteToStorage(literal, this->StringTable, this->rOutput);

        if ((unsigned int)(arg.kType - 1) <= 1 || arg.kType == ByteCode::Argument::TypeName) {
            BSFixedString_dtor(arg.cValBuffer);
        }
    }

done:
    ++this->uiCurArgument;
    result = this->bValid ? BSContainer::kContinue : BSContainer::kStop;
    return result;
}
}   // namespace ns_BSScript_UnlinkedTypes_WriteInstructionsFunctor_operator_call_Argument

// @f4 0x14278f530  bsscript/BSScriptUnlinkedTypes.cpp:247
namespace ns_BSScript_UnlinkedTypes_BuildInstructionOffsetMapFunctor_operator_call_Opcode {
struct Object2 {
    uint8_t pad0[0x20];
    void* pTable;
};

struct Object {
    uint8_t pad0[8];
    uint32_t uiCurrentInstruction;
    uint8_t padC[0xC];
    Object2 m18;
};

void BSCRC32_GenerateCRC_2(void*, int, int);
unsigned char BSTScatterTableKernel_SetAt_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(void*, void*, int, void*, void*, void*);
void BSTScatterTableBase_Rehash_uint_BSTScatterTableScrapAllocator(void*);

int BSScript_UnlinkedTypes_BuildInstructionOffsetMapFunctor_operator_call_Opcode(Object* apArg1, int aeOpCode, int auiBitOffset, int auiArg2)
{
    int crc;
    uint8_t functor;
    Object2* table = &apArg1->m18;
    BSCRC32_GenerateCRC_2(&crc, auiBitOffset, 0);
    int value = crc;
    if (!BSTScatterTableKernel_SetAt_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(table, table->pTable, crc, &auiBitOffset, &apArg1->uiCurrentInstruction, &functor))
    {
        do
        {
            BSTScatterTableBase_Rehash_uint_BSTScatterTableScrapAllocator(table);
        } while (!BSTScatterTableKernel_SetAt_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(table, table->pTable, value, &auiBitOffset, &apArg1->uiCurrentInstruction, &functor));
    }
    (&apArg1->uiCurrentInstruction)[0] += 1;
    return BSContainer::Continue;
}
}   // namespace ns_BSScript_UnlinkedTypes_BuildInstructionOffsetMapFunctor_operator_call_Opcode

// @f4 0x14278f5e0  bsscript/BSScriptUnlinkedTypes.cpp:259
// Returns zero.
int BSScript_UnlinkedTypes_BuildInstructionOffsetMapFunctor_operator_call_Argument() { return BSContainer::Stop; }

// @f4 0x14278f5f0  bsscript/BSScriptUnlinkedTypes.cpp:299
namespace ns_BSScript_UnlinkedTypes_UnpackInstructionsFunctor_dtor {
// The inner helper that is reset and freed.
struct BSScript_UnlinkedTypes_InstructionBuilder
{
    unsigned char pad08[8];
    uint32_t eOpcode;         // 0x08
    uint16_t field0c;         // 0x0c
    unsigned char pad0e[2];
    void* pInstruction;            // 0x10
    uint8_t bAllArgsValid;          // 0x18
    unsigned char pad19[7];
    void* field20;            // 0x20
};

// The functor being destroyed.
struct UnpackInstructionsFunctor
{
    void* vtable;             // 0x00
    unsigned char pad08[0x18];
    void* pScrapHeap;            // 0x20
    void* pCurrentBuilder;            // 0x28
};

extern "C" void* BSScript_UnlinkedTypes_UnpackInstructionsFunctor_vftable[];
extern "C" void BSScript_UnlinkedTypes_InstructionBuilder_RevertAllArguments(void* inner);
extern "C" void BSTArray_BSScript_ByteCode_Argument_BSTArrayHeapAllocator_dtor(void* field);
extern "C" void ScrapHeap_Deallocate(void* heap, void* block);
extern "C" void BSScript_ByteCode_PackedInstructionStream_InstructionFunctor_dtor(void* self);

// Releases the inner helper and then the base object.
extern "C" void BSScript_UnlinkedTypes_UnpackInstructionsFunctor_dtor(UnpackInstructionsFunctor* self)
{
    self->vtable = BSScript_UnlinkedTypes_UnpackInstructionsFunctor_vftable;
    if (self->pScrapHeap != 0)
    {
        BSScript_UnlinkedTypes_InstructionBuilder* inner = (BSScript_UnlinkedTypes_InstructionBuilder*)self->pCurrentBuilder;
        if (inner != 0)
        {
            if (inner->bAllArgsValid == 0)
            {
                inner->eOpcode = 0;
                BSScript_UnlinkedTypes_InstructionBuilder_RevertAllArguments(inner);
            }

            *(uint32_t*)inner->pInstruction = inner->eOpcode;
            *(uint16_t*)((char*)inner->pInstruction + 4) = inner->field0c;
            BSTArray_BSScript_ByteCode_Argument_BSTArrayHeapAllocator_dtor(&inner->field20);

            ScrapHeap_Deallocate(self->pScrapHeap, self->pCurrentBuilder);
            self->pCurrentBuilder = 0;
        }
    }

    BSScript_ByteCode_PackedInstructionStream_InstructionFunctor_dtor(self);
}
}   // namespace ns_BSScript_UnlinkedTypes_UnpackInstructionsFunctor_dtor

// @f4 0x14278f680  bsscript/BSScriptUnlinkedTypes.cpp:314
namespace ns_BSScript_UnlinkedTypes_UnpackInstructionsFunctor_operator_call_Opcode {
namespace BSContainer
{
    enum ForEachResult { kContinue = 1 }; // src: reasoned from the iteration callback
}


namespace BSScript
{
namespace ByteCode
{
    enum Opcode { kNop = 0 }; // src: reasoned from the reverted instruction
    class Argument; // src: PC_PDB_2019 0x142791980
}
}

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* array);

template <class T, class Allocator>
class BSTArray // src: RTTI
{
public:
    ~BSTArray();

    Allocator allocator;
    BSTArrayBase array;
};

namespace BSScript
{
namespace UnlinkedTypes
{
    // src: reasoned from the instruction stream's record layout
    struct Instruction
    {
        ByteCode::Opcode eOpcode;
        uint16_t uiNumArguments;
        uint32_t uiBitStart;
    };

    // src: PC_PDB_2019 0x14278c8f0
    class InstructionStream
    {
    public:
        BSTArray<ByteCode::Argument, BSTArrayHeapAllocator> arguments;
        Instruction* ScrapBuffer;
        Instruction* pBaseIntruction;
        Instruction* pCurrentInstruction;
    };

    // src: PC_PDB_2019 0x14278c8f0
    class InstructionBuilder
    {
    public:
        void Finish()
        {
            if (!bAllArgsValid)
            {
                eOpcode = ByteCode::kNop;
                RevertAllArguments();
            }
            pInstruction->eOpcode = eOpcode;
            pInstruction->uiNumArguments = static_cast<uint16_t>(uiNumArguments);
            AllArgumentsA.~BSTArray();
        }

        InstructionStream* rBuilder;
        ByteCode::Opcode eOpcode;
        uint32_t uiNumArguments;
        Instruction* pInstruction;
        bool bAllArgsValid;
        BSTArray<ByteCode::Argument, BSTArrayHeapAllocator> AllArgumentsA;

    private:
        void RevertAllArguments();
    };

    // src: PC_PDB_2019 0x14278f680
    class UnpackInstructionsFunctor
    {
    public:
        virtual BSContainer::ForEachResult operator()(ByteCode::Opcode aeOpcode, unsigned int,
                                                      unsigned int auiNumArguments);

    private:
        InstructionStream* rOutputStream;
        const void* InstructionOffsetMap; // src: reasoned from the unpacking context
        void* argumentDestination; // src: reasoned from the unpacking context
        ScrapHeap* pScrapHeap;
        InstructionBuilder* pCurrentBuilder;
        unsigned int uiNextInstruction;
        ByteCode::Opcode eCurOpcode;
        unsigned int uiCurArgument;
        unsigned int uiNumArguments;
    };

    // src: PC_PDB_2019 0x14278f680
    BSContainer::ForEachResult UnpackInstructionsFunctor::operator()(ByteCode::Opcode aeOpcode, unsigned int,
                                                                    unsigned int auiNumArguments)
    {
        if (pScrapHeap != nullptr)
        {
            if (pCurrentBuilder != nullptr)
            {
                pCurrentBuilder->Finish();
                pScrapHeap->Deallocate(pCurrentBuilder);
            }

            InstructionBuilder* next = static_cast<InstructionBuilder*>(
                pScrapHeap->Allocate(sizeof(InstructionBuilder), __alignof(InstructionBuilder)));
            pCurrentBuilder = next;
            if (next != nullptr)
            {
                InstructionStream* output = rOutputStream;
                next->eOpcode = aeOpcode;
                next->uiNumArguments = 0;
                next->rBuilder = output;
                next->pInstruction = nullptr;
                next->bAllArgsValid = true;
                BSTArray<ByteCode::Argument, BSTArrayHeapAllocator>& savedArguments = next->AllArgumentsA;
                BSTArrayHeapAllocator_ctor(&savedArguments.allocator);
                BSTArrayBase_ctor(&savedArguments.array);
                output = next->rBuilder;
                next->pInstruction = output->pCurrentInstruction;
                ++output->pCurrentInstruction;
            }
        }

        ++uiNextInstruction;
        eCurOpcode = aeOpcode;
        uiCurArgument = 0;
        uiNumArguments = auiNumArguments;
        return BSContainer::kContinue;
    }
}
}
}   // namespace ns_BSScript_UnlinkedTypes_UnpackInstructionsFunctor_operator_call_Opcode

// @f4 0x14278f8e0  bsscript/BSScriptUnlinkedTypes.cpp:398
// Returns the fixed value 0x1; what the value means is not known yet.
int BSScript_UnlinkedTypes_CollectStringsFunctor_operator_call_Opcode()
{
    return BSContainer::Continue;
}

// @f4 0x14278f8f0  bsscript/BSScriptUnlinkedTypes.cpp:407
namespace ns_BSScript_UnlinkedTypes_CollectStringsFunctor_operator_call_Argument {
struct BSScript_ByteCode_Argument
{
    uint32_t kType;
};

struct Holder
{
    void* unk00;
    void* rStringTable;
};

void BSFixedString_ctor(void* output);
void BSScript_ByteCode_Argument_GetVarName(BSScript_ByteCode_Argument* value, BSFixedString* name);
void BSScript_ByteCode_Argument_GetStringLiteral(BSScript_ByteCode_Argument* value, BSFixedString* name);
void BSScript_ByteCode_Argument_GetTypeName(BSScript_ByteCode_Argument* value, BSFixedString* name);
void BSScript_Internal_WritableStringTable_AddToStringTable(void* target, BSFixedString* name);
void BSFixedString_dtor(BSFixedString* str);

int BSScript_UnlinkedTypes_CollectStringsFunctor_operator_call_Argument(Holder* holder, BSScript_ByteCode_Argument* value)
{
    BSFixedString name;
    uint32_t kind = value->kType;

    if (kind == 1) {
        BSFixedString_ctor(&name);
        BSScript_ByteCode_Argument_GetVarName(value, &name);
    } else if (kind == 2) {
        BSFixedString_ctor(&name);
        BSScript_ByteCode_Argument_GetStringLiteral(value, &name);
    } else if (kind == 8) {
        BSFixedString_ctor(&name);
        BSScript_ByteCode_Argument_GetTypeName(value, &name);
    } else {
        return BSContainer::Continue;
    }

    BSScript_Internal_WritableStringTable_AddToStringTable(holder->rStringTable, &name);
    BSFixedString_dtor(&name);
    return BSContainer::Continue;
}
}   // namespace ns_BSScript_UnlinkedTypes_CollectStringsFunctor_operator_call_Argument

// @f4 0x14278f9b0  bsscript/BSScriptUnlinkedTypes.cpp:600
namespace ns_BSScriptUnlinkedTypes_lambda_642ffada_operator_call {
uint64_t BSFixedString_QString(uint64_t);
void BSsprintf_char_uint64(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
void BSScript_FormatError_BSScriptErrorLogger(uint64_t, uint64_t, uint64_t, uint64_t);
void BSFixedString_operator_shl(uint64_t, uint64_t);

void BSScriptUnlinkedTypes_lambda_642ffada_operator_call(uint64_t *self,uint64_t arsError)

{
  uint64_t string;
  uint64_t string2;
  uint64_t string3;
  uint8_t serrorText [1024];
  uint8_t serrorString [1024];

  string = BSFixedString_QString((uint64_t)(self[2]));
  string2 = BSFixedString_QString((uint64_t)(self[1]));
  string3 = BSFixedString_QString((uint64_t)(*self));
  BSsprintf_char_uint64((uint64_t)(serrorText),(uint64_t)(0x400),(uint64_t)("Failed to find variable %s used in %s.%s()"),(uint64_t)(string3),(uint64_t)(string2),(uint64_t)(string));
  BSScript_FormatError_BSScriptErrorLogger((uint64_t)(serrorText),(uint64_t)(2),(uint64_t)(serrorString),(uint64_t)(0x400));
  BSFixedString_operator_shl((uint64_t)(arsError),(uint64_t)(serrorString));
  return;
}
}   // namespace ns_BSScriptUnlinkedTypes_lambda_642ffada_operator_call

// @f4 0x14278fa80  bsscript/BSScriptUnlinkedTypes.cpp:693
namespace ns_BSScriptUnlinkedTypes_lambda_101df2fa_operator_call {
extern "C" void* BSFixedString_QString(void* self);
extern "C" int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);
extern "C" void BSScript_FormatError_BSScriptErrorLogger(const char* src, int mode, char* dest, uint32_t size);
extern "C" void BSFixedString_operator_shl(void* self, const char* str);

struct Cls {
    void* uimemberVarIndex;
    void* asTypeName;
    void* asFunctionName;
};

extern "C" void BSScriptUnlinkedTypes_lambda_101df2fa_operator_call(Cls* self, void* arsError)
{
    char serrorText[0x400];
    char serrorString[0x400];
    void* a = BSFixedString_QString(self->asFunctionName);
    void* b = BSFixedString_QString(self->asTypeName);
    uint32_t id = *static_cast<uint32_t*>(self->uimemberVarIndex);
    BSsprintf_char_uint64(serrorText, 0x400, "Failed to find member variable %u used in %s.%s()", id, b, a);
    BSScript_FormatError_BSScriptErrorLogger(serrorText, BSScript::ErrorLogger::ERR_ERROR, serrorString, 0x400);
    BSFixedString_operator_shl(arsError, serrorString);
}
}   // namespace ns_BSScriptUnlinkedTypes_lambda_101df2fa_operator_call

// @f4 0x14278fb40  bsscript/BSScriptUnlinkedTypes.cpp:719
namespace ns_BSScriptUnlinkedTypes_lambda_2941130b_operator_call {
extern "C" void* BSFixedString_QString(void* self);
extern "C" int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);
extern "C" void BSScript_FormatError_BSScriptErrorLogger(const char* src, int mode, char* dest, uint32_t size);
extern "C" void BSFixedString_operator_shl(void* self, const char* str);

struct Cls {
    void* uilocalVarIndex;
    void* asTypeName;
    void* asFunctionName;
};

extern "C" void BSScriptUnlinkedTypes_lambda_2941130b_operator_call(Cls* self, void* arsError)
{
    char serrorText[0x400];
    char serrorString[0x400];
    void* a = BSFixedString_QString(self->asFunctionName);
    void* b = BSFixedString_QString(self->asTypeName);
    uint32_t id = *static_cast<uint32_t*>(self->uilocalVarIndex);
    BSsprintf_char_uint64(serrorText, 0x400, "Failed to find local variable %u used in %s.%s()", id, b, a);
    BSScript_FormatError_BSScriptErrorLogger(serrorText, BSScript::ErrorLogger::ERR_ERROR, serrorString, 0x400);
    BSFixedString_operator_shl(arsError, serrorString);
}
}   // namespace ns_BSScriptUnlinkedTypes_lambda_2941130b_operator_call

// @f4 0x14278fbf0  bsscript/BSScriptUnlinkedTypes.cpp:974
namespace ns_BSScriptUnlinkedTypes_lambda_9fbbb53d_operator_call {
struct Reader {
    const uint8_t* ucopcode;
};
void BSsprintf_char_uint64(char* buffer, uint32_t size, const char* format, ...);
void BSFixedString_operator_shl(void* message, const char* text);

// Builds the "Unknown opcode" message for the byte at the reader's position.
void BSScriptUnlinkedTypes_lambda_9fbbb53d_operator_call(Reader* reader, void* arsError)
{
    char serrorString[0x400];
    BSsprintf_char_uint64(serrorString, 0x400, "Unknown opcode: 0x%Xh", *reader->ucopcode);
    BSFixedString_operator_shl(arsError, serrorString);
}
}   // namespace ns_BSScriptUnlinkedTypes_lambda_9fbbb53d_operator_call

// @f4 0x14278fc50  bsscript/BSScriptUnlinkedTypes.cpp:991
namespace ns_BSScriptUnlinkedTypes_lambda_3f09d96f_operator_call {
struct InstructionCursor
{
    const uint8_t* ucopcode;
};

struct FixedString;

int BSsprintf_char_uint64(char* buffer, size_t capacity, const char* format, ...);
void BSFixedString_operator_shl(FixedString* text, const char* value);

void BSScriptUnlinkedTypes_lambda_3f09d96f_operator_call(const InstructionCursor* cursor, FixedString* arsError)
{
    char serrorString[1024];
    BSsprintf_char_uint64(serrorString, sizeof(serrorString), "Opcode too new for file version: 0x%Xh",
                  static_cast<unsigned int>(*cursor->ucopcode));
    BSFixedString_operator_shl(arsError, serrorString);
}
}   // namespace ns_BSScriptUnlinkedTypes_lambda_3f09d96f_operator_call

// @f4 0x14278fcc0  bsscript/BSScriptUnlinkedTypes.cpp:1014
namespace ns_BSScriptUnlinkedTypes_lambda_3e02586c_operator_call {
// The interned string type assigned from a character buffer.  src: RTTI
class BSFixedString {
public:
    BSFixedString& operator=(const char* text);
};

// A record with an id, a label and a nested value pointer.  src: reasoned name
struct LabelSource {
    void* uicurArg;   // +0x00 -> int32 id
    void* uicurInst;   // +0x08 -> int32 value
    void* kdefinition;   // +0x10 -> object with a pointer at +0x08
};

// Formats up to 0x400 characters using the engine's shared formatter.
// src: reasoned name
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// The format string used for the label.  src: string in the executable

// Formats the source's label into the destination string.  src: reasoned name
void FormatLabel(LabelSource* self, BSFixedString* arsError)
{
    char serrorString[0x400];

    FormatTextBuffer(serrorString, 0x400, "Failed to read argument %u on instruction %u (%s)",
                     *(int32_t*)self->uicurArg,
                     *(int32_t*)self->uicurInst,
                     *(void**)((char*)self->kdefinition + 8));

    *arsError = serrorString;
}
}   // namespace ns_BSScriptUnlinkedTypes_lambda_3e02586c_operator_call

// @f4 0x14278fd30  bsscript/BSScriptUnlinkedTypes.cpp:1156
namespace ns_BSScriptUnlinkedTypes_lambda_f2b91fcc_operator_call {
struct lambda_f2b91fcc { unsigned int* uivarArgsLeft; };   // the members used here

extern "C" int BSsprintf_char_uint64(char* buffer, uint64_t size, const char* format, ...);
extern "C" void* BSFixedString_operator_shl(void* self, const char* str);

extern "C" void* BSScriptUnlinkedTypes_lambda_f2b91fcc_operator_call(lambda_f2b91fcc* self, void* arsError)
{
    char serrorString[0x400];
    int value = *reinterpret_cast<int*>(self->uivarArgsLeft);
    BSsprintf_char_uint64(serrorString, 0x400, "Function call has %u parameters, and we only support up to %d", value, 0x1FF);
    return BSFixedString_operator_shl(arsError, serrorString);
}
}   // namespace ns_BSScriptUnlinkedTypes_lambda_f2b91fcc_operator_call

// @f4 0x14278fda0  bsscript/BSScriptUnlinkedTypes.cpp:1177
namespace ns_BSScriptUnlinkedTypes_lambda_3215cdc4_operator_call {
extern "C" int BSsprintf_char_uint64(char* buffer, uint64_t size, const char* format, ...);
extern "C" void BSFixedString_operator_shl(void* self, const char* text);

struct Cls {
    uint32_t* unk00;
    uint8_t unk08[8];
    void* unk10;
};

extern "C" void BSScriptUnlinkedTypes_lambda_3215cdc4_operator_call(Cls* self, void* arsError)
{
    uint32_t* p0 = self->unk00;
    void* p8 = *reinterpret_cast<void**>(self->unk08);
    void* p10 = self->unk10;
    uint32_t val0 = *p0;
    void* p8_8 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p8) + 8);
    char serrorString[0x400];
    BSsprintf_char_uint64(serrorString, 0x400, "Argument %u on instruction %s must be %s", val0, p8_8, p10);
    BSFixedString_operator_shl(arsError, serrorString);
}
}   // namespace ns_BSScriptUnlinkedTypes_lambda_3215cdc4_operator_call

// @f4 0x14278fe20  bsscript/BSScriptUnlinkedTypes.cpp:1429
uint64_t BSFixedString_QString(uint64_t);
void BSsprintf_char_uint64(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
void BSScript_FormatError_BSScriptErrorLogger(uint64_t, uint64_t, uint64_t, uint64_t);
void BSFixedString_operator_shl(uint64_t, uint64_t);

void BSScriptUnlinkedTypes_lambda_a2cee023_operator_call(uint64_t *self,uint64_t arError)

{
  uint64_t string;
  uint64_t string2;
  uint8_t errorText [1024];
  uint8_t errorString [1024];

  string = BSFixedString_QString((uint64_t)(self[1]));
  string2 = BSFixedString_QString((uint64_t)(*self));
  BSsprintf_char_uint64((uint64_t)(errorText),(uint64_t)(0x400),(uint64_t)("%s.%s() is flagged as a non-normal function. Native functions must be normal."),(uint64_t)(string2),(uint64_t)(string));
  BSScript_FormatError_BSScriptErrorLogger((uint64_t)(errorText),(uint64_t)(2),(uint64_t)(errorString),(uint64_t)(0x400));
  BSFixedString_operator_shl((uint64_t)(arError),(uint64_t)(errorString));
  return;
}

// @f4 0x14278fec0  bsscript/BSScriptUnlinkedTypes.cpp:1842
namespace ns_BSScriptUnlinkedTypes_lambda_aa2e6866_operator_call {
extern void ScrapHeap_Deallocate(void* heap, void* block);
extern void BSFixedString_dtor(void* fixedString);
extern void BSScript_UnlinkedTypes_Function_dtor(void* func);
extern void BSTScatterTableBase_dtor_UnlinkedTypes_Function(void* scatterTableBase);

namespace {

inline void ScrapDeallocateObject(void* obj) {
    void** header = reinterpret_cast<void**>(obj) - 1;
    ScrapHeap_Deallocate(*header, header);
}

struct FunctionEntry {
    void* key;
    void* value;
    FunctionEntry* next;

    void Clear() {
        void* fn = value;
        if (fn) {
            BSScript_UnlinkedTypes_Function_dtor(fn);
            ScrapDeallocateObject(fn);
        }
        next = nullptr;
        BSFixedString_dtor(&key);
    }
};

struct StateFunctionsTable {
    uint32_t sizePolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSearchIndex;
    FunctionEntry* chainEnd;
    void* scrapHeap;
    FunctionEntry* entries;
};

struct UnlinkedState {
    uint64_t pad0;
    StateFunctionsTable functions;
};

} // namespace

// src: PC_PDB_2019 0x14278fec0
uint32_t BSScriptUnlinkedTypes_lambda_aa2e6866_operator_call(void* self, void* key, UnlinkedState* apState) {
    (void)self;
    (void)key;
    if (apState) {
        StateFunctionsTable& table = apState->functions;
        FunctionEntry* entry = table.entries;
        if (entry) {
            uint32_t remaining = table.capacity;
            while (remaining) {
                --remaining;
                if (entry->next) {
                    entry->Clear();
                }
                ++entry;
            }
            ScrapHeap_Deallocate(table.scrapHeap, table.entries);
            table.capacity = 0;
            table.entries = nullptr;
        } else {
            table.capacity = 0;
        }
        table.freeCount = table.capacity;
        table.freeSearchIndex = table.capacity;
        BSTScatterTableBase_dtor_UnlinkedTypes_Function(&table);
        ScrapDeallocateObject(apState);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSScriptUnlinkedTypes_lambda_aa2e6866_operator_call

// @f4 0x142790020  bscore/bstarrayalg.h:137
namespace ns_ClearArray_FunctionDebugInfo {
struct BSTArray {
    char pad00[8];
    void* pBuffer;      // 08
    char pad10[8];
    uint32_t iSize;  // 18
};
void BSTArray_ForEach_FunctionDebugInfo(BSTArray* object, void** result);
void BSScrapArrayAllocator_Deallocate(BSTArray* object);

// Runs BSTArray_ForEach_FunctionDebugInfo, then, when there is data, frees it (BSScrapArrayAllocator_Deallocate) if asked and empties the object.
void ClearArray_FunctionDebugInfo(BSTArray* object, bool abFreeMemory)
{
    void* result;
    BSTArray_ForEach_FunctionDebugInfo(object, &result);
    if (object->pBuffer) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(object);
        }
        object->iSize = 0;
    }
}
}   // namespace ns_ClearArray_FunctionDebugInfo

// @f4 0x142790060  bscore/bstarrayalg.h:137
namespace ns_ClearArray_PropertyGroupInfo {
struct OwnedObject;

struct ObjectList {
    void* pScrapHeap;
    BSTArrayHeapAllocator allocator;   // 0x08
    BSTArrayBase base;                 // 0x18
};

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSScript_UnlinkedTypes_PropertyGroupInfo_dtor(OwnedObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, OwnedObject* object, int mode);
void BSScrapArrayAllocator_Deallocate(void* array);

void ClearArray_PropertyGroupInfo(ObjectList* arArray, bool abFreeMemory)
{
    OwnedObject** cursor;
    if (arArray->base.size == 0)
        cursor = 0;
    else
        cursor = (OwnedObject**)arArray->allocator.data;
    OwnedObject** end;
    if (arArray->base.size == 0)
        end = 0;
    else
        end = (OwnedObject**)arArray->allocator.data + arArray->base.size;
    for (; cursor != end; ++cursor) {
        OwnedObject* object = *cursor;
        if (object != 0) {
            BSScript_UnlinkedTypes_PropertyGroupInfo_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
        }
    }
    if (arArray->allocator.data != 0) {
        if (abFreeMemory)
            BSScrapArrayAllocator_Deallocate(arArray);
        arArray->base.size = 0;
    }
}
}   // namespace ns_ClearArray_PropertyGroupInfo

// @f4 0x142790130  bscore/bstarrayalg.h:137
namespace ns_ClearArray_BSScript_UnlinkedTypes_StructOrderInfo_BSScrapArrayAllocator {
struct OwnedObject;

struct ObjectList {
    void* pScrapHeap;
    BSTArrayHeapAllocator allocator;   // 0x08
    BSTArrayBase base;                 // 0x18
};

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSScript_UnlinkedTypes_StructOrderInfo_dtor(OwnedObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, OwnedObject* object, int mode);
void BSScrapArrayAllocator_Deallocate(void* array);

void ClearArray_BSScript_UnlinkedTypes_StructOrderInfo_BSScrapArrayAllocator(ObjectList* arArray, bool abFreeMemory)
{
    OwnedObject** cursor;
    if (arArray->base.size == 0)
        cursor = 0;
    else
        cursor = (OwnedObject**)arArray->allocator.data;
    OwnedObject** end;
    if (arArray->base.size == 0)
        end = 0;
    else
        end = (OwnedObject**)arArray->allocator.data + arArray->base.size;
    for (; cursor != end; ++cursor) {
        OwnedObject* object = *cursor;
        if (object != 0) {
            BSScript_UnlinkedTypes_StructOrderInfo_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
        }
    }
    if (arArray->allocator.data != 0) {
        if (abFreeMemory)
            BSScrapArrayAllocator_Deallocate(arArray);
        arArray->base.size = 0;
    }
}
}   // namespace ns_ClearArray_BSScript_UnlinkedTypes_StructOrderInfo_BSScrapArrayAllocator

// @f4 0x142790380  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_UnlinkedTypes_PropertyGroupInfo {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}


// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

extern char MemoryManager_Instance_cbuffer[];          // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager uiinitFence


// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* pBlock, bool alignedBlock);
    ScrapHeap* GetThreadScrapHeap();

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};


namespace BSContainer {
    // Deletes each element it visits.  src: PC_PDB_2019 (class name)
    template <class T>
    struct ArrayElementDeleter {
        ForEachResult operator()(T*& arpElement)
        {
            delete arpElement;
            return Continue;
        }
    };
}

namespace BSScript {
    namespace UnlinkedTypes {
        // src: PC_PDB_2019 (class name and destructor)
        struct PropertyGroupInfo {
            ~PropertyGroupInfo();

            static void operator delete(void* pvMem) { MemoryManager::GetSingleton().Deallocate(pvMem, false); }
        };
    }
}

// src: PC_PDB_2019 0x142790380
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BSScript::UnlinkedTypes::PropertyGroupInfo*, BSScrapArrayAllocator>::ForEach(BSContainer::ArrayElementDeleter<BSScript::UnlinkedTypes::PropertyGroupInfo>&);
}   // namespace ns_BSTArray_ForEach_UnlinkedTypes_PropertyGroupInfo

// @f4 0x142790410  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_StructOrderInfo {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// A BSTArray block taken from a scrap heap.  src: modding community (Buffout 4 PDB)
class ScrapHeap;
// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

namespace BSScript {
namespace UnlinkedTypes {
// The member order of a script struct being loaded.  src: modding community (Buffout 4 PDB)
struct StructOrderInfo {
    ~StructOrderInfo() { BSScript_UnlinkedTypes_StructOrderInfo_dtor(); }

    // BSScript::UnlinkedTypes::StructOrderInfo::~StructOrderInfo  // src: modding community (Buffout 4 PDB)
    void BSScript_UnlinkedTypes_StructOrderInfo_dtor();

    static void operator delete(void* memory) { GetMemoryManager().Deallocate(memory, false); }

    void* data;
};
}
}

// Deletes every item of the array.
template <>
template <>
BSContainer::ForEachResult BSTArray<BSScript::UnlinkedTypes::StructOrderInfo*, BSScrapArrayAllocator>::ForEach<BSContainer::ArrayElementDeleter<BSScript::UnlinkedTypes::StructOrderInfo> >(
    BSContainer::ArrayElementDeleter<BSScript::UnlinkedTypes::StructOrderInfo>& functor)
{
    for (BSScript::UnlinkedTypes::StructOrderInfo*& item : *this) {
        if (functor(item) == BSContainer::kStop) {
            return BSContainer::kStop;
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTArray_ForEach_StructOrderInfo

// @f4 0x142790500  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSScriptUnlinkedTypes {
// Allocator-shaped member: the engine heap manager followed by its block.
struct Allocator {
    void* pThreadScrapHeap;   // +0
    void* pTable;   // +8
};

// One 0x10-byte slot: a key pair and an owned pointer that the callback releases.
struct BSTScatterTableEntry_unsigned_int_unsigned_int {
    uint32_t Key;
    uint32_t Value;
    void* pNext;
};

struct BSTScatterTableBase {
    uint32_t unknown00;
    uint32_t uiSize;      // +0x04
    uint32_t uiFree;  // +0x08
    uint32_t uiLastFree;  // +0x0c
    void* pTerminator;     // +0x10
    Allocator allocator; // heap +0x18, data +0x20
};

typedef void (*ItemCallback)(BSTScatterTableEntry_unsigned_int_unsigned_int* item, uint32_t* field);

void ScrapHeap_Deallocate(void* heap, void* block);

void BSTScatterTableBase_KillTable_BSScriptUnlinkedTypes(BSTScatterTableBase* self, ItemCallback aFunctor, bool abFreeMemory)
{
    BSTScatterTableEntry_unsigned_int_unsigned_int* pentry = (BSTScatterTableEntry_unsigned_int_unsigned_int*)self->allocator.pTable;
    if (pentry != 0) {
        uint32_t uisize = self->uiSize;
        while (uisize) {
            --uisize;
            if (pentry->pNext != 0) {
                aFunctor(pentry, &pentry->Value);
                pentry->pNext = 0;
            }
            ++pentry;
        }
        if (abFreeMemory) {
            ScrapHeap_Deallocate(self->allocator.pThreadScrapHeap, self->allocator.pTable);
            self->uiSize = 0;
            self->allocator.pTable = 0;
        }
    } else {
        self->uiSize = 0;
    }
    self->uiFree = self->uiSize;
    self->uiLastFree = self->uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSScriptUnlinkedTypes

// @f4 0x1427905a0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_uchar_BSTScatterTableScrapAllocator {
struct BSTScatterTableEntry_BSFixedString_unsigned_char {
    void* Key;
    uint64_t value;
    void* pNext;
};

struct BSTScatterTableBase {
    uint32_t field_00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pTerminator;
    void* pThreadScrapHeap;
    BSTScatterTableEntry_BSFixedString_unsigned_char* pTable;
};

typedef void (*Callback)(BSTScatterTableEntry_BSFixedString_unsigned_char* entry, uint64_t* value);

extern void ScrapHeap_Deallocate(void* allocator, void* memory);
extern void BSFixedString_dtor(BSTScatterTableEntry_BSFixedString_unsigned_char* entry);

// Runs a callback on each live entry, releases it and optionally frees the entry storage.
void BSTScatterTableBase_KillTable_uchar_BSTScatterTableScrapAllocator(BSTScatterTableBase* table, Callback aFunctor, bool abFreeMemory)
{
    BSTScatterTableEntry_BSFixedString_unsigned_char* pentry = table->pTable;
    if (pentry) {
        uint32_t uisize = table->uiSize;
        if (uisize != 0) {
            do {
                --uisize;
                if (pentry->pNext) {
                    aFunctor(pentry, &pentry->value);
                    pentry->pNext = 0;
                    BSFixedString_dtor(pentry);
                }
                ++pentry;
            } while (uisize != 0);
        }
        if (abFreeMemory) {
            ScrapHeap_Deallocate(table->pThreadScrapHeap, table->pTable);
            table->uiSize = 0;
            table->pTable = 0;
        }
    } else {
        table->uiSize = 0;
    }
    table->uiFree = table->uiSize;
    table->uiLastFree = table->uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_uchar_BSTScatterTableScrapAllocator

// @f4 0x142790640  bscore/BSTScatterTable.h:962
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTScatterTableBase_KillTable_lambda_aa2e6866 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PDB 1.10.155 0x142790640 (function name, parameters and locals)
// src: PDB 1.10.155 (class, struct, member, enumeration, enumerator and layout of the stand-in types; untouched
// ranges are gaps named by their offset)

namespace BSStringPool
{
    class Entry;
}

// src: PC_PDB_2019 0x141b41e60; src: PDB 1.10.155 (its member). The kit's BSFixedString.h is flag-only and
// declares no destructor, so this private stand-in carries the PDB's members.
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* apString);
    BSFixedString(const BSFixedString& arString);
    ~BSFixedString();

    BSFixedString& operator=(const BSFixedString& arString);
    const char* QString() const;

    BSStringPool::Entry* pData;
};


// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult: the enumerators)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const;
};

// src: PDB 1.10.155 (struct templates: the entry storage with QKey and QValue, the entry with its link and
// destructor, the scrap allocator and the traits; the typedef names are ours)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the protected storage base, pNext and the destructor)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    ~BSTScatterTableEntry() { pNext = 0; }

    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (class template BSTScatterTableScrapAllocator: Deallocate and pThreadScrapHeap)
template <class TEntry>
class BSTScatterTableScrapAllocator
{
public:
    void Deallocate(TEntry* apBlock) const { pThreadScrapHeap->Deallocate(apBlock); }

    ScrapHeap* pThreadScrapHeap;
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases and the members)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    typename TTraits::EntryType* pTerminator;
};

class lambda_aa2e68666048b4a19d900243b117fde3;

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the destructor, the table, ClearEachImpl
// and KillTable)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

public:
    // The KillTable instance over <lambda_aa2e68666048b4a19d900243b117fde3> that is this unit's target, written
    // as BSTScatterTableBase_KillTable_lambda_aa2e6866 below; it reads this table's protected kernel members and private table.
    friend void BSTScatterTableBase_KillTable_lambda_aa2e6866(BSTScatterTableBase& arTable, lambda_aa2e68666048b4a19d900243b117fde3& aFunctor, bool abFreeMemory);

protected:
    ~BSTScatterTableBase();

    template <class TFunctor>
    void ClearEachImpl(const TFunctor& aFunctor, bool abFreeMemory)
    {
        KillTable(const_cast<TFunctor&>(aFunctor), abFreeMemory);
    }

private:
    template <class TFunctor>
    void KillTable(TFunctor& aFunctor, bool abFreeMemory)
    {
        EntryType* pEntry = pTable;
        if (pEntry)
        {
            unsigned int uiCount = this->uiSize;
            while (uiCount--)
            {
                if (pEntry->pNext)
                {
                    aFunctor(pEntry->QKey(), pEntry->QValue());
                    pEntry->~EntryType();
                }
                ++pEntry;
            }
            if (abFreeMemory)
            {
                this->Deallocate(pTable);
                this->uiSize = 0;
                pTable = 0;
            }
        }
        else
        {
            this->uiSize = 0;
        }
        this->uiFree = this->uiSize;
        this->uiLastFree = this->uiSize;
    }

    EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable over its traits)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy,
          template <class> class TAllocator, unsigned int uiMinSize>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage,
                                       THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, uiMinSize> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScrapScatterTable: the base)
template <class TLookup, class TStored>
struct BSTDefaultScrapScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy,
                                      BSTScatterTableScrapAllocator, 8>
{
};

// src: PDB 1.10.155 (class template BSTHashMapTraits; the typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases and ClearEach)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::TableType TableType;

    template <class TFunctor>
    void ClearEach(const TFunctor& aFunctor, bool abFreeMemory)
    {
        this->ClearEachImpl(aFunctor, abFreeMemory);
    }
};

// src: PDB 1.10.155 (class template BSTScrapHashMap over its base, the size, 0x30); the allocation carries its
// heap pointer in the eight bytes before the object, as the game's copies show
template <class TLookup, class TStored>
class BSTScrapHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, BSTDefaultScrapScatterTable<TLookup, TStored> > >
{
public:
    // src: PDB 1.10.155 0x14272b000 (the same body on BSScript::UnlinkedTypes::Function's operator delete)
    static void operator delete(void* apMem)
    {
        if (apMem)
        {
            void* pBlock = static_cast<char*>(apMem) - sizeof(void*);
            static_cast<ScrapHeap*>(*static_cast<void**>(pBlock))->Deallocate(pBlock);
        }
    }
};

namespace BSScript
{
    // src: PDB 1.10.155 (class IFunction: the nested enumeration and its enumerators)
    class IFunction
    {
    public:
        enum FunctionType
        {
            FT_NORMAL = 0,
            FT_PROPERTY_GETTER = 1,
            FT_PROPERTY_SETTER = 2,
            FT_COUNT = 3
        };
    };

    namespace ByteCode
    {
        class Argument;

        // src: PDB 1.10.155 (class PackedInstructionStream: the nested types this text names; the nested
        // namespace scope only names them, the decorated names are the same)
        namespace PackedInstructionStream
        {
            struct InstructionInfo;
        }
    }

    namespace UnlinkedTypes
    {
        // src: PDB 1.10.155 (class InstructionStream: members; the size, 0x48)
        class InstructionStream
        {
        public:
            struct ArgumentSeqElem;

            void AddArgument(const ByteCode::Argument& arArgument);

            ScrapHeap* pScrapHeap;                                                                  // 00
            unsigned int uiNumInstructions;                                                         // 08
            unsigned int uiNumArguments;                                                            // 0c
            unsigned int uiLocalVarBitCount;                                                        // 10
            unsigned int uiMemberVarBitCount;                                                       // 14
            MemoryManager::AutoScrapBuffer ScrapBuffer;                                             // 18
            ByteCode::PackedInstructionStream::InstructionInfo* pBaseIntruction;                    // 20
            ByteCode::PackedInstructionStream::InstructionInfo* pCurrentInstruction;                // 28
            ArgumentSeqElem* pHead;                                                                 // 30
            ArgumentSeqElem* pCurrent;                                                              // 38
            ArgumentSeqElem** ppTail;                                                               // 40
        };

        // src: PC_PDB_2019 0x1427089f0 (the destructor); src: PDB 1.10.155 0x14272b000 (operator delete)
        // (class Function: members at their offsets; the size, 0xe8)
        class Function
        {
        public:
            ~Function();

            static void operator delete(void* apMem)
            {
                if (apMem)
                {
                    void* pBlock = static_cast<char*>(apMem) - sizeof(void*);
                    static_cast<ScrapHeap*>(*static_cast<void**>(pBlock))->Deallocate(pBlock);
                }
            }

            BSFixedString sReturnType;                  // 00
            BSFixedString sDocString;                   // 08
            bool bNative;                               // 10
            bool bStatic;                               // 11
            IFunction::FunctionType eFunctionType;      // 14
            unsigned int uiUserFlags;                   // 18
            BSTArray<BSFixedString, BSScrapArrayAllocator> ArgumentNamesA; // 20
            BSTArray<BSFixedString, BSScrapArrayAllocator> ArgumentTypesA; // 40
            BSTArray<BSFixedString, BSScrapArrayAllocator> LocalNamesA;    // 60
            BSTArray<BSFixedString, BSScrapArrayAllocator> LocalTypesA;    // 80
            InstructionStream FunctionCode;             // a0
        };
    }
}

// src: PDB 1.10.155 (class template BSContainer::HashMapDeleter: operator() with its parameters apItem)
namespace BSContainer
{
    // src: PDB 1.10.155 (class template HashMapDeleter)
    template <class TLookup, class TStored>
    class HashMapDeleter
    {
    public:
        // src: PDB 1.10.155 0x14272b180
        BSContainer::ForEachResult operator()(const TLookup&, TStored apItem)
        {
            delete apItem;
            return BSContainer::Continue;
        }
    };
}

class lambda_aa2e68666048b4a19d900243b117fde3;

typedef BSTScatterTableTraits<BSFixedString,
                              BSTScrapHashMap<BSFixedString, BSScript::UnlinkedTypes::Function*>*,
                              BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableScrapAllocator<
                                  BSTScatterTableEntry<BSFixedString,
                                                       BSTScrapHashMap<BSFixedString, BSScript::UnlinkedTypes::Function*>*,
                                                       BSTScatterTableDefaultKVStorage> >,
                              8> OuterTraits;

// The lambda of this function, written out as the closure the compiler generates (its captures and its call
// operator), because the checker binds only placeholders. It is the captureless lambda of
// Object::ClearClassInfo: it clears the state map it is handed and deletes the map.
// src: PDB 1.10.155 (class lambda_aa2e68666048b4a19d900243b117fde3: size 0x1, no captures)
class lambda_aa2e68666048b4a19d900243b117fde3
{
public:
    // src: PDB 1.10.155 0x14278fec0
    __forceinline BSContainer::ForEachResult operator()(const BSFixedString&,
                                          BSTScrapHashMap<BSFixedString, BSScript::UnlinkedTypes::Function*>* apState) const
    {
        if (apState)
        {
            apState->ClearEach(BSContainer::HashMapDeleter<BSFixedString, BSScript::UnlinkedTypes::Function*>(), true);
            delete apState;
        }
        return BSContainer::Continue;
    }
};

// src: PDB 1.10.155 0x142790640 (BSTScatterTableBase<...>::KillTable<<lambda_aa2e68666048b4a19d900243b117fde3> >:
// the instance this unit defines, written as BSTScatterTableBase_KillTable_lambda_aa2e6866 because its map name carries the raw lambda type)
void BSTScatterTableBase_KillTable_lambda_aa2e6866(BSTScatterTableBase<OuterTraits>& arTable, lambda_aa2e68666048b4a19d900243b117fde3& aFunctor, bool abFreeMemory)
{
    typedef BSTScatterTableBase<OuterTraits>::EntryType EntryType;

    EntryType* pentry = arTable.pTable;
    if (pentry)
    {
        unsigned int uisize = arTable.uiSize;
        while (uisize--)
        {
            if (pentry->pNext)
            {
                aFunctor(pentry->QKey(), pentry->QValue());
                pentry->~EntryType();
            }
            ++pentry;
        }
        if (abFreeMemory)
        {
            arTable.Deallocate(arTable.pTable);
            arTable.uiSize = 0;
            arTable.pTable = 0;
        }
    }
    else
    {
        arTable.uiSize = 0;
    }
    arTable.uiFree = arTable.uiSize;
    arTable.uiLastFree = arTable.uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_lambda_aa2e6866
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1427907a0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSScript_UnlinkedTypes_ObjStruct_BSContainer {
// Clears a table of owned entries: destroys each live entry's object and key,
// then frees the entry block when asked to.
// src: reasoned name (table clear)

struct OwnedObject;
struct RefSlot;

void BSTScatterTableBase_dtor_BSFixedString_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator(void*);
void BSTScatterTableBase_dtor_ByteCode(void*);
void BSTScatterTableBase_dtor_ObjVariable(void*);
void MemoryManager_Deallocate(void*, OwnedObject*, int);
void MemoryManager_UpdateInitState(void*, int*);
void ScrapHeap_Deallocate(void*, void*);
void BSFixedString_dtor(RefSlot*);

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct EntryObject {
    uint64_t unk00;
    uint8_t unk08[0x30];  // 0x08
    uint8_t unk38[0x30];  // 0x38
    uint8_t unk68[0x20];  // 0x68
};

struct BSTScatterTableEntry {
    RefSlot* Key;                 // 0x00
    EntryObject* Value;  // 0x08
    int64_t pNext;                // 0x10
};

struct BSTScatterTableBase {
    uint32_t unk00;                // 0x00
    uint32_t uiSize;                // 0x04
    uint32_t uiFree;                // 0x08
    uint32_t uiLastFree;                // 0x0c
    uint32_t unk10;                // 0x10
    uint32_t unk14;                // 0x14
    void* pThreadScrapHeap;               // 0x18
    BSTScatterTableEntry* pTable;      // 0x20
};

int BSTScatterTableBase_KillTable_BSScript_UnlinkedTypes_ObjStruct_BSContainer(BSTScatterTableBase* table, void* aFunctor, bool abFreeMemory)
{
    BSTScatterTableEntry* pentry = table->pTable;
    if (pentry != 0) {
        uint32_t uisize = table->uiSize;
        if (uisize != 0) {
            do {
                --uisize;
                if (pentry->pNext != 0) {
                    EntryObject* object = pentry->Value;
                    if (object != 0) {
                        BSTScatterTableBase_dtor_BSFixedString_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator(object->unk68);
                        BSTScatterTableBase_dtor_ByteCode(object->unk38);
                        BSTScatterTableBase_dtor_ObjVariable(object->unk08);
                        if (MemoryManager_Instance_uiinitFence != 2) {
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        }
                        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, (OwnedObject*)object, 0);
                    }
                    pentry->pNext = 0;
                    BSFixedString_dtor((RefSlot*)pentry);
                }
                ++pentry;
            } while (uisize != 0);
        }
        if (abFreeMemory) {
            ScrapHeap_Deallocate(table->pThreadScrapHeap, table->pTable);
            table->uiSize = 0;
            table->pTable = 0;
        }
    } else {
        table->uiSize = 0;
    }
    table->uiFree = table->uiSize;
    table->uiLastFree = table->uiSize;
    return table->uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSScript_UnlinkedTypes_ObjStruct_BSContainer

// @f4 0x142790890  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSScript_UnlinkedTypes_Property_BSContainer {
void BSScript_UnlinkedTypes_Property_Clear(void* obj);
void BSFixedString_dtor(void* obj);
void ScrapHeap_Deallocate(void* allocator, void* block);

struct SubFirst { uint64_t sType; uint64_t pGetFunction; uint64_t pSetFunction; };
struct SubSecond { uint64_t pData; };
struct SubThird { uint64_t pData; };
struct BSScript_UnlinkedTypes_Property { uint64_t m_slot0; SubFirst m_first; SubSecond sAutoVar; SubThird sDocString; };
struct WorkBlock { void* m_block; BSScript_UnlinkedTypes_Property m_node; };
struct BSTScatterTableEntry { uint64_t Key; BSScript_UnlinkedTypes_Property* Value; uint64_t pNext; };
struct BSTScatterTableBase {
    uint32_t m_slot0;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint64_t pTerminator;
    void* pThreadScrapHeap;
    BSTScatterTableEntry* pTable;
};

void BSTScatterTableBase_KillTable_BSScript_UnlinkedTypes_Property_BSContainer(BSTScatterTableBase* self, void* aFunctor, bool abFreeMemory)
{
    BSTScatterTableEntry* pentry = self->pTable;
    if (pentry != nullptr) {
        uint32_t uisize = self->uiSize;
        while (uisize != 0) {
            --uisize;
            if (pentry->pNext != 0) {
                BSScript_UnlinkedTypes_Property* node = pentry->Value;
                if (node != nullptr) {
                    BSScript_UnlinkedTypes_Property_Clear(node);
                    BSFixedString_dtor(&node->sDocString);
                    BSFixedString_dtor(&node->sAutoVar);
                    BSFixedString_dtor(&node->m_first);
                    WorkBlock* blk = reinterpret_cast<WorkBlock*>(reinterpret_cast<char*>(node) - sizeof(void*));
                    ScrapHeap_Deallocate(blk->m_block, blk);
                }
                pentry->pNext = 0;
                BSFixedString_dtor(pentry);
            }
            pentry = reinterpret_cast<BSTScatterTableEntry*>(reinterpret_cast<char*>(pentry) + sizeof(BSTScatterTableEntry));
        }
        if (abFreeMemory) {
            ScrapHeap_Deallocate(self->pThreadScrapHeap, self->pTable);
            self->uiSize = 0;
            self->pTable = nullptr;
        }
    } else {
        self->uiSize = 0;
    }
    uint32_t v = self->uiSize;
    self->uiFree = v;
    self->uiLastFree = v;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSScript_UnlinkedTypes_Property_BSContainer

// @f4 0x142790960  bsscript/BSScriptErrorLogger.h:249
namespace ns_BSScript_ErrorLogger_PostError_char_50_BSScriptUnlinkedTypes {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
void BSFixedString_ctor(void*);
void BSFixedString_dtor(void*);
void BSScript_ICachedErrorMessage_ctor(void*, void*, void*, int);
void BSScript_ICachedErrorMessage_dtor(void*);
void BSScript_ErrorLogger_PostCachedError_char(void*, void*, void*, int);

void BSScript_ErrorLogger_PostError_char_50_BSScriptUnlinkedTypes(void* apArg1, void* aFunctorOrString, void* apFilename, int aSeverity)
{
    StackObj20 tmp;
    unsigned char tmp2[16];
    BSScript_ICachedErrorMessage_ctor(&tmp, aFunctorOrString, apFilename, aSeverity);
    tmp.m8 = aFunctorOrString;
    tmp.m0 = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    BSFixedString_ctor(tmp2);
    BSScript_ErrorLogger_PostCachedError_char(apArg1, &tmp, apFilename, aSeverity);
    BSFixedString_dtor(tmp2);
    BSScript_ICachedErrorMessage_dtor(&tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_50_BSScriptUnlinkedTypes

// @f4 0x1427909f0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_101df2fa {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_101df2fa_vftable;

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

void BSScript_ErrorLogger_PostError_lambda_101df2fa(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_101df2fa_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_101df2fa

// @f4 0x142790a70  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_2941130b {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_2941130b_vftable;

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

void BSScript_ErrorLogger_PostError_lambda_2941130b(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_2941130b_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_2941130b

// @f4 0x142790af0  bsscript/BSScriptErrorLogger.h:249
namespace ns_BSScript_ErrorLogger_PostError_lambda_3215cdc4 {
struct CachedScriptErrorStorage
{
    const void* vtable;
    void* capture;
    void* cachedText;
};

extern const void* BSScript_Internal_CachedErrorMessageImpl_lambda_3215cdc4_vftable[];
extern void BSScript_ICachedErrorMessage_ctor(CachedScriptErrorStorage* message);
extern void BSScript_ICachedErrorMessage_dtor(CachedScriptErrorStorage* message);
extern void BSFixedString_ctor(void* text);
extern void BSFixedString_dtor(void* text);
extern void BSScript_ErrorLogger_PostCachedError_char(void* receiver, CachedScriptErrorStorage* message,
                         void* context, unsigned int severity);

// src: RTTI BSScript::Internal::CachedErrorMessageImpl; reasoned reporting name.
void ReportCachedScriptError(void* receiver, void* aFunctorOrString, void* apFilename,
                             unsigned int aSeverity)
{
    CachedScriptErrorStorage message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = BSScript_Internal_CachedErrorMessageImpl_lambda_3215cdc4_vftable;
    message.capture = aFunctorOrString;
    BSFixedString_ctor(&message.cachedText);
    BSScript_ErrorLogger_PostCachedError_char(receiver, &message, apFilename, aSeverity);
    BSFixedString_dtor(&message.cachedText);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_3215cdc4

// @f4 0x142790c10  bsscript/BSScriptErrorLogger.h:249
namespace ns_BSScript_ErrorLogger_PostError_lambda_3f09d96f {
extern "C" {
    extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_3f09d96f_vftable[];
    void BSScript_ICachedErrorMessage_ctor(void* p);
    void BSFixedString_ctor(void* dst);
    void BSScript_ErrorLogger_PostCachedError_char(void* self, void* pkt, void* r8, uint32_t r9);
    void BSFixedString_dtor(void* s);
    void BSScript_ICachedErrorMessage_dtor(void* p);
}

struct Str {
    void* pData;
    void Init() { BSFixedString_ctor(this); }
    ~Str() { BSFixedString_dtor(this); }
};

struct BaseMsg {
    const void* vtbl;
    BaseMsg() { BSScript_ICachedErrorMessage_ctor(this); }
    ~BaseMsg() { BSScript_ICachedErrorMessage_dtor(this); }
};

struct Packet {
    BaseMsg base;
    void* arg;
    Str name;
    Packet(void* b) {
        base.vtbl = BSScript_Internal_CachedErrorMessageImpl_lambda_3f09d96f_vftable;
        arg = b;
        name.Init();
    }
};


// src: reasoned name
void SendMsg(void* self, void* payload, void* r8, uint32_t r9);


// Constructs a message packet with base vtable, payload, and string token, then dispatches it.
void SendMsg(void* self, void* aFunctorOrString, void* apFilename, uint32_t aSeverity)
{
    Packet pkt(aFunctorOrString);
    BSScript_ErrorLogger_PostCachedError_char(self, &pkt, apFilename, aSeverity);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_3f09d96f

// @f4 0x142790ca0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_642ffada {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_642ffada_vftable;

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

void BSScript_ErrorLogger_PostError_lambda_642ffada(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_642ffada_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_642ffada

// @f4 0x142790d20  bsscript/BSScriptErrorLogger.h:249
namespace ns_BSScript_ErrorLogger_PostError_lambda_9fbbb53d {
extern "C" {
    extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_9fbbb53d_vftable[];
    void BSScript_ICachedErrorMessage_ctor(void* p);
    void BSFixedString_ctor(void* dst);
    void BSScript_ErrorLogger_PostCachedError_char(void* self, void* pkt, void* r8, uint32_t r9);
    void BSFixedString_dtor(void* s);
    void BSScript_ICachedErrorMessage_dtor(void* p);
}

struct Str {
    void* pData;
    void Init() { BSFixedString_ctor(this); }
    ~Str() { BSFixedString_dtor(this); }
};

struct BaseMsg {
    const void* vtbl;
    BaseMsg() { BSScript_ICachedErrorMessage_ctor(this); }
    ~BaseMsg() { BSScript_ICachedErrorMessage_dtor(this); }
};

struct Packet {
    BaseMsg base;
    void* arg;
    Str name;
    Packet(void* b) {
        base.vtbl = BSScript_Internal_CachedErrorMessageImpl_lambda_9fbbb53d_vftable;
        arg = b;
        name.Init();
    }
};


// src: reasoned name
void SendMsg(void* self, void* payload, void* r8, uint32_t r9);


// Constructs a message packet with base vtable, payload, and string token, then dispatches it.
void SendMsg(void* self, void* aFunctorOrString, void* apFilename, uint32_t aSeverity)
{
    Packet pkt(aFunctorOrString);
    BSScript_ErrorLogger_PostCachedError_char(self, &pkt, apFilename, aSeverity);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_9fbbb53d

// @f4 0x142790db0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_a2cee023 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_a2cee023_vftable;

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

void BSScript_ErrorLogger_PostError_lambda_a2cee023(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_a2cee023_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_a2cee023

// @f4 0x142790e30  bsscript/BSScriptErrorLogger.h:249
namespace ns_BSScript_ErrorLogger_PostError_lambda_f2b91fcc {
extern "C" {
    extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_f2b91fcc_vftable[];
    void BSScript_ICachedErrorMessage_ctor(void* p);
    void BSFixedString_ctor(void* dst);
    void BSScript_ErrorLogger_PostCachedError_char(void* self, void* pkt, void* r8, uint32_t r9);
    void BSFixedString_dtor(void* s);
    void BSScript_ICachedErrorMessage_dtor(void* p);
}

struct Str {
    void* pData;
    void Init() { BSFixedString_ctor(this); }
    ~Str() { BSFixedString_dtor(this); }
};

struct BaseMsg {
    const void* vtbl;
    BaseMsg() { BSScript_ICachedErrorMessage_ctor(this); }
    ~BaseMsg() { BSScript_ICachedErrorMessage_dtor(this); }
};

struct Packet {
    BaseMsg base;
    void* arg;
    Str name;
    Packet(void* b) {
        base.vtbl = BSScript_Internal_CachedErrorMessageImpl_lambda_f2b91fcc_vftable;
        arg = b;
        name.Init();
    }
};


// src: reasoned name
void SendMsg(void* self, void* payload, void* r8, uint32_t r9);


// Constructs a message packet with base vtable, payload, and string token, then dispatches it.
void SendMsg(void* self, void* aFunctorOrString, void* apFilename, uint32_t aSeverity)
{
    Packet pkt(aFunctorOrString);
    BSScript_ErrorLogger_PostCachedError_char(self, &pkt, apFilename, aSeverity);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_f2b91fcc

// @f4 0x142790ec0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor {
struct BSTScatterTableEntry_unsigned_int_unsigned_int
{
    uint32_t Key;
    uint32_t Value;
    BSTScatterTableEntry_unsigned_int_unsigned_int* pNext;
};

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_unsigned_int_unsigned_int* pTerminator;
};

extern BSTScatterTableEntry_unsigned_int_unsigned_int* BSTScatterTableKernel_GetNewEntry_uint_BSTScatterTableScrapAllocator(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_unsigned_int* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(BSTScatterTableEntry_unsigned_int_unsigned_int* entry, BSTScatterTableEntry_unsigned_int_unsigned_int* next, const uint32_t* key, const uint32_t* value)
{
    entry->Key = *key;
    entry->Value = *value;
    entry->pNext = next;
}

inline BSTScatterTableEntry_unsigned_int_unsigned_int* Find(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_unsigned_int* start, const uint32_t* key)
{
    BSTScatterTableEntry_unsigned_int_unsigned_int* entry = start;
    do {
        if (entry->Key == *key) {
            return entry;
        }
        entry = entry->pNext;
    } while (entry != table->pTerminator);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_unsigned_int* entries, uint32_t auiHashValue, const uint32_t* aKey, const uint32_t* aValue)
{
    bool inserted = false;
    if (entries) {
        BSTScatterTableEntry_unsigned_int_unsigned_int* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->pNext) {
            Fill(phead, table->pTerminator, aKey, aValue);
            --table->uiFree;
            inserted = true;
        } else {
            BSTScatterTableEntry_unsigned_int_unsigned_int* found = Find(table, phead, aKey);
            if (found) {
                found->Value = *aValue;
                inserted = true;
            } else {
                BSTScatterTableEntry_unsigned_int_unsigned_int* pentry = BSTScatterTableKernel_GetNewEntry_uint_BSTScatterTableScrapAllocator(table, entries);
                if (pentry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, phead->Key, 0);
                    BSTScatterTableEntry_unsigned_int_unsigned_int* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
                    if (phead == pcoll) {
                        Fill(pentry, phead->pNext, aKey, aValue);
                        phead->pNext = pentry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                        pcoll->pNext = pentry;
                        Fill(phead, table->pTerminator, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor

// @f4 0x142791030  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSTScatterTableScrapAllocator_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct BSTScatterTableBase {
    char field_00[0x20];
    void* pTable;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(BSTScatterTableBase* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_uint_BSTScatterTableScrapAllocator(BSTScatterTableBase* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_uint_BSTScatterTableScrapAllocator_BSTScatterTableKernel(BSTScatterTableBase* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(object, object->pTable, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_uint_BSTScatterTableScrapAllocator(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSTScatterTableScrapAllocator_BSTScatterTableKernel

// @f4 0x142791140  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSScript_ByteCode_Argument_BSTArrayHeapAllocator_ctor {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_BSScript_ByteCode_Argument_BSTArrayHeapAllocator_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_BSScript_ByteCode_Argument_BSTArrayHeapAllocator_ctor

// @f4 0x1427911c0  bscore/bstscraphashmap.h:61
namespace ns_BSTDefaultScrapScatterTable_unsigned_int_unsigned_int_ctor {
extern const char BSTScatterTableKernel_deadbeef_uint_BSTScatterTableScrapAllocator[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t pThreadScrapHeap;
    uint64_t pTable;
};

struct BSTDefaultScrapScatterTable_unsigned_int_unsigned_int {
    int field_00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    const void* pTerminator;
    Handle handle;
};

BSTDefaultScrapScatterTable_unsigned_int_unsigned_int* BSTDefaultScrapScatterTable_unsigned_int_unsigned_int_ctor(BSTDefaultScrapScatterTable_unsigned_int_unsigned_int* entry)
{
    entry->pTerminator = BSTScatterTableKernel_deadbeef_uint_BSTScatterTableScrapAllocator;
    entry->uiSize = 0;
    entry->uiFree = 0;
    entry->uiLastFree = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTDefaultScrapScatterTable_unsigned_int_unsigned_int_ctor

// @f4 0x142791220  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_uint_BSTDefaultScrapScatterTable {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_uint_BSTScatterTableScrapAllocator;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTHashMapBase_ctor_uint_BSTDefaultScrapScatterTable(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_uint_BSTScatterTableScrapAllocator;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTHashMapBase_ctor_uint_BSTDefaultScrapScatterTable

// @f4 0x142791280  bscore/BSTScatterTable.h:1004
namespace ns_BSTScatterTableBase_ctor_uint_BSTScatterTableScrapAllocator {
extern const char BSTScatterTableKernel_deadbeef_uint_BSTScatterTableScrapAllocator[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t pThreadScrapHeap;
    uint64_t pTable;
};

struct BSTScatterTableBase {
    int field_00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    const void* pTerminator;
    Handle handle;
};

BSTScatterTableBase* BSTScatterTableBase_ctor_uint_BSTScatterTableScrapAllocator(BSTScatterTableBase* entry)
{
    entry->pTerminator = BSTScatterTableKernel_deadbeef_uint_BSTScatterTableScrapAllocator;
    entry->uiSize = 0;
    entry->uiFree = 0;
    entry->uiLastFree = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTScatterTableBase_ctor_uint_BSTScatterTableScrapAllocator

// @f4 0x142791300  bscore/bstscraphashmap.h:32
namespace ns_BSTScatterTableScrapAllocator_ctor_uint {
// Constructor: makes sure the pooled heap is initialised and keeps the pointer its accessor returns.

struct HeapPool
{
	void MemoryManager_UpdateInitState(int32_t* a_initState);
	void* MemoryManager_GetThreadScrapHeap();
};

extern HeapPool MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

struct BSTScatterTableScrapAllocator
{
	BSTScatterTableScrapAllocator();

	void* pThreadScrapHeap;  // 00
};

// src: reasoned name (constructor storing the heap pointer)
BSTScatterTableScrapAllocator::BSTScatterTableScrapAllocator()
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
	pThreadScrapHeap = MemoryManager_Instance_cbuffer.MemoryManager_GetThreadScrapHeap();
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_uint

// @f4 0x142791340  bscore/bstscraphashmap.h:81
namespace ns_BSTScrapHashMap_unsigned_int_unsigned_int_ctor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern char BSTScatterTableKernel_deadbeef_uint_BSTScatterTableScrapAllocator;  // shared end-of-chain sentinel

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);

struct ScatterTableScrapHeap {
    ScatterTableScrapHeap()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        heap = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    }
    void* heap;
};

struct BSTScrapHashMap_unsigned_int_unsigned_int {
    BSTScrapHashMap_unsigned_int_unsigned_int();

    char pad00[0x0c];
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pTerminator;
    ScatterTableScrapHeap scrapHeap;
    void* pTable;
};

// src: reasoned name (scatter table on the thread scrap heap: empty table, heap fetched from the pool)
BSTScrapHashMap_unsigned_int_unsigned_int::BSTScrapHashMap_unsigned_int_unsigned_int()
    : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(&BSTScatterTableKernel_deadbeef_uint_BSTScatterTableScrapAllocator), pTable(0)
{
}
}   // namespace ns_BSTScrapHashMap_unsigned_int_unsigned_int_ctor

// @f4 0x1427913a0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_101df2fa_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_101df2fa_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_101df2fa_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_101df2fa_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_101df2fa_ctor

// @f4 0x1427913e0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2941130b_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_2941130b_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_2941130b_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_2941130b_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2941130b_ctor

// @f4 0x142791420  bsscript/BSScriptErrorLogger.h:159
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_3215cdc4_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_3215cdc4_ctor(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_3215cdc4_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}

// @f4 0x142791460  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3e02586c_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_3e02586c_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_3e02586c_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_3e02586c_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3e02586c_ctor

// @f4 0x1427914a0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3f09d96f_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_3f09d96f_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_3f09d96f_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_3f09d96f_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3f09d96f_ctor

// @f4 0x1427914e0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_642ffada_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_642ffada_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_642ffada_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_642ffada_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_642ffada_ctor

// @f4 0x142791520  bsscript/BSScriptErrorLogger.h:159
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_9fbbb53d_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_9fbbb53d_ctor(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_9fbbb53d_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}

// @f4 0x142791560  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_a2cee023_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_a2cee023_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_a2cee023_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_a2cee023_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_a2cee023_ctor

// @f4 0x1427915a0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f2b91fcc_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_f2b91fcc_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_f2b91fcc_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_f2b91fcc_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f2b91fcc_ctor

// @f4 0x1427915e0  bsscript/BSScriptUnlinkedTypes.cpp:216
namespace ns_BSScript_UnlinkedTypes_BuildInstructionOffsetMapFunctor_ctor {
// src: PC_PDB_2019 0x1427915e0 (declaration types; members are read and written at byte offsets)

extern uint8_t BSScript_UnlinkedTypes_BuildInstructionOffsetMapFunctor_vftable[];
extern uint8_t BSTScatterTableKernel_deadbeef_uint_BSTScatterTableScrapAllocator[];
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t MemoryManager_Instance_uiinitFence[];
uint8_t* MemoryManager_GetThreadScrapHeap(uint8_t*);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);

uint64_t BSScript_UnlinkedTypes_BuildInstructionOffsetMapFunctor_ctor(uint8_t* self)
{
    uint8_t* threadScrapHeap;
    *(uint64_t*)(self) = (uint64_t)BSScript_UnlinkedTypes_BuildInstructionOffsetMapFunctor_vftable;
    ((uint32_t*)(self + 0x8))[0] = 0;
    *(uint64_t*)(self + 0x1c) = (uint64_t)0;
    *(uint32_t*)(self + 0x24) = 0;
    *(uint64_t*)(self + 0x28) = (uint64_t)BSTScatterTableKernel_deadbeef_uint_BSTScatterTableScrapAllocator;
    if ((*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
    }
    threadScrapHeap = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *(uint64_t*)(self + 0x30) = (uint64_t)threadScrapHeap;
    ((uint64_t*)(self + 0x38))[0] = (uint64_t)0;
    return (uint64_t)self;
}
}   // namespace ns_BSScript_UnlinkedTypes_BuildInstructionOffsetMapFunctor_ctor

// @f4 0x142791670  bsscript/BSScriptUtilities.h:252
namespace ns_BSScript_Internal_NativeFunctionStub_CreationParameters_ctor {
struct CreationParameters;

struct CreationParameters
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    void* kRetType; // +0x18
    unsigned char m20; // +0x20
    uint8_t pad21[0xf];
    unsigned char bStatic; // +0x30
    uint8_t pad31[0x3];
    int uiUserFlags; // +0x34
    void* sDocString; // +0x38
};

extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char BSFixedString_QEmptyString_empty[];
void* BSFixedString_ctor(void*);
void* BSFixedString_ctor_char(void*, void*);
void* BSFixedString_ctor_2(void*, void*);
void* BSScript_Internal_VDescTable_ctor_BSScriptInternalVDescTable(void*);
void* atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

void* BSScript_Internal_NativeFunctionStub_CreationParameters_ctor(CreationParameters* apArg1)
{
    BSFixedString_ctor(apArg1);
    BSFixedString_ctor(&apArg1->m8);
    BSFixedString_ctor(&apArg1->m10);
    apArg1->kRetType = 0;
    (*(int*)&apArg1->kRetType) = 0;
    BSScript_Internal_VDescTable_ctor_BSScriptInternalVDescTable(&apArg1->m20);
    apArg1->bStatic = 0;
    apArg1->uiUserFlags = 0;
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
        BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    BSFixedString_ctor_2(&apArg1->sDocString, BSFixedString_QEmptyString_empty);
    return apArg1;
}
}   // namespace ns_BSScript_Internal_NativeFunctionStub_CreationParameters_ctor

// @f4 0x142791720  bsscript/BSScriptUtilities.h:288
namespace ns_BSScript_Internal_NativeFunctionStub_ctor {
struct NativeFunctionStub;
struct CreationParameters;

struct NativeFunctionStub
{
    void* m0; // +0x0
    int uiRefCount; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    unsigned char m20; // +0x20
    uint8_t pad21[0x7];
    void* kRetType; // +0x28
    unsigned char m30; // +0x30
    uint8_t pad31[0xf];
    unsigned char bStatic; // +0x40
    unsigned char bCallableFromTasklets; // +0x41
    uint8_t pad42[0x2];
    int uiUserFlags; // +0x44
    void* sDocString; // +0x48
};

struct CreationParameters
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    void* kRetType; // +0x18
    unsigned char m20; // +0x20
    uint8_t pad21[0xf];
    unsigned char bStatic; // +0x30
    uint8_t pad31[0x3];
    int uiUserFlags; // +0x34
    void* sDocString; // +0x38
};

extern unsigned char BSScript_Internal_NativeFunctionStub_vftable[];
void BSFixedString_ctor_2(void*, void*);
void BSScript_Internal_VDescTable_ctor_BSScriptInternalVDescTable(void*);
void BSScript_Internal_VDescTable_Adopt(void*, void*);

NativeFunctionStub* BSScript_Internal_NativeFunctionStub_ctor(NativeFunctionStub* apArg1, CreationParameters* akParams)
{
    apArg1->uiRefCount = 0;
    (&apArg1->m0)[0] = BSScript_Internal_NativeFunctionStub_vftable;
    BSFixedString_ctor_2(&apArg1->m10, akParams);
    BSFixedString_ctor_2(&apArg1->m18, &akParams->m8);
    BSFixedString_ctor_2(&apArg1->m20, &akParams->m10);
    apArg1->kRetType = akParams->kRetType;
    BSScript_Internal_VDescTable_ctor_BSScriptInternalVDescTable(&apArg1->m30);
    apArg1->bStatic = akParams->bStatic;
    apArg1->bCallableFromTasklets = 0;
    apArg1->uiUserFlags = akParams->uiUserFlags;
    BSFixedString_ctor_2(&apArg1->sDocString, &akParams->sDocString);
    BSScript_Internal_VDescTable_Adopt(&apArg1->m30, &akParams->m20);
    return apArg1;
}
}   // namespace ns_BSScript_Internal_NativeFunctionStub_ctor

// @f4 0x1427917c0  bsscript/BSScriptUnlinkedTypes.cpp:272
extern uint8_t BSScript_UnlinkedTypes_UnpackInstructionsFunctor_vftable[];
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
uint64_t MemoryManager_GetThreadScrapHeap(uint64_t);

uint64_t *
BSScript_UnlinkedTypes_UnpackInstructionsFunctor_ctor(uint64_t *self,uint64_t arOutputStream,uint64_t aInstructionOffsetMap,uint32_t auiNumInstructions)

{
  uint64_t threadScrapHeap;

  self[1] = arOutputStream;
  self[2] = aInstructionOffsetMap;
  *(uint32_t *)(self + 3) = auiNumInstructions;
  *self = (uint64_t)BSScript_UnlinkedTypes_UnpackInstructionsFunctor_vftable;
  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
  }
  threadScrapHeap = MemoryManager_GetThreadScrapHeap((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)));
  self[4] = threadScrapHeap;
  self[5] = 0;
  self[6] = 0;
  self[7] = 0;
  return self;
}

// @f4 0x142791860
namespace ns_BSScrapArray_BSScript_UnlinkedTypes_FunctionDebugInfo_dtor {
struct BSScrapArray_BSScript_UnlinkedTypes_FunctionDebugInfo_ptr {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_BSScript_UnlinkedTypes_FunctionDebugInfo_dtor();
};

void BSScrapArrayAllocator_Deallocate(BSScrapArray_BSScript_UnlinkedTypes_FunctionDebugInfo_ptr* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void BSScrapArray_BSScript_UnlinkedTypes_FunctionDebugInfo_ptr::BSScrapArray_BSScript_UnlinkedTypes_FunctionDebugInfo_dtor()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BSScript_UnlinkedTypes_FunctionDebugInfo_dtor

// @f4 0x142791890
namespace ns_BSScrapArray_BSScript_UnlinkedTypes_PropertyGroupInfo_dtor {
struct BSScrapArray_BSScript_UnlinkedTypes_PropertyGroupInfo_ptr {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_BSScript_UnlinkedTypes_PropertyGroupInfo_dtor();
};

void BSScrapArrayAllocator_Deallocate(BSScrapArray_BSScript_UnlinkedTypes_PropertyGroupInfo_ptr* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void BSScrapArray_BSScript_UnlinkedTypes_PropertyGroupInfo_ptr::BSScrapArray_BSScript_UnlinkedTypes_PropertyGroupInfo_dtor()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BSScript_UnlinkedTypes_PropertyGroupInfo_dtor

// @f4 0x1427918c0
namespace ns_BSScrapArray_BSScript_UnlinkedTypes_StructOrderInfo_dtor {

void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* allocator);
void BSTArrayBase_dtor(BSTArrayBase* base);

// BSScrapArray of any element type.
struct ScrapArray : BSScrapArrayAllocator, BSTArrayBase
{
    void BSScrapArray_BSScript_UnlinkedTypes_StructOrderInfo_dtor();
};

// Destroys the array: frees the block, empties the count, then destroys the base.
void ScrapArray::BSScrapArray_BSScript_UnlinkedTypes_StructOrderInfo_dtor()
{
    if (data)
    {
        BSScrapArrayAllocator_Deallocate(this);
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_BSScript_UnlinkedTypes_StructOrderInfo_dtor

// @f4 0x1427918f0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_FunctionDebugInfo {
struct BSTArray {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_FunctionDebugInfo();
};

void BSScrapArrayAllocator_Deallocate(BSTArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void BSTArray::BSTArray_dtor_FunctionDebugInfo()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_dtor_FunctionDebugInfo

// @f4 0x142791920  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_UnlinkedTypes_PropertyGroupInfo {
struct BSTArray {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_UnlinkedTypes_PropertyGroupInfo();
};

void BSScrapArrayAllocator_Deallocate(BSTArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void BSTArray::BSTArray_dtor_UnlinkedTypes_PropertyGroupInfo()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_dtor_UnlinkedTypes_PropertyGroupInfo

// @f4 0x142791950  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_StructOrderInfo {
struct BSTArray {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_StructOrderInfo();
};

void BSScrapArrayAllocator_Deallocate(BSTArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void BSTArray::BSTArray_dtor_StructOrderInfo()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_dtor_StructOrderInfo

// @f4 0x142791980  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSScript_ByteCode_Argument_BSTArrayHeapAllocator_dtor {
// BSTArray_BSScript_ByteCode_Argument_BSTArrayHeapAllocator_dtor: destructor body of an array of 12-byte variant values. Releases the string held
// by string-typed values (types 1, 2 and 8), frees the storage and tears down the array parts.

void BSFixedString_dtor(void* a_string);
void BSTArrayBase_dtor(BSTArrayBase* a_base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* a_allocator);

#pragma pack(push, 4)
struct Variant12
{
    ~Variant12()
    {
        if (type - 1 <= 1 || type == 8) {
            BSFixedString_dtor(&string);
        }
    }

    uint32_t type;
    void* string;
};
#pragma pack(pop)

struct VariantArray
{
    void BSTArray_BSScript_ByteCode_Argument_BSTArrayHeapAllocator_dtor();

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void VariantArray::BSTArray_BSScript_ByteCode_Argument_BSTArrayHeapAllocator_dtor()
{
    Variant12* items = static_cast<Variant12*>(allocator.data);
    if (items) {
        uint32_t count = base.size;
        if (count) {
            for (uint64_t i = count; i != 0; --i) {
                items->~Variant12();
                ++items;
            }
        }
        allocator.Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
    BSTArrayHeapAllocator_dtor(&allocator);
}
}   // namespace ns_BSTArray_BSScript_ByteCode_Argument_BSTArrayHeapAllocator_dtor

// @f4 0x142791aa0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_uint_BSTScatterTableScrapAllocator {
struct HashEntry
{
	uint32_t key;
	uint32_t value;
	HashEntry* next;
};

struct BSTScatterTableBase
{
	uint32_t unk00;
	uint32_t uiSize;
	uint32_t uiFree;
	uint32_t uiLastFree;
	HashEntry* pTerminator;
	void* pThreadScrapHeap;
	HashEntry* pTable;
};

void BSTScatterTableKernel_NoOpFunctor_uint_BSTScatterTableScrapAllocator(HashEntry* entry, uint32_t* value);
void ScrapHeap_Deallocate(void* allocator, HashEntry* entries);

// Destroys every used entry, frees the entry block and resets the counts.
void BSTScatterTableBase_dtor_uint_BSTScatterTableScrapAllocator(BSTScatterTableBase* table)
{
	HashEntry* entry = table->pTable;
	if (entry)
	{
		uint32_t remaining = table->uiSize;
		while (remaining)
		{
			--remaining;
			if (entry->next)
			{
				BSTScatterTableKernel_NoOpFunctor_uint_BSTScatterTableScrapAllocator(entry, &entry->value);
				entry->next = NULL;
			}
			++entry;
		}
		ScrapHeap_Deallocate(table->pThreadScrapHeap, table->pTable);
		table->uiSize = 0;
		table->uiFree = 0;
		table->pTable = NULL;
	}
	else
	{
		table->uiSize = 0;
		table->uiFree = 0;
	}
	table->uiLastFree = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_uint_BSTScatterTableScrapAllocator

// @f4 0x142791b40  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_uchar_BSTScatterTableScrapAllocator {


struct BSTScatterTableEntry_BSFixedString_unsigned_char
{
    FixedString key;
    void* value;
    BSTScatterTableEntry_BSFixedString_unsigned_char* pNext;
};

struct TableSize
{
    uint32_t uiSize;
    uint32_t uiFree;
};

struct StringTable
{
    uint32_t allocatorFlags;
    TableSize size;
    uint32_t nextFree;
    BSTScatterTableEntry_BSFixedString_unsigned_char* chainEnd;
    ScrapHeap* heap;
    BSTScatterTableEntry_BSFixedString_unsigned_char* entries;
};

void BSTScatterTableKernel_NoOpFunctor_uchar_BSTScatterTableScrapAllocator(FixedString* key, void** value);
void BSFixedString_dtor(FixedString* string);
void ScrapHeap_Deallocate(ScrapHeap* heap, void* entries);

void BSTScatterTableBase_dtor_uchar_BSTScatterTableScrapAllocator(StringTable* table)
{
    BSTScatterTableEntry_BSFixedString_unsigned_char* entry = table->entries;
    if (entry)
    {
        uint32_t remaining = table->size.uiSize;
        while (remaining)
        {
            --remaining;
            if (entry->pNext)
            {
                BSTScatterTableKernel_NoOpFunctor_uchar_BSTScatterTableScrapAllocator(&entry->key, &entry->value);
                entry->pNext = 0;
                BSFixedString_dtor(&entry->key);
            }
            ++entry;
        }
        ScrapHeap_Deallocate(table->heap, table->entries);
        table->size.uiSize = 0;
        table->size.uiFree = 0;
        table->entries = 0;
    }
    else
    {
        table->size.uiSize = 0;
        table->size.uiFree = 0;
    }
    table->nextFree = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_uchar_BSTScatterTableScrapAllocator

// @f4 0x142791c50
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_101df2fa_dtor {
// An object with a member at +0x10.  src: reasoned name
struct BSFixedString {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_101df2fa_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_101df2fa_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_101df2fa_dtor

// @f4 0x142791c70
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2941130b_dtor {
// An object with a member at +0x10.  src: reasoned name
struct BSFixedString {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_2941130b_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_2941130b_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2941130b_dtor

// @f4 0x142791c90
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3215cdc4_dtor {
// An object with a member at +0x10.  src: reasoned name
struct BSFixedString {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_3215cdc4_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_3215cdc4_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3215cdc4_dtor

// @f4 0x142791cb0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3e02586c_dtor {
// An object with a member at +0x10.  src: reasoned name
struct BSFixedString {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_3e02586c_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_3e02586c_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3e02586c_dtor

// @f4 0x142791cd0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3f09d96f_dtor {
// An object with a member at +0x10.  src: reasoned name
struct BSFixedString {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_3f09d96f_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_3f09d96f_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3f09d96f_dtor

// @f4 0x142791cf0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_642ffada_dtor {
// An object with a member at +0x10.  src: reasoned name
struct BSFixedString {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_642ffada_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_642ffada_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_642ffada_dtor

// @f4 0x142791d10
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9fbbb53d_dtor {
// An object with a member at +0x10.  src: reasoned name
struct BSFixedString {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_9fbbb53d_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_9fbbb53d_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9fbbb53d_dtor

// @f4 0x142791d30
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_a2cee023_dtor {
// An object with a member at +0x10.  src: reasoned name
struct BSFixedString {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_a2cee023_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_a2cee023_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_a2cee023_dtor

// @f4 0x142791d50
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f2b91fcc_dtor {
// An object with a member at +0x10.  src: reasoned name
struct BSFixedString {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_f2b91fcc_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_f2b91fcc_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f2b91fcc_dtor

// @f4 0x142791d70
namespace ns_BSScript_UnlinkedTypes_BuildInstructionOffsetMapFunctor_dtor {
// BSScript_UnlinkedTypes_BuildInstructionOffsetMapFunctor_dtor: runs BSTScatterTableBase_dtor_uint_BSTScatterTableScrapAllocator on its part at +0x18, then BSScript_ByteCode_PackedInstructionStream_InstructionFunctor_dtor on itself.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00

    void BSTScatterTableBase_dtor_uint_BSTScatterTableScrapAllocator();
};

struct BuildInstructionOffsetMapFunctor {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    Inner part;  // 18

    void BSScript_ByteCode_PackedInstructionStream_InstructionFunctor_dtor();
    void BSScript_UnlinkedTypes_BuildInstructionOffsetMapFunctor_dtor();
};

void BuildInstructionOffsetMapFunctor::BSScript_UnlinkedTypes_BuildInstructionOffsetMapFunctor_dtor()
{
    part.BSTScatterTableBase_dtor_uint_BSTScatterTableScrapAllocator();
    BSScript_ByteCode_PackedInstructionStream_InstructionFunctor_dtor();
}
}   // namespace ns_BSScript_UnlinkedTypes_BuildInstructionOffsetMapFunctor_dtor

// @f4 0x142791d90
namespace ns_BSScript_Internal_NativeFunctionStub_CreationParameters_dtor {
struct CreationParameters {
    char sName[8];     // 00
    char sObjName[8];     // 08
    char c[0x10];  // 10
    char d[0x18];  // 20
    char sDocString[8];     // 38
};
void BSFixedString_dtor(void* member);
void BSScript_Internal_VDescTable_dtor(void* member);

// Tears down the members at +0x38, +0x20, +0x10, +8 and +0.
void BSScript_Internal_NativeFunctionStub_CreationParameters_dtor(CreationParameters* object)
{
    BSFixedString_dtor(object->sDocString);
    BSScript_Internal_VDescTable_dtor(object->d);
    BSFixedString_dtor(object->c);
    BSFixedString_dtor(object->sObjName);
    BSFixedString_dtor(object->sName);
}
}   // namespace ns_BSScript_Internal_NativeFunctionStub_CreationParameters_dtor

// @f4 0x142791f10
namespace ns_BSScript_Internal_NativeFunctionStub_dtor {
// Interned engine string.
struct BSFixedString
{
    const char* pData;

    ~BSFixedString() { BSFixedString_dtor(this); }
    static void BSFixedString_dtor(BSFixedString* string) throw();
};

// Parameter list of a script function.
struct FunctionParams
{
    uint8_t bytes[0x18];

    ~FunctionParams() { BSScript_Internal_VDescTable_dtor(this); }
    static void BSScript_Internal_VDescTable_dtor(FunctionParams* params) throw();
};

namespace BSScript
{
// Script-callable function interface.
class IFunction
{
public:
    virtual ~IFunction() {}
};

// Common part of native script functions: names and parameters.
class __declspec(novtable) NativeFunctionBase : public IFunction
{
public:
    void BSScript_Internal_NativeFunctionStub_dtor();

    uint64_t unk08;
    BSFixedString sName;        // 0x10
    BSFixedString sObjName;   // 0x18
    BSFixedString sStateName;   // 0x20
    uint64_t kRetType;
    FunctionParams params;     // 0x30
    BSFixedString sDocString;   // 0x48
};

// Destroys the function's names and parameters.
void NativeFunctionBase::BSScript_Internal_NativeFunctionStub_dtor()
{
    this->NativeFunctionBase::~NativeFunctionBase();
}
}  // namespace BSScript
}   // namespace ns_BSScript_Internal_NativeFunctionStub_dtor

// @f4 0x142791f60
namespace ns_BSScript_UnlinkedTypes_ObjStruct_dtor {
struct ObjStruct {
    char pad00[8];
    char a[0x30];   // 08
    char b[0x30];   // 38
    char c[1];      // 68
};
void BSTScatterTableBase_dtor_BSFixedString_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator(void* member);
void BSTScatterTableBase_dtor_ByteCode(void* member);
void BSTScatterTableBase_dtor_ObjVariable(void* member);

// Tears down the members at +0x68, +0x38 and +8.
void BSScript_UnlinkedTypes_ObjStruct_dtor(ObjStruct* object)
{
    BSTScatterTableBase_dtor_BSFixedString_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator(object->c);
    BSTScatterTableBase_dtor_ByteCode(object->b);
    BSTScatterTableBase_dtor_ObjVariable(object->a);
}
}   // namespace ns_BSScript_UnlinkedTypes_ObjStruct_dtor

// @f4 0x142792140  bscore/bstarrayalg.h:114
namespace ns_BSContainer_ArrayElementDeleter_operator_call_PropertyGroupInfo {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_UnlinkedTypes_PropertyGroupInfo_dtor(void*, void*);

int BSContainer_ArrayElementDeleter_operator_call_PropertyGroupInfo(void* apArg1, void* apThing)
{
    if (apThing != 0)
    {
        BSScript_UnlinkedTypes_PropertyGroupInfo_dtor(apThing, apThing);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apThing, 0);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_ArrayElementDeleter_operator_call_PropertyGroupInfo

// @f4 0x142792190  bscore/bstarrayalg.h:114
namespace ns_BSContainer_ArrayElementDeleter_operator_call_StructOrderInfo {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_UnlinkedTypes_StructOrderInfo_dtor(void*, void*);

int BSContainer_ArrayElementDeleter_operator_call_StructOrderInfo(void* apArg1, void* apThing)
{
    if (apThing != 0)
    {
        BSScript_UnlinkedTypes_StructOrderInfo_dtor(apThing, apThing);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apThing, 0);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_ArrayElementDeleter_operator_call_StructOrderInfo

// @f4 0x1427921e0  bscore/bsthashmaputils.h:36
namespace ns_BSContainer_HashMapDeleter_operator_call_ObjStruct {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

struct Object {
    char pad00[8];
    char a[0x30];  // 08
    char b[0x30];  // 38
    char c[8];     // 68
};
void BSTScatterTableBase_dtor_BSFixedString_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator(void* member);
void BSTScatterTableBase_dtor_ByteCode(void* member);
void BSTScatterTableBase_dtor_ObjVariable(void* member);

// Deletes the object (members at +0x68, +0x38, +8, then the block on the engine heap); always 1.
uint32_t BSContainer_HashMapDeleter_operator_call_ObjStruct(void* a, void* b, Object* apItem)
{
    if (apItem) {
        BSTScatterTableBase_dtor_BSFixedString_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator(apItem->c);
        BSTScatterTableBase_dtor_ByteCode(apItem->b);
        BSTScatterTableBase_dtor_ObjVariable(apItem->a);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(apItem, false);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_ObjStruct

// @f4 0x142792250  bscore/bsthashmaputils.h:36
namespace ns_BSContainer_HashMapDeleter_operator_call_Property {
// A fixed string member: one pointer, eight bytes.  src: symbol (??1BSFixedString@@QEAA@XZ)
class BSFixedString
{
    void* pData;
public:
    ~BSFixedString();
};

// The block header in front of the subobject.  src: reasoned name
class BlockHeader;

// The object being torn down; it starts eight bytes into its block.
// src: reasoned name
class BSScript_UnlinkedTypes_Property
{
public:
    char pad0[8];           // +0x08
    BSFixedString sType;    // +0x08
    char pad10[0x10];       // +0x10
    BSFixedString sAutoVar;    // +0x20
    BSFixedString sDocString;    // +0x28
};

void BSScript_UnlinkedTypes_Property_Clear(BSScript_UnlinkedTypes_Property* aObject);
void ScrapHeap_Deallocate(void* aBlock, BlockHeader* aHeader);

// Destroys the script object and returns the block to its pool.
// src: reasoned name
int BSContainer_HashMapDeleter_operator_call_Property(void* aUnused1, void* aUnused2, BSScript_UnlinkedTypes_Property* apItem)
{
    if (apItem)
    {
        BSScript_UnlinkedTypes_Property_Clear(apItem);
        apItem->sDocString.~BSFixedString();
        apItem->sAutoVar.~BSFixedString();
        apItem->sType.~BSFixedString();
        ScrapHeap_Deallocate(*(void**)((char*)apItem - 8), (BlockHeader*)((char*)apItem - 8));
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_Property

// @f4 0x1427922a0  VC/functional:516
namespace ns_std_Func_class_operator_call_TypeInfo {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void std_Func_class_operator_call_TypeInfo(char* apThis)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2();
}
}   // namespace ns_std_Func_class_operator_call_TypeInfo

// @f4 0x1427922c0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSFixedString_uchar {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

struct HandleState
{
    void* handle;
    uint64_t attributes;
};

struct BSTScatterTableEntry_BSFixedString_unsigned_char : HandleState
{
    void* pNext;

    BSTScatterTableEntry_BSFixedString_unsigned_char* BSTScatterTableEntry_scalar_deleting_dtor_BSFixedString_uchar(uint32_t deleteFlags);
};

void BSFixedString_dtor(HandleState* state);

BSTScatterTableEntry_BSFixedString_unsigned_char* BSTScatterTableEntry_BSFixedString_unsigned_char::BSTScatterTableEntry_scalar_deleting_dtor_BSFixedString_uchar(uint32_t deleteFlags)
{
    pNext = 0;
    BSFixedString_dtor(this);
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSFixedString_uchar

// @f4 0x142792320
namespace ns_BSTScrapHashMap_scalar_deleting_dtor_UnlinkedTypes {
void BSTScatterTableBase_dtor_UnlinkedTypes_Function(void* apArg1, int apArg2);
void ScrapHeap_Deallocate(void*, void*);

void* BSTScrapHashMap_scalar_deleting_dtor_UnlinkedTypes(void* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor_UnlinkedTypes_Function((uint8_t*)apArg1 + 8, apArg2);
    if ((apArg2 & 1) != 0 && apArg1 != 0)
    {
        ScrapHeap_Deallocate(*(void**)((uint8_t*)apArg1 - 8), (uint8_t*)apArg1 - 8);
    }
    return apArg1;
}
}   // namespace ns_BSTScrapHashMap_scalar_deleting_dtor_UnlinkedTypes

// @f4 0x142792360
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_101df2fa {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* pData;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_101df2fa8f221612756e26cbcc27a354>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_101df2fa : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_101df2fa* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString sCachedValue;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_101df2fa...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_101df2fa* CachedErrorMessageImpl_101df2fa::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_101df2fa::~CachedErrorMessageImpl_101df2fa();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_101df2fa

// @f4 0x1427923d0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_2941130b {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* pData;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_2941130b797500212f7c3f53a9c0c1a2>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_2941130b : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_2941130b* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString sCachedValue;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_2941130b...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_2941130b* CachedErrorMessageImpl_2941130b::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_2941130b::~CachedErrorMessageImpl_2941130b();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_2941130b

// @f4 0x142792440
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_3215cdc4 {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* pData;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_3215cdc43d63422065bc965ccdcf40a9>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_3215cdc4 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_3215cdc4* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString sCachedValue;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_3215cdc4...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_3215cdc4* CachedErrorMessageImpl_3215cdc4::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_3215cdc4::~CachedErrorMessageImpl_3215cdc4();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_3215cdc4

// @f4 0x1427924b0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_3e02586c {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* pData;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_3e02586ccc052d8695ffe8150ef6ce94>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_3e02586c : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_3e02586c* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString sCachedValue;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_3e02586c...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_3e02586c* CachedErrorMessageImpl_3e02586c::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_3e02586c::~CachedErrorMessageImpl_3e02586c();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_3e02586c

// @f4 0x142792520
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_3f09d96f {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* pData;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_3f09d96fbe7085a8947d5854f0bcc050>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_3f09d96f : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_3f09d96f* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString sCachedValue;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_3f09d96f...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_3f09d96f* CachedErrorMessageImpl_3f09d96f::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_3f09d96f::~CachedErrorMessageImpl_3f09d96f();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_3f09d96f

// @f4 0x142792590
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_642ffada {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* pData;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_642ffadad618b8545202d33d495fd0b1>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_642ffada : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_642ffada* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString sCachedValue;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_642ffada...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_642ffada* CachedErrorMessageImpl_642ffada::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_642ffada::~CachedErrorMessageImpl_642ffada();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_642ffada

// @f4 0x142792600
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_9fbbb53d {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* pData;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_9fbbb53dc6d5854a1653d642e704e0b8>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_9fbbb53d : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_9fbbb53d* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString sCachedValue;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_9fbbb53d...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_9fbbb53d* CachedErrorMessageImpl_9fbbb53d::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_9fbbb53d::~CachedErrorMessageImpl_9fbbb53d();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_9fbbb53d

// @f4 0x142792670
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_a2cee023 {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* pData;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_a2cee0234ecbf2d8c13b486af0d9b806>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_a2cee023 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_a2cee023* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString sCachedValue;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_a2cee023...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_a2cee023* CachedErrorMessageImpl_a2cee023::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_a2cee023::~CachedErrorMessageImpl_a2cee023();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_a2cee023

// @f4 0x1427926e0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_f2b91fcc {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* pData;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_f2b91fcc51bda1a5cc954202e5edc4a8>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_f2b91fcc : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_f2b91fcc* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString sCachedValue;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_f2b91fcc...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_f2b91fcc* CachedErrorMessageImpl_f2b91fcc::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_f2b91fcc::~CachedErrorMessageImpl_f2b91fcc();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_f2b91fcc

// @f4 0x142792750
namespace ns_BSScript_ByteCode_Argument_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

struct PackedString {
    uint32_t pointerLow;
    uint32_t pointerHigh;
};

struct Argument {
    enum Kind {
        String = 1,
        LocalizedString = 2,
        InternedString = 8
    };

    Kind kType;
    PackedString cValBuffer;
};

void BSFixedString_dtor(PackedString* text);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

Argument* BSScript_ByteCode_Argument_scalar_deleting_dtor(Argument* value, uint32_t deleteFlags)
{
    const Argument::Kind kind = value->kType;
    if (kind == Argument::String || kind == Argument::LocalizedString ||
        kind == Argument::InternedString)
        BSFixedString_dtor(&value->cValBuffer);

    if (deleteFlags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, value, false);
    }
    return value;
}
}   // namespace ns_BSScript_ByteCode_Argument_scalar_deleting_dtor

// @f4 0x1427927c0
namespace ns_BSScript_UnlinkedTypes_BuildInstructionOffsetMapFunctor_scalar_deleting_dtor {
struct MemoryManager;
struct ScriptScratchHeap;
struct InstructionEntry;

struct InstructionFunctor
{
    const void* vtable;
};

struct InstructionTable
{
    uint32_t allocatorState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    InstructionEntry* chainEnd;
    ScriptScratchHeap* heap;
    InstructionEntry* entries;
};

struct BuildInstructionOffsetMapFunctor
{
    InstructionFunctor base;
    void* output;
    void* context;
    InstructionTable instructions;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSTScatterTableBase_dtor_uint_BSTScatterTableScrapAllocator(InstructionTable* instructions);
void BSScript_ByteCode_PackedInstructionStream_InstructionFunctor_dtor(InstructionFunctor* functor);

BuildInstructionOffsetMapFunctor* BSScript_UnlinkedTypes_BuildInstructionOffsetMapFunctor_scalar_deleting_dtor(BuildInstructionOffsetMapFunctor* functor, uint32_t flags)
{
    BSTScatterTableBase_dtor_uint_BSTScatterTableScrapAllocator(&functor->instructions);
    BSScript_ByteCode_PackedInstructionStream_InstructionFunctor_dtor(&functor->base);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, functor, false);
    }
    return functor;
}
}   // namespace ns_BSScript_UnlinkedTypes_BuildInstructionOffsetMapFunctor_scalar_deleting_dtor

// @f4 0x142792830
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSScript_UnlinkedTypes_InstructionStream_InstructionFunctor_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSScript_UnlinkedTypes_CollectStringsFunctor_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = BSScript_UnlinkedTypes_InstructionStream_InstructionFunctor_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x142792880
namespace ns_BSScript_UnlinkedTypes_CountInstructionInfo_scalar_deleting_dtor {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const BSScript_UnlinkedTypes_InstructionStream_InstructionFunctor_vftable[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct CountInstructionInfo {
    const void* const* vftable;

    CountInstructionInfo* BSScript_UnlinkedTypes_CountInstructionInfo_scalar_deleting_dtor(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
CountInstructionInfo* CountInstructionInfo::BSScript_UnlinkedTypes_CountInstructionInfo_scalar_deleting_dtor(uint32_t flags)
{
    vftable = BSScript_UnlinkedTypes_InstructionStream_InstructionFunctor_vftable;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_UnlinkedTypes_CountInstructionInfo_scalar_deleting_dtor

// @f4 0x1427928d0
namespace ns_BSScript_UnlinkedTypes_FunctionDebugInfo_scalar_deleting_dtor {
struct BSFixedString;
struct BSScrapArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* storage) throw();
void BSTArrayBase_dtor(uint32_t* count) throw();
void BSFixedString_dtor(BSFixedString* string) throw();
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct BSFixedString
{
    const char* pData;

    __forceinline ~BSFixedString() throw()
    {
        BSFixedString_dtor(this);
    }
};

struct BSScrapArrayAllocator
{
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

struct BufferArray
{
    BSScrapArrayAllocator storage;
    uint32_t count;

    __forceinline ~BufferArray() throw()
    {
        if (storage.pBuffer)
        {
            BSScrapArrayAllocator_Deallocate(&storage);
            count = 0;
        }
        BSTArrayBase_dtor(&count);
    }
};

struct StringBufferRecord
{
    void* dispatchTable;
    BSFixedString sObjectName;
    BSFixedString sStateName;
    BSFixedString sFunctionName;
    BufferArray InstructionLineNumberA;

    __forceinline ~StringBufferRecord() throw() {}
    StringBufferRecord* BSScript_UnlinkedTypes_FunctionDebugInfo_scalar_deleting_dtor(uint32_t flags);
};

StringBufferRecord* StringBufferRecord::BSScript_UnlinkedTypes_FunctionDebugInfo_scalar_deleting_dtor(uint32_t flags)
{
    this->StringBufferRecord::~StringBufferRecord();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_UnlinkedTypes_FunctionDebugInfo_scalar_deleting_dtor

// @f4 0x142792970
namespace ns_BSScript_UnlinkedTypes_InstructionBuilder_scalar_deleting_dtor {
struct OwnedObject;

class MemoryManager;

struct InstructionInfo {
    uint32_t eOpcode;
    uint16_t uiNumArguments;
    uint16_t unk06;
};

struct Target {
    uint64_t unk00;
};

struct InstructionBuilder {
    uint64_t rBuilder;
    uint32_t eOpcode;
    uint16_t size;
    uint16_t unk0e;
    InstructionInfo* pInstruction;
    uint8_t bAllArgsValid;
    uint8_t unk19[7];
    Target AllArgumentsA;
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void*,int*);
void MemoryManager_Deallocate(void*,OwnedObject*,int);
void BSScript_UnlinkedTypes_InstructionBuilder_RevertAllArguments(InstructionBuilder* object);
void BSTArray_BSScript_ByteCode_Argument_BSTArrayHeapAllocator_dtor(Target* target, InstructionInfo* storage);

InstructionBuilder* BSScript_UnlinkedTypes_InstructionBuilder_scalar_deleting_dtor(InstructionBuilder* object, uint32_t flags)
{
    if (!object->bAllArgsValid) {
        object->eOpcode = BSScript::ByteCode::Noop;
        BSScript_UnlinkedTypes_InstructionBuilder_RevertAllArguments(object);
    }

    object->pInstruction->eOpcode = object->eOpcode;
    InstructionInfo* storage = object->pInstruction;
    storage->uiNumArguments = object->size;
    BSTArray_BSScript_ByteCode_Argument_BSTArrayHeapAllocator_dtor(&object->AllArgumentsA, storage);

    if (flags & 1) {
        if ((*&MemoryManager_Instance_uiinitFence) != 2)
            MemoryManager_UpdateInitState((void*)(&MemoryManager_Instance_cbuffer), (int*)(&MemoryManager_Instance_uiinitFence));
        MemoryManager_Deallocate((void*)(&MemoryManager_Instance_cbuffer), (OwnedObject*)object, false);
    }

    return object;
}
}   // namespace ns_BSScript_UnlinkedTypes_InstructionBuilder_scalar_deleting_dtor

// @f4 0x142792a00
namespace ns_BSScript_UnlinkedTypes_InstructionStream_InstructionFunctor_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSScript_UnlinkedTypes_InstructionStream_InstructionFunctor_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSScript_UnlinkedTypes_InstructionStream_InstructionFunctor_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = BSScript_UnlinkedTypes_InstructionStream_InstructionFunctor_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSScript_UnlinkedTypes_InstructionStream_InstructionFunctor_scalar_deleting_dtor

// @f4 0x142792a50
namespace ns_BSScript_Internal_NativeFunctionStub_scalar_deleting_dtor {
struct NativeFunctionStub;

struct NativeFunctionStub
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    unsigned char m20; // +0x20
    uint8_t pad21[0xf];
    unsigned char m30; // +0x30
    uint8_t pad31[0x17];
    void* sDocString; // +0x48
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSScript_IFunction_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);
void* BSScript_Internal_VDescTable_dtor(void*);

void* BSScript_Internal_NativeFunctionStub_scalar_deleting_dtor(NativeFunctionStub* apArg1, int apArg2)
{
    BSFixedString_dtor(&apArg1->sDocString);
    BSScript_Internal_VDescTable_dtor(&apArg1->m30);
    BSFixedString_dtor(&apArg1->m20);
    BSFixedString_dtor(&apArg1->m18);
    BSFixedString_dtor(&apArg1->m10);
    apArg1->m0 = BSScript_IFunction_vftable;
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
}   // namespace ns_BSScript_Internal_NativeFunctionStub_scalar_deleting_dtor

// @f4 0x142792ae0
namespace ns_BSScript_UnlinkedTypes_ObjStruct_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct TableAllocator;
struct TableEntry;

struct StateTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextSlot;
    const TableEntry* sentinel;
    TableAllocator* allocator;
    TableEntry* entries;
    uint64_t tableState;
};

void BSTScatterTableBase_dtor_BSFixedString_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator(StateTable* table);
void BSTScatterTableBase_dtor_ObjVariable(StateTable* table);
void BSTScatterTableBase_dtor_ByteCode(StateTable* table);

struct ObjStruct
{
    const void* vtable;
    StateTable primary;
    StateTable secondary;
    StateTable auxiliary;

    ObjStruct* BSScript_UnlinkedTypes_ObjStruct_scalar_deleting_dtor(uint32_t flags);
};

ObjStruct* ObjStruct::BSScript_UnlinkedTypes_ObjStruct_scalar_deleting_dtor(uint32_t flags)
{
    BSTScatterTableBase_dtor_BSFixedString_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator(&auxiliary);
    BSTScatterTableBase_dtor_ByteCode(&secondary);
    BSTScatterTableBase_dtor_ObjVariable(&primary);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_UnlinkedTypes_ObjStruct_scalar_deleting_dtor

// @f4 0x142792b50
namespace ns_BSScript_UnlinkedTypes_Property_scalar_deleting_dtor {
struct Property {
    char pad00[8];
    char a[0x18];  // 08
    char sAutoVar[8];     // 20
    char sDocString[8];     // 28
};
void BSScript_UnlinkedTypes_Property_Clear(Property* object);
void BSFixedString_dtor(void* member);
void ScrapHeap_Deallocate(void* heap, void* block);

// Tears the object down, freeing its block (header 8 bytes before it) when flags bit 0 is set.
Property* BSScript_UnlinkedTypes_Property_scalar_deleting_dtor(Property* object, uint32_t flags)
{
    BSScript_UnlinkedTypes_Property_Clear(object);
    BSFixedString_dtor(object->sDocString);
    BSFixedString_dtor(object->sAutoVar);
    BSFixedString_dtor(object->a);
    if ((flags & 1) && object) {
        char* block = reinterpret_cast<char*>(object) - 8;
        ScrapHeap_Deallocate(*reinterpret_cast<void**>(block), block);
    }
    return object;
}
}   // namespace ns_BSScript_UnlinkedTypes_Property_scalar_deleting_dtor

// @f4 0x142792bb0
namespace ns_BSScript_UnlinkedTypes_PropertyGroupInfo_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_UnlinkedTypes_PropertyGroupInfo_dtor(void*, int);

void* BSScript_UnlinkedTypes_PropertyGroupInfo_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_UnlinkedTypes_PropertyGroupInfo_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_UnlinkedTypes_PropertyGroupInfo_scalar_deleting_dtor

// @f4 0x142792c10
namespace ns_BSScript_UnlinkedTypes_StructOrderInfo_scalar_deleting_dtor {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

class StructOrderInfo
{
public:
    StructOrderInfo* BSScript_UnlinkedTypes_StructOrderInfo_scalar_deleting_dtor(uint32_t deleteFlags);
};

void BSScript_UnlinkedTypes_StructOrderInfo_dtor(StructOrderInfo* record);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options);

StructOrderInfo* StructOrderInfo::BSScript_UnlinkedTypes_StructOrderInfo_scalar_deleting_dtor(uint32_t deleteFlags)
{
    BSScript_UnlinkedTypes_StructOrderInfo_dtor(this);
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSScript_UnlinkedTypes_StructOrderInfo_scalar_deleting_dtor

// @f4 0x142792c70
namespace ns_BSScript_UnlinkedTypes_UnpackInstructionsFunctor_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_UnlinkedTypes_UnpackInstructionsFunctor_dtor(void*, int);

void* BSScript_UnlinkedTypes_UnpackInstructionsFunctor_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_UnlinkedTypes_UnpackInstructionsFunctor_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_UnlinkedTypes_UnpackInstructionsFunctor_scalar_deleting_dtor

// @f4 0x142792cd0
namespace ns_BSScript_UnlinkedTypes_WriteInstructionsFunctor_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSScript_UnlinkedTypes_InstructionStream_InstructionFunctor_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSScript_UnlinkedTypes_WriteInstructionsFunctor_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = BSScript_UnlinkedTypes_InstructionStream_InstructionFunctor_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSScript_UnlinkedTypes_WriteInstructionsFunctor_scalar_deleting_dtor

// @f4 0x142792d40  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_UnlinkedTypes_PropertyGroupInfo {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_UnlinkedTypes_PropertyGroupInfo(bool enable);
};

void NiCamera::BSTArray_Clear_UnlinkedTypes_PropertyGroupInfo(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_Clear_UnlinkedTypes_PropertyGroupInfo

// @f4 0x142792d70  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_StructOrderInfo {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_StructOrderInfo(bool enable);
};

void NiCamera::BSTArray_Clear_StructOrderInfo(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_Clear_StructOrderInfo

// @f4 0x142792da0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSScript_ByteCode_Argument_BSTArrayHeapAllocator_Clear {
// src: RTTI (mangled name ??1BSFixedString@@QEAA@XZ in the target's call)
struct BSFixedString {
    ~BSFixedString();
    uint32_t hash;
    uint32_t index;
};

namespace BSScript {
namespace ByteCode {
struct Argument {
    uint32_t type;
    BSFixedString text;
};
}  // namespace ByteCode
}  // namespace BSScript

// The game's array layout: heap-block header at 0, element count at 0x10.
struct ArgumentArray : BSTArrayHeapAllocator, BSTArrayBase {};

void BSTArray_BSScript_ByteCode_Argument_BSTArrayHeapAllocator_Clear(ArgumentArray* array, bool abFreeMemory)
{
    BSScript::ByteCode::Argument* element =
        (BSScript::ByteCode::Argument*)array->data;
    if (element) {
        uint32_t size = array->size;
        if (size) {
            uint64_t remaining = size;
            do {
                uint32_t type = element->type;
                if (type == 1 || type == 2 || type == 8) {
                    element->text.~BSFixedString();
                }
                ++element;
                --remaining;
            } while (remaining);
        }
        if (abFreeMemory) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace ns_BSTArray_BSScript_ByteCode_Argument_BSTArrayHeapAllocator_Clear

// @f4 0x142792ef0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BSScript_ByteCode_Argument_BSTArrayHeapAllocator_DestructItems {
// An entry in the dispatch table: a kind tag followed by the two words of the
// object it describes.
struct BSScript_ByteCode_Argument {
    uint32_t kType;
    uint32_t value0;
    uint32_t value1;
};

// A dynamic array whose first member is its element storage.
struct BSTArray_BSScript_ByteCode_Argument {
    BSScript_ByteCode_Argument* pBuffer;
};

extern "C" void BSFixedString_dtor(uint32_t* value);

// Walks the range [first, first + count) of the table and releases the object
// attached to every entry of a kind that owns one.
void BSTArray_BSScript_ByteCode_Argument_BSTArrayHeapAllocator_DestructItems(BSTArray_BSScript_ByteCode_Argument* table, uint32_t aiStartIndex, uint32_t aiCount)
{
    BSScript_ByteCode_Argument* ploc = table->pBuffer + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i, ++ploc)
    {
        if (ploc->kType == 1 || ploc->kType == 2 || ploc->kType == 8)
            BSFixedString_dtor(&ploc->value0);
    }
}
}   // namespace ns_BSTArray_BSScript_ByteCode_Argument_BSTArrayHeapAllocator_DestructItems

// @f4 0x142792fa0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_uint_BSTScatterTableScrapAllocator {
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_uint_BSTScatterTableScrapAllocator(const void* table, const uint32_t* aKey, uint32_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x20);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + (static_cast<size_t>(hash & (capacity - 1)) << 4);
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x8) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *aKey) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x8);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *aValue = *reinterpret_cast<const uint32_t*>(found + 0x4);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_uint_BSTScatterTableScrapAllocator

// @f4 0x142793030  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_101df2fa_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BSScriptUnlinkedTypes_lambda_101df2fa_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_101df2fa_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BSScriptUnlinkedTypes_lambda_101df2fa_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_101df2fa_GetErrorMsg

// @f4 0x1427930b0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2941130b_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BSScriptUnlinkedTypes_lambda_2941130b_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_2941130b_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BSScriptUnlinkedTypes_lambda_2941130b_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2941130b_GetErrorMsg

// @f4 0x142793130  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3215cdc4_GetErrorMsg {
struct Object;
struct Object2;
struct Object3;
struct InstructionDefinition;

struct Object
{
    uint8_t pad0[0x8];
    Object2* Functor; // +0x8
    void* sCachedValue; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
    InstructionDefinition* m8; // +0x8
    void* m10; // +0x10
};

struct Object3
{
    int m0; // +0x0
};

struct InstructionDefinition
{
    uint8_t pad0[0x8];
    void* sInstruction; // +0x8
};

extern int BSFixedString_QEmptyString_local_static_guard;
extern void* BSFixedString_QEmptyString_empty;
void* BSsprintf_char_uint64(void*, int, const char*, int, void*, void*);
void* BSFixedString_ctor_char(void*, void*);
void* BSFixedString_operator_shl(void*, void*);
void BSFixedString_operator_assign(void*, void*);
void* atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

void BSScript_Internal_CachedErrorMessageImpl_lambda_3215cdc4_GetErrorMsg(Object* apArg1, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    {
        unsigned char tmp[1024];
        if (apArg1->sCachedValue == BSFixedString_QEmptyString_empty)
        {
            BSsprintf_char_uint64(tmp, 0x400, "Argument %u on instruction %s must be %s", apArg1->Functor->m0->m0, apArg1->Functor->m8->sInstruction, apArg1->Functor->m10);
            BSFixedString_operator_shl(&apArg1->sCachedValue, tmp);
        }
    }
    BSFixedString_operator_assign(arMessage, &apArg1->sCachedValue);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3215cdc4_GetErrorMsg

// @f4 0x1427931f0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3e02586c_GetErrorMsg {
struct Object;
struct Object2;
struct InstructionDefinition;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x8];
    Object2* Functor; // +0x8
    void* sCachedValue; // +0x10
};

struct Object2
{
    Object4* uicurArg; // +0x0
    Object5* uicurInst; // +0x8
    InstructionDefinition* kdefinition; // +0x10
};

struct InstructionDefinition
{
    uint8_t pad0[0x8];
    void* sInstruction; // +0x8
};

struct Object4
{
    int m0; // +0x0
};

struct Object5
{
    int m0; // +0x0
};

extern int BSFixedString_QEmptyString_local_static_guard;
extern void* BSFixedString_QEmptyString_empty;
void* BSsprintf_char_uint64(void*, int, const char*, int, int, void*);
void* BSFixedString_ctor_char(void*, void*);
void* BSFixedString_operator_shl(void*, void*);
void BSFixedString_operator_assign(void*, void*);
void* atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

void BSScript_Internal_CachedErrorMessageImpl_lambda_3e02586c_GetErrorMsg(Object* apArg1, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    {
        unsigned char tmp[1024];
        if (apArg1->sCachedValue == BSFixedString_QEmptyString_empty)
        {
            BSsprintf_char_uint64(tmp, 0x400, "Failed to read argument %u on instruction %u (%s)", apArg1->Functor->uicurArg->m0, apArg1->Functor->uicurInst->m0, apArg1->Functor->kdefinition->sInstruction);
            BSFixedString_operator_shl(&apArg1->sCachedValue, tmp);
        }
    }
    BSFixedString_operator_assign(arMessage, &apArg1->sCachedValue);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3e02586c_GetErrorMsg

// @f4 0x1427932b0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3f09d96f_GetErrorMsg {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object2* Functor; // +0x8
    void* sCachedValue; // +0x10
};

struct Object2
{
    Object3* ucopcode; // +0x0
};

struct Object3
{
    unsigned char m0; // +0x0
};

extern int BSFixedString_QEmptyString_local_static_guard;
extern void* BSFixedString_QEmptyString_empty;
void* BSsprintf_char_uint64(void*, int, const char*, int);
void* BSFixedString_ctor_char(void*, void*);
void* BSFixedString_operator_shl(void*, void*);
void BSFixedString_operator_assign(void*, void*);
void* atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

void BSScript_Internal_CachedErrorMessageImpl_lambda_3f09d96f_GetErrorMsg(Object* apArg1, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    {
        unsigned char tmp[1024];
        if (apArg1->sCachedValue == BSFixedString_QEmptyString_empty)
        {
            BSsprintf_char_uint64(tmp, 0x400, "Opcode too new for file version: 0x%Xh", apArg1->Functor->ucopcode->m0);
            BSFixedString_operator_shl(&apArg1->sCachedValue, tmp);
        }
    }
    BSFixedString_operator_assign(arMessage, &apArg1->sCachedValue);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3f09d96f_GetErrorMsg

// @f4 0x142793360  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_642ffada_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BSScriptUnlinkedTypes_lambda_642ffada_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_642ffada_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BSScriptUnlinkedTypes_lambda_642ffada_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_642ffada_GetErrorMsg

// @f4 0x1427933e0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9fbbb53d_GetErrorMsg {
extern "C" void BSFixedString_ctor_char(void* string, const char* text);
extern "C" void* BSFixedString_operator_shl(void* string, const char* text);
extern "C" void* BSFixedString_operator_assign(void* destination, const void* source);
extern "C" int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);
extern "C" void atexit_atonexit(void* function);

extern "C" uint8_t atexit_BSFixedString_QEmptyString_empty_address[];

// An interned fixed string.  src: reasoned name
struct BSFixedString
{
    const void* pData;  // 0x00
};

extern "C" BSFixedString BSFixedString_QEmptyString_empty;
extern "C" uint32_t BSFixedString_QEmptyString_local_static_guard;

// The opcode description.  src: reasoned name
struct OpcodeInfo
{
    uint8_t m_auGap00[8];
    uint8_t** Functor;   // 0x08
    BSFixedString sCachedValue; // 0x10
};

// src: reasoned name — returns the opcode name, formatting it on first use.
void BSScript_Internal_CachedErrorMessageImpl_lambda_9fbbb53d_GetErrorMsg(OpcodeInfo* info, BSFixedString* arMessage)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1))
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }

    if (info->sCachedValue.pData == BSFixedString_QEmptyString_empty.pData)
    {
        char buffer[0x400];
        BSsprintf_char_uint64(buffer, 0x400, "Unknown opcode: 0x%Xh", **info->Functor);
        BSFixedString_operator_shl(&info->sCachedValue, buffer);
    }

    BSFixedString_operator_assign(arMessage, &info->sCachedValue);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9fbbb53d_GetErrorMsg

// @f4 0x142793490  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_a2cee023_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BSScriptUnlinkedTypes_lambda_a2cee023_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_a2cee023_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BSScriptUnlinkedTypes_lambda_a2cee023_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_a2cee023_GetErrorMsg

// @f4 0x142793510  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f2b91fcc_GetErrorMsg {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object2* Functor; // +0x8
    void* sCachedValue; // +0x10
};

struct Object2
{
    Object3* uivarArgsLeft; // +0x0
};

struct Object3
{
    int m0; // +0x0
};

extern int BSFixedString_QEmptyString_local_static_guard;
extern void* BSFixedString_QEmptyString_empty;
void* BSsprintf_char_uint64(void*, int, const char*, int, int);
void* BSFixedString_ctor_char(void*, void*);
void* BSFixedString_operator_shl(void*, void*);
void BSFixedString_operator_assign(void*, void*);
void* atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

void BSScript_Internal_CachedErrorMessageImpl_lambda_f2b91fcc_GetErrorMsg(Object* apArg1, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    {
        unsigned char tmp[1024];
        if (apArg1->sCachedValue == BSFixedString_QEmptyString_empty)
        {
            BSsprintf_char_uint64(tmp, 0x400, "Function call has %u parameters, and we only support up to %d", apArg1->Functor->uivarArgsLeft->m0, 0x1ff);
            BSFixedString_operator_shl(&apArg1->sCachedValue, tmp);
        }
    }
    BSFixedString_operator_assign(arMessage, &apArg1->sCachedValue);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f2b91fcc_GetErrorMsg

// @f4 0x1427935c0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_uint_BSTScatterTableScrapAllocator {
struct BSTScatterTableEntry_unsigned_int_unsigned_int
{
    uint64_t value;     // 00
    BSTScatterTableEntry_unsigned_int_unsigned_int* pNext;    // 08
};

struct BSTScatterTableKernel
{
    uint32_t unk00;       // 00
    uint32_t uiSize;    // 04
    uint32_t uiFree;   // 08
    uint32_t uiLastFree;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
BSTScatterTableEntry_unsigned_int_unsigned_int* BSTScatterTableKernel_GetNewEntry_uint_BSTScatterTableScrapAllocator(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_unsigned_int* apTable)
{
    BSTScatterTableEntry_unsigned_int_unsigned_int* presult = 0;
    if (table->uiFree != 0) {
        uint32_t mask = table->uiSize - 1;
        do {
            table->uiLastFree = (table->uiLastFree - 1) & mask;
            BSTScatterTableEntry_unsigned_int_unsigned_int* pentry = &apTable[table->uiLastFree];
            if (pentry->pNext == 0) {
                presult = pentry;
            }
        } while (presult == 0);
        --table->uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_uint_BSTScatterTableScrapAllocator

// @f4 0x142793610  bscore/BSTScatterTable.h:217
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSScriptUnlinkedTypes(layout::BSTScatterTableKernel_unsigned_int_unsigned_int* rcx, uint64_t apTable, uint32_t auiHashValue)
{
    uint32_t val = rcx->uiSize;
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= auiHashValue;
    result <<= 4;
    result += apTable;

    return result;
}

// @f4 0x142793630  bscore/BSTScatterTable.h:215
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSScriptUnlinkedTypes_2(layout::BSTScatterTableKernel_unsigned_int_unsigned_int* rcx, uint64_t apTable, uint32_t auiHashValue)
{
    uint32_t val = rcx->uiSize;
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= auiHashValue;
    result <<= 4;
    result += apTable;

    return result;
}

// @f4 0x142793650  bscore/BSTScatterTable.h:213
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator(layout::BSTScatterTableKernel_unsigned_int_unsigned_int* ring, unsigned int auiHashValue)
{
    return (ring->uiSize - 1) & auiHashValue;
}

// @f4 0x142793660  bscore/BSTScatterTable.h:701
// One 0x10-byte slot of a BSTScatterTable: the stored value, then the chain link (null marks a free slot).
struct ScatterTableSlot16
{
    void* value;
    ScatterTableSlot16* pNext;
};

struct ScatterTableHeader
{
    unsigned int pad00;
    unsigned int uiSize;
};

// src: reasoned name (marks every slot of a scatter table's entry block free)
void ScatterTable_ClearSlots(ScatterTableHeader* table, ScatterTableSlot16* apTable)
{
    if (apTable)
    {
        for (unsigned int uisize = table->uiSize; uisize != 0; --uisize, ++apTable)
            apTable->pNext = 0;
    }
}

// @f4 0x142793680  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_uint_BSTScatterTableScrapAllocator {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_uint_BSTScatterTableScrapAllocator()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_uint_BSTScatterTableScrapAllocator

// @f4 0x142793690  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_uchar_BSTScatterTableScrapAllocator()
{
}

// @f4 0x1427936a0  bsmain/bsbitstream.h:91
struct BSBitReader {
    const uint64_t* pPtr;  // 00
    uint64_t uiBitOffset;         // 08
    uint64_t Peek(uint64_t count) const;
};

// The next count bits at the reader's position (spanning into the following word when needed).
uint64_t BSBitReader::Peek(uint64_t count) const
{
    const uint64_t* words = pPtr;
    uint64_t shift = uiBitOffset;
    uint64_t uiresult = words[0] >> shift;
    if (shift + count > 0x40) {
        uiresult += words[1] << static_cast<uint8_t>(0x40 - shift);
    }
    return uiresult & ((static_cast<uint64_t>(1) << count) - 1);
}

// @f4 0x1427936e0  bsmain/bsbitstream.h:234
struct BitWriter
{
    uint64_t* pPtr;
    uint64_t uiBitOffset;
};

void BSBitWriter_Poke(BitWriter* writer, uint64_t value, uint64_t bitCount)
{
    uint64_t uimask = (1ULL << bitCount) - 1;
    value &= uimask;
    uint64_t* words = writer->pPtr;
    uint64_t shift = writer->uiBitOffset;
    words[0] = (words[0] & ~(uimask << shift)) | (value << shift);
    if (writer->uiBitOffset + bitCount > 64)
    {
        uint64_t uibitsWritten = 64 - writer->uiBitOffset;
        writer->pPtr[1] = (writer->pPtr[1] & ~(uimask >> uibitsWritten)) | (value >> uibitsWritten);
    }
}

// @f4 0x142793810  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_uint_BSTScatterTableScrapAllocator {
// BSTScatterTableBase_Rehash_uint_BSTScatterTableScrapAllocator: grows a scatter table with 32-bit keys and values: the capacity doubles (8 when it was 0), a new entry
// block comes from the table's scrap allocator (ScrapHeap_Allocate, 16-byte aligned), every new entry's chain link is
// cleared, each used entry of the old block is hashed (BSCRC32_GenerateCRC_2) and inserted again (BSTScatterTableKernel_SetAt_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator), and the old
// block goes back to the allocator (ScrapHeap_Deallocate). The table (BSTScatterTable in CommonLibF4 BSTHashMap.h), its
// entries and the allocator are private stand-ins with field names in own words until include/ has them.

class ScrapHeap
{
public:
    void* ScrapHeap_Allocate(uint64_t size, uint32_t alignment);
    void ScrapHeap_Deallocate(void* block);
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct BSTScatterTableEntry_unsigned_int_unsigned_int
{
    uint32_t Key;
    uint32_t Value;
    BSTScatterTableEntry_unsigned_int_unsigned_int* pNext;
};

class BSTScatterTableBase
{
public:
    void BSTScatterTableBase_Rehash_uint_BSTScatterTableScrapAllocator();
    void BSTScatterTableKernel_SetAt_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator(BSTScatterTableEntry_unsigned_int_unsigned_int* entries, uint32_t hash, BSTScatterTableEntry_unsigned_int_unsigned_int* entry);

    uint8_t unknown000[0x4];
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint8_t unknown010[0x8];
    ScrapHeap* pThreadScrapHeap;
    BSTScatterTableEntry_unsigned_int_unsigned_int* pTable;
};

void BSTScatterTableBase::BSTScatterTableBase_Rehash_uint_BSTScatterTableScrapAllocator()
{
    uint32_t uioldsize = uiSize;
    BSTScatterTableEntry_unsigned_int_unsigned_int* poldTable = pTable;
    uint32_t uinewsize = uioldsize ? uioldsize * 2 : 8;
    BSTScatterTableEntry_unsigned_int_unsigned_int* newEntries =
        static_cast<BSTScatterTableEntry_unsigned_int_unsigned_int*>(pThreadScrapHeap->ScrapHeap_Allocate(uinewsize * sizeof(BSTScatterTableEntry_unsigned_int_unsigned_int), 0x10));
    uiSize = uinewsize;
    uiFree = uinewsize;
    pTable = newEntries;
    uiLastFree = uinewsize;
    if (newEntries)
    {
        BSTScatterTableEntry_unsigned_int_unsigned_int* entry = newEntries;
        for (uint32_t count = uinewsize; count; --count)
        {
            entry->pNext = 0;
            ++entry;
        }
    }
    if (poldTable)
    {
        BSTScatterTableEntry_unsigned_int_unsigned_int* entry = poldTable;
        while (uioldsize--)
        {
            if (entry->pNext)
            {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->Key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator(pTable, hash, entry);
            }
            ++entry;
        }
        pThreadScrapHeap->ScrapHeap_Deallocate(poldTable);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_uint_BSTScatterTableScrapAllocator

// @f4 0x1427938e0  bsscript/BSScriptUnlinkedTypes.h:240
namespace ns_BSScript_UnlinkedTypes_Function_SetArgumentCount {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void BSTArray_BSFixedString_BSScrapArrayAllocator_SetSize(void* array, uint32_t count) throw();

struct Function
{
    char pad00[0x20];
    char ArgumentNamesA[0x20];       // 0x20
    char ArgumentTypesA[0x20];      // 0x40

    void BSScript_UnlinkedTypes_Function_SetArgumentCount(uint32_t count);
};

void Function::BSScript_UnlinkedTypes_Function_SetArgumentCount(uint32_t auiCount)
{
    ScopedMemoryContext scope(0x15);
    BSTArray_BSFixedString_BSScrapArrayAllocator_SetSize(ArgumentNamesA, auiCount);
    BSTArray_BSFixedString_BSScrapArrayAllocator_SetSize(ArgumentTypesA, auiCount);
}
}   // namespace ns_BSScript_UnlinkedTypes_Function_SetArgumentCount

// @f4 0x142793990  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator {
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator(SetTable* table, SetEntry* entries, uint32_t auiHashValue, const SetEntry* apEntry)
{
    if (entries) {
    SetEntry* phead = &entries[size_t(auiHashValue) & (table->capacity - 1)];
    if (!phead->next) {
        memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
        phead->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_2(&residentHash, phead->key, 0);
    SetEntry* pcoll = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (phead == pcoll) {
        memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
        freeEntry->next = phead->next;
        phead->next = freeEntry;
    } else {
        while (pcoll->next != phead) {
            pcoll = pcoll->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), phead, sizeof(*phead));
        pcoll->next = freeEntry;
        memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
        phead->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator

// @f4 0x142793b20  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator {
struct FormIdEntry
{
    uint32_t Key;
    uint32_t Value;
    FormIdEntry* pNext;
};

struct FormIdSet;

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t id, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(FormIdSet* set, FormIdEntry* buckets, uint32_t hash,
                   const uint32_t& id, const uint32_t& value, bool* inserted);
void BSTScatterTableBase_Rehash_uint_BSTScatterTableScrapAllocator(FormIdSet* set);

struct FormIdSet
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    FormIdEntry* chainEnd;
    void* allocator;
    FormIdEntry* buckets;

    void BSTScatterTableBase_SetAtImpl_uint_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator(const uint32_t& id, const uint32_t& value);
};

void FormIdSet::BSTScatterTableBase_SetAtImpl_uint_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator(const uint32_t& aKey, const uint32_t& aValue)
{
    uint32_t hashOutput;
    BSCRC32_GenerateCRC_2(&hashOutput, aKey, 0);
    uint32_t hash = hashOutput;
    bool functor;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(this, buckets, hash, aKey, aValue, &functor))
        BSTScatterTableBase_Rehash_uint_BSTScatterTableScrapAllocator(this);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator

// @f4 0x142793bc0  bsscript/BSScriptUnlinkedTypes.h:264
namespace ns_BSScript_UnlinkedTypes_Function_SetLocalCount {
// BSScript_UnlinkedTypes_Function_SetLocalCount: applies a_value to both halves at +0x60 and +0x80 with the thread's context value
// set to 0x15.

extern __declspec(thread) uint32_t etMemContextS;

struct ValueHalf
{
    void BSTArray_BSFixedString_BSScrapArrayAllocator_SetSize(uint32_t a_value);
};

struct Function
{
    void BSScript_UnlinkedTypes_Function_SetLocalCount(uint32_t a_value);

    unsigned char pad00[0x60];
    ValueHalf first;
    unsigned char pad61[0x1f];
    ValueHalf second;
};

void Function::BSScript_UnlinkedTypes_Function_SetLocalCount(uint32_t auiCount)
{
    uint32_t saved = etMemContextS;
    etMemContextS = 0x15;
    first.BSTArray_BSFixedString_BSScrapArrayAllocator_SetSize(auiCount);
    second.BSTArray_BSFixedString_BSScrapArrayAllocator_SetSize(auiCount);
    etMemContextS = saved;
}
}   // namespace ns_BSScript_UnlinkedTypes_Function_SetLocalCount

// @f4 0x142b491f0  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BSScriptUnlinkedTypes {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BSScriptUnlinkedTypes;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BSScriptUnlinkedTypes();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BSScriptUnlinkedTypes()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BSScriptUnlinkedTypes, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BSScriptUnlinkedTypes);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BSScriptUnlinkedTypes

// @f4 0x142b49220  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BSScriptUnlinkedTypes {
extern unsigned char sEmptyStateNameC_BSScriptUnlinkedTypes[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BSScriptUnlinkedTypes();

void init_BSScript_Constants_sEmptyStateNameC_BSScriptUnlinkedTypes()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BSScriptUnlinkedTypes, "");
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BSScriptUnlinkedTypes);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BSScriptUnlinkedTypes

// @f4 0x142b49250  bsscript/bsscriptconstants.h:45
class BSFixedString;

extern BSFixedString sSelfVarNameC_BSScriptUnlinkedTypes;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BSScriptUnlinkedTypes();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BSScriptUnlinkedTypes()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BSScriptUnlinkedTypes, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BSScriptUnlinkedTypes);
}

// @f4 0x142b49280  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BSScriptUnlinkedTypes {
class BSFixedString;

extern BSFixedString sStateVarNameC_BSScriptUnlinkedTypes;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BSScriptUnlinkedTypes();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BSScriptUnlinkedTypes()
{
    BSFixedString_ctor_char(&sStateVarNameC_BSScriptUnlinkedTypes, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BSScriptUnlinkedTypes);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BSScriptUnlinkedTypes

// @f4 0x142b492b0  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptUnlinkedTypes {
extern unsigned char sUngroupedPropertyGroupNameC_BSScriptUnlinkedTypes[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptUnlinkedTypes();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptUnlinkedTypes()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BSScriptUnlinkedTypes, "");
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptUnlinkedTypes);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptUnlinkedTypes

// @f4 0x142c07be0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BSScriptUnlinkedTypes {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BSScriptUnlinkedTypes;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BSScriptUnlinkedTypes() { BSFixedString_dtor(&sBaseObjectNameC_BSScriptUnlinkedTypes); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BSScriptUnlinkedTypes

// @f4 0x142c07bf0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BSScriptUnlinkedTypes;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BSScriptUnlinkedTypes() { BSFixedString_dtor(&sEmptyStateNameC_BSScriptUnlinkedTypes); }

// @f4 0x142c07c00
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BSScriptUnlinkedTypes {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BSScriptUnlinkedTypes;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BSScriptUnlinkedTypes() { BSFixedString_dtor(&sSelfVarNameC_BSScriptUnlinkedTypes); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BSScriptUnlinkedTypes

// @f4 0x142c07c10
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BSScriptUnlinkedTypes {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BSScriptUnlinkedTypes;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BSScriptUnlinkedTypes() { BSFixedString_dtor(&sStateVarNameC_BSScriptUnlinkedTypes); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BSScriptUnlinkedTypes

// @f4 0x142c07c20
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptUnlinkedTypes {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BSScriptUnlinkedTypes;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptUnlinkedTypes() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BSScriptUnlinkedTypes); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptUnlinkedTypes
