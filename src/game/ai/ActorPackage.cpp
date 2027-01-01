// Functions of game/ai/ActorPackage in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <string.h>
#include <emmintrin.h>
#include <stddef.h>
#include <stdint.h>
#include "NiPoint3.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "fields/ActorPackage.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/ActorPackageLoadFormBuffer.h"
#include "shared/IProcedureTreeExecState.h"
#include "types/TESPackage.h"
#include "types/ActorPackageData.h"
#include "enums/PACKAGE_PROCEDURE_TYPE.h"
#include "ActorPackage.h"
#include "types/PACKAGE_DATA.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"

// @f4 0x140e21680  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ActorPackage_lambda_3917b636_operator_call {
struct lambda_3917b636 { int aeNewPriority; };   // the members used here

extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool ActorPackage_lambda_3917b636_operator_call(lambda_3917b636* apValue, layout::BSResource_RHandleType_Entry_NiNode* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, aHandle->pEntry, apValue->aeNewPriority);
	return false;
}
}   // namespace ns_ActorPackage_lambda_3917b636_operator_call

// @f4 0x140e216d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ActorPackage_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ActorPackage_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_ActorPackage_lambda_4b841932_operator_call

// @f4 0x140e21720  game/ai/ActorPackage.cpp:42
namespace ns_ActorPackage_ctor {
// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSReadWriteLock {
    BSReadWriteLock() : writerThread(0), lockCount(0) {}

    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

class TESPackage;

// The package an actor runs, and its state.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class ActorPackageData;
class ActorPackage {
public:
    ActorPackage();

    BSReadWriteLock lock;
    TESPackage* pPackage;
    ActorPackageData* pData;
    uint32_t hTarget;
    int32_t iCurrentProcedureIndex;
    float fPackageStartTime;
    uint32_t iModifiedPackageFlag;
    uint32_t unknown28;
};

// src: modding community (Buffout 4 PDB)
ActorPackage::ActorPackage() : pPackage(0), pData(0), hTarget(0), iCurrentProcedureIndex(-1), fPackageStartTime(-1.0f), iModifiedPackageFlag(0), unknown28(0)
{
}
}   // namespace ns_ActorPackage_ctor

// @f4 0x140e217d0  game/ai/ActorPackage.cpp:115
namespace ns_ActorPackage_Clear {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

struct ActorPackageData {
    virtual ~ActorPackageData();
    virtual void GetPackageType();
    virtual void* GetProcedureExecState();
    virtual void SetProcedureExecState();
    virtual void ClearProcedureExecState();
};

struct Pair {
    uint32_t iModifiedPackageFlag;
    uint32_t b;
    Pair() : iModifiedPackageFlag(0), b(0) {}
};

struct ActorPackage {
    BSSpinLock PackageLock;
    uint64_t pPackage;
    ActorPackageData* pData;
    uint32_t hTarget;
    int32_t iCurrentProcedureIndex;
    float fPackageStartTime;
    Pair extra;

    void ActorPackage_Clear(void* arg);
};

struct Context {
    void* rActor;
    ActorPackage* rActorPackage;
};

void ActorPackage_ClearPackage(ActorPackage* holder, void* item, Context* ctx);

static void Unlock(BSSpinLock* lock)
{
    lock->Unlock();
}

void ActorPackage::ActorPackage_Clear(void* arActor)
{
    BSSpinLock_Lock(&PackageLock, 0);
    Context cleanUpContext;
    cleanUpContext.rActor = arActor;
    cleanUpContext.rActorPackage = this;
    void* pexecState = pData ? pData->GetProcedureExecState() : 0;
    ActorPackage_ClearPackage(this, pexecState, &cleanUpContext);
    if (pData)
        pData->ClearProcedureExecState();
    BSSpinLock_Lock(&PackageLock, 0);
    ActorPackageData* w = pData;
    if (w) {
        pData = 0;
        delete w;
    }
    Unlock(&PackageLock);
    fPackageStartTime = -1.0f;
    iCurrentProcedureIndex = -1;
    extra.iModifiedPackageFlag = 0;
    extra.b = 0;
    hTarget = 0;
    Unlock(&PackageLock);
}
}   // namespace ns_ActorPackage_Clear

