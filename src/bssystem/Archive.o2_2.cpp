// Functions of bssystem/Archive in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <windows.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include "NiRefObject.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <io.h>
#include <atomic>
#include <new>
#include "BSSpinLock.h"

// @f4 0x141b5a040
namespace ns_StandardizeModelPath {
extern const char string_401[];  // 3-char extension

// src: PC_PDB_2019 0x141b5a040
void StandardizeModelPath(const char* apFileName, char* apStandardizedFileName, unsigned __int64 auiOutSize)
{
	size_t len = strlen(apFileName);
	if (len > 3 && !_stricmp(apFileName + len - 3, string_401)) {
		strcpy_s(apStandardizedFileName, auiOutSize, "Trees");
		strcat_s(apStandardizedFileName, auiOutSize, apFileName);
	} else if (_strnicmp(apFileName, "meshes\\", 7)) {
		strcpy_s(apStandardizedFileName, auiOutSize, "meshes\\");
		strcat_s(apStandardizedFileName, auiOutSize, apFileName);
	} else {
		strcpy_s(apStandardizedFileName, auiOutSize, apFileName);
	}
}
}   // namespace ns_StandardizeModelPath

// @f4 0x141b5a110
namespace ns_ArchiveManager_Init {
struct MemoryManager
{
    void* Allocate(size_t count, unsigned int flags, bool zero);
};

void MemoryManager_UpdateInitState(void* allocator, int* state);
extern "C" void* MemoryManager_Allocate(void* allocator, size_t count, unsigned int flags, bool zero);

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern bool ArchiveManager_bUseArchives;
extern void* ArchiveManager_sMasterArchiveList;
extern char ArchiveManager_sMasterFilePath;
extern uint64_t ArchiveManager_uiArchiveFileBufferSizeS;
extern char string_2;
extern int (*imp_strcpy_s)(char* strDestination, size_t numberOfElements, const char* strSource);

// src: PC_PDB_2019 0x141b5a110
void ArchiveManager_Init(bool abUseArchives, const char* masterFilePath, const char* archiveList, uint64_t fileBufferSize)
{
    uint64_t size = fileBufferSize;

    ArchiveManager_bUseArchives = abUseArchives;

    if (archiveList != 0)
    {
        size_t length = strlen(archiveList);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* buffer = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, length + 1, 0, false);
        ArchiveManager_sMasterArchiveList = buffer;
        imp_strcpy_s((char*)buffer, length + 1, archiveList);
    }
    else
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* buffer = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0, 0, false);
        ArchiveManager_sMasterArchiveList = buffer;
        *(char*)buffer = 0;
    }

    if (masterFilePath != 0)
        imp_strcpy_s(&ArchiveManager_sMasterFilePath, 0x104, masterFilePath);
    else
        imp_strcpy_s(&ArchiveManager_sMasterFilePath, 0x104, reinterpret_cast<const char*>(&string_2));
    ArchiveManager_uiArchiveFileBufferSizeS = size;
}
}   // namespace ns_ArchiveManager_Init

// @f4 0x141b5a250
namespace ns_ArchiveManager_SetInvalidation {
extern char     MemoryManager_Instance_cbuffer[];  // MemoryManager instance
extern uint32_t MemoryManager_Instance_uiinitFence;    // MemoryManager init state

class MemoryManager  // src: RTTI
{
public:
	static MemoryManager& GetSingleton()
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
	}

	void* Allocate(uint64_t a_size, uint32_t a_alignment, bool a_aligned);

protected:
	static void UpdateInitState(char* a_instance, uint32_t* a_state);
};

extern bool  ArchiveManager_bInvalidateOlderFiles;
extern char* ArchiveManager_sArchiveInvalidationFile;

void ArchiveManager_SetInvalidation(bool a_flag, const char* a_string)
{
	ArchiveManager_bInvalidateOlderFiles = a_flag;
	if (a_string) {
		size_t length = strlen(a_string);
		ArchiveManager_sArchiveInvalidationFile = static_cast<char*>(MemoryManager::GetSingleton().Allocate(length + 1, 0, false));
		strcpy_s(ArchiveManager_sArchiveInvalidationFile, length + 1, a_string);
	}
}
}   // namespace ns_ArchiveManager_SetInvalidation

// @f4 0x141b5a2e0
namespace ns_ArchiveManager_Shutdown {
void MemoryManager_UpdateInitState(void* pool, void* flag);
void MemoryManager_Deallocate(void* pool, void* block, int alignment);

extern void* ArchiveManager_sArchiveInvalidationFile;
extern void* ArchiveManager_sMasterArchiveList;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

// Releases the two global buffers through the pool allocator.
void ArchiveManager_Shutdown()
{
    void* first = ArchiveManager_sArchiveInvalidationFile;
    if (first) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, first, 0);
    }
    void* second = ArchiveManager_sMasterArchiveList;
    if (second) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, second, 0);
    }
}
}   // namespace ns_ArchiveManager_Shutdown

