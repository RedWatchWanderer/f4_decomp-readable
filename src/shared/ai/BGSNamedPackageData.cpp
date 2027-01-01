// Functions of shared/ai/BGSNamedPackageData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include <intrin.h>
#include <string.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include <new>
#include "BSScrapArray.h"
#include <stdlib.h>
#include "shared/ArrayCount.h"
#include "shared/BGSSaveLoadBuffer.h"
#include "shared/DispatchView.h"
#include "shared/FactoryCreator.h"
#include "shared/FactoryMapEntry.h"
#include "shared/IBSTCreator.h"
#include "shared/IPackageData.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include "types/ScrapHeap.h"
#include "BSTSingletonImplicit.h"

// @f4 0x1406a6b70  shared/ai/BGSNamedPackageData.cpp:40
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields0And8And10And12(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint16_t*>(fields + 16) = 0;
    fields[18] = 0;
    return fields;
}

// @f4 0x1406a6b90  shared/ai/BGSNamedPackageData.cpp:44
void BGSPackageDataList_DeleteData();

void BGSPackageDataList_dtor(void)
{
    BGSPackageDataList_DeleteData();
    return;
}

// @f4 0x1406a6f30  shared/ai/BGSNamedPackageData.cpp:171
namespace ns_BGSPackageDataList_InitItems {
struct BGSPackageDataList { IPackageData** pDataA; char pad08[0x8]; unsigned short uiDataSize; };   // the members used here

class DispatchInterface_2d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void InitItem(uint64_t) = 0;
};

void BGSPackageDataList_InitItems(BGSPackageDataList* self, uint64_t apOwner)
{
    const uint16_t value231 = self->uiDataSize;
    if (static_cast<uint16_t>(0) >= value231) {
        return;
    } else {
        uint32_t loopValue1 = 0;
        for (;;) {
            const uint64_t value321 = reinterpret_cast<uint64_t>(self->pDataA);
            const uint64_t value381 = *reinterpret_cast<const uint64_t*>(value321 + (static_cast<uint64_t>(loopValue1) * 8));
            const uint64_t value421 = *reinterpret_cast<const uint64_t*>(value381);
            reinterpret_cast<DispatchInterface_2d*>(value381)->InitItem(apOwner);
            const uint16_t value481 = self->uiDataSize;
            loopValue1 = (loopValue1 + 1);
            if (loopValue1 < static_cast<uint32_t>(value481)) {
                continue;
            } else {
                return;
            }
        }
    }
}
}   // namespace ns_BGSPackageDataList_InitItems

// @f4 0x1406a7120  shared/ai/BGSNamedPackageData.cpp:230
struct Object
{
    void** pDataA;
    uint8_t* pUIDsA;
    uint16_t uiDataSize;
};

void* BGSPackageDataList_GetByUID(Object* object, uint8_t aiUid)
{
    void* presult = nullptr;
    uint16_t count = object->uiDataSize;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (object->pUIDsA[i] == aiUid)
        {
            presult = object->pDataA[i];
            i = count;
        }
    }
    return presult;
}

// @f4 0x1406a7160  shared/ai/BGSNamedPackageData.cpp:242
struct PackageData
{
    virtual ~PackageData();
};

struct PackageDataList
{
    PackageData** pDataA;
    uint8_t* pUIDsA;
    uint16_t uiDataSize;
};

void BGSPackageDataList_Remove(PackageDataList* list, PackageData* apData)
{
    const uint32_t count = list->uiDataSize;
    uint32_t i = 0;
    if (count)
    {
        PackageData** entries = list->pDataA;
        do
        {
            if (entries[i] == apData)
            {
                for (uint32_t j = i + 1; j < list->uiDataSize; ++j)
                {
                    list->pDataA[j - 1] = list->pDataA[j];
                    list->pUIDsA[j - 1] = list->pUIDsA[j];
                }
                delete apData;
                --list->uiDataSize;
                return;
            }
        } while (++i < count);
        return;
    }
}

// @f4 0x1406a71f0  shared/ai/BGSNamedPackageData.cpp:257
namespace ns_BGSPackageDataList_RemoveByUID {
class BGSPackageDataList
{
public:
    void RemoveByUID(unsigned char aiUid);

    IPackageData** pDataA;          // 0x00
    unsigned char* pUIDsA;          // 0x08
    uint16_t uiDataSize;            // 0x10
    unsigned char ucNextUID;        // 0x12
};

// src: PC_PDB_2019 0x1406a71f0
void BGSPackageDataList::RemoveByUID(unsigned char aiUid)
{
    uint32_t i = 0;
    while (i < uiDataSize)
    {
        if (pUIDsA[i] == aiUid)
        {
            IPackageData* data = pDataA[i];
            for (uint32_t j = i + 1; j < uiDataSize; ++j)
            {
                pDataA[j - 1] = pDataA[j];
                pUIDsA[j - 1] = pUIDsA[j];
            }
            if (data)
                delete data;
            --uiDataSize;
            return;
        }
        ++i;
    }
}
}   // namespace ns_BGSPackageDataList_RemoveByUID

// @f4 0x1406a7290  shared/ai/BGSNamedPackageData.cpp:273
// addr: 0x1406a7290
// src: reasoned from list setter shape
struct Data { virtual void* Destroy(unsigned int flags); };
struct List {
    Data** pDataA;
    uint8_t* pUIDsA;
    uint16_t uiDataSize;
};
bool BGSPackageDataList_SetByUID(List* self, uint8_t aiUid, Data* apValue)
{
    bool bfound = false;
    for (unsigned int i = 0; i < self->uiDataSize; ++i) {
        if (self->pUIDsA[i] == aiUid) {
            if (self->pDataA[i])
                self->pDataA[i]->Destroy(1);
            self->pDataA[i] = apValue;
            bfound = true;
            i = self->uiDataSize;
        }
    }
    return bfound;
}

// @f4 0x1406a74d0  shared/ai/BGSNamedPackageData.cpp:326
namespace ns_BGSPackageDataList_GetUIDForData {
template <class T>
struct Arr {
    void* data;
    T& operator[](uint32_t i) { return ((T*)data)[i]; }
};

struct BGSPackageDataList {
    Arr<uint64_t> pDataA;
    Arr<uint8_t> pUIDsA;
    uint16_t uiDataSize;

    uint8_t BGSPackageDataList_GetUIDForData(uint64_t key);
};
uint8_t BGSPackageDataList::BGSPackageDataList_GetUIDForData(uint64_t apData) {
    uint32_t n = uiDataSize;
    uint32_t found = 0xffffffff;
    for (uint32_t i = 0; i < n; ++i) {
        if (pDataA[i] == apData) {
            found = i;
            i = n;
        }
    }
    return found < n ? pUIDsA[found] : 0xff;
}
}   // namespace ns_BGSPackageDataList_GetUIDForData

// @f4 0x1406a7530  shared/ai/BGSNamedPackageData.cpp:332
namespace ns_BGSPackageDataList_MoveTowardFront {

class BGSPackageDataList
{
public:
    IPackageData** pDataA;
    unsigned char* pUIDsA;
    unsigned short uiDataSize;
    unsigned char ucNextUID;

    bool MoveTowardFront(IPackageData const* apData);
};

// src: PC_PDB_2019 0x1406a7530
bool BGSPackageDataList::MoveTowardFront(IPackageData const* apData)
{
    unsigned int size = uiDataSize;
    unsigned int found = 0xffffffff;
    unsigned int i = 0;
    if (size) {
        do {
            if (pDataA[i] == apData) {
                found = i;
                i = size;
            }
            ++i;
        } while (i < size);
        if (found == 0)
            goto notFound;
    }
    if (found >= size) {
notFound:
        return false;
    }
    unsigned int prev = found - 1;
    if (prev >= size)
        return true;
    IPackageData* tmp = pDataA[prev];
    pDataA[prev] = pDataA[found];
    pDataA[found] = tmp;
    unsigned char* uids = pUIDsA;
    unsigned char* a = &uids[found];
    unsigned char* b = &uids[prev];
    unsigned char t = *a;
    *a = *b;
    *b = t;
    return true;
}
}   // namespace ns_BGSPackageDataList_MoveTowardFront

