// Functions of bssystem/FileFinder in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include <new>
#include <stdlib.h>
#include <io.h>
#include "shared/ListNode.h"
#include "BSTArray_inst.h"
#include "enums/ARCHIVE_TYPE.h"
#include "enums/FileFinder_FILE_LOCATION.h"

// @f4 0x141b4ec90  bssystem/FileFinder.cpp:54
namespace ns_FileFinder_ctor {
class FileFinder;
// The singleton being built: two base subobjects.  src: reasoned name
struct SingletonObject {
    uint8_t m_pad00[0x10];      // 0x00
    uint8_t m_kSecond[0x08];    // 0x10
};

// The thread-local allocation tag the singleton construction switches.
// src: reasoned name (.tls 0x9c0)
extern "C" __declspec(thread) int32_t etMemContextS;

// The singleton and the flag published with it.  src: reasoned name
extern "C" void* FileFinder_pFinder;
extern "C" bool FileFinder_bUseDDXTextures;

// Initialises the two base subobjects.  src: traced callee
extern "C" void BSTArrayHeapAllocator_ctor(void* object);
extern "C" void BSTArrayBase_ctor(void* object);

// Registers a teardown function.  src: traced callee
extern "C" void NiFile_SetFileCreateFunc(void* function);
extern "C" void NiFile_SetFileAccessFunc(void* function);

// The registered teardown functions.  src: traced callee
extern "C" char FileFinder_GetFile_address[];
extern "C" char FileFinder_AccessFile[];

// Builds the singleton, registers its teardown and publishes the flag.
// src: reasoned name
void* FileFinder_ctor(FileFinder* self, void* apBasePath, void* aiFileLogging, bool abUseDDXTextures)
{
    SingletonObject* object = (SingletonObject*)self;
    BSTArrayHeapAllocator_ctor(object);
    BSTArrayBase_ctor(object->m_kSecond);

    int32_t savedTag = etMemContextS;
    etMemContextS = 9;

    if (FileFinder_pFinder == NULL)
        FileFinder_pFinder = self;

    NiFile_SetFileCreateFunc(FileFinder_GetFile_address);
    NiFile_SetFileAccessFunc(FileFinder_AccessFile);
    FileFinder_bUseDDXTextures = abUseDDXTextures;

    etMemContextS = savedTag;
    return self;
}
}   // namespace ns_FileFinder_ctor

// @f4 0x141b4ef00  bssystem/FileFinder.cpp:153
void FileFinder_GetFile_2(void*, void*, void*, int);

void FileFinder_GetFile(void* apName, void* aeMode, void* aiSize)
{
    FileFinder_GetFile_2(apName, aeMode, aiSize, 0xffff);
}

// @f4 0x141b4f240  bssystem/FileFinder.cpp:595
namespace ns_FileFinder_BuildFileList {
void* AllocateDefaultAlignedBytes(size_t size);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

extern bool ArchiveManager_bUseArchives;
extern bool ArchiveManager_bInvalidateOlderFiles;

struct BSSimpleList_char_ptr
{
    BSSimpleList_char_ptr() : m_item(0), m_pkNext(0) {}

