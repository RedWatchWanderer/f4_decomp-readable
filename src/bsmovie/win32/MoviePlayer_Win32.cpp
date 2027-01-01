// Functions of bsmovie/win32/MoviePlayer_Win32 in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint2.h"
#include <windows.h>
#include <sys/stat.h>
#include "BSTEventSink.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include "BSTArray_inst.h"
#include "NiPointer.h"
#include "shared/BSSemaphore.h"
#include "types/BINKTEXTURESET.h"
#include "types/MoviePlayer.h"
#include "types/BSTriShape.h"
#include "enums/BSGraphics.h"
#include "enums/Movie_PLAYING_STATE.h"

// @f4 0x142485000  bsmovie/win32/MoviePlayer_Win32.cpp:851
namespace ns_Movie_OpenBink {
// src: Bink SDK (bink.h)
struct BINK;
struct BINKTEXTURESET;
extern "C" __declspec(dllimport) BINK* __stdcall BinkOpen(const char* name, unsigned int flags);

enum
{
    BINKPRELOADALL = 0x00002000,
    BINKNOTHREADEDIO = 0x08000000
};

// The movie player singleton behind pMoviePlayer (src: RTTI vtables and BGSMoviePlayer::Create, which stores the
// object there). MoviePlayer is the interface; BGSMoviePlayer implements the pure slots. The slot and member names
// below are reasoned from how this function uses them.
class MoviePlayer
{
public:
    virtual void Unk00();
    virtual void MuteAudio();
    virtual void UnmuteAudio();
    virtual void PauseMusic();
    virtual void UnPauseMusic();
    virtual void SuspendAudioThread();
    virtual void ResumeAudioThread();
    virtual void LockRenderer();
    virtual void UnlockRenderer();
    virtual void GetScreenWidth();
    virtual void GetScreenHeight();
    virtual void IsRendererInsideFrame();
    virtual void QueueResourceDeletion();
    virtual DWORD GetMainThreadID();

    bool IsRunning() const
    {
        if (!hSequenceThreadHandle)
        {
            return false;
        }
        DWORD exitCode;
        GetExitCodeThread(hSequenceThreadHandle, &exitCode);
        return exitCode == STILL_ACTIVE;
    }
    void Wake()
    {
        ReleaseSemaphore(hSemaphore, 1, NULL);
        bBinkOpenSignaled = true;
    }

    void* hMovieLoadingThreadHandle;
    HANDLE hSequenceThreadHandle; // 0x10
    Movie* pCurrentMovie;
    Movie* pPausedMovie;
    Movie* pThreadLoadedMovie;
    void* unk30;
    void* fpThreadLoadCallback;
    void* unk40;
    HANDLE hSemaphore; // 0x48
    bool bBinkOpenSignaled;       // 0x50
};

extern MoviePlayer* pMoviePlayer;

namespace BSAudioUtil
{
struct MasterVolumeChangedEvent;
}

class Movie : public BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>
{
public:
    enum PLAYING_STATE
    {
        PLAYING_STATE_NONE = 0
    };

    // Bits of PlaybackSettings::Options that OpenBink reads (names reasoned from use).
    enum
    {
        OPTION_PRELOAD_IF_SMALL = 0x04,
        OPTION_PRELOAD_ALWAYS = 0x40
    };

    struct PlaybackSettings
    {
        unsigned int PreferredAudioTrack;
        const char* pFilename;
        const char* pSuffix;
        unsigned char Options;
    };

    bool OpenBink(const PlaybackSettings& arSettings);

private:
    static void AppendSuffixToFilename(char* const apFilename, unsigned __int64 auiSize, const char* const apSuffix);
    static void SelectSoundTrack(unsigned int auiTrack, unsigned int& aruiOpenFlags);
    static int GetPreloadSizeLimit();
    void SetupAudioHandler(unsigned int auiTrack);

    BINK* pBink;
    BINKTEXTURESET* pTextureSet;
    unsigned int uiFrameCount;
    unsigned int uiNumFramesSkipped;
    unsigned int PreferredAudioTrack;
    float fScale;
    float fXCoordOffset;
    float fYCoordOffset;
    PLAYING_STATE ePlayingState;
    bool bLoading;
    bool Loop;
    bool IsStreamInstalling;
};

// Where the game's movies are.
static const char* const pVideoDirectory = "Data\\Video\\";

// src: PC_PDB_2019 0x142485000
bool Movie::OpenBink(const PlaybackSettings& arSettings)
{
    char localizedVideoPath[MAX_PATH] = "";
    char defaultVideoPath[MAX_PATH] = "";

    strcpy(defaultVideoPath, pVideoDirectory);
    strcat_s(defaultVideoPath, MAX_PATH, arSettings.pFilename);
    if (arSettings.pSuffix)
    {
        strcpy(localizedVideoPath, defaultVideoPath);
        AppendSuffixToFilename(localizedVideoPath, MAX_PATH, arSettings.pSuffix);
    }

    // The localized file wins when it exists; it carries its speech on track 1.
    unsigned int audioTrackToUse = arSettings.PreferredAudioTrack;
    struct stat stats;
    const char* existingFile = NULL;
    if (stat(localizedVideoPath, &stats) != -1)
    {
        existingFile = localizedVideoPath;
        audioTrackToUse = 1;
    }
    else if (stat(defaultVideoPath, &stats) != -1)
    {
        existingFile = defaultVideoPath;
    }

    if (existingFile)
    {
        unsigned int uibinkOpenFlags = 0;
        if (arSettings.Options & (OPTION_PRELOAD_IF_SMALL | OPTION_PRELOAD_ALWAYS))
        {
            if (stats.st_size <= GetPreloadSizeLimit() || (arSettings.Options & OPTION_PRELOAD_ALWAYS))
            {
                uibinkOpenFlags |= BINKPRELOADALL;
            }
        }
        SelectSoundTrack(audioTrackToUse, uibinkOpenFlags);
        // Off the player's own thread, Bink must not start its background reader.
        DWORD currentThread = GetCurrentThreadId();
        if (currentThread != pMoviePlayer->GetMainThreadID())
        {
            uibinkOpenFlags |= BINKNOTHREADEDIO;
        }

        pMoviePlayer->SuspendAudioThread();
        pBink = BinkOpen(existingFile, uibinkOpenFlags);
        if (!pBink)
        {
            ePlayingState = PLAYING_STATE_NONE;
        }
        else
        {
            SetupAudioHandler(audioTrackToUse);
        }
        if (pMoviePlayer->IsRunning())
        {
            pMoviePlayer->Wake();
        }
        pMoviePlayer->ResumeAudioThread();
    }

    return pBink != NULL;
}
}   // namespace ns_Movie_OpenBink

