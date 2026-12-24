// Functions of bshavok/bhkVisualDebugger in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <stdint.h>

// @f4 0x141dc92b0
namespace ns_bhkVisualDebugger_KillSDM {
// Does nothing (an empty override or callback).
void bhkVisualDebugger_KillSDM()
{
}
}   // namespace ns_bhkVisualDebugger_KillSDM

// @f4 0x141dc92c0
namespace ns_bhkVisualDebugger_AddWorld {
// Does nothing (an empty override or callback).
void bhkVisualDebugger_AddWorld()
{
}
}   // namespace ns_bhkVisualDebugger_AddWorld

// @f4 0x141dc92d0
namespace ns_bhkVisualDebugger_RemoveWorld {
// Does nothing (an empty override or callback).
void bhkVisualDebugger_RemoveWorld()
{
}
}   // namespace ns_bhkVisualDebugger_RemoveWorld

// @f4 0x141dc92e0
namespace ns_bhkVisualDebugger_Step {
// Does nothing (an empty override or callback).
void bhkVisualDebugger_Step()
{
}
}   // namespace ns_bhkVisualDebugger_Step

// @f4 0x141dc92f0
namespace ns_bhkVisualDebugger_SetObjectColor {
extern __declspec(thread) volatile int etMemContextS_2;

// src: reasoned; touches the thread-local value (reads it and writes it back). Name unknown.
void bhkVisualDebugger_SetObjectColor()
{
    etMemContextS_2 = etMemContextS_2;
}
}   // namespace ns_bhkVisualDebugger_SetObjectColor

// @f4 0x141dc9320
namespace ns_bhkVisualDebugger_UpdateCamera {
// Does nothing (an empty override or callback).
void bhkVisualDebugger_UpdateCamera()
{
}
}   // namespace ns_bhkVisualDebugger_UpdateCamera

// @f4 0x141dc9330
namespace ns_bhkVisualDebugger_CaptureMovie {
// Does nothing (an empty override or callback).
void bhkVisualDebugger_CaptureMovie()
{
}
}   // namespace ns_bhkVisualDebugger_CaptureMovie

// @f4 0x141dc9340
namespace ns_bhkVisualDebugger_EndCurrentCapture {
// Does nothing (an empty override or callback).
void bhkVisualDebugger_EndCurrentCapture()
{
}
}   // namespace ns_bhkVisualDebugger_EndCurrentCapture

// @f4 0x141dc9350
namespace ns_bhkVisualDebugger_SetPortNumber {
// Does nothing (an empty override or callback).
void bhkVisualDebugger_SetPortNumber()
{
}
}   // namespace ns_bhkVisualDebugger_SetPortNumber

// @f4 0x141dc9360
namespace ns_bhkVisualDebugger_QPortNumber {
// Always returns -1.
int32_t bhkVisualDebugger_QPortNumber()
{
    return -1;
}
}   // namespace ns_bhkVisualDebugger_QPortNumber

// @f4 0x141dc9370
namespace ns_bhkVisualDebugger_SetColorQuery {
extern void* pColorQuery;

void bhkVisualDebugger_SetColorQuery(void* rcx)
{
    pColorQuery = rcx;
}
}   // namespace ns_bhkVisualDebugger_SetColorQuery

// @f4 0x141dc9380
namespace ns_bhkVisualDebugger_QIsActive {
// Always false (a trivial override).
bool bhkVisualDebugger_QIsActive()
{
    return false;
}
}   // namespace ns_bhkVisualDebugger_QIsActive

// @f4 0x141dc9390
namespace ns_bhkVisualDebugger_QShowDisabledAsserts {
// Always false (a trivial override).
bool bhkVisualDebugger_QShowDisabledAsserts()
{
    return false;
}
}   // namespace ns_bhkVisualDebugger_QShowDisabledAsserts

// @f4 0x141dc93a0
namespace ns_bhkVisualDebugger_DrawFootIKGeometry {
// Does nothing (an empty override or callback).
void bhkVisualDebugger_DrawFootIKGeometry()
{
}
}   // namespace ns_bhkVisualDebugger_DrawFootIKGeometry