    void* m_item;
    void* m_pkNext;
};

BSSimpleList_char_ptr* FileFinder_BuildSingleFileList(const char* path, const char* name, uint32_t mode, BSSimpleList_char_ptr* result);
void FileFinder_PlatformBuildFileList(const char* path, const char* name, BSSimpleList_char_ptr* result);
void ArchiveManager_AddToFileList(BSSimpleList_char_ptr* result, const char* path, const char* name, uint32_t mode);
void BSSimpleList_char_dtor_FileFinder(BSSimpleList_char_ptr* result);

BSSimpleList_char_ptr* FileFinder_BuildFileList(const char* apSearchName, const char* apBaseFilename, uint32_t aiArchiveType, BSSimpleList_char_ptr* apFileList)
{
    if (!apSearchName || !apBaseFilename) {
        return 0;
    }
    if (!strstr(apSearchName, "*") && !strstr(apSearchName, "?")) {
        return FileFinder_BuildSingleFileList(apSearchName, apBaseFilename, aiArchiveType, apFileList);
    }
    if (!apFileList) {
        apFileList = new (AllocateDefaultAlignedBytes(sizeof(BSSimpleList_char_ptr))) BSSimpleList_char_ptr();
    }
    if (!ArchiveManager_bUseArchives || ArchiveManager_bInvalidateOlderFiles) {
        FileFinder_PlatformBuildFileList(apSearchName, apBaseFilename, apFileList);
    }
    ArchiveManager_AddToFileList(apFileList, apSearchName, apBaseFilename, aiArchiveType);
    if (!apFileList->m_pkNext && !apFileList->m_item) {
        BSSimpleList_char_dtor_FileFinder(apFileList);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(apFileList, false);
        apFileList = 0;
    }
    return apFileList;
}
}   // namespace ns_FileFinder_BuildFileList

// @f4 0x141b4f5b0  bssystem/FileFinder.cpp:690
namespace ns_FileFinder_DeleteFileNameList {
struct Object;
struct Object2;
struct BSSimpleList_char_ptr;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    void* m_item; // +0x0
    BSSimpleList_char_ptr* m_pkNext; // +0x8
};

struct BSSimpleList_char_ptr
{
    void* m_item; // +0x0
    void* m_pkNext; // +0x8
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSSimpleList_char_dtor_FileFinder(void*);

void FileFinder_DeleteFileNameList(Object* apFilenameList)
{
    void* pfilename;
    void* value;
    void* result;
    void* result2;
    BSSimpleList_char_ptr* value5;
    Object2* value6;
    void* value7;
    void* result3;
    void* result4;
    void* result5;
    void* value17;
    void* value13;
    void* result6;
    void* result7;
    void* result8;
    if (apFilenameList->m0 != 0)
    {
        void* value11;
        void* value12;
        do
        {
            if (!(apFilenameList->m0->m_pkNext != 0 || apFilenameList->m0->m_item != 0))
            {
                goto L_c4;
            }
            pfilename = apFilenameList->m0->m_item;
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                value = apFilenameList->m0->m_item;
                result = MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                pfilename = value;
            }
            result2 = MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pfilename, 0);
            if (apFilenameList->m0->m_pkNext != 0)
            {
                value5 = apFilenameList->m0->m_pkNext;
                value6 = apFilenameList->m0;
                apFilenameList->m0->m_pkNext = (BSSimpleList_char_ptr*)apFilenameList->m0->m_pkNext->m_pkNext;
                value6->m_item = value5->m_item;
                value7 = value5->m_item;
                value5->m_pkNext = 0;
                result3 = BSSimpleList_char_dtor_FileFinder(value5);
                if (MemoryManager_Instance_uiinitFence != 2)
                {
                    result4 = MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                result5 = MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value5, 0);
                continue;
            }
            value11 = apFilenameList->m0->m_pkNext;
            value12 = apFilenameList->m0;
            apFilenameList->m0->m_item = 0;
        } while (1);
        L_c4: ;
        value17 = apFilenameList->m0;
        if (apFilenameList->m0 != 0)
        {
            value13 = apFilenameList->m0;
            result6 = BSSimpleList_char_dtor_FileFinder(apFilenameList->m0);
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                result7 = MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            result8 = MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value13, 0);
            value17 = value13;
        }
    }
    apFilenameList->m0 = 0;
}
}   // namespace ns_FileFinder_DeleteFileNameList

// @f4 0x141b4f6e0  bssystem/FileFinder.cpp:270
int FileFinder_LookForFile(void* context, const char* path, uint32_t flags, uint32_t limit);

