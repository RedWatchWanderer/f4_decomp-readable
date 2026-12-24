// Functions of bsmovie/MoviePlayer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1424835a0
namespace ns_png_do_write_transformations {
// Forward declarations of callees
void __fastcall png_warning(void* png_ptr, const char* message);
void __fastcall png_do_invert(void* row_info, char* row_buf);
void __fastcall png_do_swap(void* row_info, char* row_buf);
void __fastcall png_do_packswap(void* row_info, unsigned char* row_buf);
void __fastcall png_do_strip_channel(void* row_info, unsigned char* row_buf, unsigned int swap);
void __fastcall png_do_bgr(void* row_info, char* row_buf);
void __fastcall png_do_pack(void* row_info, unsigned char* row_buf, unsigned char sig_bits);
void __fastcall png_do_shift(void* row_info, unsigned char* row_buf, void* shift_ptr);
void __fastcall png_do_write_swap_alpha(void* row_info, unsigned char* row_buf);
void __fastcall png_do_write_invert_alpha(void* row_info, char* row_buf);

extern const char str_incorrect_png_set_filler_call_ignored[];

// libpng png_struct (minimal fields we access)
struct png_struct_def {
    char pad_0[0x140];           // 0x000 - 0x13F
    void* vtable_fn;             // offset 0x140 (320) - function pointer
    char pad_148[0x10];          // 0x148 - 0x157
    unsigned int flags;          // offset 0x158 (344)
    unsigned int flags_0x15c;    // offset 0x15c (348)
    char pad_160[0xC0];          // 0x160 - 0x21F
    __int64 row_number;          // offset 0x220 (544)
    char pad_228[0x47];          // 0x228 - 0x26E
    unsigned char filler_value;  // offset 0x26f (623)
    unsigned char sig_bits;      // offset 0x270 (624)
    char pad_271[0x84];          // 0x271 - 0x2F4
    char shift_data[1];          // offset 0x2f5 (757)
};

// libpng png_row_info (minimal - we only pass it by pointer)
struct png_row_info_def {
    // fields not accessed directly here
};

void __fastcall png_do_write_transformations(png_struct_def* png_ptr, png_row_info_def* row_info)
{
    if (png_ptr != nullptr) {
        if ((png_ptr->flags_0x15c & 0x100000) != 0) {
            __int64 v4 = (__int64)png_ptr->vtable_fn;
            if (v4 != 0) {
                ((void(__fastcall*)(__int64, png_row_info_def*, __int64))v4)(
                    (__int64)png_ptr, row_info, png_ptr->row_number + 1LL);
            }
        }
        if ((png_ptr->flags_0x15c & 0x8000) != 0) {
            if ((png_ptr->filler_value & 5) != 0) {
                png_warning(png_ptr, str_incorrect_png_set_filler_call_ignored);
                png_ptr->flags_0x15c &= ~0x8000u;
            }
            else {
                unsigned int v8 = png_ptr->flags >> 7;
                v8 = ~v8;
                v8 &= 1;
                png_do_strip_channel(row_info, (unsigned char*)(png_ptr->row_number + 1LL), v8);
            }
        }
        if ((png_ptr->flags_0x15c & 0x10000) != 0) {
            png_do_packswap(row_info, (unsigned char*)(png_ptr->row_number + 1LL));
        }
        if ((png_ptr->flags_0x15c & 4) != 0) {
            png_do_pack(row_info, (unsigned char*)(png_ptr->row_number + 1LL), png_ptr->sig_bits);
        }
        if ((png_ptr->flags_0x15c & 0x10) != 0) {
            png_do_swap(row_info, (char*)(png_ptr->row_number + 1LL));
        }
        if ((png_ptr->flags_0x15c & 8) != 0) {
            png_do_shift(row_info, (unsigned char*)(png_ptr->row_number + 1LL), &png_ptr->shift_data);
        }
        if ((png_ptr->flags_0x15c & 0x20000) != 0) {
            png_do_write_swap_alpha(row_info, (unsigned char*)(png_ptr->row_number + 1LL));
        }
        if ((png_ptr->flags_0x15c & 0x80000) != 0) {
            png_do_write_invert_alpha(row_info, (char*)(png_ptr->row_number + 1LL));
        }
        if ((png_ptr->flags_0x15c & 1) != 0) {
            png_do_bgr(row_info, (char*)(png_ptr->row_number + 1LL));
        }
        if ((png_ptr->flags_0x15c & 0x20) != 0) {
            png_do_invert(row_info, (char*)(png_ptr->row_number + 1LL));
        }
    }
}
}   // namespace ns_png_do_write_transformations

// @f4 0x142483730
namespace ns_Movie_PlaybackSettings_Create {
struct Object;

struct Object
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned char u18;
};

