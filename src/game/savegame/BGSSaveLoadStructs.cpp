// Functions of game/savegame/BGSSaveLoadStructs in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <stddef.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>
#include <cstdint>
#include <stdint.h>
#include "BSSimpleList.h"

// @f4 0x140d00110
namespace ns_BGSSaveLoadStatsMap_AddUnloadedForm {
enum ENUM_FORM_ID { kFormNone = 0 };
enum INITIAL_DATA_TYPE { kInitialDataNone = 0 };

class BGSChangeFlags {
public:
    unsigned int uiFlags;
};

class BGSFormChanges {
public:
    BGSChangeFlags ChangeFlags;
};

class TESObjectCELL;
class TESObjectREFR;
class BGSSaveFormBuffer;

class TESForm {
public:
    virtual ~TESForm();
    virtual void vfunc01(); virtual void vfunc02(); virtual void vfunc03(); virtual void vfunc04(); virtual void vfunc05();
    virtual void vfunc06(); virtual void vfunc07(); virtual void vfunc08(); virtual void vfunc09(); virtual void vfunc0a();
    virtual void vfunc0b(); virtual void vfunc0c(); virtual void vfunc0d(); virtual void vfunc0e(); virtual void vfunc0f();
    virtual void vfunc10();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) throw();
    virtual void vfunc12(); virtual void vfunc13(); virtual void vfunc14(); virtual void vfunc15(); virtual void vfunc16();
    virtual void vfunc17(); virtual void vfunc18(); virtual void vfunc19(); virtual void vfunc1a(); virtual void vfunc1b();
    virtual void vfunc1c(); virtual void vfunc1d(); virtual void vfunc1e(); virtual void vfunc1f(); virtual void vfunc20();
    virtual void vfunc21(); virtual void vfunc22(); virtual void vfunc23(); virtual void vfunc24(); virtual void vfunc25();
    virtual void vfunc26(); virtual void vfunc27(); virtual void vfunc28(); virtual void vfunc29(); virtual void vfunc2a();
    virtual void vfunc2b(); virtual void vfunc2c(); virtual void vfunc2d(); virtual void vfunc2e(); virtual void vfunc2f();
    virtual void vfunc30(); virtual void vfunc31(); virtual void vfunc32();
    virtual TESObjectREFR* IsReference() throw();
    void SaveGameNoThrow(BGSSaveFormBuffer* apSaveGameBuffer) throw() { SaveGame(apSaveGameBuffer); }

    unsigned int GetFormID() const { return formID; }
    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(formType); }

    char pad08[0xc];
    unsigned int formID;
    unsigned short pad18;
    unsigned char formType;
    unsigned char pad1b;
};

extern void TESForm_SetPersistentFlag(TESForm* self, bool abValue) throw();

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    void IncRefCount() { _InterlockedIncrement(&uiRefCountAndHandle); }
    long uiRefCountAndHandle;
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};

class HandleManager;
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static void Destroy(const BSPointerHandle<T>& aHandle) throw();
};

class ExtraDataList {
public:
    void SetPersistentCell(TESObjectCELL* apCell) throw();
};

template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }
    T* pPtr;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    BSPointerHandle<TESObjectREFR> GetHandle() throw();
    char pad30[0xd0];
    BSTSmartPointer<ExtraDataList> spExtraList;
};

class TESWorldSpace : public TESForm {
public:
    TESObjectCELL* GetPersistentCell() const throw();
};

class TESDataHandler {
public:
    TESForm* GetFormOfTypeAtIndex(unsigned char aeType, unsigned int uiIndex) throw();
};
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_17;

class BGSSaveLoadGame {
public:
    bool LoadForm(TESForm* apForm) throw();
    void InitForms(bool abLoadModels) throw();
};
extern BGSSaveLoadGame* pSaveLoadGame_2;

class BGSSaveLoadManager {
public:
    unsigned char GetMinorVersion() throw();
};
extern BGSSaveLoadManager* pSaveLoadManager_2;

class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer() throw();
    char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiBufferPosition;
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {
public:
    BGSSaveFormBuffer() throw();
    void SetHeader(unsigned int aiFormID, BGSChangeFlags aiChangeFlags, ENUM_FORM_ID aeFormType, unsigned char acVersion) throw();
    unsigned int GetOverhead() throw();
    unsigned int GetBufferSize() const { return uiBufferPosition; }
    unsigned int uiFormID;
    BGSChangeFlags ChangeFlags;
    unsigned char cVersion;
    char pad21[7];
    TESForm* pForm;
};

class BGSSaveLoadInitialData {
public:
    static INITIAL_DATA_TYPE SaveInitialData(BGSSaveFormBuffer* apSaveGameBuffer, TESForm* apForm, BGSChangeFlags aiChangeFlags) throw();
};

class BGSSaveLoadStatsMap {
protected:
    void AddUnloadedForm(TESForm* apForm, const BGSFormChanges& arChanges);
    unsigned int GetCompressedSize(const BGSSaveFormBuffer& arSaveFormBuffer) throw();
    void AddForm(unsigned int aiFormID, TESForm* apForm, ENUM_FORM_ID aeFormType, BGSChangeFlags aiChangeFlags, unsigned int aiSize,
                 unsigned int auiCompressedSize, unsigned int aiOverhead, unsigned int aiDebugOverhead, unsigned char acVersion, bool abUnloaded) throw();
};

// src: PC_PDB_2019 0x140d00110
void BGSSaveLoadStatsMap::AddUnloadedForm(TESForm* apForm, const BGSFormChanges& arChanges) {
    TESObjectREFR* pRef = apForm->IsReference();
    if (pRef) {
        TESForm_SetPersistentFlag(pRef, true);
        pRef->spExtraList->SetPersistentCell(static_cast<TESWorldSpace*>(BSTSingletonSDMBase_pinstanceS_17->GetFormOfTypeAtIndex(0x4a, 0))->GetPersistentCell());
    }
    pSaveLoadGame_2->LoadForm(apForm);
    pSaveLoadGame_2->InitForms(false);
    BGSSaveFormBuffer saveFormBuffer;
    BGSChangeFlags changeFlags = arChanges.ChangeFlags;
    saveFormBuffer.uiBufferPosition = 0;
    saveFormBuffer.SetHeader(apForm->GetFormID(), changeFlags, apForm->GetFormType(), pSaveLoadManager_2->GetMinorVersion());
    saveFormBuffer.pForm = apForm;
    BGSSaveLoadInitialData::SaveInitialData(&saveFormBuffer, apForm, changeFlags);
    apForm->SaveGameNoThrow(&saveFormBuffer);
    unsigned int uiCompressedSize = GetCompressedSize(saveFormBuffer);
    AddForm(apForm->GetFormID(), apForm, apForm->GetFormType(), arChanges.ChangeFlags, saveFormBuffer.GetBufferSize(), uiCompressedSize,
            saveFormBuffer.GetOverhead(), 0, saveFormBuffer.cVersion, true);
    if (pRef) {
        pRef->IncRefCount();
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::Destroy(pRef->GetHandle());
    }
}
}   // namespace ns_BGSSaveLoadStatsMap_AddUnloadedForm

// @f4 0x140d01d70
namespace ns_BGSSaveLoadStatsMap_SaveForm {
// addr: 0x140d01d70
// src: reasoned; PC_PDB_2019 0x140d01d70 (BGSSaveLoadStatsMap::SaveForm; apForm, aiChangeFlags, apSaveFormBuffer)

class BGSSaveFormBuffer_140d01d70;

class BGSChangeFlags {
public:
    uint32_t uiFlags;
};

class TESForm {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V0A();
    virtual void V0B();
    virtual void V0C();
    virtual void V0D();
    virtual void V0E();
    virtual void V0F();
    virtual void V10();
    virtual void SaveGame(BGSSaveFormBuffer_140d01d70* apSaveFormBuffer);
    void* pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

enum ENUM_FORM_ID {
    FORM_ID_NONE = 0
};

class BGSSaveFormBuffer_140d01d70 {
public:
    char pad00[0x14];
    uint32_t uiPosition;
    char pad18[0x10];
    TESForm* pForm;
};

class BGSSaveLoadManager_140d01d70;
class BGSSaveLoadStatsMap_140d01d70;

extern BGSSaveLoadManager_140d01d70* pSaveLoadManager_2;

// BGSSaveLoadManager::GetMinorVersion
uint8_t BGSSaveLoadManager_GetMinorVersion(BGSSaveLoadManager_140d01d70* apThis);
// BGSSaveFormBuffer::SetHeader
void BGSSaveFormBuffer_SetHeader(BGSSaveFormBuffer_140d01d70* apThis, uint32_t aiFormID, BGSChangeFlags aiChangeFlags, ENUM_FORM_ID aeFormType, uint8_t acVersion);
// BGSSaveLoadInitialData::SaveInitialData
int BGSSaveLoadInitialData_SaveInitialData(BGSSaveFormBuffer_140d01d70* apSaveFormBuffer, TESForm* apForm, BGSChangeFlags aiChangeFlags);

void BGSSaveLoadStatsMap_SaveForm(BGSSaveLoadStatsMap_140d01d70* apThis, TESForm* apForm, BGSChangeFlags aiChangeFlags, BGSSaveFormBuffer_140d01d70* apSaveFormBuffer)
{
    apSaveFormBuffer->uiPosition = 0;
    ENUM_FORM_ID eFormType = static_cast<ENUM_FORM_ID>(apForm->cFormType);
    uint32_t iFormID = apForm->iFormID;
    BGSSaveFormBuffer_SetHeader(apSaveFormBuffer, iFormID, aiChangeFlags, eFormType, BGSSaveLoadManager_GetMinorVersion(pSaveLoadManager_2));
    apSaveFormBuffer->pForm = apForm;
    BGSSaveLoadInitialData_SaveInitialData(apSaveFormBuffer, apForm, aiChangeFlags);
    apForm->SaveGame(apSaveFormBuffer);
}
}   // namespace ns_BGSSaveLoadStatsMap_SaveForm

// @f4 0x140d01f10
namespace ns_BGSSaveLoadStatsMap_WriteFile {
struct Stream
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual uint64_t unknown030(const char* source, uint32_t length);
    uint64_t total;
};

struct Owner
{
    uint8_t unknown000[0x30];
    Stream* stream;
};

void BGSSaveLoadStatsMap_WriteFile(Owner* object, const char* source)
{
    Stream* stream = object->stream;
    if (stream == NULL)
        return;
    size_t length = strlen(source);
    uint64_t written = stream->unknown030(source, (uint32_t)length);
    stream->total += written;
}
}   // namespace ns_BGSSaveLoadStatsMap_WriteFile

// @f4 0x140d01f50
namespace ns_BGSSaveLoadStatsMap_AddMiscSaveStat {
struct Heap {};
extern Heap MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(Heap*, unsigned*);
void* MemoryManager_Allocate(Heap*, size_t, unsigned, bool);

static inline void* allocate(size_t size) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

struct FileEntry {
    char path[260];
    unsigned first, second;
    unsigned total() const { return first + second; }
    static int compare(const FileEntry& a, const FileEntry& b) {
        const unsigned left = a.total();
        const unsigned right = b.total();
        if (left > right)
            return -1;
        return left < right;
    }
};

struct EntryNode {
    FileEntry* entry;
    EntryNode* next;
    static void* operator new(size_t size) { return allocate(size); }
    explicit EntryNode(FileEntry* value) : entry(value), next(0) {}
};

struct FileList {
    char header[32];
    EntryNode head;
};

void BGSSaveLoadStatsMap_AddMiscSaveStat(FileList* list, const char* name, unsigned first, unsigned second) {
    FileEntry* entry = static_cast<FileEntry*>(allocate(sizeof(FileEntry)));
    strcpy_s(entry->path, sizeof(entry->path), name);
    entry->first = first;
    entry->second = second;
    EntryNode* firstNode = &list->head;
    bool inserted = false;
    EntryNode* node = firstNode;
    EntryNode* previous = 0;
    for (; node && !inserted; previous = node, node = node->next) {
        if (!node->entry) {
            node->entry = entry;
            inserted = true;
        } else if (FileEntry::compare(*entry, *node->entry) > 0) {
            if (!node->next) {
                node->next = new EntryNode(entry);
                inserted = true;
            }
        } else {
            if (!previous) {
                EntryNode& head = *firstNode;
                if (head.entry) {
                    EntryNode* copy = new EntryNode(head.entry);
                    copy->next = head.next;
                    head.next = copy;
                }
                head.entry = entry;
            } else {
                previous->next = new EntryNode(entry);
                previous->next->next = node;
            }
            inserted = true;
        }
    }
}
}   // namespace ns_BGSSaveLoadStatsMap_AddMiscSaveStat

