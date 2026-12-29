// Functions of Havok/cloth/cloth/classes/reflections/hclObjectSpaceDeformerReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>

// @f4 0x141e08c50
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclObjectSpaceDeformerFourBlendEntryBlock() {
}

// @f4 0x141e08c60
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclObjectSpaceDeformerThreeBlendEntryBlock() {
}

// @f4 0x141e08c70
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclObjectSpaceDeformerTwoBlendEntryBlock() {
}

// @f4 0x141e08c80
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclObjectSpaceDeformerOneBlendEntryBlock() {
}

// @f4 0x141e08c90
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclObjectSpaceDeformerLocalBlockP() {
}

// @f4 0x141e08ca0
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclObjectSpaceDeformerLocalBlockPN() {
}

// @f4 0x141e08cb0
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclObjectSpaceDeformerLocalBlockPNT() {
}

// @f4 0x141e08cc0
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclObjectSpaceDeformerLocalBlockPNTB() {
}

// @f4 0x141e08cd0
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclObjectSpaceDeformerLocalBlockUnpackedP() {
}

// @f4 0x141e08ce0
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclObjectSpaceDeformerLocalBlockUnpackedPN() {
}

// @f4 0x141e08cf0
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclObjectSpaceDeformerLocalBlockUnpackedPNT() {
}

// @f4 0x141e08d00
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclObjectSpaceDeformerLocalBlockUnpackedPNTB() {
}

// @f4 0x141e08d10
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthclObjectSpaceDeformer() {
}

// @f4 0x141e08d20
void hclObjectSpaceDeformer_dtor();

void cleanupLoadedObjecthclObjectSpaceDeformer(void)
{
    hclObjectSpaceDeformer_dtor();
    return;
}

// @f4 0x141e08d30
namespace ns_hclObjectSpaceDeformer_operator_new {
// src: PC_PDB_2019 0x141e08d30
class hclObjectSpaceDeformer {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hclObjectSpaceDeformer::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace ns_hclObjectSpaceDeformer_operator_new

// @f4 0x141e08d40
namespace ns_hclObjectSpaceDeformer_operator_delete {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void *imp_TlsGetValue;

struct DeferredTask
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
};

struct ThreadContext
{
    uint8_t unk00[0x58];
    DeferredTask* unk58;
};

void hclObjectSpaceDeformer_operator_delete(DeferredTask* task)
{
    if (task == 0)
        return;
    void* tls = ((void* (*)(uint32_t))imp_TlsGetValue)(hkMemoryRouter_s_memoryRouter);
    ThreadContext* context = (ThreadContext*)tls;
    DeferredTask* queue = context->unk58;
    void** vtable = *(void***)queue;
    ((void (__stdcall *)(DeferredTask*, DeferredTask*, uint32_t))vtable[2])(queue, task, 0x58);
}
}   // namespace ns_hclObjectSpaceDeformer_operator_delete

// @f4 0x141e08d80
namespace ns_hclObjectSpaceDeformer_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hclObjectSpaceDeformer_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hclObjectSpaceDeformer_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x58);
    }
    return self;
}
}   // namespace ns_hclObjectSpaceDeformer_scalar_deleting_dtor

// @f4 0x142b123d0
extern unsigned char hclObjectSpaceDeformerEnums[];
extern unsigned char hclObjectSpaceDeformerClass_Members[];
extern unsigned char hclObjectSpaceDeformerClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclObjectSpaceDeformerClass()
{
    hkClass_ctor(hclObjectSpaceDeformerClass, "hclObjectSpaceDeformer", 0, 88, 0, 0, hclObjectSpaceDeformerEnums, 1, hclObjectSpaceDeformerClass_Members, 9, 0, 0, 0, 0);
}

// @f4 0x142b12440
extern unsigned char hclObjectSpaceDeformer_FourBlendEntryBlockClass_Members[];
extern unsigned char hclObjectSpaceDeformerFourBlendEntryBlockClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclObjectSpaceDeformerFourBlendEntryBlockClass()
{
    hkClass_ctor(hclObjectSpaceDeformerFourBlendEntryBlockClass, "hclObjectSpaceDeformerFourBlendEntryBlock", 0, 224, 0, 0, 0, 0, hclObjectSpaceDeformer_FourBlendEntryBlockClass_Members, 3, 0, 0, 0, 0);
}

// @f4 0x142b124a0
extern unsigned char hclObjectSpaceDeformer_LocalBlockPClass_Members[];
extern unsigned char hclObjectSpaceDeformerLocalBlockPClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclObjectSpaceDeformerLocalBlockPClass()
{
    hkClass_ctor(hclObjectSpaceDeformerLocalBlockPClass, "hclObjectSpaceDeformerLocalBlockP", 0, 128, 0, 0, 0, 0, hclObjectSpaceDeformer_LocalBlockPClass_Members, 1, 0, 0, 0, 0);
}

// @f4 0x142b12500
extern unsigned char hclObjectSpaceDeformer_LocalBlockPNClass_Members[];
extern unsigned char hclObjectSpaceDeformerLocalBlockPNClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclObjectSpaceDeformerLocalBlockPNClass()
{
    hkClass_ctor(hclObjectSpaceDeformerLocalBlockPNClass, "hclObjectSpaceDeformerLocalBlockPN", 0, 256, 0, 0, 0, 0, hclObjectSpaceDeformer_LocalBlockPNClass_Members, 2, 0, 0, 0, 0);
}

// @f4 0x142b12560
extern unsigned char hclObjectSpaceDeformer_LocalBlockPNTBClass_Members[];
extern unsigned char hclObjectSpaceDeformerLocalBlockPNTBClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclObjectSpaceDeformerLocalBlockPNTBClass()
{
    hkClass_ctor(hclObjectSpaceDeformerLocalBlockPNTBClass, "hclObjectSpaceDeformerLocalBlockPNTB", 0, 512, 0, 0, 0, 0, hclObjectSpaceDeformer_LocalBlockPNTBClass_Members, 4, 0, 0, 0, 0);
}

// @f4 0x142b125c0
extern unsigned char hclObjectSpaceDeformer_LocalBlockPNTClass_Members[];
extern unsigned char hclObjectSpaceDeformerLocalBlockPNTClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclObjectSpaceDeformerLocalBlockPNTClass()
{
    hkClass_ctor(hclObjectSpaceDeformerLocalBlockPNTClass, "hclObjectSpaceDeformerLocalBlockPNT", 0, 384, 0, 0, 0, 0, hclObjectSpaceDeformer_LocalBlockPNTClass_Members, 3, 0, 0, 0, 0);
}

// @f4 0x142b12620
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;

extern hkClass hclObjectSpaceDeformerLocalBlockUnpackedPClass;
extern const hkClassMember hclObjectSpaceDeformer_LocalBlockUnpackedPClass_Members;

hkClass* hkClass_ctor(hkClass* type, const char* name, const hkClass* parent,
    int objectSize, const hkClassInterface* interfaces, int interfaceCount,
    const hkClassEnum* enums, int enumCount, const hkClassMember* members,
    int memberCount, const void* defaults, const hkCustomAttributes* attributes,
    uint32_t flags, int version);

void init_hclObjectSpaceDeformerLocalBlockUnpackedPClass() {
    hkClass_ctor(&hclObjectSpaceDeformerLocalBlockUnpackedPClass, "hclObjectSpaceDeformerLocalBlockUnpackedP",
        0, 0x100, 0, 0, 0, 0, &hclObjectSpaceDeformer_LocalBlockUnpackedPClass_Members, 1, 0, 0, 0, 0);
}

// @f4 0x142b12680
extern unsigned char hclObjectSpaceDeformer_LocalBlockUnpackedPNClass_Members[];
extern unsigned char hclObjectSpaceDeformerLocalBlockUnpackedPNClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclObjectSpaceDeformerLocalBlockUnpackedPNClass()
{
    hkClass_ctor(hclObjectSpaceDeformerLocalBlockUnpackedPNClass, "hclObjectSpaceDeformerLocalBlockUnpackedPN", 0, 512, 0, 0, 0, 0, hclObjectSpaceDeformer_LocalBlockUnpackedPNClass_Members, 2, 0, 0, 0, 0);
}

// @f4 0x142b126e0
extern unsigned char hclObjectSpaceDeformer_LocalBlockUnpackedPNTBClass_Members[];
extern unsigned char hclObjectSpaceDeformerLocalBlockUnpackedPNTBClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclObjectSpaceDeformerLocalBlockUnpackedPNTBClass()
{
    hkClass_ctor(hclObjectSpaceDeformerLocalBlockUnpackedPNTBClass, "hclObjectSpaceDeformerLocalBlockUnpackedPNTB", 0, 1024, 0, 0, 0, 0, hclObjectSpaceDeformer_LocalBlockUnpackedPNTBClass_Members, 4, 0, 0, 0, 0);
}

// @f4 0x142b12740
extern unsigned char hclObjectSpaceDeformer_LocalBlockUnpackedPNTClass_Members[];
extern unsigned char hclObjectSpaceDeformerLocalBlockUnpackedPNTClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclObjectSpaceDeformerLocalBlockUnpackedPNTClass()
{
    hkClass_ctor(hclObjectSpaceDeformerLocalBlockUnpackedPNTClass, "hclObjectSpaceDeformerLocalBlockUnpackedPNT", 0, 768, 0, 0, 0, 0, hclObjectSpaceDeformer_LocalBlockUnpackedPNTClass_Members, 3, 0, 0, 0, 0);
}

// @f4 0x142b127a0
extern unsigned char hclObjectSpaceDeformer_OneBlendEntryBlockClass_Members[];
extern unsigned char hclObjectSpaceDeformerOneBlendEntryBlockClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclObjectSpaceDeformerOneBlendEntryBlockClass()
{
    hkClass_ctor(hclObjectSpaceDeformerOneBlendEntryBlockClass, "hclObjectSpaceDeformerOneBlendEntryBlock", 0, 64, 0, 0, 0, 0, hclObjectSpaceDeformer_OneBlendEntryBlockClass_Members, 2, 0, 0, 0, 0);
}

// @f4 0x142b12800
extern unsigned char hclObjectSpaceDeformer_ThreeBlendEntryBlockClass_Members[];
extern unsigned char hclObjectSpaceDeformerThreeBlendEntryBlockClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclObjectSpaceDeformerThreeBlendEntryBlockClass()
{
    hkClass_ctor(hclObjectSpaceDeformerThreeBlendEntryBlockClass, "hclObjectSpaceDeformerThreeBlendEntryBlock", 0, 176, 0, 0, 0, 0, hclObjectSpaceDeformer_ThreeBlendEntryBlockClass_Members, 3, 0, 0, 0, 0);
}

// @f4 0x142b12860
extern unsigned char hclObjectSpaceDeformer_TwoBlendEntryBlockClass_Members[];
extern unsigned char hclObjectSpaceDeformerTwoBlendEntryBlockClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclObjectSpaceDeformerTwoBlendEntryBlockClass()
{
    hkClass_ctor(hclObjectSpaceDeformerTwoBlendEntryBlockClass, "hclObjectSpaceDeformerTwoBlendEntryBlock", 0, 128, 0, 0, 0, 0, hclObjectSpaceDeformer_TwoBlendEntryBlockClass_Members, 3, 0, 0, 0, 0);
}