// @f4 0x1406a75d0  shared/ai/BGSNamedPackageData.cpp:344
namespace ns_BGSPackageDataList_MoveTowardEnd {
// addr: 0x1406a75d0
// src: public symbol BGSPackageDataList::MoveTowardEnd, PC_PDB_2019 0x1406a75d0

class IPackageData;

class BGSPackageDataList
{
public:
    IPackageData** pDataA;   // +0x00
    unsigned char* pUIDsA;             // +0x08
    unsigned short uiDataSize;         // +0x10
    unsigned char ucNextUID;           // +0x12

    unsigned int GetIndex(const IPackageData* apData) const
    {
        unsigned int uiIndex = 0xFFFFFFFF;
        for (unsigned int i = 0; i < uiDataSize; ++i) {
            if (pDataA[i] == apData) {
                uiIndex = i;
                i = uiDataSize;
            }
        }
        return uiIndex;
    }

    static void SwapUID(unsigned char& a, unsigned char& b)
    {
        unsigned char ucTemp = b;
        b = a;
        a = ucTemp;
    }

    void Swap(unsigned int a, unsigned int b)
    {
        if (a < uiDataSize && b < uiDataSize) {
            IPackageData* pTemp = pDataA[a];
            pDataA[a] = pDataA[b];
            pDataA[b] = pTemp;
            SwapUID(pUIDsA[a], pUIDsA[b]);
        }
    }

    bool BGSPackageDataList_MoveTowardEnd(const IPackageData* apData);
};

// BGSPackageDataList::MoveTowardEnd
bool BGSPackageDataList::BGSPackageDataList_MoveTowardEnd(const IPackageData* apData)
{
    unsigned int uiIndex = GetIndex(apData);
    if (uiIndex == 0xFFFFFFFF || uiIndex + 1 >= uiDataSize) {
        return false;
    }
    Swap(uiIndex, uiIndex + 1);
    return true;
}
}   // namespace ns_BGSPackageDataList_MoveTowardEnd

// @f4 0x1406a7660  shared/ai/BGSNamedPackageData.cpp:383
namespace ns_BGSPackageDataList_DeleteData {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint8_t MemoryManager_Instance_uiinitFence[];
extern "C" uint8_t MemoryManager_Instance_cbuffer[];

struct BGSPackageDataList {
    void** pDataA;
    void* pUIDsA;
    uint16_t uiDataSize;
    uint8_t ucNextUID;
};

extern "C" void BGSPackageDataList_DeleteData(BGSPackageDataList* self)
{
    if (self->uiDataSize != 0) {
        for (uint32_t i = 0; i < self->uiDataSize; ++i) {
            void* p = self->pDataA[i];
            if (p != nullptr) {
                delete reinterpret_cast<IPackageData*>(p);
            }
        }
        void** data = self->pDataA;
        if (*reinterpret_cast<int*>(MemoryManager_Instance_uiinitFence) != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, data, false);
        void* unk08 = self->pUIDsA;
        if (*reinterpret_cast<int*>(MemoryManager_Instance_uiinitFence) != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, unk08, false);
    }
    self->pDataA = nullptr;
    self->pUIDsA = nullptr;
    self->uiDataSize = 0;
    self->ucNextUID = 0;
}
}   // namespace ns_BGSPackageDataList_DeleteData

// @f4 0x1406a7740  shared/ai/BGSNamedPackageData.cpp:358
namespace ns_BGSPackageDataList_RemapInterruptData {
struct IPackageData
{
    virtual void unknown0();
    virtual void InitItem();
    virtual void Load();
    virtual void Copy();
    virtual void Compare();
    virtual void Validate();
    virtual void RemapInterruptData(unsigned int a, unsigned int b, unsigned int* value);
};

struct BGSPackageDataList
{
    IPackageData**        pDataA;
    unsigned __int64 pUIDsA;
    unsigned short   uiDataSize;
    void RemapInterruptData(unsigned int a, unsigned int b, const unsigned int* value);
};

void BGSPackageDataList::RemapInterruptData(unsigned int aeTargetData, unsigned int aeLocationData, const unsigned int* ahRef)
{
    for (unsigned int i = 0; i < uiDataSize; ++i)
    {
        IPackageData* element = pDataA[i];
        if (element != 0)
        {
            unsigned int argument = *ahRef;
            element->RemapInterruptData(aeTargetData, aeLocationData, &argument);
        }
    }
}
}   // namespace ns_BGSPackageDataList_RemapInterruptData

// @f4 0x1406a77c0  shared/ai/BGSNamedPackageData.cpp:367
namespace ns_BGSPackageDataList_QUsesCurrLoc {
class Entry
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual bool QIsCurrLoc();
};

struct BGSPackageDataList
{
    Entry** pDataA;
    uint8_t unknown008[0x8];
    uint16_t uiDataSize;
    bool QUsesCurrLoc();
};

bool BGSPackageDataList::QUsesCurrLoc()
{
    uint32_t i = 0;
    bool bresult = false;
    while (i < uiDataSize)
    {
        Entry* entry = pDataA[i];
        if (entry && entry->QIsCurrLoc())
        {
            i = uiDataSize;
            bresult = true;
        }
        ++i;
    }
    return bresult;
}
}   // namespace ns_BGSPackageDataList_QUsesCurrLoc

// @f4 0x1406a7830  shared/ai/BGSNamedPackageData.cpp:415
namespace ns_BGSPackageDataList_SaveGame {
// src: symbol map (BSFixedString)
class BSFixedString {
public:
    const char* QString() const;
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    const char* pData;
};

// src: symbol map (BGSSaveGameBuffer)
class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();

    void SaveString(const char* apString, uint32_t auiFlags);
    uint32_t StartVariableSizedValue();
    void SaveVariableSizedValue(uint32_t auiValue, uint32_t auiOffset);

    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiFlags);

    template <class T>
    void SaveData(const T& arValue)
    {
        if (sizeof(T) > 8) {
            SaveDataEndian(&arValue, sizeof(T), sizeof(T), 0);
        } else {
            const T value = arValue;
            const uint32_t uiNewSize = uiSize + sizeof(T);
            if (uiNewSize > uiCapacity) ExpandBuffer(uiNewSize);
            *(T*)(pBuffer + uiSize) = value;
            uiSize = uiNewSize;
        }
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

public:
    char* pBuffer;
    uint32_t uiCapacity;
    uint32_t uiSize;
};

// src: PC_PDB_2019
class BGSSaveFormBuffer : public BGSSaveGameBuffer {
public:
    uint8_t Header[0x10];
    TESForm* pForm;
};

// src: PC_PDB_2019
class IPackageData {
public:
    virtual ~IPackageData();
    virtual void InitItem();
    virtual void Load();
    virtual void Copy();
    // Whether this data differs from the baseline data of the same type.
    virtual bool Compare(const IPackageData* apBaseline) const;
    virtual void Validate();
    virtual void RemapInterruptData();
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void GetDescription();
    virtual const BSFixedString& GetTypeName() const;
};

// src: PC_PDB_2019
class BGSPackageDataList {
public:
    IPackageData* GetByUID(uint8_t aiUID) const
    {
        IPackageData* pData = 0;
        for (uint32_t i = 0; i < uiDataSize; ++i) {
            if (pUIDsA[i] == aiUID) {
                pData = pDataA[i];
                i = uiDataSize;
            }
        }
        return pData;
    }
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, const BGSPackageDataList* apBaselineData);

    IPackageData** pDataA;
    uint8_t* pUIDsA;
    uint16_t uiDataSize;
    uint8_t ucNextUID;
};