// @f4 0x142485200  bsmovie/win32/MoviePlayer_Win32.cpp:940
namespace ns_Movie_LoadBink {
// src: PC_PDB_2019 0x142485200
//
// Opens the Bink video described by the playback settings and rebuilds the
// scaling and offset values used to draw it.



extern MoviePlayer* pMoviePlayer;

BINKTEXTURESET* Open_RAD_3D_image_pow2(unsigned int uiWidth, unsigned int uiHeight,
    unsigned int uiChannels, unsigned int uiFlags, float fScale, float fXOffset, float fYOffset);

class Movie
{
public:
    struct PlaybackSettings
    {
        char m_pad00[0x18];
        unsigned char m_uiReserved : 3;   // +0x18 bits 0..2
        unsigned char m_bFullscreen : 1;  // +0x18 bit 3
    };

    class BinkData
    {
    public:
        unsigned int Width;    // +0x00
        unsigned int Height;   // +0x04
    };

    bool LoadBink(PlaybackSettings const& arSettings);
    bool OpenBink(PlaybackSettings const& arSettings);

    char m_pad00[8];
    BinkData* pBink;             // +0x08
    BINKTEXTURESET* pTextureSet;     // +0x10
    char m_pad18[0x0c];
    float m_fScale;                    // +0x24
    float fXCoordOffset;                  // +0x28
    float fYCoordOffset;                  // +0x2c
    int ePlayingState;                  // +0x30
};

bool Movie::LoadBink(PlaybackSettings const& arSettings)
{
    if (this->pBink == 0)
    {
        if (!this->OpenBink(arSettings))
            return false;
    }

    this->m_fScale = pMoviePlayer->CalculateScale(
        this->pBink->Width, this->pBink->Height, arSettings.m_bFullscreen);
    this->fXCoordOffset = pMoviePlayer->CalculateXOffset(
        this->m_fScale, this->pBink->Width, arSettings.m_bFullscreen);
    this->fYCoordOffset = pMoviePlayer->CalculateYOffset(
        this->m_fScale, this->pBink->Height, arSettings.m_bFullscreen);

    this->pTextureSet = Open_RAD_3D_image_pow2(
        this->pBink->Width, this->pBink->Height, 4, 0x100,
        this->m_fScale, this->fXCoordOffset, this->fYCoordOffset);

    if (this->pTextureSet == 0)
    {
        this->ePlayingState = 0;
        return false;
    }

    return true;
}
}   // namespace ns_Movie_LoadBink

// @f4 0x142485310  bsmovie/win32/MoviePlayer_Win32.cpp:976
namespace ns_Movie_Update {
struct BINK {
    uint32_t Width;
    uint32_t Height;
    uint32_t Frames;    // 0x08
};

extern "C" __declspec(dllimport) int32_t BinkWait(BINK* bink);
extern "C" __declspec(dllimport) void BinkNextFrame(BINK* bink);
extern "C" __declspec(dllimport) void Sleep(unsigned long milliseconds);

struct NiColorA {
    NiColorA(float r, float g, float b, float a) : r(r), g(g), b(b), a(a) {}
    float r, g, b, a;
};

extern float BSShaderManager_kFramebufferViewport, BSShaderManager_kFramebufferViewport_m_right, BSShaderManager_kFramebufferViewport_m_top, BSShaderManager_kFramebufferViewport_m_bottom;   // movie clear color
extern char BSGraphics_gState_bLetterbox;
extern char BSGraphics_gState;

struct Renderer;
struct RenderPipeline;
extern Renderer BSGraphics_gRenderer;
extern RenderPipeline BSGraphics_gRenderTargetManager;

void BSGraphics_Renderer_Lock(Renderer* renderer);
void BSGraphics_Renderer_Unlock(Renderer* renderer);
void BSGraphics_Renderer_Flush(Renderer* renderer);
void BSGraphics_Renderer_Begin(Renderer* renderer, uint32_t flags);
void BSGraphics_Renderer_End(Renderer* renderer);
void BSGraphics_State_SetCameraViewPort(void* target, const NiColorA* color, float depth, float stencil);
void BSGraphics_RenderTargetManager_SetCurrentRenderTarget(RenderPipeline*, unsigned, int, unsigned);
void BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(RenderPipeline*, unsigned, unsigned, unsigned, bool);
void BSGraphics_RenderTargetManager_SetCurrentViewportForceToRenderTargetDimensions(RenderPipeline*);

class MovieTexture;
int32_t Decompress_frame(BINK* bink, MovieTexture* texture, bool copyAll);
void Blit_RAD_3D_image_pow2(MovieTexture* texture);

class Main {
public:
    virtual void Unk00();
    virtual void ProcessEvent();
    virtual void UnmuteAudio();
    virtual void PauseMusic();
    virtual void UnPauseMusic();
    virtual void SuspendAudioThread();
    virtual void ResumeAudioThread();
    virtual void LockRenderer();
    virtual void UnlockRenderer();
    virtual void GetScreenWidth();
    virtual void GetScreenHeight();
    virtual bool IsRendererInsideFrame();

