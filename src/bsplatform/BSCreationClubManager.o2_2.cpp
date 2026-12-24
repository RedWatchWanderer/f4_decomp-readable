// Functions of bsplatform/BSCreationClubManager in the original source (src: PDB 1.10.155).
#define _VARIADIC_MAX 10
#include "f4_common.h"
#include <functional>
#include <utility>
#include "MemoryManager.h"
#include <chrono>
#include <new>
#include <memory>
#include <type_traits>
#include "BSTArray.h"

// @f4 0x1425c4010
namespace ns_BSPlatform_BSCreationClubManager_IsLoggedIn {
extern "C" bool BSPlatform_BSBNetAccountManager_IsLoggedIn(void* self, uint8_t flag);

struct BSPlatform_BSModsManager_IsLoggedIn_Struct {
    uint8_t* unk00;
    void* unk08;
};

extern "C" bool BSPlatform_BSCreationClubManager_IsLoggedIn(BSPlatform_BSModsManager_IsLoggedIn_Struct* self)
{
    uint8_t* p = self->unk00;
    if (p != nullptr && p[0xA] != 0) {
        void* q = self->unk08;
        if (q != nullptr && BSPlatform_BSBNetAccountManager_IsLoggedIn(q, 1)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSPlatform_BSCreationClubManager_IsLoggedIn

// @f4 0x1425c4160
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSCreationClubManager_GetCreationAsync {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* BSPlatform_BSAsyncRequestBase_vftable[];
extern void* BSPlatform_BSAsyncRequest_vftable_8[];
}
extern bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void* acctMgr, bool flag);
extern void BSPlatform_BSCreationClubManager_OnGetCreation();
extern void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool aligned);
extern void bnet_AsyncOperationProxy_ctor_bnet_AsyncOperationProxy(void* dstOp, void* srcOp);
extern void BSFixedString_ctor_void(void* str);
extern bool BSPlatform_BSBethesdaPlatform_AddRequest(void* platform, uint64_t reqId, void* req);
extern void BSPlatform_BSBNetLogger_SubmitRequestForLogging(uint64_t reqId, const char* name);
extern void bnet_impl_Observer_Release(void* op);

namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };
class BSCreation;

typedef std::function<void(BNetResult, uint64_t, const BSCreation&)> Fn_1425c4160;

struct AsyncOp {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp() {}
    AsyncOp(const AsyncOp& o) { bnet_AsyncOperationProxy_ctor_bnet_AsyncOperationProxy(this, (void*)&o); }
    ~AsyncOp() { bnet_impl_Observer_Release(this); }
};

struct CallbackSub {
    uint64_t m00;
    uint8_t m08;
    CallbackSub() : m00(0), m08(0) {}
};

struct BaseCallback {
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    void* m18;
    void (*m20)(void*);
    void* m28;
    int32_t m30;
    int32_t m34;
    uint64_t pad38;
    CallbackSub s1;
    uint8_t pad48[0x200];
    CallbackSub s2;
    uint8_t pad258[0x1f8];

    BaseCallback()
        : m08((uint64_t)-1), m10(0), m18(0), m20(0), m28(0), m30(-1), m34(-1), s1(), s2() {}
    virtual ~BaseCallback() { }
};

struct MidCallback : public BaseCallback {
    virtual ~MidCallback() {
        if (m20) {
            m20(m18);
        }
        m18 = 0;
    }
};

struct CallbackBind : public MidCallback {
    void* pObj;
    void (*pHandler)();
    CallbackBind(void* obj, void (*handler)()) : MidCallback() {
        pObj = obj;
        pHandler = handler;
    }
};

struct BSFixedString {
    const char* pData;
    BSFixedString() { BSFixedString_ctor_void(this); }
};

struct BSAsyncRequestBase {
    void* vtbl;
    AsyncOp kOp;
    int64_t iTimestamp;
    BSFixedString kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase(const AsyncOp& arOp)
        : vtbl(BSPlatform_BSAsyncRequestBase_vftable), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase() {}
};

struct BSAsyncRequest : public BSAsyncRequestBase {
    Fn_1425c4160 kCallback;
    __forceinline void* operator new(size_t sz) {
        if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sz, 0, false);
    }
    void operator delete(void* p);
    Fn_1425c4160&& SetVtbl(Fn_1425c4160&& arCb) { vtbl = BSPlatform_BSAsyncRequest_vftable_8; return std::move(arCb); }
    BSAsyncRequest(const AsyncOp& arOp, Fn_1425c4160&& arCb)
        : BSAsyncRequestBase(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform { uint8_t pad00[0x0a]; uint8_t bInitialized; };

}

typedef BSPlatform::CallbackBind CallbackBind_t;
typedef BSPlatform::Fn_1425c4160 Fn_t;
extern BSPlatform::AsyncOp bnet_Ugc_GetDetailedContent(void* sess, const char* apId, const BSPlatform::BaseCallback& cb);

namespace BSPlatform {

struct AccountMgr { uint8_t pad00[0x10]; void* pSession; void* GetSession() const { return pSession; } };
struct BSCreationClubManager {
    Platform* pPlatform;
    AccountMgr* pAccountMgr;
    uint64_t GetCreationAsync(const char* apId, Fn_t aCallback);
};

uint64_t BSCreationClubManager::GetCreationAsync(const char* apId, Fn_t aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pPlatform && pPlatform->bInitialized && pAccountMgr && BSPlatform_BSBNetAccountManager_IsLoggedIn(pAccountMgr, true) && apId && *apId) {
        AsyncOp op = bnet_Ugc_GetDetailedContent(pAccountMgr->GetSession(), apId, CallbackBind_t(this, (void(*)())BSPlatform_BSCreationClubManager_OnGetCreation));
        uiReqId = op.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest* pReq = new BSAsyncRequest(op, std::move(aCallback));
            BSPlatform_BSBethesdaPlatform_AddRequest(pPlatform, uiReqId, pReq);
            BSPlatform_BSBNetLogger_SubmitRequestForLogging(uiReqId, "bnet::Ugc::GetDetailedContent");
        }
    }
    return uiReqId;
}

}
}   // namespace ns_BSPlatform_BSCreationClubManager_GetCreationAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425c43d0
namespace ns_BSPlatform_BSCreationClubManager_PurchaseCreation {
extern unsigned char std_Func_impl_vftable_170[];

bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void*, bool);
__int64 BSPlatform_BSCreationClubManager_PurchaseCreationAsync(__int64, __int64, __int64);
void BSPlatform_BSBethesdaPlatform_FlushRequest(__int64, __int64);

int BSPlatform_BSCreationClubManager_PurchaseCreation(__int64 a0, __int64 a1)
{
    __int64 lframe[4];
    __int64 parent;
    __int64 acct;
    __int64 request;
    int eresult;

    try
    {
        eresult = 4;
        parent = *(__int64*)a0;
        if (parent != 0)
        {
            if (*(unsigned char*)(parent + 0xa) != 0)
            {
                acct = *(__int64*)(a0 + 8);
                if (acct != 0)
                {
                    if (BSPlatform_BSBNetAccountManager_IsLoggedIn((const void*)acct, true))
                    {
                        lframe[0] = (__int64)std_Func_impl_vftable_170;
                        lframe[1] = (__int64)&eresult;
                        lframe[3] = (__int64)&lframe[0];
                        request = BSPlatform_BSCreationClubManager_PurchaseCreationAsync(a0, a1, (__int64)&lframe[0]);
                        if (request != -1)
                        {
                            BSPlatform_BSBethesdaPlatform_FlushRequest(*(__int64*)a0, request);
                            return eresult;
                        }
                        return 2;
                    }
                }
            }
        }
        return 7;
    }
    catch (...)
    {
        throw;
    }
}
}   // namespace ns_BSPlatform_BSCreationClubManager_PurchaseCreation

