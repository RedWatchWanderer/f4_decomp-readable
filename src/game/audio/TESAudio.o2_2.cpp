// Functions of game/audio/TESAudio in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <emmintrin.h>
#include <intrin.h>
#include <cstdint>
#include "BSTArray.h"
#include "BSSimpleList.h"

// @f4 0x140c8d940
namespace ns_TESAudio_GetAttackDescriptor {
struct Object
{
    bool TESAudio_GetAttackDescriptor(float distance, void** model, bool* near);

    uint8_t unk00[0x80];
    void*   farModel;  // 0x80
    uint8_t unk88[8];
    void*   nearModel; // 0x90
    float   nearRange; // 0x98
};

// Picks the near model within its range, otherwise the far one; true when one was found.
bool Object::TESAudio_GetAttackDescriptor(float distance, void** model, bool* near)
{
    void* m;
    bool n;
    if (nearModel && !(distance > nearRange))
    {
        m = nearModel;
        n = true;
    }
    else
    {
        m = farModel;
        n = false;
    }
    *model = m;
    *near = n;
    return *model != NULL;
}
}   // namespace ns_TESAudio_GetAttackDescriptor
