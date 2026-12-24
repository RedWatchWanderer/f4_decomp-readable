// Functions of game/misc/BGSMoviePlayer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <xmmintrin.h>
#include <math.h>

// @f4 0x140d1d3f0
namespace ns_BGSMoviePlayer_Destroy {
void MoviePlayer_StopCurrentMovie(char*);
extern char* pMoviePlayer_2;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BGSMoviePlayer_Destroy()
{
    char* value1 = pMoviePlayer_2;
    MoviePlayer_StopCurrentMovie(value1);
    char* value3 = pMoviePlayer_2;
    if (value3 != 0) {
        char* value4 = *reinterpret_cast<char**>(value3);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value3))[0](value3, 1);
    }
    pMoviePlayer_2 = 0;
}
}   // namespace ns_BGSMoviePlayer_Destroy

// @f4 0x140d1d430
namespace ns_BGSMoviePlayer_ctor {
extern "C" void MoviePlayer_ctor(void* self);
extern "C" void* BSAudioManager_QInstance();
extern "C" void MoviePlayer_Initialize(void* self, uint8_t flag);
extern "C" void* BGSMoviePlayer_vftable;

struct BGSMoviePlayer {
    void* vtable;
};

extern "C" BGSMoviePlayer* BGSMoviePlayer_ctor(BGSMoviePlayer* self)
{
    MoviePlayer_ctor(self);
    self->vtable = &BGSMoviePlayer_vftable;
    uint8_t* p = static_cast<uint8_t*>(BSAudioManager_QInstance());
    MoviePlayer_Initialize(self, p[0x20c] & 1);
    return self;
}
}   // namespace ns_BGSMoviePlayer_ctor

// @f4 0x140d1d470
namespace ns_BGSMoviePlayer_dtor {
extern void* BGSMoviePlayer_vftable[];
void MoviePlayer_Shutdown(void* apThis);
void MoviePlayer_dtor(void* apThis);

void BGSMoviePlayer_dtor(void** apThis)
{
	*apThis = BGSMoviePlayer_vftable;
	MoviePlayer_Shutdown(apThis);
	MoviePlayer_dtor(apThis);
}
}   // namespace ns_BGSMoviePlayer_dtor

// @f4 0x140d1d4a0
namespace ns_BGSMoviePlayer_MuteAudio {
extern int uMovieFadeGameAudioMS_uValue_str;
void TESAudio_PauseUnpauseAllAudio(unsigned char, int);

void BGSMoviePlayer_MuteAudio()
{
    TESAudio_PauseUnpauseAllAudio(1, uMovieFadeGameAudioMS_uValue_str);
}
}   // namespace ns_BGSMoviePlayer_MuteAudio

// @f4 0x140d1d4c0
namespace ns_BGSMoviePlayer_UnmuteAudio {
extern int uMovieFadeGameAudioMS_uValue_str;
void TESAudio_PauseUnpauseAllAudio(int, int);

void BGSMoviePlayer_UnmuteAudio()
{
    TESAudio_PauseUnpauseAllAudio(0, uMovieFadeGameAudioMS_uValue_str);
}
}   // namespace ns_BGSMoviePlayer_UnmuteAudio

