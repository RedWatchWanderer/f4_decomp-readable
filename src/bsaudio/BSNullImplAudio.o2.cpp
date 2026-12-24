// Functions of bsaudio/BSNullImplAudio in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"

// @f4 0x142bfcdf0
namespace ns_atexit_NullAudioName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char NullAudioName;
void BSFixedString_dtor(void *object);

void atexit_NullAudioName() { BSFixedString_dtor(&NullAudioName); }
}   // namespace ns_atexit_NullAudioName
