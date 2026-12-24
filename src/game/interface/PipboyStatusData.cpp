// Functions of game/interface/PipboyStatusData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include <type_traits>
#include <stdint.h>
#include <intrin.h>

// @f4 0x140c442d0
namespace ns_PipboyStatusData_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool PipboyStatusData_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_PipboyStatusData_lambda_3917b636_operator_call

// @f4 0x140c44320
namespace ns_PipboyStatusData_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyStatusData_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_PipboyStatusData_lambda_4b841932_operator_call

// @f4 0x140c449c0
namespace ns_PipboyStatusData_Populate {
// src: RTTI (PipboyStatusData, virtual function slot 1). Registers the status
// data's event sinks, then refreshes the status object's boolean members.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);

struct BSFixedString
{
    void* data;
};

// member names
extern BSFixedString PipboyStatusData_IsDataUnavailableKeySC;
extern BSFixedString PipboyStatusData_IsLoadingKeySC;
extern BSFixedString PipboyStatusData_IsPlayerDeadKeySC;
extern BSFixedString PipboyStatusData_IsPlayerInDialogueKeySC;
extern BSFixedString PipboyStatusData_IsPipboyNotEquippedKeySC;
extern BSFixedString PipboyStatusData_IsInAnimationKeySC;
extern BSFixedString PipboyStatusData_IsInVatsKeySC;
extern BSFixedString PipboyStatusData_IsInAutoVanityKeySC;
extern BSFixedString PipboyStatusData_IsPlayerMovementLockedSC;
extern BSFixedString PipboyStatusData_IsPlayerPipboyLockedSC;
extern BSFixedString PipboyStatusData_MinigameFormIdArrayKeySC;

class PipboyValue
{
public:
    virtual ~PipboyValue();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void NotifyChanged();

    uint64_t unk08;
    uint64_t unk10;
};

class PipboyBoolValue : public PipboyValue
{
public:
    void Set(bool v)
    {
        if (value != v) {
            value = v;
            NotifyChanged();
        }
    }

    bool value;                  // +0x18
};

struct MemberEntry
{
    void*            key;
    PipboyBoolValue* value;
    MemberEntry*     next;
};

struct MemberMap
{
    uint64_t     unk00;
    uint32_t     unk08;
    uint32_t     capacity;       // +0x0c
    uint32_t     freeCount;
    uint32_t     freeIndex;
    MemberEntry* sentinel;       // +0x18
    uint64_t     unk20;
    MemberEntry* entries;        // +0x28

    MemberEntry* FindEntry(uint32_t hash, void* key)
    {
        MemberEntry* found = 0;
        if (entries) {
            MemberEntry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) {
                        found = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return found;
    }

    PipboyBoolValue* Find(const BSFixedString& key)
    {
        PipboyBoolValue* result = 0;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key.data, 0);
        MemberEntry* e = FindEntry(hash, key.data);
        if (e)
            result = e->value;
        return result;
    }
};

class PipboyObject
{
public:
    uint64_t  unk00;
    uint64_t  unk08;
    uint64_t  unk10;
    MemberMap members;           // +0x18
};

class PipboyArray;

class PlayerCharacter
{
public:
    virtual void Slot000();
    virtual void Slot001();
    virtual void Slot002();
    virtual void Slot003();
    virtual void Slot004();
    virtual void Slot005();
    virtual void Slot006();
    virtual void Slot007();
    virtual void Slot008();
    virtual void Slot009();
    virtual void Slot010();
    virtual void Slot011();
    virtual void Slot012();
    virtual void Slot013();
    virtual void Slot014();
    virtual void Slot015();
    virtual void Slot016();
    virtual void Slot017();
    virtual void Slot018();
    virtual void Slot019();
    virtual void Slot020();
    virtual void Slot021();
    virtual void Slot022();
    virtual void Slot023();
    virtual void Slot024();
    virtual void Slot025();
    virtual void Slot026();
    virtual void Slot027();
    virtual void Slot028();
    virtual void Slot029();
    virtual void Slot030();
    virtual void Slot031();
    virtual void Slot032();
    virtual void Slot033();
    virtual void Slot034();
    virtual void Slot035();
    virtual void Slot036();
    virtual void Slot037();
    virtual void Slot038();
    virtual void Slot039();
    virtual void Slot040();
    virtual void Slot041();
    virtual void Slot042();
    virtual void Slot043();
    virtual void Slot044();
    virtual void Slot045();
    virtual void Slot046();
    virtual void Slot047();
    virtual void Slot048();
    virtual void Slot049();
    virtual void Slot050();
    virtual void Slot051();
    virtual void Slot052();
    virtual void Slot053();
    virtual void Slot054();
    virtual void Slot055();
    virtual void Slot056();
    virtual void Slot057();
    virtual void Slot058();
    virtual void Slot059();
    virtual void Slot060();
    virtual void Slot061();
    virtual void Slot062();
    virtual void Slot063();
    virtual void Slot064();
    virtual void Slot065();
    virtual void Slot066();
    virtual void Slot067();
    virtual void Slot068();
    virtual void Slot069();
    virtual void Slot070();
    virtual void Slot071();
    virtual void Slot072();
    virtual void Slot073();
    virtual void Slot074();
    virtual void Slot075();
    virtual void Slot076();
    virtual void Slot077();
    virtual void Slot078();
    virtual void Slot079();
    virtual void Slot080();
    virtual void Slot081();
    virtual void Slot082();
    virtual void Slot083();
    virtual void Slot084();
    virtual void Slot085();
    virtual void Slot086();
    virtual void Slot087();
    virtual void Slot088();
    virtual void Slot089();
    virtual void Slot090();
    virtual void Slot091();
    virtual void Slot092();
    virtual void Slot093();
    virtual void Slot094();
    virtual void Slot095();
    virtual void Slot096();
    virtual void Slot097();
    virtual void Slot098();
    virtual void Slot099();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Slot136();
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual void Slot140();
    virtual void Slot141();
    virtual void Slot142();
    virtual void Slot143();
    virtual void Slot144();
    virtual void Slot145();
    virtual void Slot146();
    virtual void Slot147();
    virtual void Slot148();
    virtual void Slot149();
    virtual void Slot150();
    virtual void Slot151();
    virtual void Slot152();
    virtual void Slot153();
    virtual void Slot154();
    virtual void Slot155();
    virtual void Slot156();
    virtual void Slot157();
    virtual void Slot158();
    virtual void Slot159();
    virtual void Slot160();
    virtual void Slot161();
    virtual void Slot162();
    virtual void Slot163();
    virtual void Slot164();
    virtual void Slot165();
    virtual void Slot166();
    virtual void Slot167();
    virtual void Slot168();
    virtual void Slot169();
    virtual void Slot170();
    virtual void Slot171();
    virtual void Slot172();
    virtual void Slot173();
    virtual void Slot174();
    virtual void Slot175();
    virtual void Slot176();
    virtual void Slot177();
    virtual void Slot178();
    virtual void Slot179();
    virtual void Slot180();
    virtual void Slot181();
    virtual void Slot182();
    virtual void Slot183();
    virtual void Slot184();
    virtual void Slot185();
    virtual void Slot186();
    virtual void Slot187();
    virtual void Slot188();
    virtual void Slot189();
    virtual void Slot190();
    virtual void Slot191();
    virtual bool Slot192(int arg);

    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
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
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint32_t flags440;           // +0x440
};


extern PlayerCharacter* pPlayer_2;

class PipboyDataBase
{
public:
    virtual ~PipboyDataBase();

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
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
};

struct StatusSink98 { virtual void Slot00(); };
struct StatusSinkA0 { virtual void Slot00(); };
struct StatusSinkA8 { virtual void Slot00(); };
struct StatusSinkB0 { virtual void Slot00(); };
struct StatusSinkB8 { virtual void Slot00(); };
struct StatusSinkC0 { virtual void Slot00(); };
struct StatusSinkC8 { virtual void Slot00(); };

struct EventHub
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t source;             // +0x18
};

struct Workshop_BSTSingletonSDMBase_pinstanceS_PlayerCamera;

extern EventHub* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern Workshop_BSTSingletonSDMBase_pinstanceS_PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;

void PlayerLifeStateChanged_RegisterSink(StatusSink98* sink);
void PlayerInDialogueChanged_RegisterSink(StatusSinkA0* sink);
void BSTEventSource_MenuOpenCloseEvent_RegisterSink(uint64_t* source, StatusSinkA8* sink);
void TESObjectREFR_RegisterInventoryEventSink(PlayerCharacter* source, StatusSinkB0* sink);
void LoadingStatusChanged_RegisterForEvent(StatusSinkB8* sink);
void VATSEvents_RegisterForModeChange(StatusSinkC0* sink);
void BSInputEnableManager_RegisterForUserEventEnabled(void* source, StatusSinkC8* sink);
bool PlayerCamera_QCameraEquals(Workshop_BSTSingletonSDMBase_pinstanceS_PlayerCamera* workshop, int mode);
PipboyArray* PipboyArray_ctor(void* memory, PipboyObject* parent);
void PipboyObject_AddMember(PipboyObject* object, BSFixedString* name, PipboyArray* value);
void PipboyArray_CreateElement_unsigned_int(PipboyArray* array, uint32_t value);

// The block of a BSScrapArray.
struct ScrapArrayAllocator
{
    void*     heap;
    uint32_t* data;              // +0x08
    uint32_t  capacity;          // +0x10
};

struct ScrapArray : ScrapArrayAllocator, BSTArrayBase
{
};

void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSScrapArrayAllocator_Deallocate(ScrapArrayAllocator* allocator);
void PipboyStatusDataUtils_GetMinigameHolotapeFormIDs(ScrapArray* array);

class PipboyStatusData : public PipboyDataBase, public StatusSink98, public StatusSinkA0, public StatusSinkA8,
    public StatusSinkB0, public StatusSinkB8, public StatusSinkC0, public StatusSinkC8
{
public:
    bool IsInAnimation();
    void UpdateMenuOpened();
    void UpdateInVatsPlayback();
    void UpdatePipboyNotEquipped();
    void Populate(bool full);

    PipboyObject* object;        // +0xd0
};

void PipboyStatusData::Populate(bool full)
{
    PlayerLifeStateChanged_RegisterSink(this);
    PlayerInDialogueChanged_RegisterSink(this);
    BSTEventSource_MenuOpenCloseEvent_RegisterSink(&BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->source, this);
    TESObjectREFR_RegisterInventoryEventSink(pPlayer_2, this);
    LoadingStatusChanged_RegisterForEvent(this);
    VATSEvents_RegisterForModeChange(this);
    BSInputEnableManager_RegisterForUserEventEnabled(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, this);

    object->members.Find(PipboyStatusData_IsDataUnavailableKeySC)->Set(false);
    PlayerCharacter* player = pPlayer_2;
    object->members.Find(PipboyStatusData_IsPlayerDeadKeySC)->Set(player->Slot192(0));
    bool flag = (pPlayer_2->flags440 >> 3) & 1;
    object->members.Find(PipboyStatusData_IsPlayerInDialogueKeySC)->Set(flag);
    PipboyBoolValue* v = object->members.Find(PipboyStatusData_IsInAnimationKeySC);
    v->Set(IsInAnimation());
    object->members.Find(PipboyStatusData_IsInVatsKeySC)->Set(false);
    object->members.Find(PipboyStatusData_IsLoadingKeySC)->Set(false);
    bool workshop = BSTSingletonSDMBase_pinstanceS_PlayerCamera && PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_PlayerCamera, 1);
    object->members.Find(PipboyStatusData_IsInAutoVanityKeySC)->Set(workshop);
    object->members.Find(PipboyStatusData_IsPlayerMovementLockedSC)->Set(false);
    object->members.Find(PipboyStatusData_IsPlayerPipboyLockedSC)->Set(false);

    if (!object->members.Find(PipboyStatusData_MinigameFormIdArrayKeySC)) {
        PipboyObject* parent = object;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x80, 0, false);
        PipboyArray* array;
        if (memory)
            array = PipboyArray_ctor(memory, parent);
        else
            array = 0;
        PipboyObject_AddMember(parent, &PipboyStatusData_MinigameFormIdArrayKeySC, array);

        ScrapArray list;
        list.heap = 0;
        list.data = 0;
        list.capacity = 0;
        BSTArrayBase_ctor(&list);
        PipboyStatusDataUtils_GetMinigameHolotapeFormIDs(&list);
        for (uint32_t i = 0; i < list.size; ++i)
            PipboyArray_CreateElement_unsigned_int(array, list.data[i]);
        if (list.data) {
            BSScrapArrayAllocator_Deallocate(&list);
            list.size = 0;
        }
        BSTArrayBase_dtor(&list);
    }

    UpdateMenuOpened();
    UpdateInVatsPlayback();
    if (full)
        object->members.Find(PipboyStatusData_IsPipboyNotEquippedKeySC)->Set(true);
    else
        UpdatePipboyNotEquipped();
}
}   // namespace ns_PipboyStatusData_Populate

