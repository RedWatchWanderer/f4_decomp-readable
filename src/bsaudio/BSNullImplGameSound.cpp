// Functions of bsaudio/BSNullImplGameSound in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <atomic>
#include <intrin.h>
#include <emmintrin.h>
#include "NiPoint3.h"

// @f4 0x141af5210  bsaudio/BSNullImplGameSound.cpp:19
namespace ns_BSNullImplGameSound_ctor {
// BSGameSound::BSGameSound()
void BSGameSound_ctor(void* sound);

// Origin point the null sound reports as its position.
extern const NiPoint3 NiPoint3_ZERO;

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
    position(NiPoint3_ZERO)
{
}
}   // namespace ns_BSNullImplGameSound_ctor

// @f4 0x141af5270  bsaudio/BSNullImplGameSound.cpp:74
extern void BSGameSound_OpenResult(void* context, bool flag);
void BSNullImplGameSound_SyncOpen(void* context)
{
    BSGameSound_OpenResult(context, true);
}

// @f4 0x141af5280  bsaudio/BSNullImplGameSound.cpp:75
extern void BSGameSound_OpenResult(void* context, bool flag);
void BSNullImplGameSound_StartAsyncOpen(void* context)
{
    BSGameSound_OpenResult(context, true);
}

// @f4 0x141af5290  bsaudio/BSNullImplGameSound.cpp:76
class BSNullImplGameSound;

bool BSNullImplGameSound_TestAsyncOpenReady(const BSNullImplGameSound*)
{
    return true;
}

// @f4 0x141af52a0  bsaudio/BSNullImplGameSound.cpp:77
class BSNullImplGameSound;

bool BSNullImplGameSound_FinishAsyncOpen(const BSNullImplGameSound*)
{
    return true;
}

// @f4 0x141af52b0  bsaudio/BSNullImplGameSound.cpp:78
extern void BSGameSound_OpenResult(void* context, bool flag);
void BSNullImplGameSound_HandleExternalOpen(void* context)
{
    BSGameSound_OpenResult(context, true);
}

// @f4 0x141af52c0  bsaudio/BSNullImplGameSound.cpp:23
// src: PDB 1.10.155 name BSNullImplGameSound::Prepare.
struct Record
{
    unsigned __int64 field00, field08, field10, field18, field20, field28, field30, field38, field40, field48, field50, QueuedMessages_pHead, QueuedMessages_pTail, spSource, pCategory, pOutputModel, pEffectChain, uiLastPositionSetTime, field90;
    unsigned int uiStateFlags;
};

// src: reasoned - sets flag bit four and reports success.
bool BSNullImplGameSound_Prepare(Record* record)
{
    record->uiStateFlags |= 0x10;
    return true;
}

// @f4 0x141af52d0  bsaudio/BSNullImplGameSound.cpp:80
class BSNullImplGameSound;

void BSNullImplGameSound_UpdateEmitterPosition(BSNullImplGameSound*)
{
}

// @f4 0x141af52e0  bsaudio/BSNullImplGameSound.cpp:62
uint64_t BSGameSound_Update();

uint8_t BSNullImplGameSound_Update(uint64_t self)
{
    BSGameSound_Update();
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(self + 0x94);
    if ((value2 & (1u << 11)) == 0) {
        if ((value2 & (1u << 13)) == 0) {
            if ((value2 & (1u << 12)) == 0) {
                *reinterpret_cast<uint32_t*>(self + 0x98) = (*reinterpret_cast<const uint32_t*>(self + 0x98) & 0xffffff7fu);
                return 1;
            }
            return 1;
        }
        return 1;
    }
    return 1;
}

// @f4 0x141af5330  bsaudio/BSNullImplGameSound.cpp:86
class BSNullImplGameSound;

void BSNullImplGameSound_Seek(BSNullImplGameSound*)
{
}

// @f4 0x141af5340  bsaudio/BSNullImplGameSound.cpp:87
class BSNullImplGameSound;

void BSNullImplGameSound_WaitForSyncedSeek(BSNullImplGameSound*)
{
}

// @f4 0x141af5350  bsaudio/BSNullImplGameSound.cpp:88
class BSNullImplGameSound;

void BSNullImplGameSound_SeekForClone(BSNullImplGameSound*)
{
}

// @f4 0x141af5360  bsaudio/BSNullImplGameSound.cpp:89
class BSNullImplGameSound;