// @f4 0x1425c4480
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSCreationClubManager_PurchaseCreationAsync {
// src: PC_PDB_2019 0x1425c4480
#define _VARIADIC_MAX 10

class BSFixedString {
public:
  BSFixedString();
  ~BSFixedString();
  void* pData;
};

namespace bnet_std {
struct void_t {};
}

namespace bnet {

enum BNetError : unsigned long long { BNET_OK = 0 };

namespace _impl {

class AsyncOperation;

template <class T, class E>
class Observable {};

template <class T>
class Observer {
public:
  ~Observer() { Release(); }
  void Release();
};

}

template <size_t N>
class FixedString {
public:
  FixedString() : uiSize(0) { cData[0] = 0; }

  size_t uiSize;
  char cData[N];
};

class BaseCallback {
public:
  BaseCallback() : iHandle(-1), bFlag(false) {}
  virtual ~BaseCallback() {}

  long long iHandle;  // 0x08
  bool bFlag;         // 0x10
};

class HttpResponseInfo {
public:
  HttpResponseInfo() : pData(0), iStatus(-1), iCode(-1) {}

  void* pData;                 // 0x00
  int iStatus;                 // 0x08
  int iCode;                   // 0x0C
  void* pUnk10;                // 0x10
  FixedString<0x208> strUrl;   // 0x18
  FixedString<0x200> strBody;  // 0x228
};

template <class T>
class UniquePtr {
public:
  UniquePtr() : pPtr(0), pDeleter(0) {}
  ~UniquePtr() {
    if (pDeleter)
      pDeleter(pPtr);
    pPtr = 0;
  }

  T* pPtr;
  void (*pDeleter)(T*);
};

template <class T, class R>
class Callback : public BaseCallback {
public:
  typedef T Result;

  virtual ~Callback() {}

  T result;  // 0x18
  R info;
};

template <class R>
class Callback<bnet_std::void_t, R> : public BaseCallback {
public:
  typedef bnet_std::void_t Result;

  virtual ~Callback() {}

  R info;  // 0x18
};

namespace VCCS {
namespace Wallet {
class PurchaseResult;
}
}

template <class T>
struct ArrayView {
  ArrayView(const T* apData, size_t auiSize) : pData(apData), uiSize(auiSize) {}

  const T* pData;
  size_t uiSize;
};

template <class TCallback, class T>
class CallbackBind : public TCallback {
public:
  typedef void (T::*Function)(uint64_t, typename TCallback::Result&&, BNetError, const HttpResponseInfo&);

  CallbackBind(T* apObject, Function apFunction) : pObject(apObject), pFunction(apFunction) {}
  virtual void Call();

  T* pObject;
  Function pFunction;
};

}

class AsyncProxy_bnet_AsyncOperationProxy_ctor_bnet_AsyncOperationProxy
    : public bnet::_impl::Observer<bnet::_impl::Observable<bnet::_impl::AsyncOperation, bnet::BNetError> > {
public:
  AsyncProxy_bnet_AsyncOperationProxy_ctor_bnet_AsyncOperationProxy(const AsyncProxy_bnet_AsyncOperationProxy_ctor_bnet_AsyncOperationProxy& aOther);

  char pad00[0x18];
  uint64_t uiId;
};

AsyncProxy_bnet_AsyncOperationProxy_ctor_bnet_AsyncOperationProxy bnet_VCCS_Wallet_UgcPurchase(void* apAccount, uint32_t auiPrice, bnet::ArrayView<const char*> aCurrencies,
                                       bnet::BaseCallback& aCallback);
const char* BSPlatform_GetProductName();

namespace BSPlatform {

enum BNetResult { BNETRESULT_OK = 0 };

class BSAsyncRequestBase {
public:
  BSAsyncRequestBase(const AsyncProxy_bnet_AsyncOperationProxy_ctor_bnet_AsyncOperationProxy& aOperation) : operation(aOperation), iTimeSent(0), uiUnk38(0) {
    iTimeSent = std::chrono::duration_cast<std::chrono::milliseconds>(
                    std::chrono::system_clock::now().time_since_epoch())
                    .count();
  }
  virtual ~BSAsyncRequestBase();

  static __forceinline void* operator new(size_t aSize) {
    return MemoryManager::Instance().Allocate(aSize, 0, false);
  }
  static void operator delete(void* apMemory);

  AsyncProxy_bnet_AsyncOperationProxy_ctor_bnet_AsyncOperationProxy operation;  // 0x08
  long long iTimeSent;      // 0x28
  BSFixedString strName;    // 0x30
  uint32_t uiUnk38;         // 0x38
};

template <class T>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
  BSAsyncRequest(const AsyncProxy_bnet_AsyncOperationProxy_ctor_bnet_AsyncOperationProxy& aOperation, T&& aCallback)
      : BSAsyncRequestBase(aOperation), callback(std::move(aCallback)) {}
  virtual ~BSAsyncRequest() {}

  T callback;  // 0x40
};

class BSBethesdaPlatform {
public:
  char pad00[0xa];
  bool bInitialized;  // 0x0A

private:
  friend class BSCreationClubManager;
  bool AddRequest(uint64_t auiId, BSAsyncRequestBase* apRequest);
};

class BSBNetLogger {
public:
  static void SubmitRequestForLogging(uint64_t auiId, const char* apName);
};

class BSBNetAccountManager {
public:
  bool IsLoggedIn(bool abRefresh) const;
  void* GetAccount() const { return pAccount; }

  void* pUnk00;    // 0x00
  void* pUnk08;    // 0x08
  void* pAccount;  // 0x10
};

class BSCreation {
public:
  char pad00[0xf4];
  uint32_t uiPrice;  // 0xF4
};

class BSCreationClubManager {
public:
  typedef std::function<void(BNetResult, uint64_t)> PurchaseCallback;
  typedef bnet::UniquePtr<bnet::VCCS::Wallet::PurchaseResult> ResultPtr;

  uint64_t PurchaseCreationAsync(const BSCreation& arCreation, PurchaseCallback aCallback);

  BSBethesdaPlatform* pPlatform;         // 0x00
  BSBNetAccountManager* pAccountManager; // 0x08

private:
  void OnPurchaseCreation(uint64_t auiId, ResultPtr&& aResult, bnet::BNetError aeError,
                          const bnet::HttpResponseInfo& aResponse);
};

uint64_t BSCreationClubManager::PurchaseCreationAsync(const BSCreation& arCreation, PurchaseCallback aCallback) {
  uint64_t uiRequest = static_cast<uint64_t>(-1);
  if (pPlatform && pPlatform->bInitialized && pAccountManager && pAccountManager->IsLoggedIn(true) &&
      arCreation.uiPrice > 0) {
    const char* pCurrency = BSPlatform_GetProductName();
    AsyncProxy_bnet_AsyncOperationProxy_ctor_bnet_AsyncOperationProxy asyncProxy = bnet_VCCS_Wallet_UgcPurchase(
        pAccountManager->GetAccount(), arCreation.uiPrice, bnet::ArrayView<const char*>(&pCurrency, 1),
        bnet::CallbackBind<bnet::Callback<ResultPtr, bnet::HttpResponseInfo>, BSCreationClubManager>(
            this, &BSCreationClubManager::OnPurchaseCreation));
    uiRequest = asyncProxy.uiId;
    if (uiRequest != static_cast<uint64_t>(-1)) {
      pPlatform->AddRequest(uiRequest, new BSAsyncRequest<PurchaseCallback>(asyncProxy, std::move(aCallback)));
      BSBNetLogger::SubmitRequestForLogging(uiRequest, "bnet::VCCS::Wallet::Purchase");
    }
  }
  return uiRequest;
}

}
}   // namespace ns_BSPlatform_BSCreationClubManager_PurchaseCreationAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425c4820
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSCreationClubManager_GetWalletBalanceAsync {
// src: PC_PDB_2019 0x1425c4820
#define _VARIADIC_MAX 10

class BSFixedString {
public:
  BSFixedString();
  ~BSFixedString();
  void* pData;
};

namespace bnet_std {
struct void_t {};
}

namespace bnet {

enum BNetError : unsigned long long { BNET_OK = 0 };

namespace _impl {

class AsyncOperation;

template <class T, class E>
class Observable {};

template <class T>
class Observer {
public:
  ~Observer() { Release(); }
  void Release();
};

}

template <size_t N>
class FixedString {
public:
  FixedString() : uiSize(0) { cData[0] = 0; }

  size_t uiSize;
  char cData[N];
};

class BaseCallback {
public:
  BaseCallback() : iHandle(-1), bFlag(false) {}
  virtual ~BaseCallback() {}

  long long iHandle;  // 0x08
  bool bFlag;         // 0x10
};

class HttpResponseInfo {
public:
  HttpResponseInfo() : pData(0), iStatus(-1), iCode(-1) {}

  void* pData;                 // 0x00
  int iStatus;                 // 0x08
  int iCode;                   // 0x0C
  void* pUnk10;                // 0x10
  FixedString<0x208> strUrl;   // 0x18
  FixedString<0x200> strBody;  // 0x228
};

template <class T>
class UniquePtr {
public:
  UniquePtr() : pPtr(0), pDeleter(0) {}
  ~UniquePtr() {
    if (pDeleter)
      pDeleter(pPtr);
    pPtr = 0;
  }

  T* pPtr;
  void (*pDeleter)(T*);
};

template <class T, class R>
class Callback : public BaseCallback {
public:
  typedef T Result;

  virtual ~Callback() {}

  T result;  // 0x18
  R info;
};

namespace VCCS {
namespace Wallet {
class Balance;
}
}

template <class TCallback, class T>
class CallbackBind : public TCallback {
public:
  typedef void (T::*Function)(uint64_t, typename TCallback::Result&&, BNetError, const HttpResponseInfo&);

  CallbackBind(T* apObject, Function apFunction) : pObject(apObject), pFunction(apFunction) {}
  virtual void Call();

  T* pObject;
  Function pFunction;
};

}

class AsyncProxy_bnet_AsyncOperationProxy_ctor_bnet_AsyncOperationProxy
    : public bnet::_impl::Observer<bnet::_impl::Observable<bnet::_impl::AsyncOperation, bnet::BNetError> > {
public:
  AsyncProxy_bnet_AsyncOperationProxy_ctor_bnet_AsyncOperationProxy(const AsyncProxy_bnet_AsyncOperationProxy_ctor_bnet_AsyncOperationProxy& aOther);

  char pad00[0x18];
  uint64_t uiId;
};

AsyncProxy_bnet_AsyncOperationProxy_ctor_bnet_AsyncOperationProxy bnet_VCCS_Wallet_GetBalance(void* apAccount, const char* apCurrency, bnet::BaseCallback& aCallback);
const char* BSPlatform_GetVirtualCurrencyId();

namespace BSPlatform {

enum BNetResult { BNETRESULT_OK = 0 };

class BSAsyncRequestBase {
public:
  BSAsyncRequestBase(const AsyncProxy_bnet_AsyncOperationProxy_ctor_bnet_AsyncOperationProxy& aOperation) : operation(aOperation), iTimeSent(0), uiUnk38(0) {
    iTimeSent = std::chrono::duration_cast<std::chrono::milliseconds>(
                    std::chrono::system_clock::now().time_since_epoch())
                    .count();
  }
  virtual ~BSAsyncRequestBase();

  static __forceinline void* operator new(size_t aSize) {
    return MemoryManager::Instance().Allocate(aSize, 0, false);
  }
  static void operator delete(void* apMemory);

  AsyncProxy_bnet_AsyncOperationProxy_ctor_bnet_AsyncOperationProxy operation;  // 0x08
  long long iTimeSent;      // 0x28
  BSFixedString strName;    // 0x30
  uint32_t uiUnk38;         // 0x38
};

template <class T>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
  BSAsyncRequest(const AsyncProxy_bnet_AsyncOperationProxy_ctor_bnet_AsyncOperationProxy& aOperation, T&& aCallback)
      : BSAsyncRequestBase(aOperation), callback(std::move(aCallback)) {}
  virtual ~BSAsyncRequest() {}

  T callback;  // 0x40
};

class BSBethesdaPlatform {
public:
  char pad00[0xa];
  bool bInitialized;  // 0x0A

private:
  friend class BSCreationClubManager;
  bool AddRequest(uint64_t auiId, BSAsyncRequestBase* apRequest);
};

class BSBNetLogger {
public:
  static void SubmitRequestForLogging(uint64_t auiId, const char* apName);
};

class BSBNetAccountManager {
public:
  bool IsLoggedIn(bool abRefresh) const;
  void* GetAccount() const { return pAccount; }

  void* pUnk00;    // 0x00
  void* pUnk08;    // 0x08
  void* pAccount;  // 0x10
};

class BSCreationClubManager {
public:
  typedef std::function<void(BNetResult, uint64_t, int)> BalanceCallback;
  typedef bnet::UniquePtr<bnet::VCCS::Wallet::Balance> BalancePtr;

  uint64_t GetWalletBalanceAsync(BalanceCallback aCallback);

  BSBethesdaPlatform* pPlatform;         // 0x00
  BSBNetAccountManager* pAccountManager; // 0x08

private:
  void OnGetWalletBalance(uint64_t auiId, BalancePtr&& aResult, bnet::BNetError aeError,
                          const bnet::HttpResponseInfo& aResponse);
};

uint64_t BSCreationClubManager::GetWalletBalanceAsync(BalanceCallback aCallback) {
  uint64_t uiRequest = static_cast<uint64_t>(-1);
  if (pPlatform && pPlatform->bInitialized && pAccountManager && pAccountManager->IsLoggedIn(true)) {
    AsyncProxy_bnet_AsyncOperationProxy_ctor_bnet_AsyncOperationProxy asyncProxy = bnet_VCCS_Wallet_GetBalance(
        pAccountManager->GetAccount(), BSPlatform_GetVirtualCurrencyId(),
        bnet::CallbackBind<bnet::Callback<BalancePtr, bnet::HttpResponseInfo>, BSCreationClubManager>(
            this, &BSCreationClubManager::OnGetWalletBalance));
    uiRequest = asyncProxy.uiId;
    if (uiRequest != static_cast<uint64_t>(-1)) {
      pPlatform->AddRequest(uiRequest, new BSAsyncRequest<BalanceCallback>(asyncProxy, std::move(aCallback)));
      BSBNetLogger::SubmitRequestForLogging(uiRequest, "bnet::VCCS::Wallet::GetBalance");
    }
  }
  return uiRequest;
}

}
}   // namespace ns_BSPlatform_BSCreationClubManager_GetWalletBalanceAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425c4a80
namespace ns_BSPlatform_BSCreationClubManager_RefreshBNetEntitlements {
// src: PC_PDB_2019 0x1425c4a80

namespace BSPlatform {
enum BNetResult { BNetResult_Success = 0, BNetResult_Error = 1, BNetResult_Cancelled = 2, BNetResult_Failed = 7 };
struct BSBethesdaPlatform;
struct BSBNetAccountManager;
struct BSCreationClubManager;
}

extern "C" const void* const std_Func_impl_vftable_172;
extern "C" bool BSPlatform_BSBNetAccountManager_IsLoggedIn(void* accountManager, bool b) throw(...);
extern "C" unsigned long long BSPlatform_BSCreationClubManager_RefreshBNetEntitlementsAsync(void* pThis, void* fn) throw(...);
extern "C" BSPlatform::BNetResult BSPlatform_BSBethesdaPlatform_FlushRequest(void* pThis, unsigned long long request) throw(...);

namespace BSPlatform {

struct BSCreationClubManager
{
    void* pParent;
    BSBNetAccountManager* pAccountManager;
    char pad[0x20];
    BNetResult RefreshBNetEntitlements() throw(...);
};

// std::function's inline _Func_impl frame for a one-pointer callable.
struct FuncFrame
{
    void* vptr;   // _Func_impl vftable
    void* arg;    // captured &eresult
    char  pad[0x8];
    void* self;   // _Ptr back-pointer
};

BNetResult BSCreationClubManager::RefreshBNetEntitlements() throw(...)
{
    BNetResult eresult = (BNetResult)4;
    try
    {
        if (pParent && *(char*)((char*)pParent + 0xa) && pAccountManager && BSPlatform_BSBNetAccountManager_IsLoggedIn(pAccountManager, true))
        {
            FuncFrame frame;
            frame.vptr = (void*)&std_Func_impl_vftable_172;
            frame.arg = &eresult;
            frame.self = &frame;
            unsigned long long req = BSPlatform_BSCreationClubManager_RefreshBNetEntitlementsAsync(this, &frame);
            if (req != (unsigned long long)-1)
            {
                BSPlatform_BSBethesdaPlatform_FlushRequest(pParent, req);
                return eresult;
            }
            return BNetResult_Cancelled;
        }
    }
    catch (...)
    {
    }
    return BNetResult_Failed;
}
} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSCreationClubManager_RefreshBNetEntitlements

// @f4 0x1425c4b20
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSCreationClubManager_RefreshBNetEntitlementsAsync {
// src: PC_PDB_2019 0x1425c4b20
#define _VARIADIC_MAX 10

class BSFixedString {
public:
  BSFixedString();
  ~BSFixedString();
  void* pData;
};

namespace bnet_std {
struct void_t {};
}

namespace bnet {

enum BNetError : unsigned long long { BNET_OK = 0 };

namespace _impl {

class AsyncOperation;

template <class T, class E>
class Observable {};

template <class T>
class Observer {
public:
  ~Observer() { Release(); }
  void Release();
};

}

template <size_t N>
class FixedString {
public:
  FixedString() : uiSize(0) { cData[0] = 0; }

  size_t uiSize;
  char cData[N];
};

class BaseCallback {
public:
  BaseCallback() : iHandle(-1), bFlag(false) {}
  virtual ~BaseCallback() {}

  long long iHandle;  // 0x08
  bool bFlag;         // 0x10
};

class HttpResponseInfo {
public:
  HttpResponseInfo() : pData(0), iStatus(-1), iCode(-1) {}

  void* pData;                 // 0x00
  int iStatus;                 // 0x08
  int iCode;                   // 0x0C
  void* pUnk10;                // 0x10
  FixedString<0x208> strUrl;   // 0x18
  FixedString<0x200> strBody;  // 0x228
};

template <class T>
class UniquePtr {
public:
  UniquePtr() : pPtr(0), pDeleter(0) {}
  ~UniquePtr() {
    if (pDeleter)
      pDeleter(pPtr);
    pPtr = 0;
  }

  T* pPtr;
  void (*pDeleter)(T*);
};

template <class T, class R>
class Callback : public BaseCallback {
public:
  typedef T Result;

  virtual ~Callback() {}

  T result;  // 0x18
  R info;
};

template <class R>
class Callback<bnet_std::void_t, R> : public BaseCallback {
public:
  typedef bnet_std::void_t Result;

  virtual ~Callback() {}

  R info;  // 0x18
};

template <class T>
struct ArrayView {
  ArrayView(const T* apData, size_t auiSize) : pData(apData), uiSize(auiSize) {}

  const T* pData;
  size_t uiSize;
};

template <class TCallback, class T>
class CallbackBind : public TCallback {
public:
  typedef void (T::*Function)(uint64_t, typename TCallback::Result&&, BNetError, const HttpResponseInfo&);

  CallbackBind(T* apObject, Function apFunction) : pObject(apObject), pFunction(apFunction) {}
  virtual void Call();

  T* pObject;
  Function pFunction;
};

}

class AsyncProxy_bnet_AsyncOperationProxy_ctor_bnet_AsyncOperationProxy
    : public bnet::_impl::Observer<bnet::_impl::Observable<bnet::_impl::AsyncOperation, bnet::BNetError> > {
public:
  AsyncProxy_bnet_AsyncOperationProxy_ctor_bnet_AsyncOperationProxy(const AsyncProxy_bnet_AsyncOperationProxy_ctor_bnet_AsyncOperationProxy& aOther);

  char pad00[0x18];
  uint64_t uiId;
};

AsyncProxy_bnet_AsyncOperationProxy_ctor_bnet_AsyncOperationProxy bnet_Ugc_RefreshEntitlement(void* apAccount, bnet::ArrayView<const char*> aCurrencies, bnet::BaseCallback& aCallback);
const char* BSPlatform_GetProductName();

namespace BSPlatform {

enum BNetResult { BNETRESULT_OK = 0 };

class BSAsyncRequestBase {
public:
  BSAsyncRequestBase(const AsyncProxy_bnet_AsyncOperationProxy_ctor_bnet_AsyncOperationProxy& aOperation) : operation(aOperation), iTimeSent(0), uiUnk38(0) {
    iTimeSent = std::chrono::duration_cast<std::chrono::milliseconds>(
                    std::chrono::system_clock::now().time_since_epoch())
                    .count();
  }
  virtual ~BSAsyncRequestBase();

  static __forceinline void* operator new(size_t aSize) {
    return MemoryManager::Instance().Allocate(aSize, 0, false);
  }
  static void operator delete(void* apMemory);

  AsyncProxy_bnet_AsyncOperationProxy_ctor_bnet_AsyncOperationProxy operation;  // 0x08
  long long iTimeSent;      // 0x28
  BSFixedString strName;    // 0x30
  uint32_t uiUnk38;         // 0x38
};

template <class T>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
  BSAsyncRequest(const AsyncProxy_bnet_AsyncOperationProxy_ctor_bnet_AsyncOperationProxy& aOperation, T&& aCallback)
      : BSAsyncRequestBase(aOperation), callback(std::move(aCallback)) {}
  virtual ~BSAsyncRequest() {}

  T callback;  // 0x40
};

class BSBethesdaPlatform {
public:
  char pad00[0xa];
  bool bInitialized;  // 0x0A

private:
  friend class BSCreationClubManager;
  bool AddRequest(uint64_t auiId, BSAsyncRequestBase* apRequest);
};

class BSBNetLogger {
public:
  static void SubmitRequestForLogging(uint64_t auiId, const char* apName);
};

class BSBNetAccountManager {
public:
  bool IsLoggedIn(bool abRefresh) const;
  void* GetAccount() const { return pAccount; }

  void* pUnk00;    // 0x00
  void* pUnk08;    // 0x08
  void* pAccount;  // 0x10
};

class BSCreationClubManager {
public:
  typedef std::function<void(BNetResult, uint64_t)> RefreshCallback;

  uint64_t RefreshBNetEntitlementsAsync(RefreshCallback aCallback);

  BSBethesdaPlatform* pPlatform;         // 0x00
  BSBNetAccountManager* pAccountManager; // 0x08

private:
  void OnRefreshBNetEntitlements(uint64_t auiId, bnet_std::void_t&& aResult, bnet::BNetError aeError,
                                 const bnet::HttpResponseInfo& aResponse);
};

uint64_t BSCreationClubManager::RefreshBNetEntitlementsAsync(RefreshCallback aCallback) {
  uint64_t uiRequest = static_cast<uint64_t>(-1);
  if (pPlatform && pPlatform->bInitialized && pAccountManager && pAccountManager->IsLoggedIn(true)) {
    const char* pCurrency = BSPlatform_GetProductName();
    AsyncProxy_bnet_AsyncOperationProxy_ctor_bnet_AsyncOperationProxy asyncProxy = bnet_Ugc_RefreshEntitlement(
        pAccountManager->GetAccount(), bnet::ArrayView<const char*>(&pCurrency, 1),
        bnet::CallbackBind<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, BSCreationClubManager>(
            this, &BSCreationClubManager::OnRefreshBNetEntitlements));
    uiRequest = asyncProxy.uiId;
    if (uiRequest != static_cast<uint64_t>(-1)) {
      pPlatform->AddRequest(uiRequest, new BSAsyncRequest<RefreshCallback>(asyncProxy, std::move(aCallback)));
      BSBNetLogger::SubmitRequestForLogging(uiRequest, "bnet::Ugc::RefreshEntitlement");
    }
  }
  return uiRequest;
}

}
}   // namespace ns_BSPlatform_BSCreationClubManager_RefreshBNetEntitlementsAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425c4d70
namespace ns_BSPlatform_BSCreationClubManager_RefreshSteamEntitlements_void {
// src: PC_PDB_2019 0x1425c4d70

namespace BSPlatform {
enum BNetResult { BNetResult_Success = 0, BNetResult_Error = 1, BNetResult_Cancelled = 2, BNetResult_Failed = 7 };
struct BSBethesdaPlatform;
struct BSBNetAccountManager;
struct BSCreationClubManager;
}

extern "C" const void* const std_Func_impl_vftable_173;
extern "C" bool BSPlatform_BSBNetAccountManager_IsLoggedIn(void* accountManager, bool b) throw(...);
extern "C" unsigned long long BSPlatform_BSCreationClubManager_RefreshSteamEntitlementsAsync_function_void_BSPlatform_BNetResult_u_int64(void* pThis, void* fn) throw(...);
extern "C" BSPlatform::BNetResult BSPlatform_BSBethesdaPlatform_FlushRequest(void* pThis, unsigned long long request) throw(...);

namespace BSPlatform {

struct BSCreationClubManager
{
    void* pParent;
    BSBNetAccountManager* pAccountManager;
    char pad[0x20];
    BNetResult RefreshSteamEntitlements() throw(...);
};

// std::function's inline _Func_impl frame for a one-pointer callable.
struct FuncFrame
{
    void* vptr;   // _Func_impl vftable
    void* arg;    // captured &eresult
    char  pad[0x8];
    void* self;   // _Ptr back-pointer
};

BNetResult BSCreationClubManager::RefreshSteamEntitlements() throw(...)
{
    BNetResult eresult = (BNetResult)4;
    try
    {
        if (pParent && *(char*)((char*)pParent + 0xa) && pAccountManager && BSPlatform_BSBNetAccountManager_IsLoggedIn(pAccountManager, true))
        {
            FuncFrame frame;
            frame.vptr = (void*)&std_Func_impl_vftable_173;
            frame.arg = &eresult;
            frame.self = &frame;
            unsigned long long req = BSPlatform_BSCreationClubManager_RefreshSteamEntitlementsAsync_function_void_BSPlatform_BNetResult_u_int64(this, &frame);
            if (req != (unsigned long long)-1)
            {
                BSPlatform_BSBethesdaPlatform_FlushRequest(pParent, req);
                return eresult;
            }
            return BNetResult_Cancelled;
        }
    }
    catch (...)
    {
    }
    return BNetResult_Failed;
}
} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSCreationClubManager_RefreshSteamEntitlements_void

// @f4 0x1425c4e10
namespace ns_BSPlatform_BSCreationClubManager_RefreshSteamEntitlementsAsync_function_void_BSPlatform_BNetResult_u_int64 {
// src: reasoned name for the platform utility's ticket query
class BSSystemUtility
{
public:
    static BSSystemUtility& QInstance();