int FileFinder_Exist(void* context, const char* path, char* resolved, uint32_t flags, uint32_t limit)
{
    if (!path || !*path)
        return FileFinder_FILE_LOCATION::NOTFOUND;

    if (limit == 0xFFFFFFFF)
        limit = 0xFFFF;

    const char* start = path;
    if (path[1] == ':') {
        flags |= 5;
    } else if (path[0] == '.' && path[1] == '\\') {
        flags |= 4;
        start = path + 2;
    }

    char pexistFileName[260];
    if (*start == '\\')
        strcpy_s(pexistFileName, sizeof(pexistFileName), start + 1);
    else
        strcpy_s(pexistFileName, sizeof(pexistFileName), start);

    int result = FileFinder_LookForFile(context, pexistFileName, flags, limit);
    if (result == 0) {
        if (resolved)
            *resolved = '\0';
    } else if (resolved) {
        strcpy_s(resolved, 260, pexistFileName);
    }
    return result;
}

// @f4 0x141b4f930  bssystem/FileFinder.cpp:709
namespace ns_FileFinder_GetFileTime {
struct Target;
// A handle written by the query.
struct _FILETIME
{
    void* value;
};

void FileFinder_PlatformGetFileTime(Target* target, _FILETIME* out);

struct Entry
{
    uint8_t unk00[0x6c];
    uint8_t target[4]; // 0x6c
};

struct Object;
Entry* ArchiveManager_GetArchiveForFile(Object* object, int key);

struct Object
{
    void FileFinder_GetFileTime(_FILETIME* out);

    uint8_t target[4]; // 0x00
};

// Clears out, then queries the default entry (0xffff) target (or this object's own) for it.
void Object::FileFinder_GetFileTime(_FILETIME* arFileTime)
{
    *arFileTime = _FILETIME();
    Entry* entry = ArchiveManager_GetArchiveForFile(this, ARCHIVE_TYPE_ALL);
    Target* target = entry ? (Target*)entry->target : (Target*)this->target;
    FileFinder_PlatformGetFileTime(target, arFileTime);
}
}   // namespace ns_FileFinder_GetFileTime

// @f4 0x141b4f980  bssystem/FileFinder.cpp:717
namespace ns_FileFinder_GetFileTime_uint {
struct Target;
// A handle written by the query.
struct _FILETIME
{
    void* value;
};

void FileFinder_PlatformGetFileTime(Target* target, _FILETIME* out);

struct Entry
{
    uint8_t unk00[0x6c];
    uint8_t target[4]; // 0x6c
};

struct Object;
Entry* ArchiveManager_GetArchiveForFile(Object* object, int key);

struct Object
{
    void FileFinder_GetFileTime_uint(_FILETIME* out, int key);

    uint8_t target[4]; // 0x00
};

// Clears out, then queries the entry's target (or this object's own) for it.
void Object::FileFinder_GetFileTime_uint(_FILETIME* arFileTime, int aiArchiveType)
{
    *arFileTime = _FILETIME();
    Entry* parchive = ArchiveManager_GetArchiveForFile(this, aiArchiveType);
    Target* target = parchive ? (Target*)parchive->target : (Target*)this->target;
    FileFinder_PlatformGetFileTime(target, arFileTime);
}
}   // namespace ns_FileFinder_GetFileTime_uint

// @f4 0x141b4f9d0  bssystem/FileFinder.cpp:730
class FileFinder {
public:
    static void CombineFileNames(char* apBase, char* apAddition, char* apOutput);
};

