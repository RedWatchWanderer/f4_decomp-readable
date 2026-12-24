// Functions of shared/tesforms/world/TESObjectCELL in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTArray_inst.h"
#include "BSIntrusiveRefCounted.h"
#include "TESForm.h"
#include "BSSpinLock.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include <intrin.h>

// @f4 0x1403bd910
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TESObjectCELL_LoadTempDataFromFile {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS


struct FORM {
  unsigned type, size, flags, formID, revision, version;
};

class TESFile {
public:
  char fileState[0x29c];
  FORM m_currentform;
  bool GetMaster() const;
  bool NextForm(bool);
  bool NextGroup();
  static bool GetTempIDCanLoadFromFile(unsigned, TESFile *);
  __forceinline FORM *NextRecord() {
    return NextForm(true) ? &m_currentform : 0;
  }
};
extern unsigned formEnumString_63_iFormString, formEnumString_2_iFormString;
extern __declspec(thread) unsigned etMemContextS_2, BGSSaveLoadGame_iThreadSpecificFlags;
extern __declspec(thread) bool TESDataHandler_bSaveLoad, TESObjectCELL_bLoadingTempData;

struct AutoMemContext {
  unsigned previous;
  AutoMemContext(unsigned context) : previous(etMemContextS_2) {
    etMemContextS_2 = context;
  }
  ~AutoMemContext() { etMemContextS_2 = previous; }
};
extern TESForm *TESForm_GetFormByNumericID(unsigned);
static inline bool HasFormFlag(const TESForm *form, unsigned bit) {
  return ((form->iFormFlags >> bit) & 1) != 0;
}
// The form type comes back as an integer. The dispatch uses its low byte.
extern int TESForm_GetFormTypeFromFormString(unsigned aiFormString);

class NavMeshForm : public TESForm {
public:
  void *pChildCell, *pNavmeshVtbl;
};

class NavMesh : public NavMeshForm, public BSIntrusiveRefCounted {
public:
  void IncRef() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
  void Release() { if (DecRef() == 0) delete this; }
};

template<> class BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> {
public:
  NavMesh *pPtr;
  BSTSmartPointer(NavMesh *mesh = 0) : pPtr(mesh) { TryAttach(); }
  BSTSmartPointer(const BSTSmartPointer &other) : pPtr(other.pPtr) { TryAttach(); }
  ~BSTSmartPointer() { TryDetach(); }
  NavMesh *operator->() const { return pPtr; }
private:
  void TryAttach() { if (pPtr) pPtr->IncRef(); }
  void TryDetach() {
    if (pPtr) {
      pPtr->Release();
      pPtr = 0;
    }
  }
};
typedef BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> NavMeshPtr;
extern void *operator_new(size_t);

class NavMeshArray : public BSTArray<NavMeshPtr, BSTArrayHeapAllocator> {
public:
  __forceinline NavMeshArray() {}
  const NavMeshPtr &operator[](unsigned i) const {
    return static_cast<const NavMeshPtr *>(data)[i];
  }
  // The caller checks for a null allocation before constructing either array base.
  static void *operator new(size_t n) throw() { return operator_new(n); }
  static void operator delete(void *);
};
extern unsigned NavMeshArray_AddNavMesh(NavMeshArray *self, NavMeshPtr apNavMesh, bool abUpdateCellView);
extern BSReadWriteLock NavMeshArray_ArrayAccessLock;

class BGSSaveLoadGame {
public:
  char saveState[0x360];
  unsigned iGlobalFlags;
  bool GetFlag(unsigned bit) const { return ((iGlobalFlags >> bit) & 1) != 0; }
  bool HasReferenceChangedCells(unsigned);
  bool SetThreadAllowChanges(bool);
};
extern BGSSaveLoadGame *pSaveLoadGame_2;

class TESDataHandler {
public:
  bool ConstructObject(TESFile *, bool, TESForm *, bool);
};
extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_17;

class TESObjectCELL : public TESForm {
public:
  char fullName[0x10];
  BSSpinLock GrassCreateLock, GrassTaskLock;
  unsigned short sCellFlags, sCellGameFlags;
  unsigned char cCellState;
  bool bAutoWaterLoaded, bCellDetached;
  BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
  void *pCellData;
  class TESObjectLAND *pCellLand;
  float fWaterHeight;
  NavMeshArray *pNavMeshes;
  bool LoadTempDataFromFile(TESFile *);
  static bool IsFormCellChild(FORM *);
  void SetNavMeshArray(NavMeshArray *);
};
extern TESObjectCELL *pLastLoadedCell_2;

struct NavMeshReadLock {
  NavMeshReadLock() { NavMeshArray_ArrayAccessLock.LockForRead(); }
  ~NavMeshReadLock() { NavMeshArray_ArrayAccessLock.UnlockRead(); }
};

struct NavMeshRelease {
  NavMesh *&mesh;
  ~NavMeshRelease() {
    if (mesh)
      mesh->Release();
  }
};

static __forceinline void FindNavMesh(NavMesh *&found, NavMeshArray *meshes, unsigned id) {
  NavMeshReadLock guard;
  for (unsigned i = 0; i < meshes->size; ++i) {
    if ((*meshes)[i]->iFormID == id) {
      found = (*meshes)[i].pPtr;
      if (found)
        found->IncRef();
      return;
    }
  }
  found = 0;
}

// src: PC_PDB_2019 0x1403bd910
bool TESObjectCELL::LoadTempDataFromFile(TESFile *apFile) {
  AutoMemContext context(103);
  if (!apFile)
    return false;
  if (!apFile->GetMaster())
    return true;
  FORM *record = &apFile->m_currentform;
  if (apFile->m_currentform.type == formEnumString_63_iFormString) {
    if (apFile->m_currentform.formID != iFormID)
      return false;
    apFile->NextForm(true);
    record = &apFile->m_currentform;
    if (!IsFormCellChild(&apFile->m_currentform))
      return true;
    if (record->type != formEnumString_2_iFormString || record->formID != 6)
      return false;
    apFile->NextForm(true);
    if (record->type != formEnumString_2_iFormString)
      return false;
    if (record->formID == 8) {
      apFile->NextGroup();
      record = &apFile->m_currentform;
      if (!IsFormCellChild(&apFile->m_currentform))
        return true;
    }
  }
  if (record->type != formEnumString_2_iFormString)
    return false;
  if (record->formID != 9)
    return false;

  record = apFile->NextRecord();
  pLastLoadedCell_2 = this;
  TESDataHandler_bSaveLoad = true;
  if (record && record->type == formEnumString_2_iFormString && record->formID == 9)
    record = apFile->NextRecord();

  bool ok = true;
  bool *loading = &TESObjectCELL_bLoadingTempData;
  bool allowChanges = !(BGSSaveLoadGame_iThreadSpecificFlags & 1);
  BGSSaveLoadGame_iThreadSpecificFlags |= 1;
  *loading = true;
  cCellState = 2;

  while (record) {
    unsigned char type = static_cast<unsigned char>(TESForm_GetFormTypeFromFormString(record->type));
    switch (type) {
    case 64:
    case 65:
    case 66:
    case 67:
    case 68:
    case 69:
    case 70:
    case 71:
    case 72:
    case 73:
    case 75:
    case 76:
      break;
    default:
      // Unsupported records leave the loop through the shared state cleanup.
      goto recordsDone;
    }
    unsigned id = apFile->m_currentform.formID;
    if (TESFile::GetTempIDCanLoadFromFile(id, apFile)) {
      TESForm *form = TESForm_GetFormByNumericID(id);
      bool moved = false;
      if (!pSaveLoadGame_2->GetFlag(1))
        moved = pSaveLoadGame_2->HasReferenceChangedCells(id);
      if (!form) {
        if (!moved && !BSTSingletonSDMBase_pinstanceS_17->ConstructObject(apFile, false, 0, false))
          ok = false;
      } else if (form->cFormType == 76 && !HasFormFlag(form, 5)) {
        NavMeshArray *meshes = pNavMeshes;
        if (!meshes) {
          meshes = new NavMeshArray;
          SetNavMeshArray(meshes);
        }
        bool missing;
        {
          NavMesh *match;
          FindNavMesh(match, meshes, form->iFormID);
          // Drop the search reference after unlocking and before adding a mesh.
          NavMeshRelease release = { match };
          missing = !match;
        }
        if (missing)
          NavMeshArray_AddNavMesh(meshes, static_cast<NavMesh *>(form), false);
      }
    }
    record = apFile->NextRecord();
    if (record && record->type == formEnumString_2_iFormString && record->formID == 9 &&
        record->flags == iFormID)
      record = apFile->NextRecord();
  }
recordsDone:
  *loading = false;
  pSaveLoadGame_2->SetThreadAllowChanges(allowChanges);
  TESDataHandler_bSaveLoad = false;
  pLastLoadedCell_2 = 0;
  return ok;
}
}   // namespace ns_TESObjectCELL_LoadTempDataFromFile
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
