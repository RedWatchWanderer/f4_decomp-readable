// Functions of shared/nvflex/Debris in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <string.h>

// @f4 0x1402610b0
namespace ns_NVFlex_CollectMeshes_dtor {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void NVFlex_CollectMeshes_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_NVFlex_CollectMeshes_dtor

// @f4 0x140261110
namespace ns_std_basic_ostream_Sentry_base_dtor {
namespace std
{
    template<class Char>
    struct char_traits;

    template<class Char, class Traits>
    class basic_streambuf
    {
    public:
        virtual ~basic_streambuf();
        virtual void _Lock();
        virtual void _Unlock();
    };

    template<class Char, class Traits>
    class basic_ios
    {
    public:
        __declspec(dllimport) basic_streambuf<Char, Traits>* rdbuf() const;
    };

    template<class Char, class Traits>
    class basic_ostream : virtual public basic_ios<Char, Traits> {};
}

typedef std::basic_ostream<char, std::char_traits<char> > OutputStream;

struct StreamBufferLock
{
    OutputStream* stream;

    void std_basic_ostream_Sentry_base_dtor();
};

void StreamBufferLock::std_basic_ostream_Sentry_base_dtor()
{
    if (stream->rdbuf())
        stream->rdbuf()->_Unlock();
}
}   // namespace ns_std_basic_ostream_Sentry_base_dtor

// @f4 0x140261170
namespace ns_std_locale_dtor {
struct ObjectB;

struct ObjectA
{
    virtual void unknown000();
    virtual void unknown008();
    virtual ObjectB* unknown010();
};

struct ObjectB
{
    virtual void unknown000(int value);
};

void std_locale_dtor(ObjectA** objectPtr)
{
    ObjectA* object = *objectPtr;
    if (object != NULL)
    {
        ObjectB* result = object->unknown010();
        if (result != NULL)
            result->unknown000(1);
    }
}
}   // namespace ns_std_locale_dtor

// @f4 0x1402611a0
namespace ns_std_basic_ostream_sentry_dtor {
struct BasicOstreamVtable
{
    uint8_t pad00[4];
    int32_t offset04;
};

struct BasicOstream
{
    BasicOstreamVtable* vtable;
};

struct BasicStreambuf;
struct BasicStreambufVtable
{
    uint8_t pad00[0x10];
    void (*Unknown10)(BasicStreambuf*);
};

struct BasicStreambuf
{
    BasicStreambufVtable* vtable;
};

extern "C" __declspec(dllimport) void imp_Osfx_basic_ostream_DU_char_traits_D_std_std_QEAAXXZ(void* stream);
extern "C" __declspec(dllimport) BasicStreambuf* imp_rdbuf_basic_ios_DU_char_traits_D_std_std_QEBAPEAV_basic_streambuf_DU_char_traits_D_std_2_XZ(const void* ios);

// src: PC_PDB_2019 0x1402611a0
void std_basic_ostream_sentry_dtor(void* self)
{
    imp_Osfx_basic_ostream_DU_char_traits_D_std_std_QEAAXXZ(*(void**)self);
    BasicOstreamVtable* vtable = (*(BasicOstream**)self)->vtable;
    BasicOstream* ios = (BasicOstream*)((uint8_t*)(*(BasicOstream**)self) + vtable->offset04);
    BasicStreambuf* streambuf = imp_rdbuf_basic_ios_DU_char_traits_D_std_std_QEBAPEAV_basic_streambuf_DU_char_traits_D_std_2_XZ(ios);
    if (streambuf)
    {
        vtable = (*(BasicOstream**)self)->vtable;
        ios = (BasicOstream*)((uint8_t*)(*(BasicOstream**)self) + vtable->offset04);
        streambuf = imp_rdbuf_basic_ios_DU_char_traits_D_std_std_QEBAPEAV_basic_streambuf_DU_char_traits_D_std_2_XZ(ios);
        BasicStreambufVtable* streambufVtable = streambuf->vtable;
        streambufVtable->Unknown10(streambuf);
    }
}
}   // namespace ns_std_basic_ostream_sentry_dtor

// @f4 0x140261300
namespace ns_NVFlex_CollectMeshes_operator_call {
class Source
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9();
    virtual void* Clone();      // 0x50
};

class PointerArray : public BSTArrayHeapAllocator
{
public:
    uint32_t NVFlex_CollectMeshes_operator_call(Source* source);

