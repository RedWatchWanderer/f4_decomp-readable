// Functions of shared/tesforms/gameplay/BGSMusicSingleTrack in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/BGSMusicSingleTrack.h"
#include "types/BSIMusicTrack.h"
#include "BSTCreateFactoryManager.h"
#include "BSTCreateFactory.h"
#include "BSTCreateFactory.inl"

// @f4 0x1404b9ba0  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSMusicSingleTrack, BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x1404b9bf0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSMusicSingleTrack, BSIMusicTrack>, BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x1404b9ed0  bssystem/bstcreatefactory.h:110
template BSIMusicTrack* BSTDerivedCreator<BGSMusicSingleTrack, BSIMusicTrack>::Create() const;

// @f4 0x1404b9f20  bssystem/bstcreatefactory.h:111
class BGSMusicSingleTrack;
template void BSTDerivedCreator<BGSMusicSingleTrack, BSIMusicTrack>::Destroy(const BSIMusicTrack*) const;
