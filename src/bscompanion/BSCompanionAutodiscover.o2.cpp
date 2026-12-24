// Functions of bscompanion/BSCompanionAutodiscover in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <winsock2.h>
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include <functional>
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <new>
#include <utility>
#include <intrin.h>
#include <windows.h>

// @f4 0x141b0a150
namespace ns_BSCompanionAutodiscover_Run {
extern unsigned BSSocketError_WOULDBLOCK;  // BSSocketError::WOULDBLOCK.PlatformCode
extern unsigned BSSocketError_CONNRESET;  // BSSocketError::CONNRESET.PlatformCode
extern unsigned BSSocketError_TIMEDOUT;  // BSSocketError::TIMEDOUT.PlatformCode
extern unsigned BSSocketError_NONE;  // BSSocketError::NONE.PlatformCode

// src: PDB 1.10.155
class BSSocketError
{
public:
    BSSocketError() {}
    BSSocketError(const BSSocketError& other) : PlatformCode(other.PlatformCode) {}

    int PlatformCode;
};

// src: PDB 1.10.155
class BSUDPSocket
{
public:
    BSSocketError Receive(char* buffer, int length, unsigned __int64& bytesReceived, sockaddr_in& clientAddr) const;

    void* m_handle;  // 0x00
};

// src: PC_PDB_2019 0x141b0a150
class BSCompanionAutodiscover
{
public:
    void Run();
    void RespondToRequest(const sockaddr_in& clientAddr) const;

private:
    void* m_vftable;            // 0x00
    char m_singleton[8];        // 0x08
    BSUDPSocket Socket;         // 0x10
    char m_thread[0x60];        // 0x18
    bool bShouldRun;            // 0x78
    volatile bool bIsBusy;      // 0x79
};

void BSCompanionAutodiscover::Run()
{
    if (!bShouldRun)
        return;

    sockaddr_in clientAddr;
    char buffer[128];
    unsigned __int64 bytesReceived;

    while (bShouldRun)
    {
        bytesReceived = 0;

        int platformCode;

        do
        {
            platformCode = Socket.Receive(buffer, 128, bytesReceived, clientAddr).PlatformCode;

            if (!bShouldRun)
                return;
        }
        while (BSSocketError_NONE != platformCode
               && (BSSocketError_WOULDBLOCK == platformCode || BSSocketError_TIMEDOUT == platformCode
                   || BSSocketError_CONNRESET == platformCode));

        if (!bShouldRun)
            return;

        RespondToRequest(clientAddr);
    }
}
}   // namespace ns_BSCompanionAutodiscover_Run

// @f4 0x141b0a220
namespace ns_BSCompanionAutodiscover_sRun {
void BSCompanionAutodiscover_Run();

int BSCompanionAutodiscover_sRun()
{
    BSCompanionAutodiscover_Run();
    return 0;
}
}   // namespace ns_BSCompanionAutodiscover_sRun

