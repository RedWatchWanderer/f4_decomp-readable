// Functions of Havok/cloth/cloth/classes/reflections/hclBoneSpaceSkinPNTBOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x141df7ae0
namespace ns_finishLoadedObjecthclBoneSpaceSkinPNTBOperator {
// finishLoadedObjecthclBoneSpaceSkinPNTBOperator: finishes a loaded hclBoneSpaceSkinPNTBOperator in place (its finish constructor, when there is an object).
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
class hclBoneSpaceSkinPNTBOperator : public hclOperator {
public:
    hclBoneSpaceSkinPNTBOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 21; }
    virtual ~hclBoneSpaceSkinPNTBOperator();
};

void finishLoadedObjecthclBoneSpaceSkinPNTBOperator(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclBoneSpaceSkinPNTBOperator(a_flag);
}
}   // namespace ns_finishLoadedObjecthclBoneSpaceSkinPNTBOperator

// @f4 0x141df7b30
namespace ns_getVtablehclBoneSpaceSkinPNTBOperator {
// getVtablehclBoneSpaceSkinPNTBOperator: returns the vtable of hclBoneSpaceSkinPNTBOperator (from a throwaway object built by its finish constructor).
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
class hclBoneSpaceSkinPNTBOperator : public hclOperator {
public:
    hclBoneSpaceSkinPNTBOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclBoneSpaceSkinPNTBOperator();
};

const void* getVtablehclBoneSpaceSkinPNTBOperator()
{
    uint64_t buffer[22];
    hclBoneSpaceSkinPNTBOperator* object = ::new (buffer) hclBoneSpaceSkinPNTBOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace ns_getVtablehclBoneSpaceSkinPNTBOperator
