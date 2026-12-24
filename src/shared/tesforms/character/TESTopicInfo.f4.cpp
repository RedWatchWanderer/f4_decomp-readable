// Functions of shared/tesforms/character/TESTopicInfo in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <string.h>
#include "BSSpinLock.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include <new>
#include "Setting.h"

// @f4 0x14061fa30
namespace ns_TESTopicInfo_Load {
// src: record type 0x4F with TRDA / NAM1 response chunks (dialogue topic info loader).

class TESFile
{
public:
    uint64_t unk000[86];
    uint16_t version;            // +0x2b0
    uint16_t unk2b2;
    uint32_t unk2b4;
    uint32_t chunkSize;          // +0x2b8
};

extern uint32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

static inline void* HeapAllocate(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
}

extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave
{
    explicit ContextSave(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct ScrapBuffer
{
    char* data;
};

class BSFixedString
{
public:
    ~BSFixedString();
    void* data;
};

struct LocalString
{
    void* data;
};

struct TopicResponse
{
    uint64_t unk00;
    TopicResponse* next;         // +0x08
    uint16_t unk10;              // +0x10
};

struct InfoData
{
    uint16_t unk00;
    uint16_t flags;
    float resetHours;
};

struct IndexPair
{
    uint16_t first;
    uint16_t second;
};

class TopicInfo;
struct TextTable;

struct VoiceTable;
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESTopicInfo_BGSLocalizedString_NoOpPreviousValueFunctor(TextTable* table, void* entries, uint32_t hash, TopicInfo* const* key, const LocalString* value, uint32_t* slot);
void BSTScatterTableBase_Rehash_TESTopicInfo_BGSLocalizedString(TextTable* table);
bool BSTScatterTableKernel_SetAt_TESTopicInfo_BSFixedString_NoOpPreviousValueFunctor(VoiceTable* table, void* entries, uint32_t hash, TopicInfo* const* key, const BSFixedString* value, uint32_t* slot);
void BSTScatterTableBase_Rehash_TESTopicInfo_BSFixedString(VoiceTable* table);

static inline uint32_t HashPointer(void* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    return hash;
}

struct TextTable
{
    uint8_t pad00[0x20];
    void* entries;               // +0x20

    void Insert(TopicInfo* key, const LocalString& value, uint32_t& slot)
    {
        uint32_t hash = HashPointer(key);
        while (!BSTScatterTableKernel_SetAt_TESTopicInfo_BGSLocalizedString_NoOpPreviousValueFunctor(this, entries, hash, &key, &value, &slot))
            BSTScatterTableBase_Rehash_TESTopicInfo_BGSLocalizedString(this);
    }
};

struct VoiceTable
{
    uint8_t pad00[0x20];
    void* entries;               // +0x20

    void Insert(TopicInfo* key, const BSFixedString& value, uint32_t& slot)
    {
        uint32_t hash = HashPointer(key);
        while (!BSTScatterTableKernel_SetAt_TESTopicInfo_BSFixedString_NoOpPreviousValueFunctor(this, entries, hash, &key, &value, &slot))
            BSTScatterTableBase_Rehash_TESTopicInfo_BSFixedString(this);
    }
};
class TESForm
{
public:
    static void AddCompileIndex(uint32_t& id, TESFile* file);

    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void LoadBounds(TESFile* file); virtual void V44();
    virtual void LoadPattern(TESFile* file); virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54();
    virtual void V55(); virtual void V56(); virtual void V57(); virtual const char* GetFormEditorID(); virtual bool SetFormEditorID(const char* id);
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63(); virtual void V64();
    virtual void V65(); virtual void V66(); virtual void V67(); virtual void* GetObjectTemplate();

    uint64_t unk08;
    uint32_t formFlags;          // +0x10
    uint32_t formID;
    uint64_t unk18;
};

class TopicInfo : public TESForm
{
public:
    bool TESTopicInfo_Load(TESFile* file);

    uint64_t unk20;
    uint64_t unk28;              // +0x28
    uint64_t unk30;              // +0x30
    uint8_t  conditions[8];      // +0x38
    uint16_t unk40;
    uint8_t  favorLevel;         // +0x42
    uint8_t  unk43;
    uint16_t infoFlags;          // +0x44
    uint16_t resetHours;         // +0x46
    TopicResponse* responses;    // +0x48
};

extern void* TESTopic_pLastTopic;
extern TextTable AllPromptMap_at_8;
extern VoiceTable AllOverrideFilenameMap_at_8;
extern const uint16_t TESQuestStage_usInvalidStageIndexC;

uint8_t TESFile_GetTESForm(TESFile* file);
void    TESForm_LoadForm(TopicInfo* form, TESFile* file);
int32_t TESFile_GetTESChunk(TESFile* file);
bool    TESFile_NextChunk(TESFile* file);
bool    TESFile_GetChunkData_uint(TESFile* file, void* buffer, uint32_t size);
void    TESForm_LoadVMData(TopicInfo* form, TESFile* file);
void    TESForm_LoadSoundTagComponent(TopicInfo* form, TESFile* file);
void    MemoryManager_AutoScrapBuffer_ctor_uint64(ScrapBuffer* buffer, uint32_t size, uint32_t align);
void    MemoryManager_AutoScrapBuffer_dtor(ScrapBuffer* buffer);
void    BGSMod_Template_Items_Load(void* objectTemplate, TESFile* file);
void    TESTopicInfo_SetForcedAlias(TopicInfo* info, uint32_t value);
void    TESCondition_Load(void* conditions, TESFile* file);
void    TESResponse_LoadResponseText(TopicResponse* response, TESFile* file);
void    TESTopicInfo_SetChallengeLevel(TopicInfo* info, uint32_t value);
void    TESResponse_SetStopOnSceneEnd(TopicResponse* response, bool value);
void    TESTopicInfo_SetGreetDistance(TopicInfo* info, uint32_t value);
void    TESTopicInfo_SetScene(TopicInfo* info, uint32_t value);
void    TESResponse_SetCameraPath(TopicResponse* response, uint32_t value);
void    TESTopicInfo_SetSpeaker(TopicInfo* info, uint32_t value);
void    TESTopicInfo_SetParentInfoGroup(TopicInfo* info, uint32_t value);
void    TESResponse_SetSpeakerIdle(TopicResponse* response, uint32_t value);
void    TESResponse_SetListenerIdle(TopicResponse* response, uint32_t value);
void    BGSLocalizedString_ctor(LocalString* text);
void    BGSLocalizedString_LoadChunk(LocalString* text, TESFile* file);
void    BSFixedStringCS_dtor(LocalString* text);
void    TESTopicInfo_SetSoundOutputModel(TopicInfo* info, uint32_t value);
void    BSFixedString_ctor(BSFixedString* text);
void    TESFile_GetChunkString(TESFile* file, BSFixedString* text);
int32_t BSFixedString_QLength(BSFixedString* text);
void    TESTopicInfo_SetQuestStages(TopicInfo* info, uint16_t first, uint16_t second);
void    TESTopicInfo_SetScenePhaseIndex(TopicInfo* info, uint32_t value);
TopicResponse* TESResponse_ctor(void* memory);
void    TESResponse_Load(TopicResponse* response, TESFile* file);
void    TESTopic_InsertInfo(void* manager, TopicInfo* info, uint32_t index);

bool TopicInfo::TESTopicInfo_Load(TESFile* file)
{
    if (TESFile_GetTESForm(file) != 0x4f)
        return false;
    if (!TESTopic_pLastTopic)
        return false;
    uint32_t previous = 0xFFFFFFFF;
    uint32_t quest = 0;
    TopicResponse* current = 0;
    TESForm_LoadForm(this, file);
    int32_t chunk = TESFile_GetTESChunk(file);
    while (chunk) {
        union { uint32_t value; uint16_t shortValue; };
        switch (chunk) {
        case 0x41464c41:
            {
                value = 0xFFFFFFFF;
                TESFile_GetChunkData_uint(file, &value, 4);
                TESTopicInfo_SetForcedAlias(this, value);
            }
            break;
        case 0x41445443:
            TESCondition_Load(conditions, file);
            break;
        case 0x314d414e:
            if (current)
                TESResponse_LoadResponseText(current, file);
            break;
        case 0x41544144:
            {
                InfoData data;
                if (TESFile_GetChunkData_uint(file, &data, 8)) {
                    infoFlags = data.flags;
                    resetHours = (uint16_t)(uint32_t)(data.resetHours * 65535.0f);
                }
            }
            break;
        case 0x44494445:
            {
                ContextSave context(0x62);
                ScrapBuffer buffer;
                MemoryManager_AutoScrapBuffer_ctor_uint64(&buffer, file->chunkSize, 8);
                char* text = buffer.data;
                TESFile_GetChunkData_uint(file, text, file->chunkSize);
                SetFormEditorID(text);
                MemoryManager_AutoScrapBuffer_dtor(&buffer);
                context.Restore();
            }
            break;
        case 0x44414d56:
            TESForm_LoadVMData(this, file);
            break;
        case 0x43434e49:
            {
                value = 0;
                TESFile_GetChunkData_uint(file, &value, 4);
                TESTopicInfo_SetChallengeLevel(this, value);
            }
            break;
        case 0x444d5a57:
            if (current)
                TESResponse_SetStopOnSceneEnd(current, true);
            break;
        case 0x45455247:
            {
                value = 0;
                TESFile_GetChunkData_uint(file, &value, 4);
                TESTopicInfo_SetGreetDistance(this, value);
            }
            break;
        case 0x45435354:
            {
                value = 0;
                TESFile_GetChunkData_uint(file, &value, 4);
                TESTopicInfo_SetScene(this, value);
            }
            break;
        case 0x444e424f:
            LoadBounds(file);
            break;
        case 0x4554424f:
        case 0x4c4d424f:
        case 0x544c424f:
            {
                void* objectTemplate = GetObjectTemplate();
                if (objectTemplate)
                    BGSMod_Template_Items_Load(objectTemplate, file);
            }
            break;
        case 0x49545351:
            TESFile_GetChunkData_uint(file, &quest, 4);
            TESForm::AddCompileIndex(quest, file);
            break;
        case 0x46415253:
            if (current) {
                value = 0;
                TESFile_GetChunkData_uint(file, &value, 4);
                TESResponse_SetCameraPath(current, value);
            }
            break;
        case 0x4d414e41:
            {
                value = 0;
                TESFile_GetChunkData_uint(file, &value, 4);
                TESTopicInfo_SetSpeaker(this, value);
            }
            break;
        case 0x4d414e50:
            TESFile_GetChunkData_uint(file, &previous, 4);
            if (previous)
                TESForm::AddCompileIndex(previous, file);
            break;
        case 0x4d414e45:
            TESFile_GetChunkData_uint(file, &infoFlags, 4);
            break;
        case 0x4d414e44:
            {
                value = 0;
                TESFile_GetChunkData_uint(file, &value, 4);
                unk30 = value;
            }
            break;
        case 0x4d414e47:
            {
                value = 0;
                TESFile_GetChunkData_uint(file, &value, 4);
                TESTopicInfo_SetParentInfoGroup(this, value);
            }
            break;
        case 0x4d414e53:
            if (current) {
                value = 0;
                TESFile_GetChunkData_uint(file, &value, 4);
                TESResponse_SetSpeakerIdle(current, value);
            }
            break;
        case 0x4d414e4c:
            if (current) {
                value = 0;
                TESFile_GetChunkData_uint(file, &value, 4);
                TESResponse_SetListenerIdle(current, value);
            }
            break;
        case 0x4d414e54:
            if (current) {
                shortValue = 0;
                TESFile_GetChunkData_uint(file, &shortValue, 2);
                current->unk10 = shortValue;
            }
            break;
        case 0x4d414e52:
            {
                LocalString text;
                BGSLocalizedString_ctor(&text);
                BGSLocalizedString_LoadChunk(&text, file);
                AllPromptMap_at_8.Insert(this, text, value);
                BSFixedStringCS_dtor(&text);
            }
            break;
        case 0x4d414e4f:
            {
                value = 0;
                if (TESFile_GetChunkData_uint(file, &value, 4))
                    TESTopicInfo_SetSoundOutputModel(this, value);
            }
            break;
        case 0x4d414e49:
            {
                value = 0;
                TESFile_GetChunkData_uint(file, &value, 4);
                favorLevel = (uint8_t)value;
            }
            break;
        case 0x4e525450:
            LoadPattern(file);
            break;
        case 0x52564f49:
            {
                BSFixedString text;
                BSFixedString_ctor(&text);
                TESFile_GetChunkString(file, &text);
                if (BSFixedString_QLength(&text)) {
                    AllOverrideFilenameMap_at_8.Insert(this, text, value);
                }
            }
            break;
        case 0x51444f4d:
            {
                value = 0;
                if (TESFile_GetChunkData_uint(file, &value, 4))
                    unk28 = value;
            }
            break;
        case 0x50435453:
            TESForm_LoadSoundTagComponent(this, file);
            break;
        case 0x53514954:
            {
                IndexPair pair;
                pair.first = TESQuestStage_usInvalidStageIndexC;
                pair.second = TESQuestStage_usInvalidStageIndexC;
                TESFile_GetChunkData_uint(file, &pair, 4);
                TESTopicInfo_SetQuestStages(this, pair.first, pair.second);
            }
            break;
        case 0x56544e49:
            {
                value = 0;
                TESFile_GetChunkData_uint(file, &value, 4);
                TESTopicInfo_SetScenePhaseIndex(this, value);
            }
            break;
        case 0x41445254:
        case 0x54445254:
            {
                ContextSave context(0x57);
                void* memory = HeapAllocate(0x18);
                if (memory)
                    current = TESResponse_ctor(memory);
                else
                    current = 0;
                TESResponse_Load(current, file);
                if (!responses) {
                    responses = current;
                } else {
                    TopicResponse* last = responses;
                    while (last->next)
                        last = last->next;
                    last->next = current;
                }
                context.Restore();
            }
            break;
        }
        if (!TESFile_NextChunk(file))
            break;
        chunk = TESFile_GetTESChunk(file);
    }
    infoFlags &= 0xBFFF;
    uint32_t flags = formFlags;
    if ((bool)((flags >> 6) & 1) && !(bool)((infoFlags >> 8) & 1) && unk28 == 0 && resetHours == 0)
        infoFlags |= 0x100;
    if (!(bool)((flags >> 5) & 1))
        TESTopic_InsertInfo(TESTopic_pLastTopic, this, previous);
    if (!(bool)((formFlags >> 6) & 1) && (infoFlags & 0x200))
        favorLevel = 3;
    return true;
}
}   // namespace ns_TESTopicInfo_Load

// @f4 0x140621040
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TESTopicInfo_SetChildInfoSaid {
// TESTopicInfo::SetChildInfoSaid (0x140621040): records that one of this info's child infos was said.
#define BSTARRAY_SPECIAL_MEMBERS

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

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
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
    template <class> friend class BSTScatterTableKernel;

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

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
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

private:
    void Rehash();

protected:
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


template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};


// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
struct BSTDefaultScatterTable : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                                public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                                   BSTScatterTableDefaultHashPolicy<Key>,
                                                                                   BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                                   8> >
{
};

template <class Key, class Value, template <class, class> class Table>
class BSTHashMap : public Table<Key, Value>
{
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() {}

    void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
};

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, const T& arItem);

class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    unsigned int uiWriterThread;    // 00
    unsigned int uiLock;            // 04
};

