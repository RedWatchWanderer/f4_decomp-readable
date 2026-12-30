// Functions of bsmain/BSWindModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <windows.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <math.h>
#include "NiPoint3.h"
#include "types/NiParticleSystem.h"
#include "types/NiRTTI.h"

// @f4 0x141cbb870
namespace ns_BSWindModifier_CreateClone {
class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    void MemoryManager_UpdateInitState(int* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern const void* BSWindModifier_vftable[];

class NiCloningProcess;

class NiParticleSystem;
class BSWindModifier
{
public:
    const void* const* vtable;
    void* unk08;
    void* name;
    uint32_t order;
    uint32_t unk1c;
    NiParticleSystem* target;
    bool active;
    uint32_t unk2c;
    float strength;

    BSWindModifier* NiPSysModifier_ctor();
    void NiPSysModifier_CopyMembers(BSWindModifier* clone, NiCloningProcess& process);

    void CopyMembers(BSWindModifier* clone, NiCloningProcess& process)
    {
        NiPSysModifier_CopyMembers(clone, process);
        clone->strength = strength;
    }

    BSWindModifier* CreateClone(NiCloningProcess& process);
};

// src: RTTI (BSWindModifier vtable, slot 26 = NiObject::CreateClone)
// Clones the wind modifier: builds a new one and copies the base modifier data and the strength.
BSWindModifier* BSWindModifier::CreateClone(NiCloningProcess& process)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
    BSWindModifier* clone;
    void* memory = MemoryManager_Instance_cbuffer.Allocate(0x38, 0, false);
    if (memory)
    {
        clone = static_cast<BSWindModifier*>(memory);
        clone->NiPSysModifier_ctor();
        clone->strength = 1.0f;
        clone->vtable = BSWindModifier_vftable;
        clone->order = 0xfa0;
    }
    else
    {
        clone = 0;
    }
    CopyMembers(clone, process);
    return clone;
}
}   // namespace ns_BSWindModifier_CreateClone

// @f4 0x141cbb910
namespace ns_BSWindModifier_CopyMembers {
struct BSWindModifier;
struct Arg1;

struct BSWindModifier
{
	char pad00[0x30];
	unsigned int fStrength;
    void CopyMembers(Arg1* apArg1);
};

struct Arg1
{
	char pad00[0x30];
	unsigned int u30;
};

void NiPSysModifier_CopyMembers();

void BSWindModifier::CopyMembers(Arg1* apArg1)
{
	NiPSysModifier_CopyMembers();
	unsigned int u302 = fStrength;
	apArg1->u30 = u302;
}
}   // namespace ns_BSWindModifier_CopyMembers

// @f4 0x141cbb940
namespace ns_BSWindModifier_LoadBinary {
// A byte stream.  src: reasoned name
struct NiBinaryStream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t m_uiAbsoluteCurrentPos;
};

// The file's stream sits at +0x398.  src: reasoned name
struct NiStream {
    char unknown000[0x398];
    NiBinaryStream* m_pkIstr;
};

// A record with a 4-byte field at +0x30.  src: reasoned name
struct BSWindModifier {
    char unknown000[0x30];
    uint32_t fStrength;

    void BSWindModifier_LoadBinary(NiStream* file);
};

void NiPSysModifier_LoadBinary(BSWindModifier* record, NiStream* file);

// Reads the field from the file after the shared setup.
void BSWindModifier::BSWindModifier_LoadBinary(NiStream* file)
{
    NiPSysModifier_LoadBinary(this, file);
    NiBinaryStream* s = file->m_pkIstr;
    s->m_uiAbsoluteCurrentPos += s->Read(&fStrength, 4);
}
}   // namespace ns_BSWindModifier_LoadBinary

// @f4 0x141cbb990
void NiPSysModifier_LinkObject();

void BSWindModifier_LinkObject(void)
{
    NiPSysModifier_LinkObject();
    return;
}

// @f4 0x141cbb9a0
void NiPSysModifier_RegisterStreamables();

void BSWindModifier_RegisterStreamables(void)
{
    NiPSysModifier_RegisterStreamables();
    return;
}

