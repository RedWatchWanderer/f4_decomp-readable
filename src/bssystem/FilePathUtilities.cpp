// Functions of bssystem/FilePathUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include "BSSpinLock.h"
#include <new>
#include <utility>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include "shared/FixedLengthMemoryManagementPol.h"
#include "types/ScrapHeap.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "shared/BSTTuple.h"
#include "BSTObjectArena.h"

// @f4 0x141b456b0  bssystem/FilePathUtilities.cpp:56
namespace ns_FilePathUtilities_Join {
// src: PC_PDB_2019 0x141b456b0

template <class T, int N, class MemoryPolicy>
class BSStringT : public MemoryPolicy {
public:
    BSStringT() : pString(nullptr), usLen(0), usMax(0) {}

    bool Set(const T* apString, unsigned __int64 auiMaxLength);
    BSStringT& operator+=(const T* apString);

    const T* c_str() const { return pString ? pString : ""; }
    unsigned int Length() const { return usLen == 0xFFFF ? static_cast<unsigned int>(strlen(pString)) : usLen; }

    T cBuffer[N];            // 0x000
    T* pString;              // 0x108
    unsigned short usLen;    // 0x110
    unsigned short usMax;    // 0x112
};

template <int N>
class BSStaticStringT : public BSStringT<char, N, FixedLengthMemoryManagementPol> {};

// `anonymous namespace'::FindLastSlash: index of the last path separator in apPath.
unsigned __int64 FindLastSlash_char(const char* apPath);

namespace FilePathUtilities {
bool Join(const char* apDirPathStart, const char* apDirPathEnd, BSStaticStringT<260>& arsReturnPath);
}

// Joins two path parts, adding a backslash unless the first part already ends with one; true if the result is not empty.
bool FilePathUtilities::Join(const char* apDirPathStart, const char* apDirPathEnd, BSStaticStringT<260>& arsReturnPath) {
    const unsigned int uiStartLength = apDirPathStart ? static_cast<unsigned int>(strlen(apDirPathStart)) : 0;
    BSStaticStringT<260> sdirPathEnd;
    sdirPathEnd.Set(apDirPathEnd, 0);
    bool needsLastSlash = false;
    if (apDirPathStart && uiStartLength > 1 && uiStartLength - 1 != FindLastSlash_char(apDirPathStart)) {
        needsLastSlash = true;
    }
    arsReturnPath.Set(apDirPathStart, 0);
    if (needsLastSlash) {
        arsReturnPath += "\\";
    }
    arsReturnPath += sdirPathEnd.c_str();
    return arsReturnPath.Length() != 0;
}
}   // namespace ns_FilePathUtilities_Join

// @f4 0x141b457e0  bssystem/FilePathUtilities.cpp:85
namespace ns_FilePathUtilities_SplitPath {

template <class T, int N, class MemoryPolicy>
class BSStringT
{
public:
    bool Set(const T* aString, size_t aLength = 0);
};

template <int N>
class BSStaticStringT : public BSStringT<char, N, FixedLengthMemoryManagementPol>
{
};

size_t FindLastSlash_char(const char* aPath);

namespace FilePathUtilities
{

// src: PC_PDB_2019 0x141b457e0
bool SplitPath(const char* apFilePath, BSStaticStringT<260>& arsDirName, BSStaticStringT<260>& arsFileName)
{
    bool bResult = false;
    size_t uiIndexToLastSlash = FindLastSlash_char(apFilePath);
    if (uiIndexToLastSlash < static_cast<size_t>(-1))
    {
        arsDirName.Set(apFilePath, uiIndexToLastSlash);
        if (uiIndexToLastSlash != strlen(apFilePath) - 1)
        {
            arsFileName.Set(apFilePath + uiIndexToLastSlash + 1, 0);
        }
        else
        {
            arsFileName.Set("", 0);
        }
        bResult = true;
    }
    else
    {
        arsFileName.Set(apFilePath, 0);
        arsDirName.Set("", 0);
    }
    return bResult;
}

}
}   // namespace ns_FilePathUtilities_SplitPath