    char pad08[0x41 - 0x08];
    bool quitting;              // 0x41
};

extern Main* pMoviePlayer;

class Movie {
public:
    bool Movie_Update(bool forceContinue, bool skipClear);

    void* vtable;
    BINK* pBink;                 // 0x08
    MovieTexture* pTextureSet;    // 0x10
    uint32_t uiFrameCount;        // 0x18
    uint32_t uiNumFramesSkipped;     // 0x1c
    char pad20[0x30 - 0x20];
    uint32_t ePlayingState;             // 0x30
};

bool Movie::Movie_Update(bool abLoop, bool abLetterBoxed) {
    bool bresult = pMoviePlayer->quitting == false;
    if (bresult) {
        BSGraphics_Renderer_Lock(&BSGraphics_gRenderer);
        bool bframeReady = BinkWait(pBink) == 0;
        if (bframeReady) {
            unsigned int droppedFrames = Decompress_frame(pBink, pTextureSet, true);
            if (droppedFrames)
                uiNumFramesSkipped += droppedFrames;
            BinkNextFrame(pBink);
            uiFrameCount += droppedFrames + 1;
        }
        if (ePlayingState == Movie_PLAYING_STATE::MOVIE_PLAYING_BACKGROUND || bframeReady) {
            if (!abLetterBoxed && BSGraphics_gState_bLetterbox) {
                NiColorA viewPort(BSShaderManager_kFramebufferViewport, BSShaderManager_kFramebufferViewport_m_right, BSShaderManager_kFramebufferViewport_m_top, BSShaderManager_kFramebufferViewport_m_bottom);
                BSGraphics_State_SetCameraViewPort(&BSGraphics_gState, &viewPort, 0.0f, 1.0f);
            }
            BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, 0, BSGraphics::SRTM_CLEAR);
            BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(&BSGraphics_gRenderTargetManager, 1, BSGraphics::SRTM_CLEAR, 0, false);
            BSGraphics_RenderTargetManager_SetCurrentViewportForceToRenderTargetDimensions(&BSGraphics_gRenderTargetManager);
            BSGraphics_Renderer_Flush(&BSGraphics_gRenderer);
            bool bnewFrame = pMoviePlayer->IsRendererInsideFrame() == false;
            if (bnewFrame)
                BSGraphics_Renderer_Begin(&BSGraphics_gRenderer, 0);
            Blit_RAD_3D_image_pow2(pTextureSet);
            if (bnewFrame)
                BSGraphics_Renderer_End(&BSGraphics_gRenderer);
        }
        BSGraphics_Renderer_Unlock(&BSGraphics_gRenderer);
        bresult = uiFrameCount < pBink->Frames || abLoop;
        if (ePlayingState != Movie_PLAYING_STATE::MOVIE_PLAYING_BACKGROUND)
            Sleep(1);
    }
    return bresult;
}
}   // namespace ns_Movie_Update

// @f4 0x1424854f0  bsmovie/win32/MoviePlayer_Win32.cpp:968
void Close_RAD_3D_image_pow2();

void Movie_HandleDelete(void)
{
    Close_RAD_3D_image_pow2();
    return;
}

// @f4 0x142485500  bsmovie/win32/MoviePlayer_Win32.cpp:1061
// src: Bink imports (declared by hand)
extern "C" __declspec(dllimport) void* __stdcall BinkOpenDirectSound(uint64_t param);
extern "C" __declspec(dllimport) int __stdcall BinkSetSoundSystem(void* open, uint64_t param);

// Reasoned: selects DirectSound for Bink when asked.
void MoviePlayer_Initialize(void* unused, bool abAudioEnabled)
{
    if (abAudioEnabled)
        BinkSetSoundSystem(BinkOpenDirectSound, 0);
}

// @f4 0x142485520  bsmovie/win32/MoviePlayer_Win32.cpp:1066
extern unsigned char BSGraphics_gRenderer[];
extern void* pVertexShader;
extern void* pPixelShader;

void BSGraphics_Renderer_DestroyShader_VertexShader(void*, void*);
void BSGraphics_Renderer_DestroyShader_PixelShader(void*, void*);

void MoviePlayer_Shutdown()
{
    if (pVertexShader != 0) {
        BSGraphics_Renderer_DestroyShader_VertexShader(BSGraphics_gRenderer, pVertexShader);
    }
    if (pPixelShader != 0) {
        BSGraphics_Renderer_DestroyShader_PixelShader(BSGraphics_gRenderer, pPixelShader);
    }
}

// @f4 0x142485570  bsmovie/win32/MoviePlayer_Win32.cpp:1101
namespace ns_MoviePlayer_GetPlayingSequence {
extern "C" __declspec(dllimport) int __stdcall GetExitCodeThread(void* handle, uint32_t* exitCode);


extern "C" bool MoviePlayer_GetPlayingSequence(MoviePlayer* self)
{
    void* handle = self->hSequenceThreadHandle;
    if (handle == nullptr) {
        return false;
    }
    uint32_t iexitCode;
    GetExitCodeThread(handle, &iexitCode);
    return iexitCode == 0x103;
}
}   // namespace ns_MoviePlayer_GetPlayingSequence

// @f4 0x1424855b0  bsmovie/win32/MoviePlayer_Win32.cpp:1076
extern void *pMoviePlayer;
void MoviePlayer_PlaySequence(void *manager, void *object);

int MoviePlayer_PlaySequenceThread(void *apString)
{
    MoviePlayer_PlaySequence(pMoviePlayer, apString);
    return 0;
}

