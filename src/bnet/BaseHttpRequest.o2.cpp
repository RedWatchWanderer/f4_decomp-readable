// Functions of bnet/BaseHttpRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <thr/xtimec.h>
#include <random>
#include <stdint.h>
#include <stdexcept>
#include <new>
#include <stdlib.h>
#include <windows.h>
#include <stdio.h>

// @f4 0x14267f160
namespace ns_bnet_BaseHttpRequest_CheckForFailureOrDelay {
// Global timing settings; only the fields read here are named.
struct TimingSettings
{
    uint8_t headerData[0x1a7f8];
    bool enabled;              // 0x1a7f8
    uint8_t pad[7];
    double firstThreshold;     // 0x1a800
    double secondThreshold;    // 0x1a808
};

// Object whose timing state is refreshed.
struct TimedObject
{
    uint8_t headerData[0x215c8];
    bool firstReached;   // 0x215c8
    bool secondReached;  // 0x215c9
    uint8_t pad[6];
    long long deadline;  // 0x215d0
};

extern TimingSettings* bnet_g_bnet;

bool bnet_CheckRandom(double threshold);
long long bnet_GetDelayDuration();

// Re-evaluates both thresholds; when only the second is reached, schedules the next deadline.
void bnet_BaseHttpRequest_CheckForFailureOrDelay(TimedObject* object)
{
    if (bnet_g_bnet->enabled)
    {
        object->firstReached = bnet_CheckRandom(bnet_g_bnet->firstThreshold);
        if (!object->firstReached)
        {
            object->secondReached = bnet_CheckRandom(bnet_g_bnet->secondThreshold);
            if (object->secondReached)
                object->deadline = bnet_GetDelayDuration() * 10000 + _Xtime_get_ticks();
        }
    }
}
}   // namespace ns_bnet_BaseHttpRequest_CheckForFailureOrDelay

// @f4 0x14267f480
namespace ns_bnet_BaseHttpRequest_GetAdditionalInfo {
// bnet::BaseHttpRequest virtual slot 5: returns an empty C string.
const char* bnet_BaseHttpRequest_GetAdditionalInfo()
{
    return "";
}
}   // namespace ns_bnet_BaseHttpRequest_GetAdditionalInfo

// @f4 0x14267f590
namespace ns_bnet_BaseHttpRequest_GetOperationId {
// bnet_BaseHttpRequest_GetOperationId: returns all-ones (-1) â€” an invalid/index sentinel.
// src: reasoned â€” `or rax,-1; ret` is the canonical 64-bit return of -1.
long long bnet_BaseHttpRequest_GetOperationId(void* self) {
    return -1;
}
}   // namespace ns_bnet_BaseHttpRequest_GetOperationId

// @f4 0x14267f740
namespace ns_bnet_BaseHttpRequest_GetServerUrl {
namespace bnet_NetString_128_1_1_ctor_2
{
    struct BNetFixedString;
}

uint64_t bnet_impl_StringUtil_CodePointLength_char(const char* apStr);
void bnet_impl_FixedWString_128_1_1_bnet_impl_StdAllocator_wchar_t_Set_char_u_int64(bnet_NetString_128_1_1_ctor_2::BNetFixedString* apStr, const char* apSrc, uint64_t auiLen);

namespace bnet_NetString_128_1_1_ctor_2
{
    struct BNetHeapBuffer
    {
        char* pFirst;
        char* pLast;
        char* pEnd;

        BNetHeapBuffer()
            : pFirst(0)
            , pLast(0)
            , pEnd(0)
        {
        }
    };

    // The empty string, complete before the text is copied in.
    struct BNetStorage
    {
        BNetHeapBuffer m_heap;
        void* pAlloc;
        uint16_t usInline;

        BNetStorage()
            : pAlloc(0)
            , usInline(0)
        {
            m_heap.pLast = m_heap.pFirst;
        }
        ~BNetStorage();
    };

    struct BNetFixedString : BNetStorage
    {

        BNetFixedString()
        {
        }

        BNetFixedString(const char* apStr)
        {
            uint64_t uiLen = bnet_impl_StringUtil_CodePointLength_char(apStr);
            bnet_impl_FixedWString_128_1_1_bnet_impl_StdAllocator_wchar_t_Set_char_u_int64(this, apStr, uiLen + 1);
        }

