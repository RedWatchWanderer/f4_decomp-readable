// Functions of shared/tesforms/character/BGSCharacterMorph in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include "enums/BSContainer.h"

// @f4 0x1402a2c70  shared/tesforms/character/BGSCharacterMorph.cpp:41
struct FloatCompareStruct
{
    float kPosition_x;
    float kPosition_y;
    float kPosition_z;
    float kRotation_x;
    float kRotation_y;
    float kRotation_z;
    float kScale_x;
    float kScale_y;
    float kScale_z;
};

extern "C" bool BGSCharacterMorph_Transform_operator_eq(const FloatCompareStruct* self, const FloatCompareStruct* arComp)
{
    if (self->kPosition_x == arComp->kPosition_x &&
        self->kPosition_y == arComp->kPosition_y &&
        self->kPosition_z == arComp->kPosition_z &&
        self->kRotation_x == arComp->kRotation_x &&
        self->kRotation_y == arComp->kRotation_y &&
        self->kRotation_z == arComp->kRotation_z &&
        self->kScale_x == arComp->kScale_x &&
        self->kScale_y == arComp->kScale_y &&
        self->kScale_z == arComp->kScale_z)
    {
        return true;
    }

    return false;
}

// @f4 0x1402a3060  shared/tesforms/character/BGSCharacterMorph.cpp:87
// src: PDB 1.10.155 name BGSCharacterMorph::Transform::LoadFrom.
struct MorphPoint {
  float x, y, z;
};

namespace BGSCharacterMorph {
struct Transform {
  MorphPoint position, rotation;
  float scale;
  float extra[2];
};
}

namespace BSStreamer {
struct ScrapStreamer {
  const unsigned char *BufferA;
  unsigned uiSize;
  const unsigned char *pLoc;

  void read(float &value) {
    unsigned char *bytes = reinterpret_cast<unsigned char *>(&value);
    for (unsigned i = 0; i < sizeof(value); ++i) {
      bytes[i] = *pLoc;
      ++pLoc;
    }
  }
};
}

// src: reasoned from the paired face-morph writer
void BGSCharacterMorph_Transform_LoadFrom(BGSCharacterMorph::Transform &morph, BSStreamer::ScrapStreamer &arStream) {
  arStream.read(morph.position.x);
  arStream.read(morph.position.y);
  arStream.read(morph.position.z);
  arStream.read(morph.rotation.x);
  arStream.read(morph.rotation.y);
  arStream.read(morph.rotation.z);
  arStream.read(morph.scale);
  arStream.read(morph.extra[0]);
  arStream.read(morph.extra[1]);

  if (morph.position.x == FLT_MAX)
    morph.position.x = 0.0f;
  if (morph.position.y == FLT_MAX)
    morph.position.y = 0.0f;
  if (morph.position.z == FLT_MAX)
    morph.position.z = 0.0f;
  if (morph.rotation.x == FLT_MAX)
    morph.rotation.x = 0.0f;
  if (morph.rotation.y == FLT_MAX)
    morph.rotation.y = 0.0f;
  if (morph.rotation.z == FLT_MAX)
    morph.rotation.z = 0.0f;
  if (morph.scale == FLT_MAX)
    morph.scale = 0.0f;
  if (morph.extra[0] == FLT_MAX)
    morph.extra[0] = 0.0f;
  if (morph.extra[1] == FLT_MAX)
    morph.extra[1] = 0.0f;
}

// @f4 0x1402a3730  shared/tesforms/character/BGSCharacterMorph.cpp:155
namespace BGSCharacterMorph {
struct TransformMinMax;
}
struct Object;
struct Type2_0;

namespace BGSCharacterMorph {
struct TransformMinMax
{
	float Minima_kPosition_x;
	float Minima_kPosition_y;
	float Minima_kPosition_z;
	float Minima_kRotation_x;
	float Minima_kRotation_y;
	float Minima_kRotation_z;
	float Minima_kScale_x;
	float Minima_kScale_y;
	float Minima_kScale_z;
	float Maxima_kPosition_x;
	float Maxima_kPosition_y;
	float Maxima_kPosition_z;
	float Maxima_kRotation_x;
	float Maxima_kRotation_y;
	float Maxima_kRotation_z;
	float Maxima_kScale_x;
	float Maxima_kScale_y;
	float Maxima_kScale_z;
};
}

struct Object
{
	Type2_0* uiaxes;
};

struct Type2_0
{
	unsigned int u0;
};

unsigned int BGSCharacterMorph_lambda_8bf1454f_operator_call(Object* apThis, void*, BGSCharacterMorph::TransformMinMax* apMinMax)
{
	if (apMinMax)
	{
	if (0.0f != apMinMax->Minima_kPosition_x)
	{
	apThis->uiaxes->u0 = apThis->uiaxes->u0 | 1;
	}
	if (0.0f != apMinMax->Maxima_kPosition_x)
	{
	apThis->uiaxes->u0 = apThis->uiaxes->u0 | 1;
	}
	if (0.0f != apMinMax->Minima_kPosition_y)
	{
	apThis->uiaxes->u0 = apThis->uiaxes->u0 | 2;
	}
	if (0.0f != apMinMax->Maxima_kPosition_y)
	{
	apThis->uiaxes->u0 = apThis->uiaxes->u0 | 2;
	}
	if (0.0f != apMinMax->Minima_kPosition_z)
	{
	apThis->uiaxes->u0 = apThis->uiaxes->u0 | 4;
	}
	if (0.0f != apMinMax->Maxima_kPosition_z)
	{
	apThis->uiaxes->u0 = apThis->uiaxes->u0 | 4;
	}
	if (0.0f != apMinMax->Minima_kRotation_x)
	{
	apThis->uiaxes->u0 = apThis->uiaxes->u0 | 8;
	}
	if (0.0f != apMinMax->Maxima_kRotation_x)
	{
	apThis->uiaxes->u0 = apThis->uiaxes->u0 | 8;
	}
	if (0.0f != apMinMax->Minima_kRotation_y)
	{
	apThis->uiaxes->u0 = apThis->uiaxes->u0 | 0x10;
	}
	if (0.0f != apMinMax->Maxima_kRotation_y)
	{
	apThis->uiaxes->u0 = apThis->uiaxes->u0 | 0x10;
	}
	if (0.0f != apMinMax->Minima_kRotation_z)
	{
	apThis->uiaxes->u0 = apThis->uiaxes->u0 | 0x20;
	}
	if (0.0f != apMinMax->Maxima_kRotation_z)
	{
	apThis->uiaxes->u0 = apThis->uiaxes->u0 | 0x20;
	}
	if (0.0f != apMinMax->Minima_kScale_x)
	{
	apThis->uiaxes->u0 = apThis->uiaxes->u0 | 0x40;
	}
	if (0.0f != apMinMax->Maxima_kScale_x)
	{
	apThis->uiaxes->u0 = apThis->uiaxes->u0 | 0x40;
	}
	if (0.0f != apMinMax->Minima_kScale_y)
	{
	apThis->uiaxes->u0 = apThis->uiaxes->u0 | 0x80;
	}
	if (0.0f != apMinMax->Maxima_kScale_y)
	{
	apThis->uiaxes->u0 = apThis->uiaxes->u0 | 0x80;
	}
	if (0.0f != apMinMax->Minima_kScale_z)
	{
	apThis->uiaxes->u0 = apThis->uiaxes->u0 | 0x100;
	}
	if (0.0f != apMinMax->Maxima_kScale_z)
	{
	apThis->uiaxes->u0 = apThis->uiaxes->u0 | 0x100;
	}
	}
	return BSContainer::Continue;
}
