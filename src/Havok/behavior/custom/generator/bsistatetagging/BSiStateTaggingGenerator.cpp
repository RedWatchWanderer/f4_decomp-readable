// Functions of Havok/behavior/custom/generator/bsistatetagging/BSiStateTaggingGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include <stdint.h>

// @f4 0x14171c540
namespace ns_BSiStateTaggingGenerator_ctor_hkFinishLoadedObjectFlag {
// src: RTTI (BSiStateTaggingGenerator : hkbGenerator : hkbNode) and Havok's serialization shape: the
// hkFinishLoadedObjectFlag constructor. Rebuilds the node part (hkbNode_ctor_hkFinishLoadedObjectFlag) and the generator part (member at
// +0x50 rebuilt by hkbGeneratorPartitionInfo_ctor_void, bit 0 of the node flags), and when the object is being finished, sets the node
// type 0x14 (+0x43).

// src: Havok (hkFinishLoadedObjectFlag)
struct hkFinishLoadedObjectFlag
{
    int m_finishing;
};

class hkbNode;
void hkbNode_ctor_hkFinishLoadedObjectFlag(hkbNode* node, hkFinishLoadedObjectFlag flag) throw();   // hkbNode(hkFinishLoadedObjectFlag)

// src: Havok (hkbNode)
class __declspec(novtable) hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag) { hkbNode_ctor_hkFinishLoadedObjectFlag(this, flag); }
    virtual ~hkbNode();

    char unk08[0x30 - 0x08];
    uint64_t flags;   // 30
    char unk38[0x43 - 0x38];
    uint8_t m_type;   // 43
    char unk44[0x50 - 0x44];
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
    hkbGenerator(hkFinishLoadedObjectFlag flag) : hkbNode(flag) { flags |= 1; }
    virtual ~hkbGenerator();

    Member unk50;          // 50
    void* unk78;                    // 78
};

// src: RTTI (BSiStateTaggingGenerator)
class BSiStateTaggingGenerator : public hkbGenerator
{
public:
    BSiStateTaggingGenerator(hkFinishLoadedObjectFlag flag);
    virtual ~BSiStateTaggingGenerator();
};

BSiStateTaggingGenerator::BSiStateTaggingGenerator(hkFinishLoadedObjectFlag flag) : hkbGenerator(flag)
{
    if (flag.m_finishing)
        m_type = 0x14;
}
}   // namespace ns_BSiStateTaggingGenerator_ctor_hkFinishLoadedObjectFlag

// @f4 0x14171c590
namespace ns_BSiStateTaggingGenerator_cloneNode {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* BSiStateTaggingGenerator_ctor_BSiStateTaggingGenerator(void* mem, void* arg);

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
    return mem ? BSiStateTaggingGenerator_ctor_BSiStateTaggingGenerator(mem, arg) : 0;
}
}   // namespace ns_BSiStateTaggingGenerator_cloneNode

// @f4 0x14171c5e0
namespace ns_BSiStateTaggingGenerator_getMaxNumChildren {
struct Obj {
    char m_pad_0x0[0x90];
    void* m_value;
};

bool BSiStateTaggingGenerator_getMaxNumChildren(Obj* self) { return self->m_value != 0; }
}   // namespace ns_BSiStateTaggingGenerator_getMaxNumChildren

// @f4 0x14171c600
namespace ns_BSiStateTaggingGenerator_getChildren {
struct hkResult
{
    hkResult() {}
    int m_enum;
};

class hkMemoryAllocator { public: virtual ~hkMemoryAllocator(); };
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkArrayUtil {
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* arr, int capacity, int elemSize);
};

class hkbGenerator;

struct hkbNodeChildInfo
{
    hkbNodeChildInfo() throw() : m_node(0), m_nodeInfo(0), m_word(0), m_flag(0), m_pad(0) {}
    hkbGenerator* m_node;
    void* m_nodeInfo;
    uint16_t m_word;
    uint8_t m_flag;
    uint8_t m_pad;
};

template <class T>
struct hkArray
{
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbNode
{
public:
    struct ChildrenInfo
    {
        hkArray<hkbNodeChildInfo>& m_childInfos;
    };
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
    virtual void v8();  virtual void v9();  virtual void v10(); virtual void v11();
    virtual void getChildren(int, ChildrenInfo& arChildrenInfo);
};

class hkbGenerator : public hkbNode
{
public:
    char pad[0x88];
};

class BSiStateTaggingGenerator : public hkbGenerator
{
public:
    virtual void getChildren(int, ChildrenInfo& arChildrenInfo);

    hkbGenerator* m_pDefaultGenerator;    // 0x90
    int m_iStateToSetAs;
    int m_iPriority;
};

// src: PC_PDB_2019 0x14171c600
void BSiStateTaggingGenerator::getChildren(int, ChildrenInfo& arChildrenInfo)
{
    if (m_pDefaultGenerator)
    {
        hkArray<hkbNodeChildInfo>& infos = arChildrenInfo.m_childInfos;
        if (infos.getCapacity() < 1)
        {
            int cap2 = infos.getCapacity() * 2;
            hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, &infos, cap2 > 1 ? cap2 : 1, sizeof(hkbNodeChildInfo));
        }
        int oldSize = infos.m_size;
        int numNew = 1 - oldSize;
        hkbNodeChildInfo* p = infos.m_data + oldSize;
        for (int i = 0; i < numNew; ++i)
            new (p + i) hkbNodeChildInfo();
        infos.m_size = 1;
        arChildrenInfo.m_childInfos.m_data[0].m_node = m_pDefaultGenerator;
        arChildrenInfo.m_childInfos.m_data[0].m_flag = 1;
    }
}
}   // namespace ns_BSiStateTaggingGenerator_getChildren

// @f4 0x14171c6e0
namespace ns_BSiStateTaggingGenerator_isValid {
struct Object
{
    uint8_t unknown000[0x90];
    uint64_t unknown090;
};

void hkStringPtr_operator_assign_char(void* context, const char* message);
int hkStringPtr_getLength(void* context);

bool BSiStateTaggingGenerator_isValid(Object* object, int flags, void* context)
{
    if (object->unknown090 == 0)
        hkStringPtr_operator_assign_char(context, "Default Generator not set.");
    return hkStringPtr_getLength(context) == 0;
}
}   // namespace ns_BSiStateTaggingGenerator_isValid

// @f4 0x14171c720
namespace ns_BSiStateTaggingGenerator_generate {
// TtBSiStateTaggingGenerator::generate
// src: STRING "TtBSiStateTaggingGenerator::generate"

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);

// Thread-local slot id of hkMonitorStream and the stream's end marker.
extern uint32_t hkMonitorStream_m_instance;
extern char string_92;

void hkbGeneratorOutputUtils_copyGeneratorOutput(void* oldValue, void* newValue);

struct hkMonitorStream {
    char* m_start;      // 0x00
    char* m_current;    // 0x08
    char* m_bufferEnd;  // 0x10
    char* m_capacity;   // 0x18
};

// Appends one 16-byte record: a payload pointer and a 32-bit time stamp.
static __forceinline void AddMonitorEvent(const void* payload)
{
    hkMonitorStream* stream = (hkMonitorStream*)TlsGetValue(hkMonitorStream_m_instance);
    char* p = stream->m_current;
    if (p < stream->m_capacity) {
        *(const void**)p = payload;
        *(uint32_t*)(p + 8) = (uint32_t)__rdtsc();
        stream->m_current = p + 16;
    }
}

void BSiStateTaggingGenerator_generate(void*, void*, void** slot, void* value)
{
    AddMonitorEvent("TtBSiStateTaggingGenerator::generate");

    void* oldValue = *slot;
    if (value != oldValue && oldValue != 0) {
        hkbGeneratorOutputUtils_copyGeneratorOutput(oldValue, value);
    }

    AddMonitorEvent(&string_92);
}
}   // namespace ns_BSiStateTaggingGenerator_generate

// @f4 0x14171c7d0
namespace ns_BSiStateTaggingGenerator_canRecycleOutput {
class BSiStateTaggingGenerator;

bool BSiStateTaggingGenerator_canRecycleOutput(const BSiStateTaggingGenerator*)
{
    return true;
}
}   // namespace ns_BSiStateTaggingGenerator_canRecycleOutput

