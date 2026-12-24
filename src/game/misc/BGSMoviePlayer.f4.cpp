// Functions of game/misc/BGSMoviePlayer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include <new>

// @f4 0x140d1d310
namespace ns_BGSMoviePlayer_Create {
// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// The memory context this thread files its allocations under.  src: PC_PDB_2019 (enum name)
enum MEM_CONTEXT
{
    MC_MOVIE_PLAYER = 70  // src: reasoned name
};

// Files the thread's allocations under one memory context for the life of the scope.  src: PC_PDB_2019 (class name)
class AutoMemContext
{
public:
    // src: PC_PDB_2019 0x1400078e0
    AutoMemContext(MEM_CONTEXT context, bool, const char*, int) : previous(static_cast<MEM_CONTEXT>(etMemContextS_2)) { etMemContextS_2 = context; }
    ~AutoMemContext() { etMemContextS_2 = previous; }

    MEM_CONTEXT previous;
};

// Global render settings; bit 0 of +0x20C is passed to the movie player.
struct UnkRenderSettings {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint32_t unk208;
    bool unk20C : 1;
};

UnkRenderSettings* BSAudioManager_QInstance();

// src: PC_PDB_2019 (class name)
class MoviePlayer {
public:
    // src: PC_PDB_2019 0x142483c00
    MoviePlayer();
    virtual ~MoviePlayer();

    // src: PC_PDB_2019 0x142485500
    void Initialize(bool flag);

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
};

// src: PC_PDB_2019 (class name)
class BGSMoviePlayer : public MoviePlayer {
public:
    BGSMoviePlayer() { Initialize(BSAudioManager_QInstance()->unk20C); }
    virtual ~BGSMoviePlayer();

    static void Create();
};

// The single movie player instance.
extern BGSMoviePlayer* pMoviePlayer_2;

// src: PC_PDB_2019 0x140d1d310
void BGSMoviePlayer::Create()
{
    AutoMemContext memContext(MC_MOVIE_PLAYER, false, 0, 0);
    pMoviePlayer_2 = new (MemoryManager::Instance().Allocate(sizeof(BGSMoviePlayer), 0, false)) BGSMoviePlayer();
}
}   // namespace ns_BGSMoviePlayer_Create

// @f4 0x142a9e930
namespace ns_init_uMovieFadeGameAudioMS {
// src: PC_PDB_2019 0x142a9e930: uMovieFadeGameAudioMS. One definition, two functions: its dynamic initializer 0x142a9e930 and its atexit
// destructor 0x142bd9140.
SettingT<INISettingCollection> uMovieFadeGameAudioMS("uMovieFadeGameAudioMS:General", 4000u);
}   // namespace ns_init_uMovieFadeGameAudioMS

// @f4 0x142bd9140
namespace ns_atexit_uMovieFadeGameAudioMS {
// src: PC_PDB_2019 0x142a9e930: uMovieFadeGameAudioMS. One definition, two functions: its dynamic initializer 0x142a9e930 and its atexit
// destructor 0x142bd9140.
SettingT<INISettingCollection> uMovieFadeGameAudioMS("uMovieFadeGameAudioMS:General", 4000u);
}   // namespace ns_atexit_uMovieFadeGameAudioMS
