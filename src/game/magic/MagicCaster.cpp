// Functions of game/magic/MagicCaster in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "Actor.h"
#include "TESForm.h"
#include "BSTArray_inst.h"
#include <new>
#include "NiTransform.h"
#include "Setting.h"
#include <stdint.h>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "NiPoint3.h"
#include <stddef.h>
#include "hkPlanarPrelude.h"

// @f4 0x140c62cf0
namespace ns_MagicCaster_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool MagicCaster_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_MagicCaster_lambda_3917b636_operator_call

// @f4 0x140c62d40
namespace ns_MagicCaster_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MagicCaster_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_MagicCaster_lambda_4b841932_operator_call

// @f4 0x140c62d90
namespace ns_MagicCaster_ctor {
// addr: 0x140c62d90
// src: reasoned from PC_PDB_2019 0x140c62d90

// The memory context of the current thread; scopes set it while they run.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for the lifetime of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    uint32_t uiPrevious;
};

void BSTArrayHeapAllocator_ctor(void* apAllocator) throw();
void BSTArrayBase_ctor(void* apBase) throw();

class LocalMagicCaster;

// The virtual function table of MagicCaster.
extern void (*MagicCaster_vftable[])(LocalMagicCaster* apCaster) throw();

// Holds the virtual function table pointer, set before the members are built.
struct MagicCasterBase {
    MagicCasterBase() { pVirtuals = MagicCaster_vftable; }

    void (**pVirtuals)(LocalMagicCaster* apCaster) throw();
};

struct SoundArrayAllocator {
    SoundArrayAllocator() { BSTArrayHeapAllocator_ctor(this); }

    BSTArrayHeapAllocator allocator;
};

struct SoundArrayBase {
    SoundArrayBase() { BSTArrayBase_ctor(this); }

    BSTArrayBase base;
};

// BSTArray of sound handles.
struct SoundArray : SoundArrayAllocator, SoundArrayBase {};

bool BSTArray_BSSoundHandle_BSTArrayHeapAllocator_SetSize(SoundArray* apArray, uint32_t auiSize) throw();

struct ObjectRefHandle {
    ObjectRefHandle() : uiHandle(0) {}

    uint32_t uiHandle;
};

class MagicItem;

class LocalMagicCaster : public MagicCasterBase {
public:
    LocalMagicCaster();

    void ClearCurrentSpell() throw() {
        pCurrentSpell = 0;
        fNextTargetUpdate = 0.0f;
        fCastingTimer = 0.0f;
        fCurrentSpellCost = 1.0f;
        eState = 0;
        pVirtuals[17](this);
    }

    SoundArray hSounds;
    ObjectRefHandle hDesiredTarget;
    MagicItem* pCurrentSpell;
    int eState;
    float fCastingTimer;
    float fCurrentSpellCost;
    float fMagnitudeOverride;
    float fNextTargetUpdate;
    float fProjectileTimer;
};

LocalMagicCaster::LocalMagicCaster() : eState(0), fMagnitudeOverride(0.0f), fNextTargetUpdate(0.0f), fProjectileTimer(0.0f) {
    ScopedMemoryContext memoryContext(0x5c);
    ClearCurrentSpell();
    fCurrentSpellCost = 1.0f;
    BSTArray_BSSoundHandle_BSTArrayHeapAllocator_SetSize(&hSounds, 5);
}
}   // namespace ns_MagicCaster_ctor

// @f4 0x140c62e60
namespace ns_MagicCaster_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

extern unsigned char MagicCaster_vftable[];
unsigned char BSSoundHandle_IsValid(void*);
void BSSoundHandle_Release(void*, unsigned char);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(Object3*);
void BSTArrayHeapAllocator_dtor(Object3*);

void MagicCaster_dtor(Object* apArg1)
{
    apArg1->m0 = MagicCaster_vftable;
    int cur = 0;
    do
    {
        Object2* sub = (Object2*)&apArg1->m8;
        if ((BSSoundHandle_IsValid((uint8_t*)sub->m0 + (((unsigned __int64)(unsigned int)cur) * 8))) != 0)
        {
            BSSoundHandle_Release((uint8_t*)sub->m0 + (((unsigned __int64)(unsigned int)cur) * 8), 1);
        }
        cur = cur + 1;
    } while ((cur) <= 4);
    Object3* sub2 = (Object3*)&apArg1->m8;
    if (sub2->m0 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(sub2);
        sub2->m10 = 0;
    }
    BSTArrayBase_dtor(&sub2->m10);
    BSTArrayHeapAllocator_dtor(sub2);
}
}   // namespace ns_MagicCaster_dtor

// @f4 0x140c63050
namespace ns_MagicCaster_CastSpell {
class TESForm {
public:
  virtual ~TESForm();
};
class BGSLocation;
class TESObjectREFR;
class MagicItem;
namespace MagicUtilities {
struct QuickReleaseParameters {
  MagicItem *pSpell;
  TESObjectREFR *pTarget;
  void *pSource;
  void *pWeapon;
  unsigned int uiCount;
  bool bLoadCast;
};
}
class TESObjectREFR : public TESForm {
public:
  char refrData[0x50];
  BGSLocation *GetCurrentLocation() const;
  void QuickRelease(const MagicUtilities::QuickReleaseParameters &arParams);
};
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
};
class Actor : public TESObjectREFR, public ActorValueOwner {
public:
  bool GetIsDualCasting() const;
  bool IsInActiveCombat() const;
};
class MagicItem : public TESForm {
public:
  virtual void vpad0();
  virtual void vpad1();
  virtual void vpad2();
  virtual void vpad3();
  virtual void vpad4();
  virtual void vpad5();
  virtual void vpad6();
  virtual void vpad7();
  virtual void vpad8();
  virtual void vpad9();
  virtual void vpad10();
  virtual void vpad11();
  virtual void vpad12();
  virtual void vpad13();
  virtual void vpad14();
  virtual void vpad15();
  virtual void vpad16();
  virtual void vpad17();
  virtual void vpad18();
  virtual void vpad19();
  virtual void vpad20();
  virtual void vpad21();
  virtual void vpad22();
  virtual void vpad23();
  virtual void vpad24();
  virtual void vpad25();
  virtual void vpad26();
  virtual void vpad27();
  virtual void vpad28();
  virtual void vpad29();
  virtual void vpad30();
  virtual void vpad31();
  virtual void vpad32();
  virtual void vpad33();
  virtual void vpad34();
  virtual void vpad35();
  virtual void vpad36();
  virtual void vpad37();
  virtual void vpad38();
  virtual void vpad39();
  virtual void vpad40();
  virtual void vpad41();
  virtual void vpad42();
  virtual void vpad43();
  virtual void vpad44();
  virtual void vpad45();
  virtual void vpad46();
  virtual void vpad47();
  virtual void vpad48();
  virtual void vpad49();
  virtual void vpad50();
  virtual void vpad51();
  virtual void vpad52();
  virtual void vpad53();
  virtual void vpad54();
  virtual void vpad55();
  virtual void vpad56();
  virtual void vpad57();
  virtual void vpad58();
  virtual void vpad59();
  virtual void vpad60();
  virtual void vpad61();
  virtual void vpad62();
  virtual void vpad63();
  virtual void vpad64();
  virtual void vpad65();
  virtual void vpad66();
  virtual void vpad67();
  virtual void vpad68();
  virtual void vpad69();
  virtual void vpad70();
  virtual void vpad71();
  virtual void vpad72();
  virtual void vpad73();
  virtual void vpad74();
  virtual void vpad75();
  virtual void vpad76();
  virtual void vpad77();
  virtual void vpad78();
  virtual void vpad79();
  virtual void vpad80();
  virtual void vpad81();
  virtual void vpad82();
  virtual void vpad83();
  virtual void vpad84();
  virtual void vpad85();
  virtual void vpad86();
  virtual void vpad87();
  virtual void vpad88();
  virtual void vpad89();
  virtual void vpad90();
  virtual void vpad91();
  virtual void vpad92();
  virtual void vpad93();
  virtual void vpad94();
  virtual void vpad95();
  virtual void vpad96();
  virtual void vpad97();
  virtual void vpad98();
  virtual void vpad99();
  virtual void vpad100();
  virtual void vpad101();
  virtual void LoadCastPermanent();
  float GetCost(Actor *apActor) const;
  bool IsDisabled() const;
  bool IsPermanent() const;
};
class MagicFormulas {
public:
  static float CalcDualCastCost(ActorValueOwner *, float afSpellCost);
};
class BGSCastMagicEvent {
public:
  BGSCastMagicEvent(TESObjectREFR *apCaster, TESObjectREFR *apTarget,
                    BGSLocation *apLocation, TESForm *apSpell);
  char eventData[0x28];
};
class BGSStoryEventManager;
extern unsigned int BGSCastMagicEvent_uiIndex;
extern BGSStoryEventManager &BSTSingletonImplicit_BGSStoryEventManager_QInstance();
extern unsigned int BGSStoryEventManager_AddEvent(BGSStoryEventManager *self,
                                  unsigned int auiIndex, const void *apEvent);

class MagicCaster {
public:
  enum State {
    STATE_NONE,
    STATE_START,
    STATE_DISABLED = 7,
    STATE_BUSY = 8
  };
  virtual ~MagicCaster();
  virtual void vpadA0();
  virtual void vpadA1();
  virtual void vpadA2();
  virtual void StartCast();
  virtual void vpadB0();
  virtual void vpadB1();
  virtual void vpadB2();
  virtual void vpadB3();
  virtual void vpadB4();
  virtual void vpadB5();
  virtual void vpadB6();
  virtual void vpadB7();
  virtual Actor *GetCasterAsActor();
  virtual TESObjectREFR *GetCasterObjectReference(Actor **appActor);
  virtual void vpadC0();
  virtual void vpadC1();
  virtual void vpadC2();
  virtual void vpadC3();
  virtual void vpadC4();
  virtual void vpadC5();
  virtual void vpadC6();
  virtual void vpadC7();
  virtual bool GetIsDualCasting();
  virtual void SetDualCasting(bool abDualCasting);
  bool CastSpell(MagicItem *apSpell, TESObjectREFR *apDesiredTarget,
                 bool abLoadCast);
  void SetCurrentSpell(MagicItem *apSpell);
  void SetDesiredTarget(TESObjectREFR *apDesiredTarget);

  char hSounds[0x18];
  unsigned int hDesiredTarget;
  MagicItem *pCurrentSpell;
  State eState;
  float fCastingTimer;
  float fCurrentSpellCost;
  float fMagnitudeOverride;
  float fNextTargetUpdate;
  float fProjectileTimer;
};

struct CastPermanentMagic {
  MagicItem *pSpell;
  TESObjectREFR *pTarget;
  void *pSource;
  unsigned short usCount;
  bool bLoadCast : 1;
  bool bCast : 1;
  bool bUnused : 1;
};

// src: PC_PDB_2019 0x140c63050
bool MagicCaster::CastSpell(MagicItem *apSpell, TESObjectREFR *apDesiredTarget,
                            bool abLoadCast) {
  fCurrentSpellCost = apSpell->GetCost(GetCasterAsActor());
  SetDualCasting(GetCasterAsActor() && GetCasterAsActor()->GetIsDualCasting());
  if (GetIsDualCasting())
    fCurrentSpellCost =
        MagicFormulas::CalcDualCastCost(GetCasterAsActor(), fCurrentSpellCost);
  if (apSpell->IsDisabled()) {
    eState = STATE_DISABLED;
    return false;
  }
  CastPermanentMagic castPermanentMagic;
  castPermanentMagic.pSpell = apSpell;
  castPermanentMagic.pTarget = apDesiredTarget;
  castPermanentMagic.pSource = 0;
  castPermanentMagic.bLoadCast = abLoadCast;
  castPermanentMagic.bCast = false;
  castPermanentMagic.bUnused = false;
  if (apSpell && apSpell->IsPermanent()) {
    apSpell->LoadCastPermanent();
    TESObjectREFR *pcaster = GetCasterObjectReference(0);
    if (pcaster) {
      MagicUtilities::QuickReleaseParameters params;
      params.pSpell = castPermanentMagic.pSpell;
      params.pTarget = castPermanentMagic.pTarget;
      params.pSource = castPermanentMagic.pSource;
      params.uiCount = 0;
      params.bLoadCast = castPermanentMagic.bLoadCast;
      params.pWeapon = 0;
      pcaster->QuickRelease(params);
    }
    castPermanentMagic.bCast = true;
  }
  if (castPermanentMagic.bCast)
    return true;
  if (pCurrentSpell) {
    eState = STATE_BUSY;
    return false;
  }
  SetCurrentSpell(apSpell);
  SetDesiredTarget(apDesiredTarget);
  eState = STATE_START;
  StartCast();
  if (pCurrentSpell) {
    Actor *pactor = GetCasterAsActor();
    if (pactor && !pactor->IsInActiveCombat()) {
      BGSCastMagicEvent castMagicEvent(pactor, apDesiredTarget,
                                       pactor->GetCurrentLocation(), apSpell);
      BGSStoryEventManager_AddEvent(&BSTSingletonImplicit_BGSStoryEventManager_QInstance(), BGSCastMagicEvent_uiIndex, &castMagicEvent);
    }
  }
  return pCurrentSpell != 0;
}
}   // namespace ns_MagicCaster_CastSpell

// @f4 0x140c63250
namespace ns_MagicCaster_CastAbility {
// addr: 0x140c632f0

class TESObjectREFR;
class LocalActor;

enum SpellType
{
    kAddiction = 4
};

// src: PC_PDB_2019 (MagicItem, reduced): slot 103 returns the spell type
class MagicItem
{
public:
    virtual ~MagicItem();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual void VirtualSlot87();
    virtual void VirtualSlot88();
    virtual void VirtualSlot89();
    virtual void VirtualSlot90();
    virtual void VirtualSlot91();
    virtual void VirtualSlot92();
    virtual void VirtualSlot93();
    virtual void VirtualSlot94();
    virtual void VirtualSlot95();
    virtual void VirtualSlot96();
    virtual void VirtualSlot97();
    virtual void VirtualSlot98();
    virtual void VirtualSlot99();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual SpellType GetSpellType() const;

    bool MagicItem_IsPermanent() const;
};

// src: PC_PDB_2019 (QuickReleaseParameters)
struct QuickReleaseParameters
{
    MagicItem* pSpell;          // 00
    TESObjectREFR* pTarget;     // 08
    void* pSource;              // 10
    void* pData;                // 18
    uint32_t uiFlags;           // 20
    bool bLoadCast : 1;         // 24
    bool bNoHitEffect : 1;
    bool bNoProjectile : 1;
    bool bUnk03 : 1;
    bool bUnk04 : 1;
    bool bUnk05 : 1;
    bool bUnk06 : 1;
    bool bUnk07 : 1;
};

// src: PC_PDB_2019 (TESObjectREFR, reduced)
class TESObjectREFR
{
public:
    void TESObjectREFR_QuickRelease_MagicUtilities(const QuickReleaseParameters& params);
};

// src: PC_PDB_2019 (MagicCaster, reduced)
class MagicCaster
{
public:
    virtual ~MagicCaster();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    // src: reasoned name: returns the reference doing the casting
    virtual TESObjectREFR* GetCasterObjectReference(LocalActor** appActor) const;

