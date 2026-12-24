// Functions of game/interface/menus/HolotapeMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <windows.h>

// @f4 0x140b81d00
namespace ns_lambda_3917b636_operator_call_HolotapeMenu {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_operator_call_HolotapeMenu(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_3917b636_operator_call_HolotapeMenu

// @f4 0x140b81d50
namespace ns_lambda_4b841932_operator_call_HolotapeMenu {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_HolotapeMenu(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_HolotapeMenu

// @f4 0x140b81da0
namespace ns_HolotapeDataManager_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();

// The array's heap block, set up by the engine's constructor for it.
struct HeapBlock : BSTArrayHeapAllocator {
    HeapBlock() throw() { BSTArrayHeapAllocator_ctor(this); }
};

// The array's element count, set up by the engine's constructor for it.
struct ElementCount : BSTArrayBase {
    ElementCount() throw() { BSTArrayBase_ctor(this); }
};

// The engine's dynamic array, as far as its construction goes.
struct Array : HeapBlock, ElementCount {};

class HolotapeDataManager;

// The one instance of the manager.
extern HolotapeDataManager* BSTSingletonSDMBase_pinstanceS_257;

// Makes a class keep a pointer to its single instance.  src: modding community (BSTSingletonSDM)
template <class T>
struct BSTSingletonSDM {
    BSTSingletonSDM() throw() { BSTSingletonSDMBase_pinstanceS_257 = static_cast<T*>(this); }

    uint8_t unk00;
};

// Keeps the data of the holotapes.  src: RTTI
class HolotapeDataManager : public BSTSingletonSDM<HolotapeDataManager> {
public:
    HolotapeDataManager() throw();
    virtual void Unk00() throw();

    Array unk10;
};

// Registers itself as the single instance and starts out with an empty array.
HolotapeDataManager::HolotapeDataManager() throw()
{
}
}   // namespace ns_HolotapeDataManager_ctor

// @f4 0x140b81e00
namespace ns_HolotapeDataManager_dtor {
void BSTArray_HolotapeSaveData_BSTArrayHeapAllocator_dtor(char*);
extern char HolotapeDataManager_vftable[];
extern char* BSTSingletonSDMBase_pinstanceS_257;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void HolotapeDataManager_dtor(char* p0)
{
    *reinterpret_cast<char**>(((p0 + 0x10) - 0x10)) = HolotapeDataManager_vftable;
    BSTArray_HolotapeSaveData_BSTArrayHeapAllocator_dtor((p0 + 0x10));
    BSTSingletonSDMBase_pinstanceS_257 = 0;
}
}   // namespace ns_HolotapeDataManager_dtor

// @f4 0x140b81e30
namespace ns_HolotapeDataManager_QueryHolotapeData {
struct Tag {};

struct HolotapeDataManager;
struct Object2;
struct Object3;
struct Object4;

struct HolotapeDataManager
{
    uint8_t pad0[0x10];
    Object4* m10;
    uint8_t pad18[0x8];
    int m20;
};

struct Object2
{
    void* m0;
};

struct Object3
{
    void* m0;
};

struct Object4
{
    uint8_t pad0[0x8];
    unsigned char m8;
};

extern "C" void BSFixedString_operator_assign_BSFixedString(void*, void*);

bool HolotapeDataManager_QueryHolotapeData(HolotapeDataManager* apThis, Object2* astrKey, void* val, Tag)
{
    int value;
    Object4* value2;
    void* value3;
    int cur = 0;
    Object3* cur2;
    value = apThis->m20;
    if (value != 0)
    {
        value2 = apThis->m10;
        value3 = astrKey->m0;
        cur2 = (Object3*)value2;
        do
        {
            if ((void*)cur2->m0 == (void*)value3)
            {
                goto L_37;
            }
            cur = cur + 1;
            cur2 = (Object3*)((uint8_t*)cur2 + 0x10);
        } while (((unsigned int)(cur)) < (unsigned int)value);
    }
    return false;
    L_37: ;
    BSFixedString_operator_assign_BSFixedString(val, (uint8_t*)&value2->m8 + (((unsigned __int64)(unsigned int)cur) << 4));
    return true;
}
}   // namespace ns_HolotapeDataManager_QueryHolotapeData

// @f4 0x140b81fb0
namespace ns_HolotapeDataManager_SaveGame {
// addr: 0x140b81fb0

class BSFixedString
{
public:
    const char* BSFixedString_QString() const;   // QString
    void* pData;
};

struct HolotapeSaveData
{
    BSFixedString name;
    BSFixedString value;
};

class BGSSaveGameBuffer
{
public:
    void* pUnk00;
    char* pBuffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
    void BGSSaveGameBuffer_ExpandBuffer(uint32_t auiSize);   // ExpandBuffer
    void BGSSaveGameBuffer_SaveString(const char* apString, uint32_t auiFlags);   // SaveString
    void BGSSaveGameBuffer_SaveVariableSizedValue_part(const void* apData, uint32_t auiSize, uint32_t auiType, uint32_t auiMeta);   // SaveDataEndian
    template <class T>
    void Put(T aValue, uint32_t auiSize)
    {
        uint32_t uiNewPos = iBufferPosition + auiSize;
        if (uiNewPos > iBufferSize)
            BGSSaveGameBuffer_ExpandBuffer(uiNewPos);
        *reinterpret_cast<T*>(pBuffer + iBufferPosition) = aValue;
        iBufferPosition = uiNewPos;
    }
    void SaveData(const void* apData, uint32_t auiSize, uint32_t auiType, uint32_t auiMeta)
    {
        if (auiSize == 4)
            Put(*static_cast<const uint32_t*>(apData), auiSize);
        else
            BGSSaveGameBuffer_SaveVariableSizedValue_part(apData, auiSize, auiType, auiMeta);
    }
};

class HolotapeDataManager_140b81fb0
{
public:
    uint8_t pad00[16];
    HolotapeSaveData* pHolotapesData;
    uint32_t uiCapacity;
    uint32_t uiPad1c;
    uint32_t uiSize;
    void HolotapeDataManager_SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
};

// src: public symbol name, PC_PDB_2019 0x140b81fb0 HolotapeDataManager::SaveGame
void HolotapeDataManager_140b81fb0::HolotapeDataManager_SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    uint32_t uiNum = uiSize;
    apSaveGameBuffer->SaveData(&uiNum, 4, 1, 0);
    for (uint32_t i = 0; i < uiNum; ++i)
    {
        apSaveGameBuffer->BGSSaveGameBuffer_SaveString(pHolotapesData[i].name.BSFixedString_QString(), 0);
        apSaveGameBuffer->BGSSaveGameBuffer_SaveString(pHolotapesData[i].value.BSFixedString_QString(), 0);
    }
}
}   // namespace ns_HolotapeDataManager_SaveGame
