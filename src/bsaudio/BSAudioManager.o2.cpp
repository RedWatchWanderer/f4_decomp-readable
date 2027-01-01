// Functions of bsaudio/BSAudioManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include "NiPoint3.h"
#include "BSSimpleList.h"
#include "BSScrapArray.h"
#include <new>
#include "BSSpinLock.h"
#include <stdlib.h>
#include "MemoryManager.h"
#include <string.h>
#include <math.h>
#include "hkPlanarPrelude.h"
#include "shared/BSFixedStringIBSTCreatorIProcedureEntry.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BlockPool.h"
#include "shared/Container.h"
#include "shared/Cursor.h"
#include "shared/FactoryMapEntry.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashMapEntry.h"
#include "shared/IBSTCreator.h"
#include "shared/NodeQueue.h"
#include "shared/PoolBlock.h"
#include "shared/QueueNode.h"
#include "shared/ScatterEntry.h"
#include "shared/TableEntry.h"
#include "shared/MapEntry.h"
#include "shared/BSISoundOutputModel.h"
#include "NiAVObject.h"
#include "shared/HashTable.h"
#include "shared/BSAudio.h"
#include "BSFixedString.h"
#include "BSTSingletonImplicit.h"
#include "shared/RefCountedBlock.h"
#include "shared/CategoryFadeDesc.h"
#include "layout/BSTBTreePolicy_BSGameSound.h"
#include "layout/BSTList_BSGameSound.h"
#include "layout/NiPointer_NiAVObject.h"

// @f4 0x141ae28c0  bscore/bstlist.inl:1314
namespace ns_BSTListHeapAllocator_BSGameSound_Deallocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTListHeapAllocator_BSGameSound_Deallocate(void*, void* apNode)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apNode, false);
}
}   // namespace ns_BSTListHeapAllocator_BSGameSound_Deallocate

// @f4 0x141ae2900  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSGameSound {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSGameSound(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSGameSound

// @f4 0x141ae2940  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSMultisound {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSMultisound(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSMultisound

// @f4 0x141ae2980  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSSoundInfo {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSSoundInfo(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSSoundInfo

// @f4 0x141ae29c0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_SndCallbackEntry {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_SndCallbackEntry(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_SndCallbackEntry

// @f4 0x141ae2a00  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_CategoryChangeCrossfade {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_CategoryChangeCrossfade(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_CategoryChangeCrossfade

// @f4 0x141ae2a40  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_SyncedSeekInfo {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_SyncedSeekInfo(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_SyncedSeekInfo

// @f4 0x141ae2a80  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_VolumeFadeDesc {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_VolumeFadeDesc(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_VolumeFadeDesc

// @f4 0x141ae2ac0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_NiPointer_NiAVObject {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_NiPointer_NiAVObject(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_NiPointer_NiAVObject

// @f4 0x141ae2b00  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSISoundCategory {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSISoundCategory(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSISoundCategory

// @f4 0x141ae2b40  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSISoundOutputModel_float {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSISoundOutputModel_float(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSISoundOutputModel_float

// @f4 0x141ae2b80  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_NiAVObject_BSISoundOutputModel {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_NiAVObject_BSISoundOutputModel(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_NiAVObject_BSISoundOutputModel

// @f4 0x141ae2bc0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_NiAVObject_NiPoint3 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_NiAVObject_NiPoint3(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_NiAVObject_NiPoint3

// @f4 0x141ae2c00  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSISoundCategoryUtils {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSISoundCategoryUtils(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSISoundCategoryUtils

// @f4 0x141ae2c50  bsaudio/BSAudioManager.cpp:670
namespace ns_DeferMessage {
struct BSSoundMessage {
    char pad0[4];
    uint16_t word4;
    char pad6[0x22];
    BSSoundMessage* pNext;
    char pad30[8];
    uint32_t uiID;
    uint32_t flags;
};

class SoundMessageList {
public:
    BSSoundMessage* pHead;
    void PushBack(BSSoundMessage* cmd);
};

extern SoundMessageList DeferredMessages;

void DeferMessage(BSSoundMessage* arMsgToDefer) {
    if ((arMsgToDefer->flags & 0x7fffffff) != 0x17) {
        BSSoundMessage* node = DeferredMessages.pHead;
        bool done = false;
        while (!done) {
            if (!node)
                done = true;
            else {
                if (node->uiID == arMsgToDefer->uiID) {
                    uint32_t type = node->flags & 0x7fffffff;
                    if (type == (arMsgToDefer->flags & 0x7fffffff)) {
                        if (type == 0x12 && node->word4 == 0x18)
                            node->flags = (node->flags & 0x80000018) | 0x18;
                        else
                            node->flags = node->flags & 0x80000000;
                    }
                }
                node = node->pNext;
            }
        }
    }
    DeferredMessages.PushBack(arMsgToDefer);
}
}   // namespace ns_DeferMessage

// @f4 0x141ae2cd0  bscore/bstbtree.h:1122
namespace ns_BSTBTreePolicy_DeleteNode_BSGameSound {
struct Node { char pad00[0x30]; Node* pNodes[7]; unsigned int uiUsedEntries; };   // the members used here

void BSTObjectArenaScrapAlloc_Deallocate(void);

void BSTBTreePolicy_DeleteNode_BSGameSound(layout::BSTBTreePolicy_BSGameSound* apArg1, Node* apNode, uint8_t abFreeMemory)
{
    layout::BSTBTreePolicy_BSGameSound* obj = apArg1;
    if (abFreeMemory != 0)
    {
        BSTObjectArenaScrapAlloc_Deallocate();
        obj->uiAllocatedSize -= 6;
    }
    else
    {
        void* value = obj->pAvailNodes;
        apNode->uiUsedEntries = 0;
        apNode->pNodes[0] = reinterpret_cast<Node*>(value);
        obj->pAvailNodes = apNode;
    }
}
}   // namespace ns_BSTBTreePolicy_DeleteNode_BSGameSound

// @f4 0x141ae2d10  bssystem/bstcreatefactory.h:92
namespace ns_BSTCreateFactoryManager_BSFixedString_BSAudio_4_Destroy {
// src: RTTI (class key)

// class key unknown (no RTTI)

// Makes and destroys objects of type T.  src: modding community (Buffout 4 PDB)
template <class T>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    // src: reasoned (creator slot 1)
    virtual T* CreateImpl() const = 0;
    // src: reasoned (creator slot 2)
    virtual void Destroy(T* object) const = 0;
};

// src: modding community (Buffout 4 PDB)

// The creators registered for each key.  src: modding community (Buffout 4 PDB)
template <class Key, class Factory, uint32_t Size, template <class> class Singleton>
class BSTFactoryManager;

typedef BSTFactoryManager<BSFixedString, IBSTCreator<BSAudio>, 4, BSTSingletonImplicit> BSAudioFactoryManager;

template <>
class BSTFactoryManager<BSFixedString, IBSTCreator<BSAudio>, 4, BSTSingletonImplicit> {
public:
    // BSTFactoryManager::GetFactory  // src: modding community (Buffout 4 PDB)
    IBSTCreator<BSAudio>* BSTFactoryManager_GetFactory_BSAudio(BSFixedString& key);
};

template <>
class BSTSingletonImplicit<BSAudioFactoryManager> {
public:
    // BSTSingletonImplicit::QInstance  // src: modding community (Buffout 4 PDB)
    static BSAudioFactoryManager* BSTSingletonImplicit_QInstance_BSAudio();
};

// Creates and destroys objects through the creator registered for a key.  src: modding community (Buffout 4 PDB)
template <class Key, class T, uint32_t Size>
class BSTCreateFactoryManager {
public:
    static T* Create(Key& key);
    static void Destroy(Key& key, T* object);
};

// Destroys a BSAudio with the creator registered for key.  src: modding community (Buffout 4 PDB)
template <>
void BSTCreateFactoryManager<BSFixedString, BSAudio, 4>::Destroy(BSFixedString& arIdentifier, BSAudio* apCreatedObject)
{
    IBSTCreator<BSAudio>* factory = BSTSingletonImplicit<BSAudioFactoryManager>::BSTSingletonImplicit_QInstance_BSAudio()->BSTFactoryManager_GetFactory_BSAudio(arIdentifier);
    if (factory) {
        factory->Destroy(apCreatedObject);
    }
}
}   // namespace ns_BSTCreateFactoryManager_BSFixedString_BSAudio_4_Destroy

// @f4 0x141ae2d50  bscore/bstlist.inl:1077
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTList_BSGameSound_BSTListHeapAllocator_DestroyList(layout::BSTList_BSGameSound* apArg1)
{
    void* lValue = apArg1->pList;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, lValue, 0);
    apArg1->pList = nullptr;
}

// @f4 0x141ae2df0  bscore/BSTScatterTable.h:211
namespace ns_BSTScatterTableKernel_DestructEntry_CategoryChangeCrossfade {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);


// Holder of one reference: the counted block at offset 8 and a second pointer at offset 0x10.
struct ReferenceHolder {
    uint64_t field_0;
    RefCountedBlock* Value;
    void* pNext;
};

// Drops the holder's reference and clears the holder's second pointer. The block is freed when its count reaches zero.
void BSTScatterTableKernel_DestructEntry_CategoryChangeCrossfade(ReferenceHolder* apEntry)
{
    RefCountedBlock* block = apEntry->Value;
    apEntry->pNext = nullptr;
    if (block != nullptr && _InterlockedDecrement(&block->refCount) == 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
    }
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_CategoryChangeCrossfade

// @f4 0x141ae2e80  bscore/BSTScatterTable.h:211
namespace ns_BSTScatterTableKernel_DestructEntry_VolumeFadeDesc {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);


// Holder of one reference: the counted block at offset 8 and a second pointer at offset 0x10.
struct ReferenceHolder {
    uint64_t field_0;
    RefCountedBlock* Value;
    void* pNext;
};

// Drops the holder's reference and clears the holder's second pointer. The block is freed when its count reaches zero.
void BSTScatterTableKernel_DestructEntry_VolumeFadeDesc(ReferenceHolder* apEntry)
{
    RefCountedBlock* block = apEntry->Value;
    apEntry->pNext = nullptr;
    if (block != nullptr && _InterlockedDecrement(&block->refCount) == 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
    }
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_VolumeFadeDesc

// @f4 0x141ae2f50  bscore/BSTScatterTable.h:211
namespace ns_BSTScatterTableKernel_DestructEntry_BSISoundCategoryUtils {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);


// Holder of one reference: the counted block at offset 8 and a second pointer at offset 0x10.
struct ReferenceHolder {
    uint64_t field_0;
    RefCountedBlock* Value;
    void* pNext;
};

// Drops the holder's reference and clears the holder's second pointer. The block is freed when its count reaches zero.
void BSTScatterTableKernel_DestructEntry_BSISoundCategoryUtils(ReferenceHolder* apEntry)
{
    RefCountedBlock* block = apEntry->Value;
    apEntry->pNext = nullptr;
    if (block != nullptr && _InterlockedDecrement(&block->refCount) == 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
    }
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_BSISoundCategoryUtils

// @f4 0x141ae2ff0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BSMultisoundComponent_BSTArrayHeapAllocator_DestructItems {
template<unsigned N>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacityAndFlags;
    union {
        void* heap;
        unsigned char local[N];
    };
    void* GetData() { return capacityAndFlags & 0x80000000u ? local : heap; }
};

extern void BSTSmallArrayHeapAllocatorCore_Deallocate(BSTSmallArrayHeapAllocator<24>*) throw();
extern void BSTArrayBase_dtor(BSTArrayBase*) throw();

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
public:
    ~BSTArray() {
        if (this->GetData()) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

class BSISoundDescriptor {
public:
    struct Resolution {
        unsigned char resolutionData[0x30];
        BSTArray<unsigned char, BSTSmallArrayHeapAllocator<24> > extraData;
    };
};

struct SoundPlaybackSettings {
    int index;
    unsigned char volume;
    unsigned char frequency;
    unsigned short settings;
    bool enabled;
    unsigned char playbackState[7];

};

struct BSMultisoundComponent {
    BSISoundDescriptor::Resolution sound;
    SoundPlaybackSettings playback;
};

template<>
// src: PC_PDB_2019 0x141ae2ff0
void BSTArray<BSMultisoundComponent, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    BSMultisoundComponent* next = static_cast<BSMultisoundComponent*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~BSMultisoundComponent();
}
}   // namespace ns_BSTArray_BSMultisoundComponent_BSTArrayHeapAllocator_DestructItems

// @f4 0x141ae3070  bscore/BSTArray.inl:1452
namespace ns_BSTArray_PendingAudioIO_BSTArrayHeapAllocator_DestructItems {
template<unsigned N>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacityAndFlags;
    union {
        void* heap;
        unsigned char local[N];
    };
    void* GetData() { return capacityAndFlags & 0x80000000u ? local : heap; }
};

extern void BSTSmallArrayHeapAllocatorCore_Deallocate(BSTSmallArrayHeapAllocator<32>*) throw();
extern void BSTArrayBase_dtor(BSTArrayBase*) throw();

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
public:
    ~BSTArray() {
        if (this->GetData()) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

namespace {
struct PendingAudioIO {
    unsigned char requestData[0x10];
    BSTArray<unsigned char, BSTSmallArrayHeapAllocator<32> > extraData;
};
}

template<>
// src: PC_PDB_2019 0x141ae3070
void BSTArray<PendingAudioIO, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    PendingAudioIO* ploc = static_cast<PendingAudioIO*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++ploc)
        ploc->~PendingAudioIO();
}
}   // namespace ns_BSTArray_PendingAudioIO_BSTArrayHeapAllocator_DestructItems

// @f4 0x141ae32d0  bsaudio/BSAudioManager.cpp:222
extern volatile long IOTask_iStaticCounter;
extern volatile long IOTask_iStaticOffset;

union QueueKey {
    uint64_t value;
    struct { uint16_t sequence; uint16_t serialLow; uint16_t serialHigh; uint8_t type; uint8_t priority; } parts;
};

class QueuedResourceTask {
public:
    virtual void GenerateKey();
    QueueKey iKey;
};

// src: PC_PDB_2019 0x141ae32d0
void QueuedResourceTask::GenerateKey() {
    const unsigned int sequence = _InterlockedIncrement(&IOTask_iStaticCounter);
    const unsigned char priority = iKey.parts.priority;
    const unsigned int serial = _InterlockedIncrement(&IOTask_iStaticOffset);
    iKey.value = static_cast<unsigned short>(sequence) + ((uint64_t(3) << 48) + ((int64_t(serial) << 16) + (uint64_t(priority) << 56)));
}

// @f4 0x141ae3320  bscore/BSTArray.inl:481
// src: PDB 1.10.155 name BSTArray::GetAt.
// name: inline/heap storage flag 0x80000000

struct BSSimpleArray {
    uint32_t flags;
    uint32_t size;
    void* data;
};

// description (ours): (returns a pointer to element `index`, inline or heap storage)
void* BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_GetAt(BSSimpleArray* array, uint32_t index)
{
    char* base;
    if (array->flags & 0x80000000) {
        base = reinterpret_cast<char*>(array) + 8;
    } else {
        base = static_cast<char*>(array->data);
    }
    return base + static_cast<size_t>(index) * 4;
}

// @f4 0x141ae3340  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_BSGameSound {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_BSGameSound(void*);