class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

// guards the said child infos
extern BSReadWriteLock InfoMapLock;

struct TOPIC_INFO_DATA
{
    unsigned short usFlags;     // 00
};

class TESTopicInfo
{
public:
    void SetChildInfoSaid(const TESTopicInfo& arInfo);

    unsigned int GetFormID() const { return iFormID; }
    bool GetInitialized() const { return (iFormFlags >> 6) & 1; }
    bool GetSayOnce() const { return (m_Data.usFlags >> 11) & 1; }
    bool CanBeSaidAgain() const { return !GetSayOnce(); }

    char cPad00[0x10];
    unsigned int iFormFlags;    // 10
    unsigned int iFormID;       // 14
    char cPad18[0x44 - 0x18];
    TOPIC_INFO_DATA m_Data;     // 44
};

// the IDs of the child infos said for each info
extern BSTHashMap<const TESTopicInfo*, BSTArray<unsigned int>*, BSTDefaultScatterTable> AllGroupSaidMap;

// src: PC_PDB_2019 0x140621040
void TESTopicInfo::SetChildInfoSaid(const TESTopicInfo& arInfo)
{
    if (GetInitialized())
    {
        if (CanBeSaidAgain())
        {
            BSAutoWriteLock kLock(&InfoMapLock);
            BSTArray<unsigned int>* parray = 0;
            if (!AllGroupSaidMap.GetValue(this, parray) || !parray)
            {
                parray = new BSTArray<unsigned int>;
                AllGroupSaidMap.SetAt(this, parray);
            }
            AddUnique(*parray, arInfo.GetFormID());
        }
    }
}
}   // namespace ns_TESTopicInfo_SetChildInfoSaid
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140621840
namespace ns_TESTopicInfo_GetForcedAlias {
// src: RTTI (class key)
class TESTopicInfo;

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB)
class BSReadWriteLock {
public:
    // BSReadWriteLock::LockForRead  // src: modding community (Buffout 4 PDB)
    void LockForRead();
    // BSReadWriteLock::UnlockRead  // src: modding community (Buffout 4 PDB)
    void UnlockRead();

