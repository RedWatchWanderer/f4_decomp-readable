// Functions of shared/formcomponents/BGSMod_Template in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x140050720
namespace ns_BGSMod_Template_Item_ctor_BGSMod_Template_Item_BGSMod_Template_Item_Data {
// src: PC_PDB_2019 0x140050720
// Shared/FormComponents/BGSMod_Template.cpp

// The memory context an item copy runs in.
const uint32_t kContextItemCopy = 0x62;

class BGSKeyword;
class Items;

class BGSLocalizedString
{
public:
    BGSLocalizedString();
    void SetString(const char* apString);

    const char* pString; // 0x00
};

class BaseFormComponent;

class TESFullName
{
public:
    TESFullName() {}
    virtual ~TESFullName();
    virtual bool v01() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void v04();
    virtual void v05();
    virtual void CopyComponent(BaseFormComponent* apCopyFC);
    virtual unsigned int GetFullNameLength() const;
    virtual const char* GetFullName() const;

    BGSLocalizedString cName; // 0x08
};

namespace BGSMod
{
    class Container
    {
    public:
        struct Data
        {
            uint64_t unk00;  // 0x00
            uint64_t unk08;  // 0x08
            uint32_t unk10;  // 0x10
            uint32_t unk14;  // 0x14
        };

        Container(const Container& arCopy, const Data& arData);
        void GetData(Data& arData) const;
        void Set(const Data& arData);

        uint64_t unk00; // 0x00
        uint32_t unk08; // 0x08
        uint32_t unk0C; // 0x0C
    };

    class Template
    {
    public:
        class Item : public TESFullName, public Container
        {
        public:
            struct Data : Container::Data
            {
                BGSKeyword** pNameKeywordA;      // 0x18
                unsigned short usLevelMin;       // 0x20
                unsigned short usLevelMax;       // 0x22
                unsigned short usParent;         // 0x24
                unsigned char cTierStartLevel;   // 0x26
                unsigned char cAltLevelsPerTier; // 0x27
                unsigned char cKeywords;         // 0x28
                bool bDefault;                   // 0x29
                bool bFullNameEditorOnly;        // 0x2A
            };

            Item(const Item& arItem, Data& arData);
            void SetName(Data& arData);

            Items* pParentTemplate;          // 0x20
            BGSKeyword** pNameKeywordA;      // 0x28
            unsigned short usParent;         // 0x30
            unsigned char cLevelMin;         // 0x32
            unsigned char cLevelMax;         // 0x33
            unsigned char cKeywords;         // 0x34
            unsigned char cTierStartLevel;   // 0x35
            unsigned char cAltLevelsPerTier; // 0x36
            bool bDefault : 1;               // 0x37
            bool bFullNameEditorOnly : 1;
        };
    };
}

// Runs the enclosed code in a memory context and restores the thread's previous
// context on the way out.
class BSMemoryContext
{
public:
    BSMemoryContext(uint32_t auiContext) : m_uiPrevious(etMemContextS_2)
    {
        etMemContextS_2 = auiContext;
    }

    ~BSMemoryContext()
    {
        etMemContextS_2 = m_uiPrevious;
    }

private:
    uint32_t m_uiPrevious;
};

BGSMod::Template::Item::Item(const Item& arItem, Data& arData)
    : TESFullName(), Container(arItem, arData)
{
    pParentTemplate = arItem.pParentTemplate;
    usParent = arItem.usParent;
    cLevelMin = arItem.cLevelMin;
    cLevelMax = arItem.cLevelMax;
    bDefault = false;
    cKeywords = 0;
    pNameKeywordA = 0;

    SetName(arData);

    const char* pFullName = arItem.GetFullName();

    BSMemoryContext context(kContextItemCopy);
    cName.SetString(pFullName);
}
}   // namespace ns_BGSMod_Template_Item_ctor_BGSMod_Template_Item_BGSMod_Template_Item_Data

// @f4 0x140051060
namespace ns_BGSMod_Template_Items_dtor {
class BaseFormComponent {
public:
    virtual ~BaseFormComponent() {}
};
extern void BSTArrayBase_dtor(BSTArrayBase* elements);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);
struct ModItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;
    ~ModItemArray() {
        if (allocator.data) {
            allocator.Deallocate();
            elements.size = 0;
        }
        BSTArrayBase_dtor(&elements);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};
namespace BGSMod { namespace Template {
class Items : public BaseFormComponent {
public:
    virtual ~Items();
    ModItemArray items;
};
}}
extern void BGSMod_Template_Items_ClearDataComponent(BGSMod::Template::Items* items);