// @f4 0x1424855d0  bsmovie/win32/MoviePlayer_Win32.cpp:1083
namespace ns_MoviePlayer_StartSequence {
extern void* imp_CreateThread;
extern void* imp_ResumeThread;
extern void* imp_WaitForSingleObject;
extern int iIntroSequencePriority_uValue_str;

void SetThreadName_ulong_char(unsigned long, char const*);
void MoviePlayer_SetSequenceThreadPriority(void*, int);
unsigned long MoviePlayer_PlaySequenceThread(void*);

class MoviePlayer
{
public:
    uint8_t pad0[0x10];
    void* hSequenceThreadHandle;
    uint8_t pad18[0x2a];
    bool bLetterBoxedSequence;
    uint8_t pad43[5];
    void* OpenBinkSema;

    void StartSequence(char const* apString, bool abLetterBoxed, int aiSequencePriority);
};

// src: PC_PDB_2019 0x1424855d0
void MoviePlayer::StartSequence(char const* apString, bool abLetterBoxed, int aiSequencePriority)
{
    unsigned long isequenceThreadID;
    bool letterBoxed = abLetterBoxed;
    int priority = aiSequencePriority;
    MoviePlayer* player = this;
    char const* sequenceName = apString;

    player->hSequenceThreadHandle = ((void* (__stdcall*)(void*, void*, unsigned long (*)(void*), void*, unsigned long, unsigned long*))imp_CreateThread)(nullptr, nullptr, MoviePlayer_PlaySequenceThread, (void*)sequenceName, 4, &isequenceThreadID);
    SetThreadName_ulong_char(isequenceThreadID, "MoviePlayer");
    player->bLetterBoxedSequence = letterBoxed;

    int threadPriority = iIntroSequencePriority_uValue_str;
    if (priority == -1)
    {
        MoviePlayer_SetSequenceThreadPriority(player, threadPriority);
    }
    else
    {
        MoviePlayer_SetSequenceThreadPriority(player, priority);
    }

    ((unsigned long (__stdcall*)(void*))imp_ResumeThread)(player->hSequenceThreadHandle);
    isequenceThreadID = 0;
    ((unsigned long (__stdcall*)(void*, unsigned long))imp_WaitForSingleObject)(player->OpenBinkSema, 0xFFFFFFFF);
}
}   // namespace ns_MoviePlayer_StartSequence

// @f4 0x142485670  bsmovie/win32/MoviePlayer_Win32.cpp:1113
namespace ns_MoviePlayer_WaitForSequenceToEnd {
extern "C" __declspec(dllimport) uint32_t __stdcall WaitForSingleObject(void* handle, uint32_t milliseconds);

struct MoviePlayer {
    uint64_t unk00;
    uint64_t hMovieLoadingThreadHandle;
    void* hSequenceThreadHandle;
    uint64_t pCurrentMovie;
    uint64_t pPausedMovie;
    uint64_t pThreadLoadedMovie;
    uint64_t unk30;
    uint64_t fpThreadLoadCallback;
    uint8_t bWaitingForSequenceToEnd;
};

extern "C" void MoviePlayer_WaitForSequenceToEnd(MoviePlayer* self)
{
    void* handle = self->hSequenceThreadHandle;
    if (handle != nullptr) {
        self->bWaitingForSequenceToEnd = 1;
        WaitForSingleObject(handle, 0xFFFFFFFF);
        self->hSequenceThreadHandle = nullptr;
        self->bWaitingForSequenceToEnd = 0;
    }
}
}   // namespace ns_MoviePlayer_WaitForSequenceToEnd

// @f4 0x1424856b0  bsmovie/win32/MoviePlayer_Win32.cpp:1126
namespace ns_MoviePlayer_SetSequenceThreadPriority {
class Movie;

class MoviePlayer {
public:
    virtual ~MoviePlayer();

    void SetSequenceThreadPriority(int aiPriority);

    void* hMovieLoadingThreadHandle;
    void* hSequenceThreadHandle;
    Movie* pCurrentMovie;
    Movie* pPausedMovie;
    Movie* pThreadLoadedMovie;
    bool bUseThreadLoadedMovie;
    void* fpThreadLoadCallback;
    bool bWaitingForSequenceToEnd;
    bool bStopSequence;
    bool bLetterBoxedSequence;
    bool Loop;
    int iCurrentSequenceThreadPriority;
    BSSemaphore OpenBinkSema;
    bool bBinkOpenSignaled;
    bool StreamingInstallComplete;
};

// src: PC_PDB_2019 0x1424856b0
void MoviePlayer::SetSequenceThreadPriority(int aiPriority) {
    int iThreadPriority;
    switch (aiPriority) {
    case 0:
        iThreadPriority = THREAD_PRIORITY_LOWEST;
        break;
    case 1:
        iThreadPriority = THREAD_PRIORITY_BELOW_NORMAL;
        break;
    case 2:
        iThreadPriority = THREAD_PRIORITY_NORMAL;
        break;
    case 3:
        iThreadPriority = THREAD_PRIORITY_ABOVE_NORMAL;
        break;
    case 4:
        iThreadPriority = THREAD_PRIORITY_HIGHEST;
        break;
    case 5:
        iThreadPriority = THREAD_PRIORITY_TIME_CRITICAL;
        break;
    default:
        iThreadPriority = THREAD_PRIORITY_NORMAL;
        break;
    }
    iCurrentSequenceThreadPriority = aiPriority;
    SetThreadPriority(hSequenceThreadHandle, iThreadPriority);
}
}   // namespace ns_MoviePlayer_SetSequenceThreadPriority

// @f4 0x142485770  bsmovie/win32/MoviePlayer_Win32.cpp:1148
namespace ns_MoviePlayer_ThreadLoadMovie {
extern "C" __declspec(dllimport) void* __stdcall CreateThread(void*, size_t, unsigned long (__stdcall *)(void*), void*, unsigned long, unsigned long*);
extern "C" __declspec(dllimport) unsigned long __stdcall ResumeThread(void*);

void SetThreadName(unsigned long threadId, const char* const name);

class MoviePlayer
{
public:
    virtual void Slot0();
    void ThreadLoadMovie(const char* apFileName, void (*afpCallback)());
    static unsigned long __stdcall MovieLoadingThread(void* apParam);