    void MagicCaster_CastAbility(MagicItem* apSpell, bool abLoadCast);
};

// The cast settings gathered before the spell is checked; only the flag bits are known.
struct CastFlags
{
    uint8_t pad00[0x1a];
    bool bLoadCast : 1;         // 1a
    bool bNoHitEffect : 1;
    bool bNoProjectile : 1;
};

// src: PC_PDB_2019 0x140c632f0
void MagicCaster::MagicCaster_CastAbility(MagicItem* apSpell, bool abLoadCast)
{
    CastFlags flags;
    flags.bLoadCast = abLoadCast;
    flags.bNoHitEffect = false;
    flags.bNoProjectile = false;
    if (apSpell)
    {
        if (apSpell->MagicItem_IsPermanent() && apSpell->GetSpellType() == kAddiction)
        {
            TESObjectREFR* pCaster = GetCasterObjectReference(0);
            if (pCaster)
            {
                QuickReleaseParameters params;
                params.pSpell = apSpell;
                params.pTarget = 0;
                params.pSource = 0;
                params.uiFlags = 0;
                params.pData = 0;
                params.bLoadCast = flags.bLoadCast;
                params.bNoHitEffect = flags.bNoHitEffect;
                params.bNoProjectile = flags.bNoProjectile;
                params.bNoHitEffect = false;
                params.bNoProjectile = false;
                params.bUnk03 = false;
                params.bUnk04 = false;
                params.bUnk05 = false;
                params.bUnk06 = false;
                params.bUnk07 = false;
                pCaster->TESObjectREFR_QuickRelease_MagicUtilities(params);
            }
        }
    }
}
}   // namespace ns_MagicCaster_CastAbility

// @f4 0x140c632f0
namespace ns_MagicCaster_CastAddiction {
// addr: 0x140c632f0

class TESObjectREFR;
class LocalActor;

enum SpellType
{
    kAddiction = 10
};

// src: PC_PDB_2019 (MagicItem, reduced): slot 103 returns the spell type
class MagicItem
{
public:
    virtual ~MagicItem();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual void VirtualSlot87();
    virtual void VirtualSlot88();
    virtual void VirtualSlot89();
    virtual void VirtualSlot90();
    virtual void VirtualSlot91();
    virtual void VirtualSlot92();
    virtual void VirtualSlot93();
    virtual void VirtualSlot94();
    virtual void VirtualSlot95();
    virtual void VirtualSlot96();
    virtual void VirtualSlot97();
    virtual void VirtualSlot98();
    virtual void VirtualSlot99();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual SpellType GetSpellType() const;

    bool MagicItem_IsPermanent() const;
};

// src: PC_PDB_2019 (QuickReleaseParameters)
struct QuickReleaseParameters
{
    MagicItem* pSpell;          // 00
    TESObjectREFR* pTarget;     // 08
    void* pSource;              // 10
    void* pData;                // 18
    uint32_t uiFlags;           // 20
    bool bLoadCast : 1;         // 24
    bool bNoHitEffect : 1;
    bool bNoProjectile : 1;
    bool bUnk03 : 1;
    bool bUnk04 : 1;
    bool bUnk05 : 1;
    bool bUnk06 : 1;
    bool bUnk07 : 1;
};

// src: PC_PDB_2019 (TESObjectREFR, reduced)
class TESObjectREFR
{
public:
    void TESObjectREFR_QuickRelease_MagicUtilities(const QuickReleaseParameters& params);
};

// src: PC_PDB_2019 (MagicCaster, reduced)
class MagicCaster
{
public:
    virtual ~MagicCaster();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    // src: reasoned name: returns the reference doing the casting
    virtual TESObjectREFR* GetCasterObjectReference(LocalActor** appActor) const;

    void MagicCaster_CastAddiction(MagicItem* apSpell, bool abLoadCast);
};

// The cast settings gathered before the spell is checked; only the flag bits are known.
struct CastFlags
{
    uint8_t pad00[0x1a];
    bool bLoadCast : 1;         // 1a
    bool bNoHitEffect : 1;
    bool bNoProjectile : 1;
};

// src: PC_PDB_2019 0x140c632f0
void MagicCaster::MagicCaster_CastAddiction(MagicItem* apSpell, bool abLoadCast)
{
    CastFlags flags;
    flags.bLoadCast = abLoadCast;
    flags.bNoHitEffect = false;
    flags.bNoProjectile = false;
    if (apSpell)
    {
        if (apSpell->MagicItem_IsPermanent() && apSpell->GetSpellType() == kAddiction)
        {
            TESObjectREFR* pCaster = GetCasterObjectReference(0);
            if (pCaster)
            {
                QuickReleaseParameters params;
                params.pSpell = apSpell;
                params.pTarget = 0;
                params.pSource = 0;
                params.uiFlags = 0;
                params.pData = 0;
                params.bLoadCast = flags.bLoadCast;
                params.bNoHitEffect = flags.bNoHitEffect;
                params.bNoProjectile = flags.bNoProjectile;
                params.bNoHitEffect = false;
                params.bNoProjectile = false;
                params.bUnk03 = false;
                params.bUnk04 = false;
                params.bUnk05 = false;
                params.bUnk06 = false;
                params.bUnk07 = false;
                pCaster->TESObjectREFR_QuickRelease_MagicUtilities(params);
            }
        }
    }
}
}   // namespace ns_MagicCaster_CastAddiction

// @f4 0x140c63390
namespace ns_MagicCaster_CastSpellImmediate {
class MagicItem;
class TESObjectREFR;
class TESBoundObject;
class Actor;

class MagicCaster
{
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void PrepareSpell(MagicItem* apSpell);
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void ResetCastValues();
    virtual void CastSpellImmediate(MagicItem* apSpell, bool abLoadCast, TESObjectREFR* apDesiredTarget, float afEffectivenessMult,
        bool abAdjustOnlyHostileEffectiveness, float afMagnitudeOverride, Actor*);

    void SetDesiredTarget(TESObjectREFR* apTarget);
    bool FindTargets(float afEffectivenessMult, unsigned int& auiTargetCount, TESBoundObject* apSource, bool abLoadCast, bool abAdjustOnlyHostileEffectiveness);

    char pad08[0x20];
    MagicItem* pCurrentSpell;
    unsigned int uiState;
    float fCastingTimer;
    float fPowerMult;
    float fMagnitudeOverride;
    unsigned int uiFlags40;
};

// src: PC_PDB_2019 0x140c63390
void MagicCaster::CastSpellImmediate(MagicItem* apSpell, bool abLoadCast, TESObjectREFR* apDesiredTarget, float afEffectivenessMult,
    bool abAdjustOnlyHostileEffectiveness, float afMagnitudeOverride, Actor*)
{
    if (apDesiredTarget)
        SetDesiredTarget(apDesiredTarget);
    pCurrentSpell = apSpell;
    if (apSpell)
        ResetCastValues();
    else
    {
        uiFlags40 = 0;
        fCastingTimer = 0.0f;
        fPowerMult = 1.0f;
    }
    uiState = 0;
    PrepareSpell(apSpell);
    fMagnitudeOverride = afMagnitudeOverride;
    unsigned int& uitargetCount = reinterpret_cast<unsigned int&>(afMagnitudeOverride);
    uitargetCount = 0;
    FindTargets(afEffectivenessMult, uitargetCount, 0, abLoadCast, abAdjustOnlyHostileEffectiveness);
    fMagnitudeOverride = 0.0f;
}
}   // namespace ns_MagicCaster_CastSpellImmediate

// @f4 0x140c63450
namespace ns_MagicCaster_CastWornEnchantment {
void MagicCaster_FindTargets_uint(char*, float, uint32_t*, char*, uint8_t, uint8_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void MagicCaster_CastWornEnchantment(char* arg0, char* arg1, char* arg2, uint8_t arg3)
{
    uint32_t out1;
    if (arg1 != 0) {
        char* value1 = *reinterpret_cast<char**>(arg0);
        *reinterpret_cast<char**>((arg0 + 0x28)) = arg1;
        (*reinterpret_cast<void (***)(char*)>(arg0))[21](arg0);
        char* value3 = *reinterpret_cast<char**>(arg0);
        *reinterpret_cast<uint32_t*>((arg0 + 0x30)) = 0;
        (*reinterpret_cast<void (***)(char*, char*)>(arg0))[17](arg0, arg1);
        out1 = 0x0;
        MagicCaster_FindTargets_uint(arg0, 0.0f, &out1, arg2, arg3, 0x0);
    }
}
}   // namespace ns_MagicCaster_CastWornEnchantment

// @f4 0x140c63700
namespace ns_MagicCaster_ReleaseCast {
namespace MagicSystem
{
    enum CannotCastReason : int
    {
        NOCAST_OK = 0,
        NOCAST_MAGICKA = 1,
        NOCAST_POWERUSED = 2,
        NOCAST_RANGEDUNDERWATER = 3,
        NOCAST_MULTIPLECAST = 4,
        NOCAST_ITEM_CHARGE = 5,
        NOCAST_CASTWHILESHOUTING = 6,
        NOCAST_SHOUTWHILECASTING = 7,
        NOCAST_SHOUTWHILERECOVERING = 8,
        NOCAST_CUSTOMREASON_START = 100
    };
}

struct BSSoundHandle;

struct Object6;
struct LocalMagicCaster;
struct CastCaster;

class MagicCaster
{
public:
    enum State : int
    {
        FIND_TARGETS = 6,
        RELEASE = 5
    };

    virtual ~MagicCaster();
    virtual void Update();
    virtual void CastSpellImmediate();
    virtual void FindTouchTarget();
    virtual void RequestCastImpl();
    virtual void StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();
    virtual void FinishCastImpl();
    virtual void InterruptCastImpl(int8_t);
    virtual void SpellCast(bool, unsigned int, MagicItem*);
    virtual bool CheckCast(MagicItem*, bool, float&, MagicSystem::CannotCastReason&, bool);
    virtual void GetCasterStatsObject();
    virtual Actor* GetCasterAsActor();
    virtual void GetCasterObjectReference();
    virtual void GetMagicNode();
    virtual void ClearMagicNode();
    virtual void SetCurrentSpellImpl();
    virtual void SelectSpellImpl();
    virtual void DeselectSpellImpl();
    virtual void SetSkipCheckCast();
    virtual void SetCastingTimerForCharge();
    virtual void GetCastingSource();
    virtual bool GetIsDualCasting();

    bool MagicCaster_ReleaseCast(TESBoundObject* apSource, bool abPlayReleaseSound);

    BSTArray<BSSoundHandle, BSTArrayHeapAllocator> hSounds;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hDesiredTarget;
    MagicItem* pCurrentSpell;
    State eState;
    float fCastingTimer;
    float fCurrentSpellCost;
    float fMagnitudeOverride;
    float fNextTargetUpdate;
    float fProjectileTimer;
};

extern void* TESObjectREFR_pPlayerRefr;

void MagicCaster_FinishCast(LocalMagicCaster*);
void BSSoundHandle_Stop(void*);
bool MagicCaster_FindTargets_uint(MagicCaster*, float, unsigned int&, TESBoundObject*, bool, bool);
void MagicCaster_PlayReleaseSound(MagicCaster*, MagicItem*);
float MagicSystem_GetMagicCasterTargetUpdateInterval(void);
Object6* MagicItem_GetAVEffect(void*);
TESForm* MagicSystem_GetMagicFailureSound(unsigned int);
struct BSSoundHandle { unsigned int soundID; bool assumeSuccess; unsigned int state; };
BSSoundHandle* Actor_PlayASound(Actor*, BSSoundHandle*, TESForm*, bool);
const char* MagicSystem_GetCannotCastString(MagicSystem::CannotCastReason);
void SendHUDMessage_ShowHUDMessage(const char*, const char*, bool, bool);
void MagicCaster_InterruptCast(CastCaster*, bool);

typedef unsigned int (*MagicItemSpellTypeFunction)(MagicItem*);
typedef bool (*MagicItemFlagFunction)(MagicItem*);


bool MagicCaster::MagicCaster_ReleaseCast(TESBoundObject* apSource, bool abPlayReleaseSound)
{
    bool success = true;
    MagicItem* spell = this->pCurrentSpell;
    if (spell == nullptr)
    {
        MagicCaster_FinishCast(reinterpret_cast<LocalMagicCaster*>(this));
        success = false;
    }
    else
    {
        BSSoundHandle_Stop(static_cast<uint8_t*>(hSounds.data) + 0x10);

        bool release = eState != FIND_TARGETS;
        eState = RELEASE;
        MagicSystem::CannotCastReason ereason = MagicSystem::NOCAST_OK;
        float feffectStrength = 1.0f;

        bool canCast = CheckCast(spell, GetIsDualCasting(), feffectStrength, ereason, false) ||
            (!release && ereason == MagicSystem::NOCAST_SHOUTWHILERECOVERING);
        union { unsigned int uitargetCount; BSSoundHandle soundHandle; };
        uitargetCount = 0;
        if (canCast && MagicCaster_FindTargets_uint(this, feffectStrength, uitargetCount, apSource, false, false))
        {
            if (release)
            {
                SpellCast(true, uitargetCount, spell);
                if (abPlayReleaseSound)
                    MagicCaster_PlayReleaseSound(this, spell);
                float timer = fCastingTimer;
                fNextTargetUpdate = timer + MagicSystem_GetMagicCasterTargetUpdateInterval();
            }
        }
        else
        {
            Actor* caster = GetCasterAsActor();
            Object6* effect = MagicItem_GetAVEffect(spell);
            uint8_t* vtable = *reinterpret_cast<uint8_t**>(spell);
            unsigned int spellType = (*reinterpret_cast<MagicItemSpellTypeFunction*>(vtable + 0x338))(spell);
            bool isShout = spellType == 8;
            if (caster && effect && !isShout)
            {
                TESForm* sound = MagicSystem_GetMagicFailureSound(spellType);
                if (sound)
                    Actor_PlayASound(caster, new (&soundHandle) BSSoundHandle, sound, true);
            }
            const char* message = MagicSystem_GetCannotCastString(ereason);
            if (caster && caster == TESObjectREFR_pPlayerRefr)
            {
                if (!isShout || (*reinterpret_cast<MagicItemFlagFunction*>(
                    *reinterpret_cast<uint8_t**>(spell) + 0x388))(spell))
                    SendHUDMessage_ShowHUDMessage(message, nullptr, true, true);
            }
            MagicCaster_InterruptCast(reinterpret_cast<CastCaster*>(this), true);
            success = false;
        }
    }
    return success;
}
}   // namespace ns_MagicCaster_ReleaseCast

// @f4 0x140c63910
namespace ns_MagicCaster_InterruptCast {
void BSSoundHandle_Stop(char*);
void MagicCaster_FinishCast(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void MagicCaster_InterruptCast(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x28));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        (*reinterpret_cast<void (***)(char*)>(arg0))[9](arg0);
        char* value4 = *reinterpret_cast<char**>((arg0 + 0x8));
        BSSoundHandle_Stop((value4 + 0x8));
        char* value6 = *reinterpret_cast<char**>((arg0 + 0x8));
        BSSoundHandle_Stop((value6 + 0x10));
        char* value8 = *reinterpret_cast<char**>((arg0 + 0x8));
        BSSoundHandle_Stop((value8 + 0x20));
        char* value10 = *reinterpret_cast<char**>(arg0);
        *reinterpret_cast<uint32_t*>((arg0 + 0x30)) = 9;
        (*reinterpret_cast<void (***)(char*, uint32_t, uint32_t, uint32_t)>(arg0))[10](arg0, 0, 0, 0);
        MagicCaster_FinishCast(arg0);
    }
}
}   // namespace ns_MagicCaster_InterruptCast

