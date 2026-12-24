// Functions of bnet/VCCS/Wallet in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <memory>
#include <stdint.h>
#include <intrin.h>
#include <vector>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x142685280
namespace ns_bnet_VCCS_Wallet_Balance_scalar_deleting_dtor {
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void* block);
struct Object {
    char pad00[8];
    void* first;  // 08
    void* last;   // 10
    void* end;    // 18
};
void operator_delete_void(void* memory);

// Frees the object's block (through the function at 0x1465a34c0), freeing the object when flags bit 0 is set.
Object* bnet_VCCS_Wallet_Balance_scalar_deleting_dtor(Object* object, uint32_t flags)
{
    if (object->first) {
        bnet_impl_detail_ToValue_ctor_helper_address(object->first);
        object->first = 0;
        object->last = 0;
        object->end = 0;
    }
    if (flags & 1) {
        operator_delete_void(object);
    }
    return object;
}
}   // namespace ns_bnet_VCCS_Wallet_Balance_scalar_deleting_dtor

// @f4 0x1426852d0
namespace ns_bnet_VCCS_Wallet_BalanceRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_void(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_void(p);
    }
    return p;
}
}   // namespace ns_bnet_VCCS_Wallet_BalanceRequest_scalar_deleting_dtor

// @f4 0x142685630
namespace ns_bnet_VCCS_Wallet_BuildUrl_char {
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

void bnet_Url_ctor_char(Url* url, const char* text);
void bnet_Url_AppendQuery_char_char(Url* url, const char* key, const char* value);

class bnet_Url_dtor
{
public:
    bnet_Url_dtor(const char* text) { bnet_Url_ctor_char(this, text); }
    ~bnet_Url_dtor();

    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[4000];
    char delimiters[2];
};

namespace bnet
{
namespace VCCS
{
namespace Wallet
{
// The original function is local to its source file; this namespace stands in for that file.
namespace WalletBalanceFile
{
// src: PDB 1.10.155 0x142685630
Url BuildUrl(const char* currencyExternalId)
{
    Url url("/wallet/balance");
    bnet_Url_AppendQuery_char_char(&url, "currency_external_id", currencyExternalId);
    return url;
}
}
}
}
}
}   // namespace ns_bnet_VCCS_Wallet_BuildUrl_char

// @f4 0x142686340
namespace ns_bnet_VCCS_Wallet_PurchaseRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_void(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_void(p);
    }
    return p;
}
}   // namespace ns_bnet_VCCS_Wallet_PurchaseRequest_scalar_deleting_dtor

// @f4 0x1426863c0
namespace ns_bnet_VCCS_Wallet_PurchaseResult_scalar_deleting_dtor {
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);
extern void operator_delete_void(void* apBlock);

struct ManagedHandle {
    void* pValue;
    void (*pRelease)(void*);

    ~ManagedHandle() {
        if (pRelease) {
            pRelease(pValue);
        }
        pValue = 0;
    }
};

struct ManagedBuffer {
    void* pFirst;
    void* pLast;
    void* pEnd;

    ~ManagedBuffer() {
        if (pFirst) {
            bnet_impl_detail_ToValue_ctor_helper_address(pFirst);
            pFirst = 0;
            pLast = 0;
            pEnd = 0;
        }
    }
};

struct ManagedResource {
    ManagedHandle kHandle;
    ManagedBuffer kBuffer;

    ~ManagedResource() {}

    void* bnet_VCCS_Wallet_PurchaseResult_scalar_deleting_dtor(uint32_t auiFlags);
};

void* ManagedResource::bnet_VCCS_Wallet_PurchaseResult_scalar_deleting_dtor(uint32_t auiFlags) {
    this->~ManagedResource();
    if (auiFlags & 1) {
        operator_delete_void(this);
    }
    return this;
}
}   // namespace ns_bnet_VCCS_Wallet_PurchaseResult_scalar_deleting_dtor

// @f4 0x142686730
namespace ns_bnet_VCCS_Wallet_FillBody {
void bnet_impl_JsonBuilder_AddKeyValue_char(void*, const char*, void*);
void bnet_impl_JsonBuilder_AddKeyValue_bnet_VCCS_Price_Id(void*, const char*, int);

void bnet_VCCS_Wallet_FillBody(void* apArg1, int apArg2, void* apArg3)
{
    bnet_impl_JsonBuilder_AddKeyValue_bnet_VCCS_Price_Id(apArg1, "price_id", apArg2);
    bnet_impl_JsonBuilder_AddKeyValue_char(apArg1, "annotation", apArg3);
}
}   // namespace ns_bnet_VCCS_Wallet_FillBody
