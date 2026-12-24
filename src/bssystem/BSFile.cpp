// Functions of bssystem/BSFile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <string.h>
#include <wchar.h>
#include <stdlib.h>

// @f4 0x141b544c0
namespace ns_BSFile_PageCache_dtor {
extern "C" __declspec(dllimport) int __stdcall VirtualFree(void* address, size_t size, uint32_t freeType);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);

struct CriticalSection {
    uint64_t unk00, unk08, unk10, unk18, unk20;
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* block, bool aligned);

struct Pending {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
};

void BSBTreeFile_PageInfoTable_dtor(Pending* pending);
void BSSystemFileAsyncFunctor_dtor(void* base);

extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(CriticalSection* section);

namespace BSFile {
class PageCache {
public:
    // src: RTTI
    class PhysReadType {
    public:
        virtual ~PhysReadType() { BSSystemFileAsyncFunctor_dtor(this); }
    };
};
}

struct PageSource {
    uint64_t unk00;
    BSFile::PageCache::PhysReadType readType;
    uint64_t unk10, unk18, unk20, unk28, unk30, unk38;
    CriticalSection lock;
    void* handle;
    uint64_t unk70;
    void* pages;
    void* flags;
    Pending pending;
    void* counts;
};

static inline void ReleaseBlock(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

void BSFile_PageCache_dtor(PageSource* self)
{
    VirtualFree(self->pages, 0, 0x8000);
    ReleaseBlock(self->flags);
    ReleaseBlock(self->counts);
    BSBTreeFile_PageInfoTable_dtor(&self->pending);
    CloseHandle(self->handle);
    DeleteCriticalSection(&self->lock);
    self->readType.PhysReadType::~PhysReadType();
}
}   // namespace ns_BSFile_PageCache_dtor

// @f4 0x141b54590
namespace ns_BSFile_PageCache_ReadAt {
struct FileCriticalSection {
  void *debugInfo;
  int32_t lockCount, recursionCount;
  void *owningThread, *semaphore;
  uintptr_t spinCount;
};
extern "C" __declspec(dllimport) void
EnterCriticalSection(FileCriticalSection *);
extern "C" __declspec(dllimport) void
LeaveCriticalSection(FileCriticalSection *);
extern "C" __declspec(dllimport) unsigned long
WaitForSingleObjectEx(void *, unsigned long, int);
struct FilePageLock {
  FileCriticalSection *section;
  FilePageLock(FileCriticalSection &s) : section(&s) {
    EnterCriticalSection(section);
  }
  void release() {
    if (section)
      LeaveCriticalSection(section);
  }
};
struct FilePageSlot {
  FilePageSlot *next, *prev;
  unsigned state, key;
};
struct FilePageIndex {
  FilePageSlot *unused, *active, **buckets, *entries;
  unsigned bucketCount;
  size_t allocationSize;
  char *buffer;
};
struct FilePageRead {
  size_t transferred, key;
  volatile unsigned completed;
  unsigned requested;
};
struct FilePageCache {
  char state[8];
  char operation[0x30];
  size_t bytesRead;
  FileCriticalSection lock;
  void *event;
  unsigned pages;
  void *pageStorage;
  void *indexStorage;
  FilePageIndex index;
  unsigned indexPageCount;
  FilePageRead *reads;
};
bool BSBTreeFile_PageInfoTable_AcquireInfo_BSBTreeFile_PageInfo_u_int64_u_int64_u_int64_u_int64(FilePageIndex *, FilePageSlot **, size_t, size_t *, size_t *,
                   size_t);
void BSBTreeFile_PageInfoTable_ReleaseInfo(FilePageIndex *, FilePageSlot **);

struct PageSource {
  unsigned flags;
  unsigned setStatus(unsigned status) {
    flags = (flags & 0x80000000u) | status;
    return status;
  }
};
unsigned BSSystemFile_DoReadAsync(PageSource *, char *, size_t, size_t, void *);
bool BSSystemFileAsyncFunctor_Test(void *);
unsigned BSSystemFile_DoReadAt(PageSource *, char *, size_t, size_t, FilePageRead *);
extern "C" __declspec(dllimport) int memcpy_s(void *, size_t, const void *,
                                              size_t);
unsigned BSFile_PageCache_ReadAt(FilePageCache *cache, PageSource *source,
                       unsigned char stream, void *output, size_t bytes,
                       size_t offset, size_t &transferred) {
  unsigned error = 0;
  size_t total = 0, existing = 0, oldKey = 0;
  size_t prefix = size_t(stream) << 24;
  size_t page = offset >> 16;
  offset &= 0xffff;
  char *destination = static_cast<char *>(output);
  while (bytes && !error) {
    size_t chunk = 65536 - offset;
    if (bytes < chunk)
      chunk = bytes;
    FilePageLock lock(cache->lock);
    FilePageIndex *index = &cache->index;
    FilePageSlot *entry = 0;
    char *buffer =
        BSBTreeFile_PageInfoTable_AcquireInfo_BSBTreeFile_PageInfo_u_int64_u_int64_u_int64_u_int64(index, &entry, (prefix | page) + 1, &oldKey, &existing, 1)
            ? index->buffer + ((entry - index->entries) << 16)
            : 0;
    size_t slot = (size_t(buffer) - size_t(index->buffer)) >> 16;
    FilePageSlot *record = index->entries + slot;
    ptrdiff_t i = record - cache->index.entries;
    FilePageRead *const &reads = cache->reads;
    while (reads[i].completed != reads[i].requested)
      WaitForSingleObjectEx(cache->event, ~0UL, 0);
    if (!existing) {
      if (static_cast<unsigned char>(source->flags >> 31) & 1) {
        unsigned status =
            BSSystemFile_DoReadAsync(source, buffer, 65536, page << 16, cache->operation);
        source->setStatus(status);
        while (!BSSystemFileAsyncFunctor_Test(cache->operation))
          WaitForSingleObjectEx(cache->event, ~0UL, 1);
        reads[i].transferred = cache->bytesRead;
      } else {
        error = source->setStatus(
            BSSystemFile_DoReadAt(source, buffer, 65536, page << 16, &reads[i]));
      }
    }
    size_t copy = reads[i].transferred < chunk ? reads[i].transferred : chunk;
    memcpy_s(destination, copy, buffer + offset, copy);
    bytes -= chunk;
    total += copy;
    destination += copy;
    offset = 0;
    FilePageSlot *release =
        index->entries + ((size_t(buffer) - size_t(index->buffer)) >> 16);
    BSBTreeFile_PageInfoTable_ReleaseInfo(index, &release);
    lock.release();
    ++page;
  }
  transferred = total;
  return error;
}
}   // namespace ns_BSFile_PageCache_ReadAt

// @f4 0x141b54900
namespace ns_BSFile_PageCache_PrefetchAt {
struct FileCriticalSection {
  void *debugInfo;
  int32_t lockCount, recursionCount;
  void *owningThread, *semaphore;
  uintptr_t spinCount;
};
extern "C" __declspec(dllimport) void
EnterCriticalSection(FileCriticalSection *);
extern "C" __declspec(dllimport) void
LeaveCriticalSection(FileCriticalSection *);
extern "C" __declspec(dllimport) unsigned long
WaitForSingleObjectEx(void *, unsigned long, int);
struct FilePageLock {
  FileCriticalSection *section;
  FilePageLock(FileCriticalSection &s) : section(&s) {
    EnterCriticalSection(section);
  }
  void release() {
    if (section)
      LeaveCriticalSection(section);
  }
};
struct FilePageSlot {
  FilePageSlot *next, *prev;
  unsigned state, key;
};
struct FilePageIndex {
  FilePageSlot *unused, *active, **buckets, *entries;
  unsigned bucketCount;
  size_t allocationSize;
  char *buffer;
};
struct FilePageRead {
  size_t transferred, key;
  volatile unsigned completed;
  unsigned requested;
};
struct FilePageCache {
  char cacheState[0x40];
  FileCriticalSection lock;
  void *event;
  unsigned pages;
  void *pageStorage;
  void *indexStorage;
  FilePageIndex index;
  unsigned indexPageCount;
  FilePageRead *reads;
};
struct FileReadService;
struct FileRequest;
bool BSBTreeFile_PageInfoTable_AcquireInfo_BSBTreeFile_PageInfo_u_int64_u_int64_u_int64_u_int64(FilePageIndex *, FilePageSlot **, size_t, size_t *, size_t *,
                   size_t);
void BSBTreeFile_PageInfoTable_ReleaseInfo(FilePageIndex *, FilePageSlot **);
unsigned BSSystemFileStreamer_ReadAtAsync(FileReadService *, FileRequest *, char *, size_t, size_t,
                       unsigned, volatile unsigned *, volatile unsigned *,
                       void **, bool, FilePageRead *);
// src: BSFile::PageCache physical-read functor RTTI and the prefetch caller
void BSFile_PageCache_PrefetchAt(FilePageCache *cache, FileReadService *file,
                   unsigned char stream, FileRequest *request, size_t bytes,
                   size_t offset, unsigned priority) {
  size_t prefix = size_t(stream) << 24;
  size_t page = offset >> 16;
  size_t limit = size_t(cache->pages) << 15;
  unsigned error = 0;
  size_t existing = 0, oldKey = 0;
  size_t aligned = (bytes + 0xffff) & 0xffff0000U;
  size_t remaining = aligned < limit ? aligned : limit;
  while (remaining && !error) {
    FilePageLock lock(cache->lock);
    size_t key = (prefix | page) + 1;
    FilePageIndex *index = &cache->index;
    FilePageSlot *entry = 0;
    char *buffer = BSBTreeFile_PageInfoTable_AcquireInfo_BSBTreeFile_PageInfo_u_int64_u_int64_u_int64_u_int64(index, &entry, key, &oldKey, &existing, 1)
                       ? index->buffer + ((entry - index->entries) << 16)
                       : 0;
    if (!existing) {
      size_t slot = (size_t(buffer) - size_t(index->buffer)) >> 16;
      FilePageSlot *record = index->entries + slot;
      ptrdiff_t i = record - cache->index.entries;
      FilePageRead *const &reads = cache->reads;
      while (reads[i].completed != reads[i].requested)
        WaitForSingleObjectEx(cache->event, ~0UL, 0);
      reads[i].key = key;
      reads[i].requested = 0;
      reads[i].completed = 0;
      reads[i].transferred = 0;
      FilePageRead *read = &reads[i];
      error = BSSystemFileStreamer_ReadAtAsync(file, request, buffer, 65536, page << 16, priority,
                            &read->completed, &read->requested, &cache->event,
                            false, read);
    }
    FilePageSlot *release =
        index->entries + ((size_t(buffer) - size_t(index->buffer)) >> 16);
    BSBTreeFile_PageInfoTable_ReleaseInfo(index, &release);
    lock.release();
    ++page;
    remaining -= 65536;
  }
}
}   // namespace ns_BSFile_PageCache_PrefetchAt

