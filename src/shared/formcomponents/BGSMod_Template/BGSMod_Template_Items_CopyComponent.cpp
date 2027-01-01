#include "f4_common.h"
#include "BSTArray.h"

// src: PC_PDB_2019 0x140051140
// Shared/FormComponents/BGSMod_Template.cpp

class TESForm;

class BaseFormComponent
{
public:
    virtual void v00();
    virtual int GetComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
};

namespace BGSMod
{
namespace Template
{

class Item
{
public:
    struct Data
    {
        struct ContainerData
        {
            void* AttachmentA;
            void* PropertyModA;
            uint32_t uiAttachmentCount;
            uint32_t uiPropertyModCount;
        };

        ContainerData container;    // 0x00
        void** pNameKeywordA;        // 0x18
        uint16_t usLevelMin;             // 0x20
        uint16_t usLevelMax;             // 0x22
        uint16_t usParent;             // 0x24
        uint8_t cTierStartLevel;              // 0x26
        uint8_t cAltLevelsPerTier;              // 0x27
        uint8_t cKeywords;   // 0x28
        uint8_t bDefault;              // 0x29
        uint8_t bFullNameEditorOnly;              // 0x2a
    };

    void* vtable;               // 0x00
    void* strFullName;                 // 0x08
    void* containerData;        // 0x10
    uint32_t uiSize;   // 0x18
    uint32_t unk1c;             // 0x1c
    void* pParentTemplate;                // 0x20
    void** pNameKeywordA;        // 0x28
    uint16_t usParent;             // 0x30
    uint8_t cLevelMin;              // 0x32
    uint8_t cLevelMax;              // 0x33
    uint8_t cKeywords;   // 0x34
    uint8_t cTierStartLevel;              // 0x35
    uint8_t cAltLevelsPerTier;              // 0x36
    uint8_t flags;              // 0x37
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t count, uint32_t itemSize);

struct ItemArray
{
    Item** pBuffer;                // 0x00
    uint32_t iAllocSize;          // 0x08
    uint32_t unk0c;             // 0x0c
    uint32_t iSize;              // 0x10
    uint32_t unk14;             // 0x14

    void SetAllocSize(uint32_t count)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(
            reinterpret_cast<BSTArrayHeapAllocator*>(this));
        BSTArrayBase_SetAllocSize(reinterpret_cast<BSTArrayBase*>(&iSize), allocator,
                      iAllocSize, count, sizeof(Item*));
    }
};

class Items : public BaseFormComponent
{
public:
    ItemArray ItemA;            // 0x08

    virtual void CopyComponent(BaseFormComponent* apCopyFC, TESForm* apOwner);
};

} // namespace Template
} // namespace BGSMod

extern "C"
{
    void BGSMod_Container_GetData(void* container, void* data);
    void* BGSMod_Template_Items_Add(BGSMod::Template::Items* items, BGSMod::Template::Item::Data* data);
    void TESFullName_CopyComponent(void* self, void* copyFC);
    void MemoryManager_UpdateInitState(char* cbuffer, unsigned int* fence);
    void* MemoryManager_Allocate(char* cbuffer, unsigned long long size, unsigned int align, bool unk);
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer[];
}

inline void* operator new[](size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, false);
}

void BGSMod::Template::Items::CopyComponent(BaseFormComponent* apCopyFC, TESForm* apOwner)
{
    if (!apCopyFC)
        return;

    Items* pCopy = static_cast<Items*>(apCopyFC);
    if (pCopy->GetComponentType() != GetComponentType())
        return;

    ClearDataComponent();

    ItemA.SetAllocSize(pCopy->ItemA.iSize);

    for (uint32_t i = 0; i < pCopy->ItemA.iSize; ++i)
    {
        Item::Data copyData;
        copyData.pNameKeywordA = 0;
        copyData.container.AttachmentA = 0;
        copyData.container.PropertyModA = 0;
        copyData.usLevelMin = 0;
        copyData.usLevelMax = 0;
        copyData.usParent = 0xffff;
        copyData.cTierStartLevel = 0;
        copyData.cAltLevelsPerTier = 0;
        copyData.cKeywords = 0;
        copyData.bDefault = 0;
        copyData.bFullNameEditorOnly = 0;
        copyData.container.uiAttachmentCount = 0;
        copyData.container.uiPropertyModCount = 0;

        Item* pItem = pCopy->ItemA.pBuffer[i];

        copyData.cKeywords = pItem->cKeywords;
        copyData.pNameKeywordA = pItem->pNameKeywordA;
        copyData.usLevelMin = pItem->cLevelMin;
        copyData.usLevelMax = pItem->cLevelMax;
        copyData.usParent = pItem->usParent;
        copyData.cTierStartLevel = pItem->cTierStartLevel;
        copyData.cAltLevelsPerTier = pItem->cAltLevelsPerTier;
        copyData.bFullNameEditorOnly = (pItem->flags >> 1) & 1;
        copyData.bDefault = pItem->flags & 1;

        BGSMod_Container_GetData(&pItem->containerData, &copyData);

        if (copyData.cKeywords)
        {
            void** pOld = copyData.pNameKeywordA;
            copyData.pNameKeywordA = new void*[copyData.cKeywords];
            for (uint32_t j = 0; j < copyData.cKeywords; ++j)
                copyData.pNameKeywordA[j] = pOld[j];
        }

        BGSMod_Template_Items_Add(this, &copyData);
        TESFullName_CopyComponent(ItemA.pBuffer[i], pCopy->ItemA.pBuffer[i]);
    }
}
