// Functions of shared/regions/TESRegionDataSound in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include <new>
#include <stdint.h>

// @f4 0x14028f6b0
namespace ns_TESRegionSound_ctor_void {
struct S {
    uint32_t a;
    uint32_t b;
    uint64_t c;
};

S* TESRegionSound_ctor_void(S* self)
{
    self->a = 0;
    self->b = 0;
    self->c = 0xf;
    return self;
}
}   // namespace ns_TESRegionSound_ctor_void

// @f4 0x14028f6d0
namespace ns_TESRegionSound_ctor_BGSSoundDescriptorForm {
// A small engine object: a pointer to its backing storage followed by a
// fixed inline capacity of 15 elements.
struct TESRegionSound_ctor_BGSSoundDescriptorForm_Obj {
    void* storage;
    uint64_t capacity;
};

TESRegionSound_ctor_BGSSoundDescriptorForm_Obj* TESRegionSound_ctor_BGSSoundDescriptorForm(TESRegionSound_ctor_BGSSoundDescriptorForm_Obj* self, void* storage) {
    self->storage = storage;
    self->capacity = 15;
    return self;
}
}   // namespace ns_TESRegionSound_ctor_BGSSoundDescriptorForm

// @f4 0x14028f6f0
namespace ns_TESRegionSound_QWeatherFlags {
struct FlagRecord
{
    uintptr_t header;
    uint32_t flags;
};

uint32_t TESRegionSound_QWeatherFlags(const FlagRecord* record)
{
    return record->flags & 0xF;
}
}   // namespace ns_TESRegionSound_QWeatherFlags

// @f4 0x14028f700
namespace ns_TESRegionSound_LoadFrom {
struct ByteStream {
    uint64_t unk00;
    uint64_t unk08;
    const uint8_t* cursor;
};

struct Quad {
    uint8_t b0, b1, b2, b3;
};

struct Record {
    uint64_t head;
    Quad mid;
    Quad last;
};

static inline void ReadQuad(Quad* dst, ByteStream* stream)
{
    dst->b0 = *stream->cursor++;
    dst->b1 = *stream->cursor++;
    dst->b2 = *stream->cursor++;
    dst->b3 = *stream->cursor++;
}

void TESRegionSound_LoadFrom(Record* out, ByteStream* stream)
{
    union {
        uint32_t value;
        Quad quad;
    } head;
    head.value = 0;
    ReadQuad(&head.quad, stream);
    ReadQuad(&out->mid, stream);
    ReadQuad(&out->last, stream);
    out->head = head.value;
}
}   // namespace ns_TESRegionSound_LoadFrom

// @f4 0x14028f820
namespace ns_TESRegionDataSound_ctor_TESRegionDataSound {
// addr: 0x14028f820
// src: RTTI class TESRegionDataSound

void TESRegionData_ctor_TESRegionData(void* self, const void* src);   // TESRegionData::TESRegionData(const TESRegionData&)
void BSTArrayHeapAllocator_ctor(void* self);      // BSTArrayHeapAllocator::BSTArrayHeapAllocator
void BSTArrayBase_ctor(void* self);      // BSTArrayBase::BSTArrayBase
extern void* TESRegionDataSound_vftable[];        // TESRegionDataSound vftable

struct SoundArray {
    BSTArrayHeapAllocator alloc;   // +0x00
    BSTArrayBase base;             // +0x10
};

struct TESRegionDataSound_14028f820 {
    void* vtable;                  // +0x00
    uint64_t baseField08;          // +0x08
    void* pMusicType;              // +0x10
    SoundArray SoundsA;  // +0x18
};

TESRegionDataSound_14028f820* TESRegionDataSound_ctor_TESRegionDataSound(TESRegionDataSound_14028f820* self, const TESRegionDataSound_14028f820* src) {
    TESRegionData_ctor_TESRegionData(self, src);
    self->vtable = TESRegionDataSound_vftable;
    SoundArray* pSounds = &self->SoundsA;
    BSTArrayHeapAllocator_ctor(&pSounds->alloc);
    BSTArrayBase_ctor(&pSounds->base);
    if (src->pMusicType != self->pMusicType) {
        self->pMusicType = src->pMusicType;
    }
    return self;
}
}   // namespace ns_TESRegionDataSound_ctor_TESRegionDataSound

