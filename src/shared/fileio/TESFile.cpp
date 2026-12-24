// Functions of shared/fileio/TESFile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <string.h>
#include <stdio.h>
#include <stdarg.h>
#include "BSTArray.h"
#include <windows.h>
#include "BSSimpleList.h"
#include <stdint.h>
#include <new>
#include <stdlib.h>
#include <errno.h>
#include "CHUNK_ID.h"
#include <algorithm>
#include <type_traits>
#include "Setting.h"
#include "BSSpinLock.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x14012d650
namespace ns_TESPageCache_ctor {
// src: reasoned names for the reference count and its owning pointer
struct ReferenceCountedResource {
    long referenceCount;
};

struct ResourceHandle {
    ReferenceCountedResource* resource;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern ResourceHandle* BSTSingletonExplicit_TESPageCache_QinstancePtr_pInstanceS;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initializationState);
ReferenceCountedResource* BSFile_PageCache_ctor(void* storage, uint32_t resourceSize);

// src: reasoned name from the published handle and reference-counted allocation
ResourceHandle* InitializeResourceHandle(ResourceHandle* handle, uint32_t resourceSize) {
    BSTSingletonExplicit_TESPageCache_QinstancePtr_pInstanceS = handle;

    ReferenceCountedResource* resource;
    if (resourceSize != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        void* storage = MemoryManager_Instance_cbuffer.Allocate(0xD0, 0, false);
        resource = storage != nullptr ? BSFile_PageCache_ctor(storage, resourceSize) : nullptr;
    } else {
        resource = nullptr;
    }

    handle->resource = resource;
    if (resource != nullptr) {
        _InterlockedIncrement(&resource->referenceCount);
    }
    return handle;
}
}   // namespace ns_TESPageCache_ctor

// @f4 0x14012d6d0
namespace ns_TESPageCache_dtor {
extern "C" void BSFile_PageCache_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;
extern "C" void* BSTSingletonExplicit_TESPageCache_QinstancePtr_pInstanceS;

struct Cls {
    volatile long refCount;
};

extern "C" void TESPageCache_dtor(Cls** self)
{
    Cls* obj = *self;
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            BSFile_PageCache_dtor(obj);
            if (MemoryManager_Instance_uiinitFence != 2U) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, obj, false);
        }
    }
    BSTSingletonExplicit_TESPageCache_QinstancePtr_pInstanceS = nullptr;
}
}   // namespace ns_TESPageCache_dtor

// @f4 0x14012df80
namespace ns_TESFile_CreateTES {
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
extern "C" __declspec(dllimport) unsigned long __stdcall FormatMessageA(unsigned long flags, const void* source, unsigned long messageId, unsigned long languageId, char* buffer, unsigned long size, va_list* args);
extern "C" __declspec(dllimport) void* __stdcall LocalFree(void* mem);

// Opens a plugin file for writing through a temporary ".tes" file: opens (or
// creates) the target, then makes the temp file and writes into it; on failure
// it drops the temp data and puts the old file back.

extern __declspec(thread) uint32_t etMemContextS;
extern __declspec(thread) bool TESDataHandler_bSaveLoad;

struct ContextSave
{
    explicit ContextSave(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, void* initState);

inline void* AllocateFileStream(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return ((MemoryManager*)MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
}

struct FileStream
{
    virtual ~FileStream();
    virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08();
    virtual void Open(bool write, uint32_t flags);   // +0x48

    uint64_t unk08[8];
    uint32_t unk48;
    bool     isOpen;             // +0x4c
};

FileStream* BSFile_ctor_char(void* mem, const char* path, uint32_t mode, uint32_t bufferSize, bool flag);

struct SaveState
{
    uint8_t unk000[0x100d];
    bool    ready;               // +0x100d
};
extern SaveState* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern void* FileFinder_pFinder;
int  FileFinder_Exist(void* archives, const char* path, void* a, void* b, int c);
int  BSSystemFile_DeleteFileA(const char* path);

void BSCoreMessage_Command(const char* text, void* a, void* b, void* c);

inline void MakeTempName(char* out, const char* dir, char* name)
{
    strcpy_s(out, 0x104, dir);
    char* dot = strchr(name, '.');
    if (dot)
    {
        *dot = 0;
        strcat_s(out, 0x104, name);
        strcat_s(out, 0x104, ".tes");
        *dot = '.';
    }
    else
    {
        strcat_s(out, 0x104, name);
        strcat_s(out, 0x104, ".tes");
    }
}

class PluginFile
{
public:
    bool TESFile_OpenTES_char(const char* name, const char* folder, uint32_t mode, bool force);
    bool TESFile_CreateTES(const char* name, char* folder, uint32_t mode);
    void TESFile_EndGroup();
    void TESFile_CloseGroup();

    uint32_t    error;           // +0x00
    uint32_t    unk04;
    uint64_t    unk08[8];
    FileStream* original;        // +0x48
    FileStream* stream;          // +0x50
    uint64_t    unk58[3];
    char        folderName[0x104];   // +0x70
    char        fileName[0x104];     // +0x174
    uint8_t     unk278[0x2f0 - 0x278];
    void*       pending;         // +0x2f0
    uint8_t     unk2f8[0x328 - 0x2f8];
    float       version;         // +0x328
    uint8_t     unk32c[0x398 - 0x32c];
    void*       extra;           // +0x398
    uint32_t    extraCount;      // +0x3a0
};

bool PluginFile::TESFile_CreateTES(const char* name, char* folder, uint32_t mode)
{
    ContextSave context(9);
    char path[0x104];
    while (!TESFile_OpenTES_char(name, folder, mode, true))
    {
        if (error == 2)
        {
            strcpy_s(path, 0x104, name);
            strcat_s(path, 0x104, folder);
            void* mem = AllocateFileStream(0x1b0);
            stream = mem ? BSFile_ctor_char(mem, path, 1, 0x2800, false) : 0;
            if (stream)
                stream->Open(false, 0);
            if (stream && stream->isOpen)
            {
                error = 0;
                break;
            }
            char* message;
            FormatMessageA(0x1300, 0, GetLastError(), 0x400, (char*)&message, 0, 0);
            LocalFree(message);
            error = 0xd;
        }
    }

    original = stream;
    stream = 0;
    MakeTempName(path, name, folder);
    if (!stream)
    {
        bool removed = true;
        if (FileFinder_pFinder && FileFinder_Exist(FileFinder_pFinder, path, 0, 0, -1))
            removed = BSSystemFile_DeleteFileA(path) == 0;
        if (!removed)
        {
            error = 0xd;
        }
        else
        {
            void* mem = AllocateFileStream(0x1b0);
            stream = mem ? BSFile_ctor_char(mem, path, 1, 0x2800, false) : 0;
            stream->Open(true, 0);
            if (!stream->isOpen)
            {
                error = 0xd;
                if (stream)
                    delete stream;
                stream = 0;
            }
            else
                error = 0;
        }
    }

    if (error == 0xd)
    {
        if (!BSTSingletonSDMBase_pinstanceS_TESDataHandler || BSTSingletonSDMBase_pinstanceS_TESDataHandler->ready)
        {
            ContextSave inner(9);
            while (pending)
            {
                if (TESDataHandler_bSaveLoad)
                    TESFile_EndGroup();
                else
                    TESFile_CloseGroup();
            }
            if (stream)
            {
                delete stream;
                stream = 0;
            }
            if (extra)
            {
                extra = 0;
                extraCount = 0;
            }
            if (original)
            {
                char oldPath[0x104];
                strcpy_s(oldPath, 0x104, fileName);
                strcat_s(oldPath, 0x104, folderName);
                char tempPath[0x104];
                strcpy_s(tempPath, 0x104, fileName);
                char* dot = strchr(folderName, '.');
                if (dot)
                {
                    *dot = 0;
                    strcat_s(tempPath, 0x104, folderName);
                    strcat_s(tempPath, 0x104, ".tes");
                    *dot = '.';
                }
                else
                {
                    strcat_s(tempPath, 0x104, folderName);
                    strcat_s(tempPath, 0x104, ".tes");
                }
                if (original)
                    delete original;
                original = 0;
                if (BSSystemFile_DeleteFileA(oldPath) != 0 || rename(tempPath, oldPath) != 0)
                {
                    error = 9;
                    BSCoreMessage_Command("ShowNext", 0, 0, 0);
                }
            }
            inner.Restore();
        }
        context.Restore();
        return false;
    }

    version = 1.0f;
    error = 0;
    context.Restore();
    return true;
}
}   // namespace ns_TESFile_CreateTES

// @f4 0x14012e470
namespace ns_TESFile_OpenTES {
struct Object;

struct Member70_Object
{
	char data[0x104];
};

struct Member174_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x70];
	Member70_Object k70;
	Member174_Object k174;
};

void TESFile_OpenTES_char(Object*, void*, void*, unsigned int, unsigned char);

void TESFile_OpenTES(Object* apThis, unsigned int auiArg1, unsigned char auiArg2)
{
	TESFile_OpenTES_char(apThis, &apThis->k174, &apThis->k70, (unsigned int)auiArg1, (unsigned char)((unsigned char)auiArg2));
}
}   // namespace ns_TESFile_OpenTES

// @f4 0x14012ed60
namespace ns_TESFile_IsOpen {
struct Object
{
    uint8_t unknown000[0x50];
    uint64_t unknown050;
};

bool TESFile_IsOpen(Object* object)
{
    return object->unknown050 != 0;
}
}   // namespace ns_TESFile_IsOpen

// @f4 0x14012f470
namespace ns_TESFile_GetTempOffsetForCell {
struct Entry {
    uint32_t key;
    uint32_t value;
    uint32_t unk08;
};

struct Table {
    Entry* data;
    uint64_t unk08;
    uint32_t size;
};

struct Holder {
    uint8_t unk00[0x3B8];
    Table* table;
};

struct Query {
    uint8_t unk00[0x14];
    uint32_t key;
};

extern "C" uint32_t TESFile_GetTempOffsetForCell(Holder* self, Query* query)
{
    Table* table = self->table;
    uint32_t result = 0;
    uint32_t count = table->size;
    uint32_t i = 0;
    do {
        if (i >= count) {
            break;
        }
        Entry* entry = &table->data[i];
        if (entry->key == query->key) {
            result = entry->value;
        }
        ++i;
    } while (result == 0);
    return result;
}
}   // namespace ns_TESFile_GetTempOffsetForCell

// @f4 0x14012f4d0
namespace ns_TESFile_GetInteriorOffsetForCell {
struct Entry {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct Table {
    Entry* data;
    uint64_t unk08;
    uint32_t count;
};

struct Cls {
    uint8_t unk00[0x3b8];
    Table* table;
};

struct Arg {
    uint8_t unk00[0x14];
    uint32_t key;
};

extern "C" uint32_t TESFile_GetInteriorOffsetForCell(Cls* self, Arg* arg)
{
    Table* table = self->table;
    uint32_t r8d = 0;
    uint32_t r10d = table->count;
    uint32_t ecx = r8d;
    do {
        if (ecx >= r10d) {
            break;
        }
        Entry* r9 = &table->data[ecx];
        if (r9->unk00 == arg->key) {
            r8d = r9->unk08;
        }
        ++ecx;
    } while (r8d == 0);
    return r8d;
}
}   // namespace ns_TESFile_GetInteriorOffsetForCell

// @f4 0x14012f530
namespace ns_TESFile_SetTempOffsetForCell {
// One cell's temporary offset inside the cell-offset table.  src: PC_PDB_2019
struct InteriorCellOffsetDataStruct
{
    uint32_t formID;      // 0x00  form the offset belongs to
    uint32_t uiOffset;    // 0x04  temporary file offset of that form
    uint32_t uiUnk08;     // 0x08  cleared when an entry is added
};

// The engine's dynamic array: allocator state first, then the element count.  src: reasoned (BSTArray.h layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

class TESForm
{
public:
    unsigned char unk000[0x14];
    uint32_t formID;      // 0x14
};

class TESObjectCELL : public TESForm
{
};

class TESFile
{
public:
    // src: PC_PDB_2019 0x14012f530
    void SetTempOffsetForCell(TESObjectCELL* apCell, unsigned int auiOffset);

private:
    unsigned char unk000[0x3b8];
    BSTArray<InteriorCellOffsetDataStruct, BSTArrayHeapAllocator>* pInteriorCellOffsetData;    // 0x3b8
};

// Records auiOffset as the temporary file offset of apCell: an existing entry for the cell is
// updated in place, otherwise a zeroed entry is appended to the cell-offset table.
void TESFile::SetTempOffsetForCell(TESObjectCELL* apCell, unsigned int auiOffset)
{
    bool bFound = false;
    uint32_t uiCount = pInteriorCellOffsetData->size;

    for (uint32_t i = 0; !bFound && i < uiCount; i++)
    {
        if (((InteriorCellOffsetDataStruct*)pInteriorCellOffsetData->data)[i].formID == apCell->formID)
        {
            bFound = true;
            ((InteriorCellOffsetDataStruct*)pInteriorCellOffsetData->data)[i].uiOffset = auiOffset;
        }
    }

    if (!bFound)
    {
        uint32_t uiFormID = apCell->formID;
        uint32_t uiCap = pInteriorCellOffsetData->capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(pInteriorCellOffsetData);
        BSTArray<InteriorCellOffsetDataStruct, BSTArrayHeapAllocator>* pArray = pInteriorCellOffsetData;

        uint32_t uiIndex = pArray->AddUninitialized(functor, uiCap, sizeof(InteriorCellOffsetDataStruct));
        if (uiIndex != 0xFFFFFFFFu)
        {
            InteriorCellOffsetDataStruct* pItem = (InteriorCellOffsetDataStruct*)pArray->data + uiIndex;
            if (pItem)
            {
                pItem->formID = uiFormID;
                pItem->uiOffset = auiOffset;
                pItem->uiUnk08 = 0;
            }
        }
    }
}
}   // namespace ns_TESFile_SetTempOffsetForCell

// @f4 0x14012f600
namespace ns_TESFile_SetInteriorOffsetForCell {
// addr: 0x14012f600
// src: PC_PDB_2019 0x14012f600
// src: reasoned from disassembly

struct TESObjectCELL {
    char pad0[0x14];
    unsigned int iFormID;  // +0x14
};

struct InteriorCellOffsetDataStruct {
    unsigned int uiFormID;  // +0x00
    unsigned int uiUnused;  // +0x04
    unsigned int uiOffset;  // +0x08
};

struct InteriorCellOffsetArray : public BSTArrayHeapAllocator {
    BSTArrayBase base;  // +0x10
};

class TESFile {
public:
    void TESFile_SetInteriorOffsetForCell(TESObjectCELL* apCell, unsigned int auiOffset);

    char pad0[0x3b8];
    InteriorCellOffsetArray* pInteriorCellOffsetData;  // +0x3b8
};

void TESFile::TESFile_SetInteriorOffsetForCell(TESObjectCELL* apCell, unsigned int auiOffset)
{
    bool bFound = false;
    unsigned int uiCount = pInteriorCellOffsetData->base.size;
    for (unsigned int i = 0; !bFound && i < uiCount; ++i) {
        InteriorCellOffsetDataStruct& kData = static_cast<InteriorCellOffsetDataStruct*>(pInteriorCellOffsetData->data)[i];
        if (kData.uiFormID == apCell->iFormID) {
            bFound = true;
            kData.uiOffset = auiOffset;
        }
    }
    if (!bFound) {
        InteriorCellOffsetDataStruct kEntry;
        kEntry.uiFormID = apCell->iFormID;
        kEntry.uiUnused = 0;
        kEntry.uiOffset = auiOffset;
        InteriorCellOffsetArray* pArray = pInteriorCellOffsetData;
        uint32_t uiCapacity = pArray->capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kFunctor(pArray);
        uint32_t uiIndex = pArray->base.AddUninitialized(kFunctor, uiCapacity, sizeof(InteriorCellOffsetDataStruct));
        if (uiIndex != 0xFFFFFFFF) {
            InteriorCellOffsetDataStruct* pSlot = static_cast<InteriorCellOffsetDataStruct*>(pArray->data) + uiIndex;
            if (pSlot)
                *pSlot = kEntry;
        }
    }
}
}   // namespace ns_TESFile_SetInteriorOffsetForCell

// @f4 0x14012f6f0
namespace ns_TESFile_GetCreateTime {
struct FileTimeHolder
{
    uint8_t unknown000[0x318];
    FILETIME fileTime;
};

void TESFile_GetCreateTime(FileTimeHolder* object, SYSTEMTIME* systemTime)
{
    FILETIME localTime;
    FileTimeToLocalFileTime(&object->fileTime, &localTime);
    FileTimeToSystemTime(&localTime, systemTime);
}
}   // namespace ns_TESFile_GetCreateTime

// @f4 0x14012f730
namespace ns_TESFile_GetLastWriteTime {
struct FileTimeHolder
{
    uint8_t unknown000[0x310];
    FILETIME fileTime;
};

void TESFile_GetLastWriteTime(FileTimeHolder* object, SYSTEMTIME* systemTime)
{
    FILETIME localTime;
    FileTimeToLocalFileTime(&object->fileTime, &localTime);
    FileTimeToSystemTime(&localTime, systemTime);
}
}   // namespace ns_TESFile_GetLastWriteTime

// @f4 0x14012f770
namespace ns_TESFile_MastersChecked {
struct Node {
    char pad[0x334];
    unsigned int flags;
    bool Flag2() const { return (flags >> 2) & 1; }
};

struct Owner {
    char pad[0x358];
    unsigned int count;
    unsigned int pad2;
    Node** items;
    bool TESFile_GenIndexTable(void* a, int b);
    bool TESFile_MastersChecked(void* a);
};

bool Owner::TESFile_MastersChecked(void* a)
{
    if (!TESFile_GenIndexTable(a, 0))
        return false;
    if (!items)
        return false;
    bool result = true;
    for (long long i = 0; i < (long long)count; i++) {
        Node* n = items[i];
        if (!n || !n->Flag2())
            result = false;
    }
    return result;
}
}   // namespace ns_TESFile_MastersChecked

// @f4 0x14012f980
namespace ns_TESFile_GetIndexFile {
struct Node {
    uint8_t unk000[0x358];
    uint32_t childCount;
    uint32_t unk35C;
    Node** children;
};

// Index 0 is the node itself, 1..childCount its children; anything else gives nothing.
Node* TESFile_GetIndexFile(Node* node, uint32_t index)
{
    if (index > node->childCount)
        return nullptr;
    if (index == 0)
        return node;
    Node** children = node->children;
    if (!children)
        return nullptr;
    return children[index - 1];
}
}   // namespace ns_TESFile_GetIndexFile

// @f4 0x14012f9b0
namespace ns_TESFile_GetIndexName {
struct ReferenceListNode {
  void *value;
  ReferenceListNode *next;
};

// src: reasoned lookup in a list whose first node is embedded in its owner.
void *GetEmbeddedReferenceListValue(const void *owner, uint32_t index) {
  const ReferenceListNode *node = reinterpret_cast<const ReferenceListNode *>(
      static_cast<const uint8_t *>(owner) + 0x338);
  if (!node->value)
    return 0;
  for (uint32_t position = 1; position < index; ++position) {
    node = node->next;
    if (!node)
      return 0;
  }
  return node->value;
}
}   // namespace ns_TESFile_GetIndexName

// @f4 0x14012f9f0
namespace ns_TESFile_GetIndexCount {
uint32_t TESFile_GetIndexCount(const void* record)
{
    const char* data = static_cast<const char*>(record);
    return *reinterpret_cast<const uint32_t*>(data + 0x358);
}
}   // namespace ns_TESFile_GetIndexCount

// @f4 0x14012fa00
namespace ns_TESFile_GetFileIndex {
struct TableObj {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8, ue0, ue8, uf0, uf8;
    uint64_t u100, u108, u110, u118, u120, u128, u130, u138;
    uint64_t u140, u148, u150, u158, u160, u168, u170, u178;
    uint64_t u180, u188, u190, u198, u1a0, u1a8, u1b0, u1b8;
    uint64_t u1c0, u1c8, u1d0, u1d8, u1e0, u1e8, u1f0, u1f8;
    uint64_t u200, u208, u210, u218, u220, u228, u230, u238;
    uint64_t u240, u248, u250, u258, u260, u268, u270, u278;
    uint64_t u280, u288, u290, u298, u2a0, u2a8, u2b0, u2b8;
    uint64_t u2c0, u2c8, u2d0, u2d8, u2e0, u2e8, u2f0, u2f8;
    uint64_t u300, u308, u310, u318, u320, u328, u330, u338;
    uint64_t u340, u348, u350;
    uint32_t count;
    uint32_t pad35c;
    const void** items;

    uint32_t TESFile_GetFileIndex(const void* target);
};

uint32_t TableObj::TESFile_GetFileIndex(const void* target) {
    const void** arr = items;
    uint32_t n = count;
    uint32_t i = 0;
    if (!arr) {
        return i;
    }
    for (; i < n; ++i) {
        if (arr[i] == target) {
            return i + 1;
        }
    }
    return 0;
}
}   // namespace ns_TESFile_GetFileIndex

// @f4 0x14012fa40
namespace ns_TESFile_ClearMasters {
extern "C" void TESFile_ClearMasterLists(void* self);
// src: PC_PDB_2019 0x14012fa40
void TESFile_ClearMasters(void* self) { TESFile_ClearMasterLists(self); }
}   // namespace ns_TESFile_ClearMasters

// @f4 0x1401301c0
namespace ns_TESFile_DependsOnMaster {
struct Node
{
    const char* name;
    Node* next;
};

struct Owner
{
    char pad[0x338];
    Node head;   // 0x338

    bool TESFile_DependsOnMaster(const char* str);
};

bool Owner::TESFile_DependsOnMaster(const char* str)
{
    Node* node = &head;
    if (node)
    {
        for (;;)
        {
            if (!node->next && !node->name)
                return false;
            if (_stricmp(node->name, str) == 0)
                return true;
            node = node->next;
            if (!node)
                return false;
        }
    }
    return false;
}
}   // namespace ns_TESFile_DependsOnMaster

// @f4 0x140130230
namespace ns_TESFile_MastersChanged {
int BSsprintf(char* buffer, size_t size, const char* format, ...);

class TESFile {
public:
    unsigned char pad00[0x338];
    BSSimpleList<char*> listMasters;
    BSSimpleList<ULARGE_INTEGER*> listMastersData;
    unsigned char pad358[0x68];

    bool MastersChanged();
};

// src: PC_PDB_2019 0x140130230
bool TESFile::MastersChanged()
{
    bool changed = false;
    auto name = &listMasters;
    auto data = &listMastersData;
    while (name && name->m_item && data && data->m_item) {
        char message[MAX_PATH];
        WIN32_FIND_DATAA fdata;
        BSsprintf(message, sizeof(message), "%s", name->m_item);
        const ULARGE_INTEGER* saved = data->m_item;
        HANDLE handle = FindFirstFileA(message, &fdata);
        if (handle != INVALID_HANDLE_VALUE) {
            FindClose(handle);
            if (fdata.nFileSizeLow != saved->LowPart || fdata.nFileSizeHigh != saved->HighPart)
                changed = true;
        } else if (saved->LowPart || saved->HighPart) {
            changed = true;
        }
        name = name->m_pkNext;
        data = data->m_pkNext;
    }
    return changed;
}
}   // namespace ns_TESFile_MastersChanged

// @f4 0x140130310
namespace ns_TESFile_CheckMastersPresent {
class TESDataHandler;
class TESFile;

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
TESFile* TESDataHandler_GetListFile(TESDataHandler* dataHandler, const char* fileName);

// src: reasoned name for a link in the list of master filenames
struct MasterFileEntry {
    const char* fileName;
    MasterFileEntry* next;
};

// src: modding community
class TESFile {
public:
    bool HasAllMasters() const;

private:
    // File state preceding the paths.
    uint64_t : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64;
    char fileName[260];
    char directory[260];

    // File state between the paths and the record flags.
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint32_t flags;
    uint32_t : 32;
    MasterFileEntry masters;
};

// src: reasoned name for checking that each listed master can be found
bool TESFile::HasAllMasters() const
{
    const MasterFileEntry* entry = &masters;
    if (entry) {
        do {
            if (!entry->next && !entry->fileName) {
                break;
            }
            if (!TESDataHandler_GetListFile(BSTSingletonSDMBase_pinstanceS_TESDataHandler, entry->fileName)) {
                return false;
            }
            entry = entry->next;
        } while (entry);
        return true;
    }

    return true;
}
}   // namespace ns_TESFile_CheckMastersPresent

// @f4 0x140130380
namespace ns_TESFile_SetDependenciesChecked {
// src: PC_PDB_2019 0x140130380
// Shared/FileIO/TESFile.cpp
// Marks the file and its masters as having their dependencies checked.

enum TES_RETURN_CODE
{
    TES_RETURN_CODE_OK = 0
};

class TESFile;

class TESDataHandler
{
public:
    unsigned char aucUnknown0000[0xFB0]; // +0x0000
    BSSimpleList<TESFile*> listFiles;    // +0x0FB0
};

// The data handler's singleton.
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
// File version at or below which the master dependencies are walked.
extern const float real_3f800000;

class TESFile
{
public:
    // +0x0000
    unsigned char aucUnknown0000[0x328];
    float fileVersion;           // +0x0328
    unsigned int unk032C;        // +0x032C
    unsigned int unk0330;        // +0x0330
    unsigned int m_Flags;        // +0x0334
    BSSimpleList<char*> listMasters;                    // +0x0338
    BSSimpleList<unsigned long long*> listMastersData;  // +0x0348
    unsigned int iMasterCount;                          // +0x0358
    unsigned int unk035C;                               // +0x035C
    TESFile** m_pMasterPtrs;                            // +0x0360

