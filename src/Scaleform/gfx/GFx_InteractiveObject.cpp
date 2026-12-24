// Functions of Scaleform/gfx/GFx_InteractiveObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <string.h>

// @f4 0x142203d50
namespace ns_Scaleform_GFx_InteractiveObject_ctor {
// GFx::InteractiveObject vftables (DisplayObject part, second part)
extern const void* const Scaleform_GFx_InteractiveObject_vftable[];
extern const void* const Scaleform_GFx_InteractiveObject_vftable_2[];

namespace Scaleform
{
    template <class C>
    class Ptr
    {
    public:
        Ptr(C* p)
        {
            if (p)
                p->AddRef();
            pObject = p;
        }

        C* pObject;
    };

    namespace GFx
    {
        class ASMovieRootBase;
        class InteractiveObject;

        class Resource
        {
        public:
            void AddRef();
        };

        class MovieDefImpl : public Resource
        {
        };

        class ResourceId
        {
        public:
            ResourceId(const ResourceId& src) : Id(src.Id) {}

            unsigned long Id;
        };

        // stand-in without virtuals: the game's vftables here have no symbol-map names,
        // so the ctors store them by hand.
        class DisplayObject
        {
        public:
            enum
            {
                Mask_InteractiveObject = 0x80
            };

            DisplayObject(ASMovieRootBase* pasRoot, InteractiveObject* pparent, ResourceId id);

            void SetInteractiveObjectFlag() { Flags |= Mask_InteractiveObject; }

            const void* const* vfptr;
            void* unk08[2];
            const void* const* vfptr18;
            void* unk20[9];
            unsigned short unk68;
            unsigned short Flags;
            unsigned int unk6c;
            void* unk70[4];
        };

        class InteractiveObject : public DisplayObject
        {
        public:
            InteractiveObject(MovieDefImpl* pbindingDefImpl, ASMovieRootBase* pasRoot, InteractiveObject* pparent, ResourceId id);

            InteractiveObject* pPlayNext;
            InteractiveObject* pPlayPrev;
            InteractiveObject* pPlayNextOpt;
            InteractiveObject* pPlayPrevOpt;
            Ptr<MovieDefImpl> pDefImpl;
            unsigned long Flags;
            short TabIndex;
            unsigned short FocusGroupMask;
            unsigned char RollOverCnt;
            void (*pDisplayCallback)(void*);
            void* DisplayCallbackUserPtr;
        };

        // src: PC_PDB_2019 0x142203d50
        InteractiveObject::InteractiveObject(MovieDefImpl* pbindingDefImpl, ASMovieRootBase* pasRoot, InteractiveObject* pparent, ResourceId id)
            : DisplayObject(pasRoot, pparent, id),
              pDefImpl((vfptr = Scaleform_GFx_InteractiveObject_vftable, vfptr18 = Scaleform_GFx_InteractiveObject_vftable_2, pbindingDefImpl)),
              Flags(0x10), TabIndex(0), FocusGroupMask(0), RollOverCnt(0), pDisplayCallback(0), DisplayCallbackUserPtr(0)
        {
            SetInteractiveObjectFlag();
            pPlayNext = pPlayPrev = 0;
            pPlayNextOpt = pPlayPrevOpt = 0;
        }
    }
}
}   // namespace ns_Scaleform_GFx_InteractiveObject_ctor

// @f4 0x142203e10
namespace ns_Scaleform_GFx_InteractiveObject_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    uint8_t pad20[0x90];
    void* mb0; // +0xb0
};

extern unsigned char Scaleform_GFx_InteractiveObject_vftable[];
extern unsigned char Scaleform_GFx_InteractiveObject_vftable_2[];
void Scaleform_GFx_Resource_Release(void*);
void Scaleform_GFx_DisplayObject_dtor(void*);
void Scaleform_GFx_InteractiveObject_RemoveFromPlayList(Object*);

void Scaleform_GFx_InteractiveObject_dtor(Object* apArg1)
{
    apArg1->m0 = Scaleform_GFx_InteractiveObject_vftable;
    apArg1->m18 = Scaleform_GFx_InteractiveObject_vftable_2;
    Scaleform_GFx_InteractiveObject_RemoveFromPlayList(apArg1);
    if (apArg1->mb0 != 0)
    {
        Scaleform_GFx_Resource_Release(apArg1->mb0);
    }
    Scaleform_GFx_DisplayObject_dtor(apArg1);
}
}   // namespace ns_Scaleform_GFx_InteractiveObject_dtor

// @f4 0x142203e60
namespace ns_Scaleform_Ptr_Scaleform_GFx_CharacterHandle_operator_assign_Scaleform_Ptr_Scaleform_GFx_CharacterHandle {
namespace Scaleform {
class MemoryHeap {
public:
    virtual void VUnk000();
    virtual void VUnk001();
    virtual void VUnk002();
    virtual void VUnk003();
    virtual void VUnk004();
    virtual void VUnk005();
    virtual void VUnk006();
    virtual void VUnk007();
    virtual void VUnk008();
    virtual void VUnk009();
    virtual void VUnk010();
    virtual void VUnk011();
    virtual void Free(void* p);   // 60
};
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Scaleform::Memory::pGlobalHeap
namespace Scaleform {
template <class C>
class Ptr {
public:
    const Ptr<C>& operator=(const Ptr<C>& src);
    C* pObject;
};
namespace GFx {
class CharacterHandle {
public:
    ~CharacterHandle();
    void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount <= 0)
            delete this;
    }
    int RefCount;   // 00
};
}
}

using namespace Scaleform;

