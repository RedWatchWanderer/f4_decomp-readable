// Functions of game/script/eventhandlers/BGSGameScriptQuestCallbackMgr in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "TESForm.h"

// @f4 0x14134b960  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:163
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_GameScript_WaitingOnQuestStageItemScripts_ClearWait {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// Types without a shared header; names and layouts follow the engine's.
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

namespace BSScript
{
    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
    };
}

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T* pPtr;
};

namespace GameScript
{
    struct SuspendedScript
    {
        unsigned int uiStackID;
        BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;
    };

    template <class T, class TAllocator>
    class BSTArray : protected TAllocator, public BSTArrayBase
    {
    public:
        unsigned int QSize() const { return size; }

        T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

        void Clear(bool abFreeMemory)
        {
            T* pElement = static_cast<T*>(this->QBuffer());
            if (pElement)
            {
                const unsigned int uiCount = size;
                for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
                {
                    pElement->~T();
                    ++pElement;
                }
                if (abFreeMemory) this->Deallocate();
                size = 0;
            }
        }

        void RemoveAt(unsigned int auiIndex)
        {
            if (size == 1)
            {
                Clear(false);
            }
            else
            {
                (*this)[auiIndex].~T();
                this->MoveItems(this->QBuffer(), auiIndex, auiIndex + 1, size - auiIndex - 1, sizeof(T));
                --size;
            }
        }
    };

    namespace
    {
        class WaitingOnQuestStageItemScripts : public BSIntrusiveRefCounted
        {
        public:
            void ClearWait(unsigned int auiStackID);

            BSTArray<GameScript::SuspendedScript, BSTArrayHeapAllocator> kScripts;  // 08
        };
    }
}

// src: PC_PDB_2019 0x14134b960
void GameScript::WaitingOnQuestStageItemScripts::ClearWait(unsigned int auiStackID)
{
    bool bdone = false;
    for (unsigned int uicurItem = 0; uicurItem < kScripts.QSize() && !bdone; ++uicurItem)
    {
        bdone = kScripts[uicurItem].uiStackID == auiStackID;
        if (bdone)
        {
            kScripts.RemoveAt(uicurItem);
        }
    }
}
}   // namespace ns_GameScript_WaitingOnQuestStageItemScripts_ClearWait
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14134bff0  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:363
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_GameScript_QuestMgrInternal_WaitingOnQuestStartScripts_ResumeAllScripts {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14134bff0 (function name, parameters)
// src: PDB 1.10.155 (class, struct, member, method and parameter names, bases, layouts, virtual slots and template arguments of the stand-in types; untouched ranges are gaps named by their offset)

class TESQuest;

namespace BSScript
{
    class Variable;
    class IVirtualMachine;
}

namespace GameScript
{
    class QuestCallbackMgr
    {
    public:
        bool WaitForQuestStage(unsigned int auiQuestFormID, unsigned int auiStageToWaitFor, unsigned int auiStackID, BSScript::IVirtualMachine* apVM);
        void ClearStageWait(unsigned int auiQuestFormID, unsigned int auiStageToWaitFor, unsigned int auiStackID);
    };
}

// src: PDB 1.10.155 (member, IncRef and DecRef; the size 0x4)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (class template, member, Acquire and Release)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(apPtr)->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: the destructor, operator[] and Clear with its parameter)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    ~BSTArray() { Clear(true); }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }
};

// src: PDB 1.10.155 (class template, member, the constructors, the destructor, the assignments and GetPtr)
template <class T, template <class> class TRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) { if (apPtr) TRefCount<T>::Acquire(apPtr); }
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { if (arspOther.pPtr) TRefCount<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { TRefCount<T>::Release(pPtr); }

    T* GetPtr() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    BSTSmartPointer& operator=(const BSTSmartPointer& arspOther)
    {
        T* pOldPtr = pPtr;
        if (arspOther.pPtr != pOldPtr)
        {
            if (arspOther.pPtr) TRefCount<T>::Acquire(arspOther.pPtr);
            pPtr = arspOther.pPtr;
            TRefCount<T>::Release(pOldPtr);
        }
        return *this;
    }

    BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            if (apPtr) TRefCount<T>::Acquire(apPtr);
            pPtr = apPtr;
            TRefCount<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* pPtr;
};

