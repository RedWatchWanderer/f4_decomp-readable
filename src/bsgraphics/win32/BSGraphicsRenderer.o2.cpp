// Functions of bsgraphics/win32/BSGraphicsRenderer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include <stdlib.h>
#include <comdef.h>
#include <string.h>
#include <emmintrin.h>
#include "NiTransform.h"
#include <new>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "Setting.h"
#include "BSTArray.h"

// @f4 0x141d120f0
namespace ns_BSGraphics_Renderer_LoadZPrePassShader {
struct BinaryStream { void* implementation; };
struct ShaderFile { void* owner; BinaryStream stream; };
struct ShaderManager;
struct Shader;
struct Buffer;
struct BufferDescription {
    unsigned byteWidth, usage, bindFlags, cpuAccess, miscFlags, stride;
};
struct Device {
    virtual long QueryInterface(const void*, void**) = 0;
    virtual unsigned AddRef() = 0;
    virtual unsigned Release() = 0;
    virtual long CreateBuffer(const BufferDescription*, const void*, Buffer**) = 0;
};

extern Device* BSGraphics_pDevice;
extern ShaderManager BSGraphics_gRenderer;
extern Shader *BSGraphics_pZPrePassShader, *BSGraphics_pAlphaTestZPrePassShader, *BSGraphics_pAlphaTestZPrePassShaderPS, *BSGraphics_pInstancedZPrePassShader, *BSGraphics_pInstancedAlphaTestZPrePassShader, *BSGraphics_pInstancedAlphaTestZPrePassShaderPS, *BSGraphics_pZMergeInstancedZPrePassShader, *BSGraphics_pAlphaTestMergeInstancedZPrePassShader, *BSGraphics_pAlphaTestMergeInstancedZPrePassShaderPS;
extern Buffer *BSGraphics_pZPrePassConstantBuffer, *BSGraphics_pAlphaTestZPrePassConstantBufferPS, *BSGraphics_pMergeInstancedZPrePassConstantBuffer;
extern void BSIOStreamTraits_Read(BinaryStream*, void*, unsigned);
extern Shader* BSGraphics_Renderer_CreateVertexShaderFromStream(ShaderManager*, ShaderFile*);
extern Shader* BSGraphics_Renderer_CreatePixelShaderFromStream(ShaderManager*, ShaderFile*);


static inline void CreateConstants(unsigned byteWidth, Buffer** result)
{
    BufferDescription desc;
    desc.usage = 2;
    desc.bindFlags = 4;
    desc.cpuAccess = 0x10000;
    desc.miscFlags = 0;
    desc.stride = 0;
    desc.byteWidth = byteWidth;
    BSGraphics_pDevice->CreateBuffer(&desc, 0, result);
}

void BSGraphics_Renderer_LoadZPrePassShader(ShaderManager*, ShaderFile* file)
{
    unsigned version = 0, major = 0, minor = 0, stage = 0, flags = 0;
    BSIOStreamTraits_Read(&file->stream, &version, sizeof(version));
    BSIOStreamTraits_Read(&file->stream, &major, sizeof(major));
    BSIOStreamTraits_Read(&file->stream, &minor, sizeof(minor));
    BSIOStreamTraits_Read(&file->stream, &stage, sizeof(stage));
    BSIOStreamTraits_Read(&file->stream, &flags, sizeof(flags));
    if (version == 1 && major == 0 && minor == 0 && stage == 0) {
        BSGraphics_pZPrePassShader = BSGraphics_Renderer_CreateVertexShaderFromStream(&BSGraphics_gRenderer, file);
    } else {
        BSGraphics_pZPrePassShader = 0;
    }
    CreateConstants(80, &BSGraphics_pZPrePassConstantBuffer);

    version = 0;
    major = 0;
    minor = 0;
    stage = 0;
    flags = 0;
    BSIOStreamTraits_Read(&file->stream, &version, sizeof(version));
    BSIOStreamTraits_Read(&file->stream, &major, sizeof(major));
    BSIOStreamTraits_Read(&file->stream, &minor, sizeof(minor));
    BSIOStreamTraits_Read(&file->stream, &stage, sizeof(stage));
    BSIOStreamTraits_Read(&file->stream, &flags, sizeof(flags));
    if (version == 1 && major == 0 && minor == 0 && stage == 1) {
        BSGraphics_pAlphaTestZPrePassShader = BSGraphics_Renderer_CreateVertexShaderFromStream(&BSGraphics_gRenderer, file);
        BSGraphics_pAlphaTestZPrePassShaderPS = BSGraphics_Renderer_CreatePixelShaderFromStream(&BSGraphics_gRenderer, file);
    } else {
        BSGraphics_pAlphaTestZPrePassShader = 0;
    }
    CreateConstants(16, &BSGraphics_pAlphaTestZPrePassConstantBufferPS);

    version = 0;
    major = 0;
    minor = 0;
    stage = 0;
    flags = 0;
    BSIOStreamTraits_Read(&file->stream, &version, sizeof(version));
    BSIOStreamTraits_Read(&file->stream, &major, sizeof(major));
    BSIOStreamTraits_Read(&file->stream, &minor, sizeof(minor));
    BSIOStreamTraits_Read(&file->stream, &stage, sizeof(stage));
    BSIOStreamTraits_Read(&file->stream, &flags, sizeof(flags));
    if (version == 1 && major == 0 && minor == 0 && stage == 0) {
        BSGraphics_pInstancedZPrePassShader = BSGraphics_Renderer_CreateVertexShaderFromStream(&BSGraphics_gRenderer, file);
    } else {
        BSGraphics_pInstancedZPrePassShader = 0;
    }

    version = 0;
    major = 0;
    minor = 0;
    stage = 0;
    flags = 0;
    BSIOStreamTraits_Read(&file->stream, &version, sizeof(version));
    BSIOStreamTraits_Read(&file->stream, &major, sizeof(major));
    BSIOStreamTraits_Read(&file->stream, &minor, sizeof(minor));
    BSIOStreamTraits_Read(&file->stream, &stage, sizeof(stage));
    BSIOStreamTraits_Read(&file->stream, &flags, sizeof(flags));
    if (version == 1 && major == 0 && minor == 0 && stage == 1) {
        BSGraphics_pInstancedAlphaTestZPrePassShader = BSGraphics_Renderer_CreateVertexShaderFromStream(&BSGraphics_gRenderer, file);
        BSGraphics_pInstancedAlphaTestZPrePassShaderPS = BSGraphics_Renderer_CreatePixelShaderFromStream(&BSGraphics_gRenderer, file);
    } else {
        BSGraphics_pInstancedAlphaTestZPrePassShader = 0;
        BSGraphics_pInstancedAlphaTestZPrePassShaderPS = 0;
    }

    version = 0;
    major = 0;
    minor = 0;
    stage = 0;
    flags = 0;
    BSIOStreamTraits_Read(&file->stream, &version, sizeof(version));
    BSIOStreamTraits_Read(&file->stream, &major, sizeof(major));
    BSIOStreamTraits_Read(&file->stream, &minor, sizeof(minor));
    BSIOStreamTraits_Read(&file->stream, &stage, sizeof(stage));
    BSIOStreamTraits_Read(&file->stream, &flags, sizeof(flags));
    if (version == 1 && major == 0 && minor == 0 && stage == 0) {
        BSGraphics_pZMergeInstancedZPrePassShader = BSGraphics_Renderer_CreateVertexShaderFromStream(&BSGraphics_gRenderer, file);
    }
    CreateConstants(112, &BSGraphics_pMergeInstancedZPrePassConstantBuffer);

    version = 0;
    major = 0;
    minor = 0;
    stage = 0;
    flags = 0;
    BSIOStreamTraits_Read(&file->stream, &version, sizeof(version));
    BSIOStreamTraits_Read(&file->stream, &major, sizeof(major));
    BSIOStreamTraits_Read(&file->stream, &minor, sizeof(minor));
    BSIOStreamTraits_Read(&file->stream, &stage, sizeof(stage));
    BSIOStreamTraits_Read(&file->stream, &flags, sizeof(flags));
    if (version == 1 && major == 0 && minor == 0 && stage == 1) {
        BSGraphics_pAlphaTestMergeInstancedZPrePassShader = BSGraphics_Renderer_CreateVertexShaderFromStream(&BSGraphics_gRenderer, file);
        BSGraphics_pAlphaTestMergeInstancedZPrePassShaderPS = BSGraphics_Renderer_CreatePixelShaderFromStream(&BSGraphics_gRenderer, file);
    } else {
        BSGraphics_pAlphaTestMergeInstancedZPrePassShader = 0;
        BSGraphics_pAlphaTestMergeInstancedZPrePassShaderPS = 0;
    }

}
}   // namespace ns_BSGraphics_Renderer_LoadZPrePassShader

// @f4 0x141d125e0
namespace ns_BSGraphics_Renderer_ResetZPrePass {
extern int BSGraphics_ZPrePassDrawDataCount;
extern int BSGraphics_FPZPrePassDrawDataCount;
extern int BSGraphics_AlphaTestZPrePassDrawDataCount;
extern int BSGraphics_FPAlphaTestZPrePassDrawDataCount;
extern int BSGraphics_MergeInstancedZPrePassDrawDataCount;
extern int BSGraphics_AlphaTestMergeInstancedZPrePassDrawDataCount;

int BSGraphics_Renderer_ResetZPrePass()
{
    BSGraphics_ZPrePassDrawDataCount = 0;
    BSGraphics_FPZPrePassDrawDataCount = 0;
    BSGraphics_AlphaTestZPrePassDrawDataCount = 0;
    BSGraphics_FPAlphaTestZPrePassDrawDataCount = 0;
    BSGraphics_MergeInstancedZPrePassDrawDataCount = 0;
    BSGraphics_AlphaTestMergeInstancedZPrePassDrawDataCount = 0;
    return 0;
}
}   // namespace ns_BSGraphics_Renderer_ResetZPrePass

// @f4 0x141d12610
namespace ns_BSGraphics_Renderer_RegisterForZPrePass {
extern std::atomic<uint32_t> BSGraphics_ZPrePassDrawDataCount;
extern unsigned char lambda_1472f570_operator_call_helper[];
extern std::atomic<uint32_t> BSGraphics_FPZPrePassDrawDataCount;

void BSGraphics_Renderer_RegisterForZPrePass(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6, uint64_t arg7, uint64_t arg8)
{
    if (!(static_cast<uint8_t>(arg2) == 0)) {
        const uint32_t atomicValue1 = static_cast<uint32_t>((&BSGraphics_FPZPrePassDrawDataCount)->fetch_add(1));
        if (!(atomicValue1 >= 0x4000)) {
            *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(atomicValue1) << 5) + reinterpret_cast<uintptr_t>(lambda_1472f570_operator_call_helper) + 0x611dbf8) = arg5;
            *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(atomicValue1) << 5) + reinterpret_cast<uintptr_t>(lambda_1472f570_operator_call_helper) + 0x611dbf0) = arg3;
            *reinterpret_cast<uint16_t*>((static_cast<uint64_t>(atomicValue1) << 5) + reinterpret_cast<uintptr_t>(lambda_1472f570_operator_call_helper) + 0x611dc0c) = static_cast<uint16_t>(static_cast<uint32_t>(static_cast<uint16_t>(arg6)));
            *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(atomicValue1) << 5) + reinterpret_cast<uintptr_t>(lambda_1472f570_operator_call_helper) + 0x611dc08) = static_cast<uint32_t>(arg4);
            *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(atomicValue1) << 5) + reinterpret_cast<uintptr_t>(lambda_1472f570_operator_call_helper) + 0x611dc00) = arg7;
            *reinterpret_cast<uint16_t*>((static_cast<uint64_t>(atomicValue1) << 5) + reinterpret_cast<uintptr_t>(lambda_1472f570_operator_call_helper) + 0x611dc0e) = static_cast<uint16_t>(static_cast<uint32_t>(static_cast<uint16_t>(arg8)));
            return;
        }
        return;
    }
    const uint32_t atomicValue1 = static_cast<uint32_t>((&BSGraphics_ZPrePassDrawDataCount)->fetch_add(1));
    if (!(atomicValue1 >= 0x4000)) {
        *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(atomicValue1) << 5) + reinterpret_cast<uintptr_t>(lambda_1472f570_operator_call_helper) + 0x609dbf8) = arg5;
        *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(atomicValue1) << 5) + reinterpret_cast<uintptr_t>(lambda_1472f570_operator_call_helper) + 0x609dbf0) = arg3;
        *reinterpret_cast<uint16_t*>((static_cast<uint64_t>(atomicValue1) << 5) + reinterpret_cast<uintptr_t>(lambda_1472f570_operator_call_helper) + 0x609dc0c) = static_cast<uint16_t>(static_cast<uint32_t>(static_cast<uint16_t>(arg6)));
        *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(atomicValue1) << 5) + reinterpret_cast<uintptr_t>(lambda_1472f570_operator_call_helper) + 0x609dc08) = static_cast<uint32_t>(arg4);
        *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(atomicValue1) << 5) + reinterpret_cast<uintptr_t>(lambda_1472f570_operator_call_helper) + 0x609dc00) = arg7;
        *reinterpret_cast<uint16_t*>((static_cast<uint64_t>(atomicValue1) << 5) + reinterpret_cast<uintptr_t>(lambda_1472f570_operator_call_helper) + 0x609dc0e) = static_cast<uint16_t>(static_cast<uint32_t>(static_cast<uint16_t>(arg8)));
        return;
    }
    return;
}
}   // namespace ns_BSGraphics_Renderer_RegisterForZPrePass

// @f4 0x141d126f0
namespace ns_BSGraphics_Renderer_RegisterForAlphaTestZPrePass {
// rewrite: sign (insights R1780)

// src: PC_PDB_2019 0x141d126f0 (declaration types; members are read and written at byte offsets)

extern uint8_t lambda_1472f570_operator_call_helper[];
extern uint8_t BSGraphics_AlphaTestZPrePassDrawDataCount[];
extern uint8_t BSGraphics_FPAlphaTestZPrePassDrawDataCount[];

void BSGraphics_Renderer_RegisterForAlphaTestZPrePass(uint8_t* self, bool a1, uint8_t* a2, uint32_t a3, uint8_t* a4, uint16_t a5, uint8_t* a6, uint8_t* a7, uint8_t* a8, uint32_t a9, uint16_t a10, uint8_t* a11)
{
    uint32_t v0;
    uint32_t r0;
    uint32_t r1;
    if (((uint8_t)a1 != (uint8_t)0x0)) {
        r0 = _InterlockedExchangeAdd((long*)BSGraphics_FPAlphaTestZPrePassDrawDataCount, 1);
        if (((uint32_t)r0 < 0x4000)) {
            *(uint64_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r0 + ((uint64_t)r0 * (uint64_t)8)) * (uint64_t)8) + (int64_t)lambda_1472f570_operator_call_helper) + 0x6305308) = (uint64_t)a4;
            *(uint64_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r0 + ((uint64_t)r0 * (uint64_t)8)) * (uint64_t)8) + (int64_t)lambda_1472f570_operator_call_helper) + 0x6305300) = (uint64_t)a2;
            *(uint16_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r0 + ((uint64_t)r0 * (uint64_t)8)) * (uint64_t)8) + (int64_t)lambda_1472f570_operator_call_helper) + 0x630531c) = (uint16_t)a5;
            *(uint32_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r0 + ((uint64_t)r0 * (uint64_t)8)) * (uint64_t)8) + (int64_t)lambda_1472f570_operator_call_helper) + 0x6305318) = a3;
            *(uint64_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r0 + ((uint64_t)r0 * (uint64_t)8)) * (uint64_t)8) + (int64_t)lambda_1472f570_operator_call_helper) + 0x6305310) = (uint64_t)a6;
            *(uint64_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r0 + ((uint64_t)r0 * (uint64_t)8)) * (uint64_t)8) + (int64_t)lambda_1472f570_operator_call_helper) + 0x6305320) = (uint64_t)a7;
            *(uint32_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r0 + ((uint64_t)r0 * (uint64_t)8)) * (uint64_t)8) + (int64_t)lambda_1472f570_operator_call_helper) + 0x6305330) = *(uint32_t*)((uint8_t*)(uint8_t*)a11);
            *(uint32_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r0 + ((uint64_t)r0 * (uint64_t)8)) * (uint64_t)8) + (int64_t)lambda_1472f570_operator_call_helper) + 0x6305334) = *(uint32_t*)((uint8_t*)(uint8_t*)a11 + 0x4);
            *(uint32_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r0 + ((uint64_t)r0 * (uint64_t)8)) * (uint64_t)8) + (int64_t)lambda_1472f570_operator_call_helper) + 0x6305338) = *(uint32_t*)((uint8_t*)(uint8_t*)a11 + 0x8);
            *(uint32_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r0 + ((uint64_t)r0 * (uint64_t)8)) * (uint64_t)8) + (int64_t)lambda_1472f570_operator_call_helper) + 0x630533c) = *(uint32_t*)((uint8_t*)(uint8_t*)a11 + 0xc);
            *(uint64_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r0 + ((uint64_t)r0 * (uint64_t)8)) * (uint64_t)8) + (int64_t)lambda_1472f570_operator_call_helper) + 0x6305328) = (uint64_t)a8;
            *(uint32_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r0 + ((uint64_t)r0 * (uint64_t)8)) * (uint64_t)8) + (int64_t)lambda_1472f570_operator_call_helper) + 0x6305340) = a9;
            *(uint16_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r0 + ((uint64_t)r0 * (uint64_t)8)) * (uint64_t)8) + (int64_t)lambda_1472f570_operator_call_helper) + 0x630531e) = (uint16_t)a10;
            return;
        } else {
            return;
        }
    } else {
        r1 = _InterlockedExchangeAdd((long*)BSGraphics_AlphaTestZPrePassDrawDataCount, 1);
        if (((uint32_t)r1 < 0x4000)) {
            *(uint64_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r1 + ((uint64_t)r1 * (uint64_t)8)) * (uint64_t)8) + (int64_t)lambda_1472f570_operator_call_helper) + 0x61e5308) = (uint64_t)a4;
            *(uint64_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r1 + ((uint64_t)r1 * (uint64_t)8)) * (uint64_t)8) + (int64_t)lambda_1472f570_operator_call_helper) + 0x61e5300) = (uint64_t)a2;
            *(uint16_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r1 + ((uint64_t)r1 * (uint64_t)8)) * (uint64_t)8) + (int64_t)lambda_1472f570_operator_call_helper) + 0x61e531c) = (uint16_t)a5;
            *(uint32_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r1 + ((uint64_t)r1 * (uint64_t)8)) * (uint64_t)8) + (int64_t)lambda_1472f570_operator_call_helper) + 0x61e5318) = a3;
            *(uint64_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r1 + ((uint64_t)r1 * (uint64_t)8)) * (uint64_t)8) + (int64_t)lambda_1472f570_operator_call_helper) + 0x61e5310) = (uint64_t)a6;
            *(uint64_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r1 + ((uint64_t)r1 * (uint64_t)8)) * (uint64_t)8) + (int64_t)lambda_1472f570_operator_call_helper) + 0x61e5320) = (uint64_t)a7;
            *(uint32_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r1 + ((uint64_t)r1 * (uint64_t)8)) * (uint64_t)8) + (int64_t)lambda_1472f570_operator_call_helper) + 0x61e5330) = *(uint32_t*)((uint8_t*)(uint8_t*)a11);
            *(uint32_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r1 + ((uint64_t)r1 * (uint64_t)8)) * (uint64_t)8) + (int64_t)lambda_1472f570_operator_call_helper) + 0x61e5334) = *(uint32_t*)((uint8_t*)(uint8_t*)a11 + 0x4);
            *(uint32_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r1 + ((uint64_t)r1 * (uint64_t)8)) * (uint64_t)8) + (int64_t)lambda_1472f570_operator_call_helper) + 0x61e5338) = *(uint32_t*)((uint8_t*)(uint8_t*)a11 + 0x8);
            *(uint32_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r1 + ((uint64_t)r1 * (uint64_t)8)) * (uint64_t)8) + (int64_t)lambda_1472f570_operator_call_helper) + 0x61e533c) = *(uint32_t*)((uint8_t*)(uint8_t*)a11 + 0xc);
            *(uint64_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r1 + ((uint64_t)r1 * (uint64_t)8)) * (uint64_t)8) + (int64_t)lambda_1472f570_operator_call_helper) + 0x61e5328) = (uint64_t)a8;
            *(uint32_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r1 + ((uint64_t)r1 * (uint64_t)8)) * (uint64_t)8) + (int64_t)lambda_1472f570_operator_call_helper) + 0x61e5340) = a9;
            *(uint16_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r1 + ((uint64_t)r1 * (uint64_t)8)) * (uint64_t)8) + (int64_t)lambda_1472f570_operator_call_helper) + 0x61e531e) = (uint16_t)a10;
            v0 = (uint32_t)a10;
        } else {
            v0 = (uint32_t)r1;
        }
        return;
    }
}
}   // namespace ns_BSGraphics_Renderer_RegisterForAlphaTestZPrePass

// @f4 0x141d128a0
namespace ns_BSGraphics_Renderer_RegisterForMergeInstancedZPrePass {
extern std::atomic<uint32_t> BSGraphics_MergeInstancedZPrePassDrawDataCount;
extern unsigned char BSGraphics_pMergeInstancedZPrePassDrawDataA[];

void BSGraphics_Renderer_RegisterForMergeInstancedZPrePass(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    const uint32_t atomicValue1 = static_cast<uint32_t>((&BSGraphics_MergeInstancedZPrePassDrawDataCount)->fetch_add(1));
    if (atomicValue1 >= 0x4000) {
        return;
    }
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uintptr_t>(BSGraphics_pMergeInstancedZPrePassDrawDataA) + ((static_cast<uint64_t>(atomicValue1) + static_cast<uint64_t>(atomicValue1)) * 8)) = arg2;
    *reinterpret_cast<uint16_t*>(reinterpret_cast<uintptr_t>(BSGraphics_pMergeInstancedZPrePassDrawDataA) + ((static_cast<uint64_t>(atomicValue1) + static_cast<uint64_t>(atomicValue1)) * 8) + 0xc) = static_cast<uint16_t>(arg4);
    *reinterpret_cast<uint16_t*>(reinterpret_cast<uintptr_t>(BSGraphics_pMergeInstancedZPrePassDrawDataA) + ((static_cast<uint64_t>(atomicValue1) + static_cast<uint64_t>(atomicValue1)) * 8) + 0xe) = static_cast<uint16_t>(static_cast<uint32_t>(static_cast<uint16_t>(arg5)));
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(BSGraphics_pMergeInstancedZPrePassDrawDataA) + ((static_cast<uint64_t>(atomicValue1) + static_cast<uint64_t>(atomicValue1)) * 8) + 0x8) = static_cast<uint32_t>(arg3);
    return;
}
}   // namespace ns_BSGraphics_Renderer_RegisterForMergeInstancedZPrePass