// @f4 0x141b54c40
namespace ns_BSFile_PageCache_PhysReadType_operator_call {
// src: RTTI
class BSFile {
public:
    class PageCache {
    public:
        // src: RTTI
        class PhysReadType {
        public:
            // src: RTTI (vtable)
            virtual void BSFile_PageCache_PhysReadType_operator_call(uint64_t a, void* b);

            uint64_t unk08;
            uint64_t unk10;
            uint64_t unk18;
            uint64_t unk20;
            uint64_t unk28;
            void* unk30;
        };
    };
};

void BSFile::PageCache::PhysReadType::BSFile_PageCache_PhysReadType_operator_call(uint64_t a, void* b) {
    unk30 = b;
}
}   // namespace ns_BSFile_PageCache_PhysReadType_operator_call

// @f4 0x141b54da0
namespace ns_BSFile_dtor {
extern "C" void BSFile_Close(void* self);
extern "C" void BSSystemFileStreamer_ID_dtor(void* self);
extern "C" void BSFile_PageCache_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void NiFile_dtor(void* self);
extern "C" void* BSFile_vftable;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" int MemoryManager_Instance_cbuffer;

struct RefCounted {
    volatile long refCount;
};

struct Cls {
    void* vtable;
    uint8_t unk08[0x190];
    RefCounted* unk_198;
    uint8_t unk_1a0[0x10];
};

extern "C" void BSFile_dtor(Cls* self)
{
    self->vtable = &BSFile_vftable;
    BSFile_Close(self);
    BSSystemFileStreamer_ID_dtor(&self->unk_1a0);
    RefCounted* rbx = self->unk_198;
    if (rbx != nullptr) {
        if (_InterlockedDecrement(&rbx->refCount) == 0) {
            BSFile_PageCache_dtor(rbx);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rbx, false);
        }
    }
    NiFile_dtor(self);
}
}   // namespace ns_BSFile_dtor

// @f4 0x141b54e30
namespace ns_BSFile_EnableReadThroughStreamer {
class Object;

struct Member6c_Object
{
	char data[0x134];
};

struct Member1a0_Object
{
	char data[0x4];
};

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7(unsigned __int64, unsigned int);
	char pad08[0x20];
	unsigned __int64 u28;
	char pad30[0x18];
	unsigned int u48;
	char pad4c[0x20];
	Member6c_Object k6c;
	Member1a0_Object k1a0;
	unsigned int u1a4;
	char pad1a8[0x1];
	unsigned char u1a9;
};

extern unsigned int NiFile_ms_iSeekSet;
unsigned char BSSystemFileStreamer_QEnabled();
void BSSystemFileStreamer_GetIDForPath_BSSystemFileStreamer_ID_char(void*, void*);

void BSFile_EnableReadThroughStreamer(Object* apThis, unsigned char auiArg1, unsigned int auiArg2)
{
	apThis->u1a4 = (unsigned int)auiArg2;
	if ((unsigned char)auiArg1 != apThis->u1a9)
	{
	if (!(unsigned char)auiArg1)
	{
	apThis->V7(apThis->u28, NiFile_ms_iSeekSet);
	apThis->u1a9 = (unsigned char)((unsigned char)auiArg1);
	return;
	}
	if (!apThis->u48)
	{
	unsigned char r1 = BSSystemFileStreamer_QEnabled();
	if ((unsigned char)r1)
	{
	BSSystemFileStreamer_GetIDForPath_BSSystemFileStreamer_ID_char(&apThis->k1a0, &apThis->k6c);
	apThis->u1a9 = (unsigned char)((unsigned char)auiArg1);
	}
	}
	}
}
}   // namespace ns_BSFile_EnableReadThroughStreamer

// @f4 0x141b54eb0
namespace ns_BSFile_GetLastSaveTime {
extern "C" __declspec(dllimport) void* __stdcall FindFirstFileA(const char* name, void* data);
extern "C" __declspec(dllimport) int __stdcall FileTimeToSystemTime(const void* fileTime, void* systemTime);
extern "C" __declspec(dllimport) int __stdcall SystemTimeToTzSpecificLocalTime(const void* tz, const void* utc, void* local);
extern "C" __declspec(dllimport) int __stdcall FindClose(void* handle);

struct Cls {
    uint8_t unk00[0x38];
    uint32_t unk38;
    uint8_t unk3c[0x30];
    char unk6c[0x104];
};

struct Out {
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" Out* BSFile_GetLastSaveTime(Cls* self, Out* out)
{
    out->unk00 = 0;
    out->unk08 = 0;
    uint32_t flags = self->unk38 & 0x3fffffffU;
    if (flags != 0 && flags != 3) {
        return out;
    }
    uint8_t findData[0x140];
    void* handle = FindFirstFileA(self->unk6c, findData);
    if (handle != reinterpret_cast<void*>(static_cast<intptr_t>(-1))) {
        uint64_t fileTime = *reinterpret_cast<uint64_t*>(findData + 0x14);
        uint8_t systemTime[0x10];
        FileTimeToSystemTime(&fileTime, systemTime);
        SystemTimeToTzSpecificLocalTime(nullptr, systemTime, out);
    }
    FindClose(handle);
    return out;
}
}   // namespace ns_BSFile_GetLastSaveTime

// @f4 0x141b54f60
namespace ns_BSFile_Close {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

// Returns the memory manager, initialising it on first use.
inline MemoryManager* GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct StateGuard {
    uint64_t unk00;
    uint64_t unk08;
};
struct ScratchBuffer;
void NiFile_Flush(ScratchBuffer* buffer);
void BSSystemFile_ctor_BSSystemFile_Win32(StateGuard* guard, uint32_t* state);
void BSSystemFile_dtor(StateGuard* guard);

struct ScratchBuffer {
    void BSFile_Close();

    uint8_t unk00[0x30];
    void* memory;
    uint32_t state;
    uint8_t unk3c[0x10];
    bool active;
};

// Releases the buffer.
void ScratchBuffer::BSFile_Close() {
    if (active) {
        uint32_t current = state & 0x3fffffff;
        if (current == 0 || current == 3) {
            NiFile_Flush(this);
        }
    }
    StateGuard guard;
    BSSystemFile_ctor_BSSystemFile_Win32(&guard, &state);
    BSSystemFile_dtor(&guard);
    void* block = memory;
    if (block) {
        GetMemoryManager()->Deallocate(block, false);
        memory = 0;
    }
    active = false;
}
}   // namespace ns_BSFile_Close

// @f4 0x141b55290
namespace ns_BSFile_OpenByFilePointer {
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* block, bool aligned);

struct Pending {
    uint32_t flags;
    uint32_t unk04, unk08, unk0c, unk10;
};

// src: RTTI
class BSFile;

void BSSystemFile_operator_assign_BSSystemFile_Win32(Pending* pending, void* argument);
void BSFile_CheckIsGood(BSFile* file);

// src: RTTI
class BSFile {
public:
    uint64_t unk00, unk08, unk10;
    void* unk18;
    void* unk20;
    uint64_t unk28;
    void* buffer;
    Pending pending;
    bool ready;

