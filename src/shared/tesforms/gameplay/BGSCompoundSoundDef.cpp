// Functions of shared/tesforms/gameplay/BGSCompoundSoundDef in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "TESForm.h"
#include <string.h>
#include <new>
#include "BSTSmallArrayHeapAllocator_24.h"
#include <stddef.h>
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "shared/BSISoundDescriptor.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BSTSetKeyValuePolicy.h"
#include "shared/Counts.h"
#include "shared/HashMap.h"
#include "shared/PolymorphicObject.h"
#include "shared/ScatterGrowSlot.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableCounts.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "shared/IBSTCreator.h"
#include "BSTArray_inst.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/BGSSoundCategory.h"
#include "enums/BSCRC32.h"
#include "enums/BSContainer.h"

// @f4 0x1402cdff0  shared/tesforms/gameplay/BGSCompoundSoundDef.cpp:189
namespace ns_BGSCompoundSoundDef_ctor {
// src: PC_PDB_2019 0x1402cdff0 (class layout from the same build)
extern char BSTScatterTableKernel_deadbeef_BGSSoundDescriptorForm_BSTSetKeyValuePolicy[];   // the scatter table's empty-sentinel ("deadbeef")

class BGSSoundDescriptorForm;
struct BSTScatterTableDefaultHashPolicy {};

class BGSSoundDescriptor
{
public:
    BGSSoundDescriptor() : pCategory(0), uiAlternateID(0) {}
    virtual ~BGSSoundDescriptor();

    uint64_t pCategory;   // 08
    uint32_t uiAlternateID;   // 10
};

template <class T, class HashPolicy>
class BSTSet
{
public:
    BSTSet() : unk0C(0), uiAlternateID(0), unk14(0), unk18(BSTScatterTableKernel_deadbeef_BGSSoundDescriptorForm_BSTSetKeyValuePolicy), unk28(0) {}

    uint64_t unk00;        // 00
    uint32_t pCategory;        // 08
    uint32_t unk0C;   // 0C
    uint32_t uiAlternateID;       // 10
    uint32_t unk14;   // 14
    void* unk18;       // 18
    uint64_t unk20;        // 20
    void* unk28;        // 28
};

class BGSCompoundSoundDef : public BGSSoundDescriptor
{
public:
    BGSCompoundSoundDef();

    BSTSet<BGSSoundDescriptorForm*, BSTScatterTableDefaultHashPolicy> kChildDescriptors;   // 18
};

BGSCompoundSoundDef::BGSCompoundSoundDef()
{
}
}   // namespace ns_BGSCompoundSoundDef_ctor

// @f4 0x1402ce030  shared/tesforms/gameplay/BGSCompoundSoundDef.cpp:193
namespace ns_BGSCompoundSoundDef_dtor {
extern const void* const BGSCompoundSoundDef_vftable[];
extern void BSTScatterTableBase_dtor_BGSSoundDescriptorForm_BSTSetKeyValuePolicy(void*);
extern void BGSSoundDescriptor_dtor(void*);

// src: REASONED uses the class dispatch identified by RTTI, then destroys the member and base in order.
void DestroyBGSCompoundSoundDef(uint8_t* object) {
    *reinterpret_cast<const void* const**>(object) = BGSCompoundSoundDef_vftable;
    BSTScatterTableBase_dtor_BGSSoundDescriptorForm_BSTSetKeyValuePolicy(object + 0x20);
    BGSSoundDescriptor_dtor(object);
}
}   // namespace ns_BGSCompoundSoundDef_dtor

// @f4 0x1402ce190  shared/tesforms/gameplay/BGSCompoundSoundDef.cpp:218
namespace ns_BGSCompoundSoundDef_Load {
enum ChunkID
{
    CHUNK_DNAM = 0x4D414E44,
    CHUNK_GNAM = 0x4D414E47,
    CHUNK_SNAM = 0x4D414E53,
};

class TESFile
{
public:
    ChunkID GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    bool GetChunkData(void* buffer, uint32_t size);             // reads the current chunk
};

namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

class BGSSoundDescriptorForm;

// src: PC_PDB_2019 (BSTScatterTableEntry<BGSSoundDescriptorForm*, ..., BSTSetKeyValuePolicy>)
struct BSTScatterTableEntry
{
    BGSSoundDescriptorForm* Item;    // 00
    BSTScatterTableEntry* pNext;            // 08
};

// src: PC_PDB_2019 (BSTScatterTableBase of the BSTSet; layout from the code)
struct BSTScatterTable
{
    void BSTScatterTableBase_Rehash_BGSSoundDescriptorForm_BSTSetKeyValuePolicy();                                         // Rehash (grows the table)

    static uint32_t CalcHash(BGSSoundDescriptorForm* apKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)apKey, 0);
        return hash;
    }

    // BSTScatterTable::GetFreeEntry, inlined.  src: reasoned name
    BSTScatterTableEntry* GetFreeEntry(BSTScatterTableEntry* apEntries)
    {
        BSTScatterTableEntry* free = 0;
        const uint32_t freeCount = uiFree;
        if (freeCount) {
            do {
                uiLastFree = (uiLastFree - 1) & (uiSize - 1);
                BSTScatterTableEntry* candidate = &apEntries[uiLastFree];
                if (!candidate->pNext)
                    free = candidate;
            } while (!free);
            uiFree = freeCount - 1;
        }
        return free;
    }

    // BSTScatterTable insert, inlined.  src: reasoned name
    void Insert(BGSSoundDescriptorForm* apKey)
    {
        const uint64_t hash = CalcHash(apKey);
        for (;;) {
            BSTScatterTableEntry* entries = pTable;
            if (entries) {
                const uint32_t mask = uiSize - 1;
                BSTScatterTableEntry* entry = &entries[hash & mask];
                if (!entry->pNext) {
                    BSTScatterTableEntry* sentinel = pTerminator;
                    entry->Item = apKey;
                    entry->pNext = sentinel;
                    --uiFree;
                    return;
                }
                BSTScatterTableEntry* iter = entry;
                do {
                    if (iter->Item == apKey)
                        return;
                    iter = iter->pNext;
                } while (iter != pTerminator);
                BSTScatterTableEntry* free = GetFreeEntry(entries);
                if (free) {
                    BSTScatterTableEntry* home = &entries[CalcHash(entry->Item) & (uiSize - 1)];
                    if (entry == home) {
                        BSTScatterTableEntry* next = entry->pNext;
                        free->Item = apKey;
                        free->pNext = next;
                        entry->pNext = free;
                    } else {
                        BSTScatterTableEntry* prev = home;
                        while (prev->pNext != entry)
                            prev = prev->pNext;
                        memcpy_s(free, sizeof(BSTScatterTableEntry), entry, sizeof(BSTScatterTableEntry));
                        prev->pNext = free;
                        entry->pNext = pTerminator;
                        entry->Item = apKey;
                    }
                    return;
                }
            }
            BSTScatterTableBase_Rehash_BGSSoundDescriptorForm_BSTSetKeyValuePolicy();
        }
    }

    uint8_t pad00[0x04];
    uint32_t uiSize;            // 04
    uint32_t uiFree;           // 08
    uint32_t uiLastFree;           // 0c
    BSTScatterTableEntry* pTerminator;      // 10
    uint8_t pad18[0x20 - 0x18];
    BSTScatterTableEntry* pTable;       // 20
};

// src: PC_PDB_2019 (BSTSet<BGSSoundDescriptorForm*, BSTScatterTableDefaultHashPolicy>)
struct SoundSet
{
    uint8_t pad00[0x08];
    BSTScatterTable m_table;          // 08
};

// src: PC_PDB_2019
class BGSSoundDescriptor
{
public:
    virtual ~BGSSoundDescriptor();
    virtual void DoResolve();
    virtual void DoMultiResolve();
    virtual void Load(TESFile* apFile);

    uint8_t pad08[0x18 - 0x08];
};

// src: PC_PDB_2019
class BGSCompoundSoundDef : public BGSSoundDescriptor
{
public:
    virtual void Load(TESFile* apFile);

    SoundSet kChildDescriptors;     // 18
};

// src: PC_PDB_2019 (BGSCompoundSoundDef::Load)
void BGSCompoundSoundDef::Load(TESFile* apFile)
{
    ChunkID chunk = apFile->GetTESChunk();
    while (chunk) {
        switch (chunk) {
        case CHUNK_DNAM: {
            uint32_t uitemp = 0;
            apFile->GetChunkData(&uitemp, sizeof(uitemp));
            BGSSoundDescriptorForm* pDescriptor = (BGSSoundDescriptorForm*)(uintptr_t)uitemp;
            kChildDescriptors.m_table.Insert(pDescriptor);
            break;
        }
        case CHUNK_GNAM:
        case CHUNK_SNAM:
            BGSSoundDescriptor::Load(apFile);
            break;
        }
        if (!apFile->NextChunk())
            break;
        chunk = apFile->GetTESChunk();
    }
}
}   // namespace ns_BGSCompoundSoundDef_Load

// @f4 0x1402ce390  shared/tesforms/gameplay/BGSCompoundSoundDef.cpp:177
namespace ns_BGSCompoundSoundDef_GetTypeS {
extern int uiCompoundSoundDefKey;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int BGSCompoundSoundDef_GetTypeS()
{
    if (uiCompoundSoundDefKey == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&uiCompoundSoundDefKey, "BGSCompoundSoundDef", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return uiCompoundSoundDefKey;
}
}   // namespace ns_BGSCompoundSoundDef_GetTypeS

// @f4 0x1402ce3d0  shared/tesforms/gameplay/BGSCompoundSoundDef.cpp:262
namespace ns_BGSCompoundSoundDef_DoGetMaxAudibleDistance {
// Evaluates the compound sound through the sub-object at +0x20.  src: traced
// callee
extern "C" void BSTScatterTableBase_ForEachImpl_MaxAudibleDistanceFunctor(void* pObject, float** ppValue);

// The compound sound definition.  src: RTTI (BGSCompoundSoundDef)
struct BGSCompoundSoundDef {
    uint8_t m_pad00[0x20];
};

// Returns the evaluated float value of the definition.  src: RTTI
// (BGSCompoundSoundDef, virtual function slot 8)
//
// The callee writes the value through the pointer pair: the pointer lives in
// the rdx home slot and points at the float in the rcx home slot.
float BGSCompoundSoundDef_DoGetMaxAudibleDistance(const BGSCompoundSoundDef* self)
{
    float fValue = 0.0f;
    float* pValue = &fValue;

    BSTScatterTableBase_ForEachImpl_MaxAudibleDistanceFunctor((char*)self + 0x20, &pValue);

    return fValue;
}
}   // namespace ns_BGSCompoundSoundDef_DoGetMaxAudibleDistance

// @f4 0x1402ce410  shared/tesforms/gameplay/BGSCompoundSoundDef.cpp:271
namespace ns_BGSCompoundSoundDef_DoGetIsLoop {
class BGSSoundDescriptorForm;

struct SoundDescriptorSet {
    struct Entry {
        BGSSoundDescriptorForm* descriptor;
        Entry* next;
    };

    unsigned int allocatorState;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    Entry* sentinel;
    char unknown18[8];
    Entry* entries;

    unsigned int size() const { return capacity - freeCount; }
};

struct SoundLoopVisitor {
    bool& isLoop;
};

struct SoundSetVisitor {
    const SoundLoopVisitor& visitor;
};

// Visits the first occupied descriptor, then stops.
extern "C" void BSTScatterTableBase_ForEachImpl_lambda_39952a63(const SoundDescriptorSet*, const SoundSetVisitor&);

class BGSCompoundSoundDef {
protected:
    virtual bool DoGetIsLoop() const;

private:
    char unknown08[0x18];
    SoundDescriptorSet descriptors;
};

// src: PC_PDB_2019 0x1402ce410
bool BGSCompoundSoundDef::DoGetIsLoop() const
{
    bool bisLoop = false;
    if (descriptors.size() != 0) {
        const SoundLoopVisitor visitor = { bisLoop };
        const SoundSetVisitor setVisitor = { visitor };
        BSTScatterTableBase_ForEachImpl_lambda_39952a63(&descriptors, setVisitor);
    }
    return bisLoop;
}
}   // namespace ns_BGSCompoundSoundDef_DoGetIsLoop

// @f4 0x1402ce460  shared/tesforms/gameplay/BGSCompoundSoundDef.cpp:288
namespace ns_BGSCompoundSoundDef_DoGetType {
extern int uiCompoundSoundDefKey;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int BGSCompoundSoundDef_DoGetType()
{
    if (uiCompoundSoundDefKey == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&uiCompoundSoundDefKey, "BGSCompoundSoundDef", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return uiCompoundSoundDefKey;
}
}   // namespace ns_BGSCompoundSoundDef_DoGetType

// @f4 0x1402ce4a0  shared/tesforms/gameplay/BGSCompoundSoundDef.cpp:296
uint64_t BSTScatterTableBase_ForEachImpl_AudibilityTestFunctor(uint64_t, uint64_t);

uint32_t BGSCompoundSoundDef_DoAudibilityTest(uint64_t self, float afDistance)
{
    struct LocalHelperState1 {
        float value1;
        uint8_t value2;
    };
    LocalHelperState1 kfunctor;
    uint64_t localState2;
    kfunctor.value1 = afDistance;
    kfunctor.value2 = 0;
    localState2 = reinterpret_cast<uintptr_t>(&kfunctor);
    BSTScatterTableBase_ForEachImpl_AudibilityTestFunctor((self + 0x20), reinterpret_cast<uintptr_t>(&localState2));
    const uint8_t value22 = kfunctor.value2;
    return static_cast<uint32_t>(value22);
}

// @f4 0x1402ce4e0  shared/tesforms/gameplay/BGSCompoundSoundDef.cpp:315
namespace ns_BGSCompoundSoundDef_DoResolve {
namespace BSISoundDescriptor
{
    struct Resolution;
    struct ExtraResolutionData;
}

struct BGSSoundDescriptorForm;

struct BGSSoundDescriptor
{
    virtual ~BGSSoundDescriptor();
    virtual bool DoResolve(BSISoundDescriptor::Resolution& arkResolution, float afDistance, BSISoundDescriptor::ExtraResolutionData* apData) const = 0;