// @f4 0x140e218b0  game/ai/ActorPackage.cpp:74
namespace ns_ActorPackage_NullOut {
// src: PC_PDB_2019 0x140e218b0 (declaration types; members are read and written at byte offsets)
struct PlayerCharacter
{
    char pad0[0x9F8];
    uint64_t pClosestConversation; // +0x9F8
};

struct TESPackage
{
    char pad0[0xC4];
    long uiRefCount; // +0xC4
};


extern uint64_t pPlayer;
bool TESPackage_GetIsCreated(uint8_t*);
void BSSpinLock_Lock(uint8_t*, uint8_t*);

void ActorPackage_NullOut(uint8_t* self)
{
    uint64_t v0;
    uint64_t t0;
    uint64_t t1;
    int32_t interlockedDecrement;
    uint64_t t3;
    bool isCreated;
    uint64_t t5;
    uint32_t t6;
    BSSpinLock_Lock(self, 0);
    if ((*(uint64_t *)&((fields::ActorPackage *)self)->pPackage != (uint64_t)0)) {
        t0 = pPlayer;
        if ((t0 != (uint64_t)0)) {
            if ((*(uint64_t *)&((fields::ActorPackage *)self)->pPackage == ((PlayerCharacter*)t0)->pClosestConversation)) {
                ((PlayerCharacter*)t0)->pClosestConversation = (uint64_t)0;
            }
            v0 = t0;
        } else {
            v0 = (uint64_t)0;
        }
        t1 = *(uint64_t *)&((fields::ActorPackage *)self)->pPackage;
        interlockedDecrement = _InterlockedDecrement(&((TESPackage*)t1)->uiRefCount);
        if ((interlockedDecrement == 0)) {
            t3 = *(uint64_t *)&((fields::ActorPackage *)self)->pPackage;
            isCreated = TESPackage_GetIsCreated((uint8_t*)t3);
            if (((uint8_t)isCreated != (uint8_t)0x0)) {
                t5 = *(uint64_t *)&((fields::ActorPackage *)self)->pPackage;
                *(uint64_t *)&((fields::ActorPackage *)self)->pPackage = (uint64_t)0;
                if ((t5 != (uint64_t)0)) {
                    ((void (*)(uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t5)))(t5, 1);
                }
            } else {
                *(uint64_t *)&((fields::ActorPackage *)self)->pPackage = (uint64_t)0;
            }
        } else {
            *(uint64_t *)&((fields::ActorPackage *)self)->pPackage = (uint64_t)0;
        }
    }
    if ((*(uint64_t *)&((fields::ActorPackage *)self)->pData != (uint64_t)0)) {
        ((void (*)(uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t *)&((fields::ActorPackage *)self)->pData)))(*(uint64_t *)&((fields::ActorPackage *)self)->pData, 1);
    }
    ((uint64_t*)(self + 0x10))[0] = (uint64_t)0;
    *(uint32_t *)&((fields::ActorPackage *)self)->fPackageStartTime = 0xbf800000u;
    *(uint32_t *)&((fields::ActorPackage *)self)->iCurrentProcedureIndex = 0xffffffffu;
    *(uint64_t*)(self + 0x24) = (uint64_t)0;
    ((fields::ActorPackage *)self)->hTarget_iBits = 0;
    if ((((uint64_t*)(self + 0x10))[0] != (uint64_t)0)) {
        ((ActorPackageData *)(*(uint64_t *)&((fields::ActorPackage *)self)->pData))->ClearProcedureExecState();
    }
    t6 = ((fields::ActorPackage *)self)->PackageLock_uiLockCount;
    if (((t6 + 0xffffffffu) == 0)) {
        *(uint32_t*)(self) = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)(self + 0x4), 0, (int32_t)t6);
        return;
    } else {
        _InterlockedDecrement((long*)(self + 0x4));
        return;
    }
}
}   // namespace ns_ActorPackage_NullOut

// @f4 0x140e21b40  game/ai/ActorPackage.cpp:224
struct VirtObj {
    virtual ~VirtObj();
};

struct Obj {
    BSSpinLock PackageLock;
    uint8_t unk08[0x8];
    VirtObj* pData;
};

void ActorPackage_ReplaceInstanceData(Obj* self, VirtObj* next) {
    self->PackageLock.Lock();
    VirtObj* prev = self->pData;
    if (next != prev) {
        self->pData = next;
        delete prev;
    }
    self->PackageLock.Unlock();
}

// @f4 0x140e21bb0  game/ai/ActorPackage.cpp:142
struct Self {
    void* f000; void* pPackage;
    void* pData;
};

// src: reasoned - field accessor at offset 0x10
void ActorPackage_StealInstanceData(Self* self)
{
    self->pData = nullptr;
}

// @f4 0x140e21bc0  game/ai/ActorPackage.cpp:147
namespace ns_ActorPackage_GetProcedureExecState {
class IProcedureTreeExecState;
// Hands out a value.  src: reasoned name
struct ActorPackageData {
    virtual void Unknown00();
    virtual void GetPackageType();
    virtual void* GetProcedureExecState() = 0;  // vtable +0x10
};

// src: PDB 1.10.155 (name)
struct ActorPackage {
    char unknown000[0x10];
    ActorPackageData* pData;