// @f4 0x140c45140
namespace ns_PipboyStatusData_DoClearData {
class BSFixedString
{
public:
	const char* pData;
	bool operator==(const BSFixedString& rhs) const { return pData == rhs.pData; }
};

namespace BSCRC32
{
	void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

template <class K, class V>
struct BSTHashMapEntry
{
	K key;                      // 00
	V value;                    // 08
	BSTHashMapEntry* pNext;     // 10
};

template <class K, class V>
class BSTHashMap
{
public:
	typedef BSTHashMapEntry<K, V> Entry;

	unsigned int pad00;         // 00
	unsigned int uiSize;        // 04
	unsigned int uiFree;        // 08
	unsigned int uiCapacity;    // 0C
	unsigned __int64 pad10;     // 10
	Entry* pSentinel;           // 18
	unsigned __int64 pad20;     // 20
	Entry* pEntries;            // 28

	__forceinline Entry* Find(const K& arKey) const
	{
		unsigned int uiHash;
		BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arKey.pData, 0);
		Entry* pResult = 0;
		if (pEntries)
		{
			Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
			if (pEntry && pEntry->pNext)
			{
				do
				{
					if (pEntry->key == arKey)
					{
						pResult = pEntry;
						break;
					}
					pEntry = pEntry->pNext;
				} while (pEntry && pEntry != pSentinel);
			}
		}
		return pResult;
	}
};

class PipboyValue
{
public:
	virtual ~PipboyValue();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual void v4();
	virtual void SetDirty();    // 28
	unsigned __int64 pad08;
	unsigned __int64 pad10;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
	T value;                    // 18

	void SetValue(T aValue)
	{
		if (value != aValue)
		{
			value = aValue;
			SetDirty();
		}
	}
};

class PipboyObject
{
public:
	char pad00[0x18];
	BSTHashMap<BSFixedString, PipboyValue*> kMembers;   // 18

	PipboyValue* GetMember(const BSFixedString& arName)
	{
		PipboyValue* pValue = 0;
		BSTHashMapEntry<BSFixedString, PipboyValue*>* pEntry = kMembers.Find(arName);
		if (pEntry)
			pValue = pEntry->value;
		return pValue;
	}
};

extern BSFixedString PipboyStatusData_IsDataUnavailableKeySC;

class PipboyDataGroup
{
public:
	virtual ~PipboyDataGroup();
	virtual void v1();
	virtual void DoClearData();
	char pad08[0xd0 - 8];
};

class PipboyStatusData : public PipboyDataGroup
{
public:
	PipboyObject& rStatusObject;    // D0
	virtual void DoClearData();
};

// src: PC_PDB_2019 0x140c45140
void PipboyStatusData::DoClearData()
{
	static_cast<PipboyPrimitiveValue<bool>*>(rStatusObject.GetMember(PipboyStatusData_IsDataUnavailableKeySC))->SetValue(true);
}
}   // namespace ns_PipboyStatusData_DoClearData

// @f4 0x140c451e0
namespace ns_PipboyStatusData_DoClearSink {
struct Listener;
struct Registry;
struct Player;

struct Owner {
    uint8_t unk00[0x98];
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
};

struct RegistryHolder {
    uint8_t unk00[0x18];
    uint8_t unk18;
};

extern RegistryHolder* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern Player* pPlayer_2;
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

void PlayerLifeStateChanged_UnregisterSink(uint64_t* slot);
void PlayerInDialogueChanged_UnregisterSink(uint64_t* slot);
void BSTEventSource_MenuOpenCloseEvent_UnregisterSink(uint8_t* holder, uint64_t* slot);
void TESObjectREFR_UnregisterInventoryEventSink(Player* player, uint64_t* slot);
void LoadingStatusChanged_UnregisterForEvent(uint64_t* slot);
void VATSEvents_UnregisterForModeChange(uint64_t* slot);
void BSInputEnableManager_UnregisterForUserEventEnabled(void* registry, uint64_t* slot);

void PipboyStatusData_DoClearSink(Owner* owner)
{
    PlayerLifeStateChanged_UnregisterSink(owner ? &owner->unk98 : 0);
    PlayerInDialogueChanged_UnregisterSink(owner ? &owner->unka0 : 0);
    BSTEventSource_MenuOpenCloseEvent_UnregisterSink(&BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->unk18, owner ? &owner->unka8 : 0);
    TESObjectREFR_UnregisterInventoryEventSink(pPlayer_2, owner ? &owner->unkb0 : 0);
    LoadingStatusChanged_UnregisterForEvent(owner ? &owner->unkb8 : 0);
    VATSEvents_UnregisterForModeChange(owner ? &owner->unkc0 : 0);
    BSInputEnableManager_UnregisterForUserEventEnabled(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, owner ? &owner->unkc8 : 0);
}
}   // namespace ns_PipboyStatusData_DoClearSink

// @f4 0x140c45490
namespace ns_PipboyStatusData_IsDataAvailable {
namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, uint64_t auiData, unsigned int auiSize);
}

class BSFixedString
{
public:
    const char* pData;

    bool operator==(const BSFixedString& arOther) const
    {
        return pData == arOther.pData;
    }
};

extern BSFixedString PipboyStatusData_IsDataUnavailableKeySC;

class PipboyValue
{
public:
    uint64_t m_unk00;
    uint64_t m_unk08;
    uint64_t m_unk10;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    T m_Value;
};

template <class Key, class Value>
class BSTHashMap
{
public:
    struct Entry
    {
        Key key;
        Value value;
        Entry* pNext;
    };

    uint64_t m_unk00;
    uint32_t m_unk08;
    uint32_t m_uiSize;
    uint32_t m_uiFreeCount;
    uint32_t m_uiFreeOffset;
    Entry* m_pSentinel;
    uint64_t m_unk20;
    Entry* m_pEntries;

    const Entry* FindEntry(const Key& arKey, unsigned int auiHash) const
    {
        if (!m_pEntries)
        {
            return 0;
        }
        const Entry* pEntry = &m_pEntries[static_cast<uint64_t>(auiHash) & (m_uiSize - 1)];
        if (!pEntry || !pEntry->pNext)
        {
            return 0;
        }
        const Entry* pFound = 0;
        do
        {
            if (pEntry->key == arKey)
            {
                pFound = pEntry;
                break;
            }
            pEntry = pEntry->pNext;
        } while (pEntry && pEntry != m_pSentinel);
        return pFound;
    }

    bool GetAt(const Key& arKey, Value& arOutValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<uint64_t>(arKey.pData), 0);
        const Entry* pFound = FindEntry(arKey, uiHash);
        if (pFound)
        {
            arOutValue = pFound->value;
            return true;
        }
        return false;
    }
};

class PipboyObject : public PipboyValue
{
public:
    BSTHashMap<BSFixedString, PipboyValue*> m_Members;

    PipboyValue* GetMember(const BSFixedString& arName) const
    {
        PipboyValue* pResult = 0;
        m_Members.GetAt(arName, pResult);
        return pResult;
    }
};

class PipboyStatusData
{
public:
    uint64_t m_unk00, m_unk08, m_unk10, m_unk18;
    uint64_t m_unk20, m_unk28, m_unk30, m_unk38;
    uint64_t m_unk40, m_unk48, m_unk50, m_unk58;
    uint64_t m_unk60, m_unk68, m_unk70, m_unk78;
    uint64_t m_unk80, m_unk88, m_unk90, m_unk98;
    uint64_t m_unkA0, m_unkA8, m_unkB0, m_unkB8;
    uint64_t m_unkC0, m_unkC8;
    PipboyObject& rStatusObject;

    bool IsDataAvailable() const;
};

// src: PC_PDB_2019 0x140c45490
bool PipboyStatusData::IsDataAvailable() const
{
    PipboyPrimitiveValue<bool>* pUnavailable =
        static_cast<PipboyPrimitiveValue<bool>*>(rStatusObject.GetMember(PipboyStatusData_IsDataUnavailableKeySC));
    return !pUnavailable->m_Value;
}
}   // namespace ns_PipboyStatusData_IsDataAvailable

// @f4 0x140c45530
namespace ns_PipboyStatusData_IsReadOnly {
class BSFixedString {
public:
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    uint64_t HashKey() const { return reinterpret_cast<uint64_t>(data); }

private:
    const char* data;
};

namespace BSCRC32 {
void GenerateCRC(unsigned& crc, uint64_t value, unsigned seed);
}

template <class Key, class Value>
class BSTHashMap {
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    const Entry* Find(const Key& key) const
    {
        unsigned crc;
        BSCRC32::GenerateCRC(crc, key.HashKey(), 0);
        const Entry* result = nullptr;
        if (entries) {
            const Entry* entry = entries + (crc & (capacity - 1));
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }

public:
    bool GetAt(const Key& key, Value& value) const
    {
        const Entry* entry = Find(key);
        if (!entry)
            return false;
        value = entry->value;
        return true;
    }

private:
    uintptr_t traitsState;
    unsigned reserved;
    unsigned capacity;
    unsigned freeCount;
    unsigned lastFree;
    Entry* sentinel;
    uintptr_t allocatorState;
    Entry* entries;
};

class PipboyValue {
public:
    virtual ~PipboyValue();

private:
    unsigned id;
    bool dirtyToGame;
    bool dirtyToCompanion;
    PipboyValue* parent;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    const T& GetValue() const { return value; }

private:
    T value;
};

class PipboyObject : public PipboyValue {
public:
    template <class T>
    PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& key);

    bool GetMember(const BSFixedString& key, PipboyValue*& value) const { return members.GetAt(key, value); }

private:
    BSTHashMap<BSFixedString, PipboyValue*> members;
};

extern "C" const BSFixedString PipboyStatusData_IsDataUnavailableKeySC; // IsDataUnavailable
extern "C" const BSFixedString PipboyStatusData_IsPlayerDeadKeySC; // IsPlayerDead
extern "C" const BSFixedString PipboyStatusData_IsMenuOpenKeySC; // IsMenuOpen
extern "C" const BSFixedString PipboyStatusData_IsPipboyNotEquippedKeySC; // IsPipboyNotEquipped
extern "C" const BSFixedString PipboyStatusData_IsInAnimationKeySC; // IsInAnimation
extern "C" const BSFixedString PipboyStatusData_IsInVatsKeySC; // IsInVats
extern "C" const BSFixedString PipboyStatusData_IsInVatsPlaybackKeySC; // IsInVatsPlayback
extern "C" const BSFixedString PipboyStatusData_IsInAutoVanityKeySC; // IsInAutoVanity
extern "C" const BSFixedString PipboyStatusData_IsPlayerPipboyLockedSC; // IsPlayerPipboyLocked
extern "C" const BSFixedString PipboyStatusData_IsPlayerMovementLockedSC; // IsPlayerMovementLocked

class PipboyStatusData {
public:
    bool IsReadOnly() const;

private:
    unsigned char statusState[0xd0];
    PipboyObject* status;
};

// src: PC_PDB_2019 0x140c45530
bool PipboyStatusData::IsReadOnly() const
{
    PipboyValue* flag = nullptr;
    status->GetMember(PipboyStatusData_IsDataUnavailableKeySC, flag);
    return static_cast<const PipboyPrimitiveValue<bool>*>(flag)->GetValue() ||
           status->GetPrimitiveMember<bool>(PipboyStatusData_IsPlayerDeadKeySC)->GetValue() ||
           status->GetPrimitiveMember<bool>(PipboyStatusData_IsMenuOpenKeySC)->GetValue() ||
           status->GetPrimitiveMember<bool>(PipboyStatusData_IsPipboyNotEquippedKeySC)->GetValue() ||
           status->GetPrimitiveMember<bool>(PipboyStatusData_IsInAnimationKeySC)->GetValue() ||
           status->GetPrimitiveMember<bool>(PipboyStatusData_IsInVatsKeySC)->GetValue() ||
           status->GetPrimitiveMember<bool>(PipboyStatusData_IsInVatsPlaybackKeySC)->GetValue() ||
           status->GetPrimitiveMember<bool>(PipboyStatusData_IsInAutoVanityKeySC)->GetValue() ||
           status->GetPrimitiveMember<bool>(PipboyStatusData_IsPlayerPipboyLockedSC)->GetValue() ||
           status->GetPrimitiveMember<bool>(PipboyStatusData_IsPlayerMovementLockedSC)->GetValue();
}
}   // namespace ns_PipboyStatusData_IsReadOnly

// @f4 0x140c456e0
namespace ns_PipboyStatusData_ProcessEvent_PlayerLifeStateChanged {
// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};

template <class T>
class BSTEventSource;

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* source) = 0;
};

// The engine's CRC-32.  src: f4decomp_symbols.json (BSCRC32::GenerateCRC)
namespace BSCRC32 {
void GenerateCRC(uint32_t& arCRC, uint64_t aValue, uint32_t aSeed);
}

// The engine's pooled string handle.
class BSFixedString {
public:
    const char* pString;
};

// A value of the Pipboy data model; the virtual function names are not known.  src: PC_PDB_2019 PipboyValue
class PipboyValue {
public:
    virtual ~PipboyValue();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();

    uint32_t uiId;
    bool IsDirtyToGame;
    bool IsDirtyToCompanion;
    PipboyValue* pParentValue;
};

