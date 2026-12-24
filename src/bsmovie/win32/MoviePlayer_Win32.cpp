// Functions of bsmovie/win32/MoviePlayer_Win32 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <sys/stat.h>
#include "BSTEventSink.h"

// @f4 0x142485000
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

// The movie player singleton behind pMoviePlayer_2 (src: RTTI vtables and BGSMoviePlayer::Create, which stores the
// object there). MoviePlayer is the interface; BGSMoviePlayer implements the pure slots. The slot and member names
// below are reasoned from how this function uses them.
class MoviePlayer
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Lock();
    virtual void Unlock();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual DWORD GetThreadID();

    bool IsRunning() const
    {
        if (!hThread)
        {
            return false;
        }
        DWORD exitCode;
        GetExitCodeThread(hThread, &exitCode);
        return exitCode == STILL_ACTIVE;
    }
    void Wake()
    {
        ReleaseSemaphore(hSemaphore, 1, NULL);
        bWoken = true;
    }

    void* unk08;
    HANDLE hThread; // 0x10
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    HANDLE hSemaphore; // 0x48
    bool bWoken;       // 0x50
};

extern MoviePlayer* pMoviePlayer_2;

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
    unsigned int uiaudioTrack = arSettings.PreferredAudioTrack;
    struct stat stats;
    const char* pvideoPath = NULL;
    if (stat(localizedVideoPath, &stats) != -1)
    {
        pvideoPath = localizedVideoPath;
        uiaudioTrack = 1;
    }
    else if (stat(defaultVideoPath, &stats) != -1)
    {
        pvideoPath = defaultVideoPath;
    }

    if (pvideoPath)
    {
        unsigned int uibinkOpenFlags = 0;
        if (arSettings.Options & (OPTION_PRELOAD_IF_SMALL | OPTION_PRELOAD_ALWAYS))
        {
            if (stats.st_size <= GetPreloadSizeLimit() || (arSettings.Options & OPTION_PRELOAD_ALWAYS))
            {
                uibinkOpenFlags |= BINKPRELOADALL;
            }
        }
        SelectSoundTrack(uiaudioTrack, uibinkOpenFlags);
        // Off the player's own thread, Bink must not start its background reader.
        DWORD currentThread = GetCurrentThreadId();
        if (currentThread != pMoviePlayer_2->GetThreadID())
        {
            uibinkOpenFlags |= BINKNOTHREADEDIO;
        }

        pMoviePlayer_2->Lock();
        pBink = BinkOpen(pvideoPath, uibinkOpenFlags);
        if (!pBink)
        {
            ePlayingState = PLAYING_STATE_NONE;
        }
        else
        {
            SetupAudioHandler(uiaudioTrack);
        }
        if (pMoviePlayer_2->IsRunning())
        {
            pMoviePlayer_2->Wake();
        }
        pMoviePlayer_2->Unlock();
    }

    return pBink != NULL;
}
}   // namespace ns_Movie_OpenBink

// @f4 0x142485200
namespace ns_Movie_LoadBink {
// src: PC_PDB_2019 0x142485200
//
// Opens the Bink video described by the playback settings and rebuilds the
// scaling and offset values used to draw it.

struct BINKTEXTURESET;

class MoviePlayer
{
public:
    float CalculateScale(unsigned int uiWidth, unsigned int uiHeight, bool abFullscreen);
    float CalculateXOffset(float fScale, unsigned int uiWidth, bool abFullscreen);
    float CalculateYOffset(float fScale, unsigned int uiHeight, bool abFullscreen);
};

extern MoviePlayer* pMoviePlayer_2;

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
        unsigned int m_uiWidth;    // +0x00
        unsigned int m_uiHeight;   // +0x04
    };

    bool LoadBink(PlaybackSettings const& arSettings);
    bool OpenBink(PlaybackSettings const& arSettings);

    char m_pad00[8];
    BinkData* m_pBinkData;             // +0x08
    BINKTEXTURESET* m_pTextureSet;     // +0x10
    char m_pad18[0x0c];
    float m_fScale;                    // +0x24
    float m_fXOffset;                  // +0x28
    float m_fYOffset;                  // +0x2c
    int m_iUnknown30;                  // +0x30
};

