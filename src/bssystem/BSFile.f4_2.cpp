// Functions of bssystem/BSFile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <windows.h>
#include <io.h>

// @f4 0x141b542f0
namespace ns_BSFile_PageCache_ctor {
class BSIntrusiveRefCounted {public:BSIntrusiveRefCounted():refCount(0){}unsigned int refCount;};
class BSSystemFileAsyncFunctor {
public:
    BSSystemFileAsyncFunctor():uiState(0),Data(){}
    virtual ~BSSystemFileAsyncFunctor();
    volatile unsigned int uiState;
    unsigned int RequestingThread;
    OVERLAPPED Data;
};
class BSCriticalSection {public:BSCriticalSection(){InitializeCriticalSection(&section);}CRITICAL_SECTION section;};
class BSEventFlag {public:BSEventFlag():event(CreateEventA(0,FALSE,FALSE,0)){}HANDLE event;};
extern char MemoryManager_Instance_cbuffer[];extern unsigned int MemoryManager_Instance_uiinitFence;
class MemoryManager {
public:
    static MemoryManager& GetSingleton(){if(MemoryManager_Instance_uiinitFence!=2)UpdateInitState(MemoryManager_Instance_cbuffer,&MemoryManager_Instance_uiinitFence);return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);}
    void* Allocate(size_t,unsigned int,bool);
protected:static void UpdateInitState(char*,unsigned int*);
};
namespace BSBTreeFile {
struct PageInfo {uint64_t state[3];};
class PageInfoTable {
public:
    static unsigned int QRequiredTableSize(unsigned int);
    PageInfoTable(PageInfo**,unsigned int,PageInfo*,unsigned int);
    PageInfo *pAvail,*pLRU;
    PageInfo** ppTable;
    PageInfo* pInfoA;
    unsigned int uiTableSize,uiActiveCount,uiDirtyOnLRU;
};
template<int PageBits> class PageCache : public PageInfoTable {
public:
    __forceinline PageCache(PageInfo** table,unsigned int tableSize,PageInfo* info,unsigned int count,char* pages):PageInfoTable(table,tableSize,info,count),pMemory(pages),uiPageCount(count){}
    char* pMemory;
    unsigned int uiPageCount;
};
}
class BSFile {public:class PageCache;};
class BSFile::PageCache : public BSIntrusiveRefCounted {
public:
    struct PhysReadType : public BSSystemFileAsyncFunctor {PhysReadType():Transferred(0){}virtual ~PhysReadType();uint64_t Transferred;};
    struct ReadState {uint64_t TotalBytes,FilePage;volatile unsigned int Tag;unsigned int TagValue;};
    PageCache(unsigned int aPageCount);
    PhysReadType PhysRead;
    BSCriticalSection Prot;
    BSEventFlag ReadFinishedEvent;
    const unsigned int PageCount;
    void* pPageRoot;
    char* pMemoryRoot;
    BSBTreeFile::PageCache<16> Cache;
    ReadState* pReadStateA;
    static void* AllocatePages(unsigned int count){size_t bytes=size_t(count)<<16;void* pages=VirtualAlloc(0,bytes,MEM_RESERVE,PAGE_READWRITE);if(pages)VirtualAlloc(pages,bytes,MEM_COMMIT,PAGE_READWRITE);return pages;}
    static char* AllocateTable(unsigned int count){size_t bytes=(size_t(BSBTreeFile::PageInfoTable::QRequiredTableSize(count))+size_t(count)*3)*8;return static_cast<char*>(MemoryManager::GetSingleton().Allocate(bytes,0,false));}
};
// src: PC_PDB_2019 0x141b542f0
BSFile::PageCache::PageCache(unsigned int aPageCount):PageCount(aPageCount),pPageRoot(AllocatePages(aPageCount)),pMemoryRoot(AllocateTable(aPageCount)),Cache(reinterpret_cast<BSBTreeFile::PageInfo**>(pMemoryRoot),BSBTreeFile::PageInfoTable::QRequiredTableSize(aPageCount),reinterpret_cast<BSBTreeFile::PageInfo*>(pMemoryRoot+size_t(BSBTreeFile::PageInfoTable::QRequiredTableSize(aPageCount))*8),aPageCount,static_cast<char*>(pPageRoot)) {
    MemoryManager& memory=MemoryManager::GetSingleton();
    size_t bytes=size_t(aPageCount)*sizeof(ReadState);
    pReadStateA=static_cast<ReadState*>(memory.Allocate(bytes,0,false));
    memset(pReadStateA,0,bytes);
}
}   // namespace ns_BSFile_PageCache_ctor

