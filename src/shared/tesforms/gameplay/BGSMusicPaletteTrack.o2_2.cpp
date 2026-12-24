// Functions of shared/tesforms/gameplay/BGSMusicPaletteTrack in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include <new>
#include "BSTArray.h"
#include <Windows.h>
#include <windows.h>
#include <stddef.h>
#include <stdint.h>

// @f4 0x1404b68f0
namespace ns_BGSMusicPaletteTrack_GetTrackTypeS {
extern int uiPaletteClassKey;
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(void*, const char*, int, int);

int BGSMusicPaletteTrack_GetTrackTypeS()
{
    if (uiPaletteClassKey == 0)
    {
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&uiPaletteClassKey, "BGSMusicPaletteTrack", 0, 0);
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
