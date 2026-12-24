// Functions of shared/fileio/TESDataHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "Setting.h"
#include "TESForm.h"
#include "BSTArray_inst.h"
#include <string.h>
#include <new>
#include "MemoryManager.h"
#include <stdlib.h>
#include <functional>
#include <type_traits>
#include <intrin.h>
#include "BSSimpleList.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <cstdint>

// @f4 0x14010e140
namespace ns_TESDataHandler_ctor {
struct TESDataHandler;
struct Object2;

struct TESDataHandler
{
    BSSpinLock mLock0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    unsigned char m20; // +0x20
    uint8_t pad21[0xf];
    unsigned char m30; // +0x30
    uint8_t pad31[0x7];
    unsigned char m38; // +0x38
    uint8_t pad39[0xf];
    unsigned char m48; // +0x48
    uint8_t pad49[0x7];
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    unsigned char m58; // +0x58
    uint8_t pad59[0xf];
    unsigned char m68; // +0x68
    uint8_t pad69[0xee7];
    void* pRegionList; // +0xf50
    void* mf58; // +0xf58
    void* mf60; // +0xf60
    int mf68; // +0xf68
    int mf6c; // +0xf6c
    void* mf70; // +0xf70
    void* mf78; // +0xf78
    int mf80; // +0xf80
    int mf84; // +0xf84
    void* mf88; // +0xf88
    void* mf90; // +0xf90
    int mf98; // +0xf98
    uint8_t padf9c[0x4];
    unsigned int iNextID; // +0xfa0
    uint8_t padfa4[0x4];
    void* pActiveFile; // +0xfa8
    void* mfb0; // +0xfb0
    void* mfb8; // +0xfb8
    unsigned char mfc0; // +0xfc0
    uint8_t padfc1[0xf];
    unsigned char mfd0; // +0xfd0
    uint8_t padfd1[0x7];
    unsigned char mfd8; // +0xfd8
    uint8_t padfd9[0xf];
    unsigned char mfe8; // +0xfe8
    uint8_t padfe9[0x7];
    unsigned char mff0; // +0xff0
    uint8_t padff1[0x17];
    unsigned char m1008; // +0x1008
    unsigned char m1009; // +0x1009
    unsigned char m100a; // +0x100a
    unsigned char m100b; // +0x100b
    unsigned char m100c; // +0x100c
    unsigned char m100d; // +0x100d
    unsigned char m100e; // +0x100e
    unsigned char m100f; // +0x100f
    unsigned char m1010; // +0x1010
    unsigned char m1011; // +0x1011
    unsigned char m1012; // +0x1012
    uint8_t pad1013[0x5];
    void* pRegionDataManager; // +0x1018
    TESDataHandler();
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

struct StackObj30
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern __declspec(thread) int etMemContextS_2;
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern unsigned char NiTPrimitiveArray_TESObjectCELL_vftable[];
extern unsigned char NiTPrimitiveArray_BGSAddonNode_vftable[];
extern unsigned char RegistryClearListener[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_17;
extern void* pCameraPathManager;
void* TESRegionDataManager_ctor(void*);
void* TESRegionList_ctor(void*, unsigned char);
void* BGSCameraPathManager_ctor(void*);
void* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_ctor(void*);
void* BSTArrayBase_SetAllocSize(void*, void*, int, int, int);
void* BSTArrayHeapAllocator_ctor(void*);
void* BSResource_RegisterClearArchiveRegistryEventSink(void*);

struct TLSContextScope0
{
    int old;
    TLSContextScope0(int context) : old(etMemContextS_2) { etMemContextS_2 = context; }
    ~TLSContextScope0() { etMemContextS_2 = old; }
};

inline void StoreGroup0(uint8_t* p, void* a0)
{
    *(int*)(p + 0x10) = 0;
    *(int*)(p + 0x14) = 0x10000;
    *(void**)(p + 0x8) = 0;
    *(void**)(p + 0x0) = a0;
}

TESDataHandler::TESDataHandler()
{
    StackObj30 tmp;
    mLock0.owningThread = 0;
    mLock0.lockCount = 0;
    mLock0;
    BSTArrayHeapAllocator_ctor(&this->m8);
    BSTArrayBase_ctor(&this->m18);
    BSTArrayHeapAllocator_ctor(&this->m20);
    BSTArrayBase_ctor(&this->m30);
    BSTArrayHeapAllocator_ctor(&this->m38);
    BSTArrayBase_ctor(&this->m48);
    unsigned char* singletonPtr = &this->m58;
    (&this->m50)[0] = 0;
    if (singletonPtr != 0)
    {
        (&BSTSingletonSDMBase_pinstanceS_17)[0] = (void*)((uint8_t*)singletonPtr - 0x58);
    }
    else
    {
        (&BSTSingletonSDMBase_pinstanceS_17)[0] = 0;
    }
    void* cur = &this->m68;
    int cur2 = 0x9e;
    do
    {
        BSTArrayHeapAllocator_ctor(cur);
        BSTArrayBase_ctor((uint8_t*)cur + 0x10);
        cur = (uint8_t*)cur + 0x18;
        cur2 = cur2 - 1;
    } while ((cur2) >= 0);
    StoreGroup0((uint8_t*)this + 0xf58, NiTPrimitiveArray_TESObjectCELL_vftable);
    StoreGroup0((uint8_t*)this + 0xf70, NiTPrimitiveArray_BGSAddonNode_vftable);
    this->mf98 = 0;
    this->mf88 = 0;
    this->mf90 = 0;
    this->mfb0 = 0;
    this->mfb8 = 0;
    BSTArrayHeapAllocator_ctor(&this->mfc0);
    BSTArrayBase_ctor(&this->mfd0);
    BSTArrayHeapAllocator_ctor(&this->mfd8);
    BSTArrayBase_ctor(&this->mfe8);
    BSTArrayHeapAllocator_ctor(&this->mff0);
    Object2* sub = (Object2*)&this->mff0;
    BSTArrayBase_ctor(&sub->m10);
    TLSContextScope0 value19(0x56);
    this->iNextID = 0x800;
    this->pActiveFile = 0;
    this->m1008 = 0;
    this->m1009 = 0;
    this->m100a = 0;
    this->m100b = 0;
    this->m100c = 0;
    this->m100d = 0;
    this->m100e = 1;
    this->m1011 = 0;
    this->m1012 = 0;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result16 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x20, 0, 0);
    void* value23;
    if (result16 != 0)
    {
        void* result17 = TESRegionList_ctor(result16, 1);
        value23 = result17;
    }
    else
    {
        value23 = 0;
    }
    this->pRegionList = value23;
    *(unsigned short*)((uint8_t*)this + 0xf6e) = 100;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result19 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x10, 0, 0);
    void* value27;
    if (result19 != 0)
    {
        void* result20 = TESRegionDataManager_ctor(result19);
        value27 = result20;
    }
    else
    {
        value27 = 0;
    }
    this->pRegionDataManager = value27;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result22 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x40, 0, 0);
    if (result22 != 0)
    {
        void* result23 = BGSCameraPathManager_ctor(result22);
        pCameraPathManager = result23;
    }
    else
    {
        pCameraPathManager = 0;
    }
    this->m100f = 0;
    int value32 = sub->m8;
    tmp.m0 = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    tmp.m8 = sub;
    BSTArrayBase_SetAllocSize(&sub->m10, &tmp, value32, 0x400, 4);
    BSResource_RegisterClearArchiveRegistryEventSink(RegistryClearListener);
}
}   // namespace ns_TESDataHandler_ctor

// @f4 0x14010e450
namespace ns_TESDataHandler_dtor {
void BSTArrayBase_dtor(BSTArrayBase* apBase);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);
void BSResource_UnregisterClearArchiveRegistryEventSink(void* apSink);
void NiFree(void* apMemory);

class MemoryManager {
public:
    void Deallocate(void* apMemory, bool abAligned);
    static MemoryManager& GetSingleton();
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

extern __declspec(thread) uint32_t etMemContextS_2;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }

    uint32_t uiPrevious;
};

struct BSTArrayHeapAllocatorPart : BSTArrayHeapAllocator {
    ~BSTArrayHeapAllocatorPart() { BSTArrayHeapAllocator_dtor(this); }
};

struct BSTArrayBasePart : BSTArrayBase {
    ~BSTArrayBasePart() { BSTArrayBase_dtor(this); }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public BSTArrayHeapAllocatorPart, public BSTArrayBasePart {
public:
    ~BSTArray()
    {
        if (this->data) {
            Deallocate();
            size = 0;
        }
    }
};

template <class T>
class BSSimpleList {
public:
    ~BSSimpleList();

    T m_item;
    BSSimpleList<T>* m_pkNext;
};

template <class T>
class NiTMallocInterface {
public:
    static void Deallocate(T* apMemory) { NiFree(apMemory); }
};

template <class T, class Allocator>
class NiTArray {
public:
    virtual ~NiTArray() { Allocator::Deallocate(m_pBase); }

    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> > {
};

template <class T>
class NiTListItem;

template <class T>
class DFALL;

template <class Allocator, class T>
class NiTPointerListBase {
public:
    ~NiTPointerListBase() { RemoveAll(); }
    void RemoveAll();

    void* m_pkHead;
    void* m_pkTail;
    uint32_t m_uiCount;
};

template <class T>
class NiTList : public NiTPointerListBase<DFALL<NiTListItem<T> >, T> {
};

class TESForm;
class TESFile {
public:
    static void DeleteFileList(BSSimpleList<TESFile*>* apList);
};

class TESFileCollection {
public:
    ~TESFileCollection();

    char pad00[0x30];
};

class TESObjectCELL;
class BGSAddonNode;
class TESObjectList;

class TESRegionList {
public:
    virtual ~TESRegionList();
};

class TESRegionDataManager {
public:
    virtual ~TESRegionDataManager();
};

class BGSCameraPathManager {
public:
    ~BGSCameraPathManager();

    static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }
};

extern BGSCameraPathManager* pCameraPathManager;

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle;

class TESObjectREFR;

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    uint32_t uiHandle;
};

struct BSTScatterTableDefaultKVStorage;
template <class Key> struct BSTScatterTableDefaultHashPolicy;
template <class Key, class Value, class Storage> struct BSTScatterTableEntry;
template <class Entry> class BSTScatterTableScrapAllocator;
template <class Key, class Value, class Storage, class Hash, class Allocator, uint32_t N> struct BSTScatterTableTraits;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
typedef BSTScatterTableTraits<ObjectRefHandle, const char*, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<ObjectRefHandle>,
    BSTScatterTableScrapAllocator<BSTScatterTableEntry<ObjectRefHandle, const char*, BSTScatterTableDefaultKVStorage> >, 8> RefNameTraits;

template <class Traits>
class BSTScatterTableKernel {
public:
    struct Entry {
        ObjectRefHandle key;
        const char* value;
        Entry* pNext;
    };

    static void NoOpFunctor(const ObjectRefHandle& arKey, const char* const& arValue);

    __forceinline void Clear()
    {
        if (pEntries) {
            Entry* pEntry = pEntries;
            uint32_t uiCount = uiSize;
            while (uiCount) {
                --uiCount;
                if (pEntry->pNext) {
                    NoOpFunctor(pEntry->key, pEntry->value);
                    pEntry->pNext = 0;
                }
                ++pEntry;
            }
        } else {
            uiSize = 0;
        }
        uiFree = uiSize;
        uiLastFree = uiSize;
    }

    uint64_t uiPad00;
    uint32_t uiPad08;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Entry* pSentinel;
    void* pAllocator;
    Entry* pEntries;
};

extern BSTScatterTableKernel<RefNameTraits>* TESForm_pAllForms;
extern char RegistryClearListener[];

struct BGSHotloadCompletedEvent;

template <class Event>
class BSTEventSource {
public:
    ~BSTEventSource();

    char pad00[0x58];
};

class TESDataHandler;
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_17;

struct BSTSingletonSDMOpStaticBuffer;

template <class T, class Policy>
class BSTSingletonSDM {
public:
    ~BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_17 = 0; }

    char pad00[0x8];
};

class TESDataHandler : public BSTEventSource<BGSHotloadCompletedEvent>, public BSTSingletonSDM<TESDataHandler, BSTSingletonSDMOpStaticBuffer> {
public:
    ~TESDataHandler();
    void CloseAllRegisteredArchives();

    TESObjectList* pObjectList;
    BSTArray<TESForm*> pFormArrayA[159];
    TESRegionList* pRegionList;
    NiTPrimitiveArray<TESObjectCELL*> arrayInteriorCells;
    NiTPrimitiveArray<BGSAddonNode*> arrayAddonNodes;
    NiTList<TESForm*> listBadForms;
    unsigned int iNextID;
    TESFile* pActiveFile;
    BSSimpleList<TESFile*> listFiles;
    TESFileCollection CompiledFileCollection;
    BSTArray<unsigned int> ReleasedFormIDArray;
    bool bMasterSave;
    bool bBlockSave;
    bool bSaveLoadGame;
    bool bAutoSaving;
    bool bExportingPlugin;
    bool bClearingData;
    bool bHasDesiredFiles;
    bool bCheckingModels;
    bool bLoadingFiles;
    bool bDontRemoveIDs;
    unsigned char ucGameSettingsLoadState;
    TESRegionDataManager* pRegionDataManager;
};

// src: PC_PDB_2019 0x14010e450
TESDataHandler::~TESDataHandler()
{
    MemoryContextScope kScope(0x56);
    BSResource_UnregisterClearArchiveRegistryEventSink(RegistryClearListener);
    {
        MemoryContextScope kFileScope(0x56);
        TESFile::DeleteFileList(&listFiles);
    }
    CloseAllRegisteredArchives();
    if (pRegionList)
        delete pRegionList;
    if (pRegionDataManager)
        delete pRegionDataManager;
    delete pCameraPathManager;
    pCameraPathManager = 0;
    if (TESForm_pAllForms)
        TESForm_pAllForms->Clear();
}
}   // namespace ns_TESDataHandler_dtor

// @f4 0x14010ec30
namespace ns_TESDataHandler_ReleaseForm {
// src: PC_PDB_2019 0x14010ec30

// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~ScopedMemoryContext() { etMemContextS_2 = uiPrevious; }

private:
    uint32_t uiPrevious;
};

template <class T, class Alloc, class Key>
bool RemoveFirstEqual(BSTArray<T, Alloc>& aArray, const Key& aKey);

// src: PC_PDB_2019 (class names); reasoned layout
template <class T>
class NiTMallocInterface {};

template <class T, class Alloc>
class NiTArray {
public:
    virtual ~NiTArray();

    void SetAt(unsigned int uiIndex, const T& element);
    void Compact();

    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

class TESWorldSpace;
class TESTopic;

// src: PC_PDB_2019 (class names)
class EffectSetting : public TESForm {};
class BGSAddonNode : public TESForm {};

// src: PC_PDB_2019 (class name); reasoned layout
class TESObjectCELL : public TESForm {
public:
    uint8_t unk20[0x40 - 0x20];
    uint8_t cCellFlags;
    uint8_t unk41[0xc8 - 0x41];
    TESWorldSpace* pWorldSpace;
};

// src: PC_PDB_2019 (class and member names)
class TESWorldSpace : public TESForm {
public:
    void ReleaseCell(TESObjectCELL* apCell);
};

// src: PC_PDB_2019 (class and member names); reasoned layout
class TESTopicInfo : public TESForm {
public:
    void RemoveInfoFromTopic(TESTopic* apTopic);

    TESTopic* pParentTopic;
};

// src: PC_PDB_2019 (class and member names)
class EffectSettingCollection {
public:
    static void RemoveEffect(EffectSetting* apEffect);
};

// src: PC_PDB_2019 (class and member names); reasoned layout
class TESDataHandler {
public:
    void ReleaseForm(TESForm* apForm);
    void RemoveAddonNode(BGSAddonNode* apAddonNode);

    uint8_t unk00[0x68];
    BSTArray<TESForm*, BSTArrayHeapAllocator> pFormArray[0x9f];
    uint8_t unkF50[0xf58 - (0x68 + 0x9f * 0x18)];
    NiTArray<TESObjectCELL*, NiTMallocInterface<TESObjectCELL*>> kInteriorCells;
};

// src: PC_PDB_2019 0x14010ec30
void TESDataHandler::ReleaseForm(TESForm* apForm)
{
    if (!apForm) {
        return;
    }

    ScopedMemoryContext kContext(0x62);
    TESForm* const pForm = apForm;
    bool bRemoveFromArray = true;

    switch (pForm->cFormType) {
    case 0x3f:
    {
        ScopedMemoryContext kCellContext(0x67);
        TESObjectCELL* pCell = dynamic_cast<TESObjectCELL*>(pForm);
        if (pCell) {
            if (pCell->cCellFlags & 1) {
                for (int i = 0; i < kInteriorCells.m_usSize; ++i) {
                    if (kInteriorCells.m_pBase[i] == pCell) {
                        apForm = nullptr;
                        kInteriorCells.SetAt(i, reinterpret_cast<TESObjectCELL* const&>(apForm));
                        kInteriorCells.Compact();
                        break;
                    }
                }
            } else if (pCell->pWorldSpace) {
                pCell->pWorldSpace->ReleaseCell(pCell);
            }
        }
        bRemoveFromArray = false;
        break;
    }
    case 0x4a:
    {
        ScopedMemoryContext kWorldContext(0x67);
        RemoveFirstEqual(pFormArray[0x4a], apForm);
        bRemoveFromArray = false;
        break;
    }
    case 0x4f:
    {
        TESTopicInfo* pInfo = dynamic_cast<TESTopicInfo*>(pForm);
        if (pInfo && pInfo->pParentTopic) {
            pInfo->RemoveInfoFromTopic(pInfo->pParentTopic);
        }
        bRemoveFromArray = false;
        break;
    }
    case 0x15:
        EffectSettingCollection::RemoveEffect(static_cast<EffectSetting*>(pForm));
        break;
    case 0x61:
        RemoveAddonNode(dynamic_cast<BGSAddonNode*>(pForm));
        break;
    case 0x40:
    case 0x4b:
    case 0x4c:
    case 0x51:
    case 0x64:
        bRemoveFromArray = false;
        break;
    default:
        break;
    }

    if (bRemoveFromArray) {
        RemoveFirstEqual(pFormArray[pForm->cFormType], apForm);
    }
}
}   // namespace ns_TESDataHandler_ReleaseForm

