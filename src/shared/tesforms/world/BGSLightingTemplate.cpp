// Functions of shared/tesforms/world/BGSLightingTemplate in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "TESObjectREFR.h"
#include "BSScrapArray.h"
#include <new>

// @f4 0x140378bb0
namespace ns_BGSLightingTemplate_ctor {
extern "C" void TESForm_ctor(void* self);
extern "C" void INTERIOR_DATA_ctor(void* self);
extern "C" void BGSDirectionalAmbientLightingColors_ctor(void* self);
extern "C" void* BGSLightingTemplate_vftable;

struct BGSLightingTemplate {
    void* vtable;
    uint8_t unk08[0x12];
    uint8_t unk1a;
    uint8_t unk1b[0x95];
    uint64_t unk_b0;
    uint8_t unk_b8[0x8];
};

extern "C" BGSLightingTemplate* BGSLightingTemplate_ctor(BGSLightingTemplate* self)
{
    TESForm_ctor(self);
    self->vtable = &BGSLightingTemplate_vftable;
    INTERIOR_DATA_ctor(reinterpret_cast<uint8_t*>(self) + 0x20);
    BGSDirectionalAmbientLightingColors_ctor(reinterpret_cast<uint8_t*>(self) + 0xB8);
    self->unk1a = 0x70;
    self->unk_b0 = 0;
    return self;
}
}   // namespace ns_BGSLightingTemplate_ctor

// @f4 0x140378c20
namespace ns_BGSLightingTemplate_InitializeData {
void BGSLightingTemplate_InitializeData(void* self)
{
    *reinterpret_cast<uint64_t*>(static_cast<unsigned char*>(self) + 0xb0) = 0;
}
}   // namespace ns_BGSLightingTemplate_InitializeData

// @f4 0x140378c40
namespace ns_BGSLightingTemplate_GetDataAmbient {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[32];
    int value;
};

// Reads the value through argument 1.
int BGSLightingTemplate_GetDataAmbient(Owner* p) { return p->value; }
}   // namespace ns_BGSLightingTemplate_GetDataAmbient

// @f4 0x140378c50
namespace ns_BGSLightingTemplate_GetDataAmbientColor {
extern float real_3b808081;

struct ColorSource
{
    char pad00[0x20];
    uint32_t color;
};

struct ColorFloat
{
    float r;
    float g;
    float b;
};

void BGSLightingTemplate_GetDataAmbientColor(const ColorSource* source, ColorFloat* out)
{
    uint32_t color = source->color;
    float scale = real_3b808081;
    uint16_t word = (uint16_t)color;
    out->r = (float)(uint8_t)color * scale;
    out->g = (float)(uint8_t)(word >> 8) * scale;
    out->b = (float)(uint8_t)(color >> 16) * scale;
}
}   // namespace ns_BGSLightingTemplate_GetDataAmbientColor

// @f4 0x140378cb0
namespace ns_BGSLightingTemplate_SetDataAmbient {
// Stand-in for the owner class until include/ defines it.
struct Owner {
    uint8_t unknown0[32];
    int value;
};

// Stores the incoming value into the object's field.
void BGSLightingTemplate_SetDataAmbient(Owner* p, int value) { p->value = value; }
}   // namespace ns_BGSLightingTemplate_SetDataAmbient

// @f4 0x140378cc0
namespace ns_BGSLightingTemplate_GetDataDirectional {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[36];
    int value;
};

// Reads the value through argument 1.
int BGSLightingTemplate_GetDataDirectional(Owner* p) { return p->value; }
}   // namespace ns_BGSLightingTemplate_GetDataDirectional

// @f4 0x140378cd0
namespace ns_BGSLightingTemplate_GetDataDirectionalColor {
extern float real_3b808081;

struct ColorSource
{
    char pad00[0x24];
    uint32_t color;
};

struct ColorFloat
{
    float r;
    float g;
    float b;
};

void BGSLightingTemplate_GetDataDirectionalColor(ColorSource* source, ColorFloat* out)
{
    uint32_t color = source->color;
    float scale = real_3b808081;
    uint16_t low = (uint16_t)color;
    uint8_t g = (uint8_t)(low >> 8);
    uint8_t b = (uint8_t)(color >> 16);
    out->r = (float)(uint8_t)color * scale;
    out->g = (float)g * scale;
    out->b = (float)b * scale;
}
}   // namespace ns_BGSLightingTemplate_GetDataDirectionalColor