    virtual ~BSSystemUtility();
    virtual void GetSteamAppTicket(uint8_t** ticket, uint64_t* ticketSize) = 0;
};

namespace BSPlatform
{
    // src: PC_PDB_2019 callback signature
    enum BNetResult : int;

    // src: PC_PDB_2019 class and virtual destructor
    class BSBethesdaPlatform
    {
    public:
        virtual ~BSBethesdaPlatform();

        // src: reasoned names for the leading platform state fields
        bool initialized;
        bool shuttingDown;
        bool steamEntitlementsEnabled;
    };

    // src: PC_PDB_2019 0x1425b28d0
    class BSBNetAccountManager
    {
    public:
        bool IsLoggedIn(bool requireOnline) const;
    };

    // src: PC_PDB_2019 manager layout and overload signatures
    class BSCreationClubManager
    {
    public:
        typedef std::function<void(BNetResult, uint64_t)> EntitlementsCallback;

        uint64_t RefreshSteamEntitlementsAsync(EntitlementsCallback aCallback);

    private:
        BSBethesdaPlatform* pParent;
        BSBNetAccountManager* pAccountManager;
    };

    uint64_t BSPlatform_BSCreationClubManager_RefreshSteamEntitlementsAsync_u_char_u_int64_function_void_BSPlatform_BNetResult_u_int64(BSCreationClubManager* manager, uint8_t* pappTicket,
                           uint64_t uiappTicketSize, BSCreationClubManager::EntitlementsCallback* aCallback);

    // src: PC_PDB_2019 0x1425c4e10
    uint64_t BSCreationClubManager::RefreshSteamEntitlementsAsync(const EntitlementsCallback aCallback)
    {
        // src: reasoned name for the asynchronous request identifier
        uint64_t requestId = UINT64_MAX;
        if (pParent && pParent->steamEntitlementsEnabled && pAccountManager &&
            pAccountManager->IsLoggedIn(true))
        {
            uint8_t* pappTicket = nullptr;
            uint64_t uiappTicketSize = 0;
            BSSystemUtility::QInstance().GetSteamAppTicket(&pappTicket, &uiappTicketSize);
            if (pappTicket && *pappTicket)
            {
                // The overload takes ownership of the callback constructed in its argument storage.
                std::aligned_storage<sizeof(EntitlementsCallback),
                                     __alignof(EntitlementsCallback)>::type callbackStorage;
                std::allocator<EntitlementsCallback>().construct(
                    reinterpret_cast<EntitlementsCallback*>(&callbackStorage), aCallback);
                requestId = BSPlatform_BSCreationClubManager_RefreshSteamEntitlementsAsync_u_char_u_int64_function_void_BSPlatform_BNetResult_u_int64(this, pappTicket, uiappTicketSize,
                                           reinterpret_cast<EntitlementsCallback*>(&callbackStorage));
            }
        }

        return requestId;
    }
}
}   // namespace ns_BSPlatform_BSCreationClubManager_RefreshSteamEntitlementsAsync_function_void_BSPlatform_BNetResult_u_int64

// @f4 0x1425c4f40
namespace ns_BSPlatform_BSCreationClubManager_RefreshSteamEntitlements_u_char_u_int64 {
extern void* std_Func_impl_vftable_174;

namespace BSPlatform
{
enum BNetResult
{
    kSuccess = 0,
    kError = 2,
    kDefault = 4,
    kNotLoggedIn = 7
};

class BSBethesdaPlatform
{
public:
    uint64_t unk00;
    uint16_t unk08;
    bool bInitialized;

private:
    BNetResult FlushRequest(uint64_t auiRequestID);

    friend class BSCreationClubManager;
};

class BSBNetAccountManager
{
public:
    bool IsLoggedIn(bool abCheck) const;
};

struct EntitlementCapture
{
    BNetResult* pResult;
};

struct CallbackBase
{
    void* pVtable;
    BNetResult* pResult;
    uint64_t unk10;
    CallbackBase* pImpl;

    CallbackBase() : pImpl(0) {}
    ~CallbackBase();
    static CallbackBase* AllocateLarge(size_t aSize);
};

struct EntitlementCallback : public CallbackBase
{
    template <class Fn>
    EntitlementCallback(const Fn& arCapture)
    {
        if (sizeof(Fn) <= 16)
        {
            pVtable = &std_Func_impl_vftable_174;
            pResult = arCapture.pResult;
            pImpl = this;
        }
        else
        {
            pImpl = AllocateLarge(sizeof(Fn));
        }
    }

    EntitlementCallback(const EntitlementCallback&);
};

class BSCreationClubManager
{
public:
    BSBethesdaPlatform* pParent;
    BSBNetAccountManager* pAccountManager;

    BNetResult RefreshSteamEntitlements(unsigned char* apAppTicket, unsigned __int64 auiTicketSize);
};
}

uint64_t BSPlatform_BSCreationClubManager_RefreshSteamEntitlementsAsync_u_char_u_int64_function_void_BSPlatform_BNetResult_u_int64(
    BSPlatform::BSCreationClubManager* apManager,
    unsigned char* apAppTicket,
    uint64_t auiTicketSize,
    BSPlatform::EntitlementCallback aCallback);

// src: PC_PDB_2019 0x1425c4f40
BSPlatform::BNetResult BSPlatform::BSCreationClubManager::RefreshSteamEntitlements(unsigned char* apAppTicket, unsigned __int64 auiTicketSize)
{
    BNetResult eresult = kDefault;
    if (!pParent || !pParent->bInitialized || !pAccountManager || !pAccountManager->IsLoggedIn(true))
    {
        return kNotLoggedIn;
    }

    EntitlementCapture capture = { &eresult };
    uint64_t uiRequest = BSPlatform_BSCreationClubManager_RefreshSteamEntitlementsAsync_u_char_u_int64_function_void_BSPlatform_BNetResult_u_int64(this, apAppTicket, auiTicketSize, capture);
    if (uiRequest != static_cast<uint64_t>(-1))
    {
        pParent->FlushRequest(uiRequest);
        return eresult;
    }
    return kError;
}
}   // namespace ns_BSPlatform_BSCreationClubManager_RefreshSteamEntitlements_u_char_u_int64

// @f4 0x1425c52e0
namespace ns_BSPlatform_BSCreationClubManager_RefreshPS4Entitlements {
extern "C" __declspec(dllimport) void BSPlatform_BSCreationClubManager_RefreshPS4Entitlements_data(void*, int);
extern uint8_t std_Func_impl_vftable_175[];
bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void*, bool);

struct Parent {
    uint8_t pad[0xa];
    uint8_t flag; // +0xa
};

struct Manager {
    Parent* pParent;       // +0x0
    void* pAccountManager; // +0x8
    uint8_t pad[0x20];     // +0x10
};

struct Callback {
    void* vftable;     // +0x0
    void* context;     // +0x8
    uint8_t pad[0x8];  // +0x10
    void* self;        // +0x18
};

int BSPlatform_BSCreationClubManager_RefreshPS4Entitlements(Manager* self)
{
    int eresult = 4;
    try {
        if (self->pParent && self->pParent->flag && self->pAccountManager && BSPlatform_BSBNetAccountManager_IsLoggedIn(self->pAccountManager, true)) {
            Callback cb;
            cb.vftable = std_Func_impl_vftable_175;
            cb.context = &eresult;
            cb.self = &cb.vftable;
            BSPlatform_BSCreationClubManager_RefreshPS4Entitlements_data(&cb, 0);
            return 2;
        }
    } catch (...) {
        throw;
    }
    return 7;
}
}   // namespace ns_BSPlatform_BSCreationClubManager_RefreshPS4Entitlements

// @f4 0x1425c5360
namespace ns_BSPlatform_BSCreationClubManager_RefreshPS4EntitlementsAsync {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020(bool flag);
};

struct Holder
{
    uint8_t unknown000[0x18];
    VirtualObject* object;
};

int64_t BSPlatform_BSCreationClubManager_RefreshPS4EntitlementsAsync(void* context, Holder* holder)
{
    VirtualObject* object = holder->object;
    if (object != NULL)
    {
        object->unknown020((void*)object != (void*)holder);
        holder->object = NULL;
    }
    object = holder->object;
    if (object != NULL)
    {
        object->unknown020((void*)object != (void*)holder);
        holder->object = NULL;
    }
    return -1;
}
}   // namespace ns_BSPlatform_BSCreationClubManager_RefreshPS4EntitlementsAsync

// @f4 0x1425c53c0
namespace ns_BSPlatform_BSCreationClubManager_RefreshXboxOneEntitlements {
extern "C" __declspec(dllimport) void BSPlatform_BSCreationClubManager_RefreshXboxOneEntitlements_data(void*, int);
extern uint8_t std_Func_impl_vftable_176[];
bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void*, bool);

struct Parent {
    uint8_t pad[0xa];
    uint8_t flag; // +0xa
};

struct Manager {
    Parent* pParent;       // +0x0
    void* pAccountManager; // +0x8
    uint8_t pad[0x20];     // +0x10
};

struct Callback {
    void* vftable;     // +0x0
    void* context;     // +0x8
    uint8_t pad[0x8];  // +0x10
    void* self;        // +0x18
};

int BSPlatform_BSCreationClubManager_RefreshXboxOneEntitlements(Manager* self)
{
    int eresult = 4;
    try {
        if (self->pParent && self->pParent->flag && self->pAccountManager && BSPlatform_BSBNetAccountManager_IsLoggedIn(self->pAccountManager, true)) {
            Callback cb;
            cb.vftable = std_Func_impl_vftable_176;
            cb.context = &eresult;
            cb.self = &cb.vftable;
            BSPlatform_BSCreationClubManager_RefreshXboxOneEntitlements_data(&cb, 0);
            return 2;
        }
    } catch (...) {
        throw;
    }
    return 7;
}
}   // namespace ns_BSPlatform_BSCreationClubManager_RefreshXboxOneEntitlements

// @f4 0x1425c5440
namespace ns_BSPlatform_BSCreationClubManager_RefreshXboxOneEntitlementsAsync {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020(bool flag);
};

struct Holder
{
    uint8_t unknown000[0x18];
    VirtualObject* object;
};

int64_t BSPlatform_BSCreationClubManager_RefreshXboxOneEntitlementsAsync(void* context, Holder* holder)
{
    VirtualObject* object = holder->object;
    if (object != NULL)
    {
        object->unknown020((void*)object != (void*)holder);
        holder->object = NULL;
    }
    object = holder->object;
    if (object != NULL)
    {
        object->unknown020((void*)object != (void*)holder);
        holder->object = NULL;
    }
    return -1;
}
}   // namespace ns_BSPlatform_BSCreationClubManager_RefreshXboxOneEntitlementsAsync

// @f4 0x1425c5b10
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSCreationClubManager_GetFeaturedCreationsListAsync {
#define _VARIADIC_MAX 10

extern "C" __declspec(dllimport) int64_t __stdcall _Xtime_get_ticks();

extern uint8_t MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t BSPlatform_BSAsyncRequestBase_vftable[];
extern uint8_t BSPlatform_BSAsyncRequest_vftable_9[];

void BSPlatform_BSCreationClubManager_OnGetFeaturedCreationsList();
bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void*, bool);
void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void bnet_AsyncOperationProxy_ctor_bnet_AsyncOperationProxy(void*, void*);
void BSFixedString_ctor_void(void*);
bool BSPlatform_BSBethesdaPlatform_AddRequest(void*, uint64_t, void*);
void BSPlatform_BSBNetLogger_SubmitRequestForLogging(uint64_t, const char*);
void bnet_impl_Observer_Release(void*);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
};

namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };
class BSCreation;
typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSCreation, BSTArrayHeapAllocator>&)> Fn_1425c4160;

struct AsyncOp {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp() {}
    AsyncOp(const AsyncOp& o) { bnet_AsyncOperationProxy_ctor_bnet_AsyncOperationProxy(this, (void*)&o); }
    ~AsyncOp() { bnet_impl_Observer_Release(this); }
};

struct CallbackSub {
    uint64_t m00;
    uint8_t m08;
    CallbackSub() : m00(0), m08(0) {}
};

struct BaseCallback {
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    void* m18;
    void (*m20)(void*);
    void* m28;
    int32_t m30;
    int32_t m34;
    uint64_t pad38;
    CallbackSub s1;
    uint8_t pad48[0x200];
    CallbackSub s2;
    uint8_t pad258[0x1f8];

    BaseCallback()
        : m08((uint64_t)-1), m10(0), m18(0), m20(0), m28(0), m30(-1), m34(-1), s1(), s2() {}
    virtual ~BaseCallback() { }
};

struct MidCallback : public BaseCallback {
    virtual ~MidCallback() {
        if (m20) {
            m20(m18);
        }
        m18 = 0;
    }
};

struct CallbackBind : public MidCallback {
    void* pObj;
    void (*pHandler)();
    CallbackBind(void* obj, void (*handler)()) : MidCallback() {
        pObj = obj;
        pHandler = handler;
    }
};

struct BSFixedString {
    const char* pData;
    BSFixedString() { BSFixedString_ctor_void(this); }
};

struct BSAsyncRequestBase {
    void* vtbl;
    AsyncOp kOp;
    int64_t iTimestamp;
    BSFixedString kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase(const AsyncOp& arOp)
        : vtbl(BSPlatform_BSAsyncRequestBase_vftable), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase() {}
};

