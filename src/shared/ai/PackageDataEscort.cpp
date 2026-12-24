// Functions of shared/ai/PackageDataEscort in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>

// @f4 0x140723130
namespace ns_TESEscortPackageData_ctor_PackageDataEscort {
struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned int u10;
};
extern void* TESEscortPackageData_vftable[];

Object* TESEscortPackageData_ctor_PackageDataEscort(Object* apThis)
{
	apThis->u8 = 0;
	apThis->u10 = 0xc8;
	apThis->pVtable = TESEscortPackageData_vftable;
	return apThis;
}
}   // namespace ns_TESEscortPackageData_ctor_PackageDataEscort

// @f4 0x140723160
namespace ns_TESEscortPackageData_ctor_PACK_ESCORT_DATA {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned int u10;
};

struct Arg1
{
	unsigned int u0;
};

extern void* TESEscortPackageData_vftable[];

Object* TESEscortPackageData_ctor_PACK_ESCORT_DATA(Object* apThis, Arg1* apArg1)
{
	apThis->u8 = 0;
	apThis->pVtable = TESEscortPackageData_vftable;
	apThis->u10 = apArg1->u0;
	return apThis;
}
}   // namespace ns_TESEscortPackageData_ctor_PACK_ESCORT_DATA

// @f4 0x1407231d0
namespace ns_TESEscortPackageData_Copy {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    int m10; // +0x10
};

struct Object2
{
    virtual void* vf0(int);
};

struct Object3
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    int m10; // +0x10
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char TESPackageData_RTTI_Type_Descriptor[];
extern unsigned char TESEscortPackageData_RTTI_Type_Descriptor[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* PackageLocation_ctor(void*);
void* PackageLocation_Copy(void*, void*, int);
void* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);
Object3* RTDynamicCast(void*, int, void*, void*, int);

void TESEscortPackageData_Copy(Object* apArg1, void* apArg2)
{
    Object3* result = (Object3*)(RTDynamicCast(apArg2, 0, TESPackageData_RTTI_Type_Descriptor, TESEscortPackageData_RTTI_Type_Descriptor, 0));
    void* value9 = 0;
    if (result != 0)
    {
        if (apArg1->m8 != 0)
        {
            apArg1->m8->vf0(0 + 1);
            apArg1->m8 = 0;
        }
        void* value8 = 0;
        if (result->m8 != 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            void* result4 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x20, 0, 0);
            void* value6 = 0;
            if (result4 != 0)
            {
                void* result5 = PackageLocation_ctor(result4);
                value6 = result5;
            }
            apArg1->m8 = (Object2*)value6;
            PackageLocation_Copy(value6, result->m8, 0);
            value8 = value6;
        }
        apArg1->m10 = result->m10;
        value9 = value8;
    }
}
}   // namespace ns_TESEscortPackageData_Copy

// @f4 0x1407232a0
namespace ns_TESEscortPackageData_Compare {
// src: New Vegas reference; FO4 target uses its address-specific name.
class TESPackageData { public: virtual ~TESPackageData(); };
class TESEscortPackageData { public: virtual ~TESEscortPackageData(); };
struct LocationDescriptor;
struct EscortLocationComparison { bool PackageLocation_Compare(LocationDescriptor*); };
struct EscortComparison {
 void* m_vtbl; LocationDescriptor* m_pPackageTarget; int m_iValue;
 bool TESEscortPackageData_Compare(TESPackageData* compare);
};
bool EscortComparison::TESEscortPackageData_Compare(TESPackageData* compare)
{
    EscortComparison* other = reinterpret_cast<EscortComparison*>(dynamic_cast<TESEscortPackageData*>(compare));
    if (!other)
        return true;
    if (m_pPackageTarget)
    {
        if (reinterpret_cast<EscortLocationComparison*>(m_pPackageTarget)->PackageLocation_Compare(other->m_pPackageTarget))
            return true;
    }
    else if (other->m_pPackageTarget)
    {
        return true;
    }
    if (m_iValue != other->m_iValue)
        return true;
    return false;
}
}   // namespace ns_TESEscortPackageData_Compare

