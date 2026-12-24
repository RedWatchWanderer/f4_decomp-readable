// Functions of game/ai/combat/CombatMagicCaster in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include <stdint.h>
#include "TESObjectREFR.h"
#include "NiPoint3.h"
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <cstring>

// @f4 0x141059010
namespace ns_CombatMagicCasterReanimate_NotifyStopCast {
struct Arg1;
struct Local10;

struct Arg1
{
	char pad00[0x58];
	unsigned __int64 u58;
};

struct Local10
{
	float f0;
	float f4;
};

extern float AITimer_fTimer;
extern char MagicReanimateRestrictionTimerKey[];
void CombatBlackboard_Set_AITimer(unsigned __int64, void*, void*);

void CombatMagicCasterReanimate_NotifyStopCast(void*, Arg1* apArg1)
{
	Local10 kLocal10;
	unsigned __int64 v0 = apArg1->u58;
	float v1 = AITimer_fTimer;
	kLocal10.f0 = v1;
	kLocal10.f4 = 30.0f;
	CombatBlackboard_Set_AITimer(v0, MagicReanimateRestrictionTimerKey, &kLocal10);
}
}   // namespace ns_CombatMagicCasterReanimate_NotifyStopCast

// @f4 0x141059050
namespace ns_CombatMagicCasterReanimate_SetupAimController {
// src: reasoned layout. The combat target the caster reanimates (reference counted, DeleteThis is vtable slot 1).
class CombatReanimateTarget {
public:
    virtual ~CombatReanimateTarget();
    virtual void DeleteThis();

    volatile long refCount;  // 08
    void* source;            // 10
    void* unk18;
    uint32_t unk20;
    uint32_t value;          // 24
    void* unk28;
    uint32_t unk30;
    uint32_t flags;          // 34
};

// src: modding community (BSTSmartPointer assignment from a live object: take the new reference, then drop the old)
inline void AssignTarget(CombatReanimateTarget*& slot, CombatReanimateTarget& target)
{
    CombatReanimateTarget* old = slot;
    if (old != &target) {
        _InterlockedIncrement(&target.refCount);
        slot = &target;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}

// src: RTTI (.?AVCombatMagicCasterReanimate@@); fields from this function
class CombatMagicCasterReanimate {
public:
    virtual ~CombatMagicCasterReanimate();

    void* unk08;
    void* source;                    // 10
    void* unk18;
    CombatReanimateTarget* target;   // 20
    uint32_t value;                  // 28
};

uint32_t* CombatMagicCasterReanimate_FindTarget(uint32_t* result, void* targetSource, void* casterSource);  // works out the value

// src: RTTI (slot 13 of CombatMagicCasterReanimate's vtable) and a reasoned name. Takes the new target, works out the
// value from both sources and hands it to the target, marking it.
void SetTarget(CombatMagicCasterReanimate* caster, CombatReanimateTarget& target)
{
    uint32_t value;
    caster->value = *CombatMagicCasterReanimate_FindTarget(&value, target.source, caster->source);
    AssignTarget(caster->target, target);
    caster->target->value = caster->value;
    caster->target->flags |= 0x200;
}
}   // namespace ns_CombatMagicCasterReanimate_SetupAimController

// @f4 0x1410590c0
namespace ns_CombatMagicCasterReanimate_SaveGame {
// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class ReanimateHandleRefObject {
public:
    virtual ~ReanimateHandleRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (TESObjectREFR: its BSHandleRefObject base at +0x20)
struct ReanimateedReference {
    uint8_t unk00[0x20];
    ReanimateHandleRefObject handleRef;  // 20
};

// src: modding community (an NiPointer to a reference; released by hand below)
struct ReanimateedReferencePointer {
    ReanimateedReference* object;
};

// src: modding community (ObjectRefHandle: a 32-bit handle to a reference)
struct ReanimateRefHandle {
    uint32_t value;

    ReanimateRefHandle(const ReanimateRefHandle& other) : value(other.value) {}
};

class ReanimateSaveBuffer;
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const ReanimateRefHandle& handle, ReanimateedReferencePointer& reference) throw();  // looks the handle up
void BGSSaveGameBuffer_SaveFormID_TESForm_u_int(ReanimateSaveBuffer* buffer, ReanimateedReference* reference, int unk) throw();      // writes a reference
void CombatObjectT_Save_BGSSaveFormBuffer_CombatFormObject(ReanimateSaveBuffer* buffer, void* object);  // writes a combat object reference
void CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(ReanimateSaveBuffer* buffer, void* object);  // writes a second combat object reference
// src: RTTI (.?AVCombatMagicCasterReanimate@@, a CombatMagicCaster); fields from this function
struct ReanimateSaveView {
    void* vtable;
    void* unk08;
    void* unk10;                // 10
    void* unk18;
    void* unk20;                // 20
    ReanimateRefHandle corpse;  // 28
};

void CombatObjectT_SaveGame_BGSSaveFormBuffer(ReanimateSaveView* caster, ReanimateSaveBuffer* buffer);  // CombatObject's save

// src: RTTI (slot 3 of CombatMagicCasterReanimate's vtable); the function's name is not known. Saves the base object,
// the objects at +0x10 and +0x20, then the reference held by the handle at +0x28.
void CombatMagicCasterReanimate_SaveGame(ReanimateSaveView* object, ReanimateSaveBuffer* buffer)
{
    CombatObjectT_SaveGame_BGSSaveFormBuffer(object, buffer);
    CombatObjectT_Save_BGSSaveFormBuffer_CombatFormObject(buffer, object->unk10);
    CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(buffer, object->unk20);
    ReanimateedReferencePointer target;
    target.object = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ReanimateRefHandle(object->corpse), target);
    ReanimateedReference* reference = target.object;
    BGSSaveGameBuffer_SaveFormID_TESForm_u_int(buffer, reference, 0);
    // the NiPointer's release
    if (reference) {
        ReanimateHandleRefObject* ref = &reference->handleRef;
        if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
            ref->DeleteThis();
        }
    }
}
}   // namespace ns_CombatMagicCasterReanimate_SaveGame

// @f4 0x141059150
namespace ns_CombatMagicCasterReanimate_LoadGame {
// An untyped handle to a reference.  src: PC_PDB_2019 BSUntypedPointerHandle
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t iHandle;
};

// A typed handle to a reference.  src: PC_PDB_2019 BSPointerHandle
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

class Actor;

// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
public:
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& arHandle);
};

// A save game being read, form by form.  src: PC_PDB_2019 BGSLoadFormBuffer
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};

class BGSSaveFormBuffer;
class BGSSaveGameBuffer;

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public NiRefObject {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);

    // The base LoadGame, which reads nothing.
    void CombatObjectT_LoadGame_BGSLoadFormBuffer(LoadBuffer* apLoadGameBuffer);
};

// A combat object tied to forms.  src: PC_PDB_2019 CombatFormObject
class CombatFormObject : public CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer> {
};

class MagicItem;

// An inventory item of the combat AI.  src: PC_PDB_2019 (CombatInventoryItem)
class CombatInventoryItem : public CombatFormObject {
public:
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
};

// A spell, staff or potion as a combat inventory item.  src: PC_PDB_2019 (CombatInventoryItemMagic)
class CombatInventoryItemMagic : public CombatInventoryItem {
public:
    virtual MagicItem* Unk_16() const;
};

// Casts the magic of an inventory item.  src: PC_PDB_2019 CombatMagicCaster
class CombatMagicCaster : public CombatFormObject {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
    {
        CombatObjectT_LoadGame_BGSLoadFormBuffer(apLoadGameBuffer);
        spMagicItem = static_cast<CombatInventoryItemMagic*>(CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer>::Load(apLoadGameBuffer));
        pMagic = spMagicItem->Unk_16();
    }

    NiPointer<CombatInventoryItemMagic> spMagicItem;
    MagicItem* pMagic;
};

// A combat object saved by id.  src: PC_PDB_2019 CombatObject
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
};

// src: PC_PDB_2019 (CombatAimController)
class CombatAimController : public CombatObject {
};

// src: PC_PDB_2019 (CombatProjectileAimController)
class CombatProjectileAimController : public CombatAimController {
};

// Casts a spell that brings a dead actor back.  src: PC_PDB_2019 CombatMagicCasterReanimate
class CombatMagicCasterReanimate : public CombatMagicCaster {
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    NiPointer<CombatProjectileAimController> spAimController;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
};

// Reads the magic item, the aim controller and the target from a save game.  src: PC_PDB_2019 0x141059150
void CombatMagicCasterReanimate::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    CombatMagicCaster::LoadGame(apLoadGameBuffer);
    spAimController = static_cast<CombatProjectileAimController*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    apLoadGameBuffer->LoadFormID(hTarget);
}
}   // namespace ns_CombatMagicCasterReanimate_LoadGame

// @f4 0x141059200
namespace ns_CombatMagicCasterReanimate_GetObjectType {
extern uint32_t CombatMagicCasterReanimate_GetClassType_local_static_guard, CombatMagicCasterReanimate_GetClassType_uiclassType;
extern const char string_925[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterReanimate; caches the registered type ID.
uint32_t CombatMagicCasterReanimate_GetObjectType() {
    if (!(CombatMagicCasterReanimate_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterReanimate_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterReanimate_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_925);
    }
    return CombatMagicCasterReanimate_GetClassType_uiclassType;
}
}   // namespace ns_CombatMagicCasterReanimate_GetObjectType

// @f4 0x1410595a0
namespace ns_CombatMagicCasterReanimate_IsTargetValid {
class Actor
{
public:
	bool IsDisabled() const { return ((formFlags >> 11) & 1) != 0; }
	bool IsDeleted() const { return ((formFlags >> 5) & 1) != 0; }

	uint8_t  unk000[0x10];
	uint32_t formFlags;   // 010
	uint8_t  unk014[0x11C];
	uint32_t stateFlags;  // 130
};

class ActorHandler
{
public:
	bool CombatMagicCaster_CheckTargetValid_CombatController_Actor_CombatInventoryItemMagic(Actor* a_actor, void* a_context);
	bool CombatMagicCasterReanimate_IsTargetValid(void* a_context, Actor* a_actor);
};

bool ActorHandler::CombatMagicCasterReanimate_IsTargetValid(void* a_context, Actor* a_actor)
{
	bool result = false;
	if (a_actor && (a_actor->stateFlags & 0x1E0000) == 0x40000 && !a_actor->IsDisabled() && !a_actor->IsDeleted()) {
		if (CombatMagicCaster_CheckTargetValid_CombatController_Actor_CombatInventoryItemMagic(a_actor, a_context))
			result = true;
	}
	return result;
}
}   // namespace ns_CombatMagicCasterReanimate_IsTargetValid

// @f4 0x141059630
namespace ns_CombatMagicCasterParalyze_GetCategory {
extern float fCombatParalyzeTacticalDuration_uValue_str;

struct Object
{
    uint8_t pad0[0x10];
    void* field;
};

struct NestedObject
{
    uint8_t pad0[0x40];
    float field;
};

int CombatMagicCasterParalyze_GetCategory(Object* apObject)
{
    NestedObject* pNestedObject = static_cast<NestedObject*>(apObject->field);
    if (fCombatParalyzeTacticalDuration_uValue_str > pNestedObject->field)
    {
        return 5;
    }
    return 4;
}
}   // namespace ns_CombatMagicCasterParalyze_GetCategory

// @f4 0x1410598d0
namespace ns_CombatMagicCasterParalyze_CheckStartCast {
extern "C" bool CombatMagicCaster_CheckCost_CombatController(void* self, void* other);
extern "C" bool CombatMagicCaster_CheckAlreadyCast_CombatController(void* self, void* other);

// Accepts the pair when the first check passes and the second one rejects.
// src: reasoned name
bool Pair_Compare(void* self, void* other)
{
    bool result = false;
    if (CombatMagicCaster_CheckCost_CombatController(self, other)) {
        if (!CombatMagicCaster_CheckAlreadyCast_CombatController(self, other))
            result = true;
    }
    return result;
}
}   // namespace ns_CombatMagicCasterParalyze_CheckStartCast

// @f4 0x141059940
namespace ns_CombatMagicCasterParalyze_NotifyStopCast {
struct Ctx_141059940 { char pad[0x58]; void* target; };
struct Pair_141059940 { float a; float b; };
extern float AITimer_fTimer;
extern float fCombatMagicParalyzeRestrictTime_uValue_str;
extern char MagicParalyzeRestrictionTimerKey;
void CombatBlackboard_Set_AITimer(void* target, void* key, Pair_141059940* p);

void CombatMagicCasterParalyze_NotifyStopCast(void* self, Ctx_141059940* ctx)
{
    Pair_141059940 p;
    p.a = AITimer_fTimer;
    p.b = fCombatMagicParalyzeRestrictTime_uValue_str;
    CombatBlackboard_Set_AITimer(ctx->target, &MagicParalyzeRestrictionTimerKey, &p);
}
}   // namespace ns_CombatMagicCasterParalyze_NotifyStopCast

// @f4 0x141059980
namespace ns_CombatMagicCasterParalyze_GetObjectType {
extern uint32_t CombatMagicCasterParalyze_GetClassType_local_static_guard, CombatMagicCasterParalyze_GetClassType_uiclassType;
extern const char string_926[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterParalyze; caches the registered type ID.
uint32_t CombatMagicCasterParalyze_GetObjectType() {
    if (!(CombatMagicCasterParalyze_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterParalyze_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterParalyze_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_926);
    }
    return CombatMagicCasterParalyze_GetClassType_uiclassType;
}
}   // namespace ns_CombatMagicCasterParalyze_GetObjectType

// @f4 0x141059a10
namespace ns_CombatMagicCasterScript_CheckShouldEquip {
class TESObjectCELL;


class HandleManager;
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}

  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
  const unsigned *Raw() const { return &this->value; }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *parentCell;
};
class Actor : public TESObjectREFR {
public:
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorHandle h) throw()
      : direct(ptr), handle(ptr ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ~ActorRef() throw() {}
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

extern float AITimer_fTimer;
class AITimer {
public:
  float fStartTime, fTargetTime;
  bool IsExpired() const throw() { return AITimer_fTimer - fStartTime >= fTargetTime; }
};
template <class T> class CombatBlackboardKey;
class CombatBlackboard {
public:
  template <class T> T GetValue(const CombatBlackboardKey<T> &arKey) const throw();
};
extern const CombatBlackboardKey<AITimer> MagicScriptRestrictionTimerKey;

class CombatController {
public:
  char state[0x58];
  CombatBlackboard *pBlackboard;   // 58
  char state2[0x8];
  unsigned hAttacker, hTarget;     // 68
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;   // 178
  ActorSource Attacker() const throw() {
    return ActorSource(spCachedAttacker, ActorHandle(hAttacker));
  }
  ActorSource Target() const throw() {
    return ActorSource(spCachedTarget, ActorHandle(hTarget));
  }
  bool IsFleeing() const throw();
};

class MagicItem {
public:
  struct Methods {
    void *magicItemMethods[107];
    int (*GetDelivery)(const MagicItem *) throw();
  } *methods;
  int GetDelivery() const throw() { return methods->GetDelivery(this); }
};
class CombatInventoryItemMagic {
public:
  struct Methods {
    void *inventoryItemMethods[22];
    MagicItem *(*GetMagicItem)(const CombatInventoryItemMagic *) throw();
  } *methods;
  MagicItem *GetMagicItem() const throw() { return methods->GetMagicItem(this); }
};

class CombatMagicCaster {
protected:
  static bool CheckCost(const CombatController *apCombatController,
                        const CombatInventoryItemMagic *apMagicItem) throw();
  static bool CheckAlreadyCast(Actor *apTarget, const MagicItem *apMagic) throw();
  static bool CheckTargetValid(const CombatController *apCombatController, Actor *apTarget,
                               const CombatInventoryItemMagic *apMagicItem) throw();
};
class CombatMagicCasterScript : public CombatMagicCaster {
public:
  static bool CheckShouldEquip(const CombatController *apCombatController,
                               const CombatInventoryItemMagic *apMagicItem) throw();
};

// src: PC_PDB_2019 0x141059a10
bool CombatMagicCasterScript::CheckShouldEquip(
    const CombatController *apCombatController,
    const CombatInventoryItemMagic *apMagicItem) throw() {
  bool result = false;
  if (!apCombatController->IsFleeing() &&
      apCombatController->pBlackboard->GetValue(MagicScriptRestrictionTimerKey).IsExpired()) {
    ActorSource target = apMagicItem->GetMagicItem()->GetDelivery() == 0
                             ? apCombatController->Attacker()
                             : apCombatController->Target();
    ActorRef sptarget(target);
    if (CheckCost(apCombatController, apMagicItem) &&
        !CheckAlreadyCast(sptarget.actor, apMagicItem->GetMagicItem()) &&
        CheckTargetValid(apCombatController, sptarget.actor, apMagicItem))
      result = true;
  }
  return result;
}
}   // namespace ns_CombatMagicCasterScript_CheckShouldEquip

// @f4 0x141059bc0
namespace ns_CombatMagicCasterScript_CheckStartCast {
// The two cast stages of the script.  src: reasoned name
extern "C" bool CombatMagicCaster_CheckCost_CombatController(void* pThis, void* pArg);
extern "C" bool CombatMagicCaster_CheckAlreadyCast_CombatController(void* pThis, void* pArg);

bool CombatMagicCasterScript_CheckStartCast(void* pThis, void* pArg)
{
    bool bResult = false;
    if (CombatMagicCaster_CheckCost_CombatController(pThis, pArg))
    {
        if (!CombatMagicCaster_CheckAlreadyCast_CombatController(pThis, pArg))
            bResult = true;
    }
    return bResult;
}
}   // namespace ns_CombatMagicCasterScript_CheckStartCast

// @f4 0x141059c30
namespace ns_CombatMagicCasterScript_NotifyStopCast {
// The AI clock (seconds).
extern float AITimer_fTimer;

// A timer started at the current AI time that runs for a duration.
class AITimer
{
public:
    AITimer() {}
    explicit AITimer(float afDuration) : fStartTime(AITimer_fTimer), fDuration(afDuration) {}

    float fStartTime;   // 0x00
    float fDuration;    // 0x04
};

template <class T>
class CombatBlackboardKey
{
public:
    unsigned int uiHash;
};

// The combat blackboard key this timer is stored under (its name is not known).
extern CombatBlackboardKey<AITimer> MagicScriptRestrictionTimerKey;

class CombatBlackboard
{
public:
    template <class T>
    void Set(const CombatBlackboardKey<T>& arKey, const T& arValue);
};

class CombatController
{
public:
    char cPad00[0x58];
    CombatBlackboard* pBlackboard;   // 0x58
};

// The chain to the timer's duration (offsets read from this function; type names are placeholders).
struct SpellData
{
    char cPad000[0x168];
    float fCooldown;                 // 0x168
};

struct MagicItem
{
    char cPad00[0x10];
    SpellData* pData;                // 0x10
};

struct CombatInventoryItemMagic
{
    char cPad00[0x38];
    MagicItem* pMagicItem;           // 0x38
};

class CombatMagicCaster
{
public:
    virtual ~CombatMagicCaster();
    virtual void NotifyStopCast(const CombatController* apCombatController);

    void* pUnknown08;
    CombatInventoryItemMagic* pInventoryItem;   // 0x10
};

class CombatMagicCasterScript : public CombatMagicCaster
{
public:
    virtual void NotifyStopCast(const CombatController* apCombatController);
};

// src: PC_PDB_2019 0x141059c30
// Starts the spell's cooldown timer on the combat blackboard once the script spell stops being cast.
void CombatMagicCasterScript::NotifyStopCast(const CombatController* apCombatController)
{
    const float fCooldown = pInventoryItem->pMagicItem->pData->fCooldown;
    apCombatController->pBlackboard->Set(MagicScriptRestrictionTimerKey, AITimer(fCooldown));
}
}   // namespace ns_CombatMagicCasterScript_NotifyStopCast

// @f4 0x141059c80
namespace ns_CombatMagicCasterScript_GetObjectType {
extern uint32_t CombatMagicCasterScript_GetClassType_local_static_guard, CombatMagicCasterScript_GetClassType_uiclassType;
extern const char string_927[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterScript; caches the registered type ID.
uint32_t CombatMagicCasterScript_GetObjectType() {
    if (!(CombatMagicCasterScript_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterScript_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterScript_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_927);
    }
    return CombatMagicCasterScript_GetClassType_uiclassType;
}
}   // namespace ns_CombatMagicCasterScript_GetObjectType

// @f4 0x141059d00
namespace ns_lambda_ee6f2819_operator_call {
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* target);

int32_t lambda_ee6f2819_operator_call(void** owner)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*owner);
    return true;
}
}   // namespace ns_lambda_ee6f2819_operator_call

// @f4 0x141059d30
namespace ns_lambda_2bae8ffb_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* target);

int32_t lambda_2bae8ffb_operator_call(void** owner)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*owner);
    return true;
}
}   // namespace ns_lambda_2bae8ffb_operator_call

// @f4 0x141059d50
namespace ns_GetEffectMagnitudeStandard {
// Same code as 0x1401d0fe0 (matched). Original name unknown.

extern void EffectItem_GetMagnitude(void* value);

void GetEffectMagnitudeStandard(void*, void* value)
{
    EffectItem_GetMagnitude(value);
}
}   // namespace ns_GetEffectMagnitudeStandard

// @f4 0x141059d60
namespace ns_GetEffectMagnitudeCost {
struct Record_141059d60
{
    unsigned char unknown[0x18];
    float value;
};

float GetEffectMagnitudeCost(void*, const Record_141059d60* self)
{
    return self->value;
}
}   // namespace ns_GetEffectMagnitudeCost

// @f4 0x141059d70
namespace ns_GetEffectScoreStandard {
uint64_t EffectItem_IsHostile(uint64_t);
uint64_t EffectSetting_GetResistanceVariable(uint64_t);
class DispatchInterface141059d70_51 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual float Invoke(uint64_t, uint64_t, uint32_t) = 0;
};

float GetEffectScoreStandard(uint64_t arg1, uint64_t arg2, uint64_t arg3, float arg4)
{
    const uint64_t callResult271 = EffectItem_IsHostile(arg2);
    if (!(static_cast<uint8_t>(callResult271) == 0)) {
        const uint64_t value361 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
        if (!(value361 == 0)) {
            const uint64_t value431 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
            const uint64_t callResult471 = EffectSetting_GetResistanceVariable(value431);
            if (!(callResult471 == 0)) {
                const uint64_t value571 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
                const uint64_t value611 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
                const uint64_t value781 = *reinterpret_cast<const uint64_t*>((value571 + 0x110));
                const float callResult811 = reinterpret_cast<DispatchInterface141059d70_51*>((value571 + 0x110))->Invoke(value611, arg2, 0);
                return (callResult811 * arg4);
            } else {
                return arg4;
            }
        } else {
            return arg4;
        }
    } else {
        return arg4;
    }
}
}   // namespace ns_GetEffectScoreStandard

// @f4 0x141059e00
namespace ns_GetEffectScoreDamageStaminaMagicka {
struct Identified_141059e00
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t id;
};

struct Target_141059e00;

struct Context_141059e00
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Target_141059e00* unk28;
};

struct Request_141059e00
{
    uint32_t unk00;
    uint32_t id;
};

struct Player_141059e00
{
    uint64_t unk00;
    Identified_141059e00* unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    Identified_141059e00* unk240;
};

extern "C" float GetEffectScoreStandard(Context_141059e00* context, void* arg2, Request_141059e00* request);
extern "C" void* TESForm_GetFormByNumericID(uint32_t id);
extern "C" float Actor_GetActorValuePercentage_ActorValueInfo(Target_141059e00* target, void* form);
extern "C" Player_141059e00* BSTSingletonImplicit_ActorValue_QInstance();
extern "C" bool CombatUtilities_IsActorUsingMelee(Target_141059e00* target);

extern "C" float real_3e4ccccd;

float GetEffectScoreDamageStaminaMagicka(Context_141059e00* context, void* arg2, Request_141059e00* request)
{
    float value = GetEffectScoreStandard(context, arg2, request);
    if (value > 0.0f)
    {
        uint32_t id = request->id;
        void* form = id ? TESForm_GetFormByNumericID(id) : 0;

        Target_141059e00* target = context->unk28;
        if (target)
        {
            if (!form || Actor_GetActorValuePercentage_ActorValueInfo(target, form) > real_3e4ccccd)
            {
                if (BSTSingletonImplicit_ActorValue_QInstance()->unk08->id != request->id &&
                    BSTSingletonImplicit_ActorValue_QInstance()->unk240->id != request->id)
                    return value;

                if (CombatUtilities_IsActorUsingMelee(context->unk28))
                    return value;
            }
        }
        return 0.0f;
    }
    return value;
}
}   // namespace ns_GetEffectScoreDamageStaminaMagicka

// @f4 0x141059eb0
namespace ns_GetEffectScoreScript {
struct Data_141059eb0 { unsigned char unknown[0x164]; float value; };
struct Record_141059eb0 { unsigned char unknown[0x10]; Data_141059eb0* data; };

float GetEffectScoreScript(void*, const Record_141059eb0* self)
{
    return self->data->value;
}
}   // namespace ns_GetEffectScoreScript

