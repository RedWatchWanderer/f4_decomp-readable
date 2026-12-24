// Functions of Havok/cloth/cloth/classes/reflections/hclSimpleMeshBoneDeformOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x141e00d40
namespace ns_finishLoadedObjecthclSimpleMeshBoneDeformOperator {
// finishLoadedObjecthclSimpleMeshBoneDeformOperator: finishes a loaded hclSimpleMeshBoneDeformOperator in place (its finish constructor, when there is an object).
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
class hclSimpleMeshBoneDeformOperator : public hclOperator {
public:
    hclSimpleMeshBoneDeformOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 17; }
    virtual ~hclSimpleMeshBoneDeformOperator();
};

void finishLoadedObjecthclSimpleMeshBoneDeformOperator(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclSimpleMeshBoneDeformOperator(a_flag);
}
}   // namespace ns_finishLoadedObjecthclSimpleMeshBoneDeformOperator

// @f4 0x141e00d90
namespace ns_getVtablehclSimpleMeshBoneDeformOperator {
// getVtablehclSimpleMeshBoneDeformOperator: returns the vtable of hclSimpleMeshBoneDeformOperator (from a throwaway object built by its finish constructor).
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
class hclSimpleMeshBoneDeformOperator : public hclOperator {
public:
    hclSimpleMeshBoneDeformOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclSimpleMeshBoneDeformOperator();
};

const void* getVtablehclSimpleMeshBoneDeformOperator()
{
    uint64_t buffer[10];
    hclSimpleMeshBoneDeformOperator* object = ::new (buffer) hclSimpleMeshBoneDeformOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace ns_getVtablehclSimpleMeshBoneDeformOperator

// @f4 0x141e00ea0
namespace ns_hclSimpleMeshBoneDeformOperator_dtor {
// Reference: saved FNV hkxsparselyanimatedenumclass.cpp array teardown; target allocator helper adapted from task-0828.
struct Allocator {virtual void slot0();virtual void slot1();virtual void slot2();virtual void slot3();virtual void ReturnMemory(void*,int);};extern Allocator hkContainerHeapAllocator_s_alloc;
struct hkBaseObject {virtual ~hkBaseObject(){};};
template<class T>struct Array {T* data;int count,capacity;void Clear(Allocator& allocator){count=0;if((capacity&0x80000000)==0)allocator.ReturnMemory(data,(capacity&0x3fffffff)*sizeof(T));data=0;capacity=0x80000000;}};
// src: target vtable sequence hclObjectSpaceSkinOperator -> hclOperator -> hkBaseObject.
struct BaseMember {void* field0;void hkStringPtr_dtor();};
struct hclOperator:hkBaseObject {void* field8;BaseMember member;void* field18;virtual ~hclOperator(){member.hkStringPtr_dtor();}};
struct Entry {unsigned __int64 field0,field8,field10,field18,field20,field28,field30,field38;};
// src: original RTTI vtable symbols hclSimpleMeshBoneDeformOperator, hclOperator, hkBaseObject.
struct hclSimpleMeshBoneDeformOperator:hclOperator {void* field20;Array<int> indices;Array<Entry> entries;virtual ~hclSimpleMeshBoneDeformOperator();};
hclSimpleMeshBoneDeformOperator::~hclSimpleMeshBoneDeformOperator(){entries.Clear(hkContainerHeapAllocator_s_alloc);indices.Clear(hkContainerHeapAllocator_s_alloc);}
}   // namespace ns_hclSimpleMeshBoneDeformOperator_dtor
