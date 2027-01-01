#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPointer.h"
#include "Actor.h"
#include "AIProcess.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include <float.h>
#include "shared/TESDataHandler.h"
#include "types/BGSKeyword.h"
#include "types/PackageLocation.h"
#include "types/BGSListForm.h"
#include "enums/ITEM_REMOVE_REASON.h"
#include "enums/PACK_TARG_TYPE.h"

class TESNPC : public TESForm {};
class PackageTarget;
class ProcessLists;
class TESPackage;
class MagicItem : public TESForm {};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

class TESObjectCELL {
public:
  char pad00[0x40];
  unsigned char cellFlags;
  bool IsInterior() const { return (cellFlags & 1) != 0; }
};

class TESPackage : public TESForm {
public:
  unsigned PackData_iPackFlags;
  unsigned char PackData_cPackType;
  char pad25[0x13];
  PackageLocation *pPackLoc;
  NiPoint3 const GetSearchLocationCoord(Actor *apActor);
};

struct ObjectstoAcquire {
  ObjectRefHandle hObject;
  char pad04[0x1c];
  int eReason;
};

typedef BSTArray<ObjectstoAcquire, BSScrapArrayAllocator> AcquireArray;
extern void BSTArray_ObjectstoAcquire_BSScrapArrayAllocator_Clear(AcquireArray *self, bool abFreeMemory);
struct EvaluateForAcquire_Results {
  Actor *pActor;
  AIProcess* pProcess;
  int eFormType;
  TESForm *pObjecttoAcquire;
  TESForm *pFactionToAcquire;
  AcquireArray objects;
  EvaluateForAcquire_Results() : pActor(0), pProcess(0), eFormType(0), pObjecttoAcquire(0), pFactionToAcquire(0) {}
  ~EvaluateForAcquire_Results() { BSTArray_ObjectstoAcquire_BSScrapArrayAllocator_Clear(&objects, true); }
};

struct MiddleHighProcessData {
  char pad000[0x3a4];
  ObjectRefHandle hOccupiedFurniture;
  char pad3a8[0x28];
  MagicItem *pCurrentSpell;
  char pad3d8[0xb8];
  int eAcquireObjectType;
};

class PackageTarget {
public:
  ObjectRefHandle GetTargReference() const;
};
class ProcessLists {
public:
  ActorHandle GetActorRefInHigh(TESNPC *apNpc, bool abArg);
};

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x14000ab60
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  unsigned bits = aHandle.iBits;
  if (bits) {
    unsigned index = bits & 0x1fffff;
    unsigned age = bits & 0x3e00000;
    HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    spSmartPointerOut = static_cast<TESObjectREFR *>(entry.pointer);
    if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
        (spSmartPointerOut->m_uiRefCount >> 11) != index) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}

// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  unsigned bits = aHandle.iBits;
  if (bits) {
    unsigned index = bits & 0x1fffff;
    unsigned age = bits & 0x3e00000;
    HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    spSmartPointerOut = static_cast<TESObjectREFR *>(entry.pointer);
    if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
        (spSmartPointerOut->m_uiRefCount >> 11) != index) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}

// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  unsigned bits = aHandle.iBits;
  if (bits) {
    unsigned index = bits & 0x1fffff;
    unsigned age = bits & 0x3e00000;
    HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    spSmartPointerOut = static_cast<Actor *>(entry.pointer);
    if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
        (spSmartPointerOut->m_uiRefCount >> 11) != index) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}

extern TESObjectREFR *PackageLocation_GetLocReference(PackageLocation const *self);
extern int PackageTarget_GetTargType(PackageTarget const *self);
extern bool TESPackage_GetIsCreated(TESPackage *self);
extern void TESPackage_SetNeverRun(TESPackage *self, TESObjectREFR *pref, bool abVal);
extern TESObjectREFR *TESObjectREFR_GetLinkedRef(TESObjectREFR *self, BGSKeyword *apKeyword);
extern TESForm *PackageTarget_GetTargObject(PackageTarget const *self);
extern TESForm *BGSListForm_GetItemAtFormListIndex(BGSListForm *self, unsigned int auiIndex);
extern int PackageTarget_GetTargObjectType(PackageTarget const *self);
extern void Actor_FindASpellToUse(Actor *self, int aeSpellType, bool abDualCast, void *apReason);
extern void AIProcess_BuildMultiTargetObjectList(AIProcess *self, Actor *apActor, TESObjectREFR *pref, int eType);
extern PackageLocation *TESPackage_GetPackageSearchLocation(TESPackage *self);
extern unsigned int TESPackage_GetSearchLocationRadius(TESPackage *self, Actor *apActor);
extern TESObjectCELL *TESPackage_GetSearchLocationCell(TESPackage *self, Actor *apActor);
extern void TESDataHandler_EnumReferencesCloseToPoint_TESObjectCELL(TESDataHandler *self, TESObjectCELL *apPoint1Cell, NiPoint3 const &aPoint1,
                          float afRadius1, NiPoint3 const &aPoint2, float afRadius2,
                          bool (*apfnEnumFunc)(TESObjectREFR *, __int64), __int64 aiEnumData);