// @f4 0x141b5a7f0
namespace ns_ArchiveManager_OpenArchive {
typedef uint64_t vfunc_t(...);

class Archive;
class ArchiveManager;
class FileFinder;
class MemoryManager;
void * AllocateDefaultAlignedBytes(unsigned __int64);
class ArchiveManager {
public:
    static Archive * OpenArchive(char const * apArchiveName, unsigned short aiForceArchiveType, bool abInvalidateOtherArchives);
};
class FileFinder {
public:
    enum FILE_LOCATION {};
public:
    FileFinder::FILE_LOCATION Exist(char const *, char *, unsigned int, unsigned int);
};
class MemoryManager {
    friend class ArchiveManager;
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern char ArchiveManager_bUseArchives;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t * FileFinder_pFinder;
extern uint8_t * ArchiveManager_pArchiveList;

uint8_t BSTArrayBase_ctor(uint8_t *);
uint8_t BSTArrayHeapAllocator_ctor(uint8_t *);

uint64_t Archive_ctor(uint8_t *, char *, uint64_t, bool, bool);
uint32_t BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_Add_Archive(uint8_t *, uint8_t *);

// src: PC_PDB_2019 0x141b5a7f0
Archive * ArchiveManager::OpenArchive(char const * apArchiveName, unsigned short aiForceArchiveType, bool abInvalidateOtherArchives)
{
    char * a1 = (char *)apArchiveName;
    uint32_t FVar1;
    uint8_t *v2;
    uint8_t *self;
    char s228 [272];
    char s118 [272];

    if (((ArchiveManager_bUseArchives == '\0') || (strcpy_s(s228,0x104,a1), FileFinder_pFinder == (uint8_t *)0x0)) || (FVar1 = ((uint32_t)(((FileFinder *)(FileFinder_pFinder))->Exist((char const *)(a1), s228, 1, 0xffffffff))), FVar1 == 0)) {
        return (Archive *)((uint8_t *)0x0);
    }
    strcpy_s(s118,0x104,s228);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
    }
    v2 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x260, 0, false)));
    v2 = v2 != 0 ? (uint8_t *)Archive_ctor(v2,s118,0x40000,false,abInvalidateOtherArchives) : 0;
    if (v2 != (uint8_t *)0x0) {
        if ((v2[0x4c] != (uint8_t)0x0) && (((uint8_t)v2[0x238] & 1) == 0)) {
            if (ArchiveManager_pArchiveList == (uint8_t *)0x0) {
                self = ((uint8_t *)(AllocateDefaultAlignedBytes(0x18)));
                if (self != (uint8_t *)0x0) {
                    BSTArrayHeapAllocator_ctor(self);
                    BSTArrayBase_ctor((uint8_t *)(self + 0x10));
                    ArchiveManager_pArchiveList = (uint8_t *)self;
                }
                else {
                    ArchiveManager_pArchiveList = (uint8_t *)0x0;
                }
            }
            BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_Add_Archive(ArchiveManager_pArchiveList,v2);
            if (aiForceArchiveType != 0) {
                *(uint16_t *)(v2 + 0x1e0) = aiForceArchiveType;
            }
        }
        else {
            ((void (*)(uint8_t *, uint64_t))((vfunc_t *)**(uint64_t **)v2))(v2,1);
            v2 = 0;
        }
    }
    return (Archive *)(v2);
}
}   // namespace ns_ArchiveManager_OpenArchive

// @f4 0x141b5aaa0
namespace ns_ArchiveManager_RemoveArchive {
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject)
        {
            if (pObject)
                pObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const
    {
        return m_pObject;
    }

    T* m_pObject;
};

class BSFile
{
public:
    virtual ~BSFile();

    void* FileMembers[53];
};

class Archive : public BSFile, public NiRefObject
{
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex)
    {
        return static_cast<T*>(data)[auiIndex];
    }

    void Remove(unsigned int auiIndex, unsigned int auiCount);
};

extern BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>* ArchiveManager_pArchiveList;
extern NiPointer<Archive> ArchiveManager_spLastArchive;
extern NiPointer<Archive> ArchiveManager_spMasterArchives[2][9];

class ArchiveManager
{
public:
    static bool RemoveArchive(Archive* apArchive);
};

// src: PC_PDB_2019 0x141b5aaa0
bool ArchiveManager::RemoveArchive(Archive* apArchive)
{
    if (!ArchiveManager_pArchiveList || !apArchive)
        return false;

    unsigned int uiIndex = static_cast<unsigned int>(-1);
    unsigned int uiSize = ArchiveManager_pArchiveList->size;
    for (unsigned int i = 0; i < uiSize && uiIndex == static_cast<unsigned int>(-1); ++i)
    {
        if ((*ArchiveManager_pArchiveList)[i] == apArchive)
            uiIndex = i;
    }

    if (uiIndex != static_cast<unsigned int>(-1))
    {
        ArchiveManager_pArchiveList->Remove(uiIndex, 1);
    }

    for (unsigned int i = 0; i < 9; ++i)
    {
        if (ArchiveManager_spMasterArchives[0][i] == apArchive)
            ArchiveManager_spMasterArchives[0][i] = 0;
        if (ArchiveManager_spMasterArchives[1][i] == apArchive)
            ArchiveManager_spMasterArchives[1][i] = 0;
    }

    if (ArchiveManager_spLastArchive == apArchive)
        ArchiveManager_spLastArchive = 0;

    return true;
}
}   // namespace ns_ArchiveManager_RemoveArchive

// @f4 0x141b5abe0
namespace ns_ArchiveManager_CloseArchive {
struct Localm118;

struct Localm118
{
	char pad00[0x110];
};

extern unsigned __int64 ArchiveManager_pArchiveList;
extern unsigned __int64 FileFinder_pFinder;
extern "C" __declspec(dllimport) int __cdecl strcpy_s(char*, size_t, const char*);
unsigned int FileFinder_Exist(unsigned __int64, unsigned __int64, void*, unsigned int, unsigned int);
unsigned __int64 ArchiveManager_GetArchive(void*);
unsigned char ArchiveManager_RemoveArchive(unsigned __int64);

unsigned char ArchiveManager_CloseArchive(unsigned __int64 auiArg0)
{
	Localm118 kLocalm118;
	if (ArchiveManager_pArchiveList)
	{
	strcpy_s((char*)&kLocalm118, 0x104, (const char*)auiArg0);
	unsigned __int64 v0 = FileFinder_pFinder;
	if (v0)
	{
	unsigned int r1 = FileFinder_Exist(v0, auiArg0, &kLocalm118, 1, 0xffffffff);
	if ((unsigned int)r1)
	{
	unsigned __int64 r2 = ArchiveManager_GetArchive(&kLocalm118);
	unsigned char r3 = ArchiveManager_RemoveArchive(r2);
	return (unsigned char)r3;
	}
	}
	}
	return 0;
}
}   // namespace ns_ArchiveManager_CloseArchive

// @f4 0x141b5ac70
namespace ns_ArchiveManager_CloseAll {
extern unsigned MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern void MemoryManager_UpdateInitState(char *, unsigned *);
class MemoryManager;
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);
extern void BSTArrayBase_dtor(BSTArrayBase *);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *);