// @f4 0x140c63980
namespace ns_MagicCaster_ProcessQuickRelease {
extern "C" float real_3f800000;
extern "C" bool MagicItem_IsPermanent(void* target);
extern "C" void MagicCaster_SetDesiredTarget(void* self, void* source);
extern "C" bool MagicTarget_IsSpellTarget(void* object, void* target);
extern "C" bool MagicCaster_FindTargets_uint(void* self, float scale, int* state, void* data, bool flag, bool preserve);
extern "C" void MagicCaster_InterruptCast(void* self, int value);
extern "C" bool MagicCaster_ReleaseCast(void* self, void* data, int value);

struct SelfState
{
    void** unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
    uint32_t unk30;
    uint32_t unk34;
    float unk38;
    uint32_t pad3c;
    uint32_t unk40;
};

struct CallParams
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    uint32_t unk20;
    bool unk24;
};

struct VTableObject
{
    void** unk00;
};

typedef void (__fastcall* SelfCallFn)(SelfState* self);
typedef void (__fastcall* SelfCallArgFn)(SelfState* self, void* arg);
typedef SelfState* (__fastcall* SelfFetchFn)(SelfState* self);
typedef uint32_t (__fastcall* TargetCheckFn)(VTableObject* target);
typedef VTableObject* (__fastcall* ProviderGetFn)(VTableObject* provider);
typedef void (__fastcall* CompletionFn)(void* target, void* provider, uint32_t arg);

void MagicCaster_ProcessQuickRelease(SelfState* self, CallParams* params)
{
    if (params->unk00 == 0)
        return;

    uint32_t zero = 0;
    void* spell = params->unk00;
    self->unk28 = spell;
    if (spell != 0)
        ((SelfCallFn)self->unk00[0x15])(self);
    else {
        self->unk40 = zero;
        self->unk34 = zero;
        self->unk38 = 1.0f;
    }
    self->unk30 = zero;
    ((SelfCallArgFn)self->unk00[0x11])(self, spell);
    MagicCaster_SetDesiredTarget(self, params->unk08);

    void* provider = params->unk08;
    if (MagicItem_IsPermanent(params->unk00))
    {
        if (provider == 0)
        {
            VTableObject* targetObject = (VTableObject*)params->unk00;
            if (((TargetCheckFn)targetObject->unk00[0x6b])(targetObject) != 0)
                goto failure;
            provider = ((SelfFetchFn)self->unk00[0xc])(self);
            if (provider == 0)
                goto failure;
        }
        VTableObject* providerObject = (VTableObject*)provider;
        void* candidate = ((ProviderGetFn)providerObject->unk00[0x7d])(providerObject);
        if (candidate == 0)
            goto failure;
        if (MagicTarget_IsSpellTarget(candidate, params->unk00))
            goto failure;
        bool flag = params->unk24;
        void* data = params->unk10;
        float scale = real_3f800000;
        int state = (int)zero;
        if (MagicCaster_FindTargets_uint(self, scale, &state, data, flag, zero != 0))
            goto accepted;
        goto failure;
    }
    else
    {
        if (!MagicCaster_ReleaseCast(self, params->unk10, 0))
            goto exit;
    }
accepted:
    {
        CompletionFn completion = (CompletionFn)params->unk18;
        if (completion != 0)
            completion(params->unk00, provider, params->unk20);
    }
    goto exit;
failure:
    MagicCaster_InterruptCast(self, 0);
exit:
    ;
}
}   // namespace ns_MagicCaster_ProcessQuickRelease

// @f4 0x140c64a20
namespace ns_MagicCaster_FindTargets_Explosion {
// The target forwards a query to the request handler, supplying the item's
// extra record and a pair of tuning scalars.  A zero source or item ends it.
extern "C" void MagicCaster_FindTargets_NiPoint3(void* owner, void* extras, void* item, int flags,
                              float itemValue, float sourceValue,
                              bool useItemValue, bool useSourceValue);

void MagicCaster_FindTargets_Explosion(void* owner, const void* source, const void* item)
{
    if (!source || !item)
        return;

    const char* sourceBytes = static_cast<const char*>(source);
    const char* itemBytes = static_cast<const char*>(item);
    float sourceValue = *reinterpret_cast<const float*>(sourceBytes + 0x53c);
    float itemValue = *reinterpret_cast<const float*>(itemBytes + 0x218);

    MagicCaster_FindTargets_NiPoint3(owner, const_cast<char*>(itemBytes + 0xd0),
                  const_cast<void*>(item), 0, itemValue, sourceValue,
                  true, true);
}
}   // namespace ns_MagicCaster_FindTargets_Explosion

// @f4 0x140c65870
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_MagicCaster_ExplodeActor {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

extern __declspec(align(16)) const float DirectX_g_XMIdentityR3[4];
extern const __m128 DirectX_g_XMOne;

struct __declspec(align(16)) AlignedPoint : NiPoint3A {
  AlignedPoint(const NiPoint3 &p) : NiPoint3A(p) {}
  AlignedPoint(float x, float y, float z) { this->x = x; this->y = y; this->z = z; }
  AlignedPoint(__m128 v) { _mm_store_ps(&x, v); }
  operator __m128() const { return _mm_load_ps(&x); }
  AlignedPoint operator*(const float &s) const { return _mm_mul_ps(*this, _mm_set1_ps(s)); }
  AlignedPoint operator+(const AlignedPoint &p) const { return _mm_add_ps(*this, p); }
};
struct __declspec(align(16)) PackedVector {
  float cells[4];
  PackedVector(__m128 v) { _mm_store_ps(cells, v); }
  operator __m128() const { return _mm_load_ps(cells); }
};

struct RotationRows {
  struct Row {
    float cells[4];
    operator __m128() const { return _mm_load_ps(cells); }
    Row &operator=(__m128 v) {
      _mm_store_ps(cells, v);
      return *this;
    }
  };
  __declspec(align(16)) Row row[3];

  AlignedPoint apply(const NiPoint3 &v) const {
    return AlignedPoint(v.x * row[0].cells[0] + v.y * row[1].cells[0] + v.z * row[2].cells[0],
                        v.x * row[0].cells[1] + v.y * row[1].cells[1] + v.z * row[2].cells[1],
                        v.x * row[0].cells[2] + v.y * row[1].cells[2] + v.z * row[2].cells[2]);
  }
  PackedVector rotate(__m128 v) const {
    RotationRows weighted;
    weighted.row[1] = _mm_mul_ps(row[1], _mm_shuffle_ps(v, v, 0x55));
    weighted.row[0] = _mm_mul_ps(row[0], _mm_shuffle_ps(v, v, 0));
    weighted.row[2] = _mm_mul_ps(row[2], _mm_shuffle_ps(v, v, 0xaa));
    return _mm_add_ps(
        _mm_add_ps(static_cast<__m128>(weighted.row[0]), static_cast<__m128>(weighted.row[1])),
        static_cast<__m128>(weighted.row[2]));
  }
};


// Keep the inverse in aligned rows until the scalar point multiplication.
struct PackedTransform {
  RotationRows rotation;
  NiPoint3 translate;
  float scale;
  PackedTransform() : scale(1.0f) {}
  static __forceinline void inverse(const NiTransform &world, PackedTransform &result) {
    RotationRows matrix;
    matrix.row[0] = _mm_load_ps(world.m_Rotate.m_pEntry[0].m_pt);
    matrix.row[1] = _mm_load_ps(world.m_Rotate.m_pEntry[1].m_pt);
    matrix.row[2] = _mm_load_ps(world.m_Rotate.m_pEntry[2].m_pt);
    RotationRows inv;
    const __m128 fourth = _mm_load_ps(DirectX_g_XMIdentityR3);
    PackedVector ab = _mm_shuffle_ps(matrix.row[0], matrix.row[1], 0x44);
    PackedVector abHigh = _mm_shuffle_ps(matrix.row[0], matrix.row[1], 0xee);
    PackedVector cd = _mm_shuffle_ps(matrix.row[2], fourth, 0x44);
    __m128 origin = _mm_load_ps(&world.m_Translate.x);
    PackedVector cdHigh = _mm_shuffle_ps(matrix.row[2], fourth, 0xee);
    inv.row[0] = _mm_shuffle_ps(ab, cd, 0x88);
    inv.row[1] = _mm_shuffle_ps(ab, cd, 0xdd);
    inv.row[2] = _mm_shuffle_ps(abHigh, cdHigh, 0x88);
    __m128 reciprocal = _mm_div_ps(DirectX_g_XMOne, _mm_shuffle_ps(origin, origin, 0xff));
    __m128 negative = _mm_sub_ps(_mm_setzero_ps(), origin);
    __m128 offset = inv.rotate(negative);
    offset = _mm_mul_ps(offset, reciprocal);
    offset = _mm_shuffle_ps(offset, offset, 0x27);
    offset = _mm_move_ss(offset, reciprocal);
    __m128 translated = _mm_shuffle_ps(offset, offset, 0x27);

    result.rotation = inv;
    _mm_store_ps(&result.translate.x, translated);
  }
  AlignedPoint apply(const NiPoint3 &p) const {
    AlignedPoint offset(translate);
    return rotation.apply(p) * scale + offset;
  }
};
struct BGSExplosionData {
  char effectsAndProjectile[0x44];
  float force;
};
class BGSExplosion {
public:
  BGSExplosionData *GetData();
};
class EffectSetting {
public:
  char effectState[0xe8];
  BGSExplosion *explosion;
};
class EffectItem {
public:
  char magnitudeAreaDuration[0x10];
  EffectSetting *pEffectSetting;
};
struct NiAVObject {
  char hierarchyAndLocalTransform[0x70];
  NiTransform world;
};
extern void AIProcess_KnockExplosion(AIProcess *self, Actor *apActor, const NiPoint3 &aSourceLocation, float afMagnitude);

// The reference calls use the primary virtual table, including the hidden point results.
struct ReferenceMethods {
  void *before3D[140];
  NiAVObject *(*Get3D)(TESObjectREFR *);
  void *beforeBounds[6];
  NiPoint3 *(*GetBoundMin)(TESObjectREFR *, NiPoint3 *);
  NiPoint3 *(*GetBoundMax)(TESObjectREFR *, NiPoint3 *);
};
static inline ReferenceMethods *Methods(TESObjectREFR *ref) {
  return *reinterpret_cast<ReferenceMethods **>(ref);
}
static inline float GetHeight(TESObjectREFR *ref) {
  NiPoint3 high, low;
  const NiPoint3 &maxBound = *Methods(ref)->GetBoundMax(ref, &high);
  return maxBound.z - Methods(ref)->GetBoundMin(ref, &low)->z;
}

class MagicCaster;
struct MagicCasterMethods {
  void *beforeCaster[13];
  TESObjectREFR *(*GetCaster)(MagicCaster *);
};
extern SettingT<GameSettingCollection> fMagicExplosionPowerMax, fMagicExplosionPowerMin;
class MagicCaster {
public:
  MagicCasterMethods *methods;
  void ExplodeActor(Actor *apTargetActor, NiPoint3 aSourceLoc, EffectItem *apDominantEffect);
};
// src: PC_PDB_2019 0x140c65870
void MagicCaster::ExplodeActor(Actor *apTargetActor, NiPoint3 aSourceLoc, EffectItem *apDominantEffect) {
  float height = GetHeight(apTargetActor);
  NiPoint3 target(apTargetActor->data.Location);
  target.z += height * 0.75f;
  float power;
  if (apDominantEffect && apDominantEffect->pEffectSetting && apDominantEffect->pEffectSetting->explosion)
    power = apDominantEffect->pEffectSetting->explosion->GetData()->force;
  else
    power = 0.0f;
  if (power > fMagicExplosionPowerMax.uValue.f)
    power = fMagicExplosionPowerMax.uValue.f;
  if (power > fMagicExplosionPowerMin.uValue.f) {
    AIProcess_KnockExplosion(apTargetActor->pCurrentProcess, apTargetActor, aSourceLoc, power);
  } else if (power > 0.0f) {
    TESObjectREFR *caster = methods->GetCaster(this);
    if (caster) {
      NiAVObject *root = Methods(caster)->Get3D(caster);
      if (root) {
        PackedTransform t;
        PackedTransform::inverse(root->world, t);
        t.apply(aSourceLoc);
        t.apply(target);
      }
    }
  }
}
}   // namespace ns_MagicCaster_ExplodeActor
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140c66130
namespace ns_MagicCaster_CheckCast {
// The base caster's cast check: nothing stops the cast, so the effect strength is full (1.0) and the reason is
// none (0), each written only where the caller asked for it.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


class MagicItem;

// Private stand-in until include/ has the type.
// src: RTTI (MagicCaster)
class MagicCaster
{
public:
    virtual ~MagicCaster();
    // reason: MagicSystem::CannotCastReason (src: CommonLibF4 Actor.h), 0 when the cast may go ahead
    bool CheckCast(MagicItem* spell, bool dualCast, float* effectStrength, uint32_t* reason);
};

bool MagicCaster::CheckCast(MagicItem* spell, bool dualCast, float* effectStrength, uint32_t* reason)
{
    if (effectStrength)
        *effectStrength = 1.0f;
    if (reason)
        *reason = 0;
    return true;
}
}   // namespace ns_MagicCaster_CheckCast

// @f4 0x140c66160
namespace ns_MagicCaster_GetCasterAsActor {
class ExtraMagicCaster;

int MagicCaster_GetCasterAsActor(const ExtraMagicCaster*)
{
    return 0;
}
}   // namespace ns_MagicCaster_GetCasterAsActor

// @f4 0x140c66170
namespace ns_MagicCaster_GetCasterObjectReference {
struct ResourceProvider
{
    virtual void Reserved00();
    virtual void Reserved01();
    virtual void Reserved02();
    virtual void Reserved03();
    virtual void Reserved04();
    virtual void Reserved05();
    virtual void Reserved06();
    virtual void Reserved07();
    virtual void Reserved08();
    virtual void Reserved09();
    virtual void Reserved10();
    virtual void Reserved11();
    virtual void* GetPrimaryResource();
    virtual void* GetFallbackResource();

    void* MagicCaster_GetCasterObjectReference(void** fallback);
};

void* ResourceProvider::MagicCaster_GetCasterObjectReference(void** fallback)
{
    void* primary = GetPrimaryResource();
    if (fallback)
    {
        *fallback = GetFallbackResource();
    }
    if (!primary)
    {
        return GetFallbackResource();
    }
    return primary;
}
}   // namespace ns_MagicCaster_GetCasterObjectReference

// @f4 0x140c661e0
namespace ns_MagicCaster_GetMagicCasterFormID {
class DispatchInterface_9 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t MagicCaster_GetMagicCasterFormID(uint64_t arg1)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_9*>(arg1)->Invoke(0);
    if (!(callResult1 == 0)) {
        const uint32_t value3 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x14);
        return static_cast<uint64_t>(value3);
    }
    return callResult1;
}
}   // namespace ns_MagicCaster_GetMagicCasterFormID

