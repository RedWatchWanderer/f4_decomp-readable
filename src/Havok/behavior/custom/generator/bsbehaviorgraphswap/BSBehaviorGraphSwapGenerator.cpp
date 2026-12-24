// Functions of Havok/behavior/custom/generator/bsbehaviorgraphswap/BSBehaviorGraphSwapGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418a4790
namespace ns_IBehaviorGraphSwapSingleton_dtor {
// The destructor of IBehaviorGraphSwapSingleton: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class IBehaviorGraphSwapSingleton {
public:
    virtual ~IBehaviorGraphSwapSingleton();
};

IBehaviorGraphSwapSingleton::~IBehaviorGraphSwapSingleton()
{
}
}   // namespace ns_IBehaviorGraphSwapSingleton_dtor

// @f4 0x1418a47b0
namespace ns_BSBehaviorGraphSwapGenerator_ctor_void {
// src: RTTI (BSBehaviorGraphSwapGenerator : hkbGenerator : hkbNode) and Havok's class shape. Constructor: the
// generator part for node type 0x16 (its vtable is stored before the member at +0x50 is built by hkbGeneratorPartitionInfo_ctor_void, so
// that member, the flag bit and +0x78 belong to the generator part), then no swapped generator at +0x90.

class hkbNode;
void hkbNode_ctor_hkbNodeType(hkbNode* node, int nodeType) throw();   // hkbNode(hkbNodeType)

// src: Havok (hkbNode)
class __declspec(novtable) hkbNode
{
public:
    hkbNode(int nodeType) { hkbNode_ctor_hkbNodeType(this, nodeType); }
    virtual ~hkbNode();

    char unk08[0x30 - 0x08];
    uint64_t flags;   // 30
    char unk38[0x50 - 0x38];
};

struct Member
{
    Member() { hkbGeneratorPartitionInfo_ctor_void(); }
    void hkbGeneratorPartitionInfo_ctor_void() throw();

    char unk00[0x28];
};

// src: Havok (hkbGenerator)
class hkbGenerator : public hkbNode
{
public:
    hkbGenerator(int nodeType) : hkbNode(nodeType), unk78(0) { flags |= 1; }
    virtual ~hkbGenerator();

    Member unk50;          // 50
    void* unk78;                    // 78
};

// src: RTTI (BSBehaviorGraphSwapGenerator)
class BSBehaviorGraphSwapGenerator : public hkbGenerator
{
public:
    BSBehaviorGraphSwapGenerator();
    virtual ~BSBehaviorGraphSwapGenerator();

    char unk80[0x90 - 0x80];
    void* swapGenerator;            // 90
};

BSBehaviorGraphSwapGenerator::BSBehaviorGraphSwapGenerator() : hkbGenerator(0x16), swapGenerator(0)
{
}
}   // namespace ns_BSBehaviorGraphSwapGenerator_ctor_void

// @f4 0x1418a4810
namespace ns_BSBehaviorGraphSwapGenerator_ctor_hkFinishLoadedObjectFlag {
struct FinishLoadedObjectFlag
{
    int32_t finishing;
};

struct VariableBindingSet;
struct GeneratorPartitionInfo;
struct BehaviorGraphSwapGenerator;

extern const void* const hkbGenerator_vftable[];
extern const void* const BSBehaviorGraphSwapGenerator_vftable[];

void hkbNode_ctor_hkFinishLoadedObjectFlag(BehaviorGraphSwapGenerator* node, FinishLoadedObjectFlag flag);
void hkbGeneratorPartitionInfo_ctor_void(GeneratorPartitionInfo* partitions);

struct BehaviorGraphSwapGenerator
{
    const void* const* dispatch;
    uint32_t referenceState;
    VariableBindingSet* variableBindings;
    void** cachedBindables;
    uint32_t cachedBindableCount;
    uint32_t cachedBindableCapacity;
    bool bindablesCached;
    uint64_t userData;
    const char* name;
    uint16_t nodeId;
    uint8_t cloneState;
    uint8_t nodeType;

    GeneratorPartitionInfo& PartitionInfo()
    {
        return *reinterpret_cast<GeneratorPartitionInfo*>(reinterpret_cast<char*>(this) + 0x50);
    }