struct BSAsyncRequest : public BSAsyncRequestBase {
    Fn_1425c4160 kCallback;
    __forceinline void* operator new(size_t sz) {
        if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, (int)sz, 0, 0);
    }
    void operator delete(void* p);
    Fn_1425c4160&& SetVtbl(Fn_1425c4160&& arCb) { vtbl = BSPlatform_BSAsyncRequest_vftable_9; return std::move(arCb); }
    BSAsyncRequest(const AsyncOp& arOp, Fn_1425c4160&& arCb)
        : BSAsyncRequestBase(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform { uint8_t pad00[0x0a]; uint8_t bInitialized; };

}

typedef BSPlatform::CallbackBind CallbackBind_t;
typedef BSPlatform::Fn_1425c4160 Fn_t;
extern BSPlatform::AsyncOp bnet_Ugc_ListFeaturedCreationClub_4(void* sess, const BSPlatform::BaseCallback& cb);

namespace BSPlatform {

struct AccountMgr { uint8_t pad00[0x10]; void* pSession; void* GetSession() const { return pSession; } };
struct BSCreationClubManager {
    Platform* pPlatform;
    AccountMgr* pAccountMgr;
    uint64_t GetFeaturedCreationsListAsync(Fn_t aCallback);
};

uint64_t BSCreationClubManager::GetFeaturedCreationsListAsync(Fn_t aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pPlatform && pPlatform->bInitialized && pAccountMgr && BSPlatform_BSBNetAccountManager_IsLoggedIn(pAccountMgr, true)) {
        AsyncOp op = bnet_Ugc_ListFeaturedCreationClub_4(pAccountMgr->GetSession(), CallbackBind_t(this, (void(*)())BSPlatform_BSCreationClubManager_OnGetFeaturedCreationsList));
        uiReqId = op.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest* pReq = new BSAsyncRequest(op, std::move(aCallback));
            BSPlatform_BSBethesdaPlatform_AddRequest(pPlatform, uiReqId, pReq);
            BSPlatform_BSBNetLogger_SubmitRequestForLogging(uiReqId, "bnet::Ugc::ListFeaturedCreationClub");
        }
    }
    return uiReqId;
}

}
}   // namespace ns_BSPlatform_BSCreationClubManager_GetFeaturedCreationsListAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425c6430
namespace ns_BSPlatform_BSCreationClubManager_GetCategoriesList {
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* std_Func_impl_vftable_180;

void MemoryManager_UpdateInitState(char* apBuffer, uint32_t* apInitState);

static inline void* AllocateGameMemory(uint64_t auiSize)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return reinterpret_cast<MemoryManager*>(&MemoryManager_Instance_cbuffer)->Allocate(auiSize, 0, false);
}

static inline void DeallocateGameMemory(void* apMemory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    reinterpret_cast<MemoryManager*>(&MemoryManager_Instance_cbuffer)->Deallocate(apMemory, false);
}

template <class T>
class DynamicMemoryManagementPol
{
};

template <class CharT, int Size, template <class> class MemPol>
class BSStringT
{
public:
    CharT* pData;
    uint16_t sLen;
    uint16_t sMaxLen;
    uint32_t pad0c;

    ~BSStringT()
    {
        if (pData)
        {
            DeallocateGameMemory(pData);
            pData = 0;
        }
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Release()
    {
        T* pData = static_cast<T*>(this->data);
        if (pData)
        {
            uint32_t uiCount = this->size;
            for (uint32_t i = 0; i < uiCount; ++i)
                pData[i].~T();
            this->Deallocate();
            this->size = 0;
        }
    }

    template <class U, class UAlloc>
    bool CopyTo(BSTArray<U, UAlloc>& arDest) const;
};

namespace BSPlatform
{
enum BNetResult
{
    kSuccess = 0,
    kError = 2,
    kDefault = 4,
    kNotInitialized = 6
};

class BSBethesdaPlatform
{
public:
    uint64_t unk00;
    uint16_t unk08;
    bool bInitialized;

private:
    BNetResult FlushRequest(uint64_t auiRequestID);

    friend class BSCreationClubManager;
};

class BSBNetAccountManager;

struct CategoriesCapture
{
    BNetResult& rResult;
    BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>& rCategoriesOut;

    CategoriesCapture(
        BNetResult& arResult,
        BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>& arCategoriesOut)
        : rResult(arResult)
        , rCategoriesOut(arCategoriesOut)
    {
    }
};

struct CategoriesCallbackImpl
{
    void* pVtable;
    CategoriesCapture capture;
    uint64_t unk18;

    CategoriesCallbackImpl(const CategoriesCapture& arCapture)
        : pVtable(&std_Func_impl_vftable_180)
        , capture(arCapture)
    {
    }
};

struct CallbackBase
{
    uint64_t space0;
    uint64_t space1;
    uint64_t space2;
    CategoriesCallbackImpl* pImpl;

    ~CallbackBase();

    static CategoriesCallbackImpl* AllocImpl(const CategoriesCapture& arCapture)
    {
        void* pMem = AllocateGameMemory(sizeof(CategoriesCallbackImpl));
        if (!pMem)
            std::_Xbad_alloc();
        return ::new (pMem) CategoriesCallbackImpl(arCapture);
    }

    void Reset(const CategoriesCapture& arCapture)
    {
        pImpl = AllocImpl(arCapture);
    }
};

struct CategoriesCallback : public CallbackBase
{
    CategoriesCallback(const CategoriesCapture& arCapture)
    {
        Reset(arCapture);
    }

    CategoriesCallback(const CategoriesCallback&);
};

class BSCreationClubManager
{
public:
    BSBethesdaPlatform* pParent;
    BSBNetAccountManager* pAccountManager;
    BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> CachedCategories;

    BNetResult GetCategoriesList(
        BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>& arCategoriesOut,
        bool abUseCacheIfAvailable);
};
}

uint64_t BSPlatform_BSCreationClubManager_GetCategoriesListAsync(
    BSPlatform::BSCreationClubManager* apManager,
    BSPlatform::CategoriesCallback aCallback);

// src: PC_PDB_2019 0x1425c6430
BSPlatform::BNetResult BSPlatform::BSCreationClubManager::GetCategoriesList(
    BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>& arCategoriesOut,
    bool abUseCacheIfAvailable)
{
    BNetResult eresult = kDefault;
    BSStringT<char, -1, DynamicMemoryManagementPol>* pData =
        static_cast<BSStringT<char, -1, DynamicMemoryManagementPol>*>(arCategoriesOut.data);
    BNetResult eReturn = kSuccess;
    if (pData)
    {
        uint32_t uiCount = arCategoriesOut.size;
        for (uint32_t i = 0; i < uiCount; ++i)
            pData[i].~BSStringT();
        arCategoriesOut.Deallocate();
        arCategoriesOut.size = 0;
    }

    if (pParent && pParent->bInitialized)
    {
        if (CachedCategories.size != 0 && abUseCacheIfAvailable)
        {
            CachedCategories.CopyTo(arCategoriesOut);
        }
        else
        {
            uint64_t uiRequest = BSPlatform_BSCreationClubManager_GetCategoriesListAsync(this, CategoriesCapture(eresult, arCategoriesOut));
            if (uiRequest != static_cast<uint64_t>(-1))
            {
                pParent->FlushRequest(uiRequest);
                eReturn = eresult;
            }
            else
            {
                eReturn = kError;
            }
        }
    }
    else
    {
        eReturn = kNotInitialized;
    }
    return eReturn;
}
}   // namespace ns_BSPlatform_BSCreationClubManager_GetCategoriesList

// @f4 0x1425c65c0
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSCreationClubManager_GetCategoriesListAsync {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* BSPlatform_BSAsyncRequestBase_vftable[];
extern void* BSPlatform_BSAsyncRequest_vftable_5[];
}
extern void BSPlatform_BSCreationClubManager_OnGetCategoriesList();
extern void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool aligned);
extern void bnet_AsyncOperationProxy_ctor_bnet_AsyncOperationProxy(void* dstOp, void* srcOp);
extern void BSFixedString_ctor_void(void* str);
extern bool BSPlatform_BSBethesdaPlatform_AddRequest(void* platform, uint64_t reqId, void* req);
extern void BSPlatform_BSBNetLogger_SubmitRequestForLogging(uint64_t reqId, const char* name);
extern void bnet_impl_Observer_Release(void* op);

class DynamicMemoryManagementPol;
template <class T, int N, class Alloc> class BSStringT;
class BSTArrayHeapAllocator;
template <class T, class Alloc> class BSTArray;

namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };
class BSUserContent;
class BSEntitlement;
struct BSExternalServerStatusInfo;

typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>&)> Fn_142582250;

struct AsyncOp {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp() {}
    AsyncOp(const AsyncOp& o) { bnet_AsyncOperationProxy_ctor_bnet_AsyncOperationProxy(this, (void*)&o); }
    ~AsyncOp() { bnet_impl_Observer_Release(this); }
};

struct CallbackSub {
    uint64_t m00;
    uint8_t m08;
    CallbackSub() : m00(0), m08(0) {}
};

struct BaseCallback {
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    void* m18;
    void (*m20)(void*);
    void* m28;
    int32_t m30;
    int32_t m34;
    uint64_t pad38;
    CallbackSub s1;
    uint8_t pad48[0x200];
    CallbackSub s2;
    uint8_t pad258[0x1f8];

    BaseCallback()
        : m08((uint64_t)-1), m10(0), m18(0), m20(0), m28(0), m30(-1), m34(-1), s1(), s2() {}
    virtual ~BaseCallback() { }
};

struct MidCallback : public BaseCallback {
    virtual ~MidCallback() {
        if (m20) {
            m20(m18);
        }
        m18 = 0;
    }
};

struct CallbackBind : public MidCallback {
    void* pObj;
    void (*pHandler)();
    CallbackBind(void* obj, void (*handler)()) : MidCallback() {
        pObj = obj;
        pHandler = handler;
    }
};

struct BSFixedString {
    const char* pData;
    BSFixedString() { BSFixedString_ctor_void(this); }
};

struct BSAsyncRequestBase {
    void* vtbl;
    AsyncOp kOp;
    int64_t iTimestamp;
    BSFixedString kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase(const AsyncOp& arOp)
        : vtbl(BSPlatform_BSAsyncRequestBase_vftable), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase() {}
};

struct BSAsyncRequest : public BSAsyncRequestBase {
    Fn_142582250 kCallback;
    __forceinline void* operator new(size_t sz) {
        if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sz, 0, false);
    }
    void operator delete(void* p);
    Fn_142582250&& SetVtbl(Fn_142582250&& arCb) { vtbl = BSPlatform_BSAsyncRequest_vftable_5; return std::move(arCb); }
    BSAsyncRequest(const AsyncOp& arOp, Fn_142582250&& arCb)
        : BSAsyncRequestBase(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform { uint8_t pad00[0x0a]; uint8_t bInitialized; };

}

typedef BSPlatform::CallbackBind CallbackBind_t;
typedef BSPlatform::Fn_142582250 Fn_t;
extern BSPlatform::AsyncOp bnet_Ugc_ListCreationClubCategories(const BSPlatform::BaseCallback& cb);

namespace BSPlatform {

struct AccountMgr { uint8_t pad00[0x10]; void* pSession; void* GetSession() const { return pSession; } };
struct BSModsManager {
    Platform* pPlatform;
    AccountMgr* pAccountMgr;
    uint64_t GetCategoriesListAsync(Fn_t aCallback);
};

uint64_t BSModsManager::GetCategoriesListAsync(Fn_t aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pPlatform && pPlatform->bInitialized) {
        AsyncOp op = bnet_Ugc_ListCreationClubCategories(CallbackBind_t(this, (void(*)())BSPlatform_BSCreationClubManager_OnGetCategoriesList));
        uiReqId = op.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest* pReq = new BSAsyncRequest(op, std::move(aCallback));
            BSPlatform_BSBethesdaPlatform_AddRequest(pPlatform, uiReqId, pReq);
            BSPlatform_BSBNetLogger_SubmitRequestForLogging(uiReqId, "bnet::Ugc::ListCreationClubCategories");
        }
    }
    return uiReqId;
}

}
}   // namespace ns_BSPlatform_BSCreationClubManager_GetCategoriesListAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425c6800
namespace ns_BSPlatform_BSCreationClubManager_GetCategoriesListCached {
extern unsigned int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];

class MemoryManager
{
public:
    void Deallocate(void* apMem, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* auiInitState);
    friend class DynamicMemoryManagementPol;
};

class DynamicMemoryManagementPol
{
public:
    void Free(void* apMem)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Deallocate(apMem, false);
    }
};

template <class CharT, int N, class Policy>
class BSStringT : public Policy
{
public:
    ~BSStringT()
    {
        if (pData)
        {
            Free(pData);
            pData = 0;
        }
    }

    CharT* pData;
    uint16_t sLen;
    uint16_t sMaxLen;
    uint32_t uiPad;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    __forceinline void Clear()
    {
        if (data)
        {
            if (size)
            {
                T* items = static_cast<T*>(data);
                uint64_t count = size;
                do
                {
                    items->~T();
                    ++items;
                } while (--count);
            }
            Deallocate();
            size = 0;
        }
    }

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arTarget) const;
};

namespace BSPlatform
{

enum BNetResult
{
    BNET_RESULT_OK = 0,
    BNET_RESULT_FAILED = 6
};

class BSBNetAccountManager;

class BSBethesdaPlatform
{
public:
    uint8_t unk00[0x0a];
    uint8_t bInitialized;
};

class BSCreationClubManager
{
public:
    BNetResult GetCategoriesListCached(BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>& arCategoriesOut) const;

private:
    BSBethesdaPlatform* pParent;
    BSBNetAccountManager* pAccountManager;
    BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> CachedCategories;
};

// src: PC_PDB_2019 0x1425c6800
BNetResult BSCreationClubManager::GetCategoriesListCached(BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>& arCategoriesOut) const
{
    arCategoriesOut.Clear();

    BNetResult eResult = BNET_RESULT_OK;
    if (!pParent || pParent->bInitialized == 0)
    {
        eResult = BNET_RESULT_FAILED;
    }
    else
    {
        CachedCategories.CopyTo(arCategoriesOut);
    }
    return eResult;
}

}
}   // namespace ns_BSPlatform_BSCreationClubManager_GetCategoriesListCached

