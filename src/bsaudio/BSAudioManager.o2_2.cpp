// Functions of bsaudio/BSAudioManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"

// @f4 0x142bfcb50
namespace ns_atexit_CallBackMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CallBackMap_at_8;
void BSTScatterTableBase_dtor_BSAudioManager_4(void *object);

void atexit_CallBackMap() { BSTScatterTableBase_dtor_BSAudioManager_4(&CallBackMap_at_8); }
}   // namespace ns_atexit_CallBackMap

// @f4 0x142bfcb60
namespace ns_atexit_CategoryChangeCrossfadeM {
extern unsigned char CategoryChangeCrossfadeM_at_8[];
void BSTScatterTableBase_KillTable_BSAudioManager(void*, void (*)(), unsigned char);
void BSTScatterTableKernel_dtor_BSAudioManager(void*);
void BSTScatterTableKernel_NoOpFunctor_BSAudioManager();

void atexit_CategoryChangeCrossfadeM()
{
    BSTScatterTableBase_KillTable_BSAudioManager(CategoryChangeCrossfadeM_at_8, BSTScatterTableKernel_NoOpFunctor_BSAudioManager, 1);
    BSTScatterTableKernel_dtor_BSAudioManager(CategoryChangeCrossfadeM_at_8);
}
}   // namespace ns_atexit_CategoryChangeCrossfadeM

// @f4 0x142bfcb90
namespace ns_atexit_CategoryFadeMap {
extern unsigned char CategoryFadeMap_at_8[];
void BSTScatterTableBase_KillTable_BSAudioManager_4(void*, void (*)(), unsigned char);
void BSTScatterTableKernel_dtor_BSAudioManager_5(void*);
void BSTScatterTableKernel_NoOpFunctor_BSAudioManager_4();

void atexit_CategoryFadeMap()
{
    BSTScatterTableBase_KillTable_BSAudioManager_4(CategoryFadeMap_at_8, BSTScatterTableKernel_NoOpFunctor_BSAudioManager_4, 1);
    BSTScatterTableKernel_dtor_BSAudioManager_5(CategoryFadeMap_at_8);
}
}   // namespace ns_atexit_CategoryFadeMap

// @f4 0x142bfcbc0
namespace ns_atexit_DeferredMessages {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DeferredMessages;
void SoundMessageList_dtor(void *object);

void atexit_DeferredMessages() { SoundMessageList_dtor(&DeferredMessages); }
}   // namespace ns_atexit_DeferredMessages

// @f4 0x142bfcbd0
namespace ns_atexit_MasterVolumeChangedEventSource {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MasterVolumeChangedEventSource;
void BSTEventSource_BSAudioUtil_MasterVolumeChangedEvent_dtor(void *object);

void atexit_MasterVolumeChangedEventSource() { BSTEventSource_BSAudioUtil_MasterVolumeChangedEvent_dtor(&MasterVolumeChangedEventSource); }
}   // namespace ns_atexit_MasterVolumeChangedEventSource

// @f4 0x142bfcbe0
namespace ns_atexit_NullAudioPlatform {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char NullAudioPlatform;
void BSAudio_dtor(void *object);

void atexit_NullAudioPlatform() { BSAudio_dtor(&NullAudioPlatform); }
}   // namespace ns_atexit_NullAudioPlatform

// @f4 0x142bfcc80
namespace ns_atexit_PendingIOA {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PendingIOA;
void BSTArray_PendingAudioIO_BSTArrayHeapAllocator_dtor(void *object);

void atexit_PendingIOA() { BSTArray_PendingAudioIO_BSTArrayHeapAllocator_dtor(&PendingIOA); }
}   // namespace ns_atexit_PendingIOA

// @f4 0x142bfcc90
namespace ns_atexit_SyncedSeeksM {
extern unsigned char SyncedSeeksM_at_8[];
void BSTScatterTableBase_KillTable_BSAudioManager_2(void*, void (*)(), unsigned char);
void BSTScatterTableKernel_dtor_BSAudioManager_2(void*);
void BSTScatterTableKernel_NoOpFunctor_BSAudioManager_2();

void atexit_SyncedSeeksM()
{
    BSTScatterTableBase_KillTable_BSAudioManager_2(SyncedSeeksM_at_8, BSTScatterTableKernel_NoOpFunctor_BSAudioManager_2, 1);
    BSTScatterTableKernel_dtor_BSAudioManager_2(SyncedSeeksM_at_8);
}
}   // namespace ns_atexit_SyncedSeeksM

// @f4 0x142bfccc0
namespace ns_atexit_VolumeFadeMap {
extern unsigned char VolumeFadeMap_at_8[];
void BSTScatterTableBase_KillTable_BSAudioManager_3(void*, void (*)(), unsigned char);
void BSTScatterTableKernel_dtor_BSAudioManager_3(void*);
void BSTScatterTableKernel_NoOpFunctor_BSAudioManager_3();

void atexit_VolumeFadeMap()
{
    BSTScatterTableBase_KillTable_BSAudioManager_3(VolumeFadeMap_at_8, BSTScatterTableKernel_NoOpFunctor_BSAudioManager_3, 1);
    BSTScatterTableKernel_dtor_BSAudioManager_3(VolumeFadeMap_at_8);
}
}   // namespace ns_atexit_VolumeFadeMap

// @f4 0x142bfccf0
namespace ns_atexit_BSTSingletonImplicit_instance_BSAudioManager {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char instance_at_8_BSAudioManager;
void BSTScatterTableBase_dtor_BSAudioManager_9(void *object);

void atexit_BSTSingletonImplicit_instance_BSAudioManager() { BSTScatterTableBase_dtor_BSAudioManager_9(&instance_at_8_BSAudioManager); }
}   // namespace ns_atexit_BSTSingletonImplicit_instance_BSAudioManager