// src: PC_PDB_2019 0x1406a7830
void BGSPackageDataList::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, const BGSPackageDataList* apBaselineData)
{
    uint32_t ialteredData = 0;
    const uint32_t icountPosition = apSaveGameBuffer->StartVariableSizedValue();
    for (uint32_t i = 0; i < uiDataSize; ++i) {
        IPackageData* pdata = pDataA[i];
        uint8_t uID = pUIDsA[i];
        const BSFixedString& typeID = pdata->GetTypeName();
        IPackageData* pBaseline = apBaselineData->GetByUID(uID);
        if (!(pBaseline->GetTypeName() == typeID) || pdata->Compare(pBaseline)) {
            ++ialteredData;
            apSaveGameBuffer->SaveData(uID);
            apSaveGameBuffer->SaveString(typeID.QString(), 0);
            pdata->SaveGame(apSaveGameBuffer);
        }
    }
    apSaveGameBuffer->SaveVariableSizedValue(ialteredData, icountPosition);
}
}   // namespace ns_BGSPackageDataList_SaveGame

// @f4 0x1406a7990  shared/ai/BGSNamedPackageData.cpp:446
namespace ns_BGSPackageDataList_SaveGameAllData {
// src: PC_PDB_2019 0x1406a7990 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, slots, layouts, the save helpers' layering)

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overload used here and
// SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any other size to
// SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do (SaveData for
// unsigned char 0x140043f00; SaveSimpleData<unsigned char> 0x1400419d0)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const unsigned char* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned char))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned char), aiUnusuedMetaDataArg);
    }
    void SaveString(const char* apString, unsigned int aiUnusuedMetaDataArg);
    unsigned int StartVariableSizedValue();
    void SaveVariableSizedValue(unsigned int aiVariableValue, unsigned int aiPosition);

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

// src: PDB 1.10.155 (QString)
class BSFixedString
{
public:
    const char* QString() const;

private:
    void* pData;
};

// src: PDB 1.10.155 (the virtual destructor, slots 1 to 6, SaveGame in slot 7, slots 8 to 10, QType in slot 11)
class IPackageData
{
public:
    virtual ~IPackageData();
    virtual void unknownVirtual008();
    virtual void Load();
    virtual void Copy();
    virtual void Compare();
    virtual void Validate();
    virtual void RemapInterruptData();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void GetDescription();
    virtual const BSFixedString& QType() const = 0;
};

// src: PDB 1.10.155 (members, SaveGameAllData; the size, 0x18)
class BGSPackageDataList
{
public:
    void SaveGameAllData(BGSSaveFormBuffer* apSaveGameBuffer);

private:
    IPackageData** pDataA;
    unsigned char* pUIDsA;
    unsigned short uiDataSize;
    unsigned char ucNextUID;
};

// Saves every package data of the list (its unique id, its type's name and the data itself) behind a count reserved
// in front of them and filled in after them. Each item's type is read before its id is saved, as the game's code does.
// The metadata argument is unused by these writes and the game's code shows no value for it: written 0.
void BGSPackageDataList::SaveGameAllData(BGSSaveFormBuffer* apSaveGameBuffer)
{
    unsigned int icountPosition = apSaveGameBuffer->StartVariableSizedValue();
    for (unsigned int i = 0; i < uiDataSize; ++i)
    {
        IPackageData* pdata = pDataA[i];
        unsigned char uID = pUIDsA[i];
        const BSFixedString& typeID = pdata->QType();
        apSaveGameBuffer->SaveData(&uID, sizeof(uID), 0);
        apSaveGameBuffer->SaveString(typeID.QString(), 0);
        pdata->SaveGame(apSaveGameBuffer);
    }
    apSaveGameBuffer->SaveVariableSizedValue(uiDataSize, icountPosition);
}
}   // namespace ns_BGSPackageDataList_SaveGameAllData

// @f4 0x1406a7a80  shared/ai/BGSNamedPackageData.cpp:470
namespace ns_BGSPackageDataList_LoadGame {
class BGSLoadFormBuffer;
// A loaded object: deleted through slot 0, loaded through slot 8 (vtable offset 0x40).
class IPackageData {
public:
    virtual void DeleteThis(uint32_t flags);  // 0
    virtual void InitItem();
    virtual void Unk02();
    virtual void Copy();
    virtual void Compare();
    virtual void Validate();
    virtual void RemapInterruptData();
    virtual void SaveGame();
    virtual void Load(void* stream);          // 8
};

// A factory: slot 1 makes a new object.
class LoadedObjectFactory {
public:
    virtual void Unk00();
    virtual IPackageData* Create();  // 1
};

// A factory table entry (24 bytes): the name, the factory and the chain link.
struct BSTScatterTableEntry_BSFixedString_IBSTCreator_IPackageData__ptr {
    const char* Key;               // 00
    LoadedObjectFactory* Value;   // 08
    BSTScatterTableEntry_BSFixedString_IBSTCreator_IPackageData__ptr* pNext;             // 10 (NULL: empty)
};

// The factory registry: a scatter table with inline storage, keyed by pooled name.
struct BSTFactoryManager {
    char unk0000[0x0C];          // 0000
    uint32_t Factories_uiSize;           // 000C
    char unk0010[0x08];          // 0010
    BSTScatterTableEntry_BSFixedString_IBSTCreator_IPackageData__ptr* Factories_pTerminator;      // 0018
    char Factories_Buffer[0x1800];        // 0020
    BSTScatterTableEntry_BSFixedString_IBSTCreator_IPackageData__ptr* Factories_pTable;       // 1820
};

// The owner of the loaded objects: one object per type.
struct BGSPackageDataList {
    IPackageData** pDataA;      // 00
    uint8_t* pUIDsA;              // 08
    uint16_t uiDataSize;              // 10
    void LoadGame(BGSLoadFormBuffer* stream);
};

// A pooled name (BSFixedString).
struct BSFixedString {
    const char* pData;   // 00
};

uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void* stream) throw();                                                  // reads a count
void BSFixedString_ctor(BSFixedString* name) throw();                                           // BSFixedString's constructor
void BGSLoadGameBuffer_LoadDataEndian(void* stream, void* data, uint32_t size, uint32_t count) throw();          // reads raw data
void BGSLoadGameBuffer_LoadStringA_BSFixedString(void* stream, BSFixedString* name) throw();                              // reads a name
BSTFactoryManager* BSTSingletonImplicit_QInstance_IPackageData() throw();                                                      // the factory registry
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const char* key, uint32_t seed) throw();                   // hashes a pooled name
void BGSPackageDataList_Add(BGSPackageDataList* owner, IPackageData* object, uint8_t type) throw();      // adds an object
void BSFixedString_dtor(BSFixedString* name) throw();                                            // BSFixedString's destructor

// The registry entry for a name, or NULL.
inline BSTScatterTableEntry_BSFixedString_IBSTCreator_IPackageData__ptr* FactoryFind(BSTFactoryManager* registry, const BSFixedString& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key.pData, 0);
    BSTScatterTableEntry_BSFixedString_IBSTCreator_IPackageData__ptr* result = NULL;
    if (registry->Factories_pTable) {
        BSTScatterTableEntry_BSFixedString_IBSTCreator_IPackageData__ptr* entry = &registry->Factories_pTable[hash & (registry->Factories_uiSize - 1)];
        if (entry && entry->pNext) {
            do {
                if (entry->Key == key.pData) {
                    result = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != registry->Factories_pTerminator);
        }
    }
    return result;
}

// src: reasoned name (loads an owner's objects; the real name is not known yet).
// Reads the object count, then for each a type byte and a factory name: makes the object with that factory, loads
// it, and either replaces the owner's object of the same type (deleting the old one) or adds it.
void BGSPackageDataList::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    const uint32_t count = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    if (count) {
        size_t remaining = count;
        do {
            BSFixedString string;
            BSFixedString_ctor(&string);
            uint8_t uid;
            BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &uid, 1, 1);
            BGSLoadGameBuffer_LoadStringA_BSFixedString(apLoadGameBuffer, &string);
            IPackageData* object = NULL;
            BSTScatterTableEntry_BSFixedString_IBSTCreator_IPackageData__ptr* entry = FactoryFind(BSTSingletonImplicit_QInstance_IPackageData(), string);
            if (entry && entry->Value) {
                object = entry->Value->Create();
            }
            object->Load(apLoadGameBuffer);
            bool replaced = false;
            const uint8_t objectType = uid;
            for (uint32_t i = 0; i < this->uiDataSize; ++i) {
                if (pUIDsA[i] == objectType) {
                    if (pDataA[i]) {
                        pDataA[i]->DeleteThis(1);
                    }
                    pDataA[i] = object;
                    replaced = true;
                    i = this->uiDataSize;
                }
            }
            if (!replaced) {
                BGSPackageDataList_Add(this, object, uid);
            }
            BSFixedString_dtor(&string);
        } while (--remaining);
    }
}
}   // namespace ns_BGSPackageDataList_LoadGame

