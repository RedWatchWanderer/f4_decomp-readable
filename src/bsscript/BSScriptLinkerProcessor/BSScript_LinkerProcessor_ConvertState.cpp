#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "BSScript_ErrorLogger.h"
#include "BSScript_ICachedErrorMessage.h"
#include "shared/NoOpPreviousValueFunctor.h"

// src: PC_PDB_2019 0x14279adf0 (function name, parameter and local names)

extern BSFixedString sEmptyStateNameC_BSScriptLinkerProcessor;   // sEmptyStateNameC
extern unsigned char BSTScatterTableKernel_deadbeef_UnlinkedTypes_Function[]; // scatter-table sentinel

extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_71dece70_vftable[];   // CachedErrorMessageImpl<lambda_71de...> vftable
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_216c63ee_vftable[];   // CachedErrorMessageImpl<lambda_216c...> vftable
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_86f5c463_vftable[];   // CachedErrorMessageImpl<lambda_86f5...> vftable

// src: PC_PDB_2019 0x141b10830
namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}


template <class TValue>
struct ScrapEntry
{
    BSFixedString Key;
    TValue Value;
    ScrapEntry* pNext;
};

template <class T>
__forceinline void SwapValue(T& a, T& b)
{
    T tmp = a;
    a = b;
    b = tmp;
}

template <class TValue>
class ScrapTable
{
public:
    typedef ScrapEntry<TValue> EntryType;


    static unsigned int Hash(const BSFixedString& aKey)
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(aKey.pData), 0);
        return uiCRC;
    }

    unsigned int QSize() const { return uiSize - uiFree; }

    unsigned int HashToIndex(unsigned int auiHashValue) const { return auiHashValue & (uiSize - 1); }

    __forceinline const EntryType* GetAt(const EntryType* apTable, unsigned int auiHashValue, const BSFixedString& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = &apTable[HashToIndex(auiHashValue)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->Key.pData == aKey.pData)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    __forceinline bool GetAtImpl(const BSFixedString& aKey, TValue& aValue) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(aKey.pData), 0);
        const EntryType* pEntry = GetAt(pTable, uiCRC, aKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->Value;
        return bFound;
    }

    __forceinline void MoveFrom(ScrapTable* apOther)
    {
        SwapValue(apOther->uiSize, uiSize);
        SwapValue(apOther->uiFree, uiFree);
        SwapValue(apOther->uiLastFree, uiLastFree);
        SwapValue(apOther->pTerminator, pTerminator);
        SwapValue(apOther->pTable, pTable);
    }

    unsigned int uiPad;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
    ScrapHeap* pHeap;
    EntryType* pTable;
};

struct ScrapMapPrefix
{
    void* pPad;
};

namespace BSScript
{
    class IFunction;

    namespace UnlinkedTypes
    {
        struct Function
        {
            ~Function();
        };
    }

    struct FunctionPtr
    {
        IFunction* pPtr;
    };

    void* BSTScrapHashMap_operator_new_IFunction(size_t auiSize);   // BSTScrapHashMap<FunctionPtr>::operator new
    void BSTScatterTableBase_ctor_BSFixedString_BSTSmartPointer_BSScript_BSScriptLinkerProcessor(ScrapTable<FunctionPtr>* apThis, unsigned int auiCount);   // BSTScatterTableBase ctor
    void BSTScatterTableBase_ReserveImpl_IFunction_BSTScatterTableScrapAllocator(ScrapTable<FunctionPtr>* apThis, unsigned int auiCount);   // BSTScatterTableBase::ReserveImpl
    void BSTScatterTableBase_dtor_UnlinkedTypes_Function(ScrapTable<UnlinkedTypes::Function*>* apThis);   // BSTScatterTableBase dtor

    class FunctionMap : public ScrapMapPrefix, public ScrapTable<FunctionPtr>
    {
    public:
        static void* operator new(size_t auiSize) { return BSTScrapHashMap_operator_new_IFunction(auiSize); }
        __forceinline FunctionMap(unsigned int auiCount) { BSTScatterTableBase_ctor_BSFixedString_BSTSmartPointer_BSScript_BSScriptLinkerProcessor(this, auiCount); }
        void Reserve(unsigned int auiCount) { BSTScatterTableBase_ReserveImpl_IFunction_BSTScatterTableScrapAllocator(this, auiCount); }
    };