    uint32_t writerThread;
    long lockCount;
};

// Holds a read lock for its lifetime.  src: modding community (Buffout 4 PDB)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock& lock) : lock(lock) { lock.LockForRead(); }
    ~BSAutoReadLock() { lock.UnlockRead(); }

    BSReadWriteLock& lock;
};

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the forced-alias hash table.  src: reasoned (key, value, next: 24 bytes)
struct ForcedAliasEntry {
    const TESTopicInfo* key;
    uint32_t value;
    ForcedAliasEntry* next;
};

// A hash table from topic info to forced alias.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct ForcedAliasMap {
    ForcedAliasEntry* Find(const TESTopicInfo* const& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        ForcedAliasEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    ForcedAliasEntry* sentinel;
    uint64_t pad20;
    ForcedAliasEntry* entries;
};

// The forced alias of each topic info.  src: reasoned (read by GetForcedAlias)
extern ForcedAliasMap AllForcedREFAliasMap;
// The lock of the forced alias table.  src: reasoned (held while they are read)
extern BSReadWriteLock InfoMapLock;

// A line of dialogue and its conditions.  src: RTTI
class TESTopicInfo {
public:
    uint32_t GetForcedAlias() const;
};

// The forced alias of this topic info, or 0xFFFFFFFF when it has none.  src: modding community (Buffout 4 PDB)
uint32_t TESTopicInfo::GetForcedAlias() const
{
    BSAutoReadLock locker(InfoMapLock);
    uint32_t result = 0xFFFFFFFF;
    ForcedAliasEntry* entry = AllForcedREFAliasMap.Find(this);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace ns_TESTopicInfo_GetForcedAlias

// @f4 0x140621a60
namespace ns_TESTopicInfo_GetChallengeLevel {
// src: RTTI (class key)
class TESTopicInfo;

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB)
class BSReadWriteLock {
public:
    // BSReadWriteLock::LockForRead  // src: modding community (Buffout 4 PDB)
    void LockForRead();
    // BSReadWriteLock::UnlockRead  // src: modding community (Buffout 4 PDB)
    void UnlockRead();

    uint32_t writerThread;
    long lockCount;
};

// Holds a read lock for its lifetime.  src: modding community (Buffout 4 PDB)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock& lock) : lock(lock) { lock.LockForRead(); }
    ~BSAutoReadLock() { lock.UnlockRead(); }

    BSReadWriteLock& lock;
};

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the challenge-level hash table.  src: reasoned (key, value, next: 24 bytes)
struct ChallengeLevelEntry {
    const TESTopicInfo* key;
    uint32_t value;
    ChallengeLevelEntry* next;
};

// A hash table from topic info to challenge level.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct ChallengeLevelMap {
    ChallengeLevelEntry* Find(const TESTopicInfo* const& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        ChallengeLevelEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    ChallengeLevelEntry* sentinel;
    uint64_t pad20;
    ChallengeLevelEntry* entries;
};

// The challenge level of each topic info.  src: reasoned (read by GetChallengeLevel)
extern ChallengeLevelMap AllSpeechChallengeMap;
// The lock of the challenge level table.  src: reasoned (held while they are read)
extern BSReadWriteLock InfoMapLock;

// A line of dialogue and its conditions.  src: RTTI
class TESTopicInfo {
public:
    uint32_t GetChallengeLevel() const;
};

// The challenge level of this topic info.  src: modding community (Buffout 4 PDB)
uint32_t TESTopicInfo::GetChallengeLevel() const
{
    BSAutoReadLock locker(InfoMapLock);
    uint32_t result = 0;
    ChallengeLevelEntry* entry = AllSpeechChallengeMap.Find(this);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace ns_TESTopicInfo_GetChallengeLevel

// @f4 0x140621cb0
namespace ns_TESTopicInfo_GetSuccessLevel {
// src: RTTI (class key)
class TESTopicInfo;

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB)
class BSReadWriteLock {
public:
    // BSReadWriteLock::LockForRead  // src: modding community (Buffout 4 PDB)
    void LockForRead();
    // BSReadWriteLock::UnlockRead  // src: modding community (Buffout 4 PDB)
    void UnlockRead();

    uint32_t writerThread;
    long lockCount;
};

// Holds a read lock for its lifetime.  src: modding community (Buffout 4 PDB)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock& lock) : lock(lock) { lock.LockForRead(); }
    ~BSAutoReadLock() { lock.UnlockRead(); }

    BSReadWriteLock& lock;
};

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the success-level hash table.  src: reasoned (key, value, next: 24 bytes)
struct SuccessLevelEntry {
    const TESTopicInfo* key;
    uint32_t value;
    SuccessLevelEntry* next;
};

// A hash table from topic info to success level.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct SuccessLevelMap {
    SuccessLevelEntry* Find(const TESTopicInfo* const& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        SuccessLevelEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    SuccessLevelEntry* sentinel;
    uint64_t pad20;
    SuccessLevelEntry* entries;
};

// The success level of each topic info.  src: reasoned (read by GetSuccessLevel)
extern SuccessLevelMap AllSuccessChallengeMap;
// The lock of the success level table.  src: reasoned (held while they are read)
extern BSReadWriteLock InfoMapLock;

// A line of dialogue and its conditions.  src: RTTI
class TESTopicInfo {
public:
    uint32_t GetSuccessLevel() const;
};