    bool GetChecked() const { return ((m_Flags >> 2) & 1) != 0; }

    TES_RETURN_CODE LoadTESInfo(TESFile* apParent);
    bool GenIndexTable(BSSimpleList<TESFile*>* apList, bool abFlag);

    TESFile* GetIndexFile(unsigned int auiIndex)
    {
        if (auiIndex > iMasterCount)
            return nullptr;
        if (auiIndex == 0)
            return this;
        if (!m_pMasterPtrs)
            return nullptr;
        return m_pMasterPtrs[auiIndex - 1];
    }

    bool SetDependenciesChecked();
};

bool TESFile::SetDependenciesChecked()
{
    bool bResult = true;
    LoadTESInfo(nullptr);
    GenIndexTable(&BSTSingletonSDMBase_pinstanceS_TESDataHandler->listFiles, bResult);

    float fVersion = real_3f800000;
    if (fileVersion <= fVersion)
    {
        unsigned int uiIndex = 0;
        unsigned int uiCount = iMasterCount;
        while (uiIndex < uiCount && bResult)
        {
            ++uiIndex;
            TESFile* pMaster = GetIndexFile(uiIndex);
            bResult = false;
            if (pMaster && pMaster->fileVersion <= fVersion)
            {
                if (!pMaster->GetChecked())
                {
                    pMaster->m_Flags |= 4;
                    bResult = pMaster->SetDependenciesChecked();
                }
                else
                {
                    bResult = true;
                    continue;
                }
            }

            if (!bResult)
            {
                BSSimpleList<char*>* pMasterName = &listMasters;
                if (pMasterName->m_item)
                {
                    for (unsigned int j = 1; j < uiIndex; ++j)
                    {
                        pMasterName = pMasterName->m_pkNext;
                        if (!pMasterName)
                            break;
                    }
                }
            }
        }
    }
    else
    {
        m_Flags &= 0xFFFFFFF3;
    }

    return bResult;
}
}   // namespace ns_TESFile_SetDependenciesChecked

// @f4 0x1401304d0
namespace ns_TESFile_GetCompileIndex {
// movzx eax, byte ptr [rcx + 0x370]. // src: reasoned name

unsigned char TESFile_GetCompileIndex(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x370);
}
}   // namespace ns_TESFile_GetCompileIndex

// @f4 0x1401304e0
namespace ns_TESFile_SetCompileIndex {
extern uint64_t BSTSingletonExplicit_TESPageCache_QinstancePtr_pInstanceS;
extern void BSFile_SetPageCache(uint64_t, uint64_t, uint64_t);

void TESFile_SetCompileIndex(uint64_t argument1,uint8_t argument2)
{
  *(uint32_t *)(argument1 + 0x330) = *(uint32_t *)(argument1 + 0x330) % 0x1000000u;
  *(uint8_t *)(argument1 + 0x370) = argument2;
  *(uint32_t *)(argument1 + 0x330) = *(uint32_t *)(argument1 + 0x330) | (uint32_t)argument2 << 0x18;
  if (((*(uint64_t *)(argument1 + 0x50) == 0) || (BSTSingletonExplicit_TESPageCache_QinstancePtr_pInstanceS == 0)) || (argument2 == 0xfe)) {
    return;
  }
  BSFile_SetPageCache((uint64_t)(*(uint64_t *)(argument1 + 0x50)), (uint64_t)(BSTSingletonExplicit_TESPageCache_QinstancePtr_pInstanceS), (uint64_t)(argument2));
  return;
}
}   // namespace ns_TESFile_SetCompileIndex

// @f4 0x140130530
namespace ns_TESFile_ClearCompileIndex {
struct Object
{
    void TESFile_ClearCompileIndex();

    uint8_t unk00[0x370];
    uint8_t value; // 0x370
};

// Sets the field at 0x370 to 0xff.
void Object::TESFile_ClearCompileIndex()
{
    value = 0xff;
}
}   // namespace ns_TESFile_ClearCompileIndex

// @f4 0x140130540
namespace ns_TESFile_IsCompiledFile {
bool TESFile_IsCompiledFile(const void* self)
{
    return *reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0x370) != 0xffu;
}
}   // namespace ns_TESFile_IsCompiledFile

// @f4 0x140130560
namespace ns_TESFile_CheckValidIDForSmallFile {
// True when none of bits 12 to 23 of the value is set.
bool TESFile_CheckValidIDForSmallFile(unsigned int a_value)
{
	return (a_value & 0xFFF000) == 0;
}
}   // namespace ns_TESFile_CheckValidIDForSmallFile

// @f4 0x1401306c0
namespace ns_TESFile_StartGroup {
extern "C" void TESFile_OpenGroup(void* self, void* a);
extern "C" void TESFile_EasyWrite(void* self, void* a, uint32_t b);
extern "C" uint32_t NiFile_ms_iSeekEnd;

struct Cls {
    uint8_t unk00[0x50];
    void* unk50;
    uint8_t unk58[0x2f0 - 0x58];
    void* unk2f0;
    uint8_t unk2f8[0x32c - 0x2f8];
    uint32_t unk32c;
};

extern "C" void TESFile_StartGroup(Cls* self, void* a)
{
    if (a == nullptr) {
        return;
    }
    TESFile_OpenGroup(self, a);
    void* p = self->unk50;
    if (p == nullptr) {
        return;
    }
    void** vtbl = *reinterpret_cast<void***>(p);
    void* rdi = self->unk2f0;
    reinterpret_cast<void(*)(void*, void*, uint32_t)>(vtbl[7])(p, nullptr, NiFile_ms_iSeekEnd);
    void* q = self->unk50;
    int32_t c = *reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(q) + 0x60);
    uint64_t rax;
    if (c != -1) {
        rax = static_cast<uint64_t>(static_cast<int64_t>(c));
    } else {
        rax = *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(q) + 0x180);
    }
    rax = static_cast<uint32_t>(rax);
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(rdi) + 0x18) = rax;
    TESFile_EasyWrite(self, rdi, 0x18);
    ++self->unk32c;
}
}   // namespace ns_TESFile_StartGroup

// @f4 0x140130740
namespace ns_TESFile_EndGroup {
extern uint32_t NiFile_ms_iSeekEnd;
extern uint32_t NiFile_ms_iSeekSet;

struct Stream
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Seek(uint64_t offset, uint32_t whence);
    uint8_t unk08[0x58];
    int32_t index;
    uint8_t unk64[0x11c];
    int64_t endPos;
};

struct Record
{
    uint8_t unk00[4];
    int32_t length;
    uint8_t unk08[0x10];
    uint64_t offset;
};

struct Loader
{
    uint8_t unk00[0x50];
    Stream* stream;
    uint8_t unk58[0x298];
    Record* record;
};

void TESFile_EasyWrite(Loader* loader, Record* record, uint32_t size);
void TESFile_CloseGroup(Loader* loader);

void TESFile_EndGroup(Loader* loader)
{
    Record* record = loader->record;
    if (record)
    {
        if (loader->stream)
        {
            loader->stream->Seek(0, NiFile_ms_iSeekEnd);
            int64_t position = loader->stream->index != -1 ? loader->stream->index : loader->stream->endPos;
            record->length = (int32_t)position - (int32_t)record->offset;
            loader->stream->Seek(record->offset, NiFile_ms_iSeekSet);
            TESFile_EasyWrite(loader, record, 0x18);
        }
        TESFile_CloseGroup(loader);
    }
}
}   // namespace ns_TESFile_EndGroup

// @f4 0x1401307d0
namespace ns_TESFile_OpenGroup {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

inline void* LocalAllocate(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
}

struct EntryData
{
    uint64_t a;
    uint64_t b;
    uint64_t c;
};

struct Entry
{
    EntryData data;
    uint64_t pad18;
};

struct EntryLink
{
    EntryLink(Entry* e) throw() : entry(e), next(0) {}

    Entry* entry;
    EntryLink* next;
};

struct Owner
{
    uint8_t pad000[0x2f0];
    Entry* current;           // 0x2f0
    EntryLink* previous;      // 0x2f8
};

void TESFile_OpenGroup(Owner* owner, const EntryData* data)
{
    ScopedMemoryContext scope(0x61);
    if (data)
    {
        Entry* entry = (Entry*)LocalAllocate(sizeof(Entry));
        if (entry)
        {
            if (owner->current)
            {
                void* memory = LocalAllocate(sizeof(EntryLink));
                EntryLink* link = memory ? new (memory) EntryLink(owner->current) : 0;
                link->next = owner->previous;
                owner->previous = link;
                owner->current = entry;
            }
            else
            {
                owner->current = entry;
            }
        }
        entry->data = *data;
    }
}
}   // namespace ns_TESFile_OpenGroup

// @f4 0x140130910
namespace ns_TESFile_CloseGroup {
struct ListNode
{
    void* value;
    ListNode* next;
};

struct ListOwner
{
    unsigned char ownerState[0x2f0];
    ListNode head;
};

struct MemoryManager;

extern __declspec(thread) int32_t etMemContextS;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSSimpleList_FORM_GROUP_RemoveAll(ListNode* node, void (*cleanup)(ListNode*, void*), void* context);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

inline void ReleaseAllocation(void* allocation)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, allocation, false);
}

struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t current)
    {
        previous = etMemContextS;
        etMemContextS = current;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

void TESFile_CloseGroup(ListOwner* owner)
{
    AllocationContext scope;
    scope.Enter(0x61);

    void* removed = owner->head.value;
    if (removed)
    {
        ListNode* next = owner->head.next;
        if (next)
        {
            owner->head.next = next->next;
            owner->head.value = next->value;
            next->next = 0;
            BSSimpleList_FORM_GROUP_RemoveAll(next, 0, 0);
            ReleaseAllocation(next);
        }
        else
        {
            owner->head.value = 0;
        }
        ReleaseAllocation(removed);
    }

    scope.Leave();
}
}   // namespace ns_TESFile_CloseGroup

// @f4 0x140130a20
namespace ns_TESFile_FindForm {
// Reference: saved FO3 grouped-file search (read-only); target fields, slots, constants and group-exit behavior.
struct File;
struct Record {unsigned int type,offset,field8,formID,field10,field14;};
struct TypeDesc {unsigned int formID,field4;void* field8;void* field10;};extern const TypeDesc formEnumString_0_iFormString[];extern unsigned int formEnumString_1_iFormString,formEnumString_2_iFormString;
struct Form {
virtual void slot0();
virtual void slot1();
virtual void slot2();
virtual void slot3();
virtual void slot4();
virtual void slot5();
virtual void slot6();
virtual void slot7();
virtual void slot8();
virtual void slot9();
virtual void slot10();
virtual void slot11();
virtual void slot12();
virtual void slot13();
virtual void slot14();
virtual bool CheckFile(File*);
virtual void slot16();
virtual void slot17();
virtual void slot18();
virtual void slot19();
virtual void slot20();
virtual void slot21();
virtual void slot22();
virtual void slot23();
virtual void slot24();
virtual int GetType();
virtual void slot26();
virtual void slot27();
virtual void slot28();
virtual void slot29();
virtual void slot30();
virtual void slot31();
virtual void slot32();
virtual void slot33();
virtual void slot34();
virtual void slot35();
virtual void slot36();
virtual void slot37();
virtual void slot38();
virtual void slot39();
virtual void slot40();
virtual void slot41();
virtual void slot42();
virtual void slot43();
virtual void slot44();
virtual void slot45();
virtual void slot46();
virtual void slot47();
virtual void slot48();
virtual void slot49();
virtual void slot50();
virtual void slot51();
virtual void slot52();
virtual void slot53();
virtual void slot54();
virtual bool CheckGroup(Record*,bool,bool);
unsigned int field8,fieldc,field10,formID;};
struct Thread {
unsigned int field0;
unsigned int field4;
unsigned int field8;
unsigned int fieldc;
unsigned int field10;
unsigned int field14;
unsigned int field18;
unsigned int field1c;
unsigned int field20;
unsigned int field24;
unsigned int field28;
unsigned int field2c;
unsigned int field30;
unsigned int field34;
unsigned int field38;
unsigned int field3c;
unsigned int field40;
unsigned int field44;
unsigned int field48;
bool active;};
struct File {
unsigned int field0;
unsigned int field4;
unsigned int field8;
unsigned int fieldc;
unsigned int field10;
unsigned int field14;
unsigned int field18;
unsigned int field1c;
unsigned int field20;
unsigned int field24;
unsigned int field28;
unsigned int field2c;
unsigned int field30;
unsigned int field34;
unsigned int field38;
unsigned int field3c;
unsigned int field40;
unsigned int field44;
unsigned int field48;
unsigned int field4c;
Thread* thread;
unsigned int field58;
unsigned int field5c;
unsigned int field60;
unsigned int field64;
unsigned int field68;
unsigned int field6c;
unsigned int field70;
unsigned int field74;
unsigned int field78;
unsigned int field7c;
unsigned int field80;
unsigned int field84;
unsigned int field88;
unsigned int field8c;
unsigned int field90;
unsigned int field94;
unsigned int field98;
unsigned int field9c;
unsigned int fielda0;
unsigned int fielda4;
unsigned int fielda8;
unsigned int fieldac;
unsigned int fieldb0;
unsigned int fieldb4;
unsigned int fieldb8;
unsigned int fieldbc;
unsigned int fieldc0;
unsigned int fieldc4;
unsigned int fieldc8;
unsigned int fieldcc;
unsigned int fieldd0;
unsigned int fieldd4;
unsigned int fieldd8;
unsigned int fielddc;
unsigned int fielde0;
unsigned int fielde4;
unsigned int fielde8;
unsigned int fieldec;
unsigned int fieldf0;
unsigned int fieldf4;
unsigned int fieldf8;
unsigned int fieldfc;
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
unsigned int field1cc;
unsigned int field1d0;
unsigned int field1d4;
unsigned int field1d8;
unsigned int field1dc;
unsigned int field1e0;
unsigned int field1e4;
unsigned int field1e8;
unsigned int field1ec;
unsigned int field1f0;
unsigned int field1f4;
unsigned int field1f8;
unsigned int field1fc;
unsigned int field200;
unsigned int field204;
unsigned int field208;
unsigned int field20c;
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
unsigned int field238;
unsigned int field23c;
unsigned int field240;
unsigned int field244;
unsigned int field248;
unsigned int field24c;
unsigned int field250;
unsigned int field254;
unsigned int field258;
unsigned int field25c;
unsigned int field260;
unsigned int field264;
unsigned int field268;
unsigned int field26c;
unsigned int field270;
unsigned int field274;
unsigned int field278;
unsigned int field27c;
unsigned int field280;
unsigned int field284;
unsigned int field288;
unsigned int field28c;
unsigned int field290;
unsigned int field294;
unsigned int field298;
Record record;
unsigned int field2b4;
unsigned int field2b8;
unsigned int field2bc;
unsigned int field2c0;
unsigned int field2c4;
unsigned int field2c8;
unsigned int field2cc;
unsigned int field2d0;
unsigned int field2d4;
unsigned int field2d8;
unsigned int field2dc;
unsigned int field2e0;
unsigned int field2e4;
unsigned int field2e8;
unsigned int field2ec;
unsigned int field2f0;
unsigned int field2f4;
unsigned int field2f8;
unsigned int field2fc;
bool hasGroups;
void TESFile_TESRewind(bool);void TESFile_NextForm(bool);void TESFile_GetNextForm();
void ExitGroup(){if(record.type==formEnumString_2_iFormString){record.offset-=0x18;record.type=0;TESFile_GetNextForm();}}
bool TESFile_FindForm(Form*);
};
bool File::TESFile_FindForm(Form* form) {

    bool result = false;

    if (form && hasGroups && thread && thread->active) {

        if (form->CheckFile(this)) return true;

        TESFile_TESRewind(true);

        while (record.type == formEnumString_1_iFormString) TESFile_NextForm(true);

        unsigned int type = formEnumString_0_iFormString[form->GetType()].formID;

        unsigned int formID = form->formID;

        bool keepLooking = true;

        while (record.type != 0 && keepLooking) {

            if (record.type == formEnumString_2_iFormString) {

                if (form->CheckGroup(&record, true, false)) TESFile_NextForm(true);

                else ExitGroup();

            } else if (record.type == type && record.formID == formID) {

                keepLooking = false;

                result = true;

            } else TESFile_NextForm(true);

        }

    }

    return result;

}
}   // namespace ns_TESFile_FindForm

// @f4 0x140130b90
namespace ns_TESFile_NextGroup {
struct Object;

struct Object
{
	char pad00[0x29c];
	unsigned int u29c;
	unsigned int u2a0;
};

extern unsigned int formEnumString_2_iFormString;
unsigned char TESFile_GetNextForm();

unsigned char TESFile_NextGroup(Object* apThis)
{
	if (apThis->u29c == formEnumString_2_iFormString)
	{
	apThis->u2a0 = apThis->u2a0 + 0xffffffe8;
	apThis->u29c = 0;
	return TESFile_GetNextForm();

	}
	return 0;
}
}   // namespace ns_TESFile_NextGroup

// @f4 0x140130dd0
namespace ns_TESFile_CloseAllOpenGroups {
struct Object;

struct Object
{
    uint8_t pad0[0x2f0];
    void* m2f0; // +0x2f0
};

extern __declspec(thread) unsigned char TESDataHandler_bSaveLoad;
void TESFile_EndGroup(Object*);
void TESFile_CloseGroup(Object*);

void TESFile_CloseAllOpenGroups(Object* apArg1)
{
    while (apArg1->m2f0 != 0)
    {
        if (TESDataHandler_bSaveLoad != 0)
        {
            TESFile_EndGroup(apArg1);
        }
        else
        {
            TESFile_CloseGroup(apArg1);
        }
    }
}
}   // namespace ns_TESFile_CloseAllOpenGroups

// @f4 0x140130e60
namespace ns_TESFile_TESRewind {
extern const unsigned NiFile_ms_iSeekSet;  // seek origin  // src: reasoned

// NiFile/BSFile virtual order  // src: PDB 1.10.155
class BSFile
{
public:
    virtual ~BSFile();
    virtual operator bool() const;
    virtual void Seek(__int64 numBytes);
    virtual unsigned __int64 GetPosition() const;
    virtual void GetBufferInfo(void *info);
    virtual unsigned __int64 DoRead(void *buffer, unsigned __int64 bytes);
    virtual unsigned __int64 DoWrite(const void *buffer, unsigned __int64 bytes);
    virtual void Seek_2(__int64 offset, int origin);
    virtual unsigned __int64 GetFileSize();

    char pad_08[0x178];
    unsigned __int64 uiTrueFilePos;  // +0x180  // src: PDB 1.10.155
};

// src: PDB 1.10.155
struct FORM
{
    unsigned int form;
    unsigned int length;
    unsigned int flags;
    unsigned int iFormID;
    unsigned int iVersionControl;
    unsigned __int16 sFormVersion;
    unsigned __int16 sVCVersion;
};

class TESFile
{
public:
    void TESRewind(bool getform);  // src: PC_PDB_2019 0x140130e60

    char pad_00[0x50];
    BSFile *m_pFile;                 // +0x50
    char pad_58[0x244];
    FORM m_currentform;              // +0x29c
    int m_currentchunkID;            // +0x2b4
    unsigned int m_actualChunkSize;  // +0x2b8
    unsigned int m_filesize;         // +0x2bc
    unsigned int m_fileoffset;       // +0x2c0
    unsigned int m_formoffset;       // +0x2c4
    unsigned int m_chunkoffset;      // +0x2c8
};

bool __fastcall TESFile_ReadFormHeader(TESFile *tesFile);   // TESFile::ReadFormHeader  // src: PDB 1.10.155
void __fastcall TESFile_ReadChunkHeader(TESFile *tesFile);   // TESFile::ReadChunkHeader  // src: PDB 1.10.155
void __fastcall TESForm_GetFormTypeFromFormString(unsigned int form);  // TESForm::GetFormTypeFromFormString  // src: PDB 1.10.155

// TESFile::TESRewind  // src: PC_PDB_2019 0x140130e60
void TESFile::TESRewind(bool getform)
{
    if (m_pFile)
        m_pFile->Seek_2(0, NiFile_ms_iSeekSet);

    m_fileoffset = 0;
    m_formoffset = 0;
    m_chunkoffset = 0;
    memset(&m_currentform, 0, sizeof(m_currentform));

    if (getform)
    {
        if (m_currentform.form == 0)
        {
            if (!TESFile_ReadFormHeader(this))
                return;

            m_currentchunkID = 0;
            m_actualChunkSize = 0;
            TESFile_ReadChunkHeader(this);
        }

        TESForm_GetFormTypeFromFormString(m_currentform.form);
    }
}
}   // namespace ns_TESFile_TESRewind

// @f4 0x140130f00
namespace ns_TESFile_TESRewindChunk {
// addr: 0x140130f00
// src: public PC_PDB_2019 0x140130f00

struct ChunkHeader
{
    uint32_t type;
    uint32_t size;
};

struct NiFile
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void Seek(int32_t offset, int32_t whence);
};

extern uint32_t formEnumString_2_iFormString;
extern int32_t NiFile_ms_iSeekSet;

#pragma pack(push, 4)
class TESFile
{
public:
    void TESFile_TESRewindChunk();
protected:
    bool TESFile_ReadChunkHeader();

    char pad000[0x50];
    NiFile* file;               // +0x50
    char pad058[0x29c - 0x58];
    uint32_t threadId;          // +0x29c
    char pad2a0[4];
    uint32_t flags;             // +0x2a4
    char pad2a8[0x2b4 - 0x2a8];
    ChunkHeader chunkData;         // +0x2b4
    char pad2bc[0x2c0 - 0x2bc];
    int32_t groupOffset;        // +0x2c0
    ChunkHeader chunkHeader;       // +0x2c4
};
#pragma pack(pop)

void TESFile::TESFile_TESRewindChunk()
{
    int32_t offset = groupOffset + 0x18;
    chunkHeader.type = 0;
    chunkHeader.size = 0;
    if (threadId == formEnumString_2_iFormString || !(flags & 0x40000))
    {
        file->Seek(offset, NiFile_ms_iSeekSet);
    }
    chunkData.type = 0;
    chunkData.size = 0;
    TESFile_ReadChunkHeader();
}
}   // namespace ns_TESFile_TESRewindChunk

// @f4 0x140130f70
namespace ns_TESFile_NextForm {
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
extern "C" __declspec(dllimport) unsigned long __stdcall FormatMessageA(
    unsigned long, const void*, unsigned long, unsigned long, char*, unsigned long, void*);
extern "C" __declspec(dllimport) void* __stdcall LocalFree(void*);

class BSFile;
struct FileMethods {
    void (*fileOperations[7])();
    void (*Seek)(BSFile*, __int64, int);
};
class BSFile {
public:
    FileMethods* methods;
    char streamState[0x58];
    int cachedPosition;
    char fileState[0x11c];
    __int64 filePosition;
};
class TESFile;
extern bool TESFile_GetNextForm(TESFile *self);
extern bool TESFile_ReadFormHeader(TESFile *self);
extern bool TESFile_ReadChunkHeader(TESFile *self);
extern const int NiFile_ms_iSeekSet;
extern unsigned int formEnumString_2_iFormString;
extern unsigned int formEnumString_89_iFormString;

class TESFile {
    char threadAndCacheState[0x50];
    BSFile* m_pFile;
    void* pFormUserDataBitArray;
    void* pFormVersionBitArray;
    void* pFormIDBitArray;
    char m_Filename[260];
    char m_Path[260];
    char bufferAndCellState[36];
    struct FORM {
        unsigned form, size, flags, id, revision, version;
    } m_currentform;
    unsigned m_currentchunkID, m_actualChunkSize, m_filesize;
    unsigned m_fileoffset, m_formoffset, m_chunkoffset;
    char savedFormAndMasters[204];
    char* pDecompressedFormBuffer;
    unsigned iDecompressedFormBufferSize;
public:
    bool NextForm(bool abSkipIgnored);
    bool SkipToNextOffset()
    {
        m_fileoffset += m_currentform.size + 0x18;
        if (m_fileoffset >= m_filesize) {
            memset(&m_currentform, 0, sizeof(m_currentform));
            return false;
        }
        if (m_pFile->filePosition != m_fileoffset) {
            m_pFile->methods->Seek(m_pFile, m_fileoffset, NiFile_ms_iSeekSet);
            m_fileoffset = static_cast<unsigned>(m_pFile->filePosition);
        }
        if (m_fileoffset == unsigned(-1)) {
            char* lpMsgBuf;
            FormatMessageA(0x1300, nullptr, GetLastError(), 0x400,
                           reinterpret_cast<char*>(&lpMsgBuf), 0, nullptr);
            LocalFree(lpMsgBuf);
            return false;
        }
        m_formoffset = m_chunkoffset = 0;
        memset(&m_currentform, 0, sizeof(m_currentform));
        if (!m_currentform.form && TESFile_ReadFormHeader(this)) {
            m_currentchunkID = m_actualChunkSize = 0;
            TESFile_ReadChunkHeader(this);
        }
        if (!m_currentform.form)
            return false;
        return true;
    }
};

// src: PC_PDB_2019 0x140130f70
bool TESFile::NextForm(bool abSkipIgnored)
{
    if (pDecompressedFormBuffer) {
        pDecompressedFormBuffer = nullptr;
        iDecompressedFormBufferSize = 0;
    }
    bool bResult = TESFile_GetNextForm(this);
    while (bResult && abSkipIgnored && m_currentform.form != formEnumString_2_iFormString && m_currentform.form != formEnumString_89_iFormString
           && (m_currentform.flags & 0x1000)) {
        bResult = SkipToNextOffset();
    }
    return bResult;
}
}   // namespace ns_TESFile_NextForm