// @f4 0x141059fb0
namespace ns_CheckForHostileCasterFunctor_operator_call {
struct Target_141059fb0
{
    char pad08[0xb0 - 0x8];
    int32_t count;          // 0xb0

    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void slot03();
    virtual void slot04();
    virtual void slot05();
    virtual void slot06();
    virtual void slot07();
    virtual void slot08();
    virtual void slot09();
    virtual void slot0A();
    virtual void slot0B();
    virtual void slot0C();
    virtual void slot0D();
    virtual void slot0E();
    virtual void slot0F();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot1A();
    virtual void slot1B();
    virtual void slot1C();
    virtual void slot1D();
    virtual void slot1E();
    virtual void slot1F();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot2A();
    virtual void slot2B();
    virtual void slot2C();
    virtual void slot2D();
    virtual void slot2E();
    virtual void slot2F();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();
    virtual void slot36();
    virtual void slot37();
    virtual void slot38();
    virtual void slot39();
    virtual void slot3A();
    virtual void slot3B();
    virtual void slot3C();
    virtual void slot3D();
    virtual void slot3E();
    virtual void slot3F();
    virtual void slot40();
    virtual void slot41();
    virtual void slot42();
    virtual void slot43();
    virtual void slot44();
    virtual void slot45();
    virtual void slot46();
    virtual void slot47();
    virtual void slot48();
    virtual void slot49();
    virtual void slot4A();
    virtual void slot4B();
    virtual void slot4C();
    virtual void slot4D();
    virtual void slot4E();
    virtual void slot4F();
    virtual void slot50();
    virtual void slot51();
    virtual void slot52();
    virtual void slot53();
    virtual void slot54();
    virtual void slot55();
    virtual void slot56();
    virtual void slot57();
    virtual void slot58();
    virtual void slot59();
    virtual void slot5A();
    virtual void slot5B();
    virtual void slot5C();
    virtual void slot5D();
    virtual void slot5E();
    virtual void slot5F();
    virtual void slot60();
    virtual void slot61();
    virtual void slot62();
    virtual void slot63();
    virtual void slot64();
    virtual void slot65();
    virtual void slot66();
    virtual void slot67();
    virtual void slot68();
    virtual void slot69();
    virtual void slot6A();
    virtual int slot6B();
};

struct Inner_141059fb0
{
    char pad00[0xe0];
    void* data;             // 0xe0
};

struct Source_141059fb0
{
    char pad00[0x28];
    Target_141059fb0* target;   // 0x28
    uint32_t type;              // 0x30
};

Inner_141059fb0* MagicItem_GetAVEffect(Target_141059fb0* target);
float CombatUtilities_GetProjectileMaximumRange(void* data, float arg);

struct Query_141059fb0
{
    float threshold;        // 0x00
    bool allowType2;        // 0x04
    bool found;             // 0x05

    bool CheckForHostileCasterFunctor_operator_call(Source_141059fb0* source);
};

bool Query_141059fb0::CheckForHostileCasterFunctor_operator_call(Source_141059fb0* source)
{
    if (source)
    {
        uint32_t type = source->type;
        if (type - 3 <= 1 || (allowType2 && type == 2))
        {
            Target_141059fb0* target = source->target;
            if (target && target->count > 0 && target->slot6B() == 2)
            {
                Inner_141059fb0* inner = MagicItem_GetAVEffect(target);
                if (inner && inner->data)
                {
                    float value = CombatUtilities_GetProjectileMaximumRange(inner->data, 0.0f);
                    if (value * value > threshold)
                        found = true;
                }
            }
        }
    }
    return !found;
}
}   // namespace ns_CheckForHostileCasterFunctor_operator_call

// @f4 0x14105a0a0
namespace ns_lambda_f3c0c492_operator_call {
extern uint32_t BGSEquipIndex_INVALID;
extern float fCombatMagicStaggerDistance_uValue_str;

extern "C" uint8_t Actor_IsAttacking(void* actor, uint32_t index);
extern "C" uint8_t Actor_GetBlocking(void* actor);
extern "C" uint8_t Actor_IsCasting(void* actor, void* magic);
extern "C" float CombatUtilities_GetAttackerTargetExtents_TESObjectREFR_TESObjectREFR(void* a, void* b);
extern "C" float CombatUtilities_CalculateDistanceSquared_TESObjectREFR_TESObjectREFR(void* a, void* b);

bool lambda_f3c0c492_operator_call(void* a1, void* a2, void* a3)
{
    void* attacker = a3;
    void* target = a2;
    float radius;
    float measured;
    float distance;

    if (Actor_IsAttacking(attacker, BGSEquipIndex_INVALID) == 0)
    {
        if (Actor_GetBlocking(attacker) == 0)
        {
            if (Actor_IsCasting(attacker, 0) == 0)
            {
                radius = fCombatMagicStaggerDistance_uValue_str;
                measured = CombatUtilities_GetAttackerTargetExtents_TESObjectREFR_TESObjectREFR(target, attacker);
                (&distance)[0] = CombatUtilities_CalculateDistanceSquared_TESObjectREFR_TESObjectREFR(target, attacker);
                float sum = measured + radius;
                if (distance >= sum * sum)
                    return false;
            }
        }
    }
    return true;
}
}   // namespace ns_lambda_f3c0c492_operator_call

// @f4 0x14105a180
namespace ns_lambda_1c7fffcd_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_1c7fffcd_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_1c7fffcd_operator_call

// @f4 0x14105a200
namespace ns_lambda_7217366c_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* apList, void* apObject, unsigned int auiValue);

bool lambda_7217366c_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_7217366c_operator_call

// @f4 0x14105a280
namespace ns_lambda_4879b27b_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_4879b27b_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_4879b27b_operator_call

// @f4 0x14105a310
namespace ns_lambda_0af18164_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_0af18164_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_0af18164_operator_call

// @f4 0x14105a360
namespace ns_lambda_0af18164_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_0af18164_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_0af18164_helper_func_cdecl

// @f4 0x14105a3e0
namespace ns_lambda_7c24571a_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_7c24571a_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_7c24571a_operator_call

// @f4 0x14105a400
namespace ns_lambda_7c24571a_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool lambda_7c24571a_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, apArg);
	return true;
}
}   // namespace ns_lambda_7c24571a_helper_func_cdecl

// @f4 0x14105a450
namespace ns_lambda_27fd5510_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_4;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_27fd5510_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_4;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_lambda_27fd5510_operator_call

// @f4 0x14105a4a0
namespace ns_lambda_27fd5510_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_27fd5510_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_27fd5510_helper_func_cdecl

// @f4 0x14105a520
namespace ns_lambda_4500b518_operator_call {
// src: modding community (TESForm, formType at 0x1A)
struct TESForm
{
    uint64_t vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* array, TESForm* const& form);

struct FormTypeFilter
{
    const uint8_t* formType;
    void** array;
};

uint32_t lambda_4500b518_operator_call(const FormTypeFilter* filter, TESForm* const& form)
{
    if (form->formType == *filter->formType)
    {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*filter->array, form);
    }
    return 1;
}
}   // namespace ns_lambda_4500b518_operator_call

// @f4 0x14105a560
namespace ns_lambda_4ef867e2_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int lambda_4ef867e2_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_lambda_4ef867e2_operator_call

// @f4 0x14105a6a0
namespace ns_lambda_0451599c_operator_call {
struct Form
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector
{
    void* unk00;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_0451599c_operator_call(Functor* self, Form** form)
{
    return (*self)(form);
}
}   // namespace ns_lambda_0451599c_operator_call

// @f4 0x14105a800
namespace ns_lambda_046db60e_operator_call {
struct Actor;
struct Position;
struct CombatGroup;
struct CombatController;
struct CandidateFilter;

struct SearchOrigin
{
    const Position* position;
    Actor* actor;
};

struct ActorHandle
{
    uint32_t value;
};

float CombatUtilities_CalculateDistanceSquared_TESObjectREFR_NiPoint3(Actor*, const Position*);
bool CombatMagicCaster_CheckTargetValid_CombatController_Actor_CombatInventoryItemMagic(CombatGroup*, Actor*, CombatController*);
bool lambda_f3c0c492_operator_call(CandidateFilter*, Actor*, Actor*);
ActorHandle* Actor_GetActorHandle(Actor*, ActorHandle*);

struct NearbyActorVisitor
{
    SearchOrigin* origin;
    const Position* center;
    const float* radius;
    CombatGroup** group;
    CombatController** controller;
    CandidateFilter* filter;
    ActorHandle* result;

    bool lambda_046db60e_operator_call(Actor* candidate);
};

bool NearbyActorVisitor::lambda_046db60e_operator_call(Actor* candidate)
{
    if (candidate != origin->actor)
    {
        const float distanceSquared = CombatUtilities_CalculateDistanceSquared_TESObjectREFR_NiPoint3(candidate, center);
        const float searchRadius = *radius;
        if (!(distanceSquared >= searchRadius * searchRadius) &&
            CombatMagicCaster_CheckTargetValid_CombatController_Actor_CombatInventoryItemMagic(*group, candidate, *controller))
        {
            Actor* source = origin->actor;
            if (lambda_f3c0c492_operator_call(filter, source, candidate))
            {
                ActorHandle handle;
                *result = *Actor_GetActorHandle(candidate, &handle);
            }
        }
    }
    return result->value == 0;
}
}   // namespace ns_lambda_046db60e_operator_call

// @f4 0x14105ab70
namespace ns_CreateMagicItem_CombatMagicCasterArmor {
struct GenericObject {
    void* vtable;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagicT_vftable_45;
extern char CombatInventoryItemMagicT_vftable_46;
extern char CombatInventoryItemMagicT_vftable_47;
extern char CombatInventoryItemMagicT_vftable_48;

void* MemoryManager_Allocate(void* heap, size_t size, size_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void CombatInventoryItemMagic_ctor_TESForm_float(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
GenericObject* CreateMagicItem_CombatMagicCasterArmor(int kind, void* argument, float value)
{
    GenericObject* result = 0;
    switch (kind) {
    case 4: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_45;
            result = object;
        }
        break;
    }
    case 6: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_46;
            result = object;
        }
        break;
    }
    case 7: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_47;
            result = object;
        }
        break;
    }
    case 8: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_48;
            result = object;
        }
        break;
    }
    }
    return result;
}
}   // namespace ns_CreateMagicItem_CombatMagicCasterArmor

// @f4 0x14105ad20
namespace ns_CreateMagicItem_CombatMagicCasterBoundItem {
struct GenericObject {
    void* vtable;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagicT_vftable_41;
extern char CombatInventoryItemMagicT_vftable_42;
extern char CombatInventoryItemMagicT_vftable_43;
extern char CombatInventoryItemMagicT_vftable_44;

void* MemoryManager_Allocate(void* heap, size_t size, size_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void CombatInventoryItemMagic_ctor_TESForm_float(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
GenericObject* CreateMagicItem_CombatMagicCasterBoundItem(int kind, void* argument, float value)
{
    GenericObject* result = 0;
    switch (kind) {
    case 4: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_41;
            result = object;
        }
        break;
    }
    case 6: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_42;
            result = object;
        }
        break;
    }
    case 7: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_43;
            result = object;
        }
        break;
    }
    case 8: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_44;
            result = object;
        }
        break;
    }
    }
    return result;
}
}   // namespace ns_CreateMagicItem_CombatMagicCasterBoundItem

// @f4 0x14105aed0
namespace ns_CreateMagicItem_CombatMagicCasterChameleon {
struct GenericObject {
    void* vtable;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagicT_vftable_37;
extern char CombatInventoryItemMagicT_vftable_38;
extern char CombatInventoryItemMagicT_vftable_39;
extern char CombatInventoryItemMagicT_vftable_40;

void* MemoryManager_Allocate(void* heap, size_t size, size_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void CombatInventoryItemMagic_ctor_TESForm_float(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
GenericObject* CreateMagicItem_CombatMagicCasterChameleon(int kind, void* argument, float value)
{
    GenericObject* result = 0;
    switch (kind) {
    case 4: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_37;
            result = object;
        }
        break;
    }
    case 6: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_38;
            result = object;
        }
        break;
    }
    case 7: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_39;
            result = object;
        }
        break;
    }
    case 8: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_40;
            result = object;
        }
        break;
    }
    }
    return result;
}
}   // namespace ns_CreateMagicItem_CombatMagicCasterChameleon

// @f4 0x14105b080
namespace ns_CreateMagicItem_CombatMagicCasterCloak {
struct GenericObject {
    void* vtable;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagicT_vftable_25;
extern char CombatInventoryItemMagicT_vftable_26;
extern char CombatInventoryItemMagicT_vftable_27;
extern char CombatInventoryItemMagicT_vftable_28;

void* MemoryManager_Allocate(void* heap, size_t size, size_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void CombatInventoryItemMagic_ctor_TESForm_float(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
GenericObject* CreateMagicItem_CombatMagicCasterCloak(int kind, void* argument, float value)
{
    GenericObject* result = 0;
    switch (kind) {
    case 4: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_25;
            result = object;
        }
        break;
    }
    case 6: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_26;
            result = object;
        }
        break;
    }
    case 7: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_27;
            result = object;
        }
        break;
    }
    case 8: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_28;
            result = object;
        }
        break;
    }
    }
    return result;
}
}   // namespace ns_CreateMagicItem_CombatMagicCasterCloak

// @f4 0x14105b230
namespace ns_CreateMagicItem_CombatMagicCasterDisarm {
struct GenericObject {
    void* vtable;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagicT_vftable_21;
extern char CombatInventoryItemMagicT_vftable_22;
extern char CombatInventoryItemMagicT_vftable_23;
extern char CombatInventoryItemMagicT_vftable_24;

void* MemoryManager_Allocate(void* heap, size_t size, size_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void CombatInventoryItemMagic_ctor_TESForm_float(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
GenericObject* CreateMagicItem_CombatMagicCasterDisarm(int kind, void* argument, float value)
{
    GenericObject* result = 0;
    switch (kind) {
    case 4: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_21;
            result = object;
        }
        break;
    }
    case 6: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_22;
            result = object;
        }
        break;
    }
    case 7: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_23;
            result = object;
        }
        break;
    }
    case 8: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_24;
            result = object;
        }
        break;
    }
    }
    return result;
}
}   // namespace ns_CreateMagicItem_CombatMagicCasterDisarm

// @f4 0x14105b3e0
namespace ns_CreateMagicItem_CombatMagicCasterInvisibility {
struct GenericObject {
    void* vtable;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagicT_vftable_33;
extern char CombatInventoryItemMagicT_vftable_34;
extern char CombatInventoryItemMagicT_vftable_35;
extern char CombatInventoryItemMagicT_vftable_36;

void* MemoryManager_Allocate(void* heap, size_t size, size_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void CombatInventoryItemMagic_ctor_TESForm_float(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
GenericObject* CreateMagicItem_CombatMagicCasterInvisibility(int kind, void* argument, float value)
{
    GenericObject* result = 0;
    switch (kind) {
    case 4: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_33;
            result = object;
        }
        break;
    }
    case 6: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_34;
            result = object;
        }
        break;
    }
    case 7: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_35;
            result = object;
        }
        break;
    }
    case 8: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_36;
            result = object;
        }
        break;
    }
    }
    return result;
}
}   // namespace ns_CreateMagicItem_CombatMagicCasterInvisibility

// @f4 0x14105b590
namespace ns_CreateMagicItem_CombatMagicCasterLight {
struct GenericObject {
    void* vtable;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagicT_vftable_29;
extern char CombatInventoryItemMagicT_vftable_30;
extern char CombatInventoryItemMagicT_vftable_31;
extern char CombatInventoryItemMagicT_vftable_32;

void* MemoryManager_Allocate(void* heap, size_t size, size_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void CombatInventoryItemMagic_ctor_TESForm_float(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
GenericObject* CreateMagicItem_CombatMagicCasterLight(int kind, void* argument, float value)
{
    GenericObject* result = 0;
    switch (kind) {
    case 4: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_29;
            result = object;
        }
        break;
    }
    case 6: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_30;
            result = object;
        }
        break;
    }
    case 7: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_31;
            result = object;
        }
        break;
    }
    case 8: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_32;
            result = object;
        }
        break;
    }
    }
    return result;
}
}   // namespace ns_CreateMagicItem_CombatMagicCasterLight

// @f4 0x14105b740
namespace ns_CreateMagicItem_CombatMagicCasterOffensive {

struct GenericObject {
    void* vtable;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagicT_vftable;
extern char CombatInventoryItemMagicT_vftable_2;
extern char CombatInventoryItemMagicT_vftable_3;
extern char CombatInventoryItemMagicT_vftable_4;

void* MemoryManager_Allocate(void* heap, size_t size, size_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void CombatInventoryItemMagic_ctor_TESForm_float(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
GenericObject* CreateMagicItem_CombatMagicCasterOffensive(int kind, void* argument, float value)
{
    GenericObject* result = 0;
    switch (kind) {
    case 4: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable;
            result = object;
        }
        break;
    }
    case 6: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_2;
            result = object;
        }
        break;
    }
    case 7: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_3;
            result = object;
        }
        break;
    }
    case 8: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_4;
            result = object;
        }
        break;
    }
    }
    return result;
}

}   // namespace ns_CreateMagicItem_CombatMagicCasterOffensive

// @f4 0x14105b8f0
namespace ns_CreateMagicItem_CombatMagicCasterParalyze {
struct GenericObject {
    void* vtable;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagicT_vftable_57;
extern char CombatInventoryItemMagicT_vftable_58;
extern char CombatInventoryItemMagicT_vftable_59;
extern char CombatInventoryItemMagicT_vftable_60;

void* MemoryManager_Allocate(void* heap, size_t size, size_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void CombatInventoryItemMagic_ctor_TESForm_float(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
GenericObject* CreateMagicItem_CombatMagicCasterParalyze(int kind, void* argument, float value)
{
    GenericObject* result = 0;
    switch (kind) {
    case 4: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_57;
            result = object;
        }
        break;
    }
    case 6: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_58;
            result = object;
        }
        break;
    }
    case 7: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_59;
            result = object;
        }
        break;
    }
    case 8: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_60;
            result = object;
        }
        break;
    }
    }
    return result;
}
}   // namespace ns_CreateMagicItem_CombatMagicCasterParalyze

// @f4 0x14105baa0
namespace ns_CreateMagicItem_CombatMagicCasterReanimate {

struct GenericObject {
    void* vtable;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagicT_vftable_53;
extern char CombatInventoryItemMagicT_vftable_54;
extern char CombatInventoryItemMagicT_vftable_55;
extern char CombatInventoryItemMagicT_vftable_56;

void* MemoryManager_Allocate(void* heap, size_t size, size_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void CombatInventoryItemMagic_ctor_TESForm_float(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
GenericObject* CreateMagicItem_CombatMagicCasterReanimate(int kind, void* argument, float value)
{
    GenericObject* result = 0;
    switch (kind) {
    case 4: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_53;
            result = object;
        }
        break;
    }
    case 6: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_54;
            result = object;
        }
        break;
    }
    case 7: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_55;
            result = object;
        }
        break;
    }
    case 8: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_56;
            result = object;
        }
        break;
    }
    }
    return result;
}

}   // namespace ns_CreateMagicItem_CombatMagicCasterReanimate

// @f4 0x14105bc50
namespace ns_CreateMagicItem_CombatMagicCasterRestore {

struct GenericObject {
    void* vtable;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagicT_vftable_9;
extern char CombatInventoryItemMagicT_vftable_10;
extern char CombatInventoryItemMagicT_vftable_11;
extern char CombatInventoryItemMagicT_vftable_12;

void* MemoryManager_Allocate(void* heap, size_t size, size_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void CombatInventoryItemMagic_ctor_TESForm_float(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
GenericObject* CreateMagicItem_CombatMagicCasterRestore(int kind, void* argument, float value)
{
    GenericObject* result = 0;
    switch (kind) {
    case 4: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_9;
            result = object;
        }
        break;
    }
    case 6: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_10;
            result = object;
        }
        break;
    }
    case 7: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_11;
            result = object;
        }
        break;
    }
    case 8: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_12;
            result = object;
        }
        break;
    }
    }
    return result;
}

}   // namespace ns_CreateMagicItem_CombatMagicCasterRestore

// @f4 0x14105be00
namespace ns_CreateMagicItem_CombatMagicCasterScript {

struct GenericObject {
    void* vtable;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagicT_vftable_61;
extern char CombatInventoryItemMagicT_vftable_62;
extern char CombatInventoryItemMagicT_vftable_63;
extern char CombatInventoryItemMagicT_vftable_64;

void* MemoryManager_Allocate(void* heap, size_t size, size_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void CombatInventoryItemMagic_ctor_TESForm_float(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
GenericObject* CreateMagicItem_CombatMagicCasterScript(int kind, void* argument, float value)
{
    GenericObject* result = 0;
    switch (kind) {
    case 4: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_61;
            result = object;
        }
        break;
    }
    case 6: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_62;
            result = object;
        }
        break;
    }
    case 7: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_63;
            result = object;
        }
        break;
    }
    case 8: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_64;
            result = object;
        }
        break;
    }
    }
    return result;
}

}   // namespace ns_CreateMagicItem_CombatMagicCasterScript

// @f4 0x14105bfb0
namespace ns_CreateMagicItem_CombatMagicCasterStagger {

struct GenericObject {
    void* vtable;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagicT_vftable_17;
extern char CombatInventoryItemMagicT_vftable_18;
extern char CombatInventoryItemMagicT_vftable_19;
extern char CombatInventoryItemMagicT_vftable_20;

void* MemoryManager_Allocate(void* heap, size_t size, size_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void CombatInventoryItemMagic_ctor_TESForm_float(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
GenericObject* CreateMagicItem_CombatMagicCasterStagger(int kind, void* argument, float value)
{
    GenericObject* result = 0;
    switch (kind) {
    case 4: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_17;
            result = object;
        }
        break;
    }
    case 6: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_18;
            result = object;
        }
        break;
    }
    case 7: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_19;
            result = object;
        }
        break;
    }
    case 8: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_20;
            result = object;
        }
        break;
    }
    }
    return result;
}

}   // namespace ns_CreateMagicItem_CombatMagicCasterStagger

// @f4 0x14105c160
namespace ns_CreateMagicItem_CombatMagicCasterSummon {
struct GenericObject {
    void* vtable;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagicT_vftable_13;
extern char CombatInventoryItemMagicT_vftable_14;
extern char CombatInventoryItemMagicT_vftable_15;
extern char CombatInventoryItemMagicT_vftable_16;

void* MemoryManager_Allocate(void* heap, size_t size, size_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void CombatInventoryItemMagic_ctor_TESForm_float(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
GenericObject* CreateMagicItem_CombatMagicCasterSummon(int kind, void* argument, float value)
{
    GenericObject* result = 0;
    switch (kind) {
    case 4: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_13;
            result = object;
        }
        break;
    }
    case 6: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_14;
            result = object;
        }
        break;
    }
    case 7: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_15;
            result = object;
        }
        break;
    }
    case 8: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_16;
            result = object;
        }
        break;
    }
    }
    return result;
}
}   // namespace ns_CreateMagicItem_CombatMagicCasterSummon

// @f4 0x14105c310
namespace ns_CreateMagicItem_CombatMagicCasterTargetEffect {
struct GenericObject {
    void* vtable;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagicT_vftable_49;
extern char CombatInventoryItemMagicT_vftable_50;
extern char CombatInventoryItemMagicT_vftable_51;
extern char CombatInventoryItemMagicT_vftable_52;

void* MemoryManager_Allocate(void* heap, size_t size, size_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void CombatInventoryItemMagic_ctor_TESForm_float(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
GenericObject* CreateMagicItem_CombatMagicCasterTargetEffect(int kind, void* argument, float value)
{
    GenericObject* result = 0;
    switch (kind) {
    case 4: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_49;
            result = object;
        }
        break;
    }
    case 6: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_50;
            result = object;
        }
        break;
    }
    case 7: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_51;
            result = object;
        }
        break;
    }
    case 8: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_52;
            result = object;
        }
        break;
    }
    }
    return result;
}
}   // namespace ns_CreateMagicItem_CombatMagicCasterTargetEffect

// @f4 0x14105c4c0
namespace ns_CreateMagicItem_CombatMagicCasterWard {
struct GenericObject {
    void* vtable;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char CombatInventoryItemMagicT_vftable_5;
extern char CombatInventoryItemMagicT_vftable_6;
extern char CombatInventoryItemMagicT_vftable_7;
extern char CombatInventoryItemMagicT_vftable_8;

void* MemoryManager_Allocate(void* heap, size_t size, size_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void CombatInventoryItemMagic_ctor_TESForm_float(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
GenericObject* CreateMagicItem_CombatMagicCasterWard(int kind, void* argument, float value)
{
    GenericObject* result = 0;
    switch (kind) {
    case 4: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_5;
            result = object;
        }
        break;
    }
    case 6: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_6;
            result = object;
        }
        break;
    }
    case 7: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_7;
            result = object;
        }
        break;
    }
    case 8: {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor_TESForm_float(object, argument, value);
            object->vtable = &CombatInventoryItemMagicT_vftable_8;
            result = object;
        }
        break;
    }
    }
    return result;
}
}   // namespace ns_CreateMagicItem_CombatMagicCasterWard