// src: PC_PDB_2019 0x142203e60
template <>
const Ptr<GFx::CharacterHandle>& Ptr<GFx::CharacterHandle>::operator=(const Ptr<GFx::CharacterHandle>& src) {
    if (src.pObject)
        src.pObject->AddRef();
    if (pObject)
        pObject->Release();
    pObject = src.pObject;
    return *this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_CharacterHandle_operator_assign_Scaleform_Ptr_Scaleform_GFx_CharacterHandle

// @f4 0x142203ed0
namespace ns_Scaleform_GFx_InteractiveObject_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    uint8_t pad20[0x90];
    void* mb0; // +0xb0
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
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_InteractiveObject_vftable[];
extern unsigned char Scaleform_GFx_InteractiveObject_vftable_2[];
void Scaleform_GFx_Resource_Release(void*);
void Scaleform_GFx_DisplayObject_dtor(void*);
void Scaleform_GFx_InteractiveObject_RemoveFromPlayList(Object*, int);

void* Scaleform_GFx_InteractiveObject_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_GFx_InteractiveObject_vftable;
    apArg1->m18 = Scaleform_GFx_InteractiveObject_vftable_2;
    Scaleform_GFx_InteractiveObject_RemoveFromPlayList(apArg1, apArg2);
    if (apArg1->mb0 != 0)
    {
        Scaleform_GFx_Resource_Release(apArg1->mb0);
    }
    Scaleform_GFx_DisplayObject_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_InteractiveObject_scalar_deleting_dtor

// @f4 0x142203f40
namespace ns_Scaleform_GFx_InteractiveObject_AddToOptimizedPlayList {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_InteractiveObject.cpp, InteractiveObject::AddToOptimizedPlayList
// src: PC_PDB_2019 0x142203f40

namespace Scaleform {

typedef unsigned int  UInt32;
typedef unsigned short UInt16;

template<int Mask, class T> inline bool G_IsFlagSet(T v) { return (v & Mask) != 0; }

namespace GFx {

class InteractiveObject;

class MovieImpl
{
public:
    enum { Flag_OptimizedAdvanceListInvalid = 0x080000, Flag2_OptAdvListMarker = 0x0008 };
    char   pad0[0x2f70];
    InteractiveObject* pPlayListOptHead;
    char   pad1[0x2f80 - 0x2f78];
    UInt32 Flags;
    UInt32 Flags2;
    bool IsOptAdvanceListInvalid() const { return G_IsFlagSet<Flag_OptimizedAdvanceListInvalid>(Flags); }
    bool GetOptAdvListMarker() const { return (Flags2 & Flag2_OptAdvListMarker) != 0; }
};

class ASRootStandIn
{
public:
    char       pad[0x10];
    MovieImpl* pMovieImpl;
    MovieImpl* GetMovieImpl() const { return pMovieImpl; }
};

class DisplayObjectBase
{
public:
    enum { Mask_Unloaded = 0x10, Mask_Unloading = 0x1000 };
    virtual ~DisplayObjectBase();
    char          pad08[0x18];
    ASRootStandIn* pASRoot;
    char          pad28[4];
    int           Depth;
    char          pad30[0x6a - 0x30];
    UInt16        Flags;
    char          pad6c[0x90 - 0x6c];

    bool IsUnloaded() const { return (Flags & Mask_Unloaded) != 0; }
    bool IsUnloadQueuedUp() const { return (Depth < -1); }
    bool IsUnloading() const { return (Flags & Mask_Unloading) != 0 || IsUnloadQueuedUp(); }
    MovieImpl* GetMovieImpl() const { return pASRoot->GetMovieImpl(); }
};

class InteractiveObject : public DisplayObjectBase
{
public:
    enum
    {
        Mask_OptAdvList                     = 0x200000,
        Mask_MarkedToRemoveFromOptAdvList   = 0x400000,
        Mask_OptAdvListMarker               = 0x800000
    };
    InteractiveObject* pPlayNext;
    InteractiveObject* pPlayPrev;
    InteractiveObject* pPlayNextOpt;
    InteractiveObject* pPlayPrevOpt;
    void*              pDefImpl;
    UInt32             Flags;

    bool IsOptAdvListFlagSet() const { return (Flags & Mask_OptAdvList) != 0; }
    void SetOptAdvListFlag() { Flags |= Mask_OptAdvList; }
    void ClearMarkToRemoveFromOptimizedPlayListFlag() { Flags &= (~Mask_MarkedToRemoveFromOptAdvList); }
    bool GetOptAdvListMarker() const { return (Flags & Mask_OptAdvListMarker) != 0; }
    void SetOptAdvListMarker(bool v) { (v) ? Flags |= Mask_OptAdvListMarker : Flags &= (~Mask_OptAdvListMarker); }
    bool Scaleform_GFx_InteractiveObject_IsInPlayList() const;
    bool IsInPlayList() const { return Scaleform_GFx_InteractiveObject_IsInPlayList(); }
    bool IsValidOptAdvListMember(MovieImpl* proot) const
    {
        return IsOptAdvListFlagSet() && proot->GetOptAdvListMarker() == GetOptAdvListMarker();
    }
    void AddToOptimizedPlayList();
};

void InteractiveObject::AddToOptimizedPlayList()
{
    MovieImpl* proot = GetMovieImpl();
    if (IsOptAdvListFlagSet() || proot->IsOptAdvanceListInvalid())
    {
        ClearMarkToRemoveFromOptimizedPlayListFlag();
        return;
    }
    if (IsUnloaded() || IsUnloading() || !IsInPlayList())
        return;

    InteractiveObject* pcur = pPlayPrev;
    for (; pcur && !pcur->IsValidOptAdvListMember(proot); pcur = pcur->pPlayPrev)
        ;

    if (pcur)
    {
        pPlayNextOpt        = pcur->pPlayNextOpt;
        pPlayPrevOpt        = pcur;
        if (pPlayNextOpt)
            pPlayNextOpt->pPlayPrevOpt = this;
        pcur->pPlayNextOpt  = this;
    }
    else
    {
        pPlayNextOpt            = proot->pPlayListOptHead;
        pPlayPrevOpt            = 0;
        if (pPlayNextOpt)
            pPlayNextOpt->pPlayPrevOpt = this;
        proot->pPlayListOptHead = this;
    }
    SetOptAdvListFlag();
    SetOptAdvListMarker(proot->GetOptAdvListMarker());
    ClearMarkToRemoveFromOptimizedPlayListFlag();
}

}}
}   // namespace ns_Scaleform_GFx_InteractiveObject_AddToOptimizedPlayList

// @f4 0x1422040a0
namespace ns_Scaleform_GFx_InteractiveObject_AddToPlayList {
struct Node
{
    char m_pad0[0x98];
    void* m_back;
};

struct Holder
{
    char m_pad0[0x2f68];
    void* m_head;
};

struct Link
{
    char m_pad0[0x10];
    Holder* m_holder;
};

struct Thing
{
    char m_pad0[0x20];
    void* m_owner;
    char m_pad28[4];
    int m_index;
    char m_pad30[0x3a];
    unsigned short m_flags;
    char m_pad6c[0x24];
    void* m_prev;
};

// src: PC_PDB_2019 0x1422040a0
void Scaleform_GFx_InteractiveObject_AddToPlayList(Thing* self)
{
    unsigned short flags = self->m_flags;
    unsigned char low = (unsigned char)(flags >> 4);
    if (low & 1)
        return;
    if (flags & 0x1000)
        return;
    if (self->m_index < -1)
        return;

    Link* link = (Link*)self->m_owner;
    Holder* holder = link->m_holder;
    Node* node = (Node*)holder->m_head;
    if (node)
    {
        node->m_back = self;
        node = (Node*)holder->m_head;
        self->m_prev = node;
    }
    holder->m_head = self;
}
}   // namespace ns_Scaleform_GFx_InteractiveObject_AddToPlayList

// @f4 0x1422040f0
namespace ns_Scaleform_GFx_InteractiveObject_ClearMarkToRemoveFromOptimizedPlayListFlag {
// src: REASONED 0x1422040f0
//
// The function sits in the interactive-object unit and only clears one bit of a
// 32-bit flag word that the object keeps at +0xb8; the object's own layout is not
// modelled here, so the word is reached by its offset.

void Scaleform_GFx_InteractiveObject_ClearMarkToRemoveFromOptimizedPlayListFlag(void* apObject)
{
	unsigned int* pFlags = (unsigned int*)((char*)apObject + 0xb8);
	*pFlags &= ~0x400000u;
}
}   // namespace ns_Scaleform_GFx_InteractiveObject_ClearMarkToRemoveFromOptimizedPlayListFlag

// @f4 0x142204100
namespace ns_Scaleform_GFx_InteractiveObject_CloneInternalData {
struct Item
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
    virtual void unk70(void* arg);
};

struct Handler
{
    virtual void unk00();
    virtual Item* unk08();
};

struct Owner
{
    uint32_t table[0x1b];
    uint8_t unk6c;
    uint8_t selector;
};

struct Other
{
    char pad00[0x50];
    void* unk50;
};

void Scaleform_GFx_DisplayObjectBase_SetGeomData(void* owner, void* target);

void Scaleform_GFx_InteractiveObject_CloneInternalData(Owner* owner, Other* other)
{
    void* target = other->unk50;
    if (target != 0)
        Scaleform_GFx_DisplayObjectBase_SetGeomData(owner, target);

    uint8_t index = owner->selector;
    if (index != 0)
    {
        Handler* handler = reinterpret_cast<Handler*>(&owner->table[index]);
        Item* item = handler->unk08();
        item->unk70(other);
    }
}
}   // namespace ns_Scaleform_GFx_InteractiveObject_CloneInternalData