// @f4 0x140131110
namespace ns_TESFile_GetNextForm {
// Form-type ids stored in the game image (formEnumString entries).  // src: PDB 1.10.155
extern unsigned formEnumString_2_iFormString;
extern unsigned formEnumString_89_iFormString;
extern const unsigned NiFile_ms_iSeekSet;  // seek origin  // src: reasoned

extern "C" {
__declspec(dllimport) unsigned long GetLastError(void);
__declspec(dllimport) unsigned long FormatMessageA(unsigned long, const char *, unsigned long, unsigned long, void *, unsigned long, void *);
__declspec(dllimport) void *LocalFree(void *);
}

// NiFile/BSFile virtual order  // src: PDB 1.10.155
class BSFile
{
public:
    virtual ~BSFile();
    virtual operator bool() const;
    virtual void Seek(__int64 a_numBytes);
    virtual unsigned __int64 GetPosition() const;
    virtual void GetBufferInfo(void *a_info);
    virtual unsigned __int64 DoRead(void *a_buffer, unsigned __int64 a_bytes);
    virtual unsigned __int64 DoWrite(const void *a_buffer, unsigned __int64 a_bytes);
    virtual void Seek_2(__int64 a_offset, int a_origin);
    virtual unsigned __int64 GetFileSize();

    char pad_08[0x178];
    unsigned __int64 uiTrueFilePos;  // +0x180  // src: PDB 1.10.155
};

// src: PDB 1.10.155
struct FORM
{
    unsigned int form;
    unsigned int length;
    unsigned int flags;
    unsigned int iFormID;
    unsigned int iVersionControl;
    unsigned __int16 sFormVersion;
    unsigned __int16 sVCVersion;
};

// src: PDB 1.10.155
struct TESFile
{
    char pad_00[0x50];
    BSFile *m_pFile;                 // +0x50
    char pad_58[0x244];
    FORM m_currentform;              // +0x29c
    int m_currentchunkID;            // +0x2b4
    unsigned int m_actualChunkSize;  // +0x2b8
    unsigned int m_filesize;         // +0x2bc
    unsigned int m_fileoffset;       // +0x2c0
    unsigned int m_formoffset;       // +0x2c4
    unsigned int m_chunkoffset;      // +0x2c8
};

bool __fastcall TESFile_ReadFormHeader(TESFile *tesFile);  // TESFile::ReadFormHeader  // src: PDB 1.10.155
void __fastcall TESFile_ReadChunkHeader(TESFile *tesFile);  // TESFile::ReadChunkHeader  // src: PDB 1.10.155

// TESFile::GetNextForm  // src: PDB 1.10.155
bool __fastcall TESFile_GetNextForm(TESFile *tesFile)
{
    if (tesFile->m_currentform.form == formEnumString_2_iFormString || tesFile->m_currentform.form == formEnumString_89_iFormString)
        tesFile->m_fileoffset += 0x18;
    else
        tesFile->m_fileoffset += tesFile->m_currentform.length + 0x18;

    if (tesFile->m_fileoffset >= tesFile->m_filesize)
    {
        memset(&tesFile->m_currentform, 0, sizeof(tesFile->m_currentform));
        return false;
    }

    BSFile *file = tesFile->m_pFile;
    if (file->uiTrueFilePos != tesFile->m_fileoffset)
    {
        file->Seek_2(tesFile->m_fileoffset, NiFile_ms_iSeekSet);
        tesFile->m_fileoffset = (unsigned int)tesFile->m_pFile->uiTrueFilePos;
    }
    if (tesFile->m_fileoffset == 0xFFFFFFFF)
    {
        char *lpMsgBuf;
        FormatMessageA(0x1300, nullptr, GetLastError(), 0x400, &lpMsgBuf, 0, nullptr);
        LocalFree(lpMsgBuf);
        return false;
    }
    tesFile->m_formoffset = 0;
    tesFile->m_chunkoffset = 0;
    memset(&tesFile->m_currentform, 0, sizeof(tesFile->m_currentform));
    if (tesFile->m_currentform.form == 0 && TESFile_ReadFormHeader(tesFile))
    {
        tesFile->m_currentchunkID = 0;
        tesFile->m_actualChunkSize = 0;
        TESFile_ReadChunkHeader(tesFile);
    }
    return tesFile->m_currentform.form != 0;
}
}   // namespace ns_TESFile_GetNextForm

// @f4 0x140131260
namespace ns_TESFile_GetTESFormNoRet {
extern bool TESFile_ReadFormHeader(void *object);
extern void TESFile_ReadChunkHeader(void *object);

// src: reasoned preparation of an unresolved reference handle.
void PrepareMissingReferenceHandle(void *object) {
  uint8_t *data = static_cast<uint8_t *>(object);
  if (!*reinterpret_cast<const uint32_t *>(data + 0x29C) &&
      TESFile_ReadFormHeader(object)) {
    *reinterpret_cast<uint32_t *>(data + 0x2B4) = 0;
    *reinterpret_cast<uint32_t *>(data + 0x2B8) = 0;
    TESFile_ReadChunkHeader(object);
  }
}
}   // namespace ns_TESFile_GetTESFormNoRet

// @f4 0x1401312a0
namespace ns_TESFile_GetTESForm {
extern bool TESFile_ReadFormHeader(void *object);
extern void TESFile_ReadChunkHeader(void *object);
extern void *TESForm_GetFormTypeFromFormString(uint32_t handle);

// src: reasoned lazy resolution of a stored reference handle.
void *ResolvePreparedReferenceHandle(void *object) {
  uint8_t *data = static_cast<uint8_t *>(object);
  if (!*reinterpret_cast<const uint32_t *>(data + 0x29C)) {
    if (!TESFile_ReadFormHeader(object))
      return 0;
    *reinterpret_cast<uint32_t *>(data + 0x2B4) = 0;
    *reinterpret_cast<uint32_t *>(data + 0x2B8) = 0;
    TESFile_ReadChunkHeader(object);
  }
  return TESForm_GetFormTypeFromFormString(*reinterpret_cast<const uint32_t *>(data + 0x29C));
}
}   // namespace ns_TESFile_GetTESForm

// @f4 0x140131310
namespace ns_TESFile_GetOffsetChunk {
// Returns the sum of two counters plus a fixed offset. // src: reasoned name

int SumCounters(void* self)
{
    return *(int*)((char*)self + 0x2c0) + 0x18 + *(int*)((char*)self + 0x2c4);
}
}   // namespace ns_TESFile_GetOffsetChunk

// @f4 0x140131330
namespace ns_TESFile_SetOffset {
// Moves a plugin file to a record at the given offset. The file is opened first when it is not; a decompressed record
// buffer is dropped. An offset at or past the file's end clears the current record and fails; otherwise the file
// seeks there and takes its true position back. A failed seek formats the system's error text, frees it and fails;
// a good one resets the record position and reads the record there.
// Written after the matched Skyrim SE source of the counterpart function (skyrim_decomp, CC0), found through the
// call graph.


// Win32 imports, declared as windows.h declares them.
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
extern "C" __declspec(dllimport) unsigned long __stdcall FormatMessageA(unsigned long flags, const void* source,
    unsigned long messageId, unsigned long languageId, char* buffer, unsigned long size, va_list* arguments);
extern "C" __declspec(dllimport) void* __stdcall LocalFree(void* memory);

// Private stand-ins until include/ has the types.

extern const int NiFile_ms_iSeekSet;  // NiFile::ms_iSeekSet (src: PDB 1.10.155)

// src: CommonLibF4 TESForms.h
enum ENUM_FORM_ID
{
    kNONE = 0
};

ENUM_FORM_ID TESForm_GetFormTypeFromFormString(uint32_t formString);  // TESForm::GetFormTypeFromFormString (src: PDB 1.10.155)

// src: RTTI (NiFile); slots 01-06 named by their offset, Seek (07) and the open modes from the PDB 1.10.155
class NiFile
{
public:
    enum OpenMode
    {
        READ_ONLY = 0,
        WRITE_ONLY = 1,
        APPEND_ONLY = 2,
        READWRITE = 3
    };

    virtual ~NiFile();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void Seek(int64_t offset, int origin);
};

// src: RTTI (BSFile); the members and QTrueFilePos from the PDB 1.10.155
class BSFile : public NiFile
{
public:
    uint64_t QTrueFilePos() const
    {
        return iAuxTrueFilePos != -1 ? iAuxTrueFilePos : uiTrueFilePos;
    }

    uint8_t unknown008[0x58];
    int32_t iAuxTrueFilePos;  // 060
    uint8_t unknown064[0x11C];
    uint64_t uiTrueFilePos;   // 180
};

// src: CommonLibF4 TESFile.h
struct FORM
{
    uint32_t form;            // 00
    uint32_t length;          // 04
    uint32_t flags;           // 08
    uint32_t formID;          // 0C
    uint32_t versionControl;  // 10
    uint16_t formVersion;     // 14
    uint16_t vcVersion;       // 16
};

// src: RTTI (TESFile); the members after CommonLibF4 TESFile.h
class TESFile
{
public:
    // src: PDB 1.10.155 (function names: IsOpen, GetTESForm)
    bool IsOpen() const
    {
        return file != 0;
    }

    ENUM_FORM_ID GetTESForm()
    {
        if (currentform.form == 0) {
            if (!TESFile_ReadFormHeader()) {
                return kNONE;
            }
            currentchunkID = 0;
            actualChunkSize = 0;
            TESFile_ReadChunkHeader();
        }
        return TESForm_GetFormTypeFromFormString(currentform.form);
    }

    bool OpenTES(const char* path, const char* name, NiFile::OpenMode mode, bool lock);  // TESFile::OpenTES (src: PDB 1.10.155)
    bool TESFile_ReadFormHeader();  // TESFile::ReadFormHeader (src: PDB 1.10.155)
    bool TESFile_ReadChunkHeader();  // TESFile::ReadChunkHeader (src: PDB 1.10.155)

    bool SetOffset(uint32_t newOffset);

    uint8_t unknown000[0x50];
    BSFile* file;                         // 050
    uint8_t unknown058[0x18];
    char filename[260];                   // 070
    char path[260];                       // 174
    uint8_t unknown278[0x24];
    FORM currentform;                     // 29C
    int32_t currentchunkID;               // 2B4
    uint32_t actualChunkSize;             // 2B8
    uint32_t filesize;                    // 2BC
    uint32_t fileoffset;                  // 2C0
    uint32_t formoffset;                  // 2C4
    uint32_t chunkoffset;                 // 2C8
    uint8_t unknown2CC[0xCC];
    char* decompressedFormBuffer;         // 398
    uint32_t decompressedFormBufferSize;  // 3A0
};

// src: PDB 1.10.155 (function name)
bool TESFile::SetOffset(uint32_t newOffset)
{
    if (!IsOpen()) {
        OpenTES(path, filename, NiFile::READ_ONLY, false);
    }
    if (decompressedFormBuffer) {
        decompressedFormBuffer = 0;
        decompressedFormBufferSize = 0;
    }
    fileoffset = newOffset;
    if (newOffset >= filesize) {
        memset(&currentform, 0, sizeof(currentform));
        return false;
    }
    file->Seek(newOffset, NiFile_ms_iSeekSet);
    fileoffset = static_cast<uint32_t>(file->QTrueFilePos());
    if (fileoffset == 0xFFFFFFFF) {
        // FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, default language
        char* messageBuffer;
        FormatMessageA(0x1300, 0, GetLastError(), 0x400, reinterpret_cast<char*>(&messageBuffer), 0, 0);
        LocalFree(messageBuffer);
        return false;
    }
    formoffset = 0;
    chunkoffset = 0;
    memset(&currentform, 0, sizeof(currentform));
    GetTESForm();
    return true;
}
}   // namespace ns_TESFile_SetOffset

// @f4 0x1401314a0
namespace ns_TESFile_SetOffsetChunk {
// addr: 0x1401314a0
// src: reasoned, names from PC_PDB_2019 0x1401314a0

extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError(void);
extern "C" __declspec(dllimport) unsigned long __stdcall FormatMessageA(
    unsigned long dwFlags, const void* lpSource, unsigned long dwMessageId,
    unsigned long dwLanguageId, char* lpBuffer, unsigned long nSize, void* arguments);
extern "C" __declspec(dllimport) void* __stdcall LocalFree(void* hMem);

extern unsigned int formEnumString_2_iFormString;
extern unsigned int NiFile_ms_iSeekSet;

class BSFile {
public:
    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual void vf2() = 0;
    virtual void vf3() = 0;
    virtual void vf4() = 0;
    virtual void vf5() = 0;
    virtual void vf6() = 0;
    virtual void Seek(unsigned long long offset, unsigned int origin) = 0;

    unsigned char pad0[0x58];
    int m_lockHandle;
    unsigned char pad1[0x11c];
    int m_mapHandle;

    int GetHandle() const { return m_lockHandle != -1 ? m_lockHandle : m_mapHandle; }
};

struct FormState {
    unsigned int formID;
    unsigned int formOffset;
    unsigned int flags;
    unsigned char rest[12];
};

class TESFile;
bool TESFile_ReadChunkHeader(TESFile* file);

class TESFile {
public:
    unsigned char pad0[0x50];
    BSFile* m_pFile;
    unsigned char pad1[0x244];
    FormState m_currentform;
    unsigned int m_currentchunkID;
    unsigned int m_actualChunkSize;
    unsigned char pad2[4];
    unsigned int m_fileoffset;
    unsigned int m_formoffset;
    unsigned int m_chunkoffset;

    bool TESFile_SetOffsetChunk(unsigned int newoffset);
};

bool TESFile::TESFile_SetOffsetChunk(unsigned int newoffset)
{
    if (m_currentform.formID != formEnumString_2_iFormString && (m_currentform.flags & 0x40000))
        return false;

    m_formoffset = newoffset - m_fileoffset - 0x18;
    if (m_formoffset >= m_currentform.formOffset) {
        m_currentchunkID = 0;
        m_actualChunkSize = 0;
        memset(&m_currentform, 0, sizeof(FormState));
        return false;
    }

    m_pFile->Seek(newoffset, NiFile_ms_iSeekSet);
    if (m_pFile->GetHandle() == (unsigned int)-1) {
        char* lpMsgBuf;
        FormatMessageA(0x1300, 0, GetLastError(), 0x400,
                       reinterpret_cast<char*>(&lpMsgBuf), 0, 0);
        LocalFree(lpMsgBuf);
        return false;
    }

    m_chunkoffset = 0;
    m_currentchunkID = 0;
    m_actualChunkSize = 0;
    TESFile_ReadChunkHeader(this);
    return true;
}
}   // namespace ns_TESFile_SetOffsetChunk

// @f4 0x1401315a0
namespace ns_TESFile_GetFormAtOffset {
extern unsigned int NiFile_ms_iSeekSet;

// Object reached through the handler pointer; only the virtual slot at offset 0x38 is used here.
struct VisitHandler {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38(unsigned long long id, unsigned int flags);
};

struct VisitState {
    char unk00[0x50];
    VisitHandler* handler;
    char unk58[0x244];
    unsigned int entryIndex;

    unsigned int TESFile_GetFormAtOffset(unsigned int id);
};

bool TESFile_ReadFormHeader(VisitState* state);
unsigned int TESForm_GetFormTypeFromFormString(unsigned int index);

unsigned int VisitState::TESFile_GetFormAtOffset(unsigned int id)
{
    this->handler->unk38(id, NiFile_ms_iSeekSet);
    if (!TESFile_ReadFormHeader(this)) {
        return 0;
    }
    return TESForm_GetFormTypeFromFormString(this->entryIndex);
}
}   // namespace ns_TESFile_GetFormAtOffset

// @f4 0x1401315f0
namespace ns_TESFile_CopyCurrentFormToBuffer {
extern const int NiFile_ms_iSeekSet;   // seek origin
class BSFile {
public:
    virtual ~BSFile();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual unsigned __int64 DoRead(void* apBuffer, unsigned int auiBytes);   // 28
    virtual void v6();
    virtual void DoSeek(unsigned __int64 aiOffset, int aiWhence);              // 38
    unsigned __int64 Read(void* apBuffer, unsigned int auiBytes) {
        unsigned __int64 uiRead = DoRead(apBuffer, auiBytes);
        uiAbsoluteCurrentPos += uiRead;
        return uiRead;
    }
    unsigned __int64 uiAbsoluteCurrentPos;   // 08
};
struct FORM {
    uint32_t form;       // 00
    uint32_t length;     // 04
    uint32_t flags;      // 08
    uint32_t formID;     // 0c
    uint32_t vc1;        // 10
    uint32_t vc2;        // 14
};
class TESFile {
public:
    unsigned int CopyCurrentFormToBuffer(void* apBuffer, unsigned int aiBufferSize);
protected:
    bool ReadFormHeader();
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    BSFile* m_pFile;           // 50
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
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
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    unsigned int m_currRefOffset;   // 298
    FORM m_currentform;        // 29c
    uint32_t m_currentchunkID; // 2b4
    unsigned int m_actualChunkSize;   // 2b8
    unsigned int m_filesize;   // 2bc
    unsigned int m_fileoffset; // 2c0
};

// src: PC_PDB_2019 0x1401315f0
unsigned int TESFile::CopyCurrentFormToBuffer(void* apBuffer, unsigned int aiBufferSize) {
    if (!apBuffer || !aiBufferSize)
        return 0;
    if (m_currentform.form == 0 && !ReadFormHeader())
        return 0;
    unsigned int uiSize = m_currentform.length + sizeof(FORM);
    if (uiSize > aiBufferSize)
        return 0;
    memcpy(apBuffer, &m_currentform, sizeof(FORM));
    m_pFile->DoSeek(static_cast<unsigned __int64>(m_fileoffset) + sizeof(FORM), NiFile_ms_iSeekSet);
    unsigned __int64 uiRead = m_pFile->Read(static_cast<char*>(apBuffer) + sizeof(FORM), m_currentform.length);
    if (uiRead != m_currentform.length)
        uiSize = 0;
    return uiSize;
}
}   // namespace ns_TESFile_CopyCurrentFormToBuffer

// @f4 0x1401316e0
namespace ns_TESFile_GetTESChunk {
struct PluginFile;
bool TESFile_ReadChunkHeader(PluginFile* file);

struct ChunkHeader
{
    uint32_t tag;
    uint32_t length;
};

struct PluginFile
{
    uint8_t fileState[0x2b4];
    ChunkHeader currentChunk;

    uint32_t TESFile_GetTESChunk();
};

uint32_t PluginFile::TESFile_GetTESChunk()
{
    if (currentChunk.tag == 0 && !TESFile_ReadChunkHeader(this))
        return 0;

    return currentChunk.tag;
}
}   // namespace ns_TESFile_GetTESChunk

// @f4 0x140131730
namespace ns_TESFile_NextChunk {
// Moves a plugin file to the next chunk of the current record: past the current chunk and its 6-byte header. At the
// end of the record (its length, or the decompressed buffer's size for a compressed record) the chunk is cleared and
// the answer is false; otherwise an uncompressed record seeks the file to the chunk, the chunk state is reset and the
// next chunk header is read.
// Written after the matched Skyrim SE source of the counterpart function (skyrim_decomp, CC0), found through the
// call graph.


// Private stand-ins until include/ has the types.

extern uint32_t formEnumString_2_iFormString;
extern const int NiFile_ms_iSeekSet;  // NiFile::ms_iSeekSet (src: PDB 1.10.155)

// src: RTTI (NiFile); slots 01-06 named by their offset, Seek (07) from the PDB 1.10.155
class NiFile
{
public:
    virtual ~NiFile();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void Seek(int64_t offset, int origin);
};

// src: RTTI (BSFile)
class BSFile : public NiFile
{
};

// src: CommonLibF4 TESFile.h
struct FORM
{
    uint32_t form;            // 00
    uint32_t length;          // 04
    uint32_t flags;           // 08
    uint32_t formID;          // 0C
    uint32_t versionControl;  // 10
    uint16_t formVersion;     // 14
    uint16_t vcVersion;       // 16
};

// src: RTTI (TESFile); the members after CommonLibF4 TESFile.h
class TESFile
{
public:
    // src: PDB 1.10.155 (function name)
    bool IsCurrentFormCompressed() const
    {
        return currentform.form != formEnumString_2_iFormString && (currentform.flags & 0x40000) != 0;
    }

    bool TESFile_ReadChunkHeader();  // TESFile::ReadChunkHeader (src: PDB 1.10.155)

    bool NextChunk();

    uint8_t unknown000[0x50];
    BSFile* file;                         // 050
    uint8_t unknown058[0x244];
    FORM currentform;                     // 29C
    int32_t currentchunkID;               // 2B4
    uint32_t actualChunkSize;             // 2B8
    uint32_t filesize;                    // 2BC
    uint32_t fileoffset;                  // 2C0
    uint32_t formoffset;                  // 2C4
    uint32_t chunkoffset;                 // 2C8
    uint8_t unknown2CC[0xD4];
    uint32_t decompressedFormBufferSize;  // 3A0
};

// src: PDB 1.10.155 (function name)
bool TESFile::NextChunk()
{
    uint32_t limit = currentform.length;
    if (IsCurrentFormCompressed()) {
        limit = decompressedFormBufferSize;
    }
    formoffset += actualChunkSize + 6;
    if (formoffset >= limit) {
        currentchunkID = 0;
        actualChunkSize = 0;
        return false;
    }
    uint32_t position = fileoffset + formoffset + sizeof(FORM);
    if (!IsCurrentFormCompressed()) {
        file->Seek(position, NiFile_ms_iSeekSet);
    }
    chunkoffset = 0;
    currentchunkID = 0;
    actualChunkSize = 0;
    TESFile_ReadChunkHeader();
    return true;
}
}   // namespace ns_TESFile_NextChunk

// @f4 0x1401317f0
namespace ns_TESFile_GetChunkData_uint {
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError(void);
extern "C" __declspec(dllimport) unsigned long __stdcall FormatMessageA(unsigned long flags, const void* source, unsigned long messageId, unsigned long languageId,
                                                                       char* buffer, unsigned long size, va_list* arguments);
extern "C" __declspec(dllimport) void* __stdcall LocalFree(void* memory);

extern uint32_t formEnumString_2_iFormString;
extern uint32_t NiFile_ms_iSeekSet;

enum CHUNK_ID
{
};

class TESForm
{
public:
    static void ChunkIDToString(CHUNK_ID id, char* buffer, uint32_t bufferSize);
};

class BSFile
{
public:
    virtual ~BSFile();
    virtual void VirtualFunction01();
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual void VirtualFunction04();
    virtual uint64_t DoRead(void* buffer, uint64_t size);
    virtual void VirtualFunction06();
    virtual void DoSeek(uint32_t offset, uint32_t whence);

    uint64_t Read(void* buffer, uint64_t size)
    {
        uint64_t bytesRead = DoRead(buffer, size);
        position += bytesRead;
        return bytesRead;
    }

    uint64_t position;  // 08
};

class TESFile
{
public:
    bool GetChunkData(void* chunkData, uint32_t maxSize);

protected:
    char* GetDecompressedBuffer();
    void DecompressCurrentForm();

public:
    char pad000[0x50];
    BSFile* file;  // 50
    char pad058[0x29C - 0x58];
    uint32_t currentFormType;  // 29C
    char pad2A0[0x2A4 - 0x2A0];
    uint32_t currentFormFlags;  // 2A4
    char pad2A8[0x2B4 - 0x2A8];
    uint32_t currentChunkID;    // 2B4
    uint32_t actualChunkSize;   // 2B8
    char pad2BC[0x2C0 - 0x2BC];
    uint32_t currentFormOffset;   // 2C0
    uint32_t currentChunkOffset;  // 2C4
    uint32_t actualChunkRead;     // 2C8
    char pad2CC[0x398 - 0x2CC];
    char* decompressedFormBuffer;  // 398
};

// src: PC_PDB_2019 0x1401317f0
bool TESFile::GetChunkData(void* chunkData, uint32_t maxSize)
{
    if (actualChunkSize == 0) {
        return true;
    }

    bool compressed;
    if (currentFormType != formEnumString_2_iFormString && (currentFormFlags & 0x40000)) {
        compressed = true;
    } else {
        compressed = false;
    }

    if (actualChunkRead > 0) {
        if (!compressed) {
            file->DoSeek(currentChunkOffset + 0x1E + currentFormOffset, NiFile_ms_iSeekSet);
        }
        actualChunkRead = 0;
    }

    if (maxSize && actualChunkSize > maxSize) {
        uint32_t readSize = maxSize - 1;
        static_cast<char*>(chunkData)[readSize] = 0;
        if (!compressed) {
            actualChunkRead = static_cast<uint32_t>(file->Read(chunkData, readSize));
            if (actualChunkRead != readSize) {
                char* message;
                FormatMessageA(0x1300, nullptr, GetLastError(), 0x400, reinterpret_cast<char*>(&message), 0, nullptr);
                LocalFree(message);
                return false;
            }
        } else {
            uint32_t offset = currentChunkOffset + 6;
            const char* source = GetDecompressedBuffer() + offset;
            memcpy(chunkData, source, readSize);
            actualChunkRead = readSize;
        }
        char chunkName[5];
        TESForm::ChunkIDToString(static_cast<CHUNK_ID>(currentChunkID), chunkName, 5);
    } else if (!compressed) {
        actualChunkRead = static_cast<uint32_t>(file->Read(chunkData, actualChunkSize));
        if (actualChunkRead != actualChunkSize) {
            char* message;
            FormatMessageA(0x1300, nullptr, GetLastError(), 0x400, reinterpret_cast<char*>(&message), 0, nullptr);
            LocalFree(message);
            return false;
        }
    } else {
        uint32_t offset = currentChunkOffset + 6;
        if (!decompressedFormBuffer) {
            DecompressCurrentForm();
        }
        memcpy(chunkData, decompressedFormBuffer + offset, actualChunkSize);
        actualChunkRead = actualChunkSize;
        if (actualChunkRead < maxSize) {
            memset(static_cast<char*>(chunkData) + actualChunkRead, 0, maxSize - actualChunkRead);
        }
    }
    return true;
}
}   // namespace ns_TESFile_GetChunkData_uint

