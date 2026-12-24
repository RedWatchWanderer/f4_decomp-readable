// Functions of bssystem/Archive in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include "BSTArray.h"
#include <stddef.h>
#include <io.h>
#include "MemoryManager.h"
#include "NiPointer_NiTexture.h"
#include <new>

// @f4 0x141b59f10
namespace ns_FindTexturePathOffset {
extern "C" __declspec(dllimport) int __cdecl _strnicmp(const char* s1, const char* s2, size_t n);

extern "C" int FindTexturePathOffset(const char* path, uint8_t flag)
{
    const char* rbx = path;
    if (path[1] == ':') {
        rbx = path + 3;
    }
    if (*rbx == '\\') {
        ++rbx;
    }
    if (_strnicmp(rbx, "data\\", 5) == 0) {
        rbx += 5;
    }
    if (flag != 0) {
        if (_strnicmp(rbx, "textures\\", 9) == 0) {
            rbx += 9;
        }
    }
    return static_cast<int>(rbx - path);
}
}   // namespace ns_FindTexturePathOffset

// @f4 0x141b59fa0
namespace ns_StandardizeTexturePath {
extern "C" __declspec(dllimport) int __cdecl _strnicmp(const char* a, const char* b, size_t n);
extern "C" __declspec(dllimport) int __cdecl strcat_s(char* dst, size_t size, const char* src);
extern "C" __declspec(dllimport) int __cdecl _strlwr_s(char* str, size_t size);

// src: PC_PDB_2019 0x141b59fa0
bool StandardizeTexturePath(char const* apInPath, char* apOutPath, unsigned int aiOutSize)
{
    apOutPath[0] = 0;
    const char* path = apInPath;
    const char* current = apInPath;
    unsigned int outSize = aiOutSize;

    if (apInPath[1] == ':')
        current = apInPath + 3;
    if (*current == '\\')
        ++current;
    if (_strnicmp(current, "data\\", 5) == 0)
        current += 5;

    unsigned int skip = (unsigned int)(current - path);
    strcat_s(apOutPath, outSize, path + skip);
    _strlwr_s(apOutPath, outSize);
    return true;
}
}   // namespace ns_StandardizeTexturePath

// @f4 0x141b5b380
namespace ns_ArchiveManager_FindFile {
void* ArchiveManager_GetArchiveForFile(void* object, void* key);

// src: reasoned; true when ArchiveManager_GetArchiveForFile finds something. Name unknown.
bool ArchiveManager_FindFile(void* object, void* key)
{
    return ArchiveManager_GetArchiveForFile(object, key) != 0;
}
}   // namespace ns_ArchiveManager_FindFile

// @f4 0x141b5b3a0
namespace ns_ArchiveManager_GetFileByFileEntry {
enum ARCHIVE_TYPE_INDEX
{
    ARCHIVE_TYPE_INDEX_0 = 0
};

class BSHash
{
public:
    uint64_t hash;
};

class BSFileEntry : public BSHash
{
public:
    unsigned int iSize;
    unsigned int iOffset;

    bool IsGeneral() const
    {
        return (iOffset & 0x80000000) != 0;
    }
};

class ArchiveFile;
class Archive;

class NiRefObjectBase
{
public:
    virtual ~NiRefObjectBase();
    virtual void DeleteThis();

    volatile long uiRefCount;

    void IncRefCount()
    {
        _InterlockedIncrement(&uiRefCount);
    }

    void DecRefCount()
    {
        long count0 = _InterlockedDecrement(&uiRefCount);
        if (count0 == 0)
            DeleteThis();
    }
};

class Archive
{
public:
    uint64_t pad00[0x36];
    NiRefObjectBase refObject;
};

extern "C" Archive* ArchiveManager_spMasterArchives[2][9];
extern "C" ArchiveFile* Archive_GetFileByFileEntry(Archive* apArchive, BSFileEntry* apFileEntry, uint64_t auiBufferSize, char const* apFileName);

class ArchiveManager
{
public:
    static ArchiveFile* GetFileByFileEntry(ARCHIVE_TYPE_INDEX aeArchiveTypeIndex, BSFileEntry* apFileEntry, unsigned int aiBufferSize, char const* apFileName);
};

// src: PC_PDB_2019 0x141b5b3a0
ArchiveFile* ArchiveManager::GetFileByFileEntry(ARCHIVE_TYPE_INDEX aeArchiveTypeIndex, BSFileEntry* apFileEntry, unsigned int aiBufferSize, char const* apFileName)
{
    ArchiveFile* pFile = 0;
    Archive* pArchive = ArchiveManager_spMasterArchives[apFileEntry->IsGeneral()][aeArchiveTypeIndex];
    if (pArchive)
    {
        pArchive->refObject.IncRefCount();
        pFile = Archive_GetFileByFileEntry(pArchive, apFileEntry, aiBufferSize, apFileName);
        pArchive->refObject.DecRefCount();
    }
    return pFile;
}
}   // namespace ns_ArchiveManager_GetFileByFileEntry

// @f4 0x141b5b420
namespace ns_ArchiveManager_GetFileEntryForFile {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


class RefCounted
{
public:
    virtual void v0();
    virtual void Destroy();

    volatile long refCount;     // 0x08
};

struct Slot
{
    char pad00[0x1b0];
    RefCounted counter;   // 0x1b0
};

extern Slot* ArchiveManager_spMasterArchives[];     // two tables of 9 slots; the second is the fallback

void* Archive_GetFileEntryForFile(Slot* slot) throw();

void* ArchiveManager_GetFileEntryForFile(int index)
{
    int64_t i = index;
    Slot** table = ArchiveManager_spMasterArchives;
    Slot** entry = &table[i];
    if (*entry == 0)
        entry = &table[9 + i];
    Slot* slot = *entry;
    void* result = 0;
    if (slot)
    {
        _InterlockedIncrement(&slot->counter.refCount);
        result = Archive_GetFileEntryForFile(slot);
        RefCounted* counter = &slot->counter;
        if (AtomicDecrement(&counter->refCount) == 0)
            counter->Destroy();
    }
    return result;
}
}   // namespace ns_ArchiveManager_GetFileEntryForFile

// @f4 0x141b5b4a0
namespace ns_ArchiveManager_GetFileNameForFileEntry {
extern "C" __declspec(dllimport) void EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void* cs);
extern "C" __declspec(dllimport) int strcpy_s(char* dst, size_t n, const char* src);

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class ArchiveRefCount
{
public:
    virtual ~ArchiveRefCount();
    virtual void DeleteThis();
    void DecRefCount()
    {
        if (AtomicDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }
    volatile long m_uiRefCount;
};

struct CriticalSectionBuf {
    uint64_t f0, f1, f2, f3, f4;
};

class BSFileEntry;

class Archive
{
public:
    char* GetFileNameForFileEntry(BSFileEntry* apFileEntry);

    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1a0, unk1a8;
    ArchiveRefCount refCount;
    uint64_t unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8;
    uint64_t unk200, unk208;
    CriticalSectionBuf criticalSection;
};

enum ARCHIVE_TYPE_INDEX { ARCHIVE_TYPE_INDEX_0 = 0 };

class ArchiveManager
{
public:
    static bool GetFileNameForFileEntry(ARCHIVE_TYPE_INDEX aeArchiveTypeIndex, BSFileEntry* apFileEntry, char* apFileName);
};
class BSFileEntry { public: uint64_t hash; uint32_t iSize; uint32_t iOffset; };
extern Archive* ArchiveManager_spMasterArchives[2][9];
// src: PC_PDB_2019 0x141b5b4a0
bool ArchiveManager::GetFileNameForFileEntry(ARCHIVE_TYPE_INDEX aeArchiveTypeIndex, BSFileEntry* apFileEntry, char* apFileName) {
    bool result = false;
    bool bFlag = (apFileEntry->iOffset & 0x80000000) != 0;
    Archive* pArchive = ArchiveManager_spMasterArchives[bFlag][aeArchiveTypeIndex];
    if (pArchive)
    {
        _InterlockedIncrement(&pArchive->refCount.m_uiRefCount);
        EnterCriticalSection(&pArchive->criticalSection);
        const char* pName = pArchive->GetFileNameForFileEntry(apFileEntry);
        if (pName)
        {
            strcpy_s(apFileName, 260, pName);
            result = true;
        }
        LeaveCriticalSection(&pArchive->criticalSection);
        pArchive->refCount.DecRefCount();
    }
    return result;
}
}   // namespace ns_ArchiveManager_GetFileNameForFileEntry

// @f4 0x141b5c980
namespace ns_ArchiveManager_WildCardMatch {
extern "C" void BSHash_ctor(void* self, void* a, uint32_t b);
extern "C" int BSHash_WildCardCompare(void* self, void* a);

extern "C" bool ArchiveManager_WildCardMatch(void* a, void* b)
{
    uint8_t local[8];
    BSHash_ctor(local, a, 0);
    return BSHash_WildCardCompare(b, local) == 0;
}
}   // namespace ns_ArchiveManager_WildCardMatch

