// Functions of Havok/cloth/cloth/classes/reflections/hclMeshMeshDeformOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x141dfc6f0
namespace ns_finishLoadedObjecthclMeshMeshDeformOperator {
// finishLoadedObjecthclMeshMeshDeformOperator: finishes a loaded hclMeshMeshDeformOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString {
    NameString(uint32_t a_flag) { hkStringPtr_ctor_hkFinishLoadedObjectFlag(a_flag); }

    void hkStringPtr_ctor_hkFinishLoadedObjectFlag(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclMeshMeshDeformOperator : public hclOperator {
public:
    hclMeshMeshDeformOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 5; }
    virtual ~hclMeshMeshDeformOperator();
};

void finishLoadedObjecthclMeshMeshDeformOperator(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclMeshMeshDeformOperator(a_flag);
}
}   // namespace ns_finishLoadedObjecthclMeshMeshDeformOperator

// @f4 0x141dfc740
namespace ns_getVtablehclMeshMeshDeformOperator {
// getVtablehclMeshMeshDeformOperator: returns the vtable of hclMeshMeshDeformOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString {
    NameString(uint32_t a_flag) { hkStringPtr_ctor_hkFinishLoadedObjectFlag(a_flag); }

    void hkStringPtr_ctor_hkFinishLoadedObjectFlag(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclMeshMeshDeformOperator : public hclOperator {
public:
    hclMeshMeshDeformOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclMeshMeshDeformOperator();
};

const void* getVtablehclMeshMeshDeformOperator()
{
    uint64_t buffer[14];
    hclMeshMeshDeformOperator* object = ::new (buffer) hclMeshMeshDeformOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace ns_getVtablehclMeshMeshDeformOperator