// @f4 0x140378d30
namespace ns_BGSLightingTemplate_SetDataDirectional {
// Stand-in for the owner class until include/ defines it.
struct Owner {
    uint8_t unknown0[36];
    int value;
};

// Stores the incoming value into the object's field.
void BGSLightingTemplate_SetDataDirectional(Owner* p, int value) { p->value = value; }
}   // namespace ns_BGSLightingTemplate_SetDataDirectional

// @f4 0x140378d40
namespace ns_BGSLightingTemplate_GetDataDirectionalXY {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[52];
    int value;
};

// Reads the value through argument 1.
int BGSLightingTemplate_GetDataDirectionalXY(Owner* p) { return p->value; }
}   // namespace ns_BGSLightingTemplate_GetDataDirectionalXY

// @f4 0x140378d50
namespace ns_BGSLightingTemplate_SetDataDirectionalXY {
// Reasoned: an angle in degrees, clamped to 360.
struct BGSLightingTemplate_SetDataDirectionalXY_Object
{
    void BGSLightingTemplate_SetDataDirectionalXY(uint32_t degrees);

    uint8_t  unk00[0x34];
    uint32_t angle; // 0x34
};

void BGSLightingTemplate_SetDataDirectionalXY_Object::BGSLightingTemplate_SetDataDirectionalXY(uint32_t degrees)
{
    angle = degrees > 360 ? 360 : degrees;
}
}   // namespace ns_BGSLightingTemplate_SetDataDirectionalXY

// @f4 0x140378d70
namespace ns_BGSLightingTemplate_GetDataDirectionalZ {
uint32_t BGSLightingTemplate_GetDataDirectionalZ(const unsigned char* object)
{
    return *reinterpret_cast<const uint32_t*>(object + 0x38);
}
}   // namespace ns_BGSLightingTemplate_GetDataDirectionalZ

// @f4 0x140378d80
namespace ns_BGSLightingTemplate_SetDataDirectionalZ {
// Reasoned: an angle in degrees, clamped to 360.
struct BGSLightingTemplate_SetDataDirectionalZ_Object
{
    void BGSLightingTemplate_SetDataDirectionalZ(uint32_t degrees);

    uint8_t  unk00[0x38];
    uint32_t angle; // 0x38
};

void BGSLightingTemplate_SetDataDirectionalZ_Object::BGSLightingTemplate_SetDataDirectionalZ(uint32_t degrees)
{
    angle = degrees > 360 ? 360 : degrees;
}
}   // namespace ns_BGSLightingTemplate_SetDataDirectionalZ

// @f4 0x140378da0
namespace ns_BGSLightingTemplate_GetDataDirectionalFade {
// Stand-in for the object this getter reads.
struct RatioOwnerA0
{
    uint64_t unk00; // 00
    uint64_t unk08; // 08
    uint64_t unk10; // 10
    uint64_t unk18; // 18
    uint64_t unk20; // 20
    uint64_t unk28; // 28
    uint64_t unk30; // 30
    float unk38;    // 38
    float ratio;    // 3C
};

float BGSLightingTemplate_GetDataDirectionalFade(RatioOwnerA0* owner)
{
    return owner->ratio;
}
}   // namespace ns_BGSLightingTemplate_GetDataDirectionalFade

// @f4 0x140378db0
namespace ns_BGSLightingTemplate_SetDataDirectionalFade {
// Stand-in for the object this setter writes.
struct RatioOwnerB0
{
    uint64_t unk00; // 00
    uint64_t unk08; // 08
    uint64_t unk10; // 10
    uint64_t unk18; // 18
    uint64_t unk20; // 20
    uint64_t unk28; // 28
    uint64_t unk30; // 30
    float unk38;    // 38
    float ratio;    // 3C
};

void BGSLightingTemplate_SetDataDirectionalFade(RatioOwnerB0* owner, float ratio)
{
    owner->ratio = ratio;
}
}   // namespace ns_BGSLightingTemplate_SetDataDirectionalFade

// @f4 0x140378dc0
namespace ns_BGSLightingTemplate_GetDataFogNear {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[40];
    int value;
};

// Reads the value through argument 1.
int BGSLightingTemplate_GetDataFogNear(Owner* p) { return p->value; }
}   // namespace ns_BGSLightingTemplate_GetDataFogNear

// @f4 0x140378dd0
namespace ns_BGSLightingTemplate_GetDataFogFar {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[104];
    int value;
};

// Reads the value through argument 1.
int BGSLightingTemplate_GetDataFogFar(Owner* p) { return p->value; }
}   // namespace ns_BGSLightingTemplate_GetDataFogFar

// @f4 0x140378de0
namespace ns_BGSLightingTemplate_GetDataFogHighNear {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    unsigned char pad80;
    unsigned char pad81;
    unsigned char pad82;
    unsigned char pad83;
    unsigned int unk84;
};