// @f4 0x140131a50
namespace ns_TESFile_GetChunkData_char {
void TESFile_GetChunkData_uint(void*, void*, int);

void TESFile_GetChunkData_char(void* apArg1, void* apArg2)
{
    TESFile_GetChunkData_uint(apArg1, apArg2, 0);
}
}   // namespace ns_TESFile_GetChunkData_char

// @f4 0x140131ae0
namespace ns_TESFile_SetFilename {
struct PathHolder
{
    void* vtable;
    void* unknown08;
    void* unknown10;
    void* unknown18;
    void* unknown20;
    void* unknown28;
    void* unknown30;
    void* unknown38;
    void* unknown40;
    void* unknown48;
    void* unknown50;
    void* unknown58;
    void* unknown60;
    void* unknown68;
    char path[0x104];

    bool TESFile_SetFilename(const char* newPath);
};

// Copies the path into the fixed buffer; fails for null or too-long input.
bool PathHolder::TESFile_SetFilename(const char* newPath)
{
    if (newPath && strlen(newPath) < sizeof(path))
    {
        strcpy_s(path, sizeof(path), newPath);
        return true;
    }
    return false;
}
}   // namespace ns_TESFile_SetFilename

// @f4 0x140131b30
namespace ns_TESFile_AddTESForm {
// src: PDB 1.10.155
enum TES_RETURN_CODE : int
{
    TES_ERROR_NONE = 0,
    TES_ERROR_WRITE_FAILURE = 10,
};

struct TESForm; // src: PDB 1.10.155

// src: PDB 1.10.155
struct FILE_HEADER
{
    float fVersion;        // +0x00
    unsigned int iFormCount;   // +0x04
    unsigned int iNextFormID;  // +0x08
};

// NiFile/BSFile virtual order // src: PDB 1.10.155
class BSFile
{
public:
    virtual ~BSFile();
    virtual operator bool() const;
    virtual void Seek(__int64 a_numBytes);
    virtual size_t GetPosition() const;
    virtual void GetBufferInfo(void *a_info);
    virtual size_t DoRead(void *a_buffer, size_t a_bytes);
    virtual size_t DoWrite(const void *a_buffer, size_t a_bytes);
    virtual void Seek_2(__int64 a_offset, int a_origin);
    virtual size_t GetFileSize();

    size_t m_uiAbsoluteCurrentPos;  // +0x08 // src: PDB 1.10.155
};

// src: PDB 1.10.155
struct TESFile
{
    TES_RETURN_CODE m_lastError;   // +0x00
    char pad_04[0x4c];
    BSFile *m_pFile;               // +0x50
    char pad_58[0x2d0];
    FILE_HEADER fileHeaderInfo;    // +0x328
};

// Callees // src: PDB 1.10.155
void __fastcall TESFile_StartAndEndGroupsForForm(TESFile *tesFile, TESForm *apForm, __int64 a3, bool a4); // TESFile::StartAndEndGroupsForForm
void __fastcall TESForm_FreeFormBuffer(TESForm *apForm); // TESForm::FreeFormBuffer

// Globals // src: PDB 1.10.155
extern void *TESForm_pFormBuffer;        // TESForm::pFormBuffer
extern unsigned int TESForm_iBufferSize; // TESForm::iBufferSize
extern const int NiFile_ms_iSeekEnd;   // seek origin: end of file // src: reasoned

// TESFile_AddTESForm // src: PDB 1.10.155 TESFile::AddTESForm
TES_RETURN_CODE __fastcall TESFile_AddTESForm(TESFile *tesFile, TESForm *apForm, __int64 a3, bool a4)
{
    TESFile_StartAndEndGroupsForForm(tesFile, apForm, a3, a4);

    tesFile->m_pFile->Seek_2(0, NiFile_ms_iSeekEnd);

    TES_RETURN_CODE lastError;
    if (TESForm_pFormBuffer != nullptr)
    {
        unsigned int bufferSize = TESForm_iBufferSize;
        BSFile *file = tesFile->m_pFile;
        size_t written = file->DoWrite(TESForm_pFormBuffer, bufferSize);
        file->m_uiAbsoluteCurrentPos += written;
        if (written < bufferSize)
        {
            _errno();
            lastError = TES_ERROR_WRITE_FAILURE;
        }
        else
        {
            lastError = TES_ERROR_NONE;
        }
    }
    else
    {
        lastError = TES_ERROR_NONE;
    }
    tesFile->m_lastError = lastError;
    if (TESForm_pFormBuffer != nullptr && TESForm_iBufferSize != 0)
    {
        ++tesFile->fileHeaderInfo.iFormCount;
    }
    TESForm_FreeFormBuffer(apForm);
    return lastError;
}
}   // namespace ns_TESFile_AddTESForm

// @f4 0x140131be0
namespace ns_TESFile_StartForm {
// src: PC_PDB_2019 0x140131be0

enum TES_RETURN_CODE
{
    TES_RETURN_CODE_OK = 0,
    TES_RETURN_CODE_WRITE_ERROR = 10
};

struct FormTypeInfo
{
    uint32_t uiFormType4CC;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" FormTypeInfo formEnumString_0_iFormString[];
extern "C" uint32_t NiFile_ms_iSeekEnd;

class BSFile
{
public:
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual uint64_t DoWrite(const void* apBuffer, uint64_t auiBytes) = 0;
    virtual void Seek(int64_t aiOffset, uint32_t aeOrigin) = 0;

    uint64_t Write(const void* apBuffer, uint64_t auiBytes)
    {
        uint64_t uiWritten = DoWrite(apBuffer, auiBytes);
        uiBytesWritten += uiWritten;
        return uiWritten;
    }

    int64_t Tell() const
    {
        int64_t iPos = iFilePos;
        if (static_cast<int32_t>(iPos) == -1)
            iPos = iFilePos64;
        return iPos;
    }

    uint64_t uiBytesWritten;
    uint8_t pad10[0x50];
    int32_t iFilePos;
    uint32_t unk64;
    uint8_t pad68[0x118];
    int64_t iFilePos64;
};

struct FORM
{
    uint32_t form;
    uint32_t length;
    uint32_t flags;
    uint32_t iFormID;
    uint32_t iVersionControl;
    uint32_t uiFormVersion;
};

class TESForm
{
public:
    uint8_t pad00[0x10];
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class TESFile
{
public:
    void StartAndEndGroupsForForm(TESForm* apForm);
    TES_RETURN_CODE StartForm(TESForm* apForm);

    TES_RETURN_CODE WriteData(const void* apData, uint64_t auiSize)
    {
        if (apData)
        {
            uint64_t uiWritten = m_pFile->Write(apData, auiSize);
            if (uiWritten < auiSize)
            {
                (void)errno;
                m_lastError = TES_RETURN_CODE_WRITE_ERROR;
                return TES_RETURN_CODE_WRITE_ERROR;
            }
        }
        m_lastError = TES_RETURN_CODE_OK;
        return TES_RETURN_CODE_OK;
    }

    TES_RETURN_CODE m_lastError;
    uint8_t pad04[0x4c];
    BSFile* m_pFile;
    uint8_t pad58[0x274];
    FORM m_saveform;
    uint32_t m_saveformoffset;
    uint32_t m_savechunkoffset;
};

// src: PC_PDB_2019 0x140131be0
TES_RETURN_CODE TESFile::StartForm(TESForm* apForm)
{
    StartAndEndGroupsForForm(apForm);

    m_saveform.flags = apForm->iFormFlags & 0x10432be0;
    m_saveform.form = formEnumString_0_iFormString[apForm->cFormType].uiFormType4CC;
    m_saveform.iFormID = apForm->iFormID;
    m_saveform.uiFormVersion = 0x83;
    m_saveform.iVersionControl = 0;
    m_saveform.length = 0;

    m_pFile->Seek(0, NiFile_ms_iSeekEnd);
    m_saveformoffset = static_cast<uint32_t>(m_pFile->Tell());
    m_savechunkoffset = 0;

    return WriteData(&m_saveform, sizeof(FORM));
}
}   // namespace ns_TESFile_StartForm

// @f4 0x140131cd0
namespace ns_TESFile_LoadForm {
struct TESFile;
struct TESForm;

bool TESFile_ReadFormHeader(TESFile* file);
void TESFile_ReadChunkHeader(TESFile* file);
uint32_t TESForm_GetFormTypeFromFormString(uint32_t formTypeCode);
void TESForm_SetFile(TESForm* form, TESFile* file);

struct TESForm {  // src: RTTI
    virtual void vfunc00() = 0;
    virtual void vfunc01() = 0;
    virtual void vfunc02() = 0;
    virtual void vfunc03() = 0;
    virtual void vfunc04() = 0;
    virtual void vfunc05() = 0;
    virtual void vfunc06() = 0;
    virtual void vfunc07() = 0;
    virtual void vfunc08() = 0;
    virtual void vfunc09() = 0;
    virtual void vfunc10() = 0;
    virtual void vfunc11() = 0;
    virtual void vfunc12() = 0;
    virtual void vfunc13() = 0;
    virtual void vfunc14() = 0;
    virtual void vfunc15() = 0;
    virtual void vfunc16() = 0;
    virtual void vfunc17() = 0;
    virtual void vfunc18() = 0;
    virtual void vfunc19() = 0;
    virtual void vfunc20() = 0;
    virtual void vfunc21() = 0;
    virtual void vfunc22() = 0;
    virtual void vfunc23() = 0;
    virtual void vfunc24() = 0;
    virtual void vfunc25() = 0;
    virtual void vfunc26() = 0;
    virtual void vfunc27() = 0;
    virtual void vfunc28() = 0;
    virtual void vfunc29() = 0;
    virtual void vfunc30() = 0;
    virtual void vfunc31() = 0;
    virtual void vfunc32() = 0;
    virtual void vfunc33() = 0;
    virtual void vfunc34() = 0;
    virtual void vfunc35() = 0;
    virtual void vfunc36() = 0;
    virtual void vfunc37() = 0;
    virtual void vfunc38() = 0;
    virtual void vfunc39() = 0;
    virtual void vfunc40() = 0;
    virtual void vfunc41() = 0;
    virtual void vfunc42() = 0;
    virtual void vfunc43() = 0;
    virtual void vfunc44() = 0;
    virtual void vfunc45() = 0;
    virtual void vfunc46() = 0;
    virtual void vfunc47() = 0;
    virtual void vfunc48() = 0;
    virtual void vfunc49() = 0;
    virtual void vfunc50() = 0;
    virtual void vfunc51() = 0;
    virtual void vfunc52() = 0;
    virtual void vfunc53() = 0;
    virtual void vfunc54() = 0;
    virtual void vfunc55() = 0;
    virtual void vfunc56() = 0;
    virtual void vfunc57() = 0;
    virtual void vfunc58() = 0;
    virtual void vfunc59() = 0;
    virtual void vfunc60() = 0;
    virtual void vfunc61() = 0;
    virtual void vfunc62() = 0;
    virtual void vfunc63() = 0;
    virtual void vfunc64() = 0;
    virtual void SetFormID(uint32_t formID, bool generateID) = 0;

    uint64_t unk08;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t unk18;
    uint8_t formType;
};

struct Block64 {  // src: reasoned
    uint64_t u0, u1, u2, u3, u4, u5, u6, u7;
};

struct TESFile {  // src: reasoned
    Block64 blk000;
    Block64 blk040;
    Block64 blk080;
    Block64 blk0c0;
    Block64 blk100;
    Block64 blk140;
    Block64 blk180;
    Block64 blk1c0;
    Block64 blk200;
    Block64 blk240;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint32_t unk298;
    uint32_t headerFormType;
    uint32_t headerDataSize;
    uint32_t headerFlags;
    uint32_t headerFormID;
    uint32_t unk2ac;
    uint32_t unk2b0;
    uint32_t unk2b4;
    uint32_t unk2b8;

    uint32_t GetNextType() {
        if (headerFormType == 0) {
            if (!TESFile_ReadFormHeader(this)) {
                return 0;
            }
            unk2b4 = 0;
            unk2b8 = 0;
            TESFile_ReadChunkHeader(this);
        }
        return TESForm_GetFormTypeFromFormString(headerFormType);
    }

    void LoadForm(TESForm* form);  // src: reasoned
};

void TESFile::LoadForm(TESForm* form) {
    form->formType = static_cast<uint8_t>(GetNextType());

    uint32_t keptFlags = form->formFlags & 0x604000;
    if ((static_cast<uint8_t>(form->formFlags >> 3) & 1) != 0 && (headerFlags & 0x20) != 0) {
        keptFlags |= 8;
    }
    form->formFlags = headerFlags | keptFlags;
    form->SetFormID(headerFormID, true);
    TESForm_SetFile(form, this);
}
}   // namespace ns_TESFile_LoadForm

// @f4 0x140131d70
namespace ns_TESFile_AddChunk {
// src: PC_PDB_2019 0x140131d70

enum TES_RETURN_CODE {
    TES_NO_ERROR = 0,
    TES_ERROR_WRITE = 10
};

struct CHUNK_HDR {
    CHUNK_ID eChunkID;
    uint16_t sSize;
};

class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual void vslot01();
    virtual void vslot02();
    virtual void vslot03();
    virtual void vslot04();
    virtual void vslot05();
    virtual uint64_t DoWrite(const void* apvBuffer, uint32_t auiBytes);

    uint64_t Write(const void* apvBuffer, uint32_t auiBytes) {
        uint64_t uiWritten = DoWrite(apvBuffer, auiBytes);
        m_uiAbsoluteCurrentPos += uiWritten;
        return uiWritten;
    }

    uint64_t m_uiAbsoluteCurrentPos;
};

class BSFile : public NiBinaryStream {
};

class TESBitArrayFile;
class TESObjectCELL;

struct FORM {
    uint32_t fields[6];
};

class TESFile {
public:
    TES_RETURN_CODE AddChunk(CHUNK_ID aChunkID, void* apData, unsigned int aiSize);

    TES_RETURN_CODE m_lastError;
    TESFile* pThreadSafeParent;
    uint64_t ThreadSafeFileMap[6];
    void* spPageCache;
    BSFile* m_pLockedFile;
    BSFile* m_pFile;
    TESBitArrayFile* pFormUserDataBitArray;
    TESBitArrayFile* pFormVersionBitArray;
    TESBitArrayFile* pFormIDBitArray;
    char m_Filename[260];
    char m_Path[260];
    char* m_pBuffer;
    uint32_t m_uiBufferAllocSize;
    uint32_t m_firstCellOffset;
    uint32_t m_currCellOffset;
    TESObjectCELL* m_pCurrCell;
    uint32_t m_currRefOffset;
    FORM m_currentform;
    CHUNK_ID m_currentchunkID;
    uint32_t m_actualChunkSize;
    uint32_t m_filesize;
    uint32_t m_fileoffset;
    uint32_t m_formoffset;
    uint32_t m_chunkoffset;
    FORM m_saveform;
    uint32_t m_saveformoffset;
    uint32_t m_savechunkoffset;
};

TES_RETURN_CODE TESFile::AddChunk(CHUNK_ID aChunkID, void* apData, unsigned int aiSize) {
    TES_RETURN_CODE eErr = TES_NO_ERROR;
    CHUNK_HDR chunk;
    uint16_t sSize = static_cast<uint16_t>(aiSize);

    // Chunks > 0xFFFF bytes emit an 'XXXX' (0x58585858) 4-byte size prefix first.
    if (aiSize > 0xFFFF) {
        chunk.eChunkID = static_cast<CHUNK_ID>(0x58585858);
        chunk.sSize = 4;
        m_savechunkoffset += 10;
        if (m_pFile->Write(&chunk, 6) < 6) {
            int iErr = errno;
            m_lastError = TES_ERROR_WRITE;
            eErr = TES_ERROR_WRITE;
        } else {
            m_lastError = TES_NO_ERROR;
            eErr = TES_NO_ERROR;
        }
        if (eErr != TES_NO_ERROR) {
            return eErr;
        }
        if (m_pFile->Write(&aiSize, 4) < 4) {
            int iErr = errno;
            m_lastError = TES_ERROR_WRITE;
            eErr = TES_ERROR_WRITE;
        } else {
            m_lastError = TES_NO_ERROR;
            eErr = TES_NO_ERROR;
        }
        if (eErr != TES_NO_ERROR) {
            return eErr;
        }
        sSize = 0;
    }

    chunk.sSize = sSize;
    m_savechunkoffset += aiSize + 6;
    chunk.eChunkID = aChunkID;
    if (m_pFile->Write(&chunk, 6) < 6) {
        int iErr = errno;
        m_lastError = TES_ERROR_WRITE;
        eErr = TES_ERROR_WRITE;
    } else {
        m_lastError = TES_NO_ERROR;
        eErr = TES_NO_ERROR;
    }
    if (eErr != TES_NO_ERROR) {
        return eErr;
    }

    if (apData) {
        unsigned int uiWriteSize = aiSize;
        if (m_pFile->Write(apData, uiWriteSize) < uiWriteSize) {
            int iErr = errno;
            m_lastError = TES_ERROR_WRITE;
            eErr = TES_ERROR_WRITE;
        } else {
            m_lastError = TES_NO_ERROR;
            eErr = TES_NO_ERROR;
        }
    } else {
        m_lastError = TES_NO_ERROR;
        eErr = TES_NO_ERROR;
    }
    return eErr;
}
}   // namespace ns_TESFile_AddChunk

// @f4 0x140131ea0
namespace ns_TESFile_CloseForm {
typedef uint64_t (*Callback3R)(uint64_t, uint64_t, uint64_t);
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t NiFile_ms_iSeekSet;

uint64_t TESFile_CloseForm(uint32_t *argument1)
{
  int64_t *value1;
  uint64_t value2;

  argument1[0xcb] = argument1[0xcb] + 1;
  argument1[0xb4] = argument1[0xba];
  ((Callback3V)(*(uint64_t *)(**(int64_t **)(argument1 + 0x14) + 0x38)))((uint64_t)(*(int64_t **)(argument1 + 0x14)), (uint64_t)(argument1[0xb9]), (uint64_t)(NiFile_ms_iSeekSet));
  if (argument1 + 0xb3 != (uint32_t *)0x0) {
    value1 = *(int64_t **)(argument1 + 0x14);
    value2 = ((Callback3R)(*(uint64_t *)(*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(argument1 + 0xb3), (uint64_t)(0x18));
    value1[1] = value1[1] + value2;
    if (value2 < 0x18) {
      _errno();
      *argument1 = 10;
      return 10;
    }
  }
  *argument1 = 0;
  return 0;
}
}   // namespace ns_TESFile_CloseForm

// @f4 0x140131f50
namespace ns_TESFile_GetMaster {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskDwordAt334By1(const uint32_t* fields) {
    return static_cast<uint32_t>(fields[205]) & 0x1;
}
}   // namespace ns_TESFile_GetMaster

// @f4 0x140131f60
namespace ns_TESFile_SetSmallFile {
// TESFile_SetSmallFile: sets or clears flag 0x200 of the flags at +0x334.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint32_t unk330;  // 330
    uint32_t flags;  // 334

    void TESFile_SetSmallFile(bool a_set);
};

void Object::TESFile_SetSmallFile(bool a_set)
{
    if (a_set) {
        flags |= 0x200;
    } else {
        flags &= ~0x200u;
    }
}
}   // namespace ns_TESFile_SetSmallFile

// @f4 0x140131f80
namespace ns_TESFile_GetSmallFile {
// An object with packed flags at +0x334.  src: reasoned name
struct Flags {
    char unknown000[0x334];
    uint32_t bits;

    uint32_t TESFile_GetSmallFile() const;
};

// The 1-bit field at bit 9.
uint32_t Flags::TESFile_GetSmallFile() const
{
    return (bits >> 9) & 1;
}
}   // namespace ns_TESFile_GetSmallFile

// @f4 0x140131fa0
namespace ns_TESFile_AdjustFormIDFileIndex {
extern "C" void TESFile_AdjustFormIDFileIndex(const uint8_t* self, uint32_t* out)
{
    *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(out) + 3) = 0;
    uint32_t flags = *reinterpret_cast<const uint32_t*>(self + 0x334);
    flags >>= 9;
    uint8_t bit = static_cast<uint8_t>(flags);
    if ((bit & 1) != 0) {
        *out = (*out & 0xFFF) | 0xFE000000U;
        uint32_t value = *reinterpret_cast<const uint16_t*>(self + 0x372);
        *out |= value << 12;
    } else {
        uint32_t value = *reinterpret_cast<const uint8_t*>(self + 0x370);
        *out |= value << 24;
    }
}
}   // namespace ns_TESFile_AdjustFormIDFileIndex

// @f4 0x140131fe0
namespace ns_TESFile_SetOptimizedFile {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt334Mask10(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[205] |= 0x10;
    } else {
        fields[205] &= ~0x10;
    }
}
}   // namespace ns_TESFile_SetOptimizedFile

// @f4 0x140132000
namespace ns_TESFile_GetOptimizedFile {
struct Flags
{
	char pad00[0x334];
	unsigned char ucLow : 4;
	unsigned char ucField : 1;
};

bool TESFile_GetOptimizedFile(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace ns_TESFile_GetOptimizedFile

// @f4 0x140132020
namespace ns_TESFile_SetChecked {
// TESFile: plugin file state. Only the members needed here are named; the rest of the object is padding.
// src: PDB 1.10.155
struct TESFile
{
    char pad[0x334];
    unsigned int m_Flags; // src: PDB 1.10.155
    void SetChecked(bool abChecked);
};

void TESFile::SetChecked(bool abChecked)
{
    if (abChecked)
        m_Flags |= 4u;
    else
        m_Flags &= 0xFFFFFFF3u;
}
}   // namespace ns_TESFile_SetChecked

// @f4 0x140132040
namespace ns_TESFile_GetChecked {
uint32_t TESFile_GetChecked(const void* file)
{
    const char* record = static_cast<const char*>(file);
    const uint32_t flags = *reinterpret_cast<const uint32_t*>(record + 0x334);
    const unsigned int checkedBit = 2;
    return (flags >> checkedBit) & 1u;
}
}   // namespace ns_TESFile_GetChecked

// @f4 0x140132060
namespace ns_TESFile_SetAltered {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt334Mask2(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[205] |= 0x2;
    } else {
        fields[205] &= ~0x2;
    }
}
}   // namespace ns_TESFile_SetAltered

// @f4 0x140132080
namespace ns_TESFile_GetAltered {
struct Flags
{
	char pad00[0x334];
	unsigned char ucLow : 1;
	unsigned char ucField : 1;
};

bool TESFile_GetAltered(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace ns_TESFile_GetAltered

// @f4 0x1401320a0
namespace ns_TESFile_SetActive {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt334Mask8(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[205] |= 0x8;
    } else {
        fields[205] &= ~0x8;
    }
}
}   // namespace ns_TESFile_SetActive

// @f4 0x1401320c0
namespace ns_TESFile_GetActive {
struct Flags
{
	char pad00[0x334];
	unsigned char ucLow : 3;
	unsigned char ucField : 1;
};

bool TESFile_GetActive(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace ns_TESFile_GetActive

// @f4 0x1401320e0
namespace ns_TESFile_SetDelocalized {
// TESFile_SetDelocalized: sets or clears flag 0x80 of the flags at +0x334.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint32_t unk330;  // 330
    uint32_t flags;  // 334

    void TESFile_SetDelocalized(bool a_set);
};

void Object::TESFile_SetDelocalized(bool a_set)
{
    if (a_set) {
        flags |= 0x80;
    } else {
        flags &= ~0x80u;
    }
}
}   // namespace ns_TESFile_SetDelocalized

// @f4 0x140132100
namespace ns_TESFile_QDelocalized {
uint32_t TESFile_QDelocalized(const void* file)
{
    const char* record = static_cast<const char*>(file);
    const uint32_t flags = *reinterpret_cast<const uint32_t*>(record + 0x334);
    const unsigned int delocalizedBit = 7;
    return (flags >> delocalizedBit) & 1u;
}
}   // namespace ns_TESFile_QDelocalized

// @f4 0x140132120
namespace ns_TESFile_GetPercentage {
struct Object;
struct Type1_50;

struct Object
{
	char pad00[0x50];
	Type1_50* p50;
	char pad58[0x264];
	unsigned int u2bc;
};

struct Type1_50
{
	char pad00[0x60];
	unsigned int u60;
	char pad64[0x11c];
	unsigned int u180;
};

float TESFile_GetPercentage(Object* apThis)
{
	Type1_50* v0 = apThis->p50;
	if (!v0)
	{
	return 0.0f;
	}
	unsigned int v1;
	v1 = v0->u60;
	if (v0->u60 == 0xffffffff)
	{
	v1 = v0->u180;
	}
	return (float)((__int64)((unsigned __int64)v1)) / (float)((__int64)((unsigned __int64)apThis->u2bc));
}
}   // namespace ns_TESFile_GetPercentage

// @f4 0x140132170
namespace ns_TESFile_DeleteFileList {
extern __declspec(thread) int32_t etMemContextS;
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = saved; }
    int32_t saved;
};

struct MemAccess;
class MemoryManager {
public:
    friend struct MemAccess;
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    void Deallocate(void* mem, bool aligned);
protected:
    static void UpdateInitState(char* mgr, unsigned int* state);
};
extern char MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
struct MemAccess {
    static void Update() { MemoryManager::UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); }
};

class TESFile {
public:
    ~TESFile() throw();
    static void* operator new(size_t size) throw();
    static void operator delete(void* p) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemAccess::Update();
        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(p, false);
    }
};
bool BSSimpleList_TESFile_IsEmpty(const BSSimpleList<TESFile*>* list);
void BSSimpleList_TESFile_dtor(BSSimpleList<TESFile*>* list);
struct ListNodeDel {
    static void operator delete(void* p) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemAccess::Update();
        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(p, false);
    }
};

