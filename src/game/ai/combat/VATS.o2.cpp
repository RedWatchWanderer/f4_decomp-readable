// Functions of game/ai/combat/VATS in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x142ab6260
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_VATS {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_VATS();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_VATS() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_VATS);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_VATS

// @f4 0x142ab6290
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_VATS {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_VATS()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_VATS

// @f4 0x142ab62a0
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_VATS {
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_VATS

// @f4 0x142ab62f0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_VATS {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_VATS();

void init_BSResource_StreamerTraits_MaxKeyValue_VATS()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_VATS);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_VATS

// @f4 0x142ab6300
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_VATS_2 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_VATS_2();

void init_BSResource_StreamerTraits_MaxKeyValue_VATS_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_VATS_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_VATS_2

// @f4 0x142ab6310
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_VATS_3 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_VATS_3();

void init_BSResource_StreamerTraits_MaxKeyValue_VATS_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_VATS_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_VATS_3

// @f4 0x142ab6320
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_VATS_4 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_VATS_4();

void init_BSResource_StreamerTraits_MaxKeyValue_VATS_4()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_VATS_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_VATS_4

// @f4 0x142ab6330
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_VATS_5 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_VATS_5();

void init_BSResource_StreamerTraits_MaxKeyValue_VATS_5()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_VATS_5);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_VATS_5

// @f4 0x142ab6340
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_VATS_6 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_VATS_6();

void init_BSResource_StreamerTraits_MaxKeyValue_VATS_6()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_VATS_6);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_VATS_6

// @f4 0x142ab6350
namespace ns_init_BSAttachTechniques_AttachTechniqueM_VATS {
void atexit_atonexit(void (*)());
void atexit_BSAttachTechniques_AttachTechniqueM_VATS();

void init_BSAttachTechniques_AttachTechniqueM_VATS()
{
    atexit_atonexit(atexit_BSAttachTechniques_AttachTechniqueM_VATS);
}
}   // namespace ns_init_BSAttachTechniques_AttachTechniqueM_VATS

// @f4 0x142ab6360
namespace ns_init_VATSUtils_CameraContext {
extern bool VATSUtils_CameraContext_bPlayCameraZoomSounds;
extern bool VATSUtils_CameraContext_bCalculateHitFrame;
extern void* VATSUtils_CameraContext_spCameraCommand_pPtr;
extern void* VATSUtils_CameraContext_spPreviousCommand_pPtr;
extern float NiPoint3_ZERO_2;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float real_bf800000;
extern void* VATSUtils_CameraContext_pCamera;
extern uint64_t VATSUtils_CameraContext_fDollyPercentage;
extern uint16_t VATSUtils_CameraContext_bDollyToNewPos;
extern float VATSUtils_CameraContext_DollyStartingPos_x;
extern float VATSUtils_CameraContext_DollyStartingPos_y;
extern float VATSUtils_CameraContext_DollyStartingPos_z;
extern float VATSUtils_CameraContext_fDollyStartTime;
extern __m128 xmm_000000000000000000000000bf800000;
extern __m128 VATSUtils_CameraContext_fDynamicCamCutTime;
extern void* VATSUtils_CameraContext_pImagespaceMod;
extern uint64_t VATSUtils_CameraContext_fCameraTimer;
extern uint32_t VATSUtils_CameraContext_fDynamicCamOutroTime;
extern float real_7f7fffff;
extern float VATSUtils_CameraContext_fNextHitFrameSec;
extern uint64_t VATSUtils_CameraContext_pCameraPath;
extern uint64_t VATSUtils_CameraContext_pCameraList;
extern uint32_t VATSUtils_CameraContext_bAdvanceCameraShot;
extern bool VATSUtils_CameraContext_bCameraPathFinished;
extern uint32_t VATSUtils_CameraContext_eCameraAction;
extern void* VATSUtils_CameraContext_pTransitionImagespaceMod;

void UIUtils_PlayMenuSound_char(const char* text);
void BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(void* object);
void BGSCameraShot_FreeCamera(void* object);
void ImageSpaceModifierInstance_Stop(void* object);
void atexit_VATSUtils_CameraContext();
void atexit_atonexit(void (*callback)());

// Resets the VATS camera state: plays the camera-out sound if needed, releases the held objects and
// restores the default values, then registers the exit handler.
void init_VATSUtils_CameraContext()
{
    if (VATSUtils_CameraContext_bPlayCameraZoomSounds) {
        VATSUtils_CameraContext_bPlayCameraZoomSounds = false;
        UIUtils_PlayMenuSound_char("UIVATSCameraOut");
    }

    void* object = VATSUtils_CameraContext_spCameraCommand_pPtr;
    VATSUtils_CameraContext_bCalculateHitFrame = false;
    if (object) {
        VATSUtils_CameraContext_spCameraCommand_pPtr = 0;
        BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(object);
    }

    object = VATSUtils_CameraContext_spPreviousCommand_pPtr;
    if (object) {
        VATSUtils_CameraContext_spPreviousCommand_pPtr = 0;
        BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(object);
    }

    void* camera = VATSUtils_CameraContext_pCamera;
    VATSUtils_CameraContext_fDollyPercentage = 0;
    VATSUtils_CameraContext_bDollyToNewPos = 0;
    VATSUtils_CameraContext_DollyStartingPos_x = NiPoint3_ZERO_2;
    VATSUtils_CameraContext_DollyStartingPos_y = NiPoint3_ZERO_y;
    VATSUtils_CameraContext_DollyStartingPos_z = NiPoint3_ZERO_z;
    VATSUtils_CameraContext_fDollyStartTime = real_bf800000;
    if (camera) {
        BGSCameraShot_FreeCamera(camera);
    }

    VATSUtils_CameraContext_fDynamicCamCutTime = xmm_000000000000000000000000bf800000;
    object = VATSUtils_CameraContext_pImagespaceMod;
    VATSUtils_CameraContext_pCamera = 0;
    VATSUtils_CameraContext_fCameraTimer = 0;
    VATSUtils_CameraContext_fDynamicCamOutroTime = 0;
    VATSUtils_CameraContext_fNextHitFrameSec = real_7f7fffff;
    VATSUtils_CameraContext_pCameraPath = 0;
    VATSUtils_CameraContext_pCameraList = 0;
    VATSUtils_CameraContext_bAdvanceCameraShot = 0;
    VATSUtils_CameraContext_bCameraPathFinished = true;
    VATSUtils_CameraContext_eCameraAction = 0;
    if (object) {
        ImageSpaceModifierInstance_Stop(object);
    }

    object = VATSUtils_CameraContext_pTransitionImagespaceMod;
    VATSUtils_CameraContext_pImagespaceMod = 0;
    if (object) {
        ImageSpaceModifierInstance_Stop(object);
    }
    VATSUtils_CameraContext_pTransitionImagespaceMod = 0;
    atexit_atonexit(atexit_VATSUtils_CameraContext);
}
}   // namespace ns_init_VATSUtils_CameraContext

