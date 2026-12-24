// Functions of gamebryo/corelibs/nimain/NiSpotLight in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <emmintrin.h>
#include <new>
#include <string.h>
#include <intrin.h>

// @f4 0x141bd4700
namespace ns_NiSpotLight_CopyMembers {
// The two objects carry these six counters after the shared 0x190-byte prefix.
struct CopyTail {
    char prefix[0x190];
    uint32_t counter0;  // 0x190
    uint32_t counter1;  // 0x194
    uint32_t counter2;  // 0x198
    uint32_t counter3;  // 0x19c
    uint32_t counter4;  // 0x1a0
    uint32_t counter5;  // 0x1a4
};

void NiPointLight_CopyMembers(CopyTail* src, CopyTail* dst);

void NiSpotLight_CopyMembers(CopyTail* src, CopyTail* dst)
{
    NiPointLight_CopyMembers(src, dst);
    dst->counter0 = src->counter0;
    dst->counter1 = src->counter1;
    dst->counter2 = src->counter2;
    dst->counter3 = src->counter3;
    dst->counter4 = src->counter4;
    dst->counter5 = src->counter5;
}
}   // namespace ns_NiSpotLight_CopyMembers

// @f4 0x141bd4770
namespace ns_NiSpotLight_LoadBinary {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class PairBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct PairStream {
    uint8_t unk000[0x398];
    PairBinaryStream* input;   // 398
    PairBinaryStream* output;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(PairStream& stream, T& value)
{
    PairBinaryStream* input = stream.input;
    input->bytesDone += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(PairStream& stream, const T& value)
{
    PairBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

// src: RTTI (.?AVNiSpotLight@@); the fields this function streams
struct NiSpotLightStreamView {
    void* vtable;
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
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    void* unkD0;
    void* unkD8;
    void* unkE0;
    void* unkE8;
    void* unkF0;
    void* unkF8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    uint32_t unk198;
    uint32_t value19C;  // 19C
    uint32_t value1A0;  // 1A0
    uint32_t value1A4;  // 1A4
};

void NiPointLight_LoadBinary(NiSpotLightStreamView* object, PairStream& stream);  // the base class's LoadBinary

// src: modding community (NiObject::LoadBinary, slot 27, overridden by NiSpotLight) and RTTI. Streams the base part, then
// 3 fields in the order the format keeps them.
void LoadBinary(NiSpotLightStreamView* object, PairStream& stream)
{
    NiPointLight_LoadBinary(object, stream);
    PairLoadBinary(stream, object->value19C);
    PairLoadBinary(stream, object->value1A0);
    PairLoadBinary(stream, object->value1A4);
}
}   // namespace ns_NiSpotLight_LoadBinary

// @f4 0x141bd4810
namespace ns_NiSpotLight_LinkObject {
void NiPointLight_LinkObject();

void NiSpotLight_LinkObject(void)
{
    NiPointLight_LinkObject();
    return;
}
}   // namespace ns_NiSpotLight_LinkObject

// @f4 0x141bd4820
namespace ns_NiSpotLight_RegisterStreamables {
void NiPointLight_RegisterStreamables();

void NiSpotLight_RegisterStreamables(void)
{
    NiPointLight_RegisterStreamables();
    return;
}
}   // namespace ns_NiSpotLight_RegisterStreamables

// @f4 0x141bd4830
namespace ns_NiSpotLight_SaveBinary {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class PairBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct PairStream {
    uint8_t unk000[0x398];
    PairBinaryStream* input;   // 398
    PairBinaryStream* output;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(PairStream& stream, T& value)
{
    PairBinaryStream* input = stream.input;
    input->bytesDone += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(PairStream& stream, const T& value)
{
    PairBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

// src: RTTI (.?AVNiSpotLight@@); the fields this function streams
struct NiSpotLightStreamView {
    void* vtable;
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
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    void* unkD0;
    void* unkD8;
    void* unkE0;
    void* unkE8;
    void* unkF0;
    void* unkF8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    uint32_t unk198;
    uint32_t value19C;  // 19C
    uint32_t value1A0;  // 1A0
    uint32_t value1A4;  // 1A4
};

void NiPointLight_SaveBinary(NiSpotLightStreamView* object, PairStream& stream);  // the base class's SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by NiSpotLight) and RTTI. Streams the base part, then
// 3 fields in the order the format keeps them.
void SaveBinary(NiSpotLightStreamView* object, PairStream& stream)
{
    NiPointLight_SaveBinary(object, stream);
    PairSaveBinary(stream, object->value19C);
    PairSaveBinary(stream, object->value1A0);
    PairSaveBinary(stream, object->value1A4);
}
}   // namespace ns_NiSpotLight_SaveBinary

// @f4 0x141bd4940
namespace ns_NiSpotLight_CreateObject {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context

void MemoryManager_UpdateInitState(void* manager, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }

    uint32_t saved;
};

class Object_NiSpotLight_ctor
{
public:
    Object_NiSpotLight_ctor() throw();

    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0x10, true);
    }

    char data[0x1b0];
};

Object_NiSpotLight_ctor* NiSpotLight_CreateObject()
{
    ScopedMemoryContext context(0x3b);
    return new Object_NiSpotLight_ctor;
}
}   // namespace ns_NiSpotLight_CreateObject

// @f4 0x141bd49d0
namespace ns_NiSpotLight_ctor {
extern float NiPoint3_UNIT_X;
extern float NiPoint3_UNIT_X_y;
extern float NiPoint3_UNIT_X_z;

struct Vec3
{
    float x, y, z;
    Vec3() throw() : x(NiPoint3_UNIT_X), y(NiPoint3_UNIT_X_y), z(NiPoint3_UNIT_X_z) {}
};

class PointLightBase_NiPointLight_ctor
{
public:
    PointLightBase_NiPointLight_ctor() throw();
    virtual ~PointLightBase_NiPointLight_ctor();

    uint8_t pad08[0x188];
};

// src: RTTI (??_7NiSpotLight@@6B@)
class NiSpotLight : public PointLightBase_NiPointLight_ctor
{
public:
    NiSpotLight() throw();
    virtual ~NiSpotLight();

    Vec3 vec190;  // 0x190
    uint32_t field19c;  // 0x19c
    uint32_t field1a0;  // 0x1a0
    float field1a4;     // 0x1a4
};

NiSpotLight::NiSpotLight() throw()
{
    field19c = 0;
    field1a0 = 0;
    field1a4 = 1.0f;
}
}   // namespace ns_NiSpotLight_ctor

// @f4 0x141bd4a40
namespace ns_NiSpotLight_UpdateWorldData {
struct Object;

struct Object
{
	char pad00[0x70];
	unsigned int u70;
	unsigned int u74;
	unsigned int u78;
	char pad7c[0x114];
	unsigned int u190;
	unsigned int u194;
	unsigned int u198;
};

void NiAVObject_UpdateWorldData();

void NiSpotLight_UpdateWorldData(Object* apThis)
{
	NiAVObject_UpdateWorldData();
	apThis->u190 = apThis->u70;
	apThis->u194 = apThis->u74;
	unsigned int v0 = apThis->u78;
	apThis->u198 = v0;
}
}   // namespace ns_NiSpotLight_UpdateWorldData

// @f4 0x141bd4aa0
namespace ns_NiSpotLight_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void NiLight_dtor(void*, int);

void* NiSpotLight_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiLight_dtor(apArg1, apArg2);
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
}   // namespace ns_NiSpotLight_scalar_deleting_dtor

// @f4 0x141bd4b00
namespace ns_NiSpotLight_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiSpotLight_ms_RTTI;

class NiSpotLight {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiSpotLight::GetRTTI() const
{
    return &NiSpotLight_ms_RTTI;
}
}   // namespace ns_NiSpotLight_GetRTTI

// @f4 0x142af00c0
namespace ns_init_NiSpotLight_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiSpotLight_ms_RTTI;
extern TypeInfo NiPointLight_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiSpotLight type by name.  src: STRING "NiSpotLight"
void init_NiSpotLight_ms_RTTI()
{
    NiRTTI_ctor(&NiSpotLight_ms_RTTI, "NiSpotLight", &NiPointLight_ms_RTTI);
}
}   // namespace ns_init_NiSpotLight_ms_RTTI