// @f4 0x14028f950
namespace ns_TESRegionDataSound_LoadRegionDataSound {
// src: PC_PDB_2019 0x14028f950
// TESRegionDataSound::LoadRegionDataSound

enum CHUNK_ID
{
    kChunkRDSA = 0x41534452,  // "RDSA"
    kChunkRDMO = 0x4F4D4452   // "RDMO"
};

class TESFile
{
public:
    CHUNK_ID GetTESChunk();
    bool GetChunkData(void* apData, uint32_t uiSize);
};

class TESRegionSoundArray
{
public:
    uint64_t unk00;
};

void LoadRegionSoundArray_BSTArray_TESRegionSound_BSTArrayHeapAllocator_TESFile(TESRegionSoundArray* apArray, TESFile* apFile);

class TESRegionDataSound
{
public:
    bool LoadRegionDataSound(TESFile* apFile);

private:
    void* vtable;                      // 0x00
    uint64_t unk08;                    // 0x08
    uint64_t unk10;                    // 0x10
    TESRegionSoundArray regionSounds;  // 0x18
};

bool TESRegionDataSound::LoadRegionDataSound(TESFile* apFile)
{
    if (apFile)
    {
        switch (apFile->GetTESChunk())
        {
        case kChunkRDSA:
            LoadRegionSoundArray_BSTArray_TESRegionSound_BSTArrayHeapAllocator_TESFile(&this->regionSounds, apFile);
            break;
        case kChunkRDMO:
            {
                uint32_t value = 0;
                apFile->GetChunkData(&value, 4);
                if (value != this->unk10)
                {
                    this->unk10 = value;
                    return true;
                }
            }
            break;
        }

        return true;
    }

    return false;
}
}   // namespace ns_TESRegionDataSound_LoadRegionDataSound

// @f4 0x14028f9e0
namespace ns_TESRegionDataSound_Initialize {
class TESFile;

class TESForm {
public:
    virtual ~TESForm();

    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);
};

// src: RTTI
class BGSMusicType : public TESForm {
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);  // TESForm::GetFormByNumericID

// src: RTTI
class TESRegionData {
public:
    virtual ~TESRegionData();
    virtual void VirtualSlot01();
    virtual void InitItem(TESForm* region);

    uint8_t flags;     // 08
    uint8_t priority;  // 09
};

struct TESRegionDataSoundList {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

// Carries the owning region to each sound entry being resolved.
struct TESRegionDataSoundInitFunctor {
    TESRegionDataSoundInitFunctor(TESForm* region) : region(region) {}

    TESForm* region;
};

void BSTArray_ConditionalRemove_lambda_17495aca_bool(TESRegionDataSoundList* sounds, const TESRegionDataSoundInitFunctor& functor, bool flag);  // resolves the sound entries

// src: RTTI
class TESRegionDataSound : public TESRegionData {
public:
    void InitItem(TESForm* region);

    BGSMusicType* music;            // 10 (form ID until resolved)
    TESRegionDataSoundList sounds;  // 18
};

// Turns a form ID loaded into a pointer field into the form it names.
template <class T>
inline void ResolveFormID(T*& form, TESForm* owner)
{
    if (form) {
        uint32_t formID = (uint32_t)(uintptr_t)form;
        if (formID && owner) {
            TESForm::AddCompileIndex(formID, owner->GetFile(-1));
            form = dynamic_cast<T*>(TESForm_GetFormByNumericID(formID));
        }
    }
}

// src: reasoned name (vtable slot 2 of TESRegionData: resolves the form IDs loaded from the region's file)
void TESRegionDataSound::InitItem(TESForm* region)
{
    ResolveFormID(music, region);
    BSTArray_ConditionalRemove_lambda_17495aca_bool(&sounds, TESRegionDataSoundInitFunctor(region), false);
}
}   // namespace ns_TESRegionDataSound_Initialize

// @f4 0x14028fa80
namespace ns_TESRegionDataSound_ClearSoundList {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline void HeapFree(void* memory) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(memory, false);
}

struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void** begin() { return size == 0 ? 0 : (void**)data; }
    void** end() { return size == 0 ? 0 : (void**)data + size; }
};

class PointerHolder_TESRegionDataSound_ClearSoundList {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    PointerArray items;
    void TESRegionDataSound_ClearSoundList();
};

void PointerHolder_TESRegionDataSound_ClearSoundList::TESRegionDataSound_ClearSoundList()
{
    PointerArray* a = &items;
    void** it = a->begin();
    void** last = a->end();
    while (it != last) {
        HeapFree(*it);
        ++it;
    }
    if (a->data) {
        a->Deallocate();
        a->size = 0;
    }
}
}   // namespace ns_TESRegionDataSound_ClearSoundList