// @f4 0x1406a7c20  shared/ai/BGSNamedPackageData.cpp:118
// src: PC_PDB_2019 0x1406a7c20
// Hands out the next package data id that no entry in the list uses yet (0xff when all are taken).

class BGSPackageDataList
{
public:
    unsigned char GetNextUID();

    void* pDataA;
    unsigned char* pUIDsA;
    uint16_t uiDataSize;
    unsigned char ucNextUID;
};

unsigned char BGSPackageDataList::GetNextUID()
{
    unsigned char ucresult = ucNextUID;
    bool bkeepLooking = true;
    unsigned int uiattempts = 0;
    while (bkeepLooking && uiattempts < 0xff)
    {
        ucresult = ucNextUID;
        unsigned int uiCount = uiDataSize;
        ++uiattempts;
        unsigned char ucNext = ucresult + 1;
        ucNextUID = ucNext;
        if (ucNextUID >= 0xff)
            ucNextUID = 0;
        bkeepLooking = false;
        for (unsigned int i = 0; i < uiCount; ++i)
        {
            if (pUIDsA[i] == ucresult)
            {
                bkeepLooking = true;
                i = uiCount;
            }
        }
    }
    if (bkeepLooking)
        ucresult = 0xff;
    return ucresult;
}

// @f4 0x1406a7d40  shared/ai/BGSNamedPackageData.cpp:787
// Removes the entry of the given type from the owner's list; returns whether there was one.

struct TypedEntry
{
	void* strName;     // 00
	uint8_t ucUID;   // 08
	uint8_t bPublic;  // 09
	uint16_t unk0A; // 0A
	uint32_t unk0C; // 0C
};

struct TypedEntryArray
{
	void BSTArray_BGSPackageDataNameMap_NameMapData_BSTArrayHeapAllocator_Remove(uint32_t a_index, uint32_t a_count);  // remove

	uint32_t IndexOf(uint8_t a_type) const
	{
		uint32_t found = 0xFFFFFFFF;
		for (uint32_t i = 0; i < iSize && found == 0xFFFFFFFF; ++i) {
			if (pBuffer[i].ucUID == a_type)
				found = i;
		}
		return found;
	}

	TypedEntry* pBuffer;   // 00
	uint32_t iAllocSize;  // 08
	uint32_t unk0C;     // 0C
	uint32_t iSize;      // 10
};

struct TypedEntryOwner
{
	bool BGSPackageDataNameMap_Remove(uint8_t a_type);

	uint64_t unk00;           // 00
	TypedEntryArray NameMap;  // 08
};

bool TypedEntryOwner::BGSPackageDataNameMap_Remove(uint8_t a_type)
{
	uint32_t index = NameMap.IndexOf(a_type);
	bool bsuccess = index != 0xFFFFFFFF;
	if (index != 0xFFFFFFFF)
		NameMap.BSTArray_BGSPackageDataNameMap_NameMapData_BSTArrayHeapAllocator_Remove(index, 1);
	return bsuccess;
}

// @f4 0x1406a7db0  shared/ai/BGSNamedPackageData.cpp:798
namespace ns_BGSPackageDataNameMap_Compare {
// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }
        const T* operator->() const { return pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(data)[auiIndex]; }

    // The index of the first element equal to the item, or -1.
    unsigned int GetItemIndex(const T& arItem) const
    {
        unsigned int uiIndex = 0xffffffff;
        for (unsigned int i = 0; i < size && uiIndex == 0xffffffff; ++i)
        {
            if (static_cast<const T*>(data)[i] == arItem)
                uiIndex = i;
        }
        return uiIndex;
    }
};


// The names a package gives its data, by data index.  src: PC_PDB_2019 (BGSPackageDataNameMap, 32 bytes: NameMap at 0x8)
class BGSPackageDataNameMap : public BSIntrusiveRefCounted
{
public:
    // src: PC_PDB_2019 (BGSPackageDataNameMap::NameMapData, 16 bytes; fields from the offsets this function reads)
    struct NameMapData
    {
        // Entries are matched by their data index.
        bool operator==(const NameMapData& arRhs) const { return ucUID == arRhs.ucUID; }

        BSFixedString strName;
        unsigned char ucUID;
        unsigned char cDataType;
    };

    bool Compare(BGSPackageDataNameMap& arOtherMap) const;

    BSTArray<NameMapData> NameMap;
};

// Compares the entries of two name maps by data index. As in the game, equal sizes return true at once;
// otherwise true when an entry is missing from the other map or its type or name differs.
// src: PC_PDB_2019 0x1406a7db0
bool BGSPackageDataNameMap::Compare(BGSPackageDataNameMap& arOtherMap) const
{
    const BSTArray<NameMapData>& kOtherMap = arOtherMap.NameMap;
    bool bResult = NameMap.size == kOtherMap.size;
    if (!bResult)
    {
        for (BSTArray<NameMapData>::const_iterator it = NameMap.begin(), itEnd = NameMap.end(); it != itEnd; ++it)
        {
            const unsigned int uiIndex = kOtherMap.GetItemIndex(*it);
            bResult = uiIndex == 0xffffffff;
            if (bResult)
                break;
            const NameMapData& thatData = kOtherMap[uiIndex];
            bResult = it->cDataType != thatData.cDataType || it->strName.pData != thatData.strName.pData;
            if (bResult)
                break;
        }
    }
    return bResult;
}
}   // namespace ns_BGSPackageDataNameMap_Compare

// @f4 0x1406a7e90  shared/ai/BGSNamedPackageData.cpp:822
namespace ns_BGSPackageDataNameMap_Copy {
namespace BSStringPool
{
    class Entry;
}

// The engine's interned string handle; the shared header does not declare its destructor yet (Q5: private copy).
// src: PC_PDB_2019 (BSFixedString, 8 bytes)
class BSFixedString
{
public:
    ~BSFixedString();

    BSStringPool::Entry* pData;   // 0x0
};

// A heap-allocated BSTArray (the members this file uses).
// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>)
template <class T>
class BSTArray<T, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    unsigned int Add(const T& arItem);

    T* begin() const
    {
        T* p = 0;
        if (size)
            p = static_cast<T*>(data);
        return p;
    }

    T* end() const
    {
        T* p = 0;
        if (size)
            p = static_cast<T*>(data) + size;
        return p;
    }
};


// src: PC_PDB_2019 (BGSPackageDataNameMap, 0x20 bytes)
class BGSPackageDataNameMap : public BSIntrusiveRefCounted
{
public:
    struct NameMapData;

    void Copy(BGSPackageDataNameMap& arOtherMap);

    BSTArray<NameMapData, BSTArrayHeapAllocator> NameMap;   // 0x08
};

// One named package data entry (0x10 bytes).
struct BGSPackageDataNameMap::NameMapData
{
    BSFixedString Name;
    void* pData;
};

// Replaces this map's entries with copies of the other map's.
// src: PC_PDB_2019 0x1406a7e90
void BGSPackageDataNameMap::Copy(BGSPackageDataNameMap& arOtherMap)
{
    BSTArray<NameMapData, BSTArrayHeapAllocator>& rNameMap = NameMap;   // Q14: array reached through a reference
    NameMapData* pEntry = static_cast<NameMapData*>(rNameMap.data);
    if (pEntry)
    {
        const uint32_t uiSize = rNameMap.size;
        for (uint32_t i = 0; i < uiSize; ++i, ++pEntry)
            pEntry->~NameMapData();
        rNameMap.size = 0;
    }

    const BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kFunctor(&rNameMap);
    rNameMap.SetAllocSize(kFunctor, rNameMap.capacity, arOtherMap.NameMap.size, sizeof(NameMapData));

    NameMapData* pOther = arOtherMap.NameMap.begin();
    NameMapData* const pOtherEnd = arOtherMap.NameMap.end();
    for (; pOther != pOtherEnd; ++pOther)
        rNameMap.Add(*pOther);
}
}   // namespace ns_BGSPackageDataNameMap_Copy