Object* Movie_PlaybackSettings_Create(Object* apThis, unsigned __int64 auiArg1, unsigned char auiArg2, unsigned __int64 auiArg3, unsigned int auiArg4)
{
	apThis->u8 = auiArg1;
	apThis->u10 = auiArg3;
	apThis->u0 = (unsigned int)auiArg4;
	apThis->u18 = (unsigned char)auiArg2;
	return apThis;
}
}   // namespace ns_Movie_PlaybackSettings_Create

// @f4 0x142483750
namespace ns_Movie_ctor {
#pragma pack(push, 1)
struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned int u20;
	unsigned __int64 u24;
	unsigned __int64 u2c;
	unsigned short u34;
};
#pragma pack(pop)
extern void* Movie_vftable[];

Object* Movie_ctor(Object* apThis)
{
	apThis->u20 = 1;
	apThis->u24 = 0x3f800000;
	apThis->pVtable = Movie_vftable;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u2c = 0;
	apThis->u34 = 0;
	return apThis;
}
}   // namespace ns_Movie_ctor

// @f4 0x142483790
namespace ns_Movie_dtor {
struct Object;

struct Object
{
	void** pVtable;
};

extern void* Movie_vftable[];
extern void* BSTEventSink_BSAudioUtil_MasterVolumeChangedEvent_vftable[];
unsigned __int64 Movie_Stop();
unsigned __int64 BSAudioManager_QInstance();
void BSAudioManager_MasterVolumeChangedSinkRegistrar(unsigned __int64, unsigned int, Object*);

void Movie_dtor(Object* apThis)
{
	apThis->pVtable = Movie_vftable;
	unsigned __int64 r0 = Movie_Stop();
	unsigned __int64 v0 = r0;
	unsigned __int64 r1 = BSAudioManager_QInstance();
	BSAudioManager_MasterVolumeChangedSinkRegistrar(r1, 0, apThis);
	apThis->pVtable = BSTEventSink_BSAudioUtil_MasterVolumeChangedEvent_vftable;
}
}   // namespace ns_Movie_dtor

// @f4 0x1424837d0
namespace ns_Movie_Play {
struct ProcessingSessionService
{
    virtual void Slot0();
    virtual void BeginFirst();
    virtual void EndFirst();
    virtual void BeginSecond();
    virtual void EndSecond();
};

extern ProcessingSessionService* pMoviePlayer;
extern bool Movie_LoadBink(void* processor, void* options);
extern bool Movie_Update(void* processor, bool first, bool second);
extern void Movie_Stop(void* processor);

struct SessionProcessor
{
    bool RunWithSessions(void* options);
};

// src: reasoned name; runs a processor with optional paired sessions and reports input completion.
bool SessionProcessor::RunWithSessions(void* options)
{
    void* processor = this;
    char* state = static_cast<char*>(processor);

    *reinterpret_cast<unsigned int*>(state + 0x30) = 1;
    *reinterpret_cast<bool*>(state + 0x34) = true;
    bool initialized = Movie_LoadBink(processor, options);
    *reinterpret_cast<bool*>(state + 0x34) = false;
    if (initialized) {

    if (*reinterpret_cast<unsigned char*>(static_cast<char*>(options) + 0x18) & 0x10)
        pMoviePlayer->BeginFirst();
    if (*reinterpret_cast<unsigned char*>(static_cast<char*>(options) + 0x18) & 0x20)
        pMoviePlayer->BeginSecond();
    while (Movie_Update(processor, (*reinterpret_cast<unsigned char*>(static_cast<char*>(options) + 0x18) & 2) != 0, (*reinterpret_cast<unsigned char*>(static_cast<char*>(options) + 0x18) & 8) != 0)) {
    }

    void* input = *reinterpret_cast<void**>(state + 8);
    unsigned int size = *reinterpret_cast<unsigned int*>(
        static_cast<char*>(input) + 8);
    bool complete = *reinterpret_cast<unsigned int*>(state + 0x18) >= size;
    Movie_Stop(processor);
    if (*reinterpret_cast<unsigned char*>(static_cast<char*>(options) + 0x18) & 0x10)
        pMoviePlayer->EndFirst();
    if (*reinterpret_cast<unsigned char*>(static_cast<char*>(options) + 0x18) & 0x20)
        pMoviePlayer->EndSecond();
    initialized = complete;
    }
    return initialized;
}
}   // namespace ns_Movie_Play

// @f4 0x1424838b0
namespace ns_Movie_PlayBackground {
extern "C" bool Movie_LoadBink(void* self);

struct Cls {
    uint8_t unk00[0x30];
    uint32_t field30;
    uint8_t field34;
    uint8_t field35;
};

struct Cls_arg {
    uint8_t unk00[0x18];
    uint8_t field18;
};

extern "C" bool Movie_PlayBackground(Cls* self, Cls_arg* arg)
{
    self->field34 = 1;
    bool result = Movie_LoadBink(self);
    self->field34 = 0;
    if (!result) {
        return false;
    }
    uint8_t v = arg->field18;
    self->field30 = 2;
    self->field35 = (v >> 1) & 1;
    return true;
}
}   // namespace ns_Movie_PlayBackground

