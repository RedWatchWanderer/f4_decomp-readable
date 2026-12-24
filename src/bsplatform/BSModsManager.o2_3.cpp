// Functions of bsplatform/BSModsManager in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <functional>
#include <utility>
#include <vector>
#include <string.h>

// @f4 0x142580720
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSModsManager_GetAuthoredContentListAsync {
#define BSTARRAY_SPECIAL_MEMBERS
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern int32_t uiDefaultNumSearchResults_uValue_str;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void (*imp_Orphan_all_Container_base0_std_QEAAXXZ)(void*);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
extern void* BSPlatform_BSAsyncRequestBase_vftable[];
extern void* BSPlatform_BSAsyncRequest_vftable_4[];
extern const char string_2744[];
}

extern bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void* acctMgr, bool flag);
extern int32_t BSPlatform_GetBDKSortOrder(int32_t order);
extern int32_t BSPlatform_GetBDKSortType(int32_t order);
extern int32_t bnet_GetCurrentPlatform();
extern const char* bnet_PlatformEnumToString(int32_t platform);
extern void bnet_impl_detail_FixedString_Append_BSModsManager(void* fixedStr, const char* s);
extern const char* BSPlatform_GetProductName();
extern void bnet_impl_detail_FixedString_Append_BSModsManager_11(void* fixedStr, const char* s);
extern void BSPlatform_BSModsManager_OnGetAuthoredContentList();
extern void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool aligned);
extern void bnet_AsyncOperationProxy_ctor_bnet_AsyncOperationProxy(void* dstOp, void* srcOp);
extern void BSFixedString_ctor_void(void* str);
extern bool BSPlatform_BSBethesdaPlatform_AddRequest(void* platform, uint64_t reqId, void* req);
extern void BSPlatform_BSBNetLogger_SubmitRequestForLogging(uint64_t reqId, const char* name);
extern void bnet_impl_Observer_Release(void* op);

class DynamicMemoryManagementPol;

template <class T, int N, class Alloc>
class BSStringT {
public:
    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
    uint32_t pad0c;
    ~BSStringT();
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
};

template <class T, class Alloc = BSTArrayHeapAllocator>
class BSTArray : public Alloc, public BSTArrayBase {
public:
    BSTArray() : Alloc(), BSTArrayBase() {}
};

namespace bnet {

struct BNetVec {
    char* pBegin;
    char* pEnd;
    char* pCap;

    __forceinline BNetVec() : pBegin(0), pEnd(0), pCap(0) {}
    __forceinline ~BNetVec() {
        if (pBegin) {
            imp_Orphan_all_Container_base0_std_QEAAXXZ(this);
            bnet_impl_detail_ToValue_ctor_helper(pBegin);
            pBegin = 0;
            pEnd = 0;
            pCap = 0;
        }
    }
    __forceinline void Clear() {
        imp_Orphan_all_Container_base0_std_QEAAXXZ(this);
        pEnd = pBegin;
    }
};

template <int N>
struct FixedStringBuf {
    BNetVec vec;
    size_t len;
    char buf[N + 1];

    __forceinline FixedStringBuf() : vec(), len(0) {
        buf[0] = '\0';
        vec.Clear();
    }

    __forceinline void Clear() {
        len = 0;
        buf[0] = '\0';
        vec.Clear();
    }
};

namespace _detail {

class UgcFilterInfo {
public:
    uint8_t pad00[0x1180];
    FixedStringBuf<9> platformStr;
    FixedStringBuf<128> productStr;

    UgcFilterInfo();
protected:
    ~UgcFilterInfo();
};

} // namespace _detail

struct UgcPagedFilter : public _detail::UgcFilterInfo {
    int32_t iSortType;
    int32_t iSortOrder;
    int32_t iPage;
    int32_t iCount;

    __forceinline UgcPagedFilter(int32_t aSortType, int32_t aSortOrder, int32_t aPage, int32_t aCount)
        : _detail::UgcFilterInfo(), iSortType(aSortType), iSortOrder(aSortOrder), iPage(aPage), iCount(aCount) {}
};

} // namespace bnet

namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };
class BSUserContent;

struct BSSearchParams {
    int32_t iPage;
    int32_t iCount;
    int32_t eSearchOrder;
    uint32_t pad0c;
    BSStringT<char, -1, DynamicMemoryManagementPol> sSearchText;
    BSStringT<char, -1, DynamicMemoryManagementPol> sSearchAuthor;
    BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> Categories;

    BSSearchParams()
        : iPage(1), iCount(500), eSearchOrder(0), sSearchText(), sSearchAuthor(), Categories() {}
    ~BSSearchParams();
};

typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSUserContent, BSTArrayHeapAllocator>&)> Fn_1425811a0;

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
    Fn_1425811a0 kCallback;
    __forceinline void* operator new(size_t sz) {
        if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sz, 0, false);
    }
    void operator delete(void* p);
    Fn_1425811a0&& SetVtbl(Fn_1425811a0&& arCb) { vtbl = BSPlatform_BSAsyncRequest_vftable_4; return std::move(arCb); }
    BSAsyncRequest(const AsyncOp& arOp, Fn_1425811a0&& arCb)
        : BSAsyncRequestBase(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform {
    uint8_t pad00[0x0a];
    uint8_t bInitialized;
    uint8_t bEditor;
};

struct AccountMgr {
    uint8_t pad00[0x10];
    void* pSession;
    void* GetSession() const { return pSession; }
};

} // namespace BSPlatform

extern BSPlatform::AsyncOp bnet_Ugc_ListAuthoredContent_2(
    void* pSession,
    const bnet::UgcPagedFilter& arFilter,
    const BSPlatform::BaseCallback& arCallback);

