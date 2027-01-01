#include "f4_common.h"
#include "MemoryManager.h"

inline void* operator new[](size_t size) {
    return MemoryManager::Instance().Allocate(size, 0, false);
}

struct Owner;

#pragma pack(push, 4)
struct WeightSlot {
    WeightSlot() : weight(-1.0f), first(0), second(0) {}
    ~WeightSlot();

    float weight;
    void* first;
    void* second;
};
#pragma pack(pop)

void NiColorKey_LoadBinary(WeightSlot* slot, Owner* owner);

// Allocates count slots and binds each to the owner.
WeightSlot* NiStepColorKey_CreateFromStream(Owner* kStream, uint32_t uiNumKeys) {
    WeightSlot* pkStepColorKeys = new WeightSlot[uiNumKeys];
    for (uint32_t i = 0; i < uiNumKeys; ++i) {
        NiColorKey_LoadBinary(&pkStepColorKeys[i], kStream);
    }
    return pkStepColorKeys;
}