// @f4 0x14171c7e0
namespace ns_BSiStateTaggingGenerator_updateSync {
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

void BSiStateTaggingGenerator_updateSync(Host* self, Arg2* arg2) {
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
}   // namespace ns_BSiStateTaggingGenerator_updateSync

// @f4 0x14171c890
namespace ns_BSiStateTaggingGenerator_ctor_BSiStateTaggingGenerator {
struct Object;
struct Arg1;

struct Member50_Object
{
	char data[0x28];
};

struct Object
{
	void** pVtable;
	char pad08[0x28];
	unsigned __int64 u30;
	char pad38[0x18];
	Member50_Object k50;
	unsigned __int64 u78;
	char pad80[0x10];
	unsigned __int64 u90;
	unsigned int u98;
	unsigned int u9c;
};

struct Arg1
{
	char pad00[0x90];
	unsigned __int64 u90;
	unsigned int u98;
	unsigned int u9c;
};

extern void* hkbGenerator_vftable[];
extern void* BSiStateTaggingGenerator_vftable[];
void hkbNode_ctor_hkbNode();
void hkbGeneratorPartitionInfo_ctor_void(void*);

Object* BSiStateTaggingGenerator_ctor_BSiStateTaggingGenerator(Object* apThis, Arg1* apArg1)
{
	hkbNode_ctor_hkbNode();
	apThis->pVtable = hkbGenerator_vftable;
	hkbGeneratorPartitionInfo_ctor_void(&apThis->k50);
	apThis->u78 = 0;
	apThis->pVtable = BSiStateTaggingGenerator_vftable;
	apThis->u90 = apArg1->u90;
	apThis->u98 = apArg1->u98;
	unsigned int v0 = apArg1->u9c;
	apThis->u30 = apThis->u30 | 1;
	apThis->u9c = v0;
	return apThis;
}
}   // namespace ns_BSiStateTaggingGenerator_ctor_BSiStateTaggingGenerator

// @f4 0x14171c910
namespace ns_BSiStateTaggingStateListener_ctor_int_int {
struct Object;

struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	unsigned int u10;
	unsigned int u14;
};

extern void* BSiStateTaggingStateListener_vftable[];

Object* BSiStateTaggingStateListener_ctor_int_int(Object* apThis, unsigned int auiArg1, unsigned int auiArg2)
{
	apThis->u8 = 0xffff0001;
	apThis->u10 = (unsigned int)auiArg1;
	apThis->pVtable = BSiStateTaggingStateListener_vftable;
	apThis->u14 = (unsigned int)auiArg2;
	return apThis;
}
}   // namespace ns_BSiStateTaggingStateListener_ctor_int_int

// @f4 0x14171c940
namespace ns_BSiStateTaggingStateListener_ctor_hkFinishLoadedObjectFlag {
struct DispatchObject { const void* dispatch; };
extern const char BSiStateTaggingStateListener_vftable[];

DispatchObject* BSiStateTaggingStateListener_ctor_hkFinishLoadedObjectFlag(DispatchObject* self)
{
    self->dispatch = BSiStateTaggingStateListener_vftable;
    return self;
}
}   // namespace ns_BSiStateTaggingStateListener_ctor_hkFinishLoadedObjectFlag

// @f4 0x14171c960
namespace ns_BSiStateTaggingStateListener_ctor_BSiStateTaggingStateListener {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	unsigned int u10;
	unsigned int u14;
};

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
	unsigned int u14;
};

extern void* BSiStateTaggingStateListener_vftable[];

Object* BSiStateTaggingStateListener_ctor_BSiStateTaggingStateListener(Object* apThis, Arg1* apArg1)
{
	apThis->u8 = 0xffff0001;
	apThis->pVtable = BSiStateTaggingStateListener_vftable;
	apThis->u10 = apArg1->u10;
	apThis->u14 = apArg1->u14;
	return apThis;
}
}   // namespace ns_BSiStateTaggingStateListener_ctor_BSiStateTaggingStateListener

// @f4 0x14171c990
namespace ns_BSiStateTaggingStateListener_operator_assign {
// src: REASONED copies the observed fields in order.
uint32_t* CopyDword10To10And14To14(uint32_t* dest, const uint32_t* src) {
    dest[4] = src[4];
    dest[5] = src[5];
    return dest;
}
}   // namespace ns_BSiStateTaggingStateListener_operator_assign

// @f4 0x14171c9b0
namespace ns_BSiStateTaggingStateListener_getClassType {
void BSiStateTaggingStateListener_staticClass();

void BSiStateTaggingStateListener_getClassType(void)
{
    BSiStateTaggingStateListener_staticClass();
    return;
}
}   // namespace ns_BSiStateTaggingStateListener_getClassType