    void* ActorPackage_GetProcedureExecState();
};

// The part's value, or null when there is no part.
void* ActorPackage::ActorPackage_GetProcedureExecState()
{
    return pData ? pData->GetProcedureExecState() : 0;
}
}   // namespace ns_ActorPackage_GetProcedureExecState

// @f4 0x140e21be0  game/ai/ActorPackage.cpp:152
namespace ns_ActorPackage_SetProcedureExecState {
struct IProcedureTreeExecState;
// Takes the forwarded argument.  src: reasoned name
struct ActorPackageData {
    virtual void Unknown00();
    virtual void GetPackageType();
    virtual void GetProcedureExecState();
    virtual void SetProcedureExecState(IProcedureTreeExecState* arg) = 0;  // vtable +0x18
};

// src: PDB 1.10.155 (name)
struct ActorPackage {
    char unknown000[0x10];
    ActorPackageData* pData;

    void ActorPackage_SetProcedureExecState(IProcedureTreeExecState* arg);
};

// Forwards the argument to the part, if there is one.
void ActorPackage::ActorPackage_SetProcedureExecState(IProcedureTreeExecState* apProcedureExecState)
{
    if (pData)
        pData->SetProcedureExecState(apProcedureExecState);
}
}   // namespace ns_ActorPackage_SetProcedureExecState

// @f4 0x140e21c00  game/ai/ActorPackage.cpp:158
namespace ns_ActorPackage_ClearProcedureExecState {
struct Arg;
// Takes the forwarded argument.  src: reasoned name
struct ActorPackageData {
    virtual void Unknown00();
    virtual void GetPackageType();
    virtual void GetProcedureExecState();
    virtual void SetProcedureExecState();
    virtual void Handle(Arg* arg) = 0;  // vtable +0x20
};

// An object with an optional part at +0x10.  src: reasoned name
struct ActorPackage {
    char unknown000[0x10];
    ActorPackageData* part;