    uint64_t pCategory;
    uint64_t unk10;
};

struct BSTScatterTableEntry
{
    BGSSoundDescriptorForm* Item;
    BSTScatterTableEntry* pNext;
};

struct BSTSet_BGSSoundDescriptorForm_ptr
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiSize;
    uint64_t unk10;
    uint64_t pTerminator;
    uint64_t unk20;
    BSTScatterTableEntry* pTable;

    struct Iterator
    {
        BSTScatterTableEntry* entry;
        BSTScatterTableEntry* end;

        Iterator(BSTScatterTableEntry* aEntries, uint32_t aCapacity)
        {
            entry = 0;
            end = 0;
            if (aEntries)
            {
                entry = aEntries;
                end = aEntries + aCapacity;
                bool occupied = false;
                while (!occupied && entry < end)
                {
                    if (entry->pNext)
                    {
                        occupied = true;
                    }
                    else
                    {
                        ++entry;
                    }
                }
            }
        }

        Iterator(BSTScatterTableEntry* aEntries, uint32_t aCapacity, bool)
        {
            entry = 0;
            end = 0;
            if (aEntries)
            {
                entry = aEntries + aCapacity;
                end = entry;
            }
        }

        void Advance()
        {
            do
            {
                ++entry;
            } while (entry < end && !entry->pNext);
        }

        bool operator!=(const Iterator& aOther) const
        {
            return entry != aOther.entry;
        }
    };

    Iterator begin() const
    {
        return Iterator(pTable, uiSize);
    }

    Iterator end() const
    {
        return Iterator(pTable, uiSize, true);
    }
};

struct ResolveLambda
{
    float* afDistance;
    BSISoundDescriptor::ExtraResolutionData** apData;
    float* fcurrMaxVol;
    bool* bresolved;
    BSISoundDescriptor::Resolution* arkResolution;
};

extern int BGSCompoundSoundDef_lambda_517a2518_operator_call(ResolveLambda* lambda, BGSSoundDescriptorForm* descriptor);

class BGSCompoundSoundDef : public BGSSoundDescriptor
{
public:
    BSTSet_BGSSoundDescriptorForm_ptr kChildDescriptors;

protected:
    virtual bool DoResolve(BSISoundDescriptor::Resolution& arkResolution, float afDistance, BSISoundDescriptor::ExtraResolutionData* apData) const;
};

// src: PC_PDB_2019 0x1402ce4e0
bool BGSCompoundSoundDef::DoResolve(BSISoundDescriptor::Resolution& arkResolution, float afDistance, BSISoundDescriptor::ExtraResolutionData* apData) const
{
    bool bresolved = false;
    float fcurrMaxVol = 0.0f;

    ResolveLambda lambda;
    lambda.afDistance = &afDistance;
    lambda.apData = &apData;
    lambda.fcurrMaxVol = &fcurrMaxVol;
    lambda.bresolved = &bresolved;
    lambda.arkResolution = &arkResolution;

    BSTSet_BGSSoundDescriptorForm_ptr::Iterator it = kChildDescriptors.begin();
    BSTSet_BGSSoundDescriptorForm_ptr::Iterator endIt = kChildDescriptors.end();
    int result = 1;
    while (it != endIt)
    {
        if (result != 1)
        {
            break;
        }
        result = BGSCompoundSoundDef_lambda_517a2518_operator_call(&lambda, it.entry->Item);
        it.Advance();
    }

    return bresolved;
}
}   // namespace ns_BGSCompoundSoundDef_DoResolve

// @f4 0x1402ce5c0  shared/tesforms/gameplay/BGSCompoundSoundDef.cpp:348
namespace ns_BGSCompoundSoundDef_DoMultiResolve {
// src: RTTI
class BSISoundDescriptor {
public:
    struct Resolution;
    struct ExtraResolutionData;
};

// src: PC_PDB_2019 0x1402ce5c0
template <class T>
class BSScrapArray;

// src: RTTI

// src: reasoned from the compound descriptor's hash set layout
struct BSTScatterTableDefaultHashPolicy;

// src: PC_PDB_2019 0x1402ce5c0
template <class T, class HashPolicy>
class BSTSet {
public:
    // src: reasoned from the scatter table entry layout
    struct Entry {
        T value;
        Entry* next;
    };

    // src: reasoned from the const set traversal
    class const_iterator {
    public:
        const_iterator(const Entry* entry, const Entry* end) : entry(entry), end(end) {}

        explicit const_iterator(const BSTSet& set) : entry(0), end(0)
        {
            if (set.entries) {
                entry = set.entries;
                end = set.entries + set.capacity;
                while (entry < end ? !entry->next : false)
                    ++entry;
            }
        }

        bool operator!=(const const_iterator& other) const { return entry != other.entry; }
        const T& operator*() const { return entry->value; }

        void operator++()
        {
            do {
                ++entry;
            } while (entry < end && !entry->next);
        }

    private:
        const Entry* entry;
        const Entry* end;
    };

    const_iterator begin() const { return const_iterator(*this); }

    const_iterator end() const
    {
        if (!entries)
            return const_iterator(0, 0);
        const Entry* last = entries + capacity;
        return const_iterator(last, last);
    }

private:
    uint64_t hashPolicyStorage;
    uint32_t tableState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* chainEnd;
    void* allocatorState;
    Entry* entries;
};

// src: PC_PDB_2019 0x1402ce5c0
class BGSSoundDescriptor {
protected:
    virtual bool DoMultiResolve(BSScrapArray<BSISoundDescriptor::Resolution>& arResolutionA,
                                BSISoundDescriptor::ExtraResolutionData* apData) const;

private:
    BGSSoundCategory* descriptorInterface;
    void* descriptorOwner;
};

// src: PC_PDB_2019 0x1402ce5c0
class BGSCompoundSoundDef : public BGSSoundDescriptor {
protected:
    virtual bool DoMultiResolve(BSScrapArray<BSISoundDescriptor::Resolution>& arResolutionA,
                                BSISoundDescriptor::ExtraResolutionData* apData) const;

private:
    BSTSet<BGSSoundDescriptorForm*, BSTScatterTableDefaultHashPolicy> kChildDescriptors;
};

// src: reasoned from the resolution callback's reference captures
struct ResolveChildDescriptor {
    BSISoundDescriptor::ExtraResolutionData*& apData;
    BSScrapArray<BSISoundDescriptor::Resolution>& arResolutionA;
    bool& bresult;
};

// src: reasoned from the child descriptor visitor's control flow
enum VisitResult { kStop, kContinue };

VisitResult BGSCompoundSoundDef_lambda_9a949e21_operator_call(const ResolveChildDescriptor* resolve, BGSSoundDescriptorForm* child);

// src: PC_PDB_2019 0x1402ce5c0
bool BGSCompoundSoundDef::DoMultiResolve(BSScrapArray<BSISoundDescriptor::Resolution>& arResolutionA,
                                       BSISoundDescriptor::ExtraResolutionData* apData) const
{
    bool bresult = false;
    ResolveChildDescriptor resolve = {apData, arResolutionA, bresult};
    auto child = kChildDescriptors.begin();
    const auto end = kChildDescriptors.end();
    VisitResult status = kContinue;
    for (; child != end && status == kContinue; ++child)
        status = BGSCompoundSoundDef_lambda_9a949e21_operator_call(&resolve, *child);
    return bresult;
}
}   // namespace ns_BGSCompoundSoundDef_DoMultiResolve

// @f4 0x1402ce6a0  shared/tesforms/gameplay/BGSCompoundSoundDef.cpp:305
// Always true (a trivial override).
bool BGSCompoundSoundDef_DoGetMultiResolves()
{
    return true;
}

// @f4 0x1402ce6b0  shared/tesforms/gameplay/BGSCompoundSoundDef.cpp:370
namespace ns_BGSCompoundSoundDef_DoHasChildForm {
class TESForm;
struct Request {
    void* pFormToCheckFor;
    uint32_t uiRecurseLimit;
    bool bFound;
};

struct Member { char data[8]; };
void BSTScatterTableBase_ForEachImpl_HasChildFormFunctor(Member* member, Request** request);

// src: RTTI (BGSCompoundSoundDef, virtual slot 10)
class BGSCompoundSoundDef {
public:
    virtual void Unknown00();
    virtual void DoResolve();
    virtual void DoMultiResolve();
    virtual void DoAudibilityTest();
    virtual void DoGetMultiResolves();
    virtual void InitItem();
    virtual void Load();
    virtual void DoGetType();
    virtual void DoGetMaxAudibleDistance();
    virtual void DoGetIsLoop();
    virtual bool Lookup(void* name, uint32_t value);   // slot 10 placeholder
    char pad[0x20 - 8];
    Member member;   // 0x20
    bool DoHasChildForm(void* name, uint32_t value);
};

bool BGSCompoundSoundDef::DoHasChildForm(void* apFormToCheckFor, uint32_t auiRecurseLimit)
{
    if (apFormToCheckFor) {
        Request kfunctor;
        kfunctor.pFormToCheckFor = apFormToCheckFor;
        kfunctor.uiRecurseLimit = auiRecurseLimit;
        kfunctor.bFound = false;
        Request* pointer = &kfunctor;
        BSTScatterTableBase_ForEachImpl_HasChildFormFunctor(&member, &pointer);
        return kfunctor.bFound;
    }
    return false;
}
}   // namespace ns_BGSCompoundSoundDef_DoHasChildForm

// @f4 0x1402ce700  shared/tesforms/gameplay/BGSCompoundSoundDef.cpp:48
namespace ns_ResolveDescriptorFormsFunctor_operator_call {

extern "C" {
void* TESForm_GetFile(void* pForm, int32_t iIdx);
void TESForm_AddCompileIndex(uint32_t* pFormID, void* pFile);
TESForm* TESForm_GetFormByNumericID(uint32_t uiFormID);
void TESForm_InitItem(TESForm* pForm);
bool BGSSoundDescriptorForm_HasChildForm(TESForm* pForm, void* pOwner, uint32_t uiType);
void BSCRC32_GenerateCRC_uint64(uint32_t* pOutHash, uint64_t ullKey, uint32_t uiSeed);
void BSTScatterTableBase_Rehash_BGSSoundDescriptorForm_BSTSetKeyValuePolicy(void* pBase);
}

struct BSTScatterTableEntry {
    TESForm* Item;
    BSTScatterTableEntry* pNext;
    __forceinline BSTScatterTableEntry(TESForm* k, BSTScatterTableEntry* n) : Item(k), pNext(n) {}
};

struct BSTSet_BGSSoundDescriptorForm_ptr {
    uint64_t pad00;
    uint32_t pad08;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry* pTerminator;
    uint64_t pad20;
    BSTScatterTableEntry* pTable;

    static __forceinline uint32_t Hash(TESForm* k) {
        uint32_t uiHash;
        BSCRC32_GenerateCRC_uint64(&uiHash, (uint64_t)k, 0);
        return uiHash;
    }

    __forceinline BSTScatterTableEntry* GetFreeEntry(BSTScatterTableEntry* pEntries) {
        BSTScatterTableEntry* pSpare = 0;
        if (uiFree) {
            uint32_t uiMask = uiSize - 1;
            do {
                uiLastFree = (uiLastFree - 1) & uiMask;
                BSTScatterTableEntry* pCand = &pEntries[uiLastFree];
                if (!pCand->pNext) {
                    pSpare = pCand;
                }
            } while (!pSpare);
            --uiFree;
        }
        return pSpare;
    }