    bool OpenByFilePointer(void* argument);
};

static inline void ReleaseBlock(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

bool BSFile::OpenByFilePointer(void* argument)
{
    uint32_t state = pending.flags & 0x3fffffff;
    if (state == 0 || state == 3)
        return true;
    void* block = buffer;
    unk20 = 0;
    unk18 = 0;
    if (block) {
        ReleaseBlock(block);
        buffer = 0;
    }
    BSSystemFile_operator_assign_BSSystemFile_Win32(&pending, argument);
    BSFile_CheckIsGood(this);
    return ready;
}
}   // namespace ns_BSFile_OpenByFilePointer

// @f4 0x141b55360
namespace ns_BSFile_GetSize {
// A buffered file.  src: RTTI (the class owning this virtual function)
class BSFile {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Seek(int64_t offset, int32_t origin);

    void NiFile_Flush();
    uint64_t NiFile_GetFileSize();
    uint64_t GetSize();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t mode;
    uint32_t unk3C;
    uint64_t unk40;
    uint32_t bufferState;
    uint32_t unk4C;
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
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t size;
};

// Works the file's size out again: a buffer in state 1 or 3 is flushed first, the file is rewound, and for files
// opened in mode 0 or 3 the size is read from the system. Returns the size.
uint64_t BSFile::GetSize()
{
    size = 0;
    if (bufferState == 1 || bufferState == 3) {
        NiFile_Flush();
    }
    Seek(0, 0);
    uint32_t openMode = mode & 0x3FFFFFFF;
    if (openMode == 0 || openMode == 3) {
        size = NiFile_GetFileSize();
    }
    return size;
}
}   // namespace ns_BSFile_GetSize

// @f4 0x141b553d0
namespace ns_BSFile_ReadString_BSStringT_wchar_t_1_DynamicMemoryManagementPol_u_int64 {
// Source: disassembly of 0x141b553d0 + PC_PDB_2019 facts: PDB function facts (name, params arString / auiMaxLength, locals ptempBuf / ch),
// PDB class layouts of NiBinaryStream, NiFile, BSSystemFile, BSFile, BSStringT; exe vftable ??_7BSFile@@6B@ slots named by PDB function facts.

// src: PC_PDB_2019 DynamicMemoryManagementPol (empty policy base)
template <class T, int N>
class DynamicMemoryManagementPol {
};

// src: PC_PDB_2019 BSStringT<wchar_t,-1,DynamicMemoryManagementPol> (bscore/bsstring.h:459, 16 bytes)
template <class T, int N, template <class, int> class Pol>
class BSStringT : public Pol<T, N> {
public:
    bool Set(const T* apString, uint64_t auiLength);   // src: PC_PDB_2019 BSStringT::Set (map name)
    BSStringT& operator+=(const T* apString);          // src: PC_PDB_2019 BSStringT::operator+= (map name)
    // src: reasoned (the string length, counted when it does not fit the 16-bit field)
    unsigned int GetLength() const { return sLen == 0xFFFF ? (unsigned int)wcslen(pString) : sLen; }

    T* pString;               // 0x00
    unsigned short sLen;      // 0x08
    unsigned short sMaxLen;   // 0x0a
};

// src: PC_PDB_2019 BSSystemFile (bssystem/bssystemfile.h:42, 16 bytes)
class BSSystemFile {
public:
    unsigned int uiFlags;   // 0x00
    void* hFile;            // 0x08
};

// src: PC_PDB_2019 NiBinaryStream (16 bytes, vtable from ??_7NiBinaryStream@@6B@)
class NiBinaryStream {
public:
    struct BufferInfo;   // src: PC_PDB_2019 NiBinaryStream::BufferInfo
    virtual ~NiBinaryStream();
    virtual bool IsGood() = 0;                                 // src: reasoned (slot 1, pure in the base vtable)
    virtual void Seek(int64_t iNumBytes) = 0;                  // src: PC_PDB_2019 NiFile::Seek (slot 2)
    virtual uint64_t GetPosition() const;                      // src: PC_PDB_2019 NiBinaryStream::GetPosition (slot 3)
    virtual void GetBufferInfo(BufferInfo& aInfo);             // src: PC_PDB_2019 NiFile::GetBufferInfo (slot 4)
private:
    virtual uint64_t DoRead(void* apBuffer, uint64_t auiBytes) = 0;          // src: PC_PDB_2019 BSFile::DoRead (slot 5)
    virtual uint64_t DoWrite(const void* apBuffer, uint64_t auiBytes) = 0;   // src: PC_PDB_2019 BSFile::DoWrite (slot 6)
public:
    uint64_t m_uiAbsoluteCurrentPos;   // 0x08
};

// src: PC_PDB_2019 NiFile (80 bytes)
class NiFile : public NiBinaryStream {
public:
    virtual void Seek(int64_t iOffset, int iWhence);   // src: PC_PDB_2019 BSFile::Seek (slot 7); src: reasoned (param names)
    virtual uint64_t GetFileSize() const;              // src: PC_PDB_2019 BSFile::GetFileSize (slot 8)

    uint64_t m_uiBufferAllocSize;     // 0x10
    uint64_t m_uiBufferReadSize;      // 0x18
    uint64_t m_uiPos;                 // 0x20
    uint64_t m_uiCurrentFilePos;      // 0x28
    char* m_pBuffer;                  // 0x30
    BSSystemFile m_kSystemFile;       // 0x38
    int m_eMode;                      // 0x48 NiFile::OpenMode
    bool m_bGood;                     // 0x4c
};

// src: PC_PDB_2019 BSFile (bssystem/bsfile.h:111)
class BSFile : public NiFile {
public:
    virtual bool Open(bool abA, bool abB);                         // src: PC_PDB_2019 BSFile::Open (slot 9); src: reasoned (param names)
    virtual bool OpenByFilePointer(BSSystemFile* apFile);           // src: PC_PDB_2019 BSFile::OpenByFilePointer (slot 10); src: reasoned (param name)
    virtual uint64_t GetSize();                                     // src: PC_PDB_2019 BSFile::GetSize (slot 11)
    virtual uint64_t ReadString(BSStringT<char, -1, DynamicMemoryManagementPol>& arString, uint64_t auiMaxLength);      // src: PC_PDB_2019 BSFile::ReadString (slot 12)
    virtual uint64_t ReadString(BSStringT<wchar_t, -1, DynamicMemoryManagementPol>& arString, uint64_t auiMaxLength);   // src: PC_PDB_2019 BSFile::ReadString (slot 13)
private:
    virtual uint64_t DoRead(void* apBuffer, uint64_t auiBytes);          // src: PC_PDB_2019 BSFile::DoRead (private, slot 5)
    virtual uint64_t DoWrite(const void* apBuffer, uint64_t auiBytes);   // src: PC_PDB_2019 BSFile::DoWrite (private, slot 6)
};

// src: PC_PDB_2019 0x141b553d0
uint64_t BSFile::ReadString(BSStringT<wchar_t, -1, DynamicMemoryManagementPol>& arString, uint64_t auiMaxLength)
{
    unsigned int uiState = m_kSystemFile.uiFlags & 0x3FFFFFFF;   // src: reasoned (the file state bits)
    if (uiState != 0 && uiState != 3)
        Open(false, false);

    wchar_t ptempBuf[260];   // src: PC_PDB_2019 0x141b553d0 local ptempBuf
    wchar_t ch;              // src: PC_PDB_2019 0x141b553d0 local ch
    uint64_t uiTotal = 0;   // src: reasoned (characters stored so far)
    uint64_t uiBytes = 0;   // src: reasoned (bytes read so far)
    uint64_t i = 0;         // src: reasoned (index in the chunk)
    for (;;) {
        uint64_t uiRead = DoRead(&ch, sizeof(ch));   // src: reasoned (bytes this read gave)
        uiBytes += uiRead;
        if (uiRead != sizeof(ch))
            ch = 0;
        if (uiBytes > auiMaxLength)
            ch = 0;
        ptempBuf[i++] = ch;
        if (i == 259 || !ch) {
            ptempBuf[i] = 0;
            if (uiTotal)
                arString += ptempBuf;
            else
                arString.Set(ptempBuf, 0);
            uiTotal += i;
            if (!ch)   // Q14: the end test sits inside the chunk flush, so the index reset follows it as in the game
                break;
            i = 0;
        }
    }
    return arString.GetLength();
}
}   // namespace ns_BSFile_ReadString_BSStringT_wchar_t_1_DynamicMemoryManagementPol_u_int64

// @f4 0x141b55500
namespace ns_BSFile_ReadString_BSStringT_char_1_DynamicMemoryManagementPol_u_int64 {
class DynamicMemoryManagementPol;

template <class T, int N, class Policy>
class BSStringT
{
public:
    bool Set(const T* apString, unsigned __int64 auiLength);
    BSStringT& operator+=(const T* apString);

