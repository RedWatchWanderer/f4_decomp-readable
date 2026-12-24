// Functions of Havok/cloth/cloth/classes/reflections/hclBoneSpaceDeformerReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <stddef.h>

// @f4 0x141e06160
namespace ns_cleanupLoadedObjecthclBoneSpaceDeformerFourBlendEntryBlock {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclBoneSpaceDeformerFourBlendEntryBlock() {
}
}   // namespace ns_cleanupLoadedObjecthclBoneSpaceDeformerFourBlendEntryBlock

// @f4 0x141e06170
namespace ns_cleanupLoadedObjecthclBoneSpaceDeformerThreeBlendEntryBlock {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclBoneSpaceDeformerThreeBlendEntryBlock() {
}
}   // namespace ns_cleanupLoadedObjecthclBoneSpaceDeformerThreeBlendEntryBlock

// @f4 0x141e06180
namespace ns_cleanupLoadedObjecthclBoneSpaceDeformerTwoBlendEntryBlock {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclBoneSpaceDeformerTwoBlendEntryBlock() {
}
}   // namespace ns_cleanupLoadedObjecthclBoneSpaceDeformerTwoBlendEntryBlock

// @f4 0x141e06190
namespace ns_cleanupLoadedObjecthclBoneSpaceDeformerOneBlendEntryBlock {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclBoneSpaceDeformerOneBlendEntryBlock() {
}
}   // namespace ns_cleanupLoadedObjecthclBoneSpaceDeformerOneBlendEntryBlock

// @f4 0x141e061a0
namespace ns_cleanupLoadedObjecthclBoneSpaceDeformerLocalBlockP {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclBoneSpaceDeformerLocalBlockP() {
}
}   // namespace ns_cleanupLoadedObjecthclBoneSpaceDeformerLocalBlockP

// @f4 0x141e061b0
namespace ns_cleanupLoadedObjecthclBoneSpaceDeformerLocalBlockPN {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclBoneSpaceDeformerLocalBlockPN() {
}
}   // namespace ns_cleanupLoadedObjecthclBoneSpaceDeformerLocalBlockPN

// @f4 0x141e061c0
namespace ns_cleanupLoadedObjecthclBoneSpaceDeformerLocalBlockPNT {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclBoneSpaceDeformerLocalBlockPNT() {
}
}   // namespace ns_cleanupLoadedObjecthclBoneSpaceDeformerLocalBlockPNT

// @f4 0x141e061d0
namespace ns_cleanupLoadedObjecthclBoneSpaceDeformerLocalBlockPNTB {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclBoneSpaceDeformerLocalBlockPNTB() {
}
}   // namespace ns_cleanupLoadedObjecthclBoneSpaceDeformerLocalBlockPNTB

// @f4 0x141e061e0
namespace ns_cleanupLoadedObjecthclBoneSpaceDeformerLocalBlockUnpackedP {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclBoneSpaceDeformerLocalBlockUnpackedP() {
}
}   // namespace ns_cleanupLoadedObjecthclBoneSpaceDeformerLocalBlockUnpackedP

// @f4 0x141e061f0
namespace ns_cleanupLoadedObjecthclBoneSpaceDeformerLocalBlockUnpackedPN {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclBoneSpaceDeformerLocalBlockUnpackedPN() {
}
}   // namespace ns_cleanupLoadedObjecthclBoneSpaceDeformerLocalBlockUnpackedPN

// @f4 0x141e06200
namespace ns_cleanupLoadedObjecthclBoneSpaceDeformerLocalBlockUnpackedPNT {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclBoneSpaceDeformerLocalBlockUnpackedPNT() {
}
}   // namespace ns_cleanupLoadedObjecthclBoneSpaceDeformerLocalBlockUnpackedPNT

// @f4 0x141e06210
namespace ns_cleanupLoadedObjecthclBoneSpaceDeformerLocalBlockUnpackedPNTB {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclBoneSpaceDeformerLocalBlockUnpackedPNTB() {
}
}   // namespace ns_cleanupLoadedObjecthclBoneSpaceDeformerLocalBlockUnpackedPNTB

// @f4 0x141e06220
namespace ns_finishLoadedObjecthclBoneSpaceDeformer {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthclBoneSpaceDeformer() {
}
}   // namespace ns_finishLoadedObjecthclBoneSpaceDeformer