// @f4 0x141cbb9b0
namespace ns_BSWindModifier_SaveBinary {
// A byte stream.  src: reasoned name
struct NiBinaryStream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t m_uiAbsoluteCurrentPos;
};

// The file's stream sits at +0x3a0.  src: reasoned name
struct NiStream {
    char unknown000[0x3a0];
    NiBinaryStream* m_pkOstr;
};

// A record with a 4-byte field at +0x30.  src: reasoned name
struct BSWindModifier {
    char unknown000[0x30];
    uint32_t fStrength;

    void BSWindModifier_SaveBinary(NiStream* file);
};

void NiPSysModifier_SaveBinary(BSWindModifier* record, NiStream* file);

// Reads the field from the file after the shared setup.
void BSWindModifier::BSWindModifier_SaveBinary(NiStream* file)
{
    NiPSysModifier_SaveBinary(this, file);
    NiBinaryStream* s = file->m_pkOstr;
    s->m_uiAbsoluteCurrentPos += s->Read(&fStrength, 4);
}
}   // namespace ns_BSWindModifier_SaveBinary

// @f4 0x141cbba50
namespace ns_BSWindModifier_CreateObject {
struct Result1;

struct Result1
{
	void** pVtable;
	char pad08[0x10];
	unsigned int u18;
	char pad1c[0x14];
	unsigned int u30;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* BSWindModifier_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifier_ctor(Result1*);

Result1* BSWindModifier_CreateObject()
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x38, 0, false));
	if (r1)
	{
	NiPSysModifier_ctor(r1);
	r1->u30 = 0x3f800000;
	r1->pVtable = BSWindModifier_vftable;
	r1->u18 = 0xfa0;
	return r1;
	}
	return r1;
}
}   // namespace ns_BSWindModifier_CreateObject

// @f4 0x141cbbad0
namespace ns_BSWindModifier_ctor {
struct BSWindModifier
{
	void** pVtable;
	char pad08[0x10];
	unsigned int m_uiOrder;
	char pad1c[0x14];
	unsigned int fStrength;
};
extern void* BSWindModifier_vftable[];
void NiPSysModifier_ctor(BSWindModifier* apThis);

BSWindModifier* BSWindModifier_ctor(BSWindModifier* apThis)
{
	NiPSysModifier_ctor(apThis);
	apThis->pVtable = BSWindModifier_vftable;
	apThis->fStrength = 0x3f800000;
	apThis->m_uiOrder = 0xfa0;
	return apThis;
}
}   // namespace ns_BSWindModifier_ctor

// @f4 0x141cbbb10
namespace ns_BSWindModifier_SetWind {
// A point or direction in space.  src: Gamebryo naming
class NiPoint3 {
public:
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}

    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }

    float x;
    float y;
    float z;
};

float sinf_2(float angle);
float cosf_2(float angle);

// The wind: its direction scaled by its strength.
extern NiPoint3 BSWindModifier_WindDir;
// The height component used for the wind direction.
extern float NiPoint3_ZERO_z;

// Sets the wind from a speed and a compass angle in radians.
void BSWindModifier_SetWind(float speed, float angle)
{
    float strength = speed * 100.0f;
    float y = sinf_2(angle);
    float x = cosf_2(angle);
    BSWindModifier_WindDir = NiPoint3(x, y, NiPoint3_ZERO_z) * strength;
}
}   // namespace ns_BSWindModifier_SetWind

// @f4 0x141cbbba0
namespace ns_BSWindModifier_Update {
// src: reasoned layout. One particle of a particle system (32 bytes).
struct NiParticleInfo {
    NiPoint3 position;  // 00
    float m_fAge;
    float m_fLifeSpan;
    float m_fLastUpdate;    // 14
    float unk18;
    float unk1C;
};

// src: reasoned layout. The particle data a modifier updates.
struct NiPSysData {
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint16_t m_usActive;       // 14
    uint16_t unk16;
    void* unk18;
    void* unk20;
    void* unk28;
    void* m_pkRotations;
    void* pPositions;
    void* pColors;
    void* m_pfRadii;
    void* m_pfSizes;
    void* m_pfRotationAngles;
    void* m_pkRotationAxes;
    void* m_pkSubTextureOffsets;
    void* m_pucTextureIndices;
    void* unk78;
    void* unk80;
    void* unk88;
    NiParticleInfo* m_pkParticleInfo;  // 90
};

extern float BSWindModifier_WindDir;  // the wind direction: x
extern float BSWindModifier_WindDir_y;  // y
extern float BSWindModifier_WindDir_z;  // z

// src: RTTI (.?AVBSWindModifier@@); fields from this function
class BSWindModifier {
public:
    virtual ~BSWindModifier();