// A primitive value of the Pipboy data model.  src: PC_PDB_2019 PipboyPrimitiveValue
template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    PipboyPrimitiveValue& operator=(T aValue)
    {
        if (Value != aValue) {
            Value = aValue;
            Unk28();
        }
        return *this;
    }

    T Value;
};

// One slot of a member map: the name, the value and the next slot of the chain.
struct Unknown_Entry {
    const char* key;
    PipboyValue* value;
    Unknown_Entry* next;
};

// A position in the map, or nowhere.
struct Unknown_Iterator {
    explicit Unknown_Iterator(Unknown_Entry* entry) : entry(entry) {}

    Unknown_Entry* entry;
};

// A BSTHashMap<BSFixedString, PipboyValue*>.  src: PC_PDB_2019 (PipboyObject::MemberMap), modding community (BSTScatterTable layout)
struct Unknown_MemberMap {
    Unknown_Entry* GetBucket(uint32_t hash) { return &entries[hash & (capacity - 1)]; }

    bool GetAt(const BSFixedString& key, PipboyValue*& value)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key.pString), 0);
        Unknown_Entry* found = nullptr;
        if (entries) {
            Unknown_Entry* entry = GetBucket(hash);
            if (entry && entry->next) {
                do {
                    if (entry->key == key.pString) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        Unknown_Iterator it(found);
        bool result = it.entry != nullptr;
        if (result) {
            value = it.entry->value;
        }
        return result;
    }

    void* unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t good;
    Unknown_Entry* sentinel;
    void* unk20;
    Unknown_Entry* entries;
};

// src: PC_PDB_2019 PipboyObject
class PipboyObject : public PipboyValue {
public:
    // src: f4decomp_symbols.json (PipboyObject::GetPrimitiveMember<bool>)
    template <class T>
    PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& arName)
    {
        PipboyValue* value = nullptr;
        MemberMap.GetAt(arName, value);
        return static_cast<PipboyPrimitiveValue<T>*>(value);
    }

    Unknown_MemberMap MemberMap;
};

class PipboyArray;

// An actor's life state.  src: PC_PDB_2019 (ACTOR_LIFE_STATE); value names: modding community
enum ACTOR_LIFE_STATE {
    ACTOR_LIFE_STATE_ALIVE = 0,
    ACTOR_LIFE_STATE_DYING = 1,
    ACTOR_LIFE_STATE_DEAD = 2
};

namespace PlayerLifeStateChanged {

// Sent when the player's life state changes.  src: PC_PDB_2019 (PlayerLifeStateChanged::Event)
struct Event {
    ACTOR_LIFE_STATE eLifeState;
};

}

namespace PlayerInDialogueChanged {
struct Event;
}
class MenuOpenCloseEvent;
namespace BGSInventoryListEvent {
struct Event;
}
namespace LoadingStatusChanged {
struct Event;
}
namespace VATSEvents {
struct ModeChange;
}
class UserEventEnabledEvent;

// The pip-boy data groups; their members are not modelled.  src: PC_PDB_2019 (PipboyDataGroup, 152 bytes)
class PipboyDataGroup {
public:
    virtual ~PipboyDataGroup();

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
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
};

// PipboyStatusData::IsPlayerDeadKeySC.
extern const BSFixedString PipboyStatusData_IsPlayerDeadKeySC;

// The pip-boy's status data.  src: PC_PDB_2019 (PipboyStatusData)
class PipboyStatusData : public PipboyDataGroup,
                         public BSTEventSink<PlayerLifeStateChanged::Event>,
                         public BSTEventSink<PlayerInDialogueChanged::Event>,
                         public BSTEventSink<MenuOpenCloseEvent>,
                         public BSTEventSink<BGSInventoryListEvent::Event>,
                         public BSTEventSink<LoadingStatusChanged::Event>,
                         public BSTEventSink<VATSEvents::ModeChange>,
                         public BSTEventSink<UserEventEnabledEvent> {
protected:
    virtual BSEventNotifyControl ProcessEvent(const PlayerLifeStateChanged::Event& arEvent, BSTEventSource<PlayerLifeStateChanged::Event>*);

private:
    PipboyObject& rStatusObject;
    PipboyArray* pPipboyEffectColorArray;
};

// Marks the player dead in the status data once the player is dying or dead.
// src: PC_PDB_2019 0x140c456e0
BSEventNotifyControl PipboyStatusData::ProcessEvent(const PlayerLifeStateChanged::Event& arEvent, BSTEventSource<PlayerLifeStateChanged::Event>*)
{
    if (arEvent.eLifeState == ACTOR_LIFE_STATE_DYING || arEvent.eLifeState == ACTOR_LIFE_STATE_DEAD) {
        *rStatusObject.GetPrimitiveMember<bool>(PipboyStatusData_IsPlayerDeadKeySC) = true;
    }
    return BSEventNotify_Continue;
}
}   // namespace ns_PipboyStatusData_ProcessEvent_PlayerLifeStateChanged

// @f4 0x140c457a0
namespace ns_PipboyStatusData_ProcessEvent_PlayerInDialogueChanged {
// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};

template <class T>
class BSTEventSource;

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* source) = 0;
};

// The engine's CRC-32.  src: f4decomp_symbols.json (BSCRC32::GenerateCRC)
namespace BSCRC32 {
void GenerateCRC(uint32_t& arCRC, uint64_t aValue, uint32_t aSeed);
}

// The engine's pooled string handle.
class BSFixedString {
public:
    const char* pString;
};

// A value of the Pipboy data model; the virtual function names are not known.  src: PC_PDB_2019 PipboyValue
class PipboyValue {
public:
    virtual ~PipboyValue();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();

    uint32_t uiId;
    bool IsDirtyToGame;
    bool IsDirtyToCompanion;
    PipboyValue* pParentValue;
};

// A primitive value of the Pipboy data model.  src: PC_PDB_2019 PipboyPrimitiveValue
template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    PipboyPrimitiveValue& operator=(T aValue)
    {
        if (Value != aValue) {
            Value = aValue;
            Unk28();
        }
        return *this;
    }

    T Value;
};

// One slot of a member map: the name, the value and the next slot of the chain.
struct Unknown_Entry {
    const char* key;
    PipboyValue* value;
    Unknown_Entry* next;
};

// A position in the map, or nowhere.
struct Unknown_Iterator {
    explicit Unknown_Iterator(Unknown_Entry* entry) : entry(entry) {}

    Unknown_Entry* entry;
};

// A BSTHashMap<BSFixedString, PipboyValue*>.  src: PC_PDB_2019 (PipboyObject::MemberMap), modding community (BSTScatterTable layout)
struct Unknown_MemberMap {
    Unknown_Entry* GetBucket(uint32_t hash) { return &entries[hash & (capacity - 1)]; }

    bool GetAt(const BSFixedString& key, PipboyValue*& value)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key.pString), 0);
        Unknown_Entry* found = nullptr;
        if (entries) {
            Unknown_Entry* entry = GetBucket(hash);
            if (entry && entry->next) {
                do {
                    if (entry->key == key.pString) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        Unknown_Iterator it(found);
        bool result = it.entry != nullptr;
        if (result) {
            value = it.entry->value;
        }
        return result;
    }

    void* unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t good;
    Unknown_Entry* sentinel;
    void* unk20;
    Unknown_Entry* entries;
};

// src: PC_PDB_2019 PipboyObject
class PipboyObject : public PipboyValue {
public:
    // src: f4decomp_symbols.json (PipboyObject::GetPrimitiveMember<bool>)
    template <class T>
    PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& arName)
    {
        PipboyValue* value = nullptr;
        MemberMap.GetAt(arName, value);
        return static_cast<PipboyPrimitiveValue<T>*>(value);
    }

    Unknown_MemberMap MemberMap;
};

class PipboyArray;

namespace PlayerLifeStateChanged {
struct Event;
}

namespace PlayerInDialogueChanged {

// src: PC_PDB_2019 (PlayerInDialogueChanged::Event)
struct Event {
    bool bIsPlayerInDialogue;
};

}
class MenuOpenCloseEvent;
namespace BGSInventoryListEvent {
struct Event;
}
namespace LoadingStatusChanged {
struct Event;
}
namespace VATSEvents {
struct ModeChange;
}
class UserEventEnabledEvent;

// The pip-boy data groups; their members are not modelled.  src: PC_PDB_2019 (PipboyDataGroup, 152 bytes)
class PipboyDataGroup {
public:
    virtual ~PipboyDataGroup();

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
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
};

// PipboyStatusData::IsPlayerInDialogueKeySC.
extern const BSFixedString PipboyStatusData_IsPlayerInDialogueKeySC;

// The pip-boy's status data.  src: PC_PDB_2019 (PipboyStatusData)
class PipboyStatusData : public PipboyDataGroup,
                         public BSTEventSink<PlayerLifeStateChanged::Event>,
                         public BSTEventSink<PlayerInDialogueChanged::Event>,
                         public BSTEventSink<MenuOpenCloseEvent>,
                         public BSTEventSink<BGSInventoryListEvent::Event>,
                         public BSTEventSink<LoadingStatusChanged::Event>,
                         public BSTEventSink<VATSEvents::ModeChange>,
                         public BSTEventSink<UserEventEnabledEvent> {
protected:
    virtual BSEventNotifyControl ProcessEvent(const PlayerInDialogueChanged::Event& arEvent, BSTEventSource<PlayerInDialogueChanged::Event>*);

private:
    PipboyObject& rStatusObject;
    PipboyArray* pPipboyEffectColorArray;
};

// Copies whether the player is in dialogue into the status data.
// src: PC_PDB_2019 0x140c457a0
BSEventNotifyControl PipboyStatusData::ProcessEvent(const PlayerInDialogueChanged::Event& arEvent, BSTEventSource<PlayerInDialogueChanged::Event>*)
{
    *rStatusObject.GetPrimitiveMember<bool>(PipboyStatusData_IsPlayerInDialogueKeySC) = arEvent.bIsPlayerInDialogue;
    return BSEventNotify_Continue;
}
}   // namespace ns_PipboyStatusData_ProcessEvent_PlayerInDialogueChanged

// @f4 0x140c45850
namespace ns_PipboyStatusData_ProcessEvent_MenuOpenCloseEvent {
extern "C" void* InterfaceStrings_QVATSMenu();
extern "C" void* PipboyObject_GetPrimitiveMember_bool_PipboyPerksMenu(void* self, void* key);
extern "C" void PipboyStatusData_UpdateMenuOpened(void* self);
extern "C" void* PipboyStatusData_IsInVatsKeySC;

struct Cls {
    uint8_t unk00[0x28];
    void* f28;
};

struct Key {
    void* f00;
    uint8_t f08;
};

extern "C" int PipboyStatusData_ProcessEvent_MenuOpenCloseEvent(Cls* self, Key* key)
{
    void* p = InterfaceStrings_QVATSMenu();
    void* v = *reinterpret_cast<void**>(p);
    if (key->f00 == v) {
        uint8_t b = key->f08;
        void* obj = PipboyObject_GetPrimitiveMember_bool_PipboyPerksMenu(self->f28, &PipboyStatusData_IsInVatsKeySC);
        if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(obj) + 0x18) != b) {
            void** vt = *reinterpret_cast<void***>(obj);
            *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(obj) + 0x18) = b;
            reinterpret_cast<void(*)(void*)>(vt[5])(obj);
        }
    }
    PipboyStatusData_UpdateMenuOpened(reinterpret_cast<uint8_t*>(self) - 0xa8);
    return 0;
}
}   // namespace ns_PipboyStatusData_ProcessEvent_MenuOpenCloseEvent

// @f4 0x140c458c0
namespace ns_PipboyStatusData_ProcessEvent_BGSInventoryListEvent {
// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};

template <class T>
class BSTEventSource;

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* source) = 0;
};

// The biped slots; the value names are not known.  src: PC_PDB_2019 (BIPED_OBJECT)
enum BIPED_OBJECT {
    BIPED_OBJECT_0 = 0
};

// The biped slots of a form.  src: PC_PDB_2019 (BGSBipedObjectForm); the virtual function names are not known
class BGSBipedObjectForm {
public:
    virtual ~BGSBipedObjectForm();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual bool Unk38(BIPED_OBJECT aeSlot);
};

// The form part of an object: the form ID at 0x14, the form type at 0x1a.  src: PC_PDB_2019 (TESForm)
class TESForm {
public:
    virtual ~TESForm();

    void* pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t iInGameFormFlags;
    uint8_t cFormType;
    uint8_t unk1b;
    uint32_t unk1c;
};