// @f4 0x14010f010
namespace ns_TESDataHandler_GenerateDefaultObjects {
class TESForm;
struct FormDispatch {
    void *baseSlots[41];
    void (*initialize)(TESForm *, bool);
    void *formSlots[17];
    bool (*setEditorID)(TESForm *, const char *);
    void *idSlots[5];
    void (*setFormID)(TESForm *, uint32_t, bool);
};
class TESForm {
  public:
    virtual ~TESForm();
    void *sourceFiles;
    uint32_t flags, id;
    uint16_t revision;
    uint8_t formType;
    FormDispatch *dispatch() { return *reinterpret_cast<FormDispatch **>(this); }
    void SetID(uint32_t id) { dispatch()->setFormID(this, id, true); }
    void SetEditorID(const char *name) { dispatch()->setEditorID(this, name); }
    void Initialize() { dispatch()->initialize(this, false); }
};
struct Model;
struct ModelDispatch {
    void *baseSlots[7];
    const char *(*getPath)(Model *);
    void (*setPath)(Model *, const char *);
};
struct Model {
    ModelDispatch *methods;
    const char *Path() { return methods->getPath(this); }
    void Set(const char *path) { methods->setPath(this, path); }
};
template <class T> struct FormArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
    T *data() const { return static_cast<T *>(heap.data); }
    T *begin() const { return base.size == 0 ? 0 : data(); }
    T *end() const { return base.size == 0 ? 0 : data() + base.size; }
    uint32_t IndexOf(const T& value) const {
        uint32_t found = ~0u;
        for (uint32_t i = 0; i < base.size && found == ~0u; ++i)
            if (data()[i] == value) found = i;
        return found;
    }
};
static_assert(sizeof(TESForm) == 0x20, "Form layout");
struct DataHandler {
    uint8_t formLists[0x758];
    FormArray<TESForm *> worlds;
};
struct NamedFormTable {
    uint8_t metadata[0x20];
    void *entries;
};
struct NamedFormMap {
    void *dispatch;
    NamedFormTable table;
};
struct StoryTree {
    void *state[2];
    TESForm *root;
};
extern __declspec(thread) int32_t etMemContextS_2;
struct AllocationContext {
    int32_t previous;
    void Enter() {
        previous = etMemContextS_2;
        etMemContextS_2 = 98;
    }
    void Leave() { etMemContextS_2 = previous; }
};
extern uint8_t MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void *, int32_t *);
void *MemoryManager_Allocate(void *, size_t, uint32_t, bool);
inline void *Allocate(size_t size) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}
TESForm *TESForm_GetFormByNumericID(uint32_t);
void TESDataHandler_AddFormToDataHandler(DataHandler *, TESForm *);
void *BSTSingletonImplicit_ActorValue_QInstance();
void ActorValue_RegisterActorValues(void *);
void ActorValue_AddHardcodedActorValuesToDataHandler();
extern void *pCameraPathManager;
void BGSCameraPathManager_CreateDefaultPath(void *);
void BGSLocalizedString_SetString(void *, const char *);
void BSTArray_TESForm_BSTArrayHeapAllocator_Insert_TESWorldSpace(FormArray<TESForm *> *, uint32_t, TESForm *);
void BSTArray_TESForm_BSTArrayHeapAllocator_Remove(FormArray<TESForm *> *, uint32_t, uint32_t);
extern uint8_t TESForm_AllFormsEditorIDMapLock;
extern NamedFormMap *TESForm_pAllFormsByEditorID;
void BSReadWriteLock_LockForWrite(void *);
void BSReadWriteLock_UnlockWrite(void *);
void TESForm_AllFormsByEditorID_SetAt(NamedFormMap *, const char *, TESForm *);
extern void *pPlayer_2;
void PlayerCharacter_CreateJunkContainer(void *);
void *Sky_GetInstance();
void Sky_SetCurrentClimate(void *, unsigned, bool);
void TESWeather_MakeDefault(TESForm *);
void TESClimate_MakeDefault(TESForm *);
void TESImageSpace_MakeDefaultExterior(TESForm *);
void TESImageSpace_MakeDefaultInterior(TESForm *);
void TESImageSpaceModifier_SetupDefaultInterpolators(TESForm *);
void TESImageSpaceModifier_MakeDefaultGetHit(TESForm *);
void BGSImpactDataSet_CreateDefaultImpactDataSet();
void BGSBodyPartData_GenerateDefaultBodyPartData();
void BGSTextureSet_CreateNullTextureSet();
void BGSEncounterZone_CreateNoZone();
const char **BSFixedString_ctor_char(const char **, const char *);
void BSFixedString_dtor(const char **);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t *, const char *, unsigned);
bool BSTScatterTableKernel_SetAt_TESDataHandler_3(void *, void *, uint32_t, const char **, TESForm **, bool *);
void BSTScatterTableBase_Rehash_TESDataHandler_3(void *);
void TESCondition_ctor(void *);
void BGSStoryManagerNodeBase_InitializeData(TESForm *);
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
void BSTArrayBase_ctor(BSTArrayBase *);
void EffectSettingCollection_CreateDefaultEffects();
struct Initializer {
    void **methods;
    void Initialize() { reinterpret_cast<void (*)(Initializer *)>(methods[7])(this); }
};
Initializer *BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
Initializer *BSTSingletonImplicit_NavMeshObstacleCoverManager_QInstance();
Initializer *BSTSingletonImplicit_BGSObjectVisibilityManager_QInstance();
extern StoryTree *BSTSingletonSDMBase_pinstanceS_43;
extern FormArray<TESForm *> *BGSDefaultObject_pAllObjectsA;
extern DataHandler *BSTSingletonSDMBase_pinstanceS_17;
class BGSExplosion : public TESForm {};
class BGSKeyword : public TESForm {};
class TESEyes : public TESForm {};
class TESNPC : public TESForm {};
class TESObjectACTI : public TESForm {};
class TESObjectDOOR : public TESForm {};
class TESObjectMISC : public TESForm {};
class TESObjectSTAT : public TESForm {};
class TESObjectWEAP : public TESForm {};
class TESWaterForm : public TESForm {};
class TESWorldSpace : public TESForm {};
TESForm *TESForm_ctor(void *);
TESForm *BGSExplosion_ctor(void *);
TESForm *TESObjectACTI_ctor(void *);
TESForm *TESObjectCONT_ctor(void *);
TESForm *TESObjectDOOR_ctor(void *);
TESForm *TESObjectMISC_ctor(void *);
TESForm *TESObjectSTAT_ctor(void *);
TESForm *TESObjectWEAP_ctor(void *);
TESForm *TESClimate_ctor(void *);
TESForm *TESImageSpace_ctor(void *);
TESForm *TESImageSpaceModifier_ctor(void *);
TESForm *TESWaterForm_ctor(void *);
TESForm *TESWeather_ctor(void *);
TESForm *TESWorldSpace_ctor(void *);
TESForm *BGSListForm_ctor(void *);
TESForm *BGSMessage_ctor(void *);
TESForm *TESGlobal_ctor(void *);
TESForm *BGSKeyword_ctor(void *);
TESForm *TESEyes_ctor(void *);
TESForm *TESNPC_ctor(void *);
extern TESForm *pPlayCredits;
extern TESForm *pDefLootBag;
extern TESForm *pDoorMarker;
extern TESForm *pBoundMarker_2;
extern TESForm *pPlaneMarker;
extern TESForm *pRoomMarker_2;
extern TESForm *pPortalMarker;
extern TESForm *pCollisionMarker;
extern TESForm *pXMarker_2;
extern TESForm *pXMarkerHeading;
extern TESForm *pCOCMarkerHeading;
extern TESForm *pMapMarker_2;
extern TESForm *pTravelMarker;
extern TESForm *pNorthMarker;
extern TESForm *pJailMarker_2;
extern TESForm *pTempleMarker;
extern TESForm *pHolyMarker;
extern TESForm *pLockpick;
extern TESForm *pHorseMarker;
extern TESForm *pDefaultUnarmedWeapon_2;
extern TESForm *pAshPile1;
extern TESForm *pAshPile2;
extern TESForm *pWaterExplosion;
extern TESForm *pGasTrapDummyWeap;
extern TESForm *pWaterCurrentMarker;
extern TESForm *pCellWaterCurrentMarker;
extern TESForm *pWaterCurrentZoneMarker;
extern TESForm *pSplineEndpointMarker;
extern TESForm *pSplineLinkKeyword;
extern TESForm *pLightBoxMarker;
extern TESForm *pLODClipVolume;
extern TESForm *pDefaultWater;
extern TESForm *pReanimateEyes;
template <size_t Offset> struct FormWithModel : TESForm {
    uint8_t boundObjectData[Offset - sizeof(TESForm)];
    Model model;
};
struct GlobalValue : TESForm {
    uint8_t editorNameData[0x10];
    float value;
};
struct WeaponDefaults : TESForm {
    uint8_t weaponProperties[0x2af];
    uint8_t weaponType;
};
extern "C" const char string_45[];
// TESForm base as seen by the story manager node constructors.
class TESForm_ctor_ {
  public:
    TESForm_ctor_();
    virtual ~TESForm_ctor_();
    void *sourceFiles;
    uint32_t flags, id;
    uint16_t revision;
    uint8_t formType;
};
struct Condition_TESCondition_ctor {
    Condition_TESCondition_ctor();
    void *head;
};
struct NodeArray {
    NodeArray() {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};
// src: RTTI
class BGSStoryManagerNodeBase : public TESForm_ctor_ {
  public:
    BGSStoryManagerNodeBase() : nodeType(0) { BGSStoryManagerNodeBase_InitializeData(reinterpret_cast<TESForm *>(this)); }
    virtual ~BGSStoryManagerNodeBase();
    uint32_t nodeType;
    uint8_t nodeData[0x1c];
    Condition_TESCondition_ctor conditions;
};
// src: RTTI
class BGSStoryManagerBranchNode : public BGSStoryManagerNodeBase {
  public:
    BGSStoryManagerBranchNode() { formType = 0x74; }
    virtual ~BGSStoryManagerBranchNode();
    NodeArray children;
};
// src: creates and registers default forms including GameYear, DefaultWaterExplosion and Root.
void InitializeDefaultForms(DataHandler *handler) {
    AllocationContext context;
    pDoorMarker = 0;
    pBoundMarker_2 = 0;
    pXMarker_2 = 0;
    pXMarkerHeading = 0;
    context.Enter();
    pMapMarker_2 = 0;
    pNorthMarker = 0;
    pJailMarker_2 = 0;
    pTempleMarker = 0;
    pHolyMarker = 0;
    pTravelMarker = 0;
    pLockpick = 0;
    pHorseMarker = 0;
    pDefaultWater = 0;
    pReanimateEyes = 0;
    pDefaultUnarmedWeapon_2 = 0;
    pAshPile1 = 0;
    pAshPile2 = 0;
    pWaterExplosion = 0;
    pGasTrapDummyWeap = 0;
    pLightBoxMarker = 0;
    ActorValue_RegisterActorValues(BSTSingletonImplicit_ActorValue_QInstance());
    ActorValue_AddHardcodedActorValuesToDataHandler();
    BGSCameraPathManager_CreateDefaultPath(pCameraPathManager);
    pWaterExplosion = dynamic_cast<BGSExplosion *>(TESForm_GetFormByNumericID(0x1f5));
    if (!pWaterExplosion) {
        void *memory = Allocate(0x148);
        pWaterExplosion = memory ? BGSExplosion_ctor(memory) : 0;
        pWaterExplosion->SetID(0x1f5);
        pWaterExplosion->SetEditorID("DefaultWaterExplosion");
        {
            AllocationContext labelContext;
            labelContext.Enter();
            BGSLocalizedString_SetString(reinterpret_cast<char *>(pWaterExplosion) + 0x70, "Water Explosion");
            labelContext.Leave();
        }
        pWaterExplosion->Initialize();
        TESDataHandler_AddFormToDataHandler(handler, pWaterExplosion);
    }
    pGasTrapDummyWeap = dynamic_cast<TESObjectWEAP *>(TESForm_GetFormByNumericID(0x1f6));
    if (!pGasTrapDummyWeap) {
        void *memory = Allocate(0x300);
        pGasTrapDummyWeap = memory ? TESObjectWEAP_ctor(memory) : 0;
        pGasTrapDummyWeap->SetID(0x1f6);
        pGasTrapDummyWeap->SetEditorID("GasTrap Dummy");
        {
            AllocationContext labelContext;
            labelContext.Enter();
            BGSLocalizedString_SetString(reinterpret_cast<char *>(pGasTrapDummyWeap) + 0x70, "GasTrap Dummy");
            labelContext.Leave();
        }
        pGasTrapDummyWeap->Initialize();
        TESDataHandler_AddFormToDataHandler(handler, pGasTrapDummyWeap);
    }
    pReanimateEyes = dynamic_cast<TESEyes *>(TESForm_GetFormByNumericID(0x1a));
    if (!pReanimateEyes) {
        void *memory = Allocate(0x48);
        pReanimateEyes = memory ? TESEyes_ctor(memory) : 0;
        pReanimateEyes->SetID(0x1a);
        pReanimateEyes->SetEditorID("eyeReanimate");
        {
            AllocationContext labelContext;
            labelContext.Enter();
            BGSLocalizedString_SetString(reinterpret_cast<char *>(pReanimateEyes) + 0x28, "Reanimate Eyes");
            labelContext.Leave();
        }
        pReanimateEyes->Initialize();
        TESDataHandler_AddFormToDataHandler(handler, pReanimateEyes);
    }
    pAshPile1 = dynamic_cast<TESObjectACTI *>(TESForm_GetFormByNumericID(0x1b));
    if (!pAshPile1) {
        void *memory = Allocate(0x148);
        pAshPile1 = memory ? TESObjectACTI_ctor(memory) : 0;
        pAshPile1->SetID(0x1b);
        pAshPile1->SetEditorID("DefaultAshPile1");
        {
            AllocationContext labelContext;
            labelContext.Enter();
            BGSLocalizedString_SetString(reinterpret_cast<char *>(pAshPile1) + 0x70, "Ash Pile 1");
            labelContext.Leave();
        }
        pAshPile1->Initialize();
        TESDataHandler_AddFormToDataHandler(handler, pAshPile1);
    }
    pAshPile2 = dynamic_cast<TESObjectACTI *>(TESForm_GetFormByNumericID(0x22));
    if (!pAshPile2) {
        void *memory = Allocate(0x148);
        pAshPile2 = memory ? TESObjectACTI_ctor(memory) : 0;
        pAshPile2->SetID(0x22);
        pAshPile2->SetEditorID("DefaultAshPile2");
        {
            AllocationContext labelContext;
            labelContext.Enter();
            BGSLocalizedString_SetString(reinterpret_cast<char *>(pAshPile2) + 0x70, "Ash Pile 2");
            labelContext.Leave();
        }
        pAshPile2->Initialize();
        TESDataHandler_AddFormToDataHandler(handler, pAshPile2);
    }
    pDefaultWater = dynamic_cast<TESWaterForm *>(TESForm_GetFormByNumericID(0x18));
    if (!pDefaultWater) {
        void *memory = Allocate(0x228);
        pDefaultWater = memory ? TESWaterForm_ctor(memory) : 0;
        pDefaultWater->SetID(0x18);
        pDefaultWater->SetEditorID("DefaultWater");
        pDefaultWater->Initialize();
        TESDataHandler_AddFormToDataHandler(handler, pDefaultWater);
    }
    pHorseMarker = dynamic_cast<TESObjectSTAT *>(TESForm_GetFormByNumericID(0x12));
    if (!pHorseMarker) {
        void *memory = Allocate(0xe8);
        pHorseMarker = memory ? TESObjectSTAT_ctor(memory) : 0;
        pHorseMarker->SetID(0x12);
        pHorseMarker->SetEditorID("HorseMarker");
        reinterpret_cast<FormWithModel<0x68> *>(pHorseMarker)->model.Set("Marker_Horse.nif");
        pHorseMarker->Initialize();
        TESDataHandler_AddFormToDataHandler(handler, pHorseMarker);
    }
    pLockpick = dynamic_cast<TESObjectMISC *>(TESForm_GetFormByNumericID(0xa));
    if (!pLockpick) {
        void *memory = Allocate(0x168);
        pLockpick = memory ? TESObjectMISC_ctor(memory) : 0;
        pLockpick->SetID(0xa);
        pLockpick->SetEditorID("BobbyPin");
        pLockpick->Initialize();
        TESDataHandler_AddFormToDataHandler(handler, pLockpick);
    }
    pDoorMarker = dynamic_cast<TESObjectSTAT *>(TESForm_GetFormByNumericID(1));
    if (!pDoorMarker) {
        void *memory = Allocate(0xe8);
        pDoorMarker = memory ? TESObjectSTAT_ctor(memory) : 0;
        pDoorMarker->SetID(1);
        pDoorMarker->SetEditorID("DoorMarker");
        reinterpret_cast<FormWithModel<0x68> *>(pDoorMarker)->model.Set("MarkerTeleport.nif");
        pDoorMarker->Initialize();
        pDoorMarker->flags |= 0x800000;
        TESDataHandler_AddFormToDataHandler(handler, pDoorMarker);
    }
    TESForm *defaultWorld = dynamic_cast<TESWorldSpace *>(TESForm_GetFormByNumericID(0x3c));
    if (!defaultWorld) {
        void *memory = Allocate(0x2d0);
        TESForm *form = memory ? TESWorldSpace_ctor(memory) : 0;
        form->SetID(0x3c);
        form->SetEditorID("DefaultWorld");
        form->Initialize();
        BSTArray_TESForm_BSTArrayHeapAllocator_Insert_TESWorldSpace(&handler->worlds, 0, form);
        BSReadWriteLock_LockForWrite(&TESForm_AllFormsEditorIDMapLock);
        TESForm_AllFormsByEditorID_SetAt(TESForm_pAllFormsByEditorID, "DefaultWorld", form);
        BSReadWriteLock_UnlockWrite(&TESForm_AllFormsEditorIDMapLock);
    } else if (handler->worlds.data()[0] != defaultWorld) {
        uint32_t found = handler->worlds.IndexOf(defaultWorld);
        if (found != ~0u)
            BSTArray_TESForm_BSTArrayHeapAllocator_Remove(&handler->worlds, found, 1);
        BSTArray_TESForm_BSTArrayHeapAllocator_Insert_TESWorldSpace(&handler->worlds, 0, defaultWorld);
    }
    pBoundMarker_2 = dynamic_cast<TESObjectSTAT *>(TESForm_GetFormByNumericID(0x15));
    if (!pBoundMarker_2) {
        void *memory = Allocate(0xe8);
        pBoundMarker_2 = memory ? TESObjectSTAT_ctor(memory) : 0;
        pBoundMarker_2->SetID(0x15);
        pBoundMarker_2->SetEditorID("MultiBoundMarker");
        reinterpret_cast<FormWithModel<0x68> *>(pBoundMarker_2)->model.Set("");
        pBoundMarker_2->Initialize();
        pBoundMarker_2->flags |= 0x800000;
        TESDataHandler_AddFormToDataHandler(handler, pBoundMarker_2);
    }
    pPlaneMarker = dynamic_cast<TESObjectSTAT *>(TESForm_GetFormByNumericID(0x17));
    if (!pPlaneMarker) {
        void *memory = Allocate(0xe8);
        pPlaneMarker = memory ? TESObjectSTAT_ctor(memory) : 0;
        pPlaneMarker->SetID(0x17);
        pPlaneMarker->SetEditorID("PlaneMarker");
        reinterpret_cast<FormWithModel<0x68> *>(pPlaneMarker)->model.Set("");
        pPlaneMarker->Initialize();
        pPlaneMarker->flags |= 0x800000;
        TESDataHandler_AddFormToDataHandler(handler, pPlaneMarker);
    }
    pRoomMarker_2 = dynamic_cast<TESObjectSTAT *>(TESForm_GetFormByNumericID(0x1f));
    if (!pRoomMarker_2) {
        void *memory = Allocate(0xe8);
        pRoomMarker_2 = memory ? TESObjectSTAT_ctor(memory) : 0;
        pRoomMarker_2->SetID(0x1f);
        pRoomMarker_2->SetEditorID("RoomMarker");
        reinterpret_cast<FormWithModel<0x68> *>(pRoomMarker_2)->model.Set("");
        pRoomMarker_2->Initialize();
        pRoomMarker_2->flags |= 0x800000;
        TESDataHandler_AddFormToDataHandler(handler, pRoomMarker_2);
    }
    pPortalMarker = dynamic_cast<TESObjectSTAT *>(TESForm_GetFormByNumericID(0x20));
    if (!pPortalMarker) {
        void *memory = Allocate(0xe8);
        pPortalMarker = memory ? TESObjectSTAT_ctor(memory) : 0;
        pPortalMarker->SetID(0x20);
        pPortalMarker->SetEditorID("PortalMarker");
        reinterpret_cast<FormWithModel<0x68> *>(pPortalMarker)->model.Set("");
        pPortalMarker->Initialize();
        pPortalMarker->flags |= 0x800000;
        TESDataHandler_AddFormToDataHandler(handler, pPortalMarker);
    }
    pCollisionMarker = dynamic_cast<TESObjectSTAT *>(TESForm_GetFormByNumericID(0x21));
    if (!pCollisionMarker) {
        void *memory = Allocate(0xe8);
        pCollisionMarker = memory ? TESObjectSTAT_ctor(memory) : 0;
        pCollisionMarker->SetID(0x21);
        pCollisionMarker->SetEditorID("CollisionMarker");
        reinterpret_cast<FormWithModel<0x68> *>(pCollisionMarker)->model.Set("");
        pCollisionMarker->Initialize();
        pCollisionMarker->flags |= 0x800000;
        TESDataHandler_AddFormToDataHandler(handler, pCollisionMarker);
    }
    pLODClipVolume = dynamic_cast<TESObjectSTAT *>(TESForm_GetFormByNumericID(0x23));
    if (!pLODClipVolume) {
        void *memory = Allocate(0xe8);
        pLODClipVolume = memory ? TESObjectSTAT_ctor(memory) : 0;
        pLODClipVolume->SetID(0x23);
        pLODClipVolume->SetEditorID("LODClipVolume");
        reinterpret_cast<FormWithModel<0x68> *>(pLODClipVolume)->model.Set("");
        pLODClipVolume->Initialize();
        pLODClipVolume->flags |= 0x800000;
        TESDataHandler_AddFormToDataHandler(handler, pLODClipVolume);
    }
    pXMarker_2 = dynamic_cast<TESObjectSTAT *>(TESForm_GetFormByNumericID(0x3b));
    if (!pXMarker_2) {
        void *memory = Allocate(0xe8);
        pXMarker_2 = memory ? TESObjectSTAT_ctor(memory) : 0;
        pXMarker_2->SetID(0x3b);
        pXMarker_2->SetEditorID("XMarker");
        reinterpret_cast<FormWithModel<0x68> *>(pXMarker_2)->model.Set("MarkerX.nif");
        pXMarker_2->Initialize();
        pXMarker_2->flags |= 0x800000;
        TESDataHandler_AddFormToDataHandler(handler, pXMarker_2);
    }
    pXMarkerHeading = dynamic_cast<TESObjectSTAT *>(TESForm_GetFormByNumericID(0x34));
    if (!pXMarkerHeading) {
        void *memory = Allocate(0xe8);
        pXMarkerHeading = memory ? TESObjectSTAT_ctor(memory) : 0;
        pXMarkerHeading->SetID(0x34);
        pXMarkerHeading->SetEditorID("XMarkerHeading");
        reinterpret_cast<FormWithModel<0x68> *>(pXMarkerHeading)->model.Set("MarkerXHeading.nif");
        pXMarkerHeading->Initialize();
        pXMarkerHeading->flags |= 0x800000;
        TESDataHandler_AddFormToDataHandler(handler, pXMarkerHeading);
    }
    pCOCMarkerHeading = dynamic_cast<TESObjectSTAT *>(TESForm_GetFormByNumericID(0x32));
    if (!pCOCMarkerHeading) {
        void *memory = Allocate(0xe8);
        pCOCMarkerHeading = memory ? TESObjectSTAT_ctor(memory) : 0;
        pCOCMarkerHeading->SetID(0x32);
        pCOCMarkerHeading->SetEditorID("COCMarkerHeading");
        reinterpret_cast<FormWithModel<0x68> *>(pCOCMarkerHeading)->model.Set("MarkerCOCHeading.nif");
        pCOCMarkerHeading->Initialize();
        pCOCMarkerHeading->flags |= 0x800000;
        TESDataHandler_AddFormToDataHandler(handler, pCOCMarkerHeading);
    }
    pMapMarker_2 = dynamic_cast<TESObjectSTAT *>(TESForm_GetFormByNumericID(0x10));
    if (!pMapMarker_2) {
        void *memory = Allocate(0xe8);
        pMapMarker_2 = memory ? TESObjectSTAT_ctor(memory) : 0;
        pMapMarker_2->SetID(0x10);
        pMapMarker_2->SetEditorID("MapMarker");
        reinterpret_cast<FormWithModel<0x68> *>(pMapMarker_2)->model.Set("Marker_Map.NIF");
        pMapMarker_2->Initialize();
        pMapMarker_2->flags |= 0x800000;
        TESDataHandler_AddFormToDataHandler(handler, pMapMarker_2);
    }
    pTravelMarker = dynamic_cast<TESObjectSTAT *>(TESForm_GetFormByNumericID(2));
    if (!pTravelMarker) {
        void *memory = Allocate(0xe8);
        pTravelMarker = memory ? TESObjectSTAT_ctor(memory) : 0;
        pTravelMarker->SetID(2);
        pTravelMarker->SetEditorID("TravelMarker");
        reinterpret_cast<FormWithModel<0x68> *>(pTravelMarker)->model.Set("Marker_Travel.nif");
        pTravelMarker->Initialize();
        pTravelMarker->flags |= 0x800000;
        TESDataHandler_AddFormToDataHandler(handler, pTravelMarker);
    }
    pNorthMarker = dynamic_cast<TESObjectSTAT *>(TESForm_GetFormByNumericID(3));
    if (!pNorthMarker) {
        void *memory = Allocate(0xe8);
        pNorthMarker = memory ? TESObjectSTAT_ctor(memory) : 0;
        pNorthMarker->SetID(3);
        pNorthMarker->SetEditorID("NorthMarker");
        reinterpret_cast<FormWithModel<0x68> *>(pNorthMarker)->model.Set("Marker_North.nif");
        pNorthMarker->Initialize();
        pNorthMarker->flags |= 0x800000;
        TESDataHandler_AddFormToDataHandler(handler, pNorthMarker);
    }
    pJailMarker_2 = dynamic_cast<TESObjectDOOR *>(TESForm_GetFormByNumericID(4));
    if (!pJailMarker_2) {
        void *memory = Allocate(0x150);
        pJailMarker_2 = memory ? TESObjectDOOR_ctor(memory) : 0;
        pJailMarker_2->SetID(4);
        pJailMarker_2->SetEditorID("PrisonMarker");
        reinterpret_cast<FormWithModel<0x78> *>(pJailMarker_2)->model.Set("Marker_Prison.nif");
        pJailMarker_2->Initialize();
        pJailMarker_2->flags |= 0x800000;
        TESDataHandler_AddFormToDataHandler(handler, pJailMarker_2);
    }
    pTempleMarker = dynamic_cast<TESObjectSTAT *>(TESForm_GetFormByNumericID(6));
    if (!pTempleMarker) {
        void *memory = Allocate(0xe8);
        pTempleMarker = memory ? TESObjectSTAT_ctor(memory) : 0;
        pTempleMarker->SetID(6);
        pTempleMarker->SetEditorID("TempleMarker");
        reinterpret_cast<FormWithModel<0x68> *>(pTempleMarker)->model.Set("Marker_Temple.nif");
        pTempleMarker->Initialize();
        pTempleMarker->flags |= 0x800000;
        TESDataHandler_AddFormToDataHandler(handler, pTempleMarker);
    }
    pHolyMarker = dynamic_cast<TESObjectSTAT *>(TESForm_GetFormByNumericID(5));
    if (!pHolyMarker) {
        void *memory = Allocate(0xe8);
        pHolyMarker = memory ? TESObjectSTAT_ctor(memory) : 0;
        pHolyMarker->SetID(5);
        pHolyMarker->SetEditorID("DivineMarker");
        reinterpret_cast<FormWithModel<0x68> *>(pHolyMarker)->model.Set("Marker_Divine.nif");
        pHolyMarker->Initialize();
        pHolyMarker->flags |= 0x800000;
        TESDataHandler_AddFormToDataHandler(handler, pHolyMarker);
    }
    pWaterCurrentMarker = dynamic_cast<TESObjectSTAT *>(TESForm_GetFormByNumericID(0x62));
    if (!pWaterCurrentMarker) {
        void *memory = Allocate(0xe8);
        pWaterCurrentMarker = memory ? TESObjectSTAT_ctor(memory) : 0;
        pWaterCurrentMarker->SetID(0x62);
        pWaterCurrentMarker->SetEditorID("WaterCurrentMarker");
        reinterpret_cast<FormWithModel<0x68> *>(pWaterCurrentMarker)->model.Set("");
        pWaterCurrentMarker->Initialize();
        pWaterCurrentMarker->flags |= 0x800000;
        TESDataHandler_AddFormToDataHandler(handler, pWaterCurrentMarker);
    }
    pCellWaterCurrentMarker = dynamic_cast<TESObjectSTAT *>(TESForm_GetFormByNumericID(0x61));
    if (!pCellWaterCurrentMarker) {
        void *memory = Allocate(0xe8);
        pCellWaterCurrentMarker = memory ? TESObjectSTAT_ctor(memory) : 0;
        pCellWaterCurrentMarker->SetID(0x61);
        pCellWaterCurrentMarker->SetEditorID("CellWaterCurrentMarker");
        reinterpret_cast<FormWithModel<0x68> *>(pCellWaterCurrentMarker)->model.Set("");
        pCellWaterCurrentMarker->Initialize();
        pCellWaterCurrentMarker->flags |= 0x800000;
        TESDataHandler_AddFormToDataHandler(handler, pCellWaterCurrentMarker);
    }
    pWaterCurrentZoneMarker = dynamic_cast<TESObjectSTAT *>(TESForm_GetFormByNumericID(0xc4));
    if (!pWaterCurrentZoneMarker) {
        void *memory = Allocate(0xe8);
        pWaterCurrentZoneMarker = memory ? TESObjectSTAT_ctor(memory) : 0;
        pWaterCurrentZoneMarker->SetID(0xc4);
        pWaterCurrentZoneMarker->SetEditorID("WaterCurrentZoneMarker");
        reinterpret_cast<FormWithModel<0x68> *>(pWaterCurrentZoneMarker)->model.Set("");
        pWaterCurrentZoneMarker->Initialize();
        pWaterCurrentZoneMarker->flags |= 0x800000;
        TESDataHandler_AddFormToDataHandler(handler, pWaterCurrentZoneMarker);
    }
    pSplineEndpointMarker = dynamic_cast<TESObjectSTAT *>(TESForm_GetFormByNumericID(0xc2));
    if (!pSplineEndpointMarker) {
        void *memory = Allocate(0xe8);
        pSplineEndpointMarker = memory ? TESObjectSTAT_ctor(memory) : 0;
        pSplineEndpointMarker->SetID(0xc2);
        pSplineEndpointMarker->SetEditorID("SplineEndpointMarker");
        reinterpret_cast<FormWithModel<0x68> *>(pSplineEndpointMarker)->model.Set("SplineMarker.nif");
        pSplineEndpointMarker->Initialize();
        pSplineEndpointMarker->flags |= 0x800000;
        TESDataHandler_AddFormToDataHandler(handler, pSplineEndpointMarker);
    }
    pSplineLinkKeyword = dynamic_cast<BGSKeyword *>(TESForm_GetFormByNumericID(0xc1));
    if (!pSplineLinkKeyword) {
        void *memory = Allocate(0x28);
        pSplineLinkKeyword = memory ? BGSKeyword_ctor(memory) : 0;
        pSplineLinkKeyword->SetID(0xc1);
        pSplineLinkKeyword->SetEditorID("SplineLink");
        pSplineLinkKeyword->Initialize();
        TESDataHandler_AddFormToDataHandler(handler, pSplineLinkKeyword);
    }
    if (!TESForm_GetFormByNumericID(0xf)) {
        void *memory = Allocate(0x168);
        TESForm *form = memory ? TESObjectMISC_ctor(memory) : 0;
        form->SetID(0xf);
        form->SetEditorID("Caps001");
        form->Initialize();
        TESDataHandler_AddFormToDataHandler(handler, form);
    }
    pDefLootBag = TESForm_GetFormByNumericID(0xe);
    if (!pDefLootBag) {
        void *memory = Allocate(0x170);
        pDefLootBag = memory ? TESObjectCONT_ctor(memory) : 0;
        pDefLootBag->SetID(0xe);
        pDefLootBag->SetEditorID("LootBag");
        if (!reinterpret_cast<FormWithModel<0x90> *>(pDefLootBag)->model.Path() ||
            !strlen(reinterpret_cast<FormWithModel<0x90> *>(pDefLootBag)->model.Path()))
            reinterpret_cast<FormWithModel<0x90> *>(pDefLootBag)->model.Set("Clutter\\Sack01.NIF");
        pDefLootBag->Initialize();
        TESDataHandler_AddFormToDataHandler(handler, pDefLootBag);
        PlayerCharacter_CreateJunkContainer(pPlayer_2);
    }
    pDefaultUnarmedWeapon_2 = TESForm_GetFormByNumericID(0x1f4);
    if (!pDefaultUnarmedWeapon_2) {
        void *memory = Allocate(0x300);
        pDefaultUnarmedWeapon_2 = memory ? TESObjectWEAP_ctor(memory) : 0;
        pDefaultUnarmedWeapon_2->SetID(0x1f4);
        pDefaultUnarmedWeapon_2->SetEditorID("DefaultUnarmedWeapon");
        reinterpret_cast<WeaponDefaults *>(pDefaultUnarmedWeapon_2)->weaponType = 0;
        reinterpret_cast<FormWithModel<0xf0> *>(pDefaultUnarmedWeapon_2)->model.Set(0);
        pDefaultUnarmedWeapon_2->Initialize();
        TESDataHandler_AddFormToDataHandler(handler, pDefaultUnarmedWeapon_2);
    }
    if (!TESForm_GetFormByNumericID(0x28a)) {
        void *memory = Allocate(0x20);
        TESForm *form = memory ? TESForm_ctor(memory) : 0;
        form->SetID(0x28a);
        form->SetEditorID("PapyrusPersistenceForm");
        form->Initialize();
        TESDataHandler_AddFormToDataHandler(handler, form);
    }
    if (!TESForm_GetFormByNumericID(0x28b)) {
        void *memory = Allocate(0x20);
        TESForm *form = memory ? TESForm_ctor(memory) : 0;
        form->SetID(0x28b);
        form->SetEditorID("InventoryPersistenceForm");
        form->Initialize();
        TESDataHandler_AddFormToDataHandler(handler, form);
    }
    if (!TESForm_GetFormByNumericID(0x28c)) {
        void *memory = Allocate(0x20);
        TESForm *form = memory ? TESForm_ctor(memory) : 0;
        form->SetID(0x28c);
        form->SetEditorID("RadioPersistenceForm");
        form->Initialize();
        TESDataHandler_AddFormToDataHandler(handler, form);
    }
    if (!TESForm_GetFormByNumericID(0x294)) {
        void *memory = Allocate(0x20);
        TESForm *form = memory ? TESForm_ctor(memory) : 0;
        form->SetID(0x294);
        form->SetEditorID("CommandingActorPersistenceForm");
        form->Initialize();
        TESDataHandler_AddFormToDataHandler(handler, form);
    }
    uint32_t furnitureIDs[] = {100, 101, 102, 103, 104};
    const char *furnitureNames[] = {"FurnitureMarker01", "FurnitureMarker02", "FurnitureMarker03",
                                    "FurnitureMarker04", "FurnitureMarker05"};
    for (int i = 0; i < 5; ++i) {
        uint32_t markerID = furnitureIDs[i];
        if (!TESForm_GetFormByNumericID(markerID)) {
            void *memory = Allocate(0xe8);
            TESForm *form = memory ? TESObjectSTAT_ctor(memory) : 0;
            form->SetID(markerID);
            form->SetEditorID(furnitureNames[i]);
            form->Initialize();
            TESDataHandler_AddFormToDataHandler(handler, form);
        }
    }
    if (!TESForm_GetFormByNumericID(0x35)) {
        void *memory = Allocate(0x38);
        TESForm *form = memory ? TESGlobal_ctor(memory) : 0;
        form->SetID(0x35);
        form->SetEditorID("GameYear");
        reinterpret_cast<GlobalValue *>(form)->value = 77.0f;
        BSReadWriteLock_LockForWrite(&TESForm_AllFormsEditorIDMapLock);
        TESForm_AllFormsByEditorID_SetAt(TESForm_pAllFormsByEditorID, "GameYear", form);
        TESDataHandler_AddFormToDataHandler(handler, form);
        BSReadWriteLock_UnlockWrite(&TESForm_AllFormsEditorIDMapLock);
    }
    if (!TESForm_GetFormByNumericID(0x36)) {
        void *memory = Allocate(0x38);
        TESForm *form = memory ? TESGlobal_ctor(memory) : 0;
        form->SetID(0x36);
        form->SetEditorID("GameMonth");
        reinterpret_cast<GlobalValue *>(form)->value = 8.0f;
        BSReadWriteLock_LockForWrite(&TESForm_AllFormsEditorIDMapLock);
        TESForm_AllFormsByEditorID_SetAt(TESForm_pAllFormsByEditorID, "GameMonth", form);
        TESDataHandler_AddFormToDataHandler(handler, form);
        BSReadWriteLock_UnlockWrite(&TESForm_AllFormsEditorIDMapLock);
    }
    if (!TESForm_GetFormByNumericID(0x37)) {
        void *memory = Allocate(0x38);
        TESForm *form = memory ? TESGlobal_ctor(memory) : 0;
        form->SetID(0x37);
        form->SetEditorID("GameDay");
        reinterpret_cast<GlobalValue *>(form)->value = 17.0f;
        BSReadWriteLock_LockForWrite(&TESForm_AllFormsEditorIDMapLock);
        TESForm_AllFormsByEditorID_SetAt(TESForm_pAllFormsByEditorID, "GameDay", form);
        TESDataHandler_AddFormToDataHandler(handler, form);
        BSReadWriteLock_UnlockWrite(&TESForm_AllFormsEditorIDMapLock);
    }
    if (!TESForm_GetFormByNumericID(0x38)) {
        void *memory = Allocate(0x38);
        TESForm *form = memory ? TESGlobal_ctor(memory) : 0;
        form->SetID(0x38);
        form->SetEditorID("GameHour");
        reinterpret_cast<GlobalValue *>(form)->value = 12.0f;
        BSReadWriteLock_LockForWrite(&TESForm_AllFormsEditorIDMapLock);
        TESForm_AllFormsByEditorID_SetAt(TESForm_pAllFormsByEditorID, "GameHour", form);
        TESDataHandler_AddFormToDataHandler(handler, form);
        BSReadWriteLock_UnlockWrite(&TESForm_AllFormsEditorIDMapLock);
    }
    if (!TESForm_GetFormByNumericID(0x39)) {
        void *memory = Allocate(0x38);
        TESForm *form = memory ? TESGlobal_ctor(memory) : 0;
        form->SetID(0x39);
        form->SetEditorID("GameDaysPassed");
        reinterpret_cast<GlobalValue *>(form)->value = 1.0f;
        BSReadWriteLock_LockForWrite(&TESForm_AllFormsEditorIDMapLock);
        TESForm_AllFormsByEditorID_SetAt(TESForm_pAllFormsByEditorID, "GameDaysPassed", form);
        TESDataHandler_AddFormToDataHandler(handler, form);
        BSReadWriteLock_UnlockWrite(&TESForm_AllFormsEditorIDMapLock);
    }
    if (!TESForm_GetFormByNumericID(0x3a)) {
        void *memory = Allocate(0x38);
        TESForm *form = memory ? TESGlobal_ctor(memory) : 0;
        form->SetID(0x3a);
        form->SetEditorID("TimeScale");
        reinterpret_cast<GlobalValue *>(form)->value = 30.0f;
        BSReadWriteLock_LockForWrite(&TESForm_AllFormsEditorIDMapLock);
        TESForm_AllFormsByEditorID_SetAt(TESForm_pAllFormsByEditorID, "TimeScale", form);
        TESDataHandler_AddFormToDataHandler(handler, form);
        BSReadWriteLock_UnlockWrite(&TESForm_AllFormsEditorIDMapLock);
    }
    if (!dynamic_cast<TESNPC *>(TESForm_GetFormByNumericID(7))) {
        void *memory = Allocate(0x308);
        TESForm *form = memory ? TESNPC_ctor(memory) : 0;
        form->SetID(7);
        form->SetEditorID("Player");
        form->Initialize();
        TESDataHandler_AddFormToDataHandler(handler, form);
    }
    if (!TESForm_GetFormByNumericID(0x15e)) {
        void *memory = Allocate(0xfc8);
        TESForm *form = memory ? TESWeather_ctor(memory) : 0;
        form->SetID(0x15e);
        form->SetEditorID("DefaultWeather");
        TESWeather_MakeDefault(form);
        TESDataHandler_AddFormToDataHandler(handler, form);
    }
    if (!TESForm_GetFormByNumericID(0x15f)) {
        void *memory = Allocate(0x88);
        TESForm *form = memory ? TESClimate_ctor(memory) : 0;
        form->SetID(0x15f);
        form->SetEditorID("DefaultClimate");
        TESClimate_MakeDefault(form);
        TESDataHandler_AddFormToDataHandler(handler, form);
    }
    Sky_SetCurrentClimate(Sky_GetInstance(), 0, true);
    if (!TESForm_GetFormByNumericID(0x163)) {
        void *memory = Allocate(0x48);
        TESForm *form = memory ? BGSListForm_ctor(memory) : 0;
        form->SetID(0x163);
        form->SetEditorID("HelpManualPC");
        TESDataHandler_AddFormToDataHandler(handler, form);
    }
    if (!TESForm_GetFormByNumericID(0x165)) {
        void *memory = Allocate(0x48);
        TESForm *form = memory ? BGSListForm_ctor(memory) : 0;
        form->SetID(0x165);
        form->SetEditorID("HelpManualXBox");
        TESDataHandler_AddFormToDataHandler(handler, form);
    }
    pLightBoxMarker = dynamic_cast<TESObjectSTAT *>(TESForm_GetFormByNumericID(0x1f7));
    if (!pLightBoxMarker) {
        void *memory = Allocate(0xe8);
        pLightBoxMarker = memory ? TESObjectSTAT_ctor(memory) : 0;
        pLightBoxMarker->SetID(0x1f7);
        pLightBoxMarker->SetEditorID("LightBox");
        reinterpret_cast<FormWithModel<0x68> *>(pLightBoxMarker)->model.Set("");
        pLightBoxMarker->Initialize();
        pLightBoxMarker->flags |= 0x800000;
        TESDataHandler_AddFormToDataHandler(handler, pLightBoxMarker);
    }
    const char *helpNames[32] = {0,
                                 0,
                                 0,
                                 0,
                                 0,
                                 "HelpPipBoyItems",
                                 "HelpPipBoyRepair",
                                 0,
                                 0,
                                 0,
                                 0,
                                 0,
                                 0,
                                 0,
                                 "HelpChargenTagSkills",
                                 "HelpChargenRace",
                                 "HelpLeveling",
                                 "HelpDialogue",
                                 0,
                                 "HelpHacking",
                                 "HelpLockpickingPC",
                                 "HelpVATSPC",
                                 "HelpContainer",
                                 "HelpBarter",
                                 "HelpTerminal",
                                 "HelpPipBoyStats",
                                 "HelpPipBoyData",
                                 "HelpVATSXBox",
                                 "HelpLockpickingXBox",
                                 0,
                                 0,
                                 0};
    for (unsigned i = 0; i < 32; ++i) {
        const char *helpName = helpNames[i];
        if (helpName) {
            void *memory = Allocate(0x80);
            TESForm *form = memory ? BGSMessage_ctor(memory) : 0;
            form->SetID(0x168 + i);
            form->SetEditorID(helpName);
            TESDataHandler_AddFormToDataHandler(handler, form);
        }
    }
    if (!TESForm_GetFormByNumericID(0x160)) {
        {
            void *memory = Allocate(0x90);
            TESForm *form = memory ? TESImageSpace_ctor(memory) : 0;
            form->SetID(0x167);
            form->SetEditorID("DefaultImageSpace");
            TESImageSpace_MakeDefaultExterior(form);
            TESDataHandler_AddFormToDataHandler(handler, form);
        }
        {
            void *memory = Allocate(0x90);
            TESForm *form = memory ? TESImageSpace_ctor(memory) : 0;
            form->SetID(0x160);
            form->SetEditorID("DefaultImageSpaceInterior");
            TESImageSpace_MakeDefaultInterior(form);
            TESDataHandler_AddFormToDataHandler(handler, form);
        }
        {
            void *memory = Allocate(0x90);
            TESForm *form = memory ? TESImageSpace_ctor(memory) : 0;
            form->SetID(0x161);
            form->SetEditorID("DefaultImageSpaceExterior");
            TESImageSpace_MakeDefaultExterior(form);
            TESDataHandler_AddFormToDataHandler(handler, form);
        }
    }
    if (!TESForm_GetFormByNumericID(0x162)) {
        void *memory = Allocate(0x2f8);
        TESForm *form = memory ? TESImageSpaceModifier_ctor(memory) : 0;
        TESImageSpaceModifier_SetupDefaultInterpolators(form);
        form->SetID(0x162);
        form->SetEditorID("GetHit");
        TESImageSpaceModifier_MakeDefaultGetHit(form);
        TESDataHandler_AddFormToDataHandler(handler, form);
    }
    if (!TESForm_GetFormByNumericID(0x166)) {
        void *memory = Allocate(0x2f8);
        TESForm *form = memory ? TESImageSpaceModifier_ctor(memory) : 0;
        TESImageSpaceModifier_SetupDefaultInterpolators(form);
        form->SetID(0x166);
        form->SetEditorID("ExplosionInFace");
        TESImageSpaceModifier_MakeDefaultGetHit(form);
        TESDataHandler_AddFormToDataHandler(handler, form);
    }
    if (!TESForm_GetFormByNumericID(0x164)) {
        void *memory = Allocate(0x2f8);
        TESForm *form = memory ? TESImageSpaceModifier_ctor(memory) : 0;
        TESImageSpaceModifier_SetupDefaultInterpolators(form);
        form->SetID(0x164);
        form->SetEditorID("ImageSpaceConcussion");
        TESImageSpaceModifier_MakeDefaultGetHit(form);
        TESDataHandler_AddFormToDataHandler(handler, form);
    }
    BGSImpactDataSet_CreateDefaultImpactDataSet();
    BGSBodyPartData_GenerateDefaultBodyPartData();
    BGSTextureSet_CreateNullTextureSet();
    BGSEncounterZone_CreateNoZone();
    pPlayCredits = TESForm_GetFormByNumericID(0x63);
    if (!pPlayCredits) {
        void *memory = Allocate(0x38);
        pPlayCredits = memory ? TESGlobal_ctor(memory) : 0;
        pPlayCredits->SetID(0x63);
        pPlayCredits->SetEditorID("PlayCredits");
        reinterpret_cast<GlobalValue *>(pPlayCredits)->value = 0.0f;
        BSReadWriteLock_LockForWrite(&TESForm_AllFormsEditorIDMapLock);
        TESForm *value = pPlayCredits;
        NamedFormMap *map = TESForm_pAllFormsByEditorID;
        const char *key;
        const char **interned = BSFixedString_ctor_char(&key, "PlayCredits");
        NamedFormTable *table = &map->table;
        uint32_t hash;
        bool inserted;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *interned, 0);
        const uint32_t keyHash = hash;
        while (!BSTScatterTableKernel_SetAt_TESDataHandler_3(table, table->entries, keyHash, interned, &value, &inserted))
            BSTScatterTableBase_Rehash_TESDataHandler_3(table);
        BSFixedString_dtor(&key);
        TESDataHandler_AddFormToDataHandler(handler, pPlayCredits);
        BSReadWriteLock_UnlockWrite(&TESForm_AllFormsEditorIDMapLock);
    }
    if (!TESForm_GetFormByNumericID(0x5b)) {
        void *memory = Allocate(0x60);
        BGSStoryManagerBranchNode *node = memory ? new (memory) BGSStoryManagerBranchNode : 0;
        TESForm *form = reinterpret_cast<TESForm *>(node);
        form->SetID(0x5b);
        form->SetEditorID(string_45);
        form->Initialize();
        TESDataHandler_AddFormToDataHandler(handler, form);
        BSTSingletonSDMBase_pinstanceS_43->root = form;
    }
    EffectSettingCollection_CreateDefaultEffects();
    BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->Initialize();
    FormArray<TESForm *> *pending = BGSDefaultObject_pAllObjectsA;
    if (pending) {
        for (TESForm **it = pending->begin(), **last = pending->end(); it != last; ++it)
            TESDataHandler_AddFormToDataHandler(BSTSingletonSDMBase_pinstanceS_17, *it);
    }
    BSTSingletonImplicit_NavMeshObstacleCoverManager_QInstance()->Initialize();
    BSTSingletonImplicit_BGSObjectVisibilityManager_QInstance()->Initialize();
    context.Leave();
}

}   // namespace ns_TESDataHandler_GenerateDefaultObjects