    BehaviorGraphSwapGenerator* BSBehaviorGraphSwapGenerator_ctor_hkFinishLoadedObjectFlag(FinishLoadedObjectFlag flag);
};

BehaviorGraphSwapGenerator* BehaviorGraphSwapGenerator::BSBehaviorGraphSwapGenerator_ctor_hkFinishLoadedObjectFlag(FinishLoadedObjectFlag flag)
{
    hkbNode_ctor_hkFinishLoadedObjectFlag(this, flag);
    dispatch = hkbGenerator_vftable;
    hkbGeneratorPartitionInfo_ctor_void(&PartitionInfo());
    userData |= 1;

    dispatch = BSBehaviorGraphSwapGenerator_vftable;
    if (flag.finishing)
    {
        nodeType = 0x16;
    }
    return this;
}
}   // namespace ns_BSBehaviorGraphSwapGenerator_ctor_hkFinishLoadedObjectFlag

// @f4 0x1418a4860
namespace ns_BSBehaviorGraphSwapGenerator_activate {
// src: reasoned; the global listener at 0x145b072d0 (slots 1 and 2 take the event and its sender)
class Listener {
public:
    virtual void Slot00();
    virtual void Slot01(void* event, void* sender);
    virtual void Slot02(void* event, void* sender);
};

extern Listener* IBehaviorGraphSwapSingleton_pInstance;

// src: reasoned; passes the event to slot 1 of the global listener, when there is one. Name unknown.
void BSBehaviorGraphSwapGenerator_activate(void* sender, void* event)
{
    Listener* listener = IBehaviorGraphSwapSingleton_pInstance;
    if (listener) {
        listener->Slot01(event, sender);
    }
}
}   // namespace ns_BSBehaviorGraphSwapGenerator_activate

// @f4 0x1418a4880
namespace ns_BSBehaviorGraphSwapGenerator_deactivate {
// src: reasoned; the global listener at 0x145b072d0 (slots 1 and 2 take the event and its sender)
class Listener {
public:
    virtual void Slot00();
    virtual void Slot01(void* event, void* sender);
    virtual void Slot02(void* event, void* sender);
};

extern Listener* IBehaviorGraphSwapSingleton_pInstance;

// src: reasoned; passes the event to slot 2 of the global listener, when there is one. Name unknown.
void BSBehaviorGraphSwapGenerator_deactivate(void* sender, void* event)
{
    Listener* listener = IBehaviorGraphSwapSingleton_pInstance;
    if (listener) {
        listener->Slot02(event, sender);
    }
}
}   // namespace ns_BSBehaviorGraphSwapGenerator_deactivate

// @f4 0x1418a48a0
namespace ns_BSBehaviorGraphSwapGenerator_cloneNode {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* BSBehaviorGraphSwapGenerator_ctor_BSBehaviorGraphSwapGenerator(void* mem, void* arg);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* mem = router->m_heap->blockAlloc(0xa0);
    return mem ? BSBehaviorGraphSwapGenerator_ctor_BSBehaviorGraphSwapGenerator(mem, arg) : 0;
}
}   // namespace ns_BSBehaviorGraphSwapGenerator_cloneNode

// @f4 0x1418a48f0
namespace ns_BSBehaviorGraphSwapGenerator_getMaxNumChildren {
struct Obj {
    char m_pad_0x0[0x90];
    void* m_value;
};

bool BSBehaviorGraphSwapGenerator_getMaxNumChildren(Obj* self) { return self->m_value != 0; }
}   // namespace ns_BSBehaviorGraphSwapGenerator_getMaxNumChildren

// @f4 0x1418a4910
namespace ns_BSBehaviorGraphSwapGenerator_getChildren {
extern "C" {
extern void* hkContainerHeapAllocator_s_alloc;
void __fastcall hkArrayUtil_reserve(void* result, void* alloc, void* arr, int reqCap, int elemSize);
}

struct ChildInfo {
    void* m_node;
    void* m_propertyBag;
    uint16_t m_flags;
    uint8_t m_syncToParent;
    uint8_t m_ignoreEvents;
    uint32_t pad14;
    ChildInfo() : m_node(0), m_propertyBag(0), m_flags(0), m_syncToParent(0), m_ignoreEvents(0) {}
};

__forceinline void construct(ChildInfo* p, int n) {
    for (int i = 0; i < n; ++i) {
        new (&p[i]) ChildInfo();
    }
}

struct ChildInfoArray {
    ChildInfo* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline void setSize(int n) {
        int cap = m_capacityAndFlags & 0x3fffffff;
        if (cap < n) {
            int cap2 = cap + cap;
            int newCap = (cap2 > n) ? cap2 : n;
            int res;
            hkArrayUtil_reserve(&res, &hkContainerHeapAllocator_s_alloc, this, newCap, (int)sizeof(ChildInfo));
        }
        construct(m_data + m_size, n - m_size);
        m_size = n;
    }
};

struct ChildrenInfo {
    ChildInfoArray* m_childInfos;
};

struct Node {
    uint8_t pad00[0x90];
    void* m_child;

