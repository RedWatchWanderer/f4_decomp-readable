// Functions of Scaleform/render/Render_TreeCacheNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <math.h>
#include <string.h>

// @f4 0x142362020
namespace ns_Scaleform_Render_TreeCacheNode_RemoveFromParent {
struct Node
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28(int arg);
    virtual void unk30(int arg);

    Node* prev;
    Node* next;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    Node* owner;
    uint64_t unk38;
    uint64_t unk40;
    uint16_t unk48;
    uint16_t flags;
};

void Scaleform_Render_TreeCacheNode_RemoveFromParent(Node* node)
{
    Node* prev = node->prev;
    if (prev != 0)
    {
        prev->next = node->next;
        node->next->prev = node->prev;
        node->prev = (Node*)-1;
        node->next = (Node*)-1;
    }
    else
    {
        Node* owner = node->owner;
        if (owner != 0)
        {
            owner->unk40 = 0;
            owner->flags &= 0xffef;
            node->flags &= 0xffdf;
        }
    }

    node->prev = 0;
    node->next = 0;
    node->owner = 0;
    node->unk48 = 0;

    if (node->flags & 0x40)
        node->unk28(0);
    if (node->flags & 0x80)
        node->unk30(0);

    node->unk18();
}
}   // namespace ns_Scaleform_Render_TreeCacheNode_RemoveFromParent

// @f4 0x142362130
namespace ns_Scaleform_Render_TransformArgs_SetViewProj {
// src: PC_PDB_2019 0x142362130 (declaration types; members are read and written at byte offsets)

uint8_t* Scaleform_Render_StateBag_GetState(uint8_t*, int32_t);

void Scaleform_Render_TransformArgs_SetViewProj(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint8_t* v3;
    uint8_t* v4;
    uint8_t* v5;
    uint8_t* v6;
    uint8_t* r0;
    uint8_t* r1;
    if (((uint64_t)a2 != (uint64_t)0)) {
        *(uint64_t*)(self + 0x40) = *(uint64_t*)(a2 + 0x40);
        *(uint64_t*)(self + 0x48) = *(uint64_t*)(a2 + 0x48);
        *(uint8_t*)(self + 0x90) = (uint8_t)*(uint8_t*)(a2 + 0x90);
        *(uint32_t*)(self + 0x50) = *(uint32_t*)(a2 + 0x50);
        *(uint32_t*)(self + 0x54) = *(uint32_t*)(a2 + 0x54);
        *(uint32_t*)(self + 0x58) = *(uint32_t*)(a2 + 0x58);
        *(uint32_t*)(self + 0x5c) = *(uint32_t*)(a2 + 0x5c);
        *(uint32_t*)(self + 0x60) = *(uint32_t*)(a2 + 0x60);
        *(uint32_t*)(self + 0x64) = *(uint32_t*)(a2 + 0x64);
        *(uint32_t*)(self + 0x68) = *(uint32_t*)(a2 + 0x68);
        *(uint32_t*)(self + 0x6c) = *(uint32_t*)(a2 + 0x6c);
        *(uint32_t*)(self + 0x70) = *(uint32_t*)(a2 + 0x70);
        *(uint32_t*)(self + 0x74) = *(uint32_t*)(a2 + 0x74);
        *(uint32_t*)(self + 0x78) = *(uint32_t*)(a2 + 0x78);
        *(uint32_t*)(self + 0x7c) = *(uint32_t*)(a2 + 0x7c);
        *(uint32_t*)(self + 0x80) = *(uint32_t*)(a2 + 0x80);
        *(uint32_t*)(self + 0x84) = *(uint32_t*)(a2 + 0x84);
        *(uint32_t*)(self + 0x88) = *(uint32_t*)(a2 + 0x88);
        *(uint32_t*)(self + 0x8c) = *(uint32_t*)(a2 + 0x8c);
    }
    if (((uint64_t)a1 != (uint64_t)0)) {
        if (((uint8_t)((uint8_t)(uint16_t)((uint16_t)*(uint16_t*)(a1 + 0xa) >> (uint8_t)0xb) & (uint8_t)0x1) != (uint8_t)0x0)) {
            r0 = Scaleform_Render_StateBag_GetState((a1 + 0x40), (int32_t)(0 + 5));
            v0 = r0;
            v1 = r0;
        } else {
            v0 = (uint8_t*)(uint16_t)((uint16_t)*(uint16_t*)(a1 + 0xa) >> (uint8_t)0xb);
            v1 = 0;
        }
        if (((uint8_t)((uint8_t)(uint16_t)((uint16_t)*(uint16_t*)(a1 + 0xa) >> (uint8_t)0xc) & (uint8_t)0x1) != (uint8_t)0x0)) {
            r1 = Scaleform_Render_StateBag_GetState((a1 + 0x40), 6);
            v2 = r1;
            v3 = r1;
        } else {
            v2 = (uint8_t*)(uint16_t)((uint16_t)*(uint16_t*)(a1 + 0xa) >> (uint8_t)0xc);
            v3 = 0;
        }
        if (((uint64_t)v1 != (uint64_t)0)) {
            *(uint64_t*)(self + 0x40) = (uint64_t)v1;
            *(uint8_t*)(self + 0x90) = (uint8_t)0x1;
            v4 = v1;
        } else {
            v4 = 0;
        }
        if (((uint64_t)v3 != (uint64_t)0)) {
            *(uint64_t*)(self + 0x48) = (uint64_t)v3;
            *(uint8_t*)(self + 0x90) = (uint8_t)0x1;
            v5 = v3;
        } else {
            v5 = 0;
        }
        v6 = a1;
    } else {
        v6 = 0;
    }
}
}   // namespace ns_Scaleform_Render_TransformArgs_SetViewProj

// @f4 0x1423622b0
namespace ns_Scaleform_Render_SnapRectToPixels {
extern "C" float floorf(float x);
extern "C" float ceilf(float x);


struct Rect
{
    void Scaleform_Render_SnapRectToPixels(float amount);

    float minX;     // 0x00
    float minY;     // 0x04
    float maxX;     // 0x08
    float maxY;     // 0x0c
};

// Grows the rectangle outward by amount scaled by a constant, snapping to whole units.
void Rect::Scaleform_Render_SnapRectToPixels(float amount)
{
    float grow = amount * 20.0f;
    minX = floorf(minX - grow);
    minY = floorf(minY - grow);
    maxX = ceilf(grow + maxX);
    maxY = ceilf(grow + maxY);
}
}   // namespace ns_Scaleform_Render_SnapRectToPixels

// @f4 0x142362450
namespace ns_Scaleform_Render_TreeCacheContainer_UpdateBundlePattern {
namespace Scaleform {
namespace Render {

class CacheEffect;
class TreeCacheNode;

class BundleEntry;

class BundleEntryRange {
public:
    BundleEntryRange() : pFirst(0), pLast(0), Length(0) {}
    explicit BundleEntryRange(uint32_t length) : pFirst(0), pLast(0), Length(length) {}

    uint32_t GetLength() const { return Length & 0x7FFFFFFF; }

    BundleEntry* pFirst;
    BundleEntry* pLast;
    uint32_t Length;
};

class CacheEffectChain {
public:
    void UpdateBundleChain(BundleEntryRange* chain, BundleEntryRange* maskChain)
    {
        if (pEffect) {
            updateBundleChain(pEffect, chain, maskChain);
        }
    }

    CacheEffect* pEffect;

private:
    void updateBundleChain(CacheEffect* effect, BundleEntryRange* chain, BundleEntryRange* maskChain);
};

class TreeCacheRoot {
public:
    void AddToDepthUpdate(TreeCacheNode* node, uint32_t depthFlag);
};

class TreeCacheNode {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void GetPatternChain(BundleEntryRange* range, uint32_t context);
    virtual bool IsPatternChainNode();

    void AddParentToDepthUpdate()
    {
        if (pRoot && pParent) {
            pRoot->AddToDepthUpdate(pParent, 0x1000000);
        }
    }

    char pad08[0x18 - 0x08];
    TreeCacheRoot* pRoot;
    char pad20[0x30 - 0x20];
    TreeCacheNode* pParent;
    CacheEffectChain Effects;
    TreeCacheNode* pMask;
    char pad48[0x4A - 0x48];
    uint16_t Flags;
    uint32_t UpdateFlags;
    char pad50[0x70 - 0x50];
};

class TreeCacheContainer : public TreeCacheNode {
public:
    virtual void UpdateBundlePattern(uint32_t flags);
    void BuildChildPattern(BundleEntryRange* pattern, uint32_t flags);