namespace BSPlatform {

struct BSModsManager {
    Platform* pPlatform;
    AccountMgr* pAccountMgr;
    uint64_t GetAuthoredContentListAsync(Fn_1425811a0 aCallback);
};

// Submits the GetAuthoredContentListAsync request and registers its completion callback.
// src: PC_PDB_2019 0x142580720
uint64_t BSModsManager::GetAuthoredContentListAsync(Fn_1425811a0 aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pPlatform && pPlatform->bInitialized && pAccountMgr && BSPlatform_BSBNetAccountManager_IsLoggedIn(pAccountMgr, true)) {
        BSSearchParams searchParams;
        int32_t iMax = uiDefaultNumSearchResults_uValue_str;
        searchParams.iCount = (iMax > 0) ? iMax : 1;

        int32_t page = searchParams.iPage;
        int32_t order = searchParams.eSearchOrder;
        bnet::UgcPagedFilter filter(
            BSPlatform_GetBDKSortType(order),
            BSPlatform_GetBDKSortOrder(order),
            page,
            searchParams.iCount);

        if (!pPlatform->bEditor) {
            const char* pPlatformStr = bnet_PlatformEnumToString(bnet_GetCurrentPlatform());
            filter.platformStr.Clear();
            bnet_impl_detail_FixedString_Append_BSModsManager(&filter.platformStr, pPlatformStr);
        }

        const char* pProduct = BSPlatform_GetProductName();
        if (pProduct && *pProduct) {
            const char* pProduct2 = BSPlatform_GetProductName();
            filter.productStr.Clear();
            bnet_impl_detail_FixedString_Append_BSModsManager_11(&filter.productStr, pProduct2);
        }

        AsyncOp op = bnet_Ugc_ListAuthoredContent_2(
            pAccountMgr->GetSession(),
            filter,
            CallbackBind(this, (void(*)())BSPlatform_BSModsManager_OnGetAuthoredContentList));
        uiReqId = op.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest* pReq = new BSAsyncRequest(op, std::move(aCallback));
            BSPlatform_BSBethesdaPlatform_AddRequest(pPlatform, uiReqId, pReq);
            BSPlatform_BSBNetLogger_SubmitRequestForLogging(uiReqId, string_2744);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSModsManager_GetAuthoredContentListAsync
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142580c20
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSModsManager_GetSubscribedContentListAsync {
#define BSTARRAY_SPECIAL_MEMBERS
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern int32_t uiDefaultNumSearchResults_uValue_str;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void (*imp_Orphan_all_Container_base0_std_QEAAXXZ)(void*);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
extern void* BSPlatform_BSAsyncRequestBase_vftable[];
extern void* BSPlatform_BSAsyncRequest_vftable_4[];
extern const char string_2745[];
}

extern bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void* acctMgr, bool flag);
extern int32_t BSPlatform_GetBDKSortOrder(int32_t order);
extern int32_t BSPlatform_GetBDKSortType(int32_t order);
extern int32_t bnet_GetCurrentPlatform();
extern const char* bnet_PlatformEnumToString(int32_t platform);
extern void bnet_impl_detail_FixedString_Append_BSModsManager(void* fixedStr, const char* s);
extern const char* BSPlatform_GetProductName();
extern void bnet_impl_detail_FixedString_Append_BSModsManager_11(void* fixedStr, const char* s);
extern void BSPlatform_BSModsManager_OnGetSubscribedContentList();
extern void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool aligned);
extern void bnet_AsyncOperationProxy_ctor_bnet_AsyncOperationProxy(void* dstOp, void* srcOp);
extern void BSFixedString_ctor_void(void* str);
extern bool BSPlatform_BSBethesdaPlatform_AddRequest(void* platform, uint64_t reqId, void* req);
extern void BSPlatform_BSBNetLogger_SubmitRequestForLogging(uint64_t reqId, const char* name);
extern void bnet_impl_Observer_Release(void* op);

class DynamicMemoryManagementPol;

template <class T, int N, class Alloc>
class BSStringT {
public:
    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
    uint32_t pad0c;
    ~BSStringT();
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
};

template <class T, class Alloc = BSTArrayHeapAllocator>
class BSTArray : public Alloc, public BSTArrayBase {
public:
    BSTArray() : Alloc(), BSTArrayBase() {}
};

namespace bnet {

struct BNetVec {
    char* pBegin;
    char* pEnd;
    char* pCap;

    __forceinline BNetVec() : pBegin(0), pEnd(0), pCap(0) {}
    __forceinline ~BNetVec() {
        if (pBegin) {
            imp_Orphan_all_Container_base0_std_QEAAXXZ(this);
            bnet_impl_detail_ToValue_ctor_helper(pBegin);
            pBegin = 0;
            pEnd = 0;
            pCap = 0;
        }
    }
    __forceinline void Clear() {
        imp_Orphan_all_Container_base0_std_QEAAXXZ(this);
        pEnd = pBegin;
    }
};

template <int N>
struct FixedStringBuf {
    BNetVec vec;
    size_t len;
    char buf[N + 1];

    __forceinline FixedStringBuf() : vec(), len(0) {
        buf[0] = '\0';
        vec.Clear();
    }

    __forceinline void Clear() {
        len = 0;
        buf[0] = '\0';
        vec.Clear();
    }
};

namespace _detail {

class UgcFilterInfo {
public:
    uint8_t pad00[0x1180];
    FixedStringBuf<9> platformStr;
    FixedStringBuf<128> productStr;

    UgcFilterInfo();
protected:
    ~UgcFilterInfo();
};

} // namespace _detail

struct UgcPagedFilter : public _detail::UgcFilterInfo {
    FixedStringBuf<63> extraStr;
    int32_t iSortType;
    int32_t iSortOrder;
    int32_t iPage;
    int32_t iCount;

    __forceinline UgcPagedFilter(int32_t aSortType, int32_t aSortOrder, int32_t aPage, int32_t aCount)
        : _detail::UgcFilterInfo(), extraStr(), iSortType(aSortType), iSortOrder(aSortOrder), iPage(aPage), iCount(aCount) {}
};

} // namespace bnet

namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };
class BSUserContent;

struct BSSearchParams {
    int32_t iPage;
    int32_t iCount;
    int32_t eSearchOrder;
    uint32_t pad0c;
    BSStringT<char, -1, DynamicMemoryManagementPol> sSearchText;
    BSStringT<char, -1, DynamicMemoryManagementPol> sSearchAuthor;
    BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> Categories;

    BSSearchParams()
        : iPage(1), iCount(500), eSearchOrder(0), sSearchText(), sSearchAuthor(), Categories() {}
    ~BSSearchParams();
};

typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSUserContent, BSTArrayHeapAllocator>&)> Fn_1425811a0;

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
    Fn_1425811a0 kCallback;
    __forceinline void* operator new(size_t sz) {
        if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sz, 0, false);
    }
    void operator delete(void* p);
    Fn_1425811a0&& SetVtbl(Fn_1425811a0&& arCb) { vtbl = BSPlatform_BSAsyncRequest_vftable_4; return std::move(arCb); }
    BSAsyncRequest(const AsyncOp& arOp, Fn_1425811a0&& arCb)
        : BSAsyncRequestBase(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform {
    uint8_t pad00[0x0a];
    uint8_t bInitialized;
    uint8_t bEditor;
};

struct AccountMgr {
    uint8_t pad00[0x10];
    void* pSession;
    void* GetSession() const { return pSession; }
};

} // namespace BSPlatform

extern BSPlatform::AsyncOp bnet_Ugc_ListSubscribed_2(
    void* pSession,
    const bnet::UgcPagedFilter& arFilter,
    const BSPlatform::BaseCallback& arCallback);