    BSTArrayBase base;      // 0x10
    void** items() { return (void**)data; }
};

uint32_t PointerArray::NVFlex_CollectMeshes_operator_call(Source* source)
{
    void* clone = source->Clone();
    if (clone)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t capacity = this->capacity;
        uint32_t index = base.AddUninitialized(functor, capacity, 8);
        if (index != 0xffffffff)
        {
            void** item = items() + index;
            if (item)
                *item = clone;
        }
    }
    return 0;
}
}   // namespace ns_NVFlex_CollectMeshes_operator_call

// @f4 0x140261380
namespace ns_std_basic_ofstream_char_std_char_traits_char_vbase_destructor {
// The stream base this object embeds at +0xa8.  src: CRT (iostream)
namespace std {

template<class _Elem>
struct char_traits;

class ios_base {
};

template<class _Elem, class _Traits>
class basic_ios : public ios_base {
public:
    __declspec(dllimport) virtual ~basic_ios();
};

}

// The object being torn down; its stream base lives at +0xa8.
struct Self
{
    unsigned char padA8[0xa8];
    std::basic_ios<char, std::char_traits<char> > ios;   // 0xa8
};

extern "C" void std_basic_ofstream_char_std_char_traits_char_dtor(void* sub);

// Tears down the embedded stream base.
extern "C" void std_basic_ofstream_char_std_char_traits_char_vbase_destructor(Self* self)
{
    std_basic_ofstream_char_std_char_traits_char_dtor(&self->ios);
    self->ios.std::basic_ios<char, std::char_traits<char> >::~basic_ios();
}
}   // namespace ns_std_basic_ofstream_char_std_char_traits_char_vbase_destructor

// @f4 0x1402613a4
namespace ns_std_basic_ofstream_char_std_char_traits_char_vector_deleting_dtor {
void std_basic_ofstream_char_std_char_traits_char_scalar_deleting_dtor(void* p);

void std_basic_ofstream_char_std_char_traits_char_vector_deleting_dtor(void* p)
{
    int offset = *(int*)((uint8_t*)p - 4);
    std_basic_ofstream_char_std_char_traits_char_scalar_deleting_dtor((uint8_t*)p - offset);
}
}   // namespace ns_std_basic_ofstream_char_std_char_traits_char_vector_deleting_dtor

// @f4 0x1402613b0
namespace ns_BSTArray_scalar_deleting_dtor_Debris {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_scalar_deleting_dtor_Debris(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTArray_scalar_deleting_dtor_Debris

// @f4 0x140261430
namespace ns_std_basic_filebuf_char_std_char_traits_char_scalar_deleting_dtor {
// src: PC_PDB_2019 0x140261430
// std::basic_filebuf<char,std::char_traits<char> >::`scalar deleting destructor'

extern "C" {
extern unsigned int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern void* const PTR_142c17608;  // __imp_?eback@?$basic_streambuf@...@std@@IEBAPEADXZ
extern void* const PTR_142c17628;  // __imp_?setg@?$basic_streambuf@...@std@@IEAAXPEAD00@Z
extern void* const PTR_142c175e8;  // __imp_??1?$basic_streambuf@...@std@@UEAA@XZ
}

void std_basic_filebuf_char_std_char_traits_char_close(void* self);                      // std::basic_filebuf<...>::close
void MemoryManager_UpdateInitState(char* mgr, unsigned int* state);  // MemoryManager::UpdateInitState
void MemoryManager_Deallocate(char* mgr, void* p, bool align);  // MemoryManager::Deallocate

extern "C" char std_basic_filebuf_char_std_char_traits_char_vftable[];  // ??_7?$basic_filebuf@DU?$char_traits@D@std@@@std@@6B@

struct BasicFilebuf
{
    void* vftable;     // 0x00
    char pad1[0x60];   // 0x08..0x67
    char* _Set_eback;  // 0x68
    char* _Set_egptr;  // 0x70
    char pad2[0x10];   // 0x78..0x87
    bool _Closef;      // 0x88
    char pad3[7];      // 0x89..0x8f
    void* _Myfile;     // 0x90
    ~BasicFilebuf() {}
    void operator delete(void* p)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, p, false);
    }
};

void* std_basic_filebuf_char_std_char_traits_char_scalar_deleting_dtor(void* p, unsigned int flags)
{
    BasicFilebuf* self = (BasicFilebuf*)p;
    self->vftable = std_basic_filebuf_char_std_char_traits_char_vftable;
    if (self->_Myfile != 0)
    {
        char* eback = ((char* (__stdcall*)(void*))PTR_142c17608)(self);
        if (eback == (char*)self + 0x80)
            ((void (__stdcall*)(void*, char*, char*, char*))PTR_142c17628)(self, self->_Set_eback, self->_Set_egptr, self->_Set_egptr);
    }
    if (self->_Closef)
        std_basic_filebuf_char_std_char_traits_char_close(self);
    ((void (__stdcall*)(void*))PTR_142c175e8)(self);
    if (flags & 1)
        delete self;
    return p;
}
}   // namespace ns_std_basic_filebuf_char_std_char_traits_char_scalar_deleting_dtor

