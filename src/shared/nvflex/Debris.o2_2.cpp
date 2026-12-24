// Functions of shared/nvflex/Debris in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xutility>
#include <stdio.h>
#include <windows.h>
#include "BSTArray.h"
#include <new>

// @f4 0x140260050
namespace ns_lambda_dac6b0aa_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_dac6b0aa_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_2) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_dac6b0aa_operator_call

// @f4 0x1402600e0
namespace ns_lambda_21c9cc1a_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_21c9cc1a_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_21c9cc1a_operator_call

// @f4 0x140260130
namespace ns_lambda_21c9cc1a_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_21c9cc1a_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_21c9cc1a_helper_func_cdecl

// @f4 0x1402601b0
namespace ns_lambda_dd4abb8e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool lambda_dd4abb8e_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_dd4abb8e_operator_call

// @f4 0x1402601d0
namespace ns_lambda_dd4abb8e_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_dd4abb8e_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_dd4abb8e_helper_func_cdecl

// @f4 0x140260520
namespace ns_BSVisit_TraverseScenegraphAVObjects_NVFlex_CollectMeshes {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int NVFlex_CollectMeshes_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_NVFlex_CollectMeshes(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = NVFlex_CollectMeshes_operator_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_NVFlex_CollectMeshes(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_NVFlex_CollectMeshes

// @f4 0x1402605f0
namespace ns_std_Allocate_char_Debris {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

template <class Element>
Element* AllocateElements(size_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return static_cast<Element*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * sizeof(Element), 0, false));
}

template <class Element>
Element* AllocateArray(size_t count)
{
    Element* memory = 0;
    if (count)
    {
        if (count > SIZE_MAX / sizeof(Element) || !(memory = AllocateElements<Element>(count)))
            std::_Xbad_alloc();
    }
    return memory;
}

char* std_Allocate_char_Debris(size_t count)
{
    return AllocateArray<char>(count);
}
}   // namespace ns_std_Allocate_char_Debris

// @f4 0x140260650
namespace ns_std_Fgetc_char {
bool std_Fgetc_char(uint8_t* out, FILE* stream)
{
    int c = fgetc(stream);
    if (c == -1)
        return false;
    *out = (uint8_t)c;
    return true;
}
}   // namespace ns_std_Fgetc_char

// @f4 0x140260680
namespace ns_std_Fputc_char {
bool std_Fputc_char(char character, FILE* stream)
{
    return fputc(character, stream) != -1;
}
}   // namespace ns_std_Fputc_char

// @f4 0x1402606a0
namespace ns_std_Ungetc_char {
bool std_Ungetc_char(const uint8_t& character, FILE* stream)
{
    return ungetc(character, stream) != -1;
}
}   // namespace ns_std_Ungetc_char

// @f4 0x140260800
namespace ns_BSTArray_NVFlex_CreatureTemplate_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NVFlex_CreatureTemplate_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NVFlex_CreatureTemplate_BSTArrayHeapAllocator_ctor

// @f4 0x140260820
namespace ns_BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_ctor_BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase and BSTArrayBase::InitialReserve.
// src: f4decomp_symbols.json
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

namespace NVFlex {
struct DebrisTemplate;
}

// A BSTArray<NVFlex::DebrisTemplate*> on the heap allocator.  src: PC_PDB_2019 0x140260820
class Unknown {
public:
    // The copy constructor.  src: PC_PDB_2019 0x140260820
    Unknown* BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_ctor_BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator(const Unknown& aCopy);

    NVFlex::DebrisTemplate* const* begin() const
    {
        NVFlex::DebrisTemplate* const* first = nullptr;
        if (base.size) {
            first = static_cast<NVFlex::DebrisTemplate* const*>(allocator.data);
        }
        return first;
    }
    NVFlex::DebrisTemplate* const* end() const
    {
        NVFlex::DebrisTemplate* const* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<NVFlex::DebrisTemplate* const*>(allocator.data) + base.size;
        }
        return last;
    }