// @f4 0x141b5c9e0
namespace ns_ArchiveManager_GetArchiveTypeFromFileExtension {
enum ARCHIVE_TYPE {
};

// One entry of the extension -> archive type table searched below: the extension without its dot, then its type.
struct ArchiveExtensionType {
    char acExtension[4];
    ARCHIVE_TYPE eType;
};

// The extension table (29 entries: "kf", "nif", "egm", ...).
extern ArchiveExtensionType ArchiveManager_ArchiveTypeExtensionsMap[];

class ArchiveManager {
public:
    static ARCHIVE_TYPE GetArchiveTypeFromFileExtension(const char* apExtension);
};

// src: PC_PDB_2019 0x141b5c9e0
ARCHIVE_TYPE ArchiveManager::GetArchiveTypeFromFileExtension(const char* apExtension) {
    unsigned int uiLow = 0;
    unsigned int uiHigh = 29;
    if (*apExtension == '.') {
        ++apExtension;
    } else if (apExtension[1] == '.') {
        apExtension += 2;
    }

    unsigned int uiHalf;
    unsigned int uiMid;
    int iResult;
    do {
        uiHalf = (uiHigh - uiLow) >> 1;
        uiMid = uiHalf + uiLow;
        iResult = _stricmp(apExtension, ArchiveManager_ArchiveTypeExtensionsMap[uiMid].acExtension);
        if (iResult > 0) {
            uiLow = uiMid;
        } else if (iResult < 0) {
            uiHigh = uiMid;
        } else {
            break;
        }
    } while (uiHalf != 0);

    if (iResult == 0) {
        return ArchiveManager_ArchiveTypeExtensionsMap[uiMid].eType;
    }
    return static_cast<ARCHIVE_TYPE>(0x100);
}
}   // namespace ns_ArchiveManager_GetArchiveTypeFromFileExtension

// @f4 0x141b5ca80
namespace ns_ArchiveManager_OutputProfileStats {
// Always false (a trivial override).
bool ArchiveManager_OutputProfileStats()
{
    return false;
}
}   // namespace ns_ArchiveManager_OutputProfileStats

// @f4 0x141b5ca90
namespace ns_ArchiveManager_CleanupArchiveStringsAfterStartup {
class NiRefObject {
public:
    virtual ~NiRefObject() throw() {}
    virtual void DeleteThis() throw() {}
    void IncRefCount() throw() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() throw() { long cnt = _InterlockedDecrement(&m_uiRefCount); if (cnt == 0) DeleteThis(); }
    volatile long m_uiRefCount;
};

class ArchiveFileBase {
public:
    virtual ~ArchiveFileBase() throw() {}
    uint8_t unk8[0x1a8];
};

class ArchiveManager;

class Archive : public ArchiveFileBase, public NiRefObject {
protected:


public:
    uint32_t unk1c0;
    uint32_t unk1c4;
    uint32_t unk1c8;
    uint32_t uiFlags;
};

template <class T>
class NiPointer {
public:
    NiPointer(T* p) throw() : m_pObject(p) { if (m_pObject) m_pObject->IncRefCount(); }
    NiPointer(const NiPointer& sp) throw() : m_pObject(sp.m_pObject) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() throw() { if (m_pObject) m_pObject->DecRefCount(); }
    T* operator->() const throw() { return m_pObject; }
    T* m_pObject;
};

template <class T>
class ArchiveArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T* begin() const throw() { T* first = 0; if (size) first = static_cast<T*>(data); return first; }
    T* end() const throw() { T* last = 0; if (size) last = static_cast<T*>(data) + size; return last; }
};

void Archive_DeleteDirectoryStringArray(Archive* a) throw();
void Archive_DeleteFilenameStringArray(Archive* a, bool preserveOffsets) throw();
extern uint32_t ArchiveManager_iRetainDirectoryStringTable;
extern uint32_t ArchiveManager_iRetainFilenameStringTable;
extern uint32_t ArchiveManager_iRetainFilenameOffsetTable;
extern ArchiveArray<NiPointer<Archive> >* ArchiveManager_pArchiveList;

class ArchiveManager {
public:
    static void CleanupArchiveStringsAfterStartup() throw();
};

// src: PC_PDB_2019 0x141b5ca90
void ArchiveManager::CleanupArchiveStringsAfterStartup() throw()
{
    ArchiveArray<NiPointer<Archive> >* arr = ArchiveManager_pArchiveList;
    if (!arr) return;
    struct It { NiPointer<Archive>* p; };
    It it = { arr->begin() }, *pit = &it;
    NiPointer<Archive>* end = arr->end();
    for (; pit->p != end; ++pit->p) {
        Archive* pArch = pit->p->m_pObject;
        NiPointer<Archive> spArchive = *pit->p;
        bool keepDirs = ArchiveManager_iRetainDirectoryStringTable == 1 ? ((pArch->uiFlags >> 3) & 1) != 0 : ArchiveManager_iRetainDirectoryStringTable != 0;
        if (!keepDirs)
            Archive_DeleteDirectoryStringArray(pArch);
        bool keepNames = ArchiveManager_iRetainFilenameStringTable == 1 ? ((pArch->uiFlags >> 4) & 1) != 0 : ArchiveManager_iRetainFilenameStringTable != 0;
        if (!keepNames) {
            uint32_t offsets = ArchiveManager_iRetainFilenameOffsetTable;
            bool keepOffsets = offsets == 1 ? ((pArch->uiFlags >> 5) & 1) != 0 : offsets != 0;
            Archive_DeleteFilenameStringArray(pArch, keepOffsets);
        }
    }
}
}   // namespace ns_ArchiveManager_CleanupArchiveStringsAfterStartup

// @f4 0x141b5cbc0
namespace ns_ArchiveManager_SetStartupFinished {
extern uint64_t ArchiveManager_uiArchiveFileBufferSizeS;

void ArchiveManager_SetStartupFinished()
{
    ArchiveManager_uiArchiveFileBufferSizeS = 0x20000;
}
}   // namespace ns_ArchiveManager_SetStartupFinished

// @f4 0x141b5e110
namespace ns_Archive_GetFileString {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence, ArchiveManager_iRetainFilenameOffsetTable;
extern const unsigned NiFile_ms_iSeekSet;
extern void operator_delete_array(void *);
extern void MemoryManager_UpdateInitState(MemoryManager *, int *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);

struct ArchiveFolder {
  unsigned __int64 hash;
  unsigned count;
  void *files;
};
struct Archive;
struct ArchiveMethods {
  void *streamOperations[5];
  size_t (*read)(Archive *, void *, size_t);
  void *write;
  void (*seek)(Archive *, size_t, unsigned);
};
union ArchiveFlags {
  unsigned raw;
  struct {
    unsigned directoryNames : 1;
    unsigned names : 1;
    unsigned options : 3;
    unsigned indexed : 1;
  } bits;
};
struct Archive {
  ArchiveMethods *methods;
  size_t position;
  char streamState[0x1bc];
  ArchiveFlags archiveFlags;
  char folderIndex[0x18];
  ArchiveFolder *folders;
  size_t folderNames, fileNames;
  char directoryState[0x38];
  unsigned char flags;
  char directoryCache[0x17];
  char *name;
  size_t **offsets;

  void read(char &byte) { position += methods->read(this, &byte, 1); }
  void skipName() {
    char byte = 1;
    while (byte)
      read(byte);
  }
  bool hasNames() const { return ((archiveFlags.raw >> 1) & 1) != 0; }
  bool checkRetain(bool requested, int mode) const {
    if (mode == 1)
      return requested;
    return mode != 0;
  }
  char *GetFileString(size_t folder, size_t file);
};
// src: New Vegas Archive::GetFileString and archive lookup callers
char *Archive::GetFileString(size_t folder, size_t file) {
  if (flags & 0x20)
    return name + offsets[folder][file];
  if (hasNames()) {
    if (name) {
      operator_delete_array(name);
      name = 0;
    }
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    unsigned index = 0;
    name = static_cast<char *>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 256, 0, false));
    if (checkRetain(archiveFlags.bits.indexed, ArchiveManager_iRetainFilenameOffsetTable)) {
      methods->seek(this, fileNames + offsets[folder][file], NiFile_ms_iSeekSet);
      read(name[index]);
      while (name[index])
        read(name[++index]);
      return name;
    } else {
      methods->seek(this, fileNames, NiFile_ms_iSeekSet);
      for (unsigned i = 0; i < folder; ++i)
        for (unsigned j = 0; j < folders[i].count; ++j)
          skipName();
      for (unsigned j = 0; j < file; ++j)
        skipName();
      read(name[index]);
      while (name[index])
        read(name[++index]);
    }
    return name;
  }
  return 0;
}
}   // namespace ns_Archive_GetFileString

