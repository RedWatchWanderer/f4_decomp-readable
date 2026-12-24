// Functions of bsaudio/BSNullImplGameSound in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <atomic>
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x141af5210
namespace ns_BSNullImplGameSound_ctor {
// BSGameSound::BSGameSound()
void BSGameSound_ctor(void* sound);

class NiPoint3
{
public:
    NiPoint3(const NiPoint3& src) : x(src.x), y(src.y), z(src.z) {}

    float x;
    float y;
    float z;
};

// Origin point the null sound reports as its position.
extern const NiPoint3 NiPoint3_ZERO_2;

// The real constructor (called below) installs BSGameSound's own vtable.
class __declspec(novtable) BSGameSound
{
public:
    BSGameSound() { BSGameSound_ctor(this); }
    virtual ~BSGameSound();

    uint8_t unk08[0xC8 - 0x08];
};

// src: RTTI (BSNullImplGameSound vtable)
class BSNullImplGameSound : public BSGameSound
{
public:
    BSNullImplGameSound();
    virtual ~BSNullImplGameSound();

    NiPoint3 position;  // C8
};

BSNullImplGameSound::BSNullImplGameSound() :
    position(NiPoint3_ZERO_2)
{
}
}   // namespace ns_BSNullImplGameSound_ctor

// @f4 0x141af5270
namespace ns_BSNullImplGameSound_SyncOpen {
extern void BSGameSound_OpenResult(void* context, bool flag);
void BSNullImplGameSound_SyncOpen(void* context)
{
    BSGameSound_OpenResult(context, true);
}
}   // namespace ns_BSNullImplGameSound_SyncOpen

// @f4 0x141af5280
namespace ns_BSNullImplGameSound_StartAsyncOpen {
extern void BSGameSound_OpenResult(void* context, bool flag);
void BSNullImplGameSound_StartAsyncOpen(void* context)
{
    BSGameSound_OpenResult(context, true);
}
}   // namespace ns_BSNullImplGameSound_StartAsyncOpen

// @f4 0x141af5290
namespace ns_BSNullImplGameSound_TestAsyncOpenReady {
class BSNullImplGameSound;

bool BSNullImplGameSound_TestAsyncOpenReady(const BSNullImplGameSound*)
{
    return true;
}
}   // namespace ns_BSNullImplGameSound_TestAsyncOpenReady

// @f4 0x141af52a0
namespace ns_BSNullImplGameSound_FinishAsyncOpen {
class BSNullImplGameSound;

bool BSNullImplGameSound_FinishAsyncOpen(const BSNullImplGameSound*)
{
    return true;
}
}   // namespace ns_BSNullImplGameSound_FinishAsyncOpen

// @f4 0x141af52b0
namespace ns_BSNullImplGameSound_HandleExternalOpen {
extern void BSGameSound_OpenResult(void* context, bool flag);
void BSNullImplGameSound_HandleExternalOpen(void* context)
{
    BSGameSound_OpenResult(context, true);
}
}   // namespace ns_BSNullImplGameSound_HandleExternalOpen

// @f4 0x141af52c0
namespace ns_BSNullImplGameSound_Prepare {
struct Record
{
    unsigned __int64 field00, field08, field10, field18, field20, field28, field30, field38, field40, field48, field50, field58, field60, field68, field70, field78, field80, field88, field90;
    unsigned int flags;
};

// src: reasoned - sets flag bit four and reports success.
bool SetFourthFlagAndSucceed(Record* record)
{
    record->flags |= 0x10;
    return true;
}
}   // namespace ns_BSNullImplGameSound_Prepare

// @f4 0x141af52d0
namespace ns_BSNullImplGameSound_UpdateEmitterPosition {
class BSNullImplGameSound;

void BSNullImplGameSound_UpdateEmitterPosition(BSNullImplGameSound*)
{
}
}   // namespace ns_BSNullImplGameSound_UpdateEmitterPosition

