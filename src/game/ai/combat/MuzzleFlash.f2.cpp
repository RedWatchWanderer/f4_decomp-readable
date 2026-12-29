// Functions of game/ai/combat/MuzzleFlash in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "fields/TESObjectREFR.h"

// @f4 0x140fc7b50
namespace ns_MuzzleFlash_SpawnMuzzleFlash {
extern __int64 BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern __int64 TESObjectREFR_pPlayerRefr;
extern __int64 pPlayer_2;
__int64 AIProcess_CreateMuzzleFlash(__int64, __int64, __int64);
void ProcessLists_SpawnReferenceMuzzleFlash(__int64, __int64, __int64);

void MuzzleFlash_SpawnMuzzleFlash(__int64 obj, __int64 value)
{
    __int64 ptr;
    __int64 value2;
    __int64 ptr2;
    __int64 ptr3;
    if (obj != 0) {
        if (value != 0) {
            ptr = ((fields::TESObjectREFR *)obj)->cFormType == 65 ? obj : 0;
            if (ptr != 0) {
                if (ptr == TESObjectREFR_pPlayerRefr) {
                    if ((*(unsigned char*)((char*)pPlayer_2 + 0xe01) & 4) != 0) return;
                }
                value2 = *(__int64*)((char*)ptr + 0x300);
                if (value2 == 0) return;
                ptr2 = AIProcess_CreateMuzzleFlash(value2, value, obj);
                if (ptr2 == 0) return;
                if ((float)0 < *(float*)((char*)ptr2 + 4)) return;
                ptr3 = *(__int64*)((char*)ptr2 + 0x28);
                *(unsigned char*)ptr2 = 1;
                *(unsigned char*)((char*)ptr2 + 2) = 1;
                *(int*)((char*)ptr2 + 8) = (unsigned int)*(int*)((char*)ptr3 + 0xf8);
                return;
            }
            ProcessLists_SpawnReferenceMuzzleFlash(BSTSingletonSDMBase_pinstanceS_ProcessLists, value, obj);
            return;
        }
    }
    return;
}
}   // namespace ns_MuzzleFlash_SpawnMuzzleFlash
