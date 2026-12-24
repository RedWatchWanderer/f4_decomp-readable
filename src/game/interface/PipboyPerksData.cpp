// Functions of game/interface/PipboyPerksData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140c332f0
namespace ns_lambda_3917b636_operator_call_PipboyPerksData {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_operator_call_PipboyPerksData(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_3917b636_operator_call_PipboyPerksData

// @f4 0x140c33340
namespace ns_lambda_4b841932_operator_call_PipboyPerksData {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_PipboyPerksData(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_PipboyPerksData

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
extern char PipboyPerksData_vftable[];
extern char PipboyPerksData_vftable_2[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* PipboyPerksData_ctor(char* arg0, void* arg1, char* arg2)
{
    PipboyDataGroup_ctor(arg0);
    *reinterpret_cast<char**>((arg0 + 0xA0)) = arg2;
    *reinterpret_cast<char**>(arg0) = PipboyPerksData_vftable;
    *reinterpret_cast<char**>((arg0 + 0x98)) = PipboyPerksData_vftable_2;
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
                if ((signed char)*(unsigned char*)((char*)(v1029) + 89) <= (signed char)((unsigned char)(v1030))) goto L140c3378d;
                v1029 = (__int64)(*(__int64*)((char*)(v1029) + 128));
            } while (v1029 != (__int64)0);
        }
        v1031 = (__int64)((__int64)(*(__int64*)pPlayer_2));
        v1032 = (__int64)(v1026);
        v1037 = (unsigned char)Actor_GetPerkRank((__int64)(v1031), (__int64)(v1032));
        v1046 = (unsigned int)(v1037);
        L140c33758:;
        v1047 = (__int64)(*(__int64*)((char*)(v1011) + 8));
        v1052 = (int)PipboyArray_GetSize((__int64)(v1047));
        if (v1052 == (unsigned int)0) goto L140c337e9;
        do {
            v1063 = (__int64)(*(__int64*)((char*)(v1011) + 16));
            v1064 = (unsigned int)((unsigned int)(v1027));
            if ((__int64)*(__int64*)((char*)(v1063) + (v1064)*8) == v1026) goto L140c337cb;
            v1065 = (__int64)(*(__int64*)((char*)(v1011) + 8));
            v1027 = (unsigned int)((unsigned int)(v1027) + (unsigned int)1);
            v1070 = (int)PipboyArray_GetSize((__int64)(v1065));
        } while ((unsigned int)(v1027) < v1070);
        goto L140c337e9;
        L140c3378d:;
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
        goto L140c33758;
        L140c337cb:;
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
namespace ns_lambda_d3590da7_operator_call {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_d3590da7_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation((char*)BSTSingletonSDMBase_pinstanceS_2 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_lambda_d3590da7_operator_call

// @f4 0x140c33e10
namespace ns_lambda_02b8c4f7_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_02b8c4f7_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_02b8c4f7_operator_call

// @f4 0x140c33ea0
namespace ns_lambda_7ba65c74_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_7ba65c74_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_7ba65c74_operator_call

// @f4 0x140c33ec0
namespace ns_lambda_7ba65c74_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_7ba65c74_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, sink);
    return true;
}
}   // namespace ns_lambda_7ba65c74_helper_func_cdecl

// @f4 0x140c33f10
namespace ns_lambda_5a2a39a1_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_5a2a39a1_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_5a2a39a1_operator_call

// @f4 0x140c33f60
namespace ns_lambda_5a2a39a1_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_5a2a39a1_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_5a2a39a1_helper_func_cdecl

// @f4 0x140c33fc0
namespace ns_BSTBTreePolicy_ClearEachImpl_PipboyPerksData {
extern void BSTBTreePolicy_ClearNode_PipboyPerksData(void* self, void* a2, void* arg, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearEachImpl_PipboyPerksData(void* self, void* arg, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    BSTBTreePolicy_ClearNode_PipboyPerksData(self, base + 0x10, arg, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearEachImpl_PipboyPerksData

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
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PipboyPerksData {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_PipboyPerksData();

void init_BSResource_StreamerTraits_MaxKeyValue_PipboyPerksData()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_PipboyPerksData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PipboyPerksData

// @f4 0x142a91de0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PipboyPerksData_2 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_PipboyPerksData_2();

void init_BSResource_StreamerTraits_MaxKeyValue_PipboyPerksData_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_PipboyPerksData_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PipboyPerksData_2

// @f4 0x142a91df0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PipboyPerksData_3 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_PipboyPerksData_3();

void init_BSResource_StreamerTraits_MaxKeyValue_PipboyPerksData_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_PipboyPerksData_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PipboyPerksData_3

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
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PipboyPerksData()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_PipboyPerksData, 0);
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
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PipboyPerksData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_PipboyPerksData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PipboyPerksData

// @f4 0x142bd3b90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PipboyPerksData_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_PipboyPerksData_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PipboyPerksData_2

// @f4 0x142bd3ba0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PipboyPerksData_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_PipboyPerksData_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PipboyPerksData_3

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