// @f4 0x14028fb50
namespace ns_TESRegionDataSound_GetID {
class TESRegionDataSound;

unsigned int TESRegionDataSound_GetID(const TESRegionDataSound*)
{
    return 0x7u;
}
}   // namespace ns_TESRegionDataSound_GetID

// @f4 0x14028fb60
namespace ns_TESRegionDataSound_Copy {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// Stand-ins for the BSTArray constructors, which BSTArray.h does not declare yet (see its notes).
class BSTArrayHeapAllocator_ctor_ : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_ctor_() throw();
};

struct BSTArrayBase_ctor_ : public BSTArrayBase
{
    BSTArrayBase_ctor_() throw();
};

template <class T>
class BSTArray_14028fb60 : public BSTArrayHeapAllocator_ctor_, public BSTArrayBase_ctor_
{
};

// Stand-in for TESRegionData (src: RTTI); its copy constructor is TESRegionData_ctor_TESRegionData.
class TESRegionData_ctor_TESRegionData_
{
public:
    TESRegionData_ctor_TESRegionData_(const TESRegionData_ctor_TESRegionData_& other) throw();
    virtual ~TESRegionData_ctor_TESRegionData_();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* memory);

    char pad08[0x10 - 0x8];
};

// src: RTTI (class name)
class TESRegionDataSound : public TESRegionData_ctor_TESRegionData_
{
public:
    TESRegionDataSound(const TESRegionDataSound& other) throw() : TESRegionData_ctor_TESRegionData_(other)
    {
        SetMusic(other.music);
    }
    virtual ~TESRegionDataSound();

    void SetMusic(void* newMusic)
    {
        if (newMusic != music)
            music = newMusic;
    }

    TESRegionData_ctor_TESRegionData_* Copy() const;

    void* music;                        // 0x10
    BSTArray_14028fb60<void*> sounds;   // 0x18
};

// Virtual slot 4: a copy of this region data (the sound list starts empty).
TESRegionData_ctor_TESRegionData_* TESRegionDataSound::Copy() const
{
    return new TESRegionDataSound(*this);
}
}   // namespace ns_TESRegionDataSound_Copy

// @f4 0x14028fc10
namespace ns_TESRegionDataSound_Blend {
struct TESRegionDataGrass_Blend_Object;

typedef TESRegionDataGrass_Blend_Object* (*TESRegionDataGrass_Blend_Vfunc20)(TESRegionDataGrass_Blend_Object*);
typedef void (*TESRegionDataGrass_Blend_Vfunc30)(TESRegionDataGrass_Blend_Object*, void*, uint32_t);

struct TESRegionDataGrass_Blend_Vtable {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    TESRegionDataGrass_Blend_Vfunc20 func20;
    uint64_t unk28;
    TESRegionDataGrass_Blend_Vfunc30 func30;
};

struct TESRegionDataGrass_Blend_Object {
    TESRegionDataGrass_Blend_Vtable* vtable;
};

extern "C" TESRegionDataGrass_Blend_Object* TESRegionDataSound_Blend(TESRegionDataGrass_Blend_Object* self, void* param)
{
    TESRegionDataGrass_Blend_Object* result = self->vtable->func20(self);
    TESRegionDataGrass_Blend_Vtable* vt = result->vtable;
    vt->func30(result, param, 2);
    return result;
}
}   // namespace ns_TESRegionDataSound_Blend

// @f4 0x14028fdb0
namespace ns_TESRegionDataSound_Validate {
class TESRegionDataSound;

bool TESRegionDataSound_Validate(const TESRegionDataSound*)
{
    return true;
}
}   // namespace ns_TESRegionDataSound_Validate

// @f4 0x14028ff40
namespace ns_lambda_17495aca_operator_call {
class TESFile;

class TESForm
{
public:
    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formId, TESFile* file);
};

void* BGSAudio_GetSoundDescriptor_u_int(uint32_t formId);

union FormRef
{
    uint32_t id;
    void* form;
};

int lambda_17495aca_operator_call(TESForm** owner, FormRef** slot, bool* failed)
{
    FormRef* ref = *slot;
    TESForm* form = *owner;
    uint32_t id = 0;
    bool* f = failed;
    id = ref->id;
    if (id && form)
    {
        TESForm::AddCompileIndex(id, form->GetFile(-1));
        ref->form = BGSAudio_GetSoundDescriptor_u_int(id);
        if (!ref->form)
            *f = true;
    }
    return 1;
}
}   // namespace ns_lambda_17495aca_operator_call

