#include "f4_common.h"
#define BSTARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "BSTArray.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "BSScript_ICachedErrorMessage.h"
#include "BSScript_ErrorLogger.h"
#include <new>
#include "types/BSAnimationGraphEvent.h"
#include "enums/BSScript_TypeInfo_RawType.h"

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& arEventName);
};

struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { struct Event; }

class TESObjectREFR : public TESForm, public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder {};

namespace BSScript {
class TypeInfo {
public:
    enum RawType : int;
    RawType GetRawType() const;

    union {
        RawType uiUnknown00;  // meaning unknown
        uint64_t uData;
    };
};

class Variable {
public:
    ~Variable() { Cleanup(); }

    TypeInfo VarType;
    uint64_t uiValue;

private:
    void Cleanup();
};

class IVirtualMachine {
public:
    template <class T>
    void PostErrorToLogger(T& arMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity) const;

    virtual ~IVirtualMachine();
    // Slots 1 to 48 are not used here.
    virtual void SetLoader(); virtual void SetLinkedCallback(); virtual void Update(); virtual void UpdateTasklets();
    virtual void SetOverstressed(); virtual void IsCompletelyFrozen(); virtual void RegisterObjectType(); virtual void UnknownVirtual08();
    virtual void UnknownVirtual09(); virtual void UnknownVirtual10(); virtual void UnknownVirtual11(); virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID(); virtual void GetParentNativeType(); virtual void TypeIsValid(); virtual void ReloadType();
    virtual void TasksToJobs(); virtual void CalculateFullReloadList(); virtual void GetScriptStructType(); virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes(); virtual void UnknownVirtual22(); virtual void UnknownVirtual23(); virtual void CreateStruct();
    virtual void UnknownVirtual25(); virtual void UnknownVirtual26(); virtual void BindNativeMethod(); virtual void UnknownVirtual28();
    virtual void UnknownVirtual29(); virtual void ForEachBoundObject(); virtual void FindBoundObject(); virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects(); virtual void CastObject(); virtual void SetPropertyValue(); virtual void GetPropertyValue();
    virtual void UnknownVirtual37(); virtual void UnknownVirtual38(); virtual void HandleImplementsEvent(); virtual void AddEventRelay();
    virtual void RemoveEventRelay(); virtual void RemoveAllEventRelays(); virtual void SendEvent(); virtual void DispatchStaticCall();
    virtual void UnknownVirtual45(); virtual void UnknownVirtual46(); virtual void DispatchUnboundMethodCall(); virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent(unsigned int auiStackID, const Variable& arValue);   // slot 49 (+0x188)
    virtual void GetErrorLogger(); virtual void UnknownVirtual51(); virtual void UnknownVirtual52(); virtual void UnknownVirtual53();
    virtual void UnknownVirtual54(); virtual void GetSavePatcherInterface(); virtual void RegisterForLogEvent(); virtual void UnregisterForLogEvent();
    virtual void RegisterForStatsEvent(); virtual void UnregisterForStatsEvent();
    virtual void PostCachedErrorToLogger(const ICachedErrorMessage&, unsigned int, ErrorLogger::Severity) const;   // slot 60 (+0x1e0)
};
}

namespace GameScript {
void LogFormError(const TESForm* apForm, const char* apMessage, BSScript::IVirtualMachine* apVM,
                  unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);

class AnimCallbackMgr {
public:
    struct AnimEvent {
        uint32_t uiFormID;
        BSFixedString sEventName;
    };

    bool AddLatent(const BSTArray<AnimEvent, BSTArrayHeapAllocator>& arEvents, BSScript::IVirtualMachine* apVM,
                   unsigned int auiStackID);
};
}

template <> class BSTArray<GameScript::AnimCallbackMgr::AnimEvent, BSTArrayHeapAllocator> :
    public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Kept destructor at 0x1412cfc70.
    ~BSTArray()
    {
        if (data) {
            unsigned int uiCount = size;
            GameScript::AnimCallbackMgr::AnimEvent* pEvents =
                static_cast<GameScript::AnimCallbackMgr::AnimEvent*>(data);
            for (unsigned int i = 0; i < uiCount; ++i)
                pEvents[i].~AnimEvent();
            Deallocate();
            size = 0;
        }
    }
};