// @f4 0x142483910
namespace ns_Movie_Stop {
extern "C" __declspec(dllimport) int __stdcall BinkClose(void* bink);
extern "C" void* pMoviePlayer;

struct Cls {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
    void* unk18;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint16_t unk34;
};

extern "C" void Movie_Stop(Cls* self)
{
    if (self->unk08 != nullptr) {
        BinkClose(self->unk08);
        self->unk08 = nullptr;
    }
    if (self->unk10 != nullptr) {
        void* mgr = pMoviePlayer;
        void** vtbl = *reinterpret_cast<void***>(mgr);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(mgr, self->unk10);
        self->unk10 = nullptr;
    }
    self->unk08 = nullptr;
    self->unk10 = nullptr;
    self->unk18 = nullptr;
    self->unk20 = 1;
    self->unk24 = 0x3f800000U;
    self->unk28 = 0;
    self->unk2c = 0;
    self->unk30 = 0;
    self->unk34 = 0;
}
}   // namespace ns_Movie_Stop

// @f4 0x1424839f0
namespace ns_Movie_AppendSuffixToFilename {
class Movie // src: PC_PDB_2019
{
    static void AppendSuffixToFilename(char* const apPath, size_t aPathSize, const char* const apSuffix);
};

// src: PC_PDB_2019 0x1424839f0
// Inserts the suffix in front of the extension; a path without an extension gets it at its end.
void Movie::AppendSuffixToFilename(char* const apPath, size_t aPathSize, const char* const apSuffix)
{
    const size_t pathLength = strlen(apPath);
    const size_t suffixLength = strlen(apSuffix);

    char* pExtension = apPath + pathLength;
    while (*pExtension != '.' && pExtension != apPath)
        --pExtension;
    if (pExtension == apPath)
        pExtension = apPath + pathLength;

    // Q14: the lambda is chosen for the bytes. With the two calls written directly in the
    // function, the offset of the position in the buffer is computed once and kept across
    // the first call; the game computes it again for the second call.
    auto insertSuffix = [&](char* apWhere)
    {
        memmove_s(apWhere + suffixLength, aPathSize - (apWhere - apPath) - suffixLength, apWhere, strlen(apWhere) + 1);
        memcpy_s(apWhere, aPathSize - (apWhere - apPath), apSuffix, suffixLength);
    };
    insertSuffix(pExtension);
}
}   // namespace ns_Movie_AppendSuffixToFilename

// @f4 0x142483ac0
namespace ns_Movie_SelectSoundTrack {
// Sets the Bink sound track list.  src: symbol (__imp_BinkSetSoundTrack)
extern "C" __declspec(dllimport) void BinkSetSoundTrack(unsigned int aCount, unsigned int* aTracks);

// Marks the audio state and installs the single track.
// src: reasoned name
void Movie_SelectSoundTrack(unsigned int aTrack, unsigned int* aFlags)
{
    *aFlags |= 0x4000;
    unsigned int track = aTrack;
    BinkSetSoundTrack(1, &track);
}
}   // namespace ns_Movie_SelectSoundTrack

// @f4 0x142483af0
namespace ns_Movie_GetPreloadSizeLimit {
struct Movie_GetPreloadSizeLimit_Settings
{
    uint8_t unk00[0x51];
    bool    alternate; // 0x51
};

struct Movie_GetPreloadSizeLimit_Info
{
    uint64_t unk00;
    uint32_t value; // 0x08
};

extern Movie_GetPreloadSizeLimit_Settings* pMoviePlayer;
extern Movie_GetPreloadSizeLimit_Info iPreloadSizeLimitDefault;
extern Movie_GetPreloadSizeLimit_Info iPreloadSizeLimit;

// Reasoned: the value of the alternate or the normal info.
uint32_t Movie_GetPreloadSizeLimit()
{
    const Movie_GetPreloadSizeLimit_Info& info = pMoviePlayer->alternate ? iPreloadSizeLimitDefault : iPreloadSizeLimit;
    return info.value;
}
}   // namespace ns_Movie_GetPreloadSizeLimit

// @f4 0x142483b20
namespace ns_Movie_ProcessEvent {
extern "C" __declspec(dllimport) void __stdcall BinkSetVolume(void* bink, uint32_t track, int32_t volume);

extern const float real_47000000; // volume scale

float BSAudioUtil_AudioVolumeToSlider(float volume);

// A playing Bink movie.
struct Movie
{
    int Movie_ProcessEvent(const float* volume);

    void*    unk00;
    void*    bink;  // 0x08
    uint8_t  unk10[0x10];
    uint32_t track; // 0x20
};

// Sets the movie's track volume from a 0..1 value.
int Movie::Movie_ProcessEvent(const float* volume)
{
    BinkSetVolume(bink, track, (int32_t)(BSAudioUtil_AudioVolumeToSlider(*volume) * real_47000000));
    return 0;
}
}   // namespace ns_Movie_ProcessEvent

