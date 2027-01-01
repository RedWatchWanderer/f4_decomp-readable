#include "f4_common.h"
#include <intrin.h>
#include <sys/stat.h>
#include "MemoryManager.h"
#include "types/BSCriticalSection.h"

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
inline void* HeapAllocate(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
}
inline void HeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(memory, false);
}
void* operator_new_array(size_t size);
inline void* operator new[](size_t size) { return operator_new_array(size); }

extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(BSCriticalSection* section);
extern "C" __declspec(dllimport) uint64_t __stdcall GetTickCount64();

extern long NiRefObject_ms_uiObjects;
extern uint8_t ArchiveManager_bInvalidateOlderFiles;

// src: RTTI (NiRefObject)
class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
};

enum BSFileMode_BSFile_ctor_char { BSFILE_READ = 0 };
// src: RTTI (BSFile)
class BSFile {
public:
    BSFile(const char* name, BSFileMode_BSFile_ctor_char mode, size_t bufferSize, bool text);
    virtual ~BSFile();
    virtual void Slot1();
    virtual void Slot2();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual size_t DoRead(void* buffer, size_t bytes);
    virtual void DoWrite();
    virtual void Slot7();
    virtual void GetFileSize();
    virtual void Slot9();
    virtual void OpenByFilePointer();
    virtual size_t GetSize();
    void Open(bool a, bool b);
    void ChangeBufferSize(uint32_t size);
    void RefreshSize() { GetSize(); }
    void Read(void* buffer, size_t bytes) { position += DoRead(buffer, bytes); }
    uint64_t position;
    char unk10[0x3c];
    bool good;
    char unk4d[0x13];
    int32_t bufferPosition;
    char unk64[8];
    char fileName[0x114];
    uint64_t truePosition;
    char unk188[0x28];
};

struct ArchiveFile {
    uint64_t hash;
    uint32_t size;
    uint32_t offset;
    ArchiveFile() : size(0), offset(0) {}
    static void* operator new[](size_t size) { return HeapAllocate(size); }
};
struct ArchiveFolder {
    uint64_t hash;
    uint32_t fileCount;
    ArchiveFile* files;
    ArchiveFolder() : fileCount(0), files(0) {}
};
struct NameOffset {
    uint64_t value;
    static void* operator new[](size_t size) { return HeapAllocate(size); }
};
struct ArchiveHeader_BSArchiveHeader_ctor {
    ArchiveHeader_BSArchiveHeader_ctor();
    uint32_t uiTag;
    uint32_t uiVersion;
    uint32_t uiHeaderSize;
    uint32_t oFlags;
    uint32_t uiDirectories;
    uint32_t uiFiles;
    uint32_t uiDirectoryNamesLength;
    uint32_t uiFileNamesLength;
    uint16_t usArchiveType;
    uint16_t pad;
};
struct ArchiveData {
    ArchiveHeader_BSArchiveHeader_ctor header;
    ArchiveFolder* folders;
    ArchiveData() : folders(0) {}
};

void ArchiveManager_InvalidateFileInArchives(ArchiveFolder* folder, ArchiveFile* file, uint32_t flags);

// src: RTTI (Archive, its BSFile and NiRefObject vtables)
class Archive : public ArchiveData, public BSFile, public NiRefObject {
public:
    Archive(char* apArchiveName, size_t auiBufferSize, bool abSecondaryArchive, bool abInvalidateOtherArchives);
    virtual ~Archive();
    virtual size_t DoRead(void* buffer, size_t bytes);
    void ReadFiles(ArchiveFile* files, uint32_t count) { Read(files, (size_t)count * sizeof(ArchiveFile)); }
    bool QLoadStrings();
    void FindNewerAndInvalidate();
    int64_t ArchiveFileTime;
    int64_t uiFileNameArrayOffset;
    int64_t uiLastDirectoryIndex;
    int64_t uiLastFileIndex;
    BSCriticalSection ArchiveCriticalSection;
    uint8_t cArchiveFlags;
    char* pDirectoryStringArray;
    uint64_t* pDirectoryStringOffsets;
    char* pFileNameStringArray;
    NameOffset** pFileNameStringOffsets;
};

