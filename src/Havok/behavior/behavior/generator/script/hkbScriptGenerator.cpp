// Functions of Havok/behavior/behavior/generator/script/hkbScriptGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <windows.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <cstdint>

// @f4 0x141ef2ab0
namespace ns_hkbScriptGenerator_ctor {
struct Object
{
    void* m0;
    uint8_t pad8[0x48];
    uint8_t m50;
    uint8_t pad51[0x27];
    void* volatile m78;
    uint8_t pad80[0x8];
    void* volatile m88;
    uint8_t m90;
    uint8_t pad91[0x7];
    uint8_t m98;
    uint8_t pad99[0x7];
    uint8_t ma0;
    uint8_t pada1[0x7];
    uint8_t ma8;
    uint8_t pada9[0x7];
    uint8_t mb0;
    uint8_t padb1[0x7];
    int64_t mb8;
    int64_t mc0;
    uint32_t mc8;
    int32_t mcc;
};

extern unsigned char hkbGenerator_vftable[];
extern unsigned char hkbScriptGenerator_vftable[];
void hkStringPtr_ctor(void*);
void hkbGeneratorPartitionInfo_ctor(void*);
void hkbNode_ctor_hkbNodeType(void*, int);

void* hkbScriptGenerator_ctor(Object* obj)
{
    hkbNode_ctor_hkbNodeType(obj, 9);
    obj->m0 = hkbGenerator_vftable;
    hkbGeneratorPartitionInfo_ctor(&obj->m50);
    obj->m0 = hkbScriptGenerator_vftable;
    obj->m78 = 0;
    obj->m88 = 0;
    hkStringPtr_ctor(&obj->m90);
    hkStringPtr_ctor(&obj->m98);
    hkStringPtr_ctor(&obj->ma0);
    hkStringPtr_ctor(&obj->ma8);
    hkStringPtr_ctor(&obj->mb0);
    obj->mb8 = -1;
    obj->mc0 = -1;
    obj->mc8 = 0xffffffff;
    obj->mcc = 0;
    return obj;
}
}   // namespace ns_hkbScriptGenerator_ctor

// @f4 0x141ef2d70
namespace ns_hkbScriptGenerator_getChildren {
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
    uint8_t pad00[0x88];
    void* m_child;

    void getChildren(int flags, ChildrenInfo& childrenInfo);
};

// Populates the child info list with the node's single child generator.
// src: PC_PDB_2019 0x141ef2d70
void Node::getChildren(int flags, ChildrenInfo& childrenInfo) {
    if (m_child != 0) {
        childrenInfo.m_childInfos->setSize(1);
        childrenInfo.m_childInfos->m_data[0].m_node = m_child;
        if (flags & 1) {
            childrenInfo.m_childInfos->m_data[0].m_syncToParent = 1;
        }
    }
}
}   // namespace ns_hkbScriptGenerator_getChildren

// @f4 0x141ef2e60
namespace ns_hkbScriptGenerator_isValid {
extern void hkStringPtr_operator_assign_char(uint64_t, uint64_t);

uint8_t hkbScriptGenerator_isValid(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  if (*(int64_t *)(argument1 + 0x88) == 0) {
    hkStringPtr_operator_assign_char((uint64_t)(argument3), (uint64_t)("You must specify a child generator."));
    return 0;
  }
  return 1;
}
}   // namespace ns_hkbScriptGenerator_isValid

// @f4 0x141ef2ea0
namespace ns_hkbScriptGenerator_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbScriptGenerator_ctor_2(uint64_t, uint64_t);

void hkbScriptGenerator_cloneNode(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xd0));
  if (value1 == 0) {
    return;
  }
  hkbScriptGenerator_ctor_2((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace ns_hkbScriptGenerator_cloneNode

// @f4 0x141ef2ef0
namespace ns_hkbScriptGenerator_updateSync {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    Object2* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x80];
    void* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x78];
    Object7* m78; // +0x78
    uint8_t pad80[0x8];
    void* m88; // +0x88
};

struct Object4
{
    uint8_t pad0[0x78];
    void* m78; // +0x78
};

struct Object5
{
    uint8_t pad0[0x58];
    Object6* m58; // +0x58
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1(int);
};

struct Object7
{
    uint8_t pad0[0x8e];
    unsigned char m8e; // +0x8e
};

extern int hkMemoryRouter_s_memoryRouter;
void* hkString_memCpy(void*, void*, int);
Object4* hkbBehaviorGraph_getNodeClone(void*, void*);
void* hkbGeneratorSyncInfo_ctor(void*);
extern "C" __declspec(dllimport) Object5* __stdcall TlsGetValue(int);

void hkbScriptGenerator_updateSync(Object3* apArg1, Object* apArg2)
{
    void* value = apArg2->m8;
    if (apArg2->m8 == 0)
    {
        value = apArg2->m0->m80;
    }
    Object4* result = (Object4*)(hkbBehaviorGraph_getNodeClone(value, apArg1->m88));
    void* value8 = result->m78;
    if (apArg1->m78 == 0)
    {
        void* value3 = result->m78;
        Object5* result2 = (Object5*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* result3 = result2->m58->vf1(0xa8);
        void* value7 = result3;
        if (result3 != 0)
        {
            void* result4 = hkbGeneratorSyncInfo_ctor(result3);
            value7 = result4;
        }
        apArg1->m78 = (Object7*)value7;
        value8 = value3;
    }
    Object7* value9 = apArg1->m78;
    hkString_memCpy(apArg1->m78, value8, 0xa8);
    value9->m8e = 0;
}
}   // namespace ns_hkbScriptGenerator_updateSync

// @f4 0x141ef2f80
namespace ns_hkbScriptGenerator_canRecycleOutput {
// Constant affirmative answer for the interior-cell world location query.
bool hkbScriptGenerator_canRecycleOutput()
{
    return true;
}
}   // namespace ns_hkbScriptGenerator_canRecycleOutput

// @f4 0x141ef3030
namespace ns_hkbScriptGenerator_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkbScriptGenerator_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbScriptGenerator_operator_new

// @f4 0x141ef3060
namespace ns_hkbScriptGenerator_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbScriptGenerator_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbScriptGenerator_operator_delete

// @f4 0x141ef30b0
namespace ns_hkbScriptGenerator_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbScriptGenerator_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkbScriptGenerator_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xd0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbScriptGenerator_scalar_deleting_dtor