// @f4 0x142483b60
namespace ns_Movie_SetupAudioHandler {
struct BinkMovie;
struct MovieAudio;

extern "C" __declspec(dllimport) void BinkSetVolume(BinkMovie*, uint32_t track, int32_t volume);

struct AudioSettings {
    uint8_t otherSettings[0x210];
    float movieVolume;
};

AudioSettings* BSAudioManager_QInstance();
void BSAudioManager_MasterVolumeChangedSinkRegistrar(AudioSettings*, bool, MovieAudio*);
float BSAudioUtil_AudioVolumeToSlider(float);

struct MovieAudio {
    const void* dispatch;
    BinkMovie* movie;
    uint64_t playbackState[2];
    uint32_t track;

    void Movie_SetupAudioHandler(uint32_t trackIndex);
};

void MovieAudio::Movie_SetupAudioHandler(uint32_t trackIndex)
{
    track = trackIndex;
    BSAudioManager_MasterVolumeChangedSinkRegistrar(BSAudioManager_QInstance(), true, this);
    const float volume = BSAudioUtil_AudioVolumeToSlider(BSAudioManager_QInstance()->movieVolume);
    return BinkSetVolume(movie, track, static_cast<int32_t>(volume * 32768.0f));
}
}   // namespace ns_Movie_SetupAudioHandler

// @f4 0x142483bc0
namespace ns_Movie_SetSoundVolume {
extern "C" __declspec(dllimport) void __stdcall BinkSetVolume(void* bink, unsigned long trackID, long volume);

extern float real_47000000; // the Bink volume scale (32768)

float BSAudioUtil_AudioVolumeToSlider(float volume); // the curved volume

// src: reasoned (a Bink movie player)
struct BinkPlayer
{
    void Movie_SetSoundVolume(float volume);

    uint64_t unk00;
    void*    bink;    // 0x08
    uint8_t  unk10[0x10];
    uint32_t trackID; // 0x20
};

// Sets the movie's sound track volume.
void BinkPlayer::Movie_SetSoundVolume(float volume)
{
    BinkSetVolume(bink, trackID, (long)(BSAudioUtil_AudioVolumeToSlider(volume) * real_47000000));
}
}   // namespace ns_Movie_SetSoundVolume

// @f4 0x142483c00
namespace ns_MoviePlayer_ctor {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern "C" __declspec(dllimport) void* __stdcall CreateSemaphoreA(void* attributes, long initialCount, long maximumCount,
    const char* name);

// Two flags that start cleared.  src: reasoned
struct PlayFlags {
    PlayFlags() : skippable(false), done(false) {}

    bool skippable;
    bool done;
};

// Plays the full-screen videos.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class MoviePlayer {
public:
    MoviePlayer();

    virtual ~MoviePlayer();
    void* movie;
    void* texture;
    void* sound;
    void* file;
    void* callback;
    bool playing;
    void* name;
    void* thread;
    void* semaphore;
    PlayFlags flags;
};

// src: modding community (Buffout 4 PDB)
MoviePlayer::MoviePlayer() : movie(0), texture(0), sound(0), file(0), callback(0), playing(false), name(0), thread(0), semaphore(CreateSemaphoreA(0, 0, 1, 0))
{
}
}   // namespace ns_MoviePlayer_ctor

// @f4 0x142483c60
namespace ns_MoviePlayer_dtor {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle); // src: kernel32 import

extern void* MoviePlayer_vftable[]; // ??_7MoviePlayer@@6B@

// src: RTTI
class MoviePlayer
{
public:
    void MoviePlayer_dtor(); // destructor

    void**  vtable; // 0x00
    uint8_t unk08[0x40];
    void*   handle; // 0x48
};

void MoviePlayer::MoviePlayer_dtor()
{
    vtable = MoviePlayer_vftable;
    CloseHandle(handle);
}
}   // namespace ns_MoviePlayer_dtor

// @f4 0x1424840d0
namespace ns_MoviePlayer_Update {
struct Movie;
struct BinkMovieStoppedPlayingEvent
{
    uint8_t value;
};

extern "C" __declspec(thread) unsigned int etMemContextS;
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern "C" uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BinkMovieStoppedPlayingEvent;
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_BinkMovieStoppedPlayingEvent;

extern "C" bool Movie_Update(Movie* movie, bool a, bool b);
extern "C" void* BSTGlobalEvent_EventSource_BinkMovieStoppedPlayingEvent_ctor(void* buffer, void* source);
extern "C" void BSTEventSource_BinkMovieStoppedPlayingEvent_Notify(void* eventSource, void* event);
extern "C" void MoviePlayer_Stop(void* player);

struct Movie
{
    uint8_t pad[0x30];
    int field30;
};

class MoviePlayer
{
public:
    virtual void vf0();
    void* hMovieLoadingThreadHandle;
    void* hSequenceThreadHandle;
    Movie* pCurrentMovie;
    void* pPausedMovie;
    void* pThreadLoadedMovie;
    bool bUseThreadLoadedMovie;
    uint8_t pad31[7];
    void* fpThreadLoadCallback;
    bool bWaitingForSequenceToEnd;
    bool bStopSequence;
    bool bLetterBoxedSequence;
    bool Loop;
    int iCurrentSequenceThreadPriority;
    uint8_t pad48[8];
    bool bBinkOpenSignaled;
    bool StreamingInstallComplete;