    class UnlinkedFunctionMap : public ScrapMapPrefix, public ScrapTable<UnlinkedTypes::Function*>
    {
    public:
        __forceinline UnlinkedFunctionMap()
        {
            pTerminator = (EntryType*)BSTScatterTableKernel_deadbeef_UnlinkedTypes_Function;
            uiSize = 0;
            uiFree = 0;
            uiLastFree = 0;
            pHeap = MemoryManager::Instance().GetThreadScrapHeap();
            pTable = 0;
        }
        ~UnlinkedFunctionMap() { BSTScatterTableBase_dtor_UnlinkedTypes_Function(this); }
        __forceinline UnlinkedFunctionMap& operator=(UnlinkedFunctionMap* apOther)
        {
            ScrapTable<UnlinkedTypes::Function*>::MoveFrom(apOther);
            return *this;
        }
    };

    class StateMapTable : public ScrapTable<FunctionMap*>
    {
    public:
        bool BSTScatterTableKernel_SetAt_BSScriptLinkerProcessor(EntryType* apTable, unsigned int auiHash, const BSFixedString& aKey, FunctionMap* const& aValue, NoOpPreviousValueFunctor& aFunctor);   // SetAt
        void BSTScatterTableBase_Rehash_BSTScrapHashMap_IFunction();   // Rehash

        __forceinline void SetAt(const BSFixedString& aKey, FunctionMap* const& aValue)
        {
            unsigned int uiHash = Hash(aKey);
            NoOpPreviousValueFunctor kFunctor;
            while (!BSTScatterTableKernel_SetAt_BSScriptLinkerProcessor(pTable, uiHash, aKey, aValue, kFunctor))
                BSTScatterTableBase_Rehash_BSTScrapHashMap_IFunction();
        }
    };

    class StateMap : public ScrapMapPrefix, public StateMapTable
    {
    };

    class UnlinkedStateMap : public ScrapMapPrefix, public ScrapTable<UnlinkedFunctionMap*>
    {
    };

    namespace UnlinkedTypes
    {
        struct Object
        {
            char pad000[0xd8];
            bool bConst;
            char pad0D9[0x1a0 - 0xd9];
            UnlinkedFunctionMap EmptyState;   // 0x1a0
            UnlinkedStateMap States;          // 0x1d0
        };
    }

    namespace Internal
    {
        struct LinkedType
        {
            char pad000[0xd8];
            char PropertyMap[0xc0];   // 0xd8, BSTScrapHashMap<BSFixedString, unsigned int>
            StateMap States;          // 0x198
        };

        class VirtualMachine
        {
        public:
            static __forceinline void PostCachedError(ErrorLogger& arLogger, const ICachedErrorMessage& arMessage, ErrorLogger::Severity aeSeverity)
            {
                arLogger.PostCachedError(arMessage, aeSeverity);
            }
        };

        template <class TLambda>
        class __declspec(novtable) LambdaErrorHead : public ICachedErrorMessage
        {
        public:
            __forceinline LambdaErrorHead(const void* const* apVtable, const TLambda& arLambda)
            {
                *reinterpret_cast<const void* const**>(this) = apVtable;
                pLambda = &arLambda;
            }

            const TLambda* pLambda;
        };

        template <class TLambda>
        class __declspec(novtable) LambdaErrorMessage : public LambdaErrorHead<TLambda>
        {
        public:
            __forceinline LambdaErrorMessage(const void* const* apVtable, const TLambda& arLambda)
                : LambdaErrorHead<TLambda>(apVtable, arLambda)
            {
            }

            virtual void GetErrorMsg(BSFixedString& arMessage) const;

            BSFixedString sCachedValue;
        };

        template <class TLambda>
        static __forceinline void PostLambdaError(ErrorLogger& arLogger, const void* const* apVtable, const TLambda& arLambda, ErrorLogger::Severity aeSeverity)
        {
            LambdaErrorMessage<TLambda> kMsg(apVtable, arLambda);
            VirtualMachine::PostCachedError(arLogger, kMsg, aeSeverity);
        }
    }

    class IObjectProcessor
    {
    public:
        virtual ~IObjectProcessor();
    };

    class LinkerProcessor;

    class IFunction
    {
    public:
        virtual ~IFunction();

