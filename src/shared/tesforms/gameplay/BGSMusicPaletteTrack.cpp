// Functions of shared/tesforms/gameplay/BGSMusicPaletteTrack in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x1404b7150
namespace ns_BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_ForEach_InitTrackFunctor {
class TESFile;

class TESForm
{
public:
    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formId, TESFile* file);

    virtual ~TESForm();
    char pad08[0x20 - 0x8];
};

class FormSecondBase
{
public:
    virtual void Slot0();
    char pad08[0x10 - 0x8];
};

class FormWithSecondBase : public TESForm, public FormSecondBase
{
};

TESForm* TESForm_GetFormByNumericID(uint32_t formId);

union FormRef
{
    uint64_t raw;
    uint32_t id;
    TESForm* first;
    FormSecondBase* form;
};

struct FormRefArray
{
    FormRef* data;    // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    FormRef* begin() { return size == 0 ? 0 : data; }
    FormRef* end() { return size == 0 ? 0 : data + size; }
};

int BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_ForEach_InitTrackFunctor(FormRefArray* array, TESForm** ownerPtr)
{
    FormRef* it = array->begin();
    FormRef* last = array->end();
    for (; it != last; ++it)
    {
        TESForm* form = it->first;
        if (form)
        {
            TESForm* owner = *ownerPtr;
            uint32_t id = (uint32_t)(uint64_t)form;
            if (id && owner)
            {
                TESForm::AddCompileIndex(id, owner->GetFile(-1));
                form = TESForm_GetFormByNumericID(id);
            }
            it->form = static_cast<FormWithSecondBase*>(form);
        }
    }
    return 1;
}
}   // namespace ns_BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_ForEach_InitTrackFunctor

// @f4 0x1404b71f0
namespace ns_BGSMusicPaletteTrack_ForEachPlayingSubTrack_FinishFunctor {
struct Element
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020(uint8_t flag, float value) = 0;
};

struct Entry
{
    Element** elements;
    uint8_t unknown008[0x10];
};

struct Source
{
    uint8_t flag;
    uint8_t unknown001[3];
    float value;
};

struct Object
{
    uint8_t unknown000[0x18];
    Entry entries[3];
    uint32_t indices[3];
};

void BGSMusicPaletteTrack_ForEachPlayingSubTrack_FinishFunctor(Object* object, const Source* source)
{
    for (uint32_t i = 0; i < 3; ++i)
    {
        uint32_t index = object->indices[i];
        if ((int32_t)index >= 0)
        {
            uint8_t flag = source->flag;
            float value = source->value;
            Entry* entry = &object->entries[i];
            Element* element = entry->elements[index];
            element->unknown020(flag, value);
        }
    }
}
}   // namespace ns_BGSMusicPaletteTrack_ForEachPlayingSubTrack_FinishFunctor

// @f4 0x1404b7260
namespace ns_BGSMusicPaletteTrack_ForEachPlayingSubTrack_PauseFunctor {
struct SelectableEntry {
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Activate();
};

struct EntryGroup {
    SelectableEntry** entries;
    size_t count;
    size_t capacity;
};

struct EntrySelection {
    EntryGroup defaultGroup;
    EntryGroup groups[3];
    int32_t activeIndices[3];

    void BGSMusicPaletteTrack_ForEachPlayingSubTrack_PauseFunctor();
};

void EntrySelection::BGSMusicPaletteTrack_ForEachPlayingSubTrack_PauseFunctor()
{
    for (size_t group = 0; group < 3; ++group) {
        const int32_t index = activeIndices[group];
        if (index >= 0) {
            groups[group].entries[static_cast<uint32_t>(index)]->Activate();
        }
    }
}
}   // namespace ns_BGSMusicPaletteTrack_ForEachPlayingSubTrack_PauseFunctor

