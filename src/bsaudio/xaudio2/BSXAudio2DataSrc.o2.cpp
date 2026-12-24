// Functions of bsaudio/xaudio2/BSXAudio2DataSrc in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <string.h>
#include <windows.h>

// @f4 0x142aec0a0
namespace ns_init_BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA {
struct GlobalObject;
extern GlobalObject BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA_iSize;
void BSTArrayBase_ctor(GlobalObject* object);
void atexit_BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA()
{
    BSTArrayBase_ctor(&BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA_iSize);
    return atexit_atonexit(atexit_BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA);
}
}   // namespace ns_init_BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA

// @f4 0x142aec0c0
namespace ns_init_BSXAudio2DataSrc_WavExt {
extern "C" {
extern const char string_87[];           // ".wav"
extern const unsigned char BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_36_vftable[];  // allocator functor vftable
extern unsigned BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA;
extern unsigned __int64 BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA_ExtendedBuffer_Core_Buffer_InternalA_0;
extern unsigned char BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA_iSize[];
extern unsigned BSXAudio2DataSrc_WavExt;
extern unsigned BSXAudio2DataSrc_WavExt_AudID_uiExt;
extern unsigned BSXAudio2DataSrc_WavExt_AudID_uiDir;
void BSResource_ID_ctor_char(void* id, const char* extension);  // BSResource::ID::ID
unsigned int BSTArrayBase_AddUninitialized(void* array, void* functor, unsigned int capacity, unsigned int itemSize);  // BSTArrayBase::AddUninitialized
}

// The 31-bit allocation size and the internal-buffer flag.  // src: PDB 1.10.155
struct SmallArrayCore {
    unsigned uiAllocSize : 31;
    unsigned uiUsingInternalBuffer : 1;
};

// The allocator callback passed to AddUninitialized.  // src: PDB 1.10.155
struct AllocatorFunctor {
    const unsigned char* vftable;
    void* allocator;

    explicit AllocatorFunctor(void* a) : vftable(BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_36_vftable), allocator(a) {}
};

// A resource ID is three 32-bit values.  // src: PDB 1.10.155
struct ResourceId {
    unsigned uiFile;
    unsigned uiExt;
    unsigned uiDir;
};

// dynamic initializer for 'BSXAudio2DataSrc::WavExt'  // src: PC_PDB_2019 0x142aec0c0
void init_BSXAudio2DataSrc_WavExt()
{
    BSResource_ID_ctor_char(&BSXAudio2DataSrc_WavExt, string_87);

    const SmallArrayCore& core = *(const SmallArrayCore*)&BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA;
    AllocatorFunctor functor(&BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA);
    unsigned int index = BSTArrayBase_AddUninitialized(
        (void*)BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA_iSize, &functor, core.uiAllocSize, sizeof(ResourceId));

    if (index != 0xFFFFFFFFu) {
        void* buffer = (void*)&BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA_ExtendedBuffer_Core_Buffer_InternalA_0;
        if (!core.uiUsingInternalBuffer)
            buffer = *(void**)&BSAudioDataSrc_BSXAudio2DataSrc_PlatformExtensionsA_ExtendedBuffer_Core_Buffer_InternalA_0;
        unsigned int* entry = (unsigned int*)buffer + (unsigned __int64)index * 3;
        if (entry != nullptr) {
            entry[0] = BSXAudio2DataSrc_WavExt;
            entry[1] = BSXAudio2DataSrc_WavExt_AudID_uiExt;
            entry[2] = BSXAudio2DataSrc_WavExt_AudID_uiDir;
        }
    }
}
}   // namespace ns_init_BSXAudio2DataSrc_WavExt

// @f4 0x142aec170
namespace ns_init_PacketLock {
extern uint32_t PacketLock_uiLockCount;

void init_PacketLock()
{
    PacketLock_uiLockCount = 0;
}
}   // namespace ns_init_PacketLock

// @f4 0x142aec180
namespace ns_init_PacketPool {
struct GlobalObject;
extern GlobalObject PacketPool_iSize;
void BSTArrayBase_ctor(GlobalObject* object);
void atexit_PacketPool();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_PacketPool()
{
    BSTArrayBase_ctor(&PacketPool_iSize);
    return atexit_atonexit(atexit_PacketPool);
}
}   // namespace ns_init_PacketPool

// @f4 0x142aec1a0
namespace ns_init_TailReadMap {
void atexit_TailReadMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_TailReadMap()
{
    atexit_atonexit(atexit_TailReadMap);
}
}   // namespace ns_init_TailReadMap

// @f4 0x142aec1b0
namespace ns_init_TailReadMapLock {
extern uint32_t TailReadMapLock_uiLockCount;

void init_TailReadMapLock()
{
    TailReadMapLock_uiLockCount = 0;
}
}   // namespace ns_init_TailReadMapLock
