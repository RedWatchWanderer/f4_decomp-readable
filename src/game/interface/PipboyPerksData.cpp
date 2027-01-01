// Functions of game/interface/PipboyPerksData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <atomic>
#include "BSTEventSource.h"
#include <windows.h>
#include "MemoryManager.h"
#include <intrin.h>
#include "shared/BlockTree.h"
#include "shared/HandleEntry.h"
#include "shared/HandleOwner.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "shared/TreeBlock.h"
#include "BSTEventSink.h"
#include "NiPointer.h"
#include "shared/PipboyDataGroup.h"
#include "shared/PipboyValue.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"
#include "layout/BSTBTreePolicy_BGSPerk.h"

// @f4 0x140c332f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyPerksData_lambda_3917b636_operator_call {
struct lambda_3917b636 { int aeNewPriority; };   // the members used here

extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool PipboyPerksData_lambda_3917b636_operator_call(lambda_3917b636* apValue, layout::BSResource_RHandleType_Entry_NiNode* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, aHandle->pEntry, apValue->aeNewPriority);
	return false;
}
}   // namespace ns_PipboyPerksData_lambda_3917b636_operator_call

// @f4 0x140c33340  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyPerksData_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyPerksData_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_PipboyPerksData_lambda_4b841932_operator_call

// @f4 0x140c33390  game/interface/PipboyPerksData.cpp:171
namespace ns_PipboyPerksData_GetPerkRankInfo {
class BGSPerk;

class Actor
{
public:
    unsigned char Actor_GetPerkRank(const BGSPerk* apPerk);
};

class PlayerCharacter : public Actor
{
};

extern PlayerCharacter* pPlayer;

struct PerkData
{
    bool bTrait;
    signed char cLevel;
    unsigned char cNumRanks;
    bool bPlayable;
    bool bHidden;
};

class BGSPerk
{
public:
    uint8_t pad0[0x58];
    PerkData Data;
    uint8_t pad5d[0x80 - 0x5d];
    BGSPerk* pNextPerk;
};

struct PerkIter
{
    const BGSPerk* p;
    PerkIter(const BGSPerk* a) : p(a ? a->pNextPerk : 0) {}
};

class PipboyPerksData
{
public:
    static void GetPerkRankInfo(const BGSPerk* apPerk, const BGSPerk*& arLowestPerkInChain, unsigned int& aruiHighestEquippedRank, unsigned int& aruiRankCount);
};

// src: PC_PDB_2019 0x140c33390
void PipboyPerksData::GetPerkRankInfo(const BGSPerk* apPerk, const BGSPerk*& arLowestPerkInChain, unsigned int& aruiHighestEquippedRank, unsigned int& aruiRankCount)
{
    PerkIter it(apPerk);
    const BGSPerk* pPerk = it.p;
    while (pPerk)
    {
        if (pPerk->Data.cLevel <= apPerk->Data.cLevel)
        {
            arLowestPerkInChain = pPerk;
            aruiHighestEquippedRank = aruiRankCount;
            const BGSPerk* pstartPerk = pPerk;
            do
            {
                ++aruiRankCount;
                if (pPlayer->Actor_GetPerkRank(pPerk))
                    aruiHighestEquippedRank = aruiRankCount;
                pPerk = pPerk->pNextPerk;
            } while (pPerk != pstartPerk);
            return;
        }
        pPerk = pPerk->pNextPerk;
    }
    arLowestPerkInChain = apPerk;
    aruiHighestEquippedRank = pPlayer->Actor_GetPerkRank(apPerk);
    aruiRankCount = apPerk->Data.cNumRanks;
}
}   // namespace ns_PipboyPerksData_GetPerkRankInfo

// @f4 0x140c33450  game/interface/PipboyPerksData.cpp:52
void PipboyDataGroup_ctor(char*);
void BSTArrayBase_ctor(char*);
void BSTArrayHeapAllocator_ctor(char*);
extern char PipboyPerksData_vftable_PipboyDataGroup[];
extern char PipboyPerksData_vftable_BSTEventSink[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* PipboyPerksData_ctor(char* self, void* arThrottleManager, char* arPerkChains)
{
    PipboyDataGroup_ctor(self);
    *reinterpret_cast<char**>((self + 0xA0)) = arPerkChains;
    *reinterpret_cast<char**>(self) = PipboyPerksData_vftable_PipboyDataGroup;
    *reinterpret_cast<char**>((self + 0x98)) = PipboyPerksData_vftable_BSTEventSink;
    BSTArrayHeapAllocator_ctor((self + 0xA8));
    BSTArrayBase_ctor((self + 0xB8));
    BSTArrayHeapAllocator_ctor((self + 0xC0));
    BSTArrayBase_ctor((self + 0xD0));
    return self;
}

// @f4 0x140c33620  game/interface/PipboyPerksData.cpp:58
// src: modding community (BSTArray<T>: heap block, then the count; clearing frees the block)
struct PerksDataArray {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10

    void FreeAll()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
    }
};

void PipboyArray_Clear(void* value);  // releases the data's value tree

// src: RTTI (.?AVPipboyPerksData@@); fields from this function
struct PipboyPerksDataView {
    void* vtable;
    void* unk008;
    void* pSinksA_pBuffer;
    void* unk018;
    void* unk020;
    void* pPendingRegistersA_pBuffer;
    void* unk030;
    void* unk038;
    void* pPendingUnregistersA_pBuffer;
    void* unk048;
    void* unk050;
    void* unk058;
    void* PipboyDataMutex_CriticalSection_DebugInfo;
    void* unk068;
    void* PipboyDataMutex_CriticalSection_OwningThread;
    void* PipboyDataMutex_CriticalSection_LockSemaphore;
    void* PipboyDataMutex_CriticalSection_SpinCount;
    void* rThrottleManager;
    void* rRootValue;
    void* unk098;
    void* rPerkChains;           // A0
    PerksDataArray PerkChainRoots;    // A8
    PerksDataArray PerksArray;    // C0
};

// src: RTTI (slot 2 of PipboyPerksData's vtable). Releases the data's value tree
// and frees its two arrays.
void PipboyPerksData_DoClearData(PipboyPerksDataView* data)
{
    PipboyArray_Clear(data->rPerkChains);
    data->PerkChainRoots.FreeAll();
    data->PerksArray.FreeAll();
}

// @f4 0x140c33690  game/interface/PipboyPerksData.cpp:68
namespace ns_PipboyPerksData_DoClearSink {
// src: PC_PDB_2019 0x140c33690 (declaration types; members are read and written at byte offsets)

namespace PerkValueEvents {
    struct PerkValueChangedEvent;
}


template <class Event>
class BSTEventSource {
public:
    void UnregisterSink(BSTEventSink<Event>* sink);

    uint8_t unk00[0x58];
};

class PlayerCharacter {
public:
    uint8_t unk000[0x1c8];
    BSTEventSource<PerkValueEvents::PerkValueChangedEvent> perkValueChangedSource;  // 1C8
};


extern NiPointer<PlayerCharacter> pPlayer;  // the player


// src: RTTI
class PipboyPerksData : public PipboyDataGroup, public BSTEventSink<PerkValueEvents::PerkValueChangedEvent> {
public:
    virtual void DoClearSink();
};

void PipboyPerksData::DoClearSink()
{
    if (pPlayer) {
        pPlayer->perkValueChangedSource.UnregisterSink(this);
    }
}
}   // namespace ns_PipboyPerksData_DoClearSink