// @f4 0x141b458a0  bssystem/FilePathUtilities.cpp:112
namespace ns_FilePathUtilities_SplitExt {
// src: PC_PDB_2019 0x141b458a0

template <class T, int N, class MemoryPolicy>
class BSStringT : public MemoryPolicy {
public:
    BSStringT() : pString(nullptr), usLen(0), usMax(0) {}

    bool Set(const T* apString, unsigned __int64 auiMaxLength);
    BSStringT& operator+=(const T* apString);

    const T* c_str() const { return pString ? pString : ""; }
    unsigned int Length() const { return usLen == 0xFFFF ? static_cast<unsigned int>(strlen(pString)) : usLen; }

    T cBuffer[N];            // 0x000
    T* pString;              // 0x108
    unsigned short usLen;    // 0x110
    unsigned short usMax;    // 0x112
};

template <int N>
class BSStaticStringT : public BSStringT<char, N, FixedLengthMemoryManagementPol> {};

namespace FilePathUtilities {
bool SplitExt(const char* apFilePath, BSStaticStringT<260>& arsRootName, BSStaticStringT<260>& arsExtension);
}

// Splits apFilePath at its last '.' into root name and extension (the extension keeps the dot).
// Returns false (whole path as root, empty extension) when there is no dot past the first character.
bool FilePathUtilities::SplitExt(const char* apFilePath, BSStaticStringT<260>& arsRootName,
                                 BSStaticStringT<260>& arsExtension) {
    BSStaticStringT<260> sfilePath;
    sfilePath.Set(apFilePath, 0);
    unsigned __int64 uiDot = static_cast<unsigned __int64>(-1);
    for (unsigned __int64 i = static_cast<unsigned __int64>(sfilePath.Length()) - 1;
         i < static_cast<unsigned __int64>(-1) && uiDot == static_cast<unsigned __int64>(-1); --i) {
        if (sfilePath.c_str()[i] == '.') {
            uiDot = i;
        }
    }
    if (uiDot != 0 && uiDot < 0xFFFFFFFF) {
        arsExtension.Set(apFilePath + uiDot, 0);
        arsRootName.Set(sfilePath.c_str(), uiDot);
        return true;
    }
    arsRootName.Set(sfilePath.c_str(), 0);
    arsExtension.Set("", 0);
    return false;
}
}   // namespace ns_FilePathUtilities_SplitExt

// @f4 0x141b459d0  bssystem/FilePathUtilities.cpp:133

void BSStringT_char_260_FixedLengthMemoryManagementPol_Set(void* dest, const char* src, int flags);

bool FilePathUtilities_NormPath(const char* path, void* dest, bool backslash)
{
    char normalizedPath[0x110];
    char* out = normalizedPath;
    const char* p = path;
    bool bvalid = true;
    char c = *p;

    if (c != 0)
    {
        do
        {
            if (!bvalid)
                break;

            if (c == '.')
            {
                char c1 = p[1];
                if (c1 == '\\' || c1 == '/')
                {
                    p += 2;
                }
                else if (c1 == '.')
                {
                    char c2 = p[2];
                    if (c2 == '\\' || c2 == '/')
                    {
                        bvalid = out > normalizedPath;
                        if (bvalid)
                        {
                            --out;
                            while (out > normalizedPath)
                            {
                                char prev = out[-1];
                                if (prev == '\\' || prev == '/')
                                    break;
                                --out;
                            }
                            p += 3;
                        }
                    }
                    else
                    {
                        goto normal;
                    }
                }
                else
                {
                    goto normal;
                }
            }
            else
            {
            normal:
                *out = c;
                if (backslash)
                {
                    if (c == '/')
                        *out = '\\';
                }
                else
                {
                    if (c == '\\')
                        *out = '/';
                }
                ++out;
                ++p;
            }

            c = *p;
        } while (c != 0);

        if (!bvalid)
        {
            BSStringT_char_260_FixedLengthMemoryManagementPol_Set(dest, "", 0);
            return bvalid;
        }
    }

    *out = 0;
    BSStringT_char_260_FixedLengthMemoryManagementPol_Set(dest, normalizedPath, 0);
    return bvalid;
}

