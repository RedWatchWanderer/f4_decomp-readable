// Functions of Scaleform/render/Render_TreeCacheText in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <windows.h>

// @f4 0x142457370
namespace ns_Scaleform_Render_TreeCacheText_ctor {
struct Object {
    void* vtable;
    uint8_t unk08[0x20];
    void* owner;
    uint8_t unk30[0x88];
    uint64_t unk_b8;
    uint8_t unk_c0[0x10];
};

struct Owner {
    uint8_t unk00[0xdd8];
    void* field_dd8;
};

struct Temp {
    void* unk00;
    void* unk08;
};

extern uint8_t Scaleform_Render_TreeCacheText_vftable;

void* Scaleform_Render_SortKey_ctor_Scaleform_Render_SortKeyTextType_bool(Temp* temp, int zero, uint8_t flag);
void Scaleform_Render_TreeCacheMeshBase_ctor(Object* object, void* arg, void* temp, void* r9, uint32_t size);
void Scaleform_Render_TextMeshProvider_ctor(void* dest, void* src);

Object* Scaleform_Render_TreeCacheText_ctor(Object* object, void* arg, void* r8, uint32_t flags)
{
    Temp temp;
    uint8_t flag = (uint8_t)((flags >> 9) & 1);
    void* result = Scaleform_Render_SortKey_ctor_Scaleform_Render_SortKeyTextType_bool(&temp, 0, flag);

    Scaleform_Render_TreeCacheMeshBase_ctor(object, arg, result, r8, flags);

    void* tempObj = temp.unk00;
    void* tempArg = temp.unk08;
    void** vtable = *(void***)tempObj;
    ((void (*)(void*, void*))vtable[2])(tempObj, tempArg);

    Owner* owner = (Owner*)object->owner;
    object->vtable = &Scaleform_Render_TreeCacheText_vftable;
    object->unk_b8 = 0;
    void* src = owner->field_dd8;
    Scaleform_Render_TextMeshProvider_ctor(&object->unk_c0, src);

    return object;
}
}   // namespace ns_Scaleform_Render_TreeCacheText_ctor

// @f4 0x142457420
namespace ns_Scaleform_Render_TreeCacheText_dtor {
struct Memberc0
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0xb8];
	Memberc0 kc0;
};
extern void* Scaleform_Render_TreeCacheText_vftable[];
void Scaleform_Render_TextMeshProvider_dtor(void* apThis);
void Scaleform_Render_TreeCacheMeshBase_dtor(Object* apThis);

void Scaleform_Render_TreeCacheText_dtor(Object* apThis)
{
	apThis->pVtable = Scaleform_Render_TreeCacheText_vftable;
	Scaleform_Render_TextMeshProvider_dtor(&apThis->kc0);
	Scaleform_Render_TreeCacheMeshBase_dtor(apThis);
}
}   // namespace ns_Scaleform_Render_TreeCacheText_dtor

// @f4 0x142457470
namespace ns_Scaleform_Render_TreeCacheText_scalar_deleting_dtor {
extern "C" void* Scaleform_Render_TreeCacheText_vftable;
extern "C" void Scaleform_Render_TextMeshProvider_dtor(void* self);
extern "C" void Scaleform_Render_TreeCacheMeshBase_dtor(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Cls {
    void* vtable;
    uint8_t unk08[0xb8];
    void* fieldC0;
};

extern "C" Cls* Scaleform_Render_TreeCacheText_scalar_deleting_dtor(Cls* self, uint32_t flags)
{
    self->vtable = &Scaleform_Render_TreeCacheText_vftable;
    Scaleform_Render_TextMeshProvider_dtor(&self->fieldC0);
    Scaleform_Render_TreeCacheMeshBase_dtor(self);
    if (flags & 1) {
        void* obj = Scaleform_Memory_pGlobalHeap;
        void** vtbl = *reinterpret_cast<void***>(obj);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(obj, self);
    }
    return self;
}
}   // namespace ns_Scaleform_Render_TreeCacheText_scalar_deleting_dtor

// @f4 0x142457820
namespace ns_Scaleform_Render_TreeCacheText_GetMesh {
// Returns a null value for this interface slot.
int Scaleform_Render_TreeCacheText_GetMesh()
{
    return 0;
}
}   // namespace ns_Scaleform_Render_TreeCacheText_GetMesh

// @f4 0x142457830
namespace ns_Scaleform_Render_TreeCacheText_GetMeshProvider {
// Reasoned: the part at 0xc0 while bit 5 of the flags at 0xe0 is set, else NULL.
struct Scaleform_Render_TreeCacheText_GetMeshProvider_Object
{
    void* Scaleform_Render_TreeCacheText_GetMeshProvider();
    bool IsBit5() const { return ((flags >> 5) & 1) ? true : false; }

