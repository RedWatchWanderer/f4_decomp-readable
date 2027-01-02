#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "TESForm.h"
#include "BSTSingletonImplicit.h"
#include "BSFixedString.h"
class ActionQueue;
class ActorState;
class BGSActionData;
class BGSAnimationSequencer;

// src: PC_PDB_2019 0x140e86640 (Game/AI/AIProcess_MiddleHigh.cpp)

class BGSAction;


// src: PC_PDB_2019 (ActionInput)
class ActionInput
{
public:
    enum ACTIONPRIORITY
    {
        ACTIONPRIORITY_TRY_NOW = 2
    };

    // src: PC_PDB_2019 (ActionInput::Data)
    struct Data
    {
        union
        {
            float fData;
            int iData;
            unsigned int uiData;
        };
    };

    virtual ~ActionInput();
    virtual ActorState* GetActorState() const;
    virtual ActionQueue* GetActionQueue() const;
    virtual BGSAnimationSequencer* GetAnimationSequencer() const;

protected:
    ActionInput(ACTIONPRIORITY aePriority, TESObjectREFR* apSource, BGSAction* apAction, TESObjectREFR* apTarget, Data aData);

    TESObjectREFR* spRef;         // 08
    TESObjectREFR* spTargetRef;         // 10
    BGSAction* pAction;             // 18
    ACTIONPRIORITY ePriority;       // 20
    Data ActionData;                     // 24
};

// Reasoned: the animation events and sequence an action resolved to, as a second base without a vtable.
class TESIdleForm;
class ActionOutput
{
public:
    ActionOutput() : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}

    BSFixedString AnimEvent;         // 00
    BSFixedString TargetAnimEvent;   // 08
    unsigned int iResult;              // 10
    TESIdleForm* pSequence;                    // 18
    TESIdleForm* pAnimObjIdle;                    // 20
    unsigned int uiSequenceIndex;       // 28
};

// src: RTTI (BGSActionData)
class BGSActionData : public ActionInput, public ActionOutput
{
public:
    BGSActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apSource, BGSAction* apAction, TESObjectREFR* apTarget, Data aData) :
        ActionInput(aePriority, apSource, apAction, apTarget, aData)
    {
    }
    virtual ~BGSActionData() {}
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt();
};

// src: PC_PDB_2019 (TESActionData)
class TESActionData : public BGSActionData
{
public:
    TESActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apSource, BGSAction* apAction, TESObjectREFR* apTarget, Data aData) :
        BGSActionData(aePriority, apSource, apAction, apTarget, aData),
        uiFlags(0)
    {
    }
    virtual ~TESActionData() {}
    virtual ActorState* GetActorState() const;
    virtual ActionQueue* GetActionQueue() const;
    virtual BGSAnimationSequencer* GetAnimationSequencer() const;
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt();

    unsigned int uiFlags;   // 58
};

// src: PC_PDB_2019 (BGSDefaultObjectManager, reduced)
class BGSDefaultObjectManager
{
public:
    char m_base[0x360];         // 000
    BGSAction* pActionGetUp;    // 360 the default object "ActionGetUp"
};


namespace
{
    void DoGetUpAction(Actor& arActor) throw();
}

// src: PC_PDB_2019 (PlayerCamera)
class PlayerCamera
{
    friend void ::DoGetUpAction(Actor& arActor) throw();

    bool QCameraEquals(unsigned int auiCameraState) const;
};

// src: PC_PDB_2019 (VATS)
class VATS
{
public:
    void SetMagicTimeSlowdown(float afFirstPersonScale, float afThirdPersonScale);
};

extern Actor* TESObjectREFR_pPlayerRefr;            // PlayerCharacter singleton
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;     // PlayerCamera::pinstanceS
extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;             // VATS::pinstanceS

namespace
{
    void DoGetUpAction(Actor& arActor) throw()
    {
        BGSDefaultObjectManager& kDefaults = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance();
        ActionInput::Data kData;
        kData.fData = 0.0f;
        TESActionData getUpAction(ActionInput::ACTIONPRIORITY_TRY_NOW, (TESObjectREFR*)&arActor, kDefaults.pActionGetUp, 0, kData);
        getUpAction.DoIt();
        if (&arActor == TESObjectREFR_pPlayerRefr && BSTSingletonSDMBase_pinstanceS_PlayerCamera->QCameraEquals(11))
            BSTSingletonSDMBase_pinstanceS_VATS->SetMagicTimeSlowdown(0.0f, 0.0f);
    }
}
