// Functions of game/interface/menus/BookMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x142ac6480
namespace ns_init_BookMenu_BookLoc {
extern float NiPoint3_ZERO_2;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float BookMenu_BookLoc;
extern float BookMenu_BookLoc_y;
extern float BookMenu_BookLoc_z;

void init_BookMenu_BookLoc()
{
    BookMenu_BookLoc = NiPoint3_ZERO_2;
    BookMenu_BookLoc_y = NiPoint3_ZERO_y;
    BookMenu_BookLoc_z = NiPoint3_ZERO_z;
}
}   // namespace ns_init_BookMenu_BookLoc

// @f4 0x142ac64c0
namespace ns_init_BookMenu_BookRot {
struct Matrix3 {
    __m128 rows[3];
};
extern Matrix3 NiMatrix3_ZERO;
extern Matrix3 BookMenu_BookRot;

// Copies the 3x4 matrix at 0x145c08e40 into 0x145adb1f0.
void init_BookMenu_BookRot()
{
    BookMenu_BookRot = NiMatrix3_ZERO;
}
}   // namespace ns_init_BookMenu_BookRot

// @f4 0x142ac64f0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BookMenu {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BookMenu();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BookMenu() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BookMenu);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BookMenu

// @f4 0x142ac6520
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BookMenu {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BookMenu()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BookMenu

// @f4 0x142ac6530
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_BookMenu {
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
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_BookMenu

// @f4 0x142ac6580
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BookMenu {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BookMenu();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BookMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BookMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BookMenu

// @f4 0x142ac6590
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BookMenu_2 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BookMenu_2();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BookMenu_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BookMenu_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BookMenu_2

// @f4 0x142ac65a0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BookMenu_3 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BookMenu_3();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BookMenu_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BookMenu_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BookMenu_3

// @f4 0x142ac65b0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BookMenu_4 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BookMenu_4();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BookMenu_4()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BookMenu_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BookMenu_4

// @f4 0x142ac65c0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BookMenu_5 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BookMenu_5();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BookMenu_5()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BookMenu_5);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BookMenu_5

// @f4 0x142ac65d0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BookMenu_6 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BookMenu_6();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BookMenu_6()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BookMenu_6);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BookMenu_6

// @f4 0x142ac65e0
namespace ns_init_BookMenu_spBookREFR {
void atexit_BookMenu_spBookREFR();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BookMenu_spBookREFR()
{
    atexit_atonexit(atexit_BookMenu_spBookREFR);
}
}   // namespace ns_init_BookMenu_spBookREFR

// @f4 0x142ac65f0
namespace ns_init_BookMenu_strBookText {
void atexit_BookMenu_strBookText();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BookMenu_strBookText()
{
    atexit_atonexit(atexit_BookMenu_strBookText);
}
}   // namespace ns_init_BookMenu_strBookText

// @f4 0x142ac6600
namespace ns_init_BookMovement {
extern unsigned char BookMovement_2[];
void LocationRotationInterpolator_ctor(void*);

void init_BookMovement()
{
    LocationRotationInterpolator_ctor(BookMovement_2);
}
}   // namespace ns_init_BookMovement

// @f4 0x142ac6610
namespace ns_init_DEG_15_BookMenu {
extern float DEG_1_BookMenu;
extern float real_41700000;
extern float DEG_15_BookMenu;

void init_DEG_15_BookMenu()
{
	DEG_15_BookMenu = real_41700000 * DEG_1_BookMenu;
}
}   // namespace ns_init_DEG_15_BookMenu

// @f4 0x142ac6630
namespace ns_init_DEG_1_BookMenu {
extern float DEG_TO_RAD_BookMenu;
extern float DEG_1_BookMenu;

void init_DEG_1_BookMenu()
{
    DEG_1_BookMenu = DEG_TO_RAD_BookMenu;
}
}   // namespace ns_init_DEG_1_BookMenu

// @f4 0x142ac6650
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BookMenu {
extern unsigned char EmptyIdentifierSC_BookMenu[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BookMenu()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BookMenu, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BookMenu

// @f4 0x142ac6660
namespace ns_init_bhkConvert_fBS2HkScaleSC_BookMenu {
extern float fHk2BSScaleSC_BookMenu;
extern float fBS2HkScaleSC_BookMenu;

float init_bhkConvert_fBS2HkScaleSC_BookMenu()
{
    fBS2HkScaleSC_BookMenu = 1.0f / fHk2BSScaleSC_BookMenu;
    return 1.0f / fHk2BSScaleSC_BookMenu;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BookMenu

// @f4 0x142ac6d10
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BookMenu {
extern float DEG_15_BookMenu;
extern float fMaxAngleToConsiderForwardC_BookMenu;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BookMenu()
{
    fMaxAngleToConsiderForwardC_BookMenu = DEG_15_BookMenu;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BookMenu

// @f4 0x142ac6da0
namespace ns_init_Movement_Constants_fSmallAngleS_BookMenu {
extern float DEG_1_BookMenu;
extern float fSmallAngleS_BookMenu;

void init_Movement_Constants_fSmallAngleS_BookMenu()
{
    fSmallAngleS_BookMenu = DEG_1_BookMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BookMenu

// @f4 0x142ac6dc0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BookMenu {
extern float DEG_1_BookMenu;
extern float fSmallAngleSpeedS_BookMenu;

void init_Movement_Constants_fSmallAngleSpeedS_BookMenu()
{
    fSmallAngleSpeedS_BookMenu = DEG_1_BookMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BookMenu

// @f4 0x142ac6de0
namespace ns_init_g_BookMenuFactory {
extern void* BSTSingletonSDMBase_pinstanceS_26;
extern char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
void* UI_ctor(const char* registry);
uint64_t UI_RegisterMenu(void* manager, const char* name, void* callback, int flags);
void TMenuFactory_BookMenu_g_pBookMenuNameA_CreateMenu();

uint64_t init_g_BookMenuFactory()
{
    if (!BSTSingletonSDMBase_pinstanceS_26)
    {
        BSTSingletonSDMBase_pinstanceS_26 = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    }

    return UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_26, "BookMenu", (void*)&TMenuFactory_BookMenu_g_pBookMenuNameA_CreateMenu, 0);
}
}   // namespace ns_init_g_BookMenuFactory

// @f4 0x142ac6e20
namespace ns_init_strClose {
class BSFixedString;

extern BSFixedString strClose;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_strClose();
extern int atexit_atonexit(void (*cleanup)());

void init_strClose()
{
    BSFixedString_ctor_char(&strClose, "Close");
    atexit_atonexit(atexit_strClose);
}
}   // namespace ns_init_strClose

// @f4 0x142ac6e50
namespace ns_init_strNext {
class BSFixedString;

extern BSFixedString strNext_BookMenu;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_strNext();
extern int atexit_atonexit(void (*cleanup)());

void init_strNext()
{
    BSFixedString_ctor_char(&strNext_BookMenu, "PageForward");
    atexit_atonexit(atexit_strNext);
}
}   // namespace ns_init_strNext

// @f4 0x142ac6e80
namespace ns_init_strOpen {
class BSFixedString;

extern BSFixedString strOpen;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_strOpen();
extern int atexit_atonexit(void (*cleanup)());

void init_strOpen()
{
    BSFixedString_ctor_char(&strOpen, "Open");
    atexit_atonexit(atexit_strOpen);
}
}   // namespace ns_init_strOpen

// @f4 0x142ac6eb0
namespace ns_init_strPageFlipping {
class BSFixedString;

extern BSFixedString strPageFlipping_BookMenu;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_strPageFlipping();
extern int atexit_atonexit(void (*cleanup)());

void init_strPageFlipping()
{
    BSFixedString_ctor_char(&strPageFlipping_BookMenu, "bPageFlipping");
    atexit_atonexit(atexit_strPageFlipping);
}
}   // namespace ns_init_strPageFlipping

// @f4 0x142ac6ee0
namespace ns_init_strPrevious {
class BSFixedString;

extern BSFixedString strPrevious_BookMenu;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_strPrevious();
extern int atexit_atonexit(void (*cleanup)());

void init_strPrevious()
{
    BSFixedString_ctor_char(&strPrevious_BookMenu, "PageBack");
    atexit_atonexit(atexit_strPrevious);
}
}   // namespace ns_init_strPrevious

// @f4 0x142ac6f10
namespace ns_init_bhkConvert_vBS2HkScaleSC_BookMenu {
extern float fBS2HkScaleSC_BookMenu;
extern float vBS2HkScaleSC_BookMenu;
extern float vBS2HkScaleSC_m128_f32_1_BookMenu;
extern float vBS2HkScaleSC_m128_f32_2_BookMenu;

void init_bhkConvert_vBS2HkScaleSC_BookMenu()
{
	vBS2HkScaleSC_BookMenu = fBS2HkScaleSC_BookMenu;
	vBS2HkScaleSC_m128_f32_1_BookMenu = fBS2HkScaleSC_BookMenu;
	vBS2HkScaleSC_m128_f32_2_BookMenu = fBS2HkScaleSC_BookMenu;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BookMenu

// @f4 0x142ac6f40
namespace ns_init_bhkConvert_vHk2BSScaleSC_BookMenu {
extern float fHk2BSScaleSC_BookMenu;
extern float vHk2BSScaleSC_BookMenu;
extern float vHk2BSScaleSC_m128_f32_1_BookMenu;
extern float vHk2BSScaleSC_m128_f32_2_BookMenu;

void init_bhkConvert_vHk2BSScaleSC_BookMenu()
{
	vHk2BSScaleSC_BookMenu = fHk2BSScaleSC_BookMenu;
	vHk2BSScaleSC_m128_f32_1_BookMenu = fHk2BSScaleSC_BookMenu;
	vHk2BSScaleSC_m128_f32_2_BookMenu = fHk2BSScaleSC_BookMenu;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BookMenu