// @f4 0x1402614e0
namespace ns_std_basic_ofstream_char_std_char_traits_char_scalar_deleting_dtor {
// src: PC_PDB_2019 0x1402614e0
// std::basic_ofstream<char,std::char_traits<char> >::`scalar deleting destructor'

extern "C" {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void std_basic_ofstream_char_std_char_traits_char_dtor(void*);
// __imp_??1?$basic_ios@DU?$char_traits@D@std@@@std@@UEAA@XZ at 0x142c17650
extern void* const PTR;
}
void MemoryManager_UpdateInitState(char*, int*);

typedef struct {
    void Deallocate(void*, bool);
} MemoryManager;

void* __stdcall std_basic_ofstream_char_std_char_traits_char_scalar_deleting_dtor(void* self, unsigned int flags)
{
    char* base = (char*)self - 0xa8;
    std_basic_ofstream_char_std_char_traits_char_dtor(base + 0xa8);
    ((void (__stdcall*)(void*))PTR)(base + 0xa8);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(base, false);
    }
    return base;
}
}   // namespace ns_std_basic_ofstream_char_std_char_traits_char_scalar_deleting_dtor

// @f4 0x140261560
namespace ns_std_Generic_error_category_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_error_category_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Generic_error_category_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_error_category_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_std_Generic_error_category_scalar_deleting_dtor

// @f4 0x1402615b0
namespace ns_std_Iostream_error_category_scalar_deleting_dtor {
struct MemoryManager;

struct ErrorCategory
{
    const void* const* vtable;
};

extern const void* const std_error_category_vftable[];
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

ErrorCategory* std_Iostream_error_category_scalar_deleting_dtor(ErrorCategory* category, uint32_t deletionFlags)
{
    category->vtable = std_error_category_vftable;
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, category, false);
    }
    return category;
}
}   // namespace ns_std_Iostream_error_category_scalar_deleting_dtor

// @f4 0x140261600
namespace ns_std_error_category_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_error_category_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_error_category_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_error_category_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_std_error_category_scalar_deleting_dtor

// @f4 0x140261650
namespace ns_BSTArray_NVFlex_CreatureTemplate_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_NVFlex_CreatureTemplate_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_NVFlex_CreatureTemplate_BSTArrayHeapAllocator_Add