    void* hMovieLoadingThreadHandle;    // 0x08
    char pad10[0x38 - 0x10];
    void (*fpThreadLoadCallback)();     // 0x38
};

// src: PC_PDB_2019 0x142485770
void MoviePlayer::ThreadLoadMovie(const char* apFileName, void (*afpCallback)())
{
    unsigned long imovieLoadingThreadID;
    fpThreadLoadCallback = afpCallback;
    hMovieLoadingThreadHandle = CreateThread(0, 0, MovieLoadingThread, (void*)apFileName, 4, &imovieLoadingThreadID);
    SetThreadName(imovieLoadingThreadID, "MovieLoader");
    ResumeThread(hMovieLoadingThreadHandle);
}
}   // namespace ns_MoviePlayer_ThreadLoadMovie

// @f4 0x1424857d0  bsmovie/win32/MoviePlayer_Win32.cpp:1168
namespace ns_MoviePlayer_ThreadLoadMovieWithSettings {
extern "C" void* __imp_CreateThread;
extern "C" void* __imp_ResumeThread;
extern "C" void SetThreadName_ulong_char(uint32_t id, const char* name);
extern "C" uint32_t MoviePlayer_MovieLoadingThreadWithSettings(void* param);

struct MoviePlayer {
    uint8_t unk00[8];
    void* hMovieLoadingThreadHandle;
    uint8_t unk10[0x28];
    void* fpThreadLoadCallback;
};

extern "C" void MoviePlayer_ThreadLoadMovieWithSettings(MoviePlayer* self, void* apSettings, void* afpCallback)
{
    self->fpThreadLoadCallback = afpCallback;
    uint32_t imovieLoadingThreadID;
    void* h = reinterpret_cast<void*(*)(void*, size_t, void*, void*, uint32_t, uint32_t*)>(__imp_CreateThread)(nullptr, 0, &MoviePlayer_MovieLoadingThreadWithSettings, apSettings, 4, &imovieLoadingThreadID);
    self->hMovieLoadingThreadHandle = h;
    SetThreadName_ulong_char(imovieLoadingThreadID, "MovieLoader");
    reinterpret_cast<uint32_t(*)(void*)>(__imp_ResumeThread)(self->hMovieLoadingThreadHandle);
}
}   // namespace ns_MoviePlayer_ThreadLoadMovieWithSettings

// @f4 0x142485850  bsmovie/win32/MoviePlayer_Win32.cpp:54
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CreateScreenQuadShape {
#define NIPOINT3_SPECIAL_MEMBERS

class BSTriShape;
class NiColorA;


namespace BSGraphics
{
    namespace Utility
    {
        // src: map BSGraphics::Utility::CreateTriShape
        BSTriShape* CreateTriShape(unsigned int, unsigned short*, unsigned int, NiPoint3*, NiPoint2*, NiColorA*, NiPoint3*,
                                   NiPoint3*, NiPoint3*, NiColorA*, NiColorA*, unsigned char*, NiColorA*, NiColorA*, float*,
                                   bool);
    }
}

namespace
{
    // src: PC_PDB_2019 0x142485850
    BSTriShape* CreateScreenQuadShape(float afX, float afY, float afWidth, float afHeight)
    {
        float fleftC = afX * 2.0f - 1.0f;
        float ftopC = 1.0f - afY * 2.0f;
        float frightC = afWidth * 2.0f + fleftC;
        float fbottomC = ftopC - afHeight * 2.0f;

        NiPoint3 posA[4] = { NiPoint3(fleftC, ftopC, 0.0f), NiPoint3(fleftC, fbottomC, 0.0f), NiPoint3(frightC, fbottomC, 0.0f),
                             NiPoint3(frightC, ftopC, 0.0f) };
        NiPoint2 texcoordA[4] = { { 0.0f, 0.0f }, { 0.0f, 1.0f }, { 1.0f, 1.0f }, { 1.0f, 0.0f } };
        // Q14: the PDB lists indicesA before texcoordA; declared last, the locals are stored in the game's order.
        unsigned short indicesA[6] = { 0, 1, 2, 0, 2, 3 };

        return BSGraphics::Utility::CreateTriShape(2, indicesA, 4, posA, texcoordA, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, false);
    }
}
}   // namespace ns_CreateScreenQuadShape
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x142485990  bsmovie/win32/MoviePlayer_Win32.cpp:87
extern unsigned char MoviePlayer_v[];
extern unsigned char MoviePlayer_p[];
extern unsigned char BSGraphics_gRenderer[];
extern void* pVertexShader;
extern void* pPixelShader;

void* BSGraphics_Renderer_CreateVertexShaderFromBuffer(void*, void*, uint32_t, int, uint64_t, int64_t, int64_t);
void* BSGraphics_Renderer_CreatePixelShaderFromBuffer(void*, void*, uint32_t, int, int64_t, int64_t);

void CreateShaders()
{
    pVertexShader = BSGraphics_Renderer_CreateVertexShaderFromBuffer(BSGraphics_gRenderer, MoviePlayer_v, 636, 0, 0xc0300000000fffull, 0, 0);
    pPixelShader = BSGraphics_Renderer_CreatePixelShaderFromBuffer(BSGraphics_gRenderer, MoviePlayer_p, 696, 0, 0, 0);
}

// @f4 0x142485a10  bsmovie/win32/MoviePlayer_Win32.cpp:136
// src: PDB 1.10.155 name Round_up_to_next_2_power.
// Rounds a size up to the next bucket: values up to 2 are kept, then 4, 8, 16, 32, 64, 128, 256, 512, and 1024
// for anything larger.
unsigned int Round_up_to_next_2_power(unsigned int value)
{
    if (value > 16) {
        if (value > 64) {
            if (value > 128) {
                if (value > 256) {
                    return value > 512 ? 1024 : 512;
                }
                return 256;
            }
            return 128;
        }
        return value > 32 ? 64 : 32;
    }
    if (value > 4) {
        return value > 8 ? 16 : 8;
    }
    return value > 2 ? 4 : value;
}

