// Functions of gamebryo/corelibs/niparticle/NiPSysPlanarCollider in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "NiObject.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "shared/RefCounted.h"
#include "types/NiRTTI.h"
#include "types/NiPSysSpawnModifier.h"
#include "NiAVObject.h"
#include "NiRefObject.h"
#include "shared/NiBinaryStream.h"

// @f4 0x141c75330  gamebryo/corelibs/niparticle/NiPSysPlanarCollider.cpp:242
namespace ns_NiPSysPlanarCollider_CopyMembers {
struct NiPSysPlanarCollider;
struct Arg1;

struct NiPSysPlanarCollider
{
	char pad00[0x48];
	unsigned int u48;
	unsigned int u4c;
	unsigned int u50;
	unsigned int u54;
	unsigned int u58;
	unsigned int u5c;
	unsigned int u60;
	unsigned int m_kYAxis_z;
    void CopyMembers(Arg1* apArg1);
};

struct Arg1
{
	char pad00[0x48];
	unsigned int m_fWidth;
	unsigned int m_fHeight;
	unsigned int m_kXAxis_x;
	unsigned int m_kXAxis_y;
	unsigned int m_kXAxis_z;
	unsigned int m_kYAxis_x;
	unsigned int m_kYAxis_y;
	unsigned int m_kYAxis_z;
};

void NiPSysCollider_CopyMembers();

void NiPSysPlanarCollider::CopyMembers(Arg1* pkDest)
{
	NiPSysCollider_CopyMembers();
	pkDest->m_fWidth = u48;
	pkDest->m_fHeight = u4c;
	pkDest->m_kXAxis_x = u50;
	pkDest->m_kXAxis_y = u54;
	pkDest->m_kXAxis_z = u58;
	pkDest->m_kYAxis_x = u5c;
	pkDest->m_kYAxis_y = u60;
	unsigned int u642 = m_kYAxis_z;
	pkDest->m_kYAxis_z = u642;
}
}   // namespace ns_NiPSysPlanarCollider_CopyMembers

// @f4 0x141c75390  gamebryo/corelibs/niparticle/NiPSysPlanarCollider.cpp:281
namespace ns_NiPSysPlanarCollider_LoadBinary {
// NiPSysPlanarCollider::LoadBinary (vtable slot 27): loads the base
// collider data and the collider object link, then the width, height and axes.

struct NiBinaryStream
{
	virtual void v00();
	virtual void v01();
	virtual void Seek();
	virtual void GetPosition();
	virtual void GetBufferInfo();
	virtual size_t DoRead(void* buffer, size_t bytes);
	size_t m_uiAbsoluteCurrentPos;
    size_t Read(void* apBuffer, size_t auiBytes)
    {
        const size_t uiBytes = DoRead(apBuffer, auiBytes);
        m_uiAbsoluteCurrentPos += uiBytes;
        return uiBytes;
    }
};

struct NiStream
{
	char pad000[0x200];
	uint32_t m_uiNifFileVersion;  // +0x200
	char pad204[0x398 - 0x204];
	NiBinaryStream* m_pkIstr;  // +0x398
};

inline void StreamRead(NiStream* stream, void* value, size_t bytes)
{
	NiBinaryStream* s = stream->m_pkIstr;
	s->Read(value, bytes);
}

void NiStream_ReadLinkID(NiStream* stream);
void NiPoint3_LoadBinary(NiPoint3* point, NiStream* stream);
struct NiPSysPlanarCollider
{
	char pad00[0x48];
	float m_fWidth;     // +0x48
	float m_fHeight;    // +0x4C
	NiPoint3 m_kXAxis;  // +0x50
	NiPoint3 m_kYAxis;  // +0x5C
};

void NiPSysCollider_LoadBinary(NiPSysPlanarCollider* self, NiStream* stream);

void NiPSysPlanarCollider_LoadBinary(NiPSysPlanarCollider* self, NiStream& kStream)
{
	NiPSysCollider_LoadBinary(self, &kStream);
	NiStream_ReadLinkID(&kStream);
	StreamRead(&kStream, &self->m_fWidth, 4);
	StreamRead(&kStream, &self->m_fHeight, 4);
	NiPoint3_LoadBinary(&self->m_kXAxis, &kStream);
	NiPoint3_LoadBinary(&self->m_kYAxis, &kStream);
}
}   // namespace ns_NiPSysPlanarCollider_LoadBinary

