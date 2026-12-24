// Functions of Scaleform/gfx/GFx_DisplayObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <math.h>
#include <string.h>

// @f4 0x1421e3860
namespace ns_Scaleform_Ptr_Scaleform_Render_TreeNode_operator_assign_Scaleform_Ptr_Scaleform_Render_TreeContainer {
struct TreeNodeStub { void* unk00; long long refCount; };
struct TreeContainerStub { void* unk00; long long refCount; };
struct TreeContainerPtrStub {
    TreeContainerStub* pObject;
};

void Scaleform_Render_ContextImpl_Entry_destroyHelper(TreeNodeStub* self);

struct NodePtrStub {
    TreeNodeStub* pObject;

    // src: PC_PDB_2019 0x1421e3860
    NodePtrStub& Scaleform_Ptr_Scaleform_Render_TreeNode_operator_assign_Scaleform_Ptr_Scaleform_Render_TreeContainer(const TreeContainerPtrStub& src);
};

NodePtrStub& NodePtrStub::Scaleform_Ptr_Scaleform_Render_TreeNode_operator_assign_Scaleform_Ptr_Scaleform_Render_TreeContainer(const TreeContainerPtrStub& src)
{
    if (src.pObject)
        ++src.pObject->refCount;
    TreeNodeStub* old = pObject;
    if (old && --old->refCount == 0)
        Scaleform_Render_ContextImpl_Entry_destroyHelper(old);
    pObject = (TreeNodeStub*)src.pObject;
    return *this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_TreeNode_operator_assign_Scaleform_Ptr_Scaleform_Render_TreeContainer

// @f4 0x1421e38b0
namespace ns_Scaleform_Render_operator_mul_GFx_DisplayObject {
void Scaleform_Render_Matrix4x4_float_MultiplyMatrix_Render_Matrix4x4_2(void*);

void* Scaleform_Render_operator_mul_GFx_DisplayObject(void* apArg1)
{
    Scaleform_Render_Matrix4x4_float_MultiplyMatrix_Render_Matrix4x4_2(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_Render_operator_mul_GFx_DisplayObject

// @f4 0x1421e3920
namespace ns_Scaleform_Render_Matrix3x4_float_ctor_GFx_DisplayObject {
void Scaleform_Render_Matrix3x4_float_MultiplyMatrix_Render_Matrix3x4(void*);

void* Scaleform_Render_Matrix3x4_float_ctor_GFx_DisplayObject(void* apArg1)
{
    Scaleform_Render_Matrix3x4_float_MultiplyMatrix_Render_Matrix3x4(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_Render_Matrix3x4_float_ctor_GFx_DisplayObject

// @f4 0x1421e3ba0
namespace ns_Scaleform_GFx_DisplayObject_ctor {
// GFx::DisplayObjectBase vftables (RefCountBaseWeakSupport part, LogBase part)
extern const void* const Scaleform_GFx_DisplayObjectBase_vftable[];
extern const void* const Scaleform_GFx_DisplayObjectBase_vftable_2[];
// GFx::DisplayObject vftables
extern const void* const Scaleform_GFx_DisplayObject_vftable[];
extern const void* const Scaleform_GFx_DisplayObject_vftable_2[];

namespace Scaleform
{
    namespace Render
    {
        class TreeNode
        {
        public:
            void SetVisible(bool visible);
        };
    }

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        C* operator->() const { return pObject; }
        operator C*() const { return pObject; }

        C* pObject;
    };

    class WeakPtrProxy;

    // stand-ins without virtuals: the game's vftables here have no symbol-map names,
    // so the ctors store them by hand.
    class RefCountWeakSupportImpl
    {
    public:
        RefCountWeakSupportImpl() : RefCount(1), pWeakProxy(0) {}

        const void* const* vfptr;
        int RefCount;
        WeakPtrProxy* pWeakProxy;
    };

    namespace GFx
    {
        class ASMovieRootBase;
        class InteractiveObject;
        class CharacterHandle;

        class ResourceId
        {
        public:
            ResourceId(const ResourceId& src) : Id(src.Id) {}

            unsigned long Id;
        };

        class LogBase
        {
        public:
            const void* const* vfptr;
        };

        class DisplayObjectBase : public RefCountWeakSupportImpl, public LogBase
        {
        public:
            enum
            {
                Mask_Visible = 0x4000,
                Mask_DisplayObject = 0x100
            };
            struct GeomDataType;
            struct PerspectiveDataType;
            struct IndirectTransformDataType;

            DisplayObjectBase(ASMovieRootBase* pasRoot, InteractiveObject* pparent, ResourceId id)
                : pASRoot((RefCountWeakSupportImpl::vfptr = Scaleform_GFx_DisplayObjectBase_vftable, LogBase::vfptr = Scaleform_GFx_DisplayObjectBase_vftable_2, pasRoot)), Id(id), Depth(-1), CreateFrame(0), pParent(pparent),
                  pGeomData(0), pPerspectiveData(0), pIndXFormData(0), ClipDepth(0), Flags(Mask_Visible), BlendMode(0), AvmObjOffset(0)
            {
                if (pRenNode)
                    pRenNode->SetVisible(true);
            }

            DisplayObjectBase(ASMovieRootBase* pasRoot, InteractiveObject* pparent, ResourceId id, const void* const* vt0, const void* const* vt1)
                : pASRoot((RefCountWeakSupportImpl::vfptr = Scaleform_GFx_DisplayObjectBase_vftable, LogBase::vfptr = Scaleform_GFx_DisplayObjectBase_vftable_2, pasRoot)), Id(id), Depth(-1), CreateFrame(0), pParent(pparent),
                  pGeomData(0), pPerspectiveData(0), pIndXFormData(0), ClipDepth(0), Flags(Mask_Visible), BlendMode(0), AvmObjOffset(0)
            {
                if (pRenNode)
                    pRenNode->SetVisible(true);
                RefCountWeakSupportImpl::vfptr = vt0;
                LogBase::vfptr = vt1;
            }

            ASMovieRootBase* pASRoot;
            ResourceId Id;
            int Depth;
            unsigned CreateFrame;
            InteractiveObject* pParent;
            float LastHitTestX;
            float LastHitTestY;
            Ptr<Render::TreeNode> pRenNode;
            GeomDataType* pGeomData;
            PerspectiveDataType* pPerspectiveData;
            IndirectTransformDataType* pIndXFormData;
            unsigned short ClipDepth;
            unsigned short Flags;
            unsigned char BlendMode;
            unsigned char AvmObjOffset;
        };

        class DisplayObject : public DisplayObjectBase
        {
        public:
            struct ScrollRectInfo;

            DisplayObject(ASMovieRootBase* pasRoot, InteractiveObject* pparent, ResourceId id);

            Ptr<CharacterHandle> pNameHandle;
            DisplayObject* pMaskCharacter;
            ScrollRectInfo* pScrollRect;
            unsigned short Flags;
        };

        // src: PC_PDB_2019 0x1421e3ba0
        DisplayObject::DisplayObject(ASMovieRootBase* pasRoot, InteractiveObject* pparent, ResourceId id)
            : DisplayObjectBase(pasRoot, pparent, id, Scaleform_GFx_DisplayObject_vftable, Scaleform_GFx_DisplayObject_vftable_2)
        {
            DisplayObjectBase::Flags |= Mask_DisplayObject;
            pScrollRect = 0;
            Flags = 0xa;
            pMaskCharacter = 0;
        }
    }
}
}   // namespace ns_Scaleform_GFx_DisplayObject_ctor

// @f4 0x1421e3c60
namespace ns_Scaleform_GFx_DisplayObjectBase_ctor {
extern uint8_t Scaleform_GFx_DisplayObjectBase_vftable;
extern uint8_t Scaleform_GFx_DisplayObjectBase_vftable_2;

void Scaleform_Render_TreeNode_SetVisible(void* target, bool notify);

struct TaskState
{
    const void* vtable;
    uint32_t type;
    uint32_t unk0c;
    void* link;
    const void* handler;
    void* owner;
    uint32_t priority;
    uint32_t index;
    uint32_t state;
    uint32_t unk34;
    void* context;
    uint64_t unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    uint32_t flags;
    uint16_t unk6c;
};

TaskState* Scaleform_GFx_DisplayObjectBase_ctor(TaskState* object, void* owner, void* context, const uint32_t* priority)
{
    object->type = 1;
    object->link = 0;
    object->owner = owner;
    object->vtable = reinterpret_cast<const char*>(&Scaleform_GFx_DisplayObjectBase_vftable);
    object->handler = reinterpret_cast<const char*>(&Scaleform_GFx_DisplayObjectBase_vftable_2);
    object->priority = *priority;
    (&object->index)[0] = 0xffffffffu;
    object->state = 0;
    object->context = context;
    object->unk48 = 0;
    object->unk50 = 0;
    object->unk58 = 0;
    object->unk60 = 0;
    (&object->flags)[0] = 0x40000000u;
    object->unk6c = 0;
    if (object->link)
        Scaleform_Render_TreeNode_SetVisible(object->link, true);
    return object;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_ctor

// @f4 0x1421e3d50
namespace ns_Scaleform_GFx_DisplayObjectBase_IndirectTransformDataType_ctor {
struct Object
{
    float m00;
    float m01;
    float m02;
    float m03;
    float m10;
    float m11;
    float m12;
    float m13;
    float m20;
    float m21;
    float m22;
    float m23;
};

Object* Scaleform_GFx_DisplayObjectBase_IndirectTransformDataType_ctor(Object* matrix)
{
    memset(matrix, 0, 0x30);
    matrix->m00 = 1.0f;
    matrix->m11 = 1.0f;
    matrix->m22 = 1.0f;
    return matrix;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_IndirectTransformDataType_ctor

// @f4 0x1421e3d90
namespace ns_Scaleform_GFx_DisplayObjectBase_PerspectiveDataType_ctor {
struct Transform
{
    uint64_t unk00;
    uint64_t unk08;
    float unk10;
    float unk14;
    uint64_t unk18;
    float f20;
    uint32_t pad24;
    uint32_t pad28;
    uint32_t pad2c;
    uint32_t pad30;
    float f34;
    uint32_t pad38;
    uint32_t pad3c;
    uint32_t pad40;
    uint32_t pad44;
    float f48;
};

double Scaleform_GFx_NumberUtil_NaN();

Transform* Scaleform_GFx_DisplayObjectBase_PerspectiveDataType_ctor(Transform* transform)
{
    transform->unk00 = 0;
    transform->unk08 = 0;
    memset(&transform->f20, 0, 0x30);
    transform->f20 = 1.0f;
    transform->f34 = 1.0f;
    transform->f48 = 1.0f;
    float x = (float)Scaleform_GFx_NumberUtil_NaN();
    transform->unk10 = x;
    float y = (float)Scaleform_GFx_NumberUtil_NaN();
    transform->unk14 = y;
    return transform;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_PerspectiveDataType_ctor

// @f4 0x1421e3e20
namespace ns_Scaleform_GFx_DisplayObject_ScrollRectInfo_ctor {
struct TransformState
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    uint64_t unk28;
    float values[12];
};

TransformState* Scaleform_GFx_DisplayObject_ScrollRectInfo_ctor(TransformState* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    self->unk18 = 0;
    self->unk20 = 0;
    memset(self->values, 0, sizeof(self->values));
    self->values[0] = 1.0f;
    self->values[5] = 1.0f;
    self->values[10] = 1.0f;
    return self;
}
}   // namespace ns_Scaleform_GFx_DisplayObject_ScrollRectInfo_ctor

// @f4 0x1421e3eb0
namespace ns_Scaleform_GFx_CharacterHandle_dtor {
struct RefCounted
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;
};

struct Holder
{
    uint64_t unk00;
    uint64_t unk08;
    RefCounted* first;
    RefCounted* second;
    RefCounted* third;
};

void Scaleform_GFx_ASStringNode_ReleaseNode(RefCounted* object);

void Scaleform_GFx_CharacterHandle_dtor(Holder* holder)
{
    RefCounted* first = holder->third;
    if (--first->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(first);

    RefCounted* second = holder->second;
    if (--second->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(second);

    RefCounted* third = holder->first;
    if (--third->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(third);
}
}   // namespace ns_Scaleform_GFx_CharacterHandle_dtor

// @f4 0x1421e3ef0
namespace ns_Scaleform_GFx_DisplayObject_dtor {
// src: PC_PDB_2019 0x1421e3ef0

typedef unsigned __int64 UPInt;

namespace Scaleform
{
    // The interface of the process-wide heap every block is handed back to;
    // its twelfth entry (offset 0x60) is Free.
    struct HeapInterface
    {
        void* (*Entries[12])(void);
        void  (*Free)(void* self, void* p);   // +0x60
    };

    class Heap
    {
    public:
        HeapInterface* pVtbl;   // +0x00

        void Free(void* p)
        {
            pVtbl->Free(this, p);
        }
    };

    extern Heap* Scaleform_Memory_pGlobalHeap;

    inline void MemFree(void* p)
    {
        Scaleform_Memory_pGlobalHeap->Free(p);
    }

    // The reference count at the front of a Scaleform object.
    class RefCountNTSImpl
    {
    public:
        void Release() const;
    };
}

namespace Scaleform { namespace GFx {

    extern unsigned char Scaleform_GFx_DisplayObject_vftable[];
    extern unsigned char Scaleform_GFx_DisplayObject_vftable_2[];

    // The heap block behind a Scaleform string: the text and the number of
    // strings that still point at it.
    class ASStringNode
    {
    public:
        void*    pHeap;      // +0x00
        char*    pData;      // +0x08
        UPInt    Size;       // +0x10
        unsigned RefCount;   // +0x18

        void ReleaseNode() throw();
    };

    // A string: one reference to a shared node.
    class ASString
    {
    public:
        ASStringNode* pNode;   // +0x00

        ~ASString() throw()
        {
            ASStringNode* p = pNode;
            if (--p->RefCount == 0)
                p->ReleaseNode();
        }
    };

    class DisplayObject;

    // The record a display object shares with every other object that names
    // it: a count, the object, the name and the paths built from the name.
    class CharacterHandle
    {
    public:
        long           RefCount;       // +0x00
        DisplayObject* pCharacter;     // +0x08
        ASString       Name;           // +0x10
        ASString       OriginalName;   // +0x18
        ASString       NamePath;       // +0x20

        void Release() const throw()
        {
            CharacterHandle* self = const_cast<CharacterHandle*>(this);
            if (--self->RefCount <= 0)
            {
                self->~CharacterHandle();
                operator delete(self);
            }
        }

        static void operator delete(void* p)
        {
            MemFree(p);
        }

        ~CharacterHandle() throw()
        {
        }
    };

    // The scroll rectangle a display object clips itself to.
    class ScrollRectInfo
    {
    public:
        unsigned char    m_reserved[0x20];
        RefCountNTSImpl* pScrollRect;   // +0x20
    };

    // A counted reference to a Scaleform object.
    template <class T>
    class Ptr
    {
    public:
        T* pObject;   // +0x00

        ~Ptr() throw()
        {
            T* p = pObject;
            if (p)
                p->Release();
        }

        operator T*() const { return pObject; }
        T* operator->() const { return pObject; }
    };

    // The two polymorphic interfaces a display object begins with.
    class RefCountHelper
    {
    public:
        virtual ~RefCountHelper();

    private:
        long  RefCount;        // +0x08
        long  RefCountFlags;   // +0x0c
        void* pWeakRefSupport; // +0x10
    };

    class RefCountWeakSupport
    {
    public:
        virtual ~RefCountWeakSupport();
    };

    class ASMovieRootBase;
    class InteractiveObject;

    class __declspec(novtable) DisplayObjectBase : public RefCountHelper, public RefCountWeakSupport
    {
    public:
        DisplayObjectBase(ASMovieRootBase* pmovieRoot, InteractiveObject* piobj, int resourceId);
        virtual ~DisplayObjectBase();
        virtual void Vtbl01() = 0;
        virtual void Vtbl02() = 0;
        virtual void Vtbl03() = 0;
        virtual void Vtbl04() = 0;
        virtual void Vtbl05() = 0;
        virtual void Vtbl06() = 0;
        virtual void Vtbl07() = 0;
        virtual void Vtbl08() = 0;
        virtual void Vtbl09() = 0;
        virtual void Vtbl10() = 0;
        virtual void Vtbl11() = 0;
        virtual void Vtbl12() = 0;
        virtual void Vtbl13() = 0;
        virtual void Vtbl14() = 0;
        virtual void Vtbl15() = 0;
        virtual void Vtbl16() = 0;
        virtual void Vtbl17() = 0;
        virtual void Vtbl18() = 0;
        virtual void Vtbl19() = 0;
        virtual void Vtbl20() = 0;
        virtual void Vtbl21() = 0;
        virtual void Vtbl22() = 0;
        virtual void Vtbl23() = 0;
        virtual void Vtbl24() = 0;
        virtual void Vtbl25() = 0;
        virtual void Vtbl26() = 0;
        virtual void Vtbl27() = 0;
        virtual void Vtbl28() = 0;
        virtual void Vtbl29() = 0;
        virtual void Vtbl30() = 0;
        virtual void Vtbl31() = 0;
        virtual void Vtbl32() = 0;
        virtual void Vtbl33() = 0;
        virtual void Vtbl34() = 0;
        virtual void Vtbl35() = 0;
        virtual void Vtbl36() = 0;
        virtual void Vtbl37() = 0;
        virtual void Vtbl38() = 0;
        virtual void Vtbl39() = 0;
        virtual void Vtbl40() = 0;
        virtual void Vtbl41() = 0;
        virtual void Vtbl42() = 0;
        virtual void Vtbl43() = 0;
        virtual void Vtbl44() = 0;
        virtual void Vtbl45() = 0;
        virtual void Vtbl46() = 0;
        virtual void Vtbl47() = 0;
        virtual void Vtbl48() = 0;
        virtual void Vtbl49() = 0;
        virtual void Vtbl50() = 0;
        virtual void Vtbl51() = 0;
        virtual void Vtbl52() = 0;
        virtual void Vtbl53() = 0;
        virtual void Vtbl54() = 0;
        virtual void Vtbl55() = 0;
        virtual void Vtbl56() = 0;
        virtual void Vtbl57() = 0;
        virtual void Vtbl58() = 0;
        virtual void Vtbl59() = 0;
        virtual void Vtbl60() = 0;
        virtual void Vtbl61() = 0;
        virtual void Vtbl62() = 0;
        virtual void Vtbl63() = 0;
        virtual void Vtbl64() = 0;
        virtual void Vtbl65() = 0;
        virtual void Vtbl66() = 0;
        virtual void Vtbl67() = 0;
        virtual void Vtbl68() = 0;
        virtual void Vtbl69() = 0;
        virtual void Vtbl70() = 0;
        virtual void Vtbl71() = 0;
        virtual void Vtbl72() = 0;
        virtual void Vtbl73() = 0;
        virtual void Vtbl74() = 0;
        virtual void Vtbl75() = 0;
        virtual void Vtbl76() = 0;
        virtual void Vtbl77() = 0;
        virtual bool IsUsedAsMask() const;

    private:
        ASMovieRootBase*   pMovieRoot;         // +0x20
        int                ResourceId;         // +0x28
        int                Depth;              // +0x2c
        int                StageObjectId;      // +0x30
        InteractiveObject* pInteractiveObject; // +0x38
        void*              pGeomData;          // +0x40
        void*              pCxformData;        // +0x48
        void*              pMatrixData;        // +0x50
        void*              pIndirectData;      // +0x58
        void*              pPerspectiveData;   // +0x60
        unsigned int       Flags;              // +0x68
        unsigned char      AVMFlags;           // +0x6c
        unsigned char      AvmObjOffset;       // +0x6d
    };

    class __declspec(novtable) DisplayObject : public DisplayObjectBase
    {
    public:
        virtual ~DisplayObject() throw();

        void SetMask(DisplayObject* pmask);

    private:
        Ptr<CharacterHandle> pNameHandle;    // +0x70
        DisplayObject*       pMaskCharacter; // +0x78
        ScrollRectInfo*      pScrollRect;    // +0x80
        unsigned short       Flags;          // +0x88
    };

    // src: PC_PDB_2019 0x1421e3ef0
    DisplayObject::~DisplayObject() throw()
    {
        *(void**)this = (void*)Scaleform_GFx_DisplayObject_vftable;
        *(void**)((char*)this + 0x18) = (void*)Scaleform_GFx_DisplayObject_vftable_2;

        if (ScrollRectInfo* pscroll = pScrollRect)
        {
            if (pscroll->pScrollRect)
                pscroll->pScrollRect->Release();
            MemFree(pscroll);
        }

        if (pMaskCharacter)
        {
            DisplayObjectBase* pbase = this;
            if (!pbase->IsUsedAsMask())
            {
                if (pMaskCharacter)
                    SetMask(0);
            }
            if (pMaskCharacter && pbase->IsUsedAsMask())
            {
                if (pMaskCharacter)
                    pMaskCharacter->SetMask(0);
            }
        }

        if (pNameHandle)
            pNameHandle->pCharacter = 0;
    }

}} // namespace Scaleform::GFx
}   // namespace ns_Scaleform_GFx_DisplayObject_dtor

// @f4 0x1421e5320
namespace ns_Scaleform_GFx_DisplayObject_CreateNewInstanceName {
// Scaleform string node, reference counted at 0x18. // src: PDB 1.10.155
struct ASStringNode {
    void* pData;        // 0x00
    void* pManager;     // 0x08
    void* pLink;        // 0x10
    int RefCount;       // 0x18
};

void __fastcall Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* pNode);  // ASStringNode::ReleaseNode // src: PDB 1.10.155

// Reference counted handle on a string node. // src: PDB 1.10.155
struct ASString {
    ASStringNode* pNode;  // 0x00
};

struct MovieImpl;

// Builds a fresh instance name into the string and returns it. // src: PDB 1.10.155
ASString* __fastcall Scaleform_GFx_MovieImpl_CreateNewInstanceName(MovieImpl* pMovieImpl, ASString* result);

// ActionScript side of the player; carries the movie it serves at 0x10. // src: PDB 1.10.155
struct ASMovieRootBase {
    void* __vftable;         // 0x00
    void* pUnk08;            // 0x08
    MovieImpl* pMovieImpl;   // 0x10
};

// Character base; pASRoot lives at 0x20. // src: PDB 1.10.155
struct DisplayObjectBase {
    void* __vftable;          // 0x00
    void* pUnk08;             // 0x08
    void* pUnk10;             // 0x10
    void* pUnk18;             // 0x18
    ASMovieRootBase* pASRoot; // 0x20
};

struct DisplayObject : DisplayObjectBase {
    // src: PC_PDB_2019 0x1421e5320
    ASString* __fastcall CreateNewInstanceName(ASString* result) const;
};

ASString* __fastcall DisplayObject::CreateNewInstanceName(ASString* result) const
{
    ASString tempName;
    ASMovieRootBase* pRoot = pASRoot;
    MovieImpl* pMovieImpl = pRoot->pMovieImpl;
    ASString* pName = Scaleform_GFx_MovieImpl_CreateNewInstanceName(pMovieImpl, &tempName);

    ASStringNode* pNode = pName->pNode;
    result->pNode = pNode;
    ++pNode->RefCount;

    ASStringNode* pTemp = tempName.pNode;
    if (--pTemp->RefCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(pTemp);

    return result;
}
}   // namespace ns_Scaleform_GFx_DisplayObject_CreateNewInstanceName

// @f4 0x1421e5530
namespace ns_Scaleform_GFx_DisplayObjectBase_DisableBatching {
extern void Scaleform_Render_ContextImpl_Entry_destroyHelper(uint64_t);
extern void Scaleform_Render_TreeNode_DisableBatching(uint64_t, uint64_t);
extern uint64_t Scaleform_GFx_DisplayObjectBase_GetRenderNode(void);

void Scaleform_GFx_DisplayObjectBase_DisableBatching(uint64_t argument1,uint8_t argument2)
{
  int64_t *value1;
  int64_t value2;

  value2 = Scaleform_GFx_DisplayObjectBase_GetRenderNode();
  if (value2 != 0) {
    *(int64_t *)(value2 + 8) = *(int64_t *)(value2 + 8) + 1;
  }
  Scaleform_Render_TreeNode_DisableBatching((uint64_t)(value2), (uint64_t)(argument2));
  if (value2 != 0) {
    value1 = (int64_t *)(value2 + 8);
    *value1 = *value1 + -1;
    if (*value1 == 0) {
      Scaleform_Render_ContextImpl_Entry_destroyHelper((uint64_t)(value2));
    }
  }
  return;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_DisableBatching

// @f4 0x1421e55e0
namespace ns_Scaleform_GFx_DisplayObjectBase_EnsureGeomDataCreated {
namespace Scaleform {
namespace Render { class TreeNode; }
namespace GFx {
class ASMovieRootBase;
class InteractiveObject;
class DisplayObjectBase {
public:
    struct GeomDataType {
        int X, Y;
        double XScale, YScale, Rotation;
        __m128 matrixRow0, matrixRow1;
        double Z, ZScale, XRotation, YRotation;

        GeomDataType()
            : matrixRow0(_mm_setr_ps(1, 0, 0, 0)), matrixRow1(_mm_setr_ps(0, 1, 0, 0))
        {
            X = Y = 0;
            XScale = YScale = 100.0;
            Rotation = 0;
            Z = 0;
            ZScale = 100.0;
            XRotation = YRotation = 0;
        }
    };

    GeomDataType& GetGeomData(GeomDataType& data) const;
    void* weakSupportVTable;
    int refCount;
    void* weakProxy;
    void* logVTable;
    ASMovieRootBase* pASRoot;
    unsigned Id;
    int Depth;
    unsigned CreateFrame;
    InteractiveObject* pParent;
    float LastHitTestX, LastHitTestY;
    Render::TreeNode* pRenNode;
    GeomDataType* pGeomData;

    void SetGeomData(const GeomDataType& data);
    void EnsureGeomDataCreated();
};

// src: PC_PDB_2019 0x1421e55e0
void DisplayObjectBase::EnsureGeomDataCreated()
{
    if (!pGeomData) {
        GeomDataType geomData;
        SetGeomData(GetGeomData(geomData));
    }
}
}
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_EnsureGeomDataCreated

// @f4 0x1421e5660
namespace ns_Scaleform_GFx_DisplayObjectBase_FindMovieImpl {
namespace Scaleform
{
namespace GFx
{
class MovieImpl;

class ASMovieRootBase
{
public:
    void* m_vtable;          // +0x00
    unsigned long m_refCount; // +0x08
    MovieImpl* pMovieImpl;   // +0x10
};

class DisplayObjectBase
{
public:
    MovieImpl* FindMovieImpl() const;

    unsigned char m_base_0000[0x20];    // engine base classes
    ASMovieRootBase* pASRoot;           // +0x20
    unsigned char m_identity[0x10];     // +0x28: ResourceId, Depth, CreateFrame
    DisplayObjectBase* pParentChar;     // +0x38
    float LastHitTestX;                 // +0x40
    float LastHitTestY;                 // +0x44
    void* pRenNode;                     // +0x48
    void* pGeomData;                    // +0x50
    void* pPerspectiveData;             // +0x58
    void* pIndXFormData;                // +0x60
    unsigned short ClipDepth;           // +0x68
    unsigned short Flags;               // +0x6a
};

// src: PC_PDB_2019 0x1421e5660
MovieImpl* DisplayObjectBase::FindMovieImpl() const
{
    const DisplayObjectBase* pObject = this;
    while (pObject)
    {
        const bool bHasMovie = ((pObject->Flags >> 7) & 1) != 0;
        if (bHasMovie)
            return pObject->pASRoot->pMovieImpl;
        pObject = pObject->pParentChar;
    }
    return nullptr;
}
}
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_FindMovieImpl

// @f4 0x1421e5690
namespace ns_Scaleform_GFx_MovieImpl_FindTarget {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
};


void Scaleform_GFx_MovieImpl_FindTarget(Object* apArg1)
{
    apArg1->m18->vf8();
}
}   // namespace ns_Scaleform_GFx_MovieImpl_FindTarget

// @f4 0x1421e56a0
namespace ns_Scaleform_GFx_CharacterHandle_ForceResolveCharacter {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8(void*, void*);
};

struct Object3
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};


void Scaleform_GFx_CharacterHandle_ForceResolveCharacter(Object3* apArg1, Object* apArg2)
{
    apArg2->m18->vf8(&apArg1->m18, apArg1);
}
}   // namespace ns_Scaleform_GFx_CharacterHandle_ForceResolveCharacter

// @f4 0x1421e56c0
namespace ns_Scaleform_GFx_DisplayObject_GetAVMVersion {
// src: PC_PDB_2019 0x1421e56c0

namespace Scaleform
{
    namespace GFx
    {
        // The AVM object of a display object: its AVM version byte sits at 0x20.
        class AvmObj
        {
        public:
            uint8_t m_reserved[0x20];
            uint8_t AVMVersion;
        };

        // A display object; the AVM object pointer sits at 0x20.
        class DisplayObject
        {
        public:
            int GetAVMVersion() const;

        private:
            uint8_t m_reserved[0x20];
            AvmObj* pAvmObj;
        };

        // src: PC_PDB_2019 0x1421e56c0
        int DisplayObject::GetAVMVersion() const
        {
            return pAvmObj->AVMVersion;
        }
    }
}
}   // namespace ns_Scaleform_GFx_DisplayObject_GetAVMVersion

// @f4 0x1421e56d0
namespace ns_Scaleform_GFx_DisplayObject_GetAbsolutePath {
// src: PC_PDB_2019 0x1421e56d0

namespace Scaleform {

class String;

namespace GFx {

class ASMovieRootBase;
class InteractiveObject;

// Interface of the AVM (ActionScript) implementation a display object carries.
class AvmDisplayObjBase
{
public:
    virtual ~AvmDisplayObjBase();
    virtual void Destroy();
    virtual void SetVisible(bool visible);
    virtual void SetX(double x);
    virtual void SetY(double y);
    virtual void SetAlpha(double alpha);
    virtual char const* GetAbsolutePath(String* ppath) const;
};

// Reference counting shared by display objects.
class RefCountHelper
{
public:
    virtual ~RefCountHelper();

private:
    long  RefCount;        // 0x08
    long  RefCountFlags;   // 0x0c
    void* pWeakRefSupport; // 0x10
};

// Support for weak references to display objects.
class RefCountWeakSupport
{
public:
    virtual ~RefCountWeakSupport();
};

class DisplayObjectBase : public RefCountHelper, public RefCountWeakSupport
{
public:
    DisplayObjectBase(ASMovieRootBase* pmovieRoot, InteractiveObject* piobj, int resourceId);
    virtual ~DisplayObjectBase();

    // The AVM implementation this object carries: BindAvmObj() stores its
    // distance from the start of the object in AvmObjOffset, in units of
    // four bytes.
    AvmDisplayObjBase* GetAvmObj() const
    {
        return (AvmDisplayObjBase*)((unsigned int*)this + AvmObjOffset);
    }
    bool HasAvmObj() const
    {
        return AvmObjOffset != 0;
    }

private:
    ASMovieRootBase*   pMovieRoot;         // 0x20
    int                ResourceId;         // 0x28
    int                Depth;              // 0x2c
    int                StageObjectId;      // 0x30
    InteractiveObject* pInteractiveObject; // 0x38
    void*              pGeomData;          // 0x40
    void*              pCxformData;        // 0x48
    void*              pMatrixData;        // 0x50
    void*              pIndirectData;      // 0x58
    void*              pPerspectiveData;   // 0x60
    unsigned int       Flags;              // 0x68
    unsigned char      AVMFlags;           // 0x6c
    unsigned char      AvmObjOffset;       // 0x6d
};

class CharacterHandle;

class DisplayObject : public DisplayObjectBase
{
public:
    char const* GetAbsolutePath(String* ppath) const;

private:
    CharacterHandle* pNameHandle;    // 0x70
    DisplayObject*   pMaskCharacter; // 0x78
    void*            pScrollRect;    // 0x80
    unsigned short   Flags;          // 0x88
};

// src: PC_PDB_2019 0x1421e56d0
char const* DisplayObject::GetAbsolutePath(String* ppath) const
{
    if (HasAvmObj())
        return GetAvmObj()->GetAbsolutePath(ppath);
    return "";
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_DisplayObject_GetAbsolutePath

// @f4 0x1421e56f0
namespace ns_Scaleform_GFx_DisplayObjectBase_GetAcceptAnimMoves {
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_GFx_DisplayObjectBase_GetAcceptAnimMoves()
{
    return true;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GetAcceptAnimMoves

// @f4 0x1421e5700
namespace ns_Scaleform_GFx_DisplayObjectBase_GetActiveBlendMode {
// src: PC_PDB_2019 0x1421e5700

namespace Scaleform {
namespace Render {

// The blend modes a display object can be given.
enum BlendMode
{
    BlendMode_None = 0,
    BlendMode_Normal,
    BlendMode_Add
};

} // namespace Render

namespace GFx {

class ASMovieRootBase;

// Display-list object base; only the slots and fields this accessor needs are
// described here.
class DisplayObjectBase
{
public:
    // Virtual slots in front of the blend mode accessor, kept in order so the
    // accessor keeps its place in the object's virtual table.
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();

    virtual Render::BlendMode GetBlendMode() const; // 0x78

    unsigned int   RefCount;        // 0x08
    unsigned int   RefCountFlags;   // 0x0c
    void*          pWeakRefSupport; // 0x10
    void*          pLog;            // 0x18
    ASMovieRootBase* pASRoot;       // 0x20
    int            ResourceId;      // 0x28
    int            Depth;           // 0x2c
    unsigned int   CreateFrame;     // 0x30
    unsigned int   f34;             // 0x34
    DisplayObjectBase* pParent;     // 0x38
    float          LastHitTestX;    // 0x40
    float          LastHitTestY;    // 0x44
    void*          pRenNode;        // 0x48
    void*          pGeomData;       // 0x50
    void*          pPerspectiveData; // 0x58
    void*          pIndXFormData;   // 0x60
    unsigned short ClipDepth;       // 0x68
    unsigned short Flags;           // 0x6a
    unsigned char  BlendMode;       // 0x6c
    unsigned char  AvmObjOffset;    // 0x6d

    Render::BlendMode GetActiveBlendMode() const;
};

// Walks up the parent chain until an object reports an advanced blend mode;
// simple modes are inherited from the nearest ancestor that has one.
Render::BlendMode DisplayObjectBase::GetActiveBlendMode() const
{
    Render::BlendMode mode = Render::BlendMode_None;
    const DisplayObjectBase* pobj = this;
    while (pobj)
    {
        mode = pobj->GetBlendMode();
        if (mode > Render::BlendMode_Add)
            return mode;
        pobj = pobj->pParent;
    }
    return mode;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GetActiveBlendMode

// @f4 0x1421e5730
namespace ns_Scaleform_GFx_DisplayObjectBase_GetAlpha {
namespace Scaleform {

template <class T>
class Ptr {
public:
    T* pObject;
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
};

namespace Render {

class Cxform {
public:
    float M[2][4];
};

struct NodeData {
    char pad[0x50];
    Cxform Cx;
};

struct SnapshotPage {
    char pad[0x28];
    NodeData* pData[1];
};

struct EntryPage {
    char pad[0x20];
    SnapshotPage* pSnapshot;
    char pad2[56 - 0x28];
};

class Entry {
public:
    char pad[56];
};

class TreeNode : public Entry {
public:
    const Cxform& GetCxform() const {
        EntryPage* page = (EntryPage*)((uintptr_t)this & ~(uintptr_t)0xFFF);
        unsigned int index = (unsigned int)((const Entry*)this - (const Entry*)(page + 1));
        return page->pSnapshot->pData[index]->Cx;
    }
};

} // namespace Render

extern "C" const Render::Cxform Scaleform_Render_Cxform_Identity;

namespace GFx {

class DisplayObjectBase {
public:
    char pad[0x48];
    Ptr<Render::TreeNode> pRenNode;

    const Render::Cxform& GetCxform() const {
        if (pRenNode)
            return pRenNode->GetCxform();
        return Scaleform_Render_Cxform_Identity;
    }

    // src: PC_PDB_2019 0x1421e5730
    double GetAlpha() const;
};

double DisplayObjectBase::GetAlpha() const {
    return (double)(GetCxform().M[0][3] * 100.0f);
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GetAlpha

// @f4 0x1421e57a0
namespace ns_Scaleform_GFx_DisplayObjectBase_GetBlendMode {
// src: PC_PDB_2019 0x1421e57a0 (declaration types; members are read and written at byte offsets)

uint8_t* Scaleform_Render_TreeNode_GetState(uint8_t*, int32_t);
uint8_t* Scaleform_GFx_DisplayObjectBase_GetRenderNode(uint8_t*);

int32_t Scaleform_GFx_DisplayObjectBase_GetBlendMode(uint8_t* self)
{
    uint8_t* r0 = Scaleform_GFx_DisplayObjectBase_GetRenderNode(self);
    if (((uint64_t)r0 != (uint64_t)0)) {
        uint8_t* r1 = Scaleform_GFx_DisplayObjectBase_GetRenderNode(self);
        uint8_t* r2 = Scaleform_Render_TreeNode_GetState(r1, 1);
        if (((uint64_t)r2 != (uint64_t)0)) {
            return (int32_t)*(uint32_t*)(r2 + 0x8);
        } else {
            return (int32_t)r2;
        }
    } else {
        return (int32_t)(uint32_t)*(uint8_t*)(self + 0x6c);
    }
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GetBlendMode

// @f4 0x1421e5940
namespace ns_Scaleform_GFx_DisplayObjectBase_GetCacheAsBitmap {
namespace Scaleform {
namespace Render {

enum StateType
{
    State_None,
    State_Filter = 3
};

class State {};

class FilterSet
{
public:
    bool GetCacheAsBitmap() const;
};

class FilterState : public State
{
public:
    const FilterSet* GetFilters() const;
};

class TreeNode
{
public:
    const State* GetState(StateType type) const;
};

}

namespace GFx {

class DisplayObjectBase
{
public:
    virtual bool GetCacheAsBitmap() const;
    Render::TreeNode* GetRenderNode() const;
};

// src: PC_PDB_2019 0x1421e5940
bool DisplayObjectBase::GetCacheAsBitmap() const
{
    if (GetRenderNode())
    {
        const Render::FilterState* fs = static_cast<const Render::FilterState*>(GetRenderNode()->GetState(Render::State_Filter));
        if (fs)
        {
            const Render::FilterSet* filters = fs->GetFilters();
            if (filters)
                return filters->GetCacheAsBitmap();
        }
    }
    return false;
}

}
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GetCacheAsBitmap

// @f4 0x1421e5990
namespace ns_Scaleform_GFx_DisplayObjectBase_GetContinueAnimationFlag {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_GFx_DisplayObjectBase_GetContinueAnimationFlag()
{
    return false;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GetContinueAnimationFlag

// @f4 0x1421e59a0
namespace ns_Scaleform_GFx_DisplayObjectBase_GetCxform {
struct HeapPageLookup;

struct HeapRegion {
    uint8_t unk00[0x20];
    HeapPageLookup* lookup;
};

struct HeapPageLookup {
    uint8_t unk00[0x28];
    void* slots[1];
};

struct Object {
    uint8_t unk00[0x48];
    void* block;
};

extern uint8_t Scaleform_Render_Cxform_Identity;

void* Scaleform_GFx_DisplayObjectBase_GetCxform(Object* object)
{
    void* block = object->block;
    if (block != 0)
    {
        uintptr_t address = (uintptr_t)block;
        HeapRegion* region = (HeapRegion*)(address & 0xfffffffffffff000ULL);
        int64_t offset = (int64_t)(address - (uintptr_t)region - 0x38);
        int64_t index = offset / 56;
        uint8_t* owner = (uint8_t*)region->lookup->slots[(uint32_t)index];
        return owner + 0x50;
    }
    return &Scaleform_Render_Cxform_Identity;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GetCxform

// @f4 0x1421e59f0
namespace ns_Scaleform_Render_TreeNode_GetCxform {
struct HeapPageLookup;

struct HeapRegion {
    uint8_t unk00[0x20];
    HeapPageLookup* lookup;
};

struct HeapPageLookup {
    uint8_t unk00[0x28];
    void* slots[1];
};

struct HeapSlotOwner {
    uint8_t unk00[0x50];
    uint8_t data50;
};

uint8_t* Scaleform_Render_TreeNode_GetCxform(void* block)
{
    uintptr_t address = (uintptr_t)block;
    HeapRegion* region = (HeapRegion*)(address & 0xfffffffffffff000ULL);
    int64_t offset = (int64_t)(address - (uintptr_t)region - 0x38);
    int64_t index = offset / 56;
    HeapSlotOwner* owner = (HeapSlotOwner*)region->lookup->slots[(uint32_t)index];
    return &owner->data50;
}
}   // namespace ns_Scaleform_Render_TreeNode_GetCxform

// @f4 0x1421e5a30
namespace ns_Scaleform_GFx_DisplayObjectBase_GetFOV {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform { namespace GFx {

class DisplayObjectBase
{
public:
    uint8_t unknown000[0x58];
    struct PerspectiveDataType
    {
        double fov;
    };
    PerspectiveDataType* pPerspectiveData;
};

} }

double Scaleform_GFx_DisplayObjectBase_GetFOV(const Scaleform::GFx::DisplayObjectBase* object)
{
    Scaleform::GFx::DisplayObjectBase::PerspectiveDataType* perspectiveData = object->pPerspectiveData;
    if (perspectiveData != nullptr)
        return perspectiveData->fov;
    return 0.0;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GetFOV

// @f4 0x1421e5a50
namespace ns_Scaleform_GFx_DisplayObjectBase_GetFilters {
extern "C" void* Scaleform_GFx_DisplayObjectBase_GetRenderNode(void* object);
extern "C" void* Scaleform_Render_TreeNode_GetState(void* object, uint32_t kind);
extern "C" void* Scaleform_Render_FilterState_GetFilters(void* result);

void* Scaleform_GFx_DisplayObjectBase_GetFilters(void* object)
{
    if (Scaleform_GFx_DisplayObjectBase_GetRenderNode(object) != 0)
    {
        void* value = Scaleform_GFx_DisplayObjectBase_GetRenderNode(object);
        void* result = Scaleform_Render_TreeNode_GetState(value, 3);
        if (result != 0)
            return Scaleform_Render_FilterState_GetFilters(result);
    }
    return 0;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GetFilters

// @f4 0x1421e5aa0
namespace ns_Scaleform_Render_TreeNode_GetFilters {
extern uint64_t Scaleform_Render_TreeNode_GetState(uint64_t, uint64_t);
extern void Scaleform_Render_FilterState_GetFilters(uint64_t);

void Scaleform_Render_TreeNode_GetFilters(uint64_t argument1)
{
  int64_t value1;

  value1 = Scaleform_Render_TreeNode_GetState((uint64_t)(argument1), (uint64_t)(3));
  if (value1 == 0) {
    return;
  }
  Scaleform_Render_FilterState_GetFilters((uint64_t)(value1));
  return;
}
}   // namespace ns_Scaleform_Render_TreeNode_GetFilters

// @f4 0x1421e5ad0
namespace ns_Scaleform_GFx_DisplayObjectBase_GetFocalLength {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform { namespace GFx {

class DisplayObjectBase
{
public:
    uint8_t unknown000[0x50];
    struct PerspectiveDataType
    {
        uint8_t unknown000[8];
        double unknown008;
    };
    PerspectiveDataType* pPerspectiveData;
    uint8_t unknown060[0x10];

    virtual double GetFocalLength(void) const;
};

}}

double Scaleform_GFx_DisplayObjectBase_GetFocalLength(const Scaleform::GFx::DisplayObjectBase* const object)
{
    Scaleform::GFx::DisplayObjectBase::PerspectiveDataType* data = object->pPerspectiveData;
    if (data != NULL)
        return data->unknown008;
    return 0.0;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GetFocalLength

// @f4 0x1421e5d50
namespace ns_Scaleform_GFx_DisplayObjectBase_GetLevelMatrix_Scaleform_Render_Matrix2x4_float {
struct Transform
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

struct Object
{
    virtual void unk00();
    virtual void unk08();
    virtual void* unk10();
};

void Scaleform_Render_Matrix2x4_float_Prepend(void* destination, void* source);

void Scaleform_GFx_DisplayObjectBase_GetLevelMatrix_Scaleform_Render_Matrix2x4_float(Object* object, Transform* out)
{
    void* child = *(void**)((uint8_t*)object + 0x38);

    if (child != nullptr)
    {
        Scaleform_GFx_DisplayObjectBase_GetLevelMatrix_Scaleform_Render_Matrix2x4_float((Object*)child, out);

        void* result = object->unk10();
        Scaleform_Render_Matrix2x4_float_Prepend(out, result);
        return;
    }

    uint32_t zero = 0;
    *(uint64_t*)((uint8_t*)out + 0x00) = 0x3f800000;
    *(uint64_t*)((uint8_t*)out + 0x08) = zero;
    *(uint32_t*)((uint8_t*)out + 0x10) = zero;
    *(uint32_t*)((uint8_t*)out + 0x1c) = zero;
    *(uint64_t*)((uint8_t*)out + 0x14) = 0x3f800000;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GetLevelMatrix_Scaleform_Render_Matrix2x4_float

// @f4 0x1421e5dc0
namespace ns_Scaleform_GFx_DisplayObjectBase_GetLog {
namespace Scaleform {

class Log;

namespace GFx {

class MovieImpl
{
public:
    Log* GetCachedLog() const;
};

class ASMovieRootBase
{
public:
    uint8_t pad00[0x10];
    MovieImpl* pMovieImpl;
};

class DisplayObjectBase
{
public:
    virtual void vf00();
    uint8_t pad08[0x18];
    ASMovieRootBase* pASRoot;
    uint8_t pad28[0x10];
    DisplayObjectBase* pParentChar;
    uint8_t pad40[0x2a];
    uint16_t Flags;

    virtual Log* GetLog() const;
};

extern "C" Log* Scaleform_GFx_MovieImpl_GetCachedLog(const MovieImpl* movie);

// src: PC_PDB_2019 0x1421e5dc0
Log* DisplayObjectBase::GetLog() const
{
    const DisplayObjectBase* obj = this;
    while (obj)
    {
        uint16_t flags = obj->Flags;
        uint8_t flag = static_cast<uint8_t>(flags >> 7);
        if ((flag & 1U) != 0U)
        {
            ASMovieRootBase* root = obj->pASRoot;
            MovieImpl* movie = root->pMovieImpl;
            return Scaleform_GFx_MovieImpl_GetCachedLog(movie);
        }
        obj = obj->pParentChar;
    }
    return Scaleform_GFx_MovieImpl_GetCachedLog(0);
}

}

}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GetLog

// @f4 0x1421e5df0
namespace ns_Scaleform_GFx_DisplayObject_GetMask {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual unsigned char vf78();
    uint8_t pad8[0x70];
    void* m78; // +0x78
};


void* Scaleform_GFx_DisplayObject_GetMask(Object* apArg1)
{
    if (apArg1->m78 != 0)
    {
        if (apArg1->vf78() == 0)
        {
            return apArg1->m78;
        }
    }
    return 0;
}
}   // namespace ns_Scaleform_GFx_DisplayObject_GetMask

// @f4 0x1421e5e20
namespace ns_Scaleform_GFx_DisplayObject_GetMaskOwner {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual unsigned char vf78();
    uint8_t pad8[0x70];
    void* m78; // +0x78
};


void* Scaleform_GFx_DisplayObject_GetMaskOwner(Object* apArg1)
{
    if (apArg1->m78 != 0)
    {
        if (apArg1->vf78() != 0)
        {
            return apArg1->m78;
        }
    }
    return 0;
}
}   // namespace ns_Scaleform_GFx_DisplayObject_GetMaskOwner

// @f4 0x1421e5e50
namespace ns_Scaleform_GFx_DisplayObject_GetMatrix3D {
// src: PC_PDB_2019 0x1421e5e50
// Returns the overridden matrix, else the render tree node's matrix, else identity.
namespace Scaleform {
namespace Render {
template <class T> class Matrix3x4
{
public:
    T M[0x30 / sizeof(T)];
};

// Render tree node: nodes live in 4 KB pages of 0x38-byte slots after a 0x38-byte page header; the page's
// data table (at header +0x20) holds a pointer per slot to the node's read-only data (matrix at +0x10).
class TreeNode
{
public:
    const char* GetReadOnlyData() const
    {
        const char* page = (const char*)((unsigned __int64)this & ~(unsigned __int64)0xfff);
        unsigned int index = (unsigned int)(((const char*)this - page - 0x38) / 0x38);
        const char* const* table = (const char* const*)(*(const char* const*)(page + 0x20) + 0x28);
        return table[index];
    }
};
}

extern Render::Matrix3x4<float> Scaleform_Render_Matrix3x4_float_Identity; // identity

namespace GFx {
struct OverrideData_0x { char pad[0x30]; Render::Matrix3x4<float> Matrix; };

class DisplayObject
{
public:
    virtual const Render::Matrix3x4<float>& GetMatrix3D() const;
    char pad[0x40];
    Render::TreeNode* pRenNode;          // 0x48
    char pad50[0x10];
    const Render::Matrix3x4<float>* pMatrix;    // 0x60
    char pad68[0x18];
    const OverrideData_0x* pOverride;    // 0x80
};

const Render::Matrix3x4<float>& DisplayObject::GetMatrix3D() const
{
    if (!pOverride)
    {
        if (pMatrix)
            return *pMatrix;
        if (pRenNode)
            return *(const Render::Matrix3x4<float>*)(pRenNode->GetReadOnlyData() + 0x10);
        return Scaleform_Render_Matrix3x4_float_Identity;
    }
    return pOverride->Matrix;
}
}
}
}   // namespace ns_Scaleform_GFx_DisplayObject_GetMatrix3D

// @f4 0x1421e5ec0
namespace ns_Scaleform_GFx_DisplayObjectBase_GetMatrix3D {
extern uint8_t Scaleform_Render_Matrix3x4_float_Identity[];

uint32_t * Scaleform_GFx_DisplayObjectBase_GetMatrix3D(int64_t argument1)
{
  uint64_t value1;
  uint32_t *value2;

  value2 = *(uint32_t **)(argument1 + 0x60);
  if (value2 == (uint32_t *)0x0) {
    value1 = *(uint64_t *)(argument1 + 0x48);
    if (value1 != 0) {
      return (uint32_t *)
             (*(int64_t *)
               (*(int64_t *)((value1 & 0xfffffffffffff000) + 0x20) + 0x28 +
               ((int64_t)((value1 - (value1 & 0xfffffffffffff000)) + -0x38) / 0x38 & 0xffffffffU) * 8
               ) + 0x10);
    }
    value2 = (uint32_t *)Scaleform_Render_Matrix3x4_float_Identity;
  }
  return value2;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GetMatrix3D

// @f4 0x1421e5f20
namespace ns_Scaleform_GFx_DisplayObject_GetMatrix {
// src: PC_PDB_2019 0x1421e5f20
// Returns the overridden matrix, else the render tree node's matrix, else identity.
namespace Scaleform {
namespace Render {
template <class T> class Matrix2x4
{
public:
    T M[0x20 / sizeof(T)];
};

// Render tree node: nodes live in 4 KB pages of 0x38-byte slots after a 0x38-byte page header; the page's
// data table (at header +0x20) holds a pointer per slot to the node's read-only data (matrix at +0x10).
class TreeNode
{
public:
    const char* GetReadOnlyData() const
    {
        const char* page = (const char*)((unsigned __int64)this & ~(unsigned __int64)0xfff);
        unsigned int index = (unsigned int)(((const char*)this - page - 0x38) / 0x38);
        const char* const* table = (const char* const*)(*(const char* const*)(page + 0x20) + 0x28);
        return table[index];
    }
};
}

extern Render::Matrix2x4<float> Scaleform_Render_Matrix2x4_float_Identity; // identity

namespace GFx {
struct OverrideData_0x { char pad[0x30]; Render::Matrix2x4<float> Matrix; };

class DisplayObject
{
public:
    virtual const Render::Matrix2x4<float>& GetMatrix() const;
    char pad[0x40];
    Render::TreeNode* pRenNode;          // 0x48
    char pad50[0x10];
    const Render::Matrix2x4<float>* pMatrix;    // 0x60
    char pad68[0x18];
    const OverrideData_0x* pOverride;    // 0x80
};

const Render::Matrix2x4<float>& DisplayObject::GetMatrix() const
{
    if (!pOverride)
    {
        if (pMatrix)
            return *pMatrix;
        if (pRenNode)
            return *(const Render::Matrix2x4<float>*)(pRenNode->GetReadOnlyData() + 0x10);
        return Scaleform_Render_Matrix2x4_float_Identity;
    }
    return pOverride->Matrix;
}
}
}
}   // namespace ns_Scaleform_GFx_DisplayObject_GetMatrix

// @f4 0x1421e5f90
namespace ns_Scaleform_GFx_DisplayObjectBase_GetMatrix {
extern uint8_t Scaleform_Render_Matrix2x4_float_Identity[];

uint32_t * Scaleform_GFx_DisplayObjectBase_GetMatrix(int64_t argument1)
{
  uint64_t value1;
  uint32_t *value2;

  value2 = *(uint32_t **)(argument1 + 0x60);
  if (value2 == (uint32_t *)0x0) {
    value1 = *(uint64_t *)(argument1 + 0x48);
    if (value1 != 0) {
      return (uint32_t *)
             (*(int64_t *)
               (*(int64_t *)((value1 & 0xfffffffffffff000) + 0x20) + 0x28 +
               ((int64_t)((value1 - (value1 & 0xfffffffffffff000)) + -0x38) / 0x38 & 0xffffffffU) * 8
               ) + 0x10);
    }
    value2 = (uint32_t *)Scaleform_Render_Matrix2x4_float_Identity;
  }
  return value2;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GetMatrix

// @f4 0x1421e5ff0
namespace ns_Scaleform_GFx_DisplayObject_GetMouseX {
namespace Scaleform
{
    typedef double Double;

    namespace Render
    {
        template <class T>
        class Point
        {
        public:
            Point() {}
            Point(T x_, T y_) : x(x_), y(y_) {}
            Point(const Point& p) : x(p.x), y(p.y) {}

            T x, y;
        };
        typedef Point<float> PointF;

        template <class T>
        class Rect
        {
        public:
            T Width() const { return x2 - x1; }
            T Height() const { return y2 - y1; }

            T x1, y1, x2, y2;
        };

        template <class T>
        class Matrix2x4;

        class ScreenToWorld
        {
        public:
            void SetNormalizedScreenCoords(float nx, float ny) { Sx = nx; Sy = ny; }

            float Sx, Sy;
        };
    }

    namespace GFx
    {
        template <class T>
        inline T PixelsToTwips(T x) { return x * 20.0f; }
        inline Double TwipsToPixels(Double x) { return x * 0.05; }

        class MouseState
        {
        public:
            Render::PointF GetLastPosition() const { return Render::PointF(LastPosition.x, LastPosition.y); }

            Render::PointF LastPosition;
        };

        class MovieImpl
        {
        public:
            const MouseState* GetMouseState(unsigned) const { return &mMouseState; }
            void SetNormalizedScreenCoords(const Render::PointF& pt)
            {
                const float w = VisibleFrameRect.Width();
                const float h = VisibleFrameRect.Height();
                // Q14: the conversion is written as one in-place step per statement to get the x/y register choice.
                float nx = pt.x - PixelsToTwips(mViewport.x1); // Q14: step order
                float ny = pt.y - PixelsToTwips(mViewport.y1); // Q14: step order
                nx /= w; // Q14
                ny /= h; // Q14
                nx *= 2.0f; // Q14
                ny *= 2.0f; // Q14
                nx -= 1.0f; // Q14
                ny -= 1.0f; // Q14
                ScreenToWorld.SetNormalizedScreenCoords(nx, -ny);
            }

            char pad00[0xe0];
            Render::Rect<float> mViewport;
            Render::Rect<float> VisibleFrameRect;
            char pad100[0x130 - 0x100];
            Render::ScreenToWorld ScreenToWorld;
            char pad138[0x2208 - 0x138];
            MouseState mMouseState;
        };

        class ASMovieRootBase
        {
        public:
            void* unk00[2];
            MovieImpl* pMovieImpl;
        };

        class DisplayObjectBase
        {
        public:
            virtual ~DisplayObjectBase();

            MovieImpl* GetMovieImpl() const { return pASRoot->pMovieImpl; }
            void TransformPointToLocal(Render::PointF* p, const Render::PointF& pt, bool ptInParentSpace = false, const Render::Matrix2x4<float>* pmat = 0) const;

            void* unk08[3];
            ASMovieRootBase* pASRoot;
        };

        class DisplayObject : public DisplayObjectBase
        {
        public:
            virtual Double GetMouseX() const;
        };

        // src: PC_PDB_2019 0x1421e5ff0
        Double DisplayObject::GetMouseX() const
        {
            MovieImpl* proot = GetMovieImpl();
            {
                Render::PointF a = proot->GetMouseState(0)->GetLastPosition();
                proot->SetNormalizedScreenCoords(a);
                Render::PointF b;
                TransformPointToLocal(&b, a);
                return TwipsToPixels(floor(b.x + 0.5));
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_DisplayObject_GetMouseX

// @f4 0x1421e71b0
namespace ns_Scaleform_GFx_DisplayObjectBase_InvalidateHitResult {
struct UnkObject {
    uint8_t unk00[0x6a];
    uint16_t flags;
};

void Scaleform_GFx_DisplayObjectBase_InvalidateHitResult(UnkObject* obj)
{
    obj->flags &= 0xfff3;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_InvalidateHitResult

// @f4 0x1421e71c0
namespace ns_Scaleform_GFx_DisplayObjectBase_Is3D_bool {
namespace Scaleform {
class WeakPtrProxy;
template<class T, int Stat> class RefCountBaseWeakSupport {
    int RefCount;
    WeakPtrProxy* pWeakProxy;
public:
    virtual ~RefCountBaseWeakSupport();
};
template<class T> class Ptr {
    T* pObject;
public:
    T* GetPtr() const { return pObject; }
};

namespace Render {
class TreeCacheNode;
namespace ContextImpl {
class Context;
class EntryChange;
class EntryData {
protected:
    unsigned short Type;
    unsigned short Flags;
public:
    virtual ~EntryData();
};

class Entry {
    EntryChange* pChange;
    size_t RefCount;
    uintptr_t NativeAndFlags;
    TreeCacheNode* pRenderData;
    Entry* pParent;
    struct PropagateNode {
        PropagateNode* pPrev;
        PropagateNode* pNext;
    } Propagate;
protected:
    const EntryData* GetReadOnlyData() const;
};

struct EntryPage;
enum { EntryPageAlignment = 4096, EntriesPerPage = 72 };
struct SnapshotPage {
    SnapshotPage* pPrev;
    SnapshotPage* pNext;
    EntryPage* pEntryPage;
    SnapshotPage* pOlder;
    SnapshotPage* pNewer;
    EntryData* Data[EntriesPerPage];
};
struct EntryPage {
    EntryPage* pPrev;
    EntryPage* pNext;
    unsigned UseCount;
    Context* pContext;
    SnapshotPage* pActivePage;
    SnapshotPage* pDisplayPage;
    SnapshotPage* pCapturedPage;
    Entry Entries[EntriesPerPage];
};

inline const EntryData* Entry::GetReadOnlyData() const
{
    const EntryPage* page = reinterpret_cast<const EntryPage*>(
        reinterpret_cast<uintptr_t>(this) & ~uintptr_t(EntryPageAlignment - 1));
    unsigned index = static_cast<unsigned>(this - page->Entries);
    return page->pActivePage->Data[index];
}
}

class TreeNode : public ContextImpl::Entry {
public:
    class NodeData : public ContextImpl::EntryData {
        enum { Has3D = 0x200 };
    public:
        bool Is3D() const { return (Flags & Has3D) != 0; }
    };
    bool Is3D() const { return static_cast<const NodeData*>(GetReadOnlyData())->Is3D(); }
};
}

namespace GFx {
class ASMovieRootBase;
class InteractiveObject;
class ResourceId { unsigned Id; };
template<class T> class LogBase {
public:
    virtual ~LogBase();
};
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, 322>,
                          public LogBase<DisplayObjectBase> {
    ASMovieRootBase* pASRoot;
    ResourceId Id;
    int Depth;
    unsigned CreateFrame;
    union {
        InteractiveObject* pParent;
        DisplayObjectBase* pParentChar;
    };
    float LastHitTestX, LastHitTestY;
    Ptr<Render::TreeNode> pRenNode;
public:
    bool Is3D(bool inherit) const;
};

// src: PC_PDB_2019 0x1421e71c0
bool DisplayObjectBase::Is3D(bool inherit) const
{
    bool is3D = pRenNode.GetPtr() && pRenNode.GetPtr()->Is3D();
    if (inherit) {
        if (is3D)
            return true;
        if (pParentChar)
            return pParentChar->Is3D(inherit);
    }
    return is3D;
}
}
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_Is3D_bool

// @f4 0x1421e7240
namespace ns_Scaleform_GFx_DisplayObject_IsAVM1 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};


bool Scaleform_GFx_DisplayObject_IsAVM1(Object* apArg1)
{
    return (apArg1->m20->m20 == 1);
}
}   // namespace ns_Scaleform_GFx_DisplayObject_IsAVM1

// @f4 0x1421e7250
namespace ns_Scaleform_GFx_DisplayObjectBase_IsAncestor {
bool Scaleform_GFx_DisplayObjectBase_IsAncestor(int64_t argument1,int64_t argument2)
{
  int64_t value1;

  value1 = *(int64_t *)(argument2 + 0x38);
  while( true ) {
    if (value1 == 0) {
      return 0;
    }
    if (value1 == argument1) break;
    value1 = *(int64_t *)(value1 + 0x38);
  }
  return 1;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_IsAncestor

// @f4 0x1421e7280
namespace ns_Scaleform_GFx_DisplayObjectBase_IsBatchingDisabled {
struct RefCounted
{
    uint64_t unk00;
    uint64_t refCount;
};

RefCounted* Scaleform_GFx_DisplayObjectBase_GetRenderNode();
bool Scaleform_Render_TreeNode_IsBatchingDisabled(RefCounted* object);
void Scaleform_Render_ContextImpl_Entry_destroyHelper(RefCounted* object);

bool Scaleform_GFx_DisplayObjectBase_IsBatchingDisabled()
{
    RefCounted* object = Scaleform_GFx_DisplayObjectBase_GetRenderNode();
    if (object != 0)
        ++object->refCount;

    bool result = Scaleform_Render_TreeNode_IsBatchingDisabled(object);

    if (object != 0 && --object->refCount == 0)
        Scaleform_Render_ContextImpl_Entry_destroyHelper(object);

    return result;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_IsBatchingDisabled

// @f4 0x1421e7300
namespace ns_Scaleform_GFx_DisplayObjectBase_IsUsedAsMask {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_GFx_DisplayObjectBase_IsUsedAsMask()
{
    return false;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_IsUsedAsMask

// @f4 0x1421e7310
namespace ns_Scaleform_GFx_DisplayObjectBase_IsVerboseAction {
// virtual bool Scaleform::GFx::DisplayObjectBase::IsVerboseAction() const
// src: PC_PDB_2019 0x1421e7310
namespace Scaleform { namespace GFx {

class MovieImpl
{
public:
    char pad[0x2f80];
    unsigned int Flag0 : 2;
    unsigned int VerboseAction : 1;
    bool IsVerboseAction() const { return VerboseAction; }
};

struct MovieDefRootNode;
class ASMovieRootBase
{
public:
    char pad[0x10];
    MovieImpl* pMovieImpl;
};

class DisplayObjectBase
{
public:
    virtual bool IsVerboseAction() const;
    char pad[0x18];
    ASMovieRootBase* pASRoot;
    char pad2[0x10];
    DisplayObjectBase* pParent;
    char pad3[0x6a - 0x40];
    unsigned short Flags2;
    bool IsTopLevel() const { return ((Flags2 >> 7) & 1) != 0; }

    MovieImpl* GetMovieImpl() const
    {
        const DisplayObjectBase* p = this;
        while (p)
        {
            if (p->IsTopLevel())
                return p->pASRoot->pMovieImpl;
            p = p->pParent;
        }
        return 0;
    }
};

// src: PC_PDB_2019 0x1421e7310
bool DisplayObjectBase::IsVerboseAction() const
{
    return GetMovieImpl()->IsVerboseAction();
}

}}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_IsVerboseAction

// @f4 0x1421e7350
namespace ns_Scaleform_GFx_MovieImpl_IsVerboseAction {
// src: PC_PDB_2019 0x1421e7350

namespace Scaleform
{
namespace GFx
{

class MovieImpl
{
public:
    bool IsVerboseAction() const;

    unsigned char m_unk0000[0x2f80];  // 0x0000
    unsigned long Flags;              // 0x2f80
};

}  // namespace GFx
}  // namespace Scaleform

bool Scaleform::GFx::MovieImpl::IsVerboseAction() const
{
    return (Flags >> 2) & 1;
}
}   // namespace ns_Scaleform_GFx_MovieImpl_IsVerboseAction

// @f4 0x1421e7360
namespace ns_Scaleform_GFx_LogBase_IsVerboseActionErrors {
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_GFx_LogBase_IsVerboseActionErrors()
{
    return true;
}
}   // namespace ns_Scaleform_GFx_LogBase_IsVerboseActionErrors

// @f4 0x1421e7370
namespace ns_Scaleform_GFx_DisplayObjectBase_IsVerboseActionErrors {
namespace Scaleform {
class WeakPtrProxy;
class RefCountWeakSupportImpl {
    int refCount;
    WeakPtrProxy* weakProxy;
public:
    virtual ~RefCountWeakSupportImpl();
};
namespace GFx {
template<class T> class LogBase {
public:
    virtual ~LogBase();
    virtual bool IsVerboseActionErrors() const;
};
class MovieImpl {
public:
    bool SuppressesActionErrors() const {
        const unsigned flags = *reinterpret_cast<const unsigned*>(reinterpret_cast<const char*>(this) + 0x2f80);
        return (flags & 0x40) != 0;
    }
};
class ASMovieRootBase {
public:
    MovieImpl* GetMovieImpl() const {
        return *reinterpret_cast<MovieImpl* const*>(reinterpret_cast<const char*>(this) + 0x10);
    }
};
class InteractiveObject;
class DisplayObjectBase : public RefCountWeakSupportImpl, public LogBase<DisplayObjectBase> {
    ASMovieRootBase* movieRoot;
    InteractiveObject* GetParent() const {
        return *reinterpret_cast<InteractiveObject* const*>(reinterpret_cast<const char*>(this) + 0x38);
    }
    bool IsInteractiveObject() const {
        return (*reinterpret_cast<const uint16_t*>(reinterpret_cast<const char*>(this) + 0x6a) & 0x80) != 0;
    }
    MovieImpl* FindMovie() const;
public:
    virtual bool IsVerboseActionErrors() const;
};
class InteractiveObject : public DisplayObjectBase {};

inline MovieImpl* DisplayObjectBase::FindMovie() const
{
    const DisplayObjectBase* object = this;
    while (object) {
        if (object->IsInteractiveObject())
            return object->movieRoot->GetMovieImpl();
        object = object->GetParent();
    }
    return 0;
}

// src: PC_PDB_2019 0x1421e7370
bool DisplayObjectBase::IsVerboseActionErrors() const
{
    return !FindMovie()->SuppressesActionErrors();
}
}}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_IsVerboseActionErrors

// @f4 0x1421e7970
namespace ns_Scaleform_GFx_DisplayObjectBase_LocalToGlobal {
struct Vec2 {
    float x;
    float y;
};

struct Vec3 {
    float x;
    float y;
    float z;
};

void Scaleform_GFx_DisplayObjectBase_Local3DToGlobal(void* self, void* out, Vec3* vec);

void* Scaleform_GFx_DisplayObjectBase_LocalToGlobal(void* self, void* out, const Vec2* src)
{
    Vec3 vec;
    vec.x = src->x;
    vec.y = src->y;
    vec.z = 0.0f;
    Scaleform_GFx_DisplayObjectBase_Local3DToGlobal(self, out, &vec);
    return out;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_LocalToGlobal

// @f4 0x1421e79f0
namespace ns_Scaleform_GFx_DisplayObject_OnEvent {
// src: PC_PDB_2019 0x1421e79f0

namespace Scaleform
{
namespace GFx
{
class EventId;

class DisplayObject
{
public:
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual void reserved3();
    virtual void reserved4();
    virtual void reserved5();
    virtual void reserved6();
    virtual void reserved7();

    virtual bool OnEvent(const EventId& id);

private:
    // The object's state block is not described by the shared headers; the slot
    // number below selects where the event is handled.
    unsigned char m_state[0x65];
    unsigned char m_dispatchSlot;
};
}
}

bool Scaleform::GFx::DisplayObject::OnEvent(const EventId& id)
{
    if (m_dispatchSlot)
    {
        DisplayObject* target = (DisplayObject*)((char*)this + (size_t)m_dispatchSlot * 4);
        return target->OnEvent(id);
    }
    return false;
}
}   // namespace ns_Scaleform_GFx_DisplayObject_OnEvent

// @f4 0x1421e7a10
namespace ns_Scaleform_GFx_DisplayObjectBase_OnEvent {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_GFx_DisplayObjectBase_OnEvent()
{
    return false;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_OnEvent

// @f4 0x1421e7a20
namespace ns_Scaleform_GFx_DisplayObject_OnEventLoad {
// src: PC_PDB_2019 0x1421e7a20

namespace Scaleform
{
namespace GFx
{
class DisplayObject
{
public:
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual void reserved3();
    virtual void reserved4();
    virtual void reserved5();
    virtual void reserved6();
    virtual void reserved7();
    virtual void reserved8();

    virtual void OnEventLoad();

private:
    unsigned char m_state[0x62];
    unsigned short m_flags;
    unsigned char m_gap;
    unsigned char m_dispatchSlot;
};
}
}

void Scaleform::GFx::DisplayObject::OnEventLoad()
{
    m_flags = (unsigned short)(m_flags | 0x2000);
    if (m_dispatchSlot)
    {
        DisplayObject* target = (DisplayObject*)((char*)this + 4 * (size_t)m_dispatchSlot);
        target->OnEventLoad();
    }
}
}   // namespace ns_Scaleform_GFx_DisplayObject_OnEventLoad

// @f4 0x1421e7a50
namespace ns_Scaleform_GFx_DisplayObjectBase_OnEventLoad {
struct FlagsObject
{
    uint8_t unk00[0x6a];
    uint16_t flags;
};

void Scaleform_GFx_DisplayObjectBase_OnEventLoad(FlagsObject* object)
{
    object->flags |= 0x2000;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_OnEventLoad

// @f4 0x1421e7a60
namespace ns_Scaleform_GFx_DisplayObject_OnEventUnload {
typedef void (*Callback1V)(uint64_t);
extern void Scaleform_GFx_DisplayObjectBase_OnEventUnload(void);

void Scaleform_GFx_DisplayObject_OnEventUnload(int64_t argument1)
{
  uint8_t value1;

  Scaleform_GFx_DisplayObjectBase_OnEventUnload();
  if (*(int64_t *)(argument1 + 0x70) != 0) {
    *(uint64_t *)(*(int64_t *)(argument1 + 0x70) + 8) = 0;
  }
  value1 = *(uint8_t *)(argument1 + 0x6d);
  if (value1 == 0) {
    return;
  }
                     ((Callback1V)(*(uint64_t *)(*(int64_t *)(argument1 + (uint64_t)value1 * 4) + 0x50)))((uint64_t)(argument1 + (uint64_t)value1 * 4));
  return;
}
}   // namespace ns_Scaleform_GFx_DisplayObject_OnEventUnload

// @f4 0x1421e7ab0
namespace ns_Scaleform_GFx_DisplayObjectBase_OnEventUnload {
namespace Scaleform {
namespace Render {
class TreeNode;
class TreeContainer;
class FilterSet;
class Context;
template <class T> class Matrix2x4;
template <class T> class Matrix3x4;
template <class T> class Matrix4x4;
template <class T> class Point;
template <class T> class Rect;
enum BlendMode : int;
} // namespace Render
template <class T> class Ptr;
namespace GFx {
class DisplayObjectBase;
class InteractiveObject;
class FontManager;
class MovieDefImpl;
class CharacterDef;
class MovieImpl {
  public:
    void RemoveTopmostLevelCharacter(DisplayObjectBase* character);
};
class ASMovieRootBase {
  public:
    void* vtable;
    int refCount;
    MovieImpl* movieImpl;
    MovieImpl* GetMovieImpl() const { return movieImpl; }
};
class EventId {
  public:
    enum { Event_Unload = 4 };
    unsigned Id, WcharCode, KeyCode;
    union {
        unsigned char AsciiCode, ButtonId;
        unsigned TouchID;
    };
    unsigned char RollOverCnt;
    signed char ControllerIndex;
    unsigned char KeysState;
    signed char MouseWheelDelta;
    EventId(unsigned id)
        : Id(id), WcharCode(0), KeyCode(0), AsciiCode(0), RollOverCnt(0), KeysState(0),
          MouseWheelDelta(0) {
        ControllerIndex = -1;
    }
};
class DisplayObjectBase {
    typedef Render::Matrix2x4<float> Matrix;
    typedef Render::Matrix3x4<float> Matrix3F;
    typedef Render::Matrix4x4<float> Matrix4F;
    typedef Render::Point<float> PointF;
    typedef Render::Rect<float> RectF;
    enum TopMostResult : int;
    struct TopMostDescr;
    virtual ~DisplayObjectBase();
    virtual Ptr<Render::TreeNode> CreateRenderNode(Render::Context&) const = 0;
    virtual const Matrix& GetMatrix() const;
    virtual void SetMatrix(const Matrix&);
    virtual const Matrix3F& GetMatrix3D() const;
    virtual void SetMatrix3D(const Matrix3F&);
    virtual bool GetProjectionMatrix3D(Matrix4F*, bool) const;
    virtual void SetProjectionMatrix3D(const Matrix4F&);
    virtual void ClearProjectionMatrix3D();
    virtual bool GetViewMatrix3D(Matrix3F*, bool) const;
    virtual void SetViewMatrix3D(const Matrix3F&);
    virtual void ClearViewMatrix3D();
    virtual void UpdateViewAndPerspective();
    virtual void UpdateTransform3D();
    virtual bool Has3D();
    virtual Render::BlendMode GetBlendMode() const;
    virtual void SetBlendMode(Render::BlendMode);
    virtual float GetRatio() const;
    virtual void SetRatio(float);
    virtual void SetScale9Grid(const RectF&);
    virtual void PropagateScale9GridExists();
    virtual void SetX(double);
    virtual double GetX() const;
    virtual void SetY(double);
    virtual double GetY() const;
    virtual void SetZ(double);
    virtual double GetZ() const;
    virtual void SetXScale(double);
    virtual double GetXScale() const;
    virtual void SetYScale(double);
    virtual double GetYScale() const;
    virtual void SetZScale(double);
    virtual double GetZScale() const;
    virtual void SetRotation(double);
    virtual double GetRotation() const;
    virtual void SetXRotation(double);
    virtual double GetXRotation() const;
    virtual void SetYRotation(double);
    virtual double GetYRotation() const;
    virtual void SetFOV(double);
    virtual double GetFOV() const;
    virtual void SetFocalLength(double);
    virtual double GetFocalLength() const;
    virtual void SetProjectionCenter(PointF);
    virtual PointF GetProjectionCenter() const;
    virtual void SetWidth(double);
    virtual double GetWidth() const;
    virtual void SetHeight(double);
    virtual double GetHeight() const;
    virtual double GetMouseX() const;
    virtual double GetMouseY() const;
    virtual bool GetAcceptAnimMoves() const;
    virtual bool GetContinueAnimationFlag() const;
    virtual void SetAcceptAnimMoves(bool);
    virtual bool GetCacheAsBitmap() const;
    virtual void SetCacheAsBitmap(bool);
    virtual void SetFilters(const Render::FilterSet*);
    virtual const Render::FilterSet* GetFilters() const;
    virtual void SetVisible(bool);
    virtual bool GetVisible() const;
    virtual void ForceShutdown();
    virtual RectF GetBounds(const Matrix&) const;
    virtual RectF GetRectBounds(const Matrix&) const;
    virtual bool PointTestLocal(const PointF&, unsigned char) const;
    virtual TopMostResult GetTopMostMouseEntity(const PointF&, TopMostDescr*);
    virtual CharacterDef* GetCharacterDef() const = 0;
    virtual MovieDefImpl* GetResourceMovieDef() const;
    virtual FontManager* GetFontManager() const;
    virtual InteractiveObject* GetTopParent(bool) const;
    virtual Render::TreeContainer* GetRenderContainer();
    virtual void Restart();
    virtual void AdvanceFrame(bool, float);
    virtual bool OnEvent(const EventId&);
    virtual void OnEventLoad();
    virtual bool OnUnloading();
    int refCount;
    void* weakProxy;
    void* logVTable;
    ASMovieRootBase* pASRoot;
    unsigned Id;
    int Depth;
    unsigned CreateFrame;
    union {
        InteractiveObject* pParent;
        DisplayObjectBase* pParentChar;
    };
    float LastHitTestX, LastHitTestY;
    Render::TreeNode* pRenNode;
    void* pGeomData;
    void* pPerspectiveData;
    void* pIndXFormData;
    unsigned short ClipDepth, Flags;
    void SetUnloading(bool value = true) { value ? (Flags |= 0x1000) : (Flags &= ~0x1000); }
    bool IsTopmostLevelFlagSet() const { return (Flags & 2) != 0; }
    bool IsUnloaded() const { return (Flags & 16) != 0; }
    bool IsInteractiveObject() const { return (Flags & 128) != 0; }
    InteractiveObject* GetParent() const { return pParent; }
    const InteractiveObject* CharToInteractiveObject_Unsafe() const;
    MovieImpl* FindMovieImpl() const;
    friend class InteractiveObject;

  protected:
    virtual void OnEventUnload();
};
class InteractiveObject : public DisplayObjectBase {
  public:
    MovieImpl* GetMovieImpl() const { return pASRoot->GetMovieImpl(); }
};
inline const InteractiveObject* DisplayObjectBase::CharToInteractiveObject_Unsafe() const {
    return static_cast<const InteractiveObject*>(this);
}
inline MovieImpl* DisplayObjectBase::FindMovieImpl() const {
    const DisplayObjectBase* node = this;
    while (node && !node->IsInteractiveObject())
        node = node->GetParent();
    if (node)
        return node->CharToInteractiveObject_Unsafe()->GetMovieImpl();
    return nullptr;
}
// src: PC_PDB_2019 0x1421e7ab0
void DisplayObjectBase::OnEventUnload() {
    SetUnloading();
    if (IsTopmostLevelFlagSet())
        FindMovieImpl()->RemoveTopmostLevelCharacter(this);
    if (!IsUnloaded()) {
        OnEvent(EventId::Event_Unload);
        Flags |= 0x10;
    }
}
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_OnEventUnload

// @f4 0x1421e7b40
namespace ns_Scaleform_GFx_DisplayObjectBase_OnUnloading {
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_GFx_DisplayObjectBase_OnUnloading()
{
    return true;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_OnUnloading

// @f4 0x1421e7d20
namespace ns_Scaleform_GFx_DisplayObject_ResetClipDepth {
struct ChildList;
struct Group;
struct Child;
struct Item;

Item* Scaleform_GFx_DisplayList_FindDisplayIndex_Scaleform_GFx_DisplayObjectBase(ChildList* list, Child* child);
void Scaleform_GFx_DisplayList_RemoveFromRenderTree(ChildList* list, Group* group, Item* item);
void Scaleform_GFx_DisplayList_InsertIntoRenderTree(ChildList* list, Group* group, Item* item);

// src: reasoned name
struct ChildList {
    char unknown000[8];
};

// src: reasoned name
struct Group {
    char unknown000[0x6a];
    uint16_t flags;
    char unknown06c[0xd8 - 0x6c];
    ChildList children;

    bool IsGroup() const { return (flags >> 9) & 1; }
    Group* AsGroup() { return IsGroup() ? this : 0; }
};

// src: reasoned name
struct Child {
    char unknown000[0x38];
    Group* parent;
    char unknown040[0x28];
    uint16_t pending;
};

// Flushes a child's pending change into its parent group.  src: reasoned name
void Scaleform_GFx_DisplayObject_ResetClipDepth(Child* child)
{
    if (!child->pending)
        return;
    Group* group = child->parent ? child->parent->AsGroup() : 0;
    if (group) {
        Item* item = Scaleform_GFx_DisplayList_FindDisplayIndex_Scaleform_GFx_DisplayObjectBase(&group->children, child);
        Scaleform_GFx_DisplayList_RemoveFromRenderTree(&group->children, group, item);
        child->pending = 0;
        Scaleform_GFx_DisplayList_InsertIntoRenderTree(&group->children, group, item);
        return;
    }
    child->pending = 0;
}
}   // namespace ns_Scaleform_GFx_DisplayObject_ResetClipDepth

// @f4 0x1421e7de0
namespace ns_Scaleform_GFx_CharacterHandle_ResetName {
struct RefCounted;

struct RefObject
{
    void* unk00;
    void* unk08;
    void* unk10;
    int32_t refCount;
};

struct Source
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    RefObject embedded;
};

struct Self
{
    void* unk00;
    void* unk08;
    RefObject* first;
    RefObject* second;
};
void Scaleform_GFx_ASStringNode_ReleaseNode(RefCounted*);

void Scaleform_GFx_CharacterHandle_ResetName(Self* self, Source* source)
{
    RefObject* object = &source->embedded;
    object->refCount += 2;
    RefObject* oldFirst = self->first;
    if (--oldFirst->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((RefCounted*)oldFirst);
    self->first = object;
    if (--object->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((RefCounted*)object);
    object = self->first;
    ++object->refCount;
    RefObject* oldSecond = self->second;
    if (--oldSecond->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((RefCounted*)oldSecond);
    self->second = object;
}
}   // namespace ns_Scaleform_GFx_CharacterHandle_ResetName

// @f4 0x1421e7e40
namespace ns_Scaleform_GFx_CharacterHandle_ResolveCharacter {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace GFx {

class DisplayObject;

struct Resolver
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual DisplayObject* unknown040(const void* handle);
};

struct MovieImpl
{
    uint8_t unknown000[0x18];
    Resolver* resolver;
};

struct CharacterHandle
{
    uint8_t unknown000[8];
    DisplayObject* character;
    uint8_t unknown010[8];
    uint8_t unknown018[8];
};

}
}

Scaleform::GFx::DisplayObject* Scaleform_GFx_CharacterHandle_ResolveCharacter(
    Scaleform::GFx::CharacterHandle const* handle,
    Scaleform::GFx::MovieImpl* movie)
{
    if (handle->character != nullptr)
        return handle->character;
    return movie->resolver->unknown040(&handle->unknown018);
}
}   // namespace ns_Scaleform_GFx_CharacterHandle_ResolveCharacter

// @f4 0x1421e7e60
namespace ns_Scaleform_Render_Matrix2x4_float_Rotation {
namespace Scaleform
{
namespace Render
{

template<typename T>
class Matrix2x4
{
public:
    Matrix2x4() {}

    Matrix2x4(const Matrix2x4& m)
    {
        M[0][0] = m.M[0][0];
        M[0][1] = m.M[0][1];
        M[0][2] = m.M[0][2];
        M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0];
        M[1][1] = m.M[1][1];
        M[1][2] = m.M[1][2];
        M[1][3] = m.M[1][3];
    }

    Matrix2x4(T sx, T shx, T tx, T shy, T sy, T ty)
    {
        M[0][0] = sx;
        M[0][1] = shx;
        M[0][2] = 0;
        M[0][3] = tx;
        M[1][0] = shy;
        M[1][1] = sy;
        M[1][2] = 0;
        M[1][3] = ty;
    }

    static Matrix2x4 Scaling(T sx, T sy) { return Matrix2x4(sx, 0, 0, 0, sy, 0); }

    // Multiplies m in before this matrix (this = this * m).
    Matrix2x4& Prepend(const Matrix2x4& m)
    {
        Matrix2x4 t(*this);
        M[0][0] = t.M[0][0] * m.M[0][0] + t.M[0][1] * m.M[1][0];
        M[1][0] = t.M[1][0] * m.M[0][0] + t.M[1][1] * m.M[1][0];
        M[0][1] = t.M[0][0] * m.M[0][1] + t.M[0][1] * m.M[1][1];
        M[1][1] = t.M[1][0] * m.M[0][1] + t.M[1][1] * m.M[1][1];
        M[1][2] = 0;
        M[0][2] = 0;
        M[0][3] = t.M[0][0] * m.M[0][3] + t.M[0][1] * m.M[1][3] + t.M[0][3];
        M[1][3] = t.M[1][0] * m.M[0][3] + t.M[1][1] * m.M[1][3] + t.M[1][3];
        return *this;
    }

    Matrix2x4& PrependScaling(T sx, T sy)
    {
        return Prepend(Scaling(sx, sy));
    }

    void SetIdentity()
    {
        M[0][0] = 1;
        M[0][1] = 0;
        M[0][2] = 0;
        M[0][3] = 0;
        M[1][0] = 0;
        M[1][1] = 1;
        M[1][2] = 0;
        M[1][3] = 0;
    }

    void SetInverse(const Matrix2x4& m);

    void Invert()
    {
        Matrix2x4 m(*this);
        SetInverse(m);
    }

    Matrix2x4 GetInverse() const
    {
        Matrix2x4 m(*this);
        m.Invert();
        return m;
    }

    // The matrix rotating by angle radians.
    // src: PC_PDB_2019 0x1421e7e60
    static Matrix2x4 Rotation(T angle)
    {
        T cosAngle = cosf(angle);
        T sinAngle = sinf(angle);
        return Matrix2x4(cosAngle, -sinAngle, 0, sinAngle, cosAngle, 0);
    }

    T M[2][4];
};

template Matrix2x4<float> Matrix2x4<float>::Rotation(float angle);

}
}
}   // namespace ns_Scaleform_Render_Matrix2x4_float_Rotation

// @f4 0x1421e7ed0
namespace ns_Scaleform_Render_Matrix3x4_float_RotationX {
namespace Scaleform { namespace Render {

template <class T>
struct Matrix3x4Data
{
    T M[3][4];
};

template <class T>
class Matrix3x4 : public Matrix3x4Data<T>
{
public:
    Matrix3x4() { memset(this->M, 0, sizeof(this->M)); }
    static Matrix3x4<T> RotationX(T angle);
};

// src: PC_PDB_2019 0x1421e7ed0
template <>
Matrix3x4<float> Matrix3x4<float>::RotationX(float angle)
{
    Matrix3x4<float> m;
    float c = cosf(angle);
    float s = sinf(angle);
    m.M[0][0] = 1;
    m.M[0][1] = 0;
    m.M[1][0] = 0;
    m.M[1][1] = c;
    m.M[2][0] = 0;
    m.M[0][2] = 0;
    m.M[2][1] = s;
    m.M[2][2] = c;
    m.M[1][2] = -s;
    return m;
}

} }
}   // namespace ns_Scaleform_Render_Matrix3x4_float_RotationX

// @f4 0x1421e7f50
namespace ns_Scaleform_Render_Matrix3x4_float_RotationY {
namespace Scaleform
{
namespace Render
{

template<typename T>
class Matrix3x4
{
public:
    void Clear() { memset(M, 0, sizeof(M)); }

    // The matrix rotating by angle radians about the y axis.
    // src: PC_PDB_2019 0x1421e7f50
    static Matrix3x4 RotationY(T angle)
    {
        Matrix3x4 m;
        m.Clear();
        T cosAngle = cosf(angle);
        T sinAngle = sinf(angle);
        m.M[0][0] = cosAngle;
        m.M[1][0] = 0;
        m.M[2][0] = -sinAngle;
        m.M[0][1] = 0;
        m.M[1][1] = 1;
        m.M[2][1] = 0;
        m.M[0][2] = sinAngle;
        m.M[1][2] = 0;
        m.M[2][2] = cosAngle;
        return m;
    }

    T M[3][4];
};

template Matrix3x4<float> Matrix3x4<float>::RotationY(float angle);

}
}
}   // namespace ns_Scaleform_Render_Matrix3x4_float_RotationY

// @f4 0x1421e7fd0
namespace ns_Scaleform_Render_Matrix3x4_float_RotationZ {
namespace Scaleform
{
namespace Render
{

template<typename T>
class Matrix3x4
{
public:
    void Clear() { memset(M, 0, sizeof(M)); }

    // The matrix rotating by angle radians about the z axis.
    // src: PC_PDB_2019 0x1421e7fd0
    static Matrix3x4 RotationZ(T angle)
    {
        Matrix3x4 m;
        m.Clear();
        T cosAngle = cosf(angle);
        T sinAngle = sinf(angle);
        m.M[0][0] = cosAngle;
        m.M[1][0] = sinAngle;
        m.M[2][0] = 0;
        m.M[0][1] = -sinAngle;
        m.M[1][1] = cosAngle;
        m.M[2][1] = 0;
        m.M[0][2] = 0;
        m.M[1][2] = 0;
        m.M[2][2] = 1;
        return m;
    }

    T M[3][4];
};

template Matrix3x4<float> Matrix3x4<float>::RotationZ(float angle);

}
}
}   // namespace ns_Scaleform_Render_Matrix3x4_float_RotationZ

// @f4 0x1421e9070
namespace ns_Scaleform_GFx_DisplayObject_SetMaskOwner {
struct Object
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual bool unk270();

    uint8_t unk08_pad[0x70];
    void*   unk78_field;
    uint8_t unk80_pad[0x8];
    uint16_t flags;
};

void Scaleform_GFx_DisplayObject_SetMask(Object* self, int arg);

void Scaleform_GFx_DisplayObject_SetMaskOwner(Object* self, void* value)
{
    if (self->unk78_field != 0)
    {
        if (!self->unk270())
        {
            if (self->unk78_field != 0)
                Scaleform_GFx_DisplayObject_SetMask(self, 0);
        }
    }

    self->unk78_field = value;

    if (value != 0)
        self->flags |= 4;
    else
        self->flags &= 0xFFFB;
}
}   // namespace ns_Scaleform_GFx_DisplayObject_SetMaskOwner

// @f4 0x1421e9470
namespace ns_Scaleform_GFx_DisplayObjectBase_SetMatrix3D {
extern void Scaleform_Render_ContextImpl_Entry_getWritableData(uint64_t, uint64_t);
extern void Scaleform_Render_TreeNode_SetMatrix3D(uint64_t, uint64_t);
extern uint64_t Scaleform_GFx_DisplayObjectBase_GetRenderNode(uint64_t);
extern void Scaleform_GFx_DisplayObjectBase_UpdateViewAndPerspective(uint64_t);

void Scaleform_GFx_DisplayObjectBase_SetMatrix3D(int64_t argument1,uint32_t *argument2)
{
  uint32_t *value1;
  uint64_t value2;

  value1 = *(uint32_t **)(argument1 + 0x60);
  if (value1 == (uint32_t *)0x0) {
    value2 = Scaleform_GFx_DisplayObjectBase_GetRenderNode((uint64_t)(argument1));
    Scaleform_Render_TreeNode_SetMatrix3D((uint64_t)(value2), (uint64_t)(argument2));
    Scaleform_GFx_DisplayObjectBase_UpdateViewAndPerspective((uint64_t)(argument1));
    return;
  }
  *value1 = *argument2;
  value1[1] = argument2[1];
  value1[2] = argument2[2];
  value1[3] = argument2[3];
  value1[4] = argument2[4];
  value1[5] = argument2[5];
  value1[6] = argument2[6];
  value1[7] = argument2[7];
  value1[8] = argument2[8];
  value1[9] = argument2[9];
  value1[10] = argument2[10];
  value1[0xb] = argument2[0xb];
  *(uint8_t *)(*(int64_t *)(argument1 + 0x60) + 0x30) = 1;
  value2 = Scaleform_GFx_DisplayObjectBase_GetRenderNode((uint64_t)(argument1));
  Scaleform_Render_ContextImpl_Entry_getWritableData((uint64_t)(value2), (uint64_t)(1));
  Scaleform_GFx_DisplayObjectBase_UpdateViewAndPerspective((uint64_t)(argument1));
  return;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_SetMatrix3D

// @f4 0x1421e9780
namespace ns_Scaleform_GFx_DisplayObjectBase_SetMatrix {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_DisplayObject.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421e9780
typedef __int64 ptrdiff_t;
extern "C" void* memcpy(void* dst, const void* src, size_t count);
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned short      UInt16;
typedef long                SInt32;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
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
};
}
namespace Scaleform {
struct AllocInfo
{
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
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
class   WeakPtrProxy;
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
protected:
    mutable int    RefCount;
public:
     virtual ~RefCountNTSImplCore();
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
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
protected:
    mutable WeakPtrProxy*   pWeakProxy;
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
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
};
}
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
typedef Point<float> PointF;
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
typedef Matrix2x4<float> Matrix2F;
template<>
class Matrix2x4Data<float>
{
public:
    static const unsigned Rows = 2;
    __declspec(align(16)) float M[Rows][4];
};
}}
namespace Scaleform {
class   AcquireInterface
{
};
class   Waitable : public RefCountBase<Waitable, Stat_Default_Mem>
{
};
class Event : public Waitable, public AcquireInterface
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point3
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
    public:
        Matrix3x4(const Matrix2x4<T> &m);
        void Set(const T *pVals, int count) { ((void)0); memcpy(M, pVals, count*sizeof(T));   }
        void Set(const Matrix3x4 &mat)      { Set(&mat.M[0][0], 12); }
        inline const Matrix3x4&            operator =  (const Matrix3x4 &m)
        {
            Set(m);
            return *this;
        }
    };
    template<typename T>
    inline Matrix3x4<T>::Matrix3x4(const Matrix2x4<T> &m)
    {
        M[0][0] = m.M[0][0];
        M[0][1] = m.M[0][1];
        M[0][2] = m.M[0][2];
        M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0];
        M[1][1] = m.M[1][1];
        M[1][2] = m.M[1][2];
        M[1][3] = m.M[1][3];
        M[2][0] = 0;
        M[2][1] = 0;
        M[2][2] = 1.0f;
        M[2][3] = 0;
    }
    typedef Matrix3x4<float> Matrix3F;
    template<>
    class Matrix3x4Data<float>
    {
    public:
        static const unsigned Rows = 3;
        __declspec(align(16)) float M[Rows][4];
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
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace GFx {
class InteractiveObject;
}}
namespace Scaleform {
namespace GFx {
using Render::Matrix2F;
using Render::Matrix3F;
}}
namespace Scaleform { namespace GFx {
class ResourceId
{
};
class FileTypeConstants
{
};
}}
namespace Scaleform {
namespace GFx {
class StateBag : public FileTypeConstants
{
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
public:
    virtual ~LogBase () ;
};
}}
namespace Scaleform { namespace Render {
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
namespace ContextImpl {
    class Context;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class EntryData;
class Entry
{
protected:
    EntryData*      getWritableData(unsigned changeBits);
};
class EntryData
{
};
struct EntryPageBase : public ListNode<EntryPageBase>
{
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
    typedef ContextImpl::EntryData      EntryData;
};
}}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
public:
    class NodeData : public Context::EntryData
    {
    };
    inline NodeData* GetWritableData(unsigned cb) { return (NodeData*)Entry::getWritableData(cb); }
    void            SetMatrix(const Matrix2F& m);
};
}}
namespace Scaleform {
namespace GFx {
class ASMovieRootBase;
}}
namespace Scaleform {
namespace GFx {
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
                          public LogBase<DisplayObjectBase>
{
public:
    typedef Matrix2F                    Matrix;
    struct GeomDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
    struct IndirectTransformDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
        Matrix3F OrigTransformMatrix;
    };
    struct PerspectiveDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
public:
    virtual void            SetMatrix(const Matrix& m);
    virtual void            UpdateViewAndPerspective();
    Render::TreeNode*       GetRenderNode() const;
public:
protected:
    ASMovieRootBase*        pASRoot;
    ResourceId              Id;
    int                     Depth;
    unsigned                CreateFrame;
    union
    {
        InteractiveObject*  pParent;
        DisplayObjectBase*  pParentChar;
    };
    mutable float           LastHitTestX;
    mutable Ptr<Render::TreeNode> pRenNode;
    GeomDataType*           pGeomData;
    PerspectiveDataType*    pPerspectiveData;
    IndirectTransformDataType* pIndXFormData;
};
}}
namespace Scaleform { namespace GFx {
void DisplayObjectBase::SetMatrix(const Matrix& m)
{
    if (!pIndXFormData)
        GetRenderNode()->SetMatrix(m);
    else
    {
        pIndXFormData->OrigTransformMatrix = m;
        GetRenderNode()->GetWritableData(Render::Change_Matrix);
    }
    DisplayObjectBase::UpdateViewAndPerspective();
}
}}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_SetMatrix

// @f4 0x1421e9980
namespace ns_Scaleform_GFx_CharacterHandle_SetOriginalName {
namespace Scaleform { namespace GFx
{
    class ASStringManager;

    class ASStringNode
    {
    public:
        void AddRef() { RefCount++; }
        void Release()
        {
            if (--RefCount == 0)
                ReleaseNode();
        }

        void ReleaseNode();

        const char*      pData;
        ASStringManager* pManager;
        ASStringNode*    pNextAlloc;
        uint32_t         RefCount;
        uint32_t         HashFlags;
        uint32_t         Size;
    };

    class ASConstString
    {
    protected:
        void AssignNode(ASStringNode* pnode) const
        {
            pnode->AddRef();
            pNode->Release();
            pNode = pnode;
        }

        mutable ASStringNode* pNode;
    };

    class ASString : public ASConstString
    {
    public:
        void operator=(const ASString& src) { AssignNode(src.pNode); }
    };
} }

namespace Scaleform { namespace GFx
{
    class DisplayObject;

    class CharacterHandle
    {
    public:
        void SetOriginalName(const ASString& on);

        int            RefCount;
        DisplayObject* pCharacter;
        ASString       Name;
        ASString       NamePath;
        ASString       OriginalName;
    };

    // src: PC_PDB_2019 0x1421e9980
    void CharacterHandle::SetOriginalName(const ASString& on)
    {
        OriginalName = on;
    }
} }
}   // namespace ns_Scaleform_GFx_CharacterHandle_SetOriginalName

// @f4 0x1421e99b0
namespace ns_Scaleform_GFx_DisplayObject_SetOriginalName {
extern void Scaleform_GFx_ASStringNode_ReleaseNode(void);
extern uint64_t Scaleform_GFx_DisplayObject_CreateCharacterHandle(uint64_t);
extern void Scaleform_GFx_DisplayObject_SetName(void);

void Scaleform_GFx_DisplayObject_SetOriginalName(int64_t argument1,int64_t *argument2)
{
  int *value1;
  int64_t value2;
  int64_t value3;

  Scaleform_GFx_DisplayObject_SetName();
  value3 = *(int64_t *)(argument1 + 0x70);
  if ((value3 == 0) && (value3 = Scaleform_GFx_DisplayObject_CreateCharacterHandle((uint64_t)(argument1)), value3 == 0)) {
    return;
  }
  value2 = *argument2;
  value1 = (int *)(value2 + 0x18);
  *value1 = *value1 + 1;
  value1 = (int *)(*(int64_t *)(value3 + 0x20) + 0x18);
  *value1 = *value1 + -1;
  if (*value1 == 0) {
    Scaleform_GFx_ASStringNode_ReleaseNode();
  }
  *(int64_t *)(value3 + 0x20) = value2;
  return;
}
}   // namespace ns_Scaleform_GFx_DisplayObject_SetOriginalName

// @f4 0x1421e9b80
namespace ns_Scaleform_GFx_DisplayObjectBase_SetProjectionMatrix3D {
namespace Scaleform {
namespace Render {

template <class T> class Matrix4x4;

namespace ContextImpl {

class EntryData;

struct SnapshotPage {
    uint8_t links[0x28];
    EntryData* Entries[72];
};

class Entry {
public:
    const EntryData* GetData() const;

private:
    uint8_t state[0x38];
};

struct EntryPage {
    uint8_t links[0x20];
    SnapshotPage* pSnapshot;
    uint8_t snapshotState[0x10];
    Entry Entries[72];
};

inline const EntryData* Entry::GetData() const
{
    const EntryPage* page = reinterpret_cast<const EntryPage*>(reinterpret_cast<uintptr_t>(this) & ~uintptr_t(4095));
    const unsigned index = static_cast<unsigned>(this - page->Entries);
    return page->pSnapshot->Entries[index];
}

class EntryData {
    uint8_t state[0xa];

protected:
    unsigned short renderFlags : 9;
    unsigned short is3D : 1;
    unsigned short matrixFlags : 2;
    unsigned short hasProjectionMatrix3D : 1;
};

} // namespace ContextImpl

class TreeNode : public ContextImpl::Entry {
    class NodeData : public ContextImpl::EntryData {
    public:
        bool Is3D() const { return is3D; }
        bool HasProjectionMatrix3D() const { return hasProjectionMatrix3D; }
    };

public:
    bool Is3D() const { return static_cast<const NodeData*>(GetData())->Is3D(); }
    bool HasProjectionMatrix3D() const { return static_cast<const NodeData*>(GetData())->HasProjectionMatrix3D(); }
    void SetProjectionMatrix3D(const Matrix4x4<float>& matrix);
};

} // namespace Render

namespace GFx {

class DisplayObjectBase;
class DisplayObjContainer;

class MovieImpl {
public:
    struct LevelInfo {
        int Level;
        DisplayObjContainer* pSprite;
    };

    uint8_t movieState[0x58];
    LevelInfo* LevelMovies;
    uint8_t levelState[0x28];
    Render::TreeNode* pRenderRoot;
    uint8_t renderState[8];
    Render::TreeNode* pTopmostRoot;
};

class ASMovieRootBase {
public:
    uint8_t rootState[0x10];
    MovieImpl* pMovieImpl;
};

class DisplayObjectBase {
public:
    virtual void SetProjectionMatrix3D(const Render::Matrix4x4<float>& matrix);

    Render::TreeNode* GetRenderNode() const;
    bool Is3D() const { return pRenderNode && pRenderNode->Is3D(); }
    MovieImpl* GetMovieImpl() const { return pASRoot->pMovieImpl; }

private:
    struct PerspectiveDataType;

    uint8_t displayState[0x18];
    ASMovieRootBase* pASRoot;
    uint8_t rootState[0x10];
    DisplayObjContainer* pParent;
    uint8_t parentState[8];
    Render::TreeNode* pRenderNode;
    uint8_t renderState[8];
    PerspectiveDataType* pPerspectiveData;
};

class DisplayObjContainer : public DisplayObjectBase {};

// src: PC_PDB_2019 0x1421e9b80
void DisplayObjectBase::SetProjectionMatrix3D(const Render::Matrix4x4<float>& matrix)
{
    const bool hasProjection = pRenderNode && pRenderNode->HasProjectionMatrix3D();
    if (!pParent || !pParent->Is3D() || pParent->pPerspectiveData || hasProjection) {
        GetRenderNode()->SetProjectionMatrix3D(matrix);
        MovieImpl* movie = GetMovieImpl();
        if (movie && movie->LevelMovies[0].pSprite == this) {
            movie->pRenderRoot->SetProjectionMatrix3D(matrix);
            movie->pTopmostRoot->SetProjectionMatrix3D(matrix);
        }
    }
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_SetProjectionMatrix3D

// @f4 0x1421e9ca0
namespace ns_Scaleform_GFx_DisplayObjectBase_SetRendererFloat {
namespace Scaleform {
namespace Render {
namespace ContextImpl {
class Entry
{
public:
    void Release() { if (--RefCount == 0) destroyHelper(); }
    void AddRef() { ++RefCount; }
protected:
    void destroyHelper() throw();
private:
    uint64_t pad;
    uint64_t RefCount;
};
}

class TreeNode : public ContextImpl::Entry
{
public:
    void SetRendererFloat(float f);
};
}

namespace GFx {

class DisplayObjectBase
{
public:
    Render::TreeNode* GetRenderNode() const;
    void SetRendererFloat(float fl);
};

// src: PC_PDB_2019 0x1421e9ca0
void DisplayObjectBase::SetRendererFloat(float fl)
{
    Render::TreeNode* node = GetRenderNode();
    if (node)
        node->AddRef();
    node->SetRendererFloat(fl);
    if (node)
        node->Release();
}

}
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_SetRendererFloat

// @f4 0x1421e9cf0
namespace ns_Scaleform_GFx_DisplayObjectBase_SetRendererString {
extern void Scaleform_Render_ContextImpl_Entry_destroyHelper(uint64_t);
extern void Scaleform_Render_TreeNode_SetRendererString(uint64_t, uint64_t);
extern uint64_t Scaleform_GFx_DisplayObjectBase_GetRenderNode(void);

void Scaleform_GFx_DisplayObjectBase_SetRendererString(uint64_t argument1,uint64_t argument2)
{
  int64_t *value1;
  int64_t value2;

  value2 = Scaleform_GFx_DisplayObjectBase_GetRenderNode();
  if (value2 != 0) {
    *(int64_t *)(value2 + 8) = *(int64_t *)(value2 + 8) + 1;
  }
  Scaleform_Render_TreeNode_SetRendererString((uint64_t)(value2), (uint64_t)(argument2));
  if (value2 != 0) {
    value1 = (int64_t *)(value2 + 8);
    *value1 = *value1 + -1;
    if (*value1 == 0) {
      Scaleform_Render_ContextImpl_Entry_destroyHelper((uint64_t)(value2));
    }
  }
  return;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_SetRendererString

// @f4 0x1421ea080
namespace ns_Scaleform_GFx_DisplayObjectBase_SetScale9Grid {
extern void Scaleform_Render_TreeNode_SetScale9Grid(uint64_t, uint64_t);
extern uint64_t Scaleform_GFx_DisplayObjectBase_GetRenderNode(void);

void Scaleform_GFx_DisplayObjectBase_SetScale9Grid(uint64_t argument1,uint64_t argument2)
{
  uint64_t value1;

  value1 = Scaleform_GFx_DisplayObjectBase_GetRenderNode();
  Scaleform_Render_TreeNode_SetScale9Grid((uint64_t)(value1), (uint64_t)(argument2));
  return;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_SetScale9Grid

// @f4 0x1421ea810
namespace ns_Scaleform_GFx_DisplayObjectBase_SetVisibleFlag {
// void Scaleform::GFx::DisplayObjectBase::SetVisibleFlag(bool v)
// src: PC_PDB_2019 0x1421ea810
namespace Scaleform {
namespace Render { class TreeNode { public: void SetVisible(bool visible); }; }
namespace GFx {

class DisplayObjectBase
{
public:
    enum { Mask_Visible = 0x4000 };
    char pad[0x48];
    Render::TreeNode* pRenNode;
    char pad2[0x6a - 0x50];
    unsigned short Flags;

    Render::TreeNode* GetRenderNode() const;
    void SetVisibleFlag(bool v);
};

// src: PC_PDB_2019 0x1421ea810
void DisplayObjectBase::SetVisibleFlag(bool v)
{
    if (v)
    {
        Flags |= Mask_Visible;
        if (pRenNode)
            pRenNode->SetVisible(v);
    }
    else
    {
        Flags &= ~Mask_Visible;
        GetRenderNode()->SetVisible(false);
    }
}

}}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_SetVisibleFlag

// @f4 0x1421eaeb0
namespace ns_Scaleform_GFx_DisplayObjectBase_SetXRotation {

namespace Scaleform {
namespace Render { class TreeNode; }
namespace GFx {
class InteractiveObject;
class MovieImpl {
public:
    struct Methods {
        void* preceding[70];
        bool (MovieImpl::*GetMovieFlagBit0)() const;
    };
    const Methods* methods;
};
class ASMovieRootBase {
public:
    void* vtable;
    int refCount;
    MovieImpl* movieImpl;
    void* asSupport;
    unsigned char avmVersion;
};
class DisplayObjectBase {
public:
    struct GeomDataType {
        int X, Y;
        double XScale, YScale, Rotation;
        float originalMatrix[2][4];
        double Z, ZScale, XRotation, YRotation;
    };
    struct Methods {
        void* beforeTransform[13];
        void (DisplayObjectBase::*UpdateTransform3D)();
        void* beforeAnimation[39];
        void (DisplayObjectBase::*SetAcceptAnimMoves)(bool);
    };
    struct Dispatch { const Methods* methods; };
    int refCount;
    void* weakProxy;
    void* logVTable;
    ASMovieRootBase* pASRoot;
    unsigned Id;
    int Depth;
    unsigned CreateFrame;
    InteractiveObject* pParent;
    float LastHitTestX, LastHitTestY;
    Render::TreeNode* pRenNode;
    GeomDataType* pGeomData;

    void EnsureGeomDataCreated();
    virtual void SetXRotation(double rotation);
};

union RotationBits { double number; uint64_t bits; };
static inline bool IsNaN(double value)
{
    RotationBits rep = { value };
    const uint64_t exponent = 0x7ff0000000000000ULL & rep.bits;
    const uint64_t fraction = rep.bits & 0xfffffffffffffULL;
    if (0x7ff0000000000000ULL == exponent)
        return fraction != 0;
    return false;
}

// src: PC_PDB_2019 0x1421eaeb0
void DisplayObjectBase::SetXRotation(double rotation)
{
    if (IsNaN(rotation))
        return;

    const Dispatch* dispatch = reinterpret_cast<const Dispatch*>(this);
    if (pASRoot && (pASRoot->movieImpl->*pASRoot->movieImpl->methods->GetMovieFlagBit0)())
        EnsureGeomDataCreated();
    else
        (this->*dispatch->methods->SetAcceptAnimMoves)(false);

    if (pASRoot->avmVersion == 1) {
        double angle = fmod(rotation, 360.0);
        if (angle > 180.0)
            angle -= 360.0;
        else if (angle < -180.0)
            angle += 360.0;
        pGeomData->XRotation = angle;
    } else {
        pGeomData->XRotation = rotation;
    }
    (this->*dispatch->methods->UpdateTransform3D)();
}
}
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_SetXRotation

// @f4 0x1421eb410
namespace ns_Scaleform_GFx_DisplayObjectBase_SetYRotation {

namespace Scaleform {
namespace Render { class TreeNode; }
namespace GFx {
class InteractiveObject;
class MovieImpl {
public:
    struct Methods {
        void* preceding[70];
        bool (MovieImpl::*GetMovieFlagBit0)() const;
    };
    const Methods* methods;
};
class ASMovieRootBase {
public:
    void* vtable;
    int refCount;
    MovieImpl* movieImpl;
    void* asSupport;
    unsigned char avmVersion;
};
class DisplayObjectBase {
public:
    struct GeomDataType {
        int X, Y;
        double XScale, YScale, Rotation;
        float originalMatrix[2][4];
        double Z, ZScale, XRotation, YRotation;
    };
    struct Methods {
        void* beforeTransform[13];
        void (DisplayObjectBase::*UpdateTransform3D)();
        void* beforeAnimation[39];
        void (DisplayObjectBase::*SetAcceptAnimMoves)(bool);
    };
    struct Dispatch { const Methods* methods; };
    int refCount;
    void* weakProxy;
    void* logVTable;
    ASMovieRootBase* pASRoot;
    unsigned Id;
    int Depth;
    unsigned CreateFrame;
    InteractiveObject* pParent;
    float LastHitTestX, LastHitTestY;
    Render::TreeNode* pRenNode;
    GeomDataType* pGeomData;

    void EnsureGeomDataCreated();
    virtual void SetYRotation(double rotation);
};

union RotationBits { double number; uint64_t bits; };
static inline bool IsNaN(double value)
{
    RotationBits rep = { value };
    const uint64_t exponent = 0x7ff0000000000000ULL & rep.bits;
    const uint64_t fraction = rep.bits & 0xfffffffffffffULL;
    if (0x7ff0000000000000ULL == exponent)
        return fraction != 0;
    return false;
}

// src: PC_PDB_2019 0x1421eb410
void DisplayObjectBase::SetYRotation(double rotation)
{
    if (IsNaN(rotation))
        return;

    const Dispatch* dispatch = reinterpret_cast<const Dispatch*>(this);
    if (pASRoot && (pASRoot->movieImpl->*pASRoot->movieImpl->methods->GetMovieFlagBit0)())
        EnsureGeomDataCreated();
    else
        (this->*dispatch->methods->SetAcceptAnimMoves)(false);

    if (pASRoot->avmVersion == 1) {
        double angle = fmod(rotation, 360.0);
        if (angle > 180.0)
            angle -= 360.0;
        else if (angle < -180.0)
            angle += 360.0;
        pGeomData->YRotation = angle;
    } else {
        pGeomData->YRotation = rotation;
    }
    (this->*dispatch->methods->UpdateTransform3D)();
}
}
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_SetYRotation

// @f4 0x1421eb7a0
namespace ns_Scaleform_GFx_DisplayObjectBase_SetZ {
namespace Scaleform {
namespace GFx {

class MovieImpl {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual bool IsAS3();
};

class ASMovieRootBase {
public:
    uint8_t pad00[0x10];
    MovieImpl* pMovieImpl;
};

class DisplayObjectBase {
public:
    struct GeomDataType {
        uint8_t pad00[0x40];
        double Z;
    };

    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void UpdateViewAndPerspective();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void SetAcceptAnimMoves(bool accept);
    virtual void SetZ(double z);

    void EnsureGeomDataCreated();

    uint8_t pad08[0x18];
    ASMovieRootBase* pASRoot;
    uint8_t pad28[0x28];
    GeomDataType* pGeomData;
};

static inline bool IsNaN(double v) {
    union {
        double d;
        uint64_t u;
    } bits;
    bits.d = v;
    return ((bits.u & 0x7ff0000000000000ULL) == 0x7ff0000000000000ULL) &&
           ((bits.u & 0x000fffffffffffffULL) != 0);
}

static inline bool IsNEGATIVE_INFINITY(double v) {
    union {
        double d;
        uint64_t u;
    } bits;
    bits.d = v;
    return bits.u == 0xfff0000000000000ULL;
}

static inline bool IsPOSITIVE_INFINITY(double v) {
    union {
        double d;
        uint64_t u;
    } bits;
    bits.d = v;
    return bits.u == 0x7ff0000000000000ULL;
}

// src: PC_PDB_2019 0x1421eb7a0
void DisplayObjectBase::SetZ(double z) {
    if (IsNaN(z)) {
        return;
    }
    if (IsNEGATIVE_INFINITY(z) || IsPOSITIVE_INFINITY(z)) {
        z = 0.0;
    }
    if (pASRoot && pASRoot->pMovieImpl->IsAS3()) {
        EnsureGeomDataCreated();
    } else {
        SetAcceptAnimMoves(false);
    }
    pGeomData->Z = z;
    UpdateViewAndPerspective();
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_SetZ

// @f4 0x1421eb860
namespace ns_Scaleform_GFx_DisplayObjectBase_SetZScale {
namespace Scaleform { namespace GFx {

class MovieImpl
{
public:
    virtual void Dummy0();
    virtual void Dummy1();
    virtual void Dummy2();
    virtual void Dummy3();
    virtual void Dummy4();
    virtual void Dummy5();
    virtual void Dummy6();
    virtual void Dummy7();
    virtual void Dummy8();
    virtual void Dummy9();
    virtual void Dummy10();
    virtual void Dummy11();
    virtual void Dummy12();
    virtual void OnTransformChanged();
    virtual void Dummy14();
    virtual void Dummy15();
    virtual void Dummy16();
    virtual void Dummy17();
    virtual void Dummy18();
    virtual void Dummy19();
    virtual void Dummy20();
    virtual void Dummy21();
    virtual void Dummy22();
    virtual void Dummy23();
    virtual void Dummy24();
    virtual void Dummy25();
    virtual void Dummy26();
    virtual void Dummy27();
    virtual void Dummy28();
    virtual void Dummy29();
    virtual void Dummy30();
    virtual void Dummy31();
    virtual void Dummy32();
    virtual void Dummy33();
    virtual void Dummy34();
    virtual void Dummy35();
    virtual void Dummy36();
    virtual void Dummy37();
    virtual void Dummy38();
    virtual void Dummy39();
    virtual void Dummy40();
    virtual void Dummy41();
    virtual void Dummy42();
    virtual void Dummy43();
    virtual void Dummy44();
    virtual void Dummy45();
    virtual void Dummy46();
    virtual void Dummy47();
    virtual void Dummy48();
    virtual void Dummy49();
    virtual void Dummy50();
    virtual void Dummy51();
    virtual void Dummy52();
    virtual void SetPerspectiveEnabled(bool enabled);
    virtual void Dummy54();
    virtual void Dummy55();
    virtual void Dummy56();
    virtual void Dummy57();
    virtual void Dummy58();
    virtual void Dummy59();
    virtual void Dummy60();
    virtual void Dummy61();
    virtual void Dummy62();
    virtual void Dummy63();
    virtual void Dummy64();
    virtual void Dummy65();
    virtual void Dummy66();
    virtual void Dummy67();
    virtual void Dummy68();
    virtual void Dummy69();
    virtual bool IsAvm2Enabled();
};

struct ASMovieRootBase
{
    char pad[0x10];
    MovieImpl* pMovieImpl;
};

struct GeomDataType
{
    char pad[0x48];
    double ZScale;
};

class DisplayObjectBase
{
public:
    virtual void Dummy0();
    virtual void Dummy1();
    virtual void Dummy2();
    virtual void Dummy3();
    virtual void Dummy4();
    virtual void Dummy5();
    virtual void Dummy6();
    virtual void Dummy7();
    virtual void Dummy8();
    virtual void Dummy9();
    virtual void Dummy10();
    virtual void Dummy11();
    virtual void Dummy12();
    virtual void OnTransformChanged();
    virtual void Dummy14();
    virtual void Dummy15();
    virtual void Dummy16();
    virtual void Dummy17();
    virtual void Dummy18();
    virtual void Dummy19();
    virtual void Dummy20();
    virtual void Dummy21();
    virtual void Dummy22();
    virtual void Dummy23();
    virtual void Dummy24();
    virtual void Dummy25();
    virtual void Dummy26();
    virtual void Dummy27();
    virtual void Dummy28();
    virtual void Dummy29();
    virtual void Dummy30();
    virtual void Dummy31();
    virtual void Dummy32();
    virtual void Dummy33();
    virtual void Dummy34();
    virtual void Dummy35();
    virtual void Dummy36();
    virtual void Dummy37();
    virtual void Dummy38();
    virtual void Dummy39();
    virtual void Dummy40();
    virtual void Dummy41();
    virtual void Dummy42();
    virtual void Dummy43();
    virtual void Dummy44();
    virtual void Dummy45();
    virtual void Dummy46();
    virtual void Dummy47();
    virtual void Dummy48();
    virtual void Dummy49();
    virtual void Dummy50();
    virtual void Dummy51();
    virtual void Dummy52();
    virtual void SetPerspectiveEnabled(bool enabled);
    virtual void Dummy54();
    virtual void Dummy55();
    virtual void Dummy56();
    virtual void Dummy57();
    virtual void Dummy58();
    virtual void Dummy59();
    virtual void Dummy60();
    virtual void Dummy61();
    virtual void Dummy62();
    virtual void Dummy63();
    virtual void Dummy64();
    virtual void Dummy65();
    virtual void Dummy66();
    virtual void Dummy67();
    virtual void Dummy68();
    virtual void Dummy69();
    virtual void SetZScale(double zscale);
    void EnsureGeomDataCreated();

    char pad08[0x18];
    ASMovieRootBase* pASRoot;       // 0x20
    char pad28[0x28];
    GeomDataType* pGeomData;        // 0x50
};

union DoubleBits { double d; unsigned long long i; };
static inline bool IsNaN(double v)
{
    DoubleBits u; u.d = v;
    return (u.i & 0x7ff0000000000000ULL) == 0x7ff0000000000000ULL && (u.i & 0xfffffffffffffULL) != 0;
}
static inline bool IsNegInf(double v) { DoubleBits u; u.d = v; return u.i == 0xfff0000000000000ULL; }
static inline bool IsPosInf(double v) { DoubleBits u; u.d = v; return u.i == 0x7ff0000000000000ULL; }

// src: PC_PDB_2019 0x1421eb860
void DisplayObjectBase::SetZScale(double zscale)
{
    if (IsNaN(zscale) || IsNegInf(zscale) || IsPosInf(zscale))
        return;
    if (pASRoot && pASRoot->pMovieImpl->IsAvm2Enabled())
        EnsureGeomDataCreated();
    else
        SetPerspectiveEnabled(false);
    pGeomData->ZScale = zscale;
    OnTransformChanged();
}

}}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_SetZScale

// @f4 0x1421eb960
namespace ns_Scaleform_Render_Matrix4x4_float_TransformHomogeneous {
namespace Scaleform
{
namespace Render
{

template<typename T>
class Point3
{
public:
    Point3(T x0, T y0, T z0) : x(x0), y(y0), z(z0) {}

    T x;
    T y;
    T z;
};

template<typename T>
class Matrix4x4
{
public:
    // Transforms p as (x, y, z, 1) and divides by the resulting w.
    // src: PC_PDB_2019 0x1421eb960
    Point3<T> TransformHomogeneous(const Point3<T>& p) const
    {
        T w = M[3][0] * p.x + M[3][1] * p.y + M[3][2] * p.z + M[3][3];
        return Point3<T>((M[0][0] * p.x + M[0][1] * p.y + M[0][2] * p.z + M[0][3]) / w,
                         (M[1][0] * p.x + M[1][1] * p.y + M[1][2] * p.z + M[1][3]) / w,
                         (M[2][0] * p.x + M[2][1] * p.y + M[2][2] * p.z + M[2][3]) / w);
    }

    T M[4][4];
};

template Point3<float> Matrix4x4<float>::TransformHomogeneous(const Point3<float>& p) const;

}
}
}   // namespace ns_Scaleform_Render_Matrix4x4_float_TransformHomogeneous

// @f4 0x1421ec060
namespace ns_Scaleform_GFx_DisplayObject_TransformPointToLocalAndCheckBounds {
namespace Scaleform
{
    namespace Render
    {
        template <class T>
        class Point
        {
        public:
            Point() {}
            Point(const Point<T>& pt) : x(pt.x), y(pt.y) {}
            void Offset(T dx, T dy) { x += dx; y += dy; }
            const Point<T>& operator=(const Point<T>& pt) { x = pt.x; y = pt.y; return *this; }

            T x;
            T y;
        };

        template <class T>
        class Rect
        {
        public:
            T Width() const { return x2 - x1; }
            T Height() const { return y2 - y1; }

            T x1, y1, x2, y2;
        };

        template <class T> class Matrix2x4;
    }

    namespace GFx
    {
        class DisplayObjectBase
        {
        public:
            void TransformPointToLocal(Render::Point<float>* p, const Render::Point<float>& pt,
                bool bPtInParentSpace, const Render::Matrix2x4<float>* mat) const;
        };

        class DisplayObject : public DisplayObjectBase
        {
        public:
            struct ScrollRectInfo
            {
                Render::Rect<double> Rectangle;
            };

            bool TransformPointToLocalAndCheckBounds(Render::Point<float>* p, const Render::Point<float>& pt,
                bool bPtInParentSpace, const Render::Matrix2x4<float>* mat) const;

            char pad0[0x80];
            ScrollRectInfo* pScrollRect;   // +0x80
        };

        // src: PC_PDB_2019 0x1421ec060
        bool DisplayObject::TransformPointToLocalAndCheckBounds(Render::Point<float>* p, const Render::Point<float>& pt,
            bool bPtInParentSpace, const Render::Matrix2x4<float>* mat) const
        {
            if (pScrollRect)
            {
                Render::Point<float> pt2;
                TransformPointToLocal(&pt2, pt, bPtInParentSpace, mat);
                *p = pt2;
                p->Offset((float)pScrollRect->Rectangle.x1, (float)pScrollRect->Rectangle.y1);
                if (pt2.x < 0 || pt2.y < 0 || pt2.x > pScrollRect->Rectangle.Width() || pt2.y > pScrollRect->Rectangle.Height())
                    return false;
            }
            else
                TransformPointToLocal(p, pt, bPtInParentSpace, mat);
            return true;
        }
    }
}
}   // namespace ns_Scaleform_GFx_DisplayObject_TransformPointToLocalAndCheckBounds

// @f4 0x1421ec130
namespace ns_Scaleform_Render_Matrix3x4_float_Translation {
struct Object {
    float m00;
    float m01;
    float m02;
    float m03;
    float m10;
    float m11;
    float m12;
    float m13;
    float m20;
    float m21;
    float m22;
    float m23;
};

Object* Scaleform_Render_Matrix3x4_float_Translation(Object* matrix, float x, float y, float z)
{
    memset(matrix, 0, 0x30);
    matrix->m03 = x;
    matrix->m13 = y;
    matrix->m23 = z;
    matrix->m00 = 1.0f;
    matrix->m11 = 1.0f;
    matrix->m22 = 1.0f;
    return matrix;
}
}   // namespace ns_Scaleform_Render_Matrix3x4_float_Translation

// @f4 0x142b1af50
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_GFx_DisplayObject {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Scaleform_Render_Matrix3x4_float_Identity;

// Sets the global matrix to identity.
void init_Scaleform_Render_Matrix3x4_float_Identity_GFx_DisplayObject()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_GFx_DisplayObject