    unsigned int GetLength() const
    {
        if (sLen == 0xffff)
            return static_cast<unsigned int>(strlen(pString));
        return sLen;
    }

    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void vfunc01();
    virtual void vfunc02();
    virtual void vfunc03();
    virtual void vfunc04();
    virtual unsigned __int64 DoRead(void* apBuffer, unsigned __int64 auiBytes);
    virtual void vfunc06();
    virtual void vfunc07();
    virtual void vfunc08();
    virtual void DoSeek(__int64 aiOffset, int aiWhence);

    unsigned __int64 uiAbsoluteCurrentPos;
};

class NiFile : public NiBinaryStream
{
public:
    enum OpenMode
    {
        READ_ONLY = 0,
        WRITE_ONLY = 1,
        APPEND_ONLY = 2,
        READ_WRITE = 3
    };

    OpenMode GetOpenMode() const { return static_cast<OpenMode>(uiMode & 0x3fffffff); }

    void* pBuffer;
    unsigned __int64 uiBufferAllocSize;
    unsigned __int64 uiBufferReadSize;
    unsigned __int64 uiPos;
    unsigned __int64 uiLength;
    unsigned int uiMode;
};

class BSFile : public NiFile
{
public:
    virtual unsigned __int64 ReadString(BSStringT<char, -1, DynamicMemoryManagementPol>& arString, unsigned __int64 auiMaxLength);
};

// src: PC_PDB_2019 0x141b55500
unsigned __int64 BSFile::ReadString(BSStringT<char, -1, DynamicMemoryManagementPol>& arString, unsigned __int64 auiMaxLength)
{
    if (GetOpenMode() != READ_ONLY && GetOpenMode() != READ_WRITE)
        DoSeek(0, 0);

    char ptempBuf[260];
    char ch;
    unsigned __int64 uiStored = 0;
    unsigned __int64 uiTotalRead = 0;
    unsigned __int64 uiCount = 0;
    for (;;)
    {
        unsigned __int64 uiRead = DoRead(&ch, 1);
        uiTotalRead += uiRead;
        if (uiRead != 1)
            ch = 0;
        if (uiTotalRead > auiMaxLength)
            ch = 0;
        ptempBuf[uiCount++] = ch;
        if (uiCount == 259 || !ch)
        {
            ptempBuf[uiCount] = 0;
            if (uiStored)
                arString += ptempBuf;
            else
                arString.Set(ptempBuf, 0);
            uiStored += uiCount;
            if (!ch)
                break;
            uiCount = 0;
        }
    }

    return arString.GetLength();
}
}   // namespace ns_BSFile_ReadString_BSStringT_char_1_DynamicMemoryManagementPol_u_int64

// @f4 0x141b55620
namespace ns_BSFile_GetLine {
struct Cls {
    virtual uint64_t Read(void* out, uint32_t count);
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" uint64_t BSFile_GetLine(Cls* self, char* buf, uint64_t size, uint16_t terminator)
{
    uint64_t total = 0;
    uint64_t written = 0;
    if (size > 1) {
        uint64_t idx = 1;
        do {
            void** vtbl = *reinterpret_cast<void***>(self);
            char ch;
            uint64_t n = reinterpret_cast<uint64_t(*)(Cls*, char*, uint32_t)>(vtbl[5])(self, &ch, 1);
            self->unk08 += n;
            total += n;
            if (n != 1) {
                break;
            }
            if (static_cast<int32_t>(ch) == static_cast<int32_t>(terminator)) {
                break;
            }
            buf[idx - 1] = ch;
            ++idx;
            ++written;
        } while (idx < size);
    }
    buf[written] = 0;
    return total;
}
}   // namespace ns_BSFile_GetLine

// @f4 0x141b556d0
namespace ns_BSFile_WriteString_BSStringT_wchar_t_1_DynamicMemoryManagementPol_bool {
extern "C" char string_1912;

struct Cls {
    uint8_t unk00[8];
    uint64_t unk08;
    uint8_t unk10[0x170];
    uint64_t unk180;
};

struct Arg {
    void* data;
    uint16_t unk08;
};

extern "C" uint64_t BSFile_WriteString(Cls* self, Arg* arg, uint8_t flag)
{
    uint16_t ax = arg->unk08;
    uint32_t count;
    if (ax == 0xFFFF) {
        void* r9 = arg->data;
        uint64_t rax = 0xFFFFFFFFFFFFFFFFULL;
        do {
            ++rax;
        } while (*reinterpret_cast<uint16_t*>(static_cast<uint8_t*>(r9) + rax * 2) != 0);
        count = static_cast<uint32_t>(rax);
    } else {
        count = ax;
    }
    void* rcx = arg->data;
    uint64_t* r9 = *reinterpret_cast<uint64_t**>(self);
    void* rdx = &string_1912;
    if (rcx != nullptr) {
        rdx = rcx;
    }
    uint64_t r8 = (flag != 0) ? 1ULL : 0ULL;
    r8 += count;
    r8 += r8;
    typedef uint64_t (*Fn)(Cls*, void*, uint64_t);
    uint64_t rax = reinterpret_cast<Fn>(r9[6])(self, rdx, r8);
    self->unk08 += rax;
    self->unk180 += rax;
    return rax >> 1;
}
}   // namespace ns_BSFile_WriteString_BSStringT_wchar_t_1_DynamicMemoryManagementPol_bool

// @f4 0x141b55750
namespace ns_BSFile_WriteString_BSStringT_char_1_DynamicMemoryManagementPol_bool {
// src: PC_PDB_2019 0x141b55750

class DynamicMemoryManagementPol {};

template <typename CharT, int MaxLen, class MemoryPolicy>
class BSStringT {
public:
    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;

    size_t QLength() const {
        if (sLen == 0xffff) {
            size_t len = (size_t)-1;
            do {
                len++;
            } while (pString[len] != '\0');
            return len;
        }
        return sLen;
    }

    operator const char*() const {
        return pString ? pString : "";
    }
};

class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual unsigned __int64 DoWrite(const void* pvBuffer, unsigned __int64 uiBytes);

    unsigned __int64 m_uiAbsoluteCurrentPos;
};

class NiFile : public NiBinaryStream {
public:
    char pad10[0x50 - 0x10];
};

class BSFile : public NiFile {
public:
    char pad50[0x180 - 0x50];
    unsigned __int64 uiTrueFilePos;

    virtual unsigned __int64 WriteString(BSStringT<char, -1, DynamicMemoryManagementPol> const& arString, bool abBinary);
};

unsigned __int64 BSFile::WriteString(BSStringT<char, -1, DynamicMemoryManagementPol> const& arString, bool abBinary)
{
    unsigned __int64 written = DoWrite(arString, (unsigned __int64)(abBinary ? 1 : 0) + (unsigned int)arString.QLength());
    m_uiAbsoluteCurrentPos += written;
    uiTrueFilePos += written;
    return written;
}
}   // namespace ns_BSFile_WriteString_BSStringT_char_1_DynamicMemoryManagementPol_bool

// @f4 0x141b557d0
namespace ns_BSFile_WriteString_BSFixedStringWCS_bool {
// src: PC_PDB_2019 0x141b557d0

class BSFixedStringWCS {
public:
    unsigned int QLength() const;
    wchar_t const* QString() const;
};

class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual unsigned __int64 DoWrite(const void* pvBuffer, unsigned __int64 uiBytes);

    unsigned __int64 m_uiAbsoluteCurrentPos;
};

class NiFile : public NiBinaryStream {
public:
    char pad10[0x50 - 0x10];
};

class BSFile : public NiFile {
public:
    char pad50[0x180 - 0x50];
    unsigned __int64 uiTrueFilePos;

    unsigned __int64 WriteString(BSFixedStringWCS const& arString, bool abBinary);
};

unsigned __int64 BSFile::WriteString(BSFixedStringWCS const& arString, bool abBinary)
{
    unsigned __int64 size = (unsigned __int64)(arString.QLength() + (abBinary ? 1 : 0)) * sizeof(wchar_t);
    const wchar_t* str = arString.QString();
    unsigned __int64 written = DoWrite(str, size);
    m_uiAbsoluteCurrentPos += written;
    uiTrueFilePos += written;
    return written / sizeof(wchar_t);
}
}   // namespace ns_BSFile_WriteString_BSFixedStringWCS_bool

// @f4 0x141b55840
namespace ns_BSFile_WriteString_BSFixedStringCS_bool {
// src: PC_PDB_2019 0x141b55840
class BSFixedStringCS
{
public:
    unsigned int QLength() const;
    const char* QString() const;
    void* pData;
};

class BSFile
{
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4(); virtual void V5();
    virtual unsigned __int64 V6(const void* apBuffer, unsigned __int64 auiBytes); // slot 6
    unsigned __int64 Write(const void* apBuffer, unsigned __int64 auiBytes)
    {
        unsigned __int64 uiWritten = V6(apBuffer, auiBytes);
        uiPos += uiWritten;
        return uiWritten;
    }
    unsigned __int64 WriteString(const BSFixedStringCS& arString, bool abBinary);
    unsigned __int64 uiPos; // 0x08
    char pad[0x170];
    unsigned __int64 uiTrueLength; // 0x180
};

unsigned __int64 BSFile::WriteString(const BSFixedStringCS& arString, bool abBinary)
{
    unsigned __int64 uiWritten = Write(arString.QString(), arString.QLength() + (abBinary ? 1 : 0));
    uiTrueLength += uiWritten;
    return uiWritten;
}
}   // namespace ns_BSFile_WriteString_BSFixedStringCS_bool