// @f4 0x140c336d0  game/interface/PipboyPerksData.cpp:220
namespace ns_PipboyPerksData_ProcessEvent {
struct BGSPerk
{
    char pad0[0x59];
    unsigned char Data_cLevel; // +0x59
    char pad5A[0x26];
    __int64 pNextPerk; // +0x80
};

extern unsigned char pPlayer[];
extern unsigned char hPlayer[];
int PipboyArray_GetSize(__int64);
void PipboyDataGroup_LockDataGroup(__int64);
void PipboyDataGroup_UnlockDataGroup(__int64);
void PipboyPerksData_UpdatePerkChainRank(__int64, __int64, int);
unsigned char Actor_GetPerkRank(__int64, __int64);

int PipboyPerksData_ProcessEvent(__int64 self, __int64 evt)
{
    unsigned int v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1026;
    __int64 v1027;
    unsigned int v1028;
    __int64 v1029;
    unsigned int v1030;
    __int64 v1031;
    __int64 v1032;
    unsigned char perkRank;
    unsigned int v1046;
    __int64 v1047;
    unsigned int size;
    __int64 v1063;
    __int64 v1064;
    __int64 v1065;
    unsigned int size2;
    __int64 v1079;
    __int64 v1080;
    __int64 v1081;
    unsigned char perkRank2;

    __int64 v1097;
    __int64 v1098;
    __int64 v1099;
    unsigned int v1100;
    __int64 v1101;
    __int64 v1115;
    unsigned int v1132;
    v1009 = (unsigned int)((int)(*(int*)hPlayer));
    v1010 = (__int64)((__int64)(evt));
    v1011 = (__int64)((__int64)(self));
    __int64 v1096;
    if ((int)*(int*)((char*)((__int64)(evt)) + 4) == (int)(v1009)) {
        v1012 = (__int64)((__int64)(self) + (__int64)(-152));
        PipboyDataGroup_LockDataGroup((__int64)(v1012));
        v1026 = (__int64)(*(__int64*)((char*)(v1010) + 8));
        v1027 = (unsigned int)((unsigned int)0);
        v1028 = (unsigned int)((unsigned int)(v1027));
        auto t1 = v1026 != (__int64)0 ? ((BGSPerk*)v1026)->pNextPerk : v1027;
        v1029 = (__int64)(t1);
        if (v1029 != (__int64)0) {
            v1030 = (unsigned int)(((BGSPerk*)v1026)->Data_cLevel);
            do {
                if ((signed char)*(unsigned char*)((char*)(v1029) + 89) <= (signed char)((unsigned char)(v1030))) goto LCopy;
                v1029 = (__int64)(*(__int64*)((char*)(v1029) + 128));
            } while (v1029 != (__int64)0);
        }
        v1031 = (__int64)((__int64)(*(__int64*)pPlayer));
        v1032 = (__int64)(v1026);
        perkRank = (unsigned char)Actor_GetPerkRank((__int64)(v1031), (__int64)(v1032));
        v1046 = (unsigned int)(perkRank);
        LocalL:;
        v1047 = (__int64)(*(__int64*)((char*)(v1011) + 8));
        size = (int)PipboyArray_GetSize((__int64)(v1047));
        if (size == (unsigned int)0) goto L140c337e9;
        do {
            v1063 = (__int64)(*(__int64*)((char*)(v1011) + 16));
            v1064 = (unsigned int)((unsigned int)(v1027));
            if ((__int64)*(__int64*)((char*)(v1063) + (v1064)*8) == v1026) goto LType;
            v1065 = (__int64)(*(__int64*)((char*)(v1011) + 8));
            v1027 = (unsigned int)((unsigned int)(v1027) + (unsigned int)1);
            size2 = (int)PipboyArray_GetSize((__int64)(v1065));
        } while ((unsigned int)(v1027) < size2);
        goto L140c337e9;
        LCopy:;
        v1026 = (__int64)(v1029);
        v1046 = (unsigned int)((unsigned int)(v1027));
        v1079 = (__int64)(v1029);
        do {
            v1080 = (__int64)((__int64)(*(__int64*)pPlayer));
            v1081 = (__int64)(v1029);
            v1028 = (unsigned int)(v1028 + (unsigned int)1);
            perkRank2 = (unsigned char)Actor_GetPerkRank((__int64)(v1080), (__int64)(v1081));
            v1029 = (__int64)(*(__int64*)((char*)(v1029) + 128));
            v1046 = (unsigned int)((perkRank2 != (unsigned char)0) ? v1028 : v1046);
        } while (v1029 != v1079);
        goto LocalL;
        LType:;
        v1096 = (__int64)(*(__int64*)((char*)(v1011) + 8));
        v1097 = (unsigned int)((unsigned int)(v1027));
        v1098 = (__int64)(v1011 + (__int64)(-152));
        v1099 = (__int64)(*(__int64*)((char*)(v1096) + 24));
        v1100 = (unsigned int)(v1046);
        v1101 = (__int64)(*(__int64*)((char*)(v1099) + (v1097)*8));
        PipboyPerksData_UpdatePerkChainRank((__int64)(v1098), (__int64)(v1101), (int)((int)(v1100)));
        L140c337e9:;
        v1115 = (__int64)(v1011 + (__int64)(-152));
        PipboyDataGroup_UnlockDataGroup((__int64)(v1115));
    }
    v1132 = (unsigned int)((unsigned int)0);
    return (int)((int)(v1132));
}
}   // namespace ns_PipboyPerksData_ProcessEvent

// @f4 0x140c33820  game/interface/PipboyPerksData.cpp:160
namespace ns_PipboyPerksData_UpdatePerkChainRank {
class BSFixedString
{
public:
    const char* pData;
    bool operator==(const BSFixedString& rhs) const { return pData == rhs.pData; }
};

extern BSFixedString PipboyPerksData_PerkChainRankKeySC;

namespace BSCRC32
{
void GenerateCRC(unsigned int& arCRC, unsigned __int64 aData, unsigned int auiSeed);
}

class PipboyValue
{
public:
    virtual void vfn00();
    virtual void vfn08();
    virtual void vfn10();
    virtual void vfn18();
    virtual void vfn20();
    virtual void OnValueChanged();

    uint64_t unk08;
    uint64_t pParentValue;
    uint32_t uiValue;
    uint32_t unk1c;
};

struct BSTScatterTableEntry_BSFixedString_PipboyValue_ptr
{
    BSFixedString Key;
    PipboyValue* Value;
    BSTScatterTableEntry_BSFixedString_PipboyValue_ptr* pNext;
};

struct BSTDefaultScatterTable_BSFixedString_PipboyValue_ptr
{
    uint32_t unk00;
    uint32_t uiSize;
    uint8_t unk08[8];
    BSTScatterTableEntry_BSFixedString_PipboyValue_ptr* pTerminator;
    uint8_t unk18[8];
    BSTScatterTableEntry_BSFixedString_PipboyValue_ptr* pTable;