// @f4 0x14028ffc0
namespace ns_BSTArray_ConditionalRemove_lambda_17495aca_bool {
extern "C" void* __fastcall TESForm_GetFile(void* obj, int32_t idx);
extern "C" void __fastcall TESForm_AddCompileIndex(uint32_t* outId, void* res);
extern "C" void* __fastcall BGSAudio_GetSoundDescriptor_u_int(uint32_t id);

union Elem { uint32_t id; void* ptr; };
struct Ctx { void* obj; };

struct Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    Elem** Data() const { return static_cast<Elem**>(data); }

    Elem** RemoveFastAt(uint32_t idx) {
        uint32_t count = 1;
        uint32_t remain = size - idx - 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(Elem*));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    Elem** RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(Elem*));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(Ctx* ctx, bool fastRemove);
};

struct EndIter {
    Elem** ptr;
    EndIter(const Array* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~EndIter() {}
};

// Resolves stored handle pointers and removes entries that fail to resolve.
// src: reasoned name
void Array::ForEachRemovable(Ctx* ctx, bool fastRemove) {
    Elem** it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != EndIter(this).ptr && result == 1) {
        Elem* entry = *it;
        void* obj = ctx->obj;
        uint32_t formId = 0;
        formId = entry->id;
        bool removeItem = false;
        if (formId != 0 && obj != 0) {
            void* tmp = TESForm_GetFile(obj, -1);
            TESForm_AddCompileIndex(&formId, tmp);
            void* resolved = BGSAudio_GetSoundDescriptor_u_int(formId);
            entry->ptr = resolved;
            if (!resolved) {
                removeItem = true;
            }
        }
        if (removeItem) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (fastRemove) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_17495aca_bool

// @f4 0x1402902f0
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSMusicType_DEFINED")
namespace ns_TESForm_InitItemTT_BGSMusicType_u_int_TESForm {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSMusicType_DEFINED
#define F4_FORM_REFERENCE_BGSMusicType_DEFINED
class BGSMusicType : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_BGSMusicType_u_int_TESForm(FormReference<BGSMusicType>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<BGSMusicType*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace ns_TESForm_InitItemTT_BGSMusicType_u_int_TESForm
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSMusicType_DEFINED")

// @f4 0x140290370
namespace ns_BSTArray_TESRegionSound_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_TESRegionSound_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_TESRegionSound_BSTArrayHeapAllocator_ctor

// @f4 0x1402903d0
namespace ns_BSTArray_TESRegionSound_BSTArrayHeapAllocator_dtor {
struct TESRegionSound;  // TESRegionSound
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TESRegionSound*, BSTArrayHeapAllocator>
struct TESRegionSoundPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_TESRegionSound_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESRegionSoundPtrArray::BSTArray_TESRegionSound_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_TESRegionSound_BSTArrayHeapAllocator_dtor

// @f4 0x140290470
namespace ns_TESForm_DefaultFormIDResolver_BGSMusicType_operator_call {
// src: RTTI
class BGSMusicType : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSMusicType.
BGSMusicType* TESForm_DefaultFormIDResolver_BGSMusicType_operator_call(Context* context, const uint32_t* formID)
{
    return dynamic_cast<BGSMusicType*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_BGSMusicType_operator_call

// @f4 0x1402904a0
namespace ns_TESRegionDataSound_scalar_deleting_dtor {
// TESRegionDataSound_scalar_deleting_dtor: TESRegionDataSound, virtual function slot 0 (the deleting destructor). Clears
// the region sounds, destroys the sound array, runs the TESRegionData teardown, then returns the
// object to its pool when bit 0 of a_flags asks for it.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);
void BSTArrayBase_dtor(BSTArrayBase* a_base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* a_allocator);

class TESRegionDataSound;

void TESRegionData_dtor(TESRegionDataSound* a_data);

class TESRegionDataSound
{
public:
    virtual ~TESRegionDataSound() {}

    void ClearSoundList();
    TESRegionDataSound* TESRegionDataSound_scalar_deleting_dtor(unsigned int a_flags);

    unsigned char pad08[0x10];
    BSTArrayHeapAllocator soundsAllocator;
    BSTArrayBase soundsBase;
};

TESRegionDataSound* TESRegionDataSound::TESRegionDataSound_scalar_deleting_dtor(unsigned int a_flags)
{
    this->TESRegionDataSound::~TESRegionDataSound();
    ClearSoundList();
    if (soundsAllocator.data) {
        soundsAllocator.Deallocate();
        soundsBase.size = 0;
    }
    BSTArrayBase_dtor(&soundsBase);
    BSTArrayHeapAllocator_dtor(&soundsAllocator);
    TESRegionData_dtor(this);
    if (a_flags & 1) {
        if (MemoryManager_Instance_uiinitFence.state != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_TESRegionDataSound_scalar_deleting_dtor

// @f4 0x140290540
namespace ns_BSTArray_TESRegionSound_BSTArrayHeapAllocator_Add {
struct TESRegionSound;  // TESRegionSound

// BSTArray<TESRegionSound*, BSTArrayHeapAllocator>
struct TESRegionSoundPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_TESRegionSound_BSTArrayHeapAllocator_Add(TESRegionSound* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t TESRegionSoundPtrArray::BSTArray_TESRegionSound_BSTArrayHeapAllocator_Add(TESRegionSound* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(TESRegionSound*));
    if (index != (uint32_t)-1) {
        new (&static_cast<TESRegionSound**>(data)[index]) TESRegionSound*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_TESRegionSound_BSTArrayHeapAllocator_Add

// @f4 0x1402905a0
namespace ns_BSTArray_TESRegionSound_BSTArrayHeapAllocator_AddUninitialized {
struct TESRegionSound;  // TESRegionSound

// BSTArray<TESRegionSound*, BSTArrayHeapAllocator>
struct TESRegionSoundPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESRegionSoundPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESRegionSound*));
}
}   // namespace ns_BSTArray_TESRegionSound_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1402905e0
namespace ns_BSTArray_TESRegionSound_BSTArrayHeapAllocator_Clear {
struct TESRegionSound;  // TESRegionSound

// BSTArray<TESRegionSound*, BSTArrayHeapAllocator>
struct TESRegionSoundPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESRegionSoundPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_TESRegionSound_BSTArrayHeapAllocator_Clear

// @f4 0x140290640
namespace ns_BSTArray_TESRegionSound_BSTArrayHeapAllocator_MoveItems {
struct TESRegionSound;  // TESRegionSound

// BSTArray<TESRegionSound*, BSTArrayHeapAllocator>
struct TESRegionSoundPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void TESRegionSoundPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(TESRegionSound*));
}
}   // namespace ns_BSTArray_TESRegionSound_BSTArrayHeapAllocator_MoveItems

// @f4 0x140290680
namespace ns_BSTArray_TESRegionSound_BSTArrayHeapAllocator_Remove {
void BSTArray_TESRegionSound_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace ns_BSTArray_TESRegionSound_BSTArrayHeapAllocator_Remove

// @f4 0x1402906e0
namespace ns_BSTArray_TESRegionSound_BSTArrayHeapAllocator_RemoveAt {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_TESRegionSound_BSTArrayHeapAllocator_RemoveAt(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_TESRegionSound_BSTArrayHeapAllocator_RemoveAt(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_TESRegionSound_BSTArrayHeapAllocator_RemoveAt

// @f4 0x140290780
namespace ns_BSTArray_TESRegionSound_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator_TESRegionSound {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_TESRegionSound_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator_TESRegionSound(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_TESRegionSound_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator_TESRegionSound(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(void*));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_TESRegionSound_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator_TESRegionSound

// @f4 0x140290810
namespace ns_BSTArray_TESRegionSound_BSTArrayHeapAllocator_RemoveFast_u_int_u_int {
struct TESRegionSound;  // TESRegionSound

// BSTArray<TESRegionSound*, BSTArrayHeapAllocator>
struct TESRegionSoundPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_TESRegionSound_BSTArrayHeapAllocator_RemoveFast_u_int_u_int(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void TESRegionSoundPtrArray::BSTArray_TESRegionSound_BSTArrayHeapAllocator_RemoveFast_u_int_u_int(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(TESRegionSound*));
    size -= count;
}
}   // namespace ns_BSTArray_TESRegionSound_BSTArrayHeapAllocator_RemoveFast_u_int_u_int

// @f4 0x140290870
namespace ns_BSTArray_TESRegionSound_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_TESRegionSound_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_TESRegionSound_BSTArrayHeapAllocator_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace ns_BSTArray_TESRegionSound_BSTArrayHeapAllocator_SetAllocSize
