// Functions of gamebryo/corelibs/nianimation/NiTextKeyExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141c46c00
namespace ns_NiTextKeyExtraData_IsEqual {
struct TextKey
{
    float    time; // 0x00
    uint64_t text; // 0x08, a BSFixedString
};

// src: RTTI
class NiTextKeyExtraData
{
public:
    bool NiObject_IsEqual(NiTextKeyExtraData* other); // base class IsEqual
    bool IsEqual(NiTextKeyExtraData* other);

    uint8_t            unk00[0x18];
    uint32_t           keyCount; // 0x18
    TextKey* keys;     // 0x20
};

// IsEqual: the same number of keys, with the same times and texts.
bool NiTextKeyExtraData::IsEqual(NiTextKeyExtraData* other)
{
    if (!other)
    {
        return false;
    }
    if (!NiObject_IsEqual(other))
    {
        return false;
    }
    if (keyCount != other->keyCount)
    {
        return false;
    }
    for (uint32_t i = 0; i < keyCount; ++i)
    {
        if (keys[i].time != other->keys[i].time || keys[i].text != other->keys[i].text)
        {
            return false;
        }
    }
    return true;
}
}   // namespace ns_NiTextKeyExtraData_IsEqual
