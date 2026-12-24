// Functions of shared/animation/AnimationSystemFileLoadUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <type_traits>
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <atomic>
#include <stdint.h>

// @f4 0x1407fe8c0
namespace ns_lambda_3917b636_operator_call_AnimationSystemFileLoadUtils {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_operator_call_AnimationSystemFileLoadUtils(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(&BSTSingletonSDMBase_pinstanceS_4->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_AnimationSystemFileLoadUtils

// @f4 0x1407fe910
namespace ns_lambda_4b841932_operator_call_AnimationSystemFileLoadUtils {
struct Asset
{
    void* vtable;
    uint32_t resourceMetadata;
    volatile uint32_t referenceState;
};

struct AssetRegistry
{
    void* registryState;
};

struct AssetManager
{
    std::aligned_storage<0x100, 8>::type managerState;
    AssetRegistry registry;
};

extern AssetManager* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(AssetRegistry* registry, Asset* asset);

bool lambda_4b841932_operator_call_AnimationSystemFileLoadUtils(const void*, Asset* const& entry)
{
    Asset* asset = entry;
    AssetManager* manager = BSTSingletonSDMBase_pinstanceS_4;
    const uint32_t kind = asset->referenceState & 0x70000000u;
    if (kind == 0x10000000u || kind == 0x20000000u)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(&manager->registry, asset);
        (void)asset->referenceState;
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_AnimationSystemFileLoadUtils

// @f4 0x1407fe960
namespace ns_AnimationSystemUtils_QueuedReferenceAnimationTask_ctor_AnimationSystemFileLoadUtils {
struct AnimationGraphHolder;
struct AnimationTaskData;

struct AnimatedReference
{
    unsigned char formState[0x28];
    volatile long references;
    unsigned char referenceState[0x1c];
    const void* animationDispatch;

    AnimationGraphHolder* AnimationGraph()
    {
        return reinterpret_cast<AnimationGraphHolder*>(&animationDispatch);
    }
};

struct ReferencePointer
{
    AnimatedReference* reference;

    ReferencePointer(const ReferencePointer& source) : reference(source.reference)
    {
        Attach(source.reference);
    }

    void Attach(AnimatedReference* object)
    {
        if (object)
            _InterlockedIncrement(&object->references);
        reference = object;
    }
};

struct QueuedReferenceAnimationTask;
void IAnimationGraphManagerLoadingTask_ctor_BSScrapArray_BSStaticStringT_260_IO_TASK_PRIORITY(QueuedReferenceAnimationTask* task, const AnimationTaskData* data, uint32_t flags);
void IAnimationGraphManagerHolder_ClearAnimationGraphManager(AnimationGraphHolder* holder);
extern const void* AnimationSystemUtils_QueuedReferenceAnimationTask_vftable[];
extern const void* AnimationSystemUtils_QueuedReferenceAnimationTask_vftable_2[];

struct QueuedReferenceAnimationTask
{
    const void* dispatch;
    unsigned char baseTaskState[0x58];
    const void* secondaryDispatch;
    unsigned char animationState[0x2b0];
    ReferencePointer target;

    QueuedReferenceAnimationTask* AnimationSystemUtils_QueuedReferenceAnimationTask_ctor_AnimationSystemFileLoadUtils(const ReferencePointer& reference,
                                               const AnimationTaskData* data, uint32_t flags);
};

QueuedReferenceAnimationTask* QueuedReferenceAnimationTask::AnimationSystemUtils_QueuedReferenceAnimationTask_ctor_AnimationSystemFileLoadUtils(
    const ReferencePointer& reference, const AnimationTaskData* data, uint32_t flags)
{
    IAnimationGraphManagerLoadingTask_ctor_BSScrapArray_BSStaticStringT_260_IO_TASK_PRIORITY(this, data, flags);
    dispatch = AnimationSystemUtils_QueuedReferenceAnimationTask_vftable;
    secondaryDispatch = AnimationSystemUtils_QueuedReferenceAnimationTask_vftable_2;
    target.ReferencePointer::ReferencePointer(reference);

    AnimatedReference* object = reference.reference;
    if (object)
    {
        IAnimationGraphManagerHolder_ClearAnimationGraphManager(object->AnimationGraph());
        return this;
    }
    IAnimationGraphManagerHolder_ClearAnimationGraphManager(0);
    return this;
}
}   // namespace ns_AnimationSystemUtils_QueuedReferenceAnimationTask_ctor_AnimationSystemFileLoadUtils

// @f4 0x1407fe9f0
namespace ns_AnimationSystemUtils_QueuedReferenceAnimationTask_ctor_AnimationSystemFileLoadUtils_2 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x58];
    void* m60; // +0x60
    uint8_t pad68[0x2b0];
    void* m318; // +0x318
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x28];
    int m28; // +0x28
    uint8_t pad2c[0x1c];
    unsigned char m48; // +0x48
};


extern unsigned char AnimationSystemUtils_QueuedReferenceAnimationTask_vftable[];
extern unsigned char AnimationSystemUtils_QueuedReferenceAnimationTask_vftable_2[];
void IAnimationGraphManagerHolder_ClearAnimationGraphManager(void*);
void IAnimationGraphManagerLoadingTask_ctor_BSStaticStringT_260_u_int_IO_TASK_PRIORITY(void*, void*, int, int);

void* AnimationSystemUtils_QueuedReferenceAnimationTask_ctor_AnimationSystemFileLoadUtils_2(Object* apArg1, Object2* apArg2, void* apArg3, int apArg4, int apArg5)
{
    IAnimationGraphManagerLoadingTask_ctor_BSStaticStringT_260_u_int_IO_TASK_PRIORITY(apArg1, apArg3, apArg4, apArg5);
    apArg1->m0 = AnimationSystemUtils_QueuedReferenceAnimationTask_vftable;
    apArg1->m60 = AnimationSystemUtils_QueuedReferenceAnimationTask_vftable_2;
    apArg1->m318 = apArg2->m0;
    void* value2 = apArg2->m0;
    if (apArg2->m0 != 0)
    {
        void* value = apArg2->m0;
        _InterlockedIncrement((long*)&apArg2->m0->m28);
        value2 = value;
    }
    apArg1->m318 = value2;
    if (apArg2->m0 != 0)
    {
        IAnimationGraphManagerHolder_ClearAnimationGraphManager(&apArg2->m0->m48);
        return apArg1;
    }
    IAnimationGraphManagerHolder_ClearAnimationGraphManager(apArg2->m0);
    return apArg1;
}
}   // namespace ns_AnimationSystemUtils_QueuedReferenceAnimationTask_ctor_AnimationSystemFileLoadUtils_2

// @f4 0x1407fea80
namespace ns_AnimationSystemUtils_QueuedReferenceAnimationTask_GetGraphManagerToLoad {
struct TargetObject
{
    uint8_t unk00[0x318];
    void* unk318;
};

extern "C" void* AnimationSystemUtils_QueuedReferenceAnimationTask_GetGraphManagerToLoad(TargetObject* self)
{
    void* ptr = self->unk318;

    if (ptr != nullptr)
    {
        void* adjusted_ptr = (uint8_t*)ptr + 0x48;
        return adjusted_ptr;
    }

    return nullptr;
}
}   // namespace ns_AnimationSystemUtils_QueuedReferenceAnimationTask_GetGraphManagerToLoad

// @f4 0x1407feaa0
namespace ns_AnimationSystemUtils_QueueAnimationsForProject_AnimationSystemFileLoadUtils {
extern __declspec(thread) unsigned etMemContextS_2;
class MemoryContext {
public:
  explicit MemoryContext(unsigned context) : saved(etMemContextS_2) {
    etMemContextS_2 = context;
  }
  ~MemoryContext() { etMemContextS_2 = saved; }
  unsigned saved;
};
class FixedLengthMemoryManagementPol;
template <class T, unsigned N, class Policy> class BSStringT {
public:
  T buffer[N];
  T *data;
  unsigned short length, capacity;
  BSStringT() : data(0), length(0), capacity(0) {}
  const T *c_str() const { return data ? data : ""; }
  bool Set(const T *string, size_t maxLength) throw();
};
template <unsigned N>
class BSStaticStringT
    : public BSStringT<char, N, FixedLengthMemoryManagementPol> {};
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};
namespace FilePathUtilities {
bool SplitPath(const char *, BSStaticStringT<260> &,
               BSStaticStringT<260> &) throw();
bool SplitExt(const char *, BSStaticStringT<260> &,
              BSStaticStringT<260> &) throw();
bool Join(const char *, const char *, BSStaticStringT<260> &) throw();
bool NormPath(const char *, BSStaticStringT<260> &, bool) throw();
} // namespace FilePathUtilities
extern BSFixedString *BSFixedString_ctor_char(BSFixedString *, const char *) throw();
extern BSFixedString &BSFixedString_operator_assign_BSFixedString_2(BSFixedString *, BSFixedString &) throw();
extern void BSFixedString_dtor(BSFixedString *) throw();
extern const char *BSFixedString_QString(const BSFixedString *) throw();
extern const BSTArray<BSFixedString> &
AnimationFileLookupSingleton_GetBehaviorProjectFilenames(const BSFixedString &) throw();
extern const BSFixedString &BShkbHkxDBUtils_QProjecthkxDBDataName() throw();
namespace BShkbHkxDBUtils {
const BSFixedString &QhkxDBDataName() throw();
}
namespace BShkbHkxDB {
class QueuedHandles {
public:
  bool AddRequest(const char *, bool, const BSFixedString &) throw();
};
} // namespace BShkbHkxDB
struct BSTSmartPointerGamebryoRefCount;
template <class T, class Policy> class BSTSmartPointer {
public:
  T *pObject;
  T *operator->() const { return pObject; }
};
template <class T> class BSAutoQueuedResourceCollection {
public:
  const BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> &
  operator->() throw();
};
namespace AnimationSystemUtils {

// src: PC_PDB_2019 0x1407feaa0
bool QueueAnimationsForProject(
    const char *pBehaviorProjectPath,
    BSAutoQueuedResourceCollection<BShkbHkxDB::QueuedHandles> &arHandleQueue,
    BSFixedString &arProjectName) {
  MemoryContext context(0x73);
  arHandleQueue->AddRequest(pBehaviorProjectPath, false, BShkbHkxDBUtils_QProjecthkxDBDataName());
  BSStaticStringT<260> projectName, projectPath, fileInProjectToLoad,
      normFileInProjectToLoad;
  bool success = false;
  if (FilePathUtilities::SplitPath(pBehaviorProjectPath, projectPath,
                                   projectName) &&
      FilePathUtilities::SplitExt(projectName.c_str(), projectName,
                                  fileInProjectToLoad)) {

    BSFixedString name;
    BSFixedString_operator_assign_BSFixedString_2(&arProjectName, *BSFixedString_ctor_char(&name, projectName.c_str()));
    BSFixedString_dtor(&name);
    const BSTArray<BSFixedString> &files = AnimationFileLookupSingleton_GetBehaviorProjectFilenames(arProjectName);
    for (unsigned i = 0; i < files.size; ++i) {
      const BSFixedString *filenames =
          static_cast<const BSFixedString *>(files.data);
      const char *filename = BSFixedString_QString(filenames + i);
      if (FilePathUtilities::Join(projectPath.c_str(), filename,
                                  fileInProjectToLoad)) {
        if (!FilePathUtilities::NormPath(fileInProjectToLoad.c_str(),
                                         normFileInProjectToLoad, true))
          normFileInProjectToLoad.Set(fileInProjectToLoad.c_str(), 0);
        const char *normalized = normFileInProjectToLoad.c_str();
        arHandleQueue->AddRequest(normalized, false,
                                  BShkbHkxDBUtils::QhkxDBDataName());
      }
    }
    success = true;
  }
  return success;
}
} // namespace AnimationSystemUtils
}   // namespace ns_AnimationSystemUtils_QueueAnimationsForProject_AnimationSystemFileLoadUtils