// @f4 0x14171c9c0
namespace ns_BSiStateTaggingStateListener_clone {
class BSiStateTaggingStateListener;

int BSiStateTaggingStateListener_clone(const BSiStateTaggingStateListener*)
{
    return 0;
}
}   // namespace ns_BSiStateTaggingStateListener_clone

// @f4 0x14171c9d0
namespace ns_BSiStateTaggingStateListener_onEnterImplementation {
class DispatchInterface_22 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t, uint64_t, uint32_t, uint32_t) = 0;
};

extern uint64_t IiStateTaggingListenerSingleton_pInstance;

void BSiStateTaggingStateListener_onEnterImplementation(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = IiStateTaggingListenerSingleton_pInstance;
    if (value1 == 0) {
        return;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x14);
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    reinterpret_cast<DispatchInterface_22*>(value1)->Invoke(arg2, arg3, value4, value2);
    return;
}
}   // namespace ns_BSiStateTaggingStateListener_onEnterImplementation

// @f4 0x14171ca10
namespace ns_BSiStateTaggingStateListener_onExitImplementation {
class DispatchInterface_22 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke(uint64_t, uint64_t, uint32_t, uint32_t) = 0;
};

extern uint64_t IiStateTaggingListenerSingleton_pInstance;

void BSiStateTaggingStateListener_onExitImplementation(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = IiStateTaggingListenerSingleton_pInstance;
    if (value1 == 0) {
        return;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x14);
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    reinterpret_cast<DispatchInterface_22*>(value1)->Invoke(arg2, arg3, value4, value2);
    return;
}
}   // namespace ns_BSiStateTaggingStateListener_onExitImplementation

// @f4 0x14171ca50
namespace ns_IiStateTaggingListenerSingleton_dtor {
struct C14171ca50 {
    char* vptr;               // 0x00
};

// src: reasoned - constructor/destructor step that installs a vtable
extern "C" char IiStateTaggingListenerSingleton_vftable;

void IiStateTaggingListenerSingleton_dtor(C14171ca50* self)
{
    self->vptr = &IiStateTaggingListenerSingleton_vftable;
}
}   // namespace ns_IiStateTaggingListenerSingleton_dtor

// @f4 0x14171ca60
namespace ns_hkbBehaviorGraph_accessSyncInfo_1 {
// src: PC_PDB_2019 0x14171ca60

struct hkbGeneratorSyncInfo;

struct IThreadAllocator {
    virtual void* Reserved() = 0;
    virtual void* Allocate(unsigned int size) = 0;
};

struct hkbThreadContext {
    char pad_00[0x58];
    IThreadAllocator* allocator;
};

struct hkbGenerator {
    char pad_00[0x78];
    hkbGeneratorSyncInfo* m_syncInfo;
};

extern "C" __declspec(dllimport) void* TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;

extern hkbGeneratorSyncInfo* hkbGeneratorSyncInfo_ctor_void(void* mem);

hkbGeneratorSyncInfo& hkbBehaviorGraph_accessSyncInfo_1(void* self, hkbGenerator* gen)
{
    (void)self;
    if (gen->m_syncInfo == nullptr) {
        hkbThreadContext* ctx = (hkbThreadContext*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* mem = ctx->allocator->Allocate(0xa8);
        gen->m_syncInfo = (mem != nullptr) ? hkbGeneratorSyncInfo_ctor_void(mem) : nullptr;
    }
    return *gen->m_syncInfo;
}
}   // namespace ns_hkbBehaviorGraph_accessSyncInfo_1

// @f4 0x14171caf0
namespace ns_hkbBehaviorGraph_copySyncInfo_0_1 {
extern "C" void* hkbBehaviorGraph_getNodeClone(void* self);
extern "C" void* hkbGeneratorSyncInfo_ctor_void(void* self);
extern "C" void hkString_memCpy(void* dst, void* src, uint32_t size);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct Cls {
    uint8_t unk00[0x78];
    void* unk78;
};

struct Tls {
    uint8_t unk00[0x58];
    void* unk58;
};

extern "C" void hkbBehaviorGraph_copySyncInfo_0_1(Cls* self, void* arg2, Cls* arg3)
{
    void* rax = hkbBehaviorGraph_getNodeClone(self);
    void* rdi = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x78);
    if (arg3->unk78 == nullptr) {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(tls) + 0x58);
        void** vtbl = *reinterpret_cast<void***>(obj);
        void* mem = reinterpret_cast<void*(*)(void*, uint32_t)>(vtbl[1])(obj, 0xa8);
        if (mem != nullptr) {
            mem = hkbGeneratorSyncInfo_ctor_void(mem);
        }
        arg3->unk78 = mem;
    }
    void* dst = arg3->unk78;
    hkString_memCpy(dst, rdi, 0xa8);
    *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(dst) + 0x8e) = 0;
}
}   // namespace ns_hkbBehaviorGraph_copySyncInfo_0_1