    __forceinline int SetAtIfNotPresent(BSTScatterTableEntry* pEntries, uint32_t uiHash, TESForm* k) {
        int result = 0;
        if (pEntries) {
            BSTScatterTableEntry* pSlot = &pEntries[(uiSize - 1) & uiHash];
            if (!pSlot->pNext) {
                new (pSlot) BSTScatterTableEntry(k, pTerminator);
                --uiFree;
                result = 1;
            } else {
                BSTScatterTableEntry* pCur = pSlot;
                bool bFound = false;
                do {
                    if (pCur->Item == k) {
                        bFound = true;
                        break;
                    }
                    pCur = pCur->pNext;
                } while (pCur != pTerminator);
                if (bFound) {
                    result = -1;
                } else {
                    BSTScatterTableEntry* pSpare = GetFreeEntry(pEntries);
                    if (pSpare) {
                        uint32_t uiHomeHash = Hash(pSlot->Item);
                        BSTScatterTableEntry* pHome = &pEntries[(uiSize - 1) & uiHomeHash];
                        if (pSlot == pHome) {
                            new (pSpare) BSTScatterTableEntry(k, pSlot->pNext);
                            pSlot->pNext = pSpare;
                        } else {
                            BSTScatterTableEntry* pPrev = pHome;
                            while (pPrev->pNext != pSlot) {
                                pPrev = pPrev->pNext;
                            }
                            memcpy_s(pSpare, sizeof(BSTScatterTableEntry), pSlot, sizeof(BSTScatterTableEntry));
                            pPrev->pNext = pSpare;
                            new (pSlot) BSTScatterTableEntry(k, pTerminator);
                        }
                        result = 1;
                    }
                }
            }
        }
        return result;
    }

    __forceinline void Insert(TESForm* k) {
        uint32_t uiHash = Hash(k);
        while (!SetAtIfNotPresent(pTable, uiHash, k)) {
            BSTScatterTableBase_Rehash_BGSSoundDescriptorForm_BSTSetKeyValuePolicy(&pad08);
        }
    }
};

struct Ctx {
    void* pOwner;
    BSTSet_BGSSoundDescriptorForm_ptr kResolvedForms;
};

// Resolves a sound descriptor form by ID and inserts it into the scatter set.
// src: PC_PDB_2019 0x1402ce700
uint32_t CollectSoundDescriptor(Ctx* pCtx, uint64_t apDescriptor) {
    uint32_t uitemp = (uint32_t)apDescriptor;
    void* pFile = TESForm_GetFile(pCtx->pOwner, -1);
    TESForm_AddCompileIndex(&uitemp, pFile);
    TESForm* pForm = TESForm_GetFormByNumericID(uitemp);
    if (pForm && pForm->cFormType == SNDR_ID) {
        if (!((uint8_t)(pForm->iFormFlags >> 3) & 1)) {
            TESForm_InitItem(pForm);
        }
        if (!BGSSoundDescriptorForm_HasChildForm(pForm, pCtx->pOwner, 0x14)) {
            pCtx->kResolvedForms.Insert(pForm);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_ResolveDescriptorFormsFunctor_operator_call

// @f4 0x1402ce8f0  shared/tesforms/gameplay/BGSCompoundSoundDef.cpp:278
namespace ns_BGSCompoundSoundDef_lambda_39952a63_operator_call {
struct lambda_39952a63 { bool* bisLoop; };   // the members used here

uint64_t BGSSoundDescriptorForm_GetIsLoop(uint64_t);

uint32_t BGSCompoundSoundDef_lambda_39952a63_operator_call(lambda_39952a63* self, uint64_t apDesc)
{
    const uint64_t callResult1 = BGSSoundDescriptorForm_GetIsLoop(apDesc);
    const uint64_t value2 = reinterpret_cast<uint64_t>(self->bisLoop);
    *reinterpret_cast<uint8_t*>(value2) = static_cast<uint8_t>(callResult1);
    return BSContainer::Stop;
}
}   // namespace ns_BGSCompoundSoundDef_lambda_39952a63_operator_call

// @f4 0x1402ce950  shared/tesforms/gameplay/BGSCompoundSoundDef.cpp:319
namespace ns_BGSCompoundSoundDef_lambda_517a2518_operator_call {
extern unsigned BSFixedString_QEmptyString_local_static_guard;
extern unsigned char atexit_BSFixedString_QEmptyString_empty[];

extern BSFixedString BSFixedString_QEmptyString_empty;

void BSFixedString_ctor_char(BSFixedString* self, const char* text);
const char* BSFixedString_QString(const BSFixedString* self);
void BSResource_ID_ctor_char_BSResourceID(void* id, const char* text);
void atexit_atonexit(void* function);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* core);
void BSTArrayBase_dtor(BSTArrayBase* base);

struct Resolution;

struct BSIAttenuationCharacteristics {
    virtual void reserved0();
    virtual void GetMaxDistance();
    virtual void GetAttenCurve();
    virtual float GetVolumeFromDistance(float value);
};

struct BSISoundOutputModel {
    virtual void reserved0();
    virtual void DoGetUsesHRTF();
    virtual void DoGetHasSpeakerBias();
    virtual void DoGetSpeakerBias();
    virtual void DoGetAttenuatesWithDistance();
    virtual void DoGetUseDoppler();
    virtual void DoGetUseSoSDelay();
    virtual void DoGetAudibility();
    virtual void DoGetSupportedInputChannels();
    virtual BSIAttenuationCharacteristics* DoGetAttenuation();
};

struct BSISoundDescriptor {
    virtual void reserved0();
    virtual bool DoResolve(Resolution* resolution, float value, void* extraData);
    virtual void DoMultiResolve();
    virtual bool DoAudibilityTest(float value);
};

struct AllocatorCore {
    unsigned uiAllocSize : 31;
    unsigned uiUsingInternalBuffer : 1;
    void* external;
};

struct SmallAllocator {
    AllocatorCore core;
    unsigned char remaining[0x10];
};

struct BSTSmallArray_BSAudioMonitor_Request_3 {
    SmallAllocator ExtendedBuffer;
    BSTArrayBase array;
};

struct BSISoundDescriptor_Resolution {
    unsigned File_uiFile;
    unsigned File_uiExt;
};

struct Resolution {
    BSISoundDescriptor_Resolution id;
    unsigned File_uiDir;
    unsigned uiSourceID;
    unsigned uiAlternateID;
    unsigned uiFlags;
    void* pPlayback;
    BSISoundOutputModel* pOutput;
    void* pCategory;
    BSTSmallArray_BSAudioMonitor_Request_3 MonitorsA;
};

struct SourceFiles {
    void* elements;
};

struct Descriptor {
    float* afDistance;
    SourceFiles* apData;
    float* fcurrMaxVol;
    unsigned char* bresolved;
    Resolution* arkResolution;
};

struct Owner {
    unsigned char reserved[0x20];
    BSISoundDescriptor descriptor;
};

void BSTArray_CopyTo_BSAudioMonitor(BSTSmallArray_BSAudioMonitor_Request_3* source, BSTSmallArray_BSAudioMonitor_Request_3* destination);

__int64 BGSCompoundSoundDef_lambda_517a2518_operator_call(Descriptor* descriptor, Owner* apDescriptor)  // src: PC_PDB_2019 0x1402ce950
{
    if (apDescriptor != 0) {
        BSISoundDescriptor* iface = &apDescriptor->descriptor;
        if (iface->DoAudibilityTest(*descriptor->afDistance)) {
            if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
                BSFixedString_QEmptyString_local_static_guard |= 1;
                BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
                atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
            }

            const char* emptyName = BSFixedString_QString(&BSFixedString_QEmptyString_empty);
            Resolution knewResolution;
            BSResource_ID_ctor_char_BSResourceID(&knewResolution, emptyName);
            knewResolution.uiSourceID = 0;
            knewResolution.uiAlternateID = 0;
            knewResolution.uiFlags = 0;
            knewResolution.pPlayback = 0;
            knewResolution.pOutput = 0;
            knewResolution.pCategory = 0;
            AllocatorCore* core = &knewResolution.MonitorsA.ExtendedBuffer.core;
            core->uiAllocSize = 0;
            core->uiUsingInternalBuffer = 1;
            BSTArrayBase_ctor(&knewResolution.MonitorsA.array);

            void* files = descriptor->apData->elements;
            if (iface->DoResolve(&knewResolution, *descriptor->afDistance, files) && knewResolution.pOutput != 0) {
                float fvol;
                BSIAttenuationCharacteristics* pdynamicAtten = knewResolution.pOutput->DoGetAttenuation();
                if (pdynamicAtten != 0)
                    fvol = pdynamicAtten->GetVolumeFromDistance(*descriptor->afDistance);
                else
                    fvol = 1.0f;
                if (fvol > *descriptor->fcurrMaxVol) {
                    *descriptor->fcurrMaxVol = fvol;
                    *descriptor->bresolved = 1;
                    Resolution* target = descriptor->arkResolution;
                    target->File_uiDir = knewResolution.File_uiDir;
                    unsigned long long combined = (unsigned long long)knewResolution.id.File_uiExt << 32 | knewResolution.id.File_uiFile;
                    target->id.File_uiFile = (unsigned)combined;
                    target->id.File_uiExt = (unsigned)(combined >> 32);
                    target->uiSourceID = knewResolution.uiSourceID;
                    target->uiAlternateID = knewResolution.uiAlternateID;
                    target->uiFlags = knewResolution.uiFlags;
                    target->pPlayback = knewResolution.pPlayback;
                    target->pOutput = knewResolution.pOutput;
                    target->pCategory = knewResolution.pCategory;
                    BSTArray_CopyTo_BSAudioMonitor(&knewResolution.MonitorsA, &target->MonitorsA);
                }
            }

            if (knewResolution.MonitorsA.ExtendedBuffer.core.uiUsingInternalBuffer || knewResolution.MonitorsA.ExtendedBuffer.core.external != 0) {
                BSTSmallArrayHeapAllocatorCore_Deallocate(&knewResolution.MonitorsA.ExtendedBuffer.core);
                knewResolution.MonitorsA.array.size = 0;
            }
            BSTArrayBase_dtor(&knewResolution.MonitorsA.array);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSCompoundSoundDef_lambda_517a2518_operator_call

// @f4 0x1402ced40  bscore/BSCRC32.h:107
namespace ns_BSCRC32_CRC_BGSSoundDescriptorForm_BGSCompoundSoundDef {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t value, uint32_t seed);

uint32_t BSCRC32_CRC_BGSSoundDescriptorForm_BGSCompoundSoundDef(const uint64_t* aData, uint32_t aInitialValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aData, aInitialValue);
    return hash;
}
}   // namespace ns_BSCRC32_CRC_BGSSoundDescriptorForm_BGSCompoundSoundDef

// @f4 0x1402ced60  bscore/BSCRC32.h:96
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

// Scales the value the source points at and returns the result.
uint32_t BSCRC32_CRC_BGSSoundDescriptorForm_BSIntToType(uint64_t* aData, uint32_t aInitialValue, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC_uint64(&value, *aData, aInitialValue);
    return value;
}

// @f4 0x1402cedc0  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_BSAudioMonitor {
class BSAudioMonitor
{
public:
    class Request
    {
    public:
        uint64_t uiValue;
    };
};


template <class T, class Allocator>
class BSTArray;

template <>
class BSTArray<BSAudioMonitor::Request, BSTSmallArrayHeapAllocator<24> > : public BSTSmallArrayHeapAllocator<24>, public BSTArrayBase
{
    typedef BSAudioMonitor::Request T;

public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    uint32_t QAllocFlags() const { return *reinterpret_cast<const uint32_t*>(ExtendedBuffer); }
    uint32_t QCapacity() const { return QAllocFlags() & 0x7FFFFFFF; }
    T* QData() { return (QAllocFlags() & 0x80000000) ? reinterpret_cast<T*>(ExtendedBuffer + 8) : *reinterpret_cast<T**>(ExtendedBuffer + 8); }
    const T* QData() const { return (QAllocFlags() & 0x80000000) ? reinterpret_cast<const T*>(ExtendedBuffer + 8) : *reinterpret_cast<T* const*>(ExtendedBuffer + 8); }

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : QData()); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : QData() + size); }
    T& operator[](uint32_t auiIndex) { return QData()[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x1402cedc0
template <>
bool BSTArray<BSAudioMonitor::Request, BSTSmallArrayHeapAllocator<24> >::CopyTo<BSAudioMonitor::Request, BSTSmallArrayHeapAllocator<24> >(BSTArray<BSAudioMonitor::Request, BSTSmallArrayHeapAllocator<24> >& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.QCapacity();
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<24> >(&arDestArray), uiCapacity, size, sizeof(T)))
        {
            uint32_t uiIndex = 0;
            const uint32_t originalSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < originalSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_BSTArray_CopyTo_BSAudioMonitor

// @f4 0x1402cef40  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_lambda_39952a63 {
void BSTScatterTableBase_ForEachImpl_lambda_39952a63(void* self, void** value);

void BSTSetBase_ForEach_lambda_39952a63(void* self, void* arFunctor)
{
    void* saved = arFunctor;
    BSTScatterTableBase_ForEachImpl_lambda_39952a63((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_lambda_39952a63

// @f4 0x1402cef60  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_lambda_517a2518 {
extern "C" uint32_t BGSCompoundSoundDef_lambda_517a2518_operator_call(void* visitor, uint64_t key);

struct BSTScatterTableEntry {
    uint64_t Item;
    BSTScatterTableEntry* pNext;
};

struct Iter {
    BSTScatterTableEntry* cur;
    BSTScatterTableEntry* end;

    Iter(BSTScatterTableEntry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->pNext) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->pNext);
    }
};

struct BSTSetBase {
    uint8_t pad0[0xC];
    uint32_t uiSize;
    uint8_t pad1[0x18];
    BSTScatterTableEntry* pTable;

    Iter Begin() const {
        return Iter(pTable, uiSize);
    }

    BSTScatterTableEntry* End() const {
        return pTable ? pTable + uiSize : 0;
    }
};

// Iterates occupied hash-table entries until visitor returns 0.
// src: reasoned name
void TraverseEntries(BSTSetBase* table, void* arFunctor) {
    Iter it = table->Begin();
    BSTScatterTableEntry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = BGSCompoundSoundDef_lambda_517a2518_operator_call(arFunctor, it.cur->Item);
        it.Advance();
    }
}
}   // namespace ns_BSTSetBase_ForEach_lambda_517a2518

// @f4 0x1402cf000  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_lambda_9a949e21 {
extern "C" uint32_t BGSCompoundSoundDef_lambda_9a949e21_operator_call(void* visitor, uint64_t key);

struct BSTScatterTableEntry {
    uint64_t Item;
    BSTScatterTableEntry* pNext;
};

struct Iter {
    BSTScatterTableEntry* cur;
    BSTScatterTableEntry* end;

    Iter(BSTScatterTableEntry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->pNext) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->pNext);
    }
};

struct BSTSetBase {
    uint8_t pad0[0xC];
    uint32_t uiSize;
    uint8_t pad1[0x18];
    BSTScatterTableEntry* pTable;