// @f4 0x1425c7040
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSCreationClubManager_GetVccsCatalogItemEntitlementListAsync {
// src: PC_PDB_2019 0x1425c7040
#define _VARIADIC_MAX 10

class BSFixedString {
public:
  BSFixedString();
  ~BSFixedString();
  void* pData;
};

namespace bnet_std {
struct void_t {};
}

namespace bnet {

enum BNetError : unsigned long long { BNET_OK = 0 };

namespace _impl {

class AsyncOperation;

template <class T, class E>
class Observable {};

template <class T>
class Observer {
public:
  ~Observer() { Release(); }
  void Release();
};

}

template <size_t N>
class FixedString {
public:
  FixedString() : uiSize(0) { cData[0] = 0; }

  size_t uiSize;
  char cData[N];
};

class BaseCallback {
public:
  BaseCallback() : iHandle(-1), bFlag(false) {}
  virtual ~BaseCallback() {}

  long long iHandle;  // 0x08
  bool bFlag;         // 0x10
};

class HttpResponseInfo {
public:
  HttpResponseInfo() : pData(0), iStatus(-1), iCode(-1) {}

  void* pData;                 // 0x00
  int iStatus;                 // 0x08
  int iCode;                   // 0x0C
  void* pUnk10;                // 0x10
  FixedString<0x208> strUrl;   // 0x18
  FixedString<0x200> strBody;  // 0x228
};

template <class T>
class UniquePtr {
public:
  UniquePtr() : pPtr(0), pDeleter(0) {}
  ~UniquePtr() {
    if (pDeleter)
      pDeleter(pPtr);
    pPtr = 0;
  }

  T* pPtr;
  void (*pDeleter)(T*);
};

template <class T, class R>
class Callback : public BaseCallback {
public:
  typedef T Result;

  virtual ~Callback() {}

  T result;  // 0x18
  R info;
};

namespace VCCS {
namespace Catalog {
class Item;
}
}

template <class TCallback, class T>
class CallbackBind : public TCallback {
public:
  typedef void (T::*Function)(uint64_t, typename TCallback::Result&&, BNetError, const HttpResponseInfo&);

  CallbackBind(T* apObject, Function apFunction) : pObject(apObject), pFunction(apFunction) {}
  virtual void Call();

  T* pObject;
  Function pFunction;
};

}

class AsyncProxy_bnet_AsyncOperationProxy_ctor_bnet_AsyncOperationProxy
    : public bnet::_impl::Observer<bnet::_impl::Observable<bnet::_impl::AsyncOperation, bnet::BNetError> > {
public:
  AsyncProxy_bnet_AsyncOperationProxy_ctor_bnet_AsyncOperationProxy(const AsyncProxy_bnet_AsyncOperationProxy_ctor_bnet_AsyncOperationProxy& aOther);

  char pad00[0x18];
  uint64_t uiId;
};

AsyncProxy_bnet_AsyncOperationProxy_ctor_bnet_AsyncOperationProxy bnet_VCCS_Catalog_GetItem_2(const char* apCatalogItemId, uint64_t auiOptions, uint8_t aucFlags,
                                       bnet::BaseCallback& aCallback);
extern uint64_t pExternalCatalogIdC;
extern uint8_t bnet_VCCS_Catalog_IncludeFulfillments;

class BSTArrayHeapAllocator;
template <class T, class Allocator>
class BSTArray;

namespace BSPlatform {

enum BNetResult { BNETRESULT_OK = 0 };

class BSAsyncRequestBase {
public:
  BSAsyncRequestBase(const AsyncProxy_bnet_AsyncOperationProxy_ctor_bnet_AsyncOperationProxy& aOperation) : operation(aOperation), iTimeSent(0), uiUnk38(0) {
    iTimeSent = std::chrono::duration_cast<std::chrono::milliseconds>(
                    std::chrono::system_clock::now().time_since_epoch())
                    .count();
  }
  virtual ~BSAsyncRequestBase();

  static __forceinline void* operator new(size_t aSize) {
    return MemoryManager::Instance().Allocate(aSize, 0, false);
  }
  static void operator delete(void* apMemory);

  AsyncProxy_bnet_AsyncOperationProxy_ctor_bnet_AsyncOperationProxy operation;  // 0x08
  long long iTimeSent;      // 0x28
  BSFixedString strName;    // 0x30
  uint32_t uiUnk38;         // 0x38
};

template <class T>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
  BSAsyncRequest(const AsyncProxy_bnet_AsyncOperationProxy_ctor_bnet_AsyncOperationProxy& aOperation, T&& aCallback)
      : BSAsyncRequestBase(aOperation), callback(std::move(aCallback)) {}
  virtual ~BSAsyncRequest() {}

  T callback;  // 0x40
};

class BSBethesdaPlatform {
public:
  char pad00[0xa];
  bool bInitialized;  // 0x0A

private:
  friend class BSCreationClubManager;
  bool AddRequest(uint64_t auiId, BSAsyncRequestBase* apRequest);
};

class BSBNetLogger {
public:
  static void SubmitRequestForLogging(uint64_t auiId, const char* apName);
};

class BSBNetAccountManager {
public:
  bool IsLoggedIn(bool abRefresh) const;
  void* GetAccount() const { return pAccount; }

  void* pUnk00;    // 0x00
  void* pUnk08;    // 0x08
  void* pAccount;  // 0x10
};

class BSCreationClubManager {
public:
  typedef std::function<void(BNetResult, uint64_t, const BSTArray<unsigned int, BSTArrayHeapAllocator>&)> ListCallback;
  typedef bnet::UniquePtr<bnet::VCCS::Catalog::Item> ItemPtr;

  uint64_t GetVccsCatalogItemEntitlementListAsync(const char* apCatalogItemId, ListCallback aCallback);

  BSBethesdaPlatform* pPlatform;         // 0x00
  BSBNetAccountManager* pAccountManager; // 0x08

private:
  void OnGetVccsCatalogItemEntitlementList(uint64_t auiId, ItemPtr&& aResult, bnet::BNetError aeError,
                                           const bnet::HttpResponseInfo& aResponse);
};

uint64_t BSCreationClubManager::GetVccsCatalogItemEntitlementListAsync(const char* apCatalogItemId,
                                                                       ListCallback aCallback) {
  uint64_t uiRequest = static_cast<uint64_t>(-1);
  if (pPlatform && pPlatform->bInitialized && apCatalogItemId && *apCatalogItemId) {
    AsyncProxy_bnet_AsyncOperationProxy_ctor_bnet_AsyncOperationProxy asyncProxy = bnet_VCCS_Catalog_GetItem_2(
        apCatalogItemId, pExternalCatalogIdC, bnet_VCCS_Catalog_IncludeFulfillments,
        bnet::CallbackBind<bnet::Callback<ItemPtr, bnet::HttpResponseInfo>, BSCreationClubManager>(
            this, &BSCreationClubManager::OnGetVccsCatalogItemEntitlementList));
    uiRequest = asyncProxy.uiId;
    if (uiRequest != static_cast<uint64_t>(-1)) {
      pPlatform->AddRequest(uiRequest, new BSAsyncRequest<ListCallback>(asyncProxy, std::move(aCallback)));
      BSBNetLogger::SubmitRequestForLogging(uiRequest, "bnet::VCCS::Catalog::GetItem");
    }
  }
  return uiRequest;
}

}
}   // namespace ns_BSPlatform_BSCreationClubManager_GetVccsCatalogItemEntitlementListAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425c7290
namespace ns_BSPlatform_BSCreationClubManager_GetBundleChildCreations {
namespace BSPlatform {
enum BNetResult { BNET_RESULT_SUCCESS = 0, BNET_RESULT_INVALID_PARAMETER = 4 };

class BSCreation {
public:
    char unk000[2];
    bool bHidden;
    char unk003[0x105];
};
}

void BSTArrayBase_ctor(void* apThis);
void BSTArrayBase_dtor(void* apThis);
void BSTArrayHeapAllocator_ctor(void* apThis);
void BSTArrayHeapAllocator_dtor(void* apThis);
void BSPlatform_BSCreation_dtor(BSPlatform::BSCreation* apThis);

struct HeapGuard : BSTArrayHeapAllocator {
    HeapGuard() { BSTArrayHeapAllocator_ctor(this); }
    __forceinline ~HeapGuard() { BSTArrayHeapAllocator_dtor(this); }
};
struct BaseGuard : BSTArrayBase {
    BaseGuard() { BSTArrayBase_ctor(this); }
    __forceinline ~BaseGuard() { BSTArrayBase_dtor(this); }
};

template <class T>
struct LocalArray : HeapGuard, BaseGuard {
    __forceinline void Clear()
    {
        T* pData = static_cast<T*>(data);
        if (pData) {
            uint32_t uiSize = size;
            if (uiSize) {
                unsigned __int64 uiCount = uiSize;
                do {
                    BSPlatform_BSCreation_dtor(pData);
                    ++pData;
                    --uiCount;
                } while (uiCount);
            }
            Deallocate();
            size = 0;
        }
    }
    ~LocalArray() { Clear(); }
};

struct UIntArray : HeapGuard, BaseGuard {
    __forceinline ~UIntArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

struct CreationArray : HeapGuard, BaseGuard {
    __forceinline void Clear()
    {
        BSPlatform::BSCreation* pData = static_cast<BSPlatform::BSCreation*>(data);
        if (pData) {
            uint32_t uiSize = size;
            if (uiSize) {
                unsigned __int64 uiCount = uiSize;
                do {
                    BSPlatform_BSCreation_dtor(pData);
                    ++pData;
                    --uiCount;
                } while (uiCount);
            }
            Deallocate();
            size = 0;
        }
    }
    __forceinline ~CreationArray() { Clear(); }
};

struct CreationIter { BSPlatform::BSCreation* p; };
CreationIter* BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_begin_CreationClubMenu(CreationArray* apArray, CreationIter* apOut);
CreationIter* BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_end_CreationClubMenu(CreationArray* apArray, CreationIter* apOut);
unsigned int BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_Add_CreationClubMenu(CreationArray* apArray, const BSPlatform::BSCreation* apItem);

static __forceinline bool IterNotEqual(BSPlatform::BSCreation* apItem, const CreationIter* apEnd) { return apItem != apEnd->p; }

struct ParentPlatform { char unk00[0xa]; bool bReady; };

class BSCreationClubManager {
public:
    ParentPlatform* pParent;
    void* pAccountManager;
    char unk10[0x18];

    BSPlatform::BNetResult GetVccsCatalogItemEntitlementList(const char* apCatalogItemId, UIntArray* apOut);
    BSPlatform::BNetResult GetCreationsListFromVccsEntitlements(const UIntArray* apIn, CreationArray* apOut);
    BSPlatform::BNetResult GetBundleChildCreations(const char* apCatalogItemId, CreationArray& arCreationsOut);
};

BSPlatform::BNetResult BSCreationClubManager::GetBundleChildCreations(const char* apCatalogItemId, CreationArray& arCreationsOut)
{
    arCreationsOut.Clear();
    if (!pParent || !pParent->bReady || !apCatalogItemId || !*apCatalogItemId)
        return BSPlatform::BNET_RESULT_INVALID_PARAMETER;
    UIntArray kEntitlements;
    BSPlatform::BNetResult eResult = GetVccsCatalogItemEntitlementList(apCatalogItemId, &kEntitlements);
    if (eResult == BSPlatform::BNET_RESULT_SUCCESS && kEntitlements.size > 0) {
        CreationArray kAll;
        eResult = GetCreationsListFromVccsEntitlements(&kEntitlements, &kAll);
        if (eResult == BSPlatform::BNET_RESULT_SUCCESS) {
            CreationIter kBegin;
            BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_begin_CreationClubMenu(&kAll, &kBegin);
            CreationIter kEnd;
            bool bMore = IterNotEqual(kBegin.p, BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_end_CreationClubMenu(&kAll, &kEnd));
            BSPlatform::BSCreation* pItem = kBegin.p;
            while (bMore) {
                if (!pItem->bHidden)
                    BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_Add_CreationClubMenu(&arCreationsOut, pItem);
                ++pItem;
                bMore = IterNotEqual(pItem, BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_end_CreationClubMenu(&kAll, &kEnd));
            }
        }
    }
    return eResult;
}
}   // namespace ns_BSPlatform_BSCreationClubManager_GetBundleChildCreations

// @f4 0x1425c7b20
namespace ns_BSPlatform_BSCreationClubManager_UpdateCreation {
extern unsigned char std_Func_impl_vftable_186[];

bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void*, bool);
__int64 BSPlatform_BSCreationClubManager_UpdateCreationAsync(__int64, __int64, __int64);
void BSPlatform_BSBethesdaPlatform_FlushRequest(__int64, __int64);

int BSPlatform_BSCreationClubManager_UpdateCreation(__int64 a0, __int64 a1)
{
    __int64 lframe[4];
    __int64 parent;
    __int64 acct;
    __int64 request;
    int eresult;

    try
    {
        eresult = 4;
        parent = *(__int64*)a0;
        if (parent != 0)
        {
            if (*(unsigned char*)(parent + 0xa) != 0)
            {
                acct = *(__int64*)(a0 + 8);
                if (acct != 0)
                {
                    if (BSPlatform_BSBNetAccountManager_IsLoggedIn((const void*)acct, true))
                    {
                        lframe[0] = (__int64)std_Func_impl_vftable_186;
                        lframe[1] = (__int64)&eresult;
                        lframe[3] = (__int64)&lframe[0];
                        request = BSPlatform_BSCreationClubManager_UpdateCreationAsync(a0, a1, (__int64)&lframe[0]);
                        if (request != -1)
                        {
                            BSPlatform_BSBethesdaPlatform_FlushRequest(*(__int64*)a0, request);
                            return eresult;
                        }
                        return 2;
                    }
                }
            }
        }
        return 7;
    }
    catch (...)
    {
        throw;
    }
}
}   // namespace ns_BSPlatform_BSCreationClubManager_UpdateCreation

// @f4 0x1425c8070
namespace ns_BSPlatform_BSCreationClubManager_DeleteCreation {
extern unsigned char std_Func_impl_vftable_187[];

bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void*, bool);
__int64 BSPlatform_BSCreationClubManager_DeleteCreationAsync(__int64, __int64, __int64);
void BSPlatform_BSBethesdaPlatform_FlushRequest(__int64, __int64);

int BSPlatform_BSCreationClubManager_DeleteCreation(__int64 a0, __int64 a1)
{
    __int64 lframe[4];
    __int64 parent;
    __int64 acct;
    __int64 request;
    int eresult;

    try
    {
        eresult = 4;
        parent = *(__int64*)a0;
        if (parent != 0)
        {
            if (*(unsigned char*)(parent + 0xa) != 0)
            {
                acct = *(__int64*)(a0 + 8);
                if (acct != 0)
                {
                    if (BSPlatform_BSBNetAccountManager_IsLoggedIn((const void*)acct, true))
                    {
                        lframe[0] = (__int64)std_Func_impl_vftable_187;
                        lframe[1] = (__int64)&eresult;
                        lframe[3] = (__int64)&lframe[0];
                        request = BSPlatform_BSCreationClubManager_DeleteCreationAsync(a0, a1, (__int64)&lframe[0]);
                        if (request != -1)
                        {
                            BSPlatform_BSBethesdaPlatform_FlushRequest(*(__int64*)a0, request);
                            return eresult;
                        }
                        return 2;
                    }
                }
            }
        }
        return 7;
    }
    catch (...)
    {
        throw;
    }
}
}   // namespace ns_BSPlatform_BSCreationClubManager_DeleteCreation

// @f4 0x1425c8120
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSCreationClubManager_DeleteCreationAsync {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* bnet_CallbackBind_vftable_19[];
extern void* bnet_BaseCallback_vftable[];
extern void* BSPlatform_BSAsyncRequestBase_vftable[];
extern void* BSPlatform_BSAsyncRequest_vftable[];
extern const char string_2736[];
}

extern void bnet_AsyncOperationProxy_ctor_bnet_AsyncOperationProxy(void* destination, void* source);

namespace BSPlatform {
struct DeleteCreationRequest;
}

class MemoryManager {
public:
    void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    friend struct BSPlatform::DeleteCreationRequest;
    static void UpdateInitState(char* storage, unsigned int* state);
};

class BSFixedString {
public:
    BSFixedString();

private:
    const char* data;
};

namespace bnet_std {
struct void_t;
}

namespace bnet {
enum BNetError : int;
class HttpResponseInfo;

namespace _impl {
class AsyncOperation;

template <class Operation, class Error>
class Observable;

template <class Observed>
class Observer {
public:
    void Release();

private:
    uint64_t state[3];
};
}
}

namespace BSPlatform {

enum BNetResult : int32_t { kOk = 0 };
typedef std::function<void(BNetResult, uint64_t)> DeleteCreationCompletion;

class BSCreationClubManager;
class BSAsyncRequestBase;

class BSBethesdaPlatform {
public:
    uint8_t platformState[0x0a];
    uint8_t initialized;

private:
    friend class BSCreationClubManager;
    bool AddRequest(uint64_t requestId, BSAsyncRequestBase* request);
};

class BSBNetAccountManager {
public:
    uint8_t accountState[0x10];
    void* session;

