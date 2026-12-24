// Functions of Scaleform/render/Render_TreeText in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>

// @f4 0x1423f4250
namespace ns_Scaleform_Render_TreeText_SetUnderline {
struct LogTarget;
struct MovieState;

struct LogProvider
{
    virtual ~LogProvider();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual LogTarget* GetLog(const MovieState* state);
};

extern LogProvider* Scaleform_Memory_pGlobalHeap;

class TraceText;
void Scaleform_Render_Text_TextFormat_ctor_Scaleform_MemoryHeap(TraceText* text, LogTarget* log);
void Scaleform_Render_Text_TextFormat_dtor(TraceText* text);

class TraceText
{
public:
    TraceText(LogTarget* log) { Scaleform_Render_Text_TextFormat_ctor_Scaleform_MemoryHeap(this, log); }
    ~TraceText() { Scaleform_Render_Text_TextFormat_dtor(this); }

    void Scaleform_Render_Text_TextFormat_SetUnderline(bool enabled);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};

struct TraceFormatter
{
    TraceText Scaleform_Render_Text_TextFormat_Merge(const TraceText& text);
};

struct LogOwner
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    LogTarget* log;
};

struct MovieState
{
    uint64_t unk00;
    uint64_t unk08;
    LogOwner* owner;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    TraceFormatter* formatter;

    void Scaleform_Render_Text_StyledText_SetDefaultTextFormat_Text_StyledText(const TraceText& text);

    TraceFormatter* GetFormatter() const { return formatter; }
    LogTarget* GetLogTarget() const { return !owner ? Scaleform_Memory_pGlobalHeap->GetLog(this) : owner->log; }
};

struct ScriptVM
{
    uint64_t unk00;
    uint64_t unk08;
    MovieState* state;

    void Scaleform_Render_Text_DocView_SetTextFormat(TraceText& text, void* source, void* target);

};

struct MovieRoot
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    ScriptVM* vm;
};

struct RootTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    MovieRoot* roots[1];
};

struct DisplayFlags
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint8_t flags;
};

struct DisplayEntry
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
    uint64_t unk30;

    DisplayFlags* Scaleform_Render_ContextImpl_Entry_getWritableData(uint32_t kind);
    void Scaleform_Render_ContextImpl_Entry_addToPropagateImpl();
    void Scaleform_Render_TreeText_SetUnderline(bool enabled, void* source, void* target);
};

struct DisplayPage
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    RootTable* table;
    uint64_t unk28;
    uint64_t unk30;
    DisplayEntry entries[1];
};

// Builds a trace text for the entry's movie and hands it to the script VM, then sets bit 0 in the entry's
// kind 0x400 block and calls Scaleform_Render_ContextImpl_Entry_addToPropagateImpl when unk28 is empty.
void DisplayEntry::Scaleform_Render_TreeText_SetUnderline(bool enabled, void* source, void* target)
{
    DisplayPage* page = reinterpret_cast<DisplayPage*>(reinterpret_cast<uintptr_t>(this) & ~static_cast<uintptr_t>(0xFFF));
    uint32_t index = static_cast<uint32_t>(this - page->entries);
    MovieRoot* root = page->table->roots[index];
    if (root->vm)
    {
        LogTarget* log = root->vm->state->GetLogTarget();
        TraceText text(log);
        text.Scaleform_Render_Text_TextFormat_SetUnderline(enabled);
        root->vm->Scaleform_Render_Text_DocView_SetTextFormat(text, source, target);
        ScriptVM* vm = root->vm;
        vm->state->Scaleform_Render_Text_StyledText_SetDefaultTextFormat_Text_StyledText(vm->state->GetFormatter()->Scaleform_Render_Text_TextFormat_Merge(text));
    }
    Scaleform_Render_ContextImpl_Entry_getWritableData(0x400)->flags |= 1;
    if (!unk28)
        Scaleform_Render_ContextImpl_Entry_addToPropagateImpl();
}
}   // namespace ns_Scaleform_Render_TreeText_SetUnderline

// @f4 0x1423f4580
namespace ns_Scaleform_Render_TreeText_NodeData_updateCache {
// src: PC_PDB_2019 0x1423f4580 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, virtual slots)
namespace Scaleform
{
    class MemAddressStub;
    class SysAllocPaged;

