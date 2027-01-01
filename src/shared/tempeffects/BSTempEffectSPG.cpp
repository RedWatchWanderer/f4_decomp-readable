// Functions of shared/tempeffects/BSTempEffectSPG in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include "TESForm.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "BSTArray_inst.h"
#include "Setting.h"
#include "MemoryManager.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashTable.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/OwnedObject.h"
#include "shared/OwnerStandIn.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTableEntry.h"
#include "NiPointer.h"
#include "types/BGSShaderParticleGeometryData.h"
#include "types/BSTempEffect.h"
#include "types/NiRTTI.h"
#include "types/BSTempEffectSPG.h"
#include "types/BSGeometry.h"
#include "types/NiCamera.h"
#include "types/BGSLoadGameBuffer.h"
#include "enums/TEMP_EFFECT_TYPE.h"
#include "types/Sky.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"
#include "layout/NiPointer_BSGeometry.h"
#include "BSTScatterTable.h"
#include "BSTHashMap.h"

// @f4 0x140737170  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSTempEffectSPG_lambda_3917b636_operator_call {
struct lambda_3917b636 { int aeNewPriority; };   // the members used here

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, layout::BSResource_Entry_NiNode* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BSTempEffectSPG_lambda_3917b636_operator_call(lambda_3917b636* key, layout::BSResource_RHandleType_Entry_NiNode* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, aHandle->pEntry, key->aeNewPriority);
    }
    return false;
}
}   // namespace ns_BSTempEffectSPG_lambda_3917b636_operator_call

// @f4 0x1407371c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSTempEffectSPG_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSTempEffectSPG_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BSTempEffectSPG_lambda_4b841932_operator_call

// @f4 0x140737210  shared/tempeffects/BSTempEffectSPG.cpp:59
namespace ns_BSTempEffectSPG_ctor {
struct BSTempEffectSPG;

struct BSTempEffectSPG
{
	void** pVtable;
	char pad08[0x28];
	unsigned __int64 pSPGData;
	unsigned __int64 spGeometry;
	unsigned __int64 u40;
	unsigned char bFadeIn;
};

extern void* BSTempEffectSPG_vftable[];
void BSTempEffect_ctor_TESObjectCELL(BSTempEffectSPG*, unsigned int, float);

BSTempEffectSPG* BSTempEffectSPG_ctor(BSTempEffectSPG* apThis)
{
	BSTempEffect_ctor_TESObjectCELL(apThis, 0, 0.0f);
	apThis->pVtable = BSTempEffectSPG_vftable;
	apThis->pSPGData = 0;
	apThis->spGeometry = 0;
	apThis->u40 = 0;
	apThis->bFadeIn = 0;
	return apThis;
}
}   // namespace ns_BSTempEffectSPG_ctor

// @f4 0x140737250  shared/tempeffects/BSTempEffectSPG.cpp:64
namespace ns_BSTempEffectSPG_dtor {
// A reference-counted object: refcount at +0x08, deletion through vtable slot 1.  src: PDB 1.10.155 (name)
struct BSGeometry
{
    virtual void Unknown00();
    virtual void DeleteThis();  // slot 1

    uint32_t m_uiRefCount;  // 0x08
};

extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* puiHash, uint64_t uiKey, uint32_t uiSeed);
extern "C" bool BSTScatterTableKernel_ConditionalRemoveAt_AlwaysMatchFunctor(void* pMap, void* pBuckets, uint32_t uiHash, const uint64_t* puiKey, uint8_t* pRemoved);

// The registration map and its bucket block.  src: reasoned name
extern "C" uint8_t BSTempEffectSPG_AllEffectsMap_at_8[];
extern "C" uint8_t* BSTempEffectSPG_AllEffectsMap_pTable;

// The engine's base object; a destroyed effect chains to its destructor.  src: reasoned name
class _BSTempEffect_dtor
{
public:
    virtual ~_BSTempEffect_dtor();
};

// A timed shader-particle effect.  src: RTTI (class key)
class BSTempEffectSPG : public _BSTempEffect_dtor
{
public:
    virtual ~BSTempEffectSPG() throw();

    uint8_t m_uiUnk008[0x28];
    uint64_t pSPGData;             // 0x30
    BSGeometry* spGeometry;  // 0x38
};

// Removes the effect's key from the map and releases its target.  src: PDB 1.10.155 (name)
BSTempEffectSPG::~BSTempEffectSPG() throw()
{
    uint64_t& ruiKey = pSPGData;

    uint32_t uiHash;
    BSCRC32_GenerateCRC_uint64(&uiHash, ruiKey, 0);

    uint8_t bRemoved;
    BSTScatterTableKernel_ConditionalRemoveAt_AlwaysMatchFunctor(BSTempEffectSPG_AllEffectsMap_at_8, BSTempEffectSPG_AllEffectsMap_pTable, uiHash, &ruiKey, &bRemoved);

    BSGeometry* pTarget = spGeometry;
    if (pTarget != NULL)
    {
        if (_InterlockedDecrement((long*)&pTarget->m_uiRefCount) == 0)
            pTarget->DeleteThis();
    }
}
}   // namespace ns_BSTempEffectSPG_dtor

// @f4 0x1407372d0  shared/tempeffects/BSTempEffectSPG.cpp:70
class BSTempEffectSPG_Detach_Handler
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk03A();
    virtual void Unk03B();
    virtual void Unk03C();    virtual void DetachChild(void* data); // 0x1e8
};

struct BSTempEffectSPG_Detach_Data
{
    uint8_t                unk00[0x28];
    BSTempEffectSPG_Detach_Handler* m_pkParent; // 0x28
};

// Reasoned: passes the data at 0x38 to its handler when both exist.
struct BSTempEffectSPG_Detach_Object
{
    void BSTempEffectSPG_Detach();

    uint8_t             unk00[0x38];
    BSTempEffectSPG_Detach_Data* spGeometry; // 0x38
};

void BSTempEffectSPG_Detach_Object::BSTempEffectSPG_Detach()
{
    BSTempEffectSPG_Detach_Data* d = spGeometry;
    if (d)
    {
        BSTempEffectSPG_Detach_Handler* handler = d->m_pkParent;
        if (handler)
            handler->DetachChild(d);
    }
}

// @f4 0x140737300  shared/tempeffects/BSTempEffectSPG.cpp:79
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_BSTempEffectSPG_Update {
#define BSTARRAYHEAP_SPECIAL_MEMBERS


class Sky
{
public:
    static Sky* GetInstance();
    unsigned char pad000[0x31c];
    float fWindSpeed;
    float fWindAngle;
    unsigned char pad324[0x70];
    unsigned int uiFlags;
};

extern SettingT<GameSettingCollection> fPrecipWindMult;

// Partial layout of the camera source used by the effect.
struct CameraState
{
    unsigned char pad000[0x140];
    NiCamera* pCamera;
};
extern "C" CameraState* Main_spWorldRoot;

class BGSShaderParticleGeometryData : public TESForm
{
public:
    static void UpdateShaderGeometry(BSGeometry* geometry, NiCamera* camera, float timeDelta,
        float particleCount, float alpha, float windSpeed, float windAngle);

    enum ValueIndex { kParticleCount = 10, kAlpha = 11 };
    const SETTING_VALUE& GetValue(ValueIndex index) const
    {
        return static_cast<const SETTING_VALUE*>(Data.QBuffer())[index];
    }
    BSTArray<SETTING_VALUE, BSTArrayHeapAllocator> Data;
};



class BSTempEffectSPG : public BSTempEffect
{
public:
    virtual bool Update(float afTimeDelta);
protected:
    void KeepVisible();
    BGSShaderParticleGeometryData* pSPGData;
    NiPointer<BSGeometry> spGeometry;
    float fTotalFadeTime;
    float fFadeTime;
    bool bFadeIn;
};

// src: PC_PDB_2019 0x140737300
bool BSTempEffectSPG::Update(float afTimeDelta)
{
    // Q14: Carry the update result across the geometry call.
    bool visible = true;
    float alpha = 1.0f;
    if (!(fFadeTime >= fTotalFadeTime))
    {
        fFadeTime += afTimeDelta;
        alpha = fFadeTime / fTotalFadeTime;
        if (!bFadeIn)
            alpha = 1.0f - alpha;
    }

    alpha *= pSPGData->GetValue(BGSShaderParticleGeometryData::kAlpha).f;
    if (alpha > 0.0f)
    {
        KeepVisible();
        float fwindMagnitude = -1.0f;
        float windAngle = -1.0f;
        if ((Sky::GetInstance()->uiFlags & 0x100000) > 0)
        {
            fwindMagnitude = fPrecipWindMult.uValue.f * Sky::GetInstance()->fWindSpeed;
            windAngle = Sky::GetInstance()->fWindAngle;
        }

        BGSShaderParticleGeometryData::UpdateShaderGeometry(spGeometry, Main_spWorldRoot->pCamera,
            afTimeDelta, static_cast<float>(pSPGData->GetValue(BGSShaderParticleGeometryData::kParticleCount).u),
            alpha, fwindMagnitude, windAngle);
    }
    else
        visible = false;
    return visible;
}
}   // namespace ns_BSTempEffectSPG_Update
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x140737620  shared/tempeffects/BSTempEffectSPG.cpp:183
namespace ns_BSTempEffectSPG_FadeOutSPG {
struct BSTempEffectSPG;

void BSCRC32_GenerateCRC_uint64(unsigned int*, unsigned __int64, unsigned int);

struct HashEntry0
{
	unsigned __int64 key;
	BSTempEffectSPG* value;
	HashEntry0* next;
};

struct HashTable0
{
	char pad00[0xc];
	unsigned int capacity;
	char pad10[0x8];
	HashEntry0* sentinel;
	char pad20[0x8];
	HashEntry0* entries;
};

struct HashIter0
{
	HashEntry0* entry;
	bool operator!=(const HashIter0& aOther) const { return entry != aOther.entry; }
	HashEntry0* operator->() const { return entry; }
};

inline HashIter0 Find(HashTable0& aTable, const unsigned __int64& arKey)
{
	unsigned int hash;
	BSCRC32_GenerateCRC_uint64(&hash, arKey, 0);
	HashEntry0* result = 0;
	if (aTable.entries)
	{
		HashEntry0* entry = &aTable.entries[hash & (aTable.capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == arKey)
				{
					result = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != aTable.sentinel);
		}
	}
	HashIter0 it = { result };
	return it;
}

inline bool Get(HashTable0& aTable, const unsigned __int64& arKey, BSTempEffectSPG*& arValue)
{
	HashIter0 it = Find(aTable, arKey);
	HashIter0 end = { 0 };
	const bool found = it != end;
	if (found)
		arValue = it->value;
	return found;
}

struct BSTempEffectSPG
{
	char pad00[0x40];
	float fTotalFadeTime;
	float fFadeTime;
	unsigned char bFadeIn;
};

extern HashTable0 BSTempEffectSPG_AllEffectsMap;

void BSTempEffectSPG_FadeOutSPG(unsigned __int64 apData, float afFadeOutTime)
{
	BSTempEffectSPG* peffect;
	bool r0 = Get(BSTempEffectSPG_AllEffectsMap, apData, peffect);
	if (r0)
	{
	if (peffect)
	{
	peffect->fTotalFadeTime = afFadeOutTime;
	peffect->fFadeTime = 0;
	peffect->bFadeIn = 0;
	}
	}
}
}   // namespace ns_BSTempEffectSPG_FadeOutSPG