// @f4 0x142ab64b0
namespace ns_init_DEG_15_VATS {
extern float DEG_1_VATS;
extern float DEG_15_VATS;

// Derives one global setting from another at startup.
void init_DEG_15_VATS()
{
    DEG_15_VATS = DEG_1_VATS * 15.0f;
}
}   // namespace ns_init_DEG_15_VATS

// @f4 0x142ab64d0
namespace ns_init_DEG_1_VATS {
extern float DEG_TO_RAD_VATS;
extern float DEG_1_VATS;

void init_DEG_1_VATS()
{
    DEG_1_VATS = DEG_TO_RAD_VATS;
}
}   // namespace ns_init_DEG_1_VATS

// @f4 0x142ab64f0
namespace ns_init_VATSUtils_DeferredPathHelper {
void atexit_atonexit(void (*)());
void atexit_VATSUtils_DeferredPathHelper();

void init_VATSUtils_DeferredPathHelper()
{
    atexit_atonexit(atexit_VATSUtils_DeferredPathHelper);
}
}   // namespace ns_init_VATSUtils_DeferredPathHelper

// @f4 0x142ab6500
namespace ns_init_VATSUtils_DeferredPathLoc {
extern float NiPoint3_INFINITY_POINT3;
extern float NiPoint3_INFINITY_POINT3_y;
extern float NiPoint3_INFINITY_POINT3_z;
extern float VATSUtils_DeferredPathLoc;
extern float VATSUtils_DeferredPathLoc_y;
extern float VATSUtils_DeferredPathLoc_z;

void init_VATSUtils_DeferredPathLoc()
{
    VATSUtils_DeferredPathLoc = NiPoint3_INFINITY_POINT3;
    VATSUtils_DeferredPathLoc_y = NiPoint3_INFINITY_POINT3_y;
    VATSUtils_DeferredPathLoc_z = NiPoint3_INFINITY_POINT3_z;
}
}   // namespace ns_init_VATSUtils_DeferredPathLoc

// @f4 0x142ab6540
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_VATS {
extern unsigned char EmptyIdentifierSC_VATS[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_VATS()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_VATS, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_VATS

// @f4 0x142ab6550
namespace ns_init_VATSFillCrit {
class BSFixedString;

extern BSFixedString VATSFillCrit_2;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_VATSFillCrit();

// src: The initializer's string literal supplies the name.
void InitializeVATSFillCritFixedString()
{
    BSFixedString_ctor_char(&VATSFillCrit_2, "VATSFillCrit");
    atexit_atonexit(atexit_VATSFillCrit);
}
}   // namespace ns_init_VATSFillCrit

// @f4 0x142ab68e0
namespace ns_init_bhkConvert_fBS2HkScaleSC_VATS {
extern float fHk2BSScaleSC_VATS;
extern float fBS2HkScaleSC_VATS;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_VATS()
{
    fBS2HkScaleSC_VATS = 1.0f / fHk2BSScaleSC_VATS;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_VATS

// @f4 0x142ab6900
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_VATS {
extern float DEG_15_VATS;
extern float fMaxAngleToConsiderForwardC_VATS;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_VATS()
{
    fMaxAngleToConsiderForwardC_VATS = DEG_15_VATS;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_VATS

// @f4 0x142ab6920
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_VATS {
extern float DEG_15_VATS;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_VATS;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_VATS()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_VATS = DEG_15_VATS;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_VATS

// @f4 0x142ab6940
namespace ns_init_Movement_Constants_fSmallAngleS_VATS {
extern float DEG_1_VATS;
extern float fSmallAngleS_VATS;

void init_Movement_Constants_fSmallAngleS_VATS()
{
    fSmallAngleS_VATS = DEG_1_VATS;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_VATS

// @f4 0x142ab6960
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_VATS {
extern float DEG_1_VATS;
extern float fSmallAngleSpeedS_VATS;

void init_Movement_Constants_fSmallAngleSpeedS_VATS()
{
    fSmallAngleSpeedS_VATS = DEG_1_VATS;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_VATS