extern bool TESPackage_GetAcquireRadius(TESPackage *self, Actor *apActor, float &afResult);
extern void AIProcess_EvaluateOrderAcquireList_MiddleHigh(AIProcess *self, EvaluateForAcquire_Results &arResults);
extern int TESPackage_GetInitialTargetCount(TESPackage *self);
extern bool TESPackage_GetShouldReserveTarget(TESPackage const *self);
extern void BSSimpleList_ObjectstoAcquire_Remove(BSSimpleList<ObjectstoAcquire *> *self, ObjectstoAcquire *const &item,
                          void *apDeallocateFn, void *apArg);
extern TESForm *TESObjectREFR_GetOwner(TESObjectREFR const *self);
extern unsigned int TESObjectREFR_GetFirstFreeMarkerIndex(TESObjectREFR *self, Actor const *apActorC, bool abIgnoreReservations);

namespace AIProcessPriv {
bool EvaluateReferenceforAcquire(TESObjectREFR *apRef, __int64 aiData);
}

extern Actor *pPlayer_2;
extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern ProcessLists *BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern float fAIAcquireObjectDistance_uValue_str;

static inline Actor *AsActor(TESObjectREFR *ref) {
  return ref->cFormType == ACHR_ID ? static_cast<Actor *>(ref) : 0;
}
static __forceinline NiPointer<Actor> GetOwnerActor(const ActorHandle &handle) {
  NiPointer<Actor> owner;
  BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(handle, owner);
  return owner;
}
static inline bool IsListEmpty(const BSSimpleList<ObjectstoAcquire *> &arList) {
  return !arList.m_pkNext && !arList.m_item;
}
static inline NiPointer<TESObjectREFR> GetReference(const ObjectRefHandle &arHandle) {
  NiPointer<TESObjectREFR> spResult;
  BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(arHandle, spResult);
  return spResult;
}
static inline NiPointer<TESObjectREFR> GetReference(ObjectRefHandle &arHandle) {
  NiPointer<TESObjectREFR> spResult;
  BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(arHandle, spResult);
  return spResult;
}