bool Movie::LoadBink(PlaybackSettings const& arSettings)
{
    if (this->m_pBinkData == 0)
    {
        if (!this->OpenBink(arSettings))
            return false;
    }

    this->m_fScale = pMoviePlayer_2->CalculateScale(
        this->m_pBinkData->m_uiWidth, this->m_pBinkData->m_uiHeight, arSettings.m_bFullscreen);
    this->m_fXOffset = pMoviePlayer_2->CalculateXOffset(
        this->m_fScale, this->m_pBinkData->m_uiWidth, arSettings.m_bFullscreen);
    this->m_fYOffset = pMoviePlayer_2->CalculateYOffset(
        this->m_fScale, this->m_pBinkData->m_uiHeight, arSettings.m_bFullscreen);

    this->m_pTextureSet = Open_RAD_3D_image_pow2(
        this->m_pBinkData->m_uiWidth, this->m_pBinkData->m_uiHeight, 4, 0x100,
        this->m_fScale, this->m_fXOffset, this->m_fYOffset);

    if (this->m_pTextureSet == 0)
    {
        this->m_iUnknown30 = 0;
        return false;
    }

    return true;
}
}   // namespace ns_Movie_LoadBink

// @f4 0x142485310
namespace ns_Movie_Update {
struct BINK {
    uint32_t width;
    uint32_t height;
    uint32_t frames;    // 0x08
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
int32_t Decompress_frame_MoviePlayer_Win32(BINK* bink, MovieTexture* texture, bool copyAll);
void Blit_RAD_3D_image_pow2_BINKTEXTURESET(MovieTexture* texture);

class Main {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual bool IsRenderTargetBound();

    char pad08[0x41 - 0x08];
    bool quitting;              // 0x41
};

extern Main* pMoviePlayer_2;

class BinkMoviePlayer {
public:
    bool Movie_Update(bool forceContinue, bool skipClear);

    void* vtable;
    BINK* bink;                 // 0x08
    MovieTexture* texture;    // 0x10
    uint32_t frameCount;        // 0x18
    uint32_t skippedFrames;     // 0x1c
    char pad20[0x30 - 0x20];
    uint32_t state;             // 0x30
};

bool BinkMoviePlayer::Movie_Update(bool forceContinue, bool skipClear) {
    bool result = pMoviePlayer_2->quitting == false;
    if (result) {
        BSGraphics_Renderer_Lock(&BSGraphics_gRenderer);
        bool frameReady = BinkWait(bink) == 0;
        if (frameReady) {
            int32_t skipped = Decompress_frame_MoviePlayer_Win32(bink, texture, true);
            if (skipped)
                skippedFrames += skipped;
            BinkNextFrame(bink);
            frameCount += skipped + 1;
        }
        if (state == 2 || frameReady) {
            if (!skipClear && BSGraphics_gState_bLetterbox) {
                NiColorA color(BSShaderManager_kFramebufferViewport, BSShaderManager_kFramebufferViewport_m_right, BSShaderManager_kFramebufferViewport_m_top, BSShaderManager_kFramebufferViewport_m_bottom);
                BSGraphics_State_SetCameraViewPort(&BSGraphics_gState, &color, 0.0f, 1.0f);
            }
            BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, 0, 0);
            BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(&BSGraphics_gRenderTargetManager, 1, 0, 0, false);
            BSGraphics_RenderTargetManager_SetCurrentViewportForceToRenderTargetDimensions(&BSGraphics_gRenderTargetManager);
            BSGraphics_Renderer_Flush(&BSGraphics_gRenderer);
            bool bindTarget = pMoviePlayer_2->IsRenderTargetBound() == false;
            if (bindTarget)
                BSGraphics_Renderer_Begin(&BSGraphics_gRenderer, 0);
            Blit_RAD_3D_image_pow2_BINKTEXTURESET(texture);
            if (bindTarget)
                BSGraphics_Renderer_End(&BSGraphics_gRenderer);
        }
        BSGraphics_Renderer_Unlock(&BSGraphics_gRenderer);
        result = frameCount < bink->frames || forceContinue;
        if (state != 2)
            Sleep(1);
    }
    return result;
}
}   // namespace ns_Movie_Update