// @f4 0x1402616b0
namespace ns_BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_Add {
struct NVFlex_DebrisTemplate;  // NVFlex::DebrisTemplate

// BSTArray<NVFlex::DebrisTemplate*, BSTArrayHeapAllocator>
struct NVFlex_DebrisTemplatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_Add(NVFlex_DebrisTemplate* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t NVFlex_DebrisTemplatePtrArray::BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_Add(NVFlex_DebrisTemplate* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(NVFlex_DebrisTemplate*));
    if (index != (uint32_t)-1) {
        new (&static_cast<NVFlex_DebrisTemplate**>(data)[index]) NVFlex_DebrisTemplate*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_Add

// @f4 0x140261710
namespace ns_BSTArray_NVFlex_ExplosionTemplate_BSTArrayHeapAllocator_Add {
struct NVFlex_ExplosionTemplate;  // NVFlex::ExplosionTemplate

// BSTArray<NVFlex::ExplosionTemplate*, BSTArrayHeapAllocator>
struct NVFlex_ExplosionTemplatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_NVFlex_ExplosionTemplate_BSTArrayHeapAllocator_Add(NVFlex_ExplosionTemplate* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t NVFlex_ExplosionTemplatePtrArray::BSTArray_NVFlex_ExplosionTemplate_BSTArrayHeapAllocator_Add(NVFlex_ExplosionTemplate* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(NVFlex_ExplosionTemplate*));
    if (index != (uint32_t)-1) {
        new (&static_cast<NVFlex_ExplosionTemplate**>(data)[index]) NVFlex_ExplosionTemplate*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_NVFlex_ExplosionTemplate_BSTArrayHeapAllocator_Add

// @f4 0x140261770
namespace ns_BSTArray_BSTriShape_BSTArrayHeapAllocator_Add {
struct BSTriShape;  // BSTriShape

// BSTArray<BSTriShape*, BSTArrayHeapAllocator>
struct BSTriShapePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTriShape_BSTArrayHeapAllocator_Add(BSTriShape* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTriShapePtrArray::BSTArray_BSTriShape_BSTArrayHeapAllocator_Add(BSTriShape* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTriShape*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTriShape**>(data)[index]) BSTriShape*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTriShape_BSTArrayHeapAllocator_Add

// @f4 0x1402617d0
namespace ns_BSTArray_Add_BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator {
struct ArrayItem
{
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct ItemContainer
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase base;
};

struct Functor
{
    void** unk00;
    BSTArrayHeapAllocator* unk08;
};

extern void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[4];
extern void* BSTArrayBase_IAllocatorFunctor_vftable[4];

void BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_ctor_BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator(ArrayItem* item, void* source, uint64_t wordIndex);

uint32_t BSTArray_Add_BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator(ItemContainer* array, void* source)
{
    const uint32_t capacity = array->storage.capacity;
    Functor functor;
    functor.unk00 = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.unk08 = &array->storage;
    const uint32_t index = array->base.AddUninitialized(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor), capacity, 0x18);
    functor.unk00 = BSTArrayBase_IAllocatorFunctor_vftable;
    const uint64_t wordIndex = static_cast<uint64_t>(index) * 3;
    ArrayItem* item = reinterpret_cast<ArrayItem*>(static_cast<uint64_t*>(array->storage.data) + wordIndex);
    if (item)
        BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_ctor_BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator(item, source, wordIndex);
    return index;
}
}   // namespace ns_BSTArray_Add_BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator

// @f4 0x140261850
namespace ns_BSTArray_NiPoint3_BSTArrayHeapAllocator_Add_Debris {
// NiPoint3
struct NiPoint3 {
    NiPoint3(const NiPoint3& other)
    {
        value0 = other.value0;
        value1 = other.value1;
        value2 = other.value2;
    }

    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
};

// BSTArray<NiPoint3, BSTArrayHeapAllocator>
struct NiPoint3Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(NiPoint3&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t NiPoint3Array::Add(NiPoint3&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPoint3));
    new (&static_cast<NiPoint3*>(data)[index]) NiPoint3(static_cast<NiPoint3&&>(item));
    return index;
}
}   // namespace ns_BSTArray_NiPoint3_BSTArrayHeapAllocator_Add_Debris

// @f4 0x1402618c0
namespace ns_BSTArray_NVFlex_CreatureTemplate_BSTArrayHeapAllocator_AddUninitialized {
struct NVFlex_CreatureTemplate;  // NVFlex::CreatureTemplate

// BSTArray<NVFlex::CreatureTemplate*, BSTArrayHeapAllocator>
struct NVFlex_CreatureTemplatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NVFlex_CreatureTemplatePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NVFlex_CreatureTemplate*));
}
}   // namespace ns_BSTArray_NVFlex_CreatureTemplate_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140261900
namespace ns_BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_AddUninitialized {
struct NVFlex_DebrisTemplate;  // NVFlex::DebrisTemplate

// BSTArray<NVFlex::DebrisTemplate*, BSTArrayHeapAllocator>
struct NVFlex_DebrisTemplatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NVFlex_DebrisTemplatePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NVFlex_DebrisTemplate*));
}
}   // namespace ns_BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140261940
namespace ns_BSTArray_NVFlex_ExplosionTemplate_BSTArrayHeapAllocator_AddUninitialized {
struct NVFlex_ExplosionTemplate;  // NVFlex::ExplosionTemplate

// BSTArray<NVFlex::ExplosionTemplate*, BSTArrayHeapAllocator>
struct NVFlex_ExplosionTemplatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NVFlex_ExplosionTemplatePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NVFlex_ExplosionTemplate*));
}
}   // namespace ns_BSTArray_NVFlex_ExplosionTemplate_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140261980
namespace ns_BSTArray_BSTriShape_BSTArrayHeapAllocator_AddUninitialized {
struct BSTriShape;  // BSTriShape

// BSTArray<BSTriShape*, BSTArrayHeapAllocator>
struct BSTriShapePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTriShapePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTriShape*));
}
}   // namespace ns_BSTArray_BSTriShape_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1402619c0
namespace ns_BSTArray_AddUninitialized_Debris {
struct BSTArrayNVFlex_DebrisTemplateBSTArrayHeapAllocator;  // BSTArray<NVFlex::DebrisTemplate*,BSTArrayHeapAllocator>

// BSTArray<BSTArray<NVFlex::DebrisTemplate*,BSTArrayHeapAllocator>, BSTArrayHeapAllocator>
struct BSTArrayNVFlex_DebrisTemplateBSTArrayHeapAllocatorArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArrayNVFlex_DebrisTemplateBSTArrayHeapAllocatorArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(BSTArray<NVFlex::DebrisTemplate*,BSTArrayHeapAllocator>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_Debris

// @f4 0x140261a00
namespace ns_BSTArray_NiPoint3_BSTArrayHeapAllocator_AddUninitialized {
struct NiPoint3;  // NiPoint3

// BSTArray<NiPoint3, BSTArrayHeapAllocator>
struct NiPoint3Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPoint3Array::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(NiPoint3) */);
}
}   // namespace ns_BSTArray_NiPoint3_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140261a40
namespace ns_BSGeometry_CalculateVertexAttributeStreamExt {
// src: tests corresponding flags in two groups whose starting bits are 44 and 54.
int ArePairedFlagsEqual(uint64_t flags, unsigned int index)
{
    uint64_t mask = (uint64_t(1) << (44 + index)) |
                    (uint64_t(1) << (54 + index));
    uint64_t selected = flags & mask;
    return selected == mask || selected == 0;
}
}   // namespace ns_BSGeometry_CalculateVertexAttributeStreamExt