// src: PC_PDB_2019 0x140132170
void TESFile_DeleteFileList(BSSimpleList<TESFile*>* apFileList)
{
    MemoryContextScope scope(0x56);
    if (!BSSimpleList_TESFile_IsEmpty(apFileList)) do {
        TESFile* f = apFileList->m_item;
        MemoryContextScope inner(0x61);
        if (f) {
            f->~TESFile();
            TESFile::operator delete(f);
        }
        inner.Restore();
        BSSimpleList<TESFile*>* n = apFileList->m_pkNext;
        if (n) {
            apFileList->m_pkNext = n->m_pkNext;
            apFileList->m_item = n->m_item;
            n->m_pkNext = 0;
            BSSimpleList_TESFile_dtor(n);
            ListNodeDel::operator delete(n);
        } else {
            apFileList->m_item = 0;
        }
    } while (!BSSimpleList_TESFile_IsEmpty(apFileList));
    scope.Restore();
}
}   // namespace ns_TESFile_DeleteFileList

// @f4 0x1401322b0
namespace ns_TESFile_GetThreadSafeFile {
struct ThreadData {
    unsigned char m_unk00[0x40];
    unsigned int m_uiThreadID;
};

struct LocalTESFile {
    int m_lastError;
    LocalTESFile* pThreadSafeParent;
    unsigned char m_threadSafeFileMap[0x30];
    void* spPageCache;
    void* m_pLockedFile;
    void* m_pFile;
    void* pFormUserDataBitArray;
    void* pFormVersionBitArray;
    void* pFormIDBitArray;
    char m_Filename[260];
    char m_Path[260];
};

extern ThreadData* appMain;

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// TESFile::OpenTES(apPath, apName, aeMode, abUnused)
bool TESFile_OpenTES_char(LocalTESFile* apFile, const char* apPath, const char* apName, int aeMode, bool abUnused);

// TESFile::GetThreadSafeFileForThread(auiThreadID, auiBufferSize)
LocalTESFile* TESFile_GetThreadSafeFileForThread(LocalTESFile* apFile, unsigned int auiThreadID, unsigned int auiBufferSize);

// addr: 0x1401322b0
// src: reasoned from PC_PDB_2019 0x1401322b0, TESFile::GetThreadSafeFile(auiBufferSize)
LocalTESFile* TESFile_GetThreadSafeFile(LocalTESFile* apThis, unsigned int auiBufferSize)
{
    if (!apThis->m_pFile)
        TESFile_OpenTES_char(apThis, apThis->m_Path, apThis->m_Filename, 0, false);

    LocalTESFile* pFile = apThis;
    for (;;)
    {
        LocalTESFile* pParent = pFile->pThreadSafeParent;
        LocalTESFile* pEnd = pParent;
        while (pEnd)
            pEnd = pEnd->pThreadSafeParent;
        if (!pParent)
            break;
        pFile = pFile->pThreadSafeParent;
        while (pFile && pFile->pThreadSafeParent)
            pFile = pFile->pThreadSafeParent;
    }

    if (GetCurrentThreadId() == appMain->m_uiThreadID)
        return pFile;

    return TESFile_GetThreadSafeFileForThread(pFile, GetCurrentThreadId(), auiBufferSize);
}
}   // namespace ns_TESFile_GetThreadSafeFile

// @f4 0x140132360
namespace ns_TESFile_GetThreadSafeParent {
struct Node {
    void* item;
    Node* next;
};

struct List {
    void* unk00;
    Node* first;
};

// The last node of the list, or nothing when it is empty.
Node* TESFile_GetThreadSafeParent(List* list)
{
    Node* node = list->first;
    while (node && node->next)
        node = node->next;
    return node;
}
}   // namespace ns_TESFile_GetThreadSafeParent

// @f4 0x140132390
namespace ns_TESFile_CopyThreadSafeParentAuxBuffer {
// Does nothing (an empty override or callback).
void TESFile_CopyThreadSafeParentAuxBuffer()
{
}
}   // namespace ns_TESFile_CopyThreadSafeParentAuxBuffer

// @f4 0x1401323a0
namespace ns_TESFile_ClearAuxBuffer {
// Does nothing (an empty override or callback).
void TESFile_ClearAuxBuffer()
{
}
}   // namespace ns_TESFile_ClearAuxBuffer

// @f4 0x1401323b0
namespace ns_TESFile_SetFile {
struct InputValue
{
    void** vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    int32_t type60;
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
    void* unk180;
};

struct OutputState
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    InputValue* input50;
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
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint32_t unk2B8;
    uint32_t unk2BC;
    uint32_t unk2C0;
};

// src: reasoned; records an input value and caches its status.
void TESFile_SetFile(OutputState* state, InputValue* input)
{
    state->input50 = input;
    if (input != 0)
    {
        int32_t inputType = input->type60;
        int64_t typeValue = inputType;
        if (inputType == -1)
            typeValue = reinterpret_cast<intptr_t>(input->unk180);
        state->unk2C0 = static_cast<uint32_t>(typeValue);
        state->unk2BC = reinterpret_cast<uint32_t (*)(InputValue*)>(input->vtable[11])(input);
    }
}
}   // namespace ns_TESFile_SetFile

// @f4 0x140132490
namespace ns_TESFile_GetDecompressedBuffer {
extern "C" void TESFile_DecompressCurrentForm(void* self);

struct TESFile_GetDecompressedBuffer_Struct
{
    uint8_t unk00[0x398];
    void* unk398;
};

extern "C" void* TESFile_GetDecompressedBuffer(TESFile_GetDecompressedBuffer_Struct* self)
{
    if (self->unk398 == nullptr) {
        TESFile_DecompressCurrentForm(self);
    }
    return self->unk398;
}
}   // namespace ns_TESFile_GetDecompressedBuffer

// @f4 0x140132740
namespace ns_TESFile_ReadFormHeader {
class TESFile;
class TESBitArrayFile;
class TESObjectCELL;
struct FORM_GROUP;
union _ULARGE_INTEGER;

enum TES_RETURN_CODE : int;
enum CHUNK_ID : unsigned int;

extern "C" {
extern const unsigned int formEnumString_2_iFormString;
extern const unsigned int formEnumString_89_iFormString;
}

// src: RTTI. Stream operations inferred from signatures and use.
class NiBinaryStream {
public:
    struct BufferInfo;

    virtual ~NiBinaryStream();
    virtual operator bool() const;
    virtual void Seek(int64_t offset);
    virtual uint64_t GetPosition() const;
    virtual void GetBufferInfo(BufferInfo& info);
    virtual uint64_t DoRead(void* buffer, uint64_t size);

    uint64_t Read(void* buffer, uint64_t size)
    {
        const uint64_t bytesRead = DoRead(buffer, size);
        position += bytesRead;
        return bytesRead;
    }

private:
    uint64_t position;
};

// src: RTTI
class BSFile : public NiBinaryStream {
public:
    class PageCache;
};

// src: PC_PDB_2019 0x1401541f0
class TESForm {
public:
    static bool IsDefaultForm(unsigned int formID);
};

// src: PC_PDB_2019. Field names describe the serialized record header.
struct FORM {
    unsigned int type;
    unsigned int dataSize;
    unsigned int flags;
    unsigned int formID;
    unsigned int revision;
    unsigned short version;
    unsigned short versionControl;

};

// src: PC_PDB_2019. Field names describe the serialized file header.
struct FILE_HEADER {
    float version;
    unsigned int recordCount;
    unsigned int nextFormID;
};

// src: PC_PDB_2019 0x140132740
class TESFile {
public:
    // src: PC_PDB_2019 0x140131fa0
    void AdjustFormIDFileIndex(unsigned int& formID) const;

protected:
    bool ReadFormHeader();

private:
    // src: Reasoned from the one-based lookup in the file's master list.
    const TESFile* GetMasterFile(unsigned int masterNumber) const
    {
        if (masterNumber > iMasterCount) {
            return nullptr;
        }
        return masterNumber == 0 ? this : m_pMasterPtrs[masterNumber - 1];
    }

    TES_RETURN_CODE m_lastError;
    TESFile* pThreadSafeParent;
    std::aligned_storage<48, 8>::type ThreadSafeFileMap;
    BSFile::PageCache* spPageCache;
    BSFile* m_pLockedFile;
    BSFile* m_pFile;
    TESBitArrayFile* pFormUserDataBitArray;
    TESBitArrayFile* pFormVersionBitArray;
    TESBitArrayFile* pFormIDBitArray;
    char m_Filename[260];
    char m_Path[260];
    char* m_pBuffer;
    unsigned int m_uiBufferAllocSize;
    unsigned int m_firstCellOffset;
    unsigned int m_currCellOffset;
    TESObjectCELL* m_pCurrCell;
    unsigned int m_currRefOffset;
    FORM m_currentform;
    CHUNK_ID m_currentchunkID;
    unsigned int m_actualChunkSize;
    unsigned int m_filesize;
    unsigned int m_fileoffset;
    unsigned int m_formoffset;
    unsigned int m_chunkoffset;
    FORM m_saveform;
    unsigned int m_saveformoffset;
    unsigned int m_savechunkoffset;
    BSSimpleList<FORM_GROUP*> m_grouplist;
    bool bHasGroups;
    std::aligned_storage<32, 8>::type m_FileInfo;
    FILE_HEADER fileHeaderInfo;
    unsigned int m_Flags;
    BSSimpleList<char*> listMasters;
    BSSimpleList<_ULARGE_INTEGER*> listMastersData;
    unsigned int iMasterCount;
    TESFile** m_pMasterPtrs;
};

// src: PC_PDB_2019 0x140132740
bool TESFile::ReadFormHeader()
{
    if (!m_pFile) {
        return false;
    }

    if (m_pFile->Read(&m_currentform, sizeof(m_currentform)) != sizeof(m_currentform)) {
        std::fill_n(
            reinterpret_cast<unsigned char*>(&m_currentform), sizeof(m_currentform), static_cast<unsigned char>(0));
        return false;
    }

    if (m_currentform.type != formEnumString_2_iFormString && m_currentform.type != formEnumString_89_iFormString) {
        const TESFile* sourceFile = nullptr;
        if (m_pMasterPtrs) {
            sourceFile = GetMasterFile((m_currentform.formID >> 24) + 1);
        }
        const unsigned int formID = m_currentform.formID;
        if (sourceFile == nullptr) {
            sourceFile = this;
        }
        if (!TESForm::IsDefaultForm(formID)) {
            sourceFile->AdjustFormIDFileIndex(m_currentform.formID);
        }
    }
    return true;
}
}   // namespace ns_TESFile_ReadFormHeader

// @f4 0x140132830
namespace ns_TESFile_ReadChunkHeader {
extern unsigned int formEnumString_2_iFormString;

class BSFile {
public:
    virtual ~BSFile();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual unsigned long long Read(void* pBuffer, unsigned long long uiBytes);

    unsigned long long uiPosition;   // advanced by every read
};

struct CHUNK_HEADER {
    unsigned int uiID;
    unsigned short usSize;
};

class TESFile {
public:
    unsigned long long uiUnknown0;   // m_lastError, meaning unknown
    TESFile* pThreadSafeParent;
    unsigned long long uiUnknown10;   // ThreadSafeFileMap, meaning unknown
    unsigned long long uiUnknown18;   // ThreadSafeFileMap, meaning unknown
    unsigned long long uiUnknown20;   // ThreadSafeFileMap, meaning unknown
    unsigned long long uiUnknown28;   // ThreadSafeFileMap, meaning unknown
    unsigned long long uiUnknown30;   // ThreadSafeFileMap, meaning unknown
    unsigned long long uiUnknown38;   // ThreadSafeFileMap, meaning unknown
    unsigned long long uiUnknown40;   // spPageCache, meaning unknown
    BSFile* m_pLockedFile;
    BSFile* m_pFile;
    void* pFormUserDataBitArray;
    void* pFormVersionBitArray;
    void* pFormIDBitArray;
    char m_Filename[260];
    char m_Path[260];
    char* m_pBuffer;
    unsigned int m_uiBufferAllocSize;
    unsigned int m_firstCellOffset;
    unsigned int m_currCellOffset;
    void* m_pCurrCell;
    unsigned int m_currRefOffset;
    unsigned int uiCurrentFormType;   // m_currentform
    unsigned int uiUnknown2A0;   // m_currentform, meaning unknown
    unsigned int uiCurrentFormFlags;   // m_currentform
    unsigned int uiUnknown2A8;   // m_currentform, meaning unknown
    unsigned int uiUnknown2AC;   // m_currentform, meaning unknown
    unsigned int uiUnknown2B0;   // m_currentform, meaning unknown
    unsigned int m_currentchunkID;
    unsigned int m_actualChunkSize;
    unsigned int m_filesize;
    unsigned int m_fileoffset;
    unsigned int m_formoffset;
    unsigned int m_chunkoffset;
    unsigned int uiUnknown2CC;   // m_saveform, meaning unknown
    unsigned long long uiUnknown2D0;   // m_saveform, meaning unknown
    unsigned long long uiUnknown2D8;   // m_saveform, meaning unknown
    unsigned int uiUnknown2E0;   // m_saveform, meaning unknown
    unsigned int m_saveformoffset;
    unsigned int m_savechunkoffset;
    unsigned long long uiUnknown2F0;   // m_grouplist, meaning unknown
    unsigned long long uiUnknown2F8;   // m_grouplist, meaning unknown
    bool bHasGroups;
    unsigned long long uiUnknown308;   // m_FileInfo, meaning unknown
    unsigned long long uiUnknown310;   // m_FileInfo, meaning unknown
    unsigned long long uiUnknown318;   // m_FileInfo, meaning unknown
    unsigned long long uiUnknown320;   // m_FileInfo, meaning unknown
    unsigned long long uiUnknown328;   // fileHeaderInfo, meaning unknown
    unsigned int uiUnknown330;   // fileHeaderInfo, meaning unknown
    unsigned int m_Flags;
    BSSimpleList<char*> listMasters;
    BSSimpleList<_ULARGE_INTEGER*> listMastersData;
    unsigned int iMasterCount;
    TESFile** m_pMasterPtrs;
    unsigned long long uiUnknown368;   // DeletedFormTime, meaning unknown
    unsigned char cCompileIndex;
    unsigned short sSmallFileCompileIndex;
    unsigned long long uiUnknown378;   // cCreatedBy, meaning unknown
    unsigned long long uiUnknown380;   // cCreatedBy, meaning unknown
    unsigned long long uiUnknown388;   // cSummary, meaning unknown
    unsigned long long uiUnknown390;   // cSummary, meaning unknown
    char* pDecompressedFormBuffer;
    unsigned int iDecompressedFormBufferSize;
    void* pReservedDecompressionBuffer;
    unsigned int iReservedDecompressionBufferSize;
    void* pInteriorCellOffsetData;

    bool NextChunk();
    bool GetChunkData(void* pData, unsigned int uiSize);

protected:
    bool ReadChunkHeader();
    void DecompressCurrentForm();
};

// src: PC_PDB_2019 0x140132830
bool TESFile::ReadChunkHeader()
{
    CHUNK_HEADER tempchunk;
    unsigned int tempint;
    bool bRead = true;

    if (uiCurrentFormType != formEnumString_2_iFormString && (uiCurrentFormFlags & 0x40000)) {
        unsigned int uiOffset = m_formoffset;
        if (!pDecompressedFormBuffer)
            DecompressCurrentForm();
        if (pDecompressedFormBuffer && uiOffset < iDecompressedFormBufferSize) {
            const CHUNK_HEADER* pHeader = reinterpret_cast<const CHUNK_HEADER*>(pDecompressedFormBuffer + uiOffset);
            tempchunk.uiID = pHeader->uiID;
            tempchunk.usSize = pHeader->usSize;
        } else {
            bRead = false;
        }
    } else {
        BSFile* pFile = m_pFile;
        unsigned long long uiRead = pFile->Read(&tempchunk, 6);
        pFile->uiPosition += uiRead;
        if (uiRead != 6)
            bRead = false;
    }

    if (!bRead) {
        m_currentchunkID = 0;
        m_actualChunkSize = 0;
        return false;
    }

    m_currentchunkID = tempchunk.uiID;
    m_actualChunkSize = tempchunk.usSize;
    if (tempchunk.uiID == 0x58585858) {
        tempint = 0;
        GetChunkData(&tempint, 4);
        NextChunk();
        m_actualChunkSize = tempint;
    }
    return true;
}
}   // namespace ns_TESFile_ReadChunkHeader

// @f4 0x140132930
namespace ns_TESFile_ClearMasterLists {
union _ULARGE_INTEGER {
    unsigned long long QuadPart;
};

extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern __declspec(thread) uint32_t etMemContextS;

struct ScopedContext {
    explicit ScopedContext(uint32_t aTag) : saved(etMemContextS) { etMemContextS = aTag; }
    ~ScopedContext() { etMemContextS = saved; }
    uint32_t saved;
};

extern "C" void MemoryManager_UpdateInitState(char* apBuffer, uint32_t* apFence);
extern "C" void MemoryManager_Deallocate(void* apManager, void* apPtr, bool aImmediately);
extern "C" void BSSimpleList_char_RemoveAll_TESFile(BSSimpleList<char*>* apList, void* aCallback, void* aParam);
extern "C" void BSSimpleList_ULARGE_INTEGER_RemoveAll(BSSimpleList<_ULARGE_INTEGER*>* apList, void* aCallback, void* aParam);

class TESFile {
    unsigned char preFields[0x338];
protected:
    BSSimpleList<char*> listMasters;
    BSSimpleList<_ULARGE_INTEGER*> listMastersData;
    unsigned int iMasterCount;

    void ClearMasterLists();
};

// src: PC_PDB_2019 0x140132930
void TESFile::ClearMasterLists()
{
    ScopedContext scope(0x61);

    while (listMasters.m_item) {
        char* masterName = listMasters.m_item;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, masterName, false);

        BSSimpleList<char*>* node = listMasters.m_pkNext;
        if (node) {
            listMasters.m_pkNext = node->m_pkNext;
            listMasters.m_item = node->m_item;
            node->m_pkNext = 0;
            BSSimpleList_char_RemoveAll_TESFile(node, 0, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
        } else {
            listMasters.m_item = 0;
        }
    }

    while (listMastersData.m_item) {
        _ULARGE_INTEGER* masterData = listMastersData.m_item;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, masterData, false);

        BSSimpleList<_ULARGE_INTEGER*>* node = listMastersData.m_pkNext;
        if (node) {
            listMastersData.m_pkNext = node->m_pkNext;
            listMastersData.m_item = node->m_item;
            node->m_pkNext = 0;
            BSSimpleList_ULARGE_INTEGER_RemoveAll(node, 0, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
        } else {
            listMastersData.m_item = 0;
        }
    }

    iMasterCount = 0;
}
}   // namespace ns_TESFile_ClearMasterLists

// @f4 0x140132e00
namespace ns_TESFile_EasyWrite {
extern "C" __declspec(dllimport) int* __cdecl _errno(void);

class Stream
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual uint64_t Write(void* buffer, uint64_t size);   // 0x30
    uint64_t position;      // 0x08
};

struct Writer
{
    int TESFile_EasyWrite(void* buffer, uint32_t size);

    int error;              // 0x00
    char pad[0x4c];
    Stream* stream;   // 0x50
};

int Writer::TESFile_EasyWrite(void* buffer, uint32_t size)
{
    if (buffer) {
        Stream* s = stream;
        uint64_t written = s->Write(buffer, size);
        s->position += written;
        if (written < size) {
            _errno();
            error = 10;
            return 10;
        }
    }
    error = 0;
    return 0;
}
}   // namespace ns_TESFile_EasyWrite

// @f4 0x140132e70
namespace ns_TESFile_ChangeBufferSize {
class BSFile
{
public:
    bool ChangeBufferSize(uint64_t aulNewSize);
};

class TESFile
{
public:
    void ChangeBufferSize(int aiNewSize);

    uint64_t uiUnknown0;   // m_lastError, meaning unknown
    TESFile* pThreadSafeParent;
    uint64_t uiUnknown10;   // ThreadSafeFileMap, meaning unknown
    uint64_t uiUnknown18;   // ThreadSafeFileMap, meaning unknown
    uint64_t uiUnknown20;   // ThreadSafeFileMap, meaning unknown
    uint64_t uiUnknown28;   // ThreadSafeFileMap, meaning unknown
    uint64_t uiUnknown30;   // ThreadSafeFileMap, meaning unknown
    uint64_t uiUnknown38;   // ThreadSafeFileMap, meaning unknown
    uint64_t uiUnknown40;   // spPageCache, meaning unknown
    BSFile* m_pLockedFile;
    BSFile* m_pFile;
    void* pFormUserDataBitArray;
    void* pFormVersionBitArray;
    void* pFormIDBitArray;
    char m_Filename[260];   // real fixed-size buffer
    char m_Path[260];
    char* m_pBuffer;
    uint32_t m_uiBufferAllocSize;
};

extern SettingT<INISettingCollection> fMasterFilePreLoadMB;

// src: PC_PDB_2019 0x140132e70
void TESFile::ChangeBufferSize(int aiNewSize)
{
    switch (aiNewSize)
    {
    case -3:
        m_uiBufferAllocSize = (uint32_t)(fMasterFilePreLoadMB.uValue.f * 1024.0f * 1024.0f);
        if (m_pFile->ChangeBufferSize(m_uiBufferAllocSize))
            return;
    case -2:
        m_uiBufferAllocSize = 0x10000;
        if (m_pFile->ChangeBufferSize(0x10000))
            return;
    case -1:
        // The game tests the name and searches it for "esm" but does not use the result.
        if (m_Filename)
            strstr(m_Filename, "esm");
        m_uiBufferAllocSize = 0x10000;
        if (m_pFile->ChangeBufferSize(0x10000))
            return;
    default:
        m_uiBufferAllocSize = aiNewSize;
        m_pFile->ChangeBufferSize((uint32_t)aiNewSize);
    }
}
}   // namespace ns_TESFile_ChangeBufferSize

// @f4 0x140132f40
namespace ns_TESFile_AddAuxBuffer {
// Always true (a trivial override).
bool TESFile_AddAuxBuffer()
{
    return true;
}
}   // namespace ns_TESFile_AddAuxBuffer

// @f4 0x140132f50
namespace ns_TESFile_SetTempIDOwner {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt334Mask20(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[205] |= 0x20;
    } else {
        fields[205] &= ~0x20;
    }
}
}   // namespace ns_TESFile_SetTempIDOwner