// The success level of this topic info, or 0xFFFFFFFF when it has none.  src: modding community (Buffout 4 PDB)
uint32_t TESTopicInfo::GetSuccessLevel() const
{
    BSAutoReadLock locker(InfoMapLock);
    uint32_t result = 0xFFFFFFFF;
    SuccessLevelEntry* entry = AllSuccessChallengeMap.Find(this);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace ns_TESTopicInfo_GetSuccessLevel

// @f4 0x140621f00
namespace ns_TESTopicInfo_GetPrompt {
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
};

template <class T> struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

class BSFixedStringCS {
public:
    ~BSFixedStringCS();
    BSFixedStringCS& operator=(const BSFixedStringCS&);

private:
    const char* data;
};

class BGSLocalizedString {
public:
    BGSLocalizedString();
    const char* QString() const;

private:
    BSFixedStringCS data;
};

class TESTopicInfo {
public:
    const char* GetPrompt() const;
    TESTopicInfo* GetParentInfoGroup() const;
};

struct PromptEntry {
    const TESTopicInfo* info;
    BGSLocalizedString prompt;
    const PromptEntry* next;
};

extern BSReadWriteLock InfoMapLock;

namespace BSCRC32 {
    void GenerateCRC(unsigned int& crc, unsigned __int64 pointer, unsigned int seed);
}

struct PromptMap {
    unsigned int reserved;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    const PromptEntry* sentinel;
    void* allocatorState;
    const PromptEntry* entries;

    const PromptEntry* Find(const PromptEntry* storage, unsigned int crc, const TESTopicInfo* const& info) const {
        const PromptEntry* match = nullptr;
        if (storage) {
            const PromptEntry* entry = storage + ((capacity - 1) & crc);
            if (entry && entry->next) {
                do {
                    if (entry->info == info) {
                        match = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return match;
    }

    bool GetAt(const TESTopicInfo* const& info, BGSLocalizedString& prompt) const {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<unsigned __int64>(info), 0);
        const PromptEntry* storage = entries;
        const PromptEntry* entry = Find(storage, crc, info);
        const bool found = entry != nullptr;
        if (found)
            prompt = entry->prompt;
        return found;
    }
};

extern PromptMap AllPromptMap_at_8;

// src: PC_PDB_2019 0x140621f00
const char* TESTopicInfo::GetPrompt() const {
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(InfoMapLock);
    const char* retval = "";
    BGSLocalizedString prompt;
    if (AllPromptMap_at_8.GetAt(this, prompt)) {
        retval = prompt.QString();
    } else if (TESTopicInfo* parent = GetParentInfoGroup()) {
        retval = parent->GetPrompt();
    }
    return retval;
}
}   // namespace ns_TESTopicInfo_GetPrompt

// @f4 0x1406221e0
namespace ns_TESTopicInfo_GetSpeaker {
// src: RTTI (class key)
class TESNPC;
// src: RTTI (class key)
class TESTopicInfo;

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB)
class BSReadWriteLock {
public:
    // BSReadWriteLock::LockForRead  // src: modding community (Buffout 4 PDB)
    void LockForRead();
    // BSReadWriteLock::UnlockRead  // src: modding community (Buffout 4 PDB)
    void UnlockRead();

    uint32_t writerThread;
    long lockCount;
};

// Holds a read lock for its lifetime.  src: modding community (Buffout 4 PDB)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock& lock) : lock(lock) { lock.LockForRead(); }
    ~BSAutoReadLock() { lock.UnlockRead(); }

    BSReadWriteLock& lock;
};

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the speaker hash table.  src: reasoned (key, value, next: 24 bytes)
struct SpeakerEntry {
    const TESTopicInfo* key;
    TESNPC* value;
    SpeakerEntry* next;
};

// A hash table from topic info to speaker.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct SpeakerMap {
    SpeakerEntry* Find(const TESTopicInfo* const& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        SpeakerEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    SpeakerEntry* sentinel;
    uint64_t pad20;
    SpeakerEntry* entries;
};

// The speaker of each topic info.  src: reasoned (read by GetSpeaker)
extern SpeakerMap AllSpeakerMap;
// The lock of the speaker table.  src: reasoned (held while they are read)
extern BSReadWriteLock InfoMapLock;

// A line of dialogue and its conditions.  src: RTTI
class TESTopicInfo {
public:
    TESNPC* GetSpeaker() const;
};

// The actor base that speaks this topic info, or none.  src: modding community (Buffout 4 PDB)
TESNPC* TESTopicInfo::GetSpeaker() const
{
    BSAutoReadLock locker(InfoMapLock);
    TESNPC* result = 0;
    SpeakerEntry* entry = AllSpeakerMap.Find(this);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace ns_TESTopicInfo_GetSpeaker

// @f4 0x140622400
namespace ns_TESTopicInfo_GetGreetDistance {
// src: RTTI (class key)
class TESTopicInfo;

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB)
class BSReadWriteLock {
public:
    // BSReadWriteLock::LockForRead  // src: modding community (Buffout 4 PDB)
    void LockForRead();
    // BSReadWriteLock::UnlockRead  // src: modding community (Buffout 4 PDB)
    void UnlockRead();

    uint32_t writerThread;
    long lockCount;
};

// Holds a read lock for its lifetime.  src: modding community (Buffout 4 PDB)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock& lock) : lock(lock) { lock.LockForRead(); }
    ~BSAutoReadLock() { lock.UnlockRead(); }

    BSReadWriteLock& lock;
};

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the greet-distance hash table.  src: reasoned (key, value, next: 24 bytes)
struct GreetDistanceEntry {
    const TESTopicInfo* key;
    uint32_t value;
    GreetDistanceEntry* next;
};

// A hash table from topic info to greet distance.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct GreetDistanceMap {
    GreetDistanceEntry* Find(const TESTopicInfo* const& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        GreetDistanceEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    GreetDistanceEntry* sentinel;
    uint64_t pad20;
    GreetDistanceEntry* entries;
};

// The greet distance of each topic info.  src: reasoned (read by GetGreetDistance)
extern GreetDistanceMap AllGreetDistanceMap;
// The lock of the greet distance table.  src: reasoned (held while they are read)
extern BSReadWriteLock InfoMapLock;

// A line of dialogue and its conditions.  src: RTTI
class TESTopicInfo {
public:
    uint32_t GetGreetDistance() const;
};

// The greet distance of this topic info.  src: modding community (Buffout 4 PDB)
uint32_t TESTopicInfo::GetGreetDistance() const
{
    BSAutoReadLock locker(InfoMapLock);
    uint32_t result = 0;
    GreetDistanceEntry* entry = AllGreetDistanceMap.Find(this);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace ns_TESTopicInfo_GetGreetDistance

// @f4 0x140623250
namespace ns_TESTopicInfo_RunResult {
class BGSScene;
class TESTopic;
class TESGlobal;
class HandleManager;

enum TOPIC_INFO_RESULT_SCRIPT
{
    TOPIC_INFO_RESULT_BEGIN = 0,
    TOPIC_INFO_RESULT_END = 1
};

namespace TESTopicInfoEvent
{
    enum TopicInfoEventType
    {
        kBegin = 0,
        kEnd = 1
    };
}

template <uint32_t uiBits, uint32_t uiAgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}

    uint32_t uiHandle;
};

template <class T, class HandleT = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public HandleT
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : HandleT(arOther) {}
};

class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
        {
            DeleteThis();
        }
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
        {
            m_pObject->DecRefCount();
        }
    }

    operator T*() const
    {
        return m_pObject;
    }

    T* m_pObject;
};

template <class T, class HandleManagerT = HandleManager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(
        BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
        NiPointer<T>& arOut);
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* apObj)
    {
        if (apObj && _InterlockedDecrement(reinterpret_cast<long*>(&apObj->uiRefCount)) == 0)
        {
            delete apObj;
        }
    }
};

template <class T, class RefCountT = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        RefCountT::Release(pObject);
    }

    T* pObject;
};

namespace REFREventCallbacks
{
    class IEventCallback
    {
    public:
        virtual ~IEventCallback();

        uint32_t uiRefCount;
    };
}

namespace TESObjectREFR_Events
{
    void SendTopicInfo(
        uint32_t auiTopicInfoID,
        const NiPointer<TESObjectREFR>& arRef,
        TESTopicInfoEvent::TopicInfoEventType aeEventType,
        uint16_t ausStage,
        const BSTSmartPointer<REFREventCallbacks::IEventCallback, BSTSmartPointerIntrusiveRefCount>& arCallback);
}