static inline MemoryManager *manager() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer);
}
struct ArchiveRef {
  virtual ~ArchiveRef();
  virtual void DeleteThis();
  long references;
  void DecRefCount() {
    unsigned newRefCount = _InterlockedDecrement(&references);
    if (!newRefCount)
      DeleteThis();
  }
};
class Archive {
public:
  char streamState[0x1b0];
  ArchiveRef ref;
};
struct ArchivePtr {
  Archive *ptr;
  void assign(Archive *other) {
    if (ptr != other) {
      Archive *old = ptr;
      if (other)
        _InterlockedIncrement(&other->ref.references);
      ptr = other;
      if (old)
        old->ref.DecRefCount();
    }
  }
};
struct ArchiveArray : BSTArrayHeapAllocator, BSTArrayBase {};
extern void BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_dtor(ArchiveArray *);
extern ArchiveArray *ArchiveManager_pArchiveList;
struct BSHash {
  unsigned char cLast, cLast2, cLength, cFirst;
  unsigned iCRC;
};
struct HashArray : BSTArrayHeapAllocator, BSTArrayBase {
  BSHash *operator[](unsigned i) const {
    return static_cast<BSHash **>(data)[i];
  }
};
extern HashArray *ArchiveManager_pInvalidateFileNameHashes, *ArchiveManager_pInvalidateDirectoryHashes;
struct ArchiveCache {
  ArchivePtr first[9], second[9];
};
extern ArchiveCache ArchiveManager_spMasterArchives;
class ArchiveManager {
public:
  static void CloseAll();
};

// src: PC_PDB_2019 0x141b5ac70
void ArchiveManager::CloseAll() {
  if (ArchiveManager_pArchiveList) {
    ArchiveArray *all = ArchiveManager_pArchiveList;
    BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_dtor(all);
    MemoryManager_Deallocate(manager(), all, false);
    ArchiveManager_pArchiveList = 0;
  }
  if (ArchiveManager_pInvalidateFileNameHashes) {
    for (unsigned i = 0; i < ArchiveManager_pInvalidateFileNameHashes->size; ++i)
      MemoryManager_Deallocate(manager(), (*ArchiveManager_pInvalidateFileNameHashes)[i], false);
    HashArray *files = ArchiveManager_pInvalidateFileNameHashes;
    if (files->data) {
      files->Deallocate();
      files->size = 0;
    }
    BSTArrayBase_dtor(files);
    BSTArrayHeapAllocator_dtor(files);
    MemoryManager_Deallocate(manager(), files, false);
  }
  if (ArchiveManager_pInvalidateDirectoryHashes) {
    for (unsigned i = 0; i < ArchiveManager_pInvalidateDirectoryHashes->size; ++i)
      MemoryManager_Deallocate(manager(), (*ArchiveManager_pInvalidateDirectoryHashes)[i], false);
    HashArray *directories = ArchiveManager_pInvalidateDirectoryHashes;
    if (directories->data) {
      directories->Deallocate();
      directories->size = 0;
    }
    BSTArrayBase_dtor(directories);
    BSTArrayHeapAllocator_dtor(directories);
    MemoryManager_Deallocate(manager(), directories, false);
  }
  for (unsigned i = 0; i < 9; ++i) {
    ArchiveManager_spMasterArchives.first[i].assign(0);
    ArchiveManager_spMasterArchives.second[i].assign(0);
  }
}
}   // namespace ns_ArchiveManager_CloseAll

// @f4 0x141b5d220
namespace ns_Archive_dtor {
uint64_t Archive_DeleteDirectoryStringArray();
uint64_t Archive_DeleteFilenameStringArray(uint64_t, uint32_t);
uint64_t Archive_DeleteFileData(uint64_t);
uint64_t BSFile_dtor(uint64_t);

extern unsigned char Archive_vftable[];
extern unsigned char Archive_vftable_2[];
extern unsigned char NiRefObject_vftable[];
extern volatile long NiRefObject_ms_uiObjects;

uint64_t Archive_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(Archive_vftable);
    *reinterpret_cast<uint64_t*>(arg1 + 0x1b0) = reinterpret_cast<uintptr_t>(Archive_vftable_2);
    Archive_DeleteDirectoryStringArray();
    Archive_DeleteFilenameStringArray(arg1, 0);
    Archive_DeleteFileData(arg1);
    DeleteCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(arg1 + 0x210));
    *reinterpret_cast<uint64_t*>(arg1 + 0x1b0) = reinterpret_cast<uintptr_t>(NiRefObject_vftable);
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    return BSFile_dtor(arg1);
}
}   // namespace ns_Archive_dtor

// @f4 0x141b5d290
namespace ns_Archive_DoesFileCollide {
struct BSHash;

struct Archive
{
    uint8_t pad0[0x1cc];
    union
    {
        uint8_t flagsByte;
        uint32_t flags;
    };

    const char* DoesFileCollide(BSHash& arDirectoryHash, BSHash& arFileNameHash, char* apFileName);
    __declspec(noalias) bool Archive_FindDirectory(BSHash& arDirectoryHash, uint64_t& aruiDirectoryIndex, const char* apDirectoryName);
    __declspec(noalias) bool Archive_FindFileInDirectory(uint64_t auiDirectoryIndex, BSHash& arFileNameHash, uint64_t& aruiFileIndex, const char* apFileName, bool abSkip);
    __declspec(noalias) char* Archive_GetDirectoryString(uint64_t auiDirectoryIndex);
    __declspec(noalias) char* Archive_GetFileString(uint64_t auiDirectoryIndex, uint64_t auiFileIndex);
};

extern bool ArchiveManager_bCheckRuntimeCollisions;

extern "C" __declspec(dllimport) int __cdecl _splitpath_s(
    const char* path,
    char* drive,
    uint64_t driveNumberOfElements,
    char* dir,
    uint64_t dirNumberOfElements,
    char* fname,
    uint64_t nameNumberOfElements,
    char* ext,
    uint64_t extNumberOfElements);

extern "C" __declspec(dllimport) int __cdecl _stricmp(const char* string1, const char* string2);

const char* Archive::DoesFileCollide(BSHash& arDirectoryHash, BSHash& arFileNameHash, char* apFileName)
{
    if (ArchiveManager_bCheckRuntimeCollisions && (this->flagsByte & 1) != 0 && ((uint8_t)(this->flags >> 1) & 1) != 0)
    {
        uint64_t uidirectoryIndex;
        uint64_t uifileIndex;
        char pdirectoryName[260];
        char pfileName[260];

        _splitpath_s(apFileName, 0, 0, pdirectoryName, 260, pfileName, 260, 0, 0);
        if (Archive_FindDirectory(arDirectoryHash, uidirectoryIndex, 0))
        {
            if (Archive_FindFileInDirectory(uidirectoryIndex, arFileNameHash, uifileIndex, 0, false))
            {
                char* dirStr = Archive_GetDirectoryString(uidirectoryIndex);
                char* fileStr = Archive_GetFileString(uidirectoryIndex, uifileIndex);
                if (_stricmp(dirStr, pdirectoryName) != 0)
                {
                    return dirStr;
                }
                if (_stricmp(fileStr, pfileName) != 0)
                {
                    return fileStr;
                }
            }
        }
    }
    return 0;
}
}   // namespace ns_Archive_DoesFileCollide

