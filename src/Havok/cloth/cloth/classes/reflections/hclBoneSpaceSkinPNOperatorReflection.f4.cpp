// Functions of Havok/cloth/cloth/classes/reflections/hclBoneSpaceSkinPNOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "shared/NameString.h"
#include "shared/hclOperator.h"

// @f4 0x141df7860
namespace ns_finishLoadedObjecthclBoneSpaceSkinPNOperator {
// finishLoadedObjecthclBoneSpaceSkinPNOperator: finishes a loaded hclBoneSpaceSkinPNOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclBoneSpaceSkinPNOperator : public hclOperator {
public:
    hclBoneSpaceSkinPNOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 19; }
    virtual ~hclBoneSpaceSkinPNOperator();
};

void finishLoadedObjecthclBoneSpaceSkinPNOperator(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclBoneSpaceSkinPNOperator(a_flag);
}
}   // namespace ns_finishLoadedObjecthclBoneSpaceSkinPNOperator

// @f4 0x141df78b0
namespace ns_getVtablehclBoneSpaceSkinPNOperator {
// getVtablehclBoneSpaceSkinPNOperator: returns the vtable of hclBoneSpaceSkinPNOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclBoneSpaceSkinPNOperator : public hclOperator {
public:
    hclBoneSpaceSkinPNOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclBoneSpaceSkinPNOperator();
};

const void* getVtablehclBoneSpaceSkinPNOperator()
{
    uint64_t buffer[22];
    hclBoneSpaceSkinPNOperator* object = ::new (buffer) hclBoneSpaceSkinPNOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace ns_getVtablehclBoneSpaceSkinPNOperator
