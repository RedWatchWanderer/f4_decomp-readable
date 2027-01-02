// Functions of shared/tesforms/gameplay/BGSMusicPaletteTrack in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/BGSMusicPaletteTrack.h"
#include "types/BSIMusicTrack.h"
#include "BSTCreateFactoryManager.h"
#include "BSTCreateFactory.h"
#include "BSTCreateFactory.inl"

// @f4 0x1404b7680  bssystem/bstcreatefactory.h:124
template AutoRegisterCreator<BGSMusicPaletteTrack, BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>>::AutoRegisterCreator(const unsigned int&);

// @f4 0x1404b76d0  bssystem/bstfactory.h:205
template AutoRegisterFactory<BSTDerivedCreator<BGSMusicPaletteTrack, BSIMusicTrack>, BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>>::AutoRegisterFactory(const unsigned int&);

// @f4 0x1404b7f70  bssystem/bstcreatefactory.h:110
template BSIMusicTrack* BSTDerivedCreator<BGSMusicPaletteTrack, BSIMusicTrack>::Create() const;

// @f4 0x1404b7fd0  bssystem/bstcreatefactory.h:111
class BGSMusicPaletteTrack;
template void BSTDerivedCreator<BGSMusicPaletteTrack, BSIMusicTrack>::Destroy(const BSIMusicTrack*) const;