// @f4 0x1424854f0
namespace ns_Movie_HandleDelete {
void Close_RAD_3D_image_pow2_BINKTEXTURESET();

void Movie_HandleDelete(void)
{
    Close_RAD_3D_image_pow2_BINKTEXTURESET();
    return;
}
}   // namespace ns_Movie_HandleDelete

// @f4 0x142485500
namespace ns_MoviePlayer_Initialize {
// src: Bink imports (declared by hand)
extern "C" __declspec(dllimport) void* __stdcall BinkOpenDirectSound(uint64_t param);
extern "C" __declspec(dllimport) int __stdcall BinkSetSoundSystem(void* open, uint64_t param);

// Reasoned: selects DirectSound for Bink when asked.
void MoviePlayer_Initialize(void* unused, bool enable)
{
    if (enable)
        BinkSetSoundSystem(BinkOpenDirectSound, 0);
}
}   // namespace ns_MoviePlayer_Initialize

// @f4 0x142485520
namespace ns_MoviePlayer_Shutdown {
extern unsigned char BSGraphics_gRenderer[];
extern void* pVertexShader_2;
extern void* pPixelShader;

void BSGraphics_Renderer_DestroyShader_BSGraphics_VertexShader(void*, void*);
void BSGraphics_Renderer_DestroyShader_BSGraphics_PixelShader(void*, void*);

void MoviePlayer_Shutdown()
{
    if (pVertexShader_2 != 0) {
        BSGraphics_Renderer_DestroyShader_BSGraphics_VertexShader(BSGraphics_gRenderer, pVertexShader_2);
    }
    if (pPixelShader != 0) {
        BSGraphics_Renderer_DestroyShader_BSGraphics_PixelShader(BSGraphics_gRenderer, pPixelShader);
    }
}
}   // namespace ns_MoviePlayer_Shutdown

// @f4 0x142485570
namespace ns_MoviePlayer_GetPlayingSequence {
extern "C" __declspec(dllimport) int __stdcall GetExitCodeThread(void* handle, uint32_t* exitCode);

struct MoviePlayer_GetPlayingSequence_Struct {
    uint64_t unk00;
    uint64_t unk08;
    void* threadHandle;
};

extern "C" bool MoviePlayer_GetPlayingSequence(MoviePlayer_GetPlayingSequence_Struct* self)
{
    void* handle = self->threadHandle;
    if (handle == nullptr) {
        return false;
    }
    uint32_t exitCode;
    GetExitCodeThread(handle, &exitCode);
    return exitCode == 0x103;
}
}   // namespace ns_MoviePlayer_GetPlayingSequence

// @f4 0x1424855b0
namespace ns_MoviePlayer_PlaySequenceThread {
extern void *pMoviePlayer_2;
void MoviePlayer_PlaySequence(void *manager, void *object);

int MoviePlayer_PlaySequenceThread(void *object)
{
    MoviePlayer_PlaySequence(pMoviePlayer_2, object);
    return 0;
}
}   // namespace ns_MoviePlayer_PlaySequenceThread