// @f4 0x140c66210
namespace ns_MagicCaster_GetMagicCasterByNumericID {
class MagicCaster_GetMagicCasterByNumericID_Target
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk03A();
    virtual void Unk03B();
    virtual void Unk03C();
    virtual void Unk03D();
    virtual void Unk03E();
    virtual void Unk03F();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk04A();
    virtual void Unk04B();
    virtual void Unk04C();
    virtual void Unk04D();
    virtual void Unk04E();
    virtual void Unk04F();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk05A();
    virtual void Unk05B();
    virtual void Unk05C();
    virtual void Unk05D();
    virtual void Unk05E();
    virtual void Unk05F();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk06A();
    virtual void Unk06B();
    virtual void Unk06C();
    virtual void Unk06D();
    virtual void Unk06E();
    virtual void Unk06F();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk07A();
    virtual void Unk07B();
    virtual void* GetValue(int32_t which); // 0x3e0
};

class MagicCaster_GetMagicCasterByNumericID_Holder
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual MagicCaster_GetMagicCasterByNumericID_Target* GetTarget(); // 0x198
};

MagicCaster_GetMagicCasterByNumericID_Holder* TESForm_GetFormByNumericID(); // the current holder

// Reasoned: value 4 of the current holder's target, or NULL.
void* MagicCaster_GetMagicCasterByNumericID()
{
    MagicCaster_GetMagicCasterByNumericID_Holder* holder = TESForm_GetFormByNumericID();
    if (holder)
    {
        MagicCaster_GetMagicCasterByNumericID_Target* target = holder->GetTarget();
        if (target)
            return target->GetValue(4);
    }
    return NULL;
}
}   // namespace ns_MagicCaster_GetMagicCasterByNumericID

// @f4 0x140c66260
namespace ns_MagicCaster_SetCurrentSpell {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void MagicCaster_SetCurrentSpell(char* arg0, char* arg1)
{
    *reinterpret_cast<char**>((arg0 + 0x28)) = arg1;
    if (arg1 != 0) {
        char* value1 = *reinterpret_cast<char**>(arg0);
        (*reinterpret_cast<void (***)(char*)>(arg0))[21](arg0);
    } else {
        *reinterpret_cast<uint32_t*>((arg0 + 0x40)) = 0;
        *reinterpret_cast<uint32_t*>((arg0 + 0x34)) = 0;
        *reinterpret_cast<uint32_t*>((arg0 + 0x38)) = 0x3F800000;
    }
    char* value3 = *reinterpret_cast<char**>(arg0);
    *reinterpret_cast<uint32_t*>((arg0 + 0x30)) = 0;
    (*reinterpret_cast<void (***)(char*, char*)>(arg0))[17](arg0, arg1);
}
}   // namespace ns_MagicCaster_SetCurrentSpell

// @f4 0x140c662c0
namespace ns_MagicCaster_SetCurrentSpellImpl {
class NonActorMagicCaster;

// src: RTTI (slot 17 of NonActorMagicCaster's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void MagicCaster_SetCurrentSpellImpl(NonActorMagicCaster* object)
{
}
}   // namespace ns_MagicCaster_SetCurrentSpellImpl

// @f4 0x140c66310
namespace ns_MagicCaster_SetDesiredTarget {
// addr: 0x140c66310
// src: reasoned; PC_PDB_2019 0x140c66310 (MagicCaster::SetDesiredTarget)

struct LocalTESObjectREFR;

// null handle value
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

// BSPointerHandle<TESObjectREFR>
struct ObjectRefHandle {
    uint32_t iBits;

    // the null handle object
    static const ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;

    ObjectRefHandle() : iBits(ns_MagicCaster_SetDesiredTarget::BSUntypedPointerHandle_21_5_hNull) {}
    ObjectRefHandle(const ObjectRefHandle& arHandle) : iBits(arHandle.iBits) {}
    ObjectRefHandle& operator=(const ObjectRefHandle& arHandle)
    {
        iBits = arHandle.iBits;
        return *this;
    }
};

struct HandleManagerInterface {
    // BSPointerHandleManagerInterface<TESObjectREFR>::CreateHandle
    static ObjectRefHandle BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(LocalTESObjectREFR* apObject);
};

struct LocalTESObjectREFR {
    uint8_t pad00[0x28];
    uint32_t uiRefCount;

    ObjectRefHandle GetHandle()
    {
        if (!(uiRefCount & 0x3ff)) {
            return ObjectRefHandle::BSUntypedPointerHandle_21_5_hNull;
        }
        const ObjectRefHandle& rHandle = HandleManagerInterface::BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(this);
        return rHandle;
    }
};

struct LocalMagicCaster {
    virtual ~LocalMagicCaster();
    uint8_t pad08[0x18];
    ObjectRefHandle hDesiredTarget;

    void MagicCaster_SetDesiredTarget(LocalTESObjectREFR* apDesiredTarget);
};

void LocalMagicCaster::MagicCaster_SetDesiredTarget(LocalTESObjectREFR* apDesiredTarget)
{
    hDesiredTarget = apDesiredTarget ? apDesiredTarget->GetHandle() : ObjectRefHandle();
}
}   // namespace ns_MagicCaster_SetDesiredTarget

// @f4 0x140c66390
namespace ns_MagicCaster_SelectSpell {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
};


void MagicCaster_SelectSpell(Object* apArg1)
{
    apArg1->vf18();
}
}   // namespace ns_MagicCaster_SelectSpell

// @f4 0x140c663a0
namespace ns_MagicCaster_SelectSpellImpl {
class NonActorMagicCaster;

// src: RTTI (slot 18 of NonActorMagicCaster's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void MagicCaster_SelectSpellImpl(NonActorMagicCaster* object)
{
}
}   // namespace ns_MagicCaster_SelectSpellImpl

// @f4 0x140c663b0
namespace ns_MagicCaster_DeselectSpell {
class DispatchInterface_6a {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface_15 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual uint64_t Invoke(uint8_t) = 0;
};
uint64_t BSSoundHandle_Stop(uint64_t);
class DispatchInterface_54 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual uint64_t Invoke(uint32_t, uint32_t, uint32_t) = 0;
};
uint64_t MagicCaster_FinishCast(uint64_t);

uint64_t MagicCaster_DeselectSpell(uint64_t arg1)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (!(value61 == 0)) {
        const uint64_t value161 = *reinterpret_cast<const uint64_t*>(arg1);
        reinterpret_cast<DispatchInterface_15*>(arg1)->Invoke(1);
        const uint64_t value241 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        BSSoundHandle_Stop((value241 + 8));
        const uint64_t value371 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        BSSoundHandle_Stop((value371 + 16));
        const uint64_t value501 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        BSSoundHandle_Stop((value501 + 0x20));
        const uint64_t value631 = *reinterpret_cast<const uint64_t*>(arg1);
        *reinterpret_cast<uint32_t*>(arg1 + 0x30) = 9;
        reinterpret_cast<DispatchInterface_54*>(arg1)->Invoke(0, 0, 0);
        MagicCaster_FinishCast(arg1);
    }
    return reinterpret_cast<DispatchInterface_6a*>(arg1)->Invoke();
}
}   // namespace ns_MagicCaster_DeselectSpell

// @f4 0x140c66430
namespace ns_MagicCaster_DeselectSpellImpl {
class NonActorMagicCaster;

// src: RTTI (slot 19 of NonActorMagicCaster's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void MagicCaster_DeselectSpellImpl(NonActorMagicCaster* object)
{
}
}   // namespace ns_MagicCaster_DeselectSpellImpl

// @f4 0x140c66440
namespace ns_MagicCaster_SetCastingTimerForCharge {
extern "C" float MagicFormulas_CalcDualCastingTime(void* self, float value);

struct Cls {
    void* vtable;
    uint8_t unk08[0x20];
    void* ptr28;
    uint8_t unk30[0x4];
    float f34;
};

extern "C" void MagicCaster_SetCastingTimerForCharge(Cls* self)
{
    void* p = self->ptr28;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        typedef float (*Fn3c0)(void*);
        float v = reinterpret_cast<Fn3c0>(vt[0x3c0 / 8])(p);
        self->f34 = v;
        void** svt = *reinterpret_cast<void***>(self);
        typedef bool (*Fnb8)(void*);
        if (reinterpret_cast<Fnb8>(svt[0xb8 / 8])(self)) {
            void** svt2 = *reinterpret_cast<void***>(self);
            typedef void* (*Fn68)(void*);
            void* r = reinterpret_cast<Fn68>(svt2[0x68 / 8])(self);
            void* arg;
            if (r != nullptr) {
                arg = reinterpret_cast<uint8_t*>(r) + 0x58;
            } else {
                arg = nullptr;
            }
            float v2 = MagicFormulas_CalcDualCastingTime(arg, self->f34);
            self->f34 = v2;
        }
    }
}
}   // namespace ns_MagicCaster_SetCastingTimerForCharge

// @f4 0x140c664b0
namespace ns_MagicCaster_SetNextTargetUpdate {
float MagicSystem_GetMagicCasterTargetUpdateInterval();

float MagicCaster_SetNextTargetUpdate(uint64_t arg1)
{
    const float value111 = *reinterpret_cast<const float*>(arg1 + 0x34);
    const float callResult191 = MagicSystem_GetMagicCasterTargetUpdateInterval();
    *reinterpret_cast<float*>(arg1 + 0x40) = (callResult191 + value111);
    return (callResult191 + value111);
}
}   // namespace ns_MagicCaster_SetNextTargetUpdate

// @f4 0x140c664f0
namespace ns_MagicCaster_GetCastingSource {
class NonActorMagicCaster;

int MagicCaster_GetCastingSource(const NonActorMagicCaster*)
{
    return 0;
}
}   // namespace ns_MagicCaster_GetCastingSource

// @f4 0x140c66500
namespace ns_MagicCaster_SaveGame {
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: PC_PDB_2019
class Actor : public TESObjectREFR
{
};

class HandleManager;

// src: PC_PDB_2019 (NiPointer<T>; released explicitly here)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: symbol map (BSPointerHandleManagerInterface<T, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPointer);
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: reasoned name (a looked-up pointer that holds one handle reference)
template <class T>
struct HandlePointer
{
    T* m_pointer;
};

// src: reasoned name (resolves a handle to a counted pointer)
template <class T>
inline HandlePointer<T> LookupHandle(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle)
{
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > handle = arHandle;
    NiPointer<T> sppointer;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, sppointer);
    HandlePointer<T> result;
    result.m_pointer = sppointer.m_pObject;
    return result;
}

// src: PC_PDB_2019
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* apForm, uint32_t auiFlags);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiFlags);

    // writes count copies of a value; values wider than 8 bytes go through SaveDataEndian
    template <class T>
    void Write(const T& aValue, uint32_t auiCount = 1)
    {
        for (uint32_t i = 0; i < auiCount; ++i) {
            if (sizeof(T) > 8) {
                SaveDataEndian(&aValue, sizeof(T), sizeof(T), 0);
            } else {
                const T copy = aValue;
                const uint32_t uiSize = m_size + sizeof(T);
                if (uiSize > m_capacity)
                    ExpandBuffer(uiSize);
                *(T*)(m_buffer + m_size) = copy;
                m_size = uiSize;
            }
        }
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t Header[0x10];       // 18 BGSSaveLoadFormHeader
    TESForm* pForm;             // 28
};

class MagicItem;

// src: PC_PDB_2019
class MagicCaster
{
public:
    // src: PC_PDB_2019
    enum State
    {
        STATE_NONE = 0,
    };

    virtual ~MagicCaster();
    virtual void vm01();
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void vm06();
    virtual void vm07();
    virtual void vm08();
    virtual void vm09();
    virtual void vm10();
    virtual void vm11();
    virtual void vm12();
    virtual void vm13();
    virtual void vm14();
    virtual void vm15();
    virtual void vm16();
    virtual void vm17();
    virtual void vm18();
    virtual void vm19();
    virtual void vm20();
    virtual void vm21();
    virtual void vm22();
    virtual void vm23();
    virtual void vm24();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);    // slot 25

    uint8_t hSounds[0x20 - 0x08];               // 08 BSTArray<BSSoundHandle>
    ObjectRefHandle hDesiredTarget;             // 20
    MagicItem* pCurrentSpell;                   // 28
    State eState;                               // 30
    float fCastingTimer;                        // 34
    float fCurrentSpellCost;                    // 38
    float fMagnitudeOverride;                   // 3c
    float fNextTargetUpdate;                    // 40
    float fProjectileTimer;                     // 44
};

// src: PC_PDB_2019 0x140c66500
void MagicCaster::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->SaveDataEndian(&eState, 4, 4, 0);
    apSaveGameBuffer->SaveFormID((const TESForm*)pCurrentSpell, 0);
    apSaveGameBuffer->Write(fCastingTimer);
    apSaveGameBuffer->Write(fCurrentSpellCost);
    HandlePointer<TESObjectREFR> spdesiredTarget = LookupHandle(hDesiredTarget);
    apSaveGameBuffer->SaveFormID(spdesiredTarget.m_pointer, 0);
    if (spdesiredTarget.m_pointer)
        spdesiredTarget.m_pointer->DecRefCount();
    apSaveGameBuffer->Write(fProjectileTimer);
}
}   // namespace ns_MagicCaster_SaveGame

// @f4 0x140c66630
namespace ns_MagicCaster_LoadGame {
class MagicItem : public TESForm {};

struct Buffer
{
    bool BGSLoadGameBuffer_LoadDataEndian(void* data, unsigned size, unsigned align) throw();
    void BGSLoadGameBuffer_LoadFormID(unsigned* value) throw();
    void BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(unsigned* value) throw();
};

TESForm* TESForm_GetFormByNumericID(unsigned formId) throw();

struct Owner
{
    void* field00;
    void* field08;
    unsigned field10, field14;
    unsigned field18, field1c;
    unsigned field20, field24;
    MagicItem* magic;               // 0x28
    unsigned field30;
    unsigned field34;
    unsigned field38;
    unsigned pad3c, pad40;
    unsigned field44;

    bool MagicCaster_LoadGame(Buffer* b);
};

bool Owner::MagicCaster_LoadGame(Buffer* b)
{
    b->BGSLoadGameBuffer_LoadDataEndian(&field30, 4, 4);
    {
        unsigned id = 0;
        b->BGSLoadGameBuffer_LoadFormID(&id);
        magic = dynamic_cast<MagicItem*>(TESForm_GetFormByNumericID(id));
    }
    b->BGSLoadGameBuffer_LoadDataEndian(&field34, 4, 4);
    b->BGSLoadGameBuffer_LoadDataEndian(&field38, 4, 4);
    b->BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(&field20);
    return b->BGSLoadGameBuffer_LoadDataEndian(&field44, 4, 4);
}
}   // namespace ns_MagicCaster_LoadGame