// @f4 0x1407376d0  shared/tempeffects/BSTempEffectSPG.cpp:195
extern "C" void BSTempEffect_SaveGame(void* self);
extern "C" void BGSSaveGameBuffer_SaveFormID_TESForm(void* self, void* data, uint32_t count);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);

struct Src {
    uint8_t unk00[0x30];
    void* pSPGData;
    uint8_t unk38[8];
    float fTotalFadeTime;
    float fFadeTime;
    uint8_t bFadeIn;
};

struct Dst {
    uint8_t unk00[8];
    uint8_t* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

extern "C" void BSTempEffectSPG_SaveGame(Src* self, Dst* apSaveGameBuffer)
{
    BSTempEffect_SaveGame(self);
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, self->pSPGData, 0);

    uint32_t idx = apSaveGameBuffer->iBufferPosition + 4;
    float f0 = self->fTotalFadeTime;
    if (idx > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, idx);
    }
    *reinterpret_cast<float*>(apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition) = f0;
    apSaveGameBuffer->iBufferPosition = idx;

    idx += 4;
    float f1 = self->fFadeTime;
    if (idx > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, idx);
    }
    *reinterpret_cast<float*>(apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition) = f1;
    apSaveGameBuffer->iBufferPosition = idx;

    uint8_t b = self->bFadeIn;
    idx += 1;
    if (idx > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, idx);
    }
    *(apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition) = b;
    apSaveGameBuffer->iBufferPosition = idx;
}

// @f4 0x140737790  shared/tempeffects/BSTempEffectSPG.cpp:207
namespace ns_BSTempEffectSPG_LoadGame {

struct Reader;

void BSTempEffect_LoadGame();
void BGSLoadGameBuffer_LoadDataEndian(Reader* reader, void* destination, uint32_t size, uint32_t align);
void BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* value);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

inline TESForm* ReadForm(Reader* reader)
{
    uint32_t formID = 0;
    BGSLoadGameBuffer_LoadFormID(reader, &formID);
    return TESForm_GetFormByNumericID(formID);
}

struct BSTempEffectSPG
{
    uint8_t unk00[0x30];
    BGSShaderParticleGeometryData* pSPGData;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t fTotalFadeTime;
    uint32_t fFadeTime;
    uint8_t bFadeIn;
};

void BSTempEffectSPG_LoadGame(BSTempEffectSPG* output, Reader* apLoadGameBuffer)
{
    BSTempEffect_LoadGame();
    output->pSPGData = dynamic_cast<BGSShaderParticleGeometryData*>(ReadForm(apLoadGameBuffer));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &output->fTotalFadeTime, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &output->fFadeTime, 4, 4);
    return BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &output->bFadeIn, 1, 1);
}
}   // namespace ns_BSTempEffectSPG_LoadGame

// @f4 0x140737840  shared/tempeffects/BSTempEffectSPG.cpp:219
namespace ns_BSTempEffectSPG_FinishLoadGame {
struct BSTScatterTableDefaultKVStorage {};
template <class Key, class Value, class Storage> struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};
template <class Entry> struct BSTScatterTableHeapAllocator {};
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}




// src: PC_PDB_2019
class Sky
{
public:
    static Sky* GetInstance();

    uint8_t pad000[0x31c];
    float fWindSpeed;           // 31c
    float fWindAngle;           // 320
};

extern float fPrecipWindMult_uValue_str;     // wind speed scale for the particle geometry (500.0)

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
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
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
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

    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor);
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
};

class BSTempEffectSPG;

typedef BSTScatterTableTraits<BGSShaderParticleGeometryData*, BSTempEffectSPG*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BGSShaderParticleGeometryData*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSShaderParticleGeometryData*,
                                                                                BSTempEffectSPG*,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    SPGEffectTraits;

extern BSTScatterTable<SPGEffectTraits> BSTempEffectSPG_AllEffectsMap_at_8;     // geometry data -> its temp effect map (static)


// src: PC_PDB_2019
class BSTempEffectSPG : public BSTempEffect
{
public:
    virtual void FinishLoadGame(BGSLoadGameBuffer* apBuffer);

    BGSShaderParticleGeometryData* pSPGData;    // 30
    NiPointer<BSGeometry> spGeometry;           // 38
    float fTotalFadeTime;                       // 40
    float fFadeTime;                            // 44
    bool bFadeIn;                               // 48
};

// src: PC_PDB_2019 0x140737840
void BSTempEffectSPG::FinishLoadGame(BGSLoadGameBuffer*)
{
    BSTempEffectSPG_AllEffectsMap_at_8.SetAt(pSPGData, this);
    if (pSPGData && !spGeometry) {
        const float fWindAngle = Sky::GetInstance()->fWindAngle;
        pSPGData->CreateShaderGeometry(Sky::GetInstance()->fWindSpeed * fPrecipWindMult_uValue_str, fWindAngle, spGeometry);
    }
}
}   // namespace ns_BSTempEffectSPG_FinishLoadGame

