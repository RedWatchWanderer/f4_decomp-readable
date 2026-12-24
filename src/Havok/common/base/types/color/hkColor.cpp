// Functions of Havok/common/base/types/color/hkColor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "havok_base.h"

// @f4 0x1419cf0f0
namespace ns_hkColor_rgbFromChars {
// src: PC_PDB_2019 0x1419cf0f0

// Colour values of the engine: the channels pack into one 32-bit colour.
class hkColor
{
public:
    static unsigned int rgbFromChars(unsigned char red, unsigned char green, unsigned char blue,
                                     unsigned char alpha);
};

// Packs four channels into a colour, the alpha channel first.
unsigned int hkColor::rgbFromChars(unsigned char red, unsigned char green, unsigned char blue,
                                   unsigned char alpha)
{
    return (static_cast<unsigned int>(alpha) << 24) + (static_cast<unsigned int>(red) << 16) +
           (static_cast<unsigned int>(green) << 8) + blue;
}
}   // namespace ns_hkColor_rgbFromChars

// @f4 0x1419cf120
namespace ns_hkColor_rgbFromFloats {
class hkColor
{
public:
    static unsigned int rgbFromChars(unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha);
    static unsigned int rgbFromFloats(float red, float green, float blue, float alpha);
};

// src: PC_PDB_2019 0x1419cf120
unsigned int hkColor::rgbFromFloats(float red, float green, float blue, float alpha)
{
    const hkUint8 redByte = static_cast<hkUint8>(hkMath::hkFloatToInt(red * 255.0f));
    const hkUint8 greenByte = static_cast<hkUint8>(hkMath::hkFloatToInt(green * 255.0f));
    const hkUint8 alphaByte = static_cast<hkUint8>(hkMath::hkFloatToInt(alpha * 255.0f));
    const hkUint8 blueByte = static_cast<hkUint8>(hkMath::hkFloatToInt(blue * 255.0f));
    return rgbFromChars(redByte, greenByte, blueByte, alphaByte);
}
}   // namespace ns_hkColor_rgbFromFloats

// @f4 0x1419cf190
namespace ns_hkColor_rgbFromHSV {
__declspec(noalias) void _HSVtoRGB(float& red, float& green, float& blue, float hue, float saturation, float value);

class hkColor
{
public:
    static unsigned int rgbFromFloats(float red, float green, float blue, float alpha);
    static unsigned int rgbFromHSV(float hue, float saturation, float value, float alpha);
};

// src: PC_PDB_2019 0x1419cf190
unsigned int hkColor::rgbFromHSV(float hue, float saturation, float value, float alpha)
{
    float red, green, blue;
    _HSVtoRGB(red, green, blue, hue, saturation, value);
    return rgbFromFloats(red, green, blue, alpha);
}
}   // namespace ns_hkColor_rgbFromHSV

// @f4 0x1419cf220
namespace ns_hkColor_getRandomColor {
// src: PC_PDB_2019 0x1419cf220

class hkPseudoRandomGenerator
{
public:
    unsigned int m_seed;
    unsigned int m_current;

    float getRandReal01();
};

class hkColor
{
public:
    static unsigned int rgbFromFloats(float r, float g, float b, float alpha);
    static unsigned int getRandomColor(hkPseudoRandomGenerator& rand);
};

unsigned int hkColor::getRandomColor(hkPseudoRandomGenerator& rand)
{
    float r = rand.getRandReal01();
    float g = rand.getRandReal01();
    float b = rand.getRandReal01();
    return rgbFromFloats(r, g, b, 1.0f);
}
}   // namespace ns_hkColor_getRandomColor

// @f4 0x1419cf560
namespace ns_hkPseudoRandomGenerator_getRandRange {
float hkPseudoRandomGenerator_getRandReal01();

float hkPseudoRandomGenerator_getRandRange(float a, float b, float c)
{
    float t = hkPseudoRandomGenerator_getRandReal01();
    return b + t * (c - b);
}
}   // namespace ns_hkPseudoRandomGenerator_getRandRange