    bool IsLoggedIn(bool requireSession) const;
    void* GetSession() const { return session; }
};

class BSBNetLogger {
public:
    static void SubmitRequestForLogging(uint64_t requestId, const char* name);
};

class BSCreationClubManager {
public:
    uint64_t DeleteCreationAsync(const char* apContentId, DeleteCreationCompletion aCallback);

private:
    void OnDeleteCreation(uint64_t requestId, bnet_std::void_t&& result,
                          bnet::BNetError error, const bnet::HttpResponseInfo& response);

    BSBethesdaPlatform* pParent;
    BSBNetAccountManager* pAccountManager;
};

struct DeleteCreationOperation {
    bnet::_impl::Observer<bnet::_impl::Observable<bnet::_impl::AsyncOperation, bnet::BNetError>> observer;
    uint64_t requestId;

    DeleteCreationOperation() {}
    DeleteCreationOperation(const DeleteCreationOperation& other) {
        bnet_AsyncOperationProxy_ctor_bnet_AsyncOperationProxy(this, const_cast<DeleteCreationOperation*>(&other));
    }
    ~DeleteCreationOperation() { observer.Release(); }
};

struct DeleteCreationCallbackSlot {
    uint64_t value;
    uint8_t active;

    DeleteCreationCallbackSlot() : value(0), active(0) {}
};

struct DeleteCreationCallbackBase {
    void* volatile vtable;
    uint64_t requestId;
    uint8_t active;
    uint64_t context;
    int32_t status;
    int32_t error;
    uint64_t responseState;
    DeleteCreationCallbackSlot success;
    uint8_t successStorage[0x200];
    DeleteCreationCallbackSlot failure;
    uint8_t failureStorage[0x1f8];

    DeleteCreationCallbackBase()
        : requestId(uint64_t(-1)), active(0), context(0), status(-1), error(-1), success(), failure() {}
    ~DeleteCreationCallbackBase() { vtable = bnet_BaseCallback_vftable; }
};

typedef void (BSCreationClubManager::*DeleteCreationHandler)(uint64_t, bnet_std::void_t&&,
                                                            bnet::BNetError, const bnet::HttpResponseInfo&);

struct DeleteCreationCallbackBind : public DeleteCreationCallbackBase {
    BSCreationClubManager* manager;
    DeleteCreationHandler handler;

    DeleteCreationCallbackBind(BSCreationClubManager* object, DeleteCreationHandler method)
        : DeleteCreationCallbackBase() {
        vtable = bnet_CallbackBind_vftable_19;
        manager = object;
        handler = method;
    }
};

class BSAsyncRequestBase {
public:
    void* vtable;
    DeleteCreationOperation operation;
    int64_t timestamp;
    BSFixedString name;
    uint32_t flags;

    BSAsyncRequestBase(const DeleteCreationOperation& asyncProxy)
        : vtable(BSPlatform_BSAsyncRequestBase_vftable), operation(asyncProxy), timestamp(0), name(), flags(0) {
        timestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase() {}
};

struct DeleteCreationRequest : public BSAsyncRequestBase {
    DeleteCreationCompletion callback;

    __forceinline void* operator new(size_t size) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
    }
    void operator delete(void* memory);

    DeleteCreationCompletion&& InitializeCallback(DeleteCreationCompletion&& completion) {
        vtable = BSPlatform_BSAsyncRequest_vftable;
        return std::move(completion);
    }

    DeleteCreationRequest(const DeleteCreationOperation& asyncProxy, DeleteCreationCompletion&& completion)
        : BSAsyncRequestBase(asyncProxy), callback(InitializeCallback(std::move(completion))) {}
};

} // namespace BSPlatform

extern BSPlatform::DeleteCreationOperation bnet_Ugc_Delete(
    void* session, const char* contentId, const BSPlatform::DeleteCreationCallbackBase& callback);

namespace BSPlatform {

// src: PC_PDB_2019 0x1425c8120
uint64_t BSCreationClubManager::DeleteCreationAsync(const char* apContentId, DeleteCreationCompletion aCallback) {
    const uint64_t invalidRequest = uint64_t(-1);
    uint64_t requestId = invalidRequest;
    if (pParent && pParent->initialized && pAccountManager && pAccountManager->IsLoggedIn(true) &&
        apContentId && *apContentId) {
        DeleteCreationOperation asyncProxy = bnet_Ugc_Delete(
            pAccountManager->GetSession(), apContentId, DeleteCreationCallbackBind(this, &BSCreationClubManager::OnDeleteCreation));
        requestId = asyncProxy.requestId;
        if (requestId != invalidRequest) {
            DeleteCreationRequest* request = new DeleteCreationRequest(asyncProxy, std::move(aCallback));
            pParent->AddRequest(requestId, request);
            BSBNetLogger::SubmitRequestForLogging(requestId, string_2736);
        }
    }
    return requestId;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSCreationClubManager_DeleteCreationAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425c8350
namespace ns_BSPlatform_BSCreationClubManager_GetAuthoredCreationsList {
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* std_Func_impl_vftable_188;

void MemoryManager_UpdateInitState(char* apBuffer, uint32_t* apInitState);

static inline void* AllocateGameMemory(uint64_t auiSize)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return reinterpret_cast<MemoryManager*>(&MemoryManager_Instance_cbuffer)->Allocate(auiSize, 0, false);
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Release()
    {
        T* pData = static_cast<T*>(this->data);
        if (pData)
        {
            uint32_t uiCount = this->size;
            for (uint32_t i = 0; i < uiCount; ++i)
                pData[i].~T();
            this->Deallocate();
            this->size = 0;
        }
    }
};

namespace BSPlatform
{
enum BNetResult
{
    kSuccess = 0,
    kError = 2,
    kDefault = 4,
    kNotLoggedIn = 7
};

class BSCreation
{
public:
    ~BSCreation();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
};

class BSBethesdaPlatform
{
public:
    uint64_t unk00;
    uint16_t unk08;
    bool bInitialized;

private:
    BNetResult FlushRequest(uint64_t auiRequestID);

    friend class BSCreationClubManager;
};

class BSBNetAccountManager
{
public:
    bool IsLoggedIn(bool abCheck) const;
};

struct CreationsCapture
{
    BNetResult& rResult;
    BSTArray<BSCreation, BSTArrayHeapAllocator>& rCreationsOut;

    CreationsCapture(BNetResult& arResult, BSTArray<BSCreation, BSTArrayHeapAllocator>& arCreationsOut)
        : rResult(arResult), rCreationsOut(arCreationsOut) {}
};

struct CreationsCallbackImpl
{
    void* pVtable;
    CreationsCapture capture;
    uint64_t unk18;

    CreationsCallbackImpl(const CreationsCapture& arCapture)
        : pVtable(&std_Func_impl_vftable_188)
        , capture(arCapture)
    {
    }
};

struct CallbackBase
{
    uint64_t space0;
    uint64_t space1;
    uint64_t space2;
    CreationsCallbackImpl* pImpl;

    ~CallbackBase();

    static CreationsCallbackImpl* AllocImpl(const CreationsCapture& arCapture)
    {
        void* pMem = AllocateGameMemory(sizeof(CreationsCallbackImpl));
        if (!pMem)
            std::_Xbad_alloc();
        return ::new (pMem) CreationsCallbackImpl(arCapture);
    }

    void Reset(const CreationsCapture& arCapture)
    {
        pImpl = AllocImpl(arCapture);
    }
};

struct CreationsCallback : public CallbackBase
{
    CreationsCallback(const CreationsCapture& arCapture)
    {
        Reset(arCapture);
    }

    CreationsCallback(const CreationsCallback&);
};

class BSCreationClubManager
{
public:
    BSBethesdaPlatform* pParent;
    BSBNetAccountManager* pAccountManager;

    BNetResult GetAuthoredCreationsList(BSTArray<BSCreation, BSTArrayHeapAllocator>& arCreationsOut);
};
}

uint64_t BSPlatform_BSCreationClubManager_GetAuthoredCreationsListAsync(
    BSPlatform::BSCreationClubManager* apManager,
    BSPlatform::CreationsCallback aCallback);

// src: PC_PDB_2019 0x1425c8350
BSPlatform::BNetResult BSPlatform::BSCreationClubManager::GetAuthoredCreationsList(
    BSTArray<BSCreation, BSTArrayHeapAllocator>& arCreationsOut)
{
    BNetResult eresult = kDefault;
    arCreationsOut.Release();
    if (!pParent || !pParent->bInitialized || !pAccountManager || !pAccountManager->IsLoggedIn(true))
    {
        return kNotLoggedIn;
    }

    uint64_t uiRequest = BSPlatform_BSCreationClubManager_GetAuthoredCreationsListAsync(this, CreationsCapture(eresult, arCreationsOut));
    if (uiRequest != static_cast<uint64_t>(-1))
    {
        pParent->FlushRequest(uiRequest);
        return eresult;
    }
    return kError;
}
}   // namespace ns_BSPlatform_BSCreationClubManager_GetAuthoredCreationsList

// @f4 0x1425c8860
namespace ns_BSPlatform_BSCreationClubManager_OnGetCreation {
namespace bnet
{
enum BNetError : __int64
{
};

class HttpResponseInfo;

// src: PC_PDB_2019 (bnet::UgcContent, reduced: the price currency string)
class UgcContent
{
public:
    // bnet::_impl::FixedString: heap vector, length, inline buffer used while the vector is empty
    const char* GetCurrencyId() const
    {
        return m_pCurrencyHeapCapacity == m_pCurrencyHeapBegin ? m_acCurrencyBuffer : m_pCurrencyHeapBegin;
    }

    char pad000[0x2f0];
    char* m_pCurrencyHeapBegin;      // 2f0
    char* m_pCurrencyHeapEnd;        // 2f8
    char* m_pCurrencyHeapCapacity;   // 300
    uint64_t m_uiCurrencyLength;     // 308
    char m_acCurrencyBuffer[0x10];   // 310
};

// src: PC_PDB_2019 (bnet::UniquePtr<T>)
template <class T>
class UniquePtr
{
public:
    T* get() const { return m_ptr; }

    T* m_ptr;                        // 00
    void (*m_deleter)(T*);           // 08
};
}   // namespace bnet

const char* BSPlatform_GetProductName();   // BSPlatform::GetVirtualCurrencyId

namespace BSPlatform
{
enum BNetResult
{
    BNET_RESULT_OK = 0,
    BNET_RESULT_WRONG_CURRENCY = 0x10d
};

BNetResult GetBNetResult(bnet::BNetError aeErrorCode);

class BSBNetLogger
{
public:
    static void SubmitResponseForLogging(unsigned __int64 aOperationId, bnet::BNetError aeErrorCode,
        const bnet::HttpResponseInfo& arHttpResponseInfo);
};

// src: PC_PDB_2019 (BSPlatform::BSAsyncRequestBase, reduced)
class BSAsyncRequestBase
{
public:
    virtual ~BSAsyncRequestBase();

    void* kObserver[5];         // 08 bnet::_impl::Observer<Observable<AsyncOperation, BNetError>>
    const char* sName;          // 30 BSFixedString
    uint64_t uiRequestID;       // 38
};

// src: PC_PDB_2019 (BSPlatform::BSAsyncRequest<Callback>)
template <class Callback>
class BSAsyncRequest : public BSAsyncRequestBase
{
public:
    virtual ~BSAsyncRequest();

    Callback kCallback;         // 40
};

// src: PC_PDB_2019 (BSPlatform::BSCreation, reduced)
class BSCreation
{
public:
    BSCreation();
    ~BSCreation();

    void SetCreation(const bnet::UgcContent& arContent);

    char pad000[0x110];
};

class BSBethesdaPlatform
{
public:
    bool DeleteRequest(unsigned __int64 aRequestId);

private:
    friend class BSCreationClubManager;
    BSAsyncRequestBase* GetRequest(unsigned __int64 aRequestId) const;
};

class BSBNetAccountManager;

// src: PC_PDB_2019 (BSPlatform::BSCreationClubManager, reduced)
class BSCreationClubManager
{
public:
    typedef BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, const BSCreation&)> > CreationRequest;

    void OnGetCreation(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::UgcContent>&& aupResult,
        bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);

    BSBethesdaPlatform* pParent;                 // 00
    BSBNetAccountManager* pAccountManager;       // 08
};

// src: PC_PDB_2019 0x1425c8860
void BSCreationClubManager::OnGetCreation(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::UgcContent>&& aupResult,
    bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo)
{
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);
    BSAsyncRequestBase* pBase = pParent->GetRequest(aOperationId);
    if (pBase)
    {
        CreationRequest* pRequest = dynamic_cast<CreationRequest*>(pBase);
        if (pRequest)
        {
            BNetResult eResult = GetBNetResult(aeErrorCode);
            BSCreation kCreation;
            if (eResult == BNET_RESULT_OK && aupResult.get())
            {
                if (_stricmp(aupResult.get()->GetCurrencyId(), BSPlatform_GetProductName()) == 0)
                    kCreation.SetCreation(*aupResult.get());
                else
                    eResult = BNET_RESULT_WRONG_CURRENCY;
            }
            if (pRequest->kCallback)
                pRequest->kCallback(eResult, aOperationId, kCreation);
        }
        pParent->DeleteRequest(aOperationId);
    }
}
}   // namespace BSPlatform
}   // namespace ns_BSPlatform_BSCreationClubManager_OnGetCreation

// @f4 0x1425c89c0
namespace ns_BSPlatform_BSCreationClubManager_OnPurchaseCreation {
namespace BSPlatform
{
    enum BNetResult { kBNetResult_Success = 0 };
}

// A request object the game's network layer holds until its callback runs.
struct BSAsyncRequestBase_1425c89c0
{
    virtual ~BSAsyncRequestBase_1425c89c0();
    unsigned long long requestID, unk10, unk18, unk20, unk28, unk30, unk38;
};

template <class Callback>
struct BSAsyncRequest_1425c89c0 : BSAsyncRequestBase_1425c89c0
{
    virtual ~BSAsyncRequest_1425c89c0();
    Callback callback;
};

typedef BSAsyncRequest_1425c89c0<std::function<void(BSPlatform::BNetResult, unsigned long long)> > ResultRequest;

// The game's own type descriptors for BSAsyncRequestBase and for
// BSAsyncRequest<std::function<void(BNetResult, unsigned long long)>>.
extern "C" const unsigned char BSPlatform_BSAsyncRequestBase_RTTI_Type_Descriptor[];
extern "C" const unsigned char BSPlatform_BSAsyncRequest[];
// __RTDynamicCast(void* source, long vfdelta, TypeDescriptor* from, TypeDescriptor* to, int flags)
extern "C" void* RTDynamicCast(void* source, long vfdelta, const void* srctype,
                               const void* targettype, int flags);
extern "C" void BSPlatform_BSBNetLogger_SubmitResponseForLogging_u_int64_bnet_BNetError_bnet_HttpResponseInfo(unsigned long long id, void* response, void* extra);
extern "C" BSAsyncRequestBase_1425c89c0* BSPlatform_BSBethesdaPlatform_GetRequest(void* manager, unsigned long long id);
extern "C" BSPlatform::BNetResult BSPlatform_GetBNetResult(void* response);
extern "C" void BSPlatform_BSBethesdaPlatform_DeleteRequest(void* manager, unsigned long long id);

struct RequestOwner
{
    void* manager;
};

// Finishes the request a_id: runs the callback if one is registered, then drops
// the request from the manager.  src: RTTI (the cast in the original).
void BSPlatform_BSCreationClubManager_OnPurchaseCreation(RequestOwner* a_self, unsigned long long a_id, void* a_unused,
                 void* a_response, void* a_extra)
{
    BSPlatform_BSBNetLogger_SubmitResponseForLogging_u_int64_bnet_BNetError_bnet_HttpResponseInfo(a_id, a_response, a_extra);
    BSAsyncRequestBase_1425c89c0* base = BSPlatform_BSBethesdaPlatform_GetRequest(a_self->manager, a_id);
    if (base) {
        ResultRequest* request = (ResultRequest*)RTDynamicCast(base, 0, (const void*)BSPlatform_BSAsyncRequestBase_RTTI_Type_Descriptor,
                                                              (const void*)BSPlatform_BSAsyncRequest, 0);
        if (request) {
            BSPlatform::BNetResult result = BSPlatform_GetBNetResult(a_response);
            if (request->callback) {
                request->callback(result, a_id);
            }
        }
        BSPlatform_BSBethesdaPlatform_DeleteRequest(a_self->manager, a_id);
    }
}
}   // namespace ns_BSPlatform_BSCreationClubManager_OnPurchaseCreation