unsigned int BGSLightingTemplate_GetDataFogHighNear(C* self)
{
    return self->unk84;
}
}   // namespace ns_BGSLightingTemplate_GetDataFogHighNear

// @f4 0x140378df0
namespace ns_BGSLightingTemplate_GetDataFogHighFar {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    unsigned int unk88;
};

unsigned int BGSLightingTemplate_GetDataFogHighFar(C* self)
{
    return self->unk88;
}
}   // namespace ns_BGSLightingTemplate_GetDataFogHighFar

// @f4 0x140378e00
namespace ns_BGSLightingTemplate_GetDataFogColorNear {
extern const float real_3b808081;

struct NiColor
{
    float r, g, b;
};

// src: PDB 1.10.155 (BGSLightingTemplate::Data) - packed RGB fog color at +0x28
struct BGSLightingTemplate
{
    char pad[0x28];
    unsigned int iFogColorNear;
};

// src: PDB 1.10.155 BGSLightingTemplate::GetDataFogColorNear
void BGSLightingTemplate_GetDataFogColorNear(BGSLightingTemplate* this_ptr, NiColor* acolColor)
{
    unsigned int iFogColorNear = this_ptr->iFogColorNear;
    float scale = real_3b808081;
    acolColor->r = (float)(unsigned char)(iFogColorNear) * scale;
    acolColor->g = (float)(unsigned char)((unsigned short)iFogColorNear >> 8) * scale;
    acolColor->b = (float)(unsigned char)(iFogColorNear >> 16) * scale;
}
}   // namespace ns_BGSLightingTemplate_GetDataFogColorNear

// @f4 0x140378e60
namespace ns_BGSLightingTemplate_GetDataFogColorFar {
// Reciprocal of 255, used to normalise 8-bit colour channels.
extern float real_3b808081;

// An object holding a packed 24-bit colour at offset 0x68.
struct PackedColourSource {
    char reserved[0x68];
    uint32_t colour;
};

// Expands the three packed colour channels into normalised floating-point
// components, writing the result to out.
void BGSLightingTemplate_GetDataFogColorFar(const PackedColourSource* source, float* out)
{
    uint32_t packed = source->colour;
    float scale = real_3b808081;

    uint8_t red = uint8_t(packed);
    uint8_t green = uint8_t(uint16_t(packed) >> 8);
    uint8_t blue = uint8_t(packed >> 16);

    out[0] = float(int(red)) * scale;
    out[1] = float(int(green)) * scale;
    out[2] = float(int(blue)) * scale;
}
}   // namespace ns_BGSLightingTemplate_GetDataFogColorFar

// @f4 0x140378ec0
namespace ns_BGSLightingTemplate_GetDataFogColorHighNear {
extern float real_3b808081;

struct ColorSource
{
    char pad00[0x84];
    uint32_t color;
};

struct ColorFloat
{
    float r;
    float g;
    float b;
};

void BGSLightingTemplate_GetDataFogColorHighNear(ColorSource* source, ColorFloat* out)
{
    uint32_t color = source->color;
    float scale = real_3b808081;
    int r = (uint8_t)color;
    int g = (uint8_t)((uint16_t)color >> 8);
    int b = (uint8_t)(color >> 16);
    out->r = (float)r * scale;
    out->g = (float)g * scale;
    out->b = (float)b * scale;
}
}   // namespace ns_BGSLightingTemplate_GetDataFogColorHighNear

// @f4 0x140378f20
namespace ns_BGSLightingTemplate_GetDataFogColorHighFar {
void BGSLightingTemplate_GetDataFogColorHighFar(const void* self, float* out) {
    const uint32_t packed = static_cast<const uint32_t*>(self)[34];
    const float scale = 1.0f / 255.0f;

    out[0] = static_cast<float>(static_cast<int>(static_cast<uint8_t>(packed))) * scale;
    out[1] = static_cast<float>(static_cast<int>(static_cast<uint8_t>(static_cast<uint16_t>(packed) >> 8))) * scale;
    out[2] = static_cast<float>(static_cast<int>(static_cast<uint8_t>(packed >> 16))) * scale;
}
}   // namespace ns_BGSLightingTemplate_GetDataFogColorHighFar

// @f4 0x140378f80
namespace ns_BGSLightingTemplate_SetDataFogNear {
// Stand-in for the owner class until include/ defines it.
struct Owner {
    uint8_t unknown0[40];
    int value;
};

// Stores the incoming value into the object's field.
void BGSLightingTemplate_SetDataFogNear(Owner* p, int value) { p->value = value; }
}   // namespace ns_BGSLightingTemplate_SetDataFogNear