// An object with bounds; only the form part is modelled, and the armor's biped slots at 0x1e0.
// src: PC_PDB_2019 (TESBoundObject, TESObjectARMO)
class TESBoundObject : public TESForm {
public:
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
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
    BGSBipedObjectForm bipedObjectForm;
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR {
public:
    // GetPipboyObject.  src: PC_PDB_2019 0x1403f5f30
    BIPED_OBJECT TESObjectREFR_GetPipboyObject();
};

// The player.
extern TESObjectREFR* pPlayer_2;

// The form of the equipped pip-boy.
extern TESForm* PipboyDusty_pForm;

// A handle to a reference.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR>)
struct Unknown_Handle {
    uint32_t iHandle;
};

namespace BGSInventoryListEvent {

// What changed in an inventory list; the value names are not known.  src: PC_PDB_2019 (BGSInventoryListEvent::Type)
enum Type : uint16_t {
    Type_2 = 2,
    Type_3 = 3,
    Type_4 = 4
};

// Sent when an inventory list changes.  src: PC_PDB_2019 (BGSInventoryListEvent::Event)
struct Event {
    Type ChangeType;
    Unknown_Handle hOwner;
    TESBoundObject* pObjAffected;
    uint32_t uiCount;
    uint32_t uiStackId;
};

}

namespace PlayerLifeStateChanged {
struct Event;
}
namespace PlayerInDialogueChanged {
struct Event;
}
class MenuOpenCloseEvent;

// The pip-boy data groups; their members are not modelled.  src: PC_PDB_2019 (PipboyDataGroup, 152 bytes)
class PipboyDataGroup {
public:
    virtual ~PipboyDataGroup();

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
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
};

// The pip-boy's status data.  src: PC_PDB_2019 (PipboyStatusData); only the sinks up to this one are modelled
class PipboyStatusData : public PipboyDataGroup,
                         public BSTEventSink<PlayerLifeStateChanged::Event>,
                         public BSTEventSink<PlayerInDialogueChanged::Event>,
                         public BSTEventSink<MenuOpenCloseEvent>,
                         public BSTEventSink<BGSInventoryListEvent::Event> {
protected:
    virtual BSEventNotifyControl ProcessEvent(const BGSInventoryListEvent::Event& arEvent, BSTEventSource<BGSInventoryListEvent::Event>*);

private:
    void UpdatePipboyNotEquipped();  // src: PC_PDB_2019 0x140c45c30
};

// Updates the pip-boy-not-equipped status when the inventory list changes (type 4), or when another armor
// that uses the player's pip-boy slot is added or removed (types 2 and 3).
// src: PC_PDB_2019 0x140c458c0
BSEventNotifyControl PipboyStatusData::ProcessEvent(const BGSInventoryListEvent::Event& arEvent, BSTEventSource<BGSInventoryListEvent::Event>*)
{
    if (arEvent.ChangeType == BGSInventoryListEvent::Type_4) {
        UpdatePipboyNotEquipped();
    } else if (arEvent.ChangeType == BGSInventoryListEvent::Type_2 || arEvent.ChangeType == BGSInventoryListEvent::Type_3) {
        TESBoundObject* pObject = arEvent.pObjAffected;
        BIPED_OBJECT eSlot = pPlayer_2->TESObjectREFR_GetPipboyObject();
        if (pObject->cFormType == 0x1d && pObject->bipedObjectForm.Unk38(eSlot) && pObject->iFormID != PipboyDusty_pForm->iFormID) {
            UpdatePipboyNotEquipped();
        }
    }
    return BSEventNotify_Continue;
}
}   // namespace ns_PipboyStatusData_ProcessEvent_BGSInventoryListEvent

// @f4 0x140c45950
namespace ns_PipboyStatusData_ProcessEvent_LoadingStatusChanged {
// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};

template <class T>
class BSTEventSource;

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* source) = 0;
};

// The engine's CRC-32.  src: f4decomp_symbols.json (BSCRC32::GenerateCRC)
namespace BSCRC32 {
void GenerateCRC(uint32_t& arCRC, uint64_t aValue, uint32_t aSeed);
}

// The engine's pooled string handle.
class BSFixedString {
public:
    const char* pString;
};

// A value of the Pipboy data model; the virtual function names are not known.  src: PC_PDB_2019 PipboyValue
class PipboyValue {
public:
    virtual ~PipboyValue();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();

    uint32_t uiId;
    bool IsDirtyToGame;
    bool IsDirtyToCompanion;
    PipboyValue* pParentValue;
};

// A primitive value of the Pipboy data model.  src: PC_PDB_2019 PipboyPrimitiveValue
template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    PipboyPrimitiveValue& operator=(T aValue)
    {
        if (Value != aValue) {
            Value = aValue;
            Unk28();
        }
        return *this;
    }

    T Value;
};

// One slot of a member map: the name, the value and the next slot of the chain.
struct Unknown_Entry {
    const char* key;
    PipboyValue* value;
    Unknown_Entry* next;
};

// A position in the map, or nowhere.
struct Unknown_Iterator {
    explicit Unknown_Iterator(Unknown_Entry* entry) : entry(entry) {}

    Unknown_Entry* entry;
};

// A BSTHashMap<BSFixedString, PipboyValue*>.  src: PC_PDB_2019 (PipboyObject::MemberMap), modding community (BSTScatterTable layout)
struct Unknown_MemberMap {
    Unknown_Entry* GetBucket(uint32_t hash) { return &entries[hash & (capacity - 1)]; }

    bool GetAt(const BSFixedString& key, PipboyValue*& value)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key.pString), 0);
        Unknown_Entry* found = nullptr;
        if (entries) {
            Unknown_Entry* entry = GetBucket(hash);
            if (entry && entry->next) {
                do {
                    if (entry->key == key.pString) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        Unknown_Iterator it(found);
        bool result = it.entry != nullptr;
        if (result) {
            value = it.entry->value;
        }
        return result;
    }

    void* unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t good;
    Unknown_Entry* sentinel;
    void* unk20;
    Unknown_Entry* entries;
};

// src: PC_PDB_2019 PipboyObject
class PipboyObject : public PipboyValue {
public:
    // src: f4decomp_symbols.json (PipboyObject::GetPrimitiveMember<bool>)
    template <class T>
    PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& arName)
    {
        PipboyValue* value = nullptr;
        MemberMap.GetAt(arName, value);
        return static_cast<PipboyPrimitiveValue<T>*>(value);
    }

    template <class T>
    void SetPrimitiveMember(const BSFixedString& arName, T aValue)
    {
        *GetPrimitiveMember<T>(arName) = aValue;
    }

    Unknown_MemberMap MemberMap;
};

class PipboyArray;

namespace PlayerLifeStateChanged {
struct Event;
}

namespace PlayerInDialogueChanged {
struct Event;
}
class MenuOpenCloseEvent;
namespace BGSInventoryListEvent {
struct Event;
}
namespace LoadingStatusChanged {

// src: PC_PDB_2019 (LoadingStatusChanged::Event)
struct Event {
    bool bisLoading;
};

}
namespace VATSEvents {
struct ModeChange;
}
class UserEventEnabledEvent;

// The pip-boy data groups; their members are not modelled.  src: PC_PDB_2019 (PipboyDataGroup, 152 bytes)
class PipboyDataGroup {
public:
    virtual ~PipboyDataGroup();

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
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
};

// PipboyStatusData::IsLoadingKeySC.
extern const BSFixedString PipboyStatusData_IsLoadingKeySC;

// The pip-boy's status data.  src: PC_PDB_2019 (PipboyStatusData)
class PipboyStatusData : public PipboyDataGroup,
                         public BSTEventSink<PlayerLifeStateChanged::Event>,
                         public BSTEventSink<PlayerInDialogueChanged::Event>,
                         public BSTEventSink<MenuOpenCloseEvent>,
                         public BSTEventSink<BGSInventoryListEvent::Event>,
                         public BSTEventSink<LoadingStatusChanged::Event>,
                         public BSTEventSink<VATSEvents::ModeChange>,
                         public BSTEventSink<UserEventEnabledEvent> {
protected:
    virtual BSEventNotifyControl ProcessEvent(const LoadingStatusChanged::Event& arEvent, BSTEventSource<LoadingStatusChanged::Event>*);

private:
    PipboyObject& rStatusObject;
    PipboyArray* pPipboyEffectColorArray;
};

// Copies whether the game is loading into the status data.
// src: PC_PDB_2019 0x140c45950
BSEventNotifyControl PipboyStatusData::ProcessEvent(const LoadingStatusChanged::Event& arEvent, BSTEventSource<LoadingStatusChanged::Event>*)
{
    rStatusObject.SetPrimitiveMember<bool>(PipboyStatusData_IsLoadingKeySC, arEvent.bisLoading);
    return BSEventNotify_Continue;
}
}   // namespace ns_PipboyStatusData_ProcessEvent_LoadingStatusChanged

// @f4 0x140c45a00
namespace ns_PipboyStatusData_ProcessEvent_VATSEvents {
void PipboyStatusData_UpdateInVatsPlayback(void* p);

int PipboyStatusData_ProcessEvent_VATSEvents(char* thisPtr)
{
    PipboyStatusData_UpdateInVatsPlayback(thisPtr - 0xc0);
    return 0;
}
}   // namespace ns_PipboyStatusData_ProcessEvent_VATSEvents

// @f4 0x140c45a20
namespace ns_PipboyStatusData_ProcessEvent_UserEventEnabledEvent {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const char* key, uint32_t seed);

struct LocalBSFixedString
{
    const char* data;
};

extern LocalBSFixedString PipboyStatusData_IsPlayerMovementLockedSC;
extern LocalBSFixedString PipboyStatusData_IsPlayerPipboyLockedSC;

class PipboyValue
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void SetDirty();        // 0x28

    char pad08[0x18 - 0x8];
};

class PipboyBool : public PipboyValue
{
public:
    PipboyBool& operator=(bool newValue)
    {
        if (value != newValue)
        {
            value = newValue;
            SetDirty();
        }
        return *this;
    }

    bool value;                     // 0x18
};

struct MemberEntry
{
    const char* key;                        // 0x00
    PipboyValue* value;           // 0x08
    MemberEntry* next;            // 0x10: null when the slot is empty
};

struct PipboyObject
{
    MemberEntry* FindEntry(const LocalBSFixedString& name) const
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, name.data, 0);
        MemberEntry* result = 0;
        if (entries)
        {
            MemberEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == name.data)
                    {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }

    PipboyValue* GetMember(const LocalBSFixedString& name) const
    {
        PipboyValue* result = 0;
        MemberEntry* entry = FindEntry(name);
        if (entry)
            result = entry->value;
        return result;
    }

    char pad00[0x18];
    uint64_t pad18;
    uint32_t pad20;
    uint32_t capacity;                      // 0x24
    uint32_t free;                          // 0x28
    uint32_t good;                          // 0x2c
    MemberEntry* sentinel;        // 0x30
    uint64_t allocatorPad;                  // 0x38
    MemberEntry* entries;         // 0x40
};

struct StatusEvent
{
    uint32_t flags;
};

// src: RTTI (class name; event sink at virtual slot 1)
class PipboyStatusData
{
public:
    int ProcessEvent(const StatusEvent& event);

    void* vtable;                           // 0x00
    PipboyObject* object;         // 0x08
};

// Mirrors the two status flags of the event into the Pipboy data object.
int PipboyStatusData::ProcessEvent(const StatusEvent& event)
{
    uint32_t flags = event.flags;
    *static_cast<PipboyBool*>(object->GetMember(PipboyStatusData_IsPlayerMovementLockedSC)) = (~flags & 1) != 0;
    flags = event.flags;
    *static_cast<PipboyBool*>(object->GetMember(PipboyStatusData_IsPlayerPipboyLockedSC)) = (~(flags >> 8) & 1) != 0;
    return 0;
}
}   // namespace ns_PipboyStatusData_ProcessEvent_UserEventEnabledEvent

// @f4 0x140c45b70
namespace ns_PipboyStatusData_UpdateMenuOpened {
// src: PC_PDB_2019 0x140c45b70

namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

class PipboyValue
{
public:
    virtual ~PipboyValue();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void SetDirty();
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    char pad08[0x10];
    T Value;   // +0x18
};

struct PipboyMemberMap
{
    struct Entry
    {
        BSFixedString Key;
        PipboyValue* pValue;
        Entry* pNext;
    };

    Entry* Find(const BSFixedString& arName, unsigned int auiHash) const
    {
        Entry* pResult = 0;
        if (pEntries) {
            Entry* pEntry = &pEntries[auiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->Key.pData == arName.pData) {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    void GetAt(const BSFixedString& arName, PipboyValue*& arpValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arName.pData, 0);
        Entry* pEntry = Find(arName, uiHash);
        if (pEntry) {
            arpValue = pEntry->pValue;
        }
    }

    char pad00[0x0c];
    unsigned int uiCapacity;   // +0x0c
    char pad10[0x8];
    Entry* pSentinel;          // +0x18
    char pad20[0x8];
    Entry* pEntries;           // +0x28
};

class PipboyObject : public PipboyValue
{
public:
    void GetMember(const BSFixedString& arName, PipboyValue*& arpValue) const
    {
        Members.GetAt(arName, arpValue);
    }

    template <class T>
    PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& arName) const
    {
        PipboyValue* pValue = 0;
        GetMember(arName, pValue);
        return static_cast<PipboyPrimitiveValue<T>*>(pValue);
    }

    char pad08[0x10];
    PipboyMemberMap Members;   // +0x18
};

class UI
{
public:
    char pad000[0x1f8];
    unsigned int uiMenuMode;   // +0x1f8
};

extern "C" UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern "C" BSFixedString PipboyStatusData_IsMenuOpenKeySC;   // status member name

class PipboyDataGroup
{
public:
    virtual ~PipboyDataGroup();
    char pad08[0x90];
};

class PipboyStatusData : public PipboyDataGroup
{
public:
    void UpdateMenuOpened();

