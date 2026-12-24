// Functions of Havok/cloth/cloth/classes/reflections/hclVolumeConstraintMxReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x141e05110
namespace ns_finishLoadedObjecthclVolumeConstraintMx {
// finishLoadedObjecthclVolumeConstraintMx: finishes a loaded hclVolumeConstraintMx in place (its finish constructor, when there is an object).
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
class hclVolumeConstraintMx : public hclConstraintSet {
public:
    hclVolumeConstraintMx(uint32_t a_flag) : hclConstraintSet(a_flag) { type = 17; }
    virtual ~hclVolumeConstraintMx();
};

void finishLoadedObjecthclVolumeConstraintMx(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclVolumeConstraintMx(a_flag);
}
}   // namespace ns_finishLoadedObjecthclVolumeConstraintMx

// @f4 0x141e05160
namespace ns_getVtablehclVolumeConstraintMx {
// getVtablehclVolumeConstraintMx: returns the vtable of hclVolumeConstraintMx (from a throwaway object built by its finish constructor).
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
class hclVolumeConstraintMx : public hclConstraintSet {
public:
    hclVolumeConstraintMx(uint32_t a_flag) : hclConstraintSet(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclVolumeConstraintMx();
};

const void* getVtablehclVolumeConstraintMx()
{
    uint64_t buffer[12];
    hclVolumeConstraintMx* object = ::new (buffer) hclVolumeConstraintMx(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace ns_getVtablehclVolumeConstraintMx