// @f4 0x140d02170
namespace ns_lambda_9072a7e4_operator_call {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// lambda_9072a7e4_operator_call: notify the optional object, then report success.
int lambda_9072a7e4_operator_call(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace ns_lambda_9072a7e4_operator_call

// @f4 0x140d021a0
namespace ns_lambda_9072a7e4_helper_func_cdecl {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int lambda_9072a7e4_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace ns_lambda_9072a7e4_helper_func_cdecl

// @f4 0x140d02250
namespace ns_lambda_6cfb874f_operator_call {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_6cfb874f_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation((char*)BSTSingletonSDMBase_pinstanceS_2 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_lambda_6cfb874f_operator_call

// @f4 0x140d022d0
namespace ns_lambda_0619db32_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_0619db32_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_0619db32_operator_call

// @f4 0x140d02360
namespace ns_lambda_d66d8a00_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_d66d8a00_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_d66d8a00_operator_call

// @f4 0x140d02380
namespace ns_lambda_d66d8a00_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool lambda_d66d8a00_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, apArg);
	return true;
}
}   // namespace ns_lambda_d66d8a00_helper_func_cdecl

// @f4 0x140d023d0
namespace ns_lambda_014cfa1b_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_014cfa1b_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_014cfa1b_operator_call

// @f4 0x140d02420
namespace ns_lambda_014cfa1b_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_014cfa1b_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_014cfa1b_helper_func_cdecl

// @f4 0x140d024c0
namespace ns_ArrayPartitionRecursive_BGSSaveLoadStructs {
struct BGSChangeFlagStats {
    unsigned changeFlag;
    unsigned count;
    unsigned size;
};

template <class T> struct ArrayQuickSortFunctor {
    bool operator()(const T& item, const T& pivot) const {
        return pivot.size > item.size;
    }
};

template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return QBuffer()[index]; }
};

extern void BSTArrayInternal_SwapElements(void* apBuffer1, void* apBuffer2, void* apBufferTemp, unsigned int aiElemSize);

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T,A>&, const F&, unsigned, unsigned);

template <>
// src: PC_PDB_2019 0x140d024c0
unsigned ArrayPartitionRecursive(BSTArray<BGSChangeFlagStats, BSTArrayHeapAllocator>& arArray,
                                 const ArrayQuickSortFunctor<BGSChangeFlagStats>& arFunctor,
                                 unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const BGSChangeFlagStats& pivot = arArray[aiLowIndex];
    BGSChangeFlagStats temporary;
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot))
            --last;
        while (left < last && !arFunctor(arArray[left], pivot))
            ++left;
        if (left < last)
            BSTArrayInternal_SwapElements(&arArray[left], &arArray[last], &temporary, sizeof(temporary));
    }
    BSTArrayInternal_SwapElements(&arArray[aiLowIndex], &arArray[last], &temporary, sizeof(temporary));
    return last;
}
}   // namespace ns_ArrayPartitionRecursive_BGSSaveLoadStructs

// @f4 0x140d025b0
namespace ns_ArrayPartitionRecursive_BGSSaveLoadStructs_2 {
struct BGSSaveLoadBaseObjectStats {
    unsigned statsBeforeSortKey[3];
    unsigned sortKey;
    unsigned remainingStats[2];
};

class ScrapHeap;
template <class T> struct ArrayQuickSortFunctor {
    bool operator()(const T& item, const T& pivot) const {
        return pivot.sortKey > item.sortKey;
    }
};

template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
    unsigned char* QBuffer() { return static_cast<unsigned char*>(this->data); }
    T& operator[](unsigned index) { return reinterpret_cast<T*>(QBuffer())[index]; }
};

extern void BSTArrayInternal_SwapElements(void* apBuffer1, void* apBuffer2, void* apBufferTemp, unsigned int aiElemSize);

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T,A>&, const F&, unsigned, unsigned);

template <>
// src: PC_PDB_2019 0x140d025b0
unsigned ArrayPartitionRecursive(BSTArray<BGSSaveLoadBaseObjectStats, BSScrapArrayAllocator>& arArray,
                                 const ArrayQuickSortFunctor<BGSSaveLoadBaseObjectStats>& arFunctor,
                                 unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const size_t firstOffset = aiLowIndex * sizeof(BGSSaveLoadBaseObjectStats);
    const BGSSaveLoadBaseObjectStats& pivot = arArray[aiLowIndex];
    BGSSaveLoadBaseObjectStats temporary;
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot))
            --last;
        while (left < last && !arFunctor(arArray[left], pivot))
            ++left;
        if (left < last)
            BSTArrayInternal_SwapElements(&arArray[left], &arArray[last], &temporary, sizeof(temporary));
    }
    unsigned char* storage = arArray.QBuffer();
    BSTArrayInternal_SwapElements(storage + firstOffset, reinterpret_cast<BGSSaveLoadBaseObjectStats*>(storage) + last, &temporary, sizeof(temporary));
    return last;
}
}   // namespace ns_ArrayPartitionRecursive_BGSSaveLoadStructs_2

