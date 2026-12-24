// Functions of shared/tesforms/gameplay/BGSMusicPaletteTrack in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include <new>
#include "BSTArray.h"
#include <Windows.h>
#include <windows.h>
#include <stddef.h>
#include <stdint.h>
#include "BSFixedString.h"
#include <intrin.h>
#include <stdlib.h>
#include "MemoryManager.h"

// @f4 0x1404b68f0
namespace ns_BGSMusicPaletteTrack_GetTrackTypeS {
extern int uiPaletteClassKey;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int BGSMusicPaletteTrack_GetTrackTypeS()
{
    if (uiPaletteClassKey == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&uiPaletteClassKey, "BGSMusicPaletteTrack", 0, 0);
    }
    return uiPaletteClassKey;
}
}   // namespace ns_BGSMusicPaletteTrack_GetTrackTypeS

// @f4 0x1404b6930
namespace ns_BGSMusicPaletteTrack_ctor {
struct TrackArray
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase count;
};

struct Object
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    TrackArray arrays[3];
    uint32_t field60;
    uint32_t field64;
    uint32_t field68;
    uint32_t field6c;
    uint32_t field70;
    uint64_t field78;
    uint64_t field80;
};

extern void* BGSMusicPaletteTrack_vftable[];

extern "C" void BGSMusicTrack_ctor(Object* object);
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* storage);
void BSTArrayBase_ctor(BSTArrayBase* count);

Object* BGSMusicPaletteTrack_ctor(Object* object)
{
    BGSMusicTrack_ctor(object);
    object->vtable = BGSMusicPaletteTrack_vftable;
    TrackArray* array = object->arrays;
    int index = 2;
    do {
        BSTArrayHeapAllocator_ctor(&array->storage);
        BSTArrayBase_ctor(&array->count);
        ++array;
    } while (--index >= 0);
    object->field6c = 0;
    object->field70 = 0;
    object->field78 = 0;
    object->field80 = 0;
    (&object->field60)[0] = (uint32_t)-1;
    object->field64 = (uint32_t)-1;
    Object* result = object;
    object->field68 = (uint32_t)-1;
    return result;
}
}   // namespace ns_BGSMusicPaletteTrack_ctor

// @f4 0x1404b6ca0
namespace ns_BGSMusicPaletteTrack_DoUpdate {
namespace BSAudioUtil {
unsigned int SecondsToMilliseconds(float seconds);
}

class BSIMusicTrack
{
protected:
    enum PlaybackState { Playing = 1, Paused, Finishing, Finished };

    virtual ~BSIMusicTrack();
    virtual void DoUpdate();
    virtual void DoPlay();
    virtual void DoPause();
    virtual void DoFinish(bool immediate, float fadeOut);
    virtual void DoSetDucking(float ducking);
    virtual void DoClearDucking();
    virtual float GetDuration() const;
    virtual PlaybackState GetPlaybackState() const;

    PlaybackState m_playbackState;

public:
    void Update() { DoUpdate(); }
    void Play() { DoPlay(); }
    void Finish(bool immediate, float fadeOut) { DoFinish(immediate, fadeOut); }
    PlaybackState PlaybackStatus() const { return GetPlaybackState(); }
};

class TESForm;
class TESCondition;
class BGSMusicTrack : public BSIMusicTrack
{
public:
    virtual void InitItem(TESForm* form);

private:
    TESCondition* m_conditions;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](unsigned int index) const { return static_cast<const T*>(this->data)[index]; }
};

namespace BGSMusicUtil {
bool PickRandomTrack(unsigned int& index, const BSTArray<BSIMusicTrack*>& tracks, bool excludeCurrent,
                     unsigned int currentIndex);
}

class BGSMusicPaletteTrack : public BGSMusicTrack
{
private:
    void DoUpdate() override;

    BSTArray<BSIMusicTrack*> m_tracks[3];
    int m_trackIndices[3];
    float m_duration;
    float m_fadeOut;
    uint64_t m_startTime;
};

