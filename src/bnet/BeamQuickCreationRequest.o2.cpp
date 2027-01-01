// Functions of bnet/BeamQuickCreationRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include <stdint.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1426c1e50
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

// @f4 0x1426c2270
struct AddFingerprintRequest;
struct Object2;

struct AddFingerprintRequest
{
    uint8_t pad0[0x22648];
    Object2* m22648;
};

struct Object2
{
    uint8_t pad0[0x258];
    unsigned char m248;
};


const char* bnet_BaseHttpRequest_GetAdditionalInfo(AddFingerprintRequest*, int, void*);

const char* bnet_BeamQuickCreationRequest_GetAdditionalInfo(AddFingerprintRequest* apArg1, int apArg2, void* apArg3)
{
    bool is199 = false;
    switch (apArg2)
    {
    case 0x190:
        return "Possible causes:\n    -  Empty or malformed JSON request body\n";
    case 0x191:
        return "Possible causes:\n    - Invalid or missing X-Client-API-key header\n";
    case 0x199:
        is199 = true;
        break;
    }
    if (is199)
    {
        return "Possible causes:\n    - Username or e-mail address is already taken\n";
    }
    if (apArg1->m22648 != 0)
    {
        return (const char*)((uint8_t*)apArg1->m22648 + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(apArg1, apArg2, apArg3);
}
