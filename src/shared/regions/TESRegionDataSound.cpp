// Functions of shared/regions/TESRegionDataSound in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include <new>
#include <stdint.h>
#include "shared/InstancePool.h"
#include "shared/PoolState.h"
#include "types/BGSMusicType.h"
#include "enums/REGION_DATA_ID.h"
#include "BSTArray.inl"

// @f4 0x14028f6b0  shared/regions/TESRegionDataSound.cpp:33
struct S {
    uint32_t a;
    uint32_t b;
    uint64_t c;
};

S* TESRegionSound_ctor_TESRegionDataSound(S* self)
{
    self->a = 0;
    self->b = 0;
    self->c = 0xf;
    return self;
}

// @f4 0x14028f6d0  shared/regions/TESRegionDataSound.cpp:38
// A small engine object: a pointer to its backing storage followed by a
// fixed inline capacity of 15 elements.
struct TESRegionSound_ctor_BGSSoundDescriptorForm_Obj {
    void* pSound;
    uint64_t capacity;
};

TESRegionSound_ctor_BGSSoundDescriptorForm_Obj* TESRegionSound_ctor_BGSSoundDescriptorForm(TESRegionSound_ctor_BGSSoundDescriptorForm_Obj* self, void* apIn) {
    self->pSound = apIn;
    self->capacity = 15;
    return self;
}

// @f4 0x14028f6f0  shared/regions/TESRegionDataSound.cpp:43
struct TESRegionSound
{
    uintptr_t pSound;
    uint32_t uiFlags;
};

uint32_t TESRegionSound_QWeatherFlags(const TESRegionSound* record)
{
    return record->uiFlags & 0xF;
}

// @f4 0x14028f700  shared/regions/TESRegionDataSound.cpp:430
namespace BSStreamer {
struct ScrapStreamer {
    uint64_t BufferA;
    uint64_t unk08;
    const uint8_t* pLoc;
};
}

struct Quad {
    uint8_t b0, b1, b2, b3;
};

struct Record {
    uint64_t pSound;
    Quad uiFlags;
    Quad fChance;
};

static inline void ReadQuad(Quad* dst, BSStreamer::ScrapStreamer* stream)
{
    dst->b0 = *stream->pLoc++;
    dst->b1 = *stream->pLoc++;
    dst->b2 = *stream->pLoc++;
    dst->b3 = *stream->pLoc++;
}

void TESRegionSound_LoadFrom(Record* out, BSStreamer::ScrapStreamer* stream)
{
    union {
        uint32_t value;
        Quad quad;
    } head;
    head.value = 0;
    ReadQuad(&head.quad, stream);
    ReadQuad(&out->uiFlags, stream);
    ReadQuad(&out->fChance, stream);
    out->pSound = head.value;
}

// @f4 0x14028f820  shared/regions/TESRegionDataSound.cpp:53
namespace ns_TESRegionDataSound_ctor_2 {
// addr: 0x14028f820
// src: RTTI class TESRegionDataSound

void TESRegionData_ctor_2(void* self, const void* src);   // TESRegionData::TESRegionData(const TESRegionData&)
void BSTArrayHeapAllocator_ctor(void* self);      // BSTArrayHeapAllocator::BSTArrayHeapAllocator
void BSTArrayBase_ctor(void* self);      // BSTArrayBase::BSTArrayBase
extern void* TESRegionDataSound_vftable[];        // TESRegionDataSound vftable

struct SoundArray {
    BSTArrayHeapAllocator alloc;   // +0x00
    BSTArrayBase base;             // +0x10
};

class BGSMusicType;
struct TESRegionDataSound {
    void* vtable;                  // +0x00
    uint64_t baseField08;          // +0x08
    BGSMusicType* pMusicType;              // +0x10
    SoundArray SoundsA;  // +0x18
};

TESRegionDataSound* TESRegionDataSound_ctor_2(TESRegionDataSound* self, const TESRegionDataSound& arData) {
    TESRegionData_ctor_2(self, &arData);
    self->vtable = TESRegionDataSound_vftable;
    SoundArray* pSounds = &self->SoundsA;
    BSTArrayHeapAllocator_ctor(&pSounds->alloc);
    BSTArrayBase_ctor(&pSounds->base);
    if (arData.pMusicType != self->pMusicType) {
        self->pMusicType = arData.pMusicType;
    }
    return self;
}
}   // namespace ns_TESRegionDataSound_ctor_2

