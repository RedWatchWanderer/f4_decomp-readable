// Functions of bsmain/BSTestObjects in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "BSSpinLock.h"

// @f4 0x141cdee90
namespace ns_BSTestObjects_CreateBox_NiPoint3_float_NiColorA {
// src: PC_PDB_2019 0x141cdee90

class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;
};

class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

class NiAVObject
{
public:
    virtual ~NiAVObject();
};

extern "C" NiAVObject* BSTestObjects_CreateBox(const NiPoint3& arMin, const NiPoint3& arMax, float afBottom, float afTop,
                                     float afLeft, float afRight, const NiColorA* apColor, const NiColorA* apColor2);

class BSTestObjects
{
public:
    static NiAVObject* CreateBox(const NiPoint3& arCenter, float afRadius, const NiColorA* apColor);
};

NiAVObject* BSTestObjects::CreateBox(const NiPoint3& arCenter, float afRadius, const NiColorA* apColor)
{
    NiPoint3 rightCorner(arCenter.x, arCenter.y - afRadius, arCenter.z);
    NiPoint3 leftCorner(arCenter.x, arCenter.y + afRadius, arCenter.z);
    return BSTestObjects_CreateBox(rightCorner, leftCorner, afRadius, afRadius, afRadius, afRadius, apColor, apColor);
}
}   // namespace ns_BSTestObjects_CreateBox_NiPoint3_float_NiColorA

// @f4 0x141cdf890
namespace ns_BSTestObjects_CreateSphere {
class NiColorA
{
public:
	float r, g, b, a;
};

extern const NiColorA NiColorA_WHITE; // the default sphere colour

class NiAVObject;
class NiNode;

class BSShaderUtil
{
public:
	static NiNode* GenerateSphere(float afRadius, NiColorA aColor1, NiColorA aColor2, int aiSlices, int aiStacks);
};

class BSTestObjects
{
public:
	static NiAVObject* CreateSphere(float afRadius, unsigned short aiSlices, unsigned short aiStacks, const NiColorA* apColor);
};

// src: PC_PDB_2019 0x141cdf890 (BSMain/BSTestObjects.cpp)
NiAVObject* BSTestObjects::CreateSphere(float afRadius, unsigned short aiSlices, unsigned short aiStacks, const NiColorA* apColor)
{
	const NiColorA& color = apColor ? *apColor : NiColorA_WHITE;
	return (NiAVObject*)BSShaderUtil::GenerateSphere(afRadius, color, color, aiSlices, aiStacks);
}
}   // namespace ns_BSTestObjects_CreateSphere
