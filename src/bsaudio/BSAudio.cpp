// Functions of bsaudio/BSAudio in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include <intrin.h>
#include "NiPoint3.h"
#include "types/BSAudioListener.h"

// @f4 0x141aee3d0  bsaudio/BSAudio.cpp:35
namespace ns_BSAudio_dtor {
// src: RTTI
class BSAudio
{
public:
    BSAudio() {}
    virtual ~BSAudio();

    void BSAudio_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void BSAudio::BSAudio_dtor()
{
    this->BSAudio::BSAudio();
}
}   // namespace ns_BSAudio_dtor

// @f4 0x141aee3f0  bsaudio/BSAudio.cpp:39
struct Record
{
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    unsigned char unk08;
    unsigned char unk09;
    unsigned char unk0a;
    unsigned char unk0b;
    unsigned char unk0c;
    unsigned char unk0d;
    unsigned char unk0e;
    unsigned char unk0f;
    unsigned char unk10;
    unsigned char unk11;
    unsigned char unk12;
    unsigned char unk13;
    unsigned char bInitialized;
};
bool BSAudio_Init(Record* record)
{
    record->bInitialized = 0x1u;
    return true;
}

// @f4 0x141aee400  bsaudio/BSAudio.cpp:46
struct UnkObject {
    uint64_t unk00;
    uint64_t pListener;
    uint32_t uiOutputChannels;
    uint8_t bInitialized;
};

void BSAudio_Shutdown(UnkObject* self) {
    self->bInitialized = 0;
}

// @f4 0x141aee410  bsaudio/BSAudio.cpp:52
namespace ns_BSAudio_GetListenerPosition {
extern NiPoint3 NiPoint3_INFINITY_POINT3;

// The part's member at +0x8.  src: PDB 1.10.155 (name)
struct BSAudioListener {
    char unknown000[0x8];
    NiPoint3 ListenerPosition;
};

// An object with an optional part at +0x8.  src: PDB 1.10.155 (name)
struct BSAudio {
    char unknown000[0x8];
    BSAudioListener* pListener;

    NiPoint3* BSAudio_GetListenerPosition() const;
};

// The part's member, or the default when there is no part.
NiPoint3* BSAudio::BSAudio_GetListenerPosition() const
{
    return pListener ? &pListener->ListenerPosition : &NiPoint3_INFINITY_POINT3;
}
}   // namespace ns_BSAudio_GetListenerPosition

// @f4 0x141aee430  bsaudio/BSAudio.cpp:59
namespace ns_BSAudio_GetListenerFront {
extern NiPoint3 NiPoint3_UNIT_X;


// An object with an optional part at +0x8.  src: PDB 1.10.155 (name)
struct BSAudio {
    char unknown000[0x8];
    BSAudioListener* pListener;

    NiPoint3* BSAudio_GetListenerFront() const;
};

// The part's member, or the default when there is no part.
NiPoint3* BSAudio::BSAudio_GetListenerFront() const
{
    return pListener ? &pListener->FrontOrientation : &NiPoint3_UNIT_X;
}
}   // namespace ns_BSAudio_GetListenerFront

// @f4 0x141aee450  bsaudio/BSAudio.cpp:66
struct Data
{
    char pad00[0x20];
    char payload[0x8];          // 0x20
};

struct Holder
{
    void* unknown00;
    Data* pListener;       // 0x08
};

extern char NiPoint3_UNIT_Z;      // empty default

// The holder's payload, or the shared empty default when it has no data.
void* BSAudio_GetListenerTop(Holder* holder)
{
    return holder->pListener ? holder->pListener->payload : (void*)&NiPoint3_UNIT_Z;
}

// @f4 0x141aee470  bsaudio/BSAudio.cpp:71
class BSNullImplAudio;

void BSAudio_ApplyReverbType(BSNullImplAudio*)
{
}

// @f4 0x141aee480  bsaudio/BSAudio.cpp:72
class BSNullImplAudio;

void BSAudio_SetSpeedOfSound(BSNullImplAudio*)
{
}

// @f4 0x141aee490  bsaudio/BSAudio.cpp:73
class BSNullImplAudio;

void BSAudio_PostGameSoundUpdates(BSNullImplAudio*)
{
}

// @f4 0x141aee4a0  bsaudio/BSAudio.cpp:74
class BSNullImplAudio;

void BSAudio_GetDeviceInfo(BSNullImplAudio*)
{
}

// @f4 0x141aee4b0  bsaudio/BSAudio.cpp:31
struct Object
{
	void** pVtable;
	unsigned __int64 pListener;
	unsigned int uiOutputChannels;
	unsigned char bInitialized;
};
extern void* BSAudio_vftable[];

Object* BSAudio_ctor(Object* apThis)
{
	apThis->pVtable = BSAudio_vftable;
	apThis->pListener = 0;
	apThis->uiOutputChannels = 0;
	apThis->bInitialized = 0;
	return apThis;
}

// @f4 0x141aee4d0  bsaudio/BSAudio.h:49
unsigned __int64* BSAudioMonitor_Receiver_ctor(unsigned __int64* destination, unsigned __int64 arfAmplitude)
{
    *destination = arfAmplitude;
    return destination;
}

// @f4 0x141aee4e0
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSAudio@@)
class BSAudio {
public:
    virtual ~BSAudio() {}
};

// src: RTTI (slot 0 of BSAudio's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSAudio* object, unsigned int flags)
{
    object->BSAudio::~BSAudio();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