// src: PC_PDB_2019 0x141b4f9d0
void FileFinder::CombineFileNames(char* apBase, char* apAddition, char* apOutput)
{
    char pdirectory[260];
    *apOutput = 0;
    _splitpath_s(apBase, 0, 0, pdirectory, 260, 0, 0, 0, 0);
    size_t ilength = strlen(pdirectory);
    if (pdirectory[ilength - 1] == '\\')
        pdirectory[ilength - 1] = 0;
    if (strncmp(apAddition, "..\\", 3) == 0) {
        do {
            char* p = pdirectory;
            for (size_t i = strlen(pdirectory) - 1; i != 0; i--) {
                if (pdirectory[i] == '\\') {
                    p = pdirectory + i;
                    break;
                }
            }
            if (p) {
                *p = 0;
                apAddition += 3;
            } else {
                pdirectory[0] = 0;
            }
        } while (strncmp(apAddition, "..\\", 3) == 0);
        strcat_s(apOutput, 260, pdirectory);
        strcat_s(apOutput, 260, "\\");
        strcat_s(apOutput, 260, apAddition);
    } else {
        strcpy_s(apOutput, 260, apAddition);
    }
}

// @f4 0x141b4fb50  bssystem/FileFinder.cpp:458
namespace ns_FileFinder_LookForFile {

enum ARCHIVE_TYPE
{
};

class ArchiveManager
{
public:
    static bool FindFile(const char* apFileName, ARCHIVE_TYPE aeArchiveType);
};

extern bool ArchiveManager_bUseArchives;   // unnamed global flag (meaning unknown)
extern bool ArchiveManager_bInvalidateOlderFiles;   // unnamed global flag (meaning unknown)

class FileFinder
{
public:
    enum FILE_LOCATION
    {
        kNotFound = 0,      // guess
        HARDDRIVE = 1,        // guess
        kInArchive = 2      // guess
    };

protected:
    FILE_LOCATION LookForFile(char* apFilePath, unsigned int aiFlags, unsigned int aiArchiveType);
    bool SearchCWD(int aiFlags, int aiArchiveType);
    bool SearchAlternateSubdirectories(int aiFlags, int aiArchiveType);

    BSTArray<const char*, BSTArrayHeapAllocator> PathA;
};

// src: PC_PDB_2019 0x141b4fb50
FileFinder::FILE_LOCATION FileFinder::LookForFile(char* apFilePath, unsigned int aiFlags, unsigned int aiArchiveType)
{
    if (!(aiFlags & 1) && ArchiveManager::FindFile(apFilePath, (ARCHIVE_TYPE)aiArchiveType))
        return kInArchive;

    if (!ArchiveManager_bUseArchives || ArchiveManager_bInvalidateOlderFiles)
        aiFlags = 0;

    if (SearchCWD(aiFlags, aiArchiveType) && _access(apFilePath, 0) != -1)
        return HARDDRIVE;

    if (SearchAlternateSubdirectories(aiFlags, aiArchiveType))
    {
        unsigned int J = PathA.size;
        for (unsigned int I = 0; I < J; ++I)
        {
            const char* pp = static_cast<const char**>(PathA.data)[I];
            if (pp && _strnicmp(apFilePath, pp, strlen(pp)))
            {
                char pname[260];   // a real path buffer (MAX_PATH)
                strcpy_s(pname, sizeof(pname), pp);
                strcat_s(pname, sizeof(pname), apFilePath);
                if (_access(pname, 0) != -1)
                {
                    strcpy_s(apFilePath, sizeof(pname), pname);
                    return HARDDRIVE;
                }
            }
        }
    }
    return kNotFound;
}
}   // namespace ns_FileFinder_LookForFile

// @f4 0x141b4fcb0  bscore/BSTArray.inl:629
namespace ns_BSTArray_char_BSTArrayHeapAllocator_Add_char {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_char_BSTArrayHeapAllocator_Add_char(PointerArray* array, void* aP0)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t iindex = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (iindex != uint32_t(-1))
        new (static_cast<void**>(array->data) + iindex) void*(aP0);
    return iindex;
}
}   // namespace ns_BSTArray_char_BSTArrayHeapAllocator_Add_char