extern GameScript::AnimCallbackMgr* BSTSingletonSDMBase_pinstanceS_AnimCallbackMgr;

namespace GameScript {
namespace {
template <class T> inline T GetArg(const T& ar) { return ar; }
// src: PC_PDB_2019 0x14140c1b0
bool latentMem_ObjectReference_PlaySyncedAnimationAndWaitSS(BSScript::IVirtualMachine* apVM, unsigned int auiStackID,
                                                            TESObjectREFR* apSelf, BSFixedString const& arg1,
                                                            BSFixedString const& arg2, TESObjectREFR* arg3,
                                                            BSFixedString const& arg4, BSFixedString const& arg5)
{
    TESObjectREFR* pSelf = GetArg(apSelf);
    BSFixedString sanim1(arg1);
    BSFixedString sevent1(arg2);
    BSFixedString sanim2(arg4);
    BSFixedString sevent2(arg5);
    bool bresult = false;
    bool breturnNow = true;
    if (arg3) {
        // Form type 0x41 identifies an Actor.
        TESObjectREFR* pSelfActor = pSelf->cFormType == ACHR_ID ? pSelf : 0;
        if (!pSelfActor) {
            TESObjectREFR* pOtherActor = arg3->cFormType == ACHR_ID ? arg3 : 0;
            if (!pOtherActor) {
                bool bplaying1 = pSelf->NotifyAnimationGraphImpl(sanim1);
                bool bsecondSucceded = arg3->NotifyAnimationGraphImpl(sanim2);
                bresult = bplaying1 || bsecondSucceded;
                if (bresult) {
                    BSTArray<AnimCallbackMgr::AnimEvent, BSTArrayHeapAllocator> kevents;
                    if (bplaying1) {
                        AnimCallbackMgr::AnimEvent kevent = { pSelf->iFormID, sevent1 };
                        unsigned int uiIndex;
                        {
                            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kAllocator(&kevents);
                            uiIndex = kevents.AddUninitialized(kAllocator, kevents.capacity, sizeof(kevent));
                        }
                        new (static_cast<AnimCallbackMgr::AnimEvent*>(kevents.data) + uiIndex) AnimCallbackMgr::AnimEvent(kevent);
                    }
                    if (bsecondSucceded) {
                        AnimCallbackMgr::AnimEvent kevent = { arg3->iFormID, sevent2 };
                        unsigned int uiIndex;
                        {
                            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kAllocator(&kevents);
                            uiIndex = kevents.AddUninitialized(kAllocator, kevents.capacity, sizeof(kevent));
                        }
                        new (static_cast<AnimCallbackMgr::AnimEvent*>(kevents.data) + uiIndex) AnimCallbackMgr::AnimEvent(kevent);
                    }
                    if (!BSTSingletonSDMBase_pinstanceS_AnimCallbackMgr->AddLatent(kevents, apVM, auiStackID))
                        apVM->PostErrorToLogger(
                            "Failed to register for animation callbacks, but the animations were started. Returning immediately.",
                            auiStackID, BSScript::ErrorLogger::ERR_WARNING);
                    else
                        breturnNow = false;
                }
            } else {
                LogFormError(arg3, "is an Actor, and should not be passed to PlaySyncedAnimationSS.", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
            }
        } else {
            LogFormError(pSelf, "is an Actor, and PlaySyncedAnimationSS should not be called on it.", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
        }
    } else {
        BSScript::Internal::CachedErrorMessageImpl<const char*> kMessage("Cannot play an animation on a None object");
        apVM->PostCachedErrorToLogger(kMessage, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
    if (breturnNow) {
        BSScript::TypeInfo kType;
        kType.uData = 0;
        // Raw type 5 is the Papyrus Boolean type.
        kType.uiUnknown00 = static_cast<BSScript::TypeInfo::RawType>(5);
        BSScript::Variable kresult = { kType, 0 };
        if (kresult.VarType.GetRawType() == BSScript::TypeInfo_RawType::BOOL)
            kresult.uiValue = bresult ? 1 : 0;
        apVM->ReturnFromLatent(auiStackID, kresult);
    }
    return true;
}
}
}