// @f4 0x1404b72c0
namespace ns_BGSMusicPaletteTrack_ForEachPlayingSubTrack_PlayFunctor {
struct ComponentBase {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
};

struct ComponentSlot {
    int32_t index;
};

struct ComponentEntry {
    ComponentBase** items;
    uint64_t unk08;
    uint64_t unk10;
};

struct ComponentOwner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    ComponentEntry entries[3];
    int32_t slots[3];
};

void BGSMusicPaletteTrack_ForEachPlayingSubTrack_PlayFunctor(ComponentOwner* owner)
{
    ComponentEntry* entry = owner->entries;
    int32_t* slot = owner->slots;
    uint64_t remaining = 3;
    do {
        int32_t index = *slot;
        if (index >= 0) {
            uint32_t unsignedIndex = (uint32_t)index;
            ComponentBase* component = entry->items[unsignedIndex];
            component->unk10();
        }
        ++slot;
        ++entry;
        --remaining;
    } while (remaining != 0);
}
}   // namespace ns_BGSMusicPaletteTrack_ForEachPlayingSubTrack_PlayFunctor

// @f4 0x1404b7320
namespace ns_BGSMusicPaletteTrack_ForEachSubTrack_InitTrackFunctor {
struct PluginFile;
struct TrackLoadContext
{
    void* fileGroup;
};

struct MusicTrack
{
    const void* vtable;
    uint32_t status;
    uint32_t flags;
    float duration;
    float fadeTime;
};

struct FormHeader
{
    const void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadState;
    uint8_t formType;
};

struct MusicTrackForm
{
    FormHeader form;
    MusicTrack track;
};

struct TrackArrayStorage
{
    MusicTrack** entries;
    uint32_t capacity;
};

struct TrackArray
{
    TrackArrayStorage storage;
    uint32_t count;

    MusicTrack** Begin() const
    {
        return !count ? 0 : storage.entries;
    }

    MusicTrack** End() const
    {
        return !count ? 0 : storage.entries + count;
    }
};

struct TrackCollection
{
    MusicTrack track;
    TrackArray layers[3];
};

PluginFile* TESForm_GetFile(void* fileGroup, int32_t fileIndex);
void TESForm_AddCompileIndex(uint32_t* formId, PluginFile* file);
MusicTrackForm* TESForm_GetFormByNumericID(uint32_t formId);

inline MusicTrackForm* ResolveTrack(MusicTrackForm* form, void* fileGroup)
{
    uint32_t formId = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(form));
    if (formId && fileGroup)
    {
        TESForm_AddCompileIndex(&formId, TESForm_GetFile(fileGroup, -1));
        return TESForm_GetFormByNumericID(formId);
    }
    return form;
}

void BGSMusicPaletteTrack_ForEachSubTrack_InitTrackFunctor(TrackCollection* collection, const TrackLoadContext* context)
{
    for (size_t layer = 0; layer < 3; ++layer)
    {
        const TrackArray& tracks = collection->layers[layer];
        MusicTrack** entry = tracks.Begin();
        MusicTrack** end = tracks.End();
        for (; entry != end; ++entry)
        {
            if (*entry)
            {
                MusicTrackForm* form = ResolveTrack(reinterpret_cast<MusicTrackForm*>(*entry), context->fileGroup);
                *entry = form ? &form->track : 0;
            }
        }
    }
}
}   // namespace ns_BGSMusicPaletteTrack_ForEachSubTrack_InitTrackFunctor

