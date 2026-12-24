// Functions of game/misc/BGSMessageBox in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"
#include <string.h>
#include <stdlib.h>
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x142a9b040
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_BGSMessageBox {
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
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_BGSMessageBox

// @f4 0x142a9b090
namespace ns_init_BGSGameWarningsHandler_GWSInstance {
void atexit_BGSGameWarningsHandler_GWSInstance();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object BGSGameWarningsHandler_GWSInstance is statically initialised with the BGSGameWarningsHandler::GameWarningsSink vtable)
// Registers the exit-time destructor of that BGSGameWarningsHandler::GameWarningsSink object.
int RegisterExitDestructor_BGSGameWarningsHandler_GameWarningsSink()
{
    return atexit_atonexit(atexit_BGSGameWarningsHandler_GWSInstance);
}
}   // namespace ns_init_BGSGameWarningsHandler_GWSInstance

// @f4 0x142bd7540
namespace ns_atexit_BGSGameWarningsHandler_GWSInstance {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_BSCoreMessage_Event_vftable;
extern void* BGSGameWarningsHandler_GWSInstance;

void atexit_BGSGameWarningsHandler_GWSInstance()
{
    BGSGameWarningsHandler_GWSInstance = &BSTEventSink_BSCoreMessage_Event_vftable;
}
}   // namespace ns_atexit_BGSGameWarningsHandler_GWSInstance
