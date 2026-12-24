// Functions of bnet/UgcRemoveReleaseNoteRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <string.h>

// @f4 0x14263f840
namespace ns_bnet_UgcRemoveReleaseNoteRequest_ctor {
extern unsigned char string_2809[];
extern unsigned char string_2824[];
extern unsigned char string_2867[];
extern unsigned char str_ugc_content_remove_release_note[];
extern unsigned char bnet_UgcRemoveReleaseNoteRequest_vftable[];
void bnet_impl_JsonBuilder_AddKeyValue_char(__int64, __int64, __int64);
void bnet_HttpRequest_ctor(__int64, int, __int64, __int64, int, __int64, unsigned char);
void bnet_impl_JsonBuilder_AddKeyValue_int(__int64, __int64, int);
void bnet_impl_JsonBuilder_ObjectBegin_void(__int64);
void bnet_impl_JsonBuilder_ObjectEnd(__int64);
void bnet_BaseHttpRequest_AddBNETKey(__int64);
void bnet_BaseHttpRequest_AddContentType(__int64, __int64);
void bnet_BaseHttpRequest_AddFingerprint(__int64);
void bnet_BaseHttpRequest_AddUserToken_bnet_User_bool(__int64, __int64, unsigned char);
int bnet_ConversionUtil_ToInt(__int64);

struct M0_bnet_HttpRequest_dtor { __int64 d[1]; M0_bnet_HttpRequest_dtor(int p0, __int64 p1, __int64 p2, int p3, __int64 p4, unsigned char p5) { bnet_HttpRequest_ctor((__int64)this, p0, p1, p2, p3, p4, p5); } ~M0_bnet_HttpRequest_dtor(); };
struct C_14263f840 {
    M0_bnet_HttpRequest_dtor m0;
    C_14263f840(__int64 value, __int64 arg2, __int64 value2, __int64 value3, __int64 arg5);
};
C_14263f840::C_14263f840(__int64 value, __int64 arg2, __int64 value2, __int64 value3, __int64 arg5)
    : m0(6, arg2, (__int64)str_ugc_content_remove_release_note, 3, arg5, 0)
{
    __int64 self = (__int64)this;
    *(__int64*)self = (__int64)bnet_UgcRemoveReleaseNoteRequest_vftable;
    bnet_BaseHttpRequest_AddBNETKey(self);
    bnet_BaseHttpRequest_AddFingerprint(self);
    bnet_BaseHttpRequest_AddContentType(self, (__int64)string_2809);
    bnet_BaseHttpRequest_AddUserToken_bnet_User_bool(self, value, 1);
    bnet_impl_JsonBuilder_ObjectBegin_void(self + 136664);
    bnet_impl_JsonBuilder_AddKeyValue_char(self + 136664, (__int64)string_2824, value2);
    bnet_impl_JsonBuilder_AddKeyValue_int(self + 136664, (__int64)string_2867, (unsigned int)bnet_ConversionUtil_ToInt(value3));
    bnet_impl_JsonBuilder_ObjectEnd(self + 136664);
}
}   // namespace ns_bnet_UgcRemoveReleaseNoteRequest_ctor

// @f4 0x14263f930
namespace ns_bnet_UgcRemoveReleaseNoteRequest_dtor {
struct Member {
    ~Member();   // 0x14260c2a0
};

struct Base {
    virtual ~Base();   // 0x14260c030
};

struct HttpRequest : public Base {
    char unk08[0x215d0];
    Member m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest();
};

// src: PDB 1.10.155
HttpRequest::~HttpRequest() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace ns_bnet_UgcRemoveReleaseNoteRequest_dtor

// @f4 0x14263fa10
namespace ns_bnet_UgcRemoveReleaseNoteRequest_ApplyResponse {
struct Input
{
    uint32_t field_0;
    uint32_t field_4;
};

struct Target
{
    uint8_t field_0[0x18];
    void* field_18;
};

struct Owner
{
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4(void* output, void* value);
    uint8_t field_8[0x22640];
    Target* target;
};

void bnet_HttpRequest_SetResponseInfo(Owner* owner, Input* input, Input* again, void* extra, int flags);
uint32_t bnet_HttpResponse_GetCode(Input* input);
void* bnet_StatusCodeToUslError(uint32_t first, uint32_t second);
char bnet_HttpResponse_HasError(Input* input);
void bnet_impl_UniquePtrFactory_StaticCast_6(void* output, Target** target);

// Reads an input record, derives a value from it, then hands it to a virtual call or stores it in the target.
void* bnet_UgcRemoveReleaseNoteRequest_ApplyResponse(Owner* owner, void* output, Input* input, void* extra)
{
    bnet_HttpRequest_SetResponseInfo(owner, input, input, extra, 0);
    uint32_t first = input->field_4;
    uint32_t second = bnet_HttpResponse_GetCode(input);
    void* value = bnet_StatusCodeToUslError(first, second);
    if (bnet_HttpResponse_HasError(input))
    {
        owner->slot_4(output, value);
    }
    else
    {
        owner->target->field_18 = value;
        bnet_impl_UniquePtrFactory_StaticCast_6(output, &owner->target);
    }
    return output;
}
}   // namespace ns_bnet_UgcRemoveReleaseNoteRequest_ApplyResponse