namespace BSPlatform {

struct BSModsManager {
    Platform* pPlatform;
    AccountMgr* pAccountMgr;
    uint64_t GetSubscribedContentListAsync(Fn_1425811a0 aCallback);
};

// Submits GetSubscribedContentListAsync request and registers its completion callback.
// src: PC_PDB_2019 0x142580c20
uint64_t BSModsManager::GetSubscribedContentListAsync(Fn_1425811a0 aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pPlatform && pPlatform->bInitialized && pAccountMgr && BSPlatform_BSBNetAccountManager_IsLoggedIn(pAccountMgr, true)) {
        BSSearchParams searchParams;
        int32_t iMax = uiDefaultNumSearchResults_uValue_str;
        searchParams.iCount = (iMax > 0) ? iMax : 1;

        int32_t page = searchParams.iPage;
        int32_t order = searchParams.eSearchOrder;
        bnet::UgcPagedFilter filter(
            BSPlatform_GetBDKSortType(order),
            BSPlatform_GetBDKSortOrder(order),
            page,
            searchParams.iCount);

        if (!pPlatform->bEditor) {
            const char* pPlatformStr = bnet_PlatformEnumToString(bnet_GetCurrentPlatform());
            filter.platformStr.Clear();
            bnet_impl_detail_FixedString_Append_BSModsManager(&filter.platformStr, pPlatformStr);
        }

        const char* pProduct = BSPlatform_GetProductName();
        if (pProduct && *pProduct) {
            const char* pProduct2 = BSPlatform_GetProductName();
            filter.productStr.Clear();
            bnet_impl_detail_FixedString_Append_BSModsManager_11(&filter.productStr, pProduct2);
        }

        AsyncOp op = bnet_Ugc_ListSubscribed_2(
            pAccountMgr->GetSession(),
            filter,
            CallbackBind(this, (void(*)())BSPlatform_BSModsManager_OnGetSubscribedContentList));
        uiReqId = op.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest* pReq = new BSAsyncRequest(op, std::move(aCallback));
            BSPlatform_BSBethesdaPlatform_AddRequest(pPlatform, uiReqId, pReq);
            BSPlatform_BSBNetLogger_SubmitRequestForLogging(uiReqId, string_2745);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSModsManager_GetSubscribedContentListAsync
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425811a0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSModsManager_GetFollowedContentListAsync {
#define BSTARRAY_SPECIAL_MEMBERS
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern int32_t uiDefaultNumSearchResults_uValue_str;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void (*imp_Orphan_all_Container_base0_std_QEAAXXZ)(void*);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
extern void* BSPlatform_BSAsyncRequestBase_vftable[];
extern void* BSPlatform_BSAsyncRequest_vftable_4[];
extern const char string_2746[];
}

extern bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void* acctMgr, bool flag);
extern int32_t BSPlatform_GetBDKSortOrder(int32_t order);
extern int32_t BSPlatform_GetBDKSortType(int32_t order);
extern int32_t bnet_GetCurrentPlatform();
extern const char* bnet_PlatformEnumToString(int32_t platform);
extern void bnet_impl_detail_FixedString_Append_BSModsManager(void* fixedStr, const char* s);
extern const char* BSPlatform_GetProductName();
extern void bnet_impl_detail_FixedString_Append_BSModsManager_11(void* fixedStr, const char* s);
extern void BSPlatform_BSModsManager_OnGetFollowedContentList();
extern void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool aligned);
extern void bnet_AsyncOperationProxy_ctor_bnet_AsyncOperationProxy(void* dstOp, void* srcOp);
extern void BSFixedString_ctor_void(void* str);
extern bool BSPlatform_BSBethesdaPlatform_AddRequest(void* platform, uint64_t reqId, void* req);
extern void BSPlatform_BSBNetLogger_SubmitRequestForLogging(uint64_t reqId, const char* name);
extern void bnet_impl_Observer_Release(void* op);

class DynamicMemoryManagementPol;

template <class T, int N, class Alloc>
class BSStringT {
public:
    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
    uint32_t pad0c;
    ~BSStringT();
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
};

template <class T, class Alloc = BSTArrayHeapAllocator>
class BSTArray : public Alloc, public BSTArrayBase {
public:
    BSTArray() : Alloc(), BSTArrayBase() {}
};

namespace bnet {

struct BNetVec {
    char* pBegin;
    char* pEnd;
    char* pCap;

    __forceinline BNetVec() : pBegin(0), pEnd(0), pCap(0) {}
    __forceinline ~BNetVec() {
        if (pBegin) {
            imp_Orphan_all_Container_base0_std_QEAAXXZ(this);
            bnet_impl_detail_ToValue_ctor_helper(pBegin);
            pBegin = 0;
            pEnd = 0;
            pCap = 0;
        }
    }
    __forceinline void Clear() {
        imp_Orphan_all_Container_base0_std_QEAAXXZ(this);
        pEnd = pBegin;
    }
};

template <int N>
struct FixedStringBuf {
    BNetVec vec;
    size_t len;
    char buf[N + 1];

    __forceinline FixedStringBuf() : vec(), len(0) {
        buf[0] = '\0';
        vec.Clear();
    }

    __forceinline void Clear() {
        len = 0;
        buf[0] = '\0';
        vec.Clear();
    }
};

namespace _detail {

class UgcFilterInfo {
public:
    uint8_t pad00[0x1180];
    FixedStringBuf<9> platformStr;
    FixedStringBuf<128> productStr;

    UgcFilterInfo();
protected:
    ~UgcFilterInfo();
};

} // namespace _detail

struct UgcPagedFilter : public _detail::UgcFilterInfo {
    FixedStringBuf<63> extraStr;
    int32_t iSortType;
    int32_t iSortOrder;
    int32_t iPage;
    int32_t iCount;

    __forceinline UgcPagedFilter(int32_t aSortType, int32_t aSortOrder, int32_t aPage, int32_t aCount)
        : _detail::UgcFilterInfo(), extraStr(), iSortType(aSortType), iSortOrder(aSortOrder), iPage(aPage), iCount(aCount) {}
};

} // namespace bnet

namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };
class BSUserContent;

struct BSSearchParams {
    int32_t iPage;
    int32_t iCount;
    int32_t eSearchOrder;
    uint32_t pad0c;
    BSStringT<char, -1, DynamicMemoryManagementPol> sSearchText;
    BSStringT<char, -1, DynamicMemoryManagementPol> sSearchAuthor;
    BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> Categories;

    BSSearchParams()
        : iPage(1), iCount(500), eSearchOrder(0), sSearchText(), sSearchAuthor(), Categories() {}
    ~BSSearchParams();
};

typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSUserContent, BSTArrayHeapAllocator>&)> Fn_1425811a0;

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
    Fn_1425811a0 kCallback;
    __forceinline void* operator new(size_t sz) {
        if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sz, 0, false);
    }
    void operator delete(void* p);
    Fn_1425811a0&& SetVtbl(Fn_1425811a0&& arCb) { vtbl = BSPlatform_BSAsyncRequest_vftable_4; return std::move(arCb); }
    BSAsyncRequest(const AsyncOp& arOp, Fn_1425811a0&& arCb)
        : BSAsyncRequestBase(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform {
    uint8_t pad00[0x0a];
    uint8_t bInitialized;
    uint8_t bEditor;
};

struct AccountMgr {
    uint8_t pad00[0x10];
    void* pSession;
    void* GetSession() const { return pSession; }
};

} // namespace BSPlatform

extern BSPlatform::AsyncOp bnet_Ugc_ListFollowed_2(
    void* pSession,
    const bnet::UgcPagedFilter& arFilter,
    const BSPlatform::BaseCallback& arCallback);