        volatile long uiRefCount;   // 0x08
    };

    // BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>
    struct ConvertedFunctionPtr
    {
        ConvertedFunctionPtr() : pPtr(0) {}
        ~ConvertedFunctionPtr()
        {
            IFunction* p = pPtr;
            if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
                delete p;
        }

        IFunction* pPtr;
    };

    struct ConvertFunctionLambda;
}

void BSTScatterTableBase_KillTable_lambda_0ab67797(ScrapTable<BSScript::UnlinkedTypes::Function*>* apTable, BSScript::ConvertFunctionLambda& arFunctor, bool abFreeMemory);

namespace BSScript
{
    // What the lambda of ConvertState holds; its body stands in KillTable below, where the game has it too
    struct ConvertFunctionLambda
    {
        LinkerProcessor* __this;
        UnlinkedTypes::Object& aUnlinkedClass;
        const BSFixedString& asStateName;
        Internal::LinkedType& arLinkerOutput;
        bool& bfuncsValid;
    };

    class LinkerProcessor : public IObjectProcessor
    {
    public:
        virtual ~LinkerProcessor();

    protected:
        friend void ::BSTScatterTableBase_KillTable_lambda_0ab67797(ScrapTable<UnlinkedTypes::Function*>*, ConvertFunctionLambda&, bool);

        bool ConvertState(UnlinkedTypes::Object& aUnlinkedClass, const BSFixedString& asStateName, Internal::LinkedType& arLinkerOutput);
        bool ConvertFunction(const UnlinkedTypes::Object& aUnlinkedClass, UnlinkedTypes::Function& arFunction, const BSFixedString& arFunctionName, const BSFixedString& asStateName, const void* apPropertyMap, ConvertedFunctionPtr& arConvertedFunction);
        bool AddFunction(const ConvertedFunctionPtr& aspFunction, Internal::LinkedType& arLinkerOutput);

    private:
        void* pVM;
        ErrorLogger& rErrorHandler;
    };
}


void ScrapHeap_Deallocate(ScrapHeap* apHeap, void* apMem);   // ScrapHeap::Deallocate
void BSTScatterTableKernel_NoOpFunctor_UnlinkedTypes_Function(ScrapEntry<BSScript::UnlinkedTypes::Function*>* apEntry, BSScript::UnlinkedTypes::Function** apValue);   // does nothing

struct FunctionErrorLambda
{
    const BSFixedString& rFunctionName;
    const BSFixedString& rStateName;
    const BSScript::UnlinkedTypes::Object& rUnlinkedClass;
};

// BSTScatterTableBase::KillTable with the lambda that ConvertState hands it, and the table's destructor (KillTable with a
// functor that does nothing), in front of their caller as in the original file.
// Converts every function of the state and adds it to the output; a function that cannot be converted is reported and makes the
// state invalid. The unlinked functions are freed, the entries emptied, and the table's memory goes back to its heap.
void BSTScatterTableBase_KillTable_lambda_0ab67797(ScrapTable<BSScript::UnlinkedTypes::Function*>* apTable, BSScript::ConvertFunctionLambda& arFunctor, bool abFreeMemory)
{
    using namespace BSScript;
    typedef ScrapTable<UnlinkedTypes::Function*>::EntryType EntryType;
    EntryType* pEntry = apTable->pTable;
    if (pEntry)
    {
        for (unsigned int n = apTable->uiSize; n != 0; ++pEntry)
        {
            --n;
            if (pEntry->pNext)
            {
                UnlinkedTypes::Function* pfunction = pEntry->Value;
                if (pfunction)
                {
                    ConvertedFunctionPtr spFunction;
                    if (!arFunctor.__this->ConvertFunction(arFunctor.aUnlinkedClass, *pfunction, pEntry->Key, arFunctor.asStateName, arFunctor.arLinkerOutput.PropertyMap, spFunction))
                    {
                        FunctionErrorLambda klambda = { pEntry->Key, arFunctor.asStateName, arFunctor.aUnlinkedClass };
                        Internal::PostLambdaError(arFunctor.__this->rErrorHandler, BSScript_Internal_CachedErrorMessageImpl_lambda_86f5c463_vftable, klambda, ErrorLogger::ERR_ERROR);
                        arFunctor.bfuncsValid = false;
                    }
                    if (arFunctor.bfuncsValid)
                        arFunctor.__this->AddFunction(spFunction, arFunctor.arLinkerOutput);

                    // made with the thread's scrap heap: the heap stands in the eight bytes before the function
                    pfunction->~Function();
                    ScrapHeap** pBlock = reinterpret_cast<ScrapHeap**>(pfunction) - 1;
                    ScrapHeap_Deallocate(*pBlock, pBlock);
                }
                pEntry->pNext = 0;
                pEntry->Key.~BSFixedString();
            }
        }
        if (abFreeMemory)
        {
            ScrapHeap_Deallocate(apTable->pHeap, apTable->pTable);
            apTable->uiSize = 0;
            apTable->pTable = 0;
        }
    }
    else
    {
        apTable->uiSize = 0;
    }
    apTable->uiFree = apTable->uiSize;
    apTable->uiLastFree = apTable->uiSize;
}

