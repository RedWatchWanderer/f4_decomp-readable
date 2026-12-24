// Functions of bsaudio/xaudio2/BSXAudio2DataSrc in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"

// @f4 0x142bfcf10
namespace ns_atexit_BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA {
extern uint32_t BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA;
extern uint64_t BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA_ExtendedBuffer_Core_Buffer_InternalA_0;
extern uint32_t BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA_iSize;

void BSTArray_BSResource_ID_BSTSmallArrayHeapAllocator_36_DestructItems(uint32_t* object, uint32_t mode, uint32_t value);
void BSTSmallArrayHeapAllocatorCore_Deallocate(uint32_t* object);
void BSTArrayBase_dtor(uint32_t* state);

void atexit_BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA()
{
    if ((BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA & 0x80000000u) != 0 || BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA_ExtendedBuffer_Core_Buffer_InternalA_0 != 0)
    {
        BSTArray_BSResource_ID_BSTSmallArrayHeapAllocator_36_DestructItems(&BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA, 0, BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA_iSize);
        BSTSmallArrayHeapAllocatorCore_Deallocate(&BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA);
        BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA_iSize = 0;
    }
    BSTArrayBase_dtor(&BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA_iSize);
}
}   // namespace ns_atexit_BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA

// @f4 0x142bfcf70
namespace ns_atexit_PacketPool {
extern uint32_t PacketPool_2;
extern uint64_t PacketPool_ExtendedBuffer_Core_Buffer_InternalA_0;
extern uint32_t PacketPool_iSize;

void BSTArray_DestructItems_BSXAudio2DataSrc(uint32_t* object, uint32_t mode, uint32_t value);
void BSTSmallArrayHeapAllocatorCore_Deallocate(uint32_t* object);
void BSTArrayBase_dtor(uint32_t* state);

void atexit_PacketPool()
{
    if ((PacketPool_2 & 0x80000000u) != 0 || PacketPool_ExtendedBuffer_Core_Buffer_InternalA_0 != 0)
    {
        BSTArray_DestructItems_BSXAudio2DataSrc(&PacketPool_2, 0, PacketPool_iSize);
        BSTSmallArrayHeapAllocatorCore_Deallocate(&PacketPool_2);
        PacketPool_iSize = 0;
    }
    BSTArrayBase_dtor(&PacketPool_iSize);
}
}   // namespace ns_atexit_PacketPool

// @f4 0x142bfcfd0
namespace ns_atexit_TailReadMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TailReadMap_at_8;
void BSTScatterTableBase_dtor_BSXAudio2DataSrc(void *object);

void atexit_TailReadMap() { BSTScatterTableBase_dtor_BSXAudio2DataSrc(&TailReadMap_at_8); }
}   // namespace ns_atexit_TailReadMap