// @f4 0x14105cae0
namespace ns_MagicTarget_ForEachActiveEffect_MagicCastOnTarget {
// addr: 0x14105cae0
// src: public symbol name, PC_PDB_2019 0x14105cae0
// MagicTarget::ForEachActiveEffect with the functor that looks for an effect cast by a given spell

struct ActiveEffect
{
    char pad00[0x48];
    void* pSpell;                                               // 0x48
};

struct ActiveEffectList
{
    ActiveEffect** data;                              // 0x00
    char pad08[8];
    unsigned int size;                                          // 0x10
    char pad14[4];
    char cLock;                                                 // 0x18

    struct iterator
    {
        ActiveEffect** p;
        iterator(ActiveEffect** a) : p(a) {}
        bool operator!=(const iterator& o) const { return p != o.p; }
        void operator++() { ++p; }
        ActiveEffect*& operator*() const { return *p; }
    };

    iterator begin() { return iterator(size == 0 ? 0 : data); }
    iterator end() { return iterator(size == 0 ? 0 : data + size); }
};

struct MagicCastOnTarget
{
    void* pSpell;                                               // 0x00
    bool bFound;                                                // 0x08

    bool operator()(ActiveEffect* apEffect)
    {
        bFound = apEffect && apEffect->pSpell == pSpell;
        return bFound;
    }
};

class MagicTarget_14105cae0
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual ActiveEffectList* GetActiveEffectList();  // 0x38

    void MagicTarget_ForEachActiveEffect_MagicCastOnTarget(MagicCastOnTarget& arFunc);
};

void MagicTarget_14105cae0::MagicTarget_ForEachActiveEffect_MagicCastOnTarget(MagicCastOnTarget& arFunc)
{
    ActiveEffectList* pList = GetActiveEffectList();
    if (pList)
    {
        ++pList->cLock;
        for (ActiveEffectList::iterator it = pList->begin(), e = pList->end(); it != e; ++it)
        {
            if (arFunc(*it))
            {
                break;
            }
        }
        --pList->cLock;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_MagicCastOnTarget

// @f4 0x14105cb60
namespace ns_Actor_ForEachAttackState_lambda_86de5762 {
// src: PC_PDB_2019 0x14105cb60

class TESForm;
class BGSLocation;
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();

    volatile long uiRefCount;
};

namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1,
    };
}

enum ATTACK_STATE_ENUM {
    ATTACK_STATE_NONE = 0,
};

// An object together with its (reference-counted) instance data.
class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    ~BGSObjectInstance() {
        TBO_InstanceData* pData = pInstanceData;
        if (pData && _InterlockedDecrement(&pData->uiRefCount) == 0) {
            delete pData;
        }
    }

    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

// Passed as the functor's third argument for the empty instance (uninitialized data, set at run time).
extern unsigned int BGSEquipIndex_DEFAULT;

// The caller's functor: stops on the melee attack states 8-11 and 15-16, continues on any other.
struct MeleeAttackStateFunctor {
    BSContainer::ForEachResult operator()(ATTACK_STATE_ENUM aeState, const BGSObjectInstance& arInstance, unsigned int auiValue) const {
        if (static_cast<unsigned int>(aeState - 15) <= 1 || static_cast<unsigned int>(aeState - 8) <= 3) {
            return BSContainer::kStop;
        }
        return BSContainer::kContinue;
    }
};

// Per equipped item: refers to the found flag and the caller's functor.
struct AttackStateItemVisitor {
    bool& rbfoundMeleeAttackState;
    const MeleeAttackStateFunctor& rFunctor;
};

// Passed to the process's equipped-item walk; refers to the per-item visitor.
struct EquippedItemVisitor {
    AttackStateItemVisitor& rVisitor;
};

class AIProcess;

// AIProcess::ForEachEquippedItem for EquippedItemVisitor.
BSContainer::ForEachResult AIProcess_ForEachEquippedItem_lambda_766a347b(AIProcess* apProcess, unsigned char aucUnknown, const EquippedItemVisitor& arVisitor);

class MagicTarget {
public:
    virtual ~MagicTarget();

    void* pUnknown08;
    void* pUnknown10;
};

class ActorState {
public:
    virtual ~ActorState();

    unsigned int moveMode : 14;
    unsigned int flyState : 3;
    unsigned int lifeState : 4;
    unsigned int knockState : 4;
    unsigned int meleeAttackState : 3;
    unsigned int uiUnknownFlags1 : 4;
    unsigned int uiFlags2;
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
public:
    BSContainer::ForEachResult ForEachAttackState(const MeleeAttackStateFunctor& arFunctor) const;

    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
    void* pUnknown160;
    void* pUnknown168;
    void* pUnknown170;
    void* pUnknown178;
    void* pUnknown180;
    void* pUnknown188;
    void* pUnknown190;
    void* pUnknown198;
    void* pUnknown1A0;
    void* pUnknown1A8;
    void* pUnknown1B0;
    void* pUnknown1B8;
    void* pUnknown1C0;
    void* pUnknown1C8;
    void* pUnknown1D0;
    void* pUnknown1D8;
    void* pUnknown1E0;
    void* pUnknown1E8;
    void* pUnknown1F0;
    void* pUnknown1F8;
    void* pUnknown200;
    void* pUnknown208;
    void* pUnknown210;
    void* pUnknown218;
    void* pUnknown220;
    void* pUnknown228;
    void* pUnknown230;
    void* pUnknown238;
    void* pUnknown240;
    void* pUnknown248;
    void* pUnknown250;
    void* pUnknown258;
    void* pUnknown260;
    void* pUnknown268;
    void* pUnknown270;
    void* pUnknown278;
    void* pUnknown280;
    void* pUnknown288;
    void* pUnknown290;
    void* pUnknown298;
    void* pUnknown2A0;
    void* pUnknown2A8;
    void* pUnknown2B0;
    void* pUnknown2B8;
    void* pUnknown2C0;
    void* pUnknown2C8;
    unsigned int m_uFlags;
    float fUpdateTargetTimer;
    NiPoint3 EditorLocCoord;
    NiPoint3 EditorLocRot;
    TESForm* pEditorLocForm;
    BGSLocation* pEditorLocation;
    AIProcess* pCurrentProcess;
};

// Actor::ForEachAttackState<lambda>: walks the current process's equipped items with a visitor that refers to the
// functor; if the walk continued to the end, found no melee attack state and the actor has a melee attack state,
// calls the functor once more with that state and an empty object instance.
BSContainer::ForEachResult Actor::ForEachAttackState(const MeleeAttackStateFunctor& arFunctor) const {
    bool bfoundMeleeAttackState = false;
    AttackStateItemVisitor kItemVisitor = {bfoundMeleeAttackState, arFunctor};
    EquippedItemVisitor kVisitor = {kItemVisitor};
    BSContainer::ForEachResult eResult = AIProcess_ForEachEquippedItem_lambda_766a347b(pCurrentProcess, 0x2B, kVisitor);
    if (eResult == BSContainer::kContinue && !bfoundMeleeAttackState && meleeAttackState != ATTACK_STATE_NONE) {
        BGSObjectInstance kUnarmed(nullptr, nullptr);
        eResult = arFunctor(static_cast<ATTACK_STATE_ENUM>(meleeAttackState), kUnarmed, BGSEquipIndex_DEFAULT);
    }
    return eResult;
}
}   // namespace ns_Actor_ForEachAttackState_lambda_86de5762

