// Functions of game/interface/menus/TerminalMenu in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <stdlib.h>

// @f4 0x140bca870  game/interface/menus/TerminalMenu.cpp:2648
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#define BSTARRAY_SPECIAL_MEMBERS

namespace Scaleform {
namespace GFx {
class ObjectInterface;
class Value;
bool Scaleform_GFx_Value_ObjectInterface_Invoke(ObjectInterface *self, void *data, Value *result, const char *name, const Value *args,
                   size_t argCount, bool isDisplayObject) throw();
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(ObjectInterface *self, Value *value, void *data) throw();

class Value {
public:
  enum ValueType { VT_Undefined = 0, VT_Boolean = 2, VT_DisplayObject = 10, VTC_ManagedBit = 0x40, VTC_ConvertBit = 0x80,
                   VTC_TypeMask = VTC_ConvertBit | 0x0f };
  union ValueUnion {
    bool BValue;
    void *pData;
  };
  Value() throw() : pObjectInterface(0), Type(VT_Undefined) {}
  ~Value() throw() {
    if (IsManagedValue())
      ReleaseManagedValue();
    Type = VT_Undefined;
  }
  bool IsManagedValue() const throw() { return ((static_cast<uint32_t>(Type) >> 6) & 1) != 0; }
  bool IsDisplayObject() const throw() { return (Type & VTC_TypeMask) == VT_DisplayObject; }
  bool GetBool() const throw() { return mValue.BValue; }
  void ReleaseManagedValue() throw() {
    Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue.pData);
    pObjectInterface = 0;
  }
  bool Invoke(const char *name, Value *result, const Value *args, size_t argCount) throw() {
    return Scaleform_GFx_Value_ObjectInterface_Invoke(pObjectInterface, mValue.pData, result, name, args, argCount, IsDisplayObject());
  }
  ObjectInterface *pObjectInterface;
  ValueType Type;
  ValueUnion mValue;
  uint64_t DataAux;
};
} // namespace GFx
} // namespace Scaleform
using Scaleform::GFx::Value;

class BSFixedString {
public:
  const char *pData;
  BSFixedString(const char *) throw();
  bool operator==(const BSFixedString &arRHS) const throw() { return pData == arRHS.pData; }
};

namespace InterfaceStrings {
const BSFixedString &QMessageBoxMenu() throw();
const BSFixedString &QTerminalMenu() throw();
} // namespace InterfaceStrings
namespace UserEvents {
const BSFixedString &QAccept() throw();
const BSFixedString &QActivate() throw();
const BSFixedString &QXButton() throw();
} // namespace UserEvents
namespace HackingGame {
void MakeSelection() throw();
}
namespace UIUtils {
void PlayMenuSound(const char *apSoundNameA) throw();
}

extern unsigned UserEvents_QCancel_local_static_guard;
extern BSFixedString UserEvents_QCancel_CancelStr;
extern void atexit_UserEvents_QCancel_CancelStr() throw();
static inline const BSFixedString &QCancel() throw() {
  if (!(UserEvents_QCancel_local_static_guard & 1)) {
    UserEvents_QCancel_local_static_guard |= 1;
    new (&UserEvents_QCancel_CancelStr) BSFixedString("Cancel");
    atexit(atexit_UserEvents_QCancel_CancelStr);
  }
  return UserEvents_QCancel_CancelStr;
}

class UI {
public:
  bool GetMenuOpen(const BSFixedString &aMenuName) throw();
};
enum UI_MESSAGE_TYPE { UI_MESSAGE_UPDATE = 0, UI_MESSAGE_SHOW = 1, UI_MESSAGE_HIDE = 3 };
class UIMessageQueue {
public:
  void AddMessage(const BSFixedString &arMenu, UI_MESSAGE_TYPE aeType) throw();
};
extern UI *BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern UIMessageQueue *BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern void *TerminalMenuUtils_pTerminalObj;
extern bool TerminalMenuUtils_bHolotapeButtonVisible, TerminalMenuUtils_bHolotapeButtonEnabled;
extern unsigned char HackingGame_ucFlags;

struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
  void *back() throw() { return static_cast<void **>(data)[size - 1]; }
};

class TerminalMenu {
public:
  enum Mode { TMM_INIT, TMM_HACK, TMM_LOGIN, TMM_LIST, TMM_TEXT, TMM_IMAGE, TMM_HOLOTAPE, TMM_WAITING_FOR_PAPYRUS };
  char base[0x20];
  Value MenuObj;
  char pad40[0x1d0 - 0x40];
  PointerArray HistoryA;
  char pad1e8[0x240 - 0x1d0 - sizeof(PointerArray)];
  int eMode;
  char pad244[0x261 - 0x240 - sizeof(int)];
  bool CancelPressRegistered;

  bool OnButtonEventRelease(const BSFixedString &arUserEvent);
  void UpdateBackButtonText() throw();
  void PopulateList() throw();
  bool OnHolotapeActivate() throw();
  bool IsTextAnimating() throw();
  void SetMode(Mode aeNewMode) throw();
};

// src: PC_PDB_2019 0x140bca870
bool TerminalMenu::OnButtonEventRelease(const BSFixedString &arEventName) {
  UI *pUI = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
  bool bhandled = false;
  if (pUI->GetMenuOpen(InterfaceStrings::QMessageBoxMenu())) {
    if (arEventName == QCancel()) {
      UIMessageQueue *pQueue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
      pQueue->AddMessage(InterfaceStrings::QMessageBoxMenu(), UI_MESSAGE_HIDE);
      bhandled = true;
    }
  } else if (arEventName == QCancel()) {
    if (CancelPressRegistered) {
      if (eMode == TMM_TEXT) {
        MenuObj.Invoke("FinishAnimatingText", 0, 0, 0);
        SetMode(TMM_LIST);
        bhandled = true;
      } else if (HistoryA.size == 0) {
        UIMessageQueue *pQueue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
        pQueue->AddMessage(InterfaceStrings::QTerminalMenu(), UI_MESSAGE_HIDE);
        bhandled = true;
      } else if (eMode == TMM_LIST) {
        TerminalMenuUtils_pTerminalObj = HistoryA.back();
        --HistoryA.size;
        UpdateBackButtonText();
        PopulateList();
        bhandled = true;
      }
    }
  } else if (eMode != TMM_WAITING_FOR_PAPYRUS) {
    if (arEventName == UserEvents::QAccept() || arEventName == UserEvents::QActivate()) {
      if (eMode == TMM_HACK) {
        if (IsTextAnimating()) {
          MenuObj.Invoke("FinishAnimatingText", 0, 0, 0);
          bhandled = true;
        } else if (eMode == TMM_HACK) {
          if ((HackingGame_ucFlags & 1) && !(HackingGame_ucFlags & 4)) {
            HackingGame::MakeSelection();
            UIUtils::PlayMenuSound("UITerminalCharEnter");
            bhandled = true;
          }
        }
      } else if (eMode == TMM_LOGIN || eMode == TMM_TEXT) {
        Value isDone;
        MenuObj.Invoke("IsDisplayTextDone", &isDone, 0, 0);
        if (isDone.GetBool())
          SetMode(TMM_LIST);
        else
          MenuObj.Invoke("DisplayTextNextPage", 0, 0, 0);
        bhandled = true;
      } else if (eMode == TMM_IMAGE) {
        SetMode(TMM_LIST);
        bhandled = true;
      }
    } else if (arEventName == UserEvents::QXButton()) {
      if (TerminalMenuUtils_bHolotapeButtonVisible && TerminalMenuUtils_bHolotapeButtonEnabled)
        bhandled = OnHolotapeActivate();
    }
  }
  return bhandled;
}
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