// @f4 0x141c75420  gamebryo/corelibs/niparticle/NiPSysPlanarCollider.cpp:292
struct Stream{void* NiStream_GetObjectFromLinkID();};struct Controller{void* field0;void* field8;void* field10;void* m_pkSpawnModifier;void* field20;void* field28;void* m_pkManager;void* m_spNext;void* m_pkColliderObj;void NiPSysCollider_LinkObject(Stream*);void NiPSysPlanarCollider_LinkObject(Stream*);};void Controller::NiPSysPlanarCollider_LinkObject(Stream* stream){NiPSysCollider_LinkObject(stream);m_pkColliderObj=stream->NiStream_GetObjectFromLinkID();}

// @f4 0x141c75460  gamebryo/corelibs/niparticle/NiPSysPlanarCollider.cpp:299
void NiPSysCollider_RegisterStreamables();

void NiPSysPlanarCollider_RegisterStreamables(void)
{
    NiPSysCollider_RegisterStreamables();
    return;
}

// @f4 0x141c75470  gamebryo/corelibs/niparticle/NiPSysPlanarCollider.cpp:304
// src: modding community (NiBinaryStream: DoRead is slot 5, DoWrite slot 6, both return the byte count; the count so far at +8)
class ColliderBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t DoWrite(const void* buffer, size_t bytes);  // slot 6

    uint64_t m_uiAbsoluteCurrentPos;  // 08
};

// src: Gamebryo (NiStream: slot 11 saves an object's link ID; its input stream at +0x398, output stream at +0x3A0)
class ColliderStream {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10();
    virtual void SaveLinkID(const void* object);   // slot 11

    uint8_t unk008[0x390];
    ColliderBinaryStream* m_pkIstr;    // 398
    ColliderBinaryStream* m_pkOstr;   // 3A0
};

// src: modding community (NiStreamSaveBinary, inlined)
template <class T>
inline void ColliderSaveBinary(ColliderStream& stream, const T& value)
{
    ColliderBinaryStream* output = stream.m_pkOstr;
    reinterpret_cast<NiBinaryStream*>(output)->Write(&value, sizeof(T));
}

// src: RTTI (.?AVNiPSysPlanarCollider@@, an NiPSysCollider); the fields this function streams
struct NiPSysPlanarColliderStreamView {
    uint8_t unk00[0x40];
    void* m_pkColliderObj;   // 40
    float m_fWidth;            // 48
    float m_fHeight;           // 4C
    float m_kXAxis[3];         // 50 (an NiPoint3)
    float m_kYAxis[3];         // 5C (an NiPoint3)
};

void NiPSysCollider_SaveBinary(NiPSysPlanarColliderStreamView* collider, ColliderStream& stream);   // NiPSysCollider::SaveBinary
void NiPoint3_SaveBinary(const float* point, ColliderStream& stream);                         // NiPoint3::SaveBinary

// src: RTTI (slot 30 of NiPSysPlanarCollider's vtable) and Gamebryo (NiPSysPlanarCollider::SaveBinary): the base
// collider, the link to the collider object, the width and height, then the two axes.
void SaveBinary(NiPSysPlanarColliderStreamView* collider, ColliderStream& kStream)
{
    NiPSysCollider_SaveBinary(collider, kStream);
    kStream.SaveLinkID(collider->m_pkColliderObj);
    ColliderSaveBinary(kStream, collider->m_fWidth);
    ColliderSaveBinary(kStream, collider->m_fHeight);
    NiPoint3_SaveBinary(collider->m_kXAxis, kStream);
    NiPoint3_SaveBinary(collider->m_kYAxis, kStream);
}

