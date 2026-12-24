// Functions of Havok/cloth/cloth/classes/reflections/hclBendStiffnessConstraintSetMxReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x141df5110
namespace ns_finishLoadedObjecthclBendStiffnessConstraintSetMx {
// finishLoadedObjecthclBendStiffnessConstraintSetMx: finishes a loaded hclBendStiffnessConstraintSetMx in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString {
    NameString(uint32_t a_flag) { hkStringPtr_ctor_hkFinishLoadedObjectFlag(a_flag); }

    void hkStringPtr_ctor_hkFinishLoadedObjectFlag(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclConstraintSet();

    uint64_t         unk08;  // 08
    NameString name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclBendStiffnessConstraintSetMx : public hclConstraintSet {
public:
    hclBendStiffnessConstraintSetMx(uint32_t a_flag) : hclConstraintSet(a_flag) { type = 16; }
    virtual ~hclBendStiffnessConstraintSetMx();
};

void finishLoadedObjecthclBendStiffnessConstraintSetMx(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclBendStiffnessConstraintSetMx(a_flag);
}
}   // namespace ns_finishLoadedObjecthclBendStiffnessConstraintSetMx

// @f4 0x141df5160
namespace ns_getVtablehclBendStiffnessConstraintSetMx {
// getVtablehclBendStiffnessConstraintSetMx: returns the vtable of hclBendStiffnessConstraintSetMx (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString {
    NameString(uint32_t a_flag) { hkStringPtr_ctor_hkFinishLoadedObjectFlag(a_flag); }

    void hkStringPtr_ctor_hkFinishLoadedObjectFlag(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclConstraintSet();

    uint64_t         unk08;  // 08
    NameString name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclBendStiffnessConstraintSetMx : public hclConstraintSet {
public:
    hclBendStiffnessConstraintSetMx(uint32_t a_flag) : hclConstraintSet(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclBendStiffnessConstraintSetMx();
};

const void* getVtablehclBendStiffnessConstraintSetMx()
{
    uint64_t buffer[10];
    hclBendStiffnessConstraintSetMx* object = ::new (buffer) hclBendStiffnessConstraintSetMx(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace ns_getVtablehclBendStiffnessConstraintSetMx