// @f4 0x1401128f0
namespace ns_TESDataHandler_AddAddonNode {
// The thread's memory-context guard (the name is a guess): files the allocations made in its scope under one context.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }

    uint32_t uiPrevious;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class T> class NiTMallocInterface;

template <class T, class Allocator> class NiTArray
{
public:
    virtual ~NiTArray();
    unsigned int AddFirstEmpty(const T& arElement);
    void SetSize(unsigned int uiSize);

    __forceinline void SetAt(unsigned int uiIndex, T aElement)
    {
        if (uiIndex >= m_usMaxSize)
            SetSize(m_usGrowBy + uiIndex);
        if (uiIndex >= m_usSize)
        {
            m_usSize = uiIndex + 1;
            ++m_usESize;
        }
        else if (!m_pBase[uiIndex])
        {
            ++m_usESize;
        }
        m_pBase[uiIndex] = aElement;
    }

    T* m_pBase;
    unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
};

template <class T> class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> > {};

class TESBoundObject
{
public:
    virtual ~TESBoundObject();
    uint64_t uiUnknown08;   // meaning unknown (not used here)
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
};

class BGSModelMaterialSwap
{
public:
    virtual ~BGSModelMaterialSwap();
    uint64_t uiUnknown08;   // meaning unknown (not used here)
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
};

class BGSAddonNode : public TESBoundObject, public BGSModelMaterialSwap
{
public:
    unsigned int iIndex;
};

class TESForm;
class TESObjectList;
class TESRegionList;
class TESObjectCELL;
struct BGSHotloadCompletedEvent;
template <class Event> class BSTEventSink;

template <class Event>
class BSTEventSource
{
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
template <class T, template <class> class Storage>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > > {};

class TESDataHandler : public BSTEventSource<BGSHotloadCompletedEvent>,
                       public BSTSingletonSDM<TESDataHandler, BSTSingletonSDMOpStaticBuffer>
{
public:
    void AddAddonNode(BGSAddonNode* apAddonNode);

    TESObjectList* pObjectList;
    // One form array for each of the 159 form types.
    BSTArray<TESForm*> pFormArrayA[159];
    TESRegionList* pRegionList;
    NiTPrimitiveArray<TESObjectCELL*> arrayInteriorCells;
    NiTPrimitiveArray<BGSAddonNode*> arrayAddonNodes;
};

// src: PC_PDB_2019 0x1401128f0
void TESDataHandler::AddAddonNode(BGSAddonNode* apAddonNode)
{
    if (!apAddonNode)
        return;

    MemoryContextScope kContext(0x62);
    unsigned int& riIndex = apAddonNode->iIndex;
    unsigned int uiIndex = riIndex;
    if ((uiIndex < arrayAddonNodes.m_usSize && arrayAddonNodes.m_pBase[uiIndex] && arrayAddonNodes.m_pBase[uiIndex] != apAddonNode) || uiIndex == 0xFFFFFFFF)
        riIndex = arrayAddonNodes.AddFirstEmpty(apAddonNode);
    else
        arrayAddonNodes.SetAt(uiIndex, apAddonNode);
}
}   // namespace ns_TESDataHandler_AddAddonNode

// @f4 0x140112bb0
namespace ns_TESDataHandler_NewCell_char {
// src: PC_PDB_2019 0x140112bb0
// Shared/FileIO/TESDataHandler.cpp

class TESForm;
class TESObjectList;
class TESRegionList;

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* apThis, unsigned __int64 auiSize, unsigned int auiAlignment, bool abClear);
void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apFence);

// The memory context a new cell is created in.
const uint32_t kContextCellCreate = 0x67;

// Creating a new cell clears the flag bit that says the cell came from a file.
const unsigned short kCellFlagsMask = 0xFFFD;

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

template <class T>
class NiTMallocInterface
{
};

template <class T, class ALLOC>
class NiTArray
{
public:
    virtual ~NiTArray();
    void SetSize(unsigned int auiSize);

    void SetAt(unsigned int auiIndex, T const& arValue)
    {
        if (auiIndex >= m_usMaxSize)
            SetSize(auiIndex + m_usIncrease);

        if (auiIndex >= m_usSize)
        {
            m_usSize = static_cast<unsigned short>(auiIndex + 1);
            ++m_usUsed;
        }
        else if (!m_pBase[auiIndex])
        {
            ++m_usUsed;
        }

        m_pBase[auiIndex] = arValue;
    }

    T* m_pBase;                   // +0x08
    unsigned short m_usMaxSize;   // +0x10
    unsigned short m_usSize;      // +0x12
    unsigned short m_usUsed;      // +0x14
    unsigned short m_usIncrease;  // +0x16
};

template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> >
{
};

struct CellReferenceArray
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct WaterUpdateSet
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

class TESObjectCELL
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
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void SetAltered(bool abAltered);          // +0x148
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void SetEditorID(const char* apName);     // +0x1D8

    TESObjectCELL();

    void SetInterior(bool abInterior);
    void CreateCellData();

    uint64_t unk08;                    // +0x08
    uint64_t unk10;                    // +0x10
    uint64_t unk18;                    // +0x18
    uint64_t unk20;                    // +0x20
    uint64_t unk28;                    // +0x28
    BSSpinLock GrassCreateLock;        // +0x30
    BSSpinLock GrassTaskLock;          // +0x38
    unsigned short sCellFlags;         // +0x40
    unsigned short sCellGameFlags;     // +0x42
    unsigned char cCellState;          // +0x44
    bool bAutoWaterLoaded;             // +0x45
    bool bCellDetached;                // +0x46
    unsigned char unk47;               // +0x47
    uint64_t unk48;                    // +0x48
    uint64_t unk50;                    // +0x50
    uint64_t unk58;                    // +0x58
    float fWaterHeight;                // +0x60
    unsigned int unk64;                // +0x64
    uint64_t unk68;                    // +0x68
    CellReferenceArray ReferencesA;    // +0x70
    uint64_t unk88;                    // +0x88
    WaterUpdateSet WaterSet;           // +0x90
    BSSpinLock kSpinLock;              // +0xC0
    uint64_t unkC8;                    // +0xC8
    uint64_t unkD0;                    // +0xD0
    uint64_t unkD8;                    // +0xD8
    uint64_t unkE0;                    // +0xE0
    unsigned int RootVisibilityCellID; // +0xE8
    unsigned short usVisCalcDate;      // +0xEC
    unsigned short usPreCombineDate;   // +0xEE
};

class TESDataHandler
{
public:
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
    TESObjectList* pObjectList;           // +0x60
    CellReferenceArray pFormArrayA[159];  // +0x68
    TESRegionList* pRegionList;           // +0xF50
    NiTPrimitiveArray<TESObjectCELL*> arrayInteriorCells;  // +0xF58

    TESObjectCELL* NewCell(const char* apName);
};

TESObjectCELL* TESDataHandler::NewCell(const char* apName)
{
    BSMemoryContext context(kContextCellCreate);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* pMemory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(TESObjectCELL), 0, false);
    TESObjectCELL* pCell = pMemory ? new (pMemory) TESObjectCELL() : 0;

    pCell->SetEditorID(apName);
    pCell->SetInterior(true);
    pCell->sCellFlags &= kCellFlagsMask;
    pCell->CreateCellData();

    unsigned int uiIndex = arrayInteriorCells.m_usSize;
    arrayInteriorCells.SetAt(uiIndex, pCell);

    pCell->SetAltered(true);
    return pCell;
}
}   // namespace ns_TESDataHandler_NewCell_char

// @f4 0x140112fb0
namespace ns_TESDataHandler_GetExtCellDataFromFileByEditorID {
// src: PC_PDB_2019 0x140112fb0 (function name, parameter names, local names)
// src: PDB 1.10.155 (class, member and method names, layouts)

class TESWorldSpace;
class TESObjectCELL;

extern uint32_t formEnumString_2_iFormString; // GRUP
extern uint32_t formEnumString_74_iFormString; // WRLD
extern uint32_t formEnumString_63_iFormString; // CELL

TESForm* TESForm_GetFormByNumericID(unsigned int auiFormID); // TESForm::GetFormByNumericID
ENUM_FORM_ID TESForm_GetFormTypeFromFormString(unsigned int auiFormString); // TESForm::GetFormTypeFromFormString

struct AutoMemContext
{
    AutoMemContext(uint32_t uiContext) : uiPreviousContext(etMemContextS_2)
    {
        etMemContextS_2 = uiContext;
    }
    ~AutoMemContext()
    {
        etMemContextS_2 = uiPreviousContext;
    }
    uint32_t uiPreviousContext;
};

struct FORM
{
    uint32_t uiFormType;
    uint32_t uiLength;
    uint32_t uiLabel;
    uint32_t uiFormID;
    uint32_t uiVersionControl;
    uint16_t usFormVersion;
    uint16_t usVCVersion;
};

struct FORM_GROUP
{
    uint32_t uiFormType;
    uint32_t uiGroupLength;
    uint32_t uiLabel;
    uint32_t uiGroupType;
    uint32_t uiStamp;
    uint32_t uiUnknown;
};

struct EXTERIOR_DATA_PERSIST
{
    int iCellX;
    int iCellY;
    uint32_t uiFlags;
};

class NiFile
{
public:
    enum OpenMode
    {
        kRead = 0
    };
};

class TESFile
{
public:
    bool OpenTES(NiFile::OpenMode aeMode, bool abLock);
    bool CloseTES(bool abForce);
    TESFile* GetIndexFile(unsigned int auiIndex);
    bool NextGroup();
    bool NextForm(bool abSkipIgnored);
    CHUNK_ID GetTESChunk();
    bool NextChunk();
    bool GetChunkData(char* apData);
    bool GetChunkData(void* apData, unsigned int auiSize);
    void AdjustFormIDFileIndex(unsigned int& auiFormID) const;
    bool GetOptimizedFile() const;

    uint8_t unknown000[0x29c];
    FORM m_currentform;
    CHUNK_ID m_currentchunkID;
    unsigned int m_actualChunkSize;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    struct iterator
    {
        iterator(T* apEntry) : pEntry(apEntry) {}
        bool operator!=(const iterator& arOther) const { return pEntry != arOther.pEntry; }
        iterator& operator++() { ++pEntry; return *this; }
        T& operator*() const { return *pEntry; }
        T* pEntry;
    };
    bool empty() const { return size == 0; }
    iterator begin() { return iterator(empty() ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(empty() ? 0 : static_cast<T*>(data) + size); }
    T& operator[](uint32_t uiIndex) { return static_cast<T*>(data)[uiIndex]; }
};

struct TESFileCollection
{
    BSTArray<TESFile*> Files;
    BSTArray<TESFile*> SmallFiles;