// @f4 0x140261a80
namespace ns_BSTArray_NVFlex_CreatureTemplate_BSTArrayHeapAllocator_Clear {
struct NVFlex_CreatureTemplate;  // NVFlex::CreatureTemplate

// BSTArray<NVFlex::CreatureTemplate*, BSTArrayHeapAllocator>
struct NVFlex_CreatureTemplatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NVFlex_CreatureTemplatePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NVFlex_CreatureTemplate_BSTArrayHeapAllocator_Clear

// @f4 0x140261ab0
namespace ns_BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_Clear {
struct NVFlex_DebrisTemplate;  // NVFlex::DebrisTemplate

// BSTArray<NVFlex::DebrisTemplate*, BSTArrayHeapAllocator>
struct NVFlex_DebrisTemplatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NVFlex_DebrisTemplatePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_Clear

// @f4 0x140261ae0
namespace ns_BSTArray_NVFlex_ExplosionTemplate_BSTArrayHeapAllocator_Clear {
struct NVFlex_ExplosionTemplate;  // NVFlex::ExplosionTemplate

// BSTArray<NVFlex::ExplosionTemplate*, BSTArrayHeapAllocator>
struct NVFlex_ExplosionTemplatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NVFlex_ExplosionTemplatePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NVFlex_ExplosionTemplate_BSTArrayHeapAllocator_Clear

// @f4 0x140261b10
namespace ns_BSTArray_BSTriShape_BSTArrayHeapAllocator_Clear {
struct BSTriShape;  // BSTriShape

// BSTArray<BSTriShape*, BSTArrayHeapAllocator>
struct BSTriShapePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTriShapePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTriShape_BSTArrayHeapAllocator_Clear

// @f4 0x140261b40
namespace ns_BSTArray_Clear_Debris {
// BSTArray element/allocator helpers arrive as placeholders until the template lands.
void BSTArrayBase_dtor(void* p);
void BSTArrayHeapAllocator_dtor(void* p);

// A dynamic array node: its allocator lives at offset 0 and the element count at 0x10.
struct ArrayNode {
    BSTArrayHeapAllocator alloc;
    uint32_t size;
};

// Clears the owned nodes, optionally releasing the outer node's own block.
void BSTArray_Clear_Debris(ArrayNode* self, bool freeSelf)
{
    ArrayNode* p = (ArrayNode*)self->alloc.data;
    if (p) {
        uint32_t n = self->size;
        if (n) {
            size_t i = n;
            do {
                if (p->alloc.data) {
                    p->alloc.Deallocate();
                    p->size = 0;
                }
                BSTArrayBase_dtor(&p->size);
                BSTArrayHeapAllocator_dtor(p);
                p = (ArrayNode*)((char*)p + sizeof(ArrayNode));
                --i;
            } while (i);
        }
        if (freeSelf)
            self->alloc.Deallocate();
        self->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_Debris

// @f4 0x140261bd0
namespace ns_BSTArray_NVFlex_CreatureTemplate_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_NVFlex_CreatureTemplate_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_NVFlex_CreatureTemplate_BSTArrayHeapAllocator_DestructItems

// @f4 0x140261be0
namespace ns_BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_DestructItems

// @f4 0x140261bf0
namespace ns_BSTArray_NVFlex_ExplosionTemplate_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_NVFlex_ExplosionTemplate_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_NVFlex_ExplosionTemplate_BSTArrayHeapAllocator_DestructItems

// @f4 0x140261c00
namespace ns_BSTArray_BSTriShape_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_BSTriShape_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_BSTriShape_BSTArrayHeapAllocator_DestructItems

// @f4 0x140261c10
namespace ns_BSTArray_DestructItems_Debris {
namespace NVFlex { struct DebrisTemplate; }

extern void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator*);
extern void BSTArrayBase_dtor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (this->data) {
            BSTArrayHeapAllocator_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }

private:
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

typedef BSTArray<NVFlex::DebrisTemplate*, BSTArrayHeapAllocator> DebrisTemplates;

template <>
// src: PC_PDB_2019 0x140261c10
void BSTArray<DebrisTemplates, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount) {
    DebrisTemplates* next = static_cast<DebrisTemplates*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~DebrisTemplates();
}
}   // namespace ns_BSTArray_DestructItems_Debris

// @f4 0x140261c80
namespace ns_BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_InitialReserve {
// BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_InitialReserve: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 8-byte items, with a functor
// that lets it grow or free the array's BSTArrayHeapAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array {
    void BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_InitialReserve(uint32_t a_count);

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;  // 10
};

void Array::BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_InitialReserve(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, a_count, 8);
}
}   // namespace ns_BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_InitialReserve

// @f4 0x140261cc0
namespace ns_DirectX_PackedVector_XMConvertHalfToFloat {
namespace DirectX { namespace PackedVector {
typedef uint16_t HALF;
float XMConvertHalfToFloat(HALF Value);
}}

// src: PC_PDB_2019 0x140261cc0
float DirectX::PackedVector::XMConvertHalfToFloat(HALF Value) {
    uint32_t Mantissa = (uint32_t)(Value & 0x03FF);
    uint32_t Exponent;
    if ((Value & 0x7C00) != 0) {
        Exponent = (uint32_t)((Value >> 10) & 0x1F);
    } else if (Mantissa != 0) {
        Exponent = 1;
        do {
            Exponent--;
            Mantissa <<= 1;
        } while ((Mantissa & 0x0400) == 0);
        Mantissa &= 0x03FF;
    } else {
        Exponent = (uint32_t)-112;
    }
    uint32_t Result = ((Value & 0x8000) << 16) | ((Exponent + 112) << 23) | (Mantissa << 13);
    return reinterpret_cast<float*>(&Result)[0];
}
}   // namespace ns_DirectX_PackedVector_XMConvertHalfToFloat

// @f4 0x140261d30
namespace ns_DirectX_XMLoadFloat4 {
__m128 DirectX_XMLoadFloat4(const float* values)
{
    return _mm_loadu_ps(values);
}
}   // namespace ns_DirectX_XMLoadFloat4

// @f4 0x140261d40
namespace ns_DirectX_PackedVector_XMLoadHalf4 {
float DirectX_PackedVector_XMConvertHalfToFloat(uint32_t);

__m128 DirectX_PackedVector_XMLoadHalf4(uint64_t arg1)
{
    __m128 vectorValue1;
    const uint16_t value91 = *reinterpret_cast<const uint16_t*>(arg1);
    const float callResult121 = DirectX_PackedVector_XMConvertHalfToFloat(static_cast<uint32_t>(value91));
    const uint16_t value171 = *reinterpret_cast<const uint16_t*>(arg1 + 0x2);
    *reinterpret_cast<float*>(reinterpret_cast<uintptr_t>(&vectorValue1)) = callResult121;
    const float callResult271 = DirectX_PackedVector_XMConvertHalfToFloat(static_cast<uint32_t>(value171));
    const uint16_t value321 = *reinterpret_cast<const uint16_t*>(arg1 + 0x4);
    *reinterpret_cast<float*>(reinterpret_cast<uintptr_t>(&vectorValue1) + 4) = callResult271;
    const float callResult421 = DirectX_PackedVector_XMConvertHalfToFloat(static_cast<uint32_t>(value321));
    const uint16_t value471 = *reinterpret_cast<const uint16_t*>(arg1 + 0x6);
    *reinterpret_cast<float*>(reinterpret_cast<uintptr_t>(&vectorValue1) + 8) = callResult421;
    const float callResult571 = DirectX_PackedVector_XMConvertHalfToFloat(static_cast<uint32_t>(value471));
    *reinterpret_cast<float*>(reinterpret_cast<uintptr_t>(&vectorValue1) + 12) = callResult571;
    const __m128 value681 = _mm_load_ps(reinterpret_cast<const float*>(reinterpret_cast<uintptr_t>(&vectorValue1)));
    return value681;
}
}   // namespace ns_DirectX_PackedVector_XMLoadHalf4

// @f4 0x140261db0
namespace ns_std_basic_string_char_std_char_traits_char_std_allocator_char_Chassign {
namespace std
{
    struct char_traits_char;
    template<class _Ty>
    struct allocator;
}

namespace std
{
    template<class _Elem, class _Traits, class _Alloc>
    class basic_string
    {
    public:
        void _Chassign(unsigned __int64 _Off, unsigned __int64 _Count, char _Ch);
    };
}

extern "C" void* memset(void*, int, size_t);

// src: PC_PDB_2019 0x140261db0
void std::basic_string<char, std::char_traits_char, std::allocator<char> >::_Chassign(unsigned __int64 _Off, unsigned __int64 _Count, char _Ch)
{
    unsigned __int64 off = _Off;
    if (_Count == 1)
    {
        char* data = reinterpret_cast<char*>(this);
        if (*reinterpret_cast<unsigned __int64*>(reinterpret_cast<uint8_t*>(this) + 0x18) >= 0x10)
            data = *reinterpret_cast<char**>(this);
        data[off] = _Ch;
        return;
    }

    char* data = reinterpret_cast<char*>(this);
    if (*reinterpret_cast<unsigned __int64*>(reinterpret_cast<uint8_t*>(this) + 0x18) >= 0x10)
        data = *reinterpret_cast<char**>(this);
    memset(data + off, static_cast<int>(static_cast<signed char>(_Ch)), static_cast<size_t>(_Count));
}
}   // namespace ns_std_basic_string_char_std_char_traits_char_std_allocator_char_Chassign