namespace BSPlatform {

struct BSModsManager {
    Platform* pPlatform;
    AccountMgr* pAccountMgr;
    uint64_t GetFollowedContentListAsync(Fn_1425811a0 aCallback);
};

// Submits GetFollowedContentListAsync request and registers its completion callback.
// src: PC_PDB_2019 0x1425811a0
uint64_t BSModsManager::GetFollowedContentListAsync(Fn_1425811a0 aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pPlatform && pPlatform->bInitialized && pAccountMgr && BSPlatform_BSBNetAccountManager_IsLoggedIn(pAccountMgr, true)) {
        BSSearchParams searchParams;
        int32_t iMax = uiDefaultNumSearchResults_uValue_str;
        searchParams.iCount = (iMax > 0) ? iMax : 1;

        int32_t page = searchParams.iPage;
        int32_t order = searchParams.eSearchOrder;
        bnet::UgcPagedFilter filter(
            BSPlatform_GetBDKSortType(order),
            BSPlatform_GetBDKSortOrder(order),
            page,
            searchParams.iCount);

        if (!pPlatform->bEditor) {
            const char* pPlatformStr = bnet_PlatformEnumToString(bnet_GetCurrentPlatform());
            filter.platformStr.Clear();
            bnet_impl_detail_FixedString_Append_BSModsManager(&filter.platformStr, pPlatformStr);
        }

        const char* pProduct = BSPlatform_GetProductName();
        if (pProduct && *pProduct) {
            const char* pProduct2 = BSPlatform_GetProductName();
            filter.productStr.Clear();
            bnet_impl_detail_FixedString_Append_BSModsManager_11(&filter.productStr, pProduct2);
        }

        AsyncOp op = bnet_Ugc_ListFollowed_2(
            pAccountMgr->GetSession(),
            filter,
            CallbackBind(this, (void(*)())BSPlatform_BSModsManager_OnGetFollowedContentList));
        uiReqId = op.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest* pReq = new BSAsyncRequest(op, std::move(aCallback));
            BSPlatform_BSBethesdaPlatform_AddRequest(pPlatform, uiReqId, pReq);
            BSPlatform_BSBNetLogger_SubmitRequestForLogging(uiReqId, string_2746);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSModsManager_GetFollowedContentListAsync
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142583a70
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSPlatform_BSModsManager_OnGetSubscribedContentList {
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x142583a70
// BSPlatform::BSModsManager::OnGetSubscribedContentList

namespace bnet {
enum BNetError : uint64_t { Success };
class HttpResponseInfo;
class User {
public:
    const char* bnet_User_GetUsername() const;
};

template <class T>
class UniquePtr {
public:
    T* m_ptr;
    void (*m_deleter)(T*);
};

template <size_t N>
struct FixedString {
    std::vector<char> m_dynamicBuffer;
    size_t m_length;
    char m_buffer[N];

    const char* c_str() const
    {
        return m_dynamicBuffer.capacity() ? m_dynamicBuffer.data() : m_buffer;
    }
};

template <class T, size_t Bytes>
struct FixedVector : std::vector<T> {
    size_t m_size;
    unsigned char m_buffer[Bytes];

    const T* begin() const
    {
        return this->empty() ? reinterpret_cast<const T*>(m_buffer) : this->data();
    }

    const T* end() const
    {
        if (!this->empty())
            return this->data() + m_size;
        return reinterpret_cast<const T*>(m_buffer) + m_size;
    }
};

class MediaImage;
class MediaLink;
class UgcReleaseNote;
namespace VCCS { class Price; }
enum Platform : int;

class UgcContent {
public:
    FixedString<10> m_contentId;
    FixedString<128> m_name;
    FixedString<512> m_description;
    FixedString<128> m_product;
    FixedString<33> m_published;
    FixedString<33> m_updated;
    FixedVector<FixedString<64>, 40 * sizeof(FixedString<64>)> m_categories;
    FixedVector<FixedString<10>, 16 * sizeof(FixedString<10>)> m_requiredMods;
    FixedVector<FixedString<128>, 16 * sizeof(FixedString<128>)> m_requiredDlc;
    FixedString<50> m_language;
    FixedVector<Platform, 10 * sizeof(Platform)> m_platforms;
    int m_entitlementId;
    FixedString<40> m_authorId;
    FixedString<64> m_username;
    int m_projectId;
    int m_branchId;
    int m_version;
    uint64_t m_fileSize;
    FixedString<256> m_urlPreview;
    uint64_t m_previewSize;
    int m_viewCount;
    int m_followerCount;
    int m_likeCount;
    float m_rating;
    int m_ratingCount;
    bool m_isPublished;
    bool m_isSubscribed;
    bool m_isPublic;
    bool m_canBeMarkedPublic;
    FixedString<33> m_canBeMarkedPublicDate;
    bool m_isWip;
    int m_downloadCount;
    int m_weekDownloadCount;
    bool m_isBrief;
    FixedVector<MediaImage, 0x3160> m_mediaImages;
    FixedVector<MediaLink, 0x1180> m_mediaLinks;
    FixedVector<UgcReleaseNote, 0x1fe0> m_releaseNotes;
    FixedVector<Platform, 10 * sizeof(Platform)> m_publicPlatforms;
    FixedVector<Platform, 10 * sizeof(Platform)> m_privatePlatforms;
    bool m_cc_isCreationClubContent;
    int m_cc_catalogItemId;
    FixedVector<VCCS::Price, 0x3880> m_priceList;
    bool m_isBundle;
};
static_assert(sizeof(UgcContent) == 0xbfe0, "UGC element stride");

class UgcPagedContentListResult {
public:
    UniquePtr<FixedVector<UgcContent, 25 * sizeof(UgcContent)> > m_ugcContents;
};
}

template <class T, class Alloc>
class BSTArray : public Alloc, public BSTArrayBase {
public:
    uint32_t Add(T&& item);
    void clear()
    {
        if (this->data) {
            if (this->size) {
                T* p = static_cast<T*>(this->data);
                for (size_t i = this->size; i != 0; --i, ++p)
                    p->~T();
            }
            this->Deallocate();
            this->size = 0;
        }
    }
    ~BSTArray() { clear(); }
    BSTArray() {}
};

namespace BSPlatform {
enum BNetResult { BNET_SUCCESS };

BNetResult GetBNetResult(bnet::BNetError e);

struct ContentString {
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

struct BNetImage {
    ContentString sImageURL;
    uint64_t uiImageSize;
};

enum BNetPlatform : int;

class BSUserContent {
public:
    BSUserContent(const bnet::UgcContent& content);
    ~BSUserContent();
    enum DLC : int;
    class ReleaseNote;
    bool bIsBrief;
    ContentString sTitle, sDescription, sAuthorName, sAuthorId, sContentId;
    int iContentId, iEntitlementId;
    bool bIsPublished, bIsPublic, bIsWIP;
    ContentString sLastUpdated;
    int iProjectId, iBranchId, iVersion;
    uint64_t uiFileSize;
    float fRating;
    int iRatingCount, iViewCount, iLikeCount, iFollowerCount;
    int iTotalDownloadCount, iWeekDownloadCount;
    BNetImage PreviewImage;
    BSTArray<BNetImage, BSTArrayHeapAllocator> DetailedImages;
    BSTArray<BNetPlatform, BSTArrayHeapAllocator> Platforms;
    BSTArray<ContentString, BSTArrayHeapAllocator> Categories, RequiredMods;
    BSTArray<DLC, BSTArrayHeapAllocator> RequiredDLC;
    BSTArray<ReleaseNote, BSTArrayHeapAllocator> ReleaseNotes;
};

class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
    struct {
        void* m_observable;
        bnet::BNetError m_terminationState;
        void* m_mutex;
        uint64_t m_operationId;
    } asyncProxy;
    int64_t iCreateTime;
    const char* sName;
    uint32_t uNameCrc32;
};

template <class F>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
    F callback;     // +0x40
};

class BSBethesdaPlatform;

class BSBNetAccountManager {
public:
    const bnet::User& GetBNetUser() const { return *upUser.m_ptr; }
    bool IsLoggedIn(bool b) const;
    BSBethesdaPlatform* pParent;
    int iEntitlementsProductId;
    bnet::UniquePtr<bnet::User> upUser;
};

class BSModsManager;

class BSBethesdaPlatform {
    friend class BSModsManager;
    BSAsyncRequestBase* GetRequest(uint64_t id) const;
public:
    virtual ~BSBethesdaPlatform();
    bool DeleteRequest(uint64_t id);
    struct SingletonBase {} singleton;
    bool bEnablePlatform;
    bool bInitialized;
    bool bEditor;
};

class BSBNetLogger {
public:
    static void SubmitResponseForLogging(uint64_t id, bnet::BNetError e, const bnet::HttpResponseInfo& r);
};

}

bool BSstrempty(const char* s);
extern const char string_2;

namespace BSPlatform {

class BSModsManager {
private:
    static bool IsValidForCurrentPlatform(const bnet::UgcContent& c);
    void OnGetSubscribedContentList(uint64_t aOperationId, bnet::UniquePtr<bnet::UgcPagedContentListResult>&& aspResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);

    BSBethesdaPlatform* pParent;
    BSBNetAccountManager* pAccountManager;
};

void BSModsManager::OnGetSubscribedContentList(uint64_t aOperationId, bnet::UniquePtr<bnet::UgcPagedContentListResult>&& aspResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo)
{
    typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSUserContent, BSTArrayHeapAllocator>&)> Callback;
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);
    BSAsyncRequestBase* pRequest = pParent->GetRequest(aOperationId);
    if (pRequest) {
        BSAsyncRequest<Callback>* pAsync = dynamic_cast<BSAsyncRequest<Callback>*>(pRequest);
        if (pAsync) {
            BNetResult result = GetBNetResult(aeErrorCode);
            BSTArray<BSUserContent, BSTArrayHeapAllocator> contentList;
            if (result == BNET_SUCCESS && aspResult.m_ptr && aspResult.m_ptr->m_ugcContents.m_ptr) {
                const char* user = pAccountManager->IsLoggedIn(true) ? pAccountManager->GetBNetUser().bnet_User_GetUsername() : &string_2;
                for (const bnet::UgcContent* it = aspResult.m_ptr->m_ugcContents.m_ptr->begin(); it != aspResult.m_ptr->m_ugcContents.m_ptr->end(); ++it) {
                    if (!pParent->bEditor && !IsValidForCurrentPlatform(*it))
                        continue;
                    if (!it->m_isPublic) {
                        if (BSstrempty(user))
                            continue;
                        const char* name = it->m_username.c_str();
                        if (strcmp(name, user) != 0)
                            continue;
                    }
                    contentList.Add(BSUserContent(*it));
                }
            }
            if (pAsync->callback)
                pAsync->callback(result, aOperationId, contentList);
        }
        pParent->DeleteRequest(aOperationId);
    }
}
}
}   // namespace ns_BSPlatform_BSModsManager_OnGetSubscribedContentList
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142583d00
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSPlatform_BSModsManager_OnGetFollowedContentList {
// twin propagate: copied from matched 0x142583a70 (byte-identical normalised body), references renamed positionally
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x142583a70
// BSPlatform::BSModsManager::OnGetFollowedContentList

namespace bnet {
enum BNetError : uint64_t { Success };
class HttpResponseInfo;
class User {
public:
    const char* bnet_User_GetUsername() const;
};

template <class T>
class UniquePtr {
public:
    T* m_ptr;
    void (*m_deleter)(T*);
};

template <size_t N>
struct FixedString {
    std::vector<char> m_dynamicBuffer;
    size_t m_length;
    char m_buffer[N];

    const char* c_str() const
    {
        return m_dynamicBuffer.capacity() ? m_dynamicBuffer.data() : m_buffer;
    }
};

template <class T, size_t Bytes>
struct FixedVector : std::vector<T> {
    size_t m_size;
    unsigned char m_buffer[Bytes];

    const T* begin() const
    {
        return this->empty() ? reinterpret_cast<const T*>(m_buffer) : this->data();
    }

    const T* end() const
    {
        if (!this->empty())
            return this->data() + m_size;
        return reinterpret_cast<const T*>(m_buffer) + m_size;
    }
};

class MediaImage;
class MediaLink;
class UgcReleaseNote;
namespace VCCS { class Price; }
enum Platform : int;

class UgcContent {
public:
    FixedString<10> m_contentId;
    FixedString<128> m_name;
    FixedString<512> m_description;
    FixedString<128> m_product;
    FixedString<33> m_published;
    FixedString<33> m_updated;
    FixedVector<FixedString<64>, 40 * sizeof(FixedString<64>)> m_categories;
    FixedVector<FixedString<10>, 16 * sizeof(FixedString<10>)> m_requiredMods;
    FixedVector<FixedString<128>, 16 * sizeof(FixedString<128>)> m_requiredDlc;
    FixedString<50> m_language;
    FixedVector<Platform, 10 * sizeof(Platform)> m_platforms;
    int m_entitlementId;
    FixedString<40> m_authorId;
    FixedString<64> m_username;
    int m_projectId;
    int m_branchId;
    int m_version;
    uint64_t m_fileSize;
    FixedString<256> m_urlPreview;
    uint64_t m_previewSize;
    int m_viewCount;
    int m_followerCount;
    int m_likeCount;
    float m_rating;
    int m_ratingCount;
    bool m_isPublished;
    bool m_isSubscribed;
    bool m_isPublic;
    bool m_canBeMarkedPublic;
    FixedString<33> m_canBeMarkedPublicDate;
    bool m_isWip;
    int m_downloadCount;
    int m_weekDownloadCount;
    bool m_isBrief;
    FixedVector<MediaImage, 0x3160> m_mediaImages;
    FixedVector<MediaLink, 0x1180> m_mediaLinks;
    FixedVector<UgcReleaseNote, 0x1fe0> m_releaseNotes;
    FixedVector<Platform, 10 * sizeof(Platform)> m_publicPlatforms;
    FixedVector<Platform, 10 * sizeof(Platform)> m_privatePlatforms;
    bool m_cc_isCreationClubContent;
    int m_cc_catalogItemId;
    FixedVector<VCCS::Price, 0x3880> m_priceList;
    bool m_isBundle;
};
static_assert(sizeof(UgcContent) == 0xbfe0, "UGC element stride");

class UgcPagedContentListResult {
public:
    UniquePtr<FixedVector<UgcContent, 25 * sizeof(UgcContent)> > m_ugcContents;
};
}

template <class T, class Alloc>
class BSTArray : public Alloc, public BSTArrayBase {
public:
    uint32_t Add(T&& item);
    void clear()
    {
        if (this->data) {
            if (this->size) {
                T* p = static_cast<T*>(this->data);
                for (size_t i = this->size; i != 0; --i, ++p)
                    p->~T();
            }
            this->Deallocate();
            this->size = 0;
        }
    }
    ~BSTArray() { clear(); }
    BSTArray() {}
};

namespace BSPlatform {
enum BNetResult { BNET_SUCCESS };

BNetResult GetBNetResult(bnet::BNetError e);

struct ContentString {
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

struct BNetImage {
    ContentString sImageURL;
    uint64_t uiImageSize;
};

enum BNetPlatform : int;

class BSUserContent {
public:
    BSUserContent(const bnet::UgcContent& content);
    ~BSUserContent();
    enum DLC : int;
    class ReleaseNote;
    bool bIsBrief;
    ContentString sTitle, sDescription, sAuthorName, sAuthorId, sContentId;
    int iContentId, iEntitlementId;
    bool bIsPublished, bIsPublic, bIsWIP;
    ContentString sLastUpdated;
    int iProjectId, iBranchId, iVersion;
    uint64_t uiFileSize;
    float fRating;
    int iRatingCount, iViewCount, iLikeCount, iFollowerCount;
    int iTotalDownloadCount, iWeekDownloadCount;
    BNetImage PreviewImage;
    BSTArray<BNetImage, BSTArrayHeapAllocator> DetailedImages;
    BSTArray<BNetPlatform, BSTArrayHeapAllocator> Platforms;
    BSTArray<ContentString, BSTArrayHeapAllocator> Categories, RequiredMods;
    BSTArray<DLC, BSTArrayHeapAllocator> RequiredDLC;
    BSTArray<ReleaseNote, BSTArrayHeapAllocator> ReleaseNotes;
};

class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
    struct {
        void* m_observable;
        bnet::BNetError m_terminationState;
        void* m_mutex;
        uint64_t m_operationId;
    } asyncProxy;
    int64_t iCreateTime;
    const char* sName;
    uint32_t uNameCrc32;
};

template <class F>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
    F callback;     // +0x40
};

class BSBethesdaPlatform;

class BSBNetAccountManager {
public:
    const bnet::User& GetBNetUser() const { return *upUser.m_ptr; }
    bool IsLoggedIn(bool b) const;
    BSBethesdaPlatform* pParent;
    int iEntitlementsProductId;
    bnet::UniquePtr<bnet::User> upUser;
};

class BSModsManager;

class BSBethesdaPlatform {
    friend class BSModsManager;
    BSAsyncRequestBase* GetRequest(uint64_t id) const;
public:
    virtual ~BSBethesdaPlatform();
    bool DeleteRequest(uint64_t id);
    struct SingletonBase {} singleton;
    bool bEnablePlatform;
    bool bInitialized;
    bool bEditor;
};

class BSBNetLogger {
public:
    static void SubmitResponseForLogging(uint64_t id, bnet::BNetError e, const bnet::HttpResponseInfo& r);
};

}