// @f4 0x142204150
namespace ns_Scaleform_GFx_InteractiveObject_CopyPhysicalProperties {
// src: PC_PDB_2019 0x142204150 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, vtable slots)
namespace Scaleform
{
    // src: PDB 1.10.155 (members)
    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    // src: PDB 1.10.155 (member, GetPtr, operator->)
    template <class T>
    class Ptr
    {
    public:
        T* GetPtr() const { return pObject; }
        T* operator->() const { return pObject; }
        operator T*() const { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        template <class T>
        class Matrix2x4;
        template <class T>
        class Matrix3x4;
        class Cxform;
        class FilterSet;
        class TreeCacheNode;

        namespace ContextImpl
        {
            class Context;
            struct EntryPage;

            // src: PDB 1.10.155 (slot 0, members)
            class EntryData
            {
            public:
                virtual ~EntryData();

                unsigned short Type;
                unsigned short Flags;
            };

            // src: PDB 1.10.155 (members, GetReadOnlyDataBase)
            class Entry
            {
            public:
                struct PropagateNode : public ListNode<PropagateNode>
                {
                };

                uint8_t unknown000[0x10];
                EntryData* pNative;
                TreeCacheNode* pRenderer;
                Entry* pParent;
                PropagateNode PNode;

            protected:
                inline const EntryData* GetReadOnlyDataBase() const;
            };

            // src: PDB 1.10.155 (base, members)
            struct EntryPageBase : public ListNode<EntryPageBase>
            {
                unsigned int UseCount;
                void* pSnapshot;
                struct SnapshotPage* pSnapshotPage;
                struct SnapshotPage* pDisplaySnapshotPage;
                struct SnapshotPage* pTempPage;
            };

            // src: PDB 1.10.155 (base, members)
            struct EntryPage : public EntryPageBase
            {
                Entry Entries[72];
            };

            // src: PDB 1.10.155 (base, members)
            struct SnapshotPage : public ListNode<SnapshotPage>
            {
                EntryPage* pEntryPage;
                SnapshotPage* pOlderSnapshotPage;
                SnapshotPage* pNewerSnapshotPage;
                EntryData* pData[72];
            };

            // src: PDB 1.10.155 (members, constructor, GetData)
            class EntryRef
            {
            public:
                EntryRef(const Entry* item)
                {
                    // entries live in pages aligned to 4 KB
                    pPage = (EntryPage*)((unsigned __int64)item & ~(unsigned __int64)0xfff);
                    Index = unsigned(item - &pPage->Entries[0]);
                }

                EntryData* GetData() const { return pPage->pSnapshotPage->pData[Index]; }

                EntryPage* pPage;
                unsigned int Index;
            };

            const EntryData* Entry::GetReadOnlyDataBase() const
            {
                return EntryRef(this).GetData();
            }
        }

        // src: PDB 1.10.155 (base, nested data, Is3D)
        class TreeNode : public ContextImpl::Entry
        {
        public:
            // src: PDB 1.10.155 (base, Is3D)
            class NodeData : public ContextImpl::EntryData
            {
            public:
                bool Is3D() const { return (Flags & 0x200) != 0; }   // the node's 3D bit
            };

            const NodeData* GetReadOnlyData() const { return (const NodeData*)Entry::GetReadOnlyDataBase(); }
            bool Is3D() const { return GetReadOnlyData()->Is3D(); }
        };
    }

    namespace GFx
    {
        class InteractiveObject;
        class AvmInteractiveObjBase;

        // src: PDB 1.10.155 (slots 0-1)
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
            virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase() = 0;
        };

        // src: PDB 1.10.155 (base, slot 15)
        class AvmInteractiveObjBase : public AvmDisplayObjBase
        {
        public:
            virtual void unknownSlot010();
            virtual void unknownSlot018();
            virtual void unknownSlot020();
            virtual void unknownSlot028();
            virtual void unknownSlot030();
            virtual void unknownSlot038();
            virtual void unknownSlot040();
            virtual void unknownSlot048();
            virtual void unknownSlot050();
            virtual void unknownSlot058();
            virtual void unknownSlot060();
            virtual void unknownSlot068();
            virtual void unknownSlot070();
            virtual void CopyPhysicalProperties(const InteractiveObject* source) = 0;
        };

        // src: PDB 1.10.155 (slots 0-5 and 56-57 with names for the used ones, members, helpers)
        class DisplayObjectBase
        {
        public:
            struct GeomDataType;

            virtual ~DisplayObjectBase();
            virtual Ptr<Render::TreeNode> CreateRenderNode(Render::ContextImpl::Context& target) const;
            virtual const Render::Matrix2x4<float>& GetMatrix() const;
            virtual void SetMatrix(const Render::Matrix2x4<float>& placement);
            virtual const Render::Matrix3x4<float>& GetMatrix3D() const;
            virtual void SetMatrix3D(const Render::Matrix3x4<float>& placement);
            virtual void unknownSlot030();
            virtual void unknownSlot038();
            virtual void unknownSlot040();
            virtual void unknownSlot048();
            virtual void unknownSlot050();
            virtual void unknownSlot058();
            virtual void unknownSlot060();
            virtual void unknownSlot068();
            virtual void unknownSlot070();
            virtual void unknownSlot078();
            virtual void unknownSlot080();
            virtual void unknownSlot088();
            virtual void unknownSlot090();
            virtual void unknownSlot098();
            virtual void unknownSlot0a0();
            virtual void unknownSlot0a8();
            virtual void unknownSlot0b0();
            virtual void unknownSlot0b8();
            virtual void unknownSlot0c0();
            virtual void unknownSlot0c8();
            virtual void unknownSlot0d0();
            virtual void unknownSlot0d8();
            virtual void unknownSlot0e0();
            virtual void unknownSlot0e8();
            virtual void unknownSlot0f0();
            virtual void unknownSlot0f8();
            virtual void unknownSlot100();
            virtual void unknownSlot108();
            virtual void unknownSlot110();
            virtual void unknownSlot118();
            virtual void unknownSlot120();
            virtual void unknownSlot128();
            virtual void unknownSlot130();
            virtual void unknownSlot138();
            virtual void unknownSlot140();
            virtual void unknownSlot148();
            virtual void unknownSlot150();
            virtual void unknownSlot158();
            virtual void unknownSlot160();
            virtual void unknownSlot168();
            virtual void unknownSlot170();
            virtual void unknownSlot178();
            virtual void unknownSlot180();
            virtual void unknownSlot188();
            virtual void unknownSlot190();
            virtual void unknownSlot198();
            virtual void unknownSlot1a0();
            virtual void unknownSlot1a8();
            virtual void unknownSlot1b0();
            virtual void unknownSlot1b8();
            virtual void SetFilters(const Render::FilterSet* set);
            virtual const Render::FilterSet* GetFilters() const;