// @f4 0x140132f70
namespace ns_TESFile_GetTempIDOwner {
struct Flags
{
	char pad00[0x334];
	unsigned char ucLow : 5;
	unsigned char ucField : 1;
};

bool TESFile_GetTempIDOwner(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace ns_TESFile_GetTempIDOwner

// @f4 0x140132f90
namespace ns_TESFile_GetTypeForTransientFormID {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct TransientFormIDEntry {
    uint32_t id;
    uint32_t type;
    TransientFormIDEntry* next;
};

struct TransientFormIDTable {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t uiSize;
    uint32_t unk10;
    uint32_t unk14;
    TransientFormIDEntry* pSentinel;
    void* unk20;
    TransientFormIDEntry* pEntries;

    TransientFormIDEntry* Find(uint32_t auiKey) const {
        uint32_t uiHash;
        BSCRC32_GenerateCRC_2(&uiHash, auiKey, 0);
        if (!pEntries)
            return 0;
        TransientFormIDEntry* pEntry = &pEntries[uiHash & (uiSize - 1)];
        if (!pEntry || !pEntry->next)
            return 0;
        TransientFormIDEntry* pFound = 0;
        do {
            if (pEntry->id == auiKey) {
                pFound = pEntry;
                break;
            }
            pEntry = pEntry->next;
        } while (pEntry && pEntry != pSentinel);
        return pFound;
    }

    bool FindValue(uint32_t auiKey, uint32_t* apOut) const {
        TransientFormIDEntry* pEntry = Find(auiKey);
        if (pEntry) {
            *apOut = pEntry->type;
            return true;
        }
        return false;
    }
};

extern TransientFormIDTable TESFile_TransientFormTypeMap;

enum ENUM_FORM_ID : uint32_t {};

class TESFile {
public:
    static ENUM_FORM_ID GetTypeForTransientFormID(unsigned int auiID);
};

// src: PC_PDB_2019 0x140132f90
ENUM_FORM_ID TESFile::GetTypeForTransientFormID(unsigned int auiID)
{
    uint32_t uiType = 0;
    TESFile_TransientFormTypeMap.FindValue(auiID, &uiType);
    return ENUM_FORM_ID(uiType);
}
}   // namespace ns_TESFile_GetTypeForTransientFormID

// @f4 0x140133010
namespace ns_TESFile_SetTypeForTransientFormID {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint32_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

// src: PC_PDB_2019
enum ENUM_FORM_ID
{
};

typedef BSTScatterTableTraits<uint32_t, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<uint32_t>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint32_t, ENUM_FORM_ID,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    TransientFormTypeTraits;

extern BSTScatterTable<TransientFormTypeTraits> TESFile_TransientFormTypeMap_at_8;  // transient form ID -> form type

// src: PC_PDB_2019
class TESFile
{
public:
    static void SetTypeForTransientFormID(uint32_t auiID, ENUM_FORM_ID aeType);
};

// src: PC_PDB_2019 0x140133010
void TESFile::SetTypeForTransientFormID(uint32_t auiID, ENUM_FORM_ID aeType)
{
    if (aeType == 0)
        TESFile_TransientFormTypeMap_at_8.Remove(auiID);
    else
        TESFile_TransientFormTypeMap_at_8.SetAt(auiID, aeType);
}
}   // namespace ns_TESFile_SetTypeForTransientFormID

// @f4 0x1401332a0
namespace ns_TESFile_GetTempIDCanLoadFromFile {
struct Object
{
    char pad00[8];
    Object* parent;       // 0x08
};

struct Node
{
    Node* next;           // 0x00
    uint32_t key;                   // 0x08
    uint32_t pad0c;
    Object* owner;        // 0x10
};

class Table
{
public:
    virtual void v00();
    virtual uint32_t Hash(uint32_t key);
    virtual bool Equals(uint32_t a, uint32_t b);

    char pad08[8];
    Node** buckets;       // 0x10
};

extern Table* TESFile_pOwnedTempIDMap;

bool TESFile_GetTempIDCanLoadFromFile(uint32_t key, Object* object)
{
    bool result = true;
    if (TESFile_pOwnedTempIDMap && key)
    {
        Table* table = TESFile_pOwnedTempIDMap;
        uint32_t index = table->Hash(key);
        for (Node* node = table->buckets[index]; node; node = node->next)
        {
            if (table->Equals(key, node->key))
            {
                Object* owner = node->owner;
                if (owner)
                {
                    Object* root = object->parent;
                    if (root)
                    {
                        bool done = false;
                        while (!done)
                        {
                            if (!root->parent)
                                done = true;
                            else
                                root = root->parent;
                        }
                    }
                    if (owner != (!root ? object : root))
                        result = false;
                }
                break;
            }
        }
    }
    return result;
}
}   // namespace ns_TESFile_GetTempIDCanLoadFromFile

// @f4 0x140133390
namespace ns_TESFile_GetFileForTempID {
// A linked entry: the next pointer, a 32-bit key, and a returned pointer.
struct Node {
    Node* next;
    uint32_t id;
    void* result;
};

struct VTableA {
    void* unk00;
    uint32_t (*getIndex)(void* mgr, uint32_t arg);
    bool (*test)(void* mgr, uint32_t arg, uint32_t id);
};

struct Manager {
    VTableA* vt;
    void* unk08;
    Node** table;
};

extern Manager* TESFile_pOwnedTempIDMap;

void* TESFile_GetFileForTempID(uint32_t arg) {
    Manager* mgr = TESFile_pOwnedTempIDMap;
    if (mgr) {
        uint32_t idx = mgr->vt->getIndex(mgr, arg);
        Node* node = mgr->table[idx];
        if (node) {
            do {
                if (mgr->vt->test(mgr, arg, node->id))
                    return node->result;
                node = node->next;
            } while (node);
        }
    }
    return 0;
}
}   // namespace ns_TESFile_GetFileForTempID

// @f4 0x1401336c0
namespace ns_TESFile_lambda_27b39169_operator_call {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

struct Object;
// The object's destructor.
void TESFile_dtor(Object* object);

// Map visitor: destroy and free each value; always continue.
int32_t TESFile_lambda_27b39169_operator_call(void* map, void* key, Object* value)
{
    if (value != NULL)
    {
        TESFile_dtor(value);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, false);
    }
    return 1;
}
}   // namespace ns_TESFile_lambda_27b39169_operator_call

// @f4 0x140133720
namespace ns_TESFile_lambda_27b39169_helper_func_cdecl {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void TESFile_dtor(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

int TESFile_lambda_27b39169_helper_func_cdecl(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        TESFile_dtor(apArg2, apArg2);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg2, 0);
    }
    return 1;
}
}   // namespace ns_TESFile_lambda_27b39169_helper_func_cdecl

// @f4 0x140133790
namespace ns_scrapMalloc {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initializationState);
class ScrapHeap;
ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, size_t alignment);

// src: scrap heap allocation using the product of element count and element size.
void* AllocateThreadScrapElements(void*, uint32_t count, size_t elementSize)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * elementSize, 8);
}
}   // namespace ns_scrapMalloc

// @f4 0x1401337f0
namespace ns_scrapFree {
class MemoryManager;
class ScrapHeap;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initializationState);
ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
void ScrapHeap_Deallocate(ScrapHeap* heap, void* allocation);

// src: thread scrap heap lookup followed by deallocation through the returned heap.
void FreeThreadScrapElements(void*, void* allocation)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, allocation);
}
}   // namespace ns_scrapFree

// @f4 0x140133850
namespace ns_TESFile_lambda_d7ab8260_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESFile_lambda_d7ab8260_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESFile_lambda_d7ab8260_operator_call

// @f4 0x1401338e0
namespace ns_TESFile_lambda_d617919f_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESFile_lambda_d617919f_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_TESFile_lambda_d617919f_operator_call

// @f4 0x140133900
namespace ns_TESFile_lambda_d617919f_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TESFile_lambda_d617919f_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_TESFile_lambda_d617919f_helper_func_cdecl

