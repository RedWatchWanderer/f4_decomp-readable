// Functions of bsmenu/components/BSGFxDisplayObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x14210ddb0
namespace ns_BSGFxDisplayObjectScopedUpdate_SetX {
extern float real_38d1b717[4];

struct BSGFxDisplayObjectScopedUpdate
{
    uint8_t unknown000[0x10];
    double BeginningDisplayInfo_X;
    uint8_t unknown018[0xd8];
    double DisplayInfoUpdate_X;
    uint8_t unknown0f8[0xcc];
    uint16_t DisplayInfoUpdate_VarsSet;
};

void BSGFxDisplayObjectScopedUpdate_SetX(BSGFxDisplayObjectScopedUpdate* object, float input)
{
    float stored = (float)object->BeginningDisplayInfo_X;
    float difference = input - stored;
    float magnitude = fabsf(difference);
    if (magnitude > real_38d1b717[0]) {
        object->DisplayInfoUpdate_VarsSet |= 1;
        object->DisplayInfoUpdate_X = (double)input;
    }
}
}   // namespace ns_BSGFxDisplayObjectScopedUpdate_SetX

// @f4 0x14210ddf0
namespace ns_BSGFxDisplayObjectScopedUpdate_SetY {
struct BSGFxDisplayObjectScopedUpdate
{
    uint8_t unknown000[0x18];
    double BeginningDisplayInfo_Y;
    uint8_t unknown020[0xd8];
    double DisplayInfoUpdate_Y;
    uint8_t unknown100[0xc4];
    uint16_t DisplayInfoUpdate_VarsSet;
};

extern float real_38d1b717[4];

void BSGFxDisplayObjectScopedUpdate_SetY(BSGFxDisplayObjectScopedUpdate* object, float value)
{
    float difference = value - (float)object->BeginningDisplayInfo_Y;
    if (fabsf(difference) > real_38d1b717[0])
    {
        object->DisplayInfoUpdate_VarsSet |= 2;
        object->DisplayInfoUpdate_Y = value;
    }
}
}   // namespace ns_BSGFxDisplayObjectScopedUpdate_SetY

// @f4 0x14210de70
namespace ns_BSGFxDisplayObjectScopedUpdate_SetXScale {
extern float real_38d1b717;

struct BSGFxDisplayObjectScopedUpdate {
    char pad0[0x28];
    double BeginningDisplayInfo_XScale;
    char pad1[0x108 - 0x30];
    double DisplayInfoUpdate_XScale;
    char pad2[0x1c4 - 0x110];
    uint16_t DisplayInfoUpdate_VarsSet;
    void BSGFxDisplayObjectScopedUpdate_SetXScale(float value);
};

void BSGFxDisplayObjectScopedUpdate::BSGFxDisplayObjectScopedUpdate_SetXScale(float value)
{
    if (fabsf(value - (float)BeginningDisplayInfo_XScale) > real_38d1b717) {
        DisplayInfoUpdate_VarsSet |= 8;
        DisplayInfoUpdate_XScale = value;
    }
}
}   // namespace ns_BSGFxDisplayObjectScopedUpdate_SetXScale

// @f4 0x14210deb0
namespace ns_BSGFxDisplayObjectScopedUpdate_SetYScale {
class BSGFxDisplayObjectScopedUpdate;
class BSGFxDisplayObjectScopedUpdate {
public:
    void SetYScale(float yscale);
};

// src: PC_PDB_2019 0x14210deb0
void BSGFxDisplayObjectScopedUpdate::SetYScale(float yscale)
{
    uint8_t *self = (uint8_t *)this;
    if (fabs(yscale - (float)*(double *)(self + 0x30)) > 0.0001f) {
        *(uint16_t *)(self + 0x1c4) = *(uint16_t *)(self + 0x1c4) | 0x10;
        *(double *)(self + 0x110) = (double)yscale;
    }
    return;
}
}   // namespace ns_BSGFxDisplayObjectScopedUpdate_SetYScale