bool BSstrempty(const char* s);
extern const char string_2;

namespace BSPlatform {

class BSModsManager {
private:
    static bool IsValidForCurrentPlatform(const bnet::UgcContent& c);
    void OnGetFollowedContentList(uint64_t aOperationId, bnet::UniquePtr<bnet::UgcPagedContentListResult>&& aspResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);

    BSBethesdaPlatform* pParent;
    BSBNetAccountManager* pAccountManager;
};

void BSModsManager::OnGetFollowedContentList(uint64_t aOperationId, bnet::UniquePtr<bnet::UgcPagedContentListResult>&& aspResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo)
{
    typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSUserContent, BSTArrayHeapAllocator>&)> Callback;
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);
    BSAsyncRequestBase* pRequest = pParent->GetRequest(aOperationId);
    if (pRequest) {
        BSAsyncRequest<Callback>* pAsync = dynamic_cast<BSAsyncRequest<Callback>*>(pRequest);
        if (pAsync) {
            BNetResult result = GetBNetResult(aeErrorCode);
            BSTArray<BSUserContent, BSTArrayHeapAllocator> contentList;
            if (result == BNET_SUCCESS && aspResult.m_ptr && aspResult.m_ptr->m_ugcContents.m_ptr) {
                const char* user = pAccountManager->IsLoggedIn(true) ? pAccountManager->GetBNetUser().bnet_User_GetUsername() : &string_2;
                for (const bnet::UgcContent* it = aspResult.m_ptr->m_ugcContents.m_ptr->begin(); it != aspResult.m_ptr->m_ugcContents.m_ptr->end(); ++it) {
                    if (!pParent->bEditor && !IsValidForCurrentPlatform(*it))
                        continue;
                    if (!it->m_isPublic) {
                        if (BSstrempty(user))
                            continue;
                        const char* name = it->m_username.c_str();
                        if (strcmp(name, user) != 0)
                            continue;
                    }
                    contentList.Add(BSUserContent(*it));
                }
            }
            if (pAsync->callback)
                pAsync->callback(result, aOperationId, contentList);
        }
        pParent->DeleteRequest(aOperationId);
    }
}
}
}   // namespace ns_BSPlatform_BSModsManager_OnGetFollowedContentList
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142583f90
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSPlatform_BSModsManager_OnGetFeaturedContentList {
#define BSTARRAY_SPECIAL_MEMBERS

bool BSstrempty(const char* apStr);

template <class T, int N, class AllocPolicy>
class BSStringT;

class DynamicMemoryManagementPol;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (this->data) {
            if (this->size != 0) {
                T* item = static_cast<T*>(this->data);
                for (size_t i = this->size; i > 0; --i) {
                    item->~T();
                    ++item;
                }
            }
            Allocator::Deallocate();
            this->size = 0;
        }
    }

    uint32_t Add(T&& arItem);
};