// @f4 0x141b5e3d0
namespace ns_Archive_GetFileNameForFileEntry {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast
// Archive::GetFileNameForFileEntry  (context: PDB 1.10.155; target kept as its FUN_ placeholder)
// src: PDB 1.10.155

class Archive;

// The chunk's mapped representation: the entry count and the byte offset of the record array.
struct ArchiveChunk {
    uint64_t unk00;
    uint32_t count;
    uint32_t unk0C;
    uint64_t begin;
};

class Archive {
public:
    char* GetFileString(uint64_t chunkIndex, uint64_t fileIndex);

    uint8_t unk000[0x1D0];
    uint32_t chunkCount;      // +0x1D0
    uint8_t unk1D4[0x14];
    ArchiveChunk* chunks;     // +0x1E8
};

char* Archive_GetFileNameForFileEntry(Archive* __restrict archive, uint64_t entry)
{
    uint32_t count = archive->chunkCount;
    uint64_t index;
    index = 0xFFFFFFFF;
    for (uint64_t i = 0; i < count; ++i) {
        ArchiveChunk& chunk = archive->chunks[i];
        uint64_t b = chunk.begin;
        if (entry >= b && entry < b + (uint64_t)chunk.count * 16) {
            index = i;
            break;
        }
    }
    if (index != 0xFFFFFFFF) {
        ArchiveChunk& chunk = archive->chunks[index];
        return archive->GetFileString(index, (uint32_t)((entry - chunk.begin) >> 4));
    }
    return 0;
}
}   // namespace ns_Archive_GetFileNameForFileEntry

// @f4 0x141b5e4d0
namespace ns_Archive_CheckInvalidateFile {
// src: F03 archive loose-file reference; target imports and entry bits.
extern bool ArchiveManager_bInvalidateOlderFiles;
struct Archive_CheckInvalidateFile_entry
{
    unsigned int uiHashLow;
    unsigned int uiHashHigh;
    unsigned int uiSizeFlags;
    unsigned int uiElapsedMilliseconds;

    bool IsChecked() const
    {
        return (uiSizeFlags & 0x80000000) ? true : false;
    }
    void SetChecked(bool b)
    {
        b ? (uiSizeFlags |= 0x80000000) : (uiSizeFlags &= ~0x80000000);
    }
    void SetOffset(unsigned int o)
    {
        uiElapsedMilliseconds = (o & 0x7fffffff) | (uiElapsedMilliseconds & 0x80000000);
    }
};
struct Archive_CheckInvalidateFile_shell
{
    bool Archive_CheckInvalidateFile(Archive_CheckInvalidateFile_entry* entry, const char* name);
};

bool Archive_CheckInvalidateFile_shell::Archive_CheckInvalidateFile(Archive_CheckInvalidateFile_entry* entry, const char* name)
{
    char path[0x104];
    if (ArchiveManager_bInvalidateOlderFiles && !entry->IsChecked())
    {
        if (name)
        {
            strcpy_s(path, 0x104, "Data\\");
            strcat_s(path, 0x104, name);
            if (_access(path, 0) != -1)
            {
                entry->SetOffset(0);
                return true;
            }
        }
        entry->SetChecked(true);
    }
    return false;
}
}   // namespace ns_Archive_CheckInvalidateFile

// @f4 0x141b5e5c0
namespace ns_Archive_DeleteDirectoryStringArray {
struct MemoryManager;
struct ResourceBufferOwner;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* buffer, bool aligned);

struct ResourceBufferState
{
    union
    {
        uint32_t flags;
        struct
        {
            uint8_t bufferMode : 2;
            uint8_t shared : 1;
            uint8_t streaming : 1;
            uint8_t active : 1;
        } state;
    };
    void* inputBuffer;
    void* outputBuffer;
};

inline void ReleaseBuffer(void* buffer)
{
    if (buffer)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, buffer, false);
    }
}

void Archive_DeleteDirectoryStringArray(ResourceBufferOwner* owner)
{
    const size_t bufferStateOffset = 0x238;
    unsigned char* storage = reinterpret_cast<unsigned char*>(owner);
    ResourceBufferState& buffers = *reinterpret_cast<ResourceBufferState*>(storage + bufferStateOffset);
    const uint8_t sharedBuffers = 4;
    const uint8_t buffersActive = 0x10;
    if ((buffers.flags & 4) == 0)
    {
        ReleaseBuffer(buffers.inputBuffer);
        ReleaseBuffer(buffers.outputBuffer);
        buffers.inputBuffer = 0;
        buffers.state.active = false;
        buffers.outputBuffer = 0;
    }
    else
    {
        buffers.state.active = false;
    }
}
}   // namespace ns_Archive_DeleteDirectoryStringArray

// @f4 0x141b5e690
namespace ns_Archive_DeleteFilenameStringArray {
extern int MemoryManager_Instance_uiinitFence;struct Allocator{void MemoryManager_UpdateInitState(int*);void MemoryManager_Deallocate(void*,bool);};extern Allocator MemoryManager_Instance_cbuffer;static void Free(void* p){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(p,false);}struct Archive{void* p0;void* p8;void* p10;void* p18;void* p20;void* p28;void* p30;void* p38;void* p40;void* p48;void* p50;void* p58;void* p60;void* p68;void* p70;void* p78;void* p80;void* p88;void* p90;void* p98;void* pa0;void* pa8;void* pb0;void* pb8;void* pc0;void* pc8;void* pd0;void* pd8;void* pe0;void* pe8;void* pf0;void* pf8;void* p100;void* p108;void* p110;void* p118;void* p120;void* p128;void* p130;void* p138;void* p140;void* p148;void* p150;void* p158;void* p160;void* p168;void* p170;void* p178;void* p180;void* p188;void* p190;void* p198;void* p1a0;void* p1a8;void* p1b0;void* p1b8;void* p1c0;void* p1c8;unsigned count,f1d4;void* p1d8;void* p1e0;void* p1e8;void* p1f0;void* p1f8;void* p200;void* p208;void* p210;void* p218;void* p220;void* p228;void* p230;unsigned char flags;void* p240;void* p248;void* memory;void** entries;void DeleteFilenameStringArray(bool);};
void Archive::DeleteFilenameStringArray(bool keep){if(!(flags&4)){if(memory)Free(memory);memory=0;if(entries&&!keep){for(unsigned i=0;i<count;++i)Free(entries[i]);Free(entries);entries=0;}}flags&=~32;}
}   // namespace ns_Archive_DeleteFilenameStringArray

// @f4 0x141b5e7e0
namespace ns_Archive_DeleteFileData {
extern int MemoryManager_Instance_uiinitFence;struct Allocator{void MemoryManager_UpdateInitState(int*);void MemoryManager_Deallocate(void*,bool);};extern Allocator MemoryManager_Instance_cbuffer;static void Free(void* p){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(p,false);}struct Entry{void* field00;void* field08;void* memory;};
struct Archive{void* field000;void* field008;void* field010;void* field018;void* field020;void* field028;void* field030;void* field038;void* field040;void* field048;void* field050;void* field058;void* field060;void* field068;void* field070;void* field078;void* field080;void* field088;void* field090;void* field098;void* field0a0;void* field0a8;void* field0b0;void* field0b8;void* field0c0;void* field0c8;void* field0d0;void* field0d8;void* field0e0;void* field0e8;void* field0f0;void* field0f8;void* field100;void* field108;void* field110;void* field118;void* field120;void* field128;void* field130;void* field138;void* field140;void* field148;void* field150;void* field158;void* field160;void* field168;void* field170;void* field178;void* field180;void* field188;void* field190;void* field198;void* field1a0;void* field1a8;void* field1b0;void* field1b8;void* field1c0;void* field1c8;unsigned count,field1d4;void* field1d8;void* field1e0;Entry* entries;void* field1f0;void* field1f8;void* field200;void* field208;void* field210;void* field218;void* field220;void* field228;void* field230;unsigned char flags;void DeleteFileData();};void Archive::DeleteFileData(){if(!(flags&4)){if(entries){for(unsigned i=0;i<count;++i)Free(entries[i].memory);Free(entries);}entries=0;}}
}   // namespace ns_Archive_DeleteFileData

// @f4 0x141b5e8c0
namespace ns_ArchiveFile_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* m30; // +0x30
    uint8_t pad38[0x14];
    unsigned char m4c; // +0x4c
    uint8_t pad4d[0x163];
    Object2* m1b0; // +0x1b0
};

struct Object2
{
    uint8_t pad0[0x1b0];
    unsigned char m1b0; // +0x1b0
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char ArchiveFile_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFile_dtor(Object*);

void ArchiveFile_dtor(Object* apArg1)
{
    void* value = apArg1->m30;
    apArg1->m0 = ArchiveFile_vftable;
    if (value != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
    }
    Object2* value4 = apArg1->m1b0;
    apArg1->m30 = 0;
    apArg1->m4c = 0;
    if (value4 != 0)
    {
        Object3* sub = (Object3*)&value4->m1b0;
        long count0 = _InterlockedDecrement((long*)&sub->m8);
        if (count0 == 0)
        {
            sub->vf1();
        }
    }
    BSFile_dtor(apArg1);
}
}   // namespace ns_ArchiveFile_dtor