// @f4 0x140737940  shared/tempeffects/BSTempEffectSPG.cpp:144
namespace ns_BSTempEffectSPG_CreateGeometry {
struct BSTempEffectSPG   // the members used here
{
    char pad00[0x30];
    BGSShaderParticleGeometryData* pSPGData;   // 0x30
    layout::NiPointer_BSGeometry spGeometry;   // 0x38
};

Sky* Sky_GetInstance();
uint64_t BGSShaderParticleGeometryData_CreateShaderGeometry(BGSShaderParticleGeometryData*, float, float, uint64_t);

extern float fPrecipWindMult_uValue_str;

void BSTempEffectSPG_CreateGeometry(BSTempEffectSPG* self)
{
    BGSShaderParticleGeometryData* value1 = self->pSPGData;
    if (value1 == 0) {
        return;
    }
    BSGeometry* value2 = self->spGeometry.m_pObject;
    if (value2 != 0) {
        return;
    }
    Sky* callResult1 = Sky_GetInstance();
    const float windAngle = callResult1->fWindAngle;
    Sky* callResult2 = Sky_GetInstance();
    const float precipWindMult = fPrecipWindMult_uValue_str;
    BGSShaderParticleGeometryData* spgData = self->pSPGData;
    const float windSpeed = callResult2->fWindSpeed;
    BGSShaderParticleGeometryData_CreateShaderGeometry(spgData, (precipWindMult * windSpeed), windAngle, reinterpret_cast<uint64_t>(&self->spGeometry));
}
}   // namespace ns_BSTempEffectSPG_CreateGeometry

// @f4 0x1407379b0  shared/tempeffects/BSTempEffectSPG.cpp:132
namespace ns_BSTempEffectSPG_KeepVisible {
class NiNode;

struct NiUpdateData
{
    NiUpdateData()
        : fTime(0.0f)
        , uiFlags08(0)
        , uiFlags0C(0)
        , uiFlags10(0)
        , uiFlags14(0)
        , uiFlags18(0)
    {
    }

    float fTime;
    uint32_t uiUnk04;
    uint32_t uiFlags08;
    uint32_t uiFlags0C;
    uint32_t uiFlags10;
    uint32_t uiFlags14;
    uint32_t uiFlags18;
};

void ProcessForwardableRequest(void* apObject, void* apData);

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);

    void Update(NiUpdateData& arData)
    {
        ProcessForwardableRequest(this, &arData);
    }

    uint64_t unk08, m_kName, m_spControllers, pExtra;
    NiNode* pkParent;
    uint64_t unk30, unk38, unk40, unk48, unk50, unk58;
    NiPoint3 m_kLocal_m_Translate;
};

class NiNode : public NiAVObject
{
public:
    NiAVObject* GetAt(uint32_t auiIndex) const
    {
        if (static_cast<uint16_t>(auiIndex) < m_kChildren_m_usSize)
            return m_kChildren_m_pBase[auiIndex];
        return nullptr;
    }

    uint64_t unk6C_0, unk6C_1, unk6C_2, unk6C_3, unk6C_4, unk6C_5, unk6C_6, unk6C_7;
    uint64_t unk6C_8, unk6C_9, unk6C_10, unk6C_11, unk6C_12, unk6C_13, unk6C_14, unk6C_15;
    uint64_t unk6C_16, unk6C_17, m_spCollisionObject, m_uFlags, uiUserData, unk6C_21;
    uint32_t unk124;
    NiAVObject** m_kChildren_m_pBase;
    uint16_t m_kChildren_m_usMaxSize;
    uint16_t m_kChildren_m_usSize;
};

class TESObjectCELL
{
public:
    NiNode* Get3D() const;

    NiAVObject* GetChildNode(uint32_t auiIndex) const
    {
        NiNode* pNode = Get3D();
        return pNode ? pNode->GetAt(auiIndex) : nullptr;
    }
};

struct TES
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0;
    TESObjectCELL* pInteriorCell;
};

struct Main
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    NiAVObject* pWorldCamera;
};

extern TES* pPlayer;
extern Main* Main_spWorldRoot;

class BSGeometry : public NiAVObject
{
};




class BSTempEffectSPG : public BSTempEffect
{
protected:
    void KeepVisible();

    BGSShaderParticleGeometryData* pSPGData;
    NiPointer<BSGeometry> spGeometry;
    float fTotalFadeTime;
    float fFadeTime;
    bool bFadeIn;
};

// Reattaches the particle geometry to the active cell node if needed, moves it to the camera position, and updates it.
// src: PC_PDB_2019 0x1407379b0
void BSTempEffectSPG::KeepVisible()
{
    NiAVObject* pChild = pPlayer->pInteriorCell->GetChildNode(4);
    if (pChild != spGeometry->pkParent)
    {
        pChild->AttachChild(spGeometry, true);
    }

    BSGeometry* pGeom = spGeometry;
    pGeom->m_kLocal_m_Translate = Main_spWorldRoot->pWorldCamera->m_kLocal_m_Translate;
    NiUpdateData updatedata;
    pGeom->Update(updatedata);
}
}   // namespace ns_BSTempEffectSPG_KeepVisible

// @f4 0x140737a80  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSTempEffectSPG_lambda_100d128d_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, layout::BSResource_Entry_BSAnimationDBData* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BSTempEffectSPG_lambda_100d128d_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_BSTempEffectSPG_lambda_100d128d_operator_call

// @f4 0x140737b00  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSTempEffectSPG_lambda_6084ec76_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, layout::BSResource_Entry_CpuBuffer* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BSTempEffectSPG_lambda_6084ec76_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_BSTempEffectSPG_lambda_6084ec76_operator_call

// @f4 0x140737bd0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSTempEffectSPG_lambda_3481f373_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSTempEffectSPG_lambda_3481f373_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BSTempEffectSPG_lambda_3481f373_operator_call

// @f4 0x140737c20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSTempEffectSPG_lambda_3481f373_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSTempEffectSPG_lambda_3481f373_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BSTempEffectSPG_lambda_3481f373_helper_func_cdecl

