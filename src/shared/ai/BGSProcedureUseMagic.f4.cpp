// Functions of shared/ai/BGSProcedureUseMagic in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "shared/HandleManager.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "types/BGSAction.h"
#include "BSReadWriteLock.h"
#include "enums/BSContainer.h"
#include "enums/MagicSystem.h"
#include "enums/PACK_TARG_TYPE.h"

// @f4 0x14070bc90  shared/ai/BGSProcedureUseMagic.cpp:281
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BGSProcedureUseMagic_ProcessHigh {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

// Combat caster/attack step for one actor: picks the item to use, equips it, then runs the attack phase machine
// (draw, aim, fire, cooldown, reload) and finally refreshes the process target.

struct NiRefObject
{
    virtual void V00();
    virtual void DeleteThis();
    uint32_t m_uiRefCount;

    void IncRef() { _InterlockedIncrement((long*)&m_uiRefCount); }
    void DecRef()
    {
        if ((((uint32_t)_InterlockedExchangeAdd((long*)&m_uiRefCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESObjectREFR;

class BGSEquipSlot
{
public:
    uint8_t unk00[0x20];
    BGSEquipSlot** ParentSlotA_pBuffer;
    uint8_t unk28[8];
    uint32_t ParentSlotA_iSize;
};

class BGSEquipType
{
public:
    virtual void H000(); virtual void H001(); virtual void H002(); virtual void H003(); virtual void H004(); virtual void H005(); virtual void H006();
    virtual BGSEquipSlot* GetList(int index);
};

class MagicItem;
class MagicCaster
{
public:
    bool CastSpell(MagicItem*, TESObjectREFR*, bool);
public:
    void InterruptCast(bool force);
    virtual void E000(); virtual void E001(); virtual void E002(); virtual void E003(); virtual void E004(); virtual void E005(); virtual void E006(); virtual void E007(); virtual void E008(); virtual void E009(); virtual void E010(); virtual void E011();
    virtual void E012(); virtual void E013(); virtual void E014(); virtual void E015(); virtual void E016(); virtual void E017(); virtual void E018(); virtual void E019();
    virtual void SetSkipCheckCast();
    virtual void E021();
    virtual int GetCastingSource();
    virtual void E023();
    virtual void SetDualCasting(bool drawn);
    uint8_t unk08[0x20];
    MagicItem* pCurrentSpell;
    int32_t eState;
};

class MagicItem
{
public:
    virtual void R000(); virtual void R001(); virtual void R002(); virtual void R003(); virtual void R004(); virtual void R005(); virtual void R006(); virtual void R007(); virtual void R008(); virtual void R009(); virtual void R010(); virtual void R011();
    virtual void R012(); virtual void R013(); virtual void R014(); virtual void R015(); virtual void R016(); virtual void R017(); virtual void R018(); virtual void R019(); virtual void R020(); virtual void R021(); virtual void R022(); virtual void R023();
    virtual void R024(); virtual void R025(); virtual void R026(); virtual void R027(); virtual void R028(); virtual void R029(); virtual void R030(); virtual void R031(); virtual void R032(); virtual void R033(); virtual void R034(); virtual void R035();
    virtual void R036(); virtual void R037(); virtual void R038(); virtual void R039(); virtual void R040(); virtual void R041(); virtual void R042(); virtual void R043(); virtual void R044(); virtual void R045(); virtual void R046(); virtual void R047();
    virtual bool IsUsable();
    virtual void R049(); virtual void R050(); virtual void R051(); virtual void R052(); virtual void R053(); virtual void R054(); virtual void R055(); virtual void R056(); virtual void R057(); virtual void R058(); virtual void R059(); virtual void R060();
    virtual void R061(); virtual void R062(); virtual void R063(); virtual void R064(); virtual void R065(); virtual void R066(); virtual void R067(); virtual void R068(); virtual void R069(); virtual void R070(); virtual void R071(); virtual void R072();
    virtual void R073(); virtual void R074(); virtual void R075(); virtual void R076(); virtual void R077(); virtual void R078(); virtual void R079(); virtual void R080(); virtual void R081(); virtual void R082(); virtual void R083(); virtual void R084();
    virtual void R085(); virtual void R086(); virtual void R087(); virtual void R088(); virtual void R089(); virtual void R090(); virtual void R091(); virtual void R092(); virtual void R093(); virtual void R094(); virtual void R095(); virtual void R096();
    virtual void R097(); virtual void R098(); virtual void R099(); virtual void R100(); virtual void R101(); virtual void R102();
    virtual int GetSpellType();
    virtual void R104();
    virtual int GetFireMode();
    virtual void R106(); virtual void R107(); virtual void R108(); virtual void R109(); virtual void R110(); virtual void R111(); virtual void R112(); virtual void R113(); virtual void R114(); virtual void R115(); virtual void R116(); virtual void R117();
    virtual void R118(); virtual void R119();
    virtual float GetDrawTime();
    virtual void R121(); virtual void R122();
    virtual bool IsThrown();
    unsigned char unk08[0xc8];
};

class SpellItem : public MagicItem
{
public:
    BGSEquipType holder;
};

class TESObjectREFR
{
public:
    virtual void R000(); virtual void R001(); virtual void R002(); virtual void R003(); virtual void R004(); virtual void R005(); virtual void R006(); virtual void R007(); virtual void R008(); virtual void R009(); virtual void R010(); virtual void R011();
    virtual void R012(); virtual void R013(); virtual void R014(); virtual void R015(); virtual void R016(); virtual void R017(); virtual void R018(); virtual void R019(); virtual void R020(); virtual void R021(); virtual void R022(); virtual void R023();
    virtual void R024(); virtual void R025(); virtual void R026(); virtual void R027(); virtual void R028(); virtual void R029(); virtual void R030(); virtual void R031(); virtual void R032(); virtual void R033(); virtual void R034(); virtual void R035();
    virtual void R036(); virtual void R037(); virtual void R038(); virtual void R039(); virtual void R040(); virtual void R041(); virtual void R042(); virtual void R043(); virtual void R044(); virtual void R045(); virtual void R046(); virtual void R047();
    virtual bool IsUsable();
    virtual void R049(); virtual void R050(); virtual void R051(); virtual void R052(); virtual void R053(); virtual void R054(); virtual void R055(); virtual void R056(); virtual void R057(); virtual void R058(); virtual void R059(); virtual void R060();
    virtual void R061(); virtual void R062(); virtual void R063(); virtual void R064(); virtual void R065(); virtual void R066(); virtual void R067(); virtual void R068(); virtual void R069(); virtual void R070(); virtual void R071(); virtual void R072();
    virtual void R073(); virtual void R074(); virtual void R075(); virtual void R076(); virtual void R077(); virtual void R078(); virtual void R079(); virtual void R080(); virtual void R081(); virtual void R082(); virtual void R083(); virtual void R084();
    virtual void R085(); virtual void R086(); virtual void R087(); virtual void R088(); virtual void R089(); virtual void R090(); virtual void R091(); virtual void R092(); virtual void R093(); virtual void R094(); virtual void R095(); virtual void R096();
    virtual void R097(); virtual void R098(); virtual void R099(); virtual void R100(); virtual void R101(); virtual void R102();
    virtual void R103();
    virtual void R104();
    virtual void R105();
    virtual void R106(); virtual void R107(); virtual void R108(); virtual void R109(); virtual void R110(); virtual void R111(); virtual void R112(); virtual void R113(); virtual void R114(); virtual void R115(); virtual void R116(); virtual void R117();
    virtual void R118(); virtual void R119();
    virtual void R120();
    virtual void R121(); virtual void R122();
    virtual void R123();
    uint8_t unk08[0x12];
    uint8_t formType;
    uint8_t unk1b[5];
    NiRefObject handleRef;

    void IncRefCount() { handleRef.IncRef(); }
    void DecRefCount() { handleRef.DecRef(); }

    uint8_t unk30[0xa0];
    NiPoint3 location;
    uint32_t unkdC;
    MagicItem* baseObject;
};

struct ActorState
{
    virtual void S000(); virtual void S001(); virtual void S002(); virtual void S003(); virtual void S004(); virtual void S005(); virtual void S006(); virtual void S007(); virtual void S008(); virtual void S009(); virtual void S010(); virtual void S011();
    virtual void S012(); virtual void S013(); virtual void S014(); virtual void S015(); virtual void S016(); virtual void S017(); virtual void S018(); virtual void S019(); virtual void S020(); virtual void S021(); virtual void S022(); virtual void S023();
    virtual void S024(); virtual void S025(); virtual void S026(); virtual void S027(); virtual void S028(); virtual void S029(); virtual void S030(); virtual void S031(); virtual void S032(); virtual void S033(); virtual void S034(); virtual void S035();
    virtual int GetLifeState();
    uint32_t unk08;
    uint32_t bReanimating : 1; uint32_t nWeaponState : 3; uint32_t unkFlags : 28;
};

struct InventoryEntry
{
    void* pObject;
    void* spStackData;
};

struct EntryIterator
{
    EntryIterator(InventoryEntry* p) : ptr(p) {}
    bool operator!=(const EntryIterator& spTargetRef) const { return ptr != spTargetRef.ptr; }
    void operator++() { ++ptr; }
    InventoryEntry* ptr;
};

struct BGSInventoryList
{
    uint8_t unk00[0x58];
    struct InventoryEntry* DataA_pBuffer;
    uint8_t unk60[8];
    uint32_t DataA_iSize;
    uint8_t unk6c[0xc];
    uint8_t RWLock[8];
};

class AIProcess;

class Actor;
inline Actor* TESObjectREFR_AsActor(TESObjectREFR* r) { return r->formType == 0x41 ? (Actor*)r : 0; }
class Actor : public TESObjectREFR
{
public:
    MagicCaster* GetMagicCaster(const BGSEquipSlot* slot);
    void SetLookAtTarget(const NiPoint3& position, float speed, float scale, float hold);
    virtual MagicCaster* GetEquipped(int pSlot);
    virtual void A125(); virtual void A126(); virtual void A127(); virtual void A128(); virtual void A129(); virtual void A130(); virtual void A131(); virtual void A132(); virtual void A133(); virtual void A134(); virtual void A135(); virtual void A136();
    virtual void A137(); virtual void A138(); virtual void A139(); virtual void A140(); virtual void A141(); virtual void A142(); virtual void A143(); virtual void A144(); virtual void A145(); virtual void A146(); virtual void A147(); virtual void A148();
    virtual void A149(); virtual void A150(); virtual void A151(); virtual void A152(); virtual void A153(); virtual void A154(); virtual void A155(); virtual void A156(); virtual void A157(); virtual void A158(); virtual void A159(); virtual void A160();
    virtual void A161(); virtual void A162(); virtual void A163(); virtual void A164(); virtual void A165(); virtual void A166(); virtual void A167(); virtual void A168(); virtual void A169(); virtual void A170(); virtual void A171(); virtual void A172();
    virtual void A173(); virtual void A174(); virtual void A175(); virtual void A176(); virtual void A177(); virtual void A178(); virtual void A179(); virtual void A180(); virtual void A181(); virtual void A182(); virtual void A183(); virtual void A184();
    virtual void A185(); virtual void A186(); virtual void A187(); virtual void A188(); virtual void A189(); virtual void A190(); virtual void A191(); virtual void A192(); virtual void A193(); virtual void A194(); virtual void A195(); virtual void A196();
    virtual void A197(); virtual void A198(); virtual void A199(); virtual void A200();
    virtual void SetAlert(bool alert);
    virtual void A202(); virtual void A203(); virtual void A204(); virtual void A205(); virtual void A206(); virtual void A207(); virtual void A208(); virtual void A209(); virtual void A210(); virtual void A211(); virtual void A212(); virtual void A213();
    virtual void A214(); virtual void A215(); virtual void A216(); virtual void A217(); virtual void A218(); virtual void A219(); virtual void A220(); virtual void A221(); virtual void A222(); virtual void A223(); virtual void A224(); virtual void A225();
    virtual void A226(); virtual void A227(); virtual void A228(); virtual void A229(); virtual void A230(); virtual void A231(); virtual void A232(); virtual void A233(); virtual void A234(); virtual void A235(); virtual void A236(); virtual void A237();
    virtual void A238(); virtual void A239(); virtual void A240(); virtual void A241(); virtual void A242(); virtual void A243(); virtual void A244(); virtual void A245(); virtual void A246(); virtual void A247(); virtual void A248();
    virtual void ResetCombat();
    uint8_t unke8[0x10];
    BGSInventoryList* inventory;
    uint8_t unk100[0x28];
    ActorState state;
    uint8_t unk138[0x1c8];
    AIProcess* pProcess;
};

class ITargetCheck
{
public:
    virtual void C000(); virtual void C001(); virtual void C002();
    virtual bool IsHostile(TESObjectREFR* apRef);
    virtual void C004();
    virtual bool CanSee(TESObjectREFR* apRef);
};

class IAIWorldLocation
{
public:
    virtual void G000(); virtual void G001(); virtual void G002(); virtual bool IsValidFor(TESObjectREFR* apRef); virtual void G004(); virtual bool IsReached(TESObjectREFR* apRef); virtual void G006(); virtual void G007(); virtual void G008(); virtual void G009(); virtual void G010(); virtual void G011();
    virtual void G012(); virtual void G013(); virtual void G014(); virtual void G015(); virtual void G016(); virtual void G017(); virtual void G018();
    virtual bool IsReady();
};

struct ProcedureParam
{
    uint8_t unk00[8];
    uint8_t flags;
    uint8_t unk09[7];
    union {
        float value;
        void* object;
    };
};

struct AITargetContext
{
    Actor* rUser;
    void* pQuest;
};

class PickerBase
{
public:
    virtual void V00();
};

class Picker : public PickerBase, public ProcedureParam
{
public:
    virtual void P001(); virtual void P002(); virtual void P003();
    virtual uint32_t* Pick(uint32_t* out, AITargetContext* pair);
    virtual void P005(); virtual void P006(); virtual void P007();
    virtual bool HasMore();
    virtual void Advance();
};

class TESQuest;
struct BGSProcessParams
{
    Actor* pActor;
    TESQuest* source;
    void* key;
    uint8_t pAction[0x10];
    float delta;
};

class AttackAction;

struct UseMagicExecState
{
    uint8_t unk00[0x10];
    int32_t state;
    int32_t phase;
    int32_t failure;
    uint8_t unk1c[4];
    IAIWorldLocation* pLocation;
    ITargetCheck* sight;
    AttackAction* action;
    MagicItem* item;
    int32_t itemKind;
    uint32_t level;
    uint32_t targetHandle;
    int32_t slot;
    int16_t shots;
    uint8_t unk52[2];
    float timer;
};

class BGSProcessContext
{
public:
    BGSProcessParams& rParams;
    UseMagicExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

class BGSProcedureUseMagic
{
public:
    virtual void B000(); virtual void B001(); virtual void B002(); virtual void B003(); virtual void B004(); virtual void B005(); virtual void B006(); virtual void B007(); virtual void B008();
    virtual void Reset(BGSProcessContext& arContext) const;
    uint64_t parameters;
protected:
    void ProcessHigh(BGSProcessContext& arContext) const;
};

struct GetObjectbyPackObjTypeFunctor
{
    int32_t ePackObjType;
    MagicItem* pFoundObj;
    int32_t uiCount;
};

struct ActionValue
{
    virtual void V000();
    virtual AttackAction* Create();
};

struct BSTScatterTableEntry
{
    void* Key;
    ActionValue* Value;
    BSTScatterTableEntry* pNext;
};

struct BSTFactoryManager
{
    uint8_t unk00[0xc];
    uint32_t Factories_uiSize;
    uint8_t spTargetRef_m_pObject[8];
    BSTScatterTableEntry* Factories_pTerminator;
    uint8_t unk20[0x1800];
    BSTScatterTableEntry* Factories_pTable;
};

struct HashKey
{
    uint32_t hash;
};

struct NiObject
{
    virtual void Destroy(uint32_t flags);
    uint32_t refCount;
};

class BGSObjectInstance
{
public:
    ~BGSObjectInstance()
    {
        NiObject* h = holder;
        if (h && _InterlockedDecrement((long*)&h->refCount) == 0)
            h->Destroy(1);
    }
    MagicItem* pObject;
    NiObject* holder;
};

enum ACTOR_LOS_LOCATION { kAimLocation = 3 };
class AIProcess
{
public:
    MagicItem* GetCurrentPackageSpell();
    void SetProcedureHeadTrackTarget(Actor*, TESObjectREFR*);
    bool AimAtTarget(Actor* actor, TESObjectREFR* target, bool flag, float range, ACTOR_LOS_LOCATION mode);
    BGSObjectInstance GetEquippedItem(const BGSEquipSlot* apSlot) const;
};

struct RefPtr
{
    MagicItem* pObject;
    NiObject* holder;
    void Release()
    {
        NiObject* h = holder;
        if (h && _InterlockedDecrement((long*)&h->refCount) == 0)
            h->Destroy(1);
    }
};

struct InventoryVisitor
{
    void* ritem;
    GetObjectbyPackObjTypeFunctor* arFunctor;
};

struct CoverVisit
{
    Actor* ractor;
    NiPointer<TESObjectREFR>* sptarget;
    float* fdistSquaredToTarget;
    UseMagicExecState* rexecState;
};

struct CoverVisitRef
{
    CoverVisit* arFunctor;
};



class ActionInput
{
public:
    enum ACTIONPRIORITY { };
    // Q14: float member with brace zero-init matches the game's 4-byte stack-slot shape
    struct Data { float f; };
    virtual ~ActionInput();
protected:
    ActionInput(ACTIONPRIORITY aePriority, TESObjectREFR* apSource, BGSAction* apAction, TESObjectREFR* apTarget, Data aData);
public:
    uint64_t spRef_m_pObject;
    uint64_t spTargetRef_m_pObject;
    uint64_t pAction;
    uint64_t unk20;
};

class ActionOutput
{
public:
    BSFixedString animEvent;
    BSFixedString targetEvent;
};

class BGSActionData : public ActionInput, public ActionOutput
{
public:
    BGSActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apSource, BGSAction* apAction, TESObjectREFR* apTarget, const Data& aData) : ActionInput(aePriority, apSource, apAction, apTarget, aData), ActionOutput(), iResult(0), uiSequenceIndex(0), uiFlags(0)
    {
        unk40 = _mm_setzero_si128();
    }
    virtual ~BGSActionData() {}
    uint32_t iResult;
    uint8_t unk3c[4];
    __m128i unk40;
    uint32_t uiSequenceIndex;
    uint8_t unk54[4];
    uint32_t uiFlags;
};

class TESActionData : public BGSActionData
{
public:
    TESActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apSource, BGSAction* apAction, TESObjectREFR* apTarget, const Data& aData) : BGSActionData(aePriority, apSource, apAction, apTarget, aData) {}
    virtual ~TESActionData() {}
};

struct ActionGlobals
{
    uint8_t unk00[0x20];
    BGSAction* actions[64];
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern void* BGSTypedItem_TypeName_BGSProcedureTravelExecState;
class ActorEquipManager
{
public:
    bool EquipSpell(Actor*, SpellItem*, const BGSEquipSlot*);
};
extern ActorEquipManager* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;
extern uint8_t* pLoadedReferenceCollection;
extern float fAIUseMagicToleranceDegrees_uValue_str;
extern float DEG_TO_RAD_BGSProcedureUseMagic;
extern float fCombatAngleTolerance_uValue_str;


void AIProcess_SetPickNewIdle(AIProcess* pProcess, bool reset);
void AIProcess_SetDetectAlert(AIProcess* pProcess, bool reset);
void AIProcess_SetProcedureDoesEquip(AIProcess* pProcess, bool reset);
void BGSProcessContext_SetNodeSucceeded(BGSProcessContext* ctx);
void BGSProcessContext_SetNodeFailed(BGSProcessContext* ctx);
ProcedureParam* BGSProcedureBase_ParameterArray_GetParam_2(const void* settings, int id, void* key);
int PackageTarget_GetTargType(void* picker);
MagicItem* PackageTarget_GetTargObject(void* picker);
int PackageTarget_GetTargObjectType(void* picker);
uint32_t* PackageTarget_GetRef(void* picker, uint32_t* out, AITargetContext* pair);
// Q14: mark handle lookup as noalias so cached object loads survive the call as in the game
__declspec(noalias) void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(uint32_t* handle, NiPointer<TESObjectREFR>& out);
void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(uint32_t* handle, NiPointer<TESObjectREFR>& out);
int TESPackage_GetObjectTypeFromForm(MagicItem* item);
uint32_t* TESObjectREFR_GetHandle(Actor* pActor, uint32_t* out);
void AIProcess_SetTarget(AIProcess* pProcess, Actor* pActor, uint32_t* handle);
BSTFactoryManager* BSTSingletonImplicit_QInstance_IProcedureTreeExecState();
void BSCRC32_GenerateCRC_uint64(HashKey* key, void* name, int flags);
void BGSProcedureTravelExecState_Init(AttackAction* action, IAIWorldLocation* location);
void BGSProcedureTravelExecState_Process(AttackAction* action, BGSProcessContext* ctx, int flags);
BGSEquipSlot* Actor_GetMagicEquipSlot(Actor* pActor, int aeCastingSource);
void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);
struct BSReadLockGuard {
    void* pLock;
    BSReadLockGuard(void* p) : pLock(p) { BSReadWriteLock_LockForRead(pLock); }
    ~BSReadLockGuard() { if (pLock) BSReadWriteLock_UnlockRead(pLock); }
};
int GetObjectbyPackObjTypeFunctor_operator_call(GetObjectbyPackObjTypeFunctor* query, InventoryEntry* entry);
void* TESObjectREFR_HasContainer(Actor* pActor);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_53eb7f7a(void* inventory, InventoryVisitor* visitor);
void Actor_FindASpellToUse(Actor* pActor, int kind, bool bDual, int* failure);

void BGSObjectInstance_ctor_TESForm(RefPtr* out, MagicItem* item, int flags);
bool ActorEquipManager_EquipObject(void* manager, Actor* pActor, RefPtr* item, void* slot, int count, BGSEquipSlot* pSlot, bool a, bool b, bool c, bool d, bool e);

float TESObjectREFR_GetDistanceSqFromReference(Actor* pActor, TESObjectREFR* target, int a, int b, bool c);
void BSTScatterTableBase_ForEachImpl_lambda_fcf1201d(void* list, CoverVisitRef* visit);
bool Actor_DualCastSpell(Actor* pActor, TESObjectREFR* target);

float BSRandom_Float(float low, float high);

ActionGlobals* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
bool TESActionData_DoIt(TESActionData* actionData);

void Actor_ClearLookAtTarget(Actor* pActor);

// Q14: our own helper for the random hold/pause time between two procedure parameters (order of the swap as in the game)
static inline float RandomRange(float low, float high)
{
    if (low > high) {
        float swap = high;
        high = low;
        low = swap;
    }
    float value = BSRandom_Float(low, high);
    float result = 0.5f;
    if (value >= result)
        result = value;
    return result;
}

// src: PC_PDB_2019 0x14070bc90
void BGSProcedureUseMagic::ProcessHigh(BGSProcessContext& arContext) const
{
    Actor* ractor = arContext.rParams.pActor;
    bool bDualCast = false;
    AIProcess* pproc = ractor->pProcess;
    NiPointer<TESObjectREFR> sptarget;
    if (!pproc)
        return;
    UseMagicExecState* pExecState = &arContext.rExecState;
    uint32_t handle1;
    uint32_t handle2;
    uint32_t handle3;
    uint32_t handle4;
    InventoryVisitor visitor;
    RefPtr spmagicItemRef;
    AITargetContext targetContext;
    if (pExecState->phase != 4 && pExecState->state != 0)
        AIProcess_SetPickNewIdle(pproc, false);
    AIProcess_SetDetectAlert(pproc, true);
    AIProcess_SetProcedureDoesEquip(pproc, true);
    int furnState = ractor->state.GetLifeState();
    if (furnState == 3 || furnState == 7) {
        ractor->ResetCombat();
        goto finish;
    }
    {
        void* ppackData = arContext.rParams.key;
        IAIWorldLocation* pLocation = pExecState->pLocation;
        if (!pLocation || !pLocation->IsReady()) {
            Reset(arContext);
            pLocation = pExecState->pLocation;
        }
        if (!pLocation || !pLocation->IsReady()) {
            BGSProcessContext_SetNodeFailed(&arContext);
            goto finish;
        }
        if (pExecState->shots <= 0 && (pExecState->phase != 4 || pExecState->timer <= 0.0f)) {
            BGSProcessContext_SetNodeSucceeded(&arContext);
            goto finish;
        }
        if (!pExecState->item) {
            if (!pExecState->itemKind) {
                void* ptargetMagic = BGSProcedureBase_ParameterArray_GetParam_2(&parameters, 1, ppackData)->object;
                MagicItem* item = 0;
                switch (PackageTarget_GetTargType(ptargetMagic)) {
                case PTT_OBJECT: {
                    MagicItem* p = PackageTarget_GetTargObject(ptargetMagic);
                    if (p && p->IsUsable())
                        item = p;
                    else
                        goto picked;
                    break;
                }
                case PTT_TYPE:
                    pExecState->item = 0;
                    pExecState->itemKind = PackageTarget_GetTargObjectType(ptargetMagic);
                    goto picked;
                default: {
                    targetContext.pQuest = arContext.rParams.source;
                    targetContext.rUser = ractor;
                    uint32_t* h = PackageTarget_GetRef(ptargetMagic, &handle1, &targetContext);
                    NiPointer<TESObjectREFR> spRef;
                    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(h, spRef);
                    if (spRef) {
                        TESObjectREFR* r = spRef;
                        if (r->IsUsable())
                            item = r->baseObject;
                    }
                    break;
                }
                }
                if (item) {
                    pExecState->item = item;
                    pExecState->itemKind = TESPackage_GetObjectTypeFromForm(item);
                }
            picked:;
            }
            if (!pExecState->item && !pExecState->itemKind) {
                BGSProcessContext_SetNodeFailed(&arContext);
                goto finish;
            }
        }

        const void* settings;
        BGSEquipSlot* pRightSlot;
        BGSEquipSlot* pLeftSlot;
        uint8_t bCanFallback;
        NiPointer<TESObjectREFR> spTargetRef;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&pExecState->targetHandle, spTargetRef);
        if (!spTargetRef) {
            AITargetContext targContext;
            targContext.pQuest = arContext.rParams.source;
            targContext.rUser = ractor;
            Picker* picker = static_cast<Picker*>(BGSProcedureBase_ParameterArray_GetParam_2(&parameters, 2, ppackData));
            pExecState->level = *TESObjectREFR_GetHandle(ractor, &handle2);
            pExecState->targetHandle = *picker->Pick(&handle4, &targContext);
            while (pExecState->targetHandle == BSUntypedPointerHandle_21_5_hNull && picker->HasMore()) {
                picker->Advance();
                pExecState->targetHandle = *picker->Pick(&handle3, &targContext);
            }
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&pExecState->targetHandle, spTargetRef);
            if (!spTargetRef) {
                BGSProcessContext_SetNodeFailed(&arContext);
                goto done_early;
            }
        }
        {
            uint32_t handle = pExecState->targetHandle;
            AIProcess_SetTarget(pproc, ractor, &handle);
        }
        if (pLocation->IsValidFor(ractor) && pLocation->IsValidFor(spTargetRef) && spTargetRef) {
            sptarget = spTargetRef;
        }
        if (pLocation->IsReached(ractor)) {
            pExecState->state = 3;
        } else {
            if (!pExecState->action) {
                AttackAction* actionData = 0;
                BSTFactoryManager* table = BSTSingletonImplicit_QInstance_IProcedureTreeExecState();
                HashKey hashKey;
                BSCRC32_GenerateCRC_uint64(&hashKey, BGSTypedItem_TypeName_BGSProcedureTravelExecState, 0);
                if (table->Factories_pTable) {
                    BSTScatterTableEntry* entry = &table->Factories_pTable[(table->Factories_uiSize - 1) & hashKey.hash];
                    if (entry && entry->pNext) {
                        // Q14: keep explicit found temporary so loop-exit null check matches the game
                        BSTScatterTableEntry* found = 0;
                        do {
                            if (entry->Key == BGSTypedItem_TypeName_BGSProcedureTravelExecState) { found = entry; break; }
                            entry = entry->pNext;
                        } while (entry && entry != table->Factories_pTerminator);
                        entry = found;
                        if (entry && entry->Value)
                            actionData = entry->Value->Create();
                    }
                }
                pExecState->action = actionData;
                BGSProcedureTravelExecState_Init(actionData, pLocation);
            }
            if (pExecState->action)
                BGSProcedureTravelExecState_Process(pExecState->action, &arContext, 0);
            pExecState->state = 0;
        }

        settings = &parameters;
        {
            void* ammoKey = arContext.rParams.key;
            ProcedureParam* ammo = BGSProcedureBase_ParameterArray_GetParam_2(settings, 10, ammoKey);
            bDualCast = ammo ? ((ammo->flags >> 1) & 1) != 0 : false;
        }
        pRightSlot = Actor_GetMagicEquipSlot(ractor, MagicSystem::RIGHT_HAND);
        pLeftSlot = Actor_GetMagicEquipSlot(ractor, MagicSystem::LEFT_HAND);
        bCanFallback = 1;
        if (!pExecState->item) {
            int kind = pExecState->itemKind;
            if ((uint32_t)(kind - 0x15) > 3) { bCanFallback = 0; } else {
                GetObjectbyPackObjTypeFunctor findObj;
                findObj.ePackObjType = kind;
                findObj.pFoundObj = 0;
                findObj.uiCount = 0;
                BGSInventoryList* inventory = ractor->inventory;
                if (inventory) {
                    BSReadLockGuard guard(inventory->RWLock);
                    EntryIterator it(inventory->DataA_iSize == 0 ? 0 : inventory->DataA_pBuffer);
                    EntryIterator end(inventory->DataA_iSize == 0 ? 0 : inventory->DataA_pBuffer + inventory->DataA_iSize);
                    for (; it != end; ++it) {
                        if (GetObjectbyPackObjTypeFunctor_operator_call(&findObj, it.ptr) != BSContainer::Continue)
                            break;
                    }
                } else {
                    void* container = TESObjectREFR_HasContainer(ractor);
                    if (container) {
                        visitor.ritem = BGSInventoryItem_GetScratchItem();
                        visitor.arFunctor = &findObj;
                        TESContainer_ForEachContainerObject_lambda_53eb7f7a(container, &visitor);
                    }
                }
                MagicItem* found = findObj.pFoundObj;
                if (found && found->IsUsable()) {
                    pExecState->item = found;
                } else {
                    int ereason = MagicSystem::NOCAST_OK;
                    Actor_FindASpellToUse(ractor, kind, bDualCast, &ereason);
                    pExecState->item = pproc->GetCurrentPackageSpell();
                    if (!pExecState->item || ereason)
                        pExecState->failure = ereason;
                }
            }
        }

        {
            int iActionIndex = 0x27;
            MagicItem* item = pExecState->item;
            bool bEquipped = false;
            MagicCaster* pCaster = 0;
            if (item) {
                int type = item->GetSpellType();
                BGSEquipSlot* pSlot = pRightSlot;
                SpellItem* pSpell = 0;
                bool unarmed = type == 0;
                if (!unarmed && type != 13) {
                    bDualCast = false;
                    pCaster = ractor->GetMagicCaster(pRightSlot);
                } else {
                    pSpell = static_cast<SpellItem*>(pExecState->item);
                    if (bDualCast && (!unarmed || pSpell->holder.GetList(0)->ParentSlotA_iSize <= 1)) {
                        bDualCast = false;
                    }
                    if (pSpell->holder.GetList(0) == pLeftSlot) {
                        pSlot = pLeftSlot;
                        iActionIndex = 0x23;
                    } else if (bDualCast) {
                        iActionIndex = 0x23;
                    }
                    if (bDualCast)
                        pCaster = ractor->GetEquipped(0);
                    else
                        pCaster = ractor->GetMagicCaster(pSlot);
                }
                pExecState->slot = pCaster->GetCastingSource();
                pCaster->SetDualCasting(bDualCast);
                if (bDualCast) {
                    MagicItem* current = pExecState->item;
                    bEquipped = current == pproc->GetEquippedItem(pLeftSlot).pObject;
                    current = pExecState->item;
                    bool bEquippedRight = current == pproc->GetEquippedItem(pRightSlot).pObject;
                    if (bEquipped)
                        goto equipped;
                    if (!bEquippedRight) {
                        bEquipped = false;
                    } else {
                        iActionIndex = 0x27;
                        goto equipped;
                    }
                } else {
                    MagicItem* current = pExecState->item;
                    bEquipped = current == pproc->GetEquippedItem(pSlot).pObject;
                    if (bEquipped)
                        goto equipped;
                }
                {
                    bool bequipSucceeded = true;
                    if (pSpell) {
                        if (bDualCast) {
                            if (pSpell->IsThrown()) {
                                bequipSucceeded = BSTSingletonSDMBase_pinstanceS_ActorEquipManager->EquipSpell(ractor, pSpell, 0);
                            } else {
                                BGSEquipSlot* list = pSpell->holder.GetList(0);
                                for (uint32_t i = 0; i < list->ParentSlotA_iSize; ++i) {
                                    BGSEquipSlot* s = list->ParentSlotA_pBuffer[i];
                                    if (!BSTSingletonSDMBase_pinstanceS_ActorEquipManager->EquipSpell(ractor, pSpell, s))
                                        bequipSucceeded = false;
                                }
                            }
                        } else {
                            bequipSucceeded = BSTSingletonSDMBase_pinstanceS_ActorEquipManager->EquipSpell(ractor, pSpell, pSlot);
                        }
                    } else {
                        BGSObjectInstance_ctor_TESForm(&spmagicItemRef, pExecState->item, 0);
                        bequipSucceeded = ActorEquipManager_EquipObject(BSTSingletonSDMBase_pinstanceS_ActorEquipManager, ractor, &spmagicItemRef, 0, 1, pRightSlot, true, false, true, false, false);
                        spmagicItemRef.Release();
                    }
                    if (bequipSucceeded)
                        pExecState->phase = 1;
                }
            }
            if (!bEquipped) {
                if (!bCanFallback)
                    BGSProcessContext_SetNodeFailed(&arContext);
                else
                    pExecState->phase = 1;
                goto done;
            }
            equipped:;

            if ((int)ractor->state.nWeaponState < 3) {
                ractor->SetAlert(true);
                goto done_early;
            }
            // Q14: empty if arm preserves the cold-branch layout for phase = 0
            if (pExecState->item) {
            } else {
                pExecState->phase = 0;
                goto done_early;
            }
            uint8_t bholdFire = (BGSProcedureBase_ParameterArray_GetParam_2(settings, 3, ppackData)->flags >> 1) & 1;
            if (pExecState->sight && !pExecState->sight->CanSee(spTargetRef))
                pExecState->state = 1;
            if (sptarget && sptarget != ractor) {
                if (!pproc->AimAtTarget(ractor, spTargetRef, 0, DEG_TO_RAD_BGSProcedureUseMagic * fAIUseMagicToleranceDegrees_uValue_str, kAimLocation))
                    pExecState->state = 2;
            }
            if (bholdFire) {
                float fdistSquaredToTarget = TESObjectREFR_GetDistanceSqFromReference(ractor, spTargetRef, 0, 0, true);
                uint8_t* lock = pLoadedReferenceCollection + 0xe0;
                CoverVisit visit;
                visit.ractor = ractor;
                visit.sptarget = &spTargetRef;
                visit.fdistSquaredToTarget = &fdistSquaredToTarget;
                visit.rexecState = pExecState;
                BSReadLockGuard guard(lock);
                CoverVisitRef visitRef;
                visitRef.arFunctor = &visit;
                BSTScatterTableBase_ForEachImpl_lambda_fcf1201d(lock + 0x10, &visitRef);
            }

            switch (pExecState->phase) {
            case 1:
                if ((int)ractor->state.nWeaponState >= 3)
                    pExecState->phase = 2;
                else
                    ractor->SetAlert(true);
                break;
            case 2:
                if (pExecState->state != 3)
                    break;
                pExecState->failure = 0;
                if (spTargetRef) {
                    bool bresult;
                    if (bDualCast) {
                        bresult = Actor_DualCastSpell(ractor, spTargetRef);
                    } else {
                        pCaster->SetSkipCheckCast();
                        bresult = pCaster->CastSpell(pExecState->item, spTargetRef, false);
                    }
                    if (bresult) {
                        pExecState->timer = pExecState->item->GetDrawTime();
                        ProcedureParam* low = BGSProcedureBase_ParameterArray_GetParam_2(settings, 4, ppackData);
                        ProcedureParam* high = BGSProcedureBase_ParameterArray_GetParam_2(settings, 5, ppackData);
                        float wait = RandomRange(high->value, low->value);
                        pExecState->phase = 3;
                        pExecState->timer = wait + pExecState->timer;
                        break;
                    }
                }
                pExecState->failure = 0;
                break;
            case 3: {
                int state = pCaster->eState;
                if (state == 6 || (uint32_t)(state - 1) <= 3) {
                    pExecState->timer = pExecState->timer - arContext.rParams.delta;
                    pCaster->SetSkipCheckCast();
                    if (pExecState->state == 3 && pExecState->timer <= 0.0f) {
                        if (pExecState->item->GetFireMode() == 2) {
                            --pExecState->shots;
                            pCaster->InterruptCast(false);
                            pExecState->phase = 5;
                        } else if (state == 3) {
                            ActionGlobals* globals = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
                            // Q14: pass zero-initialized Data through a const reference to match stack slot coloring and zero store
                            ActionInput::Data data0 = { 0 };
                            const ActionInput::Data& rd = data0;
                            TESActionData actionData((ActionInput::ACTIONPRIORITY)(state - 1), ractor, globals->actions[iActionIndex], 0, rd);
                            if (TESActionData_DoIt(&actionData))
                                pExecState->phase = 6;
                        }
                    }
                    break;
                } else if (state != 0 && (uint32_t)(state - 7) > 2) {
                    break;
                }
                pCaster->InterruptCast(false); pExecState->phase = 1; break;
            }
            case 6: {
                int state = pCaster->eState;
                if (state != 3 && state != 4 && state != 6) {
                    pCaster->InterruptCast(false);
                    pExecState->phase = 1;
                }
                break;
            }
            case 5: {
                pExecState->phase = 4;
                ProcedureParam* low = BGSProcedureBase_ParameterArray_GetParam_2(settings, 6, ppackData);
                ProcedureParam* high = BGSProcedureBase_ParameterArray_GetParam_2(settings, 7, ppackData);
                pExecState->timer = RandomRange(low->value, high->value);
                break;
            }
            case 4:
                pExecState->timer = pExecState->timer - arContext.rParams.delta;
                if (pExecState->timer > 0.0f)
                    break;
                if (pCaster->pCurrentSpell)
                    break;
                pExecState->phase = 2;
                break;
            }
        }
    // Q14: paired exit labels preserve the compiler's common-tail-merge predecessor order for switch exits
    done_early:;
    done:;
    }
finish:
    {
        Actor* hit = 0;
        if (sptarget) {
            if (sptarget != ractor) {
                ractor->SetLookAtTarget(sptarget->location, fCombatAngleTolerance_uValue_str * DEG_TO_RAD_BGSProcedureUseMagic, 1.0f, 1.0f);
                pproc->AimAtTarget(ractor, sptarget, 0, DEG_TO_RAD_BGSProcedureUseMagic * fAIUseMagicToleranceDegrees_uValue_str, kAimLocation);
            } else {
                Actor_ClearLookAtTarget(ractor);
            }
            hit = TESObjectREFR_AsActor(sptarget);
        } else {
            Actor_ClearLookAtTarget(ractor);
        }
        // Q14: the head-track target is passed through a conditionally built smart pointer (the game's two destruction flags)
        pproc->SetProcedureHeadTrackTarget(ractor, hit ? sptarget : NiPointer<TESObjectREFR>());
    }
}
}   // namespace ns_BGSProcedureUseMagic_ProcessHigh
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x14070dfe0  shared/tesforms/world/BGSLoadedReferenceCollection.h:59
namespace ns_BGSProcedureUseMagic_lambda_fcf1201d_operator_call {
// addr: 0x14070dfe0
// src: reasoned; PC_PDB_2019 0x14070dfe0 (lambda operator() in BGSProcedureUseMagic, params __formal, ahRef, local spref)

struct BSHandleRefObject {
    virtual void V00();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct TESObjectREFR {
    char pad00[0x20];
    BSHandleRefObject handleRef;
};

template <class T>
struct NiPointer {
    T* m_pObject;

    ~NiPointer() throw() {
        if (m_pObject) {
            BSHandleRefObject* ref = &m_pObject->handleRef;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

struct Closure {
    void* arFunctor;
};

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const uint32_t& ahRef, TESObjectREFR*& aspOut);
int BGSProcedureUseMagic_lambda_3dd6173c_operator_call(void* apOwner, TESObjectREFR* apRef);

int BGSProcedureUseMagic_lambda_fcf1201d_operator_call(Closure* apThis, int, const uint32_t& ahRef) {
    TESObjectREFR* raw = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ahRef, raw);
    NiPointer<TESObjectREFR> spref;
    spref.m_pObject = raw;
    if (spref.m_pObject) {
        return BGSProcedureUseMagic_lambda_3dd6173c_operator_call(apThis->arFunctor, spref.m_pObject);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureUseMagic_lambda_fcf1201d_operator_call

// @f4 0x14070e3d0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_fcf1201d {
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle() : uiHandle(0) {}
    uint32_t uiHandle;  // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};


// Struct name is a guess: one slot of the handle table.
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

namespace BSContainer
{
    enum ForEachResult { kStop, kContinue };
}

// Name is a guess: the inner lambda's closure type; BGSProcedureUseMagic_lambda_3dd6173c_operator_call is its operator().
class ReferenceVisitor;
BSContainer::ForEachResult BGSProcedureUseMagic_lambda_3dd6173c_operator_call(const ReferenceVisitor&, TESObjectREFR*);

// Name is ours: the original is the anonymous <lambda_fcf1201d7e08e6b53946cddad9bcd27b>.
struct VisitReferenceHandle
{
    const ReferenceVisitor& visitor;
    BSContainer::ForEachResult operator()(unsigned int, BSPointerHandle<TESObjectREFR> handle) const
    {
        NiPointer<TESObjectREFR> ref;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, ref);
        return ref ? BGSProcedureUseMagic_lambda_3dd6173c_operator_call(visitor, ref) : BSContainer::kContinue;
    }
};

template <class K, class V> struct BSTScatterTableDefaultKVStorage
{
    K key;
    V value;
};
template <class K, class V, template <class, class> class S>
struct BSTScatterTableEntry : S<K,V> { BSTScatterTableEntry* pNext; };
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, template <class, class> class S, class Hash, class Alloc, unsigned N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<K,V,S> entry_type;
    typedef Hash hash_policy_type;
    typedef Alloc allocator_type;
};
template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    typename Traits::entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::entry_type Entry;
    Entry* pTable;

    struct Iterator
    {
        const Entry* current;
        const Entry* limit;

        bool IsFree() const
        {
            return current < limit ? current->pNext == 0 : false;
        }

        void operator++()
        {
            do { ++current; } while (IsFree());
        }

        Iterator(const BSTScatterTableBase& table) : current(0), limit(0)
        {
            if (table.pTable)
            {
                limit = table.pTable + table.uiSize;
                current = table.pTable;
                while (IsFree())
                    ++current;
            }
        }
    };

    // src: PC_PDB_2019 0x14070e3d0
    template <class F> void ForEachImpl(const F& aFunctor) const
    {
        Iterator it(*this);
        const Entry* end = pTable ? pTable + this->uiSize : 0;
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (; it.current != end && result == BSContainer::kContinue; ++it)
            result = aFunctor(it.current->key, it.current->value);
    }

};

typedef BSPointerHandle<TESObjectREFR> RefHandle;
typedef BSTScatterTableEntry<unsigned, RefHandle, BSTScatterTableDefaultKVStorage> RefEntry;
typedef BSTScatterTableTraits<unsigned, RefHandle, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned>, BSTScatterTableHeapAllocator<RefEntry>, 8> RefTraits;

template void BSTScatterTableBase<RefTraits>::ForEachImpl(const VisitReferenceHandle&) const;
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_fcf1201d

// @f4 0x14070e4c0  shared/tesforms/world/TESObjectREFR.h:1004
namespace ns_TESObjectREFR_ForEachInventoryItem_GetObjectbyPackObjTypeFunctor {
struct Manager;
struct Inner {
    char pad_00[0x20];
};
struct BGSInventoryList {
    char pad_00[0x58];
    Inner DataA;
    BSReadWriteLock RWLock;
};
struct Pair {
    void* ritem;
    void* arFunctor;
};
struct TESObjectREFR {
    char pad_00[0xf8];
    BGSInventoryList* pInventoryList;
    void ForEachInventoryItem(void* value, bool skip);
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
void BSTArray_ForEach_GetObjectbyPackObjTypeFunctor(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_53eb7f7a(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    BSReadWriteLock* lock;
    LockHold(BSReadWriteLock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR::ForEachInventoryItem(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* owner = pInventoryList;
    if (owner) {
        LockHold hold(&owner->RWLock);
        BSTArray_ForEach_GetObjectbyPackObjTypeFunctor(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* pcontainer = TESObjectREFR_HasContainer();
        if (pcontainer) {
            Pair pair;
            pair.ritem = BGSInventoryItem_GetScratchItem();
            pair.arFunctor = arFunctor;
            TESContainer_ForEachContainerObject_lambda_53eb7f7a(pcontainer, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_GetObjectbyPackObjTypeFunctor

// @f4 0x14070eae0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_BGSProcedureUseMagic_IProcedure_Create {
extern int32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
BSTArrayHeapAllocator* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* base);

struct UnkArray
{
    UnkArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ParameterArray
{
    ParameterArray() { bPointerMode = false; }

    UnkArray ParametersA;
    bool bPointerMode;
};

class BGSProcedureBase
{
public:
    void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }
    void operator delete(void* memory);

    BGSProcedureBase() : uiFlags(0), pFlagOverrides(0) {}
    virtual ~BGSProcedureBase();

    ParameterArray Parameters;
    uint32_t uiFlags;
    uint64_t pFlagOverrides;
};

class BGSProcedureUseMagic : public BGSProcedureBase
{
public:
    virtual ~BGSProcedureUseMagic();
};

BGSProcedureBase* BSTDerivedCreator_BGSProcedureUseMagic_IProcedure_Create()
{
    return new BGSProcedureUseMagic();
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureUseMagic_IProcedure_Create