// @f4 0x141e06230
namespace ns_cleanupLoadedObjecthclBoneSpaceDeformer {
void hclBoneSpaceDeformer_dtor();

void cleanupLoadedObjecthclBoneSpaceDeformer(void)
{
    hclBoneSpaceDeformer_dtor();
    return;
}
}   // namespace ns_cleanupLoadedObjecthclBoneSpaceDeformer

// @f4 0x141e06240
namespace ns_hclBoneSpaceDeformer_operator_new {
// src: PC_PDB_2019 0x141e06240
class hclBoneSpaceDeformer {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hclBoneSpaceDeformer::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace ns_hclBoneSpaceDeformer_operator_new

// @f4 0x141e06250
namespace ns_hclBoneSpaceDeformer_operator_delete {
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

void hclBoneSpaceDeformer_operator_delete(DeferredTask* task)
{
    if (task == 0)
        return;
    void* tls = ((void* (*)(uint32_t))imp_TlsGetValue)(hkMemoryRouter_s_memoryRouter);
    ThreadContext* context = (ThreadContext*)tls;
    DeferredTask* queue = context->unk58;
    void** vtable = *(void***)queue;
    ((void (__stdcall *)(DeferredTask*, DeferredTask*, uint32_t))vtable[2])(queue, task, 0x58);
}
}   // namespace ns_hclBoneSpaceDeformer_operator_delete

// @f4 0x141e06290
namespace ns_hclBoneSpaceDeformer_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hclBoneSpaceDeformer_dtor(void* self);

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
    hclBoneSpaceDeformer_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x58);
    }
    return self;
}
}   // namespace ns_hclBoneSpaceDeformer_scalar_deleting_dtor

// @f4 0x142b10830
namespace ns_init_hclBoneSpaceDeformerClass {
extern unsigned char hclBoneSpaceDeformerEnums[];
extern unsigned char hclBoneSpaceDeformerClass_Members[];
extern unsigned char hclBoneSpaceDeformerClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclBoneSpaceDeformerClass()
{
    hkClass_ctor(hclBoneSpaceDeformerClass, "hclBoneSpaceDeformer", 0, 88, 0, 0, hclBoneSpaceDeformerEnums, 1, hclBoneSpaceDeformerClass_Members, 9, 0, 0, 0, 0);
}
}   // namespace ns_init_hclBoneSpaceDeformerClass

// @f4 0x142b108a0
namespace ns_init_hclBoneSpaceDeformerFourBlendEntryBlockClass {
extern unsigned char hclBoneSpaceDeformer_FourBlendEntryBlockClass_Members[];
extern unsigned char hclBoneSpaceDeformerFourBlendEntryBlockClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclBoneSpaceDeformerFourBlendEntryBlockClass()
{
    hkClass_ctor(hclBoneSpaceDeformerFourBlendEntryBlockClass, "hclBoneSpaceDeformerFourBlendEntryBlock", 0, 48, 0, 0, 0, 0, hclBoneSpaceDeformer_FourBlendEntryBlockClass_Members, 3, 0, 0, 0, 1);
}
}   // namespace ns_init_hclBoneSpaceDeformerFourBlendEntryBlockClass

// @f4 0x142b10910
namespace ns_init_hclBoneSpaceDeformerLocalBlockPClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;

extern hkClass hclBoneSpaceDeformerLocalBlockPClass;
extern const hkClassMember hclBoneSpaceDeformer_LocalBlockPClass_Members;

hkClass* hkClass_ctor(hkClass* type, const char* name, const hkClass* parent,
    int objectSize, const hkClassInterface* interfaces, int interfaceCount,
    const hkClassEnum* enums, int enumCount, const hkClassMember* members,
    int memberCount, const void* defaults, const hkCustomAttributes* attributes,
    uint32_t flags, int version);