// @f4 0x140c66700
namespace ns_MagicCaster_FinishLoadGame {
// After a game load: when the caster holds a magic item, runs the virtual at +0xE0 for each of the indices 0 to 4
// with that item.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// src: RTTI (MagicItem)
class MagicItem;

// src: RTTI (BGSLoadGameBuffer)
class BGSLoadGameBuffer;

// src: RTTI (MagicCaster); virtual slots by their vtable offset
class MagicCaster
{
public:
    virtual ~MagicCaster();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknownVirtual028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0A0();
    virtual void unknown0A8();
    virtual void unknown0B0();
    virtual void unknown0B8();
    virtual void unknown0C0();
    virtual void unknown0C8();
    virtual void unknown0D0();
    virtual void FinishLoadGame(BGSLoadGameBuffer* buffer);
    virtual void unknown0E0(int32_t index, MagicItem* item);

    unsigned char unknown008[0x20];
    MagicItem* unknown028;   // 028
};

void MagicCaster::FinishLoadGame(BGSLoadGameBuffer* buffer)
{
    MagicItem* item = unknown028;
    if (item)
    {
        for (int32_t i = 0; i <= 4; ++i)
        {
            unknown0E0(i, item);
        }
    }
}
}   // namespace ns_MagicCaster_FinishLoadGame

// @f4 0x140c668d0
namespace ns_MagicCaster_GetSoundHandle {
struct Object
{
    uint64_t* MagicCaster_GetSoundHandle(uint32_t index) const;

    uint8_t unk00[0x8];
    uint64_t* items; // 0x08
};

// The address of the item at the index.
uint64_t* Object::MagicCaster_GetSoundHandle(uint32_t index) const
{
    return &items[index];
}
}   // namespace ns_MagicCaster_GetSoundHandle

// @f4 0x140c668f0
namespace ns_MagicCaster_PrepareCastingSounds {
extern "C" void MagicCaster_PrepareCastingSounds(void* self, void* arg)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    for (int i = 0; i <= 4; ++i) {
        void** vtable = *reinterpret_cast<void***>(p);
        typedef void (*VFunc)(void*, int, void*);
        VFunc func = reinterpret_cast<VFunc>(vtable[0xE0 / 8]);
        func(p, i, arg);
    }
}
}   // namespace ns_MagicCaster_PrepareCastingSounds

// @f4 0x140c66940
namespace ns_MagicCaster_StopCastingSounds {
struct Object;
struct Type1_8;

struct Object
{
	char pad00[0x8];
	Type1_8* p8;
};

struct Type1_8
{
	char pad00[0x8];
};

void BSSoundHandle_Stop(Type1_8*);

void MagicCaster_StopCastingSounds(Object* apThis)
{
	unsigned int v0;
	v0 = 0;
	do
	{
	BSSoundHandle_Stop(&apThis->p8[(unsigned __int64)v0]);
	v0 = v0 + 1;
	} while ((int)(v0) <= 4);
}
}   // namespace ns_MagicCaster_StopCastingSounds

// @f4 0x140c66980
namespace ns_MagicCaster_PrepareSound {
// src: PC_PDB_2019 0x140c66980
//
// MagicCaster::PrepareSound: looks up the sound the current spell makes for one
// of the magic system's sound ids, releases the handle the caster kept for that
// id, and starts the sound on the caster's reference so it follows it.
//
// Only the engine types this function touches are declared below, with the
// layouts the pack gives and the virtual tables of the executable.

namespace MagicSystem
{
enum SoundID
{
	kSoundID_None = 0
};
}

class NiAVObject;
class BGSSoundDescriptorForm;
class EffectSetting;
class MagicTarget;
class TESObjectREFR;

// The interface the audio manager starts a sound from. The per-playback data it
// can carry along is nested in it.
class BSISoundDescriptor
{
public:
	struct ExtraResolutionData;

	virtual void Reserved00();
	virtual void Reserved01();
	virtual void Reserved02();
};

// A running sound: the handle id plus its flags.
class BSSoundHandle
{
public:
	bool Release(bool abFadeOut);
	void SetObjectToFollow(NiAVObject* apObject);

	uint32_t uiHandle;   // +0
	uint32_t uiFlags;    // +4
};

// The audio manager. Only the one query this function makes is declared.
class BSAudioManager
{
public:
	float GetListenerDistance(const NiPoint3& arPosition) const;
	bool GetSoundHandle(BSSoundHandle& arHandle, const BSISoundDescriptor& arDescriptor,
	                    float afDistance, unsigned int auiType, BSISoundDescriptor::ExtraResolutionData* apExtraData);
};

// BSAudioManager::QPlatformInstance
BSAudioManager* BSAudioManager_QInstance();

// The header every game object starts with: the virtual table, the form id, the
// type and flags, and the file the form came from.
class TESForm
{
public:
	virtual void Reserved00();
	virtual void Reserved01();
	virtual void Reserved02();

	uint32_t m_formID;        // +8
	uint32_t m_formType;      // +0xc
	uint32_t m_formFlags;     // +0x10
	void*    m_pParentFile;   // +0x18
};

// A sound descriptor that is also a form: the descriptor interface sits after
// the form header.
class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor
{
};

// The magic item's effect setting; its sound table is what PrepareSound reads.
class EffectSetting
{
public:
	BGSSoundDescriptorForm* GetSound(MagicSystem::SoundID aeID) const;
};

// The spell being cast.
class MagicItem
{
public:
	EffectSetting* GetAVEffect();
};

// The engine's dynamic array: the allocator's block comes first, the element
// count last. Only the element access this function makes is declared here; the
// shared header owns the allocator and the count.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

// A pointer handle the caster keeps for its desired target.
struct BSPointerHandle
{
	uint64_t m_handle;
};

// A reference in the world. The table is walked by the reference's own
// interface; the node accessor this function calls sits at 0x460, and the
// position its 3D is measured from at 0xd0.
class TESObjectREFR
{
public:
	virtual void Reserved000();
	virtual void Reserved001();
	virtual void Reserved002();
	virtual void Reserved003();
	virtual void Reserved004();
	virtual void Reserved005();
	virtual void Reserved006();
	virtual void Reserved007();
	virtual void Reserved008();
	virtual void Reserved009();
	virtual void Reserved010();
	virtual void Reserved011();
	virtual void Reserved012();
	virtual void Reserved013();
	virtual void Reserved014();
	virtual void Reserved015();
	virtual void Reserved016();
	virtual void Reserved017();
	virtual void Reserved018();
	virtual void Reserved019();
	virtual void Reserved020();
	virtual void Reserved021();
	virtual void Reserved022();
	virtual void Reserved023();
	virtual void Reserved024();
	virtual void Reserved025();
	virtual void Reserved026();
	virtual void Reserved027();
	virtual void Reserved028();
	virtual void Reserved029();
	virtual void Reserved030();
	virtual void Reserved031();
	virtual void Reserved032();
	virtual void Reserved033();
	virtual void Reserved034();
	virtual void Reserved035();
	virtual void Reserved036();
	virtual void Reserved037();
	virtual void Reserved038();
	virtual void Reserved039();
	virtual void Reserved040();
	virtual void Reserved041();
	virtual void Reserved042();
	virtual void Reserved043();
	virtual void Reserved044();
	virtual void Reserved045();
	virtual void Reserved046();
	virtual void Reserved047();
	virtual void Reserved048();
	virtual void Reserved049();
	virtual void Reserved050();
	virtual void Reserved051();
	virtual void Reserved052();
	virtual void Reserved053();
	virtual void Reserved054();
	virtual void Reserved055();
	virtual void Reserved056();
	virtual void Reserved057();
	virtual void Reserved058();
	virtual void Reserved059();
	virtual void Reserved060();
	virtual void Reserved061();
	virtual void Reserved062();
	virtual void Reserved063();
	virtual void Reserved064();
	virtual void Reserved065();
	virtual void Reserved066();
	virtual void Reserved067();
	virtual void Reserved068();
	virtual void Reserved069();
	virtual void Reserved070();
	virtual void Reserved071();
	virtual void Reserved072();
	virtual void Reserved073();
	virtual void Reserved074();
	virtual void Reserved075();
	virtual void Reserved076();
	virtual void Reserved077();
	virtual void Reserved078();
	virtual void Reserved079();
	virtual void Reserved080();
	virtual void Reserved081();
	virtual void Reserved082();
	virtual void Reserved083();
	virtual void Reserved084();
	virtual void Reserved085();
	virtual void Reserved086();
	virtual void Reserved087();
	virtual void Reserved088();
	virtual void Reserved089();
	virtual void Reserved090();
	virtual void Reserved091();
	virtual void Reserved092();
	virtual void Reserved093();
	virtual void Reserved094();
	virtual void Reserved095();
	virtual void Reserved096();
	virtual void Reserved097();
	virtual void Reserved098();
	virtual void Reserved099();
	virtual void Reserved100();
	virtual void Reserved101();
	virtual void Reserved102();
	virtual void Reserved103();
	virtual void Reserved104();
	virtual void Reserved105();
	virtual void Reserved106();
	virtual void Reserved107();
	virtual void Reserved108();
	virtual void Reserved109();
	virtual void Reserved110();
	virtual void Reserved111();
	virtual void Reserved112();
	virtual void Reserved113();
	virtual void Reserved114();
	virtual void Reserved115();
	virtual void Reserved116();
	virtual void Reserved117();
	virtual void Reserved118();
	virtual void Reserved119();
	virtual void Reserved120();
	virtual void Reserved121();
	virtual void Reserved122();
	virtual void Reserved123();
	virtual void Reserved124();
	virtual void Reserved125();
	virtual void Reserved126();
	virtual void Reserved127();
	virtual void Reserved128();
	virtual void Reserved129();
	virtual void Reserved130();
	virtual void Reserved131();
	virtual void DetachHavok();
	virtual void InitHavok();
	virtual NiAVObject* Load3D(bool abBackground);
	virtual void Release3DRelatedData();
	virtual void Set3D(NiAVObject* apNode, bool abBackground);
	virtual bool ShouldBackgroundClone() const;
	virtual void Reserved138();
	virtual NiAVObject* Get3D() const;
	virtual NiAVObject* Get3D(bool abBackground) const;
};

// The position a reference's 3D sits at; the members before it are not part of
// what this function reads.
inline NiPoint3& PositionOf(TESObjectREFR* apRefr)
{
	return *(NiPoint3*)((char*)apRefr + 0xd0);
}

class MagicCaster
{
public:
	virtual ~MagicCaster();
	virtual void Update(float afTime);
	virtual void Reserved02();
	virtual MagicTarget* FindTouchTarget();
	virtual void RequestCastImpl();
	virtual void Reserved05();
	virtual void StartReadyImpl();
	virtual void Reserved07();
	virtual void Reserved08();
	virtual void Reserved09();
	virtual void Reserved10();
	virtual void Reserved11();
	virtual TESObjectREFR* GetCasterRefr();
	virtual void PrepareSound(MagicSystem::SoundID aeID, MagicItem* apSpell);

	BSTArray<BSSoundHandle, BSTArrayHeapAllocator> hSounds;   // +8
	BSPointerHandle hDesiredTarget;                           // +0x20
	MagicItem* pCurrentSpell;                                 // +0x28
};

void MagicCaster::PrepareSound(MagicSystem::SoundID aeID, MagicItem* apSpell)
{
	MagicItem* pSpell = apSpell ? apSpell : pCurrentSpell;
	EffectSetting* pEffect = pSpell ? pSpell->GetAVEffect() : NULL;
	BGSSoundDescriptorForm* pSound = pEffect ? pEffect->GetSound(aeID) : NULL;

	BSSoundHandle& hSound = hSounds[aeID];
	hSound.Release(true);

	TESObjectREFR* pRefr = GetCasterRefr();
	if (pSound && pRefr)
	{
		float fDistance = BSAudioManager_QInstance()->GetListenerDistance(PositionOf(pRefr));
		BSAudioManager_QInstance()->GetSoundHandle(hSound, *pSound, fDistance, 0, NULL);
		hSound.SetObjectToFollow(pRefr->Get3D());
	}
}
}   // namespace ns_MagicCaster_PrepareSound

// @f4 0x140c66a70
namespace ns_MagicCaster_PlaySound {
// One stored element (8 bytes).  src: reasoned name
struct Element {
    char bytes[8];
};

// The object returned by the owner's getter.  src: reasoned name
struct Value {
    char pad00[0xD0];
    char fieldD0;  // +0xD0
};

// The owner with the two virtual slots.  src: reasoned name
struct Owner {
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void Unused07();
    virtual void Unused08();
    virtual void Unused09();
    virtual void Unused10();
    virtual void Unused11();
    virtual Value* Get();                 // slot 0x60
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Reset(uint32_t index, int zero);  // slot 0xE0
    Element* elements;  // +0x08
};

// Tests the element.  src: reasoned name
extern "C" bool BSSoundHandle_IsValid(Element* element);

// Tests the element's state.  src: reasoned name
extern "C" bool BSSoundHandle_IsPlaying(Element* element);

// Releases the element's state.  src: reasoned name
extern "C" void BSSoundHandle_Stop(Element* element);

// Binds the value's payload to the element.  src: reasoned name
extern "C" void BSSoundHandle_SetPosition(Element* element, void* payload);

// Finishes the element.  src: reasoned name
extern "C" void BSSoundHandle_Play(Element* element);

// Refreshes the element at the index.  src: reasoned name
void MagicCaster_PlaySound(Owner* self, uint32_t index)
{
    Element* element = &self->elements[index];

    if (!BSSoundHandle_IsValid(element))
        self->Reset(index, 0);

    if (BSSoundHandle_IsValid(element))
    {
        if (BSSoundHandle_IsPlaying(element))
            BSSoundHandle_Stop(element);

        Value* value = self->Get();
        BSSoundHandle_SetPosition(element, &value->fieldD0);
        BSSoundHandle_Play(element);
    }
}
}   // namespace ns_MagicCaster_PlaySound

// @f4 0x140c66b20
namespace ns_MagicCaster_ReleaseSound {
struct IndexedHandles {
    uintptr_t header;
    uint64_t* handles;
};

extern bool BSSoundHandle_IsValid(const uint64_t* handle);
extern bool BSSoundHandle_Release(uint64_t* handle, bool release);

void MagicCaster_ReleaseSound(IndexedHandles* table, uint32_t index)
{
    if (BSSoundHandle_IsValid(&table->handles[index])) {
        BSSoundHandle_Release(&table->handles[index], true);
    }
}
}   // namespace ns_MagicCaster_ReleaseSound

// @f4 0x140c66b90
namespace ns_MagicCaster_StartCharge {
void MagicCaster_PlaySound(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void MagicCaster_StartCharge(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    *reinterpret_cast<uint32_t*>((arg0 + 0x30)) = 2;
    uint8_t result2 = (*reinterpret_cast<uint8_t (***)(char*)>(arg0))[5](arg0);
    if (result2 != 0) {
        MagicCaster_PlaySound(arg0, 1);
    }
}
}   // namespace ns_MagicCaster_StartCharge

// @f4 0x140c66bd0
namespace ns_MagicCaster_StartReady {
void MagicCaster_PlaySound(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void MagicCaster_StartReady(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    *reinterpret_cast<uint32_t*>((arg0 + 0x30)) = 3;
    (*reinterpret_cast<void (***)(char*)>(arg0))[6](arg0);
    uint32_t value3 = *reinterpret_cast<uint32_t*>((arg0 + 0x30));
    if (value3 == 3) {
        MagicCaster_PlaySound(arg0, 2);
    }
}
}   // namespace ns_MagicCaster_StartReady

// @f4 0x140c66c10
namespace ns_MagicCaster_StartCast {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void MagicCaster_StartCast(char* arg0)
{
    *reinterpret_cast<uint32_t*>((arg0 + 0x30)) = 4;
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x28));
    char* value2 = *reinterpret_cast<char**>(value1);
    uint32_t result3 = (*reinterpret_cast<uint32_t (***)(char*)>(value1))[105](value1);
    if (result3 == 2) {
        *reinterpret_cast<uint32_t*>((arg0 + 0x44)) = 0;
    }
    char* value4 = *reinterpret_cast<char**>(arg0);
    (*reinterpret_cast<void (***)(char*)>(arg0))[7](arg0);
}
}   // namespace ns_MagicCaster_StartCast