    void* unk08;
    void* m_kName_pData;
    void* unk18;
    NiParticleSystem* m_pkTarget;
    void* unk28;
    float strength;  // 30
};

// src: RTTI (slot 40 of BSWindModifier's vtable) and a reasoned name. Pushes every active particle along the wind by
// its age times the modifier's strength.
bool Update(BSWindModifier* modifier, float time, NiPSysData* data)
{
    uint16_t count = data->m_usActive;
    if (count) {
        NiParticleInfo* particle = data->m_pkParticleInfo;
        uint32_t i = count;
        while (i) {
            --i;
            float age = time - particle->m_fLastUpdate;
            float push = (age >= 0.0f ? age : 0.0f) * modifier->strength;
            float wx = BSWindModifier_WindDir * push;
            float wy = BSWindModifier_WindDir_y * push;
            float wz = BSWindModifier_WindDir_z * push;
            NiPoint3 moved = { wx + particle->position.x, wy + particle->position.y, wz + particle->position.z };
            particle->position = moved;
            ++particle;
        }
    }
    return true;
}
}   // namespace ns_BSWindModifier_Update

// @f4 0x141cbbc30
void BSWindModifier_CreateObject();

void CreateNS_BSWindModifier_Create(void)
{
    BSWindModifier_CreateObject();
    return;
}

// @f4 0x141cbbc40
void NiPSysModifier_dtor();

void BSWindModifier_dtor(void)
{
    NiPSysModifier_dtor();
    return;
}

// @f4 0x141cbbc50
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifier_dtor(void*, int);

void* BSWindModifier_scalar_deleting_dtor(void* apArg1, int apArg2)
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

// @f4 0x141cbbcb0
namespace ns_BSWindModifier_GetRTTI {
extern const NiRTTI BSWindModifier_ms_RTTI;

class BSWindModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSWindModifier::GetRTTI() const
{
    return &BSWindModifier_ms_RTTI;
}
}   // namespace ns_BSWindModifier_GetRTTI

// @f4 0x141cbbcc0
namespace ns_BSWindModifier_QStrength {
struct BSWindModifier {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028;
    float fStrength;
    float QStrength();
};

// src: reasoned - float accessor at offset 0x30
float BSWindModifier::QStrength()
{
    return fStrength;
}
}   // namespace ns_BSWindModifier_QStrength

// @f4 0x141cbbcd0
namespace ns_BSWindModifier_SetStrength {
struct BSWindModifier {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028;
    float fStrength;
    void SetStrength(float value);
};

// src: reasoned - float accessor at offset 0x30
void BSWindModifier::SetStrength(float value)
{
    fStrength = value;
}
}   // namespace ns_BSWindModifier_SetStrength

// @f4 0x142af4770
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float BSWindModifier_WindDir;
extern float BSWindModifier_WindDir_y;
extern float BSWindModifier_WindDir_z;

void init_BSWindModifier_WindDir()
{
    BSWindModifier_WindDir = NiPoint3_ZERO;
    BSWindModifier_WindDir_y = NiPoint3_ZERO_y;
    BSWindModifier_WindDir_z = NiPoint3_ZERO_z;
}

// @f4 0x142af47b0
extern uint8_t BSWindModifier_ms_RTTI;
extern uint8_t NiPSysModifier_ms_RTTI;

void NiRTTI_ctor(void* owner, const char* name, void* info);

// Tail-calls NiRTTI_ctor with two static records and the class name "BSWindModifier".
void init_BSWindModifier_ms_RTTI() {
    return NiRTTI_ctor(&BSWindModifier_ms_RTTI, "BSWindModifier", &NiPSysModifier_ms_RTTI);
}