// @f4 0x141b558b0
namespace ns_BSFile_Exist {
extern "C" int (*imp_access)(const char*, int);

struct BSFile_Exist_Struct {
    uint8_t unk00[0x38];
    uint32_t unk38;
    uint8_t unk3c[0x30];
    char path[0x100];
};

extern "C" bool BSFile_Exist(BSFile_Exist_Struct* self)
{
    uint32_t state = self->unk38 & 0x3FFFFFFF;
    if (state == 0 || state == 3) {
        return true;
    }
    return imp_access(self->path, 0) != -1;
}
}   // namespace ns_BSFile_Exist

// @f4 0x141b558f0
namespace ns_BSFile_Seek {
extern "C" int NiFile_ms_iSeekSet;   // NiFile seek origin: set
extern "C" int NiFile_ms_iSeekCur;   // NiFile seek origin: current
extern "C" int NiFile_ms_iSeekEnd;   // NiFile seek origin: end

class NiFile {
public:
    enum OpenMode { READ_ONLY, WRITE_ONLY, APPEND_ONLY };

    virtual ~NiFile();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Seek(__int64 aiOffset, int aiWhence);
    virtual void Unk0A();
    virtual unsigned __int64 GetFileSize() const;

protected:
    bool Flush();

    unsigned __int64 m_uiAbsoluteCurrentPos;
    unsigned __int64 m_uiBufferAllocSize;
    __int64 m_uiBufferReadSize;
    __int64 m_uiPos;
    unsigned __int64 m_uiFilePos;
    void* m_pBuffer;
    void* m_pFile;
    void* m_pDirectBuffer;
    OpenMode m_eMode;
    bool m_bGood;
};

class BSFile : public NiFile {
public:
    virtual void Seek(__int64 aiOffset, int aiWhence);

    bool bUseAuxBuffer;
    char* m_pAuxBuffer;
    int iAuxTrueFilePos;
    unsigned int iAuxBufferMinIndex;
    unsigned int iAuxBufferMaxIndex;
    char pFileName[260];
    unsigned __int64 uiResult;
    unsigned __int64 uiIOSize;
    unsigned __int64 uiTrueFilePos;
    unsigned __int64 uiFileSize;
    bool bVirtualAlloc;
    void* spPageCache;
    unsigned int PathID;
    unsigned int uiStreamerPriority;
    unsigned char BasePageOffset;
    bool bReadThroughStreamer;
};

// src: PC_PDB_2019 0x141b558f0
void BSFile::Seek(__int64 aiOffset, int aiWhence)
{
    unsigned __int64 uiSize = 0;
    unsigned __int64 uiNewPos;
    if (aiWhence == NiFile_ms_iSeekSet) {
        uiNewPos = aiOffset;
        if (m_eMode == READ_ONLY) {
            aiWhence = NiFile_ms_iSeekCur;
            aiOffset -= uiTrueFilePos;
        }
    } else if (aiWhence == NiFile_ms_iSeekCur) {
        uiNewPos = uiTrueFilePos + aiOffset;
    } else if (aiWhence == NiFile_ms_iSeekEnd) {
        uiSize = GetFileSize();
        uiNewPos = uiSize - aiOffset;
    } else {
        uiNewPos = uiTrueFilePos;
    }

    if (uiNewPos == uiTrueFilePos)
        return;
    uiTrueFilePos = uiNewPos;

    if (!bReadThroughStreamer && !spPageCache) {
        NiFile::Seek(aiOffset, aiWhence);
        return;
    }

    if (aiWhence == NiFile_ms_iSeekCur) {
        __int64 iNewPos = m_uiPos + aiOffset;
        if (iNewPos >= 0 && iNewPos < m_uiBufferReadSize) {
            m_uiPos = iNewPos;
            m_uiAbsoluteCurrentPos += aiOffset;
            return;
        }
        m_uiFilePos += m_uiPos - m_uiBufferReadSize + aiOffset;
    } else if (aiWhence == NiFile_ms_iSeekSet) {
        m_uiFilePos = (unsigned int)aiOffset;
    } else {
        m_uiFilePos = (unsigned int)(uiSize - aiOffset);
    }
    Flush();
}
}   // namespace ns_BSFile_Seek

// @f4 0x141b55a20
namespace ns_BSFile_GetFileSize {
struct BSFile_GetFileSize_Struct {
    uint64_t unk00[0x31];
    void* unk188;
};

extern "C" void* BSFile_GetFileSize(BSFile_GetFileSize_Struct* self)
{
    if (self->unk188 == nullptr) {
        void** vtable = *reinterpret_cast<void***>(self);
        typedef void* (*GetFunc)(BSFile_GetFileSize_Struct*);
        GetFunc func = reinterpret_cast<GetFunc>(vtable[0x58 / 8]);
        func(self);
    }
    return self->unk188;
}
}   // namespace ns_BSFile_GetFileSize

// @f4 0x141b55a60
namespace ns_BSFile_DoRead {
uint64_t BSFile_ReadUsingExtraFeatures(uint64_t, uint64_t, uint64_t);
uint64_t NiFile_DoRead(uint64_t, uint64_t, uint64_t);
class DispatchInterface_2f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual uint64_t Invoke(uint32_t, uint32_t) = 0;
};

uint64_t BSFile_DoRead(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value151 = *reinterpret_cast<const uint32_t*>(arg1 + 0x38);
    if (!(((value151 & 0x3fffffff) == 0) || ((value151 & 0x3fffffff) == 3))) {
        const uint64_t value391 = *reinterpret_cast<const uint64_t*>(arg1);
        reinterpret_cast<DispatchInterface_2f*>(arg1)->Invoke(0, 0);
    }
    const uint8_t value501 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1a9);
    if ((value501 != 0) || ((*reinterpret_cast<const uint64_t*>(arg1 + 0x198)) != 0)) {
        const uint64_t callResult941 = BSFile_ReadUsingExtraFeatures(arg1, arg2, arg3);
        *reinterpret_cast<uint64_t*>(arg1 + 0x180) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x180) + callResult941);
        return callResult941;
    } else {
        const uint64_t callResult781 = NiFile_DoRead(arg1, arg2, arg3);
        *reinterpret_cast<uint64_t*>(arg1 + 0x180) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x180) + callResult781);
        return callResult781;
    }
}
}   // namespace ns_BSFile_DoRead

// @f4 0x141b55ae0
namespace ns_BSFile_DoWrite {
unsigned long long NiFile_DoWrite(void* object);

// src: reasoned layout: a running total at +0x180
struct Object {
    char unk000[0x180];
    unsigned long long total;  // 180
};

// src: reasoned; adds NiFile_DoWrite's result to the running total. Name unknown.
void BSFile_DoWrite(Object* object)
{
    object->total += NiFile_DoWrite(object);
}
}   // namespace ns_BSFile_DoWrite

// @f4 0x141b55b10
namespace ns_BSFile_Prefetch {
struct Object;

struct Member38_Object
{
	char data[0x160];
};

struct Member1a0_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x38];
	Member38_Object k38;
	unsigned __int64 u198;
	Member1a0_Object k1a0;
	unsigned char u1a8;
	unsigned char u1a9;
};

unsigned char BSSystemFileStreamer_QEnabled();
void BSFile_PageCache_PrefetchAt(unsigned __int64, void*, unsigned int, void*, unsigned __int64, unsigned __int64, unsigned int);
unsigned char BSSystemFileStreamer_RequestAt(void*, void*, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64);
void BSSystemFileStreamer_Signal();

unsigned char BSFile_Prefetch(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned int auiArg3)
{
	unsigned char r0 = BSSystemFileStreamer_QEnabled();
	if ((unsigned char)r0)
	{
	if (apThis->u1a9)
	{
	unsigned __int64 v0 = apThis->u198;
	if (v0)
	{
	BSFile_PageCache_PrefetchAt(v0, &apThis->k38, apThis->u1a8, &apThis->k1a0, auiArg2, auiArg1, (unsigned int)auiArg3);
	return 1;
	}
	unsigned char r2 = BSSystemFileStreamer_RequestAt(&apThis->k38, &apThis->k1a0, auiArg2, auiArg1, (unsigned int)auiArg3, 0);
	unsigned int v1 = (unsigned char)r2;
	if ((unsigned char)r2)
	{
	BSSystemFileStreamer_Signal();
	}
	return (unsigned char)(unsigned char)v1;
	}
	}
	return 0;
}
}   // namespace ns_BSFile_Prefetch

// @f4 0x141b55bd0
namespace ns_BSFile_SetPageCache {
struct Object;

struct Member198_Object
{
	char data[0x10];
};

struct Object
{
	char pad00[0x198];
	Member198_Object k198;
	unsigned char u1a8;
};

unsigned __int64 BSTSmartPointer_operator_assign_BSFile(void*);

void BSFile_SetPageCache(Object* apThis, void*, unsigned char auiArg2)
{
	unsigned __int64 r0 = BSTSmartPointer_operator_assign_BSFile(&apThis->k198);
	unsigned __int64 v0 = r0;
	apThis->u1a8 = (unsigned char)((unsigned char)auiArg2);
}
}   // namespace ns_BSFile_SetPageCache

// @f4 0x141b55c30
namespace ns_BSFile_ReadUsingExtraFeatures {
// BFBase layout stand-in: the fields this function touches.
class NiFile
{
public:
    unsigned char reserved0[0x10];       // 0x00
    unsigned __int64 uiIOSize;            // 0x10
    unsigned __int64 uiAuxWritePos;       // 0x18
    unsigned __int64 uiAuxReadPos;        // 0x20
    unsigned __int64 uiTrueFilePos;       // 0x28
    char* m_pAuxBuffer;                   // 0x30
    unsigned char reserved38[0x14];      // 0x38
    bool bUseAuxBuffer;                   // 0x4c

protected:
    bool Flush();                         // 0x141b3ed00
};

class BSFile : public NiFile
{
public:
    unsigned char reserved50[0x154];      // 0x50
    unsigned int uiStreamerPriority;      // 0x1a4

    bool Prefetch(unsigned __int64, unsigned __int64, unsigned int); // 0x141b55b10

protected:
    // src: PC_PDB_2019 0x141b55c30
    unsigned __int64 ReadUsingExtraFeatures(void* pBuffer, unsigned __int64 uiBytes);
};

extern "C" unsigned __int64 lambda_3c105f59_operator_call(void* pClosure, void* pBuffer, unsigned __int64 uiBytes);

struct DiskReadClosure
{
    BSFile* file;
};

unsigned __int64 BSFile::ReadUsingExtraFeatures(void* pBuffer, unsigned __int64 uiBytes)
{
    if (bUseAuxBuffer)
    {
        DiskReadClosure fnDiskRead = { this };

        unsigned __int64 uiCopied = 0;
        unsigned __int64 uiAvailable = uiAuxWritePos - uiAuxReadPos;
        if (uiBytes > uiAvailable)
        {
            if (uiAvailable)
            {
                memcpy_s(pBuffer, uiAvailable, m_pAuxBuffer + uiAuxReadPos, uiAvailable);
                pBuffer = (char*)pBuffer + uiAvailable;
                uiBytes -= uiAvailable;
                uiCopied = uiAvailable;
            }
            Flush();
            if (uiBytes > uiIOSize)
            {
                unsigned __int64 uiResult = uiCopied + lambda_3c105f59_operator_call(&fnDiskRead, pBuffer, uiBytes);
                Prefetch(uiTrueFilePos, uiIOSize, uiStreamerPriority + 1);
                return uiResult;
            }
            unsigned __int64 uiRead = lambda_3c105f59_operator_call(&fnDiskRead, m_pAuxBuffer, uiIOSize);
            uiBytes = uiRead < uiBytes ? uiRead : uiBytes;
            uiAuxWritePos = uiRead;
            Prefetch(uiTrueFilePos, uiIOSize, uiStreamerPriority + 1);
        }
        memcpy_s(pBuffer, uiBytes, m_pAuxBuffer + uiAuxReadPos, uiBytes);
        uiAuxReadPos += uiBytes;
        return uiCopied + uiBytes;
    }
    return 0;
}
}   // namespace ns_BSFile_ReadUsingExtraFeatures

// @f4 0x141b55d50
namespace ns_BSFile_ctor_void {
struct FileHandle
{
    uint32_t state;
    void* resource;
};

struct NiFile
{
    const void* dispatch;
    size_t streamPosition;
    void* buffer;
    size_t bufferPosition;
    size_t bufferLength;
    size_t bufferCapacity;
    void* file;
    FileHandle handle;
    uint32_t errorCode;
    bool swapBytes;
};

struct BSFile : NiFile
{
    bool writable;
    void* stream;
    int32_t fileIndex;
    uint32_t readOffset;
    uint32_t writeOffset;
    char path[260];
    uint64_t fileSize;
    uint64_t bufferSize;
    uint64_t bytesProcessed;
    void* streamContext;
    bool useArchive;
    void* archive;
    int64_t archiveOffset;
    bool archiveOpen;
    bool hasError;
};

extern const void* BSFile_vftable[];
NiFile* NiFile_ctor_void(NiFile* file);
FileHandle* BSSystemFile_ctor_BSSystemFile_Win32(FileHandle* temporary, FileHandle* source);
void BSSystemFile_dtor(FileHandle* handle);

BSFile* BSFile_ctor_void(BSFile* file)
{
    NiFile_ctor_void(file);
    file->useArchive = false;
    file->dispatch = BSFile_vftable;
    void*& archive = file->archive;
    archive = 0;
    int64_t& archiveOffset = file->archiveOffset;
    archiveOffset = -1;
    file->hasError = false;
    file->errorCode = 0;
    file->buffer = 0;
    file->bufferPosition = 0;
    file->bufferLength = 0;
    file->file = 0;

    FileHandle previousHandle;
    BSSystemFile_ctor_BSSystemFile_Win32(&previousHandle, &file->handle);
    BSSystemFile_dtor(&previousHandle);

    file->path[0] = '\0';
    file->bufferSize = 0;
    file->fileSize = 0;
    file->bytesProcessed = 0;
    file->writable = false;
    file->stream = 0;
    file->fileIndex = -1;
    file->readOffset = 0;
    file->writeOffset = 0;
    file->swapBytes = false;
    return file;
}
}   // namespace ns_BSFile_ctor_void

// @f4 0x141b55ef0
namespace ns_BSFile_AllocateBuffer {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	char pad18[0x18];
	unsigned __int64 u30;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);

void BSFile_AllocateBuffer(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 v0 = apThis->u30;
	if (v0)
	{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)v0, false);
	apThis->u30 = 0;
	}
	apThis->u10 = auiArg1;
	if (auiArg1)
	{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 r3 = (unsigned __int64)MemoryManager_Instance_cbuffer.Allocate(auiArg1, 0, false);
	apThis->u30 = r3;
	}
}
}   // namespace ns_BSFile_AllocateBuffer

// @f4 0x141b55fa0
namespace ns_BSFile_FreeBuffer {
// Forward declarations from DECLS.txt
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

// MemoryManager::UpdateInitState(FreeList*, unsigned int*) // src: PDB 1.10.155
void __fastcall MemoryManager_UpdateInitState(void* cbuffer, unsigned int* uiinitFence);

// MemoryManager::Deallocate(FreeList*, void* ptr, bool) // src: PDB 1.10.155
void __fastcall MemoryManager_Deallocate(void* cbuffer, void* ptr, bool flag);

// NiBinaryStream: vftable@0, m_uiAbsoluteCurrentPos@8 (16 bytes total) // src: PDB 1.10.155
// NiFile: extends NiBinaryStream with m_uiBufferAllocSize@16, m_uiBufferReadSize@24,
//   m_uiPos@32, m_uiCurrentFilePos@40, m_pBuffer@48 (0x30) // src: PDB 1.10.155
struct NiFile
{
    void* __vftable;
    unsigned __int64 m_uiAbsoluteCurrentPos;
    unsigned __int64 m_uiBufferAllocSize;
    unsigned __int64 m_uiBufferReadSize;
    unsigned __int64 m_uiPos;
    unsigned __int64 m_uiCurrentFilePos;
    char* m_pBuffer;
};

// BSFile::FreeBuffer // src: PDB 1.10.155
void __fastcall BSFile_FreeBuffer(NiFile* file)
{
    char* m_pBuffer = file->m_pBuffer;
    if (m_pBuffer != nullptr)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, m_pBuffer, false);
        file->m_pBuffer = nullptr;
    }
}
}   // namespace ns_BSFile_FreeBuffer

// @f4 0x141b56010
#pragma push_macro("RET_T")
namespace ns_lambda_3c105f59_operator_call {
#ifndef RET_T
#define RET_T uint64_t
#endif

class BSEventFlag;

class BSSystemFile
{
public:
	enum ErrorCode
	{
		EC_NONE = 0
	};

	ErrorCode ReadAt(void* apBuffer, uint64_t auiBytes, uint64_t auiOffset, uint64_t& auiRead)
	{
		const ErrorCode eError = DoReadAt(apBuffer, auiBytes, auiOffset, auiRead);
		uiFlags &= 0x80000000;
		uiFlags |= eError;
		return eError;
	}

	uint32_t uiFlags;

private:
	ErrorCode DoReadAt(void* apBuffer, uint64_t auiBytes, uint64_t auiOffset, uint64_t& auiRead) const;
};

namespace BSSystemFileStreamer
{
	struct ID
	{
		uint32_t uiID;
	};