    char Children[0x10];
    BundleEntryRange CachedChildPattern;
};

// src: PC_PDB_2019 0x142362450
void TreeCacheContainer::UpdateBundlePattern(uint32_t flags)
{
    if (!IsPatternChainNode()) {
        return;
    }

    BundleEntryRange pattern(0x80000000);
    BuildChildPattern(&pattern, flags);
    BundleEntryRange current;
    {
        uint64_t* src = reinterpret_cast<uint64_t*>(&pattern);
        uint64_t* dst = reinterpret_cast<uint64_t*>(&current);
        dst[2] = src[2];
        dst[1] = src[1];
        dst[0] = src[0];
    }

    if (Effects.pEffect && current.pFirst) {
        BundleEntryRange chain = current;
        if (pMask) {
            BundleEntryRange maskChain;
            pMask->GetPatternChain(&maskChain, 0);
            Effects.UpdateBundleChain(&chain, &maskChain);
        } else {
            Effects.UpdateBundleChain(&chain, 0);
        }
    }

    if ((Flags & 3) == 1 || (Flags & 0x40)) {
        if (CachedChildPattern.GetLength() > 8 && pattern.GetLength() > 8 &&
            CachedChildPattern.pFirst == current.pFirst && CachedChildPattern.pLast == current.pLast) {
            if (CachedChildPattern.GetLength() != pattern.GetLength()) {
                if (pParent && pParent->IsPatternChainNode() && !(pParent->UpdateFlags & 0x3000000)) {
                    AddParentToDepthUpdate();
                }
            }
        } else {
            AddParentToDepthUpdate();
        }
    }

    CachedChildPattern = current;
}

}
}
}   // namespace ns_Scaleform_Render_TreeCacheContainer_UpdateBundlePattern

// @f4 0x1423625f0
namespace ns_Scaleform_Render_TreeCacheMeshBase_UpdateBundlePattern {
struct Selection
{
    uint64_t first;
    uint64_t second;
    uint32_t count;

    Selection() throw() : first(0), second(0), count(0) {}
};

struct Options
{
    void* source;       // 0x00
    void* target;       // 0x08
    uint32_t mode;      // 0x10

    explicit Options(void* p) throw() { mode = 1; target = p; source = p; }
};

class Handler;

class Target
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09();
    virtual void Collect(Selection* out, int flags);   // 0x50
};

struct Owner
{
    char pad00[0x38];
    Handler* handler;     // 0x38
    Target* target;       // 0x40
    char pad48[0x28];
    char optionsSource[8];          // 0x70

    void Scaleform_Render_TreeCacheMeshBase_UpdateBundlePattern();
};

void Scaleform_Render_CacheEffectChain_updateBundleChain(Handler** self, Handler* handler, Options* options, Selection* selection) throw();

void Owner::Scaleform_Render_TreeCacheMeshBase_UpdateBundlePattern()
{
    if (target && handler)
    {
        Options options(optionsSource);
        Selection selection;
        target->Collect(&selection, 0);
        if (handler)
            Scaleform_Render_CacheEffectChain_updateBundleChain(&handler, handler, &options, &selection);
    }
}
}   // namespace ns_Scaleform_Render_TreeCacheMeshBase_UpdateBundlePattern

// @f4 0x142362670
namespace ns_Scaleform_Render_TreeCacheNode_UpdateBundlePattern {
// Does nothing (an empty override or callback).
void Scaleform_Render_TreeCacheNode_UpdateBundlePattern()
{
}
}   // namespace ns_Scaleform_Render_TreeCacheNode_UpdateBundlePattern

// @f4 0x142362680
namespace ns_Scaleform_Render_TreeCacheContainer_UpdateChildSubtree {
namespace Scaleform {
namespace Render {
class TreeCacheContainer;
class TreeCacheNode;
class TreeNodeArray;
namespace TreeNode {
class NodeData;
}
}
}
namespace Scaleform {
namespace Render {
class TreeCacheContainer {
public:
    virtual void UpdateChildSubtree(Scaleform::Render::TreeNode::NodeData const * pdata, unsigned short depth);
};
class TreeCacheNode {
public:
    virtual void UpdateChildSubtree(Scaleform::Render::TreeNode::NodeData const *, unsigned short);
};
class TreeNodeArray {
public:
    unsigned __int64 GetSize() const;
};
}
}

// src: PC_PDB_2019 0x142362680
void Scaleform::Render::TreeCacheContainer::UpdateChildSubtree(Scaleform::Render::TreeNode::NodeData const * pdata, unsigned short depth)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)pdata;
    uint64_t v1;
    uint64_t _Var2;
    uint8_t *v3;
    uint64_t v4;
    int64_t *v5;
    uint8_t *this_00;
    uint64_t v6;

    ((Scaleform::Render::TreeCacheNode *)((uint8_t *)self))->Scaleform::Render::TreeCacheNode::UpdateChildSubtree((Scaleform::Render::TreeNode::NodeData const *)(a1), depth);
    this_00 = (uint8_t *)(a1 + 0x90);
    v4 = *(uint64_t *)(*(int64_t *)(self + 0x78) + 8);
    v6 = 0;
    _Var2 = ((Scaleform::Render::TreeNodeArray *)(this_00))->GetSize();
    if (_Var2 != 0) {
        do {
            v3 = this_00;
            v1 = *(uint64_t *)((((uint8_t)*this_00 & 1) != 0 ? (uint8_t *)((*(uint64_t *)this_00 & 0xfffffffffffffffe) + 0x10) : v3) + v6 * 8);
            v5 = (int64_t *)(*(uint64_t *)(*(int64_t *)((v1 & 0xfffffffffffff000) + 0x28) + 0x28 + ((int64_t)((v1 - (v1 & 0xfffffffffffff000)) + -0x38) / 0x38 & 0xffffffffU) * 8) & 0xfffffffffffffffe);
            v4 = (*(uint64_t (**)(int64_t *, uint8_t *, uint64_t, uint64_t, uint16_t))(*v5 + 0x30))(v5,self,v4,v1,depth);
            v6 = v6 + 1;
            _Var2 = ((Scaleform::Render::TreeNodeArray *)(this_00))->GetSize();
        } while (v6 < _Var2);
    }
    return;
}
}   // namespace ns_Scaleform_Render_TreeCacheContainer_UpdateChildSubtree

// @f4 0x142362760
namespace ns_Scaleform_Render_TreeCacheNode_UpdateChildSubtree {
namespace Scaleform { namespace Render {

class State;
enum StateType { State_None };

class StateBag
{
public:
    const State* GetState(StateType type) const;
};

class TreeNode
{
public:
    class NodeData
    {
    public:
        uint8_t pad00[0x0a];
        uint16_t Flags;          // 0x0a
        uint8_t pad0c[0x34];
        StateBag States;         // 0x40
    };
};

class TreeCacheNode
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void UpdateChildSubtree(const TreeNode::NodeData* data, unsigned short depth);
    void updateMaskCache(const TreeNode::NodeData* data, unsigned short depth, bool);

    uint8_t pad08[0x28];
    TreeCacheNode* pParent;      // 0x30
    uint8_t pad38[0x10];
    uint16_t Depth;              // 0x48
    uint16_t Flags;              // 0x4a
};

// src: PC_PDB_2019 0x142362760
void TreeCacheNode::UpdateChildSubtree(const TreeNode::NodeData* data, unsigned short depth)
{
    unsigned old = Flags;
    unsigned flags = old ^ (((old << 1) ^ old) & 0x40);
    if (data->States.GetState((StateType)2))
        flags |= 0x80;
    if (pParent)
        flags |= pParent->Flags & 0xc0;
    if ((bool)((data->Flags >> 9) & 1))
        flags |= 0x200;
    Flags = (uint16_t)flags;
    updateMaskCache(data, depth, true);
}

}}
}   // namespace ns_Scaleform_Render_TreeCacheNode_UpdateChildSubtree

// @f4 0x142362800
namespace ns_Scaleform_Render_TreeCacheNode_UpdateInsertIntoParent {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeCacheNode.cpp, TreeCacheNode::UpdateInsertIntoParent
// src: PC_PDB_2019 0x142362800

namespace Scaleform {

typedef unsigned short UInt16;

template<class T> class ListNode
{
public:
    T* pPrev;
    T* pNext;

    void InsertNodeAfter(T* p)
    {
        p->pPrev          = pNext->pPrev;
        p->pNext          = pNext;
        pNext->pPrev      = p;
        pNext             = p;
    }
};

namespace Render {

enum StateType { State_Scale9 = 2 };

enum NodeFlags
{
    NF_MaskNode         = 0x0020,
    NF_PartOfMask       = 0x0040,
    NF_PartOfScale9     = 0x0080,
    NF_EdgeAA_Mask      = 0x000C
};

enum TreeUpdateFlags
{
    Update_InList           = 0x80000000,
    Update_Pattern          = 0x01000000
};

enum EdgeAAMode { EdgeAA_Inherit = 0 };

class State { };
class Scale9State : public State
{
public:
    static StateType GetType_Static() { return State_Scale9; }
};

class StateBag
{
public:
    const State* Scaleform_Render_StateBag_GetState(StateType type) const;
    template<class S>
    const S*     GetState() const
    {
        return static_cast<const S*>(Scaleform_Render_StateBag_GetState(S::GetType_Static()));
    }
    void* pData;
};

class TreeNode
{
public:
    class NodeData
    {
    public:
        char      pad0[0xa];
        UInt16    Flags;
        char      pad1[0x40 - 0xc];
        StateBag  States;

