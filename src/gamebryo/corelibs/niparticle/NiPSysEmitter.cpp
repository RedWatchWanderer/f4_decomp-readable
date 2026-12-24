// Functions of gamebryo/corelibs/niparticle/NiPSysEmitter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <new>

// @f4 0x141c62c90
namespace ns_NiPSysEmitter_CopyMembers {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x34];
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
	unsigned int u4c;
	unsigned int u50;
	unsigned int u54;
	unsigned int u58;
	unsigned int u5c;
	unsigned int u60;
	unsigned int u64;
	unsigned int u68;
};

struct Arg1
{
	char pad00[0x34];
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
	unsigned int u4c;
	unsigned int u50;
	unsigned int u54;
	unsigned int u58;
	unsigned int u5c;
	unsigned int u60;
	unsigned int u64;
	unsigned int u68;
};

void NiPSysModifier_CopyMembers();

void NiPSysEmitter_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiPSysModifier_CopyMembers();
	apArg1->u34 = apThis->u34;
	apArg1->u38 = apThis->u38;
	apArg1->u3c = apThis->u3c;
	apArg1->u40 = apThis->u40;
	apArg1->u44 = apThis->u44;
	apArg1->u48 = apThis->u48;
	apArg1->u4c = apThis->u4c;
	apArg1->u50 = apThis->u50;
	apArg1->u54 = apThis->u54;
	apArg1->u58 = apThis->u58;
	apArg1->u5c = apThis->u5c;
	apArg1->u64 = apThis->u64;
	apArg1->u68 = apThis->u68;
	unsigned int v0 = apThis->u60;
	apArg1->u60 = v0;
}
}   // namespace ns_NiPSysEmitter_CopyMembers

// @f4 0x141c62d10
namespace ns_NiPSysEmitter_LoadBinary {
// NiPSysEmitter::LoadBinary (vtable slot 27): loads the base modifier data,
// the speed, declination, planar angle and color values, the radius and the
// life span values (radius variation from 10.3.0.2).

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
struct NiColorA
{
	float r, g, b, a;
};

struct NiPSysEmitter
{
	char pad00[0x34];
	float speed;                // +0x34
	float speedVar;             // +0x38
	float declination;          // +0x3C
	float declinationVar;       // +0x40
	float planarAngle;          // +0x44
	float planarAngleVar;       // +0x48
	NiColorA initialColor;      // +0x4C
	float initialRadius;        // +0x5C
	float radiusVar;            // +0x60
	float lifeSpan;             // +0x64
	float lifeSpanVar;          // +0x68
};

void NiPSysModifier_LoadBinary(NiPSysEmitter* self, NiStream* stream);
void NiColorA_LoadBinary_NiStream(NiColorA* color, NiStream* stream);

void NiPSysEmitter_LoadBinary(NiPSysEmitter* self, NiStream* stream)
{
	NiPSysModifier_LoadBinary(self, stream);
	StreamRead(stream, &self->speed, 4);
	StreamRead(stream, &self->speedVar, 4);
	StreamRead(stream, &self->declination, 4);
	StreamRead(stream, &self->declinationVar, 4);
	StreamRead(stream, &self->planarAngle, 4);
	StreamRead(stream, &self->planarAngleVar, 4);
	NiColorA_LoadBinary_NiStream(&self->initialColor, stream);
	StreamRead(stream, &self->initialRadius, 4);
	if (stream->fileVersion >= 0x0A030002)
		StreamRead(stream, &self->radiusVar, 4);
	StreamRead(stream, &self->lifeSpan, 4);
	StreamRead(stream, &self->lifeSpanVar, 4);
}
}   // namespace ns_NiPSysEmitter_LoadBinary

// @f4 0x141c62e90
namespace ns_NiPSysEmitter_LinkObject {
void NiPSysModifier_LinkObject();

void NiPSysEmitter_LinkObject(void)
{
    NiPSysModifier_LinkObject();
    return;
}
}   // namespace ns_NiPSysEmitter_LinkObject

