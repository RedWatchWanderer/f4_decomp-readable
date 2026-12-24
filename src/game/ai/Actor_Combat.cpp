// Functions of game/ai/Actor_Combat in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "Actor.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include <stdint.h>
#include "AIProcess.h"
#include "ActorState.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "IPostAnimationChannelUpdateFunctor.h"
#include "MagicTarget.h"
#include "NiPoint3.h"
#include "TESObjectREFR.h"
#include "Setting.h"
#include "TESForm.h"
#include "hkPlanarPrelude.h"

// @f4 0x140dfc920
namespace ns_Actor_Combat_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool Actor_Combat_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_Actor_Combat_lambda_3917b636_operator_call

// @f4 0x140dfc970
namespace ns_Actor_Combat_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Actor_Combat_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_Actor_Combat_lambda_4b841932_operator_call

// @f4 0x140dfc9c0
namespace ns_Bleedout_RegisterSink {
struct Object;
struct Owner;
Owner* Bleedout_QEventSource(Object* object);
void BSTEventSource_Bleedout_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Bleedout_RegisterSink(Object* object)
{
    BSTEventSource_Bleedout_Event_RegisterSink(Bleedout_QEventSource(object), object);
}
}   // namespace ns_Bleedout_RegisterSink

// @f4 0x140dfc9f0
namespace ns_Bleedout_UnregisterSink {
// Returns a manager singleton.
void* Bleedout_QEventSource();
void BSTEventSource_Bleedout_Event_UnregisterSink(void* manager, void* item);

// Hand `item` to the singleton returned by Bleedout_QEventSource.
void Bleedout_UnregisterSink(void* item)
{
    BSTEventSource_Bleedout_Event_UnregisterSink(Bleedout_QEventSource(), item);
}
}   // namespace ns_Bleedout_UnregisterSink

// @f4 0x140dfca20
namespace ns_Bleedout_NotifyOfBleedout {
void* Bleedout_QEventSource();
void BSTEventSource_Bleedout_Event_Notify(void* apThis, void** apValue);

void Bleedout_NotifyOfBleedout(void* apValue)
{
	void* pValue = apValue;
	BSTEventSource_Bleedout_Event_Notify(Bleedout_QEventSource(), &pValue);
}
}   // namespace ns_Bleedout_NotifyOfBleedout

// @f4 0x140dfca50
namespace ns_ContractedDisease_RegisterSink {
struct Object;
struct Owner;
Owner* ContractedDisease_QEventSource(Object* object);
void BSTEventSource_ContractedDisease_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void ContractedDisease_RegisterSink(Object* object)
{
    BSTEventSource_ContractedDisease_Event_RegisterSink(ContractedDisease_QEventSource(object), object);
}
}   // namespace ns_ContractedDisease_RegisterSink

// @f4 0x140dfca80
namespace ns_ContractedDisease_UnregisterSink {
struct Object;
struct Owner;
Owner* ContractedDisease_QEventSource(Object* object);
void BSTEventSource_ContractedDisease_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void ContractedDisease_UnregisterSink(Object* object)
{
    BSTEventSource_ContractedDisease_Event_UnregisterSink(ContractedDisease_QEventSource(object), object);
}
}   // namespace ns_ContractedDisease_UnregisterSink

// @f4 0x140dfcab0
namespace ns_Actor_SetNoBleedoutRecovery {
struct Object
{
    virtual void unk000();
    virtual void unk008();
    virtual void unk010();
    virtual void unk018();
    virtual void unk020();
    virtual void unk028();
    virtual void unk030();
    virtual void unk038();
    virtual void unk040();
    virtual void unk048();
    virtual void unk050();
    virtual void unk058();
    virtual void unk060();
    virtual void unk068();
    virtual void unk070();
    virtual void unk078();
    virtual void unk080();
    virtual void unk088();
    virtual void unk090();
    virtual void unk098();
    virtual void unk0a0();
    virtual void unk0a8();
    virtual void unk0b0();
    virtual void unk0b8();
    virtual void unk0c0();
    virtual void unk0c8();
    virtual void unk0d0();
    virtual void unk0d8();
    virtual void unk0e0();
    virtual void unk0e8();
    virtual void unk0f0();
    virtual void unk0f8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual void unk2b8();
    virtual void unk2c0();
    virtual void unk2c8();
    virtual void unk2d0();
    virtual void unk2d8();
    virtual void unk2e0();
    virtual void unk2e8();
    virtual void unk2f0();
    virtual void unk2f8();
    virtual void unk300();
    virtual void unk308();
    virtual void unk310();
    virtual void unk318();
    virtual void unk320();
    virtual void unk328();
    virtual void unk330();
    virtual void unk338();
    virtual void unk340();
    virtual void unk348();
    virtual void unk350();
    virtual void unk358();
    virtual void unk360();
    virtual void unk368();
    virtual void unk370();
    virtual void unk378();
    virtual void unk380();
    virtual void unk388();
    virtual void unk390();
    virtual void unk398();
    virtual void unk3a0();
    virtual void unk3a8();
    virtual void unk3b0();
    virtual void unk3b8();
    virtual void unk3c0();
    virtual void unk3c8();
    virtual void unk3d0();
    virtual void unk3d8();
    virtual void unk3e0();
    virtual void unk3e8();
    virtual void unk3f0();
    virtual void unk3f8();
    virtual void unk400();
    virtual void unk408();
    virtual void unk410();
    virtual void unk418();
    virtual void unk420();
    virtual void unk428();
    virtual void unk430();
    virtual void unk438();
    virtual void unk440();
    virtual void unk448();
    virtual void unk450();
    virtual void unk458();
    virtual void unk460();
    virtual void unk468();
    virtual void unk470();
    virtual void unk478();
    virtual void unk480();
    virtual void unk488();
    virtual void unk490();
    virtual void unk498();
    virtual void unk4a0();
    virtual void unk4a8();
    virtual void unk4b0();
    virtual void unk4b8();
    virtual void unk4c0();
    virtual void unk4c8();
    virtual void unk4d0();
    virtual void unk4d8();
    virtual void unk4e0();
    virtual void unk4e8();
    virtual void unk4f0();
    virtual void unk4f8();
    virtual void unk500();
    virtual void unk508();
    virtual void unk510();
    virtual void unk518();
    virtual void unk520();
    virtual void unk528();
    virtual void unk530();
    virtual void unk538();
    virtual void unk540();
    virtual void unk548();
    virtual void unk550();
    virtual void unk558();
    virtual void unk560();
    virtual void unk568();
    virtual void unk570();
    virtual void unk578();
    virtual void unk580();
    virtual void unk588();
    virtual void unk590();
    virtual void unk598();
    virtual void unk5a0();
    virtual void unk5a8();
    virtual void unk5b0();
    virtual void unk5b8();
    virtual void unk5c0();
    virtual void unk5c8();
    virtual void unk5d0();
    virtual void unk5d8();
    virtual void unk5e0();
    virtual void unk5e8();
    virtual void unk5f0();
    virtual void unk5f8();
    virtual bool unk600(bool flag);
    virtual void unk608();
    virtual void unk610();
    virtual void unk618();
    virtual void unk620();
    virtual void unk628();
    virtual void unk630();
    virtual void unk638();
    virtual void unk640();
    virtual void unk648();
    virtual void unk650();
    virtual void unk658();
    virtual void unk660();
    virtual void unk668();
    virtual void unk670();
    virtual void unk678();
    virtual void unk680();
    virtual void unk688();
    virtual void unk690();
    virtual void unk698();
    virtual void unk6a0();
    virtual void unk6a8();
    virtual void unk6b0();
    virtual void unk6b8();
    virtual void unk6c0();
    virtual void unk6c8();
    virtual void unk6d0();
    virtual void unk6d8();
    virtual void unk6e0();
    virtual void unk6e8();
    virtual void unk6f0();
    virtual void unk6f8();
    virtual void unk700();
    virtual void unk708();
    virtual void unk710();
    virtual void unk718();
    virtual void unk720();
    virtual void unk728();
    virtual void unk730();
    virtual void unk738();
    virtual void unk740();
    virtual void unk748();
    virtual void unk750();
    virtual void unk758();
    virtual void unk760();
    virtual void unk768();
    virtual void unk770();
    virtual void unk778();
    virtual void unk780();
    virtual void unk788();
    virtual void unk790();
    virtual void unk798();
    virtual void unk7a0();
    virtual void unk7a8();
    virtual void unk7b0();
    virtual void unk7b8();
    virtual void unk7c0();
    virtual void unk7c8();
    virtual void unk7d0();
    virtual void unk7d8();
    virtual void unk7e0();
    virtual void unk7e8();
    virtual bool unk7f0();
};

bool Actor_GetEssential(Object* self, bool flag);
void Actor_RestoreFullHealthAndConditions(Object* self);

void Actor_SetNoBleedoutRecovery(Object* self, uint8_t enable)
{
    uint32_t flags = *(uint32_t*)((uint8_t*)self + 0x43c);
    uint8_t wasSet = (uint8_t)((flags >> 5) & 1);

    if (enable)
        flags |= 0x20;
    else
        flags &= 0xFFFFFFDF;
    *(uint32_t*)((uint8_t*)self + 0x43c) = flags;

    if (wasSet && !enable)
    {
        if (!self->unk7f0())
        {
            if (Actor_GetEssential(self, true))
            {
                if (!self->unk600(false))
                {
                    Actor_RestoreFullHealthAndConditions(self);
                }
            }
        }
    }
}
}   // namespace ns_Actor_SetNoBleedoutRecovery

// @f4 0x140dfcb30
namespace ns_Actor_GetCombatStyle {
class TESCombatStyle;
class ExtraDataList
{
public:
    TESCombatStyle* GetCombatStyle() const;
};

class Actor;
namespace PowerArmor
{
    bool QActorInPowerArmor(const Actor& akActor);
    TESCombatStyle* GetCombatStyle();
}

class TESActorBase
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual TESCombatStyle* GetCombatStyle() const;
};

class CombatProcessData
{
public:
    char pad[0x68];
    TESCombatStyle* pCombatStyle;   // 0x68
};

class AIProcessMiddle
{
public:
    char pad[0x20];
    CombatProcessData* pData;       // 0x20
};

class Actor
{
public:
    TESCombatStyle* GetCombatStyle() const;
    TESActorBase* GetActorBase() const;

    virtual void v0();
    char pad8[0xf8];
    ExtraDataList* spExtraList;      // 0x100
    char pad108[0x1f8];
    AIProcessMiddle* pCurrentProcess;   // 0x300
};

// src: PC_PDB_2019 0x140dfcb30
TESCombatStyle* Actor::GetCombatStyle() const
{
    TESCombatStyle* pStyle = spExtraList->GetCombatStyle();
    if (pStyle)
        return pStyle;
    if (PowerArmor::QActorInPowerArmor(*this))
    {
        pStyle = PowerArmor::GetCombatStyle();
        if (pStyle)
            return pStyle;
    }
    if (pCurrentProcess && pCurrentProcess->pData)
    {
        pStyle = pCurrentProcess->pData->pCombatStyle;
        if (pStyle)
            return pStyle;
    }
    return GetActorBase()->GetCombatStyle();
}
}   // namespace ns_Actor_GetCombatStyle

// @f4 0x140dfcbb0
namespace ns_Actor_SetCombatStyle {
void ExtraDataList_SetCombatStyle(char*);
void CombatController_UpdateCurrentCombatStyle(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Actor_SetCombatStyle(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x100));
    ExtraDataList_SetCombatStyle(value1);
    char* value3 = *reinterpret_cast<char**>(arg0);
    (*reinterpret_cast<void (***)(char*, uint32_t)>(arg0))[13](arg0, 0x80000000);
    char* value5 = *reinterpret_cast<char**>((arg0 + 0x328));
    if (value5 != 0) {
        CombatController_UpdateCurrentCombatStyle(value5);
    }
}
}   // namespace ns_Actor_SetCombatStyle

// @f4 0x140dfcd80
namespace ns_Actor_AttachArrow {
class BGSEquipIndex {
public:
  unsigned int uiIndex;
};

class BSFixedString {
  const char *data;
public:
  BSFixedString(const char *) throw();
  ~BSFixedString() throw();
  unsigned int QLength() const throw();
  const char *QString() const throw();
};

class NiObject {
public:
  NiObject *Clone() throw();
  virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
  virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
  virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
  virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
  virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
  virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
  virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
  virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
  virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
  virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
  virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
  virtual void v44();
};

class NiAVObject : public NiObject {
public:
  virtual void SetAppCulled(bool abAppCulled);
  virtual NiAVObject *GetObjectByName(const BSFixedString &arName);
};

class NiNode : public NiAVObject {};

class TaskQueueInterface {
public:
  void QueueNodeAttach(NiAVObject *__restrict apChildNode, NiNode *__restrict apNewParetNode,
                       bool abFirstAvailable, bool abUpdateProperties) throw();
};
extern TaskQueueInterface *TaskQueueInterface_pInstance;

class TESBoundObject {};
class TESAmmo : public TESBoundObject {
public:
  unsigned char pad00[0x80];
  BSFixedString ShortDesc;
  unsigned char pad88[0x16c - 0x88];
  unsigned char cFlags;
  bool GetPlayable() const { return ((cFlags >> 1) & 1) == 0; }
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  T *pObject;
};
class BipedAnim;
class Actor;

class AIProcess {
public:
  NiNode *GetQuiverBone(const BSTSmartPointer<BipedAnim> &aspBiped) throw();
  NiNode *GetWeaponBone(const Actor &arActor, const BSTSmartPointer<BipedAnim> &aspBiped,
                        BGSEquipIndex aEquipIndex) throw();
};

extern TESAmmo *Actor_GetCurrentAmmo(Actor *self, BGSEquipIndex aEquipIndex) throw();

class TESObjectREFR {
public:
  virtual void v00();
  unsigned int GetInventoryObjectCount(const TESBoundObject *apObject) const throw();
};

class PlayerCharacter {
public:
  static bool IsGodMode() throw();
};
extern Actor *TESObjectREFR_pPlayerRefr;
extern int iMaxArrowsInQuiver_uValue_str;
extern BSFixedString FixedStrings_strArrow0;
extern BSFixedString FixedStrings_strArrow;

extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
class MemoryManager {
protected:
  static void UpdateInitState(char *, unsigned *) throw();
  void Deallocate(void *, bool) throw();
public:
  static __forceinline void Free(void *apMem) {
    if (MemoryManager_Instance_uiinitFence != 2)
      UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer)->Deallocate(apMem, false);
  }
};

class BSString {
public:
  char *pString;
  unsigned short sLen, sMaxLen;
  BSString() : pString(0), sLen(0), sMaxLen(0) {}
};
extern int FormatBSString(BSString *, const char *, ...) throw();

class Actor : public TESObjectREFR {
public:
  unsigned char pad08[0x300 - 8];
  AIProcess *pCurrentProcess;
  virtual void AttachArrow(const BSTSmartPointer<BipedAnim> &aspBiped, BGSEquipIndex aEquipIndex) throw();
};

// src: PC_PDB_2019 0x140dfcd80
void Actor::AttachArrow(const BSTSmartPointer<BipedAnim> &aspBiped, BGSEquipIndex aEquipIndex) {
  NiNode *pQuiverBone = pCurrentProcess->GetQuiverBone(aspBiped);
  NiNode *pWeaponBone = pCurrentProcess->GetWeaponBone(*this, aspBiped, aEquipIndex);
  TESAmmo *pAmmo = Actor_GetCurrentAmmo(this, aEquipIndex);
  if (pQuiverBone && pWeaponBone && pAmmo && pAmmo->GetPlayable() && pAmmo->ShortDesc.QLength()) {
    NiAVObject *pArrow = pQuiverBone->GetObjectByName(FixedStrings_strArrow0);
    if (pArrow) {
      TaskQueueInterface_pInstance->QueueNodeAttach(static_cast<NiAVObject *>(pArrow->Clone()), pWeaponBone, true, false);
      if (this == TESObjectREFR_pPlayerRefr && !PlayerCharacter::IsGodMode() && (pAmmo->cFlags & 4)) {
        unsigned int uiCount = GetInventoryObjectCount(pAmmo);
        if (uiCount != 1) {
          if ((int)uiCount > iMaxArrowsInQuiver_uValue_str)
            return;
          BSString arrowName;
          FormatBSString(&arrowName, "%s%d", FixedStrings_strArrow.QString(), uiCount - 1);
          char *pText = arrowName.pString;
          pArrow = pQuiverBone->GetObjectByName(BSFixedString(pText ? pText : ""));
          if (pText)
            MemoryManager::Free(pText);
        }
        if (pArrow)
          pArrow->SetAppCulled(true);
      }
    }
  }
}
}   // namespace ns_Actor_AttachArrow

// @f4 0x140dfcf70
namespace ns_Actor_DetachArrow {
class BGSEquipIndex {
public:
  unsigned int uiIndex;
};

class BSFixedString {
  const char *data;
public:
  BSFixedString(const char *) throw();
  ~BSFixedString() throw();
  unsigned int QLength() const throw();
  const char *QString() const throw();
};

class NiObject {
public:
  NiObject *Clone() throw();
  virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
  virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
  virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
  virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
  virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
  virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
  virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
  virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
  virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
  virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
  virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
  virtual void v44();
};

class NiAVObject : public NiObject {
public:
  virtual void SetAppCulled(bool abAppCulled);
  virtual NiAVObject *GetObjectByName(const BSFixedString &arName);
};

class NiNode : public NiAVObject {
public:
  unsigned char pad008[0x134 - 8];
  unsigned short usChildCount;
  unsigned short GetChildCount() const { return usChildCount; }
};

class TaskQueueInterface {
public:
  void QueueNodeAttach(NiAVObject *__restrict apChildNode, NiNode *__restrict apNewParetNode,
                       bool abFirstAvailable, bool abUpdateProperties) throw();
  void QueueNodeRemoveAllChildren(NiNode *__restrict apNode) throw();
};
extern TaskQueueInterface *TaskQueueInterface_pInstance;

class TESBoundObject {};
class TESAmmo : public TESBoundObject {
public:
  unsigned char pad00[0x80];
  BSFixedString ShortDesc;
  unsigned char pad88[0x16c - 0x88];
  unsigned char cFlags;
  bool GetPlayable() const { return ((cFlags >> 1) & 1) == 0; }
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  T *pObject;
};
class BipedAnim;
class Actor;

class AIProcess {
public:
  NiNode *GetQuiverBone(const BSTSmartPointer<BipedAnim> &aspBiped) throw();
  NiNode *GetWeaponBone(const Actor &arActor, const BSTSmartPointer<BipedAnim> &aspBiped,
                        BGSEquipIndex aEquipIndex) throw();
};

extern TESAmmo *Actor_GetCurrentAmmo(Actor *self, BGSEquipIndex aEquipIndex) throw();

class TESObjectREFR {
public:
  virtual void v00();
  unsigned int GetInventoryObjectCount(const TESBoundObject *apObject) const throw();
};

class PlayerCharacter {
public:
  static bool IsGodMode() throw();
};
extern Actor *TESObjectREFR_pPlayerRefr;
extern int iMaxArrowsInQuiver_uValue_str;
extern BSFixedString FixedStrings_strArrow0;
extern BSFixedString FixedStrings_strArrow;

extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
class MemoryManager {
protected:
  static void UpdateInitState(char *, unsigned *) throw();
  void Deallocate(void *, bool) throw();
public:
  static __forceinline void Free(void *apMem) {
    if (MemoryManager_Instance_uiinitFence != 2)
      UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer)->Deallocate(apMem, false);
  }
};

class BSString {
public:
  char *pString;
  unsigned short sLen, sMaxLen;
  BSString() : pString(0), sLen(0), sMaxLen(0) {}
};
extern int FormatBSString(BSString *, const char *, ...) throw();

class Actor : public TESObjectREFR {
public:
  unsigned char pad08[0x300 - 8];
  AIProcess *pCurrentProcess;
  virtual void DetachArrow(const BSTSmartPointer<BipedAnim> &aspBiped, BGSEquipIndex aEquipIndex) throw();
};

// src: PC_PDB_2019 0x140dfcf70
void Actor::DetachArrow(const BSTSmartPointer<BipedAnim> &aspBiped, BGSEquipIndex aEquipIndex) {
  NiNode *pQuiverBone = pCurrentProcess->GetQuiverBone(aspBiped);
  TESAmmo *pAmmo = Actor_GetCurrentAmmo(this, aEquipIndex);
  if (pQuiverBone && pAmmo) {
    NiAVObject *pArrow = pQuiverBone->GetObjectByName(FixedStrings_strArrow0);
    if (pArrow && this == TESObjectREFR_pPlayerRefr && !PlayerCharacter::IsGodMode() && (pAmmo->cFlags & 4)) {
      unsigned int uiCount = GetInventoryObjectCount(pAmmo);
      if (uiCount != 1) {
        if ((int)uiCount > iMaxArrowsInQuiver_uValue_str)
          goto weapon;
        BSString arrowName;
        FormatBSString(&arrowName, "%s%d", FixedStrings_strArrow.QString(), uiCount - 1);
        char *pText = arrowName.pString;
        pArrow = pQuiverBone->GetObjectByName(BSFixedString(pText ? pText : ""));
        if (pText)
          MemoryManager::Free(pText);
      }
      if (pArrow)
        pArrow->SetAppCulled(false);
    }
  }
weapon:
  NiNode *pWeaponBone = pCurrentProcess->GetWeaponBone(*this, aspBiped, aEquipIndex);
  if (pWeaponBone && pWeaponBone->GetChildCount())
    TaskQueueInterface_pInstance->QueueNodeRemoveAllChildren(pWeaponBone);
}
}   // namespace ns_Actor_DetachArrow

// @f4 0x140dfd140
namespace ns_Actor_AdjustArrowsInQuiver {
// Heap-backed formatted string filled by FormatBSString.
class BSString {
public:
    BSString() : data(0), length(0), capacity(0) {}
    char* data;
    uint16_t length;
    uint16_t capacity;
};

// Interned string handle.
struct StringHandle {
    const char* value;
};

// Scene graph object; only the two virtuals used here are named.
class SceneNode {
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
    virtual void SetHidden(bool hidden);
    virtual SceneNode* FindByName(const StringHandle& name);
};

struct ModelEntry;
struct ModelOwner;

struct ModelRoot {
    void* unk00;
    void* resources;
    void* GetResources() const { return resources; }
};

struct ModelHolder {
    ModelRoot* root;
};

extern int iMaxArrowsInQuiver_uValue_str;
extern StringHandle FixedStrings_strArrow;
extern StringHandle FixedStrings_strArrowQuiver;
extern StringHandle FixedStrings_strArrow0;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

int FormatBSString(BSString* string, const char* format, ...);
ModelEntry* Actor_GetCurrentAmmo(ModelOwner* owner, int index);
int TESObjectREFR_GetInventoryObjectCount(ModelOwner* owner, ModelEntry* entry);
SceneNode* BSUtilities_GetObjectByName(void* resources, StringHandle* name, bool first, bool second);
const char* BSFixedString_QString(StringHandle* name);
StringHandle* BSFixedString_ctor_char(StringHandle* out, const char* text);
void BSFixedString_dtor(StringHandle* handle);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Shows the base part of an entry's model and the numbered parts below the entry's count, hiding the rest.
void Actor_AdjustArrowsInQuiver(ModelOwner* owner, ModelHolder* holder, int index, SceneNode* node)
{
    ModelEntry* entry = Actor_GetCurrentAmmo(owner, index);
    if (!entry || (*((uint8_t*)entry + 0x16c) & 4) == 0)
        return;
    int count = TESObjectREFR_GetInventoryObjectCount(owner, entry);
    SceneNode* root = node ? node : BSUtilities_GetObjectByName(holder->root->GetResources(), &FixedStrings_strArrowQuiver, true, true);
    if (!root)
        return;
    SceneNode* base = root->FindByName(FixedStrings_strArrow0);
    if (base)
        base->SetHidden(false);
    for (int i = 1; i < iMaxArrowsInQuiver_uValue_str; i++) {
        BSString name;
        FormatBSString(&name, "%s%d", BSFixedString_QString(&FixedStrings_strArrow), i);
        StringHandle handle;
        char* buffer = name.data;
        const char* text = buffer ? buffer : "";
        SceneNode* part = root->FindByName(*BSFixedString_ctor_char(&handle, text));
        BSFixedString_dtor(&handle);
        if (part)
            part->SetHidden(i >= count);
        if (buffer) {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, buffer, 0);
            name.data = 0;
        }
    }
}
}   // namespace ns_Actor_AdjustArrowsInQuiver

// @f4 0x140dfd2e0
namespace ns_Actor_InterruptAttack {
extern void Actor_ForEachAttackState_lambda_7ef71a16(void*, void*);

// Stand-in (Q5 flagged until include/ has the class).
struct Cls {
    char pad1[0x300];       // Q4 debt (0x00-0x2ff)
    void* f300;             // +0x300
};

void Actor_InterruptAttack(Cls* p1)
{
    if (p1->f300) {
        Cls* v = p1;
        Actor_ForEachAttackState_lambda_7ef71a16(p1, &v);
    }
}
}   // namespace ns_Actor_InterruptAttack

// @f4 0x140dfe140
namespace ns_Actor_IsInCombatantFaction {
template <class T>
inline const T& FieldAt(const void* object, size_t offset)
{
    return *reinterpret_cast<const T*>(static_cast<const char*>(object) + offset);
}

class CachedValues
{
public:
    bool Value(unsigned bit) const { return ((FieldAt<uint32_t>(this, 0x28) >> bit) & 1) != 0; }
    bool IsDirty(unsigned bit) const { return ((FieldAt<uint32_t>(this, 0x2c) >> bit) & 1) == 0; }
};

class AIProcess
{
public:
    const CachedValues* Cache() const { return FieldAt<CachedValues*>(this, 0x58); }
};

class Actor
{
public:
    bool IsInCombatantFaction() const;
};

// src: PC_PDB_2019 0x140dfe140
bool Actor::IsInCombatantFaction() const
{
    const AIProcess* process = FieldAt<AIProcess*>(this, 0x300);
    const CachedValues* cache = process ? process->Cache() : 0;
    bool result = false;
    if (!cache || cache->IsDirty(27)) {
        typedef bool (*ConditionQuery)(const Actor*);
        const ConditionQuery* vtable = FieldAt<const ConditionQuery*>(this, 0);
        const unsigned calculateCachedOwnerIsInCombatantFaction = 0x788 / sizeof(ConditionQuery);
        result = vtable[calculateCachedOwnerIsInCombatantFaction](this);
    } else {
        result = cache->Value(3);
    }
    return result;
}
}   // namespace ns_Actor_IsInCombatantFaction

// @f4 0x140dfe470
namespace ns_Actor_IsInCombatWithGuard {
void CombatGroup_IsInCombatWithGuard(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Actor_IsInCombatWithGuard(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* result2 = (*reinterpret_cast<char* (***)(char*)>(arg0))[242](arg0);
    if (result2 != 0) {
        CombatGroup_IsInCombatWithGuard(result2);
    }
}
}   // namespace ns_Actor_IsInCombatWithGuard

// @f4 0x140dfe4a0
namespace ns_Actor_GetCombatGroup {
// The part's value at +0x40.  src: reasoned name
struct Part {
    char unknown000[0x40];
    void* value;
};

// An object with an optional part at +0x328.  src: reasoned name
struct Owner {
    char unknown000[0x328];
    Part* part;

    void* Actor_GetCombatGroup() const;
};

// The part's value, or null when there is no part.
void* Owner::Actor_GetCombatGroup() const
{
    return part ? part->value : 0;
}
}   // namespace ns_Actor_GetCombatGroup

// @f4 0x140dfe4c0
namespace ns_Actor_SetCombatGroup {
// The part's setting at +0x40.  src: reasoned name
struct Part {
    char unknown000[0x40];
    void* setting;
};

// An object with an optional part at +0x328.  src: reasoned name
struct Owner {
    char unknown000[0x328];
    Part* part;

    void Actor_SetCombatGroup(void* value);
};

// Sets the part's setting, if there is a part.
void Owner::Actor_SetCombatGroup(void* value)
{
    if (part)
        part->setting = value;
}
}   // namespace ns_Actor_SetCombatGroup

// @f4 0x140dfe4e0
namespace ns_Actor_GetCombatState {
class Object;
struct Result1;

class Object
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
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual void V140();
	virtual void V141();
	virtual void V142();
	virtual void V143();
	virtual void V144();
	virtual void V145();
	virtual void V146();
	virtual void V147();
	virtual void V148();
	virtual void V149();
	virtual void V150();
	virtual void V151();
	virtual void V152();
	virtual void V153();
	virtual void V154();
	virtual void V155();
	virtual void V156();
	virtual void V157();
	virtual void V158();
	virtual void V159();
	virtual void V160();
	virtual void V161();
	virtual void V162();
	virtual void V163();
	virtual void V164();
	virtual void V165();
	virtual void V166();
	virtual void V167();
	virtual void V168();
	virtual void V169();
	virtual void V170();
	virtual void V171();
	virtual void V172();
	virtual void V173();
	virtual void V174();
	virtual void V175();
	virtual void V176();
	virtual void V177();
	virtual void V178();
	virtual void V179();
	virtual void V180();
	virtual void V181();
	virtual void V182();
	virtual void V183();
	virtual void V184();
	virtual void V185();
	virtual void V186();
	virtual void V187();
	virtual void V188();
	virtual void V189();
	virtual void V190();
	virtual void V191();
	virtual void V192();
	virtual void V193();
	virtual void V194();
	virtual void V195();
	virtual void V196();
	virtual void V197();
	virtual void V198();
	virtual void V199();
	virtual void V200();
	virtual void V201();
	virtual void V202();
	virtual void V203();
	virtual void V204();
	virtual void V205();
	virtual void V206();
	virtual void V207();
	virtual void V208();
	virtual void V209();
	virtual void V210();
	virtual void V211();
	virtual void V212();
	virtual void V213();
	virtual void V214();
	virtual void V215();
	virtual void V216();
	virtual void V217();
	virtual void V218();
	virtual void V219();
	virtual void V220();
	virtual void V221();
	virtual void V222();
	virtual void V223();
	virtual void V224();
	virtual void V225();
	virtual void V226();
	virtual void V227();
	virtual void V228();
	virtual void V229();
	virtual void V230();
	virtual void V231();
	virtual void V232();
	virtual void V233();
	virtual void V234();
	virtual void V235();
	virtual void V236();
	virtual void V237();
	virtual void V238();
	virtual void V239();
	virtual void V240();
	virtual void V241();
	virtual Result1* V242();
	virtual void V243();
	virtual void V244();
	virtual void V245();
	virtual void V246();
	virtual void V247();
	virtual void V248();
	virtual void V249();
	virtual void V250();
	virtual void V251();
	virtual void V252();
	virtual void V253();
	virtual unsigned char V254();
};

struct Result1
{
	char pad00[0x98];
	unsigned int u98;
};

unsigned int Actor_GetCombatState(Object* apThis)
{
	unsigned char r0 = apThis->V254();
	if ((unsigned char)r0)
	{
	Result1* r1 = apThis->V242();
	if (r1)
	{
	if (r1->u98 > 0)
	{
	return 2;
	}
	}
	return 1;
	}
	return 0;
}
}   // namespace ns_Actor_GetCombatState

// @f4 0x140dfe6f0
namespace ns_Actor_CalculateDamagePerSecond {
// src: PC_PDB_2019 0x140dfe6f0   Actor::CalculateDamagePerSecond(apTarget), local fresult
// unit Actor_Combat.obj (Game/AI/Actor_Combat.cpp)

class Actor;
class TESForm;
class TESRace;
class AIProcess;
class CombatController;
class CombatInventory;
class TBO_InstanceData;

// src: PC_PDB_2019 (class TBO_InstanceData, 16 bytes: vtable, BSIntrusiveRefCounted at 8)
class TBO_InstanceData {
public:
    virtual void DeleteThis(unsigned int auiFreeMemory);
    volatile long uiRefCount;
};

template <class T>
class BSTSmartPointerIntrusiveRefCount {
public:
    static void Attach(T* apObject);
    static void Detach(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->uiRefCount) == 0)
            apObject->DeleteThis(1);
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pObject;
};

// src: PC_PDB_2019 (class BGSObjectInstance, 16 bytes)
class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);   // 0x1402f7b50

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

// src: PC_PDB_2019 (class EquippedItem, 40 bytes, game/ai/aiprocess.h)
class EquippedItem {
public:
    BGSObjectInstance Item;
    const void* pEquipSlot;
    uint32_t EquipIndex;
    uint32_t uiPad1c;
    void* spData;
};

// src: PC_PDB_2019 (class BSTArray<EquippedItem,BSTArrayHeapAllocator>, 24 bytes)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T* QBegin() const { return static_cast<const T*>(this->data); }
    const T* QEnd() const { return size == 0 ? 0 : static_cast<const T*>(this->data) + size; }
    const T* end() const { return size != 0 ? static_cast<const T*>(this->data) + size : 0; }
};

template <class T>
class BSTArrayIterator {
public:
    __forceinline BSTArrayIterator(const BSTArray<T>& arArray, uint32_t auiCount)
    {
        pCurrent = 0;
        if (auiCount != 0)
            pCurrent = arArray.QBegin();
    }

    const T* pCurrent;
};

template <class T, class Functor>
__forceinline void ForEachEquippedItem(const BSTArray<T>& arArray, Functor& arFunctor)
{
    const uint32_t uiCount = arArray.size;
    BSTArrayIterator<T> kIt(arArray, uiCount);
    const T* pEnd = arArray.QEnd();
    while (kIt.pCurrent != pEnd)
    {
        arFunctor(kIt.pCurrent->Item);
        ++kIt.pCurrent;
    }
}

class CombatInventory {
public:
    float CalculateMaximumDPS(Actor* apTarget) const;                          // 0x14103efd0
};

// src: PC_PDB_2019 (class CombatController, pCombatInventory at 0x50)
class CombatController {
public:
    unsigned char unk000[0x50];
    CombatInventory* pCombatInventory;
};

class CombatUtilities {
public:
    static float CalculateItemDPS(Actor* apAttacker, const BGSObjectInstance& arItem,
                                  TESForm* apSecondaryItem, Actor* apTarget);  // 0x1410b7f70
    static bool IsActorUsingUnarmed(Actor* apActor);                           // 0x1410b1da0
};

// src: PC_PDB_2019 (TESRace, the unarmed weapon at 0x5f8)
class TESRace {
public:
    unsigned char unk000[0x5f8];
    TESForm* pUnarmedWeapon;
};

class ActorVtbl {
public:
    uint64_t unk000[0x91];
    TESRace* (*GetRace)(Actor*);            // 0x488
};

extern TESForm* pDefaultUnarmedWeapon;

// AIProcess::GetEquippedItemArray and its lock twin share one decorated name in the
// symbol facts, so both stay FUN_ placeholders (0x140e7ace0 -> +0x280, 0x140e7ad00 -> +0x288).
BSSpinLock* AIProcess_GetEquippedItemArrayLock(const AIProcess* apProcess);
const BSTArray<EquippedItem>* AIProcess_GetEquippedItemArray(const AIProcess* apProcess);

// The equipped-item lock, held the way the sibling walks hold theirs: an inline
// acquire and a null-checked inline release.
class EquippedItemsLock {
public:
    __forceinline EquippedItemsLock(const AIProcess* apProcess)
    {
        pLock = AIProcess_GetEquippedItemArrayLock(apProcess);
        if (pLock)
            pLock->Lock();
    }

    __forceinline void Unlock() const
    {
        if (pLock)
            pLock->Unlock();
    }

    BSSpinLock* pLock;
};

// src: PC_PDB_2019 (class Actor, 1168 bytes: pCurrentProcess at 0x300, pCombatController at 0x328)
class Actor {
public:
    float CalculateDamagePerSecond(Actor* apTarget);
    BGSObjectInstance GetUnarmedWeapon();                                      // 0x140dffd80

    ActorVtbl* vtbl;
    unsigned char unk008[0x2f8];
    AIProcess* pCurrentProcess;
    unsigned char unk308[0x20];
    CombatController* pCombatController;
};

__forceinline BGSObjectInstance Actor::GetUnarmedWeapon()
{
    TESRace* pRace = vtbl->GetRace(this);
    TESForm* pForm = pDefaultUnarmedWeapon;
    if (pRace->pUnarmedWeapon)
        pForm = pRace->pUnarmedWeapon;
    return BGSObjectInstance(pForm, 0);
}


// A hand-written closure: the accumulator holds the result and the target by address,
// the way the item walk's functor does.
class DPSAccumulator {
public:
    __forceinline DPSAccumulator(Actor* apAttacker, float& arResult, Actor*& arpTarget)
        : pAttacker(apAttacker), pResult(&arResult), ppTarget(&arpTarget) { }

    __forceinline void operator()(const BGSObjectInstance& arItem) const
    {
        *pResult += CombatUtilities::CalculateItemDPS(pAttacker, arItem, 0, *ppTarget);
    }

    Actor* pAttacker;
    float* pResult;
    Actor** ppTarget;
};

__forceinline void ReleaseInstanceData(BGSObjectInstance& arInstance)
{
    TBO_InstanceData* pData = arInstance.spInstanceData.pObject;
    if (pData && _InterlockedDecrement(&pData->uiRefCount) == 0)
        pData->DeleteThis(1);
}

// src: PC_PDB_2019 0x140dfe6f0
float Actor::CalculateDamagePerSecond(Actor* apTarget)
{
    float fresult = 0.0f;

    AIProcess* pProcess = pCurrentProcess;
    if (pProcess)
    {
        EquippedItemsLock kLock(pProcess);

        const BSTArray<EquippedItem>* pArray = AIProcess_GetEquippedItemArray(pProcess);
        if (pArray)
        {
            DPSAccumulator kAccumulate(this, fresult, apTarget);
            ForEachEquippedItem(*pArray, kAccumulate);
        }

        kLock.Unlock();

        if (CombatUtilities::IsActorUsingUnarmed(this))
        {
            BGSObjectInstance kUnarmed = GetUnarmedWeapon();
            fresult += CombatUtilities::CalculateItemDPS(this, kUnarmed, 0, apTarget);
            ReleaseInstanceData(kUnarmed);
        }

        if (pCombatController)
        {
            const float fmaximum = pCombatController->pCombatInventory->CalculateMaximumDPS(apTarget);
            float fbest = fmaximum;
            if (fresult > fmaximum)
                fbest = fresult;
            return fbest;
        }

        return fresult;
    }

    {
        BGSObjectInstance kUnarmed = GetUnarmedWeapon();
        fresult = CombatUtilities::CalculateItemDPS(this, kUnarmed, 0, apTarget);
        TBO_InstanceData* pData = kUnarmed.spInstanceData.pObject;
        if (!pData)
            return fresult;
        if (_InterlockedDecrement(&pData->uiRefCount) == 0)
            pData->DeleteThis(1);
    }
    return fresult;
}
}   // namespace ns_Actor_CalculateDamagePerSecond

// @f4 0x140dfe930
namespace ns_Actor_ResetDamagePerSecond {
// addr: 0x140dfe930
// src: public symbol PC_PDB_2019 0x140dfe930
// Actor::ResetDamagePerSecond(apTarget)

class LocalActor;
class ActorKnowledge;
class LocalBSReadWriteLock;
class AIProcess;
struct KnowledgeArray;

// Actor::GetActorKnowledge, BSReadWriteLock::LockForRead, BSReadWriteLock::UnlockRead
extern ActorKnowledge* Actor_GetActorKnowledge(LocalActor* self, LocalActor* apTarget);
extern void BSReadWriteLock_LockForRead(LocalBSReadWriteLock* self);
extern void BSReadWriteLock_UnlockRead(LocalBSReadWriteLock* self);
extern LocalBSReadWriteLock* AIProcess_QKnowledgeLock(AIProcess* process);
extern KnowledgeArray* AIProcess_QKnowledgeArray(AIProcess* process);

class LocalBSReadWriteLock {
public:
    void LockForRead() { BSReadWriteLock_LockForRead(this); }
    void UnlockRead() { BSReadWriteLock_UnlockRead(this); }
};

struct KnowledgeReadLocker {
    LocalBSReadWriteLock* lock;
    void Lock(LocalBSReadWriteLock* l) { lock = l; lock->LockForRead(); }
    void Unlock() { if (lock) lock->UnlockRead(); }
};

class ActorKnowledge {
public:
    uint8_t pad00[0x20];
    float fDamagePerSecond;
};

struct KnowledgeEntry {
    void* key;
    ActorKnowledge* value;
};

struct KnowledgeArray {
    KnowledgeEntry* data;
    uint64_t capacity;
    uint32_t size;
};

struct KnowledgeRange {
    KnowledgeEntry* last;
    KnowledgeEntry* first;
    KnowledgeRange(const KnowledgeArray& a) : last(0), first(0) {
        if (a.size) {
            first = a.data;
            last = a.data + a.size;
        }
    }
};

struct CombatTarget {
    uint8_t pad00[0x2c];
    uint32_t flags;
};

class AIProcess {
public:
    uint8_t pad00[0x10];
    void* middleHigh;
    uint8_t pad18[0x40];
    CombatTarget* unk58;
};

class LocalActor {
public:
    ActorKnowledge* GetActorKnowledge(LocalActor* apTarget) { return Actor_GetActorKnowledge(this, apTarget); }
    void Actor_ResetDamagePerSecond(LocalActor* apTarget);

    uint8_t pad000[0x300];
    AIProcess* currentProcess;
};

void LocalActor::Actor_ResetDamagePerSecond(LocalActor* apTarget)
{
    AIProcess* process = currentProcess;
    if (!process)
        return;
    if (apTarget) {
        ActorKnowledge* knowledge = GetActorKnowledge(apTarget);
        if (knowledge)
            knowledge->fDamagePerSecond = -3.402823466e38f;
        return;
    }
    if (process->middleHigh) {
        KnowledgeReadLocker locker;
        locker.Lock(AIProcess_QKnowledgeLock(process));
        KnowledgeArray* array = AIProcess_QKnowledgeArray(process);
        KnowledgeEntry* it;
        KnowledgeEntry* end;
        KnowledgeRange range(*array);
        for (it = range.first, end = range.last; it != end; ++it)
            it->value->fDamagePerSecond = -3.402823466e38f;
        locker.Unlock();
    }
    AIProcess* current = currentProcess;
    if (current->unk58) {
        CombatTarget*& target = current->unk58;
        if (target)
            target->flags &= ~8u;
    }
}
}   // namespace ns_Actor_ResetDamagePerSecond

// @f4 0x140dfed00
namespace ns_Actor_CheckValidTarget {
uint8_t AIProcess_GetIgnoringCombat(char*);
bool CombatController_CheckValidTarget(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool Actor_CheckValidTarget(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    uint8_t result2 = (*reinterpret_cast<uint8_t (***)(char*)>(arg0))[254](arg0);
    if (result2 != 0) {
        char* value3 = *reinterpret_cast<char**>((arg0 + 0x300));
        if (value3 != 0) {
            uint8_t result4 = AIProcess_GetIgnoringCombat(value3);
            if (result4 == 0) {
                char* value5 = *reinterpret_cast<char**>((arg0 + 0x328));
                return CombatController_CheckValidTarget(value5, arg1);
            }
            return true;
        }
        char* value6 = *reinterpret_cast<char**>((arg0 + 0x328));
        return CombatController_CheckValidTarget(value6, arg1);
    }
    return true;
}
}   // namespace ns_Actor_CheckValidTarget

// @f4 0x140dff280
namespace ns_Actor_IsInCombat {
struct TargetStruct
{
    uint8_t unk00[0x18c];
    uint8_t unk18c;
};

struct ContainerStruct
{
    uint8_t unk00[0x328];
    TargetStruct* target;
};

extern "C" bool Actor_IsInCombat(ContainerStruct* self)
{
    TargetStruct* target = self->target;
    if (target != nullptr)
    {
        if (target->unk18c == 0)
        {
            return true;
        }
    }

    return false;
}
}   // namespace ns_Actor_IsInCombat

// @f4 0x140dff2b0
namespace ns_Actor_IsInActiveCombat {
extern "C" bool AIProcess_GetIgnoringCombat(void* self);

struct Cls {
    void** vtable;
    uint8_t unk08[0x2f8];
    void* ptr300;
};

extern "C" bool Actor_IsInActiveCombat(Cls* self)
{
    bool result = reinterpret_cast<bool(*)(Cls*)>(self->vtable[0xfe])(self);
    if (result) {
        void* p = self->ptr300;
        if (p != nullptr) {
            if (AIProcess_GetIgnoringCombat(p)) {
                return false;
            }
        }
        return true;
    }
    return false;
}
}   // namespace ns_Actor_IsInActiveCombat

// @f4 0x140dff300
namespace ns_Actor_IsIgnoringCombat {
extern "C" {
    bool AIProcess_GetIgnoringCombat(void* param_rcx);
}

bool Actor_IsIgnoringCombat(void* param_rcx)
{

    void* ptr = *(void**)((uint8_t*)param_rcx + 0x300);

    if (ptr != nullptr)
    {
        if (AIProcess_GetIgnoringCombat(ptr))
        {
            return true;
        }
    }

    return false;
}
}   // namespace ns_Actor_IsIgnoringCombat

// @f4 0x140dff890
namespace ns_Actor_HandleCombatProcessLevelChange {
// src: PC_PDB_2019 0x140dff890 (declaration types; members are read and written at byte offsets)

extern uint64_t pSaveLoadGame;
void CombatController_ChangeProcessLevel(uint8_t*, int32_t, int32_t);

void Actor_HandleCombatProcessLevelChange(uint8_t* self, int32_t a1, int32_t a2)
{
    uint64_t t0;
    if (((uint8_t)((uint8_t)(*(uint32_t*)((uint8_t*)(uint8_t*)pSaveLoadGame + 0x360) >> (uint8_t)0x1) & (uint8_t)0x1) != (uint8_t)0x0)) {
        if (((uint8_t)((uint8_t)(*(uint32_t*)((uint8_t*)(uint8_t*)pSaveLoadGame + 0x360) >> (uint8_t)0x3) & (uint8_t)0x1) != (uint8_t)0x0)) {
            if ((*(uint64_t*)(self + 0x328) == (uint64_t)0)) {
                return;
            } else {
                CombatController_ChangeProcessLevel((uint8_t*)*(uint64_t*)(self + 0x328), a1, a2);
                return;
            }
        } else {
            return;
        }
    } else {
        t0 = *(uint64_t*)(self + 0x328);
        if ((t0 == (uint64_t)0)) {
            return;
        } else {
            CombatController_ChangeProcessLevel((uint8_t*)t0, a1, a2);
            return;
        }
    }
}
}   // namespace ns_Actor_HandleCombatProcessLevelChange

// @f4 0x140dff8d0
namespace ns_Actor_GetArmorRating {
// The object at +0x58: its second virtual function receives one pointer.
struct Receiver {
    virtual void unk00();
    virtual void unk08(void* value);
};

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    Receiver receiver;
};

char* BSTSingletonImplicit_ActorValue_QInstance(Owner* self);

// Actor_GetArmorRating: passes the pointer at +0xa8 of a looked-up object to the receiver.  src: reasoned name (placeholder kept)
void Actor_GetArmorRating(Owner* self)
{
    char* source = BSTSingletonImplicit_ActorValue_QInstance(self);
    self->receiver.unk08(*(void**)(source + 0xa8));
}
}   // namespace ns_Actor_GetArmorRating

// @f4 0x140dff900
namespace ns_Actor_GetBaseDamageResistance {
class ActorValueInfo;
class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};
class ActorBaseParts
{
public:
    virtual ~ActorBaseParts();
    uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;
};
class Actor : public ActorBaseParts, public ActorValueOwner     // the value owner is at 0x58
{
public:
    float CalcArmorRating();
};

// Value function of the actor value "DamageResist", given to ActorValue::RegisterActorValue.
float Actor_GetBaseDamageResistance(ActorValueOwner* owner, const ActorValueInfo&)
{
    return static_cast<Actor*>(owner)->CalcArmorRating();
}
}   // namespace ns_Actor_GetBaseDamageResistance

// @f4 0x140dff920
namespace ns_Actor_GetAttackDataMap {
struct Inner;
void* ExtraDataList_GetPowerArmorRace(void* object);

class Obj
{
public:
    void* Actor_GetAttackDataMap();
    char* Actor_GetActorBase();

    char pad[0x100];
    void* member;
};

void* Obj::Actor_GetAttackDataMap()
{
    char* p = (char*)ExtraDataList_GetPowerArmorRace(member);
    if (p)
        return p + 0xa0;
    return Actor_GetActorBase() + 0x180;
}
}   // namespace ns_Actor_GetAttackDataMap

// @f4 0x140dff960
namespace ns_Actor_IsInCombatWithActor {
void CombatGroup_IsTarget(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Actor_IsInCombatWithActor(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* result2 = (*reinterpret_cast<char* (***)(char*)>(arg0))[242](arg0);
    if (result2 != 0) {
        CombatGroup_IsTarget(result2, arg1);
    }
}
}   // namespace ns_Actor_IsInCombatWithActor

// @f4 0x140dffad0
namespace ns_Actor_GetWeaponPosition {
extern "C" unsigned __int64 TESObjectREFR_pPlayerRefr;
extern "C" unsigned __int64 pPlayer_2;
extern "C" unsigned char NiPoint3_ZERO[];

struct BGSEquipIndex {
    unsigned int uiIndex;
}; // src: PDB 1.10.155

struct NiNode;

struct NiTransform {
    unsigned char pad_0000[0x30];
    NiPoint3 m_Translate;
    float m_fScale;
}; // src: PDB 1.10.155

struct NiAVObject : NiRefObject {
    unsigned char pad_0010[0x18];
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    unsigned char pad_00b0[0x70];
}; // src: PDB 1.10.155

struct BoneBasePointer {
    NiAVObject* m_pObject;
}; // src: PDB 1.10.155

struct BSFlattenedBoneRef {
    BoneBasePointer spBaseObj;
    int iBone;
}; // src: PDB 1.10.155

struct BoneTransformRecord {
    unsigned char pad_0000[0x70];
    NiPoint3 m_Translate;
    unsigned char pad_007c[0x0c];
    struct BoneWorldTransform* pWorldTransform;
    unsigned char pad_0090[0x10];
}; // src: PDB 1.10.155

struct BoneWorldTransform {
    unsigned char pad_0000[0xa0];
    NiPoint3 m_Translate;
}; // src: PDB 1.10.155

struct ActorVTable {
    void* slots_000_to_08b[0x8c];
    NiAVObject* (*Get3D)(Actor*);
    void* slot_08d;
    bool (*Is3rdPersonVisible)(Actor*);
    void* slots_08f_to_090[2];
    const TESRace* (*GetVisualsRace)(Actor*);
};

struct ActorWeaponPosition : Actor {
    const NiPoint3 GetWeaponPosition(BGSEquipIndex aEquipIndex);
}; // src: reasoned

extern "C" const BSFixedString* ActorUtils_GetWeaponBoneName(const TESRace* race, BGSEquipIndex equipIndex);
extern "C" bool BSFlattenedBoneTree_GetBoneByName(NiAVObject* root, const BSFixedString* boneName, BSFlattenedBoneRef* foundBone);

const NiPoint3 ActorWeaponPosition::GetWeaponPosition(BGSEquipIndex aEquipIndex) // src: PC_PDB_2019 0x140dffad0
{
    Actor* actor = this;
    NiPoint3 result;
    NiPoint3* p_m_Translate = reinterpret_cast<NiPoint3*>(NiPoint3_ZERO);
    NiPoint3A* p_Location;
    if (actor != reinterpret_cast<Actor*>(TESObjectREFR_pPlayerRefr) ||
        (*reinterpret_cast<ActorVTable* const*>(reinterpret_cast<Actor*>(pPlayer_2)))
            ->Is3rdPersonVisible(reinterpret_cast<Actor*>(pPlayer_2))) {
        p_Location = reinterpret_cast<NiPoint3A*>(NiPoint3_ZERO);
    } else {
        p_Location = &reinterpret_cast<Actor*>(pPlayer_2)->data.Location;
    }
    result.x = p_Location->x;
    result.y = p_Location->y;
    result.z = p_Location->z;

    NiAVObject* root = (*reinterpret_cast<ActorVTable* const*>(actor))->Get3D(actor);
    if (root != nullptr) {
        const TESRace* race = (*reinterpret_cast<ActorVTable* const*>(actor))->GetVisualsRace(actor);
        const BSFixedString* boneName = ActorUtils_GetWeaponBoneName(race, aEquipIndex);
        BSFlattenedBoneRef foundBone;
        foundBone.spBaseObj.m_pObject = nullptr;
        foundBone.iBone = -1;

        const bool boneByName = BSFlattenedBoneTree_GetBoneByName(root, boneName, &foundBone);
        NiAVObject* m_pObject = foundBone.spBaseObj.m_pObject;
        if (boneByName) {
            if (m_pObject != nullptr) {
                if (foundBone.iBone >= 0) {
                    BoneTransformRecord* boneTransform = reinterpret_cast<BoneTransformRecord*>(m_pObject[1].m_pkParent) + foundBone.iBone;
                    if (boneTransform->pWorldTransform != nullptr) {
                        p_m_Translate = &boneTransform->pWorldTransform->m_Translate;
                    } else {
                        p_m_Translate = &boneTransform->m_Translate;
                    }
                } else {
                    p_m_Translate = &m_pObject->m_kWorld.m_Translate;
                }
            }
            float translatedY = p_m_Translate->y + result.y;
            result.x = p_m_Translate->x + result.x;
            float z = p_m_Translate->z;
            result.y = translatedY;
            result.z = z + result.z;
        }

        if (m_pObject != nullptr) {
            m_pObject->DecRefCount();
        }
    }

    return result;
}
}   // namespace ns_Actor_GetWeaponPosition

// @f4 0x140dffc20
namespace ns_Actor_GetWeaponMovement {
struct BGSEquipIndex
{
    uint32_t index;
};

struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3 operator-(const NiPoint3& rhs) const
    {
        NiPoint3 r;
        r.x = x - rhs.x;
        r.y = y - rhs.y;
        r.z = z - rhs.z;
        return r;
    }
};

extern NiPoint3 NiPoint3_ZERO;

struct AIProcess;
struct Actor;

const NiPoint3& AIProcess_GetWeaponLastPos(const AIProcess* process, BGSEquipIndex equipIndex);
NiPoint3* Actor_GetWeaponPosition(Actor* actor, NiPoint3* outPos, BGSEquipIndex equipIndex);
void NiPoint3_Unitize(NiPoint3* pt);

struct Actor
{
    virtual ~Actor();
    virtual void vf008(); virtual void vf010(); virtual void vf018();
    virtual void vf020(); virtual void vf028(); virtual void vf030(); virtual void vf038();
    virtual void vf040(); virtual void vf048(); virtual void vf050(); virtual void vf058();
    virtual void vf060(); virtual void vf068(); virtual void vf070(); virtual void vf078();
    virtual void vf080(); virtual void vf088(); virtual void vf090(); virtual void vf098();
    virtual void vf0a0(); virtual void vf0a8(); virtual void vf0b0(); virtual void vf0b8();
    virtual void vf0c0(); virtual void vf0c8(); virtual void vf0d0(); virtual void vf0d8();
    virtual void vf0e0(); virtual void vf0e8(); virtual void vf0f0(); virtual void vf0f8();
    virtual void vf100(); virtual void vf108(); virtual void vf110(); virtual void vf118();
    virtual void vf120(); virtual void vf128(); virtual void vf130(); virtual void vf138();
    virtual void vf140(); virtual void vf148(); virtual void vf150(); virtual void vf158();
    virtual void vf160(); virtual void vf168(); virtual void vf170(); virtual void vf178();
    virtual void vf180(); virtual void vf188(); virtual void vf190(); virtual void vf198();
    virtual void vf1a0(); virtual void vf1a8(); virtual void vf1b0(); virtual void vf1b8();
    virtual void vf1c0(); virtual void vf1c8(); virtual void vf1d0(); virtual void vf1d8();
    virtual void vf1e0(); virtual void vf1e8(); virtual void vf1f0(); virtual void vf1f8();
    virtual void vf200(); virtual void vf208(); virtual void vf210(); virtual void vf218();
    virtual void vf220(); virtual void vf228(); virtual void vf230(); virtual void vf238();
    virtual void vf240(); virtual void vf248(); virtual void vf250(); virtual void vf258();
    virtual void vf260(); virtual void vf268(); virtual void vf270(); virtual void vf278();
    virtual void vf280(); virtual void vf288(); virtual void vf290(); virtual void vf298();
    virtual void vf2a0(); virtual void vf2a8(); virtual void vf2b0(); virtual void vf2b8();
    virtual void vf2c0(); virtual void vf2c8(); virtual void vf2d0(); virtual void vf2d8();
    virtual void vf2e0(); virtual void vf2e8(); virtual void vf2f0(); virtual void vf2f8();
    virtual void vf300(); virtual void vf308(); virtual void vf310(); virtual void vf318();
    virtual void vf320(); virtual void vf328(); virtual void vf330(); virtual void vf338();
    virtual void vf340(); virtual void vf348(); virtual void vf350(); virtual void vf358();
    virtual void vf360(); virtual void vf368(); virtual void vf370(); virtual void vf378();
    virtual void vf380(); virtual void vf388(); virtual void vf390(); virtual void vf398();
    virtual void vf3a0(); virtual void vf3a8(); virtual void vf3b0(); virtual void vf3b8();
    virtual void vf3c0(); virtual void vf3c8(); virtual void vf3d0(); virtual void vf3d8();
    virtual void vf3e0(); virtual void vf3e8(); virtual void vf3f0(); virtual void vf3f8();
    virtual void vf400(); virtual void vf408(); virtual void vf410(); virtual void vf418();
    virtual void vf420(); virtual void vf428(); virtual void vf430(); virtual void vf438();
    virtual void vf440(); virtual void vf448(); virtual void vf450();
    virtual void* Get3D(bool firstPerson) const;

    uint8_t pad08[0x2F8];
    AIProcess* currentProcess;

    // src: PC_PDB_2019 0x140dffc20
    bool GetWeaponMovement(BGSEquipIndex aEquipIndex, NiPoint3& arDirection);
};

bool Actor::GetWeaponMovement(BGSEquipIndex aEquipIndex, NiPoint3& arDirection)
{
    arDirection.x = NiPoint3_ZERO.x;
    arDirection.y = NiPoint3_ZERO.y;
    arDirection.z = NiPoint3_ZERO.z;
    if (!Get3D(false) || !currentProcess)
    {
        return false;
    }

    const NiPoint3& lastPos = AIProcess_GetWeaponLastPos(currentProcess, aEquipIndex);
    NiPoint3 curPosBuf;
    const NiPoint3* curPos = Actor_GetWeaponPosition(this, &curPosBuf, aEquipIndex);
    arDirection = *curPos - lastPos;
    NiPoint3_Unitize(&arDirection);
    return true;
}
}   // namespace ns_Actor_GetWeaponMovement

// @f4 0x140dffd00
namespace ns_Actor_GetCurrentWeapon {
void Actor_GetCurrentItem_TESObjectWEAP_43(void*, void*);

void* Actor_GetCurrentWeapon(void* apArg1, void* apArg2)
{
    Actor_GetCurrentItem_TESObjectWEAP_43(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Actor_GetCurrentWeapon

// @f4 0x140dffd20
namespace ns_Actor_GetCurrentMeleeAttackWeapon {
extern "C" void BGSObjectInstance_ctor_TESForm(void* self, uint32_t a, uint32_t b);
extern "C" void AIProcess_ForEachEquippedWeapon_lambda_2ed18b72(void* self, void* ptr);

struct Cls {
    uint8_t unk00[0x130];
    uint32_t flags130;
    uint8_t unk134[0x1cc];
    void* ptr300;
};

extern "C" void* Actor_GetCurrentMeleeAttackWeapon(Cls* self, void* arg)
{
    BGSObjectInstance_ctor_TESForm(arg, 0, 0);
    void* p = self->ptr300;
    if (p != nullptr && (self->flags130 & 0xE000000U) != 0) {
        void* local = arg;
        AIProcess_ForEachEquippedWeapon_lambda_2ed18b72(p, &local);
    }
    return arg;
}
}   // namespace ns_Actor_GetCurrentMeleeAttackWeapon

// @f4 0x140dffd80
namespace ns_Actor_GetUnarmedWeapon {
void BGSObjectInstance_ctor_TESForm(char*, char*, uint32_t);
extern char* pDefaultUnarmedWeapon;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* Actor_GetUnarmedWeapon(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* result2 = (*reinterpret_cast<char* (***)(char*)>(arg0))[145](arg0);
    char* value3 = pDefaultUnarmedWeapon;
    char* value4 = *reinterpret_cast<char**>((result2 + 0x5F8));
    char* value5 = value4 != 0 ? value4 : value3;
    BGSObjectInstance_ctor_TESForm(arg1, value5, 0);
    return arg1;
}
}   // namespace ns_Actor_GetUnarmedWeapon

// @f4 0x140e00030
namespace ns_Actor_GetCurrentMeleeAttackEquipIndex {
uint64_t AIProcess_ForEachEquippedItem_lambda_42b7009f(uint64_t, uint8_t, uint64_t);

extern uint32_t BGSEquipIndex_INVALID;

uint64_t Actor_GetCurrentMeleeAttackEquipIndex(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    uint64_t outputValue2;
    const uint32_t value1 = BGSEquipIndex_INVALID;
    *reinterpret_cast<uint32_t*>(arg2) = value1;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x300);
    if (value3 == 0) {
        return arg2;
    }
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg1 + 0x130);
    if ((value4 & 0xe000000) == 0) {
        return arg2;
    }
    outputValue1 = arg2;
    outputValue2 = reinterpret_cast<uintptr_t>(&outputValue1);
    AIProcess_ForEachEquippedItem_lambda_42b7009f(value3, 0x2b, reinterpret_cast<uintptr_t>(&outputValue2));
    return arg2;
}
}   // namespace ns_Actor_GetCurrentMeleeAttackEquipIndex

// @f4 0x140e00090
namespace ns_Actor_GetAttackEquipIndex {
// A 4-byte object handle; it starts as the global "no object" handle.
struct ObjectHandle {
	uint32_t handle;
	ObjectHandle();
};

extern uint32_t BGSEquipIndex_INVALID;
inline ObjectHandle::ObjectHandle() : handle(BGSEquipIndex_INVALID) {}

BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* manager);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void* AIProcess_GetEquippedItemArray(void* manager);

// What the search fills in: the result handle and the key it looks for.
struct HandleSearch {
	ObjectHandle* result;
	uint32_t* key;
};

struct HandleSearchRef {
	HandleSearch* search;
};

struct SearchVisitor {
	char* mode;
	HandleSearchRef* search;
};

void BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_e04f3046(void* list, SearchVisitor* visitor);

struct Owner {
	char pad[0x300];
	void* manager;

	ObjectHandle Actor_GetAttackEquipIndex(uint32_t key);
};

// Looks up the handle for key in the owner's manager, under the manager's lock.
ObjectHandle Owner::Actor_GetAttackEquipIndex(uint32_t key)
{
	ObjectHandle result;
	void* owned = manager;
	if (owned) {
		HandleSearch search = { &result, &key };
		HandleSearchRef ref = { &search };
		char mode = 0x2b;
		BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(owned);
		if (lock) {
			BSSpinLock_Lock(lock, 0);
		}
		void* list = AIProcess_GetEquippedItemArray(owned);
		if (list) {
			SearchVisitor visitor = { &mode, &ref };
			BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_e04f3046(list, &visitor);
		}
		if (lock) {
			lock->Unlock();
		}
	}
	return result;
}
}   // namespace ns_Actor_GetAttackEquipIndex

// @f4 0x140e00170
namespace ns_Actor_GetCurrentWeaponHealthPct {
extern "C" uint64_t TESObjectREFR_GetEquipSlot();
extern "C" void TESObjectREFR_ForEachEquippedItem_GetCurrentWeaponHealthPctFunctor(void* self, void* desc);

struct Desc {
    uint64_t unk00;
    uint64_t unk08;
    float unk10;
    uint32_t unk14;
};

extern "C" float Actor_GetCurrentWeaponHealthPct(void* self)
{
    Desc desc;
    desc.unk00 = 0;
    uint64_t result = TESObjectREFR_GetEquipSlot();
    desc.unk08 = result;
    desc.unk10 = 0.0f;
    desc.unk14 = 1;
    TESObjectREFR_ForEachEquippedItem_GetCurrentWeaponHealthPctFunctor(self, &desc);
    return desc.unk10;
}
}   // namespace ns_Actor_GetCurrentWeaponHealthPct

// @f4 0x140e001c0
namespace ns_Actor_GetCurrentTorch {
extern "C" void* Actor_GetCurrentItem_TESObjectLIGH_34(void* self, void* out, uint32_t arg);

struct RefCounted {
    void* vtable;
    volatile long refCount;
};

extern "C" void* Actor_GetCurrentTorch(void* self, uint32_t arg)
{
    uint8_t out[16];
    void* ret = Actor_GetCurrentItem_TESObjectLIGH_34(self, out, arg);
    void* result = *reinterpret_cast<void**>(ret);
    RefCounted* obj = *reinterpret_cast<RefCounted**>(out + 8);
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(obj);
            typedef void (__fastcall *Fn)(RefCounted*, int);
            reinterpret_cast<Fn>(vtbl[0])(obj, 1);
        }
    }
    return result;
}
}   // namespace ns_Actor_GetCurrentTorch

// @f4 0x140e00200
namespace ns_Actor_GetCurrentShield {
extern "C" void BGSObjectInstance_ctor_TESForm(void* self, uint64_t a, uint64_t b);
extern "C" void BGSObjectInstance_operator_assign(void* self, void* other);
extern "C" void* BipedAnim_GetShieldObject(void* self);

struct Cls {
    uint8_t unk00[8];
};

struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Pair {
    uint64_t first;
    uint64_t second;
};

extern "C" void* Actor_GetCurrentShield(Cls* self, void* dst)
{
    BGSObjectInstance_ctor_TESForm(dst, 0, 0);
    void** vtbl = *reinterpret_cast<void***>(self);
    void* r = reinterpret_cast<void*(*)(void*)>(vtbl[0xa2])(self);
    void* ptr = *reinterpret_cast<void**>(r);
    if (ptr != nullptr) {
        void* obj = BipedAnim_GetShieldObject(ptr);
        if (obj != nullptr) {
            Pair* p = reinterpret_cast<Pair*>(obj);
            Pair tmp;
            BGSObjectInstance_ctor_TESForm(&tmp, p->first, p->second);
            BGSObjectInstance_operator_assign(dst, &tmp);
            RefCounted* rc = reinterpret_cast<RefCounted*>(tmp.second);
            if (rc != nullptr) {
                if (_InterlockedDecrement(&rc->refCount) == 0) {
                    void** vtbl2 = *reinterpret_cast<void***>(rc);
                    reinterpret_cast<void(*)(void*, int)>(vtbl2[0])(rc, 1);
                }
            }
        }
    }
    return dst;
}
}   // namespace ns_Actor_GetCurrentShield

// @f4 0x140e00290
namespace ns_Actor_GetCurrentAttackData {
struct Actor_GetCurrentAttackData_Process;
void* AIProcess_GetAttackData(Actor_GetCurrentAttackData_Process* process);

extern uint8_t BGSAttackData_spNull[]; // the default

// Reasoned: AIProcess_GetAttackData of the actor's process (0x300), or the default without one.
struct Actor_GetCurrentAttackData_Actor
{
    void* Actor_GetCurrentAttackData() const;

    uint8_t           unk000[0x300];
    Actor_GetCurrentAttackData_Process* process; // 0x300
};

void* Actor_GetCurrentAttackData_Actor::Actor_GetCurrentAttackData() const
{
    if (process)
        return AIProcess_GetAttackData(process);
    return BGSAttackData_spNull;
}
}   // namespace ns_Actor_GetCurrentAttackData

// @f4 0x140e002b0
namespace ns_Actor_GetCurrentEquipmentSet {
struct Owner
{
    uint64_t unk000[96];
    void* registry;
};

void* AIProcess_GetWeaponSubgraphID(void* registry, void* unused);
void* SubgraphIdentifier_ctor_BSSubGraphDataTypes(void* unused);

uint64_t* Actor_GetCurrentEquipmentSet(Owner* owner, uint64_t* result)
{
    uint64_t localValue;
    uint64_t spacer;
    uint64_t* found;

    if (owner->registry != 0)
    {
        found = (uint64_t*)AIProcess_GetWeaponSubgraphID(owner->registry, &localValue);
    }
    else
    {
        found = (uint64_t*)SubgraphIdentifier_ctor_BSSubGraphDataTypes(&spacer);
    }

    *result = *found;
    return result;
}
}   // namespace ns_Actor_GetCurrentEquipmentSet

// @f4 0x140e00300
namespace ns_Actor_GetCurrentEquipmentArray {
extern "C" void AIProcess_GetCurrentEquipmentArray(void* self, void* arg1, void* arg2);

struct Target {
    uint8_t unk00[0x300];
    void* unk300;
};

struct Arg {
    uint8_t unk00[0x18];
    uint32_t unk18;
};

extern "C" bool Actor_GetCurrentEquipmentArray(Target* self, Arg* arg)
{
    void* p = self->unk300;
    if (p != nullptr) {
        AIProcess_GetCurrentEquipmentArray(p, self, arg);
    }
    return arg->unk18 > 0;
}
}   // namespace ns_Actor_GetCurrentEquipmentArray

// @f4 0x140e00340
namespace ns_Actor_GetAttackArray {
struct ActorProcess;
struct ActorBase;
struct InventoryFilter;

struct EquipmentSelection
{
    void* entry;
    EquipmentSelection();
};

struct Actor
{
    typedef ActorBase* (*GetBase)(Actor*);
    static const size_t GetBaseSlot = 0x488 / sizeof(GetBase);
    static const size_t ProcessOffset = 0x300;
    const GetBase* vtable;

    ActorProcess* GetProcess()
    {
        char* storage = reinterpret_cast<char*>(this);
        return *reinterpret_cast<ActorProcess**>(storage + ProcessOffset);
    }

    bool GetAttackArray(InventoryFilter* filter);
};

struct ActorProcess
{
    EquipmentSelection AIProcess_GetWeaponSubgraphID();
};
EquipmentSelection SubgraphIdentifier_ctor_BSSubGraphDataTypes();
uint32_t Actor_GetAnimationSex(Actor* actor);
bool InteractionUtils_CollectCombatData_SubgraphIdentifier(ActorBase* base, uint32_t mode,
                   const EquipmentSelection* selection, InventoryFilter* filter);

bool Actor::GetAttackArray(InventoryFilter* filter)
{
    ActorProcess* process = GetProcess();
    EquipmentSelection selection = process ? process->AIProcess_GetWeaponSubgraphID() : SubgraphIdentifier_ctor_BSSubGraphDataTypes();
    uint32_t mode = Actor_GetAnimationSex(this);
    ActorBase* base = vtable[GetBaseSlot](this);
    return InteractionUtils_CollectCombatData_SubgraphIdentifier(base, mode, &selection, filter);
}
}   // namespace ns_Actor_GetAttackArray

// @f4 0x140e004d0
namespace ns_Actor_HasBeenAttacked {
// Actor_HasBeenAttacked: passes the call on to the object held at +0x300.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00

    void AIProcess_HasBeenAttacked();
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    Inner* inner;  // 300

    void Actor_HasBeenAttacked();
};

void Object::Actor_HasBeenAttacked()
{
    inner->AIProcess_HasBeenAttacked();
}
}   // namespace ns_Actor_HasBeenAttacked

// @f4 0x140e004f0
namespace ns_Actor_SetBeenAttacked {
struct Part;

// An object holding an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;
};

void AIProcess_SetBeenAttacked(Part* part);

// Passes the part on when there is one.
void Actor_SetBeenAttacked(Owner* owner)
{
    if (owner->part)
        AIProcess_SetBeenAttacked(owner->part);
}
}   // namespace ns_Actor_SetBeenAttacked

// @f4 0x140e006c0
namespace ns_Actor_HitMe {
extern void* TaskQueueInterface_pInstance;
void TaskQueueInterface_QueueActorHitMe(void*, void*, void*);

void Actor_HitMe(void* apArg1, void* apArg2)
{
    TaskQueueInterface_QueueActorHitMe(TaskQueueInterface_pInstance, apArg1, apArg2);
}
}   // namespace ns_Actor_HitMe

// @f4 0x140e006e0
namespace ns_Actor_GetLastHitData {
struct Part;
int AIProcess_GetLastHitData(Part* part);

// An object with an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;

    int Actor_GetLastHitData();
};

// Hands the part on when there is one.
int Owner::Actor_GetLastHitData()
{
    if (part)
        return AIProcess_GetLastHitData(part);
    return 0;
}
}   // namespace ns_Actor_GetLastHitData

// @f4 0x140e00700
namespace ns_Actor_SetLastHitData {
// Runs AIProcess_SetLastHitData with the argument on the object's part at +0x300 (when present) inside the thread's memory context 0x71,
// restoring the previous context afterwards. Real names unknown.

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

struct Part;
void AIProcess_SetLastHitData(Part* part, void* argument) throw();

struct Owner
{
    void Update(void* argument);

    char unk000[0x300];
    Part* part;   // 300
};

void Owner::Update(void* argument)
{
    MemoryContextScope scope(0x71);
    if (part)
        AIProcess_SetLastHitData(part, argument);
}
}   // namespace ns_Actor_SetLastHitData

// @f4 0x140e00760
namespace ns_Actor_ClearLastHitData {
// Runs AIProcess_ClearLastHitData on the object's part at +0x300 (when present) inside the thread's memory context 0x71,
// restoring the previous context afterwards. Real names unknown.

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

struct Part;
void AIProcess_ClearLastHitData(Part* part) throw();

struct Owner
{
    void Update();

    char unk000[0x300];
    Part* part;   // 300
};

void Owner::Update()
{
    MemoryContextScope scope(0x71);
    if (part)
        AIProcess_ClearLastHitData(part);
}
}   // namespace ns_Actor_ClearLastHitData

// @f4 0x140e007c0
namespace ns_Actor_GetAttackState {
void BGSObjectInstance_ctor_TESForm(void*, int, int);

struct AIProcess;
struct EquippedWeapon;

bool AIProcess_GetEquippedWeapon(AIProcess* apProcess, int aEquipIndex, EquippedWeapon& aWeapon) throw();

struct InstanceData
{
    virtual void vf0(int) throw();
    long refs;
};

struct WeaponData
{
    virtual void vf0() throw();
    virtual void vf1() throw();
    long refs;
    uint8_t padc[0x2c];
    int attackState;
};

struct EquippedWeapon
{
    void* form;
    InstanceData* instanceData;
    unsigned __int64 unk10;
    unsigned int unk18;
    WeaponData* weapon;
};

struct BGSEquipIndex
{
    int index;
};

struct Actor
{
    uint8_t pad0[0x130];
    unsigned int stateFlags;
    uint8_t pad134[0x1cc];
    AIProcess* pCurrentProcess;

    int GetAttackState(BGSEquipIndex aEquipIndex) const;
};

int Actor::GetAttackState(BGSEquipIndex aEquipIndex) const
{
    EquippedWeapon weapon;
    BGSObjectInstance_ctor_TESForm(&weapon, 0, 0);
    AIProcess* process = pCurrentProcess;
    weapon.unk10 = 0;
    weapon.unk18 = 0xffffffff;
    weapon.weapon = 0;
    int state;
    if (process != 0 && AIProcess_GetEquippedWeapon(process, aEquipIndex.index, weapon))
    {
        WeaponData* w = weapon.weapon;
        state = w->attackState;
    }
    else
    {
        state = (int)((stateFlags >> 25) & 7);
    }
    WeaponData* w = weapon.weapon;
    if (w != 0)
    {
        long n = _InterlockedDecrement(&w->refs);
        if (n == 0)
        {
            w->vf1();
        }
    }
    InstanceData* inst = weapon.instanceData;
    if (inst != 0)
    {
        long m = _InterlockedDecrement(&inst->refs);
        if (m == 0)
        {
            inst->vf0(1);
        }
    }
    return state;
}
}   // namespace ns_Actor_GetAttackState

// @f4 0x140e00870
namespace ns_Actor_SetAttackState {
namespace
{
struct BGSEquipIndex
{
    uint32_t m_index;
    ~BGSEquipIndex() {}
};

struct ActorStandIn
{
    uint8_t unk00[0x130];
    uint32_t flags;
    uint8_t unk134[0x1cc];
    void* aiProcess;
};

struct InstanceData
{
    virtual void Release(int flags) = 0;
    long refCount;
};

struct WeaponData
{
    virtual void Unk00() = 0;
    virtual void Unk08() = 0;
    long refCount;
    uint8_t unk0c[0x2c];
    uint32_t attackState;
};

struct EquippedWeapon
{
    void* form;
    InstanceData* instanceData;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    WeaponData* weaponData;
};
}

void BGSObjectInstance_ctor_TESForm(EquippedWeapon* instance, void* form, InstanceData* data);
bool AIProcess_GetEquippedWeapon(void* aiProcess, BGSEquipIndex equipIndex, EquippedWeapon* weapon);
void EquippedWeaponData_StopLoopingFireSounds(WeaponData* data);
uint32_t* Actor_GetAttackEquipIndex(ActorStandIn* actor, uint32_t* out, uint32_t state);

static inline void ReleaseInstanceData(InstanceData* data)
{
    if (data)
    {
        uint32_t newCount = (uint32_t)_InterlockedDecrement(&data->refCount);
        if (newCount == 0)
            data->Release(1);
    }
}

static inline void ReleaseWeaponData(WeaponData* data)
{
    if (data)
    {
        uint32_t newCount = (uint32_t)_InterlockedDecrement(&data->refCount);
        if (newCount == 0)
            data->Unk08();
    }
}

// src: PC_PDB_2019 0x140e00870
void Actor_SetAttackState(ActorStandIn* actor, BGSEquipIndex equipIndex, uint32_t state)
{
    uint32_t previousState = (actor->flags >> 25) & 7u;

    EquippedWeapon weapon;
    BGSObjectInstance_ctor_TESForm(&weapon, 0, 0);
    weapon.unk10 = 0;
    weapon.unk18 = 0xffffffffu;
    weapon.weaponData = 0;

    if (actor->aiProcess && AIProcess_GetEquippedWeapon(actor->aiProcess, equipIndex, &weapon))
    {
        previousState = weapon.weaponData->attackState;
        weapon.weaponData->attackState = state;
        if (previousState == 0x10u && (uint32_t)(state - 0xfu) > 1u)
            EquippedWeaponData_StopLoopingFireSounds(weapon.weaponData);
    }

    WeaponData* previousWeaponData = 0;

    if ((uint32_t)(state - 1u) <= 5u)
    {
        EquippedWeapon other;
        BGSObjectInstance_ctor_TESForm(&other, 0, 0);
        other.unk10 = 0;
        other.unk18 = 0xffffffffu;
        other.weaponData = 0;

        if (weapon.form != 0)
        {
            int32_t currentState = (int32_t)((actor->flags >> 25) & 7u);
            if (currentState > 0 && previousState != currentState)
            {
                void* aiProcess = actor->aiProcess;
                uint32_t outIndex;
                uint32_t* indexPointer = Actor_GetAttackEquipIndex(actor, &outIndex, currentState);
                BGSEquipIndex indexValue;
                indexValue.m_index = *indexPointer;
                if (AIProcess_GetEquippedWeapon(aiProcess, indexValue, &other))
                    other.weaponData->attackState = 0;
                previousWeaponData = other.weaponData;
            }
        }

        actor->flags &= ~(7u << 25);
        actor->flags |= (state & 7u) << 25;

        ReleaseWeaponData(previousWeaponData);
        ReleaseInstanceData(other.instanceData);
    }
    else if ((uint32_t)(previousState - 1u) <= 5u)
    {
        actor->flags &= ~(7u << 25);
    }

    ReleaseWeaponData(weapon.weaponData);
    ReleaseInstanceData(weapon.instanceData);
}
}   // namespace ns_Actor_SetAttackState

// @f4 0x140e00a20
namespace ns_Actor_IsAttacking {
class BGSKeyword;
class BGSLocation;
class TESForm;
struct ActorCPMEvent;
struct BSMovementDataChangedEvent;
struct BSSubGraphActivationUpdate;
class BSTransformDeltaEvent;
class MovementMessageUpdateRequestImmediate;
class bhkCharacterMoveFinishEvent;
class bhkCharacterStateChangeEvent;
class bhkNonSupportContactEvent;
namespace PerkValueEvents {
    struct PerkEntryUpdatedEvent;
    struct PerkValueChangedEvent;
}

// src: PC_PDB_2019 0x140e00a20
class BGSEquipIndex {
public:
    unsigned int uiIndex;
};

// src: PC_PDB_2019 0x140e007c0
enum ATTACK_STATE_ENUM {
    ATTACK_STATE_NONE = 0
};

// src: PC_PDB_2019 0x1402f7b50
class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
    virtual ~TBO_InstanceData();
};

// src: PC_PDB_2019 0x1402f7b50
class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* pData = pInstanceData;
        if (pData && _InterlockedDecrement(reinterpret_cast<long*>(&pData->uiRefCount)) == 0) {
            delete pData;
        }
    }

    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

namespace BSContainer {
    // src: PC_PDB_2019 0x140e0ba90
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

extern "C" BSContainer::ForEachResult AIProcess_ForEachEquippedItem_lambda_be16747a(
    const AIProcess* apProcess, unsigned char acFormType, const void* apVisitor);

template <class Func>
inline BSContainer::ForEachResult ForEachEquippedWeapon(
    const AIProcess* apProcess, const Func& aFunc)
{
    auto wrapper = [&aFunc](const BGSObjectInstance& aItem, ATTACK_STATE_ENUM aState) -> BSContainer::ForEachResult {
        return aFunc(aItem, aState);
    };
    return AIProcess_ForEachEquippedItem_lambda_be16747a(apProcess, 0x2b, &wrapper);
}

// src: PC_PDB_2019 0x140e00a20
class Actor
    : public TESObjectREFR
    , public MagicTarget
    , public ActorState
    , public BSTEventSink<BSMovementDataChangedEvent>
    , public BSTEventSink<BSTransformDeltaEvent>
    , public BSTEventSink<BSSubGraphActivationUpdate>
    , public BSTEventSink<bhkCharacterMoveFinishEvent>
    , public BSTEventSink<bhkNonSupportContactEvent>
    , public BSTEventSink<bhkCharacterStateChangeEvent>
    , public IPostAnimationChannelUpdateFunctor
    , public BSTEventSource<MovementMessageUpdateRequestImmediate>
    , public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>
    , public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>
    , public BSTEventSource<ActorCPMEvent> {
public:
    ATTACK_STATE_ENUM GetAttackState(BGSEquipIndex aEquipIndex) const;
    bool IsAttacking(BGSEquipIndex aEquipIndex) const;

    template <class Func>
    BSContainer::ForEachResult ForEachActiveAttack(const Func& aFunc) const
    {
        bool bHasMeleeAttack = false;
        auto check = [&bHasMeleeAttack, &aFunc](const BGSObjectInstance& aItem, ATTACK_STATE_ENUM aState) -> BSContainer::ForEachResult {
            bHasMeleeAttack = true;
            return aFunc(aItem, aState);
        };
        BSContainer::ForEachResult result = ForEachEquippedWeapon(pCurrentProcess, check);
        if (result == BSContainer::kContinue && !bHasMeleeAttack && nMeleeAttackState != 0) {
            BGSObjectInstance unarmed(nullptr, nullptr);
            result = aFunc(unarmed, static_cast<ATTACK_STATE_ENUM>(nMeleeAttackState));
        }
        return result;
    }

    unsigned int m_uFlags;
    float fUpdateTargetTimer;
    NiPoint3 EditorLocCoord;
    NiPoint3 EditorLocRot;
    TESForm* pEditorLocForm;
    BGSLocation* pEditorLocation;
    AIProcess* pCurrentProcess;
};

// src: PC_PDB_2019 0x140e00a20
bool Actor::IsAttacking(BGSEquipIndex aEquipIndex) const
{
    bool bResult = false;
    if (aEquipIndex.uiIndex != static_cast<unsigned int>(-1)) {
        bResult = GetAttackState(aEquipIndex) != ATTACK_STATE_NONE;
    } else {
        bResult = ForEachActiveAttack([](const BGSObjectInstance&, ATTACK_STATE_ENUM) -> BSContainer::ForEachResult {
            return BSContainer::kStop;
        }) == BSContainer::kStop;
    }
    return bResult;
}
}   // namespace ns_Actor_IsAttacking

// @f4 0x140e00ae0
namespace ns_Actor_IsMidAttack {
class BGSEquipIndex
{
public:
    uint32_t uiIndex;
};

enum ATTACK_STATE_ENUM : uint32_t
{
    kDraw = 1,
    kHit = 3,
    kBash = 6,
    kFirstGunAttack = 8,
    kLastGunAttack = 12,
    kRangedAttackEnter = 15,
    kRangedAttackLoop = 16
};

namespace BSContainer
{
    enum ForEachResult { kStop, kContinue };
}

struct MidAttackPredicate
{
    bool operator()(ATTACK_STATE_ENUM state) const
    {
        bool midAttack = false;
        if (state >= kDraw && state <= kHit)
            midAttack = true;
        else if (state == kBash)
            midAttack = true;
        else if (state >= kFirstGunAttack && state <= kLastGunAttack)
            midAttack = true;
        else if (state >= kRangedAttackEnter && state <= kRangedAttackLoop)
            midAttack = true;
        return midAttack;
    }
};

class Actor
{
public:
    ATTACK_STATE_ENUM GetAttackState(BGSEquipIndex slot) const;
    bool IsMidAttack(BGSEquipIndex slot) const;
};

// Visits equipped attacks, falling back to the unarmed state when necessary.
extern "C" BSContainer::ForEachResult Actor_ForEachAttackState_lambda_cc6d2370(const Actor*, const MidAttackPredicate&);

// src: PC_PDB_2019 0x140e00ae0
bool Actor::IsMidAttack(BGSEquipIndex slot) const
{
    if (slot.uiIndex != 0xffffffffu)
        return MidAttackPredicate()(GetAttackState(slot));
    return Actor_ForEachAttackState_lambda_cc6d2370(this, MidAttackPredicate()) == BSContainer::kStop;
}
}   // namespace ns_Actor_IsMidAttack

// @f4 0x140e00b50
namespace ns_Actor_IsStartingAttack {
class BGSEquipIndex
{
public:
    unsigned int uiIndex;
};

enum ATTACK_STATE_ENUM : uint32_t { kBash = 6, kRangedAttackEnter = 15 };
namespace BSContainer
{
    enum ForEachResult { kStop, kContinue };
}

struct StartingAttackPredicate
{
    bool operator()(ATTACK_STATE_ENUM state) const
    {
        bool starting = false;
        if (state >= 1 && state <= 2)
            starting = true;
        else if (state == kBash)
            starting = true;
        else if (state >= 8 && state <= 11)
            starting = true;
        else if (state == kRangedAttackEnter)
            starting = true;
        return starting;
    }
};

class Actor
{
public:
    ATTACK_STATE_ENUM GetAttackState(BGSEquipIndex slot) const;
    bool IsStartingAttack(BGSEquipIndex slot) const;
};

// Tests equipped weapon states and, when necessary, the actor's unarmed state.
extern "C" BSContainer::ForEachResult Actor_ForEachAttackState_lambda_3ce878d4(const Actor*, const StartingAttackPredicate&);

// src: PC_PDB_2019 0x140e00b50
bool Actor::IsStartingAttack(BGSEquipIndex slot) const
{
    if (slot.uiIndex != 0xffffffffu)
        return StartingAttackPredicate()(GetAttackState(slot));
    return Actor_ForEachAttackState_lambda_3ce878d4(this, StartingAttackPredicate()) == BSContainer::kStop;
}
}   // namespace ns_Actor_IsStartingAttack

// @f4 0x140e00bc0
namespace ns_Actor_IsPowerAttacking {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x130];
    int m130; // +0x130
    uint8_t pad134[0x1cc];
    void* m300; // +0x300
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x28];
    unsigned int m28; // +0x28
};

extern unsigned char BGSAttackData_spNull[];
Object2* AIProcess_GetAttackData(void*);

bool Actor_IsPowerAttacking(Object* apArg1)
{
    if ((apArg1->m130 & 0xe000000) != 0)
    {
        Object2* value2;
        if (apArg1->m300 != 0)
        {
            auto t1 = apArg1->m300;
            Object2* result = (Object2*)AIProcess_GetAttackData(t1);
            value2 = result;
        }
        else
        {
            value2 = (Object2*)BGSAttackData_spNull;
        }
        if (value2->m0 != 0)
        {
            if ((((uint8_t)(value2->m0->m28 >> 2) & 1)) != 0)
            {
                return true;
            }
        }
    }
    return false;
}
}   // namespace ns_Actor_IsPowerAttacking

// @f4 0x140e00c10
namespace ns_Actor_IsMeleeAttacking {
bool Actor_IsMeleeAttacking(const void* self)
{
    return (*reinterpret_cast<const uint32_t*>(static_cast<const unsigned char*>(self) + 0x130) & 0xe000000u) != 0;
}
}   // namespace ns_Actor_IsMeleeAttacking

// @f4 0x140e00c30
namespace ns_Actor_IsStartingMeleeAttack {
// addr: 0x140e00c30
// src: reasoned name

struct LocalS {
    char pad[0x130];
    volatile uint32_t flags;
};

bool Actor_IsStartingMeleeAttack(LocalS* self)
{
    uint32_t v = (self->flags >> 25) & 7;
    return (v - 1) <= 1;
}
}   // namespace ns_Actor_IsStartingMeleeAttack

// @f4 0x140e00c50
namespace ns_Actor_IsMidMeleeAttack {
struct Object {
    uint8_t pad0[0x130];
    uint32_t flags;
};

static inline bool CheckVal(uint32_t v)
{
    return (v - 1) <= 2;
}

bool Actor_IsMidMeleeAttack(const Object* obj)
{
    uint32_t v = (obj->flags >> 25) & 7;
    return v == 1 || v == 2 || v == 3;
}
}   // namespace ns_Actor_IsMidMeleeAttack

// @f4 0x140e00c70
namespace ns_Actor_IsRangedAttacking {
class BGSEquipIndex
{
public:
    uint32_t uiIndex;
};

enum ATTACK_STATE_ENUM : uint32_t
{
    kFirstRangedAttack = 8,
    kLastRangedAttack = 17
};

namespace BSContainer
{
    enum ForEachResult { kStop, kContinue };
}

struct RangedAttackPredicate
{
    bool operator()(ATTACK_STATE_ENUM state) const
    {
        return state >= kFirstRangedAttack && state <= kLastRangedAttack;
    }
};

class Actor
{
public:
    ATTACK_STATE_ENUM GetAttackState(BGSEquipIndex slot) const;
    bool IsRangedAttacking(BGSEquipIndex slot) const;
};

// Visits equipped attacks, falling back to the unarmed state when necessary.
extern "C" BSContainer::ForEachResult Actor_ForEachAttackState_lambda_96379718(const Actor*, const RangedAttackPredicate&);

// src: PC_PDB_2019 0x140e00c70
bool Actor::IsRangedAttacking(BGSEquipIndex slot) const
{
    if (slot.uiIndex != 0xffffffffu)
        return RangedAttackPredicate()(GetAttackState(slot));
    return Actor_ForEachAttackState_lambda_96379718(this, RangedAttackPredicate()) == BSContainer::kStop;
}
}   // namespace ns_Actor_IsRangedAttacking

// @f4 0x140e00cb0
namespace ns_Actor_IsMidRangedAttack {
// Actor::IsMidRangedAttack  // src: PDB 1.10.155 0x140e00cb0

enum ATTACK_STATE_ENUM
{
    kAttackStateNone = 0,
    kAttackState8 = 8,
    kAttackState9 = 9,
    kAttackState10 = 10,
    kAttackState11 = 11,
    kAttackState12 = 12,
    kAttackState15 = 15,
    kAttackState16 = 16
};

class BGSEquipIndex
{
public:
    uint32_t index;
};

struct AttackStatePredicate
{
    bool found;
};

class Actor
{
public:
    ATTACK_STATE_ENUM GetAttackState(BGSEquipIndex equipIndex) const;
    bool IsMidRangedAttack(BGSEquipIndex equipIndex) const;
};

extern int Actor_ForEachAttackState_lambda_ef2f45a6(const Actor* actor, const void* functor);

bool Actor::IsMidRangedAttack(BGSEquipIndex equipIndex) const
{
    if (equipIndex.index != 0xFFFFFFFF) {
        ATTACK_STATE_ENUM state = GetAttackState(equipIndex);
        bool midRanged = false;
        if (state >= kAttackState8 && state <= kAttackState12) {
            midRanged = true;
        } else if (state == kAttackState15 || state == kAttackState16) {
            midRanged = true;
        }
        return midRanged;
    }

    AttackStatePredicate predicate = {};
    return !Actor_ForEachAttackState_lambda_ef2f45a6(this, &predicate);
}
}   // namespace ns_Actor_IsMidRangedAttack

// @f4 0x140e00d10
namespace ns_Actor_IsBashing {
extern "C" {
    bool Actor_IsBashing(void* param_rcx);
}

extern "C" bool Actor_IsBashing(void* param_rcx) {
    struct UnkStruct {
        uint8_t unk00[0x130];
        uint32_t field_130;
    };

    UnkStruct* self = (UnkStruct*)param_rcx;
    uint32_t val = self->field_130;
    bool result = ((val & 0x0e000000) == 0x0c000000);

    return result;
}
}   // namespace ns_Actor_IsBashing

// @f4 0x140e00d30
namespace ns_Actor_IsBlindFiring {
extern "C" int BGSEquipIndex_INVALID;
extern "C" bool Actor_IsAttacking(void* self, int value);

struct Cls {
    uint8_t unk00[0x134];
    uint32_t flags;
};

extern "C" bool Actor_IsBlindFiring(Cls* self)
{
    uint32_t v = (self->flags >> 0xb) & 7;
    if (v - 2 <= 3) {
        if (Actor_IsAttacking(self, BGSEquipIndex_INVALID)) {
            uint32_t w = (self->flags >> 0xe) & 0xf;
            if ((w - 6) & 0xfffffffd) {
                return true;
            }
        }
    }
    return false;
}
}   // namespace ns_Actor_IsBlindFiring

// @f4 0x140e00d90
namespace ns_Actor_IsStartingAction {
// src: PC_PDB_2019 0x140e00d90

enum ATTACK_STATE_ENUM {
    kAttackState_None = 0,
    kAttackState_Draw = 1,
    kAttackState_Swing = 2,
    kAttackState_Hit = 3,
    kAttackState_NextAttack = 4,
    kAttackState_FollowThrough = 5,
    kAttackState_Bash = 6,
    kAttackState_BowDraw = 8,
    kAttackState_BowAttached = 9,
    kAttackState_BowDrawn = 10,
    kAttackState_BowReleasing = 11,
    kAttackState_BowReleased = 12,
    kAttackState_Fire = 15
};

class BGSEquipIndex {
public:
    unsigned int index;
};

extern "C" BGSEquipIndex BGSEquipIndex_INVALID;

class MagicItem;
class Actor;

extern "C" int Actor_ForEachAttackState_lambda_3ce878d4(const Actor* actor, void* lambda);

class IAnimationGraphManagerHolder {
public:
    virtual void vfn0() {}
    virtual void vfn1() {}
    virtual void vfn2() {}
    virtual void vfn3() {}
    virtual void vfn4() {}
    virtual void vfn5() {}
    virtual void vfn6() {}
    virtual void vfn7() {}
    virtual void vfn8() {}
    virtual void vfn9() {}
    virtual void vfn10() {}
    virtual void vfn11() {}
    virtual void vfn12() {}
    virtual void vfn13() {}
    virtual void vfn14() {}
    virtual void vfn15() {}
    virtual void vfn16() {}
    virtual bool GetGraphVariableImpl(unsigned int index, bool& val) const = 0;

    bool GetGraphVariable(unsigned int index, bool& val) const {
        return GetGraphVariableImpl(index, val);
    }
};

class TESObjectREFRBase {
public:
    virtual ~TESObjectREFRBase() {}
    char pad08[0x40];
};

class TESObjectREFR : public TESObjectREFRBase, public IAnimationGraphManagerHolder {
public:
    char pad50[296 - 0x50];
};

class ActorState {
public:
    virtual ~ActorState() {}
    unsigned int flags0;
    unsigned int weaponState : 3;
    unsigned int padBits3 : 6;
    unsigned int bit9 : 1;
    unsigned int padBits10 : 4;
    unsigned int sitSleepState : 4;
    unsigned int padBits18 : 14;

    bool IsBit9() const { return bit9 != 0; }
    unsigned int GetSitSleepState() const { return sitSleepState; }
};

class Actor : public TESObjectREFR, public ActorState {
public:
    ATTACK_STATE_ENUM GetAttackState(BGSEquipIndex index) const;
    bool IsCasting(MagicItem* item);

    static bool CheckState(ATTACK_STATE_ENUM state) {
        bool b = false;
        if (state >= kAttackState_Draw && state <= kAttackState_Swing)
            b = true;
        else if (state == kAttackState_Bash)
            b = true;
        else if (state >= kAttackState_BowDraw && state <= kAttackState_BowReleasing)
            b = true;
        else if (state == kAttackState_Fire)
            b = true;
        return b;
    }

    bool IsStartingAttack(BGSEquipIndex index) const {
        if (index.index != (unsigned int)-1)
            return CheckState(GetAttackState(index));
        bool found;
        memset(&found, 0, sizeof(found));
        return Actor_ForEachAttackState_lambda_3ce878d4(this, &found) == 0;
    }

    bool IsStartingAction();
};

bool Actor::IsStartingAction() {
    bool bresult = false;
    if (IsStartingAttack(BGSEquipIndex_INVALID) ||
        GetSitSleepState() == 4 ||
        IsCasting(0) ||
        IsBit9())
    {
        return true;
    }
    GetGraphVariable(0x15, bresult);
    return bresult;
}
}   // namespace ns_Actor_IsStartingAction

// @f4 0x140e00e60
namespace ns_Actor_IsMidAction {
extern uint32_t BGSEquipIndex_INVALID;

struct Holder {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Query(uint32_t what, uint8_t* result);
};

struct Target {
    uint8_t pad0[0x48];
    Holder holder;
    uint8_t pad1[0x134 - 0x48 - sizeof(Holder)];
    int32_t flags;

    bool Check_Actor_IsAttacking(uint32_t id);
    bool Check_Actor_IsCasting(uint32_t id);
    uint8_t Actor_IsMidAction();
};

uint8_t Target::Actor_IsMidAction()
{
    uint8_t result = 0;
    if (Check_Actor_IsAttacking(BGSEquipIndex_INVALID) || ((uint32_t)flags & 0x3c000) == 0x10000 || Check_Actor_IsCasting(0) || (bool)(((uint32_t)flags >> 9) & 1))
        return true;
    holder.Query(0x15, &result);
    return result;
}
}   // namespace ns_Actor_IsMidAction

// @f4 0x140e00ee0
namespace ns_Actor_CanMeleeAttack {
// src: PC_PDB_2019 (BGSEquipIndex)
class BGSEquipIndex
{
public:
    unsigned int uiIndex;
};

extern const BGSEquipIndex BGSEquipIndex_INVALID;   // the default (right hand) equip index

// src: PC_PDB_2019 (TESRace: its race data flags at 0x1d8; the flag name is assumed)
class TESRace
{
public:
    char cData[0x1d8];
    unsigned int uiRaceFlags;   // 0x1d8

    bool GetAttacksWhileKnockedDown() const { return (uiRaceFlags >> 7) & 1; }
};

// src: PC_PDB_2019 (Actor: its actor-state flags at 0x130, pRace 0x418, uiFlags 0x43c)
class Actor
{
public:
    bool CanMeleeAttack() const;
    bool IsKnockedDown() const;
    bool IsStartingAttack(BGSEquipIndex aEquipIndex) const;
    bool IsAttackReady() const;

    unsigned int GetWeaponState() const { return (uiActorFlags >> 25) & 7; }
    bool IsPlayerControlsDisabled() const { return (uiFlags >> 20) & 1; }

    char cData000[0x130];
    unsigned int uiActorFlags;               // 0x130
    char cData134[0x418 - 0x134];
    TESRace* pRace;                          // 0x418
    char cData420[0x43c - 0x420];
    unsigned int uiFlags;                // 0x43c
};

// Whether the actor can start a melee attack now.
// src: PC_PDB_2019 0x140e00ee0
bool Actor::CanMeleeAttack() const
{
    bool bResult = false;
    if (!IsPlayerControlsDisabled() && (!IsKnockedDown() || pRace->GetAttacksWhileKnockedDown()))
    {
        const unsigned int uiWeaponState = GetWeaponState();
        if ((uiWeaponState == 0 || uiWeaponState == 4) && !IsStartingAttack(BGSEquipIndex_INVALID))
            bResult = IsAttackReady();
    }
    return bResult;
}
}   // namespace ns_Actor_CanMeleeAttack

// @f4 0x140e00f60
namespace ns_Actor_CanRangedAttack {
template <class T>
inline const T& FieldAt(const void* object, size_t offset)
{
    return *reinterpret_cast<const T*>(static_cast<const char*>(object) + offset);
}

class BGSEquipIndex
{
public:
    uint32_t index;
};

enum ATTACK_STATE_ENUM { kNoAttack = 0, kAttackState13 = 13, kAttackState17 = 17 };

class Actor
{
public:
    bool AttackingDisabled() const { return ((FieldAt<uint32_t>(this, 0x43c) >> 20) & 1) != 0; }
    ATTACK_STATE_ENUM GetAttackState(BGSEquipIndex slot) const;
    bool IsAttackReady() const;
    bool CanRangedAttack(BGSEquipIndex slot) const;
};

// src: PC_PDB_2019 0x140e00f60
bool Actor::CanRangedAttack(BGSEquipIndex slot) const
{
    if (AttackingDisabled())
        return false;

    switch (GetAttackState(slot)) {
    case kNoAttack:
    case kAttackState13:
    case kAttackState17:
        return IsAttackReady();
    default:
        return false;
    }
}
}   // namespace ns_Actor_CanRangedAttack

// @f4 0x140e00fb0
namespace ns_Actor_CanThrow {
class BGSEquipIndex
{
public:
    unsigned int uiIndex;                   // +0x00
};

class Actor
{
public:
    bool CanThrow(BGSEquipIndex aEquipIndex) const;
    bool IsStartingAttack(BGSEquipIndex aEquipIndex) const;
    bool IsAttackReady() const;

    unsigned char m_pad_0000[0x134];        // +0x0000
    unsigned int m_actionFlags;             // +0x0134
    unsigned char m_pad_0138[0x43c - 0x138];// +0x0138
    unsigned int uiFlags;                   // +0x043c
};

// src: PC_PDB_2019 0x140e00fb0
bool Actor::CanThrow(BGSEquipIndex aEquipIndex) const
{
    const bool bThrowBlocked = ((uiFlags >> 0x14) & 1) != 0;
    bool bCanThrow = false;

    if (!bThrowBlocked && (m_actionFlags & 0x3c000) != 0x10000)
    {
        if (!IsStartingAttack(aEquipIndex))
            bCanThrow = IsAttackReady();
    }

    return bCanThrow;
}
}   // namespace ns_Actor_CanThrow

// @f4 0x140e01000
namespace ns_Actor_CanBash {
// True when the 3-bit state at bits 25-27 of +0x130 is clear, Actor_IsAttackReady agrees and bit 20 of +0x43c is clear.
// Real names unknown.

struct Object
{
    bool Actor_CanBash();
    bool Actor_IsAttackReady();
    bool IsBlocked() const { return blocked; }

    char unk000[0x130];
    uint32_t unk130Low : 25;     // 130
    uint32_t state : 3;
    uint32_t unk130High : 4;
    char unk134[0x43c - 0x134];
    uint32_t unk43cLow : 20;     // 43c
    uint32_t blocked : 1;
    uint32_t unk43cHigh : 11;
};

bool Object::Actor_CanBash()
{
    bool result = false;
    if (state == 0 && Actor_IsAttackReady() && !IsBlocked())
        result = true;
    return result;
}
}   // namespace ns_Actor_CanBash

// @f4 0x140e01060
namespace ns_Actor_CanParry {
template <class T>
inline const T& FieldAt(const void* object, size_t offset)
{
    return *reinterpret_cast<const T*>(static_cast<const char*>(object) + offset);
}

class Actor
{
public:
    bool IsStaggered() const { return ((FieldAt<uint32_t>(this, 0x134) >> 9) & 1) != 0; }
    unsigned MeleeState() const { return (FieldAt<uint32_t>(this, 0x130) >> 25) & 7; }
    bool IsMeleeAttacking() const { return MeleeState() != 0; }
    bool CanParry() const;
};

// src: PC_PDB_2019 0x140e01060
bool Actor::CanParry() const
{
    bool canParry = false;
    const unsigned state = MeleeState();
    if (!IsMeleeAttacking() || (state != 1 && state != 2)) {
        if (!IsStaggered())
            canParry = true;
    }
    return canParry;
}
}   // namespace ns_Actor_CanParry

// @f4 0x140e010a0
namespace ns_Actor_CanCast {
struct Sub {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void GetBool(const void* key, bool* out);
};

struct Owner {
    char pad00[0x48];
    Sub sub;                  // 0x48
    char pad_[0x43c - 0x48 - sizeof(Sub)];
    uint32_t flags;                     // 0x43c
    bool Bit21() const { return (flags >> 21) & 1; }
};

extern char FixedStrings_strIsLeftCastReady;
extern char FixedStrings_strIsRightCastReady;

bool Actor_CanCast(Owner* self, uint32_t which)
{
    if (!self->Bit21()) {
        switch (which) {
        case 0: {
            bool value = false;
            self->sub.GetBool(&FixedStrings_strIsLeftCastReady, &value);
            return value;
        }
        case 1: {
            bool value = false;
            self->sub.GetBool(&FixedStrings_strIsRightCastReady, &value);
            return value;
        }
        case 3:
            return true;
        }
    }
    return false;
}
}   // namespace ns_Actor_CanCast

// @f4 0x140e01130
namespace ns_Actor_CanEquip {
// src: reasoned layout from this function: the object at +0x48 (slot 17 answers a query into a flag)
class FlagQueryTarget {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17(uint32_t query, bool* result);
};

// src: reasoned layout from this function: the owner (the queried object at +0x48)
struct FlagQueryOwner {
    uint8_t unk00[0x48];
    FlagQueryTarget target;   // 48
};

// src: the function's name is not known. Asks the +0x48 object's slot 17 for query 0x14, starting from true.
bool Actor_CanEquip(FlagQueryOwner* owner)
{
    bool result = true;
    owner->target.v17(0x14, &result);
    return result;
}
}   // namespace ns_Actor_CanEquip

// @f4 0x140e01170
namespace ns_Actor_StopAttack {
class Actor;
class BGSEquipIndex
{
public:
    uint32_t uiIndex;
};

enum ATTACK_STATE_ENUM : uint32_t
{
    ATTACK_STATE_NONE = 0
};

class LocalActor
{
public:
    int ForEachAttackState(void** callback);
};

class Actor : public LocalActor
{
public:
    ATTACK_STATE_ENUM GetAttackState(BGSEquipIndex aEquipIndex) const;
    // src: PC_PDB_2019 0x140e01170
    void StopAttack(BGSEquipIndex aEquipIndex);
};

void StopActorAttack_Actor_Combat(Actor* actor, BGSEquipIndex aEquipIndex, ATTACK_STATE_ENUM attackState);

void Actor::StopAttack(BGSEquipIndex aEquipIndex)
{
    if (aEquipIndex.uiIndex != 0xFFFFFFFF)
    {
        ATTACK_STATE_ENUM attackState = GetAttackState(aEquipIndex);
        StopActorAttack_Actor_Combat(this, aEquipIndex, attackState);
    }
    else
    {
        Actor* actor = this;
        ForEachAttackState((void**)&actor);
    }
}
}   // namespace ns_Actor_StopAttack

// @f4 0x140e012e0
namespace ns_Actor_StartMeleeAttack {
struct BGSEquipIndex {
    uint32_t uiIndex;
};

struct BGSAttackData {
    uint8_t pad00[0x28];
    uint32_t flags;
};

template <class T>
struct NiPointer {
    T* m_pObject;
};

struct TESObjectWEAP;

struct BGSObjectInstanceT_TESObjectWEAP {
    uint8_t data[0x10];
};

struct RefCounted {
    void** vtable;
    long count;
};

struct Actor {
    void SetAttackState(BGSEquipIndex aEquipIndex, int state, uint32_t info);
    BGSObjectInstanceT_TESObjectWEAP Actor_GetCurrentItem_TESObjectWEAP_43(BGSEquipIndex aEquipIndex) const;
    void StartMeleeAttack(BGSEquipIndex aEquipIndex, NiPointer<BGSAttackData> const& arspAttackData);
};

struct CombatThreatMap {
    void AddThreat(Actor* actor, BGSObjectInstanceT_TESObjectWEAP const& weapon, NiPointer<BGSAttackData> const& attackData);
};

extern CombatThreatMap* BSTSingletonSDMBase_pinstanceS_CombatThreatMap;

// src: PC_PDB_2019 0x140e012e0
void Actor::StartMeleeAttack(BGSEquipIndex aEquipIndex, NiPointer<BGSAttackData> const& arspAttackData)
{
    uint32_t info = arspAttackData.m_pObject->flags >> 1;
    int state = (info & 1) != 0 ? 6 : 1;

    SetAttackState(aEquipIndex, state, info);

    BGSObjectInstanceT_TESObjectWEAP weapon = Actor_GetCurrentItem_TESObjectWEAP_43(aEquipIndex);
    BSTSingletonSDMBase_pinstanceS_CombatThreatMap->AddThreat(this, weapon, arspAttackData);

    RefCounted* ref = *(RefCounted**)((uint8_t*)&weapon + 8);
    if (ref != nullptr)
    {
        if (_InterlockedDecrement(&ref->count) == 0)
            ((void (*)(RefCounted*, int))ref->vtable[0])(ref, 1);
    }
}
}   // namespace ns_Actor_StartMeleeAttack

// @f4 0x140e01370
namespace ns_Actor_AnticipateMeleeAttack {
struct BGSEquipIndex
{
    uint32_t uiIndex;
};

struct TESObjectWEAP;

template<class T>
struct BGSObjectInstanceT
{
    T* ptr;
    uint64_t handle;
};

struct AIProcess;
struct Actor;

struct RefCountedWeaponInstance
{
    virtual void Release(uint32_t flags);
    volatile long refCount;
};

struct Actor
{
    uint8_t pad0[0x300];
    AIProcess* pCurrentProcess;

    void AnticipateMeleeAttack(BGSEquipIndex aEquipIndex);
};

extern "C" NiPoint3* Actor_GetWeaponPosition(Actor* actor, NiPoint3* result, BGSEquipIndex aEquipIndex);
extern "C" void AIProcess_SaveWeaponLastPos(AIProcess* process, BGSEquipIndex aEquipIndex, NiPoint3* position);
extern "C" BGSObjectInstanceT<TESObjectWEAP>* Actor_GetCurrentItem_TESObjectWEAP_43(Actor* actor, BGSObjectInstanceT<TESObjectWEAP>* result, BGSEquipIndex aEquipIndex);
extern "C" Actor* Actor_FindMeleeTarget(Actor* actor, BGSObjectInstanceT<TESObjectWEAP>* weapon);
extern "C" void Actor_AnticipateHit(Actor* target, Actor* source);

// src: PC_PDB_2019 0x140e01370
void Actor::AnticipateMeleeAttack(BGSEquipIndex aEquipIndex)
{
    if (pCurrentProcess != 0)
    {
        NiPoint3 weaponPosition;
        NiPoint3* pos = Actor_GetWeaponPosition(this, &weaponPosition, aEquipIndex);
        AIProcess_SaveWeaponLastPos(pCurrentProcess, aEquipIndex, pos);
    }
    BGSObjectInstanceT<TESObjectWEAP> weapon;
    Actor_GetCurrentItem_TESObjectWEAP_43(this, &weapon, aEquipIndex);
    Actor* target = Actor_FindMeleeTarget(this, &weapon);
    RefCountedWeaponInstance* instance = (RefCountedWeaponInstance*)weapon.handle;
    if (instance != 0 && _InterlockedDecrement(&instance->refCount) == 0)
    {
        instance->Release(1);
    }
    if (target != 0)
    {
        Actor_AnticipateHit(target, this);
    }
}
}   // namespace ns_Actor_AnticipateMeleeAttack

// @f4 0x140e01410
namespace ns_Actor_MeleeAttack {
// Which hand or slot an item is equipped in.  src: modding community (Buffout 4 PDB)
struct BGSEquipIndex {
    uint32_t index;
};

class Actor;

// The queue of tasks run on the main thread.  src: modding community (Buffout 4 PDB)
class TaskQueueInterface {
public:
    // TaskQueueInterface::QueueActorMeleeAttack  // src: modding community (Buffout 4 PDB)
    void QueueActorMeleeAttack(Actor* actor, BGSEquipIndex equipIndex, bool power);
};

// The task queue singleton.  src: reasoned (.data)
extern TaskQueueInterface* TaskQueueInterface_pInstance;

// src: modding community (Buffout 4 PDB)
class Actor {
public:
    void MeleeAttack(BGSEquipIndex equipIndex, bool power);
};

// Queues a melee attack with the weapon in this slot.  src: modding community (Buffout 4 PDB)
void Actor::MeleeAttack(BGSEquipIndex equipIndex, bool power)
{
    TaskQueueInterface_pInstance->QueueActorMeleeAttack(this, equipIndex, power);
}
}   // namespace ns_Actor_MeleeAttack

// @f4 0x140e01440
namespace ns_Actor_StartPowerAttackCoolDown {
// Does nothing (an empty override or callback).
void Actor_StartPowerAttackCoolDown()
{
}
}   // namespace ns_Actor_StartPowerAttackCoolDown

// @f4 0x140e01450
namespace ns_Actor_IsPowerAttackCoolingDown {
class Actor;

bool Actor_IsPowerAttackCoolingDown(const Actor*)
{
    return false;
}
}   // namespace ns_Actor_IsPowerAttackCoolingDown

// @f4 0x140e01460
namespace ns_Actor_HandleHealthDamage {
class ActorValueInfo;

struct ActorValueList
{
    uint8_t unk00[0xd8];
    ActorValueInfo* tracked;
};

ActorValueList* BSTSingletonImplicit_ActorValue_QInstance();

class ActorValueOwner
{
public:
    virtual void V00();
    virtual float GetActorValue(const ActorValueInfo& info);
};

class InventoryItemOwner;

class TrackedActor
{
public:
    virtual void V000();
    virtual void V001();
    virtual void V002();
    virtual void V003();
    virtual void V004();
    virtual void V005();
    virtual void V006();
    virtual void V007();
    virtual void V008();
    virtual void V009();
    virtual void V010();
    virtual void V011();
    virtual void V012();
    virtual void V013();
    virtual void V014();
    virtual void V015();
    virtual void V016();
    virtual void V017();
    virtual void V018();
    virtual void V019();
    virtual void V020();
    virtual void V021();
    virtual void V022();
    virtual void V023();
    virtual void V024();
    virtual void V025();
    virtual void V026();
    virtual void V027();
    virtual void V028();
    virtual void V029();
    virtual void V030();
    virtual void V031();
    virtual void V032();
    virtual void V033();
    virtual void V034();
    virtual void V035();
    virtual void V036();
    virtual void V037();
    virtual void V038();
    virtual void V039();
    virtual void V040();
    virtual void V041();
    virtual void V042();
    virtual void V043();
    virtual void V044();
    virtual void V045();
    virtual void V046();
    virtual void V047();
    virtual void V048();
    virtual void V049();
    virtual void V050();
    virtual void V051();
    virtual void V052();
    virtual void V053();
    virtual void V054();
    virtual void V055();
    virtual void V056();
    virtual void V057();
    virtual void V058();
    virtual void V059();
    virtual void V060();
    virtual void V061();
    virtual void V062();
    virtual void V063();
    virtual void V064();
    virtual void V065();
    virtual void V066();
    virtual void V067();
    virtual void V068();
    virtual void V069();
    virtual void V070();
    virtual void V071();
    virtual void V072();
    virtual void V073();
    virtual void V074();
    virtual void V075();
    virtual void V076();
    virtual void V077();
    virtual void V078();
    virtual void V079();
    virtual void V080();
    virtual void V081();
    virtual void V082();
    virtual void V083();
    virtual void V084();
    virtual void V085();
    virtual void V086();
    virtual void V087();
    virtual void V088();
    virtual void V089();
    virtual void V090();
    virtual void V091();
    virtual void V092();
    virtual void V093();
    virtual void V094();
    virtual void V095();
    virtual void V096();
    virtual void V097();
    virtual void V098();
    virtual void V099();
    virtual void V100();
    virtual void V101();
    virtual void V102();
    virtual void V103();
    virtual void V104();
    virtual void V105();
    virtual void V106();
    virtual void V107();
    virtual void V108();
    virtual void V109();
    virtual void V110();
    virtual void V111();
    virtual void V112();
    virtual void V113();
    virtual void V114();
    virtual void V115();
    virtual void V116();
    virtual void V117();
    virtual void V118();
    virtual void V119();
    virtual void V120();
    virtual void V121();
    virtual void V122();
    virtual void V123();
    virtual void V124();
    virtual void V125();
    virtual void V126();
    virtual void V127();
    virtual void V128();
    virtual void V129();
    virtual void V130();
    virtual void V131();
    virtual void V132();
    virtual void V133();
    virtual void V134();
    virtual void V135();
    virtual void V136();
    virtual void V137();
    virtual void V138();
    virtual void V139();
    virtual void V140();
    virtual void V141();
    virtual void V142();
    virtual void V143();
    virtual void V144();
    virtual void V145();
    virtual void V146();
    virtual void V147();
    virtual void V148();
    virtual void V149();
    virtual void V150();
    virtual void V151();
    virtual void V152();
    virtual void V153();
    virtual void V154();
    virtual void V155();
    virtual void V156();
    virtual void V157();
    virtual void V158();
    virtual void V159();
    virtual void V160();
    virtual void V161();
    virtual void V162();
    virtual void V163();
    virtual void V164();
    virtual void V165();
    virtual void V166();
    virtual void V167();
    virtual void V168();
    virtual void V169();
    virtual void V170();
    virtual void V171();
    virtual void V172();
    virtual void V173();
    virtual void V174();
    virtual void V175();
    virtual void V176();
    virtual void V177();
    virtual void V178();
    virtual void V179();
    virtual void V180();
    virtual void V181();
    virtual void V182();
    virtual void V183();
    virtual void V184();
    virtual void V185();
    virtual void V186();
    virtual void V187();
    virtual void V188();
    virtual void V189();
    virtual void V190();
    virtual void V191();
    virtual bool V192(bool arg);

    uint8_t unk08[0x50];
    ActorValueOwner actorValues;

    void Actor_Kill(InventoryItemOwner* item, float amount, bool arg4, bool arg5);
    void Actor_HandleHealthDamage(InventoryItemOwner* item, float amount);
};

void TrackedActor::Actor_HandleHealthDamage(InventoryItemOwner* item, float amount)
{
    if (V192(false))
        return;
    ActorValueList* list = BSTSingletonImplicit_ActorValue_QInstance();
    if (actorValues.GetActorValue(*list->tracked) > 0.0f)
        return;
    Actor_Kill(item, amount, true, false);
}
}   // namespace ns_Actor_HandleHealthDamage

// @f4 0x140e015c0
namespace ns_Actor_CalculateCachedDPS {
template <class T> struct NiPointer
{
	operator T*() const { return m_pObject; }
	T* m_pObject;
};

struct Object;
struct Type1_300;
struct Type2_58;

struct Object
{
	char pad00[0x300];
	Type1_300* p300;
};

struct Type1_300
{
	char pad00[0x58];
	NiPointer<Type2_58> p58;
};

struct Type2_58
{
	char pad00[0x10];
	float f10;
	char pad14[0x18];
	unsigned int u2c;
};

float Actor_CalculateDamagePerSecond(Object*, unsigned int);

void Actor_CalculateCachedDPS(Object* apThis)
{
	float r0 = Actor_CalculateDamagePerSecond(apThis, 0);
	Type1_300* v0 = (Type1_300*)apThis->p300;
	Type2_58* v1 = v0 ? (Type2_58*)v0->p58 : 0;
	if (v1)
	{
	v1->u2c = v1->u2c | 8;
	v1->f10 = r0;
	}
}
}   // namespace ns_Actor_CalculateCachedDPS

// @f4 0x140e01600
namespace ns_Actor_GetAimModel {
// Which hand or slot an item is equipped in.  src: modding community (Buffout 4 PDB)
struct BGSEquipIndex {
    uint32_t index;
};

class TESAmmo;
class BGSAimModel;

// An actor's AI state.  src: modding community (Buffout 4 PDB)
class AIProcess {
public:
    // AIProcess::SetCurrentAmmoCount  // src: modding community (Buffout 4 PDB)
    void AIProcess_SetCurrentAmmoCount(BGSEquipIndex equipIndex, uint32_t count);
    // AIProcess::GetCurrentAmmoCount  // src: modding community (Buffout 4 PDB)
    uint32_t AIProcess_GetCurrentAmmoCount(BGSEquipIndex equipIndex);
    // AIProcess::GetAimModel  // src: modding community (Buffout 4 PDB)
    BGSAimModel* GetAimModel(BGSEquipIndex equipIndex);
    TESAmmo* GetCurrentAmmo(BGSEquipIndex equipIndex) const;
};

// src: modding community (Buffout 4 PDB)
class Actor {
public:
    BGSAimModel* GetAimModel(BGSEquipIndex equipIndex);

    uint8_t pad000[0x300];
    AIProcess* currentProcess;  // src: modding community
};

// The aim model for one equip slot (none without AI).  src: modding community (Buffout 4 PDB)
BGSAimModel* Actor::GetAimModel(BGSEquipIndex equipIndex)
{
    if (currentProcess) {
        return currentProcess->GetAimModel(equipIndex);
    }
    return 0;
}
}   // namespace ns_Actor_GetAimModel

// @f4 0x140e03ce0
namespace ns_Actor_StartKillMove {
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const Handle& aRhs) : Handle(aRhs) {}
    BSPointerHandle& operator=(const Handle& aRhs)
    {
        this->uiHandle = aRhs.uiHandle;
        return *this;
    }
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();

    uint64_t uiUnknown0;   // meaning unknown
    uint64_t uiUnknown8;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
    uint64_t uiUnknown70;   // meaning unknown
    uint64_t uiUnknown78;   // meaning unknown
    uint64_t uiUnknown80;   // meaning unknown
    uint64_t uiUnknown88;   // meaning unknown
    uint64_t uiUnknown90;   // meaning unknown
    uint64_t uiUnknown98;   // meaning unknown
    uint64_t uiUnknownA0;   // meaning unknown
    uint64_t uiUnknownA8;   // meaning unknown
    uint64_t uiUnknownB0;   // meaning unknown
    uint64_t uiUnknownB8;   // meaning unknown
    uint64_t uiUnknownC0;   // meaning unknown
    uint64_t uiUnknownC8;   // meaning unknown
    uint64_t uiUnknownD0;   // meaning unknown
    uint64_t uiUnknownD8;   // meaning unknown
    uint64_t uiUnknownE0;   // meaning unknown
    uint64_t uiUnknownE8;   // meaning unknown
    uint64_t uiUnknownF0;   // meaning unknown
    uint64_t uiUnknownF8;   // meaning unknown
    uint64_t uiUnknown100;   // meaning unknown
};

class AIProcess {
public:
    void StartDeferredKill(bool abFlag);
};

class Actor;
int Actor_GetProcessLevel(Actor* apActor);
void AIProcess_StartKillMoveTimer(AIProcess* apProcess);
extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;

class Actor : public TESObjectREFR {
public:
    void StartKillMove(Actor* apAttacker);

    uint64_t uiUnknown108;   // meaning unknown
    uint64_t uiUnknown110;   // meaning unknown
    uint64_t uiUnknown118;   // meaning unknown
    uint64_t uiUnknown120;   // meaning unknown
    uint64_t uiUnknown128;   // meaning unknown
    uint64_t uiUnknown130;   // meaning unknown
    uint64_t uiUnknown138;   // meaning unknown
    uint64_t uiUnknown140;   // meaning unknown
    uint64_t uiUnknown148;   // meaning unknown
    uint64_t uiUnknown150;   // meaning unknown
    uint64_t uiUnknown158;   // meaning unknown
    uint64_t uiUnknown160;   // meaning unknown
    uint64_t uiUnknown168;   // meaning unknown
    uint64_t uiUnknown170;   // meaning unknown
    uint64_t uiUnknown178;   // meaning unknown
    uint64_t uiUnknown180;   // meaning unknown
    uint64_t uiUnknown188;   // meaning unknown
    uint64_t uiUnknown190;   // meaning unknown
    uint64_t uiUnknown198;   // meaning unknown
    uint64_t uiUnknown1A0;   // meaning unknown
    uint64_t uiUnknown1A8;   // meaning unknown
    uint64_t uiUnknown1B0;   // meaning unknown
    uint64_t uiUnknown1B8;   // meaning unknown
    uint64_t uiUnknown1C0;   // meaning unknown
    uint64_t uiUnknown1C8;   // meaning unknown
    uint64_t uiUnknown1D0;   // meaning unknown
    uint64_t uiUnknown1D8;   // meaning unknown
    uint64_t uiUnknown1E0;   // meaning unknown
    uint64_t uiUnknown1E8;   // meaning unknown
    uint64_t uiUnknown1F0;   // meaning unknown
    uint64_t uiUnknown1F8;   // meaning unknown
    uint64_t uiUnknown200;   // meaning unknown
    uint64_t uiUnknown208;   // meaning unknown
    uint64_t uiUnknown210;   // meaning unknown
    uint64_t uiUnknown218;   // meaning unknown
    uint64_t uiUnknown220;   // meaning unknown
    uint64_t uiUnknown228;   // meaning unknown
    uint64_t uiUnknown230;   // meaning unknown
    uint64_t uiUnknown238;   // meaning unknown
    uint64_t uiUnknown240;   // meaning unknown
    uint64_t uiUnknown248;   // meaning unknown
    uint64_t uiUnknown250;   // meaning unknown
    uint64_t uiUnknown258;   // meaning unknown
    uint64_t uiUnknown260;   // meaning unknown
    uint64_t uiUnknown268;   // meaning unknown
    uint64_t uiUnknown270;   // meaning unknown
    uint64_t uiUnknown278;   // meaning unknown
    uint64_t uiUnknown280;   // meaning unknown
    uint64_t uiUnknown288;   // meaning unknown
    uint64_t uiUnknown290;   // meaning unknown
    uint64_t uiUnknown298;   // meaning unknown
    uint64_t uiUnknown2A0;   // meaning unknown
    uint64_t uiUnknown2A8;   // meaning unknown
    uint64_t uiUnknown2B0;   // meaning unknown
    uint64_t uiUnknown2B8;   // meaning unknown
    uint64_t uiUnknown2C0;   // meaning unknown
    uint64_t uiUnknown2C8;   // meaning unknown
    uint64_t uiUnknown2D0;   // meaning unknown
    uint64_t uiUnknown2D8;   // meaning unknown
    uint64_t uiUnknown2E0;   // meaning unknown
    uint64_t uiUnknown2E8;   // meaning unknown
    uint64_t uiUnknown2F0;   // meaning unknown
    uint64_t uiUnknown2F8;   // meaning unknown
    AIProcess* pCurrentProcess;   // +300
    uint64_t uiUnknown308;   // meaning unknown
    uint64_t uiUnknown310;   // meaning unknown
    uint64_t uiUnknown318;   // meaning unknown
    uint64_t uiUnknown320;   // meaning unknown
    uint64_t uiUnknown328;   // meaning unknown
    uint64_t uiUnknown330;   // meaning unknown
    uint64_t uiUnknown338;   // meaning unknown
    uint64_t uiUnknown340;   // meaning unknown
    uint64_t uiUnknown348;   // meaning unknown
    uint64_t uiUnknown350;   // meaning unknown
    uint64_t uiUnknown358;   // meaning unknown
    uint64_t uiUnknown360;   // meaning unknown
    uint64_t uiUnknown368;   // meaning unknown
    uint64_t uiUnknown370;   // meaning unknown
    uint64_t uiUnknown378;   // meaning unknown
    uint32_t uiUnknown380;   // meaning unknown
    BSPointerHandle<Actor> hMyKiller;   // +384
    uint64_t uiUnknown388;   // meaning unknown
    uint64_t uiUnknown390;   // meaning unknown
    uint64_t uiUnknown398;   // meaning unknown
    uint64_t uiUnknown3A0;   // meaning unknown
    uint64_t uiUnknown3A8;   // meaning unknown
    uint64_t uiUnknown3B0;   // meaning unknown
    uint64_t uiUnknown3B8;   // meaning unknown
    uint64_t uiUnknown3C0;   // meaning unknown
    uint64_t uiUnknown3C8;   // meaning unknown
    uint64_t uiUnknown3D0;   // meaning unknown
    uint64_t uiUnknown3D8;   // meaning unknown
    uint64_t uiUnknown3E0;   // meaning unknown
    uint64_t uiUnknown3E8;   // meaning unknown
    uint64_t uiUnknown3F0;   // meaning unknown
    uint64_t uiUnknown3F8;   // meaning unknown
    uint64_t uiUnknown400;   // meaning unknown
    uint64_t uiUnknown408;   // meaning unknown
    uint64_t uiUnknown410;   // meaning unknown
    uint64_t uiUnknown418;   // meaning unknown
    uint64_t uiUnknown420;   // meaning unknown
    uint64_t uiUnknown428;   // meaning unknown
    uint64_t uiUnknown430;   // meaning unknown
    uint32_t uiUnknown438;   // meaning unknown
    uint32_t uiFlags;   // +43C
};

// src: PC_PDB_2019 0x140e03ce0
void Actor::StartKillMove(Actor* apAttacker)
{
    if (Actor_GetProcessLevel(this) == 0 || Actor_GetProcessLevel(this) == 1) {
        AIProcess_StartKillMoveTimer(pCurrentProcess);
        if (pCurrentProcess)
            pCurrentProcess->StartDeferredKill(false);
        uiFlags |= 0x4000;
        hMyKiller = apAttacker ? apAttacker->GetHandle() : BSUntypedPointerHandle_21_5_hNull;
    }
}
}   // namespace ns_Actor_StartKillMove

// @f4 0x140e03e20
namespace ns_Actor_InKillMove {
// src: reasoned name (a flag test: bit 14 of the uint32_t at offset 0x43c; its real name is not known yet).
uint8_t Actor_InKillMove(const void* object)
{
    return (*reinterpret_cast<const uint32_t*>(static_cast<const char*>(object) + 0x43c) & 0x4000) != 0;
}
}   // namespace ns_Actor_InKillMove

// @f4 0x140e03e40
namespace ns_Actor_StartDeferredKill {
struct Part;

// An object holding an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;
};

void AIProcess_StartDeferredKill(Part* part);

// Passes the part on when there is one.
void Actor_StartDeferredKill(Owner* owner)
{
    if (owner->part)
        AIProcess_StartDeferredKill(owner->part);
}
}   // namespace ns_Actor_StartDeferredKill

// @f4 0x140e03e60
namespace ns_Actor_AddDeferredKill {
extern "C" void AIProcess_AddDeferredKill(void* obj, void* param);

struct Actor_ClearProcessItems_Class
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_42;
    uint64_t unk_field_43;
    uint64_t unk_field_44;
    uint64_t unk_field_45;
    uint64_t unk_field_46;
    uint64_t unk_field_47;
    uint64_t unk_field_48;
    uint64_t unk_field_49;
    uint64_t unk_field_50;
    uint64_t unk_field_51;
    uint64_t unk_field_52;
    uint64_t unk_field_53;
    uint64_t unk_field_54;
    uint64_t unk_field_55;
    uint64_t unk_field_56;
    uint64_t unk_field_57;
    uint64_t unk_field_58;
    uint64_t unk_field_59;
    uint64_t unk_field_60;
    uint64_t unk_field_61;
    uint64_t unk_field_62;
    uint64_t unk_field_63;
    uint64_t unk_field_64;
    uint64_t unk_field_65;
    uint64_t unk_field_66;
    uint64_t unk_field_67;
    uint64_t unk_field_68;
    uint64_t unk_field_69;
    uint64_t unk_field_70;
    uint64_t unk_field_71;
    uint64_t unk_field_72;
    uint64_t unk_field_73;
    uint64_t unk_field_74;
    uint64_t unk_field_75;
    uint64_t unk_field_76;
    uint64_t unk_field_77;
    uint64_t unk_field_78;
    uint64_t unk_field_79;
    uint64_t unk_field_80;
    uint64_t unk_field_81;
    uint64_t unk_field_82;
    uint64_t unk_field_83;
    uint64_t unk_field_84;
    uint64_t unk_field_85;
    uint64_t unk_field_86;
    uint64_t unk_field_87;
    uint64_t unk_field_88;
    uint64_t unk_field_89;
    uint64_t unk_field_90;
    uint64_t unk_field_91;
    uint64_t unk_field_92;
    uint64_t unk_field_93;
    uint64_t unk_field_94;
    uint64_t unk_field_95;
    uint64_t unk_field_96;
    void* unk_300;
};

extern "C" void Actor_AddDeferredKill(Actor_ClearProcessItems_Class* instance)
{
    void* target = instance->unk_300;

    if (target != nullptr)
    {
        AIProcess_AddDeferredKill(target, instance);
    }
}
}   // namespace ns_Actor_AddDeferredKill

// @f4 0x140e03e80
namespace ns_Actor_EndDeferredKill {
struct Actor_EndDeferredKill_Process;
void AIProcess_EndDeferredKill(Actor_EndDeferredKill_Process* process, void* value, void* actor);

// Reasoned: forwards to the actor's process (0x300) with the actor, when there is one.
struct Actor_EndDeferredKill_Actor
{
    void Actor_EndDeferredKill(void* value);

    uint8_t                 unk000[0x300];
    Actor_EndDeferredKill_Process* process; // 0x300
};

void Actor_EndDeferredKill_Actor::Actor_EndDeferredKill(void* value)
{
    if (process)
        AIProcess_EndDeferredKill(process, value, this);
}
}   // namespace ns_Actor_EndDeferredKill

// @f4 0x140e03ea0
namespace ns_Actor_IsDeferredKill {
struct Part;
bool AIProcess_IsDeferredKill(Part* part);

// An object with an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;

    bool Actor_IsDeferredKill();
};

// Hands the part on when there is one.
bool Owner::Actor_IsDeferredKill()
{
    if (part)
        return AIProcess_IsDeferredKill(part);
    return false;
}
}   // namespace ns_Actor_IsDeferredKill

// @f4 0x140e03ec0
namespace ns_Actor_DoCombatSpellApply {
// addr: 0x140e03ec0
// src: reasoned name from call targets

extern float real_42c80000;
extern void* TESObjectREFR_pPlayerRefr;
extern "C" void CombatSpellApplySuccessCallback();
extern "C" float BSRandom_Float(float minValue, float maxValue);
extern "C" float MagicFormulas_CalcDiseaseTransferChance(int level);

struct Params {
    void* source;
    void* target;
    void* a;
    void* b;
    int c;
    char d;
};

extern "C" void TESObjectREFR_QuickRelease_MagicUtilities(void* self, const Params& params);

class Item {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61();
    virtual void s62();
    virtual void s63();
    virtual void s64();
    virtual void s65();
    virtual void s66();
    virtual void s67();
    virtual void s68();
    virtual void s69();
    virtual void s70();
    virtual void s71();
    virtual void s72();
    virtual void s73();
    virtual void s74();
    virtual void s75();
    virtual void s76();
    virtual void s77();
    virtual void s78();
    virtual void s79();
    virtual void s80();
    virtual void s81();
    virtual void s82();
    virtual void s83();
    virtual void s84();
    virtual void s85();
    virtual void s86();
    virtual void s87();
    virtual void s88();
    virtual void s89();
    virtual void s90();
    virtual void s91();
    virtual void s92();
    virtual void s93();
    virtual void s94();
    virtual void s95();
    virtual void s96();
    virtual void s97();
    virtual void s98();
    virtual void s99();
    virtual void s100();
    virtual void s101();
    virtual void s102();
    virtual int GetType();
};

void Actor_DoCombatSpellApply(void* self, Item* spell, void* target)
{
    bool isDisease = spell->GetType() == 1;
    bool apply = true;
    if (isDisease) {
        float roll = BSRandom_Float(0.0f, real_42c80000);
        apply = MagicFormulas_CalcDiseaseTransferChance(100) > roll;
    }
    if (!apply) {
        return;
    }
    Params p;
    p.source = spell;
    p.target = target;
    p.a = 0;
    p.b = 0;
    p.c = 0;
    p.d = 0;
    if (isDisease && target) {
        if (target == TESObjectREFR_pPlayerRefr) {
            p.b = (void*)CombatSpellApplySuccessCallback;
        }
    }
    TESObjectREFR_QuickRelease_MagicUtilities(self, p);
}
}   // namespace ns_Actor_DoCombatSpellApply

// @f4 0x140e03f90
namespace ns_Actor_IsAttackReady {
struct Cls {
    uint8_t unk00[0x48];
    void* vtable;
};

extern "C" bool Actor_IsAttackReady(Cls* self)
{
    void** obj = &self->vtable;
    uint8_t a = 0;
    uint8_t b = 0;
    void* vt = *obj;
    typedef void (*Fn)(void*, int, uint8_t*);
    reinterpret_cast<Fn>((reinterpret_cast<void**>(vt))[0x11])(obj, 0x1a, &a);
    vt = *obj;
    reinterpret_cast<Fn>((reinterpret_cast<void**>(vt))[0x11])(obj, 0x1b, &b);
    if (a != 0 && b == 0) {
        return true;
    }
    return false;
}
}   // namespace ns_Actor_IsAttackReady

// @f4 0x140e04000
namespace ns_Actor_IsLeftCastReady {
// src: reasoned layout from this function: the object at +0x48 (slot 21 answers a keyed query into a flag)
class KeyedFlagTarget {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21(const void* key, bool* result);
};

// src: reasoned layout from this function: the owner (the queried object at +0x48)
struct KeyedFlagOwner {
    uint8_t unk00[0x48];
    KeyedFlagTarget target;   // 48
};

extern uint8_t FixedStrings_strIsLeftCastReady;   // the key

// src: the function's name is not known. Asks the +0x48 object's slot 21 about FixedStrings_strIsLeftCastReady, starting from false.
bool Actor_IsLeftCastReady(KeyedFlagOwner* owner)
{
    bool result = false;
    owner->target.v21(&FixedStrings_strIsLeftCastReady, &result);
    return result;
}
}   // namespace ns_Actor_IsLeftCastReady

// @f4 0x140e04040
namespace ns_Actor_IsRightCastReady {
// src: reasoned layout from this function: the object at +0x48 (slot 21 answers a keyed query into a flag)
class KeyedFlagTarget {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21(const void* key, bool* result);
};

// src: reasoned layout from this function: the owner (the queried object at +0x48)
struct KeyedFlagOwner {
    uint8_t unk00[0x48];
    KeyedFlagTarget target;   // 48
};

extern uint8_t FixedStrings_strIsRightCastReady;   // the key

// src: the function's name is not known. Asks the +0x48 object's slot 21 about FixedStrings_strIsRightCastReady, starting from false.
bool Actor_IsRightCastReady(KeyedFlagOwner* owner)
{
    bool result = false;
    owner->target.v21(&FixedStrings_strIsRightCastReady, &result);
    return result;
}
}   // namespace ns_Actor_IsRightCastReady

// @f4 0x140e04080
namespace ns_Actor_IsEquipReady {
// src: reasoned layout from this function: the object at +0x48 (slot 17 answers a query into a flag)
class FlagQueryTarget {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17(uint32_t query, bool* result);
};

// src: reasoned layout from this function: the owner (the queried object at +0x48)
struct FlagQueryOwner {
    uint8_t unk00[0x48];
    FlagQueryTarget target;   // 48
};

// src: the function's name is not known. Asks the +0x48 object's slot 17 for query 0x14, starting from true.
bool Actor_IsEquipReady(FlagQueryOwner* owner)
{
    bool result = true;
    owner->target.v17(0x14, &result);
    return result;
}
}   // namespace ns_Actor_IsEquipReady

// @f4 0x140e04140
namespace ns_Actor_CanEnterCover {
struct ResponseTableHolder;

struct ResponseKey
{
    uint8_t a;
    uint8_t b;
    uint8_t c;
};

float GetCombatResponseValue(ResponseTableHolder* table, const ResponseKey* key);

struct Owner
{
    char pad[0x300];
    ResponseTableHolder* table;     // 0x300

    bool Actor_CanEnterCover();
};

bool Owner::Actor_CanEnterCover()
{
    if (table)
    {
        ResponseKey key;
        key.a = 5;
        key.b = 0;
        key.c = 0;
        if (GetCombatResponseValue(table, &key) > 0.0f)
            return true;
    }
    return false;
}
}   // namespace ns_Actor_CanEnterCover

// @f4 0x140e044d0
namespace ns_Actor_GetCurrentFireLocation {
// src: PC_PDB_2019 0x140e044d0
// Actor::GetCurrentFireLocation
// Works out where the actor's equipped weapon would fire from: the aim angles and the
// full stance feed the per-limb fire offset, which is rotated by the actor's rotation
// and finally added to the actor's world position.

// Private stand-ins until include/ has these types (Q5).
class NiPoint2
{
public:
    float x; // 0x00
    float y; // 0x04
};

class NiPoint3
{
public:
    NiPoint3()
    {
    }

    NiPoint3(const NiPoint3& arRhs) : x(arRhs.x), y(arRhs.y), z(arRhs.z)
    {
    }

    NiPoint3& operator=(const NiPoint3& arRhs)
    {
        x = arRhs.x;
        y = arRhs.y;
        z = arRhs.z;
        return *this;
    }

    // Points are added four lanes at a time; the fourth lane is padding.
    NiPoint3 operator+(const NiPoint3& arRhs) const
    {
        __m128 sum = _mm_add_ps(_mm_load_ps(&x), _mm_load_ps(&arRhs.x));

        NiPoint3 result;
        result.x = sum.m128_f32[0];
        result.y = sum.m128_f32[1];
        result.z = sum.m128_f32[2];
        return result;
    }

    float x; // 0x00
    float y; // 0x04
    float z; // 0x08
};

// Returned by value through a hidden slot.
class ActorStance
{
public:
    ActorStance(const ActorStance&);

    uint8_t m_bStance;       // 0x00
    uint8_t m_bCombatStance; // 0x01
    uint8_t m_bWeaponDrawn;  // 0x02
};

class BGSEquipIndex
{
public:
    uint32_t uiIndex; // 0x00
};

// The shared zero point and zero aim angles the game keeps for defaults.
extern NiPoint2 NiPoint2_ZERO;
extern NiPoint3 NiPoint3_ZERO;

class Actor
{
public:
    bool GetCurrentFireLocation(BGSEquipIndex aEquipIndex, NiPoint3& arFireLocation) const;

    bool GetCurrentAimAngles(float& arX, float& arY) const;
    ActorStance GetFullStance() const;
    bool GetFireLocationOffset(BGSEquipIndex aEquipIndex, const ActorStance& arStance,
                               const NiPoint2& arAimAngles, NiPoint3& arOffset) const;
    NiPoint3& GetActorRotation(NiPoint3& arRotation) const;

    uint8_t aucUnk00[0xd0]; // 0x00
    NiPoint3 m_position;    // 0xd0
};

namespace ActorUtils
{
    void ApplyActorRotation(const NiPoint3& arRotation, NiPoint3& arVector);
}

bool Actor::GetCurrentFireLocation(BGSEquipIndex aEquipIndex, NiPoint3& arFireLocation) const
{
    NiPoint2 aimAngles = NiPoint2_ZERO;
    GetCurrentAimAngles(aimAngles.x, aimAngles.y);

    NiPoint3 fireLocationOffset = NiPoint3_ZERO;
    if (GetFireLocationOffset(aEquipIndex, GetFullStance(), aimAngles, fireLocationOffset))
    {
        __declspec(align(16)) NiPoint3 actorRotation;
        ActorUtils::ApplyActorRotation(GetActorRotation(actorRotation), fireLocationOffset);

        // The rotation scratch is finished with, so it carries the rotated offset from here on.
        actorRotation = fireLocationOffset;
        arFireLocation = m_position + actorRotation;
        return true;
    }
    return false;
}
}   // namespace ns_Actor_GetCurrentFireLocation

// @f4 0x140e04a80
namespace ns_Actor_GetFireLocationHorizontalOffset {
class BGSEquipSlot;

// src: PC_PDB_2019 0x140e04a80
class BGSEquipIndex
{
public:
    explicit BGSEquipIndex(unsigned int index = UINT32_MAX) : uiIndex(index) {}

    unsigned int uiIndex;
};

// src: PC_PDB_2019 0x140e04a80
class ActorStance
{
public:
    unsigned char ucStance;
    unsigned char ucStanceModifier;
    bool bMirrored;
};

// src: PC_PDB_2019 0x14069af10
enum ACTOR_STANCE : unsigned int;
enum ACTOR_STANCE_MODIFIER : unsigned int;
// Q14: The stance lookup has no exception path.
__declspec(nothrow) unsigned int GetStanceKey(ACTOR_STANCE stance, ACTOR_STANCE_MODIFIER modifier);

// src: PC_PDB_2019 0x1402f7b50, with the reference count inferred from instance destruction
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long refCount;
};

// src: PC_PDB_2019 0x1402f7b50, with fields inferred from the instance layout
class BGSObjectInstance
{
public:
    // Q14: Construct the empty instance without an exception path.
    __declspec(nothrow) BGSObjectInstance(TESForm* object, TBO_InstanceData* instanceData);

    // Q14: Releasing the instance has no exception path.
    __declspec(nothrow) ~BGSObjectInstance()
    {
        TBO_InstanceData* instanceData = instance;
        if (instanceData && _InterlockedDecrement(&instanceData->refCount) == 0) {
            delete instanceData;
        }
    }

    TESForm* form;
    TBO_InstanceData* instance;
};

// src: PC_PDB_2019 0x140e6edf0, with the offset inferred from its first coordinate
template <class T>
class AnimationStanceFireLocationData
{
public:
    T offset;
};

class EquippedWeaponData : public NiRefObject
{
public:
    // Q14: The fire-location lookup has no exception path.
    __declspec(nothrow) const AnimationStanceFireLocationData<NiPoint3>* GetFireLocationData(unsigned int stanceKey) const;
};

// src: PC_PDB_2019 0x140713bf0, with slot and weapon data inferred from initialization and use
class EquippedWeapon
{
public:
    EquippedWeapon() : object(nullptr, nullptr), equipSlot(nullptr), data(nullptr)
    {
    }

    // Q14: Release both references without an exception path.
    __declspec(nothrow) ~EquippedWeapon()
    {
        if (data) {
            data->DecRefCount();
        }
    }

    BGSObjectInstance object;
    BGSEquipSlot* equipSlot;
    BGSEquipIndex equipIndex;
    EquippedWeaponData* data;
};

// Q14: The equipped-weapon lookup has no exception path.
__declspec(nothrow) bool AIProcess_GetEquippedWeapon(const AIProcess* process, BGSEquipIndex equipIndex, EquippedWeapon& equippedWeapon);

// src: PC_PDB_2019 0x140e04a80
float Actor_GetFireLocationHorizontalOffset(const Actor* actor, BGSEquipIndex aEquipIndex, const ActorStance& arStance)
{
    float horizontalOffset = 0.0f;
    EquippedWeapon equippedWeapon;
    AIProcess* process = actor->pCurrentProcess;
    if (process && AIProcess_GetEquippedWeapon(process, aEquipIndex, equippedWeapon)) {
        unsigned int stanceKey = GetStanceKey(static_cast<ACTOR_STANCE>(arStance.ucStance),
                                               static_cast<ACTOR_STANCE_MODIFIER>(arStance.ucStanceModifier));
        const auto* fireLocation = equippedWeapon.data->GetFireLocationData(stanceKey);
        if (fireLocation) {
            horizontalOffset = arStance.bMirrored ? -fireLocation->offset.x : fireLocation->offset.x;
        }
    } else {
        horizontalOffset = 0.0f;
    }
    return horizontalOffset;
}
}   // namespace ns_Actor_GetFireLocationHorizontalOffset

// @f4 0x140e04b60
namespace ns_Actor_GetFireLocationVerticalOffset {
// addr: 0x140e04b60
// src: Fallout 4 PC_PDB_2019 0x140e04b60 (Actor::GetFireLocationVerticalOffset(aEquipIndex, arStance))

struct TESForm;

struct TBO_InstanceData {
    virtual void DeleteThis(unsigned int flags) throw();
    volatile long refCount;
};

struct LocalBGSObjectInstance {
    ~LocalBGSObjectInstance() throw() {
        TBO_InstanceData* p = instanceData;
        if (p) {
            uint32_t newCount = _InterlockedDecrement(&p->refCount);
            if (newCount == 0) {
                p->DeleteThis(1);
            }
        }
    }
    TESForm* object;
    TBO_InstanceData* instanceData;
};

struct FireLocationData {
    char pad00[8];
    float z;
};

struct LocalEquippedWeaponData {
    virtual void V00() throw();
    virtual void DeleteThis() throw();
    volatile long refCount;
};

struct EquippedWeapon {
    ~EquippedWeapon() throw() {
        LocalEquippedWeaponData* p = data;
        if (p) {
            uint32_t newCount = _InterlockedDecrement(&p->refCount);
            if (newCount == 0) {
                p->DeleteThis();
            }
        }
    }
    LocalBGSObjectInstance instance;
    void* equipData;
    unsigned int index;
    LocalEquippedWeaponData* data;
};

struct BGSEquipIndex {
    unsigned int uiIndex;
};

struct ActorStance {
    unsigned char ucStance;
    unsigned char ucStanceModifier;
};

struct LocalAIProcess;

struct LocalActor {
    char pad00[0x300];
    LocalAIProcess* pCurrentProcess;
};

// BGSObjectInstance::BGSObjectInstance
LocalBGSObjectInstance* BGSObjectInstance_ctor_TESForm(LocalBGSObjectInstance* self, TESForm* apObject, TBO_InstanceData* apInstanceData) throw();
// AIProcess::GetEquippedWeapon
bool AIProcess_GetEquippedWeapon(const LocalAIProcess* self, BGSEquipIndex aEquipIndex, EquippedWeapon& arWeapon) throw();
// GetStanceKey
unsigned int GetStanceKey_ACTOR_STANCE_ACTOR_STANCE_MODIFIER(unsigned int aeStance, unsigned int aeModifier) throw();
// EquippedWeaponData::GetFireLocationData
const FireLocationData* EquippedWeaponData_GetFireLocationData(const LocalEquippedWeaponData* self, unsigned int auiStanceKey) throw();

float Actor_GetFireLocationVerticalOffset(const LocalActor* self, BGSEquipIndex aEquipIndex, const ActorStance& arStance) {
    float result = 0.0f;
    EquippedWeapon equippedWeapon;
    BGSObjectInstance_ctor_TESForm(&equippedWeapon.instance, 0, 0);
    equippedWeapon.equipData = 0;
    equippedWeapon.index = 0xffffffff;
    equippedWeapon.data = 0;
    LocalAIProcess* process = self->pCurrentProcess;
    if (process && AIProcess_GetEquippedWeapon(process, aEquipIndex, equippedWeapon)) {
        unsigned int key = GetStanceKey_ACTOR_STANCE_ACTOR_STANCE_MODIFIER(arStance.ucStance, arStance.ucStanceModifier);
        const FireLocationData* d = EquippedWeaponData_GetFireLocationData(equippedWeapon.data, key);
        result = d ? d->z : 0.0f;
    }
    return result;
}
}   // namespace ns_Actor_GetFireLocationVerticalOffset

// @f4 0x140e04c40
namespace ns_Actor_GetStanceLocation {
struct Actor;
struct ActorStance;

// Actor::GetStanceLocation  // src: PDB 1.10.155
extern "C" NiPoint3 NiPoint3_ZERO;  // NiPoint3::ZERO  // src: PDB 1.10.155

// Actor::GetStanceLocationOffset  // src: PDB 1.10.155
extern "C" bool Actor_GetStanceLocationOffset(Actor* thisPtr, int aeStanceLocation, const ActorStance* arStance,
                              NiPoint3* arStanceLocationOffset);
// ActorUtils::ApplyActorRotation  // src: PDB 1.10.155
extern "C" void ActorUtils_ApplyActorRotation(const NiPoint3* arRotation, NiPoint3* arPoint);

bool Actor_GetStanceLocation(Actor* thisPtr, int aeStanceLocation, const ActorStance* arStance,
                   const NiPoint3* arActorLocation, const NiPoint3* arActorRotation,
                   NiPoint3* arStanceLocation)
{
    NiPoint3 stanceLocationOffset = NiPoint3_ZERO;

    if (Actor_GetStanceLocationOffset(thisPtr, aeStanceLocation, arStance, &stanceLocationOffset)) {
        ActorUtils_ApplyActorRotation(arActorRotation, &stanceLocationOffset);

        stanceLocationOffset.x += arActorLocation->x;
        stanceLocationOffset.y += arActorLocation->y;
        stanceLocationOffset.z += arActorLocation->z;
        arStanceLocation->x = stanceLocationOffset.x;
        arStanceLocation->y = stanceLocationOffset.y;
        arStanceLocation->z = stanceLocationOffset.z;
        return true;
    }
    return false;
}
}   // namespace ns_Actor_GetStanceLocation

// @f4 0x140e04dd0
namespace ns_Actor_GetStanceLocationHeight {
// One 12-byte value set; this code reads the float at +8.
struct ValueSet {
    uint32_t unk00;
    uint32_t unk04;
    float value;
};

struct ValueTable;
uint32_t GetStanceKey_ACTOR_STANCE_ACTOR_STANCE_MODIFIER(uint8_t first, uint8_t second);
ValueSet* AIProcess_GetNodeLocationData(ValueTable* table, uint32_t key);

struct ValueOwner;

// Returns the value table of owner.
inline ValueTable* GetTable(ValueOwner* owner) {
    return *reinterpret_cast<ValueTable**>(reinterpret_cast<char*>(owner) + 0x300);
}

// Looks up the entry for the two-byte key and returns its value at index, or 0.
float Actor_GetStanceLocationHeight(ValueOwner* owner, uint32_t index, const uint8_t* key) {
    if (GetTable(owner)) {
        uint32_t id = GetStanceKey_ACTOR_STANCE_ACTOR_STANCE_MODIFIER(key[0], key[1]);
        ValueSet* sets = AIProcess_GetNodeLocationData(GetTable(owner), id);
        if (sets) {
            return sets[index].value;
        }
    }
    return 0.0f;
}
}   // namespace ns_Actor_GetStanceLocationHeight

// @f4 0x140e04e40
namespace ns_Actor_GetStanceLookingLocation {
// src: PC_PDB_2019 0x140e04e40
// Actor::GetStanceLookingLocation

inline NiPoint3 operator+(const NiPoint3& arA, const NiPoint3& arB)
{
    NiPoint3 kResult;
    kResult.x = arA.x + arB.x;
    kResult.y = arA.y + arB.y;
    kResult.z = arA.z + arB.z;
    return kResult;
}

class ActorStance;

enum ACTOR_STANCE_LOCATION
{
    ACTOR_STANCE_LOCATION_NONE = 0,
    ACTOR_STANCE_LOCATION_ONE = 1,
    ACTOR_STANCE_LOCATION_LOOKING = 2
};

// The stance helper subobject: the looking height is virtual slot 16.
class ActorState
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual float GetStanceLookingHeight() const;
};

class Actor
{
public:
    bool GetStanceLocation(ACTOR_STANCE_LOCATION aeLocation, const ActorStance& arStance,
                           const NiPoint3& arActorLocation, const NiPoint3& arActorRotation,
                           NiPoint3& arLookingLocation) const;
    void GetStanceLookingLocation(const ActorStance& arStance, const NiPoint3& arActorLocation,
                                  const NiPoint3& arActorRotation, NiPoint3& arLookingLocation) const;

    unsigned char m_pad[0x128];  // +0x000
    ActorState m_state;          // +0x128
};

namespace ActorUtils
{
    void ActorUtils_ApplyActorRotation(const NiPoint3& arRotation, NiPoint3& arPoint);
}

void Actor::GetStanceLookingLocation(const ActorStance& arStance, const NiPoint3& arActorLocation,
                                     const NiPoint3& arActorRotation, NiPoint3& arLookingLocation) const
{
    if (GetStanceLocation(ACTOR_STANCE_LOCATION_LOOKING, arStance, arActorLocation, arActorRotation,
                          arLookingLocation))
        return;

    const float fLookingHeight = m_state.GetStanceLookingHeight();
    NiPoint3 kOffset;
    kOffset.x = 0.0f;
    kOffset.y = 0.0f;
    kOffset.z = fLookingHeight;
    ActorUtils::ActorUtils_ApplyActorRotation(arActorRotation, kOffset);

    arLookingLocation = kOffset + arActorLocation;
}
}   // namespace ns_Actor_GetStanceLookingLocation

// @f4 0x140e04f00
namespace ns_Actor_SetGunState {
extern "C" void ActorState_SetGunState(void* self);
extern "C" void AIProcess_NotifyGunStateChanged(void* self);

struct Cls {
    uint8_t unk00[0x128];
    uint8_t unk128[0x0c];
    uint32_t flags134;
    uint8_t unk138[0x1c8];
    void* ptr300;
};

extern "C" void Actor_SetGunState(Cls* self)
{
    uint32_t oldVal = (self->flags134 >> 0xe) & 0xf;
    ActorState_SetGunState(&self->unk128);
    void* p = self->ptr300;
    if (p != nullptr) {
        uint32_t newVal = (self->flags134 >> 0xe) & 0xf;
        if (oldVal != newVal) {
            AIProcess_NotifyGunStateChanged(p);
        }
    }
}
}   // namespace ns_Actor_SetGunState

// @f4 0x140e04f60
namespace ns_Actor_PerformAction_uint {
extern "C" void* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance(void* self);
extern "C" void Actor_PerformAction_BGSAction(void* self, void* entry, void* arg);

extern "C" void Actor_PerformAction_uint(void* self, int32_t index, void* arg)
{
    void* table = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance(self);
    void* entry = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(table) + 0x20 + static_cast<int64_t>(index) * 8);
    Actor_PerformAction_BGSAction(self, entry, arg);
}
}   // namespace ns_Actor_PerformAction_uint

// @f4 0x140e05070
namespace ns_Actor_CanUseGunState {
// src: PC_PDB_2019 0x140e05070
// Actor::CanUseGunState: picks the default-object action bound to a gun state
// and asks the idle manager whether the actor may play it.

class BGSAction;

enum GUN_STATE
{
    GUN_STATE_NONE = 0
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class BGSDefaultObjectManager
{
public:
    uint8_t    reserved_0000[0x390];
    BGSAction* action_0390;
    uint8_t    reserved_0398[0x108];
    BGSAction* action_04a0;
    BGSAction* action_04a8;
    BGSAction* action_04b0;
    BGSAction* action_04b8;
};

class TESIdleManager
{
public:
    bool HasAction(const TESObjectREFR* apRef, const BGSAction* apAction);
};

extern TESIdleManager* BSTSingletonSDMBase_pinstanceS_TESIdleManager;

class Actor : public TESObjectREFR
{
public:
    bool CanUseGunState(GUN_STATE aeGunState) const;
};

bool Actor::CanUseGunState(GUN_STATE aeGunState) const
{
    bool result = false;

    switch (aeGunState) {
    case 1:
        result = BSTSingletonSDMBase_pinstanceS_TESIdleManager->HasAction(this, BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().action_04a8);
        break;
    case 2:
        result = BSTSingletonSDMBase_pinstanceS_TESIdleManager->HasAction(this, BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().action_04a0);
        break;
    case 3:
        result = BSTSingletonSDMBase_pinstanceS_TESIdleManager->HasAction(this, BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().action_04b0);
        break;
    case 5:
        result = BSTSingletonSDMBase_pinstanceS_TESIdleManager->HasAction(this, BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().action_04b8);
        break;
    case 6:
        result = BSTSingletonSDMBase_pinstanceS_TESIdleManager->HasAction(this, BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().action_0390);
        break;
    }

    return result;
}
}   // namespace ns_Actor_CanUseGunState

// @f4 0x140e07830
namespace ns_Actor_UpdateBleedout {
// Reasoned: runs the virtual at 0x828 (with 0) when the 4-bit state at bit 17 (0x130) is 8.
class Actor_UpdateBleedout_Object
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
    virtual void Unk07C();
    virtual void Unk07D();
    virtual void Unk07E();
    virtual void Unk07F();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk08A();
    virtual void Unk08B();
    virtual void Unk08C();
    virtual void Unk08D();
    virtual void Unk08E();
    virtual void Unk08F();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk09A();
    virtual void Unk09B();
    virtual void Unk09C();
    virtual void Unk09D();
    virtual void Unk09E();
    virtual void Unk09F();
    virtual void Unk0A0();
    virtual void Unk0A1();
    virtual void Unk0A2();
    virtual void Unk0A3();
    virtual void Unk0A4();
    virtual void Unk0A5();
    virtual void Unk0A6();
    virtual void Unk0A7();
    virtual void Unk0A8();
    virtual void Unk0A9();
    virtual void Unk0AA();
    virtual void Unk0AB();
    virtual void Unk0AC();
    virtual void Unk0AD();
    virtual void Unk0AE();
    virtual void Unk0AF();
    virtual void Unk0B0();
    virtual void Unk0B1();
    virtual void Unk0B2();
    virtual void Unk0B3();
    virtual void Unk0B4();
    virtual void Unk0B5();
    virtual void Unk0B6();
    virtual void Unk0B7();
    virtual void Unk0B8();
    virtual void Unk0B9();
    virtual void Unk0BA();
    virtual void Unk0BB();
    virtual void Unk0BC();
    virtual void Unk0BD();
    virtual void Unk0BE();
    virtual void Unk0BF();
    virtual void Unk0C0();
    virtual void Unk0C1();
    virtual void Unk0C2();
    virtual void Unk0C3();
    virtual void Unk0C4();
    virtual void Unk0C5();
    virtual void Unk0C6();
    virtual void Unk0C7();
    virtual void Unk0C8();
    virtual void Unk0C9();
    virtual void Unk0CA();
    virtual void Unk0CB();
    virtual void Unk0CC();
    virtual void Unk0CD();
    virtual void Unk0CE();
    virtual void Unk0CF();
    virtual void Unk0D0();
    virtual void Unk0D1();
    virtual void Unk0D2();
    virtual void Unk0D3();
    virtual void Unk0D4();
    virtual void Unk0D5();
    virtual void Unk0D6();
    virtual void Unk0D7();
    virtual void Unk0D8();
    virtual void Unk0D9();
    virtual void Unk0DA();
    virtual void Unk0DB();
    virtual void Unk0DC();
    virtual void Unk0DD();
    virtual void Unk0DE();
    virtual void Unk0DF();
    virtual void Unk0E0();
    virtual void Unk0E1();
    virtual void Unk0E2();
    virtual void Unk0E3();
    virtual void Unk0E4();
    virtual void Unk0E5();
    virtual void Unk0E6();
    virtual void Unk0E7();
    virtual void Unk0E8();
    virtual void Unk0E9();
    virtual void Unk0EA();
    virtual void Unk0EB();
    virtual void Unk0EC();
    virtual void Unk0ED();
    virtual void Unk0EE();
    virtual void Unk0EF();
    virtual void Unk0F0();
    virtual void Unk0F1();
    virtual void Unk0F2();
    virtual void Unk0F3();
    virtual void Unk0F4();
    virtual void Unk0F5();
    virtual void Unk0F6();
    virtual void Unk0F7();
    virtual void Unk0F8();
    virtual void Unk0F9();
    virtual void Unk0FA();
    virtual void Unk0FB();
    virtual void Unk0FC();
    virtual void Unk0FD();
    virtual void Unk0FE();
    virtual void Unk0FF();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();    virtual void Update(void* arg); // 0x828

    void Actor_UpdateBleedout();

    uint8_t  unk08[0x128];
    uint32_t unkLow : 17;
    uint32_t state  : 4;
    uint32_t unkHigh : 11;
};

void Actor_UpdateBleedout_Object::Actor_UpdateBleedout()
{
    if (state == 8)
        Update(NULL);
}
}   // namespace ns_Actor_UpdateBleedout

// @f4 0x140e07860
namespace ns_Actor_HandleBleedoutHealthModification {
float ReadOptionalFloatAt8Offset438(const float* const* apProcess);   // AIProcess::GetBleedoutMaxHealth (shared symbol name)
class AIProcess;
class Actor {
public:
    void SetEssentialDown(bool abDown);
    bool IsBleedoutBlocked() const { return ((uiBoolFlags >> 5) & 1) != 0; }
protected:
    void HandleBleedoutHealthModification(float afOriginalHealth, float afDelta);
public:
    uint64_t unk00;
    uint64_t unk08;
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
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    AIProcess* currentProcess;   // 300
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint32_t unk438;
    uint32_t uiBoolFlags;        // 43c
};

// src: PC_PDB_2019 0x140e07860
void Actor::HandleBleedoutHealthModification(float afOriginalHealth, float afDelta) {
    float fBleedoutMax = 0.0f;
    if (afDelta > 0.0f) {
        if (currentProcess)
            fBleedoutMax = ReadOptionalFloatAt8Offset438(reinterpret_cast<const float* const*>(currentProcess));
        if (afOriginalHealth + afDelta >= fBleedoutMax && !IsBleedoutBlocked())
            SetEssentialDown(false);
    }
}
}   // namespace ns_Actor_HandleBleedoutHealthModification

// @f4 0x140e078f0
namespace ns_Actor_SetBleedoutRate {
struct Part;

// An object holding an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;
};

void AIProcess_SetBleedoutRate(Part* part);

// Passes the part on when there is one.
void Actor_SetBleedoutRate(Owner* owner)
{
    if (owner->part)
        AIProcess_SetBleedoutRate(owner->part);
}
}   // namespace ns_Actor_SetBleedoutRate

// @f4 0x140e07910
namespace ns_Actor_GetBleedoutRate {
// class key unknown (no RTTI)
class AIProcess {
public:
    // AIProcess::GetBleedoutRate (reasoned: same member as its siblings)  // src: modding community (Buffout 4 PDB)
    float GetBleedoutRate();
};

// src: RTTI
class Actor {
public:
    float GetBleedoutRate();

    uint8_t pad000[0x300];
    AIProcess* aIProcess;
};

// Forwards to the aIProcess when there is one.  src: modding community (Buffout 4 PDB)
float Actor::GetBleedoutRate()
{
    if (aIProcess) {
        return aIProcess->GetBleedoutRate();
    }
    return 0.0f;
}
}   // namespace ns_Actor_GetBleedoutRate

// @f4 0x140e07930
namespace ns_Actor_SetBleedoutMaxHealth {
struct Part;

// An object holding an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;
};

void AIProcess_SetBleedoutMaxHealth(Part* part);

// Passes the part on when there is one.
void Actor_SetBleedoutMaxHealth(Owner* owner)
{
    if (owner->part)
        AIProcess_SetBleedoutMaxHealth(owner->part);
}
}   // namespace ns_Actor_SetBleedoutMaxHealth

// @f4 0x140e07950
namespace ns_Actor_SetBleedoutAttacker {
uint64_t AIProcess_SetBleedoutAttacker(uint64_t, uint64_t);

void Actor_SetBleedoutAttacker(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x300);
    if (value1 == 0) {
        return;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2);
    outputValue1 = value2;
    AIProcess_SetBleedoutAttacker(value1, reinterpret_cast<uintptr_t>(&outputValue1));
    return;
}
}   // namespace ns_Actor_SetBleedoutAttacker

// @f4 0x140e07980
namespace ns_Actor_GetBleedoutAttacker {
extern "C" void AIProcess_GetBleedoutAttacker(void* self, void* out);
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;

struct Actor_GetCommandingActor_Struct {
    uint8_t unk000[0x300];
    void* unk300;
};

extern "C" uint32_t* Actor_GetBleedoutAttacker(Actor_GetCommandingActor_Struct* self, uint32_t* out)
{
    void* p = self->unk300;
    if (p != nullptr) {
        AIProcess_GetBleedoutAttacker(p, out);
    } else {
        *out = BSUntypedPointerHandle_21_5_hNull;
    }
    return out;
}
}   // namespace ns_Actor_GetBleedoutAttacker

// @f4 0x140e07a00
namespace ns_Actor_Combat_lambda_76e329f6_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int Actor_Combat_lambda_76e329f6_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_Actor_Combat_lambda_76e329f6_operator_call

// @f4 0x140e07a30
namespace ns_Actor_Combat_lambda_81a74c4b_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int Actor_Combat_lambda_81a74c4b_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_Actor_Combat_lambda_81a74c4b_operator_call

// @f4 0x140e07b30
namespace ns_Bleedout_QEventSource {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int S23_Actor_Combat;
extern EventSource evtSource_Actor_Combat;
void atexit_Bleedout_anonymous_namespace_QEventSource_evtSource();
int atexit_atonexit(void (*apFunc)());
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apThis);
void BSTArrayBase_ctor(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	BSTArrayHeapAllocator_ctor(&apArray->kAlloc);
	BSTArrayBase_ctor(&apArray->kBase);
}

EventSource* Bleedout_QEventSource()
{
	if (!(S23_Actor_Combat & 1))
	{
		S23_Actor_Combat |= 1;
		evtSource_Actor_Combat.kLock.owningThread = 0;
		evtSource_Actor_Combat.kLock.lockCount = 0;
		(void)evtSource_Actor_Combat.kLock;
		InitArray(&evtSource_Actor_Combat.kSinks);
		InitArray(&evtSource_Actor_Combat.kPendingRegister);
		InitArray(&evtSource_Actor_Combat.kPendingUnregister);
		evtSource_Actor_Combat.ucNotifying = 0;
		atexit_atonexit(atexit_Bleedout_anonymous_namespace_QEventSource_evtSource);
	}
	return &evtSource_Actor_Combat;
}
}   // namespace ns_Bleedout_QEventSource

// @f4 0x140e07bd0
namespace ns_ContractedDisease_QEventSource {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_atonexit(void (*function)());

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class LocalBSTEventSource {
public:
    LocalBSTEventSource() : notifying(false) {}
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

extern uint32_t S24_Actor_Combat;
extern LocalBSTEventSource evtSource_Actor_Combat_2;
void atexit_ContractedDisease_anonymous_namespace_QEventSource_evtSource();

// src: reasoned name (function-local static BSTEventSource<Event> singleton: guarded construction, atexit destructor)
LocalBSTEventSource* GetEventSource()
{
    if (!(S24_Actor_Combat & 1)) {
        S24_Actor_Combat |= 1;
        evtSource_Actor_Combat_2.LocalBSTEventSource::LocalBSTEventSource();
        atexit_atonexit(atexit_ContractedDisease_anonymous_namespace_QEventSource_evtSource);
    }
    return &evtSource_Actor_Combat_2;
}
}   // namespace ns_ContractedDisease_QEventSource

// @f4 0x140e07c70
namespace ns_ContractedDisease_NotifyOfContractedDisease {
// An empty tag object.
struct Tag {
};
// Get the target.
void* ContractedDisease_QEventSource();
void BSTEventSource_ContractedDisease_Event_Notify(void* target, const Tag& tag);

void ContractedDisease_NotifyOfContractedDisease()
{
    BSTEventSource_ContractedDisease_Event_Notify(ContractedDisease_QEventSource(), Tag());
}
}   // namespace ns_ContractedDisease_NotifyOfContractedDisease

// @f4 0x140e07cc0
namespace ns_Actor_Combat_lambda_bfc5a609_operator_call {
struct GameRef;
struct Owner;
struct Context;

// The world object this predicate looks at; only the two virtuals it asks about are of interest.
struct GameRef
{
    virtual void Unk_000();
    virtual void Unk_008();
    virtual void Unk_010();
    virtual void Unk_018();
    virtual void Unk_020();
    virtual void Unk_028();
    virtual void Unk_030();
    virtual void Unk_038();
    virtual void Unk_040();
    virtual void Unk_048();
    virtual void Unk_050();
    virtual void Unk_058();
    virtual void Unk_060();
    virtual void Unk_068();
    virtual void Unk_070();
    virtual void Unk_078();
    virtual void Unk_080();
    virtual void Unk_088();
    virtual void Unk_090();
    virtual void Unk_098();
    virtual void Unk_0A0();
    virtual void Unk_0A8();
    virtual void Unk_0B0();
    virtual void Unk_0B8();
    virtual void Unk_0C0();
    virtual void Unk_0C8();
    virtual void Unk_0D0();
    virtual void Unk_0D8();
    virtual void Unk_0E0();
    virtual void Unk_0E8();
    virtual void Unk_0F0();
    virtual void Unk_0F8();
    virtual void Unk_100();
    virtual void Unk_108();
    virtual void Unk_110();
    virtual void Unk_118();
    virtual void Unk_120();
    virtual void Unk_128();
    virtual void Unk_130();
    virtual void Unk_138();
    virtual void Unk_140();
    virtual void Unk_148();
    virtual void Unk_150();
    virtual void Unk_158();
    virtual void Unk_160();
    virtual void Unk_168();
    virtual void Unk_170();
    virtual void Unk_178();
    virtual void Unk_180();
    virtual void Unk_188();
    virtual void Unk_190();
    virtual void Unk_198();
    virtual void Unk_1A0();
    virtual void Unk_1A8();
    virtual void Unk_1B0();
    virtual void Unk_1B8();
    virtual void Unk_1C0();
    virtual void Unk_1C8();
    virtual void Unk_1D0();
    virtual void Unk_1D8();
    virtual void Unk_1E0();
    virtual void Unk_1E8();
    virtual void Unk_1F0();
    virtual void Unk_1F8();
    virtual void Unk_200();
    virtual void Unk_208();
    virtual void Unk_210();
    virtual void Unk_218();
    virtual void Unk_220();
    virtual void Unk_228();
    virtual void Unk_230();
    virtual void Unk_238();
    virtual void Unk_240();
    virtual void Unk_248();
    virtual void Unk_250();
    virtual void Unk_258();
    virtual void Unk_260();
    virtual void Unk_268();
    virtual void Unk_270();
    virtual void Unk_278();
    virtual void Unk_280();
    virtual void Unk_288();
    virtual void Unk_290();
    virtual void Unk_298();
    virtual void Unk_2A0();
    virtual void Unk_2A8();
    virtual void Unk_2B0();
    virtual void Unk_2B8();
    virtual void Unk_2C0();
    virtual void Unk_2C8();
    virtual void Unk_2D0();
    virtual void Unk_2D8();
    virtual void Unk_2E0();
    virtual void Unk_2E8();
    virtual void Unk_2F0();
    virtual void Unk_2F8();
    virtual void Unk_300();
    virtual void Unk_308();
    virtual void Unk_310();
    virtual void Unk_318();
    virtual void Unk_320();
    virtual void Unk_328();
    virtual void Unk_330();
    virtual void Unk_338();
    virtual void Unk_340();
    virtual int Unk_348();
    virtual void Unk_350();
    virtual int Unk_358();
};

// The clock the owner keeps at 0x58.
struct TimeSource
{
    virtual void Unk_000();
    virtual float Unk_008(void* entry);
};

// The object that owns the world state this predicate runs against.
struct Owner
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    TimeSource timeSource; // 58
};

// The small record the predicate is handed.
struct Context
{
    Owner* owner;        // 00
    int32_t* id;         // 08
    void** condition;    // 10
    void** other;        // 18
};

extern Owner* TESObjectREFR_pPlayerRefr;
extern void* pPlayer_2;

int Actor_GetMagicCastingSource_BGSEquipIndex(Owner* owner, int32_t id);
void* MagicUtilities_GetAssociatedResource(GameRef* object, int32_t value);
float MagicItem_GetCost(GameRef* object, Owner* owner);
void PlayerCharacter_ShowInsufficientChargeMessage(void* list, int32_t id);
void TESObjectREFR_QuickRelease_MagicItem(Owner* owner, GameRef* object, void* condition, void* other);

int Actor_Combat_lambda_bfc5a609_operator_call(Context* context, GameRef* object)
{
    if (!object)
        return 1;
    if (object->Unk_348() != 1)
        return 1;
    if (object->Unk_358() != 1)
        return 1;

    void* entry = MagicUtilities_GetAssociatedResource(object, Actor_GetMagicCastingSource_BGSEquipIndex(context->owner, *context->id));
    if (entry)
    {
        float time = MagicItem_GetCost(object, context->owner);
        float whole = (float)(int)time;
        float fraction = time - whole;
        if (fraction >= 0.0f)
        {
        }
        else
        {
            whole -= 1.0f;
        }

        if (context->owner->timeSource.Unk_008(entry) >= whole)
        {
        }
        else
        {
            if (context->owner == TESObjectREFR_pPlayerRefr)
                PlayerCharacter_ShowInsufficientChargeMessage(pPlayer_2, *context->id);
            return 1;
        }
    }

    TESObjectREFR_QuickRelease_MagicItem(context->owner, object, *context->condition, *context->other);
    return 1;
}
}   // namespace ns_Actor_Combat_lambda_bfc5a609_operator_call

// @f4 0x140e07df0
namespace ns_Actor_Combat_lambda_0a08e2cb_operator_call {
// src: modding community (F4SE TESForm: formID at 0x14, formType at 0x1a)
struct TESForm
{
    uint8_t unknown000[0x14];
    uint32_t formID;
    uint8_t unknown018[0x2];
    uint8_t formType;
};

struct FormOwner
{
    uint8_t unknown000[0xe0];
    TESForm* linkedForm;
};

struct FormMatchVisitor
{
    FormOwner** owner;
    void* matches;
};

enum VisitResult
{
    kVisitStop = 0,
    kVisitContinue = 1
};

void FatmanDeaths_NotifyOfFatmanDeaths(void* matches, TESForm* form);

// Stops at the first form of type 0x5a that is the owner's linked form, and records it.
VisitResult Actor_Combat_lambda_0a08e2cb_operator_call(FormMatchVisitor* visitor, TESForm* form)
{
    if (form != NULL && form->formType == 0x5a)
    {
        TESForm* linked = (*visitor->owner)->linkedForm;
        if (linked != NULL && form->formID == linked->formID)
        {
            FatmanDeaths_NotifyOfFatmanDeaths(visitor->matches, form);
            return kVisitStop;
        }
    }
    return kVisitContinue;
}
}   // namespace ns_Actor_Combat_lambda_0a08e2cb_operator_call

// @f4 0x140e07e50
namespace ns_Actor_Combat_lambda_41f4d82f_operator_call {
struct Iface {
    virtual void v0();
    virtual bool v1(void* a, void* b);
};

struct Inner {
    uint8_t pad00[0x50];
    Iface iface;
    uint8_t pad58[0xa8];
    void* field100;
};

struct Outer {
    Inner* inner;

    uint8_t Actor_Combat_lambda_41f4d82f_operator_call();
};

extern void* NoLiveDismemberKeyword_pForm;
void* ExtraDataList_GetInstanceData(void* p);

uint8_t Outer::Actor_Combat_lambda_41f4d82f_operator_call() {
    uint8_t result = 1;
    void* g = NoLiveDismemberKeyword_pForm;
    if (g) {
        void* f = inner->field100;
        void* r = ExtraDataList_GetInstanceData(f);
        if (inner->iface.v1(g, r)) result = 0;
    }
    return result;
}
}   // namespace ns_Actor_Combat_lambda_41f4d82f_operator_call

// @f4 0x140e07ed0
namespace ns_CombatSpellApplySuccessCallback {
class TESFile;
class TESObjectREFR;
class BGSTransform;
class BGSSoundTagSet;

// src: RTTI and the known form and bound object layouts
class TESBoundObject
{
public:
    virtual ~TESBoundObject();
    virtual void ReservedVirtual001();
    virtual void ReservedVirtual002();
    virtual void ReservedVirtual003();
    virtual void ReservedVirtual004();
    virtual void ReservedVirtual005();
    virtual void ReservedVirtual006();
    virtual void ReservedVirtual007();
    virtual void ReservedVirtual008();
    virtual void ReservedVirtual009();
    virtual void ReservedVirtual010();
    virtual void ReservedVirtual011();
    virtual void ReservedVirtual012();
    virtual void ReservedVirtual013();
    virtual void ReservedVirtual014();
    virtual void ReservedVirtual015();
    virtual void ReservedVirtual016();
    virtual void ReservedVirtual017();
    virtual void ReservedVirtual018();
    virtual void ReservedVirtual019();
    virtual void ReservedVirtual020();
    virtual void ReservedVirtual021();
    virtual void ReservedVirtual022();
    virtual void ReservedVirtual023();
    virtual void ReservedVirtual024();
    virtual void ReservedVirtual025();
    virtual void ReservedVirtual026();
    virtual void ReservedVirtual027();
    virtual void ReservedVirtual028();
    virtual void ReservedVirtual029();
    virtual void ReservedVirtual030();
    virtual void ReservedVirtual031();
    virtual void ReservedVirtual032();
    virtual void ReservedVirtual033();
    virtual void ReservedVirtual034();
    virtual void ReservedVirtual035();
    virtual void ReservedVirtual036();
    virtual void ReservedVirtual037();
    virtual void ReservedVirtual038();
    virtual void ReservedVirtual039();
    virtual void ReservedVirtual040();
    virtual void ReservedVirtual041();
    virtual void ReservedVirtual042();
    virtual void ReservedVirtual043();
    virtual void ReservedVirtual044();
    virtual void ReservedVirtual045();
    virtual void ReservedVirtual046();
    virtual void ReservedVirtual047();
    virtual void ReservedVirtual048();
    virtual void ReservedVirtual049();
    virtual void ReservedVirtual050();
    virtual void ReservedVirtual051();
    virtual void ReservedVirtual052();
    virtual void ReservedVirtual053();
    virtual void ReservedVirtual054();
    virtual void ReservedVirtual055();
    virtual void ReservedVirtual056();
    virtual void ReservedVirtual057();
    virtual void ReservedVirtual058();
    virtual void ReservedVirtual059();
    virtual void ReservedVirtual060();
    virtual void ReservedVirtual061();
    virtual void ReservedVirtual062();
    virtual void ReservedVirtual063();
    virtual void ReservedVirtual064();
    virtual void ReservedVirtual065();
    virtual void ReservedVirtual066();
    virtual void ReservedVirtual067();
    virtual void ReservedVirtual068();
    virtual void ReservedVirtual069();
    virtual void ReservedVirtual070();
    virtual void ReservedVirtual071();
    virtual void ReservedVirtual072();
    virtual void ReservedVirtual073();
    virtual void ReservedVirtual074();
    virtual void ReservedVirtual075();
    virtual void ReservedVirtual076();
    virtual void ReservedVirtual077();
    virtual void ReservedVirtual078();
    virtual void ReservedVirtual079();
    virtual void ReservedVirtual080();
    virtual void ReservedVirtual081();
    virtual void ReservedVirtual082();
    virtual void ReservedVirtual083();
    virtual void ReservedVirtual084();
    virtual void ReservedVirtual085();
    virtual void ReservedVirtual086();
    virtual void ReservedVirtual087();
    virtual void ReservedVirtual088();
    virtual void ReservedVirtual089();
    virtual void ReservedVirtual090();
    virtual void ReservedVirtual091();
    virtual void ReservedVirtual092();
    virtual void ReservedVirtual093();
    virtual void ReservedVirtual094();
    virtual void ReservedVirtual095();
    virtual void ReservedVirtual096();
    virtual void ReservedVirtual097();
    virtual void ReservedVirtual098();
    virtual void ReservedVirtual099();
    virtual void ReservedVirtual100();
    virtual void ReservedVirtual101();
    virtual void ReservedVirtual102();

private:
    struct BoundPoint
    {
        int16_t x;
        int16_t y;
        int16_t z;
    };

    struct ObjectTemplateItems
    {
        void* componentTable;
        void* items;
        void* combinations;
    };

    struct PreviewTransform
    {
        void* componentTable;
        BGSTransform* transform;
    };

    struct SoundTags
    {
        void* componentTable;
        BGSSoundTagSet* tagSet;
    };

    TESFile** sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    __declspec(align(8)) BoundPoint boundMin;
    BoundPoint boundMax;
    ObjectTemplateItems objectTemplate;
    PreviewTransform previewTransform;
    SoundTags soundTags;
};

// src: RTTI and the full-name accessor symbols
class TESFullName
{
public:
    virtual ~TESFullName();
    virtual void ReservedVirtual1();
    virtual void ReservedVirtual2();
    virtual void ReservedVirtual3();
    virtual void ReservedVirtual4();
    virtual void ReservedVirtual5();
    virtual void ReservedVirtual6();
    virtual unsigned int GetFullNameLength() const;
    virtual const char* GetFullName() const;

private:
    const char* fullName;
};

// src: PC_PDB_2019 base layout and the disease spell type check
class MagicItem : public TESBoundObject, public TESFullName
{
public:
    enum SpellType
    {
        kDisease = 1
    };

    virtual SpellType GetSpellType() const;
};

// src: PC_PDB_2019
namespace ContractedDisease
{
struct Event
{};
}

template <class T>
class BSTEventSource
{
public:
    void Notify(const T& event);
};

extern TESObjectREFR* TESObjectREFR_pPlayerRefr;
extern SettingT<GameSettingCollection> sContractedDisease;  // src: PC_PDB_2019

int BSsprintf(char* buffer, size_t size, const char* format, ...);  // src: PC_PDB_2019

namespace SendHUDMessage
{
void ShowHUDMessage(const char* text, const char* sound, bool queue, bool playSound);  // src: PC_PDB_2019
}

BSTEventSource<ContractedDisease::Event>* ContractedDisease_QEventSource();

// src: PC_PDB_2019 0x140e07ed0
void CombatSpellApplySuccessCallback(MagicItem& arSpell, TESObjectREFR* apTarget, unsigned int)
{
    if (arSpell.GetSpellType() == MagicItem::kDisease && apTarget && apTarget == TESObjectREFR_pPlayerRefr)
    {
        char strmsg[512];
        const char* prefix = sContractedDisease.uValue.str;
        const char* spellName = arSpell.GetFullName();
        BSsprintf(strmsg, sizeof(strmsg), "%s %s.", prefix, spellName);
        SendHUDMessage::ShowHUDMessage(strmsg, nullptr, true, true);
        ContractedDisease_QEventSource()->Notify(ContractedDisease::Event());
    }
}
}   // namespace ns_CombatSpellApplySuccessCallback

// @f4 0x140e07f80
namespace ns_ReviveEssentialActor {
struct Vtbl {
    uint8_t unk00[0x600];
    bool (*fn600)(void*, int);
};

struct Obj {
    Vtbl* vtable;
};

extern "C" bool Actor_GetEssential(void* self, bool flag);
extern "C" void Actor_RestoreFullHealthAndConditions(void* self);

extern "C" void ReviveEssentialActor(Obj* self)
{
    if (!Actor_GetEssential(self, true)) {
        return;
    }
    if (self->vtable->fn600(self, 0)) {
        return;
    }
    Actor_RestoreFullHealthAndConditions(self);
}
}   // namespace ns_ReviveEssentialActor

// @f4 0x140e07fd0
namespace ns_Actor_Combat_lambda_2ed18b72_operator_call {
uint64_t BGSObjectInstance_operator_assign(uint64_t, uint64_t, uint32_t);

bool Actor_Combat_lambda_2ed18b72_operator_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg2 + 0x20);
    const uint32_t value131 = *reinterpret_cast<const uint32_t*>(value61 + 0x38);
    if (!((value131 - 1) > 5)) {
        const uint64_t value261 = *reinterpret_cast<const uint64_t*>(arg1);
        BGSObjectInstance_operator_assign(value261, arg2, (value131 - 1));
    }
    const uint64_t value341 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value391 = *reinterpret_cast<const uint64_t*>(value341);
    return value391 == static_cast<uint64_t>(0);
}
}   // namespace ns_Actor_Combat_lambda_2ed18b72_operator_call

// @f4 0x140e08290
namespace ns_Actor_Combat_lambda_f6564e63_operator_call {
extern float real_3f800000; // the value used when the extra data is missing

struct BSReadWriteLock
{
    void BSReadWriteLock_LockForRead() throw(); // locks for reading
    void BSReadWriteLock_UnlockRead() throw(); // unlocks for reading
    uint64_t unk00;
};

// Holds a read lock for a scope.
struct ReadLocker
{
    ReadLocker(BSReadWriteLock* lock) : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~ReadLocker()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }
    BSReadWriteLock* lock;
};

struct Actor_Combat_lambda_f6564e63_operator_call_Extra
{
    uint8_t unk00[0x18];
    float   value; // 0x18
};

struct Actor_Combat_lambda_f6564e63_operator_call_ExtraList
{
    Actor_Combat_lambda_f6564e63_operator_call_Extra* BaseExtraList_GetExtraData(uint8_t type) throw(); // finds the extra data of a type
    uint8_t data[0x18];
};

// src: Bethesda's ExtraDataList (the list at 0x08, its lock at 0x20)
struct Actor_Combat_lambda_f6564e63_operator_call_Data
{
    uint64_t                  unk00;
    Actor_Combat_lambda_f6564e63_operator_call_ExtraList   list; // 0x08
    BSReadWriteLock lock; // 0x20
};

struct Actor_Combat_lambda_f6564e63_operator_call_Item
{
    uint8_t             unk00[0x18];
    Actor_Combat_lambda_f6564e63_operator_call_Data* extra; // 0x18
};

// Reasoned: a visitor that remembers the index of the item with the largest type-0x25 value.
struct Actor_Combat_lambda_f6564e63_operator_call_FindBest
{
    float*    best;      // 0x00
    uint32_t* bestIndex; // 0x08
    uint32_t* index;     // 0x10

    int32_t Actor_Combat_lambda_f6564e63_operator_call(Actor_Combat_lambda_f6564e63_operator_call_Item* item);
};

int32_t Actor_Combat_lambda_f6564e63_operator_call_FindBest::Actor_Combat_lambda_f6564e63_operator_call(Actor_Combat_lambda_f6564e63_operator_call_Item* item)
{
    Actor_Combat_lambda_f6564e63_operator_call_Data*  data = item->extra;
    Actor_Combat_lambda_f6564e63_operator_call_Extra* found;
    {
        ReadLocker locker(&data->lock);
        found = data->list.BaseExtraList_GetExtraData(0x25);
    }
    float value = found ? found->value : real_3f800000;
    if (value > *best)
    {
        *best = value;
        *bestIndex = *index;
    }
    ++*index;
    return 1;
}
}   // namespace ns_Actor_Combat_lambda_f6564e63_operator_call

// @f4 0x140e08590
namespace ns_Actor_Combat_lambda_5eaa2077_operator_call {
// Evaluates the animation channel and returns its value.  src: traced callee
extern "C" float CombatUtilities_CalculateItemDPS(void* pOwner, void* pArg, int32_t iFlags,
                               void* pContext);

// The object wiring the value pointer, the owner and the context.  src:
// reasoned name
struct Self {
    void* m_pValue00;    // +0x00
    void* m_pOwner08;    // +0x08
    void* m_pContext10;  // +0x10
};

// Adds the evaluated channel value to the accumulator.  src: reasoned name
//
// The accumulator pointer is kept in rbx across the call, and eax is set to 1
// before the add/store so the function returns true.
int Actor_Combat_lambda_5eaa2077_operator_call(Self* self, void* pArg)
{
    float* pValue = (float*)self->m_pValue00;

    *pValue += CombatUtilities_CalculateItemDPS(self->m_pOwner08, pArg, 0,
                             *(void**)self->m_pContext10);

    return 1;
}
}   // namespace ns_Actor_Combat_lambda_5eaa2077_operator_call

// @f4 0x140e08900
namespace ns_StopActorAttack {
class BGSAction;
class BGSEquipIndex { public: unsigned int uiIndex; };
enum ATTACK_STATE_ENUM { ATTACK_STATE_NONE = 0 };
class BSFixedString
{
public:
    BSFixedString() throw();
    ~BSFixedString() throw();
    const char* pString;
};

class BGSDefaultObjectManager
{
public:
    char pad0[0x20];
    BGSAction* pObjectArray[1];
};

template <class T> class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: RTTI
class __declspec(novtable) ActionInput
{
public:
    enum ACTIONPRIORITY { kPriority0, kPriority1, kPriority2 };
    struct Data
    {
        union { float fData; int iData; unsigned int uiData; };
    };

    virtual ~ActionInput() throw();

protected:
    ActionInput(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, Data aData) throw();

    void* spRef;
    void* spTargetRef;
    BGSAction* pAction;
    int ePriority;
    Data ActionData;
};

struct ActionOutput
{
    ActionOutput() throw() : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}

    BSFixedString AnimEvent;
    BSFixedString TargetAnimEvent;
    int iResult;
    void* pSequence;
    const void* pAnimObjIdle;
    unsigned int uiSequenceIndex;
};

class BGSActionData : public ActionInput, public ActionOutput
{
public:
    BGSActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, Data aData) throw()
        : ActionInput(aePriority, apRef, apAction, apTargetRef, aData), uiFlags(0)
    {
    }

    ~BGSActionData() throw() {}

    unsigned int uiFlags;
};

class TESActionData : public BGSActionData
{
public:
    TESActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, Data aData) throw()
        : BGSActionData(aePriority, apRef, apAction, apTargetRef, aData)
    {
    }

    virtual bool DoIt() throw();
};


// src: PC_PDB_2019 0x140e08900
void StopActorAttack(Actor* apActor, BGSEquipIndex aEquipIndex, ATTACK_STATE_ENUM aeAttackState)
{
    int object;
    if ((unsigned)(aeAttackState - 8) <= 2)
        object = 0x28;
    else if ((unsigned)(aeAttackState - 15) <= 2)
        object = 0x27;
    else
        return;

    ActionInput::Data data;
    data.uiData = aEquipIndex.uiIndex;
    BGSDefaultObjectManager& objMgr = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance();
    BGSAction* pAction = objMgr.pObjectArray[object];
    TESActionData actionData(ActionInput::kPriority2, apActor, pAction, 0, data);
    actionData.DoIt();
}
}   // namespace ns_StopActorAttack

// @f4 0x140e08a00
namespace ns_Actor_Combat_lambda_193bef10_operator_call {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

void StopActorAttack_Actor_Combat(unsigned __int64, unsigned int, unsigned int);

unsigned int Actor_Combat_lambda_193bef10_operator_call(Object* apThis, unsigned int auiArg1, void*, unsigned int auiArg3)
{
	StopActorAttack_Actor_Combat(apThis->u0, (unsigned int)auiArg3, (unsigned int)auiArg1);
	return 1;
}
}   // namespace ns_Actor_Combat_lambda_193bef10_operator_call

// @f4 0x140e08a40
namespace ns_Actor_Combat_lambda_0c77c58f_operator_call {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool Actor_Combat_lambda_0c77c58f_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char*)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_Actor_Combat_lambda_0c77c58f_operator_call

// @f4 0x140e08ac0
namespace ns_Actor_Combat_lambda_3ec05547_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool Actor_Combat_lambda_3ec05547_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_Actor_Combat_lambda_3ec05547_operator_call

// @f4 0x140e08b40
namespace ns_Actor_Combat_lambda_1d840745_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool Actor_Combat_lambda_1d840745_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_Actor_Combat_lambda_1d840745_operator_call

// @f4 0x140e08bd0
namespace ns_Actor_Combat_lambda_863b2bcc_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool Actor_Combat_lambda_863b2bcc_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_Actor_Combat_lambda_863b2bcc_operator_call

// @f4 0x140e08bf0
namespace ns_Actor_Combat_lambda_863b2bcc_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool Actor_Combat_lambda_863b2bcc_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, apArg);
	return true;
}
}   // namespace ns_Actor_Combat_lambda_863b2bcc_helper_func_cdecl

// @f4 0x140e08c40
namespace ns_Actor_Combat_lambda_5c73b28a_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool Actor_Combat_lambda_5c73b28a_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_Actor_Combat_lambda_5c73b28a_operator_call

// @f4 0x140e08c90
namespace ns_Actor_Combat_lambda_5c73b28a_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Actor_Combat_lambda_5c73b28a_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_Actor_Combat_lambda_5c73b28a_helper_func_cdecl

// @f4 0x140e08d10
namespace ns_Actor_Combat_lambda_6872377f_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Actor_Combat_lambda_6872377f_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_Actor_Combat_lambda_6872377f_operator_call

// @f4 0x140e08d60
namespace ns_Actor_Combat_lambda_6872377f_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Actor_Combat_lambda_6872377f_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_Actor_Combat_lambda_6872377f_helper_func_cdecl

// @f4 0x140e08e20
namespace ns_Actor_Combat_lambda_71e7575b_operator_call {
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
int Actor_Combat_lambda_71e7575b_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, slot);
    return 1;
}
}   // namespace ns_Actor_Combat_lambda_71e7575b_operator_call

// @f4 0x140e08e60
namespace ns_Actor_Combat_lambda_b3304082_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int Actor_Combat_lambda_b3304082_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_Actor_Combat_lambda_b3304082_operator_call

// @f4 0x140e08e90
namespace ns_Actor_Combat_lambda_de5c96e4_operator_call {
uint64_t BGSObjectInstance_operator_assign(uint64_t);

bool Actor_Combat_lambda_de5c96e4_operator_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value91 = *reinterpret_cast<const uint64_t*>(arg2 + 0x20);
    const uint32_t value131 = *reinterpret_cast<const uint32_t*>(value91 + 0x38);
    if (!((value131 - 1) > 5)) {
        const uint64_t value231 = *reinterpret_cast<const uint64_t*>(value61);
        BGSObjectInstance_operator_assign(value231);
    }
    const uint64_t value311 = *reinterpret_cast<const uint64_t*>(value61);
    const uint64_t value361 = *reinterpret_cast<const uint64_t*>(value311);
    return value361 == static_cast<uint64_t>(0);
}
}   // namespace ns_Actor_Combat_lambda_de5c96e4_operator_call

// @f4 0x140e09040
namespace ns_Actor_Combat_lambda_e687dbce_operator_call {
uint64_t BGSInventoryItem_IsEquipped_uint(uint64_t, uint32_t);
uint64_t BGSInventoryItem_ForEachStack_GetCurrentWeaponHealthPctFunctor(uint64_t, uint64_t);

uint32_t Actor_Combat_lambda_e687dbce_operator_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = BGSInventoryItem_IsEquipped_uint(arg2, 0);
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
        if (!(value2 == 0)) {
            const uint8_t value4 = *reinterpret_cast<const uint8_t*>(value2 + 0x1a);
            if (!(value4 != 0x2b)) {
                BGSInventoryItem_ForEachStack_GetCurrentWeaponHealthPctFunctor(arg2, value3);
                const uint32_t value6 = *reinterpret_cast<const uint32_t*>(value3 + 0x14);
                return value6;
            }
            const uint32_t value5 = *reinterpret_cast<const uint32_t*>(value3 + 0x14);
            return value5;
        }
        const uint32_t value4 = *reinterpret_cast<const uint32_t*>(value3 + 0x14);
        return value4;
    }
    return 1;
}
}   // namespace ns_Actor_Combat_lambda_e687dbce_operator_call

// @f4 0x140e091c0
namespace ns_Actor_Combat_lambda_eebc0212_operator_call {
// addr: 0x140e091c0
// src: PC_PDB_2019 0x140e091c0
// src: public symbol name, PC_PDB_2019 0x140e091c0
// Per-weapon visitor from Actor_Combat: records whether any equipped weapon
// is in an attack state and stops the walk once one is mid-attack.

struct EquippedWeaponData {
    char pad00[0x38];
    uint32_t attackState;       // 0x38
};

struct EquippedWeapon {
    char pad00[0x20];
    EquippedWeaponData* data;     // 0x20
};

inline bool IsMidAttackState(uint32_t state)
{
    bool result = false;
    if (state >= 1 && state <= 3)
        result = true;
    else if (state == 6)
        result = true;
    else if (state >= 8 && state <= 12)
        result = true;
    else if (state >= 15 && state <= 16)
        result = true;
    return result;
}

struct Closure {
    bool* isAttacking;          // 0x00

    uint32_t Actor_Combat_lambda_eebc0212_operator_call(const EquippedWeapon& arEquippedWeapon) const;
};

uint32_t Closure::Actor_Combat_lambda_eebc0212_operator_call(const EquippedWeapon& arEquippedWeapon) const
{
    uint32_t state = arEquippedWeapon.data->attackState;
    *isAttacking = *isAttacking || (state >= 1 && state <= 6);
    return state != 0 ? !IsMidAttackState(state) : 1;
}
}   // namespace ns_Actor_Combat_lambda_eebc0212_operator_call

// @f4 0x140e09240
namespace ns_Actor_Combat_lambda_9b50db13_ctor {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* Actor_Combat_lambda_9b50db13_ctor(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}
}   // namespace ns_Actor_Combat_lambda_9b50db13_ctor

// @f4 0x140e09260
namespace ns_Actor_Combat_lambda_9b50db13_operator_call {
struct ItemSub {
    uint8_t pad00[0x38];
    uint32_t kind;
};

struct Item {
    uint8_t pad00[0x20];
    ItemSub* sub;
};

struct Functor {
    bool* flagPtr;
};

extern "C" uint32_t Actor_Combat_lambda_9b50db13_operator_call(const Functor* self, const Item* item) {
    uint32_t kind = item->sub->kind;
    bool* flag = self->flagPtr;
    *flag = *flag || (kind >= 1 && kind <= 6);
    if (kind != 0) {
        bool stop = false;
        if (kind >= 1 && kind <= 2) {
            stop = true;
        } else if (kind == 6) {
            stop = true;
        } else if (kind >= 8 && kind <= 11) {
            stop = true;
        } else if (kind == 15) {
            stop = true;
        }
        return stop ? 0 : 1;
    }
    return 1;
}
}   // namespace ns_Actor_Combat_lambda_9b50db13_operator_call

// @f4 0x140e092d0
namespace ns_Actor_Combat_lambda_fae163dd_ctor {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* Actor_Combat_lambda_fae163dd_ctor(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}
}   // namespace ns_Actor_Combat_lambda_fae163dd_ctor

// @f4 0x140e092f0
namespace ns_Actor_Combat_lambda_fae163dd_operator_call {
struct CombatFlagState
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t weaponKind;
};

struct EquippedWeaponInfo
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    CombatFlagState* state;
};

struct CombatFlagLambda
{
    bool* flag;

    int32_t operator()(const EquippedWeaponInfo* arEquippedWeapon) const;
};

int32_t CombatFlagLambda::operator()(const EquippedWeaponInfo* arEquippedWeapon) const
{
    unsigned int kind = arEquippedWeapon->state->weaponKind;
    *flag = *flag || (kind - 1 <= 5);
    int32_t result;
    if (kind != 0)
        result = (kind - 8 > 9);
    else
        result = 1;
    return result;
}
}   // namespace ns_Actor_Combat_lambda_fae163dd_operator_call

// @f4 0x140e09340
namespace ns_Actor_Combat_lambda_02a0ea38_ctor {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* Actor_Combat_lambda_02a0ea38_ctor(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}
}   // namespace ns_Actor_Combat_lambda_02a0ea38_ctor

// @f4 0x140e09360
namespace ns_Actor_Combat_lambda_02a0ea38_operator_call {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

struct WeaponTypeData {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    int iType;   // 0x38
};

struct EquippedWeapon {
    void* pObject;          // 0x00
    void* spInstanceData;   // 0x08
    const void* pEquipSlot; // 0x10
    unsigned int uiEquipIndex; // 0x18
    WeaponTypeData* pData;  // 0x20
};

inline bool IsGunType(int aiType) { return (unsigned int)(aiType - 1) <= 5; }
inline bool IsMeleeType(int aiType) { return (unsigned int)(aiType - 8) <= 4; }
inline bool IsThrownType(int aiType) { return (unsigned int)(aiType - 15) <= 1; }

inline bool IsMeleeOrThrown(int aiType)
{
    bool bResult = false;
    if (IsMeleeType(aiType)) bResult = true;
    else if (IsThrownType(aiType)) bResult = true;
    return bResult;
}

struct EquippedWeaponCheck {
    bool& rbHasGun;

    BSContainer::ForEachResult Actor_Combat_lambda_02a0ea38_operator_call(const EquippedWeapon& arEquippedWeapon) const;
};

BSContainer::ForEachResult EquippedWeaponCheck::Actor_Combat_lambda_02a0ea38_operator_call(const EquippedWeapon& arEquippedWeapon) const
{
    int type = arEquippedWeapon.pData->iType;
    rbHasGun = rbHasGun || IsGunType(type);
    return type ? (BSContainer::ForEachResult)!IsMeleeOrThrown(type) : BSContainer::kContinue;
}
}   // namespace ns_Actor_Combat_lambda_02a0ea38_operator_call

// @f4 0x140e093d0
namespace ns_Actor_Combat_lambda_8b7375a5_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* Actor_Combat_lambda_8b7375a5_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_Actor_Combat_lambda_8b7375a5_ctor

// @f4 0x140e093f0
namespace ns_Actor_Combat_lambda_8b7375a5_operator_call {
struct FlagHolder
{
    uint8_t flag;
};

struct Outer
{
    FlagHolder* holder;
    void** target;
};

struct Record
{
    uint8_t unknown000[0x38];
    uint32_t value;
};

struct Source
{
    uint8_t unknown000[0x18];
    uint32_t index;
    uint8_t unknown01c[4];
    Record* record;
};

extern "C" void StopActorAttack_Actor_Combat(void* target, uint32_t index);

uint32_t Actor_Combat_lambda_8b7375a5_operator_call(Outer* outer, Source* source)
{
    FlagHolder* holder = outer->holder;
    Record* record = source->record;
    uint32_t value = record->value;
    int enabled = (holder->flag != 0 || value - 1 <= 5) ? 1 : 0;
    holder->flag = (uint8_t)enabled;
    if (value != 0)
        StopActorAttack_Actor_Combat(*outer->target, source->index);
    return 1;
}
}   // namespace ns_Actor_Combat_lambda_8b7375a5_operator_call

// @f4 0x140e09460
namespace ns_Actor_Combat_lambda_1ddcb5f4_operator_call {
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

uint32_t Actor_Combat_lambda_1ddcb5f4_operator_call(Functor* self, Form** form)
{
    return (*self)(form);
}
}   // namespace ns_Actor_Combat_lambda_1ddcb5f4_operator_call

// @f4 0x140e094c0
namespace ns_Actor_Combat_lambda_ec6ee90b_operator_call {
// Callee: refcounted pointer assignment (object/counter pair).  src: call target 0x1402f7c20
struct RefPtr {
    void* object;
    void* counter;
};

void BGSObjectInstance_operator_assign(RefPtr* dst, RefPtr* src);

// A form-like record: the discriminator at offset 0 and the one compared at offset 0x1a.
struct FormInfo {
    uint8_t kind;
    uint8_t reserved[0x19];
    uint8_t matchKind;
};

// Holder of the refcounted slot managed by this routine.
struct RefCell {
    RefPtr* slot;
};

struct Arg1 {
    FormInfo* info;
    RefCell** cell;
};

struct RangeInfo {
    uint8_t reserved[0x38];
    uint32_t selector;
};

struct Arg2 {
    RefPtr ref;
    uint8_t reserved[0x10];
    RangeInfo* range;
};

// Actor_Combat_lambda_ec6ee90b_operator_call: compared discriminators decide whether the refcounted slot is rebound.
int Actor_Combat_lambda_ec6ee90b_operator_call(Arg1* a, Arg2* b)
{
    FormInfo* left = a->info;
    FormInfo* right = (FormInfo*)b->ref.object;
    if (right->matchKind == left->kind)
    {
        RefCell* cell = *a->cell;
        uint32_t selector = b->range->selector - 1;
        if (selector <= 5)
            BGSObjectInstance_operator_assign(cell->slot, &b->ref);

        return cell->slot->object == nullptr;
    }
    return 1;
}
}   // namespace ns_Actor_Combat_lambda_ec6ee90b_operator_call

// @f4 0x140e09800
namespace ns_Actor_Combat_lambda_5b112882_operator_call {
// addr: 0x140e09800
// src: public symbol name, PC_PDB_2019 0x140e09800
struct WeaponForm { char pad[0x38]; unsigned int type; };
struct EquippedItem { char pad[0x20]; WeaponForm* form; };
struct Outer { bool* flag; };
struct Closure { Outer* outer; };

int Actor_Combat_lambda_5b112882_operator_call(Closure* self, EquippedItem* arEquippedItem)
{
    Outer* outer = self->outer;
    unsigned int type = arEquippedItem->form->type;
    *outer->flag = *outer->flag || (type - 1 <= 5);
    if (type != 0) {
        bool r = false;
        if (type - 1 <= 1) r = true;
        else if (type == 6) r = true;
        else if (type - 8 <= 3) r = true;
        else if (type == 15) r = true;
        return !r;
    }
    return 1;
}
}   // namespace ns_Actor_Combat_lambda_5b112882_operator_call

// @f4 0x140e09870
namespace ns_Actor_Combat_lambda_747b3f9c_ctor {
void* Actor_Combat_lambda_747b3f9c_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace ns_Actor_Combat_lambda_747b3f9c_ctor

// @f4 0x140e09880
namespace ns_Actor_Combat_lambda_747b3f9c_operator_call {
namespace BSContainer {enum ForEachResult {kStop,kContinue};}
class TESBoundObject;class TBO_InstanceData;class BGSEquipSlot;class TESAmmo;class AimModel;class MuzzleFlash;class NiAVObject;
template<class T>class NiPointer {public:T* pObject;};
class EquippedItemData:public NiRefObject {};
enum ATTACK_STATE_ENUM {AttackStateNone=0};
class EquippedWeaponData:public EquippedItemData {
public:TESAmmo* pAmmo;unsigned int uiAmmoCount;AimModel* pAimModel;MuzzleFlash* pMuzzleFlash;NiAVObject* pFireNode;ATTACK_STATE_ENUM eAttackState;
    static bool StopsTraversal(unsigned int state){return state>=8 && state<=17;}
};
class BGSObjectInstance {public:TESBoundObject* object;TBO_InstanceData* data;};
class BGSEquipIndex {public:unsigned int value;};
class EquippedItem {
public:BGSObjectInstance Item;const BGSEquipSlot* pEquipSlot;BGSEquipIndex EquipIndex;NiPointer<EquippedItemData> spData;
};
struct AttackStateAccumulator {
    bool& hasPrimaryAttackState;
    BSContainer::ForEachResult operator()(const EquippedItemData* data)const {
        unsigned int state=static_cast<unsigned int>(static_cast<const EquippedWeaponData*>(data)->eAttackState);
        hasPrimaryAttackState=hasPrimaryAttackState || (state>=1 && state<=6);
        if(state!=0)return static_cast<BSContainer::ForEachResult>(!EquippedWeaponData::StopsTraversal(state));
        return BSContainer::kContinue;
    }
};
struct EquippedAttackStateVisitor {
    AttackStateAccumulator& accumulator;
    BSContainer::ForEachResult operator()(const EquippedItem& arEquippedItem)const;
};
// src: PC_PDB_2019 0x140e09880
// src: reasoned lambda and capture names, attack-state field from measured EquippedWeaponData layout
BSContainer::ForEachResult EquippedAttackStateVisitor::operator()(const EquippedItem& arEquippedItem)const {
    return accumulator(arEquippedItem.spData.pObject);
}
}   // namespace ns_Actor_Combat_lambda_747b3f9c_operator_call

// @f4 0x140e098d0
namespace ns_Actor_Combat_lambda_aacee7fb_ctor {
void* Actor_Combat_lambda_aacee7fb_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace ns_Actor_Combat_lambda_aacee7fb_ctor

// @f4 0x140e098e0
namespace ns_Actor_Combat_lambda_aacee7fb_operator_call {
namespace BSContainer {enum ForEachResult {Stop,Continue};}
class EquippedItemData;
class EquippedWeaponData {
public:unsigned int AttackState()const{return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this)+56);}
 static bool StopsTraversal(unsigned int state){bool stop=false;if(state>=8&&state<=12)stop=true;else if(state>=15&&state<=16)stop=true;return stop;}
};
class EquippedItem {public:const EquippedItemData* Data()const{return *reinterpret_cast<const EquippedItemData* const*>(reinterpret_cast<const char*>(this)+32);}};
struct AttackStateResult {
 bool& found;
 BSContainer::ForEachResult operator()(const EquippedItemData* data)const {
  unsigned int state=reinterpret_cast<const EquippedWeaponData*>(data)->AttackState();
  found=found||(state>=1&&state<=6);
  if(state!=0)return static_cast<BSContainer::ForEachResult>(!EquippedWeaponData::StopsTraversal(state));return BSContainer::Continue;
 }
};
struct EquippedAttackBlockVisitor {
 AttackStateResult& result;
 BSContainer::ForEachResult operator()(const EquippedItem&)const;
};
// src: PC_PDB_2019 0x140e098e0
// src: reasoned name for the equipped-item callback and its capture
BSContainer::ForEachResult EquippedAttackBlockVisitor::operator()(const EquippedItem& arEquippedItem)const {
 return result(arEquippedItem.Data());
}
}   // namespace ns_Actor_Combat_lambda_aacee7fb_operator_call

// @f4 0x140e09950
namespace ns_Actor_Combat_lambda_26e7295b_ctor {
void* Actor_Combat_lambda_26e7295b_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace ns_Actor_Combat_lambda_26e7295b_ctor

// @f4 0x140e09960
namespace ns_Actor_Combat_lambda_26e7295b_operator_call {
struct Entry
{
    char pad00[0x38];
    uint32_t type;                  // 0x38
};

struct Item
{
    char pad00[0x18];
    uint32_t id;                    // 0x18
    uint32_t pad1c;
    Entry* entry;         // 0x20
};

struct Target;
void StopActorAttack_Actor_Combat(Target* target, uint32_t id);

struct Captures
{
    bool* found;                    // 0x00
    Target** target;      // 0x08
};

struct Visitor
{
    Captures* captures;

    int Actor_Combat_lambda_26e7295b_operator_call(Item* item);
};

int Visitor::Actor_Combat_lambda_26e7295b_operator_call(Item* item)
{
    uint32_t type = item->entry->type;
    Captures* c = captures;
    bool* found = c->found;
    *found = *found || (type - 1) <= 5;
    if (type)
        StopActorAttack_Actor_Combat(*c->target, item->id);
    return true;
}
}   // namespace ns_Actor_Combat_lambda_26e7295b_operator_call

// @f4 0x140e09c90
namespace ns_Actor_Combat_lambda_b467c6d8_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;

struct Object
{
    Object3* m0;
    Object5* m8;
};

struct Object2
{
    Object4* m0;
    uint8_t pad8[0x10];
    int m18;
    uint8_t pad1c[0x4];
    Object7* m20;
};

struct Object3
{
    unsigned char m0;
};

struct Object4
{
    uint8_t pad0[0x1a];
    unsigned char m1a;
};

struct Object5
{
    Object6* m0;
};

struct Object6
{
    Object8* m0;
    Object9* m8;
};

struct Object7
{
    uint8_t pad0[0x38];
    int m38;
};

struct Object8
{
    unsigned char m0;
};

struct Object9
{
    void* m0;
};

extern "C" void StopActorAttack_Actor_Combat(void*, int, int, void*);

int Actor_Combat_lambda_b467c6d8_operator_call(Object* apArg1, Object2* apArg2)
{
    if (apArg2->m0->m1a == apArg1->m0->m0)
    {
        Object6* value3 = apArg1->m8->m0;
        Object8* value4 = value3->m0;
        int value2 = apArg2->m20->m38;
        int value;
        if (value4->m0 == 0 && ((unsigned int)(value2 - 1)) > 5)
        {
            value = 0;
        }
        else
        {
            value = 1;
        }
        (&value4->m0)[0] = value;
        if (value2 != 0)
        {
            StopActorAttack_Actor_Combat(value3->m8->m0, apArg2->m18, value2, value3);
        }
    }
    return 1;
}
}   // namespace ns_Actor_Combat_lambda_b467c6d8_operator_call

// @f4 0x140e09d50
namespace ns_Find_Bleedout_Event_ArrayEqualFunctor {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_Bleedout_Event_ArrayEqualFunctor(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_Bleedout_Event_ArrayEqualFunctor

// @f4 0x140e09da0
namespace ns_Find_BSTEventSink_Bleedout_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_Bleedout_Event(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_Bleedout_Event

// @f4 0x140e09df0
namespace ns_Find_ContractedDisease_Event_ArrayEqualFunctor {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_ContractedDisease_Event_ArrayEqualFunctor(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_ContractedDisease_Event_ArrayEqualFunctor

// @f4 0x140e09e40
namespace ns_Find_BSTEventSink_ContractedDisease_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_ContractedDisease_Event(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_ContractedDisease_Event

// @f4 0x140e09e90
#pragma push_macro("LocalBGSObjectInstance")
#pragma push_macro("LocalCombatUtilities")
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_5eaa2077 {
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<<lambda_5eaa2077d2e58be8607e5e5b2560b811> >
// addr: 0x140e09e90
// src: public symbol name, PC_PDB_2019 0x140e09e90
#define LocalCombatUtilities CombatUtilities
#define LocalBGSObjectInstance BGSObjectInstance

class Actor;
class TESForm;
class LocalBGSObjectInstance { public: TESForm* pObject; void* pInstanceData; };

class LocalCombatUtilities
{
public:
    static float CalculateItemDPS(Actor* apActor, const LocalBGSObjectInstance& arInstance, TESForm* apAmmo, Actor* apTarget);
};

struct EquippedItem
{
    LocalBGSObjectInstance kItem;
    char pad[0x18];
};

namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

// lambda captures: [&fTotalDPS, pActor, &pTarget]
struct Lambda
{
    float* pTotalDPS;
    Actor* pActor;
    Actor** ppTarget;
    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        *pTotalDPS += LocalCombatUtilities::CalculateItemDPS(pActor, arItem.kItem, 0, *ppTarget);
        return BSContainer::kContinue;
    }
};

struct EquippedItemArray
{
    EquippedItem* pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;
    unsigned int pad14;

    class iterator
    {
    public:
        explicit iterator(const EquippedItem* apCurrent = 0) : pCurrent(apCurrent) {}
        const EquippedItem& operator*() const { return *pCurrent; }
        iterator& operator++() { ++pCurrent; return *this; }
        bool operator!=(const iterator& arOther) const { return pCurrent != arOther.pCurrent; }
    private:
        const EquippedItem* pCurrent;
    };

    iterator begin() const
    {
        if (!uiSize)
            return iterator();
        return iterator(pData);
    }

    iterator end() const
    {
        return iterator(uiSize ? pData + uiSize : 0);
    }

    BSContainer::ForEachResult BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_5eaa2077(Lambda& arFunctor) const;
};

BSContainer::ForEachResult EquippedItemArray::BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_5eaa2077(Lambda& arFunctor) const
{
    for (iterator iter = begin(), iterEnd = end(); iter != iterEnd; ++iter)
    {
        if (arFunctor(*iter) == BSContainer::kStop)
            return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_5eaa2077
#pragma pop_macro("LocalBGSObjectInstance")
#pragma pop_macro("LocalCombatUtilities")

// @f4 0x140e09f20
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_6d3f1e98 {
// Index of an equip slot (0xFFFFFFFF = none).
struct BGSEquipIndex
{
    uint32_t index;
    BGSEquipIndex(const BGSEquipIndex& other) : index(other.index) {}
    BGSEquipIndex(uint32_t value) : index(value) {}
};

extern const BGSEquipIndex BGSEquipIndex_INVALID;

class TESForm
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;

    uint8_t GetEquipKind() const { return *(reinterpret_cast<const uint8_t*>(this) + 0x2cf); }
};

struct EquippedItem
{
    TESForm* object;
    void* unk08;
    void* unk10;
    BGSEquipIndex equipIndex;
    uint32_t unk1c;
    void* unk20;
};

struct EquippedItemArray : BSTArrayHeapAllocator, BSTArrayBase
{
    struct iterator
    {
        EquippedItem* ptr;
        iterator(EquippedItem* p) : ptr(p) {}
        EquippedItem& operator*() const { return *ptr; }
        iterator& operator++() { ++ptr; return *this; }
        bool operator!=(const iterator& o) const { return ptr != o.ptr; }
    };
    iterator begin() { return iterator(size == 0 ? 0 : static_cast<EquippedItem*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<EquippedItem*>(data) + size); }
};

struct IndexCapture
{
    BGSEquipIndex* index;
};

// Stores the equip index of the first equipped item of the wanted form type.
struct FindEquipIndex
{
    const uint8_t* formType;
    IndexCapture* const* capture;

    int operator()(EquippedItem& item) const
    {
        if (item.object->formType == *formType)
        {
            IndexCapture* target = *capture;
            *target->index = static_cast<uint8_t>(item.object->GetEquipKind() - 7) <= 2 ? BGSEquipIndex(item.equipIndex) : BGSEquipIndex(BGSEquipIndex_INVALID);
            return target->index->index == 0xFFFFFFFF ? 1 : 0;
        }
        return 1;
    }
};

// Visits each equipped item until the visitor stops; returns the last visit result (1 = continue).
int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_6d3f1e98(EquippedItemArray& items, const FindEquipIndex& visitor)
{
    int result = 1;
    for (EquippedItem& item : items)
    {
        result = visitor(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_6d3f1e98

// @f4 0x140e09fd0
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_6eaaeefb {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

// Read-only iterator over a BSTArray.
template <class T>
class BSTArrayConstIterator {
public:
    BSTArrayConstIterator(const T* apItem) : pItem(apItem) {}
    const T& operator*() const { return *pItem; }
    BSTArrayConstIterator& operator++() {
        ++pItem;
        return *this;
    }
    bool operator!=(const BSTArrayConstIterator& arOther) const { return pItem != arOther.pItem; }

    const T* pItem;
};

// The engine's dynamic array (only what this unit uses).
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? nullptr : static_cast<const T*>(this->data)); }
    BSTArrayConstIterator<T> end() const { return BSTArrayConstIterator<T>(size == 0 ? nullptr : static_cast<const T*>(this->data) + size); }
};

class TESForm {
public:
    uint8_t GetFormType() const { return cFormType; }

    uint8_t aUnknown[0x1a];
    uint8_t cFormType;
};

// The slot index an item is equipped in.
struct BGSEquipIndex {
    BGSEquipIndex(uint32_t auiIndex) : uiIndex(auiIndex) {}
    BGSEquipIndex(const BGSEquipIndex& arIndex) : uiIndex(arIndex.uiIndex) {}

    uint32_t uiIndex;
};

extern uint32_t BGSEquipIndex_INVALID;

struct BGSObjectInstance {
    bool operator==(const BGSObjectInstance& arInstance) const {
        return pObject == arInstance.pObject && pInstanceData == arInstance.pInstanceData;
    }

    TESForm* pObject;
    void* pInstanceData;
};

struct EquippedItem {
    BGSObjectInstance kItem;
    const void* pEquipSlot;
    BGSEquipIndex kEquipIndex;
    void* pData;
};

// The search of Actor::GetWeaponEquipIndex: stores the equip index of the item that holds the instance.
struct EquipIndexSearch {
    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const {
        *pResult = (!pInstance->pObject || *pInstance == arItem.kItem) ? arItem.kEquipIndex : BGSEquipIndex(BGSEquipIndex_INVALID);
        return pResult->uiIndex == 0xffffffff ? BSContainer::kContinue : BSContainer::kStop;
    }

    BGSEquipIndex* pResult;
    const BGSObjectInstance* pInstance;
};

// Runs the search on the equipped items of one form type.
struct EquipIndexFinder {
    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const {
        if (arItem.kItem.pObject->GetFormType() == *pFormType) {
            return (**ppSearch)(arItem);
        }
        return BSContainer::kContinue;
    }

    const uint8_t* pFormType;
    EquipIndexSearch* const* ppSearch;
};

// Calls the functor on every equipped item until it stops the walk.
// src: PC_PDB_2019 0x140e09fd0
BSContainer::ForEachResult BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_6eaaeefb(const BSTArray<EquippedItem>* apItems, const EquipIndexFinder& arFunctor) {
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (const EquippedItem& rItem : *apItems) {
        eResult = arFunctor(rItem);
        if (eResult != BSContainer::kContinue) {
            break;
        }
    }
    return eResult;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_6eaaeefb

// @f4 0x140e0a080
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_7fbd6c2a {
// Visits the entries of an array until the visitor stops, for a visitor that looks for a matching entry kind.

enum ForEachResult {
    kStop = 0,
    kContinue = 1
};

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t group;
};

struct Info {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    int32_t kind;
};

struct Entry {
    Owner* owner;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Info* info;
};

struct EntryIterator {
    explicit EntryIterator(Entry* entry) : current(entry) {}

    bool operator!=(const EntryIterator& other) const { return current != other.current; }
    EntryIterator& operator++()
    {
        ++current;
        return *this;
    }
    Entry& operator*() const { return *current; }

    Entry* current;
};

struct EntryArray {
    EntryIterator begin() const
    {
        return EntryIterator(!base.size ? 0 : static_cast<Entry*>(allocator.data));
    }
    EntryIterator end() const
    {
        return EntryIterator(!base.size ? 0 : static_cast<Entry*>(allocator.data) + base.size);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Result {
    bool** anyInRange;
};

struct Visitor {
    static bool IsInRange(int32_t kind) { return static_cast<uint32_t>(kind - 1) <= 5; }

    static bool IsBlocking(int32_t kind)
    {
        bool blocking = false;
        if (static_cast<uint32_t>(kind - 1) <= 2) {
            blocking = true;
        } else if (kind == 6) {
            blocking = true;
        } else if (static_cast<uint32_t>(kind - 8) <= 4) {
            blocking = true;
        } else if (static_cast<uint32_t>(kind - 15) <= 1) {
            blocking = true;
        }
        return blocking;
    }

    ForEachResult operator()(const Entry& entry) const
    {
        if (entry.owner->group == *group) {
            bool*& anyInRange = *result->anyInRange;
            int32_t kind = entry.info->kind;
            *anyInRange = *anyInRange || IsInRange(kind);
            if (kind != 0) {
                return IsBlocking(kind) ? kStop : kContinue;
            }
        }
        return kContinue;
    }

    const uint8_t* group;
    Result* result;
};

ForEachResult BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_7fbd6c2a(EntryArray* entries, Visitor& visitor)
{
    ForEachResult result = kContinue;
    EntryIterator it = entries->begin();
    EntryIterator last = entries->end();
    for (; it != last; ++it) {
        result = visitor(*it);
        if (result != kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_7fbd6c2a

// @f4 0x140e0a160
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_a2b391e2 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

// src: PC_PDB_2019 (TESForm: the form type at 0x1a)
class TESForm
{
public:
    char cTESForm[0x1a];
    unsigned char cFormType;
};

class TBO_InstanceData;
class BGSEquipSlot;

// src: PC_PDB_2019 (BGSEquipIndex)
class BGSEquipIndex
{
public:
    BGSEquipIndex(const BGSEquipIndex& arIndex) : uiIndex(arIndex.uiIndex) {}

    unsigned int uiIndex;
};

extern BGSEquipIndex BGSEquipIndex_INVALID;   // the invalid equip index

// The data kept with an equipped item (its value at 0x38 is the one this lambda compares).  src: offsets used here
struct EquippedItemData
{
    char cData[0x38];
    unsigned int uiValue;
};

// src: PC_PDB_2019 (EquippedItem, 40 bytes)
struct EquippedItem
{
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
    const BGSEquipSlot* pEquipSlot;
    BGSEquipIndex kEquipIndex;
    EquippedItemData* spData;
};

// What the enclosing lambda in Actor_Combat.cpp captures: the flag it sets.
struct CheckEquippedValueCaptures
{
    bool& rbFound;
};

// The value ranges this lambda tests (the meaning of the value is not known here).
inline bool IsValueInFirstRange(unsigned int auiValue)
{
    return auiValue >= 1 && auiValue <= 6;
}

inline bool IsValueInSecondRange(unsigned int auiValue)
{
    bool bResult = false;
    if (auiValue >= 1 && auiValue <= 2)
        bResult = true;
    else if (auiValue == 6)
        bResult = true;
    else if (auiValue >= 8 && auiValue <= 11)
        bResult = true;
    else if (auiValue == 15)
        bResult = true;
    return bResult;
}

// The lambda in Actor_Combat.cpp that checks the data value of the equipped items of a type.
class lambda_a2b391e2c34e60ccbd993f9af4797d0a
{
public:
    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        if (arItem.pObject->cFormType == rcFormType)
        {
            const CheckEquippedValueCaptures* pCaptures = rpCaptures;
            const unsigned int uiValue = arItem.spData->uiValue;
            pCaptures->rbFound = pCaptures->rbFound || IsValueInFirstRange(uiValue);
            if (uiValue)
                return IsValueInSecondRange(uiValue) ? BSContainer::Stop : BSContainer::Continue;
        }
        return BSContainer::Continue;
    }

    const unsigned char& rcFormType;
    const CheckEquippedValueCaptures* const& rpCaptures;
};

// Visits the elements until the functor stops.
// src: PC_PDB_2019 0x140e0a160
template <class T>
template <class F>
BSContainer::ForEachResult BSTArray<T>::ForEach(const F& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}

template BSContainer::ForEachResult BSTArray<EquippedItem>::ForEach<lambda_a2b391e2c34e60ccbd993f9af4797d0a>(
    const lambda_a2b391e2c34e60ccbd993f9af4797d0a& functor) const;
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_a2b391e2

// @f4 0x140e0a240
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_b467c6d8 {
struct ActionTarget;
void StopActorAttack_Actor_Combat(ActionTarget* target, uint32_t entryId, uint32_t status);

struct EntryDescriptor
{
    void** dispatch;
    void* owner;
    uint32_t identifier;
    uint32_t flags;
    uint16_t revision;
    uint8_t category;
};

struct EntryState
{
    uint64_t stateData[7];
    uint32_t status;
};

struct Entry
{
    EntryDescriptor* descriptor;
    void* source;
    void* target;
    uint32_t identifier;
    EntryState* state;
};

struct EntryArray
{
    Entry* entries;
    size_t capacity;
    uint32_t count;

    Entry* Begin() const { return count == 0 ? 0 : entries; }
    Entry* End() const { return count == 0 ? 0 : entries + count; }
};

struct ScanResult
{
    bool* hasActiveEntry;
    ActionTarget** target;
};

struct EntryVisitor
{
    const uint8_t* category;
    ScanResult** result;

    void Visit(const Entry& entry) const
    {
        if (entry.descriptor->category == *category)
        {
            ScanResult* output = *result;
            const uint32_t status = entry.state->status;
            *output->hasActiveEntry = (*output->hasActiveEntry || status - 1 <= 5) ? 1 : 0;
            if (status)
                StopActorAttack_Actor_Combat(*output->target, entry.identifier, status);
        }
    }
};

uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_b467c6d8(const EntryArray* source, const EntryVisitor& visitor)
{
    Entry* current = source->Begin();
    Entry* end = source->End();

    for (; current != end; ++current)
        visitor.Visit(*current);
    return 1;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_b467c6d8

// @f4 0x140e0a370
namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_bfc5a609 {
struct Item;
struct Context;

uint32_t Actor_Combat_lambda_bfc5a609_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_bfc5a609(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = Actor_Combat_lambda_bfc5a609_operator_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_bfc5a609

// @f4 0x140e0a480
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_d1f1d820 {
namespace BSContainer
{
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

struct EquippedItemData
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t uiCategory;
};

struct EquippedItem
{
    TESForm* pObject;
    void* pInstanceData;
    void* pEquipSlot;
    uint32_t uiEquipIndex;
    uint32_t uiPad1C;
    EquippedItemData* pData;
};

extern "C" BSContainer::ForEachResult Actor_Combat_lambda_7ef71a16_operator_call(void* apCallback, uint32_t auiCategory, const EquippedItem* apItem, uint32_t auiEquipIndex);

struct EquippedItemOuterCapture
{
    bool* pbHasMatchingCategory;
    void* pCallback;
};

struct EquippedItemLambda
{
    const uint8_t* pExpectedFormType;
    EquippedItemOuterCapture** ppOuter;

    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        if (arItem.pObject->cFormType == *pExpectedFormType)
        {
            EquippedItemOuterCapture* pOuter = *ppOuter;
            uint32_t uiCategory = arItem.pData->uiCategory;
            bool* pbFlag = pOuter->pbHasMatchingCategory;
            *pbFlag = *pbFlag || (uiCategory >= 1 && uiCategory <= 6);

            if (uiCategory != 0)
                return Actor_Combat_lambda_7ef71a16_operator_call(pOuter->pCallback, uiCategory, &arItem, arItem.uiEquipIndex);
        }
        return BSContainer::FER_CONTINUE;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        const T& operator*() const { return *pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pItem != arOther.pItem; }
        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }

    BSContainer::ForEachResult ForEach(const EquippedItemLambda& functor) const;
};

// src: PC_PDB_2019 0x140e0a480
template <>
BSContainer::ForEachResult BSTArray<EquippedItem, BSTArrayHeapAllocator>::ForEach(const EquippedItemLambda& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::FER_CONTINUE;
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::FER_CONTINUE)
            break;
    }
    return eResult;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_d1f1d820

// @f4 0x140e0a590
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_e04f3046 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

// src: PC_PDB_2019 (TESForm: the form type at 0x1a)
class TESForm
{
public:
    char cTESForm[0x1a];
    unsigned char cFormType;
};

class TBO_InstanceData;
class BGSEquipSlot;

// src: PC_PDB_2019 (BGSEquipIndex)
class BGSEquipIndex
{
public:
    BGSEquipIndex(const BGSEquipIndex& arIndex) : uiIndex(arIndex.uiIndex) {}

    unsigned int uiIndex;
};

extern BGSEquipIndex BGSEquipIndex_INVALID;   // the invalid equip index

// The data kept with an equipped item (its value at 0x38 is the one this lambda compares).  src: offsets used here
struct EquippedItemData
{
    char cData[0x38];
    unsigned int uiValue;
};

// src: PC_PDB_2019 (EquippedItem, 40 bytes)
struct EquippedItem
{
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
    const BGSEquipSlot* pEquipSlot;
    BGSEquipIndex kEquipIndex;
    EquippedItemData* spData;
};

// What the enclosing lambda in Actor_Combat.cpp captures: where the equip index goes, and the value to look for.
struct FindEquipIndexCaptures
{
    BGSEquipIndex& rEquipIndex;
    const unsigned int& ruiValue;
};

// The lambda in Actor_Combat.cpp that finds the equip index of the equipped item of a type with the value.
class lambda_e04f30467662860a5a0c9295fbd50dfb
{
public:
    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        if (arItem.pObject->cFormType == rcFormType)
        {
            const FindEquipIndexCaptures* pCaptures = rpCaptures;
            pCaptures->rEquipIndex = arItem.spData->uiValue == pCaptures->ruiValue ? arItem.kEquipIndex : BGSEquipIndex(BGSEquipIndex_INVALID);
            return pCaptures->rEquipIndex.uiIndex == 0xffffffff ? BSContainer::Continue : BSContainer::Stop;
        }
        return BSContainer::Continue;
    }

    const unsigned char& rcFormType;
    const FindEquipIndexCaptures* const& rpCaptures;
};

// Visits the elements until the functor stops.
// src: PC_PDB_2019 0x140e0a590
template <class T>
template <class F>
BSContainer::ForEachResult BSTArray<T>::ForEach(const F& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}

template BSContainer::ForEachResult BSTArray<EquippedItem>::ForEach<lambda_e04f30467662860a5a0c9295fbd50dfb>(
    const lambda_e04f30467662860a5a0c9295fbd50dfb& functor) const;
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_e04f3046

// @f4 0x140e0a640
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e687dbce {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x10];
    int m10;
};

struct Object2
{
    Object4* m0;
};

struct Object3
{
    Object5* m0;
};

struct Object4
{
    uint8_t pad0[0x1a];
    unsigned char m1a;
};

struct Object5
{
    uint8_t pad0[0x14];
    int m14;
};

extern "C" bool BGSInventoryItem_IsEquipped_uint(void* a, int b);
extern "C" void* BGSInventoryItem_ForEachStack_GetCurrentWeaponHealthPctFunctor(void* a, void* b);

int BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e687dbce(Object* apArg1, Object3* apArg2)
{
    void* value = 0;
    void* value2 = 0;
    if (apArg1->m10 != 0)
    {
        value2 = *(void**)((uint8_t*)apArg1 + 0x0);
        value = (uint8_t*)value2 + (((unsigned __int64)(unsigned int)apArg1->m10) << 4);
    }
    int result = 1;
    if ((void*)value2 != (void*)value)
    {
        Object2* cur = (Object2*)value2;
        do
        {
            int value9;
            if (BGSInventoryItem_IsEquipped_uint(cur, 0))
            {
                Object5* value8 = apArg2->m0;
                Object4* rax = cur->m0;
                Object5* rdi = apArg2->m0;
                if (rax != 0 && rax->m1a == 0x2b)
                {
                    BGSInventoryItem_ForEachStack_GetCurrentWeaponHealthPctFunctor(cur, rdi);
                }
                value9 = rdi->m14;
            }
            else
            {
                value9 = 1;
            }
            result = value9;
            if (result != 1)
            {
                break;
            }
            cur = (Object2*)((uint8_t*)cur + 0x10);
        } while (((void*)(cur)) != (void*)value);
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e687dbce

// @f4 0x140e0a6f0
namespace ns_BGSInventoryList_ForEach_lambda_e687dbce {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_e687dbce(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e687dbce(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e687dbce on the items under the read lock.
void Collection::BGSInventoryList_ForEach_lambda_e687dbce(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e687dbce(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_e687dbce

// @f4 0x140e0a740
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_ebd7a76d {
struct FormHeader {
    uint8_t header[0x1a];
    uint8_t formType;
};

struct EntryData {
    uint8_t header[0x38];
    uint32_t kind;
};

struct VisitEntry {
    FormHeader* form;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    EntryData* data;
};

struct FoundFlag {
    bool* found;
};

// Visits entries of one form type: records whether any has kind 1-6 and stops at the first kind outside 8-12/15-16.
struct EntryKindVisitor {
    const uint8_t* formType;
    FoundFlag** result;

    int operator()(VisitEntry& entry) const {
        if (entry.form->formType == *formType) {
            FoundFlag& holder = **result;
            uint32_t kind = entry.data->kind;
            *holder.found = *holder.found || (kind >= 1 && kind <= 6);
            if (kind != 0) {
                bool allowed = false;
                if (kind >= 8 && kind <= 12)
                    allowed = true;
                else if (kind >= 15 && kind <= 16)
                    allowed = true;
                return allowed ? 0 : 1;
            }
        }
        return 1;
    }
};

struct VisitEntryArray {
    VisitEntry* data;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;

    struct iterator {
        VisitEntry* ptr;
        iterator(VisitEntry* p) : ptr(p) {}
        VisitEntry& operator*() const { return *ptr; }
        iterator& operator++() {
            ++ptr;
            return *this;
        }
        bool operator!=(const iterator& other) const { return ptr != other.ptr; }
    };
    iterator begin() { return iterator(size == 0 ? 0 : data); }
    iterator end() { return iterator(size == 0 ? 0 : data + size); }

    int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_ebd7a76d(const EntryKindVisitor& visitor);
};

int VisitEntryArray::BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_ebd7a76d(const EntryKindVisitor& visitor) {
    int result = 1;
    for (VisitEntry& entry : *this) {
        result = visitor(entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_ebd7a76d

// @f4 0x140e0a810
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_ec6ee90b {
struct EntryKind
{
    uint8_t GetKind() const { return *(reinterpret_cast<const uint8_t*>(this) + 0x1A); }
};

struct EntryState
{
    uint32_t GetState() const { return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0x38); }
};

// 40-byte entry.
struct ListedEntry
{
    EntryKind* kind;
    void* unk08;
    void* unk10;
    void* unk18;
    EntryState* state;
};

struct ResultSlot
{
    void* object;
};

struct ResultHolder
{
    ResultSlot* slot;
};

void BGSObjectInstance_operator_assign(ResultSlot* slot, ListedEntry* entry);

// Captured state of the visitor: the kind to match and the holder of the result slot.
struct EntryVisitor
{
    const uint8_t* kind;
    ResultHolder** holder;

    int operator()(ListedEntry& entry) const
    {
        if (entry.kind->GetKind() == *kind)
        {
            ResultHolder* target = *holder;
            if (entry.state->GetState() - 1 <= 5)
                BGSObjectInstance_operator_assign(target->slot, &entry);
            return target->slot->object == 0;
        }
        return 1;
    }
};

struct ListedEntryArray
{
    ListedEntry* data;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;

    ListedEntry* begin() { return size == 0 ? 0 : data; }
    ListedEntry* end() { return size == 0 ? 0 : data + size; }

    int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_ec6ee90b(const EntryVisitor& visitor);
};

// Visits the entries until the visitor asks to stop.
int ListedEntryArray::BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_ec6ee90b(const EntryVisitor& visitor)
{
    int result = 1;
    for (ListedEntry& entry : *this)
    {
        result = visitor(entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_ec6ee90b

// @f4 0x140e0a8d0
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_edd8ca52 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

// src: PC_PDB_2019 (TESForm: the form type at 0x1a)
class TESForm
{
public:
    char cTESForm[0x1a];
    unsigned char cFormType;
};

class TBO_InstanceData;
class BGSEquipSlot;

// src: PC_PDB_2019 (BGSEquipIndex)
class BGSEquipIndex
{
public:
    BGSEquipIndex(const BGSEquipIndex& arIndex) : uiIndex(arIndex.uiIndex) {}

    unsigned int uiIndex;
};

extern BGSEquipIndex BGSEquipIndex_INVALID;   // the invalid equip index

// The data kept with an equipped item (its value at 0x38 is the one this lambda compares).  src: offsets used here
struct EquippedItemData
{
    char cData[0x38];
    unsigned int uiValue;
};

// src: PC_PDB_2019 (EquippedItem, 40 bytes)
struct EquippedItem
{
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
    const BGSEquipSlot* pEquipSlot;
    BGSEquipIndex kEquipIndex;
    EquippedItemData* spData;
};

// What the enclosing lambda in Actor_Combat.cpp captures: the flag it sets.
struct CheckEquippedValueCaptures
{
    bool& rbFound;
};

// The two value ranges this lambda tests.
inline bool IsValueInFirstRange(unsigned int auiValue)
{
    return auiValue >= 1 && auiValue <= 6;
}

inline bool IsValueInSecondRange(unsigned int auiValue)
{
    return auiValue >= 8 && auiValue <= 17;
}

// The lambda in Actor_Combat.cpp that checks the data value of the equipped items of a type.
class lambda_edd8ca5220e75b034eec8267266fd95e
{
public:
    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        if (arItem.pObject->cFormType == rcFormType)
        {
            const CheckEquippedValueCaptures* pCaptures = rpCaptures;
            const unsigned int uiValue = arItem.spData->uiValue;
            pCaptures->rbFound = pCaptures->rbFound || IsValueInFirstRange(uiValue);
            if (uiValue)
                return IsValueInSecondRange(uiValue) ? BSContainer::Stop : BSContainer::Continue;
        }
        return BSContainer::Continue;
    }

    const unsigned char& rcFormType;
    const CheckEquippedValueCaptures* const& rpCaptures;
};

// Visits the elements until the functor stops.
// src: PC_PDB_2019 0x140e0a8d0
template <class T>
template <class F>
BSContainer::ForEachResult BSTArray<T>::ForEach(const F& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}

template BSContainer::ForEachResult BSTArray<EquippedItem>::ForEach<lambda_edd8ca5220e75b034eec8267266fd95e>(
    const lambda_edd8ca5220e75b034eec8267266fd95e& functor) const;
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_edd8ca52

// @f4 0x140e0a970
namespace ns_AIProcess_ForEachActorKnowledge_lambda_affc49e4 {
struct BSReadWriteLock
{
    uint8_t data[0x10];
};

struct KnowledgeTarget
{
    uint8_t pad00[0x20];
    float value;
};

struct KnowledgeEntry
{
    uint8_t pad00[8];
    KnowledgeTarget* target;
};

struct KnowledgeArray
{
    KnowledgeEntry* entries;
    uint8_t pad08[8];
    uint32_t count;
};

class AIProcess
{
public:
    uint8_t pad00[0x10];
    void* highProcess;

    void ForEachActorKnowledge_lambda_affc49e4fbab7821860d2e1a9c33f52e();
};

extern "C" BSReadWriteLock* AIProcess_QKnowledgeLock(AIProcess* self) throw();
extern "C" void BSReadWriteLock_LockForRead(BSReadWriteLock* lock) throw();
extern "C" KnowledgeArray* AIProcess_QKnowledgeArray(AIProcess* self) throw();
extern "C" void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock) throw();

struct ReadLockGuard
{
    BSReadWriteLock* lock;

    ReadLockGuard(BSReadWriteLock* target) : lock(target)
    {
        BSReadWriteLock_LockForRead(lock);
    }

    ~ReadLockGuard()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

static inline KnowledgeEntry* KnowledgeBegin(KnowledgeArray* array, uint32_t count)
{
    KnowledgeEntry* entries = 0;
    if (count)
        entries = array->entries;
    return entries;
}

static inline KnowledgeEntry* KnowledgeEnd(KnowledgeArray* array, uint32_t count)
{
    KnowledgeEntry* entries = 0;
    if (count)
        entries = array->entries + count;
    return entries;
}

// src: PC_PDB_2019 0x140e0a970
void AIProcess_ForEachActorKnowledge_lambda_affc49e4(AIProcess* self)
{
    if (!self->highProcess)
        return;

    ReadLockGuard guard(AIProcess_QKnowledgeLock(self));
    KnowledgeArray* array = AIProcess_QKnowledgeArray(self);

    uint32_t count = array->count;
    KnowledgeEntry* current = KnowledgeBegin(array, count);
    KnowledgeEntry* end = KnowledgeEnd(array, count);

    for (; current != end; ++current)
        current->target->value = -3.402823466e+38f;
}
}   // namespace ns_AIProcess_ForEachActorKnowledge_lambda_affc49e4

// @f4 0x140e0a9f0
namespace ns_Actor_ForEachAttackState_lambda_193bef10 {
struct Ref {
    virtual void DeleteThis(int freeMem) {}
    long refCount;
};

struct Obj {
    uint64_t f00;
    Ref* sp08;
    ~Obj() {
        Ref* p = sp08;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct Functor {
    uint8_t* flagPtr;
    void** arg;
};

struct Wrapper {
    uint8_t* typePtr;
    Functor** fnPtr;
};

extern "C" {
extern uint32_t BGSEquipIndex_DEFAULT;
BSSpinLock* __fastcall AIProcess_GetEquippedItemArrayLock(void* proc);
void* __fastcall AIProcess_GetEquippedItemArray(void* proc);
int __fastcall BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_b467c6d8(void* mh, Wrapper* w);
void __fastcall BGSObjectInstance_ctor_TESForm(Obj* obj, uint32_t a, uint32_t b);
void __fastcall StopActorAttack_Actor_Combat(void* arg, uint32_t g, uint32_t bits);
}

class Actor {
public:
    uint64_t f000[0x130 / 8];
    uint32_t f130;
    uint32_t f134;
    uint64_t f138[(0x300 - 0x138) / 8];
    void* proc;

    int __fastcall ForEachAttackState(void** arArg);
};

// src: PC_PDB_2019 0x140e0a9f0
int __fastcall Actor::ForEachAttackState(void** arArg) {
    uint8_t local70 = 0;
    Wrapper w;
    Functor fn;
    fn.flagPtr = &local70;
    fn.arg = arArg;
    Functor* pFn = &fn;
    uint8_t local78 = 0x2b;
    void* p = proc;
    int res;
    {
        BSAutoLock<BSSpinLock> guard(AIProcess_GetEquippedItemArrayLock(p));
        void* mh = AIProcess_GetEquippedItemArray(p);
        if (mh) {
            w.typePtr = &local78;
            w.fnPtr = &pFn;
            res = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_b467c6d8(mh, &w);
        } else {
            res = 1;
        }
    }
    if (res == 1 && !local70 && (f130 & 0xe000000) != 0) {
        Obj obj;
        BGSObjectInstance_ctor_TESForm(&obj, 0, 0);
        StopActorAttack_Actor_Combat(*arArg, BGSEquipIndex_DEFAULT, (f130 >> 0x19) & 7);
        return 1;
    }
    return res;
}
}   // namespace ns_Actor_ForEachAttackState_lambda_193bef10

// @f4 0x140e0ac90
namespace ns_Actor_ForEachAttackState_lambda_7ef71a16 {
struct Ref {
    virtual void DeleteThis(int freeMem) {}
    long refCount;
};

struct Obj {
    uint64_t f00;
    Ref* sp08;
    ~Obj() {
        Ref* p = sp08;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct Functor {
    uint8_t* flagPtr;
    void* arg;
};

struct Wrapper {
    uint8_t* typePtr;
    Functor** fnPtr;
};

extern "C" {
extern uint32_t BGSEquipIndex_DEFAULT;
BSSpinLock* __fastcall AIProcess_GetEquippedItemArrayLock(void* proc);
void* __fastcall AIProcess_GetEquippedItemArray(void* proc);
int __fastcall BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_d1f1d820(void* mh, Wrapper* w);
void __fastcall BGSObjectInstance_ctor_TESForm(Obj* obj, uint32_t a, uint32_t b);
int __fastcall Actor_Combat_lambda_7ef71a16_operator_call(void* arg, uint32_t bits, Obj* obj, uint32_t g);
}

class Actor {
public:
    uint64_t f000[0x130 / 8];
    uint32_t f130;
    uint32_t f134;
    uint64_t f138[(0x300 - 0x138) / 8];
    void* proc;

    int __fastcall ForEachAttackState(void* arArg);
};

// src: PC_PDB_2019 0x140e0ac90
int __fastcall Actor::ForEachAttackState(void* arArg) {
    uint8_t local70 = 0;
    Wrapper w;
    Functor fn;
    fn.flagPtr = &local70;
    fn.arg = arArg;
    Functor* pFn = &fn;
    uint8_t local78 = 0x2b;
    void* p = proc;
    int res;
    {
        BSAutoLock<BSSpinLock> guard(AIProcess_GetEquippedItemArrayLock(p));
        void* mh = AIProcess_GetEquippedItemArray(p);
        if (mh) {
            w.typePtr = &local78;
            w.fnPtr = &pFn;
            res = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_d1f1d820(mh, &w);
        } else {
            res = 1;
        }
    }
    if (res == 1 && !local70 && (f130 & 0xe000000) != 0) {
        Obj obj;
        BGSObjectInstance_ctor_TESForm(&obj, 0, 0);
        res = Actor_Combat_lambda_7ef71a16_operator_call(arArg, (f130 >> 0x19) & 7, &obj, BGSEquipIndex_DEFAULT);
    }
    return res;
}
}   // namespace ns_Actor_ForEachAttackState_lambda_7ef71a16

// @f4 0x140e0aef0
namespace ns_Actor_ForEachAttackState_lambda_cc6d2370 {
class TESForm;

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long refCount;
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* pData = pInstanceData;
        if (pData && _InterlockedDecrement(&pData->refCount) == 0)
            delete pData;
    }

    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

namespace BSContainer {
enum ForEachResult {
    kStop,
    kContinue
};
}

struct EquippedItemState {
    uint8_t pad00[0x38];
    int iAttackState;
};

struct EquippedItem {
    TESForm* pObject;
    uint8_t pad08[0x18];
    EquippedItemState* pState;
};

struct EquippedItemArray;

class AIProcess {
public:
    BSSpinLock* GetEquippedItemLock();
    EquippedItemArray* GetEquippedItemArray();
};

BSSpinLock* AIProcess_GetEquippedItemArrayLock(AIProcess* apProcess);
EquippedItemArray* AIProcess_GetEquippedItemArray(AIProcess* apProcess);

struct AttackFunctor {
    uint8_t pad[8];
};

struct AttackStateLambda {
    bool* pbFound;
    const AttackFunctor* pFunctor;
};

struct EquippedItemFilter {
    const uint8_t* pFormType;
    const AttackStateLambda* const* ppLambda;
};

class Actor {
public:
    uint8_t pad000[0x130];
    uint32_t uiActorStateFlags;
    uint8_t pad134[0x300 - 0x134];
    AIProcess* pCurrentProcess;
};

BSContainer::ForEachResult BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_7fbd6c2a(EquippedItemArray* apArray, const EquippedItemFilter* apFilter);

// Real name Actor::ForEachAttackState<lambda> (PC_PDB_2019 0x140e0aef0); a placeholder is kept because the lambda type cannot be spelled.
BSContainer::ForEachResult Actor_ForEachAttackState_lambda_cc6d2370(const Actor* self, const AttackFunctor& arFunctor)
{
    bool bfoundMeleeAttackState = false;
    AttackStateLambda lambda = { &bfoundMeleeAttackState, &arFunctor };
    uint8_t uiFormType = 0x2b;
    const AttackStateLambda* pLambda = &lambda;
    AIProcess* pProcess = self->pCurrentProcess;
    BSSpinLock* pLock = AIProcess_GetEquippedItemArrayLock(pProcess);
    if (pLock)
        pLock->Lock();
    EquippedItemArray* pArray = AIProcess_GetEquippedItemArray(pProcess);
    BSContainer::ForEachResult result;
    if (pArray) {
        EquippedItemFilter filter = { &uiFormType, &pLambda };
        result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_7fbd6c2a(pArray, &filter);
    } else {
        result = BSContainer::kContinue;
    }
    if (pLock)
        pLock->Unlock();
    if (result == BSContainer::kContinue && !bfoundMeleeAttackState && (self->uiActorStateFlags & 0xe000000)) {
        BGSObjectInstance instance(0, 0);
        unsigned int uiState = (self->uiActorStateFlags >> 25) & 7;
        bool bMatch = false;
        if (uiState - 1 <= 2)
            bMatch = true;
        else if (uiState == 6)
            bMatch = true;
        else if (uiState - 8 <= 4)
            bMatch = true;
        else if (uiState - 0xf <= 1)
            bMatch = true;
        return bMatch ? BSContainer::kStop : BSContainer::kContinue;
    }
    return result;
}
}   // namespace ns_Actor_ForEachAttackState_lambda_cc6d2370

// @f4 0x140e0b050
namespace ns_Actor_ForEachAttackState_lambda_ef2f45a6 {
class TESForm;

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long refCount;
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* pData = pInstanceData;
        if (pData && _InterlockedDecrement(&pData->refCount) == 0)
            delete pData;
    }

    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

namespace BSContainer {
enum ForEachResult {
    kStop,
    kContinue
};
}

struct EquippedItemState {
    uint8_t pad00[0x38];
    int iAttackState;
};

struct EquippedItem {
    TESForm* pObject;
    uint8_t pad08[0x18];
    EquippedItemState* pState;
};

struct EquippedItemArray;

class AIProcess {
public:
    BSSpinLock* GetEquippedItemLock();
    EquippedItemArray* GetEquippedItemArray();
};

BSSpinLock* AIProcess_GetEquippedItemArrayLock(AIProcess* apProcess);
EquippedItemArray* AIProcess_GetEquippedItemArray(AIProcess* apProcess);

struct AttackFunctor {
    uint8_t pad[8];
};

struct AttackStateLambda {
    bool* pbFound;
    const AttackFunctor* pFunctor;
};

struct EquippedItemFilter {
    const uint8_t* pFormType;
    const AttackStateLambda* const* ppLambda;
};

class Actor {
public:
    uint8_t pad000[0x130];
    uint32_t uiActorStateFlags;
    uint8_t pad134[0x300 - 0x134];
    AIProcess* pCurrentProcess;
};

BSContainer::ForEachResult BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_ebd7a76d(EquippedItemArray* apArray, const EquippedItemFilter* apFilter);

BSContainer::ForEachResult Actor_ForEachAttackState_lambda_ef2f45a6(const Actor* self, const AttackFunctor& arFunctor)
{
    bool bfoundMeleeAttackState = false;
    AttackStateLambda lambda = { &bfoundMeleeAttackState, &arFunctor };
    uint8_t uiFormType = 0x2b;
    const AttackStateLambda* pLambda = &lambda;
    AIProcess* pProcess = self->pCurrentProcess;
    BSSpinLock* pLock = AIProcess_GetEquippedItemArrayLock(pProcess);
    if (pLock)
        pLock->Lock();
    EquippedItemArray* pArray = AIProcess_GetEquippedItemArray(pProcess);
    BSContainer::ForEachResult result;
    if (pArray) {
        EquippedItemFilter filter = { &uiFormType, &pLambda };
        result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_ebd7a76d(pArray, &filter);
    } else {
        result = BSContainer::kContinue;
    }
    if (pLock)
        pLock->Unlock();
    if (result == BSContainer::kContinue && !bfoundMeleeAttackState && (self->uiActorStateFlags & 0xe000000)) {
        BGSObjectInstance instance(0, 0);
        unsigned int uiState = (self->uiActorStateFlags >> 25) & 7;
        bool bMatch = false;
        if (uiState - 8 <= 4)
            bMatch = true;
        else if (uiState - 0xf <= 1)
            bMatch = true;
        return bMatch ? BSContainer::kStop : BSContainer::kContinue;
    }
    return result;
}
}   // namespace ns_Actor_ForEachAttackState_lambda_ef2f45a6

// @f4 0x140e0b190
namespace ns_Actor_ForEachAttackState_lambda_f8e9fa3a {
// src: PC_PDB_2019 0x140e0b190 (declaration types; members are read and written at byte offsets)

uint64_t AIProcess_ForEachEquippedItem_lambda_be16747a(uint64_t, uint8_t, uint8_t*);

class TESForm;
class TBO_InstanceData;

struct RefCounted
{
    virtual void DeleteThis(uint32_t a_flags);
    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis(1);
        }
    }
    long refCount;
};

struct InstancePtr
{
    RefCounted* ptr;
    ~InstancePtr()
    {
        if (ptr) {
            ptr->DecRef();
        }
    }
};

// src: PC_PDB_2019 0x1402f7b50
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* a_object, TBO_InstanceData* a_instanceData);

    TESForm* object;
    InstancePtr instanceData;
};

uint32_t Actor_ForEachAttackState_lambda_f8e9fa3a(uint8_t* a0, uint64_t a1)
{
    uint64_t l28[2];
    uint8_t h8;
    uint64_t h10;
    uint64_t t0;
    uint32_t result;
    t0 = *(uint64_t*)(a0 + 0x300);
    *(uint64_t*)((uint8_t*)l28) = (uint64_t)(uint8_t*)&h8;
    *(uint64_t*)((uint8_t*)l28 + 0x8) = a1;
    h10 = (uint64_t)((uint8_t*)l28);
    h8 = (uint8_t)0x0;
    result = (uint32_t)AIProcess_ForEachEquippedItem_lambda_be16747a(t0, (uint8_t)0x2b, (uint8_t*)&h10);
    if (result == 1 && h8 == 0 && (*(uint32_t*)(a0 + 0x130) & 0xe000000) != 0) {
        BGSObjectInstance inst(0, 0);
        result = 0;
    }
    return result;
}
}   // namespace ns_Actor_ForEachAttackState_lambda_f8e9fa3a

// @f4 0x140e0b220
namespace ns_TESEnchantableForm_ForEachEnchantingOnForm_lambda_bfc5a609 {
class TESEnchantableForm {public:
    virtual ~TESEnchantableForm();
    void* field_08;
};

struct Node {
    virtual void* slot_00();
    virtual void* slot_01();
    virtual void* slot_02();
    virtual void* slot_03();
    virtual void* slot_04();
    virtual void* slot_05();
    virtual void* slot_06();
    virtual void* GetTarget();
};

struct Owner {};
struct Output {};

Node* ExtraDataList_GetInstanceData(Owner* owner);
void* ExtraDataList_GetEnchantment(Owner* owner);
void BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_bfc5a609(void* target, Output* output);
void Actor_Combat_lambda_bfc5a609_operator_call(Output* output, void* value);

// Casts the form, passes a target and a value to the output.
void TESEnchantableForm_ForEachEnchantingOnForm_lambda_bfc5a609(TESForm* form, Owner* owner, Node* node, Output* output)
{
    TESEnchantableForm* enchantable = dynamic_cast<TESEnchantableForm*>(form);
    if (enchantable) {
        if (!node && owner) {
            node = ExtraDataList_GetInstanceData(owner);
        }
        if (node) {
            void* target = node->GetTarget();
            if (target) {
                BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_bfc5a609(target, output);
            }
        }
        void* value = enchantable->field_08;
        if (!value && owner) {
            value = ExtraDataList_GetEnchantment(owner);
        }
        Actor_Combat_lambda_bfc5a609_operator_call(output, value);
    }
}
}   // namespace ns_TESEnchantableForm_ForEachEnchantingOnForm_lambda_bfc5a609

// @f4 0x140e0b2d0
namespace ns_AIProcess_ForEachEquippedItem_lambda_26e7295b {
struct FlagValue;
struct PointerPair {
    FlagValue* first;
    void* second;
};

struct FlagValue {
    uint8_t value;
    FlagValue(bool flag) : value(flag ? 1 : 0) {}
};

BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* object);
void* AIProcess_GetEquippedItemArray(void* object);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_b467c6d8(void* object, PointerPair* pair);

uint32_t AIProcess_ForEachEquippedItem_lambda_26e7295b(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(object);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    uint32_t result;
    void* target = AIProcess_GetEquippedItemArray(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_b467c6d8(target, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_26e7295b

// @f4 0x140e0b380
namespace ns_AIProcess_ForEachEquippedItem_lambda_39c3db01 {
struct FlagValue;
struct PointerPair {
    FlagValue* first;
    void* second;
};

struct FlagValue {
    uint8_t value;
    FlagValue(bool flag) : value(flag ? 1 : 0) {}
};

BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* object);
void* AIProcess_GetEquippedItemArray(void* object);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_7fbd6c2a(void* object, PointerPair* pair);

uint32_t AIProcess_ForEachEquippedItem_lambda_39c3db01(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(object);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    uint32_t result;
    void* target = AIProcess_GetEquippedItemArray(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_7fbd6c2a(target, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_39c3db01

// @f4 0x140e0b530
namespace ns_AIProcess_ForEachEquippedItem_lambda_4a932601 {
struct FlagValue;
struct PointerPair {
    FlagValue* first;
    void* second;
};

struct FlagValue {
    uint8_t value;
    FlagValue(bool flag) : value(flag ? 1 : 0) {}
};

BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* object);
void* AIProcess_GetEquippedItemArray(void* object);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_e04f3046(void* object, PointerPair* pair);

uint32_t AIProcess_ForEachEquippedItem_lambda_4a932601(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(object);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    uint32_t result;
    void* target = AIProcess_GetEquippedItemArray(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_e04f3046(target, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_4a932601

// @f4 0x140e0b5e0
namespace ns_AIProcess_ForEachEquippedItem_lambda_5b112882 {
struct FlagValue;
struct PointerPair {
    FlagValue* first;
    void* second;
};

struct FlagValue {
    uint8_t value;
    FlagValue(bool flag) : value(flag ? 1 : 0) {}
};

BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* object);
void* AIProcess_GetEquippedItemArray(void* object);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_a2b391e2(void* object, PointerPair* pair);

uint32_t AIProcess_ForEachEquippedItem_lambda_5b112882(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(object);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    uint32_t result;
    void* target = AIProcess_GetEquippedItemArray(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_a2b391e2(target, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_5b112882

// @f4 0x140e0b720
namespace ns_AIProcess_ForEachEquippedItem_lambda_6ce27c3e {
struct FlagValue;
struct PointerPair {
    FlagValue* first;
    void* second;
};

struct FlagValue {
    uint8_t value;
    FlagValue(bool flag) : value(flag ? 1 : 0) {}
};

BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* object);
void* AIProcess_GetEquippedItemArray(void* object);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_6eaaeefb(void* object, PointerPair* pair);

uint32_t AIProcess_ForEachEquippedItem_lambda_6ce27c3e(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(object);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    uint32_t result;
    void* target = AIProcess_GetEquippedItemArray(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_6eaaeefb(target, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_6ce27c3e

// @f4 0x140e0b7d0
namespace ns_AIProcess_ForEachEquippedItem_lambda_747b3f9c {
struct FlagValue;
struct PointerPair {
    FlagValue* first;
    void* second;
};

struct FlagValue {
    uint8_t value;
    FlagValue(bool flag) : value(flag ? 1 : 0) {}
};

BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* object);
void* AIProcess_GetEquippedItemArray(void* object);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_edd8ca52(void* object, PointerPair* pair);

uint32_t AIProcess_ForEachEquippedItem_lambda_747b3f9c(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(object);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    uint32_t result;
    void* target = AIProcess_GetEquippedItemArray(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_edd8ca52(target, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_747b3f9c

// @f4 0x140e0b880
namespace ns_AIProcess_ForEachEquippedItem_lambda_88af0a14 {
struct FlagValue;
struct PointerPair {
    FlagValue* first;
    void* second;
};

struct FlagValue {
    uint8_t value;
    FlagValue(bool flag) : value(flag ? 1 : 0) {}
};

BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* object);
void* AIProcess_GetEquippedItemArray(void* object);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_6d3f1e98(void* object, PointerPair* pair);

uint32_t AIProcess_ForEachEquippedItem_lambda_88af0a14(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(object);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    uint32_t result;
    void* target = AIProcess_GetEquippedItemArray(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_6d3f1e98(target, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_88af0a14

// @f4 0x140e0b930
namespace ns_AIProcess_ForEachEquippedItem_lambda_aacee7fb {
struct FlagValue;
struct PointerPair {
    FlagValue* first;
    void* second;
};

struct FlagValue {
    uint8_t value;
    FlagValue(bool flag) : value(flag ? 1 : 0) {}
};

BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* object);
void* AIProcess_GetEquippedItemArray(void* object);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_ebd7a76d(void* object, PointerPair* pair);

uint32_t AIProcess_ForEachEquippedItem_lambda_aacee7fb(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(object);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    uint32_t result;
    void* target = AIProcess_GetEquippedItemArray(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_ebd7a76d(target, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_aacee7fb

// @f4 0x140e0b9e0
namespace ns_AIProcess_ForEachEquippedItem_lambda_ac80c299 {
struct FlagValue;
struct PointerPair {
    FlagValue* first;
    void* second;
};

struct FlagValue {
    uint8_t value;
    FlagValue(bool flag) : value(flag ? 1 : 0) {}
};

BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* object);
void* AIProcess_GetEquippedItemArray(void* object);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_d1f1d820(void* object, PointerPair* pair);

uint32_t AIProcess_ForEachEquippedItem_lambda_ac80c299(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(object);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    uint32_t result;
    void* target = AIProcess_GetEquippedItemArray(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_d1f1d820(target, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_ac80c299

// @f4 0x140e0bb80
namespace ns_AIProcess_ForEachEquippedItem_lambda_de5c96e4 {
struct FlagValue;
struct PointerPair {
    FlagValue* first;
    void* second;
};

struct FlagValue {
    uint8_t value;
    FlagValue(bool flag) : value(flag ? 1 : 0) {}
};

BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* object);
void* AIProcess_GetEquippedItemArray(void* object);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_ec6ee90b(void* object, PointerPair* pair);

uint32_t AIProcess_ForEachEquippedItem_lambda_de5c96e4(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(object);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    uint32_t result;
    void* target = AIProcess_GetEquippedItemArray(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_ec6ee90b(target, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_de5c96e4

// @f4 0x140e0bcf0
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_02a0ea38 {
// Stand-in (Q5 flagged until include/ has the class).
class Rel {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* AIProcess_GetEquippedItemArrayLock(void*);
extern void BSSpinLock_Lock(void*, int);
extern void* AIProcess_GetEquippedItemArray(void*);
extern int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_ebd7a76d(void*, void**);

int AIProcess_ForEachEquippedWeapon_lambda_02a0ea38(Rel* self, void* p2)
{
    void* q = p2;
    char c = '+';
    Rel* obj = (Rel*)AIProcess_GetEquippedItemArrayLock(self);
    if (obj) {
        BSSpinLock_Lock(obj, 0);
    }
    int res;
    void* t = AIProcess_GetEquippedItemArray(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_ebd7a76d(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_02a0ea38

// @f4 0x140e0bd90
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_0927f3cf {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_be16747a(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_0927f3cf(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_be16747a(process, 0x2b, &slot);
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_0927f3cf

// @f4 0x140e0bdb0
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_18455ea0 {
// Stand-in (Q5 flagged until include/ has the class).
class Rel {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* AIProcess_GetEquippedItemArrayLock(void*);
extern void BSSpinLock_Lock(void*, int);
extern void* AIProcess_GetEquippedItemArray(void*);
extern int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_e04f3046(void*, void**);

int AIProcess_ForEachEquippedWeapon_lambda_18455ea0(Rel* self, void* p2)
{
    void* q = p2;
    char c = '+';
    Rel* obj = (Rel*)AIProcess_GetEquippedItemArrayLock(self);
    if (obj) {
        BSSpinLock_Lock(obj, 0);
    }
    int res;
    void* t = AIProcess_GetEquippedItemArray(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_e04f3046(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_18455ea0

// @f4 0x140e0be50
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_2ed18b72 {
// Stand-in (Q5 flagged until include/ has the class).
class Rel {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* AIProcess_GetEquippedItemArrayLock(void*);
extern void BSSpinLock_Lock(void*, int);
extern void* AIProcess_GetEquippedItemArray(void*);
extern int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_ec6ee90b(void*, void**);

int AIProcess_ForEachEquippedWeapon_lambda_2ed18b72(Rel* self, void* p2)
{
    void* q = p2;
    char c = '+';
    Rel* obj = (Rel*)AIProcess_GetEquippedItemArrayLock(self);
    if (obj) {
        BSSpinLock_Lock(obj, 0);
    }
    int res;
    void* t = AIProcess_GetEquippedItemArray(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_ec6ee90b(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_2ed18b72

// @f4 0x140e0bef0
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_442f7f95 {
// Stand-in (Q5 flagged until include/ has the class).
class Rel {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* AIProcess_GetEquippedItemArrayLock(void*);
extern void BSSpinLock_Lock(void*, int);
extern void* AIProcess_GetEquippedItemArray(void*);
extern int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_6eaaeefb(void*, void**);

int AIProcess_ForEachEquippedWeapon_lambda_442f7f95(Rel* self, void* p2)
{
    void* q = p2;
    char c = '+';
    Rel* obj = (Rel*)AIProcess_GetEquippedItemArrayLock(self);
    if (obj) {
        BSSpinLock_Lock(obj, 0);
    }
    int res;
    void* t = AIProcess_GetEquippedItemArray(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_6eaaeefb(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_442f7f95

// @f4 0x140e0bf90
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_55489624 {
// Stand-in (Q5 flagged until include/ has the class).
class Rel {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* AIProcess_GetEquippedItemArrayLock(void*);
extern void BSSpinLock_Lock(void*, int);
extern void* AIProcess_GetEquippedItemArray(void*);
extern int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_6d3f1e98(void*, void**);

int AIProcess_ForEachEquippedWeapon_lambda_55489624(Rel* self, void* p2)
{
    void* q = p2;
    char c = '+';
    Rel* obj = (Rel*)AIProcess_GetEquippedItemArrayLock(self);
    if (obj) {
        BSSpinLock_Lock(obj, 0);
    }
    int res;
    void* t = AIProcess_GetEquippedItemArray(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_6d3f1e98(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_55489624

// @f4 0x140e0c030
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_8b7375a5 {
// Stand-in (Q5 flagged until include/ has the class).
class Rel {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* AIProcess_GetEquippedItemArrayLock(void*);
extern void BSSpinLock_Lock(void*, int);
extern void* AIProcess_GetEquippedItemArray(void*);
extern int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_b467c6d8(void*, void**);

int AIProcess_ForEachEquippedWeapon_lambda_8b7375a5(Rel* self, void* p2)
{
    void* q = p2;
    char c = '+';
    Rel* obj = (Rel*)AIProcess_GetEquippedItemArrayLock(self);
    if (obj) {
        BSSpinLock_Lock(obj, 0);
    }
    int res;
    void* t = AIProcess_GetEquippedItemArray(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_b467c6d8(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_8b7375a5

// @f4 0x140e0c0d0
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_94ea1728 {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_42b7009f(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_94ea1728(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_42b7009f(process, 0x2b, &slot);
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_94ea1728

// @f4 0x140e0c0f0
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_9b50db13 {
// Stand-in (Q5 flagged until include/ has the class).
class Rel {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* AIProcess_GetEquippedItemArrayLock(void*);
extern void BSSpinLock_Lock(void*, int);
extern void* AIProcess_GetEquippedItemArray(void*);
extern int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_a2b391e2(void*, void**);

int AIProcess_ForEachEquippedWeapon_lambda_9b50db13(Rel* self, void* p2)
{
    void* q = p2;
    char c = '+';
    Rel* obj = (Rel*)AIProcess_GetEquippedItemArrayLock(self);
    if (obj) {
        BSSpinLock_Lock(obj, 0);
    }
    int res;
    void* t = AIProcess_GetEquippedItemArray(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_a2b391e2(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_9b50db13

// @f4 0x140e0c190
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_ec6e9f4f {
// Stand-in (Q5 flagged until include/ has the class).
class Rel {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* AIProcess_GetEquippedItemArrayLock(void*);
extern void BSSpinLock_Lock(void*, int);
extern void* AIProcess_GetEquippedItemArray(void*);
extern int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_d1f1d820(void*, void**);

int AIProcess_ForEachEquippedWeapon_lambda_ec6e9f4f(Rel* self, void* p2)
{
    void* q = p2;
    char c = '+';
    Rel* obj = (Rel*)AIProcess_GetEquippedItemArrayLock(self);
    if (obj) {
        BSSpinLock_Lock(obj, 0);
    }
    int res;
    void* t = AIProcess_GetEquippedItemArray(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_d1f1d820(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_ec6e9f4f

// @f4 0x140e0c230
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_eebc0212 {
// Stand-in (Q5 flagged until include/ has the class).
class Rel {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* AIProcess_GetEquippedItemArrayLock(void*);
extern void BSSpinLock_Lock(void*, int);
extern void* AIProcess_GetEquippedItemArray(void*);
extern int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_7fbd6c2a(void*, void**);

int AIProcess_ForEachEquippedWeapon_lambda_eebc0212(Rel* self, void* p2)
{
    void* q = p2;
    char c = '+';
    Rel* obj = (Rel*)AIProcess_GetEquippedItemArrayLock(self);
    if (obj) {
        BSSpinLock_Lock(obj, 0);
    }
    int res;
    void* t = AIProcess_GetEquippedItemArray(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_7fbd6c2a(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_eebc0212

// @f4 0x140e0c2d0
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_fae163dd {
// Stand-in (Q5 flagged until include/ has the class).
class Rel {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* AIProcess_GetEquippedItemArrayLock(void*);
extern void BSSpinLock_Lock(void*, int);
extern void* AIProcess_GetEquippedItemArray(void*);
extern int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_edd8ca52(void*, void**);

int AIProcess_ForEachEquippedWeapon_lambda_fae163dd(Rel* self, void* p2)
{
    void* q = p2;
    char c = '+';
    Rel* obj = (Rel*)AIProcess_GetEquippedItemArrayLock(self);
    if (obj) {
        BSSpinLock_Lock(obj, 0);
    }
    int res;
    void* t = AIProcess_GetEquippedItemArray(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_edd8ca52(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_fae163dd

// @f4 0x140e0c960
namespace ns_IsInArray_Bleedout_Event_ArrayEqualFunctor {
// The same machine code as IsInArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTEventSink<MovementMessageUpdateRequestImmediate>*>,BSTArrayHeapAllocator,BSTEventSink<MovementMessageUpdateRequestImmediate>*>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator>&,BSTEventSink<MovementMessageUpdateRequestImmediate>*&,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTEventSink<MovementMessageUpdateRequestImmediate>*>&) (0x14001d910); the declarations below are named after that copy's types.

struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTEventSink<MovementMessageUpdateRequestImmediate>*>: tells whether two items are the same.
struct BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor {
    bool operator()(const BSTEventSinkMovementMessageUpdateRequestImmediate* a, const BSTEventSinkMovementMessageUpdateRequestImmediate* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_Bleedout(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& array, BSTEventSinkMovementMessageUpdateRequestImmediate*& key, BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Bleedout_Event_ArrayEqualFunctor

// @f4 0x140e0c9c0
namespace ns_IsInArray_BSTEventSink_Bleedout_Event {
struct BSTEventSinkBleedout_Event;  // BSTEventSink<Bleedout::Event>

// BSTArray<BSTEventSink<Bleedout::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBleedout_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBleedout_EventPtrArray& array, BSTEventSinkBleedout_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBleedout_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_Bleedout_Event

// @f4 0x140e0ca20
namespace ns_IsInArray_ContractedDisease_Event_ArrayEqualFunctor {
struct BSTEventSinkContractedDisease_Event;  // BSTEventSink<ContractedDisease::Event>

// BSTArray<BSTEventSink<ContractedDisease::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkContractedDisease_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ContractedDisease::Event>*, BSTEventSink<ContractedDisease::Event>*>: tells whether two items are the same.
struct BSTEventSinkContractedDisease_EventEqualFunctor {
    bool operator()(const BSTEventSinkContractedDisease_Event* a, const BSTEventSinkContractedDisease_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkContractedDisease_EventPtrArray& array, BSTEventSinkContractedDisease_Event*& key, BSTEventSinkContractedDisease_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkContractedDisease_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_ContractedDisease_Event_ArrayEqualFunctor

// @f4 0x140e0ca80
namespace ns_IsInArray_BSTEventSink_ContractedDisease_Event {
struct BSTEventSinkContractedDisease_Event;  // BSTEventSink<ContractedDisease::Event>

// BSTArray<BSTEventSink<ContractedDisease::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkContractedDisease_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkContractedDisease_EventPtrArray& array, BSTEventSinkContractedDisease_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkContractedDisease_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_ContractedDisease_Event

// @f4 0x140e0cae0
namespace ns_BGSObjectInstanceT_TESObjectLIGH_ctor_Actor_Combat {
void BGSObjectInstance_ctor(void* apThis);

void* BGSObjectInstanceT_TESObjectLIGH_ctor_Actor_Combat(void* apThis)
{
	BGSObjectInstance_ctor(apThis);
	return apThis;
}
}   // namespace ns_BGSObjectInstanceT_TESObjectLIGH_ctor_Actor_Combat

// @f4 0x140e0cb00
namespace ns_BGSObjectInstanceT_TESObjectLIGH_ctor_BGSObjectInstance {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

void BGSObjectInstance_ctor_TESForm(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned __int64 BGSObjectInstanceT_TESObjectLIGH_ctor_BGSObjectInstance(unsigned __int64 auiArg0, Arg1* apArg1)
{
	BGSObjectInstance_ctor_TESForm(auiArg0, apArg1->u0, apArg1->u8);
	return auiArg0;
}
}   // namespace ns_BGSObjectInstanceT_TESObjectLIGH_ctor_BGSObjectInstance

// @f4 0x140e0cb20
namespace ns_BGSObjectInstanceT_TESObjectLIGH_ctor_TBO_InstanceData {
void BGSObjectInstance_ctor_TESForm(void* apThis);

void* BGSObjectInstanceT_TESObjectLIGH_ctor_TBO_InstanceData(void* apThis)
{
	BGSObjectInstance_ctor_TESForm(apThis);
	return apThis;
}
}   // namespace ns_BGSObjectInstanceT_TESObjectLIGH_ctor_TBO_InstanceData

// @f4 0x140e0cb40
namespace ns_BSTArray_BSTEventSink_Bleedout_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_Bleedout_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_Bleedout_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140e0cb60
namespace ns_BSTArray_BSTEventSink_ContractedDisease_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_ContractedDisease_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_ContractedDisease_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140e0cbc0
namespace ns_BSTEventSource_Bleedout_Event_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140E0CBC0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140E0CBC0();
};

// Starts unlocked with empty lists.
LockedLists140E0CBC0::LockedLists140E0CBC0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_Bleedout_Event_ctor

// @f4 0x140e0cc30
namespace ns_BSTEventSource_ContractedDisease_Event_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140E0CC30 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140E0CC30();
};

// Starts unlocked with empty lists.
LockedLists140E0CC30::LockedLists140E0CC30() : flag(false)
{
}
}   // namespace ns_BSTEventSource_ContractedDisease_Event_ctor

// @f4 0x140e0ccc0
namespace ns_AutoCacheCombatActorHandles_ctor {
struct Holder {
    void* value;
};

void CombatController_CacheActorHandles(void* value);

Holder* AutoCacheCombatActorHandles_ctor(Holder* object, void* value)
{
    object->value = value;
    CombatController_CacheActorHandles(value);
    return object;
}
}   // namespace ns_AutoCacheCombatActorHandles_ctor

// @f4 0x140e0cd20
namespace ns_SweepAttackFunctor_ctor {
struct Object;
struct Localm18;
class Type2_8;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
	float f1c;
};

struct Localm18
{
	char pad00[0x8];
	Type2_8* p8;
};

class Type2_8
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

void Actor_GetCurrentItem_TESObjectWEAP_43(unsigned __int64, void*, unsigned int);
float Actor_GetAttackReach(unsigned __int64, void*);

Object* SweepAttackFunctor_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned int auiArg4)
{
	Localm18 kLocalm18;
	apThis->u8 = auiArg2;
	apThis->u0 = auiArg1;
	apThis->u10 = auiArg3;
	apThis->u18 = (unsigned int)auiArg4;
	Actor_GetCurrentItem_TESObjectWEAP_43(auiArg1, &kLocalm18, (unsigned int)auiArg4);
	float r1 = Actor_GetAttackReach(apThis->u0, &kLocalm18);
	Type2_8* v0 = kLocalm18.p8;
	apThis->f1c = r1;
	if (v0)
	{
	if (!_InterlockedDecrement(&v0->u8))
	{
	v0->V0(1);
	}
	}
	return apThis;
}
}   // namespace ns_SweepAttackFunctor_ctor

// @f4 0x140e0cea0
namespace ns_BSTArray_BSTEventSink_Bleedout_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkBleedout_Event;  // BSTEventSink<Bleedout::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<Bleedout::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBleedout_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_Bleedout_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBleedout_EventPtrArray::BSTArray_BSTEventSink_Bleedout_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_Bleedout_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140e0cee0
namespace ns_BSTArray_BSTEventSink_ContractedDisease_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkContractedDisease_Event;  // BSTEventSink<ContractedDisease::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ContractedDisease::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkContractedDisease_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_ContractedDisease_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkContractedDisease_EventPtrArray::BSTArray_BSTEventSink_ContractedDisease_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_ContractedDisease_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140e0cf60
namespace ns_BSTEventSource_Bleedout_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_Bleedout_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_Bleedout_Event_dtor

// @f4 0x140e0d000
namespace ns_BSTEventSource_ContractedDisease_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_ContractedDisease_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_ContractedDisease_Event_dtor

// @f4 0x140e0d0c0
namespace ns_hknpBSIgnorePoseBoundForActorsInFurnitureCollector_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpBSIgnorePoseBoundForActorsInFurnitureCollector_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0xa0);
    }
}
}   // namespace ns_hknpBSIgnorePoseBoundForActorsInFurnitureCollector_operator_delete

// @f4 0x140e0d100
namespace ns_BGSObjectInstanceT_TESObjectARMO_operator_assign {
void BGSObjectInstance_operator_assign(void* apThis);

void* BGSObjectInstanceT_TESObjectARMO_operator_assign(void* apThis)
{
	BGSObjectInstance_operator_assign(apThis);
	return apThis;
}
}   // namespace ns_BGSObjectInstanceT_TESObjectARMO_operator_assign

// @f4 0x140e0d120
namespace ns_BSPointerHandleSmartPointer_operator_assign_Actor_NiPointer {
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

RefPtr& BSPointerHandleSmartPointer_operator_assign_Actor_NiPointer(RefPtr* self, RefPtr* source)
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
}   // namespace ns_BSPointerHandleSmartPointer_operator_assign_Actor_NiPointer

// @f4 0x140e0d210
namespace ns_GetCurrentWeaponHealthPctFunctor_operator_call_Actor_Combat {
extern "C" void BGSInventoryItem_ForEachStack_GetCurrentWeaponHealthPctFunctor(void* self, void* out);

struct Node {
    uint8_t unk00[0x1a];
    uint8_t type;
};

struct Arg {
    Node* node;
};

struct Obj {
    uint8_t unk00[0x14];
    uint32_t value;
};

extern "C" uint32_t GetCurrentWeaponHealthPctFunctor_operator_call(Obj* self, Arg* arg)
{
    Node* node = arg->node;
    if (node != nullptr && node->type == 0x2b) {
        BGSInventoryItem_ForEachStack_GetCurrentWeaponHealthPctFunctor(arg, self);
        return self->value;
    }
    return self->value;
}
}   // namespace ns_GetCurrentWeaponHealthPctFunctor_operator_call_Actor_Combat

// @f4 0x140e0d360
namespace ns_SweepAttackFunctor_operator_call {
extern "C" void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(void* self, void** out);
extern "C" float CombatUtilities_GetAttackerTargetExtents_Actor(void* a, void* b);
extern "C" float CombatUtilities_CalculateMeleeDistanceSquared(void* a, void* b);
extern "C" bool CombatUtilities_IsTargetWithinStrikeAngle(void* a, void* b, void* c, float d, void* e, uint8_t f);
extern "C" void Actor_CombatHit(void* a, void* b, uint32_t c, uint32_t d);
extern "C" float fMeleeSweepViewAngleMult_uValue_str;

struct Cls {
    void* unk00;
    void* unk08;
    void* unk10;
    uint32_t unk18;
    float unk1c;
};

struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" char SweepAttackFunctor_operator_call(Cls* self, void* arg)
{
    void* result = nullptr;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(arg, &result);
    void* rsi = self->unk00;
    void* rbx = result;
    if (rsi != nullptr) {
        if (rbx != nullptr) {
            if (rbx != self->unk08) {
                float d = CombatUtilities_GetAttackerTargetExtents_Actor(rsi, rbx);
                float dist = CombatUtilities_CalculateMeleeDistanceSquared(rsi, rbx);
                float limit = d + self->unk1c;
                limit = limit * limit;
                if (!(dist > limit)) {
                    void* r8 = self->unk10;
                    void* rcx = self->unk00;
                    bool ok = CombatUtilities_IsTargetWithinStrikeAngle(rcx, rbx, r8, fMeleeSweepViewAngleMult_uValue_str, nullptr, 1);
                    if (ok) {
                        Actor_CombatHit(self->unk00, rbx, self->unk18, 0);
                    }
                }
            }
        }
    }
    if (rbx != nullptr) {
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(rbx) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return 1;
}
}   // namespace ns_SweepAttackFunctor_operator_call

// @f4 0x140e0d450
namespace ns_hknpBSIgnorePoseBoundForActorsInFurnitureCollector_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkBaseObject_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpBSIgnorePoseBoundForActorsInFurnitureCollector_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkBaseObject_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0xa0));
  }
  return argument1;
}
}   // namespace ns_hknpBSIgnorePoseBoundForActorsInFurnitureCollector_scalar_deleting_dtor

// @f4 0x140e0d490
namespace ns_BSTArray_BSTEventSink_Bleedout_Event_BSTArrayHeapAllocator_Add {
// bstarray-template.h: BSTArray<T, Allocator>, the engine's dynamic array template, written over the shared base
// types of kit include/BSTArray.h (standards Q5: BSTArrayBase, BSTArrayHeapAllocator and BSTArrayAllocatorFunctor
// come from there and are never redefined here).
//
// Layout (PC_PDB_2019 class records: 24 bytes for the heap form, 32 for the scrap form, header bscore/bstarray.h):
//   class BSTArray<T, A> : public A, public BSTArrayBase    A at +0, BSTArrayBase (size) after it
//   BSTArrayHeapAllocator  { void* data; uint32_t capacity; }                     BSTArrayBase at +0x10
//   BSScrapArrayAllocator  { ScrapHeap* heap; void* data; uint32_t capacity; }    BSTArrayBase at +0x18
//
// Member and parameter names are the game's (PC_PDB_2019): Add(aValue) in a const& and an && form, AddUninitialized()
// and DestructItems(aiStartIndex, aiCount) (both private), Clear(abFreeMemory), the copy constructor (out of line).
// Every member is inline, so a function that uses them gets the code the game's compiler inlined. An out-of-line copy
// of a member is matched by explicit instantiation under its real name, e.g.
//   class bhkPhysicsSystem;
//   // src: PC_PDB_2019 0x141d93e40
//   template uint32_t BSTArray<bhkPhysicsSystem*, BSScrapArrayAllocator>::Add(bhkPhysicsSystem* const&);
// (forward declarations are enough for pointer elements), or by a FUN_ wrapper that calls the member.
//
// The base constructors and destructors are out of line in the game, but kit BSTArray.h does not declare them yet, so
// they are called by placeholder (as the kit header says). That is exact for functions WITHOUT an exception frame.
// Functions WITH a frame, and the append sites of rule R1450, need the kit change in the notes at the end.
//
// Needs, before this text: #include "f4_common.h", #include <new>, #include "BSTArray.h".

// ---------------------------------------------------------------------------------------------------------------
// Out-of-line base constructors and destructors (bound in the shared symbol map under their real names).
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator::BSTArrayHeapAllocator()
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator::~BSTArrayHeapAllocator() (protected)
void BSTArrayBase_ctor(BSTArrayBase* base);                 // BSTArrayBase::BSTArrayBase()
void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase::~BSTArrayBase() (protected)

// ---------------------------------------------------------------------------------------------------------------
// The thread scrap-heap allocator. Its constructor is inline in the game (three zero stores); Deallocate is out of
// line (0x141b114b0, bound by name). No destructor runs for it.  src: RTTI (class key), PC_PDB_2019 (Deallocate)
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
    void Deallocate();

    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

// Allocator-specific halves of the BSTArray constructor and destructor (overloads, so no traits types are needed).
inline void BSTArrayConstructAllocator(BSTArrayHeapAllocator* allocator) { BSTArrayHeapAllocator_ctor(allocator); }
inline void BSTArrayConstructAllocator(BSScrapArrayAllocator*) {}
inline void BSTArrayDestroyAllocator(BSTArrayHeapAllocator* allocator) { BSTArrayHeapAllocator_dtor(allocator); }
inline void BSTArrayDestroyAllocator(BSScrapArrayAllocator*) {}

// ---------------------------------------------------------------------------------------------------------------
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // In a constructor body the compiler null-tests `this` before converting it to a base pointer (measured: 53 bytes
    // instead of 32). The base subobject starts at its only member, so its address is taken there instead. This goes
    // away with the kit change (base constructors declared): then the body is empty.
    BSTArray()
    {
        BSTArrayConstructAllocator(this);
        BSTArrayBase_ctor(reinterpret_cast<BSTArrayBase*>(&size));
    }

    ~BSTArray()
    {
        Clear(true);
        BSTArrayBase_dtor(this);
        BSTArrayDestroyAllocator(this);
    }

    // Out of line in the game (one per element type, bound by its real name where the symbol map has it, e.g.
    // BSTArray<NVFlex::DebrisTemplate*>::BSTArray(const BSTArray&) at 0x140260820).
    BSTArray(const BSTArray& aRhs);

    T& operator[](uint32_t aIndex) const { return static_cast<T*>(this->data)[aIndex]; }

    // push_back: grow by one through the allocator's functor, then copy-construct in place unless the grow failed.
    uint32_t Add(const T& aValue)
    {
        uint32_t index = AddUninitialized();
        if (index != 0xFFFFFFFF) {
            new (&static_cast<T*>(this->data)[index]) T(aValue);
        }
        return index;
    }

    // The rvalue overload. It has no -1 test in the game (0x141ce8f70, 0x1402617d0, 0x141d7a2e0); with no move
    // constructor in T it copy-constructs.
    uint32_t Add(T&& aValue)
    {
        uint32_t index = AddUninitialized();
        new (&static_cast<T*>(this->data)[index]) T(aValue);
        return index;
    }

    // Destroys the items, frees the block only when asked; the size drops to 0 either way (if there is a block).
    void Clear(bool abFreeMemory)
    {
        if (this->data) {
            DestructItems(0, size);
            if (abFreeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }

    // BSTArrayBase::MoveItems over this array's block and element size.
    void MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
    {
        BSTArrayBase::MoveItems(this->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(T));
    }

private:
    // The capacity is read before the functor is built: the other order moves `this` to rax (measured, 0x14005f340).
    // (The EH-framed copies, e.g. 0x141d2f7c0, have the other order; they need the kit change anyway.)
    uint32_t AddUninitialized()
    {
        uint32_t capacity = this->capacity;
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return BSTArrayBase::AddUninitialized(functor, capacity, sizeof(T));
    }

    // Exactly this loop: a count-down, an end pointer or a do/while each give a different size (measured, 0x14005f400).
    void DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
    {
        T* item = static_cast<T*>(this->data) + aiStartIndex;
        for (uint32_t i = 0; i < aiCount; ++i) {
            item[i].~T();
        }
    }
};

// ---------------------------------------------------------------------------------------------------------------
// Notes
// - Kit change that unlocks the rest (measured with a local copy of the kit header carrying it): declare in
//   kit BSTArray.h
//     BSTArrayHeapAllocator();            protected: ~BSTArrayHeapAllocator();     (0x141b10fd0, 0x141b11250)
//     BSTArrayBase();                     protected: ~BSTArrayBase();              (0x141b10d00, 0x141b10fc0)
//     IAllocatorFunctor: virtual ~IAllocatorFunctor() {}    (the vtables' fourth entry, the scalar deleting dtor)
//   and drop the placeholders here (empty constructor body, destructor body Clear(true) only). Measured: the EH-framed
//   constructor 0x141d23650, destructor 0x141d236d0, scrap destructor 0x142935d80 and Add 0x141d344e0 match; the
//   R1450 append site 0x1402617d0 matches (the functor's base destructor gives the IAllocatorFunctor vtable store);
//   and the non-EH copies 0x140e0d490, 0x141722190, 0x141d93e40, 0x140010660, 0x1406fd5f0 still match (checked
//   without /EHsc, as the verifier does). That covers rule R1450 (1,074 open functions) and the EH-framed users (112).
// - NiPointer<T> elements: the copy constructor that matches the game stores the pointer, re-reads the source,
//   counts, and stores again (0x141da2df0).
// - Near miss: Clear of NiPointer elements (0x14005f380, 0x141da3020): only the register-save slots differ (the game
//   leaves `this`'s home slot unused); not solved by six spellings of Clear and four of DestructItems.

namespace Bleedout { struct Event; }
template <class Event> class BSTEventSink;

// src: PC_PDB_2019 0x140e0d490
template uint32_t BSTArray<BSTEventSink<Bleedout::Event>*, BSTArrayHeapAllocator>::Add(BSTEventSink<Bleedout::Event>* const&);
}   // namespace ns_BSTArray_BSTEventSink_Bleedout_Event_BSTArrayHeapAllocator_Add

// @f4 0x140e0d4f0
namespace ns_BSTArray_BSTEventSink_ContractedDisease_Event_BSTArrayHeapAllocator_Add {
// bstarray-template.h: BSTArray<T, Allocator>, the engine's dynamic array template, written over the shared base
// types of kit include/BSTArray.h (standards Q5: BSTArrayBase, BSTArrayHeapAllocator and BSTArrayAllocatorFunctor
// come from there and are never redefined here).
//
// Layout (PC_PDB_2019 class records: 24 bytes for the heap form, 32 for the scrap form, header bscore/bstarray.h):
//   class BSTArray<T, A> : public A, public BSTArrayBase    A at +0, BSTArrayBase (size) after it
//   BSTArrayHeapAllocator  { void* data; uint32_t capacity; }                     BSTArrayBase at +0x10
//   BSScrapArrayAllocator  { ScrapHeap* heap; void* data; uint32_t capacity; }    BSTArrayBase at +0x18
//
// Member and parameter names are the game's (PC_PDB_2019): Add(aValue) in a const& and an && form, AddUninitialized()
// and DestructItems(aiStartIndex, aiCount) (both private), Clear(abFreeMemory), the copy constructor (out of line).
// Every member is inline, so a function that uses them gets the code the game's compiler inlined. An out-of-line copy
// of a member is matched by explicit instantiation under its real name, e.g.
//   class bhkPhysicsSystem;
//   // src: PC_PDB_2019 0x141d93e40
//   template uint32_t BSTArray<bhkPhysicsSystem*, BSScrapArrayAllocator>::Add(bhkPhysicsSystem* const&);
// (forward declarations are enough for pointer elements), or by a FUN_ wrapper that calls the member.
//
// The base constructors and destructors are out of line in the game, but kit BSTArray.h does not declare them yet, so
// they are called by placeholder (as the kit header says). That is exact for functions WITHOUT an exception frame.
// Functions WITH a frame, and the append sites of rule R1450, need the kit change in the notes at the end.
//
// Needs, before this text: #include "f4_common.h", #include <new>, #include "BSTArray.h".

// ---------------------------------------------------------------------------------------------------------------
// Out-of-line base constructors and destructors (bound in the shared symbol map under their real names).
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator::BSTArrayHeapAllocator()
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator::~BSTArrayHeapAllocator() (protected)
void BSTArrayBase_ctor(BSTArrayBase* base);                 // BSTArrayBase::BSTArrayBase()
void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase::~BSTArrayBase() (protected)

// ---------------------------------------------------------------------------------------------------------------
// The thread scrap-heap allocator. Its constructor is inline in the game (three zero stores); Deallocate is out of
// line (0x141b114b0, bound by name). No destructor runs for it.  src: RTTI (class key), PC_PDB_2019 (Deallocate)
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
    void Deallocate();

    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

// Allocator-specific halves of the BSTArray constructor and destructor (overloads, so no traits types are needed).
inline void BSTArrayConstructAllocator(BSTArrayHeapAllocator* allocator) { BSTArrayHeapAllocator_ctor(allocator); }
inline void BSTArrayConstructAllocator(BSScrapArrayAllocator*) {}
inline void BSTArrayDestroyAllocator(BSTArrayHeapAllocator* allocator) { BSTArrayHeapAllocator_dtor(allocator); }
inline void BSTArrayDestroyAllocator(BSScrapArrayAllocator*) {}

// ---------------------------------------------------------------------------------------------------------------
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // In a constructor body the compiler null-tests `this` before converting it to a base pointer (measured: 53 bytes
    // instead of 32). The base subobject starts at its only member, so its address is taken there instead. This goes
    // away with the kit change (base constructors declared): then the body is empty.
    BSTArray()
    {
        BSTArrayConstructAllocator(this);
        BSTArrayBase_ctor(reinterpret_cast<BSTArrayBase*>(&size));
    }

    ~BSTArray()
    {
        Clear(true);
        BSTArrayBase_dtor(this);
        BSTArrayDestroyAllocator(this);
    }

    // Out of line in the game (one per element type, bound by its real name where the symbol map has it, e.g.
    // BSTArray<NVFlex::DebrisTemplate*>::BSTArray(const BSTArray&) at 0x140260820).
    BSTArray(const BSTArray& aRhs);

    T& operator[](uint32_t aIndex) const { return static_cast<T*>(this->data)[aIndex]; }

    // push_back: grow by one through the allocator's functor, then copy-construct in place unless the grow failed.
    uint32_t Add(const T& aValue)
    {
        uint32_t index = AddUninitialized();
        if (index != 0xFFFFFFFF) {
            new (&static_cast<T*>(this->data)[index]) T(aValue);
        }
        return index;
    }

    // The rvalue overload. It has no -1 test in the game (0x141ce8f70, 0x1402617d0, 0x141d7a2e0); with no move
    // constructor in T it copy-constructs.
    uint32_t Add(T&& aValue)
    {
        uint32_t index = AddUninitialized();
        new (&static_cast<T*>(this->data)[index]) T(aValue);
        return index;
    }

    // Destroys the items, frees the block only when asked; the size drops to 0 either way (if there is a block).
    void Clear(bool abFreeMemory)
    {
        if (this->data) {
            DestructItems(0, size);
            if (abFreeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }

    // BSTArrayBase::MoveItems over this array's block and element size.
    void MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
    {
        BSTArrayBase::MoveItems(this->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(T));
    }

private:
    // The capacity is read before the functor is built: the other order moves `this` to rax (measured, 0x14005f340).
    // (The EH-framed copies, e.g. 0x141d2f7c0, have the other order; they need the kit change anyway.)
    uint32_t AddUninitialized()
    {
        uint32_t capacity = this->capacity;
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return BSTArrayBase::AddUninitialized(functor, capacity, sizeof(T));
    }

    // Exactly this loop: a count-down, an end pointer or a do/while each give a different size (measured, 0x14005f400).
    void DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
    {
        T* item = static_cast<T*>(this->data) + aiStartIndex;
        for (uint32_t i = 0; i < aiCount; ++i) {
            item[i].~T();
        }
    }
};

// ---------------------------------------------------------------------------------------------------------------
// Notes
// - Kit change that unlocks the rest (measured with a local copy of the kit header carrying it): declare in
//   kit BSTArray.h
//     BSTArrayHeapAllocator();            protected: ~BSTArrayHeapAllocator();     (0x141b10fd0, 0x141b11250)
//     BSTArrayBase();                     protected: ~BSTArrayBase();              (0x141b10d00, 0x141b10fc0)
//     IAllocatorFunctor: virtual ~IAllocatorFunctor() {}    (the vtables' fourth entry, the scalar deleting dtor)
//   and drop the placeholders here (empty constructor body, destructor body Clear(true) only). Measured: the EH-framed
//   constructor 0x141d23650, destructor 0x141d236d0, scrap destructor 0x142935d80 and Add 0x141d344e0 match; the
//   R1450 append site 0x1402617d0 matches (the functor's base destructor gives the IAllocatorFunctor vtable store);
//   and the non-EH copies 0x140e0d490, 0x141722190, 0x141d93e40, 0x140010660, 0x1406fd5f0 still match (checked
//   without /EHsc, as the verifier does). That covers rule R1450 (1,074 open functions) and the EH-framed users (112).
// - NiPointer<T> elements: the copy constructor that matches the game stores the pointer, re-reads the source,
//   counts, and stores again (0x141da2df0).
// - Near miss: Clear of NiPointer elements (0x14005f380, 0x141da3020): only the register-save slots differ (the game
//   leaves `this`'s home slot unused); not solved by six spellings of Clear and four of DestructItems.

namespace ContractedDisease { struct Event; }
template <class Event> class BSTEventSink;

// src: PC_PDB_2019 0x140e0d4f0
template uint32_t BSTArray<BSTEventSink<ContractedDisease::Event>*, BSTArrayHeapAllocator>::Add(BSTEventSink<ContractedDisease::Event>* const&);
}   // namespace ns_BSTArray_BSTEventSink_ContractedDisease_Event_BSTArrayHeapAllocator_Add

// @f4 0x140e0d550
namespace ns_BSTArray_AddUninitialized_Bleedout {
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_AddUninitialized_Bleedout(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace ns_BSTArray_AddUninitialized_Bleedout

// @f4 0x140e0d590
namespace ns_BSTArray_AddUninitialized_ContractedDisease {
namespace ContractedDisease { struct Event; }

template <class Event>
class BSTEventSink;

template <class T, class Allocator>
class BSTArray
{
public:
    uint32_t AddUninitialized();

    Allocator allocator;        // 0x00
    BSTArrayBase base;          // 0x10
};

// src: PC_PDB_2019 0x140e0d590
template <>
uint32_t BSTArray<BSTEventSink<ContractedDisease::Event>*, BSTArrayHeapAllocator>::AddUninitialized()
{
    uint32_t capacity = allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    return base.AddUninitialized(functor, capacity, sizeof(BSTEventSink<ContractedDisease::Event>*));
}
}   // namespace ns_BSTArray_AddUninitialized_ContractedDisease

// @f4 0x140e0d5d0
namespace ns_CombatUtilities_CheckMeleeRange {
class Actor;

// A private stand-in, cut to what this function uses.
// src: PC_PDB_2019 0x140e0d5d0 (class names)
// src: PDB 1.10.155 (CheckDistanceProxy's members, its constructor and parameter names)
class CombatUtilities
{
public:
    class CheckDistanceProxy
    {
    public:
        CheckDistanceProxy(float distanceSquared, float offsetDistance)
            : fDistanceSquared(distanceSquared), fOffsetDistance(offsetDistance)
        {
        }

        float fDistanceSquared;
        float fOffsetDistance;
    };

    // src: PC_PDB_2019 0x1410b6b70
    static float CalculateMeleeDistanceSquared(const Actor*, const Actor*);
    // src: PC_PDB_2019 0x1410aea20
    static float GetAttackerTargetExtents(const Actor*, const Actor*);
    // src: PC_PDB_2019 0x140e0d5d0
    static CheckDistanceProxy CheckMeleeRange(const Actor* attacker, const Actor* target);
};

// src: PC_PDB_2019 0x140e0d5d0 (function name)
// src: PDB 1.10.155 (parameter names)
CombatUtilities::CheckDistanceProxy CombatUtilities::CheckMeleeRange(const Actor* attacker, const Actor* target)
{
    return CheckDistanceProxy(CalculateMeleeDistanceSquared(attacker, target),
                              GetAttackerTargetExtents(attacker, target));
}
}   // namespace ns_CombatUtilities_CheckMeleeRange

// @f4 0x140e0d630
namespace ns_BSTArray_BSTEventSink_Bleedout_Event_BSTArrayHeapAllocator_Clear {
// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Empties the array; the element pointers need no destructor, so only the
// block is released, and only when freeMemory is set.
void BSTArray_BSTEventSink_Bleedout_Event_BSTArrayHeapAllocator_Clear(BGSKeywordPtrArray* array, bool freeMemory)
{
    if (array->data) {
        if (freeMemory) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_Bleedout_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140e0d660
namespace ns_BSTArray_Clear_ContractedDisease {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

void BSTArrayHeapAllocator_Deallocate(Object*, unsigned char);

void BSTArray_Clear_ContractedDisease(Object* apArg1, unsigned char apArg2)
{
    if (apArg1->m0 != 0)
    {
        if (apArg2 != 0)
        {
            BSTArrayHeapAllocator_Deallocate(apArg1, apArg2);
        }
        apArg1->m10 = 0;
    }
}
}   // namespace ns_BSTArray_Clear_ContractedDisease

// @f4 0x140e0d6a0
namespace ns_BSTArray_BSTEventSink_Bleedout_Event_BSTArrayHeapAllocator_DestructItems {
struct EventSinkArray
{
    void BSTArray_BSTEventSink_Bleedout_Event_BSTArrayHeapAllocator_DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

void EventSinkArray::BSTArray_BSTEventSink_Bleedout_Event_BSTArrayHeapAllocator_DestructItems(unsigned int, unsigned int)
{
}
}   // namespace ns_BSTArray_BSTEventSink_Bleedout_Event_BSTArrayHeapAllocator_DestructItems

// @f4 0x140e0d6b0
namespace ns_BSTArray_DestructItems_ContractedDisease {
// The event a contracted disease reports.  src: PC_PDB_2019 (ContractedDisease::Event)
class ContractedDisease {
public:
    struct Event {
        uint8_t m_data[16];
    };
};

// src: PC_PDB_2019 (BSTEventSink<T>)
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

// src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>)
template <class T, class Alloc>
class BSTArray : public Alloc, public BSTArrayBase {
private:
    // The elements are plain pointers: destructing them does nothing.
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <class T, class Alloc>
void BSTArray<T, Alloc>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
}

template void BSTArray<BSTEventSink<ContractedDisease::Event>*, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
}   // namespace ns_BSTArray_DestructItems_ContractedDisease

// @f4 0x140e0d6c0
namespace ns_BSFlattenedBoneTree_GetBoneWorldTranslate {
struct Object
{
    uint8_t unk00[0x70];
    uint8_t unk70[0x18];
    void* ptr88;
    uint8_t unk90[0x10];
};

struct Container
{
    uint8_t unk00[0x148];
    Object* entries;
};

void* BSFlattenedBoneTree_GetBoneWorldTranslate(Container* container, int index)
{
    int64_t offset = (int64_t)index * 5 * 32;
    Object* entry = (Object*)((uint8_t*)container->entries + offset);
    void* ptr = entry->ptr88;
    if (ptr != 0)
        return (uint8_t*)ptr + 0xa0;
    return (uint8_t*)entry + 0x70;
}
}   // namespace ns_BSFlattenedBoneTree_GetBoneWorldTranslate

// @f4 0x140e0d6f0
namespace ns_TESObjectWEAP_GetCriticalEffect {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x78];
    void* m78; // +0x78
};

struct Object2
{
    uint8_t pad0[0x210];
    void* m210; // +0x210
};


void* TESObjectWEAP_GetCriticalEffect(Object2* apArg1, Object* apArg2)
{
    if (apArg2 != 0)
    {
        return apArg2->m78;
    }
    return apArg1->m210;
}
}   // namespace ns_TESObjectWEAP_GetCriticalEffect

// @f4 0x140e0d730
namespace ns_TESObjectWEAP_GetIsMinorCrime {
struct FlagSource
{
    uint8_t unk000[0x110];
    uint32_t flags;
};

struct FlagOwner
{
    uint8_t unk000[0x2a8];
    uint32_t flags;
};

bool TESObjectWEAP_GetIsMinorCrime(FlagOwner* owner, FlagSource* source)
{
    uint32_t flags = source ? source->flags : owner->flags;
    return ((flags >> 4) & 1) ? true : false;
}
}   // namespace ns_TESObjectWEAP_GetIsMinorCrime

// @f4 0x140e0d750
namespace ns_TESObjectWEAP_GetNPCsUseAmmo {
class TESObjectWEAP
{
public:
    struct InstanceData
    {
        char m_lead[0x110];
    unsigned int m_prefix : 1;
    unsigned int m_bit : 1;
    };
    bool GetNPCsUseAmmo(const InstanceData* apData) const;
    char m_lead[0x2a8];
    unsigned int m_prefix : 1;
    unsigned int m_bit : 1;
};
// src: PC_PDB_2019 0x140e0d750
bool TESObjectWEAP::GetNPCsUseAmmo(const InstanceData* apData) const
{
    if (apData)
        return apData->m_bit ? true : false;
    return m_bit ? true : false;
}
}   // namespace ns_TESObjectWEAP_GetNPCsUseAmmo

// @f4 0x140e0d770
namespace ns_TESObjectWEAP_GetNonHostile {
struct FlagHolder
{
    uint8_t unk000[0x110];
    uint32_t flags;
};

struct Owner
{
    uint8_t unk000[0x2a8];
    uint32_t flags;
};

bool TESObjectWEAP_GetNonHostile(Owner* owner, FlagHolder* holder)
{
    uint32_t flags = holder ? holder->flags : owner->flags;
    return ((flags >> 12) & 1) ? true : false;
}
}   // namespace ns_TESObjectWEAP_GetNonHostile

// @f4 0x140e0d790
namespace ns_BSFlattenedBoneRef_GetWorldTranslate {
extern const NiPoint3 NiPoint3_ZERO;   // NiPoint3::ZERO
class NiTransform { public: float m_Rotate[12]; NiPoint3 m_Translate; float m_fScale; };
class NiAVObject {
public:
    uint64_t unk00;
    uint64_t unk08;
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
    NiTransform m_kWorld;   // 70 (translate at a0)
};
struct BSFlattenedBoneTree_BoneData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    NiTransform m_kWorld;   // 40 (translate at 70)
    uint64_t unk80;
    NiAVObject* pNode;      // 88
    uint64_t unk90;
    uint64_t unk98;
};
class BSFlattenedBoneTree : public NiAVObject {
public:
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
    BSFlattenedBoneTree_BoneData* pBones;   // 148
};
class BSFlattenedBoneRef {
public:
    const NiPoint3& GetWorldTranslate() const;
    BSFlattenedBoneTree* spTree;
    int iIndex;
};

// src: PC_PDB_2019 0x140e0d790
const NiPoint3& BSFlattenedBoneRef::GetWorldTranslate() const {
    if (spTree) {
        if (iIndex >= 0) {
            BSFlattenedBoneTree_BoneData& bone = spTree->pBones[iIndex];
            return bone.pNode ? bone.pNode->m_kWorld.m_Translate : bone.m_kWorld.m_Translate;
        }
        return spTree->m_kWorld.m_Translate;
    }
    return NiPoint3_ZERO;
}
}   // namespace ns_BSFlattenedBoneRef_GetWorldTranslate

// @f4 0x140e0d7e0
namespace ns_BSTArray_BSTEventSink_Bleedout_Event_BSTArrayHeapAllocator_MoveItems {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTArray_BSTEventSink_Bleedout_Event_BSTArrayHeapAllocator_MoveItems(CharPtrArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(char*));
}
}   // namespace ns_BSTArray_BSTEventSink_Bleedout_Event_BSTArrayHeapAllocator_MoveItems

// @f4 0x140e0d810
namespace ns_BSTArray_MoveItems_ContractedDisease {
// src: PC_PDB_2019 0x140e0d810

struct Arr {
    void* data;
    uint32_t capacity;
    uint32_t unk0C;
    BSTArrayBase base;
};

void __fastcall BSTArray_MoveItems_ContractedDisease(Arr* arr, uint32_t dst, uint32_t src, uint32_t count) {
    arr->base.MoveItems(arr->data, dst, src, count, sizeof(void*));
}
}   // namespace ns_BSTArray_MoveItems_ContractedDisease

// @f4 0x140e0d840
namespace ns_BSTEventSource_Bleedout_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_CellAttachDetachEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_CellAttachDetachEvent_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_Bleedout_Event_Notify

// @f4 0x140e0db40
namespace ns_BSTEventSource_ContractedDisease_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_ContractedDisease_Event_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_ContractedDisease_Event_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_ContractedDisease_Event_Notify

// @f4 0x140e0e060
namespace ns_BSTEventSource_Bleedout_Event_RegisterSink {
template <typename T>
class BSTEventSink;

template <typename T, typename Alloc>
class BSTArray {
public:
    Alloc alloc;
    BSTArrayBase base;

    uint32_t Find(const T& item) const {
        uint32_t count = base.size;
        uint32_t found = 0xFFFFFFFFu;
        for (uint32_t i = 0; i < count; ++i) {
            if (found != 0xFFFFFFFFu) {
                break;
            }
            if (((const T*)alloc.data)[i] == item) {
                found = i;
            }
        }
        return found;
    }

    uint32_t Add(const T& item) {
        BSTArrayAllocatorFunctor<Alloc> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(T));
        if (idx != 0xFFFFFFFFu) {
            T* slot = (T*)alloc.data + idx;
            if (slot) {
                *slot = item;
            }
        }
        return idx;
    }

    void Remove(uint32_t idx, uint32_t count) {
        uint32_t avail = base.size - idx - 1;
        uint32_t moveCount = (avail < count) ? avail : count;
        base.MoveItems(alloc.data, idx, base.size - moveCount, moveCount, sizeof(T));
        base.size -= 1;
    }
};

namespace Bleedout {
struct Event;
}

template <typename T>
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> sinks;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> pendingAdd;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> pendingRemove;
    uint8_t notifying;

    void RegisterSink(BSTEventSink<T>* sink);
};

template <>
void BSTEventSource<Bleedout::Event>::RegisterSink(BSTEventSink<Bleedout::Event>* sink) {
    if (!sink) {
        return;
    }
    lock.Lock();
    if (notifying > 0) {
        if (pendingAdd.Find(sink) == 0xFFFFFFFFu) {
            pendingAdd.Add(sink);
        }
    } else {
        if (sinks.Find(sink) == 0xFFFFFFFFu) {
            sinks.Add(sink);
        }
    }
    uint32_t remIdx = pendingRemove.Find(sink);
    if (remIdx != 0xFFFFFFFFu) {
        pendingRemove.Remove(remIdx, 1);
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_Bleedout_Event_RegisterSink

// @f4 0x140e0e210
namespace ns_BSTEventSource_ContractedDisease_Event_RegisterSink {
template <typename T>
class BSTEventSink;

template <typename T, typename Alloc>
class BSTArray {
public:
    Alloc alloc;
    BSTArrayBase base;

    uint32_t Find(const T& item) const {
        uint32_t count = base.size;
        uint32_t found = 0xFFFFFFFFu;
        for (uint32_t i = 0; i < count; ++i) {
            if (found != 0xFFFFFFFFu) {
                break;
            }
            if (((const T*)alloc.data)[i] == item) {
                found = i;
            }
        }
        return found;
    }

    uint32_t Add(const T& item) {
        BSTArrayAllocatorFunctor<Alloc> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(T));
        if (idx != 0xFFFFFFFFu) {
            T* slot = (T*)alloc.data + idx;
            if (slot) {
                *slot = item;
            }
        }
        return idx;
    }

    void Remove(uint32_t idx, uint32_t count) {
        uint32_t avail = base.size - idx - 1;
        uint32_t moveCount = (avail < count) ? avail : count;
        base.MoveItems(alloc.data, idx, base.size - moveCount, moveCount, sizeof(T));
        base.size -= 1;
    }
};

namespace ContractedDisease {
struct Event;
}

template <typename T>
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> sinks;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> pendingAdd;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> pendingRemove;
    uint8_t notifying;

    void RegisterSink(BSTEventSink<T>* sink);
};

template <>
void BSTEventSource<ContractedDisease::Event>::RegisterSink(BSTEventSink<ContractedDisease::Event>* sink) {
    if (!sink) {
        return;
    }
    lock.Lock();
    if (notifying > 0) {
        if (pendingAdd.Find(sink) == 0xFFFFFFFFu) {
            pendingAdd.Add(sink);
        }
    } else {
        if (sinks.Find(sink) == 0xFFFFFFFFu) {
            sinks.Add(sink);
        }
    }
    uint32_t remIdx = pendingRemove.Find(sink);
    if (remIdx != 0xFFFFFFFFu) {
        pendingRemove.Remove(remIdx, 1);
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_ContractedDisease_Event_RegisterSink

// @f4 0x140e0e3c0
namespace ns_BSTArray_BSTEventSink_Bleedout_Event_BSTArrayHeapAllocator_RemoveFast {
namespace Bleedout
{
    struct Event;
}

template <class T>
class BSTEventSink;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void RemoveFast(unsigned int aiIndex, unsigned int aiHowMany);
};

// src: PC_PDB_2019 0x140e0e3c0
template <>
void BSTArray<BSTEventSink<Bleedout::Event>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int aiIndex, unsigned int aiHowMany)
{
    unsigned int tailCount = size - aiIndex - aiHowMany;
    unsigned int moveCount = tailCount < aiHowMany ? tailCount : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, sizeof(BSTEventSink<Bleedout::Event>*));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_BSTEventSink_Bleedout_Event_BSTArrayHeapAllocator_RemoveFast

// @f4 0x140e0e420
namespace ns_BSTArray_RemoveFast_ContractedDisease {
namespace ContractedDisease
{
    struct Event;
}

template <class T>
class BSTEventSink;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void RemoveFast(unsigned int aiIndex, unsigned int aiHowMany);
};

// src: PC_PDB_2019 0x140e0e420
template <>
void BSTArray<BSTEventSink<ContractedDisease::Event>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int aiIndex, unsigned int aiHowMany)
{
    unsigned int tailCount = size - aiIndex - aiHowMany;
    unsigned int moveCount = tailCount < aiHowMany ? tailCount : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, sizeof(BSTEventSink<ContractedDisease::Event>*));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_ContractedDisease

// @f4 0x140e0e4a0
namespace ns_BSTEventSource_Bleedout_Event_UnregisterSink {
struct Functor {
    void* vt;
    void* arr;
};

struct Arr {
    void** items;
    uint32_t m08;
    uint32_t m0C;
    uint32_t count;
};

struct Obj {
    BSSpinLock lock;
    Arr arr08;
    Arr arr20;
    Arr arr38;
    uint8_t flag50;
};

extern "C" void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern "C" uint32_t BSTArrayBase_AddUninitialized(uint32_t* count, Functor* f, uint32_t cap, uint32_t elemSize);
extern "C" void BSTArray_BSTEventSink_Bleedout_Event_BSTArrayHeapAllocator_RemoveFast(Arr* arr, uint32_t idx, uint32_t n);
extern "C" void BSTArrayBase_MoveItems(uint32_t* count, void** items, uint32_t idx, uint32_t newCount, uint32_t cnt, uint32_t elemSize);

void BSTEventSource_Bleedout_Event_UnregisterSink(Obj* self, void* arg2) {
    if (!arg2) {
        return;
    }
    self->lock.Lock();
    if (self->flag50 > 0) {
        Arr* a = &self->arr38;
        uint32_t n = a->count;
        uint32_t idx = (uint32_t)-1;
        for (uint32_t i = 0; i < n; ++i) {
            if (idx != (uint32_t)-1) {
                goto found_or_remove;
            }
            if (a->items[i] == arg2) {
                idx = i;
            }
        }
        if (idx != (uint32_t)-1) {
            goto found_or_remove;
        }
        Functor f;
        f.vt = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        f.arr = a;
        uint32_t pos = BSTArrayBase_AddUninitialized(&a->count, &f, a->m08, 8);
        if (pos != (uint32_t)-1) {
            void** slot = &a->items[pos];
            if (slot) {
                *slot = arg2;
            }
        }
    } else {
        Arr* a = &self->arr08;
        uint32_t n = a->count;
        uint32_t idx = (uint32_t)-1;
        for (uint32_t i = 0; i < n; ++i) {
            if (idx != (uint32_t)-1) {
                break;
            }
            if (a->items[i] == arg2) {
                idx = i;
            }
        }
        if (idx != (uint32_t)-1) {
            BSTArray_BSTEventSink_Bleedout_Event_BSTArrayHeapAllocator_RemoveFast(a, idx, 1);
        }
    }
found_or_remove:
    uint32_t n2 = self->arr20.count;
    uint32_t idx2 = (uint32_t)-1;
    for (uint32_t i = 0; i < n2; ++i) {
        if (idx2 != (uint32_t)-1) {
            break;
        }
        if (self->arr20.items[i] == arg2) {
            idx2 = i;
        }
    }
    if (idx2 != (uint32_t)-1) {
        uint32_t rem = n2 - idx2 - 1;
        uint32_t cnt = rem < 1 ? rem : 1;
        BSTArrayBase_MoveItems(&self->arr20.count, self->arr20.items, idx2, n2 - cnt, cnt, 8);
        --self->arr20.count;
    }
    self->lock.Unlock();
}
}   // namespace ns_BSTEventSource_Bleedout_Event_UnregisterSink

// @f4 0x140e0e640
namespace ns_BSTEventSource_ContractedDisease_Event_UnregisterSink {
struct Functor {
    void* vt;
    void* arr;
};

struct Arr {
    void** items;
    uint32_t m08;
    uint32_t m0C;
    uint32_t count;
};

struct Obj {
    BSSpinLock lock;
    Arr arr08;
    Arr arr20;
    Arr arr38;
    uint8_t flag50;
};

extern "C" void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern "C" uint32_t BSTArrayBase_AddUninitialized(uint32_t* count, Functor* f, uint32_t cap, uint32_t elemSize);
extern "C" void BSTArray_RemoveFast_ContractedDisease(Arr* arr, uint32_t idx, uint32_t n);
extern "C" void BSTArrayBase_MoveItems(uint32_t* count, void** items, uint32_t idx, uint32_t newCount, uint32_t cnt, uint32_t elemSize);

void BSTEventSource_ContractedDisease_Event_UnregisterSink(Obj* self, void* arg2) {
    if (!arg2) {
        return;
    }
    self->lock.Lock();
    if (self->flag50 > 0) {
        Arr* a = &self->arr38;
        uint32_t n = a->count;
        uint32_t idx = (uint32_t)-1;
        for (uint32_t i = 0; i < n; ++i) {
            if (idx != (uint32_t)-1) {
                goto found_or_remove;
            }
            if (a->items[i] == arg2) {
                idx = i;
            }
        }
        if (idx != (uint32_t)-1) {
            goto found_or_remove;
        }
        Functor f;
        f.vt = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        f.arr = a;
        uint32_t pos = BSTArrayBase_AddUninitialized(&a->count, &f, a->m08, 8);
        if (pos != (uint32_t)-1) {
            void** slot = &a->items[pos];
            if (slot) {
                *slot = arg2;
            }
        }
    } else {
        Arr* a = &self->arr08;
        uint32_t n = a->count;
        uint32_t idx = (uint32_t)-1;
        for (uint32_t i = 0; i < n; ++i) {
            if (idx != (uint32_t)-1) {
                break;
            }
            if (a->items[i] == arg2) {
                idx = i;
            }
        }
        if (idx != (uint32_t)-1) {
            BSTArray_RemoveFast_ContractedDisease(a, idx, 1);
        }
    }
found_or_remove:
    uint32_t n2 = self->arr20.count;
    uint32_t idx2 = (uint32_t)-1;
    for (uint32_t i = 0; i < n2; ++i) {
        if (idx2 != (uint32_t)-1) {
            break;
        }
        if (self->arr20.items[i] == arg2) {
            idx2 = i;
        }
    }
    if (idx2 != (uint32_t)-1) {
        uint32_t rem = n2 - idx2 - 1;
        uint32_t cnt = rem < 1 ? rem : 1;
        BSTArrayBase_MoveItems(&self->arr20.count, self->arr20.items, idx2, n2 - cnt, cnt, 8);
        --self->arr20.count;
    }
    self->lock.Unlock();
}
}   // namespace ns_BSTEventSource_ContractedDisease_Event_UnregisterSink

// @f4 0x140e0e7e0
namespace ns_hknpBSIgnorePoseBoundForActorsInFurnitureCollector_addHit {
// Layouts below carry only what addHit needs; offsets are real, names marked "Unknown" are unidentified.

struct hknpBodyId
{
    int32_t m_serialAndIndex;
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        uint32_t m_shapeKey;
        uint16_t m_shapeMaterialId;
        uint32_t m_shapeCollisionFilterInfo;
        uint64_t m_shapeUserData;
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    uint32_t m_queryType;  // hknpCollisionQueryType::Enum
    hkPadSpu<hkUint32> m_hitResult;
};

class hknpBody
{
public:
    uint64_t uiUnknown00, uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28;
    uint64_t uiUnknown30, uiUnknown38, uiUnknown40, uiUnknown48, uiUnknown50, uiUnknown58;
    hknpBodyId m_id;
    uint32_t uiUnknown64;
    uint64_t uiUnknown68, uiUnknown70, uiUnknown78, uiUnknown80, uiUnknown88;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    // Scoped read access; the helper name is a guess (inlined, no out-of-line copy found).
    struct ReadScope
    {
        ReadScope(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
        ~ReadScope() { m_check.releaseReadAccess(); }
        hknpThreadSafetyCheck& m_check;
    };
};

class hknpBSWorld
{
public:
    uint64_t uiUnknown00, uiUnknown08, uiUnknown10, uiUnknown18;
    hknpBody* m_bodies;
    uint64_t uiUnknown28, uiUnknown30, uiUnknown38, uiUnknown40, uiUnknown48, uiUnknown50;
    uint64_t uiUnknown58, uiUnknown60, uiUnknown68, uiUnknown70, uiUnknown78, uiUnknown80;
    uint64_t uiUnknown88, uiUnknown90, uiUnknown98, uiUnknownA0, uiUnknownA8, uiUnknownB0;
    uint64_t uiUnknownB8, uiUnknownC0, uiUnknownC8, uiUnknownD0, uiUnknownD8, uiUnknownE0;
    uint64_t uiUnknownE8, uiUnknownF0, uiUnknownF8, uiUnknown100, uiUnknown108, uiUnknown110;
    uint64_t uiUnknown118, uiUnknown120, uiUnknown128, uiUnknown130, uiUnknown138, uiUnknown140;
    uint64_t uiUnknown148, uiUnknown150, uiUnknown158, uiUnknown160, uiUnknown168, uiUnknown170;
    uint64_t uiUnknown178, uiUnknown180, uiUnknown188, uiUnknown190, uiUnknown198, uiUnknown1A0;
    uint64_t uiUnknown1A8, uiUnknown1B0, uiUnknown1B8, uiUnknown1C0, uiUnknown1C8, uiUnknown1D0;
    uint64_t uiUnknown1D8, uiUnknown1E0, uiUnknown1E8, uiUnknown1F0, uiUnknown1F8, uiUnknown200;
    uint64_t uiUnknown208, uiUnknown210, uiUnknown218, uiUnknown220, uiUnknown228, uiUnknown230;
    uint64_t uiUnknown238, uiUnknown240, uiUnknown248, uiUnknown250, uiUnknown258, uiUnknown260;
    uint64_t uiUnknown268, uiUnknown270, uiUnknown278, uiUnknown280, uiUnknown288, uiUnknown290;
    uint64_t uiUnknown298, uiUnknown2A0, uiUnknown2A8, uiUnknown2B0, uiUnknown2B8, uiUnknown2C0;
    uint64_t uiUnknown2C8, uiUnknown2D0, uiUnknown2D8, uiUnknown2E0, uiUnknown2E8, uiUnknown2F0;
    uint64_t uiUnknown2F8, uiUnknown300, uiUnknown308, uiUnknown310, uiUnknown318, uiUnknown320;
    uint64_t uiUnknown328, uiUnknown330, uiUnknown338, uiUnknown340, uiUnknown348, uiUnknown350;
    uint64_t uiUnknown358, uiUnknown360, uiUnknown368, uiUnknown370, uiUnknown378, uiUnknown380;
    uint64_t uiUnknown388, uiUnknown390, uiUnknown398, uiUnknown3A0, uiUnknown3A8, uiUnknown3B0;
    uint64_t uiUnknown3B8, uiUnknown3C0, uiUnknown3C8, uiUnknown3D0, uiUnknown3D8, uiUnknown3E0;
    uint64_t uiUnknown3E8, uiUnknown3F0, uiUnknown3F8, uiUnknown400, uiUnknown408, uiUnknown410;
    uint64_t uiUnknown418, uiUnknown420, uiUnknown428, uiUnknown430, uiUnknown438, uiUnknown440;
    uint64_t uiUnknown448, uiUnknown450, uiUnknown458, uiUnknown460, uiUnknown468, uiUnknown470;
    uint64_t uiUnknown478, uiUnknown480, uiUnknown488, uiUnknown490, uiUnknown498, uiUnknown4A0;
    uint64_t uiUnknown4A8, uiUnknown4B0, uiUnknown4B8, uiUnknown4C0, uiUnknown4C8, uiUnknown4D0;
    uint64_t uiUnknown4D8, uiUnknown4E0, uiUnknown4E8, uiUnknown4F0, uiUnknown4F8, uiUnknown500;
    uint64_t uiUnknown508, uiUnknown510, uiUnknown518, uiUnknown520, uiUnknown528, uiUnknown530;
    uint64_t uiUnknown538, uiUnknown540, uiUnknown548, uiUnknown550, uiUnknown558, uiUnknown560;
    uint64_t uiUnknown568, uiUnknown570, uiUnknown578, uiUnknown580, uiUnknown588, uiUnknown590;
    uint64_t uiUnknown598, uiUnknown5A0, uiUnknown5A8, uiUnknown5B0, uiUnknown5B8, uiUnknown5C0;
    uint64_t uiUnknown5C8, uiUnknown5D0, uiUnknown5D8, uiUnknown5E0, uiUnknown5E8, uiUnknown5F0;
    uint64_t uiUnknown5F8, uiUnknown600, uiUnknown608, uiUnknown610, uiUnknown618, uiUnknown620;
    uint64_t uiUnknown628, uiUnknown630, uiUnknown638, uiUnknown640, uiUnknown648, uiUnknown650;
    uint64_t uiUnknown658, uiUnknown660, uiUnknown668, uiUnknown670, uiUnknown678, uiUnknown680;
    uint64_t uiUnknown688;
    hknpThreadSafetyCheck m_threadSafetyCheck;

    // Inlined body lookup under the world's read-access check (name is a guess).
    const hknpBody& getBody(hknpBodyId id)
    {
        hknpThreadSafetyCheck::ReadScope kScope(m_threadSafetyCheck);
        return m_bodies[id.m_serialAndIndex];
    }
};

class TESForm
{
public:
    virtual ~TESForm();
    uint64_t uiUnknown08, uiUnknown10;
    uint16_t uiUnknown18;
    uint8_t cFormType;
    uint8_t ucUnknown1B;
    uint32_t uiUnknown1C;
};

class TESObjectREFR : public TESForm
{
public:
    uint64_t uiUnknown20, uiUnknown28, uiUnknown30, uiUnknown38, uiUnknown40, uiUnknown48;
    uint64_t uiUnknown50, uiUnknown58, uiUnknown60, uiUnknown68, uiUnknown70, uiUnknown78;
    uint64_t uiUnknown80, uiUnknown88, uiUnknown90, uiUnknown98, uiUnknownA0, uiUnknownA8;
    uint64_t uiUnknownB0, uiUnknownB8, uiUnknownC0, uiUnknownC8, uiUnknownD0, uiUnknownD8;
    uint64_t uiUnknownE0, uiUnknownE8, uiUnknownF0, uiUnknownF8, uiUnknown100, uiUnknown108;
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    uint64_t uiUnknown08, uiUnknown10;
};

enum SIT_SLEEP_STATE
{
    SIT_SLEEP_STATE_NORMAL = 0  // enumerator name guessed
};

class ActorState
{
public:
    // Slots 0x00-0x110 are not identified here.
    virtual void UnknownVirtual00();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual90();
    virtual void UnknownVirtual98();
    virtual void UnknownVirtualA0();
    virtual void UnknownVirtualA8();
    virtual void UnknownVirtualB0();
    virtual void UnknownVirtualB8();
    virtual void UnknownVirtualC0();
    virtual void UnknownVirtualC8();
    virtual void UnknownVirtualD0();
    virtual void UnknownVirtualD8();
    virtual void UnknownVirtualE0();
    virtual void UnknownVirtualE8();
    virtual void UnknownVirtualF0();
    virtual void UnknownVirtualF8();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual108();
    virtual void UnknownVirtual110();

    SIT_SLEEP_STATE GetSitSleepState() const { return DoGetSitSleepState(); }

protected:
    virtual bool DoSetSitSleepState(SIT_SLEEP_STATE eState);  // +118, ActorState::SetSitSleepState forwards here
    virtual SIT_SLEEP_STATE DoGetSitSleepState() const;      // +120, Actor::DoGetSitSleepState

public:
    uint64_t uiUnknown08;
};

class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* Getbhk(const hknpBody& body);
};

class AIProcess
{
public:
    bhkNPCollisionObject* GetPoseBound() const;
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    uint64_t uiUnknown138, uiUnknown140, uiUnknown148, uiUnknown150, uiUnknown158, uiUnknown160;
    uint64_t uiUnknown168, uiUnknown170, uiUnknown178, uiUnknown180, uiUnknown188, uiUnknown190;
    uint64_t uiUnknown198, uiUnknown1A0, uiUnknown1A8, uiUnknown1B0, uiUnknown1B8, uiUnknown1C0;
    uint64_t uiUnknown1C8, uiUnknown1D0, uiUnknown1D8, uiUnknown1E0, uiUnknown1E8, uiUnknown1F0;
    uint64_t uiUnknown1F8, uiUnknown200, uiUnknown208, uiUnknown210, uiUnknown218, uiUnknown220;
    uint64_t uiUnknown228, uiUnknown230, uiUnknown238, uiUnknown240, uiUnknown248, uiUnknown250;
    uint64_t uiUnknown258, uiUnknown260, uiUnknown268, uiUnknown270, uiUnknown278, uiUnknown280;
    uint64_t uiUnknown288, uiUnknown290, uiUnknown298, uiUnknown2A0, uiUnknown2A8, uiUnknown2B0;
    uint64_t uiUnknown2B8, uiUnknown2C0, uiUnknown2C8;
    uint32_t m_uFlags;
    float fUpdateTargetTimer;
    NiPoint3 EditorLocCoord;
    NiPoint3 EditorLocRot;
    TESForm* pEditorLocForm;
    void* pEditorLocation;
    AIProcess* pCurrentProcess;
};

namespace TESHavokUtilities
{
    TESObjectREFR* FindBodyIdRef(const hknpBSWorld& world, hknpBodyId id);
}

class hknpClosestHitCollector
{
public:
    virtual ~hknpClosestHitCollector();
    virtual void __first_virtual_table_function__();
    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;
    uint64_t uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28, uiUnknown30;
    uint64_t uiUnknown38, uiUnknown40, uiUnknown48, uiUnknown50, uiUnknown58, uiUnknown60;
    uint64_t uiUnknown68, uiUnknown70, uiUnknown78, uiUnknown80, uiUnknown88;
    hknpBSWorld* m_world;
};

namespace {

class hknpBSIgnorePoseBoundForActorsInFurnitureCollector : public hknpClosestHitCollector
{
public:
    virtual void addHit(const hknpCollisionResult& hit);
};

// src: PC_PDB_2019 0x140e0e7e0
void hknpBSIgnorePoseBoundForActorsInFurnitureCollector::addHit(const hknpCollisionResult& hit)
{
    if ((hit.m_hitBodyInfo.m_shapeCollisionFilterInfo & 0x7f) == 8)
    {
        const hknpBody& body = m_world->getBody(hit.m_hitBodyInfo.m_bodyId);
        TESObjectREFR* pRef = TESHavokUtilities::FindBodyIdRef(*m_world, body.m_id);
        if (pRef)
        {
            Actor* pActor = pRef->cFormType == 0x41 ? static_cast<Actor*>(pRef) : 0;
            if (pActor)
            {
                bhkNPCollisionObject* pPoseBound = pActor->pCurrentProcess ? pActor->pCurrentProcess->GetPoseBound() : 0;
                bhkNPCollisionObject* pHitObject = bhkNPCollisionObject::Getbhk(body);
                if (pHitObject && pHitObject == pPoseBound && pActor->GetSitSleepState() != SIT_SLEEP_STATE_NORMAL)
                    return;
            }
        }
    }
    hknpClosestHitCollector::addHit(hit);
}

}
}   // namespace ns_hknpBSIgnorePoseBoundForActorsInFurnitureCollector_addHit

// @f4 0x142aa6c60
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Actor_Combat {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Actor_Combat();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Actor_Combat() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Actor_Combat);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Actor_Combat

// @f4 0x142aa6c90
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Actor_Combat {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Actor_Combat()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Actor_Combat

// @f4 0x142aa6ca0
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_Actor_Combat {
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_Actor_Combat

// @f4 0x142aa6cf0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Actor_Combat {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Actor_Combat();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Actor_Combat()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Actor_Combat);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Actor_Combat

// @f4 0x142aa6d00
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Actor_Combat {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Actor_Combat();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Actor_Combat()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Actor_Combat);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Actor_Combat

// @f4 0x142aa6d10
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Actor_Combat {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Actor_Combat();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Actor_Combat()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Actor_Combat);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Actor_Combat

// @f4 0x142aa6d20
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Actor_Combat {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Actor_Combat();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Actor_Combat()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Actor_Combat);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Actor_Combat

// @f4 0x142aa6d30
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Actor_Combat {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Actor_Combat();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Actor_Combat()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Actor_Combat);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Actor_Combat

// @f4 0x142aa6d40
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Actor_Combat {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Actor_Combat();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Actor_Combat()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Actor_Combat);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Actor_Combat

// @f4 0x142aa6d50
namespace ns_init_DEG_15_Actor_Combat {
extern float DEG_1_Actor_Combat;
extern float real_41700000;
extern float DEG_15_Actor_Combat;

void init_DEG_15_Actor_Combat()
{
	DEG_15_Actor_Combat = real_41700000 * DEG_1_Actor_Combat;
}
}   // namespace ns_init_DEG_15_Actor_Combat

// @f4 0x142aa6d70
namespace ns_init_DEG_1_Actor_Combat {
extern float DEG_TO_RAD_Actor_Combat;
extern float DEG_1_Actor_Combat;

void init_DEG_1_Actor_Combat()
{
    DEG_1_Actor_Combat = DEG_TO_RAD_Actor_Combat;
}
}   // namespace ns_init_DEG_1_Actor_Combat

// @f4 0x142aa6d90
namespace ns_init_DEG_360_Actor_Combat {
extern float DEG_1_Actor_Combat;
extern float real_43b40000;
extern float DEG_360_Actor_Combat;

void init_DEG_360_Actor_Combat()
{
	DEG_360_Actor_Combat = real_43b40000 * DEG_1_Actor_Combat;
}
}   // namespace ns_init_DEG_360_Actor_Combat

// @f4 0x142aa6db0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_Actor_Combat {
extern unsigned char EmptyIdentifierSC_Actor_Combat[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_Actor_Combat()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_Actor_Combat, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_Actor_Combat

// @f4 0x142aa6dc0
namespace ns_init_StartCombatSpinLock {
extern int StartCombatSpinLock_uiLockCount;

void init_StartCombatSpinLock()
{
    StartCombatSpinLock_uiLockCount = 0;
}
}   // namespace ns_init_StartCombatSpinLock

// @f4 0x142aa6e90
namespace ns_init_bhkConvert_fBS2HkScaleSC_Actor_Combat {
extern float fHk2BSScaleSC_Actor_Combat;
extern float fBS2HkScaleSC_Actor_Combat;

float init_bhkConvert_fBS2HkScaleSC_Actor_Combat()
{
    fBS2HkScaleSC_Actor_Combat = 1.0f / fHk2BSScaleSC_Actor_Combat;
    return 1.0f / fHk2BSScaleSC_Actor_Combat;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_Actor_Combat

// @f4 0x142aa6eb0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_Actor_Combat {
extern float DEG_15_Actor_Combat;
extern float fMaxAngleToConsiderForwardC_Actor_Combat;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_Actor_Combat()
{
    fMaxAngleToConsiderForwardC_Actor_Combat = DEG_15_Actor_Combat;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_Actor_Combat

// @f4 0x142aa6ed0
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_Actor_Combat {
extern float DEG_15_Actor_Combat;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_Actor_Combat;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_Actor_Combat()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_Actor_Combat = DEG_15_Actor_Combat;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_Actor_Combat

// @f4 0x142aa6ef0
namespace ns_init_Movement_Constants_fSmallAngleS_Actor_Combat {
extern float DEG_1_Actor_Combat;
extern float fSmallAngleS_Actor_Combat;

void init_Movement_Constants_fSmallAngleS_Actor_Combat()
{
    fSmallAngleS_Actor_Combat = DEG_1_Actor_Combat;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_Actor_Combat

// @f4 0x142aa6f10
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_Actor_Combat {
extern float DEG_1_Actor_Combat;
extern float fSmallAngleSpeedS_Actor_Combat;

void init_Movement_Constants_fSmallAngleSpeedS_Actor_Combat()
{
    fSmallAngleSpeedS_Actor_Combat = DEG_1_Actor_Combat;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_Actor_Combat

// @f4 0x142aa6f30
namespace ns_init_bhkConvert_vBS2HkScaleSC_Actor_Combat {
extern float fBS2HkScaleSC_Actor_Combat;
extern float vBS2HkScaleSC_Actor_Combat;
extern float vBS2HkScaleSC_m128_f32_1_Actor_Combat;
extern float vBS2HkScaleSC_m128_f32_2_Actor_Combat;

void init_bhkConvert_vBS2HkScaleSC_Actor_Combat()
{
	vBS2HkScaleSC_Actor_Combat = fBS2HkScaleSC_Actor_Combat;
	vBS2HkScaleSC_m128_f32_1_Actor_Combat = fBS2HkScaleSC_Actor_Combat;
	vBS2HkScaleSC_m128_f32_2_Actor_Combat = fBS2HkScaleSC_Actor_Combat;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_Actor_Combat

// @f4 0x142aa6f60
namespace ns_init_bhkConvert_vHk2BSScaleSC_Actor_Combat {
extern float fHk2BSScaleSC_Actor_Combat;
extern float vHk2BSScaleSC_Actor_Combat;
extern float vHk2BSScaleSC_m128_f32_1_Actor_Combat;
extern float vHk2BSScaleSC_m128_f32_2_Actor_Combat;

void init_bhkConvert_vHk2BSScaleSC_Actor_Combat()
{
	vHk2BSScaleSC_Actor_Combat = fHk2BSScaleSC_Actor_Combat;
	vHk2BSScaleSC_m128_f32_1_Actor_Combat = fHk2BSScaleSC_Actor_Combat;
	vHk2BSScaleSC_m128_f32_2_Actor_Combat = fHk2BSScaleSC_Actor_Combat;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_Actor_Combat

// @f4 0x142bde9a0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Actor_Combat {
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
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Actor_Combat()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Actor_Combat

// @f4 0x142bdea00
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Actor_Combat {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Actor_Combat()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Actor_Combat

// @f4 0x142bdea10
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Actor_Combat {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Actor_Combat()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Actor_Combat

// @f4 0x142bdea20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Actor_Combat {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Actor_Combat()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Actor_Combat

// @f4 0x142bdea30
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Actor_Combat {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Actor_Combat()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Actor_Combat

// @f4 0x142bdea40
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Actor_Combat {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Actor_Combat()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Actor_Combat

// @f4 0x142bdea50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Actor_Combat {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Actor_Combat()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Actor_Combat

// @f4 0x142bdeae0
namespace ns_atexit_Bleedout_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_BSTEventSink_Bleedout_Event_BSTArrayHeapAllocator_DestructItems(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_Actor_Combat;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_Actor_Combat;
extern ElementArray evtSource_pSinksA_pBuffer_Actor_Combat;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_BSTEventSink_Bleedout_Event_BSTArrayHeapAllocator_DestructItems(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_Bleedout_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_Actor_Combat);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_Actor_Combat);
    DestroyArray(&evtSource_pSinksA_pBuffer_Actor_Combat);
}
}   // namespace ns_atexit_Bleedout_anonymous_namespace_QEventSource_evtSource

// @f4 0x142bdebd0
namespace ns_atexit_ContractedDisease_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_ContractedDisease(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_Actor_Combat_2;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_Actor_Combat_2;
extern ElementArray evtSource_pSinksA_pBuffer_Actor_Combat_2;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_ContractedDisease(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_ContractedDisease_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_Actor_Combat_2);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_Actor_Combat_2);
    DestroyArray(&evtSource_pSinksA_pBuffer_Actor_Combat_2);
}
}   // namespace ns_atexit_ContractedDisease_anonymous_namespace_QEventSource_evtSource