            int GetDepth() const { return Depth; }
            void SetDepth(int value) { Depth = value; }
            const Render::Cxform& GetCxform() const;
            void SetCxform(const Render::Cxform& colors);
            void SetGeomData(const GeomDataType& geometry);
            bool Is3D() const { return pRenNode && pRenNode->Is3D(); }
            bool HasAvmObject() const { return AvmObjOffset != 0; }
            // the library declares this accessor forced inline
            __forceinline AvmDisplayObjBase* GetAvmObjImpl()
            {
                // the AVM part sits AvmObjOffset 32-bit words from the start of the object
                return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned int*>(this) + AvmObjOffset);
            }

            uint8_t unknown008[0x24];
            int Depth;
            uint8_t unknown030[0x18];
            Ptr<Render::TreeNode> pRenNode;
            GeomDataType* pGeomData;
            uint8_t unknown058[0x15];
            unsigned char AvmObjOffset;
        };

        // src: PDB 1.10.155 (bases)
        class DisplayObject : public DisplayObjectBase
        {
        };

        // src: PDB 1.10.155 (base, GetAvmIntObj, CopyPhysicalProperties)
        class InteractiveObject : public DisplayObject
        {
        public:
            // the library declares this accessor forced inline
            __forceinline AvmInteractiveObjBase* GetAvmIntObj() { return GetAvmObjImpl()->ToAvmInteractiveObjBase(); }

            void CopyPhysicalProperties(const InteractiveObject* poldChar);
        };

        // used when a movie is loaded over an existing object: take over the old object's depth, color transform,
        // matrix (3D when this object is 3D), geometry data and filters, then let the AVM side copy its own state
        void InteractiveObject::CopyPhysicalProperties(const InteractiveObject* poldChar)
        {
            SetDepth(poldChar->GetDepth());
            SetCxform(poldChar->GetCxform());
            if (Is3D())
            {
                SetMatrix3D(poldChar->GetMatrix3D());
            }
            else
            {
                SetMatrix(poldChar->GetMatrix());
            }
            if (poldChar->pGeomData)
            {
                SetGeomData(*poldChar->pGeomData);
            }

            const Render::FilterSet* oldSet = poldChar->GetFilters();
            if (oldSet)
            {
                SetFilters(oldSet);
            }

            if (HasAvmObject())
            {
                GetAvmIntObj()->CopyPhysicalProperties(poldChar);
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_InteractiveObject_CopyPhysicalProperties

// @f4 0x142204260
namespace ns_Scaleform_GFx_InteractiveObject_CreateRenderNode {
typedef uint64_t (*Callback3R)(uint64_t, uint64_t, uint64_t);
extern uint8_t Scaleform_Render_TreeContainer_NodeData_vftable[];
extern void Scaleform_Render_TreeNode_NodeData_ctor_Scaleform_Render_ContextImpl_EntryData_EntryType(uint64_t, uint64_t);
extern uint64_t Scaleform_Render_ContextImpl_Context_createEntryHelper(uint64_t, uint64_t);
extern void Scaleform_Render_ContextImpl_Entry_destroyHelper(uint64_t);

int64_t * Scaleform_GFx_InteractiveObject_CreateRenderNode(uint64_t argument1,int64_t *argument2,uint64_t *argument3)
{
  int64_t *value1;
  uint64_t *value2;
  int64_t value3;

  value2 = (uint64_t *)((Callback3R)(*(uint64_t *)(*(int64_t *)*argument3 + 0x50)))((uint64_t)((int64_t *)*argument3), (uint64_t)(0xa0), (uint64_t)(0));
  if (value2 != (uint64_t *)0x0) {
    Scaleform_Render_TreeNode_NodeData_ctor_Scaleform_Render_ContextImpl_EntryData_EntryType((uint64_t)(value2), (uint64_t)(2));
    *value2 = reinterpret_cast<uint64_t>(Scaleform_Render_TreeContainer_NodeData_vftable);
    value2[0x13] = 0;
    value2[0x12] = 0;
  }
  value3 = Scaleform_Render_ContextImpl_Context_createEntryHelper((uint64_t)(argument3), (uint64_t)(value2));
  if (value3 != 0) {
    *(int64_t *)(value3 + 8) = *(int64_t *)(value3 + 8) + 1;
  }
  *argument2 = value3;
  if (value3 != 0) {
    value1 = (int64_t *)(value3 + 8);
    *value1 = *value1 + -1;
    if (*value1 == 0) {
      Scaleform_Render_ContextImpl_Entry_destroyHelper((uint64_t)(value3));
    }
  }
  return argument2;
}
}   // namespace ns_Scaleform_GFx_InteractiveObject_CreateRenderNode

// @f4 0x142204570
namespace ns_Scaleform_GFx_InteractiveObject_GetCursorType {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform { namespace GFx {

struct CursorResult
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
    virtual uint32_t unknown068();
};

struct CursorSource
{
    virtual void unknown000();
    virtual CursorResult* unknown008();
};

struct InteractiveObject
{
    uint32_t unknown000[0x1b];
    uint8_t unknown06c;
    uint8_t unknown06d;
};

}}

uint32_t Scaleform_GFx_InteractiveObject_GetCursorType(const Scaleform::GFx::InteractiveObject* const object)
{
    uint8_t index = object->unknown06d;
    if (index != 0)
    {
        Scaleform::GFx::CursorSource* source =
            (Scaleform::GFx::CursorSource*)&object->unknown000[index];
        return source->unknown008()->unknown068();
    }
    return 0;
}
}   // namespace ns_Scaleform_GFx_InteractiveObject_GetCursorType

// @f4 0x1422045a0
namespace ns_Scaleform_GFx_InteractiveObject_GetFocusGroupMask_GFx_InteractiveObject {
// unsigned short Scaleform::GFx::InteractiveObject::GetFocusGroupMask()
// src: PC_PDB_2019 0x1422045a0
namespace Scaleform { namespace GFx {

class InteractiveObject
{
public:
    char pad[0x38];
    InteractiveObject* pParent;
    char pad2[0xbe - 0x40];
    unsigned short FocusGroupMask;

    unsigned short GetFocusGroupMask();
};

// src: PC_PDB_2019 0x1422045a0
unsigned short InteractiveObject::GetFocusGroupMask()
{
    if (FocusGroupMask == 0)
    {
        if (pParent)
            FocusGroupMask = pParent->GetFocusGroupMask();
    }
    return FocusGroupMask;
}

}}
}   // namespace ns_Scaleform_GFx_InteractiveObject_GetFocusGroupMask_GFx_InteractiveObject

// @f4 0x1422045f0
namespace ns_Scaleform_GFx_InteractiveObject_GetFocusGroupMask_GFx_InteractiveObject_2 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx {

struct InteractiveObject
{
    uint8_t unknown000[0x38];
    InteractiveObject* parent;
    uint8_t unknown040[0x7e];
    uint16_t focusGroupMask;

    unsigned short GetFocusGroupMask(void);
};

}}

unsigned short Scaleform_GFx_InteractiveObject_GetFocusGroupMask_GFx_InteractiveObject_2(const Scaleform::GFx::InteractiveObject* object)
{
    unsigned short mask = object->focusGroupMask;
    if (mask != 0)
        return mask;
    Scaleform::GFx::InteractiveObject* parent = object->parent;
    if (parent->focusGroupMask == mask && parent->parent != NULL)
        parent->focusGroupMask = parent->parent->GetFocusGroupMask();
    return parent->focusGroupMask;
}
}   // namespace ns_Scaleform_GFx_InteractiveObject_GetFocusGroupMask_GFx_InteractiveObject_2

// @f4 0x142204660
namespace ns_Scaleform_GFx_InteractiveObject_GetRenderContainer {
// src: PC_PDB_2019 0x142204660
namespace Scaleform
{
    namespace Render
    {
        class TreeNode {};
        class TreeContainer : public TreeNode {};
    }