    // src: PDB 1.10.155 (member, constructor)
    struct AllocInfo
    {
        AllocInfo(unsigned int statId, const char* file, unsigned int line) : StatId(statId) {}

        unsigned int StatId;
    };

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t arena, SysAllocPaged* allocator) = 0;
        virtual void DestroyArena(size_t arena) = 0;
        virtual bool ArenaIsEmpty(size_t arena) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
        virtual void SetLimitHandler(LimitHandler* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info) = 0;
        virtual void* Realloc(void* old, size_t newSize) = 0;
        virtual void Free(void* memory) = 0;
        virtual void* AllocAutoHeap(const void* address, size_t size, const AllocInfo* info) = 0;
        virtual void* AllocAutoHeap(const void* address, size_t size, size_t align, const AllocInfo* info) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    template <int> class NewOverrideBase;

    // src: PDB 1.10.155 (operator new and delete by address)
    template <>
    class NewOverrideBase<71>
    {
    public:
        static void* operator new(unsigned __int64 size, MemAddressStub* address)
        {
            AllocInfo info(71, 0, 0);
            return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(address, size, &info);
        }

        static void operator delete(void* memory, MemAddressStub* address)
        {
            Scaleform_Memory_pGlobalHeap->Free(memory);
        }
    };

    // src: PDB 1.10.155 (members)
    template <class Item>
    struct ListNode
    {
        Item* pPrev;
        Item* pNext;
    };

    namespace Render
    {
        class TreeCacheNode;
        class TreeCacheRoot;
        class Renderer2DImpl;
        class LinearHeap;
        class TreeText;

        namespace ContextImpl
        {
            class Entry;
            class Context;
            struct EntryPage;

            // src: PDB 1.10.155 (slots, members)
            class EntryData
            {
            public:
                virtual ~EntryData();
                virtual EntryData* ConstructCopy(LinearHeap& heap) const;
                virtual void CopyTo(void* data) const;
                virtual void ReleaseNodes() const;
                virtual void Destroy();
                virtual bool PropagateUp(Entry* entry) const;

                unsigned short Type;
                unsigned short Flags;
            };

            // src: PDB 1.10.155 (members, pointer view of the snapshot data)
            struct SnapshotPage : public ListNode<SnapshotPage>
            {
                EntryPage* pEntryPage;
                SnapshotPage* pOlderSnapshotPage;
                SnapshotPage* pNewerSnapshotPage;
                EntryData* pData[72];

                // the low bit of a data pointer is a mark, not part of the address
                EntryData* GetCleanData(unsigned int index)
                {
                    return (EntryData*)((unsigned __int64)pData[index] & ~(unsigned __int64)1);
                }
            };

            // src: PDB 1.10.155 (members, helpers)
            class Entry
            {
            public:
                uint8_t unknown000[0x10];
                EntryData* pNative;
                TreeCacheNode* pRenderer;
                Entry* pParent;
                uint8_t unknown028[0x10];

                inline const EntryData* GetDisplayDataBase() const;
                TreeCacheNode* GetRenderData() const { return pRenderer; }
                void SetRenderData(TreeCacheNode* cache) { pRenderer = cache; }
            };

            // src: PDB 1.10.155 (base, members)
            struct EntryPageBase : public ListNode<EntryPageBase>
            {
                unsigned int UseCount;
                void* pSnapshot;
                SnapshotPage* pSnapshotPage;
                SnapshotPage* pDisplaySnapshotPage;
                SnapshotPage* pTempPage;
            };

            // src: PDB 1.10.155 (base, members)
            struct EntryPage : public EntryPageBase
            {
                Entry Entries[72];
            };

            // src: PDB 1.10.155 (members, constructor, GetDisplayData)
            class EntryRef
            {
            public:
                EntryRef(const Entry* entry)
                {
                    // entries live in pages aligned to 4 KB
                    pPage = (EntryPage*)((unsigned __int64)entry & ~(unsigned __int64)0xfff);
                    Index = unsigned(entry - &pPage->Entries[0]);
                }

                EntryData* GetDisplayData() const { return pPage->pDisplaySnapshotPage->GetCleanData(Index); }

                EntryPage* pPage;
                unsigned int Index;
            };