// @f4 0x1424855d0
namespace ns_MoviePlayer_StartSequence {
extern void* imp_CreateThread;
extern void* imp_ResumeThread;
extern void* imp_WaitForSingleObject;
extern int iIntroSequencePriority_uValue_str;
extern char string_2672;

void SetThreadName_u_long_char(unsigned long, char const*);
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
    SetThreadName_u_long_char(isequenceThreadID, &string_2672);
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

// @f4 0x142485670
namespace ns_MoviePlayer_WaitForSequenceToEnd {
extern "C" __declspec(dllimport) uint32_t __stdcall WaitForSingleObject(void* handle, uint32_t milliseconds);

struct MoviePlayer_WaitForSequenceToEnd_Struct {
    uint64_t unk00;
    uint64_t unk08;
    void* handle;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t unk40;
};

extern "C" void MoviePlayer_WaitForSequenceToEnd(MoviePlayer_WaitForSequenceToEnd_Struct* self)
{
    void* handle = self->handle;
    if (handle != nullptr) {
        self->unk40 = 1;
        WaitForSingleObject(handle, 0xFFFFFFFF);
        self->handle = nullptr;
        self->unk40 = 0;
    }
}
}   // namespace ns_MoviePlayer_WaitForSequenceToEnd

// @f4 0x1424856b0
namespace ns_MoviePlayer_SetSequenceThreadPriority {
class Movie;
class BSSemaphore {
public:
    void* hSemaphore;
};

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

// @f4 0x142485770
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

// @f4 0x1424857d0
namespace ns_MoviePlayer_ThreadLoadMovieWithSettings {
extern "C" void* __imp_CreateThread;
extern "C" void* __imp_ResumeThread;
extern "C" const char string_2673[];
extern "C" void SetThreadName_u_long_char(uint32_t id, const char* name);
extern "C" uint32_t MoviePlayer_MovieLoadingThreadWithSettings(void* param);

struct Cls {
    uint8_t unk00[8];
    void* thread;
    uint8_t unk10[0x28];
    void* unk38;
};

extern "C" void MoviePlayer_ThreadLoadMovieWithSettings(Cls* self, void* param, void* arg)
{
    self->unk38 = arg;
    uint32_t threadId;
    void* h = reinterpret_cast<void*(*)(void*, size_t, void*, void*, uint32_t, uint32_t*)>(__imp_CreateThread)(nullptr, 0, reinterpret_cast<void*>(&MoviePlayer_MovieLoadingThreadWithSettings), param, 4, &threadId);
    self->thread = h;
    SetThreadName_u_long_char(threadId, string_2673);
    reinterpret_cast<uint32_t(*)(void*)>(__imp_ResumeThread)(self->thread);
}
}   // namespace ns_MoviePlayer_ThreadLoadMovieWithSettings

// @f4 0x142485990
namespace ns_CreateShaders {
extern unsigned char MoviePlayer_v[];
extern unsigned char MoviePlayer_p[];
extern unsigned char BSGraphics_gRenderer[];
extern void* pVertexShader_2;
extern void* pPixelShader;

void* BSGraphics_Renderer_CreateVertexShaderFromBuffer(void*, void*, uint32_t, int, uint64_t, int64_t, int64_t);
void* BSGraphics_Renderer_CreatePixelShaderFromBuffer(void*, void*, uint32_t, int, int64_t, int64_t);

void CreateShaders()
{
    pVertexShader_2 = BSGraphics_Renderer_CreateVertexShaderFromBuffer(BSGraphics_gRenderer, MoviePlayer_v, 636, 0, 0xc0300000000fffull, 0, 0);
    pPixelShader = BSGraphics_Renderer_CreatePixelShaderFromBuffer(BSGraphics_gRenderer, MoviePlayer_p, 696, 0, 0, 0);
}
}   // namespace ns_CreateShaders

// @f4 0x142485a10
namespace ns_Round_up_to_next_2_power {
// Rounds a size up to the next bucket: values up to 2 are kept, then 4, 8, 16, 32, 64, 128, 256, 512, and 1024
// for anything larger.  src: reasoned name
unsigned int RoundUpToBucketSize(unsigned int size)
{
    if (size > 16) {
        if (size > 64) {
            if (size > 128) {
                if (size > 256) {
                    return size > 512 ? 1024 : 512;
                }
                return 256;
            }
            return 128;
        }
        return size > 32 ? 64 : 32;
    }
    if (size > 4) {
        return size > 8 ? 16 : 8;
    }
    return size > 2 ? 4 : size;
}
}   // namespace ns_Round_up_to_next_2_power
