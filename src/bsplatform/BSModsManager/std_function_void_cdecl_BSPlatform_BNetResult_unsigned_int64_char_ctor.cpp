#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include "MemoryManager.h"

// src: PC_PDB_2019 0x142585c20
// std::function<void (BSPlatform::BNetResult, unsigned __int64, char const*)>'s constructor from the
// std::_Bind the mods manager hands it: the bound callable is larger than std::function's small-object
// buffer, so it is allocated with the engine's operator new and the object points at it.

namespace std { __declspec(noreturn) __declspec(dllimport) void _Xbad_alloc(); }

// The engine's operator new: every allocation goes through MemoryManager.
inline void* operator new(size_t size)
{
    void* p = MemoryManager::Instance().Allocate(size, 0, false);
    if (!p)
        std::_Xbad_alloc();
    return p;
}

namespace BSPlatform {
enum BNetResult { BNET_SUCCESS = 0 };

class BSModsManager {
public:
    void OnDownloadFinished(BNetResult result, unsigned __int64 id, char const* data, BNetResult* out);
    void SetDownloadCallback(std::function<void (BNetResult, unsigned __int64, char const*)>& callback)
    {
        BNetResult result = BNET_SUCCESS;
        callback = std::function<void (BNetResult, unsigned __int64, char const*)>(
            std::bind(&BSModsManager::OnDownloadFinished, this, std::placeholders::_1, std::placeholders::_2,
                      std::placeholders::_3, &result));
    }
};
}

// The callback slot the mods manager installs at start-up.
void (BSPlatform::BSModsManager::*g_setDownloadCallback)(
    std::function<void (BSPlatform::BNetResult, unsigned __int64, char const*)>&) =
    &BSPlatform::BSModsManager::SetDownloadCallback;
