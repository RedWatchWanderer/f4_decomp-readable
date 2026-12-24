#include <cstdint>
#include <cstddef>
#define _VARIADIC_MAX 10

extern "C" {
    extern char MemoryManager_Instance_cbuffer[];
    extern unsigned int MemoryManager_Instance_uiinitFence;
    extern const char string_2[];
}
extern void MemoryManager_UpdateInitState(char* mgr, unsigned int* state);
extern void* MemoryManager_Allocate(char* mgr, size_t sz, unsigned int align, bool aligned);

__forceinline void* __cdecl operator new(size_t sz) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sz, 0, false);
}
void __cdecl operator delete(void* p) throw();

#include <functional>
#include "f4_common.h"
#include "BSTArray.h"

class BSStorage {
public:
    virtual ~BSStorage();
};

class DynamicMemoryManagementPol;
template <class T, int N, class Alloc>
class BSStringT {
public:
    bool Set(const char* apStr, size_t aLen);
    void Clear() { Set(string_2, 0); }
};

template <class T, class Alloc>
class BSTArray : public Alloc {
public:
    uint32_t size;
    uint32_t padSize;
    void Clear() {
        T* p = static_cast<T*>(this->data);
        if (p) {
            uint32_t n = size;
            for (uint32_t i = 0; i < n; ++i) {
                p[i].~T();
            }
            this->Deallocate();
            size = 0;
        }
    }
};

namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };

class BSSearchParams;
class BSUserContent {
public:
    enum AbuseType { kAbuse_Default = 0 };
    uint8_t data[0x158];
    ~BSUserContent();
    void Clear();
};

typedef std::function<void(BNetResult, uint64_t)> Fn_142580240;
} // namespace BSPlatform

typedef BSPlatform::Fn_142580240 Fn_t;

namespace BSPlatform {

class BSBethesdaPlatform {
    BNetResult FlushRequest(uint64_t uiReqId);
    friend class BSModsManager;
public:
    uint8_t pad00[0x0a];
    uint8_t bInitialized;
};

class BSBNetAccountManager {
public:
    bool IsLoggedIn(bool abCheck) const;
};

class BSModsManager {
    void FlagContentSyncCallback(BNetResult aeRes, uint64_t auiReqId, BNetResult* apOutRes);
    bool IsReady() const { return pPlatform && pPlatform->bInitialized && pAccountMgr && pAccountMgr->IsLoggedIn(true); }
public:
    BSBethesdaPlatform* pPlatform;
    BSBNetAccountManager* pAccountMgr;

    uint64_t FlagContentAsync(const char* apId, BSUserContent::AbuseType aeType, const char* apReason, Fn_t aCb);
    BNetResult FlagContent(const char* apId, BSUserContent::AbuseType aeType, const char* apReason);
};

// Dispatches FlagContent synchronously via FlagContentAsync and flushes the platform request.
// src: PC_PDB_2019 0x142580240
BNetResult BSModsManager::FlagContent(const char* apId, BSUserContent::AbuseType aeType, const char* apReason) {
    BNetResult eRes = static_cast<BNetResult>(4);
    if (IsReady()) {
        uint64_t reqId = FlagContentAsync(apId, aeType, apReason, std::bind(&BSModsManager::FlagContentSyncCallback, this, std::placeholders::_1, std::placeholders::_2, &eRes));
        pPlatform->FlushRequest(reqId);
        return eRes;
    }
    return static_cast<BNetResult>(7);
}

} // namespace BSPlatform