// @f4 0x1406a7fc0  shared/ai/BGSNamedPackageData.cpp:848
namespace ns_BGSPackageDataNameMap_GetName {

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t aIndex) const {
        return static_cast<const T*>(data)[aIndex];
    }

    template <class TKey>
    uint32_t Find(const TKey& arKey) const {
        uint32_t uiFound = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && uiFound == 0xFFFFFFFF; ++i) {
            if ((*this)[i] == arKey) {
                uiFound = i;
            }
        }
        return uiFound;
    }
};

class BGSPackageDataNameMap {
public:
    struct NameMapData {
        BSFixedString Name;
        unsigned char ucUID;

        bool operator==(unsigned char aucUID) const {
            return ucUID == aucUID;
        }
    };

    const char* GetName(unsigned char aucUID) const;

    uint32_t uiRefCount;
    BSTArray<NameMapData> NameMap;
};

// src: PC_PDB_2019 0x1406a7fc0
const char* BGSPackageDataNameMap::GetName(unsigned char aucUID) const {
    const char* pResult = "<unknown>";
    uint32_t uiFound = NameMap.Find(aucUID);
    if (uiFound != 0xFFFFFFFF) {
        pResult = NameMap[uiFound].Name.QString();
    }
    return pResult;
}
}   // namespace ns_BGSPackageDataNameMap_GetName

// @f4 0x1406a8030  shared/ai/BGSNamedPackageData.cpp:859
namespace ns_BGSPackageDataNameMap_SetPublic {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t Add();
    T& operator[](uint32_t i) { return ((T*)data)[i]; }
    uint32_t GetSize() const { return size; }
    template <class K>
    uint32_t Find(const K& key, uint32_t start = 0) const
    {
        uint32_t result = (uint32_t)-1;
        for (uint32_t i = start; i < size && result == (uint32_t)-1; ++i)
        {
            if (((const T*)data)[i] == key)
                result = i;
        }
        return result;
    }
};


class BGSPackageDataNameMap : public BSIntrusiveRefCounted
{
public:
    struct NameMapData
    {
        char strName[8];
        uint8_t ucUID;          // 0x08
        bool bPublic;           // 0x09
        char pad[6];
        bool operator==(uint8_t aucUID) const { return ucUID == aucUID; }
    };

    void SetPublic(uint8_t aucUID, bool abPublic);

    BSTArray<NameMapData, BSTArrayHeapAllocator> NameMap;   // 0x08
};

// src: PC_PDB_2019 0x1406a8030
void BGSPackageDataNameMap::SetPublic(uint8_t aucUID, bool abPublic)
{
    uint32_t index = NameMap.Find(aucUID);
    if (index == (uint32_t)-1)
    {
        index = NameMap.Add();
        NameMap[index].ucUID = aucUID;
    }
    NameMap[index].bPublic = abPublic;
}
}   // namespace ns_BGSPackageDataNameMap_SetPublic

// @f4 0x1406a80c0  shared/ai/BGSNamedPackageData.cpp:870
namespace ns_BGSPackageDataNameMap_SetName {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);

    const char* data;
};

struct Entry
{
    BSFixedString name;         // 0x00
    uint8_t key;                // 0x08
};

template <class T>
struct EntryArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
    T& operator[](uint32_t i) { return ((T*)data)[i]; }
    uint32_t Find(uint8_t key);
};

template <class T>
uint32_t EntryArray<T>::Find(uint8_t key)
{
    uint32_t result = 0xffffffff;
    for (uint32_t i = 0; i < size && result == 0xffffffff; ++i)
    {
        if ((*this)[i].key == key)
            result = i;
    }
    return result;
}

struct BGSPackageDataNameMap
{
    char pad00[8];
    EntryArray<Entry> entries;    // 0x08

    BSFixedString& BGSPackageDataNameMap_SetName(uint8_t key, const char* name);
};

uint32_t BSTArray_BGSPackageDataNameMap_NameMapData_BSTArrayHeapAllocator_Add_BGSNamedPackageData_2(EntryArray<Entry>* list);

// Finds (or adds) the entry for key and assigns its name.
BSFixedString& BGSPackageDataNameMap::BGSPackageDataNameMap_SetName(uint8_t aucUID, const char* acName)
{
    uint32_t index = entries.Find(aucUID);
    if (index == 0xffffffff)
    {
        index = BSTArray_BGSPackageDataNameMap_NameMapData_BSTArrayHeapAllocator_Add_BGSNamedPackageData_2(&entries);
        entries[index].key = aucUID;
    }
    return entries[index].name = acName;
}
}   // namespace ns_BGSPackageDataNameMap_SetName

// @f4 0x1406a8340  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BGSPackageDataNameMap {
class BSFixedString;
extern void BSFixedString_ctor_2(BSFixedString* destination, const BSFixedString& source) throw();

class BSFixedString {
public:
    BSFixedString(const BSFixedString& other) { BSFixedString_ctor_2(this, other); }
private:
    const char* pData;
};

class BGSPackageDataNameMap {
public:
    struct NameMapData {
        BSFixedString name;
        unsigned char index;
        unsigned char flags;
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<class T, class Allocator>
template<class P>
// src: PC_PDB_2019 0x1406a8340
void BSTArray<T, Allocator>::ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0) {
    T* ploc = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++ploc)
        new (ploc) T(aP0);
}

template void BSTArray<BGSPackageDataNameMap::NameMapData, BSTArrayHeapAllocator>::ConstructItems<const BGSPackageDataNameMap::NameMapData&>(
    unsigned, unsigned, const BGSPackageDataNameMap::NameMapData&);
}   // namespace ns_BSTArray_ConstructItems_BGSPackageDataNameMap

// @f4 0x1406a83a0  bscore/bstarrayalg.h:197
struct SearchEntry
{
    void* value;
    uint8_t key;
    uint8_t unknown009[0x7];
};