    bool Update();
};

// Saves the thread's allocation-context word around the update.
struct AutoMovieContext
{
    unsigned int previous;
    AutoMovieContext() { previous = etMemContextS; etMemContextS = 0x46; }
    ~AutoMovieContext() { etMemContextS = previous; }
};

// src: PC_PDB_2019 0x1424840d0
bool MoviePlayer::Update()
{
    AutoMovieContext context;
    bool result = false;

    Movie* movie = this->pCurrentMovie;
    if (movie != 0 && movie->field30 != 0)
    {
        result = Movie_Update(movie, this->Loop, this->bLetterBoxedSequence);
        if (!result)
        {
            BinkMovieStoppedPlayingEvent event;
            memset(&event, 0, sizeof(event));
            uint8_t* source = BSTSingletonSDMBase_pinstanceS_BinkMovieStoppedPlayingEvent;
            if (source == 0)
            {
                source = (uint8_t*)BSTGlobalEvent_EventSource_BinkMovieStoppedPlayingEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BinkMovieStoppedPlayingEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
                BSTSingletonSDMBase_pinstanceS_BinkMovieStoppedPlayingEvent = source;
            }
            BSTEventSource_BinkMovieStoppedPlayingEvent_Notify(source + 0x10, &event);
            this->bStopSequence = true;
            MoviePlayer_Stop(this);
        }
    }

    return result;
}
}   // namespace ns_MoviePlayer_Update

// @f4 0x1424841c0
namespace ns_MoviePlayer_Stop {
struct BinkMovie;

struct MovieSlot
{
    void** dispatch;
    BinkMovie* movie;
};

struct MoviePlayer
{
    void* dispatch;
    void* playbackContext;
    void* movieName;
    MovieSlot* playing;
    MovieSlot* queued;
};

extern "C" __declspec(dllimport) void BinkPause(BinkMovie* movie, int32_t pause);

void MoviePlayer_Stop(MoviePlayer* player)
{
    MovieSlot* playing = player->playing;
    if (playing)
    {
        typedef void (*ReleaseMovie)(MovieSlot*, uint32_t);
        reinterpret_cast<ReleaseMovie>(playing->dispatch[0])(playing, 1);
        player->playing = 0;
    }
    if (!player->playing)
    {
        MovieSlot* queued = player->queued;
        if (queued)
        {
            player->playing = queued;
            player->queued = 0;
            BinkPause(queued->movie, 0);
        }
    }
}
}   // namespace ns_MoviePlayer_Stop

// @f4 0x142484220
namespace ns_MoviePlayer_ClearPreloaded {
class DispatchInterface_1a {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

void MoviePlayer_ClearPreloaded(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (value1 == 0) {
        return;
    }
    reinterpret_cast<DispatchInterface_1a*>(value1)->Invoke(1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = 0;
    *reinterpret_cast<uint8_t*>(arg1 + 0x30) = 0;
    return;
}
}   // namespace ns_MoviePlayer_ClearPreloaded

// @f4 0x142484260
namespace ns_MoviePlayer_Pause {
extern "C" __declspec(dllimport) int BinkPause(void* bink, int pause);

// A Bink movie slot: the Bink handle sits after a leading field.
struct BinkMovieSlot
{
    void* unk00;
    void* bink;    // 0x08
};

// Owner of the current and previous Bink movie slots.
struct BinkMovieOwner
{
    char  unk00[0x18];
    BinkMovieSlot* current;   // 0x18
    BinkMovieSlot* previous;  // 0x20
};

void MoviePlayer_Pause(BinkMovieOwner* self)
{
    if (self->current)
    {
        BinkPause(self->current->bink, 1);

        BinkMovieSlot* old = self->current;
        self->current = 0;
        self->previous = old;
    }
}
}   // namespace ns_MoviePlayer_Pause

// @f4 0x142484530
namespace ns_MoviePlayer_StopSequence {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t unk40;
    uint8_t unk41;
};

void MoviePlayer_StopSequence(UnkObject* self) {
    self->unk41 = 1;
}
}   // namespace ns_MoviePlayer_StopSequence

// @f4 0x142484540
namespace ns_MoviePlayer_WaitForSequenceToBegin {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

struct MoviePlayer_WaitForSequenceToBegin_Struct {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    uint8_t* unk18;
};

extern "C" void MoviePlayer_WaitForSequenceToBegin(MoviePlayer_WaitForSequenceToBegin_Struct* self)
{
    while (self->unk10 != nullptr) {
        uint8_t* p = self->unk18;
        if (p != nullptr && p[0x34] == 0) {
            break;
        }
        Sleep(1);
    }
}
}   // namespace ns_MoviePlayer_WaitForSequenceToBegin

// @f4 0x142484580
namespace ns_MoviePlayer_CalculateScale {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual uint32_t unknown048();
    virtual uint32_t unknown050();
};

float MoviePlayer_CalculateScale(Object* object, uint32_t firstCount, uint32_t secondCount, bool useFirst)
{
    if (useFirst)
        return (float)object->unknown048() / (float)firstCount;
    return (float)object->unknown050() / (float)secondCount;
}
}   // namespace ns_MoviePlayer_CalculateScale

