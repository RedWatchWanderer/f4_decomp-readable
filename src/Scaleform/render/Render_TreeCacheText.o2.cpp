// Functions of Scaleform/render/Render_TreeCacheText in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142458340
namespace ns_Scaleform_Render_TreeCacheText_forceUpdateImages {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1(unsigned int);
};

void Scaleform_Render_TreeCacheText_forceUpdateImages(Object* apThis)
{
	apThis->V1(0x400);
}
}   // namespace ns_Scaleform_Render_TreeCacheText_forceUpdateImages

// @f4 0x142458350
namespace ns_Scaleform_Render_TreeCacheText_getMatrix4F {
namespace Scaleform {
namespace Render {
template <class T> class Matrix3x4 {
    T values[3][4];
};

template <class T> class Matrix4x4 {
public:
    void MultiplyMatrix(const Matrix4x4<T>& left, const Matrix3x4<T>& right);
};
}
}

extern "C" const Scaleform::Render::Matrix3x4<float> Scaleform_Render_Matrix3x4_float_Identity;

struct MatrixLayout {
    unsigned char matrixOffset;
    unsigned char colorTransformOffset;
    unsigned char textureMatrixOffset;
    unsigned char userDataOffset;
    unsigned char size;
};

extern "C" const MatrixLayout Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable_0_Offsets_4[];

namespace Scaleform {
namespace Render {
struct MatrixData {
    unsigned char header[14];
    union {
        unsigned short packedFormat;
        struct {
            unsigned char poolFlags;
            unsigned char format;
        } fields;
    };

    enum {
        OptionalDataMask = 0xF,
        Matrix3DFlag = 0x10,
        OffsetUnit = 16
    };

    const Matrix3x4<float>& GetMatrix() const
    {
        if ((static_cast<unsigned char>(packedFormat >> 8) & Matrix3DFlag) == 0)
            return Scaleform_Render_Matrix3x4_float_Identity;
        const unsigned char* elements = reinterpret_cast<const unsigned char*>(this + 1);
        return *reinterpret_cast<const Matrix3x4<float>*>(
            elements + Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable_0_Offsets_4[fields.format & OptionalDataMask].matrixOffset * OffsetUnit);
    }
};

struct MatrixHandle {
    const MatrixData* data;
};

class TreeCacheText {
    unsigned char cacheNodeState[0xB0];
    const MatrixHandle* matrix;

protected:
    void getMatrix4F(Matrix4x4<float>* result, const Matrix4x4<float>& view) const;
};

// src: reasoned; combines the view with the cached matrix or the identity transform.
void TreeCacheText::getMatrix4F(Matrix4x4<float>* result, const Matrix4x4<float>& view) const
{
    result->MultiplyMatrix(view, matrix->data->GetMatrix());
}
}
}
}   // namespace ns_Scaleform_Render_TreeCacheText_getMatrix4F

// @f4 0x1424584c0
namespace ns_Scaleform_Render_TreeCacheText_propagateEdgeAA {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeCacheText.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1424584c0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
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
class AllocatorBaseDH
{
};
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
class RefCountNTSImpl : public RefCountNTSImplCore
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
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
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
class Point
{
};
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
    class Matrix3x4Data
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
namespace MatrixPoolImpl {
    class HMatrix;
}
    using MatrixPoolImpl::HMatrix;
}}
namespace Scaleform { namespace Render { namespace MatrixPoolImpl {
class HMatrixConstants
{
};
class HMatrix : public HMatrixConstants
{
};
}}}
namespace Scaleform { namespace Render {
class Renderer2DImpl;
class MeshProvider
{
};
}}
namespace Scaleform { namespace Render {
class TextMeshProvider : public ListNode<TextMeshProvider>, public MeshProvider
{
public:
    void Clear();
private:
    RectF                ClipBox;
};
}}
namespace Scaleform { namespace Render {
class TreeCacheRoot;
typedef void* SortKeyData;
struct SortKeyInterface
{
};
class SortKey
{
protected:
    SortKeyInterface* pImpl;
    SortKeyData       Data;
};
class BundleEntry
{
    friend class Bundle;
private:
    BundleEntry*  pNextPattern;
public:
    BundleEntry*  pChain;
    UInt16        ChainHeight;
    SortKey       Key;
    Ptr<Bundle>   pBundle;
    bool          Removed;
    TreeCacheNode* pSourceNode;
};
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
};
class TreeCacheMeshBase : public TreeCacheNode
{
public:
    BundleEntry SorterShapeNode;
    HMatrix            M;
};
}}
namespace Scaleform { namespace Render {
class TreeCacheText : public TreeCacheMeshBase
{
protected:
    virtual void propagateEdgeAA(EdgeAAMode parentEdgeAA);
    TextMeshProvider TMProvider;
};
}}
namespace Scaleform { namespace Render {
void TreeCacheText::propagateEdgeAA(EdgeAAMode parentEdgeAA)
{
    EdgeAAMode edgeAA = parentEdgeAA;
    if (GetNode())
        edgeAA = TreeCacheNode::CalcEdgeAAMode(GetNodeData(), parentEdgeAA);
    if ((GetFlags() & NF_EdgeAA_Mask) != (unsigned)edgeAA)
    {
        ApplyFlags(NF_EdgeAA_Mask, edgeAA);
        TMProvider.Clear();
    }
}
}}
}   // namespace ns_Scaleform_Render_TreeCacheText_propagateEdgeAA

// @f4 0x142458550
namespace ns_Scaleform_Render_TreeCacheText_propagateMaskFlag {
struct Scaleform_Render_TreeCacheText_propagateMaskFlag_Target
{
    uint8_t unk00[0x4a];
    uint16_t value;
};

extern "C" void Scaleform_Render_TreeCacheText_propagateMaskFlag(Scaleform_Render_TreeCacheText_propagateMaskFlag_Target* self, uint32_t edx)
{
    uint16_t val = self->value;
    uint32_t r8d = (uint32_t)val & 0xFFFFFFBF;
    r8d |= edx;

    if (r8d != (uint32_t)val)
    {
        self->value = (uint16_t)r8d;
    }
}
}   // namespace ns_Scaleform_Render_TreeCacheText_propagateMaskFlag

// @f4 0x142b37fe0
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_Render_TreeCacheText {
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
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_Render_TreeCacheText