// @f4 0x141c62ea0
namespace ns_NiPSysEmitter_RegisterStreamables {
void NiPSysModifier_RegisterStreamables();

void NiPSysEmitter_RegisterStreamables(void)
{
    NiPSysModifier_RegisterStreamables();
    return;
}
}   // namespace ns_NiPSysEmitter_RegisterStreamables

// @f4 0x141c62eb0
namespace ns_NiPSysEmitter_SaveBinary {
uint64_t NiPSysModifier_SaveBinary();
class DispatchInterface_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_4f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_6d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_8b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_a9 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_c7 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
uint64_t NiColorA_SaveBinary_NiStream(uint64_t, uint64_t);
class DispatchInterface_f1 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_10f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_12d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_14b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t NiPSysEmitter_SaveBinary(uint64_t arg1, uint64_t arg2)
{
    NiPSysModifier_SaveBinary();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface_31*>(value2)->Invoke(arg1 + 0x34, 4);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface_4f*>(value6)->Invoke(arg1 + 0x38, 4);
    *reinterpret_cast<uint64_t*>(value6 + 0x8) = (*reinterpret_cast<const uint64_t*>(value6 + 0x8) + callResult3);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface_6d*>(value10)->Invoke(arg1 + 0x3c, 4);
    *reinterpret_cast<uint64_t*>(value10 + 0x8) = (*reinterpret_cast<const uint64_t*>(value10 + 0x8) + callResult4);
    const uint64_t value14 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult5 = reinterpret_cast<DispatchInterface_8b*>(value14)->Invoke(arg1 + 0x40, 4);
    *reinterpret_cast<uint64_t*>(value14 + 0x8) = (*reinterpret_cast<const uint64_t*>(value14 + 0x8) + callResult5);
    const uint64_t value18 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult6 = reinterpret_cast<DispatchInterface_a9*>(value18)->Invoke(arg1 + 0x44, 4);
    *reinterpret_cast<uint64_t*>(value18 + 0x8) = (*reinterpret_cast<const uint64_t*>(value18 + 0x8) + callResult6);
    const uint64_t value22 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult7 = reinterpret_cast<DispatchInterface_c7*>(value22)->Invoke(arg1 + 0x48, 4);
    *reinterpret_cast<uint64_t*>(value22 + 0x8) = (*reinterpret_cast<const uint64_t*>(value22 + 0x8) + callResult7);
    NiColorA_SaveBinary_NiStream(arg1 + 0x4c, arg2);
    const uint64_t value27 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult9 = reinterpret_cast<DispatchInterface_f1*>(value27)->Invoke(arg1 + 0x5c, 4);
    *reinterpret_cast<uint64_t*>(value27 + 0x8) = (*reinterpret_cast<const uint64_t*>(value27 + 0x8) + callResult9);
    const uint64_t value31 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult10 = reinterpret_cast<DispatchInterface_10f*>(value31)->Invoke(arg1 + 0x60, 4);
    *reinterpret_cast<uint64_t*>(value31 + 0x8) = (*reinterpret_cast<const uint64_t*>(value31 + 0x8) + callResult10);
    const uint64_t value35 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult11 = reinterpret_cast<DispatchInterface_12d*>(value35)->Invoke(arg1 + 0x64, 4);
    *reinterpret_cast<uint64_t*>(value35 + 0x8) = (*reinterpret_cast<const uint64_t*>(value35 + 0x8) + callResult11);
    const uint64_t value39 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult12 = reinterpret_cast<DispatchInterface_14b*>(value39)->Invoke(arg1 + 0x68, 4);
    *reinterpret_cast<uint64_t*>(value39 + 0x8) = (*reinterpret_cast<const uint64_t*>(value39 + 0x8) + callResult12);
    return callResult12;
}
}   // namespace ns_NiPSysEmitter_SaveBinary

// @f4 0x141c630e0
namespace ns_NiPSysEmitter_Update {
class NiPSysEmitter_Update_Object
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual uint16_t unknown148();
};

bool NiPSysEmitter_Update(void* source, void* target, NiPSysEmitter_Update_Object* object)
{
    return object->unknown148() != 0;
}
}   // namespace ns_NiPSysEmitter_Update

