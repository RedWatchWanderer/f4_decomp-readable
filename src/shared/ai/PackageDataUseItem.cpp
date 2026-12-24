// Functions of shared/ai/PackageDataUseItem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>

// @f4 0x140723c20
namespace ns_TESUseItemPackageData_ctor {
extern void* TESUseItemPackageData_vftable[];

void** TESUseItemPackageData_ctor(void** apThis)
{
	apThis[1] = 0;
	*apThis = TESUseItemPackageData_vftable;
	return apThis;
}
}   // namespace ns_TESUseItemPackageData_ctor

// @f4 0x140723c80
namespace ns_TESUseItemPackageData_Copy {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

class PackageLocation {
public:
    virtual ~PackageLocation();
};
PackageLocation* PackageLocation_ctor_void(void* memory);
void PackageLocation_Copy(PackageLocation* location, PackageLocation* source, int32_t flags);

class TESPackageData {
public:
    virtual ~TESPackageData();
};

class TESUseItemPackageData : public TESPackageData {
public:
    PackageLocation* location;
    void Copy(TESPackageData* source);
};

inline void* AllocatePackageLocation()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false);
}

void TESUseItemPackageData::Copy(TESPackageData* source)
{
    TESUseItemPackageData* useItem = dynamic_cast<TESUseItemPackageData*>(source);
    if (useItem) {
        if (location) {
            delete location;
            location = 0;
        }
        if (useItem->location) {
            void* memory = AllocatePackageLocation();
            location = memory ? PackageLocation_ctor_void(memory) : 0;
            PackageLocation_Copy(location, useItem->location, 0);
        }
    }
}
}   // namespace ns_TESUseItemPackageData_Copy

// @f4 0x140723d50
namespace ns_TESUseItemPackageData_Compare {
// src: New Vegas reference; FO4 target uses its address-specific name.
class AF50Location
{
  public:
    bool PackageLocation_Compare(AF50Location* pkOther);
};

class TESPackageData
{
  public:
    virtual ~TESPackageData();
};

class TESUseItemPackageData : public TESPackageData
{
  public:
    virtual ~TESUseItemPackageData();
    bool Compare(TESPackageData* pkOtherData);

    AF50Location* m_pkLocation;
};


bool TESUseItemPackageData::Compare(TESPackageData* pkOtherData)
{
    TESUseItemPackageData* pkOther = dynamic_cast<TESUseItemPackageData*>(pkOtherData);
    if (!pkOther)
        return true;

    if (m_pkLocation)
    {
        if (m_pkLocation->PackageLocation_Compare(pkOther->m_pkLocation))
            return true;
    }
    else if (pkOther->m_pkLocation)
    {
        return true;
    }
    return false;
}
}   // namespace ns_TESUseItemPackageData_Compare

// @f4 0x140723dc0
namespace ns_TESUseItemPackageData_InitItem {
// src: RTTI .?AVTESUseItemPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class TESUseItemPackageData {
public:
    virtual void InitItem();  // vtable slot 3
};

// Does nothing in this class.
void TESUseItemPackageData::InitItem()
{
}
}   // namespace ns_TESUseItemPackageData_InitItem

// @f4 0x140723dd0
namespace ns_TESUseItemPackageData_SaveGame {
class TESForm;

class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();
    void SaveDataEndian(const void* apData, unsigned auiLength, unsigned auiSize, unsigned auiVersion);
    void SaveData(const bool* apValues, unsigned auiLength, unsigned auiVersion)
    {
        if (auiLength == 1) {
            bool bValue = *apValues;
            unsigned uiEnd = uiPosition + 1;
            if (uiEnd > uiCapacity)
                ExpandBuffer(uiEnd);
            pBuffer[uiPosition] = bValue;
            uiPosition = uiEnd;
        } else {
            SaveDataEndian(apValues, auiLength, 1, auiVersion);
        }
    }

protected:
    void ExpandBuffer(unsigned auiSize);
    // Field names inferred from the buffer operations.
    unsigned char* pBuffer;
    unsigned uiCapacity;
    unsigned uiPosition;
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {};

class PackageLocation
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

class TESPackageData
{
public:
    virtual ~TESPackageData();
    virtual void Copy(TESPackageData* apSource, TESForm* apOwner);
    virtual bool Compare(TESPackageData* apOther);
    virtual void InitItem(TESForm* apForm);
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

class TESUseItemPackageData : public TESPackageData
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    PackageLocation* pSearchLocation;
};

// src: PC_PDB_2019 0x140723dd0
void TESUseItemPackageData::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    bool bhasLocation = pSearchLocation != 0;
    apSaveGameBuffer->SaveData(&bhasLocation, 1, 0);
    if (bhasLocation)
        pSearchLocation->SaveGame(apSaveGameBuffer);
}
}   // namespace ns_TESUseItemPackageData_SaveGame

// @f4 0x140723e50
namespace ns_TESUseItemPackageData_LoadGame {
struct Local18;
struct Object;

struct Local18
{
	unsigned char u0;
	char pad01[0x7];
};

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
unsigned __int64 BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);
void MemoryManager_UpdateInitState(void*, void*);
unsigned __int64 PackageLocation_ctor_void(unsigned __int64);
unsigned __int64 PackageLocation_LoadGame(unsigned __int64, unsigned __int64);

void TESUseItemPackageData_LoadGame(Object* apThis, unsigned __int64 auiArg1)
{
	Local18 kLocal18;
	kLocal18.u0 = 0;
	unsigned __int64 r0 = BGSLoadGameBuffer_LoadDataEndian(auiArg1, &kLocal18, 1, 1);
	unsigned __int64 v1;
	v1 = r0;
	if (kLocal18.u0)
	{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 r2 = (unsigned __int64)MemoryManager_Instance_cbuffer.Allocate(0x20, 0, false);
	unsigned __int64 v0;
	v0 = r2;
	if (r2)
	{
	unsigned __int64 r3 = PackageLocation_ctor_void(r2);
	v0 = r3;
	}
	apThis->u8 = v0;
	unsigned __int64 r4 = PackageLocation_LoadGame(v0, auiArg1);
	v1 = r4;
	}
}
}   // namespace ns_TESUseItemPackageData_LoadGame

// @f4 0x140723ee0
namespace ns_TESUseItemPackageData_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void* vf0(int);
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char TESPackageData_vftable[];
extern unsigned char TESUseItemPackageData_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* TESUseItemPackageData_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = TESUseItemPackageData_vftable;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf0(1);
    }
    apArg1->m0 = TESPackageData_vftable;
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
}   // namespace ns_TESUseItemPackageData_scalar_deleting_dtor