// @f4 0x140737ca0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSTempEffectSPG_lambda_0b6d3ac0_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BSTempEffectSPG_lambda_0b6d3ac0_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BSTempEffectSPG_lambda_0b6d3ac0_operator_call

// @f4 0x140737cc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSTempEffectSPG_lambda_0b6d3ac0_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BSTempEffectSPG_lambda_0b6d3ac0_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BSTempEffectSPG_lambda_0b6d3ac0_helper_func_cdecl

// @f4 0x140737cf0  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_BGSShaderParticleGeometryData_BSTempEffectSPG: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_BGSShaderParticleGeometryData_BSTempEffectSPG(uint64_t* aData, uint32_t aInitialValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aData, aInitialValue);
    return hash;
}

// @f4 0x140737d10  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_BGSShaderParticleGeometryData_BSIntToType {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_BGSShaderParticleGeometryData_BSIntToType(Key** aData, int aInitialValue, Context* context)
{
    Handle uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC.value;
}
}   // namespace ns_BSCRC32_CRC_BGSShaderParticleGeometryData_BSIntToType

// @f4 0x140737d30  bscore/BSTScatterTable.h:606
template bool BSTDefaultScatterTable<BGSShaderParticleGeometryData*, BSTempEffectSPG*>::TableKernel::ConditionalRemoveAt(BSTDefaultScatterTable<BGSShaderParticleGeometryData*, BSTempEffectSPG*>::TableEntry*, unsigned int, BGSShaderParticleGeometryData* const&, BSTDefaultScatterTable<BGSShaderParticleGeometryData*, BSTempEffectSPG*>::TableKernel::AlwaysMatchFunctor&);

// @f4 0x140737e00  bscore/BSTScatterTable.h:342
template bool BSTDefaultScatterTable<BGSShaderParticleGeometryData*, BSTempEffectSPG*>::TableKernel::GetAt(const BSTDefaultScatterTable<BGSShaderParticleGeometryData*, BSTempEffectSPG*>::TableEntry*, unsigned int, BGSShaderParticleGeometryData* const&, BSTempEffectSPG*&) const;

// @f4 0x140737e70  bscore/BSTScatterTable.h:962
template void BSTDefaultScatterTable<BGSShaderParticleGeometryData*, BSTempEffectSPG*>::TableBase::KillTable(void (&)(BGSShaderParticleGeometryData* const&, BSTempEffectSPG* const&), bool);