    TESFile* GetFile(uint32_t auiIndex)
    {
        TESFile* pFile = 0;
        if (auiIndex < Files.size)
            pFile = Files[auiIndex];
        return pFile;
    }
};

class TESWorldSpace : public TESForm
{
public:
    bool GetExtCellDataFromFileByEditorID(const char* apCellID, int& aiOutX, int& aiOutY);

    uint8_t unknown020[0x2d0 - sizeof(TESForm)];
};

bool GetExecutableDirectory(char* apPath, unsigned __int64 auiSize);

namespace NiPath
{
    void RemoveDotDots(char* apPath);
}

struct FixedStringBuffer260
{
    FixedStringBuffer260() : pString(0), uiLength(0) {}

    char acBuffer[0x108];
    char* pString;
    unsigned int uiLength;
};

int FormatFixedString260(FixedStringBuffer260* apBuffer, const char* apFormat, ...);

TESForm* TESForm_GetFormByEditorID_char(const char* apEditorID);

class BSFile
{
public:
    BSFile(const char* apName, NiFile::OpenMode aeMode, unsigned __int64 auiBufferSize, bool abTextMode);
    virtual ~BSFile();
    virtual bool Open(bool abWrite, bool abAppend);
    virtual unsigned __int64 GetLine(char* apBuffer, unsigned __int64 auiMaxBytes, wchar_t acMark);
    void Close();

    uint8_t data008[0x1a8];
};

namespace
{
    // Looks the cell up in the COCInfo.dat table next to the executable.
    // @f4-second-body 0x14011e020
    bool RunCOCInfoLookUp(const char* apCellID, int& aiOutX, int& aiOutY, TESWorldSpace*& apWorld)
    {
        bool bOpened = false;
        char acPath[260] = "";
        GetExecutableDirectory(acPath, 260);
        NiPath::RemoveDotDots(acPath);
        FixedStringBuffer260 kFileName;
        FormatFixedString260(&kFileName, "%sCOCInfo.dat", acPath);
        BSFile kFile(kFileName.pString ? kFileName.pString : "", NiFile::kRead, 0x2800, false);
        if (kFile.Open(false, false))
        {
            bOpened = true;
            while (!apWorld)
            {
                char acLine[0x400];
                if (!kFile.GetLine(acLine, 0x400, L'\n'))
                    break;
                char* pWorldID = strchr(acLine, '\t');
                if (pWorldID)
                {
                    *pWorldID = '\0';
                    char* pX = strchr(pWorldID + 1, '\t');
                    if (pX)
                    {
                        *pX = '\0';
                        char* pY = strchr(pX + 1, '\t');
                        if (pY)
                        {
                            *pY = '\0';
                            if (_stricmp(acLine, apCellID) == 0)
                            {
                                TESForm* pForm = TESForm_GetFormByEditorID_char(pWorldID + 1);
                                if (pForm && pForm->cFormType == 0x4a)
                                {
                                    apWorld = static_cast<TESWorldSpace*>(pForm);
                                    aiOutX = atoi(pX + 1);
                                    aiOutY = atoi(pY + 1);
                                }
                            }
                        }
                    }
                }
            }
            kFile.Close();
        }
        return bOpened;
    }
}

class TESDataHandler
{
public:
    TESWorldSpace* GetExtCellDataFromFileByEditorID(const char* apCellID, int& aiOutX, int& aiOutY);

    uint8_t unknown000[0x68];
    BSTArray<TESForm*> pFormArrayA[159];
    uint8_t unknownF50[0xfc0 - 0xf50];
    TESFileCollection CompiledFileCollection;
    uint8_t unknownFF0[0x1020 - 0xff0];
};

// src: PC_PDB_2019 0x140112fb0
TESWorldSpace* TESDataHandler::GetExtCellDataFromFileByEditorID(const char* apCellID, int& aiOutX, int& aiOutY)
{
    AutoMemContext kMemCtx(0x61);

    TESWorldSpace* pcellworld = 0;
    bool bContinueSearch = true; // Q14: whether the file search runs, kept for the bytes (the PDB lists no such local)
    unsigned int uiStartFile = 0; // first compiled file to search; read at several uses

    if (CompiledFileCollection.Files.size != 0 && CompiledFileCollection.GetFile(0)->GetOptimizedFile())
    {
        bContinueSearch = !RunCOCInfoLookUp(apCellID, aiOutX, aiOutY, pcellworld);
        if (!pcellworld && CompiledFileCollection.Files.size > 1)
        {
            uiStartFile = 1;
            bContinueSearch = true;
        }
    }

    if (bContinueSearch)
    {
        aiOutX = 0;
        aiOutY = 0;
        if (apCellID && apCellID[0] != '\0')
        {
            bool bHasOptimized = false; // Q14: whether any compiled file is optimized, kept for the bytes (the PDB lists no such local)
            for (unsigned int uiIndex = uiStartFile; uiIndex < CompiledFileCollection.Files.size; ++uiIndex)
            {
                TESFile* pFile = CompiledFileCollection.GetFile(uiIndex);
                if (pFile && pFile->GetOptimizedFile())
                {
                    bHasOptimized = true;
                    break;
                }
            }

            if (bHasOptimized)
            {
                for (BSTArray<TESForm*>::iterator it = pFormArrayA[74].begin(), itEnd = pFormArrayA[74].end(); it != itEnd; ++it)
                {
                    TESWorldSpace* pWorld = static_cast<TESWorldSpace*>(*it);
                    if (pWorld->GetExtCellDataFromFileByEditorID(apCellID, aiOutX, aiOutY))
                    {
                        pcellworld = pWorld;
                        if (pcellworld)
                            break;
                    }
                }
            }
            else
            {
                for (unsigned int uiFileIndex = uiStartFile; uiFileIndex < CompiledFileCollection.Files.size; ++uiFileIndex)
                {
                    TESFile* pFile = CompiledFileCollection.GetFile(uiFileIndex);
                    if (pFile && pFile->OpenTES(NiFile::kRead, false))
                    {
                        bool bFound = false; // whether the target group or cell was found in this file; read at several uses
                        FORM* pForm = &pFile->m_currentform;
                        while (pForm && !bFound)
                        {
                            bool bNext;
                            if (pForm->uiFormType == formEnumString_2_iFormString)
                            {
                                FORM_GROUP* pGroup = reinterpret_cast<FORM_GROUP*>(pForm);
                                if (pGroup->uiGroupType == 0 && pGroup->uiLabel == formEnumString_74_iFormString)
                                {
                                    bFound = true;
                                    bNext = pFile->NextForm(true);
                                }
                                else
                                {
                                    bNext = pFile->NextGroup();
                                }
                            }
                            else
                            {
                                bNext = pFile->NextForm(true);
                            }
                            if (!bNext)
                                break;
                            pForm = &pFile->m_currentform;
                        }

                        if (bFound)
                        {
                            bFound = false;
                            pForm = &pFile->m_currentform;
                            while (pForm && !bFound)
                            {
                                bool bNext = false;
                                if (pForm->uiFormType == formEnumString_74_iFormString)
                                {
                                    unsigned int iformID = pForm->uiFormID;
                                    unsigned int uiFileIndexByte = iformID >> 24;
                                    TESFile* pIndexFile = pFile->GetIndexFile(uiFileIndexByte + 1);
                                    if (!pIndexFile)
                                        pIndexFile = pFile;
                                    pIndexFile->AdjustFormIDFileIndex(iformID);
                                    pcellworld = dynamic_cast<TESWorldSpace*>(TESForm_GetFormByNumericID(iformID));
                                    bNext = pFile->NextForm(true);
                                }
                                else if (pForm->uiFormType == formEnumString_63_iFormString)
                                {
                                    CHUNK_ID eChunk = pFile->GetTESChunk();
                                    if (eChunk == static_cast<CHUNK_ID>(0x44494445)) // EDID
                                    {
                                        int iSize = static_cast<int>(pFile->m_actualChunkSize) + 1;
                                        MemoryManager::AutoScrapBuffer fileIDB(iSize, 8);
                                        char* pcBuffer = static_cast<char*>(fileIDB.pPtr);
                                        memset(pcBuffer, 0, iSize);
                                        pFile->GetChunkData(pcBuffer);
                                        if (_stricmp(pcBuffer, apCellID) == 0)
                                        {
                                            bFound = true;
                                            while (eChunk != static_cast<CHUNK_ID>(0))
                                            {
                                                if (eChunk == static_cast<CHUNK_ID>(0x434c4358)) // XCLC
                                                {
                                                    EXTERIOR_DATA_PERSIST data;
                                                    memset(&data, 0, sizeof(data));
                                                    pFile->GetChunkData(&data, sizeof(data));
                                                    aiOutX = data.iCellX;
                                                    aiOutY = data.iCellY;
                                                    break;
                                                }
                                                if (!pFile->NextChunk())
                                                    break;
                                                eChunk = pFile->GetTESChunk();
                                            }
                                        }
                                    }
                                    bNext = pFile->NextForm(true);
                                }
                                else if (pForm->uiFormType == formEnumString_2_iFormString)
                                {
                                    FORM_GROUP* pGroup = reinterpret_cast<FORM_GROUP*>(pForm);
                                    switch (pGroup->uiGroupType)
                                    {
                                    case 0:
                                        if (pGroup->uiLabel == formEnumString_74_iFormString)
                                        {
                                            bNext = pFile->NextForm(true);
                                        }
                                        else
                                        {
                                            TESForm_GetFormTypeFromFormString(pGroup->uiLabel);
                                            bNext = false;
                                        }
                                        break;
                                    case 1:
                                    case 4:
                                    case 5:
                                        bNext = pFile->NextForm(true);
                                        break;
                                    case 6:
                                        bNext = pFile->NextGroup();
                                        break;
                                    default:
                                        bNext = false;
                                        break;
                                    }
                                }
                                else
                                {
                                    bNext = false;
                                }

                                if (!bNext)
                                    break;
                                pForm = &pFile->m_currentform;
                            }
                        }

                        pFile->CloseTES(false);
                        if (bFound)
                            break;
                        pcellworld = 0;
                    }
                }
            }
        }
    }

    return pcellworld;
}
}   // namespace ns_TESDataHandler_GetExtCellDataFromFileByEditorID

// @f4 0x140113520
namespace ns_TESDataHandler_RunCellEditorIDLookUp {
// src: RTTI (TESDataHandler, TESFile), string "%sCOCInfo.dat". Lists the cells for the
// "center on cell" list: first the lines of COCInfo.dat beside the exe, else (or also
// when asked) the editor IDs of every cell record found in the plugin files.

extern const char string_2[];

class FixedStringBuffer260
{
public:
    char buffer[0x108];
    const char* text;
    uint32_t length;

    FixedStringBuffer260() : text(0), length(0) {}
    const char* c_str() const { return text ? text : string_2; }
};

int FormatFixedString260(FixedStringBuffer260* out, const char* format, ...);
bool GetExecutableDirectory(char* out, size_t size);
void NiPath_RemoveDotDots(char* path);

class BSFile_TESDataHandler_RunCellEditorIDLookUp
{
public:
    BSFile_TESDataHandler_RunCellEditorIDLookUp(const char* path, uint32_t mode, uint32_t bufferSize, bool flag) { BSFile_ctor_char_NiFile_OpenMode_u_int64_bool(path, mode, bufferSize, flag); }
    ~BSFile_TESDataHandler_RunCellEditorIDLookUp() { BSFile_dtor(); }
    void BSFile_ctor_char_NiFile_OpenMode_u_int64_bool(const char* path, uint32_t mode, uint32_t bufferSize, bool flag);
    void BSFile_dtor();
    bool BSFile_Open(void* a, void* b);
    void* BSFile_GetLine(char* out, uint32_t size, uint32_t delimiter);
    void BSFile_Close();

    uint8_t data[0x1b0];
};

struct ScrapBuffer
{
    char* data;
};

struct RecordHeader
{
    uint32_t type;
    uint32_t size;
    uint32_t label;
    uint32_t id;
};

struct TESFile
{
    uint8_t unk000[0x70];
    char filename[0x22c];        // +0x70
    RecordHeader current;        // +0x29c
    uint8_t unk2ac[0x2b8 - 0x2ac];
    uint32_t chunkSize;          // +0x2b8

    RecordHeader* GetCurrent() { return &current; }
};

extern uint32_t formEnumString_2_iFormString;
extern uint32_t formEnumString_74_iFormString;
extern uint32_t formEnumString_63_iFormString;

bool TESFile_GetOptimizedFile(TESFile* file);
bool TESFile_OpenTES_NiFile_OpenMode_bool(TESFile* file, void* a, void* b);
bool TESFile_CloseTES(TESFile* file, void* a);
bool TESFile_NextGroup(TESFile* file);
bool TESFile_NextForm(TESFile* file, bool a);
TESFile* TESFile_GetIndexFile(TESFile* file, uint32_t index);
void TESFile_AdjustFormIDFileIndex(TESFile* file, uint32_t* formID);
uint32_t TESFile_GetTESChunk(TESFile* file);
bool TESFile_GetChunkData_char(TESFile* file, char* out);
void MemoryManager_AutoScrapBuffer_ctor_u_int64_u_int64(ScrapBuffer* buffer, size_t size, uint32_t align);
void MemoryManager_AutoScrapBuffer_dtor(ScrapBuffer* buffer);
void TESForm_GetFormTypeFromFormString(uint32_t type);

class TESDataHandler_RunCellEditorIDLookUp_
{
public:
    struct FileArray
    {
        TESFile** data;
        uint32_t capacity;
        uint32_t pad0c;
        uint32_t size;

        TESFile* GetAt(uint32_t index) const
        {
            TESFile* result = 0;
            if (index < size)
                result = data[index];
            return result;
        }
    };

    uint8_t unk000[0xfc0];
    FileArray files;                 // +0xfc0
    uint32_t filesSize() const { return files.size; }

    TESFile* GetFile(uint32_t index) { return files.GetAt(index); }
    void ListCells(std::function<void(const char*, const char*)>& callback, bool scanFiles);
};

void TESDataHandler_RunCellEditorIDLookUp_::ListCells(std::function<void(const char*, const char*)>& callback, bool scanFiles)
{
    if (!filesSize() || TESFile_GetOptimizedFile(GetFile(0)))
    {
        char dir[0x104] = {0};
        GetExecutableDirectory(dir, sizeof(dir));
        NiPath_RemoveDotDots(dir);
        FixedStringBuffer260 path;
        FormatFixedString260(&path, "%sCOCInfo.dat", dir);
        BSFile_TESDataHandler_RunCellEditorIDLookUp file(path.c_str(), 0, 0x2800, false);
        if (file.BSFile_Open(0, 0))
        {
            scanFiles = false;
            char line[0x400];
            while (file.BSFile_GetLine(line, 0x400, '\n'))
            {
                char* tab = strchr(line, '\t');
                if (tab)
                    *tab = 0;
                callback(line, 0);
            }
            file.BSFile_Close();
        }
    }

    if (!scanFiles)
        return;

    for (uint32_t i = 0; i < filesSize(); ++i)
    {
        TESFile* file = GetFile(i);
        if (!file || !TESFile_OpenTES_NiFile_OpenMode_bool(file, 0, 0))
            continue;

        bool found = false;
        RecordHeader* header;
        while ((header = file->GetCurrent()) != 0 && !found)
        {
            bool ok;
            if (header->type == formEnumString_2_iFormString)
            {
                if (header->id == 0 && header->label == formEnumString_74_iFormString)
                {
                    found = true;
                    ok = TESFile_NextForm(file, found);
                }
                else
                    ok = TESFile_NextGroup(file);
            }
            else
                ok = TESFile_NextForm(file, true);
            if (!ok)
                break;
        }

        if (!found)
            continue;

        while ((header = file->GetCurrent()) != 0)
        {
            bool ok;
            uint32_t type = header->type;
            if (type == formEnumString_74_iFormString)
            {
                uint32_t formID = header->id;
                TESFile* owner = TESFile_GetIndexFile(file, (formID >> 24) + 1);
                if (!owner)
                    owner = file;
                TESFile_AdjustFormIDFileIndex(owner, &formID);
                ok = TESFile_NextForm(file, true);
            }
            else if (type == formEnumString_63_iFormString)
            {
                if (TESFile_GetTESChunk(file) == 0x44494445)
                {
                    int size = file->chunkSize + 1;
                    ScrapBuffer buffer;
                    MemoryManager_AutoScrapBuffer_ctor_u_int64_u_int64(&buffer, size, 8);
                    char* text = buffer.data;
                    memset(text, 0, size);
                    TESFile_GetChunkData_char(file, text);
                    callback(text, file->filename);
                    MemoryManager_AutoScrapBuffer_dtor(&buffer);
                }
                ok = TESFile_NextForm(file, true);
            }
            else if (type == formEnumString_2_iFormString)
            {
                switch (header->id)
                {
                case 0:
                    if (header->label != formEnumString_74_iFormString)
                    {
                        TESForm_GetFormTypeFromFormString(header->label);
                        goto next;
                    }
                    ok = TESFile_NextForm(file, true);
                    break;
                case 1:
                case 4:
                case 5:
                    ok = TESFile_NextForm(file, true);
                    break;
                case 6:
                    ok = TESFile_NextGroup(file);
                    break;
                default:
                    goto next;
                }
            }
            else
                break;
            if (!ok)
                break;
        }
next:
        TESFile_CloseTES(file, 0);
    }
}
}   // namespace ns_TESDataHandler_RunCellEditorIDLookUp

// @f4 0x140113b30
namespace ns_TESDataHandler_UnloadCell_TESObjectCELL {
// src: RTTI for TES. LoadCell is named for its cell state changes.
class TESObjectCELL;
class TES {
public:
    void LoadCell(TESObjectCELL* cell);
};
class TESWorldSpace;  // src: RTTI

// src: RTTI for TESObjectCELL. The two state bytes track completion of cell loading.
class TESObjectCELL {
public:
    enum CellFlag {
        kInterior = 1
    };

    std::aligned_storage<0x10, 8>::type formIdentity;
    enum FormFlagBit {
        kDeletedBit = 5,
        kSkipWorldUpdateBit = 13
    };
    uint32_t formFlags;
    std::aligned_storage<0x1C, 4>::type formAndName;
    BSSpinLock cellLock;
    uint64_t cellStateData;
    uint32_t cellFlags;
    bool loaded;
    bool loading;
    std::aligned_storage<0x82, 2>::type cellData;
    TESWorldSpace* worldSpace;
};

// src: reasoned names based on their use during cell loading.
struct ExteriorCellServices {
    std::aligned_storage<0x18, 8>::type serviceState;
    void* loadManager;
};

struct CellLoadSettings {
    std::aligned_storage<0x360, 8>::type settingsState;
    uint32_t flags;
    enum FlagBit {
        kThreadLoadFlagBit = 1
    };
};

struct CellLoadState {
    std::aligned_storage<0x100D, 1>::type loadState;
    bool deferLoadUpdate;
};

struct CellExtraDataQuery {
    bool* keepExtraData;
};

extern bool BSTaskThread_sDoPauseSleep;
extern ExteriorCellServices* tes_2;
extern CellLoadSettings* pSaveLoadGame_2;
extern void* BSTSingletonSDMBase_pinstanceS_15;
extern CellLoadState* BSTSingletonSDMBase_pinstanceS_17;
extern __declspec(thread) uint32_t etMemContextS_2;
extern __declspec(thread) uint32_t BGSSaveLoadGame_iThreadSpecificFlags;

// src: reasoned name for the thread memory context saved during cell loading.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t context) : previousContext(etMemContextS_2)
    {
        etMemContextS_2 = context;
    }

    ~ScopedMemoryContext()
    {
        etMemContextS_2 = previousContext;
    }

private:
    uint32_t previousContext;
};

void GridCellArray_ReleaseCell(void* manager);
void TESObjectCELL_Detach(TESObjectCELL* cell, bool load, bool initialize);
void ProcessLists_RemoveTempEffectsForCell(void* manager, TESObjectCELL* cell);
void ProcessLists_CleanUpHandleListsAndMaps(void* manager);
void* TESObjectCELL_GetLand(TESObjectCELL* cell);
void TESObjectLAND_UnLoadVertices(void* cellData);
void TESObjectCELL_ClearWaterObjects(TESObjectCELL* cell);
void TESObjectCELL_ClearReference3D(TESObjectCELL* cell);
void TESObjectCELL_ForEachReference_lambda_4760523d(TESObjectCELL* cell, CellExtraDataQuery* query);
bool HasLockedExtraDataType9(void* object);
void TESObjectCELL_SetLowestProcessToMiddleLow(TESObjectCELL* cell, bool preserve);
void TESObjectCELL_ChangeProcessLevel(TESObjectCELL* cell, bool useThreadLoadFlag, bool defer);
void TESObjectCELL_UnLoadAllTempData(TESObjectCELL* cell);
void TESObjectCELL_Clear3D(TESObjectCELL* cell);
void TESWorldSpace_UnLoadCell(TESWorldSpace* worldSpace, TESObjectCELL* cell);

void TES::LoadCell(TESObjectCELL* cell)
{
    if (!cell) {
        return;
    }
    const bool deleted = (static_cast<uint8_t>(cell->formFlags >> TESObjectCELL::kDeletedBit) & 1) != 0;
    if (deleted) {
        return;
    }

    BSTaskThread_sDoPauseSleep = true;
    {
        const uint32_t cellMemoryContext = 103;
        const ScopedMemoryContext memoryContext(cellMemoryContext);

        if (!(cell->cellFlags & TESObjectCELL::kInterior)) {
            GridCellArray_ReleaseCell(tes_2->loadManager);
        }

        bool clearThreadLoadFlag = false;
        const uint32_t threadLoadFlag = 1;
        if ((static_cast<uint8_t>(pSaveLoadGame_2->flags >> CellLoadSettings::kThreadLoadFlagBit) & 1)) {
            clearThreadLoadFlag = (BGSSaveLoadGame_iThreadSpecificFlags & threadLoadFlag) == 0;
            BGSSaveLoadGame_iThreadSpecificFlags |= threadLoadFlag;
        }

        TESObjectCELL_Detach(cell, true, true);
        ProcessLists_RemoveTempEffectsForCell(BSTSingletonSDMBase_pinstanceS_15, cell);
        ProcessLists_CleanUpHandleListsAndMaps(BSTSingletonSDMBase_pinstanceS_15);

        cell->loaded = true;
        if (!(cell->cellFlags & TESObjectCELL::kInterior) &&
            !(static_cast<uint8_t>(cell->formFlags >> TESObjectCELL::kSkipWorldUpdateBit) & 1)) {
            TESObjectLAND_UnLoadVertices(TESObjectCELL_GetLand(cell));
        }

        TESObjectCELL_ClearWaterObjects(cell);
        TESObjectCELL_ClearReference3D(cell);

        bool keepExtraData = false;
        CellExtraDataQuery query = { &keepExtraData };
        TESObjectCELL_ForEachReference_lambda_4760523d(cell, &query);
        if (!keepExtraData) {
            while (HasLockedExtraDataType9(cell)) {
                TESObjectCELL_SetLowestProcessToMiddleLow(cell, false);
            }
        }

        if (!BSTSingletonSDMBase_pinstanceS_17->deferLoadUpdate) {
            TESObjectCELL_ChangeProcessLevel(cell, (static_cast<uint8_t>(pSaveLoadGame_2->flags >> CellLoadSettings::kThreadLoadFlagBit) & 1) != 0, false);
        }

        TESObjectCELL_UnLoadAllTempData(cell);
        TESObjectCELL_Clear3D(cell);

        cell->loading = false;
        if (!(cell->cellFlags & TESObjectCELL::kInterior) &&
            !(static_cast<uint8_t>(cell->formFlags >> TESObjectCELL::kSkipWorldUpdateBit) & 1)) {
            TESWorldSpace_UnLoadCell(cell->worldSpace, cell);
        }

        if ((static_cast<uint8_t>(pSaveLoadGame_2->flags >> CellLoadSettings::kThreadLoadFlagBit) & 1)) {
            if (!clearThreadLoadFlag) {
                BGSSaveLoadGame_iThreadSpecificFlags |= threadLoadFlag;
            } else {
                BGSSaveLoadGame_iThreadSpecificFlags &= ~threadLoadFlag;
            }
        }

    }
    BSTaskThread_sDoPauseSleep = false;
}
}   // namespace ns_TESDataHandler_UnloadCell_TESObjectCELL

// @f4 0x1401140b0
#pragma push_macro("SLOT")
#pragma push_macro("SLOTS16")
#pragma push_macro("SLOTS2")
#pragma push_macro("SLOTS32")
#pragma push_macro("SLOTS4")
#pragma push_macro("SLOTS64")
#pragma push_macro("SLOTS8")
namespace ns_TESDataHandler_CreateReferenceAtLocation {
class Actor;
class AIProcess;
class BGSPrimitive;
class BSExtraData;
class NiAVObject;
class TESForm;
class TESBoundObject;
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;
class TBO_InstanceData;
class TESContainer;
class HandleManager;

class NiPoint3 {
public:
    float x, y, z;

    NiPoint3& operator=(const NiPoint3& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }
};

class __declspec(align(16)) NiMatrix3 {
    struct Row {
        float x, y, z, w;

        Row& operator=(const Row& row)
        {
            Set(row.x, row.y, row.z, row.w);
            return *this;
        }

        void Set(float newX, float newY, float newZ, float newW)
        {
            x = newX;
            y = newY;
            z = newZ;
            w = newW;
        }
    };

public:
    NiMatrix3& operator=(const NiMatrix3& matrix)
    {
        for (unsigned int i = 0; i < 3; ++i)
            rows[i] = matrix.rows[i];
        return *this;
    }

private:
    Row rows[3];
};

class NiUpdateData {
public:
    NiUpdateData() : deltaTime(0.0f), updateContext(nullptr), controllerContext(nullptr), flags(0) {}

private:
    float deltaTime;
    void* updateContext;
    void* controllerContext;
    uint32_t flags;
};

class NiAVObject {
public:
    static void* operator new(size_t size) throw();
    void Update(NiUpdateData& update);

