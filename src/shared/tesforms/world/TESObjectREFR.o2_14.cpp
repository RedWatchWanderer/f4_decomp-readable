// Functions of shared/tesforms/world/TESObjectREFR in the original source (src: PDB 1.10.155).
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSPointerHandle.h"
#include "MemoryManager.h"
#include "TESObjectREFR.h"
#include <stddef.h>

// @f4 0x140412d00
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace ns_RefrAudioUtils_InitRefrLoopingSound {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

// src: PDB 1.10.155 (Shared/TESForms/World/TESObjectREFR.cpp)
class BGSSoundDescriptorForm
{
public:
    float GetMaxAudibleDistance() const;    // 0x1404bf060
};

class BSAudioManager
{
public:
    float GetListenerDistanceSq(const NiPoint3& position) const;    // 0x141accf70
};

namespace RefrAudioUtils
{
    // src: PDB 1.10.155 - the looping sound started on one reference
    class RefrLoopingSoundEntry
    {
    public:
        long uiRefCount;                        // 0x00 (intrusive reference count)
        const BGSSoundDescriptorForm* pSound;   // 0x08
        float MaxDistSq;                        // 0x10
        bool Active;                            // 0x14

        RefrLoopingSoundEntry(const BGSSoundDescriptorForm* apSound, float afMaxDistSq, bool abActive)
            : uiRefCount(0), pSound(apSound), MaxDistSq(afMaxDistSq), Active(abActive)
        {
        }

        static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    };
}

// The map's value type: the smart pointer that keeps an entry alive while the map holds it.
struct RefrLoopingSoundEntryPtr
{
    RefrAudioUtils::RefrLoopingSoundEntry* pPtr;    // 0x00
};

// src: PDB 1.10.155 BSTScatterTableEntry<BSPointerHandle<TESObjectREFR>,BSTSmartPointer<RefrLoopingSoundEntry> >
// The key is the reference's handle, the value the entry's smart pointer, the chain link sits at 0x10.
struct RefrLoopingSoundTableEntry
{
    unsigned int iBits;             // 0x00 (BSPointerHandle<TESObjectREFR> key)
    unsigned int uiGap04;           // 0x04
    RefrLoopingSoundEntryPtr Value; // 0x08
    RefrLoopingSoundTableEntry* pNext;  // 0x10
};

// src: PDB 1.10.155 (BSTScatterTableKernel layout; the empty policy bases leave the gaps)
struct RefrLoopingSoundTable
{
    unsigned int uiGap00;                       // 0x00
    unsigned int uiSize;                        // 0x04
    unsigned int uiFree;                        // 0x08
    unsigned int uiLastFree;                    // 0x0c
    RefrLoopingSoundTableEntry* pTerminator;    // 0x10
    unsigned __int64 uiGap18;                   // 0x18
    RefrLoopingSoundTableEntry* pTable;         // 0x20
};

struct NoOpPreviousValueFunctor
{
};

extern const float real_3f8ccccd;                    // 1.1f
extern const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_21_5_hNull;  // the null reference handle
extern BSSpinLock RefrAudioUtils_RefrLoopLock;                     // RefrAudioUtils::RefrLoopLock
extern unsigned char MemoryManager_Instance_cbuffer[];                // MemoryManager::Instance()'s buffer
extern unsigned int MemoryManager_Instance_uiinitFence;                   // MemoryManager::Instance()'s init fence
extern RefrLoopingSoundTable RefrAudioUtils_RefrLoopingSoundMap_at_8;          // RefrAudioUtils::RefrLoopingSoundMap

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apObject);
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > GetHandle(T* apObject);
};

// @f4-second-body 0x14000aac0
template <class T, class Manager>
inline BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > BSPointerHandleManagerInterface<T, Manager>::GetHandle(T* apObject)
{
    if (apObject && !(apObject->BSHandleRefObject::GetRefCount() & 0x3FF))
        return BSUntypedPointerHandle_21_5_hNull;
    return CreateHandle(apObject);
}

void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int& uiResult, unsigned int uiValue, unsigned int uiStart); // BSCRC32::GenerateCRC
const BGSSoundDescriptorForm* GetSoundForBaseObj_TESObjectREFR(const TESObjectREFR& arRef);               // GetSoundForBaseObj
bool BGSSoundDescriptorForm_GetIsLoop(const BGSSoundDescriptorForm* pSound);                             // BGSSoundDescriptorForm::GetIsLoop
BSAudioManager* BSAudioManager_QInstance();                                                      // BSAudioManager::QInstance
void StartLoopingSoundOnRefr_TESObjectREFR_u_short(TESObjectREFR& arRef, unsigned short usMode);                      // StartLoopingSoundOnRefr
bool BSTScatterTableKernel_SetAt_TESObjectREFR_2(RefrLoopingSoundTable* pTable, RefrLoopingSoundTableEntry* pEntries, unsigned int uiHash,
                   const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& refKey,
                   const RefrLoopingSoundEntryPtr& spValue, NoOpPreviousValueFunctor& prevValue);  // SetAt
void BSTScatterTableBase_Rehash_TESObjectREFR_2(RefrLoopingSoundTable* pTable);                                    // Rehash
void MemoryManager_UpdateInitState(unsigned char* pBuffer, unsigned int* puiInitFence);               // MemoryManager::UpdateInitState
void MemoryManager_Deallocate(unsigned char* pBuffer, void* pMemory, bool bAligned);             // MemoryManager::Deallocate

