// Functions of bsaudio/xaudio2/BSXAudio2AudioListener in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <atomic>
#include <intrin.h>
#include <emmintrin.h>
#include "NiPoint3.h"
#include "types/X3DAUDIO_CONE.h"
#include "types/_D3DVECTOR.h"
#include "types/X3DAUDIO_LISTENER.h"

// @f4 0x141af5580  bsaudio/xaudio2/BSXAudio2AudioListener.cpp:18
namespace ns_BSXAudio2AudioListener_ctor {
extern "C" void BSAudioListener_ctor(void* self);
extern "C" void* BSXAudio2AudioListener_vftable;

struct BSXAudio2AudioListener {
    void* vtable;
    uint64_t unk08[8];
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint32_t X3DListener_Position_z;
    uint32_t X3DListener_Velocity_x;
    uint64_t unk70;
    uint64_t X3DListener_pCone;
};

extern "C" BSXAudio2AudioListener* BSXAudio2AudioListener_ctor(BSXAudio2AudioListener* self)
{
    BSAudioListener_ctor(self);
    self->vtable = &BSXAudio2AudioListener_vftable;
    self->unk48 = 0x3F800000ULL;
    self->X3DListener_pCone = 0;
    self->unk60 = 0;
    self->X3DListener_Position_z = 0;
    self->unk50 = 0;
    self->unk58 = 0x3F800000ULL;
    return self;
}
}   // namespace ns_BSXAudio2AudioListener_ctor

// @f4 0x141af55f0  bsaudio/xaudio2/BSXAudio2AudioListener.cpp:40
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSXAudio2AudioListener_SetPosition {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();
extern const float fSecondsPerMillisecondC_BSXAudio2AudioListener; // fSecondsPerMillisecondC



class BSAudioListener {
public:
    virtual ~BSAudioListener();
    virtual void SetPosition(const NiPoint3& arNewPosition);

    NiPoint3 kPosition;
    NiPoint3 kForward;
    NiPoint3 kUp;
    NiPoint3 kVelocity;
    unsigned __int64 uiLastUpdateTime;
    unsigned int fVelocity;
};

class BSXAudio2AudioListener : public BSAudioListener {
public:
    virtual void SetPosition(const NiPoint3& arNewPosition);

    X3DAUDIO_LISTENER X3DListener;
};

// Q14: passing X3DAUDIO_VECTOR& keeps the trailing uiLastUpdateTime store after the branch.
static inline void SetX3DVector(_D3DVECTOR& arDst, float fX, float fY, float fZ) {
    arDst.x = fX;
    arDst.y = fZ;
    arDst.z = fY;
}

// src: PC_PDB_2019 0x141af55f0
void BSXAudio2AudioListener::SetPosition(const NiPoint3& arNewPosition) {
    unsigned __int64 uicurrentTime = GetTickCount64();
    NiPoint3 oldPos(X3DListener.Position.x, X3DListener.Position.y, X3DListener.Position.z);
    kPosition = arNewPosition;
    X3DListener.Position.x = arNewPosition.x;
    X3DListener.Position.y = arNewPosition.z;
    X3DListener.Position.z = arNewPosition.y;
    float ftdelta = static_cast<float>(uicurrentTime - uiLastUpdateTime) * fSecondsPerMillisecondC_BSXAudio2AudioListener;
    if (ftdelta > 0.0f) {
        NiPoint3 kNewPosition(X3DListener.Position.x, X3DListener.Position.y, X3DListener.Position.z);
        kNewPosition -= oldPos;
        float fInvElapsed = 1.0f / ftdelta;
        float fVelX = kNewPosition.x * fInvElapsed;
        float fVelY = kNewPosition.y * fInvElapsed;
        fInvElapsed *= kNewPosition.z; // Q14: coalesce Z velocity into the reciprocal register
        kVelocity.x = fVelX;
        kVelocity.y = fVelY;
        kVelocity.z = fInvElapsed;
        SetX3DVector(X3DListener.Velocity, fVelX, fVelY, fInvElapsed);
    }
    uiLastUpdateTime = uicurrentTime;
}
}   // namespace ns_BSXAudio2AudioListener_SetPosition
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141af56e0  bsaudio/xaudio2/BSXAudio2AudioListener.cpp:69
struct Arg1;
struct Object;
struct Arg2;