// @f4 0x141b5d3d0
namespace ns_Archive_FindNewerAndInvalidate {
struct Hash{unsigned __int64 value;int Compare(unsigned __int64 b)const{if(value<b)return -1;if(value>b)return 1;return 0;}};struct List{Hash** data;void* p8;unsigned count;bool Has(const unsigned __int64& h)const{for(unsigned i=0;i<count;++i)if(data[i]->Compare(h)==0)return true;return false;}};extern List* ArchiveManager_pInvalidateDirectoryHashes;extern List* ArchiveManager_pInvalidateFileNameHashes;extern char string_41[],string_5[],string_2[];extern unsigned char ArchiveManager_sMasterFilePath;
struct Sub{unsigned __int64 hash;unsigned f8,flags;void Clear(){flags&=0x80000000u;}};struct Entry{unsigned __int64 hash;unsigned count;Sub* subs;};struct Object{
void* p0;void* p8;void* p10;void* p18;void* p20;void* p28;void* p30;void* p38;void* p40;void* p48;void* p50;void* p58;void* p60;void* p68;void* p70;void* p78;void* p80;void* p88;void* p90;void* p98;void* pa0;void* pa8;void* pb0;void* pb8;void* pc0;void* pc8;void* pd0;void* pd8;void* pe0;void* pe8;void* pf0;void* pf8;void* p100;void* p108;void* p110;void* p118;void* p120;void* p128;void* p130;void* p138;void* p140;void* p148;void* p150;void* p158;void* p160;void* p168;void* p170;void* p178;void* p180;void* p188;void* p190;void* p198;void* p1a0;void* p1a8;void* p1b0;void* p1b8;void* p1c0;unsigned f1c8,flags,count,f1d4;void* p1d8;void* p1e0;Entry* entries;bool Flag1()const{return(flags&1)!=0;}bool Flag2()const{return(flags>>1)&1;}const char* Archive_GetDirectoryString(size_t);const char* Archive_GetFileString(size_t,size_t);void Archive_PlatformGetLastWriteTime(unsigned __int64*);unsigned Archive_InvalidateOlderFilesByPath(void*,const char*,unsigned __int64*);size_t Archive_FindNewerAndInvalidate();};
size_t Object::Archive_FindNewerAndInvalidate(){size_t result=0;if(Flag1()&&Flag2()){for(size_t i=0;i<count;++i){Entry* e=entries+i;if(ArchiveManager_pInvalidateDirectoryHashes&&ArchiveManager_pInvalidateDirectoryHashes->Has(e->hash)){for(unsigned k=0;k<e->count;++k)e->subs[k].Clear();result+=e->count;continue;}char path[260];strcpy_s(path,260,string_41);strcat_s(path,260,Archive_GetDirectoryString(i));if(_access(path,0)!=-1){for(unsigned j=0;j<e->count;++j){Sub* sub=e->subs+j;if(ArchiveManager_pInvalidateFileNameHashes&&ArchiveManager_pInvalidateFileNameHashes->Has(sub->hash)){sub->Clear();++result;continue;}char full[260];strcpy_s(full,260,path);strcat_s(full,260,string_5);strcat_s(full,260,Archive_GetFileString(i,j));if(_access(full,0)!=-1){sub->Clear();++result;}}}}}else{unsigned __int64 hash;Archive_PlatformGetLastWriteTime(&hash);result=Archive_InvalidateOlderFilesByPath(&ArchiveManager_sMasterFilePath,string_2,&hash);}return result;}
}   // namespace ns_Archive_FindNewerAndInvalidate

// @f4 0x141b5d680
namespace ns_Archive_FindFile {
struct Arg3;

struct Arg3
{
	unsigned __int64 u0;
};

unsigned char Archive_FindDirectory(unsigned __int64, unsigned __int64, Arg3*, unsigned __int64);
unsigned char Archive_FindFileInDirectory(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned char);

unsigned char Archive_FindFile(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, Arg3* apArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5)
{
	unsigned char r0 = Archive_FindDirectory(auiArg0, auiArg1, apArg3, auiArg5);
	unsigned __int64 v0;
	v0 = r0;
	if ((unsigned char)r0)
	{
	unsigned char r1 = Archive_FindFileInDirectory(auiArg0, apArg3->u0, auiArg2, auiArg4, auiArg5, 0);
	if ((unsigned char)r1)
	{
	return 1;
	}
	v0 = r1;
	}
	return 0;
}
}   // namespace ns_Archive_FindFile

