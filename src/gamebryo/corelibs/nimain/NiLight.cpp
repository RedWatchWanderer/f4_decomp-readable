// Functions of gamebryo/corelibs/nimain/NiLight in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSFixedString.h"
#include "NiObject.h"
#include <stddef.h>
#include <new>
#include <xmmintrin.h>
#include <intrin.h>
#include "Setting.h"

// @f4 0x141bb57d0
namespace ns_NiLight_CopyMembers {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x120];
    int m120;
    int m124;
    int m128;
    int m12c;
    int m130;
    int m134;
    int m138;
    int m13c;
    int m140;
    int m144;
    uint8_t pad148[0x8];
    int m150;
    int m154;
    int m158;
    float m15c;
};

struct Object2
{
    uint8_t pad0[0x120];
    int m120;
    int m124;
    int m128;
    int m12c;
    int m130;
    int m134;
    int m138;
    int m13c;
    int m140;
    int m144;
    uint8_t pad148[0x8];
    int m150;
    int m154;
    int m158;
    float m15c;
};

void NiAVObject_CopyMembers(void*, void*);

void NiLight_CopyMembers(Object* apArg1, Object2* apArg2)
{
    NiAVObject_CopyMembers(apArg1, apArg2);
    apArg2->m144 = apArg1->m144;
    apArg2->m120 = apArg1->m120;
    apArg2->m124 = apArg1->m124;
    apArg2->m128 = apArg1->m128;
    apArg2->m12c = apArg1->m12c;
    apArg2->m130 = apArg1->m130;
    apArg2->m134 = apArg1->m134;
    apArg2->m138 = apArg1->m138;
    apArg2->m13c = apArg1->m13c;
    apArg2->m140 = apArg1->m140;
    float value = apArg1->m15c;
    apArg2->m150 = apArg1->m150;
    apArg2->m154 = apArg1->m154;
    apArg2->m158 = apArg1->m158;
    (&apArg2->m15c)[0] = value;
}
}   // namespace ns_NiLight_CopyMembers

// @f4 0x141bb58b0
namespace ns_NiLight_LoadBinary {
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

// src: modding community (NiColor: three floats, streamed by its own LoadBinary)
struct NiLightColor {
    float r;
    float g;
    float b;
};

// src: RTTI (.?AVNiLight@@, an NiAVObject); the fields this function streams
struct NiLightStreamView {
    uint8_t unk000[0x120];
    NiLightColor ambient;    // 120
    NiLightColor diffuse;    // 12C
    NiLightColor specular;   // 138
    float dimmer;            // 144
};

void NiAVObject_LoadBinary(NiLightStreamView* light, PairStream& stream);   // NiAVObject::LoadBinary
void NiColor_LoadBinary(NiLightColor* color, PairStream& stream);      // NiColor::LoadBinary

// src: RTTI (slot 27 of NiLight's vtable) and Gamebryo (NiLight::LoadBinary); the base object, the dimmer, then the
// ambient, diffuse and specular colors.
void LoadBinary(NiLightStreamView* light, PairStream& stream)
{
    NiAVObject_LoadBinary(light, stream);
    PairLoadBinary(stream, light->dimmer);
    NiColor_LoadBinary(&light->ambient, stream);
    NiColor_LoadBinary(&light->diffuse, stream);
    NiColor_LoadBinary(&light->specular, stream);
}
}   // namespace ns_NiLight_LoadBinary

// @f4 0x141bb5930
namespace ns_NiLight_LinkObject {
void NiAVObject_LinkObject();

void NiLight_LinkObject(void)
{
    NiAVObject_LinkObject();
    return;
}
}   // namespace ns_NiLight_LinkObject

// @f4 0x141bb5940
namespace ns_NiLight_RegisterStreamables {
void NiAVObject_RegisterStreamables();

void NiLight_RegisterStreamables(void)
{
    NiAVObject_RegisterStreamables();
    return;
}
}   // namespace ns_NiLight_RegisterStreamables

// @f4 0x141bb5950
namespace ns_NiLight_SaveBinary {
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

// src: modding community (NiColor: three floats, streamed by its own SaveBinary)
struct NiLightColor {
    float r;
    float g;
    float b;
};

// src: RTTI (.?AVNiLight@@, an NiAVObject); the fields this function streams
struct NiLightStreamView {
    uint8_t unk000[0x120];
    NiLightColor ambient;    // 120
    NiLightColor diffuse;    // 12C
    NiLightColor specular;   // 138
    float dimmer;            // 144
};

void NiAVObject_SaveBinary(NiLightStreamView* light, PairStream& stream);   // NiAVObject::SaveBinary
void NiColor_SaveBinary(const NiLightColor* color, PairStream& stream);      // NiColor::SaveBinary

// src: RTTI (slot 30 of NiLight's vtable) and Gamebryo (NiLight::SaveBinary); the base object, the dimmer, then the
// ambient, diffuse and specular colors.
void SaveBinary(NiLightStreamView* light, PairStream& stream)
{
    NiAVObject_SaveBinary(light, stream);
    PairSaveBinary(stream, light->dimmer);
    NiColor_SaveBinary(&light->ambient, stream);
    NiColor_SaveBinary(&light->diffuse, stream);
    NiColor_SaveBinary(&light->specular, stream);
}
}   // namespace ns_NiLight_SaveBinary