// @f4 0x14171cb60
namespace ns_hkbBehaviorGraph_getSyncInfo_0 {
struct Ret {
    char m_pad_0x0[0x78];
    void* m_value;
};

extern "C" void* hkbBehaviorGraph_getNodeClone();
void* hkbBehaviorGraph_getSyncInfo_0() { return *(void**)((char*)hkbBehaviorGraph_getNodeClone() + 0x78); }
}   // namespace ns_hkbBehaviorGraph_getSyncInfo_0

// @f4 0x14171cb80
namespace ns_hkbGenerator_ctor_hkbGenerator {
struct Member50
{
	char data[0x28];
};

struct Object
{
	void** pVtable;
	char pad08[0x48];
	Member50 k50;
	unsigned __int64 u78;
};
void hkbNode_ctor_hkbNode(Object* apThis);
extern void* hkbGenerator_vftable[];
void hkbGeneratorPartitionInfo_ctor_void(void* apThis);

Object* hkbGenerator_ctor_hkbGenerator(Object* apThis)
{
	hkbNode_ctor_hkbNode(apThis);
	apThis->pVtable = hkbGenerator_vftable;
	hkbGeneratorPartitionInfo_ctor_void(&apThis->k50);
	apThis->u78 = 0;
	return apThis;
}
}   // namespace ns_hkbGenerator_ctor_hkbGenerator

// @f4 0x14171cbc0
namespace ns_hkbGenerator_ctor_hkFinishLoadedObjectFlag {
struct Member50
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x48];
	Member50 k50;
};
void hkbNode_ctor_hkFinishLoadedObjectFlag(Object* apThis);
extern void* hkbGenerator_vftable[];
void hkbGeneratorPartitionInfo_ctor_void(void* apThis);

Object* hkbGenerator_ctor_hkFinishLoadedObjectFlag(Object* apThis)
{
	hkbNode_ctor_hkFinishLoadedObjectFlag(apThis);
	apThis->pVtable = hkbGenerator_vftable;
	hkbGeneratorPartitionInfo_ctor_void(&apThis->k50);
	return apThis;
}
}   // namespace ns_hkbGenerator_ctor_hkFinishLoadedObjectFlag

// @f4 0x14171cbf0
namespace ns_hkbGenerator_ctor_hkbNodeType {
struct Member50
{
	char data[0x28];
};

struct Object
{
	void** pVtable;
	char pad08[0x48];
	Member50 k50;
	unsigned __int64 u78;
};
void hkbNode_ctor_hkbNodeType(Object* apThis);
extern void* hkbGenerator_vftable[];
void hkbGeneratorPartitionInfo_ctor_void(void* apThis);

Object* hkbGenerator_ctor_hkbNodeType(Object* apThis)
{
	hkbNode_ctor_hkbNodeType(apThis);
	apThis->pVtable = hkbGenerator_vftable;
	hkbGeneratorPartitionInfo_ctor_void(&apThis->k50);
	apThis->u78 = 0;
	return apThis;
}
}   // namespace ns_hkbGenerator_ctor_hkbNodeType

