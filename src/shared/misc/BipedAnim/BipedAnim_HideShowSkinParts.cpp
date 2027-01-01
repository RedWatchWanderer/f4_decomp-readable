#include "Actor.h"
#include "BSIntrusiveRefCounted.h"
#include "BSPointerHandle.h"
#include "types/BSGeometrySegmentData.h"
#include "types/TBO_InstanceData.h"
#include "types/BGSObjectInstanceExtra.h"
#include "types/TESModel.h"

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;
template <class T> class NiPointer {
public:
  NiPointer() : ptr(nullptr) {}
  ~NiPointer() {
    if (ptr)
      ptr->DecRefCount();
  }
  NiPointer &operator=(T *object) {
    if (ptr != object) {
      T *old = ptr;
      if (object)
        object->IncRefCount();
      ptr = object;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
  T *ptr;
};

struct HandleEntry {
  unsigned iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Both lookup arguments are mutable references so a stale handle can be
// cleared.
// @f4-second-body 0x14000ab60
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle &aHandle,
                   NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned bits = aHandle.iBits;
  if (bits) {
    const unsigned index = bits & 0x1fffff;
    const unsigned age = bits & 0x3e00000;
    HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    spSmartPointerOut = static_cast<TESObjectREFR *>(entry.spPointer.ptr);
    if (!(entry.iHandleEntryBits & 0x4000000) ||
        (entry.iHandleEntryBits & 0x3e00000) != age ||
        (spSmartPointerOut.ptr->m_uiRefCount >> 11) != index) {
      aHandle.iBits = 0;
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut.ptr != nullptr;
}

enum BIPED_OBJECT { BIPED_NONE = -1 };


class BSTriShape {
public:
  struct Dispatch {
    void *preceding[59];
    BSGeometrySegmentData *(*GetSegmentData)(BSTriShape *);
  } *dispatch;
};

class BGSBipedObjectForm : public BaseFormComponent {
public:
  virtual bool FillsBipedSlot(BIPED_OBJECT) const;
};

class TESRace {
public:
  char raceComponents[0x68];
  BGSBipedObjectForm firstPersonSlots;
  char raceData[0x1b4 - 0x70];
  BIPED_OBJECT eHairObject, eBeardObject;
};

class TESBoundObject : public TESForm {};

class TESNPC : public TESBoundObject {
public:
  char actorBaseComponents[0x1b8 - sizeof(TESBoundObject)];
  TESRace *pRace;
};

class ExtraDismemberedLimbs {
public:
  char extraData[0x1a];
  unsigned short AppliedTo3D;
};


class TESObjectARMA : public TESForm {};

struct BIPOBJECT {
  TESForm *Parent_pObject;
  TBO_InstanceData* Parent_spInstanceData;
  BGSObjectInstanceExtra* pModExtra;
  TESObjectARMA *pArmorAddon;
  TESModel *pPart;
  char remaining[0x30];
};

class BipedAnim : public BSIntrusiveRefCounted {
public:
  class NiNode *pRoot;
  BIPOBJECT object[44], bufferedObjects[44];
  ObjectRefHandle hActorRef;
  void HideHeadExtraGeometry(BIPED_OBJECT);
  void HideShowSkinParts(BSTriShape *, BIPED_OBJECT, bool);
};

// GetPipboyObject takes the resolved reference as its only argument.
extern BIPED_OBJECT TESObjectREFR_GetPipboyObject(TESObjectREFR *self);
// The count call receives segment data and returns an unsigned loop bound.
extern unsigned BSGeometrySegmentData_GetNumSegments(BSGeometrySegmentData *segments);
// The lookup takes the actor's extra data list and returns the limb flags.
extern ExtraDismemberedLimbs *ExtraDataList_GetDismembermentExtra(ExtraDataList *self);
// The limb query receives the actor and the low byte of the segment index.
extern bool Actor_IsSkinnedToDismemberedLimb(Actor *self, unsigned char segment);

// src: PC_PDB_2019 0x1401c3530
void BipedAnim::HideShowSkinParts(BSTriShape *apTri, BIPED_OBJECT aeBipedObject,
                                  bool abFirstPerson) {
  if (!apTri)
    return;
  BSGeometrySegmentData *pseg = apTri->dispatch->GetSegmentData(apTri);
  NiPointer<TESObjectREFR> spactorRef;
  BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(hActorRef, spactorRef);
  TESObjectREFR *ref = spactorRef.ptr;
  TESRace *prace = 0;
  BIPED_OBJECT epipboyObj = BIPED_NONE;
  bool hasPipboy = false;
  if (ref) {
    prace = static_cast<TESNPC *>(ref->data.pObjectReference)->pRace;
    epipboyObj = TESObjectREFR_GetPipboyObject(ref);
    if (epipboyObj != BIPED_NONE &&
        object[epipboyObj].pArmorAddon != object[epipboyObj].Parent_pObject)
      hasPipboy = true;
  }

  if (pseg) {
    for (unsigned uisegmentIndex = 0; uisegmentIndex < BSGeometrySegmentData_GetNumSegments(pseg); ++uisegmentIndex) {
      unsigned uisubSegmentCount = pseg->GetSubSegmentCount(uisegmentIndex);
      for (unsigned uisubSegmentIndex = 0; uisubSegmentIndex < uisubSegmentCount; ++uisubSegmentIndex) {
        unsigned uiuserIndex = pseg->GetUserIndex(uisegmentIndex, uisubSegmentIndex);
        unsigned slot = uiuserIndex - 30;
        if (slot <= 31) {
          bool bfound = false;
          if (epipboyObj != BIPED_NONE && uiuserIndex == unsigned(epipboyObj + 30))
            bfound = !hasPipboy;
          else if (abFirstPerson && prace &&
                   !prace->firstPersonSlots.FillsBipedSlot(
                       BIPED_OBJECT(int(uiuserIndex) - 30)))
            bfound = false;
          else if (uiuserIndex == unsigned(aeBipedObject + 30))
            bfound = true;
          else if (object[slot].pPart && object[aeBipedObject].pPart) {
            const char *equippedModel = object[aeBipedObject].pPart->GetModel();
            if (!_stricmp(object[slot].pPart->GetModel(), equippedModel))
              bfound = true;
          }

          Actor *pactor = 0;
          if (ref)
            pactor = ref->cFormType == ACHR_ID ? static_cast<Actor *>(ref) : 0;
          ExtraDismemberedLimbs *pdismemberedlimbsExtra =
              pactor ? ExtraDataList_GetDismembermentExtra(pactor->spExtraList.pPtr) : 0;
          bool bapplied = false;
          if (pdismemberedlimbsExtra)
            bapplied = pdismemberedlimbsExtra->AppliedTo3D != 0;
          if (bfound && bapplied &&
              Actor_IsSkinnedToDismemberedLimb(pactor, static_cast<unsigned char>(uisegmentIndex)))
            bfound = false;
          pseg->SetSegmentDisableCount(uisegmentIndex, uisubSegmentIndex, 0);
          if (bfound)
            pseg->EnableSegment(uisegmentIndex, uisubSegmentIndex, false);
          else
            pseg->DisableSegment(uisegmentIndex, uisubSegmentIndex, false);
        } else if (uiuserIndex >= 100 && uiuserIndex <= 102) {
          pseg->SetSegmentDisableCount(uisegmentIndex, uisubSegmentIndex, 0);
          pseg->DisableSegment(uisegmentIndex, uisubSegmentIndex, false);
        }
      }

      if (epipboyObj != BIPED_NONE) {
        unsigned uipipboyWornSubSegmentIndex = pseg->GetSubSegmentIndex(uisegmentIndex, epipboyObj + 130);
        if (uipipboyWornSubSegmentIndex != 255) {
          pseg->SetSegmentDisableCount(uisegmentIndex, uipipboyWornSubSegmentIndex, 0);
          if (hasPipboy)
            pseg->EnableSegment(uisegmentIndex, uipipboyWornSubSegmentIndex, false);
          else
            pseg->DisableSegment(uisegmentIndex, uipipboyWornSubSegmentIndex, false);
        }
      }
    }
  }

  if (prace && (prace->eHairObject == aeBipedObject ||
               prace->eBeardObject == aeBipedObject)) {
    for (int n = 0; n < 32; ++n)
      if (n != aeBipedObject &&
          object[n].pArmorAddon == object[aeBipedObject].pArmorAddon)
        HideHeadExtraGeometry(BIPED_OBJECT(n));
  }
}
