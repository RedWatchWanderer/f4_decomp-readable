// Functions of bsaudio/BSAudioAPIInitializer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include <intrin.h>

// @f4 0x141aee540
namespace ns_BSAudioAPIInitializer_InitSDM {
void BSXAudio2Audio_InitSDM();

void BSAudioAPIInitializer_InitSDM(void)
{
    BSXAudio2Audio_InitSDM();
    return;
}
}   // namespace ns_BSAudioAPIInitializer_InitSDM

// @f4 0x141aee550
namespace ns_BSAudioAPIInitializer_KillSDM {
void BSXAudio2Audio_KillSDM();

void BSAudioAPIInitializer_KillSDM(void)
{
    BSXAudio2Audio_KillSDM();
    return;
}
}   // namespace ns_BSAudioAPIInitializer_KillSDM
