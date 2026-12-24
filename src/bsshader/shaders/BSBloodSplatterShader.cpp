// Functions of bsshader/shaders/BSBloodSplatterShader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x142833440
namespace ns_BSBloodSplatterShader_RestoreGeometry {
class BSRenderPass;

class BSBloodSplatterShader {
public:
    virtual void RestoreGeometry(BSRenderPass* currentPass);
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSBloodSplatterShader::RestoreGeometry(BSRenderPass* currentPass)
{
}
}   // namespace ns_BSBloodSplatterShader_RestoreGeometry

// @f4 0x142833450
namespace ns_BSBloodSplatterShader_GetTechniqueName {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// src: RTTI (class name)
class BSBloodSplatterShader
{
public:
    void GetTechniqueName(uint32_t technique, char* buffer, uint32_t bufferSize);
};

// Virtual slot 9: writes the technique's name ("BloodSplatter", plus "Flare" for technique 1).
void BSBloodSplatterShader::GetTechniqueName(uint32_t technique, char* buffer, uint32_t bufferSize)
{
    FormatTextBuffer(buffer, bufferSize, "BloodSplatter");
    if (technique == 1)
        strcat_s(buffer, bufferSize, "Flare");
}
}   // namespace ns_BSBloodSplatterShader_GetTechniqueName

// @f4 0x1428337c0
namespace ns_lambda_fcd1d6f3_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_23;
void BSResource_Streamer_RescheduleEntry_TES_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_fcd1d6f3_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_TES_2(BSTSingletonSDMBase_pinstanceS_23 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_fcd1d6f3_operator_call

// @f4 0x142833850
namespace ns_lambda_9af8c162_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_23;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool lambda_9af8c162_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, handle);
    return true;
}
}   // namespace ns_lambda_9af8c162_operator_call

// @f4 0x142833870
namespace ns_lambda_9af8c162_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_23;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool lambda_9af8c162_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, apArg);
	return true;
}
}   // namespace ns_lambda_9af8c162_helper_func_cdecl

// @f4 0x1428338a0
namespace ns_BSBloodSplatterShader_scalar_deleting_dtor {
// Reference: saved FNV nimaterialcolorcontroller.cpp retained-reference deleting cleanup. Target uses global retention and dual vtable ABI prefix.
struct Ref {virtual void slot0();virtual void DeleteThis();long count;};extern Ref* BSBloodSplatterShader_spDefaultFlareTexture;extern void* BSBloodSplatterShader_pInstance;
struct MemoryManager {void UpdateInitState(int*);void Deallocate(void*,bool);};extern MemoryManager MemoryManager_Instance_cbuffer;extern int MemoryManager_Instance_uiinitFence;
extern const unsigned char BSBloodSplatterShader_vftable[],BSBloodSplatterShader_vftable_2[];
// src: RTTI BSBloodSplatterShader primary and BSReloadShaderI groups. Explicit ABI prefix view.
struct BSBloodSplatterShader {const void* vtable0;void* field8;const void* vtable10;void BSShader_dtor();BSBloodSplatterShader* BSBloodSplatterShader_scalar_deleting_dtor(unsigned);};
BSBloodSplatterShader* BSBloodSplatterShader::BSBloodSplatterShader_scalar_deleting_dtor(unsigned flags){vtable0=BSBloodSplatterShader_vftable;vtable10=BSBloodSplatterShader_vftable_2;Ref* p=BSBloodSplatterShader_spDefaultFlareTexture;BSBloodSplatterShader_pInstance=0;if(p){BSBloodSplatterShader_spDefaultFlareTexture=0;if(!_InterlockedDecrement(&p->count))p->DeleteThis();}BSShader_dtor();if(flags&1){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.UpdateInitState(&MemoryManager_Instance_uiinitFence);MemoryManager_Instance_cbuffer.Deallocate(this,false);}return this;}
}   // namespace ns_BSBloodSplatterShader_scalar_deleting_dtor

// @f4 0x142833970
namespace ns_BSShaderUtil_GetXMFromNi {
struct NiTransform {
	__m128 m_Rotate[3];
	__m128 m_Translate; // translation xyz, scale in w
};

namespace DirectX {
struct XMMATRIX {
	__m128 r[4];
};
}

struct ShaderState {
	__m128 unk[0x6b];
	__m128 cameraPos;
};

struct RenderGlobals {
	char unk[0x1b70];
	ShaderState state;
};

struct BSShaderUtil {
	static DirectX::XMMATRIX GetXMFromNi(const NiTransform& kNi);
};

extern __declspec(align(16)) const __m128 DirectX_g_XMOne;
extern RenderGlobals* BSGraphics_pDefaultContext;
extern __declspec(thread) RenderGlobals* BSGraphics_pCurContext;

inline ShaderState* GetState()
{
	if (BSGraphics_pCurContext)
		return &BSGraphics_pCurContext->state;
	return &BSGraphics_pDefaultContext->state;
}

// src: PC_PDB_2019 0x142833970
DirectX::XMMATRIX BSShaderUtil::GetXMFromNi(const NiTransform& kNi)
{
	__m128 trans = kNi.m_Translate;
	ShaderState* s = GetState();
	__m128 scale = _mm_shuffle_ps(trans, trans, 0xff);
	DirectX::XMMATRIX m;
	__m128 t = _mm_sub_ps(trans, s->cameraPos);
	t = _mm_shuffle_ps(t, t, 0x27);
	t = _mm_move_ss(t, DirectX_g_XMOne);
	m.r[1] = _mm_mul_ps(kNi.m_Rotate[1], scale);
	m.r[0] = _mm_mul_ps(kNi.m_Rotate[0], scale);
	m.r[3] = _mm_shuffle_ps(t, t, 0x27);
	m.r[2] = _mm_mul_ps(kNi.m_Rotate[2], scale);
	return m;
}
}   // namespace ns_BSShaderUtil_GetXMFromNi

// @f4 0x1428339f0
namespace ns_ShadowSceneNode_QAverageLightPos {
struct Obj { char m_pad[1]; };
Obj* ShadowSceneNode_QAverageLightPos(Obj* self) { return (Obj*)((char*)self + 0x218); }
}   // namespace ns_ShadowSceneNode_QAverageLightPos

// @f4 0x142833a00
namespace ns_BSShader_QBSGraphicsTexture {
// An object with a pointer at +0x38.
struct Holder
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* m_value;  // 38
};

// Returns the object's pointer at +0x38, or null when there is no object.
void* BSShader_QBSGraphicsTexture(const Holder* a_holder)
{
	return a_holder ? a_holder->m_value : 0;
}
}   // namespace ns_BSShader_QBSGraphicsTexture

// @f4 0x142833a10
namespace ns_ImageSpaceTexture_QIsRenderTarget {
// An object with a signed 32-bit value at +0x10.
struct Signed
{
	void* unk00;
	void* unk08;
	int m_value;  // 10

	int ImageSpaceTexture_QIsRenderTarget();
};

// Is the value zero or more?
int Signed::ImageSpaceTexture_QIsRenderTarget()
{
	return m_value >= 0;
}
}   // namespace ns_ImageSpaceTexture_QIsRenderTarget

// @f4 0x142833a20
namespace ns_BSShaderUtil_SetW {
// Replaces the w component of a with the x component of b.
__m128 BSShaderUtil_SetW(const __m128* a, const __m128* b)
{
    __m128 r = _mm_shuffle_ps(*a, *a, 0x27);
    r = _mm_move_ss(r, *b);
    return _mm_shuffle_ps(r, r, 0x27);
}
}   // namespace ns_BSShaderUtil_SetW