// @f4 0x140378f90
namespace ns_BGSLightingTemplate_SetDataFogFar {
// Stand-in for the owner class until include/ defines it.
struct Owner {
    uint8_t unknown0[104];
    int value;
};

// Stores the incoming value into the object's field.
void BGSLightingTemplate_SetDataFogFar(Owner* p, int value) { p->value = value; }
}   // namespace ns_BGSLightingTemplate_SetDataFogFar

// @f4 0x140378fa0
namespace ns_BGSLightingTemplate_SetDataFogHighNear {
struct Obj {
    char m_pad[0x84];
    int m_value;
};

void BGSLightingTemplate_SetDataFogHighNear(Obj* self, int v) { self->m_value = v; }
}   // namespace ns_BGSLightingTemplate_SetDataFogHighNear

// @f4 0x140378fb0
namespace ns_BGSLightingTemplate_SetDataFogHighFar {
struct Obj {
    char m_pad[0x88];
    int m_value;
};

void BGSLightingTemplate_SetDataFogHighFar(Obj* self, int v) { self->m_value = v; }
}   // namespace ns_BGSLightingTemplate_SetDataFogHighFar

// @f4 0x140378fc0
namespace ns_BGSLightingTemplate_GetDataFogNearColorScale {
float BGSLightingTemplate_GetDataFogNearColorScale(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  return *reinterpret_cast<const float *>(bytes + 0x90);
}
}   // namespace ns_BGSLightingTemplate_GetDataFogNearColorScale

// @f4 0x140378fd0
namespace ns_BGSLightingTemplate_GetDataFogFarColorScale {
float BGSLightingTemplate_GetDataFogFarColorScale(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0x94);
}
}   // namespace ns_BGSLightingTemplate_GetDataFogFarColorScale

// @f4 0x140378fe0
namespace ns_BGSLightingTemplate_GetDataFogHighNearColorScale {
float BGSLightingTemplate_GetDataFogHighNearColorScale(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0x98);
}
}   // namespace ns_BGSLightingTemplate_GetDataFogHighNearColorScale

// @f4 0x140378ff0
namespace ns_BGSLightingTemplate_GetDataFogHighFarColorScale {
float BGSLightingTemplate_GetDataFogHighFarColorScale(const void* record)
{
    const char* data = static_cast<const char*>(record);
    return *reinterpret_cast<const float*>(data + 0x9c);
}
}   // namespace ns_BGSLightingTemplate_GetDataFogHighFarColorScale

// @f4 0x140379000
namespace ns_BGSLightingTemplate_SetDataFogNearColorScale {
void BGSLightingTemplate_SetDataFogNearColorScale(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x90) = value;
}
}   // namespace ns_BGSLightingTemplate_SetDataFogNearColorScale

// @f4 0x140379010
namespace ns_BGSLightingTemplate_SetDataFogFarColorScale {
void BGSLightingTemplate_SetDataFogFarColorScale(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x94) = value;
}
}   // namespace ns_BGSLightingTemplate_SetDataFogFarColorScale

// @f4 0x140379020
namespace ns_BGSLightingTemplate_SetDataFogHighNearColorScale {
void BGSLightingTemplate_SetDataFogHighNearColorScale(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x98) = value;
}
}   // namespace ns_BGSLightingTemplate_SetDataFogHighNearColorScale

// @f4 0x140379030
namespace ns_BGSLightingTemplate_SetDataFogHighFarColorScale {
void BGSLightingTemplate_SetDataFogHighFarColorScale(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x9c) = value;
}
}   // namespace ns_BGSLightingTemplate_SetDataFogHighFarColorScale

// @f4 0x140379040
namespace ns_BGSLightingTemplate_GetDataFogNearPlane {
// Owner of a float at 0x2c; the class is not identified yet.
class Unknown {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    int unk28;
    float unk2c;

    float BGSLightingTemplate_GetDataFogNearPlane() const;
};

// Returns the float stored at 0x2c.
float Unknown::BGSLightingTemplate_GetDataFogNearPlane() const
{
    return unk2c;
}
}   // namespace ns_BGSLightingTemplate_GetDataFogNearPlane

// @f4 0x140379050
namespace ns_BGSLightingTemplate_SetDataFogNearPlane {
// Stand-in for the object whose length field this setter writes.
struct LengthOwner50
{
    uint64_t unk00; // 00
    uint64_t unk08; // 08
    uint64_t unk10; // 10
    uint64_t unk18; // 18
    uint64_t unk20; // 20
    uint32_t unk28; // 28
    float length;   // 2C
};

void BGSLightingTemplate_SetDataFogNearPlane(LengthOwner50* owner, float length)
{
    owner->length = length;
}
}   // namespace ns_BGSLightingTemplate_SetDataFogNearPlane