// @f4 0x1424845d0
namespace ns_MoviePlayer_CalculateXOffset {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual unsigned int V9();
};

float MoviePlayer_CalculateXOffset(Object* apThis, float afArg1, unsigned int auiArg2, unsigned char auiArg3)
{
	if ((unsigned char)auiArg3)
	{
	return 0.0f;
	}
	unsigned int r0 = apThis->V9();
	return ((float)((__int64)((unsigned __int64)((unsigned int)r0))) - ((float)((__int64)((unsigned __int64)((unsigned int)auiArg2))) * afArg1)) * 0.5f;
}
}   // namespace ns_MoviePlayer_CalculateXOffset

// @f4 0x142484630
namespace ns_MoviePlayer_CalculateYOffset {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual unsigned int V10();
};

float MoviePlayer_CalculateYOffset(Object* apThis, float afArg1, unsigned int auiArg2, unsigned char auiArg3)
{
	if (!(unsigned char)auiArg3)
	{
	return 0.0f;
	}
	unsigned int r0 = apThis->V10();
	return ((float)((__int64)((unsigned __int64)((unsigned int)r0))) - ((float)((__int64)((unsigned __int64)((unsigned int)auiArg2))) * afArg1)) * 0.5f;
}
}   // namespace ns_MoviePlayer_CalculateYOffset

// @f4 0x1424846d0
namespace ns_MoviePlayer_MovieLoadingThread {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern const unsigned char Movie_vftable[];
extern void* pMoviePlayer;

extern void MemoryManager_UpdateInitState(void* buffer, void* flag);
extern void* MemoryManager_Allocate(void* pool, unsigned size, unsigned alignment, bool aligned);
extern void Movie_OpenBink(void* movie, void* settings);

union SettingValue
{
    unsigned int track;
    unsigned char option;
    __int64 all;
};

struct PlaybackSettings
{
    __int64 preferredAudioTrackAndPad;
    const char* pFilename;
    const char* pSuffix;
    __int64 optionsAndPad;
};

struct Movie
{
    virtual void ProcessEvent();
    void* pBink;
    void* pTextureSet;
    unsigned int uiFrameCount;
    unsigned int uiNumFramesSkipped;
    unsigned int PreferredAudioTrack;
    float fScale;
    float fXCoordOffset;
    float fYCoordOffset;
    unsigned int ePlayingState;
    bool bLoading;
    bool Loop;
    bool IsStreamInstalling;

    __forceinline Movie();
};

__forceinline Movie::Movie()
{
    pBink = nullptr;
    pTextureSet = nullptr;
    uiFrameCount = 0;
    uiNumFramesSkipped = 0;
    PreferredAudioTrack = 1;
    fScale = 1.0f;
    fXCoordOffset = 0.0f;
    fYCoordOffset = 0.0f;
    ePlayingState = 0;
    bLoading = false;
    Loop = false;
}

struct MoviePlayer
{
    void* vftable;
    void* hMovieLoadingThreadHandle;
    void* hSequenceThreadHandle;
    void* pCurrentMovie;
    void* pPausedMovie;
    void* pThreadLoadedMovie;
    bool bUseThreadLoadedMovie;
    void (*fpThreadLoadCallback)();

    static unsigned long MovieLoadingThread(void* apFileName);
};

// src: PC_PDB_2019 0x1424846d0
unsigned long MoviePlayer::MovieLoadingThread(void* apFileName)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    Movie* movie = (Movie*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x38, 0, false);
    if (movie)
        movie->Movie::Movie();
    else
        movie = nullptr;

    PlaybackSettings settings;
    SettingValue values[4];
    values[0].track = 1;
    __int64 trackValue = values[0].all;
    values[3].option = 117;
    settings.preferredAudioTrackAndPad = trackValue;
    __int64 optionValue = values[3].all;
    settings.pFilename = (const char*)apFileName;
    settings.pSuffix = nullptr;
    settings.optionsAndPad = optionValue;
    Movie_OpenBink(movie, &settings);

    MoviePlayer* player = (MoviePlayer*)pMoviePlayer;
    player->pThreadLoadedMovie = movie;
    player->hMovieLoadingThreadHandle = nullptr;
    player->bUseThreadLoadedMovie = (movie != nullptr);
    player->fpThreadLoadCallback();
    player->fpThreadLoadCallback = nullptr;
    return 0;
}
}   // namespace ns_MoviePlayer_MovieLoadingThread