// @f4 0x141b5e960
namespace ns_ArchiveFile_Open {
extern "C" void* operator_new_array(void* self);

struct ArchiveFile_Open_Struct {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint32_t unk48;
    uint8_t unk4c;
};

extern "C" uint8_t ArchiveFile_Open(ArchiveFile_Open_Struct* self)
{
    if (self->unk30 == 0) {
        self->unk20 = 0;
        self->unk18 = 0;
        self->unk30 = 0;
        if (self->unk10 != nullptr) {
            self->unk30 = (uint64_t)operator_new_array(self->unk10);
        }
        self->unk4c = 1;
    }
    return 1;
}
}   // namespace ns_ArchiveFile_Open

// @f4 0x141b5e9b0
namespace ns_ArchiveFile_Seek_int64 {
class Stream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void* Slot07(void* value, unsigned int count);
};

// src: reasoned; vtable slot 7 with the value and a count of 1. Name unknown.
void* ArchiveFile_Seek(Stream* stream, void* value)
{
    return stream->Slot07(value, 1);
}
}   // namespace ns_ArchiveFile_Seek_int64

// @f4 0x141b5e9d0
namespace ns_ArchiveFile_Seek_int64_int {
// src: RTTI (.?AVArchiveFile@@); fields from this function
class ArchiveFile {
public:
    virtual ~ArchiveFile();

    void* unk08;
    void* unk10;
    uint64_t bufferEnd;      // 18
    uint64_t bufferOffset;   // 20
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    void* unkD0;
    void* unkD8;
    void* unkE0;
    void* unkE8;
    void* unkF0;
    void* unkF8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    uint64_t position;       // 180
    uint64_t size;           // 188
};

bool NiFile_Flush(ArchiveFile* file);  // refills the read buffer

// src: RTTI (slot 7 of ArchiveFile's vtable) and a reasoned name (the file seek). Moves the position to offset from
// the start (mode 0), the current position (1) or the end (2), clamped to the file, moves the buffer cursor by the
// same distance and refills the buffer when the cursor leaves it.
void Seek(ArchiveFile* file, int64_t offset, uint32_t mode)
{
    uint64_t oldPosition = file->position;
    switch (mode) {
    case 1:
        file->position = oldPosition + offset;
        if (file->position > file->size) {
            file->position = file->size;
        }
        break;
    case 2:
        if (offset < 0) {
            offset = -offset;
        }
        if ((uint64_t)offset > file->size) {
            offset = file->size;
        }
        file->position = file->size - offset;
        break;
    default:
        if ((uint64_t)offset > file->size) {
            offset = file->size;
        }
        file->position = offset;
        break;
    }
    file->bufferOffset += file->position - oldPosition;
    if (file->bufferOffset > file->bufferEnd) {
        NiFile_Flush(file);
    }
}
}   // namespace ns_ArchiveFile_Seek_int64_int

// @f4 0x141b5ea60
namespace ns_ArchiveFile_GetSize {
struct Obj {
    char m_pad_0x0[0x188];
    void* m_value;
};

void* ArchiveFile_GetSize(Obj* self) { return self->m_value; }
}   // namespace ns_ArchiveFile_GetSize

// @f4 0x141b5ea70
namespace ns_ArchiveFile_Exist {
struct Obj {
    char m_pad_0x0[0x1b0];
    void* m_value;
};

bool ArchiveFile_Exist(Obj* self) { return self->m_value != 0; }
}   // namespace ns_ArchiveFile_Exist

// @f4 0x141b5ea90
namespace ns_ArchiveFile_RdNoSwap {
extern "C" {
    struct VTable {
        void* unk_0x00;
        void* unk_0x08;
        void* unk_0x10;
        void* unk_0x18;
        void* unk_0x20;
        uint64_t (*func_0x28)(void*);
    };
}

void ArchiveFile_RdNoSwap(void* self) {
    VTable* vtable = *(VTable**)self;
    uint64_t result = vtable->func_0x28(self);
    uint64_t* field_ptr = (uint64_t*)((uint8_t*)self + 8);
    *field_ptr += result;
}
}   // namespace ns_ArchiveFile_RdNoSwap

// @f4 0x141b5eab0
namespace ns_ArchiveFile_ctor {
// Private stand-ins for the engine's file and archive classes.
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis() throw();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        unsigned int newRefCount = (unsigned int)_InterlockedDecrement(&m_uiRefCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;
};

class BSFile {
public:
    virtual ~BSFile();
    unsigned __int64 ReadFromBuffer(void* apBuffer, unsigned __int64 auiBytes);

protected:
    BSFile() throw();

public:
    char pad0[8];
    unsigned __int64 uiBufferAllocSize;
    unsigned __int64 uiBufferUsed;
    unsigned __int64 uiBufferPos;
    char pad1[8];
    char* pBuffer;
    char pad2[0x14];
    bool bAllocatedBuffer;
    char pad3[0x1f];
    char sFileName[0x104];
    char pad4[0x10];
    __int64 iNameBytes;
    unsigned __int64 uiFileSize;
    char pad5[0x20];
};

class BSArchive {
public:
    char pad0[0xc];
    unsigned int uiArchiveFlags;
};

class Archive : public BSFile, public NiRefObject, public BSArchive {
public:
    char pad6[0x90];
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer& operator=(T* apObject)
    {
        T* previous = m_pObject;
        T* object = apObject;
        if (previous != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (previous) {
                previous->DecRefCount();
            }
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

extern unsigned __int64 ArchiveManager_uiArchiveFileBufferSizeS;
extern unsigned char ArchiveFile_vftable[];

extern "C" void* operator_new_array(size_t uiSize) throw();

class ArchiveFile : public BSFile {
public:
    unsigned __int64 ReadFromArchive(void* apBuffer, unsigned __int64 auiSize, __int64 aiOffset) throw();

protected:
    ArchiveFile(const char* apFileName, Archive* apArchive, __int64 aiOffset, unsigned __int64 auiSize, unsigned __int64 auiBufferSize) throw();

public:
    NiPointer<Archive> spArchive;
    __int64 iArchiveOffset;
};

// src: PC_PDB_2019 0x141b5eab0
ArchiveFile::ArchiveFile(const char* apFileName, Archive* apArchive, __int64 aiOffset, unsigned __int64 auiSize, unsigned __int64 auiBufferSize) throw()
    : BSFile()
{
    if (apFileName) {
        strcpy_s(sFileName, 0x104, apFileName);
    }
    pBuffer = 0;
    spArchive = apArchive;
    iArchiveOffset = aiOffset;
    uiFileSize = auiSize;
    unsigned __int64 uiBufferSize = ArchiveManager_uiArchiveFileBufferSizeS;
    if (auiSize <= uiBufferSize || auiBufferSize == 0xffffffff) {
        uiBufferSize = auiSize;
    }
    uiBufferAllocSize = uiBufferSize;
    if (!pBuffer) {
        uiBufferPos = 0;
        uiBufferUsed = 0;
        pBuffer = 0;
        if (uiBufferSize) {
            pBuffer = (char*)operator_new_array(uiBufferSize);
        }
        bAllocatedBuffer = true;
    }
    if (auiBufferSize == 0xffffffff || ((unsigned char)(spArchive->uiArchiveFlags >> 8) & 1)) {
        uiBufferUsed = ReadFromArchive(pBuffer, uiBufferAllocSize, 0);
        if ((unsigned char)(spArchive->uiArchiveFlags >> 8) & 1) {
            unsigned int uiNameLength = (unsigned char)pBuffer[uiBufferPos];
            memcpy(sFileName, pBuffer + uiBufferPos + 1, uiNameLength);
            sFileName[uiNameLength] = 0;
            int iNameSize = uiNameLength + 1;
            uiBufferPos += iNameSize;
            iNameBytes = iNameSize;
        }
    }
}
}   // namespace ns_ArchiveFile_ctor

// @f4 0x141b5ec30
namespace ns_ArchiveFile_ReadFromArchive {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);

struct Archive {
  void *streamInterface[2];
  size_t capacity, buffered, cursor, truePosition;
  char fileNameAndStream[0x150];
  size_t position, length;
  char archiveIndex[0x80];
  char lock[40];
};
extern char *NiFile_GetBuffer(Archive *);
extern size_t NiFile_DiskRead(Archive *, void *, size_t);
extern void NiFile_Seek_int64_int(Archive *, __int64, unsigned);
extern unsigned NiFile_ms_iSeekCur;
struct ArchiveFile {
  char fileState[0x180];
  size_t position, length;
  char entryState[0x20];
  Archive *archive;
  size_t entryStart;
  size_t ReadFromArchive(void *, size_t, __int64);
};

// src: Fallout 3 and New Vegas ArchiveFile
size_t ArchiveFile::ReadFromArchive(void *buffer, size_t count,
                                    __int64 offset) {
  size_t additional = 0, bytesRead = 0;
  size_t pos = entryStart + position + offset;
  if (archive)
    EnterCriticalSection(archive->lock);
  size_t current = archive->truePosition;
  __int64 start = current - archive->buffered;
  if (start <= (__int64)pos && current > pos) {
    size_t index = pos - start;
    additional = archive->buffered - index;
    if (additional > count)
      additional = count;
    char *data = NiFile_GetBuffer(archive);
    memcpy(buffer, data + index, additional);
    buffer = (char *)buffer + additional;
    if (count == additional) {
      if (archive)
        LeaveCriticalSection(archive->lock);
      return count;
    }
    count -= additional;
    pos += additional;
  }
  archive->cursor = 0;
  archive->buffered = 0;
  __int64 delta = pos - current;
  if (delta) {
    NiFile_Seek_int64_int(archive, delta, NiFile_ms_iSeekCur);
    archive->position = pos;
  }
  if (position + count + offset > length)
    count = length - position - offset;
  Archive *input = archive;
  size_t actual;
  if (pos < input->length) {
    if (count < input->capacity) {
      actual = NiFile_DiskRead(input, NiFile_GetBuffer(input), input->capacity);
      archive->cursor = 0;
      archive->buffered = actual;
      bytesRead = actual < count ? actual : count;
      memcpy(buffer, NiFile_GetBuffer(archive), bytesRead);
    } else {
      bytesRead = actual = NiFile_DiskRead(input, buffer, count);
    }
  } else
    actual = 0;
  archive->position = pos + actual;
  if (archive)
    LeaveCriticalSection(archive->lock);
  return additional + bytesRead;
}
}   // namespace ns_ArchiveFile_ReadFromArchive

// @f4 0x141b5ee60
namespace ns_ArchiveFile_ReadString_BSStringT_wchar_t_1_DynamicMemoryManagementPol_u_int64 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* section);

// src: reasoned layout from this function: a stream (position override at +0x60, -1 when unused; position at
// +0x180; its lock at +0x210); slot 7 seeks, slot 13 reads
class ArchiveStream {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07(int64_t position, uint32_t origin);
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual size_t v13(void* buffer, size_t size);