namespace BSScript
{
    // src: PDB 1.10.155 (class, enumeration, member, the constructors, the size 0x8)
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
            TYPE_MAX = 8,
            ARRAY_TYPE_START = 10,
            ARRAY_OBJECT = 11,
            ARRAY_STRING = 12,
            ARRAY_INT = 13,
            ARRAY_FLOAT = 14,
            ARRAY_BOOL = 15,
            ARRAY_VAR = 0x10,
            ARRAY_STRUCT = 0x11,
            ARRAY_TYPE_MAX = 0x12,
            RAWTYPE_FORCE_UINT32_SIZE = -1
        };

        TypeInfo() { uData.eRawType = NONE; }
        TypeInfo(RawType aeRawType) { uData.pComplexTypeInfo = nullptr; uData.eRawType = aeRawType; }

        union
        {
            RawType eRawType;
            void* pComplexTypeInfo;
        } uData;
    };

    // src: PDB 1.10.155 (class, members, the constructors, the destructor, FromBool and Cleanup; the size 0x10)
    class Variable
    {
    public:
        Variable() {}
        Variable(const Variable& arOther) { VarType.uData.eRawType = arOther.VarType.uData.eRawType; uiValue = arOther.uiValue; }
        ~Variable() {}
        Variable& operator=(const Variable& arOther) { VarType.uData.eRawType = arOther.VarType.uData.eRawType; uiValue = arOther.uiValue; return *this; }
        void FromBool(bool abValue) { VarType = TypeInfo(TypeInfo::BOOL); uiValue = abValue ? 1 : 0; }
        void Cleanup();

        TypeInfo VarType;
        unsigned __int64 uiValue;
    };
}

// src: PDB 1.10.155 (class, base, virtual slots 0 to 49, the latent wait)
namespace BSScript
{
    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
        virtual void SetLoader(void*);
        virtual void SetLinkedCallback(void*);
        virtual void Update(float);
        virtual void UpdateTasklets(float);
        virtual void SetOverstressed(bool);
        virtual bool IsCompletelyFrozen() const;
        virtual bool RegisterObjectType(unsigned int, const char*);
        virtual bool unknown040(unsigned int, void*);
        virtual bool unknown048(void*, void*);
        virtual bool unknown050(unsigned int, void*) const;
        virtual bool unknown058(const void*, void*) const;
        virtual bool GetTypeIDForScriptObject(const void*, unsigned int&) const;
        virtual void GetScriptObjectsWithATypeID(void*) const;
        virtual bool GetParentNativeType(const void*, void*);
        virtual bool TypeIsValid(const void*);
        virtual bool ReloadType(const char*);
        virtual void TasksToJobs(void*);
        virtual void CalculateFullReloadList(const void*, const void*) const;
        virtual bool GetScriptStructType(void*, void*);
        virtual bool GetScriptStructTypeNoLoad(const void*, void*) const;
        virtual bool GetChildStructTypes(const void*, void*) const;
        virtual bool unknown0b0(const void*, const void*, void*);
        virtual bool unknown0b8(const void*, void*);
        virtual bool CreateStruct(const void*, void*);
        virtual bool unknown0c8(const TypeInfo&, unsigned int, void*);
        virtual bool unknown0d0(TypeInfo::RawType, const void*, unsigned int, void*);
        virtual bool BindNativeMethod(void*);
        virtual void unknown0e0(const char*, const char*, const char*, bool);
        virtual void unknown0e8(const char*, const char*, bool);
        virtual void ForEachBoundObject(unsigned __int64, const void*);
        virtual bool FindBoundObject(unsigned __int64, const char*, bool, void*, bool) const;
        virtual void MoveBoundObjects(unsigned __int64, unsigned __int64);
        virtual void ResetAllBoundObjects();
        virtual bool CastObject(const void*, const void*, void*);
        virtual bool SetPropertyValue(const void*, const char*, const Variable&, const void*);
        virtual bool GetPropertyValue(const void*, const char*, const void*);
        virtual bool unknown128(const void*, unsigned int, Variable&) const;
        virtual bool unknown130(unsigned __int64, const void*, unsigned int, Variable&) const;
        virtual bool HandleImplementsEvent(unsigned __int64, const void*) const;
        virtual bool AddEventRelay(unsigned __int64, const void*, const void*);
        virtual void RemoveEventRelay(unsigned __int64, const void*, const void*);
        virtual void RemoveAllEventRelays(const void*);
        virtual void SendEvent(const void*, const void*, const void*, const void*);
        virtual bool DispatchStaticCall(const void*, const void*, const void*, const void*);
        virtual bool unknown168(unsigned __int64, const void*, const void*, const void*);
        virtual bool unknown170(unsigned __int64, const void*, const void*, const void*);
        virtual bool DispatchUnboundMethodCall(unsigned __int64, const void*, const void*, const void*);
        virtual bool IsWaitingOnLatent(unsigned int auiStackID) const;
        virtual void ReturnFromLatent(unsigned int auiStackID, const Variable& arVariable);
    };
}