// AIProcess::SetTargetData receives the process first. Its shared class declares data only.
// src: PC_PDB_2019 0x140e7c120
TESObjectREFR *SetTargetData(AIProcess *self, Actor *apActor, TESPackage *apPackage,
                             PackageTarget *ptarg) {
  TESObjectREFR *pref = 0;
  if (self->pMiddleHigh && apPackage && ptarg) {
    NiPointer<TESObjectREFR> sptarget;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(self->hTarget, sptarget);
    TESObjectREFR *plocationRef;
    if (apPackage->PackData_cPackType != 2 && apPackage->pPackLoc)
      plocationRef = PackageLocation_GetLocReference(apPackage->pPackLoc);
    else
      plocationRef = apActor;
    if (PackageTarget_GetTargType(ptarg) == PTT_REFERENCE) {
      NiPointer<TESObjectREFR> spref(GetReference(ptarg->GetTargReference()));
      TESObjectREFR *ptargetRef = spref;
      if (ptargetRef && ptargetRef->IsDead(true) &&
          !TESPackage_GetIsCreated(apPackage))
        TESPackage_SetNeverRun(apPackage, ptargetRef, true);
      else
        pref = ptargetRef;
      return pref;
    } else if (PackageTarget_GetTargType(ptarg) == PTT_LINKEDREF) {
      TESObjectREFR *plinked = TESObjectREFR_GetLinkedRef(apActor, 0);
      if (plinked && plinked->IsDead(true) && !TESPackage_GetIsCreated(apPackage))
        TESPackage_SetNeverRun(apPackage, plinked, true);
      else
        pref = plinked;
      return pref;
    } else {
      bool bsearched = false;
      do {
        if (IsListEmpty(self->ObjectList)) {
          TESObjectCELL *pCell = apActor->pParentCell;
          const NiPoint3 &pointA = apActor->data.Location;
          NiPoint3 pointB(pointA);
          bsearched = true;
          int etargType = PackageTarget_GetTargType(ptarg);
          EvaluateForAcquire_Results results;
          results.pActor = apActor;
          if (etargType == 1) {
            TESForm *pobject = PackageTarget_GetTargObject(ptarg);
            if (pobject->cFormType == FLST_ID) {
              if (!self->pTargetFormList) {
                self->pTargetFormList = static_cast<BGSListForm *>(pobject);
                self->sFormListNumb = 0;
              } else {
                ++self->sFormListNumb;
              }
              TESForm *pitem = BGSListForm_GetItemAtFormListIndex(self->pTargetFormList, self->sFormListNumb);
              results.eFormType = 0;
              results.pObjecttoAcquire = pitem ? pitem : results.pObjecttoAcquire;
            } else if (pobject->cFormType == FACT_ID) {
              results.pFactionToAcquire = pobject;
              results.eFormType = 0x19;
            } else if (PackageTarget_GetTargObject(ptarg) && PackageTarget_GetTargObject(ptarg)->IsBoundObject()) {
              results.pObjecttoAcquire = PackageTarget_GetTargObject(ptarg);
              results.eFormType = 0;
            }
          } else if (etargType == 2) {
            results.pObjecttoAcquire = 0;
            results.eFormType = PackageTarget_GetTargObjectType(ptarg);
            self->pMiddleHigh->eAcquireObjectType = results.eFormType;
          }
          bool bsearch = true;
          if (!results.pObjecttoAcquire) {
            switch (results.eFormType) {
            case 21:
            case 22:
            case 23:
            case 24:
              Actor_FindASpellToUse(apActor, results.eFormType, false, 0);
              self->pMiddleHigh->eAcquireObjectType = results.eFormType;
              bsearch = false;
              break;
            case 0: {
              MagicItem *pSpell = dynamic_cast<MagicItem *>(PackageTarget_GetTargObject(ptarg));
              if (pSpell)
                self->pMiddleHigh->pCurrentSpell = pSpell;
              bsearch = false;
              break;
            }
            case 2:
            case 11:
            case 16:
            case 17:
            case 19:
            case 20:
              if (!apActor->IsInCombat()) {
                AIProcess_BuildMultiTargetObjectList(self, apActor, plocationRef, results.eFormType);
                self->pMiddleHigh->eAcquireObjectType = results.eFormType;
                bsearch = false;
              }
              break;
            }
          }
          if (bsearch) {
            float facquireDist = 0.0f;
            if (TESPackage_GetPackageSearchLocation(apPackage)) {
              unsigned int uiradius = TESPackage_GetSearchLocationRadius(apPackage, apActor);
              TESObjectCELL *psearchCell = TESPackage_GetSearchLocationCell(apPackage, apActor);
              if (psearchCell)
                pCell = psearchCell;
              pointB = apPackage->GetSearchLocationCoord(apActor);
              if (uiradius)
                facquireDist = static_cast<float>(uiradius);
              else if (pCell && pCell->IsInterior())
                facquireDist = FLT_MAX;
              else
                facquireDist = fAIAcquireObjectDistance_uValue_str;
              TESDataHandler_EnumReferencesCloseToPoint_TESObjectCELL(BSTSingletonSDMBase_pinstanceS_TESDataHandler, pCell, pointB, facquireDist, pointB, facquireDist,
                            AIProcessPriv::EvaluateReferenceforAcquire,
                            reinterpret_cast<__int64>(&results));
            } else {
              if (!self->CurrentPackage.pPackage ||
                  !TESPackage_GetAcquireRadius(self->CurrentPackage.pPackage, apActor, facquireDist))
                facquireDist = fAIAcquireObjectDistance_uValue_str;
              TESDataHandler_EnumReferencesCloseToPoint_TESObjectCELL(BSTSingletonSDMBase_pinstanceS_TESDataHandler, pCell, pointB, facquireDist, pointA, facquireDist,
                            AIProcessPriv::EvaluateReferenceforAcquire,
                            reinterpret_cast<__int64>(&results));
            }
            results.eFormType = 0;
            results.pObjecttoAcquire = 0;
            results.pFactionToAcquire = 0;
            AIProcess_EvaluateOrderAcquireList_MiddleHigh(self, results);
          }
          self->iNumberItemsActivate = TESPackage_GetInitialTargetCount(apPackage);
        }
        bool breserve = apActor != pPlayer_2 && TESPackage_GetShouldReserveTarget(apPackage);
        while (!IsListEmpty(self->ObjectList)) {
          self->pAcquireObject = self->ObjectList.m_item;
          BSSimpleList_ObjectstoAcquire_Remove(&self->ObjectList, self->pAcquireObject, 0, 0);
          NiPointer<TESObjectREFR> spacquireReference;
          BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(self->pAcquireObject->hObject, spacquireReference);
          if (spacquireReference && self->pAcquireObject->eReason == IRR_DROPPING) {
            Actor *pactor = AsActor(spacquireReference);
            if (!pactor) {
              TESForm *powner = TESObjectREFR_GetOwner(spacquireReference);
              if (!powner || powner->cFormType != NPC__ID)
                continue;
              NiPointer<Actor> spowner =
                  GetOwnerActor(BSTSingletonSDMBase_pinstanceS_ProcessLists->GetActorRefInHigh(static_cast<TESNPC *>(powner), false));
              spacquireReference = spowner;
            }
          }
          bool boccupied = breserve && spacquireReference &&
                           GetReference(self->pMiddleHigh->hOccupiedFurniture) != spacquireReference;
          if (!boccupied || !breserve || !spacquireReference || sptarget == spacquireReference ||
              static_cast<int>(TESObjectREFR_GetFirstFreeMarkerIndex(spacquireReference, apActor, false)) >= 0)
            return spacquireReference;
        }
      } while (!sptarget && !bsearched);
    }
  }
  return 0;
}