// @f4 0x1424862c0  bsmovie/win32/MoviePlayer_Win32.cpp:419
namespace ns_Close_RAD_3D_image_pow2 {
namespace BSGraphics
{
    class Texture;

    class Renderer
    {
    public:
        void DecRef(Texture* apTexture);
    };
}

class MemoryManager
{
public:
    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);

public:
    static MemoryManager& GetSingleton();
};

extern BSGraphics::Renderer BSGraphics_gRenderer;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

class BSTriShape
{
public:
    virtual void* Destroy(uint32_t auiFlags);
    virtual void DeleteThis();

    long refCount;
};

template <class T>
class NiPointer
{
public:
    void Release()
    {
        T* pObject = m_pObject;
        if (pObject)
        {
            long count = _InterlockedDecrement(&pObject->refCount);
            if (count == 0)
                pObject->DeleteThis();
        }
    }

    T* m_pObject;
};

struct ShapeArray : BSTArrayHeapAllocator, BSTArrayBase
{
    void Clear()
    {
        NiPointer<BSTriShape>* items = static_cast<NiPointer<BSTriShape>*>(data);
        if (items)
        {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i)
            {
                items->Release();
                ++items;
            }
            Deallocate();
            size = 0;
        }
    }
};

struct BINKTEXTURESET
{
    unsigned int pixel_size;
    unsigned int width;
    unsigned int height;
    unsigned int texture_count;
    int lin_texture;
    unsigned int pitch;
    unsigned int total_textures;
    unsigned int textures_across;
    unsigned int textures_down;
    unsigned int remnant_width;
    unsigned int remnant_height;
    unsigned int remnant_input_width;
    unsigned int remnant_input_height;
    unsigned int maximum_texture_size;
    BSGraphics::Texture** d3d_textures;
    ShapeArray ShapesA;
    BSGraphics::Texture* texture;
};

// src: PC_PDB_2019 0x1424862c0
void Close_RAD_3D_image_pow2(BINKTEXTURESET* rad_image)
{
    if (rad_image->d3d_textures)
    {
        for (unsigned int i = 0; i < rad_image->total_textures; ++i)
        {
            if (rad_image->d3d_textures[i])
                BSGraphics_gRenderer.DecRef(rad_image->d3d_textures[i]);
        }
        rad_image->d3d_textures = 0;
        rad_image->ShapesA.Clear();
        MemoryManager::GetSingleton().Deallocate(rad_image, false);
    }
}
}   // namespace ns_Close_RAD_3D_image_pow2

// @f4 0x1424863b0  bsmovie/win32/MoviePlayer_Win32.cpp:462
namespace ns_Lock_RAD_3D_image_pow2 {
// src: PC_PDB_2019 0x1424863b0

namespace BSGraphics {

class Texture;

enum Map {
    Map_WriteDiscard = 4
};

class TextureAccess {
public:
    void* MappedResource_pData;
    uint32_t MappedResource_RowPitch;
    uint32_t reserved;
};

class Renderer {
public:
    bool MapTexture(Texture* tex, Map mapMode, TextureAccess& access);
};

} // namespace BSGraphics

extern "C" BSGraphics::Renderer BSGraphics_gRenderer;

struct BINKTEXTURESET {
    uint32_t unk00[3];
    uint32_t texture_count;
    uint32_t unk10[2];
    uint32_t total_textures;
    uint32_t textures_across;
    uint32_t textures_down;
    uint32_t remnant_width;
    uint32_t remnant_height;
    uint32_t unk2c[2];
    uint32_t maximum_texture_size;
    BSGraphics::Texture** d3d_textures;
};

int Lock_RAD_3D_image_pow2(BINKTEXTURESET* rad_image, void* out_pixel_buffer, unsigned int* out_buffer_pitch,
                           unsigned int* src_x, unsigned int* src_y,
                           unsigned int* src_w, unsigned int* src_h) {
    if (rad_image->texture_count < rad_image->total_textures) {
        BSGraphics::TextureAccess textureAccess;
        if (BSGraphics_gRenderer.MapTexture(rad_image->d3d_textures[rad_image->texture_count], BSGraphics::Map_WriteDiscard, textureAccess)) {
            if (out_pixel_buffer) {
                *reinterpret_cast<void**>(out_pixel_buffer) = textureAccess.MappedResource_pData;
            }
            if (out_buffer_pitch) {
                *out_buffer_pitch = textureAccess.MappedResource_RowPitch;
            }
            uint32_t idx = rad_image->texture_count;
            uint32_t cols = (rad_image->remnant_width != 0 ? 1 : 0) + rad_image->textures_across;
            uint32_t y = idx / cols;
            uint32_t x = idx - y * cols;
            if (src_x) {
                *src_x = x * rad_image->maximum_texture_size;
            }
            if (src_y) {
                *src_y = y * rad_image->maximum_texture_size;
            }
            if (src_w) {
                *src_w = (x >= rad_image->textures_across) ? rad_image->remnant_width : rad_image->maximum_texture_size;
            }
            if (src_h) {
                if (y >= rad_image->textures_down) {
                    *src_h = rad_image->remnant_height;
                } else {
                    *src_h = rad_image->maximum_texture_size;
                }
            }
            ++rad_image->texture_count;
            return 1;
        }
    }
    rad_image->texture_count = 0;
    return 0;
}
}   // namespace ns_Lock_RAD_3D_image_pow2