    __forceinline BSTScatterTableEntry_BSFixedString_PipboyValue_ptr* FindEntry(const BSFixedString& arKey) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
        if (pTable)
        {
            BSTScatterTableEntry_BSFixedString_PipboyValue_ptr* entry = &pTable[hash & (uiSize - 1)];
            if (entry && entry->pNext)
            {
                BSTScatterTableEntry_BSFixedString_PipboyValue_ptr* result = 0;
                do
                {
                    if (entry->Key == arKey)
                    {
                        result = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
                return result;
            }
        }
        return 0;
    }
};

class PipboyObject : public PipboyValue
{
public:
    BSTDefaultScatterTable_BSFixedString_PipboyValue_ptr MemberMap;
};

class PipboyPerksData
{
private:
    void UpdatePerkChainRank(PipboyObject& arPerkChain, unsigned int auiNewRank);
};

// src: PC_PDB_2019 0x140c33820
void PipboyPerksData::UpdatePerkChainRank(PipboyObject& arPerkChain, unsigned int auiNewRank)
{
    PipboyValue* found = 0;
    BSTScatterTableEntry_BSFixedString_PipboyValue_ptr* entry = arPerkChain.MemberMap.FindEntry(PipboyPerksData_PerkChainRankKeySC);
    if (entry)
    {
        found = entry->Value;
    }

    if (found->uiValue != auiNewRank)
    {
        found->uiValue = auiNewRank;
        found->OnValueChanged();
    }
}
}   // namespace ns_PipboyPerksData_UpdatePerkChainRank

// @f4 0x140c338d0  game/interface/PipboyPerksData.cpp:209
class Inner
{
public:
    virtual void Pad0();
    virtual void Pad1();
    virtual void Pad2();
    virtual void Pad3();
    virtual void Pad4();
    virtual void Pad5();
    virtual void Pad6();
    virtual void Pad7();
    virtual char* GetFullName();
};

class Outer
{
public:
    virtual void Pad0();
    virtual void Pad1();
    virtual void Pad2();
    virtual void Pad3();
    virtual void Pad4();
    virtual void Pad5();
    virtual void Pad6();
    virtual void Pad7();
    virtual void Pad8();
    virtual void Pad9();
    virtual void Pad10();
    virtual void Pad11();
    virtual void Pad12();
    virtual void Pad13();
    virtual void Pad14();
    virtual void Pad15();
    virtual void Pad16();
    virtual void Pad17();
    virtual void Pad18();
    virtual void Pad19();
    virtual void Pad20();
    virtual void Pad21();
    virtual void Pad22();
    virtual void Pad23();
    virtual void Pad24();
    virtual void Pad25();
    virtual void Pad26();
    virtual void Pad27();
    virtual void Pad28();
    virtual void Pad29();
    virtual void Pad30();
    virtual void Pad31();
    virtual void Pad32();
    virtual void Pad33();
    virtual void Pad34();
    virtual void Pad35();
    virtual void Pad36();
    virtual void Pad37();
    virtual void Pad38();
    virtual void Pad39();
    virtual void Pad40();
    virtual void Pad41();
    virtual void Pad42();
    virtual void Pad43();
    virtual void Pad44();
    virtual void Pad45();
    virtual void Pad46();
    virtual void Pad47();
    virtual void Pad48();
    virtual void Pad49();
    virtual void Pad50();
    virtual void Pad51();
    virtual void Pad52();
    virtual void Pad53();
    virtual void Pad54();
    virtual void Pad55();
    virtual void Pad56();
    virtual void Pad57();
    virtual char* Fallback();
    char* PipboyPerksData_GetPerkChainName();

    char pad[0x18];
    Inner inner;   // 0x20
};

char* Outer::PipboyPerksData_GetPerkChainName()
{
    char* pfullName = inner.GetFullName();
    if (pfullName && *pfullName)
        return pfullName;
    return Fallback();
}

// @f4 0x140c33d90  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyPerksData_lambda_d3590da7_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool PipboyPerksData_lambda_d3590da7_operator_call(HandleOwner* owner, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle)
{
    void* entry = aHandle->pEntry;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char*)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_PipboyPerksData_lambda_d3590da7_operator_call

// @f4 0x140c33e10  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyPerksData_lambda_02b8c4f7_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool PipboyPerksData_lambda_02b8c4f7_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_PipboyPerksData_lambda_02b8c4f7_operator_call

// @f4 0x140c33ea0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyPerksData_lambda_7ba65c74_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PipboyPerksData_lambda_7ba65c74_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PipboyPerksData_lambda_7ba65c74_operator_call

// @f4 0x140c33ec0  bsmain/BSQueuedResourceCollection.h:251
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool PipboyPerksData_lambda_7ba65c74_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, sink);
    return true;
}

// @f4 0x140c33f10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyPerksData_lambda_5a2a39a1_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyPerksData_lambda_5a2a39a1_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_PipboyPerksData_lambda_5a2a39a1_operator_call

// @f4 0x140c33f60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyPerksData_lambda_5a2a39a1_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyPerksData_lambda_5a2a39a1_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_PipboyPerksData_lambda_5a2a39a1_helper_func_cdecl