// @f4 0x141af52e0
namespace ns_BSNullImplGameSound_Update {
uint64_t BSGameSound_Update();

uint8_t BSNullImplGameSound_Update(uint64_t arg1)
{
    BSGameSound_Update();
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x94);
    if (!((value2 & (1u << 11)) != 0)) {
        if (!((value2 & (1u << 13)) != 0)) {
            if (!((value2 & (1u << 12)) != 0)) {
                *reinterpret_cast<uint32_t*>(arg1 + 0x98) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x98) & 0xffffff7fu);
                return 1;
            }
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace ns_BSNullImplGameSound_Update

// @f4 0x141af5330
namespace ns_BSNullImplGameSound_Seek {
class BSNullImplGameSound;

void BSNullImplGameSound_Seek(BSNullImplGameSound*)
{
}
}   // namespace ns_BSNullImplGameSound_Seek

// @f4 0x141af5340
namespace ns_BSNullImplGameSound_WaitForSyncedSeek {
class BSNullImplGameSound;

void BSNullImplGameSound_WaitForSyncedSeek(BSNullImplGameSound*)
{
}
}   // namespace ns_BSNullImplGameSound_WaitForSyncedSeek

// @f4 0x141af5350
namespace ns_BSNullImplGameSound_SeekForClone {
class BSNullImplGameSound;

void BSNullImplGameSound_SeekForClone(BSNullImplGameSound*)
{
}
}   // namespace ns_BSNullImplGameSound_SeekForClone

// @f4 0x141af5360
namespace ns_BSNullImplGameSound_IsSeeking {
class BSNullImplGameSound;

bool BSNullImplGameSound_IsSeeking(const BSNullImplGameSound*)
{
    return false;
}
}   // namespace ns_BSNullImplGameSound_IsSeeking

// @f4 0x141af5370
namespace ns_BSNullImplGameSound_GetCurrentPlaybackPosition {
class BSNullImplGameSound;

int BSNullImplGameSound_GetCurrentPlaybackPosition(const BSNullImplGameSound*)
{
    return 0;
}
}   // namespace ns_BSNullImplGameSound_GetCurrentPlaybackPosition

// @f4 0x141af5380
namespace ns_BSNullImplGameSound_PlayImpl {
struct Cls {
    uint8_t unk00[0x98];
    uint32_t flags;
};

extern "C" void BSNullImplGameSound_PlayImpl(Cls* self)
{
    uint32_t v = self->flags;
    v = v | 0x80U;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    v = v & ~0x200U;
    self->flags = v;
}
}   // namespace ns_BSNullImplGameSound_PlayImpl

// @f4 0x141af53a0
namespace ns_BSNullImplGameSound_PauseImpl {
struct StateBits
{
    char reserved[0x98];
    unsigned int bits0to6 : 7;
    unsigned int bit7 : 1;
    unsigned int bit8 : 1;
    unsigned int bit9 : 1;
};

// src: reasoned name (bit 7 = 0, bit 9 = 1 in the flags dword at +0x98)
void ClearFlag7SetFlag9(StateBits* state)
{
    state->bit9 = 1;
    state->bit7 = 0;
}
}   // namespace ns_BSNullImplGameSound_PauseImpl

// @f4 0x141af53c0
namespace ns_BSNullImplGameSound_StopImpl {
// An object whose 32-bit flag word sits at +0x98 (the fields before it are not known here).
struct FlagHolder
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	void* unk58;
	void* unk60;
	void* unk68;
	void* unk70;
	void* unk78;
	void* unk80;
	void* unk88;
	void* unk90;
	unsigned int m_flags;  // 98

	void BSNullImplGameSound_StopImpl();
};

// Clears flag bits 7 and 9.
void FlagHolder::BSNullImplGameSound_StopImpl()
{
	m_flags &= ~0x280u;
}
}   // namespace ns_BSNullImplGameSound_StopImpl

// @f4 0x141af53e0
namespace ns_BSNullImplGameSound_StartSyncedPlaybackImpl {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
};


void BSNullImplGameSound_StartSyncedPlaybackImpl(Object* apArg1)
{
    apArg1->vf18();
}
}   // namespace ns_BSNullImplGameSound_StartSyncedPlaybackImpl

// @f4 0x141af53f0
namespace ns_BSNullImplGameSound_StopSyncedPlaybackImpl {
class Voice {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20(bool flag);
};

// src: reasoned; vtable slot 20 with true. Name unknown.
void BSNullImplGameSound_StopSyncedPlaybackImpl(Voice* voice)
{
    voice->Slot20(true);
}
}   // namespace ns_BSNullImplGameSound_StopSyncedPlaybackImpl

// @f4 0x141af5410
namespace ns_BSNullImplGameSound_SetVolumeImpl {
class BSNullImplGameSound;

void BSNullImplGameSound_SetVolumeImpl(BSNullImplGameSound*)
{
}
}   // namespace ns_BSNullImplGameSound_SetVolumeImpl

// @f4 0x141af5420
namespace ns_BSNullImplGameSound_RecalcAttenuationCurveImpl {
class BSNullImplGameSound;

void BSNullImplGameSound_RecalcAttenuationCurveImpl(BSNullImplGameSound*)
{
}
}   // namespace ns_BSNullImplGameSound_RecalcAttenuationCurveImpl

// @f4 0x141af5430
namespace ns_BSNullImplGameSound_DoApplyEffectChain {
class BSNullImplGameSound;

void BSNullImplGameSound_DoApplyEffectChain(BSNullImplGameSound*)
{
}
}   // namespace ns_BSNullImplGameSound_DoApplyEffectChain

// @f4 0x141af5440
namespace ns_BSNullImplGameSound_DoApplyReverbIndex {
class BSNullImplGameSound;

void BSNullImplGameSound_DoApplyReverbIndex(BSNullImplGameSound*)
{
}
}   // namespace ns_BSNullImplGameSound_DoApplyReverbIndex

// @f4 0x141af5450
namespace ns_BSNullImplGameSound_SetEmitterPositionImpl {
// src: REASONED copies the observed fields in order.
void CopyDword0ToC8And4ToCCAnd8ToD0(uint32_t* dest, const uint32_t* src) {
    dest[50] = src[0];
    dest[51] = src[1];
    dest[52] = src[2];
}
}   // namespace ns_BSNullImplGameSound_SetEmitterPositionImpl

// @f4 0x141af5480
namespace ns_BSNullImplGameSound_GetEmitterPositionImpl {
// src: REASONED copies the observed fields in order.
void CopyDwordC8To0AndCCTo4AndD0To8(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[50];
    dest[1] = src[51];
    dest[2] = src[52];
}
}   // namespace ns_BSNullImplGameSound_GetEmitterPositionImpl

// @f4 0x141af54a0
namespace ns_BSNullImplGameSound_dtor {
void BSGameSound_dtor();

void BSNullImplGameSound_dtor(void)
{
    BSGameSound_dtor();
    return;
}
}   // namespace ns_BSNullImplGameSound_dtor

// @f4 0x141af54b0
namespace ns_BSNullImplGameSound_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSGameSound_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSNullImplGameSound_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSGameSound_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSNullImplGameSound_scalar_deleting_dtor
