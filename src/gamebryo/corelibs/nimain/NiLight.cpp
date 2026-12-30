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
struct NiLight;
struct Object2;

struct NiLight
{
    uint8_t pad0[0x120];
    int m_kAmb_r;
    int m_kAmb_g;
    int m_kAmb_b;
    int m_kDiff_r;
    int m_kDiff_g;
    int m_kDiff_b;
    int m_kSpec_r;
    int m_kSpec_g;
    int m_kSpec_b;
    int m_fDimmer;
    uint8_t pad148[0x8];
    int ModelBound_m_kCenter_x;
    int ModelBound_m_kCenter_y;
    int ModelBound_m_kCenter_z;
    float ModelBound_m_fRadius;
    void CopyMembers(Object2* apArg2);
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

void NiLight::CopyMembers(Object2* apArg2)
{
    NiAVObject_CopyMembers(this, apArg2);
    apArg2->m144 = m_fDimmer;
    apArg2->m120 = m_kAmb_r;
    apArg2->m124 = m_kAmb_g;
    apArg2->m128 = m_kAmb_b;
    apArg2->m12c = m_kDiff_r;
    apArg2->m130 = m_kDiff_g;
    apArg2->m134 = m_kDiff_b;
    apArg2->m138 = m_kSpec_r;
    apArg2->m13c = m_kSpec_g;
    apArg2->m140 = m_kSpec_b;
    float value = ModelBound_m_fRadius;
    apArg2->m150 = ModelBound_m_kCenter_x;
    apArg2->m154 = ModelBound_m_kCenter_y;
    apArg2->m158 = ModelBound_m_kCenter_z;
    (&apArg2->m15c)[0] = value;
}
}   // namespace ns_NiLight_CopyMembers

// @f4 0x141bb58b0
namespace ns_NiLight_LoadBinary {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class NiBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t m_uiAbsoluteCurrentPos;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct NiStream {
    uint8_t unk000[0x398];
    NiBinaryStream* m_pkIstr;   // 398
    NiBinaryStream* m_pkOstr;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStream* input = stream.m_pkIstr;
    input->m_uiAbsoluteCurrentPos += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(NiStream& stream, const T& value)
{
    NiBinaryStream* output = stream.m_pkOstr;
    output->m_uiAbsoluteCurrentPos += output->Write(&value, sizeof(T));
}

// src: modding community (NiColor: three floats, streamed by its own LoadBinary)
struct NiColor {
    float r;
    float g;
    float b;
};

// src: RTTI (.?AVNiLight@@, an NiAVObject); the fields this function streams
struct NiLight {
    uint8_t unk000[0x120];
    NiColor m_kAmb;    // 120
    NiColor m_kDiff;    // 12C
    NiColor m_kSpec;   // 138
    float m_fDimmer;            // 144
};

void NiAVObject_LoadBinary(NiLight* light, NiStream& stream);   // NiAVObject::LoadBinary
void NiColor_LoadBinary(NiColor* color, NiStream& stream);      // NiColor::LoadBinary

// src: RTTI (slot 27 of NiLight's vtable) and Gamebryo (NiLight::LoadBinary); the base object, the dimmer, then the
// ambient, diffuse and specular colors.
void LoadBinary(NiLight* light, NiStream& stream)
{
    NiAVObject_LoadBinary(light, stream);
    PairLoadBinary(stream, light->m_fDimmer);
    NiColor_LoadBinary(&light->m_kAmb, stream);
    NiColor_LoadBinary(&light->m_kDiff, stream);
    NiColor_LoadBinary(&light->m_kSpec, stream);
}
}   // namespace ns_NiLight_LoadBinary

// @f4 0x141bb5930
void NiAVObject_LinkObject();

void NiLight_LinkObject(void)
{
    NiAVObject_LinkObject();
    return;
}

// @f4 0x141bb5940
void NiAVObject_RegisterStreamables();

void NiLight_RegisterStreamables(void)
{
    NiAVObject_RegisterStreamables();
    return;
}

// @f4 0x141bb5950
namespace ns_NiLight_SaveBinary {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class NiBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t m_uiAbsoluteCurrentPos;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct NiStream {
    uint8_t unk000[0x398];
    NiBinaryStream* m_pkIstr;   // 398
    NiBinaryStream* m_pkOstr;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStream* input = stream.m_pkIstr;
    input->m_uiAbsoluteCurrentPos += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(NiStream& stream, const T& value)
{
    NiBinaryStream* output = stream.m_pkOstr;
    output->m_uiAbsoluteCurrentPos += output->Write(&value, sizeof(T));
}

// src: modding community (NiColor: three floats, streamed by its own SaveBinary)
struct NiColor {
    float r;
    float g;
    float b;
};

// src: RTTI (.?AVNiLight@@, an NiAVObject); the fields this function streams
struct NiLight {
    uint8_t unk000[0x120];
    NiColor m_kAmb;    // 120
    NiColor m_kDiff;    // 12C
    NiColor m_kSpec;   // 138
    float m_fDimmer;            // 144
};

void NiAVObject_SaveBinary(NiLight* light, NiStream& stream);   // NiAVObject::SaveBinary
void NiColor_SaveBinary(const NiColor* color, NiStream& stream);      // NiColor::SaveBinary

// src: RTTI (slot 30 of NiLight's vtable) and Gamebryo (NiLight::SaveBinary); the base object, the dimmer, then the
// ambient, diffuse and specular colors.
void SaveBinary(NiLight* light, NiStream& stream)
{
    NiAVObject_SaveBinary(light, stream);
    PairSaveBinary(stream, light->m_fDimmer);
    NiColor_SaveBinary(&light->m_kAmb, stream);
    NiColor_SaveBinary(&light->m_kDiff, stream);
    NiColor_SaveBinary(&light->m_kSpec, stream);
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
struct NiLight {
    void* m_value;
};

extern "C" char NiLight_vftable;
extern "C" void NiAVObject_dtor(NiLight*);
void NiLight_dtor(NiLight* self) { self->m_value = &NiLight_vftable; NiAVObject_dtor(self); }
}   // namespace ns_NiLight_dtor

// @f4 0x141bb5e30
class NiPointLight;

NiPointLight* NiLight_IsLight(NiPointLight* self)
{
    return self;
}

// @f4 0x141bb5e40
// Copies the tracked counter into this cell and returns the cell.
unsigned int* NiLight_lambda_fde51393_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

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
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool NiLight_lambda_515eba8c_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, handle);
    return true;
}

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
struct NiLight;

struct NiLight
{
    void* m0; // +0x0
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char NiLight_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, unsigned char);
void* MemoryManager_UpdateInitState(void*, void*);
void* NiAVObject_dtor(NiLight*, int);

void* NiLight_scalar_deleting_dtor(NiLight* apArg1, int apArg2)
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
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiLight();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiLight()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiLight);
}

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
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiLight()
{
}