// @f4 0x141b5d700
namespace ns_Archive_FindDirectory {
// Reference: saved FO3 archive hash lookup source (read-only), target64-bit indices.
struct Key {unsigned __int64 value;int Compare(Key* rhs){if(value<rhs->value)return -1;else if(value>rhs->value)return 1;return 0;}};
struct Entry {Key key;unsigned count;void* files;};extern bool ArchiveManager_bCheckRuntimeCollisions;
struct Archive {
unsigned int field000;
unsigned int field004;
unsigned int field008;
unsigned int field00c;
unsigned int field010;
unsigned int field014;
unsigned int field018;
unsigned int field01c;
unsigned int field020;
unsigned int field024;
unsigned int field028;
unsigned int field02c;
unsigned int field030;
unsigned int field034;
unsigned int field038;
unsigned int field03c;
unsigned int field040;
unsigned int field044;
unsigned int field048;
unsigned int field04c;
unsigned int field050;
unsigned int field054;
unsigned int field058;
unsigned int field05c;
unsigned int field060;
unsigned int field064;
unsigned int field068;
unsigned int field06c;
unsigned int field070;
unsigned int field074;
unsigned int field078;
unsigned int field07c;
unsigned int field080;
unsigned int field084;
unsigned int field088;
unsigned int field08c;
unsigned int field090;
unsigned int field094;
unsigned int field098;
unsigned int field09c;
unsigned int field0a0;
unsigned int field0a4;
unsigned int field0a8;
unsigned int field0ac;
unsigned int field0b0;
unsigned int field0b4;
unsigned int field0b8;
unsigned int field0bc;
unsigned int field0c0;
unsigned int field0c4;
unsigned int field0c8;
unsigned int field0cc;
unsigned int field0d0;
unsigned int field0d4;
unsigned int field0d8;
unsigned int field0dc;
unsigned int field0e0;
unsigned int field0e4;
unsigned int field0e8;
unsigned int field0ec;
unsigned int field0f0;
unsigned int field0f4;
unsigned int field0f8;
unsigned int field0fc;
unsigned int field100;
unsigned int field104;
unsigned int field108;
unsigned int field10c;
unsigned int field110;
unsigned int field114;
unsigned int field118;
unsigned int field11c;
unsigned int field120;
unsigned int field124;
unsigned int field128;
unsigned int field12c;
unsigned int field130;
unsigned int field134;
unsigned int field138;
unsigned int field13c;
unsigned int field140;
unsigned int field144;
unsigned int field148;
unsigned int field14c;
unsigned int field150;
unsigned int field154;
unsigned int field158;
unsigned int field15c;
unsigned int field160;
unsigned int field164;
unsigned int field168;
unsigned int field16c;
unsigned int field170;
unsigned int field174;
unsigned int field178;
unsigned int field17c;
unsigned int field180;
unsigned int field184;
unsigned int field188;
unsigned int field18c;
unsigned int field190;
unsigned int field194;
unsigned int field198;
unsigned int field19c;
unsigned int field1a0;
unsigned int field1a4;
unsigned int field1a8;
unsigned int field1ac;
unsigned int field1b0;
unsigned int field1b4;
unsigned int field1b8;
unsigned int field1bc;
unsigned int field1c0;
unsigned int field1c4;
unsigned int field1c8;
unsigned flags1cc,count,field1d4;unsigned __int64 field1d8,field1e0;Entry* entries;unsigned __int64 field1f0,field1f8;size_t cached;__int64 status;
unsigned int field210;
unsigned int field214;
unsigned int field218;
unsigned int field21c;
unsigned int field220;
unsigned int field224;
unsigned int field228;
unsigned int field22c;
unsigned int field230;
unsigned int field234;
unsigned flags238;
 Key* GetHash(size_t i){return &entries[i].key;}const char* Archive_GetDirectoryString(size_t);bool Archive_FindDirectory(Key*,size_t*,const char*);
};
bool Archive::Archive_FindDirectory(Key* key,size_t* out,const char* path){
 if(flags238&1)return false;
 bool result=false;
 size_t index=cached;
 if(index<count){if(key->Compare(GetHash(index))==0){*out=index;result=true;}}
 if(!result){status=-1;if(count){size_t lower=0;size_t upper=count;size_t middle=0;size_t step=1;int comparison=0;
 while(step){step=(upper-lower)>>1;middle=lower+step;comparison=key->Compare(GetHash(middle));if(comparison>0)lower=middle;else if(comparison<0)upper=middle;else break;}
 if(comparison==0){*out=middle;cached=middle;result=true;if(path&&ArchiveManager_bCheckRuntimeCollisions&&(flags1cc&1)){char buffer[260];_splitpath_s(path,0,0,buffer,260,0,0,0,0);const char* name=Archive_GetDirectoryString(middle);if(_stricmp(name,buffer))result=false;}}
 }}return result;
}
}   // namespace ns_Archive_FindDirectory

// @f4 0x141b5d8a0
namespace ns_Archive_FindFileInDirectory {
typedef unsigned __int64 ArchiveIndex;
struct FileNameHash {
  unsigned __int64 value;
  int compare(const FileNameHash &other) const {
    if (value < other.value)
      return -1;
    if (value > other.value)
      return 1;
    return 0;
  }
};
struct ArchiveFile {
  FileNameHash name;
  unsigned size, location;
  bool alternate() const { return (location >> 31) != 0; }
  bool available(unsigned char flags, bool includeBoth) const {
    return (includeBoth || alternate() == bool((flags >> 3) & 1)) &&
           (location & 0x7fffffff) != 0;
  }
};
struct ArchiveFolder {
  FileNameHash name;
  unsigned count;
  ArchiveFile *files;
};
extern bool ArchiveManager_bCheckRuntimeCollisions;
struct ArchiveDirectory {
  char streamState[0x1cc];
  unsigned archiveFlags;
  char folderIndex[0x18];
  ArchiveFolder *folders;
  char lookupState[0x18];
  ArchiveIndex lastFile;
  char directoryState[0x28];
  unsigned char flags;