// @f4 0x141d128f0
namespace ns_BSGraphics_Renderer_RegisterForAlphaTestMergeInstancedZPrePass {
extern std::atomic<uint32_t> BSGraphics_AlphaTestMergeInstancedZPrePassDrawDataCount;
extern unsigned char BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA[];

void BSGraphics_Renderer_RegisterForAlphaTestMergeInstancedZPrePass(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6, uint64_t arg7, uint64_t arg8, uint64_t arg9)
{
    const uint32_t atomicValue1 = static_cast<uint32_t>((&BSGraphics_AlphaTestMergeInstancedZPrePassDrawDataCount)->fetch_add(1));
    if (atomicValue1 >= 0x4000) {
        return;
    }
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(atomicValue1) * 0x38) + reinterpret_cast<uintptr_t>(BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA)) = arg2;
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(atomicValue1) * 0x38) + reinterpret_cast<uintptr_t>(BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA) + 0x18) = arg5;
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(atomicValue1) * 0x38) + reinterpret_cast<uintptr_t>(BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA) + 0x10) = arg4;
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg9);
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(atomicValue1) * 0x38) + reinterpret_cast<uintptr_t>(BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA) + 0x20) = value5;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg9 + 0x4);
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(atomicValue1) * 0x38) + reinterpret_cast<uintptr_t>(BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA) + 0x24) = value7;
    const uint32_t value9 = *reinterpret_cast<const uint32_t*>(arg9 + 0x8);
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(atomicValue1) * 0x38) + reinterpret_cast<uintptr_t>(BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA) + 0x28) = value9;
    const uint32_t value11 = *reinterpret_cast<const uint32_t*>(arg9 + 0xc);
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(atomicValue1) * 0x38) + reinterpret_cast<uintptr_t>(BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA) + 0x8) = static_cast<uint32_t>(arg3);
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(atomicValue1) * 0x38) + reinterpret_cast<uintptr_t>(BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA) + 0x2c) = value11;
    *reinterpret_cast<uint16_t*>((static_cast<uint64_t>(atomicValue1) * 0x38) + reinterpret_cast<uintptr_t>(BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA) + 0xc) = static_cast<uint16_t>(static_cast<uint32_t>(static_cast<uint16_t>(arg6)));
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(atomicValue1) * 0x38) + reinterpret_cast<uintptr_t>(BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA) + 0x30) = static_cast<uint32_t>(arg7);
    *reinterpret_cast<uint16_t*>((static_cast<uint64_t>(atomicValue1) * 0x38) + reinterpret_cast<uintptr_t>(BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA) + 0xe) = static_cast<uint16_t>(static_cast<uint32_t>(static_cast<uint16_t>(arg8)));
    return;
}
}   // namespace ns_BSGraphics_Renderer_RegisterForAlphaTestMergeInstancedZPrePass

// @f4 0x141d12980
namespace ns_BSGraphics_Renderer_DoZPrePass {
// Direct3D 11 layouts (public API facts: vtable slot order and struct fields).
struct BufferDesc
{
    uint32_t byteWidth;
    uint32_t usage;
    uint32_t bindFlags;
    uint32_t cpuAccessFlags;
    uint32_t miscFlags;
    uint32_t structureByteStride;
};

struct MappedSubresource
{
    void* data;
    uint32_t rowPitch;
    uint32_t depthPitch;
};

class GraphicsBuffer
{
public:
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
    virtual void GetDevice();
    virtual void GetPrivateData();
    virtual void SetPrivateData();
    virtual void SetPrivateDataInterface();
    virtual void GetType();
    virtual void SetEvictionPriority();
    virtual void GetEvictionPriority();
    virtual void GetDesc(BufferDesc* desc);
};

class DeviceContext
{
public:
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
    virtual void GetDevice();
    virtual void GetPrivateData();
    virtual void SetPrivateData();
    virtual void SetPrivateDataInterface();
    virtual void VSSetConstantBuffers(uint32_t slot, uint32_t count, GraphicsBuffer* const* buffers);
    virtual void PSSetShaderResources(uint32_t slot, uint32_t count, void* const* views);
    virtual void PSSetShader(void* shader, void* const* instances, uint32_t count);
    virtual void PSSetSamplers(uint32_t slot, uint32_t count, void* const* samplers);
    virtual void VSSetShader(void* shader, void* const* instances, uint32_t count);
    virtual void DrawIndexed();
    virtual void Draw(uint32_t vertexCount, uint32_t startVertex);
    virtual void Map(GraphicsBuffer* resource, uint32_t subresource, uint32_t mapType, uint32_t mapFlags, MappedSubresource* mapped);
    virtual void Unmap(GraphicsBuffer* resource, uint32_t subresource);
    virtual void PSSetConstantBuffers(uint32_t slot, uint32_t count, GraphicsBuffer* const* buffers);
    virtual void IASetInputLayout(void* layout);
    virtual void IASetVertexBuffers(uint32_t slot, uint32_t count, void* const* buffers, const uint32_t* strides, const uint32_t* offsets);
    virtual void IASetIndexBuffer(void* buffer, uint32_t format, uint32_t offset);
    virtual void DrawIndexedInstanced();
    virtual void DrawInstanced();
    virtual void GSSetConstantBuffers();
    virtual void GSSetShader();
    virtual void IASetPrimitiveTopology(uint32_t topology);
    virtual void VSSetShaderResources(uint32_t slot, uint32_t count, void* const* views);
    virtual void VSSetSamplers();
    virtual void Begin();
    virtual void End();
    virtual void GetData();
    virtual void SetPredication();
    virtual void GSSetShaderResources();
    virtual void GSSetSamplers();
    virtual void OMSetRenderTargets();
    virtual void OMSetRenderTargetsAndUnorderedAccessViews();
    virtual void OMSetBlendState();
    virtual void OMSetDepthStencilState();
    virtual void SOSetTargets();
    virtual void DrawAuto();
    virtual void DrawIndexedInstancedIndirect();
    virtual void DrawInstancedIndirect();
    virtual void Dispatch();
    virtual void DispatchIndirect();
    virtual void RSSetState(void* state);
};

struct ShaderObject
{
    void* unk00;
    void* shader;
};

struct ShadowState
{
    uint32_t flags;          // 000
    uint32_t unk004;         // 004
    uint32_t unk008[3];      // 008
    uint32_t unk014;         // 014
    uint32_t unk018;         // 018
    uint32_t unk01C[39];     // 01C
    int32_t unk0B8;          // 0B8
    uint32_t unk0BC[2];      // 0BC
    int32_t unk0C4;          // 0C4
    uint32_t unk0C8[346];    // 0C8
    GraphicsBuffer* vertexConstants2;   // 630
    void* unk638[2];         // 638
    GraphicsBuffer* pixelConstants2;    // 648
    void* unk650[6];         // 650
    int64_t unk680;          // 680
    ShaderObject* vertexShader;   // 688
    void* unk690[2];         // 690
    ShaderObject* pixelShader;    // 6A0
    uint32_t topology;       // 6A8
};

struct RenderContext
{
    uint8_t unk0000[0x1B70];
    ShadowState state;       // 1B70
};

struct StreamedTexture
{
    void* unk00[3];          // 00
    void* view;              // 18
    void* unk20;             // 20
    void** event;            // 28
    uint32_t unk30[5];       // 30
    uint32_t pending;        // 44
    uint8_t unk48[6];        // 48
    volatile uint8_t busy;   // 4E
};

struct StreamedBuffer
{
    void* unk00;             // 00
    void* view;              // 08
    void* unk10[3];          // 10
    void** event;            // 28
    uint32_t pending;        // 30
};

struct TexturePair
{
    void* unk00;             // 00
    StreamedTexture* first;  // 08
    StreamedTexture* second; // 10
};

struct DrawObject
{
    uint8_t unk000[0x70];
    __m128 rotate[3];        // 070
    __m128 translate;        // 0A0
    uint8_t unk0B0[0x98];
    TexturePair* textures;   // 148
    uint8_t unk150[0x20];
    StreamedBuffer* buffer;  // 170
    StreamedTexture* texture;// 178
    uint32_t unk180[8];      // 180
};

struct BatchA { uint64_t unk00[4]; };
struct BatchB { uint64_t unk00[9]; };

struct BatchC
{
    DrawObject* object;      // 00
    uint32_t vertexCount;    // 08
    uint16_t fill;           // 0C
    uint16_t cull;           // 0E
};

struct SurfaceInfo
{
    void* view;              // 00
    uint8_t unk08[0x34];
    uint8_t samplerMode;     // 3C
};

struct LayerInfo
{
    uint8_t unk00[0x2A];
    uint8_t level;           // 2A
};

struct BatchD
{
    DrawObject* object;      // 00
    uint32_t vertexCount;    // 08
    uint16_t fill;           // 0C
    uint16_t cull;           // 0E
    SurfaceInfo* surface;    // 10
    LayerInfo* layer;        // 18
    uint32_t color[4];       // 20
    uint32_t sampler;        // 30
};

struct ConstantsC
{
    __m128 world[4];         // 00
    uint32_t extra[8];       // 40
};

struct ConstantsD
{
    __m128 world[4];         // 00
    uint32_t color[4];       // 40
    uint32_t extra[8];       // 50
};

struct PixelConstantsD
{
    float level;
    float range;
};

struct LoaderOwner
{
    void* unk00;
    void* loader;
};

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* handle, unsigned long ms, int alertable);

extern __declspec(thread) DeviceContext* BSGraphics_pContext;
extern __declspec(thread) RenderContext* BSGraphics_pCurContext;
extern RenderContext* BSGraphics_pDefaultContext;

extern uint32_t BSGraphics_ZPrePassDrawDataCount;
extern uint32_t BSGraphics_FPZPrePassDrawDataCount;
extern uint32_t BSGraphics_AlphaTestZPrePassDrawDataCount;
extern uint32_t BSGraphics_FPAlphaTestZPrePassDrawDataCount;
extern uint32_t BSGraphics_MergeInstancedZPrePassDrawDataCount;
extern uint32_t BSGraphics_AlphaTestMergeInstancedZPrePassDrawDataCount;

extern ShaderObject* BSGraphics_pZPrePassShader;
extern ShaderObject* BSGraphics_pAlphaTestZPrePassShader;
extern ShaderObject* BSGraphics_pAlphaTestZPrePassShaderPS;
extern ShaderObject* BSGraphics_pZMergeInstancedZPrePassShader;
extern ShaderObject* BSGraphics_pAlphaTestMergeInstancedZPrePassShader;
extern ShaderObject* BSGraphics_pAlphaTestMergeInstancedZPrePassShaderPS;
extern GraphicsBuffer* BSGraphics_pZPrePassConstantBuffer;
extern GraphicsBuffer* BSGraphics_pAlphaTestZPrePassConstantBufferPS;
extern GraphicsBuffer* BSGraphics_pMergeInstancedZPrePassConstantBuffer;

extern BatchA BSGraphics_pZPrePassDrawDataA[];
extern BatchA BSGraphics_pFPZPrePassDrawDataA[];
extern BatchC BSGraphics_pMergeInstancedZPrePassDrawDataA[];
extern BatchB BSGraphics_pAlphaTestZPrePassDrawDataA[];
extern BatchB BSGraphics_pFPAlphaTestZPrePassDrawDataA[];
extern BatchD BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA[];

extern void* BSGraphics_RasterStateObject[][3][9][2];
extern void* BSGraphics_SamplerStateObject_0_3_0[][80];
extern LoaderOwner* BSGraphics_pData;
extern uint8_t BSGraphics_gState;
extern const __m128 DirectX_g_XMMask3;
extern const __m128i DirectX_g_XMIdentityR3;

void BSGraphics_SetDirtyStates(int a, int b);
void BSGraphics_State_SetCameraData(void* target, void* source, bool flag, float a, float b);
__declspec(noalias) void BSGraphics_RenderZPrePass(ShadowState* state, BatchA* batch, uint64_t* last, uint16_t* fill, uint16_t* cull);
__declspec(noalias) void BSGraphics_RenderAlphaTestZPrePass(ShadowState* state, BatchB* batch, uint64_t* last, uint16_t* fill, uint16_t* cull, uint64_t* lastTexture);
void BSD3DResourceCreator_EscalatePriorityForResource(void* loader, void* resource, int flag);
void BSD3DResourceCreator_Flush(void* loader, DeviceContext* context);

static inline void WaitForTexture(StreamedTexture* texture, DeviceContext* context)
{
    if (texture)
    {
        if (texture->pending > 0)
            BSD3DResourceCreator_EscalatePriorityForResource(BSGraphics_pData->loader, texture, 0);
        while (texture->busy)
            BSD3DResourceCreator_Flush(BSGraphics_pData->loader, context);
        if (texture->pending > 0)
            WaitForSingleObjectEx(*texture->event, 0xFFFFFFFF, 0);
    }
}

static inline void WaitForBuffer(StreamedBuffer* buffer)
{
    if (buffer->pending > 0)
    {
        BSD3DResourceCreator_EscalatePriorityForResource(BSGraphics_pData->loader, buffer, 1);
        if (buffer->pending > 0)
            WaitForSingleObjectEx(*buffer->event, 0xFFFFFFFF, 0);
    }
}

struct Matrix
{
    __m128 r[4];
};

static inline Matrix Transpose(const Matrix& m)
{
    __m128 t1 = _mm_shuffle_ps(m.r[0], m.r[1], 0x44);
    __m128 t3 = _mm_shuffle_ps(m.r[0], m.r[1], 0xEE);
    __m128 t2 = _mm_shuffle_ps(m.r[2], m.r[3], 0x44);
    __m128 t4 = _mm_shuffle_ps(m.r[2], m.r[3], 0xEE);
    Matrix result;
    result.r[0] = _mm_shuffle_ps(t1, t2, 0x88);
    result.r[1] = _mm_shuffle_ps(t1, t2, 0xDD);
    result.r[2] = _mm_shuffle_ps(t3, t4, 0x88);
    result.r[3] = _mm_shuffle_ps(t3, t4, 0xDD);
    return result;
}

static inline void StoreWorld(__m128* out, const DrawObject* object)
{
    __m128 t = object->translate;
    Matrix m;
    m.r[3] = DirectX_g_XMMask3;
    __m128 scale = _mm_shuffle_ps(t, t, 0xFF);
    m.r[3] = _mm_and_ps(m.r[3], t);
    m.r[3] = _mm_castsi128_ps(_mm_or_si128(_mm_castps_si128(m.r[3]), DirectX_g_XMIdentityR3));
    m.r[0] = _mm_mul_ps(object->rotate[0], scale);
    m.r[2] = _mm_mul_ps(object->rotate[2], scale);
    m.r[1] = _mm_mul_ps(object->rotate[1], scale);
    *(Matrix*)out = Transpose(m);
}

static inline ShadowState* GetState()
{
    RenderContext* rc = BSGraphics_pCurContext;
    return rc ? &rc->state : &BSGraphics_pDefaultContext->state;
}

void BSGraphics_Renderer_DoZPrePass(void* unused, void* firstTarget, void* secondTarget, float a4, float a5, float a6, float a7)
{
    uint64_t last1, last2, lastTexture2, last3, last4, lastTexture4;
    BufferDesc desc5, desc6;
    MappedSubresource mapped5, mapped6;
    void* views5[4];
    void* views6[4];
    if (BSGraphics_ZPrePassDrawDataCount + BSGraphics_FPZPrePassDrawDataCount + BSGraphics_AlphaTestZPrePassDrawDataCount + BSGraphics_FPAlphaTestZPrePassDrawDataCount + BSGraphics_MergeInstancedZPrePassDrawDataCount + BSGraphics_AlphaTestMergeInstancedZPrePassDrawDataCount == 0)
        return;

    ShadowState* state = GetState();
    state->flags &= ~0x20;
    BSGraphics_SetDirtyStates(0, 0);
    if (state->topology != 4)
    {
        state->topology = 4;
        BSGraphics_pContext->IASetPrimitiveTopology(4);
    }

    uint16_t fill = 0xFFFF;
    uint16_t cull = 0xFFFF;

    if (BSGraphics_FPAlphaTestZPrePassDrawDataCount + BSGraphics_FPZPrePassDrawDataCount != 0)
    {
        if (firstTarget)
        {
            BSGraphics_State_SetCameraData(&BSGraphics_gState, firstTarget, true, a4, a5);
            BSGraphics_SetDirtyStates(0, 0);
        }
        if (BSGraphics_pAlphaTestZPrePassShader)
        {
            if (BSGraphics_FPZPrePassDrawDataCount)
            {
                BSGraphics_pContext->VSSetShader(BSGraphics_pZPrePassShader->shader, 0, 0);
                state->vertexShader = BSGraphics_pZPrePassShader;
                BSGraphics_pContext->PSSetShader(0, 0, 0);
                state->pixelShader = 0;
                BSGraphics_pContext->VSSetConstantBuffers(2, 1, &BSGraphics_pZPrePassConstantBuffer);
                state->vertexConstants2 = BSGraphics_pZPrePassConstantBuffer;
                last1 = 0;
                uint32_t count = BSGraphics_FPZPrePassDrawDataCount < 0x4000 ? BSGraphics_FPZPrePassDrawDataCount : 0x4000;
                for (uint32_t i = 0; i < count; ++i)
                    BSGraphics_RenderZPrePass(state, &BSGraphics_pFPZPrePassDrawDataA[i], &last1, &fill, &cull);
            }
            if (BSGraphics_pAlphaTestZPrePassShader && BSGraphics_pAlphaTestZPrePassShaderPS && BSGraphics_FPAlphaTestZPrePassDrawDataCount > 0)
            {
                BSGraphics_pContext->VSSetShader(BSGraphics_pAlphaTestZPrePassShader->shader, 0, 0);
                state->vertexShader = BSGraphics_pAlphaTestZPrePassShader;
                BSGraphics_pContext->PSSetShader(BSGraphics_pAlphaTestZPrePassShaderPS->shader, 0, 0);
                state->pixelShader = BSGraphics_pAlphaTestZPrePassShaderPS;
                BSGraphics_pContext->VSSetConstantBuffers(2, 1, &BSGraphics_pZPrePassConstantBuffer);
                state->vertexConstants2 = BSGraphics_pZPrePassConstantBuffer;
                BSGraphics_pContext->PSSetConstantBuffers(2, 1, &BSGraphics_pAlphaTestZPrePassConstantBufferPS);
                state->pixelConstants2 = BSGraphics_pAlphaTestZPrePassConstantBufferPS;
                last2 = 0;
                lastTexture2 = 0;
                uint32_t count = BSGraphics_FPAlphaTestZPrePassDrawDataCount < 0x4000 ? BSGraphics_FPAlphaTestZPrePassDrawDataCount : 0x4000;
                for (uint32_t i = 0; i < count; ++i)
                    BSGraphics_RenderAlphaTestZPrePass(state, &BSGraphics_pFPAlphaTestZPrePassDrawDataA[i], &last2, &fill, &cull, &lastTexture2);
                state->unk018 |= 1;
                state->unk014 |= 1;
            }
        }
    }

    if (secondTarget)
    {
        BSGraphics_State_SetCameraData(&BSGraphics_gState, secondTarget, true, a6, a7);
        BSGraphics_SetDirtyStates(0, 0);
    }

    if (BSGraphics_pZPrePassShader && BSGraphics_ZPrePassDrawDataCount > 0)
    {
        BSGraphics_pContext->VSSetShader(BSGraphics_pZPrePassShader->shader, 0, 0);
        state->vertexShader = BSGraphics_pZPrePassShader;
        BSGraphics_pContext->PSSetShader(0, 0, 0);
        state->pixelShader = 0;
        BSGraphics_pContext->VSSetConstantBuffers(2, 1, &BSGraphics_pZPrePassConstantBuffer);
        state->vertexConstants2 = BSGraphics_pZPrePassConstantBuffer;
        last3 = 0;
        uint32_t count = BSGraphics_ZPrePassDrawDataCount < 0x4000 ? BSGraphics_ZPrePassDrawDataCount : 0x4000;
        for (uint32_t i = 0; i < count; ++i)
            BSGraphics_RenderZPrePass(state, &BSGraphics_pZPrePassDrawDataA[i], &last3, &fill, &cull);
    }

    if (BSGraphics_pAlphaTestZPrePassShader && BSGraphics_pAlphaTestZPrePassShaderPS && BSGraphics_AlphaTestZPrePassDrawDataCount > 0)
    {
        BSGraphics_pContext->VSSetShader(BSGraphics_pAlphaTestZPrePassShader->shader, 0, 0);
        state->vertexShader = BSGraphics_pAlphaTestZPrePassShader;
        BSGraphics_pContext->PSSetShader(BSGraphics_pAlphaTestZPrePassShaderPS->shader, 0, 0);
        state->pixelShader = BSGraphics_pAlphaTestZPrePassShaderPS;
        BSGraphics_pContext->VSSetConstantBuffers(2, 1, &BSGraphics_pZPrePassConstantBuffer);
        state->vertexConstants2 = BSGraphics_pZPrePassConstantBuffer;
        BSGraphics_pContext->PSSetConstantBuffers(2, 1, &BSGraphics_pAlphaTestZPrePassConstantBufferPS);
        state->pixelConstants2 = BSGraphics_pAlphaTestZPrePassConstantBufferPS;
        last4 = 0;
        lastTexture4 = 0;
        uint32_t count = BSGraphics_AlphaTestZPrePassDrawDataCount < 0x4000 ? BSGraphics_AlphaTestZPrePassDrawDataCount : 0x4000;
        for (uint32_t i = 0; i < count; ++i)
            BSGraphics_RenderAlphaTestZPrePass(state, &BSGraphics_pAlphaTestZPrePassDrawDataA[i], &last4, &fill, &cull, &lastTexture4);
        state->unk018 |= 1;
        state->unk014 |= 1;
    }

    if (BSGraphics_pZMergeInstancedZPrePassShader && BSGraphics_MergeInstancedZPrePassDrawDataCount > 0)
    {
        BSGraphics_pMergeInstancedZPrePassConstantBuffer->GetDesc(&desc5);
        BSGraphics_pContext->VSSetShader(BSGraphics_pZMergeInstancedZPrePassShader->shader, 0, 0);
        state->vertexShader = BSGraphics_pZMergeInstancedZPrePassShader;
        BSGraphics_pContext->PSSetShader(0, 0, 0);
        state->pixelShader = 0;
        BSGraphics_pContext->VSSetConstantBuffers(2, 1, &BSGraphics_pMergeInstancedZPrePassConstantBuffer);
        state->vertexConstants2 = BSGraphics_pMergeInstancedZPrePassConstantBuffer;
        BSGraphics_pContext->IASetInputLayout(0);
        BSGraphics_pContext->IASetIndexBuffer(0, 0, 0);
        BSGraphics_pContext->IASetVertexBuffers(0, 0, 0, 0, 0);
        uint32_t count = BSGraphics_MergeInstancedZPrePassDrawDataCount < 0x4000 ? BSGraphics_MergeInstancedZPrePassDrawDataCount : 0x4000;
        for (uint32_t i = 0; i < count; ++i)
        {
            DrawObject* object = BSGraphics_pMergeInstancedZPrePassDrawDataA[i].object;
            BSGraphics_pContext->Map(BSGraphics_pMergeInstancedZPrePassConstantBuffer, 0, 4, 0, &mapped5);
            ConstantsC* constants = static_cast<ConstantsC*>(mapped5.data);
            StoreWorld(constants->world, object);
            memcpy_s(static_cast<ConstantsC*>(mapped5.data)->extra, desc5.byteWidth, object->unk180, 0x20);
            BSGraphics_pContext->Unmap(BSGraphics_pMergeInstancedZPrePassConstantBuffer, 0);
            TexturePair* pair = object->textures;
            WaitForTexture(pair->first, BSGraphics_pContext);
            views5[0] = pair->first->view;
            WaitForTexture(pair->second, BSGraphics_pContext);
            views5[1] = pair->second->view;
            WaitForTexture(object->texture, BSGraphics_pContext);
            views5[2] = object->texture->view;
            WaitForBuffer(object->buffer);
            views5[3] = object->buffer->view;
            BSGraphics_pContext->VSSetShaderResources(4, 4, views5);
            if (fill != BSGraphics_pMergeInstancedZPrePassDrawDataA[i].fill || cull != BSGraphics_pMergeInstancedZPrePassDrawDataA[i].cull)
            {
                fill = BSGraphics_pMergeInstancedZPrePassDrawDataA[i].fill;
                cull = BSGraphics_pMergeInstancedZPrePassDrawDataA[i].cull;
                BSGraphics_pContext->RSSetState(BSGraphics_RasterStateObject[state->unk0B8][fill][cull][state->unk0C4]);
            }
            BSGraphics_pContext->Draw(BSGraphics_pMergeInstancedZPrePassDrawDataA[i].vertexCount, 0);
        }
        state->unk004 &= 0xFFFFFF0F;
    }

    if (BSGraphics_pAlphaTestMergeInstancedZPrePassShader && BSGraphics_pAlphaTestMergeInstancedZPrePassShaderPS && BSGraphics_AlphaTestMergeInstancedZPrePassDrawDataCount > 0)
    {
        BSGraphics_pContext->VSSetShader(BSGraphics_pAlphaTestMergeInstancedZPrePassShader->shader, 0, 0);
        state->vertexShader = BSGraphics_pAlphaTestMergeInstancedZPrePassShader;
        BSGraphics_pContext->PSSetShader(BSGraphics_pAlphaTestMergeInstancedZPrePassShaderPS->shader, 0, 0);
        state->pixelShader = BSGraphics_pAlphaTestMergeInstancedZPrePassShaderPS;
        BSGraphics_pContext->VSSetConstantBuffers(2, 1, &BSGraphics_pMergeInstancedZPrePassConstantBuffer);
        state->vertexConstants2 = BSGraphics_pMergeInstancedZPrePassConstantBuffer;
        BSGraphics_pContext->PSSetConstantBuffers(2, 1, &BSGraphics_pAlphaTestZPrePassConstantBufferPS);
        state->pixelConstants2 = BSGraphics_pAlphaTestZPrePassConstantBufferPS;
        BSGraphics_pMergeInstancedZPrePassConstantBuffer->GetDesc(&desc6);
        void* lastSampler = 0;
        uint32_t count = BSGraphics_AlphaTestMergeInstancedZPrePassDrawDataCount < 0x4000 ? BSGraphics_AlphaTestMergeInstancedZPrePassDrawDataCount : 0x4000;
        for (uint32_t i = 0; i < count; ++i)
        {
            DrawObject* object = BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA[i].object;
            LayerInfo* layer = BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA[i].layer;
            SurfaceInfo* surface = BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA[i].surface;
            BSGraphics_pContext->Map(BSGraphics_pMergeInstancedZPrePassConstantBuffer, 0, 4, 0, &mapped6);
            StoreWorld(static_cast<ConstantsD*>(mapped6.data)->world, object);
            ConstantsD* constants = static_cast<ConstantsD*>(mapped6.data);
            constants->color[0] = BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA[i].color[0];
            constants->color[1] = BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA[i].color[1];
            constants->color[2] = BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA[i].color[2];
            constants->color[3] = BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA[i].color[3];
            memcpy_s(static_cast<ConstantsD*>(mapped6.data)->extra, desc6.byteWidth, object->unk180, 0x20);
            BSGraphics_pContext->Unmap(BSGraphics_pMergeInstancedZPrePassConstantBuffer, 0);
            TexturePair* pair = object->textures;
            WaitForTexture(pair->first, BSGraphics_pContext);
            views6[0] = pair->first->view;
            WaitForTexture(pair->second, BSGraphics_pContext);
            views6[1] = pair->second->view;
            WaitForTexture(object->texture, BSGraphics_pContext);
            views6[2] = object->texture->view;
            WaitForBuffer(object->buffer);
            views6[3] = object->buffer->view;
            BSGraphics_pContext->VSSetShaderResources(4, 4, views6);
            bool fixed = object->unk180[3] != 0;
            BSGraphics_pContext->Map(BSGraphics_pAlphaTestZPrePassConstantBufferPS, 0, 4, 0, &mapped6);
            static_cast<PixelConstantsD*>(mapped6.data)->level = (float)layer->level * 0.00392156886f + 0.00392152928f;
            static_cast<PixelConstantsD*>(mapped6.data)->range = fixed ? 0.0f : 10000.0f;
            BSGraphics_pContext->Unmap(BSGraphics_pAlphaTestZPrePassConstantBufferPS, 0);
            BSGraphics_pContext->PSSetShaderResources(0, 1, &surface->view);
            void* sampler = BSGraphics_SamplerStateObject_0_3_0[BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA[i].sampler][surface->samplerMode];
            if (lastSampler != sampler)
            {
                lastSampler = sampler;
                BSGraphics_pContext->PSSetSamplers(0, 1, &sampler);
            }
            if (fill != BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA[i].fill || cull != BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA[i].cull)
            {
                fill = BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA[i].fill;
                cull = BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA[i].cull;
                BSGraphics_pContext->RSSetState(BSGraphics_RasterStateObject[state->unk0B8][fill][cull][state->unk0C4]);
            }
            BSGraphics_pContext->Draw(BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA[i].vertexCount, 0);
        }
        state->unk018 |= 1;
        state->unk014 |= 1;
    }

    state->flags |= 8;
    state->unk680 = -1;
}
}   // namespace ns_BSGraphics_Renderer_DoZPrePass

// @f4 0x141d19050
namespace ns_BSGraphics_SaveD3D11TextureToFile {
struct ID3D11Device;
struct ID3D11DeviceContext;
struct ID3D11Resource {};
struct ID3D11Texture2D : ID3D11Resource {};
struct _GUID;
enum DXGI_FORMAT { RGBA8 = 28, BGRA8 = 87, BGRX8 = 88 };
namespace DirectX {
struct Image {
  size_t width, height;
  DXGI_FORMAT format;
  size_t rowPitch, slicePitch;
  unsigned char *pixels;
};
struct TexMetadata {
  size_t width, height, depth, arraySize, mipLevels;
  unsigned miscFlags;
  DXGI_FORMAT format;
  int dimension;
};
class ScratchImage {
  size_t _nimages, _size;
  TexMetadata _metadata;
  Image *_image;
  unsigned char *_memory;

public:
  ScratchImage() : _nimages(0), _size(0), _image(0), _memory(0) {}
  ~ScratchImage() { Release(); }
  void Release();
  const Image *GetImage(size_t, size_t, size_t) const;
};
enum WICCodecs { BMP = 1, JPEG, PNG };
long CaptureTexture(ID3D11Device *, ID3D11DeviceContext *, ID3D11Resource *,
                    ScratchImage &);
long Convert(const Image &, DXGI_FORMAT, unsigned long, float, ScratchImage &);
long SaveToDDSFile(const Image *, size_t, const TexMetadata &, unsigned long,
                   const wchar_t *);
long SaveToTGAFile(const Image &, const wchar_t *);
const _GUID &GetWICCodec(WICCodecs);
long SaveToWICFile(const Image &, unsigned long, const _GUID &,
                   const wchar_t *);
} // namespace DirectX
struct RendererDevice {
  char rendererState[0x48];
  ID3D11Device *device;
  ID3D11DeviceContext *context;
};
extern RendererDevice *BSGraphics_pData;
namespace BSGraphics {
enum TextureFileFormat { Bitmap, Jpeg, Targa, Png, Dds };
// src: PC_PDB_2019 0x141d19050
void SaveD3D11TextureToFile(ID3D11Texture2D *apTexture, const char *apFilename,
                            TextureFileFormat eFormat, bool abSaveAlphaChannel,
                            bool abNoConversion) {
  using namespace DirectX;
  ScratchImage captured;
  CaptureTexture(BSGraphics_pData->device, BSGraphics_pData->context, apTexture,
                 captured);
  wchar_t pfilenameW[260];
  mbstowcs(pfilenameW, apFilename, 260);
  const Image *image = captured.GetImage(0, 0, 0);
  if (abSaveAlphaChannel && image->format == RGBA8) {
    abSaveAlphaChannel = false;
    const unsigned char *row = image->pixels;
    for (size_t y = 0; y < image->height && !abSaveAlphaChannel;
         row += image->rowPitch, ++y) {
      const unsigned char *alpha = row + 3;
      const unsigned char *end = alpha + 4 * image->width;
      for (; alpha < end && !abSaveAlphaChannel; alpha += 4)
        if (*alpha != 255)
          abSaveAlphaChannel = true;
    }
  }
  ScratchImage converted;
  if (!abNoConversion || eFormat != Dds) {
    Convert(*image, abSaveAlphaChannel ? BGRA8 : BGRX8, 0, 0.0f, converted);
    image = converted.GetImage(0, 0, 0);
  }
  switch (eFormat) {
  case Bitmap:
    SaveToWICFile(*image, 0, GetWICCodec(BMP), pfilenameW);
    break;
  case Jpeg:
    SaveToWICFile(*image, 0, GetWICCodec(JPEG), pfilenameW);
    break;
  case Targa:
    SaveToTGAFile(*image, pfilenameW);
    break;
  case Png:
    SaveToWICFile(*image, 0, GetWICCodec(PNG), pfilenameW);
    break;
  case Dds: {
    TexMetadata meta;
    memset(&meta, 0, sizeof(meta));
    meta.width = image->width;
    meta.height = image->height;
    meta.depth = 1;
    meta.arraySize = 1;
    meta.mipLevels = 1;
    meta.format = image->format;
    meta.dimension = 3;
    SaveToDDSFile(image, 1, meta, 0, pfilenameW);
    break;
  }
  }
}
} // namespace BSGraphics
}   // namespace ns_BSGraphics_SaveD3D11TextureToFile

// @f4 0x141d192a0
namespace ns_BSGraphics_DebugPrintLastComError {
extern const char string_1959[];  // "Last Win32 COM error: '%s'"

void BSCoreMessage_DebugString(const char* format, const char* text);

// BSGraphics::`anonymous namespace'::DebugPrintLastComError
void BSGraphics_DebugPrintLastComError()  // src: PC_PDB_2019 0x141d192a0
{
    HRESULT lastError = (HRESULT)GetLastError();
    if (lastError > 0)
        lastError = (HRESULT)((unsigned short)lastError | 0x80070000u);

    _com_error cerr(lastError);
    BSCoreMessage_DebugString(string_1959, cerr.ErrorMessage());
}
}   // namespace ns_BSGraphics_DebugPrintLastComError

// @f4 0x141d19330
namespace ns_BSGraphics_CopyBitmapToClipboard {
// BSGraphics_CopyBitmapToClipboard: copies a .bmp file image to the clipboard as CF_DIB (skipping the 14-byte
// file header). Returns whether the clipboard took the data.

extern "C" __declspec(dllimport) int __stdcall OpenClipboard(void* a_window);
extern "C" __declspec(dllimport) int __stdcall EmptyClipboard();
extern "C" __declspec(dllimport) int __stdcall CloseClipboard();
extern "C" __declspec(dllimport) void* __stdcall SetClipboardData(unsigned int a_format, void* a_memory);
extern "C" __declspec(dllimport) void* __stdcall GlobalAlloc(unsigned int a_flags, unsigned long long a_bytes);
extern "C" __declspec(dllimport) void* __stdcall GlobalLock(void* a_memory);
extern "C" __declspec(dllimport) int __stdcall GlobalUnlock(void* a_memory);
extern "C" __declspec(dllimport) void* __stdcall GlobalFree(void* a_memory);

struct WindowState
{
    unsigned char pad00[0x58];
    void* window;
};

extern WindowState* BSGraphics_pData;

bool BSGraphics_CopyBitmapToClipboard(const unsigned char* a_bitmapFile, unsigned int a_size)
{
    if (!OpenClipboard(BSGraphics_pData->window)) {
        return false;
    }
    if (!EmptyClipboard()) {
        return false;
    }
    a_size -= 14;
    void* memory = GlobalAlloc(2, a_size);
    if (!memory) {
        return false;
    }
    void* locked = GlobalLock(memory);
    memcpy(locked, a_bitmapFile + 14, a_size);
    GlobalUnlock(memory);
    if (!SetClipboardData(8, memory)) {
        CloseClipboard();
        return false;
    }
    CloseClipboard();
    GlobalFree(memory);
    return true;
}
}   // namespace ns_BSGraphics_CopyBitmapToClipboard

// @f4 0x141d19400
namespace ns_BSGraphics_GetShaderDesc {
struct D3D11_SHADER_DESC
{
    unsigned int Version;
    const char* Creator;
    unsigned int Flags;
    unsigned int ConstantBuffers;
    unsigned int BoundResources;
    unsigned int InputParameters;
};

struct D3D11_SIGNATURE_PARAMETER_DESC
{
    const char* SemanticName;
    unsigned int SemanticIndex;
    unsigned int Register;
    unsigned int SystemValueType;
    unsigned int ComponentType;
    unsigned char Mask;
    unsigned char ReadWriteMask;
    unsigned int Stream;
    unsigned int MinPrecision;
};

struct ID3D11ShaderReflection
{
    virtual long QueryInterface(const void*, void**) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
    virtual long GetDesc(D3D11_SHADER_DESC*) = 0;
    virtual void* GetConstantBufferByIndex(unsigned int) = 0;
    virtual void* GetConstantBufferByName(const char*) = 0;
    virtual long GetResourceBindingDesc(unsigned int, void*) = 0;
    virtual long GetInputParameterDesc(unsigned int, D3D11_SIGNATURE_PARAMETER_DESC*) = 0;
};

unsigned __int64 BSGraphics_GetShaderDesc(ID3D11ShaderReflection* reflection, const D3D11_SHADER_DESC& shader)
{
    struct Attribute
    {
        const char* semantic;
        unsigned int index;
        unsigned __int64 mask;
    };
    bool present[10] = {};
    const Attribute attributes[] = {
        {"POSITION", 0, 0x0040100000000000ull},
        {"TEXCOORD", 0, 0x0080200000000f00ull},
        {"TEXCOORD", 1, 0x010040000000f000ull},
        {"NORMAL", 0, 0x02008000000f0000ull},
        {"BINORMAL", 0, 0x0401000000f00000ull},
        {"COLOR", 0, 0x080200000f000000ull},
        {"BLENDWEIGHT", 0, 0x10040000f0000000ull},
        {"TEXCOORD", 3, 0x2008000f00000000ull},
        {"TEXCOORD", 2, 0x401000f000000000ull},
        {"TEXCOORD", 4, 0x80200f0000000000ull}
    };
    for (unsigned int input = 0; input < shader.InputParameters; ++input) {
        D3D11_SIGNATURE_PARAMETER_DESC desc;
        reflection->GetInputParameterDesc(input, &desc);
        for (unsigned int attr = 0; attr < 10; ++attr) {
            if (strcmp(desc.SemanticName, attributes[attr].semantic) == 0 &&
                desc.SemanticIndex == attributes[attr].index) {
                present[attr] = true;
                break;
            }
        }
    }

    if (present[7])
        present[8] = false;
    unsigned __int64 mask = 0xff;
    for (unsigned int attr = 0; attr < 10; ++attr) {
        if (present[attr])
            mask |= attributes[attr].mask;
    }
    return mask;
}
}   // namespace ns_BSGraphics_GetShaderDesc

// @f4 0x141d196d0
namespace ns_BSGraphics_CreateConstantTable_BSGraphicsRenderer {
// Binds a shader's constant buffers by name ("PerTechnique", "PerMaterial", "PerGeometry"):
// stores each buffer's size in 16-byte registers and, for every used variable whose name
// matches one of the shader's constant names, the variable's register offset.

// Direct3D 11 reflection interfaces, only the slots used here (layout from the public API).
struct D3D11_SHADER_DESC_PART
{
	uint32_t Version;
	const char* Creator;
	uint32_t Flags;
	uint32_t ConstantBuffers; // 0x14
};

struct D3D11_SHADER_BUFFER_DESC
{
	const char* Name;
	uint32_t Type;
	uint32_t Variables; // 0x0C
	uint32_t Size;      // 0x10
	uint32_t uFlags;
};

struct D3D11_SHADER_VARIABLE_DESC
{
	const char* Name;
	uint32_t StartOffset; // 0x08
	uint32_t Size;
	uint32_t uFlags;      // 0x10
	void* DefaultValue;
	uint32_t StartTexture;
	uint32_t TextureSize;
	uint32_t StartSampler;
	uint32_t SamplerSize;
};

struct ID3D11ShaderReflectionVariable
{
	virtual long GetDesc(D3D11_SHADER_VARIABLE_DESC* desc) = 0;
};

struct ID3D11ShaderReflectionConstantBuffer
{
	virtual long GetDesc(D3D11_SHADER_BUFFER_DESC* desc) = 0;
	virtual ID3D11ShaderReflectionVariable* GetVariableByIndex(uint32_t index) = 0;
};

struct ID3D11ShaderReflection
{
	virtual long QueryInterface(const void* iid, void** object) = 0;
	virtual unsigned long AddRef() = 0;
	virtual unsigned long Release() = 0;
	virtual long GetDesc(void* desc) = 0;
	virtual ID3D11ShaderReflectionConstantBuffer* GetConstantBufferByIndex(uint32_t index) = 0;
};

struct ConstantBufferInfo_BSGraphics_CreateConstantTable_BSGraphicsRenderer
{
	uint64_t registerCount;
	uint64_t unk08;
	uint64_t unk10;
};

struct Shader_BSGraphics_CreateConstantTable_BSGraphicsRenderer
{
	uint8_t pad00[0x18];
	ConstantBufferInfo_BSGraphics_CreateConstantTable_BSGraphicsRenderer buffers[3]; // 0x18
	uint64_t unk60;
	uint8_t constantOffsets[32];                 // 0x68
};

void BSGraphics_CreateConstantTable_BSGraphicsRenderer(Shader_BSGraphics_CreateConstantTable_BSGraphicsRenderer* shader, ID3D11ShaderReflection* reflection, const D3D11_SHADER_DESC_PART* desc, uint32_t constantCount, const char* (*GetConstantName)(uint32_t index))
{
	ID3D11ShaderReflectionConstantBuffer* buffers[3];
	buffers[0] = 0;
	buffers[1] = 0;
	buffers[2] = 0;
	for (uint32_t i = 0; i < desc->ConstantBuffers; ++i)
	{
		ID3D11ShaderReflectionConstantBuffer* buffer = reflection->GetConstantBufferByIndex(i);
		D3D11_SHADER_BUFFER_DESC bufferDesc;
		buffer->GetDesc(&bufferDesc);
		if (!strncmp("PerTechnique", bufferDesc.Name, 10))
			buffers[0] = buffer;
		if (!strncmp("PerMaterial", bufferDesc.Name, 10))
			buffers[1] = buffer;
		if (!strncmp("PerGeometry", bufferDesc.Name, 10))
			buffers[2] = buffer;
	}

	memset(shader->constantOffsets, 0xFF, sizeof(shader->constantOffsets));
	for (uint32_t b = 0; b < 3; ++b)
	{
		ID3D11ShaderReflectionConstantBuffer* buffer = buffers[b];
		if (buffer)
		{
			D3D11_SHADER_BUFFER_DESC bufferDesc;
			buffer->GetDesc(&bufferDesc);
			for (uint32_t v = 0; v < bufferDesc.Variables; ++v)
			{
				ID3D11ShaderReflectionVariable* variable = buffer->GetVariableByIndex(v);
				D3D11_SHADER_VARIABLE_DESC variableDesc;
				variable->GetDesc(&variableDesc);
				uint32_t k;
				for (k = 0; k < constantCount; ++k)
				{
					const char* variableName = variableDesc.Name;
					const char* constantName = GetConstantName(k);
					if (!strcmp(constantName, variableName))
						break;
				}
				if (k < constantCount && (variableDesc.uFlags & 2))
					shader->constantOffsets[k] = (uint8_t)(variableDesc.StartOffset >> 2);
			}
			shader->buffers[b].registerCount = (bufferDesc.Size + 15) >> 4;
		}
		else
			shader->buffers[b].registerCount = 0;
	}
}
}   // namespace ns_BSGraphics_CreateConstantTable_BSGraphicsRenderer

// @f4 0x141d19910
namespace ns_BSGraphics_CreateShaderCache_char_u_int_BSGraphics_VertexShader {
extern "C" int BSsprintf_char_u_int64_char(char* buffer, size_t size, const char* format, ...);
extern "C" char BSGraphics_bShaderCache_uValue_str;

extern "C" __declspec(dllimport) void* __stdcall CreateFileA(const char* name, uint32_t access, uint32_t share, void* sa, uint32_t disposition, uint32_t flags, void* template_);
extern "C" __declspec(dllimport) int __stdcall WriteFile(void* file, const void* buffer, uint32_t bytes, uint32_t* written, void* overlapped);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);

struct Cls {
    uint8_t unk00[0x10];
    uint32_t unk10;
};

extern "C" void BSGraphics_CreateShaderCache_char_u_int_BSGraphics_VertexShader(const char* name, uint32_t id, Cls* data)
{
    if (BSGraphics_bShaderCache_uValue_str == 0) {
        return;
    }
    char path[0x104];
    BSsprintf_char_u_int64_char(path, 0x104, "Data/ShaderCache/%s%X.vsc", name, id);
    void* file = CreateFileA(path, 0x40000000U, 0, nullptr, 2, 0x80, nullptr);
    if (file == reinterpret_cast<void*>(-1)) {
        return;
    }
    uint32_t written;
    uint32_t size = data->unk10 + 0x88;
    WriteFile(file, &size, 4, &written, nullptr);
    WriteFile(file, data, size, &written, nullptr);
    CloseHandle(file);
}
}   // namespace ns_BSGraphics_CreateShaderCache_char_u_int_BSGraphics_VertexShader

// @f4 0x141d19a00
#pragma push_macro("FILE_ATTRIBUTE_NORMAL")
#pragma push_macro("GENERIC_READ")
#pragma push_macro("INVALID_HANDLE_VALUE")
#pragma push_macro("OPEN_EXISTING")
namespace ns_BSGraphics_IsCacheFileValid {
// Win32 declarations (the kit has no Windows SDK).
typedef void* HANDLE;
typedef unsigned long DWORD;
typedef int BOOL;

struct FILETIME
{
    DWORD dwLowDateTime;
    DWORD dwHighDateTime;
};

struct BY_HANDLE_FILE_INFORMATION
{
    DWORD dwFileAttributes;
    FILETIME ftCreationTime;
    FILETIME ftLastAccessTime;
    FILETIME ftLastWriteTime;
    DWORD dwVolumeSerialNumber;
    DWORD nFileSizeHigh;
    DWORD nFileSizeLow;
    DWORD nNumberOfLinks;
    DWORD nFileIndexHigh;
    DWORD nFileIndexLow;
};

struct SECURITY_ATTRIBUTES;

extern "C" __declspec(dllimport) HANDLE __stdcall CreateFileA(const char* lpFileName, DWORD dwDesiredAccess,
    DWORD dwShareMode, SECURITY_ATTRIBUTES* lpSecurityAttributes, DWORD dwCreationDisposition,
    DWORD dwFlagsAndAttributes, HANDLE hTemplateFile);
extern "C" __declspec(dllimport) BOOL __stdcall GetFileInformationByHandle(HANDLE hFile,
    BY_HANDLE_FILE_INFORMATION* lpFileInformation);
extern "C" __declspec(dllimport) long __stdcall CompareFileTime(const FILETIME* lpFileTime1, const FILETIME* lpFileTime2);
extern "C" __declspec(dllimport) BOOL __stdcall CloseHandle(HANDLE hObject);

#define INVALID_HANDLE_VALUE ((HANDLE)(__int64)-1)
#define GENERIC_READ 0x80000000
#define OPEN_EXISTING 3
#define FILE_ATTRIBUTE_NORMAL 0x80

namespace BSGraphics
{
    void* IsCacheFileValid(const char* apCacheFilename, const char* apShaderFilename);
}

// src: PC_PDB_2019 0x141d19a00
// Opens the shader cache file; if its shader source is newer, closes it again and returns INVALID_HANDLE_VALUE.
void* BSGraphics::IsCacheFileValid(const char* apCacheFilename, const char* apShaderFilename)
{
    HANDLE hCacheFile = CreateFileA(apCacheFilename, GENERIC_READ, 0, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    if (hCacheFile != INVALID_HANDLE_VALUE)
    {
        HANDLE hShaderFile = CreateFileA(apShaderFilename, GENERIC_READ, 0, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
        if (hShaderFile != INVALID_HANDLE_VALUE)
        {
            BY_HANDLE_FILE_INFORMATION cacheInfo;
            BY_HANDLE_FILE_INFORMATION shaderInfo;
            GetFileInformationByHandle(hCacheFile, &cacheInfo);
            GetFileInformationByHandle(hShaderFile, &shaderInfo);
            if (CompareFileTime(&shaderInfo.ftLastWriteTime, &cacheInfo.ftLastWriteTime) == 1)
            {
                CloseHandle(hCacheFile);
                hCacheFile = INVALID_HANDLE_VALUE;
            }
            CloseHandle(hShaderFile);
        }
    }
    return hCacheFile;
}
}   // namespace ns_BSGraphics_IsCacheFileValid
#pragma pop_macro("FILE_ATTRIBUTE_NORMAL")
#pragma pop_macro("GENERIC_READ")
#pragma pop_macro("INVALID_HANDLE_VALUE")
#pragma pop_macro("OPEN_EXISTING")

// @f4 0x141d19af0
namespace ns_BSGraphics_CreateVertexShaderFromCache {
// src: strings "Data/ShaderCache/%s%X.vsc" and "Data/Shaders/%s": loads a compiled vertex shader from the shader
// cache unless the source file is newer, then creates the shader object on the render device.

struct FileTime {
    uint32_t low;
    uint32_t high;
};

struct FileInformation {
    uint32_t attributes;
    FileTime creationTime;
    FileTime lastAccessTime;
    FileTime lastWriteTime;
    uint32_t volumeSerialNumber;
    uint32_t sizeHigh;
    uint32_t sizeLow;
    uint32_t links;
    uint32_t indexHigh;
    uint32_t indexLow;
};

extern "C" __declspec(dllimport) void* __stdcall CreateFileA(const char* name, uint32_t access, uint32_t share,
    void* security, uint32_t disposition, uint32_t attributes, void* templateFile);
extern "C" __declspec(dllimport) int __stdcall GetFileInformationByHandle(void* file, FileInformation* info);
extern "C" __declspec(dllimport) long __stdcall CompareFileTime(const FileTime* a, const FileTime* b);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);
extern "C" __declspec(dllimport) int __stdcall ReadFile(void* file, void* buffer, uint32_t size, uint32_t* read,
    void* overlapped);

int FormatTextBuffer(char* buffer, uint64_t size, const char* format, ...);

class MemoryManager
{
public:
    void Deallocate(void* memory, bool aligned);
};
MemoryManager* MemoryManager_Instance();

struct RenderDevice {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11();
    virtual long CreateVertexShader(const void* code, uint64_t length, void* linkage, void** shader);
};
extern RenderDevice* BSGraphics_pDevice;

struct VertexShader {
    char pad00[8];
    void* shader;
    uint32_t length;
    char pad14[0x74];
    char code[1];
};
VertexShader* BSGraphics_AllocateUCodeBuffer(uint32_t size);

extern bool BSGraphics_bShaderCache_uValue_str;
extern "C" const char string_1960[];
extern "C" const char string_1961[];

VertexShader* BSGraphics_CreateVertexShaderFromCache(const char* name, const char* prefix, uint32_t id)
{
    VertexShader* result = 0;
    if (BSGraphics_bShaderCache_uValue_str) {
        char cachePath[0x104];
        char sourcePath[0x104];
        FormatTextBuffer(cachePath, 0x104, string_1960, prefix, id);
        FormatTextBuffer(sourcePath, 0x104, string_1961, name);
        void* file = CreateFileA(cachePath, 0x80000000, 0, 0, 3, 0x80, 0);
        if (file != (void*)-1) {
            void* source = CreateFileA(sourcePath, 0x80000000, 0, 0, 3, 0x80, 0);
            if (source != (void*)-1) {
                FileInformation cacheInfo;
                FileInformation sourceInfo;
                GetFileInformationByHandle(file, &cacheInfo);
                GetFileInformationByHandle(source, &sourceInfo);
                if (CompareFileTime(&sourceInfo.lastWriteTime, &cacheInfo.lastWriteTime) == 1) {
                    CloseHandle(file);
                    file = (void*)-1;
                }
                CloseHandle(source);
            }
            if (file != (void*)-1) {
                uint32_t size = 0;
                uint32_t read;
                if (ReadFile(file, &size, 4, &read, 0) && read == 4) {
                    result = BSGraphics_AllocateUCodeBuffer(size);
                    if (ReadFile(file, result, size, &read, 0) && read == size) {
                        BSGraphics_pDevice->CreateVertexShader(result->code, result->length, 0, &result->shader);
                    } else {
                        MemoryManager_Instance()->Deallocate(result, false);
                        result = 0;
                    }
                }
                CloseHandle(file);
            }
        }
    }
    return result;
}
}   // namespace ns_BSGraphics_CreateVertexShaderFromCache

// @f4 0x141d19d20
namespace ns_BSGraphics_CreateConstantTable_BSGraphicsRenderer_2 {
// Binds a shader's constant buffers by name ("PerTechnique", "PerMaterial", "PerGeometry"):
// stores each buffer's size in 16-byte registers and, for every used variable whose name
// matches one of the shader's constant names, the variable's register offset.

// Direct3D 11 reflection interfaces, only the slots used here (layout from the public API).
struct D3D11_SHADER_DESC_PART
{
	uint32_t Version;
	const char* Creator;
	uint32_t Flags;
	uint32_t ConstantBuffers; // 0x14
};

struct D3D11_SHADER_BUFFER_DESC
{
	const char* Name;
	uint32_t Type;
	uint32_t Variables; // 0x0C
	uint32_t Size;      // 0x10
	uint32_t uFlags;
};

struct D3D11_SHADER_VARIABLE_DESC
{
	const char* Name;
	uint32_t StartOffset; // 0x08
	uint32_t Size;
	uint32_t uFlags;      // 0x10
	void* DefaultValue;
	uint32_t StartTexture;
	uint32_t TextureSize;
	uint32_t StartSampler;
	uint32_t SamplerSize;
};

struct ID3D11ShaderReflectionVariable
{
	virtual long GetDesc(D3D11_SHADER_VARIABLE_DESC* desc) = 0;
};

struct ID3D11ShaderReflectionConstantBuffer
{
	virtual long GetDesc(D3D11_SHADER_BUFFER_DESC* desc) = 0;
	virtual ID3D11ShaderReflectionVariable* GetVariableByIndex(uint32_t index) = 0;
};

struct ID3D11ShaderReflection
{
	virtual long QueryInterface(const void* iid, void** object) = 0;
	virtual unsigned long AddRef() = 0;
	virtual unsigned long Release() = 0;
	virtual long GetDesc(void* desc) = 0;
	virtual ID3D11ShaderReflectionConstantBuffer* GetConstantBufferByIndex(uint32_t index) = 0;
};

struct ConstantBufferInfo_BSGraphics_CreateConstantTable_BSGraphicsRenderer_2
{
	uint64_t registerCount;
	uint64_t unk08;
	uint64_t unk10;
};

struct Shader_BSGraphics_CreateConstantTable_BSGraphicsRenderer_2
{
	uint8_t pad00[0x18];
	ConstantBufferInfo_BSGraphics_CreateConstantTable_BSGraphicsRenderer_2 buffers[3]; // 0x18
	uint64_t unk60;
	uint8_t constantOffsets[32];                 // 0x68
};

void BSGraphics_CreateConstantTable_BSGraphicsRenderer_2(Shader_BSGraphics_CreateConstantTable_BSGraphicsRenderer_2* shader, ID3D11ShaderReflection* reflection, const D3D11_SHADER_DESC_PART* desc, uint32_t constantCount, const char* (*GetConstantName)(uint32_t index))
{
	ID3D11ShaderReflectionConstantBuffer* buffers[3];
	buffers[0] = 0;
	buffers[1] = 0;
	buffers[2] = 0;
	for (uint32_t i = 0; i < desc->ConstantBuffers; ++i)
	{
		ID3D11ShaderReflectionConstantBuffer* buffer = reflection->GetConstantBufferByIndex(i);
		D3D11_SHADER_BUFFER_DESC bufferDesc;
		buffer->GetDesc(&bufferDesc);
		if (!strncmp("PerTechnique", bufferDesc.Name, 10))
			buffers[0] = buffer;
		if (!strncmp("PerMaterial", bufferDesc.Name, 10))
			buffers[1] = buffer;
		if (!strncmp("PerGeometry", bufferDesc.Name, 10))
			buffers[2] = buffer;
	}

	memset(shader->constantOffsets, 0xFF, sizeof(shader->constantOffsets));
	for (uint32_t b = 0; b < 3; ++b)
	{
		ID3D11ShaderReflectionConstantBuffer* buffer = buffers[b];
		if (buffer)
		{
			D3D11_SHADER_BUFFER_DESC bufferDesc;
			buffer->GetDesc(&bufferDesc);
			for (uint32_t v = 0; v < bufferDesc.Variables; ++v)
			{
				ID3D11ShaderReflectionVariable* variable = buffer->GetVariableByIndex(v);
				D3D11_SHADER_VARIABLE_DESC variableDesc;
				variable->GetDesc(&variableDesc);
				uint32_t k;
				for (k = 0; k < constantCount; ++k)
				{
					const char* variableName = variableDesc.Name;
					const char* constantName = GetConstantName(k);
					if (!strcmp(constantName, variableName))
						break;
				}
				if (k < constantCount && (variableDesc.uFlags & 2))
					shader->constantOffsets[k] = (uint8_t)(variableDesc.StartOffset >> 2);
			}
			shader->buffers[b].registerCount = (bufferDesc.Size + 15) >> 4;
		}
		else
			shader->buffers[b].registerCount = 0;
	}
}
}   // namespace ns_BSGraphics_CreateConstantTable_BSGraphicsRenderer_2

// @f4 0x141d19f60
namespace ns_BSGraphics_CreateShaderCache_char_u_int_BSGraphics_HullShader {
typedef void* HANDLE;

extern "C" __declspec(dllimport) HANDLE __stdcall CreateFileA(const char* fileName, unsigned long access,
    unsigned long shareMode, void* security, unsigned long creation, unsigned long flags, HANDLE templateFile);
extern "C" __declspec(dllimport) int __stdcall WriteFile(HANDLE file, const void* buffer, unsigned long bytesToWrite,
    unsigned long* bytesWritten, void* overlapped);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(HANDLE object);

int FormatTextBuffer(char* buffer, unsigned __int64 bufferSize, const char* format, ...);

extern bool BSGraphics_bShaderCache_uValue_str;

struct ShaderCacheBlob
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t dataSize;
};

void BSGraphics_CreateShaderCache_char_u_int_BSGraphics_HullShader(const char* prefix, uint32_t id, ShaderCacheBlob* blob)
{
    if (!BSGraphics_bShaderCache_uValue_str)
        return;

    char path[0x104];
    FormatTextBuffer(path, 0x104, "Data/ShaderCache/%s%X.hsc", prefix, id);
    HANDLE file = CreateFileA(path, 0x40000000, 0, 0, 2, 0x80, 0);
    if (file == (HANDLE)-1)
        return;

    unsigned long written;
    unsigned long size = blob->dataSize + 0x88;
    WriteFile(file, &size, 4, &written, 0);
    WriteFile(file, blob, size, &written, 0);
    CloseHandle(file);
}
}   // namespace ns_BSGraphics_CreateShaderCache_char_u_int_BSGraphics_HullShader

// @f4 0x141d1b0e0
namespace ns_BSGraphics_CreatePixelShader {
struct PixelShader
{
    char data[0x78];
};

extern PixelShader Cache_BSGraphicsRenderer[];
extern unsigned int uiCurrent_BSGraphicsRenderer;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];

extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* mgr, unsigned __int64 size, unsigned int align, bool zero);

// src: PC_PDB_2019 0x141d1b0e0
extern "C" PixelShader* BSGraphics_CreatePixelShader()
{
    if (uiCurrent_BSGraphicsRenderer < 0x800)
        return &Cache_BSGraphicsRenderer[uiCurrent_BSGraphicsRenderer++];
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* p = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x78, 0, false);
    uiCurrent_BSGraphicsRenderer++;
    return (PixelShader*)p;
}
}   // namespace ns_BSGraphics_CreatePixelShader

// @f4 0x141d1b3f0
namespace ns_BSGraphics_CreateTriShapeDataAccess {
struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall
EnterCriticalSection(CRITICAL_SECTION *);
extern "C" __declspec(dllimport) void __stdcall
LeaveCriticalSection(CRITICAL_SECTION *);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
struct ID3D11Buffer;
struct ID3D11Query;
struct D3D11_QUERY_DESC {
  unsigned Query, MiscFlags;
};
enum {
  D3D11_QUERY_EVENT = 0,
  D3D11_USAGE_STAGING = 3,
  D3D11_CPU_ACCESS_READ = 0x20000
};
struct D3D11_BUFFER_DESC {
  unsigned ByteWidth, Usage, BindFlags, CPUAccessFlags, MiscFlags,
      StructureByteStride;
};
struct D3D11_BOX {
  unsigned left, top, front, right, bottom, back;
};
struct ID3D11Device;
struct ID3D11DeviceContext;
struct DeviceMethods {
  void *unknown[3];
  long (*CreateBuffer)(ID3D11Device *, const D3D11_BUFFER_DESC *, const void *,
                       ID3D11Buffer **);
  void *resourcesAndShaders[20];
  long (*CreateQuery)(ID3D11Device *, const D3D11_QUERY_DESC *, ID3D11Query **);
};
struct ID3D11Device {
  const DeviceMethods *methods;
};
struct ContextMethods {
  void *beforeEnd[28];
  void (*End)(ID3D11DeviceContext *, ID3D11Query *);
  void *beforeCopy[17];
  void (*CopySubresourceRegion)(ID3D11DeviceContext *, ID3D11Buffer *, unsigned,
                                unsigned, unsigned, unsigned, ID3D11Buffer *,
                                unsigned, const D3D11_BOX *);
};
struct ID3D11DeviceContext {
  const ContextMethods *methods;
};

namespace BSGraphics {
class Buffer {
public:
  ID3D11Buffer *pBuffer;
  void *pData;
  char resourceState[0x20];
  unsigned uiSize;
  char allocationState[0x14];
  unsigned uiDataOffset;
  bool bPendingCopy;
};
class TriShapeDataAccess {
public:
  ID3D11Query *pQuery;
  ID3D11Buffer *pStagingBuffer;
  Buffer *pVertexBuffer;
  Buffer *pIndexBuffer;
  unsigned uiVertexSize;
  void *pVertexData;
  void *pIndexData;
};
class Renderer {
public:
  bool GetTriShapeDataIsReady(TriShapeDataAccess *);
};
void WaitBufferUntilReady(const Buffer *, ID3D11DeviceContext *);
} // namespace BSGraphics
class TriShapeAccessPool;
class QueryQueue;
extern TriShapeAccessPool *BSGraphics_TriShapeDataAccessCache_pAlloc;
extern QueryQueue EventQueryPool_2;
extern CRITICAL_SECTION BSGraphics_gRenderer_Data_RendererLock_CriticalSection_DebugInfo;
extern ID3D11Device *BSGraphics_pDevice;
extern ID3D11DeviceContext *BSGraphics_pImmediateContext;
extern __declspec(thread) ID3D11DeviceContext *BSGraphics_pContext;
extern BSGraphics::Renderer BSGraphics_gRenderer;
extern void *BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_BSGraphicsRenderer_4(TriShapeAccessPool *);
extern ID3D11Query *BSTLocklessQueue_PtrMultiProdCons_ID3D11Query_256_0_Next(QueryQueue *);

namespace BSGraphics {
// src: PC_PDB_2019 0x141d1b3f0
TriShapeDataAccess *CreateTriShapeDataAccess(Buffer *apVB, Buffer *apIB,
                                             bool abWait) {
  TriShapeDataAccess *access =
      static_cast<TriShapeDataAccess *>(BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_BSGraphicsRenderer_4(BSGraphics_TriShapeDataAccessCache_pAlloc));
  access->pVertexBuffer = apVB;
  access->pIndexBuffer = apIB;
  bool ready = !apIB->bPendingCopy && (apVB ? !apVB->bPendingCopy : 1);
  if (apIB->pData && ready) {
    access->pStagingBuffer = 0;
    access->pVertexData = apVB ? apVB->pData : 0;
    access->pIndexData = apIB->pData;
    access->pQuery = 0;
    access->uiVertexSize = 0;
  } else {
    EnterCriticalSection(&BSGraphics_gRenderer_Data_RendererLock_CriticalSection_DebugInfo);
    access->pVertexData = 0;
    access->pIndexData = 0;
    access->uiVertexSize = apVB ? apVB->uiSize : 0;
    ID3D11Query *query = BSTLocklessQueue_PtrMultiProdCons_ID3D11Query_256_0_Next(&EventQueryPool_2);
    if (!query) {
      D3D11_QUERY_DESC queryDesc = {D3D11_QUERY_EVENT, 0};
      BSGraphics_pDevice->methods->CreateQuery(BSGraphics_pDevice, &queryDesc, &query);
    }
    access->pQuery = query;
    WaitBufferUntilReady(apVB, BSGraphics_pImmediateContext);
    WaitBufferUntilReady(apIB, BSGraphics_pImmediateContext);
    D3D11_BUFFER_DESC bufferdesc = {access->uiVertexSize + apIB->uiSize,
                                    D3D11_USAGE_STAGING,
                                    0,
                                    D3D11_CPU_ACCESS_READ,
                                    0,
                                    0};
    BSGraphics_pDevice->methods->CreateBuffer(BSGraphics_pDevice, &bufferdesc, 0,
                                         &access->pStagingBuffer);
    D3D11_BOX box;
    box.top = box.front = 0;
    box.bottom = 1;
    box.back = 1;
    if (apVB) {
      box.left = apVB->uiDataOffset;
      box.right = box.left + apVB->uiSize;
      BSGraphics_pContext->methods->CopySubresourceRegion(
          BSGraphics_pContext, access->pStagingBuffer, 0, 0, 0, 0, apVB->pBuffer, 0,
          &box);
    }
    box.left = apIB->uiDataOffset;
    box.right = box.left + apIB->uiSize;
    BSGraphics_pImmediateContext->methods->CopySubresourceRegion(
        BSGraphics_pImmediateContext, access->pStagingBuffer, 0, access->uiVertexSize, 0, 0,
        apIB->pBuffer, 0, &box);
    BSGraphics_pImmediateContext->methods->End(BSGraphics_pImmediateContext, access->pQuery);
    while (abWait) {
      if (BSGraphics_gRenderer.GetTriShapeDataIsReady(access))
        break;
      Sleep(1);
    }
    LeaveCriticalSection(&BSGraphics_gRenderer_Data_RendererLock_CriticalSection_DebugInfo);
  }
  return access;
}
} // namespace BSGraphics
}   // namespace ns_BSGraphics_CreateTriShapeDataAccess

// @f4 0x141d1b730
namespace ns_BSGraphics_RenderZPrePass {
typedef unsigned long long VertexDescriptor;
struct DeviceContext;
struct InputLayout;
struct RasterState;
struct GpuBuffer;
struct MappedResource {
  __m128 *data;
  unsigned rowPitch, depthPitch;
};
struct ContextMethods {
  void *beforeDraw[12];
  void (*drawIndexed)(DeviceContext *, unsigned, unsigned, int);
  void *draw;
  long (*map)(DeviceContext *, GpuBuffer *, unsigned, unsigned, unsigned,
              MappedResource *);
  void (*unmap)(DeviceContext *, GpuBuffer *, unsigned);
  void *setConstantBuffers;
  void (*setLayout)(DeviceContext *, InputLayout *);
  void (*setVertexBuffers)(DeviceContext *, unsigned, unsigned,
                           GpuBuffer *const *, const unsigned *,
                           const unsigned *);
  void (*setIndexBuffer)(DeviceContext *, GpuBuffer *, unsigned, unsigned);
  void *beforeRaster[23];
  void (*setRasterState)(DeviceContext *, RasterState *);
};
struct DeviceContext {
  ContextMethods *methods;
};
struct LayoutCache {
  struct Entry {
    VertexDescriptor descriptor;
    InputLayout *layout;
    Entry *next;
  };
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  Entry *find(VertexDescriptor key) const;
  bool BSTScatterTableKernel_SetAt_BSGraphicsRenderer(Entry *, unsigned, const VertexDescriptor *,
                     InputLayout *const *, unsigned *);
  void BSTScatterTableBase_Rehash_BSGraphicsRenderer();
  void insert(const VertexDescriptor &key, unsigned bucket,
              InputLayout *const &value);
};
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned *, VertexDescriptor, unsigned);
// __forceinline: the game inlines this lookup (its loop is in the listing at
// +0x137); MSVC 2012 keeps a plain inline out of line here.
__forceinline LayoutCache::Entry *
LayoutCache::find(VertexDescriptor key) const {
  unsigned hash;
  BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, key, 0);
  Entry *found = 0;
  if (entries) {
    Entry *entry = entries + (hash & (capacity - 1));
    if (entry && entry->next) {
      do {
        if (entry->descriptor == key) {
          found = entry;
          break;
        }
        entry = entry->next;
      } while (entry && entry != sentinel);
    }
  }
  return found;
}
inline void LayoutCache::insert(const VertexDescriptor &key, unsigned bucket,
                                InputLayout *const &value) {
  unsigned position;
  while (!BSTScatterTableKernel_SetAt_BSGraphicsRenderer(entries, bucket, &key, &value, &position))
    BSTScatterTableBase_Rehash_BSGraphicsRenderer();
}
struct RenderThread {
  char renderingState[0x2fb8];
  LayoutCache layouts;
};
extern __declspec(thread) DeviceContext *BSGraphics_pContext;
extern __declspec(thread) RenderThread *BSGraphics_pCurContext;
extern GpuBuffer *BSGraphics_pZPrePassConstantBuffer;
extern RasterState *BSGraphics_RasterStateObject[2][3][9][2];
extern bool BSSubIndexTriShape_bDisableSegmentedTriShapes;
// DirectXMath g_XMMask3 and g_XMIdentityR3, bound by address (no DirectXMath
// header in the kit).
extern const __m128 DirectX_g_XMMask3, DirectX_g_XMIdentityR3;
InputLayout *BSGraphics_CreateInputLayout(VertexDescriptor);
struct Buffer {
  GpuBuffer *resource;
  char state[0x40];
  unsigned offset;
  void BSGraphics_WaitBufferUntilReady_BSGraphics_Buffer_ID3D11DeviceContext(DeviceContext *);
};
struct Geometry {
  VertexDescriptor descriptor;
  Buffer *vertices, *indices;
};
struct DrawSegment {
  unsigned firstIndex, triangles;
};
struct Segments {
  char geometryState[0x20];
  DrawSegment *segments;
  unsigned count;
  char segmentation[8];
  unsigned triangles;
  char visibility[5];
  bool single;
  void BSGeometrySegmentData_UpdateDrawData();
};
struct MatrixRows {
  __m128 row[4];

  MatrixRows transpose() const {
    MatrixRows result;
    __m128 xy = _mm_shuffle_ps(row[0], row[1], 0x44);
    __m128 xyHigh = _mm_shuffle_ps(row[0], row[1], 0xee);
    __m128 zw = _mm_shuffle_ps(row[2], row[3], 0x44);
    result.row[0] = _mm_shuffle_ps(xy, zw, 0x88);
    result.row[1] = _mm_shuffle_ps(xy, zw, 0xdd);
    __m128 zwHigh = _mm_shuffle_ps(row[2], row[3], 0xee);
    result.row[2] = _mm_shuffle_ps(xyHigh, zwHigh, 0x88);
    result.row[3] = _mm_shuffle_ps(xyHigh, zwHigh, 0xdd);
    return result;
  }
};
struct ObjectTransform {
  __m128 rotation[3], translateScale;
  MatrixRows matrix() const {
    __m128 translation = translateScale;
    MatrixRows m;
    __m128 scale =
        _mm_shuffle_ps(translation, translation, _MM_SHUFFLE(3, 3, 3, 3));
    m.row[3] = _mm_castsi128_ps(
        _mm_or_si128(_mm_castps_si128(_mm_and_ps(DirectX_g_XMMask3, translation)),
                     _mm_castps_si128(DirectX_g_XMIdentityR3)));
    m.row[0] = _mm_mul_ps(rotation[0], scale);
    m.row[1] = _mm_mul_ps(rotation[1], scale);
    m.row[2] = _mm_mul_ps(rotation[2], scale);
    return m;
  }
};
struct DrawRecord {
  Geometry *geometry;
  const ObjectTransform *transform;
  Segments *segments;
  unsigned indexCount;
  unsigned short cull, bias;
};
struct RasterOptions {
  char pipelineState[0xb8];
  int fillMode;
  unsigned rasterSettings[2];
  int scissor;
};
// src: PC_PDB_2019 0x141d1b730
// BSGraphics::RenderZPrePass(const RendererShadowState &, const
// ZPrePassDrawData &, unsigned __int64 &, unsigned short &, unsigned short &).
// Rule 1 (bound by address): written as BSGraphics_RenderZPrePass so DoZPrePass can carry
// it as a second body. The PDB's references are written as pointers (same
// code); RasterOptions and DrawRecord are stand-ins for RendererShadowState and
// ZPrePassDrawData with only the fields used here.
void BSGraphics_RenderZPrePass(RasterOptions *options, DrawRecord *draw,
                   VertexDescriptor *currentLayout, unsigned short *currentCull,
                   unsigned short *currentBias) {
  Geometry *geometry = draw->geometry;
  const ObjectTransform *transform = draw->transform;
  MappedResource mapped;
  BSGraphics_pContext->methods->map(BSGraphics_pContext, BSGraphics_pZPrePassConstantBuffer, 0, 4, 0, &mapped);
  MatrixRows *out = reinterpret_cast<MatrixRows *>(mapped.data);
  *out = transform->matrix().transpose();
  BSGraphics_pContext->methods->unmap(BSGraphics_pContext, BSGraphics_pZPrePassConstantBuffer, 0);
  VertexDescriptor masked = geometry->descriptor & 0x401000000000ffULL;
  const VertexDescriptor key = masked;
  if (masked != *currentLayout) {
    *currentLayout = key;
    RenderThread *thread = BSGraphics_pCurContext;
    InputLayout *layout;
    unsigned bucket;
    LayoutCache::Entry *found = thread->layouts.find(key);
    bool present = found != 0;
    if (present)
      layout = found->layout;
    if (!present) {
      layout = BSGraphics_CreateInputLayout(masked);
      InputLayout *created = layout;
      BSCRC32_GenerateCRC_u_int_u_int64_u_int(&bucket, masked, 0);
      thread->layouts.insert(key, bucket, created);
    }
    BSGraphics_pContext->methods->setLayout(BSGraphics_pContext, layout);
  }
  if (*currentCull != draw->cull || *currentBias != draw->bias) {
    *currentCull = draw->cull;
    *currentBias = draw->bias;
    BSGraphics_pContext->methods->setRasterState(
        BSGraphics_pContext, BSGraphics_RasterStateObject[options->fillMode][*currentCull]
                                    [*currentBias][options->scissor]);
  }
  geometry->indices->BSGraphics_WaitBufferUntilReady_BSGraphics_Buffer_ID3D11DeviceContext(BSGraphics_pContext);
  BSGraphics_pContext->methods->setIndexBuffer(BSGraphics_pContext,
                                         geometry->indices->resource, 57,
                                         geometry->indices->offset);
  unsigned offset;
  unsigned stride = unsigned((geometry->descriptor << 2) & 60);
  offset = geometry->vertices->offset;
  geometry->vertices->BSGraphics_WaitBufferUntilReady_BSGraphics_Buffer_ID3D11DeviceContext(BSGraphics_pContext);
  BSGraphics_pContext->methods->setVertexBuffers(
      BSGraphics_pContext, 0, 1, &geometry->vertices->resource, &stride, &offset);
  Segments *segments = draw->segments;
  if (segments && !BSSubIndexTriShape_bDisableSegmentedTriShapes) {
    segments->BSGeometrySegmentData_UpdateDrawData();
    unsigned count =
        segments->single && segments->triangles > 0 ? 1 : segments->count;
    for (unsigned i = 0; i < count; ++i) {
      unsigned first, triangles;
      if (segments->single) {
        first = 0;
        triangles = segments->triangles;
      } else {
        const DrawSegment &segment = segments->segments[i];
        first = segment.firstIndex;
        triangles = segment.triangles;
      }
      BSGraphics_pContext->methods->drawIndexed(BSGraphics_pContext, triangles * 3, first,
                                          0);
    }
  } else {
    BSGraphics_pContext->methods->drawIndexed(BSGraphics_pContext, draw->indexCount, 0, 0);
  }
}
}   // namespace ns_BSGraphics_RenderZPrePass

// @f4 0x141d1bb00
namespace ns_BSGraphics_RenderAlphaTestZPrePass {
struct ID3D11Resource {};
struct ID3D11Buffer : ID3D11Resource {};
struct ID3D11InputLayout;
struct ID3D11RasterizerState;
struct ID3D11SamplerState;
struct ID3D11ShaderResourceView;

struct D3D11_MAPPED_SUBRESOURCE {
    void *pData;
    unsigned RowPitch;
    unsigned DepthPitch;
};

struct ID3D11DeviceContext {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void PSSetShaderResources(unsigned StartSlot, unsigned NumViews,
                                      ID3D11ShaderResourceView *const *ppShaderResourceViews);
    virtual void v9();
    virtual void PSSetSamplers(unsigned StartSlot, unsigned NumSamplers, ID3D11SamplerState *const *ppSamplers);
    virtual void v11();
    virtual void DrawIndexed(unsigned IndexCount, unsigned StartIndexLocation, int BaseVertexLocation);
    virtual void v13();
    virtual long Map(ID3D11Resource *pResource, unsigned Subresource, int MapType, unsigned MapFlags,
                     D3D11_MAPPED_SUBRESOURCE *pMappedResource);
    virtual void Unmap(ID3D11Resource *pResource, unsigned Subresource);
    virtual void v16();
    virtual void IASetInputLayout(ID3D11InputLayout *pInputLayout);
    virtual void IASetVertexBuffers(unsigned StartSlot, unsigned NumBuffers,
                                    ID3D11Buffer *const *ppVertexBuffers, const unsigned *pStrides,
                                    const unsigned *pOffsets);
    virtual void IASetIndexBuffer(ID3D11Buffer *pIndexBuffer, int Format, unsigned Offset);
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void RSSetState(ID3D11RasterizerState *pRasterizerState);
};

typedef unsigned long long VertexDescriptor;
struct NoOpPreviousValueFunctor {};

struct LayoutCache {
    struct Entry {
        VertexDescriptor descriptor;
        ID3D11InputLayout *layout;
        Entry *next;
        Entry(Entry *link, const VertexDescriptor &key, ID3D11InputLayout *const &value)
            : descriptor(key), layout(value), next(link) {}
    };
    unsigned flags, capacity, freeCount, lastFree;
    Entry *sentinel;
    void *allocator;
    Entry *entries;
    Entry *BSTScatterTableKernel_GetNewEntry_BSGraphicsRenderer(Entry *);
    Entry *find(VertexDescriptor key) const;
    void BSTScatterTableBase_Rehash_BSGraphicsRenderer();
    void insert(const VertexDescriptor &key, unsigned bucket, ID3D11InputLayout *const &value);
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned &, VertexDescriptor, unsigned);
ID3D11InputLayout *BSGraphics_CreateInputLayout(VertexDescriptor);

typedef LayoutCache::Entry LayoutEntry;

// SetAt passes the table object in the first argument and the five insert arguments after it.
// @f4-second-body 0x141d1c580
bool BSTScatterTableKernel_SetAt_BSGraphicsRenderer(LayoutCache *self, LayoutEntry *apTable, unsigned auiHashValue,
                   const VertexDescriptor &aKey, ID3D11InputLayout *const &aValue,
                   NoOpPreviousValueFunctor &arPreviousValueHandler) {
    bool inserted = false;
    if (apTable) {
        LayoutEntry *slot = &apTable[auiHashValue & (self->capacity - 1)];
        if (!slot->next) {
            new (slot) LayoutEntry(self->sentinel, aKey, aValue);
            --self->freeCount;
            inserted = true;
        } else {
            LayoutEntry *item = slot;
            do {
                if (item->descriptor == aKey) {
                    item->layout = aValue;
                    inserted = true;
                    break;
                }
                item = item->next;
            } while (item != self->sentinel);
            if (!inserted) {
                LayoutEntry *fresh = self->BSTScatterTableKernel_GetNewEntry_BSGraphicsRenderer(apTable);
                if (fresh) {
                    unsigned hash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, slot->descriptor, 0);
                    LayoutEntry *head = &apTable[hash & (self->capacity - 1)];
                    if (slot == head) {
                        new (fresh) LayoutEntry(slot->next, aKey, aValue);
                        slot->next = fresh;
                    } else {
                        while (head->next != slot)
                            head = head->next;
                        memcpy_s(fresh, sizeof(LayoutEntry), slot, sizeof(LayoutEntry));
                        head->next = fresh;
                        new (slot) LayoutEntry(self->sentinel, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}

__forceinline LayoutCache::Entry *LayoutCache::find(VertexDescriptor key) const {
    unsigned hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, key, 0);
    Entry *found = 0;
    if (entries) {
        Entry *entry = entries + (hash & (capacity - 1));
        if (entry && entry->next) {
            do {
                if (entry->descriptor == key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return found;
}

__forceinline void LayoutCache::insert(const VertexDescriptor &key, unsigned bucket, ID3D11InputLayout *const &value) {
    NoOpPreviousValueFunctor functor;
    while (!BSTScatterTableKernel_SetAt_BSGraphicsRenderer(this, entries, bucket, key, value, functor))
        BSTScatterTableBase_Rehash_BSGraphicsRenderer();
}

struct RenderThread {
    char renderingState[0x2fb8];
    LayoutCache layouts;
};

namespace BSGraphics {
struct Buffer {
    ID3D11Buffer *pBuffer;
    char bufferState[0x40];
    unsigned DataOffset;
};
extern void BSGraphics_WaitBufferUntilReady_BSGraphics_Buffer_ID3D11DeviceContext(const Buffer *apBuffer, ID3D11DeviceContext *apContext);
struct VertexBuffer : Buffer {};
struct IndexBuffer : Buffer {};
struct TriShape {
    VertexDescriptor uiVertexDesc;
    VertexBuffer *pVB;
    IndexBuffer *pIB;
    unsigned uiRefCount;
};
struct Texture {
    ID3D11ShaderResourceView *pSRView;
    char streamingState[0x34];
    unsigned char uiMinLOD;
};
} // namespace BSGraphics
struct BSGeometrySegmentData {
    struct DrawData {
        unsigned uiStartIndex, uiNumPrimitives;
    };
    char geometryState[0x20];
    DrawData *pSegmentDrawData;
    unsigned uiNumDraws, uiNumSegments, uiTotalNumSegments, uiTotalNumPrimitives;
    unsigned uiSegToZeroMap;
    bool bSegmentsChanged, bIgnoreSegments;
    void BSGeometrySegmentData_UpdateDrawData();
};
struct NiAlphaProperty {
    char propertyState[0x28];
    unsigned short m_uFlags;
    unsigned char m_ucAlphaTestRef;
};
struct NiColorA {
    float r, g, b, a;
};

struct MatrixRows {
    __m128 row[4];
    MatrixRows transpose() const {
        MatrixRows result;
        __m128 xy = _mm_shuffle_ps(row[0], row[1], 0x44);
        __m128 xyHigh = _mm_shuffle_ps(row[0], row[1], 0xee);
        __m128 zw = _mm_shuffle_ps(row[2], row[3], 0x44);
        result.row[0] = _mm_shuffle_ps(xy, zw, 0x88);
        result.row[1] = _mm_shuffle_ps(xy, zw, 0xdd);
        __m128 zwHigh = _mm_shuffle_ps(row[2], row[3], 0xee);
        result.row[2] = _mm_shuffle_ps(xyHigh, zwHigh, 0x88);
        result.row[3] = _mm_shuffle_ps(xyHigh, zwHigh, 0xdd);
        return result;
    }
};
extern const __m128 DirectX_g_XMMask3, DirectX_g_XMIdentityR3;
static inline MatrixRows matrix(const NiTransform &transform) {
    __m128 translation = _mm_load_ps(&transform.m_Translate.x);
    MatrixRows m;
    __m128 scale = _mm_shuffle_ps(translation, translation, _MM_SHUFFLE(3, 3, 3, 3));
    m.row[3] = _mm_castsi128_ps(_mm_or_si128(_mm_castps_si128(_mm_and_ps(DirectX_g_XMMask3, translation)),
                                             _mm_castps_si128(DirectX_g_XMIdentityR3)));
    m.row[0] = _mm_mul_ps(_mm_load_ps(transform.m_Rotate.m_pEntry[0].m_pt), scale);
    m.row[1] = _mm_mul_ps(_mm_load_ps(transform.m_Rotate.m_pEntry[1].m_pt), scale);
    m.row[2] = _mm_mul_ps(_mm_load_ps(transform.m_Rotate.m_pEntry[2].m_pt), scale);
    return m;
}

namespace BSGraphics {
struct RendererShadowState {
    char renderTargets[0xb8];
    int eRasterStateFillMode;
    char rasterModes[0xc4 - 0xbc];
    int eRasterStateScissorMode;
};
struct ZPrePassDrawData {
    TriShape *pTriShape;
    const NiTransform *pTransform;
    BSGeometrySegmentData *pSegmentData;
    unsigned uiNumIndices;
    unsigned short CullMode;
    unsigned short DepthBiasMode;
};
struct AlphaTestZPrePassDrawData : ZPrePassDrawData {
    const Texture *pTexture;
    const NiAlphaProperty *pAlpha;
    NiColorA TexCoordTransform;
    unsigned ClampMode;
};
} // namespace BSGraphics

extern __declspec(thread) ID3D11DeviceContext *BSGraphics_pContext;
extern __declspec(thread) RenderThread *BSGraphics_pCurContext;
extern ID3D11Buffer *BSGraphics_pZPrePassConstantBuffer;
extern ID3D11Buffer *BSGraphics_pAlphaTestZPrePassConstantBufferPS;
extern ID3D11RasterizerState *BSGraphics_RasterStateObject[2][3][9][2];
extern ID3D11SamplerState *BSGraphics_SamplerStateObject_0_3_0[][80];
extern bool BSSubIndexTriShape_bDisableSegmentedTriShapes;
extern float real_3b808081, real_3b80802c, real_461c4000;

__forceinline void DrawSegments(BSGeometrySegmentData *segments, unsigned indexCount) {
    if (segments && !BSSubIndexTriShape_bDisableSegmentedTriShapes) {
        segments->BSGeometrySegmentData_UpdateDrawData();
        unsigned count =
            segments->bIgnoreSegments && segments->uiTotalNumPrimitives > 0 ? 1 : segments->uiNumDraws;
        for (unsigned i = 0; i < count; ++i) {
            unsigned first, triangles;
            if (segments->bIgnoreSegments) {
                first = 0;
                triangles = segments->uiTotalNumPrimitives;
            } else {
                const BSGeometrySegmentData::DrawData &segment = segments->pSegmentDrawData[i];
                first = segment.uiStartIndex;
                triangles = segment.uiNumPrimitives;
            }
            BSGraphics_pContext->DrawIndexed(triangles * 3, first, 0);
        }
    } else {
        BSGraphics_pContext->DrawIndexed(indexCount, 0, 0);
    }
}

namespace BSGraphics {
// src: PC_PDB_2019 0x141d1bb00
void RenderAlphaTestZPrePass(const BSGraphics::RendererShadowState &rshadowState,
                             const BSGraphics::AlphaTestZPrePassDrawData &aZPreData,
                             unsigned long long &aVertexDesc, unsigned short &aCullmode,
                             unsigned short &aDepthBiasMode, ID3D11SamplerState **aCurSamplerState) {
    const NiTransform *transform = aZPreData.pTransform;
    const Texture *texture = aZPreData.pTexture;
    TriShape *geometry = aZPreData.pTriShape;
    const NiAlphaProperty *material = aZPreData.pAlpha;
    bool sso = (geometry->uiVertexDesc & 0x802000000000000ULL) != 0;
    VertexDescriptor uivertexdesc = (geometry->uiVertexDesc & 0xc030000f000fffULL) | 0x2000000000000ULL;
    const VertexDescriptor key = uivertexdesc;
    D3D11_MAPPED_SUBRESOURCE mappedData;
    BSGraphics_pContext->Map(BSGraphics_pZPrePassConstantBuffer, 0, 4, 0, &mappedData);
    *static_cast<MatrixRows *>(mappedData.pData) = matrix(*transform).transpose();
    float *pf = reinterpret_cast<float *>(mappedData.pData);
    pf[16] = aZPreData.TexCoordTransform.r;
    pf[17] = aZPreData.TexCoordTransform.g;
    pf[18] = aZPreData.TexCoordTransform.b;
    pf[19] = aZPreData.TexCoordTransform.a;
    BSGraphics_pContext->Unmap(BSGraphics_pZPrePassConstantBuffer, 0);
    BSGraphics_pContext->Map(BSGraphics_pAlphaTestZPrePassConstantBufferPS, 0, 4, 0, &mappedData);
    static_cast<float *>(mappedData.pData)[0] = material->m_ucAlphaTestRef * real_3b808081 + real_3b80802c;
    static_cast<float *>(mappedData.pData)[1] = sso ? 0.0f : real_461c4000;
    BSGraphics_pContext->Unmap(BSGraphics_pAlphaTestZPrePassConstantBufferPS, 0);
    BSGraphics_pContext->PSSetShaderResources(0, 1, &texture->pSRView);
    ID3D11SamplerState *sampler = BSGraphics_SamplerStateObject_0_3_0[aZPreData.ClampMode][texture->uiMinLOD];
    if (*aCurSamplerState != sampler) {
        *aCurSamplerState = sampler;
        BSGraphics_pContext->PSSetSamplers(0, 1, &sampler);
    }
    if (uivertexdesc != aVertexDesc) {
        aVertexDesc = uivertexdesc;
        RenderThread *thread = BSGraphics_pCurContext;
        ID3D11InputLayout *layout;
        unsigned bucket;
        LayoutCache::Entry *found = thread->layouts.find(uivertexdesc);
        bool present = found != 0;
        if (present)
            layout = found->layout;
        if (!present) {
            layout = BSGraphics_CreateInputLayout(uivertexdesc);
            ID3D11InputLayout *const &pinputlayout = static_cast<ID3D11InputLayout *>(layout);
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(bucket, uivertexdesc, 0);
            thread->layouts.insert(key, bucket, pinputlayout);
        }
        BSGraphics_pContext->IASetInputLayout(layout);
    }
    if (aCullmode != aZPreData.CullMode || aDepthBiasMode != aZPreData.DepthBiasMode) {
        aCullmode = aZPreData.CullMode;
        aDepthBiasMode = aZPreData.DepthBiasMode;
        BSGraphics_pContext->RSSetState(BSGraphics_RasterStateObject[rshadowState.eRasterStateFillMode][aCullmode][aDepthBiasMode]
                                               [rshadowState.eRasterStateScissorMode]);
    }
    BSGraphics_WaitBufferUntilReady_BSGraphics_Buffer_ID3D11DeviceContext(geometry->pIB, BSGraphics_pContext);
    BSGraphics_pContext->IASetIndexBuffer(geometry->pIB->pBuffer, 57, geometry->pIB->DataOffset);
    unsigned uioffset;
    unsigned uistride = unsigned((geometry->uiVertexDesc << 2) & 60);
    uioffset = geometry->pVB->DataOffset;
    BSGraphics_WaitBufferUntilReady_BSGraphics_Buffer_ID3D11DeviceContext(geometry->pVB, BSGraphics_pContext);
    BSGraphics_pContext->IASetVertexBuffers(0, 1, &geometry->pVB->pBuffer, &uistride, &uioffset);
    DrawSegments(aZPreData.pSegmentData, aZPreData.uiNumIndices);
}
} // namespace BSGraphics
}   // namespace ns_BSGraphics_RenderAlphaTestZPrePass

// @f4 0x141d1bff0
namespace ns_BSGraphics_EnableBypassHeap {
extern __declspec(thread) uint8_t BSD3DResourceCreator_bCreateBypassHeap;

uint8_t BSGraphics_EnableBypassHeap(uint8_t argument1)

{
  uint8_t value1;
  value1 = BSD3DResourceCreator_bCreateBypassHeap;
  BSD3DResourceCreator_bCreateBypassHeap = argument1;
  return value1;
}
}   // namespace ns_BSGraphics_EnableBypassHeap

// @f4 0x141d1c020
namespace ns_lambda_f8e04f7e_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_f8e04f7e_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_lambda_f8e04f7e_ctor

// @f4 0x141d1c030
namespace ns_lambda_f8e04f7e_operator_call {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_23;

void BSResource_Streamer_RescheduleEntry_TES_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_f8e04f7e_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_TES_2((char*)BSTSingletonSDMBase_pinstanceS_23 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_lambda_f8e04f7e_operator_call

// @f4 0x141d1c0c0
namespace ns_lambda_8c269c9c_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_23;

void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_8c269c9c_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_23);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_8c269c9c_operator_call

// @f4 0x141d1c110
namespace ns_lambda_8c269c9c_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_23;

void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_8c269c9c_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_23);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_8c269c9c_helper_func_cdecl

// @f4 0x141d1c170
namespace ns_AcquireTarget_2 {
uint64_t BSTLocklessQueue_PtrMultiProdCons_unsigned_int_4_0_Next(uint64_t);
uint64_t BSTLocklessQueue_PtrMultiProdCons_unsigned_int_4_0_Add(uint64_t, uint64_t);

uint32_t AcquireTarget_2(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = BSTLocklessQueue_PtrMultiProdCons_unsigned_int_4_0_Next(arg2 + 0x80);
    if (!(callResult1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1);
        BSTLocklessQueue_PtrMultiProdCons_unsigned_int_4_0_Add(arg2 + 0x300, callResult1);
        return value2;
    }
    const uint32_t atomicValue2 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(arg1)->fetch_add(1));
    return atomicValue2;
}
}   // namespace ns_AcquireTarget_2

// @f4 0x141d1c1d0
namespace ns_AcquireTarget_16 {
uint64_t BSTLocklessQueue_PtrMultiProdCons_unsigned_int_32_0_Next(uint64_t);
uint64_t BSTLocklessQueue_PtrMultiProdCons_unsigned_int_32_0_Add(uint64_t, uint64_t);

uint32_t AcquireTarget_16(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = BSTLocklessQueue_PtrMultiProdCons_unsigned_int_32_0_Next(arg2 + 0x80);
    if (!(callResult1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1);
        BSTLocklessQueue_PtrMultiProdCons_unsigned_int_32_0_Add(arg2 + 0x380, callResult1);
        return value2;
    }
    const uint32_t atomicValue2 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(arg1)->fetch_add(1));
    return atomicValue2;
}
}   // namespace ns_AcquireTarget_16

// @f4 0x141d1c230
namespace ns_AcquireTarget_128 {
uint64_t BSTLocklessQueue_PtrMultiProdCons_unsigned_int_256_0_Next(uint64_t);
uint64_t BSTLocklessQueue_PtrMultiProdCons_unsigned_int_256_0_Add(uint64_t, uint64_t);

uint32_t AcquireTarget_128(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = BSTLocklessQueue_PtrMultiProdCons_unsigned_int_256_0_Next(arg2 + 0x200);
    if (!(callResult1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1);
        BSTLocklessQueue_PtrMultiProdCons_unsigned_int_256_0_Add(arg2 + 0xc00, callResult1);
        return value2;
    }
    const uint32_t atomicValue2 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(arg1)->fetch_add(1));
    return atomicValue2;
}
}   // namespace ns_AcquireTarget_128

// @f4 0x141d1c2d0
namespace ns_BSTScatterTableKernel_GetAt_BSGraphicsRenderer {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt_BSGraphicsRenderer(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_BSGraphicsRenderer(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSGraphicsRenderer

// @f4 0x141d1c340
namespace ns_BSTScatterTableBase_KillTable_void_u_int64_ID3D11InputLayout_bool {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_void_u_int64_ID3D11InputLayout_bool(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_u_int64_ID3D11InputLayout_bool

// @f4 0x141d1c400
namespace ns_BSTScatterTableBase_KillTable_BSContainer_HashMapDeleter_u_int64_ID3D11InputLayout_bool {
struct OwnedObject;

// An object released through its own virtual slot.
struct Releasable
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
};

// One chained hash-table slot.
struct Slot
{
    void* key;                 // 00
    Releasable* value;  // 08
    Slot* next;      // 10
};

// The table: bucket array at 0x20.
struct Table
{
    int unk00;
    uint32_t count;      // 04
    uint32_t limit;      // 08
    uint32_t unk0C;      // 0C
    void* end;           // 10
    int unk18;
    Slot* buckets;  // 20
};

extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

// Releases every used slot's value and optionally frees the bucket array.
void BSTScatterTableBase_KillTable_BSContainer_HashMapDeleter_u_int64_ID3D11InputLayout_bool(Table* table, int unused, bool freeBuckets)
{
    Slot* slot = table->buckets;
    if (slot != 0)
    {
        uint32_t remaining = table->count;
        while (remaining != 0)
        {
            --remaining;
            if (slot->next != 0)
            {
                slot->value->unk10();
                slot->next = 0;
            }
            ++slot;
        }
        if (freeBuckets)
        {
            slot = table->buckets;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, (OwnedObject*)slot, 0);
            table->count = 0;
            table->buckets = 0;
        }
    }
    else
    {
        table->count = 0;
    }
    table->limit = table->count;
    table->unk0C = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSContainer_HashMapDeleter_u_int64_ID3D11InputLayout_bool

// @f4 0x141d1c4c0
namespace ns_ReleaseTarget_2 {
extern "C" void* BSTLocklessQueue_PtrMultiProdCons_unsigned_int_4_0_Next(void* self);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_unsigned_int_4_0_Add(void* self, void* ptr);

extern "C" void ReleaseTarget_2(uint32_t value, void* obj)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(obj);
    void* result = BSTLocklessQueue_PtrMultiProdCons_unsigned_int_4_0_Next(base + 0x300);
    if (result != nullptr) {
        *reinterpret_cast<uint32_t*>(result) = value;
        BSTLocklessQueue_PtrMultiProdCons_unsigned_int_4_0_Add(base + 0x80, result);
    }
}
}   // namespace ns_ReleaseTarget_2

// @f4 0x141d1c500
namespace ns_ReleaseTarget_16 {
extern "C" void* BSTLocklessQueue_PtrMultiProdCons_unsigned_int_32_0_Next(void* self);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_unsigned_int_32_0_Add(void* self, void* ptr);

extern "C" void ReleaseTarget_16(int id, void* obj)
{
    void* result = BSTLocklessQueue_PtrMultiProdCons_unsigned_int_32_0_Next(reinterpret_cast<uint8_t*>(obj) + 0x380);
    if (result != nullptr) {
        *reinterpret_cast<int*>(result) = id;
        BSTLocklessQueue_PtrMultiProdCons_unsigned_int_32_0_Add(reinterpret_cast<uint8_t*>(obj) + 0x80, result);
    }
}
}   // namespace ns_ReleaseTarget_16

// @f4 0x141d1c540
namespace ns_ReleaseTarget_128 {
struct LockFreePointerRing;
void PushPointer(LockFreePointerRing* ring, void* pointer);

struct QueueNode {
    uint32_t value;
};

struct NodePool;
QueueNode* BSTLocklessQueue_PtrMultiProdCons_unsigned_int_256_0_Next(NodePool* pool);

struct ValueQueue;

// Takes a node from the queue's pool, stores value in it and pushes it onto the ring.
void ReleaseTarget_128(uint32_t value, ValueQueue* queue) {
    QueueNode* node = BSTLocklessQueue_PtrMultiProdCons_unsigned_int_256_0_Next(reinterpret_cast<NodePool*>(reinterpret_cast<char*>(queue) + 0xC00));
    if (node) {
        node->value = value;
        PushPointer(reinterpret_cast<LockFreePointerRing*>(reinterpret_cast<char*>(queue) + 0x200), node);
    }
}
}   // namespace ns_ReleaseTarget_128

// @f4 0x141d1c580
namespace ns_BSTScatterTableKernel_SetAt_BSGraphicsRenderer {
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;

    ScatterEntry(const uint64_t& newKey, const uint64_t& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSGraphicsRenderer(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const uint64_t* value);
};

// src: PC_PDB_2019 0x141d1c580
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const uint64_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSGraphicsRenderer(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSGraphicsRenderer

// @f4 0x141d1c6f0
namespace ns_BSTScatterTableBase_SetAtImpl_BSGraphicsRenderer {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_BSGraphicsRenderer(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSGraphicsRenderer(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSGraphicsRenderer(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSGraphicsRenderer(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BSGraphicsRenderer(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSGraphicsRenderer

// @f4 0x141d1c970
namespace ns_BSTLocklessQueue_ObjMultiProdCons_unsigned_int_2_0_ctor {
void BSTLocklessQueue_ObjQueueBase_ctor_BSGraphicsRenderer(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_unsigned_int_2_0_ctor(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_BSGraphicsRenderer(apThis);
	return apThis;
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_unsigned_int_2_0_ctor

// @f4 0x141d1c990
namespace ns_BSTLocklessQueue_ObjMultiProdCons_unsigned_int_16_0_ctor {
void BSTLocklessQueue_ObjQueueBase_ctor_BSGraphicsRenderer_3(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_unsigned_int_16_0_ctor(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_BSGraphicsRenderer_3(apThis);
	return apThis;
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_unsigned_int_16_0_ctor

// @f4 0x141d1c9b0
namespace ns_BSTLocklessQueue_ObjMultiProdCons_unsigned_int_128_0_ctor {
void BSTLocklessQueue_ObjQueueBase_ctor_BSGraphicsRenderer_2(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_unsigned_int_128_0_ctor(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_BSGraphicsRenderer_2(apThis);
	return apThis;
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_unsigned_int_128_0_ctor

// @f4 0x141d1cf80
namespace ns_BSTLocklessQueue_PtrMultiProdCons_unsigned_int_256_0_ctor {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x800];
    uint32_t count800;
    char unknown804[0x7c];
    uint32_t count880;
    char unknown884[0x7c];
    uint32_t count900;
    char unknown904[0x7c];
    uint32_t count980;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_unsigned_int_256_0_ctor();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_unsigned_int_256_0_ctor()
{
    memset(data, 0, sizeof(data));
    count800 = 0;
    count900 = 0;
    count880 = 0;
    count980 = 0;
    return this;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_unsigned_int_256_0_ctor

// @f4 0x141d1cfc0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_unsigned_int_32_0_ctor {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x100];
    uint32_t count100;
    char unknown104[0x7c];
    uint32_t count180;
    char unknown184[0x7c];
    uint32_t count200;
    char unknown204[0x7c];
    uint32_t count280;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_unsigned_int_32_0_ctor();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_unsigned_int_32_0_ctor()
{
    memset(data, 0, sizeof(data));
    count100 = 0;
    count200 = 0;
    count180 = 0;
    count280 = 0;
    return this;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_unsigned_int_32_0_ctor

// @f4 0x141d1f020
namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_BSGraphicsRenderer_2 {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

class BSSmallBlockAllocator;

struct SpinBackoff {
    uint32_t uiCount;
    __forceinline SpinBackoff() : uiCount(0) {}
    __forceinline void Wait()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

class BSNonReentrantSpinLock {
public:
    union {
        uint32_t uiLock;
        long lLock;
    };

    __forceinline void Lock()
    {
        SpinBackoff spin;
        if (_InterlockedCompareExchange(&lLock, 1, 0) != 0) {
            do {
                spin.Wait();
            } while (_InterlockedCompareExchange(&lLock, 1, 0) != 0);
        }
        _mm_mfence();
    }

    __forceinline void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&lLock, 0);
    }
};

namespace BSGraphics {
struct ResourceCacheAllocator {};
}

namespace BSSmallBlockAllocatorUtil {

struct BlockPage;

struct Pool {
    BlockPage* pPageList;
    BlockPage* pCurrAlloc;
    uint32_t TotalFreeBlocks;
    uint32_t TotalAllocatedBlocks;
    uint32_t TotalBytes;
    uint32_t ElementSize;
};

class UserPoolBase {
public:
    virtual ~UserPoolBase();

protected:
    Pool MyPool;
    BSSmallBlockAllocator* pOwner;
    uint32_t InitialReserve;
    uint32_t BatchModeEnableCount;

    void* BaseAllocate();
    void BaseDeallocate(void* apPtr);
};

template <class TAlloc>
class ExternalAllocHelper {
public:
    void* ExternalAlloc(Pool& arPool);
    bool ExternalDealloc(void* apPtr, Pool& arPool);
};

template <int N, class TAlloc, class TLock>
class TLockingUserPool : public UserPoolBase, public ExternalAllocHelper<TAlloc> {
public:
    TLock MyLock;

    void* Allocate();
    void Deallocate(void* apPtr);
};

// src: PC_PDB_2019 0x141d1f020
template <>
void TLockingUserPool<40, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Deallocate(void* apPtr)
{
    BSAutoLock<BSNonReentrantSpinLock> l(MyLock);
    if (pOwner) {
        BaseDeallocate(apPtr);
    } else {
        this->ExternalDealloc(apPtr, MyPool);
    }
}

} // namespace BSSmallBlockAllocatorUtil
}   // namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_BSGraphicsRenderer_2

// @f4 0x141d1f0e0
namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_BSGraphicsRenderer_3 {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

class BSSmallBlockAllocator;

struct SpinBackoff {
    uint32_t uiCount;
    __forceinline SpinBackoff() : uiCount(0) {}
    __forceinline void Wait()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

class BSNonReentrantSpinLock {
public:
    union {
        uint32_t uiLock;
        long lLock;
    };

    __forceinline void Lock()
    {
        SpinBackoff spin;
        if (_InterlockedCompareExchange(&lLock, 1, 0) != 0) {
            do {
                spin.Wait();
            } while (_InterlockedCompareExchange(&lLock, 1, 0) != 0);
        }
        _mm_mfence();
    }

    __forceinline void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&lLock, 0);
    }
};

namespace BSGraphics {
struct ResourceCacheAllocator {};
}

namespace BSSmallBlockAllocatorUtil {

struct BlockPage;

struct Pool {
    BlockPage* pPageList;
    BlockPage* pCurrAlloc;
    uint32_t TotalFreeBlocks;
    uint32_t TotalAllocatedBlocks;
    uint32_t TotalBytes;
    uint32_t ElementSize;
};

class UserPoolBase {
public:
    virtual ~UserPoolBase();

protected:
    Pool MyPool;
    BSSmallBlockAllocator* pOwner;
    uint32_t InitialReserve;
    uint32_t BatchModeEnableCount;

    void* BaseAllocate();
    void BaseDeallocate(void* apPtr);
};

template <class TAlloc>
class ExternalAllocHelper {
public:
    void* ExternalAlloc(Pool& arPool);
    bool ExternalDealloc(void* apPtr, Pool& arPool);
};

template <int N, class TAlloc, class TLock>
class TLockingUserPool : public UserPoolBase, public ExternalAllocHelper<TAlloc> {
public:
    TLock MyLock;

    void* Allocate();
    void Deallocate(void* apPtr);
};

// src: PC_PDB_2019 0x141d1f0e0
template <>
void TLockingUserPool<48, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Deallocate(void* apPtr)
{
    BSAutoLock<BSNonReentrantSpinLock> l(MyLock);
    if (pOwner) {
        BaseDeallocate(apPtr);
    } else {
        this->ExternalDealloc(apPtr, MyPool);
    }
}

} // namespace BSSmallBlockAllocatorUtil
}   // namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_BSGraphicsRenderer_3

// @f4 0x141d1f1a0
namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_BSGraphicsRenderer_4 {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

class BSSmallBlockAllocator;

struct SpinBackoff {
    uint32_t uiCount;
    __forceinline SpinBackoff() : uiCount(0) {}
    __forceinline void Wait()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

class BSNonReentrantSpinLock {
public:
    union {
        uint32_t uiLock;
        long lLock;
    };

    __forceinline void Lock()
    {
        SpinBackoff spin;
        if (_InterlockedCompareExchange(&lLock, 1, 0) != 0) {
            do {
                spin.Wait();
            } while (_InterlockedCompareExchange(&lLock, 1, 0) != 0);
        }
        _mm_mfence();
    }

    __forceinline void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&lLock, 0);
    }
};

namespace BSGraphics {
struct ResourceCacheAllocator {};
}

namespace BSSmallBlockAllocatorUtil {

struct BlockPage;

struct Pool {
    BlockPage* pPageList;
    BlockPage* pCurrAlloc;
    uint32_t TotalFreeBlocks;
    uint32_t TotalAllocatedBlocks;
    uint32_t TotalBytes;
    uint32_t ElementSize;
};

class UserPoolBase {
public:
    virtual ~UserPoolBase();

protected:
    Pool MyPool;
    BSSmallBlockAllocator* pOwner;
    uint32_t InitialReserve;
    uint32_t BatchModeEnableCount;

    void* BaseAllocate();
    void BaseDeallocate(void* apPtr);
};

template <class TAlloc>
class ExternalAllocHelper {
public:
    void* ExternalAlloc(Pool& arPool);
    bool ExternalDealloc(void* apPtr, Pool& arPool);
};

template <int N, class TAlloc, class TLock>
class TLockingUserPool : public UserPoolBase, public ExternalAllocHelper<TAlloc> {
public:
    TLock MyLock;

    void* Allocate();
    void Deallocate(void* apPtr);
};

// src: PC_PDB_2019 0x141d1f1a0
template <>
void TLockingUserPool<56, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Deallocate(void* apPtr)
{
    BSAutoLock<BSNonReentrantSpinLock> l(MyLock);
    if (pOwner) {
        BaseDeallocate(apPtr);
    } else {
        this->ExternalDealloc(apPtr, MyPool);
    }
}

} // namespace BSSmallBlockAllocatorUtil
}   // namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_BSGraphicsRenderer_4

// @f4 0x141d1f260
namespace ns_BSGraphics_ResourceCacheAllocator_Deallocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSGraphics_ResourceCacheAllocator_Deallocate(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSGraphics_ResourceCacheAllocator_Deallocate

// @f4 0x141d1f3f0
namespace ns_BSSmallBlockAllocatorUtil_ExternalAllocHelper_ExternalAlloc_BSGraphicsRenderer {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, bool a, bool b);
extern "C" void BSSmallBlockAllocatorUtil_Pool_AddPageExternal(void* self, void* node);
extern "C" void* BSSmallBlockAllocatorUtil_Pool_AllocateFromPage(void* self, void* node);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    void* unk00;
    void* unk08;
    uint32_t unk10;
};

struct Node {
    uint8_t unk00[0x1a];
    uint16_t unk1a;
};

extern "C" void* BSSmallBlockAllocatorUtil_ExternalAllocHelper_ExternalAlloc_BSGraphicsRenderer(Cls* self, Cls* other)
{
    void* rbx;
    if (other->unk10 != 0) {
        rbx = other->unk08;
        if (rbx != nullptr) {
            if (static_cast<Node*>(rbx)->unk1a != 0) {
                goto done;
            }
        }
        rbx = other->unk00;
    } else {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x2000, false, false);
        rbx = static_cast<uint8_t*>(mem) + 0x1fe0;
        BSSmallBlockAllocatorUtil_Pool_AddPageExternal(other, rbx);
    }
done:
    if (rbx != nullptr) {
        return BSSmallBlockAllocatorUtil_Pool_AllocateFromPage(other, rbx);
    }
    return nullptr;
}
}   // namespace ns_BSSmallBlockAllocatorUtil_ExternalAllocHelper_ExternalAlloc_BSGraphicsRenderer

// @f4 0x141d1f490
namespace ns_BSSmallBlockAllocatorUtil_ExternalAllocHelper_ExternalDealloc_BSGraphicsRenderer {
// A block of the arena's circular block list.  src: reasoned name
struct ArenaBlock {
    char pad00[0x08];
    ArenaBlock* next;   // +0x08
};

// The arena owning the block list.  src: reasoned name
struct Arena {
    ArenaBlock* head;   // +0x00
};

extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* memory, void* state);
uint64_t BSSmallBlockAllocatorUtil_BlockPage_QBlockStartAddressExternal(ArenaBlock* block);
void BSSmallBlockAllocatorUtil_Pool_RemovePage(Arena* arena, ArenaBlock* block);
bool BSSmallBlockAllocatorUtil_Pool_DeallocateToPage(Arena* arena, ArenaBlock* block, uint64_t address);

// Releases the arena block holding the address.  src: reasoned name
bool BSSmallBlockAllocatorUtil_ExternalAllocHelper_ExternalDealloc_BSGraphicsRenderer(void* unused, uint64_t address, Arena* arena)
{
    ArenaBlock* head = arena->head;
    if (head != NULL) {
        ArenaBlock* block = head;
        do {
            uint64_t base = BSSmallBlockAllocatorUtil_BlockPage_QBlockStartAddressExternal(block);
            if (address >= base && address < base + 0x2000) {
                if (BSSmallBlockAllocatorUtil_Pool_DeallocateToPage(arena, block, address)) {
                    BSSmallBlockAllocatorUtil_Pool_RemovePage(arena, block);

                    uint64_t start = BSSmallBlockAllocatorUtil_BlockPage_QBlockStartAddressExternal(block);
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

                    MemoryManager_Instance_cbuffer.Deallocate((void*)start, false);
                }
                return true;
            }

            block = block->next;
        } while (block != head);
        return false;
    }
    return false;
}
}   // namespace ns_BSSmallBlockAllocatorUtil_ExternalAllocHelper_ExternalDealloc_BSGraphicsRenderer

// @f4 0x141d1f630
namespace ns_BSGraphics_ResourceCache_BSGraphics_DynamicLineShape_Get {
extern "C" {
    void* BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_BSGraphicsRenderer_3(void* param_rcx);
}

struct BSGraphics_ResourceCache_BSGraphics_DynamicLineShape_Get_Param {
    uint8_t unk00[0x40];
    void* ptr_40;
};

struct BSGraphics_ResourceCache_BSGraphics_DynamicLineShape_Get_Result {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

extern "C" BSGraphics_ResourceCache_BSGraphics_DynamicLineShape_Get_Result* BSGraphics_ResourceCache_BSGraphics_DynamicLineShape_Get(BSGraphics_ResourceCache_BSGraphics_DynamicLineShape_Get_Param* param_rcx)
{
    void* ptr = param_rcx->ptr_40;
    BSGraphics_ResourceCache_BSGraphics_DynamicLineShape_Get_Result* result = static_cast<BSGraphics_ResourceCache_BSGraphics_DynamicLineShape_Get_Result*>(BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_BSGraphicsRenderer_3(ptr));

    if (result != nullptr)
    {
        uint64_t zero = 0;
        result->unk00 = zero;
        result->unk08 = zero;
        result->unk10 = zero;
        result->unk18 = static_cast<uint32_t>(zero);
        result->unk20 = zero;
        result->unk28 = 0xFFFFFFFFU;
    }
    else
    {
        result = nullptr;
    }

    return result;
}
}   // namespace ns_BSGraphics_ResourceCache_BSGraphics_DynamicLineShape_Get

// @f4 0x141d1f670
namespace ns_BSGraphics_ResourceCache_BSGraphics_DynamicTriShape_Get {
// src: reasoned (a zeroed record)
struct Record
{
    Record() : unk00(NULL), unk08(NULL), unk10(NULL), unk18(0), unk20(0) {}

    void*    unk00; // 0x00
    void*    unk08; // 0x08
    void*    unk10; // 0x10
    uint32_t unk18; // 0x18
    uint32_t unk1C;
    uint32_t unk20; // 0x20
    uint32_t unk24;
};

void* BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_BSGraphicsRenderer_2(void* pool); // allocates a record from the pool

// src: reasoned
struct Owner
{
    Record* BSGraphics_ResourceCache_BSGraphics_DynamicTriShape_Get();

    uint8_t unk00[0x40];
    void*   pool; // 0x40
};

// Allocates a new empty record from the owner's pool.
Record* Owner::BSGraphics_ResourceCache_BSGraphics_DynamicTriShape_Get()
{
    void* block = BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_BSGraphicsRenderer_2(pool);
    return block ? new (block) Record() : NULL;
}
}   // namespace ns_BSGraphics_ResourceCache_BSGraphics_DynamicTriShape_Get

// @f4 0x141d1f6b0
namespace ns_BSGraphics_ResourceCache_BSGraphics_LineShape_Get {
namespace BSGraphics {
// A line shape.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct LineShape {
    LineShape() : vertexBuffer(0), indexBuffer(0), vertexDesc(0), indexCount(0) {}

    void* vertexBuffer;
    void* indexBuffer;
    uint64_t vertexDesc;
    uint32_t indexCount;
};

// The pool new cache entries come from.  src: modding community (Buffout 4 PDB)
struct ResourcePool {
    // TLockingUserPool<32,...>::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_BSGraphicsRenderer();
};

// A cache of graphics resources.  src: modding community (Buffout 4 PDB)
template <class T>
class ResourceCache {
public:
    T* Get();

    uint8_t pad00[0x40];
    ResourcePool* pool;  // src: reasoned
};

// A new, empty entry.  src: modding community (Buffout 4 PDB, name); body src: reasoned
template <>
LineShape* ResourceCache<LineShape>::Get()
{
    void* memory = pool->BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_BSGraphicsRenderer();
    return memory ? new (memory) LineShape : 0;
}
}
}   // namespace ns_BSGraphics_ResourceCache_BSGraphics_LineShape_Get

// @f4 0x141d1f6f0
namespace ns_BSGraphics_ResourceCache_BSGraphics_Texture_Get {
extern uint32_t BSGraphics_gState_uiFrameCount;

class ID3D11ShaderResourceView;
class ID3D11Texture2D;
class ID3D11UnorderedAccessView;
class BSEventFlag;
class BSNonReentrantSpinLock;

namespace BSSmallBlockAllocatorUtil
{
template <uint32_t Size, class Allocator, class Lock>
class TLockingUserPool
{
public:
    void* Allocate();
};
}

namespace BSGraphics
{
struct ResourceCacheAllocator
{
};

struct TextureStreamData;

struct TextureHeader
{
    TextureHeader() : uiBits(0) {}
    uint64_t uiBits;
};

template <class T>
struct BSTAtomicValue
{
    BSTAtomicValue() : value(0) {}
    T value;
};

class Texture
{
public:
    Texture()
        : pSRView(nullptr)
        , pTexture2D(nullptr)
        , pUAView(nullptr)
        , pStreamData(nullptr)
        , pRequestEventToWait(nullptr)
        , uiRefCount(0)
    {
        uiCreationFrame = BSGraphics_gState_uiFrameCount;
        uiMinLOD = 0;
        uiDegradeLevel = 0;
        usDesiredDegradeLevel = 0;
        usFlags = 0;
    }

    ID3D11ShaderResourceView* pSRView;
    ID3D11Texture2D* pTexture2D;
    ID3D11UnorderedAccessView* pUAView;
    TextureStreamData* pStreamData;
    BSEventFlag* pRequestEventToWait;
    TextureHeader Header;
    BSTAtomicValue<uint32_t> PendingRequests;
    uint32_t uiRefCount;
    uint32_t uiCreationFrame;
    uint8_t uiMinLOD;
    uint8_t uiDegradeLevel;
    uint8_t usDesiredDegradeLevel;
    uint8_t usFlags;
};

template <class T>
class ResourceCache
{
public:
    T* Get() const;

    char cAllocInstanceBuffer[64];
    BSSmallBlockAllocatorUtil::TLockingUserPool<64, ResourceCacheAllocator, BSNonReentrantSpinLock>* pAlloc;
};

// src: PC_PDB_2019 0x141d1f6f0
template <>
Texture* ResourceCache<Texture>::Get() const
{
    return new (pAlloc->Allocate()) Texture();
}
}
}   // namespace ns_BSGraphics_ResourceCache_BSGraphics_Texture_Get

// @f4 0x141d1f740
namespace ns_BSGraphics_ResourceCache_BSGraphics_TriShape_Get {
struct Node
{
    Node() throw() : a(0), b(0), c(0), d(0) {}

    void* a;            // 0x00
    void* b;            // 0x08
    void* c;            // 0x10
    uint32_t d;         // 0x18
};

void* BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_BSGraphicsRenderer(void* pool);

class Owner
{
public:
    Node* BSGraphics_ResourceCache_BSGraphics_TriShape_Get();

    char pad00[0x40];
    void* pool;         // 0x40
};

Node* Owner::BSGraphics_ResourceCache_BSGraphics_TriShape_Get()
{
    void* memory = BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_BSGraphicsRenderer(pool);
    return memory ? new (memory) Node() : 0;
}
}   // namespace ns_BSGraphics_ResourceCache_BSGraphics_TriShape_Get

// @f4 0x141d1f7a0
namespace ns_BSTScatterTableKernel_GetAt_BSGraphicsRenderer_2 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSGraphicsRenderer_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSGraphicsRenderer_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSGraphicsRenderer_2

// @f4 0x141d1f800
namespace ns_BSTScatterTableBase_GetAtImpl_u_int64_ID3D11InputLayout {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_u_int64_ID3D11InputLayout(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_u_int64_ID3D11InputLayout

// @f4 0x141d1f9a0
namespace ns_BSGraphics_Renderer_GetCustomShaderConstantGroup {
struct ID3D11Resource;
struct ID3D11Buffer;

struct D3D11_MAPPED_SUBRESOURCE {
    void* pData;
    uint32_t RowPitch;
    uint32_t DepthPitch;
};

enum D3D11_MAP {
    D3D11_MAP_READ = 1,
    D3D11_MAP_WRITE = 2,
    D3D11_MAP_READ_WRITE = 3,
    D3D11_MAP_WRITE_DISCARD = 4,
    D3D11_MAP_WRITE_NO_OVERWRITE = 5
};

struct ID3D11DeviceContext {
    virtual long __stdcall QueryInterface(const void* riid, void** object);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
    virtual void __stdcall GetDevice(void** device);
    virtual long __stdcall GetPrivateData(const void* guid, uint32_t* size, void* data);
    virtual long __stdcall SetPrivateData(const void* guid, uint32_t size, const void* data);
    virtual long __stdcall SetPrivateDataInterface(const void* guid, const void* data);
    virtual void __stdcall VSSetConstantBuffers(uint32_t startSlot, uint32_t count, ID3D11Buffer* const* buffers);
    virtual void __stdcall PSSetShaderResources(uint32_t startSlot, uint32_t count, void* const* views);
    virtual void __stdcall PSSetShader(void* shader, void* const* instances, uint32_t count);
    virtual void __stdcall PSSetSamplers(uint32_t startSlot, uint32_t count, void* const* samplers);
    virtual void __stdcall VSSetShader(void* shader, void* const* instances, uint32_t count);
    virtual void __stdcall DrawIndexed(uint32_t indexCount, uint32_t startIndex, int32_t baseVertex);
    virtual void __stdcall Draw(uint32_t vertexCount, uint32_t startVertex);
    virtual long __stdcall Map(ID3D11Buffer* resource, uint32_t subresource, D3D11_MAP mapType, uint32_t mapFlags, D3D11_MAPPED_SUBRESOURCE* mapped);
};

namespace BSGraphics {

class ConstantGroup {
public:
    ID3D11Buffer* pBuffer;
    float* pData;
    bool DataIsCpuWorkBuffer;
};

// Per-thread renderer state.
struct ThreadState {
    uint64_t unk00;
    ID3D11Buffer* CustomConstantBuffers[64];    // 0x08, indexed by register count
    uint8_t unk208[0x1b50 - 0x208];
    ConstantGroup CustomConstantGroup;          // 0x1b50
};

}

extern __declspec(thread) BSGraphics::ThreadState* BSGraphics_pCurContext;
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;

namespace BSGraphics {

class Renderer {
public:
    ConstantGroup* GetCustomShaderConstantGroup(unsigned int auiNumRegisters, float** apfData);

    bool bSkipNextPresent;
};

// src: PC_PDB_2019 0x141d1f9a0
ConstantGroup* Renderer::GetCustomShaderConstantGroup(unsigned int auiNumRegisters, float** apfData)
{
    ThreadState* state = BSGraphics_pCurContext;
    ConstantGroup* group = &state->CustomConstantGroup;
    group->pBuffer = state->CustomConstantBuffers[auiNumRegisters];
    D3D11_MAPPED_SUBRESOURCE mappedData;
    BSGraphics_pContext->Map(group->pBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedData);
    *apfData = static_cast<float*>(mappedData.pData);
    return group;
}

}
}   // namespace ns_BSGraphics_Renderer_GetCustomShaderConstantGroup

// @f4 0x141d1fb70
namespace ns_BSTScatterTableKernel_GetNewEntry_BSGraphicsRenderer {
// Scatter-table entry: key, value, and the next free entry. // src: PDB 1.10.155
struct ScatterEntry
{
    unsigned __int64 key;          // 0x00 // src: PDB 1.10.155
    void* value;                   // 0x08 // src: PDB 1.10.155
    ScatterEntry* pNext;           // 0x10 // src: PDB 1.10.155
};

// Kernel counters: table size, free-slot count and the last slot probed. // src: PDB 1.10.155
struct ScatterKernel
{
    unsigned int reserved;         // 0x00
    unsigned int uiSize;           // 0x04 // src: PDB 1.10.155
    unsigned int uiFree;           // 0x08 // src: PDB 1.10.155
    unsigned int uiLastFree;       // 0x0c // src: PDB 1.10.155
};

// BSTScatterTableKernel<...>::GetNewEntry // src: PDB 1.10.155
ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSGraphicsRenderer(ScatterKernel* apKernel, ScatterEntry* apTable)
{
    unsigned int uiFree = apKernel->uiFree;
    ScatterEntry* result = nullptr;
    if (uiFree != 0)
    {
        unsigned int uiSizeMask = apKernel->uiSize - 1;
        do
        {
            apKernel->uiLastFree = uiSizeMask & (apKernel->uiLastFree - 1);
            if (apTable[apKernel->uiLastFree].pNext == nullptr)
                result = &apTable[apKernel->uiLastFree];
        } while (result == nullptr);
        apKernel->uiFree = uiFree - 1;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSGraphicsRenderer

// @f4 0x141d1fd30
namespace ns_BSGraphics_ResourceCache_BSGraphics_DynamicLineShape_Init {
class BSSmallBlockAllocator;

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern BSSmallBlockAllocator* cbuffer_1072;

class MemoryManager {
public:
    static BSSmallBlockAllocator* GetSmallBlockAllocator() {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return cbuffer_1072;
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);

};

namespace BSSmallBlockAllocatorUtil {
class UserPoolBase {
protected:
    UserPoolBase(BSSmallBlockAllocator* allocator, unsigned __int64 blockSize, unsigned int count);
    virtual ~UserPoolBase();

private:
    char poolState[0x30];
};

template <unsigned int BlockSize, class Allocator, class Lock>
class TLockingUserPool : public UserPoolBase {
public:
    __forceinline explicit TLockingUserPool(unsigned int count)
        : UserPoolBase(Allocator::GetAllocator(), BlockSize, count), lock() {}
    virtual ~TLockingUserPool();

private:
    Lock lock;
};
}

class BSNonReentrantSpinLock {
public:
    BSNonReentrantSpinLock() : lockCount(0) {}

private:
    unsigned int lockCount;
};

namespace BSGraphics {
struct ResourceCacheAllocator {
    static BSSmallBlockAllocator* GetAllocator() {
        return MemoryManager::GetSmallBlockAllocator();
    }
};

class DynamicLineShape {
    char resourceStorage[48];
};

template <class Resource>
class ResourceCache {
public:
    void Init(unsigned int auiSize);

private:
    typedef BSSmallBlockAllocatorUtil::TLockingUserPool<
        sizeof(Resource), ResourceCacheAllocator, BSNonReentrantSpinLock> Pool;
    char cAllocInstanceBuffer[64];
    Pool* pAlloc;
};
}

// src: PC_PDB_2019 0x141d1fd30
template <>
void BSGraphics::ResourceCache<BSGraphics::DynamicLineShape>::Init(unsigned int auiSize) {
    if (!pAlloc)
        pAlloc = new (cAllocInstanceBuffer) Pool(auiSize);
}
}   // namespace ns_BSGraphics_ResourceCache_BSGraphics_DynamicLineShape_Init

// @f4 0x141d1fdb0
namespace ns_BSGraphics_ResourceCache_BSGraphics_DynamicTriShape_Init {
class BSSmallBlockAllocator;

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern BSSmallBlockAllocator* cbuffer_1072;

class MemoryManager {
public:
    static BSSmallBlockAllocator* GetSmallBlockAllocator() {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return cbuffer_1072;
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);

};

namespace BSSmallBlockAllocatorUtil {
class UserPoolBase {
protected:
    UserPoolBase(BSSmallBlockAllocator* allocator, unsigned __int64 blockSize, unsigned int count);
    virtual ~UserPoolBase();

private:
    char poolState[0x30];
};

template <unsigned int BlockSize, class Allocator, class Lock>
class TLockingUserPool : public UserPoolBase {
public:
    __forceinline explicit TLockingUserPool(unsigned int count)
        : UserPoolBase(Allocator::GetAllocator(), BlockSize, count), lock() {}
    virtual ~TLockingUserPool();

private:
    Lock lock;
};
}

class BSNonReentrantSpinLock {
public:
    BSNonReentrantSpinLock() : lockCount(0) {}

private:
    unsigned int lockCount;
};

namespace BSGraphics {
struct ResourceCacheAllocator {
    static BSSmallBlockAllocator* GetAllocator() {
        return MemoryManager::GetSmallBlockAllocator();
    }
};

class DynamicTriShape {
    char resourceStorage[40];
};

template <class Resource>
class ResourceCache {
public:
    void Init(unsigned int auiSize);

private:
    typedef BSSmallBlockAllocatorUtil::TLockingUserPool<
        sizeof(Resource), ResourceCacheAllocator, BSNonReentrantSpinLock> Pool;
    char cAllocInstanceBuffer[64];
    Pool* pAlloc;
};
}

// src: PC_PDB_2019 0x141d1fdb0
template <>
void BSGraphics::ResourceCache<BSGraphics::DynamicTriShape>::Init(unsigned int auiSize) {
    if (!pAlloc)
        pAlloc = new (cAllocInstanceBuffer) Pool(auiSize);
}
}   // namespace ns_BSGraphics_ResourceCache_BSGraphics_DynamicTriShape_Init

// @f4 0x141d1fe30
namespace ns_BSGraphics_ResourceCache_BSGraphics_LineShape_Init {
class BSSmallBlockAllocator;

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern BSSmallBlockAllocator* cbuffer_1072;

class MemoryManager {
public:
    static BSSmallBlockAllocator* GetSmallBlockAllocator() {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return cbuffer_1072;
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);

};

namespace BSSmallBlockAllocatorUtil {
class UserPoolBase {
protected:
    UserPoolBase(BSSmallBlockAllocator* allocator, unsigned __int64 blockSize, unsigned int count);
    virtual ~UserPoolBase();

private:
    char poolState[0x30];
};

template <unsigned int BlockSize, class Allocator, class Lock>
class TLockingUserPool : public UserPoolBase {
public:
    __forceinline explicit TLockingUserPool(unsigned int count)
        : UserPoolBase(Allocator::GetAllocator(), BlockSize, count), lock() {}
    virtual ~TLockingUserPool();

private:
    Lock lock;
};
}

class BSNonReentrantSpinLock {
public:
    BSNonReentrantSpinLock() : lockCount(0) {}

private:
    unsigned int lockCount;
};

namespace BSGraphics {
struct ResourceCacheAllocator {
    static BSSmallBlockAllocator* GetAllocator() {
        return MemoryManager::GetSmallBlockAllocator();
    }
};

class LineShape {
    char resourceStorage[32];
};

template <class Resource>
class ResourceCache {
public:
    void Init(unsigned int auiSize);

private:
    typedef BSSmallBlockAllocatorUtil::TLockingUserPool<
        sizeof(Resource), ResourceCacheAllocator, BSNonReentrantSpinLock> Pool;
    char cAllocInstanceBuffer[64];
    Pool* pAlloc;
};
}

// src: PC_PDB_2019 0x141d1fe30
template <>
void BSGraphics::ResourceCache<BSGraphics::LineShape>::Init(unsigned int auiSize) {
    if (!pAlloc)
        pAlloc = new (cAllocInstanceBuffer) Pool(auiSize);
}
}   // namespace ns_BSGraphics_ResourceCache_BSGraphics_LineShape_Init

// @f4 0x141d1feb0
namespace ns_BSGraphics_ResourceCache_BSGraphics_TriShape_Init {
class BSSmallBlockAllocator;

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern BSSmallBlockAllocator* cbuffer_1072;

class MemoryManager {
public:
    static BSSmallBlockAllocator* GetSmallBlockAllocator() {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return cbuffer_1072;
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);

};

namespace BSSmallBlockAllocatorUtil {
class UserPoolBase {
protected:
    UserPoolBase(BSSmallBlockAllocator* allocator, unsigned __int64 blockSize, unsigned int count);
    virtual ~UserPoolBase();

private:
    char poolState[0x30];
};

template <unsigned int BlockSize, class Allocator, class Lock>
class TLockingUserPool : public UserPoolBase {
public:
    __forceinline explicit TLockingUserPool(unsigned int count)
        : UserPoolBase(Allocator::GetAllocator(), BlockSize, count), lock() {}
    virtual ~TLockingUserPool();

private:
    Lock lock;
};
}

class BSNonReentrantSpinLock {
public:
    BSNonReentrantSpinLock() : lockCount(0) {}

private:
    unsigned int lockCount;
};

namespace BSGraphics {
struct ResourceCacheAllocator {
    static BSSmallBlockAllocator* GetAllocator() {
        return MemoryManager::GetSmallBlockAllocator();
    }
};

class TriShape {
    char resourceStorage[32];
};

template <class Resource>
class ResourceCache {
public:
    void Init(unsigned int auiSize);

private:
    typedef BSSmallBlockAllocatorUtil::TLockingUserPool<
        sizeof(Resource), ResourceCacheAllocator, BSNonReentrantSpinLock> Pool;
    char cAllocInstanceBuffer[64];
    Pool* pAlloc;
};
}

// src: PC_PDB_2019 0x141d1feb0
template <>
void BSGraphics::ResourceCache<BSGraphics::TriShape>::Init(unsigned int auiSize) {
    if (!pAlloc)
        pAlloc = new (cAllocInstanceBuffer) Pool(auiSize);
}
}   // namespace ns_BSGraphics_ResourceCache_BSGraphics_TriShape_Init

// @f4 0x141d1ff30
namespace ns_BSGraphics_ResourceCache_BSGraphics_TriShapeDataAccess_Init {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* cbuffer_1072;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*);

class BSNonReentrantSpinLock;
namespace BSGraphics { struct ResourceCacheAllocator; }

class __declspec(novtable) BSSmallBlockAllocatorUtil_UserPoolBase_ctor_
{
public:
    BSSmallBlockAllocatorUtil_UserPoolBase_ctor_(void* manager, uint32_t size, uint32_t count);
    virtual void Dummy() = 0;
    char pad[0x30];
    uint32_t extra;
};

namespace BSSmallBlockAllocatorUtil
{
    template <int N, class A, class L>
    class TLockingUserPool : public BSSmallBlockAllocatorUtil_UserPoolBase_ctor_
    {
    public:
        TLockingUserPool(void* manager, uint32_t count)
            : BSSmallBlockAllocatorUtil_UserPoolBase_ctor_(manager, N, count) { extra = 0; }
        virtual void Dummy();
    };
    template <int N, class A, class L>
    void TLockingUserPool<N, A, L>::Dummy() {}
}

template class BSSmallBlockAllocatorUtil::TLockingUserPool<0x38, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>;
typedef BSSmallBlockAllocatorUtil::TLockingUserPool<0x38, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock> Pool38;

inline void* GetManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return cbuffer_1072;
}

namespace BSGraphics {
class TriShapeDataAccess;
template <class T> class ResourceCache
{
public:
    void Init(unsigned int auiSize);
    char cAllocInstanceBuffer[64];
    Pool38* pAlloc;
};

// src: PC_PDB_2019 0x141d4ebb0
template <class T>
void ResourceCache<T>::Init(unsigned int auiSize)
{
    if (!pAlloc)
    {
        new (cAllocInstanceBuffer) Pool38(GetManager(), auiSize);
        pAlloc = (Pool38*)cAllocInstanceBuffer;
    }
}
template void ResourceCache<TriShapeDataAccess>::Init(unsigned int);
}
}   // namespace ns_BSGraphics_ResourceCache_BSGraphics_TriShapeDataAccess_Init

// @f4 0x141d1ffd0
namespace ns_BSGraphics_RendererShadowState_Invalidate {
void BSGraphics_RendererShadowState_Invalidate(uint64_t arg1)
{
    *reinterpret_cast<uint32_t*>(arg1) = 0xffffffffu;
    *reinterpret_cast<uint32_t*>(arg1 + 0x4) = 0xffff;
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 0xffff;
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = 0xffff;
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0xffff;
    *reinterpret_cast<uint32_t*>(arg1 + 0x14) = 0xffff;
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = 0xffff;
    *reinterpret_cast<uint32_t*>(arg1 + 0x1c) = 0xffff;
    *reinterpret_cast<uint32_t*>(arg1 + 0x20) = 0xffff;
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = 0xff;
    uint64_t loopValue1 = arg1 + 0x2a0;
    uint64_t loopValue2 = static_cast<uint64_t>(16);
    for (;;) {
        *reinterpret_cast<uint64_t*>(loopValue1 - 0x140) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(loopValue1) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(loopValue1 + 0x140) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(loopValue1 + 0x280) = static_cast<uint64_t>(0);
        loopValue1 = loopValue1 + 0x8;
        loopValue2 = (loopValue2 - 1);
        if (loopValue2 != 0) {
            continue;
        } else {
            *reinterpret_cast<uint64_t*>(arg1 + 0x5e0) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x5e8) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x5f0) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x5f8) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x600) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x608) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x610) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x618) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x620) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x638) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x650) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x668) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x628) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x640) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x658) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x670) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x630) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x648) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x660) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x678) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x688) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x690) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x698) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x6a0) = static_cast<uint64_t>(0);
            return;
        }
    }
}
}   // namespace ns_BSGraphics_RendererShadowState_Invalidate

// @f4 0x142af5b00
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSGraphicsRenderer {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSGraphicsRenderer();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSGraphicsRenderer()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSGraphicsRenderer);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSGraphicsRenderer

// @f4 0x142af5b10
namespace ns_init_EventQueryPool {
extern "C" void* memset_2(void* dest, int value, size_t count);
extern "C" uint8_t EventQueryPool_2;
extern "C" uint32_t EventQueryPool_uiQueueStart;
extern "C" uint32_t EventQueryPool_uiQueueEnd;
extern "C" uint32_t EventQueryPool_uiQueueFetched;
extern "C" uint32_t EventQueryPool_uiQueueAlloced;

extern "C" void init_EventQueryPool()
{
    memset_2(&EventQueryPool_2, 0, 0x800);
    EventQueryPool_uiQueueStart = 0;
    EventQueryPool_uiQueueEnd = 0;
    EventQueryPool_uiQueueFetched = 0;
    EventQueryPool_uiQueueAlloced = 0;
}
}   // namespace ns_init_EventQueryPool

// @f4 0x142af5b50
namespace ns_init_FreeCubeMapRenderTargets {
extern unsigned char FreeCubeMapRenderTargets[];
void BSTLocklessQueue_ObjQueueBase_ctor_BSGraphicsRenderer(void*);

void init_FreeCubeMapRenderTargets()
{
    BSTLocklessQueue_ObjQueueBase_ctor_BSGraphicsRenderer(FreeCubeMapRenderTargets);
}
}   // namespace ns_init_FreeCubeMapRenderTargets

// @f4 0x142af5b60
namespace ns_init_FreeDepthStencilTargets {
extern unsigned char FreeDepthStencilTargets[];
void BSTLocklessQueue_ObjQueueBase_ctor_BSGraphicsRenderer_3(void*);

void init_FreeDepthStencilTargets()
{
    BSTLocklessQueue_ObjQueueBase_ctor_BSGraphicsRenderer_3(FreeDepthStencilTargets);
}
}   // namespace ns_init_FreeDepthStencilTargets

// @f4 0x142af5b70
namespace ns_init_FreeRenderTargets {
extern unsigned char FreeRenderTargets[];
void BSTLocklessQueue_ObjQueueBase_ctor_BSGraphicsRenderer_2(void*);

void init_FreeRenderTargets()
{
    BSTLocklessQueue_ObjQueueBase_ctor_BSGraphicsRenderer_2(FreeRenderTargets);
}
}   // namespace ns_init_FreeRenderTargets

// @f4 0x142af5bd0
namespace ns_init_BSGraphics_InputLayoutLock {
extern unsigned char BSGraphics_InputLayoutLock[];
extern unsigned char atexit_BSGraphics_InputLayoutLock[];
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);

void atexit_atonexit(void (*)());

void init_BSGraphics_InputLayoutLock()
{
    InitializeCriticalSection(&BSGraphics_InputLayoutLock);
    atexit_atonexit((void (*)())&atexit_BSGraphics_InputLayoutLock);
}
}   // namespace ns_init_BSGraphics_InputLayoutLock

// @f4 0x142af5c00
namespace ns_init_BSGraphics_OcclusionQueryA {
struct init_BSGraphics_OcclusionQueryA_Entry
{
    void*    value; // 0x00
    uint32_t count; // 0x08
    uint32_t unk0c;
};

extern init_BSGraphics_OcclusionQueryA_Entry BSGraphics_OcclusionQueryA[256];

// Static initialiser: empty entries with count 1.
void init_BSGraphics_OcclusionQueryA()
{
    init_BSGraphics_OcclusionQueryA_Entry* entry = BSGraphics_OcclusionQueryA;
    for (int32_t i = 0xff; i >= 0; --i)
    {
        entry->value = NULL;
        entry->count = 1;
        ++entry;
    }
}
}   // namespace ns_init_BSGraphics_OcclusionQueryA

// @f4 0x142af5c30
namespace ns_init_BSGraphics_OcclusionQueryPool {
extern char BSGraphics_OcclusionQueryPool[0x1000];
extern uint32_t BSGraphics_OcclusionQueryPool_uiQueueStart;
extern uint32_t BSGraphics_OcclusionQueryPool_uiQueueFetched;
extern uint32_t BSGraphics_OcclusionQueryPool_uiQueueEnd;
extern uint32_t BSGraphics_OcclusionQueryPool_uiQueueAlloced;

// Clears the 4 KB block at 0x1461e4100 and the four counters after it.
void init_BSGraphics_OcclusionQueryPool()
{
    memset(BSGraphics_OcclusionQueryPool, 0, sizeof(BSGraphics_OcclusionQueryPool));
    BSGraphics_OcclusionQueryPool_uiQueueStart = 0;
    BSGraphics_OcclusionQueryPool_uiQueueEnd = 0;
    BSGraphics_OcclusionQueryPool_uiQueueFetched = 0;
    BSGraphics_OcclusionQueryPool_uiQueueAlloced = 0;
}
}   // namespace ns_init_BSGraphics_OcclusionQueryPool

// @f4 0x142af5c70
namespace ns_init_NVHBAO_bBackgroundAOEnable {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// Dynamic initializer of NVHBAO::bBackgroundAOEnable: files the allocation under context 99 and adds the
// setting to its INI preference collection.
// src: PDB 1.10.155 (0x142af5c70; object at 0x14384f850)

extern SettingT<INIPrefSettingCollection> NVHBAO_bBackgroundAOEnable;   // NVHBAO::bBackgroundAOEnable

void atexit_NVHBAO_bBackgroundAOEnable();   // the setting's dynamic atexit destructor

// The constructor body the game wrote for every setting.
class SettingInitializer : public SettingT<INIPrefSettingCollection>
{
public:
    static void AddToCollection(SettingT<INIPrefSettingCollection>* setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

// The engine files a setting's allocation under memory context 99 for the duration of the call.
struct MemoryContextScope
{
    uint32_t previousContext;
    MemoryContextScope() : previousContext(etMemContextS_2) { etMemContextS_2 = 99; }
    ~MemoryContextScope() { etMemContextS_2 = previousContext; }
};

void init_NVHBAO_bBackgroundAOEnable()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            MemoryContextScope scope;
            SettingInitializer::AddToCollection(&NVHBAO_bBackgroundAOEnable);
        }
    };
    reinterpret_cast<SettingInit &>(NVHBAO_bBackgroundAOEnable).SettingInit::SettingInit();
    atexit(atexit_NVHBAO_bBackgroundAOEnable);
}
}   // namespace ns_init_NVHBAO_bBackgroundAOEnable

// @f4 0x142af5ce0
namespace ns_init_NVHBAO_bBlurEnable {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// src: placeholder name init_NVHBAO_bBlurEnable (dynamic initializer for 'bBlurEnable', PC_PDB_2019 0x142af5ce0)

extern SettingT<INIPrefSettingCollection> NVHBAO_bBlurEnable;
extern void atexit_NVHBAO_bBlurEnable();

struct IniSettingAccess : SettingT<INIPrefSettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS_2) { etMemContextS_2 = value; }
    ~ContextScope() { etMemContextS_2 = previous; }
};

int init_NVHBAO_bBlurEnable()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&NVHBAO_bBlurEnable);
        }
    };
    reinterpret_cast<SettingInit &>(NVHBAO_bBlurEnable).SettingInit::SettingInit();
    return atexit(atexit_NVHBAO_bBlurEnable);
}
}   // namespace ns_init_NVHBAO_bBlurEnable

// @f4 0x142af5d50
namespace ns_init_NVHBAO_bBlurSharpnessProfileEnable {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// src: placeholder name init_NVHBAO_bBlurSharpnessProfileEnable (dynamic initializer for 'bBlurSharpnessProfileEnable', PC_PDB_2019 0x142af5d50)

extern SettingT<INIPrefSettingCollection> NVHBAO_bBlurSharpnessProfileEnable;
extern void atexit_NVHBAO_bBlurSharpnessProfileEnable();

struct IniSettingAccess : SettingT<INIPrefSettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS_2) { etMemContextS_2 = value; }
    ~ContextScope() { etMemContextS_2 = previous; }
};

int init_NVHBAO_bBlurSharpnessProfileEnable()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&NVHBAO_bBlurSharpnessProfileEnable);
        }
    };
    reinterpret_cast<SettingInit &>(NVHBAO_bBlurSharpnessProfileEnable).SettingInit::SettingInit();
    return atexit(atexit_NVHBAO_bBlurSharpnessProfileEnable);
}
}   // namespace ns_init_NVHBAO_bBlurSharpnessProfileEnable

// @f4 0x142af5dc0
namespace ns_init_NVHBAO_bDepthThresholdEnable {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// src: placeholder name init_NVHBAO_bDepthThresholdEnable (dynamic initializer for 'bDepthThresholdEnable', PC_PDB_2019 0x142af5dc0)

extern SettingT<INIPrefSettingCollection> NVHBAO_bDepthThresholdEnable;
extern void atexit_NVHBAO_bDepthThresholdEnable();

struct IniSettingAccess : SettingT<INIPrefSettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS_2) { etMemContextS_2 = value; }
    ~ContextScope() { etMemContextS_2 = previous; }
};

int init_NVHBAO_bDepthThresholdEnable()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&NVHBAO_bDepthThresholdEnable);
        }
    };
    reinterpret_cast<SettingInit &>(NVHBAO_bDepthThresholdEnable).SettingInit::SettingInit();
    return atexit(atexit_NVHBAO_bDepthThresholdEnable);
}
}   // namespace ns_init_NVHBAO_bDepthThresholdEnable

// @f4 0x142af5e30
namespace ns_init_NVHBAO_bEnable {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// src: placeholder name init_NVHBAO_bEnable (dynamic initializer for 'bEnable', PC_PDB_2019 0x142af5e30)

extern SettingT<INIPrefSettingCollection> NVHBAO_bEnable;
extern void atexit_NVHBAO_bEnable();

struct IniSettingAccess : SettingT<INIPrefSettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS_2) { etMemContextS_2 = value; }
    ~ContextScope() { etMemContextS_2 = previous; }
};

int init_NVHBAO_bEnable()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&NVHBAO_bEnable);
        }
    };
    reinterpret_cast<SettingInit &>(NVHBAO_bEnable).SettingInit::SettingInit();
    return atexit(atexit_NVHBAO_bEnable);
}
}   // namespace ns_init_NVHBAO_bEnable

// @f4 0x142af5ea0
namespace ns_init_BSGraphics_bShaderCache {
// src: placeholder name init_BSGraphics_bShaderCache (dynamic initializer for 'bShaderCache', PC_PDB_2019 0x142af5ea0)

extern SettingT<INISettingCollection> BSGraphics_bShaderCache;
extern void atexit_BSGraphics_bShaderCache();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS_2) { etMemContextS_2 = value; }
    ~ContextScope() { etMemContextS_2 = previous; }
};

struct SettingLifetime {
    ~SettingLifetime();   // Setting::~Setting
};

struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&BSGraphics_bShaderCache);
    }
};

int init_BSGraphics_bShaderCache()
{
    reinterpret_cast<SettingInit &>(BSGraphics_bShaderCache).SettingInit::SettingInit();
    return atexit(atexit_BSGraphics_bShaderCache);
}
}   // namespace ns_init_BSGraphics_bShaderCache

// @f4 0x142af5f10
namespace ns_init_NVHBAO_eBlurRadius {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// src: placeholder name init_NVHBAO_eBlurRadius (dynamic initializer for 'eBlurRadius', PC_PDB_2019 0x142af5f10)

extern SettingT<INIPrefSettingCollection> NVHBAO_eBlurRadius;
extern void atexit_NVHBAO_eBlurRadius();

struct IniSettingAccess : SettingT<INIPrefSettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS_2) { etMemContextS_2 = value; }
    ~ContextScope() { etMemContextS_2 = previous; }
};

int init_NVHBAO_eBlurRadius()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&NVHBAO_eBlurRadius);
        }
    };
    reinterpret_cast<SettingInit &>(NVHBAO_eBlurRadius).SettingInit::SettingInit();
    return atexit(atexit_NVHBAO_eBlurRadius);
}
}   // namespace ns_init_NVHBAO_eBlurRadius

// @f4 0x142af5f80
namespace ns_init_NVHBAO_eDepthClampMode {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// src: placeholder name init_NVHBAO_eDepthClampMode (dynamic initializer for 'eDepthClampMode', PC_PDB_2019 0x142af5f80)

extern SettingT<INIPrefSettingCollection> NVHBAO_eDepthClampMode;
extern void atexit_NVHBAO_eDepthClampMode();

struct IniSettingAccess : SettingT<INIPrefSettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS_2) { etMemContextS_2 = value; }
    ~ContextScope() { etMemContextS_2 = previous; }
};

int init_NVHBAO_eDepthClampMode()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&NVHBAO_eDepthClampMode);
        }
    };
    reinterpret_cast<SettingInit &>(NVHBAO_eDepthClampMode).SettingInit::SettingInit();
    return atexit(atexit_NVHBAO_eDepthClampMode);
}
}   // namespace ns_init_NVHBAO_eDepthClampMode

// @f4 0x142af65f0
namespace ns_init_BSGraphics_gRenderer {
extern uint64_t BSGraphics_pData;
extern volatile uint64_t BSGraphics_pDefaultContext;
extern uint64_t BSGraphics_gRenderer_Data_pShadowState;
extern uint64_t BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pTexture;
extern uint64_t BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSView_0;
extern uint64_t BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSView_1;
extern uint64_t BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSView_2;
extern uint64_t BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSView_3;
extern uint64_t BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSViewReadOnlyDepth_0;
extern uint64_t BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSViewReadOnlyDepth_1;
extern uint64_t BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSViewReadOnlyDepth_2;
extern uint64_t BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSViewReadOnlyDepth_3;
extern uint64_t BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSViewReadOnlyStencil_0;
extern uint64_t BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSViewReadOnlyStencil_1;
extern uint64_t BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSViewReadOnlyStencil_2;
extern uint64_t BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSViewReadOnlyStencil_3;
extern uint64_t BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSViewReadOnlyDepthStencil_0;
extern uint64_t BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSViewReadOnlyDepthStencil_1;
extern uint64_t BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSViewReadOnlyDepthStencil_2;
extern uint64_t BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSViewReadOnlyDepthStencil_3;
extern __m128i BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pSRViewDepth;

extern __declspec(thread) uint64_t BSGraphics_pCurContext;

extern "C" void BSGraphics_RendererData_ctor(uint64_t self);
extern "C" void atexit_atonexit(void* fn);
extern "C" void atexit_BSGraphics_gRenderer(void);

void init_BSGraphics_gRenderer(void)
{
    BSGraphics_RendererData_ctor((uint64_t)&BSGraphics_gRenderer_Data_pShadowState);
    BSGraphics_pData = (uint64_t)&BSGraphics_gRenderer_Data_pShadowState;
    uint64_t mem = BSGraphics_pCurContext;
    if (mem == 0)
        mem = BSGraphics_pDefaultContext;
    mem += 0x1b70;
    __m128i zero = _mm_setzero_si128();
    BSGraphics_gRenderer_Data_pShadowState = mem;
    BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSView_0 = 0;
    BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSViewReadOnlyDepth_0 = 0;
    BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSViewReadOnlyStencil_0 = 0;
    BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pSRViewDepth = zero;
    BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSViewReadOnlyDepthStencil_0 = 0;
    BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSView_1 = 0;
    BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSViewReadOnlyDepth_1 = 0;
    BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSViewReadOnlyStencil_1 = 0;
    BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSViewReadOnlyDepthStencil_1 = 0;
    BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSView_2 = 0;
    BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSViewReadOnlyDepth_2 = 0;
    BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSViewReadOnlyStencil_2 = 0;
    BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSViewReadOnlyDepthStencil_2 = 0;
    BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSView_3 = 0;
    BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSViewReadOnlyDepth_3 = 0;
    BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSViewReadOnlyStencil_3 = 0;
    BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pDSViewReadOnlyDepthStencil_3 = 0;
    BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pTexture = 0;
    atexit_atonexit((void*)&atexit_BSGraphics_gRenderer);
}
}   // namespace ns_init_BSGraphics_gRenderer

// @f4 0x142af66e0
namespace ns_init_BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA {
extern unsigned char BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA_0_TexCoordTransform_b[];

void init_BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA()
{
    uint32_t loopValue1 = 0x3fff;
    uint64_t loopValue2 = reinterpret_cast<uintptr_t>(BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA_0_TexCoordTransform_b);
    do {
        loopValue1 = (loopValue1 - 1);
        *reinterpret_cast<uint64_t*>(loopValue2 - 0x8) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(loopValue2) = static_cast<uint64_t>(0);
        loopValue2 = loopValue2 + 0x38;
    } while (static_cast<int32_t>(loopValue1) >= 0);
}
}   // namespace ns_init_BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA

// @f4 0x142af6710
namespace ns_init_BSGraphics_pAlphaTestZPrePassDrawDataA {
struct Slot48 { void* pad; void* a; void* b; char rest[0x30]; };
extern Slot48 BSGraphics_pAlphaTestZPrePassDrawDataA_0_pAlpha[];
void ClearSlotTable() { Slot48* p = BSGraphics_pAlphaTestZPrePassDrawDataA_0_pAlpha; for (int i = 0x3fff; i >= 0; --i, ++p) { p->a = 0; p->b = 0; } }
}   // namespace ns_init_BSGraphics_pAlphaTestZPrePassDrawDataA

// @f4 0x142af6740
namespace ns_init_BSGraphics_pFPAlphaTestZPrePassDrawDataA {
extern unsigned char BSGraphics_pFPAlphaTestZPrePassDrawDataA_0_TexCoordTransform_b[];

void init_BSGraphics_pFPAlphaTestZPrePassDrawDataA()
{
    uint32_t loopValue1 = 0x3fff;
    uint64_t loopValue2 = reinterpret_cast<uintptr_t>(BSGraphics_pFPAlphaTestZPrePassDrawDataA_0_TexCoordTransform_b);
    do {
        loopValue1 = (loopValue1 - 1);
        *reinterpret_cast<uint64_t*>(loopValue2 - 0x8) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(loopValue2) = static_cast<uint64_t>(0);
        loopValue2 = loopValue2 + 0x48;
    } while (static_cast<int32_t>(loopValue1) >= 0);
}
}   // namespace ns_init_BSGraphics_pFPAlphaTestZPrePassDrawDataA

// @f4 0x142af6770
namespace ns_init_BSGraphics_strShaderIDPath {
// src: placeholder name init_BSGraphics_strShaderIDPath (dynamic initializer for 'strShaderIDPath', PC_PDB_2019 0x142af6770)

extern SettingT<INISettingCollection> BSGraphics_strShaderIDPath;
extern void atexit_BSGraphics_strShaderIDPath();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS_2) { etMemContextS_2 = value; }
    ~ContextScope() { etMemContextS_2 = previous; }
};

struct SettingLifetime {
    ~SettingLifetime();   // Setting::~Setting
};

struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&BSGraphics_strShaderIDPath);
    }
};

int init_BSGraphics_strShaderIDPath()
{
    reinterpret_cast<SettingInit &>(BSGraphics_strShaderIDPath).SettingInit::SettingInit();
    return atexit(atexit_BSGraphics_strShaderIDPath);
}
}   // namespace ns_init_BSGraphics_strShaderIDPath

// @f4 0x142bfec70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSGraphicsRenderer {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSGraphicsRenderer()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSGraphicsRenderer

// @f4 0x142bfec80
namespace ns_atexit_BSGraphics_InputLayoutLock {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION BSGraphics_InputLayoutLock;

void atexit_BSGraphics_InputLayoutLock()
{
    DeleteCriticalSection(&BSGraphics_InputLayoutLock);
}
}   // namespace ns_atexit_BSGraphics_InputLayoutLock

// @f4 0x142bfec90
namespace ns_atexit_NVHBAO_bBackgroundAOEnable {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> NVHBAO_bBackgroundAOEnable;

void atexit_NVHBAO_bBackgroundAOEnable()
{
    NVHBAO_bBackgroundAOEnable.~SettingT<INIPrefSettingCollection>();
}
}   // namespace ns_atexit_NVHBAO_bBackgroundAOEnable

// @f4 0x142bfece0
namespace ns_atexit_NVHBAO_bBlurEnable {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> NVHBAO_bBlurEnable;

void atexit_NVHBAO_bBlurEnable()
{
    NVHBAO_bBlurEnable.~SettingT<INIPrefSettingCollection>();
}
}   // namespace ns_atexit_NVHBAO_bBlurEnable

// @f4 0x142bfed30
namespace ns_atexit_NVHBAO_bBlurSharpnessProfileEnable {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> NVHBAO_bBlurSharpnessProfileEnable;

void atexit_NVHBAO_bBlurSharpnessProfileEnable()
{
    NVHBAO_bBlurSharpnessProfileEnable.~SettingT<INIPrefSettingCollection>();
}
}   // namespace ns_atexit_NVHBAO_bBlurSharpnessProfileEnable

// @f4 0x142bfed80
namespace ns_atexit_NVHBAO_bDepthThresholdEnable {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> NVHBAO_bDepthThresholdEnable;

void atexit_NVHBAO_bDepthThresholdEnable()
{
    NVHBAO_bDepthThresholdEnable.~SettingT<INIPrefSettingCollection>();
}
}   // namespace ns_atexit_NVHBAO_bDepthThresholdEnable

// @f4 0x142bfedd0
namespace ns_atexit_NVHBAO_bEnable {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> NVHBAO_bEnable;

void atexit_NVHBAO_bEnable()
{
    NVHBAO_bEnable.~SettingT<INIPrefSettingCollection>();
}
}   // namespace ns_atexit_NVHBAO_bEnable

// @f4 0x142bfee20
namespace ns_atexit_BSGraphics_bShaderCache {
// src: placeholder name atexit_BSGraphics_bShaderCache (dynamic atexit destructor of an INI setting; PC_PDB_2019 0x142bfee20)

extern SettingT<INISettingCollection> BSGraphics_bShaderCache;

void atexit_BSGraphics_bShaderCache()
{
    BSGraphics_bShaderCache.~SettingT();
}
}   // namespace ns_atexit_BSGraphics_bShaderCache

// @f4 0x142bfee70
namespace ns_atexit_NVHBAO_eBlurRadius {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> NVHBAO_eBlurRadius;

void atexit_NVHBAO_eBlurRadius()
{
    NVHBAO_eBlurRadius.~SettingT<INIPrefSettingCollection>();
}
}   // namespace ns_atexit_NVHBAO_eBlurRadius

// @f4 0x142bfeec0
namespace ns_atexit_NVHBAO_eDepthClampMode {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> NVHBAO_eDepthClampMode;

void atexit_NVHBAO_eDepthClampMode()
{
    NVHBAO_eDepthClampMode.~SettingT<INIPrefSettingCollection>();
}
}   // namespace ns_atexit_NVHBAO_eDepthClampMode

// @f4 0x142bfef10
namespace ns_atexit_NVHBAO_fBackgroundAOViewDepth {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> NVHBAO_fBackgroundAOViewDepth;

void atexit_NVHBAO_fBackgroundAOViewDepth()
{
    NVHBAO_fBackgroundAOViewDepth.~SettingT<INIPrefSettingCollection>();
}
}   // namespace ns_atexit_NVHBAO_fBackgroundAOViewDepth

// @f4 0x142bfef60
namespace ns_atexit_NVHBAO_fBias {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> NVHBAO_fBias;

void atexit_NVHBAO_fBias()
{
    NVHBAO_fBias.~SettingT<INIPrefSettingCollection>();
}
}   // namespace ns_atexit_NVHBAO_fBias

// @f4 0x142bfefb0
namespace ns_atexit_NVHBAO_fBlurSharpness {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> NVHBAO_fBlurSharpness;

void atexit_NVHBAO_fBlurSharpness()
{
    NVHBAO_fBlurSharpness.~SettingT<INIPrefSettingCollection>();
}
}   // namespace ns_atexit_NVHBAO_fBlurSharpness

// @f4 0x142bff000
namespace ns_atexit_NVHBAO_fBlurSharpnessProfileBackgroundViewDepth {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> NVHBAO_fBlurSharpnessProfileBackgroundViewDepth;

void atexit_NVHBAO_fBlurSharpnessProfileBackgroundViewDepth()
{
    NVHBAO_fBlurSharpnessProfileBackgroundViewDepth.~SettingT<INIPrefSettingCollection>();
}
}   // namespace ns_atexit_NVHBAO_fBlurSharpnessProfileBackgroundViewDepth

// @f4 0x142bff050
namespace ns_atexit_NVHBAO_fBlurSharpnessProfileForegroundSharpnessScale {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> NVHBAO_fBlurSharpnessProfileForegroundSharpnessScale;

void atexit_NVHBAO_fBlurSharpnessProfileForegroundSharpnessScale()
{
    NVHBAO_fBlurSharpnessProfileForegroundSharpnessScale.~SettingT<INIPrefSettingCollection>();
}
}   // namespace ns_atexit_NVHBAO_fBlurSharpnessProfileForegroundSharpnessScale

// @f4 0x142bff0a0
namespace ns_atexit_NVHBAO_fBlurSharpnessProfileForegroundViewDepth {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> NVHBAO_fBlurSharpnessProfileForegroundViewDepth;

void atexit_NVHBAO_fBlurSharpnessProfileForegroundViewDepth()
{
    NVHBAO_fBlurSharpnessProfileForegroundViewDepth.~SettingT<INIPrefSettingCollection>();
}
}   // namespace ns_atexit_NVHBAO_fBlurSharpnessProfileForegroundViewDepth

// @f4 0x142bff0f0
namespace ns_atexit_NVHBAO_fCoarseAO {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> NVHBAO_fCoarseAO;

void atexit_NVHBAO_fCoarseAO()
{
    NVHBAO_fCoarseAO.~SettingT<INIPrefSettingCollection>();
}
}   // namespace ns_atexit_NVHBAO_fCoarseAO

// @f4 0x142bff140
namespace ns_atexit_NVHBAO_fDepthThresholdMaxViewDepth {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> NVHBAO_fDepthThresholdMaxViewDepth;

void atexit_NVHBAO_fDepthThresholdMaxViewDepth()
{
    NVHBAO_fDepthThresholdMaxViewDepth.~SettingT<INIPrefSettingCollection>();
}
}   // namespace ns_atexit_NVHBAO_fDepthThresholdMaxViewDepth

// @f4 0x142bff190
namespace ns_atexit_NVHBAO_fDepthThresholdSharpness {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> NVHBAO_fDepthThresholdSharpness;

void atexit_NVHBAO_fDepthThresholdSharpness()
{
    NVHBAO_fDepthThresholdSharpness.~SettingT<INIPrefSettingCollection>();
}
}   // namespace ns_atexit_NVHBAO_fDepthThresholdSharpness

// @f4 0x142bff1e0
namespace ns_atexit_NVHBAO_fDetailAO {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> NVHBAO_fDetailAO;

void atexit_NVHBAO_fDetailAO()
{
    NVHBAO_fDetailAO.~SettingT<INIPrefSettingCollection>();
}
}   // namespace ns_atexit_NVHBAO_fDetailAO

// @f4 0x142bff230
namespace ns_atexit_NVHBAO_fPowerExponent {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> NVHBAO_fPowerExponent;

void atexit_NVHBAO_fPowerExponent()
{
    NVHBAO_fPowerExponent.~SettingT<INIPrefSettingCollection>();
}
}   // namespace ns_atexit_NVHBAO_fPowerExponent

// @f4 0x142bff280
namespace ns_atexit_NVHBAO_fRadius {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> NVHBAO_fRadius;

void atexit_NVHBAO_fRadius()
{
    NVHBAO_fRadius.~SettingT<INIPrefSettingCollection>();
}
}   // namespace ns_atexit_NVHBAO_fRadius

// @f4 0x142bff2d0
namespace ns_atexit_BSGraphics_gRenderer {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION BSGraphics_gRenderer_Data_RendererLock_CriticalSection_DebugInfo;

void atexit_BSGraphics_gRenderer()
{
    DeleteCriticalSection(&BSGraphics_gRenderer_Data_RendererLock_CriticalSection_DebugInfo);
}
}   // namespace ns_atexit_BSGraphics_gRenderer

// @f4 0x142bff2e0
namespace ns_atexit_BSGraphics_strShaderIDPath {
// src: placeholder name atexit_BSGraphics_strShaderIDPath (dynamic atexit destructor of an INI setting; PC_PDB_2019 0x142bff2e0)

extern SettingT<INISettingCollection> BSGraphics_strShaderIDPath;

void atexit_BSGraphics_strShaderIDPath()
{
    BSGraphics_strShaderIDPath.~SettingT();
}
}   // namespace ns_atexit_BSGraphics_strShaderIDPath