namespace bnet {
    enum BNetError : __int64 {
        BNetError_None = 0
    };

    class HttpResponseInfo;

    namespace _impl {
        template <class T>
        class StdAllocator {
        public:
            typedef T value_type;
            typedef T* pointer;
            typedef const T* const_pointer;
            typedef T& reference;
            typedef const T& const_reference;
            typedef size_t size_type;
            typedef ptrdiff_t difference_type;

            template <class U>
            struct rebind {
                typedef StdAllocator<U> other;
            };

            StdAllocator() {}
            template <class U>
            StdAllocator(const StdAllocator<U>&) {}

            pointer allocate(size_type n) { return static_cast<pointer>(::operator new(n * sizeof(T))); }
            void deallocate(pointer p, size_type) { ::operator delete(p); }
            void construct(pointer p, const T& val) { ::new (static_cast<void*>(p)) T(val); }
            void destroy(pointer p) { p->~T(); }
        };

        template <int N, int A, int B, class Alloc>
        class FixedString {
        public:
            const char* c_str() const {
                return (m_heap.capacity() != 0) ? m_heap.data() : m_inlineBuffer;
            }

            std::vector<char, Alloc> m_heap;
            size_t m_size;
            char m_inlineBuffer[N];
        };

        template <class T, int N, int A, class Alloc>
        class FixedVector {
        public:
            const T* begin() const {
                return (!m_heap.empty()) ? m_heap.data() : m_inlineBuffer;
            }