// @f4 0x141c75710  gamebryo/corelibs/niparticle/NiPSysPlanarCollider.cpp:37
namespace ns_NiPSysPlanarCollider_ctor {
struct NiPSysPlanarCollider;
struct Object2;
struct Object3;

struct NiPSysPlanarCollider
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m_pkColliderObj; // +0x40
    float m_fWidth; // +0x48
    float m_fHeight; // +0x4c
    int m_kXAxis_x; // +0x50
    int m_kXAxis_y; // +0x54
    int m_kXAxis_z; // +0x58
    int m_kYAxis_x; // +0x5c
    int m_kYAxis_y; // +0x60
    int m_kYAxis_z; // +0x64
    int m_fHalfSqScaledWidth; // +0x68
    int m_fHalfSqScaledHeight; // +0x6c
    unsigned char m70; // +0x70
    uint8_t pad71[0xf];
    float m_kPosition_x; // +0x80
    float m_kPosition_y; // +0x84
    float m_kPosition_z; // +0x88
    uint8_t pad8c[0x4];
    __m128 m90; // +0x90
    __m128 ma0; // +0xa0
    __m128 mb0; // +0xb0
    unsigned char mc0; // +0xc0
    uint8_t padc1[0x3b];
    int m_kLastColliderTransform_m_fScale; // +0xfc
    unsigned char m100; // +0x100
    uint8_t pad101[0x3b];
    int m_kLastPSysTransform_m_fScale; // +0x13c
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
};

struct Object3
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
};


extern __m128 NiMatrix3_IDENTITY;
extern __m128 NiMatrix3_IDENTITY_m_pEntry_1_v_x;
extern __m128 NiMatrix3_IDENTITY_m_pEntry_2_v_x;
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern unsigned char NiPSysPlanarCollider_vftable[];
void NiTransform_MakeIdentity(void*);
void NiPlane_ctor_float(void*, void*, float);
void NiPSysCollider_ctor(void*, void*, void*, void*, void*);

void* NiPSysPlanarCollider_ctor(NiPSysPlanarCollider* apArg1, void* fBounce, void* bSpawnOnCollide, void* bDieOnCollide, NiPSysSpawnModifier* pkSpawnModifier, NiAVObject* pkColliderObj, float fWidth, float fHeight, Object2* kXAxis, Object3* kYAxis)
{
    NiPSysCollider_ctor(apArg1, fBounce, bSpawnOnCollide, bDieOnCollide, pkSpawnModifier);
    apArg1->m_fWidth = fWidth;
    apArg1->m_fHeight = fHeight;
    apArg1->m0 = NiPSysPlanarCollider_vftable;
    apArg1->m_pkColliderObj = pkColliderObj;
    apArg1->m_kXAxis_x = kXAxis->m0;
    apArg1->m_kXAxis_y = kXAxis->m4;
    apArg1->m_kXAxis_z = kXAxis->m8;
    apArg1->m_kYAxis_x = kYAxis->m0;
    apArg1->m_kYAxis_y = kYAxis->m4;
    (&apArg1->m_kYAxis_z)[0] = kYAxis->m8;
    apArg1->m_fHalfSqScaledWidth = 0x3f000000;
    apArg1->m_fHalfSqScaledHeight = 0x3f000000;
    NiPlane_ctor_float(&apArg1->m70, &NiPoint3_ZERO, 0.0f);
    apArg1->m_kPosition_x = NiPoint3_ZERO;
    apArg1->m_kPosition_y = NiPoint3_ZERO_y;
    apArg1->m_kPosition_z = NiPoint3_ZERO_z;
    apArg1->m90 = NiMatrix3_IDENTITY;
    apArg1->ma0 = NiMatrix3_IDENTITY_m_pEntry_1_v_x;
    (&apArg1->mb0)[0] = NiMatrix3_IDENTITY_m_pEntry_2_v_x;
    apArg1->m_kLastColliderTransform_m_fScale = 0x3f800000;
    apArg1->m_kLastPSysTransform_m_fScale = 0x3f800000;
    NiTransform_MakeIdentity(&apArg1->mc0);
    NiTransform_MakeIdentity(&apArg1->m100);
    return apArg1;
}
}   // namespace ns_NiPSysPlanarCollider_ctor