// @f4 0x140d026a0
namespace ns_ArrayQuickSortRecursive_BGSSaveLoadStructs {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int ArrayPartitionRecursive_BGSSaveLoadStructs(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_BGSSaveLoadStructs(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = ArrayPartitionRecursive_BGSSaveLoadStructs(range, items, low, high);
        if (split != 0) {
            ArrayQuickSortRecursive_BGSSaveLoadStructs(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace ns_ArrayQuickSortRecursive_BGSSaveLoadStructs

// @f4 0x140d02730
namespace ns_ArrayQuickSortRecursive_BGSSaveLoadStructs_2 {
struct Sorter {
    uint32_t field_00[6];
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_BGSSaveLoadStructs_2(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void ArrayQuickSortRecursive_BGSSaveLoadStructs_2(Sorter* sorter, void* data, uint32_t low, uint32_t high)
{
    if (low < high) {
        do {
            uint32_t pivot = ArrayPartitionRecursive_BGSSaveLoadStructs_2(sorter, data, low, high);
            if (pivot != 0)
                ArrayQuickSortRecursive_BGSSaveLoadStructs_2(sorter, data, low, pivot - 1);
            if (pivot >= sorter->count - 1)
                break;
            low = pivot + 1;
        } while (low < high);
    }
}
}   // namespace ns_ArrayQuickSortRecursive_BGSSaveLoadStructs_2

// @f4 0x140d027c0
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSSaveLoadStructs {
struct ScatterTableEntry
{
    uint32_t key;
    uint64_t value[2];
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSSaveLoadStructs

// @f4 0x140d028e0
namespace ns_BSTScatterTableBase_ForEachImpl_BGSSaveLoadGameUtil_BuildStatsFunctor {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// The saved changes of one form.  src: RTTI; layout src: reasoned (16 bytes, 8-byte aligned)
class BGSFormChanges {
public:
    void* data[2];
};

// A hash table: form ids to their saved changes.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class FormChangesTable {
public:
    struct Entry {
        uint32_t key;
        BGSFormChanges value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BGSSaveLoadGameUtil::BuildStatsFunctor>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_BGSSaveLoadGameUtil_BuildStatsFunctor(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace BGSSaveLoadGameUtil {
// Counts the saved changes of each form.  src: modding community (Buffout 4 PDB, name)
struct BuildStatsFunctor {
    // BGSSaveLoadGameUtil::BuildStatsFunctor::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult BGSSaveLoadGameUtil_BuildStatsFunctor_operator_call(uint32_t formID, BGSFormChanges& changes);

    BSContainer::ForEachResult operator()(uint32_t& formID, BGSFormChanges& changes) { return BGSSaveLoadGameUtil_BuildStatsFunctor_operator_call(formID, changes); }
};
}

// Calls the functor on each used entry until it says to stop.
template <>
void FormChangesTable::BSTScatterTableBase_ForEachImpl_BGSSaveLoadGameUtil_BuildStatsFunctor<BGSSaveLoadGameUtil::BuildStatsFunctor>(BGSSaveLoadGameUtil::BuildStatsFunctor& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BGSSaveLoadGameUtil_BuildStatsFunctor

// @f4 0x140d02980
namespace ns_BSTScatterTableBase_ForEachImpl_BGSSaveLoadGameUtil_GatherUnloadedFormsFunctor {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// The saved changes of one form.  src: RTTI; layout src: reasoned (16 bytes, 8-byte aligned)
class BGSFormChanges {
public:
    void* data[2];
};

// A hash table: form ids to their saved changes.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class FormChangesTable {
public:
    struct Entry {
        uint32_t key;
        BGSFormChanges value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BGSSaveLoadGameUtil::GatherUnloadedFormsFunctor>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_BGSSaveLoadGameUtil_GatherUnloadedFormsFunctor(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace BGSSaveLoadGameUtil {
// Gathers the forms whose changes are saved but that are not loaded.  src: modding community (Buffout 4 PDB, name)
struct GatherUnloadedFormsFunctor {
    // BGSSaveLoadGameUtil::GatherUnloadedFormsFunctor::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult BGSSaveLoadGameUtil_GatherUnloadedFormsFunctor_operator_call(uint32_t formID, BGSFormChanges& changes);

    BSContainer::ForEachResult operator()(uint32_t& formID, BGSFormChanges& changes) { return BGSSaveLoadGameUtil_GatherUnloadedFormsFunctor_operator_call(formID, changes); }
};
}

// Calls the functor on each used entry until it says to stop.
template <>
void FormChangesTable::BSTScatterTableBase_ForEachImpl_BGSSaveLoadGameUtil_GatherUnloadedFormsFunctor<BGSSaveLoadGameUtil::GatherUnloadedFormsFunctor>(BGSSaveLoadGameUtil::GatherUnloadedFormsFunctor& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BGSSaveLoadGameUtil_GatherUnloadedFormsFunctor

// @f4 0x140d02a20
namespace ns_BSTScatterTableKernel_GetAt_BGSSaveLoadStructs {
// src: PC_PDB_2019 0x140d02a20

struct TESForm {
    unsigned char data[32];
};

enum BGSChangeFlags : unsigned int {
    kChangeNone = 0
};

struct BGSSaveLoadBaseObjectStats {
    TESForm* pBaseObject;       // +0x00
    unsigned int uiCount;       // +0x08
    unsigned int uiSize;        // +0x0C
    BGSChangeFlags iChangeFlags;// +0x10
};

struct BSTScatterTableEntry {
    TESForm* key;                       // +0x00
    BGSSaveLoadBaseObjectStats value;   // +0x08
    BSTScatterTableEntry* next;         // +0x20
};

struct BSTScatterTableKernel {
    unsigned char pad0[4];              // +0x00
    unsigned int mask;                  // +0x04
    unsigned char pad8[8];              // +0x08
    BSTScatterTableEntry* end;          // +0x10
};

bool BSTScatterTableKernel_GetAt_BGSSaveLoadStructs(const BSTScatterTableKernel* self, const BSTScatterTableEntry* apTable,
                   unsigned int auiHashValue, TESForm** aKey, BGSSaveLoadBaseObjectStats& aValue)
{
    const BSTScatterTableEntry* found = nullptr;
    if (apTable) {
        const BSTScatterTableEntry* entry = &apTable[auiHashValue & (self->mask - 1)];
        if (entry && entry->next) {
            TESForm* key = *aKey;
            do {
                if (entry->key == key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != self->end);
        }
    }
    const bool result = (found != nullptr);
    if (result)
        aValue = found->value;
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSSaveLoadStructs

// @f4 0x140d02b00
namespace ns_BSTScatterTableBase_KillTable_BGSSaveLoadStructs {
extern "C" void ScrapHeap_Deallocate(void* a, void* b);

struct Cls {
    uint8_t unk00[4];
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[8];
    void* unk18;
    void* unk20;
};

struct Node {
    uint8_t unk00[8];
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

extern "C" uint32_t BSTScatterTableBase_KillTable_BGSSaveLoadStructs(Cls* self, void (*callback)(void*, void*), uint8_t flag)
{
    Node* node = static_cast<Node*>(self->unk20);
    uint32_t result = 0;
    if (node != nullptr) {
        uint32_t count = self->count;
        if (count != 0) {
            do {
                --count;
                if (node->unk18 != nullptr) {
                    callback(node, &node->unk08);
                    node->unk18 = nullptr;
                }
                node = reinterpret_cast<Node*>(reinterpret_cast<uint8_t*>(node) + 0x20);
            } while (count != 0);
        }
        if (flag != 0) {
            ScrapHeap_Deallocate(self->unk18, self->unk20);
            self->count = 0;
            self->unk20 = nullptr;
        }
    } else {
        self->count = 0;
    }
    result = self->count;
    self->unk08 = result;
    self->unk0c = result;
    return result;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSSaveLoadStructs

// @f4 0x140d02ba0
namespace ns_BSTScatterTableBase_KillTable_void_TESForm_BGSSaveLoadBaseObjectStats_bool {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void BSTScatterTableBase_KillTable_void_TESForm_BGSSaveLoadBaseObjectStats_bool(uint8_t* self, void (*fn)(void*, void*), bool freeTable) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 32) != nullptr) {
                fn(table, table + 8);
                *reinterpret_cast<void**>(table + 32) = nullptr;
            }
            table += 40;
        }
        if (freeTable) {
            HeapFree(*reinterpret_cast<void**>(self + 0x20));
            *reinterpret_cast<uint32_t*>(self + 4) = 0;
            *reinterpret_cast<void**>(self + 0x20) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(self + 4) = 0;
    }
    uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
    *reinterpret_cast<uint32_t*>(self + 8) = cap;
    *reinterpret_cast<uint32_t*>(self + 0xc) = cap;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_TESForm_BGSSaveLoadBaseObjectStats_bool

// @f4 0x140d02c60
namespace ns_QuickSort_BGSSaveLoadStructs {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_BGSSaveLoadStructs(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_BGSSaveLoadStructs(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_BGSSaveLoadStructs(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_BGSSaveLoadStructs(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_BGSSaveLoadStructs(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_BGSSaveLoadStructs(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace ns_QuickSort_BGSSaveLoadStructs

// @f4 0x140d02ce0
namespace ns_QuickSort_BGSChangeFlagStats_BSTArrayHeapAllocator {
// The empty ordering functor passed by address.  src: reasoned name
struct Less {};

// An array sorted in place; the element count sits at +0x10.  src: reasoned name
struct SortedArray {
    char unknown000[0x10];
    uint32_t size;

    void QuickSort_BGSChangeFlagStats_BSTArrayHeapAllocator();
};

uint32_t ArrayPartitionRecursive_BGSSaveLoadStructs(SortedArray* array, Less* less, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_BGSSaveLoadStructs(SortedArray* array, Less* less, uint32_t low, uint32_t high);

// Quick-sorts the whole array with the given ordering: partition, then sort each side.  src: reasoned name
template <class Compare>
inline void SortAll(SortedArray* array, Compare* compare)
{
    uint32_t count = array->size;
    if (count > 1) {
        uint32_t high = count - 1;
        if (0 < high) {
            uint32_t pivot = ArrayPartitionRecursive_BGSSaveLoadStructs(array, compare, 0, high);
            if (0 < pivot)
                ArrayQuickSortRecursive_BGSSaveLoadStructs(array, compare, 0, pivot - 1);
            if (pivot < array->size - 1)
                ArrayQuickSortRecursive_BGSSaveLoadStructs(array, compare, pivot + 1, high);
        }
    }
}

// Sorts the whole array.
void SortedArray::QuickSort_BGSChangeFlagStats_BSTArrayHeapAllocator()
{
    SortAll(this, &Less());
}
}   // namespace ns_QuickSort_BGSChangeFlagStats_BSTArrayHeapAllocator

// @f4 0x140d02d60
namespace ns_QuickSort_BGSSaveLoadStructs_2 {
struct SortList
{
    uint8_t field_00[0x18];
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_BGSSaveLoadStructs_2(SortList* list, void* context, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_BGSSaveLoadStructs_2(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void QuickSort_BGSSaveLoadStructs_2(SortList* list, void* context)
{
    uint32_t count = list->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = ArrayPartitionRecursive_BGSSaveLoadStructs_2(list, context, 0, last);
            if (pivot != 0)
                ArrayQuickSortRecursive_BGSSaveLoadStructs_2(list, context, 0, pivot - 1);
            if (pivot < list->count - 1)
                ArrayQuickSortRecursive_BGSSaveLoadStructs_2(list, context, pivot + 1, last);
        }
    }
}
}   // namespace ns_QuickSort_BGSSaveLoadStructs_2

// @f4 0x140d02de0
namespace ns_QuickSort_BGSSaveLoadBaseObjectStats_BSScrapArrayAllocator {
// The empty ordering functor passed by address.  src: reasoned name
struct Less {};

// An array sorted in place; the element count sits at +0x18.  src: reasoned name
struct SortedArray {
    char unknown000[0x18];
    uint32_t size;

    void QuickSort_BGSSaveLoadBaseObjectStats_BSScrapArrayAllocator();
};

uint32_t ArrayPartitionRecursive_BGSSaveLoadStructs_2(SortedArray* array, Less* less, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_BGSSaveLoadStructs_2(SortedArray* array, Less* less, uint32_t low, uint32_t high);

// Quick-sorts the whole array with the given ordering: partition, then sort each side.  src: reasoned name
template <class Compare>
inline void SortAll(SortedArray* array, Compare* compare)
{
    uint32_t count = array->size;
    if (count > 1) {
        uint32_t high = count - 1;
        if (0 < high) {
            uint32_t pivot = ArrayPartitionRecursive_BGSSaveLoadStructs_2(array, compare, 0, high);
            if (0 < pivot)
                ArrayQuickSortRecursive_BGSSaveLoadStructs_2(array, compare, 0, pivot - 1);
            if (pivot < array->size - 1)
                ArrayQuickSortRecursive_BGSSaveLoadStructs_2(array, compare, pivot + 1, high);
        }
    }
}

// Sorts the whole array.
void SortedArray::QuickSort_BGSSaveLoadBaseObjectStats_BSScrapArrayAllocator()
{
    SortAll(this, &Less());
}
}   // namespace ns_QuickSort_BGSSaveLoadBaseObjectStats_BSScrapArrayAllocator

// @f4 0x140d031c0
namespace ns_BSTScatterTableBase_SetAtImpl_BGSSaveLoadStructs {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BGSSaveLoadStructs(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BGSSaveLoadStructs(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BGSSaveLoadStructs(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BGSSaveLoadStructs(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_BGSSaveLoadStructs(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSSaveLoadStructs

// @f4 0x140d03250
namespace ns_BSTScatterTableBase_SetAtImpl_BGSSaveLoadStructs_2 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_BGSSaveLoadStructs_2(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BGSSaveLoadStructs_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BGSSaveLoadStructs_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSSaveLoadStructs_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BGSSaveLoadStructs_2(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSSaveLoadStructs_2

// @f4 0x140d032f0
namespace ns_BSScrapArray_BGSSaveLoadBaseObjectStats_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BGSSaveLoadBaseObjectStats>: a BSTArray<BGSSaveLoadBaseObjectStats, BSScrapArrayAllocator>.
class BGSSaveLoadBaseObjectStatsScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BGSSaveLoadBaseObjectStatsScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BGSSaveLoadBaseObjectStatsScrapArray* BGSSaveLoadBaseObjectStatsScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 24  /* sizeof(BGSSaveLoadBaseObjectStats) */);
    return this;
}
}   // namespace ns_BSScrapArray_BGSSaveLoadBaseObjectStats_ctor

// @f4 0x140d033c0
namespace ns_BSTArray_BGSChangeFlagStats_BSTArrayHeapAllocator_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayForCByteEntries(uint8_t* fields, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayHeapAllocator_ctor(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase_InitialReserve(entries, &callback, count, 0xc);
    return fields;
}
}   // namespace ns_BSTArray_BGSChangeFlagStats_BSTArrayHeapAllocator_ctor

// @f4 0x140d03420
namespace ns_BSTArray_BGSSaveLoadBaseObjectStats_BSScrapArrayAllocator_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BGSSaveLoadBaseObjectStats, BSScrapArrayAllocator>
class BGSSaveLoadBaseObjectStatsScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BGSSaveLoadBaseObjectStatsScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BGSSaveLoadBaseObjectStatsScrapBSTArray* BGSSaveLoadBaseObjectStatsScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 24  /* sizeof(BGSSaveLoadBaseObjectStats) */);
    return this;
}
}   // namespace ns_BSTArray_BGSSaveLoadBaseObjectStats_BSScrapArrayAllocator_ctor

// @f4 0x140d034b0
namespace ns_BSTDefaultScrapScatterTable_unsigned_int_BGSFormChanges_ctor {
extern const char BSTScatterTableKernel_deadbeef_227[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_unsigned_int_BGSFormChanges_ctor(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_227;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTDefaultScrapScatterTable_unsigned_int_BGSFormChanges_ctor

// @f4 0x140d03530
namespace ns_BSTHashMapBase_ctor_BGSSaveLoadStructs {
// The two handles the object takes from the database.
struct DatabaseHandles
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles handles; // 0x20
};

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_227;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTHashMapBase_ctor_BGSSaveLoadStructs(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_227;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTHashMapBase_ctor_BGSSaveLoadStructs

// @f4 0x140d035d0
namespace ns_BSTScatterTableBase_ctor_BGSSaveLoadStructs {
extern const char BSTScatterTableKernel_deadbeef_227[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTScatterTableBase_ctor_BGSSaveLoadStructs(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_227;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTScatterTableBase_ctor_BGSSaveLoadStructs

// @f4 0x140d03710
namespace ns_BSTScatterTableScrapAllocator_ctor_BGSSaveLoadStructs {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_BGSSaveLoadStructs(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_BGSSaveLoadStructs

// @f4 0x140d03750
namespace ns_BSTScrapHashMap_unsigned_int_BGSFormChanges_ctor {
// The two handles the object takes from the database.
struct DatabaseHandles
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles handles; // 0x20
};

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_227;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTScrapHashMap_unsigned_int_BGSFormChanges_ctor(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_227;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTScrapHashMap_unsigned_int_BGSFormChanges_ctor

// @f4 0x140d037b0
namespace ns_NiTMap_ENUM_FORM_ID_BSSimpleList_SavedFormData_ctor {
// NiTMap<ENUM_FORM_ID, BSSimpleList<SavedFormData*>*> constructor.  The two vtables below are the
// NiTMapBase and NiTMap vtables of this instantiation (src: RTTI / vtable names).
extern void* NiTMapBase_vftable_7;
extern void* NiTMap_ENUM_FORM_ID_BSSimpleList_SavedFormData_vftable;

void* NiMalloc_u_int64(uint32_t size);

struct NiTMapImpl {
    void* vtable;
    uint32_t bucketCount;
    uint32_t padding;
    void* buckets;
    uint32_t itemCount;
};

// src: RTTI vtable symbols of NiTMap<ENUM_FORM_ID, BSSimpleList<SavedFormData*>*>.
NiTMapImpl* NiTMap_ENUM_FORM_ID_BSSimpleList_SavedFormData_ctor(NiTMapImpl* self, uint32_t count) {
    self->vtable = &NiTMapBase_vftable_7;
    self->bucketCount = count;
    self->itemCount = 0;
    self->buckets = NiMalloc_u_int64(count * 8);
    memset(self->buckets, 0, (size_t)self->bucketCount * 8);
    self->vtable = &NiTMap_ENUM_FORM_ID_BSSimpleList_SavedFormData_vftable;
    return self;
}
}   // namespace ns_NiTMap_ENUM_FORM_ID_BSSimpleList_SavedFormData_ctor

// @f4 0x140d03810
namespace ns_NiTMapBase_ctor_BGSSaveLoadStructs {
extern "C" void *NiMalloc_u_int64(unsigned int bytes);
extern "C" char NiTMapBase_vftable_7;

struct MapStub
{
    void *vtable;
    unsigned int bucketCount;
    unsigned int pad0c;
    void *buckets;
    unsigned int size;

    // src: RTTI vtable ??_7?$NiTMapBase@V?$NiTPointerAllocator@_K@@PEBVNiObject@@I@@6B@ - stores the table vtable,
    // allocates the bucket array and clears it.
    MapStub *NiTMapBase_ctor_BGSSaveLoadStructs(unsigned int buckets_);
};

MapStub *MapStub::NiTMapBase_ctor_BGSSaveLoadStructs(unsigned int buckets_)
{
    this->bucketCount = buckets_;
    this->vtable = &NiTMapBase_vftable_7;
    this->size = 0;

    void *table = NiMalloc_u_int64(buckets_ * 8);
    this->buckets = table;
    memset(table, 0, (size_t)this->bucketCount * 8);

    return this;
}
}   // namespace ns_NiTMapBase_ctor_BGSSaveLoadStructs

// @f4 0x140d038f0
namespace ns_BGSSaveLoadGameUtil_GatherUnloadedFormsFunctor_ctor {
// The two handles the object takes from the database.
struct DatabaseHandles
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles handles; // 0x20
};

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_227;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BGSSaveLoadGameUtil_GatherUnloadedFormsFunctor_ctor(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_227;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BGSSaveLoadGameUtil_GatherUnloadedFormsFunctor_ctor

// @f4 0x140d039a0
namespace ns_BGSSaveLoadUtilities_ZLibAllocator_ctor {
class ScrapHeap {
public:
    void* ScrapHeap_Allocate_u_int64_u_int64(size_t size, uint32_t alignment);
};

class MemoryManager {
public:
    ScrapHeap* GetThreadScrapHeap();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct ScrapBuffer {
    __forceinline explicit ScrapBuffer(uint32_t capacity)
        : data(GetMemoryManager()->GetThreadScrapHeap()->ScrapHeap_Allocate_u_int64_u_int64(capacity, 8)), capacity(capacity), size(0) {}

    ScrapBuffer* BGSSaveLoadUtilities_ZLibAllocator_ctor(uint32_t capacity);

    void* data;
    uint32_t capacity;
    uint32_t size;
};

// Constructs the buffer in place on the thread's scrap heap.
ScrapBuffer* ScrapBuffer::BGSSaveLoadUtilities_ZLibAllocator_ctor(uint32_t capacity) {
    this->ScrapBuffer::ScrapBuffer(capacity);
    return this;
}
}   // namespace ns_BGSSaveLoadUtilities_ZLibAllocator_ctor

// @f4 0x140d03a10
namespace ns_BGSSaveLoadUtilities_ZLibDeflateAllocator_ctor {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void* ScrapHeap_Allocate_u_int64_u_int64(void* self, uint32_t count, uint32_t size);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    void* data;
    uint64_t count;
};

extern "C" Cls* BGSSaveLoadUtilities_ZLibDeflateAllocator_ctor(Cls* self)
{
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* alloc = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    void* mem = ScrapHeap_Allocate_u_int64_u_int64(alloc, 0x41720, 8);
    self->count = 0x41720;
    self->data = mem;
    return self;
}
}   // namespace ns_BGSSaveLoadUtilities_ZLibDeflateAllocator_ctor

// @f4 0x140d03a70
namespace ns_BGSSaveLoadUtilities_ZLibInflateAllocator_ctor {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void* ScrapHeap_Allocate_u_int64_u_int64(void* self, uint32_t count, uint32_t size);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    void* data;
    uint64_t count;
};

extern "C" Cls* BGSSaveLoadUtilities_ZLibInflateAllocator_ctor(Cls* self)
{
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    void* result = ScrapHeap_Allocate_u_int64_u_int64(heap, 0x9be8, 8);
    self->count = 0x9be8;
    self->data = result;
    return self;
}
}   // namespace ns_BGSSaveLoadUtilities_ZLibInflateAllocator_ctor

// @f4 0x140d03ad0
namespace ns_BSScrapArray_BGSSaveLoadBaseObjectStats_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_BGSSaveLoadBaseObjectStats_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_BGSSaveLoadBaseObjectStats_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BGSSaveLoadBaseObjectStats_dtor

// @f4 0x140d03b00
namespace ns_BSSimpleList_MiscSaveStat_dtor {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_MiscSaveStat_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_MiscSaveStat_dtor(node);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace ns_BSSimpleList_MiscSaveStat_dtor

// @f4 0x140d03ba0
namespace ns_BSTArray_BGSChangeFlagStats_BSTArrayHeapAllocator_dtor {
struct BGSChangeFlagStats;  // BGSChangeFlagStats
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSChangeFlagStats, BSTArrayHeapAllocator>
struct BGSChangeFlagStatsArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSChangeFlagStats_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSChangeFlagStatsArray::BSTArray_BGSChangeFlagStats_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSChangeFlagStats_BSTArrayHeapAllocator_dtor

// @f4 0x140d03be0
namespace ns_BSTArray_BGSSaveLoadBaseObjectStats_BSScrapArrayAllocator_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BGSSaveLoadBaseObjectStats_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BGSSaveLoadBaseObjectStats_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BGSSaveLoadBaseObjectStats_BSScrapArrayAllocator_dtor

// @f4 0x140d03c70
namespace ns_BSTScatterTableBase_dtor_BGSSaveLoadStructs {
struct Object
{
    uint64_t key;
    uint64_t value;
    uint64_t unk10;
    Object* next;
};

struct Owner
{
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    void* allocator;
    Object* buckets;
};

void BSTScatterTableKernel_NoOpFunctor_BGSSaveLoadStructs(Object* entry, uint64_t* value);
void ScrapHeap_Deallocate(void* allocator, void* block);

void BSTScatterTableBase_dtor_BGSSaveLoadStructs(Owner* owner)
{
    Object* entry = owner->buckets;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    BSTScatterTableKernel_NoOpFunctor_BGSSaveLoadStructs(entry, &entry->value);
                    entry->next = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(owner->allocator, owner->buckets);
        owner->count = 0;
        owner->unk08 = 0;
        owner->buckets = 0;
        owner->unk0c = 0;
    } else {
        owner->count = 0;
        owner->unk08 = 0;
        owner->unk0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSSaveLoadStructs

// @f4 0x140d03d10
namespace ns_BSTScatterTableBase_dtor_BGSSaveLoadStructs_2 {
extern "C" {
void BSTScatterTableKernel_NoOpFunctor_TESForm_BGSSaveLoadBaseObjectStats(void* entry, void* val);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void BSTScatterTableBase_dtor_BGSSaveLoadStructs_2(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 32)) {
                BSTScatterTableKernel_NoOpFunctor_TESForm_BGSSaveLoadBaseObjectStats(entries, entries + 8);
                *reinterpret_cast<void**>(entries + 32) = nullptr;
            }
            entries += 40;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSSaveLoadStructs_2

// @f4 0x140d03e40
namespace ns_NiTMap_ENUM_FORM_ID_BSSimpleList_SavedFormData_dtor {
// NiTMap<ENUM_FORM_ID, BSSimpleList<SavedFormData*>*> (Gamebryo hash map; hash table at +0x10).  src: RTTI
struct NiTMap_ENUM_FORM_ID_BSSimpleList_SavedFormData {
    const void* const* vtable;
    uint32_t m_uiHashSize;
    void** m_ppkHashTable;
};

// vtables of NiTMap and of its NiTMapBase (src: RTTI)
extern const void* const NiTMap_ENUM_FORM_ID_BSSimpleList_SavedFormData_vftable[];
extern const void* const NiTMapBase_vftable_7[];
// RemoveAll of this map type
void NiTMapBase_RemoveAll_BGSSaveLoadStructs(NiTMap_ENUM_FORM_ID_BSSimpleList_SavedFormData* map);
// NiFree
void NiFree_void(void* memory);

// src: RTTI: destructor of NiTMap<ENUM_FORM_ID, BSSimpleList<SavedFormData*>*> (NiTMapBase destructor inlined)
void DestroyNiTMap_ENUM_FORM_ID_BSSimpleList_SavedFormData(NiTMap_ENUM_FORM_ID_BSSimpleList_SavedFormData* map)
{
    map->vtable = NiTMap_ENUM_FORM_ID_BSSimpleList_SavedFormData_vftable;
    NiTMapBase_RemoveAll_BGSSaveLoadStructs(map);
    map->vtable = NiTMapBase_vftable_7;
    NiTMapBase_RemoveAll_BGSSaveLoadStructs(map);
    NiFree_void(map->m_ppkHashTable);
}
}   // namespace ns_NiTMap_ENUM_FORM_ID_BSSimpleList_SavedFormData_dtor

// @f4 0x140d03e80
namespace ns_NiTMapBase_dtor_BGSSaveLoadStructs {
void NiTMapBase_RemoveAll_BGSSaveLoadStructs(char*);
void NiFree_void(char*);
extern char NiTMapBase_vftable_7[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void NiTMapBase_dtor_BGSSaveLoadStructs(char* arg0)
{
    *reinterpret_cast<char**>(arg0) = NiTMapBase_vftable_7;
    NiTMapBase_RemoveAll_BGSSaveLoadStructs(arg0);
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x10));
    NiFree_void(value2);
}
}   // namespace ns_NiTMapBase_dtor_BGSSaveLoadStructs

// @f4 0x140d03f10
namespace ns_BGSSaveLoadUtilities_ZLibAllocator_dtor {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BGSSaveLoadUtilities_ZLibAllocator_dtor(void* const* storage)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, *storage);
}
}   // namespace ns_BGSSaveLoadUtilities_ZLibAllocator_dtor

// @f4 0x140d03f60
namespace ns_BGSSaveLoadUtilities_ZLibDeflateAllocator_dtor {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BGSSaveLoadUtilities_ZLibDeflateAllocator_dtor(void* const* storage)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, *storage);
}
}   // namespace ns_BGSSaveLoadUtilities_ZLibDeflateAllocator_dtor

// @f4 0x140d03fb0
namespace ns_BGSSaveLoadUtilities_ZLibInflateAllocator_dtor {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BGSSaveLoadUtilities_ZLibInflateAllocator_dtor(void* const* storage)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, *storage);
}
}   // namespace ns_BGSSaveLoadUtilities_ZLibInflateAllocator_dtor

// @f4 0x140d04110
namespace ns_BGSSaveLoadGameUtil_BuildStatsFunctor_operator_call {
class TESForm {
public:
	static TESForm* GetFormByNumericID(uint32_t aiID);
	uint8_t pad[0x1A];
	uint8_t cFormType;
};

class BGSChangeFlags {
public:
	uint32_t uiFlags;
};

class BGSSaveFormBuffer {
public:
	uint32_t GetOverhead();
	uint8_t pad[0x14];
	uint32_t uiUncompressedSize;
	uint8_t pad2[0x20 - 0x18];
	uint8_t ucVersion;
};

class BGSUnloadedFormBuffer {
public:
	uint32_t GetOverhead() const;
	uint32_t GetDataSize() const;
	uint32_t GetUncompressedSize() const;
	const uint8_t* pData;
};

class BGSFormChanges {
public:
	BGSChangeFlags iChangeFlags;
	BGSUnloadedFormBuffer UnloadedFormBuffer;
};

enum ENUM_FORM_ID { kFormIDDummy = 0x7FFFFFFF };

namespace BGSSaveLoadGameUtil { struct BuildStatsFunctor; }

class BGSSaveLoadStatsMap {
public:
	friend struct BGSSaveLoadGameUtil::BuildStatsFunctor;
protected:
	void AddForm(uint32_t aiFormID, TESForm* apForm, ENUM_FORM_ID aeFormType, BGSChangeFlags aChangeFlags, uint32_t auiUncompressedSize, uint32_t auiDataSize, uint32_t auiOverhead, uint32_t auiExtra, uint8_t aucVersion, bool abFlag);
	void SaveForm(TESForm* apForm, BGSChangeFlags aChangeFlags, BGSSaveFormBuffer* apBuffer);
	uint32_t GetCompressedSize(const BGSSaveFormBuffer& arBuffer);
public:
	uint8_t pad[0x38];
	uint32_t uiFlags;
};

extern uint32_t iSaveGameFormTypeCount;
extern uint32_t cSaveGameFormTypes[];

namespace BSContainer {
	enum ForEachResult { kStop = 0, kContinue = 1 };
}

namespace BGSSaveLoadGameUtil {
	struct BuildStatsFunctor {
		BSContainer::ForEachResult operator()(uint32_t aiFormID, const BGSFormChanges& arChanges) const;
		BGSSaveLoadStatsMap* pMap;
		BGSSaveFormBuffer* pBuffer;
	};
}

// src: PC_PDB_2019 0x140d04110
BSContainer::ForEachResult BGSSaveLoadGameUtil::BuildStatsFunctor::operator()(uint32_t aiFormID, const BGSFormChanges& arChanges) const
{
	const uint8_t* pData = arChanges.UnloadedFormBuffer.pData;
	if (pData && ((uint8_t)(pMap->uiFlags >> 1) & 1) == 0) {
		uint8_t ucType = pData[0];
		ucType &= 0x3F;
		uint8_t ucVersion = pData[1];
		ENUM_FORM_ID eFormType = (ENUM_FORM_ID)(ucType < iSaveGameFormTypeCount ? cSaveGameFormTypes[ucType] : 0);
		uint32_t uiOverhead = arChanges.UnloadedFormBuffer.GetOverhead();
		uint32_t uiDataSize = arChanges.UnloadedFormBuffer.GetDataSize();
		uint32_t uiUncompressed = arChanges.UnloadedFormBuffer.GetUncompressedSize();
		pMap->AddForm(aiFormID, 0, eFormType, arChanges.iChangeFlags, uiUncompressed, uiDataSize, uiOverhead, 0, ucVersion, false);
	} else if (!arChanges.UnloadedFormBuffer.pData) {
		TESForm* pForm = TESForm::GetFormByNumericID(aiFormID);
		if (pForm) {
			pMap->SaveForm(pForm, arChanges.iChangeFlags, pBuffer);
			uint32_t uiCompressed = pMap->GetCompressedSize(*pBuffer);
			ENUM_FORM_ID eFormType = (ENUM_FORM_ID)pForm->cFormType;
			uint8_t ucVersion = pBuffer->ucVersion;
			uint32_t uiUncompressed = pBuffer->uiUncompressedSize;
			uint32_t uiOverhead = pBuffer->GetOverhead();
			pMap->AddForm(aiFormID, pForm, eFormType, arChanges.iChangeFlags, uiUncompressed, uiCompressed, uiOverhead, 0, ucVersion, false);
		}
	}
	return BSContainer::kContinue;
}
}   // namespace ns_BGSSaveLoadGameUtil_BuildStatsFunctor_operator_call

// @f4 0x140d04270
namespace ns_BGSSaveLoadGameUtil_GatherUnloadedFormsFunctor_operator_call {
// addr: 0x140d04270
// src: public symbol PC_PDB_2019 0x140d04270 (BGSSaveLoadGameUtil::GatherUnloadedFormsFunctor::operator())

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t& result, uint32_t data, uint32_t start) throw();   // BSCRC32::GenerateCRC

class BGSFormChanges
{
public:
    char pad0[8];
    void* pData;   // 0x08
};

struct Entry;

struct NoOpPreviousValueFunctor
{
};

struct Kernel
{
    char pad0[0x20];
    Entry* entries;   // 0x20

    bool BSTScatterTableKernel_SetAt_BGSSaveLoadStructs(Entry* apEntries, uint32_t auiHash, const uint32_t& akKey, const BGSFormChanges& akValue, NoOpPreviousValueFunctor& arFunctor) throw();   // SetAt
    void BSTScatterTableBase_Rehash_BGSSaveLoadStructs() throw();   // Rehash

    static __forceinline uint32_t CalcHash(const uint32_t& akKey)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int_u_int(hash, akKey, 0);
        return hash;
    }

    __forceinline void Insert(const uint32_t& akKey, const BGSFormChanges& akValue)
    {
        const uint32_t hash = CalcHash(akKey);
        NoOpPreviousValueFunctor functor;
        while (!BSTScatterTableKernel_SetAt_BGSSaveLoadStructs(entries, hash, akKey, akValue, functor))
            BSTScatterTableBase_Rehash_BGSSaveLoadStructs();
    }
};

enum ForEachResult
{
    FER_STOP = 0,
    FER_CONTINUE = 1
};

class GatherUnloadedFormsFunctor_140d04270
{
public:
    char pad0[8];
    Kernel kUnloadedForms;   // 0x08

    ForEachResult BGSSaveLoadGameUtil_GatherUnloadedFormsFunctor_operator_call(unsigned int aiFormID, const BGSFormChanges& arChanges);
};

ForEachResult GatherUnloadedFormsFunctor_140d04270::BGSSaveLoadGameUtil_GatherUnloadedFormsFunctor_operator_call(unsigned int aiFormID, const BGSFormChanges& arChanges)
{
    if (arChanges.pData)
        kUnloadedForms.Insert(aiFormID, arChanges);
    return FER_CONTINUE;
}
}   // namespace ns_BGSSaveLoadGameUtil_GatherUnloadedFormsFunctor_operator_call

// @f4 0x140d04320
namespace ns_BSSimpleList_MiscSaveStat_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSSimpleList_MiscSaveStat_RemoveAll(void*, int, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSSimpleList_MiscSaveStat_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSSimpleList_MiscSaveStat_RemoveAll(apArg1, 0, 0);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSSimpleList_MiscSaveStat_scalar_deleting_dtor

// @f4 0x140d04380
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSSaveLoadStructs {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSSaveLoadStructs(void** self, uint32_t flags) {
    self[4] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSSaveLoadStructs

// @f4 0x140d043d0
namespace ns_NiTMap_ENUM_FORM_ID_BSSimpleList_SavedFormData_scalar_deleting_dtor {
void NiTMapBase_RemoveAll_BGSSaveLoadStructs(void* map);
void NiFree_void(void* storage);
extern const void* const NiTMap_ENUM_FORM_ID_BSSimpleList_SavedFormData_vftable[];
extern const void* const NiTMapBase_vftable_7[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI NiTMapENUM_FORM_IDBSSimpleListSavedFormData; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiTMapENUM_FORM_IDBSSimpleListSavedFormData(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = NiTMap_ENUM_FORM_ID_BSSimpleList_SavedFormData_vftable;
    NiTMapBase_RemoveAll_BGSSaveLoadStructs(object);
    *static_cast<const void* const**>(object) = NiTMapBase_vftable_7;
    NiTMapBase_RemoveAll_BGSSaveLoadStructs(object);
    NiFree_void(*reinterpret_cast<void**>(static_cast<unsigned char*>(object) + 0x10));
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_NiTMap_ENUM_FORM_ID_BSSimpleList_SavedFormData_scalar_deleting_dtor

// @f4 0x140d04450
namespace ns_NiTMapBase_scalar_deleting_dtor_BGSSaveLoadStructs {
void NiTMapBase_RemoveAll_BGSSaveLoadStructs(void* map);
void NiFree_void(void* storage);
extern const void* const NiTMapBase_vftable_7[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI NiTMapBaseDFALLNiTMapItemENUM_FORM_IDBSSimpleListSavedFormDataENUM_FORM_IDBSSimpleListSavedFormData; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiTMapBaseDFALLNiTMapItemENUM_FORM_IDBSSimpleListSavedFormDataENUM_FORM_IDBSSimpleListSavedFormData(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = NiTMapBase_vftable_7;
    NiTMapBase_RemoveAll_BGSSaveLoadStructs(object);
    NiFree_void(*reinterpret_cast<void**>(static_cast<unsigned char*>(object) + 0x10));
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_NiTMapBase_scalar_deleting_dtor_BGSSaveLoadStructs

// @f4 0x140d044c0
namespace ns_BGSSaveLoadStatsMap_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSSaveLoadStatsMap_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSSaveLoadStatsMap_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSSaveLoadStatsMap_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BGSSaveLoadStatsMap_scalar_deleting_dtor

// @f4 0x140d04520
namespace ns_BSTArray_BGSChangeFlagStats_BSTArrayHeapAllocator_Add {
extern "C" uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* self, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);
extern "C" void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;

struct Element {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct Array {
    Element* data;
    uint32_t capacity;
    uint32_t pad0c;
    BSTArrayBase base;
};

extern "C" uint32_t BSTArray_BGSChangeFlagStats_BSTArrayHeapAllocator_Add(Array* self, Element* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(reinterpret_cast<BSTArrayHeapAllocator*>(self));
    *reinterpret_cast<void**>(&functor) = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    uint32_t index = BSTArrayBase_AddUninitialized(&self->base, functor, self->capacity, 0xc);
    Element* dest = reinterpret_cast<Element*>(
        reinterpret_cast<uint8_t*>(self->data) + static_cast<uint64_t>(index) * 0xc);
    if (dest != nullptr) {
        dest->unk00 = item->unk00;
        dest->unk04 = item->unk04;
        dest->unk08 = item->unk08;
    }
    return index;
}
}   // namespace ns_BSTArray_BGSChangeFlagStats_BSTArrayHeapAllocator_Add

// @f4 0x140d04590
namespace ns_BSTArray_BGSSaveLoadBaseObjectStats_BSScrapArrayAllocator_Add {
// BGSSaveLoadBaseObjectStats
struct BGSSaveLoadBaseObjectStats {
    uint64_t value0;
    uint64_t value1;
    uint64_t value2;
};
class ScrapHeap;

// BSTArray<BGSSaveLoadBaseObjectStats, BSScrapArrayAllocator>
struct BGSSaveLoadBaseObjectStatsArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const BGSSaveLoadBaseObjectStats& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BGSSaveLoadBaseObjectStatsArrayScrap::Add(const BGSSaveLoadBaseObjectStats& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSSaveLoadBaseObjectStats));
    if (index != (uint32_t)-1) {
        new (&static_cast<BGSSaveLoadBaseObjectStats*>(data)[index]) BGSSaveLoadBaseObjectStats(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BGSSaveLoadBaseObjectStats_BSScrapArrayAllocator_Add

// @f4 0x140d04610
namespace ns_BSSimpleList_MiscSaveStat_AddHead {
// Chain link: a stored value and the next link.
struct ValueChainNode {
    ValueChainNode(void* initialValue) {
        next = 0;
        value = initialValue;
    }
    void* value;
    ValueChainNode* next;
};


extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_MiscSaveStat_AddHead(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}
}   // namespace ns_BSSimpleList_MiscSaveStat_AddHead

// @f4 0x140d046b0
namespace ns_BSSimpleList_SavedFormData_AddHead {
// Chain link: a stored value and the next link.
struct ValueChainNode {
    ValueChainNode(void* initialValue) {
        next = 0;
        value = initialValue;
    }
    void* value;
    ValueChainNode* next;
};


extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_SavedFormData_AddHead(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}
}   // namespace ns_BSSimpleList_SavedFormData_AddHead

// @f4 0x140d04780
namespace ns_BSTArray_BGSChangeFlagStats_BSTArrayHeapAllocator_AddUninitialized {
struct BGSChangeFlagStats;  // BGSChangeFlagStats

// BSTArray<BGSChangeFlagStats, BSTArrayHeapAllocator>
struct BGSChangeFlagStatsArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSChangeFlagStatsArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(BGSChangeFlagStats) */);
}
}   // namespace ns_BSTArray_BGSChangeFlagStats_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140d047c0
namespace ns_BSTArray_AddUninitialized_BGSSaveLoadStructs {
struct BGSSaveLoadBaseObjectStats;  // BGSSaveLoadBaseObjectStats
class ScrapHeap;

// BSTArray<BGSSaveLoadBaseObjectStats, BSScrapArrayAllocator>
struct BGSSaveLoadBaseObjectStatsArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSSaveLoadBaseObjectStatsArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(BGSSaveLoadBaseObjectStats) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BGSSaveLoadStructs

// @f4 0x140d04800
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSSaveLoadStructs {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSSaveLoadStructs(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 40;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSSaveLoadStructs

// @f4 0x140d04870
namespace ns_DFALL_NiTMapItem_ENUM_FORM_ID_BSSimpleList_SavedFormData_Allocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* DFALL_NiTMapItem_ENUM_FORM_ID_BSSimpleList_SavedFormData_Allocate()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 24, 0, false);
}
}   // namespace ns_DFALL_NiTMapItem_ENUM_FORM_ID_BSSimpleList_SavedFormData_Allocate

// @f4 0x140d048d0
namespace ns_BGSSaveLoadUtilities_ZLibAllocator_Allocate {
struct ZlibWorkBuffer
{
    char* memory;           // 0x00
    unsigned int capacity;  // 0x08
    unsigned int used;      // 0x0c
};

// Allocation callback given to zlib: takes the next piece of the work buffer.
void* BGSSaveLoadUtilities_ZLibAllocator_Allocate(void* opaque, unsigned int itemCount, unsigned int itemSize)
{
    ZlibWorkBuffer* buffer = static_cast<ZlibWorkBuffer*>(opaque);
    void* piece = buffer->memory + buffer->used;
    buffer->used += itemCount * itemSize;
    return piece;
}
}   // namespace ns_BGSSaveLoadUtilities_ZLibAllocator_Allocate

// @f4 0x140d04a10
namespace ns_BSTArray_BGSChangeFlagStats_BSTArrayHeapAllocator_Clear {
struct BGSChangeFlagStats;  // BGSChangeFlagStats

// BSTArray<BGSChangeFlagStats, BSTArrayHeapAllocator>
struct BGSChangeFlagStatsArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSChangeFlagStatsArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSChangeFlagStats_BSTArrayHeapAllocator_Clear

// @f4 0x140d04a40
namespace ns_BSTArray_BGSSaveLoadBaseObjectStats_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BGSSaveLoadBaseObjectStats_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BGSSaveLoadBaseObjectStats_BSScrapArrayAllocator_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BGSSaveLoadBaseObjectStats_BSScrapArrayAllocator_Clear

// @f4 0x140d04a70
namespace ns_NiTMapBase_ClearValue_NiTMapItem_ENUM_FORM_ID_BSSimpleList_SavedFormData {
enum ENUM_FORM_ID : int;

struct SavedFormData;

template <class T> class BSSimpleList;

template <class T> class DFALL;

template <class T0, class T1, class T2> class NiTMapBase;

template <class T0, class T1> class NiTMapItem;

// src: RTTI (slot 4 of NiTMapBase<DFALL<NiTMapItem<ENUM_FORM_ID, BSSimpleList<SavedFormData*>*>>, ENUM_FORM_ID, BSSimpleList<SavedFormData*>*>'s vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void NiTMapBase_ClearValue_NiTMapItem_ENUM_FORM_ID_BSSimpleList_SavedFormData(NiTMapBase<DFALL<NiTMapItem<ENUM_FORM_ID, BSSimpleList<SavedFormData*>*>>, ENUM_FORM_ID, BSSimpleList<SavedFormData*>*>* object)
{
}
}   // namespace ns_NiTMapBase_ClearValue_NiTMapItem_ENUM_FORM_ID_BSSimpleList_SavedFormData

// @f4 0x140d04a80
namespace ns_BSTScatterTableKernel_ConstructEntry_BGSSaveLoadStructs {
void BSTScatterTableKernel_ConstructEntry_BGSSaveLoadStructs(uint32_t *argument1,uint64_t argument2,uint32_t *argument3,uint32_t *argument4)

{

  if (argument1 != (uint32_t *)0x0) {

    *argument1 = *argument3;

    argument1[2] = *argument4;

    *(uint64_t *)(argument1 + 4) = 0;

    *(uint64_t *)(argument1 + 4) = *(uint64_t *)(argument4 + 2);

    *(uint64_t *)(argument1 + 6) = argument2;

  }

  return;

}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BGSSaveLoadStructs

// @f4 0x140d04ab0
namespace ns_BSTScatterTableKernel_ConstructEntry_BGSSaveLoadStructs_2 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableKernel_ConstructEntry_BGSSaveLoadStructs_2(char* arg0, char* arg1, char* arg2, char* arg3)
{
    if (arg0 != 0) {
        char* value1 = *reinterpret_cast<char**>(arg2);
        *reinterpret_cast<char**>(arg0) = value1;
        char* value2 = *reinterpret_cast<char**>(arg3);
        *reinterpret_cast<char**>((arg0 + 0x8)) = value2;
        char* value3 = *reinterpret_cast<char**>((arg3 + 0x8));
        *reinterpret_cast<char**>((arg0 + 0x10)) = value3;
        char* value4 = *reinterpret_cast<char**>((arg3 + 0x10));
        *reinterpret_cast<char**>((arg0 + 0x20)) = arg1;
        *reinterpret_cast<char**>((arg0 + 0x18)) = value4;
    }
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BGSSaveLoadStructs_2

// @f4 0x140d04ae0
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSSaveLoadStructs {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSSaveLoadStructs(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSSaveLoadStructs

// @f4 0x140d04b30
namespace ns_DFALL_NiTMapItem_ENUM_FORM_ID_BSSimpleList_SavedFormData_Deallocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void DFALL_NiTMapItem_ENUM_FORM_ID_BSSimpleList_SavedFormData_Deallocate(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_DFALL_NiTMapItem_ENUM_FORM_ID_BSSimpleList_SavedFormData_Deallocate

// @f4 0x140d04b70
namespace ns_NiTMap_ENUM_FORM_ID_BSSimpleList_SavedFormData_DeleteItem {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct NiTMap_TESFile_TESWorldSpace_OFFSET_DATA_DeleteItem_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void NiTMap_ENUM_FORM_ID_BSSimpleList_SavedFormData_DeleteItem(void* self, NiTMap_TESFile_TESWorldSpace_OFFSET_DATA_DeleteItem_Struct* ptr)
{
    ptr->unk10 = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, false);
}
}   // namespace ns_NiTMap_ENUM_FORM_ID_BSSimpleList_SavedFormData_DeleteItem

// @f4 0x140d04cc0
namespace ns_BGSSaveLoadUtilities_ZLibAllocator_Free {
// Same code as 0x140043a30 (matched). Original name unknown.

void BGSSaveLoadUtilities_ZLibAllocator_Free()
{
}
}   // namespace ns_BGSSaveLoadUtilities_ZLibAllocator_Free

// @f4 0x140d04d10
namespace ns_BSTHashMapBase_GetAt_TESForm_BGSSaveLoadBaseObjectStats {
struct HashTable;

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_BGSSaveLoadStructs(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, key, 0);
        return BSTScatterTableKernel_GetAt_BGSSaveLoadStructs(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt_TESForm_BGSSaveLoadBaseObjectStats(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace ns_BSTHashMapBase_GetAt_TESForm_BGSSaveLoadBaseObjectStats

// @f4 0x140d04dc0
namespace ns_BSTScatterTableKernel_GetAt_BGSSaveLoadStructs_2 {
struct Entry
{
    void* key;
    uint8_t unknown008[0x18];
    Entry* next;
};

struct Table
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    void* endMarker;
};

struct KeyReference
{
    void* pointer;
};

Entry* BSTScatterTableKernel_GetAt_BGSSaveLoadStructs_2(Table* table, Entry* buckets, uint32_t hash, KeyReference* key)
{
    Entry* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        Entry* entry = &buckets[bucket];
        if (entry != NULL && entry->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (entry->key == target)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != table->endMarker);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSSaveLoadStructs_2

// @f4 0x140d04e20
namespace ns_NiTMapBase_GetAt_ENUM_FORM_ID_BSSimpleList_SavedFormData {
// src: New Vegas Hash-map lookup by key reference.

struct CombatThreatRecord
{
    void* m_pThreatActor;
    float fRadius;
    void* m_fStartTime;
};

struct NiTMapItem
{
    NiTMapItem* pkNext;
    unsigned int uiHash;
    CombatThreatRecord* pkData;
};

struct NiTMapBase
{
    int m_uiHashSize;
    NiTMapItem** m_ppkHashTable;
    virtual ~NiTMapBase();
    virtual unsigned int __thiscall GetHash(unsigned int key);
    virtual bool __thiscall Matches(unsigned int key, unsigned int uiHash);
    bool __thiscall GetAt(unsigned int key, CombatThreatRecord*& value);
};


bool __thiscall NiTMapBase::GetAt(unsigned int key, CombatThreatRecord*& value)
{
    NiTMapItem* item;
    unsigned int index = GetHash(key);
    item = m_ppkHashTable[index];
    while (item)
    {
        if (Matches(key, item->uiHash))
        {
            value = item->pkData;
            return true;
        }
        item = item->pkNext;
    }
    return false;
}
}   // namespace ns_NiTMapBase_GetAt_ENUM_FORM_ID_BSSimpleList_SavedFormData

// @f4 0x140d04ed0
namespace ns_BSTScatterTableBase_GetAtImpl_BGSSaveLoadStructs {
// Hash helper: writes the CRC32 of a key into a_crc.
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* a_crc, uint32_t a_key, uint32_t a_initial);

// src: PDB 1.10.155
struct BGSFormChanges
{
	struct ChangeFlags
	{
		uint64_t iFlags;
	};
	ChangeFlags iChangeFlags;
	struct UnloadedFormBufferState
	{
		struct BufferState
		{
			void* pBuffer;
		};
		BufferState Buffer;
	};
	UnloadedFormBufferState UnloadedFormBuffer;
};

// src: PDB 1.10.155
struct BSTScatterTableEntry
{
	uint32_t Key;
	BGSFormChanges Value;
	BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155
struct BSTScatterTableBase
{
	uint32_t unk00;
	uint32_t uiSize;
	void* unk08;
	BSTScatterTableEntry* pTerminator;
	void* unk18;
	BSTScatterTableEntry* pTable;
};

bool BSTScatterTableBase_GetAtImpl_BGSSaveLoadStructs(BSTScatterTableBase* a_this, const uint32_t& a_key, BGSFormChanges& a_value)
{
	uint32_t hash;
	BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, a_key, 0);

	BSTScatterTableEntry* found = nullptr;
	if (a_this->pTable != nullptr)
	{
		BSTScatterTableEntry* entry = &a_this->pTable[hash & (a_this->uiSize - 1)];
		if (entry != nullptr && entry->pNext != nullptr)
		{
		scan:
			if (entry->Key == a_key)
			{
				found = entry;
			}
			else
			{
				entry = entry->pNext;
				if (entry != nullptr && entry != a_this->pTerminator)
				{
					goto scan;
				}
			}
		}
	}

	const bool result = found != nullptr;
	if (result)
	{
		a_value = found->Value;
	}
	return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSSaveLoadStructs

// @f4 0x140d04f70
namespace ns_BSTScatterTableBase_GetAtImpl_TESForm_BGSSaveLoadBaseObjectStats {
// BSTScatterTableBase_GetAtImpl_TESForm_BGSSaveLoadBaseObjectStats: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_BGSSaveLoadStructs(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_TESForm_BGSSaveLoadBaseObjectStats(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_GetAtImpl_TESForm_BGSSaveLoadBaseObjectStats(void* const& a_key, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt_BGSSaveLoadStructs(t->entries, hash, a_key, a_value);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_TESForm_BGSSaveLoadBaseObjectStats

// @f4 0x140d050b0
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSSaveLoadStructs {
struct Entry {
    uint64_t u0, u8, u10;
    Entry* next;
};
struct Table {
    uint32_t u0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t cursor;
};
Entry* BSTScatterTableKernel_GetNewEntry_BGSSaveLoadStructs(Table* t, Entry* entries) {
    Entry* found = 0;
    if (t->freeCount) {
        uint32_t mask = t->cap - 1;
        do {
            t->cursor = (t->cursor - 1) & mask;
            Entry* e = &entries[t->cursor];
            if (!e->next) {
                found = e;
            }
        } while (!found);
        t->freeCount--;
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSSaveLoadStructs

// @f4 0x140d05100
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSSaveLoadStructs_2 {
class ScatterTable
{
public:
    struct Entry
    {
        unsigned char unknown000[0x20];
        Entry* next;
    };

    Entry* BSTScatterTableKernel_GetNewEntry_BGSSaveLoadStructs_2(Entry* entries);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
};

ScatterTable::Entry* ScatterTable::BSTScatterTableKernel_GetNewEntry_BGSSaveLoadStructs_2(Entry* entries)
{
    Entry* entry = 0;
    if (freeCount != 0)
    {
        uint32_t mask = capacity - 1;
        do
        {
            freeIndex = (freeIndex - 1) & mask;
            Entry* candidate = &entries[freeIndex];
            if (candidate->next == 0)
                entry = candidate;
        } while (entry == 0);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSSaveLoadStructs_2

// @f4 0x140d05180
namespace ns_NiTMapBase_GetNext_void_ENUM_FORM_ID_BSSimpleList_SavedFormData {
// src: New Vegas Hash-map iterator advance and key/value output reference.
struct MapEntry
{
    MapEntry* next;
    unsigned int key;
    void* value;
};
struct PointerMap
{
    virtual void unknownVirtual();
    virtual unsigned int GetBucket(unsigned int key);
    unsigned int bucketCount;
    MapEntry** buckets;
    void __thiscall NiTMapBase_GetNext_void_ENUM_FORM_ID_BSSimpleList_SavedFormData(MapEntry** position, unsigned int* outKey, void** outValue);
};
void PointerMap::NiTMapBase_GetNext_void_ENUM_FORM_ID_BSSimpleList_SavedFormData(MapEntry** position, unsigned int* outKey, void** outValue)
{
    unsigned int bucket;
    {
        MapEntry* current = *position;
        *outKey = current->key;
        *outValue = current->value;
        if (current->next != 0)
        {
            *position = current->next;
        }
        else
        {
            bucket = GetBucket(current->key);
            ++bucket;
            for (; bucket < bucketCount; ++bucket)
            {
                current = buckets[bucket];
                if (current != 0)
                {
                    *position = current;
                    return;
                }
            }
            *position = 0;
        }
    }
}
}   // namespace ns_NiTMapBase_GetNext_void_ENUM_FORM_ID_BSSimpleList_SavedFormData

// @f4 0x140d053a0
namespace ns_BSTArray_BGSChangeFlagStats_BSTArrayHeapAllocator_InitialReserve {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_BGSChangeFlagStats_BSTArrayHeapAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_BGSChangeFlagStats_BSTArrayHeapAllocator_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 12);
}
}   // namespace ns_BSTArray_BGSChangeFlagStats_BSTArrayHeapAllocator_InitialReserve

// @f4 0x140d053e0
namespace ns_BSTArray_BGSSaveLoadBaseObjectStats_BSScrapArrayAllocator_InitialReserve {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_BGSSaveLoadBaseObjectStats_BSScrapArrayAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_BGSSaveLoadBaseObjectStats_BSScrapArrayAllocator_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 24);
}
}   // namespace ns_BSTArray_BGSSaveLoadBaseObjectStats_BSScrapArrayAllocator_InitialReserve

// @f4 0x140d05460
namespace ns_BSSimpleList_MiscSaveStat_Insert {
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* initState);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool alignAligned);

typedef int32_t (*CmpFn)(void* a, void* b);
typedef BSSimpleList<void*>* (*AllocFn)(void* item, void* userData);

extern "C" void BSSimpleList_MiscSaveStat_AddHead(BSSimpleList<void*>* self, void* const* item, AllocFn alloc, void* userData);

namespace sl_140d05460 {

struct ListNode : BSSimpleList<void*> {
    __forceinline ListNode(void* item) {
        m_item = item;
        m_pkNext = 0;
    }
    __forceinline static void* operator new(size_t sz) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sz, 0, false);
    }
};

} // namespace sl_140d05460

extern "C" void BSSimpleList_MiscSaveStat_Insert(BSSimpleList<void*>* self, void* const item, CmpFn cmp, AllocFn alloc, void* userData) {
    if (!item) {
        return;
    }
    void* val = item;
    bool inserted = false;
    BSSimpleList<void*>* prev = 0;
    BSSimpleList<void*>* cur = self;
    while (cur && !inserted) {
        if (!cur->m_item) {
            cur->m_item = val;
            inserted = true;
        } else if (cmp(val, cur->m_item) <= 0) {
            if (!prev) {
                BSSimpleList_MiscSaveStat_AddHead(self, &item, alloc, userData);
            } else {
                BSSimpleList<void*>* n = alloc ? alloc(val, userData) : static_cast<BSSimpleList<void*>*>(new sl_140d05460::ListNode(val));
                prev->m_pkNext = n;
                n->m_pkNext = cur;
            }
            inserted = true;
        } else if (!cur->m_pkNext) {
            BSSimpleList<void*>* n = alloc ? alloc(val, userData) : static_cast<BSSimpleList<void*>*>(new sl_140d05460::ListNode(val));
            cur->m_pkNext = n;
            inserted = true;
        }
        prev = cur;
        cur = cur->m_pkNext;
    }
}
}   // namespace ns_BSSimpleList_MiscSaveStat_Insert

// @f4 0x140d05600
namespace ns_BSSimpleList_SavedFormData_Insert {
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* initState);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool alignAligned);

typedef int32_t (*CmpFn)(void* a, void* b);
typedef BSSimpleList<void*>* (*AllocFn)(void* item, void* userData);

extern "C" void BSSimpleList_SavedFormData_AddHead(BSSimpleList<void*>* self, void* const* item, AllocFn alloc, void* userData);

namespace sl_140d05600 {

struct ListNode : BSSimpleList<void*> {
    __forceinline ListNode(void* item) {
        m_item = item;
        m_pkNext = 0;
    }
    __forceinline static void* operator new(size_t sz) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sz, 0, false);
    }
};

} // namespace sl_140d05600

extern "C" void BSSimpleList_SavedFormData_Insert(BSSimpleList<void*>* self, void* const item, CmpFn cmp, AllocFn alloc, void* userData) {
    if (!item) {
        return;
    }
    void* val = item;
    bool inserted = false;
    BSSimpleList<void*>* prev = 0;
    BSSimpleList<void*>* cur = self;
    while (cur && !inserted) {
        if (!cur->m_item) {
            cur->m_item = val;
            inserted = true;
        } else if (cmp(val, cur->m_item) <= 0) {
            if (!prev) {
                BSSimpleList_SavedFormData_AddHead(self, &item, alloc, userData);
            } else {
                BSSimpleList<void*>* n = alloc ? alloc(val, userData) : static_cast<BSSimpleList<void*>*>(new sl_140d05600::ListNode(val));
                prev->m_pkNext = n;
                n->m_pkNext = cur;
            }
            inserted = true;
        } else if (!cur->m_pkNext) {
            BSSimpleList<void*>* n = alloc ? alloc(val, userData) : static_cast<BSSimpleList<void*>*>(new sl_140d05600::ListNode(val));
            cur->m_pkNext = n;
            inserted = true;
        }
        prev = cur;
        cur = cur->m_pkNext;
    }
}
}   // namespace ns_BSSimpleList_SavedFormData_Insert

// @f4 0x140d057a0
namespace ns_NiTMapBase_IsKeysEqual_ENUM_FORM_ID_ENUM_FORM_ID {
// NiTMapBase_IsKeysEqual_ENUM_FORM_ID_ENUM_FORM_ID: whether the two 32-bit values passed in are equal (the object itself is not used).
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00

    bool NiTMapBase_IsKeysEqual_ENUM_FORM_ID_ENUM_FORM_ID(uint32_t a_lhs, uint32_t a_rhs);
};

bool Object::NiTMapBase_IsKeysEqual_ENUM_FORM_ID_ENUM_FORM_ID(uint32_t a_lhs, uint32_t a_rhs)
{
    return a_lhs == a_rhs;
}
}   // namespace ns_NiTMapBase_IsKeysEqual_ENUM_FORM_ID_ENUM_FORM_ID

// @f4 0x140d057b0
namespace ns_NiTMapBase_KeyToHashIndex_ENUM_FORM_ID {
// Reasoned: the bucket of a signed key (key modulo the bucket count at 0x08).
struct NiTMapBase_KeyToHashIndex_ENUM_FORM_ID_Table
{
    uint32_t NiTMapBase_KeyToHashIndex_ENUM_FORM_ID(int32_t key) const;

    uint64_t unk00;
    uint32_t bucketCount; // 0x08
};

uint32_t NiTMapBase_KeyToHashIndex_ENUM_FORM_ID_Table::NiTMapBase_KeyToHashIndex_ENUM_FORM_ID(int32_t key) const
{
    return (uint32_t)((uint64_t)(int64_t)key % (uint64_t)bucketCount);
}
}   // namespace ns_NiTMapBase_KeyToHashIndex_ENUM_FORM_ID

// @f4 0x140d057c0
namespace ns_NiTMap_ENUM_FORM_ID_BSSimpleList_SavedFormData_NewItem {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* NiTMap_ENUM_FORM_ID_BSSimpleList_SavedFormData_NewItem()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 24, 0, false);
}
}   // namespace ns_NiTMap_ENUM_FORM_ID_BSSimpleList_SavedFormData_NewItem

// @f4 0x140d05800
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSSaveLoadStructs {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSSaveLoadStructs()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSSaveLoadStructs

// @f4 0x140d05810
namespace ns_BSTScatterTableKernel_NoOpFunctor_TESForm_BGSSaveLoadBaseObjectStats {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_TESForm_BGSSaveLoadBaseObjectStats()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_TESForm_BGSSaveLoadBaseObjectStats

// @f4 0x140d05820
namespace ns_BSTScatterTableDefaultKVStorage_TESForm_BGSSaveLoadBaseObjectStats_QKey {
void* BSTScatterTableDefaultKVStorage_TESForm_BGSSaveLoadBaseObjectStats_QKey(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_TESForm_BGSSaveLoadBaseObjectStats_QKey

// @f4 0x140d05830
namespace ns_BSTScatterTableEntry_QKey_BGSSaveLoadStructs {
void* BSTScatterTableEntry_QKey_BGSSaveLoadStructs(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableEntry_QKey_BGSSaveLoadStructs

// @f4 0x140d05840
namespace ns_BSTHashMapBase_QSize_BGSSaveLoadStructs {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTHashMapBase_QSize_BGSSaveLoadStructs(Obj* self) { return self->m_a - self->m_b; }
}   // namespace ns_BSTHashMapBase_QSize_BGSSaveLoadStructs

// @f4 0x140d05850
namespace ns_BSTScatterTableBase_QSizeImpl_BGSSaveLoadStructs {
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_BGSSaveLoadStructs(const Record* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_BGSSaveLoadStructs

// @f4 0x140d05860
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSSaveLoadStructs {
extern char BSTScatterTableKernel_deadbeef_227;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BGSSaveLoadStructs() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BGSSaveLoadStructs() const
{
    return &BSTScatterTableKernel_deadbeef_227;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSSaveLoadStructs

// @f4 0x140d05870
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSSaveLoadStructs_2 {
extern char BSTScatterTableKernel_deadbeef_228;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BGSSaveLoadStructs_2() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BGSSaveLoadStructs_2() const
{
    return &BSTScatterTableKernel_deadbeef_228;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSSaveLoadStructs_2

// @f4 0x140d05880
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSSaveLoadStructs {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_BGSSaveLoadStructs(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSSaveLoadStructs

// @f4 0x140d05890
namespace ns_BSTScatterTableEntry_QValue_BGSSaveLoadStructs {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BGSSaveLoadStructs(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSSaveLoadStructs

// @f4 0x140d058a0
namespace ns_BSTScatterTableBase_Rehash_BGSSaveLoadStructs {
// Table implementation of the form-change map held while a save is loaded.
// Real name: BSTScatterTableBase<...unsigned int,BGSFormChanges...>::Rehash  // src: PDB 1.10.155

struct ScrapHeap;  // src: PDB 1.10.155

struct BGSFormChanges
{
    int iChangeFlags;         // BGSChangeFlags
    char* pUnloadedFormBuffer;  // BGSSaveLoadBuffer holds only this pointer
};

struct BSTScatterTableEntry
{
    unsigned int uiKey;
    BGSFormChanges Value;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableBase
{
    unsigned char gap0;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    BSTScatterTableEntry* pTerminator;
    ScrapHeap* pThreadScrapHeap;
    BSTScatterTableEntry* pTable;

    void Rehash();
};

void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* pThreadScrapHeap, uint64_t uiSize, unsigned int uiAlignment);
void ScrapHeap_Deallocate(ScrapHeap* pThreadScrapHeap, void* pMemory);
void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int* pOut, unsigned int uiKey, unsigned int uiInitial);
void BSTScatterTableKernel_SetAt_BGSSaveLoadStructs_3(BSTScatterTableBase* pOwner, BSTScatterTableEntry* pEntries, unsigned int uiHash,
                   BSTScatterTableEntry* pEntry);

void BSTScatterTableBase::Rehash()
{
    unsigned int uiSize = this->uiSize;
    BSTScatterTableEntry* pOldTable = this->pTable;
    unsigned int uiNewSize = uiSize ? 2 * uiSize : 8;
    BSTScatterTableEntry* pNewTable =
        (BSTScatterTableEntry*)ScrapHeap_Allocate_u_int64_u_int64(this->pThreadScrapHeap, 32LL * uiNewSize, 0x10u);
    this->uiSize = uiNewSize;
    this->uiFree = uiNewSize;
    this->pTable = pNewTable;
    this->uiLastFree = uiNewSize;
    if (pNewTable != nullptr && uiNewSize != 0)
    {
        BSTScatterTableEntry** ppNext = &pNewTable->pNext;
        do
        {
            *ppNext = nullptr;
            ppNext += 4;
            --uiNewSize;
        } while (uiNewSize != 0);
    }
    if (pOldTable != nullptr)
    {
        unsigned int uiHash;
        BSTScatterTableEntry* pEntry = pOldTable;
        for (; uiSize != 0; ++pEntry)
        {
            --uiSize;
            if (pEntry->pNext != nullptr)
            {
                BSCRC32_GenerateCRC_u_int_u_int_u_int(&uiHash, pEntry->uiKey, 0);
                BSTScatterTableKernel_SetAt_BGSSaveLoadStructs_3(this, this->pTable, uiHash, pEntry);
            }
        }
        ScrapHeap_Deallocate(this->pThreadScrapHeap, pOldTable);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSSaveLoadStructs

// @f4 0x140d05970
namespace ns_BSTScatterTableBase_Rehash_BGSSaveLoadStructs_2 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_BGSSaveLoadStructs_2
{
    unsigned __int64 key;
    void* value[3];
    Entry_BSTScatterTableBase_Rehash_BGSSaveLoadStructs_2* next;
};

struct Table_BSTScatterTableBase_Rehash_BGSSaveLoadStructs_2
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_BGSSaveLoadStructs_2* entries;
};

void BSTScatterTableKernel_SetAt_BGSSaveLoadStructs_4(Table_BSTScatterTableBase_Rehash_BGSSaveLoadStructs_2* table, Entry_BSTScatterTableBase_Rehash_BGSSaveLoadStructs_2* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_BGSSaveLoadStructs_2* source);

void BSTScatterTableBase_Rehash_BGSSaveLoadStructs_2(Table_BSTScatterTableBase_Rehash_BGSSaveLoadStructs_2* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_BGSSaveLoadStructs_2* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_BGSSaveLoadStructs_2* entries = (Entry_BSTScatterTableBase_Rehash_BGSSaveLoadStructs_2*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_BGSSaveLoadStructs_2), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_BGSSaveLoadStructs_2* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_BGSSaveLoadStructs_4(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSSaveLoadStructs_2

// @f4 0x140d05a80
namespace ns_BSTHashMapBase_Remove_BGSSaveLoadStructs {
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

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSSaveLoadStructs(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_BGSSaveLoadStructs(UnkOwner* a_this, const uint32_t* a_key)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSSaveLoadStructs(map, map->entries, hash, a_key, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BGSSaveLoadStructs

// @f4 0x140d05ad0
namespace ns_BSTScatterTableKernel_Remove_BGSSaveLoadStructs {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool BSTScatterTableKernel_ConditionalRemoveAt_BGSSaveLoadStructs(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_BGSSaveLoadStructs(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSSaveLoadStructs(table, entries, count, key, &removed);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSSaveLoadStructs

// @f4 0x140d05af0
namespace ns_BSSimpleList_MiscSaveStat_RemoveAll {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void BSSimpleList_MiscSaveStat_RemoveAll(void** self, void (*fn)(void*, void*), void* ctx) {
    if (self[1] != nullptr) {
        void* next;
        do {
            void** node = static_cast<void**>(self[1]);
            next = node[1];
            node[1] = nullptr;
            if (fn != nullptr) {
                fn(self[1], ctx);
            } else {
                void* p = self[1];
                if (p != nullptr) {
                    BSSimpleList_MiscSaveStat_RemoveAll(static_cast<void**>(p), nullptr, nullptr);
                    HeapFree(p);
                }
            }
            self[1] = next;
        } while (next != nullptr);
    }
    self[0] = nullptr;
}
}   // namespace ns_BSSimpleList_MiscSaveStat_RemoveAll

// @f4 0x140d05bc0
namespace ns_NiTMapBase_RemoveAll_BGSSaveLoadStructs {
// src: New Vegas Hash-map clear / remove all entries reference.
struct MapEntry
{
    MapEntry* next;
};
struct PointerMap
{
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10(MapEntry*);
    virtual void vf14();
    virtual void vf18(MapEntry*);

    unsigned int unk04;
    MapEntry** unk08;
    int unk0C;

    void __thiscall NiTMapBase_RemoveAll_BGSSaveLoadStructs();
};
void __thiscall PointerMap::NiTMapBase_RemoveAll_BGSSaveLoadStructs()
{
    unsigned int index;

    for (index = 0; index < this->unk04; ++index)
    {
        while (this->unk08[index] != 0)
        {
            MapEntry* item = this->unk08[index];
            this->unk08[index] = this->unk08[index]->next;
            this->vf10(item);
            this->vf18(item);
        }
    }

    this->unk0C = 0;
}
}   // namespace ns_NiTMapBase_RemoveAll_BGSSaveLoadStructs

// @f4 0x140d05c70
namespace ns_BSTScatterTableBase_RemoveImpl_BGSSaveLoadStructs {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_BGSSaveLoadStructs(UnkMap* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_BGSSaveLoadStructs(UnkMap* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSSaveLoadStructs(map, map->entries, hash, key, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BGSSaveLoadStructs

// @f4 0x140d05ce0
namespace ns_BSTScatterTableKernel_SetAt_BGSSaveLoadStructs_3 {
struct SetEntry
{
    uint32_t key;
    uint64_t data[2];
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_BGSSaveLoadStructs_3(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSSaveLoadStructs_3

// @f4 0x140d05e70
namespace ns_BSTScatterTableKernel_SetAt_BGSSaveLoadStructs_4 {
struct HashEntry
{
    uint64_t key;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSSaveLoadStructs_2(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts an entry into a chained scatter table, moving the resident entry when it is not in its home bucket.
bool BSTScatterTableKernel_SetAt_BGSSaveLoadStructs_4(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSSaveLoadStructs_2(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSSaveLoadStructs_4

// @f4 0x140d05fc0
namespace ns_NiTMapBase_SetAt_ENUM_FORM_ID_BSSimpleList_SavedFormData {
// src: New Vegas Hash-map insert or update; second address reference.
struct AnimSequenceBase;
struct MapEntry
{
    MapEntry* m_pkNext;
    unsigned int m_uiKey;
    AnimSequenceBase* m_pkValue;
};

struct PointerMap
{
    virtual void Slot0();
    virtual unsigned int Hash(unsigned int key);
    virtual bool Equal(unsigned int key, unsigned int usKey);
    virtual void Slot3(MapEntry* node, unsigned int key, AnimSequenceBase* value);
    virtual void Slot4();
    virtual MapEntry* Slot5();
    unsigned int m_uiHashSize;
    MapEntry** m_ppkHashTable;
    unsigned int m_uiCount;
    void NiTMapBase_SetAt_ENUM_FORM_ID_BSSimpleList_SavedFormData(unsigned int key, AnimSequenceBase* value);
};


void PointerMap::NiTMapBase_SetAt_ENUM_FORM_ID_BSSimpleList_SavedFormData(unsigned int key, AnimSequenceBase* value)
{
    unsigned int index = Hash(key);
    MapEntry* item = m_ppkHashTable[index];
    unsigned int n = 0;
    while (item != 0)
    {
        n++;
        if (Equal(key, item->m_uiKey))
        {
            item->m_pkValue = value;
            return;
        }
        item = item->m_pkNext;
    }
    item = Slot5();
    Slot3(item, key, value);
    item->m_pkNext = m_ppkHashTable[index];
    m_ppkHashTable[index] = item;
    m_uiCount++;
}
}   // namespace ns_NiTMapBase_SetAt_ENUM_FORM_ID_BSSimpleList_SavedFormData

// @f4 0x140d06080
namespace ns_BSTScatterTableBase_SetAtImpl_u_int_BGSFormChanges_BGSSaveLoadStructs {
// A hash map whose entry table sits at +0x20.
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSSaveLoadStructs(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_BGSSaveLoadStructs(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_u_int_BGSFormChanges_BGSSaveLoadStructs(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BGSSaveLoadStructs(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_BGSSaveLoadStructs(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_u_int_BGSFormChanges_BGSSaveLoadStructs

// @f4 0x140d06110
namespace ns_BSTScatterTableBase_SetAtImpl_TESForm_BGSSaveLoadBaseObjectStats {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSSaveLoadStructs_2(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSSaveLoadStructs_2(HashMap* map);

void BSTScatterTableBase_SetAtImpl_TESForm_BGSSaveLoadBaseObjectStats(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSSaveLoadStructs_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BGSSaveLoadStructs_2(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESForm_BGSSaveLoadBaseObjectStats

// @f4 0x140d06210
namespace ns_NiTMapBase_SetValue_BGSSaveLoadStructs {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void NiTMapBase_SetValue_BGSSaveLoadStructs(void* arg0, char* arg1, uint32_t arg2, char* arg3)
{
    *reinterpret_cast<uint32_t*>((arg1 + 0x8)) = arg2;
    *reinterpret_cast<char**>((arg1 + 0x10)) = arg3;
}
}   // namespace ns_NiTMapBase_SetValue_BGSSaveLoadStructs

// @f4 0x140d06220
namespace ns_BSTArray_BGSChangeFlagStats_BSTArrayHeapAllocator_Swap {
// src: reasoned name. One 0xc-byte item of the array.
struct SwappedItemC {
    char unk[0xc];
};

// src: reasoned name. The array's block of 0xc-byte items.
struct SwappedItemArrayC {
    SwappedItemC* items;  // 00
};

void BSTArrayInternal_SwapElements(void* first, void* second, void* scratch, uint32_t size);  // swaps two blocks of the size

// src: reasoned name (one instance of a swap template). Swaps the items at the two indices through a scratch item.
void BSTArray_BGSChangeFlagStats_BSTArrayHeapAllocator_Swap(SwappedItemArrayC* array, uint32_t first, uint32_t second)
{
    SwappedItemC scratch;
    BSTArrayInternal_SwapElements(&array->items[first], &array->items[second], &scratch, sizeof(SwappedItemC));
}
}   // namespace ns_BSTArray_BGSChangeFlagStats_BSTArrayHeapAllocator_Swap

// @f4 0x140d06260
namespace ns_BSTArray_BGSSaveLoadBaseObjectStats_BSScrapArrayAllocator_Swap {
struct Entry
{
    uint8_t unknown000[0x18];
};

struct Container
{
    uint8_t unknown000[8];
    Entry* entries;
};

void BSTArrayInternal_SwapElements(const Entry* first, const Entry* second, uint8_t* result, uint32_t size);

void BSTArray_BGSSaveLoadBaseObjectStats_BSScrapArrayAllocator_Swap(Container* object, uint32_t firstIndex, uint32_t secondIndex)
{
    uint8_t result[0x18];
    BSTArrayInternal_SwapElements(&object->entries[firstIndex], &object->entries[secondIndex], result, 0x18);
}
}   // namespace ns_BSTArray_BGSSaveLoadBaseObjectStats_BSScrapArrayAllocator_Swap

// @f4 0x140d062a0
namespace ns_BSTArrayInternal_SwapItems_BGSChangeFlagStats_12_Swap {
struct Arg;

// The helper's scratch space.  src: reasoned name
struct Scratch {
    void* value;
    void* extra;
};

void BSTArrayInternal_SwapElements(Arg* a, Arg* b, Scratch* scratch, uint32_t count);

// Forwards both arguments with scratch space and a fixed count.
void BSTArrayInternal_SwapItems_BGSChangeFlagStats_12_Swap(Arg* a, Arg* b)
{
    Scratch scratch;
    BSTArrayInternal_SwapElements(a, b, &scratch, 12);
}
}   // namespace ns_BSTArrayInternal_SwapItems_BGSChangeFlagStats_12_Swap

// @f4 0x140d062c0
namespace ns_BSTArrayInternal_SwapItems_BGSSaveLoadBaseObjectStats_24_Swap {
void BSTArrayInternal_SwapElements(void* apA, void* apB, void* apBuffer, unsigned int auiSize);

void BSTArrayInternal_SwapItems_BGSSaveLoadBaseObjectStats_24_Swap(void* apA, void* apB)
{
	char acBuffer[24];
	BSTArrayInternal_SwapElements(apA, apB, acBuffer, 24);
}
}   // namespace ns_BSTArrayInternal_SwapItems_BGSSaveLoadBaseObjectStats_24_Swap

// @f4 0x142a9d8c0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSaveLoadStructs {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSaveLoadStructs();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSaveLoadStructs() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSaveLoadStructs);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSaveLoadStructs

// @f4 0x142a9d8f0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSSaveLoadStructs {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSSaveLoadStructs()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSSaveLoadStructs

// @f4 0x142a9d900
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadStructs {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadStructs();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadStructs()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadStructs);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadStructs

// @f4 0x142a9d910
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadStructs_2 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadStructs_2();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadStructs_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadStructs_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadStructs_2

// @f4 0x142a9d920
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadStructs_3 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadStructs_3();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadStructs_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadStructs_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadStructs_3

// @f4 0x142a9d930
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadStructs_4 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadStructs_4();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadStructs_4()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadStructs_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadStructs_4

// @f4 0x142a9d940
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadStructs_5 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadStructs_5();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadStructs_5()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadStructs_5);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadStructs_5

// @f4 0x142a9d950
namespace ns_init_DEG_15_BGSSaveLoadStructs {
extern float DEG_1_BGSSaveLoadStructs;
extern float real_41700000;
extern float DEG_15_BGSSaveLoadStructs;

void init_DEG_15_BGSSaveLoadStructs()
{
	DEG_15_BGSSaveLoadStructs = real_41700000 * DEG_1_BGSSaveLoadStructs;
}
}   // namespace ns_init_DEG_15_BGSSaveLoadStructs

// @f4 0x142a9d970
namespace ns_init_DEG_1_BGSSaveLoadStructs {
extern float DEG_TO_RAD_BGSSaveLoadStructs;
extern float DEG_1_BGSSaveLoadStructs;

void init_DEG_1_BGSSaveLoadStructs()
{
    DEG_1_BGSSaveLoadStructs = DEG_TO_RAD_BGSSaveLoadStructs;
}
}   // namespace ns_init_DEG_1_BGSSaveLoadStructs

// @f4 0x142a9d990
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSSaveLoadStructs {
extern unsigned char EmptyIdentifierSC_BGSSaveLoadStructs[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSSaveLoadStructs()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BGSSaveLoadStructs, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSSaveLoadStructs

// @f4 0x142a9d9a0
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSSaveLoadStructs {
extern float fHk2BSScaleSC_BGSSaveLoadStructs;
extern float fBS2HkScaleSC_BGSSaveLoadStructs;

float init_bhkConvert_fBS2HkScaleSC_BGSSaveLoadStructs()
{
    fBS2HkScaleSC_BGSSaveLoadStructs = 1.0f / fHk2BSScaleSC_BGSSaveLoadStructs;
    return 1.0f / fHk2BSScaleSC_BGSSaveLoadStructs;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSSaveLoadStructs

// @f4 0x142a9d9c0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSaveLoadStructs {
extern float DEG_15_BGSSaveLoadStructs;
extern float fMaxAngleToConsiderForwardC_BGSSaveLoadStructs;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSaveLoadStructs()
{
    fMaxAngleToConsiderForwardC_BGSSaveLoadStructs = DEG_15_BGSSaveLoadStructs;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSaveLoadStructs

// @f4 0x142a9d9e0
namespace ns_init_Movement_Constants_fSmallAngleS_BGSSaveLoadStructs {
extern float DEG_1_BGSSaveLoadStructs;
extern float fSmallAngleS_BGSSaveLoadStructs;

void init_Movement_Constants_fSmallAngleS_BGSSaveLoadStructs()
{
    fSmallAngleS_BGSSaveLoadStructs = DEG_1_BGSSaveLoadStructs;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSSaveLoadStructs

// @f4 0x142a9da00
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSSaveLoadStructs {
extern float DEG_1_BGSSaveLoadStructs;
extern float fSmallAngleSpeedS_BGSSaveLoadStructs;

void init_Movement_Constants_fSmallAngleSpeedS_BGSSaveLoadStructs()
{
    fSmallAngleSpeedS_BGSSaveLoadStructs = DEG_1_BGSSaveLoadStructs;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSSaveLoadStructs

// @f4 0x142a9da20
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSSaveLoadStructs {
extern float fBS2HkScaleSC_BGSSaveLoadStructs;
extern float vBS2HkScaleSC_BGSSaveLoadStructs;
extern float vBS2HkScaleSC_m128_f32_1_BGSSaveLoadStructs;
extern float vBS2HkScaleSC_m128_f32_2_BGSSaveLoadStructs;

void init_bhkConvert_vBS2HkScaleSC_BGSSaveLoadStructs()
{
	vBS2HkScaleSC_BGSSaveLoadStructs = fBS2HkScaleSC_BGSSaveLoadStructs;
	vBS2HkScaleSC_m128_f32_1_BGSSaveLoadStructs = fBS2HkScaleSC_BGSSaveLoadStructs;
	vBS2HkScaleSC_m128_f32_2_BGSSaveLoadStructs = fBS2HkScaleSC_BGSSaveLoadStructs;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSSaveLoadStructs

// @f4 0x142a9da50
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSSaveLoadStructs {
extern float fHk2BSScaleSC_BGSSaveLoadStructs;
extern float vHk2BSScaleSC_BGSSaveLoadStructs;
extern float vHk2BSScaleSC_m128_f32_1_BGSSaveLoadStructs;
extern float vHk2BSScaleSC_m128_f32_2_BGSSaveLoadStructs;

void init_bhkConvert_vHk2BSScaleSC_BGSSaveLoadStructs()
{
	vHk2BSScaleSC_BGSSaveLoadStructs = fHk2BSScaleSC_BGSSaveLoadStructs;
	vHk2BSScaleSC_m128_f32_1_BGSSaveLoadStructs = fHk2BSScaleSC_BGSSaveLoadStructs;
	vHk2BSScaleSC_m128_f32_2_BGSSaveLoadStructs = fHk2BSScaleSC_BGSSaveLoadStructs;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSSaveLoadStructs

// @f4 0x142bd8990
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSaveLoadStructs {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSaveLoadStructs()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSaveLoadStructs

// @f4 0x142bd89f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadStructs {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadStructs()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadStructs

// @f4 0x142bd8a00
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadStructs_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadStructs_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadStructs_2

// @f4 0x142bd8a10
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadStructs_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadStructs_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadStructs_3

// @f4 0x142bd8a20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadStructs_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadStructs_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadStructs_4

// @f4 0x142bd8a30
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadStructs_5 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadStructs_5()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadStructs_5