struct Arg1
{
	unsigned int x;
	unsigned int y;
	unsigned int z;
};

struct Object
{
	char pad00[0x14];
	unsigned int FrontOrientation_x;
	unsigned int FrontOrientation_y;
	unsigned int FrontOrientation_z;
	unsigned int TopOrientation_x;
	unsigned int TopOrientation_y;
	unsigned int TopOrientation_z;
	char pad2c[0x1c];
	unsigned int X3DListener_OrientFront_x;
	unsigned int X3DListener_OrientFront_y;
	unsigned int X3DListener_OrientFront_z;
	unsigned int X3DListener_OrientTop_x;
	unsigned int X3DListener_OrientTop_y;
	unsigned int X3DListener_OrientTop_z;
};

struct Arg2
{
	unsigned int x;
	unsigned int y;
	unsigned int z;
};

void BSXAudio2AudioListener_SetOrientation(Object* apThis, Arg1* arFront, Arg2* arTop)
{
	apThis->FrontOrientation_x = arFront->x;
	apThis->FrontOrientation_y = arFront->y;
	apThis->FrontOrientation_z = arFront->z;
	apThis->TopOrientation_x = arTop->x;
	apThis->TopOrientation_y = arTop->y;
	apThis->TopOrientation_z = arTop->z;
	apThis->X3DListener_OrientFront_x = arFront->x;
	apThis->X3DListener_OrientFront_y = arFront->z;
	apThis->X3DListener_OrientFront_z = arFront->y;
	apThis->X3DListener_OrientTop_x = arTop->x;
	apThis->X3DListener_OrientTop_y = arTop->z;
	unsigned int v0 = arTop->y;
	apThis->X3DListener_OrientTop_z = v0;
}

// @f4 0x141af5730  sdk/directx/include/d3dx9math.inl:303
// src: reasoned; three floats
struct Point {
    float x;
    float y;
    float z;
};

// src: reasoned; sets the three coordinates and returns the point. Name unknown.
Point* D3DXVECTOR3_ctor(Point* point, float fx, float fy, float fz)
{
    point->x = fx;
    point->y = fy;
    point->z = fz;
    return point;
}

// @f4 0x141af5750  sdk/directx/include/d3dx9math.inl:336
struct Vector3 { float x,y,z; Vector3& D3DXVECTOR3_operator_sub_assign(const Vector3& other); };
Vector3& Vector3::D3DXVECTOR3_operator_sub_assign(const Vector3& other) { x -= other.x; y -= other.y; z -= other.z; return *this; }

// @f4 0x141af5780  sdk/directx/include/d3dx9math.inl:354
struct Point3 { float x,y,z; Point3& D3DXVECTOR3_operator_div_assign(float divisor); };
// Scales each component by the reciprocal divisor.
Point3& Point3::D3DXVECTOR3_operator_div_assign(float divisor) { float fInv=1.0f/divisor; x*=fInv; y*=fInv; z*=fInv; return *this; }

// @f4 0x141af57c0
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSAudioListener@@)
class BSAudioListener {
public:
    virtual ~BSAudioListener() {}
};

// src: RTTI (.?AVBSXAudio2AudioListener@@)
class BSXAudio2AudioListener : public BSAudioListener {
public:
    virtual ~BSXAudio2AudioListener() {}
};

// src: RTTI (slot 0 of BSXAudio2AudioListener's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSXAudio2AudioListener* object, unsigned int flags)
{
    object->BSXAudio2AudioListener::~BSXAudio2AudioListener();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