// @f4 0x140133990
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_ENUM_FORM_ID {
struct ScatterTableEntry
{
    uint32_t key;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_ENUM_FORM_ID

// @f4 0x140133a90
namespace ns_BSTScatterTableKernel_GetAt_TESFile {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_TESFile(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESFile

// @f4 0x140133b60
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_KillTable_uint_TESFile {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void BSTScatterTableBase_KillTable_uint_TESFile(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_uint_TESFile
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140133c20
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_KillTable_uint_ENUM_FORM_ID {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void BSTScatterTableBase_KillTable_uint_ENUM_FORM_ID(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 16) {
            void*& next = *reinterpret_cast<void**>(entry + 8);
            if (next) {
                destroy(entry, entry + 4);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_uint_ENUM_FORM_ID
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140133ce0
namespace ns_BSTScatterTableBase_KillTable_lambda_27b39169 {
struct Entry {
    void* field_00;
    void* data;
    void* flag;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Entry* entries;
};

extern void TESFile_dtor(void* object);
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Releases the data of every entry in a container and optionally the entry storage.
void BSTScatterTableBase_KillTable_lambda_27b39169(Container* container, int unused, bool freeStorage)
{
    Entry* entries = container->entries;
    if (entries) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                --remaining;
                if (entry->flag) {
                    void* data = entry->data;
                    if (data) {
                        TESFile_dtor(data);
                        if (MemoryManager_Instance_uiinitFence != 2)
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, data, false);
                    }
                    entry->flag = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* storage = container->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
            container->count = 0;
            container->entries = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_lambda_27b39169

// @f4 0x140133de0
namespace ns_BSTScatterTableKernel_SetAt_TESFile_NoOpPreviousValueFunctor {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_uint_TESFile(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_TESFile_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_uint_TESFile(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESFile_NoOpPreviousValueFunctor

// @f4 0x140133f50
namespace ns_BSTScatterTableKernel_SetAt_ENUM_FORM_ID_NoOpPreviousValueFunctor {
struct HashEntry
{
    uint32_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_uint_ENUM_FORM_ID(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uint32_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_ENUM_FORM_ID_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_uint_ENUM_FORM_ID(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_ENUM_FORM_ID_NoOpPreviousValueFunctor

// @f4 0x1401340c0
namespace ns_BSTScatterTableBase_SetAtImpl_uint_TESFile_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_TESFile_NoOpPreviousValueFunctor(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_uint_TESFile(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_uint_TESFile_BSTScatterTableKernel(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_TESFile_NoOpPreviousValueFunctor(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_uint_TESFile(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_TESFile_BSTScatterTableKernel

// @f4 0x140134150
namespace ns_BSTScatterTableBase_SetAtImpl_uint_ENUM_FORM_ID_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_ENUM_FORM_ID_NoOpPreviousValueFunctor(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_uint_ENUM_FORM_ID(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_uint_ENUM_FORM_ID_BSTScatterTableKernel(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_ENUM_FORM_ID_NoOpPreviousValueFunctor(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_uint_ENUM_FORM_ID(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_ENUM_FORM_ID_BSTScatterTableKernel

// @f4 0x140134270
namespace ns_BSTArray_TESFile_InteriorCellOffsetDataStruct_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_TESFile_InteriorCellOffsetDataStruct_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_TESFile_InteriorCellOffsetDataStruct_BSTArrayHeapAllocator_ctor

// @f4 0x1401344c0
namespace ns_NiTArray_unsigned_int_NiTMallocInterface_unsigned_int_ctor {
extern "C" void* NiTArray_unsigned_int_NiTMallocInterface_unsigned_int_vftable;
extern "C" void* NiMalloc_uint64(uint64_t size);

struct NiTArray {
    void* vtable;
    void* data;
    uint16_t unk10;
    uint16_t unk12;
    uint16_t unk14;
    uint16_t unk16;
};

extern "C" NiTArray* NiTArray_unsigned_int_NiTMallocInterface_unsigned_int_ctor(NiTArray* self, uint16_t capacity, uint16_t growBy)
{
    self->vtable = &NiTArray_unsigned_int_NiTMallocInterface_unsigned_int_vftable;
    self->unk10 = capacity;
    *reinterpret_cast<uint32_t*>(&self->unk12) = 0;
    self->unk16 = growBy;
    if (capacity != 0) {
        self->data = NiMalloc_uint64(static_cast<uint64_t>(capacity) * 4);
    } else {
        self->data = nullptr;
    }
    return self;
}
}   // namespace ns_NiTArray_unsigned_int_NiTMallocInterface_unsigned_int_ctor

// @f4 0x140134510
namespace ns_NiTMap_unsigned_int_TESFile_ctor {
extern "C" void* NiMalloc_uint64(uint32_t size);
extern "C" void* memset_2(void* dest, int value, size_t count);

extern "C" void* NiTMapBase_vftable_uint_TESFile;
extern "C" void* NiTMap_unsigned_int_TESFile_vftable;

struct NiTMap {
    void* vtable;
    uint32_t unk08;
    uint32_t pad0c;
    void* data;
    uint32_t unk18;
};

extern "C" NiTMap* NiTMap_unsigned_int_TESFile_ctor(NiTMap* self, uint32_t count)
{
    self->unk08 = count;
    self->vtable = &NiTMapBase_vftable_uint_TESFile;
    self->unk18 = 0;
    void* data = NiMalloc_uint64(count * 8);
    self->data = data;
    memset_2(data, 0, (size_t)self->unk08 * 8);
    self->vtable = &NiTMap_unsigned_int_TESFile_vftable;
    return self;
}
}   // namespace ns_NiTMap_unsigned_int_TESFile_ctor

// @f4 0x140134570
namespace ns_NiTMapBase_ctor_DFALL_TESFile {
extern "C" void *NiMalloc_uint64(unsigned int bytes);
extern "C" char NiTMapBase_vftable_uint_TESFile;

struct MapStub
{
    void *vtable;
    unsigned int bucketCount;
    unsigned int pad0c;
    void *buckets;
    unsigned int size;

    // src: RTTI vtable ??_7?$NiTMapBase@V?$NiTPointerAllocator@_K@@PEBVNiObject@@I@@6B@ - stores the table vtable,
    // allocates the bucket array and clears it.
    MapStub *NiTMapBase_ctor_DFALL_TESFile(unsigned int buckets_);
};

MapStub *MapStub::NiTMapBase_ctor_DFALL_TESFile(unsigned int buckets_)
{
    this->bucketCount = buckets_;
    this->vtable = &NiTMapBase_vftable_uint_TESFile;
    this->size = 0;

    void *table = NiMalloc_uint64(buckets_ * 8);
    this->buckets = table;
    memset(table, 0, (size_t)this->bucketCount * 8);

    return this;
}
}   // namespace ns_NiTMapBase_ctor_DFALL_TESFile

// @f4 0x1401345c0
namespace ns_NiTPrimitiveArray_unsigned_int_ctor {
void* NiMalloc_uint64(size_t bytes);      // NiAlloc

// src: RTTI (vtable ??_7?$NiTMallocInterface@I@@)
template <class T>
class NiTMallocInterface
{
};

// Gamebryo NiTArray (src: Gamebryo SDK layout): sizes are 16-bit.
template <class T, class Allocator>
class NiTArray
{
public:
    NiTArray(uint16_t initialSize, uint16_t grow) throw()
        : maxSize(initialSize), size(0), usedSize(0), growBy(grow)
    {
        if (initialSize)
            base = (T*)NiMalloc_uint64(initialSize * sizeof(T));
        else
            base = 0;
    }
    virtual ~NiTArray() {}

    T* base;            // 0x08
    uint16_t maxSize;   // 0x10
    uint16_t size;      // 0x12
    uint16_t usedSize;  // 0x14
    uint16_t growBy;    // 0x16
};

template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> >
{
public:
    NiTPrimitiveArray(uint16_t initialSize, uint16_t grow) throw()
        : NiTArray<T, NiTMallocInterface<T> >(initialSize, grow)
    {
    }
    virtual ~NiTPrimitiveArray() {}
};

template class NiTPrimitiveArray<uint32_t>;
}   // namespace ns_NiTPrimitiveArray_unsigned_int_ctor

// @f4 0x140134640
namespace ns_BSSimpleList_char_dtor_TESFile {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_char_dtor_TESFile(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_char_dtor_TESFile(node);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace ns_BSSimpleList_char_dtor_TESFile

// @f4 0x1401346e0
namespace ns_BSSimpleList_ULARGE_INTEGER_dtor {
// Clears a simple list whose head node is embedded: detaches each following node, clears and frees it through the
// pooled heap, then empties the head's item.

struct HeapPool
{
	void MemoryManager_UpdateInitState(int32_t* a_initState);
	void MemoryManager_Deallocate(void* a_memory, int32_t a_flags);
};

extern HeapPool MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

static inline void PoolFree(void* a_memory)
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
	MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(a_memory, 0);
}

struct SimpleListNode
{
	void BSSimpleList_ULARGE_INTEGER_dtor();

	void* item;            // 00
	SimpleListNode* next;  // 08
};

void SimpleListNode::BSSimpleList_ULARGE_INTEGER_dtor()
{
	while (next) {
		SimpleListNode* following = next->next;
		next->next = 0;
		SimpleListNode* node = next;
		if (node) {
			node->BSSimpleList_ULARGE_INTEGER_dtor();
			PoolFree(node);
		}
		next = following;
	}
	item = 0;
}
}   // namespace ns_BSSimpleList_ULARGE_INTEGER_dtor

// @f4 0x140134780
namespace ns_BSSimpleList_FORM_GROUP_dtor {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_FORM_GROUP_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_FORM_GROUP_dtor(node);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace ns_BSSimpleList_FORM_GROUP_dtor

// @f4 0x140134820
namespace ns_BSTArray_TESFile_InteriorCellOffsetDataStruct_BSTArrayHeapAllocator_dtor {
struct TESFile_InteriorCellOffsetDataStruct;  // TESFile::InteriorCellOffsetDataStruct
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TESFile::InteriorCellOffsetDataStruct, BSTArrayHeapAllocator>
struct TESFile_InteriorCellOffsetDataStructArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_TESFile_InteriorCellOffsetDataStruct_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESFile_InteriorCellOffsetDataStructArray::BSTArray_TESFile_InteriorCellOffsetDataStruct_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_TESFile_InteriorCellOffsetDataStruct_BSTArrayHeapAllocator_dtor

// @f4 0x1401348e0
namespace ns_BSTScatterTableBase_dtor_uint_TESFile {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_uint_TESFile(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_uint_TESFile(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_uint_TESFile(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_uint_TESFile

// @f4 0x1401349a0
namespace ns_BSTScatterTableBase_dtor_uint_ENUM_FORM_ID {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSTScatterTableKernel_NoOpFunctor_uint_ENUM_FORM_ID(void* key, void* val);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void BSTScatterTableBase_dtor_uint_ENUM_FORM_ID(uint8_t* self) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 8) != nullptr) {
                BSTScatterTableKernel_NoOpFunctor_uint_ENUM_FORM_ID(table, table + 4);
                *reinterpret_cast<void**>(table + 8) = nullptr;
            }
            table += 0x10;
        }
        HeapFree(*reinterpret_cast<void**>(self + 0x20));
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
        return;
    }
    *reinterpret_cast<uint64_t*>(self + 4) = 0;
    *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_uint_ENUM_FORM_ID

// @f4 0x140134ad0
namespace ns_BSTSmartPointer_BSFile_PageCache_BSTSmartPointerIntrusiveRefCount_dtor {
struct MemoryManager;

// Reference-counted object; the count is its first field.
struct RefCountedBlock
{
    long refCount;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSFile_PageCache_dtor(RefCountedBlock* block);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Pointer to a counted block.
struct RefCountedBlockPointer
{
    RefCountedBlock* block;
};

// Releases the pointer: the last reference destroys the block and returns its memory to the heap.
void BSTSmartPointer_BSFile_PageCache_BSTSmartPointerIntrusiveRefCount_dtor(RefCountedBlockPointer* pointer)
{
    RefCountedBlock* block = pointer->block;
    if (block && _InterlockedDecrement(&block->refCount) == 0)
    {
        BSFile_PageCache_dtor(block);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
}
}   // namespace ns_BSTSmartPointer_BSFile_PageCache_BSTSmartPointerIntrusiveRefCount_dtor

// @f4 0x140134b50
namespace ns_NiTMap_unsigned_int_TESFile_dtor {
// NiTMap<unsigned int, TESFile*> (Gamebryo hash map; hash table at +0x10).  src: RTTI
struct NiTMap_unsignedint_TESFile {
    const void* const* vtable;
    uint32_t m_uiHashSize;
    void** m_ppkHashTable;
};

// vtables of NiTMap and of its NiTMapBase (src: RTTI)
extern const void* const NiTMap_unsigned_int_TESFile_vftable[];
extern const void* const NiTMapBase_vftable_uint_TESFile[];
// RemoveAll of this map type
void NiTMapBase_RemoveAll_uint_TESFile(NiTMap_unsignedint_TESFile* map);
// NiFree
void NiFree_NiMemoryDefines(void* memory);

// src: RTTI: destructor of NiTMap<unsigned int, TESFile*> (NiTMapBase destructor inlined)
void DestroyNiTMap_unsignedint_TESFile(NiTMap_unsignedint_TESFile* map)
{
    map->vtable = NiTMap_unsigned_int_TESFile_vftable;
    NiTMapBase_RemoveAll_uint_TESFile(map);
    map->vtable = NiTMapBase_vftable_uint_TESFile;
    NiTMapBase_RemoveAll_uint_TESFile(map);
    NiFree_NiMemoryDefines(map->m_ppkHashTable);
}
}   // namespace ns_NiTMap_unsigned_int_TESFile_dtor

// @f4 0x140134b90
namespace ns_NiTMapBase_dtor_uint_TESFile {
extern void* NiTMapBase_vftable_uint_TESFile[];
void ClearVirtualHashChains(void* apThis);
void NiFree(void* apMemory);

void NiTMapBase_dtor_uint_TESFile(void** apThis)
{
	*apThis = NiTMapBase_vftable_uint_TESFile;
	ClearVirtualHashChains(apThis);
	NiFree(apThis[2]);
}
}   // namespace ns_NiTMapBase_dtor_uint_TESFile

// @f4 0x140134c20
namespace ns_BSSimpleList_char_scalar_deleting_dtor_TESFile {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);
extern void BSSimpleList_char_RemoveAll_TESFile(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls* BSSimpleList_char_scalar_deleting_dtor_TESFile(int flags);
};

Cls* Cls::BSSimpleList_char_scalar_deleting_dtor_TESFile(int flags)
{
    BSSimpleList_char_RemoveAll_TESFile(this, 0, 0);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSSimpleList_char_scalar_deleting_dtor_TESFile

// @f4 0x140134c80
namespace ns_BSSimpleList_ULARGE_INTEGER_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);
extern void BSSimpleList_ULARGE_INTEGER_RemoveAll(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls* BSSimpleList_ULARGE_INTEGER_scalar_deleting_dtor(int flags);
};

Cls* Cls::BSSimpleList_ULARGE_INTEGER_scalar_deleting_dtor(int flags)
{
    BSSimpleList_ULARGE_INTEGER_RemoveAll(this, 0, 0);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSSimpleList_ULARGE_INTEGER_scalar_deleting_dtor

// @f4 0x140134ce0
namespace ns_BSSimpleList_FORM_GROUP_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);
extern void BSSimpleList_FORM_GROUP_RemoveAll(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls* BSSimpleList_FORM_GROUP_scalar_deleting_dtor(int flags);
};

Cls* Cls::BSSimpleList_FORM_GROUP_scalar_deleting_dtor(int flags)
{
    BSSimpleList_FORM_GROUP_RemoveAll(this, 0, 0);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSSimpleList_FORM_GROUP_scalar_deleting_dtor

// @f4 0x140134d40
namespace ns_BSTArray_scalar_deleting_dtor_TESFile {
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
void* BSTArray_scalar_deleting_dtor_TESFile(ArrayObject* object, uint32_t flags)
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
}   // namespace ns_BSTArray_scalar_deleting_dtor_TESFile

// @f4 0x140134dc0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESFile_BSTScatterTableDefaultKVStorage {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<uint, TESFile*>: one slot of the hash table.
struct UintTESFileEntry {
    uint32_t key;
    void* value;
    UintTESFileEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintTESFileEntry* BSTScatterTableEntry_scalar_deleting_dtor_TESFile_BSTScatterTableDefaultKVStorage(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintTESFileEntry* UintTESFileEntry::BSTScatterTableEntry_scalar_deleting_dtor_TESFile_BSTScatterTableDefaultKVStorage(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESFile_BSTScatterTableDefaultKVStorage

// @f4 0x140134e10
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_ENUM_FORM_ID_BSTScatterTableDefaultKVStorage {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<uint, ENUM_FORM_ID>: one slot of the hash table.
struct UintENUM_FORM_IDEntry {
    uint32_t key;
    uint32_t value;
    UintENUM_FORM_IDEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintENUM_FORM_IDEntry* BSTScatterTableEntry_scalar_deleting_dtor_ENUM_FORM_ID_BSTScatterTableDefaultKVStorage(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintENUM_FORM_IDEntry* UintENUM_FORM_IDEntry::BSTScatterTableEntry_scalar_deleting_dtor_ENUM_FORM_ID_BSTScatterTableDefaultKVStorage(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_ENUM_FORM_ID_BSTScatterTableDefaultKVStorage

// @f4 0x140134e60
namespace ns_NiTArray_scalar_deleting_dtor_NiTMallocInterface {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void NiFree_NiMemoryDefines(void* allocation) throw();
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

template <class T>
class NiTMallocInterface;

template <class T, class Allocator>
class NiTArray
{
    T* elements;

public:
    virtual ~NiTArray() throw() { NiFree_NiMemoryDefines(elements); }
    NiTArray* NiTArray_scalar_deleting_dtor_NiTMallocInterface(uint32_t flags);
};

template <>
NiTArray<uint32_t, NiTMallocInterface<uint32_t> >*
NiTArray<uint32_t, NiTMallocInterface<uint32_t> >::NiTArray_scalar_deleting_dtor_NiTMallocInterface(uint32_t flags)
{
    this->NiTArray::~NiTArray();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_NiTArray_scalar_deleting_dtor_NiTMallocInterface

// @f4 0x140134ed0
namespace ns_NiTMap_unsigned_int_TESFile_scalar_deleting_dtor {
void NiTMapBase_RemoveAll_uint_TESFile(void* map);
void NiFree_NiMemoryDefines(void* storage);
extern const void* const NiTMap_unsigned_int_TESFile_vftable[];
extern const void* const NiTMapBase_vftable_uint_TESFile[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI NiTMapUnsignedIntTESFile; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiTMapUnsignedIntTESFile(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = NiTMap_unsigned_int_TESFile_vftable;
    NiTMapBase_RemoveAll_uint_TESFile(object);
    *static_cast<const void* const**>(object) = NiTMapBase_vftable_uint_TESFile;
    NiTMapBase_RemoveAll_uint_TESFile(object);
    NiFree_NiMemoryDefines(*reinterpret_cast<void**>(static_cast<unsigned char*>(object) + 0x10));
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_NiTMap_unsigned_int_TESFile_scalar_deleting_dtor

// @f4 0x140134f50
namespace ns_NiTMapBase_scalar_deleting_dtor_DFALL_TESFile {
void NiTMapBase_RemoveAll_uint_TESFile(void* map);
void NiFree_NiMemoryDefines(void* storage);
extern const void* const NiTMapBase_vftable_uint_TESFile[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI NiTMapBaseDFALLNiTMapItemUnsignedIntTESFileUnsignedIntTESFile; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiTMapBaseDFALLNiTMapItemUnsignedIntTESFileUnsignedIntTESFile(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = NiTMapBase_vftable_uint_TESFile;
    NiTMapBase_RemoveAll_uint_TESFile(object);
    NiFree_NiMemoryDefines(*reinterpret_cast<void**>(static_cast<unsigned char*>(object) + 0x10));
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_NiTMapBase_scalar_deleting_dtor_DFALL_TESFile

// @f4 0x140134fc0
namespace ns_NiTPrimitiveArray_unsigned_int_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t NiTArray_unsigned_int_NiTMallocInterface_unsigned_int_vftable[];
void NiFree_NiMemoryDefines(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* NiTPrimitiveArray_unsigned_int_scalar_deleting_dtor(void** self, uint32_t flags) {
    self[0] = NiTArray_unsigned_int_NiTMallocInterface_unsigned_int_vftable;
    NiFree_NiMemoryDefines(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_NiTPrimitiveArray_unsigned_int_scalar_deleting_dtor

// @f4 0x140135030
namespace ns_BSFile_PageCache_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSFile_PageCache_dtor(void* object);

void* BSFile_PageCache_scalar_deleting_dtor(void* object, unsigned int flags)
{
    BSFile_PageCache_dtor(object);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSFile_PageCache_scalar_deleting_dtor

// @f4 0x1401350a0
namespace ns_BSTArray_TESFile_InteriorCellOffsetDataStruct_BSTArrayHeapAllocator_Add {
// TESFile::InteriorCellOffsetDataStruct
struct TESFile_InteriorCellOffsetDataStruct {
    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
};

// BSTArray<TESFile::InteriorCellOffsetDataStruct, BSTArrayHeapAllocator>
struct TESFile_InteriorCellOffsetDataStructArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const TESFile_InteriorCellOffsetDataStruct& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t TESFile_InteriorCellOffsetDataStructArray::Add(const TESFile_InteriorCellOffsetDataStruct& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESFile_InteriorCellOffsetDataStruct));
    if (index != (uint32_t)-1) {
        new (&static_cast<TESFile_InteriorCellOffsetDataStruct*>(data)[index]) TESFile_InteriorCellOffsetDataStruct(item);
    }
    return index;
}
}   // namespace ns_BSTArray_TESFile_InteriorCellOffsetDataStruct_BSTArrayHeapAllocator_Add

// @f4 0x140135120
namespace ns_BSSimpleList_FORM_GROUP_AddHead {
// Chain link: a stored value and the next link.
struct ValueChainNode {
    ValueChainNode(void* initialValue) {
        next = 0;
        value = initialValue;
    }
    void* value;
    ValueChainNode* next;
};


extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_FORM_GROUP_AddHead(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}
}   // namespace ns_BSSimpleList_FORM_GROUP_AddHead

// @f4 0x1401351c0
namespace ns_BSSimpleList_char_AddTail {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// BSSimpleList<T*> node: the item and the next node.
struct ListNode {
    explicit ListNode(void* const& value)
    {
        void* copy = value;
        next = NULL;
        item = copy;
    }

    void* item;               // 00
    ListNode* next;  // 08

    void BSSimpleList_char_AddTail(void* const& value, ListNode* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode::BSSimpleList_char_AddTail(void* const& value, ListNode* (*createNode)(void* value, void* context), void* context)
{
    if (value == NULL)
    {
        return;
    }
    ListNode* node = this;
    while (node->next != NULL)
    {
        node = node->next;
    }
    if (node->item != NULL)
    {
        if (createNode != NULL)
        {
            node->next = createNode(value, context);
            return;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(ListNode), 0, false);
        node->next = memory ? new (memory) ListNode(value) : NULL;
        return;
    }
    node->item = value;
}
}   // namespace ns_BSSimpleList_char_AddTail

// @f4 0x140135290
namespace ns_BSSimpleList_ULARGE_INTEGER_AddTail {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// BSSimpleList<T*> node: the item and the next node.
struct ListNode {
    explicit ListNode(void* const& value)
    {
        void* copy = value;
        next = NULL;
        item = copy;
    }

    void* item;               // 00
    ListNode* next;  // 08

    void BSSimpleList_ULARGE_INTEGER_AddTail(void* const& value, ListNode* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode::BSSimpleList_ULARGE_INTEGER_AddTail(void* const& value, ListNode* (*createNode)(void* value, void* context), void* context)
{
    if (value == NULL)
    {
        return;
    }
    ListNode* node = this;
    while (node->next != NULL)
    {
        node = node->next;
    }
    if (node->item != NULL)
    {
        if (createNode != NULL)
        {
            node->next = createNode(value, context);
            return;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(ListNode), 0, false);
        node->next = memory ? new (memory) ListNode(value) : NULL;
        return;
    }
    node->item = value;
}
}   // namespace ns_BSSimpleList_ULARGE_INTEGER_AddTail

// @f4 0x140135360
namespace ns_BSTArray_AddUninitialized_InteriorCellOffsetDataStruct {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized_TESFile();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_TESFile()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 12);
}
}   // namespace ns_BSTArray_AddUninitialized_InteriorCellOffsetDataStruct

// @f4 0x1401353a0
namespace ns_BSTScatterTableHeapAllocator_Allocate_TESFile_BSTScatterTableDefaultKVStorage {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<uint, TESFile*>: one slot of the hash table.
struct UintTESFileEntry {
    uint32_t key;
    void* value;
    UintTESFileEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, TESFile*>>
struct UintTESFileEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_TESFile_BSTScatterTableDefaultKVStorage(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintTESFileEntryAllocator::BSTScatterTableHeapAllocator_Allocate_TESFile_BSTScatterTableDefaultKVStorage(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(UintTESFileEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TESFile_BSTScatterTableDefaultKVStorage

// @f4 0x1401353f0
namespace ns_BSTScatterTableHeapAllocator_Allocate_ENUM_FORM_ID_BSTScatterTableDefaultKVStorage {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_ENUM_FORM_ID_BSTScatterTableDefaultKVStorage(void*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, static_cast<uint64_t>(count) * 16, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_ENUM_FORM_ID_BSTScatterTableDefaultKVStorage

// @f4 0x140135440
namespace ns_DFALL_NiTMapItem_unsigned_int_TESFile_Allocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* DFALL_NiTMapItem_unsigned_int_TESFile_Allocate()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 24, 0, false);
}
}   // namespace ns_DFALL_NiTMapItem_unsigned_int_TESFile_Allocate

// @f4 0x140135490
namespace ns_BSFileTimeToLocalSystemTime {
// Win32 time structures and the two conversion routines.
struct FILETIME
{
    uint32_t dwLowDateTime;   // 0x00
    uint32_t dwHighDateTime;  // 0x04
};

struct SYSTEMTIME
{
    uint16_t wYear;          // 0x00
    uint16_t wMonth;         // 0x02
    uint16_t wDayOfWeek;     // 0x04
    uint16_t wDay;           // 0x06
    uint16_t wHour;          // 0x08
    uint16_t wMinute;        // 0x0a
    uint16_t wSecond;        // 0x0c
    uint16_t wMilliseconds;  // 0x0e
};

extern "C" __declspec(dllimport) int FileTimeToLocalFileTime(const FILETIME* fileTime, FILETIME* localTime);
extern "C" __declspec(dllimport) int FileTimeToSystemTime(const FILETIME* fileTime, SYSTEMTIME* systemTime);

// Converts a UTC file time to local system time.
extern "C" int BSFileTimeToLocalSystemTime(SYSTEMTIME* result, const FILETIME* fileTime)
{
    FILETIME localTime;
    FileTimeToLocalFileTime(fileTime, &localTime);
    return FileTimeToSystemTime(&localTime, result);
}
}   // namespace ns_BSFileTimeToLocalSystemTime

// @f4 0x1401354c0
namespace ns_BSTArray_Clear_TESFile {
struct TESFile_InteriorCellOffsetDataStruct;  // TESFile::InteriorCellOffsetDataStruct

// BSTArray<TESFile::InteriorCellOffsetDataStruct, BSTArrayHeapAllocator>
struct TESFile_InteriorCellOffsetDataStructArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESFile_InteriorCellOffsetDataStructArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_TESFile

// @f4 0x140135530
namespace ns_NiTMapBase_ClearValue_uint_TESFile {
class TESFile;
template <class Key, class Value> class NiTMapItem;
template <class Item> class DFALL;
template <class Allocator, class Key, class Value> class NiTMapBase;

typedef NiTMapItem<unsigned int, TESFile*> FileMapItem;
typedef NiTMapBase<DFALL<FileMapItem>, unsigned int, TESFile*> FileMapBase;

// src: RTTI and CommonLibF4, NiTMapBase::clear_value, slot 4.
extern "C" void NiTMapBase_ClearValue_uint_TESFile(FileMapBase*, FileMapItem*)
{
}
}   // namespace ns_NiTMapBase_ClearValue_uint_TESFile

// @f4 0x140135540
namespace ns_BSTScatterTableKernel_ConstructEntry_TESFile {
void BSTScatterTableKernel_ConstructEntry_TESFile(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    if (apArg1 != nullptr)
    {
        int value = *(int*)apArg3;
        *(int*)apArg1 = value;

        void* ptr1 = *(void**)apArg4;
        *(void**)((uint8_t*)apArg1 + 8) = ptr1;
        *(void**)((uint8_t*)apArg1 + 0x10) = apArg2;
    }
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_TESFile

// @f4 0x140135560
namespace ns_BSTScatterTableKernel_ConstructEntry_ENUM_FORM_ID {
struct PairEntry
{
    uint32_t first;
    uint32_t second;
    uint64_t data;
};

void BSTScatterTableKernel_ConstructEntry_ENUM_FORM_ID(PairEntry* dest, uint64_t data, uint32_t* srcFirst, uint32_t* srcSecond)
{
    if (dest == 0)
        return;
    dest->first = *srcFirst;
    dest->second = *srcSecond;
    dest->data = data;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_ENUM_FORM_ID

// @f4 0x140135580
namespace ns_BSTScatterTableHeapAllocator_Deallocate_uint_TESFile {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


void BSTScatterTableHeapAllocator_Deallocate_uint_TESFile(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_uint_TESFile

// @f4 0x1401355c0
namespace ns_BSTScatterTableHeapAllocator_Deallocate_uint_ENUM_FORM_ID {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


void BSTScatterTableHeapAllocator_Deallocate_uint_ENUM_FORM_ID(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_uint_ENUM_FORM_ID

// @f4 0x140135600
namespace ns_DFALL_NiTMapItem_unsigned_int_TESFile_Deallocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


void DFALL_NiTMapItem_unsigned_int_TESFile_Deallocate(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_DFALL_NiTMapItem_unsigned_int_TESFile_Deallocate

// @f4 0x140135650
namespace ns_NiTMap_unsigned_int_TESFile_DeleteItem {
// The global allocator instance and its one-time initialization state.
extern "C" {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* block, int flags);
}

// Stand-in for an allocated map item; the field at 0x10 holds the stored value.
struct AllocNode {
    void* unk00;
    void* unk08;
    void* unk10;
};

// NiTMap<IPointer, TESFile*>::FreeItem, virtual slot 6: clear the item's value and release it.
// src: RTTI vtable ??_7?$NiTMap@IPEAVTESFile@@@@6B@ (slot 6 = this address); reasoned name from the
// NiTMapBase AllocItem/FreeItem interface, where the neighbouring slot allocates a 0x18-byte item.
void FreeMapItem(void*, AllocNode* node)
{
    node->unk10 = nullptr;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
}
}   // namespace ns_NiTMap_unsigned_int_TESFile_DeleteItem

// @f4 0x140135710
namespace ns_BSTScatterTableKernel_GetAt_TESFile_2 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_TESFile_2(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_TESFile_2(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESFile_2

// @f4 0x1401357d0
namespace ns_NiTMapBase_GetAt_uint_TESFile {
// src: New Vegas Hash-map lookup by key reference.

struct CombatThreatRecord
{
    void* m_pThreatActor;
    float fRadius;
    void* m_fStartTime;
};

struct NiTMapItem
{
    NiTMapItem* pkNext;
    unsigned int uiHash;
    CombatThreatRecord* pkData;
};

struct NiTMapBase
{
    int m_uiHashSize;
    NiTMapItem** m_ppkHashTable;
    virtual ~NiTMapBase();
    virtual unsigned int __thiscall GetHash(unsigned int key);
    virtual bool __thiscall Matches(unsigned int key, unsigned int uiHash);
    bool __thiscall Lookup(unsigned int key, CombatThreatRecord*& value);
};


bool __thiscall NiTMapBase::Lookup(unsigned int key, CombatThreatRecord*& value)
{
    NiTMapItem* item;
    unsigned int index = GetHash(key);
    item = m_ppkHashTable[index];
    while (item)
    {
        if (Matches(key, item->uiHash))
        {
            value = item->pkData;
            return true;
        }
        item = item->pkNext;
    }
    return false;
}
}   // namespace ns_NiTMapBase_GetAt_uint_TESFile

// @f4 0x140135850
namespace ns_BSTScatterTableBase_GetAtImpl_uint_TESFile {
void BSCRC32_GenerateCRC_2(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry* next;
};

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry* sentinel;
    uint64_t unk18;
    HashMapEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_uint_TESFile(const HashMap* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, a_key, 0);

    const HashMapEntry* found = 0;
    if (a_map->entries) {
        const HashMapEntry* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_uint_TESFile

// @f4 0x1401358e0
namespace ns_BSTScatterTableBase_GetAtImpl_ENUM_FORM_ID {
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_ENUM_FORM_ID(const void* table, const uint32_t* key, uint32_t* outValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x20);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 4);
        const uint8_t* entry = entries + (static_cast<size_t>(hash & (capacity - 1)) << 4);
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 8) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 8);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint32_t*>(found + 4);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_ENUM_FORM_ID

// @f4 0x140135a10
namespace ns_BSSystemFile_GetInfo {
extern "C" {

    int32_t BSSystemFile_DoGetInfo();
}

void BSSystemFile_GetInfo(int32_t* out_val) {
    int32_t result = BSSystemFile_DoGetInfo();


    out_val[0] &= 0x80000000;


    out_val[0] |= result;
}
}   // namespace ns_BSSystemFile_GetInfo

// @f4 0x140135a70
namespace ns_BSTScatterTableKernel_GetNewEntry_uint_TESFile {
// BSTScatterTableEntry<uint, TESFile*>: one slot of the hash table.
struct UintTESFileEntry {
    uint32_t key;
    void* value;
    UintTESFileEntry* next;
};

// BSTScatterTableKernel for keys uint and values TESFile*: the counts of a hash table.
struct UintTESFileEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintTESFileEntry* BSTScatterTableKernel_GetNewEntry_uint_TESFile(UintTESFileEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintTESFileEntry* UintTESFileEntryKernel::BSTScatterTableKernel_GetNewEntry_uint_TESFile(UintTESFileEntry* entries)
{
    UintTESFileEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_uint_TESFile

// @f4 0x140135ad0
namespace ns_BSTScatterTableKernel_GetNewEntry_uint_ENUM_FORM_ID {
struct HashEntry
{
    uint64_t value;     // 00
    HashEntry* next;    // 08
};

struct HashTable
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry* BSTScatterTableKernel_GetNewEntry_uint_ENUM_FORM_ID(HashTable* table, HashEntry* entries)
{
    HashEntry* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_uint_ENUM_FORM_ID

// @f4 0x140135b20
namespace ns_BSSimpleList_ULARGE_INTEGER_GetNext {
struct Holder
{
    void* unk00;
    void* unk08;
};

void* BSSimpleList_ULARGE_INTEGER_GetNext(Holder* self)
{
    return self->unk08;
}
}   // namespace ns_BSSimpleList_ULARGE_INTEGER_GetNext

// @f4 0x140135b30
namespace ns_BSSimpleList_FORM_GROUP_GetNext {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BSSimpleList_FORM_GROUP_GetNext(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_BSSimpleList_FORM_GROUP_GetNext

// @f4 0x140135b40
namespace ns_NiTMapBase_GetNext_uint_TESFile {
// src: New Vegas Hash-map iterator advance and key/value output reference.
struct MapEntry
{
    MapEntry* next;
    unsigned int key;
    void* value;
};
struct PointerMap
{
    virtual void unknownVirtual();
    virtual unsigned int GetBucket(unsigned int key);
    unsigned int bucketCount;
    MapEntry** buckets;
    void __thiscall GetNext(MapEntry** position, unsigned int* outKey, void** outValue);
};
void PointerMap::GetNext(MapEntry** position, unsigned int* outKey, void** outValue)
{
    unsigned int bucket;
    {
        MapEntry* current = *position;
        *outKey = current->key;
        *outValue = current->value;
        if (current->next != 0)
        {
            *position = current->next;
        }
        else
        {
            bucket = GetBucket(current->key);
            ++bucket;
            for (; bucket < bucketCount; ++bucket)
            {
                current = buckets[bucket];
                if (current != 0)
                {
                    *position = current;
                    return;
                }
            }
            *position = 0;
        }
    }
}
}   // namespace ns_NiTMapBase_GetNext_uint_TESFile

// @f4 0x140135d00
namespace ns_NiTMapBase_IsKeysEqual_uint_TESFile {
bool NiTMapBase_IsKeysEqual_uint_TESFile(const void* context, unsigned int left, unsigned int right)
{
    return left == right;
}
}   // namespace ns_NiTMapBase_IsKeysEqual_uint_TESFile

// @f4 0x140135d10
namespace ns_NiTMapBase_KeyToHashIndex_uint_TESFile {
struct HashTable {
    uint64_t unk00;
    uint32_t capacity;
};

// NiTMapBase_KeyToHashIndex_uint_TESFile: maps a key to a bucket index.  src: reasoned name (placeholder kept)
uint32_t NiTMapBase_KeyToHashIndex_uint_TESFile(HashTable* table, uint32_t key)
{
    return (uint32_t)((uint64_t)key % table->capacity);
}
}   // namespace ns_NiTMapBase_KeyToHashIndex_uint_TESFile

// @f4 0x140135d20
namespace ns_FileFinder_Locate {
uint64_t FileFinder_Exist(uint64_t, uint64_t, uint64_t, uint32_t, uint32_t);

extern uint64_t FileFinder_pFinder;

uint64_t FileFinder_Locate(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = FileFinder_pFinder;
    if (!(value1 == 0)) {
        const uint64_t callResult1 = FileFinder_Exist(value1, arg1, arg2, static_cast<uint32_t>(arg3), static_cast<uint32_t>(arg4));
        return callResult1;
    }
    return static_cast<uint64_t>(0);
}
}   // namespace ns_FileFinder_Locate

// @f4 0x140135d60
namespace ns_NiTMap_unsigned_int_TESFile_NewItem {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

class TESFile;
template <class Key, class Value>
class NiTMap;

template <class Key, class Value>
class NiTMapItem {
public:
    NiTMapItem* next;
    Key first;
    Value second;
};

// src: RTTI and modding community, map item allocation.
NiTMapItem<uint32_t, TESFile*>* NiTMap_unsigned_int_TESFile_NewItem(NiTMap<uint32_t, TESFile*>*)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return static_cast<NiTMapItem<uint32_t, TESFile*>*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(NiTMapItem<uint32_t, TESFile*>), 0, false));
}
}   // namespace ns_NiTMap_unsigned_int_TESFile_NewItem

// @f4 0x140135da0
namespace ns_BSTScatterTableKernel_NoOpFunctor_uint_TESFile {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_uint_TESFile()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_uint_TESFile

// @f4 0x140135db0
namespace ns_BSTScatterTableKernel_NoOpFunctor_uint_ENUM_FORM_ID {
void BSTScatterTableKernel_NoOpFunctor_uint_ENUM_FORM_ID()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_uint_ENUM_FORM_ID

// @f4 0x140135dc0
namespace ns_BSTSingletonExplicit_TESPageCache_QInitialized {
extern void* BSTSingletonExplicit_TESPageCache_QinstancePtr_pInstanceS;

bool BSTSingletonExplicit_TESPageCache_QInitialized()
{
    return BSTSingletonExplicit_TESPageCache_QinstancePtr_pInstanceS != 0;
}
}   // namespace ns_BSTSingletonExplicit_TESPageCache_QInitialized

// @f4 0x140135dd0
namespace ns_BSTSingletonExplicit_TESPageCache_QInstance {
// A global singleton pointer.
extern void* BSTSingletonExplicit_TESPageCache_QinstancePtr_pInstanceS;

// Returns the singleton stored at BSTSingletonExplicit_TESPageCache_QinstancePtr_pInstanceS.
void* BSTSingletonExplicit_TESPageCache_QInstance()
{
    return BSTSingletonExplicit_TESPageCache_QinstancePtr_pInstanceS;
}
}   // namespace ns_BSTSingletonExplicit_TESPageCache_QInstance

// @f4 0x140135de0
namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_TESFile_QKey {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_unsigned_int_TESFile_QKey(void* self) { return self; }
}   // namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_TESFile_QKey

// @f4 0x140135df0
namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_ENUM_FORM_ID_QKey {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_unsigned_int_ENUM_FORM_ID_QKey(void* self) { return self; }
}   // namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_ENUM_FORM_ID_QKey

// @f4 0x140135e00
namespace ns_BSTScatterTableEntry_QKey_uint_TESFile {
// Returns the object itself.
void* BSTScatterTableEntry_QKey_uint_TESFile(void* self) { return self; }
}   // namespace ns_BSTScatterTableEntry_QKey_uint_TESFile

// @f4 0x140135e10
namespace ns_BSTScatterTableEntry_QKey_ENUM_FORM_ID {
// Returns the object itself.
void* BSTScatterTableEntry_QKey_ENUM_FORM_ID(void* self) { return self; }
}   // namespace ns_BSTScatterTableEntry_QKey_ENUM_FORM_ID

// @f4 0x140135e20
namespace ns_BSTHashMapBase_QSize_TESFile {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize_TESFile(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace ns_BSTHashMapBase_QSize_TESFile

// @f4 0x140135e30
namespace ns_BSTScatterTableBase_QSizeImpl_TESFile {
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_TESFile(const Record* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_TESFile

// @f4 0x140135e40
namespace ns_BSTScatterTableKernel_QTerminatorAddr_uint_TESFile {
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_uint_TESFile[];

void* BSTScatterTableKernel_QTerminatorAddr_uint_TESFile()
{
    return BSTScatterTableKernel_deadbeef_uint_TESFile;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_uint_TESFile

// @f4 0x140135e50
namespace ns_BSTScatterTableKernel_QTerminatorAddr_ENUM_FORM_ID {
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_uint_ENUM_FORM_ID[];

void* BSTScatterTableKernel_QTerminatorAddr_ENUM_FORM_ID()
{
    return BSTScatterTableKernel_deadbeef_uint_ENUM_FORM_ID;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_ENUM_FORM_ID

// @f4 0x140135e60
namespace ns_BSFile_QTrueFilePos {
struct Obj {
    char m_pad_0x0[0x180];
    void* m_value;
};

void* BSFile_QTrueFilePos(Obj* self) { return self->m_value; }
}   // namespace ns_BSFile_QTrueFilePos

// @f4 0x140135e70
namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_TESFile_QValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_unsigned_int_TESFile_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_TESFile_QValue

// @f4 0x140135e80
namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_ENUM_FORM_ID_QValue {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* BSTScatterTableDefaultKVStorage_unsigned_int_ENUM_FORM_ID_QValue(UnkObject* self) {
    return &self->unk04;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_ENUM_FORM_ID_QValue

// @f4 0x140135e90
namespace ns_BSTScatterTableEntry_QValue_uint_TESFile {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_uint_TESFile(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_uint_TESFile

// @f4 0x140135ea0
namespace ns_BSTScatterTableEntry_QValue_uint_ENUM_FORM_ID {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* BSTScatterTableEntry_QValue_uint_ENUM_FORM_ID(UnkObject* self) {
    return &self->unk04;
}
}   // namespace ns_BSTScatterTableEntry_QValue_uint_ENUM_FORM_ID

// @f4 0x140135eb0
namespace ns_BSTSingletonExplicit_TESPageCache_QinstancePtr {
// src: reasoned name

extern unsigned char BSTSingletonExplicit_TESPageCache_QinstancePtr_pInstanceS[];

void* BSTSingletonExplicit_TESPageCache_QinstancePtr()
{
    return BSTSingletonExplicit_TESPageCache_QinstancePtr_pInstanceS;
}
}   // namespace ns_BSTSingletonExplicit_TESPageCache_QinstancePtr

// @f4 0x140135ec0
namespace ns_NiBinaryStream_Read {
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

void NiBinaryStream_Read(void* self) {
    VTable* vtable = *(VTable**)self;
    uint64_t result = vtable->func_0x28(self);
    uint64_t* field_ptr = (uint64_t*)((uint8_t*)self + 8);
    *field_ptr += result;
}
}   // namespace ns_NiBinaryStream_Read

// @f4 0x140135ee0
namespace ns_MemoryManager_Reallocate_TESFile {
void MemoryManager_Reallocate_uint(unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned char);

void MemoryManager_Reallocate_TESFile(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	MemoryManager_Reallocate_uint(auiArg0, auiArg1, auiArg2, 0, 0);
}
}   // namespace ns_MemoryManager_Reallocate_TESFile

// @f4 0x140135f00
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_uint_TESFile {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_TESFile_BSTScatterTableHeapAllocator(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash_uint_TESFile(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_TESFile_BSTScatterTableHeapAllocator(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_uint_TESFile
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140136010
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_uint_ENUM_FORM_ID {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_ENUM_FORM_ID_BSTScatterTableHeapAllocator(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash_uint_ENUM_FORM_ID(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 8> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_ENUM_FORM_ID_BSTScatterTableHeapAllocator(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_uint_ENUM_FORM_ID
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140136120
namespace ns_BSTSmartPointerIntrusiveRefCount_BSFile_PageCache_Release {
struct MemoryManager;

// Reference-counted object; the count is its first field.
struct RefCountedBlock
{
    long refCount;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSFile_PageCache_dtor(RefCountedBlock* block);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Drops one reference; the last one destroys the block and returns its memory to the heap.
void BSTSmartPointerIntrusiveRefCount_BSFile_PageCache_Release(RefCountedBlock* block)
{
    if (block && _InterlockedDecrement(&block->refCount) == 0)
    {
        BSFile_PageCache_dtor(block);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_BSFile_PageCache_Release

// @f4 0x140136170
namespace ns_BSSimpleList_char_Remove {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

// Singly linked list whose first node is stored inline in the list.
struct ListNode
{
    void* item;
    ListNode* next;
};

typedef void (*NodeDeleter)(ListNode* node, void* context);

void BSSimpleList_char_RemoveAll_TESFile(ListNode* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void BSSimpleList_char_Remove(ListNode* list, void* const* item, NodeDeleter deleter, void* context)
{
    void* value = *item;
    if (!value)
        return;
    ListNode* second = list->next;
    if (!second && !list->item)
        return;
    ListNode* prev = list;
    ListNode* node = list;
    do {
        if (node->item == value)
            break;
        prev = node;
        node = node->next;
    } while (node);
    if (!node)
        return;
    if (node == list) {
        if (second) {
            list->next = second->next;
            list->item = second->item;
            second->next = 0;
            if (deleter)
                deleter(second, context);
            else
            {
                BSSimpleList_char_RemoveAll_TESFile(second, 0);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, second, false);
            }
        } else {
            list->item = 0;
        }
    } else {
        prev->next = node->next;
        node->next = 0;
        if (deleter)
            deleter(node, context);
        else
        {
            BSSimpleList_char_RemoveAll_TESFile(node, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
        }
    }
}
}   // namespace ns_BSSimpleList_char_Remove

// @f4 0x1401362a0
namespace ns_BSSimpleList_ULARGE_INTEGER_Remove {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

// Singly linked list whose first node is stored inline in the list.
struct ListNode
{
    void* item;
    ListNode* next;
};

typedef void (*NodeDeleter)(ListNode* node, void* context);

void BSSimpleList_ULARGE_INTEGER_RemoveAll(ListNode* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void BSSimpleList_ULARGE_INTEGER_Remove(ListNode* list, void* const* item, NodeDeleter deleter, void* context)
{
    void* value = *item;
    if (!value)
        return;
    ListNode* second = list->next;
    if (!second && !list->item)
        return;
    ListNode* prev = list;
    ListNode* node = list;
    do {
        if (node->item == value)
            break;
        prev = node;
        node = node->next;
    } while (node);
    if (!node)
        return;
    if (node == list) {
        if (second) {
            list->next = second->next;
            list->item = second->item;
            second->next = 0;
            if (deleter)
                deleter(second, context);
            else
            {
                BSSimpleList_ULARGE_INTEGER_RemoveAll(second, 0);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, second, false);
            }
        } else {
            list->item = 0;
        }
    } else {
        prev->next = node->next;
        node->next = 0;
        if (deleter)
            deleter(node, context);
        else
        {
            BSSimpleList_ULARGE_INTEGER_RemoveAll(node, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
        }
    }
}
}   // namespace ns_BSSimpleList_ULARGE_INTEGER_Remove

// @f4 0x1401363d0
namespace ns_BSTHashMapBase_Remove_ENUM_FORM_ID {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_ENUM_FORM_ID(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_ENUM_FORM_ID(UnkOwner* a_this, const uint32_t* a_key)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_ENUM_FORM_ID(map, map->entries, hash, a_key, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_ENUM_FORM_ID

// @f4 0x140136420
namespace ns_BSTScatterTableKernel_Remove_ENUM_FORM_ID {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_ENUM_FORM_ID(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_ENUM_FORM_ID(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_ENUM_FORM_ID(self, a, b, c, scratch);
}
}   // namespace ns_BSTScatterTableKernel_Remove_ENUM_FORM_ID

// @f4 0x140136440
namespace ns_BSSimpleList_char_RemoveAll_TESFile {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void BSSimpleList_char_RemoveAll_TESFile(void** self, void (*fn)(void*, void*), void* ctx) {
    if (self[1] != nullptr) {
        void* next;
        do {
            void** node = static_cast<void**>(self[1]);
            next = node[1];
            node[1] = nullptr;
            if (fn != nullptr) {
                fn(self[1], ctx);
            } else {
                void* p = self[1];
                if (p != nullptr) {
                    BSSimpleList_char_RemoveAll_TESFile(static_cast<void**>(p), nullptr, nullptr);
                    HeapFree(p);
                }
            }
            self[1] = next;
        } while (next != nullptr);
    }
    self[0] = nullptr;
}
}   // namespace ns_BSSimpleList_char_RemoveAll_TESFile

// @f4 0x140136510
namespace ns_BSSimpleList_ULARGE_INTEGER_RemoveAll {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void BSSimpleList_ULARGE_INTEGER_RemoveAll(void** self, void (*fn)(void*, void*), void* ctx) {
    if (self[1] != nullptr) {
        void* next;
        do {
            void** node = static_cast<void**>(self[1]);
            next = node[1];
            node[1] = nullptr;
            if (fn != nullptr) {
                fn(self[1], ctx);
            } else {
                void* p = self[1];
                if (p != nullptr) {
                    BSSimpleList_ULARGE_INTEGER_RemoveAll(static_cast<void**>(p), nullptr, nullptr);
                    HeapFree(p);
                }
            }
            self[1] = next;
        } while (next != nullptr);
    }
    self[0] = nullptr;
}
}   // namespace ns_BSSimpleList_ULARGE_INTEGER_RemoveAll

// @f4 0x1401365e0
namespace ns_BSSimpleList_FORM_GROUP_RemoveAll {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void BSSimpleList_FORM_GROUP_RemoveAll(void** self, void (*fn)(void*, void*), void* ctx) {
    if (self[1] != nullptr) {
        void* next;
        do {
            void** node = static_cast<void**>(self[1]);
            next = node[1];
            node[1] = nullptr;
            if (fn != nullptr) {
                fn(self[1], ctx);
            } else {
                void* p = self[1];
                if (p != nullptr) {
                    BSSimpleList_FORM_GROUP_RemoveAll(static_cast<void**>(p), nullptr, nullptr);
                    HeapFree(p);
                }
            }
            self[1] = next;
        } while (next != nullptr);
    }
    self[0] = nullptr;
}
}   // namespace ns_BSSimpleList_FORM_GROUP_RemoveAll

// @f4 0x1401366b0
namespace ns_NiTMapBase_RemoveAll_uint_TESFile {
struct HashChainNode { HashChainNode* next; };
// src: reasoned name; unlinks, destroys and frees every node in a bucket table.
void ClearVirtualHashChains(void* table)
{
    char* state = static_cast<char*>(table);
    for (unsigned int index = 0; index < *reinterpret_cast<unsigned int*>(state + 8); ++index) {
        while ((*reinterpret_cast<HashChainNode***>(state + 0x10))[index]) {
            HashChainNode** buckets = *reinterpret_cast<HashChainNode***>(state + 0x10);
            HashChainNode* node = buckets[index];
            buckets[index] = node->next;
            typedef void (*DisposeNode)(void*, HashChainNode*);
            void** vtable = *static_cast<void***>(table);
            ((DisposeNode)vtable[4])(table, node);
            vtable = *static_cast<void***>(table);
            ((DisposeNode)vtable[6])(table, node);
        }
    }
    *reinterpret_cast<unsigned int*>(state + 0x18) = 0;
}
}   // namespace ns_NiTMapBase_RemoveAll_uint_TESFile

// @f4 0x140136760
namespace ns_NiTMapBase_RemoveAt_TESFile {
// src: New Vegas Hash-map removal by key reference.
struct RMapItem
{
    RMapItem* m_pkNext;
    unsigned int m_key;
};

class RMapBase
{
  public:
    virtual void v00();
    virtual unsigned int KeyToHashIndex(unsigned int key);
    virtual bool IsKeysEqual(unsigned int key1, unsigned int key2);
    virtual void v0C();
    virtual void ClearValue(RMapItem* pkItem);
    virtual void v14();
    virtual void DeleteItem(RMapItem* pkItem);

    unsigned int m_uiHashSize;
    RMapItem** m_ppkHashTable;
    unsigned int m_uiCount;

    bool RemoveKey(unsigned int key);
};


bool RMapBase::RemoveKey(unsigned int key)
{
    unsigned int uiIndex = KeyToHashIndex(key);
    RMapItem* pkItem = m_ppkHashTable[uiIndex];
    if (pkItem)
    {
        if (IsKeysEqual(key, pkItem->m_key))
        {
            m_ppkHashTable[uiIndex] = pkItem->m_pkNext;
            ClearValue(pkItem);
            DeleteItem(pkItem);
            m_uiCount--;
            return true;
        }
        else
        {
            RMapItem* pkPrev = pkItem;
            RMapItem* pkCurr = pkPrev->m_pkNext;
            while (pkCurr && !IsKeysEqual(key, pkCurr->m_key))
            {
                pkPrev = pkCurr;
                pkCurr = pkCurr->m_pkNext;
            }
            if (pkCurr)
            {
                pkPrev->m_pkNext = pkCurr->m_pkNext;
                ClearValue(pkCurr);
                DeleteItem(pkCurr);
                m_uiCount--;
                return true;
            }
        }
    }
    return false;
}
}   // namespace ns_NiTMapBase_RemoveAt_TESFile

// @f4 0x140136840
namespace ns_BSSimpleList_char_RemoveHead_TESFile {
struct MemoryManager;
struct ListNode
{
    void* value;
    ListNode* next;
};

typedef void (*ReleaseNode)(ListNode* node, void* context);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSSimpleList_char_RemoveAll_TESFile(ListNode* node, ReleaseNode release, void* context);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

void BSSimpleList_char_RemoveHead_TESFile(ListNode* head, ReleaseNode release, void* context)
{
    ListNode* removed = head->next;
    if (removed)
    {
        head->next = removed->next;
        head->value = removed->value;
        removed->next = 0;
        if (release)
            return release(removed, context);

        BSSimpleList_char_RemoveAll_TESFile(removed, 0, 0);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, removed, false);
    }
    head->value = 0;
}
}   // namespace ns_BSSimpleList_char_RemoveHead_TESFile

// @f4 0x1401368d0
namespace ns_BSSimpleList_ULARGE_INTEGER_RemoveHead {
struct ListNode
{
    void* item;
    ListNode* next;
};

// Hands out the first node's item and unlinks the node.
struct ItemList
{
    void* current;
    ListNode* head;
};

struct NodePool;

typedef void (*NodeCallback)(ListNode* node, void* context);

void BSSimpleList_ULARGE_INTEGER_RemoveAll(ListNode* node, int arg1, int arg2);
void MemoryManager_UpdateInitState(NodePool* pool, int* initState);
void MemoryManager_Deallocate(NodePool* pool, void* memory, int flags);

extern NodePool MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSSimpleList_ULARGE_INTEGER_RemoveHead(ItemList* list, NodeCallback callback, void* context)
{
    ListNode* node = list->head;
    if (node != NULL)
    {
        list->head = node->next;
        list->current = node->item;
        node->next = NULL;

        if (callback != NULL)
        {
            callback(node, context);
        }
        else
        {
            BSSimpleList_ULARGE_INTEGER_RemoveAll(node, 0, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
    }
    else
    {
        list->current = NULL;
    }
}
}   // namespace ns_BSSimpleList_ULARGE_INTEGER_RemoveHead

// @f4 0x140136960
namespace ns_BSSimpleList_FORM_GROUP_RemoveHead {
struct FORM_GROUP; // src: PDB 1.10.155

struct BSSimpleList_FORM_GROUP // src: PDB 1.10.155
{
    FORM_GROUP* m_item;           // offset 0
    BSSimpleList_FORM_GROUP* m_pkNext; // offset 8
};

typedef void (*DeallocateFn)(BSSimpleList_FORM_GROUP* list, void* arg);

// Forward declarations of callees
void BSSimpleList_FORM_GROUP_RemoveAll(BSSimpleList_FORM_GROUP* list, void* arg1, void* arg2);
void MemoryManager_Deallocate(void* pMemoryManager, void* ptr, int bUnknown);
void MemoryManager_UpdateInitState(char* pInitialized, int* pInitFence);

// Globals from disassembly (RIP-relative accesses)
// MemoryManager_Instance_cbuffer is the MemoryManager singleton buffer base
// MemoryManager_Instance_uiinitFence = MemoryManager_Instance_cbuffer + 0x480 (initFence field)
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSSimpleList_FORM_GROUP_RemoveHead(
    BSSimpleList_FORM_GROUP* list,
    DeallocateFn apDeallocateFn,
    void* apArg) // src: PDB 1.10.155
{
    BSSimpleList_FORM_GROUP* m_pkNext = list->m_pkNext;

    if (m_pkNext != nullptr)
    {
        list->m_pkNext = m_pkNext->m_pkNext;
        list->m_item = m_pkNext->m_item;
        m_pkNext->m_pkNext = nullptr;

        if (apDeallocateFn != nullptr)
        {
            apDeallocateFn(m_pkNext, apArg);
        }
        else
        {
            BSSimpleList_FORM_GROUP_RemoveAll(m_pkNext, nullptr, nullptr);

            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }

            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, m_pkNext, 0);
        }
    }
    else
    {
        list->m_item = nullptr;
    }
}
}   // namespace ns_BSSimpleList_FORM_GROUP_RemoveHead

// @f4 0x1401369f0
namespace ns_BSTScatterTableBase_RemoveImpl_ENUM_FORM_ID {
// Removes a 32-bit key from a scatter table; returns whether it was there.

typedef unsigned int uint32_t;

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);  // the engine's hash of a 32-bit key

inline uint32_t HashKey(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

// A BSTScatterTable keyed by 32-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry;

    // Removes the key from the chain of its bucket. The last argument is a one-byte out flag that this callee
    // leaves unset.
    bool BSTScatterTableKernel_ConditionalRemoveAt_ENUM_FORM_ID(Entry* table, uint32_t hash, const uint32_t& key, bool& flag);
    bool BSTScatterTableBase_RemoveImpl_ENUM_FORM_ID(const uint32_t& key);

    unsigned char unknown000[0x20];
    Entry* entries;
};

bool ScatterTable::BSTScatterTableBase_RemoveImpl_ENUM_FORM_ID(const uint32_t& key)
{
    uint32_t hash = HashKey(key);
    bool flag;
    return BSTScatterTableKernel_ConditionalRemoveAt_ENUM_FORM_ID(entries, hash, key, flag);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_ENUM_FORM_ID

// @f4 0x140136a40
namespace ns_BSTArray_SetAllocSize_TESFile {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_TESFile(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_TESFile(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 12);
}
}   // namespace ns_BSTArray_SetAllocSize_TESFile

// @f4 0x140136aa0
namespace ns_BSTScatterTableKernel_SetAt_TESFile_BSTScatterTableHeapAllocator {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_uint_TESFile(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_TESFile_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_uint_TESFile(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESFile_BSTScatterTableHeapAllocator

// @f4 0x140136bf0
namespace ns_BSTScatterTableKernel_SetAt_ENUM_FORM_ID_BSTScatterTableHeapAllocator {
struct SetEntry
{
    uint32_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_ENUM_FORM_ID_BSTScatterTableHeapAllocator(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_ENUM_FORM_ID_BSTScatterTableHeapAllocator

// @f4 0x140136d80
namespace ns_NiTArray_unsigned_int_NiTMallocInterface_unsigned_int_SetAt {
struct SparseUInt32Array {
    virtual ~SparseUInt32Array();
    uint32_t* entries;
    uint16_t capacity;
    uint16_t size;
    uint16_t occupied;
};

// src: Reasoned from the indexed assignment and the count of nonzero entries.
void SetSparseUInt32At(SparseUInt32Array* array, uint32_t index, const uint32_t& value) {
    if (index >= array->size) {
        array->size = static_cast<uint16_t>(index + 1);
        if (value)
            ++array->occupied;
    } else if (value) {
        if (!array->entries[index])
            ++array->occupied;
    } else if (array->entries[index]) {
        --array->occupied;
    }
    array->entries[index] = value;
}
}   // namespace ns_NiTArray_unsigned_int_NiTMallocInterface_unsigned_int_SetAt

// @f4 0x140136df0
namespace ns_NiTMapBase_SetAt_uint_TESFile {
// src: New Vegas Hash-map insert or update reference.
struct AnimSequenceBase;
struct MapEntry
{
    MapEntry* m_pkNext;
    unsigned int m_uiKey;
    AnimSequenceBase* m_pkValue;
};

struct PointerMap
{
    virtual void Slot0();
    virtual unsigned int Hash(unsigned int key);
    virtual bool Equal(unsigned int key, unsigned int usKey);
    virtual void Slot3(MapEntry* node, unsigned int key, AnimSequenceBase* value);
    virtual void Slot4();
    virtual MapEntry* Slot5();
    unsigned int m_uiHashSize;
    MapEntry** m_ppkHashTable;
    unsigned int m_uiCount;
    void InsertOrUpdate(unsigned int key, AnimSequenceBase* value);
};


void PointerMap::InsertOrUpdate(unsigned int key, AnimSequenceBase* value)
{
    unsigned int index = Hash(key);
    MapEntry* item = m_ppkHashTable[index];
    unsigned int n = 0;
    while (item != 0)
    {
        n++;
        if (Equal(key, item->m_uiKey))
        {
            item->m_pkValue = value;
            return;
        }
        item = item->m_pkNext;
    }
    item = Slot5();
    Slot3(item, key, value);
    item->m_pkNext = m_ppkHashTable[index];
    m_ppkHashTable[index] = item;
    m_uiCount++;
}
}   // namespace ns_NiTMapBase_SetAt_uint_TESFile

// @f4 0x140136eb0
namespace ns_NiTArray_unsigned_int_NiTMallocInterface_unsigned_int_SetAtGrow {
template <class T>
class NiTMallocInterface
{
};

template <class T, class Allocator>
class NiTArray
{
public:
    virtual ~NiTArray() {}
    void SetSize(unsigned int uiMaxSize);
    unsigned int SetAtGrow(unsigned int uiIndex, const T& element);

    T* m_pBase;                     // 0x08
    unsigned short m_usMaxSize;     // 0x10
    unsigned short m_usSize;        // 0x12
    unsigned short m_usESize;       // 0x14
    unsigned short m_usGrowBy;      // 0x16
};

// src: PC_PDB_2019 0x140136eb0
template <>
unsigned int NiTArray<unsigned int, NiTMallocInterface<unsigned int> >::SetAtGrow(unsigned int uiIndex, const unsigned int& element)
{
    if (uiIndex >= m_usMaxSize)
        SetSize(m_usGrowBy + uiIndex);

    if (uiIndex >= m_usSize)
    {
        m_usSize = (unsigned short)(uiIndex + 1);
        if (element != 0)
            ++m_usESize;
    }
    else if (element != 0)
    {
        if (m_pBase[uiIndex] == 0)
            ++m_usESize;
    }
    else if (m_pBase[uiIndex] != 0)
    {
        --m_usESize;
    }

    m_pBase[uiIndex] = element;
    return uiIndex;
}
}   // namespace ns_NiTArray_unsigned_int_NiTMallocInterface_unsigned_int_SetAtGrow

// @f4 0x140136f40
namespace ns_BSTScatterTableBase_SetAtImpl_uint_TESFile_BSTScatterTableHeapAllocator {
// A hash map whose entry table sits at +0x20.
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESFile_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_uint_TESFile(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_uint_TESFile_BSTScatterTableHeapAllocator(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_TESFile_NoOpPreviousValueFunctor(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_uint_TESFile(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_TESFile_BSTScatterTableHeapAllocator

// @f4 0x140136fd0
namespace ns_BSTScatterTableBase_SetAtImpl_uint_ENUM_FORM_ID_BSTScatterTableHeapAllocator {
// A hash map whose entry table sits at +0x20.
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_ENUM_FORM_ID_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_uint_ENUM_FORM_ID(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_uint_ENUM_FORM_ID_BSTScatterTableHeapAllocator(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_ENUM_FORM_ID_NoOpPreviousValueFunctor(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_uint_ENUM_FORM_ID(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_ENUM_FORM_ID_BSTScatterTableHeapAllocator

// @f4 0x140137090
namespace ns_NiTArray_unsigned_int_NiTMallocInterface_unsigned_int_SetSize {
void* NiMalloc_uint64(size_t);void NiFree_NiMemoryDefines(void*);
struct Array{void* vtable;unsigned* m_pBase;unsigned short m_usMaxSize,m_usSize,m_usESize;void NiTArray_unsigned_int_NiTMallocInterface_unsigned_int_SetSize(unsigned short);};
    void Array::NiTArray_unsigned_int_NiTMallocInterface_unsigned_int_SetSize(unsigned short uiMaxSize)

    {

        if (uiMaxSize == m_usMaxSize)

            return;

        unsigned short i;

        if (uiMaxSize < m_usSize)

        {

            for (i = uiMaxSize; i < m_usSize; i++)

            {

                if (m_pBase[i] != 0)

                {

                    m_pBase[i] = 0;

                    m_usESize--;

                }

            }

            m_usSize = (unsigned short)uiMaxSize;

        }

        unsigned* pSaveBase = m_pBase;

        m_usMaxSize = (unsigned short)uiMaxSize;

        if (uiMaxSize > 0)

        {

            m_pBase = (unsigned*)NiMalloc_uint64(size_t(m_usMaxSize)*sizeof(unsigned));

            for (i = 0; i < m_usSize; i++)

                m_pBase[i] = pSaveBase[i];

            for (i = m_usSize; i < m_usMaxSize; i++)

                m_pBase[i] = 0;

        }

        else

        {

            m_pBase = 0;

        }

        NiFree_NiMemoryDefines(pSaveBase);

    }
}   // namespace ns_NiTArray_unsigned_int_NiTMallocInterface_unsigned_int_SetSize

// @f4 0x1401371e0
namespace ns_NiTMapBase_SetValue_uint_TESFile {
struct Self {
    long long unk00;
    int field08;
    int unk0C;
    long long field10;
};

// src: reasoned — set a dword at +8 and a qword at +0x10 on the second argument
void NiTMapBase_SetValue_uint_TESFile(void* owner, Self* self, int a, long long b)
{
    self->field08 = a;
    self->field10 = b;
}
}   // namespace ns_NiTMapBase_SetValue_uint_TESFile

// @f4 0x1401371f0
namespace ns_BSFile_Tell {
// Reasoned: the index at 0x60, or the fallback at 0x180 when it is -1.
struct BSFile_Tell_Object
{
    int64_t BSFile_Tell() const;

    uint8_t unk000[0x60];
    int32_t index;    // 0x60
    uint8_t unk064[0x11c];
    int64_t fallback; // 0x180
};

int64_t BSFile_Tell_Object::BSFile_Tell() const
{
    if (index == -1)
        return fallback;
    return index;
}
}   // namespace ns_BSFile_Tell

// @f4 0x140137210
namespace ns_NiBinaryStream_Write {
extern "C" {
    struct VTable {
        void* unk_0x00;
        void* unk_0x08;
        void* unk_0x10;
        void* unk_0x18;
        void* unk_0x20;
        void* unk_0x28;
        uint64_t (*func_0x30)(void*);
    };
}

void NiBinaryStream_Write(void* self) {
    VTable* vtable = *(VTable**)self;
    uint64_t result = vtable->func_0x30(self);
    uint64_t* field_ptr = (uint64_t*)((uint8_t*)self + 8);
    *field_ptr += result;
}
}   // namespace ns_NiBinaryStream_Write

// @f4 0x140137230
namespace ns_ourRealloc {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_Reallocate_uint(void*, void*, void*, int, uint8_t);
void MemoryManager_UpdateInitState(void*, void*);

void ourRealloc(void* object, void* object2)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Reallocate_uint(MemoryManager_Instance_cbuffer, object, object2, 0, 0);
}
}   // namespace ns_ourRealloc

// @f4 0x1429aa530
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESFile {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESFile;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESFile(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESFile);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESFile

// @f4 0x1429aa540
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESFile {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESFile;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESFile(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESFile);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESFile

// @f4 0x1429aa550
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESFile {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESFile;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESFile(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESFile);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESFile

// @f4 0x1429aa560
namespace ns_init_TESFile_TransientFormTypeMap {
extern uint8_t atexit_TESFile_TransientFormTypeMap;
void* atexit_atonexit(void*);

void* init_TESFile_TransientFormTypeMap(void) {
    return atexit_atonexit(&atexit_TESFile_TransientFormTypeMap);
}
}   // namespace ns_init_TESFile_TransientFormTypeMap

// @f4 0x142b56fb0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESFile {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESFile()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESFile

// @f4 0x142b56fc0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESFile {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESFile()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESFile

// @f4 0x142b56fd0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESFile {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESFile()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESFile

// @f4 0x142b56fe0
namespace ns_atexit_TESFile_TransientFormTypeMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESFile_TransientFormTypeMap_at_8;
void BSTScatterTableBase_dtor_uint_ENUM_FORM_ID(void *object);

void atexit_TESFile_TransientFormTypeMap() { BSTScatterTableBase_dtor_uint_ENUM_FORM_ID(&TESFile_TransientFormTypeMap_at_8); }
}   // namespace ns_atexit_TESFile_TransientFormTypeMap