// @f4 0x141b0a320
namespace ns_BSCompanionAutodiscover_scalar_deleting_dtor {
extern "C" void* BSCompanionAutodiscover_vftable;
extern "C" void BSThread_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;
extern "C" void* BSTSingletonSDMBase_pinstanceS_283;

struct BSCompanionAutodiscover {
    void* vtable;
    uint64_t unk08[2];
    uint64_t unk18;
};

extern "C" BSCompanionAutodiscover* BSCompanionAutodiscover_scalar_deleting_dtor(BSCompanionAutodiscover* self, uint32_t flags)
{
    self->vtable = &BSCompanionAutodiscover_vftable;
    BSThread_dtor(&self->unk18);
    BSTSingletonSDMBase_pinstanceS_283 = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSCompanionAutodiscover_scalar_deleting_dtor

// @f4 0x141b0a390
namespace ns_BSTSingletonSDMOpStaticBuffer_BSCompanionAutodiscover_Create {
extern const unsigned char BSCompanionAutodiscover_vftable[];
extern unsigned char BSTSingletonSDMOpStaticBuffer_BSCompanionAutodiscover_QBuffer_cBuffer[];
extern unsigned char cBuffer_16_BSCompanionAutodiscover[];
extern unsigned char BSTSingletonSDMBase_pinstanceS_283[];
extern unsigned char cBuffer_24_BSCompanionAutodiscover[];
extern unsigned char cBuffer_120[];

void BSUDPSocket_ctor(void*);
unsigned char* BSCompanionThread_ctor(unsigned char*);

void* BSTSingletonSDMOpStaticBuffer_BSCompanionAutodiscover_Create(void* apArg1)
{
    void* __restrict instance = BSTSingletonSDMOpStaticBuffer_BSCompanionAutodiscover_QBuffer_cBuffer;
    void* vftable = const_cast<unsigned char*>(BSCompanionAutodiscover_vftable);
    void* __restrict threadData = cBuffer_16_BSCompanionAutodiscover;
    *reinterpret_cast<void**>(BSTSingletonSDMBase_pinstanceS_283) = instance;
    *reinterpret_cast<void**>(instance) = vftable;
    BSUDPSocket_ctor(threadData);
    BSCompanionThread_ctor(cBuffer_24_BSCompanionAutodiscover);
    *reinterpret_cast<char*>(cBuffer_120) = 0;
    return instance;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_BSCompanionAutodiscover_Create

// @f4 0x141b0a3f0
namespace ns_BSTSingletonSDM_InitSDM_BSCompanionAutodiscover {
extern "C" void* BSCompanionAutodiscover_vftable;
extern "C" void* BSTSingletonSDMBase_pinstanceS_283;
extern "C" void* BSTSingletonSDMOpStaticBuffer_BSCompanionAutodiscover_QBuffer_cBuffer;
extern "C" char cBuffer_16_BSCompanionAutodiscover;
extern "C" char cBuffer_24_BSCompanionAutodiscover;
extern "C" uint8_t cBuffer_120;
extern "C" void BSUDPSocket_ctor(void* self);
extern "C" void BSCompanionThread_ctor(void* self);

extern "C" void BSTSingletonSDM_InitSDM_BSCompanionAutodiscover()
{
    if (BSTSingletonSDMBase_pinstanceS_283 != nullptr) {
        return;
    }
    void* rbx = &BSTSingletonSDMOpStaticBuffer_BSCompanionAutodiscover_QBuffer_cBuffer;
    BSTSingletonSDMBase_pinstanceS_283 = rbx;
    BSTSingletonSDMOpStaticBuffer_BSCompanionAutodiscover_QBuffer_cBuffer = &BSCompanionAutodiscover_vftable;
    BSUDPSocket_ctor(&cBuffer_16_BSCompanionAutodiscover);
    BSCompanionThread_ctor(&cBuffer_24_BSCompanionAutodiscover);
    BSTSingletonSDMBase_pinstanceS_283 = rbx;
    cBuffer_120 = 0;
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSCompanionAutodiscover

// @f4 0x141b0a450
namespace ns_BSTSingletonSDMBase_InitSDM_BSCompanionAutodiscover {
extern "C" void* BSCompanionAutodiscover_vftable;
extern "C" void* BSTSingletonSDMBase_pinstanceS_283;
extern "C" void* BSTSingletonSDMOpStaticBuffer_BSCompanionAutodiscover_QBuffer_cBuffer;
extern "C" char cBuffer_16_BSCompanionAutodiscover;
extern "C" char cBuffer_24_BSCompanionAutodiscover;
extern "C" uint8_t cBuffer_120;
extern "C" void BSUDPSocket_ctor(void* self);
extern "C" void BSCompanionThread_ctor(void* self);

extern "C" void BSTSingletonSDMBase_InitSDM_BSCompanionAutodiscover()
{
    if (BSTSingletonSDMBase_pinstanceS_283 != nullptr) {
        return;
    }
    void* rbx = &BSTSingletonSDMOpStaticBuffer_BSCompanionAutodiscover_QBuffer_cBuffer;
    BSTSingletonSDMBase_pinstanceS_283 = rbx;
    BSTSingletonSDMOpStaticBuffer_BSCompanionAutodiscover_QBuffer_cBuffer = &BSCompanionAutodiscover_vftable;
    BSUDPSocket_ctor(&cBuffer_16_BSCompanionAutodiscover);
    BSCompanionThread_ctor(&cBuffer_24_BSCompanionAutodiscover);
    BSTSingletonSDMBase_pinstanceS_283 = rbx;
    cBuffer_120 = 0;
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSCompanionAutodiscover

// @f4 0x141b0a4b0
namespace ns_BSTSingletonSDM_KillSDM_BSCompanionAutodiscover {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* BSTSingletonSDMBase_pinstanceS_283;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void BSTSingletonSDM_KillSDM_BSCompanionAutodiscover() {
    if (BSTSingletonSDMBase_pinstanceS_283) {
        BSTSingletonSDMBase_pinstanceS_283->Destroy(false);
        BSTSingletonSDMBase_pinstanceS_283 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSCompanionAutodiscover

// @f4 0x141b0a4e0
namespace ns_BSTSingletonSDMBase_KillSDM_BSCompanionAutodiscover {
// BSCompanionAutodiscover: the singleton object (destroyed through its virtual destructor).
class BSCompanionAutodiscover {
public:
    virtual ~BSCompanionAutodiscover();
};

extern BSCompanionAutodiscover* BSTSingletonSDMBase_pinstanceS_283_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSCompanionAutodiscover,BSTSingletonSDMOpStaticBuffer<BSCompanionAutodiscover>>>
struct BSCompanionAutodiscoverSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSCompanionAutodiscoverSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_283_global) {
        BSTSingletonSDMBase_pinstanceS_283_global->~BSCompanionAutodiscover();
        BSTSingletonSDMBase_pinstanceS_283_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSCompanionAutodiscover
