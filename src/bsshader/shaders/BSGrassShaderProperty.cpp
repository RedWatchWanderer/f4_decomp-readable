// Functions of bsshader/shaders/BSGrassShaderProperty in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x142825580
namespace ns_BSGrassShaderProperty_CopyMembers {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0xf0];
	unsigned int uf0;
	unsigned int uf4;
};

struct Arg1
{
	char pad00[0xf0];
	unsigned int uf0;
	unsigned int uf4;
};

void BSLightingShaderProperty_CopyMembers();

void BSGrassShaderProperty_CopyMembers(Object* apThis, Arg1* apArg1)
{
	BSLightingShaderProperty_CopyMembers();
	apArg1->uf0 = apThis->uf0;
	unsigned int uf42 = apThis->uf4;
	apArg1->uf4 = uf42;
}
}   // namespace ns_BSGrassShaderProperty_CopyMembers

// @f4 0x1428255c0
namespace ns_BSGrassShaderProperty_LoadBinary {
void BSLightingShaderProperty_LoadBinary();

void BSGrassShaderProperty_LoadBinary(void)
{
    BSLightingShaderProperty_LoadBinary();
    return;
}
}   // namespace ns_BSGrassShaderProperty_LoadBinary

// @f4 0x1428255d0
namespace ns_BSGrassShaderProperty_LinkObject {
void BSShaderProperty_LinkObject();

void BSGrassShaderProperty_LinkObject(void)
{
    BSShaderProperty_LinkObject();
    return;
}
}   // namespace ns_BSGrassShaderProperty_LinkObject

// @f4 0x1428255e0
namespace ns_BSGrassShaderProperty_RegisterStreamables {
void BSShaderProperty_RegisterStreamables();

void BSGrassShaderProperty_RegisterStreamables(void)
{
    BSShaderProperty_RegisterStreamables();
    return;
}
}   // namespace ns_BSGrassShaderProperty_RegisterStreamables

// @f4 0x1428255f0
namespace ns_BSGrassShaderProperty_SaveBinary {
void BSShaderProperty_SaveBinary();

void BSGrassShaderProperty_SaveBinary(void)
{
    BSShaderProperty_SaveBinary();
    return;
}
}   // namespace ns_BSGrassShaderProperty_SaveBinary

// @f4 0x142825600
namespace ns_BSGrassShaderProperty_IsEqual {
bool BSGrassShaderProperty_IsEqual(const void* left, const void* right)
{
    return left == right;
}
}   // namespace ns_BSGrassShaderProperty_IsEqual

// @f4 0x142825610
namespace ns_BSGrassShaderProperty_CreateObject {
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* BSGrassShaderProperty_ctor(void* obj);
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);

struct AutoTag {
    uint32_t prev;

    AutoTag(uint32_t v)
    {
        prev = etMemContextS;
        etMemContextS = v;
    }

    ~AutoTag()
    {
        etMemContextS = prev;
    }
};

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

// Allocates and constructs a 0x138-byte object under TLS tag 0x3b.
// src: reasoned name
void* AllocWithTag()
{
    AutoTag guard(0x3b);
    void* obj = MemoryManager_Allocate(GetMemMgr(), 0x138, 0, false);
    if (obj) {
        return BSGrassShaderProperty_ctor(obj);
    }
    return 0;
}
}   // namespace ns_BSGrassShaderProperty_CreateObject

// @f4 0x1428256a0
namespace ns_BSGrassShaderProperty_PostLinkObject {
// src: PC_PDB_2019 0x1428256a0
class NiStream;

class NiObjectNET
{
public:
    virtual void PostLinkObject(NiStream& kStream);
};

class BSLightingShaderProperty : public NiObjectNET
{
};

class BSGrassShaderProperty : public BSLightingShaderProperty
{
public:
    virtual void PostLinkObject(NiStream& kStream) override;
};

// src: PC_PDB_2019 0x1428256a0
void BSGrassShaderProperty::PostLinkObject(NiStream& kStream)
{
    NiObjectNET::PostLinkObject(kStream);
}
}   // namespace ns_BSGrassShaderProperty_PostLinkObject

// @f4 0x142825820
namespace ns_BSGrassShaderProperty_QShader {
int BSGrassShaderProperty_QShader(void* self) { return 4; }
}   // namespace ns_BSGrassShaderProperty_QShader

// @f4 0x142825830
namespace ns_BSGrassShaderProperty_SetFadeParameters {
// Globals holding the two stored float intervals.
extern "C" {
extern float BSGrassShaderProperty_fGrassFadeParameters;
extern float BSGrassShaderProperty_fGrassFadeParameters_1;
extern float BSGrassShaderProperty_fGrassFadeParameters_2;
extern float BSGrassShaderProperty_fGrassFadeParameters_3;
}

// BSGrassShaderProperty_SetFadeParameters: stores two float intervals (start, size) to globals.
// src: reasoned name from the store pattern and float bounds layout
void BSGrassShaderProperty_SetFadeParameters(float a, float b, float c, float d)
{
    BSGrassShaderProperty_fGrassFadeParameters = a;
    BSGrassShaderProperty_fGrassFadeParameters_1 = b - a;
    BSGrassShaderProperty_fGrassFadeParameters_3 = d - c;
    BSGrassShaderProperty_fGrassFadeParameters_2 = c;
}
}   // namespace ns_BSGrassShaderProperty_SetFadeParameters