        bool IsMaskNode() const { return (Flags & NF_MaskNode) != 0; }
        template<class S>
        const S* GetState() const { return States.GetState<S>(); }
    };
};

class TreeCacheNode;

class TreeCacheRoot
{
public:
    char           pad[0xb8];
    TreeCacheNode* pUpdateList;

    void AddToUpdate(TreeCacheNode* pnode, unsigned flags);
};

class CacheEffectChain { public: void* p; };

class TreeCacheNode : public ListNode<TreeCacheNode>
{
public:
    TreeCacheRoot*          pRoot;
    void*                   pNode;
    void*                   pRenderer2D;
    TreeCacheNode*          pParent;
    CacheEffectChain        Effects;
private:
    TreeCacheNode*          pMask;
public:
    UInt16                  Depth;
private:
    UInt16                  Flags;
public:
    unsigned                UpdateFlags;
    TreeCacheNode*          pNextUpdate;

    unsigned    GetFlags() const { return Flags; }
    void        SetFlags(unsigned flags) { Flags = (UInt16) flags; }

    TreeCacheNode* GetMask() const { return pMask; }
    void        SetMask(TreeCacheNode* pmask)
    {
        pMask = pmask;
        SetFlags(GetFlags()|0x10);
    }
    void           SetParent(TreeCacheNode* p)  { pParent = p; }
    TreeCacheNode* GetParent() const            { return pParent; }

    virtual ~TreeCacheNode();
    virtual void    HandleChanges(unsigned changeBits) = 0;
    virtual void    UpdateChildSubtree(const TreeNode::NodeData*, UInt16 depth);
    virtual void    HandleRemoveNode();
    virtual void    UpdateTransform();
    virtual void    propagateMaskFlag(unsigned partOfMask);
    virtual void    propagateScale9Flag(unsigned partOfScale9);
    virtual void    propagateEdgeAA(EdgeAAMode parentEdgeAA);
    virtual void    propagate3DFlag(unsigned parent3D);
    virtual void    UpdateBundlePattern(unsigned flags);
    virtual bool    GetPatternChain();
    virtual bool    IsPatternChainValid() const;

    void Scaleform_Render_TreeCacheNode_RemoveFromParent();
    void UpdateInsertIntoParent(TreeCacheNode* pparent, TreeCacheNode* pinsert,
                                const TreeNode::NodeData* nodeData, UInt16 depth);
};

inline void TreeCacheRoot::AddToUpdate(TreeCacheNode* pnode, unsigned flags)
{
    if (!(pnode->UpdateFlags & Update_InList))
    {
        pnode->pNextUpdate = pUpdateList;
        pUpdateList = pnode;
        flags |= Update_InList;
    }
    pnode->UpdateFlags |= flags;
}

void TreeCacheNode::UpdateInsertIntoParent(TreeCacheNode* pparent,
                                           TreeCacheNode* pinsert,
                                           const TreeNode::NodeData* nodeData,
                                           UInt16 depth)
{
    TreeCacheNode* oldParent = GetParent();
    if ((oldParent != pparent) ||
        (pinsert && pparent->GetMask() == this) ||
        (!pinsert && pparent->GetMask() != this))
    {
        if (oldParent)
        {
            Scaleform_Render_TreeCacheNode_RemoveFromParent();
            if (oldParent->pRoot && oldParent->IsPatternChainValid())
                oldParent->pRoot->AddToUpdate(oldParent, Update_Pattern);
        }

        if (pinsert)
            pinsert->InsertNodeAfter(this);
        if (nodeData)
        {
            if (nodeData->IsMaskNode())
            {
                if (pparent->GetMask() && (pparent->GetMask() != this))
                    pparent->GetMask()->Scaleform_Render_TreeCacheNode_RemoveFromParent();
                pparent->SetMask(this);
                SetFlags(GetFlags()|NF_MaskNode);
                propagateMaskFlag(NF_PartOfMask);
            }

            unsigned s9flag = pparent->GetFlags() & NF_PartOfScale9;
            if (nodeData->GetState<Scale9State>())
                s9flag |= NF_PartOfScale9;
            propagateScale9Flag(s9flag);

            propagateEdgeAA((EdgeAAMode)(pparent->GetFlags() & NF_EdgeAA_Mask));
        }
        SetParent(pparent);
    }

    Depth = depth;
    pRoot = pparent->pRoot;

    UpdateChildSubtree(nodeData, depth + 1);
}

}}
}   // namespace ns_Scaleform_Render_TreeCacheNode_UpdateInsertIntoParent

// @f4 0x1423638c0
namespace ns_Scaleform_Render_VerifyPattern {
extern unsigned char string_2568[];
extern unsigned char string_2569[];
extern unsigned char string_2570[];
extern unsigned char string_2571[];
extern unsigned char string_2572[];
extern int BundlePatternFrameId_2;
__int64 printf_2(__int64, __int64, __int64);
__int64 printf_2(__int64, __int64, __int64, int);
__int64 printf_2(__int64, __int64, int);
__int64 printf_2(__int64, int, __int64, int);

void Scaleform_Render_VerifyPattern(__int64 obj)
{
    __int64 ptr2;
    __int64 ptr3;
    __int64 ptr4;
    __int64 ptr5;
    __int64 value2;
    __int64 ptr6;
    __int64 ptr = *(__int64*)obj;
    __int64 value = *(__int64*)((char*)obj + 8);
    unsigned int index = 0;
    if (ptr != 0) {
        do {
            ptr2 = *(__int64*)((char*)ptr + 0x38);
            ptr3 = ptr;
            if (*(__int64*)((char*)ptr2 + 0x18) == 0) {
                ptr4 = printf_2((__int64)string_2568, ptr, ptr2);
            }
            ptr5 = ptr + 8;
            value2 = 0;
            if (*(__int64*)ptr5 != value2) {
                do {
                    ptr4 = *(__int64*)((char*)ptr3 + 0x38);
                    if (*(__int64*)((char*)ptr4 + 0x18) == 0) {
                        ptr4 = printf_2((__int64)string_2569, ptr, *(__int64*)((char*)ptr + 0x38), (int)(unsigned int)value2);
                    }
                    ptr3 = *(__int64*)ptr5;
                    value2 = (unsigned int)value2 + 1;
                    ptr5 = ptr3 + 8;
                } while (*(__int64*)((char*)ptr3 + 8) != 0);
            }
            if (ptr != *(__int64*)((char*)obj + 8)) {
                if (*(__int64*)ptr == 0) {
                    printf_2((__int64)string_2570, (int)(unsigned int)BundlePatternFrameId_2, ptr, (int)index);
                    ptr6 = *(__int64*)((char*)ptr2 + 0x30);
                    ptr4 = printf_2((__int64)string_2571, ptr2, ptr6);
                    if (ptr6 != 0) {
                        do {
                            ptr4 = printf_2((__int64)string_2572, ptr6, (int)(unsigned int)*(unsigned short*)((char*)ptr6 + 0x48));
                            ptr6 = *(__int64*)((char*)ptr6 + 0x30);
                        } while (ptr6 != 0);
                    }
                }
            }
            if (ptr == value) {
                value = 0;
                ptr = 0;
            } else {
                ptr = *(__int64*)ptr;
            }
            ++index;
        } while (ptr != 0);
    }
}
}   // namespace ns_Scaleform_Render_VerifyPattern

// @f4 0x142364920
namespace ns_Scaleform_Render_TreeCacheContainer_forceUpdateImages {
struct NodeBase
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
};

struct Node : NodeBase
{
    uint8_t unknown008[8];
    Node* next;
};

struct Object
{
    uint8_t unknown000[0x68];
    Node* unknown068;
    Node* unknown070;
    Node* first;
};

void Scaleform_Render_TreeCacheContainer_forceUpdateImages(Object* object)
{
    Node* current = object->first;
    Node** endSlot = &object->unknown070;
    while (current != (Node*)(endSlot ? endSlot - 1 : nullptr))
    {
        current->unknown060();
        current = current->next;
    }
}
}   // namespace ns_Scaleform_Render_TreeCacheContainer_forceUpdateImages

