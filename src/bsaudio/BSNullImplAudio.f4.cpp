// Functions of bsaudio/BSNullImplAudio in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>

// @f4 0x141af0f20
namespace ns_BSNullImplAudio_Init {
extern __declspec(thread) int32_t etMemContextS_2;
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    int32_t saved;
};

class MemoryManager {
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
protected:
    static void UpdateInitState(char* mgr, unsigned int* state);
    friend class BSNullImplAudioListener;
};

extern char MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

class BSNullImplAudioListener {
public:
    BSNullImplAudioListener() throw();
    static void* operator new(size_t size) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager::UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
    }
    char pad[0x48];
};

class BSAudio {
public:
    virtual bool Init();
    BSNullImplAudioListener* pListener;
    char pad[4];
    bool bInit;
};

class BSNullImplAudio : public BSAudio {
public:
    virtual bool Init();
};

// src: PC_PDB_2019 0x141af0f20
bool BSNullImplAudio::Init()
{
    MemoryContextScope scope(0x2e);
    pListener = new BSNullImplAudioListener();
    bInit = true;
    return true;
}
}   // namespace ns_BSNullImplAudio_Init

// @f4 0x141af0fc0
namespace ns_BSNullImplAudio_Shutdown {
typedef uint64_t vfunc_t(...);

class BSNullImplAudio;
class BSNullImplAudio {
public:
    virtual void Shutdown();
};

extern __declspec(thread) uint32_t etMemContextS_2;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x141af0fc0
void BSNullImplAudio::Shutdown()
{
    uint8_t *self = (uint8_t *)this;
    uint64_t *v2;

    MemoryContextScope ctx0(0x2e);
    v2 = *(uint64_t **)(self + 8);
    self[0x14] = (uint8_t)0x0;
    if (v2 != (uint64_t *)0x0) {
        (*(vfunc_t *)(*(vfunc_t **)*v2))(v2,1);
    }
    *(uint64_t *)(self + 8) = 0;
    return;
}
}   // namespace ns_BSNullImplAudio_Shutdown
