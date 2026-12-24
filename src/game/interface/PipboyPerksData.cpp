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

// @f4 0x140c332f0
namespace ns_PipboyPerksData_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool PipboyPerksData_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_PipboyPerksData_lambda_3917b636_operator_call

// @f4 0x140c33340
namespace ns_PipboyPerksData_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyPerksData_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_PipboyPerksData_lambda_4b841932_operator_call

// @f4 0x140c33390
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

extern PlayerCharacter* pPlayer_2;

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
            const BGSPerk* pStart = pPerk;
            do
            {
                ++aruiRankCount;
                if (pPlayer_2->Actor_GetPerkRank(pPerk))
                    aruiHighestEquippedRank = aruiRankCount;
                pPerk = pPerk->pNextPerk;
            } while (pPerk != pStart);
            return;
        }
        pPerk = pPerk->pNextPerk;
    }
    arLowestPerkInChain = apPerk;
    aruiHighestEquippedRank = pPlayer_2->Actor_GetPerkRank(apPerk);
    aruiRankCount = apPerk->Data.cNumRanks;
}
}   // namespace ns_PipboyPerksData_GetPerkRankInfo

// @f4 0x140c33450
namespace ns_PipboyPerksData_ctor {
void PipboyDataGroup_ctor(char*);
void BSTArrayBase_ctor(char*);
void BSTArrayHeapAllocator_ctor(char*);
extern char PipboyPerksData_vftable_PipboyDataGroup[];
extern char PipboyPerksData_vftable_BSTEventSink[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* PipboyPerksData_ctor(char* arg0, void* arg1, char* arg2)
{
    PipboyDataGroup_ctor(arg0);
    *reinterpret_cast<char**>((arg0 + 0xA0)) = arg2;
    *reinterpret_cast<char**>(arg0) = PipboyPerksData_vftable_PipboyDataGroup;
    *reinterpret_cast<char**>((arg0 + 0x98)) = PipboyPerksData_vftable_BSTEventSink;
    BSTArrayHeapAllocator_ctor((arg0 + 0xA8));
    BSTArrayBase_ctor((arg0 + 0xB8));
    BSTArrayHeapAllocator_ctor((arg0 + 0xC0));
    BSTArrayBase_ctor((arg0 + 0xD0));
    return arg0;
}
}   // namespace ns_PipboyPerksData_ctor

// @f4 0x140c33620
namespace ns_PipboyPerksData_DoClearData {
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
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* rootValue;           // A0
    PerksDataArray arrayA8;    // A8
    PerksDataArray arrayC0;    // C0
};

// src: RTTI (slot 2 of PipboyPerksData's vtable); the function's name is not known. Releases the data's value tree
// and frees its two arrays.
void PipboyPerksData_DoClearData(PipboyPerksDataView* data)
{
    PipboyArray_Clear(data->rootValue);
    data->arrayA8.FreeAll();
    data->arrayC0.FreeAll();
}
}   // namespace ns_PipboyPerksData_DoClearData

// @f4 0x140c33690
namespace ns_PipboyPerksData_DoClearSink {
// src: PC_PDB_2019 0x140c33690 (declaration types; members are read and written at byte offsets)

namespace PerkValueEvents {
    struct PerkValueChangedEvent;
}

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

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

template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

extern NiPointer<PlayerCharacter> pPlayer_2;  // the player

class PipboyDataGroup {
public:
    virtual ~PipboyDataGroup();
    uint8_t unk008[0x98 - 0x8];
};

// src: RTTI
class PipboyPerksData : public PipboyDataGroup, public BSTEventSink<PerkValueEvents::PerkValueChangedEvent> {
public:
    virtual void DoClearSink();
};

void PipboyPerksData::DoClearSink()
{
    if (pPlayer_2) {
        pPlayer_2->perkValueChangedSource.UnregisterSink(this);
    }
}
}   // namespace ns_PipboyPerksData_DoClearSink

// @f4 0x140c336d0
namespace ns_PipboyPerksData_ProcessEvent {
extern unsigned char pPlayer_2[];
extern unsigned char hPlayer_2[];
int PipboyArray_GetSize(__int64);
void PipboyDataGroup_LockDataGroup(__int64);
void PipboyDataGroup_UnlockDataGroup(__int64);
void PipboyPerksData_UpdatePerkChainRank(__int64, __int64, int);
unsigned char Actor_GetPerkRank(__int64, __int64);

int PipboyPerksData_ProcessEvent(__int64 a0, __int64 a1)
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
    unsigned char v1037;
    unsigned int v1046;
    __int64 v1047;
    unsigned int v1052;
    __int64 v1063;
    __int64 v1064;
    __int64 v1065;
    unsigned int v1070;
    __int64 v1079;
    __int64 v1080;
    __int64 v1081;
    unsigned char v1086;