// @f4 0x141c63540
namespace ns_NiPSysEmitter_ctor_NiPSysEmitter {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad8[0x28];
    void* m0;
    int m30;
    float m34;
    float m38;
    float m3c;
    float m40;
    float m48;
    float m44;
    int m4c;
    int m50;
    int32_t m54;
    int m58;
    float m5c;
    float m60;
    float m64;
    float m68;
    int32_t m6c;
};

struct Object2
{
    unsigned int m0;
    int m4;
    unsigned int m8;
    int mc;
};

struct StackObj40
{
    char data[8];
};

extern "C" int8_t NiPSysEmitter_vftable[];
extern "C" void* BSFixedString_ctor_char(void*, const char*);
extern "C" void BSFixedString_dtor(void* object);
extern "C" void* NiPSysModifier_ctor_BSFixedString_u_int(void* __restrict self, void* name, uint32_t order);

void* NiPSysEmitter_ctor_NiPSysEmitter(Object* apArg1, const char* apArg2, uint32_t apArg3, float apArg4, float apArg5, float apArg6, float apArg7, float apArg8, float apArg9, Object2* apArg10, float apArg11, float apArg12, float apArg13, float apArg14)
{
    StackObj40 tmp;
    NiPSysModifier_ctor_BSFixedString_u_int(apArg1, (BSFixedString_ctor_char(&tmp, apArg2)), apArg3);
    BSFixedString_dtor(&tmp);
    (&apArg1->m34)[0] = apArg4;
    apArg1->m30 = 1056964608;
    apArg1->m38 = apArg5;
    apArg1->m3c = apArg6;
    ((void**)apArg1)[0] = NiPSysEmitter_vftable;
    apArg1->m40 = apArg7;
    apArg1->m48 = apArg8;
    apArg1->m44 = apArg9;
    apArg1->m4c = apArg10->m0;
    apArg1->m50 = apArg10->m4;
    apArg1->m54 = apArg10->m8;
    int value4;
    value4 = apArg10->mc;
    apArg1->m6c = 0x3f800000;
    apArg1->m5c = apArg11;
    apArg1->m60 = apArg14;
    apArg1->m58 = value4;
    apArg1->m64 = apArg12;
    apArg1->m68 = apArg13;
    return apArg1;
}
}   // namespace ns_NiPSysEmitter_ctor_NiPSysEmitter

// @f4 0x141c63650
namespace ns_NiPSysEmitter_ctor_void {
extern uint32_t NiColorA_WHITE;
extern uint32_t NiColorA_WHITE_g;
extern uint32_t NiColorA_WHITE_b;
extern uint32_t NiColorA_WHITE_a;

class ModifierBase_NiPSysModifier_ctor_void
{
public:
    ModifierBase_NiPSysModifier_ctor_void() throw();
    virtual ~ModifierBase_NiPSysModifier_ctor_void();
    char pad08[0x30 - 0x8];
};

#pragma pack(push, 4)
class EmitterMid : public ModifierBase_NiPSysModifier_ctor_void
{
public:
    EmitterMid() throw() : a(0.5f), b(0.0f), c(0), d(0), e(0) {}
    virtual ~EmitterMid();

    float a;        // 0x30
    float b;        // 0x34
    uint64_t c;     // 0x38
    uint64_t d;     // 0x40
    uint32_t e;     // 0x48
};

class NiPSysEmitter : public EmitterMid
{
public:
    NiPSysEmitter() throw();
    virtual ~NiPSysEmitter();

    uint32_t f0;    // 0x4c
    uint32_t f1;    // 0x50
    uint32_t f2;    // 0x54
    uint32_t f3;    // 0x58
    float g0;       // 0x5c
    float g1;       // 0x60
    uint32_t h0;    // 0x64
    uint32_t h1;    // 0x68
    float i;        // 0x6c
};

#pragma pack(pop)

// src: RTTI (vtable ??_7NiPSysEmitter@@6B@)
NiPSysEmitter::NiPSysEmitter() throw() :
    f0(NiColorA_WHITE), f1(NiColorA_WHITE_g), f2(NiColorA_WHITE_b), f3(NiColorA_WHITE_a),
    g0(1.0f), g1(0.0f), h0(0), h1(0), i(1.0f)
{
}
}   // namespace ns_NiPSysEmitter_ctor_void