// @f4 0x14028f950  shared/regions/TESRegionDataSound.cpp:140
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

void LoadRegionSoundArray(TESRegionSoundArray* apArray, TESFile* apFile);

class TESRegionDataSound
{
public:
    bool LoadRegionDataSound(TESFile* apFile);

private:
    void* vtable;                      // 0x00
    uint64_t unk08;                    // 0x08
    uint64_t pMusicType;                    // 0x10
    TESRegionSoundArray regionSounds;  // 0x18
};

bool TESRegionDataSound::LoadRegionDataSound(TESFile* apFile)
{
    if (apFile)
    {
        switch (apFile->GetTESChunk())
        {
        case kChunkRDSA:
            LoadRegionSoundArray(&this->regionSounds, apFile);
            break;
        case kChunkRDMO:
            {
                uint32_t tempint = 0;
                apFile->GetChunkData(&tempint, 4);
                if (tempint != this->pMusicType)
                {
                    this->pMusicType = tempint;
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

// @f4 0x14028f9e0  shared/regions/TESRegionDataSound.cpp:167
namespace ns_TESRegionDataSound_Initialize {
class TESFile;

class TESForm {
public:
    virtual ~TESForm();

    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);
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

void BSTArray_ConditionalRemove_TESRegionSound(TESRegionDataSoundList* sounds, const TESRegionDataSoundInitFunctor& functor, bool flag);  // resolves the sound entries

// src: RTTI
class TESRegionDataSound : public TESRegionData {
public:
    void InitItem(TESForm* region);

    BGSMusicType* pMusicType;            // 10 (form ID until resolved)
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
void TESRegionDataSound::InitItem(TESForm* apRegion)
{
    ResolveFormID(pMusicType, apRegion);
    BSTArray_ConditionalRemove_TESRegionSound(&sounds, TESRegionDataSoundInitFunctor(apRegion), false);
}
}   // namespace ns_TESRegionDataSound_Initialize

// @f4 0x14028fa80  shared/regions/TESRegionDataSound.cpp:192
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

class TESRegionDataSound {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pMusicType;
    PointerArray SoundsA;
    void TESRegionDataSound_ClearSoundList();
};

void TESRegionDataSound::TESRegionDataSound_ClearSoundList()
{
    PointerArray* a = &SoundsA;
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

// @f4 0x14028fb50  shared/regions/TESRegionDataSound.cpp:256
class TESRegionDataSound;

unsigned int TESRegionDataSound_GetID(const TESRegionDataSound*)
{
    return REGION_DATA_SOUND_ID;
}

// @f4 0x14028fb60  shared/regions/TESRegionDataSound.cpp:278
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
class LocalBSTArray : public BSTArrayHeapAllocator_ctor_, public BSTArrayBase_ctor_
{
};

// Stand-in for TESRegionData (src: RTTI); its copy constructor is TESRegionData_ctor_2.
class TESRegionData
{
public:
    TESRegionData(const TESRegionData& other) throw();
    virtual ~TESRegionData();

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
class BGSMusicType;
class TESRegionDataSound : public TESRegionData
{
public:
    TESRegionDataSound(const TESRegionDataSound& other) throw() : TESRegionData(other)
    {
        SetMusic(other.music);
    }
    virtual ~TESRegionDataSound();

    void SetMusic(void* newMusic)
    {
        if (newMusic != music)
            music = newMusic;
    }

    TESRegionData* Copy() const;

    void* music;                        // 0x10
    LocalBSTArray<void*> sounds;   // 0x18
};

// Virtual slot 4: a copy of this region data (the sound list starts empty).
TESRegionData* TESRegionDataSound::Copy() const
{
    return new TESRegionDataSound(*this);
}
}   // namespace ns_TESRegionDataSound_Copy

// @f4 0x14028fc10  shared/regions/TESRegionDataSound.cpp:288
struct TESRegionDataGrass_Blend_Object;

typedef TESRegionDataGrass_Blend_Object* (*TESRegionDataGrass_Blend_Vfunc20)(TESRegionDataGrass_Blend_Object*);
typedef void (*TESRegionDataGrass_Blend_Vfunc30)(TESRegionDataGrass_Blend_Object*, void*, uint32_t);

struct TESRegionDataGrass_Blend_Vtable {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    TESRegionDataGrass_Blend_Vfunc20 Copy;
    uint64_t unk28;
    TESRegionDataGrass_Blend_Vfunc30 BlendInto;
};

struct TESRegionDataGrass_Blend_Object {
    TESRegionDataGrass_Blend_Vtable* vtable;
};

extern "C" TESRegionDataGrass_Blend_Object* TESRegionDataSound_Blend(TESRegionDataGrass_Blend_Object* self, void* apRegionData)
{
    TESRegionDataGrass_Blend_Object* pdata = self->vtable->Copy(self);
    TESRegionDataGrass_Blend_Vtable* vt = pdata->vtable;
    vt->BlendInto(pdata, apRegionData, 2);
    return pdata;
}

// @f4 0x14028fdb0  shared/regions/TESRegionDataSound.cpp:350
class TESRegionDataSound;

bool TESRegionDataSound_Validate(const TESRegionDataSound*)
{
    return true;
}

// @f4 0x14028ff40  shared/regions/TESRegionDataSound.cpp:177
class TESFile;


void* BGSAudio_GetSoundDescriptor_uint(uint32_t formId);

union FormRef
{
    uint32_t id;
    void* pSound;
};

int TESRegionDataSound_lambda_17495aca_operator_call(TESForm** owner, FormRef** slot, bool* failed)
{
    FormRef* ref = *slot;
    TESForm* form = *owner;
    uint32_t id = 0;
    bool* f = failed;
    id = ref->id;
    if (id && form)
    {
        TESForm::AddCompileIndex(id, form->GetFile(-1));
        ref->pSound = BGSAudio_GetSoundDescriptor_uint(id);
        if (!ref->pSound)
            *f = true;
    }
    return 1;
}

// @f4 0x14028ffc0  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_TESRegionSound {
extern "C" void* __fastcall TESForm_GetFile(void* obj, int32_t idx);
extern "C" void __fastcall TESForm_AddCompileIndex(uint32_t* outId, void* res);
extern "C" void* __fastcall BGSAudio_GetSoundDescriptor_uint(uint32_t id);

union Elem { uint32_t id; void* ptr; };
struct Ctx { void* apRegion; };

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
void Array::ForEachRemovable(Ctx* aFunctor, bool abRemoveFast) {
    Elem** it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != EndIter(this).ptr && result == 1) {
        Elem* entry = *it;
        void* obj = aFunctor->apRegion;
        uint32_t formId = 0;
        formId = entry->id;
        bool removeItem = false;
        if (formId != 0 && obj != 0) {
            void* tmp = TESForm_GetFile(obj, -1);
            TESForm_AddCompileIndex(&formId, tmp);
            void* resolved = BGSAudio_GetSoundDescriptor_uint(formId);
            entry->ptr = resolved;
            if (!resolved) {
                removeItem = true;
            }
        }
        if (removeItem) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (abRemoveFast) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_TESRegionSound

// @f4 0x1402902f0  shared/formcomponents/TESForm.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSMusicType_DEFINED")
namespace ns_TESForm_InitItemTT_BGSMusicType {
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
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_BGSMusicType(FormReference<BGSMusicType>& apData, uint32_t& auiID, TESForm* apOwner)
{
    bool bresult = true;
    auiID = apData.id;
    if (auiID && apOwner) {
        TESForm_AddCompileIndex(auiID, TESForm_GetFile(apOwner, -1));
        TESForm* form = TESForm_GetFormByNumericID(auiID);
        apData.form = dynamic_cast<BGSMusicType*>(form);
        bresult = apData.form != 0;
    }
    return bresult;
}
}   // namespace ns_TESForm_InitItemTT_BGSMusicType
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSMusicType_DEFINED")

// @f4 0x140290370  bscore/BSTArray.inl:43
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

// @f4 0x1402903d0  bscore/BSTArray.inl:155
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

// @f4 0x140290470  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_BGSMusicType_operator_call {

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSMusicType.
BGSMusicType* TESForm_DefaultFormIDResolver_BGSMusicType_operator_call(Context* context, const uint32_t* auiID)
{
    return dynamic_cast<BGSMusicType*>(TESForm_GetFormByNumericID(*auiID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_BGSMusicType_operator_call

// @f4 0x1402904a0
namespace ns_TESRegionDataSound_scalar_deleting_dtor {
// TESRegionDataSound_scalar_deleting_dtor: TESRegionDataSound, virtual function slot 0 (the deleting destructor). Clears
// the region sounds, destroys the sound array, runs the TESRegionData teardown, then returns the
// object to its pool when bit 0 of a_flags asks for it.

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

// @f4 0x140290540  bscore/BSTArray.inl:584
struct TESRegionSound;
template unsigned int BSTArray<TESRegionSound*, BSTArrayHeapAllocator>::Add(TESRegionSound* const&);

// @f4 0x1402905a0  bscore/BSTArray.inl:731
struct TESRegionSound;
template unsigned int BSTArray<TESRegionSound*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x1402905e0  bscore/BSTArray.inl:1188
struct TESRegionSound;
template void BSTArray<TESRegionSound*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140290640  bscore/BSTArray.inl:1478
struct TESRegionSound;
template void BSTArray<TESRegionSound*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140290680  bscore/BSTArray.inl:1040
struct TESRegionSound;
template void BSTArray<TESRegionSound*, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);

// @f4 0x1402906e0  bscore/BSTArray.inl:1076
namespace ns_BSTArray_TESRegionSound_BSTArrayHeapAllocator_RemoveAt {
struct BSTArrayIterator_TESRegionSound_ptr {
    BSTArrayIterator_TESRegionSound_ptr(void** p) : pCurrent(p) {}
    BSTArrayIterator_TESRegionSound_ptr(const BSTArrayIterator_TESRegionSound_ptr& other) : pCurrent(other.pCurrent) {}
    ~BSTArrayIterator_TESRegionSound_ptr() {}

    void** pCurrent;
};

struct PointerArray {
    BSTArrayIterator_TESRegionSound_ptr BSTArray_TESRegionSound_BSTArrayHeapAllocator_RemoveAt(BSTArrayIterator_TESRegionSound_ptr pos);

    uint32_t IndexOf(BSTArrayIterator_TESRegionSound_ptr it) { return (uint32_t)(it.pCurrent - Data()); }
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

BSTArrayIterator_TESRegionSound_ptr PointerArray::BSTArray_TESRegionSound_BSTArrayHeapAllocator_RemoveAt(BSTArrayIterator_TESRegionSound_ptr aWhere)
{
    uint32_t index = IndexOf(aWhere);
    RemoveAt(index);
    if (base.size == 0) {
        return BSTArrayIterator_TESRegionSound_ptr(0);
    }
    return BSTArrayIterator_TESRegionSound_ptr(Data() + index);
}
}   // namespace ns_BSTArray_TESRegionSound_BSTArrayHeapAllocator_RemoveAt

// @f4 0x140290780  bscore/BSTArray.inl:1121
namespace ns_BSTArray_TESRegionSound_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator {
struct BSTArrayIterator_TESRegionSound_ptr {
    BSTArrayIterator_TESRegionSound_ptr(void** p) : pCurrent(p) {}
    BSTArrayIterator_TESRegionSound_ptr(const BSTArrayIterator_TESRegionSound_ptr& other) : pCurrent(other.pCurrent) {}
    ~BSTArrayIterator_TESRegionSound_ptr() {}

    void** pCurrent;
};

struct PointerArray {
    BSTArrayIterator_TESRegionSound_ptr BSTArray_TESRegionSound_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(BSTArrayIterator_TESRegionSound_ptr pos);

    uint32_t IndexOf(BSTArrayIterator_TESRegionSound_ptr it) { return (uint32_t)(it.pCurrent - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

BSTArrayIterator_TESRegionSound_ptr PointerArray::BSTArray_TESRegionSound_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(BSTArrayIterator_TESRegionSound_ptr aWhere)
{
    uint32_t index = IndexOf(aWhere);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(void*));
    if (--base.size == 0) {
        return BSTArrayIterator_TESRegionSound_ptr(0);
    }
    return BSTArrayIterator_TESRegionSound_ptr(Data() + index);
}
}   // namespace ns_BSTArray_TESRegionSound_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator

// @f4 0x140290810  bscore/BSTArray.inl:1146
struct TESRegionSound;
template void BSTArray<TESRegionSound*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140290870  bscore/BSTArray.inl:451
struct TESRegionSound;
template bool BSTArray<TESRegionSound*, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