    NiMatrix3& LocalRotate() { return localRotate; }
    NiPoint3& LocalTranslate() { return localTranslate; }

private:
    unsigned char objectState[0x30];
    NiMatrix3 localRotate;
    NiPoint3 localTranslate;
    float localScale;
    unsigned char sceneState[0x120 - 0x70];
};

class BSFadeNode : public NiAVObject {
public:
    BSFadeNode();

private:
    unsigned char nodeState[0x1c0 - sizeof(NiAVObject)];
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : value(0) {}
    explicit BSUntypedPointerHandle(uint32_t rawValue) : value(rawValue) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : value(other.value) {}

private:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    explicit BSPointerHandle(uint32_t value) : Handle(value) {}
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* object);
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> ObjectRefHandleManager;

class ExtraDataList {
public:
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount();
    TESForm* GetStartingWorldOrCell();
    void SetStartingWorldOrCellForRef(TESObjectREFR* reference);
    void SetPortalLinkedRoomRef(int index, ObjectRefHandle room);
    BSExtraData* AddExtra(BSExtraData* extra);
    TBO_InstanceData* CreateInstanceData(TESBoundObject* base, bool initialize);
    bool HasExtraData() const { return head != nullptr; }

private:
    long refCount;
    BSExtraData* head;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Acquire(T* object) { object->IncRefCount(); }
    template <class T> static void Release(T* object) { object->DecRefCount(); }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other) : object(other.object)
    {
        if (object)
            RefCount::Acquire(object);
    }

    ~BSTSmartPointer()
    {
        if (object)
            RefCount::Release(object);
    }

    const BSTSmartPointer& operator=(T* object);
    operator bool() const { return object != nullptr; }
    T* operator->() const { return object; }

private:
    T* object;
};

typedef BSTSmartPointer<ExtraDataList> ExtraDataPtr;

void* AllocateDefaultAlignedBytes(size_t size);

enum EXTRA_DATA_TYPE : uint8_t { kExtraPrimitive = 0x67 };

class BSExtraData {
public:
    virtual ~BSExtraData();

protected:
    explicit BSExtraData(EXTRA_DATA_TYPE type) : next(nullptr), flags(0), type(type) {}

private:
    BSExtraData* next;
    uint16_t flags;
    EXTRA_DATA_TYPE type;
};

class ExtraPrimitive : public BSExtraData {
public:
    static void* operator new(size_t size) throw() { return AllocateDefaultAlignedBytes(size); }

    explicit ExtraPrimitive(BGSPrimitive* primitive) : BSExtraData(kExtraPrimitive), primitive(primitive) {}
    virtual ~ExtraPrimitive();

private:
    BGSPrimitive* primitive;
};

enum ENUM_FORM_ID : uint8_t {
    kLight = 0x22,
    kNPC = 0x2d,
    kProjectile = 0x33,
    kHazard = 0x34,
    kActorReference = 0x41,
    kExplosion = 0x5a,
};

// These stand in for unrelated virtual functions preceding the operations used here.
#define SLOT(p) virtual void Reserved##p();
#define SLOTS2(p) SLOT(p##a) SLOT(p##b)
#define SLOTS4(p) SLOTS2(p##a) SLOTS2(p##b)
#define SLOTS8(p) SLOTS4(p##a) SLOTS4(p##b)
#define SLOTS16(p) SLOTS8(p##a) SLOTS8(p##b)
#define SLOTS32(p) SLOTS16(p##a) SLOTS16(p##b)
#define SLOTS64(p) SLOTS32(p##a) SLOTS32(p##b)

class TESForm {
public:
    SLOTS8(A) SLOTS4(B) SLOT(C)
    virtual bool AddChange(int flags);

    bool IsCreated() const;
    void SetFireOff(bool off);
    void SetDestructible(bool destructible);
    void SetDisabled(bool disabled);
    void SetInGameFormFlags(unsigned short flags, bool set);
    void SetTemporary();

    ENUM_FORM_ID GetFormType() const { return formType; }
    uint32_t GetFormID() const { return formID; }
    void SetFormFlags(uint32_t flags) { formFlags |= flags; }
    void ClearFormFlags(uint32_t flags) { formFlags &= ~flags; }

private:
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    ENUM_FORM_ID formType;
};

class TESBoundObject : public TESForm {};

class TESObjectLIGH : public TESBoundObject {
public:
    bool IsInitiallyOff() const { return (lightFlags >> 5) & 1; }

private:
    unsigned char lightComponents[0x154 - sizeof(TESBoundObject)];
    uint32_t lightFlags;
};

class TESActorBaseData {
public:
    bool GetUsesLeveledTemplate(unsigned int mask) const;
    void CalcTemplateForRef(TESObjectREFR* reference, bool loading);
    bool IgnoresStealthMeter() const { return (actorFlags >> 6) & 1; }

private:
    void* componentVtable;
    uint32_t actorFlags;
};

class TESActorBase : public TESBoundObject {
    unsigned char boundObjectState[0x68 - sizeof(TESBoundObject)];

public:
    TESActorBaseData actorData;
};

class TESNPC : public TESActorBase {};

class TESObjectCELL : public TESForm {
public:
    bool IsInterior() const { return cellFlags & 1; }
    void RemoveReference(TESObjectREFR* reference);
    void AddReference(TESObjectREFR* reference, bool loading);

private:
    unsigned char cellComponents[0x40 - sizeof(TESForm)];
    uint16_t cellFlags;
};

class TESWorldSpace : public TESForm {
public:
    TESObjectCELL* GetCellFromKey(unsigned int key) const;
    void AddToSky(TESObjectREFR* reference);
    void AddPersistentRef(TESObjectREFR* reference);
};

class TESObjectREFR : public TESForm {
public:
    SLOTS64(D) SLOTS8(E)
    virtual void SetSkyStaticRef(bool skyStatic);
    SLOTS16(F) SLOTS4(G)
    virtual void SetStartingPosition(const NiPoint3& position);
    SLOTS16(H) SLOTS8(I) SLOTS4(J)
    virtual void Set3D(NiAVObject* object, bool update);
    SLOTS2(K) SLOT(L)
    virtual NiAVObject* Get3D() const;
    SLOTS16(M) SLOTS8(N) SLOTS4(O) SLOT(P)
    virtual void SetObjectReference(TESBoundObject* base);
    SLOTS16(Q) SLOTS4(R)
    virtual void SetParentCell(TESObjectCELL* cell);

    static void* operator new(size_t size) throw();
    TESObjectREFR();
    explicit TESObjectREFR(ExtraDataPtr extra);
    TESForm* GetSpace() const;
    bool GetPermanentlyPersistent() const;
    void SetRefPersists(bool persistent);
    bool MustRefPersist(bool checkBase);
    void SetExtra(ExtraDataPtr extra);
    bool MustBeVisibleDistant();
    void SetVisibleDistant(bool visible);
    void SetLocationOnReference(const NiPoint3& position);
    void SetAngleOnReference(const NiPoint3& angles);
    void CalcLooseModRank();
    void UpdateCachedAttractFormFlag();
    void InitScripts();
    bool IsLeveledCreature() const;
    bool InitInventoryIfRequired(bool reset);
    void SetDroppedRef(bool dropped);
    bool IsSkyStaticRef() const;
    NiMatrix3& GetOrientation(NiMatrix3& result) const;
    bool IsFlightAvoidanceArea() const;

    TESObjectCELL* GetParentCell() const { return parentCell; }
    TESBoundObject* GetObjectReference() const { return objectReference; }
    const NiPoint3& GetLocation() const { return location; }
    ExtraDataList* GetExtraDataList() const { return extraList.operator->(); }

private:
    unsigned char referenceInterfaces[0xb8 - sizeof(TESForm)];
    TESObjectCELL* parentCell;
    NiPoint3 angles;
    float anglePadding;
    NiPoint3 location;
    float locationPadding;
    TESBoundObject* objectReference;
    unsigned char referenceState[0x100 - 0xe8];
    ExtraDataPtr extraList;
    unsigned char referenceTail[0x110 - 0x108];
};

class Actor : public TESObjectREFR {
public:
    SLOTS64(S) SLOTS4(T)
    virtual void SetActorStartingPosition();
    SLOTS8(U) SLOTS4(V) SLOTS2(W) SLOT(X)
    virtual void InitMovementController();

    explicit Actor(bool initialize);
    Actor(ExtraDataPtr extra, bool initialize);
    TESActorBase* GetActorBase() const;
    TESNPC* GetNPC() const;
    void CalculateGuard();
    void CalculateMount();
    void SetNotShowOnStealthMeter(bool hidden);
    bool ShouldCutNavmesh() const;
    bool HasEditorLocation();
    AIProcess* GetCurrentProcess() const { return currentProcess; }

private:
    unsigned char actorState[0x300 - sizeof(TESObjectREFR)];
    AIProcess* currentProcess;
    unsigned char actorTail[0x490 - 0x308];
};

#undef SLOTS64
#undef SLOTS32
#undef SLOTS16
#undef SLOTS8
#undef SLOTS4
#undef SLOTS2
#undef SLOT

static_assert(sizeof(TESForm) == 0x20, "form size");
static_assert(sizeof(TESObjectREFR) == 0x110, "reference size");
static_assert(sizeof(Actor) == 0x490, "actor size");
static_assert(sizeof(ExtraPrimitive) == 0x20, "primitive extra size");
static_assert(sizeof(BSFadeNode) == 0x1c0, "fade node size");

struct INSTANCE_FILTER {
    bool IsEmpty() const { return !level && !minimumRank && !maximumRank && !keywordCount; }

    uint32_t level;
    uint8_t minimumRank;
    uint8_t maximumRank;
    unsigned char filterData[0x20 - 6];
    uint32_t keywordCount;
};

namespace BGSMod {
namespace Template {
class Items {
public:
    static bool CreateInstanceDataForReference(TESObjectREFR* reference, const INSTANCE_FILTER* filter, bool useDefault);
};
}
}

struct NEW_REFR_DATA {
    virtual void OnReferenceCreated(TESObjectREFR* reference);

    NiPoint3 position;
    NiPoint3 rotation;
    TESBoundObject* baseObject;
    TESObjectCELL* cell;
    TESWorldSpace* worldSpace;
    TESObjectREFR* existingReference;
    BGSPrimitive* primitive;
    uint64_t portalLinkedRoom;
    ExtraDataPtr extraList;
    const INSTANCE_FILTER* instanceFilter;
    BSExtraData* instanceExtra;
    bool requestOptions[2];
    bool forcePersistent;
    bool clearCreationFlag;
    bool initScripts;
    bool initiallyDisabled;
};

class TESDataHandler {
public:
    ObjectRefHandle CreateReferenceAtLocation(NEW_REFR_DATA& data);
    ObjectRefHandle CreateProjectileAtLocation(TESBoundObject* base, const NiPoint3& position, const NiPoint3& rotation,
                                                TESObjectCELL* cell, TESWorldSpace* worldSpace);
    ObjectRefHandle CreateHazardAtLocation(TESBoundObject* base, const NiPoint3& position, TESObjectCELL* cell,
                                           TESWorldSpace* worldSpace, bool forcePersistent);
    ObjectRefHandle CreateExplosionAtLocation(TESBoundObject* base, const NiPoint3& position, const NiPoint3& rotation,
                                               TESObjectCELL* cell, TESWorldSpace* worldSpace);
};

class BGSDestructibleObjectForm {
public:
    static bool IsDestructible(TESForm* base);
};

class TES {
public:
    bool IsCellLoaded(TESObjectCELL* cell, bool ignoreBuffered);
};

struct BGSChangeFlags {
    uint32_t value;
};

class BGSSaveLoadGame {
public:
    bool GetChange(TESForm* form, BGSChangeFlags flags);
};

enum RESET_3D_FLAGS { kUpdatePlacement3D = 0x41 };

class AIProcess {
public:
    void Set3DUpdateFlag(RESET_3D_FLAGS flags);
};

class bhkNPCollisionObject {
public:
    static void ResetSim(NiAVObject* object, bool reset);
};

enum MEM_CONTEXT { kReferenceMemoryContext = 0x64, kActorMemoryContext = 0x65 };
extern __declspec(thread) MEM_CONTEXT etMemContextS_2;
struct SaveLoadControlFlags {
    uint32_t flags;

    bool IsRestoringReferences() const volatile { return (flags >> 3) & 1; }
};
extern __declspec(thread) volatile SaveLoadControlFlags BGSSaveLoadGame_iThreadSpecificFlags;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previous(etMemContextS_2) { etMemContextS_2 = context; }
    ~AutoMemContext() { etMemContextS_2 = previous; }

private:
    MEM_CONTEXT previous;
};

extern TESBoundObject* pPortalMarker; // Portal marker base.
extern TESBoundObject* pBoundMarker_2;
extern TESBoundObject* pPlaneMarker;
extern TESBoundObject* pDoorMarker;
extern TESBoundObject* pTravelMarker;
extern TESBoundObject* pXMarker_2;
extern TESBoundObject* pXMarkerHeading;
extern TESBoundObject* pMapMarker_2;
extern TESBoundObject* pSplineEndpointMarker; // Workshop wire base.
extern TES* tes_2;
extern BGSSaveLoadGame* pSaveLoadGame_2;
extern const NiPoint3 NiPoint3_ZERO_2; // Zero position.

extern "C" bool TESObjectREFR_GetRefPersists(TESObjectREFR* reference); // Query the persistent-reference flag.
extern "C" void TESForm_SetObstacle(TESForm* form, bool obstacle); // Set the navmesh obstacle flag.
extern "C" TESContainer* TESObjectREFR_HasContainer(TESObjectREFR* reference); // Query the container component.

inline Actor* AsActor(TESObjectREFR* reference)
{
    return reference->GetFormType() == kActorReference ? static_cast<Actor*>(reference) : nullptr;
}

// src: shared game symbol, WorldToCellCoord.
inline float FloorWorldCoordinate(float value)
{
    const float integral = static_cast<float>(static_cast<int>(value));
    return value - integral >= 0.0f ? integral : integral - 1.0f;
}

inline int WorldToCellCoord(float value)
{
    return static_cast<int>(FloorWorldCoordinate(value)) >> 12;
}

inline unsigned int CellKey(int16_t x, int16_t y)
{
    return (static_cast<uint32_t>(x) << 16) | static_cast<uint16_t>(y);
}

// src: shared game symbol, CreateReferenceAtLocation.
ObjectRefHandle TESDataHandler::CreateReferenceAtLocation(NEW_REFR_DATA& data)
{
    AutoMemContext memoryContext(kReferenceMemoryContext);
    TESObjectREFR* reference = nullptr;
    if (data.cell && !data.cell->IsInterior())
        data.cell = nullptr;

    TESObjectCELL* cell = data.cell;
    if (cell)
        data.worldSpace = nullptr;

    if (data.baseObject && (cell || data.worldSpace)) {
        if (TESWorldSpace* worldSpace = data.worldSpace) {
            const int x = WorldToCellCoord(data.position.x);
            const int y = WorldToCellCoord(data.position.y);
            cell = worldSpace->GetCellFromKey(CellKey(static_cast<int16_t>(x), static_cast<int16_t>(y)));
        }

        bool persistent;
        if (TESObjectREFR* existingReference = data.existingReference) {
            if (!BGSSaveLoadGame_iThreadSpecificFlags.IsRestoringReferences()) {
                TESForm* oldSpace = existingReference->GetSpace();
                if (oldSpace && !AsActor(data.existingReference) && !data.existingReference->GetExtraDataList()->GetStartingWorldOrCell()) {
                    TESForm* newSpace = data.cell ? static_cast<TESForm*>(data.cell) : data.worldSpace;
                    if (oldSpace != newSpace)
                        data.existingReference->GetExtraDataList()->SetStartingWorldOrCellForRef(data.existingReference);
                }
                TESObjectCELL* previousCell = data.existingReference->GetParentCell();
                if (previousCell && cell != previousCell && !data.existingReference->GetPermanentlyPersistent())
                    data.existingReference->AddChange(8);
            }

            persistent = TESObjectREFR_GetRefPersists(data.existingReference);
            data.existingReference->SetRefPersists(false);
            if (TESObjectCELL* previousCell = data.existingReference->GetParentCell())
                previousCell->RemoveReference(data.existingReference);
            reference = data.existingReference;
            if (!reference->GetObjectReference())
                reference->SetObjectReference(data.baseObject);
            if (data.forcePersistent || reference->MustRefPersist(true))
                persistent = true;
        } else {
            switch (data.baseObject->GetFormType()) {
            case kNPC: {
                AutoMemContext actorMemoryContext(kActorMemoryContext);
                if (!data.extraList) {
                    reference = new Actor(true);
                } else {
                    reference = new Actor(data.extraList, true);
                    data.extraList = nullptr;
                }
                data.rotation.x = data.rotation.y = 0.0f;
                break;
            }
            case kProjectile:
                return CreateProjectileAtLocation(data.baseObject, data.position, data.rotation, data.cell, data.worldSpace);
            case kHazard:
                return CreateHazardAtLocation(data.baseObject, data.position, data.cell, data.worldSpace, data.forcePersistent);
            case kExplosion:
                return CreateExplosionAtLocation(data.baseObject, data.position, data.rotation, data.cell, data.worldSpace);
            default:
                if (!data.extraList) {
                    reference = new TESObjectREFR;
                } else {
                    reference = new TESObjectREFR(data.extraList);
                    data.extraList = nullptr;
                }
                break;
            }

            if (data.extraList)
                reference->SetExtra(data.extraList);
            ObjectRefHandleManager::CreateHandle(reference);
            if (data.baseObject == pPortalMarker && data.portalLinkedRoom)
                reference->GetExtraDataList()->SetPortalLinkedRoomRef(0, ObjectRefHandle(static_cast<uint32_t>(data.portalLinkedRoom)));
            reference->SetObjectReference(data.baseObject);
            if (data.primitive)
                reference->GetExtraDataList()->AddExtra(new ExtraPrimitive(data.primitive));
            if (reference->MustBeVisibleDistant())
                reference->SetVisibleDistant(true);
            persistent = data.forcePersistent || reference->MustRefPersist(true);
            if (data.baseObject->GetFormType() == kLight) {
                reference->SetFireOff(static_cast<TESObjectLIGH*>(data.baseObject)->IsInitiallyOff());
                reference->SetFormFlags(0x100);
            }
        }

        reference->SetLocationOnReference(data.position);
        reference->SetAngleOnReference(data.rotation);
        if (Actor* actor = AsActor(reference)) {
            if (!actor->GetActorBase()->IsCreated() && actor->GetActorBase()->actorData.GetUsesLeveledTemplate(~0u)) {
                actor->SetParentCell(cell);
                actor->GetActorBase()->actorData.CalcTemplateForRef(actor, false);
                actor->SetParentCell(nullptr);
            } else {
                actor->CalculateGuard();
                actor->CalculateMount();
                actor->SetNotShowOnStealthMeter(actor->GetNPC() && actor->GetNPC()->actorData.IgnoresStealthMeter());
            }
            if (actor->ShouldCutNavmesh())
                TESForm_SetObstacle(actor, true);
            actor->InitMovementController();
        }
        if (reference->GetFormID() >= 0xff000000)
            reference->AddChange(0);
        if (BGSDestructibleObjectForm::IsDestructible(reference->GetObjectReference()))
            reference->SetDestructible(true);
        if (data.instanceExtra) {
            reference->GetExtraDataList()->AddExtra(data.instanceExtra);
        } else {
            const INSTANCE_FILTER* filter = data.instanceFilter;
            BGSMod::Template::Items::CreateInstanceDataForReference(reference, filter, !filter || filter->IsEmpty());
        }
        reference->GetExtraDataList()->CreateInstanceData(reference->GetObjectReference(), true);
        reference->CalcLooseModRank();
        reference->UpdateCachedAttractFormFlag();
        if (data.initScripts)
            reference->InitScripts();
        if (data.initiallyDisabled)
            reference->SetDisabled(true);
        data.OnReferenceCreated(reference);

        if (!cell) {
            reference->Set3D(nullptr, true);
            reference->SetRefPersists(true);
            if (!data.existingReference)
                reference->SetInGameFormFlags(0x40, true);
            data.worldSpace->AddPersistentRef(reference);
            if (!reference->IsLeveledCreature() && TESObjectREFR_HasContainer(reference))
                reference->InitInventoryIfRequired(false);
        } else {
            if (tes_2->IsCellLoaded(cell, false)) {
                TESBoundObject* base = data.baseObject;
                if (base == pBoundMarker_2 || base == pPlaneMarker || base == pDoorMarker || base == pTravelMarker ||
                    base == pXMarker_2 || base == pXMarkerHeading || base == pMapMarker_2)
                    reference->Set3D(new BSFadeNode, true);
            }
            reference->SetParentCell(cell);
            if (TESObjectREFR_HasContainer(reference))
                reference->InitInventoryIfRequired(false);
            reference->SetParentCell(nullptr);
            reference->SetDroppedRef(true);
            cell->AddReference(reference, false);
            if (reference->IsSkyStaticRef()) {
                reference->SetSkyStaticRef(true);
                if (!data.existingReference)
                    reference->SetInGameFormFlags(0x40, true);
            } else {
                reference->SetRefPersists(persistent);
                if (persistent && !data.existingReference)
                    reference->SetInGameFormFlags(0x40, true);
            }

            if (NiAVObject* object = reference->Get3D()) {
                object->LocalTranslate() = reference->GetLocation();
                NiMatrix3 orientation;
                object->LocalRotate() = reference->GetOrientation(orientation);
                bhkNPCollisionObject::ResetSim(object, true);
                NiUpdateData update;
                object->Update(update);
                if (Actor* actor = AsActor(reference)) {
                    BGSChangeFlags changes = {0x08000020};
                    if (actor->GetCurrentProcess() && !pSaveLoadGame_2->GetChange(reference, changes))
                        actor->GetCurrentProcess()->Set3DUpdateFlag(kUpdatePlacement3D);
                }
            }
        }

        if (reference->IsFlightAvoidanceArea() && data.worldSpace) {
            reference->SetFormFlags(0x2000);
            reference->SetSkyStaticRef(true);
            data.worldSpace->AddToSky(reference);
        }
        reference->SetStartingPosition(NiPoint3_ZERO_2);
        if (Actor* actor = AsActor(reference)) {
            if (!actor->HasEditorLocation())
                actor->SetActorStartingPosition();
            actor->InitMovementController();
        }
    }

    if (!data.existingReference && reference && data.clearCreationFlag)
        reference->ClearFormFlags(0x200000);
    if (data.baseObject == pSplineEndpointMarker && reference)
        reference->SetTemporary();
    if (reference && reference->GetExtraDataList()->HasExtraData())
        reference->AddChange(0x400);
    return ObjectRefHandleManager::CreateHandle(reference);
}
}   // namespace ns_TESDataHandler_CreateReferenceAtLocation
#pragma pop_macro("SLOT")
#pragma pop_macro("SLOTS16")
#pragma pop_macro("SLOTS2")
#pragma pop_macro("SLOTS32")
#pragma pop_macro("SLOTS4")
#pragma pop_macro("SLOTS64")
#pragma pop_macro("SLOTS8")

// @f4 0x140114e60
namespace ns_TESDataHandler_CreateProjectileAtLocation {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& p) {
        x = p.x; y = p.y; z = p.z;
        return *this;
    }
};
class TESBoundObject {
public:
    char formData[0x1a];
    unsigned char formType;
};
class BGSProjectile : public TESBoundObject {};
class TESObjectREFR;
class TESObjectCELL;
class TESWorldSpace;
class InstanceData {
public:
    virtual ~InstanceData();
    long refCount;
    void DecRefCount() {
        unsigned remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0)
            delete this;
    }
};
struct WeaponInstance {
    void* object;
    InstanceData* instance;
    ~WeaponInstance() {
        InstanceData* old = instance;
        if (old)
            old->DecRefCount();
    }
};
class ProjectileLaunchData {
public:
    ProjectileLaunchData();
    NiPoint3 origin, contactNormal;
    BGSProjectile* projectileBase;
    TESObjectREFR* shooter;
    class CombatController* shooterCombatController;
    WeaponInstance fromWeapon;
    class TESAmmo* fromAmmo;
    unsigned equipIndex;
    float zAngle, xAngle, yAngle;
    TESObjectREFR* homingTarget;
    TESObjectCELL* parentCell;
    class MagicItem* spell;
    int castingSource;
    class AlchemyItem* poison;
    int area;
    float power, scale, coneOfFireRadiusMult;
    int targetLimb;
    bool alwaysHit, noDamageOutsideCombat, autoAim, useOrigin, deferInitialization, tracer,
         forceConeOfFire, intentionalMiss, allow3D, penetrates, ignoreNearCollisions;
};
extern unsigned BSUntypedPointerHandle_21_5_hNull;
template<int Bits, int Age> class BSUntypedPointerHandle {
public:
    unsigned value;
    BSUntypedPointerHandle() : value(BSUntypedPointerHandle_21_5_hNull) {}
};
template<class T, class H = BSUntypedPointerHandle<21,5> > class BSPointerHandle : public H {};
class Projectile {
public:
    static BSPointerHandle<Projectile> Launch(const ProjectileLaunchData&);
};
extern TESObjectCELL* TESWorldSpace_GetCellFromKey(TESWorldSpace const*, unsigned);
static inline float FloorToFloat(float value) {
    float t = static_cast<float>(static_cast<int>(value));
    return value - t >= 0.0f ? t : t - 1.0f;
}
class TESDataHandler {
public:
    BSPointerHandle<TESObjectREFR> CreateProjectileAtLocation(TESBoundObject*, const NiPoint3&, const NiPoint3&, TESObjectCELL*, TESWorldSpace*);
};

// src: PC_PDB_2019 0x140114e60
BSPointerHandle<TESObjectREFR> TESDataHandler::CreateProjectileAtLocation(
        TESBoundObject* apObject, const NiPoint3& aLocation, const NiPoint3& aDirection,
        TESObjectCELL* apInterior, TESWorldSpace* apWorld) {
    BSPointerHandle<TESObjectREFR> result;
    if (apObject && apObject->formType == 0x33) {
        TESObjectCELL* cell;
        if (apWorld) {
            short x = static_cast<short>(static_cast<int>(FloorToFloat(aLocation.x)) >> 12);
            short y = static_cast<short>(static_cast<int>(FloorToFloat(aLocation.y)) >> 12);
            cell = TESWorldSpace_GetCellFromKey(apWorld, (static_cast<unsigned>(x) << 16) | static_cast<unsigned short>(y));
        } else {
            cell = apInterior;
        }
        if (cell) {
            ProjectileLaunchData data;
            data.origin = aLocation;
            data.projectileBase = static_cast<BGSProjectile*>(apObject);
            data.xAngle = aDirection.x;
            data.zAngle = aDirection.z;
            data.parentCell = cell;
            result.value = Projectile::Launch(data).value;
        }
    }
    return result;
}
}   // namespace ns_TESDataHandler_CreateProjectileAtLocation