// @f4 0x140c66dd0
namespace ns_MagicCaster_GetDefaultProjectileOrigin {
typedef uint64_t (*StoredCallback1)(uint64_t, uint64_t);
typedef uint64_t (*StoredCallback2)(uint64_t);

void MagicCaster_GetDefaultProjectileOrigin(int64_t *argument1,uint32_t *argument2,int64_t argument3)

{

  int64_t value1;

  if (argument3 == 0) {

    argument3 = (*reinterpret_cast<const StoredCallback1*>((*argument1 + 0x70)))((uint64_t)(argument1), (uint64_t)(0));

  }

  value1 = (*reinterpret_cast<const StoredCallback2*>((*argument1 + 0x78)))((uint64_t)(argument1));

  if (value1 != 0) {

    *argument2 = *(uint32_t *)(value1 + 0xa0);

    argument2[1] = *(uint32_t *)(value1 + 0xa4);

    argument2[2] = *(uint32_t *)(value1 + 0xa8);

    return;

  }

  if (argument3 != 0) {

    *argument2 = *(uint32_t *)(argument3 + 0xd0);

    argument2[1] = *(uint32_t *)(argument3 + 0xd4);

    argument2[2] = *(uint32_t *)(argument3 + 0xd8);

  }

  return;

}
}   // namespace ns_MagicCaster_GetDefaultProjectileOrigin

// @f4 0x140c67c60
namespace ns_MagicCaster_TestProjectilePlacement {
class BGSProjectile;

class EffectSetting
{
public:
    char pad000[0xE0];
    BGSProjectile* projectileBase;  // E0
    char pad0E8[0xF4 - 0xE8];
    int32_t delivery;  // F4
};

class EffectItem
{
public:
    float magnitude;               // 00
    uint32_t area;                 // 04
    uint32_t duration;             // 08
    EffectSetting* effectSetting;  // 10
};

class bhkPickData
{
public:
    bool HasHit() const;

    char pad000[0xAC];
    uint32_t collisionFilterInfo;  // AC
    char pad0B0[0xDE - 0xB0];
    bool ignoreHit;  // DE
};

class MagicCaster
{
protected:
    static bool TestProjectilePlacement(const EffectItem& effect, const bhkPickData& pickData);
};

// src: PC_PDB_2019 0x140c67c60
bool MagicCaster::TestProjectilePlacement(const EffectItem& effect, const bhkPickData& pickData)
{
    const EffectSetting* setting = effect.effectSetting;
    if (setting->delivery == 4 && setting->projectileBase) {
        if (pickData.ignoreHit || !pickData.HasHit()) {
            return false;
        }
        int32_t layer = pickData.collisionFilterInfo & 0x7F;
        switch (layer) {
        case 17:
        case 13:
        case 1:
            return true;
        }
        return false;
    }
    return true;
}
}   // namespace ns_MagicCaster_TestProjectilePlacement

// @f4 0x140c67cd0
namespace ns_MagicCaster_AdjustActiveEffect {
// Adjusts an active effect, when there is one, with a value and an option.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (ActiveEffect)
class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    void Adjust(float value, bool option);   // adjusts the effect
};

// src: RTTI (MagicCaster)
class MagicCaster
{
public:
    virtual ~MagicCaster();
    void AdjustActiveEffect(ActiveEffect* effect, float value, bool option);
};

void MagicCaster::AdjustActiveEffect(ActiveEffect* effect, float value, bool option)
{
    if (effect)
        effect->Adjust(value, option);
}
}   // namespace ns_MagicCaster_AdjustActiveEffect

// @f4 0x140c67cf0
namespace ns_MagicCaster_PlayReleaseSound {
// Plays a caster's release sounds for a spell and sends the casting detection event: a concentration spell plays its
// cast loop, and the release too when the player casts it; any other spell plays its release.
// Paired with the matched Skyrim SE source of the same function (skyrim_decomp, CC0); Fallout 4's body differs and
// is written from the game's code.


// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (enum and enumerator names)
namespace MagicSystem
{
    enum CastingType
    {
        CONSTANT_EFFECT = 0,
        FIRE_AND_FORGET = 1,
        CONCENTRATION = 2
    };

    enum SoundID
    {
        ESSID_DRAWSHEATHE_LPM = 0,
        ESSID_CHARGE = 1,
        ESSID_READY_LOOP = 2,
        ESSID_RELEASE = 3,
        ESSID_CAST_LOOP = 4,
        ESSID_HIT = 5
    };
}

extern TESObjectREFR* TESObjectREFR_pPlayerRefr;  // the player's reference

// src: RTTI (MagicItem); slots 01-68 named by their offset, GetCastingType (69) from the PDB
class MagicItem
{
public:
    virtual ~MagicItem();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0A0();
    virtual void unknown0A8();
    virtual void unknown0B0();
    virtual void unknown0B8();
    virtual void unknown0C0();
    virtual void unknown0C8();
    virtual void unknown0D0();
    virtual void unknown0D8();
    virtual void unknown0E0();
    virtual void unknown0E8();
    virtual void unknown0F0();
    virtual void unknown0F8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1A0();
    virtual void unknown1A8();
    virtual void unknown1B0();
    virtual void unknown1B8();
    virtual void unknown1C0();
    virtual void unknown1C8();
    virtual void unknown1D0();
    virtual void unknown1D8();
    virtual void unknown1E0();
    virtual void unknown1E8();
    virtual void unknown1F0();
    virtual void unknown1F8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2A0();
    virtual void unknown2A8();
    virtual void unknown2B0();
    virtual void unknown2B8();
    virtual void unknown2C0();
    virtual void unknown2C8();
    virtual void unknown2D0();
    virtual void unknown2D8();
    virtual void unknown2E0();
    virtual void unknown2E8();
    virtual void unknown2F0();
    virtual void unknown2F8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual MagicSystem::CastingType GetCastingType() const = 0;  // src: PDB 1.10.155 (function name)
};

// src: RTTI (MagicCaster); slots 01-0C named by their offset, GetCasterAsActor (0D) from the PDB
class MagicCaster
{
public:
    virtual ~MagicCaster();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual Actor* GetCasterAsActor() const;  // src: PDB 1.10.155 (function name)

    void PlaySound(MagicSystem::SoundID sound);  // MagicCaster::PlaySound (src: PDB 1.10.155)
    void SendCastingDetectionEvent(MagicItem* spell);            // MagicCaster::SendCastingDetectionEvent (src: PDB 1.10.155)

    void PlayReleaseSound(MagicItem* spell);
};

// src: PDB 1.10.155 (function name)
void MagicCaster::PlayReleaseSound(MagicItem* spell)
{
    bool playRelease = true;
    if (spell->GetCastingType() == MagicSystem::CONCENTRATION) {
        PlaySound(MagicSystem::ESSID_CAST_LOOP);
        Actor* caster = GetCasterAsActor();
        playRelease = caster && caster == TESObjectREFR_pPlayerRefr;
    }
    if (playRelease) {
        PlaySound(MagicSystem::ESSID_RELEASE);
    }
    SendCastingDetectionEvent(spell);
}
}   // namespace ns_MagicCaster_PlayReleaseSound

// @f4 0x140c686b0
namespace ns_MagicCaster_FindTargetsInAreaFunctor_ctor {
// MagicCaster::FindTargetsInAreaFunctor  // src: PDB 1.10.155
struct MagicCaster;
struct MagicTarget;
struct EffectItem;
struct MagicItem;
struct TESBoundObject;
struct Projectile;
struct NiPoint3;
struct Actor;

struct MagicCaster
{
    virtual void pad_0() {}  virtual void pad_1() {}  virtual void pad_2() {}  virtual void pad_3() {}
    virtual void pad_4() {}  virtual void pad_5() {}  virtual void pad_6() {}  virtual void pad_7() {}
    virtual void pad_8() {}  virtual void pad_9() {}  virtual void pad_10() {} virtual void pad_11() {}
    virtual void pad_12() {}
    virtual Actor* GetCasterAsActor() { return nullptr; }
};

extern int EffectItem_GetArea(EffectItem* pEffectItem);
extern float fMagicUnitsPerFoot_uValue_str;

struct MagicCaster_FindTargetsInAreaFunctor_ctor  // src: PDB 1.10.155
{
    MagicCaster* rCaster;
    MagicTarget* pTarget;
    EffectItem* pEffectItem;
    EffectItem* pDominantEffect;
    MagicItem* pSpell;
    TESBoundObject* pSource;
    Actor* pActorCaster;
    float fEffectivenessMult;
    const NiPoint3* rLocation;
    float fAreaSq;
    Projectile* pProjectile;
    unsigned int uiTargetCount;
    bool bLoadCast;
    bool bAdjustOnlyHostileEffectiveness;
    bool bTargetLocationEffectAppliedToCaster;
    bool bSkipAreaCheck;
    bool bProjectileCollision;

    MagicCaster_FindTargetsInAreaFunctor_ctor(MagicCaster* arCaster, MagicTarget* apTarget, bool abLoadCast,
                  EffectItem* apEffectItem, EffectItem* apDominantEffect, MagicItem* apSpell,
                  TESBoundObject* apSource, float afEffectivenessMult,
                  bool abAdjustOnlyHostileEffectiveness, bool abTargetLocationEffectAppliedToCaster,
                  const NiPoint3* arExplosionLocation, bool abSkipAreaCheck, Projectile* apProjectile);
};

MagicCaster_FindTargetsInAreaFunctor_ctor::MagicCaster_FindTargetsInAreaFunctor_ctor(
    MagicCaster* arCaster,
    MagicTarget* apTarget,
    bool abLoadCast,
    EffectItem* apEffectItem,
    EffectItem* apDominantEffect,
    MagicItem* apSpell,
    TESBoundObject* apSource,
    float afEffectivenessMult,
    bool abAdjustOnlyHostileEffectiveness,
    bool abTargetLocationEffectAppliedToCaster,
    const NiPoint3* arExplosionLocation,
    bool abSkipAreaCheck,
    Projectile* apProjectile)
    : rCaster(arCaster),
      pTarget(apTarget),
      pEffectItem(apEffectItem),
      pDominantEffect(apDominantEffect),
      pSpell(apSpell),
      pSource(apSource),
      fEffectivenessMult(afEffectivenessMult),
      rLocation(arExplosionLocation),
      pProjectile(apProjectile),
      uiTargetCount(0),
      bLoadCast(abLoadCast),
      bAdjustOnlyHostileEffectiveness(abAdjustOnlyHostileEffectiveness),
      bTargetLocationEffectAppliedToCaster(abTargetLocationEffectAppliedToCaster),
      bSkipAreaCheck(abSkipAreaCheck),
      bProjectileCollision(false)
{
    float f = fMagicUnitsPerFoot_uValue_str;
    int Area = EffectItem_GetArea(apEffectItem);
    float scaled = (float)Area * f;
    fAreaSq = scaled * scaled;
    pActorCaster = rCaster->GetCasterAsActor();
}
}   // namespace ns_MagicCaster_FindTargetsInAreaFunctor_ctor

// @f4 0x140c68a80
namespace ns_MagicCaster_PostCreationCallback_ctor {
// addr: 0x140c68a80
// src: reasoned name from PC_PDB_2019 0x140c68a80

struct MagicCaster;

struct MagicCasterVtbl {
    void* slots[13];
    void* (*GetCasterActor)(MagicCaster* self);
};

struct MagicCaster {
    MagicCasterVtbl* vtable;
};

struct PostCreationCallback {
    void* vtable;
    MagicCaster* rCaster;
    void* pEffectItem;
    void* pDominantEffect;
    void* pActorCaster;
    void* pProjectile;
    float fEffectivenessMult;
    const void* rLocation;
    bool bLoadCast;
    bool bAdjustOnlyHostileEffectiveness;
    bool bTargetLocationEffectAppliedToCaster;
    bool bFlag43;
    bool bFlag44;
};

extern void* MagicCaster_PostCreationCallback_vftable[];

PostCreationCallback* MagicCaster_PostCreationCallback_ctor(PostCreationCallback* self,
    MagicCaster* arCaster, bool abLoadCast, void* apEffectItem,
    void* apDominantEffect, float afEffectivenessMult,
    bool abAdjustOnlyHostileEffectiveness, bool abTargetLocationEffectAppliedToCaster,
    const void* arExplosionLocation, void* apProjectile)
{
    self->vtable = MagicCaster_PostCreationCallback_vftable;
    self->rCaster = arCaster;
    self->pEffectItem = apEffectItem;
    self->pDominantEffect = apDominantEffect;
    self->pProjectile = apProjectile;
    self->fEffectivenessMult = afEffectivenessMult;
    self->rLocation = arExplosionLocation;
    self->bLoadCast = abLoadCast;
    self->bAdjustOnlyHostileEffectiveness = abAdjustOnlyHostileEffectiveness;
    self->bTargetLocationEffectAppliedToCaster = abTargetLocationEffectAppliedToCaster;
    self->bFlag43 = false;
    self->bFlag44 = false;
    self->pActorCaster = arCaster->vtable->GetCasterActor(arCaster);
    return self;
}
}   // namespace ns_MagicCaster_PostCreationCallback_ctor