struct SearchObject
{
    SearchEntry* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct SearchValue
{
    uint8_t key;
};

int Find_BGSPackageDataNameMap(SearchObject* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t isize = object->count;
    int result = -1;
    uint64_t offset = (uint64_t)startIndex << 4;
    for (; startIndex < isize; ++startIndex)
    {
        if (result != -1)
            break;
        if (object->entries[startIndex].key == target->key)
            result = (int)startIndex;
    }
    return result;
}

// @f4 0x1406a83f0  bscore/BSTScatterTable.h:342
// Hash lookup: walks one bucket chain of 24-byte entries and hands back the
// value of the entry whose key matches.
// src: reasoned name (hash bucket lookup)

struct HashEntry {
    void* Key;        // 0x00
    void* Value;      // 0x08
    HashEntry* pNext;  // 0x10
};

struct HashTable {
    uint32_t unk00;       // 0x00
    uint32_t uiSize; // 0x04
    uint32_t uiFree;       // 0x08
    uint32_t uiLastFree;       // 0x0c
    HashEntry* end;       // 0x10
};

bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSNamedPackageData(HashTable* table, HashEntry* buckets, uint32_t hash, BSFixedString* key, void** out)
{
    HashEntry* found = 0;
    if (buckets != 0) {
        HashEntry* entry = &buckets[(table->uiSize - 1) & hash];
        if (entry != 0 && entry->pNext != 0) {
            void* wanted = key->pData;
            do {
                if (entry->Key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry != 0 && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok)
        *out = found->Value;
    return ok;
}

// @f4 0x1406a8460  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_IPackageData {
// BSTScatterTableBase_KillTable_IPackageData: empties a scatter table keyed by fixed strings that keeps its entries in a fixed block inside the
// table: hands each entry in use (its key and value) to the callback, marks it free and destroys its key; when asked,
// also lets go of the entry block. Every slot is free afterwards. The table is a private stand-in of BSTScatterTable
// (field names after CommonLibF4 BSTHashMap.h); BSFixedString's destructor is bound by name.

class BSFixedString
{
public:
    ~BSFixedString();

    uint8_t unknown000[0x8];
};

class BSTScatterTableBase
{
public:
    struct Pair
    {
        BSFixedString key;
        void* Value;
    };

    struct Entry
    {
        Pair pair;
        Entry* pNext;
    };

    typedef void (*EntryCallback)(BSFixedString* key, void** value);

    void BSTScatterTableBase_KillTable_IPackageData(EntryCallback callback, bool release);

    unsigned char unknown000[4];
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    unsigned char unknown010[0x1808];
    Entry* pTable;
};

void BSTScatterTableBase::BSTScatterTableBase_KillTable_IPackageData(EntryCallback aFunctor, bool abFreeMemory)
{
    if (pTable)
    {
        Entry* pentry = pTable;
        uint32_t uisize = uiSize;
        while (uisize--)
        {
            if (pentry->pNext)
            {
                aFunctor(&pentry->pair.key, &pentry->pair.Value);
                pentry->pNext = 0;
                pentry->pair.~Pair();
            }
            ++pentry;
        }
        if (abFreeMemory)
        {
            uiSize = 0;
            pTable = 0;
        }
    }
    else
    {
        uiSize = 0;
    }
    uiFree = uiSize;
    uiLastFree = uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_IPackageData

// @f4 0x1406a8500  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_IPackageData_ctor {
class IPackageData;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<IPackageData*>: a BSTArray<IPackageData*, BSScrapArrayAllocator>.
class IPackageDataPtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    IPackageDataPtrScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
IPackageDataPtrScrapArray* IPackageDataPtrScrapArray::BSScrapArray(uint32_t auiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, sizeof(IPackageData*));
    return this;
}
}   // namespace ns_BSScrapArray_IPackageData_ctor

// @f4 0x1406a8570  bscore/BSTArray.inl:56
namespace ns_BSTArray_IPackageData_BSScrapArrayAllocator_ctor {
class IPackageData;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<IPackageData*, BSScrapArrayAllocator>
class IPackageDataPtrScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    IPackageDataPtrScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
IPackageDataPtrScrapBSTArray* IPackageDataPtrScrapBSTArray::BSTArray(uint32_t aiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, aiReserveSize, sizeof(IPackageData*));
    return this;
}
}   // namespace ns_BSTArray_IPackageData_BSScrapArrayAllocator_ctor

// @f4 0x1406a8710
namespace ns_BGSPackageDataNameMap_NameMapData_ctor_BGSNamedPackageData {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);

struct BSFixedString {
    void* strName;
    uint8_t ucUID;
    uint8_t bPublic;
};

extern "C" BSFixedString* BGSPackageDataNameMap_NameMapData_ctor_BGSNamedPackageData(BSFixedString* self, const BSFixedString* other)
{
    BSFixedString_ctor_2(self, other);
    self->ucUID = other->ucUID;
    self->bPublic = other->bPublic;
    return self;
}
}   // namespace ns_BGSPackageDataNameMap_NameMapData_ctor_BGSNamedPackageData

// @f4 0x1406a8750  shared/ai/BGSNamedPackageData.h:174
namespace ns_BGSPackageDataNameMap_NameMapData_ctor_BGSNamedPackageData_2 {
struct NameMapData;
void BSFixedString_ctor(NameMapData* object);

// Reasoned: constructor; after the base part, sets the two bytes at 0x08 (0xff, 0x01).
struct NameMapData
{
    NameMapData* BGSPackageDataNameMap_NameMapData_ctor_BGSNamedPackageData_2();