// src: RTTI for BGSMod::Template::Items; destroys its item contents and storage.
BGSMod::Template::Items::~Items()
{
    BGSMod_Template_Items_ClearDataComponent(this);
}
}   // namespace ns_BGSMod_Template_Items_dtor

// @f4 0x140051400
namespace ns_BGSMod_Template_Items_Load {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline void* Unknown_Allocate(MemoryManager& manager, size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&manager, &MemoryManager_Instance_uiinitFence);
    }
    return manager.Allocate(size, 0, false);
}

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// The plugin file being read.
class Unknown_File {
public:
    uint32_t TESFile_GetTESChunk();
    bool TESFile_NextChunk();
    bool TESFile_GetChunkData_void_u_int(void* buffer, uint32_t size);
};

static const uint32_t kUnknown_ObjectCount = 0x4554424f;
static const uint32_t kUnknown_Stop = 0x504f5453;

class Unknown;

// TESFullName and BGSMod::Template::Item vtables.  src: f4decomp_symbols.json
extern const void* TESFullName_vftable_2[];
extern const void* BGSMod_Template_Item_vftable[];

void BGSLocalizedString_ctor_void(void* name) throw();

// The name component.  src: RTTI (TESFullName)
struct Unknown_FullName {
    Unknown_FullName()
    {
        vtable = TESFullName_vftable_2;
        BGSLocalizedString_ctor_void(&name);
    }

    const void* const* vtable;
    const char* name;
};

// The keyword container of an item (BGSMod::Container).
// src: PC_PDB_2019 0x140050d00
struct Unknown_Container {
    Unknown_Container() : data(0), size(0) {}

    void* data;
    uint32_t size;
};

// One item of the template (BGSMod::Template::Item).  src: RTTI
// src: PC_PDB_2019 0x1400523f0
struct Unknown_Item : Unknown_FullName, Unknown_Container {
    Unknown_Item()
    {
        bDefault = false;
        bFullNameEditorOnly = false;
        vtable = BGSMod_Template_Item_vftable;
        pParentTemplate = 0;
        pNameKeywordA = 0;
        usParent = 0xffff;
        cLevelMin = 0;
        cLevelMax = 0;
        cKeywords = 0;
        cTierStartLevel = 0;
        cAltLevelsPerTier = 0;
    }
    void BGSMod_Template_Item_Load(Unknown_File* apFile);

    Unknown* pParentTemplate;
    void** pNameKeywordA;
    uint16_t usParent;
    uint8_t cLevelMin;
    uint8_t cLevelMax;
    uint8_t cKeywords;
    uint8_t cTierStartLevel;
    uint8_t cAltLevelsPerTier;
    bool bDefault : 1;
    bool bFullNameEditorOnly : 1;
};

// A BSTArray of template items.
struct Unknown_Items {
    Unknown_Item** Data() const { return static_cast<Unknown_Item**>(allocator.data); }

    void Reserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_SetAllocSize(&base, functor, allocator.capacity, count, 8);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    }

    void Push(Unknown_Item* item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 8);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (&Data()[index]) Unknown_Item*(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

inline bool Unknown_IsStop(Unknown_File* file)
{
    return file->TESFile_GetTESChunk() == kUnknown_Stop;
}

// A template: its items.  src: RTTI (BGSMod::Template)
class Unknown {
public:
    void BGSMod_Template_Items_Load(Unknown_File* file);

    uint64_t unk00;
    Unknown_Items items;
};

// Reads the items of the template from the file, up to the STOP chunk.
void Unknown::BGSMod_Template_Items_Load(Unknown_File* file)
{
    bool done = false;
    do {
        uint32_t type = file->TESFile_GetTESChunk();
        if (!type) {
            return;
        }
        switch (type) {
        case kUnknown_ObjectCount: {
            uint32_t count;
            file->TESFile_GetChunkData_void_u_int(&count, 4);
            file->TESFile_NextChunk();
            if (!count) {
                return;
            }
            Unknown_Items* list = &items;
            list->Reserve(count);
            for (uint32_t i = 0; i < count; ++i) {
                Unknown_Item* item = new (Unknown_Allocate(MemoryManager_Instance_cbuffer, sizeof(Unknown_Item))) Unknown_Item;
                if (item) {
                    item->pParentTemplate = this;
                    item->BGSMod_Template_Item_Load(file);
                    list->Push(item);
                }
            }
            done = Unknown_IsStop(file);
            break;
        }
        case kUnknown_Stop:
            return;
        }
    } while (!done && file->TESFile_NextChunk());
}
}   // namespace ns_BGSMod_Template_Items_Load

