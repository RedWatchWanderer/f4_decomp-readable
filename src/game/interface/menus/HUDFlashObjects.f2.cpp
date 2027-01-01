// Functions of game/interface/menus/HUDFlashObjects in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "types/FlashLocationText.h"
#include "types/ManualCountdownTimer.h"

// @f4 0x140b349b0  game/interface/menus/HUDFlashObjects.cpp:99
typedef uint64_t (*Callback0R)(void);
extern float appTimer_fRealTimeDelta;
extern void HUDComponentBase_UpdateDisplayObject(uint64_t);
extern void HUDComponentBase_DisableWidgetDisplay(uint64_t);
extern void BSGFxDisplayObject_SetText(uint64_t, uint64_t);

void FlashLocationText_UpdateDisplayObject(FlashLocationText* self)
{
  char value1;
  float value2;

  value1 = (char)(((Callback0R)(*(uint64_t *)(*reinterpret_cast<int64_t*>(self) + 0x38)))());
  if (((value1 != '\0') && ((char)reinterpret_cast<int64_t*>(self)[0x20] != '\0')) && (0.0 < self->LocationTextDisplayTimer.TimeRemaining)) {
    value2 = self->LocationTextDisplayTimer.TimeRemaining - appTimer_fRealTimeDelta;
    self->LocationTextDisplayTimer.TimeRemaining = value2;
    if (value2 < 0.0) {
      self->LocationTextDisplayTimer.TimeRemaining = 0.0f;
    }
    if (((char)reinterpret_cast<int64_t*>(self)[0x20] != '\0') && (self->LocationTextDisplayTimer.TimeRemaining == 0.0)) {
      self->LocationTextDisplayTimer.IsActive = false;
      BSGFxDisplayObject_SetText((uint64_t)(self), (uint64_t)(" "));
      HUDComponentBase_DisableWidgetDisplay((uint64_t)(self));
    }
  }
  HUDComponentBase_UpdateDisplayObject((uint64_t)(self));
  return;
}
