// Functions of Havok/cloth/cloth/classes/reflections/hclBoneSpaceSkinPNTOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "shared/NameString.h"
#include "shared/hclOperator.h"

// @f4 0x141df7c70
namespace ns_finishLoadedObjecthclBoneSpaceSkinPNTOperator {
// finishLoadedObjecthclBoneSpaceSkinPNTOperator: finishes a loaded hclBoneSpaceSkinPNTOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclBoneSpaceSkinPNTOperator : public hclOperator {
public:
    hclBoneSpaceSkinPNTOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 20; }
    virtual ~hclBoneSpaceSkinPNTOperator();
};

void finishLoadedObjecthclBoneSpaceSkinPNTOperator(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclBoneSpaceSkinPNTOperator(a_flag);
}
}   // namespace ns_finishLoadedObjecthclBoneSpaceSkinPNTOperator

// @f4 0x141df7cc0
namespace ns_getVtablehclBoneSpaceSkinPNTOperator {
// getVtablehclBoneSpaceSkinPNTOperator: returns the vtable of hclBoneSpaceSkinPNTOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclBoneSpaceSkinPNTOperator : public hclOperator {
public:
    hclBoneSpaceSkinPNTOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclBoneSpaceSkinPNTOperator();
};

const void* getVtablehclBoneSpaceSkinPNTOperator()
{
    uint64_t buffer[22];
    hclBoneSpaceSkinPNTOperator* object = ::new (buffer) hclBoneSpaceSkinPNTOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace ns_getVtablehclBoneSpaceSkinPNTOperator