    char pad98[0xd0 - 0x98];
    PipboyObject& rStatusObject;   // +0xd0
};

void PipboyStatusData::UpdateMenuOpened()
{
    const bool bMenuOpened = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->uiMenuMode > 0;
    PipboyPrimitiveValue<bool>* pValue = rStatusObject.GetPrimitiveMember<bool>(PipboyStatusData_IsMenuOpenKeySC);
    if (pValue->Value != bMenuOpened) {
        pValue->Value = bMenuOpened;
        pValue->SetDirty();
    }
}
}   // namespace ns_PipboyStatusData_UpdateMenuOpened

// @f4 0x140c45c30
namespace ns_PipboyStatusData_UpdatePipboyNotEquipped {
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

private:
    uint32_t writerThread;
    volatile uint32_t lockState;
};

template <class T> struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

class BGSInventoryItem {
public:
    static BGSInventoryItem& GetScratchItem();

private:
    class TESBoundObject* object;
    class Stack* stacks;
};

template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {};

class BGSInventoryList {
public:
    unsigned char inventoryEventState[0x58];
    BSTArray<BGSInventoryItem> inventory;
    unsigned char inventoryState[8];
    BSReadWriteLock inventoryLock;
};

class PlayerCharacter {
public:
    unsigned char referenceState[0xf8];
    BGSInventoryList* inventoryList;
};
extern "C" PlayerCharacter* pPlayer_2;

enum BIPED_OBJECT : int;
class TESContainer;
class PipboyStatusData;
struct FindPipboy {
    PipboyStatusData* status;
    const BIPED_OBJECT& slot;
    bool& found;
};
struct VisitPipboyContainer {
    BGSInventoryItem& scratchItem;
    const FindPipboy& findPipboy;
};
extern "C" BIPED_OBJECT TESObjectREFR_GetPipboyObject(const PlayerCharacter* player);
extern "C" TESContainer* TESObjectREFR_HasContainer(PlayerCharacter* player);
extern "C" bool BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bf5eea74(const BSTArray<BGSInventoryItem>* items, const FindPipboy& findPipboy);
extern "C" bool TESContainer_ForEachContainerObject_lambda_95757d19(const TESContainer* container, const VisitPipboyContainer& visitor);

class BSFixedString {
public:
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    uintptr_t HashKey() const { return reinterpret_cast<uintptr_t>(data); }

private:
    const char* data;
};
extern "C" const BSFixedString PipboyStatusData_IsPipboyNotEquippedKeySC;
namespace BSCRC32 { void GenerateCRC(unsigned& crc, uint64_t value, unsigned seed); }

template <class Key, class Value> class BSTHashMap {
public:
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    const Entry* Find(const Key& key) const
    {
        unsigned crc;
        BSCRC32::GenerateCRC(crc, key.HashKey(), 0);
        const Entry* found = nullptr;
        if (entries) {
            const Entry* entry = entries + (crc & (capacity - 1));
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

private:
    uintptr_t traitsState;
    unsigned reserved;
    unsigned capacity;
    unsigned freeCount;
    unsigned lastFree;
    Entry* sentinel;
    uintptr_t allocatorState;
    Entry* entries;
};

namespace Json { class Value; }
class BSBinarySerializer;

class PipboyValue {
public:
    virtual ~PipboyValue();
    virtual void ClearDirtyToGame();
    virtual void Serialize(Json::Value& value) const;
    virtual void SerializeChanges(BSBinarySerializer& serializer, bool full);
    virtual bool IsContainer() const;
    virtual void MarkDirty();

private:
    unsigned uiId;
    bool isDirtyToGame;
    bool isDirtyToCompanion;
    PipboyValue* parent;
};

template <class T> class PipboyPrimitiveValue : public PipboyValue {
public:
    void SetValue(const T& newValue)
    {
        if (value != newValue) {
            value = newValue;
            MarkDirty();
        }
    }

private:
    T value;
};

class PipboyObject : public PipboyValue {
public:
    template <class T> void GetPrimitiveMember(const BSFixedString& key, PipboyPrimitiveValue<T>*& member)
    {
        const auto* entry = memberMap.Find(key);
        if (entry)
            member = static_cast<PipboyPrimitiveValue<T>*>(entry->value);
    }

private:
    BSTHashMap<BSFixedString, PipboyValue*> memberMap;
};

class PipboyStatusData {
    void UpdatePipboyNotEquipped();

    unsigned char statusState[0xd0];
    PipboyObject* status;
};

// src: PC_PDB_2019 0x140c45c30
void PipboyStatusData::UpdatePipboyNotEquipped()
{
    bool equipped = false;
    if (pPlayer_2) {
        const BIPED_OBJECT slot = TESObjectREFR_GetPipboyObject(pPlayer_2);
        const FindPipboy findPipboy = { this, slot, equipped };
        PlayerCharacter* player = pPlayer_2;
        if (BGSInventoryList* list = player->inventoryList) {
            BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(list->inventoryLock);
            BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bf5eea74(&list->inventory, findPipboy);
        } else if (TESContainer* container = TESObjectREFR_HasContainer(player)) {
            const VisitPipboyContainer visitor = { BGSInventoryItem::GetScratchItem(), findPipboy };
            TESContainer_ForEachContainerObject_lambda_95757d19(container, visitor);
        }
    }
    PipboyPrimitiveValue<bool>* notEquipped = nullptr;
    status->GetPrimitiveMember(PipboyStatusData_IsPipboyNotEquippedKeySC, notEquipped);
    const bool newValue = !equipped;
    notEquipped->SetValue(newValue);
}
}   // namespace ns_PipboyStatusData_UpdatePipboyNotEquipped

// @f4 0x140c45d80
namespace ns_PipboyStatusData_UpdateInVatsPlayback {
namespace BSCRC32
{
void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

struct BSFixedString
{
    uint64_t data;

    inline bool operator==(const BSFixedString& arOther) const
    {
        return data == arOther.data;
    }
};

class PipboyValue
{
public:
    virtual ~PipboyValue();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void NotifyChanged();
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    uint64_t unk08;
    uint64_t unk10;
    T value;

    inline void SetValue(T aValue)
    {
        if (value != aValue)
        {
            value = aValue;
            NotifyChanged();
        }
    }
};

struct PipboyMemberEntry
{
    BSFixedString key;
    PipboyValue* value;
    PipboyMemberEntry* pNext;
};

struct PipboyMemberTable
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiSize;
    uint64_t unk10;
    PipboyMemberEntry* pSentinel;
    uint64_t unk20;
    PipboyMemberEntry* pEntries;

    inline PipboyMemberEntry* FindEntry(const BSFixedString& arKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey.data, 0);
        PipboyMemberEntry* pFound = 0;
        if (pEntries)
        {
            PipboyMemberEntry* pEntry = &pEntries[uiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == arKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    inline bool Find(const BSFixedString& arKey, PipboyValue*& arpValue) const
    {
        PipboyMemberEntry* pEntry = FindEntry(arKey);
        if (pEntry)
        {
            arpValue = pEntry->value;
            return true;
        }
        return false;
    }
};

class PipboyObject
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    PipboyMemberTable memberMap;

    template <class T>
    inline void SetMemberValue(const BSFixedString& arKey, const T& arValue)
    {
        PipboyValue* pVal = 0;
        memberMap.Find(arKey, pVal);
        static_cast<PipboyPrimitiveValue<T>*>(pVal)->SetValue(arValue);
    }
};

struct VATS
{
    uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    int32_t eMode;
};

extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;
extern BSFixedString PipboyStatusData_IsInVatsPlaybackKeySC;

class PipboyDataGroup
{
public:
    uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58;
    uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78;
    uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98;
    uint64_t unkA0; uint64_t unkA8; uint64_t unkB0; uint64_t unkB8;
    uint64_t unkC0; uint64_t unkC8;
};

class PipboyStatusData : public PipboyDataGroup
{
public:
    PipboyObject& rStatusObject;
    void* pPipboyEffectColorArray;

private:
    void UpdateInVatsPlayback();
};

// src: PC_PDB_2019 0x140c45d80
void PipboyStatusData::UpdateInVatsPlayback()
{
    rStatusObject.SetMemberValue<bool>(PipboyStatusData_IsInVatsPlaybackKeySC, BSTSingletonSDMBase_pinstanceS_VATS->eMode != 0);
}
}   // namespace ns_PipboyStatusData_UpdateInVatsPlayback

// @f4 0x140c45e40
namespace ns_PipboyStatusData_IsObjectPipboy {
struct Player;

struct VirtualThing {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual uint8_t unk38(uint32_t value);
};

struct Object {
    uint8_t unk00[0x14];
    uint32_t value;
    uint8_t unk18[2];
    uint8_t type;
    uint8_t unk1b[0x1c5];
    VirtualThing subObject;
};

struct GlobalThing {
    uint8_t unk00[0x14];
    uint32_t value;
};

extern Player* pPlayer_2;
extern GlobalThing* PipboyDusty_pForm;

uint32_t TESObjectREFR_GetPipboyObject(void* arg);

uint8_t PipboyStatusData_IsObjectPipboy(void* arg, Object* object)
{
    uint32_t kind = TESObjectREFR_GetPipboyObject(pPlayer_2);

    if (object->type != 0x1d)
        return 0;
    if (!object->subObject.unk38(kind))
        return 0;

    return object->value != PipboyDusty_pForm->value;
}
}   // namespace ns_PipboyStatusData_IsObjectPipboy

// @f4 0x140c45ea0
namespace ns_PipboyStatusData_IsObjectPipboy_BIPED_OBJECT {
struct VirtualInterface
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual bool unknown038(int value);
};

struct Object
{
    uint8_t unknown000[0x14];
    uint32_t unknown014;
    uint8_t unknown018[2];
    uint8_t unknown01a;
    uint8_t unknown01b[0x1c5];
    VirtualInterface unknown1e0;
};

struct GlobalData
{
    uint8_t unknown000[0x14];
    uint32_t unknown014;
};

extern GlobalData* PipboyDusty_pForm;

uint8_t PipboyStatusData_IsObjectPipboy_BIPED_OBJECT(void* context, Object* object, int value)
{
    if (object->unknown01a != 0x1d)
        return false;
    if (!object->unknown1e0.unknown038(value))
        return false;
    return object->unknown014 != PipboyDusty_pForm->unknown014;
}
}   // namespace ns_PipboyStatusData_IsObjectPipboy_BIPED_OBJECT

// @f4 0x140c45ef0
namespace ns_PipboyStatusData_IsInAnimation {
class TESObjectREFR;

template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiHandle(arHandle.uiHandle) {}

    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
};

class BGSSynchronizedAnimationManager {
public:
    bool IsReferenceInSynchronizedScene(BSPointerHandle<TESObjectREFR> aRef) const;
};

class PlayerCharacter {
public:
    bool GetUnderAIControl();

    // src: CommonLibF4 Actor.h, Actor::BOOL_FLAGS and ActorState::interactingState
    bool IsGettingOnOffMount() const { return (uiFlags & (1u << 3)) != 0; }
    enum INTERACTING_STATE : unsigned int { kNotInteracting, kWaitingToInteract, kInteracting, kWaitingToStopInteracting };

    char pad000[0x134];
    unsigned int : 18;
    INTERACTING_STATE interactingState : 2;
    char pad138[0x43C - 0x138];
    unsigned int uiFlags;
};

class PipboyManager {
public:
    // src: CommonLibF4 PipboyManager.h
    char pad000[0x1A8];
    int loweringReason;
    char pad1AC[0x1C6 - 0x1AC];
    bool pipboyOpening;
    bool pipboyClosing;
};

extern NiPointer<PlayerCharacter> pPlayer_2;
extern BSPointerHandle<TESObjectREFR> hPlayer_2;
extern BGSSynchronizedAnimationManager* BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager;
extern PipboyManager* BSTSingletonSDMBase_pinstanceS_PipboyManager;

class PipboyStatusData {
    bool IsInAnimation() const;
};

// src: PC_PDB_2019 0x140c45ef0
bool PipboyStatusData::IsInAnimation() const
{
    if (!pPlayer_2) {
        return false;
    }
    if (pPlayer_2->IsGettingOnOffMount()
            || BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager->IsReferenceInSynchronizedScene(hPlayer_2)
            || pPlayer_2->GetUnderAIControl()
            || pPlayer_2->interactingState == PlayerCharacter::kWaitingToInteract
            || pPlayer_2->interactingState == PlayerCharacter::kWaitingToStopInteracting
            || BSTSingletonSDMBase_pinstanceS_PipboyManager->pipboyOpening || BSTSingletonSDMBase_pinstanceS_PipboyManager->pipboyClosing || BSTSingletonSDMBase_pinstanceS_PipboyManager->loweringReason != 0) {
        return true;
    }
    return false;
}
}   // namespace ns_PipboyStatusData_IsInAnimation

// @f4 0x140c45fe0
namespace ns_PipboyStatusData_lambda_bf5eea74_operator_call {
extern char* PipboyDusty_pForm;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t PipboyStatusData_lambda_bf5eea74_operator_call(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x8));
    uint8_t value3 = *reinterpret_cast<uint8_t*>((value1 + 0x1A));
    uint32_t value4 = *reinterpret_cast<uint32_t*>(value2);
    if (value3 == 0x1D) {
        char* value5 = *reinterpret_cast<char**>((value1 + 0x1E0));
        uint8_t result6 = (*reinterpret_cast<uint8_t (***)(char*, uint32_t)>((value1 + 0x1E0)))[7]((value1 + 0x1E0), value4);
        if (result6 != 0) {
            char* value7 = PipboyDusty_pForm;
            uint32_t value8 = *reinterpret_cast<uint32_t*>((value7 + 0x14));
            uint32_t value9 = *reinterpret_cast<uint32_t*>((value1 + 0x14));
            if (value9 != value8) {
                char* value10 = *reinterpret_cast<char**>((arg0 + 0x10));
                *reinterpret_cast<uint8_t*>(value10) = 1;
                return 0;
            }
            return 1;
        }
    }
    return 1;
}
}   // namespace ns_PipboyStatusData_lambda_bf5eea74_operator_call