    uint8_t unk008[0x58];
    int32_t positionOverride;   // 60
    uint8_t unk064[0x11c];
    int64_t position;           // 180
    size_t readSize;            // 188
    uint8_t unk190[0x20];
    ArchiveStream* source;      // 1B0 (the archive the file lives in)
    int64_t offset;             // 1B8 (the file's offset in the archive)
    uint8_t unk1C0[0x50];
    uint8_t lock[0x28];         // 210 (a CRITICAL_SECTION)
};

// src: reasoned (a stream's current position: the override when set, else the tracked one)
inline int64_t ArchiveStreamPosition(const ArchiveStream* stream) throw()
{
    return stream->positionOverride != -1 ? stream->positionOverride : stream->position;
}

// src: RTTI (slot 13 of ArchiveFile's vtable); the function's name is not known. Under the archive's lock, seeks the
// archive to this file's position when it is elsewhere, reads the file's read size into the buffer and advances the
// position. Returns the bytes read.
size_t ArchiveFile_ReadString_BSStringT_wchar_t_1_DynamicMemoryManagementPol_u_int64(ArchiveStream* file, void* buffer)
{
    if (file->source) {
        EnterCriticalSection(file->source->lock);
    }
    int64_t position = ArchiveStreamPosition(file) + file->offset;
    if (ArchiveStreamPosition(file->source) != position) {
        file->source->v07(position, 0);
    }
    size_t read = file->source->v13(buffer, file->readSize);
    file->position += read;
    if (file->source) {
        LeaveCriticalSection(file->source->lock);
    }
    return read;
}
}   // namespace ns_ArchiveFile_ReadString_BSStringT_wchar_t_1_DynamicMemoryManagementPol_u_int64

// @f4 0x141b5ef20
namespace ns_ArchiveFile_ReadString_BSStringT_char_1_DynamicMemoryManagementPol_u_int64 {
// Windows critical section (src: Windows SDK) - opaque pointer
struct RTL_CRITICAL_SECTION;

extern "C" __declspec(dllimport) void EnterCriticalSection(RTL_CRITICAL_SECTION* lpSection);
extern "C" __declspec(dllimport) void LeaveCriticalSection(RTL_CRITICAL_SECTION* lpSection);

// NiPointer<T>: smart pointer wrapper (src: reasoned)
template <typename T>
struct NiPointer {
    T* m_pObject;
};

// Archive forward declaration (src: PDB 1.10.155)
struct Archive;

// BSStringT forward declaration (src: reasoned)
template <typename T, int N, typename AllocPolicy>
struct BSStringT;

// ArchiveFile class (src: PDB 1.10.155)
// Offsets from disassembly: iAuxTrueFilePos=0x60, uiTrueFilePos=0x180,
// uiFileSize=0x188, spArchive=0x1b0, iArchiveOffset=0x1b8
struct ArchiveFile {
    char pad0[0x60];
    int32_t iAuxTrueFilePos; // offset 0x60
    char pad64[0x180 - 0x64];
    uint64_t uiTrueFilePos; // offset 0x180
    uint64_t uiFileSize; // offset 0x188
    char pad190[0x1b0 - 0x190];
    NiPointer<Archive> spArchive; // offset 0x1b0
    int64_t iArchiveOffset; // offset 0x1b8
};

// Archive vtable (src: reasoned from disassembly)
struct ArchiveVtbl {
    void* slot0;
    void* slot1;
    void* slot2;
    void* slot3;
    void* slot4;
    void* slot5;
    void* slot6;
    void (__fastcall* Seek)(Archive* pThis, int64_t a2, int a3); // slot 7 at offset 0x38
    void* slot8;
    void* slot9;
    void* slot10;
    void* slot11;
    uint64_t (__fastcall* ReadString)(Archive* pThis, BSStringT<char, -1, int>* arString, uint64_t auiMaxLength); // slot 12 at offset 0x60
};

// Archive minimal struct (src: PDB 1.10.155)
struct Archive {
    ArchiveVtbl* vtable;
    char pad8[0x58];
    int32_t iAuxTrueFilePos; // offset 0x60
    char pad64[0x180 - 0x64];
    uint64_t uiTrueFilePos; // offset 0x180
    char pad188[0x210 - 0x188];
    void* pCriticalSection; // offset 0x210 (RTL_CRITICAL_SECTION*, embedded address)
};

// ArchiveFile::ReadString  // src: PDB 1.10.155
uint64_t ArchiveFile_ReadString_BSStringT_char_1_DynamicMemoryManagementPol_u_int64(ArchiveFile* pThis, BSStringT<char, -1, int>* arString, uint64_t auiMaxLength)
{
    Archive* pArchive = pThis->spArchive.m_pObject;
    if (pArchive != nullptr) {
        EnterCriticalSection((RTL_CRITICAL_SECTION*)((char*)pArchive + 0x210));
    }

    int32_t auxPos = pThis->iAuxTrueFilePos;
    int64_t pos = auxPos;
    if (auxPos == -1) {
        pos = pThis->uiTrueFilePos;
    }
    int64_t targetPos = pos + pThis->iArchiveOffset;

    Archive* pArchive2 = pThis->spArchive.m_pObject;
    int64_t archivePos = (int64_t)pArchive2->iAuxTrueFilePos;
    if ((int32_t)archivePos == -1) {
        archivePos = pArchive2->uiTrueFilePos;
    }

    if (archivePos != targetPos) {
        pArchive2->vtable->Seek(pArchive2, targetPos, 0);
    }

    Archive* pArchive3 = pThis->spArchive.m_pObject;
    uint64_t result = pArchive3->vtable->ReadString(pArchive3, arString, pThis->uiFileSize);

    pThis->uiTrueFilePos += result;

    Archive* pArchive4 = pThis->spArchive.m_pObject;
    if (pArchive4 != nullptr) {
        LeaveCriticalSection((RTL_CRITICAL_SECTION*)((char*)pArchive4 + 0x210));
    }

    return result;
}
}   // namespace ns_ArchiveFile_ReadString_BSStringT_char_1_DynamicMemoryManagementPol_u_int64

// @f4 0x141b5efe0
namespace ns_ArchiveFile_DoRead {
// A file inside an archive, read from a position within a known length.  src: RTTI
struct ArchiveFile
{
    uint8_t pad000[0x180];
    size_t position;  // 0x180
    size_t length;    // 0x188

    size_t DoRead(void* buffer, size_t size);
};

size_t ArchiveFile_ReadFromBuffer(ArchiveFile* file, void* buffer, size_t size);

// Reads up to size bytes, clamped to the end of the file, and advances the position.
size_t ArchiveFile::DoRead(void* buffer, size_t size)
{
    if (position + size > length)
    {
        if (position > length)
        {
            position = length;
            size = 0;
        }
        else
        {
            size = length - position;
        }
    }
    size_t read = ArchiveFile_ReadFromBuffer(this, buffer, size);
    position += read;
    return read;
}
}   // namespace ns_ArchiveFile_DoRead

// @f4 0x141b5f040
namespace ns_ArchiveFile_DoWrite {
class ArchiveFile;

int ArchiveFile_DoWrite(const ArchiveFile*)
{
    return 0;
}
}   // namespace ns_ArchiveFile_DoWrite

// @f4 0x141b5f050
namespace ns_CompressedArchiveFile_dtor {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x1b8];
	unsigned __int64 u1c0;
	unsigned __int64 u1c8;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* CompressedArchiveFile_vftable[];
void inflateEnd_2(unsigned __int64);
void MemoryManager_UpdateInitState(void*, void*);
void ArchiveFile_dtor(Object*);

void CompressedArchiveFile_dtor(Object* apThis)
{
	unsigned __int64 v0 = apThis->u1c0;
	apThis->pVtable = CompressedArchiveFile_vftable;
	if (v0)
	{
	inflateEnd_2(v0);
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)v0, false);
	}
	unsigned __int64 v1 = apThis->u1c8;
	if (v1)
	{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)v1, false);
	}
	ArchiveFile_dtor(apThis);
}
}   // namespace ns_CompressedArchiveFile_dtor

// @f4 0x141b5f100
namespace ns_CompressedArchiveFile_Open {
extern "C" void* operator_new_array(void* self);

struct ArchiveFile_Open_Struct {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint32_t unk48;
    uint8_t unk4c;
};

extern "C" uint8_t CompressedArchiveFile_Open(ArchiveFile_Open_Struct* self)
{
    if (self->unk30 == 0) {
        self->unk20 = 0;
        self->unk18 = 0;
        self->unk30 = 0;
        if (self->unk10 != nullptr) {
            self->unk30 = (uint64_t)operator_new_array(self->unk10);
        }
        self->unk4c = 1;
    }
    return 1;
}
}   // namespace ns_CompressedArchiveFile_Open

// @f4 0x141b5f150
namespace ns_CompressedArchiveFile_Seek_int64 {
class Stream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void* Slot07(void* value, unsigned int count);
};

// src: reasoned; vtable slot 7 with the value and a count of 1 (a second stream type). Name unknown.
void* CompressedArchiveFile_Seek_int64(Stream* stream, void* value)
{
    return stream->Slot07(value, 1);
}
}   // namespace ns_CompressedArchiveFile_Seek_int64

// @f4 0x141b5f170
namespace ns_CompressedArchiveFile_Seek_int64_int {
// A file stream over a compressed archive entry.  src: RTTI
class CompressedArchiveFile {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual uint64_t Read(void* buffer, uint64_t size);
    virtual void Unk06();
    virtual void Seek(uint64_t size);

    uint64_t position;
};

// Skips size bytes by reading them into nowhere.
void CompressedArchiveFile::Seek(uint64_t size) {
    position += Read(0, size);
}
}   // namespace ns_CompressedArchiveFile_Seek_int64_int

// @f4 0x141b5f1a0
namespace ns_CompressedArchiveFile_GetSize {
struct Obj {
    char m_pad_0x0[0x1d0];
    void* m_value;
};

void* CompressedArchiveFile_GetSize(Obj* self) { return self->m_value; }
}   // namespace ns_CompressedArchiveFile_GetSize

// @f4 0x141b5f1b0
namespace ns_CompressedArchiveFile_GetFileSize {
struct Obj {
    char m_pad_0x0[0x1d0];
    void* m_value;
};

void* CompressedArchiveFile_GetFileSize(Obj* self) { return self->m_value; }
}   // namespace ns_CompressedArchiveFile_GetFileSize

// @f4 0x141b5f1c0
namespace ns_CompressedArchiveFile_Exist {
struct Obj {
    char m_pad_0x0[0x1b0];
    void* m_value;
};

bool CompressedArchiveFile_Exist(Obj* self) { return self->m_value != 0; }
}   // namespace ns_CompressedArchiveFile_Exist

// @f4 0x141b5f1e0
namespace ns_CompressedArchiveFile_RdNoSwap {
extern "C" {
    struct VTable {
        void* unk_0x00;
        void* unk_0x08;
        void* unk_0x10;
        void* unk_0x18;
        void* unk_0x20;
        uint64_t (*func_0x28)(void*);
    };
}

void CompressedArchiveFile_RdNoSwap(void* self) {
    VTable* vtable = *(VTable**)self;
    uint64_t result = vtable->func_0x28(self);
    uint64_t* field_ptr = (uint64_t*)((uint8_t*)self + 8);
    *field_ptr += result;
}
}   // namespace ns_CompressedArchiveFile_RdNoSwap

// @f4 0x141b5f3f0
namespace ns_CompressedArchiveFile_StandardReadF {
struct internal_state;

// src: zlib 1.2.7 stream declaration and status constants
struct z_stream_s
{
    unsigned char* next_in;
    unsigned int avail_in;
    unsigned long total_in;
    unsigned char* next_out;
    unsigned int avail_out;
    unsigned long total_out;
    char* msg;
    internal_state* state;
    void* (*zalloc)(void*, unsigned int, unsigned int);
    void (*zfree)(void*, void*);
    void* opaque;
    int data_type;
    unsigned long adler;
    unsigned long reserved;
};

extern "C" int inflate(z_stream_s* stream, int flush);
extern "C" int inflateEnd(z_stream_s* stream);

enum ZlibStatus
{
    Z_STREAM_ERROR = -2,
    Z_DATA_ERROR = -3,
    Z_MEM_ERROR = -4,
    Z_STREAM_END = 1,
    Z_NEED_DICT = 2
};

enum ZlibFlush
{
    Z_SYNC_FLUSH = 2
};

// src: PDB 1.10.155 (class and size)
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();

protected:
    unsigned __int64 streamState; // src: reasoned name for the remaining base storage
};

// src: PDB 1.10.155 (class, size and buffer members)
class NiFile : public NiBinaryStream
{
protected:
    bool Flush(); // src: PC_PDB_2019 0x141b3ed00

    unsigned __int64 m_uiBufferAllocSize;
    unsigned __int64 m_uiBufferReadSize;
    unsigned __int64 m_uiPos;
    unsigned __int64 m_uiCurrentFilePos;
    char* m_pBuffer;
    unsigned __int64 fileStateLow; // src: reasoned name for unclassified file state
    unsigned __int64 fileStateHigh;
    int m_eMode;
    bool m_bGood;
};

// src: PDB 1.10.155 (class, size and file members)
class BSFile : public NiFile
{
protected:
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
    unsigned __int64 fileStateFirst; // src: reasoned name for unclassified derived file state
    unsigned __int64 fileStateSecond;
    unsigned __int64 fileStateThird;
};

class Archive;

// src: PDB 1.10.155 (smart pointer layout)
template <> class NiPointer<Archive>
{
public:
    Archive* m_pObject;
};

// src: PDB 1.10.155 (class, base and archive members)
class ArchiveFile : public BSFile
{
public:
    unsigned __int64 ReadFromArchive(void* apReadBuffer, unsigned __int64 auiByteCount, __int64 aiOffset); // src: PC_PDB_2019 0x141b5ec30

protected:
    NiPointer<Archive> spArchive;
    __int64 iArchiveOffset;
};

// src: PC_PDB_2019 0x141b5f3f0
class CompressedArchiveFile : public ArchiveFile
{
protected:
    unsigned __int64 StandardReadF(void* apReadBuffer, unsigned __int64 auiByteCount);

    void* pZStream;
    char* pUncompressedBuffer;
    unsigned __int64 uiUncompressedFileSize;
    unsigned __int64 uiUncompressedBufferSize;
    unsigned __int64 uiUncompressedBufferPos;
    unsigned __int64 uiUncompressedBufferReadSize;
};