// @f4 0x140379060
namespace ns_BGSLightingTemplate_GetDataFogFarPlane {
// Owner of a float at 0x30; the class is not identified yet.
class Unknown {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    float unk30;

    float BGSLightingTemplate_GetDataFogFarPlane() const;
};

// Returns the float stored at 0x30.
float Unknown::BGSLightingTemplate_GetDataFogFarPlane() const
{
    return unk30;
}
}   // namespace ns_BGSLightingTemplate_GetDataFogFarPlane

// @f4 0x140379070
namespace ns_BGSLightingTemplate_SetDataFogFarPlane {
struct Self {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028;
    float value;
};

// src: reasoned - field accessor at offset 0x30
void BGSLightingTemplate_SetDataFogFarPlane(Self* self, float value)
{
    self->value = value;
}
}   // namespace ns_BGSLightingTemplate_SetDataFogFarPlane

// @f4 0x140379080
namespace ns_BGSLightingTemplate_GetDataFogHeightMid {
// Owner of a float at 0x7c; the class is not identified yet.
class Unknown {
public:
    void* unk00;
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
    int unk78;
    float unk7c;

    float BGSLightingTemplate_GetDataFogHeightMid() const;
};

// Returns the float stored at 0x7c.
float Unknown::BGSLightingTemplate_GetDataFogHeightMid() const
{
    return unk7c;
}
}   // namespace ns_BGSLightingTemplate_GetDataFogHeightMid

// @f4 0x140379090
namespace ns_BGSLightingTemplate_SetDataFogHeightMid {
struct Self {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068; void* f070; int f078;
    float value;
};

// src: reasoned - field accessor at offset 0x7c
void BGSLightingTemplate_SetDataFogHeightMid(Self* self, float value)
{
    self->value = value;
}
}   // namespace ns_BGSLightingTemplate_SetDataFogHeightMid

// @f4 0x1403790a0
namespace ns_BGSLightingTemplate_GetDataFogHeightRange {
float BGSLightingTemplate_GetDataFogHeightRange(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0x80);
}
}   // namespace ns_BGSLightingTemplate_GetDataFogHeightRange

// @f4 0x1403790b0
namespace ns_BGSLightingTemplate_SetDataFogHeightRange {
void BGSLightingTemplate_SetDataFogHeightRange(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x80) = value;
}
}   // namespace ns_BGSLightingTemplate_SetDataFogHeightRange

// @f4 0x1403790c0
namespace ns_BGSLightingTemplate_GetDataFogFarHeightMid {
float BGSLightingTemplate_GetDataFogFarHeightMid(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0xa0);
}
}   // namespace ns_BGSLightingTemplate_GetDataFogFarHeightMid

// @f4 0x1403790d0
namespace ns_BGSLightingTemplate_SetDataFogFarHeightMid {
void BGSLightingTemplate_SetDataFogFarHeightMid(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0xa0) = value;
}
}   // namespace ns_BGSLightingTemplate_SetDataFogFarHeightMid

// @f4 0x1403790e0
namespace ns_BGSLightingTemplate_GetDataFogFarHeightRange {
float BGSLightingTemplate_GetDataFogFarHeightRange(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0xa4);
}
}   // namespace ns_BGSLightingTemplate_GetDataFogFarHeightRange

// @f4 0x1403790f0
namespace ns_BGSLightingTemplate_SetDataFogFarHeightRange {
void BGSLightingTemplate_SetDataFogFarHeightRange(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0xa4) = value;
}
}   // namespace ns_BGSLightingTemplate_SetDataFogFarHeightRange

// @f4 0x140379100
namespace ns_BGSLightingTemplate_GetDataFogPower {
// Owner of a float at 0x44; the class is not identified yet.
class Unknown {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    int unk40;
    float unk44;

    float BGSLightingTemplate_GetDataFogPower() const;
};

// Returns the float stored at 0x44.
float Unknown::BGSLightingTemplate_GetDataFogPower() const
{
    return unk44;
}
}   // namespace ns_BGSLightingTemplate_GetDataFogPower

// @f4 0x140379110
namespace ns_BGSLightingTemplate_SetDataFogPower {
struct Self {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; int f040;
    float value;
};

// src: reasoned - field accessor at offset 0x44
void BGSLightingTemplate_SetDataFogPower(Self* self, float value)
{
    self->value = value;
}
}   // namespace ns_BGSLightingTemplate_SetDataFogPower

