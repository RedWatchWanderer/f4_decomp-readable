// Functions of bsmain/BSPSysStripUpdateModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "NiRefObject.h"

// @f4 0x141cfd830
namespace ns_BSPSysStripUpdateModifier_ctor_char_float {
class BSFixedString
{
public:
    const char* data;

    BSFixedString(const char* text);
    ~BSFixedString();
};

extern const void* BSPSysStripUpdateModifier_vftable[];

struct BSPSysStripUpdateModifier
{
    const void* const* vtable;
    uint8_t unk08[0x28];
    float updateRate;

    BSPSysStripUpdateModifier* BSPSysStripUpdateModifier_ctor_char_float(const char* name, float rate);
};

void NiPSysModifier_ctor_BSFixedString_u_int(BSPSysStripUpdateModifier* modifier, const BSFixedString& name, uint32_t order);

BSPSysStripUpdateModifier* BSPSysStripUpdateModifier::BSPSysStripUpdateModifier_ctor_char_float(const char* name, float rate)
{
    NiPSysModifier_ctor_BSFixedString_u_int(this, BSFixedString(name), 0x1f40);
    updateRate = rate;
    vtable = BSPSysStripUpdateModifier_vftable;
    return this;
}
}   // namespace ns_BSPSysStripUpdateModifier_ctor_char_float