    Iter Begin() const {
        return Iter(pTable, uiSize);
    }

    BSTScatterTableEntry* End() const {
        return pTable ? pTable + uiSize : 0;
    }
};

// Iterates occupied hash-table entries until visitor returns 0.
// src: reasoned name
void TraverseEntries(BSTSetBase* table, void* arFunctor) {
    Iter it = table->Begin();
    BSTScatterTableEntry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = BGSCompoundSoundDef_lambda_9a949e21_operator_call(arFunctor, it.cur->Item);
        it.Advance();
    }
}
}   // namespace ns_BSTSetBase_ForEach_lambda_9a949e21

// @f4 0x1402cf0a0  bscore/bstset.h:95
namespace ns_BSTSetBase_ForEach_AudibilityTestFunctor {
void BSTScatterTableBase_ForEachImpl_AudibilityTestFunctor(void* self, void** value);

void BSTSetBase_ForEach_AudibilityTestFunctor(void* self, void* arFunctor)
{
    void* saved = arFunctor;
    BSTScatterTableBase_ForEachImpl_AudibilityTestFunctor((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_AudibilityTestFunctor

// @f4 0x1402cf0c0  bscore/bstset.h:95
namespace ns_BSTSetBase_ForEach_HasChildFormFunctor {
void BSTScatterTableBase_ForEachImpl_HasChildFormFunctor(void* self, void** value);

void BSTSetBase_ForEach_HasChildFormFunctor(void* self, void* arFunctor)
{
    void* saved = arFunctor;
    BSTScatterTableBase_ForEachImpl_HasChildFormFunctor((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_HasChildFormFunctor

// @f4 0x1402cf0e0  bscore/bstset.h:95
void BSTScatterTableBase_ForEachImpl_MaxAudibleDistanceFunctor(void* self, void** value);

void BSTSetBase_ForEach_MaxAudibleDistanceFunctor(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl_MaxAudibleDistanceFunctor((uint8_t*)self + 8, &saved);
}

// @f4 0x1402cf100  bscore/bstset.h:95
namespace ns_BSTSetBase_ForEach_ResolveDescriptorFormsFunctor {
extern "C" uint32_t ResolveDescriptorFormsFunctor_operator_call(void* visitor, uint64_t key);

struct BSTScatterTableEntry {
    uint64_t Item;
    BSTScatterTableEntry* pNext;
};

struct Iter {
    BSTScatterTableEntry* cur;
    BSTScatterTableEntry* end;

    Iter(BSTScatterTableEntry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->pNext) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->pNext);
    }
};

struct BSTSetBase {
    uint8_t pad0[0xC];
    uint32_t uiSize;
    uint8_t pad1[0x18];
    BSTScatterTableEntry* pTable;

    Iter Begin() const {
        return Iter(pTable, uiSize);
    }

    BSTScatterTableEntry* End() const {
        return pTable ? pTable + uiSize : 0;
    }
};

// Iterates occupied hash-table entries until visitor returns 0.
// src: reasoned name
void TraverseEntries(BSTSetBase* table, void* arFunctor) {
    Iter it = table->Begin();
    BSTScatterTableEntry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = ResolveDescriptorFormsFunctor_operator_call(arFunctor, it.cur->Item);
        it.Advance();
    }
}
}   // namespace ns_BSTSetBase_ForEach_ResolveDescriptorFormsFunctor

// @f4 0x1402cf1a0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_39952a63 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}


// A sound descriptor.  src: RTTI
class BGSSoundDescriptorForm {
public:
    // BGSSoundDescriptorForm::GetMaxAudibleDistance  // src: modding community (Buffout 4 PDB)
    float BGSSoundDescriptorForm_GetMaxAudibleDistance();
    // BGSSoundDescriptorForm::GetIsLoop  // src: modding community (Buffout 4 PDB)
    bool BGSSoundDescriptorForm_GetIsLoop();
};

// A hash table: a set of sound descriptors.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class BSTScatterTableBase {
public:
    struct Entry {
        BGSSoundDescriptorForm* Item;
        Entry* pNext;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<BGSSoundDescriptorForm*,BSTScatterTableDefaultHashPoli  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_lambda_39952a63(F& functor);

    uint32_t pad00;
    uint32_t uiSize;
    uint8_t pad08[0x18];
    Entry* pTable;
};

// _lambda_39952a638f5aad8679a3ff26b493cdcc_: reads whether the first sound loops, then stops (its type has no name in C++).
struct FirstIsLoop {
    BSContainer::ForEachResult operator()(BGSSoundDescriptorForm* sound) const
    {
        isLoop = sound->BGSSoundDescriptorForm_GetIsLoop();
        return BSContainer::kStop;
    }

    bool& isLoop;
};

// BSTSetBase<...>::SetForEachConstShimFunctor: calls a set functor and passes on what it says.  src: modding community (Buffout 4 PDB, name)
template <class F>
struct SetForEachConstShimFunctor {
    BSContainer::ForEachResult operator()(BGSSoundDescriptorForm* const& key)
    {
        return functor(key);
    }

    F& functor;
};

// Calls the functor on each used entry until it says to stop.
template <>
void BSTScatterTableBase::BSTScatterTableBase_ForEachImpl_lambda_39952a63<SetForEachConstShimFunctor<FirstIsLoop>>(SetForEachConstShimFunctor<FirstIsLoop>& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (pTable) {
        last = pTable + uiSize;
        entry = pTable;
        bool found = false;
        while (!found && entry < last) {
            if (entry->pNext) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = pTable ? pTable + uiSize : 0;
    BSContainer::ForEachResult eresult = BSContainer::kContinue;
    while (entry != stop && eresult == BSContainer::kContinue) {
        eresult = functor(entry->Item);
        do {
            ++entry;
        } while (entry < last && !entry->pNext);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_39952a63

// @f4 0x1402cf250  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_517a2518 {
extern "C" uint32_t BGSCompoundSoundDef_lambda_517a2518_operator_call(void* visitor, uint64_t key);

struct BSTScatterTableEntry {
    uint64_t Item;
    BSTScatterTableEntry* pNext;
};

struct Iter {
    BSTScatterTableEntry* cur;
    BSTScatterTableEntry* end;

    Iter(BSTScatterTableEntry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->pNext) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->pNext);
    }
};

struct BSTScatterTableBase {
    uint32_t pad0;
    uint32_t uiSize;
    uint8_t pad1[0x18];
    BSTScatterTableEntry* pTable;

    Iter Begin() const {
        return Iter(pTable, uiSize);
    }

    BSTScatterTableEntry* End() const {
        return pTable ? pTable + uiSize : 0;
    }
};

// Iterates occupied hash-table entries until indirect visitor returns 0.
// src: reasoned name
void TraverseEntries(BSTScatterTableBase* table, void** aFunctor) {
    Iter it = table->Begin();
    BSTScatterTableEntry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = BGSCompoundSoundDef_lambda_517a2518_operator_call(*aFunctor, it.cur->Item);
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_517a2518

// @f4 0x1402cf2f0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_9a949e21 {
extern "C" uint32_t BGSCompoundSoundDef_lambda_9a949e21_operator_call(void* visitor, uint64_t key);

struct BSTScatterTableEntry {
    uint64_t Item;
    BSTScatterTableEntry* pNext;
};

struct Iter {
    BSTScatterTableEntry* cur;
    BSTScatterTableEntry* end;

    Iter(BSTScatterTableEntry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->pNext) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->pNext);
    }
};

struct BSTScatterTableBase {
    uint32_t pad0;
    uint32_t uiSize;
    uint8_t pad1[0x18];
    BSTScatterTableEntry* pTable;

    Iter Begin() const {
        return Iter(pTable, uiSize);
    }

    BSTScatterTableEntry* End() const {
        return pTable ? pTable + uiSize : 0;
    }
};

// Iterates occupied hash-table entries until indirect visitor returns 0.
// src: reasoned name
void TraverseEntries(BSTScatterTableBase* table, void** aFunctor) {
    Iter it = table->Begin();
    BSTScatterTableEntry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = BGSCompoundSoundDef_lambda_9a949e21_operator_call(*aFunctor, it.cur->Item);
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_9a949e21

// @f4 0x1402cf390  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_AudibilityTestFunctor {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value>
struct BSTScatterTableEntry<Key, Value, BSTSetKeyValuePolicy>
{
    Key kKey;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

public:
    // Visit every value until the functor stops.
    template <class F>
    __forceinline void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

template <class Key, template <class> class HashPolicy, template <class> class Allocator>
struct BSTSetTraits
{
    typedef Key key_type;
    typedef BSTScatterTableTraits<Key, Key, BSTSetKeyValuePolicy, HashPolicy<Key>, Allocator<BSTScatterTableEntry<Key, Key, BSTSetKeyValuePolicy> >, 8> table_traits;
};

// The scatter table sits at +8 (two empty bases before it).
template <class Traits>
class BSTSetBase : public BSTScatterTableDefaultHashPolicy<typename Traits::key_type>, public BSTSetKeyValuePolicy,
                   public BSTScatterTableBase<typename Traits::table_traits>
{
public:
    typedef BSTScatterTableBase<typename Traits::table_traits> table_type;

    // Adapts a key-only functor for ForEachImpl.
    template <class F>
    struct SetForEachConstShimFunctor
    {
        BSContainer::ForEachResult operator()(const typename Traits::key_type& arKey) const { return (*pFunctor)(arKey); }
        const F* pFunctor;
    };

    template <class F>
    struct SetForEachShimFunctor
    {
        BSContainer::ForEachResult operator()(const typename Traits::key_type& arKey) { return (*rFunctor)(arKey); }
        F* rFunctor;
    };

    template <class F>
    __forceinline void ForEach(const F& arFunctor) const
    {
        SetForEachConstShimFunctor<F> kShim = {&arFunctor};
        this->ForEachImpl(kShim);
    }
};

class BSISoundDescriptor
{
public:
    virtual ~BSISoundDescriptor();
    virtual void FUN_vslot01();
    virtual void FUN_vslot02();
    // src: reasoned name (slot 3)
    virtual bool IsAudible(float afDistance) const;
};
class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor
{
};

namespace
{
    // src: reasoned names (a distance in, the result out)
    struct AudibilityTestFunctor
    {
        BSContainer::ForEachResult operator()(BGSSoundDescriptorForm* const& arpForm)
        {
            bAudible = arpForm && arpForm->IsAudible(fDistance);
            return bAudible ? BSContainer::kStop : BSContainer::kContinue;
        }
        float fDistance;
        bool bAudible;
    };
}

typedef BSTSetBase<BSTSetTraits<BGSSoundDescriptorForm*, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator> > SoundSet;

// BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<...>::SetForEachShimFunctor<`anonymous namespace'::AudibilityTestFunctor> >;
// the anonymous-namespace functor cannot be named in a matching symbol, so the instantiation is written out here.
// src: PC_PDB_2019 0x1402cf390
void BSTScatterTableBase_ForEachImpl_AudibilityTestFunctor(const SoundSet::table_type* apTable, SoundSet::SetForEachShimFunctor<AudibilityTestFunctor>& aFunctor)
{
    apTable->ForEachImpl(aFunctor);
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_AudibilityTestFunctor

// @f4 0x1402cf460  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_HasChildFormFunctor {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}


// A sound descriptor.  src: RTTI
class BGSSoundDescriptorForm : public TESForm {
public:
    // BGSSoundDescriptorForm::HasChildForm  // src: modding community (Buffout 4 PDB)
    bool BGSSoundDescriptorForm_HasChildForm(TESForm* child, uint32_t depth);
};

// A hash table: a set of sound descriptors.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class SoundSet {
public:
    struct Entry {
        BGSSoundDescriptorForm* Item;
        Entry* pNext;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<BGSSoundDescriptorForm*,BSTScatterTableDefaultHashPoli  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_HasChildFormFunctor(F& functor);

    uint32_t pad00;
    uint32_t uiSize;
    uint8_t pad08[0x18];
    Entry* pTable;
};

namespace {
// Looks for a form among the sounds and their children.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned
struct HasChildFormFunctor {
    BSContainer::ForEachResult operator()(BGSSoundDescriptorForm* sound)
    {
        found = found || sound == child;
        if (!found && sound && depth) {
            found = sound->BGSSoundDescriptorForm_HasChildForm(child, depth - 1);
        }
        return found ? BSContainer::kStop : BSContainer::kContinue;
    }

    TESForm* child;
    uint32_t depth;
    bool found;
};
}


// BSTSetBase<...>::SetForEachShimFunctor: calls a set functor and passes on what it says.  src: modding community (Buffout 4 PDB, name)
template <class F>
struct SetForEachShimFunctor {
    BSContainer::ForEachResult operator()(BGSSoundDescriptorForm*& key)
    {
        return functor(key);
    }

    F& functor;
};

// Calls the functor on each used entry until it says to stop.
template <>
void SoundSet::BSTScatterTableBase_ForEachImpl_HasChildFormFunctor<SetForEachShimFunctor<HasChildFormFunctor>>(SetForEachShimFunctor<HasChildFormFunctor>& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (pTable) {
        last = pTable + uiSize;
        entry = pTable;
        bool found = false;
        while (!found && entry < last) {
            if (entry->pNext) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = pTable ? pTable + uiSize : 0;
    BSContainer::ForEachResult eresult = BSContainer::kContinue;
    while (entry != stop && eresult == BSContainer::kContinue) {
        eresult = functor(entry->Item);
        do {
            ++entry;
        } while (entry < last && !entry->pNext);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_HasChildFormFunctor

// @f4 0x1402cf540  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_MaxAudibleDistanceFunctor {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}


// A sound descriptor.  src: RTTI
class BGSSoundDescriptorForm {
public:
    // BGSSoundDescriptorForm::GetMaxAudibleDistance  // src: modding community (Buffout 4 PDB)
    float BGSSoundDescriptorForm_GetMaxAudibleDistance();
    // BGSSoundDescriptorForm::GetIsLoop  // src: modding community (Buffout 4 PDB)
    bool BGSSoundDescriptorForm_GetIsLoop();
};

// A hash table: a set of sound descriptors.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class SoundSet {
public:
    struct Entry {
        BGSSoundDescriptorForm* Item;
        Entry* pNext;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<BGSSoundDescriptorForm*,BSTScatterTableDefaultHashPoli  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_MaxAudibleDistanceFunctor(F& functor);

    uint32_t pad00;
    uint32_t uiSize;
    uint8_t pad08[0x18];
    Entry* pTable;
};

namespace {
// Finds the largest audible distance of the sounds.  src: modding community (Buffout 4 PDB, name)
struct MaxAudibleDistanceFunctor {
    void operator()(BGSSoundDescriptorForm* sound)
    {
        if (sound) {
            float distance = sound->BGSSoundDescriptorForm_GetMaxAudibleDistance();
            maxDistance = maxDistance > distance ? maxDistance : distance;
        }
    }

    float maxDistance;
};
}

// BSTSetBase<...>::SetForEachShimFunctor: calls a set functor that returns nothing.  src: modding community (Buffout 4 PDB, name)
template <class F>
struct SetForEachShimFunctor {
    BSContainer::ForEachResult operator()(BGSSoundDescriptorForm*& key)
    {
        functor(key);
        return BSContainer::kContinue;
    }

    F& functor;
};

// Calls the functor on each used entry until it says to stop.
template <>
void SoundSet::BSTScatterTableBase_ForEachImpl_MaxAudibleDistanceFunctor<SetForEachShimFunctor<MaxAudibleDistanceFunctor>>(SetForEachShimFunctor<MaxAudibleDistanceFunctor>& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (pTable) {
        last = pTable + uiSize;
        entry = pTable;
        bool found = false;
        while (!found && entry < last) {
            if (entry->pNext) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = pTable ? pTable + uiSize : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->Item);
        do {
            ++entry;
        } while (entry < last && !entry->pNext);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_MaxAudibleDistanceFunctor

// @f4 0x1402cf5f0  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_ResolveDescriptorFormsFunctor {
extern "C" uint32_t ResolveDescriptorFormsFunctor_operator_call(void* visitor, uint64_t key);

struct BSTScatterTableEntry {
    uint64_t Item;
    BSTScatterTableEntry* pNext;
};

struct Iter {
    BSTScatterTableEntry* cur;
    BSTScatterTableEntry* end;

    Iter(BSTScatterTableEntry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->pNext) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->pNext);
    }
};

struct BSTScatterTableBase {
    uint32_t pad0;
    uint32_t uiSize;
    uint8_t pad1[0x18];
    BSTScatterTableEntry* pTable;

    Iter Begin() const {
        return Iter(pTable, uiSize);
    }

    BSTScatterTableEntry* End() const {
        return pTable ? pTable + uiSize : 0;
    }
};

// Iterates occupied hash-table entries until indirect visitor returns 0.
// src: reasoned name
void TraverseEntries(BSTScatterTableBase* table, void** aFunctor) {
    Iter it = table->Begin();
    BSTScatterTableEntry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = ResolveDescriptorFormsFunctor_operator_call(*aFunctor, it.cur->Item);
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_ResolveDescriptorFormsFunctor

// @f4 0x1402cf690  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSSoundDescriptorForm_BSTSetKeyValuePolicy {
struct BSTScatterTableEntry {
    void* Item;
    void* pNext;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t EntryPages_Root_pVoidPrev;
    uint64_t EntryPages_Root_pVoidNext;
    BSTScatterTableEntry* entries;
};

extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void BSTScatterTableBase_KillTable_BGSSoundDescriptorForm_BSTSetKeyValuePolicy(EntryTable* table, void (*aFunctor)(BSTScatterTableEntry*, BSTScatterTableEntry*), bool abFreeMemory)
{
    BSTScatterTableEntry* pentry = table->entries;
    if (pentry) {
        uint32_t uisize = table->count;
        if (uisize != 0) {
            do {
                --uisize;
                if (pentry->pNext) {
                    aFunctor(pentry, pentry);
                    pentry->pNext = 0;
                }
                ++pentry;
            } while (uisize != 0);
        }
        if (abFreeMemory) {
            void* memory = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSSoundDescriptorForm_BSTSetKeyValuePolicy

// @f4 0x1402cf750  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSSoundDescriptorForm_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor {
extern "C" {
void* __fastcall BSTScatterTableKernel_GetNewEntry_BGSSoundDescriptorForm_BSTSetKeyValuePolicy(void* table, void* entries);
void __fastcall BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

struct BSTScatterTableEntry {
    void* Item;
    BSTScatterTableEntry* pNext;
    __forceinline BSTScatterTableEntry(void* k, BSTScatterTableEntry* n) : Item(k), pNext(n) {}
};

struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t pad0c;
    BSTScatterTableEntry* pTerminator;

    // src: PC_PDB_2019 0x1402cf750
    bool SetAt(BSTScatterTableEntry* entries, uint32_t hash, void* const& key, void* const& val, void* functor);
};

bool BSTScatterTableKernel::SetAt(BSTScatterTableEntry* entries, uint32_t auiHashValue, void* const& aKey, void* const& aValue, void* arPreviousValueHandler) {
    (void)aValue;
    (void)arPreviousValueHandler;
    bool inserted = false;
    if (entries) {
        BSTScatterTableEntry* phead = &entries[(uiSize - 1) & auiHashValue];
        if (!phead->pNext) {
            new (phead) BSTScatterTableEntry(aKey, pTerminator);
            --uiFree;
            inserted = true;
        } else {
            BSTScatterTableEntry* cur = phead;
            void* k = aKey;
            bool found = false;
            do {
                if (cur->Item == k) {
                    found = true;
                    break;
                }
                cur = cur->pNext;
            } while (cur != pTerminator);
            if (found) {
                inserted = true;
            } else {
                BSTScatterTableEntry* spare = reinterpret_cast<BSTScatterTableEntry*>(BSTScatterTableKernel_GetNewEntry_BGSSoundDescriptorForm_BSTSetKeyValuePolicy(this, entries));
                if (spare) {
                    uint32_t homeHash;
                    BSCRC32_GenerateCRC_uint64(&homeHash, reinterpret_cast<uint64_t>(phead->Item), 0);
                    BSTScatterTableEntry* home = &entries[(uiSize - 1) & homeHash];
                    if (phead == home) {
                        new (spare) BSTScatterTableEntry(aKey, phead->pNext);
                        phead->pNext = spare;
                    } else {
                        BSTScatterTableEntry* prev = home;
                        while (prev->pNext != phead) {
                            prev = prev->pNext;
                        }
                        memcpy_s(spare, sizeof(BSTScatterTableEntry), phead, sizeof(BSTScatterTableEntry));
                        prev->pNext = spare;
                        new (phead) BSTScatterTableEntry(aKey, pTerminator);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSSoundDescriptorForm_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor

// @f4 0x1402cf880  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BGSSoundDescriptorForm_BSTSetKeyValuePolicy_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_BGSSoundDescriptorForm_BSTSetKeyValuePolicy(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BGSSoundDescriptorForm_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BGSSoundDescriptorForm_BSTSetKeyValuePolicy_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSSoundDescriptorForm_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BGSSoundDescriptorForm_BSTSetKeyValuePolicy(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSSoundDescriptorForm_BSTSetKeyValuePolicy_BSTScatterTableKernel

// @f4 0x1402cf920  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_BGSCompoundSoundDef {
struct SoundFactoryTable;
struct SoundFactoryRegistry
{
    void* allocator;
    SoundFactoryTable* Table() { return reinterpret_cast<SoundFactoryTable*>(&allocator + 1); }
};

struct CompoundSoundCreator;
extern void* AutoRegisterFactory_vftable_BGSCompoundSoundDef;
extern void* AutoRegisterCreator_vftable_BGSCompoundSoundDef;

SoundFactoryRegistry* BSTSingletonImplicit_QInstance_BGSSoundDescriptor();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSAutoWeaponSoundDef_2(SoundFactoryTable* table, const uint32_t& type, CompoundSoundCreator* const& creator);

struct CompoundSoundCreator
{
    void** dispatch;

    CompoundSoundCreator* AutoRegisterCreator_ctor_BGSCompoundSoundDef(const uint32_t& type);
};

CompoundSoundCreator* CompoundSoundCreator::AutoRegisterCreator_ctor_BGSCompoundSoundDef(const uint32_t& arIdentifier)
{
    dispatch = &AutoRegisterFactory_vftable_BGSCompoundSoundDef;
    CompoundSoundCreator* creator = this;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSAutoWeaponSoundDef_2(BSTSingletonImplicit_QInstance_BGSSoundDescriptor()->Table(), arIdentifier, creator);
    dispatch = &AutoRegisterCreator_vftable_BGSCompoundSoundDef;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSCompoundSoundDef

// @f4 0x1402cf970  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BGSCompoundSoundDef {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSCompoundSoundDef, BGSSoundDescriptor>, BSTCreateFactoryManager<unsigned int, BGSSoundDescriptor, 8>>
extern const void* const AutoRegisterFactory_vftable_BGSCompoundSoundDef;

void* BSTSingletonImplicit_QInstance_BGSSoundDescriptor();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSAutoWeaponSoundDef_2(void* creators, const unsigned int& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSCompoundSoundDef, BGSSoundDescriptor>, BSTCreateFactoryManager<unsigned int, BGSSoundDescriptor, 8>>
// (constructor): registers the creator under its key with the BGSSoundDescriptor factory manager.
const void** AutoRegisterFactory_BGSCompoundSoundDef(const void** creator, const unsigned int& aIdentifier)
{
    *creator = &AutoRegisterFactory_vftable_BGSCompoundSoundDef;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSAutoWeaponSoundDef_2(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSSoundDescriptor()) + 8, aIdentifier, &self);
    return creator;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSCompoundSoundDef

// @f4 0x1402cfc20  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSSoundDescriptorForm_BSTSetKeyValuePolicy {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct BSTScatterTableBase {
    uint32_t field_00;
    Counts counts;
    uint32_t uiLastFree;
    uint8_t field_10[16];
    Entry* pTable;
};

void BSTScatterTableKernel_NoOpFunctor_BGSSoundDescriptorForm_BSTSetKeyValuePolicy(Entry* entry, Entry* source);
void MemoryManager_UpdateInitState(void* heap, void* guard);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Releases every entry's resource, frees the entry block and clears the counts.
void BSTScatterTableBase_dtor_BGSSoundDescriptorForm_BSTSetKeyValuePolicy(BSTScatterTableBase* container)
{
    Entry* entries = container->pTable;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    BSTScatterTableKernel_NoOpFunctor_BGSSoundDescriptorForm_BSTSetKeyValuePolicy(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->pTable;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->pTable = 0;
        container->uiLastFree = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->uiLastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSSoundDescriptorForm_BSTSetKeyValuePolicy

// @f4 0x1402cfe00  bscore/bstset.h:155
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_39952a63_operator_call {
uint64_t BGSSoundDescriptorForm_GetIsLoop(uint64_t);

uint32_t BSTSetBase_SetForEachConstShimFunctor_lambda_39952a63_operator_call(uint64_t self, uint64_t akKey)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(akKey);
    const uint64_t callResult1 = BGSSoundDescriptorForm_GetIsLoop(value2);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value1);
    *reinterpret_cast<uint8_t*>(value4) = static_cast<uint8_t>(callResult1);
    return BSContainer::Stop;
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_39952a63_operator_call

// @f4 0x1402cfe40  bscore/bstset.h:136
namespace ns_BSTSetBase_SetForEachShimFunctor_AudibilityTestFunctor_operator_call {
namespace BSContainer
{
    enum ForEachResult
    {
        kContinue = 0,
        kStop = 1
    };
}

struct BGSSoundDescriptorForm;
struct BSISoundDescriptor;

// The functor first holds the distance threshold, then the last test result.  // src: reasoned
struct AudibilityTestFunctor
{
    float fDistance;
    uint8_t bAudible;
};

// DoAudibilityTest is virtual slot 3 of BSISoundDescriptor.  // src: CommonLibF4
struct BSISoundDescriptorVTable
{
    uint8_t pad00[0x18];
    bool (__fastcall* DoAudibilityTest)(BSISoundDescriptor* self, float distance);
};

struct BSISoundDescriptor
{
    BSISoundDescriptorVTable* vtable;
};

struct BGSSoundDescriptorForm
{
    uint8_t pad00[0x20];
    BSISoundDescriptor soundDescriptor;
};

struct SetForEachShim
{
    AudibilityTestFunctor* rFunctor;
};

// src: PC_PDB_2019 0x1402cfe40
BSContainer::ForEachResult BSTSetBase_SetForEachShimFunctor_AudibilityTestFunctor_operator_call(SetForEachShim* self,
                                         BGSSoundDescriptorForm* const& akKey,
                                         BGSSoundDescriptorForm* const& formal)
{
    BGSSoundDescriptorForm* form = akKey;
    AudibilityTestFunctor* functor = self->rFunctor;
    (void)formal;
    uint32_t result = 0;
    uint32_t audible = form != nullptr &&
        form->soundDescriptor.vtable->DoAudibilityTest(&form->soundDescriptor, functor->fDistance) ? 1 : 0;
    functor->bAudible = (uint8_t)audible;
    result = (functor->bAudible == 0);
    return (BSContainer::ForEachResult)result;
}
}   // namespace ns_BSTSetBase_SetForEachShimFunctor_AudibilityTestFunctor_operator_call

// @f4 0x1402cfe90  bscore/bstset.h:136
namespace ns_BSTSetBase_SetForEachShimFunctor_HasChildFormFunctor_operator_call {
namespace BSContainer {
    enum ForEachResult {
        kAbort = 0,
        kContinue = 1
    };
}

class BGSSoundDescriptor;


extern "C" bool BGSSoundDescriptorForm_HasChildForm(BGSSoundDescriptorForm* self, BGSSoundDescriptorForm* apForm, uint32_t auiMaxDepth);

struct BSTScatterTableDefaultHashPolicy {};
struct BSTScatterTableHeapAllocator {};

template <class Key, class HashPolicy, class Allocator>
struct BSTSetTraits {};

template <class Traits>
class BSTSetBase {
public:
    template <class Functor>
    struct SetForEachShimFunctor {
        Functor* functor;

        BSContainer::ForEachResult operator()(BGSSoundDescriptorForm* const& akKey, BGSSoundDescriptorForm* const&);
    };
};

namespace {
    struct HasChildFormFunctor {
        BGSSoundDescriptorForm* target;
        uint32_t maxDepth;
        bool found;

        BSContainer::ForEachResult operator()(BGSSoundDescriptorForm* akKey) {
            found = found || (akKey == target);
            if (!found && akKey && maxDepth) {
                found = BGSSoundDescriptorForm_HasChildForm(akKey, target, maxDepth - 1);
            }
            return found ? BSContainer::kAbort : BSContainer::kContinue;
        }
    };
}

// src: PC_PDB_2019 0x1402cfe90
template <>
template <>
BSContainer::ForEachResult
BSTSetBase<BSTSetTraits<BGSSoundDescriptorForm*, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator> >::
SetForEachShimFunctor<HasChildFormFunctor>::operator()(BGSSoundDescriptorForm* const& akKey, BGSSoundDescriptorForm* const&) {
    return (*functor)(akKey);
}
}   // namespace ns_BSTSetBase_SetForEachShimFunctor_HasChildFormFunctor_operator_call

// @f4 0x1402cfef0  bscore/bstset.h:136
extern "C" float BGSSoundDescriptorForm_GetMaxAudibleDistance(void* self);

extern "C" int BSTSetBase_SetForEachShimFunctor_MaxAudibleDistanceFunctor_operator_call(void** self, void** akKey)
{
    void* value = *akKey;
    float* out = static_cast<float*>(*self);
    if (value != nullptr) {
        float result = BGSSoundDescriptorForm_GetMaxAudibleDistance(value);
        float current = *out;
        if (!(current > result)) {
            current = result;
        }
        *out = current;
    }
    return BSContainer::Continue;
}

// @f4 0x1402cff40  shared/tesforms/gameplay/BGSCompoundSoundDef.cpp:100
namespace ns_AudibilityTestFunctor_operator_call {
struct BSISoundDescriptor { virtual void Method0(); virtual void DoResolve(); virtual void DoMultiResolve(); virtual bool DoAudibilityTest(float); };
struct Object { uint64_t a, SourceFiles, c, d; BSISoundDescriptor handler; };
struct State { float fDistance; bool bAudible; };
int AudibilityTestFunctor_operator_call(State* state, Object* apDescriptor)
{
    state->bAudible = apDescriptor && apDescriptor->handler.DoAudibilityTest(state->fDistance);
    return state->bAudible ? BSContainer::Stop : BSContainer::Continue;
}
}   // namespace ns_AudibilityTestFunctor_operator_call

// @f4 0x1402cff90  shared/tesforms/gameplay/BGSCompoundSoundDef.cpp:152
namespace ns_HasChildFormFunctor_operator_call {
// src: PC_PDB_2019 0x1402cff90
struct BGSSoundDescriptorForm;

bool BGSSoundDescriptorForm_HasChildForm(const BGSSoundDescriptorForm* apDescriptor, const void* apList, unsigned int auiLast);

struct HasChildFormFunctor {
    const void* pFormToCheckFor;
    unsigned int uiRecurseLimit;
    bool bFound;

    unsigned int HasChildFormFunctor_operator_call(const BGSSoundDescriptorForm* apDescriptor);
};

unsigned int HasChildFormFunctor::HasChildFormFunctor_operator_call(const BGSSoundDescriptorForm* apDescriptor)
{
    bFound = bFound || apDescriptor == pFormToCheckFor;
    if (!bFound && apDescriptor && uiRecurseLimit)
        bFound = BGSSoundDescriptorForm_HasChildForm(apDescriptor, pFormToCheckFor, uiRecurseLimit - 1);
    return !bFound;
}
}   // namespace ns_HasChildFormFunctor_operator_call

// @f4 0x1402cfff0  shared/tesforms/gameplay/BGSCompoundSoundDef.cpp:125
namespace ns_MaxAudibleDistanceFunctor_operator_call {
struct MaxAudibleDistanceFunctor { float fMaxDistance; };   // the members used here

extern "C" float BGSSoundDescriptorForm_GetMaxAudibleDistance(void* self);

extern "C" int MaxAudibleDistanceFunctor_operator_call(MaxAudibleDistanceFunctor* self, void* apDescriptor)
{
    if (apDescriptor != nullptr) {
        float value = BGSSoundDescriptorForm_GetMaxAudibleDistance(apDescriptor);
        float current = self->fMaxDistance;
        if (!(current > value)) {
            current = value;
        }
        self->fMaxDistance = current;
    }
    return BSContainer::Continue;
}
}   // namespace ns_MaxAudibleDistanceFunctor_operator_call

// @f4 0x1402d0030
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSCompoundSoundDef {
class BGSSoundDescriptor;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSCompoundSoundDef, BSTCreateFactoryManager<unsigned int, BGSSoundDescriptor, 8>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BGSSoundDescriptor>* AutoRegisterCreator_BGSCompoundSoundDef_ScalarDeletingDestructor(IBSTCreator<BGSSoundDescriptor>* creator, uint32_t flags)
{
    creator->IBSTCreator<BGSSoundDescriptor>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSCompoundSoundDef

// @f4 0x1402d0080
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSCompoundSoundDef {
class BGSSoundDescriptor;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSCompoundSoundDef, BGSSoundDescriptor>, BSTCreateFactoryManager<unsigned int, BGSSoundDescriptor, 8>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BGSSoundDescriptor>* AutoRegisterFactory_BSTDerivedCreator_BGSCompoundSoundDef_BGSSoundDescriptor_ScalarDeletingDestructor(IBSTCreator<BGSSoundDescriptor>* object, uint32_t flags)
{
    object->IBSTCreator<BGSSoundDescriptor>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSCompoundSoundDef

// @f4 0x1402d00d0
namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_24 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTArrayBase_IAllocatorFunctor_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_24(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTArrayBase_IAllocatorFunctor_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_24

// @f4 0x1402d0120
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSCompoundSoundDef {
class BGSSoundDescriptor;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI (BSTDerivedCreator<BGSCompoundSoundDef, BGSSoundDescriptor> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<BGSSoundDescriptor>* BSTDerivedCreator_BGSCompoundSoundDef_ScalarDeletingDestructor(IBSTCreator<BGSSoundDescriptor>* creator, uint32_t flags)
{
    creator->IBSTCreator<BGSSoundDescriptor>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSCompoundSoundDef

// @f4 0x1402d0170
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSSoundDescriptorForm_BSTSetKeyValuePolicy {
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

// BSTScatterTableEntry<BGSSoundDescriptorForm*, (a set: no value)>: one slot of the hash table.
struct BSTScatterTableEntry {
    void* Item;
    BSTScatterTableEntry* pNext;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry* BSTScatterTableEntry_scalar_deleting_dtor_BGSSoundDescriptorForm_BSTSetKeyValuePolicy(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BSTScatterTableEntry* BSTScatterTableEntry::BSTScatterTableEntry_scalar_deleting_dtor_BGSSoundDescriptorForm_BSTSetKeyValuePolicy(uint32_t flags)
{
    pNext = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSSoundDescriptorForm_BSTSetKeyValuePolicy

// @f4 0x1402d01c0
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BGSCompoundSoundDef_vftable[];
void BSTScatterTableBase_dtor_BGSSoundDescriptorForm_BSTSetKeyValuePolicy(void* ptr);
void BGSSoundDescriptor_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BGSCompoundSoundDef_scalar_deleting_dtor(void** self, uint32_t flags) {
    self[0] = BGSCompoundSoundDef_vftable;
    BSTScatterTableBase_dtor_BGSSoundDescriptorForm_BSTSetKeyValuePolicy(reinterpret_cast<uint8_t*>(self) + 32);
    BGSSoundDescriptor_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x1402d0230  bscore/BSTArray.inl:616
namespace ns_BSTArray_BSISoundDescriptor_Resolution_BSScrapArrayAllocator_Add {
extern "C" uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* self, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);
extern "C" void BSTArray_ConstructDefaultItems_BSISoundDescriptor(void* self, uint32_t index, uint32_t count);
extern "C" void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;

struct BSTArray_BSISoundDescriptor_Resolution_BSScrapArrayAllocator {
    uint64_t pScrapHeap;
    uint64_t pBuffer;
    uint32_t uiAllocSize;
    uint32_t unk14;
    BSTArrayBase base;
};

extern "C" uint32_t BSTArray_BSISoundDescriptor_Resolution_BSScrapArrayAllocator_Add(BSTArray_BSISoundDescriptor_Resolution_BSScrapArrayAllocator* self)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(reinterpret_cast<BSTArrayHeapAllocator*>(self));
    *reinterpret_cast<void**>(&functor) = &BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    uint32_t iindex = BSTArrayBase_AddUninitialized(&self->base, functor, self->uiAllocSize, 0x58);
    if (iindex != 0xFFFFFFFF) {
        BSTArray_ConstructDefaultItems_BSISoundDescriptor(self, iindex, 1);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSISoundDescriptor_Resolution_BSScrapArrayAllocator_Add

// @f4 0x1402d0290  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSAudioMonitor_Request_BSTSmallArrayHeapAllocator_24_Add_BGSCompoundSoundDef {
// The allocator of a small array: the capacity in the top bit of the first word, then either the inline
// storage or the heap block the entries were moved to.
// src: RTTI (BSTSmallArrayHeapAllocator class template)
template <int InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndStorage;  // 0x00, bit 31 set while the entries are still inline
    union
    {
        void* inlineEntries[InlineBytes / sizeof(void*)];  // 0x08
        void** heapEntries;                                // 0x08
    };
};

typedef BSTSmallArrayHeapAllocator<24> SmallPointerStorage;
typedef BSTArrayAllocatorFunctor<SmallPointerStorage> SmallPointerAllocator;

// An array of up to 3 pointers held inline, growing to a heap block as needed.
class SmallPointerArray : public SmallPointerStorage
{
public:
    BSTArrayBase base;  // 0x20
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_BSAudioMonitor_Request_BSTSmallArrayHeapAllocator_24_Add_BGSCompoundSoundDef(SmallPointerArray* array, void* const& aValue)
{
    const uint32_t capacity = array->capacityAndStorage & 0x7fffffff;
    SmallPointerAllocator allocator(array);
    const uint32_t iindex = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (iindex != uint32_t(-1))
    {
        void** entries = array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
        new (entries + iindex) void*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSAudioMonitor_Request_BSTSmallArrayHeapAllocator_24_Add_BGSCompoundSoundDef

// @f4 0x1402d0320  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSISoundDescriptor {
struct BSISoundDescriptor_Resolution;  // BSISoundDescriptor::Resolution
class ScrapHeap;

// BSTArray<BSISoundDescriptor::Resolution, BSScrapArrayAllocator>
struct BSISoundDescriptor_ResolutionArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSISoundDescriptor_ResolutionArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 88  /* sizeof(BSISoundDescriptor::Resolution) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSISoundDescriptor

// @f4 0x1402d0360  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSAudioMonitor {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x18>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized_BSAudioMonitor();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_BSAudioMonitor()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x18> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace ns_BSTArray_AddUninitialized_BSAudioMonitor

// @f4 0x1402d03a0  bscore/BSTArray.h:838
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_Allocate {
struct BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24 {
    char m_pad_0x0[0x8];
    void* pAllocator;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_Allocate(BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24* self, int auiSize, int auiElemSize) { BSTSmallArrayHeapAllocatorCore_Allocate(self->pAllocator, auiSize, auiElemSize, 24); }
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_Allocate

// @f4 0x1402d03b0  bscore/BSTScatterTable.h:1665
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSSoundDescriptorForm_BSTSetKeyValuePolicy(void*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, static_cast<uint64_t>(auiCount) * 16, 0, false);
}

// @f4 0x1402d0450  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_BSAudioMonitor {
template <int N>
class BSTSmallArrayHeapAllocator {
    unsigned capacity : 31;
    unsigned local : 1;
    union {
        void* heap;
        unsigned char storage[N];
    };

protected:
    void* GetData() { return local ? storage : heap; }
};

class BSAudioMonitor {
public:
    class Request {
        float fSendLevel;
        unsigned short usMonitorID;

    public:
        Request() : fSendLevel(0.0f), usMonitorID(0) {}
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <>
// src: PC_PDB_2019 0x1402d0450
void BSTArray<BSAudioMonitor::Request, BSTSmallArrayHeapAllocator<24>>::ConstructDefaultItems(
    unsigned int aiStartIndex, unsigned int aiCount)
{
    BSAudioMonitor::Request* ploc = static_cast<BSAudioMonitor::Request*>(GetData()) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++ploc)
        new (ploc) BSAudioMonitor::Request;
}
}   // namespace ns_BSTArray_ConstructDefaultItems_BSAudioMonitor

// @f4 0x1402d0490  bscore/BSTScatterTable.h:209
struct BSTScatterTableKernel_ConstructEntry_BGSSoundDescriptorForm_BSTSetKeyValuePolicy_Pair
{
    void* Item;   // 0x00
    void* pNext; // 0x08
};

// Reasoned: constructs a pair in place (the storage may be NULL).
void BSTScatterTableKernel_ConstructEntry_BGSSoundDescriptorForm_BSTSetKeyValuePolicy(BSTScatterTableKernel_ConstructEntry_BGSSoundDescriptorForm_BSTSetKeyValuePolicy_Pair* apEntry, void* apNext, void* const* aKey)
{
    if (apEntry)
    {
        void* k = *aKey;
        apEntry->pNext = apNext;
        apEntry->Item = k;
    }
}

// @f4 0x1402d04b0  bsaudio/BSISoundDescriptor.h:77
namespace ns_BSISoundDescriptor_Resolution_CopyTo {
struct Resolution;
struct BSISoundDescriptor_Resolution;

struct Member30_Object
{
	char data[0x8];
};

struct Resolution
{
	unsigned int File_uiFile;
	unsigned int File_uiExt;
	unsigned int File_uiDir;
	unsigned int uiSourceID;
	unsigned int uiAlternateID;
	unsigned int uiFlags;
	unsigned __int64 pPlayback;
	unsigned __int64 pOutput;
	unsigned __int64 pCategory;
	Member30_Object MonitorsA;
    void CopyTo(BSISoundDescriptor_Resolution* apArg1);
};

struct Member30_Arg1
{
	char data[0x8];
};

struct BSISoundDescriptor_Resolution
{
	unsigned int File_uiFile;
	unsigned int File_uiExt;
	unsigned int File_uiDir;
	unsigned int uiSourceID;
	unsigned int uiAlternateID;
	unsigned int uiFlags;
	unsigned __int64 pPlayback;
	unsigned __int64 pOutput;
	unsigned __int64 pCategory;
	Member30_Arg1 k30;
};

void BSTArray_CopyTo_BSAudioMonitor(void*, void*, unsigned __int64);

void Resolution::CopyTo(BSISoundDescriptor_Resolution* arkOther)
{
	arkOther->File_uiDir = File_uiDir;
	unsigned __int64 v0 = ((unsigned __int64)File_uiExt << 0x20) | (unsigned __int64)File_uiFile;
	arkOther->File_uiFile = (unsigned int)(v0);
	arkOther->File_uiExt = (unsigned int)(v0 >> 0x20);
	arkOther->uiSourceID = uiSourceID;
	arkOther->uiAlternateID = uiAlternateID;
	arkOther->uiFlags = uiFlags;
	arkOther->pPlayback = pPlayback;
	arkOther->pOutput = pOutput;
	arkOther->pCategory = pCategory;
	BSTArray_CopyTo_BSAudioMonitor(&MonitorsA, &arkOther->k30, v0 >> 0x20);
}
}   // namespace ns_BSISoundDescriptor_Resolution_CopyTo

// @f4 0x1402d0510  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_BGSCompoundSoundDef_BGSSoundDescriptor_Create {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);

class BGSSoundCategory;
class BGSSoundDescriptor : public BSISoundDescriptor {
    BGSSoundCategory* category;
    unsigned flags;
public:
    BGSSoundDescriptor() : category(0), flags(0) {}
};

struct SoundEntry;
extern const unsigned char BSTScatterTableKernel_deadbeef_BGSSoundDescriptorForm_BSTSetKeyValuePolicy;
class SoundTable {
    unsigned __int64 policyStorage;
    unsigned hashPolicy;
    unsigned capacity;
    unsigned freeCount;
    unsigned lastFree;
    const void* sentinel;
    unsigned __int64 allocatorState;
    SoundEntry* entries;
public:
    SoundTable() : capacity(0), freeCount(0), lastFree(0), sentinel(&BSTScatterTableKernel_deadbeef_BGSSoundDescriptorForm_BSTSetKeyValuePolicy), entries(0) {}
};

class BGSCompoundSoundDef : public BGSSoundDescriptor {
    SoundTable sounds;
public:
    virtual ~BGSCompoundSoundDef();
};


template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<class Derived, class Base>
// src: PC_PDB_2019 0x1402d0510
Base* BSTDerivedCreator<Derived, Base>::Create() const
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(Derived), 0, false);
    return new (storage) Derived;
}

template BGSSoundDescriptor* BSTDerivedCreator<BGSCompoundSoundDef, BGSSoundDescriptor>::Create() const;
}   // namespace ns_BSTDerivedCreator_BGSCompoundSoundDef_BGSSoundDescriptor_Create

// @f4 0x1402d0590  bscore/BSTArray.h:847
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_Deallocate {
class PinnedArrayAllocator;
void BSTSmallArrayHeapAllocatorCore_Deallocate(PinnedArrayAllocator* allocator);

class BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24
{
public:
    void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_Deallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* pAllocator;
};

void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24::BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_Deallocate()
{
    BSTSmallArrayHeapAllocatorCore_Deallocate(pAllocator);
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_Deallocate

// @f4 0x1402d05a0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSSoundDescriptorForm_BSTSetKeyValuePolicy {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSSoundDescriptorForm_BSTSetKeyValuePolicy(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSSoundDescriptorForm_BSTSetKeyValuePolicy

// @f4 0x1402d05e0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_BGSCompoundSoundDef_BGSSoundDescriptor_Destroy {
class BGSCompoundSoundDef
{
public:
    virtual ~BGSCompoundSoundDef();
};

class BGSCompoundSoundDefCreator
{
public:
    void BSTDerivedCreator_BGSCompoundSoundDef_BGSSoundDescriptor_Destroy(BGSCompoundSoundDef* item);
};

void BGSCompoundSoundDefCreator::BSTDerivedCreator_BGSCompoundSoundDef_BGSSoundDescriptor_Destroy(BGSCompoundSoundDef* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_BGSCompoundSoundDef_BGSSoundDescriptor_Destroy

// @f4 0x1402d0600  bscore/BSTScatterTable.h:211
void BSTScatterTableKernel_DestructEntry_BGSSoundDescriptorForm(void* apEntry)
{
    *(uintptr_t*)((uintptr_t)apEntry + 8) = 0;
}

// @f4 0x1402d0610  bscore/BSTScatterTable.h:1340
namespace ns_BSTScatterTableBase_EndImpl_BGSSoundDescriptorForm {
struct Item
{
    uint8_t unknown000[0x10];
};

struct BSTScatterTableBase
{
    uint8_t unknown000[0x4];
    uint32_t uiSize;
    uint8_t unknown008[0x18];
    Item* pTable;
};

struct BSTScatterTableBase_ConstIterator
{
    void* pCurr;
    void* pEnd;
};

BSTScatterTableBase_ConstIterator* BSTScatterTableBase_EndImpl_BGSSoundDescriptorForm(BSTScatterTableBase* object, BSTScatterTableBase_ConstIterator* result)
{
    if (object->pTable != nullptr)
    {
        Item* item = &object->pTable[object->uiSize];
        result->pCurr = item;
        result->pEnd = item;
        return result;
    }
    result->pCurr = nullptr;
    result->pEnd = nullptr;
    return result;
}
}   // namespace ns_BSTScatterTableBase_EndImpl_BGSSoundDescriptorForm

// @f4 0x1402d0640  bsaudio/BSISoundOutputModel.h:68
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void DoGetAttenuation();
};


void BSISoundOutputModel_GetAttenuation(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((vc0*)((__int64)(self)))->DoGetAttenuation();
    return;
}

// @f4 0x1402d0650  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSSoundDescriptorForm_BSTSetKeyValuePolicy {
struct BSTScatterTableEntry
{
    uint64_t Item;
    BSTScatterTableEntry* pNext;
};

struct ScatterTable
{
    uint32_t count;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
};

BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BGSSoundDescriptorForm_BSTSetKeyValuePolicy(ScatterTable* table, BSTScatterTableEntry* apTable)
{
    BSTScatterTableEntry* presult = 0;
    if (table->freeCount)
    {
        const uint32_t mask = table->capacity - 1;
        do
        {
            table->freeHint = (table->freeHint - 1) & mask;
            BSTScatterTableEntry* pentry = apTable + table->freeHint;
            if (!pentry->pNext)
            {
                presult = pentry;
            }
        } while (!presult);
        --table->freeCount;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSSoundDescriptorForm_BSTSetKeyValuePolicy

// @f4 0x1402d06a0  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_BGSSoundDescriptorForm_BSTSetKeyValuePolicy {
// BSTScatterTableKernel_GetOccupied_BGSSoundDescriptorForm_BSTSetKeyValuePolicy: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct BSTScatterTableEntry {
    uint64_t Item;  // 00
    void*    pNext;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const BSTScatterTableEntry* a_it, const BSTScatterTableEntry* a_end)
{
    return a_it < a_end && a_it->pNext == 0;
}

BSTScatterTableEntry* BSTScatterTableKernel_GetOccupied_BGSSoundDescriptorForm_BSTSetKeyValuePolicy(BSTScatterTableEntry* apStart, BSTScatterTableEntry* apEnd)
{
    while (IsEmpty(apStart, apEnd)) {
        ++apStart;
    }
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_BGSSoundDescriptorForm_BSTSetKeyValuePolicy

// @f4 0x1402d06c0  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_BGSSoundDescriptorForm_Hash {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_BGSSoundDescriptorForm_Hash(void* unused, const uint64_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_BGSSoundDescriptorForm_Hash

// @f4 0x1402d0730  bscore/BSTScatterTable.h:148
void BSTScatterTableKernel_NoOpFunctor_BGSSoundDescriptorForm_BSTSetKeyValuePolicy()
{
}

// @f4 0x1402d0740  bscore/BSTArray.inl:367
unsigned BSTArray_BSAudioMonitor_Request_BSTSmallArrayHeapAllocator_24_QAllocSize(unsigned* value) {
    return *value & 0x7FFFFFFFu;
}

// @f4 0x1402d0750  bscore/BSTSmallArray.inl:28
unsigned BSTSmallArrayHeapAllocator_24_QAllocSize(unsigned* value) {
    return *value & 0x7FFFFFFFu;
}

// @f4 0x1402d0760  shared/tesforms/gameplay/BGSCompoundSoundDef.cpp:94
namespace ns_AudibilityTestFunctor_QAudible {
struct AudibilityTestFunctor {
    uint32_t fDistance;
    uint8_t bAudible;
    unsigned int QAudible();
};

unsigned int AudibilityTestFunctor::QAudible() {
    return bAudible;
}
}   // namespace ns_AudibilityTestFunctor_QAudible

// @f4 0x1402d0770  bscore/BSTSmallArray.inl:77
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    uint32_t f00;           // +0x00 flag word (0x80000000 = embedded form)
    uint32_t unk04;         // +0x04 (Q4 debt)
    void* f08;              // +0x08 embedded base or pointer

    void* BSTSmallArrayHeapAllocator_24_QBuffer();
};

void* Cls::BSTSmallArrayHeapAllocator_24_QBuffer()
{
    if (f00 & 0x80000000u) {
        return &f08;
    }
    return f08;
}

// @f4 0x1402d0790  shared/tesforms/gameplay/BGSCompoundSoundDef.cpp:146
namespace ns_HasChildFormFunctor_QHasChildForm {
struct HasChildFormFunctor
{
    uint8_t unk00[0xC];
    uint8_t bFound; // 0x0C
    uint32_t QHasChildForm() const;
};

// Returns the 8-bit field at offset 0xC.
uint32_t HasChildFormFunctor::QHasChildForm() const
{
    return bFound;
}
}   // namespace ns_HasChildFormFunctor_QHasChildForm

// @f4 0x1402d07a0  bscore/BSTScatterTable.h:77
// Returns the object itself.
void* BSTScatterTableEntry_QKey_BGSSoundDescriptorForm_BSTSetKeyValuePolicy(void* self) { return self; }

// @f4 0x1402d07b0  bscore/bstset.h:32
// Returns the object itself.
void* BSTSetKeyValuePolicy_BGSSoundDescriptorForm_BGSSoundDescriptorForm_QKey(void* self) { return self; }

// @f4 0x1402d07c0  shared/tesforms/gameplay/BGSCompoundSoundDef.cpp:119
namespace ns_MaxAudibleDistanceFunctor_QMaxDistance {
struct MaxAudibleDistanceFunctor {
    float fMaxDistance;
    float QMaxDistance();
};

float MaxAudibleDistanceFunctor::QMaxDistance() {
    return fMaxDistance;
}
}   // namespace ns_MaxAudibleDistanceFunctor_QMaxDistance

// @f4 0x1402d07d0  bscore/bstset.h:91
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTSetBase_QSize_BGSSoundDescriptorForm(const int* bounds)
{
    return bounds[3] - bounds[4];
}

// @f4 0x1402d07e0  bscore/BSTScatterTable.h:1243
struct Record
{
    unsigned int unk00;
    unsigned int uiSize;
    unsigned int uiFree;
};
unsigned int BSTScatterTableBase_QSizeImpl_BGSSoundDescriptorForm_BSTSetKeyValuePolicy(const Record* record)
{
    return record->uiSize - record->uiFree;
}

// @f4 0x1402d07f0  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSSoundDescriptorForm_BSTSetKeyValuePolicy {
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_BGSSoundDescriptorForm_BSTSetKeyValuePolicy[];

void* BSTScatterTableKernel_QTerminatorAddr_BGSSoundDescriptorForm_BSTSetKeyValuePolicy()
{
    return BSTScatterTableKernel_deadbeef_BGSSoundDescriptorForm_BSTSetKeyValuePolicy;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSSoundDescriptorForm_BSTSetKeyValuePolicy

// @f4 0x1402d0800  bscore/BSTScatterTable.h:78
// Returns the object itself.
void* BSTScatterTableEntry_QValue_BGSSoundDescriptorForm_BSTSetKeyValuePolicy(void* self) { return self; }

// @f4 0x1402d0810  bscore/bstset.h:33
// Returns the object itself.
void* BSTSetKeyValuePolicy_QValue_BGSSoundDescriptorForm(void* self) { return self; }

// @f4 0x1402d0880  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_BGSSoundDescriptorForm_BSTSetKeyValuePolicy {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_BGSSoundDescriptorForm_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_BGSSoundDescriptorForm_BSTSetKeyValuePolicy(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 8> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* poldTable = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t uinewsize = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * uinewsize, 0, false));
    counts.capacity = uinewsize;
    counts.freeCount = uinewsize;
    entries = allocated;
    counts.freeOffset = uinewsize;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = uinewsize; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (poldTable) {
        Slot* slot = poldTable;
        for (uint32_t uioldsize = oldCapacity; uioldsize--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_BGSSoundDescriptorForm_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSSoundDescriptorForm_BSTSetKeyValuePolicy
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1402d0990  bscore/BSTArray.inl:451
uint64_t BSTArrayBase_SetAllocSize(uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);

extern unsigned char BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable[];

uint64_t BSTArray_SetAllocSize_BSAudioMonitor(uint64_t self, uint64_t aiAllocSize)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self);
    localState1.value2 = self;
    localState1.value1 = reinterpret_cast<uintptr_t>(BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable);
    const uint64_t callResult1 = BSTArrayBase_SetAllocSize((self + 0x20), reinterpret_cast<uintptr_t>(&localState1), (value1 & ~(1u << 31)), static_cast<uint32_t>(aiAllocSize), 8);
    return callResult1;
}

// @f4 0x1402d09d0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSSoundDescriptorForm_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator {
struct BSTScatterTableEntry
{
    uint64_t Item;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry* pTerminator;
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline BSTScatterTableEntry* GetFreeEntry(BSTScatterTableKernel* table, BSTScatterTableEntry* entries)
{
    BSTScatterTableEntry* result = 0;
    if (table->uiFree) {
        do {
            table->uiLastFree = (table->uiLastFree - 1) & (table->uiSize - 1);
            BSTScatterTableEntry* entry = &entries[table->uiLastFree];
            if (!entry->pNext) {
                result = entry;
            }
        } while (!result);
        --table->uiFree;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_BGSSoundDescriptorForm_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(BSTScatterTableKernel* table, BSTScatterTableEntry* entries, uint32_t auiHashValue, const BSTScatterTableEntry* apEntry)
{
    if (entries) {
    BSTScatterTableEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
    if (!phead->pNext) {
        memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
        phead->pNext = table->pTerminator;
        --table->uiFree;
        return true;
    }
    BSTScatterTableEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_uint64(&residentHash, phead->Item, 0);
    BSTScatterTableEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
    if (phead == pcoll) {
        memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
        freeEntry->pNext = phead->pNext;
        phead->pNext = freeEntry;
    } else {
        while (pcoll->pNext != phead) {
            pcoll = pcoll->pNext;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), phead, sizeof(*phead));
        pcoll->pNext = freeEntry;
        memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
        phead->pNext = table->pTerminator;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSSoundDescriptorForm_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator

// @f4 0x1402d0b70  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSSoundDescriptorForm {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSSoundDescriptorForm_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSSoundDescriptorForm_BSTSetKeyValuePolicy(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSSoundDescriptorForm(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSSoundDescriptorForm_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BGSSoundDescriptorForm_BSTSetKeyValuePolicy(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSSoundDescriptorForm

// @f4 0x1402d0c00  bscore/BSTArray.inl:380
struct SmallArray {
    unsigned int flags; char pad[4]; union { void* heap; char local[0x18]; }; unsigned int size;
    void* Data() { return (flags & 0x80000000) ? local : heap; }
    bool BSTSmallArrayHeapAllocatorCore_Allocate(unsigned int count, unsigned int itemSize, unsigned int localSize);
    bool BSTSmallArrayHeapAllocatorCore_Reallocate(unsigned int count, unsigned int oldSize, unsigned int a, unsigned int b, unsigned int itemSize, unsigned int localSize);
    void BSTArray_ConstructDefaultItems_BSAudioMonitor(unsigned int start, unsigned int count);
    bool BSTArray_BSAudioMonitor_Request_BSTSmallArrayHeapAllocator_24_SetSize(unsigned int newSize);
};
bool SmallArray::BSTArray_BSAudioMonitor_Request_BSTSmallArrayHeapAllocator_24_SetSize(unsigned int newSize) {
    bool bres = true;
    if (newSize == 0) {
        if (Data()) size = 0;
    } else if (newSize == size) {
        bres = true;
    } else {
        unsigned int capacity = flags & 0x7FFFFFFF;
        if (newSize > capacity) {
            if (capacity == 0) bres = BSTSmallArrayHeapAllocatorCore_Allocate(newSize, 8, 0x18);
            else bres = BSTSmallArrayHeapAllocatorCore_Reallocate(newSize, size, 0, 0, 8, 0x18);
            if (!bres) goto done;
            BSTArray_ConstructDefaultItems_BSAudioMonitor(size, newSize - size);
        } else if (newSize >= size) {
            BSTArray_ConstructDefaultItems_BSAudioMonitor(size, newSize - size);
        }
    }
    size = newSize;
done:
    return bres;
}

// @f4 0x1429c0af0  shared/tesforms/gameplay/BGSCompoundSoundDef.cpp:24
namespace ns_init_registerBGSSoundDescriptorCompound_BGSCompoundSoundDef {
extern uint32_t uiCompoundSoundDefKey;
extern void* registerBGSSoundDescriptorCompound_2;
extern char AutoRegisterFactory_vftable_BGSCompoundSoundDef;
extern char AutoRegisterCreator_vftable_BGSCompoundSoundDef;
extern char atexit_registerBGSSoundDescriptorCompound_BGSCompoundSoundDef;

struct Registry {
    uint8_t pad_00[0xd8];
    void* pTable;
};

void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* id, const char* name, int flag_a, int flag_b);
void* BSTSingletonImplicit_QInstance_BGSSoundDescriptor();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flag);
bool BSTScatterTableKernel_SetAt_BGSAutoWeaponSoundDef(Registry* registry, void* table, uint32_t key, uint32_t* id, void** factory, void* result);
void BSTScatterTableBase_Rehash_BGSSoundDescriptor(Registry* registry);
int atexit_atonexit(void* function);

// Registers a creator with the factory manager during static initialisation.
int init_registerBGSSoundDescriptorCompound_BGSCompoundSoundDef() {
    if (uiCompoundSoundDefKey == 0) {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&uiCompoundSoundDefKey, "BGSCompoundSoundDef", BSCRC32::FORCE_CASE_NONE, 0);
    }
    {
        uint8_t result;
        uint32_t id = uiCompoundSoundDefKey;
        registerBGSSoundDescriptorCompound_2 = &AutoRegisterFactory_vftable_BGSCompoundSoundDef;
        void* factory = &registerBGSSoundDescriptorCompound_2;
        Registry* registry = reinterpret_cast<Registry*>(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSSoundDescriptor()) + 8);
        uint32_t key;
        BSCRC32_GenerateCRC_2(&key, id, 0);
        uint32_t hash = key;
        while (!BSTScatterTableKernel_SetAt_BGSAutoWeaponSoundDef(registry, registry->pTable, hash, &id, &factory, &result)) {
            BSTScatterTableBase_Rehash_BGSSoundDescriptor(registry);
        }
    }
    registerBGSSoundDescriptorCompound_2 = &AutoRegisterCreator_vftable_BGSCompoundSoundDef;
    return atexit_atonexit(&atexit_registerBGSSoundDescriptorCompound_BGSCompoundSoundDef);
}
}   // namespace ns_init_registerBGSSoundDescriptorCompound_BGSCompoundSoundDef

// @f4 0x142b62510
namespace ns_atexit_registerBGSSoundDescriptorCompound_BGSCompoundSoundDef {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_BGSSoundDescriptor_vftable;
extern void* registerBGSSoundDescriptorCompound_2;

void atexit_registerBGSSoundDescriptorCompound_BGSCompoundSoundDef()
{
    registerBGSSoundDescriptorCompound_2 = &IBSTCreator_BGSSoundDescriptor_vftable;
}
}   // namespace ns_atexit_registerBGSSoundDescriptorCompound_BGSCompoundSoundDef
