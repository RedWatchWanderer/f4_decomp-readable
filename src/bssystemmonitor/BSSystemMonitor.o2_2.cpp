// Functions of bssystemmonitor/BSSystemMonitor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <new>

// @f4 0x142b503b0
namespace ns_init_Umbra_shrinkBoxMask_xy {
extern __m128i xmm_0000000000000000ffffffffffffffff;
extern __m128 Umbra_Transformer_frustumShrinkBox_data_5;

void init_Umbra_shrinkBoxMask_xy() {
  __m128i value = _mm_load_si128(&xmm_0000000000000000ffffffffffffffff);
  _mm_store_ps(reinterpret_cast<float *>(&Umbra_Transformer_frustumShrinkBox_data_5),
               _mm_castsi128_ps(value));
}
}   // namespace ns_init_Umbra_shrinkBoxMask_xy

// @f4 0x142b503c0
namespace ns_init_Umbra_edgeSetup_epsilon {
extern __m128 xmm_34000000340000003400000034000000;
extern __m128 Umbra_RasterizerImpl_edgeSetup_data_4;

// src: REASONED; Copies the static scalar value.
void init_Umbra_edgeSetup_epsilon() {
    Umbra_RasterizerImpl_edgeSetup_data_4 = xmm_34000000340000003400000034000000;
}
}   // namespace ns_init_Umbra_edgeSetup_epsilon

// @f4 0x142b503d0
namespace ns_init_Umbra_edgeSetup_minusHalf {
extern __m128 xmm_bf000000bf000000bf000000bf000000;
extern __m128 Umbra_RasterizerImpl_edgeSetup_data;

// src: REASONED; Copies the static scalar value.
void init_Umbra_edgeSetup_minusHalf() {
    Umbra_RasterizerImpl_edgeSetup_data = xmm_bf000000bf000000bf000000bf000000;
}
}   // namespace ns_init_Umbra_edgeSetup_minusHalf

// @f4 0x142b503e0
namespace ns_init_Umbra_edgeSetup_minus31_5 {
extern __m128 xmm_c1fc0000c1fc0000c1fc0000c1fc0000;
extern __m128 Umbra_RasterizerImpl_edgeSetup_data_2;

// src: REASONED; Copies the static scalar value.
void init_Umbra_edgeSetup_minus31_5() {
    Umbra_RasterizerImpl_edgeSetup_data_2 = xmm_c1fc0000c1fc0000c1fc0000c1fc0000;
}
}   // namespace ns_init_Umbra_edgeSetup_minus31_5

// @f4 0x142b503f0
namespace ns_init_Umbra_edgeSetup_oneThirtySecond {
extern __m128 xmm_3d0000003d0000003d0000003d000000;
extern __m128 Umbra_RasterizerImpl_edgeSetup_data_3;

// src: REASONED; Copies the static scalar value.
void init_Umbra_edgeSetup_oneThirtySecond() {
    Umbra_RasterizerImpl_edgeSetup_data_3 = xmm_3d0000003d0000003d0000003d000000;
}
}   // namespace ns_init_Umbra_edgeSetup_oneThirtySecond

// @f4 0x142b50400
namespace ns_init_Umbra_iterateTiles_four {
extern __m128 xmm_40800000408000004080000040800000;
extern __m128 Umbra_RasterizerImpl_iterateTiles_data;

// src: REASONED; Copies the static scalar value.
void init_Umbra_iterateTiles_four() {
    Umbra_RasterizerImpl_iterateTiles_data = xmm_40800000408000004080000040800000;
}
}   // namespace ns_init_Umbra_iterateTiles_four

// @f4 0x142b50410
namespace ns_init_Umbra_processTileBlocks_offsets {
extern __m128 xmm_40400000400000003f80000000000000;
extern __m128 Umbra_RasterizerImpl_processTileBlocks_data;

// src: REASONED; Copies the static scalar value.
void init_Umbra_processTileBlocks_offsets() {
    Umbra_RasterizerImpl_processTileBlocks_data = xmm_40400000400000003f80000000000000;
}
}   // namespace ns_init_Umbra_processTileBlocks_offsets

// @f4 0x142b50420
namespace ns_init_Umbra_rasterize_sixteen {
// Static initializer: copies the 16-byte vector constant xmm_41800000418000004180000041800000 into Umbra_RasterizerImpl_rasterize_data.

extern const __m128 xmm_41800000418000004180000041800000;
extern __m128 Umbra_RasterizerImpl_rasterize_data;

void init_Umbra_rasterize_sixteen()
{
	Umbra_RasterizerImpl_rasterize_data = xmm_41800000418000004180000041800000;
}
}   // namespace ns_init_Umbra_rasterize_sixteen