        BNetFixedString(const BNetFixedString& arOther);
    };
}

class StringProvider
{
public:
    virtual ~StringProvider();
    virtual void VFunc1();
    virtual const bnet_NetString_128_1_1_ctor_2::BNetFixedString& GetString(uint32_t auiId) const;
};

struct OptionValue
{
    uint8_t pad00[0x08];
    uint32_t uiId;
    bool bHasId;
    uint8_t pad0D[0x03];
    const char* pStrBegin;
    uint8_t pad18[0x08];
    const char* pStrEnd;
    uint8_t pad28[0x08];
    char szInline[0x80];
    bool bHasInline;
    uint8_t padB1[0xB7];
    StringProvider* pProvider;

    bnet_NetString_128_1_1_ctor_2::BNetFixedString bnet_BaseHttpRequest_GetServerUrl() const;
};

bnet_NetString_128_1_1_ctor_2::BNetFixedString OptionValue::bnet_BaseHttpRequest_GetServerUrl() const
{
    if (bHasInline)
    {
        const char* pStr = (pStrEnd - pStrBegin != 0) ? pStrBegin : szInline;
        return bnet_NetString_128_1_1_ctor_2::BNetFixedString(pStr);
    }
    if (pProvider && bHasId)
    {
        return bnet_NetString_128_1_1_ctor_2::BNetFixedString(pProvider->GetString(uiId));
    }
    return bnet_NetString_128_1_1_ctor_2::BNetFixedString();
}
}   // namespace ns_bnet_BaseHttpRequest_GetServerUrl

// @f4 0x14267f810
namespace ns_bnet_BaseHttpRequest_HasBNETKey {
struct Object;

struct Object
{
	char pad00[0x215c0];
	unsigned __int64 u215c0;
};

void bnet_GlobalInfo_HasBNETKey(unsigned __int64);

void bnet_BaseHttpRequest_HasBNETKey(Object* apThis)
{
	bnet_GlobalInfo_HasBNETKey(apThis->u215c0);
}
}   // namespace ns_bnet_BaseHttpRequest_HasBNETKey

// @f4 0x14267f870
namespace ns_bnet_BaseHttpRequest_LateSetup {
// Does nothing (an empty override or callback).
void bnet_BaseHttpRequest_LateSetup()
{
}
}   // namespace ns_bnet_BaseHttpRequest_LateSetup

// @f4 0x14267f880
namespace ns_bnet_BaseHttpRequest_OnConnectionFailure {
extern "C" void bnet_Logger_Log_bnet_BdkNetworkLogT_bnet_LoggerSeverity_char(int level, const char* message);
extern "C" void bnet_HttpConnection_Close(void* self);
extern "C" uint64_t bnet_BaseHttpRequest_GetOrCreateConnection(void* self, int a);
extern "C" void* bnet_Logger_s_logFct;
extern "C" int bnet_Logger_s_minSeverity;
extern "C" int bnet_Logger_s_maxDetail;

struct Cls {
    uint8_t unk00[8];
    uint32_t unk08;
    uint8_t unk0c;
    uint8_t unk0d[0xa3];
    uint8_t unk_b0;
    uint8_t unk_b1[0xb7];
    void* unk_168;
    uint8_t unk_170[8];
    uint8_t unk_178[0x18];
    uint64_t unk_190;
};

extern "C" uint64_t bnet_BaseHttpRequest_OnConnectionFailure(Cls* self, int a)
{
    void* provider = self->unk_168;
    if (provider != nullptr && self->unk0c != 0) {
        void** vtbl = *reinterpret_cast<void***>(provider);
        uint32_t r8d = self->unk08;
        return reinterpret_cast<uint64_t(*)(void*, int, uint32_t)>(vtbl[4])(provider, a, r8d);
    }
    if (self->unk_b0 == 0) {
        if (bnet_Logger_s_logFct != nullptr && bnet_Logger_s_minSeverity <= 5 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkNetworkLogT_bnet_LoggerSeverity_char(5, "No connection provider or Url provided");
        }
        return 0x1000000000003ULL;
    }
    bnet_HttpConnection_Close(self->unk_178);
    self->unk_190 = 0;
    bnet_BaseHttpRequest_GetOrCreateConnection(self, a);
    return self->unk_190;
}
}   // namespace ns_bnet_BaseHttpRequest_OnConnectionFailure