// @f4 0x140115440
namespace ns_TESDataHandler_RemoveListFile {
class TESFile {
public:
  ~TESFile();
  static void operator delete(void *p);
};
typedef BSSimpleList<TESFile *> FileList;
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *, unsigned *);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);
inline void TESFile::operator delete(void *p) {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
}
extern void BSSimpleList_TESFile_RemoveAll(FileList *, void *, void *);
struct FileArray : BSTArrayHeapAllocator, BSTArrayBase {};
struct TESFileCollection {
  FileArray files, smallFiles;
  bool Remove(TESFile *file);
};
extern bool RemoveFirstEqual_TESFile_BSTArrayHeapAllocator_TESFile(FileArray &, TESFile *const &);
inline bool TESFileCollection::Remove(TESFile *file) {
  if (RemoveFirstEqual_TESFile_BSTArrayHeapAllocator_TESFile(files, file))
    return true;
  return RemoveFirstEqual_TESFile_BSTArrayHeapAllocator_TESFile(smallFiles, file);
}
extern __declspec(thread) unsigned etMemContextS_2;
class TESDataHandler {
  void*unk0;void*unk8;void*unk10;void*unk18;void*unk20;void*unk28;void*unk30;void*unk38;void*unk40;void*unk48;void*unk50;void*unk58;void*unk60;void*unk68;void*unk70;void*unk78;void*unk80;void*unk88;void*unk90;void*unk98;void*unka0;void*unka8;void*unkb0;void*unkb8;void*unkc0;void*unkc8;void*unkd0;void*unkd8;void*unke0;void*unke8;void*unkf0;void*unkf8;void*unk100;void*unk108;void*unk110;void*unk118;void*unk120;void*unk128;void*unk130;void*unk138;void*unk140;void*unk148;void*unk150;void*unk158;void*unk160;void*unk168;void*unk170;void*unk178;void*unk180;void*unk188;void*unk190;void*unk198;void*unk1a0;void*unk1a8;void*unk1b0;void*unk1b8;void*unk1c0;void*unk1c8;void*unk1d0;void*unk1d8;void*unk1e0;void*unk1e8;void*unk1f0;void*unk1f8;void*unk200;void*unk208;void*unk210;void*unk218;void*unk220;void*unk228;void*unk230;void*unk238;void*unk240;void*unk248;void*unk250;void*unk258;void*unk260;void*unk268;void*unk270;void*unk278;void*unk280;void*unk288;void*unk290;void*unk298;void*unk2a0;void*unk2a8;void*unk2b0;void*unk2b8;void*unk2c0;void*unk2c8;void*unk2d0;void*unk2d8;void*unk2e0;void*unk2e8;void*unk2f0;void*unk2f8;void*unk300;void*unk308;void*unk310;void*unk318;void*unk320;void*unk328;void*unk330;void*unk338;void*unk340;void*unk348;void*unk350;void*unk358;void*unk360;void*unk368;void*unk370;void*unk378;void*unk380;void*unk388;void*unk390;void*unk398;void*unk3a0;void*unk3a8;void*unk3b0;void*unk3b8;void*unk3c0;void*unk3c8;void*unk3d0;void*unk3d8;void*unk3e0;void*unk3e8;void*unk3f0;void*unk3f8;void*unk400;void*unk408;void*unk410;void*unk418;void*unk420;void*unk428;void*unk430;void*unk438;void*unk440;void*unk448;void*unk450;void*unk458;void*unk460;void*unk468;void*unk470;void*unk478;void*unk480;void*unk488;void*unk490;void*unk498;void*unk4a0;void*unk4a8;void*unk4b0;void*unk4b8;void*unk4c0;void*unk4c8;void*unk4d0;void*unk4d8;void*unk4e0;void*unk4e8;void*unk4f0;void*unk4f8;void*unk500;void*unk508;void*unk510;void*unk518;void*unk520;void*unk528;void*unk530;void*unk538;void*unk540;void*unk548;void*unk550;void*unk558;void*unk560;void*unk568;void*unk570;void*unk578;void*unk580;void*unk588;void*unk590;void*unk598;void*unk5a0;void*unk5a8;void*unk5b0;void*unk5b8;void*unk5c0;void*unk5c8;void*unk5d0;void*unk5d8;void*unk5e0;void*unk5e8;void*unk5f0;void*unk5f8;void*unk600;void*unk608;void*unk610;void*unk618;void*unk620;void*unk628;void*unk630;void*unk638;void*unk640;void*unk648;void*unk650;void*unk658;void*unk660;void*unk668;void*unk670;void*unk678;void*unk680;void*unk688;void*unk690;void*unk698;void*unk6a0;void*unk6a8;void*unk6b0;void*unk6b8;void*unk6c0;void*unk6c8;void*unk6d0;void*unk6d8;void*unk6e0;void*unk6e8;void*unk6f0;void*unk6f8;void*unk700;void*unk708;void*unk710;void*unk718;void*unk720;void*unk728;void*unk730;void*unk738;void*unk740;void*unk748;void*unk750;void*unk758;void*unk760;void*unk768;void*unk770;void*unk778;void*unk780;void*unk788;void*unk790;void*unk798;void*unk7a0;void*unk7a8;void*unk7b0;void*unk7b8;void*unk7c0;void*unk7c8;void*unk7d0;void*unk7d8;void*unk7e0;void*unk7e8;void*unk7f0;void*unk7f8;void*unk800;void*unk808;void*unk810;void*unk818;void*unk820;void*unk828;void*unk830;void*unk838;void*unk840;void*unk848;void*unk850;void*unk858;void*unk860;void*unk868;void*unk870;void*unk878;void*unk880;void*unk888;void*unk890;void*unk898;void*unk8a0;void*unk8a8;void*unk8b0;void*unk8b8;void*unk8c0;void*unk8c8;void*unk8d0;void*unk8d8;void*unk8e0;void*unk8e8;void*unk8f0;void*unk8f8;void*unk900;void*unk908;void*unk910;void*unk918;void*unk920;void*unk928;void*unk930;void*unk938;void*unk940;void*unk948;void*unk950;void*unk958;void*unk960;void*unk968;void*unk970;void*unk978;void*unk980;void*unk988;void*unk990;void*unk998;void*unk9a0;void*unk9a8;void*unk9b0;void*unk9b8;void*unk9c0;void*unk9c8;void*unk9d0;void*unk9d8;void*unk9e0;void*unk9e8;void*unk9f0;void*unk9f8;void*unka00;void*unka08;void*unka10;void*unka18;void*unka20;void*unka28;void*unka30;void*unka38;void*unka40;void*unka48;void*unka50;void*unka58;void*unka60;void*unka68;void*unka70;void*unka78;void*unka80;void*unka88;void*unka90;void*unka98;void*unkaa0;void*unkaa8;void*unkab0;void*unkab8;void*unkac0;void*unkac8;void*unkad0;void*unkad8;void*unkae0;void*unkae8;void*unkaf0;void*unkaf8;void*unkb00;void*unkb08;void*unkb10;void*unkb18;void*unkb20;void*unkb28;void*unkb30;void*unkb38;void*unkb40;void*unkb48;void*unkb50;void*unkb58;void*unkb60;void*unkb68;void*unkb70;void*unkb78;void*unkb80;void*unkb88;void*unkb90;void*unkb98;void*unkba0;void*unkba8;void*unkbb0;void*unkbb8;void*unkbc0;void*unkbc8;void*unkbd0;void*unkbd8;void*unkbe0;void*unkbe8;void*unkbf0;void*unkbf8;void*unkc00;void*unkc08;void*unkc10;void*unkc18;void*unkc20;void*unkc28;void*unkc30;void*unkc38;void*unkc40;void*unkc48;void*unkc50;void*unkc58;void*unkc60;void*unkc68;void*unkc70;void*unkc78;void*unkc80;void*unkc88;void*unkc90;void*unkc98;void*unkca0;void*unkca8;void*unkcb0;void*unkcb8;void*unkcc0;void*unkcc8;void*unkcd0;void*unkcd8;void*unkce0;void*unkce8;void*unkcf0;void*unkcf8;void*unkd00;void*unkd08;void*unkd10;void*unkd18;void*unkd20;void*unkd28;void*unkd30;void*unkd38;void*unkd40;void*unkd48;void*unkd50;void*unkd58;void*unkd60;void*unkd68;void*unkd70;void*unkd78;void*unkd80;void*unkd88;void*unkd90;void*unkd98;void*unkda0;void*unkda8;void*unkdb0;void*unkdb8;void*unkdc0;void*unkdc8;void*unkdd0;void*unkdd8;void*unkde0;void*unkde8;void*unkdf0;void*unkdf8;void*unke00;void*unke08;void*unke10;void*unke18;void*unke20;void*unke28;void*unke30;void*unke38;void*unke40;void*unke48;void*unke50;void*unke58;void*unke60;void*unke68;void*unke70;void*unke78;void*unke80;void*unke88;void*unke90;void*unke98;void*unkea0;void*unkea8;void*unkeb0;void*unkeb8;void*unkec0;void*unkec8;void*unked0;void*unked8;void*unkee0;void*unkee8;void*unkef0;void*unkef8;void*unkf00;void*unkf08;void*unkf10;void*unkf18;void*unkf20;void*unkf28;void*unkf30;void*unkf38;void*unkf40;void*unkf48;void*unkf50;void*unkf58;void*unkf60;void*unkf68;void*unkf70;void*unkf78;void*unkf80;void*unkf88;void*unkf90;void*unkf98;void*unkfa0;void*unkfa8;
  FileList listFiles;
  TESFileCollection CompiledFileCollection;

public:
  bool RemoveListFile(TESFile *apFile);
};
struct FileContext {
  unsigned previous;
  FileContext() : previous(etMemContextS_2) { etMemContextS_2 = 97; }
  ~FileContext() { etMemContextS_2 = previous; }
};
// src: PC_PDB_2019 0x140115440
bool TESDataHandler::RemoveListFile(TESFile *apFile) {
  FileContext context;
  FileList *prev = 0;
  FileList *node = &listFiles;
  while (node ? node->m_item != 0 : false) {
    TESFile *item = node->m_item;
    if (apFile == item) {
      FileList *next = node->m_pkNext;
      if (!node->m_pkNext && prev) {
        if (apFile) {
          FileList *firstNext = prev->m_pkNext;
          if (firstNext || prev->m_item) {
            FileList *current = prev, *before = prev;
            for (; current; before = current, current = current->m_pkNext) {
              if (current->m_item != apFile)
                continue;
              if (current == prev) {
                if (firstNext) {
                  prev->m_pkNext = firstNext->m_pkNext;
                  prev->m_item = firstNext->m_item;
                  firstNext->m_pkNext = 0;
                  BSSimpleList_TESFile_RemoveAll(firstNext, 0, 0);
                  if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                  MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, firstNext, false);
                } else
                  prev->m_item = 0;
              } else {
                before->m_pkNext = current->m_pkNext;
                current->m_pkNext = 0;
                BSSimpleList_TESFile_RemoveAll(current, 0, 0);
                if (MemoryManager_Instance_uiinitFence != 2)
                  MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, current, false);
              }
              break;
            }
          }
        }
      } else if (node->m_pkNext) {
        node->m_pkNext = next->m_pkNext;
        node->m_item = next->m_item;
        next->m_pkNext = 0;
        BSSimpleList_TESFile_RemoveAll(next, 0, 0);
        if (MemoryManager_Instance_uiinitFence != 2)
          MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, next, false);
      } else
        node->m_item = 0;

      CompiledFileCollection.Remove(apFile);
      delete (item ? apFile : apFile);

      return true;
    }
    prev = node;
    node = node->m_pkNext;
  }

  return false;
}
}   // namespace ns_TESDataHandler_RemoveListFile

// @f4 0x140115990
namespace ns_TESDataHandler_BuildFileList {
extern __declspec(thread) unsigned etMemContextS_2;
extern const char BSSystemDir_cSep;

struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned id) : previous(etMemContextS_2) { etMemContextS_2 = id; }
  ~MemoryContext() { etMemContextS_2 = previous; }
};

class FixedLengthMemoryManagementPol;
template <class T, int N, class Pol> class BSStringT {
public:
  T storage[N];
  T *pString;
  unsigned short sLen;
  unsigned short sMaxLen;
  BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
  int SPrintF(const char *, ...);
  const char *c_str() const { return pString ? pString : ""; }
};

class BSFixedString {
public:
  const char *QString() const;
  void *data;
};

struct FixedStringArray : BSTArrayHeapAllocator, BSTArrayBase {
  struct iterator {
    BSFixedString *current;
    iterator(BSFixedString *p) : current(p) {}
    BSFixedString *operator->() const { return current; }
    iterator &operator++() {
      ++current;
      return *this;
    }
    bool operator!=(const iterator &other) const {
      return current != other.current;
    }
  };
  iterator begin() { return !size ? 0 : static_cast<BSFixedString *>(data); }
  iterator end() {
    return !size ? 0 : static_cast<BSFixedString *>(data) + size;
  }
};

class BSSystemUtility {
public:
  static BSSystemUtility &QInstance();
};

class BSGameDataSystemUtility {
public:
  virtual ~BSGameDataSystemUtility();
  static BSGameDataSystemUtility &QInstance();
  char platformState[0x444];
  char cRootPath[0x27c];
  FixedStringArray DLCPackages;
};

class NiFile {
public:
  enum OpenMode { READ_ONLY };
};

class BSSystemFile {
public:
  enum AccessMode { Read };
  enum OpenMode { OpenExisting };
  unsigned uiFlags;
  void *hFile;
  BSSystemFile(const char *, AccessMode, OpenMode, bool, unsigned __int64,
               bool);
  ~BSSystemFile();
};

enum TES_RETURN_CODE { TES_OK };

class TESFile {
public:
  char headerState[0x70];
  char m_Filename[260];
  char m_Path[260];
  char bufferAndFormState[0x3c0 - 0x278];
  TESFile(const char *, const char *, unsigned, NiFile::OpenMode, TESFile *);
  ~TESFile();
  TES_RETURN_CODE LoadTESInfo(TESFile *);
  bool CloseTES(bool);
  void SetChecked(bool);
  static void *operator new(size_t size) {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
  static void operator delete(void *memory) {
    MemoryManager::Instance().Deallocate(memory, false);
  }
};

typedef BSSimpleList<TESFile *> FileListNode;
extern void BSSimpleList_TESFile_RemoveAll(FileListNode *self,
                          void (*apDeallocateFn)(FileListNode *, void *),
                          void *apArg);

struct FileNode : FileListNode {
  FileNode(TESFile *file) {
    m_item = file;
    m_pkNext = 0;
  }
  static void *operator new(size_t size) {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
};

__forceinline void DeleteNode(FileListNode *node) {
  BSSimpleList_TESFile_RemoveAll(node, 0, 0);
  MemoryManager::Instance().Deallocate(node, false);
}

__forceinline void RemoveHead(FileListNode *list) {
  FileListNode *next = list->m_pkNext;
  if (next) {
    list->m_pkNext = next->m_pkNext;
    list->m_item = next->m_item;
    next->m_pkNext = 0;
    DeleteNode(next);
  } else {
    list->m_item = 0;
  }
}

__forceinline void Remove(FileListNode *list, TESFile *file) {
  if (!file || (!list->m_pkNext && !list->m_item))
    return;
  FileListNode *node = list;
  FileListNode *prev = list;
  for (; node; prev = node, node = node->m_pkNext) {
    if (node->m_item == file) {
      if (node == list) {
        RemoveHead(list);
      } else {
        prev->m_pkNext = node->m_pkNext;
        node->m_pkNext = 0;
        DeleteNode(node);
      }
      return;
    }
  }
}

__forceinline void AddTail(FileListNode *node, TESFile *file) {
  while (node->m_pkNext)
    node = node->m_pkNext;
  if (node->m_item)
    node->m_pkNext = new FileNode(file);
  else
    node->m_item = file;
}

__forceinline TESFile *FindFile(FileListNode *list, const char *filename) {
  for (FileListNode *node = list; node && node->m_item; node = node->m_pkNext) {
    TESFile *pFile = node->m_item;
    if (!_stricmp(filename, pFile->m_Filename))
      return pFile;
  }
  return 0;
}

__forceinline void CopyPath(char *dest, const char *const &path) {
  const char *source = path;
  for (int ch = *source++; ch; ch = *source++) {
    if (ch == '\\' || ch == '/')
      ch = BSSystemDir_cSep;
    *dest++ = static_cast<char>(ch);
  }
  *dest = 0;
}

class TESDataHandler;
struct TESDataHandlerPostBuildFileListEvent {
  TESDataHandler *pDataHandler;
};
template <class Event> class BSTEventSource {
public:
  void Notify(const Event &);
};
extern BSTEventSource<TESDataHandlerPostBuildFileListEvent> *BSTSingletonExplicit_pInstanceS_2;

class TESDataHandler {
public:
  char formState[0xfb0];
  FileListNode listFiles;
  bool BuildFileList(const char *);
  void FindAndInsertFiles(const char *);
  bool SortAndLoadPluginsFromPluginsFile(bool);
};

// src: PC_PDB_2019 0x140115990
bool TESDataHandler::BuildFileList(const char *pdirectory) {
  MemoryContext context(0x61);
  char pPath[260];
  char szFileName[260];
  CopyPath(pPath, pdirectory);

  FileListNode *node = &listFiles;
  while (node) {
    TESFile *pFile = node->m_item;
    if (pFile) {
      if (pFile->LoadTESInfo(0) != TES_OK)
        RemoveHead(node);
      else
        node = node->m_pkNext;
      pFile->CloseTES(false);
    } else {
      node = node->m_pkNext;
    }
  }

  FindAndInsertFiles(pPath);

  BSSystemUtility::QInstance();
  FixedStringArray &packages = BSGameDataSystemUtility::QInstance().DLCPackages;
  FixedStringArray::iterator it = packages.begin();
  FixedStringArray::iterator itEnd = packages.end();
  for (; it != itEnd; ++it) {
    char pdlcFilename[260];
    char pdlcDirectory[260];
    char pextension[260];
    const char *pdlcPath = it->QString();
    _splitpath_s(pdlcPath, 0, 0, pdlcDirectory, 260, pdlcFilename, 260,
                 pextension, 260);
    strcat_s(pdlcFilename, 260, pextension);
    TESFile *pFile = FindFile(&listFiles, pdlcFilename);
    if (pFile) {
      pFile->CloseTES(false);
      pFile->SetChecked(true);
    } else {
      pFile = new TESFile(pdlcDirectory, pdlcFilename, 0x800,
                          NiFile::READ_ONLY, 0);
      if (pFile) {
        pFile->CloseTES(false);
        pFile->SetChecked(true);
        AddTail(&listFiles, pFile);
      }
    }
  }

  BSStringT<char, 260, FixedLengthMemoryManagementPol> strModsDataFilepath;
  strModsDataFilepath.SPrintF("%sdata/",
                              BSGameDataSystemUtility::QInstance().cRootPath);
  FindAndInsertFiles(strModsDataFilepath.c_str());

  node = &listFiles;
  FileListNode *prev = 0;
  while (node && node->m_item) {
    TESFile *pFile = node->m_item;
    CopyPath(szFileName, pFile->m_Path);
    strcat_s(szFileName, 260, pFile->m_Filename);
    BSSystemFile file(szFileName, BSSystemFile::Read,
                      BSSystemFile::OpenExisting, false, 0, false);
    if (file.uiFlags & 0x3fffffff) {
      if (node->m_pkNext || !prev) {
        RemoveHead(node);
      } else {
        Remove(prev, pFile);
        node = prev->m_pkNext;
      }
      delete pFile;
    } else {
      prev = node;
      node = node->m_pkNext;
    }
  }

  SortAndLoadPluginsFromPluginsFile(true);

  for (node = &listFiles; node && node->m_item; node = node->m_pkNext)
    node->m_item->CloseTES(false);

  {
    TESDataHandlerPostBuildFileListEvent event;
    event.pDataHandler = this;
    BSTSingletonExplicit_pInstanceS_2->Notify(event);
  }
  return true;
}
}   // namespace ns_TESDataHandler_BuildFileList

// @f4 0x1401189d0
namespace ns_TESDataHandler_AddDownloadedContentToFileList {
// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS_2))
    {
        etMemContextS_2 = eContext;
    }
    ~AutoMemContext() { etMemContextS_2 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

// BSFixedString::QString (pdb name; the shared header does not declare it yet).
const char* BSFixedString_QString(const BSFixedString* apString);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(const T* p) { pItem = p; }
        const T& operator*() const { return *pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        bool operator!=(const const_iterator& r) const { return pItem != r.pItem; }
        const T* pItem;
    };
    const_iterator begin() const { return !size ? 0 : (const T*)data; }
    const_iterator end() const { return !size ? 0 : (const T*)data + size; }
};

namespace NiFile
{
    enum OpenMode
    {
        READ_ONLY = 0
    };
}

class TESFile
{
public:
    TESFile(const char* apPath, const char* apFilename, unsigned int auiBufferSize, NiFile::OpenMode aeMode,
            TESFile* apParent);

    bool CloseTES(bool abForce);
    void SetChecked(bool abChecked);

    char cUnknown00[0x70];  // not used here
    char m_Filename[260];
    char cUnknown174[0x24c];  // not used here
};

class BSSystemUtility
{
public:
    static BSSystemUtility& QInstance();
};

class BSGameDataSystemUtility
{
public:
    static BSGameDataSystemUtility& QInstance();

    char cUnknown00[0x6c8];  // not used here
    BSTArray<BSFixedString, BSTArrayHeapAllocator> DLCMasterFiles;
};

class TESDataHandler
{
public:
    void AddDownloadedContentToFileList();

    char cUnknown00[0xfb0];  // not used here
    BSSimpleList<TESFile*> listFiles;
};

// src: PC_PDB_2019 0x1401189d0
void TESDataHandler::AddDownloadedContentToFileList()
{
    AutoMemContext kContext(static_cast<MEM_CONTEXT>(0x61), false, 0, 0);
    BSSystemUtility::QInstance();
    const BSTArray<BSFixedString, BSTArrayHeapAllocator>& rDLCFiles = BSGameDataSystemUtility::QInstance().DLCMasterFiles;
    for (BSTArray<BSFixedString, BSTArrayHeapAllocator>::const_iterator it = rDLCFiles.begin(), e = rDLCFiles.end(); it != e; ++it)
    {
        char pdlcFilename[260];
        char pdlcDirectory[260];
        char pextension[260];
        const char* pPath = BSFixedString_QString(&*it);
        _splitpath_s(pPath, 0, 0, pdlcDirectory, 260, pdlcFilename, 260, pextension, 260);
        strcat_s(pdlcFilename, 260, pextension);

        TESFile* pfile = 0;
        for (BSSimpleList<TESFile*>* pNode = &listFiles; pNode && pNode->m_item; pNode = pNode->m_pkNext)
        {
            TESFile* pitem = pNode->m_item;
            if (!_stricmp(pdlcFilename, pitem->m_Filename))
            {
                pfile = pitem;
                break;
            }
        }

        if (!pfile)
        {
            pfile = new (MemoryManager::Instance().Allocate(sizeof(TESFile), 0, false)) TESFile(pdlcDirectory, pdlcFilename, 0x800, NiFile::READ_ONLY, 0);
            if (pfile)
            {
                pfile->CloseTES(false);
                pfile->SetChecked(true);
                BSSimpleList<TESFile*>* pLast = &listFiles;
                while (pLast->m_pkNext)
                    pLast = pLast->m_pkNext;
                if (pLast->m_item)
                {
                    BSSimpleList<TESFile*>* pNode = (BSSimpleList<TESFile*>*)MemoryManager::Instance().Allocate(sizeof(BSSimpleList<TESFile*>), 0, false);
                    // BSSimpleList::AddTail: the new node holds the file and ends the list.
                    pLast->m_pkNext = pNode ? (pNode->m_item = pfile, pNode->m_pkNext = 0, pNode) : 0;
                }
                else
                {
                    pLast->m_item = pfile;
                }
            }
        }
        else
        {
            pfile->CloseTES(false);
            pfile->SetChecked(true);
        }
    }
}
}   // namespace ns_TESDataHandler_AddDownloadedContentToFileList

// @f4 0x140119e10
namespace ns_TESDataHandler_CreateFormOfType {
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context

struct ScopedMemoryContext
{
    uint32_t saved;
    ScopedMemoryContext(uint32_t v) throw() { saved = etMemContextS_2; etMemContextS_2 = v; }
    ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }
};

class TESForm;

class IFormFactory
{
public:
    virtual void Slot0();
    virtual TESForm* CreateForm();
    static IFormFactory* GetFormFactory(unsigned char aType) throw();
};

enum ENUM_FORM_ID
{
    ENUM_FORM_ID_NONE = 0
};

class TESDataHandler
{
public:
    static TESForm* CreateFormOfType(ENUM_FORM_ID aType);
};

// src: PC_PDB_2019 0x140119e10
TESForm* TESDataHandler::CreateFormOfType(ENUM_FORM_ID aType)
{
    ScopedMemoryContext scope(0x62);
    TESForm* result = 0;
    IFormFactory* factory = IFormFactory::GetFormFactory((unsigned char)aType);
    if (factory)
        result = factory->CreateForm();
    return result;
}
}   // namespace ns_TESDataHandler_CreateFormOfType

// @f4 0x140119fe0
namespace ns_TESDataHandler_CreateBarterContainer {
extern __declspec(thread) uint32_t etMemContextS_2;

class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }
    uint32_t uiPrevious;
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&uiRefCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
    long uiRefCount;
};

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iHandle(arHandle.iHandle) {}
    uint32_t iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
};

class TESForm;
class TESBoundObject;
class TESObjectCELL;
class BGSKeyword;