  bool hasNames() const { return ((archiveFlags >> 1) & 1) != 0; }
  bool Archive_CheckInvalidateFile(const ArchiveFile *, const char *) const;
  const char *Archive_GetFileString(ArchiveIndex, ArchiveIndex) const;
};
bool Archive_FindFileInDirectory(ArchiveDirectory *archive, ArchiveIndex folderIndex,
                   const FileNameHash &name, ArchiveIndex &result,
                   const char *path, bool includeBoth) {
  if (archive->flags & 1)
    return false;
  bool found = false;
  ArchiveFolder &folder = archive->folders[folderIndex];
  ArchiveIndex index = archive->lastFile;
  if (index < folder.count) {
    const ArchiveFile &file = folder.files[index];
    if (file.available(archive->flags, includeBoth) &&
        name.compare(file.name) == 0) {
      if (!archive->Archive_CheckInvalidateFile(&file, path)) {
        result = index;
        found = true;
        goto done;
      }
      return false;
    }
  }
  {
    ArchiveIndex high = folder.count;
    if (folder.count) {
      const ArchiveFile *entry;
      ArchiveIndex low = 0, half;
      int order;
      do {
        half = (high - low) / 2;
        index = low + half;
        entry = &folder.files[index];
        order = name.compare(entry->name);
        if (order < 0)
          high = index;
        else if (order > 0)
          low = index;
        else
          break;
      } while (half);
      const ArchiveFile &file = *entry;
      if (!order && file.available(archive->flags, includeBoth) &&
          !archive->Archive_CheckInvalidateFile(&file, path)) {
        result = index;
        found = true;
        archive->lastFile = index;
        if (path && ArchiveManager_bCheckRuntimeCollisions && archive->hasNames()) {
          char baseName[_MAX_PATH];
          _splitpath_s(path, 0, 0, 0, 0, baseName, sizeof(baseName), 0, 0);
          if (_stricmp(archive->Archive_GetFileString(folderIndex, index), baseName))
            found = false;
        }
      }
    }
  }
done:
  return found;
}
}   // namespace ns_Archive_FindFileInDirectory

// @f4 0x141b5dc40
namespace ns_Archive_GetFileByFileEntry {
struct MemoryManager;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// ArchiveFile / CompressedArchiveFile  // src: RTTI
struct ArchiveFile;
struct Archive;

struct ArchiveEntryInfo {
    uint64_t entryHeader;
    uint32_t packedSize : 30;
    uint32_t isCompressed : 1;
    uint32_t reservedFlag : 1;
    uint32_t dataSize : 31;
    uint32_t useAltStorage : 1;

    bool IsAltStorage() const {
        return useAltStorage != 0;
    }

    bool IsCompressed() const {
        return isCompressed != 0;
    }
};

extern "C" ArchiveFile* ArchiveFile_ctor(
    void* mem,
    void* pathOrName,
    Archive* archive,
    uint32_t dataSize,
    uint64_t packedSize,
    void* extraContext);

extern "C" ArchiveFile* CompressedArchiveFile_ctor(
    void* mem,
    void* pathOrName,
    Archive* archive,
    uint32_t dataSize,
    uint64_t packedSize,
    void* extraContext);

// Archive::CreateArchiveFile  // src: reasoned
struct Archive {
    uint32_t headerWords[0x1CC / 4];
    uint32_t archiveFlags;
    uint8_t midBytes[0x238 - 0x1D0];
    uint8_t stateFlags;

    bool IsAltStorage() const {
        return ((stateFlags >> 3) & 1) != 0;
    }

    bool HasCompressedFlag() const {
        return ((archiveFlags >> 2) & 1) != 0;
    }

    ArchiveFile* CreateArchiveFile(
        const ArchiveEntryInfo* entry,
        void* extraContext,
        void* pathOrName);
};

ArchiveFile* Archive::CreateArchiveFile(
    const ArchiveEntryInfo* entry,
    void* extraContext,
    void* pathOrName) {
    if (entry && entry->IsAltStorage() == IsAltStorage() && entry->dataSize != 0) {
        if (HasCompressedFlag() == entry->IsCompressed()) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x1C0, 0, false);
            if (mem) {
                return ArchiveFile_ctor(mem, pathOrName, this, entry->dataSize, entry->packedSize, extraContext);
            }
        } else {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x1F0, 0, false);
            if (mem) {
                return CompressedArchiveFile_ctor(mem, pathOrName, this, entry->dataSize, entry->packedSize, extraContext);
            }
        }
    }
    return nullptr;
}
}   // namespace ns_Archive_GetFileByFileEntry

// @f4 0x141b5dda0
namespace ns_Archive_GetFileEntryForFile {
// Archive::GetFileEntryForFile
// src: PC_PDB_2019 0x141b5dda0
// src: New Vegas twin Archive::GetFileEntryForFile / Archive::FindDirectory (fnv_decomp bssystem/archive.cpp), CC0
// Archive.obj defines FindDirectory (0x141b5d700) ahead of GetFileEntryForFile. Its body is in this unit as in the
// original: with it visible the compiler knows FindDirectory does not keep the address of the directory index, so the
// index is not reloaded after FindFileInDirectory.

class BSHash
{
public:
	bool operator<(const BSHash& arRhs) const { return *(const unsigned __int64*)this < *(const unsigned __int64*)&arRhs; }
	bool operator>(const BSHash& arRhs) const { return *(const unsigned __int64*)this > *(const unsigned __int64*)&arRhs; }
	int Compare(const BSHash& arRhs) const
	{
		if (*this < arRhs)
			return -1;
		if (*this > arRhs)
			return 1;
		return 0;
	}

	unsigned int m_uiCRC;
	unsigned int m_uiExt;
};

class BSFileEntry
{
public:
	BSHash m_hash;
	unsigned int m_uiSize;
	unsigned int m_uiOffset;
};

class BSDirectoryEntry
{
public:
	BSHash m_hash;
	unsigned int m_uiFiles;
	unsigned int pad_000c;
	BSFileEntry* m_pFiles;
};

extern bool ArchiveManager_bCheckRuntimeCollisions;   // archive directory-name check setting

class Archive
{
public:
	bool FindDirectory(BSHash& arDirectoryHash, unsigned __int64& ariDirectoryIndex, const char* apFileName);
	bool FindFileInDirectory(unsigned __int64 aiDirectoryIndex, BSHash& arFileNameHash, unsigned __int64& ariFileIndex, const char* apFileName, bool abSkipSecondaryArchiveCheck);
	BSFileEntry* GetFileEntryForFile(BSHash& arDirectoryHash, BSHash& arFileNameHash, const char* apFileName);
	char* GetDirectoryString(unsigned __int64 aiDirectoryIndex);