    void ActorPackage_ClearProcedureExecState(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void ActorPackage::ActorPackage_ClearProcedureExecState(Arg* arg)
{
    if (part)
        part->Handle(arg);
}
}   // namespace ns_ActorPackage_ClearProcedureExecState

// @f4 0x140e21e90  game/ai/ActorPackage.cpp:283
namespace ns_ActorPackage_LoadGame {
struct BGSLoadFormBuffer {bool BGSLoadGameBuffer_LoadFormID(unsigned*);void BGSLoadGameBuffer_LoadDataEndian(void*,unsigned,unsigned);void BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(void*);};
struct TESPackage;struct LoadContext{void* pBuffer;void* pPackage;};
void ActorPackageLoadFormBuffer_ctor_TESPackage(LoadContext*,BGSLoadFormBuffer*,TESPackage*);
struct ActorPackageData{virtual ~ActorPackageData();virtual void GetPackageType();virtual void GetProcedureExecState();virtual void SetProcedureExecState();virtual void ClearProcedureExecState();virtual void SaveGame();virtual void Load(LoadContext*);};
struct TESPackage{virtual void v0();virtual void GetFormComponentType();virtual void InitializeDataComponent();virtual void ClearDataComponent();virtual void InitComponent();virtual void v5();virtual void v6();virtual void InitializeData();virtual void ClearData();virtual void v9();virtual void LoadPartial();virtual void LoadEdit();virtual void CreateDuplicateForm();virtual void AddChange();virtual void RemoveChange();virtual void FindInFileFast();virtual void CheckSaveGame();virtual void SaveGame();virtual void Load(BGSLoadFormBuffer*);unsigned p8,pc,flags,id;unsigned short s18;unsigned char type;char fields1b[0xa9];long refs;void TESPackage_SetPackType(int);ActorPackageData* ActorPackageData_CreateActorPackageData();};
struct Manager{bool TESDataHandler_IsFormIDCreated(unsigned);};extern Manager* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
struct Registry{void BGSSaveLoadGame_AddChangedFormID(unsigned,unsigned);};extern Registry* pSaveLoadGame;
TESPackage* TESPackage_CreatePackage(int);TESPackage* TESForm_GetFormByNumericID(unsigned);ActorPackageData* ActorPackageData_CreateActorPackageDataFromType(int);
void BSSpinLock_Lock(BSSpinLock*,unsigned);
struct ActorPackage{BSSpinLock PackageLock;TESPackage* pPackage;ActorPackageData* pData;unsigned f18,iCurrentProcedureIndex,fPackageStartTime,iModifiedPackageFlag;unsigned short iModifiedInterruptFlag;unsigned char ucActorPackageFlags,ucPreferredSpeed;
void ActorPackage_NullOut();void ActorPackage_SetPackageData(ActorPackageData*);void ActorPackage_LoadGame(BGSLoadFormBuffer*);
void ClearPayload(){BSSpinLock_Lock(&PackageLock,0);ActorPackageData* p=pData;if(p){pData=0;delete p;}PackageLock.Unlock();}
};
inline bool HasId(unsigned id){return id!=0;}
void ActorPackage::ActorPackage_LoadGame(BGSLoadFormBuffer* apLoadGameBuffer){
 ActorPackage_NullOut();unsigned ipackageID=0;bool bforcedToZero=apLoadGameBuffer->BGSLoadGameBuffer_LoadFormID(&ipackageID);
 if(HasId(ipackageID)||bforcedToZero){bool unresolved=false;
 if(BSTSingletonSDMBase_pinstanceS_TESDataHandler->TESDataHandler_IsFormIDCreated(ipackageID)){
 signed char kind=0;apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&kind,1,1);
 if(kind!=-1){pPackage=TESPackage_CreatePackage(kind);pSaveLoadGame->BGSSaveLoadGame_AddChangedFormID(ipackageID,pPackage->id);pPackage->Load(apLoadGameBuffer);_InterlockedIncrement(&pPackage->refs);}
 else{unresolved=true;pPackage=(TESPackage*)(size_t)ipackageID;}
 }else{TESPackage* p=TESForm_GetFormByNumericID(ipackageID);if(!p||p->type!=0x52)p=0;pPackage=p;if(p)_InterlockedIncrement(&p->refs);}
 signed char kind=-1;apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&kind,1,1);
 if(kind!=-1){{BSSpinLock_Lock(&PackageLock,0);ActorPackageData* p=pData;if(p){pData=0;delete p;}PackageLock.Unlock();}if(pPackage){pPackage->TESPackage_SetPackType(kind);ActorPackageData* p=pPackage->ActorPackageData_CreateActorPackageData();ActorPackage_SetPackageData(p);if(p){LoadContext loadBuffer;ActorPackageLoadFormBuffer_ctor_TESPackage(&loadBuffer,apLoadGameBuffer,pPackage);p->Load(&loadBuffer);}}
 else{ActorPackageData* p=ActorPackageData_CreateActorPackageDataFromType(kind);ActorPackage_SetPackageData(p);if(p){LoadContext loadBuffer;ActorPackageLoadFormBuffer_ctor_TESPackage(&loadBuffer,apLoadGameBuffer,pPackage);p->Load(&loadBuffer);}ActorPackage_SetPackageData(0);}}
 else {BSSpinLock_Lock(&PackageLock,0);ActorPackageData* p=pData;if(p){pData=0;delete p;}PackageLock.Unlock();}
 apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&iCurrentProcedureIndex,4,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&fPackageStartTime,4,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&iModifiedPackageFlag,4,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&iModifiedInterruptFlag,2,2);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&ucActorPackageFlags,1,1);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&ucPreferredSpeed,1,1);apLoadGameBuffer->BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(&f18);
 if(unresolved)ucActorPackageFlags|=1;if(bforcedToZero)ActorPackage_NullOut();
 }
}
}   // namespace ns_ActorPackage_LoadGame

// @f4 0x140e22180  game/ai/ActorPackage.cpp:378
namespace ns_ActorPackage_InitLoadGame {
extern "C" {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern unsigned __int64 pSaveLoadGame;
}

struct TESPackage;
struct ActorPackageData;

extern "C" {
uint32_t BGSSaveLoadGame_GetChangedFormID(unsigned __int64 saveLoadGame, uint32_t formId);
void* TESForm_GetFormByNumericID(uint32_t formId);
bool TESDataHandler_IsFormIDCreated(unsigned __int64 dataHandler, uint32_t formId);
void TESPackage_CalculateProcedureType(TESPackage* package, void* context);
int Procedure_GetProcedureCount(int procedureType);
void ActorPackageLoadFormBuffer_ctor_TESPackage(void* buffer, BGSLoadFormBuffer* loadBuffer, TESPackage* package);
}

struct TESForm {
    char pad0[0x1a];
    uint8_t cFormType;                // 0x1a
    char pad1[0xc4 - 0x1b];
    volatile long uiRefCount;         // 0xc4
};

struct TESPackage {
    void** vtable;                    // 0x00
    char pad0[0x14 - 0x08];
    uint32_t iFormID;                 // 0x14
    char pad1[0xc0 - 0x18];
    int32_t ePROCEDURE_TYPE;          // 0xc0
};

struct ActorPackageData {
    void** vtable;
};


struct ActorPackage {
    BSSpinLock PackageLock;           // 0x00
    TESPackage* pPackage;             // 0x08
    ActorPackageData* pData;          // 0x10
    uint32_t hTarget;                 // 0x18
    int32_t iCurrentProcedureIndex;   // 0x1c
    float fPackageStartTime;          // 0x20
    uint32_t iModifiedPackageFlag;    // 0x24
    uint16_t iModifiedInterruptFlag;  // 0x28
    uint8_t ucActorPackageFlags;      // 0x2a
    uint8_t ucPreferredSpeed;         // 0x2b
    void InitLoadGame(BGSLoadFormBuffer* loadBuffer);
};

// ActorPackage::InitLoadGame  // src: PDB 1.10.155
void ActorPackage::InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    PackageLock.Lock();