// @f4 0x140051700
namespace ns_BGSMod_Template_Items_CreateInstanceDataForReference {
// src: PC_PDB_2019 0x140051700
// Shared/FormComponents/BGSMod_Template.cpp

// The memory context instance-data creation runs in.
const uint32_t kContextInstanceData = 0x57;

class TESBoundObject;
class ExtraDataList;

struct INSTANCE_FILTER
{
    unsigned int uiLevelOverride;    // 0x00
    unsigned char cTierStartLevel;   // 0x04
    unsigned char cAltLevelsPerTier; // 0x05
    bool bEpic;                      // 0x06
    uint64_t unk08;                  // 0x08
    uint64_t unk10;                  // 0x10
    uint64_t unk18;                  // 0x18
    uint64_t unk20;                  // 0x20
};

struct OBJ_REFR
{
    uint64_t unk00;          // 0x00
    uint64_t unk08;          // 0x08
    uint64_t unk10;          // 0x10
    uint64_t unk18;          // 0x18
    TESBoundObject* pObject; // 0x20
    uint64_t unk28;          // 0x28
};

class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual bool AddChange(int aiChange);

    uint64_t unk08;             // 0x08
    uint64_t unk10;             // 0x10
    uint64_t unk18;             // 0x18
    uint64_t unk20;             // 0x20
    uint64_t unk28;             // 0x28
    uint64_t unk30;             // 0x30
    uint64_t unk38;             // 0x38
    uint64_t unk40;             // 0x40
    uint64_t unk48;             // 0x48
    uint64_t unk50;             // 0x50
    uint64_t unk58;             // 0x58
    uint64_t unk60;             // 0x60
    uint64_t unk68;             // 0x68
    uint64_t unk70;             // 0x70
    uint64_t unk78;             // 0x78
    uint64_t unk80;             // 0x80
    uint64_t unk88;             // 0x88
    uint64_t unk90;             // 0x90
    uint64_t unk98;             // 0x98
    uint64_t unkA0;             // 0xA0
    uint64_t unkA8;             // 0xA8
    uint64_t unkB0;             // 0xB0
    uint64_t unkB8;             // 0xB8
    OBJ_REFR data;              // 0xC0
    uint64_t unkF0;             // 0xF0
    uint64_t unkF8;             // 0xF8
    ExtraDataList* spExtraList; // 0x100
};

namespace BGSMod
{
    class Template
    {
    public:
        class Items
        {
        public:
            static bool CreateInstanceDataForReference(TESObjectREFR* apRef, const INSTANCE_FILTER* apInstanceFilter, bool abUseDefault);
            static bool CreateInstanceDataForObjectAndExtra(TESBoundObject& arObject, ExtraDataList& arExtraList, const INSTANCE_FILTER* apInstanceFilter, bool abUseDefault);
        };
    };
}

// Runs the enclosed code in a memory context and restores the thread's previous
// context on the way out.
class BSMemoryContext
{
public:
    BSMemoryContext(uint32_t auiContext) : m_uiPrevious(etMemContextS_2)
    {
        etMemContextS_2 = auiContext;
    }

    ~BSMemoryContext()
    {
        etMemContextS_2 = m_uiPrevious;
    }

private:
    uint32_t m_uiPrevious;
};

bool BGSMod::Template::Items::CreateInstanceDataForReference(TESObjectREFR* apRef, const INSTANCE_FILTER* apInstanceFilter, bool abUseDefault)
{
    bool bCreated = false;
    {
        BSMemoryContext context(kContextInstanceData);

        if (apRef)
        {
            TESBoundObject* pObject = apRef->data.pObject;
            if (pObject)
            {
                bCreated = CreateInstanceDataForObjectAndExtra(*pObject, *apRef->spExtraList, apInstanceFilter, abUseDefault);
                if (bCreated)
                    apRef->AddChange((int)0x80000000);
            }
        }
    }
    return bCreated;
}
}   // namespace ns_BGSMod_Template_Items_CreateInstanceDataForReference

// @f4 0x140052af0
namespace ns_TESFullName_SetFullName {
// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

// class key unknown (no RTTI)
class BGSLocalizedString {
public:
    // BGSLocalizedString::SetString(char*)  // src: modding community (Buffout 4 PDB)
    void SetString(char* value);
};

// src: RTTI (class key)
class TESFullName {
public:
    void SetFullName(char* value);

    uint8_t pad00[0x8];
    BGSLocalizedString bGSLocalizedString;
};

// Forwards to the bGSLocalizedString in memory context 98.  src: modding community (Buffout 4 PDB)
void TESFullName::SetFullName(char* value)
{
    MemoryContextScope context(98);
    bGSLocalizedString.SetString(value);
}
}   // namespace ns_TESFullName_SetFullName
