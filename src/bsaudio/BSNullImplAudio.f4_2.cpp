// Functions of bsaudio/BSNullImplAudio in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <xaudio2.h>
#include <Windows.h>
#include <x3daudio.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <string.h>
#include "BSFixedString.h"

// @f4 0x141af1030
namespace ns_BSNullImplAudio_GetGameSound {
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context
extern char MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }

    uint32_t saved;
};

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
    void* AllocateChecked(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return Allocate(size, 0, false);
    }

protected:
    static void UpdateInitState(char* buffer, unsigned* state) throw();
};

namespace BSResource
{
    struct FileID
    {
        unsigned int uiFile;
        unsigned int uiExt;
    };

    struct ID : FileID
    {
        unsigned int uiDir;
    };
}

class BSGameSound
{
public:
    virtual ~BSGameSound();
    char pad08[0xc0];
};

class BSNullImplGameSound : public BSGameSound
{
public:
    BSNullImplGameSound(const BSResource::ID& arFile);
};

class BSAudio
{
public:
    virtual ~BSAudio();
    virtual void Slot01();
    virtual void Slot02();
    virtual BSGameSound* GetGameSound(const BSResource::ID& arFile);
};

class BSNullImplAudio : public BSAudio
{
public:
    virtual BSGameSound* GetGameSound(const BSResource::ID& arFile);
};

// src: PC_PDB_2019 0x141af1030
BSGameSound* BSNullImplAudio::GetGameSound(const BSResource::ID& arFile)
{
    ScopedMemoryContext scope(0x2f);
    void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->AllocateChecked(0xd8);
    return memory ? new (memory) BSNullImplGameSound(arFile) : 0;
}
}   // namespace ns_BSNullImplAudio_GetGameSound

// @f4 0x141af10e0
namespace ns_BSNullImplAudio_ReleaseGameSound {
// The allocation context of the current thread.  src: reasoned
extern __declspec(thread) int32_t etMemContextS_2;

// src: reasoned
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    int32_t saved;
};

// src: PC_PDB_2019 0x141af10e0
class BSGameSound {
public:
    virtual void VSlot00();         // src: reasoned
    virtual ~BSGameSound();         // src: reasoned
};

// src: PC_PDB_2019 0x141af10e0
class BSAudio {
public:
    virtual void VSlot00();         // src: reasoned
};

// src: PC_PDB_2019 0x141af10e0
class BSNullImplAudio : public BSAudio {
public:
    virtual void ReleaseGameSound(BSGameSound* apSound);
};

// src: PC_PDB_2019 0x141af10e0
void BSNullImplAudio::ReleaseGameSound(BSGameSound* apSound) {
    MemoryContextScope context(0x2f);
    delete apSound;
}
}   // namespace ns_BSNullImplAudio_ReleaseGameSound