// @f4 0x140379120
namespace ns_BGSLightingTemplate_GetDataFogClamp {
struct Self {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; int f068;
    float value;
};

// src: reasoned - field accessor at offset 0x6c
float BGSLightingTemplate_GetDataFogClamp(Self* self)
{
    return self->value;
}
}   // namespace ns_BGSLightingTemplate_GetDataFogClamp

// @f4 0x140379130
namespace ns_BGSLightingTemplate_SetDataFogClamp {
struct Self {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; int f068;
    float value;
};

// src: reasoned - field accessor at offset 0x6c
void BGSLightingTemplate_SetDataFogClamp(Self* self, float value)
{
    self->value = value;
}
}   // namespace ns_BGSLightingTemplate_SetDataFogClamp

// @f4 0x140379140
namespace ns_BGSLightingTemplate_GetDataFogHighDensityScale {
float BGSLightingTemplate_GetDataFogHighDensityScale(const void* lightingTemplate)
{
    const char* data = static_cast<const char*>(lightingTemplate);
    const float* fogHighDensityScale = reinterpret_cast<const float*>(data + 0x8C);
    return *fogHighDensityScale;
}
}   // namespace ns_BGSLightingTemplate_GetDataFogHighDensityScale

// @f4 0x140379150
namespace ns_BGSLightingTemplate_SetDataFogHighDensityScale {
void BGSLightingTemplate_SetDataFogHighDensityScale(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x8c) = value;
}
}   // namespace ns_BGSLightingTemplate_SetDataFogHighDensityScale

// @f4 0x140379160
namespace ns_BGSLightingTemplate_GetDataClipDist {
struct Self {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038;
    float value;
};

// src: reasoned - field accessor at offset 0x40
float BGSLightingTemplate_GetDataClipDist(Self* self)
{
    return self->value;
}
}   // namespace ns_BGSLightingTemplate_GetDataClipDist

// @f4 0x140379170
namespace ns_BGSLightingTemplate_SetDataClipDist {
struct Self {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038;
    float value;
};

// src: reasoned - field accessor at offset 0x40
void BGSLightingTemplate_SetDataClipDist(Self* self, float value)
{
    self->value = value;
}
}   // namespace ns_BGSLightingTemplate_SetDataClipDist

// @f4 0x140379180
namespace ns_BGSLightingTemplate_GetDataLightFadeStart {
struct Self {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068;
    float value;
};

// src: reasoned - field accessor at offset 0x70
float BGSLightingTemplate_GetDataLightFadeStart(Self* self)
{
    return self->value;
}
}   // namespace ns_BGSLightingTemplate_GetDataLightFadeStart

// @f4 0x140379190
namespace ns_BGSLightingTemplate_SetDataLightFadeStart {
struct Self {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068;
    float value;
};

// src: reasoned - field accessor at offset 0x70
void BGSLightingTemplate_SetDataLightFadeStart(Self* self, float value)
{
    self->value = value;
}
}   // namespace ns_BGSLightingTemplate_SetDataLightFadeStart

// @f4 0x1403791a0
namespace ns_BGSLightingTemplate_GetDataLightFadeEnd {
struct Self {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068; int f070;
    float value;
};

// src: reasoned - field accessor at offset 0x74
float BGSLightingTemplate_GetDataLightFadeEnd(Self* self)
{
    return self->value;
}
}   // namespace ns_BGSLightingTemplate_GetDataLightFadeEnd

// @f4 0x1403791b0
namespace ns_BGSLightingTemplate_SetDataLightFadeEnd {
struct Self {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068; int f070;
    float value;
};

// src: reasoned - field accessor at offset 0x74
void BGSLightingTemplate_SetDataLightFadeEnd(Self* self, float value)
{
    self->value = value;
}
}   // namespace ns_BGSLightingTemplate_SetDataLightFadeEnd

// @f4 0x1403791c0
namespace ns_BGSLightingTemplate_GetDataDirectionalAmbientColor {
struct Object
{
    uint32_t BGSLightingTemplate_GetDataDirectionalAmbientColor(int32_t index) const;

    uint8_t unk00[0xB8];
    uint32_t values[1]; // 0xB8
};

// Returns the value at the index.
uint32_t Object::BGSLightingTemplate_GetDataDirectionalAmbientColor(int32_t index) const
{
    return values[index];
}
}   // namespace ns_BGSLightingTemplate_GetDataDirectionalAmbientColor

