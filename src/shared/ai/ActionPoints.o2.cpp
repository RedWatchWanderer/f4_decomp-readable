// Functions of shared/ai/ActionPoints in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142a54d10
namespace ns_init_DEG_15_ActionPoints {
extern float DEG_1_ActionPoints;
extern float real_41700000;
extern float DEG_15_ActionPoints;

void init_DEG_15_ActionPoints()
{
	DEG_15_ActionPoints = real_41700000 * DEG_1_ActionPoints;
}
}   // namespace ns_init_DEG_15_ActionPoints

// @f4 0x142a54d30
namespace ns_init_DEG_1_ActionPoints {
extern float DEG_TO_RAD_ActionPoints;
extern float DEG_1_ActionPoints;

void init_DEG_1_ActionPoints()
{
    DEG_1_ActionPoints = DEG_TO_RAD_ActionPoints;
}
}   // namespace ns_init_DEG_1_ActionPoints

// @f4 0x142a54d50
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_ActionPoints {
extern unsigned char EmptyIdentifierSC_ActionPoints[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_ActionPoints()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_ActionPoints, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_ActionPoints

// @f4 0x142a55310
namespace ns_init_bhkConvert_fBS2HkScaleSC_ActionPoints {
extern float fHk2BSScaleSC_ActionPoints;
extern float fBS2HkScaleSC_ActionPoints;

float init_bhkConvert_fBS2HkScaleSC_ActionPoints()
{
    fBS2HkScaleSC_ActionPoints = 1.0f / fHk2BSScaleSC_ActionPoints;
    return 1.0f / fHk2BSScaleSC_ActionPoints;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_ActionPoints

// @f4 0x142a55330
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ActionPoints {
extern float DEG_15_ActionPoints;
extern float fMaxAngleToConsiderForwardC_ActionPoints;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_ActionPoints()
{
    fMaxAngleToConsiderForwardC_ActionPoints = DEG_15_ActionPoints;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ActionPoints

// @f4 0x142a55350
namespace ns_init_Movement_Constants_fSmallAngleS_ActionPoints {
extern float DEG_1_ActionPoints;
extern float fSmallAngleS_ActionPoints;

void init_Movement_Constants_fSmallAngleS_ActionPoints()
{
    fSmallAngleS_ActionPoints = DEG_1_ActionPoints;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_ActionPoints

// @f4 0x142a55370
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ActionPoints {
extern float DEG_1_ActionPoints;
extern float fSmallAngleSpeedS_ActionPoints;

void init_Movement_Constants_fSmallAngleSpeedS_ActionPoints()
{
    fSmallAngleSpeedS_ActionPoints = DEG_1_ActionPoints;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ActionPoints

// @f4 0x142a55390
namespace ns_init_bhkConvert_vBS2HkScaleSC_ActionPoints {
extern float fBS2HkScaleSC_ActionPoints;
extern float vBS2HkScaleSC_ActionPoints;
extern float vBS2HkScaleSC_m128_f32_1_ActionPoints;
extern float vBS2HkScaleSC_m128_f32_2_ActionPoints;

void init_bhkConvert_vBS2HkScaleSC_ActionPoints()
{
	vBS2HkScaleSC_ActionPoints = fBS2HkScaleSC_ActionPoints;
	vBS2HkScaleSC_m128_f32_1_ActionPoints = fBS2HkScaleSC_ActionPoints;
	vBS2HkScaleSC_m128_f32_2_ActionPoints = fBS2HkScaleSC_ActionPoints;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_ActionPoints

// @f4 0x142a553c0
namespace ns_init_bhkConvert_vHk2BSScaleSC_ActionPoints {
extern float fHk2BSScaleSC_ActionPoints;
extern float vHk2BSScaleSC_ActionPoints;
extern float vHk2BSScaleSC_m128_f32_1_ActionPoints;
extern float vHk2BSScaleSC_m128_f32_2_ActionPoints;

void init_bhkConvert_vHk2BSScaleSC_ActionPoints()
{
	vHk2BSScaleSC_ActionPoints = fHk2BSScaleSC_ActionPoints;
	vHk2BSScaleSC_m128_f32_1_ActionPoints = fHk2BSScaleSC_ActionPoints;
	vHk2BSScaleSC_m128_f32_2_ActionPoints = fHk2BSScaleSC_ActionPoints;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_ActionPoints

// @f4 0x142bb7b10
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActionPoints {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActionPoints()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActionPoints
