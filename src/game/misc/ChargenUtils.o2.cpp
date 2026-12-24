// Functions of game/misc/ChargenUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include <string.h>
#include "BSScrapArray.h"
#include "MemoryManager.h"

// @f4 0x140caaed0
namespace ns_lambda_3917b636_operator_call_ChargenUtils {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_operator_call_ChargenUtils(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_3917b636_operator_call_ChargenUtils

// @f4 0x140caaf20
namespace ns_lambda_4b841932_operator_call_ChargenUtils {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_ChargenUtils(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_4b841932_operator_call_ChargenUtils

// @f4 0x140caaf70
namespace ns_BGSChargenUtils_ctor {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
extern void BSTArrayBase_ctor(BSTArrayBase *);
struct EditArray {
  BSTArrayHeapAllocator storage;
  BSTArrayBase count;
  EditArray() {
    BSTArrayHeapAllocator_ctor(&storage);
    BSTArrayBase_ctor(&count);
  }
};
struct EditEventLock {
  volatile BSSpinLock lock;
  EditEventLock() {
    lock.owningThread = 0;
    lock.lockCount = 0;
  }
};
struct EditEventSource {
  EditEventLock lock;
  EditArray sinks, pendingRegistrations, pendingRemovals;
  bool notifying;
  EditEventSource() : notifying(false) {}
};
struct EditMap {
  unsigned long long storageState;
  unsigned state, capacity, freeCount, lastFree;
  const char *sentinel;
  void *allocator;
  void *entries;
  EditMap(const char *end)
      : capacity(0), freeCount(0), lastFree(0), sentinel(end), entries(0) {}
};
struct AppearanceGroup {
  unsigned kind, index, flags, selected;
  float parameters[6];
  BSTArrayHeapAllocator optionStorage;
  BSTArrayBase optionCount;
  struct {
    unsigned long long storageState;
    unsigned state, capacity, freeCount, lastFree;
    const char *sentinel;
    void *allocator;
    void *entries;
  } lookup;
  void BGSChargenUtils_UndoData_ctor();
  AppearanceGroup() { BGSChargenUtils_UndoData_ctor(); }
};
struct TESNPC;
extern TESNPC *TESDataHandler_CreateFormOfType(unsigned type);
extern void TESForm_SetTemporary(TESNPC *);
extern const char BSTScatterTableKernel_deadbeef_208, BSTScatterTableKernel_deadbeef_4, BSTScatterTableKernel_deadbeef_181, BSTScatterTableKernel_deadbeef_209,
    BSTScatterTableKernel_deadbeef_210;
extern const char BSTScatterTableKernel_deadbeef_184, BSTScatterTableKernel_deadbeef_211, BSTScatterTableKernel_deadbeef_212, BSTScatterTableKernel_deadbeef_213;

// src: reasoned from the two appearance-editing sessions allocated by
// LooksMenu.
struct AppearanceEditor : EditEventSource {
  void *actor;
  TESNPC *source;
  TESNPC *preview;
  TESNPC *previous;
  EditArray parts;
  void *currentPart;
  EditArray categories[10];
  EditMap features, presets, colors, shapes, textures, tints, details;
  EditArray choices;
  EditMap choicesById;
  EditArray selectedParts, selectedColors;
  void *currentSelection;
  EditArray changes, pendingChanges;
  int activeIndex;
  AppearanceGroup firstGroup, secondGroup, thirdGroup;
  EditMap edits;
  void *currentEdit;
  bool dirty, editable;
  void *undo;
  void *redo;
  void *editing;
  void *saved;
  void *pending;
  AppearanceEditor(void *actor, bool editable);
};
AppearanceEditor::AppearanceEditor(void *target, bool edit)
    : actor(target), source(0), preview(0), previous(0),
      features(&BSTScatterTableKernel_deadbeef_208), presets(&BSTScatterTableKernel_deadbeef_4), colors(&BSTScatterTableKernel_deadbeef_181),
      shapes(&BSTScatterTableKernel_deadbeef_209), textures(&BSTScatterTableKernel_deadbeef_210), tints(&BSTScatterTableKernel_deadbeef_184),
      details(&BSTScatterTableKernel_deadbeef_211), choicesById(&BSTScatterTableKernel_deadbeef_212), currentSelection(0),
      activeIndex(-1), edits(&BSTScatterTableKernel_deadbeef_213), currentEdit(0), dirty(false),
      editable(edit), undo(0), redo(0), editing(0), saved(0), pending(0) {
  preview = TESDataHandler_CreateFormOfType(45);
  TESForm_SetTemporary(preview);
}
}   // namespace ns_BGSChargenUtils_ctor