// @f4 0x1404b73d0
namespace ns_BSTScatterTableBase_KillTable_void_u_int_IBSTCreator_BSIMusicTrack_bool {
typedef void (*VisitFn)(void* key, void* val);

void BSTScatterTableBase_KillTable_void_u_int_IBSTCreator_BSIMusicTrack_bool(void* self, VisitFn fn, bool resetCount)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* entries = *reinterpret_cast<uint8_t**>(base + 0xd8);
    if (entries != nullptr) {
        uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
        while (cap != 0) {
            --cap;
            if (*reinterpret_cast<void**>(entries + 0x10) != nullptr) {
                fn(entries, entries + 0x8);
                *reinterpret_cast<void**>(entries + 0x10) = nullptr;
            }
            entries += 0x18;
        }
        if (resetCount) {
            *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
            *reinterpret_cast<void**>(base + 0xd8) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
    }
    uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
    *reinterpret_cast<uint32_t*>(base + 0x8) = cap;
    *reinterpret_cast<uint32_t*>(base + 0xc) = cap;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_u_int_IBSTCreator_BSIMusicTrack_bool

// @f4 0x1404b7460
namespace ns_BSTScatterTableKernel_SetAt_BGSMusicPaletteTrack {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSMusicPaletteTrack(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BGSMusicPaletteTrack(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSMusicPaletteTrack(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSMusicPaletteTrack

// @f4 0x1404b75d0
namespace ns_BSTScatterTableBase_SetAtImpl_BGSMusicPaletteTrack {
// BSTScatterTableBase_SetAtImpl_BGSMusicPaletteTrack: inserts a key and its value into a scatter table keyed by 32-bit values that keeps its entries in a
// fixed block inside the table, growing the table until the insertion succeeds.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);  // the engine's hash of a 32-bit key

inline uint32_t HashKey(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    return hash;
}

// A BSTScatterTable with a fixed in-place allocator (field names after CommonLibF4); a private stand-in until
// include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        uint32_t key;
        uint64_t value;
        Entry* next;
    };

    // Inserts into a table with room; false when it has none. The last argument is a one-byte out flag that
    // this callee leaves unset.
    bool BSTScatterTableKernel_SetAt_BGSMusicPaletteTrack(Entry* table, uint32_t hash, const uint32_t& key, const uint64_t& value, bool& flag);
    void BSTScatterTableBase_Rehash_BGSMusicPaletteTrack();  // grows the table
    void BSTScatterTableBase_SetAtImpl_BGSMusicPaletteTrack(const uint32_t& key, const uint64_t& value, bool& flag);

    unsigned char unknown000[0xd8];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_SetAtImpl_BGSMusicPaletteTrack(const uint32_t& key, const uint64_t& value, bool& flag)
{
    uint32_t hash = HashKey(key);
    while (!BSTScatterTableKernel_SetAt_BGSMusicPaletteTrack(entries, hash, key, value, flag))
        BSTScatterTableBase_Rehash_BGSMusicPaletteTrack();
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSMusicPaletteTrack

// @f4 0x1404b7680
namespace ns_AutoRegisterCreator_ctor_BGSMusicPaletteTrack {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSMusicPaletteTrack, BSIMusicTrack>, BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>>
extern const void* const AutoRegisterFactory_vftable_13;
// vtable of AutoRegisterCreator<BGSMusicPaletteTrack, BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>>
extern const void* const AutoRegisterCreator_vftable_12;

void* BSTSingletonImplicit_QInstance_BGSMusicPaletteTrack();
void BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_BSIMusicTrack(void* creators, const unsigned int& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSMusicPaletteTrack, BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the BSIMusicTrack
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSMusicPaletteTrack(const void** creator, const unsigned int& key)
{
    *creator = &AutoRegisterFactory_vftable_13;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_BSIMusicTrack(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSMusicPaletteTrack()) + 8, key, &self);
    *creator = &AutoRegisterCreator_vftable_12;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSMusicPaletteTrack

// @f4 0x1404b76d0
namespace ns_AutoRegisterFactory_ctor_BGSMusicPaletteTrack {
struct MusicPaletteFactory
{
    const void* vtable;
};

struct MusicTrackCreatorMap;
struct MusicTrackFactoryManager
{
    void* managerState;
    MusicTrackCreatorMap* CreatorMap()
    {
        return reinterpret_cast<MusicTrackCreatorMap*>(this + 1);
    }
};

extern const void* const AutoRegisterFactory_vftable_13[];
MusicTrackFactoryManager* BSTSingletonImplicit_QInstance_BGSMusicPaletteTrack();
void BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_BSIMusicTrack(MusicTrackCreatorMap* map, const uint32_t& key, MusicPaletteFactory* const* creator);

MusicPaletteFactory* AutoRegisterFactory_ctor_BGSMusicPaletteTrack(MusicPaletteFactory* factory, const uint32_t& key)
{
    factory->vtable = AutoRegisterFactory_vftable_13;
    MusicPaletteFactory* creator = factory;
    MusicTrackFactoryManager* manager = BSTSingletonImplicit_QInstance_BGSMusicPaletteTrack();
    BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_BSIMusicTrack(manager->CreatorMap(), key, &creator);
    return factory;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSMusicPaletteTrack

// @f4 0x1404b7720
namespace ns_BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_ctor

// @f4 0x1404b7920
namespace ns_BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_dtor {
struct BSIMusicTrack;  // BSIMusicTrack
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSIMusicTrack*, BSTArrayHeapAllocator>
struct BSIMusicTrackPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSIMusicTrackPtrArray::BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_dtor

// @f4 0x1404b79d0
namespace ns_BSTScatterTableBase_dtor_BGSMusicPaletteTrack {
// One 0x18-byte record of the owner's table.
struct Record {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

// Owner layout as used here.
struct Owner {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint8_t unk_10[0xc8];
    Record* records;
};

extern void BSTScatterTableKernel_NoOpFunctor_u_int_IBSTCreator_BSIMusicTrack(Record* record, uint64_t* payload);

// Releases each record that holds a pointer, then empties the table.
void BSTScatterTableBase_dtor_BGSMusicPaletteTrack(Owner* owner) {
    Record* records = owner->records;
    if (records != 0) {
        uint32_t remaining = owner->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (records->field_10 != 0) {
                    BSTScatterTableKernel_NoOpFunctor_u_int_IBSTCreator_BSIMusicTrack(records, &records->field_08);
                    records->field_10 = 0;
                }
                ++records;
            } while (remaining != 0);
        }
        owner->count = 0;
        owner->field_08 = 0;
        owner->records = 0;
    } else {
        owner->count = 0;
        owner->field_08 = 0;
    }
    owner->field_0c = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSMusicPaletteTrack

// @f4 0x1404b7ac0
namespace ns_BGSMusicPaletteTrack_dtor {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
    uint8_t pad14[0x4];
};

void BGSMusicTrack_dtor(void*);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(Object2*);
void BSTArrayHeapAllocator_dtor(Object2*);

void BGSMusicPaletteTrack_dtor(Object* apArg1)
{
    Object2* sub = (Object2*)&apArg1->m60;
    int cur2 = 2;
    do
    {
        --sub;
        if (sub->m0 != 0)
        {
            BSTArrayHeapAllocator_Deallocate(sub);
            sub->m10 = 0;
        }
        BSTArrayBase_dtor(&sub->m10);
        BSTArrayHeapAllocator_dtor(sub);
        cur2 = cur2 - 1;
    } while ((cur2) >= 0);
    BGSMusicTrack_dtor(apArg1);
}
}   // namespace ns_BGSMusicPaletteTrack_dtor

// @f4 0x1404b7b90
namespace ns_FinishFunctor_operator_call {
class FinishFunctor_operator_call_Target
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Set(uint8_t index, float value); // 0x20
};

// Reasoned: functor; applies the (index, value) pair to the target; continues.
struct FinishFunctor_operator_call_Functor
{
    int32_t FinishFunctor_operator_call(FinishFunctor_operator_call_Target** target);

    uint8_t index; // 0x00
    float   value; // 0x04
};

int32_t FinishFunctor_operator_call_Functor::FinishFunctor_operator_call(FinishFunctor_operator_call_Target** target)
{
    (*target)->Set(index, value);
    return 1;
}
}   // namespace ns_FinishFunctor_operator_call

// @f4 0x1404b7bc0
namespace ns_InitTrackFunctor_operator_call {
// The shared two-word header of a music track form: vtable pointer and status.  src: PDB 1.10.155
struct BSIMusicTrack {
    void *__vftable;
    int eTrackStatus;
};

struct TESForm;
struct TESFile;

TESFile *TESForm_GetFile(TESForm *pOwner, int a_fileIndex);
void TESForm_AddCompileIndex(uint32_t *puiFormID, TESFile *pFile);
TESForm *TESForm_GetFormByNumericID(uint32_t uiFormID);

namespace {
// Resolves a stored track form and replaces the entry with the track object.  src: PDB 1.10.155
struct InitTrackFunctor {
    TESForm *pOwner;  // src: PDB 1.10.155

    int operator()(BSIMusicTrack **apTrack);
};
}  // namespace

int InitTrackFunctor::operator()(BSIMusicTrack **apTrack)
{
    BSIMusicTrack *pTrack = *apTrack;
    if (pTrack != nullptr) {
        TESForm *pOwner = this->pOwner;
        uint32_t uiTrackID = (uint32_t)(uintptr_t)pTrack;
        if (uiTrackID != 0 && pOwner != nullptr) {
            TESFile *pFile = TESForm_GetFile(pOwner, -1);
            TESForm_AddCompileIndex(&uiTrackID, pFile);
            pTrack = (BSIMusicTrack *)TESForm_GetFormByNumericID(uiTrackID);
        }
        *apTrack = pTrack != nullptr ? pTrack + 2 : pTrack;
    }
    return 1;
}
}   // namespace ns_InitTrackFunctor_operator_call

// @f4 0x1404b7c40
namespace ns_PauseFunctor_operator_call {
struct Arg1;
class Type1_0;

struct Arg1
{
	Type1_0* p0;
};

class Type1_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
};

unsigned int PauseFunctor_operator_call(void*, Arg1* apArg1)
{
	apArg1->p0->V3();
	return 1;
}
}   // namespace ns_PauseFunctor_operator_call

// @f4 0x1404b7c60
namespace ns_PlayFunctor_operator_call {
struct Arg1;
class Type1_0;

struct Arg1
{
	Type1_0* p0;
};

class Type1_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
};

unsigned int PlayFunctor_operator_call(void*, Arg1* apArg1)
{
	apArg1->p0->V2();
	return 1;
}
}   // namespace ns_PlayFunctor_operator_call

// @f4 0x1404b7c80
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSMusicPaletteTrack {
class BSIMusicTrack;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSMusicPaletteTrack, BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSIMusicTrack>* AutoRegisterCreator_BGSMusicPaletteTrack_ScalarDeletingDestructor(IBSTCreator<BSIMusicTrack>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSIMusicTrack>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSMusicPaletteTrack

// @f4 0x1404b7cd0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSMusicPaletteTrack {
class BSIMusicTrack;

template <class Product>
struct IBSTCreator
{
    virtual ~IBSTCreator() {}
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

IBSTCreator<BSIMusicTrack>* AutoRegisterFactory_scalar_deleting_dtor_BGSMusicPaletteTrack(IBSTCreator<BSIMusicTrack>* creator, unsigned int flags)
{
    creator->IBSTCreator<BSIMusicTrack>::~IBSTCreator();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, creator, false);
    }
    return creator;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSMusicPaletteTrack

// @f4 0x1404b7d20
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSMusicPaletteTrack {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

class BSIMusicTrack;

// Factory interface that creates objects of a base type.  src: RTTI
template <class Base>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
    virtual Base* Create() = 0;
};

// Creator of the music palette track (BSTDerivedCreator, RTTI).
class MusicPaletteTrackCreator : public IBSTCreator<BSIMusicTrack>
{
public:
    BSIMusicTrack* Create();

    MusicPaletteTrackCreator* BSTDerivedCreator_scalar_deleting_dtor_BGSMusicPaletteTrack(uint32_t flags);
};

// Deleting destructor: tears down to the creator interface and frees the object when asked to.
MusicPaletteTrackCreator* MusicPaletteTrackCreator::BSTDerivedCreator_scalar_deleting_dtor_BGSMusicPaletteTrack(uint32_t flags)
{
    this->IBSTCreator<BSIMusicTrack>::~IBSTCreator();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSMusicPaletteTrack

// @f4 0x1404b7d70
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSMusicPaletteTrack {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<uint, IBSTCreator<BSIMusicTrack>*>: one slot of the hash table.
struct UintIBSTCreatorBSIMusicTrackEntry {
    uint32_t key;
    void* value;
    UintIBSTCreatorBSIMusicTrackEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintIBSTCreatorBSIMusicTrackEntry* BSTScatterTableEntry_scalar_deleting_dtor_BGSMusicPaletteTrack(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintIBSTCreatorBSIMusicTrackEntry* UintIBSTCreatorBSIMusicTrackEntry::BSTScatterTableEntry_scalar_deleting_dtor_BGSMusicPaletteTrack(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSMusicPaletteTrack

// @f4 0x1404b7dc0
namespace ns_IBSTCreator_BSIMusicTrack_scalar_deleting_dtor {
class BSIMusicTrack;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI (IBSTCreator<BSIMusicTrack> vtable slot 0, the scalar deleting destructor)
IBSTCreator<BSIMusicTrack>* IBSTCreator_BSIMusicTrack_ScalarDeletingDestructor(IBSTCreator<BSIMusicTrack>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSIMusicTrack>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_IBSTCreator_BSIMusicTrack_scalar_deleting_dtor

// @f4 0x1404b7e10
namespace ns_BGSMusicPaletteTrack_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSMusicPaletteTrack_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSMusicPaletteTrack_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSMusicPaletteTrack_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSMusicPaletteTrack_scalar_deleting_dtor

// @f4 0x1404b7e70
namespace ns_BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_Add {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_Add(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace ns_BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_Add

// @f4 0x1404b7ed0
namespace ns_BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_AddUninitialized {
struct BSIMusicTrack;  // BSIMusicTrack

// BSTArray<BSIMusicTrack*, BSTArrayHeapAllocator>
struct BSIMusicTrackPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSIMusicTrackPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSIMusicTrack*));
}
}   // namespace ns_BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1404b7f20
namespace ns_BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_Clear {
struct BSIMusicTrack;  // BSIMusicTrack

// BSTArray<BSIMusicTrack*, BSTArrayHeapAllocator>
struct BSIMusicTrackPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSIMusicTrackPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_Clear

// @f4 0x1404b7f70
namespace ns_BSTDerivedCreator_BGSMusicPaletteTrack_BSIMusicTrack_Create {
class MemoryManager;
class BGSMusicPaletteTrack;
class BSIMusicTrack;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSMusicPaletteTrack* BGSMusicPaletteTrack_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSMusicPaletteTrack, BSIMusicTrack> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSMusicPaletteTrack* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSMusicPaletteTrack* BSTDerivedCreator<BGSMusicPaletteTrack, BSIMusicTrack>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x88;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BGSMusicPaletteTrack_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_BGSMusicPaletteTrack_BSIMusicTrack_Create

// @f4 0x1404b7fd0
#pragma push_macro("BSIMusicTrack_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_BGSMusicPaletteTrack_BSIMusicTrack_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSIMusicTrack_DESTRUCTOR_DECLARED
#define BSIMusicTrack_DESTRUCTOR_DECLARED
class BSIMusicTrack {
public:
    virtual ~BSIMusicTrack();
};
#endif

void BSTDerivedCreator_BGSMusicPaletteTrack_BSIMusicTrack_Destroy(void*, BSIMusicTrack* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_BGSMusicPaletteTrack_BSIMusicTrack_Destroy
#pragma pop_macro("BSIMusicTrack_DESTRUCTOR_DECLARED")

// @f4 0x1404b7ff0
namespace ns_BSTScatterTableKernel_DestructEntry_BGSMusicPaletteTrack {
void BSTScatterTableKernel_DestructEntry_BGSMusicPaletteTrack(void* rcx)
{
    *(void**)((char*)rcx + 0x10) = nullptr;
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_BGSMusicPaletteTrack

// @f4 0x1429cffd0
namespace ns_init_registerBGSMusicPaletteTrack {
extern uint32_t uiPaletteClassKey;
extern void* registerBGSMusicPaletteTrack;
extern char AutoRegisterFactory_vftable_13;
extern char AutoRegisterCreator_vftable_12;
extern char atexit_registerBGSMusicPaletteTrack;

struct Registry {
    uint8_t pad_00[0xd8];
    void* table;
};

void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* id, const char* name, int flag_a, int flag_b);
void* BSTSingletonImplicit_QInstance_BGSMusicPaletteTrack();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flag);
bool BSTScatterTableKernel_SetAt_BGSMusicPaletteTrack(Registry* registry, void* table, uint32_t key, uint32_t* id, void** factory, void* result);
void BSTScatterTableBase_Rehash_BGSMusicPaletteTrack(Registry* registry);
int atexit_atonexit(void* function);

// Registers a creator with the factory manager during static initialisation.
int init_registerBGSMusicPaletteTrack() {
    if (uiPaletteClassKey == 0) {
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&uiPaletteClassKey, "BGSMusicPaletteTrack", 0, 0);
    }
    {
        uint8_t result;
        uint32_t id = uiPaletteClassKey;
        registerBGSMusicPaletteTrack = &AutoRegisterFactory_vftable_13;
        void* factory = &registerBGSMusicPaletteTrack;
        Registry* registry = reinterpret_cast<Registry*>(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSMusicPaletteTrack()) + 8);
        uint32_t key;
        BSCRC32_GenerateCRC_u_int_u_int_u_int(&key, id, 0);
        uint32_t hash = key;
        while (!BSTScatterTableKernel_SetAt_BGSMusicPaletteTrack(registry, registry->table, hash, &id, &factory, &result)) {
            BSTScatterTableBase_Rehash_BGSMusicPaletteTrack(registry);
        }
    }
    registerBGSMusicPaletteTrack = &AutoRegisterCreator_vftable_12;
    return atexit_atonexit(&atexit_registerBGSMusicPaletteTrack);
}
}   // namespace ns_init_registerBGSMusicPaletteTrack

// @f4 0x142b6bc50
namespace ns_atexit_BSTSingletonImplicit_instance_BGSMusicPaletteTrack {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char instance_at_8_BGSMusicPaletteTrack;
void BSTScatterTableBase_dtor_BGSMusicPaletteTrack(void *object);

void atexit_BSTSingletonImplicit_instance_BGSMusicPaletteTrack() { BSTScatterTableBase_dtor_BGSMusicPaletteTrack(&instance_at_8_BGSMusicPaletteTrack); }
}   // namespace ns_atexit_BSTSingletonImplicit_instance_BGSMusicPaletteTrack

// @f4 0x142b6bc60
namespace ns_atexit_registerBGSMusicPaletteTrack {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_BSIMusicTrack_vftable;
extern void* registerBGSMusicPaletteTrack;

void atexit_registerBGSMusicPaletteTrack()
{
    registerBGSMusicPaletteTrack = &IBSTCreator_BSIMusicTrack_vftable;
}
}   // namespace ns_atexit_registerBGSMusicPaletteTrack