// @f4 0x1407ff150
namespace ns_lambda_a08261ca_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_a08261ca_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(&BSTSingletonSDMBase_pinstanceS->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_a08261ca_operator_call

// @f4 0x1407ff1d0
namespace ns_lambda_227f9f1e_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_227f9f1e_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(&BSTSingletonSDMBase_pinstanceS_2->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_227f9f1e_operator_call

// @f4 0x1407ff260
namespace ns_lambda_c9ed5910_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c9ed5910_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_c9ed5910_operator_call

// @f4 0x1407ff2b0
namespace ns_lambda_c9ed5910_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c9ed5910_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_c9ed5910_helper_func_cdecl

// @f4 0x1407ff330
namespace ns_lambda_d8f0bb22_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool lambda_d8f0bb22_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_d8f0bb22_operator_call

// @f4 0x1407ff350
namespace ns_lambda_d8f0bb22_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_d8f0bb22_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, item);
    return true;
}
}   // namespace ns_lambda_d8f0bb22_helper_func_cdecl

// @f4 0x1407ff420
namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_a08261ca {
// addr: 0x141c9e280
// src: reasoned name

extern "C" {
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void*, void*, uint32_t);
}
extern void* BSTSingletonSDMBase_pinstanceS;

struct Element {
    void* item;
    uint64_t unk;
    uint32_t next;
};