    namespace GFx
    {
        class DisplayObjectBase
        {
        public:
            virtual ~DisplayObjectBase();
            Render::TreeNode* GetRenderNode() const;
        };

        class DisplayObject : public DisplayObjectBase {};

        class InteractiveObject : public DisplayObject
        {
        public:
            virtual Render::TreeContainer* GetRenderContainer();
        };

        Render::TreeContainer* InteractiveObject::GetRenderContainer()
        {
            return static_cast<Render::TreeContainer*>(GetRenderNode());
        }
    }
}
}   // namespace ns_Scaleform_GFx_InteractiveObject_GetRenderContainer

// @f4 0x142204670
namespace ns_Scaleform_GFx_InteractiveObject_GetResourceMovieDef {
struct Object;

struct Object
{
    uint8_t pad0[0xb0];
    void* mb0; // +0xb0
};


void* Scaleform_GFx_InteractiveObject_GetResourceMovieDef(Object* apArg1)
{
    return apArg1->mb0;
}
}   // namespace ns_Scaleform_GFx_InteractiveObject_GetResourceMovieDef

// @f4 0x142204680
namespace ns_Scaleform_GFx_InteractiveObject_GetStringManager {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x18];
    Object4* m18; // +0x18
};

struct Object4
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
};


void Scaleform_GFx_InteractiveObject_GetStringManager(Object* apArg1)
{
    apArg1->m20->m10->m18->vf60();
}
}   // namespace ns_Scaleform_GFx_InteractiveObject_GetStringManager

// @f4 0x1422046a0
namespace ns_Scaleform_GFx_InteractiveObject_InsertToPlayListAfter {
// src: PC_PDB_2019 0x1422046a0
// Scaleform/GFx/GFx_InteractiveObject.cpp

namespace Scaleform { namespace GFx {

class InteractiveObject;

// Only the members this function touches are named; others are placeholders.
class DisplayObjectBase
{
public:
    enum
    {
        Flag_Unloaded  = 0x10,
        Flag_Unloading = 0x1000
    };

    bool IsUnloaded() const  { return ((Flags >> 4) & 1) != 0; }
    bool IsUnloading() const
    {
        if (Flags & Flag_Unloading)
            return true;
        return false;
    }
    int  GetDepth() const    { return Depth; }

    void*          pVTable;      // 0x00
    void*          pUnknown08;   // 0x08
    void*          pUnknown10;   // 0x10
    void*          pUnknown18;   // 0x18
    void*          pUnknown20;   // 0x20
    unsigned int   uiUnknown28;  // 0x28
    int            Depth;        // 0x2C
    void*          pUnknown30;   // 0x30
    void*          pUnknown38;   // 0x38
    void*          pUnknown40;   // 0x40
    void*          pUnknown48;   // 0x48
    void*          pUnknown50;   // 0x50
    void*          pUnknown58;   // 0x58
    void*          pUnknown60;   // 0x60
    unsigned short usUnknown68;  // 0x68
    unsigned short Flags;        // 0x6A
    unsigned int   uiUnknown6C;  // 0x6C
    void*          pUnknown70;   // 0x70
    void*          pUnknown78;   // 0x78
    void*          pUnknown80;   // 0x80
    void*          pUnknown88;   // 0x88
};

class DisplayObject : public DisplayObjectBase
{
};

class InteractiveObject : public DisplayObject
{
public:
    void InsertToPlayListAfter(InteractiveObject* pafterCh);

    InteractiveObject* pPlayNext;   // 0x90
    InteractiveObject* pPlayPrev;   // 0x98
};

void InteractiveObject::InsertToPlayListAfter(InteractiveObject* pafterCh)
{
    if (!IsUnloaded() && !IsUnloading() && GetDepth() >= -1)
    {
        pPlayPrev = pafterCh;
        pPlayNext = pafterCh->pPlayNext;
        pafterCh->pPlayNext = this;
        if (pPlayNext)
            pPlayNext->pPlayPrev = this;
    }
}

}} // namespace Scaleform::GFx
}   // namespace ns_Scaleform_GFx_InteractiveObject_InsertToPlayListAfter

// @f4 0x142204700
namespace ns_Scaleform_GFx_InteractiveObject_IsFocusAllowed_GFx_InteractiveObject {
// virtual bool Scaleform::GFx::InteractiveObject::IsFocusAllowed(Scaleform::GFx::MovieImpl* proot, unsigned int controllerIdx)
// src: PC_PDB_2019 0x142204700
namespace Scaleform { namespace GFx {

class MovieImpl
{
public:
    char pad[0x2f54];
    unsigned char FocusGroupIndexes[16];
};

class InteractiveObject
{
public:
    virtual bool IsFocusAllowed(MovieImpl* proot, unsigned int controllerIdx);
    char pad[0x30];
    InteractiveObject* pParent;
    char pad2[0xbe - 0x40];
    unsigned short FocusGroupMask;

    unsigned short GetFocusGroupMask()
    {
        if (FocusGroupMask == 0)
        {
            if (pParent)
                FocusGroupMask = pParent->GetFocusGroupMask();
        }
        return FocusGroupMask;
    }
};

// src: PC_PDB_2019 0x142204700
bool InteractiveObject::IsFocusAllowed(MovieImpl* proot, unsigned int controllerIdx)
{
    unsigned int focusGroupIdx = proot->FocusGroupIndexes[controllerIdx];
    return (GetFocusGroupMask() & (1 << focusGroupIdx)) != 0;
}

}}
}   // namespace ns_Scaleform_GFx_InteractiveObject_IsFocusAllowed_GFx_InteractiveObject