namespace BSCRC32
{
    void GenerateCRC(uint32_t& aruiCRC, uint64_t auiVal, uint32_t auiSeed);
}

extern uint16_t TESQuestStage_usInvalidStageIndexC;

struct TopicInfoStagePair
{
    TopicInfoStagePair() : usBeginStage(TESQuestStage_usInvalidStageIndexC), usEndStage(TESQuestStage_usInvalidStageIndexC) {}

    uint16_t usBeginStage;
    uint16_t usEndStage;
};

class TESTopicInfo;

struct TopicInfoStageEntry
{
    const TESTopicInfo* pKey;
    TopicInfoStagePair kValue;
    TopicInfoStageEntry* pNext;
};

class TopicInfoStageTable
{
public:
    const TopicInfoStageEntry* FindEntry(const TESTopicInfo* apKey) const
    {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<uint64_t>(apKey), 0);
        const TopicInfoStageEntry* pFound = 0;
        if (pEntries)
        {
            const TopicInfoStageEntry* pEntry = &pEntries[uiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                const TopicInfoStageEntry* pSentinelLocal = pSentinel;
                do
                {
                    if (pEntry->pKey == apKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinelLocal);
            }
        }
        return pFound;
    }

    bool GetAt(const TESTopicInfo* apKey, TopicInfoStagePair& arOut) const
    {
        const TopicInfoStageEntry* pEntry = FindEntry(apKey);
        if (pEntry)
        {
            arOut = pEntry->kValue;
            return true;
        }
        return false;
    }

    uint32_t uiHeaderReserved;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiLastFree;
    TopicInfoStageEntry* pSentinel;
    uint64_t uiAllocatorHeader;
    TopicInfoStageEntry* pEntries;
};

extern TopicInfoStageTable AllQuestStageMap_at_8;

struct TOPIC_INFO_DATA
{
    uint16_t usFlags;
    uint16_t usTimeUntilReset;
};

class TESTopicInfo : public TESForm
{
public:
    BGSScene* RunResult(
        TOPIC_INFO_RESULT_SCRIPT aeScript,
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef,
        bool abSkipSceneStart);

    void SetAllSaidTrackingData();
    BGSScene* GetScene() const;
    void StartScene(TESObjectREFR* apRef);

    TESTopic* pParentTopic;
    TESGlobal* pResetGlobal;
    TESTopicInfo* pDataInfo;
    uint64_t objConditions;
    uint16_t iInfoIndex;
    uint8_t ucSubtitlePriority;
    bool bSaidOnce;
    TOPIC_INFO_DATA m_Data;
    uint64_t m_ListResponses;
};

// src: PC_PDB_2019 0x140623250
BGSScene* TESTopicInfo::RunResult(
    TOPIC_INFO_RESULT_SCRIPT aeScript,
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef,
    bool abSkipSceneStart)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spref);
    if (!spref)
    {
        return 0;
    }

    TopicInfoStagePair kStages;
    AllQuestStageMap_at_8.GetAt(this, kStages);
    uint16_t usBegin = kStages.usBeginStage;
    uint16_t usEnd = kStages.usEndStage;
    TESObjectREFR_Events::SendTopicInfo(
        iFormID,
        spref,
        (aeScript == TOPIC_INFO_RESULT_BEGIN) ? TESTopicInfoEvent::kBegin : TESTopicInfoEvent::kEnd,
        (aeScript == TOPIC_INFO_RESULT_BEGIN) ? usBegin : usEnd,
        BSTSmartPointer<REFREventCallbacks::IEventCallback, BSTSmartPointerIntrusiveRefCount>());

    if (TESTopicInfo* pData = pDataInfo)
    {
        TopicInfoStagePair kDataStages;
        AllQuestStageMap_at_8.GetAt(pData, kDataStages);
        TESObjectREFR_Events::SendTopicInfo(
            pData->iFormID,
            spref,
            (aeScript == TOPIC_INFO_RESULT_BEGIN) ? TESTopicInfoEvent::kBegin : TESTopicInfoEvent::kEnd,
            (aeScript == TOPIC_INFO_RESULT_BEGIN) ? kDataStages.usBeginStage : kDataStages.usEndStage,
            BSTSmartPointer<REFREventCallbacks::IEventCallback, BSTSmartPointerIntrusiveRefCount>());
    }

    if (aeScript == TOPIC_INFO_RESULT_END)
    {
        SetAllSaidTrackingData();
        AddChange(0x40000000);
        m_Data.usFlags |= 0x4000;
    }

    BGSScene* pScene = 0;
    if (!abSkipSceneStart)
    {
        pScene = GetScene();
        if (aeScript == TOPIC_INFO_RESULT_BEGIN && (m_Data.usFlags & 1) == 0)
        {
            StartScene(spref);
        }
    }
    return pScene;
}
}   // namespace ns_TESTopicInfo_RunResult

// @f4 0x1406234f0
namespace ns_TESTopicInfo_StartSceneOnEnd {
// The base of every form.  src: RTTI (TESForm), PC_PDB_2019 (layout)
class TESForm {
public:
    virtual ~TESForm();

    // Form flag 0x20 marks a deleted form.
    bool IsDeleted() const { return (formFlags >> 5) & 1; }

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

class TESTopic;
class TESGlobal;
class TESConditionItem;
class TESResponse;
class BGSScene;

// src: PC_PDB_2019 TESCondition
class TESCondition {
public:
    TESConditionItem* pHead;
};

// src: PC_PDB_2019 TOPIC_INFO_DATA
struct TOPIC_INFO_DATA {
    unsigned short usFlags;
    unsigned short usTimeUntilReset;
};

// src: PC_PDB_2019 ResponseListWrapper
class ResponseListWrapper {
public:
    TESResponse* pHead;
};

// A dialogue topic response.  src: PC_PDB_2019 TESTopicInfo
class TESTopicInfo : public TESForm {
public:
    // src: f4decomp_symbols.json (TESTopicInfo::GetScene)
    BGSScene* GetScene() const;
    // src: f4decomp_symbols.json (TESTopicInfo::StartScene)
    void StartScene(TESObjectREFR* apRef);
    BGSScene* StartSceneOnEnd(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);

    TESTopic* pParentTopic;
    TESGlobal* pResetGlobal;
    TESTopicInfo* pDataInfo;
    TESCondition objConditions;
    unsigned short iInfoIndex;
    unsigned char ucSubtitlePriority;
    bool bSaidOnce;
    TOPIC_INFO_DATA m_Data;
    ResponseListWrapper m_ListResponses;
};

// Starts the response's scene on the reference when the response starts its scene at its end (flag 1); returns
// that scene.
// src: PC_PDB_2019 0x1406234f0
BGSScene* TESTopicInfo::StartSceneOnEnd(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef)
{
    BGSScene* pScene = nullptr;
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spref);
    if (spref) {
        if (m_Data.usFlags & 1) {
            pScene = GetScene();
            StartScene(spref);
        }
    }
    return pScene;
}
}   // namespace ns_TESTopicInfo_StartSceneOnEnd

// @f4 0x140623680
namespace ns_TESTopicInfo_StartScene {
class TESQuest;
class TESObjectREFR;
class BGSScenePhase;
class HandleManager;

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&iRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long iRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <int FREE_LIST_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iHandle(arHandle.iHandle) {}

    uint32_t iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class TESObjectREFR;

__declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(BSPointerHandle<TESObjectREFR>& ahHandle, NiPointer<TESObjectREFR>& aspObject);

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject) { return BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(ahHandle, aspObject); }
};

class BGSScene;

