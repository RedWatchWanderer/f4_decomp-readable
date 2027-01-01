#define _VARIADIC_MAX 10
#include "MemoryManager.h"
#include "BSTArray.h"

// The engine's operator new: every allocation goes through MemoryManager.
inline void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }

#include <functional>

// The functions of the mods manager that wait for their answer (CreateUGC, GetCategoriesList, GetAuthoredContentList, ...)
// bind a callback that stores the result and the data in two local variables of theirs. Here are the constructors
// of std::function for the bound callbacks: they are too large for its own buffer and therefore allocated.

template <class T, class Allocator> class BSTArray;
template <class T, int Size, class Policy> class BSStringT;
class DynamicMemoryManagementPol;
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

namespace BSPlatform
{
enum BNetResult;
class BSUserContent;

typedef BSTArray<BSString, BSTArrayHeapAllocator> StringArray;
typedef BSTArray<BSUserContent, BSTArrayHeapAllocator> UserContentArray;

class BSModsManager
{
private:
    void CreateUGCSyncCallback(BNetResult aeResult, unsigned __int64 auiRequestId, const char* apContentId, BNetResult* apResultOut, BSString* apContentIdOut);
    void GetCategoriesListSyncCallback(BNetResult aeResult, unsigned __int64 auiRequestId, const StringArray& arCategories, BNetResult* apResultOut, StringArray* apCategoriesOut);
    void GetAuthoredContentListSyncCallback(BNetResult aeResult, unsigned __int64 auiRequestId, const UserContentArray& arContentList, BNetResult* apResultOut, UserContentArray* apContentListOut);
};

// What std::bind returns for a member function of the manager, the manager, the three arguments of the callback
// and the addresses of the two variables.
template <class Data, class Output> struct BoundSyncCallback
{
    typedef void (BSModsManager::*Function)(BNetResult, unsigned __int64, Data, BNetResult*, Output*);
    typedef decltype(std::bind(Function(), static_cast<BSModsManager*>(nullptr), std::placeholders::_1, std::placeholders::_2,
        std::placeholders::_3, static_cast<BNetResult*>(nullptr), static_cast<Output*>(nullptr))) Type;
};
}

// src: PC_PDB_2019 0x142585860
template std::function<void(BSPlatform::BNetResult, unsigned __int64, const BSPlatform::StringArray&)>::function(
    BSPlatform::BoundSyncCallback<const BSPlatform::StringArray&, BSPlatform::StringArray>::Type&&);

// src: PC_PDB_2019 0x142585960
template std::function<void(BSPlatform::BNetResult, unsigned __int64, const BSPlatform::UserContentArray&)>::function(
    BSPlatform::BoundSyncCallback<const BSPlatform::UserContentArray&, BSPlatform::UserContentArray>::Type&&);

// src: PC_PDB_2019 0x142585d20
template std::function<void(BSPlatform::BNetResult, unsigned __int64, const char*)>::function(
    BSPlatform::BoundSyncCallback<const char*, BSString>::Type&&);