            const T* end() const {
                const T* p = m_heap.data();
                const size_t n = m_size;
                return (!m_heap.empty()) ? (p + n) : (m_inlineBuffer + n);
            }

            std::vector<T, Alloc> m_heap;
            size_t m_size;
            T m_inlineBuffer[N];
        };
    }

    template <class T>
    class UniquePtr {
    public:
        T* Get() const { return m_ptr; }
        T* operator->() const { return m_ptr; }
        operator bool() const { return m_ptr != 0; }

        T* m_ptr;
        void (*m_deleter)(T*);
    };

    class UgcContent {
    public:
        uint8_t contentPrefix[0x2170];
        _impl::FixedString<384, 1, 1, _impl::StdAllocator<char> > authorName;
        uint8_t middleFields[0x2326 - (0x2170 + 0x20 + 384)];
        bool bPublished;
        uint8_t trailingFields[0xbfe0 - 0x2327];
    };
}

namespace BSPlatform {
    enum BNetResult {
        BNetResult_Success = 0
    };

    class BSUserContent {
    public:
        BSUserContent(const bnet::UgcContent& arContent);
        ~BSUserContent();

        uint8_t contentData[0x158];
    };

    class BSAsyncRequestBase {
    public:
        virtual ~BSAsyncRequestBase();

        uint8_t requestState[0x38];
    };

    template <class CallbackT>
    class BSAsyncRequest : public BSAsyncRequestBase {
    public:
        CallbackT callback;
    };

    class BSModsManager;

    class BSBethesdaPlatform {
        friend class BSModsManager;
    private:
        BSAsyncRequestBase* GetRequest(unsigned __int64 aOperationId) const;
    public:
        bool DeleteRequest(unsigned __int64 aOperationId);

        uint8_t platformHeader[0xb];
        bool bIgnorePlatformCheck;
    };

    class BSBNetSession {
    public:
        const char* bnet_User_GetUsername() const;
    };

    class BSBNetAccountManager {
    public:
        bool IsLoggedIn(bool abCheckSession) const;
        BSBNetSession* GetSession() const { return pSessionData; }

        uint8_t accountHeader[0x10];
        BSBNetSession* pSessionData;
    };

    class BSBNetLogger {
    public:
        static void SubmitResponseForLogging(unsigned __int64 aOperationId, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);
    };

    BNetResult GetBNetResult(bnet::BNetError aeErrorCode);

    class BSModsManager {
    private:
        static bool IsValidForCurrentPlatform(const bnet::UgcContent& arContent);
        void OnGetFeaturedContentList(
            unsigned __int64 aOperationId,
            bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent, 25, 1, bnet::_impl::StdAllocator<bnet::UgcContent> > >&& aspResult,
            bnet::BNetError aeErrorCode,
            const bnet::HttpResponseInfo& arHttpResponseInfo);

    public:
        BSBethesdaPlatform* pParent;
        BSBNetAccountManager* pAccountManager;
        unsigned __int64 uiUploadBufferSize;
        unsigned __int64 uiDownloadBufferSize;
        BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> CachedCategories;
    };
}