	bool QEnabled();
	BSSystemFile::ErrorCode ReadAt(const BSSystemFile* apFile, const ID& arID, void* apBuffer, uint64_t auiBytes, uint64_t auiOffset, uint64_t& auiRead, uint32_t auiPriority, bool abWait, BSEventFlag* apEvent);
}

class BSFile
{
public:
	class PageCache
	{
	public:
		BSSystemFile::ErrorCode ReadAt(BSSystemFile& arFile, uint8_t aucFlag, void* apBuffer, uint64_t auiBytes, uint64_t auiOffset, uint64_t& auiRead);
	};

	uint8_t pad00[0x28];
	uint64_t uiPosition;            // 0x28
	uint8_t pad30[0x8];
	BSSystemFile kFile;             // 0x38
	uint8_t pad3c[0x198 - 0x3c];
	PageCache* pPageCache;          // 0x198
	BSSystemFileStreamer::ID kStreamerID;   // 0x1a0
	uint32_t uiPriority;            // 0x1a4
	uint8_t ucCacheFlag;            // 0x1a8
};

struct Lambda
{
	BSFile* pThis;
	RET_T lambda_3c105f59_operator_call(void* apBuffer, uint64_t auiBytes) const;
};

// src: PC_PDB_2019 0x141b56010
uint64_t Lambda::lambda_3c105f59_operator_call(void* apBuffer, uint64_t auiBytes) const
{
	uint64_t uiread = 0;
	BSFile::PageCache* pPageCache = pThis->pPageCache;
	uint64_t uiresult = 0;
	uint64_t uiBytesRead;
	if (pPageCache)
	{
		pPageCache->ReadAt(pThis->kFile, pThis->ucCacheFlag, apBuffer, auiBytes, pThis->uiPosition, uiresult);
		uiBytesRead = uiresult;
	}
	else if (BSSystemFileStreamer::QEnabled())
	{
		BSSystemFileStreamer::ReadAt(&pThis->kFile, pThis->kStreamerID, apBuffer, auiBytes, pThis->uiPosition, uiread, pThis->uiPriority, true, 0);
		uiBytesRead = uiread;
	}
	else
	{
		pThis->kFile.ReadAt(apBuffer, auiBytes, pThis->uiPosition, uiread);
		uiBytesRead = uiread;
	}
	pThis->uiPosition += (uint32_t)uiBytesRead;
	return uiBytesRead;
}
}   // namespace ns_lambda_3c105f59_operator_call
#pragma pop_macro("RET_T")

// @f4 0x141b56110
namespace ns_AllocatePageCachePages {
// AllocatePageCachePages
extern "C" __declspec(dllimport) void* __stdcall VirtualAlloc(void* addr, unsigned long long size, unsigned long type, unsigned long protect);

void* AllocatePageCachePages(unsigned int blocks)
{
    unsigned long long size = (unsigned long long)blocks << 16;
    void* p = VirtualAlloc(0, size, 0x2000, 4);
    if (p)
        VirtualAlloc(p, size, 0x1000, 4);
    return p;
}
}   // namespace ns_AllocatePageCachePages

// @f4 0x141b56170
namespace ns_BSBTreeFile_PageCache_16_ctor {
struct Object;

struct Object
{
	char pad00[0x30];
	unsigned __int64 u30;
	unsigned int u38;
};

void BSBTreeFile_PageInfoTable_ctor(Object*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

Object* BSBTreeFile_PageCache_16_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned int auiArg5)
{
	BSBTreeFile_PageInfoTable_ctor(apThis, auiArg1, auiArg2, auiArg3, (unsigned int)auiArg5);
	apThis->u30 = auiArg4;
	apThis->u38 = (unsigned int)auiArg5;
	return apThis;
}
}   // namespace ns_BSBTreeFile_PageCache_16_ctor

// @f4 0x141b561d0
namespace ns_BSStringT_wchar_t_1_DynamicMemoryManagementPol_operator_assign {
void BSStringT_wchar_t_1_DynamicMemoryManagementPol_Set(void*, void*, int);

void* BSStringT_wchar_t_1_DynamicMemoryManagementPol_operator_assign(void* apArg1, void* apArg2)
{
    BSStringT_wchar_t_1_DynamicMemoryManagementPol_Set(apArg1, apArg2, 0);
    return apArg1;
}
}   // namespace ns_BSStringT_wchar_t_1_DynamicMemoryManagementPol_operator_assign