    if ((ucActorPackageFlags & 1) != 0) {
        uint32_t ipackageID = BGSSaveLoadGame_GetChangedFormID(pSaveLoadGame, (uint32_t)pPackage);
        TESForm* pform = (TESForm*)TESForm_GetFormByNumericID(ipackageID);
        if (pform != nullptr && pform->cFormType == PACK_ID) {
            pPackage = (TESPackage*)pform;
            _InterlockedIncrement(&pform->uiRefCount);
        } else {
            pPackage = nullptr;
        }
    } else {
        TESPackage* package = pPackage;
        if (package != nullptr && TESDataHandler_IsFormIDCreated(BSTSingletonSDMBase_pinstanceS_TESDataHandler, package->iFormID)) {
            ((::TESPackage *)pPackage)->InitLoadGame(apLoadGameBuffer);
        }
    }

    TESPackage* package = pPackage;
    if (package != nullptr) {
        if (package->ePROCEDURE_TYPE == PACKAGE_PROCEDURE_NONE)
            TESPackage_CalculateProcedureType(package, nullptr);
        int irange = Procedure_GetProcedureCount(pPackage->ePROCEDURE_TYPE);
        if (iCurrentProcedureIndex >= irange)
            iCurrentProcedureIndex = irange - 1;
    }

    if (pData != nullptr) {
        ActorPackageLoadFormBuffer loadGameBuffer;
        ActorPackageLoadFormBuffer_ctor_TESPackage(&loadGameBuffer, apLoadGameBuffer, pPackage);
        ((::ActorPackageData *)pData)->InitLoadGame((ActorPackageLoadFormBuffer *)&loadGameBuffer);
    }

    PackageLock.Unlock();
}
}   // namespace ns_ActorPackage_InitLoadGame

// @f4 0x140e222a0  game/ai/ActorPackage.cpp:420
namespace ns_ActorPackage_FinishLoadGame {
// addr: 0x140e222a0
// src: public PDB 2019 name ActorPackage::FinishLoadGame at 0x140e222a0
class TESDataHandler;
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
bool TESDataHandler_IsFormIDCreated(TESDataHandler* h, uint32_t id);
class BGSLoadFormBuffer;
class ActorPackageData { public: virtual void v0(); virtual int GetPackageType(); };
class TESPackage {
public:
  virtual void v0();
  virtual void GetFormComponentType();
  virtual void InitializeDataComponent();
  virtual void ClearDataComponent();
  virtual void InitComponent();
  virtual void v5();
  virtual void v6();
  virtual void InitializeData();
  virtual void ClearData();
  virtual void Load();
  virtual void LoadPartial();
  virtual void LoadEdit();
  virtual void CreateDuplicateForm();
  virtual void AddChange();
  virtual void RemoveChange();
  virtual void FindInFileFast();
  virtual void CheckSaveGame();
  virtual void SaveGame();
  virtual void v18();
  virtual void InitLoadGame();
  virtual void FinishLoadGame(BGSLoadFormBuffer* buf);
  virtual void Revert();
  virtual void InitItemImpl();
  virtual void GetRevertFile();
  virtual void GetDescriptionOwnerFile();
  virtual void GetSavedFormType();
  virtual void GetFormDetailedString();
  virtual void GetKnown();
  virtual void GetRandomAnim();
  virtual void GetPlayable();
  virtual void IsHeadingMarker();
  virtual void IsHeadtrackMarker();
  virtual void GetDangerous();
  virtual void QHasCurrents();
  virtual void GetObstacle();
  virtual void QIsLODLandObject();
  virtual void GetOnLocalMap();
  virtual void GetMustUpdate();
  virtual void SetOnLocalMap();
  virtual void GetIgnoredBySandbox();
  virtual void SetDelete();
  virtual void SetAltered();
  virtual void SaveObjectBound();
  virtual void LoadObjectBound();
  virtual void SavePreviewTransform();
  virtual void LoadPreviewTransform();
  virtual void IsBoundObject();
  virtual void IsObject();
  virtual void IsMagicItem();
  virtual void IsWater();
  virtual void v50();
  virtual void v51();
  virtual void GetRefCount();
  virtual void GetTextForParsedSubTag();
  virtual void Copy();
  virtual void BelongsInGroup();
  virtual void CreateGroupData();
  virtual void GetFormEditorIDLength();
  virtual const char* GetFormEditorID();
  char pad0[0x14 - 8]; uint32_t iFormID; char pad1[0x24 - 0x18]; char PackData_cPackType;
  uint32_t GetFormID() const { return iFormID; }
  char GetPackType() const { return PackData_cPackType; }
};
extern const char* PackageTypeNames[];
void SaveGameWarning_char(const char* fmt, ...);
class ActorPackage;
ActorPackageData* ActorPackageData_CreateActorPackageData(TESPackage* p);
void ActorPackage_SetPackageData(ActorPackage* self, ActorPackageData* d);
class ActorPackage {
public:
  char PackageLock[8]; TESPackage* pPackage; ActorPackageData* pData; char pad[0x2a - 0x18]; unsigned char ucActorPackageFlags;
  void ActorPackage_FinishLoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
};
void ActorPackage::ActorPackage_FinishLoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
  if (ucActorPackageFlags & 1) {
    ucActorPackageFlags &= 0xfe;
  } else if (pPackage && TESDataHandler_IsFormIDCreated(BSTSingletonSDMBase_pinstanceS_TESDataHandler, pPackage->iFormID)) {
    pPackage->FinishLoadGame(apLoadGameBuffer);
  }
  if (pData && pPackage && pPackage->GetPackType() != pData->GetPackageType()) {
    SaveGameWarning_char("Package '%s' (%08X) changed type from %s to %s, so the actor package data was replaced", pPackage->GetFormEditorID(), pPackage->GetFormID(), PackageTypeNames[pData->GetPackageType()], PackageTypeNames[pPackage->GetPackType()]);
    ActorPackage_SetPackageData(this, ActorPackageData_CreateActorPackageData(pPackage));
  }
}
}   // namespace ns_ActorPackage_FinishLoadGame

