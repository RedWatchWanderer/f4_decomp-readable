// Functions of Havok/cloth/cloth/classes/reflections/hclObjectSpaceSkinPNTOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x141dfef50
namespace ns_finishLoadedObjecthclObjectSpaceSkinPNTOperator {
// finishLoadedObjecthclObjectSpaceSkinPNTOperator: finishes a loaded hclObjectSpaceSkinPNTOperator in place (its finish constructor, when there is an object).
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
class hclObjectSpaceSkinPNTOperator : public hclOperator {
public:
    hclObjectSpaceSkinPNTOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 24; }
    virtual ~hclObjectSpaceSkinPNTOperator();
};

void finishLoadedObjecthclObjectSpaceSkinPNTOperator(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclObjectSpaceSkinPNTOperator(a_flag);
}
}   // namespace ns_finishLoadedObjecthclObjectSpaceSkinPNTOperator

// @f4 0x141dfefa0
namespace ns_getVtablehclObjectSpaceSkinPNTOperator {
// getVtablehclObjectSpaceSkinPNTOperator: returns the vtable of hclObjectSpaceSkinPNTOperator (from a throwaway object built by its finish constructor).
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
class hclObjectSpaceSkinPNTOperator : public hclOperator {
public:
    hclObjectSpaceSkinPNTOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclObjectSpaceSkinPNTOperator();
};

const void* getVtablehclObjectSpaceSkinPNTOperator()
{
    uint64_t buffer[24];
    hclObjectSpaceSkinPNTOperator* object = ::new (buffer) hclObjectSpaceSkinPNTOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace ns_getVtablehclObjectSpaceSkinPNTOperator