// @f4 0x142204750
namespace ns_Scaleform_GFx_InteractiveObject_IsFocusAllowed_GFx_InteractiveObject_2 {
struct MaskNode
{
    uint8_t unk00[0x38];
    MaskNode* parent;
    uint8_t unk40[0xbe - 0x40];
    uint16_t mask;
};

uint16_t Scaleform_GFx_InteractiveObject_GetFocusGroupMask_GFx_InteractiveObject(MaskNode* node);

bool Scaleform_GFx_InteractiveObject_IsFocusAllowed(MaskNode* node, uint8_t* base, uint32_t index)
{
    uint8_t* bytePtr = base;
    uint32_t bitIndex = index;
    uint32_t bit = bytePtr[(size_t)bitIndex + 0x2f54];

    MaskNode* current = node;
    uint16_t mask = current->mask;
    if (mask == 0)
    {
        MaskNode* parent = current->parent;
        current = parent;
        if (parent->mask == 0)
        {
            MaskNode* grandparent = parent->parent;
            if (grandparent != 0)
                parent->mask = Scaleform_GFx_InteractiveObject_GetFocusGroupMask_GFx_InteractiveObject(grandparent);
        }
        mask = current->mask;
    }

    return (mask & (1u << bit)) != 0;
}
}   // namespace ns_Scaleform_GFx_InteractiveObject_IsFocusAllowed_GFx_InteractiveObject_2

// @f4 0x1422047b0
namespace ns_Scaleform_GFx_InteractiveObject_IsFocusEnabled {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace Scaleform {
namespace GFx {
enum FocusMovedType
{
    GFx_FocusMovedByMouse = 1,
    GFx_FocusMovedByKeyboard = 2,
    GFx_FocusMovedByAS = 3
};

class AvmInteractiveObjBase
{
public:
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
    virtual bool IsFocusEnabled(FocusMovedType fmt) const;
};

class AvmDisplayObjBase
{
public:
    virtual void vf0();
    virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase();
};

class InteractiveObject
{
public:
    bool IsFocusEnabled(FocusMovedType fmt) const;
    uint8_t pad0[0x6d];
    unsigned char AvmObjOffset;
};

// src: PC_PDB_2019 0x1422047b0
bool InteractiveObject::IsFocusEnabled(FocusMovedType fmt) const
{
    if (AvmObjOffset != 0)
    {
        AvmDisplayObjBase* avm = (AvmDisplayObjBase*)((uint8_t*)this + ((unsigned __int64)(unsigned int)AvmObjOffset) * 4);
        return avm->ToAvmInteractiveObjBase()->IsFocusEnabled(fmt);
    }
    return true;
}
}
}
}   // namespace ns_Scaleform_GFx_InteractiveObject_IsFocusEnabled

// @f4 0x1422047f0
namespace ns_Scaleform_GFx_InteractiveObject_IsFocusRectEnabled {
// src: reasoned name unknown; kept as the placeholder (Scaleform::GFx::InteractiveObject::IsFocusRectEnabled).
// An explicit focus-rect setting (both flag bits set = enabled) wins; otherwise the answer comes from the parent
// interactive object, and is true at the top.

class InteractiveObject1422047f0
{
public:
    virtual void v000();

    bool Scaleform_GFx_InteractiveObject_IsFocusRectEnabled() const;

    // Virtual functions at slots 68 (the parent interactive object) and 88 (this function).
    InteractiveObject1422047f0* GetParentInteractive(bool flag) const
    {
        typedef InteractiveObject1422047f0* (*Fn)(const InteractiveObject1422047f0*, bool);
        return ((Fn)(*(void* const* const*)this)[68])(this, flag);
    }
    bool CallIsFocusRectEnabled() const
    {
        typedef bool (*Fn)(const InteractiveObject1422047f0*);
        return ((Fn)(*(void* const* const*)this)[88])(this);
    }

    uint8_t unk008[0xb8 - 0x08];
    uint32_t Flags;
};

bool InteractiveObject1422047f0::Scaleform_GFx_InteractiveObject_IsFocusRectEnabled() const
{
    uint32_t focusRect = Flags & 0x180;
    if (focusRect)
        return focusRect == 0x180;
    InteractiveObject1422047f0* parent = GetParentInteractive(true);
    if (parent && parent != this)
        return parent->CallIsFocusRectEnabled();
    return true;
}
}   // namespace ns_Scaleform_GFx_InteractiveObject_IsFocusRectEnabled

// @f4 0x142204880
namespace ns_Scaleform_GFx_InteractiveObject_IsInPlayList {
// src: PC_PDB_2019 0x142204880
namespace Scaleform
{
namespace GFx
{

class InteractiveObject;

// The movie implementation owns the play list: a doubly linked list threaded
// through InteractiveObject::pPlayNext / pPlayPrev. The list is entered at its
// head, which the movie keeps here.
class MovieImpl
{
public:
    unsigned char reserved_0000[0x2f68]; // 0x0000: the rest of the movie state
    InteractiveObject* pPlayListHead;    // 0x2f68
};

// AVM side of a movie. DisplayObject links back to it, and it owns the GFx
// movie implementation (ASMovieRootBase::SetMovie).
class ASMovieRootBase
{
public:
    unsigned char reserved_0000[0x10]; // 0x00: the rest of the AVM root state
    MovieImpl* pMovieImpl;             // 0x10
};

class InteractiveObject
{
public:
    unsigned char reserved_00[0x20]; // DisplayObject prefix: vtable, refcount, geometry
    ASMovieRootBase* pASMovieRoot;   // 0x20
    unsigned char reserved_28[0x68]; // rest of the DisplayObject prefix
    InteractiveObject* pPlayNext;    // 0x90
    InteractiveObject* pPlayPrev;    // 0x98

    bool IsInPlayList() const;
};

// True when the object is linked into a play list, or when the movie's play
// list currently starts at this object.
bool InteractiveObject::IsInPlayList() const
{
    if (pPlayNext || pPlayPrev || pASMovieRoot->pMovieImpl->pPlayListHead == this)
        return true;
    return false;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_InteractiveObject_IsInPlayList

// @f4 0x1422048b0
namespace ns_Scaleform_GFx_InteractiveObject_IsTabable {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace GFx {

struct FocusNode
{
    virtual void unknown000();
    virtual const FocusNode* unknown008() const;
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
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual bool unknown0a8() const;
};

struct DisplayObjectBase
{
    uint32_t unknown000[0x1b];
    uint8_t unknown06c;
    uint8_t unknown06d;
};

struct DisplayObject : DisplayObjectBase
{
};

struct InteractiveObject : DisplayObject
{
};

}
}

bool Scaleform_GFx_InteractiveObject_IsTabable(const Scaleform::GFx::InteractiveObject* object)
{
    uint8_t index = object->unknown06d;
    if (index != 0)
    {
        const Scaleform::GFx::FocusNode* focus = (const Scaleform::GFx::FocusNode*)&object->unknown000[index];
        const Scaleform::GFx::FocusNode* node = focus->unknown008();
        return node->unknown0a8();
    }
    return false;
}
}   // namespace ns_Scaleform_GFx_InteractiveObject_IsTabable

// @f4 0x1422048f0
namespace ns_Scaleform_GFx_InteractiveObject_IsValidOptAdvListMember {
struct Source
{
    uint8_t unk000[0xB8];
    uint32_t flagsB8;
};

struct Target
{
    uint8_t unk000[0x2F84];
    uint32_t flags2F84;
};

bool Scaleform_GFx_InteractiveObject_IsValidOptAdvListMember(Source* source, Target* target)
{
    uint32_t flags = source->flagsB8;

    if ((uint8_t)(flags >> 21) & 1)
    {
        uint32_t targetBits = target->flags2F84 >> 3;
        uint32_t sourceBits = flags >> 23;

        if (!(((uint8_t)targetBits ^ (uint8_t)sourceBits) & 1))
            return true;
    }
    return false;
}
}   // namespace ns_Scaleform_GFx_InteractiveObject_IsValidOptAdvListMember

// @f4 0x142204920
namespace ns_Scaleform_GFx_InteractiveObject_MoveNameHandle {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x70];
    Object2* m70; // +0x70
};

struct Object2
{
    int m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x70];
    Object4* m70; // +0x70
};

struct Object4
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

struct Object5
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
    virtual void vf12(void*);
};