	unsigned char pad_0000[0x1cc];
	unsigned int m_uiArchiveFlags;               // 1cc (bit 0: directory names stored)
	unsigned int m_uiDirectories;                // 1d0
	unsigned char pad_01d4[0x1e8 - 0x1d4];
	BSDirectoryEntry* pDirectories;              // 1e8
	unsigned char pad_01f0[0x200 - 0x1f0];
	unsigned __int64 m_iLastDirectoryIndex;      // 200
	unsigned __int64 m_iLastFileIndex;           // 208
	unsigned char pad_0210[0x238 - 0x210];
	unsigned char m_ucStatus;                    // 238 (bit 0: disabled)
};

bool Archive::FindDirectory(BSHash& arDirectoryHash, unsigned __int64& ariDirectoryIndex, const char* apFileName)
{
	if (m_ucStatus & 1)
		return false;
	bool bfound = false;
	unsigned __int64 itempLastDirectoryIndex = m_iLastDirectoryIndex;
	if (itempLastDirectoryIndex < m_uiDirectories && arDirectoryHash.Compare(pDirectories[itempLastDirectoryIndex].m_hash) == 0)
	{
		ariDirectoryIndex = itempLastDirectoryIndex;
		bfound = true;
	}
	else
	{
		m_iLastFileIndex = (unsigned __int64)-1;
		if (m_uiDirectories)
		{
			unsigned __int64 ilowerBound = 0;
			unsigned __int64 iupperBound = m_uiDirectories;
			unsigned __int64 icurrent = 0;
			unsigned __int64 ioffset = 1;
			int icompare = 0;
			while (ioffset)
			{
				ioffset = (iupperBound - ilowerBound) >> 1;
				icurrent = ilowerBound + ioffset;
				icompare = arDirectoryHash.Compare(pDirectories[icurrent].m_hash);
				if (icompare < 0)
					iupperBound = icurrent;
				else if (icompare > 0)
					ilowerBound = icurrent;
				else
					break;
			}
			if (icompare == 0)
			{
				ariDirectoryIndex = icurrent;
				bfound = true;
				m_iLastDirectoryIndex = icurrent;
				if (apFileName && ArchiveManager_bCheckRuntimeCollisions && (m_uiArchiveFlags & 1))
				{
					char pdirectoryName[260];
					_splitpath_s(apFileName, 0, 0, pdirectoryName, 260, 0, 0, 0, 0);
					if (_stricmp(GetDirectoryString(icurrent), pdirectoryName))
						bfound = false;
				}
			}
		}
	}
	return bfound;
}

BSFileEntry* Archive::GetFileEntryForFile(BSHash& arDirectoryHash, BSHash& arFileNameHash, const char* apFileName)
{
	unsigned __int64 idirectoryIndex = 0;
	unsigned __int64 ifileIndex = 0;
	if (FindDirectory(arDirectoryHash, idirectoryIndex, apFileName) &&
		FindFileInDirectory(idirectoryIndex, arFileNameHash, ifileIndex, apFileName, true))
		return &pDirectories[idirectoryIndex].m_pFiles[ifileIndex];
	return 0;
}
}   // namespace ns_Archive_GetFileEntryForFile

// @f4 0x141b5de40
namespace ns_Archive_InvalidateFile_u_int64_BSHash_char {
// src: PC_PDB_2019 0x141b5de40

class BSHash {
public:
    unsigned char cLast;
    unsigned char cLast2;
    unsigned char cLength;
    unsigned char cFirst;
    unsigned int iCRC;
};

class BSFileEntry {
public:
    BSHash nameHash;
    uint32_t fileSize;
    uint32_t flags;
};

struct DirectoryEntry {
    uint64_t directoryIndex;
    uint32_t fileCount;
    uint32_t padC;
    BSFileEntry* files;
};

class Archive {
public:
    char pad0[0x1e8];
    DirectoryEntry* directories;

    bool FindFileInDirectory(unsigned __int64 auiDirectoryIndex, BSHash& arFileNameHash, unsigned __int64& aruiFileIndex, char const* apFileName, bool abCheckUncompressed);
    bool InvalidateFile(unsigned __int64 auiDirectoryIndex, BSHash& arFileNameHash, char const*);
};

bool Archive::InvalidateFile(unsigned __int64 auiDirectoryIndex, BSHash& arFileNameHash, char const*)
{
    unsigned __int64 uifileIndex;
    if (FindFileInDirectory(auiDirectoryIndex, arFileNameHash, uifileIndex, 0, false)) {
        BSFileEntry* file = &directories[auiDirectoryIndex].files[uifileIndex];
        file->flags &= 0x80000000;
        return true;
    }
    return false;
}
}   // namespace ns_Archive_InvalidateFile_u_int64_BSHash_char

// @f4 0x141b5deb0
namespace ns_Archive_InvalidateFile_BSHash_BSHash_char {
bool Archive_FindDirectory(__int64, __int64, __int64, int);
__declspec(noalias) bool Archive_FindFileInDirectory(__int64, __int64, __int64, __int64, __int64, unsigned char);

struct U_lframe { __int64 q[2]; U_lframe() {} }; bool Archive_InvalidateFile_BSHash_BSHash_char(__int64 a0, __int64 a1, __int64 a2, __int64 a3)
{
    U_lframe lframe;
    __int64 v1003;
    __int64 v1004;
    unsigned int v1005;
    __int64 v1006;
    unsigned char v1011;
    __int64 v1020;
    __int64 v1021;
    __int64 v1022;
    __int64 v1023;
    __int64 v1024;
    unsigned char v1029;
    __int64 v1038;
    __int64 v1039;
    __int64 v1040;
    __int64 v1041;
    __int64 v1042;
    unsigned char v1043;
    unsigned char v1046;
    __int64 t13;
    v1003 = (__int64)((__int64)(a2));
    v1004 = (__int64)((__int64)&lframe);
    v1005 = (unsigned int)((unsigned int)0);
    v1006 = (__int64)((__int64)(a0));
    v1011 = (unsigned char)Archive_FindDirectory((__int64)((__int64)(a0)), (__int64)((__int64)(a1)), (__int64)(v1004), (int)((int)(v1005)));
    if (v1011 != (unsigned char)0) {
        v1020 = (__int64)(v1003);
        v1021 = (__int64)(*(__int64*)((char*)((__int64)&lframe)));
        v1022 = (__int64)((__int64)&lframe + (__int64)8);
        v1023 = (__int64)(v1006);
        v1024 = (__int64)(v1021);
        v1029 = (unsigned char)Archive_FindFileInDirectory((__int64)(v1023), (__int64)(v1024), (__int64)(v1020), (__int64)(v1022), (__int64)((__int64)0), (unsigned char)((unsigned char)0));
        if (v1029 != (unsigned char)0) {
            v1038 = (__int64)(*(__int64*)((char*)(v1006) + 488));
            v1039 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 8));
            t13 = (__int64)(v1021 << (int)1);
            v1040 = (__int64)(v1021 + t13);
            v1041 = (__int64)(v1039 << (unsigned char)4);
            v1042 = (__int64)(v1041 + (__int64)*(__int64*)((char*)(v1038) + (v1040)*8 + 16));
            v1043 = (unsigned char)((unsigned char)1);
            *(int*)((char*)(v1042) + 12) &= (int)((-2147483647 - 1));
            return ((unsigned char)(v1043)) != 0;
        }
    }
    v1046 = (unsigned char)((unsigned char)0);
    return ((unsigned char)(v1046)) != 0;
}
}   // namespace ns_Archive_InvalidateFile_BSHash_BSHash_char