struct Item {
    char pad[0xc];
    uint32_t state;
};

struct Group {
    char pad1[0x78];
    uint32_t count;
    char pad2[0xc];
    uint32_t flags;
    void* array;
    char pad3[0x30];
    uint32_t index;
};

uint32_t BSQueuedResourceCollection_ProcessBusyHandles_lambda_a08261ca(Group* self, uint32_t* value)
{
    uint32_t* link = &self->index;
    uint32_t idx = *link;
    while (idx != 0xffffffffu) {
        std::atomic_thread_fence(std::memory_order_acquire);
        Element* d1 = (self->flags & 0x80000000u) ? (Element*)&self->array : (Element*)self->array;
        void* item = d1[idx].item;
        bool keep = false;
        if (item) {
            uint32_t state = ((Item*)item)->state & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                std::atomic_thread_fence(std::memory_order_acquire);
                Element* d2 = (self->flags & 0x80000000u) ? (Element*)&self->array : (Element*)self->array;
                void* item2 = d2[idx].item;
                if (item2) {
                    BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2((char*)BSTSingletonSDMBase_pinstanceS + 0x200, item2, *value);
                }
                std::atomic_thread_fence(std::memory_order_acquire);
                Element* d3 = (self->flags & 0x80000000u) ? (Element*)&self->array : (Element*)self->array;
                link = &d3[idx].next;
                keep = true;
            }
        }
        if (!keep) {
            std::atomic_thread_fence(std::memory_order_acquire);
            Element* d4 = (self->flags & 0x80000000u) ? (Element*)&self->array : (Element*)self->array;
            *link = d4[idx].next;
            --self->count;
        }
        idx = *link;
    }
    return self->count;
}
}   // namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_a08261ca