// @f4 0x141bb5ae0
namespace ns_NiLight_ctor {
class NiAVObject {
protected:
    NiAVObject();
    virtual ~NiAVObject();
    char avData[0x118];
};

struct NiColor {
    float r, g, b;
    NiColor() : r(0.0f), g(0.0f), b(0.0f) {}
};

struct NiPoint3 {
    float x, y, z;
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

extern const NiPoint3 NiPoint3_ZERO;

struct NiBound {
    NiPoint3 center;
    float radius;
    NiBound() : center(NiPoint3_ZERO), radius(0.0f) {}
};

class NiLight : public NiAVObject {
public:
    NiLight();
    NiColor m_kAmb, m_kDiff, m_kSpec;
    float m_fDimmer;
    __declspec(align(16)) NiBound ModelBound;
    void* m_pvRendererData;
};

// src: PC_PDB_2019 0x141bb5ae0
NiLight::NiLight()
{
    m_pvRendererData = 0;
    m_fDimmer = 1.0f;
    m_kAmb.r = 1.0f;
    m_kAmb.g = 1.0f;
    m_kAmb.b = 1.0f;
    m_kDiff.r = 1.0f;
    m_kDiff.g = 1.0f;
    m_kDiff.b = 1.0f;
    m_kSpec.r = 1.0f;
    m_kSpec.g = 1.0f;
    m_kSpec.b = 1.0f;
    ModelBound.center = NiPoint3_ZERO;
    ModelBound.radius = -1.0f;
}
}   // namespace ns_NiLight_ctor

// @f4 0x141bb5c10
namespace ns_NiLight_dtor {
struct Obj {
    void* m_value;
};

extern "C" char NiLight_vftable;
extern "C" void NiAVObject_dtor(Obj*);
void NiLight_dtor(Obj* self) { self->m_value = &NiLight_vftable; NiAVObject_dtor(self); }
}   // namespace ns_NiLight_dtor

// @f4 0x141bb5e30
namespace ns_NiLight_IsLight {
class NiPointLight;

NiPointLight* NiLight_IsLight(NiPointLight* self)
{
    return self;
}
}   // namespace ns_NiLight_IsLight

// @f4 0x141bb5e40
namespace ns_NiLight_lambda_fde51393_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* NiLight_lambda_fde51393_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_NiLight_lambda_fde51393_ctor

// @f4 0x141bb5e50
namespace ns_NiLight_lambda_fde51393_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_Streamer_RescheduleEntry_NiTexture(void* self, void* target, uint32_t key);

// Forwards the key and the target pointer to BSResource_Streamer_RescheduleEntry_NiTexture when the target is set.
bool NiLight_lambda_fde51393_operator_call(uint32_t* key, void** target) {
    if (*target) {
        BSResource_Streamer_RescheduleEntry_NiTexture((char*)BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *target, *key);
    }
    return false;
}
}   // namespace ns_NiLight_lambda_fde51393_operator_call

// @f4 0x141bb5ee0
namespace ns_NiLight_lambda_515eba8c_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool NiLight_lambda_515eba8c_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, handle);
    return true;
}
}   // namespace ns_NiLight_lambda_515eba8c_operator_call

// @f4 0x141bb5f00
namespace ns_NiLight_lambda_515eba8c_helper_func_cdecl {
// The engine-wide object the registration is sent to.
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool NiLight_lambda_515eba8c_helper_func_cdecl(void* item)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, item);
    return true;
}
}   // namespace ns_NiLight_lambda_515eba8c_helper_func_cdecl

// @f4 0x141bb5f30
namespace ns_NiLight_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char NiLight_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, unsigned char);
void* MemoryManager_UpdateInitState(void*, void*);
void* NiAVObject_dtor(Object*, int);

void* NiLight_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = NiLight_vftable;
    NiAVObject_dtor(apArg1, apArg2);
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
}   // namespace ns_NiLight_scalar_deleting_dtor

// @f4 0x141bb5f90
namespace ns_NiLight_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiLight_ms_RTTI;

class NiLight {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiLight::GetRTTI() const
{
    return &NiLight_ms_RTTI;
}
}   // namespace ns_NiLight_GetRTTI

// @f4 0x142aef240
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiLight {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiLight();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiLight()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiLight);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiLight

// @f4 0x142aef250
namespace ns_init_NiLight_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiLight_ms_RTTI;
extern TypeInfo NiAVObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiLight type by name.  src: STRING "NiLight"
void init_NiLight_ms_RTTI()
{
    NiRTTI_ctor(&NiLight_ms_RTTI, "NiLight", &NiAVObject_ms_RTTI);
}
}   // namespace ns_init_NiLight_ms_RTTI

// @f4 0x142bfe080
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiLight {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiLight()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiLight
