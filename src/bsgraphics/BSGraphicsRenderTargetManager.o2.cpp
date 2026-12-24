// Functions of bsgraphics/BSGraphicsRenderTargetManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include "NiObject.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141d30db0
namespace ns_BSGraphics_RenderTargetManager_ctor {
struct Object;

struct Object
{
    uint8_t pad0[0xf88];
    int mf88; // +0xf88
    int mf8c; // +0xf8c
    int mf90; // +0xf90
    int mf94; // +0xf94
    int mf98; // +0xf98
    int mf9c; // +0xf9c
    int mfa0; // +0xfa0
    int mfa4; // +0xfa4
    unsigned char mfa8; // +0xfa8
    uint8_t padfa9[0x3];
    int mfac; // +0xfac
    uint8_t padfb0[0x4];
    int mfb4; // +0xfb4
    void* mfb8; // +0xfb8
};

void BSGraphics_RenderTargetManager_InitializeTargets(Object*);

Object* BSGraphics_RenderTargetManager_ctor(Object* apArg1)
{
    apArg1->mf88 = 0x3f800000;
    apArg1->mf8c = 0x3f800000;
    apArg1->mf90 = 0x3f555555;
    apArg1->mf94 = 0x3f800000;
    apArg1->mf98 = 0x3ceeeeef;
    apArg1->mf9c = 0x3d911111;
    apArg1->mfa0 = 0x3e4ccccd;
    apArg1->mfa4 = 0x1010001;
    apArg1->mfa8 = 0;
    apArg1->mfac = 0x1e;
    (&apArg1->mfb4)[0] = 0;
    apArg1->mfb8 = 0;
    BSGraphics_RenderTargetManager_InitializeTargets(apArg1);
    return apArg1;
}
}   // namespace ns_BSGraphics_RenderTargetManager_ctor

// @f4 0x141d30e50
namespace ns_BSGraphics_RenderTargetManager_SetFrameBufferProperties {
struct Block
{
    uint32_t v[8];
};

void BSGraphics_RenderTargetManager_SetFrameBufferProperties(Block* dst, const Block* src)
{
    dst->v[0] = src->v[0];
    dst->v[1] = src->v[1];
    dst->v[2] = src->v[2];
    dst->v[3] = src->v[3];
    dst->v[4] = src->v[4];
    dst->v[5] = src->v[5];
    dst->v[6] = src->v[6];
    dst->v[7] = src->v[7];
}
}   // namespace ns_BSGraphics_RenderTargetManager_SetFrameBufferProperties