// src: PC_PDB_2019 0x142583f90
void BSPlatform::BSModsManager::OnGetFeaturedContentList(
    unsigned __int64 aOperationId,
    bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent, 25, 1, bnet::_impl::StdAllocator<bnet::UgcContent> > >&& aspResult,
    bnet::BNetError aeErrorCode,
    bnet::HttpResponseInfo const& arHttpResponseInfo)
{
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

    BSAsyncRequestBase* pBaseRequest = pParent->GetRequest(aOperationId);
    if (!pBaseRequest) {
        return;
    }

    typedef BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, const BSTArray<BSUserContent, BSTArrayHeapAllocator>&)> > FeaturedContentRequest;
    FeaturedContentRequest* pRequest = dynamic_cast<FeaturedContentRequest*>(pBaseRequest);
    if (pRequest) {
        BNetResult eResult = GetBNetResult(aeErrorCode);
        BSTArray<BSUserContent, BSTArrayHeapAllocator> contentList;

        if (aspResult && eResult == BNetResult_Success) {
            const char* pCurrentUser = pAccountManager->IsLoggedIn(true) ? pAccountManager->GetSession()->bnet_User_GetUsername() : "";
            for (const bnet::UgcContent* it = aspResult->begin(); it != aspResult->end(); ++it) {
                if (!pParent->bIgnorePlatformCheck && !IsValidForCurrentPlatform(*it)) {
                    continue;
                }
                if (!it->bPublished && (BSstrempty(pCurrentUser) || strcmp(it->authorName.c_str(), pCurrentUser) != 0)) {
                    continue;
                }
                contentList.Add(BSUserContent(*it));
            }
        }

        if (pRequest->callback) {
            pRequest->callback(eResult, aOperationId, contentList);
        }
    }

    pParent->DeleteRequest(aOperationId);
}
}   // namespace ns_BSPlatform_BSModsManager_OnGetFeaturedContentList
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142584210
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSPlatform_BSModsManager_OnSearchContent {
// twin propagate: copied from matched 0x142583a70 (byte-identical normalised body), references renamed positionally
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x142583a70
// BSPlatform::BSModsManager::OnSearchContent

namespace bnet {
enum BNetError : uint64_t { Success };
class HttpResponseInfo;
class User {
public:
    const char* GetUsername() const;
};

template <class T>
class UniquePtr {
public:
    T* m_ptr;
    void (*m_deleter)(T*);
};

template <size_t N>
struct FixedString {
    std::vector<char> m_dynamicBuffer;
    size_t m_length;
    char m_buffer[N];

    const char* c_str() const
    {
        return m_dynamicBuffer.capacity() ? m_dynamicBuffer.data() : m_buffer;
    }
};

template <class T, size_t Bytes>
struct FixedVector : std::vector<T> {
    size_t m_size;
    unsigned char m_buffer[Bytes];

    const T* begin() const
    {
        return this->empty() ? reinterpret_cast<const T*>(m_buffer) : this->data();
    }

    const T* end() const
    {
        if (!this->empty())
            return this->data() + m_size;
        return reinterpret_cast<const T*>(m_buffer) + m_size;
    }
};

class MediaImage;
class MediaLink;
class UgcReleaseNote;
namespace VCCS { class Price; }
enum Platform : int;

class UgcContent {
public:
    FixedString<10> m_contentId;
    FixedString<128> m_name;
    FixedString<512> m_description;
    FixedString<128> m_product;
    FixedString<33> m_published;
    FixedString<33> m_updated;
    FixedVector<FixedString<64>, 40 * sizeof(FixedString<64>)> m_categories;
    FixedVector<FixedString<10>, 16 * sizeof(FixedString<10>)> m_requiredMods;
    FixedVector<FixedString<128>, 16 * sizeof(FixedString<128>)> m_requiredDlc;
    FixedString<50> m_language;
    FixedVector<Platform, 10 * sizeof(Platform)> m_platforms;
    int m_entitlementId;
    FixedString<40> m_authorId;
    FixedString<64> m_username;
    int m_projectId;
    int m_branchId;
    int m_version;
    uint64_t m_fileSize;
    FixedString<256> m_urlPreview;
    uint64_t m_previewSize;
    int m_viewCount;
    int m_followerCount;
    int m_likeCount;
    float m_rating;
    int m_ratingCount;
    bool m_isPublished;
    bool m_isSubscribed;
    bool m_isPublic;
    bool m_canBeMarkedPublic;
    FixedString<33> m_canBeMarkedPublicDate;
    bool m_isWip;
    int m_downloadCount;
    int m_weekDownloadCount;
    bool m_isBrief;
    FixedVector<MediaImage, 0x3160> m_mediaImages;
    FixedVector<MediaLink, 0x1180> m_mediaLinks;
    FixedVector<UgcReleaseNote, 0x1fe0> m_releaseNotes;
    FixedVector<Platform, 10 * sizeof(Platform)> m_publicPlatforms;
    FixedVector<Platform, 10 * sizeof(Platform)> m_privatePlatforms;
    bool m_cc_isCreationClubContent;
    int m_cc_catalogItemId;
    FixedVector<VCCS::Price, 0x3880> m_priceList;
    bool m_isBundle;
};
static_assert(sizeof(UgcContent) == 0xbfe0, "UGC element stride");

class UgcPagedContentListResult {
public:
    UniquePtr<FixedVector<UgcContent, 25 * sizeof(UgcContent)> > m_ugcContents;
};
}

template <class T, class Alloc>
class BSTArray : public Alloc, public BSTArrayBase {
public:
    uint32_t Add(T&& item);
    void clear()
    {
        if (this->data) {
            if (this->size) {
                T* p = static_cast<T*>(this->data);
                for (size_t i = this->size; i != 0; --i, ++p)
                    p->~T();
            }
            this->Deallocate();
            this->size = 0;
        }
    }
    ~BSTArray() { clear(); }
    BSTArray() {}
};

namespace BSPlatform {
enum BNetResult { BNET_SUCCESS };

BNetResult GetBNetResult(bnet::BNetError e);

struct ContentString {
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

struct BNetImage {
    ContentString sImageURL;
    uint64_t uiImageSize;
};

enum BNetPlatform : int;

class BSUserContent {
public:
    BSUserContent(const bnet::UgcContent& content);
    ~BSUserContent();
    enum DLC : int;
    class ReleaseNote;
    bool bIsBrief;
    ContentString sTitle, sDescription, sAuthorName, sAuthorId, sContentId;
    int iContentId, iEntitlementId;
    bool bIsPublished, bIsPublic, bIsWIP;
    ContentString sLastUpdated;
    int iProjectId, iBranchId, iVersion;
    uint64_t uiFileSize;
    float fRating;
    int iRatingCount, iViewCount, iLikeCount, iFollowerCount;
    int iTotalDownloadCount, iWeekDownloadCount;
    BNetImage PreviewImage;
    BSTArray<BNetImage, BSTArrayHeapAllocator> DetailedImages;
    BSTArray<BNetPlatform, BSTArrayHeapAllocator> Platforms;
    BSTArray<ContentString, BSTArrayHeapAllocator> Categories, RequiredMods;
    BSTArray<DLC, BSTArrayHeapAllocator> RequiredDLC;
    BSTArray<ReleaseNote, BSTArrayHeapAllocator> ReleaseNotes;
};

class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
    struct {
        void* m_observable;
        bnet::BNetError m_terminationState;
        void* m_mutex;
        uint64_t m_operationId;
    } asyncProxy;
    int64_t iCreateTime;
    const char* sName;
    uint32_t uNameCrc32;
};

template <class F>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
    F callback;     // +0x40
};

class BSBethesdaPlatform;

class BSBNetAccountManager {
public:
    const bnet::User& GetBNetUser() const { return *upUser.m_ptr; }
    bool IsLoggedIn(bool b) const;
    BSBethesdaPlatform* pParent;
    int iEntitlementsProductId;
    bnet::UniquePtr<bnet::User> upUser;
};

class BSModsManager;

class BSBethesdaPlatform {
    friend class BSModsManager;
    BSAsyncRequestBase* GetRequest(uint64_t id) const;
public:
    virtual ~BSBethesdaPlatform();
    bool DeleteRequest(uint64_t id);
    struct SingletonBase {} singleton;
    bool bEnablePlatform;
    bool bInitialized;
    bool bEditor;
};

class BSBNetLogger {
public:
    static void SubmitResponseForLogging(uint64_t id, bnet::BNetError e, const bnet::HttpResponseInfo& r);
};

}

bool BSstrempty(const char* s);
extern const char string_2;

namespace BSPlatform {

class BSModsManager {
private:
    static bool IsValidForCurrentPlatform(const bnet::UgcContent& c);
    void OnSearchContent(uint64_t aOperationId, bnet::UniquePtr<bnet::UgcPagedContentListResult>&& aspResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);

    BSBethesdaPlatform* pParent;
    BSBNetAccountManager* pAccountManager;
};

void BSModsManager::OnSearchContent(uint64_t aOperationId, bnet::UniquePtr<bnet::UgcPagedContentListResult>&& aspResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo)
{
    typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSUserContent, BSTArrayHeapAllocator>&)> Callback;
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);
    BSAsyncRequestBase* pRequest = pParent->GetRequest(aOperationId);
    if (pRequest) {
        BSAsyncRequest<Callback>* pAsync = dynamic_cast<BSAsyncRequest<Callback>*>(pRequest);
        if (pAsync) {
            BNetResult result = GetBNetResult(aeErrorCode);
            BSTArray<BSUserContent, BSTArrayHeapAllocator> contentList;
            if (result == BNET_SUCCESS && aspResult.m_ptr && aspResult.m_ptr->m_ugcContents.m_ptr) {
                const char* user = pAccountManager->IsLoggedIn(true) ? pAccountManager->GetBNetUser().GetUsername() : &string_2;
                for (const bnet::UgcContent* it = aspResult.m_ptr->m_ugcContents.m_ptr->begin(); it != aspResult.m_ptr->m_ugcContents.m_ptr->end(); ++it) {
                    if (!pParent->bEditor && !IsValidForCurrentPlatform(*it))
                        continue;
                    if (!it->m_isPublic) {
                        if (BSstrempty(user))
                            continue;
                        const char* name = it->m_username.c_str();
                        if (strcmp(name, user) != 0)
                            continue;
                    }
                    contentList.Add(BSUserContent(*it));
                }
            }
            if (pAsync->callback)
                pAsync->callback(result, aOperationId, contentList);
        }
        pParent->DeleteRequest(aOperationId);
    }
}
}
}   // namespace ns_BSPlatform_BSModsManager_OnSearchContent
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