// @f4 0x140723330
namespace ns_TESEscortPackageData_InitItem {
// src: RTTI .?AVTESEscortPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class TESEscortPackageData {
public:
    virtual void InitItem();  // vtable slot 3
};

// Does nothing in this class.
void TESEscortPackageData::InitItem()
{
}
}   // namespace ns_TESEscortPackageData_InitItem

// @f4 0x140723340
namespace ns_TESEscortPackageData_SaveGame {
// src: PC_PDB_2019 0x140723340 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, the save helpers' layering)

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overloads used here
// and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any other
// size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do
// (SaveData for int 0x140025db0 and for bool 0x140006c00)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const int* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(int))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(int), aiUnusuedMetaDataArg);
    }

    void SaveData(const bool* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(bool))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(bool), aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

// src: PDB 1.10.155 (SaveGame)
class PackageLocation
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

// src: PDB 1.10.155 (the virtual destructor, SaveGame); a private stand-in until include/ has it
class TESPackageData
{
public:
    virtual ~TESPackageData();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

// src: PDB 1.10.155 (base, members, SaveGame)
class TESEscortPackageData : public TESPackageData
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

private:
    PackageLocation* pSearchLocation;
    int iFollowPackRadius;
};

// Saves the follow radius, whether there is a search location and, if there is, the location. The metadata
// argument is unused by these writes and the game's code shows no value for it: written 0.
void TESEscortPackageData::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->SaveData(&iFollowPackRadius, sizeof(iFollowPackRadius), 0);
    bool bhasLocation = pSearchLocation != 0;
    apSaveGameBuffer->SaveData(&bhasLocation, sizeof(bhasLocation), 0);
    if (bhasLocation)
        pSearchLocation->SaveGame(apSaveGameBuffer);
}
}   // namespace ns_TESEscortPackageData_SaveGame

// @f4 0x1407233e0
namespace ns_TESEscortPackageData_LoadGame {
// src: pack owner (TESEscortPackageData, virtual function slot 5)

class BGSLoadGameBuffer
{
public:
    void* unk00;
};

extern MemoryManager MemoryManager_Instance_cbuffer;  // the memory manager
extern uint32_t MemoryManager_Instance_uiinitFence;       // MemoryManager::FlagsMemoryManager

// BGSLoadGameBuffer::LoadDataEndian, MemoryManager::UpdateInitState, and the
// sub-object's constructor/loader.
extern void BGSLoadGameBuffer_LoadDataEndian(BGSLoadGameBuffer* buffer, void* data, uint32_t size, uint32_t count);
extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* flags);
extern void* PackageLocation_ctor(void* object);
extern void PackageLocation_LoadGame(void* object, BGSLoadGameBuffer* buffer);

struct TESEscortPackageData
{
    void* unk00;
    void* extra;
    uint32_t unk10;
    uint32_t unk14;
};

void TESEscortPackageData_LoadGame(TESEscortPackageData* data, BGSLoadGameBuffer* buffer)
{
    BGSLoadGameBuffer_LoadDataEndian(buffer, &data->unk10, 4, 4);

    uint8_t hasExtra = 0;
    BGSLoadGameBuffer_LoadDataEndian(buffer, &hasExtra, 1, 1);
    if (hasExtra)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        void* extra = MemoryManager_Instance_cbuffer.Allocate(0x20, 0, false);
        if (extra)
            extra = PackageLocation_ctor(extra);

        data->extra = extra;
        PackageLocation_LoadGame(extra, buffer);
    }
}
}   // namespace ns_TESEscortPackageData_LoadGame

// @f4 0x140723480
namespace ns_TESEscortPackageData_scalar_deleting_dtor {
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
extern unsigned char TESEscortPackageData_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* TESEscortPackageData_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = TESEscortPackageData_vftable;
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
}   // namespace ns_TESEscortPackageData_scalar_deleting_dtor