// @f4 0x141b45e10  bssystem/FilePathUtilities.cpp:30
namespace ns_FindLastSlash {
template <class T, int N, class MemoryPolicy>
class BSStringT : public MemoryPolicy
{
public:
    BSStringT() : pString(nullptr), usLen(0), usMax(0) {}
    bool Set(const T* apString, unsigned __int64 auiMaxLength);
    const T* c_str() const { return pString ? pString : ""; }
    unsigned int Length() const { return usLen == 0xffff ? static_cast<unsigned int>(strlen(pString)) : usLen; }

    T cBuffer[N];
    T* pString;
    unsigned short usLen;
    unsigned short usMax;
};

template <int N>
class BSStaticStringT : public BSStringT<char, N, FixedLengthMemoryManagementPol> {};

namespace
{
// src: PC_PDB_2019 0x141b45e10
unsigned __int64 FindLastSlash(const char* apDirPath)
{
    const size_t npos = static_cast<size_t>(-1);
    size_t forward = npos;
    if (apDirPath) {
        BSStaticStringT<260> sdirPath;
        sdirPath.Set(apDirPath, 0);
        size_t back = npos;
        const char* path = (&sdirPath.pString)[0];
        {
          size_t i = sdirPath.Length();
          while (--i < npos && back == npos) {
              if ((path ? path : "")[i] == '\\') back = i;
          }
          i = sdirPath.Length();
          size_t fwd = forward;
          while (--i < npos && fwd == npos) {
              if (sdirPath.c_str()[i] == '/') fwd = i;
          }
          forward = fwd;
        }
        if (back != npos) {
            if (forward != npos) {
                if (forward <= back) return back;
            } else {
                return back;
            }
        }
    }
    return forward;
}
}
}   // namespace ns_FindLastSlash

// @f4 0x141b45f30  bssystem/FilePathUtilities.cpp:196
namespace ns_MakePathIntoArray {

template<class A, class B>
struct BSTTuple
{
    BSTTuple(A a, B b) : First(a), Second(b) {}
    A First;
    B Second;
};

template<class T, class Allocator, unsigned N>
class BSTObjectArena : public Allocator
{
    struct Page
    {
        T cBuffer[N]; // Fixed-capacity storage for the arena elements.
        Page* pNext;
    };

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;

    // Helper name inferred from its page allocation and linking behavior.
    Page* AllocatePage()
    {
        Page* page = pAvail;
        if (page)
            pAvail = page->pNext;
        else
            page = static_cast<Page*>(this->Allocate(sizeof(Page)));

        if (page) {
            page->pNext = 0;
            *ppTail = page;
            ppTail = &page->pNext;
            return page;
        }
        return 0;
    }

    void* Reserve()
    {
        if (!pCurr || pCurrAddPos == reinterpret_cast<char*>(pCurr->cBuffer + N)) {
            Page* page = AllocatePage();
            pCurr = page;
            pCurrAddPos = reinterpret_cast<char*>(page);
            if (!pCurrHeadPos)
                pCurrHeadPos = pCurrAddPos;
        }
        char* slot = pCurrAddPos;
        pCurrAddPos += sizeof(T);
        ++Size;
        return slot;
    }

public:
    template<class A, class B>
    unsigned int Add(A a, B b)
    {
        new (Reserve()) T(a, b);
        return Size - 1;
    }
};

namespace {
typedef BSTObjectArena<BSTTuple<const char*, size_t>, BSTObjectArenaScrapAlloc, 32> PathArena;

// src: PC_PDB_2019 0x141b45f30
bool MakePathIntoArray(const char* apFilePath, PathArena& arFilePathA)
{
    bool added = false;
    const char* plastStart = apFilePath;
    const char* next = plastStart;
    do {
        plastStart = next;
        const char* pfirstForwardSlash = strchr(plastStart, '/');
        next = strchr(plastStart, '\\');
        if (pfirstForwardSlash) {
            if (!next)
                next = pfirstForwardSlash;
            else
                next = pfirstForwardSlash < next ? pfirstForwardSlash : next;
        }
        if (!next)
            break;
        arFilePathA.Add(plastStart, size_t(next - plastStart));
        added = true;
        ++next;
    } while (next);
    size_t len = strlen(plastStart);
    if (len) {
        arFilePathA.Add(plastStart, len);
        return true;
    }
    return added;
}
}
}   // namespace ns_MakePathIntoArray