// @f4 0x141b4fd10  bscore/bstarrayalg.h:162
namespace ns_AllocateSufficient_BSFixedString_BSTArrayHeapAllocator {
struct BSFixedString;  // BSFixedString
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSFixedString, BSTArrayHeapAllocator>
struct BSFixedStringArray : BSTArrayHeapAllocator, BSTArrayBase {

};

// Grows the block so that count more items fit.  src: modding community (Buffout 4 PDB)
void AllocateSufficient(BSFixedStringArray& arArray, uint32_t auiNumToAdd)
{
    uint32_t needed = arArray.size + auiNumToAdd;
    if (needed > arArray.capacity) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&arArray);
        BSTArrayBase_SetAllocSize(arArray, allocator, arArray.capacity, needed, 8  /* sizeof(BSFixedString) */);
    }
}
}   // namespace ns_AllocateSufficient_BSFixedString_BSTArrayHeapAllocator

// @f4 0x141b4fd80  bscore/BSTArray.inl:43
namespace ns_BSTArray_char_BSTArrayHeapAllocator_ctor_FileFinder {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_char_BSTArrayHeapAllocator_ctor_FileFinder(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_char_BSTArrayHeapAllocator_ctor_FileFinder

// @f4 0x141b4fda0  bscore/BSSimpleList.inl:40
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_char_dtor_FileFinder(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_char_dtor_FileFinder(node);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}

// @f4 0x141b4fe40  bscore/BSTArray.inl:155
namespace ns_BSTArray_char_BSTArrayHeapAllocator_dtor_FileFinder {
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_char_BSTArrayHeapAllocator_dtor_FileFinder();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CharPtrArray::BSTArray_char_BSTArrayHeapAllocator_dtor_FileFinder()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_char_BSTArrayHeapAllocator_dtor_FileFinder

// @f4 0x141b4fe90
namespace ns_BSSimpleList_char_scalar_deleting_dtor_FileFinder {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSSimpleList_char_dtor_FileFinder(void*, int);

void* BSSimpleList_char_scalar_deleting_dtor_FileFinder(void* apArg1, int apArg2)
{
    BSSimpleList_char_dtor_FileFinder(apArg1, apArg2);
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
}   // namespace ns_BSSimpleList_char_scalar_deleting_dtor_FileFinder

// @f4 0x141b4fef0  bscore/BSTArray.inl:731
namespace ns_BSTArray_char_BSTArrayHeapAllocator_AddUninitialized_FileFinder {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_char_BSTArrayHeapAllocator_AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CharPtrArray::BSTArray_char_BSTArrayHeapAllocator_AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(char*));
}
}   // namespace ns_BSTArray_char_BSTArrayHeapAllocator_AddUninitialized_FileFinder

// @f4 0x141b4ff40  bscore/BSTArray.inl:1188
namespace ns_BSTArray_char_BSTArrayHeapAllocator_Clear_FileFinder {
// BSTArray<T*, BSTArrayHeapAllocator> with a plain-pointer element: the allocator block, a spare word,
// then the element count.  src: modding community (array layout)
struct BSTArrayOfPointerEntries : BSTArrayHeapAllocator, BSTArrayBase {
};

// Empties the array; the elements are plain pointers, so only the block may need freeing.
void BSTArray_char_BSTArrayHeapAllocator_Clear(BSTArrayOfPointerEntries* self, bool abFreeMemory)
{
    if (self->data != nullptr) {
        if (abFreeMemory) {
            self->Deallocate();
        }
        self->size = 0;
    }
}
}   // namespace ns_BSTArray_char_BSTArrayHeapAllocator_Clear_FileFinder

// @f4 0x141b4ffa0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_char_BSTArrayHeapAllocator_MoveItems_FileFinder {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTArray_char_BSTArrayHeapAllocator_MoveItems(CharPtrArray* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    array->MoveItems(array->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(char*));
}
}   // namespace ns_BSTArray_char_BSTArrayHeapAllocator_MoveItems_FileFinder