    void InitialReserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(NVFlex::DebrisTemplate*));
    }

    void Add(NVFlex::DebrisTemplate* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(NVFlex::DebrisTemplate*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<NVFlex::DebrisTemplate**>(allocator.data) + index) NVFlex::DebrisTemplate*(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Unknown* Unknown::BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_ctor_BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator(const Unknown& aCopy)
{
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&base);
    InitialReserve(aCopy.base.size);
    NVFlex::DebrisTemplate* const* item = aCopy.begin();
    NVFlex::DebrisTemplate* const* last = aCopy.end();
    for (; item != last; ++item) {
        Add(*item);
    }
    return this;
}
}   // namespace ns_BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_ctor_BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator

// @f4 0x140260910
namespace ns_BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_ctor_void {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_ctor_void(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_ctor_void

// @f4 0x140260930
namespace ns_BSTArray_NVFlex_ExplosionTemplate_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NVFlex_ExplosionTemplate_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NVFlex_ExplosionTemplate_BSTArrayHeapAllocator_ctor

// @f4 0x140260950
namespace ns_BSTArray_BSTriShape_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTriShape_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTriShape_BSTArrayHeapAllocator_ctor

// @f4 0x140260970
namespace ns_BSTArray_ctor_Debris {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_Debris(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_Debris

// @f4 0x1402609e0
namespace ns_std_basic_filebuf_char_std_char_traits_char_ctor {
// src: PC_PDB_2019 0x1402609e0 (declaration types; members are read and written at byte offsets)

extern uint32_t std_basic_filebuf_char_std_char_traits_char_Init_Stinit;
extern uint8_t std_basic_filebuf_char_std_char_traits_char_vftable[];
extern uint8_t* imp_0_basic_streambuf_DU_char_traits_D_std_std_IEAA_XZ;
extern uint8_t* imp_Init_basic_streambuf_DU_char_traits_D_std_std_IEAAXXZ;

uint64_t std_basic_filebuf_char_std_char_traits_char_ctor(uint64_t a0, uint64_t a1)
{
    uint64_t v0;
    uint32_t t0;
    ((void (*)())imp_0_basic_streambuf_DU_char_traits_D_std_std_IEAA_XZ)();
    *(uint8_t*)((uint8_t*)(uint8_t*)a0 + 0x88) = (uint8_t)0x0;
    *(uint64_t*)((uint8_t*)(uint8_t*)a0) = (uint64_t)std_basic_filebuf_char_std_char_traits_char_vftable;
    *(uint8_t*)((uint8_t*)(uint8_t*)a0 + 0x81) = (uint8_t)0x0;
    ((void (*)(uint64_t))imp_Init_basic_streambuf_DU_char_traits_D_std_std_IEAAXXZ)(a0);
    if ((a1 != (uint64_t)0)) {
        *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x38) = a1;
        *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x40) = a1;
        *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x18) = (a1 + (uint64_t)0x10);
        *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x20) = (a1 + (uint64_t)0x10);
        *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x50) = (a1 + (uint64_t)8);
        *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x58) = (a1 + (uint64_t)8);
        v0 = a1;
    } else {
        v0 = (uint64_t)0;
    }
    *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x90) = v0;
    t0 = std_basic_filebuf_char_std_char_traits_char_Init_Stinit;
    *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x78) = (uint64_t)0;
    *(uint32_t*)((uint8_t*)(uint8_t*)a0 + 0x84) = t0;
    return a0;
}
}   // namespace ns_std_basic_filebuf_char_std_char_traits_char_ctor

// @f4 0x140260b90
namespace ns_std_basic_string_char_std_char_traits_char_std_allocator_char_ctor_char {
struct StrRep {
    union { char buf[16]; char* ptr; };
    uint64_t size;
    uint64_t cap;
};

void std_basic_string_char_std_char_traits_char_std_allocator_char_assign_char_u_int64(void* self, const char* s, uint64_t n);

StrRep* std_basic_string_char_std_char_traits_char_std_allocator_char_ctor_char(StrRep* self, const char* s)
{
    self->cap = 15;
    self->size = 0;
    self->buf[0] = 0;
    uint64_t n;
    if (!*s) n = 0; else n = strlen(s);
    std_basic_string_char_std_char_traits_char_std_allocator_char_assign_char_u_int64(self, s, n);
    return self;
}
}   // namespace ns_std_basic_string_char_std_char_traits_char_std_allocator_char_ctor_char