    void getChildren(int flags, ChildrenInfo& childrenInfo);
};

// Populates the child info list with the swap generator's active child node.
// src: PC_PDB_2019 0x1418a4910
void Node::getChildren(int flags, ChildrenInfo& childrenInfo) {
    (void)flags;
    if (m_child != 0) {
        childrenInfo.m_childInfos->setSize(1);
        childrenInfo.m_childInfos->m_data[0].m_node = m_child;
        childrenInfo.m_childInfos->m_data[0].m_syncToParent = 1;
    }
}
}   // namespace ns_BSBehaviorGraphSwapGenerator_getChildren

// @f4 0x1418a49f0
namespace ns_BSBehaviorGraphSwapGenerator_generate {
extern "C" {
extern uint32_t hkMonitorStream_m_instance;
extern char string_1523[];
extern char string_92[];
extern __m128 g_vectorfConstants_32_m128_f32_0;
extern __m128 g_vectorfConstants_3_m128_f32_0;
void hkbGeneratorOutputUtils_copyGeneratorOutput(void* existing, void* slot);
}

struct ProfileEntry
{
    const char* name;
    uint32_t timestamp;
    uint32_t unk0C;
};

struct ProfileStack
{
    void* unk00;
    ProfileEntry* current;
    void* unk10;
    ProfileEntry* end;
};

static inline void profilePush(const char* name)
{
    ProfileStack* stack = (ProfileStack*)TlsGetValue(hkMonitorStream_m_instance);
    ProfileEntry* entry = stack->current;
    if (entry < stack->end)
    {
        entry->name = name;
        entry->timestamp = (uint32_t)__rdtsc();
        stack->current = entry + 1;
    }
}

struct Generator
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
};

struct GraphState
{
    int32_t unk00;
    int32_t unk04;
    uint64_t unk08;
    uint32_t unk10;
    int16_t unk14;
    uint16_t unk16;
    float unk18;
    uint32_t unk1C;
    uint64_t unk20;
    uint64_t unk28;
    int16_t unk30;
    int16_t unk32;
    int16_t unk34;
    uint16_t unk36;
    uint16_t unk38;
    uint16_t unk3A;
    uint8_t unk3C;
};

void BSBehaviorGraphSwapGenerator_generate(Generator* generator, void* unused, void** sourceSlot, GraphState** graphSlot)
{
    profilePush(string_1523);

    if (generator->unk90 != 0)
    {
        void* existing = *sourceSlot;
        if (graphSlot != existing && existing != 0)
            hkbGeneratorOutputUtils_copyGeneratorOutput(existing, graphSlot);
    }
    else
    {
        (*graphSlot)->unk18 = 1.0f;
        __m128 zero = _mm_setzero_ps();
        char* block = (char*)(*graphSlot) + (*graphSlot)->unk14;
        *(__m128*)block = zero;
        *(__m128*)(block + 0x10) = g_vectorfConstants_32_m128_f32_0;
        *(__m128*)(block + 0x20) = g_vectorfConstants_3_m128_f32_0;

        char* tail = (char*)(*graphSlot) + (int64_t)(*graphSlot)->unk32 * 0x30 + (*graphSlot)->unk34;
        for (int32_t i = 0; i < (((*graphSlot)->unk04 > 2 && ((*graphSlot)->unk3C & 0x10) == 0) ? (int32_t)(*graphSlot)->unk32 + 1 : 0); )
        {
            *(int32_t*)tail = 0;
            ++i;
            tail += 4;
        }
    }

    profilePush(string_92);
}
}   // namespace ns_BSBehaviorGraphSwapGenerator_generate

// @f4 0x1418a4b30
namespace ns_BSBehaviorGraphSwapGenerator_canRecycleOutput {
class BSBehaviorGraphSwapGenerator;

bool BSBehaviorGraphSwapGenerator_canRecycleOutput(const BSBehaviorGraphSwapGenerator*)
{
    return true;
}
}   // namespace ns_BSBehaviorGraphSwapGenerator_canRecycleOutput