// @f4 0x140737f30  game/savegame/buffers/BGSLoadGameBuffer.h:123
namespace ns_BGSLoadGameBuffer_LoadFormID_BGSShaderParticleGeometryData {
// src: RTTI
class BGSShaderParticleGeometryData : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a BGSShaderParticleGeometryData; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_BGSShaderParticleGeometryData(Reader* reader, BGSShaderParticleGeometryData** arpForm)
{
    uint32_t iformID = 0;
    bool bresult = BGSLoadGameBuffer_LoadFormID(reader, &iformID);
    *arpForm = dynamic_cast<BGSShaderParticleGeometryData*>(TESForm_GetFormByNumericID(iformID));
    return bresult;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_BGSShaderParticleGeometryData

// @f4 0x140737f90  bscore/BSTScatterTable.h:438
template bool BSTDefaultScatterTable<BGSShaderParticleGeometryData*, BSTempEffectSPG*>::TableKernel::SetAt(BSTDefaultScatterTable<BGSShaderParticleGeometryData*, BSTempEffectSPG*>::TableEntry*, unsigned int, BGSShaderParticleGeometryData* const&, BSTempEffectSPG* const&, BSTDefaultScatterTable<BGSShaderParticleGeometryData*, BSTempEffectSPG*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x140738100  bscore/BSTScatterTable.h:1058
template bool BSTDefaultScatterTable<BGSShaderParticleGeometryData*, BSTempEffectSPG*>::TableBase::SetAtImpl(BGSShaderParticleGeometryData* const&, BSTempEffectSPG* const&, BSTDefaultScatterTable<BGSShaderParticleGeometryData*, BSTempEffectSPG*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x1407382b0  shared/tempeffects/BSTempEffect.h:89
namespace ns_ConcreteTempEffectFactory_BSTempEffectSPG_6_ctor {
uint64_t ITempEffectFactory_RegisterFactory(uint8_t, uint64_t);

extern unsigned char ConcreteTempEffectFactory_BSTempEffectSPG_6_vftable[];

uint64_t ConcreteTempEffectFactory_BSTempEffectSPG_6_ctor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(ConcreteTempEffectFactory_BSTempEffectSPG_6_vftable);
    ITempEffectFactory_RegisterFactory(6, self);
    return self;
}
}   // namespace ns_ConcreteTempEffectFactory_BSTempEffectSPG_6_ctor

// @f4 0x140738320  bscore/BSTScatterTable.h:1024
template BSTDefaultScatterTable<BGSShaderParticleGeometryData*, BSTempEffectSPG*>::TableBase::~BSTScatterTableBase();

// @f4 0x140738420  shared/tempeffects/BSTempEffect.h:96
namespace ns_ConcreteTempEffectFactory_BSTempEffectSPG_6_dtor {
uint64_t ITempEffectFactory_UnregisterFactory(uint8_t);

extern unsigned char ConcreteTempEffectFactory_BSTempEffectSPG_6_vftable[];
extern unsigned char ITempEffectFactory_vftable[];

uint64_t ConcreteTempEffectFactory_BSTempEffectSPG_6_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(ConcreteTempEffectFactory_BSTempEffectSPG_6_vftable);
    ITempEffectFactory_UnregisterFactory(6);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(ITempEffectFactory_vftable);
    return reinterpret_cast<uintptr_t>(ITempEffectFactory_vftable);
}
}   // namespace ns_ConcreteTempEffectFactory_BSTempEffectSPG_6_dtor

// @f4 0x140738470
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSShaderParticleGeometryData {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSShaderParticleGeometryData(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSShaderParticleGeometryData

// @f4 0x1407384c0
namespace ns_ConcreteTempEffectFactory_BSTempEffectSPG_6_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char ITempEffectFactory_vftable[];
extern unsigned char ConcreteTempEffectFactory_BSTempEffectSPG_6_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* ITempEffectFactory_UnregisterFactory(unsigned char, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* ConcreteTempEffectFactory_BSTempEffectSPG_6_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = ConcreteTempEffectFactory_BSTempEffectSPG_6_vftable;
    ITempEffectFactory_UnregisterFactory(6, apArg2);
    apArg1->m0 = ITempEffectFactory_vftable;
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
}   // namespace ns_ConcreteTempEffectFactory_BSTempEffectSPG_6_scalar_deleting_dtor

// @f4 0x140738530
namespace ns_BSTempEffectSPG_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTempEffectSPG_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTempEffectSPG_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTempEffectSPG_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTempEffectSPG_scalar_deleting_dtor

// @f4 0x140738590  bscore/BSTScatterTable.h:1665
template BSTScatterTableEntry<BGSShaderParticleGeometryData*, BSTempEffectSPG*, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSShaderParticleGeometryData*, BSTempEffectSPG*, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x140738600  shared/tempeffects/BSTempEffect.h:104
namespace ns_ConcreteTempEffectFactory_BSTempEffectSPG_6_Create {
struct Result1;

struct Result1
{
	void** pVtable;
	char pad08[0x28];
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned char u48;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* BSTempEffectSPG_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void BSTempEffect_ctor_TESObjectCELL(Result1*, unsigned int, float);

Result1* ConcreteTempEffectFactory_BSTempEffectSPG_6_Create()
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x50, 0, false));
	if (r1)
	{
	BSTempEffect_ctor_TESObjectCELL(r1, 0, 0.0f);
	r1->pVtable = BSTempEffectSPG_vftable;
	r1->u30 = 0;
	r1->u38 = 0;
	r1->u40 = 0;
	r1->u48 = 0;
	return r1;
	}
	return r1;
}
}   // namespace ns_ConcreteTempEffectFactory_BSTempEffectSPG_6_Create

// @f4 0x140738680  bscore/BSTScatterTable.h:1666
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSShaderParticleGeometryData*, BSTempEffectSPG*, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BGSShaderParticleGeometryData*, BSTempEffectSPG*, BSTScatterTableDefaultKVStorage>*) const;

// @f4 0x1407386e0  bscore/BSTScatterTable.h:301
template const BSTDefaultScatterTable<BGSShaderParticleGeometryData*, BSTempEffectSPG*>::TableEntry* BSTDefaultScatterTable<BGSShaderParticleGeometryData*, BSTempEffectSPG*>::TableKernel::GetAt(const BSTDefaultScatterTable<BGSShaderParticleGeometryData*, BSTempEffectSPG*>::TableEntry*, unsigned int, BGSShaderParticleGeometryData* const&) const;

// @f4 0x140738740  bscore/BSTScatterTable.h:1133
template bool BSTDefaultScatterTable<BGSShaderParticleGeometryData*, BSTempEffectSPG*>::TableBase::GetAtImpl(BGSShaderParticleGeometryData* const&, BSTempEffectSPG*&) const;

// @f4 0x1407387e0  bscore/BSTScatterTable.h:236
template BSTDefaultScatterTable<BGSShaderParticleGeometryData*, BSTempEffectSPG*>::TableEntry* BSTDefaultScatterTable<BGSShaderParticleGeometryData*, BSTempEffectSPG*>::TableKernel::GetNewEntry(BSTDefaultScatterTable<BGSShaderParticleGeometryData*, BSTempEffectSPG*>::TableEntry*);

// @f4 0x140738840  shared/tempeffects/BSTempEffectSPG.h:47
extern const NiRTTI BSTempEffectSPG_ms_RTTI;


// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSTempEffectSPG::GetRTTI() const
{
    return &BSTempEffectSPG_ms_RTTI;
}

// @f4 0x140738850  shared/tempeffects/BSTempEffectSPG.h:53
namespace ns_BSTempEffectSPG_GetType {
// src: RTTI .?AVBSTempEffectSPG@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BSTempEffectSPG {
public:
    virtual uint32_t GetType();  // vtable slot 47
};

// Returns the constant 6 for this class.
uint32_t BSTempEffectSPG::GetType()
{
    return TEMP_EFFECT_SPG;
}
}   // namespace ns_BSTempEffectSPG_GetType

// @f4 0x140738860  bscore/BSTScatterTable.h:1634
template unsigned int BSTScatterTableDefaultHashPolicy<BGSShaderParticleGeometryData*>::Hash(BGSShaderParticleGeometryData* const&) const;

// @f4 0x1407388f0  bscore/BSTScatterTable.h:148
template void BSTDefaultScatterTable<BGSShaderParticleGeometryData*, BSTempEffectSPG*>::TableKernel::NoOpFunctor(BGSShaderParticleGeometryData* const&, BSTempEffectSPG* const&);

// @f4 0x140738900  bscore/BSTScatterTable.h:1615
template BGSShaderParticleGeometryData* const& BSTScatterTableDefaultKVStorage<BGSShaderParticleGeometryData*, BSTempEffectSPG*>::QKey() const;

// @f4 0x140738910  bscore/BSTScatterTable.h:77
template BGSShaderParticleGeometryData* const& BSTScatterTableEntry<BGSShaderParticleGeometryData*, BSTempEffectSPG*, BSTScatterTableDefaultKVStorage>::QKey() const;