    uint8_t  unk00[0xc0];
    uint8_t  part[0x20]; // 0xc0
    uint32_t flags;      // 0xe0
};

void* Scaleform_Render_TreeCacheText_GetMeshProvider_Object::Scaleform_Render_TreeCacheText_GetMeshProvider()
{
    if (IsBit5())
        return part;
    return NULL;
}
}   // namespace ns_Scaleform_Render_TreeCacheText_GetMeshProvider

// @f4 0x142457850
namespace ns_Scaleform_Render_TreeCacheText_GetNode {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* Scaleform_Render_TreeCacheText_GetNode(UnkObject* self) {
    return self->unk20;
}
}   // namespace ns_Scaleform_Render_TreeCacheText_GetNode

// @f4 0x142457860
namespace ns_Scaleform_Render_TreeCacheText_GetNodeData {
// src: REASONED finds the entry in its owning page and returns its untagged handle.
uintptr_t ReadPageEntryHandleAt20(const uintptr_t* fields) {
    const uintptr_t entry = fields[4];
    const uintptr_t page = entry & ~uintptr_t(0xfff);
    const uintptr_t* table = *reinterpret_cast<const uintptr_t* const*>(page + 0x28);
    const unsigned index = static_cast<unsigned>((static_cast<intptr_t>(entry - page) - 0x38) / 56);
    return table[static_cast<size_t>(index) + 5] & ~uintptr_t(1);
}
}   // namespace ns_Scaleform_Render_TreeCacheText_GetNodeData

// @f4 0x1424578a0
namespace ns_Scaleform_Render_TextLayout_GetParam {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* Scaleform_Render_TextLayout_GetParam(UnkObject* self) {
    return &self->unk10;
}
}   // namespace ns_Scaleform_Render_TextLayout_GetParam

// @f4 0x1424578b0
namespace ns_Scaleform_Render_TreeCacheText_HandleChanges {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03(__int64);
};
typedef void (*Callback)(__int64, int, int, __int64);

void Scaleform_Render_TextMeshProvider_Clear(__int64);

void Scaleform_Render_TreeCacheText_HandleChanges(__int64 obj, int value)
{
    __int64 ptr;
    __int64 value2;
    __int64 ptr2;
    __int64 ptr3;
    __int64 value3;
    unsigned int value4;
    unsigned int value5;
    unsigned int value6;
    if ((value & (unsigned int)1024) != 0) {
        ptr = *(__int64*)((char*)obj + 0x98);
        if (ptr != 0) {
            ((VObject*)ptr)->Unk_03(obj + 112);
        }
        Scaleform_Render_TextMeshProvider_Clear(obj + 192);
    }
    if (((unsigned char)(unsigned int)value & 32) != 0) {
        value2 = *(__int64*)((char*)obj + 0x20);
        ptr2 = *(__int64*)((char*)obj + 0x30);
        ptr3 = value2 & -4096;
        value3 = (value2 - ptr3 - 56) / 56;
        if (ptr2 != 0) {
            value4 = (unsigned int)*(unsigned short*)((char*)ptr2 + 0x4a) & 12;
            if (value4 != 12) goto done;
            value5 = value4;
            goto done2;
        }
        value4 = 4;
        done:
        value6 = (unsigned int)*(unsigned short*)((char*)(*(__int64*)((char*)*(__int64*)((char*)ptr3 + 0x28) + (__int64)(unsigned int)value3 * 8 + 40) & -2) + 0xa) & 12;
        value5 = value6 == 0 ? value4 : value6;
        done2:
        ((Callback)*(__int64*)((char*)*(__int64*)obj + 0x38))(obj, (int)value5, (int)value4, ptr3);
    }
}
}   // namespace ns_Scaleform_Render_TreeCacheText_HandleChanges

// @f4 0x1424579b0
namespace ns_Scaleform_Render_TreeCacheText_RemoveMesh {
// Does nothing (an empty override or callback).
void Scaleform_Render_TreeCacheText_RemoveMesh()
{
}
}   // namespace ns_Scaleform_Render_TreeCacheText_RemoveMesh

// @f4 0x1424579c0
namespace ns_Scaleform_Render_TreeCacheText_UpdateCache {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
	char pad20[0x28];
	unsigned short u48;
};

struct Arg1
{
	char pad00[0x18];
	unsigned __int64 u18;
};

void Scaleform_Render_TreeCacheText_UpdateCache(Object* apThis, Arg1* apArg1, unsigned short auiArg2)
{
	apThis->u48 = (unsigned short)auiArg2;
	unsigned __int64 v0 = apArg1->u18;
	apThis->u18 = v0;
}
}   // namespace ns_Scaleform_Render_TreeCacheText_UpdateCache

// @f4 0x1424579d0
namespace ns_Scaleform_Render_TreeCacheText_UpdateChildSubtree {
namespace Scaleform {
namespace Render {

namespace ContextImpl {
class EntryData {
public:
    uint64_t vptr;
    uint16_t Type;
    uint16_t Flags;
    uint32_t pad0C;

    bool Is3D() const { return (Flags & 0x200) != 0; }
};
} // namespace ContextImpl

class TreeNode {
public:
    class NodeData : public ContextImpl::EntryData {
    public:
        uint8_t pad10[128];
    };
};

class TreeCacheNode {
public:
    uint8_t pad08[0x28];
    TreeCacheNode* pParent;
    uint8_t pad38[0x12];
    uint16_t Flags;

    virtual void UpdateChildSubtree(TreeNode::NodeData const* data, unsigned short depth);
    void updateMaskCache(TreeNode::NodeData const* data, unsigned short depth, bool updateSubtree);
};

class TreeCacheMeshBase : public TreeCacheNode {
public:
    uint8_t pad4C[0x6C];
};

class TreeCacheText : public TreeCacheMeshBase {
public:
    virtual void UpdateChildSubtree(TreeNode::NodeData const* data, unsigned short depth);
};

// src: PC_PDB_2019 0x1424579d0
void TreeCacheText::UpdateChildSubtree(TreeNode::NodeData const* data, unsigned short depth) {
    uint16_t oldFlags = Flags;
    unsigned int newFlags = (oldFlags & ~0x40u) | ((pParent->Flags | ((oldFlags & 0x20u) << 1)) & 0xC0u);
    if (data && data->Is3D()) {
        newFlags |= 0x200u;
    }
    if (newFlags != oldFlags) {
        Flags = static_cast<uint16_t>(newFlags);
    }
    if (data) {
        updateMaskCache(data, depth, true);
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_TreeCacheText_UpdateChildSubtree