// @f4 0x1407ff540
namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_c9ed5910 {
struct RefTarget {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile uint32_t flags;
};

struct Slot {
    RefTarget* target;
    uint32_t field_08;
    uint32_t field_0c;
    uint32_t next;
    uint32_t field_14;
};

struct SlotArray {
    uint32_t capacity;
    Slot* heapSlots;

    Slot* at(uint32_t index)
    {
        Slot* base = (capacity & 0x80000000) ? reinterpret_cast<Slot*>(&heapSlots) : heapSlots;
        return base + index;
    }
};

struct SlotTable {
    uint8_t field_00[0x78];
    int32_t count;
    uint8_t field_7c[0xc];
    SlotArray slots;
    uint8_t field_98[0x30];
    uint32_t firstUsed;
};

extern char* BSTSingletonSDMBase_pinstanceS;
void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* owner, RefTarget* target);

// Releases every used slot of the table in chain order and returns the remaining count.
int BSQueuedResourceCollection_ProcessBusyHandles_lambda_c9ed5910(SlotTable* table)
{
    uint32_t& head = table->firstUsed;
    uint32_t index = head;
    if (index != 0xffffffff) {
        do {
            RefTarget* first = table->slots.at(index)->target;
            if (first) {
                uint32_t firstKind = first->flags & 0x70000000;
                if (firstKind == 0x10000000 || firstKind == 0x20000000) {
                    RefTarget* target = table->slots.at(index)->target;
                    char* owner = BSTSingletonSDMBase_pinstanceS;
                    uint32_t kind = target->flags & 0x70000000;
                    if (kind == 0x10000000 || kind == 0x20000000) {
                        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(owner + 0x100, target);
                        target->flags;
                    }
                }
            }
            index = table->slots.at(index)->next;
            head = index;
            --table->count;
        } while (index != 0xffffffff);
    }
    return table->count;
}
}   // namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_c9ed5910