class TESForm
{
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1a0();
    virtual void Unk1a8();
    virtual void Unk1b0();
    virtual void Unk1b8();
    virtual void Unk1c0();
    virtual void Unk1c8();
    virtual void Unk1d0();
    virtual void Unk1d8();
    virtual void Unk1e0();
    virtual void Unk1e8();
    virtual void Unk1f0();
    virtual void Unk1f8();
    virtual void Unk200();
    virtual void Unk208();
    virtual void Unk210();
    virtual void Unk218();
    virtual void Unk220();
    virtual void Unk228();
    virtual void Unk230();
    virtual void Unk238();
    virtual void Unk240();
    virtual void Unk248();
    virtual void Unk250();
    virtual void Unk258();
    virtual void Unk260();
    virtual void Unk268();
    virtual void Unk270();
    virtual void Unk278();
    virtual void Unk280();
    virtual void Unk288();
    virtual void Unk290();
    virtual void Unk298();
    virtual void Unk2a0();
    virtual void Unk2a8();
    virtual void Unk2b0();
    virtual void Unk2b8();
    virtual void Unk2c0();
    virtual void Unk2c8();
    virtual void Unk2d0();
    virtual void Unk2d8();
    virtual void Unk2e0();
    virtual void Unk2e8();
    virtual void Unk2f0();
    virtual void Unk2f8();
    virtual void Unk300();
    virtual void Unk308();
    virtual void Unk310();
    virtual void Unk318();
    virtual void Unk320();
    virtual void Unk328();
    virtual void Unk330();
    virtual void Unk338();
    virtual void Unk340();
    virtual void Unk348();
    virtual void Unk350();
    virtual void Unk358();
    virtual void Unk360();
    virtual void Unk368();
    virtual void Unk370();
    virtual void Unk378();
    virtual void Unk380();
    virtual void Unk388();
    virtual void Unk390();
    virtual void Unk398();
    virtual void Unk3a0();
    virtual void Unk3a8();
    virtual void Unk3b0();
    virtual void Unk3b8();
    virtual void Unk3c0();
    virtual void Unk3c8();
    virtual void Unk3d0();
    virtual void Unk3d8();
    virtual void Unk3e0();
    virtual void Unk3e8();
    virtual void Unk3f0();
    virtual void Unk3f8();
    virtual void Unk400();
    virtual void Unk408();
    virtual void Unk410();
    virtual void Unk418();
    virtual void Unk420();
    virtual void Unk428();
    virtual void Unk430();
    virtual void Unk438();
    virtual void Unk440();
    virtual void Unk448();
    virtual void Unk450();
    virtual void Unk458();
    virtual void Unk460();
    virtual void Unk468();
    virtual void Unk470();
    virtual void Unk478();
    virtual void Unk480();
    virtual void Unk488();
    virtual void Unk490();
    virtual void Unk498();
    virtual void Unk4a0();
    virtual void Unk4a8();
    virtual void Unk4b0();
    virtual void Unk4b8();
    virtual void Unk4c0();
    virtual void Unk4c8();
    virtual void Unk4d0();
    virtual void Unk4d8();
    virtual void Unk4e0();
    virtual void Unk4e8();
    virtual void Unk4f0();
    virtual void Unk4f8();
    virtual void Unk500();
    virtual void Unk508();
    virtual void Unk510();
    virtual void Unk518();
    virtual void Unk520();
    virtual void Unk528();
    virtual void Unk530();
    virtual void Unk538();
    virtual void Unk540();
    virtual void Unk548();
    virtual void SetObjectReference(TESBoundObject* apObject);
    virtual void Unk558();
    virtual void Unk560();
    virtual void Unk568();
    virtual void Unk570();
    virtual void Unk578();
    virtual void Unk580();
    virtual void SetNoRespawn(bool abNoRespawn);
    void SetTemporary();
    uint8_t unk08[0x12];
    uint8_t cFormType;
    uint8_t unk1b[5];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0x10, true); }
    TESObjectREFR();
    void CopyInventoryList(TESObjectREFR* apTarget, bool abA, bool abB) const;
    BSPointerHandle<TESObjectREFR> GetHandle();
    void SetItemOriginalReference(BSPointerHandle<TESObjectREFR> ahRef, bool abFlag, TESForm* apForm);
    bool GetRefRespawns() const;
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword);
    void IncRefCount() { BSHandleRefObject::IncRefCount(); }
    void DecRefCount() { BSHandleRefObject::DecRefCount(); }
    uint8_t unk30[0x88];
    TESObjectCELL* pParentCell;
    uint8_t unkc0[0x10];
    NiPoint3 kLocation;
    uint8_t unkdc[0x34];
};

class BGSListForm
{
public:
    uint32_t QSizeOfArray() const;
    TESForm* GetItemAtFormListIndex(uint32_t auiIndex);
};

class PackageLocation
{
public:
    TESObjectREFR* GetLocReference() const;
    TESForm* GetLocCell() const;
};

class TESFaction
{
public:
    bool TryResetVendorContainer();
    uint8_t unk00[0xac];
    uint32_t uiVendorRadius;
    uint8_t unkb0[8];
    PackageLocation* pVendorLocation;
    uint8_t unkc0[0x10];
    TESObjectREFR* pVendorContainer;
};

class Actor : public TESObjectREFR
{
public:
    uint8_t unk110[0x220];
    TESFaction* pVendorFaction;
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

extern NiPointer<TESObjectREFR> TESDataHandler_spBarterContainer;
extern TESBoundObject* pDefLootBag;
extern BGSListForm* VendorKeywordLinkedRefFormList_pForm;
extern float real_461c4000;

class TESDataHandler
{
public:
    void ClearBarterContainer();
    void EnumReferencesCloseToPoint(TESObjectCELL* apCell, const NiPoint3& arPos, float afRadius, const NiPoint3& arPos2, float afRadius2, bool (*apFunc)(TESObjectREFR*, __int64), __int64 aiData);
    void EnumReferencesCloseToRef(TESObjectREFR* apRef, float afRadius, const NiPoint3& arPos, float afRadius2, bool (*apFunc)(TESObjectREFR*, __int64), __int64 aiData);
    static bool FillBarterContainer(TESObjectREFR* apRef, __int64 aiData);
    BSPointerHandle<TESObjectREFR> CreateBarterContainer(TESObjectREFR* apVendor);
};

// src: PC_PDB_2019 0x140119fe0 (Shared/FileIO/TESDataHandler.cpp)
BSPointerHandle<TESObjectREFR> TESDataHandler::CreateBarterContainer(TESObjectREFR* apVendor)
{
    MemoryContextScope scope(0x5f);
    ClearBarterContainer();
    TESDataHandler_spBarterContainer = new TESObjectREFR;
    TESDataHandler_spBarterContainer->SetTemporary();
    TESDataHandler_spBarterContainer->SetObjectReference(pDefLootBag);
    apVendor->CopyInventoryList(TESDataHandler_spBarterContainer, true, false);
    TESDataHandler_spBarterContainer->SetItemOriginalReference(apVendor->GetHandle(), false, 0);
    Actor* pActor = apVendor->cFormType == 0x41 ? static_cast<Actor*>(apVendor) : 0;
    if (pActor)
    {
        TESFaction* pFaction = pActor->pVendorFaction;
        if (pFaction)
        {
            TESObjectREFR* pContainer = pFaction->pVendorContainer;
            BGSListForm* pList = VendorKeywordLinkedRefFormList_pForm;
            uint32_t uiCount = 0;
            uint32_t uiIndex = 0;
            if (pList)
            {
                uiCount = pList->QSizeOfArray();
                if (!pContainer && uiCount)
                {
                    BGSKeyword* pKeyword = (BGSKeyword*)pList->GetItemAtFormListIndex(0);
                    if (pKeyword)
                        pContainer = pActor->GetLinkedRef(pKeyword);
                    uiIndex = 1;
                }
            }
            bool bReset = pFaction->TryResetVendorContainer();
            for (;;)
            {
                if (pContainer)
                {
                    if (bReset && pContainer != pFaction->pVendorContainer)
                        pContainer->SetNoRespawn(!pContainer->GetRefRespawns());
                    pContainer->CopyInventoryList(TESDataHandler_spBarterContainer, false, true);
                    TESDataHandler_spBarterContainer->SetItemOriginalReference(pContainer->GetHandle(), false, 0);
                }
                if (!pList || uiIndex >= uiCount)
                    break;
                BGSKeyword* pKeyword = (BGSKeyword*)pList->GetItemAtFormListIndex(uiIndex);
                pContainer = pKeyword ? pActor->GetLinkedRef(pKeyword) : 0;
                ++uiIndex;
            }
            if (pFaction->pVendorLocation)
            {
                TESObjectREFR* pRef = pFaction->pVendorLocation->GetLocReference();
                if (pFaction->pVendorLocation->GetLocCell())
                    EnumReferencesCloseToRef(apVendor, real_461c4000, apVendor->kLocation, real_461c4000, FillBarterContainer, (__int64)apVendor);
                else if (pRef)
                {
                    float fRadius = (float)pFaction->uiVendorRadius;
                    EnumReferencesCloseToPoint(pRef->pParentCell, pRef->kLocation, fRadius, pRef->kLocation, fRadius, FillBarterContainer, (__int64)apVendor);
                }
            }
        }
    }
    return TESDataHandler_spBarterContainer->GetHandle();
}
}   // namespace ns_TESDataHandler_CreateBarterContainer

// @f4 0x14011d180
namespace ns_TESDataHandler_RegisterBaseArchivesForFile {
extern const char string_2[];
template <int N> struct BSStaticStringT {
    char storage[N];
    char *text;
    unsigned length;
    BSStaticStringT() : text(0), length(0) {}
    const char *c_str() const { return text ? text : string_2; }
};
class BSFixedString {
public:
    const char *data;
    BSFixedString(const char *);
    BSFixedString &operator=(const char *);
    ~BSFixedString();
};
extern bool FilePathUtilities_SplitExt(const char *, BSStaticStringT<260> &, BSStaticStringT<260> &);
extern const char *TESDataHandler_pMainArchiveSuffixC, *TESDataHandler_pTexturesArchivesSuffixC;
extern int FormatTextBuffer(char *, size_t, const char *, ...);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned &, const char *, unsigned);
extern void BSResource_RegisterArchive(const char *, void *, bool);
struct ArchiveSlot {
    BSFixedString name;
    void *stream;
    ArchiveSlot *next;
};
extern ArchiveSlot *RegisteredPluginArchiveStreams_pTable, *RegisteredPluginArchiveStreams_pTerminator;
extern unsigned RegisteredPluginArchiveStreams_uiSize;
static inline bool IsArchiveRegistered(const BSFixedString &name) {
    unsigned hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, name.data, 0);
    if (RegisteredPluginArchiveStreams_pTable) {
        ArchiveSlot *slot = RegisteredPluginArchiveStreams_pTable + ((RegisteredPluginArchiveStreams_uiSize - 1) & hash);
        if (slot && slot->next) {
            do {
                if (slot->name.data == name.data)
                    return true;
                slot = slot->next;
            } while (slot && slot != RegisteredPluginArchiveStreams_pTerminator);
        }
    }
    return false;
}
namespace BSResource { namespace Archive2 { class RegisteredEvent; } }
template <class Event> class BSTEventSource;
enum BSEventNotifyControl { kContinue, kStop };
class TESDataHandler {
public:
    struct ArchiveRegistrationListener {
        virtual ~ArchiveRegistrationListener() {}
        virtual BSEventNotifyControl ProcessEvent(const BSResource::Archive2::RegisteredEvent &,
                               BSTEventSource<BSResource::Archive2::RegisteredEvent> *);
    };
    static void RegisterBaseArchivesForFile(const char *);
};
extern void BSResource_RegisterArchive2RegisteredEvent(TESDataHandler::ArchiveRegistrationListener *);
extern void BSResource_UnregisterArchive2RegisteredEvent(TESDataHandler::ArchiveRegistrationListener *);

// src: PC_PDB_2019 0x14011d180
void TESDataHandler::RegisterBaseArchivesForFile(const char *apPluginName) {
    BSStaticStringT<260> pluginBaseName, pluginExt;
    FilePathUtilities_SplitExt(apPluginName, pluginBaseName, pluginExt);
    if (!_stricmp(pluginExt.c_str(), ".ESP") || !_stricmp(pluginExt.c_str(), ".ESM") ||
        !_stricmp(pluginExt.c_str(), ".ESL")) {
        ArchiveRegistrationListener registrationListener;
        BSResource_RegisterArchive2RegisteredEvent(&registrationListener);
        char ppattern[260] = {};
        FormatTextBuffer(ppattern, sizeof(ppattern), "%s%s", pluginBaseName.c_str(), TESDataHandler_pMainArchiveSuffixC);
        BSFixedString strPattern(ppattern);
        if (!IsArchiveRegistered(strPattern))
            BSResource_RegisterArchive(ppattern, 0, false);
        FormatTextBuffer(ppattern, sizeof(ppattern), "%s%s", pluginBaseName.c_str(), TESDataHandler_pTexturesArchivesSuffixC);
        strPattern = ppattern;
        if (!IsArchiveRegistered(strPattern))
            BSResource_RegisterArchive(ppattern, 0, false);
        BSResource_UnregisterArchive2RegisteredEvent(&registrationListener);
    }
}
}   // namespace ns_TESDataHandler_RegisterBaseArchivesForFile

// @f4 0x14011dd10
namespace ns_LoadInStartsEnabledQuestsForFile {
enum TES_RETURN_CODE : int;
class BSFile;
class TESBitArrayFile;

// src: PC_PDB_2019, with the hash table storage fields inferred from its insertion calls.
template <class Entry>
struct ScatterTableStorage {
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int nextFree;
    Entry* end;
    void* allocator;
    Entry* entries;
    unsigned int allocationSize;
};

struct ThreadSafeFileEntry;

// src: PC_PDB_2019
class TESFile {
public:
    TES_RETURN_CODE m_lastError;
    TESFile* pThreadSafeParent;
    ScatterTableStorage<ThreadSafeFileEntry> ThreadSafeFileMap;
    void* spPageCache;
    BSFile* m_pLockedFile;
    BSFile* m_pFile;
    TESBitArrayFile* pFormUserDataBitArray;
    TESBitArrayFile* pFormVersionBitArray;
    TESBitArrayFile* pFormIDBitArray;
    char m_Filename[260];
};

// src: PC_PDB_2019
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* ptr)
    {
        if (ptr->DecRef() == 0)
            delete ptr;
    }
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer() { Detach(); }

    T* operator->() const { return ptr; }
    T* Get() const { return ptr; }

private:
    void Detach()
    {
        T* object = ptr;
        if (object)
            RefCountPolicy::Release(object);
    }

    T* ptr;
};

namespace BSResource {

// src: PC_PDB_2019
enum ErrorCode {
    kSuccess = 0
};

class Location;

// src: PC_PDB_2019 virtual names and reasoned stream flags.
class Stream {
public:
    virtual ~Stream();
    virtual ErrorCode DoOpen();
    virtual void DoClose();
    virtual uint64_t DoGetKey() const;
    virtual void DoGetName(void*) const;
    virtual void DoClone(BSTSmartPointer<Stream>&) const;
    virtual ErrorCode DoRead(void* buffer, uint64_t size, uint64_t& bytesRead) const;

    ErrorCode Open()
    {
        long previous;
        do {
            previous = flags;
        } while (_InterlockedCompareExchange(&flags, previous | kOpenFlags, previous) != previous);
        return DoOpen();
    }

    void Close()
    {
        long previous;
        do {
            previous = flags;
        } while (_InterlockedCompareExchange(&flags, previous & ~kOpenFlags, previous) != previous);
        DoClose();
    }

    ErrorCode Read(void* buffer, uint64_t size, uint64_t& bytesRead) const
    {
        if (!(flags & kWriteAccess))
            return DoRead(buffer, size, bytesRead);
        return static_cast<ErrorCode>(1);
    }

    unsigned int DecRef()
    {
        long oldFlags = flags;
        long expectedFlags;
        long newFlags;
        do {
            expectedFlags = oldFlags;
            newFlags = expectedFlags - kRefCountIncrement;
            oldFlags = _InterlockedCompareExchange(&flags, newFlags, expectedFlags);
        } while (oldFlags != expectedFlags);

        return static_cast<unsigned long>(newFlags) >> kRefCountShift;
    }

    unsigned int totalSize;

private:
    enum {
        kWriteAccess = 1,
        kOpenFlags = 0xe,
        kRefCountShift = 12,
        kRefCountIncrement = 1 << kRefCountShift
    };
    long flags;
};

ErrorCode GetOrCreateStream(const char* filename, BSTSmartPointer<Stream>& stream,
                            bool writable, Location* location);

}

// src: PC_PDB_2019
int BSsprintf(char* buffer, size_t length, const char* format, ...);
char* BSstristr(char* text, const char* fragment);
void TESForm_AddCompileIndex(unsigned int& formID, TESFile* file);

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

// src: reasoned names for the starts-enabled quest table and its insertion arguments.
struct QuestEntry;
struct NoOpPreviousValueFunctor {};

struct StartsEnabledQuestTable : ScatterTableStorage<QuestEntry> {
    void SetAt(const unsigned int& formID, const bool& enabled)
    {
        NoOpPreviousValueFunctor previousValue;
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, formID, 0);
        const unsigned int hash = crc;  // Q14: Keep the hash value across retries.
        if (!BSTScatterTableKernel_SetAt_TESDataHandler(this, entries, hash, &formID, &enabled, &previousValue)) {
            do {
                BSTScatterTableBase_Rehash_TESDataHandler(this);
            } while (!BSTScatterTableKernel_SetAt_TESDataHandler(this, entries, hash, &formID, &enabled, &previousValue));
        }
    }

private:
    static bool BSTScatterTableKernel_SetAt_TESDataHandler(StartsEnabledQuestTable* table, QuestEntry* entries, unsigned int hash,
                              const unsigned int* formID, const bool* enabled,
                              NoOpPreviousValueFunctor* previousValue);
    static void BSTScatterTableBase_Rehash_TESDataHandler(StartsEnabledQuestTable* table);
};

extern StartsEnabledQuestTable StartsEnabledQuestsMap_at_8;
extern const char string_3[];

namespace {

// src: PC_PDB_2019 0x14011dd10
void LoadInStartsEnabledQuestsForFile(TESFile* apFile)
{
    char pfile[260];
    if (apFile)
        BSsprintf(pfile, sizeof(pfile), apFile->m_Filename);

    char* extension = BSstristr(pfile, string_3);
    if (extension)
        *extension = '\0';

    char pfilename[260];
    BSsprintf(pfilename, sizeof(pfilename), "SEQ\\%s.SEQ", pfile);
    BSTSmartPointer<BSResource::Stream> spstream;
    BSResource::GetOrCreateStream(pfilename, spstream, false, 0);
    if (BSResource::Stream* stream = spstream.Get()) {
        if (stream->Open() != BSResource::kSuccess)
            return;

        unsigned int size = spstream->totalSize;
        if (size) {
            uint64_t uiread;
            MemoryManager::AutoScrapBuffer buff(size, 8);
            unsigned int* formIDs = static_cast<unsigned int*>(buff.pPtr);
            uiread = 0;
            spstream->Read(formIDs, size, uiread);
            if (uiread == size) {
                if (unsigned int count = size / sizeof(*formIDs)) {
                    const bool enabled = true;
                    for (unsigned int i = 0; i < count; ++i) {
                        TESForm_AddCompileIndex(formIDs[i], apFile);
                        StartsEnabledQuestsMap_at_8.SetAt(formIDs[i], enabled);
                    }
                }
            }
        }
        spstream->Close();
    }
}

}
}   // namespace ns_LoadInStartsEnabledQuestsForFile

// @f4 0x1401205e0
namespace ns_BSTArray_ForEach_lambda_f1eb1234 {
class HandleManager;

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;   // +0x08
};

// The low 10 bits of the count are references, the rest are handle data.
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class TESForm
{
public:
    virtual ~TESForm();

    uint64_t uiUnknown8;    // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
};

class Actor : public TESForm, public BSHandleRefObject
{
public:
    void ForceUpdateCachedMovementType();   // src: PC_PDB_2019 0x140db7dd0
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type (0x140023740 for Actor).
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

namespace BSContainer
{
    enum ForEachResult { kStop, kContinue };
}

struct lambda_f1eb1234b07534c9552c01c45f134189
{
    BSContainer::ForEachResult operator()(BSPointerHandle<Actor> ahActor) const
    {
        NiPointer<Actor> spactor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActor, spactor);
        if (spactor)
            spactor->ForceUpdateCachedMovementType();
        return BSContainer::kContinue;
    }
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() const { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() const { return iterator(size == 0 ? 0 : GetData() + size); }
};

// ForEach<lambda> on BSTArray<BSPointerHandle<Actor>>; the lambda's real name has no declarable form, so it is a free function.
// src: PC_PDB_2019 0x1401205e0
BSContainer::ForEachResult BSTArray_ForEach_lambda_f1eb1234(const BSTArray<BSPointerHandle<Actor> >* apArray, const lambda_f1eb1234b07534c9552c01c45f134189& functor)
{
    BSTArray<BSPointerHandle<Actor> >::iterator current = apArray->begin();
    BSTArray<BSPointerHandle<Actor> >::iterator last = apArray->end();
    while (current != last)
    {
        if (functor(*current) != BSContainer::kContinue)
            return BSContainer::kStop;
        ++current;
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTArray_ForEach_lambda_f1eb1234

// @f4 0x140122130
namespace ns_BSTScatterTableBase_KillTable_TESDataHandler_2 {
extern void BSFixedString_dtor(void* str);
extern void MemoryManager_UpdateInitState(void* mgr, uint32_t* initState);
extern void MemoryManager_Deallocate(void* mgr, void* ptr, bool aligned);

extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

__forceinline void BSFree(void* p) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, p, false);
}

struct FixedStr {
    uint64_t data;
    __forceinline ~FixedStr() {
        BSFixedString_dtor(this);
    }
};

struct StreamObj {
    virtual ~StreamObj();
    uint32_t unk08;
    volatile long refFlags;
};

struct StreamPtr {
    StreamObj* ptr;

    __forceinline ~StreamPtr() {
        StreamObj* p = ptr;
        if (p) {
            long cur = p->refFlags;
            long prev;
            long nextVal;
            do {
                prev = cur;
                nextVal = cur - 0x1000;
                cur = _InterlockedCompareExchange(&p->refFlags, nextVal, cur);
            } while (cur != prev);
            if ((nextVal & 0xFFFFF000) == 0) {
                delete p;
            }
        }
    }
};

struct ScatterEntry {
    FixedStr key;
    StreamPtr value;
    ScatterEntry* next;

    __forceinline ~ScatterEntry() {
        next = 0;
    }
};

typedef void (*Callback)(const FixedStr&, const StreamPtr&);

struct ScatterTableBase {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    uint64_t unk18;
    ScatterEntry* entries;

    void KillTable(Callback fn, bool freeMem);
};

// src: PC_PDB_2019 0x140122130
void ScatterTableBase::KillTable(Callback fn, bool freeMem) {
    ScatterEntry* cur = entries;
    if (cur) {
        uint32_t rem = capacity;
        while (rem) {
            --rem;
            if (cur->next) {
                fn(cur->key, cur->value);
                cur->~ScatterEntry();
            }
            ++cur;
        }
        if (freeMem) {
            BSFree(entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    freeCount = capacity;
    lastFreeIndex = capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_TESDataHandler_2

// @f4 0x140123f30
namespace ns_BGSStoryManagerBranchNode_ctor {
// addr: 0x140123f30
// src: PC_PDB_2019 0x140123f30
// src: RTTI class BGSStoryManagerBranchNode

void TESForm_ctor(void* self);   // TESForm::TESForm
void TESCondition_ctor(void* self);   // TESCondition::TESCondition
void BSTArrayHeapAllocator_ctor(void* self);   // BSTArrayHeapAllocator::BSTArrayHeapAllocator
void BSTArrayBase_ctor(void* self);   // BSTArrayBase::BSTArrayBase
void BSTArrayBase_dtor(void* self);   // BSTArrayBase::~BSTArrayBase
void BSTArrayHeapAllocator_dtor(void* self);   // BSTArrayHeapAllocator::~BSTArrayHeapAllocator
void BGSStoryManagerNodeBase_InitializeData(void* self);   // BGSStoryManagerNodeBase::InitializeData
extern void* BGSStoryManagerNodeBase_vftable[];     // BGSStoryManagerNodeBase vftable
extern void* BGSStoryManagerBranchNode_vftable[];     // BGSStoryManagerBranchNode vftable

struct TESForm_140123f30
{
    TESForm_140123f30(void** vtbl)
    {
        TESForm_ctor(this);
        vftable = vtbl;
    }
    ~TESForm_140123f30();

    void** vftable;
    uint8_t pad08[0x12];
    uint8_t formType;    // 1A
    uint8_t pad1B[5];
};

struct TESCondition_140123f30
{
    TESCondition_140123f30() { TESCondition_ctor(this); }
    ~TESCondition_140123f30();

    void* head;
};

struct NodeArray
{
    NodeArray()
    {
        BSTArrayHeapAllocator_ctor(&alloc);
        BSTArrayBase_ctor(&base);
    }
    ~NodeArray()
    {
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&alloc);
    }

    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

struct BGSStoryManagerNodeBase_140123f30 : TESForm_140123f30
{
    BGSStoryManagerNodeBase_140123f30(void** vtbl) : TESForm_140123f30(BGSStoryManagerNodeBase_vftable), unk20(0)
    {
        BGSStoryManagerNodeBase_InitializeData(this);
        vftable = vtbl;
    }

    uint32_t unk20;
    uint8_t pad24[0x1C];
    TESCondition_140123f30 conditions;   // 40
};

struct BGSStoryManagerBranchNode_140123f30 : BGSStoryManagerNodeBase_140123f30
{
    BGSStoryManagerBranchNode_140123f30();

    NodeArray children;   // 48
};

BGSStoryManagerBranchNode_140123f30::BGSStoryManagerBranchNode_140123f30() : BGSStoryManagerNodeBase_140123f30(BGSStoryManagerBranchNode_vftable)
{
    formType = 0x74;
}
}   // namespace ns_BGSStoryManagerBranchNode_ctor

// @f4 0x140125d00
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESDataHandler_4 {
// src: PC_PDB_2019 0x140125d00
// Shared/FileIO/TESDataHandler.cpp: BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream>,
//     BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

// The global memory manager and its initialization state.
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

namespace BSResource
{
class Stream
{
public:
    virtual ~Stream();

    // The reference count lives in the upper 20 bits of m_uiFlags; returns the remaining count bits.
    unsigned int DecRef()
    {
        unsigned int uiCurrent = m_uiFlags;
        unsigned int uiExpected;
        unsigned int uiNew;
        do
        {
            uiExpected = uiCurrent;
            uiNew = uiExpected - 0x1000;
            uiCurrent = (unsigned int)_InterlockedCompareExchange(reinterpret_cast<long*>(&m_uiFlags), (long)uiNew, (long)uiExpected);
        } while (uiCurrent != uiExpected);
        return uiNew & 0xFFFFF000;
    }

    unsigned int m_uiTotalSize;
    unsigned int m_uiFlags;
};
}

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T* pPtr)
    {
        if (pPtr->DecRef() == 0)
            delete pPtr;
    }
};

template <class T, template <class> class RefManager>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pOld = pPtr;
        if (pOld)
            RefManager<T>::Release(pOld);
    }

    T* pPtr;
};

class BSFixedString
{
public:
    ~BSFixedString();

    const char* pString;
};

typedef BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> StreamPointer;

template <class KEY, class VALUE>
struct BSTScatterTableDefaultKVStorage
{
    KEY key;
    VALUE value;
};

template <class KEY, class VALUE, template <class, class> class STORAGE>
struct BSTScatterTableEntry : public STORAGE<KEY, VALUE>
{
    ~BSTScatterTableEntry() { pNext = 0; }

    BSTScatterTableEntry* pNext;
};

typedef BSTScatterTableEntry<BSFixedString, StreamPointer, BSTScatterTableDefaultKVStorage> StreamEntry;

void* BSTScatterTableEntry_scalar_deleting_dtor_TESDataHandler_4(StreamEntry* pEntry, unsigned int uiFlags)
{
    pEntry->~StreamEntry();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(pEntry, false);
    return pEntry;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESDataHandler_4

// @f4 0x140127a00
namespace ns_BSLensFlareRenderData_ClearTextures {
namespace BSResource {
struct EntryBase;
}

struct ReleaseQueue {
    unsigned __int64 lock;
    BSResource::EntryBase* head;
    BSResource::EntryBase** tail;
};

extern void BSResource_EntryQueue_Push_ModelLoader_5(ReleaseQueue* self, BSResource::EntryBase* apEntry);
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(BSResource::EntryBase* apEntry);

struct ReleaseState {
    unsigned char precedingState[0x22700];
    struct {
        ReleaseQueue Buckets[64];
        volatile unsigned int uiStep;
        void Push(BSResource::EntryBase* apEntry, unsigned int auiStepDelay) {
            auiStepDelay += uiStep;
            auiStepDelay &= 63;
            BSResource_EntryQueue_Push_ModelLoader_5(&Buckets[auiStepDelay], apEntry);
        }
    } ReleaseQueueData;
};

extern ReleaseState* BSTSingletonSDMBase_pinstanceS_23;

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer& operator=(T* apRhs) {
        T* pOld = m_pObject;
        if (pOld != apRhs) {
            m_pObject = apRhs;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
};

class NiTexture : public NiRefObject {};

class BSLensFlareSpriteRenderData {
public:
    char pad0[0x40];
    BSResource::EntryBase* pTextureEntry;
    NiPointer<NiTexture> spTexture;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    struct IteratorBase {
        ~IteratorBase() {}
    };
    class iterator : public IteratorBase {
    public:
        iterator(T* apItem) : pItem(apItem) {}
        T& operator*() const { return *pItem; }
        iterator& operator++() {
            ++pItem;
            return *this;
        }
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        T* pItem;
    };

    // Forced inline: listing +0x0037..+0x0064 inlines begin() and end() with no call.
    __forceinline iterator begin() const {
        T* pitem = 0;
        if (size)
            pitem = static_cast<T*>(data);
        return iterator(pitem);
    }

    __forceinline iterator end() const {
        T* pitem;
        if (!size)
            pitem = 0;
        else
            pitem = static_cast<T*>(data) + size;
        return iterator(pitem);
    }
};

class BSLensFlareRenderData {
public:
    void ClearTextures();

    float FadeDistRadiusScale;
    float ColorInfluence;
    BSTArray<NiPointer<BSLensFlareSpriteRenderData> > Sprites;
    BSSpinLock Lock;
    unsigned int uiRefCount;
};

// src: PC_PDB_2019 0x140127a00
void BSLensFlareRenderData::ClearTextures() {
    BSAutoLock<BSSpinLock> lock(Lock);
    if (uiRefCount && --uiRefCount == 0) {
        for (NiPointer<BSLensFlareSpriteRenderData>& spSprite : Sprites) {
            BSLensFlareSpriteRenderData* psprite = spSprite.m_pObject;
            psprite->spTexture = 0;
            BSResource::EntryBase* pentry = psprite->pTextureEntry;
            if (pentry) {
                psprite->pTextureEntry = 0;
                ReleaseState* pstate = BSTSingletonSDMBase_pinstanceS_23;
                if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pentry))
                    pstate->ReleaseQueueData.Push(pentry, 63);
            }
        }
    }
}
}   // namespace ns_BSLensFlareRenderData_ClearTextures

// @f4 0x1401293d0
namespace ns_InitJL_Init {
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer[];

class MemoryManager {
protected:
    static void UpdateInitState(char* mem, uint32_t* state);
public:
    void* Allocate(uint64_t size, uint32_t align, bool aligned);
    void Deallocate(void* ptr, bool aligned);
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
};

class BSFixedString {
public:
    const char* data;
    BSFixedString(const char* s);
    ~BSFixedString();
};

class BSEventFlag;

namespace BSJobs {
class JobList {
public:
    uint64_t unk00;
    JobList(const BSFixedString& name, uint8_t a, uint32_t b, uint32_t c, uint32_t d, bool e, BSEventFlag* f, bool g);
    ~JobList();
};
}

struct InitJobList : BSJobs::JobList {
    void* owner;
    __forceinline InitJobList(const BSFixedString& name, void* o)
        : BSJobs::JobList(name, 1, 4, 0x800, 8, false, nullptr, false)
        , owner(o) {}

    static void* operator new(size_t sz) {
        return MemoryManager::GetSingleton()->Allocate(sz, 0, false);
    }
    static void operator delete(void* p) {
        MemoryManager::GetSingleton()->Deallocate(p, false);
    }
};

struct UniqueInitJobList {
    InitJobList* ptr;
    __forceinline void operator=(InitJobList* p) {
        if (p != ptr) {
            delete ptr;
            ptr = p;
        }
    }
};

extern "C" UniqueInitJobList InitJL_spInitJL;

void InitJL_Init(void* owner) {
    InitJL_spInitJL = new InitJobList(BSFixedString("TESInitJL"), owner);
}
}   // namespace ns_InitJL_Init

// @f4 0x140129a20
namespace ns_BSLensFlareRenderData_LoadTextures {
class BSTArrayIteratorBase {
public:
    ~BSTArrayIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTArrayIteratorBase {
public:
    explicit BSTArrayIterator(T* a_ptr) : ptr(a_ptr) {}
    T& operator*() const { return *ptr; }
    BSTArrayIterator& operator++()
    {
        ++ptr;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& a_other) const { return ptr != a_other.ptr; }

    T* ptr;
};

template <class T>
struct PtrArray {
    BSTArrayIterator<T> begin()
    {
        T* first = 0;
        if (size) {
            first = data;
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (!size) {
            last = 0;
        } else {
            last = data + size;
        }
        return BSTArrayIterator<T>(last);
    }

    T* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
};

class BSLensFlareSpriteRenderData {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void LoadTexture();    // +0x10
};

class BSLensFlareRenderData {
public:
    void LoadTextures();


    uint64_t unk00;
    PtrArray<BSLensFlareSpriteRenderData*> sprites;   // +0x08
    BSSpinLock lock;                                     // +0x20
    uint32_t textureLoads;                               // +0x28
};

// src: PC_PDB_2019 0x140129a20
// Counts a texture user under the lock; the first one loads every sprite's texture.
void BSLensFlareRenderData::LoadTextures()
{
    BSAutoLock<BSSpinLock> guard(lock);
    if (textureLoads == 0) {
        for (BSLensFlareSpriteRenderData* sprite : sprites) {
            sprite->LoadTexture();
        }
    }
    ++textureLoads;
}
}   // namespace ns_BSLensFlareRenderData_LoadTextures

// @f4 0x1429a9bc0
namespace ns_init_bDisableDuplicateReferenceCheck_G {
// src: PC_PDB_2019 0x1429a9bc0: bDisableDuplicateReferenceCheck_G. One definition, two functions: its dynamic initializer 0x1429a9bc0 and its atexit
// destructor 0x142b56a40.
SettingT<INISettingCollection> bDisableDuplicateReferenceCheck_G("bDisableDuplicateReferenceCheck:General", true);
}   // namespace ns_init_bDisableDuplicateReferenceCheck_G

// @f4 0x1429a9c20
namespace ns_init_bFileCheckModelCollision {
// src: PC_PDB_2019 0x1429a9c20: bFileCheckModelCollision. One definition, two functions: its dynamic initializer 0x1429a9c20 and its atexit
// destructor 0x142b56a80.
SettingT<INISettingCollection> bFileCheckModelCollision("bFileCheckModelCollision:TestAllCells", false);
}   // namespace ns_init_bFileCheckModelCollision

// @f4 0x1429a9c80
namespace ns_init_bFileGoneMessage {
// src: PC_PDB_2019 0x1429a9c80: bFileGoneMessage. One definition, two functions: its dynamic initializer 0x1429a9c80 and its atexit
// destructor 0x142b56ac0.
SettingT<INISettingCollection> bFileGoneMessage("bFileGoneMessage:TestAllCells", true);
}   // namespace ns_init_bFileGoneMessage

// @f4 0x1429a9ce0
namespace ns_init_bFileNeededMessage {
// src: PC_PDB_2019 0x1429a9ce0: bFileNeededMessage. One definition, two functions: its dynamic initializer 0x1429a9ce0 and its atexit
// destructor 0x142b56b00.
SettingT<INISettingCollection> bFileNeededMessage("bFileNeededMessage:TestAllCells", true);
}   // namespace ns_init_bFileNeededMessage

// @f4 0x1429a9d40
namespace ns_init_bFileShowIcons {
// src: PC_PDB_2019 0x1429a9d40: bFileShowIcons. One definition, two functions: its dynamic initializer 0x1429a9d40 and its atexit
// destructor 0x142b56b40.
SettingT<INISettingCollection> bFileShowIcons("bFileShowIcons:TestAllCells", true);
}   // namespace ns_init_bFileShowIcons

// @f4 0x1429a9da0
namespace ns_init_bFileShowTextures {
// src: PC_PDB_2019 0x1429a9da0: bFileShowTextures. One definition, two functions: its dynamic initializer 0x1429a9da0 and its atexit
// destructor 0x142b56b80.
SettingT<INISettingCollection> bFileShowTextures("bFileShowTextures:TestAllCells", true);
}   // namespace ns_init_bFileShowTextures

// @f4 0x1429a9e00
namespace ns_init_bFileSkipIconChecks {
// src: PC_PDB_2019 0x1429a9e00: bFileSkipIconChecks. One definition, two functions: its dynamic initializer 0x1429a9e00 and its atexit
// destructor 0x142b56bc0.
SettingT<INISettingCollection> bFileSkipIconChecks("bFileSkipIconChecks:TestAllCells", false);
}   // namespace ns_init_bFileSkipIconChecks

// @f4 0x1429a9e60
namespace ns_init_bFileSkipModelChecks {
// src: PC_PDB_2019 0x1429a9e60: bFileSkipModelChecks. One definition, two functions: its dynamic initializer 0x1429a9e60 and its atexit
// destructor 0x142b56c00.
SettingT<INISettingCollection> bFileSkipModelChecks("bFileSkipModelChecks:TestAllCells", false);
}   // namespace ns_init_bFileSkipModelChecks

// @f4 0x1429a9ec0
namespace ns_init_bFileTestLoad {
// src: PC_PDB_2019 0x1429a9ec0: bFileTestLoad. One definition, two functions: its dynamic initializer 0x1429a9ec0 and its atexit
// destructor 0x142b56c40.
SettingT<INISettingCollection> bFileTestLoad("bFileTestLoad:TestAllCells", false);
}   // namespace ns_init_bFileTestLoad

// @f4 0x1429a9f20
namespace ns_init_bFileUnusedObject {
// src: PC_PDB_2019 0x1429a9f20: bFileUnusedObject. One definition, two functions: its dynamic initializer 0x1429a9f20 and its atexit
// destructor 0x142b56c80.
SettingT<INISettingCollection> bFileUnusedObject("bFileUnusedObject:TestAllCells", false);
}   // namespace ns_init_bFileUnusedObject

// @f4 0x1429a9f80
namespace ns_init_bKeepPlugin {
// src: PC_PDB_2019 0x1429a9f80: bKeepPlugin. One definition, two functions: its dynamic initializer 0x1429a9f80 and its atexit
// destructor 0x142b56cc0.
SettingT<INISettingCollection> bKeepPlugin("bKeepPluginWhenMerging:General", false);
}   // namespace ns_init_bKeepPlugin

// @f4 0x1429a9fe0
namespace ns_init_bLoadTheMap {
// src: PC_PDB_2019 0x1429a9fe0: bLoadTheMap. One definition, two functions: its dynamic initializer 0x1429a9fe0 and its atexit
// destructor 0x142b56d00.
SettingT<INISettingCollection> bLoadTheMap("bCreate Maps Enable:General", false);
}   // namespace ns_init_bLoadTheMap

// @f4 0x1429aa140
namespace ns_init_iUpdateESMVersion {
// src: PC_PDB_2019 0x1429aa140: iUpdateESMVersion. One definition, two functions: its dynamic initializer 0x1429aa140 and its atexit
// destructor 0x142b56d80.
SettingT<GameSettingCollection> iUpdateESMVersion("iUpdateESMVersion", 0);
}   // namespace ns_init_iUpdateESMVersion

// @f4 0x1429aa1d0
namespace ns_init_sDLCDefaultVoiceSuffix {
// src: PC_PDB_2019 0x1429aa1d0: sDLCDefaultVoiceSuffix. One definition, two functions: its dynamic initializer 0x1429aa1d0 and its atexit
// destructor 0x142b56df0.
SettingT<INISettingCollection> sDLCDefaultVoiceSuffix("sDLCDefaultVoiceSuffix:Archive", "en");
}   // namespace ns_init_sDLCDefaultVoiceSuffix

// @f4 0x1429aa260
namespace ns_init_sGMMismatch {
// src: PC_PDB_2019 0x1429aa260: sGMMismatch. One definition, two functions: its dynamic initializer 0x1429aa260 and its atexit
// destructor 0x142b56e40.
SettingT<INISettingCollection> sGMMismatch("sGeneralMasterMismatchWarning:GeneralWarnings", "One or more plugins could not find the correct versions of the master files they depend on. Errors may occur during load or game play. Check the \"Warnings.txt\" file for more information.\015\n");
}   // namespace ns_init_sGMMismatch

// @f4 0x1429aa2c0
namespace ns_init_sLocalMasterPath {
// src: PC_PDB_2019 0x1429aa2c0: sLocalMasterPath. One definition, two functions: its dynamic initializer 0x1429aa2c0 and its atexit
// destructor 0x142b56e80.
SettingT<INISettingCollection> sLocalMasterPath("sLocalMasterPath:General", "Data\\");
}   // namespace ns_init_sLocalMasterPath

// @f4 0x1429aa320
namespace ns_init_sLocalSavePath {
// src: PC_PDB_2019 0x1429aa320: sLocalSavePath. One definition, two functions: its dynamic initializer 0x1429aa320 and its atexit
// destructor 0x142b56ec0.
SettingT<INISettingCollection> sLocalSavePath("sLocalSavePath:General", "Saves\\");
}   // namespace ns_init_sLocalSavePath

// @f4 0x1429aa380
namespace ns_init_sMasterMismatch {
// src: PC_PDB_2019 0x1429aa380: sMasterMismatch. One definition, two functions: its dynamic initializer 0x1429aa380 and its atexit
// destructor 0x142b56f00.
SettingT<INISettingCollection> sMasterMismatch("sMasterMismatchWarning:GeneralWarnings", "One of the files that \"%s\" is dependent on has changed since the last save.");
}   // namespace ns_init_sMasterMismatch

// @f4 0x1429aa3e0
namespace ns_init_sResourcePrefixList {
// src: PC_PDB_2019 0x1429aa3e0: sResourcePrefixList. One definition, two functions: its dynamic initializer 0x1429aa3e0 and its atexit
// destructor 0x142b56f40.
SettingT<INISettingCollection> sResourcePrefixList("sResourcePrefixList:Archive", "TEXTURES\\, MESHES\\, FACEGEN\\, INTERFACE\\ , MUSIC\\, SOUND\\, SCRIPTS\\, MAXHEIGHTS\\, VIS\\, GRASS\\, STRINGS\\, MATERIALS\\, LODSETTINGS\\, MISC\\, SHADERSFX\\, PROGRAMS\\");
}   // namespace ns_init_sResourcePrefixList

// @f4 0x142b56a40
namespace ns_atexit_bDisableDuplicateReferenceCheck_G {
// src: PC_PDB_2019 0x1429a9bc0: bDisableDuplicateReferenceCheck_G. One definition, two functions: its dynamic initializer 0x1429a9bc0 and its atexit
// destructor 0x142b56a40.
SettingT<INISettingCollection> bDisableDuplicateReferenceCheck_G("bDisableDuplicateReferenceCheck:General", true);
}   // namespace ns_atexit_bDisableDuplicateReferenceCheck_G

// @f4 0x142b56a80
namespace ns_atexit_bFileCheckModelCollision {
// src: PC_PDB_2019 0x1429a9c20: bFileCheckModelCollision. One definition, two functions: its dynamic initializer 0x1429a9c20 and its atexit
// destructor 0x142b56a80.
SettingT<INISettingCollection> bFileCheckModelCollision("bFileCheckModelCollision:TestAllCells", false);
}   // namespace ns_atexit_bFileCheckModelCollision

// @f4 0x142b56ac0
namespace ns_atexit_bFileGoneMessage {
// src: PC_PDB_2019 0x1429a9c80: bFileGoneMessage. One definition, two functions: its dynamic initializer 0x1429a9c80 and its atexit
// destructor 0x142b56ac0.
SettingT<INISettingCollection> bFileGoneMessage("bFileGoneMessage:TestAllCells", true);
}   // namespace ns_atexit_bFileGoneMessage

// @f4 0x142b56b00
namespace ns_atexit_bFileNeededMessage {
// src: PC_PDB_2019 0x1429a9ce0: bFileNeededMessage. One definition, two functions: its dynamic initializer 0x1429a9ce0 and its atexit
// destructor 0x142b56b00.
SettingT<INISettingCollection> bFileNeededMessage("bFileNeededMessage:TestAllCells", true);
}   // namespace ns_atexit_bFileNeededMessage

// @f4 0x142b56b40
namespace ns_atexit_bFileShowIcons {
// src: PC_PDB_2019 0x1429a9d40: bFileShowIcons. One definition, two functions: its dynamic initializer 0x1429a9d40 and its atexit
// destructor 0x142b56b40.
SettingT<INISettingCollection> bFileShowIcons("bFileShowIcons:TestAllCells", true);
}   // namespace ns_atexit_bFileShowIcons

// @f4 0x142b56b80
namespace ns_atexit_bFileShowTextures {
// src: PC_PDB_2019 0x1429a9da0: bFileShowTextures. One definition, two functions: its dynamic initializer 0x1429a9da0 and its atexit
// destructor 0x142b56b80.
SettingT<INISettingCollection> bFileShowTextures("bFileShowTextures:TestAllCells", true);
}   // namespace ns_atexit_bFileShowTextures

// @f4 0x142b56bc0
namespace ns_atexit_bFileSkipIconChecks {
// src: PC_PDB_2019 0x1429a9e00: bFileSkipIconChecks. One definition, two functions: its dynamic initializer 0x1429a9e00 and its atexit
// destructor 0x142b56bc0.
SettingT<INISettingCollection> bFileSkipIconChecks("bFileSkipIconChecks:TestAllCells", false);
}   // namespace ns_atexit_bFileSkipIconChecks

// @f4 0x142b56c00
namespace ns_atexit_bFileSkipModelChecks {
// src: PC_PDB_2019 0x1429a9e60: bFileSkipModelChecks. One definition, two functions: its dynamic initializer 0x1429a9e60 and its atexit
// destructor 0x142b56c00.
SettingT<INISettingCollection> bFileSkipModelChecks("bFileSkipModelChecks:TestAllCells", false);
}   // namespace ns_atexit_bFileSkipModelChecks

// @f4 0x142b56c40
namespace ns_atexit_bFileTestLoad {
// src: PC_PDB_2019 0x1429a9ec0: bFileTestLoad. One definition, two functions: its dynamic initializer 0x1429a9ec0 and its atexit
// destructor 0x142b56c40.
SettingT<INISettingCollection> bFileTestLoad("bFileTestLoad:TestAllCells", false);
}   // namespace ns_atexit_bFileTestLoad

// @f4 0x142b56c80
namespace ns_atexit_bFileUnusedObject {
// src: PC_PDB_2019 0x1429a9f20: bFileUnusedObject. One definition, two functions: its dynamic initializer 0x1429a9f20 and its atexit
// destructor 0x142b56c80.
SettingT<INISettingCollection> bFileUnusedObject("bFileUnusedObject:TestAllCells", false);
}   // namespace ns_atexit_bFileUnusedObject

// @f4 0x142b56cc0
namespace ns_atexit_bKeepPlugin {
// src: PC_PDB_2019 0x1429a9f80: bKeepPlugin. One definition, two functions: its dynamic initializer 0x1429a9f80 and its atexit
// destructor 0x142b56cc0.
SettingT<INISettingCollection> bKeepPlugin("bKeepPluginWhenMerging:General", false);
}   // namespace ns_atexit_bKeepPlugin

// @f4 0x142b56d00
namespace ns_atexit_bLoadTheMap {
// src: PC_PDB_2019 0x1429a9fe0: bLoadTheMap. One definition, two functions: its dynamic initializer 0x1429a9fe0 and its atexit
// destructor 0x142b56d00.
SettingT<INISettingCollection> bLoadTheMap("bCreate Maps Enable:General", false);
}   // namespace ns_atexit_bLoadTheMap

// @f4 0x142b56d80
namespace ns_atexit_iUpdateESMVersion {
// src: PC_PDB_2019 0x1429aa140: iUpdateESMVersion. One definition, two functions: its dynamic initializer 0x1429aa140 and its atexit
// destructor 0x142b56d80.
SettingT<GameSettingCollection> iUpdateESMVersion("iUpdateESMVersion", 0);
}   // namespace ns_atexit_iUpdateESMVersion

// @f4 0x142b56df0
namespace ns_atexit_sDLCDefaultVoiceSuffix {
// src: PC_PDB_2019 0x1429aa1d0: sDLCDefaultVoiceSuffix. One definition, two functions: its dynamic initializer 0x1429aa1d0 and its atexit
// destructor 0x142b56df0.
SettingT<INISettingCollection> sDLCDefaultVoiceSuffix("sDLCDefaultVoiceSuffix:Archive", "en");
}   // namespace ns_atexit_sDLCDefaultVoiceSuffix

// @f4 0x142b56e40
namespace ns_atexit_sGMMismatch {
// src: PC_PDB_2019 0x1429aa260: sGMMismatch. One definition, two functions: its dynamic initializer 0x1429aa260 and its atexit
// destructor 0x142b56e40.
SettingT<INISettingCollection> sGMMismatch("sGeneralMasterMismatchWarning:GeneralWarnings", "One or more plugins could not find the correct versions of the master files they depend on. Errors may occur during load or game play. Check the \"Warnings.txt\" file for more information.\015\n");
}   // namespace ns_atexit_sGMMismatch

// @f4 0x142b56e80
namespace ns_atexit_sLocalMasterPath {
// src: PC_PDB_2019 0x1429aa2c0: sLocalMasterPath. One definition, two functions: its dynamic initializer 0x1429aa2c0 and its atexit
// destructor 0x142b56e80.
SettingT<INISettingCollection> sLocalMasterPath("sLocalMasterPath:General", "Data\\");
}   // namespace ns_atexit_sLocalMasterPath

// @f4 0x142b56ec0
namespace ns_atexit_sLocalSavePath {
// src: PC_PDB_2019 0x1429aa320: sLocalSavePath. One definition, two functions: its dynamic initializer 0x1429aa320 and its atexit
// destructor 0x142b56ec0.
SettingT<INISettingCollection> sLocalSavePath("sLocalSavePath:General", "Saves\\");
}   // namespace ns_atexit_sLocalSavePath

// @f4 0x142b56f00
namespace ns_atexit_sMasterMismatch {
// src: PC_PDB_2019 0x1429aa380: sMasterMismatch. One definition, two functions: its dynamic initializer 0x1429aa380 and its atexit
// destructor 0x142b56f00.
SettingT<INISettingCollection> sMasterMismatch("sMasterMismatchWarning:GeneralWarnings", "One of the files that \"%s\" is dependent on has changed since the last save.");
}   // namespace ns_atexit_sMasterMismatch

// @f4 0x142b56f40
namespace ns_atexit_sResourcePrefixList {
// src: PC_PDB_2019 0x1429aa3e0: sResourcePrefixList. One definition, two functions: its dynamic initializer 0x1429aa3e0 and its atexit
// destructor 0x142b56f40.
SettingT<INISettingCollection> sResourcePrefixList("sResourcePrefixList:Archive", "TEXTURES\\, MESHES\\, FACEGEN\\, INTERFACE\\ , MUSIC\\, SOUND\\, SCRIPTS\\, MAXHEIGHTS\\, VIS\\, GRASS\\, STRINGS\\, MATERIALS\\, LODSETTINGS\\, MISC\\, SHADERSFX\\, PROGRAMS\\");
}   // namespace ns_atexit_sResourcePrefixList