// @f4 0x140c46060
namespace ns_PipboyStatusData_lambda_565ac508_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool PipboyStatusData_lambda_565ac508_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_PipboyStatusData_lambda_565ac508_operator_call

// @f4 0x140c460e0
namespace ns_PipboyStatusData_lambda_696ff3c3_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool PipboyStatusData_lambda_696ff3c3_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_PipboyStatusData_lambda_696ff3c3_operator_call

// @f4 0x140c46160
namespace ns_PipboyStatusData_lambda_996e1f85_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_Streamer_RescheduleEntry_BSShaderData(void* apList, void* apObject, unsigned int auiValue);

bool PipboyStatusData_lambda_996e1f85_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSShaderData(BSTSingletonSDMBase_pinstanceS_BSMaterialDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_PipboyStatusData_lambda_996e1f85_operator_call

// @f4 0x140c461e0
namespace ns_PipboyStatusData_lambda_36f178c1_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool PipboyStatusData_lambda_36f178c1_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_PipboyStatusData_lambda_36f178c1_operator_call

// @f4 0x140c46260
namespace ns_PipboyStatusData_lambda_04328f16_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool PipboyStatusData_lambda_04328f16_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_PipboyStatusData_lambda_04328f16_operator_call

// @f4 0x140c462d0
namespace ns_PipboyStatusData_lambda_a8deb537_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyStatusData_lambda_a8deb537_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_PipboyStatusData_lambda_a8deb537_operator_call

// @f4 0x140c46320
namespace ns_PipboyStatusData_lambda_a8deb537_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyStatusData_lambda_a8deb537_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_PipboyStatusData_lambda_a8deb537_helper_func_cdecl

// @f4 0x140c46380
namespace ns_PipboyStatusData_lambda_12a18adb_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool PipboyStatusData_lambda_12a18adb_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, handle);
    return true;
}
}   // namespace ns_PipboyStatusData_lambda_12a18adb_operator_call

// @f4 0x140c463a0
namespace ns_PipboyStatusData_lambda_12a18adb_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool PipboyStatusData_lambda_12a18adb_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, sink);
    return true;
}
}   // namespace ns_PipboyStatusData_lambda_12a18adb_helper_func_cdecl

// @f4 0x140c463d0
namespace ns_PipboyStatusData_lambda_604bea3b_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool PipboyStatusData_lambda_604bea3b_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, handle);
    return true;
}
}   // namespace ns_PipboyStatusData_lambda_604bea3b_operator_call

// @f4 0x140c463f0
namespace ns_PipboyStatusData_lambda_604bea3b_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool PipboyStatusData_lambda_604bea3b_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, sink);
    return true;
}
}   // namespace ns_PipboyStatusData_lambda_604bea3b_helper_func_cdecl

// @f4 0x140c46440
namespace ns_PipboyStatusData_lambda_e10f84fe_operator_call {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

// src: PDB 1.10.155 - BSResource::Entry ref-count control word
struct ResourceEntryCtrl {
    volatile unsigned int Value;  // offset 0x0c in ResourceEntry
};

// src: PDB 1.10.155 - BSResource::Entry<...>
struct ResourceEntry {
    char pad0[0x0c];
    ResourceEntryCtrl Ctrl;
};

// src: PDB 1.10.155 - BSResource::EntryDBBase<...>::ForceLoadEntry
extern "C" void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* dbBase, ResourceEntry* entry);

// src: PDB 1.10.155 - <lambda_e10f84fe9d4a90297b44bf737a28d2ec>::operator()
char PipboyStatusData_lambda_e10f84fe_operator_call(void* aHandle, ResourceEntry** a2)
{
    ResourceEntry* entry = *a2;
    unsigned __int64 instance = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    unsigned int state = entry->Ctrl.Value & 0x70000000u;
    state += 0xF0000000u;
    if ((state & 0xEFFFFFFFu) == 0) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB((void*)(instance + 0x100), entry);
        (void)entry->Ctrl.Value;
    }
    return 1;
}
}   // namespace ns_PipboyStatusData_lambda_e10f84fe_operator_call

// @f4 0x140c46490
namespace ns_PipboyStatusData_lambda_e10f84fe_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyStatusData_lambda_e10f84fe_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_PipboyStatusData_lambda_e10f84fe_helper_func_cdecl

// @f4 0x140c46510
namespace ns_PipboyStatusData_lambda_6e70976e_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PipboyStatusData_lambda_6e70976e_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_PipboyStatusData_lambda_6e70976e_operator_call

// @f4 0x140c46530
namespace ns_PipboyStatusData_lambda_6e70976e_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool PipboyStatusData_lambda_6e70976e_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, sink);
    return true;
}
}   // namespace ns_PipboyStatusData_lambda_6e70976e_helper_func_cdecl

// @f4 0x140c46580
namespace ns_PipboyStatusData_lambda_95757d19_operator_call {
// Interface embedded in the form at +0x1E0; slot 7 tests a count against it.
struct CountTester
{
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual bool AcceptsCount(uint32_t a_count);
};

struct Form
{
	uint8_t  unk000[0x14];
	uint32_t formID;    // 014
	uint8_t  unk018[0x2];
	uint8_t  formType;  // 01A
	uint8_t  unk01B[0x1E0 - 0x1B];
	CountTester tester; // 1E0
};

extern Form* PipboyDusty_pForm;

struct CountExtra
{
	uint8_t  unk00[0x20];
	uint32_t count;  // 20
};

struct InventoryEntry
{
	uint32_t count;  // 00
	Form*    object; // 08
};

struct CurrentItem
{
	void Set(uint32_t a_count, Form* a_object)
	{
		object = a_object;
		if (extra)
			extra->count = a_count < 1 ? 1 : a_count;
	}

	Form*       object;  // 00
	CountExtra* extra;   // 08
};

struct SearchState
{
	void*     unk00;          // 00
	uint32_t* requiredCount;  // 08
	bool*     found;          // 10
};

struct FindItemFunctor
{
	uint32_t operator()(InventoryEntry* a_entry);

	CurrentItem* current;  // 00
	SearchState* state;    // 08
};

uint32_t FindItemFunctor::operator()(InventoryEntry* a_entry)
{
	uint32_t result = 1;
	if (a_entry) {
		current->Set(a_entry->count, a_entry->object);

		Form* form = current->object;
		SearchState* search = state;
		uint32_t required = *search->requiredCount;
		if (form->formType == 0x1D && form->tester.AcceptsCount(required) &&
			form->formID != PipboyDusty_pForm->formID) {
			*search->found = true;
			result = 0;
		}
	}
	return result;
}
}   // namespace ns_PipboyStatusData_lambda_95757d19_operator_call

// @f4 0x140c46630
namespace ns_PipboyArray_CreateElement_float {
struct Result1;

struct Result1
{
	void** pVtable;
	char pad08[0x10];
	float f18;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* PipboyPrimitiveValue_float_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void PipboyValue_ctor(Result1*, unsigned __int64);
void PipboyArray_AddElement(unsigned __int64, Result1*);

Result1* PipboyArray_CreateElement_float(unsigned __int64 auiArg0, float afArg1)
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x20, 0, false));
	Result1* v0;
	if (r1)
	{
	PipboyValue_ctor(r1, auiArg0);
	r1->pVtable = PipboyPrimitiveValue_float_vftable;
	r1->f18 = afArg1;
	v0 = r1;
	}
	else
	{
	v0 = 0;
	}
	PipboyArray_AddElement(auiArg0, v0);
	return v0;
}
}   // namespace ns_PipboyArray_CreateElement_float