// @f4 0x1407ff650
namespace ns_AnimationSystemUtils_QueuedReferenceAnimationTask_scalar_deleting_dtor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

namespace AnimationSystemUtils {

struct AnimationTargetHandle {
    virtual void Slot0();
    virtual void DeleteThis() throw();

    volatile long refCount;
};

struct AnimationTarget {
    char unknown[0x20];
    AnimationTargetHandle handle;
};

struct AnimationTargetPtr {
    AnimationTarget* target;

    ~AnimationTargetPtr() throw()
    {
        if (target) {
            AnimationTargetHandle& handle = target->handle;
            if (((_InterlockedExchangeAdd(&handle.refCount, -1) - 1) & 0x3ff) == 0) {
                handle.DeleteThis();
            }
        }
    }
};

struct IAnimationGraphManagerLoadingTask_dtor_ {
    char unknown[0x318];
    ~IAnimationGraphManagerLoadingTask_dtor_() throw();
};

struct QueuedReferenceAnimationTask : IAnimationGraphManagerLoadingTask_dtor_ {
    AnimationTargetPtr target;

    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }

    void* AnimationSystemUtils_QueuedReferenceAnimationTask_scalar_deleting_dtor(uint32_t flags);
};

void* QueuedReferenceAnimationTask::AnimationSystemUtils_QueuedReferenceAnimationTask_scalar_deleting_dtor(uint32_t flags)
{
    this->QueuedReferenceAnimationTask::~QueuedReferenceAnimationTask();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

}
}   // namespace ns_AnimationSystemUtils_QueuedReferenceAnimationTask_scalar_deleting_dtor

// @f4 0x142a6ba50
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AnimationSystemFileLoadUtils {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationSystemFileLoadUtils;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_AnimationSystemFileLoadUtils(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationSystemFileLoadUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AnimationSystemFileLoadUtils

// @f4 0x142a6ba60
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AnimationSystemFileLoadUtils_2 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationSystemFileLoadUtils_2;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_AnimationSystemFileLoadUtils_2(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationSystemFileLoadUtils_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AnimationSystemFileLoadUtils_2

// @f4 0x142a6ba70
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AnimationSystemFileLoadUtils_3 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationSystemFileLoadUtils_3;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_AnimationSystemFileLoadUtils_3(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationSystemFileLoadUtils_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AnimationSystemFileLoadUtils_3

// @f4 0x142a6ba80
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_AnimationSystemFileLoadUtils {
extern unsigned char EmptyIdentifierSC_AnimationSystemFileLoadUtils[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_AnimationSystemFileLoadUtils()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_AnimationSystemFileLoadUtils, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_AnimationSystemFileLoadUtils

// @f4 0x142bc23e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationSystemFileLoadUtils {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationSystemFileLoadUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationSystemFileLoadUtils

// @f4 0x142bc23f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationSystemFileLoadUtils_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationSystemFileLoadUtils_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationSystemFileLoadUtils_2

// @f4 0x142bc2400
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationSystemFileLoadUtils_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationSystemFileLoadUtils_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationSystemFileLoadUtils_3