    uint64_t strName;
    uint8_t  ucUID;  // 0x08
    uint8_t  bPublic; // 0x09
};

NameMapData* NameMapData::BGSPackageDataNameMap_NameMapData_ctor_BGSNamedPackageData_2()
{
    BSFixedString_ctor(this);
    ucUID = 0xff;
    bPublic = 1;
    return this;
}
}   // namespace ns_BGSPackageDataNameMap_NameMapData_ctor_BGSNamedPackageData_2

// @f4 0x1406a8770
namespace ns_BSScrapArray_IPackageData_dtor {
struct IPackageData;  // IPackageData
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<IPackageData*, BSScrapArrayAllocator>
struct IPackageDataPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_IPackageData_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void IPackageDataPtrArrayScrap::BSScrapArray_IPackageData_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_IPackageData_dtor

// @f4 0x1406a87a0  bscore/BSTArray.inl:155
namespace ns_BSTArray_IPackageData_BSScrapArrayAllocator_dtor {
struct BSTArray_IPackageData_ptr_BSScrapArrayAllocator {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_IPackageData_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(BSTArray_IPackageData_ptr_BSScrapArrayAllocator* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void BSTArray_IPackageData_ptr_BSScrapArrayAllocator::BSTArray_IPackageData_BSScrapArrayAllocator_dtor()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_IPackageData_BSScrapArrayAllocator_dtor

// @f4 0x1406a8830  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_IPackageData {
class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

struct NamedEntry {
    BSFixedString key;
    uint64_t value;
    NamedEntry* next;
};

void BSTScatterTableKernel_NoOpFunctor_IPackageData(NamedEntry* entry, uint64_t* value);

struct BSTScatterTableBase {
    void BSTScatterTableBase_dtor_IPackageData();

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint8_t unk10[0x1808];
    NamedEntry* pTable;
};

// Destroys every used entry and resets the table.
void BSTScatterTableBase::BSTScatterTableBase_dtor_IPackageData() {
    NamedEntry* entry = pTable;
    if (entry) {
        uint32_t remaining = uiSize;
        while (remaining) {
            --remaining;
            if (entry->next) {
                BSTScatterTableKernel_NoOpFunctor_IPackageData(entry, &entry->value);
                entry->next = 0;
                entry->key.~BSFixedString();
            }
            ++entry;
        }
        uiSize = 0;
        uiFree = 0;
        pTable = 0;
        uiLastFree = 0;
    } else {
        uiSize = 0;
        uiFree = 0;
        uiLastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_IPackageData

// @f4 0x1406a89d0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_IPackageData(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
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

// @f4 0x1406a8a30
namespace ns_BGSPackageDataNameMap_NameMapData_scalar_deleting_dtor {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct NameMapData
{
    const char* strName;

    NameMapData* BGSPackageDataNameMap_NameMapData_scalar_deleting_dtor(uint32_t deleteFlags);
};

void BSFixedString_dtor(NameMapData* text);

NameMapData* NameMapData::BGSPackageDataNameMap_NameMapData_scalar_deleting_dtor(uint32_t deleteFlags)
{
    BSFixedString_dtor(this);
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BGSPackageDataNameMap_NameMapData_scalar_deleting_dtor

// @f4 0x1406a8a90  bscore/BSTArray.inl:584
namespace ns_BSTArray_IPackageData_BSScrapArrayAllocator_Add {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_IPackageData_BSScrapArrayAllocator_Add(ScrapPointerArray* array, void* const& aValue)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t iindex = array->AddUninitialized(allocator, available, sizeof(aValue));
    if (iindex != uint32_t(-1))
    {
        new (array->elements + iindex) void*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_IPackageData_BSScrapArrayAllocator_Add

// @f4 0x1406a8af0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BGSPackageDataNameMap_NameMapData_BSTArrayHeapAllocator_Add_BGSNamedPackageData {
extern void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern void* BSTArrayBase_IAllocatorFunctor_vftable;

extern "C" uint32_t BSTArrayBase_AddUninitialized(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern "C" void BSFixedString_ctor_2(void* a1, const void* a2);

struct Functor {
    void* vftable;
    void* m_o8;
    Functor(void* a) : vftable(&BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable), m_o8(a) {}
    ~Functor() { vftable = &BSTArrayBase_IAllocatorFunctor_vftable; }
};

struct NameMapData {
    uint64_t m_o0;
    uint8_t m_o8;
    uint8_t m_o9;
};

struct BSTArray_BGSPackageDataNameMap_NameMapData {
    NameMapData* pBuffer;
    uint32_t iAllocSize;

    uint32_t BSTArray_BGSPackageDataNameMap_NameMapData_BSTArrayHeapAllocator_Add_BGSNamedPackageData(const NameMapData* src);
};

uint32_t BSTArray_BGSPackageDataNameMap_NameMapData::BSTArray_BGSPackageDataNameMap_NameMapData_BSTArrayHeapAllocator_Add_BGSNamedPackageData(const NameMapData* aValue) {
    uint32_t iindex;
    {
        Functor f(this);
        iindex = BSTArrayBase_AddUninitialized(reinterpret_cast<char*>(this) + 0x10, &f, iAllocSize, 0x10);
    }
    if (iindex != 0xFFFFFFFF) {
        NameMapData* dst = reinterpret_cast<NameMapData*>(reinterpret_cast<char*>(pBuffer) + (static_cast<uint64_t>(iindex) << 4));
        if (dst) {
            BSFixedString_ctor_2(dst, aValue);
            dst->m_o8 = aValue->m_o8;
            dst->m_o9 = aValue->m_o9;
        }
    }
    return iindex;
}
}   // namespace ns_BSTArray_BGSPackageDataNameMap_NameMapData_BSTArrayHeapAllocator_Add_BGSNamedPackageData

// @f4 0x1406a8ba0  bscore/BSTArray.inl:616
namespace ns_BSTArray_BGSPackageDataNameMap_NameMapData_BSTArrayHeapAllocator_Add_BGSNamedPackageData_2 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString default constructor)
class BSFixedString {
public:
    BSFixedString() throw();

    const char* data;
};

// A named package data entry.  src: PC_PDB_2019 BGSPackageDataNameMap::NameMapData
struct Unknown_NameMapData {
    Unknown_NameMapData() : ucUID(0xff), bPublic(true) {}

    BSFixedString strName;
    uint8_t ucUID;
    bool bPublic;
};

// A BSTArray of name map entries on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Adds a default entry and returns its index.
    // src: PC_PDB_2019 0x1406a8ba0 (BSTArray<BGSPackageDataNameMap::NameMapData,BSTArrayHeapAllocator>::Add)
    uint32_t BSTArray_BGSPackageDataNameMap_NameMapData_BSTArrayHeapAllocator_Add_BGSNamedPackageData_2();
};

uint32_t Unknown_Array::BSTArray_BGSPackageDataNameMap_NameMapData_BSTArrayHeapAllocator_Add_BGSNamedPackageData_2()
{
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = this;
    uint32_t iindex = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown_NameMapData));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (iindex != 0xffffffff) {
        new (static_cast<Unknown_NameMapData*>(data) + iindex) Unknown_NameMapData();
    }
    return iindex;
}
}   // namespace ns_BSTArray_BGSPackageDataNameMap_NameMapData_BSTArrayHeapAllocator_Add_BGSNamedPackageData_2

// @f4 0x1406a8c30  bscore/BSTArray.inl:731
namespace ns_BSTArray_IPackageData_BSScrapArrayAllocator_AddUninitialized {
struct IPackageData;  // IPackageData
class ScrapHeap;

// BSTArray<IPackageData*, BSScrapArrayAllocator>
struct IPackageDataPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t IPackageDataPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(IPackageData*));
}
}   // namespace ns_BSTArray_IPackageData_BSScrapArrayAllocator_AddUninitialized

// @f4 0x1406a8c70  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BGSPackageDataNameMap {
struct BGSPackageDataNameMap_NameMapData;  // BGSPackageDataNameMap::NameMapData

// BSTArray<BGSPackageDataNameMap::NameMapData, BSTArrayHeapAllocator>
struct BGSPackageDataNameMap_NameMapDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSPackageDataNameMap_NameMapDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BGSPackageDataNameMap::NameMapData) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BGSPackageDataNameMap

// @f4 0x1406a8cb0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_IPackageData_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_IPackageData_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_IPackageData_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_IPackageData_BSScrapArrayAllocator_Clear

// @f4 0x1406a8ce0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSPackageDataNameMap_NameMapData_BSTArrayHeapAllocator_Clear {
extern "C" void BSFixedString_dtor(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
};
struct BSTArray_BGSPackageDataNameMap_NameMapData {
    Elem* pBuffer;
    uint32_t iAllocSize;
    uint32_t unk14;
    uint32_t iSize;
};
void BSTArray_BGSPackageDataNameMap_NameMapData_BSTArrayHeapAllocator_Clear(BSTArray_BGSPackageDataNameMap_NameMapData* arr, bool abFreeMemory) {
    Elem* p = arr->pBuffer;
    if (p) {
        uint32_t n = arr->iSize;
        if (n) {
            uint64_t cnt = n;
            do {
                BSFixedString_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (abFreeMemory) {
            BSTArrayHeapAllocator_Deallocate(arr);
        }
        arr->iSize = 0;
    }
}
}   // namespace ns_BSTArray_BGSPackageDataNameMap_NameMapData_BSTArrayHeapAllocator_Clear

// @f4 0x1406a8d50  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_BGSPackageDataNameMap {
extern void BSFixedString_ctor(BSFixedString* string) throw();

class BGSPackageDataNameMap {
public:
    struct NameMapData {
        BSFixedString name;
        unsigned char index;
        bool enabled;

        NameMapData() {
            BSFixedString_ctor(&name);
            index = 0xff;
            enabled = true;
        }
    };
};

template <class T, class Allocator> class BSTArray;
template <> class BSTArray<BGSPackageDataNameMap::NameMapData, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PC_PDB_2019 0x1406a8d50
void BSTArray<BGSPackageDataNameMap::NameMapData, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    typedef BGSPackageDataNameMap::NameMapData Element;
    Element* ploc = static_cast<Element*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i, ++ploc)
        new (ploc) Element;
}
}   // namespace ns_BSTArray_ConstructDefaultItems_BGSPackageDataNameMap

// @f4 0x1406a8da0  bssystem/bstcreatefactory.h:79
class BSFixedString;
class FactoryManager;

FactoryManager* BSTSingletonImplicit_QInstance_IPackageData();
FactoryCreator* BSTFactoryManager_GetFactory_IPackageData(FactoryManager* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName(const BSFixedString& name)
{
    void* result = 0;
    FactoryCreator* creator = BSTFactoryManager_GetFactory_IPackageData(BSTSingletonImplicit_QInstance_IPackageData(), name);
    if (creator)
        result = creator->Create();
    return result;
}

// @f4 0x1406a8e10  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BGSPackageDataNameMap {
void BSFixedString_dtor(void* entry);

struct Entry
{
    void* strName;
    void* unk08;
};

struct BSTArray_BGSPackageDataNameMap_NameMapData
{
    Entry* pBuffer;
};

void BSTArray_DestructItems_BGSPackageDataNameMap(BSTArray_BGSPackageDataNameMap_NameMapData* owner, uint32_t aiStartIndex, uint32_t aiCount)
{
    Entry* ploc = &owner->pBuffer[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        BSFixedString_dtor(ploc);
        ++ploc;
    }
}
}   // namespace ns_BSTArray_DestructItems_BGSPackageDataNameMap

// @f4 0x1406a8e70  bscore/BSTScatterTable.h:301
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t Key;          // 00
    uint64_t Value;        // 08
    ScatterEntry24* pNext;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t uiSize;         // 04  power of two
    uint32_t uiFree;        // 08
    uint32_t uiLastFree;        // 0C  where the search for a free slot resumes
    ScatterEntry24* pTerminator;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->uiSize - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSNamedPackageData_2(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const BSFixedString* key)
{
    ScatterEntry24* presult = NULL;
    if (entries) {
        ScatterEntry24* pentry = SlotFor(table, entries, hash);
        if (pentry && pentry->pNext) {
            do {
                if (pentry->Key == reinterpret_cast<uint64_t>(key->pData)) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->pNext;
            } while (pentry && pentry != table->pTerminator);
        }
    }
    return presult;
}

// @f4 0x1406a8ed0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_IPackageData {
// BSTScatterTableBase_GetAtImpl_IPackageData: looks a 64-bit key up in a scatter table that keeps its entries in a fixed block inside the table;
// when it is there, copies its value out. Returns whether it was found.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    return hash;
}