// @f4 0x142364960
namespace ns_Scaleform_Render_TreeCacheNode_forceUpdateImages {
// Does nothing (an empty override or callback).
void Scaleform_Render_TreeCacheNode_forceUpdateImages()
{
}
}   // namespace ns_Scaleform_Render_TreeCacheNode_forceUpdateImages

// @f4 0x142364970
namespace ns_Scaleform_Render_DepthUpdateArrayPOD_Scaleform_Render_TreeCacheNode_grow {
class Allocator
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void* Allocate(uint64_t size, uint32_t alignment);
};

class Freer
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* block);
};

void* memcpy_2(void* dest, const void* src, size_t size);

extern Freer* Scaleform_Memory_pGlobalHeap;

struct SmallArray
{
    uint64_t* data;             // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0c
    Allocator* allocator; // 0x10
    uint64_t fill;              // 0x18
    uint64_t inlineData[4];     // 0x20

    bool Scaleform_Render_DepthUpdateArrayPOD_Scaleform_Render_TreeCacheNode_grow(uint32_t newCapacity);
};

bool SmallArray::Scaleform_Render_DepthUpdateArrayPOD_Scaleform_Render_TreeCacheNode_grow(uint32_t newCapacity)
{
    uint32_t rounded = (newCapacity + 31) & 0xffffffe0;
    uint64_t* block = (uint64_t*)allocator->Allocate((uint64_t)rounded * 8, 0);
    if (!block)
        return false;
    memcpy_2(block, data, (uint64_t)size * 8);
    uint32_t extra = rounded - size;
    for (uint32_t i = 0; i < extra; ++i)
        block[size + i] = fill;
    if (data != inlineData)
        Scaleform_Memory_pGlobalHeap->Free(data);
    data = block;
    capacity = newCapacity;
    return true;
}
}   // namespace ns_Scaleform_Render_DepthUpdateArrayPOD_Scaleform_Render_TreeCacheNode_grow

// @f4 0x142364a20
namespace ns_Scaleform_Render_FixedSizeArray_Scaleform_Render_Rect2F_grow {
void* memcpy_2(void* dst, const void* src, uint64_t n);

namespace Scaleform
{
class MemoryHeap
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void* Alloc(uint64_t size, uint64_t align, uint64_t info);
    virtual void v10();
    virtual void v11();
    virtual void Free(void* ptr);
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Render
{
struct Rect2F
{
    float x1, y1, x2, y2;
    float z[4];
};

template <class T>
class FixedSizeArray
{
protected:
    bool grow(uint64_t reserve);

    unsigned char DataReserve[1040];    // 0x000
    uint64_t Size;                      // 0x410
    uint64_t Reserve;                   // 0x418
    T* pData;                           // 0x420
};

// src: PC_PDB_2019 0x142364a20
template <class T>
bool FixedSizeArray<T>::grow(uint64_t reserve)
{
    reserve = (reserve + 31) & ~(uint64_t)31;
    T* pnew = (T*)Scaleform_Memory_pGlobalHeap->Alloc(reserve * sizeof(T), 16, 0);
    if (pnew)
    {
        memcpy_2(pnew, pData, Size * sizeof(T));
        if (pData != (T*)(((uintptr_t)DataReserve + 15) & ~(uintptr_t)15))
            Scaleform_Memory_pGlobalHeap->Free(pData);
        pData = pnew;
        Reserve = reserve;
        return true;
    }
    return false;
}

template bool FixedSizeArray<Rect2F>::grow(uint64_t);
}
}
}   // namespace ns_Scaleform_Render_FixedSizeArray_Scaleform_Render_Rect2F_grow

// @f4 0x142364ad0
namespace ns_Scaleform_Render_TreeCacheContainer_propagate3DFlag {
struct Listener;

struct Link
{
    void* prev;
    Listener* next;
};

struct Listener
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void Notify(uint32_t flags);

    Link link;

    static Listener* FromLink(Link* l)
    {
        return l ? (Listener*)((char*)l - 8) : 0;
    }
};

struct Owner
{
    char pad[0x4a];
    uint16_t flags;
    char pad2[0x70 - 0x4c];
    Link head;

    void Scaleform_Render_TreeCacheContainer_propagate3DFlag(uint32_t mask);
};

void Owner::Scaleform_Render_TreeCacheContainer_propagate3DFlag(uint32_t mask)
{
    uint32_t bit = flags & 0x200;
    if (mask == 0x200 && bit)
        return;
    mask |= bit;
    for (Listener* n = head.next; n != Listener::FromLink(&head); n = n->link.next)
        n->Notify(mask);
}
}   // namespace ns_Scaleform_Render_TreeCacheContainer_propagate3DFlag

// @f4 0x142364b40
namespace ns_Scaleform_Render_TreeCacheNode_propagate3DFlag {
// Does nothing (an empty override or callback).
void Scaleform_Render_TreeCacheNode_propagate3DFlag()
{
}
}   // namespace ns_Scaleform_Render_TreeCacheNode_propagate3DFlag

// @f4 0x142364b50
namespace ns_Scaleform_Render_TreeCacheContainer_propagateEdgeAA {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeCacheNode.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142364b50
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
template<class T, class B = T> class List
{
public:
    typedef T ValueType;
          ValueType* GetFirst()       { return (ValueType*)Root.pNext; }
    bool IsNull (const ValueType* p) const { return p == (const T*)(const B*)&Root; }
private:
    ListNode<B> Root;
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorMov
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
enum EdgeAAMode
{
    EdgeAA_Inherit = 0x0000,
    EdgeAA_On      = 0x0004,
    EdgeAA_Off     = 0x0008,
    EdgeAA_Disable = 0x000C
};
enum TreeNodeFlags
{
    NF_Visible              = 0x0001,
    NF_HasMask              = 0x0010,
    NF_MaskNode             = 0x0020,
    NF_3D                   = 0x0200,
    NF_HasFilter            = 0x0400,
    NF_HasViewMatrix3D      = 0x0800,
    NF_HasProjectionMatrix3D= 0x1000,
    NF_HasOrigScale9Parent  = 0x2000,
    NF_3DChild              = 0x4000,
    NF_EdgeAA_Inherit   = EdgeAA_Inherit,
    NF_EdgeAA_On        = EdgeAA_On,
    NF_EdgeAA_Off       = EdgeAA_Off,
    NF_EdgeAA_Disable   = EdgeAA_Disable,
    NF_EdgeAA_Mask      = 0x000C,
    NF_Culled           = 0x0002,
    NF_PartOfMask       = 0x0040,
    NF_PartOfScale9     = 0x0080,
    NF_PartOf3D         = 0x0100,
    NF_PartOfFilter     = 0x0200,
    NF_ExpandedBounds   = 0x0400,
    NF_TreeNode_Mask    = NF_Visible | NF_HasMask | NF_MaskNode | NF_3D | NF_EdgeAA_Mask | NF_HasFilter |
                          NF_HasViewMatrix3D | NF_HasProjectionMatrix3D | NF_HasOrigScale9Parent | NF_3DChild,
    NF_CacheNode_Mask   = NF_TreeNode_Mask |
                          NF_Culled | NF_PartOfMask | NF_PartOfScale9 | NF_ExpandedBounds | NF_3D |
                          NF_HasOrigScale9Parent | NF_PartOf3D | NF_PartOfFilter
};
enum TreeChangeConstants
{
    Change_Context_NewNode  = 0x80000000,
    Change_Context_Mask     = Change_Context_NewNode,
    Change_Matrix           = 0x00000001,
    Change_CxForm           = 0x00000002,
    Change_Visible          = 0x00000004,
    Change_AproxBounds      = 0x00000008,
    Change_MorphRatio       = 0x00000010,
    Change_EdgeAAMode       = 0x00000020,
    Change_IsMask           = 0x00000080,
    Change_ChildInsert      = 0x00000100,
    Change_ChildRemove      = 0x00000200,
    Change_Shape            = 0x00000400,
    Change_TextLayout       = Change_Shape,
    Change_Viewport         = 0x00001000,
    Change_3D               = 0x00002000,
    Change_Node_Mask        = 0x0000FFFF,
    Change_State_Scale9             = 0x00010000,
    Change_State_BlendMode          = 0x00020000,
    Change_State_MaskNode           = 0x00040000,
    Change_State_ViewMatrix3D       = 0x00080000,
    Change_State_ProjectionMatrix3D = 0x00100000,
    Change_State_Filter             = 0x00200000,
    Change_State_UserData           = 0x00400000,
    Change_State_Mask               = 0x00FF0000,
    Change_State_Effect_Mask= Change_State_BlendMode | Change_State_MaskNode | Change_State_Filter |
                              Change_State_ViewMatrix3D | Change_State_ProjectionMatrix3D | Change_State_UserData,
    Change_HandleChanges_Mask = Change_ChildInsert | Change_ChildRemove | Change_EdgeAAMode |
                                Change_Shape | Change_TextLayout | Change_MorphRatio | Change_3D | Change_Viewport,
    Update_Pattern          = 0x01000000,
    Update_PatternBounds    = 0x02000000,
    Update_Pattern_Mask     = 0x03000000,
    Update_InList           = 0x80000000
};
}}
namespace Scaleform { namespace Render {
class TreeCacheNode;
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
struct EntryPage;
struct SnapshotPage;
class EntryData;
class EntryChange;
class Entry
{
protected:
    friend class Snapshot;
    union {
        Entry*      pPrev;
        EntryChange*pChange;
    };
    union {
        Entry*      pNext;
        UPInt       RefCount;
    };
    EntryData*      pNative;
    TreeCacheNode*  pRenderer;
    Entry*          pParent;
    struct PropagateNode : public ListNode<PropagateNode>
    {
    };
    PropagateNode   PNode;
public:
    inline const EntryData* GetDisplayDataBase() const;
};
class EntryData
{
public:
    virtual ~EntryData();
protected:
    UInt16      Type;
public:
    UInt16      Flags;
};
class EntryRef
{
    EntryPage* pPage;
    unsigned   Index;
public:
    inline EntryRef(const Entry* pentry);
    inline EntryData*       GetDisplayData() const;
};
struct EntryPageBase : public ListNode<EntryPageBase>
{
    unsigned        UseCount;
    Snapshot*       pSnapshot;
    SnapshotPage*   pSnapshotPage;
    SnapshotPage*   pDisplaySnapshotPage;
    SnapshotPage*   pTempPage;
};
enum {
    EntryPageAllocAlign = 0x1000,
    EntryPageAllocSize  = 0x1000 - sizeof(void*),
    PageEntryCount      = (EntryPageAllocSize - sizeof(EntryPageBase)) / sizeof(Entry)
};
struct EntryPage : public EntryPageBase
{
    Entry           Entries[PageEntryCount];
};
struct SnapshotPage : public ListNode<SnapshotPage>
{
    EntryPage*      pEntryPage;
    SnapshotPage*   pOlderSnapshotPage;
    SnapshotPage*   pNewerSnapshotPage;
    EntryData*      pData[PageEntryCount];
    EntryData*      GetCleanData(unsigned index)        { return (EntryData*)(((UPInt)pData[index]) & ~(UPInt)1); }
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
    typedef ContextImpl::EntryData      EntryData;
};
const EntryData* Entry::GetDisplayDataBase() const
{
    return EntryRef(this).GetDisplayData();
}
EntryRef::EntryRef(const Entry* pentry)
{
    pPage = (EntryPage*)( ((UPInt)pentry) & ~(UPInt)(EntryPageAllocAlign-1) );
    Index = unsigned(pentry - &pPage->Entries[0]);
}
EntryData* EntryRef::GetDisplayData() const
{
    return pPage->pDisplaySnapshotPage->GetCleanData(Index);
}
}}}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
}}
namespace Scaleform { namespace Render {
class StateData
{
};
class State : public StateData
{
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix4x4Data
{
};
template <typename T>
class Matrix4x4 : public Matrix4x4Data<T>
{
};
typedef Matrix4x4<float>    Matrix4F;
}}
namespace Scaleform { namespace Render {
class ViewMatrix3DState : public State
{
};
class ProjectionMatrix3DState : public State
{
};
}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
public:
    class NodeData : public Context::EntryData
    {
    public:
        unsigned GetFlags() const   { return Flags; }
        EdgeAAMode GetEdgeAAMode() const          { return (EdgeAAMode)(GetFlags() & NF_EdgeAA_Mask); }
    };
      inline const NodeData* GetDisplayData() const { return (const NodeData*)Entry::GetDisplayDataBase(); }
};
}}
namespace Scaleform { namespace Render {
class Renderer2DImpl;
}}
namespace Scaleform { namespace Render {
class TreeCacheRoot;
}}
namespace Scaleform { namespace Render {
class CacheEffectChain
{
};
}}
namespace Scaleform { namespace Render {
enum TransformFlags
{
    TF_None             = 0,
    TF_Matrix           = Change_Matrix,
    TF_Cxform           = Change_CxForm,
    TF_NeedCull         = 0x00000010,
    TF_CullCxform       = 0x00000020,
    TF_Has2D            = 0x00000040,
    TF_Has3D            = 0x00000080,
    TF_ParentCacheable  = 0x00000100,
    TF_ForceRecache     = 0x00000200,
    TF_ParentLayerBlend = 0x00000400,
    TF_Matrix_Cxform   = TF_Matrix | TF_Cxform,
    TF_Matrix_NeedCull = TF_Matrix | TF_NeedCull,
    TF_Cxform_NeedCull = TF_Cxform | TF_NeedCull,
    TF_Matrix_Cxform_NeedCull = TF_Matrix_Cxform | TF_NeedCull,
    TF_NeedCull_CullCxform = TF_NeedCull | TF_CullCxform,
    TF_Matrix_Cxform_CullCxform   = TF_Matrix | TF_Cxform | TF_CullCxform,
    TF_Matrix_NeedCull_CullCxform = TF_Matrix | TF_NeedCull | TF_CullCxform,
    TF_Cxform_NeedCull_CullCxform = TF_Cxform | TF_NeedCull | TF_CullCxform,
    TF_Matrix_Cxform_NeedCull_CullCxform = TF_Matrix_Cxform | TF_NeedCull | TF_CullCxform
};
struct TransformArgs
{
};
class TreeCacheNode : public ListNode<TreeCacheNode>,
                      public NewOverrideBase<StatRender_TreeCache_Mem>
{
public:
    TreeCacheRoot*          pRoot;
    TreeNode*               pNode;
    Renderer2DImpl*         pRenderer2D;
    TreeCacheNode*          pParent;
    CacheEffectChain        Effects;
private:
    TreeCacheNode*          pMask;
public:
    UInt16                  Depth;
private:
    UInt16                  Flags;
public:
    TreeCacheNode*          pNextUpdate;
    RectF                   SortParentBounds;
public:
    virtual ~TreeCacheNode();
    unsigned    GetFlags() const { return Flags; }
    inline void  ApplyFlags(unsigned clearMask, unsigned setMask)
    {
        Flags = (UInt16) ((Flags & ~clearMask) | setMask);
    }
    static EdgeAAMode CalcEdgeAAMode(const TreeNode::NodeData* node, EdgeAAMode parentMode = EdgeAA_On)
    {
        if (parentMode == EdgeAA_Disable)
            return EdgeAA_Disable;
        EdgeAAMode nodeMode = node->GetEdgeAAMode();
        return (nodeMode == EdgeAA_Inherit) ? parentMode : nodeMode;
    }
    typedef TreeNode::NodeData NodeData;
    inline TreeNode*       GetNode() const     { return pNode; }
    inline const NodeData* GetNodeData() const { return GetNode()->GetDisplayData(); }
    virtual void    HandleChanges(unsigned changeBits) = 0;
    virtual void    UpdateChildSubtree(const TreeNode::NodeData*, UInt16 depth);
    virtual void    HandleRemoveNode();
    virtual void    UpdateTransform(const TreeNode::NodeData* pdata,
                                    const TransformArgs& t, TransformFlags flags) = 0;
    virtual void    propagateMaskFlag(unsigned partOfMask);
    virtual void    propagateScale9Flag(unsigned partOfScale9);
    virtual void    propagateEdgeAA(EdgeAAMode parentEdgeAA);
};
class TreeCacheContainer : public TreeCacheNode
{
public:
    List<TreeCacheNode> Children;
    virtual void    propagateEdgeAA(EdgeAAMode parentEdgeAA);
};
template<class C>
class FixedSizeArray
{
};
struct Rect2F
{
};
}}
namespace Scaleform { namespace Render {
void TreeCacheContainer::propagateEdgeAA(EdgeAAMode parentEdgeAA)
{
    EdgeAAMode edgeAA = TreeCacheNode::CalcEdgeAAMode(GetNodeData(), parentEdgeAA);
    if ((GetFlags() & NF_EdgeAA_Mask) == (unsigned)edgeAA)
        return;
    ApplyFlags(NF_EdgeAA_Mask, edgeAA);
    TreeCacheNode* child = Children.GetFirst();
    while(!Children.IsNull(child))
    {
        child->propagateEdgeAA(edgeAA);
        child = child->pNext;
    }
}
}}
}   // namespace ns_Scaleform_Render_TreeCacheContainer_propagateEdgeAA