// @f4 0x141b50000  bscore/BSSimpleList.inl:19
namespace ns_BSSimpleList_char_RemoveAll_FileFinder {

struct BSSimpleList_char_ptr
{
    void* m_item;
    ListNode* m_pkNext;
};

typedef void (*NodeCallback)(ListNode* node, void* context);

void* BSSimpleList_char_scalar_deleting_dtor_FileFinder(ListNode* node, unsigned int flags);  // the node's deleting destructor

// Unlinks every node, handing each to the callback or deleting it, and leaves the list empty.
void BSSimpleList_char_RemoveAll_FileFinder(BSSimpleList_char_ptr* list, NodeCallback apDeallocateFn, void* apArg)
{
    while (list->m_pkNext != NULL)
    {
        ListNode* pkSave = list->m_pkNext->next;
        list->m_pkNext->next = NULL;
        if (apDeallocateFn != NULL)
            apDeallocateFn(list->m_pkNext, apArg);
        else if (list->m_pkNext != NULL)
            BSSimpleList_char_scalar_deleting_dtor_FileFinder(list->m_pkNext, 1);
        list->m_pkNext = pkSave;
    }
    list->m_item = NULL;
}
}   // namespace ns_BSSimpleList_char_RemoveAll_FileFinder

// @f4 0x141b50090  bscore/BSTArray.inl:1146
// Removes count items from index on in an array of pointers without keeping the order: the gap is filled from
// the end of the array.


class Item;

// A BSTArray of item pointers; a private stand-in until include/ has the BSTArray template.
class ItemArray
{
public:
    void BSTArray_char_BSTArrayHeapAllocator_RemoveFast_FileFinder(uint32_t index, uint32_t count);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase items;
};

void ItemArray::BSTArray_char_BSTArrayHeapAllocator_RemoveFast_FileFinder(uint32_t index, uint32_t count)
{
    uint32_t after = items.size - index - count;
    uint32_t moved = after < count ? after : count;
    items.MoveItems(allocator.data, index, items.size - moved, moved, sizeof(Item*));
    items.size -= count;
}

// @f4 0x141b500f0  bscore/BSSimpleList.inl:190
namespace ns_BSSimpleList_char_RemoveHead_FileFinder {
extern "C" void BSSimpleList_char_dtor_FileFinder(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct Node {
    Node* next;
    Node* prev;
};

struct BSSimpleList_char_ptr {
    Node* m_item;
    Node* m_pkNext;
};

extern "C" void BSSimpleList_char_RemoveHead_FileFinder(BSSimpleList_char_ptr* self, void (*apDeallocateFn)(void*, void*), void* apArg)
{
    Node* pkNext = self->m_pkNext;
    if (pkNext != nullptr) {
        self->m_pkNext = pkNext->prev;
        self->m_item = pkNext->next;
        pkNext->prev = nullptr;
        if (apDeallocateFn != nullptr) {
            apDeallocateFn(pkNext, apArg);
            return;
        }
        BSSimpleList_char_dtor_FileFinder(pkNext);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, pkNext, false);
        return;
    }
    self->m_item = nullptr;
}
}   // namespace ns_BSSimpleList_char_RemoveHead_FileFinder

// @f4 0x141b50170  bssystem/FileFinder.h:183
namespace ns_FileFinder_RemovePath {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

struct FileFinder
{
    void** PathA_pBuffer;                // 0x00
    uint32_t PathA_iAllocSize;          // 0x08
    uint32_t pad0C;
    BSTArrayBase base;          // 0x10

    void FileFinder_RemovePath(uint32_t index);
};

// Frees the element's memory and removes it from the array, keeping the order.
void FileFinder::FileFinder_RemovePath(uint32_t aiIndex)
{
    void* memory = PathA_pBuffer[aiIndex];
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    uint32_t size = base.size;
    uint32_t count = 1;
    uint32_t remaining = size - aiIndex - 1;
    if (remaining < count)
        count = remaining;
    base.MoveItems(PathA_pBuffer, aiIndex, size - count, count, sizeof(void*));
    --base.size;
}
}   // namespace ns_FileFinder_RemovePath