// @f4 0x1425c8a90
namespace ns_BSPlatform_BSCreationClubManager_OnGetWalletBalance {
namespace BSPlatform {
enum BNetResult { BNET_OK = 0 };

class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
};

template <class T>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    T callback;
};
}

struct Pending {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint32_t code;
};

struct Manager;
void BSPlatform_BSBNetLogger_SubmitResponseForLogging_u_int64_bnet_BNetError_bnet_HttpResponseInfo(uint64_t id, void* a, void* b);
BSPlatform::BSAsyncRequestBase* BSPlatform_BSBethesdaPlatform_GetRequest(Manager* m, uint64_t id);
int BSPlatform_GetBNetResult(void* a);
void BSPlatform_BSBethesdaPlatform_DeleteRequest(Manager* m, uint64_t id);

typedef std::function<void(BSPlatform::BNetResult, unsigned __int64, int)> NetCallback;

struct Owner {
    Manager* manager;
};

void BSPlatform_BSCreationClubManager_OnGetWalletBalance(Owner* self, uint64_t id, Pending** pending, void* a, void* b)
{
    BSPlatform_BSBNetLogger_SubmitResponseForLogging_u_int64_bnet_BNetError_bnet_HttpResponseInfo(id, a, b);
    BSPlatform::BSAsyncRequestBase* base = BSPlatform_BSBethesdaPlatform_GetRequest(self->manager, id);
    if (base) {
        BSPlatform::BSAsyncRequest<NetCallback>* req = dynamic_cast<BSPlatform::BSAsyncRequest<NetCallback>*>(base);
        if (req) {
            int result = BSPlatform_GetBNetResult(a);
            int code = 0;
            if (result == 0 && *pending)
                code = (*pending)->code;
            if (req->callback)
                req->callback((BSPlatform::BNetResult)result, id, code);
        }
        BSPlatform_BSBethesdaPlatform_DeleteRequest(self->manager, id);
    }
}
}   // namespace ns_BSPlatform_BSCreationClubManager_OnGetWalletBalance

// @f4 0x1425c8b80
namespace ns_BSPlatform_BSCreationClubManager_OnRefreshBNetEntitlements {
namespace BSPlatform
{
    enum BNetResult { kBNetResult_Success = 0 };
}

// A request object the game's network layer holds until its callback runs.
struct BSAsyncRequestBase_1425c8b80
{
    virtual ~BSAsyncRequestBase_1425c8b80();
    unsigned long long requestID, unk10, unk18, unk20, unk28, unk30, unk38;
};

template <class Callback>
struct BSAsyncRequest_1425c8b80 : BSAsyncRequestBase_1425c8b80
{
    virtual ~BSAsyncRequest_1425c8b80();
    Callback callback;
};

typedef BSAsyncRequest_1425c8b80<std::function<void(BSPlatform::BNetResult, unsigned long long)> > ResultRequest;

// The game's own type descriptors for BSAsyncRequestBase and for
// BSAsyncRequest<std::function<void(BNetResult, unsigned long long)>>.
extern "C" const unsigned char BSPlatform_BSAsyncRequestBase_RTTI_Type_Descriptor[];
extern "C" const unsigned char BSPlatform_BSAsyncRequest[];
// __RTDynamicCast(void* source, long vfdelta, TypeDescriptor* from, TypeDescriptor* to, int flags)
extern "C" void* RTDynamicCast(void* source, long vfdelta, const void* srctype,
                               const void* targettype, int flags);
extern "C" void BSPlatform_BSBNetLogger_SubmitResponseForLogging_u_int64_bnet_BNetError_bnet_HttpResponseInfo(unsigned long long id, void* response, void* extra);
extern "C" BSAsyncRequestBase_1425c8b80* BSPlatform_BSBethesdaPlatform_GetRequest(void* manager, unsigned long long id);
extern "C" BSPlatform::BNetResult BSPlatform_GetBNetResult(void* response);
extern "C" void BSPlatform_BSBethesdaPlatform_DeleteRequest(void* manager, unsigned long long id);

struct RequestOwner
{
    void* manager;
};

// Finishes the request a_id: runs the callback if one is registered, then drops
// the request from the manager.  src: RTTI (the cast in the original).
void BSPlatform_BSCreationClubManager_OnRefreshBNetEntitlements(RequestOwner* a_self, unsigned long long a_id, void* a_unused,
                 void* a_response, void* a_extra)
{
    BSPlatform_BSBNetLogger_SubmitResponseForLogging_u_int64_bnet_BNetError_bnet_HttpResponseInfo(a_id, a_response, a_extra);
    BSAsyncRequestBase_1425c8b80* base = BSPlatform_BSBethesdaPlatform_GetRequest(a_self->manager, a_id);
    if (base) {
        ResultRequest* request = (ResultRequest*)RTDynamicCast(base, 0, (const void*)BSPlatform_BSAsyncRequestBase_RTTI_Type_Descriptor,
                                                              (const void*)BSPlatform_BSAsyncRequest, 0);
        if (request) {
            BSPlatform::BNetResult result = BSPlatform_GetBNetResult(a_response);
            if (request->callback) {
                request->callback(result, a_id);
            }
        }
        BSPlatform_BSBethesdaPlatform_DeleteRequest(a_self->manager, a_id);
    }
}
}   // namespace ns_BSPlatform_BSCreationClubManager_OnRefreshBNetEntitlements

// @f4 0x1425c8c50
namespace ns_BSPlatform_BSCreationClubManager_OnRefreshFirstPartyEntitlements {
namespace BSPlatform
{
    enum BNetResult { kBNetResult_Success = 0 };
}

// A request object the game's network layer holds until its callback runs.
struct BSAsyncRequestBase_1425c8c50
{
    virtual ~BSAsyncRequestBase_1425c8c50();
    unsigned long long requestID, unk10, unk18, unk20, unk28, unk30, unk38;
};

template <class Callback>
struct BSAsyncRequest_1425c8c50 : BSAsyncRequestBase_1425c8c50
{
    virtual ~BSAsyncRequest_1425c8c50();
    Callback callback;
};

typedef BSAsyncRequest_1425c8c50<std::function<void(BSPlatform::BNetResult, unsigned long long)> > ResultRequest;

// The game's own type descriptors for BSAsyncRequestBase and for
// BSAsyncRequest<std::function<void(BNetResult, unsigned long long)>>.
extern "C" const unsigned char BSPlatform_BSAsyncRequestBase_RTTI_Type_Descriptor[];
extern "C" const unsigned char BSPlatform_BSAsyncRequest[];
// __RTDynamicCast(void* source, long vfdelta, TypeDescriptor* from, TypeDescriptor* to, int flags)
extern "C" void* RTDynamicCast(void* source, long vfdelta, const void* srctype,
                               const void* targettype, int flags);
extern "C" void BSPlatform_BSBNetLogger_SubmitResponseForLogging_u_int64_bnet_BNetError_bnet_HttpResponseInfo(unsigned long long id, void* response, void* extra);
extern "C" BSAsyncRequestBase_1425c8c50* BSPlatform_BSBethesdaPlatform_GetRequest(void* manager, unsigned long long id);
extern "C" BSPlatform::BNetResult BSPlatform_GetBNetResult(void* response);
extern "C" void BSPlatform_BSBethesdaPlatform_DeleteRequest(void* manager, unsigned long long id);

struct RequestOwner
{
    void* manager;
};

// Finishes the request a_id: runs the callback if one is registered, then drops
// the request from the manager.  src: RTTI (the cast in the original).
void BSPlatform_BSCreationClubManager_OnRefreshFirstPartyEntitlements(RequestOwner* a_self, unsigned long long a_id, void* a_unused,
                 void* a_response, void* a_extra)
{
    BSPlatform_BSBNetLogger_SubmitResponseForLogging_u_int64_bnet_BNetError_bnet_HttpResponseInfo(a_id, a_response, a_extra);
    BSAsyncRequestBase_1425c8c50* base = BSPlatform_BSBethesdaPlatform_GetRequest(a_self->manager, a_id);
    if (base) {
        ResultRequest* request = (ResultRequest*)RTDynamicCast(base, 0, (const void*)BSPlatform_BSAsyncRequestBase_RTTI_Type_Descriptor,
                                                              (const void*)BSPlatform_BSAsyncRequest, 0);
        if (request) {
            BSPlatform::BNetResult result = BSPlatform_GetBNetResult(a_response);
            if (request->callback) {
                request->callback(result, a_id);
            }
        }
        BSPlatform_BSBethesdaPlatform_DeleteRequest(a_self->manager, a_id);
    }
}
}   // namespace ns_BSPlatform_BSCreationClubManager_OnRefreshFirstPartyEntitlements

// @f4 0x1425d1020
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSAsyncRequest_ctor_BSCreationClubManager_2 {
#define _VARIADIC_MAX 10

template<class T, class Allocator> class BSTArray;
class BSFixedString {
public:
    BSFixedString();
    BSFixedString(BSFixedString&&);
    ~BSFixedString();
private:
    const char* data;
};
namespace bnet {
class AsyncOperationProxy {
public:
    AsyncOperationProxy(AsyncOperationProxy&& other) { bnet_AsyncOperationProxy_ctor_bnet_AsyncOperationProxy(other); }
    ~AsyncOperationProxy();
private:
    void bnet_AsyncOperationProxy_ctor_bnet_AsyncOperationProxy(AsyncOperationProxy& other);
    unsigned char observer[24];
    unsigned long long m_operationId;
};
}
namespace BSPlatform {
enum BNetResult : int;
class BSCreation;
struct BSExternalServerStatusInfo;
class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
protected:
    BSAsyncRequestBase(bnet::AsyncOperationProxy&& aAsyncProxy)
        : proxy(std::move(aAsyncProxy)), startTime(0), state(0)
    {
        startTime = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()).count();
    }
    BSAsyncRequestBase(BSAsyncRequestBase&& other)
        : proxy(std::move(other.proxy)), startTime(other.startTime),
          name(std::move(other.name)), state(other.state) {}
private:
    bnet::AsyncOperationProxy proxy;
    long long startTime;
    BSFixedString name;
    unsigned state;
};
template<class Callback>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
    BSAsyncRequest(bnet::AsyncOperationProxy&& aAsyncProxy, Callback&& aCallback);
    BSAsyncRequest(BSAsyncRequest&& other);
private:
    Callback callback;
};
typedef std::function<void (BNetResult, unsigned long long, const BSTArray<BSCreation, BSTArrayHeapAllocator>&)> RequestCallback;
// src: PC_PDB_2019 0x1425d1020
template<> BSAsyncRequest<RequestCallback>::BSAsyncRequest(bnet::AsyncOperationProxy&& aAsyncProxy, RequestCallback&& aCallback)
    : BSAsyncRequestBase(std::move(aAsyncProxy)), callback(std::move(aCallback)) {}
}
}   // namespace ns_BSPlatform_BSAsyncRequest_ctor_BSCreationClubManager_2
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425d10c0
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSAsyncRequest_ctor_BSCreationClubManager_3 {
#define _VARIADIC_MAX 10

template<class T, class Allocator> class BSTArray;
class BSFixedString {
public:
    BSFixedString();
    BSFixedString(BSFixedString&&);
    ~BSFixedString();
private:
    const char* data;
};
namespace bnet {
class AsyncOperationProxy {
public:
    AsyncOperationProxy(AsyncOperationProxy&& other) { bnet_AsyncOperationProxy_ctor_bnet_AsyncOperationProxy(other); }
    ~AsyncOperationProxy();
private:
    void bnet_AsyncOperationProxy_ctor_bnet_AsyncOperationProxy(AsyncOperationProxy& other);
    unsigned char observer[24];
    unsigned long long m_operationId;
};
}
namespace BSPlatform {
enum BNetResult : int;
class BSCreation;
struct BSExternalServerStatusInfo;
class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
protected:
    BSAsyncRequestBase(bnet::AsyncOperationProxy&& aAsyncProxy)
        : proxy(std::move(aAsyncProxy)), startTime(0), state(0)
    {
        startTime = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()).count();
    }
    BSAsyncRequestBase(BSAsyncRequestBase&& other)
        : proxy(std::move(other.proxy)), startTime(other.startTime),
          name(std::move(other.name)), state(other.state) {}
private:
    bnet::AsyncOperationProxy proxy;
    long long startTime;
    BSFixedString name;
    unsigned state;
};
template<class Callback>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
    BSAsyncRequest(bnet::AsyncOperationProxy&& aAsyncProxy, Callback&& aCallback);
    BSAsyncRequest(BSAsyncRequest&& other);
private:
    Callback callback;
};
typedef std::function<void (BNetResult, unsigned long long, const BSCreation&)> RequestCallback;
// src: PC_PDB_2019 0x1425d10c0
template<> BSAsyncRequest<RequestCallback>::BSAsyncRequest(bnet::AsyncOperationProxy&& aAsyncProxy, RequestCallback&& aCallback)
    : BSAsyncRequestBase(std::move(aAsyncProxy)), callback(std::move(aCallback)) {}
}
}   // namespace ns_BSPlatform_BSAsyncRequest_ctor_BSCreationClubManager_3
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425d1160
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSAsyncRequest_ctor_BSCreationClubManager_4 {
#define _VARIADIC_MAX 10

template<class T, class Allocator> class BSTArray;
class BSFixedString {
public:
    BSFixedString();
    BSFixedString(BSFixedString&&);
    ~BSFixedString();
private:
    const char* data;
};
namespace bnet {
class AsyncOperationProxy {
public:
    AsyncOperationProxy(AsyncOperationProxy&& other) { bnet_AsyncOperationProxy_ctor_bnet_AsyncOperationProxy(other); }
    ~AsyncOperationProxy();
private:
    void bnet_AsyncOperationProxy_ctor_bnet_AsyncOperationProxy(AsyncOperationProxy& other);
    unsigned char observer[24];
    unsigned long long m_operationId;
};
}
namespace BSPlatform {
enum BNetResult : int;
class BSCreation;
struct BSExternalServerStatusInfo;
class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
protected:
    BSAsyncRequestBase(bnet::AsyncOperationProxy&& aAsyncProxy)
        : proxy(std::move(aAsyncProxy)), startTime(0), state(0)
    {
        startTime = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()).count();
    }
    BSAsyncRequestBase(BSAsyncRequestBase&& other)
        : proxy(std::move(other.proxy)), startTime(other.startTime),
          name(std::move(other.name)), state(other.state) {}
private:
    bnet::AsyncOperationProxy proxy;
    long long startTime;
    BSFixedString name;
    unsigned state;
};
template<class Callback>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
    BSAsyncRequest(bnet::AsyncOperationProxy&& aAsyncProxy, Callback&& aCallback);
    BSAsyncRequest(BSAsyncRequest&& other);
private:
    Callback callback;
};
typedef std::function<void (BNetResult, unsigned long long, int)> RequestCallback;
// src: PC_PDB_2019 0x1425d1160
template<> BSAsyncRequest<RequestCallback>::BSAsyncRequest(bnet::AsyncOperationProxy&& aAsyncProxy, RequestCallback&& aCallback)
    : BSAsyncRequestBase(std::move(aAsyncProxy)), callback(std::move(aCallback)) {}
}
}   // namespace ns_BSPlatform_BSAsyncRequest_ctor_BSCreationClubManager_4
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425d1200
namespace ns_BSTArray_bnet_VCCS_Fulfillment_EntitlementId_BSTArrayHeapAllocator_ctor {
namespace bnet { namespace VCCS { namespace Fulfillment {
enum EntitlementId : unsigned long long
{
    EntitlementId_Invalid = -1,
    EntitlementId_None = 0,
};
}}}

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator& allocator);
void BSTArrayBase_ctor(BSTArrayBase& base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator& allocator);
void BSTArrayBase_dtor(BSTArrayBase& base);
bool BSTArrayBase_InitialReserve(BSTArrayBase& base,
    const BSTArrayBase::IAllocatorFunctor& functor, unsigned int reserveSize,
    unsigned int itemSize);

