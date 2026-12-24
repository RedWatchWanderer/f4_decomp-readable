// Functions of game/interface/menus/WorkbenchMenuBase in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstring>
#include "BSTArray.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include <intrin.h>

// @f4 0x142a8d810
namespace ns_init_DEG_15_WorkbenchMenuBase {
extern float DEG_1_WorkbenchMenuBase;
extern float DEG_15_WorkbenchMenuBase;

// Derives one global setting from another at startup.
void init_DEG_15_WorkbenchMenuBase()
{
    DEG_15_WorkbenchMenuBase = DEG_1_WorkbenchMenuBase * 15.0f;
}
}   // namespace ns_init_DEG_15_WorkbenchMenuBase

// @f4 0x142a8d830
namespace ns_init_DEG_1_WorkbenchMenuBase {
extern float DEG_TO_RAD_WorkbenchMenuBase;
extern float DEG_1_WorkbenchMenuBase;

void init_DEG_1_WorkbenchMenuBase()
{
    DEG_1_WorkbenchMenuBase = DEG_TO_RAD_WorkbenchMenuBase;
}
}   // namespace ns_init_DEG_1_WorkbenchMenuBase

// @f4 0x142a8d850
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_WorkbenchMenuBase {
extern unsigned char EmptyIdentifierSC_WorkbenchMenuBase[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_WorkbenchMenuBase()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_WorkbenchMenuBase, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_WorkbenchMenuBase

// @f4 0x142a8d860
namespace ns_init_bhkConvert_fBS2HkScaleSC_WorkbenchMenuBase {
extern float fHk2BSScaleSC_WorkbenchMenuBase;
extern float fBS2HkScaleSC_WorkbenchMenuBase;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_WorkbenchMenuBase()
{
    fBS2HkScaleSC_WorkbenchMenuBase = 1.0f / fHk2BSScaleSC_WorkbenchMenuBase;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_WorkbenchMenuBase

// @f4 0x142a8d9d0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_WorkbenchMenuBase {
extern float DEG_15_WorkbenchMenuBase;
extern float fMaxAngleToConsiderForwardC_WorkbenchMenuBase;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_WorkbenchMenuBase()
{
    fMaxAngleToConsiderForwardC_WorkbenchMenuBase = DEG_15_WorkbenchMenuBase;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_WorkbenchMenuBase

// @f4 0x142a8d9f0
namespace ns_init_Movement_Constants_fSmallAngleS_WorkbenchMenuBase {
extern float DEG_1_WorkbenchMenuBase;
extern float fSmallAngleS_WorkbenchMenuBase;

void init_Movement_Constants_fSmallAngleS_WorkbenchMenuBase()
{
    fSmallAngleS_WorkbenchMenuBase = DEG_1_WorkbenchMenuBase;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_WorkbenchMenuBase

// @f4 0x142a8da10
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_WorkbenchMenuBase {
extern float DEG_1_WorkbenchMenuBase;
extern float fSmallAngleSpeedS_WorkbenchMenuBase;

void init_Movement_Constants_fSmallAngleSpeedS_WorkbenchMenuBase()
{
    fSmallAngleSpeedS_WorkbenchMenuBase = DEG_1_WorkbenchMenuBase;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_WorkbenchMenuBase

// @f4 0x142a8daa0
namespace ns_init_strWorkbenchItem3D {
class BSFixedString;

extern BSFixedString strWorkbenchItem3D_WorkbenchMenuBase;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_strWorkbenchItem3D();

// src: The initializer's string literal supplies the name.
void InitializeWorkbenchItem3DFixedString()
{
    BSFixedString_ctor_char(&strWorkbenchItem3D_WorkbenchMenuBase, "WorkbenchItem3D");
    atexit_atonexit(atexit_strWorkbenchItem3D);
}
}   // namespace ns_init_strWorkbenchItem3D

// @f4 0x142a8db30
namespace ns_init_bhkConvert_vBS2HkScaleSC_WorkbenchMenuBase {
extern float fBS2HkScaleSC_WorkbenchMenuBase;
extern float vBS2HkScaleSC_WorkbenchMenuBase;
extern float vBS2HkScaleSC_m128_f32_1_WorkbenchMenuBase;
extern float vBS2HkScaleSC_m128_f32_2_WorkbenchMenuBase;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_WorkbenchMenuBase()
{
    vBS2HkScaleSC_WorkbenchMenuBase = fBS2HkScaleSC_WorkbenchMenuBase;
    vBS2HkScaleSC_m128_f32_1_WorkbenchMenuBase = fBS2HkScaleSC_WorkbenchMenuBase;
    vBS2HkScaleSC_m128_f32_2_WorkbenchMenuBase = fBS2HkScaleSC_WorkbenchMenuBase;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_WorkbenchMenuBase

// @f4 0x142a8db60
namespace ns_init_bhkConvert_vHk2BSScaleSC_WorkbenchMenuBase {
extern float fHk2BSScaleSC_WorkbenchMenuBase;
extern float vHk2BSScaleSC_WorkbenchMenuBase;
extern float vHk2BSScaleSC_m128_f32_1_WorkbenchMenuBase;
extern float vHk2BSScaleSC_m128_f32_2_WorkbenchMenuBase;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_WorkbenchMenuBase()
{
    vHk2BSScaleSC_WorkbenchMenuBase = fHk2BSScaleSC_WorkbenchMenuBase;
    vHk2BSScaleSC_m128_f32_1_WorkbenchMenuBase = fHk2BSScaleSC_WorkbenchMenuBase;
    vHk2BSScaleSC_m128_f32_2_WorkbenchMenuBase = fHk2BSScaleSC_WorkbenchMenuBase;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_WorkbenchMenuBase

// @f4 0x142bd1b60
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_WorkbenchMenuBase {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_3[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_3;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_WorkbenchMenuBase

// @f4 0x142bd1c30
namespace ns_atexit_InterfaceStrings_QRobotModMenu_RobotModMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char InterfaceStrings_QRobotModMenu_RobotModMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QRobotModMenu_RobotModMenuStr() { BSFixedString_dtor(&InterfaceStrings_QRobotModMenu_RobotModMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QRobotModMenu_RobotModMenuStr

// @f4 0x142bd1d40
namespace ns_atexit_strWorkbenchItem3D {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strWorkbenchItem3D_WorkbenchMenuBase;
void BSFixedString_dtor(void *object);

void atexit_strWorkbenchItem3D() { BSFixedString_dtor(&strWorkbenchItem3D_WorkbenchMenuBase); }
}   // namespace ns_atexit_strWorkbenchItem3D