// @f4 0x1403791e0
namespace ns_BGSLightingTemplate_GetDataAmbientFresnel {
float BGSLightingTemplate_GetDataAmbientFresnel(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0xd4);
}
}   // namespace ns_BGSLightingTemplate_GetDataAmbientFresnel

// @f4 0x1403794c0
namespace ns_BGSLightingTemplate_InitItemImpl {
class TESFile;
class BGSGodRays;

class TESForm
{
public:
    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formId, TESFile* file);

    virtual ~TESForm();
    char pad08[0x10 - 0x8];
    uint32_t flags;             // 0x10
    char pad14[0xB0 - 0x14];
    union
    {
        uint32_t godRaysId;     // 0xB0
        BGSGodRays* godRays;
    };
    bool IsDeleted() const { return (flags >> 3) & 1; }
};

class BGSGodRays : public TESForm
{
};

TESForm* TESForm_GetFormByNumericID(uint32_t formId);
void TESForm_SetInitialized(void* self, bool flag);

class BGSLightingTemplate : public TESForm
{
public:
    void InitItemImpl();

};

void BGSLightingTemplate::InitItemImpl()
{
    if (!IsDeleted())
    {
        uint32_t id = godRaysId;
        if (id)
        {
            AddCompileIndex(id, GetFile(-1));
            godRays = dynamic_cast<BGSGodRays*>(TESForm_GetFormByNumericID(id));
        }
        TESForm_SetInitialized(this, true);
    }
}
}   // namespace ns_BGSLightingTemplate_InitItemImpl

// @f4 0x1403795a0
namespace ns_ConcreteFormFactory_BGSLightingTemplate_112_ctor {
class TESForm;
class BGSLightingTemplate;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSLightingTemplate, 112>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(112, this);
}
}   // namespace ns_ConcreteFormFactory_BGSLightingTemplate_112_ctor

// @f4 0x140379610
namespace ns_INTERIOR_DATA_ctor {
struct Member28
{
	char data[0x20];
};

#pragma pack(push, 1)
struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
	unsigned __int64 u1c;
	unsigned int u24;
	Member28 k28;
	unsigned int u48;
	unsigned __int64 u4c;
	unsigned int u54;
	unsigned __int64 u58;
	unsigned __int64 u60;
	unsigned int u68;
	unsigned int u6c;
	unsigned int u70;
	unsigned int u74;
	unsigned int u78;
	unsigned __int64 u7c;
	unsigned __int64 u84;
};
#pragma pack(pop)
void BGSDirectionalAmbientLightingColors_ctor(void* apThis);

Object* INTERIOR_DATA_ctor(Object* apThis)
{
	BGSDirectionalAmbientLightingColors_ctor(&apThis->k28);
	apThis->u1c = 0x3f800000;
	apThis->u18 = 0;
	apThis->u48 = 0;
	apThis->u54 = 0;
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u84 = 0;
	apThis->u68 = 0;
	apThis->u24 = 0x3f800000;
	apThis->u4c = 0x3f800000;
	apThis->u58 = 0x79f;
	apThis->u60 = 0x461c4000;
	apThis->u7c = 0x3f800000;
	apThis->u6c = 0x3f800000;
	apThis->u70 = 0x3f800000;
	apThis->u74 = 0x3f800000;
	apThis->u78 = 0x3f800000;
	return apThis;
}
}   // namespace ns_INTERIOR_DATA_ctor