// Delegate base construction and cleanup to the engine using the shared layouts.
class BSTArrayHeapStorage : public BSTArrayHeapAllocator
{
protected:
    BSTArrayHeapStorage() { BSTArrayHeapAllocator_ctor(*this); }
    ~BSTArrayHeapStorage() { BSTArrayHeapAllocator_dtor(*this); }
};

class BSTArrayStorageBase : public BSTArrayBase
{
protected:
    BSTArrayStorageBase() { BSTArrayBase_ctor(*this); }
    ~BSTArrayStorageBase() { BSTArrayBase_dtor(*this); }

    bool InitialReserve(const IAllocatorFunctor& functor, unsigned int reserveSize, unsigned int itemSize)
    {
        return BSTArrayBase_InitialReserve(*this, functor, reserveSize, itemSize);
    }
};

// The array's allocator functor for the length of one call.
template <class A> struct FunctorScope
{
    FunctorScope(A* apAllocator) : functor(apAllocator) {}
    ~FunctorScope() { functor.allocator = 0; }
    BSTArrayAllocatorFunctor<A> functor;
};

template <class T, class Allocator>
class BSTArray;

template <class T>
class BSTArray<T, BSTArrayHeapAllocator> : public BSTArrayHeapStorage, public BSTArrayStorageBase
{
public:
    explicit BSTArray(unsigned int aiReserveSize);
};

// src: PC_PDB_2019 0x1425d1200
template <>
BSTArray<bnet::VCCS::Fulfillment::EntitlementId, BSTArrayHeapAllocator>::BSTArray(unsigned int aiReserveSize)
{
    FunctorScope<BSTArrayHeapAllocator> scope(this);
    InitialReserve(scope.functor, aiReserveSize, sizeof(bnet::VCCS::Fulfillment::EntitlementId));
}
}   // namespace ns_BSTArray_bnet_VCCS_Fulfillment_EntitlementId_BSTArrayHeapAllocator_ctor

// @f4 0x1425d12d0
namespace ns_bnet_Callback_ctor_BSCreationClubManager {
extern const char string_2723[];
extern const char string_2722[];
bool bnet_impl_OnAssertFail(const char* expr, const char* file, const char* func, unsigned int line);

namespace bnet {

namespace VCCS { namespace Wallet { class Balance; } }

template <class T>
class UniquePtr
{
public:
    typedef void (*Deleter)(T*);

    UniquePtr() throw() : ptr(0), deleter(0) {}
    ~UniquePtr();

    T* ptr;             // 0x00
    Deleter deleter;    // 0x08
};

class HttpResponseInfo
{
public:
    HttpResponseInfo() throw() : code(-1), reserved(0), flag(false), tailValue(0), tailFlag(false) {}

    int64_t code;               // 0x00
    int64_t pad08;
    int64_t reserved;           // 0x10
    bool flag;                  // 0x18
    char body[0x220 - 0x19];
    int64_t tailValue;          // 0x250
    bool tailFlag;
    char tail[0x428 - 0x229];
};

class BaseCallback
{
public:
    virtual ~BaseCallback();
};

template <class R, class A>
class Callback : public BaseCallback
{
public:
    Callback(const Callback& other);

    uint64_t m_operationId;     // 0x08
    bool m_dataSet;             // 0x10
    R m_data;                   // 0x18
    int64_t m_error;            // 0x28
    A m_status;                 // 0x30
};

// src: PC_PDB_2019 0x1425d12d0
template <>
Callback<UniquePtr<VCCS::Wallet::Balance>, HttpResponseInfo>::Callback(const Callback& other)
    : m_operationId(other.m_operationId), m_dataSet(other.m_dataSet), m_error(0)
{
    bool ok = !m_dataSet;
    if (!ok && bnet_impl_OnAssertFail("!m_dataSet", string_2723, string_2722, 0x48))
        __debugbreak();
}

}
}   // namespace ns_bnet_Callback_ctor_BSCreationClubManager

// @f4 0x1425d1420
namespace ns_bnet_Callback_ctor_BSCreationClubManager_2 {
extern const char string_2723[];
extern const char string_2722[];
bool bnet_impl_OnAssertFail(const char* expr, const char* file, const char* func, unsigned int line);

namespace bnet {

namespace VCCS { namespace Catalog { class Item; } }

template <class T>
class UniquePtr
{
public:
    typedef void (*Deleter)(T*);

    UniquePtr() throw() : ptr(0), deleter(0) {}
    ~UniquePtr();

    T* ptr;             // 0x00
    Deleter deleter;    // 0x08
};

class HttpResponseInfo
{
public:
    HttpResponseInfo() throw() : code(-1), reserved(0), flag(false), tailValue(0), tailFlag(false) {}

    int64_t code;               // 0x00
    int64_t pad08;
    int64_t reserved;           // 0x10
    bool flag;                  // 0x18
    char body[0x220 - 0x19];
    int64_t tailValue;          // 0x250
    bool tailFlag;
    char tail[0x428 - 0x229];
};

class BaseCallback
{
public:
    virtual ~BaseCallback();
};

template <class R, class A>
class Callback : public BaseCallback
{
public:
    Callback(const Callback& other);

    uint64_t m_operationId;     // 0x08
    bool m_dataSet;             // 0x10
    R m_data;                   // 0x18
    int64_t m_error;            // 0x28
    A m_status;                 // 0x30
};

// src: PC_PDB_2019 0x1425d1420
template <>
Callback<UniquePtr<VCCS::Catalog::Item>, HttpResponseInfo>::Callback(const Callback& other)
    : m_operationId(other.m_operationId), m_dataSet(other.m_dataSet), m_error(0)
{
    bool ok = !m_dataSet;
    if (!ok && bnet_impl_OnAssertFail("!m_dataSet", string_2723, string_2722, 0x48))
        __debugbreak();
}

}
}   // namespace ns_bnet_Callback_ctor_BSCreationClubManager_2

// @f4 0x1425d1570
namespace ns_bnet_Callback_ctor_BSCreationClubManager_3 {
// src: PC_PDB_2019 0x1425d1570
// Callback copy constructor: store the Callback vtable, copy the two leading fields, leave the
// owning pointer empty, default-init the HttpResponseInfo string slots, and assert that the source
// did not have data set. Class name is unique per address (Q6).
extern void *bnet_Callback_vftable_13;
bool bnet_impl_OnAssertFail(const char *expr, const char *a, const char *b, int line);

struct __declspec(novtable) CallbackBase {
	__forceinline CallbackBase() {}
	virtual ~CallbackBase();
};

struct OwnedPtr {
	void *ptr;
	void *deleter;
	OwnedPtr() : ptr(0), deleter(0) {}
	~OwnedPtr();
};

struct Http {
	unsigned long long http_30;
	char pad_38[8];
	unsigned long long http_40;
	unsigned char http_48;
	char pad_49[0x207];
	unsigned long long http_250;
	unsigned char http_258;

	Http()
	{
		http_30 = 0xffffffffffffffffull;
		http_40 = 0;
		http_48 = 0;
		http_250 = 0;
		http_258 = 0;
	}
};

struct CallbackStub : CallbackBase {
	void *field_08;
	unsigned char m_dataSet;
	char pad_11[7];
	OwnedPtr owned;
	void *field_28;
	Http http;

	CallbackStub(const CallbackStub &other);
};

CallbackStub::CallbackStub(const CallbackStub &other)
	: field_08(other.field_08), m_dataSet(other.m_dataSet), field_28(0)
{
	const bool data_ok = !m_dataSet;
	if (!data_ok) {
		if (bnet_impl_OnAssertFail(
			    "!m_dataSet",
			    "In Callback copy constructor: Copy construction only valid before the data is set.",
			    "g:\\_f4\\code\\gamesln\\sdk\\bethesdanet\\bnet-sdk-cpp\\include\\Callback/Callback.h",
			    0x48))
			__debugbreak();
	}
}
}   // namespace ns_bnet_Callback_ctor_BSCreationClubManager_3

// @f4 0x1425d1720
namespace ns_bnet_CallbackBind_ctor_BSCreationClubManager {
struct Object
{
	void** pVtable;
	char pad08[0x440];
	unsigned __int64 u448;
	unsigned __int64 u450;
};

struct Source
{
	char pad00[0x448];
	unsigned __int64 u448;
	unsigned __int64 u450;
};

void bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_ctor(Object* apThis, Source* apOther);
extern void* bnet_CallbackBind_vftable_19[];

Object* bnet_CallbackBind_ctor_BSCreationClubManager(Object* apThis, Source* apOther)
{
	bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_ctor(apThis, apOther);
	apThis->pVtable = bnet_CallbackBind_vftable_19;
	apThis->u448 = apOther->u448;
	apThis->u450 = apOther->u450;
	return apThis;
}
}   // namespace ns_bnet_CallbackBind_ctor_BSCreationClubManager

// @f4 0x1425d1860
namespace ns_bnet_CallbackBind_ctor_BSCreationClubManager_2 {
extern "C" extern const void* bnet_CallbackBind_vftable_21[];

struct Obj {
    const void** vptr;
    uint64_t unk08[0x8a];
    uint64_t unk458;
    uint64_t unk460;
};

extern "C" void bnet_Callback_ctor_BSModsManager_2(Obj* self, Obj* other);

Obj* bnet_CallbackBind_ctor_BSCreationClubManager_2(Obj* self, Obj* other) {
    bnet_Callback_ctor_BSModsManager_2(self, other);
    self->vptr = bnet_CallbackBind_vftable_21;
    self->unk458 = other->unk458;
    self->unk460 = other->unk460;
    return self;
}
}   // namespace ns_bnet_CallbackBind_ctor_BSCreationClubManager_2

// @f4 0x1425d19a0
namespace ns_bnet_CallbackBind_ctor_BSCreationClubManager_3 {
extern "C" extern const void* bnet_CallbackBind_vftable_18[];

struct Obj {
    const void** vptr;
    uint64_t unk08[0x8a];
    uint64_t unk458;
    uint64_t unk460;
};

extern "C" void bnet_Callback_ctor_BSCreationClubManager(Obj* self, Obj* other);

Obj* bnet_CallbackBind_ctor_BSCreationClubManager_3(Obj* self, Obj* other) {
    bnet_Callback_ctor_BSCreationClubManager(self, other);
    self->vptr = bnet_CallbackBind_vftable_18;
    self->unk458 = other->unk458;
    self->unk460 = other->unk460;
    return self;
}
}   // namespace ns_bnet_CallbackBind_ctor_BSCreationClubManager_3

// @f4 0x1425d1ae0
namespace ns_bnet_CallbackBind_ctor_BSCreationClubManager_4 {
struct CatalogCallback
{
    const void* dispatch;
    void* request;
    bool dataSet;
    void* responseData;
    void* responseOwner;
    void* responseInfo;
    int64_t completionToken;
    void* completionContext;
    void* item;
    bool itemSet;
    uint8_t itemStorage[0x207];
    void* httpResponse;
    bool httpResponseSet;
    uint8_t httpResponseStorage[0x1ff];
};

struct CreationClubManager;
typedef void (*CatalogResponseHandler)();

struct CatalogCallbackBinding : CatalogCallback
{
    CreationClubManager* manager;
    CatalogResponseHandler handler;

    CatalogCallbackBinding* bnet_CallbackBind_ctor_BSCreationClubManager_4(const CatalogCallbackBinding& source);
};

extern const void* const bnet_CallbackBind_vftable_23[];
void bnet_Callback_ctor_BSCreationClubManager_2(CatalogCallback* callback, const CatalogCallback& source);

CatalogCallbackBinding* CatalogCallbackBinding::bnet_CallbackBind_ctor_BSCreationClubManager_4(const CatalogCallbackBinding& source)
{
    bnet_Callback_ctor_BSCreationClubManager_2(this, source);
    dispatch = bnet_CallbackBind_vftable_23;
    manager = source.manager;
    handler = source.handler;
    return this;
}
}   // namespace ns_bnet_CallbackBind_ctor_BSCreationClubManager_4

// @f4 0x1425d1c20
namespace ns_bnet_CallbackBind_ctor_BSCreationClubManager_5 {
extern "C" extern const void* bnet_CallbackBind_vftable_17[];

struct Obj {
    const void** vptr;
    uint64_t unk08[0x8a];
    uint64_t unk458;
    uint64_t unk460;
};

extern "C" void bnet_Callback_ctor_BSCreationClubManager_3(Obj* self, Obj* other);

Obj* bnet_CallbackBind_ctor_BSCreationClubManager_5(Obj* self, Obj* other) {
    bnet_Callback_ctor_BSCreationClubManager_3(self, other);
    self->vptr = bnet_CallbackBind_vftable_17;
    self->unk458 = other->unk458;
    self->unk460 = other->unk460;
    return self;
}
}   // namespace ns_bnet_CallbackBind_ctor_BSCreationClubManager_5

// @f4 0x1425d1d60
namespace ns_bnet_CallbackBind_ctor_BSCreationClubManager_6 {
extern "C" extern const void* bnet_CallbackBind_vftable_16[];

struct Obj {
    const void** vptr;
    uint64_t unk08[0x8a];
    uint64_t unk458;
    uint64_t unk460;
};

extern "C" void bnet_Callback_bnet_UniquePtr_bnet_UgcContent_bnet_HttpResponseInfo_ctor(Obj* self, Obj* other);

Obj* bnet_CallbackBind_ctor_BSCreationClubManager_6(Obj* self, Obj* other) {
    bnet_Callback_bnet_UniquePtr_bnet_UgcContent_bnet_HttpResponseInfo_ctor(self, other);
    self->vptr = bnet_CallbackBind_vftable_16;
    self->unk458 = other->unk458;
    self->unk460 = other->unk460;
    return self;
}
}   // namespace ns_bnet_CallbackBind_ctor_BSCreationClubManager_6

// @f4 0x1425d1ea0
namespace ns_bnet_CallbackBind_ctor_BSCreationClubManager_7 {
extern "C" extern const void* bnet_CallbackBind_vftable_24[];

struct Obj {
    const void** vptr;
    uint64_t unk08[0x8a];
    uint64_t unk458;
    uint64_t unk460;
};

extern "C" void bnet_Callback_ctor_BSModsManager_4(Obj* self, Obj* other);

Obj* bnet_CallbackBind_ctor_BSCreationClubManager_7(Obj* self, Obj* other) {
    bnet_Callback_ctor_BSModsManager_4(self, other);
    self->vptr = bnet_CallbackBind_vftable_24;
    self->unk458 = other->unk458;
    self->unk460 = other->unk460;
    return self;
}
}   // namespace ns_bnet_CallbackBind_ctor_BSCreationClubManager_7

// @f4 0x1425d1fe0
namespace ns_bnet_CallbackBind_ctor_BSCreationClubManager_8 {
extern "C" extern const void* bnet_CallbackBind_vftable_22[];

struct Obj {
    const void** vptr;
    uint64_t unk08[0x8a];
    uint64_t unk458;
    uint64_t unk460;
};

extern "C" void bnet_Callback_ctor_BSModsManager_5(Obj* self, Obj* other);

Obj* bnet_CallbackBind_ctor_BSCreationClubManager_8(Obj* self, Obj* other) {
    bnet_Callback_ctor_BSModsManager_5(self, other);
    self->vptr = bnet_CallbackBind_vftable_22;
    self->unk458 = other->unk458;
    self->unk460 = other->unk460;
    return self;
}
}   // namespace ns_bnet_CallbackBind_ctor_BSCreationClubManager_8