// @f4 0x14105cd10
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_07fe3788 {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_766a347b(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_07fe3788(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_766a347b(process, 0x2b, &slot);
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_07fe3788

// @f4 0x14105cd30
namespace ns_ProcessLists_ForEachLoadedActor_lambda_046db60e {
uint64_t lambda_046db60e_operator_call(uint64_t, uint64_t);
uint64_t BSTArray_ForEach_lambda_ac43a502(uint64_t, uint64_t);

extern uint64_t pPlayer_2;

uint64_t ProcessLists_ForEachLoadedActor_lambda_046db60e(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value1 = pPlayer_2;
    const uint64_t callResult1 = lambda_046db60e_operator_call(arg2, value1);
    if (static_cast<uint32_t>(callResult1) != 1) {
        return callResult1;
    }
    outputValue1 = arg2;
    const uint64_t callResult2 = BSTArray_ForEach_lambda_ac43a502(arg1 + 0x40, reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult2;
}
}   // namespace ns_ProcessLists_ForEachLoadedActor_lambda_046db60e

// @f4 0x14105cd80
namespace ns_ProcessLists_ForEachLoadedActor_lambda_3e443665 {
uint64_t lambda_3e443665_operator_call(uint64_t, uint64_t);
uint64_t BSTArray_ForEach_lambda_edb3efbe(uint64_t, uint64_t);

extern uint64_t pPlayer_2;

uint64_t ProcessLists_ForEachLoadedActor_lambda_3e443665(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value1 = pPlayer_2;
    const uint64_t callResult1 = lambda_3e443665_operator_call(arg2, value1);
    if (static_cast<uint32_t>(callResult1) != 1) {
        return callResult1;
    }
    outputValue1 = arg2;
    const uint64_t callResult2 = BSTArray_ForEach_lambda_edb3efbe(arg1 + 0x40, reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult2;
}
}   // namespace ns_ProcessLists_ForEachLoadedActor_lambda_3e443665

// @f4 0x14105cdd0
namespace ns_Actor_ForEachMagicCaster_CheckForHostileCasterFunctor {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x3c8];
    unsigned char m3c8; // +0x3c8
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x28];
    Object5* m28; // +0x28
    int m30; // +0x30
};

struct Object4
{
    float m0; // +0x0
    unsigned char m4; // +0x4
    unsigned char m5; // +0x5
};

struct Object5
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
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual int vf107();
    uint8_t pad8[0xa8];
    int mb0; // +0xb0
};

struct Object6
{
    uint8_t pad0[0xe0];
    void* me0; // +0xe0
};

Object6* MagicItem_GetAVEffect(void*);
float CombatUtilities_GetProjectileMaximumRange(void*, float);

void Actor_ForEachMagicCaster_CheckForHostileCasterFunctor(Object* apArg1, Object4* apArg2)
{
    unsigned char cur;
    int cur2;
    Object2* cur3;
    void* value9;
    void* value8;
    void* value4;
    int result;
    Object6* result2;
    float result3;
    cur = 1;
    cur2 = 0;
    cur3 = (Object2*)&apArg1->m3c8;
    do
    {
        if (cur == 0)
        {
            return;
        }
        value9 = cur3->m0;
        if (cur3->m0 != 0)
        {
            if (((unsigned int)(cur3->m0->m30 - 3)) > 1)
            {
                if (!(apArg2->m4 != 0 && cur3->m0->m30 == 2))
                {
                    goto L_99;
                }
            }
            value8 = cur3->m0->m28;
            if (cur3->m0->m28 != 0 && cur3->m0->m28->mb0 > 0)
            {
                value4 = cur3->m0->m28;
                result = cur3->m0->m28->vf107();
                if (result == 2)
                {
                    result2 = (Object6*)MagicItem_GetAVEffect(value4);
                    if (result2 != 0 && result2->me0 != 0)
                    {
                        result3 = CombatUtilities_GetProjectileMaximumRange(result2->me0, 0.0f);
                        if ((result3 * result3) > apArg2->m0)
                        {
                            apArg2->m5 = 1;
                        }
                    }
                }
                value8 = value4;
            }
            value9 = value8;
        }
        L_99: ;
        cur = (apArg2->m5 == 0);
        cur2 = cur2 + 1;
        cur3 = (Object2*)((uint8_t*)cur3 + 0x8);
    } while (((unsigned int)(cur2)) < 4);
}
}   // namespace ns_Actor_ForEachMagicCaster_CheckForHostileCasterFunctor

// @f4 0x14105cea0
namespace ns_BSTScatterTableKernel_GetAt_CombatMagicCaster {
// Hash lookup: walks one bucket chain of 24-byte entries and hands back the
// value of the entry whose key matches.
// src: reasoned name (hash bucket lookup)

struct HashEntry {
    void* key;        // 0x00
    void* value;      // 0x08
    HashEntry* next;  // 0x10
};

struct HashTable {
    uint32_t unk00;       // 0x00
    uint32_t bucketCount; // 0x04
    uint32_t unk08;       // 0x08
    uint32_t unk0c;       // 0x0c
    HashEntry* end;       // 0x10
};

bool BSTScatterTableKernel_GetAt_CombatMagicCaster(HashTable* table, HashEntry* buckets, uint32_t hash, void** key, void** out)
{
    HashEntry* found = 0;
    if (buckets != 0) {
        HashEntry* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            void* wanted = *key;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok)
        *out = found->value;
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_CombatMagicCaster

// @f4 0x14105cf10
namespace ns_BSTScatterTableBase_KillTable_void_u_int64_CombatMagicEffectData_bool {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_void_u_int64_CombatMagicEffectData_bool(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_u_int64_CombatMagicEffectData_bool

// @f4 0x14105cfd0
namespace ns_CombatObjectT_Load_BGSLoadFormBuffer_NiPointer_CombatInventoryItemMagic {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

RefCounted* CombatObjectT_Load_BGSLoadFormBuffer(void* apThis);

void CombatObjectT_Load_BGSLoadFormBuffer_NiPointer_CombatInventoryItemMagic(void* apThis, RefCounted** apOut)
{
	RefCounted* pNew = CombatObjectT_Load_BGSLoadFormBuffer(apThis);
	RefCounted* pOld = *apOut;
	if (pOld != pNew)
	{
		if (pNew)
			_InterlockedIncrement(&pNew->iRefCount);
		*apOut = pNew;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->DeleteThis();
	}
}
}   // namespace ns_CombatObjectT_Load_BGSLoadFormBuffer_NiPointer_CombatInventoryItemMagic

// @f4 0x14105d010
namespace ns_BSTScatterTableKernel_SetAt_CombatMagicCaster {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_CombatMagicCaster(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_CombatMagicCaster(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_CombatMagicCaster(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_CombatMagicCaster(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_CombatMagicCaster

// @f4 0x14105d180
namespace ns_BSTScatterTableBase_SetAtImpl_CombatMagicCaster {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_CombatMagicCaster(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_CombatMagicCaster(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_CombatMagicCaster(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_CombatMagicCaster(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_CombatMagicCaster(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_CombatMagicCaster

// @f4 0x14105d210
namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterArmor_ctor {
struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char AutoRegisterCombatMagicCaster_CombatMagicCasterArmor_vftable;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterArmor_vftable_2;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterArmor_vftable_3;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterArmor_vftable_4;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterArmor_vftable_5;
extern void AutoRegisterCombatObject_CombatMagicCasterArmor_ctor(Object* object);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster(void* part);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_49(void* part);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_17(void* part);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_33(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* AutoRegisterCombatMagicCaster_CombatMagicCasterArmor_ctor(Object* object) {
    AutoRegisterCombatObject_CombatMagicCasterArmor_ctor(object);
    AutoRegisterCombatObject_ctor_CombatMagicCaster(&object->field_08);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_49(&object->field_10);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_17(&object->field_18);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_33(&object->field_20);
    object->vtable = &AutoRegisterCombatMagicCaster_CombatMagicCasterArmor_vftable;
    object->field_08 = &AutoRegisterCombatMagicCaster_CombatMagicCasterArmor_vftable_2;
    object->field_10 = &AutoRegisterCombatMagicCaster_CombatMagicCasterArmor_vftable_3;
    object->field_18 = &AutoRegisterCombatMagicCaster_CombatMagicCasterArmor_vftable_4;
    object->field_20 = &AutoRegisterCombatMagicCaster_CombatMagicCasterArmor_vftable_5;
    return object;
}
}   // namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterArmor_ctor

// @f4 0x14105d2b0
namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterBoundItem_ctor {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char AutoRegisterCombatMagicCaster_CombatMagicCasterBoundItem_vftable;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterBoundItem_vftable_2;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterBoundItem_vftable_3;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterBoundItem_vftable_4;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterBoundItem_vftable_5;
extern void AutoRegisterCombatObject_CombatMagicCasterBoundItem_ctor(Object* object);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_2(void* part);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_50(void* part);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_18(void* part);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_34(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* AutoRegisterCombatMagicCaster_CombatMagicCasterBoundItem_ctor(Object* object) {
    AutoRegisterCombatObject_CombatMagicCasterBoundItem_ctor(object);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_2(&object->field_08);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_50(&object->field_10);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_18(&object->field_18);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_34(&object->field_20);
    object->vtable = &AutoRegisterCombatMagicCaster_CombatMagicCasterBoundItem_vftable;
    object->field_08 = &AutoRegisterCombatMagicCaster_CombatMagicCasterBoundItem_vftable_2;
    object->field_10 = &AutoRegisterCombatMagicCaster_CombatMagicCasterBoundItem_vftable_3;
    object->field_18 = &AutoRegisterCombatMagicCaster_CombatMagicCasterBoundItem_vftable_4;
    object->field_20 = &AutoRegisterCombatMagicCaster_CombatMagicCasterBoundItem_vftable_5;
    return object;
}
}   // namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterBoundItem_ctor

// @f4 0x14105d350
namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterChameleon_ctor {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char AutoRegisterCombatMagicCaster_CombatMagicCasterChameleon_vftable;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterChameleon_vftable_2;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterChameleon_vftable_3;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterChameleon_vftable_4;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterChameleon_vftable_5;
extern void AutoRegisterCombatObject_CombatMagicCasterChameleon_ctor(Object* object);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_3(void* part);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_51(void* part);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_19(void* part);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_35(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* AutoRegisterCombatMagicCaster_CombatMagicCasterChameleon_ctor(Object* object) {
    AutoRegisterCombatObject_CombatMagicCasterChameleon_ctor(object);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_3(&object->field_08);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_51(&object->field_10);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_19(&object->field_18);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_35(&object->field_20);
    object->vtable = &AutoRegisterCombatMagicCaster_CombatMagicCasterChameleon_vftable;
    object->field_08 = &AutoRegisterCombatMagicCaster_CombatMagicCasterChameleon_vftable_2;
    object->field_10 = &AutoRegisterCombatMagicCaster_CombatMagicCasterChameleon_vftable_3;
    object->field_18 = &AutoRegisterCombatMagicCaster_CombatMagicCasterChameleon_vftable_4;
    object->field_20 = &AutoRegisterCombatMagicCaster_CombatMagicCasterChameleon_vftable_5;
    return object;
}
}   // namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterChameleon_ctor

// @f4 0x14105d3f0
namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterCloak_ctor {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char AutoRegisterCombatMagicCaster_CombatMagicCasterCloak_vftable;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterCloak_vftable_2;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterCloak_vftable_3;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterCloak_vftable_4;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterCloak_vftable_5;
extern void AutoRegisterCombatObject_CombatMagicCasterCloak_ctor(Object* object);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_4(void* part);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_52(void* part);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_20(void* part);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_36(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* AutoRegisterCombatMagicCaster_CombatMagicCasterCloak_ctor(Object* object) {
    AutoRegisterCombatObject_CombatMagicCasterCloak_ctor(object);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_4(&object->field_08);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_52(&object->field_10);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_20(&object->field_18);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_36(&object->field_20);
    object->vtable = &AutoRegisterCombatMagicCaster_CombatMagicCasterCloak_vftable;
    object->field_08 = &AutoRegisterCombatMagicCaster_CombatMagicCasterCloak_vftable_2;
    object->field_10 = &AutoRegisterCombatMagicCaster_CombatMagicCasterCloak_vftable_3;
    object->field_18 = &AutoRegisterCombatMagicCaster_CombatMagicCasterCloak_vftable_4;
    object->field_20 = &AutoRegisterCombatMagicCaster_CombatMagicCasterCloak_vftable_5;
    return object;
}
}   // namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterCloak_ctor

// @f4 0x14105d490
namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterDisarm_ctor {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char AutoRegisterCombatMagicCaster_CombatMagicCasterDisarm_vftable;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterDisarm_vftable_2;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterDisarm_vftable_3;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterDisarm_vftable_4;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterDisarm_vftable_5;
extern void AutoRegisterCombatObject_CombatMagicCasterDisarm_ctor(Object* object);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_5(void* part);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_53(void* part);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_21(void* part);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_37(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* AutoRegisterCombatMagicCaster_CombatMagicCasterDisarm_ctor(Object* object) {
    AutoRegisterCombatObject_CombatMagicCasterDisarm_ctor(object);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_5(&object->field_08);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_53(&object->field_10);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_21(&object->field_18);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_37(&object->field_20);
    object->vtable = &AutoRegisterCombatMagicCaster_CombatMagicCasterDisarm_vftable;
    object->field_08 = &AutoRegisterCombatMagicCaster_CombatMagicCasterDisarm_vftable_2;
    object->field_10 = &AutoRegisterCombatMagicCaster_CombatMagicCasterDisarm_vftable_3;
    object->field_18 = &AutoRegisterCombatMagicCaster_CombatMagicCasterDisarm_vftable_4;
    object->field_20 = &AutoRegisterCombatMagicCaster_CombatMagicCasterDisarm_vftable_5;
    return object;
}
}   // namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterDisarm_ctor

// @f4 0x14105d530
namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterInvisibility_ctor {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char AutoRegisterCombatMagicCaster_CombatMagicCasterInvisibility_vftable;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterInvisibility_vftable_2;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterInvisibility_vftable_3;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterInvisibility_vftable_4;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterInvisibility_vftable_5;
extern void AutoRegisterCombatObject_CombatMagicCasterInvisibility_ctor(Object* object);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_6(void* part);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_54(void* part);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_22(void* part);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_38(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* AutoRegisterCombatMagicCaster_CombatMagicCasterInvisibility_ctor(Object* object) {
    AutoRegisterCombatObject_CombatMagicCasterInvisibility_ctor(object);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_6(&object->field_08);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_54(&object->field_10);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_22(&object->field_18);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_38(&object->field_20);
    object->vtable = &AutoRegisterCombatMagicCaster_CombatMagicCasterInvisibility_vftable;
    object->field_08 = &AutoRegisterCombatMagicCaster_CombatMagicCasterInvisibility_vftable_2;
    object->field_10 = &AutoRegisterCombatMagicCaster_CombatMagicCasterInvisibility_vftable_3;
    object->field_18 = &AutoRegisterCombatMagicCaster_CombatMagicCasterInvisibility_vftable_4;
    object->field_20 = &AutoRegisterCombatMagicCaster_CombatMagicCasterInvisibility_vftable_5;
    return object;
}
}   // namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterInvisibility_ctor

// @f4 0x14105d5d0
namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterLight_ctor {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char AutoRegisterCombatMagicCaster_CombatMagicCasterLight_vftable;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterLight_vftable_2;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterLight_vftable_3;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterLight_vftable_4;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterLight_vftable_5;
extern void AutoRegisterCombatObject_CombatMagicCasterLight_ctor(Object* object);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_7(void* part);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_55(void* part);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_23(void* part);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_39(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* AutoRegisterCombatMagicCaster_CombatMagicCasterLight_ctor(Object* object) {
    AutoRegisterCombatObject_CombatMagicCasterLight_ctor(object);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_7(&object->field_08);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_55(&object->field_10);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_23(&object->field_18);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_39(&object->field_20);
    object->vtable = &AutoRegisterCombatMagicCaster_CombatMagicCasterLight_vftable;
    object->field_08 = &AutoRegisterCombatMagicCaster_CombatMagicCasterLight_vftable_2;
    object->field_10 = &AutoRegisterCombatMagicCaster_CombatMagicCasterLight_vftable_3;
    object->field_18 = &AutoRegisterCombatMagicCaster_CombatMagicCasterLight_vftable_4;
    object->field_20 = &AutoRegisterCombatMagicCaster_CombatMagicCasterLight_vftable_5;
    return object;
}
}   // namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterLight_ctor

// @f4 0x14105d670
namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterOffensive_ctor {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char AutoRegisterCombatMagicCaster_CombatMagicCasterOffensive_vftable;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterOffensive_vftable_2;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterOffensive_vftable_3;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterOffensive_vftable_4;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterOffensive_vftable_5;
extern void AutoRegisterCombatObject_CombatMagicCasterOffensive_ctor(Object* object);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_8(void* part);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_56(void* part);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_24(void* part);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_40(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* AutoRegisterCombatMagicCaster_CombatMagicCasterOffensive_ctor(Object* object) {
    AutoRegisterCombatObject_CombatMagicCasterOffensive_ctor(object);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_8(&object->field_08);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_56(&object->field_10);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_24(&object->field_18);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_40(&object->field_20);
    object->vtable = &AutoRegisterCombatMagicCaster_CombatMagicCasterOffensive_vftable;
    object->field_08 = &AutoRegisterCombatMagicCaster_CombatMagicCasterOffensive_vftable_2;
    object->field_10 = &AutoRegisterCombatMagicCaster_CombatMagicCasterOffensive_vftable_3;
    object->field_18 = &AutoRegisterCombatMagicCaster_CombatMagicCasterOffensive_vftable_4;
    object->field_20 = &AutoRegisterCombatMagicCaster_CombatMagicCasterOffensive_vftable_5;
    return object;
}
}   // namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterOffensive_ctor

// @f4 0x14105d710
namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterParalyze_ctor {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char AutoRegisterCombatMagicCaster_CombatMagicCasterParalyze_vftable;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterParalyze_vftable_2;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterParalyze_vftable_3;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterParalyze_vftable_4;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterParalyze_vftable_5;
extern void AutoRegisterCombatObject_CombatMagicCasterParalyze_ctor(Object* object);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_9(void* part);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_57(void* part);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_25(void* part);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_41(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* AutoRegisterCombatMagicCaster_CombatMagicCasterParalyze_ctor(Object* object) {
    AutoRegisterCombatObject_CombatMagicCasterParalyze_ctor(object);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_9(&object->field_08);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_57(&object->field_10);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_25(&object->field_18);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_41(&object->field_20);
    object->vtable = &AutoRegisterCombatMagicCaster_CombatMagicCasterParalyze_vftable;
    object->field_08 = &AutoRegisterCombatMagicCaster_CombatMagicCasterParalyze_vftable_2;
    object->field_10 = &AutoRegisterCombatMagicCaster_CombatMagicCasterParalyze_vftable_3;
    object->field_18 = &AutoRegisterCombatMagicCaster_CombatMagicCasterParalyze_vftable_4;
    object->field_20 = &AutoRegisterCombatMagicCaster_CombatMagicCasterParalyze_vftable_5;
    return object;
}
}   // namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterParalyze_ctor

// @f4 0x14105d7b0
namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterReanimate_ctor {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char AutoRegisterCombatMagicCaster_CombatMagicCasterReanimate_vftable;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterReanimate_vftable_2;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterReanimate_vftable_3;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterReanimate_vftable_4;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterReanimate_vftable_5;
extern void AutoRegisterCombatObject_CombatMagicCasterReanimate_ctor(Object* object);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_10(void* part);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_58(void* part);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_26(void* part);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_42(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* AutoRegisterCombatMagicCaster_CombatMagicCasterReanimate_ctor(Object* object) {
    AutoRegisterCombatObject_CombatMagicCasterReanimate_ctor(object);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_10(&object->field_08);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_58(&object->field_10);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_26(&object->field_18);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_42(&object->field_20);
    object->vtable = &AutoRegisterCombatMagicCaster_CombatMagicCasterReanimate_vftable;
    object->field_08 = &AutoRegisterCombatMagicCaster_CombatMagicCasterReanimate_vftable_2;
    object->field_10 = &AutoRegisterCombatMagicCaster_CombatMagicCasterReanimate_vftable_3;
    object->field_18 = &AutoRegisterCombatMagicCaster_CombatMagicCasterReanimate_vftable_4;
    object->field_20 = &AutoRegisterCombatMagicCaster_CombatMagicCasterReanimate_vftable_5;
    return object;
}
}   // namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterReanimate_ctor

// @f4 0x14105d850
namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterRestore_ctor {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char AutoRegisterCombatMagicCaster_CombatMagicCasterRestore_vftable;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterRestore_vftable_2;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterRestore_vftable_3;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterRestore_vftable_4;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterRestore_vftable_5;
extern void AutoRegisterCombatObject_CombatMagicCasterRestore_ctor(Object* object);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_11(void* part);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_59(void* part);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_27(void* part);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_43(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* AutoRegisterCombatMagicCaster_CombatMagicCasterRestore_ctor(Object* object) {
    AutoRegisterCombatObject_CombatMagicCasterRestore_ctor(object);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_11(&object->field_08);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_59(&object->field_10);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_27(&object->field_18);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_43(&object->field_20);
    object->vtable = &AutoRegisterCombatMagicCaster_CombatMagicCasterRestore_vftable;
    object->field_08 = &AutoRegisterCombatMagicCaster_CombatMagicCasterRestore_vftable_2;
    object->field_10 = &AutoRegisterCombatMagicCaster_CombatMagicCasterRestore_vftable_3;
    object->field_18 = &AutoRegisterCombatMagicCaster_CombatMagicCasterRestore_vftable_4;
    object->field_20 = &AutoRegisterCombatMagicCaster_CombatMagicCasterRestore_vftable_5;
    return object;
}
}   // namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterRestore_ctor

// @f4 0x14105d8f0
namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterScript_ctor {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char AutoRegisterCombatMagicCaster_CombatMagicCasterScript_vftable;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterScript_vftable_2;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterScript_vftable_3;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterScript_vftable_4;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterScript_vftable_5;
extern void AutoRegisterCombatObject_CombatMagicCasterScript_ctor(Object* object);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_12(void* part);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_60(void* part);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_28(void* part);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_44(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* AutoRegisterCombatMagicCaster_CombatMagicCasterScript_ctor(Object* object) {
    AutoRegisterCombatObject_CombatMagicCasterScript_ctor(object);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_12(&object->field_08);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_60(&object->field_10);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_28(&object->field_18);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_44(&object->field_20);
    object->vtable = &AutoRegisterCombatMagicCaster_CombatMagicCasterScript_vftable;
    object->field_08 = &AutoRegisterCombatMagicCaster_CombatMagicCasterScript_vftable_2;
    object->field_10 = &AutoRegisterCombatMagicCaster_CombatMagicCasterScript_vftable_3;
    object->field_18 = &AutoRegisterCombatMagicCaster_CombatMagicCasterScript_vftable_4;
    object->field_20 = &AutoRegisterCombatMagicCaster_CombatMagicCasterScript_vftable_5;
    return object;
}
}   // namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterScript_ctor

// @f4 0x14105d990
namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterStagger_ctor {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char AutoRegisterCombatMagicCaster_CombatMagicCasterStagger_vftable;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterStagger_vftable_2;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterStagger_vftable_3;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterStagger_vftable_4;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterStagger_vftable_5;
extern void AutoRegisterCombatObject_CombatMagicCasterStagger_ctor(Object* object);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_13(void* part);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_61(void* part);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_29(void* part);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_45(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* AutoRegisterCombatMagicCaster_CombatMagicCasterStagger_ctor(Object* object) {
    AutoRegisterCombatObject_CombatMagicCasterStagger_ctor(object);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_13(&object->field_08);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_61(&object->field_10);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_29(&object->field_18);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_45(&object->field_20);
    object->vtable = &AutoRegisterCombatMagicCaster_CombatMagicCasterStagger_vftable;
    object->field_08 = &AutoRegisterCombatMagicCaster_CombatMagicCasterStagger_vftable_2;
    object->field_10 = &AutoRegisterCombatMagicCaster_CombatMagicCasterStagger_vftable_3;
    object->field_18 = &AutoRegisterCombatMagicCaster_CombatMagicCasterStagger_vftable_4;
    object->field_20 = &AutoRegisterCombatMagicCaster_CombatMagicCasterStagger_vftable_5;
    return object;
}
}   // namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterStagger_ctor

// @f4 0x14105da30
namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterSummon_ctor {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char AutoRegisterCombatMagicCaster_CombatMagicCasterSummon_vftable;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterSummon_vftable_2;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterSummon_vftable_3;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterSummon_vftable_4;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterSummon_vftable_5;
extern void AutoRegisterCombatObject_CombatMagicCasterSummon_ctor(Object* object);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_14(void* part);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_62(void* part);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_30(void* part);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_46(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* AutoRegisterCombatMagicCaster_CombatMagicCasterSummon_ctor(Object* object) {
    AutoRegisterCombatObject_CombatMagicCasterSummon_ctor(object);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_14(&object->field_08);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_62(&object->field_10);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_30(&object->field_18);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_46(&object->field_20);
    object->vtable = &AutoRegisterCombatMagicCaster_CombatMagicCasterSummon_vftable;
    object->field_08 = &AutoRegisterCombatMagicCaster_CombatMagicCasterSummon_vftable_2;
    object->field_10 = &AutoRegisterCombatMagicCaster_CombatMagicCasterSummon_vftable_3;
    object->field_18 = &AutoRegisterCombatMagicCaster_CombatMagicCasterSummon_vftable_4;
    object->field_20 = &AutoRegisterCombatMagicCaster_CombatMagicCasterSummon_vftable_5;
    return object;
}
}   // namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterSummon_ctor

// @f4 0x14105dad0
namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterTargetEffect_ctor {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char AutoRegisterCombatMagicCaster_CombatMagicCasterTargetEffect_vftable;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterTargetEffect_vftable_2;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterTargetEffect_vftable_3;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterTargetEffect_vftable_4;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterTargetEffect_vftable_5;
extern void AutoRegisterCombatObject_CombatMagicCasterTargetEffect_ctor(Object* object);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_15(void* part);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_63(void* part);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_31(void* part);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_47(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* AutoRegisterCombatMagicCaster_CombatMagicCasterTargetEffect_ctor(Object* object) {
    AutoRegisterCombatObject_CombatMagicCasterTargetEffect_ctor(object);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_15(&object->field_08);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_63(&object->field_10);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_31(&object->field_18);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_47(&object->field_20);
    object->vtable = &AutoRegisterCombatMagicCaster_CombatMagicCasterTargetEffect_vftable;
    object->field_08 = &AutoRegisterCombatMagicCaster_CombatMagicCasterTargetEffect_vftable_2;
    object->field_10 = &AutoRegisterCombatMagicCaster_CombatMagicCasterTargetEffect_vftable_3;
    object->field_18 = &AutoRegisterCombatMagicCaster_CombatMagicCasterTargetEffect_vftable_4;
    object->field_20 = &AutoRegisterCombatMagicCaster_CombatMagicCasterTargetEffect_vftable_5;
    return object;
}
}   // namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterTargetEffect_ctor

// @f4 0x14105db70
namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterWard_ctor {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char AutoRegisterCombatMagicCaster_CombatMagicCasterWard_vftable;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterWard_vftable_2;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterWard_vftable_3;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterWard_vftable_4;
extern char AutoRegisterCombatMagicCaster_CombatMagicCasterWard_vftable_5;
extern void AutoRegisterCombatObject_CombatMagicCasterWard_ctor(Object* object);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_16(void* part);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_64(void* part);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_32(void* part);
extern void AutoRegisterCombatObject_ctor_CombatMagicCaster_48(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* AutoRegisterCombatMagicCaster_CombatMagicCasterWard_ctor(Object* object) {
    AutoRegisterCombatObject_CombatMagicCasterWard_ctor(object);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_16(&object->field_08);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_64(&object->field_10);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_32(&object->field_18);
    AutoRegisterCombatObject_ctor_CombatMagicCaster_48(&object->field_20);
    object->vtable = &AutoRegisterCombatMagicCaster_CombatMagicCasterWard_vftable;
    object->field_08 = &AutoRegisterCombatMagicCaster_CombatMagicCasterWard_vftable_2;
    object->field_10 = &AutoRegisterCombatMagicCaster_CombatMagicCasterWard_vftable_3;
    object->field_18 = &AutoRegisterCombatMagicCaster_CombatMagicCasterWard_vftable_4;
    object->field_20 = &AutoRegisterCombatMagicCaster_CombatMagicCasterWard_vftable_5;
    return object;
}
}   // namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterWard_ctor

// @f4 0x14105dc10
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster {
extern char AutoRegisterFactory_vftable_357;
extern char AutoRegisterCombatObject_vftable_56;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatMagicCaster(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_357;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_56;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster

// @f4 0x14105dcd0
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_2 {
extern char AutoRegisterFactory_vftable_352;
extern char AutoRegisterCombatObject_vftable_52;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_2();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatMagicCaster_2(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_2();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_352;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_52;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_2

// @f4 0x14105dd90
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_3 {
extern char AutoRegisterFactory_vftable_347;
extern char AutoRegisterCombatObject_vftable_48;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_3();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatMagicCaster_3(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_3();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_347;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_48;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_3

// @f4 0x14105de50
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_4 {
extern char AutoRegisterFactory_vftable_332;
extern char AutoRegisterCombatObject_vftable_36;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_4();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatMagicCaster_4(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_4();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_332;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_36;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_4

// @f4 0x14105df10
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_5 {
extern char AutoRegisterFactory_vftable_327;
extern char AutoRegisterCombatObject_vftable_32;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_5();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatMagicCaster_5(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_5();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_327;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_32;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_5

// @f4 0x14105dfd0
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_6 {
struct CombatFactoryEntry;
struct CombatFactoryInsertContext {};
struct CombatFactoryTable
{
    CombatFactoryEntry* GetEntries() const
    {
        const size_t entriesOffset = 0x3018;
        const uint8_t* fields = reinterpret_cast<const uint8_t*>(this);
        return *reinterpret_cast<CombatFactoryEntry* const*>(fields + entriesOffset);
    }
};

struct CombatFactoryManager
{
    void* vtable;
    CombatFactoryTable factories;
};

struct InvisibilityFactory
{
    const void* vtable;

    InvisibilityFactory* AutoRegisterCombatObject_ctor_CombatMagicCaster_6();
};

extern const void* const AutoRegisterFactory_vftable_342[];
extern const void* const AutoRegisterCombatObject_vftable_44[];

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_6();
CombatFactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(CombatFactoryTable* table, CombatFactoryEntry* entries, uint32_t hash,
                   const uint32_t* key, InvisibilityFactory* const* factory, CombatFactoryInsertContext* context);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(CombatFactoryTable* table);

inline uint32_t HashFactoryKey(uint32_t key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    return hash;
}

InvisibilityFactory* InvisibilityFactory::AutoRegisterCombatObject_ctor_CombatMagicCaster_6()
{
    const uint32_t factoryKey = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_6();
    const uint32_t key = factoryKey;
    InvisibilityFactory* factory = this;
    vtable = AutoRegisterFactory_vftable_342;
    CombatFactoryTable* table = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->factories;
    const uint32_t hash = HashFactoryKey(factoryKey);
    CombatFactoryInsertContext context;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(table, table->GetEntries(), hash, &key, &factory, &context))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(table);
    }
    vtable = AutoRegisterCombatObject_vftable_44;
    return this;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_6

// @f4 0x14105e090
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_7 {
extern char AutoRegisterFactory_vftable_337;
extern char AutoRegisterCombatObject_vftable_40;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_7();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatMagicCaster_7(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_7();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_337;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_40;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_7

// @f4 0x14105e150
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_8 {
extern char AutoRegisterFactory_vftable_304;
extern char AutoRegisterCombatObject_vftable_14;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_8();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatMagicCaster_8(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_8();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_304;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_14;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_8

// @f4 0x14105e210
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_9 {
extern char AutoRegisterFactory_vftable_371;
extern char AutoRegisterCombatObject_vftable_67;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_9();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatMagicCaster_9(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_9();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_371;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_67;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_9

// @f4 0x14105e2d0
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_10 {
extern char AutoRegisterFactory_vftable_367;
extern char AutoRegisterCombatObject_vftable_64;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_10();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatMagicCaster_10(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_10();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_367;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_64;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_10

// @f4 0x14105e390
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_11 {
extern char AutoRegisterFactory_vftable_314;
extern char AutoRegisterCombatObject_vftable_22;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_11();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatMagicCaster_11(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_11();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_314;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_22;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_11

// @f4 0x14105e450
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_12 {
extern char AutoRegisterFactory_vftable_376;
extern char AutoRegisterCombatObject_vftable_71;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_12();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatMagicCaster_12(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_12();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_376;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_71;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_12

// @f4 0x14105e510
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_13 {
extern char AutoRegisterFactory_vftable_323;
extern char AutoRegisterCombatObject_vftable_29;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_13();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatMagicCaster_13(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_13();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_323;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_29;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_13

// @f4 0x14105e5d0
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_14 {
extern char AutoRegisterFactory_vftable_318;
extern char AutoRegisterCombatObject_vftable_25;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_14();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatMagicCaster_14(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_14();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_318;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_25;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_14

// @f4 0x14105e690
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_15 {
extern char AutoRegisterFactory_vftable_362;
extern char AutoRegisterCombatObject_vftable_60;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_15();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatMagicCaster_15(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_15();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_362;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_60;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_15

// @f4 0x14105e750
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_16 {
extern char AutoRegisterFactory_vftable_309;
extern char AutoRegisterCombatObject_vftable_18;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_16();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatMagicCaster_16(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_16();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_309;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_18;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_16

// @f4 0x14105e810
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_17 {
extern char AutoRegisterFactory_vftable_359;
extern char AutoRegisterCombatObject_vftable_58;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_17();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatMagicCaster_17(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_17();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_359;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_58;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_17

// @f4 0x14105e8d0
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_18 {
extern char AutoRegisterFactory_vftable_354;
extern char AutoRegisterCombatObject_vftable_54;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_18();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatMagicCaster_18(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_18();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_354;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_54;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_18

// @f4 0x14105e990
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_19 {
extern char AutoRegisterFactory_vftable_349;
extern char AutoRegisterCombatObject_vftable_50;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_19();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatMagicCaster_19(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_19();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_349;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_50;
    return object;
}


}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_19

// @f4 0x14105ea50
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_20 {
extern char AutoRegisterFactory_vftable_334;
extern char AutoRegisterCombatObject_vftable_38;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_20();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatMagicCaster_20(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_20();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_334;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_38;
    return object;
}


}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_20

// @f4 0x14105eb10
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_21 {
extern char AutoRegisterFactory_vftable_329;
extern char AutoRegisterCombatObject_vftable_34;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_21();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatMagicCaster_21(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_21();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_329;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_34;
    return object;
}


}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_21

// @f4 0x14105ebd0
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_22 {
extern char AutoRegisterFactory_vftable_344;
extern char AutoRegisterCombatObject_vftable_46;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_22();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatMagicCaster_22(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_22();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_344;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_46;
    return object;
}


}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_22

// @f4 0x14105ec90
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_23 {
extern char AutoRegisterFactory_vftable_339;
extern char AutoRegisterCombatObject_vftable_42;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_23();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatMagicCaster_23(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_23();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_339;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_42;
    return object;
}


}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_23

// @f4 0x14105ed50
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_24 {
extern char AutoRegisterFactory_vftable_306;
extern char AutoRegisterCombatObject_vftable_16;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_24();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatMagicCaster_24(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_24();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_306;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_16;
    return object;
}


}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_24

// @f4 0x14105ee10
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_25 {
extern char AutoRegisterFactory_vftable_373;
extern char AutoRegisterCombatObject_vftable_69;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_25();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatMagicCaster_25(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_25();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_373;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_69;
    return object;
}


}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_25

// @f4 0x14105eed0
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_26 {
extern char AutoRegisterFactory_vftable_368;
extern char AutoRegisterCombatObject_vftable_65;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_26();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatMagicCaster_26(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_26();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_368;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_65;
    return object;
}


}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_26

// @f4 0x14105ef90
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_27 {
extern char AutoRegisterFactory_vftable_316;
extern char AutoRegisterCombatObject_vftable_24;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_27();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatMagicCaster_27(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_27();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_316;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_24;
    return object;
}


}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_27

// @f4 0x14105f050
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_28 {
extern char AutoRegisterFactory_vftable_378;
extern char AutoRegisterCombatObject_vftable_73;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_28();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatMagicCaster_28(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_28();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_378;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_73;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_28

// @f4 0x14105f110
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_29 {
extern char AutoRegisterFactory_vftable_325;
extern char AutoRegisterCombatObject_vftable_31;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_29();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatMagicCaster_29(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_29();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_325;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_31;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_29

// @f4 0x14105f1d0
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_30 {
extern char AutoRegisterFactory_vftable_320;
extern char AutoRegisterCombatObject_vftable_27;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_30();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatMagicCaster_30(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_30();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_320;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_27;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_30

// @f4 0x14105f290
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_31 {
extern char AutoRegisterFactory_vftable_364;
extern char AutoRegisterCombatObject_vftable_62;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_31();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatMagicCaster_31(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_31();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_364;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_62;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_31

// @f4 0x14105f350
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_32 {
extern char AutoRegisterFactory_vftable_311;
extern char AutoRegisterCombatObject_vftable_20;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_32();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatMagicCaster_32(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_32();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_311;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_20;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_32

// @f4 0x14105f410
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_33 {
extern char AutoRegisterFactory_vftable_360;
extern char AutoRegisterCombatObject_vftable_59;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_33();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatMagicCaster_33(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_33();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_360;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_59;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_33

// @f4 0x14105f4d0
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_34 {
extern char AutoRegisterFactory_vftable_355;
extern char AutoRegisterCombatObject_vftable_55;

struct CombatObjectRegistration {
    void* vtable;
};

struct CombatFactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct CombatFactoryRegistry {
    void* field_0000;
    CombatFactoryManager manager;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_34();
CombatFactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(CombatFactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(CombatFactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   CombatObjectRegistration** owner, bool* inserted);

// Registers the object with the combat factory manager, retrying until the registration is accepted.
CombatObjectRegistration* AutoRegisterCombatObject_ctor_CombatMagicCaster_34(CombatObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    CombatObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_34();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_355;
    CombatFactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_55;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_34

// @f4 0x14105f590
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_35 {
extern char AutoRegisterFactory_vftable_350;
extern char AutoRegisterCombatObject_vftable_51;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_35();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatMagicCaster_35(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_35();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_350;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_51;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_35

// @f4 0x14105f650
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_36 {
extern char AutoRegisterFactory_vftable_335;
extern char AutoRegisterCombatObject_vftable_39;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_36();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatMagicCaster_36(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_36();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_335;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_39;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_36

// @f4 0x14105f710
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_37 {
extern char AutoRegisterFactory_vftable_330;
extern char AutoRegisterCombatObject_vftable_35;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_37();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatMagicCaster_37(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_37();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_330;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_35;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_37

// @f4 0x14105f7d0
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_38 {
extern char AutoRegisterFactory_vftable_345;
extern char AutoRegisterCombatObject_vftable_47;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_38();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatMagicCaster_38(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_38();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_345;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_47;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_38

// @f4 0x14105f890
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_39 {
extern char AutoRegisterFactory_vftable_340;
extern char AutoRegisterCombatObject_vftable_43;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_39();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatMagicCaster_39(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_39();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_340;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_43;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_39

// @f4 0x14105f950
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_40 {
extern char AutoRegisterFactory_vftable_307;
extern char AutoRegisterCombatObject_vftable_17;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_40();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatMagicCaster_40(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_40();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_307;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_17;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_40

// @f4 0x14105fa10
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_41 {
extern char AutoRegisterFactory_vftable_374;
extern char AutoRegisterCombatObject_vftable_70;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_41();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatMagicCaster_41(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_41();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_374;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_70;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_41

// @f4 0x14105fad0
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_42 {
extern char AutoRegisterFactory_vftable_369;
extern char AutoRegisterCombatObject_vftable_66;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_42();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatMagicCaster_42(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_42();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_369;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_66;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_42

// @f4 0x14105fb90
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_43 {
class CombatInventoryItemScroll;
class CombatMagicCasterRestore;
class CombatObjectBase;
template<class Item, class Caster> class CombatInventoryItemMagicT;
template<class Product, class Base> struct BSTDerivedCreator;

struct FactoryEntry
{
    uint32_t type;
    void* factory;
    FactoryEntry* next;
};
struct FactoryTable
{
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    FactoryEntry* chainEnd;
    FactoryEntry inlineEntries[512];
    FactoryEntry* entries;
};
struct FactoryRegistry
{
    uint64_t lock;
    FactoryTable table;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_43();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t type, uint32_t seed);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryTable* table, FactoryEntry* entries, uint32_t hash,
    const uint32_t* type, void* const* factory, bool* replaced);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryTable* table);

template<class Key, class Product, unsigned InlineCapacity>
class BSTCreateFactoryManager;

template<class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual void Create();

    __forceinline AutoRegisterFactory(const uint32_t& key, void* const& factory, bool& replaced)
    {
        const uint32_t type = key;
        FactoryTable& table = BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->table;
        uint32_t computedHash;
        BSCRC32_GenerateCRC_u_int_u_int_u_int(&computedHash, type, 0);
        const uint32_t hash = computedHash;

        while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(&table, table.entries, hash, &key, &factory, &replaced))
            BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(&table);
    }
};

template<class Product>
class AutoRegisterCombatObject :
    public AutoRegisterFactory<BSTDerivedCreator<Product, CombatObjectBase>,
        BSTCreateFactoryManager<unsigned, CombatObjectBase, 512> >
{
public:
    __forceinline AutoRegisterCombatObject(const uint32_t& key, void* const& factory, bool& replaced) :
        AutoRegisterFactory<BSTDerivedCreator<Product, CombatObjectBase>,
            BSTCreateFactoryManager<unsigned, CombatObjectBase, 512> >(key, factory, replaced) {}
    virtual void Create();
    AutoRegisterCombatObject* AutoRegisterCombatObject_ctor_CombatMagicCaster_43();
};

template<>
AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore> >*
AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore> >::AutoRegisterCombatObject_ctor_CombatMagicCaster_43()
{
    uint32_t type = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_43();
    void* factory = this;
    bool replaced;
    this->AutoRegisterCombatObject::AutoRegisterCombatObject(type, factory, replaced);
    return this;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_43

// @f4 0x14105fc50
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_44 {
extern char AutoRegisterFactory_vftable_379;
extern char AutoRegisterCombatObject_vftable_74;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_44();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatMagicCaster_44(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_44();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_379;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_74;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_44

// @f4 0x14105fd10
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_45 {
class CombatInventoryItemScroll;
class CombatMagicCasterStagger;
class CombatObjectBase;
template<class Item, class Caster> class CombatInventoryItemMagicT;
template<class Product, class Base> struct BSTDerivedCreator;

struct FactoryEntry
{
    uint32_t type;
    void* factory;
    FactoryEntry* next;
};
struct FactoryTable
{
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    FactoryEntry* chainEnd;
    FactoryEntry inlineEntries[512];
    FactoryEntry* entries;
};
struct FactoryRegistry
{
    uint64_t lock;
    FactoryTable table;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_45();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t type, uint32_t seed);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryTable* table, FactoryEntry* entries, uint32_t hash,
    const uint32_t* type, void* const* factory, bool* replaced);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryTable* table);

template<class Key, class Product, unsigned InlineCapacity>
class BSTCreateFactoryManager;

template<class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual void Create();

    __forceinline AutoRegisterFactory(const uint32_t& key, void* const& factory, bool& replaced)
    {
        const uint32_t type = key;
        FactoryTable& table = BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->table;
        uint32_t computedHash;
        BSCRC32_GenerateCRC_u_int_u_int_u_int(&computedHash, type, 0);
        const uint32_t hash = computedHash;

        while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(&table, table.entries, hash, &key, &factory, &replaced))
            BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(&table);
    }
};

template<class Product>
class AutoRegisterCombatObject :
    public AutoRegisterFactory<BSTDerivedCreator<Product, CombatObjectBase>,
        BSTCreateFactoryManager<unsigned, CombatObjectBase, 512> >
{
public:
    __forceinline AutoRegisterCombatObject(const uint32_t& key, void* const& factory, bool& replaced) :
        AutoRegisterFactory<BSTDerivedCreator<Product, CombatObjectBase>,
            BSTCreateFactoryManager<unsigned, CombatObjectBase, 512> >(key, factory, replaced) {}
    virtual void Create();
    AutoRegisterCombatObject* AutoRegisterCombatObject_ctor_CombatMagicCaster_45();
};

template<>
AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger> >*
AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger> >::AutoRegisterCombatObject_ctor_CombatMagicCaster_45()
{
    uint32_t type = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_45();
    void* factory = this;
    bool replaced;
    this->AutoRegisterCombatObject::AutoRegisterCombatObject(type, factory, replaced);
    return this;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_45

// @f4 0x14105fdd0
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_46 {
extern char AutoRegisterFactory_vftable_321;
extern char AutoRegisterCombatObject_vftable_28;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_46();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatMagicCaster_46(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_46();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_321;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_28;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_46

// @f4 0x14105fe90
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_47 {
extern char AutoRegisterFactory_vftable_365;
extern char AutoRegisterCombatObject_vftable_63;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_47();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatMagicCaster_47(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_47();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_365;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_63;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_47

// @f4 0x14105ff50
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_48 {
extern char AutoRegisterFactory_vftable_312;
extern char AutoRegisterCombatObject_vftable_21;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_48();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatMagicCaster_48(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_48();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_312;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_21;
    return object;
}


}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_48

// @f4 0x141060010
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_49 {
extern char AutoRegisterFactory_vftable_358;
extern char AutoRegisterCombatObject_vftable_57;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_49();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatMagicCaster_49(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_49();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_358;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_57;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_49

// @f4 0x1410600d0
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_50 {
extern char AutoRegisterFactory_vftable_353;
extern char AutoRegisterCombatObject_vftable_53;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_50();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatMagicCaster_50(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_50();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_353;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_53;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_50

// @f4 0x141060190
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_51 {
struct FactoryMapEntry {
    uint32_t key;
    uint32_t unk04;
    const void* value;
    FactoryMapEntry* next;
};

struct FactoryInsertHint {};

// BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>::creators (a scatter table keyed by type id).
struct FactoryMap {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    FactoryMapEntry* sentinel;
    FactoryMapEntry storage[512];
    FactoryMapEntry* entries;

    bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryMapEntry* table, uint32_t hash, const uint32_t& key, const void* const& value,
                       FactoryInsertHint& hint);
    void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2();
};

struct CombatObjectFactoryManager {
    void* vtable;
    FactoryMap creators;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_51();
CombatObjectFactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t& crc, uint32_t value, uint32_t seed);

// AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterChameleon>, CombatObjectBase>, ...>
extern const void* AutoRegisterFactory_vftable_348[];
// AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterChameleon>>
extern const void* AutoRegisterCombatObject_vftable_49[];

// Registers the chameleon staff caster creator under its type id with the combat object factory manager.
const void** AutoRegisterCombatObject_CombatInventoryItemStaffCasterChameleon(const void** self)  // src: RTTI
{
    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_51();
    uint32_t key = id;
    const void* value = self;
    *self = AutoRegisterFactory_vftable_348;
    FactoryMap& map = BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators;
    uint32_t crc;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(crc, id, 0);
    uint32_t hash = crc;
    FactoryInsertHint hint;
    while (!map.BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(map.entries, hash, key, value, hint))
        map.BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2();
    *self = AutoRegisterCombatObject_vftable_49;
    return self;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_51

// @f4 0x141060250
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_52 {
extern char AutoRegisterFactory_vftable_333;
extern char AutoRegisterCombatObject_vftable_37;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_52();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatMagicCaster_52(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_52();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_333;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_37;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_52

// @f4 0x141060310
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_53 {
extern char AutoRegisterFactory_vftable_328;
extern char AutoRegisterCombatObject_vftable_33;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_53();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatMagicCaster_53(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_53();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_328;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_33;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_53

// @f4 0x1410603d0
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_54 {
extern char AutoRegisterFactory_vftable_343;
extern char AutoRegisterCombatObject_vftable_45;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_54();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatMagicCaster_54(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_54();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_343;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_45;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_54

// @f4 0x141060490
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_55 {
extern char AutoRegisterFactory_vftable_338;
extern char AutoRegisterCombatObject_vftable_41;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_55();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatMagicCaster_55(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_55();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_338;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_41;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_55

// @f4 0x141060550
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_56 {
struct FactoryEntry
{
    uint32_t key;
    const void* value;
    FactoryEntry* next;
};

struct FactoryInsertHint
{
};

// Creator map of BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>: inline storage for 512 entries.
struct FactoryMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    FactoryEntry* sentinel;
    FactoryEntry storage[512];
    FactoryEntry* entries;

    bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryEntry* table, uint32_t hash, const uint32_t& key, const void* const& value, FactoryInsertHint& hint);
    void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2();
};

struct FactoryManager
{
    const void* const* vtable;
    FactoryMap creators;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_56();
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t& crc, uint32_t value, uint32_t seed);

extern const void* AutoRegisterFactory_vftable_305[];
extern const void* AutoRegisterCombatObject_vftable_15[];

// Constructor of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterOffensive>>:
// the AutoRegisterFactory base registers this creator under the combat object's type id.
// src: RTTI (the AutoRegisterFactory and AutoRegisterCombatObject vtables stored by this constructor)
const void** AutoRegisterCombatObject_CombatInventoryItemStaffCasterOffensive(const void** self)
{
    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_56();
    uint32_t key = id;
    const void* value = self;
    *self = AutoRegisterFactory_vftable_305;
    FactoryMap& map = BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators;
    uint32_t crc;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(crc, id, 0);
    uint32_t hash = crc;
    FactoryInsertHint hint;
    while (!map.BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(map.entries, hash, key, value, hint))
        map.BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2();
    *self = AutoRegisterCombatObject_vftable_15;
    return self;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_56

// @f4 0x141060610
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_57 {
extern char AutoRegisterFactory_vftable_372;
extern char AutoRegisterCombatObject_vftable_68;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_57();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatMagicCaster_57(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_57();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_372;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_68;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_57

// @f4 0x1410606d0
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_58 {
class CombatInventoryItemStaff;
class CombatMagicCasterReanimate;
class CombatObjectBase;
template<class Item, class Caster> class CombatInventoryItemMagicT;
template<class Product, class Base> struct BSTDerivedCreator;

struct FactoryEntry
{
    uint32_t type;
    void* factory;
    FactoryEntry* next;
};
struct FactoryTable
{
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    FactoryEntry* chainEnd;
    FactoryEntry inlineEntries[512];
    FactoryEntry* entries;
};
struct FactoryRegistry
{
    uint64_t lock;
    FactoryTable table;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_58();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t type, uint32_t seed);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryTable* table, FactoryEntry* entries, uint32_t hash,
    const uint32_t* type, void* const* factory, bool* replaced);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryTable* table);

template<class Key, class Product, unsigned InlineCapacity>
class BSTCreateFactoryManager;

template<class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual void Create();

    __forceinline AutoRegisterFactory(const uint32_t& key, void* const& factory, bool& replaced)
    {
        const uint32_t type = key;
        FactoryTable& table = BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->table;
        uint32_t computedHash;
        BSCRC32_GenerateCRC_u_int_u_int_u_int(&computedHash, type, 0);
        const uint32_t hash = computedHash;

        while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(&table, table.entries, hash, &key, &factory, &replaced))
            BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(&table);
    }
};

template<class Product>
class AutoRegisterCombatObject :
    public AutoRegisterFactory<BSTDerivedCreator<Product, CombatObjectBase>,
        BSTCreateFactoryManager<unsigned, CombatObjectBase, 512> >
{
public:
    __forceinline AutoRegisterCombatObject(const uint32_t& key, void* const& factory, bool& replaced) :
        AutoRegisterFactory<BSTDerivedCreator<Product, CombatObjectBase>,
            BSTCreateFactoryManager<unsigned, CombatObjectBase, 512> >(key, factory, replaced) {}
    virtual void Create();
    AutoRegisterCombatObject* AutoRegisterCombatObject_ctor_CombatMagicCaster_58();
};

template<>
AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate> >*
AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate> >::AutoRegisterCombatObject_ctor_CombatMagicCaster_58()
{
    uint32_t type = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_58();
    void* factory = this;
    bool replaced;
    this->AutoRegisterCombatObject::AutoRegisterCombatObject(type, factory, replaced);
    return this;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_58

// @f4 0x141060790
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_59 {
extern char AutoRegisterFactory_vftable_315;
extern char AutoRegisterCombatObject_vftable_23;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_59();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatMagicCaster_59(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_59();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_315;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_23;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_59

// @f4 0x141060850
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_60 {
extern char AutoRegisterFactory_vftable_377;
extern char AutoRegisterCombatObject_vftable_72;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_60();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatMagicCaster_60(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_60();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_377;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_72;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_60

// @f4 0x141060910
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_61 {
extern char AutoRegisterFactory_vftable_324;
extern char AutoRegisterCombatObject_vftable_30;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_61();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatMagicCaster_61(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_61();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_324;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_30;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_61

// @f4 0x1410609d0
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_62 {
extern char AutoRegisterFactory_vftable_319;
extern char AutoRegisterCombatObject_vftable_26;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_62();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatMagicCaster_62(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_62();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_319;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_26;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_62

// @f4 0x141060a90
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_63 {
// vtables of AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<Staff, CasterTargetEffect>, ...>, ...>
// and AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterTargetEffect>>
extern const void* const AutoRegisterFactory_vftable_363;
extern const void* const AutoRegisterCombatObject_vftable_61;

// Combat object factory table: a fixed-size hash map of creators keyed by type id.
struct CombatObjectCreatorMap {
    uint8_t buckets[0x3018];
    void* sentinel;
};

unsigned int CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_63();
void* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(CombatObjectCreatorMap* map, void* sentinel, unsigned int hash, const unsigned int* key,
                   const void* const* creator, void* inserted);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(CombatObjectCreatorMap* map);

// src: RTTI AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff,
// CombatMagicCasterTargetEffect>> (constructor): registers the creator under its type id with the combat object
// factory manager, growing the table until the insert succeeds.
const void** AutoRegisterCombatObject_CombatInventoryItemStaffCasterTargetEffect(const void** creator)
{
    unsigned int typeId = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_63();
    unsigned int key = typeId;
    *creator = &AutoRegisterFactory_vftable_363;
    const void* self = creator;
    CombatObjectCreatorMap* map =
        reinterpret_cast<CombatObjectCreatorMap*>(static_cast<char*>(BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()) + 8);
    unsigned int hashed;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hashed, typeId, 0);
    unsigned int hash = hashed;
    char inserted;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(map, map->sentinel, hash, &key, &self, &inserted)) {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(map);
    }
    *creator = &AutoRegisterCombatObject_vftable_61;
    return creator;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_63

// @f4 0x141060b50
namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_64 {
extern char AutoRegisterFactory_vftable_310;
extern char AutoRegisterCombatObject_vftable_19;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_64();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatMagicCaster_64(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_64();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_310;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_19;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatMagicCaster_64

// @f4 0x141060c10
namespace ns_AutoRegisterCombatObject_CombatMagicCasterArmor_ctor {

struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char AutoRegisterFactory_vftable_356;
extern char AutoRegisterCombatObject_CombatMagicCasterArmor_vftable;
extern unsigned int CombatMagicCasterArmor_GetClassType_uiclassType;
extern unsigned int CombatMagicCasterArmor_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatMagicCasterArmor_ctor(Registrant* object)
{
    if ((CombatMagicCasterArmor_GetClassType_local_static_guard & 1) == 0) {
        CombatMagicCasterArmor_GetClassType_local_static_guard |= 1;
        CombatMagicCasterArmor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterArmor");
    }
    unsigned int handle;
    unsigned int id = CombatMagicCasterArmor_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_356;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatMagicCasterArmor_vftable;
    return object;
}

}   // namespace ns_AutoRegisterCombatObject_CombatMagicCasterArmor_ctor

// @f4 0x141060d00
namespace ns_AutoRegisterCombatObject_CombatMagicCasterBoundItem_ctor {

struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char AutoRegisterFactory_vftable_351;
extern char AutoRegisterCombatObject_CombatMagicCasterBoundItem_vftable;
extern unsigned int CombatMagicCasterBoundItem_GetClassType_uiclassType;
extern unsigned int CombatMagicCasterBoundItem_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatMagicCasterBoundItem_ctor(Registrant* object)
{
    if ((CombatMagicCasterBoundItem_GetClassType_local_static_guard & 1) == 0) {
        CombatMagicCasterBoundItem_GetClassType_local_static_guard |= 1;
        CombatMagicCasterBoundItem_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterBoundItem");
    }
    unsigned int handle;
    unsigned int id = CombatMagicCasterBoundItem_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_351;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatMagicCasterBoundItem_vftable;
    return object;
}

}   // namespace ns_AutoRegisterCombatObject_CombatMagicCasterBoundItem_ctor

// @f4 0x141060df0
namespace ns_AutoRegisterCombatObject_CombatMagicCasterChameleon_ctor {

struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char AutoRegisterFactory_vftable_346;
extern char AutoRegisterCombatObject_CombatMagicCasterChameleon_vftable;
extern unsigned int CombatMagicCasterChameleon_GetClassType_uiclassType;
extern unsigned int CombatMagicCasterChameleon_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatMagicCasterChameleon_ctor(Registrant* object)
{
    if ((CombatMagicCasterChameleon_GetClassType_local_static_guard & 1) == 0) {
        CombatMagicCasterChameleon_GetClassType_local_static_guard |= 1;
        CombatMagicCasterChameleon_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterChameleon");
    }
    unsigned int handle;
    unsigned int id = CombatMagicCasterChameleon_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_346;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatMagicCasterChameleon_vftable;
    return object;
}

}   // namespace ns_AutoRegisterCombatObject_CombatMagicCasterChameleon_ctor

// @f4 0x141060ee0
namespace ns_AutoRegisterCombatObject_CombatMagicCasterCloak_ctor {

struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char AutoRegisterFactory_vftable_331;
extern char AutoRegisterCombatObject_CombatMagicCasterCloak_vftable;
extern unsigned int CombatMagicCasterCloak_GetClassType_uiclassType;
extern unsigned int CombatMagicCasterCloak_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatMagicCasterCloak_ctor(Registrant* object)
{
    if ((CombatMagicCasterCloak_GetClassType_local_static_guard & 1) == 0) {
        CombatMagicCasterCloak_GetClassType_local_static_guard |= 1;
        CombatMagicCasterCloak_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterCloak");
    }
    unsigned int handle;
    unsigned int id = CombatMagicCasterCloak_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_331;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatMagicCasterCloak_vftable;
    return object;
}

}   // namespace ns_AutoRegisterCombatObject_CombatMagicCasterCloak_ctor

// @f4 0x141060fd0
namespace ns_AutoRegisterCombatObject_CombatMagicCasterDisarm_ctor {

struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char AutoRegisterFactory_vftable_326;
extern char AutoRegisterCombatObject_CombatMagicCasterDisarm_vftable;
extern unsigned int CombatMagicCasterDisarm_GetClassType_uiclassType;
extern unsigned int CombatMagicCasterDisarm_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatMagicCasterDisarm_ctor(Registrant* object)
{
    if ((CombatMagicCasterDisarm_GetClassType_local_static_guard & 1) == 0) {
        CombatMagicCasterDisarm_GetClassType_local_static_guard |= 1;
        CombatMagicCasterDisarm_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterDisarm");
    }
    unsigned int handle;
    unsigned int id = CombatMagicCasterDisarm_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_326;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatMagicCasterDisarm_vftable;
    return object;
}

}   // namespace ns_AutoRegisterCombatObject_CombatMagicCasterDisarm_ctor

// @f4 0x1410610c0
namespace ns_AutoRegisterCombatObject_CombatMagicCasterInvisibility_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char AutoRegisterFactory_vftable_341;
extern char AutoRegisterCombatObject_CombatMagicCasterInvisibility_vftable;
extern unsigned int CombatMagicCasterInvisibility_GetClassType_uiclassType;
extern unsigned int CombatMagicCasterInvisibility_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatMagicCasterInvisibility_ctor(Registrant* object)
{
    if ((CombatMagicCasterInvisibility_GetClassType_local_static_guard & 1) == 0) {
        CombatMagicCasterInvisibility_GetClassType_local_static_guard |= 1;
        CombatMagicCasterInvisibility_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterInvisibility");
    }
    unsigned int handle;
    unsigned int id = CombatMagicCasterInvisibility_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_341;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatMagicCasterInvisibility_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatMagicCasterInvisibility_ctor

// @f4 0x1410611b0
namespace ns_AutoRegisterCombatObject_CombatMagicCasterLight_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char AutoRegisterFactory_vftable_336;
extern char AutoRegisterCombatObject_CombatMagicCasterLight_vftable;
extern unsigned int CombatMagicCasterLight_GetClassType_uiclassType;
extern unsigned int CombatMagicCasterLight_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatMagicCasterLight_ctor(Registrant* object)
{
    if ((CombatMagicCasterLight_GetClassType_local_static_guard & 1) == 0) {
        CombatMagicCasterLight_GetClassType_local_static_guard |= 1;
        CombatMagicCasterLight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterLight");
    }
    unsigned int handle;
    unsigned int id = CombatMagicCasterLight_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_336;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatMagicCasterLight_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatMagicCasterLight_ctor

// @f4 0x1410612a0
namespace ns_AutoRegisterCombatObject_CombatMagicCasterOffensive_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char AutoRegisterFactory_vftable_303;
extern char AutoRegisterCombatObject_CombatMagicCasterOffensive_vftable;
extern unsigned int CombatMagicCasterOffensive_GetClassType_uiclassType;
extern unsigned int CombatMagicCasterOffensive_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatMagicCasterOffensive_ctor(Registrant* object)
{
    if ((CombatMagicCasterOffensive_GetClassType_local_static_guard & 1) == 0) {
        CombatMagicCasterOffensive_GetClassType_local_static_guard |= 1;
        CombatMagicCasterOffensive_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterOffensive");
    }
    unsigned int handle;
    unsigned int id = CombatMagicCasterOffensive_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_303;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatMagicCasterOffensive_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatMagicCasterOffensive_ctor

// @f4 0x141061390
namespace ns_AutoRegisterCombatObject_CombatMagicCasterParalyze_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char AutoRegisterFactory_vftable_370;
extern char AutoRegisterCombatObject_CombatMagicCasterParalyze_vftable;
extern unsigned int CombatMagicCasterParalyze_GetClassType_uiclassType;
extern unsigned int CombatMagicCasterParalyze_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatMagicCasterParalyze_ctor(Registrant* object)
{
    if ((CombatMagicCasterParalyze_GetClassType_local_static_guard & 1) == 0) {
        CombatMagicCasterParalyze_GetClassType_local_static_guard |= 1;
        CombatMagicCasterParalyze_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterParalyze");
    }
    unsigned int handle;
    unsigned int id = CombatMagicCasterParalyze_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_370;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatMagicCasterParalyze_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatMagicCasterParalyze_ctor

// @f4 0x141061480
namespace ns_AutoRegisterCombatObject_CombatMagicCasterReanimate_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char AutoRegisterFactory_vftable_366;
extern char AutoRegisterCombatObject_CombatMagicCasterReanimate_vftable;
extern unsigned int CombatMagicCasterReanimate_GetClassType_uiclassType;
extern unsigned int CombatMagicCasterReanimate_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatMagicCasterReanimate_ctor(Registrant* object)
{
    if ((CombatMagicCasterReanimate_GetClassType_local_static_guard & 1) == 0) {
        CombatMagicCasterReanimate_GetClassType_local_static_guard |= 1;
        CombatMagicCasterReanimate_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterReanimate");
    }
    unsigned int handle;
    unsigned int id = CombatMagicCasterReanimate_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_366;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatMagicCasterReanimate_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatMagicCasterReanimate_ctor

// @f4 0x141061570
namespace ns_AutoRegisterCombatObject_CombatMagicCasterRestore_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char AutoRegisterFactory_vftable_313;
extern char AutoRegisterCombatObject_CombatMagicCasterRestore_vftable;
extern unsigned int CombatMagicCasterRestore_GetClassType_uiclassType;
extern unsigned int CombatMagicCasterRestore_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatMagicCasterRestore_ctor(Registrant* object)
{
    if ((CombatMagicCasterRestore_GetClassType_local_static_guard & 1) == 0) {
        CombatMagicCasterRestore_GetClassType_local_static_guard |= 1;
        CombatMagicCasterRestore_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterRestore");
    }
    unsigned int handle;
    unsigned int id = CombatMagicCasterRestore_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_313;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatMagicCasterRestore_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatMagicCasterRestore_ctor

// @f4 0x141061660
namespace ns_AutoRegisterCombatObject_CombatMagicCasterScript_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char AutoRegisterFactory_vftable_375;
extern char AutoRegisterCombatObject_CombatMagicCasterScript_vftable;
extern unsigned int CombatMagicCasterScript_GetClassType_uiclassType;
extern unsigned int CombatMagicCasterScript_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatMagicCasterScript_ctor(Registrant* object)
{
    if ((CombatMagicCasterScript_GetClassType_local_static_guard & 1) == 0) {
        CombatMagicCasterScript_GetClassType_local_static_guard |= 1;
        CombatMagicCasterScript_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterScript");
    }
    unsigned int handle;
    unsigned int id = CombatMagicCasterScript_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_375;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatMagicCasterScript_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatMagicCasterScript_ctor

// @f4 0x141061750
namespace ns_AutoRegisterCombatObject_CombatMagicCasterStagger_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char AutoRegisterFactory_vftable_322;
extern char AutoRegisterCombatObject_CombatMagicCasterStagger_vftable;
extern unsigned int CombatMagicCasterStagger_GetClassType_uiclassType;
extern unsigned int CombatMagicCasterStagger_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatMagicCasterStagger_ctor(Registrant* object)
{
    if ((CombatMagicCasterStagger_GetClassType_local_static_guard & 1) == 0) {
        CombatMagicCasterStagger_GetClassType_local_static_guard |= 1;
        CombatMagicCasterStagger_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterStagger");
    }
    unsigned int handle;
    unsigned int id = CombatMagicCasterStagger_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_322;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatMagicCasterStagger_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatMagicCasterStagger_ctor

// @f4 0x141061840
namespace ns_AutoRegisterCombatObject_CombatMagicCasterSummon_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char AutoRegisterFactory_vftable_317;
extern char AutoRegisterCombatObject_CombatMagicCasterSummon_vftable;
extern unsigned int CombatMagicCasterSummon_GetClassType_uiclassType;
extern unsigned int CombatMagicCasterSummon_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatMagicCasterSummon_ctor(Registrant* object)
{
    if ((CombatMagicCasterSummon_GetClassType_local_static_guard & 1) == 0) {
        CombatMagicCasterSummon_GetClassType_local_static_guard |= 1;
        CombatMagicCasterSummon_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterSummon");
    }
    unsigned int handle;
    unsigned int id = CombatMagicCasterSummon_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_317;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatMagicCasterSummon_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatMagicCasterSummon_ctor

// @f4 0x141061930
namespace ns_AutoRegisterCombatObject_CombatMagicCasterTargetEffect_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char AutoRegisterFactory_vftable_361;
extern char AutoRegisterCombatObject_CombatMagicCasterTargetEffect_vftable;
extern unsigned int CombatMagicCasterTargetEffect_GetClassType_uiclassType;
extern unsigned int CombatMagicCasterTargetEffect_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatMagicCasterTargetEffect_ctor(Registrant* object)
{
    if ((CombatMagicCasterTargetEffect_GetClassType_local_static_guard & 1) == 0) {
        CombatMagicCasterTargetEffect_GetClassType_local_static_guard |= 1;
        CombatMagicCasterTargetEffect_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterTargetEffect");
    }
    unsigned int handle;
    unsigned int id = CombatMagicCasterTargetEffect_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_361;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatMagicCasterTargetEffect_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatMagicCasterTargetEffect_ctor

// @f4 0x141061a20
namespace ns_AutoRegisterCombatObject_CombatMagicCasterWard_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char AutoRegisterFactory_vftable_308;
extern char AutoRegisterCombatObject_CombatMagicCasterWard_vftable;
extern unsigned int CombatMagicCasterWard_GetClassType_uiclassType;
extern unsigned int CombatMagicCasterWard_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatMagicCasterWard_ctor(Registrant* object)
{
    if ((CombatMagicCasterWard_GetClassType_local_static_guard & 1) == 0) {
        CombatMagicCasterWard_GetClassType_local_static_guard |= 1;
        CombatMagicCasterWard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterWard");
    }
    unsigned int handle;
    unsigned int id = CombatMagicCasterWard_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_308;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatMagicCasterWard_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatMagicCasterWard_ctor

// @f4 0x141061b10
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterArmor;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster

// @f4 0x141061b60
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_2 {
struct RegisteredCreator
{
    const void* vtable;

    void Register(const uint32_t& type);
    RegisteredCreator* AutoRegisterCreator_ctor_CombatMagicCaster(const uint32_t& type);
};

struct CreatorTable;
struct FactoryManager
{
    void* vtable;
    CreatorTable* Table() { return reinterpret_cast<CreatorTable*>(this + 1); }
};

extern const void* const AutoRegisterFactory_vftable_352[];
extern const void* const AutoRegisterCreator_vftable_212[];
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(CreatorTable* table, const uint32_t& type, RegisteredCreator* const& creator);

inline void RegisteredCreator::Register(const uint32_t& type)
{
    vtable = AutoRegisterFactory_vftable_352;
    RegisteredCreator* creator = this;
    BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->Table(), type, creator);
}

RegisteredCreator* RegisteredCreator::AutoRegisterCreator_ctor_CombatMagicCaster(const uint32_t& type)
{
    Register(type);
    vtable = AutoRegisterCreator_vftable_212;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_2

// @f4 0x141061bb0
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_3 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterChameleon;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_3

// @f4 0x141061c00
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_4 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterCloak;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_4

// @f4 0x141061c50
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_5 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterDisarm;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_5

// @f4 0x141061ca0
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_6 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterInvisibility;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_6

// @f4 0x141061cf0
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_7 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterLight;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_7

// @f4 0x141061d40
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_8 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterOffensive;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_8

// @f4 0x141061d90
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_9 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterParalyze;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_9

// @f4 0x141061de0
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_10 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterReanimate;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_10

// @f4 0x141061e30
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_11 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_314[];
extern const void* const AutoRegisterCreator_vftable_208[];

struct FixedString {
    const char* data;
};

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(void* factories, const FixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator141061e30 {
    const void* const* vftable;

    AutoRegisterCreator141061e30* AutoRegisterCreator_ctor_CombatMagicCaster_2(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator141061e30* AutoRegisterCreator141061e30::AutoRegisterCreator_ctor_CombatMagicCaster_2(const FixedString& name)
{
    vftable = AutoRegisterFactory_vftable_314;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->factories, name, self);
    vftable = AutoRegisterCreator_vftable_208;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_11

// @f4 0x141061e80
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_12 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterScript;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_12

// @f4 0x141061ed0
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_13 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterStagger;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_13

// @f4 0x141061f20
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_14 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterSummon;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_14

// @f4 0x141061f70
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_15 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterTargetEffect;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_15

// @f4 0x141061fc0
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_16 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterWard;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_16

// @f4 0x141062010
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_17 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemPotion;
class CombatMagicCasterArmor;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_17

// @f4 0x141062060
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_18 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemPotion;
class CombatMagicCasterBoundItem;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_18

// @f4 0x1410620b0
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_19 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemPotion;
class CombatMagicCasterChameleon;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_19

// @f4 0x141062100
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_20 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_334[];
extern const void* const AutoRegisterCreator_vftable_209[];

struct FixedString {
    const char* data;
};

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(void* factories, const FixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator141062100 {
    const void* const* vftable;

    AutoRegisterCreator141062100* AutoRegisterCreator_ctor_CombatMagicCaster_3(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator141062100* AutoRegisterCreator141062100::AutoRegisterCreator_ctor_CombatMagicCaster_3(const FixedString& name)
{
    vftable = AutoRegisterFactory_vftable_334;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->factories, name, self);
    vftable = AutoRegisterCreator_vftable_209;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_20

// @f4 0x141062150
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_21 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemPotion;
class CombatMagicCasterDisarm;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_21

// @f4 0x1410621a0
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_22 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemPotion;
class CombatMagicCasterInvisibility;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterInvisibility >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterInvisibility >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterInvisibility >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterInvisibility >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterInvisibility >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterInvisibility >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_22

// @f4 0x1410621f0
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_23 {
struct CreatorDispatch;
extern const CreatorDispatch AutoRegisterFactory_vftable_339;
extern const CreatorDispatch AutoRegisterCreator_vftable_211;

struct Creator
{
    const CreatorDispatch* dispatch;
};

struct CreatorTable;
struct FactoryManager
{
    const void* dispatch;
    CreatorTable* Table()
    {
        return reinterpret_cast<CreatorTable*>(this + 1);
    }
};

FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(CreatorTable* table, const uint32_t& type, Creator* const& creator);

Creator* AutoRegisterCreator_ctor_CombatMagicCaster_4(Creator* factory, const uint32_t& type)
{
    factory->dispatch = &AutoRegisterFactory_vftable_339;
    Creator* creator = factory;
    BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->Table(), type, creator);
    factory->dispatch = &AutoRegisterCreator_vftable_211;
    return factory;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_23

// @f4 0x141062240
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_24 {
struct CreatorDispatch;
extern const CreatorDispatch AutoRegisterFactory_vftable_306;
extern const CreatorDispatch AutoRegisterCreator_vftable_207;

struct Creator
{
    const CreatorDispatch* dispatch;
};

struct CreatorTable;
struct FactoryManager
{
    const void* dispatch;
    CreatorTable* Table()
    {
        return reinterpret_cast<CreatorTable*>(this + 1);
    }
};

FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(CreatorTable* table, const uint32_t& type, Creator* const& creator);

Creator* AutoRegisterCreator_ctor_CombatMagicCaster_5(Creator* factory, const uint32_t& type)
{
    factory->dispatch = &AutoRegisterFactory_vftable_306;
    Creator* creator = factory;
    BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->Table(), type, creator);
    factory->dispatch = &AutoRegisterCreator_vftable_207;
    return factory;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_24

// @f4 0x141062290
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_25 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_373[];
extern const void* const AutoRegisterCreator_vftable_216[];

struct FixedString {
    const char* data;
};

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(void* factories, const FixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator141062290 {
    const void* const* vftable;

    AutoRegisterCreator141062290* AutoRegisterCreator_ctor_CombatMagicCaster_6(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator141062290* AutoRegisterCreator141062290::AutoRegisterCreator_ctor_CombatMagicCaster_6(const FixedString& name)
{
    vftable = AutoRegisterFactory_vftable_373;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->factories, name, self);
    vftable = AutoRegisterCreator_vftable_216;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_25

// @f4 0x1410622e0
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_26 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemPotion;
class CombatMagicCasterReanimate;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_26

// @f4 0x141062330
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_27 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemPotion;
class CombatMagicCasterRestore;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_27

// @f4 0x141062380
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_28 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemPotion;
class CombatMagicCasterScript;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_28

// @f4 0x1410623d0
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_29 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemPotion;
class CombatMagicCasterStagger;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_29

// @f4 0x141062420
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_30 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemPotion;
class CombatMagicCasterSummon;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterSummon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterSummon >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterSummon >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterSummon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterSummon >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterSummon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_30

// @f4 0x141062470
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_31 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemPotion;
class CombatMagicCasterTargetEffect;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_31

// @f4 0x1410624c0
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_32 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemPotion;
class CombatMagicCasterWard;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_32

// @f4 0x141062510
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_33 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemScroll;
class CombatMagicCasterArmor;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_33

// @f4 0x141062560
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_34 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_355[];
extern const void* const AutoRegisterCreator_vftable_213[];

struct FixedString {
    const char* data;
};

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(void* factories, const FixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator141062560 {
    const void* const* vftable;

    AutoRegisterCreator141062560* AutoRegisterCreator_ctor_CombatMagicCaster_7(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator141062560* AutoRegisterCreator141062560::AutoRegisterCreator_ctor_CombatMagicCaster_7(const FixedString& name)
{
    vftable = AutoRegisterFactory_vftable_355;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->factories, name, self);
    vftable = AutoRegisterCreator_vftable_213;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_34

// @f4 0x1410625b0
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_35 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemScroll;
class CombatMagicCasterChameleon;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_35

// @f4 0x141062600
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_36 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemScroll;
class CombatMagicCasterCloak;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_36

// @f4 0x141062650
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_37 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemScroll;
class CombatMagicCasterDisarm;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_37

// @f4 0x1410626a0
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_38 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemScroll;
class CombatMagicCasterInvisibility;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterInvisibility >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterInvisibility >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterInvisibility >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterInvisibility >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterInvisibility >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterInvisibility >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_38

// @f4 0x1410626f0
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_39 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemScroll;
class CombatMagicCasterLight;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_39

// @f4 0x141062740
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_40 {
class CombatObjectBase;
class CombatInventoryItemScroll;
class CombatMagicCasterOffensive;

template <class Product, class Base>
struct BSTDerivedCreator
{
};

template <class Item, class Caster>
class CombatInventoryItemMagicT
{
};

template <class Key, class Product, int Buckets>
class BSTCreateFactoryManager
{
public:
    class FactoryMap
    {
    public:
        void BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(const Key& key, void* const& factory);
    };

    static BSTCreateFactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

    void* dispatchTable;
    FactoryMap factories;
};

template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual ~AutoRegisterFactory() {}

    AutoRegisterFactory(const uint32_t& key)
    {
        Manager::BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->factories.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, this);
    }
};

template <class Product, class Manager>
class AutoRegisterCreator
    : public AutoRegisterFactory<BSTDerivedCreator<Product, CombatObjectBase>, Manager>
{
public:
    virtual ~AutoRegisterCreator() {}

    AutoRegisterCreator(const uint32_t& key)
        : AutoRegisterFactory<BSTDerivedCreator<Product, CombatObjectBase>, Manager>(key)
    {
    }

    AutoRegisterCreator* AutoRegisterCreator_ctor_CombatMagicCaster_8(const uint32_t& key);
};

typedef CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive> OffensiveScroll;
typedef AutoRegisterCreator<OffensiveScroll, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512> >
    OffensiveScrollCreator;

template <>
OffensiveScrollCreator* OffensiveScrollCreator::AutoRegisterCreator_ctor_CombatMagicCaster_8(const uint32_t& key)
{
    this->AutoRegisterCreator::AutoRegisterCreator(key);
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_40

// @f4 0x141062790
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_41 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemScroll;
class CombatMagicCasterParalyze;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_41

// @f4 0x1410627e0
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_42 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemScroll;
class CombatMagicCasterReanimate;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_42

// @f4 0x141062830
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_43 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemScroll;
class CombatMagicCasterRestore;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_43

// @f4 0x141062880
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_44 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemScroll;
class CombatMagicCasterScript;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_44

// @f4 0x1410628d0
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_45 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemScroll;
class CombatMagicCasterStagger;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_45

// @f4 0x141062920
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_46 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemScroll;
class CombatMagicCasterSummon;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterSummon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterSummon >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterSummon >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterSummon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterSummon >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterSummon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_46

// @f4 0x141062970
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_47 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemScroll;
class CombatMagicCasterTargetEffect;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterTargetEffect >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterTargetEffect >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterTargetEffect >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterTargetEffect >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterTargetEffect >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterTargetEffect >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_47

// @f4 0x1410629c0
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_48 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemScroll;
class CombatMagicCasterWard;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterWard >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterWard >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterWard >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterWard >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterWard >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterWard >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_48

// @f4 0x141062a10
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_49 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemStaff;
class CombatMagicCasterArmor;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterArmor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterArmor >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterArmor >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterArmor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterArmor >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterArmor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_49

// @f4 0x141062a60
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_50 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemStaff;
class CombatMagicCasterBoundItem;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterBoundItem >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterBoundItem >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterBoundItem >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterBoundItem >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterBoundItem >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterBoundItem >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_50

// @f4 0x141062ab0
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_51 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemStaff;
class CombatMagicCasterChameleon;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterChameleon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterChameleon >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterChameleon >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterChameleon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterChameleon >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterChameleon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_51

// @f4 0x141062b00
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_52 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemStaff;
class CombatMagicCasterCloak;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterCloak >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterCloak >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterCloak >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterCloak >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterCloak >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterCloak >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_52

// @f4 0x141062b50
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_53 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemStaff;
class CombatMagicCasterDisarm;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterDisarm >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterDisarm >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterDisarm >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterDisarm >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterDisarm >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterDisarm >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_53

// @f4 0x141062ba0
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_54 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemStaff;
class CombatMagicCasterInvisibility;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterInvisibility >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterInvisibility >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterInvisibility >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterInvisibility >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterInvisibility >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterInvisibility >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_54

// @f4 0x141062bf0
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_55 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemStaff;
class CombatMagicCasterLight;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterLight >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterLight >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterLight >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterLight >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterLight >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterLight >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_55

// @f4 0x141062c40
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_56 {
// vftables bound by address (checker compares resolved addresses).
extern char AutoRegisterFactory_vftable_305;
extern char AutoRegisterCreator_vftable_206;

// Stand-in owner (Q5 flagged until include/ has the class).
class Owner {
public:
    void* vtbl;
};

extern void* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement(Owner*);
extern void BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(void*, void*, Owner**);

Owner* AutoRegisterCreator_ctor_CombatMagicCaster_9(Owner* self, void* a2)
{
    self->vtbl = &AutoRegisterFactory_vftable_305;
    Owner* tmp = self;
    void* r = BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement(self);
    BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase((char*)r + 8, a2, &tmp);
    self->vtbl = &AutoRegisterCreator_vftable_206;
    return self;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_56

// @f4 0x141062c90
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_57 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_372[];
extern const void* const AutoRegisterCreator_vftable_215[];

struct FixedString {
    const char* data;
};

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(void* factories, const FixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator141062c90 {
    const void* const* vftable;

    AutoRegisterCreator141062c90* AutoRegisterCreator_ctor_CombatMagicCaster_10(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator141062c90* AutoRegisterCreator141062c90::AutoRegisterCreator_ctor_CombatMagicCaster_10(const FixedString& name)
{
    vftable = AutoRegisterFactory_vftable_372;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->factories, name, self);
    vftable = AutoRegisterCreator_vftable_215;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_57

// @f4 0x141062ce0
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_58 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemStaff;
class CombatMagicCasterReanimate;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_58

// @f4 0x141062d30
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_59 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemStaff;
class CombatMagicCasterRestore;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterRestore >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterRestore >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterRestore >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterRestore >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterRestore >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterRestore >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_59

// @f4 0x141062d80
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_60 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemStaff;
class CombatMagicCasterScript;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterScript >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterScript >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterScript >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterScript >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterScript >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterScript >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_60

// @f4 0x141062dd0
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_61 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemStaff;
class CombatMagicCasterStagger;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterStagger >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterStagger >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterStagger >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterStagger >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterStagger >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterStagger >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_61

// @f4 0x141062e20
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_62 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemStaff;
class CombatMagicCasterSummon;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterSummon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterSummon >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterSummon >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterSummon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterSummon >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterSummon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_62

// @f4 0x141062e70
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_63 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemStaff;
class CombatMagicCasterTargetEffect;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterTargetEffect >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterTargetEffect >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterTargetEffect >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterTargetEffect >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterTargetEffect >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterTargetEffect >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_63

// @f4 0x141062ec0
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_64 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemStaff;
class CombatMagicCasterWard;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterWard >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterWard >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterWard >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterWard >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterWard >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterWard >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_64

// @f4 0x141062f10
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_65 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMagicCasterArmor;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterArmor, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatMagicCasterArmor, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatMagicCasterArmor, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterArmor, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatMagicCasterArmor, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterArmor, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_65

// @f4 0x141062f60
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_66 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMagicCasterBoundItem;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterBoundItem, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatMagicCasterBoundItem, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatMagicCasterBoundItem, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterBoundItem, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatMagicCasterBoundItem, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterBoundItem, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_66

// @f4 0x141062fb0
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_67 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMagicCasterChameleon;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterChameleon, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatMagicCasterChameleon, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatMagicCasterChameleon, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterChameleon, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatMagicCasterChameleon, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterChameleon, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_67

// @f4 0x141063000
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_68 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMagicCasterCloak;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterCloak, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatMagicCasterCloak, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatMagicCasterCloak, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterCloak, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatMagicCasterCloak, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterCloak, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_68

// @f4 0x141063050
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_69 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMagicCasterDisarm;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterDisarm, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatMagicCasterDisarm, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatMagicCasterDisarm, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterDisarm, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatMagicCasterDisarm, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterDisarm, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_69

// @f4 0x1410630a0
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_70 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMagicCasterInvisibility;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterInvisibility, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatMagicCasterInvisibility, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatMagicCasterInvisibility, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterInvisibility, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatMagicCasterInvisibility, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterInvisibility, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_70

// @f4 0x1410630f0
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_71 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_336[];
extern const void* const AutoRegisterCreator_vftable_210[];

struct FixedString {
    const char* data;
};

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(void* factories, const FixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator1410630f0 {
    const void* const* vftable;

    AutoRegisterCreator1410630f0* AutoRegisterCreator_ctor_CombatMagicCaster_11(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator1410630f0* AutoRegisterCreator1410630f0::AutoRegisterCreator_ctor_CombatMagicCaster_11(const FixedString& name)
{
    vftable = AutoRegisterFactory_vftable_336;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->factories, name, self);
    vftable = AutoRegisterCreator_vftable_210;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_71

// @f4 0x141063140
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_72 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMagicCasterOffensive;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterOffensive, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatMagicCasterOffensive, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatMagicCasterOffensive, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterOffensive, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatMagicCasterOffensive, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterOffensive, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_72

// @f4 0x141063190
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_73 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMagicCasterParalyze;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterParalyze, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatMagicCasterParalyze, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatMagicCasterParalyze, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterParalyze, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatMagicCasterParalyze, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterParalyze, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_73

// @f4 0x1410631e0
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_74 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMagicCasterReanimate;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterReanimate, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatMagicCasterReanimate, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatMagicCasterReanimate, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterReanimate, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatMagicCasterReanimate, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterReanimate, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_74

// @f4 0x141063230
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_75 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMagicCasterRestore;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterRestore, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatMagicCasterRestore, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatMagicCasterRestore, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterRestore, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatMagicCasterRestore, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterRestore, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_75

// @f4 0x141063280
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_76 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_375[];
extern const void* const AutoRegisterCreator_vftable_217[];

struct FixedString {
    const char* data;
};

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(void* factories, const FixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator141063280 {
    const void* const* vftable;

    AutoRegisterCreator141063280* AutoRegisterCreator_ctor_CombatMagicCaster_12(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator141063280* AutoRegisterCreator141063280::AutoRegisterCreator_ctor_CombatMagicCaster_12(const FixedString& name)
{
    vftable = AutoRegisterFactory_vftable_375;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->factories, name, self);
    vftable = AutoRegisterCreator_vftable_217;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_76

// @f4 0x1410632d0
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_77 {
class CombatObjectBase;

class CombatMagicCasterStagger;

template <class Product, class Base>
struct BSTDerivedCreator
{
};

template <class Item, class Caster>
class CombatInventoryItemMagicT
{
};

template <class Key, class Product, int Buckets>
class BSTCreateFactoryManager
{
public:
    class FactoryMap
    {
    public:
        void BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(const Key& key, void* const& factory);
    };

    static BSTCreateFactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

    void* dispatchTable;
    FactoryMap factories;
};

template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual ~AutoRegisterFactory() {}

    AutoRegisterFactory(const uint32_t& key)
    {
        Manager::BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->factories.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, this);
    }
};

template <class Product, class Manager>
class AutoRegisterCreator
    : public AutoRegisterFactory<BSTDerivedCreator<Product, CombatObjectBase>, Manager>
{
public:
    virtual ~AutoRegisterCreator() {}

    AutoRegisterCreator(const uint32_t& key)
        : AutoRegisterFactory<BSTDerivedCreator<Product, CombatObjectBase>, Manager>(key)
    {
    }

    AutoRegisterCreator* AutoRegisterCreator_ctor_CombatMagicCaster_13(const uint32_t& key);
};


typedef AutoRegisterCreator<CombatMagicCasterStagger, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512> >
    StaggerCasterCreator;

template <>
StaggerCasterCreator* StaggerCasterCreator::AutoRegisterCreator_ctor_CombatMagicCaster_13(const uint32_t& key)
{
    this->AutoRegisterCreator::AutoRegisterCreator(key);
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_77

// @f4 0x141063320
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_78 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMagicCasterSummon;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterSummon, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatMagicCasterSummon, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatMagicCasterSummon, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterSummon, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatMagicCasterSummon, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterSummon, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_78

// @f4 0x141063370
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_79 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_361[];
extern const void* const AutoRegisterCreator_vftable_214[];

struct FixedString {
    const char* data;
};

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(void* factories, const FixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator141063370 {
    const void* const* vftable;

    AutoRegisterCreator141063370* AutoRegisterCreator_ctor_CombatMagicCaster_14(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator141063370* AutoRegisterCreator141063370::AutoRegisterCreator_ctor_CombatMagicCaster_14(const FixedString& name)
{
    vftable = AutoRegisterFactory_vftable_361;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->factories, name, self);
    vftable = AutoRegisterCreator_vftable_214;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_79

// @f4 0x1410633c0
namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_80 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMagicCasterWard;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterWard, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatMagicCasterWard, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatMagicCasterWard, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterWard, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatMagicCasterWard, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterWard, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMagicCaster_80

// @f4 0x141063410
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster {
extern const void* AutoRegisterFactory_vftable_357[];

struct FactoryMap
{
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(const uint32_t& key, const void* const& creator);
};

struct FactoryManager
{
    const void* const* vtable;  // 00
    FactoryMap creators;        // 08
};

FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor>,
// CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> constructor: registers the
// creator with the combat object factory manager under its type id.
const void** AutoRegisterFactory_CombatInventoryItemMagicT_CombatInventoryItemMagic_CombatMagicCasterArmor(
    const void** self, const uint32_t& key)  // src: RTTI
{
    *self = AutoRegisterFactory_vftable_357;
    const void* creator = self;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    return self;
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster

// @f4 0x141063460
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_2 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterBoundItem;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterBoundItem >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_2

// @f4 0x1410634b0
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_3 {
class CombatObjectBase;
class CombatInventoryItemMagic;
class CombatMagicCasterChameleon;

template <class Derived, class Base>
struct BSTDerivedCreator
{
};

// Combat inventory item that uses a magic caster of the given kind.
template <class Item, class Caster>
class CombatInventoryItemMagicT
{
};

// Registry that maps keys to the factories creating products of one base type.
template <class Key, class Product, int Buckets>
class BSTCreateFactoryManager
{
public:
    // Hash map from key to factory.
    class FactoryMap
    {
    public:
        void BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(const Key& key, void* const& factory);
    };

    static BSTCreateFactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

    void* vtable;
    FactoryMap factories;
};

// Factory that registers itself with the manager under its key when constructed.
template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual ~AutoRegisterFactory() {}

    AutoRegisterFactory(const uint32_t& key)
    {
        Manager::BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->factories.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, this);
    }

    AutoRegisterFactory* AutoRegisterFactory_ctor_CombatMagicCaster(const uint32_t& key);
};

typedef AutoRegisterFactory<
    BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon>, CombatObjectBase>,
    BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512> >
    ChameleonCreator;

// Constructs the creator for chameleon magic items and registers it under key.
template <>
ChameleonCreator* ChameleonCreator::AutoRegisterFactory_ctor_CombatMagicCaster(const uint32_t& key)
{
    this->AutoRegisterFactory::AutoRegisterFactory(key);
    return this;
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_3

// @f4 0x141063500
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_4 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterCloak;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_4

// @f4 0x141063550
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_5 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterDisarm;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_5

// @f4 0x1410635a0
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_6 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterInvisibility;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_6

// @f4 0x1410635f0
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_7 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterLight;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_7

// @f4 0x141063640
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_8 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterOffensive;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_8

// @f4 0x141063690
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_9 {
class CombatObjectBase;
class CombatInventoryItemMagic;
class CombatMagicCasterParalyze;

template <class Derived, class Base>
struct BSTDerivedCreator
{
};

// Combat inventory item that uses a magic caster of the given kind.
template <class Item, class Caster>
class CombatInventoryItemMagicT
{
};

// Registry that maps keys to the factories creating products of one base type.
template <class Key, class Product, int Buckets>
class BSTCreateFactoryManager
{
public:
    // Hash map from key to factory.
    class FactoryMap
    {
    public:
        void BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(const Key& key, void* const& factory);
    };

    static BSTCreateFactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

    void* vtable;
    FactoryMap factories;
};

// Factory that registers itself with the manager under its key when constructed.
template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual ~AutoRegisterFactory() {}

    AutoRegisterFactory(const uint32_t& key)
    {
        Manager::BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->factories.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, this);
    }

    AutoRegisterFactory* AutoRegisterFactory_ctor_CombatMagicCaster_2(const uint32_t& key);
};

typedef AutoRegisterFactory<
    BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze>, CombatObjectBase>,
    BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512> >
    ParalyzeCreator;

// Constructs the creator for paralyze magic items and registers it under key.
template <>
ParalyzeCreator* ParalyzeCreator::AutoRegisterFactory_ctor_CombatMagicCaster_2(const uint32_t& key)
{
    this->AutoRegisterFactory::AutoRegisterFactory(key);
    return this;
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_9

// @f4 0x1410636e0
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_10 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterReanimate;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_10

// @f4 0x141063730
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_11 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterRestore;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterRestore >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_11

// @f4 0x141063780
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_12 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterScript;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_12

// @f4 0x1410637d0
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_13 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterStagger;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_13

// @f4 0x141063820
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_14 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterSummon;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_14

// @f4 0x141063870
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_15 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterTargetEffect;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_15

// @f4 0x1410638c0
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_16 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterWard;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_16

// @f4 0x141063910
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_17 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemPotion;
class CombatMagicCasterArmor;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_17

// @f4 0x141063960
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_18 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemPotion;
class CombatMagicCasterBoundItem;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_18

// @f4 0x1410639b0
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_19 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemPotion;
class CombatMagicCasterChameleon;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_19

// @f4 0x141063a00
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_20 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemPotion;
class CombatMagicCasterCloak;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterCloak >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_20

// @f4 0x141063a50
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_21 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemPotion;
class CombatMagicCasterDisarm;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_21

// @f4 0x141063aa0
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_22 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemPotion;
class CombatMagicCasterInvisibility;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterInvisibility >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_22

// @f4 0x141063af0
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_23 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemPotion;
class CombatMagicCasterLight;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_23

// @f4 0x141063b40
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_24 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemPotion;
class CombatMagicCasterOffensive;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterOffensive >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_24

// @f4 0x141063b90
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_25 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemPotion;
class CombatMagicCasterParalyze;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterParalyze >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_25

// @f4 0x141063be0
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_26 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemPotion;
class CombatMagicCasterReanimate;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_26

// @f4 0x141063c30
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_27 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemPotion;
class CombatMagicCasterRestore;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_27

// @f4 0x141063c80
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_28 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemPotion;
class CombatMagicCasterScript;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_28

// @f4 0x141063cd0
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_29 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemPotion;
class CombatMagicCasterStagger;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_29

// @f4 0x141063d20
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_30 {
class CombatObjectBase;
class CombatInventoryItemPotion;
class CombatMagicCasterSummon;

// src: RTTI
template <class Item, class Caster>
class CombatInventoryItemMagicT;

// src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator;

// The id-to-creator map; its layout is not known yet.
struct CreatorMap
{
    uint64_t unk00;
};

// src: RTTI
template <class Key, class Base, uint32_t Size>
class BSTCreateFactoryManager
{
public:
    uint64_t             unk00;
    CreatorMap creators; // 0x08
};

BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512>* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// src: RTTI
template <class Creator, class Factory>
class AutoRegisterFactory
{
public:
    AutoRegisterFactory(const uint32_t& id);
    virtual ~AutoRegisterFactory();
};

typedef AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterSummon>, CombatObjectBase>,
                            BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512> > PotionSummonCreator;

void BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(CreatorMap* creators, const uint32_t& id, PotionSummonCreator** creator);

// Registers this creator with the combat object factory under the given id.
template <>
PotionSummonCreator::AutoRegisterFactory(const uint32_t& id)
{
    AutoRegisterFactory* self = this;
    BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(&BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators, id, &self);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_30

// @f4 0x141063d70
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_31 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemPotion;
class CombatMagicCasterTargetEffect;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_31

// @f4 0x141063dc0
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_32 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemPotion;
class CombatMagicCasterWard;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_32

// @f4 0x141063e10
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_33 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemScroll;
class CombatMagicCasterArmor;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_33

// @f4 0x141063e60
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_34 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemScroll;
class CombatMagicCasterBoundItem;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterBoundItem >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_34

// @f4 0x141063eb0
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_35 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemScroll;
class CombatMagicCasterChameleon;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_35

// @f4 0x141063f00
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_36 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemScroll;
class CombatMagicCasterCloak;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_36

// @f4 0x141063f50
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_37 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemScroll;
class CombatMagicCasterDisarm;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_37

// @f4 0x141063fa0
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_38 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemScroll;
class CombatMagicCasterInvisibility;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterInvisibility >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_38

// @f4 0x141063ff0
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_39 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemScroll;
class CombatMagicCasterLight;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_39

// @f4 0x141064040
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_40 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemScroll;
class CombatMagicCasterOffensive;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_40

// @f4 0x141064090
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_41 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemScroll;
class CombatMagicCasterParalyze;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_41

// @f4 0x1410640e0
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_42 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemScroll;
class CombatMagicCasterReanimate;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_42

// @f4 0x141064130
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_43 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemScroll;
class CombatMagicCasterRestore;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_43

// @f4 0x141064180
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_44 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemScroll;
class CombatMagicCasterScript;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_44

// @f4 0x1410641d0
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_45 {
class CombatInventoryItemScroll;
class CombatMagicCasterStagger;
class CombatObjectBase;

// src: RTTI
template <class Item, class Caster>
class CombatInventoryItemMagicT;

// src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator;

// The id-to-creator map; its layout is not known yet.
struct CreatorMap
{
    uint64_t unk00;
};

// src: RTTI
template <class Key, class Base, uint32_t Size>
class BSTCreateFactoryManager
{
public:
    uint64_t   unk00;
    CreatorMap creators; // 0x08
};

BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512>* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// src: RTTI
template <class Creator, class Factory>
class AutoRegisterFactory
{
public:
    AutoRegisterFactory(const uint32_t& id);
    virtual ~AutoRegisterFactory();
};

typedef AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger>, CombatObjectBase>,
                            BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512> > ScrollStaggerCreator;

void BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(CreatorMap* creators, const uint32_t& id, ScrollStaggerCreator** creator);

// Registers this creator with the combat object factory under the given id.
template <>
ScrollStaggerCreator::AutoRegisterFactory(const uint32_t& id)
{
    AutoRegisterFactory* self = this;
    BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(&BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators, id, &self);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_45

// @f4 0x141064220
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_46 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemScroll;
class CombatMagicCasterSummon;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterSummon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_46

// @f4 0x141064270
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_47 {
// Vtable pointer in .rdata  // src: PDB 1.10.155
extern const unsigned char AutoRegisterFactory_vftable_365[];

// BSTCreateFactoryManager<unsigned int,CombatObjectBase,512>  // src: PDB 1.10.155
struct FactoryManager
{
    void* singletonData;     // +0
    char factories[1];       // +8 scatter table
};

// AutoRegisterFactory<BSTDerivedCreator<...>,...>  // src: PDB 1.10.155
struct AutoRegisterFactory
{
    void* vftable;           // +0
};

extern "C" FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement(void);  // src: PDB 1.10.155 - QInstance
extern "C" void BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(void* table, uint32_t* id, AutoRegisterFactory** outCreator); // src: PDB 1.10.155 - SetAtImpl

// AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll,CombatMagicCasterTargetEffect>,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterFactory  // src: PDB 1.10.155
AutoRegisterFactory* AutoRegisterFactory_ctor_CombatMagicCaster_3(AutoRegisterFactory* thisObj, uint32_t* aIdentifier)
{
    thisObj->vftable = (void*)&AutoRegisterFactory_vftable_365;
    AutoRegisterFactory* registeredCreator = thisObj;

    FactoryManager* instance = BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
    BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(&instance->factories, aIdentifier, &registeredCreator);

    return thisObj;
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_47

// @f4 0x1410642c0
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_48 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemScroll;
class CombatMagicCasterWard;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterWard >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_48

// @f4 0x141064310
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_49 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemStaff;
class CombatMagicCasterArmor;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterArmor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_49

// @f4 0x141064360
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_50 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemStaff;
class CombatMagicCasterBoundItem;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterBoundItem >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_50

// @f4 0x1410643b0
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_51 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemStaff;
class CombatMagicCasterChameleon;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterChameleon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_51

// @f4 0x141064400
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_52 {
// The factory vtable this constructor installs; src: RTTI vtable symbol
// ??_7?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterCloak@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@6B@
extern void *AutoRegisterFactory_vftable_333;

// The object being registered.
struct RegisterObject {
    void **vtable;   // +0x00
};

// The registration manager the object registers itself with.
struct RegisterManager {
    uint64_t unk000;
    uint64_t unk008;
};

RegisterManager *BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(void *manager, void *creator, RegisterObject **registered);

void *AutoRegisterFactory_ctor_CombatMagicCaster_4(RegisterObject *self, void *creator)
{
    self->vtable = &AutoRegisterFactory_vftable_333;

    RegisterObject *registered = self;
    BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(&BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->unk008, creator, &registered);

    return self;
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_52

// @f4 0x141064450
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_53 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemStaff;
class CombatMagicCasterDisarm;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterDisarm >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_53

// @f4 0x1410644a0
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_54 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemStaff;
class CombatMagicCasterInvisibility;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterInvisibility >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_54

// @f4 0x1410644f0
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_55 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemStaff;
class CombatMagicCasterLight;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterLight >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_55

// @f4 0x141064540
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_56 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemStaff;
class CombatMagicCasterOffensive;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterOffensive >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_56

// @f4 0x141064590
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_57 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemStaff;
class CombatMagicCasterParalyze;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterParalyze >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_57

// @f4 0x1410645e0
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_58 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemStaff;
class CombatMagicCasterReanimate;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_58

// @f4 0x141064630
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_59 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemStaff;
class CombatMagicCasterRestore;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterRestore >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_59

// @f4 0x141064680
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_60 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemStaff;
class CombatMagicCasterScript;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterScript >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_60

// @f4 0x1410646d0
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_61 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemStaff;
class CombatMagicCasterStagger;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterStagger >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_61

// @f4 0x141064720
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_62 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemStaff;
class CombatMagicCasterSummon;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterSummon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_62

// @f4 0x141064770
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_63 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemStaff;
class CombatMagicCasterTargetEffect;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterTargetEffect >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_63

// @f4 0x1410647c0
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_64 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatInventoryItemStaff;
class CombatMagicCasterWard;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterWard >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_64

// @f4 0x141064810
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_65 {
class CombatMagicCasterArmor;
class CombatObjectBase;

template <class Derived, class Base>
struct BSTDerivedCreator {
};

template <class Key, class Base, unsigned int Size>
class BSTCreateFactoryManager {
};

template <class Creator, class Manager>
class AutoRegisterFactory {
public:
    virtual ~AutoRegisterFactory();
    virtual void registered(const Manager* manager);
};

typedef AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterArmor, CombatObjectBase>,
                            BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> FactoryRecord;

void* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement(void* self);
void BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(void* slot, void* factory, void** outSlot);

// CandA: explicit qualified constructor call (extension form), no new-expression.
void* AutoRegisterFactory_ctor_CombatMagicCaster_5(FactoryRecord* self, void* factory)
{
    self->AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterArmor, CombatObjectBase>,
                              BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::
        AutoRegisterFactory();

    void* saved = self;
    void* result = BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement(self);

    BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(static_cast<char*>(result) + 8, factory, &saved);

    return self;
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_65

// @f4 0x141064860
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_66 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMagicCasterBoundItem;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterBoundItem, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_66

// @f4 0x1410648b0
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_67 {
// Vtable pointer in .rdata  // src: PDB 1.10.155
extern const unsigned char AutoRegisterFactory_vftable_346[];

// BSTCreateFactoryManager<unsigned int,CombatObjectBase,512>  // src: PDB 1.10.155
struct FactoryManager
{
    void* singletonData;     // +0
    char factories[1];       // +8 scatter table
};

// AutoRegisterFactory<BSTDerivedCreator<...>,...>  // src: PDB 1.10.155
struct AutoRegisterFactory
{
    void* vftable;           // +0
};

extern "C" FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement(void);  // src: PDB 1.10.155 - QInstance
extern "C" void BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(void* table, uint32_t* id, AutoRegisterFactory** outCreator); // src: PDB 1.10.155 - SetAtImpl

// AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterChameleon,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterFactory  // src: PDB 1.10.155
AutoRegisterFactory* AutoRegisterFactory_ctor_CombatMagicCaster_6(AutoRegisterFactory* thisObj, uint32_t* aIdentifier)
{
    thisObj->vftable = (void*)&AutoRegisterFactory_vftable_346;
    AutoRegisterFactory* registeredCreator = thisObj;

    FactoryManager* instance = BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
    BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(&instance->factories, aIdentifier, &registeredCreator);

    return thisObj;
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_67

// @f4 0x141064900
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_68 {
// Vtable pointer in .rdata  // src: PDB 1.10.155
extern const unsigned char AutoRegisterFactory_vftable_331[];

// BSTCreateFactoryManager<unsigned int,CombatObjectBase,512>  // src: PDB 1.10.155
struct FactoryManager
{
    void* singletonData;     // +0
    char factories[1];       // +8 scatter table
};

// AutoRegisterFactory<BSTDerivedCreator<...>,...>  // src: PDB 1.10.155
struct AutoRegisterFactory
{
    void* vftable;           // +0
};

extern "C" FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement(void);  // src: PDB 1.10.155 - QInstance
extern "C" void BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(void* table, uint32_t* id, AutoRegisterFactory** outCreator); // src: PDB 1.10.155 - SetAtImpl

// AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterCloak,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterFactory  // src: PDB 1.10.155
AutoRegisterFactory* AutoRegisterFactory_ctor_CombatMagicCaster_7(AutoRegisterFactory* thisObj, uint32_t* aIdentifier)
{
    thisObj->vftable = (void*)&AutoRegisterFactory_vftable_331;
    AutoRegisterFactory* registeredCreator = thisObj;

    FactoryManager* instance = BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
    BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(&instance->factories, aIdentifier, &registeredCreator);

    return thisObj;
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_68

// @f4 0x141064950
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_69 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMagicCasterDisarm;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterDisarm, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_69

// @f4 0x1410649a0
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_70 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMagicCasterInvisibility;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterInvisibility, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_70

// @f4 0x1410649f0
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_71 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMagicCasterLight;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterLight, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_71

// @f4 0x141064a40
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_72 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMagicCasterOffensive;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterOffensive, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_72

// @f4 0x141064a90
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_73 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMagicCasterParalyze;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterParalyze, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_73

// @f4 0x141064ae0
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_74 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMagicCasterReanimate;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterReanimate, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_74

// @f4 0x141064b30
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_75 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMagicCasterRestore;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterRestore, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_75

// @f4 0x141064b80
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_76 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMagicCasterScript;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterScript, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_76

// @f4 0x141064bd0
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_77 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMagicCasterStagger;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterStagger, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_77

// @f4 0x141064c20
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_78 {
// Factory registration record for CombatMagicCasterSummon objects.
// The vtable pointer sits at offset 0; the registry table is reached through BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement.
struct AutoRegisterFactoryCombatMagicCasterSummon {
    void* vtable;
};

struct CombatFactoryRegistry {
    void* reserved;
    void* table;
};

struct BSFixedString;

extern char AutoRegisterFactory_vftable_317[];

CombatFactoryRegistry* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement(AutoRegisterFactoryCombatMagicCasterSummon* self);
void BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(void* table, BSFixedString* name, AutoRegisterFactoryCombatMagicCasterSummon** owner);

AutoRegisterFactoryCombatMagicCasterSummon* AutoRegisterFactory_ctor_CombatMagicCaster_8(AutoRegisterFactoryCombatMagicCasterSummon* self,
                                                           BSFixedString* name)
{
    self->vtable = AutoRegisterFactory_vftable_317;
    AutoRegisterFactoryCombatMagicCasterSummon* owner = self;
    CombatFactoryRegistry* registry = BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement(self);
    BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(&registry->table, name, &owner);
    return self;
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_78

// @f4 0x141064c70
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_79 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMagicCasterTargetEffect;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterTargetEffect, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_79

// @f4 0x141064cc0
namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_80 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMagicCasterWard;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterWard, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMagicCaster_80

// @f4 0x141065360
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor_CombatInventoryItem(void* item, const void* other) throw();

class MagicItem;
class TESForm;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor_CombatInventoryItem(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    void* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    void* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class CombatMagicCasterArmor;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster

// @f4 0x1410653c0
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_2 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void CombatInventoryItemMagic_ctor_TESForm_float(ConstructedObject* object);

extern const char CombatInventoryItemMagicT_vftable_45;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* CombatInventoryItemMagicT_ctor_CombatMagicCaster(ConstructedObject* object)
{
    CombatInventoryItemMagic_ctor_TESForm_float(object);
    object->vtable = &CombatInventoryItemMagicT_vftable_45;
    return object;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_2

// @f4 0x141065460
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_4 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor_CombatInventoryItem(void* item, const void* other) throw();

class MagicItem;
class TESForm;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor_CombatInventoryItem(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    void* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    void* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class CombatMagicCasterBoundItem;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterBoundItem>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_4

// @f4 0x1410654c0
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_5 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_41[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatMagicCaster_3();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm_float(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatMagicCaster_3()
{
    CombatInventoryItemMagic_ctor_TESForm_float(this);
    vftable = CombatInventoryItemMagicT_vftable_41;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_5

// @f4 0x141065560
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_7 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor_CombatInventoryItem(void* item, const void* other) throw();

class MagicItem;
class TESForm;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor_CombatInventoryItem(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    void* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    void* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class CombatMagicCasterChameleon;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_7

// @f4 0x1410655c0
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_8 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_37[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatMagicCaster_5();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm_float(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatMagicCaster_5()
{
    CombatInventoryItemMagic_ctor_TESForm_float(this);
    vftable = CombatInventoryItemMagicT_vftable_37;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_8

// @f4 0x141065660
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_10 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor_CombatInventoryItem(void* item, const void* other) throw();

class MagicItem;
class TESForm;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor_CombatInventoryItem(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    void* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    void* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class CombatMagicCasterCloak;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_10

// @f4 0x1410656c0
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_11 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_25[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatMagicCaster_7();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm_float(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatMagicCaster_7()
{
    CombatInventoryItemMagic_ctor_TESForm_float(this);
    vftable = CombatInventoryItemMagicT_vftable_25;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_11

// @f4 0x141065760
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_13 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor_CombatInventoryItem(void* item, const void* other) throw();

class MagicItem;
class TESForm;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor_CombatInventoryItem(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    void* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    void* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class CombatMagicCasterDisarm;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_13

// @f4 0x1410657c0
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_14 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_21[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatMagicCaster_9();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm_float(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatMagicCaster_9()
{
    CombatInventoryItemMagic_ctor_TESForm_float(this);
    vftable = CombatInventoryItemMagicT_vftable_21;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_14

// @f4 0x141065860
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_16 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor_CombatInventoryItem(void* item, const void* other) throw();

class MagicItem;
class TESForm;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor_CombatInventoryItem(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    void* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    void* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class CombatMagicCasterInvisibility;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_16

// @f4 0x1410658c0
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_17 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_33[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatMagicCaster_11();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm_float(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatMagicCaster_11()
{
    CombatInventoryItemMagic_ctor_TESForm_float(this);
    vftable = CombatInventoryItemMagicT_vftable_33;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_17

// @f4 0x141065960
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_19 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor_CombatInventoryItem(void* item, const void* other) throw();

class MagicItem;
class TESForm;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor_CombatInventoryItem(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    void* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    void* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class CombatMagicCasterLight;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_19

// @f4 0x1410659c0
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_20 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_29[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatMagicCaster_13();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm_float(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatMagicCaster_13()
{
    CombatInventoryItemMagic_ctor_TESForm_float(this);
    vftable = CombatInventoryItemMagicT_vftable_29;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_20

// @f4 0x141065a60
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_22 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor_CombatInventoryItem(void* item, const void* other) throw();

class MagicItem;
class TESForm;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor_CombatInventoryItem(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    void* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    void* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class CombatMagicCasterOffensive;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_22

// @f4 0x141065ac0
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_23 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatMagicCaster_15();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm_float(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatMagicCaster_15()
{
    CombatInventoryItemMagic_ctor_TESForm_float(this);
    vftable = CombatInventoryItemMagicT_vftable;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_23

// @f4 0x141065b60
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_25 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor_CombatInventoryItem(void* item, const void* other) throw();

class MagicItem;
class TESForm;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor_CombatInventoryItem(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    void* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    void* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class CombatMagicCasterParalyze;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_25

// @f4 0x141065bc0
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_26 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_57[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatMagicCaster_17();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm_float(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatMagicCaster_17()
{
    CombatInventoryItemMagic_ctor_TESForm_float(this);
    vftable = CombatInventoryItemMagicT_vftable_57;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_26

// @f4 0x141065c60
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_28 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor_CombatInventoryItem(void* item, const void* other) throw();

class MagicItem;
class TESForm;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor_CombatInventoryItem(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    void* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    void* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class CombatMagicCasterReanimate;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_28

// @f4 0x141065cc0
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_29 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_53[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatMagicCaster_19();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm_float(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatMagicCaster_19()
{
    CombatInventoryItemMagic_ctor_TESForm_float(this);
    vftable = CombatInventoryItemMagicT_vftable_53;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_29

// @f4 0x141065d60
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_31 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor_CombatInventoryItem(void* item, const void* other) throw();

class MagicItem;
class TESForm;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor_CombatInventoryItem(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    void* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    void* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class CombatMagicCasterRestore;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterRestore>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_31

// @f4 0x141065dc0
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_32 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_9[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatMagicCaster_21();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm_float(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatMagicCaster_21()
{
    CombatInventoryItemMagic_ctor_TESForm_float(this);
    vftable = CombatInventoryItemMagicT_vftable_9;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_32

// @f4 0x141065e60
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_34 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor_CombatInventoryItem(void* item, const void* other) throw();

class MagicItem;
class TESForm;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor_CombatInventoryItem(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    void* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    void* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class CombatMagicCasterScript;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_34

// @f4 0x141065ec0
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_35 {
struct ItemForm;
struct CombatInventoryItemMagic
{
    const void* const* dispatch;

    CombatInventoryItemMagic* CombatInventoryItemMagicT_ctor_CombatMagicCaster_23(ItemForm* form, float score);
};

extern const void* const CombatInventoryItemMagicT_vftable_61[];
CombatInventoryItemMagic* CombatInventoryItemMagic_ctor_TESForm_float(CombatInventoryItemMagic* item, ItemForm* form, float score);

CombatInventoryItemMagic* CombatInventoryItemMagic::CombatInventoryItemMagicT_ctor_CombatMagicCaster_23(ItemForm* form, float score)
{
    CombatInventoryItemMagic_ctor_TESForm_float(this, form, score);
    dispatch = CombatInventoryItemMagicT_vftable_61;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_35

// @f4 0x141065f60
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_37 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor_CombatInventoryItem(void* item, const void* other) throw();

class MagicItem;
class TESForm;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor_CombatInventoryItem(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    void* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    void* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class CombatMagicCasterStagger;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_37

// @f4 0x141065fc0
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_38 {
class TESForm;

extern const void* CombatInventoryItemMagicT_vftable_17[];

struct CombatInventoryItemMagicStagger;

void CombatInventoryItemMagic_ctor_TESForm_float(CombatInventoryItemMagicStagger* item, TESForm* form, float value);

struct CombatInventoryItemMagicStagger {
    const void* const* vtable;

    CombatInventoryItemMagicStagger* CombatInventoryItemMagicT_ctor_CombatMagicCaster_25(TESForm* form, float value);
};

// Constructs the magic inventory item base from the form and value, then installs the
// CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger> vtable.
CombatInventoryItemMagicStagger* CombatInventoryItemMagicStagger::CombatInventoryItemMagicT_ctor_CombatMagicCaster_25(TESForm* form, float value)
{
    CombatInventoryItemMagic_ctor_TESForm_float(this, form, value);
    vtable = CombatInventoryItemMagicT_vftable_17;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_38

// @f4 0x141066060
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_40 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor_CombatInventoryItem(void* item, const void* other) throw();

class MagicItem;
class TESForm;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor_CombatInventoryItem(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    void* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    void* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class CombatMagicCasterSummon;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_40

// @f4 0x1410660c0
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_41 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_13[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatMagicCaster_27();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm_float(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatMagicCaster_27()
{
    CombatInventoryItemMagic_ctor_TESForm_float(this);
    vftable = CombatInventoryItemMagicT_vftable_13;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_41

// @f4 0x141066160
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_43 {
// Two-phase vtable via the DAT address form (claim 155/178/192 rule).
extern char CombatInventoryItemMagic_vftable;      // ??_7CombatInventoryItemMagic@@6B@
extern char CombatInventoryItemMagicT_vftable_49;      // ??_7?$CombatInventoryItemMagicT@...TargetEffect@@@@6B@

extern void CombatInventoryItem_ctor_CombatInventoryItem(void*, void*);

// Source of the five-field tail copy: same pack(4) layout as the target.
#pragma pack(push, 4)
struct Src194 {
    char pad1[0x38];        // Q4 debt (0x00-0x37)
    uint64_t f38;           // +0x38
    uint32_t f40;           // +0x40
    uint32_t f44;           // +0x44
    uint32_t f48;           // +0x48
    uint64_t f4c;           // +0x4c unaligned qword (pack 4)
};

// Stand-in (Q5 flagged until include/ has the class): explicit vtbl member,
// manual stores because CombatInventoryItemMagicT_ctor_CombatMagicCaster_29 is not a name-matched ctor (claim 174).
struct Cls {
    void* vtbl;             // +0x00 (VT1, then overwritten with VT2)
    char pad1[0x30];        // Q4 debt (0x08-0x37)
    uint64_t f38;           // +0x38
    uint32_t f40;           // +0x40
    uint32_t f44;           // +0x44
    uint32_t f48;           // +0x48
    uint64_t f4c;           // +0x4c unaligned qword (pack 4)

    Cls* CombatInventoryItemMagicT_ctor_CombatMagicCaster_29(Src194* src);
};
#pragma pack(pop)

Cls* Cls::CombatInventoryItemMagicT_ctor_CombatMagicCaster_29(Src194* src)
{
    CombatInventoryItem_ctor_CombatInventoryItem(this, src);
    vtbl = &CombatInventoryItemMagic_vftable;
    f38 = src->f38;
    f40 = src->f40;
    f44 = src->f44;
    f48 = src->f48;
    f4c = src->f4c;
    vtbl = &CombatInventoryItemMagicT_vftable_49;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_43

// @f4 0x1410661c0
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_44 {
extern "C" void CombatInventoryItemMagic_ctor_TESForm_float(void* a1);

class CombatInventoryItemMagic {};
class CombatMagicCasterTargetEffect {};

template<class A, class B>
class CombatInventoryItemMagicT {
public:
    CombatInventoryItemMagicT() {}
    virtual void FUN_vtable_anchor() {}
};

typedef CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect> ItemT;

ItemT* CombatInventoryItemMagicT_ctor_CombatMagicCaster_30(ItemT* self)
{
    CombatInventoryItemMagic_ctor_TESForm_float(self);
    self->CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect>::CombatInventoryItemMagicT();
    return self;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_44

// @f4 0x141066260
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_46 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor_CombatInventoryItem(void* item, const void* other) throw();

class MagicItem;
class TESForm;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor_CombatInventoryItem(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    void* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    void* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class CombatMagicCasterWard;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_46

// @f4 0x1410662c0
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_47 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_5[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatMagicCaster_32();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm_float(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatMagicCaster_32()
{
    CombatInventoryItemMagic_ctor_TESForm_float(this);
    vftable = CombatInventoryItemMagicT_vftable_5;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_47

// @f4 0x1410662f0
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_48 {
struct ItemForm;
struct ItemInstanceData;

struct ObjectInstance
{
    ItemForm* form;
    ItemInstanceData* data;
};

struct CastTiming
{
    float elapsed;
    float remaining;

    CastTiming() : elapsed(0.0f), remaining(0.0f) {}
};

struct InventorySelection
{
    uint32_t flags;
    float score;
    void* selectedTarget;
    uint32_t state;

    InventorySelection() : score(0.0f), selectedTarget(0), state(0) {}
};

struct WardInventoryItem
{
    const void* dispatch;
    uint32_t references;
    ObjectInstance instance;
    InventorySelection selection;
    uint8_t magicItemState[0x14];
    CastTiming timing;

    WardInventoryItem* CombatInventoryItemMagicT_ctor_CombatMagicCaster_33();
};

extern const void* const NiRefObject_vftable[];
extern const void* const CombatInventoryItem_vftable[];
extern const void* const CombatInventoryItemMagicT_vftable_5[];
extern long NiRefObject_ms_uiObjects;

ObjectInstance* BGSObjectInstance_ctor_TESForm_TBO_InstanceData(ObjectInstance* instance, ItemForm* form, ItemInstanceData* data);

WardInventoryItem* WardInventoryItem::CombatInventoryItemMagicT_ctor_CombatMagicCaster_33()
{
    dispatch = NiRefObject_vftable;
    references = 0;
    _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    dispatch = CombatInventoryItem_vftable;
    BGSObjectInstance_ctor_TESForm_TBO_InstanceData(&instance, 0, 0);
    selection.InventorySelection::InventorySelection();
    timing.CastTiming::CastTiming();
    dispatch = CombatInventoryItemMagicT_vftable_5;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_48

// @f4 0x141066360
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_49 {
struct MagicItem;
struct InventoryRecord;
struct InventoryExtraData;

struct CombatInventoryItem
{
    const void* vtable;
    int32_t references;
    InventoryRecord* item;
    InventoryExtraData* extraData;
    uint32_t count;
    uint32_t flags;
    void* equippedInstance;
    uint64_t instanceState;
};

struct MagicUseState
{
    uint32_t flags;
    uint32_t useCount;
};

struct CombatInventoryItemMagic
{
    CombatInventoryItem inventoryItem;
    MagicItem* magic;
    uint32_t category;
    uint32_t castingState;
    uint32_t effectState;
    MagicUseState use;
};

extern const void* CombatInventoryItemMagic_vftable[];
extern const void* CombatInventoryItemMagicT_vftable_47[];
CombatInventoryItem* CombatInventoryItem_ctor_CombatInventoryItem(CombatInventoryItem* item, const CombatInventoryItem* source);

CombatInventoryItemMagic* CombatInventoryItemMagicT_ctor_CombatMagicCaster_34(CombatInventoryItemMagic* item, const CombatInventoryItemMagic* source)
{
    CombatInventoryItem_ctor_CombatInventoryItem(&item->inventoryItem, &source->inventoryItem);
    item->inventoryItem.vtable = CombatInventoryItemMagic_vftable;
    item->magic = source->magic;
    item->category = source->category;
    item->castingState = source->castingState;
    item->effectState = source->effectState;
    item->use = source->use;
    item->inventoryItem.vtable = CombatInventoryItemMagicT_vftable_47;
    return item;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_49

// @f4 0x1410663c0
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_50 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_47[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatMagicCaster_35();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm_float(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatMagicCaster_35()
{
    CombatInventoryItemMagic_ctor_TESForm_float(this);
    vftable = CombatInventoryItemMagicT_vftable_47;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_50

// @f4 0x141066460
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_52 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor_CombatInventoryItem(void* item, const void* other) throw();

class MagicItem;
class TESForm;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor_CombatInventoryItem(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    void* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    void* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemPotion : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemPotion();
};

class CombatMagicCasterBoundItem;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_52

// @f4 0x1410664c0
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_53 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_43[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatMagicCaster_37();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm_float(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatMagicCaster_37()
{
    CombatInventoryItemMagic_ctor_TESForm_float(this);
    vftable = CombatInventoryItemMagicT_vftable_43;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_53

// @f4 0x141066560
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_55 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor_CombatInventoryItem(void* item, const void* other) throw();

class MagicItem;
class TESForm;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor_CombatInventoryItem(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    void* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    void* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemPotion : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemPotion();
};

class CombatMagicCasterChameleon;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_55

// @f4 0x1410665c0
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_56 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_39[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatMagicCaster_39();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm_float(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatMagicCaster_39()
{
    CombatInventoryItemMagic_ctor_TESForm_float(this);
    vftable = CombatInventoryItemMagicT_vftable_39;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_56

// @f4 0x141066660
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_58 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor_CombatInventoryItem(void* item, const void* other) throw();

class MagicItem;
class TESForm;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor_CombatInventoryItem(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    void* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    void* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemPotion : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemPotion();
};

class CombatMagicCasterCloak;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterCloak>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_58

// @f4 0x1410666c0
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_59 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_27[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatMagicCaster_41();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm_float(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatMagicCaster_41()
{
    CombatInventoryItemMagic_ctor_TESForm_float(this);
    vftable = CombatInventoryItemMagicT_vftable_27;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_59

// @f4 0x141066760
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_61 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor_CombatInventoryItem(void* item, const void* other) throw();

class MagicItem;
class TESForm;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor_CombatInventoryItem(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    void* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    void* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemPotion : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemPotion();
};

class CombatMagicCasterDisarm;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_61

// @f4 0x1410667c0
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_62 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_23[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatMagicCaster_43();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm_float(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatMagicCaster_43()
{
    CombatInventoryItemMagic_ctor_TESForm_float(this);
    vftable = CombatInventoryItemMagicT_vftable_23;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_62

// @f4 0x141066860
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_64 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor_CombatInventoryItem(void* item, const void* other) throw();

class MagicItem;
class TESForm;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor_CombatInventoryItem(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    void* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    void* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemPotion : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemPotion();
};

class CombatMagicCasterInvisibility;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterInvisibility>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_64

// @f4 0x1410668c0
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_65 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_35[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatMagicCaster_45();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm_float(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatMagicCaster_45()
{
    CombatInventoryItemMagic_ctor_TESForm_float(this);
    vftable = CombatInventoryItemMagicT_vftable_35;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_65

// @f4 0x141066960
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_67 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor_CombatInventoryItem(void* item, const void* other) throw();

class MagicItem;
class TESForm;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor_CombatInventoryItem(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    void* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    void* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemPotion : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemPotion();
};

class CombatMagicCasterLight;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_67

// @f4 0x1410669c0
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_68 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_31[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatMagicCaster_47();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm_float(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatMagicCaster_47()
{
    CombatInventoryItemMagic_ctor_TESForm_float(this);
    vftable = CombatInventoryItemMagicT_vftable_31;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_68

// @f4 0x141066a60
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_70 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor_CombatInventoryItem(void* item, const void* other) throw();

class MagicItem;
class TESForm;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor_CombatInventoryItem(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    void* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    void* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemPotion : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemPotion();
};

class CombatMagicCasterOffensive;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterOffensive>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_70

// @f4 0x141066ac0
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_71 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_3[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatMagicCaster_49();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm_float(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatMagicCaster_49()
{
    CombatInventoryItemMagic_ctor_TESForm_float(this);
    vftable = CombatInventoryItemMagicT_vftable_3;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_71

// @f4 0x141066b60
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_73 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor_CombatInventoryItem(void* item, const void* other) throw();

class MagicItem;
class TESForm;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor_CombatInventoryItem(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    void* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    void* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemPotion : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemPotion();
};

class CombatMagicCasterParalyze;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterParalyze>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_73

// @f4 0x141066bc0
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_74 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_59[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatMagicCaster_51();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm_float(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatMagicCaster_51()
{
    CombatInventoryItemMagic_ctor_TESForm_float(this);
    vftable = CombatInventoryItemMagicT_vftable_59;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_74

// @f4 0x141066c60
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_76 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor_CombatInventoryItem(void* item, const void* other) throw();

class MagicItem;
class TESForm;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor_CombatInventoryItem(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    void* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    void* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemPotion : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemPotion();
};

class CombatMagicCasterReanimate;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_76

// @f4 0x141066cc0
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_77 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_55[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatMagicCaster_53();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm_float(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatMagicCaster_53()
{
    CombatInventoryItemMagic_ctor_TESForm_float(this);
    vftable = CombatInventoryItemMagicT_vftable_55;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_77

// @f4 0x141066d60
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_79 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor_CombatInventoryItem(void* item, const void* other) throw();

class MagicItem;
class TESForm;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor_CombatInventoryItem(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    void* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    void* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemPotion : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemPotion();
};

class CombatMagicCasterRestore;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_79

// @f4 0x141066dc0
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_80 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_11[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatMagicCaster_55();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm_float(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatMagicCaster_55()
{
    CombatInventoryItemMagic_ctor_TESForm_float(this);
    vftable = CombatInventoryItemMagicT_vftable_11;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_80

// @f4 0x141066e60
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_82 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor_CombatInventoryItem(void* item, const void* other) throw();

class MagicItem;
class TESForm;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor_CombatInventoryItem(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    void* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    void* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemPotion : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemPotion();
};

class CombatMagicCasterScript;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_82

// @f4 0x141066ec0
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_83 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_63[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatMagicCaster_57();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm_float(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatMagicCaster_57()
{
    CombatInventoryItemMagic_ctor_TESForm_float(this);
    vftable = CombatInventoryItemMagicT_vftable_63;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_83

// @f4 0x141066ef0
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_84 {
extern long NiRefObject_ms_uiObjects;
extern "C" void BGSObjectInstance_ctor_TESForm_TBO_InstanceData(void* obj, uint32_t a, uint32_t b);

extern void* NiRefObject_vftable[];
extern void* CombatInventoryItem_vftable[];
extern void* CombatInventoryItemMagicT_vftable_63[];

struct MagicItem {
    void** vtable;
    uint32_t refCount;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
    uint64_t unk28;
    uint32_t unk30;
    uint32_t unk34;
    uint64_t unk38;
    uint64_t unk40;
    uint32_t unk48;
    uint32_t unk4c;
    uint32_t unk50;
};

MagicItem* CombatInventoryItemMagicT_ctor_CombatMagicCaster_58(MagicItem* self)
{
    self->vtable = NiRefObject_vftable;
    self->refCount = 0;
    _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    self->vtable = CombatInventoryItem_vftable;
    BGSObjectInstance_ctor_TESForm_TBO_InstanceData(&self->unk10, 0, 0);
    self->unk24 = 0;
    self->unk28 = 0;
    self->unk30 = 0;
    (&self->unk4c)[0] = 0;
    self->unk50 = 0;
    (&self->vtable)[0] = CombatInventoryItemMagicT_vftable_63;
    return self;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_84

// @f4 0x141066f60
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_85 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor_CombatInventoryItem(void* item, const void* other) throw();

class MagicItem;
class TESForm;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor_CombatInventoryItem(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    void* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    void* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemPotion : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemPotion();
};

class CombatMagicCasterStagger;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_85

// @f4 0x141066fc0
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_86 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_19[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatMagicCaster_59();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm_float(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatMagicCaster_59()
{
    CombatInventoryItemMagic_ctor_TESForm_float(this);
    vftable = CombatInventoryItemMagicT_vftable_19;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_86

// @f4 0x141067060
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_88 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor_CombatInventoryItem(void* item, const void* other) throw();

class MagicItem;
class TESForm;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor_CombatInventoryItem(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    void* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    void* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemPotion : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemPotion();
};

class CombatMagicCasterSummon;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterSummon>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_88

// @f4 0x1410670c0
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_89 {
struct Potion;

struct SummonPotionItem
{
    const void* vtable;
};

extern const void* CombatInventoryItemMagicT_vftable_15[];
void CombatInventoryItemMagic_ctor_TESForm_float(SummonPotionItem* item, Potion* potion, float score);

SummonPotionItem* CombatInventoryItemMagicT_ctor_CombatMagicCaster_61(SummonPotionItem* item, Potion* potion, float score)
{
    CombatInventoryItemMagic_ctor_TESForm_float(item, potion, score);
    item->vtable = CombatInventoryItemMagicT_vftable_15;
    return item;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_89

// @f4 0x141067160
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_91 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor_CombatInventoryItem(void* item, const void* other) throw();

class MagicItem;
class TESForm;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor_CombatInventoryItem(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    void* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    void* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemPotion : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemPotion();
};

class CombatMagicCasterTargetEffect;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_91

// @f4 0x1410671c0
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_92 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_51[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatMagicCaster_63();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm_float(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatMagicCaster_63()
{
    CombatInventoryItemMagic_ctor_TESForm_float(this);
    vftable = CombatInventoryItemMagicT_vftable_51;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_92

// @f4 0x141067260
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_94 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor_CombatInventoryItem(void* item, const void* other) throw();

class MagicItem;
class TESForm;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor_CombatInventoryItem(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    void* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    void* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemPotion : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemPotion();
};

class CombatMagicCasterWard;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_94

// @f4 0x1410672c0
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_95 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_7[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatMagicCaster_65();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm_float(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatMagicCaster_65()
{
    CombatInventoryItemMagic_ctor_TESForm_float(this);
    vftable = CombatInventoryItemMagicT_vftable_7;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_95

// @f4 0x141067360
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_97 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor_CombatInventoryItem(void* item, const void* other) throw();

class MagicItem;
class TESForm;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor_CombatInventoryItem(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    void* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    void* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemScroll : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemScroll();
};

class CombatMagicCasterArmor;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_97

// @f4 0x1410673c0
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_98 {
// The constructor of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor>:
// builds its base part, then sets its own vtable.  src: RTTI (the vtable it stores)

// The base part. Its out-of-line constructor (0x14104ffe0, which also sets the base's vtable) has no bound name
// yet, so this stand-in only forwards to it.
class __declspec(novtable) Base {
public:
    Base() { CombatInventoryItemMagic_ctor_TESForm_float(); }
    virtual ~Base();

    void CombatInventoryItemMagic_ctor_TESForm_float();  // the base part's constructor body
};

class CombatInventoryItemScroll;    // src: RTTI
class CombatMagicCasterArmor;  // src: RTTI

// src: RTTI (class and template arguments from the vtable's name)
template <class A, class B>
class CombatInventoryItemMagicT : public Base {
public:
    CombatInventoryItemMagicT();
    virtual ~CombatInventoryItemMagicT();
};

template <class A, class B>
CombatInventoryItemMagicT<A, B>::CombatInventoryItemMagicT()
{
}

template CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor>::CombatInventoryItemMagicT();
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_98

// @f4 0x1410673f0
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_99 {
extern long NiRefObject_ms_uiObjects;
extern "C" void BGSObjectInstance_ctor_TESForm_TBO_InstanceData(void* obj, uint32_t a, uint32_t b);

extern void* NiRefObject_vftable[];
extern void* CombatInventoryItem_vftable[];
extern void* CombatInventoryItemMagicT_vftable_48[];

struct MagicItem {
    void** vtable;
    uint32_t refCount;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
    uint64_t unk28;
    uint32_t unk30;
    uint32_t unk34;
    uint64_t unk38;
    uint64_t unk40;
    uint32_t unk48;
    uint32_t unk4c;
    uint32_t unk50;
};

MagicItem* CombatInventoryItemMagicT_ctor_CombatMagicCaster_67(MagicItem* self)
{
    self->vtable = NiRefObject_vftable;
    self->refCount = 0;
    _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    self->vtable = CombatInventoryItem_vftable;
    BGSObjectInstance_ctor_TESForm_TBO_InstanceData(&self->unk10, 0, 0);
    self->unk24 = 0;
    self->unk28 = 0;
    self->unk30 = 0;
    (&self->unk4c)[0] = 0;
    self->unk50 = 0;
    (&self->vtable)[0] = CombatInventoryItemMagicT_vftable_48;
    return self;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_99

// @f4 0x141067460
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_100 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor_CombatInventoryItem(void* item, const void* other) throw();

class MagicItem;
class TESForm;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor_CombatInventoryItem(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    void* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    void* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemScroll : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemScroll();
};

class CombatMagicCasterBoundItem;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterBoundItem>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_100

// @f4 0x1410674c0
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_101 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_44[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatMagicCaster_68();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm_float(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatMagicCaster_68()
{
    CombatInventoryItemMagic_ctor_TESForm_float(this);
    vftable = CombatInventoryItemMagicT_vftable_44;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_101

// @f4 0x141067560
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_103 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor_CombatInventoryItem(void* item, const void* other) throw();

class MagicItem;
class TESForm;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor_CombatInventoryItem(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    void* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    void* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemScroll : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemScroll();
};

class CombatMagicCasterChameleon;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_103

// @f4 0x1410675c0
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_104 {
struct SpellScroll;

struct ChameleonScrollItem
{
    const void* vtable;
};

extern const void* CombatInventoryItemMagicT_vftable_40[];
void CombatInventoryItemMagic_ctor_TESForm_float(ChameleonScrollItem* item, SpellScroll* scroll, float score);

ChameleonScrollItem* CombatInventoryItemMagicT_ctor_CombatMagicCaster_70(ChameleonScrollItem* item, SpellScroll* scroll, float score)
{
    CombatInventoryItemMagic_ctor_TESForm_float(item, scroll, score);
    item->vtable = CombatInventoryItemMagicT_vftable_40;
    return item;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_104

// @f4 0x141067660
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_106 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor_CombatInventoryItem(void* item, const void* other) throw();

class MagicItem;
class TESForm;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor_CombatInventoryItem(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    void* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    void* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemScroll : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemScroll();
};

class CombatMagicCasterCloak;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_106

// @f4 0x1410676c0
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_107 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_28[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatMagicCaster_72();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm_float(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatMagicCaster_72()
{
    CombatInventoryItemMagic_ctor_TESForm_float(this);
    vftable = CombatInventoryItemMagicT_vftable_28;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_107

// @f4 0x1410676f0
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_108 {
struct ItemForm;
struct ItemInstanceData;

struct ObjectInstance
{
    ItemForm* form;
    ItemInstanceData* data;
};

struct CloakTiming
{
    float elapsed;
    float remaining;

    CloakTiming() : elapsed(0.0f), remaining(0.0f) {}
};

struct InventorySelection
{
    uint32_t flags;
    float score;
    void* selectedTarget;
    uint32_t state;

    InventorySelection() : score(0.0f), selectedTarget(nullptr), state(0) {}
};

struct CloakScrollItem
{
    const void* dispatch;
    uint32_t references;
    ObjectInstance instance;
    InventorySelection selection;

    CloakTiming& GetCloakTiming()
    {
        const size_t cloakTimingOffset = 0x4c;
        return *reinterpret_cast<CloakTiming*>(reinterpret_cast<char*>(this) + cloakTimingOffset);
    }

    CloakScrollItem* CombatInventoryItemMagicT_ctor_CombatMagicCaster_73();
};

extern const void* NiRefObject_vftable[];
extern const void* CombatInventoryItem_vftable[];
extern const void* CombatInventoryItemMagicT_vftable_28[];
extern long NiRefObject_ms_uiObjects;
ObjectInstance* BGSObjectInstance_ctor_TESForm_TBO_InstanceData(ObjectInstance* instance, ItemForm* form, ItemInstanceData* data);

CloakScrollItem* CloakScrollItem::CombatInventoryItemMagicT_ctor_CombatMagicCaster_73()
{
    dispatch = NiRefObject_vftable;
    references = 0;
    _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    dispatch = CombatInventoryItem_vftable;
    BGSObjectInstance_ctor_TESForm_TBO_InstanceData(&instance, 0, 0);
    selection.InventorySelection::InventorySelection();
    GetCloakTiming().CloakTiming::CloakTiming();
    dispatch = CombatInventoryItemMagicT_vftable_28;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_108

// @f4 0x141067760
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_109 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor_CombatInventoryItem(void* item, const void* other) throw();

class MagicItem;
class TESForm;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor_CombatInventoryItem(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    void* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    void* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemScroll : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemScroll();
};

class CombatMagicCasterDisarm;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_109

// @f4 0x1410677c0
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_110 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_24[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatMagicCaster_74();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm_float(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatMagicCaster_74()
{
    CombatInventoryItemMagic_ctor_TESForm_float(this);
    vftable = CombatInventoryItemMagicT_vftable_24;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_110

// @f4 0x141067860
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_112 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor_CombatInventoryItem(void* item, const void* other) throw();

class MagicItem;
class TESForm;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor_CombatInventoryItem(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    void* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    void* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemScroll : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemScroll();
};

class CombatMagicCasterInvisibility;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterInvisibility>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_112

// @f4 0x1410678c0
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_113 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_36[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatMagicCaster_76();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm_float(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatMagicCaster_76()
{
    CombatInventoryItemMagic_ctor_TESForm_float(this);
    vftable = CombatInventoryItemMagicT_vftable_36;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_113

// @f4 0x141067960
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_115 {

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// Stand-in for CombatInventoryItem (src: RTTI); its copy constructor is CombatInventoryItem_ctor_CombatInventoryItem.
class CombatInventoryItem_ctor_CombatInventoryItem_
{
public:
    CombatInventoryItem_ctor_CombatInventoryItem_(const CombatInventoryItem_ctor_CombatInventoryItem_& other) throw();
    virtual ~CombatInventoryItem_ctor_CombatInventoryItem_();

    char pad08[0x38 - 0x8];
};

struct CombatMagicPair
{
    uint32_t first;
    uint32_t second;
};

// src: RTTI (vtable ??_7CombatInventoryItemMagic@@6B@)
class CombatInventoryItemMagic : public CombatInventoryItem_ctor_CombatInventoryItem_
{
public:
    virtual ~CombatInventoryItemMagic();

    void* spell;                    // 0x38
    uint32_t value40;               // 0x40
    uint32_t value44;               // 0x44
    uint32_t value48;               // 0x48
    CombatMagicPair pair; // 0x4C
};

// src: RTTI (class name)
class CombatInventoryItemScroll : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemScroll();
};

class CombatMagicCasterLight;

// src: RTTI (vtable ??_7?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterLight@@@@6B@)
template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) throw();
    virtual ~CombatInventoryItemMagicT();
};

// Copy constructor of the light-caster scroll item.
template <>
CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) throw()
    : CombatInventoryItemScroll(other)
{
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_115