// @f4 0x141b46080  bscore/BSTObjectArena.h:207
template unsigned int BSTObjectArena<BSTTuple<char const*, unsigned __int64>, BSTObjectArenaScrapAlloc, 32>::Add<char const*, __int64>(const char*, __int64);

// @f4 0x141b460c0  bscore/BSTObjectArena.h:207
template unsigned int BSTObjectArena<BSTTuple<char const*, unsigned __int64>, BSTObjectArenaScrapAlloc, 32>::Add<char const*, unsigned __int64>(const char*, unsigned __int64);

// @f4 0x141b46170  bscore/BSTObjectArena.h:145
template BSTObjectArena<BSTTuple<char const*, unsigned __int64>, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();

// @f4 0x141b46220  bscore/BSTObjectArena.h:149
template BSTObjectArena<BSTTuple<char const*, unsigned __int64>, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();

// @f4 0x141b463a0  bscore/BSTObjectArena.h:554
template BSTObjectArena<BSTTuple<char const*, unsigned __int64>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTTuple<char const*, unsigned __int64>, BSTObjectArenaScrapAlloc, 32>::Begin() const;

// @f4 0x141b46410  bscore/BSTObjectArena.h:367
template void BSTObjectArena<BSTTuple<char const*, unsigned __int64>, BSTObjectArenaScrapAlloc, 32>::Clear(bool);

// @f4 0x141b46560  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_char {
// The page allocator of an object arena: pages from the scrap heap.  src: modding community (Buffout 4 PDB)
class ScrapHeap;
class BSTObjectArenaScrapAlloc {
public:
    // BSTObjectArenaScrapAlloc::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTObjectArenaScrapAlloc_Deallocate(void* block);

    ScrapHeap* heap;  // src: reasoned (8 bytes before the arena's fields)
};

// A stand-in for BSTTuple<char*,unsigned___int64> (16 bytes, read from the page size).  src: reasoned
struct BSTTupleCharUInt64Item {
    uint8_t bytes[0x10];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T cBuffer[N];
        Page* pNext;
    };

    void ClearFront(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    T* pCurrAddPos;
    T* pCurrHeadPos;
    uint32_t Size;
};

// Drops the front item (it needs no destructor); past the end of the first page, removes that page (RemoveHeadPage,
// with the page's link address kept).  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<BSTTupleCharUInt64Item, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool abFreeMemory)
{
    ++pCurrHeadPos;
    Page* page = pHead;
    Page** link = &page->pNext;
    if (pCurrHeadPos >= reinterpret_cast<BSTTupleCharUInt64Item*>(link)) {
        Page* next = *link;
        if (page == pCurr) {
            ppTail = &pHead;
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            pCurr = 0;
        } else {
            pCurrHeadPos = next->cBuffer;
        }
        if (abFreeMemory) {
            BSTObjectArenaScrapAlloc_Deallocate(page);
            pHead = next;
        } else {
            *link = pAvail;
            pAvail = pHead;
            pHead = next;
        }
    }
    --Size;
}
}   // namespace ns_BSTObjectArena_ClearFront_char

// @f4 0x141b46670  bscore/BSTObjectArena.h:105
template void BSTObjectArena<BSTTuple<char const*, unsigned __int64>, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);

// @f4 0x141b466f0  bscore/BSTObjectArena.h:72
template void* BSTObjectArena<BSTTuple<char const*, unsigned __int64>, BSTObjectArenaScrapAlloc, 32>::Reserve();
