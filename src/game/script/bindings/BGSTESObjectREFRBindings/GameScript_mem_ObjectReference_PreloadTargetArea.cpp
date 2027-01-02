#include "f4_common.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include "types/DoorTeleportData.h"

// src: PC_PDB_2019 0x14140c7c0

class BSFixedString {
public:
    BSFixedString() throw();
    ~BSFixedString() throw();

    void* data;
};


class TESObjectCELL {
public:
    uint8_t unk_0000[0x40];
    uint8_t flags;
};

class TESWorldSpace;



namespace BSScript {

class ICachedErrorMessage {
public:
    ICachedErrorMessage() throw();
    virtual ~ICachedErrorMessage() throw();
};

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    CachedErrorMessageImpl(T a_message) : message(a_message) {}

    T message;
    BSFixedString string;
};

}  // namespace Internal

namespace ErrorLogger {
enum Severity {
    ERR_INFO,
    ERR_WARNING,
    ERR_ERROR,
    ERR_FATAL
};
}  // namespace ErrorLogger

class IVirtualMachine {
public:
    virtual void v00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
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
    virtual void v22();
    virtual void v23();
    virtual void CreateStruct();
    virtual void v25();
    virtual void v26();
    virtual void BindNativeMethod();
    virtual void v28();
    virtual void v29();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void v37();
    virtual void v38();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void v45();
    virtual void v46();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void GetSavePatcherInterface();
    virtual void RegisterForLogEvent();
    virtual void UnregisterForLogEvent();
    virtual void RegisterForStatsEvent();
    virtual void UnregisterForStatsEvent();
    virtual void PostCachedErrorToLogger(const ICachedErrorMessage& message, unsigned int stackId, ErrorLogger::Severity severity);
};

}  // namespace BSScript

class TESObjectREFR {
public:
    uint8_t unk_0000[0xb8];
    TESObjectCELL* pParentCell;
    uint8_t unk_00c0[0x10];
    NiPoint3 location;

    DoorTeleportData* GetTeleport() const;
    TESWorldSpace* GetWorldspace();
};

class TES {
public:
    void PreloadInterior(TESObjectCELL* cell);
    void PreloadWorld(TESWorldSpace* worldSpace, int x, int y, bool flag);

    uint8_t unk_0000[0x58];
    TESObjectCELL* pInteriorCell;
};

namespace GameScript {
void LogFormError(const TESForm* form, const char* message, BSScript::IVirtualMachine* vm, unsigned int stackId, BSScript::ErrorLogger::Severity severity);
}

extern TES* tes;

static int CellCoord(float value)
{
    float truncated = (float)(int)value;
    if (!(value - truncated >= 0.0f)) {
        truncated -= 1.0f;
    }
    return (int)truncated >> 12;
}

namespace GameScript {
namespace {
void mem_ObjectReference_PreloadTargetArea(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apSelf) throw()
{
    DoorTeleportData* ptel = apSelf->GetTeleport();
    TESObjectCELL* ppreloadint;
    if (ptel) {
        ppreloadint = ptel->GetTeleportCell();
    } else {
        ppreloadint = apSelf->pParentCell;
    }
    if (ppreloadint && (ppreloadint->flags & 1)) {
        tes->PreloadInterior(ppreloadint);
        return;
    }
    if (tes->pInteriorCell) {
        TESWorldSpace* pworld = 0;
        int icellx = 0;
        int icelly = 0;
        if (ptel) {
            pworld = ptel->GetTeleportWorldSpace();
        }
        if (ptel && pworld) {
            icellx = CellCoord(ptel->GetTeleportPosition().x);
            icelly = CellCoord(ptel->GetTeleportPosition().y);
        } else {
            pworld = apSelf->GetWorldspace();
            icellx = CellCoord(apSelf->location.x);
            icelly = CellCoord(apSelf->location.y);
        }
        if (pworld) {
            tes->PreloadWorld(pworld, icellx, icelly, false);
        } else {
            GameScript::LogFormError((const TESForm*)apSelf, "Could not find a valid worldspace to preload.", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
        }
    } else {
        BSScript::Internal::CachedErrorMessageImpl<const char*> error("PreloadTargetArea called for exterior while player is not in an interior");
        apVM->PostCachedErrorToLogger(error, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
}
}
}