// @f4 0x14210def0
namespace ns_BSGFxDisplayObjectScopedUpdate_SetAlpha {
namespace Scaleform
{
    namespace GFx
    {
        class Value
        {
        public:
            // src: Scaleform GFx 4 SDK (Value::DisplayInfo, 0xe0 bytes, 16-byte aligned)
            class __declspec(align(16)) DisplayInfo
            {
            public:
                enum Flags
                {
                    V_x = 0x01,
                    V_y = 0x02,
                    V_rotation = 0x04,
                    V_xscale = 0x08,
                    V_yscale = 0x10,
                    V_alpha = 0x20,
                    V_visible = 0x40
                };

                void SetAlpha(double aAlpha) { Alpha = aAlpha; SetFlags(V_alpha); }
                void SetVisible(bool abVisible) { SetFlags(V_visible); Visible = abVisible; }
                double GetAlpha() const { return Alpha; }
                bool GetVisible() const { return Visible; }
                void SetFlags(unsigned short ausFlags) { VarsSet |= ausFlags; }

                double X;                    // 0x00
                double Y;                    // 0x08
                double Rotation;             // 0x10
                double XScale;               // 0x18
                double YScale;               // 0x20
                double Alpha;                // 0x28
                char cData30[0xd4 - 0x30];
                unsigned short VarsSet;      // 0xd4
                bool Visible;                // 0xd6
            };
        };
    }
}

class BSGFxDisplayObject;

// src: PC_PDB_2019 (BSGFxDisplayObjectScopedUpdate, 464 bytes: the object, its display info as read and the update to write back)
class BSGFxDisplayObjectScopedUpdate
{
public:
    void SetAlpha(float alpha);

    BSGFxDisplayObject& RefDisplayObject;                            // 0x00
    Scaleform::GFx::Value::DisplayInfo BeginningDisplayInfo;          // 0x10
    Scaleform::GFx::Value::DisplayInfo DisplayInfoUpdate;             // 0xf0
};

// Sets the object's alpha (0 to 100), hiding it at 0; snaps to 0 and 100 and skips changes too small to see.
// src: PC_PDB_2019 0x14210def0
void BSGFxDisplayObjectScopedUpdate::SetAlpha(float alpha)
{
    const bool bVisible = fabsf(alpha) > 0.0001f;
    if (bVisible != BeginningDisplayInfo.GetVisible())
    {
        DisplayInfoUpdate.SetVisible(bVisible);
    }
    const float fCurrentAlpha = static_cast<float>(BeginningDisplayInfo.GetAlpha());
    if (fabsf(alpha) <= 0.0001f && fCurrentAlpha != 0.0f)
    {
        DisplayInfoUpdate.SetAlpha(0.0);
    }
    else if (fabsf(alpha - 100.0f) <= 0.0001f && fCurrentAlpha != 100.0f)
    {
        DisplayInfoUpdate.SetAlpha(100.0);
    }
    else if (fabsf(fCurrentAlpha - alpha) > 0.0001f)
    {
        DisplayInfoUpdate.SetAlpha(alpha);
    }
}
}   // namespace ns_BSGFxDisplayObjectScopedUpdate_SetAlpha

// @f4 0x14210e020
namespace ns_BSGFxDisplayObjectScopedUpdate_SetYRotation {
// Tolerance used when deciding whether the incoming value changed.
extern "C" const float real_38d1b717;

// Object whose cached scalar value is compared against the incoming one.
struct BSGFxDisplayObjectScopedUpdate {
    uint8_t pad0[0x50];
    double BeginningDisplayInfo_YRotation;              // +0x50
    uint8_t pad1[0x130 - 0x58];
    double DisplayInfoUpdate_YRotation;             // +0x130
    uint8_t pad2[0x1C4 - 0x138];
    uint16_t DisplayInfoUpdate_VarsSet;            // +0x1C4
};

void BSGFxDisplayObjectScopedUpdate_SetYRotation(BSGFxDisplayObjectScopedUpdate* self, float arg)
{
    float ref = (float)self->BeginningDisplayInfo_YRotation;
    float diff = fabsf(arg - ref);
    if (diff > real_38d1b717) {
        self->DisplayInfoUpdate_VarsSet |= 0x200;
        self->DisplayInfoUpdate_YRotation = (double)arg;
    }
}
}   // namespace ns_BSGFxDisplayObjectScopedUpdate_SetYRotation