namespace RefrAudioUtils
{
    void InitRefrLoopingSound(TESObjectREFR& arRef);
}

typedef RefrAudioUtils::RefrLoopingSoundEntry LoopEntry;
static_assert(sizeof(LoopEntry)==24, "loop size");
static_assert(offsetof(LoopEntry,uiRefCount)==0, "reference count");
static_assert(offsetof(LoopEntry,pSound)==8, "descriptor");
static_assert(offsetof(LoopEntry,MaxDistSq)==16, "distance");
static_assert(offsetof(LoopEntry,Active)==20, "active flag");
static_assert(sizeof(RefrLoopingSoundTableEntry)==24, "slot stride");
static_assert(offsetof(RefrLoopingSoundTableEntry,pNext)==16, "link");
static_assert(offsetof(RefrLoopingSoundTable,pTable)==32, "slots");
static_assert(offsetof(RefrLoopingSoundTable,uiSize)==4, "capacity");
static inline unsigned int HashLoopHandle(unsigned int bits)
{
    unsigned int hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(hash,bits,0);
    return hash;
}
// src: PC_PDB_2019 0x140412d00
// Starts the looping sound the reference's base object asks for and records it in the looping sound map.
void RefrAudioUtils::InitRefrLoopingSound(TESObjectREFR& arRef)
{
    RefrAudioUtils_RefrLoopLock.Lock();

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > refHndl =
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(&arRef);

    // Q14: Keep the lookup key in its handle type and refresh it after retaining the entry.
    BSUntypedPointerHandle<21, 5> lookupKey = refHndl;
    const unsigned int aiCRC = HashLoopHandle(lookupKey.iBits);

    RefrLoopingSoundTableEntry* pExisting = nullptr;  // Q14: entry found by the walk, kept for the bytes (the PDB lists no such local)
    RefrLoopingSoundTableEntry* pTable = RefrAudioUtils_RefrLoopingSoundMap_at_8.pTable;
    if (pTable != nullptr)
    {
        RefrLoopingSoundTableEntry* pEntry = &pTable[aiCRC & (RefrAudioUtils_RefrLoopingSoundMap_at_8.uiSize - 1)];
        if (pEntry != nullptr && pEntry->pNext != nullptr)
        {
            do
            {
                if (pEntry->iBits == lookupKey.iBits)
                {
                    pExisting = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (pEntry == nullptr)
                {
                    break;
                }
            } while (pEntry != RefrAudioUtils_RefrLoopingSoundMap_at_8.pTerminator);
        }
    }

    if (pExisting == nullptr)
    {
        const BGSSoundDescriptorForm* pSound = GetSoundForBaseObj_TESObjectREFR(arRef);
        if (pSound != nullptr)
        {
            float fMaxAudibleDistance = pSound->GetMaxAudibleDistance() * real_3f8ccccd;
            float fMaxDistSq = fMaxAudibleDistance * fMaxAudibleDistance;
            bool bActive = fMaxDistSq >= BSAudioManager_QInstance()->GetListenerDistanceSq(arRef.data.Location);

            if (BGSSoundDescriptorForm_GetIsLoop(pSound))
            {
                if (bActive)
                    StartLoopingSoundOnRefr_TESObjectREFR_u_short(arRef, 0);

                RefrAudioUtils::RefrLoopingSoundEntry* pEntry =
                    new RefrAudioUtils::RefrLoopingSoundEntry(pSound, fMaxDistSq, bActive);

                RefrLoopingSoundEntryPtr newEntry;
                newEntry.pPtr = pEntry;
                if (pEntry != nullptr)
                {
                    _InterlockedIncrement(&pEntry->uiRefCount);
                    lookupKey = refHndl;
                }

                const unsigned int insertHash = HashLoopHandle(lookupKey.iBits);
                NoOpPreviousValueFunctor prevValue;
                while (!BSTScatterTableKernel_SetAt_TESObjectREFR_2(&RefrAudioUtils_RefrLoopingSoundMap_at_8, RefrAudioUtils_RefrLoopingSoundMap_at_8.pTable, insertHash, refHndl, newEntry, prevValue))
                {
                    BSTScatterTableBase_Rehash_TESObjectREFR_2(&RefrAudioUtils_RefrLoopingSoundMap_at_8);
                }

                if (pEntry != nullptr && _InterlockedDecrement(&pEntry->uiRefCount) == 0)
                {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pEntry, false);
                }
            }
            else if (bActive)
            {
                StartLoopingSoundOnRefr_TESObjectREFR_u_short(arRef, 0);
            }
        }
    }

    RefrAudioUtils_RefrLoopLock.Unlock();
}
static_assert(offsetof(RefrLoopingSoundTableEntry, iBits) == 0, "RefrLoopingSoundTableEntry iBits");
static_assert(offsetof(RefrLoopingSoundTableEntry, Value) == 8, "RefrLoopingSoundTableEntry Value");
static_assert(offsetof(RefrLoopingSoundTable, pTerminator) == 16, "RefrLoopingSoundTable pTerminator");
static_assert(sizeof(RefrLoopingSoundEntryPtr) == 8, "RefrLoopingSoundEntryPtr size");

}   // namespace ns_RefrAudioUtils_InitRefrLoopingSound
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