    __int64 v1097;
    __int64 v1098;
    __int64 v1099;
    unsigned int v1100;
    __int64 v1101;
    __int64 v1115;
    unsigned int v1132;
    v1009 = (unsigned int)((int)(*(int*)hPlayer_2));
    v1010 = (__int64)((__int64)(a1));
    v1011 = (__int64)((__int64)(a0));
    __int64 v1096;
    if ((int)*(int*)((char*)((__int64)(a1)) + 4) == (int)(v1009)) {
        v1012 = (__int64)((__int64)(a0) + (__int64)(-152));
        PipboyDataGroup_LockDataGroup((__int64)(v1012));
        v1026 = (__int64)(*(__int64*)((char*)(v1010) + 8));
        v1027 = (unsigned int)((unsigned int)0);
        v1028 = (unsigned int)((unsigned int)(v1027));
        auto t1 = v1026 != (__int64)0 ? *(__int64*)((char*)(v1026) + 128) : v1027;
        v1029 = (__int64)(t1);
        if (v1029 != (__int64)0) {
            v1030 = (unsigned int)(*(unsigned char*)((char*)(v1026) + 89));
            do {
                if ((signed char)*(unsigned char*)((char*)(v1029) + 89) <= (signed char)((unsigned char)(v1030))) goto LCopy;
                v1029 = (__int64)(*(__int64*)((char*)(v1029) + 128));
            } while (v1029 != (__int64)0);
        }
        v1031 = (__int64)((__int64)(*(__int64*)pPlayer_2));
        v1032 = (__int64)(v1026);
        v1037 = (unsigned char)Actor_GetPerkRank((__int64)(v1031), (__int64)(v1032));
        v1046 = (unsigned int)(v1037);
        LocalL:;
        v1047 = (__int64)(*(__int64*)((char*)(v1011) + 8));
        v1052 = (int)PipboyArray_GetSize((__int64)(v1047));
        if (v1052 == (unsigned int)0) goto L140c337e9;
        do {
            v1063 = (__int64)(*(__int64*)((char*)(v1011) + 16));
            v1064 = (unsigned int)((unsigned int)(v1027));
            if ((__int64)*(__int64*)((char*)(v1063) + (v1064)*8) == v1026) goto LType;
            v1065 = (__int64)(*(__int64*)((char*)(v1011) + 8));
            v1027 = (unsigned int)((unsigned int)(v1027) + (unsigned int)1);
            v1070 = (int)PipboyArray_GetSize((__int64)(v1065));
        } while ((unsigned int)(v1027) < v1070);
        goto L140c337e9;
        LCopy:;
        v1026 = (__int64)(v1029);
        v1046 = (unsigned int)((unsigned int)(v1027));
        v1079 = (__int64)(v1029);
        do {
            v1080 = (__int64)((__int64)(*(__int64*)pPlayer_2));
            v1081 = (__int64)(v1029);
            v1028 = (unsigned int)(v1028 + (unsigned int)1);
            v1086 = (unsigned char)Actor_GetPerkRank((__int64)(v1080), (__int64)(v1081));
            v1029 = (__int64)(*(__int64*)((char*)(v1029) + 128));
            v1046 = (unsigned int)((v1086 != (unsigned char)0) ? v1028 : v1046);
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

// @f4 0x140c33820
namespace ns_PipboyPerksData_UpdatePerkChainRank {
class BSFixedString
{
public:
    const char* data;
    bool operator==(const BSFixedString& rhs) const { return data == rhs.data; }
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
    virtual void NotifyChanged();

    uint64_t unk08;
    uint64_t unk10;
    uint32_t uiValue;
    uint32_t unk1c;
};

struct PipboyMemberEntry
{
    BSFixedString key;
    PipboyValue* value;
    PipboyMemberEntry* next;
};

struct PipboyMemberMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint8_t unk08[8];
    PipboyMemberEntry* sentinel;
    uint8_t unk18[8];
    PipboyMemberEntry* entries;

    __forceinline PipboyMemberEntry* FindEntry(const BSFixedString& arKey) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(arKey.data), 0);
        if (entries)
        {
            PipboyMemberEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next)
            {
                PipboyMemberEntry* result = 0;
                do
                {
                    if (entry->key == arKey)
                    {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
                return result;
            }
        }
        return 0;
    }
};

class PipboyObject : public PipboyValue
{
public:
    PipboyMemberMap MemberMap;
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
    PipboyMemberEntry* entry = arPerkChain.MemberMap.FindEntry(PipboyPerksData_PerkChainRankKeySC);
    if (entry)
    {
        found = entry->value;
    }

    if (found->uiValue != auiNewRank)
    {
        found->uiValue = auiNewRank;
        found->NotifyChanged();
    }
}
}   // namespace ns_PipboyPerksData_UpdatePerkChainRank

// @f4 0x140c338d0
namespace ns_PipboyPerksData_GetPerkChainName {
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
    virtual char* GetFlag();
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
    char* flag = inner.GetFlag();
    if (flag && *flag)
        return flag;
    return Fallback();
}
}   // namespace ns_PipboyPerksData_GetPerkChainName