// @f4 0x142486500  bsmovie/win32/MoviePlayer_Win32.cpp:550
namespace ns_Setup_Renderstate {
struct F4Ctx {
    uint32_t flags00;       // +0x00
    uint8_t pad04[0x14];    // +0x04
    uint32_t flags18;       // +0x18
    uint8_t pad1c[0xac];    // +0x1c
    uint32_t f0c8;          // +0xc8
    uint8_t pad0cc[0x294];  // +0xcc
    uint32_t f360;          // +0x360
    uint8_t pad364[0x3c];   // +0x364
    uint32_t f3a0;          // +0x3a0
};

struct F4Base {
    uint8_t pad00[0x1b70];
    F4Ctx ctx;              // +0x1b70
};

extern __declspec(thread) F4Base* BSGraphics_pCurContext;
extern F4Base* BSGraphics_pDefaultContext;

namespace {

inline F4Ctx* F4GetCtx()
{
    if (BSGraphics_pCurContext != nullptr) {
        return &BSGraphics_pCurContext->ctx;
    }
    return &BSGraphics_pDefaultContext->ctx;
}

}  // namespace

void Setup_Renderstate()
{
    F4Ctx* ctx = F4GetCtx();
    if (ctx->f0c8 != 0) {
        ctx->flags00 |= 0x10;
        ctx->f0c8 = 0;
    }

    ctx = F4GetCtx();
    if (ctx->f3a0 != 2) {
        ctx->flags18 |= 1;
        ctx->f3a0 = 2;
    }

    ctx = F4GetCtx();
    if (ctx->f360 != 0) {
        ctx->flags18 |= 1;
        ctx->f360 = 0;
    }
}
}   // namespace ns_Setup_Renderstate

// @f4 0x1424865c0  bsmovie/win32/MoviePlayer_Win32.cpp:563
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_Blit_RAD_3D_image_pow2 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

namespace BSGraphics {
class Renderer;
struct Texture {
  void *pSRView;
  char details[0x34];
  unsigned char uiMinLOD;
};
}


using BSGraphics::Renderer;
using BSGraphics::Texture;

struct DirtyMask {
  unsigned bits;
  void set(unsigned slot) { bits |= 1u << slot; }
};
struct RendererShadowState {
  unsigned uiDirty;
  char flags[0x10];
  unsigned uiPSTextureDirty;
  DirtyMask uiPSTextureStateDirty;
  char state[0xa8 - 0x1c];
  unsigned eDepthStencilDepthMode;
  char blend[0xc8 - 0xac];
  unsigned eAlphaBlendMode;
  char targets[0x360 - 0xcc];
  unsigned ePSTextureAddressMode[16];
  unsigned ePSTextureFilterMode[16];
  void *pPSTexture[16];
  unsigned uiPSTextureMinLodMode[16];
  void setMode(unsigned value) {
    if (eDepthStencilDepthMode != value) {
      uiDirty |= 4;
      eDepthStencilDepthMode = value;
    }
  }
};
struct RenderThread {
  char context[0x1b70];
  RendererShadowState state;
};
extern __declspec(thread) RenderThread *BSGraphics_pCurContext;
extern RenderThread *BSGraphics_pDefaultContext;
static inline RendererShadowState &currentState() {
  return BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
}
static inline void bindTexture(unsigned slot, Texture *value) {
  void *pSRView = value ? value->pSRView : 0;
  RendererShadowState &pipeline = currentState();
  if (pipeline.pPSTexture[slot] != pSRView) {
    pipeline.uiPSTextureDirty |= 1u << slot;
    pipeline.pPSTexture[slot] = pSRView;
    if (value && pipeline.uiPSTextureMinLodMode[slot] != value->uiMinLOD) {
      pipeline.uiPSTextureMinLodMode[slot] = value->uiMinLOD;
      pipeline.uiPSTextureStateDirty.set(slot);
    }
  }
}
extern void CreateShaders();
extern void *pVertexShader, *pPixelShader;
extern Renderer BSGraphics_gRenderer;
extern void BSGraphics_Renderer_SetShaders(Renderer *, void *, void *, void *, void *);
extern void BSGraphics_Renderer_DrawTriShape_BSGraphicsRenderer(Renderer *, void *, unsigned, unsigned);
struct BINKTEXTURESET {
  unsigned pixel_size, width, height, texture_count;
  int lin_texture;
  unsigned pitch, total_textures;
  unsigned textures_across, textures_down, remnant_width, remnant_height;
  unsigned remnant_input_width, remnant_input_height, maximum_texture_size;
  Texture **d3d_textures;
  BSTArray<NiPointer<BSTriShape>, BSTArrayHeapAllocator> ShapesA;
  Texture *texture;

  void drawGeometry(unsigned index) {
    BSTriShape *shape = static_cast<NiPointer<BSTriShape> *>(ShapesA.QBuffer())[index];
    BSGraphics_Renderer_DrawTriShape_BSGraphicsRenderer(&BSGraphics_gRenderer, shape->pRendererData, 0, shape->TriangleCount);
  }

  void drawTile(Texture **&cursor, unsigned &index) {
    bindTexture(0, *cursor);
    ++cursor;
    drawGeometry(index++);
  }
};

// @f4-second-body 0x142486500
static void Setup_Renderstate() {
  RendererShadowState &blend = currentState();
  if (blend.eAlphaBlendMode) {
    blend.uiDirty |= 16;
    blend.eAlphaBlendMode = 0;
  }
  RendererShadowState &filter = currentState();
  if (filter.ePSTextureFilterMode[0] != 2) {
    filter.uiPSTextureStateDirty.set(0);
    filter.ePSTextureFilterMode[0] = 2;
  }
  RendererShadowState &address = currentState();
  if (address.ePSTextureAddressMode[0]) {
    address.uiPSTextureStateDirty.set(0);
    address.ePSTextureAddressMode[0] = 0;
  }
}