// @f4 0x1403796a0
namespace ns_ConcreteFormFactory_BGSLightingTemplate_112_dtor {
class TESForm;
class BGSLightingTemplate;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSLightingTemplate, 112>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(112);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSLightingTemplate_112_dtor

// @f4 0x140379700
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_BGSLightingTemplate_112_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSLightingTemplate;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<BGSLightingTemplate, 112>* ConcreteFormFactory_BGSLightingTemplate_112_scalar_deleting_dtor(ConcreteFormFactory<BGSLightingTemplate, 112>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSLightingTemplate, 112>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_BGSLightingTemplate_112_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140379770
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_scalar_deleting_dtor_BGSLightingTemplate {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSLightingTemplate;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<BGSLightingTemplate, 112>* ConcreteObjectFormFactory_scalar_deleting_dtor_BGSLightingTemplate(ConcreteFormFactory<BGSLightingTemplate, 112>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSLightingTemplate, 112>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_scalar_deleting_dtor_BGSLightingTemplate
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1403797e0
namespace ns_BGSLightingTemplate_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void TESForm_dtor(void* object);

// src: RTTI (BGSLightingTemplate, vtable slot 0 is its scalar deleting destructor)
class BGSLightingTemplate
{
public:
	virtual ~BGSLightingTemplate() { TESForm_dtor(this); }

	void* BGSLightingTemplate_scalar_deleting_dtor(unsigned int flags);
};

void* BGSLightingTemplate::BGSLightingTemplate_scalar_deleting_dtor(unsigned int flags)
{
	this->BGSLightingTemplate::~BGSLightingTemplate();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BGSLightingTemplate_scalar_deleting_dtor

// @f4 0x140379840
namespace ns_ConcreteFormFactory_BGSLightingTemplate_112_Create {
struct Result1;

struct Member20_Result1
{
	char data[0x90];
};

struct Memberb8_Result1
{
	char data[0x8];
};

struct Result1
{
	void** pVtable;
	char pad08[0x12];
	unsigned char u1a;
	char pad1b[0x5];
	Member20_Result1 k20;
	unsigned __int64 ub0;
	Memberb8_Result1 kb8;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* BGSLightingTemplate_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void TESForm_ctor(Result1*);
void INTERIOR_DATA_ctor(void*);
void BGSDirectionalAmbientLightingColors_ctor(void*);

Result1* ConcreteFormFactory_BGSLightingTemplate_112_Create()
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0xd8, 0, false));
	if (r1)
	{
	TESForm_ctor(r1);
	r1->pVtable = BGSLightingTemplate_vftable;
	INTERIOR_DATA_ctor(&r1->k20);
	BGSDirectionalAmbientLightingColors_ctor(&r1->kb8);
	r1->u1a = 0x70;
	r1->ub0 = 0;
	return r1;
	}
	return r1;
}
}   // namespace ns_ConcreteFormFactory_BGSLightingTemplate_112_Create

// @f4 0x1403798d0
namespace ns_ConcreteFormFactory_BGSLightingTemplate_112_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSLightingTemplate factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSLightingTemplateFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x70);
}
}   // namespace ns_ConcreteFormFactory_BGSLightingTemplate_112_GetFormID

// @f4 0x1403798e0
namespace ns_ConcreteFormFactory_BGSLightingTemplate_112_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_BGSLightingTemplate_112_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_BGSLightingTemplate_112_GetFormName

// @f4 0x1403798f0
namespace ns_ConcreteObjectFormFactory_BGSLightingTemplate_112_87_7_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSLightingTemplate factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSLightingTemplateFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x7);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSLightingTemplate_112_87_7_GetObjectCategory

// @f4 0x140379900
namespace ns_ConcreteObjectFormFactory_BGSLightingTemplate_112_87_7_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_BGSLightingTemplate_112_87_7_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSLightingTemplate_112_87_7_GetObjectName

// @f4 0x140379910
namespace ns_ConcreteObjectFormFactory_BGSLightingTemplate_112_87_7_GetObjectType {
class LightingTemplateFormFactory
{
public:
    unsigned int ConcreteObjectFormFactory_BGSLightingTemplate_112_87_7_GetObjectType() const;
};

// The factory's registered object type for BGSLightingTemplate.
unsigned int LightingTemplateFormFactory::ConcreteObjectFormFactory_BGSLightingTemplate_112_87_7_GetObjectType() const
{
    return 87;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSLightingTemplate_112_87_7_GetObjectType

// @f4 0x140379920
namespace ns_BGSDirectionalAmbientLightingColors_QColor {
// Indexed read of a 32-bit element from a contiguous array; the index is signed.
int BGSDirectionalAmbientLightingColors_QColor(const int* elements, int index)
{
    return elements[index];
}
}   // namespace ns_BGSDirectionalAmbientLightingColors_QColor

// @f4 0x140379930
namespace ns_BGSDirectionalAmbientLightingColors_QFresnel {
struct Self {
    void* f000; void* f008; void* f010; int f018;
    float value;
};

// src: reasoned - field accessor at offset 0x1c
float BGSDirectionalAmbientLightingColors_QFresnel(Self* self)
{
    return self->value;
}
}   // namespace ns_BGSDirectionalAmbientLightingColors_QFresnel

// @f4 0x1429caca0
namespace ns_init_sLightingTemplateFactory {
extern void* sLightingTemplateFactory;
extern void* ConcreteObjectFormFactory_BGSLightingTemplate_112_87_7_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sLightingTemplateFactory();
int atexit_atonexit(void (*apFunc)());

void init_sLightingTemplateFactory()
{
	IFormFactory_RegisterFormFactory(0x70, &sLightingTemplateFactory);
	sLightingTemplateFactory = ConcreteObjectFormFactory_BGSLightingTemplate_112_87_7_vftable;
	atexit_atonexit(atexit_sLightingTemplateFactory);
}
}   // namespace ns_init_sLightingTemplateFactory