// @f4 0x142825860
namespace ns_CreateNS_BSGrassShaderProperty_Create {
void BSGrassShaderProperty_CreateObject();

void CreateNS_BSGrassShaderProperty_Create(void)
{
    BSGrassShaderProperty_CreateObject();
    return;
}
}   // namespace ns_CreateNS_BSGrassShaderProperty_Create

// @f4 0x142825870
namespace ns_BSGrassShaderProperty_lambda_62f22f16_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BSGrassShaderProperty_lambda_62f22f16_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_BSGrassShaderProperty_lambda_62f22f16_ctor

// @f4 0x142825880
namespace ns_BSGrassShaderProperty_lambda_62f22f16_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool BSGrassShaderProperty_lambda_62f22f16_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_BSGrassShaderProperty_lambda_62f22f16_operator_call

// @f4 0x142825910
namespace ns_BSGrassShaderProperty_lambda_009c4fe1_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool BSGrassShaderProperty_lambda_009c4fe1_operator_call(void* context, void* const& item)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, item);
    return true;
}
}   // namespace ns_BSGrassShaderProperty_lambda_009c4fe1_operator_call

// @f4 0x142825930
namespace ns_BSGrassShaderProperty_lambda_009c4fe1_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool BSGrassShaderProperty_lambda_009c4fe1_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, apArg);
	return true;
}
}   // namespace ns_BSGrassShaderProperty_lambda_009c4fe1_helper_func_cdecl

// @f4 0x142825960
namespace ns_BSGrassShaderProperty_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSGrassShaderProperty_dtor(void*, int);

void* BSGrassShaderProperty_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSGrassShaderProperty_dtor(apArg1, apArg2);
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
}   // namespace ns_BSGrassShaderProperty_scalar_deleting_dtor

// @f4 0x1428259c0
namespace ns_BSGrassShaderProperty_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSGrassShaderProperty_ms_RTTI;

class BSGrassShaderProperty {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSGrassShaderProperty::GetRTTI() const
{
    return &BSGrassShaderProperty_ms_RTTI;
}
}   // namespace ns_BSGrassShaderProperty_GetRTTI

// @f4 0x1428259d0
namespace ns_BSGrassShaderProperty_QClampMode {
struct Obj {
    char m_pad_0x0[0xf0];
    int m_value;
};

int BSGrassShaderProperty_QClampMode(Obj* self) { return self->m_value; }
}   // namespace ns_BSGrassShaderProperty_QClampMode

// @f4 0x1428259e0
namespace ns_BSGrassShaderProperty_SetClampMode {
// BSGrassShaderProperty: stand-in for the grass shader property whose 32-bit
// flag at offset 0xf0 this setter writes.  src: RTTI (class key), virtual slot 65.
class BSGrassShaderProperty {
public:
    void SetClampMode(uint32_t value);

    uint64_t unk000;        // 0x000
    uint64_t unk008;        // 0x008
    uint64_t unk010;        // 0x010
    uint64_t unk018;        // 0x018
    uint64_t unk020;        // 0x020
    uint64_t unk028;        // 0x028
    uint64_t unk030;        // 0x030
    uint64_t unk038;        // 0x038
    uint64_t unk040;        // 0x040
    uint64_t unk048;        // 0x048
    uint64_t unk050;        // 0x050
    uint64_t unk058;        // 0x058
    uint64_t unk060;        // 0x060
    uint64_t unk068;        // 0x068
    uint64_t unk070;        // 0x070
    uint64_t unk078;        // 0x078
    uint64_t unk080;        // 0x080
    uint64_t unk088;        // 0x088
    uint64_t unk090;        // 0x090
    uint64_t unk098;        // 0x098
    uint64_t unk0A0;        // 0x0a0
    uint64_t unk0A8;        // 0x0a8
    uint64_t unk0B0;        // 0x0b0
    uint64_t unk0B8;        // 0x0b8
    uint64_t unk0C0;        // 0x0c0
    uint64_t unk0C8;        // 0x0c8
    uint64_t unk0D0;        // 0x0d0
    uint64_t unk0D8;        // 0x0d8
    uint64_t unk0E0;        // 0x0e0
    uint64_t unk0E8;        // 0x0e8
    uint32_t unk0F0;        // 0x0f0
};

void BSGrassShaderProperty::SetClampMode(uint32_t value)
{
    unk0F0 = value;
}
}   // namespace ns_BSGrassShaderProperty_SetClampMode

// @f4 0x1428259f0
namespace ns_BSGrassShaderProperty_SetupGeometry {
// Always true (a trivial override).
bool BSGrassShaderProperty_SetupGeometry()
{
    return true;
}
}   // namespace ns_BSGrassShaderProperty_SetupGeometry

// @f4 0x142b4b860
namespace ns_init_BSGrassShaderProperty_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSGrassShaderProperty_ms_RTTI;
extern TypeInfo BSShaderProperty_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSGrassShaderProperty type by name.  src: STRING "BSGrassShaderProperty"
void init_BSGrassShaderProperty_ms_RTTI()
{
    NiRTTI_ctor(&BSGrassShaderProperty_ms_RTTI, "BSGrassShaderProperty", &BSShaderProperty_ms_RTTI);
}
}   // namespace ns_init_BSGrassShaderProperty_ms_RTTI