// @f4 0x142b50430
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSSystemMonitor {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSSystemMonitor;

void init_BSResource_StreamerTraits_MaxKeyValue_BSSystemMonitor()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSSystemMonitor);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSSystemMonitor

// @f4 0x142b50440
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSSystemMonitor_2 {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSSystemMonitor_2;

void init_BSResource_StreamerTraits_MaxKeyValue_BSSystemMonitor_2()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSSystemMonitor_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSSystemMonitor_2

// @f4 0x142b50450
namespace ns_init_DefaultVersionStringC {
class BSFixedString;

extern BSFixedString DefaultVersionStringC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_DefaultVersionStringC();

// src: The initializer's string literal supplies the name.
void InitializeNAFixedString()
{
    BSFixedString_ctor_char(&DefaultVersionStringC, "NA");
    atexit_atonexit(atexit_DefaultVersionStringC);
}
}   // namespace ns_init_DefaultVersionStringC

// @f4 0x142b50480
namespace ns_init_FrameCapturedEventSource {
struct ArrayStorage;
struct ArrayCount;

extern volatile uint64_t FrameCapturedEventSource;
extern volatile uint32_t FrameCapturedEventSource_mLock_uiLockCount;
extern ArrayStorage FrameCapturedEventSource_pSinksA_pBuffer;
extern ArrayCount FrameCapturedEventSource_pSinksA_iSize;
extern ArrayStorage FrameCapturedEventSource_pPendingRegistersA_pBuffer;
extern ArrayCount FrameCapturedEventSource_pPendingRegistersA_iSize;
extern ArrayStorage FrameCapturedEventSource_pPendingUnregistersA_pBuffer;
extern ArrayCount FrameCapturedEventSource_pPendingUnregistersA_iSize;
extern bool FrameCapturedEventSource_cNotifying;

ArrayStorage* BSTArrayHeapAllocator_ctor(ArrayStorage* storage);
ArrayCount* BSTArrayBase_ctor(ArrayCount* count);
void atexit_FrameCapturedEventSource();
int atexit_atonexit(void (*cleanup)());

void init_FrameCapturedEventSource()
{
    FrameCapturedEventSource_mLock_uiLockCount = 0;
    (void)FrameCapturedEventSource;
    BSTArrayHeapAllocator_ctor(&FrameCapturedEventSource_pSinksA_pBuffer);
    BSTArrayBase_ctor(&FrameCapturedEventSource_pSinksA_iSize);
    BSTArrayHeapAllocator_ctor(&FrameCapturedEventSource_pPendingRegistersA_pBuffer);
    BSTArrayBase_ctor(&FrameCapturedEventSource_pPendingRegistersA_iSize);
    BSTArrayHeapAllocator_ctor(&FrameCapturedEventSource_pPendingUnregistersA_pBuffer);
    BSTArrayBase_ctor(&FrameCapturedEventSource_pPendingUnregistersA_iSize);
    FrameCapturedEventSource_cNotifying = false;
    atexit_atonexit(atexit_FrameCapturedEventSource);
}
}   // namespace ns_init_FrameCapturedEventSource

// @f4 0x142b50550
namespace ns_init_MemOpsThreadNameC {
class BSFixedString;

extern BSFixedString MemOpsThreadNameC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_MemOpsThreadNameC();

// src: The initializer's string literal supplies the name.
void InitializeBSSysMonMemOpsFixedString()
{
    BSFixedString_ctor_char(&MemOpsThreadNameC, "BSSysMonMemOps");
    atexit_atonexit(atexit_MemOpsThreadNameC);
}
}   // namespace ns_init_MemOpsThreadNameC

// @f4 0x142b50580
namespace ns_init_SocketThreadNameC {
class BSFixedString;

extern BSFixedString SocketThreadNameC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_SocketThreadNameC();

// src: The initializer's string literal supplies the name.
void InitializeBSSysMonSocketFixedString()
{
    BSFixedString_ctor_char(&SocketThreadNameC, "BSSysMonSocket");
    atexit_atonexit(atexit_SocketThreadNameC);
}
}   // namespace ns_init_SocketThreadNameC

// @f4 0x142b505b0
namespace ns_init_TimerAS {
struct Timer
{
    __m128i start;
    float value10;
    float value14;
    uint64_t value18;
    uint64_t value20;
    uint64_t value28;
    __m128i stop;
    uint64_t value40;
};

extern Timer TimerAS;

// src: PC_PDB_2019 0x142b505b0
void init_TimerAS()
{
    TimerAS.value10 = 0.0f;
    TimerAS.value14 = 0.0f;
    TimerAS.value18 = 0;
    TimerAS.value20 = 0;
    TimerAS.value28 = 0;
    TimerAS.start = _mm_setzero_si128();
    TimerAS.stop = _mm_setzero_si128();
    TimerAS.value40 = 0;
}
}   // namespace ns_init_TimerAS