// @f4 0x141c76a30  gamebryo/corelibs/niparticle/NiPSysPlanarCollider.cpp:252
// ProcessClone (vtable slot 32): the clone takes the
// cloned field object when one was made, else keeps the original one.

struct NiObject;

void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
void NiPSysCollider_ProcessClone(NiObject* self, void* cloning);

struct CloneMap {
    struct Entry {
        NiObject* Key;
        NiObject* Value;
        Entry* pNext;
    };

    bool Lookup(NiObject* k, NiObject*& v) const
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, (uint64_t)k, 0);
        Entry* result = 0;
        if (pTable) {
            Entry* e = &pTable[hash & (uiSize - 1)];
            if (e && e->pNext) {
                do {
                    if (e->Key == k) {
                        result = e;
                        break;
                    }
                    e = e->pNext;
                } while (e && e != pTerminator);
            }
        }
        Entry* e = result;
        bool ok = e != 0;
        if (ok)
            v = e->Value;
        return ok;
    }

    uint32_t pad00;
    uint32_t uiSize;  // +0x04
    uint64_t pad08;
    Entry* pTerminator;    // +0x10
    uint64_t pad18;
    Entry* pTable;     // +0x20
};

struct NiCloningProcess {
    void* pad00;
    CloneMap cloneMap;  // +0x08
};

struct Owner {
    char pad00[0x40];
    NiObject* m_pkColliderObj;   // +0x40
};

void NiPSysPlanarCollider_ProcessClone(Owner* self, NiCloningProcess* cloning)
{
    NiPSysCollider_ProcessClone((NiObject*)self, cloning);
    NiObject* clone = 0;
    cloning->cloneMap.Lookup((NiObject*)self, clone);
    Owner* dest = (Owner*)clone;
    if (self->m_pkColliderObj) {
        NiObject* fieldClone;
        bool cloned = cloning->cloneMap.Lookup(self->m_pkColliderObj, fieldClone);
        dest->m_pkColliderObj = cloned ? fieldClone : self->m_pkColliderObj;
    }
}

// @f4 0x141c76b40  gamebryo/corelibs/niparticle/NiPSysPlanarCollider.cpp:278
// Same code as 0x14019c020 (matched). Original name unknown.
void NiPSysPlanarCollider_CreateObject();

void CreateNS_NiPSysPlanarCollider_Create(void)
{
    NiPSysPlanarCollider_CreateObject();
    return;
}

// @f4 0x141c76b50
namespace ns_NiPSysCollider_dtor {
extern "C" void* NiRefObject_vftable;
extern "C" volatile long NiRefObject_ms_uiObjects;

struct NiRefObject {
    void* vtable;
    uint32_t m_uiRefCount;
    uint32_t pad0c;
    uint64_t unk10;
    uint64_t m_pkSpawnModifier;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t m_pkManager;
    void* m_spNext;
};


extern "C" void NiPSysCollider_dtor(NiRefObject* self)
{
    RefCounted* obj = static_cast<RefCounted*>(self->m_spNext);
    if (obj != nullptr) {
        reinterpret_cast< ::NiRefObject*>(obj)->DecRefCount();
    }
    self->vtable = &NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
}
}   // namespace ns_NiPSysCollider_dtor