// @f4 0x141dc93b0
namespace ns_bhkVisualDebugger_SetDebugDisplayNode {
void bhkVisualDebugger_SetDebugDisplayNode()
{
}
}   // namespace ns_bhkVisualDebugger_SetDebugDisplayNode

// @f4 0x141dc93c0
namespace ns_bhkVisualDebugger_UpdateDebugDisplay {
// Does nothing (an empty override or callback).
void bhkVisualDebugger_UpdateDebugDisplay()
{
}
}   // namespace ns_bhkVisualDebugger_UpdateDebugDisplay

// @f4 0x141dc93d0
namespace ns_bhkVisualDebugger_RefreshBody {
// Does nothing (an empty override or callback).
void bhkVisualDebugger_RefreshBody()
{
}
}   // namespace ns_bhkVisualDebugger_RefreshBody

// @f4 0x141dc93e0
namespace ns_bhkVisualDebugger_ToggleLocalProcess {
// Does nothing (an empty override or callback).
void bhkVisualDebugger_ToggleLocalProcess()
{
}
}   // namespace ns_bhkVisualDebugger_ToggleLocalProcess

// @f4 0x141dc93f0
namespace ns_bhkVisualDebugger_AddThread {
// Does nothing (an empty override or callback).
void bhkVisualDebugger_AddThread()
{
}
}   // namespace ns_bhkVisualDebugger_AddThread

// @f4 0x141dc9400
namespace ns_bhkVisualDebugger_RemoveThread {
// Does nothing (an empty override or callback).
void bhkVisualDebugger_RemoveThread()
{
}
}   // namespace ns_bhkVisualDebugger_RemoveThread

// @f4 0x141dc9410
namespace ns_UpdateDebugColor {
// Does nothing (an empty override or callback).
void UpdateDebugColor_void()
{
}
}   // namespace ns_UpdateDebugColor

// @f4 0x141dc9770
namespace ns_GetLocalShapeViewer {
class Node
{
public:
    virtual void Dummy();
    virtual int GetId();
};

struct Result
{
    char pad[0x10];
    Node node;
};

extern Node** LocalProcessA;
extern int LocalProcessA_m_size;
extern void* hkSingleton_hkProcessFactory_s_instance;

int hkProcessFactory_getProcessId(void* table, const char* name);

extern const char string_1985[];  // "NP Shapes (All)"
extern const char string_1554[];  // "NP Shapes"

inline bool HasShapeId(int i, const char* name)
{
    Node* node = LocalProcessA[i];
    int id = hkProcessFactory_getProcessId(hkSingleton_hkProcessFactory_s_instance, name);
    return node->GetId() == id;
}

Result* GetLocalShapeViewer()
{
    Result* result = 0;
    int i = 0;
    do
    {
        if (i >= LocalProcessA_m_size)
            break;
        if (HasShapeId(i, string_1985) || HasShapeId(i, string_1554))
        {
            Node* n = LocalProcessA[i];
            result = n ? (Result*)((char*)n - 0x10) : 0;
        }
        ++i;
    } while (!result);
    return result;
}
}   // namespace ns_GetLocalShapeViewer

// @f4 0x141dc9850
namespace ns_lambda_c9146813_operator_call {
struct Target {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual void Unused33();
    virtual void Unused34();
    virtual void Unused35();
    virtual void Unused36();
    virtual void Unused37();
    virtual void Unused38();
    virtual void Unused39();
    virtual void Unused40();
    virtual void Unused41();
    virtual void Unused42();
    virtual void Unused43();
    virtual void Unused44();
    virtual void Unused45();
    virtual void Unused46();
    virtual void Unused47();
    virtual void Unused48();
    virtual void Unused49();
    virtual void Unused50();
    virtual void Unused51();
    virtual void Unused52();
    virtual void Unused53();
    virtual void Unused54();
    virtual void Unused55();
    virtual void Unused56();
    virtual void Unused57();
    virtual void Apply(void* value, bool flag);
};

// Applies the value the second holder points to on the target the first holder points to (its virtual function 58,
// flag set); returns 1.
uint32_t lambda_c9146813_operator_call(Target** target, void** value)
{
    (*target)->Apply(*value, true);
    return 1;
}
}   // namespace ns_lambda_c9146813_operator_call
