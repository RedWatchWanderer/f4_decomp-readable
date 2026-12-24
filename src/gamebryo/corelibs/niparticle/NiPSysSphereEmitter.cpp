// Functions of gamebryo/corelibs/niparticle/NiPSysSphereEmitter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>

// @f4 0x141c794f0
namespace ns_NiPSysSphereEmitter_CopyMembers {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x78];
	unsigned int u78;
};

struct Arg1
{
	char pad00[0x78];
	unsigned int u78;
};

void NiPSysVolumeEmitter_CopyMembers();

void NiPSysSphereEmitter_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiPSysVolumeEmitter_CopyMembers();
	unsigned int v0 = apThis->u78;
	apArg1->u78 = v0;
}
}   // namespace ns_NiPSysSphereEmitter_CopyMembers

// @f4 0x141c79520
namespace ns_NiPSysSphereEmitter_LoadBinary {
// NiPSysSphereEmitter::LoadBinary (vtable slot 27): loads the base volume
// emitter data, then the radius.

struct NiBinaryStream
{
	virtual void v00();
	virtual void v01();
	virtual void v02();
	virtual void v03();
	virtual void v04();
	virtual size_t DoRead(void* buffer, size_t bytes);
	size_t absolutePos;
};

struct NiStream
{
	char pad000[0x200];
	uint32_t fileVersion;  // +0x200
	char pad204[0x398 - 0x204];
	NiBinaryStream* istr;  // +0x398
};

inline void StreamRead(NiStream* stream, void* value, size_t bytes)
{
	NiBinaryStream* s = stream->istr;
	s->absolutePos += s->DoRead(value, bytes);
}

void NiStream_ReadLinkID(NiStream* stream);
void NiPoint3_LoadBinary_NiStream(NiPoint3* point, NiStream* stream);
struct NiPSysSphereEmitter
{
	char pad00[0x78];
	float radius;  // +0x78
};

void NiPSysVolumeEmitter_LoadBinary(NiPSysSphereEmitter* self, NiStream* stream);

void NiPSysSphereEmitter_LoadBinary(NiPSysSphereEmitter* self, NiStream* stream)
{
	NiPSysVolumeEmitter_LoadBinary(self, stream);
	StreamRead(stream, &self->radius, 4);
}
}   // namespace ns_NiPSysSphereEmitter_LoadBinary

// @f4 0x141c79570
namespace ns_NiPSysSphereEmitter_LinkObject {
void NiPSysVolumeEmitter_LinkObject();

void NiPSysSphereEmitter_LinkObject(void)
{
    NiPSysVolumeEmitter_LinkObject();
    return;
}
}   // namespace ns_NiPSysSphereEmitter_LinkObject

// @f4 0x141c79580
namespace ns_NiPSysSphereEmitter_RegisterStreamables {
void NiPSysVolumeEmitter_RegisterStreamables();

void NiPSysSphereEmitter_RegisterStreamables(void)
{
    NiPSysVolumeEmitter_RegisterStreamables();
    return;
}
}   // namespace ns_NiPSysSphereEmitter_RegisterStreamables

// @f4 0x141c79590
namespace ns_NiPSysSphereEmitter_SaveBinary {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t position;
};

// The file's stream sits at +0x3a0.  src: reasoned name
struct File {
    char unknown000[0x3a0];
    Stream* stream;
};

// A record with a 4-byte field at +0x78.  src: reasoned name
struct Record {
    char unknown000[0x78];
    uint32_t value;

    void NiPSysSphereEmitter_SaveBinary(File* file);
};

void NiPSysVolumeEmitter_SaveBinary(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::NiPSysSphereEmitter_SaveBinary(File* file)
{
    NiPSysVolumeEmitter_SaveBinary(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 4);
}
}   // namespace ns_NiPSysSphereEmitter_SaveBinary

// @f4 0x141c796e0
namespace ns_NiPSysSphereEmitter_ctor_NiPSysSphereEmitter {
class NiAVObject;

class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;
};

class NiPSysVolumeEmitter
{
public:
    virtual ~NiPSysVolumeEmitter();

protected:
    NiPSysVolumeEmitter(const char* pcName, NiAVObject* pkEmitterObj, float fSpeed, float fSpeedVar, float fDeclination, float fDeclinationVar, float fPlanarAngle, float fPlanarAngleVar, NiColorA kInitialColor, float fInitialRadius, float fLifeSpan, float fLifeSpanVar, float fRadiusVar);