// @f4 0x140260bf0
namespace ns_std_basic_string_char_std_char_traits_char_std_allocator_char_ctor_u_int64_char {
struct Object
{
	volatile unsigned char u0;
	char pad01[0xf];
	volatile unsigned __int64 u10;
	volatile unsigned __int64 u18;
};
void std_basic_string_char_std_char_traits_char_std_allocator_char_assign_u_int64_char(Object* apThis);

Object* std_basic_string_char_std_char_traits_char_std_allocator_char_ctor_u_int64_char(Object* apThis)
{
	apThis->u18 = 0xf;
	apThis->u10 = 0;
	apThis->u0 = 0;
	std_basic_string_char_std_char_traits_char_std_allocator_char_assign_u_int64_char(apThis);
	return apThis;
}
}   // namespace ns_std_basic_string_char_std_char_traits_char_std_allocator_char_ctor_u_int64_char

// @f4 0x140260c50
namespace ns_NVFlex_CollectMeshes_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* NVFlex_CollectMeshes_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_NVFlex_CollectMeshes_ctor

// @f4 0x140260cc0
namespace ns_std_basic_ostream_Sentry_base_ctor {
// src: PC_PDB_2019 0x140260cc0 (declaration types; members are read and written at byte offsets)

extern uint8_t* imp_rdbuf_basic_ios_DU_char_traits_D_std_std_QEBAPEAV_basic_streambuf_DU_char_traits_D_std_2_XZ;

uint64_t std_basic_ostream_Sentry_base_ctor(uint8_t* a0, uint8_t* a1)
{
    uint64_t t0;
    int32_t t1;
    uint64_t r2;
    uint64_t t3;
    uint64_t t4;
    int32_t t5;
    uint64_t r6;
    *(uint64_t*)(a0) = (uint64_t)a1;
    t0 = *(uint64_t*)(a1);
    t1 = *(int32_t*)((uint8_t*)(uint8_t*)t0 + 0x4);
    r2 = ((uint64_t (*)(uint64_t))imp_rdbuf_basic_ios_DU_char_traits_D_std_std_QEBAPEAV_basic_streambuf_DU_char_traits_D_std_2_XZ)(((uint64_t)(int64_t)t1 + (uint64_t)a1));
    if ((r2 != (uint64_t)0)) {
        t3 = *(uint64_t*)(a0);
        t4 = *(uint64_t*)((uint8_t*)(uint8_t*)t3);
        t5 = *(int32_t*)((uint8_t*)(uint8_t*)t4 + 0x4);
        r6 = ((uint64_t (*)(uint64_t, uint64_t))imp_rdbuf_basic_ios_DU_char_traits_D_std_std_QEBAPEAV_basic_streambuf_DU_char_traits_D_std_2_XZ)(((uint64_t)(int64_t)t5 + t3), t3);
        ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)r6) + 0x8))(r6);
    }
    return (uint64_t)a0;
}
}   // namespace ns_std_basic_ostream_Sentry_base_ctor

// @f4 0x140260d30
namespace ns_std_basic_ostream_sentry_ctor {
struct StreamBuf {
    virtual void unk00();
    virtual void unk08();
};

struct VTable {
    uint32_t unk00;
    int32_t unk04;
};

struct Stream {
    VTable* vtable;
};

struct Result {
    Stream* stream;
    uint8_t good;
};

extern StreamBuf* (*imp_rdbuf_basic_ios_DU_char_traits_D_std_std_QEBAPEAV_basic_streambuf_DU_char_traits_D_std_2_XZ)(void* stream);
extern bool (*imp_good_ios_base_std_QEBA_NXZ)(void* stream);
extern void* (*imp_tie_basic_ios_DU_char_traits_D_std_std_QEBAPEAV_basic_ostream_DU_char_traits_D_std_2_XZ)(void* stream);
extern void* (*imp_flush_basic_ostream_DU_char_traits_D_std_std_QEAAAEAV12_XZ)(void* stream);

static inline void* getIos(Stream* stream)
{
    return reinterpret_cast<char*>(stream) + stream->vtable->unk04;
}

Result* std_basic_ostream_sentry_ctor(Result* out, Stream* stream)
{
    out->stream = stream;

    if (imp_rdbuf_basic_ios_DU_char_traits_D_std_std_QEBAPEAV_basic_streambuf_DU_char_traits_D_std_2_XZ(getIos(stream)))
        imp_rdbuf_basic_ios_DU_char_traits_D_std_std_QEBAPEAV_basic_streambuf_DU_char_traits_D_std_2_XZ(getIos(out->stream))->unk08();

    if (imp_good_ios_base_std_QEBA_NXZ(getIos(stream))) {
        if (imp_tie_basic_ios_DU_char_traits_D_std_std_QEBAPEAV_basic_ostream_DU_char_traits_D_std_2_XZ(getIos(stream)))
            imp_flush_basic_ostream_DU_char_traits_D_std_std_QEAAAEAV12_XZ(imp_tie_basic_ios_DU_char_traits_D_std_std_QEBAPEAV_basic_ostream_DU_char_traits_D_std_2_XZ(getIos(stream)));
    }

    out->good = imp_good_ios_base_std_QEBA_NXZ(getIos(stream));
    return out;
}
}   // namespace ns_std_basic_ostream_sentry_ctor