// @f4 0x141b561f0
namespace ns_BSTSmartPointer_operator_assign_BSFile {
struct Counted {
    uint32_t refCount;
};

struct Handle {
    Counted* pointer;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void BSFile_PageCache_dtor(Counted* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
Handle* BSTSmartPointer_operator_assign_BSFile(Handle* handle, Handle* other)
{
    Counted* incoming = other->pointer;
    Counted* previous = handle->pointer;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(reinterpret_cast<long*>(&incoming->refCount));
        handle->pointer = incoming;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            BSFile_PageCache_dtor(previous);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSFile

// @f4 0x141b562d0
namespace ns_BSStringT_wchar_t_1_DynamicMemoryManagementPol_operator_add_assign {
extern "C" {
bool __fastcall BSStringT_wchar_t_1_DynamicMemoryManagementPol_Set(void* self, const wchar_t* str, size_t minSize);
}

struct BSStringT_141b562d0 {
    wchar_t* pData;
    uint16_t usLen;
    uint16_t usMax;

    uint32_t Length() const {
        if (usLen == 0xffff) {
            return static_cast<uint32_t>(wcslen(pData));
        }
        return usLen;
    }

    BSStringT_141b562d0& Append(const wchar_t* apStr);
};

// Appends a null-terminated string to a BSStringT buffer, resizing if necessary.
// src: PC_PDB_2019 0x141b562d0
BSStringT_141b562d0& BSStringT_141b562d0::Append(const wchar_t* apStr) {
    if (apStr) {
        size_t addLen = wcslen(apStr);
        size_t newLen = static_cast<size_t>(Length()) + addLen;
        size_t maxLen = usMax;
        if (newLen >= maxLen) {
            BSStringT_wchar_t_1_DynamicMemoryManagementPol_Set(this, pData, newLen);
            maxLen = usMax;
            size_t cap = maxLen - 1;
            newLen = (newLen < cap) ? newLen : cap;
            addLen = newLen - Length();
        }
        if (pData) {
            uint32_t curLen = Length();
            size_t remain = maxLen - curLen;
            wchar_t* dst = pData + curLen;
            size_t dstSize = (remain < addLen) ? remain : addLen;
            if (apStr + addLen > dst && pData + dstSize > apStr) {
                memmove_s(dst, dstSize * sizeof(wchar_t), apStr, addLen * sizeof(wchar_t));
            } else {
                memcpy_s(dst, dstSize * sizeof(wchar_t), apStr, addLen * sizeof(wchar_t));
            }
            pData[newLen] = 0;
            usLen = static_cast<uint16_t>(newLen <= 0xffff ? newLen : 0xffff);
        } else {
            BSStringT_wchar_t_1_DynamicMemoryManagementPol_Set(this, apStr, 0);
        }
    }
    return *this;
}
}   // namespace ns_BSStringT_wchar_t_1_DynamicMemoryManagementPol_operator_add_assign

// @f4 0x141b56450
namespace ns_BSFile_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSFile;

void BSFile_dtor(BSFile* object);  // BSFile's destructor

// src: RTTI (slot 0 of BSFile's vtable, .?AVBSFile@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSFile* object, unsigned int flags)
{
    BSFile_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSFile_scalar_deleting_dtor

// @f4 0x141b564b0
namespace ns_BSFile_PageCache_PhysReadType_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BSSystemFileAsyncFunctor_dtor(void* object);

namespace BSFile
{
	namespace PageCache
	{
// src: RTTI (BSFile::PageCache::PhysReadType, vtable slot 0 is its scalar deleting destructor)
		class PhysReadType
		{
		public:
			virtual ~PhysReadType() { BSSystemFileAsyncFunctor_dtor(this); }

			void* BSFile_PageCache_PhysReadType_scalar_deleting_dtor(unsigned int flags);
		};

		void* PhysReadType::BSFile_PageCache_PhysReadType_scalar_deleting_dtor(unsigned int flags)
		{
			this->PhysReadType::~PhysReadType();
			if (flags & 1) {
				if (MemoryManager_Instance_uiinitFence != 2)
					MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
				MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
			}
			return this;
		}
	}
}
}   // namespace ns_BSFile_PageCache_PhysReadType_scalar_deleting_dtor

// @f4 0x141b56510
namespace ns_BSBTreeFile_PageCache_16_Acquire {
uint64_t BSBTreeFile_PageInfoTable_AcquireInfo_BSBTreeFile_PageInfo_u_int64_u_int64_u_int64_u_int64(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

int64_t BSBTreeFile_PageCache_16_Acquire(int64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4,
                      uint64_t argument5)

{
  char value1;
  int64_t alStack_18 [2];

  alStack_18[0] = 0;
  value1 = (char)(BSBTreeFile_PageInfoTable_AcquireInfo_BSBTreeFile_PageInfo_u_int64_u_int64_u_int64_u_int64((uint64_t)(argument1),(uint64_t)(alStack_18),(uint64_t)(argument2),(uint64_t)(argument3),(uint64_t)(argument4),(uint64_t)(argument5)));
  if (value1 != '\0') {
    return ((alStack_18[0] - *(int64_t *)(argument1 + 0x18)) / 0x18) * 0x10000 +
           *(int64_t *)(argument1 + 0x30);
  }
  return 0;
}
}   // namespace ns_BSBTreeFile_PageCache_16_Acquire

// @f4 0x141b56580
namespace ns_DynamicMemoryManagementPol_wchar_t_1_Allocate {
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* manager, int* state);

// The 16-bit element the buffer is allocated for.  src: reasoned name
struct Element16 {
    uint16_t value;

    static void* operator new[](size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }
};

// Allocates a buffer for the given number of 16-bit elements and returns the element
// count, or 0 when the allocation failed.  src: reasoned name
uint64_t DynamicMemoryManagementPol_wchar_t_1_Allocate(void* self, uint64_t count, void** result)
{
    uint64_t elements = count > (uint64_t)-1 ? (uint64_t)-1 : count;
    Element16* memory = new Element16[elements];
    *result = memory;
    return memory != NULL ? elements : 0;
}
}   // namespace ns_DynamicMemoryManagementPol_wchar_t_1_Allocate

// @f4 0x141b56660
namespace ns_DynamicMemoryManagementPol_wchar_t_1_Deallocate {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

extern "C" void DynamicMemoryManagementPol_wchar_t_1_Deallocate(void* self, void** slot)
{
    void* node = *slot;
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
    *slot = nullptr;
}
}   // namespace ns_DynamicMemoryManagementPol_wchar_t_1_Deallocate

// @f4 0x141b566e0
namespace ns_BSFile_InvalidateFilePointer {
struct BSFile_InvalidateFilePointer_Temp
{
    uint8_t data[0x10];
};
struct BSFile_InvalidateFilePointer_Source
{
    uint8_t data[8];
};
void BSSystemFile_ctor_BSSystemFile_Win32(BSFile_InvalidateFilePointer_Temp* temp, BSFile_InvalidateFilePointer_Source* source);
void BSSystemFile_dtor(BSFile_InvalidateFilePointer_Temp* temp);

// Reasoned: builds a temporary from the source (0x38) and processes it.
struct BSFile_InvalidateFilePointer_Object
{
    void BSFile_InvalidateFilePointer();

    uint8_t               unk00[0x38];
    BSFile_InvalidateFilePointer_Source  source; // 0x38
};

void BSFile_InvalidateFilePointer_Object::BSFile_InvalidateFilePointer()
{
    BSFile_InvalidateFilePointer_Temp temp;
    BSSystemFile_ctor_BSSystemFile_Win32(&temp, &source);
    BSSystemFile_dtor(&temp);
}
}   // namespace ns_BSFile_InvalidateFilePointer

// @f4 0x141b56770
namespace ns_BSStringT_wchar_t_1_DynamicMemoryManagementPol_QLength {
struct WideString {
    const wchar_t* text;
    uint16_t length;
};

// BSStringT_wchar_t_1_DynamicMemoryManagementPol_QLength: the cached length of a wide string, measured when it is not cached (0xffff).  src: reasoned name (placeholder kept)
size_t BSStringT_wchar_t_1_DynamicMemoryManagementPol_QLength(WideString* self)
{
    if (self->length == 0xffff)
        return (uint32_t)wcslen(self->text);
    return self->length;
}
}   // namespace ns_BSStringT_wchar_t_1_DynamicMemoryManagementPol_QLength

// @f4 0x141b567a0
namespace ns_BSStringT_wchar_t_1_DynamicMemoryManagementPol_QMaxLength {
struct UnkObject {
    uint64_t unk00;
    uint16_t unk08;
    uint16_t unk0A;
};

unsigned int BSStringT_wchar_t_1_DynamicMemoryManagementPol_QMaxLength(UnkObject* self) {
    return self->unk0A;
}
}   // namespace ns_BSStringT_wchar_t_1_DynamicMemoryManagementPol_QMaxLength

// @f4 0x141b567b0
namespace ns_BSBTreeFile_PageCache_16_QPageToInfo {
struct BSBTreeFile_PageCache_16_QPageToInfo_Context {
    uint8_t unk00[0x18];
    uint64_t field_0x18;
    uint8_t unk20[0x8];
    uint64_t field_0x28;
    uint64_t field_0x30;
};

extern "C" uint64_t BSBTreeFile_PageCache_16_QPageToInfo(BSBTreeFile_PageCache_16_QPageToInfo_Context* self, uint64_t rdx) {
    uint64_t base = self->field_0x18;
    uint64_t offset_val = self->field_0x30;

    uint64_t diff = rdx - offset_val;
    diff >>= 16;

    uint64_t rdx_calc = diff + (diff << 1);
    return base + (rdx_calc << 3);
}
}   // namespace ns_BSBTreeFile_PageCache_16_QPageToInfo

// @f4 0x141b567d0
namespace ns_BSStringT_wchar_t_1_DynamicMemoryManagementPol_QString {
extern char string_1912;

struct Holder {
    const char* text;  // 00
};

// src: reasoned; the held text, or the shared empty string when it is null. Name unknown.
const char* BSStringT_wchar_t_1_DynamicMemoryManagementPol_QString(const Holder* holder)
{
    const char* text = holder->text;
    return text ? text : &string_1912;
}
}   // namespace ns_BSStringT_wchar_t_1_DynamicMemoryManagementPol_QString

// @f4 0x141b567f0
namespace ns_BSBTreeFile_PageCache_16_Release {
struct Arg1;
struct Local8;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
};

struct Local8
{
	unsigned __int64 u0;
};

struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
	char pad20[0x10];
	unsigned __int64 u30;
};

unsigned __int64 BSBTreeFile_PageInfoTable_ReleaseInfo(Object*, void*, unsigned __int64);

unsigned __int64 BSBTreeFile_PageCache_16_Release(Object* apThis, Arg1* apArg1)
{
	Local8 kLocal8;
	unsigned __int64 v0 = apThis->u18 + ((((apArg1->u0 - apThis->u30) >> 0x10) * 3) * 8);
	kLocal8.u0 = v0;
	unsigned __int64 r0 = BSBTreeFile_PageInfoTable_ReleaseInfo(apThis, &kLocal8, v0);
	if (!kLocal8.u0)
	{
	apArg1->u0 = 0;
	}
	return r0;
}
}   // namespace ns_BSBTreeFile_PageCache_16_Release

// @f4 0x141b56840
namespace ns_BSStringT_wchar_t_1_DynamicMemoryManagementPol_Set {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
size_t __fastcall DynamicMemoryManagementPol_wchar_t_1_Allocate(void* self, size_t minCap, wchar_t** outPtr);
void __fastcall MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void __fastcall MemoryManager_Deallocate(void* mgr, void* ptr, bool aligned);
}

struct BSString {
    wchar_t* data;
    uint16_t len;
    uint16_t cap;

    bool Set(const wchar_t* src, size_t maxLen);
};

// Copies up to maxLen characters into a dynamically resized BSStringT buffer.
// src: PC_PDB_2019 0x141b56840
bool BSString::Set(const wchar_t* src, size_t maxLen) {
    size_t slen = src ? wcslen(src) : 0;
    if (!maxLen) {
        maxLen = slen + 1;
    } else {
        ++maxLen;
    }
    wchar_t* oldData = data;
    if (maxLen > cap) {
        size_t newCap = DynamicMemoryManagementPol_wchar_t_1_Allocate(this, maxLen, &data);
        size_t clamped = static_cast<uint16_t>(newCap <= 0xffff ? newCap : 0xffff);
        cap = static_cast<uint16_t>(clamped);
        if (clamped < maxLen) {
            maxLen = clamped;
        }
    }
    if (maxLen <= slen) {
        slen = maxLen - 1;
    }
    if (data) {
        if (src) {
            if (cap >= 1) {
                size_t copyCap = (cap < slen) ? cap : slen;
                if (src + slen > data && data + copyCap > src) {
                    memmove_s(data, copyCap * sizeof(wchar_t), src, slen * sizeof(wchar_t));
                } else {
                    memcpy_s(data, copyCap * sizeof(wchar_t), src, slen * sizeof(wchar_t));
                }
                data[slen] = 0;
                len = static_cast<uint16_t>(slen <= 0xffff ? slen : 0xffff);
            } else {
                len = 0;
            }
        } else if (maxLen) {
            *data = 0;
            len = 0;
        } else {
            data = 0;
            len = 0;
            cap = 0;
        }
        if (oldData != data && oldData) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldData, false);
        }
    }
    return slen != 0;
}
}   // namespace ns_BSStringT_wchar_t_1_DynamicMemoryManagementPol_Set