// @f4 0x140d1d4e0
namespace ns_BGSMoviePlayer_PauseMusic {
void BSMusicEvent_ProcessEvent(void*);
extern char string_2[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BGSMoviePlayer_PauseMusic()
{
    struct Local20 {
        uint64_t f0;
        uint32_t f8;
        uint32_t unusedC;
        char* f10;
    };
    Local20 out1;
    out1.f0 = 0x0;
    out1.f10 = string_2;
    out1.f8 = 0x3;
    BSMusicEvent_ProcessEvent(&out1);
}
}   // namespace ns_BGSMoviePlayer_PauseMusic

// @f4 0x140d1d520
namespace ns_BGSMoviePlayer_UnPauseMusic {
void BSMusicEvent_ProcessEvent(void*);
extern char string_2[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BGSMoviePlayer_UnPauseMusic()
{
    struct Local20 {
        uint64_t f0;
        uint32_t f8;
        uint32_t unusedC;
        char* f10;
    };
    Local20 out1;
    out1.f0 = 0x0;
    out1.f10 = string_2;
    out1.f8 = 0x4;
    BSMusicEvent_ProcessEvent(&out1);
}
}   // namespace ns_BGSMoviePlayer_UnPauseMusic

// @f4 0x140d1d560
namespace ns_BGSMoviePlayer_LockRenderer {
extern uint8_t BSGraphics_gRenderer;
void* BSGraphics_Renderer_Lock(void*);

void* BGSMoviePlayer_LockRenderer(void) {
    return BSGraphics_Renderer_Lock(&BSGraphics_gRenderer);
}
}   // namespace ns_BGSMoviePlayer_LockRenderer

// @f4 0x140d1d580
namespace ns_BGSMoviePlayer_UnlockRenderer {
extern uint8_t BSGraphics_gRenderer;
void* BSGraphics_Renderer_Unlock(void*);

void* BGSMoviePlayer_UnlockRenderer(void) {
    return BSGraphics_Renderer_Unlock(&BSGraphics_gRenderer);
}
}   // namespace ns_BGSMoviePlayer_UnlockRenderer

// @f4 0x140d1d5a0
namespace ns_BGSMoviePlayer_GetScreenWidth {
// mov eax, dword ptr [rip -> BSGraphics_gState_uiBackBufferWidth]. // src: reasoned name

extern "C" { extern int BSGraphics_gState_uiBackBufferWidth; }

int BGSMoviePlayer_GetScreenWidth(void)
{
    return BSGraphics_gState_uiBackBufferWidth;
}
}   // namespace ns_BGSMoviePlayer_GetScreenWidth

// @f4 0x140d1d5b0
namespace ns_BGSMoviePlayer_GetScreenHeight {
// mov eax, dword ptr [rip -> BSGraphics_gState_uiBackBufferHeight]. // src: reasoned name

extern "C" { extern int BSGraphics_gState_uiBackBufferHeight; }

int BGSMoviePlayer_GetScreenHeight(void)
{
    return BSGraphics_gState_uiBackBufferHeight;
}
}   // namespace ns_BGSMoviePlayer_GetScreenHeight

// @f4 0x140d1d5c0
namespace ns_BGSMoviePlayer_IsRendererInsideFrame {
extern uint8_t BSGraphics_gState_bInsideFrame;

uint32_t BGSMoviePlayer_IsRendererInsideFrame()
{
    return BSGraphics_gState_bInsideFrame;
}
}   // namespace ns_BGSMoviePlayer_IsRendererInsideFrame

// @f4 0x140d1d5d0
namespace ns_BGSMoviePlayer_QueueResourceDeletion {
struct BINKTEXTURESET;

struct MovieResource
{
    BINKTEXTURESET *pTextureSet;
    unsigned int uiQueueFrame;
};

extern unsigned int Main_iFrameCounter;

void __fastcall DeferredDeleter_Add_MovieResource(MovieResource *pResource);

void __fastcall BGSMoviePlayer_QueueResourceDeletion(void * /*this*/, BINKTEXTURESET *apTextureSet)
{
    MovieResource del;

    del.pTextureSet = apTextureSet;
    del.uiQueueFrame = Main_iFrameCounter;
    DeferredDeleter_Add_MovieResource(&del);
}
}   // namespace ns_BGSMoviePlayer_QueueResourceDeletion

// @f4 0x140d1d600
namespace ns_BGSMoviePlayer_GetMainThreadID {
struct BGSMoviePlayer_GetMainThreadID_State
{
    uint8_t  unk00[0x40];
    uint32_t value; // 0x40
};

extern BGSMoviePlayer_GetMainThreadID_State* appMain_2;

// Reasoned: the global state's value, or 0 without a state.
uint32_t BGSMoviePlayer_GetMainThreadID()
{
    BGSMoviePlayer_GetMainThreadID_State* state = appMain_2;
    if (state)
        return state->value;
    return 0;
}
}   // namespace ns_BGSMoviePlayer_GetMainThreadID

// @f4 0x140d1d620
namespace ns_MovieResource_ctor {
struct Object
{
    Object* MovieResource_ctor(void* pointer, uint32_t value);

    void* pointer; // 0x00
    uint32_t value; // 0x08
};

// Constructor.
Object* Object::MovieResource_ctor(void* pointer, uint32_t value)
{
    this->pointer = pointer;
    this->value = value;
    return this;
}
}   // namespace ns_MovieResource_ctor

// @f4 0x140d1d630
namespace ns_BGSMoviePlayer_scalar_deleting_dtor {
void MoviePlayer_Shutdown(void* object);
extern const void* const BGSMoviePlayer_vftable[];
void MoviePlayer_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BGSMoviePlayer; REASONED destroys the object and conditionally releases its storage.
void* DeleteBGSMoviePlayer(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = BGSMoviePlayer_vftable;
    MoviePlayer_Shutdown(object);
    MoviePlayer_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BGSMoviePlayer_scalar_deleting_dtor

// @f4 0x140d1d6a0
namespace ns_BGSMoviePlayer_ResumeAudioThread {
class BGSMoviePlayer;

// src: RTTI (slot 6 of BGSMoviePlayer's vtable); the function's name is not known. It does nothing (an empty virtual function).
void BGSMoviePlayer_ResumeAudioThread(BGSMoviePlayer* object)
{
}
}   // namespace ns_BGSMoviePlayer_ResumeAudioThread

// @f4 0x140d1d6b0
namespace ns_BGSMoviePlayer_SuspendAudioThread {
class BGSMoviePlayer;

// src: RTTI (slot 5 of BGSMoviePlayer's vtable); the function's name is not known. It does nothing (an empty virtual function).
void BGSMoviePlayer_SuspendAudioThread(BGSMoviePlayer* object)
{
}
}   // namespace ns_BGSMoviePlayer_SuspendAudioThread