void BSTHashMapBase_GetAt_BSGameSound(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_BSGameSound(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_BSGameSound

// @f4 0x141ae3350  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_BSMultisound {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_BSMultisound(void*);

void BSTHashMapBase_GetAt_BSMultisound(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_BSMultisound(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_BSMultisound

// @f4 0x141ae3360  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_BSSoundInfo {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_BSSoundInfo(void*);

void BSTHashMapBase_GetAt_BSSoundInfo(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_BSSoundInfo(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_BSSoundInfo

// @f4 0x141ae3370  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_SndCallbackEntry {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_SndCallbackEntry(void*);

void BSTHashMapBase_GetAt_SndCallbackEntry(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_SndCallbackEntry(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_SndCallbackEntry

// @f4 0x141ae3380  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_CategoryChangeCrossfade {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_CategoryChangeCrossfade(void*);

void BSTHashMapBase_GetAt_CategoryChangeCrossfade(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_CategoryChangeCrossfade(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_CategoryChangeCrossfade

// @f4 0x141ae3390  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_SyncedSeekInfo {
// BSTHashMapBase_GetAt_SyncedSeekInfo: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_BSAudioManager_7(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_GetAt_SyncedSeekInfo(const uint32_t& a_key, void* a_value);
};
void Owner::BSTHashMapBase_GetAt_SyncedSeekInfo(const uint32_t& aKey, void* aValue)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, aKey, 0);
	t->BSTScatterTableKernel_GetAt_BSAudioManager_7(t->entries, hash, aKey, aValue);
}
}   // namespace ns_BSTHashMapBase_GetAt_SyncedSeekInfo

// @f4 0x141ae3400  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_NiPointer_NiAVObject {
// BSTHashMapBase_GetAt_NiPointer_NiAVObject: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiPointer_NiAVObject_BSAudioManager(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_GetAt_NiPointer_NiAVObject(const uint32_t& a_key, void* a_value);
};
void Owner::BSTHashMapBase_GetAt_NiPointer_NiAVObject(const uint32_t& aKey, void* aValue)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, aKey, 0);
	t->BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiPointer_NiAVObject_BSAudioManager(t->entries, hash, aKey, aValue);
}
}   // namespace ns_BSTHashMapBase_GetAt_NiPointer_NiAVObject

// @f4 0x141ae34c0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSAudioManager_10 {
struct BSTScatterTableEntry_unsigned_int_BSGameSound_ptr {
    uint32_t Key;
    uint32_t pad04;
    uint64_t Value;
    BSTScatterTableEntry_unsigned_int_BSGameSound_ptr* pNext;
};

struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t m_next;
    BSTScatterTableEntry_unsigned_int_BSGameSound_ptr* pTerminator;

    BSTScatterTableEntry_unsigned_int_BSGameSound_ptr* BSTScatterTableKernel_GetAt_BSAudioManager_9(BSTScatterTableEntry_unsigned_int_BSGameSound_ptr* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

BSTScatterTableEntry_unsigned_int_BSGameSound_ptr* BSTScatterTableKernel::BSTScatterTableKernel_GetAt_BSAudioManager_9(BSTScatterTableEntry_unsigned_int_BSGameSound_ptr* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    BSTScatterTableEntry_unsigned_int_BSGameSound_ptr* presult = 0;
    if (apTable) {
        BSTScatterTableEntry_unsigned_int_BSGameSound_ptr* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry && pentry->pNext) {
            uint32_t k = aKey;
            do {
                if (pentry->Key == k) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->pNext;
            } while (pentry && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSAudioManager_10

// @f4 0x141ae3520  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSAudioManager_11 {
struct BSTScatterTableEntry_unsigned_int_BSMultisound_ptr {
    uint32_t Key;
    uint32_t pad04;
    uint64_t Value;
    BSTScatterTableEntry_unsigned_int_BSMultisound_ptr* pNext;
};

struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t m_next;
    BSTScatterTableEntry_unsigned_int_BSMultisound_ptr* pTerminator;

    BSTScatterTableEntry_unsigned_int_BSMultisound_ptr* BSTScatterTableKernel_GetAt_BSAudioManager_10(BSTScatterTableEntry_unsigned_int_BSMultisound_ptr* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

BSTScatterTableEntry_unsigned_int_BSMultisound_ptr* BSTScatterTableKernel::BSTScatterTableKernel_GetAt_BSAudioManager_10(BSTScatterTableEntry_unsigned_int_BSMultisound_ptr* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    BSTScatterTableEntry_unsigned_int_BSMultisound_ptr* presult = 0;
    if (apTable) {
        BSTScatterTableEntry_unsigned_int_BSMultisound_ptr* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry && pentry->pNext) {
            uint32_t k = aKey;
            do {
                if (pentry->Key == k) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->pNext;
            } while (pentry && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSAudioManager_11

// @f4 0x141ae3580  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSAudioManager_12 {
struct BSTScatterTableEntry_unsigned_int_BSSoundInfo_ptr {
    uint32_t Key;
    uint32_t pad04;
    uint64_t Value;
    BSTScatterTableEntry_unsigned_int_BSSoundInfo_ptr* pNext;
};

struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t m_next;
    BSTScatterTableEntry_unsigned_int_BSSoundInfo_ptr* pTerminator;

    BSTScatterTableEntry_unsigned_int_BSSoundInfo_ptr* BSTScatterTableKernel_GetAt_BSAudioManager_11(BSTScatterTableEntry_unsigned_int_BSSoundInfo_ptr* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

BSTScatterTableEntry_unsigned_int_BSSoundInfo_ptr* BSTScatterTableKernel::BSTScatterTableKernel_GetAt_BSAudioManager_11(BSTScatterTableEntry_unsigned_int_BSSoundInfo_ptr* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    BSTScatterTableEntry_unsigned_int_BSSoundInfo_ptr* presult = 0;
    if (apTable) {
        BSTScatterTableEntry_unsigned_int_BSSoundInfo_ptr* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry && pentry->pNext) {
            uint32_t k = aKey;
            do {
                if (pentry->Key == k) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->pNext;
            } while (pentry && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSAudioManager_12

// @f4 0x141ae3630  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSAudioManager_13 {
struct TableEntry {
    uint32_t Key;
    uint32_t pad04;
    uint64_t Value;
    TableEntry* pNext;
};

struct HashTable {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t m_next;
    TableEntry* pTerminator;

    TableEntry* BSTScatterTableKernel_GetAt_BSAudioManager_12(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSAudioManager_12(TableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    TableEntry* presult = 0;
    if (apTable) {
        TableEntry* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry && pentry->pNext) {
            uint32_t k = aKey;
            do {
                if (pentry->Key == k) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->pNext;
            } while (pentry && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSAudioManager_13

// @f4 0x141ae3690  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSAudioManager_14 {
struct TableEntry {
    uint32_t Key;
    uint32_t pad04;
    uint64_t Value;
    TableEntry* pNext;
};

struct HashTable {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t m_next;
    TableEntry* pTerminator;

    TableEntry* BSTScatterTableKernel_GetAt_BSAudioManager_13(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSAudioManager_13(TableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    TableEntry* presult = 0;
    if (apTable) {
        TableEntry* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry && pentry->pNext) {
            uint32_t k = aKey;
            do {
                if (pentry->Key == k) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->pNext;
            } while (pentry && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSAudioManager_14

// @f4 0x141ae36f0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSAudioManager_15 {
struct TableEntry {
    uint32_t Key;
    uint32_t pad04;
    uint64_t Value;
    TableEntry* pNext;
};

struct HashTable {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t m_next;
    TableEntry* pTerminator;

    TableEntry* BSTScatterTableKernel_GetAt_BSAudioManager_14(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSAudioManager_14(TableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    TableEntry* presult = 0;
    if (apTable) {
        TableEntry* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry && pentry->pNext) {
            uint32_t k = aKey;
            do {
                if (pentry->Key == k) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->pNext;
            } while (pentry && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSAudioManager_15

// @f4 0x141ae3750  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiPointer_NiAVObject_BSAudioManager_2 {
// One entry of the hash map: key, value, chain link.
struct BSTScatterTableEntry_unsigned_int_NiPointer_NiAVObject {
    uint32_t Key;            // 00
    void* Value;             // 08
    BSTScatterTableEntry_unsigned_int_NiPointer_NiAVObject* pNext;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct BSTScatterTableKernel {
    char pad00[4];
    uint32_t uiSize;          // 04
    char pad08[8];
    BSTScatterTableEntry_unsigned_int_NiPointer_NiAVObject* pTerminator;   // 10 (end of chain)

    BSTScatterTableEntry_unsigned_int_NiPointer_NiAVObject* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiPointer_NiAVObject_BSAudioManager_2(BSTScatterTableEntry_unsigned_int_NiPointer_NiAVObject* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
BSTScatterTableEntry_unsigned_int_NiPointer_NiAVObject* BSTScatterTableKernel::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiPointer_NiAVObject_BSAudioManager_2(BSTScatterTableEntry_unsigned_int_NiPointer_NiAVObject* apTable, uint32_t aHashValue, const uint32_t& aKey)
{
    BSTScatterTableEntry_unsigned_int_NiPointer_NiAVObject* presult = NULL;
    if (apTable != NULL)
    {
        BSTScatterTableEntry_unsigned_int_NiPointer_NiAVObject* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry != NULL && pentry->pNext != NULL)
        {
            do
            {
                if (pentry->Key == aKey)
                {
                    presult = pentry;
                    break;
                }
                pentry = pentry->pNext;
            } while (pentry != NULL && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiPointer_NiAVObject_BSAudioManager_2

// @f4 0x141ae37b0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSAudioManager_16 {
struct HashTable {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t m_next;
    TableEntry* pTerminator;

    TableEntry* BSTScatterTableKernel_GetAt_BSAudioManager_15(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSAudioManager_15(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* presult = 0;
    if (apTable) {
        TableEntry* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry && pentry->next) {
            uint64_t k = aKey;
            do {
                if (pentry->key == k) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->next;
            } while (pentry && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSAudioManager_16

// @f4 0x141ae3810  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSISoundOutputModel_float {
struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t m_next;
    TableEntry* pTerminator;

    TableEntry* BSTScatterTableKernel_GetAt_BSISoundOutputModel_float(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* BSTScatterTableKernel::BSTScatterTableKernel_GetAt_BSISoundOutputModel_float(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* presult = 0;
    if (apTable) {
        TableEntry* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry && pentry->next) {
            uint64_t k = aKey;
            do {
                if (pentry->key == k) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->next;
            } while (pentry && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSISoundOutputModel_float

// @f4 0x141ae3870  bscore/BSTScatterTable.h:301
struct BSTScatterTableKernel_GetAt_BSAudioManager_16_Entry {
    uint64_t Key;
    uint64_t Value;
    BSTScatterTableKernel_GetAt_BSAudioManager_16_Entry* pNext;
};

struct BSTScatterTableKernel_GetAt_BSAudioManager_16_Table {
    uint32_t reserved;
    uint32_t uiSize;
    uint64_t pad;
    BSTScatterTableKernel_GetAt_BSAudioManager_16_Entry* pTerminator;
};

// Finds the entry holding the key in the hash chain selected by the hash, or null.
BSTScatterTableKernel_GetAt_BSAudioManager_16_Entry* BSTScatterTableKernel_GetAt_BSAudioManager_16(BSTScatterTableKernel_GetAt_BSAudioManager_16_Table* table, BSTScatterTableKernel_GetAt_BSAudioManager_16_Entry* entries, uint32_t hash, const uint64_t* key)
{
    BSTScatterTableKernel_GetAt_BSAudioManager_16_Entry* presult = 0;
    if (entries) {
        BSTScatterTableKernel_GetAt_BSAudioManager_16_Entry* pentry = &entries[(table->uiSize - 1) & hash];
        if (pentry && pentry->pNext) {
            do {
                if (pentry->Key == *key) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->pNext;
            } while (pentry && pentry != table->pTerminator);
        }
    }
    return presult;
}

// @f4 0x141ae3920  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BSAudioManager_2 {
struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t m_next;
    TableEntry* pTerminator;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BSAudioManager_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* BSTScatterTableKernel::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BSAudioManager_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* presult = 0;
    if (apTable) {
        TableEntry* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry && pentry->next) {
            uint64_t k = aKey;
            do {
                if (pentry->key == k) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->next;
            } while (pentry && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BSAudioManager_2

// @f4 0x141ae3980  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSAudioManager_18 {
struct ScatterEntry {
    uint32_t Key;
    void* Value;
    ScatterEntry* pNext;
};

struct ScatterTableBase {
    ScatterEntry* FindEntry(ScatterEntry* entries, uint32_t hash, const uint32_t& key);

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

// src: reasoned name (finds the entry for a key in a scatter table's hashed bucket chain)
ScatterEntry* ScatterTableBase::FindEntry(ScatterEntry* apTable, uint32_t aHashValue,
                                                            const uint32_t& aKey)
{
    ScatterEntry* presult = 0;
    if (apTable) {
        ScatterEntry* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry && pentry->pNext) {
            do {
                if (pentry->Key == aKey) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->pNext;
            } while (pentry && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSAudioManager_18

// @f4 0x141ae39e0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSGameSound {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

// One slot of a hash map keyed by 32-bit values; an unused slot has a null next.
struct BSTScatterTableEntry_unsigned_int_BSGameSound_ptr
{
    uint32_t Key;
    uint32_t pad04;
    void* Value;      // 0x08
    BSTScatterTableEntry_unsigned_int_BSGameSound_ptr* pNext;  // 0x10
};

struct BSTScatterTableBase
{
    uint32_t unk00;
    uint32_t uiSize;    // 0x04
    uint8_t pad08[8];
    BSTScatterTableEntry_unsigned_int_BSGameSound_ptr* pTerminator;  // 0x10 (end of chain)
    uint8_t pad18[8];
    BSTScatterTableEntry_unsigned_int_BSGameSound_ptr* pTable;   // 0x20

    bool BSTScatterTableBase_GetAtImpl_BSGameSound(const uint32_t& key, void*& value);
};

// Looks the key up; on success copies its value out.
bool BSTScatterTableBase::BSTScatterTableBase_GetAtImpl_BSGameSound(const uint32_t& aKey, void*& aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, aKey, 0);
    BSTScatterTableEntry_unsigned_int_BSGameSound_ptr* found = 0;
    if (pTable)
    {
        BSTScatterTableEntry_unsigned_int_BSGameSound_ptr* entry = &pTable[hash & (uiSize - 1)];
        if (entry && entry->pNext)
        {
            do
            {
                if (entry->Key == aKey)
                {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
                if (!entry)
                    break;
            } while (entry != pTerminator);
        }
    }
    bool result = found != 0;
    if (result)
        aValue = found->Value;
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSGameSound

// @f4 0x141ae3a70  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSMultisound {
void BSCRC32_GenerateCRC_2(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct BSTScatterTableBase
{
    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    HashMapEntry* pTerminator;
    uint64_t unk18;
    HashMapEntry* pTable;
};

bool BSTScatterTableBase_GetAtImpl_BSMultisound(const BSTScatterTableBase* a_map, const uint32_t& aKey, void*& aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, aKey, 0);

    const HashMapEntry* found = 0;
    if (a_map->pTable) {
        const HashMapEntry* entry = &a_map->pTable[hash & (a_map->uiSize - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->pTerminator);
        }
    }

    bool result = found != 0;
    if (result) {
        aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSMultisound

// @f4 0x141ae3b00  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSSoundInfo {
void BSCRC32_GenerateCRC_2(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct BSTScatterTableBase
{
    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    HashMapEntry* pTerminator;
    uint64_t unk18;
    HashMapEntry* pTable;
};

bool BSTScatterTableBase_GetAtImpl_BSSoundInfo(const BSTScatterTableBase* a_map, const uint32_t& aKey, void*& aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, aKey, 0);

    const HashMapEntry* found = 0;
    if (a_map->pTable) {
        const HashMapEntry* entry = &a_map->pTable[hash & (a_map->uiSize - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->pTerminator);
        }
    }

    bool result = found != 0;
    if (result) {
        aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSSoundInfo

// @f4 0x141ae3b90  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_SndCallbackEntry {
// Computes the hash of a 32-bit key into an out parameter.
extern void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);

// One slot of the hash table: a 4-byte key, a 16-byte value and the next
// slot in the same bucket.
struct HashEntry {
    uint32_t key;        // +0x00
    uint32_t hash;       // +0x04
    void*    first;      // +0x08
    void*    second;     // +0x10
    HashEntry* next;     // +0x18
};

struct HashTable {
    uint32_t size;       // +0x00
    uint32_t capacity;   // +0x04
    uint32_t freeCount;  // +0x08
    uint32_t unk0C;      // +0x0C
    HashEntry* end;      // +0x10
    uint32_t m_version;      // +0x18
    uint32_t m_mask;      // +0x1C
    HashEntry* entries;  // +0x20
};

struct SndCallbackEntry {
    void* pfnCallback;
    void* pContext;
};

bool BSTScatterTableBase_GetAtImpl_SndCallbackEntry(HashTable* table, const uint32_t& aKey, SndCallbackEntry* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, aKey, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->end);
        }
    }

    bool ok = found != 0;
    if (ok) {
        aValue->pfnCallback = found->first;
        aValue->pContext = found->second;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_SndCallbackEntry

// @f4 0x141ae3c30  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_CategoryChangeCrossfade {
struct HashEntry
{
    uint32_t Key;
    uintptr_t Value;
    HashEntry* pNext;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    HashEntry* pTerminator;
    uint64_t field_18;
    HashEntry* pTable;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_operator_assign_CategoryChangeCrossfade(void* destination, uintptr_t* source);

// Looks up a key in a chained scatter table and copies the value out if it is present.
bool BSTScatterTableBase_GetAtImpl_CategoryChangeCrossfade(HashTable* table, const uint32_t* aKey, void* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    HashEntry* found = 0;
    if (table->pTable) {
        HashEntry* entry = &table->pTable[size_t(hash) & (table->uiSize - 1)];
        if (entry && entry->pNext) {
            do {
                if (entry->Key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != table->pTerminator);
        }
    }
    bool present = found != 0;
    if (present) {
        BSTSmartPointer_operator_assign_CategoryChangeCrossfade(aValue, &found->Value);
    }
    return present;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_CategoryChangeCrossfade

// @f4 0x141ae3cd0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_SyncedSeekInfo {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct Table
{
    char pad00[0x20];
    void* pTable;                  // 0x20
};

bool BSTScatterTableKernel_GetAt_BSAudioManager_7(Table* table, void* entries, uint32_t hash, const uint32_t* key, void** out);

bool BSTScatterTableBase_GetAtImpl_SyncedSeekInfo(Table* table, const uint32_t* aKey, void** aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    return BSTScatterTableKernel_GetAt_BSAudioManager_7(table, table->pTable, hash, aKey, aValue);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_SyncedSeekInfo

// @f4 0x141ae3d20  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_VolumeFadeDesc {
struct HashEntry
{
    uint32_t Key;
    uintptr_t Value;
    HashEntry* pNext;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    HashEntry* pTerminator;
    uint64_t field_18;
    HashEntry* pTable;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_operator_assign_VolumeFadeDesc_BSTSmartPointerIntrusiveRefCount_BSAudioManager(void* destination, uintptr_t* source);

// Looks up a key in a chained scatter table and copies the value out if it is present.
bool BSTScatterTableBase_GetAtImpl_VolumeFadeDesc(HashTable* table, const uint32_t* aKey, void* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    HashEntry* found = 0;
    if (table->pTable) {
        HashEntry* entry = &table->pTable[size_t(hash) & (table->uiSize - 1)];
        if (entry && entry->pNext) {
            do {
                if (entry->Key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != table->pTerminator);
        }
    }
    bool present = found != 0;
    if (present) {
        BSTSmartPointer_operator_assign_VolumeFadeDesc_BSTSmartPointerIntrusiveRefCount_BSAudioManager(aValue, &found->Value);
    }
    return present;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_VolumeFadeDesc

// @f4 0x141ae3dc0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_NiPointer_NiAVObject {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct BSTScatterTableBase
{
    char pad00[0x20];
    void* pTable;                  // 0x20
};

bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiPointer_NiAVObject_BSAudioManager(BSTScatterTableBase* table, void* entries, uint32_t hash, const uint32_t* key, void** out);

bool BSTScatterTableBase_GetAtImpl_NiPointer_NiAVObject(BSTScatterTableBase* table, const uint32_t* aKey, void** aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    return BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiPointer_NiAVObject_BSAudioManager(table, table->pTable, hash, aKey, aValue);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_NiPointer_NiAVObject

// @f4 0x141ae3e10  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSISoundCategory {
struct HashTable {
    uint32_t field_00;
    uint32_t uiSize;
    uint64_t m_next;
    HashEntry* pTerminator;
    uint64_t field_18;
    HashEntry* pTable;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTSmartPointer_operator_assign_BSAudioManager(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool BSTScatterTableBase_GetAtImpl_BSISoundCategory(HashTable* table, uint64_t* aKey, void* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);

    HashEntry* found = 0;
    if (table->pTable) {
        HashEntry* entry = &table->pTable[hash & (table->uiSize - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->pTerminator);
        }
    }

    bool result = found != 0;
    if (result)
        BSTSmartPointer_operator_assign_BSAudioManager(aValue, &found->value);
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSISoundCategory

// @f4 0x141ae3eb0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSISoundOutputModel_float {

struct BSTScatterTableEntry_BSISoundOutputModel_ptr_float
{
    const BSISoundOutputModel* Key;
    float Value;
    BSTScatterTableEntry_BSISoundOutputModel_ptr_float* pNext;
};

struct BSTScatterTableBase
{
    uint32_t pad00;
    uint32_t uiSize;
    uint8_t pad08[0x8];
    BSTScatterTableEntry_BSISoundOutputModel_ptr_float* pTerminator;
    uint8_t pad18[0x8];
    BSTScatterTableEntry_BSISoundOutputModel_ptr_float* pTable;

    bool GetAtImpl(const BSISoundOutputModel* const& aKey, float& aValue) const;
};

extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const void* key, uint32_t seed);

// src: PC_PDB_2019 0x141ae3eb0
bool BSTScatterTableBase::GetAtImpl(const BSISoundOutputModel* const& aKey, float& aValue) const
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
    BSTScatterTableEntry_BSISoundOutputModel_ptr_float* found = 0;
    BSTScatterTableEntry_BSISoundOutputModel_ptr_float* entry = pTable;
    if (entry)
    {
        entry += static_cast<size_t>((uiSize - 1) & hash);
        if (entry)
        {
            if (entry->pNext)
            {
                const BSISoundOutputModel* target = aKey;
                do
                {
                    if (entry->Key == target)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
    }
    bool result = found != 0;
    if (result)
        aValue = found->Value;
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSISoundOutputModel_float

// @f4 0x141ae3f50  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_NiAVObject_BSISoundOutputModel {
void BSCRC32_GenerateCRC_uint64(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct BSTScatterTableEntry_NiAVObject_ptr_BSISoundOutputModel_ptr {
    const void *Key;    // +0x00
    uint64_t Value;     // +0x08
    BSTScatterTableEntry_NiAVObject_ptr_BSISoundOutputModel_ptr *pNext;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct BSTScatterTableBase {
    uint32_t unk000;      // +0x00
    uint32_t uiSize;        // +0x04
    uint32_t uiFree;      // +0x08
    uint32_t uiLastFree;      // +0x0c
    BSTScatterTableEntry_NiAVObject_ptr_BSISoundOutputModel_ptr *pTerminator;       // +0x10
    uint64_t unk018;      // +0x18
    BSTScatterTableEntry_NiAVObject_ptr_BSISoundOutputModel_ptr *pTable;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_NiAVObject_BSISoundOutputModel(BSTScatterTableBase *table, const void **aKey, uint64_t *aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);

    BSTScatterTableEntry_NiAVObject_ptr_BSISoundOutputModel_ptr *found = 0;
    BSTScatterTableEntry_NiAVObject_ptr_BSISoundOutputModel_ptr *buckets = table->pTable;
    if (buckets) {
        uint64_t index = (table->uiSize - 1) & (uint64_t)hash;
        BSTScatterTableEntry_NiAVObject_ptr_BSISoundOutputModel_ptr *entry = &buckets[index];
        if (entry && entry->pNext) {
            do {
                if (entry->Key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
                if (!entry)
                    break;
            } while (entry != table->pTerminator);
        }
    }

    bool result = found != 0;
    if (result)
        *aValue = found->Value;

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_NiAVObject_BSISoundOutputModel

// @f4 0x141ae3ff0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_NiAVObject_NiPoint3 {

namespace BSCRC32
{
    void GenerateCRC(unsigned int& crc, unsigned __int64 key, unsigned int seed);
}

struct BSTScatterTableEntry_NiAVObject_ptr_NiPoint3
{
    const NiAVObject* Key;      // 0x00
    NiPoint3 Value;             // 0x08
    unsigned int pad14;         // 0x14
    BSTScatterTableEntry_NiAVObject_ptr_NiPoint3* pNext;         // 0x18
};

struct BSTScatterTableBase
{
    unsigned int pad00;         // 0x00
    unsigned int uiSize;        // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiLastFree;    // 0x0c
    BSTScatterTableEntry_NiAVObject_ptr_NiPoint3* pTerminator;   // 0x10
    unsigned __int64 pad18;     // 0x18
    BSTScatterTableEntry_NiAVObject_ptr_NiPoint3* pTable;      // 0x20

    bool BSTScatterTableBase_GetAtImpl_NiAVObject_NiPoint3(const NiAVObject* const& aKey, NiPoint3& aValue) const; // src: PC_PDB_2019 0x141ae3ff0
};

bool BSTScatterTableBase::BSTScatterTableBase_GetAtImpl_NiAVObject_NiPoint3(const NiAVObject* const& aKey, NiPoint3& aValue) const // src: PC_PDB_2019 0x141ae3ff0
{
    unsigned int crc;
    BSCRC32::GenerateCRC(crc, (unsigned __int64)aKey, 0u);

    BSTScatterTableEntry_NiAVObject_ptr_NiPoint3* found = nullptr;
    BSTScatterTableEntry_NiAVObject_ptr_NiPoint3* entries = this->pTable;
    if (entries != nullptr)
    {
        BSTScatterTableEntry_NiAVObject_ptr_NiPoint3* entry = &entries[crc & (this->uiSize - 1)];
        if (entry != nullptr && entry->pNext != nullptr)
        {
            do
            {
                if (entry->Key == aKey)
                {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry != nullptr && entry != this->pTerminator);
        }
    }

    bool result = found != nullptr;
    if (result)
    {
        float* destination = &aValue.x;
        const float* source = &found->Value.x;
        destination[0] = source[0];
        destination[1] = source[1];
        destination[2] = source[2];
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_NiAVObject_NiPoint3

// @f4 0x141ae4090  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSAudio {
struct ResourceKey;
struct ResourceValue;

struct ResourceEntry
{
    ResourceKey* key;
    ResourceValue* value;
    ResourceEntry* next;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, ResourceKey* key, uint32_t seed);

struct ResourceTable
{
    uint32_t policy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    ResourceEntry* sentinel;
    ResourceEntry inlineEntries[8];
    ResourceEntry* entries;

    bool Find(const ResourceKey* const& key, uint32_t hash, ResourceValue*& value) const;
};

inline bool ResourceTable::Find(const ResourceKey* const& key, uint32_t hash, ResourceValue*& value) const
{
    ResourceEntry* found = 0;
    if (entries)
    {
        size_t index = static_cast<size_t>(capacity - 1) & static_cast<size_t>(hash);
        ResourceEntry* entry = entries + index;
        if (entry && entry->next)
        {
            const ResourceKey* expected = key;
            do
            {
                if (entry->key == expected)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    bool matched = found != 0;
    if (matched)
        value = found->value;
    return matched;
}

bool BSTScatterTableBase_GetAtImpl_BSAudio(ResourceTable* table, ResourceKey* const& aKey, ResourceValue*& aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
    return table->Find(aKey, hash, aValue);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSAudio

// @f4 0x141ae4130  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSISoundCategoryUtils {
struct HashEntry
{
    uint32_t Key;
    uintptr_t Value;
    HashEntry* pNext;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    HashEntry* pTerminator;
    uint64_t field_18;
    HashEntry* pTable;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_operator_assign_CategoryFadeDesc_BSTSmartPointerIntrusiveRefCount_BSAudioManager(void* destination, uintptr_t* source);

// Looks up a key in a chained scatter table and copies the value out if it is present.
bool BSTScatterTableBase_GetAtImpl_BSISoundCategoryUtils(HashTable* table, const uint32_t* aKey, void* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    HashEntry* found = 0;
    if (table->pTable) {
        HashEntry* entry = &table->pTable[size_t(hash) & (table->uiSize - 1)];
        if (entry && entry->pNext) {
            do {
                if (entry->Key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != table->pTerminator);
        }
    }
    bool present = found != 0;
    if (present) {
        BSTSmartPointer_operator_assign_CategoryFadeDesc_BSTSmartPointerIntrusiveRefCount_BSAudioManager(aValue, &found->Value);
    }
    return present;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSISoundCategoryUtils

// @f4 0x141ae4260  bsaudio/BSGameSound.h:306
namespace ns_BSGameSound_GetBeamEnd {
struct BSGameSound {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    unsigned char vBeamEnd[0xc];
    void* GetBeamEnd();
};

void* BSGameSound::GetBeamEnd() {
    return vBeamEnd;
}
}   // namespace ns_BSGameSound_GetBeamEnd

// @f4 0x141ae4270  bsaudio/BSAudioManager.cpp:548
struct Source {
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void v3(); virtual void v4(); virtual void v5();
    virtual uint16_t Get(uint32_t id);
};
struct Interp {
    char pad0[8];
    Source* pFromCat;
    Source* pToCat;
    float fElapsedMS;
    float fFadeEndMS;

    int64_t CategoryChangeCrossfade_GetCurrentAttenuation();
};

int64_t Interp::CategoryChangeCrossfade_GetCurrentAttenuation() {
    float b = 0.0f;
    float a = pFromCat ? (float)pFromCat->Get(6) : 0.0f;
    if (pToCat)
        b = (float)pToCat->Get(6);
    return (int64_t)(fElapsedMS / fFadeEndMS * (b - a) + a);
}

// @f4 0x141ae4310  bsaudio/BSAudioManager.cpp:226
namespace ns_AudioLoadTask_GetDescription {
struct AudioLoadTask
{
    uint64_t unk00;
    uint64_t iKey;
    uint64_t pLeft;
    uint64_t pRight;
    uint64_t ppRoot;
    uint64_t uiParentAndBlack;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t spParent;
    uint64_t pChildren;
    uint64_t unk58;
    uint64_t pSound;
    bool GetDescription(char* buffer, uint32_t size);
};

struct Object2
{
    void* pData;
};

extern Object2 BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern uint64_t atexit_BSFixedString_QEmptyString_empty;

void BSFixedString_ctor_char(void* object, const char* text);
void atexit_atonexit(void* arg);
const char* BSFixedString_QString(void* str);
int FormatTextBuffer(char* buffer, uint64_t size, const char* format, ...);

bool AudioLoadTask::GetDescription(char* apDescription, uint32_t aiSize)
{
    const char* name;
    if (pSound != 0)
    {
        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
        {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
            atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty);
        }
        name = BSFixedString_QString(&BSFixedString_QEmptyString_empty);
    }
    else
    {
        name = "UNKNOWN";
    }
    FormatTextBuffer(apDescription, aiSize, "AudioLoadTask '%s'", name);
    return false;
}
}   // namespace ns_AudioLoadTask_GetDescription

// @f4 0x141ae43c0  bssystem/bstfactory.h:124
namespace ns_BSTFactoryManager_GetFactory_BSAudio {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct BSTScatterTableEntry_BSFixedString_IBSTCreator_BSAudio__ptr { uint64_t Key; void* Value; BSTScatterTableEntry_BSFixedString_IBSTCreator_BSAudio__ptr* pNext; };

struct BSTStaticHashMapBase_ScatterTableType {
    uint8_t pad0[0x4];
    uint32_t uiSize;
    uint8_t pad8[0x8];
    BSTScatterTableEntry_BSFixedString_IBSTCreator_BSAudio__ptr* pTerminator;
    uint8_t pad18[0xc0];
    BSTScatterTableEntry_BSFixedString_IBSTCreator_BSAudio__ptr* pTable;

    __forceinline BSTScatterTableEntry_BSFixedString_IBSTCreator_BSAudio__ptr* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        BSTScatterTableEntry_BSFixedString_IBSTCreator_BSAudio__ptr* result = 0;
        if (pTable) {
            BSTScatterTableEntry_BSFixedString_IBSTCreator_BSAudio__ptr* e = &pTable[hash & (uiSize - 1)];
            if (e && e->pNext) {
                do {
                    if (e->Key == key) { result = e; break; }
                    e = e->pNext;
                } while (e && e != pTerminator);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x8];
    BSTStaticHashMapBase_ScatterTableType table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* table, const uint64_t& arName)
{
    void* value = 0;
    BSTScatterTableEntry_BSFixedString_IBSTCreator_BSAudio__ptr* e = table->table.find(arName);
    if (e)
        value = e->Value;
    return value;
}
}   // namespace ns_BSTFactoryManager_GetFactory_BSAudio

// @f4 0x141ae4510  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSGameSound {
// BSTScatterTableEntry<uint, BSGameSound*>: one slot of the hash table.
struct BSTScatterTableEntry_unsigned_int_BSGameSound_ptr {
    uint32_t Key;
    void* Value;
    BSTScatterTableEntry_unsigned_int_BSGameSound_ptr* pNext;
};

// BSTScatterTableKernel for keys uint and values BSGameSound*: the counts of a hash table.
struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry_unsigned_int_BSGameSound_ptr* GetNewEntry(BSTScatterTableEntry_unsigned_int_BSGameSound_ptr* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTScatterTableEntry_unsigned_int_BSGameSound_ptr* BSTScatterTableKernel::GetNewEntry(BSTScatterTableEntry_unsigned_int_BSGameSound_ptr* apTable)
{
    BSTScatterTableEntry_unsigned_int_BSGameSound_ptr* presult = nullptr;
    if (uiFree) {
        uint32_t mask = uiSize - 1;
        do {
            uiLastFree = (uiLastFree - 1) & mask;
            if (!apTable[uiLastFree].pNext) {
                presult = &apTable[uiLastFree];
            }
        } while (!presult);
        --uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSGameSound

// @f4 0x141ae4570  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSMultisound {


HashEntry* BSTScatterTableKernel_GetNewEntry_BSMultisound(HashTable* table, HashEntry* apTable)
{
    HashEntry* presult = nullptr;
    if (table->freeCount != 0)
    {
        const uint32_t mask = table->capacity - 1;
        size_t cursor = table->freeCursor;
        do
        {
            const uint32_t index = static_cast<uint32_t>(cursor - 1) & mask;
            cursor = index;
            table->freeCursor = static_cast<uint32_t>(cursor);
            HashEntry* pentry = &apTable[index];
            presult = pentry->next == nullptr ? pentry : presult;
        }
        while (presult == nullptr);
        --table->freeCount;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSMultisound

// @f4 0x141ae45d0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSSoundInfo {
// BSTScatterTableEntry<uint, BSSoundInfo*>: one slot of the hash table.
struct BSTScatterTableEntry_unsigned_int_BSSoundInfo_ptr {
    uint32_t Key;
    void* Value;
    BSTScatterTableEntry_unsigned_int_BSSoundInfo_ptr* pNext;
};

// BSTScatterTableKernel for keys uint and values BSSoundInfo*: the counts of a hash table.
struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry_unsigned_int_BSSoundInfo_ptr* GetNewEntry(BSTScatterTableEntry_unsigned_int_BSSoundInfo_ptr* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTScatterTableEntry_unsigned_int_BSSoundInfo_ptr* BSTScatterTableKernel::GetNewEntry(BSTScatterTableEntry_unsigned_int_BSSoundInfo_ptr* apTable)
{
    BSTScatterTableEntry_unsigned_int_BSSoundInfo_ptr* presult = nullptr;
    if (uiFree) {
        uint32_t mask = uiSize - 1;
        do {
            uiLastFree = (uiLastFree - 1) & mask;
            if (!apTable[uiLastFree].pNext) {
                presult = &apTable[uiLastFree];
            }
        } while (!presult);
        --uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSSoundInfo

// @f4 0x141ae4630  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_SndCallbackEntry {
struct HashEntry
{
    char field_0[0x18];
    HashEntry* pNext;
};


// Finds an unused entry by scanning the table backwards from its free cursor; returns it, or null when none are free.
HashEntry* BSTScatterTableKernel_GetNewEntry_SndCallbackEntry(HashTable* table, HashEntry* apTable)
{
    HashEntry* presult = 0;
    uint32_t count = table->freeCount;
    if (count != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeCursor = (table->freeCursor - 1) & mask;
            HashEntry* pentry = &apTable[table->freeCursor];
            if (!pentry->pNext)
                presult = pentry;
        } while (!presult);
        table->freeCount = count - 1;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_SndCallbackEntry

// @f4 0x141ae4680  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_CategoryChangeCrossfade {
// BSTScatterTableEntry<uint, BSTSmartPointer<`anonymous_namespace'::CategoryChangeCrossfade,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct UintBSTSmartPointerAnonymous_namespace_CategoryChangeCrossfadeBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t Key;
    void* Value;
    UintBSTSmartPointerAnonymous_namespace_CategoryChangeCrossfadeBSTSmartPointerIntrusiveRefCountEntry* pNext;
};

// BSTScatterTableKernel for keys uint and values BSTSmartPointer<`anonymous_namespace'::CategoryChangeCrossfade,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct UintBSTSmartPointerAnonymous_namespace_CategoryChangeCrossfadeBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTSmartPointerAnonymous_namespace_CategoryChangeCrossfadeBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerAnonymous_namespace_CategoryChangeCrossfadeBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTSmartPointerAnonymous_namespace_CategoryChangeCrossfadeBSTSmartPointerIntrusiveRefCountEntry* UintBSTSmartPointerAnonymous_namespace_CategoryChangeCrossfadeBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(UintBSTSmartPointerAnonymous_namespace_CategoryChangeCrossfadeBSTSmartPointerIntrusiveRefCountEntry* apTable)
{
    UintBSTSmartPointerAnonymous_namespace_CategoryChangeCrossfadeBSTSmartPointerIntrusiveRefCountEntry* presult = nullptr;
    if (uiFree) {
        uint32_t mask = uiSize - 1;
        do {
            uiLastFree = (uiLastFree - 1) & mask;
            if (!apTable[uiLastFree].pNext) {
                presult = &apTable[uiLastFree];
            }
        } while (!presult);
        --uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_CategoryChangeCrossfade

// @f4 0x141ae46e0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_SyncedSeekInfo {
// BSTScatterTableEntry<uint, BSTSmartPointer<`anonymous_namespace'::SyncedSeekInfo,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct UintBSTSmartPointerAnonymous_namespace_SyncedSeekInfoBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t Key;
    void* Value;
    UintBSTSmartPointerAnonymous_namespace_SyncedSeekInfoBSTSmartPointerIntrusiveRefCountEntry* pNext;
};

// BSTScatterTableKernel for keys uint and values BSTSmartPointer<`anonymous_namespace'::SyncedSeekInfo,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct UintBSTSmartPointerAnonymous_namespace_SyncedSeekInfoBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTSmartPointerAnonymous_namespace_SyncedSeekInfoBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerAnonymous_namespace_SyncedSeekInfoBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTSmartPointerAnonymous_namespace_SyncedSeekInfoBSTSmartPointerIntrusiveRefCountEntry* UintBSTSmartPointerAnonymous_namespace_SyncedSeekInfoBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(UintBSTSmartPointerAnonymous_namespace_SyncedSeekInfoBSTSmartPointerIntrusiveRefCountEntry* apTable)
{
    UintBSTSmartPointerAnonymous_namespace_SyncedSeekInfoBSTSmartPointerIntrusiveRefCountEntry* presult = nullptr;
    if (uiFree) {
        uint32_t mask = uiSize - 1;
        do {
            uiLastFree = (uiLastFree - 1) & mask;
            if (!apTable[uiLastFree].pNext) {
                presult = &apTable[uiLastFree];
            }
        } while (!presult);
        --uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_SyncedSeekInfo

// @f4 0x141ae4740  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_VolumeFadeDesc {
// BSTScatterTableEntry<uint, BSTSmartPointer<`anonymous_namespace'::VolumeFadeDesc,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct UintBSTSmartPointerAnonymous_namespace_VolumeFadeDescBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t Key;
    void* Value;
    UintBSTSmartPointerAnonymous_namespace_VolumeFadeDescBSTSmartPointerIntrusiveRefCountEntry* pNext;
};

// BSTScatterTableKernel for keys uint and values BSTSmartPointer<`anonymous_namespace'::VolumeFadeDesc,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct UintBSTSmartPointerAnonymous_namespace_VolumeFadeDescBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTSmartPointerAnonymous_namespace_VolumeFadeDescBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerAnonymous_namespace_VolumeFadeDescBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTSmartPointerAnonymous_namespace_VolumeFadeDescBSTSmartPointerIntrusiveRefCountEntry* UintBSTSmartPointerAnonymous_namespace_VolumeFadeDescBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(UintBSTSmartPointerAnonymous_namespace_VolumeFadeDescBSTSmartPointerIntrusiveRefCountEntry* apTable)
{
    UintBSTSmartPointerAnonymous_namespace_VolumeFadeDescBSTSmartPointerIntrusiveRefCountEntry* presult = nullptr;
    if (uiFree) {
        uint32_t mask = uiSize - 1;
        do {
            uiLastFree = (uiLastFree - 1) & mask;
            if (!apTable[uiLastFree].pNext) {
                presult = &apTable[uiLastFree];
            }
        } while (!presult);
        --uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_VolumeFadeDesc

// @f4 0x141ae47a0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_NiPointer_NiAVObject {
// BSTScatterTableEntry<uint, NiPointer<NiAVObject>>: one slot of the hash table.
struct BSTScatterTableEntry_unsigned_int_NiPointer_NiAVObject {
    uint32_t Key;
    void* Value;
    BSTScatterTableEntry_unsigned_int_NiPointer_NiAVObject* pNext;
};

// BSTScatterTableKernel for keys uint and values NiPointer<NiAVObject>: the counts of a hash table.
struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry_unsigned_int_NiPointer_NiAVObject* GetNewEntry(BSTScatterTableEntry_unsigned_int_NiPointer_NiAVObject* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTScatterTableEntry_unsigned_int_NiPointer_NiAVObject* BSTScatterTableKernel::GetNewEntry(BSTScatterTableEntry_unsigned_int_NiPointer_NiAVObject* apTable)
{
    BSTScatterTableEntry_unsigned_int_NiPointer_NiAVObject* presult = nullptr;
    if (uiFree) {
        uint32_t mask = uiSize - 1;
        do {
            uiLastFree = (uiLastFree - 1) & mask;
            if (!apTable[uiLastFree].pNext) {
                presult = &apTable[uiLastFree];
            }
        } while (!presult);
        --uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_NiPointer_NiAVObject

// @f4 0x141ae4800  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSISoundCategory {
// BSTScatterTableEntry<BSISoundCategory*, BSTSmartPointer<`anonymous_namespace'::CategoryFadeEntry,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSISoundCategoryBSTSmartPointerAnonymous_namespace_CategoryFadeEntryBSTSmartPointerIntrusiveRefCountEntry {
    void* Key;
    void* Value;
    BSISoundCategoryBSTSmartPointerAnonymous_namespace_CategoryFadeEntryBSTSmartPointerIntrusiveRefCountEntry* pNext;
};

// BSTScatterTableKernel for keys BSISoundCategory* and values BSTSmartPointer<`anonymous_namespace'::CategoryFadeEntry,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSISoundCategoryBSTSmartPointerAnonymous_namespace_CategoryFadeEntryBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSISoundCategoryBSTSmartPointerAnonymous_namespace_CategoryFadeEntryBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSISoundCategoryBSTSmartPointerAnonymous_namespace_CategoryFadeEntryBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSISoundCategoryBSTSmartPointerAnonymous_namespace_CategoryFadeEntryBSTSmartPointerIntrusiveRefCountEntry* BSISoundCategoryBSTSmartPointerAnonymous_namespace_CategoryFadeEntryBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSISoundCategoryBSTSmartPointerAnonymous_namespace_CategoryFadeEntryBSTSmartPointerIntrusiveRefCountEntry* apTable)
{
    BSISoundCategoryBSTSmartPointerAnonymous_namespace_CategoryFadeEntryBSTSmartPointerIntrusiveRefCountEntry* presult = nullptr;
    if (uiFree) {
        uint32_t mask = uiSize - 1;
        do {
            uiLastFree = (uiLastFree - 1) & mask;
            if (!apTable[uiLastFree].pNext) {
                presult = &apTable[uiLastFree];
            }
        } while (!presult);
        --uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSISoundCategory

// @f4 0x141ae4860  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSISoundOutputModel_float {
// BSTScatterTableEntry<BSISoundOutputModel*, float>: one slot of the hash table.
struct BSTScatterTableEntry_BSISoundOutputModel_ptr_float {
    void* Key;
    float Value;
    BSTScatterTableEntry_BSISoundOutputModel_ptr_float* pNext;
};

// BSTScatterTableKernel for keys BSISoundOutputModel* and values float: the counts of a hash table.
struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry_BSISoundOutputModel_ptr_float* GetNewEntry(BSTScatterTableEntry_BSISoundOutputModel_ptr_float* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTScatterTableEntry_BSISoundOutputModel_ptr_float* BSTScatterTableKernel::GetNewEntry(BSTScatterTableEntry_BSISoundOutputModel_ptr_float* apTable)
{
    BSTScatterTableEntry_BSISoundOutputModel_ptr_float* presult = nullptr;
    if (uiFree) {
        uint32_t mask = uiSize - 1;
        do {
            uiLastFree = (uiLastFree - 1) & mask;
            if (!apTable[uiLastFree].pNext) {
                presult = &apTable[uiLastFree];
            }
        } while (!presult);
        --uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSISoundOutputModel_float

// @f4 0x141ae48c0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_NiAVObject_BSISoundOutputModel {
// BSTScatterTableEntry<NiAVObject*, BSISoundOutputModel*>: one slot of the hash table.
struct BSTScatterTableEntry_NiAVObject_ptr_BSISoundOutputModel_ptr {
    void* Key;
    void* Value;
    BSTScatterTableEntry_NiAVObject_ptr_BSISoundOutputModel_ptr* pNext;
};

// BSTScatterTableKernel for keys NiAVObject* and values BSISoundOutputModel*: the counts of a hash table.
struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry_NiAVObject_ptr_BSISoundOutputModel_ptr* GetNewEntry(BSTScatterTableEntry_NiAVObject_ptr_BSISoundOutputModel_ptr* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTScatterTableEntry_NiAVObject_ptr_BSISoundOutputModel_ptr* BSTScatterTableKernel::GetNewEntry(BSTScatterTableEntry_NiAVObject_ptr_BSISoundOutputModel_ptr* apTable)
{
    BSTScatterTableEntry_NiAVObject_ptr_BSISoundOutputModel_ptr* presult = nullptr;
    if (uiFree) {
        uint32_t mask = uiSize - 1;
        do {
            uiLastFree = (uiLastFree - 1) & mask;
            if (!apTable[uiLastFree].pNext) {
                presult = &apTable[uiLastFree];
            }
        } while (!presult);
        --uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_NiAVObject_BSISoundOutputModel

// @f4 0x141ae4920  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_NiAVObject_NiPoint3 {
struct BSTScatterTableEntry_NiAVObject_ptr_NiPoint3
{
    char field_0[0x18];
    BSTScatterTableEntry_NiAVObject_ptr_NiPoint3* pNext;
};


// Finds an unused entry by scanning the table backwards from its free cursor; returns it, or null when none are free.
BSTScatterTableEntry_NiAVObject_ptr_NiPoint3* BSTScatterTableKernel_GetNewEntry_NiAVObject_NiPoint3(HashTable* table, BSTScatterTableEntry_NiAVObject_ptr_NiPoint3* apTable)
{
    BSTScatterTableEntry_NiAVObject_ptr_NiPoint3* presult = 0;
    uint32_t count = table->freeCount;
    if (count != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeCursor = (table->freeCursor - 1) & mask;
            BSTScatterTableEntry_NiAVObject_ptr_NiPoint3* pentry = &apTable[table->freeCursor];
            if (!pentry->pNext)
                presult = pentry;
        } while (!presult);
        table->freeCount = count - 1;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_NiAVObject_NiPoint3

// @f4 0x141ae4970  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSISoundCategoryUtils {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry_BSISoundCategoryUtils(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::BSTScatterTableKernel_GetNewEntry_BSISoundCategoryUtils(BSFixedStringIBSTCreatorIProcedureEntry* apTable)
{
    BSFixedStringIBSTCreatorIProcedureEntry* presult = nullptr;
    if (uiFree) {
        uint32_t mask = uiSize - 1;
        do {
            uiLastFree = (uiLastFree - 1) & mask;
            if (!apTable[uiLastFree].next) {
                presult = &apTable[uiLastFree];
            }
        } while (!presult);
        --uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSISoundCategoryUtils

// @f4 0x141ae4b10  bsaudio/BSAudio.h:120
extern void* BSAudioMonitor_Receiver_NoMonitor;

// src: reasoned; copies the global default handle into *result and returns result. Name unknown.
void** BSAudio_GetReceiver(void* unused, void** result)
{
    *result = BSAudioMonitor_Receiver_NoMonitor;
    return result;
}

// @f4 0x141ae4b20  bsaudio/BSGameSound.h:223
namespace ns_BSGameSound_GetSize {
class BSAudioDataSrcBase {
public:
    virtual void Slot00();
    virtual void* GetStorageSize();
    unsigned int uiRefCount;  // 08
    unsigned int uiFlags;  // 0c
};

struct BSGameSound {
    char unk00[0x68];
    BSAudioDataSrcBase* spSource;  // 68
    void* GetSize() const;
};

// src: reasoned; slot 1 of the voice when it has one of the 0x3000000 flags, else null. Name unknown.
void* BSGameSound::GetSize() const
{
    BSAudioDataSrcBase* voice = this->spSource;
    if (voice && (voice->uiFlags & 0x3000000)) {
        return voice->GetStorageSize();
    }
    return 0;
}
}   // namespace ns_BSGameSound_GetSize

// @f4 0x141ae4b40  bsaudio/BSAudioManager.cpp:1080
namespace ns_BSAudioManagerThread_GetSleepTime {
struct BSAudioManagerThread
{
    uint8_t unk00[0x64];
    uint32_t iSleepTime; // 0x64
    uint32_t GetSleepTime() const;
};

// Returns the 32-bit field at offset 0x64.
uint32_t BSAudioManagerThread::GetSleepTime() const
{
    return iSleepTime;
}
}   // namespace ns_BSAudioManagerThread_GetSleepTime

// @f4 0x141ae4b50  bsaudio/BSGameSound.h:422
namespace ns_BSGameSound_GetSoundHash {
// src: reasoned layout: a 64-bit id stored as two 32-bit halves
struct BSGameSound {
    char unk00[0x48];
    unsigned int File_uiFile;   // 48
    unsigned int File_uiExt; // 4c
    unsigned int File_uiDir;  // 50
    unsigned long long GetSoundHash() const;
};

// src: reasoned; the 64-bit id (high half at +0x50, low half at +0x48). Name unknown.
unsigned long long BSGameSound::GetSoundHash() const
{
    return ((unsigned long long)File_uiDir << 32) | File_uiFile;
}
}   // namespace ns_BSGameSound_GetSoundHash

// @f4 0x141ae4b60  bsaudio/BSGameSound.h:253
namespace ns_BSGameSound_GetSoundType {
struct BSGameSound {
    char m_pad[0x94];
    int uiSoundTypeFlags;
    int GetSoundType();
};

int BSGameSound::GetSoundType() { return uiSoundTypeFlags; }
}   // namespace ns_BSGameSound_GetSoundType

// @f4 0x141ae4b70  bsaudio/BSGameSound.h:277
namespace ns_BSGameSound_GetStaticAttenuation {
// BSGameSound_GetStaticAttenuation: returns the 16-bit value at +0xB4.
// src: reasoned (name unknown)
struct BSGameSound {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint32_t unkB0;  // B0
    uint16_t usSystemAttenuation;  // B4

    uint16_t BSGameSound_GetStaticAttenuation();
};

uint16_t BSGameSound::BSGameSound_GetStaticAttenuation()
{
    return usSystemAttenuation;
}
}   // namespace ns_BSGameSound_GetStaticAttenuation

// @f4 0x141ae4b80  bsaudio/BSGameSound.h:287
namespace ns_BSGameSound_GetSystemAttenuation {
struct BSGameSound
{
    uint16_t BSGameSound_GetSystemAttenuation() const;

    uint8_t unk00[0xB6];
    uint16_t usSystemAttenuation; // 0xB6
};

// Returns the field at 0xB6.
uint16_t BSGameSound::BSGameSound_GetSystemAttenuation() const
{
    return usSystemAttenuation;
}
}   // namespace ns_BSGameSound_GetSystemAttenuation

// @f4 0x141ae4b90  bsaudio/BSAudioListener.h:60
struct BSAudioListener {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    unsigned char TopOrientation[0xc];
    void* GetTopOrientation();
};

void* BSAudioListener::GetTopOrientation() {
    return TopOrientation;
}

// @f4 0x141ae4ba0  bsaudio/BSSoundInfo.h:40
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    float fFrequency;
    float fVolume;
    int iID;
    int uiSoundType;
};
int BSSoundInfo_GetType(const UnknownRecord* record)
{
    return record->uiSoundType;
}

// @f4 0x141ae4bb0  bsaudio/BSISoundOutputModel.h:65
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual bool DoGetUseSoSDelay();
};


void BSISoundOutputModel_GetUseSoSDelay(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((vc0*)((__int64)(self)))->DoGetUseSoSDelay();
    return;
}

// @f4 0x141ae4bc0  bsaudio/BSSoundMessage.h:73
// src: PDB 1.10.155 name BSSoundMessage::GetVector3; description (ours): copies the observed fields in order.
uint32_t* BSSoundMessage_GetVector3(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[0];
    dest[1] = src[1];
    dest[2] = src[2];
    return dest;
}

// @f4 0x141ae4be0  bsaudio/BSGameSound.h:190
float BSGameSound_GetVolume(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0xa4);
}

// @f4 0x141ae4bf0  bsaudio/BSSoundInfo.h:39
// Stand-in for the object whose float field at 0x14 this getter returns.
struct FloatAt14 {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    float fFrequency;
    float fVolume;
};

float BSSoundInfo_GetVolume(FloatAt14* self)
{
    return self->fVolume;
}

// @f4 0x141ae4c00  bsaudio/BSGameSound.h:153
namespace ns_BSGameSound_HasBeenOpened {
// An object with packed flags at +0x98.  src: reasoned name
struct BSGameSound {
    char unknown000[0x98];
    uint32_t uiStateFlags;

    uint32_t BSGameSound_HasBeenOpened() const;
};

// The 1-bit field at bit 2.
uint32_t BSGameSound::BSGameSound_HasBeenOpened() const
{
    return (uiStateFlags >> 2) & 1;
}
}   // namespace ns_BSGameSound_HasBeenOpened

// @f4 0x141ae4c10  bsaudio/BSGameSound.h:209
namespace ns_BSGameSound_HasPlayed {
// An object with packed flags at +0x98.  src: reasoned name
struct BSGameSound {
    char unknown000[0x98];
    uint32_t uiStateFlags;

    uint32_t BSGameSound_HasPlayed() const;
};

// The 1-bit field at bit 8.
uint32_t BSGameSound::BSGameSound_HasPlayed() const
{
    return (uiStateFlags >> 8) & 1;
}
}   // namespace ns_BSGameSound_HasPlayed

// @f4 0x141ae4c20  bsaudio/BSGameSound.h:136
namespace BSResource
{
    struct ID
    {
        uint32_t uiFile;
        uint32_t uiExt;
        uint32_t uiDir;
    };
}

struct MonitorRequestArray
{
    uint32_t capacity;
    void* local[3];
    uint32_t size;
};

class SoundMessage;

class SoundMessageList : public BSSimpleList<SoundMessage*>
{
public:
    bool IsEmpty() const { return m_item == 0 && m_pkNext == 0; }
};

class BSGameSound
{
public:
    virtual ~BSGameSound();

    bool HasQueuedMessages() const;

    MonitorRequestArray MonitorsA;
    NiPoint3 vBeamEnd;
    NiPoint3 BackupPosition;
    BSResource::ID File;
    SoundMessageList QueuedMessages;
};

// src: PC_PDB_2019 0x141ae4c20
bool BSGameSound::HasQueuedMessages() const
{
    return !QueuedMessages.IsEmpty();
}

// @f4 0x141ae4c40  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_BSISoundCategory_Hash {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_BSISoundCategory_Hash(Context* context, Key** aKey)
{
    Handle handle;
    BSCRC32_GenerateCRC_uint64(&handle, *aKey, 0);
    return handle.value;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_BSISoundCategory_Hash

// @f4 0x141ae4c60  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_BSISoundOutputModel_Hash {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_BSISoundOutputModel_Hash(Context* context, Key** aKey)
{
    Handle handle;
    BSCRC32_GenerateCRC_uint64(&handle, *aKey, 0);
    return handle.value;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_BSISoundOutputModel_Hash

// @f4 0x141ae4c80  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_NiAVObject_Hash_BSAudioManager {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_NiAVObject_Hash_BSAudioManager(Context* context, Key** aKey)
{
    Handle handle;
    BSCRC32_GenerateCRC_uint64(&handle, *aKey, 0);
    return handle.value;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_NiAVObject_Hash_BSAudioManager

// @f4 0x141ae4ca0  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_BSISoundCategoryUtils_FadeType_Hash {
void BSCRC32_GenerateCRC_2(int* apOut, int aiA, int aiB);

int BSTScatterTableDefaultHashPolicy_BSISoundCategoryUtils_FadeType_Hash(void* apThis, int* aKey)
{
	int iResult;
	BSCRC32_GenerateCRC_2(&iResult, *aKey, 0);
	return iResult;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_BSISoundCategoryUtils_FadeType_Hash

// @f4 0x141ae5100  bscore/BSTArray.inl:1486
namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_8_InitialReserve {
extern const void* const BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED reserves the requested capacity using the allocator identified by RTTI.
bool ReserveInlineArrayFor4ByteEntries(uint8_t* fields, uint32_t aiReserveSize) {
    const void* callback[] = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable, fields};
    return BSTArrayBase_InitialReserve(reinterpret_cast<BSTArrayBase*>(fields + 0x10), callback, aiReserveSize, 0x4);
}
}   // namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_8_InitialReserve

// @f4 0x141ae5140  bscore/BSTArray.inl:1486
namespace ns_BSTArray_BSGameSound_BSTSmallArrayHeapAllocator_32_InitialReserve {
extern const void* const BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED reserves the requested capacity using the allocator identified by RTTI.
bool ReserveInlineArrayFor8ByteEntries(uint8_t* fields, uint32_t aiReserveSize) {
    const void* callback[] = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable, fields};
    return BSTArrayBase_InitialReserve(reinterpret_cast<BSTArrayBase*>(fields + 0x28), callback, aiReserveSize, 0x8);
}
}   // namespace ns_BSTArray_BSGameSound_BSTSmallArrayHeapAllocator_32_InitialReserve

// @f4 0x141ae5180  bscore/BSTArray.inl:1486
namespace ns_BSTArray_BSGameSound_BSScrapArrayAllocator_InitialReserve {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_BSGameSound_BSScrapArrayAllocator_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_BSGameSound_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, sizeof(void*));
}
}   // namespace ns_BSTArray_BSGameSound_BSScrapArrayAllocator_InitialReserve

// @f4 0x141ae51c0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_PendingAudioIO_BSTArrayHeapAllocator_InitialReserve {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_PendingAudioIO_BSTArrayHeapAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_PendingAudioIO_BSTArrayHeapAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 64);
}
}   // namespace ns_BSTArray_PendingAudioIO_BSTArrayHeapAllocator_InitialReserve

// @f4 0x141ae5400  bscore/BSTArray.inl:763
namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_Insert_BSAudioManager {

// BSTArrayBase with the insert entry point (not in the shared header yet).
struct BSTArrayBaseInsert : BSTArrayBase {
    // Opens a gap of one item at index, growing the block through the functor when needed.  src: modding community
    bool BSTArrayBase_InsertUninitialized(const IAllocatorFunctor& allocator, void* items, uint32_t capacity, uint32_t index, uint32_t itemSize);
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBaseInsert {
public:
    bool Insert(uint32_t aiIndex, T&& amValue);
};

// Inserts amValue at aiIndex.  src: PC_PDB_2019 0x141ae5400
template <class T, class Allocator>
bool BSTArray<T, Allocator>::Insert(uint32_t aiIndex, T&& amValue)
{
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    bool bres = this->BSTArrayBase_InsertUninitialized(functor, this->data, this->capacity, aiIndex, sizeof(T));
    if (bres)
        new (static_cast<T*>(this->data) + aiIndex) T(static_cast<T&&>(amValue));
    return bres;
}

template bool BSTArray<uint32_t, BSScrapArrayAllocator>::Insert(uint32_t aiIndex, uint32_t&& amValue);
}   // namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_Insert_BSAudioManager

// @f4 0x141ae5480  bsaudio/BSSoundMessageContainers.h:55
namespace ns_SoundMessageList_IsEmpty {
// src: reasoned; two pointers
class BSSoundMessage;
struct SoundMessageList {
    BSSoundMessage* pHead;   // 00
    BSSoundMessage* pTail;  // 08
    bool IsEmpty() const;
};

// src: reasoned; true when both pointers are null. Name unknown.
bool SoundMessageList::IsEmpty() const
{
    return pHead == 0 && pTail == 0;
}
}   // namespace ns_SoundMessageList_IsEmpty

// @f4 0x141ae54a0  bsaudio/BSGameSound.h:319
namespace ns_BSGameSound_IsFinishedOneShot {
struct BSGameSound;

struct BSGameSound
{
	char pad00[0x94];
	unsigned int uiSoundTypeFlags;
	unsigned int uiStateFlags;
    unsigned char IsFinishedOneShot();
};

unsigned char BSGameSound::IsFinishedOneShot()
{
	if (((unsigned char)(uiSoundTypeFlags >> 4) & 1))
	{
	unsigned int u982 = uiStateFlags;
	if (((unsigned char)(u982 >> 8) & 1))
	{
	if (!((unsigned char)(u982 >> 7) & 1))
	{
	if (!((unsigned char)(u982 >> 9) & 1))
	{
	if (!((unsigned char)(u982 >> 0xd) & 1))
	{
	return 1;
	}
	}
	}
	}
	}
	return 0;
}
}   // namespace ns_BSGameSound_IsFinishedOneShot

// @f4 0x141ae54e0  bsaudio/BSGameSound.h:192
namespace ns_BSGameSound_IsInaudible {
struct BSGameSound {
    char m_pad_0x0[0x98];
    unsigned uiStateFlags;
    unsigned IsInaudible();
};

unsigned BSGameSound::IsInaudible() { return (uiStateFlags >> 13) & 1; }
}   // namespace ns_BSGameSound_IsInaudible

// @f4 0x141ae54f0  bsaudio/BSAudioManager.h:375
// src: PDB 1.10.155 name BSAudioManager::IsInitializationMessage; description (ours): checks whether the unsigned value is one or two.
bool BSAudioManager_IsInitializationMessage(const void*, unsigned int aMsg)
{
    return aMsg - 1u <= 1u;
}

// @f4 0x141ae5500  bsaudio/BSGameSound.h:234
namespace ns_BSGameSound_IsOneShot {
// An object with packed flags at +0x94.  src: reasoned name
struct BSGameSound {
    char unknown000[0x94];
    uint32_t uiSoundTypeFlags;

    uint32_t BSGameSound_IsOneShot() const;
};

// The 1-bit field at bit 4.
uint32_t BSGameSound::BSGameSound_IsOneShot() const
{
    return (uiSoundTypeFlags >> 4) & 1;
}
}   // namespace ns_BSGameSound_IsOneShot

// @f4 0x141ae5510  bsaudio/BSGameSound.h:156
// src: PDB 1.10.155 name BSGameSound::IsOpening; description (ours): returns the field with the observed unsigned shift or mask applied.
uint32_t BSGameSound_IsOpening(const uint32_t* fields) {
    return static_cast<uint32_t>(fields[38]) & 0x1;
}

// @f4 0x141ae5520  bsaudio/BSGameSound.h:186
namespace ns_BSGameSound_IsPaused {
// An object with packed flags at +0x98.  src: reasoned name
struct BSGameSound {
    char unknown000[0x98];
    uint32_t uiStateFlags;

    uint32_t BSGameSound_IsPaused() const;
};

// The 1-bit field at bit 9.
uint32_t BSGameSound::BSGameSound_IsPaused() const
{
    return (uiStateFlags >> 9) & 1;
}
}   // namespace ns_BSGameSound_IsPaused

// @f4 0x141ae5530  bsaudio/BSSoundInfo.h:43
namespace ns_BSSoundInfo_IsPaused {
struct BSSoundInfo {
    uint64_t pNext;
    uint64_t uiDuration;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t uiPlaybackPositionMS;
    uint8_t bIsPlaying;
    uint8_t bIsPaused;
    unsigned int IsPaused();
};

unsigned int BSSoundInfo::IsPaused() {
    return bIsPaused;
}
}   // namespace ns_BSSoundInfo_IsPaused

// @f4 0x141ae5540  bsaudio/BSGameSound.h:164
namespace ns_BSGameSound_IsPlayable {
// An object with packed flags at +0x98.  src: reasoned name
struct BSGameSound {
    char unknown000[0x98];
    uint32_t uiStateFlags;

    uint32_t BSGameSound_IsPlayable() const;
};

// The 1-bit field at bit 4.
uint32_t BSGameSound::BSGameSound_IsPlayable() const
{
    return (uiStateFlags >> 4) & 1;
}
}   // namespace ns_BSGameSound_IsPlayable

// @f4 0x141ae5550  bsaudio/BSGameSound.h:172
namespace ns_BSGameSound_IsPlaying {
// An object with packed flags at +0x98.  src: reasoned name
struct BSGameSound {
    char unknown000[0x98];
    uint32_t uiStateFlags;

    uint32_t BSGameSound_IsPlaying() const;
};

// The 1-bit field at bit 7.
uint32_t BSGameSound::BSGameSound_IsPlaying() const
{
    return (uiStateFlags >> 7) & 1;
}
}   // namespace ns_BSGameSound_IsPlaying

// @f4 0x141ae5560  bsaudio/BSSoundInfo.h:42
namespace ns_BSSoundInfo_IsPlaying {
struct BSSoundInfo {
    uint64_t pNext;
    uint64_t uiDuration;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t uiPlaybackPositionMS;
    uint8_t bIsPlaying;
    unsigned int IsPlaying();
};

unsigned int BSSoundInfo::IsPlaying() {
    return bIsPlaying;
}
}   // namespace ns_BSSoundInfo_IsPlaying

// @f4 0x141ae5570  bsaudio/BSGameSound.h:205
namespace ns_BSGameSound_IsSoundFinished {
struct BSGameSound {
    char m_pad_0x0[0x98];
    unsigned uiStateFlags;
    unsigned IsSoundFinished();
};

unsigned BSGameSound::IsSoundFinished() { return (uiStateFlags >> 10) & 1; }
}   // namespace ns_BSGameSound_IsSoundFinished

// @f4 0x141ae5580  bsaudio/BSAudioManager.cpp:1060
namespace ns_BSAudioManagerThread_IsSuspended {
struct BSAudioManagerThread {
    uint64_t unk00;
    uint64_t CriticalSection_CriticalSection_DebugInfo;
    uint64_t unk10;
    uint64_t CriticalSection_CriticalSection_OwningThread;
    uint64_t CriticalSection_CriticalSection_LockSemaphore;
    uint64_t CriticalSection_CriticalSection_SpinCount;
    uint64_t m_ThreadHandle;
    uint64_t m_ParentHandle;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t SuspendSema;
    uint64_t SuspendedSema;
    uint8_t bExit;
    uint8_t bSuspended;
    unsigned int IsSuspended();
};

unsigned int BSAudioManagerThread::IsSuspended() {
    return bSuspended;
}
}   // namespace ns_BSAudioManagerThread_IsSuspended

// @f4 0x141ae5590  bsaudio/BSGameSound.h:168
namespace ns_BSGameSound_IsValid {
// An object with packed flags at +0x98.  src: reasoned name
struct BSGameSound {
    char unknown000[0x98];
    uint32_t uiStateFlags;

    uint32_t BSGameSound_IsValid() const;
};

// The 1-bit field at bit 3.
uint32_t BSGameSound::BSGameSound_IsValid() const
{
    return (uiStateFlags >> 3) & 1;
}
}   // namespace ns_BSGameSound_IsValid

// @f4 0x141ae55a0  bsaudio/BSGameSound.h:309
namespace ns_BSGameSound_IsValidBeam {
// An object with packed flags at +0x98.  src: reasoned name
struct BSGameSound {
    char unknown000[0x98];
    uint32_t uiStateFlags;

    uint32_t BSGameSound_IsValidBeam() const;
};

// The 1-bit field at bit 6.
uint32_t BSGameSound::BSGameSound_IsValidBeam() const
{
    return (uiStateFlags >> 6) & 1;
}
}   // namespace ns_BSGameSound_IsValidBeam

// @f4 0x141ae55b0  bsaudio/BSGameSound.h:235
void BSGameSound_MakeOneShot(void *object) {
  char *bytes = static_cast<char *>(object);
  *reinterpret_cast<uint32_t *>(bytes + 0x94) |= 0x10;
}

// @f4 0x141ae55c0  bsaudio/BSGameSound.h:421
namespace ns_BSGameSound_MatchesSoundHash {
// src: reasoned
struct BSGameSound
{
    bool BSGameSound_MatchesSoundHash(uint64_t id) const;

    uint8_t  unk00[0x48];
    uint32_t File_uiFile;  // 0x48
    uint32_t File_uiExt;
    uint32_t File_uiDir; // 0x50
};

// Whether the 64-bit id (high word at 0x50, low word at 0x48) equals the given id.
bool BSGameSound::BSGameSound_MatchesSoundHash(uint64_t auiSoundHash) const
{
    return auiSoundHash == (((uint64_t)File_uiDir << 32) | File_uiFile);
}
}   // namespace ns_BSGameSound_MatchesSoundHash

// @f4 0x141ae55e0  bscore/BSTArray.inl:1478
struct SmallArray
{
    uint32_t flags;             // 0x00
    uint32_t pad04;
    union
    {
        void* heapData;         // 0x08
        char inlineData[8];
    };
    BSTArrayBase base;          // 0x10

    void BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_8_MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount);
};

void SmallArray::BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_8_MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    void* data = (flags & 0x80000000) ? (void*)inlineData : heapData;
    base.MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 4);
}

// @f4 0x141ae5620  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSAudioUtil {
struct BSTEventSinkBSAudioUtil_MasterVolumeChangedEvent;  // BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>

// BSTArray<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAudioUtil_MasterVolumeChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSAudioUtil_MasterVolumeChangedEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBSAudioUtil_MasterVolumeChangedEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSAudioUtil

// @f4 0x141ae5650  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSTSmallArray_unsigned_int_2_BSTArrayHeapAllocator_MoveItems {
struct BSTSmallArrayUint2;  // BSTSmallArray<uint,2>

// BSTArray<BSTSmallArray<uint,2>*, BSTArrayHeapAllocator>
struct BSTSmallArrayUint2PtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTSmallArrayUint2PtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTSmallArrayUint2*));
}
}   // namespace ns_BSTArray_BSTSmallArray_unsigned_int_2_BSTArrayHeapAllocator_MoveItems

// @f4 0x141ae5680  bscore/BSTArray.inl:1478
namespace ns_BSTArray_PendingAudioIO_BSTArrayHeapAllocator_MoveItems {
struct Anonymous_namespace_PendingAudioIO;  // `anonymous_namespace'::PendingAudioIO

// BSTArray<`anonymous_namespace'::PendingAudioIO, BSTArrayHeapAllocator>
struct Anonymous_namespace_PendingAudioIOArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void Anonymous_namespace_PendingAudioIOArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 64  /* sizeof(`anonymous_namespace'::PendingAudioIO) */);
}
}   // namespace ns_BSTArray_PendingAudioIO_BSTArrayHeapAllocator_MoveItems

// @f4 0x141ae56b0  bscore/bstbtree.h:952
// Copies a run of elements to the destination, then the matching run seven elements further on.
void BSTBTreePolicy_MoveToNode_BSGameSound(uint64_t* destination, uint32_t destinationIndex, const uint64_t* source, uint32_t sourceIndex, uint32_t count)
{
    if (count != 0) {
        size_t bytes = count * sizeof(uint64_t);
        size_t to = destinationIndex;
        size_t from = sourceIndex;
        memcpy_s(&destination[to], bytes, &source[from], bytes);
        memcpy_s(&destination[to + 7], bytes, &source[from + 7], bytes);
    }
}

// @f4 0x141ae5730  bscore/bstbtree.h:1100
namespace ns_BSTBTreePolicy_NewNode_BSGameSound {
struct Node;

extern void* BSTObjectArenaScrapAlloc_Allocate(void* pool, uint32_t size);

void* BSTBTreePolicy_NewNode_BSGameSound(layout::BSTBTreePolicy_BSGameSound* pool)
{
    uint8_t* presult = reinterpret_cast<uint8_t*>(pool->pAvailNodes);
    if (presult != nullptr) {
        pool->pAvailNodes = reinterpret_cast<Node*>(*reinterpret_cast<void**>(presult + 0x30));
    } else {
        presult = static_cast<uint8_t*>(BSTObjectArenaScrapAlloc_Allocate(pool, 0x80));
        pool->uiAllocatedSize += 6;
    }
    *reinterpret_cast<void**>(presult + 0x30) = nullptr;
    *reinterpret_cast<uint32_t*>(presult + 0x68) = 0;
    return presult;
}
}   // namespace ns_BSTBTreePolicy_NewNode_BSGameSound

// @f4 0x141ae5780  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSGameSound()
{
}

// @f4 0x141ae5790  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSMultisound()
{
}

// @f4 0x141ae57a0  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSSoundInfo()
{
}

// @f4 0x141ae57b0  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_SndCallbackEntry()
{
}

// @f4 0x141ae57c0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_CategoryChangeCrossfade {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_CategoryChangeCrossfade()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_CategoryChangeCrossfade

// @f4 0x141ae57d0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_SyncedSeekInfo {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_SyncedSeekInfo()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_SyncedSeekInfo

// @f4 0x141ae57e0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_VolumeFadeDesc {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_VolumeFadeDesc()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_VolumeFadeDesc

// @f4 0x141ae57f0  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_NiPointer_NiAVObject()
{
}

// @f4 0x141ae5800  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSISoundCategory {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSISoundCategory()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSISoundCategory

// @f4 0x141ae5810  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSISoundOutputModel_float()
{
}

// @f4 0x141ae5820  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_NiAVObject_BSISoundOutputModel()
{
}

// @f4 0x141ae5830  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_NiAVObject_NiPoint3()
{
}

// @f4 0x141ae5840  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSAudio()
{
}

// @f4 0x141ae5850  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSISoundCategoryUtils {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSISoundCategoryUtils()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSISoundCategoryUtils

// @f4 0x141ae5860  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSAudioUtil_MasterVolumeChangedEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class BSTEventSource_BSAudioUtil_MasterVolumeChangedEvent;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, BSTEventSource_BSAudioUtil_MasterVolumeChangedEvent* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_BSAudioUtil_MasterVolumeChangedEvent {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_BSAudioUtil_MasterVolumeChangedEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_BSAudioUtil_MasterVolumeChangedEvent::BSTEventSource_BSAudioUtil_MasterVolumeChangedEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_BSAudioUtil_MasterVolumeChangedEvent_Notify

// @f4 0x141ae5c60  bsaudio/BSGameSound.h:144
namespace ns_BSGameSound_QDebugIdentifier {
extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char BSFixedString_QEmptyString_empty[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

void* BSGameSound_QDebugIdentifier()
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
        BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}
}   // namespace ns_BSGameSound_QDebugIdentifier

// @f4 0x141ae5e10  bscore/bstsingleton.h:412
namespace ns_BSTSingletonImplicit_QInstance_BSAudio {
// src: PC_PDB_2019 0x141ae5e10
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<BSAudio>,64,BSTSingletonImplicit> >::QInstance

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);


// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char BSTScatterTableKernel_deadbeef_BSAudio;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&BSTScatterTableKernel_deadbeef_BSAudio), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[(N<=8?8:N<=16?16:N<=32?32:N<=64?64:N<=128?128:N<=256?256:N<=512?512:1024)];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<BSAudio>, 4, BSTSingletonImplicit> FactoryInstance;

extern unsigned int BSTSingletonImplicit_initBarrier_BSAudio;
extern uint32_t BSTSingletonImplicit_local_static_guard_BSAudio;
extern FactoryInstance BSTSingletonImplicit_instance_BSAudio;
void atexit_BSTSingletonImplicit_instance_BSAudio();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int witness = BSTSingletonImplicit_initBarrier_BSAudio;
    if (witness != 2)
    {
        witness = (unsigned int)_InterlockedCompareExchange((long*)&BSTSingletonImplicit_initBarrier_BSAudio, 1, 0);
        if (witness == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                witness = BSTSingletonImplicit_initBarrier_BSAudio;
            } while (witness == 1);
        }
    }

    if (!(BSTSingletonImplicit_local_static_guard_BSAudio & 1))
    {
        BSTSingletonImplicit_local_static_guard_BSAudio |= 1;
        new (&BSTSingletonImplicit_instance_BSAudio) FactoryInstance;
        atexit(atexit_BSTSingletonImplicit_instance_BSAudio);
    }

    if (witness == 0)
    {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_BSAudio = 2;
    }
    return BSTSingletonImplicit_instance_BSAudio;
}
}   // namespace ns_BSTSingletonImplicit_QInstance_BSAudio

// @f4 0x141ae65b0  bscore/bstevent.h:131
namespace ns_BSTEventSource_BSAudioUtil_MasterVolumeChangedEvent_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct BSTEventSource_BSAudioUtil_MasterVolumeChangedEvent
{
	BSSpinLock mLock;
	PointerArray pSinksA;
	PointerArray pPendingRegistersA;
	PointerArray pPendingUnregistersA;
	uint8_t cNotifying;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_BSAudioUtil_MasterVolumeChangedEvent_RegisterSink(BSTEventSource_BSAudioUtil_MasterVolumeChangedEvent* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->mLock, 0);
	if (lists->cNotifying > 0)
		lists->pPendingRegistersA.AddUnique(pSink);
	else
		lists->pSinksA.AddUnique(pSink);
	uint32_t index = lists->pPendingUnregistersA.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pPendingUnregistersA.RemoveAt(index);
	lists->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_BSAudioUtil_MasterVolumeChangedEvent_RegisterSink

// @f4 0x141ae6760  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSGameSound {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct BSTScatterTableEntry_unsigned_int_BSGameSound_ptr
{
    unsigned int Key;
    unsigned int pad04;
    void* Value;
    BSTScatterTableEntry_unsigned_int_BSGameSound_ptr* pNext;
};

struct Table_BSTScatterTableBase_Rehash_BSGameSound
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    BSTScatterTableEntry_unsigned_int_BSGameSound_ptr* entries;
};

void BSTScatterTableKernel_SetAt_BSGameSound_BSTScatterTableHeapAllocator(Table_BSTScatterTableBase_Rehash_BSGameSound* table, BSTScatterTableEntry_unsigned_int_BSGameSound_ptr* entries, unsigned int hash, BSTScatterTableEntry_unsigned_int_BSGameSound_ptr* source);

void BSTScatterTableBase_Rehash_BSGameSound(Table_BSTScatterTableBase_Rehash_BSGameSound* table)
{
    unsigned int uioldsize = table->capacity;
    BSTScatterTableEntry_unsigned_int_BSGameSound_ptr* poldTable = table->entries;
    unsigned int uinewsize = uioldsize ? uioldsize * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    BSTScatterTableEntry_unsigned_int_BSGameSound_ptr* entries = (BSTScatterTableEntry_unsigned_int_BSGameSound_ptr*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)uinewsize * sizeof(BSTScatterTableEntry_unsigned_int_BSGameSound_ptr), 0, false);
    table->capacity = uinewsize;
    table->freeCount = uinewsize;
    table->entries = entries;
    table->freeIndex = uinewsize;

    if (entries)
    {
        for (unsigned int n = uinewsize; n; --n)
        {
            entries->pNext = 0;
            ++entries;
        }
    }

    if (poldTable)
    {
        BSTScatterTableEntry_unsigned_int_BSGameSound_ptr* pentry = poldTable;
        while (uioldsize)
        {
            --uioldsize;
            if (pentry->pNext)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, pentry->Key, 0);
                BSTScatterTableKernel_SetAt_BSGameSound_BSTScatterTableHeapAllocator(table, table->entries, hash, pentry);
            }
            ++pentry;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSGameSound

// @f4 0x141ae6870  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSMultisound {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct BSTScatterTableEntry_unsigned_int_BSMultisound_ptr
{
    unsigned int Key;
    unsigned int pad04;
    void* Value;
    BSTScatterTableEntry_unsigned_int_BSMultisound_ptr* pNext;
};

struct Table_BSTScatterTableBase_Rehash_BSMultisound
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    BSTScatterTableEntry_unsigned_int_BSMultisound_ptr* entries;
};

void BSTScatterTableKernel_SetAt_BSMultisound_BSTScatterTableHeapAllocator(Table_BSTScatterTableBase_Rehash_BSMultisound* table, BSTScatterTableEntry_unsigned_int_BSMultisound_ptr* entries, unsigned int hash, BSTScatterTableEntry_unsigned_int_BSMultisound_ptr* source);

void BSTScatterTableBase_Rehash_BSMultisound(Table_BSTScatterTableBase_Rehash_BSMultisound* table)
{
    unsigned int uioldsize = table->capacity;
    BSTScatterTableEntry_unsigned_int_BSMultisound_ptr* poldTable = table->entries;
    unsigned int uinewsize = uioldsize ? uioldsize * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    BSTScatterTableEntry_unsigned_int_BSMultisound_ptr* entries = (BSTScatterTableEntry_unsigned_int_BSMultisound_ptr*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)uinewsize * sizeof(BSTScatterTableEntry_unsigned_int_BSMultisound_ptr), 0, false);
    table->capacity = uinewsize;
    table->freeCount = uinewsize;
    table->entries = entries;
    table->freeIndex = uinewsize;

    if (entries)
    {
        for (unsigned int n = uinewsize; n; --n)
        {
            entries->pNext = 0;
            ++entries;
        }
    }

    if (poldTable)
    {
        BSTScatterTableEntry_unsigned_int_BSMultisound_ptr* pentry = poldTable;
        while (uioldsize)
        {
            --uioldsize;
            if (pentry->pNext)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, pentry->Key, 0);
                BSTScatterTableKernel_SetAt_BSMultisound_BSTScatterTableHeapAllocator(table, table->entries, hash, pentry);
            }
            ++pentry;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSMultisound

// @f4 0x141ae6980  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSSoundInfo {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct BSTScatterTableEntry_unsigned_int_BSSoundInfo_ptr
{
    unsigned int Key;
    unsigned int pad04;
    void* Value;
    BSTScatterTableEntry_unsigned_int_BSSoundInfo_ptr* pNext;
};

struct Table_BSTScatterTableBase_Rehash_BSSoundInfo
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    BSTScatterTableEntry_unsigned_int_BSSoundInfo_ptr* entries;
};

void BSTScatterTableKernel_SetAt_BSSoundInfo_BSTScatterTableHeapAllocator(Table_BSTScatterTableBase_Rehash_BSSoundInfo* table, BSTScatterTableEntry_unsigned_int_BSSoundInfo_ptr* entries, unsigned int hash, BSTScatterTableEntry_unsigned_int_BSSoundInfo_ptr* source);

void BSTScatterTableBase_Rehash_BSSoundInfo(Table_BSTScatterTableBase_Rehash_BSSoundInfo* table)
{
    unsigned int uioldsize = table->capacity;
    BSTScatterTableEntry_unsigned_int_BSSoundInfo_ptr* poldTable = table->entries;
    unsigned int uinewsize = uioldsize ? uioldsize * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    BSTScatterTableEntry_unsigned_int_BSSoundInfo_ptr* entries = (BSTScatterTableEntry_unsigned_int_BSSoundInfo_ptr*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)uinewsize * sizeof(BSTScatterTableEntry_unsigned_int_BSSoundInfo_ptr), 0, false);
    table->capacity = uinewsize;
    table->freeCount = uinewsize;
    table->entries = entries;
    table->freeIndex = uinewsize;

    if (entries)
    {
        for (unsigned int n = uinewsize; n; --n)
        {
            entries->pNext = 0;
            ++entries;
        }
    }

    if (poldTable)
    {
        BSTScatterTableEntry_unsigned_int_BSSoundInfo_ptr* pentry = poldTable;
        while (uioldsize)
        {
            --uioldsize;
            if (pentry->pNext)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, pentry->Key, 0);
                BSTScatterTableKernel_SetAt_BSSoundInfo_BSTScatterTableHeapAllocator(table, table->entries, hash, pentry);
            }
            ++pentry;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSSoundInfo

// @f4 0x141ae6a90  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_SndCallbackEntry {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_SndCallbackEntry
{
    unsigned int Key;
    unsigned int pad04;
    void* Value_pfnCallback;
    void* Value_pContext;
    Entry_BSTScatterTableBase_Rehash_SndCallbackEntry* pNext;
};

struct Table_BSTScatterTableBase_Rehash_SndCallbackEntry
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_SndCallbackEntry* entries;
};

void BSTScatterTableKernel_SetAt_SndCallbackEntry_BSTScatterTableHeapAllocator(Table_BSTScatterTableBase_Rehash_SndCallbackEntry* table, Entry_BSTScatterTableBase_Rehash_SndCallbackEntry* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_SndCallbackEntry* source);

void BSTScatterTableBase_Rehash_SndCallbackEntry(Table_BSTScatterTableBase_Rehash_SndCallbackEntry* table)
{
    unsigned int uioldsize = table->capacity;
    Entry_BSTScatterTableBase_Rehash_SndCallbackEntry* poldTable = table->entries;
    unsigned int uinewsize = uioldsize ? uioldsize * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_SndCallbackEntry* entries = (Entry_BSTScatterTableBase_Rehash_SndCallbackEntry*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)uinewsize * sizeof(Entry_BSTScatterTableBase_Rehash_SndCallbackEntry), 0, false);
    table->capacity = uinewsize;
    table->freeCount = uinewsize;
    table->entries = entries;
    table->freeIndex = uinewsize;

    if (entries)
    {
        for (unsigned int n = uinewsize; n; --n)
        {
            entries->pNext = 0;
            ++entries;
        }
    }

    if (poldTable)
    {
        Entry_BSTScatterTableBase_Rehash_SndCallbackEntry* pentry = poldTable;
        while (uioldsize)
        {
            --uioldsize;
            if (pentry->pNext)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, pentry->Key, 0);
                BSTScatterTableKernel_SetAt_SndCallbackEntry_BSTScatterTableHeapAllocator(table, table->entries, hash, pentry);
            }
            ++pentry;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_SndCallbackEntry

// @f4 0x141ae6ba0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_CategoryChangeCrossfade {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_CategoryChangeCrossfade
{
    unsigned int Key;
    unsigned int pad04;
    void* Value;
    Entry_BSTScatterTableBase_Rehash_CategoryChangeCrossfade* pNext;
};

struct Table_BSTScatterTableBase_Rehash_CategoryChangeCrossfade
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_CategoryChangeCrossfade* entries;
};

void BSTScatterTableKernel_SetAt_BSAudioManager_6(Table_BSTScatterTableBase_Rehash_CategoryChangeCrossfade* table, Entry_BSTScatterTableBase_Rehash_CategoryChangeCrossfade* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_CategoryChangeCrossfade* source);

void BSTScatterTableBase_Rehash_CategoryChangeCrossfade(Table_BSTScatterTableBase_Rehash_CategoryChangeCrossfade* table)
{
    unsigned int uioldsize = table->capacity;
    Entry_BSTScatterTableBase_Rehash_CategoryChangeCrossfade* poldTable = table->entries;
    unsigned int uinewsize = uioldsize ? uioldsize * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_CategoryChangeCrossfade* entries = (Entry_BSTScatterTableBase_Rehash_CategoryChangeCrossfade*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)uinewsize * sizeof(Entry_BSTScatterTableBase_Rehash_CategoryChangeCrossfade), 0, false);
    table->capacity = uinewsize;
    table->freeCount = uinewsize;
    table->entries = entries;
    table->freeIndex = uinewsize;

    if (entries)
    {
        for (unsigned int n = uinewsize; n; --n)
        {
            entries->pNext = 0;
            ++entries;
        }
    }

    if (poldTable)
    {
        Entry_BSTScatterTableBase_Rehash_CategoryChangeCrossfade* pentry = poldTable;
        while (uioldsize)
        {
            --uioldsize;
            if (pentry->pNext)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, pentry->Key, 0);
                BSTScatterTableKernel_SetAt_BSAudioManager_6(table, table->entries, hash, pentry);
            }
            ++pentry;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_CategoryChangeCrossfade

// @f4 0x141ae6cb0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_SyncedSeekInfo {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_SyncedSeekInfo
{
    unsigned int Key;
    unsigned int pad04;
    void* Value;
    Entry_BSTScatterTableBase_Rehash_SyncedSeekInfo* pNext;
};

struct Table_BSTScatterTableBase_Rehash_SyncedSeekInfo
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_SyncedSeekInfo* entries;
};

void BSTScatterTableKernel_SetAt_BSAudioManager_7(Table_BSTScatterTableBase_Rehash_SyncedSeekInfo* table, Entry_BSTScatterTableBase_Rehash_SyncedSeekInfo* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_SyncedSeekInfo* source);

void BSTScatterTableBase_Rehash_SyncedSeekInfo(Table_BSTScatterTableBase_Rehash_SyncedSeekInfo* table)
{
    unsigned int uioldsize = table->capacity;
    Entry_BSTScatterTableBase_Rehash_SyncedSeekInfo* poldTable = table->entries;
    unsigned int uinewsize = uioldsize ? uioldsize * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_SyncedSeekInfo* entries = (Entry_BSTScatterTableBase_Rehash_SyncedSeekInfo*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)uinewsize * sizeof(Entry_BSTScatterTableBase_Rehash_SyncedSeekInfo), 0, false);
    table->capacity = uinewsize;
    table->freeCount = uinewsize;
    table->entries = entries;
    table->freeIndex = uinewsize;

    if (entries)
    {
        for (unsigned int n = uinewsize; n; --n)
        {
            entries->pNext = 0;
            ++entries;
        }
    }

    if (poldTable)
    {
        Entry_BSTScatterTableBase_Rehash_SyncedSeekInfo* pentry = poldTable;
        while (uioldsize)
        {
            --uioldsize;
            if (pentry->pNext)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, pentry->Key, 0);
                BSTScatterTableKernel_SetAt_BSAudioManager_7(table, table->entries, hash, pentry);
            }
            ++pentry;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_SyncedSeekInfo

// @f4 0x141ae6dc0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_VolumeFadeDesc {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_VolumeFadeDesc
{
    unsigned int Key;
    unsigned int pad04;
    void* Value;
    Entry_BSTScatterTableBase_Rehash_VolumeFadeDesc* pNext;
};

struct Table_BSTScatterTableBase_Rehash_VolumeFadeDesc
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_VolumeFadeDesc* entries;
};

void BSTScatterTableKernel_SetAt_BSAudioManager_8(Table_BSTScatterTableBase_Rehash_VolumeFadeDesc* table, Entry_BSTScatterTableBase_Rehash_VolumeFadeDesc* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_VolumeFadeDesc* source);

void BSTScatterTableBase_Rehash_VolumeFadeDesc(Table_BSTScatterTableBase_Rehash_VolumeFadeDesc* table)
{
    unsigned int uioldsize = table->capacity;
    Entry_BSTScatterTableBase_Rehash_VolumeFadeDesc* poldTable = table->entries;
    unsigned int uinewsize = uioldsize ? uioldsize * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_VolumeFadeDesc* entries = (Entry_BSTScatterTableBase_Rehash_VolumeFadeDesc*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)uinewsize * sizeof(Entry_BSTScatterTableBase_Rehash_VolumeFadeDesc), 0, false);
    table->capacity = uinewsize;
    table->freeCount = uinewsize;
    table->entries = entries;
    table->freeIndex = uinewsize;

    if (entries)
    {
        for (unsigned int n = uinewsize; n; --n)
        {
            entries->pNext = 0;
            ++entries;
        }
    }

    if (poldTable)
    {
        Entry_BSTScatterTableBase_Rehash_VolumeFadeDesc* pentry = poldTable;
        while (uioldsize)
        {
            --uioldsize;
            if (pentry->pNext)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, pentry->Key, 0);
                BSTScatterTableKernel_SetAt_BSAudioManager_8(table, table->entries, hash, pentry);
            }
            ++pentry;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_VolumeFadeDesc

// @f4 0x141ae6ed0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_NiPointer_NiAVObject {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct BSTScatterTableEntry_unsigned_int_NiPointer_NiAVObject
{
    unsigned int Key;
    unsigned int pad04;
    void* Value;
    BSTScatterTableEntry_unsigned_int_NiPointer_NiAVObject* pNext;
};

struct Table_BSTScatterTableBase_Rehash_NiPointer_NiAVObject
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    BSTScatterTableEntry_unsigned_int_NiPointer_NiAVObject* entries;
};

void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiPointer_BSAudioManager(Table_BSTScatterTableBase_Rehash_NiPointer_NiAVObject* table, BSTScatterTableEntry_unsigned_int_NiPointer_NiAVObject* entries, unsigned int hash, BSTScatterTableEntry_unsigned_int_NiPointer_NiAVObject* source);

void BSTScatterTableBase_Rehash_NiPointer_NiAVObject(Table_BSTScatterTableBase_Rehash_NiPointer_NiAVObject* table)
{
    unsigned int uioldsize = table->capacity;
    BSTScatterTableEntry_unsigned_int_NiPointer_NiAVObject* poldTable = table->entries;
    unsigned int uinewsize = uioldsize ? uioldsize * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    BSTScatterTableEntry_unsigned_int_NiPointer_NiAVObject* entries = (BSTScatterTableEntry_unsigned_int_NiPointer_NiAVObject*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)uinewsize * sizeof(BSTScatterTableEntry_unsigned_int_NiPointer_NiAVObject), 0, false);
    table->capacity = uinewsize;
    table->freeCount = uinewsize;
    table->entries = entries;
    table->freeIndex = uinewsize;

    if (entries)
    {
        for (unsigned int n = uinewsize; n; --n)
        {
            entries->pNext = 0;
            ++entries;
        }
    }

    if (poldTable)
    {
        BSTScatterTableEntry_unsigned_int_NiPointer_NiAVObject* pentry = poldTable;
        while (uioldsize)
        {
            --uioldsize;
            if (pentry->pNext)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, pentry->Key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiPointer_BSAudioManager(table, table->entries, hash, pentry);
            }
            ++pentry;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_NiPointer_NiAVObject

// @f4 0x141ae6fe0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSISoundCategory {
struct ScatterEntry
{
	void* Key;
	void* Value;
	ScatterEntry* pNext;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t uiSize;
	uint32_t uiFree;
	uint32_t uiLastFree;
	ScatterEntry* pTerminator;
	void* unk18;
	ScatterEntry* pTable;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BSAudioManager_9(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_BSISoundCategory(ScatterTable* table)
{
	uint32_t oldCapacity = table->uiSize;
	ScatterEntry* poldTable = table->pTable;
	uint32_t uinewsize = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, uinewsize * sizeof(ScatterEntry), 0, false));
	table->uiSize = uinewsize;
	table->uiFree = uinewsize;
	table->pTable = entries;
	table->uiLastFree = uinewsize;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = uinewsize; n != 0; --n)
		{
			slot->pNext = NULL;
			++slot;
		}
	}
	if (!poldTable)
		return;
	ScatterEntry* pentry = poldTable;
	uint32_t uioldsize = oldCapacity;
	while (uioldsize)
	{
		--uioldsize;
		if (pentry->pNext)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, pentry->Key, 0);
			BSTScatterTableKernel_SetAt_BSAudioManager_9(table, table->pTable, hash, pentry);
		}
		++pentry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSISoundCategory

// @f4 0x141ae70f0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSISoundOutputModel_float {
struct BSTScatterTableEntry_BSISoundOutputModel_ptr_float
{
	void* Key;
	void* value;
	BSTScatterTableEntry_BSISoundOutputModel_ptr_float* pNext;
};

struct BSTScatterTableBase
{
	uint32_t unk00;
	uint32_t uiSize;
	uint32_t uiFree;
	uint32_t uiLastFree;
	BSTScatterTableEntry_BSISoundOutputModel_ptr_float* pTerminator;
	void* unk18;
	BSTScatterTableEntry_BSISoundOutputModel_ptr_float* pTable;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BSISoundOutputModel_float_BSTScatterTableHeapAllocator(BSTScatterTableBase* table, BSTScatterTableEntry_BSISoundOutputModel_ptr_float* entries, uint32_t hash, BSTScatterTableEntry_BSISoundOutputModel_ptr_float* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_BSISoundOutputModel_float(BSTScatterTableBase* table)
{
	uint32_t oldCapacity = table->uiSize;
	BSTScatterTableEntry_BSISoundOutputModel_ptr_float* poldTable = table->pTable;
	uint32_t uinewsize = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	BSTScatterTableEntry_BSISoundOutputModel_ptr_float* entries = static_cast<BSTScatterTableEntry_BSISoundOutputModel_ptr_float*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, uinewsize * sizeof(BSTScatterTableEntry_BSISoundOutputModel_ptr_float), 0, false));
	table->uiSize = uinewsize;
	table->uiFree = uinewsize;
	table->pTable = entries;
	table->uiLastFree = uinewsize;
	if (entries)
	{
		BSTScatterTableEntry_BSISoundOutputModel_ptr_float* slot = entries;
		for (uint32_t n = uinewsize; n != 0; --n)
		{
			slot->pNext = NULL;
			++slot;
		}
	}
	if (!poldTable)
		return;
	BSTScatterTableEntry_BSISoundOutputModel_ptr_float* pentry = poldTable;
	uint32_t uioldsize = oldCapacity;
	while (uioldsize)
	{
		--uioldsize;
		if (pentry->pNext)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, pentry->Key, 0);
			BSTScatterTableKernel_SetAt_BSISoundOutputModel_float_BSTScatterTableHeapAllocator(table, table->pTable, hash, pentry);
		}
		++pentry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSISoundOutputModel_float

// @f4 0x141ae7200  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_NiAVObject_BSISoundOutputModel {
struct BSTScatterTableEntry_NiAVObject_ptr_BSISoundOutputModel_ptr
{
	void* Key;
	void* Value;
	BSTScatterTableEntry_NiAVObject_ptr_BSISoundOutputModel_ptr* pNext;
};

struct BSTScatterTableBase
{
	uint32_t unk00;
	uint32_t uiSize;
	uint32_t uiFree;
	uint32_t uiLastFree;
	BSTScatterTableEntry_NiAVObject_ptr_BSISoundOutputModel_ptr* pTerminator;
	void* unk18;
	BSTScatterTableEntry_NiAVObject_ptr_BSISoundOutputModel_ptr* pTable;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_NiAVObject_BSISoundOutputModel_BSTScatterTableHeapAllocator(BSTScatterTableBase* table, BSTScatterTableEntry_NiAVObject_ptr_BSISoundOutputModel_ptr* entries, uint32_t hash, BSTScatterTableEntry_NiAVObject_ptr_BSISoundOutputModel_ptr* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_NiAVObject_BSISoundOutputModel(BSTScatterTableBase* table)
{
	uint32_t oldCapacity = table->uiSize;
	BSTScatterTableEntry_NiAVObject_ptr_BSISoundOutputModel_ptr* poldTable = table->pTable;
	uint32_t uinewsize = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	BSTScatterTableEntry_NiAVObject_ptr_BSISoundOutputModel_ptr* entries = static_cast<BSTScatterTableEntry_NiAVObject_ptr_BSISoundOutputModel_ptr*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, uinewsize * sizeof(BSTScatterTableEntry_NiAVObject_ptr_BSISoundOutputModel_ptr), 0, false));
	table->uiSize = uinewsize;
	table->uiFree = uinewsize;
	table->pTable = entries;
	table->uiLastFree = uinewsize;
	if (entries)
	{
		BSTScatterTableEntry_NiAVObject_ptr_BSISoundOutputModel_ptr* slot = entries;
		for (uint32_t n = uinewsize; n != 0; --n)
		{
			slot->pNext = NULL;
			++slot;
		}
	}
	if (!poldTable)
		return;
	BSTScatterTableEntry_NiAVObject_ptr_BSISoundOutputModel_ptr* pentry = poldTable;
	uint32_t uioldsize = oldCapacity;
	while (uioldsize)
	{
		--uioldsize;
		if (pentry->pNext)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, pentry->Key, 0);
			BSTScatterTableKernel_SetAt_NiAVObject_BSISoundOutputModel_BSTScatterTableHeapAllocator(table, table->pTable, hash, pentry);
		}
		++pentry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_NiAVObject_BSISoundOutputModel

// @f4 0x141ae7310  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_NiAVObject_NiPoint3 {
struct HeapManager;
extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void* MemoryManager_Allocate(HeapManager* heap, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(HeapManager* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t& hash, const void* key, uint32_t seed);

struct BSTScatterTableEntry_NiAVObject_ptr_NiPoint3
{
    const void* Key;
    uint64_t value08;
    uint64_t value10;
    BSTScatterTableEntry_NiAVObject_ptr_NiPoint3* pNext;
};

struct BSTScatterTableBase
{
    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_NiAVObject_ptr_NiPoint3* pTerminator;
    uint64_t unk18;
    BSTScatterTableEntry_NiAVObject_ptr_NiPoint3* pTable;

    bool BSTScatterTableKernel_SetAt_NiAVObject_NiPoint3_BSTScatterTableHeapAllocator(BSTScatterTableEntry_NiAVObject_ptr_NiPoint3* table, uint32_t hash, const BSTScatterTableEntry_NiAVObject_ptr_NiPoint3* entry);
    void BSTScatterTableBase_Rehash_NiAVObject_NiPoint3();
};

// Doubles the table (eight entries when empty) and re-inserts every used entry.
void BSTScatterTableBase::BSTScatterTableBase_Rehash_NiAVObject_NiPoint3()
{
    uint32_t oldCapacity = uiSize;
    BSTScatterTableEntry_NiAVObject_ptr_NiPoint3* poldTable = pTable;
    uint32_t uinewsize = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    BSTScatterTableEntry_NiAVObject_ptr_NiPoint3* newEntries = static_cast<BSTScatterTableEntry_NiAVObject_ptr_NiPoint3*>(
        MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(BSTScatterTableEntry_NiAVObject_ptr_NiPoint3) * uinewsize, 0, false));
    uiSize = uinewsize;
    uiFree = uinewsize;
    pTable = newEntries;
    uiLastFree = uinewsize;
    if (newEntries) {
        BSTScatterTableEntry_NiAVObject_ptr_NiPoint3* entry = newEntries;
        for (uint32_t remaining = uinewsize; remaining; --remaining) {
            entry->pNext = 0;
            ++entry;
        }
    }
    if (poldTable) {
        BSTScatterTableEntry_NiAVObject_ptr_NiPoint3* entry = poldTable;
        uint32_t uioldsize = oldCapacity;
        while (uioldsize) {
            --uioldsize;
            if (entry->pNext) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(hash, entry->Key, 0);
                BSTScatterTableKernel_SetAt_NiAVObject_NiPoint3_BSTScatterTableHeapAllocator(pTable, hash, entry);
            }
            ++entry;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_NiAVObject_NiPoint3

// @f4 0x141ae7420  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSISoundCategoryUtils {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_BSISoundCategoryUtils
{
    unsigned int Key;
    unsigned int pad04;
    void* Value;
    Entry_BSTScatterTableBase_Rehash_BSISoundCategoryUtils* pNext;
};

struct Table_BSTScatterTableBase_Rehash_BSISoundCategoryUtils
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_BSISoundCategoryUtils* entries;
};

void BSTScatterTableKernel_SetAt_BSAudioManager_10(Table_BSTScatterTableBase_Rehash_BSISoundCategoryUtils* table, Entry_BSTScatterTableBase_Rehash_BSISoundCategoryUtils* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_BSISoundCategoryUtils* source);

void BSTScatterTableBase_Rehash_BSISoundCategoryUtils(Table_BSTScatterTableBase_Rehash_BSISoundCategoryUtils* table)
{
    unsigned int uioldsize = table->capacity;
    Entry_BSTScatterTableBase_Rehash_BSISoundCategoryUtils* poldTable = table->entries;
    unsigned int uinewsize = uioldsize ? uioldsize * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_BSISoundCategoryUtils* entries = (Entry_BSTScatterTableBase_Rehash_BSISoundCategoryUtils*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)uinewsize * sizeof(Entry_BSTScatterTableBase_Rehash_BSISoundCategoryUtils), 0, false);
    table->capacity = uinewsize;
    table->freeCount = uinewsize;
    table->entries = entries;
    table->freeIndex = uinewsize;

    if (entries)
    {
        for (unsigned int n = uinewsize; n; --n)
        {
            entries->pNext = 0;
            ++entries;
        }
    }

    if (poldTable)
    {
        Entry_BSTScatterTableBase_Rehash_BSISoundCategoryUtils* pentry = poldTable;
        while (uioldsize)
        {
            --uioldsize;
            if (pentry->pNext)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, pentry->Key, 0);
                BSTScatterTableKernel_SetAt_BSAudioManager_10(table, table->entries, hash, pentry);
            }
            ++pentry;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSISoundCategoryUtils

// @f4 0x141ae7530  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_CategoryChangeCrossfade_Release {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, uint8_t flag);
extern "C" int32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct CategoryChangeCrossfade {
    volatile long uiRefCount;
};

extern "C" void BSTSmartPointerIntrusiveRefCount_CategoryChangeCrossfade_Release(CategoryChangeCrossfade* apPtr)
{
    if (apPtr == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&apPtr->uiRefCount) == 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apPtr, 0);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_CategoryChangeCrossfade_Release

// @f4 0x141ae7580  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_CategoryFadeDesc_Release {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, uint8_t flag);
extern "C" int32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;


extern "C" void BSTSmartPointerIntrusiveRefCount_CategoryFadeDesc_Release(CategoryFadeDesc* apPtr)
{
    if (apPtr == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&apPtr->refCount) == 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apPtr, 0);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_CategoryFadeDesc_Release

// @f4 0x141ae75d0  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_CategoryFadeEntry_Release {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Clear the contents, calling `destroy` for each item.
void BSTScatterTableBase_KillTable_BSISoundCategoryUtils(void* contents, void (*destroy)(void* item), bool release);
// The per-item destroy callback.
void BSTScatterTableKernel_NoOpFunctor_BSISoundCategoryUtils(void* item);

// A BSIntrusiveRefCounted container.
struct CategoryFadeEntry {
    long uiRefCount;      // 00
    char pad04[0xc];
    char contents[8];   // 10
};

// Drop a reference to `shared`; the last one clears and frees it.
void BSTSmartPointerIntrusiveRefCount_CategoryFadeEntry_Release(CategoryFadeEntry* apPtr)
{
    if (apPtr != NULL && _InterlockedDecrement(&apPtr->uiRefCount) == 0)
    {
        BSTScatterTableBase_KillTable_BSISoundCategoryUtils(apPtr->contents, BSTScatterTableKernel_NoOpFunctor_BSISoundCategoryUtils, true);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apPtr, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_CategoryFadeEntry_Release

// @f4 0x141ae7650  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_VolumeFadeDesc_Release {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, uint8_t flag);
extern "C" int32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct VolumeFadeDesc {
    volatile long uiRefCount;
};

extern "C" void BSTSmartPointerIntrusiveRefCount_VolumeFadeDesc_Release(VolumeFadeDesc* apPtr)
{
    if (apPtr == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&apPtr->uiRefCount) == 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apPtr, 0);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_VolumeFadeDesc_Release

// @f4 0x141ae76a0  bsaudio/BSAudio.h:119
class BSNullImplAudio;

void BSAudio_ReleaseMonitor(BSNullImplAudio*)
{
}

// @f4 0x141ae76b0  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_BSGameSound {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BSGameSound_AlwaysMatchFunctor(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_BSGameSound(UnkOwner* a_this, const uint32_t* aKey)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_BSGameSound_AlwaysMatchFunctor(map, map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BSGameSound

// @f4 0x141ae7700  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_SndCallbackEntry {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_SndCallbackEntry(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_SndCallbackEntry(UnkOwner* a_this, const uint32_t* aKey)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_SndCallbackEntry(map, map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_SndCallbackEntry

// @f4 0x141ae7750  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_SyncedSeekInfo {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BSAudioManager_2(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_SyncedSeekInfo(UnkOwner* a_this, const uint32_t* aKey)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_BSAudioManager_2(map, map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_SyncedSeekInfo

// @f4 0x141ae77a0  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_BSISoundOutputModel {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* pTable;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_BSISoundOutputModel(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_BSISoundOutputModel(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_BSISoundOutputModel(table, table->pTable, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BSISoundOutputModel

// @f4 0x141ae77f0  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_NiPoint3 {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* pTable;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_NiPoint3(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_NiPoint3(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_NiPoint3(table, table->pTable, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_NiPoint3

// @f4 0x141ae7860  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_BSGameSound {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BSGameSound_AlwaysMatchFunctor(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BSGameSound(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BSGameSound_AlwaysMatchFunctor(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BSGameSound

// @f4 0x141ae7880  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_SndCallbackEntry {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_SndCallbackEntry(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_SndCallbackEntry(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_SndCallbackEntry(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_SndCallbackEntry

// @f4 0x141ae78a0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_SyncedSeekInfo {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BSAudioManager_2(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_SyncedSeekInfo(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BSAudioManager_2(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_SyncedSeekInfo

// @f4 0x141ae78c0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_BSISoundOutputModel {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BSISoundOutputModel(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BSISoundOutputModel(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BSISoundOutputModel(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BSISoundOutputModel

// @f4 0x141ae78e0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_NiPoint3 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_NiPoint3(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_NiPoint3(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_NiPoint3(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_NiPoint3

// @f4 0x141ae7900  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_BSGameSound {
// BSTHashMapBase_RemoveAt_BSGameSound: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_BSGameSound_AlwaysMatchExtractValueFunctor(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_RemoveAt_BSGameSound(const uint32_t& a_key, void* a_value);
};
void Owner::BSTHashMapBase_RemoveAt_BSGameSound(const uint32_t& aKey, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_BSGameSound_AlwaysMatchExtractValueFunctor(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_BSGameSound

// @f4 0x141ae7960  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_BSMultisound {
// BSTHashMapBase_RemoveAt_BSMultisound: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_BSMultisound(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_RemoveAt_BSMultisound(const uint32_t& a_key, void* a_value);
};
void Owner::BSTHashMapBase_RemoveAt_BSMultisound(const uint32_t& aKey, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_BSMultisound(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_BSMultisound

// @f4 0x141ae79c0  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_BSSoundInfo {
// BSTHashMapBase_RemoveAt_BSSoundInfo: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_BSSoundInfo(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_RemoveAt_BSSoundInfo(const uint32_t& a_key, void* a_value);
};
void Owner::BSTHashMapBase_RemoveAt_BSSoundInfo(const uint32_t& aKey, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_BSSoundInfo(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_BSSoundInfo

// @f4 0x141ae7a20  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_SyncedSeekInfo {
// BSTHashMapBase_RemoveAt_SyncedSeekInfo: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_BSAudioManager(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_RemoveAt_SyncedSeekInfo(const uint32_t& a_key, void* a_value);
};
void Owner::BSTHashMapBase_RemoveAt_SyncedSeekInfo(const uint32_t& aKey, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_BSAudioManager(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_SyncedSeekInfo

// @f4 0x141ae7a80  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_VolumeFadeDesc {
// BSTHashMapBase_RemoveAt_VolumeFadeDesc: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_VolumeFadeDesc(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_RemoveAt_VolumeFadeDesc(const uint32_t& a_key, void* a_value);
};
void Owner::BSTHashMapBase_RemoveAt_VolumeFadeDesc(const uint32_t& aKey, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_VolumeFadeDesc(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_VolumeFadeDesc

// @f4 0x141ae7ae0  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_NiPointer_NiAVObject {
// BSTHashMapBase_RemoveAt_NiPointer_NiAVObject: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_NiPointer_NiAVObject_AlwaysMatchExtractValueFunctor(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_RemoveAt_NiPointer_NiAVObject(const uint32_t& a_key, void* a_value);
};
void Owner::BSTHashMapBase_RemoveAt_NiPointer_NiAVObject(const uint32_t& aKey, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_NiPointer_NiAVObject_AlwaysMatchExtractValueFunctor(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_NiPointer_NiAVObject

// @f4 0x141ae7b40  bscore/bstlist.inl:892
namespace ns_BSTList_BSGameSound_BSTListHeapAllocator_RemoveAt {
struct BSTListNode_BSGameSound_ptr {
    BSTListNode_BSGameSound_ptr* pNext;
    BSTListNode_BSGameSound_ptr* pPrev;
};

struct BSTListIterator_BSGameSound_ptr {
    BSTListNode_BSGameSound_ptr* pCurrent;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* a, void* b) throw();
void MemoryManager_Deallocate(void* a, void* node, int z) throw();

BSTListIterator_BSGameSound_ptr* BSTList_BSGameSound_BSTListHeapAllocator_RemoveAt(void* self, BSTListIterator_BSGameSound_ptr* out, BSTListIterator_BSGameSound_ptr* aWhere)
{
    BSTListNode_BSGameSound_ptr* pnode = aWhere->pCurrent;
    BSTListNode_BSGameSound_ptr* pnext = pnode->pNext;
    pnode->pPrev->pNext = pnode->pNext;
    pnode->pNext->pPrev = pnode->pPrev;
    pnode->pPrev = 0;
    pnode->pNext = 0;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pnode, 0);
    out->pCurrent = pnext;
    return out;
}
}   // namespace ns_BSTList_BSGameSound_BSTListHeapAllocator_RemoveAt

// @f4 0x141ae7bc0  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_BSGameSound {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct BSTScatterTableKernel_AlwaysMatchExtractValueFunctor {
    void* pValueStore;
};

void BSTScatterTableKernel_ConditionalRemoveAt_BSGameSound_AlwaysMatchExtractValueFunctor(Arg* a, Arg* b, Arg* c, Arg* d, BSTScatterTableKernel_AlwaysMatchExtractValueFunctor* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_BSGameSound(Arg* a, Arg* apTable, Arg* auiHashValue, Arg* aKey, void* aValue)
{
    BSTScatterTableKernel_AlwaysMatchExtractValueFunctor functor;
    functor.pValueStore = aValue;
    BSTScatterTableKernel_ConditionalRemoveAt_BSGameSound_AlwaysMatchExtractValueFunctor(a, apTable, auiHashValue, aKey, &functor);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_BSGameSound

// @f4 0x141ae7bf0  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_BSMultisound {
struct Handle
{
    Handle(uint64_t value) : value(value) {}

    uint64_t value;
};

void* BSTScatterTableKernel_ConditionalRemoveAt_BSMultisound(void* a1, void* a2, void* a3, void* a4, const Handle& handle);

// Forwards to the form that takes the last argument by reference.
void* BSTScatterTableKernel_RemoveAt_BSMultisound(void* self, void* apTable, void* auiHashValue, void* aKey, uint64_t aValue)
{
    return BSTScatterTableKernel_ConditionalRemoveAt_BSMultisound(self, apTable, auiHashValue, aKey, aValue);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_BSMultisound

// @f4 0x141ae7c20  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_BSSoundInfo {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct BSTScatterTableKernel_AlwaysMatchExtractValueFunctor {
    void* pValueStore;
};

void BSTScatterTableKernel_ConditionalRemoveAt_BSSoundInfo(Arg* a, Arg* b, Arg* c, Arg* d, BSTScatterTableKernel_AlwaysMatchExtractValueFunctor* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_BSSoundInfo(Arg* a, Arg* apTable, Arg* auiHashValue, Arg* aKey, void* aValue)
{
    BSTScatterTableKernel_AlwaysMatchExtractValueFunctor functor;
    functor.pValueStore = aValue;
    BSTScatterTableKernel_ConditionalRemoveAt_BSSoundInfo(a, apTable, auiHashValue, aKey, &functor);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_BSSoundInfo

// @f4 0x141ae7c50  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_SyncedSeekInfo {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* pValueStore;
};

void BSTScatterTableKernel_ConditionalRemoveAt_BSAudioManager(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_SyncedSeekInfo(Arg* a, Arg* apTable, Arg* auiHashValue, Arg* aKey, void* aValue)
{
    Value functor;
    functor.pValueStore = aValue;
    BSTScatterTableKernel_ConditionalRemoveAt_BSAudioManager(a, apTable, auiHashValue, aKey, &functor);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_SyncedSeekInfo

// @f4 0x141ae7c80  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_VolumeFadeDesc {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* pValueStore;
};

void BSTScatterTableKernel_ConditionalRemoveAt_VolumeFadeDesc(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_VolumeFadeDesc(Arg* a, Arg* apTable, Arg* auiHashValue, Arg* aKey, void* aValue)
{
    Value functor;
    functor.pValueStore = aValue;
    BSTScatterTableKernel_ConditionalRemoveAt_VolumeFadeDesc(a, apTable, auiHashValue, aKey, &functor);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_VolumeFadeDesc

// @f4 0x141ae7cb0  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_NiPointer_NiAVObject {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct BSTScatterTableKernel_AlwaysMatchExtractValueFunctor {
    void* pValueStore;
};

void BSTScatterTableKernel_ConditionalRemoveAt_NiPointer_NiAVObject_AlwaysMatchExtractValueFunctor(Arg* a, Arg* b, Arg* c, Arg* d, BSTScatterTableKernel_AlwaysMatchExtractValueFunctor* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_NiPointer_NiAVObject(Arg* a, Arg* apTable, Arg* auiHashValue, Arg* aKey, void* aValue)
{
    BSTScatterTableKernel_AlwaysMatchExtractValueFunctor functor;
    functor.pValueStore = aValue;
    BSTScatterTableKernel_ConditionalRemoveAt_NiPointer_NiAVObject_AlwaysMatchExtractValueFunctor(a, apTable, auiHashValue, aKey, &functor);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_NiPointer_NiAVObject

// @f4 0x141ae7ce0  bscore/BSTScatterTable.h:1150
namespace ns_BSTScatterTableBase_RemoveAtImpl_BSGameSound {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
extern "C" bool BSTScatterTableKernel_ConditionalRemoveAt_BSGameSound_AlwaysMatchExtractValueFunctor(void* map, void* table, uint32_t hash, const uint32_t& key, void** pVal);
struct BSTScatterTableBase { uint64_t unk00[4]; void* pTable; };
bool BSTScatterTableBase_RemoveAtImpl_BSGameSound(BSTScatterTableBase* self, const uint32_t& aKey, void* val) {
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, aKey, 0);
    void* tmp = val;
    return BSTScatterTableKernel_ConditionalRemoveAt_BSGameSound_AlwaysMatchExtractValueFunctor(self, self->pTable, hash, aKey, &tmp);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_BSGameSound

// @f4 0x141ae7d40  bscore/BSTScatterTable.h:1150
namespace ns_BSTScatterTableBase_RemoveAtImpl_BSMultisound {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
extern "C" bool BSTScatterTableKernel_ConditionalRemoveAt_BSMultisound(void* map, void* table, uint32_t hash, const uint32_t& key, void** pVal);
struct BSTScatterTableBase { uint64_t unk00[4]; void* pTable; };
bool BSTScatterTableBase_RemoveAtImpl_BSMultisound(BSTScatterTableBase* self, const uint32_t& aKey, void* val) {
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, aKey, 0);
    void* tmp = val;
    return BSTScatterTableKernel_ConditionalRemoveAt_BSMultisound(self, self->pTable, hash, aKey, &tmp);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_BSMultisound

// @f4 0x141ae7da0  bscore/BSTScatterTable.h:1150
namespace ns_BSTScatterTableBase_RemoveAtImpl_BSSoundInfo {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
extern "C" bool BSTScatterTableKernel_ConditionalRemoveAt_BSSoundInfo(void* map, void* table, uint32_t hash, const uint32_t& key, void** pVal);
struct BSTScatterTableBase { uint64_t unk00[4]; void* pTable; };
bool BSTScatterTableBase_RemoveAtImpl_BSSoundInfo(BSTScatterTableBase* self, const uint32_t& aKey, void* val) {
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, aKey, 0);
    void* tmp = val;
    return BSTScatterTableKernel_ConditionalRemoveAt_BSSoundInfo(self, self->pTable, hash, aKey, &tmp);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_BSSoundInfo

// @f4 0x141ae7e00  bscore/BSTScatterTable.h:1442
namespace ns_BSTScatterTableBase_RemoveAtImpl_CategoryChangeCrossfade {

struct HashTable
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    HashEntry* pTerminator;
    HashEntry* field_18;
    HashEntry* pTable;
};

static bool IsEmptySlot(const HashEntry* current, const HashEntry* end) { return current < end && current->next == 0; }

struct HashIterator
{
    HashEntry* pCurr;
    HashEntry* pEnd;
};

extern void BSTScatterTableEntry_operator_assign_CategoryChangeCrossfade(HashEntry* destination, HashEntry* source);
extern void BSTScatterTableKernel_DestructEntry_CategoryChangeCrossfade(HashEntry* entry);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

HashIterator* BSTScatterTableBase_RemoveAtImpl_CategoryChangeCrossfade(HashTable* table, HashIterator* result, HashIterator* aWhere)
{
    HashEntry* current = aWhere->pCurr;
    if (current) {
        HashEntry* next = current->next;
        if (next) {
            if (next == table->pTerminator) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, current->key, 0);
                HashEntry* home = &table->pTable[size_t(hash) & (table->uiSize - 1)];
                if (home != current) {
                    HashEntry* previous = home;
                    while (previous->next != current)
                        previous = previous->next;
                    previous->next = table->pTerminator;
                }
                next = current;
                ++current;
            } else {
                BSTScatterTableEntry_operator_assign_CategoryChangeCrossfade(current, next);
                if (next < current)
                    ++current;
            }
            BSTScatterTableKernel_DestructEntry_CategoryChangeCrossfade(next);
            ++table->uiFree;
        }
        while (IsEmptySlot(current, aWhere->pEnd))
            ++current;
    }
    result->pEnd = aWhere->pEnd;
    result->pCurr = current;
    return result;
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_CategoryChangeCrossfade

// @f4 0x141ae7ef0  bscore/BSTScatterTable.h:1150
namespace ns_BSTScatterTableBase_RemoveAtImpl_SyncedSeekInfo {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
extern "C" bool BSTScatterTableKernel_ConditionalRemoveAt_BSAudioManager(void* map, void* table, uint32_t hash, const uint32_t& key, void** pVal);
struct Map { uint64_t unk00[4]; void* pTable; };
bool BSTScatterTableBase_RemoveAtImpl_SyncedSeekInfo(Map* self, const uint32_t& aKey, void* val) {
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, aKey, 0);
    void* tmp = val;
    return BSTScatterTableKernel_ConditionalRemoveAt_BSAudioManager(self, self->pTable, hash, aKey, &tmp);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_SyncedSeekInfo

// @f4 0x141ae7f50  bscore/BSTScatterTable.h:1442
namespace ns_BSTScatterTableBase_RemoveAtImpl_uint_BSTSmartPointer_VolumeFadeDesc_BSAudioManager {

struct HashTable
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    HashEntry* pTerminator;
    HashEntry* field_18;
    HashEntry* pTable;
};

static bool IsEmptySlot(const HashEntry* current, const HashEntry* end) { return current < end && current->next == 0; }

struct HashIterator
{
    HashEntry* pCurr;
    HashEntry* pEnd;
};

extern void BSTScatterTableEntry_operator_assign_VolumeFadeDesc(HashEntry* destination, HashEntry* source);
extern void BSTScatterTableKernel_DestructEntry_VolumeFadeDesc(HashEntry* entry);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

HashIterator* BSTScatterTableBase_RemoveAtImpl_uint_BSTSmartPointer_VolumeFadeDesc_BSAudioManager(HashTable* table, HashIterator* result, HashIterator* aWhere)
{
    HashEntry* current = aWhere->pCurr;
    if (current) {
        HashEntry* next = current->next;
        if (next) {
            if (next == table->pTerminator) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, current->key, 0);
                HashEntry* home = &table->pTable[size_t(hash) & (table->uiSize - 1)];
                if (home != current) {
                    HashEntry* previous = home;
                    while (previous->next != current)
                        previous = previous->next;
                    previous->next = table->pTerminator;
                }
                next = current;
                ++current;
            } else {
                BSTScatterTableEntry_operator_assign_VolumeFadeDesc(current, next);
                if (next < current)
                    ++current;
            }
            BSTScatterTableKernel_DestructEntry_VolumeFadeDesc(next);
            ++table->uiFree;
        }
        while (IsEmptySlot(current, aWhere->pEnd))
            ++current;
    }
    result->pEnd = aWhere->pEnd;
    result->pCurr = current;
    return result;
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_uint_BSTSmartPointer_VolumeFadeDesc_BSAudioManager

// @f4 0x141ae8040  bscore/BSTScatterTable.h:1150
namespace ns_BSTScatterTableBase_RemoveAtImpl_uint_BSTSmartPointer_VolumeFadeDesc_BSAudioManager_2 {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
extern "C" bool BSTScatterTableKernel_ConditionalRemoveAt_VolumeFadeDesc(void* map, void* table, uint32_t hash, const uint32_t& key, void** pVal);
struct Map { uint64_t unk00[4]; void* pTable; };
bool BSTScatterTableBase_RemoveAtImpl_uint_BSTSmartPointer_VolumeFadeDesc_BSAudioManager_2(Map* self, const uint32_t& aKey, void* val) {
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, aKey, 0);
    void* tmp = val;
    return BSTScatterTableKernel_ConditionalRemoveAt_VolumeFadeDesc(self, self->pTable, hash, aKey, &tmp);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_uint_BSTSmartPointer_VolumeFadeDesc_BSAudioManager_2

// @f4 0x141ae80a0  bscore/BSTScatterTable.h:1442
namespace ns_BSTScatterTableBase_RemoveAtImpl_uint_NiPointer_NiAVObject_Iterator {
extern "C" {
    void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, int seed);
    void BSTScatterTableEntry_operator_assign_NiAVObject(void* dst, const void* src);
}

struct NiAVObject {
    void (**vtbl)(...);
    volatile long m_uiRefCount;
    void Destroy() {
        reinterpret_cast<void (*)(NiAVObject*)>(vtbl[1])(this);
    }
};
struct BSTScatterTableEntry_unsigned_int_NiPointer_NiAVObject {
    uint32_t Key;
    uint32_t pad04;
    NiAVObject* Value;
    BSTScatterTableEntry_unsigned_int_NiPointer_NiAVObject* pNext;
};

struct Iter {
    BSTScatterTableEntry_unsigned_int_NiPointer_NiAVObject* cur;
    BSTScatterTableEntry_unsigned_int_NiPointer_NiAVObject* end;
};

struct BSTScatterTableBase {
    uint32_t pad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t pad0c;
    BSTScatterTableEntry_unsigned_int_NiPointer_NiAVObject* pTerminator;
    uint64_t pad18;
    BSTScatterTableEntry_unsigned_int_NiPointer_NiAVObject* pTable;

    Iter RemoveAtImpl(Iter pos);
};

// Erases an occupied entry from the scatter table and returns the next valid iterator.
// src: PC_PDB_2019 0x141ae80a0
Iter BSTScatterTableBase::RemoveAtImpl(Iter aWhere)
{
    BSTScatterTableEntry_unsigned_int_NiPointer_NiAVObject* cur = aWhere.cur;
    if (cur) {
        BSTScatterTableEntry_unsigned_int_NiPointer_NiAVObject* next = cur->pNext;
        if (next) {
            BSTScatterTableEntry_unsigned_int_NiPointer_NiAVObject* toFree;
            if (next == pTerminator) {
                uint32_t h;
                BSCRC32_GenerateCRC_2(&h, cur->Key, 0);
                BSTScatterTableEntry_unsigned_int_NiPointer_NiAVObject* pprev = &pTable[h & (uiSize - 1)];
                if (pprev != cur) {
                    if (pprev->pNext != cur) {
                        do {
                            pprev = pprev->pNext;
                        } while (pprev->pNext != cur);
                    }
                    pprev->pNext = pTerminator;
                }
                toFree = cur;
                ++cur;
            } else {
                BSTScatterTableEntry_operator_assign_NiAVObject(cur, next);
                if (next < cur) {
                    ++cur;
                }
                toFree = next;
            }
            NiAVObject* v = toFree->Value;
            toFree->pNext = 0;
            if (v && _InterlockedDecrement(&v->m_uiRefCount) == 0) {
                v->Destroy();
            }
            ++uiFree;
        }
        bool go = true;
        BSTScatterTableEntry_unsigned_int_NiPointer_NiAVObject* end = aWhere.end;
        while (go) {
            if (cur >= end || cur->pNext) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Iter ret;
    ret.cur = cur;
    ret.end = aWhere.end;
    return ret;
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_uint_NiPointer_NiAVObject_Iterator

// @f4 0x141ae81a0  bscore/BSTScatterTable.h:1150
namespace ns_BSTScatterTableBase_RemoveAtImpl_uint_NiPointer_NiAVObject_BSTScatterTableHeapAllocator {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
extern "C" bool BSTScatterTableKernel_ConditionalRemoveAt_NiPointer_NiAVObject_AlwaysMatchExtractValueFunctor(void* map, void* table, uint32_t hash, const uint32_t& key, void** pVal);
struct BSTScatterTableBase { uint64_t unk00[4]; void* pTable; };
bool BSTScatterTableBase_RemoveAtImpl_NiPointer_NiAVObject(BSTScatterTableBase* self, const uint32_t& aKey, void* val) {
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, aKey, 0);
    void* tmp = val;
    return BSTScatterTableKernel_ConditionalRemoveAt_NiPointer_NiAVObject_AlwaysMatchExtractValueFunctor(self, self->pTable, hash, aKey, &tmp);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_uint_NiPointer_NiAVObject_BSTScatterTableHeapAllocator

// @f4 0x141ae8200  bscore/BSTScatterTable.h:1442
namespace ns_BSTScatterTableBase_RemoveAtImpl_BSISoundCategory {
struct Value
{
    uint64_t pPtr;
};

struct HashEntry
{
    uint64_t Key;
    Value value;
    HashEntry* pNext;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    HashEntry* pTerminator;
    uint64_t field_18;
    HashEntry* pTable;
};

struct HashIterator
{
    HashEntry* pCurr;
    HashEntry* pEnd;
};

extern void BSTScatterTableEntry_dtor_BSISoundCategory(HashEntry* entry);
extern void BSTSmartPointer_operator_assign_BSAudioManager(Value* destination, Value* source);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

static inline bool IsEmpty(const HashEntry* current, const HashEntry* end)
{
    return current < end && current->pNext == 0;
}

// Removes the entry an iterator refers to and returns an iterator at the next occupied entry.
HashIterator* BSTScatterTableBase_RemoveAtImpl_BSISoundCategory(HashTable* table, HashIterator* result, HashIterator* aWhere)
{
    HashEntry* entry = aWhere->pCurr;
    if (entry) {
        HashEntry* next = entry->pNext;
        if (next) {
            HashEntry* removed;
            if (next == table->pTerminator) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->Key, 0);
                HashEntry* bucket = &table->pTable[size_t(hash) & (table->uiSize - 1)];
                if (bucket != entry) {
                    HashEntry* previous = bucket;
                    while (previous->pNext != entry)
                        previous = previous->pNext;
                    previous->pNext = table->pTerminator;
                }
                removed = entry;
                ++entry;
            } else {
                entry->Key = next->Key;
                BSTSmartPointer_operator_assign_BSAudioManager(&entry->value, &next->value);
                entry->pNext = next->pNext;
                if (next < entry)
                    ++entry;
                removed = next;
            }
            BSTScatterTableEntry_dtor_BSISoundCategory(removed);
            ++table->uiFree;
        }
        while (IsEmpty(entry, aWhere->pEnd))
            ++entry;
    }
    HashEntry* last = aWhere->pEnd;
    result->pCurr = entry;
    result->pEnd = last;
    return result;
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_BSISoundCategory

// @f4 0x141ae8300  bscore/BSTScatterTable.h:1442
namespace ns_BSTScatterTableBase_RemoveAtImpl_BSISoundCategoryUtils {

struct HashTable
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    HashEntry* pTerminator;
    HashEntry* field_18;
    HashEntry* pTable;
};

static bool IsEmptySlot(const HashEntry* current, const HashEntry* end) { return current < end && current->next == 0; }

struct HashIterator
{
    HashEntry* pCurr;
    HashEntry* pEnd;
};

extern void BSTScatterTableEntry_operator_assign_BSISoundCategoryUtils(HashEntry* destination, HashEntry* source);
extern void BSTScatterTableKernel_DestructEntry_BSISoundCategoryUtils(HashEntry* entry);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

HashIterator* BSTScatterTableBase_RemoveAtImpl_BSISoundCategoryUtils(HashTable* table, HashIterator* result, HashIterator* aWhere)
{
    HashEntry* current = aWhere->pCurr;
    if (current) {
        HashEntry* next = current->next;
        if (next) {
            if (next == table->pTerminator) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, current->key, 0);
                HashEntry* home = &table->pTable[size_t(hash) & (table->uiSize - 1)];
                if (home != current) {
                    HashEntry* previous = home;
                    while (previous->next != current)
                        previous = previous->next;
                    previous->next = table->pTerminator;
                }
                next = current;
                ++current;
            } else {
                BSTScatterTableEntry_operator_assign_BSISoundCategoryUtils(current, next);
                if (next < current)
                    ++current;
            }
            BSTScatterTableKernel_DestructEntry_BSISoundCategoryUtils(next);
            ++table->uiFree;
        }
        while (IsEmptySlot(current, aWhere->pEnd))
            ++current;
    }
    result->pEnd = aWhere->pEnd;
    result->pCurr = current;
    return result;
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_BSISoundCategoryUtils

// @f4 0x141ae83f0  bscore/BSTArray.inl:1146
struct BSTSmallArrayCore {
    uint32_t uiUsingInternalBuffer;
    union {
        void* pExternal;
        unsigned int Buffer[1];
    } Buffer;
};

struct BSTSmallArrayExtendedBuffer {
    BSTSmallArrayCore Core;
    BSTArrayBase Base;
};

// BSTArray<unsigned int,BSTSmallArrayHeapAllocator<8> >::RemoveFast  // src: PDB 1.10.155
void BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_8_RemoveFast(BSTSmallArrayExtendedBuffer* pThis, uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t uOriginalCount = aiHowMany;
    uint32_t uRemaining = pThis->Base.size - aiIndex;
    uint32_t uAvailable = uRemaining - aiHowMany;
    if (uAvailable < aiHowMany)
        aiHowMany = uAvailable;
    uint32_t uSrcIndex = pThis->Base.size - aiHowMany;

    void* pBuffer;
    if (pThis->Core.uiUsingInternalBuffer & 0x80000000)
        pBuffer = (void*)&pThis->Core.Buffer;
    else
        pBuffer = pThis->Core.Buffer.pExternal;

    pThis->Base.MoveItems(pBuffer, aiIndex, uSrcIndex, aiHowMany, 4u);
    pThis->Base.size -= uOriginalCount;
}

// @f4 0x141ae8450  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSAudioUtil {
void BSTArray_RemoveFast_BSAudioUtil(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BSAudioUtil

// @f4 0x141ae84b0  bscore/BSTArray.inl:1146
void BSTArray_BSTSmallArray_unsigned_int_2_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}

// @f4 0x141ae8510  bscore/BSTArray.inl:1121
namespace ns_BSTArray_PendingAudioIO_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator {
uint8_t BSTArray_PendingAudioIO_BSTArrayHeapAllocator_RemoveFast_uint(int64_t *, uint32_t, uint64_t);

int64_t * BSTArray_PendingAudioIO_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(int64_t *a1,int64_t *a2,int64_t *aWhere)
{
    struct { uint64_t v; } w_v1;

    w_v1.v = (*aWhere - *a1) >> 6;
    BSTArray_PendingAudioIO_BSTArrayHeapAllocator_RemoveFast_uint(a1,w_v1.v & 0xffffffff,1);
    if ((int)a1[2] == 0) {
        *a2 = 0;
        return a2;
    }
    *a2 = (w_v1.v & 0xffffffff) * 0x40 + *a1;
    return a2;
}
}   // namespace ns_BSTArray_PendingAudioIO_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator

// @f4 0x141ae8580  bscore/BSTArray.inl:1146
namespace ns_BSTArray_PendingAudioIO_BSTArrayHeapAllocator_RemoveFast_uint {
struct BSTArray { void* pBuffer; };   // the members used here

extern void BSTArray_PendingAudioIO_BSTArrayHeapAllocator_DestructItems(void* self, uint32_t index, uint32_t count);

void BSTArray_PendingAudioIO_BSTArrayHeapAllocator_RemoveFast_uint(BSTArray* self, uint32_t aiIndex, uint32_t aiHowMany)
{
    BSTArray* raw = self;
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(reinterpret_cast<uint8_t*>(raw) + 0x10);
    uint32_t tail = base->size - aiIndex - aiHowMany;
    uint32_t iitemsToMove = (tail < aiHowMany) ? tail : aiHowMany;
    BSTArray_PendingAudioIO_BSTArrayHeapAllocator_DestructItems(self, aiIndex, aiHowMany);
    base->MoveItems(raw->pBuffer, aiIndex, base->size - iitemsToMove, iitemsToMove, 0x40);
    base->size -= aiHowMany;
}
}   // namespace ns_BSTArray_PendingAudioIO_BSTArrayHeapAllocator_RemoveFast_uint

// @f4 0x141ae8600  bscore/BSTObjectArena.h:105
void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_BSGameSound_BSTObjectArenaScrapAlloc_32_RemoveHeadPage(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}

// @f4 0x141ae8680  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_BSGameSound {
struct BSTScatterTableBase
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pTerminator;
    uint64_t unk18;
    void* pTable;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_BSGameSound_AlwaysMatchFunctor(BSTScatterTableBase* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_BSGameSound(BSTScatterTableBase* map, const uint32_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_BSGameSound_AlwaysMatchFunctor(map, map->pTable, hash, aKey, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BSGameSound

// @f4 0x141ae86d0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_SndCallbackEntry {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pTerminator;
    uint64_t unk18;
    void* pTable;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_SndCallbackEntry(UnkMap* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_SndCallbackEntry(UnkMap* map, const uint32_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_SndCallbackEntry(map, map->pTable, hash, aKey, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_SndCallbackEntry

// @f4 0x141ae8720  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_SyncedSeekInfo {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pTerminator;
    uint64_t unk18;
    void* pTable;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_BSAudioManager_2(UnkMap* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_SyncedSeekInfo(UnkMap* map, const uint32_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_BSAudioManager_2(map, map->pTable, hash, aKey, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_SyncedSeekInfo

// @f4 0x141ae8770  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_BSISoundOutputModel {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BSISoundOutputModel(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_BSISoundOutputModel(HashMap* a_map, void** aKey)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_BSISoundOutputModel(a_map, a_map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BSISoundOutputModel

// @f4 0x141ae87c0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_NiPoint3 {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_NiPoint3(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_NiPoint3(HashMap* a_map, void** aKey)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_NiPoint3(a_map, a_map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_NiPoint3

// @f4 0x141ae8810  bscore/bstlist.inl:946
namespace ns_BSTList_BSGameSound_BSTListHeapAllocator_RemoveLast {
struct BSTListNode_BSGameSound { char pad00[0x8]; BSTListNode_BSGameSound* pPrev; };   // the members used here
struct BSTList_BSGameSound_ptr_BSTListHeapAllocator { BSTListNode_BSGameSound* pList; };   // the members used here

extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct BSTListNode_BSGameSound_ptr {
    BSTListNode_BSGameSound_ptr* pNext;
    BSTListNode_BSGameSound_ptr* pPrev;
};

extern "C" void BSTList_BSGameSound_BSTListHeapAllocator_RemoveLast(BSTList_BSGameSound_ptr_BSTListHeapAllocator* self)
{
    BSTListNode_BSGameSound_ptr* pnode = reinterpret_cast<BSTListNode_BSGameSound_ptr*>(self->pList->pPrev);
    pnode->pPrev->pNext = pnode->pNext;
    pnode->pNext->pPrev = pnode->pPrev;
    pnode->pPrev = nullptr;
    pnode->pNext = nullptr;
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, pnode, false);
}
}   // namespace ns_BSTList_BSGameSound_BSTListHeapAllocator_RemoveLast

// @f4 0x141ae8870  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_BSGameSound_BSTObjectArenaScrapAlloc_32_Reserve {
void* BSTObjectArenaScrapAlloc_Allocate(BlockPool* pool, size_t size);

void** BSTObjectArena_BSGameSound_BSTObjectArenaScrapAlloc_32_Reserve(BlockPool* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_BSGameSound_BSTObjectArenaScrapAlloc_32_Reserve

// @f4 0x141ae8940  bsaudio/BSAudioManager.cpp:370
struct Target
{
    uint8_t unknown000[8];
    void* uiElapsedMS;
    float fStartVolume;
    float fTargetVolume;
    float fEndVolume;
    uint32_t uiFadeEndMS;
    uint32_t uiDuckEndMS;
    uint32_t uiReturnEndMS;
};

void VolumeFadeDesc_Reset(Target* object, float afStartVolume, float afTargetVolume, uint16_t ausFadeDurMS, uint16_t ausDuckDurMS, uint16_t ausReturnDurMS, float afEndVolume)
{
    object->fStartVolume = afStartVolume;
    object->uiElapsedMS = nullptr;
    object->uiDuckEndMS = 0;
    object->uiReturnEndMS = 0;
    uint16_t primaryCount = ausDuckDurMS;
    object->fTargetVolume = afTargetVolume;
    object->fEndVolume = afStartVolume;
    object->uiFadeEndMS = ausFadeDurMS;
    if (primaryCount == 0)
        return;
    uint16_t extraCount = ausReturnDurMS;
    uint32_t sum = (uint32_t)primaryCount + (uint32_t)ausFadeDurMS;
    uint32_t total;
    if (extraCount != 0)
        total = (uint32_t)extraCount + sum;
    else
        total = (uint32_t)ausFadeDurMS + sum;
    object->uiDuckEndMS = sum;
    object->uiReturnEndMS = total;
    if (afEndVolume >= 0.0f)
        object->fEndVolume = afEndVolume;
}

// @f4 0x141ae89b0  bsaudio/BSAudioManager.cpp:1063
namespace ns_BSAudioManagerThread_Resume {
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* semaphore, long count, long* previous);

// src: reasoned layout: a semaphore handle at +0x50 and a flag at +0x61
struct BSAudioManagerThread {
    char unk00[0x50];
    void* SuspendSema;   // 50
    char unk58[9];
    bool bSuspended;      // 61
    void Resume() const;
};

// src: Windows import (ReleaseSemaphore); releases the semaphore once when the flag is set. Name unknown.
void BSAudioManagerThread::Resume() const
{
    if (bSuspended) {
        ReleaseSemaphore(SuspendSema, 1, 0);
    }
}
}   // namespace ns_BSAudioManagerThread_Resume

// @f4 0x141ae89d0  bscore/BSTScatterTable.h:1619
namespace ns_BSTScatterTableDefaultKVStorage_Set_uint_BSTSmartPointer_CategoryChangeCrossfade_BSAudioManager {
// BSTScatterTableDefaultKVStorage_Set_CategoryChangeCrossfade
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);

struct CategoryChangeCrossfade
{
    volatile long uiRefCount;
};

struct SharedPtr
{
    CategoryChangeCrossfade* pPtr;

    SharedPtr& operator=(const SharedPtr& other)
    {
        CategoryChangeCrossfade* incoming = other.pPtr;
        CategoryChangeCrossfade* old = pPtr;
        if (incoming != old) {
            if (incoming)
                _InterlockedIncrement(&incoming->uiRefCount);
            pPtr = incoming;
            if (old && _InterlockedDecrement(&old->uiRefCount) == 0) {
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(old, false);
            }
        }
        return *this;
    }
};

struct Holder
{
    int Key;
    SharedPtr Value;
};

void BSTScatterTableDefaultKVStorage_Set_CategoryChangeCrossfade(Holder* self, const int& aKey, const SharedPtr& aValue)
{
    self->Key = aKey;
    self->Value = aValue;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_Set_uint_BSTSmartPointer_CategoryChangeCrossfade_BSAudioManager

// @f4 0x141ae8a40  bscore/BSTScatterTable.h:1621
namespace ns_BSTScatterTableDefaultKVStorage_Set_uint_BSTSmartPointer_CategoryChangeCrossfade_BSAudioManager_2 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* pState);

struct Ref {
    volatile long uiRefCount;
};

struct SmartPtr {
    Ref* pPtr;

    SmartPtr& operator=(const SmartPtr& rhs) {
        Ref* r = rhs.pPtr;
        Ref* old = pPtr;
        if (r != old) {
            if (r) {
                _InterlockedIncrement(&r->uiRefCount);
            }
            pPtr = r;
            if (old) {
                if (_InterlockedDecrement(&old->uiRefCount) == 0) {
                    if (MemoryManager_Instance_uiinitFence != 2) {
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    }
                    MemoryManager_Instance_cbuffer.Deallocate(old, false);
                }
            }
        }
        return *this;
    }
};

struct Pair {
    uint32_t Key;
    uint32_t unk04;
    SmartPtr Value;
};

void target(Pair* self, const Pair& aRhs) {
    self->Key = aRhs.Key;
    self->Value = aRhs.Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_Set_uint_BSTSmartPointer_CategoryChangeCrossfade_BSAudioManager_2

// @f4 0x141ae8ab0  bscore/BSTScatterTable.h:1619
namespace ns_BSTScatterTableDefaultKVStorage_Set_uint_BSTSmartPointer_VolumeFadeDesc_BSAudioManager {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int32_t* a_state);

struct VolumeFadeDesc
{
    long uiRefCount;  // 00
};

class SharedDataPtr
{
public:
    SharedDataPtr& operator=(const SharedDataPtr& a_rhs)
    {
        VolumeFadeDesc* newData = a_rhs.pPtr;
        VolumeFadeDesc* oldData = pPtr;
        if (newData != oldData) {
            if (newData) {
                _InterlockedIncrement(&newData->uiRefCount);
            }
            pPtr = newData;
            if (oldData && _InterlockedDecrement(&oldData->uiRefCount) == 0) {
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Instance_cbuffer.Deallocate(oldData, false);
            }
        }
        return *this;
    }

private:
    VolumeFadeDesc* pPtr;  // 00
};

struct KeyedHandle
{
    uint32_t Key;         // 00
    SharedDataPtr Value;   // 08

    void BSTScatterTableDefaultKVStorage_Set_uint_BSTSmartPointer_VolumeFadeDesc_BSAudioManager(const uint32_t& a_key, const SharedDataPtr& a_data);
};

void KeyedHandle::BSTScatterTableDefaultKVStorage_Set_uint_BSTSmartPointer_VolumeFadeDesc_BSAudioManager(const uint32_t& aKey, const SharedDataPtr& aValue)
{
    Key = aKey;
    Value = aValue;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_Set_uint_BSTSmartPointer_VolumeFadeDesc_BSAudioManager

// @f4 0x141ae8b20  bscore/BSTScatterTable.h:1621
namespace ns_BSTScatterTableDefaultKVStorage_Set_uint_BSTSmartPointer_VolumeFadeDesc_BSAudioManager_2 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* pState);

struct VolumeFadeDesc {
    volatile long uiRefCount;
};

struct SmartPtr {
    VolumeFadeDesc* pPtr;

    SmartPtr& operator=(const SmartPtr& rhs) {
        VolumeFadeDesc* r = rhs.pPtr;
        VolumeFadeDesc* old = pPtr;
        if (r != old) {
            if (r) {
                _InterlockedIncrement(&r->uiRefCount);
            }
            pPtr = r;
            if (old) {
                if (_InterlockedDecrement(&old->uiRefCount) == 0) {
                    if (MemoryManager_Instance_uiinitFence != 2) {
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    }
                    MemoryManager_Instance_cbuffer.Deallocate(old, false);
                }
            }
        }
        return *this;
    }
};

struct Pair {
    uint32_t Key;
    uint32_t unk04;
    SmartPtr Value;
};

void BSTScatterTableDefaultKVStorage_Set_uint_BSTSmartPointer_VolumeFadeDesc_BSAudioManager_2(Pair* self, const Pair& aRhs) {
    self->Key = aRhs.Key;
    self->Value = aRhs.Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_Set_uint_BSTSmartPointer_VolumeFadeDesc_BSAudioManager_2

// @f4 0x141ae8c50  bscore/BSTScatterTable.h:1621
namespace ns_BSTScatterTableDefaultKVStorage_Set_BSISoundCategoryUtils_FadeType_BSTSmartPointer_BSAudioManager {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* pState);

struct CategoryFadeDesc {
    volatile long uiRefCount;
};

struct SmartPtr {
    CategoryFadeDesc* pPtr;

    SmartPtr& operator=(const SmartPtr& rhs) {
        CategoryFadeDesc* r = rhs.pPtr;
        CategoryFadeDesc* old = pPtr;
        if (r != old) {
            if (r) {
                _InterlockedIncrement(&r->uiRefCount);
            }
            pPtr = r;
            if (old) {
                if (_InterlockedDecrement(&old->uiRefCount) == 0) {
                    if (MemoryManager_Instance_uiinitFence != 2) {
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    }
                    MemoryManager_Instance_cbuffer.Deallocate(old, false);
                }
            }
        }
        return *this;
    }
};

struct Pair {
    uint32_t Key;
    uint32_t unk04;
    SmartPtr Value;
};

void BSTScatterTableDefaultKVStorage_Set_BSISoundCategoryUtils_FadeType_BSTSmartPointer_BSAudioManager(Pair* self, const Pair& aRhs) {
    self->Key = aRhs.Key;
    self->Value = aRhs.Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_Set_BSISoundCategoryUtils_FadeType_BSTSmartPointer_BSAudioManager

// @f4 0x141ae8cc0  bscore/BSTScatterTable.h:1619
namespace ns_BSTScatterTableDefaultKVStorage_Set_BSISoundCategoryUtils_FadeType_BSTSmartPointer_BSAudioManager_2 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int32_t* a_state);

struct CategoryFadeDesc
{
    long uiRefCount;  // 00
};

class SharedDataPtr
{
public:
    SharedDataPtr& operator=(const SharedDataPtr& a_rhs)
    {
        CategoryFadeDesc* newData = a_rhs.pPtr;
        CategoryFadeDesc* oldData = pPtr;
        if (newData != oldData) {
            if (newData) {
                _InterlockedIncrement(&newData->uiRefCount);
            }
            pPtr = newData;
            if (oldData && _InterlockedDecrement(&oldData->uiRefCount) == 0) {
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Instance_cbuffer.Deallocate(oldData, false);
            }
        }
        return *this;
    }

private:
    CategoryFadeDesc* pPtr;  // 00
};

struct KeyedHandle
{
    uint32_t Key;         // 00
    SharedDataPtr Value;   // 08

    void BSTScatterTableDefaultKVStorage_Set_BSISoundCategoryUtils_FadeType_BSTSmartPointer_BSAudioManager_2(const uint32_t& a_key, const SharedDataPtr& a_data);
};

void KeyedHandle::BSTScatterTableDefaultKVStorage_Set_BSISoundCategoryUtils_FadeType_BSTSmartPointer_BSAudioManager_2(const uint32_t& aKey, const SharedDataPtr& aValue)
{
    Key = aKey;
    Value = aValue;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_Set_BSISoundCategoryUtils_FadeType_BSTSmartPointer_BSAudioManager_2

// @f4 0x141ae8e70  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSGameSound_BSTScatterTableHeapAllocator {

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSGameSound(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSGameSound_BSTScatterTableHeapAllocator(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->pTerminator;
            --table->uiFree;
            inserted = true;
        } else {
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_BSGameSound(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, phead->key, 0);
            ScatterEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead) {
                    pcoll = pcoll->next;
                }
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->pTerminator;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSGameSound_BSTScatterTableHeapAllocator

// @f4 0x141ae8fc0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSMultisound_BSTScatterTableHeapAllocator {

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSMultisound(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSMultisound_BSTScatterTableHeapAllocator(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->pTerminator;
            --table->uiFree;
            inserted = true;
        } else {
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_BSMultisound(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, phead->key, 0);
            ScatterEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead) {
                    pcoll = pcoll->next;
                }
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->pTerminator;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSMultisound_BSTScatterTableHeapAllocator

// @f4 0x141ae9110  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSSoundInfo_BSTScatterTableHeapAllocator {

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSSoundInfo(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSSoundInfo_BSTScatterTableHeapAllocator(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->pTerminator;
            --table->uiFree;
            inserted = true;
        } else {
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_BSSoundInfo(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, phead->key, 0);
            ScatterEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead) {
                    pcoll = pcoll->next;
                }
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->pTerminator;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSSoundInfo_BSTScatterTableHeapAllocator

// @f4 0x141ae9260  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_SndCallbackEntry_BSTScatterTableHeapAllocator {
struct SetEntry
{
    uint32_t Key;
    uint64_t Value[2];
    SetEntry* pNext;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    SetEntry* pTerminator;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->uiFree) {
        do {
            table->uiLastFree = (table->uiLastFree - 1) & (table->uiSize - 1);
            SetEntry* entry = &entries[table->uiLastFree];
            if (!entry->pNext) {
                result = entry;
            }
        } while (!result);
        --table->uiFree;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_SndCallbackEntry_BSTScatterTableHeapAllocator(SetTable* table, SetEntry* entries, uint32_t auiHashValue, const SetEntry* apEntry)
{
    if (entries) {
    SetEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
    if (!phead->pNext) {
        memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
        phead->pNext = table->pTerminator;
        --table->uiFree;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_2(&residentHash, phead->Key, 0);
    SetEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
    if (phead == pcoll) {
        memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
        freeEntry->pNext = phead->pNext;
        phead->pNext = freeEntry;
    } else {
        while (pcoll->pNext != phead) {
            pcoll = pcoll->pNext;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), phead, sizeof(*phead));
        pcoll->pNext = freeEntry;
        memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
        phead->pNext = table->pTerminator;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_SndCallbackEntry_BSTScatterTableHeapAllocator

// @f4 0x141ae93f0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSAudioManager_6 {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_CategoryChangeCrossfade(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSAudioManager_6(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->pTerminator;
            --table->uiFree;
            inserted = true;
        } else {
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_CategoryChangeCrossfade(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, phead->key, 0);
            ScatterEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead) {
                    pcoll = pcoll->next;
                }
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->pTerminator;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSAudioManager_6

// @f4 0x141ae9540  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSAudioManager_7 {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_SyncedSeekInfo(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSAudioManager_7(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->pTerminator;
            --table->uiFree;
            inserted = true;
        } else {
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_SyncedSeekInfo(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, phead->key, 0);
            ScatterEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead) {
                    pcoll = pcoll->next;
                }
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->pTerminator;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSAudioManager_7

// @f4 0x141ae9690  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSAudioManager_8 {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_VolumeFadeDesc(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSAudioManager_8(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->pTerminator;
            --table->uiFree;
            inserted = true;
        } else {
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_VolumeFadeDesc(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, phead->key, 0);
            ScatterEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead) {
                    pcoll = pcoll->next;
                }
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->pTerminator;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSAudioManager_8

// @f4 0x141ae97e0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiPointer_BSAudioManager {

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_NiPointer_NiAVObject(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiPointer_BSAudioManager(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->pTerminator;
            --table->uiFree;
            inserted = true;
        } else {
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_NiPointer_NiAVObject(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, phead->key, 0);
            ScatterEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead) {
                    pcoll = pcoll->next;
                }
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->pTerminator;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiPointer_BSAudioManager

// @f4 0x141ae9930  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSAudioManager_9 {
struct ScatterTable
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSISoundCategory(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSAudioManager_9(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->pTerminator;
            --table->uiFree;
            inserted = true;
        } else {
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_BSISoundCategory(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, phead->key, 0);
            ScatterEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead) {
                    pcoll = pcoll->next;
                }
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->pTerminator;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSAudioManager_9

// @f4 0x141ae9a80  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSISoundOutputModel_float_BSTScatterTableHeapAllocator {
struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSISoundOutputModel_float(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSISoundOutputModel_float_BSTScatterTableHeapAllocator(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->pTerminator;
            --table->uiFree;
            inserted = true;
        } else {
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_BSISoundOutputModel_float(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, phead->key, 0);
            ScatterEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead) {
                    pcoll = pcoll->next;
                }
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->pTerminator;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSISoundOutputModel_float_BSTScatterTableHeapAllocator

// @f4 0x141ae9bd0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_NiAVObject_BSISoundOutputModel_BSTScatterTableHeapAllocator {
struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_NiAVObject_BSISoundOutputModel(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_NiAVObject_BSISoundOutputModel_BSTScatterTableHeapAllocator(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->pTerminator;
            --table->uiFree;
            inserted = true;
        } else {
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_NiAVObject_BSISoundOutputModel(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, phead->key, 0);
            ScatterEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead) {
                    pcoll = pcoll->next;
                }
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->pTerminator;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_NiAVObject_BSISoundOutputModel_BSTScatterTableHeapAllocator

// @f4 0x141ae9d20  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_NiAVObject_NiPoint3_BSTScatterTableHeapAllocator {
struct BSTScatterTableEntry_NiAVObject_ptr_NiPoint3
{
    uint64_t Key;
    uint64_t data[2];
    BSTScatterTableEntry_NiAVObject_ptr_NiPoint3* pNext;
};

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_NiAVObject_ptr_NiPoint3* pTerminator;
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline BSTScatterTableEntry_NiAVObject_ptr_NiPoint3* GetFreeEntry(BSTScatterTableKernel* table, BSTScatterTableEntry_NiAVObject_ptr_NiPoint3* entries)
{
    BSTScatterTableEntry_NiAVObject_ptr_NiPoint3* result = 0;
    if (table->uiFree) {
        do {
            table->uiLastFree = (table->uiLastFree - 1) & (table->uiSize - 1);
            BSTScatterTableEntry_NiAVObject_ptr_NiPoint3* entry = &entries[table->uiLastFree];
            if (!entry->pNext) {
                result = entry;
            }
        } while (!result);
        --table->uiFree;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_NiAVObject_NiPoint3_BSTScatterTableHeapAllocator(BSTScatterTableKernel* table, BSTScatterTableEntry_NiAVObject_ptr_NiPoint3* entries, uint32_t auiHashValue, const BSTScatterTableEntry_NiAVObject_ptr_NiPoint3* apEntry)
{
    if (entries) {
    BSTScatterTableEntry_NiAVObject_ptr_NiPoint3* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
    if (!phead->pNext) {
        memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
        phead->pNext = table->pTerminator;
        --table->uiFree;
        return true;
    }
    BSTScatterTableEntry_NiAVObject_ptr_NiPoint3* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_uint64(&residentHash, phead->Key, 0);
    BSTScatterTableEntry_NiAVObject_ptr_NiPoint3* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
    if (phead == pcoll) {
        memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
        freeEntry->pNext = phead->pNext;
        phead->pNext = freeEntry;
    } else {
        while (pcoll->pNext != phead) {
            pcoll = pcoll->pNext;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), phead, sizeof(*phead));
        pcoll->pNext = freeEntry;
        memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
        phead->pNext = table->pTerminator;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_NiAVObject_NiPoint3_BSTScatterTableHeapAllocator

// @f4 0x141ae9ec0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSAudioManager_10 {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSISoundCategoryUtils(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSAudioManager_10(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->pTerminator;
            --table->uiFree;
            inserted = true;
        } else {
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_BSISoundCategoryUtils(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, phead->key, 0);
            ScatterEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead) {
                    pcoll = pcoll->next;
                }
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->pTerminator;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSAudioManager_10

// @f4 0x141aea010  bscore/bstbtree.h:259
namespace ns_BSTBTreePolicy_SetAtImpl_BSGameSound_BSTScrapSet {
struct BSTBTreePolicy_Node {
    uint64_t Entries[6];
    BSTBTreePolicy_Node* pNodes[7];
    uint32_t uiUsedEntries;
};

struct BSTBTreePolicy {
    void* pScrapHeap;
    uint32_t uiActiveEntry;
    uint32_t uiAllocatedSize;
    BSTBTreePolicy_Node* pRoot;
    BSTBTreePolicy_Node* pAvailNodes;
};

struct BSTBTreePolicy_EntryAccum {
    uint64_t Entry;
    BSTBTreePolicy_Node* pNode;
};

struct BSTBTreePolicy_PreviousValueInvokedDetect {
    bool* rHandler;
    uint32_t uiUniqueKey;
};

BSTBTreePolicy_Node* BSTObjectArenaScrapAlloc_Allocate(BSTBTreePolicy* tree, uint32_t size);
bool BSTBTreePolicy_InsertEntry_BSGameSound_PreviousValueInvokedDetect(BSTBTreePolicy* tree, BSTBTreePolicy_Node* node, int* split, BSTBTreePolicy_EntryAccum* result, const uint64_t* key, void* value,
                   BSTBTreePolicy_PreviousValueInvokedDetect* state, bool replace);

bool BSTBTreePolicy_SetAtImpl_BSGameSound_BSTScrapSet(BSTBTreePolicy* tree, const uint64_t* arKey, void* arValue)
{
    if (!tree->pRoot) {
        BSTBTreePolicy_Node* node = tree->pAvailNodes;
        if (node) {
            tree->pAvailNodes = node->pNodes[0];
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
            tree->uiAllocatedSize += 6;
        }
        node->uiUsedEntries = 0;
        tree->pRoot = node;
        node->pNodes[0] = 0;
    }
    BSTBTreePolicy_Node* root = tree->pRoot;
    bool seen;
    BSTBTreePolicy_EntryAccum result;
    result.pNode = 0;
    int split = 0;
    BSTBTreePolicy_PreviousValueInvokedDetect state = { &seen, 1 };
    bool added = BSTBTreePolicy_InsertEntry_BSGameSound_PreviousValueInvokedDetect(tree, root, &split, &result, arKey, arValue, &state, false);
    if (split) {
        BSTBTreePolicy_Node* node = tree->pAvailNodes;
        if (node) {
            tree->pAvailNodes = node->pNodes[0];
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
            tree->uiAllocatedSize += 6;
        }
        node->uiUsedEntries = 1;
        node->pNodes[0] = root;
        node->Entries[0] = result.Entry;
        node->pNodes[1] = result.pNode;
        tree->pRoot = node;
    }
    tree->uiActiveEntry += state.uiUniqueKey;
    return added;
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_BSGameSound_BSTScrapSet

// @f4 0x141aea130  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSGameSound_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSGameSound_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_BSGameSound(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_uint_BSGameSound_BSTScatterTableHeapAllocator(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BSGameSound_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_BSGameSound(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSGameSound_BSTScatterTableHeapAllocator

// @f4 0x141aea1c0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSMultisound_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSMultisound_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_BSMultisound(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_uint_BSMultisound_BSTScatterTableHeapAllocator(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BSMultisound_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_BSMultisound(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSMultisound_BSTScatterTableHeapAllocator

// @f4 0x141aea250  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSSoundInfo_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSSoundInfo_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_BSSoundInfo(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_uint_BSSoundInfo_BSTScatterTableHeapAllocator(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BSSoundInfo_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_BSSoundInfo(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSSoundInfo_BSTScatterTableHeapAllocator

// @f4 0x141aea2e0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_uint_SndCallbackEntry_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_SndCallbackEntry_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_SndCallbackEntry(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_uint_SndCallbackEntry_BSTScatterTableHeapAllocator(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_SndCallbackEntry_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_SndCallbackEntry(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_SndCallbackEntry_BSTScatterTableHeapAllocator

// @f4 0x141aea370  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BSAudioManager_4 {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSAudioManager(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_CategoryChangeCrossfade(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BSAudioManager_4(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BSAudioManager(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_CategoryChangeCrossfade(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BSAudioManager_4

// @f4 0x141aea400  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BSAudioManager_5 {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSAudioManager_2(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_SyncedSeekInfo(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BSAudioManager_5(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BSAudioManager_2(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_SyncedSeekInfo(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BSAudioManager_5

// @f4 0x141aea490  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BSAudioManager_6 {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSAudioManager_3(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_VolumeFadeDesc(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BSAudioManager_6(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BSAudioManager_3(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_VolumeFadeDesc(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BSAudioManager_6

// @f4 0x141aea520  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_NiPointer_BSAudioManager {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_NiPointer_NiAVObject_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_NiPointer_NiAVObject(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_NiPointer_BSAudioManager(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_NiPointer_NiAVObject_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_NiPointer_NiAVObject(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_NiPointer_BSAudioManager

// @f4 0x141aea5b0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSAudioManager_3 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSAudioManager_4(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSISoundCategory(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSAudioManager_3(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSAudioManager_4(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BSISoundCategory(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSAudioManager_3

// @f4 0x141aea640  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSISoundOutputModel_float_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSISoundOutputModel_float_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSISoundOutputModel_float(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSISoundOutputModel_float_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSISoundOutputModel_float_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BSISoundOutputModel_float(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSISoundOutputModel_float_BSTScatterTableHeapAllocator

// @f4 0x141aea6d0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_NiAVObject_BSISoundOutputModel_BSTScatterTableHeapAllocator {

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const void* key, uint32_t seed);

struct PointerTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    MapEntry* chainEnd;
    void* allocator;
    MapEntry* entries;

    bool BSTScatterTableKernel_SetAt_NiAVObject_BSISoundOutputModel_NoOpPreviousValueFunctor(MapEntry* storage, uint32_t hash, const void* const& key,
                       void* const& value, bool* inserted);
    void BSTScatterTableBase_Rehash_NiAVObject_BSISoundOutputModel();
    void BSTScatterTableBase_SetAtImpl_NiAVObject_BSISoundOutputModel_BSTScatterTableHeapAllocator(const void* const& key, void* const& value);
};

void PointerTable::BSTScatterTableBase_SetAtImpl_NiAVObject_BSISoundOutputModel_BSTScatterTableHeapAllocator(const void* const& aKey, void* const& aValue)
{
    uint32_t hashValue;
    BSCRC32_GenerateCRC_uint64(&hashValue, aKey, 0);
    const uint32_t hash = hashValue;

    bool functor;
    while (!BSTScatterTableKernel_SetAt_NiAVObject_BSISoundOutputModel_NoOpPreviousValueFunctor(entries, hash, aKey, aValue, &functor))
    {
        BSTScatterTableBase_Rehash_NiAVObject_BSISoundOutputModel();
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_NiAVObject_BSISoundOutputModel_BSTScatterTableHeapAllocator

// @f4 0x141aea760  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_NiAVObject_NiPoint3_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_NiAVObject_NiPoint3_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_NiAVObject_NiPoint3(HashMap* map);

void BSTScatterTableBase_SetAtImpl_NiAVObject_NiPoint3_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_NiAVObject_NiPoint3_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_NiAVObject_NiPoint3(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_NiAVObject_NiPoint3_BSTScatterTableHeapAllocator

// @f4 0x141aea7f0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSAudioManager_4 {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSAudioManager_5(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_BSISoundCategoryUtils(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BSAudioManager_4(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BSAudioManager_5(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_BSISoundCategoryUtils(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSAudioManager_4

// @f4 0x141aeabc0  bsaudio/BSSoundMessage.h:66
namespace ns_BSSoundMessage_SetSPData {
struct BSSoundMessage { char pad00[0x20]; layout::NiPointer_NiAVObject spData; };   // the members used here

struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_6e {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t NiObjectGarbage_Add(uint64_t);
class DispatchInterface_44 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void DeleteThis() = 0;
};

uint64_t BSSoundMessage_SetSPData(BSSoundMessage* self, layout::NiPointer_NiAVObject* arspIn)
{
    uint64_t outputValue1;
    NiAVObject* value151 = self->spData.m_pObject;
    if (!(value151 == 0)) {
        outputValue1 = reinterpret_cast<uint64_t>(value151);
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value151)->value);
        NiObjectGarbage_Add(reinterpret_cast<uintptr_t>(&outputValue1));
        const uint64_t value491 = outputValue1;
        if (!(value491 == 0)) {
            const uint32_t atomicValue591 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value491)->value));
            if (!(atomicValue591 != 0)) {
                const uint64_t value651 = *reinterpret_cast<const uint64_t*>(value491);
                reinterpret_cast<DispatchInterface_44*>(value491)->DeleteThis();
            }
        }
    }
    NiAVObject* value711 = self->spData.m_pObject;
    NiAVObject* value751 = arspIn->m_pObject;
    if (value711 == value751) {
        return reinterpret_cast<uint64_t>(value751);
    } else {
        if (!(value751 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value751)->value);
        }
        self->spData.m_pObject = value751;
        if (value711 == 0) {
            return reinterpret_cast<uint64_t>(value751);
        } else {
            const uint32_t atomicValue1011 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value711)->value));
            if (atomicValue1011 != 0) {
                return reinterpret_cast<uint64_t>(value751);
            } else {
                const uint64_t value1071 = *reinterpret_cast<const uint64_t*>(value711);
                const uint64_t callResult1101 = reinterpret_cast<DispatchInterface_6e*>(value711)->Invoke();
                return callResult1101;
            }
        }
    }
}
}   // namespace ns_BSSoundMessage_SetSPData

// @f4 0x141aeae10  bscore/BSTScatterTable.h:1617
namespace ns_BSTScatterTableDefaultKVStorage_SetValue_CategoryChangeCrossfade {
struct CategoryChangeCrossfade
{
    long uiRefCount;
};

struct Reference
{
    uint8_t unknown000[8];
    CategoryChangeCrossfade* Value;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

extern "C" long _InterlockedIncrement(long* addend);
extern "C" long _InterlockedDecrement(long* addend);

void MemoryManager_UpdateInitState(unsigned char* manager, int* state);
void MemoryManager_Deallocate(unsigned char* manager, void* object, int flags);

void BSTScatterTableDefaultKVStorage_SetValue_CategoryChangeCrossfade(Reference* reference, CategoryChangeCrossfade** aValue)
{
    CategoryChangeCrossfade* newObject = *aValue;
    CategoryChangeCrossfade* oldObject = reference->Value;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
            _InterlockedIncrement(&newObject->uiRefCount);
        reference->Value = newObject;
        if (oldObject != NULL)
        {
            if (_InterlockedDecrement(&oldObject->uiRefCount) == 0)
            {
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldObject, 0);
            }
        }
    }
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_SetValue_CategoryChangeCrossfade

// @f4 0x141aeaec0  bscore/BSTScatterTable.h:1617
namespace ns_BSTScatterTableDefaultKVStorage_SetValue_VolumeFadeDesc {
struct VolumeFadeDesc
{
    long uiRefCount;
};

struct Reference
{
    uint8_t unknown000[8];
    VolumeFadeDesc* Value;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

extern "C" long _InterlockedIncrement(long* addend);
extern "C" long _InterlockedDecrement(long* addend);

void MemoryManager_UpdateInitState(unsigned char* manager, int* state);
void MemoryManager_Deallocate(unsigned char* manager, void* object, int flags);

void BSTScatterTableDefaultKVStorage_SetValue_VolumeFadeDesc(Reference* reference, VolumeFadeDesc** aValue)
{
    VolumeFadeDesc* newObject = *aValue;
    VolumeFadeDesc* oldObject = reference->Value;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
            _InterlockedIncrement(&newObject->uiRefCount);
        reference->Value = newObject;
        if (oldObject != NULL)
        {
            if (_InterlockedDecrement(&oldObject->uiRefCount) == 0)
            {
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldObject, 0);
            }
        }
    }
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_SetValue_VolumeFadeDesc

// @f4 0x141aeafb0  bscore/BSTScatterTable.h:1617
namespace ns_BSTScatterTableDefaultKVStorage_SetValue_BSISoundCategoryUtils {
struct CategoryFadeDesc
{
    long uiRefCount;
};

struct Reference
{
    uint8_t unknown000[8];
    CategoryFadeDesc* Value;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

extern "C" long _InterlockedIncrement(long* addend);
extern "C" long _InterlockedDecrement(long* addend);

void MemoryManager_UpdateInitState(unsigned char* manager, int* state);
void MemoryManager_Deallocate(unsigned char* manager, void* object, int flags);

void BSTScatterTableDefaultKVStorage_SetValue_BSISoundCategoryUtils(Reference* reference, CategoryFadeDesc** aValue)
{
    CategoryFadeDesc* newObject = *aValue;
    CategoryFadeDesc* oldObject = reference->Value;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
            _InterlockedIncrement(&newObject->uiRefCount);
        reference->Value = newObject;
        if (oldObject != NULL)
        {
            if (_InterlockedDecrement(&oldObject->uiRefCount) == 0)
            {
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldObject, 0);
            }
        }
    }
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_SetValue_BSISoundCategoryUtils

// @f4 0x141aeb060  bscore/BSTScatterTable.h:79
namespace ns_BSTScatterTableEntry_SetValue_CategoryChangeCrossfade {
struct CategoryChangeCrossfade
{
    long uiRefCount;
};

struct Reference
{
    uint8_t unknown000[8];
    CategoryChangeCrossfade* Value;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

extern "C" long _InterlockedIncrement(long* addend);
extern "C" long _InterlockedDecrement(long* addend);

void MemoryManager_UpdateInitState(unsigned char* manager, int* state);
void MemoryManager_Deallocate(unsigned char* manager, void* object, int flags);

void BSTScatterTableEntry_SetValue_CategoryChangeCrossfade(Reference* reference, CategoryChangeCrossfade** aValue)
{
    CategoryChangeCrossfade* newObject = *aValue;
    CategoryChangeCrossfade* oldObject = reference->Value;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
            _InterlockedIncrement(&newObject->uiRefCount);
        reference->Value = newObject;
        if (oldObject != NULL)
        {
            if (_InterlockedDecrement(&oldObject->uiRefCount) == 0)
            {
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldObject, 0);
            }
        }
    }
}
}   // namespace ns_BSTScatterTableEntry_SetValue_CategoryChangeCrossfade

// @f4 0x141aeb110  bscore/BSTScatterTable.h:79
namespace ns_BSTScatterTableEntry_SetValue_VolumeFadeDesc {
struct VolumeFadeDesc
{
    long uiRefCount;
};

struct Reference
{
    uint8_t unknown000[8];
    VolumeFadeDesc* Value;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

extern "C" long _InterlockedIncrement(long* addend);
extern "C" long _InterlockedDecrement(long* addend);

void MemoryManager_UpdateInitState(unsigned char* manager, int* state);
void MemoryManager_Deallocate(unsigned char* manager, void* object, int flags);

void BSTScatterTableEntry_SetValue_VolumeFadeDesc(Reference* reference, VolumeFadeDesc** aValue)
{
    VolumeFadeDesc* newObject = *aValue;
    VolumeFadeDesc* oldObject = reference->Value;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
            _InterlockedIncrement(&newObject->uiRefCount);
        reference->Value = newObject;
        if (oldObject != NULL)
        {
            if (_InterlockedDecrement(&oldObject->uiRefCount) == 0)
            {
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldObject, 0);
            }
        }
    }
}
}   // namespace ns_BSTScatterTableEntry_SetValue_VolumeFadeDesc

// @f4 0x141aeb200  bscore/BSTScatterTable.h:79
namespace ns_BSTScatterTableEntry_SetValue_BSISoundCategoryUtils {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct CategoryFadeDesc
{
    long uiRefCount;
};

struct BufferReference
{
    CategoryFadeDesc* pPtr;
};

struct BufferBinding
{
    void* owner;
    BufferReference Value;

    void BSTScatterTableEntry_SetValue_BSISoundCategoryUtils(const BufferReference& newBuffer);
};

void BufferBinding::BSTScatterTableEntry_SetValue_BSISoundCategoryUtils(const BufferReference& aValue)
{
    CategoryFadeDesc* replacement = aValue.pPtr;
    CategoryFadeDesc* previous = Value.pPtr;
    if (replacement != previous)
    {
        if (replacement)
            _InterlockedIncrement(&replacement->uiRefCount);

        Value.pPtr = replacement;
        if (previous && _InterlockedDecrement(&previous->uiRefCount) == 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, previous, false);
        }
    }
}
}   // namespace ns_BSTScatterTableEntry_SetValue_BSISoundCategoryUtils

// @f4 0x141aeb2c0  bscore/bstbtree.h:883
struct Entry;

void BSTBTreePolicy_ShiftRight_BSGameSound(Entry** entries, uint32_t first, uint32_t last)
{
    const uint32_t count = last - first;
    if (count != 0)
    {
        const size_t index = first;
        const size_t bytes = count * sizeof(*entries);
        Entry** source = entries + index;
        memmove_s(source + 1, bytes, source, bytes);
        memmove_s(entries + (index + 8), bytes, entries + (index + 7), bytes);
    }
}

// @f4 0x141aeb330  bsaudio/BSAudioManager.cpp:1843
// An owned sub-object with a virtual getter and a flag word at +0xC.
struct Unk_Inner
{
	virtual void Unk00();
	virtual unsigned int GetStorageSize();
	int uiRefCount;
	unsigned int uiFlags;
};

struct Unk_Obj
{
	char pad00[0x68];
	Unk_Inner* spSource;
	char pad70[0x94 - 0x70];
	unsigned char flags94;
	char pad95[0xbe - 0x95];
	unsigned char ucPriority;
};

// True when obj is set, its sub-object (if flagged) does not exceed limit, bit 0x80 at +0x94 is clear and +0xBE is at most 0x80.
bool ShouldCache(Unk_Obj* apToCache, unsigned int auiMaxSize)
{
	if (apToCache) {
		Unk_Inner* inner = apToCache->spSource;
		if (!inner || !(inner->uiFlags & 0x3000000) || inner->GetStorageSize() <= auiMaxSize) {
			if (!(apToCache->flags94 & 0x80) && apToCache->ucPriority <= 0x80)
				return true;
		}
	}
	return false;
}

// @f4 0x141aeb390  bsaudio/BSAudioManager.cpp:1054
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* semaphore, long count, long* previous);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);

struct BSAudioManagerThread {
    char unk00[0x50];
    void* SuspendSema;        // 50
    void* SuspendedSema;        // 58
    char bExit;        // 60
    bool bSuspended;      // 61
    void Suspend();
};

// src: Windows import (ReleaseSemaphore, WaitForSingleObject); wakes the worker and waits until it signals done. Name unknown.
void BSAudioManagerThread::Suspend()
{
    bSuspended = true;
    ReleaseSemaphore(SuspendedSema, 1, 0);
    WaitForSingleObject(SuspendSema, 0xffffffff);
    bSuspended = false;
}

// @f4 0x141aeb410  bscore/bstevent.h:166
namespace ns_BSTEventSource_BSAudioUtil_MasterVolumeChangedEvent_UnregisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct BSTEventSource_BSAudioUtil_MasterVolumeChangedEvent
{
    BSSpinLock mLock;
    SinkArray sinks;
    SinkArray pPendingRegistersA;
    SinkArray pPendingUnregistersA;
    uint8_t cNotifying;
};

void BSTArray_RemoveFast_BSAudioUtil(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_BSAudioUtil_MasterVolumeChangedEvent_UnregisterSink(BSTEventSource_BSAudioUtil_MasterVolumeChangedEvent* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->mLock, 0);
    if (source->cNotifying > 0)
    {
        SinkArray* list = &source->pPendingUnregistersA;
        if (source->pPendingUnregistersA.Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(pSink);
        if (found != 0xFFFFFFFF)
            BSTArray_RemoveFast_BSAudioUtil(list, found, 1);
    }
    uint32_t index = source->pPendingRegistersA.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pPendingRegistersA.RemoveAt(index);
    source->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_BSAudioUtil_MasterVolumeChangedEvent_UnregisterSink

// @f4 0x141aeb6f0  bscore/BSTObjectArena.h:555
// src: PDB 1.10.155 name BSTObjectArena::begin; description (ours): constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_begin(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x80) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x80);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}

// @f4 0x141aeb760  bscore/BSTObjectArena.h:555
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_BSGameSound_BSTObjectArenaScrapAlloc_32_begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}

// @f4 0x142aeb2e0  bsaudio/BSAudioManager.cpp:724
extern uint32_t CacheSpinLock_uiLockCount;

void init_CacheSpinLock()
{
    CacheSpinLock_uiLockCount = 0;
}

// @f4 0x142aeb2f0  bsaudio/BSAudioManager.cpp:1005
namespace ns_init_CallBackMap {
void atexit_CallBackMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_CallBackMap()
{
    atexit_atonexit(atexit_CallBackMap);
}
}   // namespace ns_init_CallBackMap

// @f4 0x142aeb300  bsaudio/BSAudioManager.cpp:556
namespace ns_init_CategoryChangeCrossfadeM {
void atexit_CategoryChangeCrossfadeM();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_CategoryChangeCrossfadeM()
{
    atexit_atonexit(atexit_CategoryChangeCrossfadeM);
}
}   // namespace ns_init_CategoryChangeCrossfadeM

// @f4 0x142aeb310  bsaudio/BSAudioManager.cpp:514
namespace ns_init_CategoryFadeMap {
void atexit_CategoryFadeMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_CategoryFadeMap()
{
    atexit_atonexit(atexit_CategoryFadeMap);
}
}   // namespace ns_init_CategoryFadeMap

// @f4 0x142aeb320  bsaudio/BSAudioManager.cpp:664
namespace ns_init_DeferredMessages {
void atexit_DeferredMessages();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_DeferredMessages()
{
    atexit_atonexit(atexit_DeferredMessages);
}
}   // namespace ns_init_DeferredMessages

// @f4 0x142aeb330  bsaudio/BSAudioManager.cpp:1008
namespace ns_init_MasterVolumeChangedEventSource {
extern void *volatile MasterVolumeChangedEventSource;
extern volatile uint32_t MasterVolumeChangedEventSource_mLock_uiLockCount;
extern char MasterVolumeChangedEventSource_pSinksA_pBuffer;
extern char MasterVolumeChangedEventSource_pSinksA_iSize;
extern char MasterVolumeChangedEventSource_pPendingRegistersA_pBuffer;
extern char MasterVolumeChangedEventSource_pPendingRegistersA_iSize;
extern char MasterVolumeChangedEventSource_pPendingUnregistersA_pBuffer;
extern char MasterVolumeChangedEventSource_pPendingUnregistersA_iSize;
extern bool MasterVolumeChangedEventSource_cNotifying;
extern char atexit_MasterVolumeChangedEventSource;

void BSTArrayHeapAllocator_ctor(void *object);
void BSTArrayBase_ctor(void *object);
void atexit_atonexit(void *object);

// src: reasoned name: initializes a group of global engine objects.
void init_MasterVolumeChangedEventSource() {
  MasterVolumeChangedEventSource_mLock_uiLockCount = 0;
  (void)MasterVolumeChangedEventSource;
  BSTArrayHeapAllocator_ctor(&MasterVolumeChangedEventSource_pSinksA_pBuffer);
  BSTArrayBase_ctor(&MasterVolumeChangedEventSource_pSinksA_iSize);
  BSTArrayHeapAllocator_ctor(&MasterVolumeChangedEventSource_pPendingRegistersA_pBuffer);
  BSTArrayBase_ctor(&MasterVolumeChangedEventSource_pPendingRegistersA_iSize);
  BSTArrayHeapAllocator_ctor(&MasterVolumeChangedEventSource_pPendingUnregistersA_pBuffer);
  BSTArrayBase_ctor(&MasterVolumeChangedEventSource_pPendingUnregistersA_iSize);
  MasterVolumeChangedEventSource_cNotifying = false;
  atexit_atonexit(&atexit_MasterVolumeChangedEventSource);
}
}   // namespace ns_init_MasterVolumeChangedEventSource

// @f4 0x142aeb3b0  bsaudio/BSAudioManager.cpp:723
extern uint32_t MessageSpinLock_uiLockCount;

void init_MessageSpinLock()
{
    MessageSpinLock_uiLockCount = 0;
}

// @f4 0x142aeb3c0  bsaudio/BSAudioManager.cpp:726
namespace ns_init_MultisoundMapRWLock {
extern unsigned char MultisoundMapRWLock[];
void BSReadWriteLock_ctor(void*);

void init_MultisoundMapRWLock()
{
    BSReadWriteLock_ctor(MultisoundMapRWLock);
}
}   // namespace ns_init_MultisoundMapRWLock

// @f4 0x142aeb3d0  bsaudio/BSAudioManager.cpp:194
namespace ns_init_NullAudioPlatform {
extern unsigned char BSNullImplAudio_vftable[];
extern void* NullAudioPlatform;
void BSAudio_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_NullAudioPlatform();

void init_NullAudioPlatform()
{
    BSAudio_ctor(&NullAudioPlatform);
    NullAudioPlatform = BSNullImplAudio_vftable;
    atexit_atonexit(atexit_NullAudioPlatform);
}
}   // namespace ns_init_NullAudioPlatform

// @f4 0x142aeb400  bsaudio/BSAudioManager.cpp:737
namespace ns_init_NullMessageC {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NullMessageC;
extern float NiPoint3_ZERO_z;
extern float NullMessageC_vector3_1;
extern float NullMessageC_vector3_2;
void atexit_NullMessageC();
void atexit_atonexit(void*);

void init_NullMessageC()
{
	float v0 = NiPoint3_ZERO_y;
	NullMessageC = NiPoint3_ZERO;
	float v1 = NiPoint3_ZERO_z;
	NullMessageC_vector3_1 = v0;
	NullMessageC_vector3_2 = v1;
	atexit_atonexit(atexit_NullMessageC);
}
}   // namespace ns_init_NullMessageC

// @f4 0x142aeb440  bsaudio/BSAudioManager.cpp:725
extern uint32_t OutputOverrideLock_uiLockCount;

void init_OutputOverrideLock()
{
    OutputOverrideLock_uiLockCount = 0;
}

// @f4 0x142aeb450  bsaudio/BSAudioManager.cpp:756
namespace ns_init_PendingIOA {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern unsigned char PendingIOA[];
extern unsigned char PendingIOA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayBase_InitialReserve(void*, void*, int, int);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_PendingIOA();

void init_PendingIOA()
{
    BSTArrayHeapAllocator_ctor(PendingIOA);
    BSTArrayBase_ctor(PendingIOA_iSize);
    {
        StackObj20 tmp;
        tmp.m0 = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        tmp.m8 = PendingIOA;
        BSTArrayBase_InitialReserve(PendingIOA_iSize, &tmp, 0x40 - 0x30, 0x40);
    }
    atexit_atonexit(atexit_PendingIOA);
}
}   // namespace ns_init_PendingIOA

// @f4 0x142aeb4b0  bsaudio/BSAudioManager.cpp:722
namespace ns_init_StateMapRWLock {
extern unsigned char StateMapRWLock[];
void BSReadWriteLock_ctor(void*);

void init_StateMapRWLock()
{
    BSReadWriteLock_ctor(StateMapRWLock);
}
}   // namespace ns_init_StateMapRWLock

// @f4 0x142aeb4c0  bsaudio/BSAudioManager.cpp:574
namespace ns_init_SyncedSeeksM {
void atexit_SyncedSeeksM();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_SyncedSeeksM()
{
    atexit_atonexit(atexit_SyncedSeeksM);
}
}   // namespace ns_init_SyncedSeeksM

// @f4 0x142aeb4d0  bsaudio/BSAudioManager.cpp:410
void atexit_VolumeFadeMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_VolumeFadeMap()
{
    atexit_atonexit(atexit_VolumeFadeMap);
}

// @f4 0x142bfcb50
namespace ns_atexit_CallBackMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CallBackMap_at_8;
void BSTScatterTableBase_dtor_SndCallbackEntry(void *object);

void atexit_CallBackMap() { BSTScatterTableBase_dtor_SndCallbackEntry(&CallBackMap_at_8); }
}   // namespace ns_atexit_CallBackMap

// @f4 0x142bfcb60
namespace ns_atexit_CategoryChangeCrossfadeM {
extern unsigned char CategoryChangeCrossfadeM_at_8[];
void BSTScatterTableBase_KillTable_CategoryChangeCrossfade(void*, void (*)(), unsigned char);
void BSTScatterTableKernel_dtor_CategoryChangeCrossfade(void*);
void BSTScatterTableKernel_NoOpFunctor_CategoryChangeCrossfade();

void atexit_CategoryChangeCrossfadeM()
{
    BSTScatterTableBase_KillTable_CategoryChangeCrossfade(CategoryChangeCrossfadeM_at_8, BSTScatterTableKernel_NoOpFunctor_CategoryChangeCrossfade, 1);
    BSTScatterTableKernel_dtor_CategoryChangeCrossfade(CategoryChangeCrossfadeM_at_8);
}
}   // namespace ns_atexit_CategoryChangeCrossfadeM

// @f4 0x142bfcb90
namespace ns_atexit_CategoryFadeMap {
extern unsigned char CategoryFadeMap_at_8[];
void BSTScatterTableBase_KillTable_BSISoundCategory(void*, void (*)(), unsigned char);
void BSTScatterTableKernel_dtor_BSISoundCategory(void*);
void BSTScatterTableKernel_NoOpFunctor_BSISoundCategory();

void atexit_CategoryFadeMap()
{
    BSTScatterTableBase_KillTable_BSISoundCategory(CategoryFadeMap_at_8, BSTScatterTableKernel_NoOpFunctor_BSISoundCategory, 1);
    BSTScatterTableKernel_dtor_BSISoundCategory(CategoryFadeMap_at_8);
}
}   // namespace ns_atexit_CategoryFadeMap

// @f4 0x142bfcbc0
namespace ns_atexit_DeferredMessages {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DeferredMessages;
void SoundMessageList_dtor(void *object);

void atexit_DeferredMessages() { SoundMessageList_dtor(&DeferredMessages); }
}   // namespace ns_atexit_DeferredMessages

// @f4 0x142bfcbd0
namespace ns_atexit_MasterVolumeChangedEventSource {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MasterVolumeChangedEventSource;
void BSTEventSource_BSAudioUtil_MasterVolumeChangedEvent_dtor(void *object);

void atexit_MasterVolumeChangedEventSource() { BSTEventSource_BSAudioUtil_MasterVolumeChangedEvent_dtor(&MasterVolumeChangedEventSource); }
}   // namespace ns_atexit_MasterVolumeChangedEventSource

// @f4 0x142bfcbe0
namespace ns_atexit_NullAudioPlatform {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char NullAudioPlatform;
void BSAudio_dtor(void *object);

void atexit_NullAudioPlatform() { BSAudio_dtor(&NullAudioPlatform); }
}   // namespace ns_atexit_NullAudioPlatform

// @f4 0x142bfcc80
namespace ns_atexit_PendingIOA {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PendingIOA;
void BSTArray_PendingAudioIO_BSTArrayHeapAllocator_dtor(void *object);

void atexit_PendingIOA() { BSTArray_PendingAudioIO_BSTArrayHeapAllocator_dtor(&PendingIOA); }
}   // namespace ns_atexit_PendingIOA

// @f4 0x142bfcc90
namespace ns_atexit_SyncedSeeksM {
extern unsigned char SyncedSeeksM_at_8[];
void BSTScatterTableBase_KillTable_SyncedSeekInfo(void*, void (*)(), unsigned char);
void BSTScatterTableKernel_dtor_SyncedSeekInfo(void*);
void BSTScatterTableKernel_NoOpFunctor_SyncedSeekInfo();

void atexit_SyncedSeeksM()
{
    BSTScatterTableBase_KillTable_SyncedSeekInfo(SyncedSeeksM_at_8, BSTScatterTableKernel_NoOpFunctor_SyncedSeekInfo, 1);
    BSTScatterTableKernel_dtor_SyncedSeekInfo(SyncedSeeksM_at_8);
}
}   // namespace ns_atexit_SyncedSeeksM

// @f4 0x142bfccc0
namespace ns_atexit_VolumeFadeMap {
extern unsigned char VolumeFadeMap_at_8[];
void BSTScatterTableBase_KillTable_VolumeFadeDesc(void*, void (*)(), unsigned char);
void BSTScatterTableKernel_dtor_VolumeFadeDesc(void*);
void BSTScatterTableKernel_NoOpFunctor_VolumeFadeDesc();

void atexit_VolumeFadeMap()
{
    BSTScatterTableBase_KillTable_VolumeFadeDesc(VolumeFadeMap_at_8, BSTScatterTableKernel_NoOpFunctor_VolumeFadeDesc, 1);
    BSTScatterTableKernel_dtor_VolumeFadeDesc(VolumeFadeMap_at_8);
}
}   // namespace ns_atexit_VolumeFadeMap

// @f4 0x142bfccf0
namespace ns_atexit_BSTSingletonImplicit_instance_BSAudio {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char instance_at_8_BSAudioManager;
void BSTScatterTableBase_dtor_BSAudio(void *object);

void atexit_BSTSingletonImplicit_instance_BSAudio() { BSTScatterTableBase_dtor_BSAudio(&instance_at_8_BSAudioManager); }
}   // namespace ns_atexit_BSTSingletonImplicit_instance_BSAudio