// @f4 0x140738920  bscore/BSTScatterTable.h:163
template BSTDefaultScatterTable<BGSShaderParticleGeometryData*, BSTempEffectSPG*>::TableEntry* BSTDefaultScatterTable<BGSShaderParticleGeometryData*, BSTempEffectSPG*>::TableKernel::QTerminatorAddr();

// @f4 0x140738930  bscore/BSTScatterTable.h:1616
template BSTempEffectSPG* const& BSTScatterTableDefaultKVStorage<BGSShaderParticleGeometryData*, BSTempEffectSPG*>::QValue() const;

// @f4 0x140738940  bscore/BSTScatterTable.h:78
template BSTempEffectSPG* const& BSTScatterTableEntry<BGSShaderParticleGeometryData*, BSTempEffectSPG*, BSTScatterTableDefaultKVStorage>::QValue() const;

// @f4 0x140738950  bscore/BSTScatterTable.h:916
template void BSTDefaultScatterTable<BGSShaderParticleGeometryData*, BSTempEffectSPG*>::TableBase::Rehash();

// @f4 0x140738a60  bscore/bsthashmap.h:238
template bool BSTHashMap<BGSShaderParticleGeometryData*, BSTempEffectSPG*>::MapBase::Remove(BGSShaderParticleGeometryData* const&);

// @f4 0x140738ab0  bscore/BSTScatterTable.h:691
template bool BSTDefaultScatterTable<BGSShaderParticleGeometryData*, BSTempEffectSPG*>::TableKernel::Remove(BSTDefaultScatterTable<BGSShaderParticleGeometryData*, BSTempEffectSPG*>::TableEntry*, unsigned int, BGSShaderParticleGeometryData* const&);

// @f4 0x140738ad0  bscore/BSTScatterTable.h:1159
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSShaderParticleGeometryData(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);
template bool BSTDefaultScatterTable<BGSShaderParticleGeometryData*, BSTempEffectSPG*>::TableBase::RemoveImpl(BGSShaderParticleGeometryData* const&);

// @f4 0x140738b30  bscore/BSTScatterTable.h:370
template bool BSTDefaultScatterTable<BGSShaderParticleGeometryData*, BSTempEffectSPG*>::TableKernel::SetAt(BSTDefaultScatterTable<BGSShaderParticleGeometryData*, BSTempEffectSPG*>::TableEntry*, unsigned int, BSTDefaultScatterTable<BGSShaderParticleGeometryData*, BSTempEffectSPG*>::TableEntry*);

// @f4 0x140738c80  bscore/BSTScatterTable.h:1077
template bool BSTDefaultScatterTable<BGSShaderParticleGeometryData*, BSTempEffectSPG*>::TableBase::SetAtImpl(BGSShaderParticleGeometryData* const&, BSTempEffectSPG* const&);

// @f4 0x142a640a0  shared/tempeffects/BSTempEffectSPG.cpp:40
namespace ns_init_BSTempEffectSPG_AllEffectsMap {
void atexit_BSTempEffectSPG_AllEffectsMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSTempEffectSPG_AllEffectsMap()
{
    atexit_atonexit(atexit_BSTempEffectSPG_AllEffectsMap);
}
}   // namespace ns_init_BSTempEffectSPG_AllEffectsMap

// @f4 0x142a640b0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSTempEffectSPG {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSTempEffectSPG();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSTempEffectSPG() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSTempEffectSPG);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSTempEffectSPG

// @f4 0x142a640e0  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BSTempEffectSPG()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a640f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSTempEffectSPG {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSTempEffectSPG();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSTempEffectSPG()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSTempEffectSPG);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSTempEffectSPG

// @f4 0x142a64100  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSTempEffectSPG {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSTempEffectSPG();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSTempEffectSPG()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSTempEffectSPG);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSTempEffectSPG

// @f4 0x142a64110  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSTempEffectSPG {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSTempEffectSPG();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSTempEffectSPG()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSTempEffectSPG);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSTempEffectSPG

// @f4 0x142a64120  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSTempEffectSPG();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSTempEffectSPG()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSTempEffectSPG);
}

// @f4 0x142a64130  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSTempEffectSPG {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSTempEffectSPG();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSTempEffectSPG()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSTempEffectSPG);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSTempEffectSPG

// @f4 0x142a64140  shared/tempeffects/BSTempEffectSPG.cpp:43
namespace ns_init_BSTempEffectSPG_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSTempEffectSPG_ms_RTTI;
extern TypeInfo BSTempEffect_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSTempEffectSPG type by name.  src: STRING "BSTempEffectSPG"
void init_BSTempEffectSPG_ms_RTTI()
{
    NiRTTI_ctor(&BSTempEffectSPG_ms_RTTI, "BSTempEffectSPG", &BSTempEffect_ms_RTTI);
}
}   // namespace ns_init_BSTempEffectSPG_ms_RTTI

// @f4 0x142a64160  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BSTempEffectSPG {
extern float DEG_1_BSTempEffectSPG;
extern float DEG_15_BSTempEffectSPG;

// Derives one global setting from another at startup.
void init_DEG_15_BSTempEffectSPG()
{
    DEG_15_BSTempEffectSPG = DEG_1_BSTempEffectSPG * 15.0f;
}
}   // namespace ns_init_DEG_15_BSTempEffectSPG

// @f4 0x142a64180  bscore/bscoremath.h:44
extern float DEG_TO_RAD_BSTempEffectSPG;
extern float DEG_1_BSTempEffectSPG;

void init_DEG_1_BSTempEffectSPG()
{
    DEG_1_BSTempEffectSPG = DEG_TO_RAD_BSTempEffectSPG;
}