// @f4 0x142364c20
namespace ns_Scaleform_Render_TreeCacheNode_propagateEdgeAA {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeCacheNode.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142364c20
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorMov
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
enum EdgeAAMode
{
    EdgeAA_Inherit = 0x0000,
    EdgeAA_On      = 0x0004,
    EdgeAA_Off     = 0x0008,
    EdgeAA_Disable = 0x000C
};
enum TreeNodeFlags
{
    NF_Visible              = 0x0001,
    NF_HasMask              = 0x0010,
    NF_MaskNode             = 0x0020,
    NF_3D                   = 0x0200,
    NF_HasFilter            = 0x0400,
    NF_HasViewMatrix3D      = 0x0800,
    NF_HasProjectionMatrix3D= 0x1000,
    NF_HasOrigScale9Parent  = 0x2000,
    NF_3DChild              = 0x4000,
    NF_EdgeAA_Inherit   = EdgeAA_Inherit,
    NF_EdgeAA_On        = EdgeAA_On,
    NF_EdgeAA_Off       = EdgeAA_Off,
    NF_EdgeAA_Disable   = EdgeAA_Disable,
    NF_EdgeAA_Mask      = 0x000C,
    NF_Culled           = 0x0002,
    NF_PartOfMask       = 0x0040,
    NF_PartOfScale9     = 0x0080,
    NF_PartOf3D         = 0x0100,
    NF_PartOfFilter     = 0x0200,
    NF_ExpandedBounds   = 0x0400,
    NF_TreeNode_Mask    = NF_Visible | NF_HasMask | NF_MaskNode | NF_3D | NF_EdgeAA_Mask | NF_HasFilter |
                          NF_HasViewMatrix3D | NF_HasProjectionMatrix3D | NF_HasOrigScale9Parent | NF_3DChild,
    NF_CacheNode_Mask   = NF_TreeNode_Mask |
                          NF_Culled | NF_PartOfMask | NF_PartOfScale9 | NF_ExpandedBounds | NF_3D |
                          NF_HasOrigScale9Parent | NF_PartOf3D | NF_PartOfFilter
};
}}
namespace Scaleform { namespace Render {
class TreeCacheNode;
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
struct EntryPage;
struct SnapshotPage;
class EntryData;
class EntryChange;
class Entry
{
protected:
    friend class Snapshot;
    union {
        Entry*      pPrev;
        EntryChange*pChange;
    };
    union {
        Entry*      pNext;
        UPInt       RefCount;
    };
    EntryData*      pNative;
    TreeCacheNode*  pRenderer;
    Entry*          pParent;
    struct PropagateNode : public ListNode<PropagateNode>
    {
    };
    PropagateNode   PNode;
public:
    inline const EntryData* GetDisplayDataBase() const;
};
class EntryData
{
public:
    virtual ~EntryData();
protected:
    UInt16      Type;
public:
    UInt16      Flags;
};
class EntryRef
{
    EntryPage* pPage;
    unsigned   Index;
public:
    inline EntryRef(const Entry* pentry);
    inline EntryData*       GetDisplayData() const;
};
struct EntryPageBase : public ListNode<EntryPageBase>
{
    unsigned        UseCount;
    Snapshot*       pSnapshot;
    SnapshotPage*   pSnapshotPage;
    SnapshotPage*   pDisplaySnapshotPage;
    SnapshotPage*   pTempPage;
};
enum {
    EntryPageAllocAlign = 0x1000,
    EntryPageAllocSize  = 0x1000 - sizeof(void*),
    PageEntryCount      = (EntryPageAllocSize - sizeof(EntryPageBase)) / sizeof(Entry)
};
struct EntryPage : public EntryPageBase
{
    Entry           Entries[PageEntryCount];
};
struct SnapshotPage : public ListNode<SnapshotPage>
{
    EntryPage*      pEntryPage;
    SnapshotPage*   pOlderSnapshotPage;
    SnapshotPage*   pNewerSnapshotPage;
    EntryData*      pData[PageEntryCount];
    EntryData*      GetCleanData(unsigned index)        { return (EntryData*)(((UPInt)pData[index]) & ~(UPInt)1); }
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
    typedef ContextImpl::EntryData      EntryData;
};
const EntryData* Entry::GetDisplayDataBase() const
{
    return EntryRef(this).GetDisplayData();
}
EntryRef::EntryRef(const Entry* pentry)
{
    pPage = (EntryPage*)( ((UPInt)pentry) & ~(UPInt)(EntryPageAllocAlign-1) );
    Index = unsigned(pentry - &pPage->Entries[0]);
}
EntryData* EntryRef::GetDisplayData() const
{
    return pPage->pDisplaySnapshotPage->GetCleanData(Index);
}
}}}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
}}
namespace Scaleform { namespace Render {
class StateData
{
};
class State : public StateData
{
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix4x4Data
{
};
template <typename T>
class Matrix4x4 : public Matrix4x4Data<T>
{
};
}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
public:
    class NodeData : public Context::EntryData
    {
    public:
        unsigned GetFlags() const   { return Flags; }
        EdgeAAMode GetEdgeAAMode() const          { return (EdgeAAMode)(GetFlags() & NF_EdgeAA_Mask); }
    };
      inline const NodeData* GetDisplayData() const { return (const NodeData*)Entry::GetDisplayDataBase(); }
};
}}
namespace Scaleform { namespace Render {
class Renderer2DImpl;
}}
namespace Scaleform { namespace Render {
class TreeCacheRoot;
}}
namespace Scaleform { namespace Render {
class CacheEffectChain
{
};
}}
namespace Scaleform { namespace Render {
class TreeCacheNode : public ListNode<TreeCacheNode>,
                      public NewOverrideBase<StatRender_TreeCache_Mem>
{
public:
    TreeCacheRoot*          pRoot;
    TreeNode*               pNode;
    Renderer2DImpl*         pRenderer2D;
    TreeCacheNode*          pParent;
    CacheEffectChain        Effects;
private:
    TreeCacheNode*          pMask;
public:
    UInt16                  Depth;
private:
    UInt16                  Flags;
public:
    inline void  ApplyFlags(unsigned clearMask, unsigned setMask)
    {
        Flags = (UInt16) ((Flags & ~clearMask) | setMask);
    }
    static EdgeAAMode CalcEdgeAAMode(const TreeNode::NodeData* node, EdgeAAMode parentMode = EdgeAA_On)
    {
        if (parentMode == EdgeAA_Disable)
            return EdgeAA_Disable;
        EdgeAAMode nodeMode = node->GetEdgeAAMode();
        return (nodeMode == EdgeAA_Inherit) ? parentMode : nodeMode;
    }
    typedef TreeNode::NodeData NodeData;
    inline TreeNode*       GetNode() const     { return pNode; }
    inline const NodeData* GetNodeData() const { return GetNode()->GetDisplayData(); }
    virtual void    propagateEdgeAA(EdgeAAMode parentEdgeAA);
};
}}
namespace Scaleform { namespace Render {
void TreeCacheNode::propagateEdgeAA(EdgeAAMode parentEdgeAA)
{
    EdgeAAMode edgeAA = TreeCacheNode::CalcEdgeAAMode(GetNodeData(), parentEdgeAA);
    ApplyFlags(NF_EdgeAA_Mask, edgeAA);
}
}}
}   // namespace ns_Scaleform_Render_TreeCacheNode_propagateEdgeAA

// @f4 0x142364ca0
namespace ns_Scaleform_Render_TreeCacheContainer_propagateMaskFlag {
namespace Scaleform {
namespace Render {

class TreeCacheNode;

struct ListLink {
    void* reserved;
    TreeCacheNode* next;
};

struct ShiftBits { unsigned char bits : 8; };

class TreeCacheNodeBase {
public:
    virtual void slot0() {}
    virtual void slot1() {}
    virtual void slot2() {}
    virtual void slot3() {}
    virtual void slot4() {}
    virtual void propagateMaskFlag(unsigned int partOfMask) {}
};

class TreeCacheNode : public TreeCacheNodeBase, public ListLink {
public:
    unsigned char pad[0x32];
    unsigned short Mask;               // +0x4a
    unsigned char pad2[4];
};

// Singly-linked list whose end iterator is the sentinel base downcast to a node.
struct ChildList {
    ListLink head;

    TreeCacheNode* begin() const { return static_cast<TreeCacheNode*>(head.next); }
    TreeCacheNode* end() const { return static_cast<TreeCacheNode*>(const_cast<ListLink*>(&head)); }
};

class TreeCacheContainer : public TreeCacheNode {
public:
    unsigned char pad3[0x20];
    ChildList Children;
    unsigned char pad4[0x10];

