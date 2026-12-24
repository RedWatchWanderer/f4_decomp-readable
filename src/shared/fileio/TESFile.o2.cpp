// Functions of shared/fileio/TESFile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <windows.h>
#include <string.h>
#include "BSSimpleList.h"
#include <stdint.h>
#include <new>
#include <intrin.h>
#include <algorithm>
#include <type_traits>
#include "Setting.h"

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

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_17;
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
            if (!TESDataHandler_GetListFile(BSTSingletonSDMBase_pinstanceS_17, entry->fileName)) {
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
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_17;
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
    GenIndexTable(&BSTSingletonSDMBase_pinstanceS_17->listFiles, bResult);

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
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

inline void* Allocate_1401307d0(size_t size)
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
        Entry* entry = (Entry*)Allocate_1401307d0(sizeof(Entry));
        if (entry)
        {
            if (owner->current)
            {
                void* memory = Allocate_1401307d0(sizeof(EntryLink));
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

extern __declspec(thread) int32_t etMemContextS_2;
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
        previous = etMemContextS_2;
        etMemContextS_2 = current;
    }

    void Leave()
    {
        etMemContextS_2 = previous;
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
extern __declspec(thread) int32_t etMemContextS_2;
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    void Restore() { etMemContextS_2 = saved; }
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

struct TESFile_1401322b0 {
    int m_lastError;
    TESFile_1401322b0* pThreadSafeParent;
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

extern ThreadData* appMain_2;

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// TESFile::OpenTES(apPath, apName, aeMode, abUnused)
bool TESFile_OpenTES_char_char_NiFile_OpenMode_bool(TESFile_1401322b0* apFile, const char* apPath, const char* apName, int aeMode, bool abUnused);

// TESFile::GetThreadSafeFileForThread(auiThreadID, auiBufferSize)
TESFile_1401322b0* TESFile_GetThreadSafeFileForThread(TESFile_1401322b0* apFile, unsigned int auiThreadID, unsigned int auiBufferSize);

// addr: 0x1401322b0
// src: reasoned from PC_PDB_2019 0x1401322b0, TESFile::GetThreadSafeFile(auiBufferSize)
TESFile_1401322b0* TESFile_GetThreadSafeFile(TESFile_1401322b0* apThis, unsigned int auiBufferSize)
{
    if (!apThis->m_pFile)
        TESFile_OpenTES_char_char_NiFile_OpenMode_bool(apThis, apThis->m_Path, apThis->m_Filename, 0, false);

    TESFile_1401322b0* pFile = apThis;
    for (;;)
    {
        TESFile_1401322b0* pParent = pFile->pThreadSafeParent;
        TESFile_1401322b0* pEnd = pParent;
        while (pEnd)
            pEnd = pEnd->pThreadSafeParent;
        if (!pParent)
            break;
        pFile = pFile->pThreadSafeParent;
        while (pFile && pFile->pThreadSafeParent)
            pFile = pFile->pThreadSafeParent;
    }

    if (GetCurrentThreadId() == appMain_2->m_uiThreadID)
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
extern __declspec(thread) uint32_t etMemContextS_2;

struct ScopedContext {
    explicit ScopedContext(uint32_t aTag) : saved(etMemContextS_2) { etMemContextS_2 = aTag; }
    ~ScopedContext() { etMemContextS_2 = saved; }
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
extern "C" void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);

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
        BSCRC32_GenerateCRC_u_int_u_int_u_int(&uiHash, auiKey, 0);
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