// @f4 0x140c33d90
namespace ns_PipboyPerksData_lambda_d3590da7_operator_call {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool PipboyPerksData_lambda_d3590da7_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char*)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_PipboyPerksData_lambda_d3590da7_operator_call

// @f4 0x140c33e10
namespace ns_PipboyPerksData_lambda_02b8c4f7_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool PipboyPerksData_lambda_02b8c4f7_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_PipboyPerksData_lambda_02b8c4f7_operator_call

// @f4 0x140c33ea0
namespace ns_PipboyPerksData_lambda_7ba65c74_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PipboyPerksData_lambda_7ba65c74_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_PipboyPerksData_lambda_7ba65c74_operator_call

// @f4 0x140c33ec0
namespace ns_PipboyPerksData_lambda_7ba65c74_helper_func_cdecl {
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
}   // namespace ns_PipboyPerksData_lambda_7ba65c74_helper_func_cdecl

// @f4 0x140c33f10
namespace ns_PipboyPerksData_lambda_5a2a39a1_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyPerksData_lambda_5a2a39a1_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_PipboyPerksData_lambda_5a2a39a1_operator_call

// @f4 0x140c33f60
namespace ns_PipboyPerksData_lambda_5a2a39a1_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyPerksData_lambda_5a2a39a1_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_PipboyPerksData_lambda_5a2a39a1_helper_func_cdecl