// @f4 0x140c466c0
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bf5eea74 {
// addr: 0x140c466c0
// src: Fallout4 PC_PDB_2019 0x140c466c0 BSTArray ForEach over inventory items

struct ActorValueOwner
{
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06();
    virtual bool Check(unsigned int id);
};

struct Form
{
    char pad00[0x14];
    uint32_t formID;            // 0x14
    char pad18[2];
    uint8_t formType;           // 0x1a
    char pad1b[0x1e0 - 0x1b];
    ActorValueOwner owner;    // 0x1e0
};

struct Item
{
    Form* object;
    void* stack;
};

struct Singleton { char pad[0x14]; uint32_t formID; };
extern Singleton* PipboyDusty_pForm;

struct Functor
{
    void* pad0;
    const uint32_t* pID;        // 0x08
    bool* pFound;               // 0x10
    bool operator()(Item& item) const
    {
        Form* form = item.object;
        uint32_t id = *pID;
        if (form->formType == 0x1d && form->owner.Check(id) && form->formID != PipboyDusty_pForm->formID)
        {
            *pFound = true;
            return false;
        }
        return true;
    }
};

struct ItemArray
{
    Item* data;       // 0x00
    char pad08[8];
    uint32_t count;             // 0x10

    Item* begin() const { return count ? data : 0; }
    Item* end() const { return count ? data + count : 0; }
    int BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bf5eea74(const Functor& functor) const;
};

int ItemArray::BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bf5eea74(const Functor& functor) const
{
    Item* it = count == 0 ? 0 : data;
    Item* last = count == 0 ? 0 : data + count;
    int r = 1;
    for (; it != last; ++it)
    {
        if (!functor(*it))
        {
            r = 0;
            break;
        }
    }
    return r;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bf5eea74

// @f4 0x140c46780
namespace ns_BGSInventoryList_ForEach_lambda_bf5eea74 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_bf5eea74(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bf5eea74(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bf5eea74 on the items under the read lock.
void Collection::BGSInventoryList_ForEach_lambda_bf5eea74(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bf5eea74(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_bf5eea74

// @f4 0x140c467d0
namespace ns_TESContainer_ForEachContainerObject_lambda_95757d19 {
namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// The part of a holotape/terminal-like object that says whether it is available at a given rank.
class AvailabilityComponent
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual bool IsAvailable(uint32_t auiValue);
};

class TESBoundObject
{
public:
    uint8_t GetFormType() const { return cFormType; }
    uint32_t GetFormID() const { return iFormID; }

    uint8_t formHeader[0x14];
    uint32_t iFormID;
    uint8_t formFlags[2];
    uint8_t cFormType;
    uint8_t objectData[0x1c5];
    AvailabilityComponent kAvailability;
};

extern TESBoundObject* PipboyDusty_pForm;

struct ContainerObject
{
    uint32_t i;
    TESBoundObject* pObj;
};

// One stack of an inventory item.
struct InventoryStack
{
    void SetCount(uint32_t auiCount) { uiCount = auiCount; }

    uint8_t stackHeader[0x20];
    uint32_t uiCount;
};

struct InventoryItem
{
    void Set(TESBoundObject* apObject, uint32_t auiCount)
    {
        pObject = apObject;
        if (pStackData)
            pStackData->SetCount(auiCount < 1 ? 1 : auiCount);
    }

    TESBoundObject* pObject;
    InventoryStack* pStackData;
};

inline bool IsOtherAvailableObject(const TESBoundObject* apObject, uint32_t auiValue)
{
    return apObject->GetFormType() == 0x1d && const_cast<TESBoundObject*>(apObject)->kAvailability.IsAvailable(auiValue) &&
           apObject->GetFormID() != PipboyDusty_pForm->GetFormID();
}

// Stops at the first item that is available at the captured value and is not the excluded object.
struct FindAvailableItemFunctor
{
    BSContainer::ForEachResult operator()(InventoryItem& arItem) const
    {
        const TESBoundObject* pObject = arItem.pObject;
        if (IsOtherAvailableObject(pObject, *pValue))
        {
            *pFound = true;
            return BSContainer::kStop;
        }
        return BSContainer::kContinue;
    }

    void* pOwner;
    uint32_t* pValue;
    bool* pFound;
};

// Turns each container entry into a temporary inventory item and hands it to the item functor.
struct ContainerObjectFunctor
{
    BSContainer::ForEachResult operator()(ContainerObject& arObject) const
    {
        pItem->Set(arObject.pObj, arObject.i);
        return (*pItemFunctor)(*pItem);
    }

    InventoryItem* pItem;
    const FindAvailableItemFunctor* pItemFunctor;
};

class TESContainer
{
public:
    BSContainer::ForEachResult ForEachContainerObject(const ContainerObjectFunctor& arFunc);

    void* pComponentVtable;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

// TESContainer::ForEachContainerObject for the functor above.
BSContainer::ForEachResult TESContainer::ForEachContainerObject(const ContainerObjectFunctor& arFunc)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (uint32_t i = 0; i < uiNumContainerObjects; ++i)
    {
        ContainerObject* pObject = pContainerObjectsA[i];
        BSContainer::ForEachResult eObjectResult = BSContainer::kContinue;
        if (pObject)
            eObjectResult = arFunc(*pObject);
        eResult = eObjectResult;
        if (eObjectResult != BSContainer::kContinue)
            i = uiNumContainerObjects;
    }
    return eResult;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_95757d19

// @f4 0x140c46998
namespace ns_PipboyStatusData_vector_deleting_dtor {
struct PipboyStatusDataPrimaryBase {
    virtual ~PipboyStatusDataPrimaryBase();
    char pad[0x90];
};

struct PipboyStatusDataSecondaryBase {
    virtual ~PipboyStatusDataSecondaryBase();
};

class PipboyStatusData : public PipboyStatusDataPrimaryBase, public PipboyStatusDataSecondaryBase {
public:
    // src: RTTI 0x140c46998
    virtual ~PipboyStatusData();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<PipboyStatusData>();
}   // namespace ns_PipboyStatusData_vector_deleting_dtor

// @f4 0x140c469a4
namespace ns_PipboyStatusData_vector_deleting_dtor_2 {
struct PipboyStatusDataPrimaryBase {
    virtual ~PipboyStatusDataPrimaryBase();
    char pad[0x98];
};

struct PipboyStatusDataSecondaryBase {
    virtual ~PipboyStatusDataSecondaryBase();
};

class PipboyStatusData : public PipboyStatusDataPrimaryBase, public PipboyStatusDataSecondaryBase {
public:
    // src: RTTI 0x140c469a4
    virtual ~PipboyStatusData();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<PipboyStatusData>();
}   // namespace ns_PipboyStatusData_vector_deleting_dtor_2

// @f4 0x140c469b0
namespace ns_PipboyStatusData_vector_deleting_dtor_3 {
struct PipboyStatusDataPrimaryBase {
    virtual ~PipboyStatusDataPrimaryBase();
    char pad[0xa0];
};

struct PipboyStatusDataSecondaryBase {
    virtual ~PipboyStatusDataSecondaryBase();
};

class PipboyStatusData : public PipboyStatusDataPrimaryBase, public PipboyStatusDataSecondaryBase {
public:
    // src: RTTI 0x140c469b0
    virtual ~PipboyStatusData();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<PipboyStatusData>();
}   // namespace ns_PipboyStatusData_vector_deleting_dtor_3

// @f4 0x140c469bc
namespace ns_PipboyStatusData_vector_deleting_dtor_4 {
struct PipboyStatusDataPrimaryBase {
    virtual ~PipboyStatusDataPrimaryBase();
    char pad[0xa8];
};

struct PipboyStatusDataSecondaryBase {
    virtual ~PipboyStatusDataSecondaryBase();
};

class PipboyStatusData : public PipboyStatusDataPrimaryBase, public PipboyStatusDataSecondaryBase {
public:
    // src: RTTI 0x140c469bc
    virtual ~PipboyStatusData();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<PipboyStatusData>();
}   // namespace ns_PipboyStatusData_vector_deleting_dtor_4

// @f4 0x140c469c8
namespace ns_PipboyStatusData_vector_deleting_dtor_5 {
// src: RTTI and constructor signature for PipboyDataGroup
class PipboyThrottleManager;
class PipboyValue;
struct PipboyValueChangedEvent;
namespace LoadingStatusChanged { struct Event; }

// src: reasoned partial layout of the primary group and preceding event sinks.
class PipboyDataGroup
{
public:
    virtual ~PipboyDataGroup();

    struct CriticalSection
    {
        void* debugInfo;
        long lockCount;
        long recursionCount;
        void* owningThread;
        void* lockSemaphore;
        uintptr_t spinCount;
    };

    CriticalSection lock;
    PipboyThrottleManager* throttleManager;
    PipboyValue* root;
    BSTEventSource<PipboyValueChangedEvent> changes;
    const void* playerLifeStateChangedVtable;
    const void* playerInDialogueChangedVtable;
    const void* menuOpenCloseVtable;
    const void* inventoryListVtable;
};

// src: RTTI PipboyStatusData. Only the sink whose destructor is being
// adjusted needs a virtual destructor in this view of the base classes.
class PipboyStatusData : public PipboyDataGroup, public BSTEventSink<LoadingStatusChanged::Event>
{
public:
    virtual ~PipboyStatusData();
};

// src: RTTI PipboyStatusData
PipboyStatusData::~PipboyStatusData()
{
}
}   // namespace ns_PipboyStatusData_vector_deleting_dtor_5

// @f4 0x140c469d4
namespace ns_PipboyStatusData_vector_deleting_dtor_6 {
// src: RTTI PipboyStatusData, secondary event sink
namespace VATSEvents {
    struct ModeChange;
}

// src: reasoned from the position of the secondary base.
// Only the extent of the preceding subobjects is known here.
class PipboyStatusPrimary
{
public:
    virtual ~PipboyStatusPrimary();

private:
    std::aligned_storage<0xC0 - sizeof(void*), 8>::type state;
};

class PipboyStatusData :
    public PipboyStatusPrimary,
    public BSTEventSink<VATSEvents::ModeChange>
{
public:
    virtual ~PipboyStatusData();
};

// src: RTTI PipboyStatusData, deleting destructor for the event sink
PipboyStatusData::~PipboyStatusData()
{
}
}   // namespace ns_PipboyStatusData_vector_deleting_dtor_6

// @f4 0x140c469e0
namespace ns_PipboyStatusData_vector_deleting_dtor_7 {
struct PipboyStatusDataPrimaryBase {
    virtual ~PipboyStatusDataPrimaryBase();
    char pad[0xc0];
};

struct PipboyStatusDataSecondaryBase {
    virtual ~PipboyStatusDataSecondaryBase();
};

class PipboyStatusData : public PipboyStatusDataPrimaryBase, public PipboyStatusDataSecondaryBase {
public:
    // src: RTTI 0x140c469e0
    virtual ~PipboyStatusData();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<PipboyStatusData>();
}   // namespace ns_PipboyStatusData_vector_deleting_dtor_7

// @f4 0x140c469f0
namespace ns_PipboyStatusData_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class PipboyStatusData;

void PipboyStatusData_dtor(PipboyStatusData* object);  // PipboyStatusData's destructor

// src: RTTI (slot 0 of PipboyStatusData's vtable, .?AVPipboyStatusData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyStatusData* object, unsigned int flags)
{
    PipboyStatusData_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_PipboyStatusData_scalar_deleting_dtor

// @f4 0x142a93690
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyStatusData {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyStatusData();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyStatusData() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyStatusData);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyStatusData

// @f4 0x142a936c0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PipboyStatusData {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PipboyStatusData()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PipboyStatusData

// @f4 0x142a936d0
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_PipboyStatusData {
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_PipboyStatusData

// @f4 0x142a93720
namespace ns_init_PipboyStatusData_IsDataUnavailableKeySC {
class BSFixedString;

extern BSFixedString PipboyStatusData_IsDataUnavailableKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyStatusData_IsDataUnavailableKeySC();

// src: The initializer's string literal supplies the name.
void InitializeIsDataUnavailableFixedString()
{
    BSFixedString_ctor_char(&PipboyStatusData_IsDataUnavailableKeySC, "IsDataUnavailable");
    atexit_atonexit(atexit_PipboyStatusData_IsDataUnavailableKeySC);
}
}   // namespace ns_init_PipboyStatusData_IsDataUnavailableKeySC

// @f4 0x142a93750
namespace ns_init_PipboyStatusData_IsInAnimationKeySC {
class BSFixedString;

extern BSFixedString PipboyStatusData_IsInAnimationKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyStatusData_IsInAnimationKeySC();

// src: The initializer's string literal supplies the name.
void InitializeIsInAnimationFixedString()
{
    BSFixedString_ctor_char(&PipboyStatusData_IsInAnimationKeySC, "IsInAnimation");
    atexit_atonexit(atexit_PipboyStatusData_IsInAnimationKeySC);
}
}   // namespace ns_init_PipboyStatusData_IsInAnimationKeySC

// @f4 0x142a93780
namespace ns_init_PipboyStatusData_IsInAutoVanityKeySC {
class BSFixedString;

extern BSFixedString PipboyStatusData_IsInAutoVanityKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyStatusData_IsInAutoVanityKeySC();

// src: The initializer's string literal supplies the name.
void InitializeIsInAutoVanityFixedString()
{
    BSFixedString_ctor_char(&PipboyStatusData_IsInAutoVanityKeySC, "IsInAutoVanity");
    atexit_atonexit(atexit_PipboyStatusData_IsInAutoVanityKeySC);
}
}   // namespace ns_init_PipboyStatusData_IsInAutoVanityKeySC

// @f4 0x142a937b0
namespace ns_init_PipboyStatusData_IsInVatsKeySC {
class BSFixedString;

extern BSFixedString PipboyStatusData_IsInVatsKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyStatusData_IsInVatsKeySC();

// src: The initializer's string literal supplies the name.
void InitializeIsInVatsFixedString()
{
    BSFixedString_ctor_char(&PipboyStatusData_IsInVatsKeySC, "IsInVats");
    atexit_atonexit(atexit_PipboyStatusData_IsInVatsKeySC);
}
}   // namespace ns_init_PipboyStatusData_IsInVatsKeySC

// @f4 0x142a937e0
namespace ns_init_PipboyStatusData_IsInVatsPlaybackKeySC {
class BSFixedString;

extern BSFixedString PipboyStatusData_IsInVatsPlaybackKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyStatusData_IsInVatsPlaybackKeySC();

// src: The initializer's string literal supplies the name.
void InitializeIsInVatsPlaybackFixedString()
{
    BSFixedString_ctor_char(&PipboyStatusData_IsInVatsPlaybackKeySC, "IsInVatsPlayback");
    atexit_atonexit(atexit_PipboyStatusData_IsInVatsPlaybackKeySC);
}
}   // namespace ns_init_PipboyStatusData_IsInVatsPlaybackKeySC

// @f4 0x142a93810
namespace ns_init_PipboyStatusData_IsLoadingKeySC {
class BSFixedString;

extern BSFixedString PipboyStatusData_IsLoadingKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyStatusData_IsLoadingKeySC();

// src: The initializer's string literal supplies the name.
void InitializeIsLoadingFixedString()
{
    BSFixedString_ctor_char(&PipboyStatusData_IsLoadingKeySC, "IsLoading");
    atexit_atonexit(atexit_PipboyStatusData_IsLoadingKeySC);
}
}   // namespace ns_init_PipboyStatusData_IsLoadingKeySC

// @f4 0x142a93840
namespace ns_init_PipboyStatusData_IsMenuOpenKeySC {
class BSFixedString;

extern BSFixedString PipboyStatusData_IsMenuOpenKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyStatusData_IsMenuOpenKeySC();

// src: The initializer's string literal supplies the name.
void InitializeIsMenuOpenFixedString()
{
    BSFixedString_ctor_char(&PipboyStatusData_IsMenuOpenKeySC, "IsMenuOpen");
    atexit_atonexit(atexit_PipboyStatusData_IsMenuOpenKeySC);
}
}   // namespace ns_init_PipboyStatusData_IsMenuOpenKeySC

// @f4 0x142a93870
namespace ns_init_PipboyStatusData_IsPipboyNotEquippedKeySC {
class BSFixedString;

extern BSFixedString PipboyStatusData_IsPipboyNotEquippedKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyStatusData_IsPipboyNotEquippedKeySC();

// src: The initializer's string literal supplies the name.
void InitializeIsPipboyNotEquippedFixedString()
{
    BSFixedString_ctor_char(&PipboyStatusData_IsPipboyNotEquippedKeySC, "IsPipboyNotEquipped");
    atexit_atonexit(atexit_PipboyStatusData_IsPipboyNotEquippedKeySC);
}
}   // namespace ns_init_PipboyStatusData_IsPipboyNotEquippedKeySC

// @f4 0x142a938a0
namespace ns_init_PipboyStatusData_IsPlayerDeadKeySC {
class BSFixedString;

extern BSFixedString PipboyStatusData_IsPlayerDeadKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyStatusData_IsPlayerDeadKeySC();

// src: The initializer's string literal supplies the name.
void InitializeIsPlayerDeadFixedString()
{
    BSFixedString_ctor_char(&PipboyStatusData_IsPlayerDeadKeySC, "IsPlayerDead");
    atexit_atonexit(atexit_PipboyStatusData_IsPlayerDeadKeySC);
}
}   // namespace ns_init_PipboyStatusData_IsPlayerDeadKeySC

// @f4 0x142a938d0
namespace ns_init_PipboyStatusData_IsPlayerInDialogueKeySC {
class BSFixedString;

extern BSFixedString PipboyStatusData_IsPlayerInDialogueKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyStatusData_IsPlayerInDialogueKeySC();

// src: The initializer's string literal supplies the name.
void InitializeIsPlayerInDialogueFixedString()
{
    BSFixedString_ctor_char(&PipboyStatusData_IsPlayerInDialogueKeySC, "IsPlayerInDialogue");
    atexit_atonexit(atexit_PipboyStatusData_IsPlayerInDialogueKeySC);
}
}   // namespace ns_init_PipboyStatusData_IsPlayerInDialogueKeySC

// @f4 0x142a93900
namespace ns_init_PipboyStatusData_IsPlayerMovementLockedSC {
class BSFixedString;

extern BSFixedString PipboyStatusData_IsPlayerMovementLockedSC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyStatusData_IsPlayerMovementLockedSC();

// src: The initializer's string literal supplies the name.
void InitializeIsPlayerMovementLockedFixedString()
{
    BSFixedString_ctor_char(&PipboyStatusData_IsPlayerMovementLockedSC, "IsPlayerMovementLocked");
    atexit_atonexit(atexit_PipboyStatusData_IsPlayerMovementLockedSC);
}
}   // namespace ns_init_PipboyStatusData_IsPlayerMovementLockedSC

// @f4 0x142a93930
namespace ns_init_PipboyStatusData_IsPlayerPipboyLockedSC {
struct FixedString
{
    const char* text;
};

extern FixedString PipboyStatusData_IsPlayerPipboyLockedSC;
void BSFixedString_ctor_char(FixedString* destination, const char* text);
void atexit_PipboyStatusData_IsPlayerPipboyLockedSC();
int atexit_atonexit(void (*cleanup)());

void init_PipboyStatusData_IsPlayerPipboyLockedSC()
{
    BSFixedString_ctor_char(&PipboyStatusData_IsPlayerPipboyLockedSC, "IsPlayerPipboyLocked");
    atexit_atonexit(atexit_PipboyStatusData_IsPlayerPipboyLockedSC);
}
}   // namespace ns_init_PipboyStatusData_IsPlayerPipboyLockedSC

// @f4 0x142a939b0
namespace ns_init_PipboyStatusData_MinigameFormIdArrayKeySC {
class BSFixedString;

extern BSFixedString PipboyStatusData_MinigameFormIdArrayKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyStatusData_MinigameFormIdArrayKeySC();

// src: The initializer's string literal supplies the name.
void InitializeMinigameFormIdsFixedString()
{
    BSFixedString_ctor_char(&PipboyStatusData_MinigameFormIdArrayKeySC, "MinigameFormIds");
    atexit_atonexit(atexit_PipboyStatusData_MinigameFormIdArrayKeySC);
}
}   // namespace ns_init_PipboyStatusData_MinigameFormIdArrayKeySC

// @f4 0x142a939e0
namespace ns_init_PipboyStatusData_PipboyEffectColorKeySC {
class BSFixedString;

extern BSFixedString PipboyStatusData_PipboyEffectColorKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyStatusData_PipboyEffectColorKeySC();

// src: The initializer's string literal supplies the name.
void InitializeEffectColorFixedString()
{
    BSFixedString_ctor_char(&PipboyStatusData_PipboyEffectColorKeySC, "EffectColor");
    atexit_atonexit(atexit_PipboyStatusData_PipboyEffectColorKeySC);
}
}   // namespace ns_init_PipboyStatusData_PipboyEffectColorKeySC

// @f4 0x142a93a10
namespace ns_init_DEG_15_PipboyStatusData {
extern float DEG_1_PipboyStatusData;
extern float real_41700000;
extern float DEG_15_PipboyStatusData;

void init_DEG_15_PipboyStatusData()
{
	DEG_15_PipboyStatusData = real_41700000 * DEG_1_PipboyStatusData;
}
}   // namespace ns_init_DEG_15_PipboyStatusData

// @f4 0x142a93a30
namespace ns_init_DEG_1_PipboyStatusData {
extern float DEG_TO_RAD_PipboyStatusData;
extern float DEG_1_PipboyStatusData;

void init_DEG_1_PipboyStatusData()
{
    DEG_1_PipboyStatusData = DEG_TO_RAD_PipboyStatusData;
}
}   // namespace ns_init_DEG_1_PipboyStatusData

// @f4 0x142a93a50
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_PipboyStatusData {
extern unsigned char EmptyIdentifierSC_PipboyStatusData[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PipboyStatusData()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_PipboyStatusData, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_PipboyStatusData

// @f4 0x142a93a60
namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboyStatusData {
extern float fHk2BSScaleSC_PipboyStatusData;
extern float fBS2HkScaleSC_PipboyStatusData;

float init_bhkConvert_fBS2HkScaleSC_PipboyStatusData()
{
    fBS2HkScaleSC_PipboyStatusData = 1.0f / fHk2BSScaleSC_PipboyStatusData;
    return 1.0f / fHk2BSScaleSC_PipboyStatusData;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboyStatusData

// @f4 0x142a93a80
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyStatusData {
extern float DEG_15_PipboyStatusData;
extern float fMaxAngleToConsiderForwardC_PipboyStatusData;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyStatusData()
{
    fMaxAngleToConsiderForwardC_PipboyStatusData = DEG_15_PipboyStatusData;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyStatusData

// @f4 0x142a93aa0
namespace ns_init_Movement_Constants_fSmallAngleS_PipboyStatusData {
extern float DEG_1_PipboyStatusData;
extern float fSmallAngleS_PipboyStatusData;

void init_Movement_Constants_fSmallAngleS_PipboyStatusData()
{
    fSmallAngleS_PipboyStatusData = DEG_1_PipboyStatusData;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PipboyStatusData

// @f4 0x142a93ac0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboyStatusData {
extern float DEG_1_PipboyStatusData;
extern float fSmallAngleSpeedS_PipboyStatusData;

void init_Movement_Constants_fSmallAngleSpeedS_PipboyStatusData()
{
    fSmallAngleSpeedS_PipboyStatusData = DEG_1_PipboyStatusData;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboyStatusData

// @f4 0x142a93ae0
namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboyStatusData {
extern float fBS2HkScaleSC_PipboyStatusData;
extern float vBS2HkScaleSC_PipboyStatusData;
extern float vBS2HkScaleSC_m128_f32_1_PipboyStatusData;
extern float vBS2HkScaleSC_m128_f32_2_PipboyStatusData;

void init_bhkConvert_vBS2HkScaleSC_PipboyStatusData()
{
	vBS2HkScaleSC_PipboyStatusData = fBS2HkScaleSC_PipboyStatusData;
	vBS2HkScaleSC_m128_f32_1_PipboyStatusData = fBS2HkScaleSC_PipboyStatusData;
	vBS2HkScaleSC_m128_f32_2_PipboyStatusData = fBS2HkScaleSC_PipboyStatusData;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboyStatusData

// @f4 0x142a93b10
namespace ns_init_bhkConvert_vHk2BSScaleSC_PipboyStatusData {
extern float fHk2BSScaleSC_PipboyStatusData;
extern float vHk2BSScaleSC_PipboyStatusData;
extern float vHk2BSScaleSC_m128_f32_1_PipboyStatusData;
extern float vHk2BSScaleSC_m128_f32_2_PipboyStatusData;

void init_bhkConvert_vHk2BSScaleSC_PipboyStatusData()
{
	vHk2BSScaleSC_PipboyStatusData = fHk2BSScaleSC_PipboyStatusData;
	vHk2BSScaleSC_m128_f32_1_PipboyStatusData = fHk2BSScaleSC_PipboyStatusData;
	vHk2BSScaleSC_m128_f32_2_PipboyStatusData = fHk2BSScaleSC_PipboyStatusData;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_PipboyStatusData

// @f4 0x142bd4390
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyStatusData {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyStatusData

// @f4 0x142bd43f0
namespace ns_atexit_PipboyStatusData_IsDataUnavailableKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatusData_IsDataUnavailableKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatusData_IsDataUnavailableKeySC() { BSFixedString_dtor(&PipboyStatusData_IsDataUnavailableKeySC); }
}   // namespace ns_atexit_PipboyStatusData_IsDataUnavailableKeySC

// @f4 0x142bd4400
namespace ns_atexit_PipboyStatusData_IsInAnimationKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatusData_IsInAnimationKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatusData_IsInAnimationKeySC() { BSFixedString_dtor(&PipboyStatusData_IsInAnimationKeySC); }
}   // namespace ns_atexit_PipboyStatusData_IsInAnimationKeySC

// @f4 0x142bd4410
namespace ns_atexit_PipboyStatusData_IsInAutoVanityKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatusData_IsInAutoVanityKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatusData_IsInAutoVanityKeySC() { BSFixedString_dtor(&PipboyStatusData_IsInAutoVanityKeySC); }
}   // namespace ns_atexit_PipboyStatusData_IsInAutoVanityKeySC

// @f4 0x142bd4420
namespace ns_atexit_PipboyStatusData_IsInVatsKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatusData_IsInVatsKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatusData_IsInVatsKeySC() { BSFixedString_dtor(&PipboyStatusData_IsInVatsKeySC); }
}   // namespace ns_atexit_PipboyStatusData_IsInVatsKeySC

// @f4 0x142bd4430
namespace ns_atexit_PipboyStatusData_IsInVatsPlaybackKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatusData_IsInVatsPlaybackKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatusData_IsInVatsPlaybackKeySC() { BSFixedString_dtor(&PipboyStatusData_IsInVatsPlaybackKeySC); }
}   // namespace ns_atexit_PipboyStatusData_IsInVatsPlaybackKeySC

// @f4 0x142bd4440
namespace ns_atexit_PipboyStatusData_IsLoadingKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatusData_IsLoadingKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatusData_IsLoadingKeySC() { BSFixedString_dtor(&PipboyStatusData_IsLoadingKeySC); }
}   // namespace ns_atexit_PipboyStatusData_IsLoadingKeySC

// @f4 0x142bd4450
namespace ns_atexit_PipboyStatusData_IsMenuOpenKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatusData_IsMenuOpenKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatusData_IsMenuOpenKeySC() { BSFixedString_dtor(&PipboyStatusData_IsMenuOpenKeySC); }
}   // namespace ns_atexit_PipboyStatusData_IsMenuOpenKeySC

// @f4 0x142bd4460
namespace ns_atexit_PipboyStatusData_IsPipboyNotEquippedKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatusData_IsPipboyNotEquippedKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatusData_IsPipboyNotEquippedKeySC() { BSFixedString_dtor(&PipboyStatusData_IsPipboyNotEquippedKeySC); }
}   // namespace ns_atexit_PipboyStatusData_IsPipboyNotEquippedKeySC

// @f4 0x142bd4470
namespace ns_atexit_PipboyStatusData_IsPlayerDeadKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatusData_IsPlayerDeadKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatusData_IsPlayerDeadKeySC() { BSFixedString_dtor(&PipboyStatusData_IsPlayerDeadKeySC); }
}   // namespace ns_atexit_PipboyStatusData_IsPlayerDeadKeySC

// @f4 0x142bd4480
namespace ns_atexit_PipboyStatusData_IsPlayerInDialogueKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatusData_IsPlayerInDialogueKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatusData_IsPlayerInDialogueKeySC() { BSFixedString_dtor(&PipboyStatusData_IsPlayerInDialogueKeySC); }
}   // namespace ns_atexit_PipboyStatusData_IsPlayerInDialogueKeySC

// @f4 0x142bd4490
namespace ns_atexit_PipboyStatusData_IsPlayerMovementLockedSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatusData_IsPlayerMovementLockedSC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatusData_IsPlayerMovementLockedSC() { BSFixedString_dtor(&PipboyStatusData_IsPlayerMovementLockedSC); }
}   // namespace ns_atexit_PipboyStatusData_IsPlayerMovementLockedSC

// @f4 0x142bd44a0
namespace ns_atexit_PipboyStatusData_IsPlayerPipboyLockedSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatusData_IsPlayerPipboyLockedSC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatusData_IsPlayerPipboyLockedSC() { BSFixedString_dtor(&PipboyStatusData_IsPlayerPipboyLockedSC); }
}   // namespace ns_atexit_PipboyStatusData_IsPlayerPipboyLockedSC

// @f4 0x142bd4500
namespace ns_atexit_PipboyStatusData_MinigameFormIdArrayKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatusData_MinigameFormIdArrayKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatusData_MinigameFormIdArrayKeySC() { BSFixedString_dtor(&PipboyStatusData_MinigameFormIdArrayKeySC); }
}   // namespace ns_atexit_PipboyStatusData_MinigameFormIdArrayKeySC

// @f4 0x142bd4510
namespace ns_atexit_PipboyStatusData_PipboyEffectColorKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatusData_PipboyEffectColorKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatusData_PipboyEffectColorKeySC() { BSFixedString_dtor(&PipboyStatusData_PipboyEffectColorKeySC); }
}   // namespace ns_atexit_PipboyStatusData_PipboyEffectColorKeySC
