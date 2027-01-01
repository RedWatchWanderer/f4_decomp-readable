// Functions of bsaudio/BSNullImplAudioListener in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <atomic>
#include <intrin.h>
#include <emmintrin.h>
#include "shared/ConstructedObject.h"

// @f4 0x141af5010  bsaudio/BSNullImplAudioListener.cpp:17
// Base constructor of the object.
void BSAudioListener_ctor(ConstructedObject* object);

extern const char BSNullImplAudioListener_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* BSNullImplAudioListener_ctor(ConstructedObject* object)
{
    BSAudioListener_ctor(object);
    object->vtable = &BSNullImplAudioListener_vftable;
    return object;
}

// @f4 0x141af5040  bsaudio/BSNullImplAudioListener.cpp:21
// src: PDB 1.10.155 name BSNullImplAudioListener::SetPosition; description (ours): copies the observed fields in order.
struct BSNullImplAudioListener
{
    char pad0[0x8];
    uint32_t ListenerPosition_x; // +0x8
    uint32_t ListenerPosition_y; // +0xC
    uint32_t ListenerPosition_z; // +0x10
};

void BSNullImplAudioListener_SetPosition(uint32_t* dest, const uint32_t* arNewPosition) {
    BSNullImplAudioListener* pThis = reinterpret_cast<BSNullImplAudioListener*>(dest);
    pThis->ListenerPosition_x = arNewPosition[0];
    pThis->ListenerPosition_y = arNewPosition[1];
    pThis->ListenerPosition_z = arNewPosition[2];
}

// @f4 0x141af5060  bsaudio/BSNullImplAudioListener.cpp:27
// A three-component audio vector, stored as 32-bit components.
struct AudioVec3 {
    uint32_t x;
    uint32_t y;
    uint32_t z;
};

// The state a null audio listener keeps for one emitter.
struct NullListenerState {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t ListenerPosition_z;
    uint32_t FrontOrientation_x;
    uint32_t FrontOrientation_y;
    uint32_t FrontOrientation_z;
    uint32_t TopOrientation_x;
    uint32_t TopOrientation_y;
    uint32_t TopOrientation_z;
};

void BSNullImplAudioListener_SetOrientation(NullListenerState* self, const AudioVec3* aFront, const AudioVec3* aTop)
{
    self->TopOrientation_x = aTop->x;
    self->TopOrientation_y = aTop->y;
    self->TopOrientation_z = aTop->z;
    self->FrontOrientation_x = aFront->x;
    self->FrontOrientation_y = aFront->y;
    self->FrontOrientation_z = aFront->z;
}

// @f4 0x141af5090  bsaudio/BSAudioListener.h:48
namespace ns_BSAudioListener_ctor {
extern float NiPoint3_UNIT_X;
extern float NiPoint3_UNIT_X_y;
extern float NiPoint3_UNIT_X_z;
extern float NiPoint3_UNIT_Z;
extern float NiPoint3_UNIT_Z_y;
extern float NiPoint3_UNIT_Z_z;
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

template<class T> struct Field
{
    T value;
    Field() : value(0) {}
    Field(T v) : value(v) {}
};

// src: RTTI
class BSAudioListener
{
public:
    BSAudioListener();
    virtual ~BSAudioListener();

    Field<float> ListenerPosition_x;   // 08
    Field<float> ListenerPosition_y;   // 0c
    Field<float> ListenerPosition_z;   // 10
    Field<float> FrontOrientation_x;   // 14
    Field<float> FrontOrientation_y;   // 18
    Field<float> FrontOrientation_z;   // 1c
    Field<float> TopOrientation_x;   // 20
    Field<float> TopOrientation_y;   // 24
    Field<float> TopOrientation_z;   // 28
    Field<float> vVelocity_x;   // 2c
    Field<float> vVelocity_y;   // 30
    Field<float> vVelocity_z;   // 34
    Field<uint64_t> uiTimeLastUpdated;   // 38
    Field<uint32_t> fVelocity;   // 40
};

BSAudioListener::BSAudioListener() : ListenerPosition_x(NiPoint3_ZERO), ListenerPosition_y(NiPoint3_ZERO_y), ListenerPosition_z(NiPoint3_ZERO_z), FrontOrientation_x(NiPoint3_UNIT_X), FrontOrientation_y(NiPoint3_UNIT_X_y), FrontOrientation_z(NiPoint3_UNIT_X_z), TopOrientation_x(NiPoint3_UNIT_Z), TopOrientation_y(NiPoint3_UNIT_Z_y), TopOrientation_z(NiPoint3_UNIT_Z_z), vVelocity_x(NiPoint3_ZERO), vVelocity_y(NiPoint3_ZERO_y), vVelocity_z(NiPoint3_ZERO_z), uiTimeLastUpdated(0), fVelocity(0)
{
}
}   // namespace ns_BSAudioListener_ctor

// @f4 0x141af5150  bsaudio/BSAudioListener.h:51
namespace ns_BSAudioListener_dtor {
// src: RTTI
class BSAudioListener
{
public:
    BSAudioListener() {}
    virtual ~BSAudioListener();

    void BSAudioListener_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void BSAudioListener::BSAudioListener_dtor()
{
    this->BSAudioListener::BSAudioListener();
}
}   // namespace ns_BSAudioListener_dtor

// @f4 0x141af5160
namespace ns_BSNullImplAudioListener_dtor {
// src: RTTI
class BSAudioListener
{
public:
    BSAudioListener() {}
    virtual ~BSAudioListener();

    void BSNullImplAudioListener_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void BSAudioListener::BSNullImplAudioListener_dtor()
{
    this->BSAudioListener::BSAudioListener();
}
}   // namespace ns_BSNullImplAudioListener_dtor

// @f4 0x141af5170
namespace ns_BSAudioListener_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSAudioListener@@)
class BSAudioListener {
public:
    virtual ~BSAudioListener() {}
};

// src: RTTI (slot 0 of BSAudioListener's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSAudioListener* object, unsigned int flags)
{
    object->BSAudioListener::~BSAudioListener();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSAudioListener_scalar_deleting_dtor

// @f4 0x141af51c0
namespace ns_BSNullImplAudioListener_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSAudioListener@@)
class BSAudioListener {
public:
    virtual ~BSAudioListener() {}
};

// src: RTTI (.?AVBSNullImplAudioListener@@)
class BSNullImplAudioListener : public BSAudioListener {
public:
    virtual ~BSNullImplAudioListener() {}
};

// src: RTTI (slot 0 of BSNullImplAudioListener's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSNullImplAudioListener* object, unsigned int flags)
{
    object->BSNullImplAudioListener::~BSNullImplAudioListener();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSNullImplAudioListener_scalar_deleting_dtor