// src: PC_PDB_2019 0x1404b6ca0
void BGSMusicPaletteTrack::DoUpdate()
{
    const unsigned int duration = BSAudioUtil::SecondsToMilliseconds(m_duration);
    if (GetPlaybackState() != Finishing && GetPlaybackState() != Finished) {
        for (int group = 0; group < 3; ++group) {
            int& currentIndex = m_trackIndices[group];
            bool selectTrack;
            if (currentIndex >= 0) {
                m_tracks[group][currentIndex]->Update();
                selectTrack = m_tracks[group][currentIndex]->PlaybackStatus() == Finished;
            } else {
                selectTrack = true;
            }
            unsigned int nextIndex = -1;
            if (selectTrack && BGSMusicUtil::PickRandomTrack(nextIndex, m_tracks[group], m_tracks[group].size > 1,
                                                            currentIndex)) {
                currentIndex = nextIndex;
                m_tracks[group][currentIndex]->Play();
            }
        }
        if (GetPlaybackState() == Playing) {
            const uint64_t now = GetTickCount64();
            const unsigned int fadeOut = BSAudioUtil::SecondsToMilliseconds(m_fadeOut);
            if (now - m_startTime > duration - fadeOut)
                Finish(false, m_fadeOut);
        }
    } else if (GetPlaybackState() == Finishing && GetTickCount64() - m_startTime > duration) {
        m_playbackState = Finished;
    }
}
}   // namespace ns_BGSMusicPaletteTrack_DoUpdate