class TESForm
{
public:
    virtual void TESForm_v00();
    virtual void TESForm_v01();
    virtual void TESForm_v02();
    virtual void TESForm_v03();
    virtual void TESForm_v04();
    virtual void TESForm_v05();
    virtual void TESForm_v06();
    virtual void TESForm_v07();
    virtual void TESForm_v08();
    virtual void TESForm_v09();
    virtual void TESForm_v0a();
    virtual void TESForm_v0b();
    virtual void TESForm_v0c();
    virtual void TESForm_v0d();
    virtual void TESForm_v0e();
    virtual void TESForm_v0f();
    virtual void TESForm_v10();
    virtual void TESForm_v11();
    virtual void TESForm_v12();
    virtual void TESForm_v13();
    virtual void TESForm_v14();
    virtual void SetDelete(bool abDeleted);

    char pad08[0x1a - 0x08];
    uint8_t formType;
    char pad1b[0x20 - 0x1b];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void TESObjectREFR_v00();
    virtual void TESObjectREFR_v01();
    virtual void TESObjectREFR_v02();
    virtual void TESObjectREFR_v03();
    virtual void TESObjectREFR_v04();
    virtual void TESObjectREFR_v05();
    virtual void TESObjectREFR_v06();
    virtual void TESObjectREFR_v07();
    virtual void TESObjectREFR_v08();
    virtual void TESObjectREFR_v09();
    virtual void TESObjectREFR_v0a();
    virtual void TESObjectREFR_v0b();
    virtual void TESObjectREFR_v0c();
    virtual void TESObjectREFR_v0d();
    virtual void TESObjectREFR_v0e();
    virtual void TESObjectREFR_v0f();
    virtual void TESObjectREFR_v10();
    virtual void TESObjectREFR_v11();
    virtual void TESObjectREFR_v12();
    virtual void TESObjectREFR_v13();
    virtual void TESObjectREFR_v14();
    virtual void TESObjectREFR_v15();
    virtual void TESObjectREFR_v16();
    virtual void TESObjectREFR_v17();
    virtual void TESObjectREFR_v18();
    virtual void TESObjectREFR_v19();
    virtual void TESObjectREFR_v1a();
    virtual void TESObjectREFR_v1b();
    virtual void TESObjectREFR_v1c();
    virtual void TESObjectREFR_v1d();
    virtual void TESObjectREFR_v1e();
    virtual void TESObjectREFR_v1f();
    virtual void TESObjectREFR_v20();
    virtual void TESObjectREFR_v21();
    virtual void TESObjectREFR_v22();
    virtual void TESObjectREFR_v23();
    virtual void TESObjectREFR_v24();
    virtual void TESObjectREFR_v25();
    virtual void TESObjectREFR_v26();
    virtual void TESObjectREFR_v27();
    virtual void TESObjectREFR_v28();
    virtual void TESObjectREFR_v29();
    virtual void TESObjectREFR_v2a();
    virtual void TESObjectREFR_v2b();
    virtual void TESObjectREFR_v2c();
    virtual void TESObjectREFR_v2d();
    virtual void TESObjectREFR_v2e();
    virtual void TESObjectREFR_v2f();
    virtual void TESObjectREFR_v30();
    virtual void TESObjectREFR_v31();
    virtual void TESObjectREFR_v32();
    virtual void TESObjectREFR_v33();
    virtual void TESObjectREFR_v34();
    virtual void TESObjectREFR_v35();
    virtual void TESObjectREFR_v36();
    virtual void TESObjectREFR_v37();
    virtual void TESObjectREFR_v38();
    virtual void TESObjectREFR_v39();
    virtual void TESObjectREFR_v3a();
    virtual void TESObjectREFR_v3b();
    virtual void TESObjectREFR_v3c();
    virtual void TESObjectREFR_v3d();
    virtual void TESObjectREFR_v3e();
    virtual void TESObjectREFR_v3f();
    virtual void TESObjectREFR_v40();
    virtual void TESObjectREFR_v41();
    virtual void TESObjectREFR_v42();
    virtual void TESObjectREFR_v43();
    virtual void TESObjectREFR_v44();
    virtual void TESObjectREFR_v45();
    virtual BGSScene* GetCurrentScene() const;
    virtual void SetCurrentScene(BGSScene* apScene);
};

class Actor : public TESObjectREFR
{
public:
    char pad[0x37c - 0x30];
    BSPointerHandle<TESObjectREFR> hActorTarget;
};

extern TESObjectREFR* pPlayer_2;

class BGSScenePhase
{
public:
    void RunEndScript(BGSScene* apScene, uint32_t auiPhaseIndex);

    char pad00[0x10];
    uint16_t bUnk0 : 1;
    uint16_t bEndScriptRun : 1;
    bool EndRun() const { return bEndScriptRun; }
};

bool BGSScene_QPlayerDialogueScene(BGSScene* apScene);

enum SCENE_ACTOR_FLAG
{
    SCENE_ACTOR_FLAG_1 = 1
};

enum ACTOR_ACTION_TYPE
{
    ACTOR_ACTION_TYPE_2 = 2
};


class BGSScene : public TESForm
{
public:
    bool ComputeSceneActorFlagValue(const TESObjectREFR* apActor, SCENE_ACTOR_FLAG aeFlag) const;
    void EvaluateOutsideActorAction(const TESObjectREFR* apActor, ACTOR_ACTION_TYPE aeAction, bool abForce);
    void SetSceneActive(bool abActive);
    void SetLastSpeakerID(uint32_t auiID);
    void CompleteAllActions(uint32_t auiPhase);
    uint32_t GetReferencesSceneID(const TESObjectREFR* apRef) const;
    void SetLastTarget(TESObjectREFR* apTarget);

    bool QFlag6() const { if (pTemplateScene) return pTemplateScene->bFlag6; return bFlag6; }
    static bool Flag5Of(const BGSScene* apScene, BGSScene* apTemplate) { if (apTemplate) return BGSScene_QPlayerDialogueScene(apTemplate); return apScene->bFlag5; }
    bool QFlag5() const
    {
        if (pTemplateScene)
            return BGSScene_QPlayerDialogueScene(pTemplateScene);
        return bFlag5;
    }

    char pad20[0x28 - 0x20];
    uint32_t uiSceneFlags0 : 20;
    uint32_t bActive : 1;
    uint32_t uiSceneFlags1 : 11;
    bool IsActive() const { return bActive; }
    void SetActive() { bActive = true; }
    char pad2c[4];
    BGSScenePhase** pPhases;
    uint32_t uiPhaseCapacity;
    char pad3c[4];
    uint32_t uiPhaseCount;
    char pad44[0xa8 - 0x44];
    TESQuest* pParentQuest;
    BGSScene* pTemplateScene;
    uint32_t bFlag0 : 5;
    uint32_t bFlag5 : 1;
    uint32_t bFlag6 : 1;
    uint32_t bFlag7 : 25;
    char padbc[0xcc - 0xbc];
    uint32_t uiCurrentPhase;
    uint32_t uiStartPhase;
};

class TESQuest
{
public:
    void ForceRefIntoAlias(uint32_t auiAliasID, TESObjectREFR* apRef);
};

class TESTopic
{
public:
    char pad00[0x32];
    uint16_t usSubtype;
};

struct TopicSubtypeInfo
{
    int iCategory;
    char pad04[0x28 - 4];
};

extern TopicSubtypeInfo pTopicSubtypeData_0_eType[];

class MenuTopicManager
{
public:
    char pad00[0x52];
    bool bSceneStarting;
};

extern MenuTopicManager* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;

class TESTopicInfo : public TESForm
{
public:
    BGSScene* GetScene() const;
    uint32_t GetForcedAlias() const;
    uint32_t GetSceneStartPhaseIndex() const;
    void StartScene(TESObjectREFR* apRef);

    TESTopic* pParentTopic;
};