// @f4 0x141b54c50
namespace ns_BSFile_ctor_char_NiFile_OpenMode_u_int64_bool {
class BSSystemFile;
extern BSSystemFile *BSSystemFile_ctor_BSSystemFile_Win32(BSSystemFile *self, BSSystemFile *source);
class BSSystemFile {
public:
  unsigned flags;
  void *file;
  BSSystemFile(BSSystemFile &&source) { BSSystemFile_ctor_BSSystemFile_Win32(this, &source); }
  ~BSSystemFile();
};

class NiFile {
public:
  enum OpenMode { ReadOnly, WriteOnly, ReadWrite, AppendOnly };
  virtual ~NiFile();
  size_t absoluteCurrentPos;
  size_t m_uiBufferAllocSize, m_uiBufferReadSize, m_uiPos, m_uiCurrentFilePos;
  char *m_pBuffer;
  BSSystemFile m_kFile;
  OpenMode m_eMode;
  bool m_bGood;
protected:
  NiFile();
};

struct PageCachePointer {
  void *ptr;
  PageCachePointer() : ptr(0) {}
};
class BSFile : public NiFile {
public:
  bool Exists() const {
    unsigned kind = m_kFile.flags & 0x3fffffff;
    if (kind == 0 || kind == 3) return true;
    return _access(pFileName, 0) != -1;
  }
  BSFile(const char *apName, OpenMode aeMode, size_t auiBufferSize, bool abTextMode);
  bool bUseAuxBuffer;
  char *m_pAuxBuffer;
  int iAuxTrueFilePos;
  unsigned iAuxBufferMinIndex, iAuxBufferMaxIndex;
  char pFileName[260];
  size_t uiResult, uiIOSize, uiTrueFilePos, uiFileSize;
  bool bVirtualAlloc;
  PageCachePointer spPageCache;
  unsigned PathID, uiStreamerPriority;
  unsigned char BasePageOffset;
  bool bReadThroughStreamer;
};
extern bool BSFile_Open(BSFile *self, bool, bool abTextMode);

// src: PC_PDB_2019 0x141b54c50
BSFile::BSFile(const char *apName, OpenMode aeMode, size_t auiBufferSize, bool abTextMode)
    : PathID(-1), bReadThroughStreamer(false) {
  m_eMode = aeMode;
  m_uiBufferAllocSize = auiBufferSize;
  m_uiBufferReadSize = 0;
  m_uiPos = 0;
  m_pBuffer = 0;
  { BSSystemFile oldFile(static_cast<BSSystemFile &&>(m_kFile)); }
  uiTrueFilePos = 0;
  uiIOSize = 0;
  uiResult = 0;
  uiFileSize = 0;
  bUseAuxBuffer = false;
  m_pAuxBuffer = 0;
  iAuxTrueFilePos = -1;
  iAuxBufferMinIndex = iAuxBufferMaxIndex = 0;
  if (strlen(apName) >= sizeof(pFileName)) {
    pFileName[0] = 0;
  } else {
    strcpy_s(pFileName, sizeof(pFileName), apName);
    if (aeMode == WriteOnly || aeMode == AppendOnly)
      BSFile_Open(this, false, abTextMode);
  }
  if (aeMode == ReadOnly) {
    m_bGood = Exists();
  }
}
}   // namespace ns_BSFile_ctor_char_NiFile_OpenMode_u_int64_bool