            const EntryData* Entry::GetDisplayDataBase() const
            {
                return EntryRef(this).GetDisplayData();
            }
        }

        // src: PDB 1.10.155 (base, nested data, helpers)
        class TreeNode : public ContextImpl::Entry
        {
        public:
            // src: PDB 1.10.155 (base, slots, Is3D)
            class NodeData : public ContextImpl::EntryData
            {
            public:
                virtual TreeCacheNode* updateCache(TreeCacheNode* pparent, TreeCacheNode* pinsert,
                                                   TreeNode* pnode, unsigned short depth) const;
                virtual void CopyGeomData(TreeNode* node, const TreeNode& source);
                virtual TreeNode* CloneCreate(ContextImpl::Context* context) const;
                virtual bool CloneInit(TreeNode* node, ContextImpl::Context* context) const;

                bool Is3D() const { return (Flags & 0x200) != 0; }   // the node's 3D bit
            };

            const NodeData* GetDisplayData() const { return (const NodeData*)GetDisplayDataBase(); }
        };

        // src: PDB 1.10.155 (bases, members, helpers)
        class TreeCacheNode : public ListNode<TreeCacheNode>, public NewOverrideBase<71>
        {
        public:
            virtual ~TreeCacheNode();

            TreeCacheRoot* pRoot;
            TreeNode* pNode;
            Renderer2DImpl* pRenderer2D;
            TreeCacheNode* pParent;
            uint8_t unknown038[0x10];
            unsigned short Depth;
            unsigned short Flags;
            uint8_t unknown04c[0x24];

            unsigned int GetFlags() const { return Flags; }
            TreeNode* GetNode() const { return pNode; }
            const TreeNode::NodeData* GetNodeData() const { return GetNode()->GetDisplayData(); }
            TreeCacheNode* GetParent() const { return pParent; }

            void UpdateInsertIntoParent(TreeCacheNode*, TreeCacheNode*, const TreeNode::NodeData*, unsigned short);
        };

        // src: PDB 1.10.155 (base, size; its own members are not used here)
        class TreeCacheMeshBase : public TreeCacheNode
        {
        public:
            uint8_t unknown070[0x50];
        };

        // src: PDB 1.10.155 (base, size, constructor; its own members are not used here)
        class TreeCacheText : public TreeCacheMeshBase
        {
        public:
            uint8_t unknown0c0[0xf0];

            TreeCacheText(TreeText* node, Renderer2DImpl* renderer2D, unsigned int flags);
        };

        // src: PDB 1.10.155 (base, nested data)
        class TreeText : public TreeNode
        {
        public:
            // src: PDB 1.10.155 (base, updateCache)
            class NodeData : public TreeNode::NodeData
            {
            public:
                TreeCacheNode* updateCache(TreeCacheNode* pparent, TreeCacheNode* pinsert,
                                           TreeNode* pnode, unsigned short depth) const override;
            };
        };

        TreeCacheNode* TreeText::NodeData::updateCache(TreeCacheNode* pparent, TreeCacheNode* pinsert,
                                                       TreeNode* pnode, unsigned short depth) const
        {
            TreeCacheText* cache = (TreeCacheText*)pnode->GetRenderData();
            if (!cache)
            {
                // keep visible (0x1) and mask-node (0x20); a mask node is also part of a mask (0x40);
                // take the parent's part-of-mask and scale-9 bits (0x40, 0x80)
                unsigned int nodeFlags = (Flags & 0x21) | ((Flags & 0x20) << 1);
                nodeFlags |= pparent->GetFlags() & 0xc0;

                // the text is 3D when any cache ancestor's node is 3D
                bool in3D = false;
                for (TreeCacheNode* up = pparent; up && !in3D; up = up->GetParent())
                {
                    in3D |= up->GetNodeData()->Is3D();
                }

                cache = new ((MemAddressStub*)pparent)
                    TreeCacheText((TreeText*)pnode, pparent->pRenderer2D, nodeFlags | (in3D ? 0x200 : 0));
                if (!cache)
                {
                    return 0;
                }
                pnode->SetRenderData(cache);
            }

            cache->UpdateInsertIntoParent(pparent, pinsert, this, depth);
            return cache;
        }
    }
}
}   // namespace ns_Scaleform_Render_TreeText_NodeData_updateCache
