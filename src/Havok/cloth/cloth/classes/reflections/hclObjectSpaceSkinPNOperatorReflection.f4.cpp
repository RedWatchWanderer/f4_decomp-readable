// Functions of Havok/cloth/cloth/classes/reflections/hclObjectSpaceSkinPNOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "shared/NameString.h"
#include "shared/hclOperator.h"

// @f4 0x141dfe940
namespace ns_finishLoadedObjecthclObjectSpaceSkinPNOperator {
// finishLoadedObjecthclObjectSpaceSkinPNOperator: finishes a loaded hclObjectSpaceSkinPNOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclObjectSpaceSkinPNOperator : public hclOperator {
public:
    hclObjectSpaceSkinPNOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 23; }
    virtual ~hclObjectSpaceSkinPNOperator();
};

void finishLoadedObjecthclObjectSpaceSkinPNOperator(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclObjectSpaceSkinPNOperator(a_flag);
}
}   // namespace ns_finishLoadedObjecthclObjectSpaceSkinPNOperator

// @f4 0x141dfe990
namespace ns_getVtablehclObjectSpaceSkinPNOperator {
// getVtablehclObjectSpaceSkinPNOperator: returns the vtable of hclObjectSpaceSkinPNOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclObjectSpaceSkinPNOperator : public hclOperator {
public:
    hclObjectSpaceSkinPNOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclObjectSpaceSkinPNOperator();
};

const void* getVtablehclObjectSpaceSkinPNOperator()
{
    uint64_t buffer[24];
    hclObjectSpaceSkinPNOperator* object = ::new (buffer) hclObjectSpaceSkinPNOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace ns_getVtablehclObjectSpaceSkinPNOperator
