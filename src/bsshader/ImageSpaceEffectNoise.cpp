// Functions of bsshader/ImageSpaceEffectNoise in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>

// @f4 0x1428d6320
namespace ns_ImageSpaceEffectNoise_Bias {
extern float real_bfb8aa3b;

// base raised to log(x) times the constant at 0x14309e188.
float ImageSpaceEffectNoise_Bias(void* unused, float base, float x)
{
    return powf(base, logf(x) * real_bfb8aa3b);
}
}   // namespace ns_ImageSpaceEffectNoise_Bias

// @f4 0x1428d6430
namespace ns_ImageSpaceEffectNoise_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void ImageSpaceEffectNoise_dtor(void*, int);

void* ImageSpaceEffectNoise_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ImageSpaceEffectNoise_dtor(apArg1, apArg2);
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
}   // namespace ns_ImageSpaceEffectNoise_scalar_deleting_dtor

// @f4 0x1428d6490
namespace ns_ImageSpaceEffectNoise_IsActive {
class ImageSpaceEffectNoise;

bool ImageSpaceEffectNoise_IsActive(const ImageSpaceEffectNoise*)
{
    return true;
}
}   // namespace ns_ImageSpaceEffectNoise_IsActive

// @f4 0x1428d64a0
namespace ns_ImageSpaceEffectNoise_IsLoaded {
// ImageSpaceEffectNoise_IsLoaded: returns the byte at +0x370.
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
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint8_t  value;  // 370

    uint8_t ImageSpaceEffectNoise_IsLoaded();
};

uint8_t Object::ImageSpaceEffectNoise_IsLoaded()
{
    return value;
}
}   // namespace ns_ImageSpaceEffectNoise_IsLoaded

// @f4 0x1428d64b0
namespace ns_ImageSpaceEffectNoise_Shutdown {
class ImageSpaceEffectNoise {
public:
    virtual void Shutdown();
};

// src: RTTI identifies the owner. The modding community documents this ImageSpaceEffect slot.
void ImageSpaceEffectNoise::Shutdown()
{
}
}   // namespace ns_ImageSpaceEffectNoise_Shutdown

// @f4 0x1428d64c0
namespace ns_fade {
float fade(float afArg0)
{

	return ((((afArg0 * 6.0f) - 15.0f) * afArg0) + 10.0f) * ((afArg0 * afArg0) * afArg0);
}
}   // namespace ns_fade

// @f4 0x1428d6500
namespace ns_grad_int_float_float {
// Combines two values according to the low three bits of a mode word.
float grad_int_float_float(int mode, float a, float b)
{
    switch (mode & 7) {
    case 0:
        return a + b;
    case 1:
        return a - b;
    case 2:
        return b - a;
    case 3:
        return -a - b;
    case 4:
        return a;
    case 5:
        return -a;
    case 6:
        return b;
    default:
        return -b;
    }
}
}   // namespace ns_grad_int_float_float

// @f4 0x1428d6570
namespace ns_grad_int_float_float_float {
// Gradient function of improved Perlin noise: picks two of x, y, z from the low four bits of the hash
// and adds them with signs taken from bits 0 and 1. // src: reasoned (Ken Perlin's reference grad())
float grad_int_float_float_float(int aiHash, float afX, float afY, float afZ)
{
    int h = aiHash & 15;
    float u = h < 8 ? afX : afY;
    float v = h < 4 ? afY : (h == 12 || h == 14) ? afX : afZ;
    return ((h & 1) == 0 ? u : -u) + ((h & 2) == 0 ? v : -v);
}
}   // namespace ns_grad_int_float_float_float

// @f4 0x1428d65c0
namespace ns_lerp {
// Linear interpolation from a to b by t.
float lerp(float t, float a, float b)
{
    return (b - a) * t + a;
}
}   // namespace ns_lerp
