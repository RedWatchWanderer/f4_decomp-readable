// Functions of bsaudio/xaudio2/BSXAudio2Audio in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/BSAudio.h"
#include "BSTCreateFactory.h"

// @f4 0x141af35b0  bssystem/bstcreatefactory.h:111
class BSXAudio2Audio;
template void BSTDerivedCreator<BSXAudio2Audio, BSAudio>::Destroy(const BSAudio*) const;