// @f4 0x1424847c0
namespace ns_MoviePlayer_MovieLoadingThreadWithSettings {
// src: PC_PDB_2019 0x1424847c0 (MoviePlayer::MovieLoadingThreadWithSettings, BSMovie/MoviePlayer.cpp)
// Loading-thread entry point: creates a Movie, opens the Bink file described by the settings, hands the movie to the
// player and runs (then clears) the load callback.

extern unsigned int MemoryManager_Instance_uiinitFence;      // MemoryManager::uiinitFence
extern MemoryManager MemoryManager_Instance_cbuffer;     // MemoryManager singleton
void MemoryManager_UpdateInitState(MemoryManager* apManager, unsigned int* apInitFence);   // MemoryManager::UpdateInitState

// src: PC_PDB_2019 (Movie, reduced; field names reasoned from the constructor defaults)
class Movie
{
public:
    // src: PC_PDB_2019 (Movie::PlaybackSettings)
    struct PlaybackSettings
    {
        unsigned int uiID;          // 00
        const char* pFileName;      // 08
        void* pUserData;            // 10
        unsigned char ucFlags;      // 18
    };

    Movie()
        : pBink(0), pTexture(0), pSound(0), iPlayCount(1), fVolume(1.0f), uiFrame(0), uiFrameCount(0), uiLoops(0),
          bPlaying(false), bPaused(false)
    {
    }
    virtual ~Movie();

    static void* operator new(size_t auiSize)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(auiSize, 0, false);
    }
    static void operator delete(void* apMemory);

    bool OpenBink(const PlaybackSettings& arSettings);

    void* pBink;            // 08
    void* pTexture;         // 10
    void* pSound;           // 18
    int iPlayCount;         // 20
    float fVolume;          // 24
    unsigned int uiFrame;   // 28
    unsigned int uiFrameCount;  // 2c
    unsigned int uiLoops;   // 30
    bool bPlaying;          // 34
    bool bPaused;           // 35
};

// src: PC_PDB_2019 (MoviePlayer)
class MoviePlayer
{
public:
    virtual ~MoviePlayer();

    static unsigned long MovieLoadingThreadWithSettings(void* apSettings);

    void* hMovieLoadingThreadHandle;    // 08
    void* hSequenceThreadHandle;        // 10
    Movie* pCurrentMovie;               // 18
    Movie* pPausedMovie;                // 20
    Movie* pThreadLoadedMovie;          // 28
    bool bUseThreadLoadedMovie;         // 30
    void (*fpThreadLoadCallback)();     // 38
};

extern MoviePlayer* pMoviePlayer;      // MoviePlayer singleton

unsigned long MoviePlayer::MovieLoadingThreadWithSettings(void* apSettings)
{
    const Movie::PlaybackSettings* pSettings = (const Movie::PlaybackSettings*)apSettings;
    Movie* pMovie = new Movie;
    Movie::PlaybackSettings settings = {};
    settings.ucFlags = pSettings->ucFlags;
    settings.uiID = pSettings->uiID;
    settings.pFileName = pSettings->pFileName;
    settings.pUserData = pSettings->pUserData;
    settings.ucFlags |= 0x75;
    pMovie->OpenBink(settings);
    MoviePlayer* pPlayer = pMoviePlayer;
    pPlayer->pThreadLoadedMovie = pMovie;
    pPlayer->hMovieLoadingThreadHandle = 0;
    pPlayer->bUseThreadLoadedMovie = pMovie != 0;
    pPlayer->fpThreadLoadCallback();
    pPlayer->fpThreadLoadCallback = 0;
    return 0;
}
}   // namespace ns_MoviePlayer_MovieLoadingThreadWithSettings

// @f4 0x1424848c0
namespace ns_MoviePlayer_SetThreadLoadedMovie {
struct Object
{
    uint8_t unknown000[0x8];
    uint64_t unknown008;
    uint8_t unknown010[0x18];
    void* source;
    bool hasSource;
    uint8_t unknown031[0x7];
    void (*callback)(Object* object);
};

void MoviePlayer_SetThreadLoadedMovie(Object* object, void* source)
{
    object->source = source;
    object->hasSource = source != nullptr;
    object->unknown008 = 0;
    object->callback(object);
    object->callback = nullptr;
}
}   // namespace ns_MoviePlayer_SetThreadLoadedMovie

// @f4 0x142484900
namespace ns_MoviePlayer_StopCurrentMovie {
// src: reasoned name. Stops the Bink movie queue: deletes the current movie; when another is queued it becomes the
// current one and is un-paused (BinkPause(bink, 0)), and that one is deleted in turn, until none is left.

extern "C" __declspec(dllimport) int BinkPause(void* bink, int pause);

class BinkMovie
{
public:
    virtual ~BinkMovie();