// @f4 0x14210e070
namespace ns_BSGFxDisplayObjectScopedUpdate_SetZScale {
extern "C" float real_38d1b717;

struct BSGFxDisplayObjectScopedUpdate
{
    char reserved00[0x58];
    double BeginningDisplayInfo_ZScale;
    char reserved60[0x138 - 0x60];
    double DisplayInfoUpdate_ZScale;
    char reserved140[0x1c4 - 0x140];
    unsigned short DisplayInfoUpdate_VarsSet;
};

void BSGFxDisplayObjectScopedUpdate_SetZScale(BSGFxDisplayObjectScopedUpdate* self, float value)
{
    if (fabsf(value - (float)self->BeginningDisplayInfo_ZScale) > real_38d1b717)
    {
        self->DisplayInfoUpdate_VarsSet |= 0x0400u;
        self->DisplayInfoUpdate_ZScale = (double)value;
    }
}
}   // namespace ns_BSGFxDisplayObjectScopedUpdate_SetZScale

// @f4 0x14210e0c0
namespace ns_BSGFxDisplayObjectScopedUpdate_SetFOV {
extern "C" float real_38d1b717;

struct BSGFxDisplayObjectScopedUpdate
{
    char reserved00[0x60];
    double BeginningDisplayInfo_FOV;
    char reserved68[0x140 - 0x68];
    double DisplayInfoUpdate_FOV;
    char reserved148[0x1c4 - 0x148];
    unsigned short DisplayInfoUpdate_VarsSet;
};

void BSGFxDisplayObjectScopedUpdate_SetFOV(BSGFxDisplayObjectScopedUpdate* self, float value)
{
    if (fabsf(value - (float)self->BeginningDisplayInfo_FOV) > real_38d1b717)
    {
        self->DisplayInfoUpdate_VarsSet |= 0x0800u;
        self->DisplayInfoUpdate_FOV = (double)value;
    }
}
}   // namespace ns_BSGFxDisplayObjectScopedUpdate_SetFOV

// @f4 0x14210e110
namespace ns_BSGFxDisplayObjectScopedUpdate_ScaleToWidth {
class BSGFxDisplayObjectScopedUpdate;
class BSGFxDisplayObjectScopedUpdate {
public:
    void ScaleToWidth(float aWidth);
};

// src: PC_PDB_2019 0x14210e110
void BSGFxDisplayObjectScopedUpdate::ScaleToWidth(float aWidth)
{
    uint8_t *self = (uint8_t *)this;
    float v1;

    v1 = (aWidth / *(float *)(*(int64_t *)self + 0x48)) * 100.0f;
    if (fabs(v1 - (float)*(double *)(self + 0x28)) > 0.0001f) {
        *(uint16_t *)(self + 0x1c4) = *(uint16_t *)(self + 0x1c4) | 8;
        *(double *)(self + 0x108) = (double)v1;
    }
    if (fabs(v1 - (float)*(double *)(self + 0x30)) > 0.0001f) {
        *(uint16_t *)(self + 0x1c4) = *(uint16_t *)(self + 0x1c4) | 0x10;
        *(double *)(self + 0x110) = (double)v1;
    }
    return;
}
}   // namespace ns_BSGFxDisplayObjectScopedUpdate_ScaleToWidth