void TESTopicInfo::StartScene(TESObjectREFR* apRef)
{
    BGSScene* pScene = GetScene();
    if (!pScene)
        return;
    BGSScene* pCurrent = apRef->GetCurrentScene();
    if (pCurrent && pCurrent != pScene)
    {
        if (pTopicSubtypeData_0_eType[pParentTopic->usSubtype].iCategory == 2 || (!pCurrent->QFlag6() && pCurrent->QFlag5()) || !pCurrent->ComputeSceneActorFlagValue(apRef, SCENE_ACTOR_FLAG_1))
        {
            if (pCurrent->QFlag5() && pScene->QFlag5())
                BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bSceneStarting = true;
            BGSScene* pSceneTemplate = pScene->pTemplateScene;
            if (BGSScene::Flag5Of(pScene, pSceneTemplate) && !(pCurrent->QFlag5() && BGSScene::Flag5Of(pScene, pSceneTemplate)))
            {
                pCurrent->EvaluateOutsideActorAction(apRef, ACTOR_ACTION_TYPE_2, false);
                apRef->SetCurrentScene(0);
            }
            else
            {
                pCurrent->SetActive();
            }
            if (pCurrent->IsActive())
            {
                uint32_t uiPhase = pCurrent->uiCurrentPhase;
                if (uiPhase < pCurrent->uiPhaseCount)
                {
                    BGSScenePhase* pPhase = pCurrent->pPhases[uiPhase];
                    if (pPhase && !pPhase->EndRun())
                        pPhase->RunEndScript(pCurrent, uiPhase);
                }
            }
        }
    }
    uint32_t uiAlias = GetForcedAlias();
    if (uiAlias != 0xffffffff && pScene->pParentQuest)
        pScene->pParentQuest->ForceRefIntoAlias(uiAlias, apRef);
    pScene->SetDelete(false);
    pScene->CompleteAllActions(GetSceneStartPhaseIndex());
    pScene->SetSceneActive(true);
    pScene->uiStartPhase = GetSceneStartPhaseIndex();
    pScene->SetLastSpeakerID(pScene->GetReferencesSceneID(apRef));
    Actor* pActor = apRef->formType == 0x41 ? (Actor*)apRef : 0;
    if (pActor)
    {
        BSPointerHandle<TESObjectREFR> hTarget(pActor->hActorTarget);
        NiPointer<TESObjectREFR> spactortarget;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, spactortarget);
        if (spactortarget)
            pScene->SetLastTarget(spactortarget);
    }
    else
    {
        pScene->SetLastTarget(pPlayer_2);
    }
}
}   // namespace ns_TESTopicInfo_StartScene

// @f4 0x1406273e0
namespace ns_BSStringUtilities_Split_BSFixedStringCS_BSScrapArrayAllocator {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The empty string.
extern const char str_empty[];

// The engine heap.  src: f4decomp_symbols.json (MemoryManager::AutoScrapBuffer members)
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedStringCS members)
class BSFixedStringCS {
public:
    BSFixedStringCS(const char* apString);
    BSFixedStringCS(BSFixedStringCS&& arString);
    ~BSFixedStringCS();

    const char* pString;
};

// A BSTArray<BSFixedStringCS, BSScrapArrayAllocator>.  src: PC_PDB_2019 (BSTArray layout)
struct Unknown_Array {
    // BSTArray<BSFixedStringCS,BSScrapArrayAllocator>::Add, out of line.  src: PC_PDB_2019 0x140126890
    uint32_t BSTArray_BSFixedStringCS_BSScrapArrayAllocator_Add(BSFixedStringCS&& amValue);