void BSScript::BSTScatterTableBase_dtor_UnlinkedTypes_Function(ScrapTable<UnlinkedTypes::Function*>* apThis)
{
    typedef ScrapTable<UnlinkedTypes::Function*>::EntryType EntryType;
    EntryType* pEntry = apThis->pTable;
    if (pEntry)
    {
        for (unsigned int n = apThis->uiSize; n != 0; ++pEntry)
        {
            --n;
            if (pEntry->pNext)
            {
                BSTScatterTableKernel_NoOpFunctor_UnlinkedTypes_Function(pEntry, &pEntry->Value);
                pEntry->pNext = 0;
                pEntry->Key.~BSFixedString();
            }
        }
        ScrapHeap_Deallocate(apThis->pHeap, apThis->pTable);
        apThis->uiSize = 0;
        apThis->uiFree = 0;
        apThis->pTable = 0;
    }
    else
    {
        apThis->uiSize = 0;
        apThis->uiFree = 0;
    }
    apThis->uiLastFree = 0;
}

struct StateErrorLambda
{
    const BSFixedString& rStateName;
    BSScript::UnlinkedTypes::Object& rUnlinkedClass;
};

// src: PC_PDB_2019 0x14279adf0
bool BSScript::LinkerProcessor::ConvertState(UnlinkedTypes::Object& aUnlinkedClass, const BSFixedString& asStateName, Internal::LinkedType& arLinkerOutput)
{
    bool bfuncsValid = true;
    UnlinkedFunctionMap stateToConvert;
    if (asStateName.pData == sEmptyStateNameC_BSScriptLinkerProcessor.pData)
    {
        stateToConvert = &aUnlinkedClass.EmptyState;
    }
    else
    {
        if (aUnlinkedClass.bConst)
        {
            StateErrorLambda klambda = { asStateName, aUnlinkedClass };
            Internal::PostLambdaError(rErrorHandler, BSScript_Internal_CachedErrorMessageImpl_lambda_71dece70_vftable, klambda, ErrorLogger::ERR_ERROR);
            bfuncsValid = false;
        }

        UnlinkedFunctionMap* psourceState = 0;
        if (aUnlinkedClass.States.GetAtImpl(asStateName, psourceState) && psourceState)
        {
            stateToConvert = psourceState;
        }
        else
        {
            StateErrorLambda klambda = { asStateName, aUnlinkedClass };
            Internal::PostLambdaError(rErrorHandler, BSScript_Internal_CachedErrorMessageImpl_lambda_216c63ee_vftable, klambda, ErrorLogger::ERR_ERROR);
            bfuncsValid = false;
        }

        if (stateToConvert.QSize())
        {
            FunctionMap* pfound = 0;
            if (arLinkerOutput.States.GetAtImpl(asStateName, pfound) && pfound)
            {
                pfound->Reserve(stateToConvert.QSize());
            }
            else
            {
                FunctionMap* pexistingState = new FunctionMap(stateToConvert.QSize());
                arLinkerOutput.States.SetAt(asStateName, pexistingState);
            }
        }
    }

    {
        ConvertFunctionLambda kfunctor = { this, aUnlinkedClass, asStateName, arLinkerOutput, bfuncsValid };
        BSTScatterTableBase_KillTable_lambda_0ab67797(&stateToConvert, kfunctor, true);
    }
    return bfuncsValid;
}
