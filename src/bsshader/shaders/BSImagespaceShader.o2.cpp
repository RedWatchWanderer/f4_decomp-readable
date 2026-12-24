// Functions of bsshader/shaders/BSImagespaceShader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <stdint.h>

// @f4 0x1428c9000
namespace ns_BSGraphics_Renderer_IsShaderConstantUsed_BSGraphics_ComputeShader {
struct Object {
    char pad00[0x68];
    uint8_t slots[1];  // 68
};

// True when the slot byte at +0x68+index is not 0xff.
bool BSGraphics_Renderer_IsShaderConstantUsed_BSGraphics_ComputeShader(void* context, Object* object, uint32_t index)
{
    return object->slots[index] != 0xFF;
}
}   // namespace ns_BSGraphics_Renderer_IsShaderConstantUsed_BSGraphics_ComputeShader

// @f4 0x1428c900c
namespace ns_BSImagespaceShader_vector_deleting_dtor {
// src: RTTI BSReloadShaderI and BSShader
class BSReloadShaderI
{
public:
    virtual void ReloadShaders(bool reload) = 0;
};

// src: reasoned from the shader stages and the size of the BSShader base
template <class Shader>
struct ShaderTable
{
    size_t hashPolicy;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* sentinel;
    void* allocator;
    Shader** entries;
};

namespace BSGraphics
{
    class VertexShader;
    class PixelShader;
    class HullShader;
    class DomainShader;
    class ComputeShader;
}

class BSShader : public NiRefObject, public BSReloadShaderI
{
public:
    virtual ~BSShader();
    virtual void ReloadShaders(bool reload);

    unsigned int shaderType;
    const char* shaderName;
    ShaderTable<BSGraphics::VertexShader> vertexShaders;
    ShaderTable<BSGraphics::PixelShader> pixelShaders;
    ShaderTable<BSGraphics::HullShader> hullShaders;
    ShaderTable<BSGraphics::DomainShader> domainShaders;
    ShaderTable<BSGraphics::ComputeShader> computeShaders;
};

static_assert(sizeof(BSShader) == 0x118, "ImageSpaceEffect base offset");

// src: RTTI ImageSpaceEffect
class ImageSpaceEffect
{
public:
    virtual ~ImageSpaceEffect();
};

// src: RTTI BSImagespaceShader
// src: PC_PDB_2019 0x1428c8290
// The ImageSpaceEffect destructor entry forwards to the complete shader.
class BSImagespaceShader : public BSShader, public ImageSpaceEffect
{
public:
    virtual ~BSImagespaceShader();
};

// src: RTTI BSImagespaceShader, ImageSpaceEffect destructor entry
// Only the base adjustment is modeled here. The bases own their cleanup.
BSImagespaceShader::~BSImagespaceShader()
{
}
}   // namespace ns_BSImagespaceShader_vector_deleting_dtor

// @f4 0x1428c9020
namespace ns_BSImagespaceShader_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShader_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShader_scalar_deleting_dtor

// @f4 0x1428c9080
namespace ns_BSGraphics_Renderer_ApplyConstantGroupCS {
class Renderer {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    virtual void Unk69();
    virtual void Unk70();
    virtual void Draw(uint32_t pass, uint32_t count, void* item);  // slot 71
};
extern __declspec(thread) Renderer* BSGraphics_pContext;
void BSGraphics_CheckCurrentThread(void* object, void* item);

// Prepares the item (BSGraphics_CheckCurrentThread), then draws it once on this thread's renderer (slot 71).
void BSGraphics_Renderer_ApplyConstantGroupCS(void* object, void* item, uint32_t pass)
{
    BSGraphics_CheckCurrentThread(object, item);
    BSGraphics_pContext->Draw(pass, 1, item);
}
}   // namespace ns_BSGraphics_Renderer_ApplyConstantGroupCS

// @f4 0x1428c9120
namespace ns_BSGraphics_Renderer_GetShaderConstantGroup_BSGraphics_ComputeShader_BSGraphics_ConstantGroupLevel {
struct Result1;
struct Localm18;
class Type;

struct Result1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

struct Localm18
{
	unsigned __int64 u0;
	char pad08[0x8];
};

class Type
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14(unsigned __int64, unsigned int, unsigned int, unsigned int, void*);
};

extern __declspec(thread) unsigned __int64 BSGraphics_pCurContext;
extern __declspec(thread) Type* BSGraphics_pContext;
void BSGraphics_CheckCurrentThread();
Result1* BSGraphics_Context_GetConstantBuffer_BSGraphics_ComputeShader_BSGraphics_ConstantGroupLevel(unsigned __int64, unsigned __int64, unsigned int);

Result1* BSGraphics_Renderer_GetShaderConstantGroup_BSGraphics_ComputeShader_BSGraphics_ConstantGroupLevel(void*, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	Localm18 kLocalm18;
	BSGraphics_CheckCurrentThread();
	Result1* r1 = BSGraphics_Context_GetConstantBuffer_BSGraphics_ComputeShader_BSGraphics_ConstantGroupLevel(BSGraphics_pCurContext, auiArg1, (unsigned int)auiArg2);
	unsigned __int64 v0 = r1->u0;
	if (v0)
	{
	BSGraphics_pContext->V14(v0, 0, 4, 0, &kLocalm18);
	r1->u8 = kLocalm18.u0;
	}
	return r1;
}
}   // namespace ns_BSGraphics_Renderer_GetShaderConstantGroup_BSGraphics_ComputeShader_BSGraphics_ConstantGroupLevel

// @f4 0x142b4fc80
namespace ns_init_BSImagespaceShader_DefaultParam {
struct GlobalObject;
extern GlobalObject BSImagespaceShader_DefaultParam;
void ImageSpaceShaderParam_ctor(GlobalObject* object);
void atexit_BSImagespaceShader_DefaultParam();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BSImagespaceShader_DefaultParam()
{
    ImageSpaceShaderParam_ctor(&BSImagespaceShader_DefaultParam);
    return atexit_atonexit(atexit_BSImagespaceShader_DefaultParam);
}
}   // namespace ns_init_BSImagespaceShader_DefaultParam

// @f4 0x142c0b880
namespace ns_atexit_BSImagespaceShader_DefaultParam {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSImagespaceShader_DefaultParam;
void ImageSpaceShaderParam_dtor(void *object);

void atexit_BSImagespaceShader_DefaultParam() { ImageSpaceShaderParam_dtor(&BSImagespaceShader_DefaultParam); }
}   // namespace ns_atexit_BSImagespaceShader_DefaultParam
