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
    char* pnormalizedPath = normalizedPath;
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
                        bvalid = pnormalizedPath > normalizedPath;
                        if (bvalid)
                        {
                            --pnormalizedPath;
                            while (pnormalizedPath > normalizedPath)
                            {
                                char prev = pnormalizedPath[-1];
                                if (prev == '\\' || prev == '/')
                                    break;
                                --pnormalizedPath;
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
                *pnormalizedPath = c;
                if (backslash)
                {
                    if (c == '/')
                        *pnormalizedPath = '\\';
                }
                else
                {
                    if (c == '\\')
                        *pnormalizedPath = '/';
                }
                ++pnormalizedPath;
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

    *pnormalizedPath = 0;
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
namespace ns_BSTObjectArena_Add_int64 {
extern "C" void* BSTObjectArena_Reserve_char(void* self);

struct BSTObjectArena {
    uint64_t pScrapHeap;
    uint64_t pHead;
    uint64_t ppTail;
    uint64_t pCurr;
    uint64_t pAvail;
    uint64_t pCurrAddPos;
    uint64_t pCurrHeadPos;
    uint32_t Size;
};

extern "C" uint32_t BSTObjectArena_Add_int64(BSTObjectArena* self, uint64_t aP0, uint64_t aP1)
{
    void* slot = BSTObjectArena_Reserve_char(self);
    if (slot != nullptr) {
        *reinterpret_cast<uint64_t*>(slot) = aP0;
        *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(slot) + 8) = aP1;
    }
    return self->Size - 1;
}
}   // namespace ns_BSTObjectArena_Add_int64

// @f4 0x141b460c0  bscore/BSTObjectArena.h:207
namespace ns_BSTObjectArena_Add_char_uint64 {
// A two-pointer entry returned by the lookup below.
struct PairEntry
{
    void* first;
    void* second;
};

// The container: an entry count sits at 0x38.
class BSTObjectArena
{
public:
    unsigned long long pScrapHeap;
    unsigned long long pHead;
    unsigned long long ppTail;
    unsigned long long pCurr;
    unsigned long long pAvail;
    unsigned long long pCurrAddPos;
    unsigned long long pCurrHeadPos;
    int Size;
};

void* BSTObjectArena_Reserve_char(BSTObjectArena* self, void* first, void* second);

// src: reasoned name (reserves an entry and stores the pair in it, then reports
// how many entries are left).
int BSTObjectArena_Add_char_uint64(BSTObjectArena* self, void* aP0, void* aP1)
{
    PairEntry* entry = (PairEntry*)BSTObjectArena_Reserve_char(self, aP0, aP1);
    if (entry)
    {
        entry->first = aP0;
        entry->second = aP1;
    }
    return self->Size - 1;
}
}   // namespace ns_BSTObjectArena_Add_char_uint64

// @f4 0x141b46170  bscore/BSTObjectArena.h:145
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* pHead;
    void* ppTail;
    void* field3;
    void* field4;
    void* pCurrAddPos;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_char(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->pHead = nullptr;
    obj->ppTail = (uint8_t*)apArg1 + 8;
    obj->pCurrAddPos = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}

// @f4 0x141b46220  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_char {
typedef uint64_t ArenaSlot[2];

// One block of the arena: 32 slots, then the link to the next block.
struct BSTObjectArena_Page
{
    ArenaSlot cBuffer[32];
    BSTObjectArena_Page* pNext;
};

struct BSTObjectArena
{
    void* pScrapHeap;
    BSTObjectArena_Page* pHead;        // 08: oldest block
    BSTObjectArena_Page** ppTail;   // 10
    BSTObjectArena_Page* pCurr;     // 18: block being filled
    BSTObjectArena_Page* pAvail;   // 20
    ArenaSlot* pCurrAddPos;        // 28
    ArenaSlot* pCurrHeadPos;         // 30
    uint32_t Size;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(BSTObjectArena* arena, BSTObjectArena_Page* page);
void BSTObjectArenaScrapAllocBase_dtor(BSTObjectArena* arena);

inline void ReleaseHead(BSTObjectArena* arena, BSTObjectArena_Page* page, BSTObjectArena_Page* next)
{
    if (page == arena->pCurr) {
        arena->pCurrAddPos = 0;
        arena->pCurrHeadPos = 0;
        arena->ppTail = &arena->pHead;
        arena->pCurr = 0;
    } else {
        arena->pCurrHeadPos = next->cBuffer;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->pHead = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_dtor_char(BSTObjectArena* arena)
{
    while (arena->Size) {
        BSTObjectArena_Page* page = arena->pHead;
        ++arena->pCurrHeadPos;
        if (arena->pCurrHeadPos >= page->cBuffer + 32) {
            BSTObjectArena_Page* next = page->pNext;
            ReleaseHead(arena, page, next);
        }
        --arena->Size;
    }
    while (arena->pHead) {
        BSTObjectArena_Page* next = arena->pHead->pNext;
        ReleaseHead(arena, arena->pHead, next);
    }
    arena->pCurr = 0;
    arena->pCurrAddPos = 0;
    arena->pCurrHeadPos = 0;
    arena->ppTail = &arena->pHead;
    while (arena->pAvail) {
        BSTObjectArena_Page* next = arena->pAvail->pNext;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->pAvail);
        arena->pAvail = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace ns_BSTObjectArena_dtor_char

// @f4 0x141b463a0  bscore/BSTObjectArena.h:554
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct CursorRange {
    void* pScrapHeap;
    void* pHead;
    void* ppTail;
    void* pCurr;
    void* pAvail;
    void* pCurrAddPos;
    void* pCurrHeadPos;

    CursorPair BSTObjectArena_Begin_char();
};

inline CursorPair CursorBeginPair(CursorRange* range) {
    void* cursor = range->pCurrAddPos;
    if (range->pCurr != nullptr) {
        void* limit = static_cast<char*>(range->pCurr) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(CursorRange* range) {
    void* first = range->pHead != nullptr ? range->pCurrHeadPos : nullptr;
    return CursorPair(first, range->pHead);
}

CursorPair CursorRange::BSTObjectArena_Begin_char() {
    return pCurrHeadPos == pCurrAddPos ? CursorBeginPair(this) : CursorLinkPair(this);
}

// @f4 0x141b46410  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_char {
typedef uint64_t ArenaSlot[2];

// One block of the arena: 32 slots, then the link to the next block.
struct BSTObjectArena_Page
{
    ArenaSlot cBuffer[32];
    BSTObjectArena_Page* pNext;
};

struct BSTObjectArena
{
    void* pScrapHeap;
    BSTObjectArena_Page* pHead;        // 08: oldest block
    BSTObjectArena_Page** ppTail;   // 10
    BSTObjectArena_Page* pCurr;     // 18: block being filled
    BSTObjectArena_Page* pAvail;   // 20
    ArenaSlot* pCurrAddPos;        // 28
    ArenaSlot* pCurrHeadPos;         // 30
    uint32_t Size;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(BSTObjectArena* arena, BSTObjectArena_Page* page);

inline void ReleaseHead(BSTObjectArena* arena, BSTObjectArena_Page* page, BSTObjectArena_Page* next, bool release)
{
    if (page == arena->pCurr) {
        arena->pCurrAddPos = 0;
        arena->pCurrHeadPos = 0;
        arena->ppTail = &arena->pHead;
        arena->pCurr = 0;
    } else {
        arena->pCurrHeadPos = next->cBuffer;
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    } else {
        page->pNext = arena->pAvail;
        arena->pAvail = arena->pHead;
    }
    arena->pHead = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void BSTObjectArena_Clear_char(BSTObjectArena* arena, bool abFreeMemory)
{
    while (arena->Size) {
        BSTObjectArena_Page* page = arena->pHead;
        ++arena->pCurrHeadPos;
        if (arena->pCurrHeadPos >= page->cBuffer + 32) {
            BSTObjectArena_Page* next = page->pNext;
            ReleaseHead(arena, page, next, abFreeMemory);
        }
        --arena->Size;
    }
    while (arena->pHead) {
        BSTObjectArena_Page* next = arena->pHead->pNext;
        ReleaseHead(arena, arena->pHead, next, abFreeMemory);
    }
    arena->pCurr = 0;
    arena->pCurrAddPos = 0;
    arena->pCurrHeadPos = 0;
    arena->ppTail = &arena->pHead;
    if (abFreeMemory) {
    while (arena->pAvail) {
        BSTObjectArena_Page* pnext = arena->pAvail->pNext;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->pAvail);
        arena->pAvail = pnext;
    }
    }
}
}   // namespace ns_BSTObjectArena_Clear_char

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
namespace ns_BSTObjectArena_RemoveHeadPage_char {
struct QueueBlock
{
    uint8_t payload[0x200];
    QueueBlock* next;
};

struct QueueBlockPool;

struct BSTObjectArena
{
    QueueBlockPool* pScrapHeap;
    QueueBlock* pHead;
    QueueBlock** ppTail;
    QueueBlock* pCurr;
    QueueBlock* pAvail;
    QueueBlock* pCurrAddPos;
    QueueBlock* pCurrHeadPos;
};

void BSTObjectArenaScrapAlloc_Deallocate(BSTObjectArena* queue, QueueBlock* block);

void BSTObjectArena_RemoveHeadPage_char(BSTObjectArena* queue, bool abFreeMemory)
{
    QueueBlock*& head = queue->pHead;
    QueueBlock* block = head;
    QueueBlock* next = block->next;

    if (block == queue->pCurr)
    {
        queue->ppTail = &head;
        queue->pCurrAddPos = 0;
        queue->pCurrHeadPos = 0;
        queue->pCurr = 0;
    }
    else
    {
        queue->pCurrHeadPos = next;
    }

    if (abFreeMemory)
    {
        BSTObjectArenaScrapAlloc_Deallocate(queue, block);
        head = next;
    }
    else
    {
        block->next = queue->pAvail;
        QueueBlock* removed = next;
        std::swap(head, removed);
        queue->pAvail = removed;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_char

// @f4 0x141b466f0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_char {
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void*, uint32_t sz);
struct BSTObjectArena_Page {
    char cBuffer[0x200];
    BSTObjectArena_Page* pNext;
};
struct BSTObjectArena {
    uint64_t pScrapHeap;
    BSTObjectArena_Page* pHead;
    BSTObjectArena_Page** ppTail;
    BSTObjectArena_Page* pCurr;
    BSTObjectArena_Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;
};
void* BSTObjectArena_Reserve_char(BSTObjectArena* q) {
    BSTObjectArena_Page* t = q->pCurr;
    if (!t || q->pCurrAddPos == (char*)t + 0x200) {
        BSTObjectArena_Page* blk = q->pAvail;
        if (blk) {
            q->pAvail = blk->pNext;
        } else {
            blk = (BSTObjectArena_Page*)BSTObjectArenaScrapAlloc_Allocate(q, 0x208);
        }
        if (blk) {
            blk->pNext = 0;
            *q->ppTail = blk;
            q->ppTail = &blk->pNext;
        }
        q->pCurr = blk;
        q->pCurrAddPos = (char*)blk;
        if (!q->pCurrHeadPos) {
            q->pCurrHeadPos = (char*)blk;
        }
    }
    void* presult = q->pCurrAddPos;
    q->Size++;
    q->pCurrAddPos += 0x10;
    return presult;
}
}   // namespace ns_BSTObjectArena_Reserve_char
