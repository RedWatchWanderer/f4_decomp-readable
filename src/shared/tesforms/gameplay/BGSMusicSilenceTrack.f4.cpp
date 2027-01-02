// Functions of shared/tesforms/gameplay/BGSMusicSilenceTrack in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/BGSMusicSilenceTrack.h"
#include "types/BSIMusicTrack.h"
#include "BSTCreateFactoryManager.h"
#include "BSTCreateFactory.h"

// @f4 0x1404b8aa0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSMusicSilenceTrack, BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x1404b8af0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSMusicSilenceTrack, BSIMusicTrack>, BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x1404b8d80  bssystem/bstcreatefactory.h:111
class BGSMusicSilenceTrack;
template void BSTDerivedCreator<BGSMusicSilenceTrack, BSIMusicTrack>::Destroy(const BSIMusicTrack*) const;