// @f4 0x140e223b0  game/ai/ActorPackage.cpp:438
namespace ns_ActorPackage_Revert {
void ActorPackage_NullOut();

void ActorPackage_Revert(void)
{
    ActorPackage_NullOut();
    return;
}
}   // namespace ns_ActorPackage_Revert

// @f4 0x140e223c0  game/ai/ActorPackage.cpp:194
uint64_t TESPackage_QMaxSpeed(TESPackage*);

void ActorPackage_ResetFlagsFromBasePackage(ActorPackage* self)
{
    TESPackage* value1 = self->pPackage;
    const uint32_t value2 = value1->PackData.iPackFlags;
    self->iModifiedPackageFlag = value2;
    const uint16_t value4 = value1->PackData.iFOBehaviorFlags;
    self->iModifiedInterruptFlag = static_cast<uint16_t>(static_cast<uint32_t>(value4));
    const uint64_t callResult1 = TESPackage_QMaxSpeed(value1);
    self->ucPreferredSpeed = static_cast<uint8_t>(callResult1);
}

// @f4 0x140e223f0  game/ai/ActorPackage.cpp:204
struct FlagSource
{
    uint32_t iPackageFlagsOverrideToTrue;
    uint32_t iPackageFlagsOverrideToFalse;
    uint16_t iInterruptFlagsOverrideToTrue;
    uint16_t iInterruptFlagsOverrideToFalse;
    uint8_t ucPreferredSpeed;
};

struct FlagTarget
{
    uint8_t unk00[0x24];
    uint32_t iModifiedPackageFlag;
    uint16_t iModifiedInterruptFlag;
    uint8_t ucActorPackageFlags;
    uint8_t ucPreferredSpeed;
};

void ActorPackage_ApplyFlagOverrides(FlagTarget* target, FlagSource* apOverrides)
{
    if (apOverrides == 0)
        return;

    target->iModifiedPackageFlag &= ~apOverrides->iPackageFlagsOverrideToFalse;
    target->iModifiedInterruptFlag &= (uint16_t)~apOverrides->iInterruptFlagsOverrideToFalse;
    target->iModifiedPackageFlag |= apOverrides->iPackageFlagsOverrideToTrue;
    target->iModifiedInterruptFlag |= apOverrides->iInterruptFlagsOverrideToTrue;

    if (apOverrides->iPackageFlagsOverrideToTrue & 0x2000)
        target->ucPreferredSpeed = apOverrides->ucPreferredSpeed;
}

// @f4 0x140e22430  game/ai/ActorPackage.cpp:447
namespace ns_ActorPackage_SetPackage {
extern "C" void ActorPackage_ClearPackage(void* self);

struct ActorPackage {
    uint64_t PackageLock;
    void* pPackage;
};

struct TESPackage {
    uint8_t unk00[0xC4];
    volatile long uiRefCount;
};

extern "C" void ActorPackage_SetPackage(ActorPackage* self, IProcedureTreeExecState* apOldExecState, void* arContext, void* arNewPackage)
{
    TESPackage* obj = static_cast<TESPackage*>(arNewPackage);
    if (obj != self->pPackage) {
        ActorPackage_ClearPackage(self);
        _InterlockedIncrement(&obj->uiRefCount);
        self->pPackage = obj;
    }
}
}   // namespace ns_ActorPackage_SetPackage

