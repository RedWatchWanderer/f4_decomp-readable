// Functions of Havok/behavior/behavior/generator/referencepose/hkbReferencePoseGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1418a5090
namespace ns_hkbReferencePoseGenerator_ctor_void {
// addr: 0x1418a5090
// src: reasoned constructor layout for hkbReferencePoseGenerator

extern void hkbNode_ctor_hkbNodeType(void* self, int type);
extern void hkbGeneratorPartitionInfo_ctor_void(void* self);

extern const void* hkbGenerator_vftable[];
extern const void* hkbReferencePoseGenerator_vftable[];

struct GeneratorObject {
    const void* vtable;
    uint8_t pad08[0x48];
    uint8_t partitionInfo[0x28];
    void* syncInfo;
    uint8_t pad80[8];
    const void* skeleton;
};

GeneratorObject* hkbReferencePoseGenerator_ctor_void(GeneratorObject* self)
{
    hkbNode_ctor_hkbNodeType(self, 7);
    self->vtable = hkbGenerator_vftable;
    hkbGeneratorPartitionInfo_ctor_void(self->partitionInfo);
    self->syncInfo = 0;
    self->vtable = hkbReferencePoseGenerator_vftable;
    self->skeleton = 0;
    return self;
}
}   // namespace ns_hkbReferencePoseGenerator_ctor_void

// @f4 0x1418a50e0
namespace ns_hkbReferencePoseGenerator_ctor_hkaSkeleton {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
    uint8_t pad51[0x27];
    void* m78; // +0x78
    uint8_t pad80[0x8];
    void* m88; // +0x88
};

extern unsigned char hkbGenerator_vftable[];
extern unsigned char hkbReferencePoseGenerator_vftable[];
void hkbGeneratorPartitionInfo_ctor_void(void*);
void hkbNode_ctor_hkbNodeType(void*, int);

void* hkbReferencePoseGenerator_ctor_hkaSkeleton(Object* apArg1, void* apArg2)
{
    hkbNode_ctor_hkbNodeType(apArg1, 7);
    apArg1->m0 = hkbGenerator_vftable;
    hkbGeneratorPartitionInfo_ctor_void(&apArg1->m50);
    apArg1->m0 = hkbReferencePoseGenerator_vftable;
    apArg1->m88 = apArg2;
    apArg1->m78 = 0;
    return apArg1;
}
}   // namespace ns_hkbReferencePoseGenerator_ctor_hkaSkeleton

// @f4 0x1418a5140
namespace ns_hkbReferencePoseGenerator_ctor_hkbReferencePoseGenerator {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
    uint8_t pad51[0x27];
    void* m78; // +0x78
    uint8_t pad80[0x8];
    void* m88; // +0x88
};

struct Object2
{
    uint8_t pad0[0x88];
    void* m88; // +0x88
};

extern unsigned char hkbGenerator_vftable[];
extern unsigned char hkbReferencePoseGenerator_vftable[];
void hkbGeneratorPartitionInfo_ctor_void(void*);
void hkbNode_ctor_hkbNode(void*, void*);

void* hkbReferencePoseGenerator_ctor_hkbReferencePoseGenerator(Object* apArg1, Object2* apArg2)
{
    hkbNode_ctor_hkbNode(apArg1, apArg2);
    apArg1->m0 = hkbGenerator_vftable;
    hkbGeneratorPartitionInfo_ctor_void(&apArg1->m50);
    apArg1->m0 = hkbReferencePoseGenerator_vftable;
    apArg1->m78 = 0;
    apArg1->m88 = apArg2->m88;
    return apArg1;
}
}   // namespace ns_hkbReferencePoseGenerator_ctor_hkbReferencePoseGenerator

// @f4 0x1418a51a0
namespace ns_hkbReferencePoseGenerator_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbReferencePoseGenerator_ctor_hkbReferencePoseGenerator(uint64_t, uint64_t);

void hkbReferencePoseGenerator_cloneNode(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x90));
  if (value1 == 0) {
    return;
  }
  hkbReferencePoseGenerator_ctor_hkbReferencePoseGenerator((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace ns_hkbReferencePoseGenerator_cloneNode

// @f4 0x1418a51f0
namespace ns_hkbReferencePoseGenerator_generate {
struct Chain {
    char unk00[0x30];
    uint32_t unk30;
    uint32_t unk34;
    void* unk38;
};

struct Leaf {
    char unk00[0x14];
    int16_t unk14;
};

struct Table30 {
    Leaf* leaf;
};

struct BranchNode {
    char unk00[0x20];
    Chain* chain;
};

struct Holder {
    char unk00[0x30];
    Table30* table;
    char unk38[0x40];
    BranchNode* branch;
};

struct FirstArg {
    char unk00[0x88];
    Chain* chain;
};

void hkbReferencePoseGeneratorUtils_generateInternal(const char* data, void* value, uint32_t flags);

void hkbReferencePoseGenerator_generate(FirstArg* first, Holder** second)
{
    Chain* chain = first->chain;
    if (!chain)
        chain = (*second)->branch->chain;

    Holder* holder = *second;
    uint32_t flags = chain->unk30;
    void* value = chain->unk38;
    Table30* table = holder->table;
    Leaf* leaf = table->leaf;
    const char* data = (const char*)leaf + (int64_t)leaf->unk14;

    return hkbReferencePoseGeneratorUtils_generateInternal(data, value, flags);
}
}   // namespace ns_hkbReferencePoseGenerator_generate

// @f4 0x1418a5280
namespace ns_hkbReferencePoseGenerator_operator_new {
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

void hkbReferencePoseGenerator_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbReferencePoseGenerator_operator_new

// @f4 0x1418a52b0
namespace ns_hkbReferencePoseGenerator_operator_delete {
class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void blockFree(void* p, int numBytes);  // 10
};

struct hkMemoryRouter
{
	uint64_t unk00[11];
	hkMemoryAllocator* heap;  // 58
};

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkReferencedObject
{
public:
	virtual void Unk00();
	uint16_t m_referenceCount;   // 08
	uint16_t m_memSizeAndFlags;  // 0A
};

class hkbReferencePoseGenerator : public hkReferencedObject
{
public:
	static void operator delete(void* p, size_t nbytes);
};

// src: PC_PDB_2019 0x1418a52b0
void hkbReferencePoseGenerator::operator delete(void* p, size_t nbytes)
{
	hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
	const int numBytes = (b->m_memSizeAndFlags == 0xFFFF) ? static_cast<int>(nbytes) : b->m_memSizeAndFlags;
	hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
	router->heap->blockFree(p, numBytes);
}
}   // namespace ns_hkbReferencePoseGenerator_operator_delete

// @f4 0x1418a5300
namespace ns_hkbReferencePoseGenerator_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbGenerator_dtor(void* self);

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
    hkbGenerator_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x90 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbReferencePoseGenerator_scalar_deleting_dtor