// @f4 0x14210e1a0
namespace ns_BSGFxDisplayObjectScopedUpdate_ScaleToHeight {
class BSGFxDisplayObjectScopedUpdate;
class BSGFxDisplayObjectScopedUpdate {
public:
    void ScaleToHeight(float aHeight);
};

// src: PC_PDB_2019 0x14210e1a0
void BSGFxDisplayObjectScopedUpdate::ScaleToHeight(float aHeight)
{
    uint8_t *self = (uint8_t *)this;
    float v1;

    v1 = (aHeight / *(float *)(*(int64_t *)self + 0x4c)) * 100.0f;
    if (fabs(v1 - (float)*(double *)(self + 0x28)) > 0.0001f) {
        *(uint16_t *)(self + 0x1c4) = *(uint16_t *)(self + 0x1c4) | 8;
        *(double *)(self + 0x108) = (double)v1;
    }
    if (fabs(v1 - (float)*(double *)(self + 0x30)) > 0.0001f) {
        *(uint16_t *)(self + 0x1c4) = *(uint16_t *)(self + 0x1c4) | 0x10;
        *(double *)(self + 0x110) = (double)v1;
    }
    return;
}
}   // namespace ns_BSGFxDisplayObjectScopedUpdate_ScaleToHeight

// @f4 0x14210e230
namespace ns_BSGFxDisplayObjectScopedUpdate_AlignVertical {
template <typename T>
class NiRect {
public:
    T m_left;
    T m_right;
    T m_top;
    T m_bottom;
};

namespace Scaleform {
namespace GFx {
class Value {
public:
    class DisplayInfo {
    public:
        double X;
        double Y;
        uint8_t pad10[0xC4];
        uint16_t VarsSet;
        uint8_t padD6[0x0A];
    };
};
}
}

class BSGFxDisplayObjectScopedUpdate;

class BSGFxDisplayObject {
    friend class BSGFxDisplayObjectScopedUpdate;
protected:
    NiRect<float> GetBounds(const char* apRelativeTo) const;
};

class BSGFxDisplayObjectScopedUpdate {
public:
    enum VERTICAL_ALIGNMENT {
        kAlignTop = 0,
        kAlignCenter = 1,
        kAlignBottom = 2
    };

    BSGFxDisplayObject& RefDisplayObject;
    uint8_t pad08[8];
    Scaleform::GFx::Value::DisplayInfo BeginningDisplayInfo;
    Scaleform::GFx::Value::DisplayInfo DisplayInfoUpdate;

    void AlignVertical(VERTICAL_ALIGNMENT eAlignment, float aY);
};

// src: PC_PDB_2019 0x14210e230
void BSGFxDisplayObjectScopedUpdate::AlignVertical(VERTICAL_ALIGNMENT eAlignment, float aY) {
    NiRect<float> currentBounds = RefDisplayObject.GetBounds("parent");
    float deltaY = 0.0f;
    switch (eAlignment) {
    case kAlignTop:
        deltaY = aY - currentBounds.m_bottom;
        break;
    case kAlignCenter:
        deltaY = aY - (currentBounds.m_top + currentBounds.m_bottom) * 0.5f;
        break;
    case kAlignBottom:
        deltaY = aY - currentBounds.m_top;
        break;
    }

    float oldY = static_cast<float>(BeginningDisplayInfo.Y);
    float newY = oldY + deltaY;
    if (fabsf(newY - oldY) > 0.0001f) {
        DisplayInfoUpdate.VarsSet |= 2;
        DisplayInfoUpdate.Y = static_cast<double>(newY);
    }
}
}   // namespace ns_BSGFxDisplayObjectScopedUpdate_AlignVertical

// @f4 0x14210e3b0
// Adds a delta to the stored progress (kept as a double), clamps the result to [0, max], applies it and returns it.

extern const float real_42c80000;  // the maximum

struct ProgressValue
{
	void BSGFxDisplayObjectScopedUpdate_SetAlpha(float a_value);  // apply
	float BSGFxDisplayObjectScopedUpdate_ModifyAlpha(float a_delta);

	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	double value;    // 38
};

float ProgressValue::BSGFxDisplayObjectScopedUpdate_ModifyAlpha(float a_delta)
{
	float result = (float)value + a_delta;
	float clamped;
	if (result > real_42c80000)
		clamped = real_42c80000;
	else if (result < 0.0f)
		clamped = 0.0f;
	else
		clamped = result;
	BSGFxDisplayObjectScopedUpdate_SetAlpha(clamped);
	return clamped;
}