// @f4 0x141b5df60
namespace ns_Archive_GetDirectoryString {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
class MemoryManager {
protected:
    static void UpdateInitState(char*, unsigned*);
public:
    static MemoryManager& GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void* Allocate(size_t size, unsigned alignment, bool alignmentRequired);
    void Deallocate(void* mem, bool alignmentRequired);
};

static inline void* malloc_(size_t size) {
    return MemoryManager::GetSingleton().Allocate(size, 0, false);
}
static inline void free_(void* mem) {
    MemoryManager::GetSingleton().Deallocate(mem, false);
}

extern int NiFile_ms_iSeekSet;
extern int NiFile_ms_iSeekCur;

class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual operator bool() const = 0;
    virtual void Seek(__int64 aiNumBytes) = 0;
    virtual size_t GetPosition() const;
    virtual void GetBufferInfo(void* arInfo);
    virtual size_t DoRead(void* apBuffer, size_t auiBytes) = 0;
    virtual size_t DoWrite(const void* apBuffer, size_t auiBytes) = 0;
    size_t Read(void* apBuffer, size_t auiBytes) {
        size_t uiRead = DoRead(apBuffer, auiBytes);
        absoluteCurrentPos += uiRead;
        return uiRead;
    }
    size_t absoluteCurrentPos;
};

class NiFile : public NiBinaryStream {
public:
    virtual void Seek(__int64 aiOffset, int aiWhence);
    char pad10[0x40];
};

class BSFile : public NiFile {
public:
    char pad50[0x1b0 - 0x50];
};

class BSArchive {
public:
    struct Header {
        unsigned int uiTag;
        unsigned int uiVersion;
        unsigned int uiHeaderSize;
        unsigned int uiFlags;
        unsigned int uiDirectories;
        unsigned int uiFiles;
        unsigned int uiDirectoryNamesLength;
        unsigned int uiFileNamesLength;
        unsigned int uiFileFlags;
    };
    struct FileRecord {
        unsigned __int64 uiHash;
        unsigned int uiSize;
        unsigned int uiOffset;
    };
    struct DirectoryRecord {
        unsigned __int64 uiHash;
        unsigned int uiFiles;
        unsigned __int64 uiOffset;
    };
    Header kHeader;
    DirectoryRecord* pDirectories;
};

class Archive : public BSFile, public NiRefObject, public BSArchive {
public:
    __int64 ArchiveFileTime;
    unsigned __int64 uiFileNameArrayOffset;
    unsigned __int64 uiLastDirectoryIndex;
    unsigned __int64 uiLastFileIndex;
    char ArchiveCriticalSection[40];
    unsigned char cArchiveFlags;
    char* pDirectoryStringArray;
    unsigned __int64* pDirectoryStringOffsets;
    char* pFileNameStringArray;
    unsigned __int64** pFileNameStringOffsets;
    char* GetDirectoryString(unsigned __int64 auiDirectoryIndex);
};

// src: PC_PDB_2019 0x141b5df60
char* Archive::GetDirectoryString(unsigned __int64 auiDirectoryIndex) {
    if (cArchiveFlags & 0x10)
        return pDirectoryStringArray + pDirectoryStringOffsets[auiDirectoryIndex];
    if (kHeader.uiFlags & 1) {
        unsigned char clength;
        Seek(sizeof(Header) + kHeader.uiDirectories * sizeof(DirectoryRecord), NiFile_ms_iSeekSet);
        for (unsigned int i = 0; i < auiDirectoryIndex; ++i) {
            Read(&clength, 1);
            Seek(pDirectories[i].uiFiles * sizeof(FileRecord) + clength, NiFile_ms_iSeekCur);
        }
        Read(&clength, 1);
        if (pDirectoryStringArray) {
            free_(pDirectoryStringArray);
            pDirectoryStringArray = 0;
        }
        pDirectoryStringArray = (char*)malloc_(clength);
        Read(pDirectoryStringArray, clength);
        return pDirectoryStringArray;
    }
    return 0;
}
}   // namespace ns_Archive_GetDirectoryString

// @f4 0x142aee360
namespace ns_init_ArchiveManager_spLastArchive {
void atexit_ArchiveManager_spLastArchive();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_ArchiveManager_spLastArchive()
{
    atexit_atonexit(atexit_ArchiveManager_spLastArchive);
}
}   // namespace ns_init_ArchiveManager_spLastArchive

// @f4 0x142aee370
namespace ns_init_ArchiveManager_spMasterArchives {
void atexit_ArchiveManager_spMasterArchives();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_ArchiveManager_spMasterArchives()
{
    atexit_atonexit(atexit_ArchiveManager_spMasterArchives);
}
}   // namespace ns_init_ArchiveManager_spMasterArchives