// @f4 0x141c76b90
namespace ns_NiPSysPlanarCollider_dtor {
extern "C" void* NiRefObject_vftable;
extern "C" volatile long NiRefObject_ms_uiObjects;

struct NiRefObject {
    void* vtable;
    uint32_t m_uiRefCount;
    uint32_t pad0c;
    uint64_t unk10;
    uint64_t m_pkSpawnModifier;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t m_pkManager;
    void* m_spNext;
};


extern "C" void NiPSysPlanarCollider_dtor(NiRefObject* self)
{
    RefCounted* obj = static_cast<RefCounted*>(self->m_spNext);
    if (obj != nullptr) {
        reinterpret_cast< ::NiRefObject*>(obj)->DecRefCount();
    }
    self->vtable = &NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
}
}   // namespace ns_NiPSysPlanarCollider_dtor

// @f4 0x141c76bd0  gamebryo/corelibs/niparticle/NiPSysPlanarCollider.h:35
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* NiPSysPlanarCollider_operator_new(size_t blocksize)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, blocksize, 16, true);
}

// @f4 0x141c76c20  gamebryo/corelibs/niparticle/NiPSysPlanarCollider.h:35
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void NiPSysPlanarCollider_operator_delete(void* ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, true);
}

// @f4 0x141c76c60
namespace ns_NiPSysPlanarCollider_scalar_deleting_dtor {
struct NiPSysPlanarCollider;
struct NiPSysCollider;

struct NiPSysPlanarCollider
{
    void* m0; // +0x0
    uint8_t pad8[0x30];
    NiPSysCollider* m_spNext; // +0x38
};

struct NiPSysCollider
{
    virtual void vf0();
    virtual void* DeleteThis(int);
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern int NiRefObject_ms_uiObjects;
extern unsigned char NiRefObject_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, unsigned char);
void* MemoryManager_UpdateInitState(void*, void*);

void* NiPSysPlanarCollider_scalar_deleting_dtor(NiPSysPlanarCollider* apArg1, int apArg2)
{
    if (apArg1->m_spNext != 0)
    {
        NiPSysCollider* value = apArg1->m_spNext;
        if (_InterlockedDecrement((long*)&apArg1->m_spNext->m_uiRefCount) == 0)
        {
            value->DeleteThis(apArg2);
        }
    }
    apArg1->m0 = NiRefObject_vftable;
    _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}
}   // namespace ns_NiPSysPlanarCollider_scalar_deleting_dtor

// @f4 0x141c76ce0  gamebryo/corelibs/niparticle/NiPSysPlanarCollider.h:29
namespace ns_NiPSysPlanarCollider_GetRTTI {
extern const NiRTTI NiPSysPlanarCollider_ms_RTTI;

class NiPSysPlanarCollider {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysPlanarCollider::GetRTTI() const
{
    return &NiPSysPlanarCollider_ms_RTTI;
}
}   // namespace ns_NiPSysPlanarCollider_GetRTTI

// @f4 0x141c76cf0  gamebryo/corelibs/niparticle/NiPSysModifier.inl:37
// Stand-in for the class this getter belongs to; only the layout up to the
// returned field is known. src: reasoned (reads the qword at this+0x20).
class Unk {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_kName;
    uint64_t unk18;
    uint64_t m_pkTarget;

    uint64_t NiPSysModifier_GetSystemPointer();
};

// Returns the 64-bit field at offset 0x20.
uint64_t Unk::NiPSysModifier_GetSystemPointer()
{
    return m_pkTarget;
}

static_assert(offsetof(Unk, m_pkTarget) == 0x20, "field at 0x20");

// @f4 0x142af3a90  gamebryo/corelibs/niparticle/NiPSysPlanarCollider.cpp:23
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysPlanarCollider_ms_RTTI;
extern TypeInfo NiPSysCollider_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysPlanarCollider type by name.  src: STRING "NiPSysPlanarCollider"
void init_NiPSysPlanarCollider_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysPlanarCollider_ms_RTTI, "NiPSysPlanarCollider", &NiPSysCollider_ms_RTTI);
}