extern Object5* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_CharacterHandle_dtor(void*);

void Scaleform_GFx_InteractiveObject_MoveNameHandle(Object3* apArg1, Object* apArg2)
{
    if (apArg2->m70 != 0)
    {
        ++apArg2->m70->m0;
    }
    void* value5 = apArg1->m70;
    if (apArg1->m70 != 0)
    {
        Object4* value2 = apArg1->m70;
        --apArg1->m70->m0;
        if (value2->m0 <= 0)
        {
            Scaleform_GFx_CharacterHandle_dtor(value2);
            Scaleform_Memory_pGlobalHeap->vf12(value2);
        }
        value5 = value2;
    }
    apArg1->m70 = (Object4*)apArg2->m70;
    void* value9 = apArg2->m70;
    if (apArg2->m70 != 0)
    {
        Object2* value6 = apArg2->m70;
        --apArg2->m70->m0;
        if (value6->m0 <= 0)
        {
            Scaleform_GFx_CharacterHandle_dtor(value6);
            Scaleform_Memory_pGlobalHeap->vf12(value6);
        }
        value9 = value6;
    }
    apArg2->m70 = 0;
    if (apArg1->m70 != 0)
    {
        apArg1->m70->m8 = apArg1;
    }
}
}   // namespace ns_Scaleform_GFx_InteractiveObject_MoveNameHandle

// @f4 0x1422049c0
namespace ns_Scaleform_GFx_InteractiveObject_OnEventLoad {
void Scaleform_GFx_DisplayObject_OnEventLoad();

void Scaleform_GFx_InteractiveObject_OnEventLoad(void)
{
    Scaleform_GFx_DisplayObject_OnEventLoad();
    return;
}
}   // namespace ns_Scaleform_GFx_InteractiveObject_OnEventLoad

// @f4 0x1422049d0
namespace ns_Scaleform_GFx_InteractiveObject_OnEventUnload {
extern void Scaleform_GFx_MovieImpl_ResetFocusForChar(uint64_t, uint64_t);
extern void Scaleform_GFx_MovieImpl_StopDragCharacter(uint64_t, uint64_t);
extern void Scaleform_GFx_DisplayObject_OnEventUnload(uint64_t);
extern void Scaleform_GFx_InteractiveObject_RemoveFromPlayList(void);

void Scaleform_GFx_InteractiveObject_OnEventUnload(int64_t argument1)
{
  int64_t value1;

  *(uint16_t *)(argument1 + 0x6a) = *(uint16_t *)(argument1 + 0x6a) | 0x1000;
  value1 = *(int64_t *)(*(int64_t *)(argument1 + 0x20) + 0x10);
  Scaleform_GFx_InteractiveObject_RemoveFromPlayList();
  Scaleform_GFx_MovieImpl_StopDragCharacter((uint64_t)(value1), (uint64_t)(argument1));
  if (value1 != 0) {
    Scaleform_GFx_MovieImpl_ResetFocusForChar((uint64_t)(value1), (uint64_t)(argument1));
  }
  Scaleform_GFx_DisplayObject_OnEventUnload((uint64_t)(argument1));
  return;
}
}   // namespace ns_Scaleform_GFx_InteractiveObject_OnEventUnload

// @f4 0x142204a20
namespace ns_Scaleform_GFx_InteractiveObject_OnFocus {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x6d];
    unsigned char m6d; // +0x6d
};

struct Object2
{
    virtual void vf0();
    virtual Object3* vf1(int, void*, int);
};

struct Object3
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
    virtual void vf16(int, void*, int, int);
};


void Scaleform_GFx_InteractiveObject_OnFocus(Object* apArg1, int apArg2, void* apArg3, int apArg4, int apArg5)
{
    if (apArg1->m6d != 0)
    {
        Object2* sub = (Object2*)((uint8_t*)apArg1 + ((unsigned __int64)(unsigned int)apArg1->m6d) * 4);
        Object3* result = (Object3*)(sub->vf1(apArg2, apArg3, apArg4));
        result->vf16(apArg2, apArg3, apArg4, apArg5);
    }
}
}   // namespace ns_Scaleform_GFx_InteractiveObject_OnFocus

// @f4 0x142204a80
namespace ns_Scaleform_GFx_InteractiveObject_OnUnloading {
void Scaleform_GFx_DisplayObjectBase_OnUnloading();

void Scaleform_GFx_InteractiveObject_OnUnloading(void)
{
    Scaleform_GFx_DisplayObjectBase_OnUnloading();
    return;
}
}   // namespace ns_Scaleform_GFx_InteractiveObject_OnUnloading

// @f4 0x142204a90
namespace ns_Scaleform_GFx_InteractiveObject_RemoveDisplayObject_void {
// void Scaleform::GFx::InteractiveObject::RemoveDisplayObject()
// src: PC_PDB_2019 0x142204a90
namespace Scaleform { namespace GFx {

class ResourceId
{
public:
    ResourceId(const ResourceId& other) : Id(other.Id) {}
    unsigned int Id;
};

class DisplayObjContainer;

class DisplayObject
{
public:
    char pad[0x28];
    ResourceId Id;
    int Depth;
    char pad2[0x38 - 0x30];
    DisplayObject* pParent;
    char pad3[0x6a - 0x40];
    unsigned short Flags;

    bool IsDisplayObjContainer() const { return ((Flags >> 9) & 1) != 0; }
    DisplayObjContainer* CharToDisplayObjContainer()
    {
        return IsDisplayObjContainer() ? (DisplayObjContainer*)this : 0;
    }
};

class DisplayObjContainer : public DisplayObject
{
public:
    void RemoveDisplayObject(int depth, ResourceId id);
};

class InteractiveObject : public DisplayObject
{
public:
    void RemoveDisplayObject();
};

// src: PC_PDB_2019 0x142204a90
void InteractiveObject::RemoveDisplayObject()
{
    if (!pParent)
        return;
    DisplayObjContainer* parent = pParent->CharToDisplayObjContainer();
    if (parent)
        parent->RemoveDisplayObject(Depth, Id);
}

}}
}   // namespace ns_Scaleform_GFx_InteractiveObject_RemoveDisplayObject_void