void init_hclBoneSpaceDeformerLocalBlockPClass()
{
    hkClass_ctor(&hclBoneSpaceDeformerLocalBlockPClass, "hclBoneSpaceDeformerLocalBlockP",
        0, 0x100, 0, 0, 0, 0, &hclBoneSpaceDeformer_LocalBlockPClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hclBoneSpaceDeformerLocalBlockPClass

// @f4 0x142b10970
namespace ns_init_hclBoneSpaceDeformerLocalBlockPNClass {
// Static initializer of the Havok class description for hclBoneSpaceDeformer::LocalBlockPN (0x180 bytes, two
// members, no parent).

struct hkClassMember;
struct hkClassEnum;
struct hkCustomAttributes;

struct hkClass
{
	// The hkClass constructor (by placeholder until hkClass arrives).
	void hkClass_ctor(const char* a_className, const hkClass* a_parentClass, int32_t a_objectSizeInBytes,
	                   const hkClass** a_implementedInterfaces, int32_t a_numImplementedInterfaces,
	                   const hkClassEnum* a_declaredEnums, int32_t a_numDeclaredEnums,
	                   const hkClassMember* a_declaredMembers, int32_t a_numDeclaredMembers, const void* a_defaults,
	                   const hkCustomAttributes* a_attributes, uint32_t a_flags, uint32_t a_describedVersion);

	uint64_t unk00;  // 00
};

extern hkClass hclBoneSpaceDeformerLocalBlockPNClass;
extern const hkClassMember hclBoneSpaceDeformer_LocalBlockPNClass_Members[2];   // declared members

void init_hclBoneSpaceDeformerLocalBlockPNClass()
{
	hclBoneSpaceDeformerLocalBlockPNClass.hkClass_ctor("hclBoneSpaceDeformerLocalBlockPN", 0, 0x180, 0, 0, 0, 0, hclBoneSpaceDeformer_LocalBlockPNClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hclBoneSpaceDeformerLocalBlockPNClass

// @f4 0x142b109d0
namespace ns_init_hclBoneSpaceDeformerLocalBlockPNTBClass {
extern unsigned char hclBoneSpaceDeformer_LocalBlockPNTBClass_Members[];
extern unsigned char hclBoneSpaceDeformerLocalBlockPNTBClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclBoneSpaceDeformerLocalBlockPNTBClass()
{
    hkClass_ctor(hclBoneSpaceDeformerLocalBlockPNTBClass, "hclBoneSpaceDeformerLocalBlockPNTB", 0, 640, 0, 0, 0, 0, hclBoneSpaceDeformer_LocalBlockPNTBClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace ns_init_hclBoneSpaceDeformerLocalBlockPNTBClass

// @f4 0x142b10a30
namespace ns_init_hclBoneSpaceDeformerLocalBlockPNTClass {
extern unsigned char hclBoneSpaceDeformer_LocalBlockPNTClass_Members[];
extern unsigned char hclBoneSpaceDeformerLocalBlockPNTClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclBoneSpaceDeformerLocalBlockPNTClass()
{
    hkClass_ctor(hclBoneSpaceDeformerLocalBlockPNTClass, "hclBoneSpaceDeformerLocalBlockPNT", 0, 512, 0, 0, 0, 0, hclBoneSpaceDeformer_LocalBlockPNTClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hclBoneSpaceDeformerLocalBlockPNTClass

// @f4 0x142b10a90
namespace ns_init_hclBoneSpaceDeformerLocalBlockUnpackedPClass {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hclBoneSpaceDeformer_LocalBlockUnpackedPClass_Members[];
extern unsigned char hclBoneSpaceDeformerLocalBlockUnpackedPClass[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hclBoneSpaceDeformerLocalBlockUnpackedPClass()
{
    hkClass_ctor(hclBoneSpaceDeformerLocalBlockUnpackedPClass, "hclBoneSpaceDeformerLocalBlockUnpackedP", 0, 0x100,
                  0, 0, 0, 0, hclBoneSpaceDeformer_LocalBlockUnpackedPClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hclBoneSpaceDeformerLocalBlockUnpackedPClass

// @f4 0x142b10af0
namespace ns_init_hclBoneSpaceDeformerLocalBlockUnpackedPNClass {
extern unsigned char hclBoneSpaceDeformer_LocalBlockUnpackedPNClass_Members[];
extern unsigned char hclBoneSpaceDeformerLocalBlockUnpackedPNClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclBoneSpaceDeformerLocalBlockUnpackedPNClass()
{
    hkClass_ctor(hclBoneSpaceDeformerLocalBlockUnpackedPNClass, "hclBoneSpaceDeformerLocalBlockUnpackedPN", 0, 512, 0, 0, 0, 0, hclBoneSpaceDeformer_LocalBlockUnpackedPNClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hclBoneSpaceDeformerLocalBlockUnpackedPNClass

// @f4 0x142b10b50
namespace ns_init_hclBoneSpaceDeformerLocalBlockUnpackedPNTBClass {
extern unsigned char hclBoneSpaceDeformer_LocalBlockUnpackedPNTBClass_Members[];
extern unsigned char hclBoneSpaceDeformerLocalBlockUnpackedPNTBClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclBoneSpaceDeformerLocalBlockUnpackedPNTBClass()
{
    hkClass_ctor(hclBoneSpaceDeformerLocalBlockUnpackedPNTBClass, "hclBoneSpaceDeformerLocalBlockUnpackedPNTB", 0, 1024, 0, 0, 0, 0, hclBoneSpaceDeformer_LocalBlockUnpackedPNTBClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace ns_init_hclBoneSpaceDeformerLocalBlockUnpackedPNTBClass

// @f4 0x142b10bb0
namespace ns_init_hclBoneSpaceDeformerLocalBlockUnpackedPNTClass {
extern unsigned char hclBoneSpaceDeformer_LocalBlockUnpackedPNTClass_Members[];
extern unsigned char hclBoneSpaceDeformerLocalBlockUnpackedPNTClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclBoneSpaceDeformerLocalBlockUnpackedPNTClass()
{
    hkClass_ctor(hclBoneSpaceDeformerLocalBlockUnpackedPNTClass, "hclBoneSpaceDeformerLocalBlockUnpackedPNT", 0, 768, 0, 0, 0, 0, hclBoneSpaceDeformer_LocalBlockUnpackedPNTClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hclBoneSpaceDeformerLocalBlockUnpackedPNTClass

// @f4 0x142b10c10
namespace ns_init_hclBoneSpaceDeformerOneBlendEntryBlockClass {
extern unsigned char hclBoneSpaceDeformer_OneBlendEntryBlockClass_Members[];
extern unsigned char hclBoneSpaceDeformerOneBlendEntryBlockClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclBoneSpaceDeformerOneBlendEntryBlockClass()
{
    hkClass_ctor(hclBoneSpaceDeformerOneBlendEntryBlockClass, "hclBoneSpaceDeformerOneBlendEntryBlock", 0, 64, 0, 0, 0, 0, hclBoneSpaceDeformer_OneBlendEntryBlockClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hclBoneSpaceDeformerOneBlendEntryBlockClass

// @f4 0x142b10c70
namespace ns_init_hclBoneSpaceDeformerThreeBlendEntryBlockClass {
extern unsigned char hclBoneSpaceDeformer_ThreeBlendEntryBlockClass_Members[];
extern unsigned char hclBoneSpaceDeformerThreeBlendEntryBlockClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclBoneSpaceDeformerThreeBlendEntryBlockClass()
{
    hkClass_ctor(hclBoneSpaceDeformerThreeBlendEntryBlockClass, "hclBoneSpaceDeformerThreeBlendEntryBlock", 0, 48, 0, 0, 0, 0, hclBoneSpaceDeformer_ThreeBlendEntryBlockClass_Members, 3, 0, 0, 0, 1);
}
}   // namespace ns_init_hclBoneSpaceDeformerThreeBlendEntryBlockClass

// @f4 0x142b10ce0
namespace ns_init_hclBoneSpaceDeformerTwoBlendEntryBlockClass {
extern unsigned char hclBoneSpaceDeformer_TwoBlendEntryBlockClass_Members[];
extern unsigned char hclBoneSpaceDeformerTwoBlendEntryBlockClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclBoneSpaceDeformerTwoBlendEntryBlockClass()
{
    hkClass_ctor(hclBoneSpaceDeformerTwoBlendEntryBlockClass, "hclBoneSpaceDeformerTwoBlendEntryBlock", 0, 48, 0, 0, 0, 0, hclBoneSpaceDeformer_TwoBlendEntryBlockClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hclBoneSpaceDeformerTwoBlendEntryBlockClass