// @f4 0x140e22470  game/ai/ActorPackage.cpp:460
namespace ns_ActorPackage_ClearPackage {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct Process {
    char pad[0x9f8];
    void* pCurrentPackage;
};
extern Process* pPlayer;

struct IProcedureTreeExecState {
    virtual void dummy0();
    virtual void CleanUp(void* arg);
};

struct TESPackage {
    virtual ~TESPackage();
    char pad[0xbc];
    volatile long uiRefCount;
    bool GetIsCreated();
    long DecRefCount() { long count = AtomicDecrement(&uiRefCount); return count; }
};

struct ActorPackage {
    BSSpinLock PackageLock;
    TESPackage* pPackage;

    void ActorPackage_ClearPackage(IProcedureTreeExecState* owner, void* arg);
};

void ActorPackage::ActorPackage_ClearPackage(IProcedureTreeExecState* apOldExecState, void* arOldContext)
{
    if (apOldExecState)
        apOldExecState->CleanUp(arOldContext);
    PackageLock.Lock();
    if (pPackage) {
        if (pPlayer && pPackage == pPlayer->pCurrentPackage)
            pPlayer->pCurrentPackage = 0;
        if (pPackage->DecRefCount() == 0 && pPackage->GetIsCreated()) {
            TESPackage* pdelPack = pPackage;
            pPackage = 0;
            if (pdelPack)
                delete pdelPack;
        }
    }
    pPackage = 0;
    PackageLock.Unlock();
}
}   // namespace ns_ActorPackage_ClearPackage

// @f4 0x140e22530  game/ai/ActorPackage.cpp:48
namespace ns_ActorPackage_SetPackageData {
extern "C" void BSSpinLock_Lock(BSSpinLock* self, uint32_t flag);

struct ActorPackage {
    uint32_t PackageLock_OwningThread;
    volatile long PackageLock_uiLockCount;
    uint8_t unk08[8];
    void* pData;
};

extern "C" void ActorPackage_SetPackageData(ActorPackage* self, ActorPackageData* apNewData)
{
    BSSpinLock* lock = reinterpret_cast<BSSpinLock*>(self);
    BSSpinLock_Lock(lock, 0);
    void* pdelete = self->pData;
    if (apNewData != pdelete) {
        self->pData = apNewData;
        if (pdelete != nullptr) {
            delete reinterpret_cast<ActorPackageData*>(pdelete);
        }
    }
    long count = self->PackageLock_uiLockCount;
    long next = count - 1;
    if (next == 0) {
        self->PackageLock_OwningThread = static_cast<uint32_t>(next);
        _mm_mfence();
        _InterlockedCompareExchange(&self->PackageLock_uiLockCount, next, count);
    } else {
        _InterlockedDecrement(&self->PackageLock_uiLockCount);
    }
}
}   // namespace ns_ActorPackage_SetPackageData

// @f4 0x140e225b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ActorPackage_lambda_9bfaca6e_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool ActorPackage_lambda_9bfaca6e_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_ActorPackage_lambda_9bfaca6e_operator_call

// @f4 0x140e22630  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ActorPackage_lambda_e07cc133_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool ActorPackage_lambda_e07cc133_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_ActorPackage_lambda_e07cc133_operator_call

// @f4 0x140e226c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ActorPackage_lambda_97dfe37c_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool ActorPackage_lambda_97dfe37c_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_ActorPackage_lambda_97dfe37c_operator_call

// @f4 0x140e226e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ActorPackage_lambda_97dfe37c_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool ActorPackage_lambda_97dfe37c_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_ActorPackage_lambda_97dfe37c_helper_func_cdecl

// @f4 0x140e22730  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ActorPackage_lambda_78c3d3c0_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ActorPackage_lambda_78c3d3c0_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_ActorPackage_lambda_78c3d3c0_operator_call

// @f4 0x140e22780  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ActorPackage_lambda_78c3d3c0_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ActorPackage_lambda_78c3d3c0_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_ActorPackage_lambda_78c3d3c0_helper_func_cdecl

// @f4 0x142aa76b0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorPackage {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorPackage();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorPackage() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorPackage);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorPackage

// @f4 0x142aa76e0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ActorPackage()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142aa76f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorPackage {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorPackage();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorPackage()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorPackage);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorPackage

// @f4 0x142aa7700  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorPackage {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorPackage();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorPackage()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorPackage);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorPackage

// @f4 0x142aa7710  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorPackage {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorPackage();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorPackage()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorPackage);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorPackage

// @f4 0x142aa7720  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_ActorPackage {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_ActorPackage();

void init_BGSProcedureTyped_ProcedureTypeName_ActorPackage()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_ActorPackage);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_ActorPackage

// @f4 0x142aa7740  shared/ai/BGSTypedItem.h:57
extern unsigned char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_ActorPackage();

void init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_ActorPackage()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_ActorPackage);
}

// @f4 0x142aa7760  bscore/bscoremath.h:47
namespace ns_init_DEG_15_ActorPackage {
extern float DEG_1_ActorPackage;
extern float DEG_15_ActorPackage;

void init_DEG_15_ActorPackage()
{
	DEG_15_ActorPackage = 15.0f * DEG_1_ActorPackage;
}
}   // namespace ns_init_DEG_15_ActorPackage

// @f4 0x142aa7780  bscore/bscoremath.h:44
namespace ns_init_DEG_1_ActorPackage {
extern float DEG_TO_RAD_ActorPackage;
extern float DEG_1_ActorPackage;

void init_DEG_1_ActorPackage()
{
    DEG_1_ActorPackage = DEG_TO_RAD_ActorPackage;
}
}   // namespace ns_init_DEG_1_ActorPackage

// @f4 0x142aa77a0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_ActorPackage[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_ActorPackage()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_ActorPackage, 0);
}

// @f4 0x142aa77b0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_ActorPackage {
extern float fHk2BSScaleSC_ActorPackage;
extern float fBS2HkScaleSC_ActorPackage;

void init_bhkConvert_fBS2HkScaleSC_ActorPackage()
{
    fBS2HkScaleSC_ActorPackage = 1.0f / fHk2BSScaleSC_ActorPackage;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_ActorPackage

// @f4 0x142aa77d0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ActorPackage {
extern float DEG_15_ActorPackage;
extern float fMaxAngleToConsiderForwardC_ActorPackage;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_ActorPackage()
{
    fMaxAngleToConsiderForwardC_ActorPackage = DEG_15_ActorPackage;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ActorPackage

// @f4 0x142aa77f0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_ActorPackage {
extern float DEG_1_ActorPackage;
extern float fSmallAngleS_ActorPackage;

void init_Movement_Constants_fSmallAngleS_ActorPackage()
{
    fSmallAngleS_ActorPackage = DEG_1_ActorPackage;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_ActorPackage

// @f4 0x142aa7810  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ActorPackage {
extern float DEG_1_ActorPackage;
extern float fSmallAngleSpeedS_ActorPackage;

void init_Movement_Constants_fSmallAngleSpeedS_ActorPackage()
{
    fSmallAngleSpeedS_ActorPackage = DEG_1_ActorPackage;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ActorPackage

// @f4 0x142aa7830  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_ActorPackage;
extern float vBS2HkScaleSC_ActorPackage;
extern float vBS2HkScaleSC_m128_f32_1_ActorPackage;
extern float vBS2HkScaleSC_m128_f32_2_ActorPackage;

void init_bhkConvert_vBS2HkScaleSC_ActorPackage()
{
	vBS2HkScaleSC_ActorPackage = fBS2HkScaleSC_ActorPackage;
	vBS2HkScaleSC_m128_f32_1_ActorPackage = fBS2HkScaleSC_ActorPackage;
	vBS2HkScaleSC_m128_f32_2_ActorPackage = fBS2HkScaleSC_ActorPackage;
}

// @f4 0x142aa7860  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_ActorPackage {
extern float fHk2BSScaleSC_ActorPackage;
extern float vHk2BSScaleSC_ActorPackage;
extern float vHk2BSScaleSC_m128_f32_1_ActorPackage;
extern float vHk2BSScaleSC_m128_f32_2_ActorPackage;

void init_bhkConvert_vHk2BSScaleSC_ActorPackage()
{
	vHk2BSScaleSC_ActorPackage = fHk2BSScaleSC_ActorPackage;
	vHk2BSScaleSC_m128_f32_1_ActorPackage = fHk2BSScaleSC_ActorPackage;
	vHk2BSScaleSC_m128_f32_2_ActorPackage = fHk2BSScaleSC_ActorPackage;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_ActorPackage

// @f4 0x142bdf130
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// Original: dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries'. src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142bdf190
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorPackage {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::Entr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorPackage()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorPackage

// @f4 0x142bdf1a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorPackage {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BS...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorPackage()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorPackage

// @f4 0x142bdf1b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorPackage {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSMo...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorPackage()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorPackage

// @f4 0x142bdf1c0
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_ActorPackage {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName'

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_ActorPackage() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_ActorPackage

// @f4 0x142bdf1d0
namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_ActorPackage {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName'

extern char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_ActorPackage() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_ActorPackage
