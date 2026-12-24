// Functions of shared/tesforms/gameplay/BGSMusicSilenceTrack in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdlib.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1429d00d0
namespace ns_init_registerBGSMusicSilenceTrack {
extern uint32_t uiSilenceClassKey;
extern void* registerBGSMusicSilenceTrack;
extern char AutoRegisterFactory_vftable_14;
extern char AutoRegisterCreator_vftable_13;
extern char atexit_registerBGSMusicSilenceTrack;

struct Registry {
    uint8_t pad_00[0xd8];
    void* table;
};

void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* id, const char* name, int flag_a, int flag_b);
void* BSTSingletonImplicit_QInstance_BGSMusicPaletteTrack();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flag);
bool BSTScatterTableKernel_SetAt_BGSMusicPaletteTrack(Registry* registry, void* table, uint32_t key, uint32_t* id, void** factory, void* result);
void BSTScatterTableBase_Rehash_BGSMusicPaletteTrack(Registry* registry);
int atexit_atonexit(void* function);

// Registers a creator with the factory manager during static initialisation.
int init_registerBGSMusicSilenceTrack() {
    if (uiSilenceClassKey == 0) {
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&uiSilenceClassKey, "BGSMusicSilenceTrack", 0, 0);
    }
    {
        uint8_t result;
        uint32_t id = uiSilenceClassKey;
        registerBGSMusicSilenceTrack = &AutoRegisterFactory_vftable_14;
        void* factory = &registerBGSMusicSilenceTrack;
        Registry* registry = reinterpret_cast<Registry*>(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSMusicPaletteTrack()) + 8);
        uint32_t key;
        BSCRC32_GenerateCRC_u_int_u_int_u_int(&key, id, 0);
        uint32_t hash = key;
        while (!BSTScatterTableKernel_SetAt_BGSMusicPaletteTrack(registry, registry->table, hash, &id, &factory, &result)) {
            BSTScatterTableBase_Rehash_BGSMusicPaletteTrack(registry);
        }
    }
    registerBGSMusicSilenceTrack = &AutoRegisterCreator_vftable_13;
    return atexit_atonexit(&atexit_registerBGSMusicSilenceTrack);
}
}   // namespace ns_init_registerBGSMusicSilenceTrack

// @f4 0x142b6bc70
namespace ns_atexit_registerBGSMusicSilenceTrack {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_BSIMusicTrack_vftable;
extern void* registerBGSMusicSilenceTrack;

void atexit_registerBGSMusicSilenceTrack()
{
    registerBGSMusicSilenceTrack = &IBSTCreator_BSIMusicTrack_vftable;
}
}   // namespace ns_atexit_registerBGSMusicSilenceTrack