// @f4 0x140c33fc0
namespace ns_BSTBTreePolicy_ClearEachImpl_BGSPerk {
extern void BSTBTreePolicy_ClearNode_BGSPerk(void* self, void* a2, void* arg, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearEachImpl_BGSPerk(void* self, void* arg, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    BSTBTreePolicy_ClearNode_BGSPerk(self, base + 0x10, arg, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearEachImpl_BGSPerk

// @f4 0x140c34020
namespace ns_BSTBTreePolicy_ClearNode_BGSPerk {
struct TreeNode;

struct TreeOwner {
    char field_00[0xc];
    int total;
    char field_10[8];
    TreeNode* free_list;
};

struct TreeNode {
    char field_00[0x30];
    TreeNode* children[7];
    unsigned int count;
};

extern void BSTObjectArenaScrapAlloc_Deallocate(TreeOwner* owner, TreeNode* node);

// Recursively releases a node and its children, either freeing or recycling it.
void BSTBTreePolicy_ClearNode_BGSPerk(TreeOwner* owner, TreeNode** slot, void* context, bool release)
{
    TreeNode* node = *slot;
    if (node != 0) {
        unsigned int count = node->count;
        if (count != 0) {
            TreeNode** child = node->children;
            do {
                BSTBTreePolicy_ClearNode_BGSPerk(owner, child, context, release);
                ++child;
                --count;
            } while (count != 0);
            BSTBTreePolicy_ClearNode_BGSPerk(owner, child, context, release);
        }
        if (release) {
            BSTObjectArenaScrapAlloc_Deallocate(owner, node);
            owner->total -= 6;
        } else {
            node->children[0] = owner->free_list;
            node->count = 0;
            owner->free_list = node;
        }
    }
    *slot = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearNode_BGSPerk

// @f4 0x140c34100
namespace ns_TESDataHandler_ForEachFormOfType_lambda_81c2fc9a {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int PipboyPerksData_lambda_81c2fc9a_operator_call(void* context, void* item);

void TESDataHandler_ForEachFormOfType_lambda_81c2fc9a(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && PipboyPerksData_lambda_81c2fc9a_operator_call(context, item) == 0) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_81c2fc9a

// @f4 0x140c34170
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
    Node *node, unsigned &split, EntryAccum &result, const Key &key,
    const Key &value, PreviousValueInvokedDetect<NoOpFunctor> &existing,
    bool unique) {
  const unsigned size = node->size;
  unsigned lo = 0, hi = size;
  while (lo < hi) {
    const unsigned mid = (lo + hi) >> 1;
    if (key <= node->keys[mid].key)
      hi = mid;
    else
      lo = mid + 1;
  }
  if (hi < size && node->keys[hi].key == key) {
    if (!unique) {
      existing.countAdded = 0;
      return true;
    }
    existing.countAdded = 0;
    return false;
  }
  EntryAccum incoming;
  incoming.right = 0;
  Node *child = node->children[hi];
  if (child) {
    bool ok = InsertEntry(child, split, incoming, key, value, existing, unique);
    if (!split)
      return ok;
  } else {
    incoming.entry.key = key;
    split = 1;
  }
  if (size < Capacity) {
    node->BSTBTreePolicy_ShiftRight_BGSPerk(hi, size);
    new (node->keys + hi) Entry(incoming.entry);
    node->children[hi + 1] = incoming.right;
    node->size = size + 1;
    split = 0;
    return true;
  }
  Node *right = BSTBTreePolicy_NewNode_BGSPerk();
  if (hi < Half) {
    result.BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BGSPerk(node, Half - 1);
    const unsigned moveCount = Half - 1 - hi;
    if (moveCount) {
      size_t bytes = moveCount * sizeof(Entry);
      memmove_s(node->keys + hi + 1, bytes, node->keys + hi, bytes);
      bytes = moveCount * sizeof(Node *);
      memmove_s(node->children + 2 + hi, bytes, node->children + 1 + hi, bytes);
    }
    new (node->keys + hi) Entry(incoming.entry);
    node->children[hi + 1] = incoming.right;
    memcpy_s(right->keys, Half * sizeof(Entry), node->keys + Half,
             Half * sizeof(Entry));
    memcpy_s(right->children + 1, Half * sizeof(Node *),
             node->children + Half + 1, Half * sizeof(Node *));
  } else {
    unsigned dest = 0;
    const unsigned shift = hi - Half;
    if (shift) {
      result.BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BGSPerk(node, Half);
      const unsigned prefix = shift - 1;
      right->BSTBTreePolicy_MoveToNode_BGSPerk(0, node, Half + 1, prefix);
      new (right->keys + prefix) Entry(incoming.entry);
      right->children[prefix + 1] = incoming.right;
      dest = shift;
    } else {
      result.entry.key = incoming.entry.key;
      result.right = incoming.right;
    }
    if (dest < Half)
      right->BSTBTreePolicy_MoveToNode_BGSPerk(dest, node, Half + dest, Half - dest);
  }
  node->size = Half;
  right->size = Half;
  right->children[0] = result.right;
  result.right = right;
  return true;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_BGSPerk_PreviousValueInvokedDetect

// @f4 0x140c34450
namespace ns_BSTBTreePolicy_InsertEntry_BGSPerk_BSTScrapSet {
// Stand-ins (Q5 flagged until include/ has these).
struct Node {
    void* f00;            // +0x00
    char pad08[0x28];     // +0x08 .. +0x2f (Q4 debt)
    Node* f30;    // +0x30
    void* f38;            // +0x38
    char pad40[0x28];     // +0x40 .. +0x67 (Q4 debt)
    int f68;              // +0x68
};

struct Cls {
    char pad00[0x08];     // Q4 debt
    int f8;               // +0x08
    int fc;               // +0x0c
    char pad10[0x08];     // Q4 debt
    Node* f18;   // +0x18
};

struct LocalA {
    void* f0;
    void* f8;
};

struct LocalS {
    uint64_t f0;
    int f8;
};

extern bool BSTBTreePolicy_InsertEntry_BGSPerk_PreviousValueInvokedDetect(Cls*, Node*, int*, LocalA*, void*, void*, LocalS*, bool);
extern void* BSTObjectArenaScrapAlloc_Allocate(Cls*, int);

bool BSTBTreePolicy_InsertEntry_BGSPerk_BSTScrapSet(Cls* self, Node** pp, void* p3, void* p4, uint64_t p5, bool p6)
{
    Node* cur = *pp;
    LocalA a;
    a.f8 = 0;
    int status = 0;
    LocalS s;
    s.f0 = p5;
    s.f8 = 1;
    bool ok = BSTBTreePolicy_InsertEntry_BGSPerk_PreviousValueInvokedDetect(self, cur, &status, &a, p3, p4, &s, p6);
    if (status != 0) {
        Node* n = self->f18;
        if (n != 0) {
            self->f18 = n->f30;
        } else {
            n = (Node*)BSTObjectArenaScrapAlloc_Allocate(self, 0x80);
            self->fc += 6;
        }
        n->f68 = 1;
        n->f30 = cur;
        n->f00 = a.f0;
        n->f38 = a.f8;
        *pp = n;
    }
    self->f8 += s.f8;
    return ok;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_BGSPerk_BSTScrapSet

// @f4 0x140c34530
namespace ns_BSTBTreePolicy_InsertEntryAtRoot_BGSPerk {
struct Node {
    char field_00[0x30];
    Node* next;
    char field_38[0x30];
    uint32_t field_68;
};

struct Pool {
    char field_00[0xc];
    uint32_t count;
    Node* root;
    Node* freeList;
};

Node* BSTObjectArenaScrapAlloc_Allocate(Pool* pool, uint32_t size);
bool BSTBTreePolicy_InsertEntry_BGSPerk_BSTScrapSet(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool BSTBTreePolicy_InsertEntryAtRoot_BGSPerk(Pool* pool, void* first, void* second, void* third, bool flag)
{
    if (!pool->root) {
        Node* node = pool->freeList;
        if (node) {
            pool->freeList = node->next;
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
            pool->count += 6;
        }
        node->field_68 = 0;
        pool->root = node;
        node->next = 0;
    }
    return BSTBTreePolicy_InsertEntry_BGSPerk_BSTScrapSet(pool, &pool->root, first, second, third, flag);
}
}   // namespace ns_BSTBTreePolicy_InsertEntryAtRoot_BGSPerk

// @f4 0x140c345d0
namespace ns_BSTBTreePolicy_Search_BGSPerk {
// addr: 0x140063c60
// src: reasoned from disassembly
class TESObjectREFR;

struct NoOpSearchFunctor
{
};

// Node of the b-tree: up to 6 keys and 7 child pointers, the key count at the end.
struct BTreeSearchNode
{
    TESObjectREFR * m_keys[6];
    BTreeSearchNode * m_children[7];
    unsigned int m_uiCount;
};

// Descends the tree from apNode following the key arKey refers to, binary
// searching each level; true if a key compares equal, false at a null child.
bool BSTBTreePolicy_Search_BGSPerk(BTreeSearchNode const * apNode, TESObjectREFR * const & arKey, NoOpSearchFunctor & arFunctor)
{
    BTreeSearchNode const * pNode = apNode;
    bool bResult = false;
    for (;;)
    {
        unsigned int uiCount = pNode->m_uiCount;
        unsigned int uiLow = 0;
        unsigned int uiHigh = uiCount;
        if (uiCount)
        {
            TESObjectREFR * pKey = arKey;
            while (uiLow < uiHigh)
            {
                unsigned int uiMid = (uiLow + uiHigh) >> 1;
                if (pKey <= pNode->m_keys[uiMid])
                    uiHigh = uiMid;
                else
                    uiLow = uiMid + 1;
            }
            if (uiHigh < uiCount && pNode->m_keys[uiHigh] == pKey)
            {
                bResult = true;
                break;
            }
        }
        pNode = pNode->m_children[uiHigh];
        if (!pNode)
            break;
    }
    return bResult;
}
}   // namespace ns_BSTBTreePolicy_Search_BGSPerk

// @f4 0x140c34650
namespace ns_BSTBTreePolicy_SetAtImpl_BGSPerk_NoOpFunctor {
struct Arg;
void BSTBTreePolicy_InsertEntryAtRoot_BGSPerk(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void BSTBTreePolicy_SetAtImpl_BGSPerk_NoOpFunctor(Arg* a, Arg* b, Arg* c, Arg* d)
{
    BSTBTreePolicy_InsertEntryAtRoot_BGSPerk(a, b, c, d, false);
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_BGSPerk_NoOpFunctor

// @f4 0x140c34670
namespace ns_BSTBTree_ctor_BGSPerk {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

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

// @f4 0x140c346c0
namespace ns_BSTBTreePolicy_ctor_BGSPerk {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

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

// @f4 0x140c34710
namespace ns_BSTHashMapBase_ctor_BGSPerk {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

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

// @f4 0x140c34760
namespace ns_BSTScrapSet_BGSPerk_ctor {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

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
}   // namespace ns_BSTScrapSet_BGSPerk_ctor

// @f4 0x140c34800
namespace ns_BSTBTreePolicy_dtor_BGSPerk {
struct Node {
    uint8_t unk00[0x30];
    union {
        void* children[7];
        Node* next;
    };
    uint32_t count;
};

struct Tree;
extern "C" void BSTBTreePolicy_ClearNode_BGSPerk(Tree* self, void** child, void* scratch, bool flag);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(Tree* self, void* node);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(Tree* self);

struct Tree {
    uint64_t unk00;
    uint32_t size;
    int32_t cap;
    Node* root;
    Node* freeList;

    void BSTBTreePolicy_dtor_BGSPerk();
};

void Tree::BSTBTreePolicy_dtor_BGSPerk() {
    Node* r = root;
    if (r != nullptr) {
        uint32_t n = r->count;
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
        cap -= 6;
    }
    root = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    for (Node* cur = freeList; cur != nullptr; ) {
        Node* p = cur;
        cur = cur->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, p);
    }
    size = 0;
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTBTreePolicy_dtor_BGSPerk

// @f4 0x140c34974
namespace ns_PipboyPerksData_vector_deleting_dtor {
// src: PC_PDB_2019 0x140c05010
class PipboyThrottleManager;
class PipboyValue;
struct PipboyValueChangedEvent;

// src: RTTI, primary base of PipboyPerksData
class PipboyDataGroup
{
public:
    PipboyDataGroup(PipboyThrottleManager&, PipboyValue&);
    virtual ~PipboyDataGroup();

private:
    // src: reasoned from the constructor dependencies and event sink offset
    PipboyThrottleManager& throttleManager;
    PipboyValue& root;
    CRITICAL_SECTION lock;
    BSTEventSource<PipboyValueChangedEvent> valueChanged;
};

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

// @f4 0x140c34a30
namespace ns_BSTArray_BGSPerk_BSTArrayHeapAllocator_Add_PipboyPerksData {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BGSPerk_BSTArrayHeapAllocator_Add_PipboyPerksData(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BGSPerk_BSTArrayHeapAllocator_Add_PipboyPerksData

// @f4 0x140c34aa0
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

// @f4 0x140c34ae0
namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BGSPerk {
extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* destination, uint64_t destinationSize, const void* source, uint64_t byteCount);

struct Output
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct SourceTable
{
    uint64_t unknown000[6];
    uint64_t unknown030[2];
};

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BGSPerk(Output* output, SourceTable* table, uint32_t index)
{
    memcpy_s(output, 8, &table->unknown000[index], 8);
    output->unknown008 = table->unknown030[index + 1];
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BGSPerk

// @f4 0x140c34b30
namespace ns_BSTBTreePolicy_ClearImpl_BGSPerk {
struct TreeNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    TreeNode* next;
};

// A visitor that does nothing with the nodes it is shown.
struct IgnoreNodes {
    IgnoreNodes() {}
};

struct Tree {
    void BSTBTreePolicy_ClearNode_BGSPerk(TreeNode** root, const IgnoreNodes& visitor, bool releaseNodes);
    void BSTObjectArenaScrapAlloc_Deallocate(TreeNode* node);
    void BSTBTreePolicy_ClearImpl_BGSPerk(bool releaseNodes);

    uint64_t unk00;
    uint32_t count;
    TreeNode* root;
    TreeNode* spareNodes;
};

// Empties the tree. When asked to release the nodes, the chain of spare nodes is released as well.
void Tree::BSTBTreePolicy_ClearImpl_BGSPerk(bool releaseNodes)
{
    BSTBTreePolicy_ClearNode_BGSPerk(&root, IgnoreNodes(), releaseNodes);
    if (releaseNodes) {
        TreeNode* node = spareNodes;
        while (node) {
            TreeNode* current = node;
            node = node->next;
            BSTObjectArenaScrapAlloc_Deallocate(current);
        }
    }
    count = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearImpl_BGSPerk

// @f4 0x140c34b90
namespace ns_BSTBTreePolicy_DeleteNode_BGSPerk {
void BSTObjectArenaScrapAlloc_Deallocate(void);

void BSTBTreePolicy_DeleteNode_BGSPerk(void* apArg1, void* apArg2, uint8_t apArg3)
{
    void* obj = apArg1;
    if (apArg3 != 0)
    {
        BSTObjectArenaScrapAlloc_Deallocate();
        *((int32_t*)((uintptr_t)obj + 0xc)) -= 6;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x18));
        *((int32_t*)((uintptr_t)apArg2 + 0x68)) = 0;
        *((void**)((uintptr_t)apArg2 + 0x30)) = value;
        *((void**)((uintptr_t)obj + 0x18)) = apArg2;
    }
}
}   // namespace ns_BSTBTreePolicy_DeleteNode_BGSPerk

// @f4 0x140c34be0
namespace ns_BSTBTreePolicy_MoveToNode_BGSPerk {
// Copies a run of elements to the destination, then the matching run seven elements further on.
void BSTBTreePolicy_MoveToNode_BGSPerk(uint64_t* destination, uint32_t destinationIndex, const uint64_t* source, uint32_t sourceIndex, uint32_t count)
{
    if (count != 0) {
        size_t bytes = count * sizeof(uint64_t);
        size_t to = destinationIndex;
        size_t from = sourceIndex;
        memcpy_s(&destination[to], bytes, &source[from], bytes);
        memcpy_s(&destination[to + 7], bytes, &source[from + 7], bytes);
    }
}
}   // namespace ns_BSTBTreePolicy_MoveToNode_BGSPerk

// @f4 0x140c34c60
namespace ns_BSTBTreePolicy_NewNode_BGSPerk {
extern void* BSTObjectArenaScrapAlloc_Allocate(void* pool, uint32_t size);

void* BSTBTreePolicy_NewNode_BGSPerk(void* pool)
{
    uint8_t* node = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pool) + 0x18);
    if (node != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(pool) + 0x18) =
            *reinterpret_cast<void**>(node + 0x30);
    } else {
        node = static_cast<uint8_t*>(BSTObjectArenaScrapAlloc_Allocate(pool, 0x80));
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pool) + 0xc) += 6;
    }
    *reinterpret_cast<void**>(node + 0x30) = nullptr;
    *reinterpret_cast<uint32_t*>(node + 0x68) = 0;
    return node;
}
}   // namespace ns_BSTBTreePolicy_NewNode_BGSPerk

// @f4 0x140c34cc0
namespace ns_BSTBTreePolicy_QContainsKeyImpl_BGSPerk {
struct BTreeNode
{
    uint64_t keys[6];
    BTreeNode* children[7];
    uint32_t count;
};

struct BTreeSet
{
    uint64_t unk00;
    uint64_t unk08;
    BTreeNode* root;
};
bool BSTBTreePolicy_QContainsKeyImpl_BGSPerk(BTreeSet* set, const uint64_t& key)
{
    if (set->root)
    {
        bool found = false;
        BTreeNode* node = set->root;
        do
        {
            uint32_t count = node->count;
            uint32_t lo = 0;
            uint32_t hi = count;
            while (lo < hi)
            {
                uint32_t mid = (lo + hi) >> 1;
                if (key <= node->keys[mid])
                    hi = mid;
                else
                    lo = mid + 1;
            }
            if (hi < count && node->keys[hi] == key)
            {
                found = true;
                break;
            }
            node = node->children[hi];
        } while (node);
        return found;
    }
    return false;
}
}   // namespace ns_BSTBTreePolicy_QContainsKeyImpl_BGSPerk

// @f4 0x140c34db0
namespace ns_BSTBTreePolicy_SetAtImpl_BGSPerk_BSTScrapSet {
struct BTreeNode {
    uint64_t keys[6];
    BTreeNode* children[7];
    uint32_t count;
};

struct BTree {
    void* field_0;
    uint32_t size;
    uint32_t nodeCount;
    BTreeNode* root;
    BTreeNode* freeList;
};

struct BTreeSplit {
    uint64_t key;
    BTreeNode* right;
};

struct BTreeInsertState {
    bool* owner;
    uint32_t added;
};

BTreeNode* BSTObjectArenaScrapAlloc_Allocate(BTree* tree, uint32_t size);
bool BSTBTreePolicy_InsertEntry_BGSPerk_PreviousValueInvokedDetect(BTree* tree, BTreeNode* node, int* split, BTreeSplit* result, const uint64_t* key, void* value,
                   BTreeInsertState* state, bool replace);

bool BSTBTreePolicy_SetAtImpl_BGSPerk_BSTScrapSet(BTree* tree, const uint64_t* key, void* value)
{
    if (!tree->root) {
        BTreeNode* node = tree->freeList;
        if (node) {
            tree->freeList = node->children[0];
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
            tree->nodeCount += 6;
        }
        node->count = 0;
        tree->root = node;
        node->children[0] = 0;
    }
    BTreeNode* root = tree->root;
    bool seen;
    BTreeSplit result;
    result.right = 0;
    int split = 0;
    BTreeInsertState state = { &seen, 1 };
    bool added = BSTBTreePolicy_InsertEntry_BGSPerk_PreviousValueInvokedDetect(tree, root, &split, &result, key, value, &state, false);
    if (split) {
        BTreeNode* node = tree->freeList;
        if (node) {
            tree->freeList = node->children[0];
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
            tree->nodeCount += 6;
        }
        node->count = 1;
        node->children[0] = root;
        node->keys[0] = result.key;
        node->children[1] = result.right;
        tree->root = node;
    }
    tree->size += state.added;
    return added;
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_BGSPerk_BSTScrapSet

// @f4 0x140c34f20
namespace ns_BSTBTreePolicy_ShiftRight_BGSPerk {
// Shifts the slots above index up by one in both 64-bit arrays.
void BSTBTreePolicy_ShiftRight_BGSPerk(uint64_t* items, uint32_t index, uint32_t last)
{
    uint32_t count = last - index;
    if (count == 0)
        return;

    memmove_s(items + index + 1, count * sizeof(uint64_t), items + index, count * sizeof(uint64_t));
    memmove_s(items + index + 8, count * sizeof(uint64_t), items + index + 7, count * sizeof(uint64_t));
}
}   // namespace ns_BSTBTreePolicy_ShiftRight_BGSPerk

// @f4 0x142a91d40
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

// @f4 0x142a91d70
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PipboyPerksData {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PipboyPerksData()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PipboyPerksData

// @f4 0x142a91d80
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_PipboyPerksData {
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
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_PipboyPerksData

// @f4 0x142a91dd0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyPerksData {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyPerksData();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyPerksData()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyPerksData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyPerksData

// @f4 0x142a91de0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyPerksData {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyPerksData();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyPerksData()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyPerksData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyPerksData

// @f4 0x142a91df0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyPerksData {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyPerksData();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyPerksData()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyPerksData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyPerksData

// @f4 0x142a91e00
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

// @f4 0x142a91e30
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

// @f4 0x142a91e60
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

// @f4 0x142a91e90
namespace ns_init_PipboyPerksData_PerkChainNameKeySC {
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
}   // namespace ns_init_PipboyPerksData_PerkChainNameKeySC

// @f4 0x142a91ec0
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

// @f4 0x142a91ef0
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

// @f4 0x142a91f20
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

// @f4 0x142a91f50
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

// @f4 0x142a91f80
namespace ns_init_DEG_15_PipboyPerksData {
extern float DEG_1_PipboyPerksData;
extern float real_41700000;
extern float DEG_15_PipboyPerksData;

void init_DEG_15_PipboyPerksData()
{
	DEG_15_PipboyPerksData = real_41700000 * DEG_1_PipboyPerksData;
}
}   // namespace ns_init_DEG_15_PipboyPerksData

// @f4 0x142a91fa0
namespace ns_init_DEG_1_PipboyPerksData {
extern float DEG_TO_RAD_PipboyPerksData;
extern float DEG_1_PipboyPerksData;

void init_DEG_1_PipboyPerksData()
{
    DEG_1_PipboyPerksData = DEG_TO_RAD_PipboyPerksData;
}
}   // namespace ns_init_DEG_1_PipboyPerksData

// @f4 0x142a91fc0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_PipboyPerksData {
extern unsigned char EmptyIdentifierSC_PipboyPerksData[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PipboyPerksData()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_PipboyPerksData, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_PipboyPerksData

// @f4 0x142a91fd0
namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboyPerksData {
extern float fHk2BSScaleSC_PipboyPerksData;
extern float fBS2HkScaleSC_PipboyPerksData;

float init_bhkConvert_fBS2HkScaleSC_PipboyPerksData()
{
    fBS2HkScaleSC_PipboyPerksData = 1.0f / fHk2BSScaleSC_PipboyPerksData;
    return 1.0f / fHk2BSScaleSC_PipboyPerksData;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboyPerksData

// @f4 0x142a91ff0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyPerksData {
extern float DEG_15_PipboyPerksData;
extern float fMaxAngleToConsiderForwardC_PipboyPerksData;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyPerksData()
{
    fMaxAngleToConsiderForwardC_PipboyPerksData = DEG_15_PipboyPerksData;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyPerksData

// @f4 0x142a92010
namespace ns_init_Movement_Constants_fSmallAngleS_PipboyPerksData {
extern float DEG_1_PipboyPerksData;
extern float fSmallAngleS_PipboyPerksData;

void init_Movement_Constants_fSmallAngleS_PipboyPerksData()
{
    fSmallAngleS_PipboyPerksData = DEG_1_PipboyPerksData;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PipboyPerksData

// @f4 0x142a92030
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboyPerksData {
extern float DEG_1_PipboyPerksData;
extern float fSmallAngleSpeedS_PipboyPerksData;

void init_Movement_Constants_fSmallAngleSpeedS_PipboyPerksData()
{
    fSmallAngleSpeedS_PipboyPerksData = DEG_1_PipboyPerksData;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboyPerksData

// @f4 0x142a92050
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

// @f4 0x142a92080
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
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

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
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyPerksData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyPerksData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyPerksData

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
namespace ns_atexit_PipboyPerksData_PerkChainSWFFileKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPerksData_PerkChainSWFFileKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyPerksData_PerkChainSWFFileKeySC() { BSFixedString_dtor(&PipboyPerksData_PerkChainSWFFileKeySC); }
}   // namespace ns_atexit_PipboyPerksData_PerkChainSWFFileKeySC

// @f4 0x142bd3c20
namespace ns_atexit_PipboyPerksData_PerkDescriptionKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPerksData_PerkDescriptionKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyPerksData_PerkDescriptionKeySC() { BSFixedString_dtor(&PipboyPerksData_PerkDescriptionKeySC); }
}   // namespace ns_atexit_PipboyPerksData_PerkDescriptionKeySC