// @f4 0x142a641a0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BSTempEffectSPG[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BSTempEffectSPG()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BSTempEffectSPG, 0);
}

// @f4 0x142a641b0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BSTempEffectSPG {
extern float fHk2BSScaleSC_BSTempEffectSPG;
extern float fBS2HkScaleSC_BSTempEffectSPG;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BSTempEffectSPG()
{
    fBS2HkScaleSC_BSTempEffectSPG = 1.0f / fHk2BSScaleSC_BSTempEffectSPG;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BSTempEffectSPG

// @f4 0x142a641d0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BSTempEffectSPG {
extern float DEG_15_BSTempEffectSPG;
extern float fMaxAngleToConsiderForwardC_BSTempEffectSPG;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BSTempEffectSPG()
{
    fMaxAngleToConsiderForwardC_BSTempEffectSPG = DEG_15_BSTempEffectSPG;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BSTempEffectSPG

// @f4 0x142a641f0  bspathfinding/MovementDefines.h:205
extern float DEG_1_BSTempEffectSPG;
extern float fSmallAngleS_BSTempEffectSPG;

void init_Movement_Constants_fSmallAngleS_BSTempEffectSPG()
{
    fSmallAngleS_BSTempEffectSPG = DEG_1_BSTempEffectSPG;
}

// @f4 0x142a64210  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSTempEffectSPG {
extern float DEG_1_BSTempEffectSPG;
extern float fSmallAngleSpeedS_BSTempEffectSPG;

void init_Movement_Constants_fSmallAngleSpeedS_BSTempEffectSPG()
{
    fSmallAngleSpeedS_BSTempEffectSPG = DEG_1_BSTempEffectSPG;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSTempEffectSPG

// @f4 0x142a64230  shared/tempeffects/BSTempEffectSPG.cpp:48
namespace ns_init_sSPGTempEffectFactory {
extern unsigned char sSPGTempEffectFactory[];
void ITempEffectFactory_RegisterFactory(unsigned char, void*);
void atexit_atonexit(void (*)());
void atexit_sSPGTempEffectFactory();

void init_sSPGTempEffectFactory()
{
    ITempEffectFactory_RegisterFactory(6, sSPGTempEffectFactory);
    atexit_atonexit(atexit_sSPGTempEffectFactory);
}
}   // namespace ns_init_sSPGTempEffectFactory

// @f4 0x142a64260  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BSTempEffectSPG {
extern float fBS2HkScaleSC_BSTempEffectSPG;
extern float vBS2HkScaleSC_BSTempEffectSPG;
extern float vBS2HkScaleSC_m128_f32_1_BSTempEffectSPG;
extern float vBS2HkScaleSC_m128_f32_2_BSTempEffectSPG;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_BSTempEffectSPG()
{
    vBS2HkScaleSC_BSTempEffectSPG = fBS2HkScaleSC_BSTempEffectSPG;
    vBS2HkScaleSC_m128_f32_1_BSTempEffectSPG = fBS2HkScaleSC_BSTempEffectSPG;
    vBS2HkScaleSC_m128_f32_2_BSTempEffectSPG = fBS2HkScaleSC_BSTempEffectSPG;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BSTempEffectSPG

// @f4 0x142a64290  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_BSTempEffectSPG;
extern float vHk2BSScaleSC_BSTempEffectSPG;
extern float vHk2BSScaleSC_m128_f32_1_BSTempEffectSPG;
extern float vHk2BSScaleSC_m128_f32_2_BSTempEffectSPG;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_BSTempEffectSPG()
{
    vHk2BSScaleSC_BSTempEffectSPG = fHk2BSScaleSC_BSTempEffectSPG;
    vHk2BSScaleSC_m128_f32_1_BSTempEffectSPG = fHk2BSScaleSC_BSTempEffectSPG;
    vHk2BSScaleSC_m128_f32_2_BSTempEffectSPG = fHk2BSScaleSC_BSTempEffectSPG;
}

// @f4 0x142bbd4f0
namespace ns_atexit_BSTempEffectSPG_AllEffectsMap {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSTempEffectSPG::AllEffectsMap'

extern char BSTempEffectSPG_AllEffectsMap_at_8;
void BSTScatterTableBase_dtor_BGSShaderParticleGeometryData(void *object);

void atexit_BSTempEffectSPG_AllEffectsMap() { BSTScatterTableBase_dtor_BGSShaderParticleGeometryData(&BSTempEffectSPG_AllEffectsMap_at_8); }
}   // namespace ns_atexit_BSTempEffectSPG_AllEffectsMap

// @f4 0x142bbd500
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// Original: dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries'. src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142bbd560
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSTempEffectSPG {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::Entr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSTempEffectSPG()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSTempEffectSPG

// @f4 0x142bbd570
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSTempEffectSPG()
{
}

// @f4 0x142bbd580
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSTempEffectSPG {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BS...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSTempEffectSPG()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSTempEffectSPG

// @f4 0x142bbd590
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSTempEffectSPG {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVis...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSTempEffectSPG()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSTempEffectSPG

// @f4 0x142bbd5a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSTempEffectSPG {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSMo...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSTempEffectSPG()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSTempEffectSPG

// @f4 0x142bbd5b0
extern unsigned char ITempEffectFactory_vftable[];
extern unsigned char ConcreteTempEffectFactory_BSTempEffectSPG_6_vftable[];
extern void* sSPGTempEffectFactory;
void ITempEffectFactory_UnregisterFactory(unsigned char);

void atexit_sSPGTempEffectFactory()
{
    sSPGTempEffectFactory = ConcreteTempEffectFactory_BSTempEffectSPG_6_vftable;
    ITempEffectFactory_UnregisterFactory(6);
    sSPGTempEffectFactory = ITempEffectFactory_vftable;
}