// @f4 0x14171ccb0
namespace ns_hkbNode_dtor {
extern "C" void hkStringPtr_dtor(void* self);
extern "C" void hkbBindable_dtor(void* self);
extern "C" void* hkbNode_vftable;
extern "C" void* imp_TlsGetValue;
extern "C" void* hkContainerHeapAllocator_s_alloc;
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct Cls {
    void* vftable;
    uint8_t unk08[0x30];
    uint8_t unk38[0x10];
    void* unk48;
};

struct Sub {
    uint8_t unk00[0x28];
    void* unk28;
    uint32_t unk30;
    uint32_t unk34;
};

extern "C" void hkbNode_dtor(Cls* self)
{
    Sub* sub = static_cast<Sub*>(self->unk48);
    self->vftable = &hkbNode_vftable;
    if (sub != nullptr) {
        uint32_t eax = sub->unk34;
        sub->unk30 = 0;
        if (static_cast<int32_t>(eax) >= 0) {
            void* rdx = sub->unk28;
            uint32_t count = (eax & 0x3fffffffU) * 3;
            void** vtbl = static_cast<void**>(hkContainerHeapAllocator_s_alloc);
            reinterpret_cast<void(*)(void*, void*, uint32_t)>(vtbl[4])(&hkContainerHeapAllocator_s_alloc, rdx, count << 3);
        }
        sub->unk28 = nullptr;
        sub->unk34 = 0x80000000U;
        void* tls = reinterpret_cast<void*(__stdcall*)(uint32_t)>(imp_TlsGetValue)(hkMemoryRouter_s_memoryRouter);
        void* obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(tls) + 0x58);
        void** vtbl2 = *reinterpret_cast<void***>(obj);
        reinterpret_cast<void(*)(void*, void*, int)>(vtbl2[2])(obj, sub, 0x40);
        self->unk48 = nullptr;
    }
    hkStringPtr_dtor(&self->unk38);
    hkbBindable_dtor(self);
}
}   // namespace ns_hkbNode_dtor

// @f4 0x14171cd60
namespace ns_hkbNodeInfo_dtor {
// The global Havok memory allocator singleton: RTTI ??_R0?AVhkMemoryAllocator@@@8 at 0x14382a4e0,
// vtable ??_7hkMemoryAllocator@@6B@ at 0x142dbce88.  src: RTTI in the executable.
struct AllocVTable {
    void* rtti;                                     // +0x00
    void* (*BlockAlloc)(void*, int);                // +0x08
    void (*BlockFree)(void*, void*, int);           // +0x10
    void* (*BufAlloc)(void*, int);                  // +0x18
    void (*BufFree)(void*, void*, int);             // +0x20
};

struct AllocObject {
    AllocVTable* vtable;                            // +0x00
};

extern AllocObject hkContainerHeapAllocator_s_alloc;

struct Target {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* buffer;       // +0x28
    uint32_t capacity;  // +0x30
    int32_t itemCount;  // +0x34
};

void hkbNodeInfo_dtor(Target* self) {
    int32_t count = self->itemCount;
    self->capacity = 0;
    if (count >= 0) {
        hkContainerHeapAllocator_s_alloc.vtable->BufFree(&hkContainerHeapAllocator_s_alloc, self->buffer, (count & 0x3fffffff) * 24);
    }
    self->buffer = nullptr;
    self->itemCount = 0x80000000;
}
}   // namespace ns_hkbNodeInfo_dtor

// @f4 0x14171cde0
namespace ns_BSiStateTaggingGenerator_operator_new {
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
void* BSiStateTaggingGenerator_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_BSiStateTaggingGenerator_operator_new

// @f4 0x14171ce10
namespace ns_hkbGeneratorSyncInfo_operator_new {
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

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkbGeneratorSyncInfo_operator_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0xa8);
}
}   // namespace ns_hkbGeneratorSyncInfo_operator_new

// @f4 0x14171ce40
namespace ns_BSiStateTaggingGenerator_operator_delete {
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
void BSiStateTaggingGenerator_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_BSiStateTaggingGenerator_operator_delete

// @f4 0x14171ce90
namespace ns_BSiStateTaggingStateListener_operator_delete {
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
void BSiStateTaggingStateListener_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_BSiStateTaggingStateListener_operator_delete

// @f4 0x14171cee0
namespace ns_hkbGenerator_operator_delete {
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
void hkbGenerator_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkbGenerator_operator_delete

// @f4 0x14171cf30
namespace ns_hkbNode_operator_delete {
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
void hkbNode_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkbNode_operator_delete

// @f4 0x14171cf80
namespace ns_hkbNodeInfo_operator_delete {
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkbNodeInfo_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x40);
    }
}
}   // namespace ns_hkbNodeInfo_operator_delete

// @f4 0x14171cfc0
namespace ns_hkbStateListener_operator_delete {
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
void hkbStateListener_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkbStateListener_operator_delete