// src: PC_PDB_2019 0x141b5f3f0
unsigned __int64 CompressedArchiveFile::StandardReadF(void* apReadBuffer, unsigned __int64 auiByteCount)
{
    // src: reasoned names for the stream and buffered read progress.
    unsigned __int64 uiRemaining = auiByteCount;
    unsigned __int64 uiBuffered = uiUncompressedBufferReadSize;
    z_stream_s* pStream = static_cast<z_stream_s*>(pZStream);
    auiByteCount = uiUncompressedBufferPos; // Q14: Reuse the byte-count storage for the buffer offset.
    unsigned __int64 uiBytesRead = 0;
    uiBuffered -= auiByteCount;
    if (uiRemaining > uiBuffered)
    {
        if (uiBuffered)
        {
            if (apReadBuffer)
            {
                memcpy(apReadBuffer, pUncompressedBuffer + auiByteCount, uiBuffered);
                apReadBuffer = static_cast<char*>(apReadBuffer) + uiBuffered;
            }
            uiRemaining -= uiBuffered;
            uiBytesRead = uiBuffered;
        }
        uiUncompressedBufferPos = 0;
        uiUncompressedBufferReadSize = 0;
        while (uiRemaining)
        {
            pStream->avail_out = static_cast<unsigned int>(uiUncompressedBufferSize);
            pStream->next_out = reinterpret_cast<unsigned char*>(pUncompressedBuffer);
            while (pStream->avail_out)
            {
                unsigned __int64 uiAvailable = m_uiBufferReadSize - m_uiPos;
                pStream->avail_in = static_cast<unsigned int>(uiAvailable);
                pStream->next_in = reinterpret_cast<unsigned char*>(m_pBuffer + m_uiPos);
                if (uiAvailable)
                {
                    int iStatus = inflate(pStream, Z_SYNC_FLUSH);
                    if (iStatus == Z_DATA_ERROR || iStatus == Z_STREAM_ERROR || iStatus == Z_NEED_DICT || iStatus == Z_MEM_ERROR)
                    {
                        inflateEnd(pStream);
                        uiRemaining = 0;
                        break;
                    }
                    if (iStatus == Z_STREAM_END)
                        break;
                }
                m_uiPos += uiAvailable - pStream->avail_in;
                uiTrueFilePos += uiAvailable - pStream->avail_in;
                if (pStream->avail_in == 0)
                {
                    Flush();
                    m_uiBufferReadSize = ReadFromArchive(m_pBuffer, m_uiBufferAllocSize, 0);
                }
            }
            uiUncompressedBufferReadSize = uiUncompressedBufferSize - pStream->avail_out;
            if (!uiUncompressedBufferReadSize)
                break;
            if (uiRemaining > uiUncompressedBufferReadSize)
            {
                uiRemaining -= uiUncompressedBufferReadSize;
                uiBytesRead += uiUncompressedBufferReadSize;
                if (apReadBuffer)
                {
                    memcpy(apReadBuffer, pUncompressedBuffer, uiUncompressedBufferReadSize);
                    apReadBuffer = static_cast<char*>(apReadBuffer) + uiUncompressedBufferReadSize;
                }
            }
            else
            {
                if (apReadBuffer)
                    memcpy(apReadBuffer, pUncompressedBuffer, uiRemaining);
                uiUncompressedBufferPos += uiRemaining;
                return uiBytesRead + uiRemaining;
            }
        }
    }
    else
    {
        if (apReadBuffer)
            memcpy(apReadBuffer, pUncompressedBuffer + auiByteCount, uiRemaining);
        uiUncompressedBufferPos += uiRemaining;
        return uiRemaining;
    }
    return uiBytesRead;
}
}   // namespace ns_CompressedArchiveFile_StandardReadF

// @f4 0x141b5f5e0
namespace ns_CompressedArchiveFile_ReadString_BSStringT_wchar_t_1_DynamicMemoryManagementPol_u_int64 {
class CompressedArchiveFile;

int CompressedArchiveFile_ReadString_BSStringT_wchar_t_1_DynamicMemoryManagementPol_u_int64(const CompressedArchiveFile*)
{
    return 0;
}
}   // namespace ns_CompressedArchiveFile_ReadString_BSStringT_wchar_t_1_DynamicMemoryManagementPol_u_int64

// @f4 0x141b5f5f0
namespace ns_CompressedArchiveFile_ReadString_BSStringT_char_1_DynamicMemoryManagementPol_u_int64 {
class CompressedArchiveFile;

int CompressedArchiveFile_ReadString_BSStringT_char_1_DynamicMemoryManagementPol_u_int64(const CompressedArchiveFile*)
{
    return 0;
}
}   // namespace ns_CompressedArchiveFile_ReadString_BSStringT_char_1_DynamicMemoryManagementPol_u_int64

// @f4 0x141b5f600
namespace ns_CompressedArchiveFile_DoRead {
void CompressedArchiveFile_StandardReadF();

void CompressedArchiveFile_DoRead(void)
{
    CompressedArchiveFile_StandardReadF();
    return;
}
}   // namespace ns_CompressedArchiveFile_DoRead

// @f4 0x141b5f610
namespace ns_CompressedArchiveFile_DoWrite {
class CompressedArchiveFile;

int CompressedArchiveFile_DoWrite(const CompressedArchiveFile*)
{
    return 0;
}
}   // namespace ns_CompressedArchiveFile_DoWrite

// @f4 0x141b5f620
namespace ns_StandardizeDataPath {
// src: PC_PDB_2019 0x141b5f620
void StandardizeDataPath(char const* apFileName, char* apStandardizedFileName, unsigned __int64 auiOutSize)
{
    size_t length = strlen(apFileName);

    const char* source = apFileName;
    if (length > 3 && apFileName[1] == ':')
        source += 3;

    if (_strnicmp(source, "data\\", 5) == 0)
        source += 5;

    strcpy_s(apStandardizedFileName, auiOutSize, source);
}
}   // namespace ns_StandardizeDataPath

// @f4 0x141b5f6a0
namespace ns_QuickSortHashArray {
// src: PC_PDB_2019 0x141b5f6a0
// src: fnv_decomp (src/bssystem/archive.cpp, QuickSortSortKeys; names and structure only)

struct BSHash
{
    unsigned char cLast;
    unsigned char cLast2;
    unsigned char cLength;
    unsigned char cFirst;
    unsigned int iCRC;
};

static inline unsigned __int64 HashValue(const BSHash* h)
{
    return *reinterpret_cast<const unsigned __int64*>(h);
}

static inline int CompareHashes(const BSHash* a, const BSHash* b)
{
    if (HashValue(a) < HashValue(b))
        return -1;
    else if (HashValue(a) > HashValue(b))
        return 1;
    return 0;
}

void QuickSortHashArray(BSHash** apHashArray, int aiLeft, int aiRight)
{
    int iLeftStart = aiLeft;
    int iRightStart = aiRight;
    int iPivot = aiLeft;
    BSHash* pPivot = apHashArray[iPivot];
    while (aiLeft < aiRight)
    {
        while (CompareHashes(apHashArray[aiRight], pPivot) >= 0 && aiLeft < aiRight)
            --aiRight;
        if (aiLeft != aiRight)
        {
            apHashArray[aiLeft] = apHashArray[aiRight];
            ++aiLeft;
        }
        while (CompareHashes(apHashArray[aiLeft], pPivot) <= 0 && aiLeft < aiRight)
            ++aiLeft;
        if (aiLeft != aiRight)
        {
            apHashArray[aiRight] = apHashArray[aiLeft];
            --aiRight;
        }
    }
    apHashArray[aiLeft] = pPivot;
    iPivot = aiLeft;
    aiLeft = iLeftStart;
    aiRight = iRightStart;
    if (aiLeft < iPivot)
        QuickSortHashArray(apHashArray, aiLeft, iPivot - 1);
    if (aiRight > iPivot)
        QuickSortHashArray(apHashArray, iPivot + 1, aiRight);
}
}   // namespace ns_QuickSortHashArray

// @f4 0x141b5f790
namespace ns_BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_Add_Archive {
struct Object
{
    char pad[0x1b8];
    volatile long refCount;     // 0x1b8
};

struct Elem
{
    Elem(Object* o) : object(o)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
    }
    Object* object;
};
class Array : public BSTArrayHeapAllocator
{
public:
    uint32_t BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_Add_Archive(Object* value);

    BSTArrayBase base;
};

uint32_t Array::BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_Add_Archive(Object* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, capacity, sizeof(Elem));
    if (index != 0xffffffff)
        new ((Elem*)data + index) Elem(value);
    return index;
}
}   // namespace ns_BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_Add_Archive