// @f4 0x140c33fc0  bscore/bstbtree.h:359
namespace ns_BSTBTreePolicy_ClearEachImpl_BGSPerk {
extern void BSTBTreePolicy_ClearNode_BGSPerk(void* self, void* a2, void* arg, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearEachImpl_BGSPerk(void* self, void* arFunctor, bool abFreeMemory)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    BSTBTreePolicy_ClearNode_BGSPerk(self, base + 0x10, arFunctor, abFreeMemory);
    if (abFreeMemory) {
        for (uint8_t* pavail = *reinterpret_cast<uint8_t**>(base + 0x18); pavail != nullptr; ) {
            uint8_t* pcurr = pavail;
            pavail = *reinterpret_cast<uint8_t**>(pavail + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, pcurr);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearEachImpl_BGSPerk

// @f4 0x140c34020  bscore/bstbtree.h:1145
namespace ns_BSTBTreePolicy_ClearNode_BGSPerk {
struct BSTBTreePolicy_Node;

struct BSTBTreePolicy {
    char field_00[0xc];
    int uiAllocatedSize;
    char field_10[8];
    BSTBTreePolicy_Node* pAvailNodes;
};

struct BSTBTreePolicy_Node {
    char field_00[0x30];
    BSTBTreePolicy_Node* pNodes[7];
    unsigned int uiUsedEntries;
};

extern void BSTObjectArenaScrapAlloc_Deallocate(BSTBTreePolicy* owner, BSTBTreePolicy_Node* node);

// Recursively releases a node and its children, either freeing or recycling it.
void BSTBTreePolicy_ClearNode_BGSPerk(BSTBTreePolicy* owner, BSTBTreePolicy_Node** appNode, void* arFunctor, bool abFreeMemory)
{
    BSTBTreePolicy_Node* pnode = *appNode;
    if (pnode != 0) {
        unsigned int uientry = pnode->uiUsedEntries;
        if (uientry != 0) {
            BSTBTreePolicy_Node** ppcurr = pnode->pNodes;
            do {
                BSTBTreePolicy_ClearNode_BGSPerk(owner, ppcurr, arFunctor, abFreeMemory);
                ++ppcurr;
                --uientry;
            } while (uientry != 0);
            BSTBTreePolicy_ClearNode_BGSPerk(owner, ppcurr, arFunctor, abFreeMemory);
        }
        if (abFreeMemory) {
            BSTObjectArenaScrapAlloc_Deallocate(owner, pnode);
            owner->uiAllocatedSize -= 6;
        } else {
            pnode->pNodes[0] = owner->pAvailNodes;
            pnode->uiUsedEntries = 0;
            owner->pAvailNodes = pnode;
        }
    }
    *appNode = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearNode_BGSPerk

// @f4 0x140c34100  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_81c2fc9a {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct TESDataHandler {
    uint8_t field_00[0x68];
    PointerArray lists[1];
    void ForEachFormOfType(int index, void* context);
};

int PipboyPerksData_lambda_81c2fc9a_operator_call(void* context, void* item);

void TESDataHandler::ForEachFormOfType(int aeType, void* arFunc)
{    PointerArray& list = lists[aeType];
    for (void* pform : list) {
        if (pform != nullptr && PipboyPerksData_lambda_81c2fc9a_operator_call(arFunc, pform) == 0) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_81c2fc9a

// @f4 0x140c34170  bscore/bstbtree.h:531
namespace ns_BSTBTreePolicy_InsertEntry_BGSPerk_PreviousValueInvokedDetect {
class BGSPerk;
struct BSTObjectArenaScrapAlloc;
template <class Key> struct BSTScrapSet {
  struct Entry {
    Key key;
    Entry() {}
    Entry(const Entry &other) : key(other.key) {}
  };
};
template <class Key, class Value, class Entry, class Allocator,
          unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<BGSPerk const *, BGSPerk const *,
                       BSTScrapSet<BGSPerk const *>::Entry,
                       BSTObjectArenaScrapAlloc, 128, false>
    BGSPerkScrapTree;

template <>
class BSTBTreePolicy<BGSPerk const *, BGSPerk const *,
                     BSTScrapSet<BGSPerk const *>::Entry,
                     BSTObjectArenaScrapAlloc, 128, false> {
  typedef BGSPerk const *Key;
  typedef BSTScrapSet<Key>::Entry Entry;
  enum { Half = 3, Capacity = 2 * Half };
  struct Node {
    Entry keys[Capacity];
    Node *children[Capacity + 1];
    unsigned size;
    void BSTBTreePolicy_ShiftRight_BGSPerk(unsigned, unsigned);
    void BSTBTreePolicy_MoveToNode_BGSPerk(unsigned, Node *, unsigned, unsigned);
  };
  struct EntryAccum {
    Entry entry;
    Node *right;
    void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BGSPerk(Node *, unsigned);
  };
  struct NoOpFunctor {};
  template <class Functor> struct PreviousValueInvokedDetect {
    Functor *visitor;
    unsigned countAdded;
  };
  Node *BSTBTreePolicy_NewNode_BGSPerk();
  template <class Visitor>
  bool InsertEntry(Node *, unsigned &, EntryAccum &, const Key &, const Key &,
                   Visitor &, bool);
};

// src: PDB, BSTBTreePolicy::InsertEntry for the BGSPerk const * scrap set.
template <>
bool BGSPerkScrapTree::InsertEntry(
    Node *apNode, unsigned &aruiHeightModified, EntryAccum &arAccum, const Key &arKey,
    const Key &arValue, PreviousValueInvokedDetect<NoOpFunctor> &arPreviousValue,
    bool abRequireUnique) {
  const unsigned uiused = apNode->size;
  unsigned uileft = 0, hi = uiused;
  while (uileft < hi) {
    const unsigned mid = (uileft + hi) >> 1;
    if (arKey <= apNode->keys[mid].key)
      hi = mid;
    else
      uileft = mid + 1;
  }
  if (hi < uiused && apNode->keys[hi].key == arKey) {
    if (!abRequireUnique) {
      arPreviousValue.countAdded = 0;
      return true;
    }
    arPreviousValue.countAdded = 0;
    return false;
  }
  EntryAccum accum;
  accum.right = 0;
  Node *pnextNode = apNode->children[hi];
  if (pnextNode) {
    bool ok = InsertEntry(pnextNode, aruiHeightModified, accum, arKey, arValue, arPreviousValue, abRequireUnique);
    if (!aruiHeightModified)
      return ok;
  } else {
    accum.entry.key = arKey;
    aruiHeightModified = 1;
  }
  if (uiused < Capacity) {
    apNode->BSTBTreePolicy_ShiftRight_BGSPerk(hi, uiused);
    new (apNode->keys + hi) Entry(accum.entry);
    apNode->children[hi + 1] = accum.right;
    apNode->size = uiused + 1;
    aruiHeightModified = 0;
    return true;
  }
  Node *right = BSTBTreePolicy_NewNode_BGSPerk();
  if (hi < Half) {
    arAccum.BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BGSPerk(apNode, Half - 1);
    const unsigned moveCount = Half - 1 - hi;
    if (moveCount) {
      size_t bytes = moveCount * sizeof(Entry);
      memmove_s(apNode->keys + hi + 1, bytes, apNode->keys + hi, bytes);
      bytes = moveCount * sizeof(Node *);
      memmove_s(apNode->children + 2 + hi, bytes, apNode->children + 1 + hi, bytes);
    }
    new (apNode->keys + hi) Entry(accum.entry);
    apNode->children[hi + 1] = accum.right;
    memcpy_s(right->keys, Half * sizeof(Entry), apNode->keys + Half,
             Half * sizeof(Entry));
    memcpy_s(right->children + 1, Half * sizeof(Node *),
             apNode->children + Half + 1, Half * sizeof(Node *));
  } else {
    unsigned dest = 0;
    const unsigned shift = hi - Half;
    if (shift) {
      arAccum.BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BGSPerk(apNode, Half);
      const unsigned prefix = shift - 1;
      right->BSTBTreePolicy_MoveToNode_BGSPerk(0, apNode, Half + 1, prefix);
      new (right->keys + prefix) Entry(accum.entry);
      right->children[prefix + 1] = accum.right;
      dest = shift;
    } else {
      arAccum.entry.key = accum.entry.key;
      arAccum.right = accum.right;
    }
    if (dest < Half)
      right->BSTBTreePolicy_MoveToNode_BGSPerk(dest, apNode, Half + dest, Half - dest);
  }
  apNode->size = Half;
  right->size = Half;
  right->children[0] = arAccum.right;
  arAccum.right = right;
  return true;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_BGSPerk_PreviousValueInvokedDetect

// @f4 0x140c34450  bscore/bstbtree.h:461
namespace ns_BSTBTreePolicy_InsertEntry_BGSPerk_BSTScrapSet {
// Stand-ins (Q5 flagged until include/ has these).
struct Node {
    void* f00;            // +0x00
    char pad08[0x28];     // +0x08 .. +0x2f (Q4 debt)
    Node* f30;    // +0x30
    void* f38;            // +0x38
    char pad40[0x28];     // +0x40 .. +0x67 (Q4 debt)
    int uiUsedEntries;              // +0x68
};

struct BSTBTreePolicy {
    char pad00[0x08];     // Q4 debt
    int uiActiveEntry;               // +0x08
    int uiAllocatedSize;               // +0x0c
    char pad10[0x08];     // Q4 debt
    Node* pAvailNodes;   // +0x18
};

struct BSTBTreePolicy_EntryAccum {
    void* Entry;
    void* pNode;
};

struct BSTBTreePolicy_PreviousValueInvokedDetect {
    uint64_t rHandler;
    int uiUniqueKey;
};

extern bool BSTBTreePolicy_InsertEntry_BGSPerk_PreviousValueInvokedDetect(BSTBTreePolicy*, Node*, int*, BSTBTreePolicy_EntryAccum*, void*, void*, BSTBTreePolicy_PreviousValueInvokedDetect*, bool);
extern void* BSTObjectArenaScrapAlloc_Allocate(BSTBTreePolicy*, int);

bool BSTBTreePolicy_InsertEntry_BGSPerk_BSTScrapSet(BSTBTreePolicy* self, Node** arpNode, void* arKey, void* arValue, uint64_t arPreviousValue, bool abRequireUnique)
{
    Node* pnode = *arpNode;
    BSTBTreePolicy_EntryAccum accum;
    accum.pNode = 0;
    int uiheightModified = 0;
    BSTBTreePolicy_PreviousValueInvokedDetect pvhid;
    pvhid.rHandler = arPreviousValue;
    pvhid.uiUniqueKey = 1;
    bool bresult = BSTBTreePolicy_InsertEntry_BGSPerk_PreviousValueInvokedDetect(self, pnode, &uiheightModified, &accum, arKey, arValue, &pvhid, abRequireUnique);
    if (uiheightModified != 0) {
        Node* n = self->pAvailNodes;
        if (n != 0) {
            self->pAvailNodes = n->f30;
        } else {
            n = (Node*)BSTObjectArenaScrapAlloc_Allocate(self, 0x80);
            self->uiAllocatedSize += 6;
        }
        n->uiUsedEntries = 1;
        n->f30 = pnode;
        n->f00 = accum.Entry;
        n->f38 = accum.pNode;
        *arpNode = n;
    }
    self->uiActiveEntry += pvhid.uiUniqueKey;
    return bresult;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_BGSPerk_BSTScrapSet

// @f4 0x140c34530  bscore/bstbtree.h:507
namespace ns_BSTBTreePolicy_InsertEntryAtRoot_BGSPerk {
struct Node {
    char field_00[0x30];
    Node* next;
    char field_38[0x30];
    uint32_t uiUsedEntries;
};

struct BSTBTreePolicy {
    char field_00[0xc];
    uint32_t uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;
};

Node* BSTObjectArenaScrapAlloc_Allocate(BSTBTreePolicy* pool, uint32_t size);
bool BSTBTreePolicy_InsertEntry_BGSPerk_BSTScrapSet(BSTBTreePolicy* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool BSTBTreePolicy_InsertEntryAtRoot_BGSPerk(BSTBTreePolicy* pool, void* arKey, void* arValue, void* arPreviousValue, bool abRequireUnique)
{
    if (!pool->pRoot) {
        Node* node = pool->pAvailNodes;
        if (node) {
            pool->pAvailNodes = node->next;
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
            pool->uiAllocatedSize += 6;
        }
        node->uiUsedEntries = 0;
        pool->pRoot = node;
        node->next = 0;
    }
    return BSTBTreePolicy_InsertEntry_BGSPerk_BSTScrapSet(pool, &pool->pRoot, arKey, arValue, arPreviousValue, abRequireUnique);
}
}   // namespace ns_BSTBTreePolicy_InsertEntryAtRoot_BGSPerk

// @f4 0x140c345d0  bscore/bstbtree.h:966
// addr: 0x140063c60
// src: reasoned from disassembly
class TESObjectREFR;

struct NoOpSearchFunctor
{
};

// Node of the b-tree: up to 6 keys and 7 child pointers, the key count at the end.
struct BTreeSearchNode
{
    TESObjectREFR * Entries[6];
    BTreeSearchNode * pNodes[7];
    unsigned int uiUsedEntries;
};

// Descends the tree from apNode following the key arKey refers to, binary
// searching each level; true if a key compares equal, false at a null child.
bool BSTBTreePolicy_Search_BGSPerk(BTreeSearchNode const * apNode, TESObjectREFR * const & arKey, NoOpSearchFunctor & arFunctor)
{
    BTreeSearchNode const * pnode = apNode;
    bool bResult = false;
    for (;;)
    {
        unsigned int uiCount = pnode->uiUsedEntries;
        unsigned int uiLow = 0;
        unsigned int uiright = uiCount;
        if (uiCount)
        {
            TESObjectREFR * pKey = arKey;
            while (uiLow < uiright)
            {
                unsigned int uiindex = (uiLow + uiright) >> 1;
                if (pKey <= pnode->Entries[uiindex])
                    uiright = uiindex;
                else
                    uiLow = uiindex + 1;
            }
            if (uiright < uiCount && pnode->Entries[uiright] == pKey)
            {
                bResult = true;
                break;
            }
        }
        pnode = pnode->pNodes[uiright];
        if (!pnode)
            break;
    }
    return bResult;
}

// @f4 0x140c34650  bscore/bstbtree.h:251
namespace ns_BSTBTreePolicy_SetAtImpl_BGSPerk_NoOpFunctor {
struct Arg;
void BSTBTreePolicy_InsertEntryAtRoot_BGSPerk(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void BSTBTreePolicy_SetAtImpl_BGSPerk_NoOpFunctor(Arg* a, Arg* arKey, Arg* arValue, Arg* arPreviousValue)
{
    BSTBTreePolicy_InsertEntryAtRoot_BGSPerk(a, arKey, arValue, arPreviousValue, false);
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_BGSPerk_NoOpFunctor

// @f4 0x140c34670  bscore/bstbtree.h:1212
namespace ns_BSTBTree_ctor_BGSPerk {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTree_ctor_BGSPerk(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTBTree_ctor_BGSPerk

// @f4 0x140c346c0  bscore/bstbtree.h:212
namespace ns_BSTBTreePolicy_ctor_BGSPerk {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTreePolicy_ctor_BGSPerk(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTBTreePolicy_ctor_BGSPerk

// @f4 0x140c34710  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_BGSPerk {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTHashMapBase_ctor_BGSPerk(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTHashMapBase_ctor_BGSPerk

// @f4 0x140c34760  bscore/bstscrapset.h:48
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTScrapSet_BGSPerk_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}

// @f4 0x140c34800  bscore/bstbtree.h:237
namespace ns_BSTBTreePolicy_dtor_BGSPerk {
struct Node {
    uint8_t unk00[0x30];
    union {
        void* children[7];
        Node* next;
    };
    uint32_t uiUsedEntries;
};

struct BSTBTreePolicy;
extern "C" void BSTBTreePolicy_ClearNode_BGSPerk(BSTBTreePolicy* self, void** child, void* scratch, bool flag);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(BSTBTreePolicy* self, void* node);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(BSTBTreePolicy* self);

struct BSTBTreePolicy {
    uint64_t pScrapHeap;
    uint32_t uiActiveEntry;
    int32_t uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;

    void BSTBTreePolicy_dtor_BGSPerk();
};

void BSTBTreePolicy::BSTBTreePolicy_dtor_BGSPerk() {
    Node* r = pRoot;
    if (r != nullptr) {
        uint32_t n = r->uiUsedEntries;
        if (n != 0) {
            void** p = r->children;
            uint32_t scratch;
            do {
                BSTBTreePolicy_ClearNode_BGSPerk(this, p, &scratch, true);
                ++p;
            } while (--n != 0);
            BSTBTreePolicy_ClearNode_BGSPerk(this, p, &scratch, true);
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, r);
        uiAllocatedSize -= 6;
    }
    pRoot = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    for (Node* cur = pAvailNodes; cur != nullptr; ) {
        Node* p = cur;
        cur = cur->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, p);
    }
    uiActiveEntry = 0;
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTBTreePolicy_dtor_BGSPerk

// @f4 0x140c34974
namespace ns_PipboyPerksData_vector_deleting_dtor {
// src: PC_PDB_2019 0x140c05010
class PipboyThrottleManager;
struct PipboyValueChangedEvent;


namespace PerkValueEvents
{
    struct PerkValueChangedEvent;
}

// src: RTTI, PipboyPerksData and its perk event sink
// src: PC_PDB_2019 0x140c34974
class PipboyPerksData : public PipboyDataGroup,
                        public BSTEventSink<PerkValueEvents::PerkValueChangedEvent>
{
public:
    virtual ~PipboyPerksData();
};

PipboyPerksData::~PipboyPerksData()
{
}
}   // namespace ns_PipboyPerksData_vector_deleting_dtor

// @f4 0x140c34980
namespace ns_BSTScrapSet_Entry_scalar_deleting_dtor_BGSPerk {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScrapSet_Entry_scalar_deleting_dtor_BGSPerk(void* apArg1, unsigned char apArg2)
{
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
}   // namespace ns_BSTScrapSet_Entry_scalar_deleting_dtor_BGSPerk

// @f4 0x140c349d0
namespace ns_PipboyPerksData_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class PipboyPerksData;

void PipboyPerksData_dtor(PipboyPerksData* object);  // PipboyPerksData's destructor

// src: RTTI (slot 0 of PipboyPerksData's vtable, .?AVPipboyPerksData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyPerksData* object, unsigned int flags)
{
    PipboyPerksData_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_PipboyPerksData_scalar_deleting_dtor

// @f4 0x140c34a30  bscore/BSTArray.inl:584
namespace ns_BSTArray_BGSPerk_BSTArrayHeapAllocator_Add_PipboyPerksData {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BGSPerk_BSTArrayHeapAllocator_Add_PipboyPerksData(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t iindex = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (iindex != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[iindex];
        if (slot) {
            *slot = aValue;
        }
    }
    return iindex;
}
}   // namespace ns_BSTArray_BGSPerk_BSTArrayHeapAllocator_Add_PipboyPerksData

// @f4 0x140c34aa0  bscore/BSTArray.inl:731
namespace ns_BSTArray_BGSPerk_BSTArrayHeapAllocator_AddUninitialized_PipboyPerksData {
struct BGSPerk;  // BGSPerk

// BSTArray<BGSPerk*, BSTArrayHeapAllocator>
struct BGSPerkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSPerkPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSPerk*));
}
}   // namespace ns_BSTArray_BGSPerk_BSTArrayHeapAllocator_AddUninitialized_PipboyPerksData

// @f4 0x140c34ae0  bscore/bstbtree.h:151
namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BGSPerk {
extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* destination, uint64_t destinationSize, const void* source, uint64_t byteCount);

struct Output
{
    uint64_t Entry;
    uint64_t pNode;
};

struct BSTBTreePolicy_Node
{
    uint64_t Entries[6];
    uint64_t unknown030[2];
};

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BGSPerk(Output* output, BSTBTreePolicy_Node* apNode, uint32_t auiIndex)
{
    memcpy_s(output, 8, &apNode->Entries[auiIndex], 8);
    output->pNode = apNode->unknown030[auiIndex + 1];
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BGSPerk

// @f4 0x140c34b30  bscore/bstbtree.h:401
namespace ns_BSTBTreePolicy_ClearImpl_BGSPerk {
struct TreeNode {
    uint64_t pChange;
    uint64_t RefCount;
    uint64_t pNative;
    uint64_t pRenderer;
    uint64_t pParent;
    uint64_t PNode_pVoidPrev;
    TreeNode* next;
};

// A visitor that does nothing with the nodes it is shown.
struct IgnoreNodes {
    IgnoreNodes() {}
};

struct BSTBTreePolicy {
    void BSTBTreePolicy_ClearNode_BGSPerk(TreeNode** root, const IgnoreNodes& visitor, bool releaseNodes);
    void BSTObjectArenaScrapAlloc_Deallocate(TreeNode* node);
    void BSTBTreePolicy_ClearImpl_BGSPerk(bool abFreeMemory);

    uint64_t pScrapHeap;
    uint32_t uiActiveEntry;
    TreeNode* pRoot;
    TreeNode* pAvailNodes;
};

// Empties the tree. When asked to release the nodes, the chain of spare nodes is released as well.
void BSTBTreePolicy::BSTBTreePolicy_ClearImpl_BGSPerk(bool abFreeMemory)
{
    BSTBTreePolicy_ClearNode_BGSPerk(&pRoot, IgnoreNodes(), abFreeMemory);
    if (abFreeMemory) {
        TreeNode* node = pAvailNodes;
        while (node) {
            TreeNode* current = node;
            node = node->next;
            BSTObjectArenaScrapAlloc_Deallocate(current);
        }
    }
    uiActiveEntry = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearImpl_BGSPerk

// @f4 0x140c34b90  bscore/bstbtree.h:1122
namespace ns_BSTBTreePolicy_DeleteNode_BGSPerk {
struct Node { char pad00[0x30]; Node* pNodes[7]; unsigned int uiUsedEntries; };   // the members used here

void BSTObjectArenaScrapAlloc_Deallocate(void);

void BSTBTreePolicy_DeleteNode_BGSPerk(layout::BSTBTreePolicy_BGSPerk* apArg1, Node* apNode, uint8_t abFreeMemory)
{
    layout::BSTBTreePolicy_BGSPerk* obj = apArg1;
    if (abFreeMemory != 0)
    {
        BSTObjectArenaScrapAlloc_Deallocate();
        obj->uiAllocatedSize -= 6;
    }
    else
    {
        void* value = obj->pAvailNodes;
        apNode->uiUsedEntries = 0;
        apNode->pNodes[0] = reinterpret_cast<Node*>(value);
        obj->pAvailNodes = apNode;
    }
}
}   // namespace ns_BSTBTreePolicy_DeleteNode_BGSPerk

// @f4 0x140c34be0  bscore/bstbtree.h:952
namespace ns_BSTBTreePolicy_MoveToNode_BGSPerk {
// Copies a run of elements to the destination, then the matching run seven elements further on.
void BSTBTreePolicy_MoveToNode_BGSPerk(uint64_t* apDestNode, uint32_t auiDestIndex, const uint64_t* apSourceNode, uint32_t auiSourceIndex, uint32_t auiCount)
{
    if (auiCount != 0) {
        size_t bytes = auiCount * sizeof(uint64_t);
        size_t to = auiDestIndex;
        size_t from = auiSourceIndex;
        memcpy_s(&apDestNode[to], bytes, &apSourceNode[from], bytes);
        memcpy_s(&apDestNode[to + 7], bytes, &apSourceNode[from + 7], bytes);
    }
}
}   // namespace ns_BSTBTreePolicy_MoveToNode_BGSPerk

// @f4 0x140c34c60  bscore/bstbtree.h:1100
namespace ns_BSTBTreePolicy_NewNode_BGSPerk {
struct Node;

extern void* BSTObjectArenaScrapAlloc_Allocate(void* pool, uint32_t size);

void* BSTBTreePolicy_NewNode_BGSPerk(layout::BSTBTreePolicy_BGSPerk* pool)
{
    uint8_t* presult = reinterpret_cast<uint8_t*>(pool->pAvailNodes);
    if (presult != nullptr) {
        pool->pAvailNodes = reinterpret_cast<Node*>(*reinterpret_cast<void**>(presult + 0x30));
    } else {
        presult = static_cast<uint8_t*>(BSTObjectArenaScrapAlloc_Allocate(pool, 0x80));
        pool->uiAllocatedSize += 6;
    }
    *reinterpret_cast<void**>(presult + 0x30) = nullptr;
    *reinterpret_cast<uint32_t*>(presult + 0x68) = 0;
    return presult;
}
}   // namespace ns_BSTBTreePolicy_NewNode_BGSPerk

// @f4 0x140c34cc0  bscore/bstbtree.h:347
namespace ns_BSTBTreePolicy_QContainsKeyImpl_BGSPerk {
struct BSTBTreePolicy_Node
{
    uint64_t Entries[6];
    BSTBTreePolicy_Node* pNodes[7];
    uint32_t uiUsedEntries;
};

struct BSTBTreePolicy
{
    uint64_t pScrapHeap;
    uint64_t unk08;
    BSTBTreePolicy_Node* pRoot;
};
bool BSTBTreePolicy_QContainsKeyImpl_BGSPerk(BSTBTreePolicy* set, const uint64_t& arKey)
{
    if (set->pRoot)
    {
        bool found = false;
        BSTBTreePolicy_Node* node = set->pRoot;
        do
        {
            uint32_t count = node->uiUsedEntries;
            uint32_t lo = 0;
            uint32_t hi = count;
            while (lo < hi)
            {
                uint32_t mid = (lo + hi) >> 1;
                if (arKey <= node->Entries[mid])
                    hi = mid;
                else
                    lo = mid + 1;
            }
            if (hi < count && node->Entries[hi] == arKey)
            {
                found = true;
                break;
            }
            node = node->pNodes[hi];
        } while (node);
        return found;
    }
    return false;
}
}   // namespace ns_BSTBTreePolicy_QContainsKeyImpl_BGSPerk

// @f4 0x140c34db0  bscore/bstbtree.h:259
namespace ns_BSTBTreePolicy_SetAtImpl_BGSPerk_BSTScrapSet {
struct BSTBTreePolicy_Node {
    uint64_t Entries[6];
    BSTBTreePolicy_Node* pNodes[7];
    uint32_t uiUsedEntries;
};

struct BSTBTreePolicy {
    void* pScrapHeap;
    uint32_t uiActiveEntry;
    uint32_t uiAllocatedSize;
    BSTBTreePolicy_Node* pRoot;
    BSTBTreePolicy_Node* pAvailNodes;
};

struct BSTBTreePolicy_EntryAccum {
    uint64_t Entry;
    BSTBTreePolicy_Node* pNode;
};

struct BSTBTreePolicy_PreviousValueInvokedDetect {
    bool* rHandler;
    uint32_t uiUniqueKey;
};

BSTBTreePolicy_Node* BSTObjectArenaScrapAlloc_Allocate(BSTBTreePolicy* tree, uint32_t size);
bool BSTBTreePolicy_InsertEntry_BGSPerk_PreviousValueInvokedDetect(BSTBTreePolicy* tree, BSTBTreePolicy_Node* node, int* split, BSTBTreePolicy_EntryAccum* result, const uint64_t* key, void* value,
                   BSTBTreePolicy_PreviousValueInvokedDetect* state, bool replace);

bool BSTBTreePolicy_SetAtImpl_BGSPerk_BSTScrapSet(BSTBTreePolicy* tree, const uint64_t* arKey, void* arValue)
{
    if (!tree->pRoot) {
        BSTBTreePolicy_Node* node = tree->pAvailNodes;
        if (node) {
            tree->pAvailNodes = node->pNodes[0];
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
            tree->uiAllocatedSize += 6;
        }
        node->uiUsedEntries = 0;
        tree->pRoot = node;
        node->pNodes[0] = 0;
    }
    BSTBTreePolicy_Node* root = tree->pRoot;
    bool seen;
    BSTBTreePolicy_EntryAccum result;
    result.pNode = 0;
    int split = 0;
    BSTBTreePolicy_PreviousValueInvokedDetect state = { &seen, 1 };
    bool added = BSTBTreePolicy_InsertEntry_BGSPerk_PreviousValueInvokedDetect(tree, root, &split, &result, arKey, arValue, &state, false);
    if (split) {
        BSTBTreePolicy_Node* node = tree->pAvailNodes;
        if (node) {
            tree->pAvailNodes = node->pNodes[0];
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
            tree->uiAllocatedSize += 6;
        }
        node->uiUsedEntries = 1;
        node->pNodes[0] = root;
        node->Entries[0] = result.Entry;
        node->pNodes[1] = result.pNode;
        tree->pRoot = node;
    }
    tree->uiActiveEntry += state.uiUniqueKey;
    return added;
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_BGSPerk_BSTScrapSet

// @f4 0x140c34f20  bscore/bstbtree.h:883
namespace ns_BSTBTreePolicy_ShiftRight_BGSPerk {
// Shifts the slots above index up by one in both 64-bit arrays.
void BSTBTreePolicy_ShiftRight_BGSPerk(uint64_t* apNode, uint32_t auiStart, uint32_t auiEnd)
{
    uint32_t count = auiEnd - auiStart;
    if (count == 0)
        return;

    memmove_s(apNode + auiStart + 1, count * sizeof(uint64_t), apNode + auiStart, count * sizeof(uint64_t));
    memmove_s(apNode + auiStart + 8, count * sizeof(uint64_t), apNode + auiStart + 7, count * sizeof(uint64_t));
}
}   // namespace ns_BSTBTreePolicy_ShiftRight_BGSPerk

// @f4 0x142a91d40  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyPerksData {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyPerksData();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyPerksData() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyPerksData);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyPerksData

// @f4 0x142a91d70  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PipboyPerksData()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a91d80  bsresource/BSResourceEntryDB.h:534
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

// @f4 0x142a91dd0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyPerksData {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyPerksData();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyPerksData()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyPerksData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyPerksData

// @f4 0x142a91de0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyPerksData {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyPerksData();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyPerksData()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyPerksData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyPerksData

// @f4 0x142a91df0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyPerksData {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyPerksData();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyPerksData()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyPerksData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyPerksData

// @f4 0x142a91e00  game/interface/PipboyPerksData.cpp:40
namespace ns_init_PipboyPerksData_PerkChainClipKeySC {
class BSFixedString;

extern BSFixedString PipboyPerksData_PerkChainClipKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyPerksData_PerkChainClipKeySC();

// src: The initializer's string literal supplies the name.
void InitializeClipFixedString()
{
    BSFixedString_ctor_char(&PipboyPerksData_PerkChainClipKeySC, "Clip");
    atexit_atonexit(atexit_PipboyPerksData_PerkChainClipKeySC);
}
}   // namespace ns_init_PipboyPerksData_PerkChainClipKeySC

// @f4 0x142a91e30  game/interface/PipboyPerksData.cpp:43
namespace ns_init_PipboyPerksData_PerkChainListVisibilityKeySC {
class BSFixedString;

extern BSFixedString PipboyPerksData_PerkChainListVisibilityKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyPerksData_PerkChainListVisibilityKeySC();

// src: The initializer's string literal supplies the name.
void InitializeListVisibleFixedString()
{
    BSFixedString_ctor_char(&PipboyPerksData_PerkChainListVisibilityKeySC, "ListVisible");
    atexit_atonexit(atexit_PipboyPerksData_PerkChainListVisibilityKeySC);
}
}   // namespace ns_init_PipboyPerksData_PerkChainListVisibilityKeySC

// @f4 0x142a91e60  game/interface/PipboyPerksData.cpp:39
namespace ns_init_PipboyPerksData_PerkChainMaxRankKeySC {
class BSFixedString;

extern BSFixedString PipboyPerksData_PerkChainMaxRankKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyPerksData_PerkChainMaxRankKeySC();

// src: The initializer's string literal supplies the name.
void InitializeMaxRankFixedString()
{
    BSFixedString_ctor_char(&PipboyPerksData_PerkChainMaxRankKeySC, "MaxRank");
    atexit_atonexit(atexit_PipboyPerksData_PerkChainMaxRankKeySC);
}
}   // namespace ns_init_PipboyPerksData_PerkChainMaxRankKeySC

// @f4 0x142a91e90  game/interface/PipboyPerksData.cpp:37
class BSFixedString;

extern BSFixedString PipboyPerksData_PerkChainNameKeySC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_PipboyPerksData_PerkChainNameKeySC();
extern int atexit_atonexit(void (*cleanup)());

void init_PipboyPerksData_PerkChainNameKeySC()
{
    BSFixedString_ctor_char(&PipboyPerksData_PerkChainNameKeySC, "Name");
    atexit_atonexit(atexit_PipboyPerksData_PerkChainNameKeySC);
}

// @f4 0x142a91ec0  game/interface/PipboyPerksData.cpp:42
namespace ns_init_PipboyPerksData_PerkChainPerksKeySC {
class BSFixedString;

extern BSFixedString PipboyPerksData_PerkChainPerksKeySC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_PipboyPerksData_PerkChainPerksKeySC();
extern int atexit_atonexit(void (*cleanup)());

void init_PipboyPerksData_PerkChainPerksKeySC()
{
    BSFixedString_ctor_char(&PipboyPerksData_PerkChainPerksKeySC, "Perks");
    atexit_atonexit(atexit_PipboyPerksData_PerkChainPerksKeySC);
}
}   // namespace ns_init_PipboyPerksData_PerkChainPerksKeySC

// @f4 0x142a91ef0  game/interface/PipboyPerksData.cpp:38
namespace ns_init_PipboyPerksData_PerkChainRankKeySC {
class BSFixedString;

extern BSFixedString PipboyPerksData_PerkChainRankKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyPerksData_PerkChainRankKeySC();

// src: The initializer's string literal supplies the name.
void InitializeRankFixedString()
{
    BSFixedString_ctor_char(&PipboyPerksData_PerkChainRankKeySC, "Rank");
    atexit_atonexit(atexit_PipboyPerksData_PerkChainRankKeySC);
}
}   // namespace ns_init_PipboyPerksData_PerkChainRankKeySC

// @f4 0x142a91f20  game/interface/PipboyPerksData.cpp:41
namespace ns_init_PipboyPerksData_PerkChainSWFFileKeySC {
class BSFixedString;

extern BSFixedString PipboyPerksData_PerkChainSWFFileKeySC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_PipboyPerksData_PerkChainSWFFileKeySC();
extern int atexit_atonexit(void (*cleanup)());

void init_PipboyPerksData_PerkChainSWFFileKeySC()
{
    BSFixedString_ctor_char(&PipboyPerksData_PerkChainSWFFileKeySC, "SWFFile");
    atexit_atonexit(atexit_PipboyPerksData_PerkChainSWFFileKeySC);
}
}   // namespace ns_init_PipboyPerksData_PerkChainSWFFileKeySC

// @f4 0x142a91f50  game/interface/PipboyPerksData.cpp:44
namespace ns_init_PipboyPerksData_PerkDescriptionKeySC {
class BSFixedString;

extern BSFixedString PipboyPerksData_PerkDescriptionKeySC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_PipboyPerksData_PerkDescriptionKeySC();
extern int atexit_atonexit(void (*cleanup)());

void init_PipboyPerksData_PerkDescriptionKeySC()
{
    BSFixedString_ctor_char(&PipboyPerksData_PerkDescriptionKeySC, "Description");
    atexit_atonexit(atexit_PipboyPerksData_PerkDescriptionKeySC);
}
}   // namespace ns_init_PipboyPerksData_PerkDescriptionKeySC

// @f4 0x142a91f80  bscore/bscoremath.h:47
namespace ns_init_DEG_15_PipboyPerksData {
extern float DEG_1_PipboyPerksData;
extern float DEG_15_PipboyPerksData;

void init_DEG_15_PipboyPerksData()
{
	DEG_15_PipboyPerksData = 15.0f * DEG_1_PipboyPerksData;
}
}   // namespace ns_init_DEG_15_PipboyPerksData

// @f4 0x142a91fa0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_PipboyPerksData {
extern float DEG_TO_RAD_PipboyPerksData;
extern float DEG_1_PipboyPerksData;

void init_DEG_1_PipboyPerksData()
{
    DEG_1_PipboyPerksData = DEG_TO_RAD_PipboyPerksData;
}
}   // namespace ns_init_DEG_1_PipboyPerksData

// @f4 0x142a91fc0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_PipboyPerksData[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PipboyPerksData()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_PipboyPerksData, 0);
}

// @f4 0x142a91fd0  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_PipboyPerksData;
extern float fBS2HkScaleSC_PipboyPerksData;

float init_bhkConvert_fBS2HkScaleSC_PipboyPerksData()
{
    fBS2HkScaleSC_PipboyPerksData = 1.0f / fHk2BSScaleSC_PipboyPerksData;
    return 1.0f / fHk2BSScaleSC_PipboyPerksData;
}

// @f4 0x142a91ff0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyPerksData {
extern float DEG_15_PipboyPerksData;
extern float fMaxAngleToConsiderForwardC_PipboyPerksData;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyPerksData()
{
    fMaxAngleToConsiderForwardC_PipboyPerksData = DEG_15_PipboyPerksData;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyPerksData

// @f4 0x142a92010  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_PipboyPerksData {
extern float DEG_1_PipboyPerksData;
extern float fSmallAngleS_PipboyPerksData;

void init_Movement_Constants_fSmallAngleS_PipboyPerksData()
{
    fSmallAngleS_PipboyPerksData = DEG_1_PipboyPerksData;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PipboyPerksData

// @f4 0x142a92030  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboyPerksData {
extern float DEG_1_PipboyPerksData;
extern float fSmallAngleSpeedS_PipboyPerksData;

void init_Movement_Constants_fSmallAngleSpeedS_PipboyPerksData()
{
    fSmallAngleSpeedS_PipboyPerksData = DEG_1_PipboyPerksData;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboyPerksData

// @f4 0x142a92050  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboyPerksData {
extern float fBS2HkScaleSC_PipboyPerksData;
extern float vBS2HkScaleSC_PipboyPerksData;
extern float vBS2HkScaleSC_m128_f32_1_PipboyPerksData;
extern float vBS2HkScaleSC_m128_f32_2_PipboyPerksData;

void init_bhkConvert_vBS2HkScaleSC_PipboyPerksData()
{
	vBS2HkScaleSC_PipboyPerksData = fBS2HkScaleSC_PipboyPerksData;
	vBS2HkScaleSC_m128_f32_1_PipboyPerksData = fBS2HkScaleSC_PipboyPerksData;
	vBS2HkScaleSC_m128_f32_2_PipboyPerksData = fBS2HkScaleSC_PipboyPerksData;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboyPerksData

// @f4 0x142a92080  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_PipboyPerksData {
extern float fHk2BSScaleSC_PipboyPerksData;
extern float vHk2BSScaleSC_PipboyPerksData;
extern float vHk2BSScaleSC_m128_f32_1_PipboyPerksData;
extern float vHk2BSScaleSC_m128_f32_2_PipboyPerksData;

void init_bhkConvert_vHk2BSScaleSC_PipboyPerksData()
{
	vHk2BSScaleSC_PipboyPerksData = fHk2BSScaleSC_PipboyPerksData;
	vHk2BSScaleSC_m128_f32_1_PipboyPerksData = fHk2BSScaleSC_PipboyPerksData;
	vHk2BSScaleSC_m128_f32_2_PipboyPerksData = fHk2BSScaleSC_PipboyPerksData;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_PipboyPerksData

// @f4 0x142bd3b20
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyPerksData {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyPerksData()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyPerksData

// @f4 0x142bd3b80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyPerksData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyPerksData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyPerksData

// @f4 0x142bd3b90
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyPerksData()
{
}

// @f4 0x142bd3ba0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyPerksData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyPerksData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyPerksData

// @f4 0x142bd3bb0
namespace ns_atexit_PipboyPerksData_PerkChainClipKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPerksData_PerkChainClipKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyPerksData_PerkChainClipKeySC() { BSFixedString_dtor(&PipboyPerksData_PerkChainClipKeySC); }
}   // namespace ns_atexit_PipboyPerksData_PerkChainClipKeySC

// @f4 0x142bd3bc0
namespace ns_atexit_PipboyPerksData_PerkChainListVisibilityKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPerksData_PerkChainListVisibilityKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyPerksData_PerkChainListVisibilityKeySC() { BSFixedString_dtor(&PipboyPerksData_PerkChainListVisibilityKeySC); }
}   // namespace ns_atexit_PipboyPerksData_PerkChainListVisibilityKeySC

// @f4 0x142bd3bd0
namespace ns_atexit_PipboyPerksData_PerkChainMaxRankKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPerksData_PerkChainMaxRankKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyPerksData_PerkChainMaxRankKeySC() { BSFixedString_dtor(&PipboyPerksData_PerkChainMaxRankKeySC); }
}   // namespace ns_atexit_PipboyPerksData_PerkChainMaxRankKeySC

// @f4 0x142bd3be0
namespace ns_atexit_PipboyPerksData_PerkChainNameKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPerksData_PerkChainNameKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyPerksData_PerkChainNameKeySC() { BSFixedString_dtor(&PipboyPerksData_PerkChainNameKeySC); }
}   // namespace ns_atexit_PipboyPerksData_PerkChainNameKeySC

// @f4 0x142bd3bf0
namespace ns_atexit_PipboyPerksData_PerkChainPerksKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPerksData_PerkChainPerksKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyPerksData_PerkChainPerksKeySC() { BSFixedString_dtor(&PipboyPerksData_PerkChainPerksKeySC); }
}   // namespace ns_atexit_PipboyPerksData_PerkChainPerksKeySC

// @f4 0x142bd3c00
namespace ns_atexit_PipboyPerksData_PerkChainRankKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPerksData_PerkChainRankKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyPerksData_PerkChainRankKeySC() { BSFixedString_dtor(&PipboyPerksData_PerkChainRankKeySC); }
}   // namespace ns_atexit_PipboyPerksData_PerkChainRankKeySC

// @f4 0x142bd3c10
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPerksData_PerkChainSWFFileKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyPerksData_PerkChainSWFFileKeySC() { BSFixedString_dtor(&PipboyPerksData_PerkChainSWFFileKeySC); }

// @f4 0x142bd3c20
namespace ns_atexit_PipboyPerksData_PerkDescriptionKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPerksData_PerkDescriptionKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyPerksData_PerkDescriptionKeySC() { BSFixedString_dtor(&PipboyPerksData_PerkDescriptionKeySC); }
}   // namespace ns_atexit_PipboyPerksData_PerkDescriptionKeySC