// src: PC_PDB_2019 0x1424865c0
void Blit_RAD_3D_image_pow2(BINKTEXTURESET *rad_image) {
  Setup_Renderstate();
  currentState().setMode(0);
  Texture **textures = rad_image->d3d_textures;
  if (!pVertexShader)
    CreateShaders();
  BSGraphics_Renderer_SetShaders(&BSGraphics_gRenderer, pVertexShader, 0, 0, pPixelShader);
  unsigned uicurShape = 0;
  for (unsigned y = 0; y < rad_image->textures_down; ++y) {
    for (unsigned x = 0; x < rad_image->textures_across; ++x) {
      rad_image->drawTile(textures, uicurShape);
    }
    if (rad_image->remnant_width) {
      rad_image->drawTile(textures, uicurShape);
    }
  }
  if (rad_image->remnant_height) {
    for (unsigned x = 0; x < rad_image->textures_across; ++x) {
      rad_image->drawTile(textures, uicurShape);
    }
    if (rad_image->remnant_width) {
      bindTexture(0, *textures);
      rad_image->drawGeometry(uicurShape);
    }
  }
  currentState().setMode(2);
  bindTexture(0, 0);
}
}   // namespace ns_Blit_RAD_3D_image_pow2
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x142486970  bsmovie/win32/MoviePlayer_Win32.cpp:677
namespace ns_Decompress_frame {
extern "C" __declspec(dllimport) void BinkDoFrame(void* bink);
extern "C" __declspec(dllimport) uint32_t BinkShouldSkip(void* bink);
extern "C" __declspec(dllimport) void BinkNextFrame(void* bink);
extern "C" __declspec(dllimport) uint32_t BinkCopyToBufferRect(void* bink, void* dest, uint32_t destPitch,
                                                               uint32_t destHeight, uint32_t destX, uint32_t destY,
                                                               uint32_t srcX, uint32_t srcY, uint32_t srcW,
                                                               uint32_t srcH, uint32_t flags);

extern uint8_t BSGraphics_gRenderer;

struct BINK {
    uint32_t Width;
    uint32_t Height;
};


struct TextureAccess {
    void* MappedResource_pData;
    uint32_t MappedResource_RowPitch;
};

bool BSGraphics_Renderer_MapTexture(void* context, void* frameData, uint32_t mode, TextureAccess* out);
void BSGraphics_Renderer_UnmapTexture(void* context, void* frameData);

// src: PC_PDB_2019 0x142486970
uint32_t Decompress_frame(BINK* bink, BINKTEXTURESET* image, bool aCopyAll)
{
    uint32_t flags = (aCopyAll ? 0x80000000u : 0u) | 3u;
    uint32_t droppedFrames = 0;

    BinkDoFrame(bink);
    while (BinkShouldSkip(bink)) {
        BinkNextFrame(bink);
        BinkDoFrame(bink);
        ++droppedFrames;
    }

    uint32_t zero = 0;
    while (image->texture_count < image->total_textures) {
        TextureAccess buffer;
        if (!BSGraphics_Renderer_MapTexture(&BSGraphics_gRenderer, image->d3d_textures[image->texture_count], BSGraphics::MAP_WRITE_DISCARD, &buffer))
            break;

        uint32_t frame = image->texture_count;
        uint32_t divisor = image->textures_across + (image->remnant_width != 0);
        uint32_t row = frame / divisor;
        uint32_t column = frame - row * divisor;
        uint32_t tile = image->maximum_texture_size;
        uint32_t srcX = column * tile;
        uint32_t srcY = row * tile;
        uint32_t srcW = column >= image->textures_across ? image->remnant_width : tile;
        uint32_t src_h = row < image->textures_down ? tile : image->remnant_height;

        image->texture_count = frame + 1;
        bool skipped = BinkCopyToBufferRect(bink, buffer.MappedResource_pData, buffer.MappedResource_RowPitch, bink->Height,
                                              zero, zero, srcX, srcY, srcW, src_h, flags) != 0;
        BSGraphics_Renderer_UnmapTexture(&BSGraphics_gRenderer, image->d3d_textures[image->texture_count - 1]);
        if (!skipped)
            continue;
        return droppedFrames;
    }

    image->texture_count = zero;
    return droppedFrames;
}
}   // namespace ns_Decompress_frame

// @f4 0x142486b20  bscore/BSTArray.inl:629
struct RefCounted {
    void* field_00;
    unsigned int m_uiRefCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(&object->m_uiRefCount);
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_NiPointer_BSTriShape_BSTArrayHeapAllocator_Add_BSTriShape(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int iindex = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (iindex != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[iindex]) RefPointer(item);
    }
    return iindex;
}

// @f4 0x142486bc0  bscore/bsautolock.h:99
namespace ns_BSAutoLock_BSGraphics_Renderer_BSAutoLockDefaultPolicy_ctor {
struct Object;

struct Object
{
	unsigned __int64 pLock;
};

void BSGraphics_Renderer_Lock(unsigned __int64);

Object* BSAutoLock_BSGraphics_Renderer_BSAutoLockDefaultPolicy_ctor(Object* apThis, unsigned __int64 arLock)
{
	apThis->pLock = arLock;
	BSGraphics_Renderer_Lock(arLock);
	return apThis;
}
}   // namespace ns_BSAutoLock_BSGraphics_Renderer_BSAutoLockDefaultPolicy_ctor

// @f4 0x142486c20  bscore/BSTArray.inl:731
namespace ns_BSTArray_NiPointer_BSTriShape_BSTArrayHeapAllocator_AddUninitialized {
struct NiPointerBSTriShape;  // NiPointer<BSTriShape>

// BSTArray<NiPointer<BSTriShape>, BSTArrayHeapAllocator>
struct NiPointerBSTriShapeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerBSTriShapeArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<BSTriShape>) */);
}
}   // namespace ns_BSTArray_NiPointer_BSTriShape_BSTArrayHeapAllocator_AddUninitialized
