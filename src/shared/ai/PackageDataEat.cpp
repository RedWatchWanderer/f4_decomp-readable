// Functions of shared/ai/PackageDataEat in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <new>
#include <stddef.h>

// @f4 0x140722df0
namespace ns_TESEatPackageData_ctor {
extern void* TESEatPackageData_vftable[];

void** TESEatPackageData_ctor(void** apThis)
{
	apThis[1] = 0;
	*apThis = TESEatPackageData_vftable;
	return apThis;
}
}   // namespace ns_TESEatPackageData_ctor

// @f4 0x140722e50
namespace ns_TESEatPackageData_Copy {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// A heap-allocated record with a virtual destructor.
class EatRecord
{
public:
    virtual ~EatRecord();
};

EatRecord* PackageLocation_ctor_void(void* memory);
void PackageLocation_Copy(EatRecord* record, EatRecord* source, int32_t flags);

class TESPackageData
{
public:
    virtual ~TESPackageData();
};

class TESEatPackageData : public TESPackageData
{
public:
    EatRecord* record;
};

class PackageHolder
{
public:
    void* unk00;
    EatRecord* record;

    void TESEatPackageData_Copy(TESPackageData* source);
};

inline void* AllocateRecord(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// Copies the eat-package record of the source into this holder, replacing any record held.
void PackageHolder::TESEatPackageData_Copy(TESPackageData* source)
{
    TESEatPackageData* eat = dynamic_cast<TESEatPackageData*>(source);
    if (eat)
    {
        if (record)
        {
            delete record;
            record = 0;
        }
        if (eat->record)
        {
            void* memory = AllocateRecord(0x20);
            record = memory ? PackageLocation_ctor_void(memory) : 0;
            PackageLocation_Copy(record, eat->record, 0);
        }
    }
}
}   // namespace ns_TESEatPackageData_Copy

// @f4 0x140722f20
namespace ns_TESEatPackageData_Compare {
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

class TESEatPackageData : public TESPackageData
{
  public:
    virtual ~TESEatPackageData();
    bool Compare(TESPackageData* pkOtherData);

    AF50Location* m_pkLocation;
};


bool TESEatPackageData::Compare(TESPackageData* pkOtherData)
{
    TESEatPackageData* pkOther = dynamic_cast<TESEatPackageData*>(pkOtherData);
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
}   // namespace ns_TESEatPackageData_Compare

// @f4 0x140722f90
namespace ns_TESEatPackageData_InitItem {
// src: RTTI .?AVTESEatPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class TESEatPackageData {
public:
    virtual void InitItem();  // vtable slot 3
};

// Does nothing in this class.
void TESEatPackageData::InitItem()
{
}
}   // namespace ns_TESEatPackageData_InitItem

// @f4 0x140722fa0
namespace ns_TESEatPackageData_SaveGame {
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

class TESEatPackageData : public TESPackageData
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    PackageLocation* pSearchLocation;
};

// src: PC_PDB_2019 0x140722fa0
void TESEatPackageData::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    bool bhasLocation = pSearchLocation != 0;
    apSaveGameBuffer->SaveData(&bhasLocation, 1, 0);
    if (bhasLocation)
        pSearchLocation->SaveGame(apSaveGameBuffer);
}
}   // namespace ns_TESEatPackageData_SaveGame

// @f4 0x140723020
namespace ns_TESEatPackageData_LoadGame {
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

void TESEatPackageData_LoadGame(Object* apThis, unsigned __int64 auiArg1)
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
}   // namespace ns_TESEatPackageData_LoadGame

// @f4 0x1407230b0
namespace ns_TESEatPackageData_scalar_deleting_dtor {
extern "C" void* TESEatPackageData_vftable;
extern "C" void* TESPackageData_vftable;
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct TESEatPackageData {
    void* vtable;
    void* unk08;
};

extern "C" TESEatPackageData* TESEatPackageData_scalar_deleting_dtor(TESEatPackageData* self, uint32_t flags)
{
    self->vtable = &TESEatPackageData_vftable;
    void* p = self->unk08;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*, int)>(vt[0])(p, 1);
    }
    self->vtable = &TESPackageData_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_TESEatPackageData_scalar_deleting_dtor