// @f4 0x142204ae0
namespace ns_Scaleform_GFx_InteractiveObject_RemoveFromOptimizedPlayList {
// src: reasoned 0x142204ae0
struct Root_x { char pad[0x2f70]; void* playListHead; char pad2[0x2f80 - 0x2f78]; unsigned int flagsA; unsigned int flagsB; };
struct Parent_x { char pad[0x10]; Root_x* root; };
struct IObj_x {
    char pad[0x20];
    Parent_x* parent;
    char pad2[0xa0 - 0x28];
    IObj_x* pPlayPrev;
    IObj_x* pPlayNext;
    char pad3[0xb8 - 0xb0];
    unsigned int flags;
};
void Scaleform_GFx_InteractiveObject_RemoveFromOptimizedPlayList(IObj_x* self)
{
    Root_x* root = self->parent->root;
    unsigned int f = self->flags;
    if ((unsigned char)(f >> 21) & 1) {
        if (!((unsigned char)(root->flagsA >> 19) & 1)) {
            unsigned char a = (unsigned char)(root->flagsB >> 3);
            unsigned char b = (unsigned char)(f >> 23);
            if (!((a ^ b) & 1)) {
                IObj_x* next = self->pPlayNext;
                IObj_x* prev = self->pPlayPrev;
                if (next)
                    next->pPlayPrev = prev;
                else
                    root->playListHead = prev;
                if (self->pPlayPrev)
                    self->pPlayPrev->pPlayNext = self->pPlayNext;
            }
        }
        self->pPlayNext = 0;
        self->flags &= 0xff9fffff;
        self->pPlayPrev = 0;
    }
}
}   // namespace ns_Scaleform_GFx_InteractiveObject_RemoveFromOptimizedPlayList

// @f4 0x142204b80
namespace ns_Scaleform_GFx_InteractiveObject_RemoveFromPlayList {
// src: PC_PDB_2019 0x142204b80 (declaration types; members are read and written at byte offsets)

void Scaleform_GFx_InteractiveObject_RemoveFromPlayList(uint8_t* self)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t t0;
    uint32_t t1;
    uint64_t t2;
    uint32_t t3;
    uint32_t t4;
    uint64_t t5;
    uint64_t t6;
    uint64_t t7;
    uint64_t t8;
    t0 = *(uint64_t*)(self + 0x20);
    t1 = *(uint32_t*)(self + 0xb8);
    t2 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x10);
    if (((uint8_t)((uint8_t)(t1 >> (uint8_t)0x15) & (uint8_t)0x1) != (uint8_t)0x0)) {
        t3 = *(uint32_t*)((uint8_t*)(uint8_t*)t2 + 0x2f80);
        if (((uint8_t)((uint8_t)(t3 >> (uint8_t)0x13) & (uint8_t)0x1) == (uint8_t)0x0)) {
            t4 = *(uint32_t*)((uint8_t*)(uint8_t*)t2 + 0x2f84);
            if (((uint8_t)((uint8_t)((uint8_t)(t4 >> (uint8_t)0x3) ^ (uint8_t)(t1 >> (uint8_t)0x17)) & (uint8_t)0x1) == (uint8_t)0x0)) {
                t5 = *(uint64_t*)(self + 0xa0);
                if ((*(uint64_t*)(self + 0xa8) != (uint64_t)0)) {
                    *(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0xa8) + 0xa0) = t5;
                } else {
                    *(uint64_t*)((uint8_t*)(uint8_t*)t2 + 0x2f70) = t5;
                }
                if ((*(uint64_t*)(self + 0xa0) != (uint64_t)0)) {
                    t6 = *(uint64_t*)(self + 0xa8);
                    *(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0xa0) + 0xa8) = t6;
                    v0 = t6;
                } else {
                    v0 = (uint64_t)0;
                }
                v1 = v0;
            } else {
                v1 = (uint64_t)(uint8_t)((uint8_t)(t4 >> (uint8_t)0x3) ^ (uint8_t)(t1 >> (uint8_t)0x17));
            }
            v2 = v1;
        } else {
            v2 = (uint64_t)(t3 >> (uint8_t)0x13);
        }
        *(uint32_t*)(self + 0xb8) = (*(uint32_t*)(self + 0xb8) & 0xff9fffffu);
        *(uint64_t*)(self + 0xa8) = (uint64_t)0;
        *(uint64_t*)(self + 0xa0) = (uint64_t)0;
        v3 = v2;
    } else {
        v3 = (uint64_t)(t1 >> (uint8_t)0x15);
    }
    if ((*(uint64_t*)(self + 0x90) != (uint64_t)0)) {
        t7 = *(uint64_t*)(self + 0x98);
        *(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x90) + 0x98) = t7;
        v4 = t7;
    } else {
        v4 = v3;
    }
    if ((*(uint64_t*)(self + 0x98) != (uint64_t)0)) {
        *(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x98) + 0x90) = *(uint64_t*)(self + 0x90);
        *(uint64_t*)(self + 0x98) = (uint64_t)0;
        *(uint64_t*)(self + 0x90) = (uint64_t)0;
        return;
    } else {
        if ((*(uint64_t*)((uint8_t*)(uint8_t*)t2 + 0x2f68) == (uint64_t)self)) {
            t8 = *(uint64_t*)(self + 0x90);
            *(uint64_t*)((uint8_t*)(uint8_t*)t2 + 0x2f68) = t8;
            v5 = t8;
        } else {
            v5 = v4;
        }
        *(uint64_t*)(self + 0x90) = (uint64_t)0;
        *(uint64_t*)(self + 0x98) = (uint64_t)0;
        return;
    }
}
}   // namespace ns_Scaleform_GFx_InteractiveObject_RemoveFromPlayList

// @f4 0x142204c80
namespace ns_Scaleform_GFx_InteractiveObject_SetEnabledFlag {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace GFx {

class InteractiveObject
{
public:
    uint8_t unknown000[0xb8];
    uint32_t unknown0b8;
};

}

void Scaleform_GFx_InteractiveObject_SetEnabledFlag(GFx::InteractiveObject* object, bool enabled)
{
    if (enabled)
        object->unknown0b8 |= 0x10;
    else
        object->unknown0b8 &= ~0x10u;
}

}
}   // namespace ns_Scaleform_GFx_InteractiveObject_SetEnabledFlag

// @f4 0x142204ca0
namespace ns_Scaleform_GFx_DisplayObjectBase_SetInteractiveObjectFlag {
namespace Scaleform {
namespace GFx {

// src: PDB 1.10.155 - DisplayObjectBase layout through the Flags field
class DisplayObjectBase {
protected:
    char beforeFlags[106];      // src: PDB 1.10.155 - fields preceding Flags
    unsigned short Flags;       // src: PDB 1.10.155 - offset 0x6a

    void SetInteractiveObjectFlag(); // src: PC_PDB_2019 0x142204ca0
};

void DisplayObjectBase::SetInteractiveObjectFlag() // src: PC_PDB_2019 0x142204ca0
{
    Flags |= 0x80u;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_SetInteractiveObjectFlag

// @f4 0x142204cb0
namespace ns_Scaleform_GFx_InteractiveObject_SetNextUnloaded {
struct Object
{
    uint8_t unk00[0x6a];
    uint16_t flags;
    uint8_t unk6c[0x34];
    uint64_t value;
};

void Scaleform_GFx_InteractiveObject_SetNextUnloaded(Object* object, uint64_t value)
{
    object->flags |= 0x10;
    object->value = value;
}
}   // namespace ns_Scaleform_GFx_InteractiveObject_SetNextUnloaded

// @f4 0x142b1b040
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_GFx_InteractiveObject {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Scaleform_Render_Matrix3x4_float_Identity;

// Sets the global matrix to identity.
void init_Scaleform_Render_Matrix3x4_float_Identity_GFx_InteractiveObject()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_GFx_InteractiveObject
