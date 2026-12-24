// Functions of shared/havok/HavokStream in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>

// @f4 0x1429d93f0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HavokStream {
struct HandleTarget;

struct HandleEntry
{
    HandleTarget* target;
    uint32_t generation;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HavokStream();
int atexit_atonexit(void (*cleanup)());

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HavokStream()
{
    int remaining = 0x1fffff;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject;
    do
    {
        entry->target = 0;
        ++entry;
    } while (--remaining >= 0);
    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HavokStream);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HavokStream

// @f4 0x1429d9420
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_HavokStream {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_HavokStream(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_HavokStream

// @f4 0x1429d9430
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_HavokStream {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_HavokStream;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_HavokStream(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_HavokStream);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_HavokStream

// @f4 0x1429d9440
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_HavokStream_2 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_HavokStream_2;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_HavokStream_2(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_HavokStream_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_HavokStream_2

// @f4 0x1429d9450
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_HavokStream_3 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_HavokStream_3;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_HavokStream_3(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_HavokStream_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_HavokStream_3

// @f4 0x1429d9460
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_HavokStream_4 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_HavokStream_4;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_HavokStream_4(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_HavokStream_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_HavokStream_4

// @f4 0x1429d9470
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_HavokStream_5 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_HavokStream_5;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_HavokStream_5(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_HavokStream_5);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_HavokStream_5

// @f4 0x1429d9480
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_HavokStream_6 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_HavokStream_6;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_HavokStream_6(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_HavokStream_6);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_HavokStream_6

// @f4 0x1429d9490
namespace ns_init_DEG_15_HavokStream {
extern float DEG_1_HavokStream;
extern float real_41700000;
extern float DEG_15_HavokStream;

void init_DEG_15_HavokStream()
{
	DEG_15_HavokStream = real_41700000 * DEG_1_HavokStream;
}
}   // namespace ns_init_DEG_15_HavokStream

// @f4 0x1429d94b0
namespace ns_init_DEG_1_HavokStream {
extern float DEG_TO_RAD_HavokStream;
extern float DEG_1_HavokStream;

void init_DEG_1_HavokStream()
{
    DEG_1_HavokStream = DEG_TO_RAD_HavokStream;
}
}   // namespace ns_init_DEG_1_HavokStream

// @f4 0x1429d94d0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_HavokStream {
extern unsigned char EmptyIdentifierSC_HavokStream[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_HavokStream()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_HavokStream, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_HavokStream

// @f4 0x1429d9540
namespace ns_init_bhkConvert_fBS2HkScaleSC_HavokStream {
extern float fHk2BSScaleSC_HavokStream;
extern float fBS2HkScaleSC_HavokStream;

float init_bhkConvert_fBS2HkScaleSC_HavokStream()
{
    fBS2HkScaleSC_HavokStream = 1.0f / fHk2BSScaleSC_HavokStream;
    return 1.0f / fHk2BSScaleSC_HavokStream;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_HavokStream

// @f4 0x1429d9560
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_HavokStream {
extern float DEG_15_HavokStream;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_HavokStream;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_HavokStream()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_HavokStream = DEG_15_HavokStream;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_HavokStream

// @f4 0x1429d9580
namespace ns_init_bhkConvert_vBS2HkScaleSC_HavokStream {
extern float fBS2HkScaleSC_HavokStream;
extern float vBS2HkScaleSC_HavokStream;
extern float vBS2HkScaleSC_m128_f32_1_HavokStream;
extern float vBS2HkScaleSC_m128_f32_2_HavokStream;

void init_bhkConvert_vBS2HkScaleSC_HavokStream()
{
	vBS2HkScaleSC_HavokStream = fBS2HkScaleSC_HavokStream;
	vBS2HkScaleSC_m128_f32_1_HavokStream = fBS2HkScaleSC_HavokStream;
	vBS2HkScaleSC_m128_f32_2_HavokStream = fBS2HkScaleSC_HavokStream;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_HavokStream

// @f4 0x1429d95b0
namespace ns_init_bhkConvert_vHk2BSScaleSC_HavokStream {
extern float fHk2BSScaleSC_HavokStream;
extern float vHk2BSScaleSC_HavokStream;
extern float vHk2BSScaleSC_m128_f32_1_HavokStream;
extern float vHk2BSScaleSC_m128_f32_2_HavokStream;

void init_bhkConvert_vHk2BSScaleSC_HavokStream()
{
	vHk2BSScaleSC_HavokStream = fHk2BSScaleSC_HavokStream;
	vHk2BSScaleSC_m128_f32_1_HavokStream = fHk2BSScaleSC_HavokStream;
	vHk2BSScaleSC_m128_f32_2_HavokStream = fHk2BSScaleSC_HavokStream;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_HavokStream