// @f4 0x140c68c20
namespace ns_CastPermanentMagicFunctor_operator_call {
uint8_t CastPermanentMagicFunctor_ShouldCast();
void TESObjectREFR_QuickRelease_MagicUtilities(char*, void*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t CastPermanentMagicFunctor_operator_call(char* arg0, char* arg1)
{
    struct Local20 {
        char* f0;
        char* f8;
        uint64_t f10;
        char* f18;
        uint32_t f20;
        uint8_t f24;
    };
    Local20 out1;
    uint8_t result1 = CastPermanentMagicFunctor_ShouldCast();
    if (result1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        char* value3 = *reinterpret_cast<char**>(value2);
        char* result4 = (*reinterpret_cast<char* (***)(char*, uint32_t)>(value2))[14](value2, 0);
        if (result4 != 0) {
            char* value5 = *reinterpret_cast<char**>((arg0 + 0x8));
            out1.f0 = arg1;
            out1.f8 = value5;
            out1.f10 = 0;
            out1.f20 = 0;
            char* value6 = *reinterpret_cast<char**>((arg0 + 0x10));
            out1.f18 = value6;
            uint8_t value7 = *reinterpret_cast<uint8_t*>((arg0 + 0x1A));
            uint8_t value8 = value7 & 1;
            out1.f24 = value8;
            TESObjectREFR_QuickRelease_MagicUtilities(result4, &out1);
        }
        *reinterpret_cast<uint8_t*>((arg0 + 0x1A)) |= 0x2;
    }
    return 1;
}
}   // namespace ns_CastPermanentMagicFunctor_operator_call

// @f4 0x140c68ca0
namespace ns_CastPermanentMagicFunctor_ShouldCast {
// True when the reference passes MagicItem_IsPermanent and its value from virtual slot 103 equals the required value
// (+0x18), or, when no value is required, differs from the excluded one (+0x19). 0xff in either byte means "none"
// (14). Real names unknown.

class Reference
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    virtual void Unk69();
    virtual void Unk70();
    virtual void Unk71();
    virtual void Unk72();
    virtual void Unk73();
    virtual void Unk74();
    virtual void Unk75();
    virtual void Unk76();
    virtual void Unk77();
    virtual void Unk78();
    virtual void Unk79();
    virtual void Unk80();
    virtual void Unk81();
    virtual void Unk82();
    virtual void Unk83();
    virtual void Unk84();
    virtual void Unk85();
    virtual void Unk86();
    virtual void Unk87();
    virtual void Unk88();
    virtual void Unk89();
    virtual void Unk90();
    virtual void Unk91();
    virtual void Unk92();
    virtual void Unk93();
    virtual void Unk94();
    virtual void Unk95();
    virtual void Unk96();
    virtual void Unk97();
    virtual void Unk98();
    virtual void Unk99();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual uint32_t GetKind();   // slot 103
};

bool MagicItem_IsPermanent(Reference* reference);

struct KindFilter
{
    bool Accepts(Reference* reference) const;

    uint32_t GetRequired() const { return required == 0xff ? 14 : required; }
    uint32_t GetExcluded() const { return excluded == 0xff ? 14 : excluded; }

    char unk00[0x18];
    uint8_t required;   // 18
    uint8_t excluded;   // 19
};

bool KindFilter::Accepts(Reference* reference) const
{
    if (reference && MagicItem_IsPermanent(reference)) {
        uint32_t kind = reference->GetKind();
        uint32_t requiredKind = GetRequired();
        uint32_t excludedKind = GetExcluded();
        if (kind == requiredKind || (requiredKind == 14 && kind != excludedKind))
            return true;
    }
    return false;
}
}   // namespace ns_CastPermanentMagicFunctor_ShouldCast

// @f4 0x140c68d30
namespace ns_MagicCaster_lambda_366084ac_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int MagicCaster_lambda_366084ac_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_MagicCaster_lambda_366084ac_operator_call

// @f4 0x140c68d60
namespace ns_MagicCaster_lambda_63b842c0_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int MagicCaster_lambda_63b842c0_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_MagicCaster_lambda_63b842c0_operator_call

// @f4 0x140c68e80
namespace ns_MagicCaster_lambda_817c5312_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool MagicCaster_lambda_817c5312_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_MagicCaster_lambda_817c5312_operator_call

// @f4 0x140c68f00
namespace ns_MagicCaster_lambda_f9411829_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool MagicCaster_lambda_f9411829_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_MagicCaster_lambda_f9411829_operator_call

// @f4 0x140c68f80
namespace ns_MagicCaster_lambda_a33d9f8c_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool MagicCaster_lambda_a33d9f8c_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_MagicCaster_lambda_a33d9f8c_operator_call

// @f4 0x140c69010
namespace ns_MagicCaster_lambda_cddf3ba0_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MagicCaster_lambda_cddf3ba0_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_MagicCaster_lambda_cddf3ba0_operator_call

// @f4 0x140c69060
namespace ns_MagicCaster_lambda_cddf3ba0_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MagicCaster_lambda_cddf3ba0_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_MagicCaster_lambda_cddf3ba0_helper_func_cdecl

// @f4 0x140c690e0
namespace ns_MagicCaster_lambda_2d22699f_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool MagicCaster_lambda_2d22699f_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_MagicCaster_lambda_2d22699f_operator_call

// @f4 0x140c69100
namespace ns_MagicCaster_lambda_2d22699f_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool MagicCaster_lambda_2d22699f_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, sink);
    return true;
}
}   // namespace ns_MagicCaster_lambda_2d22699f_helper_func_cdecl

// @f4 0x140c69150
namespace ns_MagicCaster_lambda_88029055_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MagicCaster_lambda_88029055_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_MagicCaster_lambda_88029055_operator_call

// @f4 0x140c691a0
namespace ns_MagicCaster_lambda_88029055_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MagicCaster_lambda_88029055_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_MagicCaster_lambda_88029055_helper_func_cdecl

// @f4 0x140c69260
namespace ns_MagicCaster_lambda_e2ba4da9_operator_call {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int MagicCaster_lambda_e2ba4da9_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, slot);
    return 1;
}
}   // namespace ns_MagicCaster_lambda_e2ba4da9_operator_call

// @f4 0x140c692a0
namespace ns_MagicCaster_lambda_4e93d8f7_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int MagicCaster_lambda_4e93d8f7_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_MagicCaster_lambda_4e93d8f7_operator_call

// @f4 0x140c692e0
namespace ns_MagicCaster_lambda_5de3dc32_operator_call {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int MagicCaster_lambda_5de3dc32_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, slot);
    return 1;
}
}   // namespace ns_MagicCaster_lambda_5de3dc32_operator_call

// @f4 0x140c69320
namespace ns_Find_FindMatchingProjectileFunctor {
extern "C" bool Projectile_FindMatchingProjectileFunctor_operator_call(void* a, void* b, void* c);

struct Cls {
    void** data;
    uint64_t unk08;
    uint32_t count;
};

extern "C" uint32_t Find_FindMatchingProjectileFunctor(Cls* self, void* key, uint32_t start, void* value)
{
    uint32_t count = self->count;
    uint32_t idx = 0xFFFFFFFF;
    for (uint32_t i = start; i < count && idx == 0xFFFFFFFF; ++i) {
        if (Projectile_FindMatchingProjectileFunctor_operator_call(value, &self->data[i], key)) {
            idx = i;
        }
    }
    return idx;
}
}   // namespace ns_Find_FindMatchingProjectileFunctor

// @f4 0x140c694d0
namespace ns_BSTArray_ForEach_MagicCaster {
class Item;

class ItemVisitor
{
public:
    uint32_t MagicCaster_FindTargetsInAreaFunctor_operator_call(Item* item);
};

class ItemArray
{
public:
    bool empty() const { return count == 0; }
    Item** begin() const { return empty() ? 0 : data; }
    Item** end() const { return empty() ? 0 : data + count; }

    uint32_t BSTArray_ForEach_MagicCaster(ItemVisitor* visitor);