// src: PC_PDB_2019 0x141b5cbe0
Archive::Archive(char* apArchiveName, size_t auiBufferSize, bool abSecondaryArchive, bool abInvalidateOtherArchives)
    : BSFile(apArchiveName, BSFILE_READ, auiBufferSize, false)
{
    InitializeCriticalSection(&ArchiveCriticalSection);
    uiLastDirectoryIndex = -1;
    uiLastFileIndex = -1;
    folders = 0;
    pDirectoryStringArray = 0;
    pDirectoryStringOffsets = 0;
    pFileNameStringArray = 0;
    pFileNameStringOffsets = 0;
    cArchiveFlags = 0;
    uiFileNameArrayOffset = 0;
    Open(false, false);
    if (!good) return;
    if (abSecondaryArchive) cArchiveFlags |= 8;
    Read(&header, 0x24);
    if (header.uiTag != 0x415342 || header.uiVersion > 0x68) {
        cArchiveFlags |= 1;
        return;
    }
    if (header.uiVersion < 0x68) header.oFlags &= ~0x100;
    if (!(cArchiveFlags & 8)) {
        GetTickCount64();
        uint64_t* diskFolders = new uint64_t[header.uiDirectories];
        folders = new ArchiveFolder[header.uiDirectories];
        Read(diskFolders, (size_t)header.uiDirectories * 8);
        if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(diskFolders, false);
        if ((header.oFlags & 1) && QLoadStrings()) {
            cArchiveFlags |= 0x10;
            pDirectoryStringArray = new char[header.uiDirectoryNamesLength];
            pDirectoryStringOffsets = new uint64_t[header.uiDirectories];
        }
        if ((bool)((header.oFlags >> 1) & 1) && QLoadStrings()) {
            cArchiveFlags |= 0x20;
            pFileNameStringArray = new char[header.uiFileNamesLength];
            pFileNameStringOffsets = new NameOffset*[header.uiDirectories];
        }
        uint32_t icurrentDirectoryStringOffset = 0;
        for (uint32_t i = 0; i < header.uiDirectories; ++i) {
            if (header.oFlags & 1) {
                uint8_t clength;
                Read(&clength, 1);
                if (QLoadStrings()) {
                    Read(pDirectoryStringArray + icurrentDirectoryStringOffset, clength);
                    pDirectoryStringOffsets[i] = icurrentDirectoryStringOffset;
                    icurrentDirectoryStringOffset += clength;
                } else {
                    char ptempBuffer[256];
                    Read(ptempBuffer, clength);
                }
            }
            ArchiveFile* files = new ArchiveFile[folders[i].fileCount];
            ReadFiles(files, folders[i].fileCount);
            folders[i].files = files;
        }
        uint64_t icurrentFileNameStringOffset = 0;
        if ((bool)((header.oFlags >> 1) & 1)) {
            uiFileNameArrayOffset = bufferPosition != -1 ? bufferPosition : truePosition;
            if (QLoadStrings()) {
                Read(pFileNameStringArray, header.uiFileNamesLength);
                for (uint64_t i = 0; i < header.uiDirectories; ++i) {
                    pFileNameStringOffsets[i] = new NameOffset[folders[i].fileCount];
                    for (uint64_t j = 0; j < folders[i].fileCount; ++j) {
                        pFileNameStringOffsets[i][j].value = icurrentFileNameStringOffset;
                        icurrentFileNameStringOffset += (uint32_t)strlen(pFileNameStringArray + icurrentFileNameStringOffset) + 1;
                    }
                }
            }
        }
        GetTickCount64();
    }
    struct _stat64i32 stats;
    _stat64i32(fileName, &stats);
    ArchiveFileTime = stats.st_mtime;
    if (!(cArchiveFlags & 8)) {
        if (ArchiveManager_bInvalidateOlderFiles) {
            GetTickCount64();
            FindNewerAndInvalidate();
            GetTickCount64();
        }
        if (abInvalidateOtherArchives) {
            for (uint32_t i = 0; i < header.uiDirectories; ++i) {
                uint32_t folder = i;
                for (uint32_t j = 0; j < folders[folder].fileCount; ++j)
                    ArchiveManager_InvalidateFileInArchives(&folders[folder], &folders[folder].files[j], header.usArchiveType);
            }
        }
    }
    ChangeBufferSize(0x2800);
    RefreshSize();
}