// @f4 0x141b5f840
namespace ns_Find_Archive {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_Archive(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Archive

// @f4 0x141b5f890
namespace ns_Find_NiPointer_Archive_BSTArrayHeapAllocator_Archive {
// The same machine code as Find<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator,BSTEventSink<MovementMessageUpdateRequestImmediate>*>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator>&,BSTEventSink<MovementMessageUpdateRequestImmediate>*&) (0x14001cf40); the declarations below are named after that copy's types.

struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_NiPointer_Archive_BSTArrayHeapAllocator_Archive(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& array, BSTEventSinkMovementMessageUpdateRequestImmediate*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_NiPointer_Archive_BSTArrayHeapAllocator_Archive

// @f4 0x141b5f970
namespace ns_BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_Insert_Archive_u_int_Archive {
extern "C" bool BSTArrayBase_InsertUninitialized(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, void*, uint32_t, uint32_t, uint32_t);

struct Archive {
    char pad[0x1b8];
    volatile long m_uiRefCount;
};

class ArchiveArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_Insert_Archive(uint32_t aiIndex, Archive* aP0); // src: PDB 1.10.155
};

bool ArchiveArray::BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_Insert_Archive(uint32_t aiIndex, Archive* aP0)
{
    uint32_t iAllocSize = capacity;
    void* pBuffer = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> arFunctor(this);
    bool result = BSTArrayBase_InsertUninitialized(this, &arFunctor, pBuffer, iAllocSize, aiIndex, 8u);
    if (result) {
        Archive** slot = &((Archive**)data)[aiIndex];
        if (slot != nullptr) {
            *slot = aP0;
            if (aP0 != nullptr)
                _InterlockedIncrement(&aP0->m_uiRefCount);
        }
    }
    return result;
}
}   // namespace ns_BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_Insert_Archive_u_int_Archive

// @f4 0x141b5fa00
namespace ns_BSTArray_BSHash_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSHash_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSHash_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_BSHash_BSTArrayHeapAllocator_ctor

// @f4 0x141b5fa20
namespace ns_BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_ctor

// @f4 0x141b5fad0
namespace ns_BSArchive_ctor {
struct Object
{
	char pad00[0x28];
	unsigned __int64 u28;
};
void BSArchiveHeader_ctor(Object* apThis);

Object* BSArchive_ctor(Object* apThis)
{
	BSArchiveHeader_ctor(apThis);
	apThis->u28 = 0;
	return apThis;
}
}   // namespace ns_BSArchive_ctor

// @f4 0x141b5fb20
namespace ns_BSTArray_BSHash_BSTArrayHeapAllocator_dtor {
struct BSHash;  // BSHash
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSHash*, BSTArrayHeapAllocator>
struct BSHashPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSHash_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSHashPtrArray::BSTArray_BSHash_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSHash_BSTArrayHeapAllocator_dtor

// @f4 0x141b5fb60
namespace ns_BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_dtor {
// src: PC_PDB_2019 0x141b5fb60
// BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>::~BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>
// Original source file: BSSystem/Archive.cpp
//
// Releases every handle in the block, frees the block through the allocator, clears the count, then
// runs the destructors of the two bases. The allocator's deallocator and both base destructors are
// bound to their own addresses in the shared symbols, so they are called by their placeholder names
// as free functions taking the object pointer, as the shared header convention allows.

// The reference-counted head of every referred object: its own vtable pointer, the destroy routine at
// vtable slot 1, and the reference count at 8.
class BSReferredObject
{
public:
	virtual ~BSReferredObject();
	virtual void Destroy();

	unsigned int uiReferenceCount;
};

class Archive
{
public:
	virtual void Function0();

	void* pPad[53];

	BSReferredObject referred;
};

// The intrusive reference-counted handle: one object pointer; the count lives in the object.
template <class T>
class NiPointer
{
public:
	T* pointer;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	~BSTArray();
};

extern "C" void BSTArrayHeapAllocator_Deallocate(void* pAllocator);   // BSTArrayHeapAllocator::Deallocate
extern "C" void BSTArrayBase_dtor(void* pBase);        // BSTArrayBase::~BSTArrayBase
extern "C" void BSTArrayHeapAllocator_dtor(void* pBase);        // BSTArrayHeapAllocator::~BSTArrayHeapAllocator

template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
	if (this->data) {
		if (this->size) {
			Archive** iter = static_cast<Archive**>(this->data);
			for (size_t i = this->size; i > 0; --i) {
				Archive* pObj = *iter;
				if (pObj) {
					// Releasing the last reference asks the object to destroy itself.
					BSReferredObject* pRef = &pObj->referred;
					long lCount = _InterlockedDecrement((long*)&pRef->uiReferenceCount);
					if (lCount == 0) {
						pRef->Destroy();
					}
				}
				++iter;
			}
		}
		BSTArrayHeapAllocator_Deallocate(this);
		this->size = 0;
	}
	BSTArrayBase_dtor(&this->size);
	BSTArrayHeapAllocator_dtor(this);
}

template class BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>;
}   // namespace ns_BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_dtor

// @f4 0x141b5fc20
namespace ns_NiPointer_Archive_operator_assign_NiPointer_Archive {
// The reference-counted interface embedded at 0x1b0.
struct RefCounted
{
    virtual void unk00();
    virtual void DeleteThis(); // slot 1

    volatile long refCount; // 0x08
};

struct Object
{
    uint8_t              unk000[0x1b0];
    RefCounted ref; // 0x1b0
};

// A counted pointer to an object.
struct Pointer
{
    Pointer* BSAnimationGraphManager_ResetChannelArray_BSScrapArrayAllocator(const Pointer& other); // operator=

    Object* ptr;
};

Pointer* Pointer::BSAnimationGraphManager_ResetChannelArray_BSScrapArrayAllocator(const Pointer& other)
{
    Object* old = ptr;
    Object* p = other.ptr;
    if (old != p)
    {
        if (p)
        {
            _InterlockedIncrement(&p->ref.refCount);
        }
        ptr = p;
        if (old)
        {
            RefCounted* r = &old->ref;
            if (_InterlockedDecrement(&r->refCount) == 0)
            {
                r->DeleteThis();
            }
        }
    }
    return this;
}
}   // namespace ns_NiPointer_Archive_operator_assign_NiPointer_Archive

// @f4 0x141b5fc70
namespace ns_NiPointer_Archive_operator_assign_Archive {
struct RefBlock
{
    virtual void Unused();
    virtual void Destroy();

    volatile long refCount;     // 0x08

    void Release() { if (_InterlockedDecrement(&refCount) == 0) Destroy(); }
};

struct Object
{
    uint8_t pad[0x1b0];
    RefBlock block;   // 0x1b0
};

struct Handle
{
    Handle* NiPointer_Archive_operator_assign(Object* newObject);

    Object* object;
};

Handle* Handle::NiPointer_Archive_operator_assign(Object* newObject)
{
    Object* old = object;
    if (old != newObject) {
        if (newObject)
            _InterlockedIncrement(&newObject->block.refCount);
        object = newObject;
        if (old)
            old->block.Release();
    }
    return this;
}
}   // namespace ns_NiPointer_Archive_operator_assign_Archive

// @f4 0x141b5fd70
namespace ns_BSTArray_BSHash_BSTArrayHeapAllocator_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_BSHash_BSTArrayHeapAllocator_scalar_deleting_dtor(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTArray_BSHash_BSTArrayHeapAllocator_scalar_deleting_dtor

// @f4 0x141b5fdf0
namespace ns_BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_dtor(void*, int);

void* BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_scalar_deleting_dtor

// @f4 0x141b5fe50
namespace ns_NiPointer_Archive_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x1b0];
    unsigned char m1b0; // +0x1b0
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(int);
    int m8; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NiPointer_Archive_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->m0 != 0)
    {
        Object3* sub = (Object3*)&apArg1->m0->m1b0;
        if (_InterlockedDecrement((long*)&sub->m8) == 0)
        {
            sub->vf1(apArg2);
        }
    }
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_NiPointer_Archive_scalar_deleting_dtor

// @f4 0x141b5fec0
namespace ns_Archive_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Archive;

void Archive_dtor(Archive* object);  // Archive's destructor

// src: RTTI (slot 0 of Archive's vtable, .?AVArchive@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(Archive* object, unsigned int flags)
{
    Archive_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_Archive_scalar_deleting_dtor

// @f4 0x141b5ff20
namespace ns_ArchiveFile_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class ArchiveFile;

void ArchiveFile_dtor(ArchiveFile* object);  // ArchiveFile's destructor

// src: RTTI (slot 0 of ArchiveFile's vtable, .?AVArchiveFile@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ArchiveFile* object, unsigned int flags)
{
    ArchiveFile_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_ArchiveFile_scalar_deleting_dtor

// @f4 0x141b5ff80
namespace ns_CompressedArchiveFile_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CompressedArchiveFile;

void CompressedArchiveFile_dtor(CompressedArchiveFile* object);  // CompressedArchiveFile's destructor

// src: RTTI (slot 0 of CompressedArchiveFile's vtable, .?AVCompressedArchiveFile@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CompressedArchiveFile* object, unsigned int flags)
{
    CompressedArchiveFile_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CompressedArchiveFile_scalar_deleting_dtor

// @f4 0x142bfdea0
namespace ns_atexit_ArchiveManager_spMasterArchives {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// The part of the element type that lies before its reference count: its own vtable and 0x1a8 bytes of fields not
// read here.
class OwnerHead
{
public:
	virtual ~OwnerHead();

	uint64_t unk008, unk010, unk018, unk020, unk028, unk030;  // 008-037
	uint64_t unk038, unk040, unk048, unk050, unk058, unk060;  // 038-067
	uint64_t unk068, unk070, unk078, unk080, unk088, unk090;  // 068-097
	uint64_t unk098, unk0A0, unk0A8, unk0B0, unk0B8, unk0C0;  // 098-0C7
	uint64_t unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0;  // 0C8-0F7
	uint64_t unk0F8, unk100, unk108, unk110, unk118, unk120;  // 0F8-127
	uint64_t unk128, unk130, unk138, unk140, unk148, unk150;  // 128-157
	uint64_t unk158, unk160, unk168, unk170, unk178, unk180;  // 158-187
	uint64_t unk188, unk190, unk198, unk1A0, unk1A8;  // 188-1AF
};

// The element type: the reference-counted base sits at +0x1b0, after OwnerHead.
class Owner : public OwnerHead, public NiRefObject
{
};

// A static array of 18 reference-counted pointers to Owner; atexit_ArchiveManager_spMasterArchives is its atexit destructor.
extern NiPointer<Owner> ArchiveManager_spMasterArchives[18];

void atexit_ArchiveManager_spMasterArchives()
{
	NiPointer<Owner>* element = ArchiveManager_spMasterArchives + 18;
	for (int count = 17; count >= 0; --count) {
		--element;
		element->Release();
	}
}
}   // namespace ns_atexit_ArchiveManager_spMasterArchives