    void propagateMaskFlag(unsigned int partOfMask); // src: PC_PDB_2019 0x142364ca0
};

void TreeCacheContainer::propagateMaskFlag(unsigned int partOfMask) // src: PC_PDB_2019 0x142364ca0
{
    TreeCacheNode* node = Children.begin();
    Mask = static_cast<unsigned short>((Mask & ~0x40) | partOfMask);
    unsigned int savedMask = partOfMask;

    while (node != Children.end())
    {
        unsigned int low = *reinterpret_cast<unsigned char*>(&node->Mask);
        ShiftBits w;
        w.bits = low >> 5;
        if (!(w.bits & 1))
            node->propagateMaskFlag(savedMask);
        node = static_cast<TreeCacheNode*>(node->next);
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_TreeCacheContainer_propagateMaskFlag

// @f4 0x142364d10
namespace ns_Scaleform_Render_TreeCacheNode_propagateMaskFlag {
// The object holding the flags word at +0x4a.  src: reasoned name
struct FlagsObject {
    char pad00[0x4a];
    uint16_t flags;   // +0x4a
};

// Replaces the low flag bits while keeping the rest.
void Scaleform_Render_TreeCacheNode_propagateMaskFlag(FlagsObject* self, uint16_t value)
{
    self->flags = (self->flags & 0xffbf) | value;
}
}   // namespace ns_Scaleform_Render_TreeCacheNode_propagateMaskFlag

// @f4 0x142364d20
namespace ns_Scaleform_Render_TreeCacheContainer_propagateScale9Flag {
namespace Scaleform {
typedef unsigned __int64 UPInt;
typedef unsigned short UInt16;

// src: PC_PDB_2019 (class name).  An intrusive list node: previous and next.
template <class T>
struct ListNode {
    T* pPrev;
    T* pNext;
};

// src: PC_PDB_2019 (class name).  The list keeps a sentinel root; an element is "null" when it is the root.
template <class T, class B = T>
class List {
public:
    T* GetFirst() const { return Root.pNext; }
    bool IsNull(const T* p) const { return p == toElement(&Root); }
    static T* GetNext(const T* p) { return p->pNext; }

private:
    static T* toElement(const ListNode<B>* p) { return static_cast<T*>(static_cast<B*>(const_cast<ListNode<B>*>(p))); }
    ListNode<B> Root;
};

namespace Render {

    enum StateType {
        State_Scale9 = 2
    };

    class State;

    // src: PC_PDB_2019 (class name; GetState is bound in the shared symbol map)
    class StateBag {
    public:
        const State* GetState(StateType type) const;
    };

    // A node's render data.  Reasoned layout: its state bag.
    struct NodeData {
        char Unknown00[0x40];
        StateBag States;   // +0x40
    };

    // The table a page of entries reads its data from: one tagged pointer per entry.  Reasoned layout.
    struct EntryTable {
        char Unknown00[0x28];
        UPInt Data[1];   // +0x28
    };

    struct Entry;

    // Entries live in 4 KB pages; the page header names its table.  Reasoned layout.
    struct EntryPage {
        enum { PageSize = 0x1000 };

        char Unknown00[0x28];
        EntryTable* pTable;   // +0x28
        char Unknown30[0x08];
    };

    // src: PC_PDB_2019 (class name).  A 0x38-byte tree entry.
    struct Entry {
        char Unknown00[0x38];

        EntryPage* GetPage() const { return reinterpret_cast<EntryPage*>(reinterpret_cast<UPInt>(this) & ~(UPInt)(EntryPage::PageSize - 1)); }
        unsigned GetIndex() const
        {
            const Entry* pFirst = reinterpret_cast<const Entry*>(GetPage() + 1);
            return (unsigned)(this - pFirst);
        }
        const NodeData* GetReadOnlyData() const
        {
            return reinterpret_cast<const NodeData*>(GetPage()->pTable->Data[GetIndex()] & ~(UPInt)1);
        }
    };

    // src: PC_PDB_2019 (class and member names).  Reasoned layout.
    class TreeCacheNode : public ListNode<TreeCacheNode> {
    public:
        enum {
            NF_PartOfScale9 = 0x80
        };

        virtual void VirtualFunction00();
        virtual void VirtualFunction01();
        virtual void VirtualFunction02();
        virtual void VirtualFunction03();
        virtual void VirtualFunction04();
        virtual void VirtualFunction05();
        virtual void propagateScale9Flag(unsigned partOfScale9);

        char Unknown18[0x08];
        const Entry* pNode;   // +0x20
        char Unknown28[0x22];
        UInt16 Flags;         // +0x4a
    };

    // src: PC_PDB_2019 (class name and member names)
    class TreeCacheContainer : public TreeCacheNode {
    public:
        virtual void propagateScale9Flag(unsigned partOfScale9);

        char Unknown50[0x20];
        List<TreeCacheNode> Children;   // +0x70
    };

    // src: PC_PDB_2019 0x142364d20
    void TreeCacheContainer::propagateScale9Flag(unsigned partOfScale9)
    {
        if (pNode->GetReadOnlyData()->States.GetState(State_Scale9)) {
            partOfScale9 |= NF_PartOfScale9;
        }
        if ((Flags & NF_PartOfScale9) != partOfScale9) {
            Flags = (UInt16)((Flags & ~NF_PartOfScale9) | partOfScale9);
            for (TreeCacheNode* pChild = Children.GetFirst(); !Children.IsNull(pChild); pChild = List<TreeCacheNode>::GetNext(pChild)) {
                pChild->propagateScale9Flag(partOfScale9);
            }
        }
    }

}  // namespace Render
}  // namespace Scaleform
}   // namespace ns_Scaleform_Render_TreeCacheContainer_propagateScale9Flag

// @f4 0x142364df0
namespace ns_Scaleform_Render_TreeCacheNode_propagateScale9Flag {
struct ChunkTable
{
    uint8_t unk00[0x28];
    uintptr_t slots[1];
};

struct HeapRegion
{
    uint8_t unk00[0x28];
    ChunkTable* table;
};

struct State
{
    uint8_t unk00[0x20];
    void* chunk;
    uint8_t unk28[0x22];
    uint16_t flags;
};

void* Scaleform_Render_StateBag_GetState(uintptr_t ptr, uint32_t arg);

void Scaleform_Render_TreeCacheNode_propagateScale9Flag(State* state, uint32_t flags)
{
    uintptr_t address = (uintptr_t)state->chunk;
    HeapRegion* region = (HeapRegion*)(address & 0xfffffffffffff000ULL);
    int64_t offset = (int64_t)(address - (uintptr_t)region - 0x38);
    int64_t index = offset / 56;
    uintptr_t slot = region->table->slots[(uint32_t)index];
    uintptr_t ptr = (slot & ~(uintptr_t)1) + 0x40;
    if (Scaleform_Render_StateBag_GetState(ptr, 2) != 0)
        flags |= 0x80;
    state->flags &= 0xff7f;
    state->flags |= flags;
}
}   // namespace ns_Scaleform_Render_TreeCacheNode_propagateScale9Flag

// @f4 0x1423656a0
namespace ns_Scaleform_Render_TreeCacheNode_updateEffectChain {
namespace Scaleform { namespace Render {

class BundleEntry;
class CacheEffect;

class BundleEntryRange
{
public:
    BundleEntryRange() : pFirst(0), pLast(0), Length(0) {}

    BundleEntry* pFirst;
    BundleEntry* pLast;
    uint32_t Length;
};

class TreeCacheNode;

class CacheEffectChain
{
    friend class TreeCacheNode;
    void updateBundleChain(CacheEffect* effect, BundleEntryRange* contentChain, BundleEntryRange* maskChain);

public:
    CacheEffect* pFirst;
};

class TreeCacheNode
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void updateMaskPattern(BundleEntryRange* range, void* unused);   // 0x50

    void updateEffectChain(BundleEntryRange* contentChain);

    char pad08[0x38 - 0x08];
    CacheEffectChain Effects;   // 0x38
    TreeCacheNode* pMask;       // 0x40
};

// src: PC_PDB_2019 0x1423656a0
void TreeCacheNode::updateEffectChain(BundleEntryRange* contentChain)
{
    if (pMask)
    {
        BundleEntryRange maskPattern;
        pMask->updateMaskPattern(&maskPattern, 0);
        if (Effects.pFirst)
            Effects.updateBundleChain(Effects.pFirst, contentChain, &maskPattern);
    }
    else
    {
        if (Effects.pFirst)
            Effects.updateBundleChain(Effects.pFirst, contentChain, 0);
    }
}

}}
}   // namespace ns_Scaleform_Render_TreeCacheNode_updateEffectChain

// @f4 0x1423658c0
namespace ns_Scaleform_Render_TreeCacheNode_updateMaskCache {
// src: PC_PDB_2019 0x1423658c0
// Scaleform::Render::TreeCacheNode::updateMaskCache

namespace Scaleform {
namespace Render {

class TreeNode;
class TreeCacheNode;

enum StateType
{
    State_MaskNode = 4
};

class State
{
public:
    const void* pInterface;
    void* pData;
};

class StateBag
{
public:
    const State* GetState(StateType type) const;

    void* pData;
    uint64_t count;
};

struct EntryTable
{
    uint8_t header[0x28];
    uintptr_t entries[1];
};

class TreeNode
{
public:
    class NodeData
    {
    public:
        virtual ~NodeData();
        virtual void Unused08();
        virtual void Unused10();
        virtual void Unused18();
        virtual void Unused20();
        virtual void Unused28();
        virtual void updateCache(TreeCacheNode* parent, TreeCacheNode* insert, TreeNode* node, uint16_t depth) const;

        uint16_t type;
        uint16_t flags;
        uint32_t padding0C;
        float matrix[12];
        StateBag states;

        bool HasMask() const { return (static_cast<uint8_t>(flags >> 4) & 1) != 0; }
    };

    struct EntryPage
    {
        uint8_t header[0x28];
        EntryTable* table;
        uint64_t reserved30;
        TreeNode* firstEntry;
    };

    const NodeData* GetDisplayData() const
    {
        const EntryPage* page = reinterpret_cast<const EntryPage*>(reinterpret_cast<uintptr_t>(this) & ~static_cast<uintptr_t>(0xfff));
        const TreeNode* entries = reinterpret_cast<const TreeNode*>(&page->firstEntry);
        const unsigned index = static_cast<unsigned>(this - entries);
        return reinterpret_cast<const NodeData*>(page->table->entries[index] & ~static_cast<uintptr_t>(1));
    }

    void* pNative;
    void* pParentNode;
    void* pNextNode;
    TreeCacheNode* pRenderCache;
    uint64_t reserved20;
    uint64_t reserved28;
    uint64_t reserved30;
};

class TreeCacheRoot;

class TreeCacheNode
{
public:
    virtual ~TreeCacheNode();
    virtual void Unused08();
    virtual void Unused10();
    virtual void Unused18();
    virtual void Unused20();
    virtual void Unused28();
    virtual void Unused30();
    virtual void Unused38();
    virtual void Unused40();
    virtual void Unused48();
    virtual void Unused50();
    virtual bool IsPatternChainValid() const;

    void RemoveFromParent();
    void updateMaskCache(const TreeNode::NodeData* data, uint16_t depth, bool updateSubtree);

    TreeCacheNode* pPrev;
    TreeCacheNode* pNext;
    TreeCacheRoot* pRoot;
    TreeNode* pNode;
    void* pRenderer2D;
    TreeCacheNode* pParent;
    void* Effects;
    TreeCacheNode* pMask;
    uint16_t Depth;
    uint16_t Flags;
    uint32_t UpdateFlags;
    TreeCacheNode* pNextUpdate;
};

class TreeCacheRoot
{
public:
    void AddToUpdate(TreeCacheNode* node, uint32_t changeBits)
    {
        if (!(node->UpdateFlags & 0x80000000))
        {
            node->pNextUpdate = pUpdateList;
            pUpdateList = node;
            changeBits |= 0x80000000;
        }
        node->UpdateFlags |= changeBits;
    }

    uint8_t nodeState[0xb8];
    TreeCacheNode* pUpdateList;
};

} // namespace Render
} // namespace Scaleform

extern Scaleform::Render::TreeCacheNode* TCN_This;
extern const Scaleform::Render::TreeNode::NodeData* TCN_ThisData;
extern Scaleform::Render::TreeNode* TCN_ChildNode;

namespace Scaleform {
namespace Render {

void TreeCacheNode::updateMaskCache(const TreeNode::NodeData* data, uint16_t depth, bool updateSubtree)
{
    TCN_This = this;
    TCN_ThisData = data;
    if (data->HasMask())
    {
        const State* maskState = data->states.GetState(State_MaskNode);
        TreeNode* maskNode = static_cast<TreeNode*>(maskState->pData);
        TCN_ChildNode = maskNode;
        if (updateSubtree)
        {
            maskNode->GetDisplayData()->updateCache(this, 0, maskNode, depth);
            return;
        }
        if (maskNode->pRenderCache == pMask && pMask)
            return;
        maskNode->GetDisplayData()->updateCache(this, 0, maskNode, depth);
    }
    else
    {
        if (!pMask)
            return;
        pMask->RemoveFromParent();
    }
    if (pRoot && IsPatternChainValid())
        pRoot->AddToUpdate(this, 0x1000000);
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_TreeCacheNode_updateMaskCache

// @f4 0x142365a40
namespace ns_Scaleform_Render_TreeCacheNode_updateMaskTransform {
struct Matrix2F {
    float m[2][4];

    void Scaleform_Render_Matrix2x4_float_Prepend(const Matrix2F& other);
};

struct Matrix3F {
    float m[3][4];

    void Scaleform_Render_Matrix3x4_float_Prepend_Scaleform_Render_Matrix3x4_float(const Matrix3F& other);
};

struct NodeData {
    uint64_t unk00;
    uint64_t unk08;
    union {
        Matrix2F m2;
        Matrix3F m3;
    };  // +0x10
};

struct NodeDataTable {
    uint8_t unk00[0x28];
    uintptr_t data[1];  // +0x28, tagged NodeData pointers
};

struct PageEntry {
    uint8_t unk00[0x38];
};

// Entries live in 4 KB pages; the page header points at the table holding each entry's data.
struct EntryPage {
    uint8_t unk00[0x28];
    NodeDataTable* table;  // +0x28
    uint64_t unk30;
    PageEntry entries[1];  // +0x38
};

struct RenderState {
    uint8_t unk00[0x10];
    Matrix3F matrix3D;  // +0x10
    uint8_t unk40[0x60];
    Matrix2F matrix2D;  // +0xa0
};

struct TreeNode {
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Draw(NodeData* data, RenderState* state, uint32_t flags);

    uint8_t unk08[0x18];
    PageEntry* entry;  // +0x20

    NodeData* GetData() const {
        EntryPage* page = reinterpret_cast<EntryPage*>(reinterpret_cast<uintptr_t>(entry) & ~static_cast<uintptr_t>(0xfff));
        uint32_t index = static_cast<uint32_t>(entry - page->entries);
        return reinterpret_cast<NodeData*>(page->table->data[index] & ~static_cast<uintptr_t>(1));
    }
};

struct NodeOwner {
    uint8_t unk00[0x40];
    TreeNode* node;  // +0x40

    void Scaleform_Render_TreeCacheNode_updateMaskTransform(RenderState* state, uint32_t flags);
};

void NodeOwner::Scaleform_Render_TreeCacheNode_updateMaskTransform(RenderState* state, uint32_t flags) {
    if (node) {
        NodeData* data = node->GetData();
        if ((flags & 0x80) == 0)
            state->matrix2D.Scaleform_Render_Matrix2x4_float_Prepend(data->m2);
        else
            state->matrix3D.Scaleform_Render_Matrix3x4_float_Prepend_Scaleform_Render_Matrix3x4_float(data->m3);
        node->Draw(data, state, flags);
    }
}
}   // namespace ns_Scaleform_Render_TreeCacheNode_updateMaskTransform

// @f4 0x142b31730
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_Render_TreeCacheNode {
struct Matrix3x4
{
    float rows[3][4];
};

extern Matrix3x4 Scaleform_Render_Matrix3x4_float_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.rows[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_Render_TreeCacheNode

// @f4 0x142b31770
namespace ns_init_Scaleform_Render_Matrix4x4_float_Identity_Render_TreeCacheNode {
struct Matrix {
    float m[4][4];
};
extern Matrix Scaleform_Render_Matrix4x4_float_Identity;

// Sets the global matrix at 0x1465819b0 to the identity.
void init_Scaleform_Render_Matrix4x4_float_Identity_Render_TreeCacheNode()
{
    memset(&Scaleform_Render_Matrix4x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix4x4_float_Identity));
    Scaleform_Render_Matrix4x4_float_Identity.m[0][0] = 1.0f;
    Scaleform_Render_Matrix4x4_float_Identity.m[1][1] = 1.0f;
    Scaleform_Render_Matrix4x4_float_Identity.m[2][2] = 1.0f;
    Scaleform_Render_Matrix4x4_float_Identity.m[3][3] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix4x4_float_Identity_Render_TreeCacheNode