    uint8_t data[0x70];
};

class NiPSysSphereEmitter : public NiPSysVolumeEmitter
{
public:
    NiPSysSphereEmitter(const char* pcName, NiAVObject* pkEmitterObj, float fEmitterRadius, float fSpeed, float fSpeedVar, float fDeclination, float fDeclinationVar, float fPlanarAngle, float fPlanarAngleVar, NiColorA kInitialColor, float fInitialRadius, float fLifeSpan, float fLifeSpanVar, float fRadiusVar);
    virtual ~NiPSysSphereEmitter();

    float m_fEmitterRadius;
};

// src: PC_PDB_2019 0x141c796e0
NiPSysSphereEmitter::NiPSysSphereEmitter(const char* pcName, NiAVObject* pkEmitterObj, float fEmitterRadius, float fSpeed, float fSpeedVar, float fDeclination, float fDeclinationVar, float fPlanarAngle, float fPlanarAngleVar, NiColorA kInitialColor, float fInitialRadius, float fLifeSpan, float fLifeSpanVar, float fRadiusVar)
    : NiPSysVolumeEmitter(pcName, pkEmitterObj, fSpeed, fSpeedVar, fDeclination, fDeclinationVar, fPlanarAngle, fPlanarAngleVar, kInitialColor, fInitialRadius, fLifeSpan, fLifeSpanVar, fRadiusVar)
    , m_fEmitterRadius(fEmitterRadius)
{
}
}   // namespace ns_NiPSysSphereEmitter_ctor_NiPSysSphereEmitter

// @f4 0x141c797d0
namespace ns_NiPSysSphereEmitter_ProcessClone {
void NiPSysVolumeEmitter_ProcessClone();

void NiPSysSphereEmitter_ProcessClone(void)
{
    NiPSysVolumeEmitter_ProcessClone();
    return;
}
}   // namespace ns_NiPSysSphereEmitter_ProcessClone

// @f4 0x141c797e0
namespace ns_NiPSysSphereEmitter_ctor_void {
// The constructor of NiPSysSphereEmitter: builds the base part, sets its own vtable and clears the 32-bit value at +0x78.
// src: RTTI (the vtable it stores)

// The base part. Its out-of-line constructor (0x141c7f930, which also sets the base's vtable) has no bound name yet, so
// this stand-in only forwards to it.
class __declspec(novtable) Base {
public:
    Base() { NiPSysVolumeEmitter_ctor_void(); }
    virtual ~Base();

    void NiPSysVolumeEmitter_ctor_void();  // the base part's constructor body

    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
};

// src: RTTI
class NiPSysSphereEmitter : public Base {
public:
    NiPSysSphereEmitter();
    virtual ~NiPSysSphereEmitter();

    uint32_t value;  // 78
};

NiPSysSphereEmitter::NiPSysSphereEmitter() : value(0)
{
}
}   // namespace ns_NiPSysSphereEmitter_ctor_void

// @f4 0x141c79a40
namespace ns_CreateNS_NiPSysSphereEmitter_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiPSysSphereEmitter_CreateObject();

void CreateNS_NiPSysSphereEmitter_Create(void)
{
    NiPSysSphereEmitter_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiPSysSphereEmitter_Create

// @f4 0x141c79a60
namespace ns_NiPSysSphereEmitter_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifier_dtor(void*, int);

void* NiPSysSphereEmitter_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiPSysModifier_dtor(apArg1, apArg2);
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
}   // namespace ns_NiPSysSphereEmitter_scalar_deleting_dtor

// @f4 0x141c79ac0
namespace ns_NiPSysSphereEmitter_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiPSysSphereEmitter_ms_RTTI;

class NiPSysSphereEmitter {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysSphereEmitter::GetRTTI() const
{
    return &NiPSysSphereEmitter_ms_RTTI;
}
}   // namespace ns_NiPSysSphereEmitter_GetRTTI

// @f4 0x142af3d30
namespace ns_init_NiPSysSphereEmitter_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysSphereEmitter_ms_RTTI;
extern TypeInfo NiPSysVolumeEmitter_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysSphereEmitter type by name.  src: STRING "NiPSysSphereEmitter"
void init_NiPSysSphereEmitter_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysSphereEmitter_ms_RTTI, "NiPSysSphereEmitter", &NiPSysVolumeEmitter_ms_RTTI);
}
}   // namespace ns_init_NiPSysSphereEmitter_ms_RTTI