    void* bink;   // 08
};

class BinkMovieQueue
{
public:
    void Clear();

    char unk00[0x18];
    BinkMovie* current;   // 18
    BinkMovie* next;      // 20
};

void BinkMovieQueue::Clear()
{
    while (current) {
        if (current) {
            delete current;
            current = 0;
        }
        if (next) {
            current = next;
            next = 0;
            BinkPause(current->bink, 0);
        }
    }
}
}   // namespace ns_MoviePlayer_StopCurrentMovie

// @f4 0x142484980
namespace ns_BinkAlloc {
// src: reasoned name. Allocation hook of the audio code (BSAudio neighbours): takes a 32-bit size and allocates it
// from the MemoryManager under memory context 0x46.

// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() throw() { etMemContextS = saved; }
    uint32_t saved;
};

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool alignmentRequired) throw();
};

extern int MemoryManager_Instance_uiinitFence;               // MemoryManager singleton init state
extern MemoryManager MemoryManager_Instance_cbuffer;     // MemoryManager singleton
void MemoryManager_UpdateInitState(MemoryManager* singleton, int* state) throw();

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

void* AudioMemoryAllocate(uint32_t size)
{
    MemoryContextScope scope(0x46);
    return GetMemoryManager().Allocate(size, 0, false);
}
}   // namespace ns_BinkAlloc

// @f4 0x142484a00
namespace ns_BinkFree {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BinkFree(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BinkFree

// @f4 0x142484a40
namespace ns_BSTGlobalEvent_Notify_BinkMovieStoppedPlayingEvent {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_BinkMovieStoppedPlayingEvent;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BinkMovieStoppedPlayingEvent[];
Manager* BSTGlobalEvent_EventSource_BinkMovieStoppedPlayingEvent_ctor(void* storage, void* source);
void BSTEventSource_BinkMovieStoppedPlayingEvent_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_BinkMovieStoppedPlayingEvent(void* item)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_BinkMovieStoppedPlayingEvent;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_BinkMovieStoppedPlayingEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BinkMovieStoppedPlayingEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_BinkMovieStoppedPlayingEvent = manager;
    }
    BSTEventSource_BinkMovieStoppedPlayingEvent_Notify(manager->items, item);
}
}   // namespace ns_BSTGlobalEvent_Notify_BinkMovieStoppedPlayingEvent

// @f4 0x142484b20
namespace ns_BSTEventSink_BSAudioUtil_MasterVolumeChangedEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace BSAudioUtil {
    struct MasterVolumeChangedEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UMasterVolumeChangedEvent@BSAudioUtil@@@@)
template <>
class BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>* object, unsigned int flags)
{
    object->BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_BSAudioUtil_MasterVolumeChangedEvent_scalar_deleting_dtor

// @f4 0x142484b70
namespace ns_Movie_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSTEventSink_BSAudioUtil_MasterVolumeChangedEvent_vftable[];
extern unsigned char Movie_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BSAudioManager_QInstance();
void* BSAudioManager_MasterVolumeChangedSinkRegistrar(void*, int, void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* Movie_Stop(Object*, int);

void* Movie_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = Movie_vftable;
    Movie_Stop(apArg1, apArg2);
    void* result2 = BSAudioManager_QInstance();
    BSAudioManager_MasterVolumeChangedSinkRegistrar(result2, 0, apArg1);
    apArg1->m0 = BSTEventSink_BSAudioUtil_MasterVolumeChangedEvent_vftable;
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_Movie_scalar_deleting_dtor

// @f4 0x142484bf0
namespace ns_MoviePlayer_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x40];
    void* m48; // +0x48
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MoviePlayer_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern "C" __declspec(dllimport) void* __stdcall CloseHandle(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* MoviePlayer_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = MoviePlayer_vftable;
    CloseHandle(apArg1->m48);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_MoviePlayer_scalar_deleting_dtor

// @f4 0x142484c60
namespace ns_BSTEventSource_BinkMovieStoppedPlayingEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_BinkMovieStoppedPlayingEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BinkMovieStoppedPlayingEvent_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_BinkMovieStoppedPlayingEvent_Notify

// @f4 0x142484f70
namespace ns_MoviePlayer_SignalBinkOpen {
// The object whose semaphore is released.  src: reasoned name
struct Object
{
    uint8_t pad000[0x48];
    void*   semaphore;   // +0x48
    uint8_t released;    // +0x50
};

// ReleaseSemaphore from the delay-loaded kernel import.  src: reasoned name
extern "C" int (*imp_ReleaseSemaphore)(void* semaphore, int32_t count, int32_t* previous);

// Releases one count and records that the object was released.  src: reasoned name
void MoviePlayer_SignalBinkOpen(Object* self)
{
    imp_ReleaseSemaphore(self->semaphore, 1, NULL);
    self->released = 1;
}
}   // namespace ns_MoviePlayer_SignalBinkOpen