// @f4 0x1404b6e10
namespace ns_BGSMusicPaletteTrack_DoPlay {
extern "C" __declspec(dllimport) uint64_t __stdcall GetTickCount64();

struct TimedSequence;
struct SequenceItem;

struct SequenceItemMethods
{
    void* lifetimeMethods[2];
    void (*Start)(SequenceItem* item);
};

struct SequenceItem
{
    const SequenceItemMethods* methods;
};

struct SequenceTrack
{
    SequenceItem** items;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

struct TimedSequenceMethods
{
    void* sequenceMethods[8];
    uint32_t (*GetState)(TimedSequence* sequence);
};

struct TimedSequence
{
    const TimedSequenceMethods* methods;
    uint32_t state;
    uint32_t sequenceFlags;
    void* owner;
    SequenceTrack tracks[3];
    int32_t activeIndices[3];
    void* callback;
    uint64_t elapsed;
    uint64_t startedAt;
};

bool BGSMusicUtil_PickRandomTrack(int32_t* selected, SequenceTrack* track, bool multiple, int32_t previous);

void BGSMusicPaletteTrack_DoPlay(TimedSequence* sequence)
{
    const uint64_t now = GetTickCount64();
    if (sequence->methods->GetState(sequence) == 2)
    {
        sequence->elapsed += now - sequence->startedAt;
    }
    else
    {
        int32_t selected = -1;
        for (uint32_t index = 0; index < 3; ++index)
        {
            const bool multiple = sequence->tracks[index].count > 1;
            int32_t& activeIndex = sequence->activeIndices[index];
            activeIndex = BGSMusicUtil_PickRandomTrack(&selected, &sequence->tracks[index], multiple, activeIndex)
                ? selected : -1;
        }
        sequence->elapsed = now;
    }

    for (uint32_t index = 0; index < 3; ++index)
    {
        const int32_t activeIndex = sequence->activeIndices[index];
        if (activeIndex >= 0)
        {
            SequenceItem* item = sequence->tracks[index].items[static_cast<uint32_t>(activeIndex)];
            item->methods->Start(item);
        }
    }
    sequence->state = 1;
}
}   // namespace ns_BGSMusicPaletteTrack_DoPlay

// @f4 0x1404b6f00
namespace ns_BGSMusicPaletteTrack_DoPause {
// Pauses the palette track: each of its three item lists pauses its selected item (when one is selected), then the
// pause time (GetTickCount64) is kept and the status becomes paused (2).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// A BSTArray's layout over the shared headers: its heap block, then its element count.
template <class T>
class BSTArray
{
public:
    T& operator[](uint32_t index) { return static_cast<T*>(allocator.data)[index]; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: CommonLibF4 FormComponents.h (slots 00-0A and member)
class BSIMusicTrack
{
public:
    virtual ~BSIMusicTrack();                                   // 00
    virtual void DoUpdate() = 0;                                // 01
    virtual void DoPlay() = 0;                                  // 02
    virtual void DoPause() = 0;                                 // 03
    virtual void DoFinish(bool immediate, float fadeTime) = 0;  // 04
    virtual float GetDurationImpl() const = 0;                  // 05
    virtual uint32_t GetType() const = 0;                       // 06
    virtual bool TestCanPlay() const;                           // 07
    virtual int32_t GetMusicStatus() const;                     // 08
    virtual void DoSetDuckingAttenuation(uint16_t ducking);     // 09
    virtual void DoClearDucking();                              // 0A

    int32_t trackStatus;   // 08 (MUSIC_STATUS)
};

// src: RTTI (BGSMusicTrack; BSIMusicTrack first)
class BGSMusicTrack : public BSIMusicTrack
{
public:
    unsigned char unknown010[0x8];
};

// src: RTTI (BGSMusicPaletteTrack; BGSMusicTrack first); its fields are named by their offset
class BGSMusicPaletteTrack : public BGSMusicTrack
{
public:
    void DoPause();   // src: CommonLibF4 FormComponents.h (BSIMusicTrack slot 03; vtable from the f4decomp symbol map)

    BSTArray<BSIMusicTrack*> unknown018[3];   // 018
    int32_t unknown060[3];                    // 060
    unsigned char unknown06C[0x14];
    uint64_t unknown080;                      // 080
};

void BGSMusicPaletteTrack::DoPause()
{
    for (uint32_t i = 0; i < 3; ++i)
    {
        if (unknown060[i] >= 0)
            unknown018[i][unknown060[i]]->DoPause();
    }
    unknown080 = GetTickCount64();
    trackStatus = 2;
}
}   // namespace ns_BGSMusicPaletteTrack_DoPause

// @f4 0x1404b6f80
namespace ns_BGSMusicPaletteTrack_DoFinish {
// Finishes the palette track: each of its three item lists finishes its selected item (when one is selected) with the
// same arguments, then the status becomes finished (3).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// A BSTArray's layout over the shared headers: its heap block, then its element count.
template <class T>
class BSTArray
{
public:
    T& operator[](uint32_t index) { return static_cast<T*>(allocator.data)[index]; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: CommonLibF4 FormComponents.h (slots 00-0A and member)
class BSIMusicTrack
{
public:
    virtual ~BSIMusicTrack();                                   // 00
    virtual void DoUpdate() = 0;                                // 01
    virtual void DoPlay() = 0;                                  // 02
    virtual void DoPause() = 0;                                 // 03
    virtual void DoFinish(bool immediate, float fadeTime) = 0;  // 04
    virtual float GetDurationImpl() const = 0;                  // 05
    virtual uint32_t GetType() const = 0;                       // 06
    virtual bool TestCanPlay() const;                           // 07
    virtual int32_t GetMusicStatus() const;                     // 08
    virtual void DoSetDuckingAttenuation(uint16_t ducking);     // 09
    virtual void DoClearDucking();                              // 0A

    int32_t trackStatus;   // 08 (MUSIC_STATUS)
};

// src: RTTI (BGSMusicTrack; BSIMusicTrack first)
class BGSMusicTrack : public BSIMusicTrack
{
public:
    unsigned char unknown010[0x8];
};

// src: RTTI (BGSMusicPaletteTrack; BGSMusicTrack first); its fields are named by their offset
class BGSMusicPaletteTrack : public BGSMusicTrack
{
public:
    void DoFinish(bool immediate, float fadeTime);   // src: CommonLibF4 FormComponents.h (BSIMusicTrack slot 04; vtable from the f4decomp symbol map)

    BSTArray<BSIMusicTrack*> unknown018[3];   // 018
    int32_t unknown060[3];                    // 060
    unsigned char unknown06C[0x14];
    uint64_t unknown080;                      // 080
};

void BGSMusicPaletteTrack::DoFinish(bool immediate, float fadeTime)
{
    for (uint32_t i = 0; i < 3; ++i)
    {
        if (unknown060[i] >= 0)
            unknown018[i][unknown060[i]]->DoFinish(immediate, fadeTime);
    }
    trackStatus = 3;
}
}   // namespace ns_BGSMusicPaletteTrack_DoFinish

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
namespace ns_BSTScatterTableBase_KillTable_BSIMusicTrack {
typedef void (*VisitFn)(void* key, void* val);

void BSTScatterTableBase_KillTable_BSIMusicTrack(void* self, VisitFn fn, bool resetCount)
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
}   // namespace ns_BSTScatterTableBase_KillTable_BSIMusicTrack

// @f4 0x1404b7460
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSIMusicTrack_BGSMusicPaletteTrack {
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BSIMusicTrack(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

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
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSIMusicTrack_BGSMusicPaletteTrack(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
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
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSIMusicTrack(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSIMusicTrack_BGSMusicPaletteTrack

// @f4 0x1404b75d0
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSMusicPaletteTrack {
// BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSMusicPaletteTrack: inserts a key and its value into a scatter table keyed by 32-bit values that keeps its entries in a
// fixed block inside the table, growing the table until the insertion succeeds.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);  // the engine's hash of a 32-bit key

inline uint32_t HashKey(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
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
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSIMusicTrack_BGSMusicPaletteTrack(Entry* table, uint32_t hash, const uint32_t& key, const uint64_t& value, bool& flag);
    void BSTScatterTableBase_Rehash_BSIMusicTrack();  // grows the table
    void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSMusicPaletteTrack(const uint32_t& key, const uint64_t& value, bool& flag);

    unsigned char unknown000[0xd8];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSMusicPaletteTrack(const uint32_t& key, const uint64_t& value, bool& flag)
{
    uint32_t hash = HashKey(key);
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSIMusicTrack_BGSMusicPaletteTrack(entries, hash, key, value, flag))
        BSTScatterTableBase_Rehash_BSIMusicTrack();
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSMusicPaletteTrack

// @f4 0x1404b7680
namespace ns_AutoRegisterCreator_ctor_BGSMusicPaletteTrack {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSMusicPaletteTrack, BSIMusicTrack>, BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>>
extern const void* const AutoRegisterFactory_vftable_BGSMusicPaletteTrack;
// vtable of AutoRegisterCreator<BGSMusicPaletteTrack, BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>>
extern const void* const AutoRegisterCreator_vftable_BGSMusicPaletteTrack;

void* BSTSingletonImplicit_QInstance_BSIMusicTrack();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSMusicPaletteTrack_2(void* creators, const unsigned int& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSMusicPaletteTrack, BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the BSIMusicTrack
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSMusicPaletteTrack(const void** creator, const unsigned int& key)
{
    *creator = &AutoRegisterFactory_vftable_BGSMusicPaletteTrack;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSMusicPaletteTrack_2(static_cast<char*>(BSTSingletonImplicit_QInstance_BSIMusicTrack()) + 8, key, &self);
    *creator = &AutoRegisterCreator_vftable_BGSMusicPaletteTrack;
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

extern const void* const AutoRegisterFactory_vftable_BGSMusicPaletteTrack[];
MusicTrackFactoryManager* BSTSingletonImplicit_QInstance_BSIMusicTrack();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSMusicPaletteTrack_2(MusicTrackCreatorMap* map, const uint32_t& key, MusicPaletteFactory* const* creator);

MusicPaletteFactory* AutoRegisterFactory_ctor_BGSMusicPaletteTrack(MusicPaletteFactory* factory, const uint32_t& key)
{
    factory->vtable = AutoRegisterFactory_vftable_BGSMusicPaletteTrack;
    MusicPaletteFactory* creator = factory;
    MusicTrackFactoryManager* manager = BSTSingletonImplicit_QInstance_BSIMusicTrack();
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSMusicPaletteTrack_2(manager->CreatorMap(), key, &creator);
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
namespace ns_BSTScatterTableBase_dtor_BSIMusicTrack {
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

extern void BSTScatterTableKernel_NoOpFunctor_BSIMusicTrack(Record* record, uint64_t* payload);

// Releases each record that holds a pointer, then empties the table.
void BSTScatterTableBase_dtor_BSIMusicTrack(Owner* owner) {
    Record* records = owner->records;
    if (records != 0) {
        uint32_t remaining = owner->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (records->field_10 != 0) {
                    BSTScatterTableKernel_NoOpFunctor_BSIMusicTrack(records, &records->field_08);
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
}   // namespace ns_BSTScatterTableBase_dtor_BSIMusicTrack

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
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSIMusicTrack {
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
    UintIBSTCreatorBSIMusicTrackEntry* BSTScatterTableEntry_scalar_deleting_dtor_BSIMusicTrack(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintIBSTCreatorBSIMusicTrackEntry* UintIBSTCreatorBSIMusicTrackEntry::BSTScatterTableEntry_scalar_deleting_dtor_BSIMusicTrack(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSIMusicTrack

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
namespace ns_BSTScatterTableKernel_DestructEntry_BSIMusicTrack {
void BSTScatterTableKernel_DestructEntry_BSIMusicTrack(void* rcx)
{
    *(void**)((char*)rcx + 0x10) = nullptr;
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_BSIMusicTrack

// @f4 0x1404b8000
namespace ns_BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_DestructItems

// @f4 0x1404b8010
namespace ns_BSIMusicTrack_DoClearDucking {
// Does nothing (an empty override or callback).
void BSIMusicTrack_DoClearDucking()
{
}
}   // namespace ns_BSIMusicTrack_DoClearDucking

// @f4 0x1404b8020
namespace ns_BSIMusicTrack_DoSetDuckingAttenuation {
// Does nothing (an empty override or callback).
void BSIMusicTrack_DoSetDuckingAttenuation()
{
}
}   // namespace ns_BSIMusicTrack_DoSetDuckingAttenuation

// @f4 0x1404b8030
namespace ns_BSIMusicTrack_Finish {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
};


void BSIMusicTrack_Finish(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s4();
    return;
}
}   // namespace ns_BSIMusicTrack_Finish

// @f4 0x1404b8040
namespace ns_BGSMusicPaletteTrack_GetDurationImpl {
// Base music track.  src: RTTI
class BGSMusicTrack {
public:
    virtual ~BGSMusicTrack();

    uint32_t state; // 0x08
    void* owner; // 0x10
};

// An array of music track pointers.  src: RTTI
struct BGSMusicTrackArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A palette music track.  src: RTTI
class BGSMusicPaletteTrack : public BGSMusicTrack {
public:
    float GetDuration();

    BGSMusicTrackArray tracks0; // 0x18
    BGSMusicTrackArray tracks1; // 0x30
    BGSMusicTrackArray tracks2; // 0x48
    uint32_t trackIndex0; // 0x60
    uint32_t trackIndex1; // 0x64
    uint32_t trackIndex2; // 0x68
    float duration; // 0x6c
};

// Total playing time of the track, in seconds.  src: reasoned name
float BGSMusicPaletteTrack::GetDuration()
{
    return duration;
}
}   // namespace ns_BGSMusicPaletteTrack_GetDurationImpl

// @f4 0x1404b8050
namespace ns_BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_GetIndex {
int64_t BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_GetIndex(uintptr_t rcx, uintptr_t rdx)
{
    int64_t a = *reinterpret_cast<int64_t*>(rdx);
    int64_t b = *reinterpret_cast<int64_t*>(rcx);
    return (a - b) >> 3;
}
}   // namespace ns_BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_GetIndex

// @f4 0x1404b8060
namespace ns_BSIMusicTrack_GetMusicStatus {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1404b8060 {
    uint8_t unknown0[8];
    int value;
};

// Reads the value through argument 1.
int BSIMusicTrack_GetMusicStatus(Owner_1404b8060* p) { return p->value; }
}   // namespace ns_BSIMusicTrack_GetMusicStatus

// @f4 0x1404b8070
namespace ns_BSTScatterTableKernel_GetNewEntry_BSIMusicTrack {
// BSTScatterTableEntry<uint, IBSTCreator<BSIMusicTrack>*>: one slot of the hash table.
struct UintIBSTCreatorBSIMusicTrackEntry {
    uint32_t key;
    void* value;
    UintIBSTCreatorBSIMusicTrackEntry* next;
};

// BSTScatterTableKernel for keys uint and values IBSTCreator<BSIMusicTrack>*: the counts of a hash table.
struct UintIBSTCreatorBSIMusicTrackEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintIBSTCreatorBSIMusicTrackEntry* BSTScatterTableKernel_GetNewEntry_BSIMusicTrack(UintIBSTCreatorBSIMusicTrackEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintIBSTCreatorBSIMusicTrackEntry* UintIBSTCreatorBSIMusicTrackEntryKernel::BSTScatterTableKernel_GetNewEntry_BSIMusicTrack(UintIBSTCreatorBSIMusicTrackEntry* entries)
{
    UintIBSTCreatorBSIMusicTrackEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSIMusicTrack

// @f4 0x1404b80e0
namespace ns_BGSMusicPaletteTrack_GetType {
extern int uiPaletteClassKey;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int BGSMusicPaletteTrack_GetType()
{
    if (uiPaletteClassKey == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&uiPaletteClassKey, "BGSMusicPaletteTrack", 0, 0);
    }
    return uiPaletteClassKey;
}
}   // namespace ns_BGSMusicPaletteTrack_GetType

// @f4 0x1404b8170
namespace ns_BSIMusicTrack_IsFinished {
// Reasoned: whether the kind (virtual 0x40) is 4.
class BSIMusicTrack_IsFinished_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();    virtual int32_t GetKind(); // 0x40

    bool BSIMusicTrack_IsFinished();
};

bool BSIMusicTrack_IsFinished_Object::BSIMusicTrack_IsFinished()
{
    return GetKind() == 4;
}
}   // namespace ns_BSIMusicTrack_IsFinished

// @f4 0x1404b8190
namespace ns_BSIMusicTrack_IsFinishing {
// Reasoned: whether the kind (virtual 0x40) is 3.
class BSIMusicTrack_IsFinishing_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();    virtual int32_t GetKind(); // 0x40

    bool BSIMusicTrack_IsFinishing();
};

bool BSIMusicTrack_IsFinishing_Object::BSIMusicTrack_IsFinishing()
{
    return GetKind() == 3;
}
}   // namespace ns_BSIMusicTrack_IsFinishing

// @f4 0x1404b81b0
namespace ns_BSIMusicTrack_IsPaused {
// Reasoned: whether the kind (virtual 0x40) is 2.
class BSIMusicTrack_IsPaused_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();    virtual int32_t GetKind(); // 0x40

    bool BSIMusicTrack_IsPaused();
};

bool BSIMusicTrack_IsPaused_Object::BSIMusicTrack_IsPaused()
{
    return GetKind() == 2;
}
}   // namespace ns_BSIMusicTrack_IsPaused

// @f4 0x1404b81d0
namespace ns_BSIMusicTrack_IsPlaying {
// Reasoned: whether the kind (virtual 0x40) is 1.
class BSIMusicTrack_IsPlaying_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();    virtual int32_t GetKind(); // 0x40

    bool BSIMusicTrack_IsPlaying();
};

bool BSIMusicTrack_IsPlaying_Object::BSIMusicTrack_IsPlaying()
{
    return GetKind() == 1;
}
}   // namespace ns_BSIMusicTrack_IsPlaying

// @f4 0x1404b81f0
namespace ns_BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_MoveItems {
struct BSIMusicTrack;  // BSIMusicTrack

// BSTArray<BSIMusicTrack*, BSTArrayHeapAllocator>
struct BSIMusicTrackPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSIMusicTrackPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSIMusicTrack*));
}
}   // namespace ns_BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_MoveItems

// @f4 0x1404b8220
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSIMusicTrack {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSIMusicTrack()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSIMusicTrack

// @f4 0x1404b8230
namespace ns_BSIMusicTrack_Pause {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
};


void BSIMusicTrack_Pause(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s3();
    return;
}
}   // namespace ns_BSIMusicTrack_Pause

// @f4 0x1404b8240
namespace ns_BSIMusicTrack_Play {
// src: PC_PDB_2019 0x1404b8240
class BSIMusicTrack
{
public:
    virtual ~BSIMusicTrack();
    void Play();

protected:
    // src: reasoned from the virtual slot used by Play
    virtual void UnknownVirtual01();
    virtual void PlayImpl();

    enum MUSIC_STATUS : int;
    MUSIC_STATUS eTrackStatus;
};

// src: PC_PDB_2019 0x1404b8240
void BSIMusicTrack::Play()
{
    PlayImpl();
}
}   // namespace ns_BSIMusicTrack_Play

// @f4 0x1404b8250
namespace ns_BSTSingletonImplicit_QInstance_BSIMusicTrack {
// src: PC_PDB_2019 0x1404b8250
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<BSIMusicTrack>,64,BSTSingletonImplicit> >::QInstance


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class BSIMusicTrack;
// src: PC_PDB_2019 (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, const Creator*>)
template <class Key, class Creator>
struct FactoryMapEntry
{
    Key key;                            // 00
    const Creator* value;               // 08
    FactoryMapEntry* next;              // 10
};

// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char BSTScatterTableKernel_deadbeef_BSIMusicTrack;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&BSTScatterTableKernel_deadbeef_BSIMusicTrack), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[(N<=8?8:N<=16?16:N<=32?32:N<=64?64:N<=128?128:N<=256?256:N<=512?512:1024)];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<unsigned int, IBSTCreator<BSIMusicTrack>, 8, BSTSingletonImplicit> FactoryInstance;

extern unsigned int BSTSingletonImplicit_initBarrier_BSIMusicTrack;
extern uint32_t BSTSingletonImplicit_local_static_guard_BSIMusicTrack;
extern FactoryInstance BSTSingletonImplicit_instance_BSIMusicTrack;
void atexit_BSTSingletonImplicit_instance_BSIMusicTrack();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = BSTSingletonImplicit_initBarrier_BSIMusicTrack;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&BSTSingletonImplicit_initBarrier_BSIMusicTrack, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = BSTSingletonImplicit_initBarrier_BSIMusicTrack;
            } while (uiBarrier == 1);
        }
    }

    if (!(BSTSingletonImplicit_local_static_guard_BSIMusicTrack & 1))
    {
        BSTSingletonImplicit_local_static_guard_BSIMusicTrack |= 1;
        new (&BSTSingletonImplicit_instance_BSIMusicTrack) FactoryInstance;
        atexit(atexit_BSTSingletonImplicit_instance_BSIMusicTrack);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_BSIMusicTrack = 2;
    }
    return BSTSingletonImplicit_instance_BSIMusicTrack;
}
}   // namespace ns_BSTSingletonImplicit_QInstance_BSIMusicTrack

// @f4 0x1404b8380
namespace ns_BSTFactoryManager_RegisterFactory_BSIMusicTrack {
struct Arg;

// An object with a member at +0x08.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[8];
    Member member;

    bool BSTFactoryManager_RegisterFactory_BSIMusicTrack(Arg* first, Arg* second);
};

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSMusicPaletteTrack_2(Member* member, Arg* first, Arg** second);

// Hands both arguments to the member; always succeeds.
bool Holder::BSTFactoryManager_RegisterFactory_BSIMusicTrack(Arg* first, Arg* second)
{
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSMusicPaletteTrack_2(&member, first, &second);
    return true;
}
}   // namespace ns_BSTFactoryManager_RegisterFactory_BSIMusicTrack

// @f4 0x1404b83a0
namespace ns_BSTScatterTableBase_Rehash_BSIMusicTrack {
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSIMusicTrack_BGSMusicPaletteTrack_2(void* table, void* entries, uint32_t hash, void* entry);

void BSTScatterTableBase_Rehash_BSIMusicTrack(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t oldCap = *reinterpret_cast<uint32_t*>(base + 0x4);
    uint8_t* oldEntries = *reinterpret_cast<uint8_t**>(base + 0xd8);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x8;
    uint8_t* newEntries = base + 0x18;
    *reinterpret_cast<uint32_t*>(base + 0x4) = newCap;
    *reinterpret_cast<uint32_t*>(base + 0x8) = newCap;
    *reinterpret_cast<uint8_t**>(base + 0xd8) = newEntries;
    *reinterpret_cast<uint32_t*>(base + 0xc) = newCap;
    if (newEntries != nullptr && newCap != 0) {
        uint8_t* p = newEntries + 0x10;
        uint32_t n = newCap;
        do {
            *reinterpret_cast<void**>(p) = nullptr;
            p += 0x18;
            --n;
        } while (n != 0);
    }
    if (oldEntries != nullptr && oldCap != 0) {
        uint32_t n = oldCap;
        do {
            --n;
            if (*reinterpret_cast<void**>(oldEntries + 0x10) != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, *reinterpret_cast<uint32_t*>(oldEntries), 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSIMusicTrack_BGSMusicPaletteTrack_2(self, *reinterpret_cast<void**>(base + 0xd8), hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (n != 0);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSIMusicTrack

// @f4 0x1404b8450
namespace ns_BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_Remove {
void BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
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
}   // namespace ns_BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_Remove

// @f4 0x1404b84b0
namespace ns_BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_RemoveAt {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_RemoveAt(Iterator pos);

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

Iterator PointerArray::BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_RemoveAt(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_RemoveAt

// @f4 0x1404b8550
namespace ns_BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(Iterator pos)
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
}   // namespace ns_BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator

// @f4 0x1404b85e0
namespace ns_BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_RemoveFast_uint {
struct BSIMusicTrack;  // BSIMusicTrack

// BSTArray<BSIMusicTrack*, BSTArrayHeapAllocator>
struct BSIMusicTrackPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_RemoveFast_uint(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSIMusicTrackPtrArray::BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_RemoveFast_uint(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSIMusicTrack*));
    size -= count;
}
}   // namespace ns_BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_RemoveFast_uint

// @f4 0x1404b8650
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSIMusicTrack_BGSMusicPaletteTrack_2 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSIMusicTrack(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSIMusicTrack_BGSMusicPaletteTrack_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSIMusicTrack(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSIMusicTrack_BGSMusicPaletteTrack_2

// @f4 0x1404b87a0
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSMusicPaletteTrack_2 {
// Retry helper: builds a key from a value, then asks the owner object to
// accept the key, advancing it once per attempt until it is accepted.

struct Unk1402cd100 {
    uint8_t pad[0xd8];
    void* field_d8;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t value, uint32_t arg);
extern bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSIMusicTrack_BGSMusicPaletteTrack(Unk1402cd100* self, void* field, uint32_t key, uint32_t* value, void* extra,
                          void* result);
extern void BSTScatterTableBase_Rehash_BSIMusicTrack(Unk1402cd100* self);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSMusicPaletteTrack_2(Unk1402cd100* self, uint32_t* value, void* extra)
{
    uint32_t key;
    uint8_t result;

    BSCRC32_GenerateCRC_2(&key, *value, 0);
    uint32_t id = key;
    if (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSIMusicTrack_BGSMusicPaletteTrack(self, self->field_d8, id, value, extra, &result)) {
        do {
            BSTScatterTableBase_Rehash_BSIMusicTrack(self);
        } while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSIMusicTrack_BGSMusicPaletteTrack(self, self->field_d8, id, value, extra, &result));
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSMusicPaletteTrack_2

// @f4 0x1429cffd0
namespace ns_init_registerBGSMusicPaletteTrack {
extern uint32_t uiPaletteClassKey;
extern void* registerBGSMusicPaletteTrack;
extern char AutoRegisterFactory_vftable_BGSMusicPaletteTrack;
extern char AutoRegisterCreator_vftable_BGSMusicPaletteTrack;
extern char atexit_registerBGSMusicPaletteTrack;

struct Registry {
    uint8_t pad_00[0xd8];
    void* table;
};

void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* id, const char* name, int flag_a, int flag_b);
void* BSTSingletonImplicit_QInstance_BSIMusicTrack();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flag);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSIMusicTrack_BGSMusicPaletteTrack(Registry* registry, void* table, uint32_t key, uint32_t* id, void** factory, void* result);
void BSTScatterTableBase_Rehash_BSIMusicTrack(Registry* registry);
int atexit_atonexit(void* function);

// Registers a creator with the factory manager during static initialisation.
int init_registerBGSMusicPaletteTrack() {
    if (uiPaletteClassKey == 0) {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&uiPaletteClassKey, "BGSMusicPaletteTrack", 0, 0);
    }
    {
        uint8_t result;
        uint32_t id = uiPaletteClassKey;
        registerBGSMusicPaletteTrack = &AutoRegisterFactory_vftable_BGSMusicPaletteTrack;
        void* factory = &registerBGSMusicPaletteTrack;
        Registry* registry = reinterpret_cast<Registry*>(static_cast<char*>(BSTSingletonImplicit_QInstance_BSIMusicTrack()) + 8);
        uint32_t key;
        BSCRC32_GenerateCRC_2(&key, id, 0);
        uint32_t hash = key;
        while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSIMusicTrack_BGSMusicPaletteTrack(registry, registry->table, hash, &id, &factory, &result)) {
            BSTScatterTableBase_Rehash_BSIMusicTrack(registry);
        }
    }
    registerBGSMusicPaletteTrack = &AutoRegisterCreator_vftable_BGSMusicPaletteTrack;
    return atexit_atonexit(&atexit_registerBGSMusicPaletteTrack);
}
}   // namespace ns_init_registerBGSMusicPaletteTrack

// @f4 0x142b6bc50
namespace ns_atexit_BSTSingletonImplicit_instance_BSIMusicTrack {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char instance_at_8_BGSMusicPaletteTrack;
void BSTScatterTableBase_dtor_BSIMusicTrack(void *object);

void atexit_BSTSingletonImplicit_instance_BSIMusicTrack() { BSTScatterTableBase_dtor_BSIMusicTrack(&instance_at_8_BGSMusicPaletteTrack); }
}   // namespace ns_atexit_BSTSingletonImplicit_instance_BSIMusicTrack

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