    uint8_t unknown000[0x8];
    Item** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::BSTArray_ForEach_MagicCaster(ItemVisitor* visitor)
{
    uint32_t result = 1;
    for (Item* item : *this)
    {
        result = visitor->MagicCaster_FindTargetsInAreaFunctor_operator_call(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_MagicCaster

// @f4 0x140c69540
namespace ns_BSTArray_ForEach_lambda_6aec5a6b {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int MagicCaster_lambda_6aec5a6b_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_lambda_6aec5a6b(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = MagicCaster_lambda_6aec5a6b_operator_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_6aec5a6b

// @f4 0x140c695b0
namespace ns_ActiveEffectList_ForEach_lambda_6aec5a6b {
class TESObjectREFR;

void BSTArray_ForEach_lambda_6aec5a6b(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_lambda_6aec5a6b();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_lambda_6aec5a6b()
{
    unk18++;
    BSTArray_ForEach_lambda_6aec5a6b(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_lambda_6aec5a6b

// @f4 0x140c695d0
namespace ns_MagicTarget_ForEachActiveEffect_lambda_6aec5a6b {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void BSTArray_ForEach_lambda_6aec5a6b(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget_ForEachActiveEffect_lambda_6aec5a6b(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        BSTArray_ForEach_lambda_6aec5a6b(node, arg);
        --node->busy;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_lambda_6aec5a6b

// @f4 0x140c69610
namespace ns_EffectSetting_ForEachCastingSound_PrepareSoundFunctor {
struct EffectSetting_ForEachCastingSound_PrepareSoundFunctor_Struct {
    void* unk00;
    void* unk08;
};

extern "C" void EffectSetting_ForEachCastingSound_PrepareSoundFunctor(EffectSetting_ForEachCastingSound_PrepareSoundFunctor_Struct* self)
{
    int32_t index = 0;
    do {
        void* obj = self->unk00;
        void* arg = self->unk08;
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void (*Func)(void*, int32_t, void*);
        Func func = reinterpret_cast<Func>(vtable[0x1C]);
        func(obj, index, arg);
        ++index;
    } while (index <= 4);
}
}   // namespace ns_EffectSetting_ForEachCastingSound_PrepareSoundFunctor

// @f4 0x140c69650
namespace ns_EffectSetting_ForEachCastingSound_ReleaseSoundFunctor {
struct SlotEntry
{
    uint64_t value;
};

bool BSSoundHandle_IsValid(SlotEntry* entry);
void BSSoundHandle_Release(SlotEntry* entry, uint8_t flag);

struct SlotTable
{
    uint8_t    unk00[8];
    SlotEntry* entries;
};

struct SlotWalker
{
    SlotTable* table;

    void EffectSetting_ForEachCastingSound_ReleaseSoundFunctor();
};

void SlotWalker::EffectSetting_ForEachCastingSound_ReleaseSoundFunctor()
{
    int i = 0;
    do
    {
        SlotTable* t = table;
        SlotEntry* e = t->entries + static_cast<uint32_t>(i);
        if (BSSoundHandle_IsValid(e))
            BSSoundHandle_Release(t->entries + static_cast<uint32_t>(i), 1);
        ++i;
    } while (i <= 4);
}
}   // namespace ns_EffectSetting_ForEachCastingSound_ReleaseSoundFunctor

// @f4 0x140c696c0
namespace ns_EffectSetting_ForEachCastingSound_StopSoundFunctor {
uint64_t BSSoundHandle_Stop(uint64_t, uint64_t);

uint64_t EffectSetting_ForEachCastingSound_StopSoundFunctor(uint64_t arg1)
{
    uint32_t loopValue1 = 0;
    for (;;) {
        const uint64_t value161 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t value191 = *reinterpret_cast<const uint64_t*>(value161 + 0x8);
        const uint64_t callResult271 = BSSoundHandle_Stop(value191 + (static_cast<uint64_t>(loopValue1) * 8), value191);
        loopValue1 = (loopValue1 + 1);
        if (static_cast<int32_t>(loopValue1) <= static_cast<int32_t>(4)) {
            continue;
        } else {
            return callResult271;
        }
    }
}
}   // namespace ns_EffectSetting_ForEachCastingSound_StopSoundFunctor

// @f4 0x140c69700
namespace ns_BSPointerHandleSmartPointer_ctor_MagicCaster {
extern "C" {
    void BSPointerHandleManagerInterface_Projectile_HandleManager_GetSmartPointer_MagicCaster(void* param1, void* param2);
}

struct TargetObject {
    void* unk_field_0;
};

TargetObject* BSPointerHandleSmartPointer_ctor_MagicCaster(TargetObject* self, void* unk_arg1) {
    self->unk_field_0 = nullptr;
    BSPointerHandleManagerInterface_Projectile_HandleManager_GetSmartPointer_MagicCaster(unk_arg1, self);
    return self;
}
}   // namespace ns_BSPointerHandleSmartPointer_ctor_MagicCaster

// @f4 0x140c69840
namespace ns_NiPointer_Projectile_operator_assign_MagicCaster {
struct Counted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct RefObject
{
    uint8_t unknown000[0x20];
    Counted counted;
};

struct RefPtr
{
    RefObject* object;
};

RefPtr& NiPointer_Projectile_operator_assign_MagicCaster(RefPtr* self, RefPtr* source)
{
    RefObject* next = source->object;
    RefObject* previous = self->object;
    if (previous != next)
    {
        if (next != NULL)
            _InterlockedIncrement(&next->counted.refCount);
        self->object = next;
        if (previous != NULL)
        {
            Counted* oldCounted = &previous->counted;
            long newCount = _InterlockedDecrement(&oldCounted->refCount);
            if ((newCount & 0x3ff) == 0)
                oldCounted->unknown008();
        }
    }
    return *self;
}
}   // namespace ns_NiPointer_Projectile_operator_assign_MagicCaster

// @f4 0x140c698b0
namespace ns_PrepareSoundFunctor_operator_call {
class PrepareSoundFunctor_operator_call_Target
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();    virtual void Apply(void* item, void* data); // 0xe0
};

// Reasoned: functor; applies the item to the target (0x00) with the data (0x08); continues.
struct PrepareSoundFunctor_operator_call_Functor
{
    int32_t PrepareSoundFunctor_operator_call(void* item);

    PrepareSoundFunctor_operator_call_Target* target; // 0x00
    void*                 data;   // 0x08
};

int32_t PrepareSoundFunctor_operator_call_Functor::PrepareSoundFunctor_operator_call(void* item)
{
    target->Apply(item, data);
    return 1;
}
}   // namespace ns_PrepareSoundFunctor_operator_call

// @f4 0x140c698e0
namespace ns_ReleaseSoundFunctor_operator_call {
extern "C" bool BSSoundHandle_IsValid(void* self);
extern "C" void BSSoundHandle_Release(void* self, uint8_t flag);

struct ReleaseSoundFunctor_operator_call_Inner {
    uint64_t unk00;
    void* items;
};

struct ReleaseSoundFunctor_operator_call_Struct {
    ReleaseSoundFunctor_operator_call_Inner* inner;
};

extern "C" int32_t ReleaseSoundFunctor_operator_call(ReleaseSoundFunctor_operator_call_Struct* self, uint32_t index)
{
    ReleaseSoundFunctor_operator_call_Inner* inner = self->inner;
    uint8_t* item = reinterpret_cast<uint8_t*>(inner->items) + (static_cast<uint64_t>(index) * 8);
    if (BSSoundHandle_IsValid(item)) {
        BSSoundHandle_Release(reinterpret_cast<uint8_t*>(inner->items) + (static_cast<uint64_t>(index) * 8), 1);
    }
    return 1;
}
}   // namespace ns_ReleaseSoundFunctor_operator_call

// @f4 0x140c69930
namespace ns_StopSoundFunctor_operator_call {
struct Item;
void BSSoundHandle_Stop(Item** slot);

struct ItemTable {
    uint64_t unk00;
    Item** items;
};

struct ItemVisitor {
    ItemTable* table;
};

// Hands the slot at index to BSSoundHandle_Stop; always continues.
uint32_t StopSoundFunctor_operator_call(ItemVisitor* visitor, uint32_t index) {
    BSSoundHandle_Stop(&visitor->table->items[index]);
    return 1;
}
}   // namespace ns_StopSoundFunctor_operator_call

// @f4 0x140c69960
namespace ns_ActorTargetCheck_scalar_deleting_dtor_MagicCaster {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVGetActorsFilter@ProcessLists@@)
class ProcessLists {
public:
    class GetActorsFilter {
    public:
        virtual ~GetActorsFilter() {}
    };
};

// src: RTTI (.?AVActorTargetCheck@@)
class ActorTargetCheck : public ProcessLists::GetActorsFilter {
public:
    virtual ~ActorTargetCheck() {}
};

// src: RTTI (slot 0 of ActorTargetCheck's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ActorTargetCheck* object, unsigned int flags)
{
    object->ActorTargetCheck::~ActorTargetCheck();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_ActorTargetCheck_scalar_deleting_dtor_MagicCaster

// @f4 0x140c699b0
namespace ns_ProcessLists_GetActorsFilter_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVGetActorsFilter@ProcessLists@@)
class ProcessLists {
public:
    class GetActorsFilter {
    public:
        virtual ~GetActorsFilter() {}
    };
};

// src: RTTI (slot 0 of ProcessLists::GetActorsFilter's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ProcessLists::GetActorsFilter* object, unsigned int flags)
{
    object->ProcessLists::GetActorsFilter::~GetActorsFilter();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_ProcessLists_GetActorsFilter_scalar_deleting_dtor

// @f4 0x140c69a00
namespace ns_MagicCaster_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class MagicCaster;

void MagicCaster_dtor(MagicCaster* object);  // MagicCaster's destructor

// src: RTTI (slot 0 of MagicCaster's vtable, .?AVMagicCaster@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(MagicCaster* object, unsigned int flags)
{
    MagicCaster_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_MagicCaster_scalar_deleting_dtor

// @f4 0x140c69a60
namespace ns_MagicCaster_PostCreationCallback_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MagicTarget_IPostCreationModification_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* MagicCaster_PostCreationCallback_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    MagicTarget_IPostCreationModification_dtor(apArg1, apArg2);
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
}   // namespace ns_MagicCaster_PostCreationCallback_scalar_deleting_dtor

// @f4 0x140c69b30
namespace ns_bhkCharacterController_GetCollisionGroup {
char* bhkNPCollisionObject_GetCollisionFilterInfo(void*, uint64_t*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t bhkCharacterController_GetCollisionGroup(void* arg0)
{
    uint64_t out1;
    char* result1 = bhkNPCollisionObject_GetCollisionFilterInfo(arg0, &out1);
    uint16_t value2 = *reinterpret_cast<uint16_t*>((result1 + 0x2));
    return value2;
}
}   // namespace ns_bhkCharacterController_GetCollisionGroup

// @f4 0x140c69b80
namespace ns_BSPointerHandleManagerInterface_Projectile_HandleManager_GetSmartPointer_MagicCaster {
// src: PC_PDB_2019 0x140c69b80
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// Base of every object a pointer handle can hold: a vtable, then the reference count.  The low ten
// bits of the count hold the number of handle references, the owning handle's index sits above bit 11.
class BSHandleRefObject
{
public:
	virtual void Unk_00();
	virtual void DeleteThis() throw();

	void IncRef() { _InterlockedIncrement(&m_uiRefCount); }
	void DecRef() throw()
	{
		if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
			DeleteThis();
	}
	uint32_t GetHandleIndex() const { return static_cast<uint32_t>(m_uiRefCount) >> 11; }

	volatile long m_uiRefCount;	// 0x08
};

class TESForm
{
public:
	virtual void Unk_00();
	char pad08[0x18];	// 0x08
};

// A reference keeps its handle-counted part at 0x20.
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

template <class T>
class NiPointer
{
public:
	NiPointer() : m_pObject(0) {}
	~NiPointer()
	{
		if (m_pObject)
			m_pObject->DecRef();
	}

	NiPointer& operator=(T* apObject)
	{
		if (m_pObject != apObject)
		{
			if (apObject)
				apObject->IncRef();
			T* pOld = m_pObject;
			m_pObject = apObject;
			if (pOld)
				pOld->DecRef();
		}
		return *this;
	}

	// Takes apObject, reading the held object out first and releasing it last.
	void Set(T* apObject) throw()
	{
		T* pOld = m_pObject;
		if (pOld != apObject)
		{
			if (apObject)
				apObject->IncRef();
			m_pObject = apObject;
			if (pOld)
				pOld->DecRef();
		}
	}

	operator T*() const { return m_pObject; }

	T* m_pObject;	// 0x00
};

// A handle: 21 bits of slot index, 5 bits of age and a used flag.
template <int kBlockBits, int kHandleBits>
class BSUntypedPointerHandle
{
public:
	uint32_t uiHandle;	// 0x00
};

template <class T, class Untyped>
class BSPointerHandle : public Untyped
{
};

struct HandleEntry
{
	uint32_t uiHandle;		// 0x00
	uint32_t uiUnk04;		// 0x04
	BSHandleRefObject* pObject;	// 0x08, points 0x20 into the object
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Owns the slot table BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries; the lookup is done in the interface below.
class HandleManager
{
};

template <class T, class HandleManagerT>
class BSPointerHandleManagerInterface
{
public:
	typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > Handle;

	static bool GetSmartPointer(Handle& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Resolves aHandle into spSmartPointerOut and clears the handle if the slot no longer belongs to it.
template <>
bool BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Handle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut)
{
	uint32_t uiHandle = aHandle.uiHandle;
	if (uiHandle)
	{
		uint32_t uiIndex = uiHandle & 0x1fffff;
		uint32_t uiAge = uiHandle & 0x3e00000;
		HandleEntry* pEntry = &BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
		spSmartPointerOut.Set(pEntry->pObject ? static_cast<TESObjectREFR*>(pEntry->pObject) : 0);
		if ((pEntry->uiHandle & 0x4000000) == 0
			|| (pEntry->uiHandle & 0x3e00000) != uiAge
			|| static_cast<TESObjectREFR*>(spSmartPointerOut)->GetHandleIndex() != uiIndex)
		{
			aHandle.uiHandle = 0;
			spSmartPointerOut = 0;
		}
	}
	else
	{
		spSmartPointerOut = 0;
	}
	return spSmartPointerOut != 0;
}
}   // namespace ns_BSPointerHandleManagerInterface_Projectile_HandleManager_GetSmartPointer_MagicCaster

// @f4 0x140c69cd0
namespace ns_ActorTargetCheck_IsValid_MagicCaster {
extern "C" bool Actor_GetGhost(void* self);
extern "C" bool MagicCaster_RunExplosionLOSPick(void* self, void* ptr);

struct Cls {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
    uint8_t unk18;
};

extern "C" bool ActorTargetCheck_IsValid(Cls* self, void* ptr)
{
    if (ptr != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(ptr);
        void* rax = reinterpret_cast<void*(*)(void*)>(vtbl[0x8c])(ptr);
        if (rax != nullptr) {
            if (!Actor_GetGhost(ptr)) {
                if (ptr != self->unk10) {
                    if (self->unk18 == 0) {
                        if (!MagicCaster_RunExplosionLOSPick(self->unk08, ptr)) {
                            return false;
                        }
                    }
                    return true;
                }
            }
        }
    }
    return false;
}
}   // namespace ns_ActorTargetCheck_IsValid_MagicCaster

// @f4 0x140c69ed0
namespace ns_BSTArray_BSSoundHandle_BSTArrayHeapAllocator_SetSize {
extern "C" {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* alloc, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
void operator_delete_array(void* ptr);
}

struct SoundHandle {
    SoundHandle() : soundID(0xffffffffu), assumeSuccess(false), state(0) {}
    uint32_t soundID;
    bool assumeSuccess;
    uint8_t state;
};

struct Arr : BSTArrayHeapAllocator, BSTArrayBase {
    void ConstructDefaultItems(uint32_t startIndex, uint32_t count) {
        SoundHandle* p = static_cast<SoundHandle*>(data) + startIndex;
        for (uint32_t i = 0; i < count; ++i) {
            new (p) SoundHandle();
            ++p;
        }
    }
    bool SetSize(uint32_t newSize);
};

// src: PC_PDB_2019 0x140c69ed0
bool Arr::SetSize(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(this, newSize, sizeof(SoundHandle));
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, sizeof(SoundHandle));
        }
        if (ok) {
            ConstructDefaultItems(size, newSize - size);
        }
    } else if (newSize < size) {
    } else {
        ConstructDefaultItems(size, newSize - size);
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_BSSoundHandle_BSTArrayHeapAllocator_SetSize

// @f4 0x140c6a020
namespace ns_bhkPickData_SetStartDirectionLen {
extern float fBS2HkScaleSC_MagicCaster; // fBS2HkScaleSC

struct hkcdRay
{
	hkVector4f m_origin;
	hkVector4f m_direction;
	hkVector4f m_invDirection;

	__forceinline void setDirection(hkVector4fParameter direction, hkSimdFloat32Parameter fraction)
	{
		hkVector4f dir;
		dir.setXYZ_W(direction, fraction);
		dir.zeroIfTrue(dir.equalZero());
		hkVector4f invDir;
		invDir.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
		int mask = dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>();
		invDir.setInt24W(mask);
		m_direction = dir;
		m_invDirection = invDir;
	}

	__forceinline void setOriginDirection(hkVector4fParameter origin, hkVector4fParameter direction, hkSimdFloat32Parameter fraction)
	{
		setDirection(direction, fraction);
		m_origin = origin;
	}
};

class hknpRayCastQuery
{
public:
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	hkcdRay m_ray;
};

class bhkPickData
{
public:
	hknpRayCastQuery npCastQuery;

	void SetStartDirectionLen(NiPoint3 const& arStart, NiPoint3 const& arDir, float afLen);
};

// src: PC_PDB_2019 0x140c6a020
void bhkPickData::SetStartDirectionLen(NiPoint3 const& arStart, NiPoint3 const& arDir, float afLen)
{
	hkVector4f dir;
	dir.m_quad.m128_f32[0] = arDir.x;
	dir.m_quad.m128_f32[1] = arDir.y;
	dir.m_quad.m128_f32[2] = arDir.z;
	dir.m_quad.m128_f32[3] = 0.0f;

	hkVector4f start;
	start.m_quad.m128_f32[0] = arStart.x * fBS2HkScaleSC_MagicCaster;
	start.m_quad.m128_f32[1] = arStart.y * fBS2HkScaleSC_MagicCaster;
	start.m_quad.m128_f32[2] = arStart.z * fBS2HkScaleSC_MagicCaster;
	start.m_quad.m128_f32[3] = 0.0f;

	hkSimdFloat32 len;
	len.m_real = _mm_set1_ps(afLen * fBS2HkScaleSC_MagicCaster);
	npCastQuery.m_ray.setOriginDirection(start, dir, len);
}
}   // namespace ns_bhkPickData_SetStartDirectionLen

// @f4 0x140c6a130
namespace ns_MagicItem_UsesFixedCastDuration {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual float unknown368();
};

bool MagicItem_UsesFixedCastDuration(VirtualObject* object, float* result)
{
    float value = object->unknown368();
    if (result != NULL)
        *result = value;
    return value > 0.0f;
}
}   // namespace ns_MagicItem_UsesFixedCastDuration

// @f4 0x142a96a50
namespace ns_init_DEG_15_MagicCaster {
extern float DEG_1_MagicCaster;
extern float real_41700000;
extern float DEG_15_MagicCaster;

void init_DEG_15_MagicCaster()
{
	DEG_15_MagicCaster = real_41700000 * DEG_1_MagicCaster;
}
}   // namespace ns_init_DEG_15_MagicCaster

// @f4 0x142a96a70
namespace ns_init_DEG_1_MagicCaster {
extern float DEG_TO_RAD_MagicCaster;
extern float DEG_1_MagicCaster;

void init_DEG_1_MagicCaster()
{
    DEG_1_MagicCaster = DEG_TO_RAD_MagicCaster;
}
}   // namespace ns_init_DEG_1_MagicCaster

// @f4 0x142a96a90
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_MagicCaster {
extern unsigned char EmptyIdentifierSC_MagicCaster[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_MagicCaster()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_MagicCaster, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_MagicCaster

// @f4 0x142a96b00
namespace ns_init_bhkConvert_fBS2HkScaleSC_MagicCaster {
extern float fHk2BSScaleSC_MagicCaster;
extern float fBS2HkScaleSC_MagicCaster;

float init_bhkConvert_fBS2HkScaleSC_MagicCaster()
{
    fBS2HkScaleSC_MagicCaster = 1.0f / fHk2BSScaleSC_MagicCaster;
    return 1.0f / fHk2BSScaleSC_MagicCaster;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_MagicCaster

// @f4 0x142a96c00
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MagicCaster {
extern float DEG_15_MagicCaster;
extern float fMaxAngleToConsiderForwardC_MagicCaster;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MagicCaster()
{
    fMaxAngleToConsiderForwardC_MagicCaster = DEG_15_MagicCaster;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MagicCaster

// @f4 0x142a96c20
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_MagicCaster {
extern float DEG_15_MagicCaster;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_MagicCaster;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_MagicCaster()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_MagicCaster = DEG_15_MagicCaster;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_MagicCaster

// @f4 0x142a96c40
namespace ns_init_Movement_Constants_fSmallAngleS_MagicCaster {
extern float DEG_1_MagicCaster;
extern float fSmallAngleS_MagicCaster;

void init_Movement_Constants_fSmallAngleS_MagicCaster()
{
    fSmallAngleS_MagicCaster = DEG_1_MagicCaster;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_MagicCaster

// @f4 0x142a96c60
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MagicCaster {
extern float DEG_1_MagicCaster;
extern float fSmallAngleSpeedS_MagicCaster;

void init_Movement_Constants_fSmallAngleSpeedS_MagicCaster()
{
    fSmallAngleSpeedS_MagicCaster = DEG_1_MagicCaster;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MagicCaster

// @f4 0x142a96c80
namespace ns_init_bhkConvert_vBS2HkScaleSC_MagicCaster {
extern float fBS2HkScaleSC_MagicCaster;
extern float vBS2HkScaleSC_MagicCaster;
extern float vBS2HkScaleSC_m128_f32_1_MagicCaster;
extern float vBS2HkScaleSC_m128_f32_2_MagicCaster;

void init_bhkConvert_vBS2HkScaleSC_MagicCaster()
{
	vBS2HkScaleSC_MagicCaster = fBS2HkScaleSC_MagicCaster;
	vBS2HkScaleSC_m128_f32_1_MagicCaster = fBS2HkScaleSC_MagicCaster;
	vBS2HkScaleSC_m128_f32_2_MagicCaster = fBS2HkScaleSC_MagicCaster;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_MagicCaster

// @f4 0x142a96cb0
namespace ns_init_bhkConvert_vHk2BSScaleSC_MagicCaster {
extern float fHk2BSScaleSC_MagicCaster;
extern float vHk2BSScaleSC_MagicCaster;
extern float vHk2BSScaleSC_m128_f32_1_MagicCaster;
extern float vHk2BSScaleSC_m128_f32_2_MagicCaster;

void init_bhkConvert_vHk2BSScaleSC_MagicCaster()
{
	vHk2BSScaleSC_MagicCaster = fHk2BSScaleSC_MagicCaster;
	vHk2BSScaleSC_m128_f32_1_MagicCaster = fHk2BSScaleSC_MagicCaster;
	vHk2BSScaleSC_m128_f32_2_MagicCaster = fHk2BSScaleSC_MagicCaster;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_MagicCaster

// @f4 0x142bd5470
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MagicCaster {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MagicCaster()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MagicCaster