    void Clear()
    {
        if (allocator.data) {
            BSFixedStringCS* item = static_cast<BSFixedStringCS*>(allocator.data);
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~BSFixedStringCS();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
    }

    void Push(BSFixedStringCS&& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(BSFixedStringCS));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        BSFixedStringCS* slot = static_cast<BSFixedStringCS*>(allocator.data) + index;
        if (slot) {
            new (slot) BSFixedStringCS(static_cast<BSFixedStringCS&&>(item));
        }
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Splits the string at every character of apSplitOn into arSplitStrings; with abAllowEmptyFields, separators that
// follow each other, and separators at either end, give empty strings.
// src: PC_PDB_2019 0x1406273e0 (BSStringUtilities::Split<BSFixedStringCS,BSScrapArrayAllocator>)
void BSStringUtilities_Split_BSFixedStringCS_BSScrapArrayAllocator(const char* apString, const char* apSplitOn, Unknown_Array& arSplitStrings, bool abAllowEmptyFields)
{
    uint32_t length = static_cast<uint32_t>(strlen(apString)) + 1;
    MemoryManager::AutoScrapBuffer buff(length, 8);
    char* text = static_cast<char*>(buff.pPtr);
    strcpy_s(text, length, apString);
    arSplitStrings.Clear();
    if (abAllowEmptyFields && length > 1 && apSplitOn && *apString == *apSplitOn) {
        arSplitStrings.BSTArray_BSFixedStringCS_BSScrapArrayAllocator_Add(BSFixedStringCS(str_empty));
    }
    char* ptokContext = nullptr;
    for (char* token = strtok_s(text, apSplitOn, &ptokContext); token; token = strtok_s(nullptr, apSplitOn, &ptokContext)) {
        arSplitStrings.Push(BSFixedStringCS(token));
        if (abAllowEmptyFields) {
            while (*ptokContext && strchr(apSplitOn, *ptokContext)) {
                *ptokContext = '\0';
                arSplitStrings.Push(BSFixedStringCS(ptokContext));
                ++ptokContext;
            }
        }
    }
    if (abAllowEmptyFields && length > 1 && strchr(apSplitOn, apString[length - 2])) {
        arSplitStrings.BSTArray_BSFixedStringCS_BSScrapArrayAllocator_Add(BSFixedStringCS(str_empty));
    }
}
}   // namespace ns_BSStringUtilities_Split_BSFixedStringCS_BSScrapArrayAllocator

// @f4 0x1429d8af0
namespace ns_init_iSpeechChallengeDifficultyAverage {
// src: PC_PDB_2019 0x1429d8af0: iSpeechChallengeDifficultyAverage. One definition, two functions: its dynamic initializer 0x1429d8af0 and its atexit
// destructor 0x142b6fe00.
SettingT<GameSettingCollection> iSpeechChallengeDifficultyAverage("iSpeechChallengeDifficultyAverage", 50);
}   // namespace ns_init_iSpeechChallengeDifficultyAverage

// @f4 0x1429d8b50
namespace ns_init_iSpeechChallengeDifficultyEasy {
// src: PC_PDB_2019 0x1429d8b50: iSpeechChallengeDifficultyEasy. One definition, two functions: its dynamic initializer 0x1429d8b50 and its atexit
// destructor 0x142b6fe40.
SettingT<GameSettingCollection> iSpeechChallengeDifficultyEasy("iSpeechChallengeDifficultyEasy", 25);
}   // namespace ns_init_iSpeechChallengeDifficultyEasy

// @f4 0x1429d8bb0
namespace ns_init_iSpeechChallengeDifficultyHard {
// src: PC_PDB_2019 0x1429d8bb0: iSpeechChallengeDifficultyHard. One definition, two functions: its dynamic initializer 0x1429d8bb0 and its atexit
// destructor 0x142b6fe80.
SettingT<GameSettingCollection> iSpeechChallengeDifficultyHard("iSpeechChallengeDifficultyHard", 75);
}   // namespace ns_init_iSpeechChallengeDifficultyHard

// @f4 0x1429d8c10
namespace ns_init_iSpeechChallengeDifficultyVeryEasy {
// src: PC_PDB_2019 0x1429d8c10: iSpeechChallengeDifficultyVeryEasy. One definition, two functions: its dynamic initializer 0x1429d8c10 and its atexit
// destructor 0x142b6fec0.
SettingT<GameSettingCollection> iSpeechChallengeDifficultyVeryEasy("iSpeechChallengeDifficultyVeryEasy", 0);
}   // namespace ns_init_iSpeechChallengeDifficultyVeryEasy

// @f4 0x1429d8c70
namespace ns_init_iSpeechChallengeDifficultyVeryHard {
// src: PC_PDB_2019 0x1429d8c70: iSpeechChallengeDifficultyVeryHard. One definition, two functions: its dynamic initializer 0x1429d8c70 and its atexit
// destructor 0x142b6ff00.
SettingT<GameSettingCollection> iSpeechChallengeDifficultyVeryHard("iSpeechChallengeDifficultyVeryHard", 100);
}   // namespace ns_init_iSpeechChallengeDifficultyVeryHard

// @f4 0x1429d8cd0
namespace ns_init_sDefaultPlayerAddressDisplayFemale {
// src: PC_PDB_2019 0x1429d8cd0: sDefaultPlayerAddressDisplayFemale. One definition, two functions: its dynamic initializer 0x1429d8cd0 and its atexit
// destructor 0x142b6ff40.
SettingT<GameSettingCollection> sDefaultPlayerAddressDisplayFemale("sDefaultPlayerAddressDisplayFemale", "Madam");
}   // namespace ns_init_sDefaultPlayerAddressDisplayFemale

// @f4 0x1429d8d30
namespace ns_init_sDefaultPlayerAddressDisplayMale {
// src: PC_PDB_2019 0x1429d8d30: sDefaultPlayerAddressDisplayMale. One definition, two functions: its dynamic initializer 0x1429d8d30 and its atexit
// destructor 0x142b6ff80.
SettingT<GameSettingCollection> sDefaultPlayerAddressDisplayMale("sDefaultPlayerAddressDisplayMale", "Sir");
}   // namespace ns_init_sDefaultPlayerAddressDisplayMale

// @f4 0x1429d8d90
namespace ns_init_sDefaultPlayerAddressFileFemale {
// src: PC_PDB_2019 0x1429d8d90: sDefaultPlayerAddressFileFemale. One definition, two functions: its dynamic initializer 0x1429d8d90 and its atexit
// destructor 0x142b6ffc0.
SettingT<GameSettingCollection> sDefaultPlayerAddressFileFemale("sDefaultPlayerAddressFileFemale", "Madam");
}   // namespace ns_init_sDefaultPlayerAddressFileFemale

// @f4 0x1429d8df0
namespace ns_init_sDefaultPlayerAddressFileMale {
// src: PC_PDB_2019 0x1429d8df0: sDefaultPlayerAddressFileMale. One definition, two functions: its dynamic initializer 0x1429d8df0 and its atexit
// destructor 0x142b70000.
SettingT<GameSettingCollection> sDefaultPlayerAddressFileMale("sDefaultPlayerAddressFileMale", "Sir");
}   // namespace ns_init_sDefaultPlayerAddressFileMale

// @f4 0x142b6fe00
namespace ns_atexit_iSpeechChallengeDifficultyAverage {
// src: PC_PDB_2019 0x1429d8af0: iSpeechChallengeDifficultyAverage. One definition, two functions: its dynamic initializer 0x1429d8af0 and its atexit
// destructor 0x142b6fe00.
SettingT<GameSettingCollection> iSpeechChallengeDifficultyAverage("iSpeechChallengeDifficultyAverage", 50);
}   // namespace ns_atexit_iSpeechChallengeDifficultyAverage

// @f4 0x142b6fe40
namespace ns_atexit_iSpeechChallengeDifficultyEasy {
// src: PC_PDB_2019 0x1429d8b50: iSpeechChallengeDifficultyEasy. One definition, two functions: its dynamic initializer 0x1429d8b50 and its atexit
// destructor 0x142b6fe40.
SettingT<GameSettingCollection> iSpeechChallengeDifficultyEasy("iSpeechChallengeDifficultyEasy", 25);
}   // namespace ns_atexit_iSpeechChallengeDifficultyEasy

// @f4 0x142b6fe80
namespace ns_atexit_iSpeechChallengeDifficultyHard {
// src: PC_PDB_2019 0x1429d8bb0: iSpeechChallengeDifficultyHard. One definition, two functions: its dynamic initializer 0x1429d8bb0 and its atexit
// destructor 0x142b6fe80.
SettingT<GameSettingCollection> iSpeechChallengeDifficultyHard("iSpeechChallengeDifficultyHard", 75);
}   // namespace ns_atexit_iSpeechChallengeDifficultyHard

// @f4 0x142b6fec0
namespace ns_atexit_iSpeechChallengeDifficultyVeryEasy {
// src: PC_PDB_2019 0x1429d8c10: iSpeechChallengeDifficultyVeryEasy. One definition, two functions: its dynamic initializer 0x1429d8c10 and its atexit
// destructor 0x142b6fec0.
SettingT<GameSettingCollection> iSpeechChallengeDifficultyVeryEasy("iSpeechChallengeDifficultyVeryEasy", 0);
}   // namespace ns_atexit_iSpeechChallengeDifficultyVeryEasy

// @f4 0x142b6ff00
namespace ns_atexit_iSpeechChallengeDifficultyVeryHard {
// src: PC_PDB_2019 0x1429d8c70: iSpeechChallengeDifficultyVeryHard. One definition, two functions: its dynamic initializer 0x1429d8c70 and its atexit
// destructor 0x142b6ff00.
SettingT<GameSettingCollection> iSpeechChallengeDifficultyVeryHard("iSpeechChallengeDifficultyVeryHard", 100);
}   // namespace ns_atexit_iSpeechChallengeDifficultyVeryHard

// @f4 0x142b6ff40
namespace ns_atexit_sDefaultPlayerAddressDisplayFemale {
// src: PC_PDB_2019 0x1429d8cd0: sDefaultPlayerAddressDisplayFemale. One definition, two functions: its dynamic initializer 0x1429d8cd0 and its atexit
// destructor 0x142b6ff40.
SettingT<GameSettingCollection> sDefaultPlayerAddressDisplayFemale("sDefaultPlayerAddressDisplayFemale", "Madam");
}   // namespace ns_atexit_sDefaultPlayerAddressDisplayFemale

// @f4 0x142b6ff80
namespace ns_atexit_sDefaultPlayerAddressDisplayMale {
// src: PC_PDB_2019 0x1429d8d30: sDefaultPlayerAddressDisplayMale. One definition, two functions: its dynamic initializer 0x1429d8d30 and its atexit
// destructor 0x142b6ff80.
SettingT<GameSettingCollection> sDefaultPlayerAddressDisplayMale("sDefaultPlayerAddressDisplayMale", "Sir");
}   // namespace ns_atexit_sDefaultPlayerAddressDisplayMale

// @f4 0x142b6ffc0
namespace ns_atexit_sDefaultPlayerAddressFileFemale {
// src: PC_PDB_2019 0x1429d8d90: sDefaultPlayerAddressFileFemale. One definition, two functions: its dynamic initializer 0x1429d8d90 and its atexit
// destructor 0x142b6ffc0.
SettingT<GameSettingCollection> sDefaultPlayerAddressFileFemale("sDefaultPlayerAddressFileFemale", "Madam");
}   // namespace ns_atexit_sDefaultPlayerAddressFileFemale

// @f4 0x142b70000
namespace ns_atexit_sDefaultPlayerAddressFileMale {
// src: PC_PDB_2019 0x1429d8df0: sDefaultPlayerAddressFileMale. One definition, two functions: its dynamic initializer 0x1429d8df0 and its atexit
// destructor 0x142b70000.
SettingT<GameSettingCollection> sDefaultPlayerAddressFileMale("sDefaultPlayerAddressFileMale", "Sir");
}   // namespace ns_atexit_sDefaultPlayerAddressFileMale

// @f4 0x142b70070
namespace ns_atexit_sTopicInfoFactory {
// Destroys the global ConcreteFormFactory<TESTopicInfo, 79>: clears the factory slot of form type 79 (0x4f), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESTopicInfo;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for TESTopicInfo (form type 79).
extern ConcreteFormFactory<TESTopicInfo, 79> sTopicInfoFactory;

// Destroys the global factory at shutdown.
void atexit_sTopicInfoFactory()
{
    sTopicInfoFactory.ConcreteFormFactory<TESTopicInfo, 79>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sTopicInfoFactory