// A BSTScatterTable with a fixed in-place allocator of 256 entries (field names after CommonLibF4); a private stand-in
// until include/ has the type.
class BSTScatterTableBase
{
public:
    struct Entry
    {
        uint64_t Key;
        uint64_t Value;
        Entry* pNext;
    };

    bool BSTScatterTableBase_GetAtImpl_IPackageData(const uint64_t& key, uint64_t& value) const;

    unsigned char unknown000[4];
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Entry* pTerminator;  // ends every chain
    unsigned char unknown018[0x1800];
    Entry* pTable;
};

bool BSTScatterTableBase::BSTScatterTableBase_GetAtImpl_IPackageData(const uint64_t& aKey, uint64_t& aValue) const
{
    uint32_t hash = HashKey(aKey);
    Entry* result = 0;
    if (pTable)
    {
        Entry* entry = &pTable[hash & (uiSize - 1)];
        if (entry && entry->pNext)
        {
            do
            {
                if (entry->Key == aKey)
                {
                    result = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != pTerminator);
        }
    }

    bool found = result != 0;
    if (found)
        aValue = result->Value;
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_IPackageData

// @f4 0x1406a8f70  bssystem/bstfactory.h:124
namespace ns_BSTFactoryManager_GetFactory_IPackageData {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct BSTScatterTableEntry_BSFixedString_IBSTCreator_IPackageData__ptr { uint64_t Key; void* Value; BSTScatterTableEntry_BSFixedString_IBSTCreator_IPackageData__ptr* pNext; };

struct BSTStaticHashMapBase_ScatterTableType {
    uint8_t pad0[0x4];
    uint32_t uiSize;
    uint8_t pad8[0x8];
    BSTScatterTableEntry_BSFixedString_IBSTCreator_IPackageData__ptr* pTerminator;
    uint8_t pad18[0x1800];
    BSTScatterTableEntry_BSFixedString_IBSTCreator_IPackageData__ptr* pTable;

    __forceinline BSTScatterTableEntry_BSFixedString_IBSTCreator_IPackageData__ptr* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        BSTScatterTableEntry_BSFixedString_IBSTCreator_IPackageData__ptr* result = 0;
        if (pTable) {
            BSTScatterTableEntry_BSFixedString_IBSTCreator_IPackageData__ptr* e = &pTable[hash & (uiSize - 1)];
            if (e && e->pNext) {
                do {
                    if (e->Key == key) { result = e; break; }
                    e = e->pNext;
                } while (e && e != pTerminator);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x8];
    BSTStaticHashMapBase_ScatterTableType table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* table, const uint64_t& arName)
{
    void* value = 0;
    BSTScatterTableEntry_BSFixedString_IBSTCreator_IPackageData__ptr* e = table->table.find(arName);
    if (e)
        value = e->Value;
    return value;
}
}   // namespace ns_BSTFactoryManager_GetFactory_IPackageData

// @f4 0x1406a9030  bscore/BSTArray.inl:1486
extern const char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView* view, uint32_t index, uint32_t width);

void BSTArray_IPackageData_BSScrapArrayAllocator_InitialReserve(void* self, uint32_t index)
{
    DispatchView view = { BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x18, &view, index, 8);
}

// @f4 0x1406a9070  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BGSPackageDataNameMap {
struct BGSPackageDataNameMap_NameMapData;  // BGSPackageDataNameMap::NameMapData

// BSTArray<BGSPackageDataNameMap::NameMapData, BSTArrayHeapAllocator>
struct BGSPackageDataNameMap_NameMapDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSPackageDataNameMap_NameMapDataArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 16  /* sizeof(BGSPackageDataNameMap::NameMapData) */);
}
}   // namespace ns_BSTArray_MoveItems_BGSPackageDataNameMap

// @f4 0x1406a90a0  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_IPackageData()
{
}

// @f4 0x1406a90b0  bscore/bstsingleton.h:412
// src: PC_PDB_2019 0x1406a90b0
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<IPackageData>,64,BSTSingletonImplicit> >::QInstance

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);


// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char BSTScatterTableKernel_deadbeef_IPackageData;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&BSTScatterTableKernel_deadbeef_IPackageData), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[(N<=8?8:N<=16?16:N<=32?32:N<=64?64:N<=128?128:N<=256?256:N<=512?512:1024)];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};


typedef BSTFactoryManager<BSFixedString, IBSTCreator<IPackageData>, 256, BSTSingletonImplicit> FactoryInstance;

extern unsigned int BSTSingletonImplicit_initBarrier_IPackageData;
extern uint32_t BSTSingletonImplicit_local_static_guard_IPackageData;
extern FactoryInstance BSTSingletonImplicit_instance_IPackageData;
void atexit_BSTSingletonImplicit_instance_IPackageData();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int witness = BSTSingletonImplicit_initBarrier_IPackageData;
    if (witness != 2)
    {
        witness = (unsigned int)_InterlockedCompareExchange((long*)&BSTSingletonImplicit_initBarrier_IPackageData, 1, 0);
        if (witness == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                witness = BSTSingletonImplicit_initBarrier_IPackageData;
            } while (witness == 1);
        }
    }

    if (!(BSTSingletonImplicit_local_static_guard_IPackageData & 1))
    {
        BSTSingletonImplicit_local_static_guard_IPackageData |= 1;
        new (&BSTSingletonImplicit_instance_IPackageData) FactoryInstance;
        atexit(atexit_BSTSingletonImplicit_instance_IPackageData);
    }

    if (witness == 0)
    {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_IPackageData = 2;
    }
    return BSTSingletonImplicit_instance_IPackageData;
}

// @f4 0x1406a91e0  bscore/BSTArray.inl:1040
namespace ns_BSTArray_BGSPackageDataNameMap_NameMapData_BSTArrayHeapAllocator_Remove {
// BSTArray_BGSPackageDataNameMap_NameMapData_BSTArrayHeapAllocator_Remove: removes a run of pairs from an array of string-keyed pairs: a run as long as the array just empties it;
// otherwise the run's pairs are destroyed and the pairs after them move down. The array uses include/ BSTArray.h;
// BSFixedString's destructor is bound by name; the pair and the owning struct are private stand-ins in own words.

class BSFixedString
{
public:
    ~BSFixedString();

    uint8_t unknown000[0x8];
};

struct StringPair
{
    BSFixedString key;
    void* value;
};

static inline void DestroyPairs(StringPair* first, uint32_t count)
{
    for (uint32_t i = 0; i < count; ++i)
        first[i].~StringPair();
}

struct StringPairArray
{
    void BSTArray_BGSPackageDataNameMap_NameMapData_BSTArrayHeapAllocator_Remove(uint32_t index, uint32_t count);

    StringPair* data() { return static_cast<StringPair*>(allocator.data); }

    void clear()
    {
        if (allocator.data)
        {
            DestroyPairs(data(), base.size);
            base.size = 0;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void StringPairArray::BSTArray_BGSPackageDataNameMap_NameMapData_BSTArrayHeapAllocator_Remove(uint32_t aiIndex, uint32_t aiHowMany)
{
    if (aiHowMany == base.size)
    {
        clear();
    }
    else
    {
        StringPair* first = data() + aiIndex;
        DestroyPairs(first, aiHowMany);
        base.MoveItems(allocator.data, aiIndex, aiIndex + aiHowMany, base.size - aiIndex - aiHowMany, sizeof(StringPair));
        base.size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_BGSPackageDataNameMap_NameMapData_BSTArrayHeapAllocator_Remove

// @f4 0x1406a92a0  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_BGSPackageDataNameMap {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_BGSPackageDataNameMap(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_BGSPackageDataNameMap(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 16);
}
}   // namespace ns_BSTArray_SetAllocSize_BGSPackageDataNameMap

// @f4 0x142bb8420
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char instance_at_8_BGSNamedPackageData;
void BSTScatterTableBase_dtor_IPackageData(void *object);

void atexit_BSTSingletonImplicit_instance_IPackageData() { BSTScatterTableBase_dtor_IPackageData(&instance_at_8_BGSNamedPackageData); }