// @f4 0x1418a4b40
namespace ns_BSBehaviorGraphSwapGenerator_updateSync {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

struct SubObj {
    uint64_t unk00[15];
    void* unk78;
    uint64_t unk80;
    uint32_t unk88;
    uint16_t unk8c;
    uint8_t flag8e;
};

struct ArgVtbl {
    void* fn[16];
    void* fn80;
};

struct Arg2 {
    ArgVtbl* vtbl;
    void* cached;
};

struct Host {
    uint64_t unk00[15];
    SubObj* obj78;
    uint64_t unk80[2];
    void* unk90;
};

extern "C" SubObj* hkbBehaviorGraph_getNodeClone(void* a, void* b);
extern "C" SubObj* hkbGeneratorSyncInfo_ctor_void(void* mem);
extern "C" void hkString_memCpy(SubObj* dst, void* src, uint32_t sz);
extern "C" void hkbGenerator_updateSync(Host* self);

void BSBehaviorGraphSwapGenerator_updateSync(Host* self, Arg2* arg2) {
    void* p90 = self->unk90;
    if (p90) {
        void* key = arg2->cached;
        if (!key) {
            key = arg2->vtbl->fn80;
        }
        void* src = hkbBehaviorGraph_getNodeClone(key, p90)->unk78;
        if (!self->obj78) {
            hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
            void* mem = r->m_heap->blockAlloc(0xa8);
            self->obj78 = mem ? hkbGeneratorSyncInfo_ctor_void(mem) : 0;
        }
        SubObj* dst = self->obj78;
        hkString_memCpy(dst, src, 0xa8);
        dst->flag8e = 0;
    } else {
        hkbGenerator_updateSync(self);
    }
}
}   // namespace ns_BSBehaviorGraphSwapGenerator_updateSync

// @f4 0x1418a4bf0
namespace ns_BSBehaviorGraphSwapGenerator_ctor_BSBehaviorGraphSwapGenerator {
struct VariableBindingSet;
struct GeneratorPartitionInfo { uint8_t state[0x28]; };
struct BehaviorGraph;
struct BehaviorGraphSwapGenerator;

extern const void* const hkbGenerator_vftable[];
extern const void* const BSBehaviorGraphSwapGenerator_vftable[];

void hkbNode_ctor_hkbNode(BehaviorGraphSwapGenerator* node, const BehaviorGraphSwapGenerator& source);
void hkbGeneratorPartitionInfo_ctor_void(GeneratorPartitionInfo* partitions);

struct BehaviorGraphSwapGenerator
{
    const void* const* dispatch;
    uint32_t referenceState;
    VariableBindingSet* variableBindings;
    void** cachedBindables;
    uint32_t cachedBindableCount;
    uint32_t cachedBindableCapacity;
    bool bindablesCached;
    uint64_t userData;
    const char* name;
    uint16_t nodeId;
    uint8_t cloneState;
    uint8_t nodeType;

    void* generatorSync;
    GeneratorPartitionInfo partitions;
    BehaviorGraph* activeGraph;
    void* graphBinding;
    void* graphMetadata;
    BehaviorGraph* replacementGraph;

    BehaviorGraphSwapGenerator* BSBehaviorGraphSwapGenerator_ctor_BSBehaviorGraphSwapGenerator(const BehaviorGraphSwapGenerator& source);
};

BehaviorGraphSwapGenerator* BehaviorGraphSwapGenerator::BSBehaviorGraphSwapGenerator_ctor_BSBehaviorGraphSwapGenerator(const BehaviorGraphSwapGenerator& source)
{
    hkbNode_ctor_hkbNode(this, source);
    dispatch = hkbGenerator_vftable;
    hkbGeneratorPartitionInfo_ctor_void(&partitions);

    dispatch = BSBehaviorGraphSwapGenerator_vftable;
    activeGraph = 0;
    BehaviorGraph* replacement = source.replacementGraph;
    userData |= 1;
    replacementGraph = replacement;
    return this;
}
}   // namespace ns_BSBehaviorGraphSwapGenerator_ctor_BSBehaviorGraphSwapGenerator

// @f4 0x1418a4c60
namespace ns_BSBehaviorGraphSwapGenerator_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* BSBehaviorGraphSwapGenerator_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_BSBehaviorGraphSwapGenerator_operator_new

// @f4 0x1418a4c90
namespace ns_BSBehaviorGraphSwapGenerator_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void BSBehaviorGraphSwapGenerator_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_BSBehaviorGraphSwapGenerator_operator_delete

// @f4 0x1418a4ce0
namespace ns_BSBehaviorGraphSwapGenerator_scalar_deleting_dtor {
void hkbGenerator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSBehaviorGraphSwapGenerator; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSBehaviorGraphSwapGenerator(void* object, uint32_t flags) {
    hkbGenerator_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 160 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_BSBehaviorGraphSwapGenerator_scalar_deleting_dtor