// @f4 0x140260de0
namespace ns_BSTArray_NVFlex_CreatureTemplate_BSTArrayHeapAllocator_dtor {
struct NVFlex_CreatureTemplate;  // NVFlex::CreatureTemplate
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<NVFlex::CreatureTemplate*, BSTArrayHeapAllocator>
struct NVFlex_CreatureTemplatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_NVFlex_CreatureTemplate_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NVFlex_CreatureTemplatePtrArray::BSTArray_NVFlex_CreatureTemplate_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_NVFlex_CreatureTemplate_BSTArrayHeapAllocator_dtor

// @f4 0x140260e20
namespace ns_BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_dtor {
struct NVFlex_DebrisTemplate;  // NVFlex::DebrisTemplate
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<NVFlex::DebrisTemplate*, BSTArrayHeapAllocator>
struct NVFlex_DebrisTemplatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NVFlex_DebrisTemplatePtrArray::BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_dtor

// @f4 0x140260e60
namespace ns_BSTArray_NVFlex_ExplosionTemplate_BSTArrayHeapAllocator_dtor {
struct NVFlex_ExplosionTemplate;  // NVFlex::ExplosionTemplate
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<NVFlex::ExplosionTemplate*, BSTArrayHeapAllocator>
struct NVFlex_ExplosionTemplatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_NVFlex_ExplosionTemplate_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NVFlex_ExplosionTemplatePtrArray::BSTArray_NVFlex_ExplosionTemplate_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_NVFlex_ExplosionTemplate_BSTArrayHeapAllocator_dtor

// @f4 0x140260ea0
namespace ns_BSTArray_BSTriShape_BSTArrayHeapAllocator_dtor {
struct BSTriShape;  // BSTriShape
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTriShape*, BSTArrayHeapAllocator>
struct BSTriShapePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTriShape_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTriShapePtrArray::BSTArray_BSTriShape_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTriShape_BSTArrayHeapAllocator_dtor

// @f4 0x140260ee0
namespace ns_BSTArray_dtor_Debris {
// One BSTArray as laid out in memory: the heap block, then the element count.
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys an array whose elements are themselves arrays.
void BSTArray_dtor_Debris(ArrayStorage* array)
{
    ArrayStorage* items = static_cast<ArrayStorage*>(array->allocator.data);
    if (items) {
        uint32_t count = array->base.size;
        for (uint32_t i = 0; i < count; ++i) {
            ArrayStorage* item = &items[i];
            if (item->allocator.data) {
                item->allocator.Deallocate();
                item->base.size = 0;
            }
            BSTArrayBase_dtor(&item->base);
            BSTArrayHeapAllocator_dtor(&item->allocator);
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}
}   // namespace ns_BSTArray_dtor_Debris

// @f4 0x140260f80
namespace ns_std_basic_filebuf_char_std_char_traits_char_dtor {
extern "C" {
    extern uint8_t std_basic_filebuf_char_std_char_traits_char_vftable;
    extern char* (*imp_eback_basic_streambuf_DU_char_traits_D_std_std_IEBAPEADXZ)(void* obj);
    extern void (*imp_setg_basic_streambuf_DU_char_traits_D_std_std_IEAAXPEAD00_Z)(void* obj, char* first, char* second, char* third);
    extern void (*imp_1_basic_streambuf_DU_char_traits_D_std_std_UEAA_XZ)(void* obj);
}

struct FileBuf
{
    void* vptr;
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
    char* getStart;
    char* getEnd;
    void* unk78;
    char unk80;
    char unk81;
    char unk82;
    char unk83;
    char unk84;
    char unk85;
    char unk86;
    char unk87;
    bool flag88;
    uint8_t unk89;
    uint8_t unk8a;
    uint8_t unk8b;
    uint8_t unk8c;
    uint8_t unk8d;
    uint8_t unk8e;
    uint8_t unk8f;
    void* field90;
};

void std_basic_filebuf_char_std_char_traits_char_close(void* obj);

void std_basic_filebuf_char_std_char_traits_char_dtor(FileBuf* obj)
{
    bool hasField = obj->field90 != 0;
    obj->vptr = &std_basic_filebuf_char_std_char_traits_char_vftable;
    if (hasField)
    {
        char* current = imp_eback_basic_streambuf_DU_char_traits_D_std_std_IEBAPEADXZ(obj);
        if (current == &obj->unk80)
        {
            imp_setg_basic_streambuf_DU_char_traits_D_std_std_IEAAXPEAD00_Z(obj, obj->getStart, obj->getEnd, obj->getEnd);
        }
    }
    if (obj->flag88)
    {
        std_basic_filebuf_char_std_char_traits_char_close(obj);
    }
    imp_1_basic_streambuf_DU_char_traits_D_std_std_UEAA_XZ(obj);
}
}   // namespace ns_std_basic_filebuf_char_std_char_traits_char_dtor

// @f4 0x140260ff0
namespace ns_std_basic_ofstream_char_std_char_traits_char_dtor {
typedef __int64 (*Callback)(__int64, __int64, int);
typedef void (*Callback2)(__int64, __int64, __int64, __int64);
typedef void (*Callback3)(__int64);
extern __int64 imp_1_basic_streambuf_DU_char_traits_D_std_std_UEAA_XZ;
extern __int64 imp_eback_basic_streambuf_DU_char_traits_D_std_std_IEBAPEADXZ;
extern __int64 imp_setg_basic_streambuf_DU_char_traits_D_std_std_IEAAXPEAD00_Z;
extern __int64 imp_1_basic_ostream_DU_char_traits_D_std_std_UEAA_XZ;
extern unsigned char std_basic_filebuf_char_std_char_traits_char_vftable[];
extern unsigned char std_basic_ofstream_char_std_char_traits_char_vftable[];
void std_basic_filebuf_char_std_char_traits_char_close(__int64);

void std_basic_ofstream_char_std_char_traits_char_dtor(__int64 obj)
{
    __int64 value2;
    __int64 ptr = *(__int64*)((char*)obj - 0xa8);
    __int64 ptr2 = obj + -160;
    *(__int64*)((char*)(__int64)*(int*)((char*)ptr + 4) + obj - 168) = (__int64)std_basic_ofstream_char_std_char_traits_char_vftable;
    __int64 ptr3 = *(int*)((char*)*(__int64*)((char*)obj - 0xa8) + 4);
    unsigned int value = (unsigned int)ptr3 + -168;
    *(int*)((char*)ptr3 + obj - 172) = value;
    *(__int64*)ptr2 = (__int64)std_basic_filebuf_char_std_char_traits_char_vftable;
    if (*(__int64*)((char*)ptr2 + 0x90) != 0) {
        if (((Callback)imp_eback_basic_streambuf_DU_char_traits_D_std_std_IEBAPEADXZ)(ptr2, ptr3, (int)value) == ptr2 + 128) {
            value2 = *(__int64*)((char*)ptr2 + 0x70);
            ((Callback2)imp_setg_basic_streambuf_DU_char_traits_D_std_std_IEAAXPEAD00_Z)(ptr2, *(__int64*)((char*)ptr2 + 0x68), value2, value2);
        }
    }
    if (*(unsigned char*)((char*)ptr2 + 0x88) != 0) {
        std_basic_filebuf_char_std_char_traits_char_close(ptr2);
    }
    ((Callback3)imp_1_basic_streambuf_DU_char_traits_D_std_std_UEAA_XZ)(ptr2);
    ((Callback3)imp_1_basic_ostream_DU_char_traits_D_std_std_UEAA_XZ)(obj + -152);
}
}   // namespace ns_std_basic_ofstream_char_std_char_traits_char_dtor