// src: PDB 1.10.155 (class, member, SetStage; the size 0x2f0)
class TESQuest : public TESForm
{
public:
    bool SetStage(unsigned short ausIndex);

    uint8_t unknown020[0x294];
    unsigned short usCurrentStage;
    uint8_t unknown2b6[0x3a];
};

namespace GameScript
{
    // src: PDB 1.10.155 (struct, members, the size 0x18)
    struct ScriptWithStage
    {
        bool bSetStageOnStart;
        uint8_t unknown001[0x3];
        unsigned int uiStageToSet;
        unsigned int uiStackID;
        BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;
    };

    namespace QuestMgrInternal
    {
        // src: PDB 1.10.155 (class, base, member, the size 0x20)
        class WaitingOnQuestStartScripts : public BSIntrusiveRefCounted
        {
        public:
            void ResumeAllScripts(TESQuest* apQuestResumed, bool abStarted, bool abFailed);

            BSTArray<GameScript::ScriptWithStage, BSTArrayHeapAllocator> kScripts;
        };
    }
}

// a .data global with no name in the shared map: the quest manager singleton (src: PDB 1.10.155)
extern GameScript::QuestCallbackMgr* BSTSingletonSDMBase_pinstanceS_QuestCallbackMgr;

namespace GameScript
{
    namespace QuestMgrInternal
    {
        // src: PC_PDB_2019 0x14134bff0
        void WaitingOnQuestStartScripts::ResumeAllScripts(TESQuest* apQuestResumed, bool abStarted, bool abFailed)
        {
            for (unsigned int uicurScript = 0; uicurScript < kScripts.size; ++uicurScript)
            {
                ScriptWithStage& rScript = kScripts[uicurScript];
                const unsigned int uiStageToSet = rScript.uiStageToSet;
                bool bResumed = !abFailed;
                if (apQuestResumed && abStarted && !abFailed)
                {
                    if (rScript.bSetStageOnStart)
                    {
                        unsigned int uiStackID = rScript.uiStackID;
                        bResumed = BSTSingletonSDMBase_pinstanceS_QuestCallbackMgr->WaitForQuestStage(apQuestResumed->iFormID, uiStageToSet, uiStackID, rScript.pVM.GetPtr());
                        if (bResumed)
                        {
                            bResumed = apQuestResumed->SetStage(static_cast<unsigned short>(uiStageToSet));
                            if (!bResumed)
                                BSTSingletonSDMBase_pinstanceS_QuestCallbackMgr->ClearStageWait(apQuestResumed->iFormID, uiStageToSet, rScript.uiStackID);
                            else
                                continue;
                        }
                    }
                    else
                    {
                        bResumed = true;
                    }
                }
                {
                    BSScript::IVirtualMachine* pVM = rScript.pVM.GetPtr();
                    unsigned int uiStackIDReturn = rScript.uiStackID;
                    BSScript::Variable variable;
                    variable.FromBool(bResumed);
                    pVM->ReturnFromLatent(uiStackIDReturn, variable);
                    variable.Cleanup();
                }
            }
            kScripts.Clear(true);
        }
    }
}
}   // namespace ns_GameScript_QuestMgrInternal_WaitingOnQuestStartScripts_ResumeAllScripts
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
