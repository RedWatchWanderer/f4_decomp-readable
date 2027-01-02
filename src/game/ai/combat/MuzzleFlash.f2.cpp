// Functions of game/ai/combat/MuzzleFlash in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "fields/TESObjectREFR.h"

// @f4 0x140fc7b50  game/ai/combat/MuzzleFlash.cpp:280
struct BGSProjectile
{
    char pad0[0xF8];
    int Data_fMuzzleFlashDuration; // +0xF8
};

struct MuzzleFlash
{
    char pad0[0x4];
    float fEnableTimer; // +0x4
    int fDurationTimer; // +0x8
};

extern __int64 BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern __int64 TESObjectREFR_pPlayerRefr;
extern __int64 pPlayer;
__int64 AIProcess_CreateMuzzleFlash(__int64, __int64, __int64);
void ProcessLists_SpawnReferenceMuzzleFlash(__int64, __int64, __int64);

void MuzzleFlash_SpawnMuzzleFlash(__int64 apParentRef, __int64 apProjectile)
{
    __int64 ptr;
    __int64 value2;
    __int64 ptr2;
    __int64 ptr3;
    if (apParentRef != 0) {
        if (apProjectile != 0) {
            ptr = ((fields::TESObjectREFR *)apParentRef)->cFormType == 65 ? apParentRef : 0;
            if (ptr != 0) {
                if (ptr == TESObjectREFR_pPlayerRefr) {
                    if ((*(unsigned char*)(pPlayer + 0xe01) & 4) != 0) return;
                }
                value2 = *(__int64*)(ptr + 0x300);
                if (value2 == 0) return;
                ptr2 = AIProcess_CreateMuzzleFlash(value2, apProjectile, apParentRef);
                if (ptr2 == 0) return;
                if ((float)0 < reinterpret_cast<MuzzleFlash*>(ptr2)->fEnableTimer) return;
                ptr3 = *(__int64*)(ptr2 + 0x28);
                *(unsigned char*)ptr2 = 1;
                *(unsigned char*)(ptr2 + 2) = 1;
                reinterpret_cast<MuzzleFlash*>(ptr2)->fDurationTimer = (unsigned int)reinterpret_cast<BGSProjectile*>(ptr3)->Data_fMuzzleFlashDuration;
                return;
            }
            ProcessLists_SpawnReferenceMuzzleFlash(BSTSingletonSDMBase_pinstanceS_ProcessLists, apProjectile, apParentRef);
            return;
        }
    }
}