// @f4 0x141c636c0
namespace ns_NiPSysEmitter_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifier_dtor(void*, int);

void* NiPSysEmitter_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_NiPSysEmitter_scalar_deleting_dtor

// @f4 0x141c63730
namespace ns_NiPSysEmitter_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiPSysEmitter_ms_RTTI;

class NiPSysEmitter {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysEmitter::GetRTTI() const
{
    return &NiPSysEmitter_ms_RTTI;
}
}   // namespace ns_NiPSysEmitter_GetRTTI

// @f4 0x141c63740
namespace ns_NiParticlesData_GetRadii {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    void* unk48;
};

void* NiParticlesData_GetRadii(C* self)
{
    return self->unk48;
}
}   // namespace ns_NiParticlesData_GetRadii

// @f4 0x141c63750
namespace ns_NiParticlesData_GetSizes {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    void* unk50;
};

void* NiParticlesData_GetSizes(C* self)
{
    return self->unk50;
}
}   // namespace ns_NiParticlesData_GetSizes

// @f4 0x141c63760
namespace ns_NiParticlesData_GetSubTextureOffsetCount {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
    int unk74;
    int unk78;
};
int NiParticlesData_GetSubTextureOffsetCount(const UnknownRecord* record)
{
    return record->unk78;
}
}   // namespace ns_NiParticlesData_GetSubTextureOffsetCount

// @f4 0x141c63770
namespace ns_NiParticlesData_GetTextureIndices {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    void* unk70;
};

void* NiParticlesData_GetTextureIndices(C* self)
{
    return self->unk70;
}
}   // namespace ns_NiParticlesData_GetTextureIndices

// @f4 0x141c63780
namespace ns_NiParticleSystem_QLODSizeScale {
// NiParticleSystem_QLODSizeScale: returns the float at +0x190.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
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
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    float    value;  // 190

    float NiParticleSystem_QLODSizeScale();
};

float Object::NiParticleSystem_QLODSizeScale()
{
    return value;
}
}   // namespace ns_NiParticleSystem_QLODSizeScale

// @f4 0x141c63790
namespace ns_NiParticles_QModelData {
struct Obj {
    char m_pad_0x0[0x160];
    void* m_value;
};

void* NiParticles_QModelData(Obj* self) { return self->m_value; }
}   // namespace ns_NiParticles_QModelData

// @f4 0x141c637a0
namespace ns_NiParticleInfo_QVelocityRef {
void* NiParticleInfo_QVelocityRef(void* value)
{
    return value;
}
}   // namespace ns_NiParticleInfo_QVelocityRef

// @f4 0x141c637b0
namespace ns_NiParticleInfo_SetAge {
struct Self {
    void* f000; int f008;
    float value;
};

// src: reasoned - float accessor at offset 0xc
void NiParticleInfo_SetAge(Self* self, float value)
{
    self->value = value;
}
}   // namespace ns_NiParticleInfo_SetAge

// @f4 0x141c637c0
namespace ns_NiParticleInfo_SetLifeSpan {
struct Self {
    void* f000; void* f008;
    float value;
};

// src: reasoned - float accessor at offset 0x10
void NiParticleInfo_SetLifeSpan(Self* self, float value)
{
    self->value = value;
}
}   // namespace ns_NiParticleInfo_SetLifeSpan

// @f4 0x142af2800
namespace ns_init_NiPSysEmitter_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysEmitter_ms_RTTI;
extern TypeInfo NiPSysModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysEmitter type by name.  src: STRING "NiPSysEmitter"
void init_NiPSysEmitter_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysEmitter_ms_RTTI, "NiPSysEmitter", &NiPSysModifier_ms_RTTI);
}
}   // namespace ns_init_NiPSysEmitter_ms_RTTI