bool BSNullImplGameSound_IsSeeking(const BSNullImplGameSound*)
{
    return false;
}

// @f4 0x141af5370  bsaudio/BSNullImplGameSound.cpp:91
class BSNullImplGameSound;

int BSNullImplGameSound_GetCurrentPlaybackPosition(const BSNullImplGameSound*)
{
    return 0;
}

// @f4 0x141af5380  bsaudio/BSNullImplGameSound.cpp:30
struct Cls {
    uint8_t unk00[0x98];
    uint32_t uiStateFlags;
};

extern "C" void BSNullImplGameSound_PlayImpl(Cls* self)
{
    uint32_t v = self->uiStateFlags;
    v |= 0x80U;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    v &= ~0x200U;
    self->uiStateFlags = v;
}

// @f4 0x141af53a0  bsaudio/BSNullImplGameSound.cpp:37
// src: PDB 1.10.155 name BSNullImplGameSound::PauseImpl.
struct BSNullImplGameSound
{
    char reserved[0x98];
    unsigned int bits0to6 : 7;
    unsigned int bit7 : 1;
    unsigned int bit8 : 1;
    unsigned int bit9 : 1;
};

// description (ours): (bit 7 = 0, bit 9 = 1 in the flags dword at +0x98)
void BSNullImplGameSound_PauseImpl(BSNullImplGameSound* state)
{
    state->bit9 = 1;
    state->bit7 = 0;
}

// @f4 0x141af53c0  bsaudio/BSNullImplGameSound.cpp:44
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

// @f4 0x141af53e0  bsaudio/BSNullImplGameSound.cpp:50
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
    virtual void PlayImpl();
};


void BSNullImplGameSound_StartSyncedPlaybackImpl(Object* apArg1)
{
    apArg1->PlayImpl();
}

// @f4 0x141af53f0  bsaudio/BSNullImplGameSound.cpp:55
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
    virtual void StopImpl(bool flag);
};

// src: reasoned; vtable slot 20 with true. Name unknown.
void BSNullImplGameSound_StopSyncedPlaybackImpl(Voice* voice)
{
    voice->StopImpl(true);
}

// @f4 0x141af5410  bsaudio/BSNullImplGameSound.cpp:79
class BSNullImplGameSound;

void BSNullImplGameSound_SetVolumeImpl(BSNullImplGameSound*)
{
}

// @f4 0x141af5420  bsaudio/BSNullImplGameSound.cpp:83
class BSNullImplGameSound;

void BSNullImplGameSound_RecalcAttenuationCurveImpl(BSNullImplGameSound*)
{
}

// @f4 0x141af5430  bsaudio/BSNullImplGameSound.cpp:84
class BSNullImplGameSound;

void BSNullImplGameSound_DoApplyEffectChain(BSNullImplGameSound*)
{
}

// @f4 0x141af5440  bsaudio/BSNullImplGameSound.cpp:85
class BSNullImplGameSound;

void BSNullImplGameSound_DoApplyReverbIndex(BSNullImplGameSound*)
{
}

// @f4 0x141af5450  bsaudio/BSNullImplGameSound.cpp:81
// src: PDB 1.10.155 name BSNullImplGameSound::SetEmitterPositionImpl; description (ours): copies the observed fields in order.
void BSNullImplGameSound_SetEmitterPositionImpl(uint32_t* dest, const uint32_t* src) {
    dest[50] = src[0];
    dest[51] = src[1];
    dest[52] = src[2];
}

// @f4 0x141af5480  bsaudio/BSNullImplGameSound.cpp:82
// src: PDB 1.10.155 name BSNullImplGameSound::GetEmitterPositionImpl; description (ours): copies the observed fields in order.
void BSNullImplGameSound_GetEmitterPositionImpl(const uint32_t* src, uint32_t* dest) {
    NiPoint3* aPosition = reinterpret_cast<NiPoint3*>(dest);
    reinterpret_cast<uint32_t&>(aPosition->x) = src[50];
    reinterpret_cast<uint32_t&>(aPosition->y) = src[51];
    reinterpret_cast<uint32_t&>(aPosition->z) = src[52];
}

// @f4 0x141af54a0
void BSGameSound_dtor();

void BSNullImplGameSound_dtor(void)
{
    BSGameSound_dtor();
}

// @f4 0x141af54b0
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
