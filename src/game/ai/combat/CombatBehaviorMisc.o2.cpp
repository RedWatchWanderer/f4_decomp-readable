// Functions of game/ai/combat/CombatBehaviorMisc in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <type_traits>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "NiPoint3.h"

// @f4 0x14117c390
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorReturnToCombatArea_Exit {
// src: RTTI (?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorFlankDistant)
// Virtual function slot 3: release the two refcounted pointers of the last
// sixteen-byte element of a byte buffer and drop that element.

struct RefObject {
    virtual void slot0();
    virtual void Release();  // vtable slot 1
    long refCount;           // +0x8
    void DecRef() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0)
            Release();
    }
};

struct ObjectList {
    uint8_t* data;      // +0x0
    uint32_t capacity;  // +0x8
    uint32_t byteSize;  // +0xc
};

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorReturnToCombatArea_Exit(void*, ObjectList* list) {
    RefObject** slot = reinterpret_cast<RefObject**>(list->data + (list->byteSize - 16));
    RefObject* second = slot[1];
    if (second)
        second->DecRef();
    RefObject* first = slot[0];
    if (first)
        first->DecRef();
    list->byteSize -= 16;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorReturnToCombatArea_Exit

// @f4 0x14117c3f0
namespace ns_CombatNavmeshSearchT_FinishSearch_CombatBehaviorMisc {
struct Handler
{
    virtual bool unk00();
    virtual bool unk08();
    virtual bool unk10();
    virtual bool unk18();
    virtual bool unk20();
    virtual bool unk28();
    virtual bool unk30();
    virtual bool unk38();
    virtual bool unk40();
    virtual bool unk48();
    virtual bool Check(void* owner);
};

struct State
{
    char unk00[0x170];
    Handler* handler;
    char unk178[0x50];
    int status;
};

void CombatNavmeshSearchT_FinishSearch_CombatBehaviorMisc(State* self)
{
    if (!self->handler->Check(self))
        self->status = 2;
}
}   // namespace ns_CombatNavmeshSearchT_FinishSearch_CombatBehaviorMisc

// @f4 0x14117c420
namespace ns_CombatNavmeshSearchT_FinishSearch_CombatBehaviorMisc_2 {
struct Virtual11
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual void F9();
	virtual bool F10(void* apArg);
};

void CombatNavmeshSearchT_FinishSearch_CombatBehaviorMisc_2(char* apThis)
{
	if (!(*reinterpret_cast<Virtual11**>(apThis + 0x170))->F10(apThis))
		*reinterpret_cast<int*>(apThis + 0x1c8) = 2;
}
}   // namespace ns_CombatNavmeshSearchT_FinishSearch_CombatBehaviorMisc_2

// @f4 0x14117c450
namespace ns_CombatNavmeshSearchT_FinishSearch_CombatBehaviorMisc_3 {
struct Virtual11
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual void F9();
	virtual bool F10(void* apArg);
};

void CombatNavmeshSearchT_FinishSearch_CombatBehaviorMisc_3(char* apThis)
{
	if (!(*reinterpret_cast<Virtual11**>(apThis + 0x170))->F10(apThis))
		*reinterpret_cast<int*>(apThis + 0x1c8) = 2;
}
}   // namespace ns_CombatNavmeshSearchT_FinishSearch_CombatBehaviorMisc_3

// @f4 0x14117c480
namespace ns_CombatNavmeshSearchT_FinishSearch_CombatBehaviorMisc_4 {
struct Virtual11
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual void F9();
	virtual bool F10(void* apArg);
};

void CombatNavmeshSearchT_FinishSearch_CombatBehaviorMisc_4(char* apThis)
{
	if (!(*reinterpret_cast<Virtual11**>(apThis + 0x170))->F10(apThis))
		*reinterpret_cast<int*>(apThis + 0x1c8) = 2;
}
}   // namespace ns_CombatNavmeshSearchT_FinishSearch_CombatBehaviorMisc_4

// @f4 0x14117c4b0
namespace ns_CombatPathingRequestGeneric_FinishedBuilding_CombatBehaviorMisc {
void CombatPathingRequest_FinishedBuilding();

void CombatPathingRequestGeneric_FinishedBuilding_CombatBehaviorMisc(void)
{
    CombatPathingRequest_FinishedBuilding();
    return;
}
}   // namespace ns_CombatPathingRequestGeneric_FinishedBuilding_CombatBehaviorMisc

// @f4 0x14117c4c0
namespace ns_CombatPathingRequestGeneric_FinishedBuilding_CombatBehaviorMisc_2 {
void CombatPathingRequest_FinishedBuilding();

void CombatPathingRequestGeneric_FinishedBuilding_CombatBehaviorMisc_2(void)
{
    CombatPathingRequest_FinishedBuilding();
    return;
}
}   // namespace ns_CombatPathingRequestGeneric_FinishedBuilding_CombatBehaviorMisc_2

// @f4 0x14117c4d0
namespace ns_BSTArray_CombatUnreachableTarget_BSTArrayHeapAllocator_GetAt {
// src: reasoned layout from this function: a 40-byte array element
struct IndexedEntry40 {
    uint8_t unk00[0x28];
};

// src: reasoned layout from this function: an array (its data first)
struct IndexedEntryArray {
    IndexedEntry40* data;   // 00
};

// src: the function's name is not known. Returns the address of the element at the index.
IndexedEntry40* BSTArray_CombatUnreachableTarget_BSTArrayHeapAllocator_GetAt(IndexedEntryArray* array, uint32_t index)
{
    return &array->data[index];
}
}   // namespace ns_BSTArray_CombatUnreachableTarget_BSTArrayHeapAllocator_GetAt

// @f4 0x14117c4e0
namespace ns_BSTHashMapBase_GetAt_CombatBehaviorMisc {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_CombatBehaviorMisc(void*);

void BSTHashMapBase_GetAt_CombatBehaviorMisc(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_CombatBehaviorMisc(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_CombatBehaviorMisc

// @f4 0x14117c4f0
namespace ns_BSTScatterTableKernel_GetAt_CombatBehaviorMisc {
struct HashEntry1581f0 {
    uint32_t key;
    uint32_t unk04;
    HashEntry1581f0* next;
};

struct HashTable1581f0 {
    uint32_t unk00;
    uint32_t bucketCount;
    uint32_t unk08;
    uint32_t unk0c;
    HashEntry1581f0* end;
};

HashEntry1581f0* BSTScatterTableKernel_GetAt_CombatBehaviorMisc(HashTable1581f0* table, HashEntry1581f0* buckets, uint32_t hash, uint32_t* key)
{
    HashEntry1581f0* found = 0;
    if (buckets != 0) {
        HashEntry1581f0* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            uint32_t wanted = *key;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_CombatBehaviorMisc

// @f4 0x14117c540
namespace ns_BSTScatterTableBase_GetAtImpl_CombatBehaviorMisc {
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_CombatBehaviorMisc(const void* table, const uint32_t* key, uint32_t* outValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x20);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + (static_cast<size_t>(hash & (capacity - 1)) << 4);
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x8) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x8);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint32_t*>(found + 0x4);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_CombatBehaviorMisc

// @f4 0x14117c5d0
namespace ns_CombatPathingRequestGeneric_GetBuilderType_CombatBehaviorMisc {
void CombatPathBuilderUtilities_GetBuilderType_CombatBehaviorMisc();

void CombatPathingRequestGeneric_GetBuilderType_CombatBehaviorMisc(void)
{
    CombatPathBuilderUtilities_GetBuilderType_CombatBehaviorMisc();
    return;
}
}   // namespace ns_CombatPathingRequestGeneric_GetBuilderType_CombatBehaviorMisc

// @f4 0x14117c5e0
namespace ns_CombatPathingRequestGeneric_GetBuilderType_CombatBehaviorMisc_2 {
namespace BSCRC32 {
enum ForceCaseMode {};
}
namespace BSCRC32 { unsigned int GenerateCRC(unsigned int &, char const *__restrict, BSCRC32::ForceCaseMode, unsigned int); }
uint32_t CombatPathingRequestGeneric_GetBuilderType_CombatBehaviorMisc_2(uint8_t *self);

extern uint32_t CombatPathBuilderOpen_GetClassType_uiclassType;
extern uint32_t CombatPathBuilderOpen_GetClassType_local_static_guard;

inline bool bit_1(uint32_t f) { return (f >> 1) & 1; }

uint32_t CombatPathingRequestGeneric_GetBuilderType_CombatBehaviorMisc_2(uint8_t *self)
{
    uint32_t home_8;
    uint32_t home_10;
    uint32_t home_18;

    if ((!bit_1(*(uint32_t *)(self + 0x144))) || (((uint8_t)self[0x144] & 1) == 0)) {
        if ((!bit_1(*(uint32_t *)(self + 0x144))) || (((uint8_t)self[0x144] & 1) != 0)) {
            if ((CombatPathBuilderOpen_GetClassType_local_static_guard & 1) == 0) {
                CombatPathBuilderOpen_GetClassType_local_static_guard = CombatPathBuilderOpen_GetClassType_local_static_guard | 1;
                BSCRC32::GenerateCRC(*(unsigned int *)(&home_18), (char const *__restrict)("CombatPathBuilderOpen"), (BSCRC32::ForceCaseMode)(0), 0);
                CombatPathBuilderOpen_GetClassType_uiclassType = home_18;
                return home_18;
            }
        }
        else if ((CombatPathBuilderOpen_GetClassType_local_static_guard & 1) == 0) {
            CombatPathBuilderOpen_GetClassType_local_static_guard = CombatPathBuilderOpen_GetClassType_local_static_guard | 1;
            BSCRC32::GenerateCRC(*(unsigned int *)(&home_10), (char const *__restrict)("CombatPathBuilderOpen"), (BSCRC32::ForceCaseMode)(0), 0);
            CombatPathBuilderOpen_GetClassType_uiclassType = home_10;
            return home_10;
        }
    }
    else if ((CombatPathBuilderOpen_GetClassType_local_static_guard & 1) == 0) {
        CombatPathBuilderOpen_GetClassType_local_static_guard = CombatPathBuilderOpen_GetClassType_local_static_guard | 1;
        BSCRC32::GenerateCRC(*(unsigned int *)(&home_8), (char const *__restrict)("CombatPathBuilderOpen"), (BSCRC32::ForceCaseMode)(0), 0);
        CombatPathBuilderOpen_GetClassType_uiclassType = home_8;
        return home_8;
    }
    return CombatPathBuilderOpen_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingRequestGeneric_GetBuilderType_CombatBehaviorMisc_2

// @f4 0x14117c6c0
namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorMisc {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_24;
extern unsigned char CombatBehaviorTreeConditionalNode_type_24[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorMisc();

void* CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorMisc()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_24 & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_24 = CombatBehaviorTreeConditionalNode_local_static_guard_24 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_24, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorMisc);
    }
    return CombatBehaviorTreeConditionalNode_type_24;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorMisc

// @f4 0x14117c720
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorMisc {
struct CombatBehaviorTreeNodeObject {
    uint64_t field_0;
};

extern uint32_t CombatBehaviorTreeNodeObjectBase_local_static_guard_110;
extern CombatBehaviorTreeNodeObject CombatBehaviorTreeNodeObjectBase_type_87;
extern void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMisc();

void BSFixedString_ctor_char(CombatBehaviorTreeNodeObject* object, const char* name);
void atexit_atonexit(void (*function)());

CombatBehaviorTreeNodeObject* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorMisc()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_110 & 1) == 0) {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_110 |= 1;
        BSFixedString_ctor_char(&CombatBehaviorTreeNodeObjectBase_type_87, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMisc);
    }
    return &CombatBehaviorTreeNodeObjectBase_type_87;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorMisc

// @f4 0x14117c780
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorMisc_2 {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_109;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_86[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMisc_2();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorMisc_2()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_109 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_109 = CombatBehaviorTreeNodeObjectBase_local_static_guard_109 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_86, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMisc_2);
    }
    return CombatBehaviorTreeNodeObjectBase_type_86;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorMisc_2

// @f4 0x14117c7e0
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorMisc_3 {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_112;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_89[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMisc_3();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorMisc_3()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_112 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_112 = CombatBehaviorTreeNodeObjectBase_local_static_guard_112 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_89, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMisc_3);
    }
    return CombatBehaviorTreeNodeObjectBase_type_89;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorMisc_3

// @f4 0x14117c840
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorMisc_4 {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_113;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_90[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMisc_4();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorMisc_4()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_113 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_113 = CombatBehaviorTreeNodeObjectBase_local_static_guard_113 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_90, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMisc_4);
    }
    return CombatBehaviorTreeNodeObjectBase_type_90;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorMisc_4

// @f4 0x14117c8a0
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorMisc_5 {
extern const char string_525[];  // "CombatBehaviorTreeNodeObject"
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_91[];
extern unsigned CombatBehaviorTreeNodeObjectBase_local_static_guard_114;

extern void BSFixedString_ctor_char(void* aString, const void* aSource);
extern void atexit_atonexit(void (*aFunc)());
extern void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMisc_5();

// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindValidLocationOnNavmesh>::GetClassType // src: PDB 1.10.155
void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorMisc_5()
{
    unsigned guard = CombatBehaviorTreeNodeObjectBase_local_static_guard_114;
    if ((guard & 1) == 0) {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_114 = guard | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_91, string_525);
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMisc_5);
    }
    return CombatBehaviorTreeNodeObjectBase_type_91;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorMisc_5

// @f4 0x14117c900
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorMisc_6 {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_111;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_88[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMisc_6();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorMisc_6()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_111 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_111 = CombatBehaviorTreeNodeObjectBase_local_static_guard_111 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_88, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMisc_6);
    }
    return CombatBehaviorTreeNodeObjectBase_type_88;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorMisc_6

// @f4 0x14117c960
namespace ns_CombatPathRequestGeneric_GetClassType_CombatBehaviorMisc {
// CRC-style name hash, and the shared word-filling primitive it wraps.
int32_t CombatObjectBase_GenerateClassType(const char* name) throw();
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(int32_t* outHash, const char* name, int32_t mode, int32_t seed) throw();

// Cached class-name hashes and their one-word "already computed" flags.
extern int32_t CombatPathingGoalPolicyFindValidLocation_GetClassType_uiclassType;
extern uint32_t CombatPathingGoalPolicyFindValidLocation_GetClassType_local_static_guard;
extern int32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern int32_t CombatPathRequestGeneric_uiclassType_13;
extern uint32_t CombatPathRequestGeneric_local_static_guard_13;

// Hash of the goal policy that searches for a valid location, computed once.
static inline int32_t FindValidLocationHash()
{
    if (!(CombatPathingGoalPolicyFindValidLocation_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyFindValidLocation_GetClassType_local_static_guard |= 1;
        int32_t hash = 0;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&hash, "CombatPathingGoalPolicyFindValidLocation", 0, 0);
        CombatPathingGoalPolicyFindValidLocation_GetClassType_uiclassType = hash;
    }
    return CombatPathingGoalPolicyFindValidLocation_GetClassType_uiclassType;
}

// Hash of the standard combat pathing search policy, computed once.
static inline int32_t SearchStandardHash()
{
    if (!(CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1)) {
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
        int32_t hash = 0;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&hash, "CombatPathingSearchPolicyStandard", 0, 0);
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = hash;
    }
    return CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
}

int32_t CombatPathRequestGeneric_GetClassType_CombatBehaviorMisc()
{
    if (!(CombatPathRequestGeneric_local_static_guard_13 & 1)) {
        CombatPathRequestGeneric_local_static_guard_13 |= 1;
        CombatPathRequestGeneric_uiclassType_13 = CombatObjectBase_GenerateClassType("CombatPathRequestGeneric") ^ FindValidLocationHash() ^
                        SearchStandardHash();
    }
    return CombatPathRequestGeneric_uiclassType_13;
}
}   // namespace ns_CombatPathRequestGeneric_GetClassType_CombatBehaviorMisc

// @f4 0x14117ca40
namespace ns_CombatPathRequestGeneric_GetClassType_CombatBehaviorMisc_2 {
extern void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t CombatObjectBase_GenerateClassType(const char* name);
extern uint32_t CombatPathRequestGeneric_local_static_guard_12;
extern uint32_t CombatPathRequestGeneric_uiclassType_12;
extern uint32_t CombatPathingGoalPolicyReturnToCombatArea_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyReturnToCombatArea_GetClassType_uiclassType;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;

// src: STRING "CombatPathRequestGeneric" (type id of CombatPathRequestGeneric combined with its goal and search policy name hashes: CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard)
uint32_t GetCombatPathRequestGenericTypeId()
{
    if (!(CombatPathRequestGeneric_local_static_guard_12 & 1)) {
        CombatPathRequestGeneric_local_static_guard_12 |= 1;
        uint32_t goalHash;
        uint32_t searchHash;
        if (!(CombatPathingGoalPolicyReturnToCombatArea_GetClassType_local_static_guard & 1)) {
            CombatPathingGoalPolicyReturnToCombatArea_GetClassType_local_static_guard |= 1;
            goalHash = 0;
            BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&goalHash, "CombatPathingGoalPolicyReturnToCombatArea", 0, 0);
            CombatPathingGoalPolicyReturnToCombatArea_GetClassType_uiclassType = goalHash;
        }
        uint32_t goalPolicy = CombatPathingGoalPolicyReturnToCombatArea_GetClassType_uiclassType;
        if (!(CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1)) {
            CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
            searchHash = 0;
            BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&searchHash, "CombatPathingSearchPolicyStandard", 0, 0);
            CombatPathingSearchPolicyStandard_GetClassType_uiclassType = searchHash;
        }
        uint32_t searchPolicy = CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
        CombatPathRequestGeneric_uiclassType_12 = CombatObjectBase_GenerateClassType("CombatPathRequestGeneric") ^ searchPolicy ^ goalPolicy;
    }
    return CombatPathRequestGeneric_uiclassType_12;
}
}   // namespace ns_CombatPathRequestGeneric_GetClassType_CombatBehaviorMisc_2

// @f4 0x14117cb20
namespace ns_CombatPathT_GetClassType_CombatBehaviorMisc {
extern uint32_t CombatPathT_local_static_guard_56;
extern uint32_t CombatPathT_uiclassType_56;
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;

uint32_t CombatObjectBase_GenerateClassType(const char* name);
uint32_t CombatPathRequestGeneric_GetClassType_CombatBehaviorMisc();
uint32_t CombatSharedPathT_CombatCoveredPath_GetClassType();

// Lazily computes and caches a combined identifier.
uint32_t CombatPathT_GetClassType_CombatBehaviorMisc()
{
    if ((CombatPathT_local_static_guard_56 & 1) == 0) {
        CombatPathT_local_static_guard_56 |= 1;
        if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
            CombatPathDestinationNone_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        }
        uint32_t base = CombatPathDestinationNone_GetClassType_uiclassType;
        uint32_t id = CombatPathRequestGeneric_GetClassType_CombatBehaviorMisc() ^ CombatSharedPathT_CombatCoveredPath_GetClassType() ^ base;
        CombatPathT_uiclassType_56 = id;
        return id;
    }
    return CombatPathT_uiclassType_56;
}
}   // namespace ns_CombatPathT_GetClassType_CombatBehaviorMisc

// @f4 0x14117cbb0
namespace ns_CombatPathT_GetClassType_CombatBehaviorMisc_2 {
extern uint32_t CombatPathT_local_static_guard_52;
extern uint32_t CombatPathT_uiclassType_52;
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;

uint32_t CombatObjectBase_GenerateClassType(const char* name);
uint32_t CombatPathRequestGeneric_GetClassType_CombatBehaviorMisc_2();
uint32_t CombatSharedPathT_CombatCoveredPath_GetClassType();

// Lazily computes and caches a combined identifier.
uint32_t CombatPathT_GetClassType_CombatBehaviorMisc_2()
{
    if ((CombatPathT_local_static_guard_52 & 1) == 0) {
        CombatPathT_local_static_guard_52 |= 1;
        if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        }
        uint32_t base = CombatPathDestinationLocation_GetClassType_uiclassType;
        uint32_t id = CombatPathRequestGeneric_GetClassType_CombatBehaviorMisc_2() ^ CombatSharedPathT_CombatCoveredPath_GetClassType() ^ base;
        CombatPathT_uiclassType_52 = id;
        return id;
    }
    return CombatPathT_uiclassType_52;
}
}   // namespace ns_CombatPathT_GetClassType_CombatBehaviorMisc_2

// @f4 0x14117cc40
namespace ns_CombatPathT_GetClassType_CombatBehaviorMisc_3 {
extern uint32_t CombatPathT_local_static_guard_55;
extern uint32_t CombatPathT_uiclassType_55;
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;

uint32_t CombatObjectBase_GenerateClassType(const char* name);
uint32_t CombatPathRequestGeneric_GetClassType_CombatBehaviorMisc();
uint32_t CombatSharedPathT_CombatPath_GetClassType();

// Lazily computes and caches a combined identifier.
uint32_t CombatPathT_GetClassType_CombatBehaviorMisc_3()
{
    if ((CombatPathT_local_static_guard_55 & 1) == 0) {
        CombatPathT_local_static_guard_55 |= 1;
        if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
            CombatPathDestinationNone_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        }
        uint32_t base = CombatPathDestinationNone_GetClassType_uiclassType;
        uint32_t id = CombatPathRequestGeneric_GetClassType_CombatBehaviorMisc() ^ CombatSharedPathT_CombatPath_GetClassType() ^ base;
        CombatPathT_uiclassType_55 = id;
        return id;
    }
    return CombatPathT_uiclassType_55;
}
}   // namespace ns_CombatPathT_GetClassType_CombatBehaviorMisc_3

// @f4 0x14117ccd0
namespace ns_CombatPathT_GetClassType_CombatBehaviorMisc_4 {
extern uint32_t CombatPathT_local_static_guard_51;
extern uint32_t CombatPathT_uiclassType_51;
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;

uint32_t CombatObjectBase_GenerateClassType(const char* name);
uint32_t CombatPathRequestGeneric_GetClassType_CombatBehaviorMisc_2();
uint32_t CombatSharedPathT_CombatPath_GetClassType();

// Lazily computes and caches a combined identifier.
uint32_t CombatPathT_GetClassType_CombatBehaviorMisc_4()
{
    if ((CombatPathT_local_static_guard_51 & 1) == 0) {
        CombatPathT_local_static_guard_51 |= 1;
        if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        }
        uint32_t base = CombatPathDestinationLocation_GetClassType_uiclassType;
        uint32_t id = CombatPathRequestGeneric_GetClassType_CombatBehaviorMisc_2() ^ CombatSharedPathT_CombatPath_GetClassType() ^ base;
        CombatPathT_uiclassType_51 = id;
        return id;
    }
    return CombatPathT_uiclassType_51;
}
}   // namespace ns_CombatPathT_GetClassType_CombatBehaviorMisc_4

// @f4 0x14117cd60
namespace ns_CombatPathT_GetClassType_CombatBehaviorMisc_5 {
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatCoveredPath_GetClassType_uiclassType;
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_54;
extern uint32_t CombatPathT_local_static_guard_54;

uint32_t CombatPathRequestGeneric_GetClassType_CombatBehaviorMisc();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatBehaviorMisc_5()
{
    if ((CombatPathT_local_static_guard_54 & 1) == 0) {
        CombatPathT_local_static_guard_54 |= 1;
        if ((CombatCoveredPath_GetClassType_local_static_guard & 1) == 0) {
            CombatCoveredPath_GetClassType_local_static_guard |= 1;
            CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCoveredPath");
        }
        uint32_t value = CombatCoveredPath_GetClassType_uiclassType;
        if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
            CombatPathDestinationNone_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        }
        uint32_t value2 = CombatPathDestinationNone_GetClassType_uiclassType;
        CombatPathT_uiclassType_54 = CombatPathRequestGeneric_GetClassType_CombatBehaviorMisc() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_54;
}
}   // namespace ns_CombatPathT_GetClassType_CombatBehaviorMisc_5

// @f4 0x14117ce10
namespace ns_CombatPathT_GetClassType_CombatBehaviorMisc_6 {
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatCoveredPath_GetClassType_uiclassType;
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_50;
extern uint32_t CombatPathT_local_static_guard_50;

uint32_t CombatPathRequestGeneric_GetClassType_CombatBehaviorMisc_2();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatBehaviorMisc_6()
{
    if ((CombatPathT_local_static_guard_50 & 1) == 0) {
        CombatPathT_local_static_guard_50 |= 1;
        if ((CombatCoveredPath_GetClassType_local_static_guard & 1) == 0) {
            CombatCoveredPath_GetClassType_local_static_guard |= 1;
            CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCoveredPath");
        }
        uint32_t value = CombatCoveredPath_GetClassType_uiclassType;
        if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        }
        uint32_t value2 = CombatPathDestinationLocation_GetClassType_uiclassType;
        CombatPathT_uiclassType_50 = CombatPathRequestGeneric_GetClassType_CombatBehaviorMisc_2() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_50;
}
}   // namespace ns_CombatPathT_GetClassType_CombatBehaviorMisc_6

// @f4 0x14117cec0
namespace ns_CombatPathT_GetClassType_CombatBehaviorMisc_7 {
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPath_GetClassType_uiclassType;
extern uint32_t CombatPath_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_53;
extern uint32_t CombatPathT_local_static_guard_53;

uint32_t CombatPathRequestGeneric_GetClassType_CombatBehaviorMisc();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatBehaviorMisc_7()
{
    if ((CombatPathT_local_static_guard_53 & 1) == 0) {
        CombatPathT_local_static_guard_53 |= 1;
        if ((CombatPath_GetClassType_local_static_guard & 1) == 0) {
            CombatPath_GetClassType_local_static_guard |= 1;
            CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPath");
        }
        uint32_t value = CombatPath_GetClassType_uiclassType;
        if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
            CombatPathDestinationNone_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        }
        uint32_t value2 = CombatPathDestinationNone_GetClassType_uiclassType;
        CombatPathT_uiclassType_53 = CombatPathRequestGeneric_GetClassType_CombatBehaviorMisc() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_53;
}
}   // namespace ns_CombatPathT_GetClassType_CombatBehaviorMisc_7

// @f4 0x14117cf70
namespace ns_CombatPathT_GetClassType_CombatBehaviorMisc_8 {
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPath_GetClassType_uiclassType;
extern uint32_t CombatPath_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_49;
extern uint32_t CombatPathT_local_static_guard_49;

uint32_t CombatPathRequestGeneric_GetClassType_CombatBehaviorMisc_2();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatBehaviorMisc_8()
{
    if ((CombatPathT_local_static_guard_49 & 1) == 0) {
        CombatPathT_local_static_guard_49 |= 1;
        if ((CombatPath_GetClassType_local_static_guard & 1) == 0) {
            CombatPath_GetClassType_local_static_guard |= 1;
            CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPath");
        }
        uint32_t value = CombatPath_GetClassType_uiclassType;
        if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        }
        uint32_t value2 = CombatPathDestinationLocation_GetClassType_uiclassType;
        CombatPathT_uiclassType_49 = CombatPathRequestGeneric_GetClassType_CombatBehaviorMisc_2() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_49;
}
}   // namespace ns_CombatPathT_GetClassType_CombatBehaviorMisc_8

// @f4 0x14117d020
namespace ns_CombatPathingRequestGeneric_GetClassType_CombatBehaviorMisc {
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* out, const void* src, uint32_t mode, uint32_t seed);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* out, uint64_t value, uint32_t seed);

extern uint32_t CombatPathingRequestGeneric_local_static_guard_13;
extern uint32_t CombatPathingRequestGeneric_uiclassType_13;
extern uint32_t CombatPathingGoalPolicyFindValidLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyFindValidLocation_GetClassType_uiclassType;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
extern "C" const char string_968[];
extern "C" const char string_537[];
extern "C" const char string_523[];

inline uint32_t StringHash(const char* text)
{
    uint32_t hash = 0;
    BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&hash, text, 0, 0);
    return hash;
}

inline uint32_t KeyHash(uint64_t key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, key, 0);
    return hash;
}

inline uint32_t GoalPolicy()
{
    if (!(CombatPathingGoalPolicyFindValidLocation_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyFindValidLocation_GetClassType_local_static_guard |= 1;
        CombatPathingGoalPolicyFindValidLocation_GetClassType_uiclassType = StringHash(string_968);
    }
    return CombatPathingGoalPolicyFindValidLocation_GetClassType_uiclassType;
}

inline uint32_t SearchPolicy()
{
    if (!(CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1)) {
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = StringHash(string_537);
    }
    return CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
}

uint32_t CombatPathingRequestGeneric_GetClassType_CombatBehaviorMisc()
{
    if (!(CombatPathingRequestGeneric_local_static_guard_13 & 1)) {
        CombatPathingRequestGeneric_local_static_guard_13 |= 1;
        uint64_t key = ((uint64_t)GoalPolicy() << 32) | SearchPolicy();
        CombatPathingRequestGeneric_uiclassType_13 = StringHash(string_523) ^ KeyHash(key);
    }
    return CombatPathingRequestGeneric_uiclassType_13;
}
}   // namespace ns_CombatPathingRequestGeneric_GetClassType_CombatBehaviorMisc

// @f4 0x14117d130
namespace ns_CombatPathingRequestGeneric_GetClassType_CombatBehaviorMisc_2 {
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* out, const void* src, uint32_t mode, uint32_t seed);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* out, uint64_t value, uint32_t seed);

extern uint32_t CombatPathingRequestGeneric_local_static_guard_12;
extern uint32_t CombatPathingRequestGeneric_uiclassType_12;
extern uint32_t CombatPathingGoalPolicyReturnToCombatArea_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyReturnToCombatArea_GetClassType_uiclassType;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
extern "C" const char string_967[];
extern "C" const char string_537[];
extern "C" const char string_523[];

inline uint32_t StringHash(const char* text)
{
    uint32_t hash = 0;
    BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&hash, text, 0, 0);
    return hash;
}

inline uint32_t KeyHash(uint64_t key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, key, 0);
    return hash;
}

inline uint32_t GoalPolicy()
{
    if (!(CombatPathingGoalPolicyReturnToCombatArea_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyReturnToCombatArea_GetClassType_local_static_guard |= 1;
        CombatPathingGoalPolicyReturnToCombatArea_GetClassType_uiclassType = StringHash(string_967);
    }
    return CombatPathingGoalPolicyReturnToCombatArea_GetClassType_uiclassType;
}

inline uint32_t SearchPolicy()
{
    if (!(CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1)) {
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = StringHash(string_537);
    }
    return CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
}

uint32_t CombatPathingRequestGeneric_GetClassType_CombatBehaviorMisc_2()
{
    if (!(CombatPathingRequestGeneric_local_static_guard_12 & 1)) {
        CombatPathingRequestGeneric_local_static_guard_12 |= 1;
        uint64_t key = ((uint64_t)GoalPolicy() << 32) | SearchPolicy();
        CombatPathingRequestGeneric_uiclassType_12 = StringHash(string_523) ^ KeyHash(key);
    }
    return CombatPathingRequestGeneric_uiclassType_12;
}
}   // namespace ns_CombatPathingRequestGeneric_GetClassType_CombatBehaviorMisc_2

// @f4 0x14117d240
namespace ns_CombatDisableActionController_GetClassType {
extern uint32_t CombatDisableActionController_GetClassType_local_static_guard, CombatDisableActionController_GetClassType_uiclassType;
extern const char string_965[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatDisableActionController; caches the registered type ID.
uint32_t CombatDisableActionController_GetClassType() {
    if (!(CombatDisableActionController_GetClassType_local_static_guard & 1)) {
        CombatDisableActionController_GetClassType_local_static_guard |= 1;
        return CombatDisableActionController_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_965);
    }
    return CombatDisableActionController_GetClassType_uiclassType;
}
}   // namespace ns_CombatDisableActionController_GetClassType

// @f4 0x14117d280
namespace ns_CombatPathingGoalPolicyFindValidLocation_GetClassType {
extern unsigned int CombatPathingGoalPolicyFindValidLocation_GetClassType_local_static_guard;
extern unsigned int CombatPathingGoalPolicyFindValidLocation_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathingGoalPolicyFindValidLocation", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathingGoalPolicyFindValidLocation()
{
    if (!(CombatPathingGoalPolicyFindValidLocation_GetClassType_local_static_guard & 1))
    {
        CombatPathingGoalPolicyFindValidLocation_GetClassType_local_static_guard |= 1;
        unsigned int crc = 0;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&crc, "CombatPathingGoalPolicyFindValidLocation", 0, 0);
        CombatPathingGoalPolicyFindValidLocation_GetClassType_uiclassType = crc;
    }
    return CombatPathingGoalPolicyFindValidLocation_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingGoalPolicyFindValidLocation_GetClassType

// @f4 0x14117d2d0
namespace ns_CombatPathingGoalPolicyReturnToCombatArea_GetClassType {
extern unsigned int CombatPathingGoalPolicyReturnToCombatArea_GetClassType_local_static_guard;
extern unsigned int CombatPathingGoalPolicyReturnToCombatArea_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathingGoalPolicyReturnToCombatArea", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathingGoalPolicyReturnToCombatArea()
{
    if (!(CombatPathingGoalPolicyReturnToCombatArea_GetClassType_local_static_guard & 1))
    {
        CombatPathingGoalPolicyReturnToCombatArea_GetClassType_local_static_guard |= 1;
        unsigned int crc = 0;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&crc, "CombatPathingGoalPolicyReturnToCombatArea", 0, 0);
        CombatPathingGoalPolicyReturnToCombatArea_GetClassType_uiclassType = crc;
    }
    return CombatPathingGoalPolicyReturnToCombatArea_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingGoalPolicyReturnToCombatArea_GetClassType

// @f4 0x14117d360
namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatBehaviorMisc {
struct NavmeshSearch;

struct FindValidLocationPolicy {
    NavmeshSearch* search;
};

struct NavmeshSearch {
    std::aligned_storage<0x1d0, 8>::type searchState;
    FindValidLocationPolicy goalPolicy;
};

extern uint32_t CombatPathingGoalPolicyFindValidLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyFindValidLocation_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* hash, const char* name, uint32_t seed, uint32_t flags);

inline uint32_t FindValidLocationId()
{
    const uint32_t guard = CombatPathingGoalPolicyFindValidLocation_GetClassType_local_static_guard;
    if (!(guard & 1)) {
        CombatPathingGoalPolicyFindValidLocation_GetClassType_local_static_guard = guard | 1;
        uint32_t hash = 0;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&hash, "CombatPathingGoalPolicyFindValidLocation", 0, 0);
        CombatPathingGoalPolicyFindValidLocation_GetClassType_uiclassType = hash;
        return hash;
    }
    return CombatPathingGoalPolicyFindValidLocation_GetClassType_uiclassType;
}

FindValidLocationPolicy* CombatNavmeshSearchT_GetGoalPolicy_CombatBehaviorMisc(NavmeshSearch* search, uint32_t policyId)
{
    if (FindValidLocationId() == policyId && search)
        return &search->goalPolicy;
    return 0;
}
}   // namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatBehaviorMisc

// @f4 0x14117d3e0
namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatBehaviorMisc_2 {
extern void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t CombatPathingGoalPolicyFindValidLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyFindValidLocation_GetClassType_uiclassType;

// the path request's data ahead of its goal policy base.  src: reasoned
struct CombatPathRequestData {
    char data[0x1d0];
};

// the goal policy base subobject.  src: reasoned (named by the type string below)
struct CombatPathingGoalPolicy {
    uint32_t unk00;
};

struct CombatPathRequest : CombatPathRequestData, CombatPathingGoalPolicy {
};

// src: reasoned name (returns the "CombatPathingGoalPolicyFindValidLocation" base when asked for that type id)
CombatPathingGoalPolicy* GetGoalPolicy(CombatPathRequest* request, uint32_t typeID)
{
    if (!(CombatPathingGoalPolicyFindValidLocation_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyFindValidLocation_GetClassType_local_static_guard |= 1;
        uint32_t hash = 0;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&hash, "CombatPathingGoalPolicyFindValidLocation", 0, 0);
        CombatPathingGoalPolicyFindValidLocation_GetClassType_uiclassType = hash;
    }
    CombatPathingGoalPolicy* policy = 0;
    if (CombatPathingGoalPolicyFindValidLocation_GetClassType_uiclassType == typeID) policy = request;
    return policy;
}
}   // namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatBehaviorMisc_2

// @f4 0x14117d460
namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatBehaviorMisc_3 {
extern void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t CombatPathingGoalPolicyReturnToCombatArea_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyReturnToCombatArea_GetClassType_uiclassType;

// the path request's data ahead of its goal policy base.  src: reasoned
struct CombatPathRequestData {
    char data[0x1d0];
};

// the goal policy base subobject.  src: reasoned (named by the type string below)
struct CombatPathingGoalPolicy {
    uint32_t unk00;
};

struct CombatPathRequest : CombatPathRequestData, CombatPathingGoalPolicy {
};

// src: reasoned name (returns the "CombatPathingGoalPolicyReturnToCombatArea" base when asked for that type id)
CombatPathingGoalPolicy* GetGoalPolicy(CombatPathRequest* request, uint32_t typeID)
{
    if (!(CombatPathingGoalPolicyReturnToCombatArea_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyReturnToCombatArea_GetClassType_local_static_guard |= 1;
        uint32_t hash = 0;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&hash, "CombatPathingGoalPolicyReturnToCombatArea", 0, 0);
        CombatPathingGoalPolicyReturnToCombatArea_GetClassType_uiclassType = hash;
    }
    CombatPathingGoalPolicy* policy = 0;
    if (CombatPathingGoalPolicyReturnToCombatArea_GetClassType_uiclassType == typeID) policy = request;
    return policy;
}
}   // namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatBehaviorMisc_3

// @f4 0x14117d4e0
namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatBehaviorMisc_4 {
extern void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t CombatPathingGoalPolicyReturnToCombatArea_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyReturnToCombatArea_GetClassType_uiclassType;

// the path request's data ahead of its goal policy base.  src: reasoned
struct CombatPathRequestData {
    char data[0x1d0];
};

// the goal policy base subobject.  src: reasoned (named by the type string below)
struct CombatPathingGoalPolicy {
    uint32_t unk00;
};

struct CombatPathRequest : CombatPathRequestData, CombatPathingGoalPolicy {
};

// src: reasoned name (returns the "CombatPathingGoalPolicyReturnToCombatArea" base when asked for that type id)
CombatPathingGoalPolicy* GetGoalPolicy(CombatPathRequest* request, uint32_t typeID)
{
    if (!(CombatPathingGoalPolicyReturnToCombatArea_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyReturnToCombatArea_GetClassType_local_static_guard |= 1;
        uint32_t hash = 0;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&hash, "CombatPathingGoalPolicyReturnToCombatArea", 0, 0);
        CombatPathingGoalPolicyReturnToCombatArea_GetClassType_uiclassType = hash;
    }
    CombatPathingGoalPolicy* policy = 0;
    if (CombatPathingGoalPolicyReturnToCombatArea_GetClassType_uiclassType == typeID) policy = request;
    return policy;
}
}   // namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatBehaviorMisc_4

// @f4 0x14117d560
namespace ns_BSTScatterTableKernel_GetNewEntry_CombatBehaviorMisc {
struct HashEntry
{
    uint64_t value;     // 00
    HashEntry* next;    // 08
};

struct HashTable
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry* BSTScatterTableKernel_GetNewEntry_CombatBehaviorMisc(HashTable* table, HashEntry* entries)
{
    HashEntry* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_CombatBehaviorMisc

// @f4 0x14117ed50
namespace ns_CombatPathT_GetObjectType_CombatBehaviorMisc {
void CombatPathT_GetClassType_CombatBehaviorMisc();

void CombatPathT_GetObjectType_CombatBehaviorMisc(void)
{
    CombatPathT_GetClassType_CombatBehaviorMisc();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatBehaviorMisc

// @f4 0x14117ed60
namespace ns_CombatPathT_GetObjectType_CombatBehaviorMisc_2 {
void CombatPathT_GetClassType_CombatBehaviorMisc_2();

void CombatPathT_GetObjectType_CombatBehaviorMisc_2(void)
{
    CombatPathT_GetClassType_CombatBehaviorMisc_2();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatBehaviorMisc_2

// @f4 0x14117ed70
namespace ns_CombatPathT_GetObjectType_CombatBehaviorMisc_3 {
void CombatPathT_GetClassType_CombatBehaviorMisc_3();

void CombatPathT_GetObjectType_CombatBehaviorMisc_3(void)
{
    CombatPathT_GetClassType_CombatBehaviorMisc_3();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatBehaviorMisc_3

// @f4 0x14117ed80
namespace ns_CombatPathT_GetObjectType_CombatBehaviorMisc_4 {
void CombatPathT_GetClassType_CombatBehaviorMisc_4();

void CombatPathT_GetObjectType_CombatBehaviorMisc_4(void)
{
    CombatPathT_GetClassType_CombatBehaviorMisc_4();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatBehaviorMisc_4

// @f4 0x14117ed90
namespace ns_CombatPathT_GetObjectType_CombatBehaviorMisc_5 {
void CombatPathT_GetClassType_CombatBehaviorMisc_5();

void CombatPathT_GetObjectType_CombatBehaviorMisc_5(void)
{
    CombatPathT_GetClassType_CombatBehaviorMisc_5();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatBehaviorMisc_5

// @f4 0x14117eda0
namespace ns_CombatPathT_GetObjectType_CombatBehaviorMisc_6 {
void CombatPathT_GetClassType_CombatBehaviorMisc_6();

void CombatPathT_GetObjectType_CombatBehaviorMisc_6(void)
{
    CombatPathT_GetClassType_CombatBehaviorMisc_6();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatBehaviorMisc_6

// @f4 0x14117edb0
namespace ns_CombatPathT_GetObjectType_CombatBehaviorMisc_7 {
void CombatPathT_GetClassType_CombatBehaviorMisc_7();

void CombatPathT_GetObjectType_CombatBehaviorMisc_7(void)
{
    CombatPathT_GetClassType_CombatBehaviorMisc_7();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatBehaviorMisc_7

// @f4 0x14117edc0
namespace ns_CombatPathT_GetObjectType_CombatBehaviorMisc_8 {
void CombatPathT_GetClassType_CombatBehaviorMisc_8();

void CombatPathT_GetObjectType_CombatBehaviorMisc_8(void)
{
    CombatPathT_GetClassType_CombatBehaviorMisc_8();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatBehaviorMisc_8

// @f4 0x14117edd0
namespace ns_BSTScatterTableKernel_GetOccupied_CombatBehaviorMisc {
// BSTScatterTableKernel_GetOccupied_CombatBehaviorMisc: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const Entry* a_it, const Entry* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry* BSTScatterTableKernel_GetOccupied_CombatBehaviorMisc(Entry* a_begin, Entry* a_end)
{
    while (IsEmpty(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_CombatBehaviorMisc

// @f4 0x14117edf0
namespace ns_CombatPathT_GetPathDestination_CombatBehaviorMisc {
// Forward declarations
struct CombatPathT_CombatSharedPathT_CombatCoveredPath; // src: PDB 1.10.155

unsigned __fastcall CombatObjectBase_GenerateClassType(const char *aName); // CombatObjectBase::GenerateClassType // src: PDB 1.10.155

extern const char string_532[]; // "CombatPathDestinationNone"
extern unsigned CombatPathDestinationNone_GetClassType_uiclassType;
extern unsigned CombatPathDestinationNone_GetClassType_local_static_guard;

CombatPathT_CombatSharedPathT_CombatCoveredPath *__fastcall CombatPathT_GetPathDestination_CombatBehaviorMisc(
    CombatPathT_CombatSharedPathT_CombatCoveredPath *thisPtr,
    unsigned int auiType) // src: PDB 1.10.155
{
    unsigned int ClassType; // src: PDB 1.10.155

    if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathDestinationNone_GetClassType_local_static_guard |= 1u;
        ClassType = CombatObjectBase_GenerateClassType(string_532);
        CombatPathDestinationNone_GetClassType_uiclassType = ClassType;
    }
    else
    {
        ClassType = CombatPathDestinationNone_GetClassType_uiclassType;
    }
    if (ClassType == auiType && thisPtr != nullptr)
        return (CombatPathT_CombatSharedPathT_CombatCoveredPath *)((char *)thisPtr + 0x108);
    else
        return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatBehaviorMisc

// @f4 0x14117ee60
namespace ns_CombatPathT_GetPathDestination_CombatBehaviorMisc_2 {
extern "C" {
    extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
    extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
    uint32_t CombatObjectBase_GenerateClassType(const char* name);
}

struct _Base_14117ee60 {
    uint8_t unk00[0x130];
};

struct _Derived_14117ee60 : _Base_14117ee60 {
    uint32_t dummy;
};

// Looks up cached RTTI/type id for "CombatPathDestinationLocation" and casts obj with offset adjustment.
// src: reasoned name
// src: RTTI
_Derived_14117ee60* Cast(void* obj, uint32_t typeId) {
    uint32_t guard = CombatPathDestinationLocation_GetClassType_local_static_guard;
    uint32_t id;
    if (!(guard & 1)) {
        CombatPathDestinationLocation_GetClassType_local_static_guard = guard | 1;
        id = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        CombatPathDestinationLocation_GetClassType_uiclassType = id;
    } else {
        id = CombatPathDestinationLocation_GetClassType_uiclassType;
    }
    return (id == typeId && obj) ? (_Derived_14117ee60*)((uint8_t*)obj + 0x130) : 0;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatBehaviorMisc_2

// @f4 0x14117eed0
namespace ns_CombatPathT_GetPathDestination_CombatBehaviorMisc_3 {
extern int CombatPathDestinationNone_GetClassType_local_static_guard;
extern int CombatPathDestinationNone_GetClassType_uiclassType;
int CombatObjectBase_GenerateClassType(const char*);

void* CombatPathT_GetPathDestination_CombatBehaviorMisc_2(void* a1, int a2)
{
    int& flag = CombatPathDestinationNone_GetClassType_local_static_guard;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        CombatPathDestinationNone_GetClassType_uiclassType = result;
    }
    if (CombatPathDestinationNone_GetClassType_uiclassType == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0xd0;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatBehaviorMisc_3

// @f4 0x14117ef40
namespace ns_CombatPathT_GetPathDestination_CombatBehaviorMisc_4 {
uint32_t CombatObjectBase_GenerateClassType(const char* name);

// The once-only flag and the value of the type number below.  In the game they belong to a function-local static;
// here they are named by address so that they bind to the game's own.
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;

// The destination part of a combat path.  src: RTTI
class CombatPathDestinationLocation {
public:
    // The number that stands for this type, looked up by name the first time it is asked for.
    static uint32_t GetTypeID()
    {
        if (!(CombatPathDestinationLocation_GetClassType_local_static_guard & 1)) {
            CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        }
        return CombatPathDestinationLocation_GetClassType_uiclassType;
    }

    uint64_t unk00;
};

// The parts of the path that come before the destination.
class CombatPathFirstParts {
public:
    virtual ~CombatPathFirstParts();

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
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
};

// A combat path put together from its parts.  src: RTTI (CombatPathT)
class CombatPathT : public CombatPathFirstParts, public CombatPathDestinationLocation {
public:
    void* GetPathDestination(uint32_t typeID);
};

// Gives the path's destination part when asked for by its type number, else null.
void* CombatPathT::GetPathDestination(uint32_t typeID)
{
    if (CombatPathDestinationLocation::GetTypeID() == typeID) {
        return static_cast<CombatPathDestinationLocation*>(this);
    }
    return 0;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatBehaviorMisc_4

// @f4 0x14117efb0
namespace ns_CombatPathT_GetPathDestination_CombatBehaviorMisc_5 {
extern int CombatPathDestinationNone_GetClassType_local_static_guard;
extern int CombatPathDestinationNone_GetClassType_uiclassType;
int CombatObjectBase_GenerateClassType(const char*);

void* CombatPathT_GetPathDestination_CombatBehaviorMisc_4(void* a1, int a2)
{
    int& flag = CombatPathDestinationNone_GetClassType_local_static_guard;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        CombatPathDestinationNone_GetClassType_uiclassType = result;
    }
    if (CombatPathDestinationNone_GetClassType_uiclassType == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0xb0;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatBehaviorMisc_5

// @f4 0x14117f020
namespace ns_CombatPathT_GetPathDestination_CombatBehaviorMisc_6 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

struct Actor
{
    uint8_t unknown000[0xd8];
    uint8_t unknown0d8;
};

extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;

uint32_t CombatObjectBase_GenerateClassType(const char* className);

uint8_t* CombatPathT_GetPathDestination_CombatBehaviorMisc_5(Actor* object, uint32_t typeID)
{
    uint32_t cachedTypeID;
    if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        cachedTypeID = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        CombatPathDestinationLocation_GetClassType_uiclassType = cachedTypeID;
    }
    else
    {
        cachedTypeID = CombatPathDestinationLocation_GetClassType_uiclassType;
    }
    if (cachedTypeID == typeID && object != NULL)
        return &object->unknown0d8;
    return NULL;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatBehaviorMisc_6

// @f4 0x14117f090
namespace ns_CombatPathT_GetPathDestination_CombatBehaviorMisc_7 {
extern int CombatPathDestinationNone_GetClassType_local_static_guard;
extern int CombatPathDestinationNone_GetClassType_uiclassType;

int CombatObjectBase_GenerateClassType(const char*);

void* CombatPathT_GetPathDestination_CombatBehaviorMisc_6(void* a1, int a2)
{
    if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathDestinationNone_GetClassType_local_static_guard = CombatPathDestinationNone_GetClassType_local_static_guard | 1;
        CombatPathDestinationNone_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
    }

    if (CombatPathDestinationNone_GetClassType_uiclassType != a2 || a1 == nullptr)
    {
        return nullptr;
    }

    return reinterpret_cast<uint8_t*>(a1) + 0x78;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatBehaviorMisc_7

// @f4 0x14117f100
namespace ns_CombatPathT_GetPathDestination_CombatBehaviorMisc_8 {
extern "C" {
    extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
    extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
    uint32_t CombatObjectBase_GenerateClassType(const char* name);
}

struct _Base_14117f100 {
    uint8_t unk00[0xa0];
};

struct _Derived_14117f100 : _Base_14117f100 {
    uint32_t dummy;
};

// Looks up cached RTTI/type id for "CombatPathDestinationLocation" and casts obj with offset adjustment.
// src: reasoned name
// src: RTTI
_Derived_14117f100* Cast(void* obj, uint32_t typeId) {
    uint32_t guard = CombatPathDestinationLocation_GetClassType_local_static_guard;
    uint32_t id;
    if (!(guard & 1)) {
        CombatPathDestinationLocation_GetClassType_local_static_guard = guard | 1;
        id = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        CombatPathDestinationLocation_GetClassType_uiclassType = id;
    } else {
        id = CombatPathDestinationLocation_GetClassType_uiclassType;
    }
    return (id == typeId && obj) ? (_Derived_14117f100*)((uint8_t*)obj + 0xa0) : 0;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatBehaviorMisc_8

// @f4 0x14117f170
namespace ns_CombatPathT_GetPathRequest_CombatBehaviorMisc {
// The sub-object handed out at 0xD0.
struct SubObject
{
    int unk00;
};

// The object being queried.
struct SomeObject
{
    void* unk000;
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
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    SubObject target;  // D0
};

uint32_t CombatPathRequestGeneric_GetClassType_CombatBehaviorMisc(SomeObject* object);

// Hands out the sub-object when the object reports the wanted kind.
SubObject* CombatPathT_GetPathRequest_CombatBehaviorMisc(SomeObject* object, uint32_t kind)
{
    if (CombatPathRequestGeneric_GetClassType_CombatBehaviorMisc(object) == kind && object != 0)
        return &object->target;
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatBehaviorMisc

// @f4 0x14117f1b0
namespace ns_CombatPathT_GetPathRequest_CombatBehaviorMisc_2 {
struct Actor
{
    uint8_t unknown000[0xd0];
    uint8_t unknown0d0;
};

uint32_t CombatPathRequestGeneric_GetClassType_CombatBehaviorMisc_2(Actor* object, uint32_t typeId);

uint8_t* CombatPathT_GetPathRequest_CombatBehaviorMisc_2(Actor* object, uint32_t typeId)
{
    if (CombatPathRequestGeneric_GetClassType_CombatBehaviorMisc_2(object, typeId) == typeId && object != NULL)
        return &object->unknown0d0;
    return NULL;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatBehaviorMisc_2

// @f4 0x14117f1f0
namespace ns_CombatPathT_GetPathRequest_CombatBehaviorMisc_3 {
int CombatPathRequestGeneric_GetClassType_CombatBehaviorMisc(void* a1);

void* CombatPathT_GetPathRequest_CombatBehaviorMisc_3(void* a1, int a2)
{
    int result = CombatPathRequestGeneric_GetClassType_CombatBehaviorMisc(a1);
    if (result == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x98;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatBehaviorMisc_3

// @f4 0x14117f230
namespace ns_CombatPathT_GetPathRequest_CombatBehaviorMisc_4 {
int CombatPathRequestGeneric_GetClassType_CombatBehaviorMisc_2(void* a1);

void* CombatPathT_GetPathRequest_CombatBehaviorMisc_4(void* a1, int a2)
{
    int result = CombatPathRequestGeneric_GetClassType_CombatBehaviorMisc_2(a1);
    if (result == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x98;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatBehaviorMisc_4

// @f4 0x14117f270
namespace ns_CombatPathT_GetPathRequest_CombatBehaviorMisc_5 {
int CombatPathRequestGeneric_GetClassType_CombatBehaviorMisc(void* a1);

void* CombatPathT_GetPathRequest_CombatBehaviorMisc_5(void* a1, int a2)
{
    int result = CombatPathRequestGeneric_GetClassType_CombatBehaviorMisc(a1);
    if (result == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x78;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatBehaviorMisc_5

// @f4 0x14117f2b0
namespace ns_CombatPathT_GetPathRequest_CombatBehaviorMisc_6 {
int CombatPathRequestGeneric_GetClassType_CombatBehaviorMisc_2(void* a1);

void* CombatPathT_GetPathRequest_CombatBehaviorMisc_6(void* a1, int a2)
{
    int result = CombatPathRequestGeneric_GetClassType_CombatBehaviorMisc_2(a1);
    if (result == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x78;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatBehaviorMisc_6

// @f4 0x14117f2f0
namespace ns_CombatPathT_GetPathRequest_CombatBehaviorMisc_7 {
struct CombatPathBase
{
    const void* const* vtable;  // 00
    uint8_t unk08[0x38];        // 08
};

struct CombatPathInterface
{
    const void* const* vtable;  // 00
};

struct CombatPathFindValidLocation : CombatPathBase, CombatPathInterface
{
    void* CombatPathT_GetPathRequest_CombatBehaviorMisc_7(uint32_t typeID);
};

uint32_t CombatPathRequestGeneric_GetClassType_CombatBehaviorMisc();

// Returns the path interface when the requested type id is this path's own type id, otherwise null.
void* CombatPathFindValidLocation::CombatPathT_GetPathRequest_CombatBehaviorMisc_7(uint32_t typeID)
{
    if (CombatPathRequestGeneric_GetClassType_CombatBehaviorMisc() == typeID)
        return static_cast<CombatPathInterface*>(this);
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatBehaviorMisc_7

// @f4 0x14117f330
namespace ns_CombatPathT_GetPathRequest_CombatBehaviorMisc_8 {
int CombatPathRequestGeneric_GetClassType_CombatBehaviorMisc_2(void* a1);

void* CombatPathT_GetPathRequest_CombatBehaviorMisc_8(void* a1, int a2)
{
    int result = CombatPathRequestGeneric_GetClassType_CombatBehaviorMisc_2(a1);
    if (result == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x40;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatBehaviorMisc_8

// @f4 0x14117f370
namespace ns_CombatPathT_GetPathType_CombatBehaviorMisc {
void CombatSharedPathT_CombatCoveredPath_GetClassType();

void CombatPathT_GetPathType_CombatBehaviorMisc(void)
{
    CombatSharedPathT_CombatCoveredPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatBehaviorMisc

// @f4 0x14117f380
namespace ns_CombatPathT_GetPathType_CombatBehaviorMisc_2 {
void CombatSharedPathT_CombatCoveredPath_GetClassType();

void CombatPathT_GetPathType_CombatBehaviorMisc_2(void)
{
    CombatSharedPathT_CombatCoveredPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatBehaviorMisc_2

// @f4 0x14117f390
namespace ns_CombatPathT_GetPathType_CombatBehaviorMisc_3 {
void CombatSharedPathT_CombatPath_GetClassType();

void CombatPathT_GetPathType_CombatBehaviorMisc_3(void)
{
    CombatSharedPathT_CombatPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatBehaviorMisc_3

// @f4 0x14117f3a0
namespace ns_CombatPathT_GetPathType_CombatBehaviorMisc_4 {
void CombatSharedPathT_CombatPath_GetClassType();

void CombatPathT_GetPathType_CombatBehaviorMisc_4(void)
{
    CombatSharedPathT_CombatPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatBehaviorMisc_4

// @f4 0x14117f3b0
namespace ns_CombatPathT_GetPathType_CombatBehaviorMisc_5 {
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard, CombatCoveredPath_GetClassType_uiclassType;
extern const char string_517[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatBehaviorMisc_5() {
    if (!(CombatCoveredPath_GetClassType_local_static_guard & 1)) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        return CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_517);
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatBehaviorMisc_5

// @f4 0x14117f3f0
namespace ns_CombatPathT_GetPathType_CombatBehaviorMisc_6 {
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard, CombatCoveredPath_GetClassType_uiclassType;
extern const char string_517[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatBehaviorMisc_6() {
    if (!(CombatCoveredPath_GetClassType_local_static_guard & 1)) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        return CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_517);
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatBehaviorMisc_6

// @f4 0x14117f430
namespace ns_CombatPathT_GetPathType_CombatBehaviorMisc_7 {
extern uint32_t CombatPath_GetClassType_local_static_guard, CombatPath_GetClassType_uiclassType;
extern const char string_512[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatBehaviorMisc_7() {
    if (!(CombatPath_GetClassType_local_static_guard & 1)) {
        CombatPath_GetClassType_local_static_guard |= 1;
        return CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_512);
    }
    return CombatPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatBehaviorMisc_7

// @f4 0x14117f470
namespace ns_CombatPathT_GetPathType_CombatBehaviorMisc_8 {
extern uint32_t CombatPath_GetClassType_local_static_guard, CombatPath_GetClassType_uiclassType;
extern const char string_512[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatBehaviorMisc_8() {
    if (!(CombatPath_GetClassType_local_static_guard & 1)) {
        CombatPath_GetClassType_local_static_guard |= 1;
        return CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_512);
    }
    return CombatPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatBehaviorMisc_8

// @f4 0x14117f4d0
namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorMisc {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* CombatPathT_GetPathingRequest_CombatBehaviorMisc(Object* obj)
{
    return obj->field_d0;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorMisc

// @f4 0x14117f4e0
namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorMisc_2 {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* CombatPathT_GetPathingRequest_CombatBehaviorMisc_2(Object* obj)
{
    return obj->field_d0;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorMisc_2

// @f4 0x14117f4f0
namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorMisc_3 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* CombatPathT_GetPathingRequest_CombatBehaviorMisc_3(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorMisc_3

// @f4 0x14117f500
namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorMisc_4 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* CombatPathT_GetPathingRequest_CombatBehaviorMisc_4(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorMisc_4

// @f4 0x14117f510
namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorMisc_5 {
struct UnkObject {
    uint64_t unk00;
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
    void* unk78;
};

void* CombatPathT_GetPathingRequest_CombatBehaviorMisc_5(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorMisc_5

// @f4 0x14117f520
namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorMisc_6 {
struct UnkObject {
    uint64_t unk00;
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
    void* unk78;
};

void* CombatPathT_GetPathingRequest_CombatBehaviorMisc_6(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorMisc_6

// @f4 0x14117f530
namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorMisc_7 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* CombatPathT_GetPathingRequest_CombatBehaviorMisc_7(UnkObject* self) {
    return self->unk40;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorMisc_7

// @f4 0x14117f540
namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorMisc_8 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* CombatPathT_GetPathingRequest_CombatBehaviorMisc_8(UnkObject* self) {
    return self->unk40;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorMisc_8

// @f4 0x14117f550
namespace ns_CombatPathRequest_GetRequest_CombatBehaviorMisc {
__int64 CombatPathRequest_GetRequest_CombatBehaviorMisc(const __int64* value)
{
    return *value;
}
}   // namespace ns_CombatPathRequest_GetRequest_CombatBehaviorMisc

// @f4 0x14117f560
namespace ns_CombatPathRequest_GetRequest_CombatBehaviorMisc_2 {
__int64 CombatPathRequest_GetRequest_CombatBehaviorMisc_2(const __int64* value)
{
    return *value;
}
}   // namespace ns_CombatPathRequest_GetRequest_CombatBehaviorMisc_2

// @f4 0x14117f570
namespace ns_CombatPathT_GetRequest_CombatBehaviorMisc {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* CombatPathT_GetRequest_CombatBehaviorMisc(Object* obj)
{
    return obj->field_d0;
}
}   // namespace ns_CombatPathT_GetRequest_CombatBehaviorMisc

// @f4 0x14117f580
namespace ns_CombatPathT_GetRequest_CombatBehaviorMisc_2 {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* CombatPathT_GetRequest_CombatBehaviorMisc_2(Object* obj)
{
    return obj->field_d0;
}
}   // namespace ns_CombatPathT_GetRequest_CombatBehaviorMisc_2

// @f4 0x14117f590
namespace ns_CombatPathT_GetRequest_CombatBehaviorMisc_3 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* CombatPathT_GetRequest_CombatBehaviorMisc_3(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatBehaviorMisc_3

// @f4 0x14117f5a0
namespace ns_CombatPathT_GetRequest_CombatBehaviorMisc_4 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* CombatPathT_GetRequest_CombatBehaviorMisc_4(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatBehaviorMisc_4

// @f4 0x14117f5b0
namespace ns_CombatPathT_GetRequest_CombatBehaviorMisc_5 {
struct UnkObject {
    uint64_t unk00;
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
    void* unk78;
};

void* CombatPathT_GetRequest_CombatBehaviorMisc_5(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetRequest_CombatBehaviorMisc_5

// @f4 0x14117f5c0
namespace ns_CombatPathT_GetRequest_CombatBehaviorMisc_6 {
struct UnkObject {
    uint64_t unk00;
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
    void* unk78;
};

void* CombatPathT_GetRequest_CombatBehaviorMisc_6(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetRequest_CombatBehaviorMisc_6

// @f4 0x14117f5d0
namespace ns_CombatPathT_GetRequest_CombatBehaviorMisc_7 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* CombatPathT_GetRequest_CombatBehaviorMisc_7(UnkObject* self) {
    return self->unk40;
}
}   // namespace ns_CombatPathT_GetRequest_CombatBehaviorMisc_7

// @f4 0x14117f5e0
namespace ns_CombatPathT_GetRequest_CombatBehaviorMisc_8 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* CombatPathT_GetRequest_CombatBehaviorMisc_8(UnkObject* self) {
    return self->unk40;
}
}   // namespace ns_CombatPathT_GetRequest_CombatBehaviorMisc_8

// @f4 0x14117f5f0
namespace ns_CombatPathT_GetRequestType_CombatBehaviorMisc {
void CombatPathRequestGeneric_GetClassType_CombatBehaviorMisc();

void CombatPathT_GetRequestType_CombatBehaviorMisc(void)
{
    CombatPathRequestGeneric_GetClassType_CombatBehaviorMisc();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatBehaviorMisc

// @f4 0x14117f600
namespace ns_CombatPathT_GetRequestType_CombatBehaviorMisc_2 {
void CombatPathRequestGeneric_GetClassType_CombatBehaviorMisc_2();

void CombatPathT_GetRequestType_CombatBehaviorMisc_2(void)
{
    CombatPathRequestGeneric_GetClassType_CombatBehaviorMisc_2();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatBehaviorMisc_2

// @f4 0x14117f610
namespace ns_CombatPathT_GetRequestType_CombatBehaviorMisc_3 {
void CombatPathRequestGeneric_GetClassType_CombatBehaviorMisc();

void CombatPathT_GetRequestType_CombatBehaviorMisc_3(void)
{
    CombatPathRequestGeneric_GetClassType_CombatBehaviorMisc();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatBehaviorMisc_3

// @f4 0x14117f620
namespace ns_CombatPathT_GetRequestType_CombatBehaviorMisc_4 {
void CombatPathRequestGeneric_GetClassType_CombatBehaviorMisc_2();

void CombatPathT_GetRequestType_CombatBehaviorMisc_4(void)
{
    CombatPathRequestGeneric_GetClassType_CombatBehaviorMisc_2();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatBehaviorMisc_4

// @f4 0x14117f630
namespace ns_CombatPathT_GetRequestType_CombatBehaviorMisc_5 {
void CombatPathRequestGeneric_GetClassType_CombatBehaviorMisc();

void CombatPathT_GetRequestType_CombatBehaviorMisc_5(void)
{
    CombatPathRequestGeneric_GetClassType_CombatBehaviorMisc();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatBehaviorMisc_5

// @f4 0x14117f640
namespace ns_CombatPathT_GetRequestType_CombatBehaviorMisc_6 {
void CombatPathRequestGeneric_GetClassType_CombatBehaviorMisc_2();

void CombatPathT_GetRequestType_CombatBehaviorMisc_6(void)
{
    CombatPathRequestGeneric_GetClassType_CombatBehaviorMisc_2();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatBehaviorMisc_6

// @f4 0x14117f650
namespace ns_CombatPathT_GetRequestType_CombatBehaviorMisc_7 {
void CombatPathRequestGeneric_GetClassType_CombatBehaviorMisc();

void CombatPathT_GetRequestType_CombatBehaviorMisc_7(void)
{
    CombatPathRequestGeneric_GetClassType_CombatBehaviorMisc();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatBehaviorMisc_7

// @f4 0x14117f660
namespace ns_CombatPathT_GetRequestType_CombatBehaviorMisc_8 {
void CombatPathRequestGeneric_GetClassType_CombatBehaviorMisc_2();

void CombatPathT_GetRequestType_CombatBehaviorMisc_8(void)
{
    CombatPathRequestGeneric_GetClassType_CombatBehaviorMisc_2();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatBehaviorMisc_8

// @f4 0x14117f670
namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatBehaviorMisc {
// The cached id and its one-time-init state.  src: reasoned name
extern "C" int CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
extern "C" unsigned int CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;

// Resolves a named policy id.  src: reasoned name
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(int* aOut, const char* aName, unsigned int aFlags, unsigned int aMode);

// Returns the policy record at +0x1E8 when the id matches.
// src: reasoned name
void* CombatNavmeshSearchT_GetSearchPolicy_CombatBehaviorMisc(void* aObject, int aId)
{
    int id;
    if ((CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
        int value = 0;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&value, "CombatPathingSearchPolicyStandard", 0, 0);
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = value;
        id = value;
    }
    else
    {
        id = CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
    }

    if (id == aId && aObject != NULL)
        return (char*)aObject + 0x1E8;
    return NULL;
}
}   // namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatBehaviorMisc

// @f4 0x14117f6f0
namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatBehaviorMisc_2 {
// Cached policy type IDs for the combat pathing templates. Bit 0 of the flags
// word marks that the search-policy ID has been resolved.  src: RTTI owner
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;   // flags: bit 1 -> search policy ID resolved
extern int CombatPathingSearchPolicyStandard_GetClassType_uiclassType;        // cached CombatPathingSearchPolicyStandard ID

// Resolves a named pathing policy type into its runtime ID.  src: callee list
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(int* outId, const char* policyName, int unused1, int unused2);

// Virtual slot 9 of CombatNavmeshSearchT<CombatPathingGoalPolicyFindValidLocation,
// CombatPathingSearchPolicyStandard> (src: RTTI in the pack).  Returns the
// embedded search-policy object when its type ID matches the requested ID.
void* CombatNavmeshSearchT_GetSearchPolicy_CombatBehaviorMisc_2(void* thisPtr, int requestedId)
{
    int policyId;
    if (!(CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1u)) {
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1u;
        int resolved = 0;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&resolved, "CombatPathingSearchPolicyStandard", 0, 0);
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = resolved;
        policyId = resolved;
    } else {
        policyId = CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
    }

    if (policyId != requestedId || !thisPtr)
        return nullptr;

    return (char*)thisPtr + 0x1e8;
}
}   // namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatBehaviorMisc_2

// @f4 0x14117f770
namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatBehaviorMisc_3 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

struct SearchPolicyObject
{
    uint8_t unknown000[0x210];
    uint8_t unknown210;
};

extern int CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern int CombatPathingSearchPolicyStandard_GetClassType_uiclassType;

void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(int* policyIndex, const char* policyName, int defaultIndex, int searchFlags);

uint8_t* CombatNavmeshSearchT_GetSearchPolicy_CombatBehaviorMisc_3(SearchPolicyObject* object, int searchPolicy)
{
    int flags = CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
    int policy;
    if ((flags & 1) == 0)
    {
        int policyIndex = 0;
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&policyIndex, "CombatPathingSearchPolicyStandard", 0, 0);
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = policyIndex;
        policy = policyIndex;
    }
    else
    {
        policy = CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
    }
    if (policy == searchPolicy && object != NULL)
        return &object->unknown210;
    return NULL;
}
}   // namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatBehaviorMisc_3

// @f4 0x14117f7f0
namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatBehaviorMisc_4 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

struct SearchPolicyObject
{
    uint8_t unknown000[0x210];
    uint8_t unknown210;
};

extern int CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern int CombatPathingSearchPolicyStandard_GetClassType_uiclassType;

void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(int* policyIndex, const char* policyName, int defaultIndex, int searchFlags);

uint8_t* CombatNavmeshSearchT_GetSearchPolicy_CombatBehaviorMisc_4(SearchPolicyObject* object, int searchPolicy)
{
    int flags = CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
    int policy;
    if ((flags & 1) == 0)
    {
        int policyIndex = 0;
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&policyIndex, "CombatPathingSearchPolicyStandard", 0, 0);
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = policyIndex;
        policy = policyIndex;
    }
    else
    {
        policy = CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
    }
    if (policy == searchPolicy && object != NULL)
        return &object->unknown210;
    return NULL;
}
}   // namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatBehaviorMisc_4

// @f4 0x14117f870
namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorMisc {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_24;
extern unsigned char CombatBehaviorTreeConditionalNode_type_24[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorMisc();

void* CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorMisc()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_24 & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_24 = CombatBehaviorTreeConditionalNode_local_static_guard_24 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_24, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorMisc);
    }
    return CombatBehaviorTreeConditionalNode_type_24;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorMisc

// @f4 0x14117f8d0
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorMisc {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_110;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_87[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMisc();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorMisc()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_110 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_110 = CombatBehaviorTreeNodeObjectBase_local_static_guard_110 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_87, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMisc);
    }
    return CombatBehaviorTreeNodeObjectBase_type_87;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorMisc

// @f4 0x14117f930
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorMisc_2 {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_109;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_86[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMisc_2();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorMisc_2()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_109 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_109 = CombatBehaviorTreeNodeObjectBase_local_static_guard_109 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_86, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMisc_2);
    }
    return CombatBehaviorTreeNodeObjectBase_type_86;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorMisc_2

// @f4 0x14117f990
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindValidLocation_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_112;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_89[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMisc_3();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindValidLocation_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_112 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_112 = CombatBehaviorTreeNodeObjectBase_local_static_guard_112 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_89, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMisc_3);
    }
    return CombatBehaviorTreeNodeObjectBase_type_89;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindValidLocation_GetType

// @f4 0x14117f9f0
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorMisc_3 {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_113;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_90[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMisc_4();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorMisc_3()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_113 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_113 = CombatBehaviorTreeNodeObjectBase_local_static_guard_113 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_90, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMisc_4);
    }
    return CombatBehaviorTreeNodeObjectBase_type_90;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorMisc_3

// @f4 0x14117fa50
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorMisc_4 {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_114;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_91[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMisc_5();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorMisc_4()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_114 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_114 = CombatBehaviorTreeNodeObjectBase_local_static_guard_114 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_91, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMisc_5);
    }
    return CombatBehaviorTreeNodeObjectBase_type_91;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorMisc_4

// @f4 0x14117fab0
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorMisc_5 {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_111;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_88[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMisc_6();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorMisc_5()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_111 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_111 = CombatBehaviorTreeNodeObjectBase_local_static_guard_111 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_88, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMisc_6);
    }
    return CombatBehaviorTreeNodeObjectBase_type_88;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorMisc_5

// @f4 0x14117fb10
namespace ns_CombatPathingRequestGeneric_GetType_CombatBehaviorMisc {
void CombatPathingRequestGeneric_GetClassType_CombatBehaviorMisc();

void CombatPathingRequestGeneric_GetType_CombatBehaviorMisc(void)
{
    CombatPathingRequestGeneric_GetClassType_CombatBehaviorMisc();
    return;
}
}   // namespace ns_CombatPathingRequestGeneric_GetType_CombatBehaviorMisc

// @f4 0x14117fb20
namespace ns_CombatPathingRequestGeneric_GetType_CombatBehaviorMisc_2 {
void CombatPathingRequestGeneric_GetClassType_CombatBehaviorMisc_2();

void CombatPathingRequestGeneric_GetType_CombatBehaviorMisc_2(void)
{
    CombatPathingRequestGeneric_GetClassType_CombatBehaviorMisc_2();
    return;
}
}   // namespace ns_CombatPathingRequestGeneric_GetType_CombatBehaviorMisc_2

// @f4 0x14117fb30
namespace ns_BSTScatterTableKernel_HashToEntry_CombatBehaviorMisc {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_CombatBehaviorMisc(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_CombatBehaviorMisc

// @f4 0x14117fb50
namespace ns_BSTScatterTableKernel_HashToEntry_CombatBehaviorMisc_2 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_CombatBehaviorMisc_2(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_CombatBehaviorMisc_2

// @f4 0x14117fb70
namespace ns_BSTScatterTableKernel_HashToIndex_CombatBehaviorMisc {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_CombatBehaviorMisc(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_CombatBehaviorMisc

// @f4 0x14117ff00
namespace ns_CombatBehaviorTreeFindValidLocation_Initialize {
struct BehaviorTree;
struct MemoryManager;
struct FixedString { const char* text; };
struct TreeNode {
    const void* dispatch;
    FixedString name;
    TreeNode* parent;
    TreeNode** children;
    uint32_t count, capacity;
};
struct TreeBranch : BSTArrayHeapAllocator, BSTArrayBase {
    void Release();
};
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);
void BSTArrayBase_dtor(BSTArrayBase*);
inline void TreeBranch::Release() {
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void* MemoryManager_Allocate(MemoryManager*, size_t, uint32_t, bool);
void CombatBehaviorTreeNode_ctor(TreeNode*);
TreeBranch* CombatBehaviorTree_AddNode(TreeBranch*, const char*, TreeNode*);
TreeBranch* CombatBehaviorTree_TreeBuilder_operator_comma(TreeBranch*, TreeBranch*);
TreeBranch* CombatBehaviorTree_TreeBuilder_operator_index(TreeBranch*, TreeBranch*);
TreeNode* CombatBehaviorTree_TreeBuilder_GetNode(TreeBranch*);
void CombatBehaviorTreeNode_AddChild(TreeNode*, TreeNode*);
void CombatBehaviorTree_CreateTree(BehaviorTree*, TreeNode*);
FixedString* BSFixedString_ctor_char(FixedString*, const char*);
void BSFixedString_operator_assign_BSFixedString_2(FixedString*, const FixedString*);
void BSFixedString_dtor(FixedString*);
int FormatTextBuffer(char*, size_t, const char*, ...);

template<class T>
inline T* AllocateNode() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return static_cast<T*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(T), 0, false));
}


struct ActorReference { virtual ~ActorReference(); };
struct ActorState { virtual ~ActorState(); };
struct Actor : ActorReference, ActorState {
    bool IsOnInvalidTriangle() const;
    bool IsOnWaterTriangle() const;
};
typedef bool (Actor::*ActorTest)() const;
struct ActorExpression { ActorTest test; };
struct ConstantNode : TreeNode { TreeNode* child; int value; };
struct ActorNode : TreeNode { TreeNode* child; ActorExpression expression; };
extern const char CombatBehaviorTreeNodeObject_vftable_21;
extern const char CombatBehaviorTreeValueNodeT_unsigned_int_int_vftable;
extern const char CombatBehaviorTreeNodeObject_vftable_20;
extern const char CombatBehaviorTreeValueNodeT_vftable_14;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorFindValidLocation_vftable;
extern const char CombatBehaviorTreeNodeObject_vftable_12;

void CombatBehaviorTreeFindValidLocation_Initialize(BehaviorTree* tree)
{
    ActorExpression largeActor = { &Actor::IsOnInvalidTriangle };
    ActorExpression generalActor = { &Actor::IsOnWaterTriangle };
    TreeNode* navmesh;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_vftable_21;
        navmesh = storage;
    } else {
        navmesh = 0;
    }
    ConstantNode* navmeshValue;
    if (ConstantNode* storage = AllocateNode<ConstantNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeValueNodeT_unsigned_int_int_vftable;
        storage->child = navmesh;
        storage->value = 1;
        navmeshValue = storage;
    } else {
        navmeshValue = 0;
    }
    FixedString navmeshText;
    BSFixedString_operator_assign_BSFixedString_2(&navmesh->name, BSFixedString_ctor_char(&navmeshText, "Find Valid Navmesh Location"));
    BSFixedString_dtor(&navmeshText);
    char navmeshLabel[260];
    FormatTextBuffer(navmeshLabel, sizeof(navmeshLabel), "ValueNode - %s", "Find Valid Navmesh Location");
    TreeBranch navmeshBranch;
    CombatBehaviorTree_AddNode(&navmeshBranch, navmeshLabel, navmeshValue);
    TreeNode* large;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_vftable_20;
        large = storage;
    } else {
        large = 0;
    }
    ActorNode* largeValue;
    if (ActorNode* storage = AllocateNode<ActorNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->child = large;
        storage->dispatch = &CombatBehaviorTreeValueNodeT_vftable_14;
        storage->expression = largeActor;
        largeValue = storage;
    } else {
        largeValue = 0;
    }
    FixedString largeText;
    BSFixedString_operator_assign_BSFixedString_2(&large->name, BSFixedString_ctor_char(&largeText, "Find Valid Large Actor Location"));
    BSFixedString_dtor(&largeText);
    char largeLabel[260];
    FormatTextBuffer(largeLabel, sizeof(largeLabel), "ValueNode - %s", "Find Valid Large Actor Location");
    TreeBranch largeBranch;
    CombatBehaviorTree_AddNode(&largeBranch, largeLabel, largeValue);
    TreeNode* general;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_CombatBehaviorFindValidLocation_vftable;
        general = storage;
    } else {
        general = 0;
    }
    ActorNode* generalValue;
    if (ActorNode* storage = AllocateNode<ActorNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->child = general;
        storage->dispatch = &CombatBehaviorTreeValueNodeT_vftable_14;
        storage->expression = generalActor;
        generalValue = storage;
    } else {
        generalValue = 0;
    }
    FixedString generalText;
    BSFixedString_operator_assign_BSFixedString_2(&general->name, BSFixedString_ctor_char(&generalText, "Find Valid Location"));
    BSFixedString_dtor(&generalText);
    char generalLabel[260];
    FormatTextBuffer(generalLabel, sizeof(generalLabel), "ValueNode - %s", "Find Valid Location");
    TreeBranch generalBranch;
    CombatBehaviorTree_AddNode(&generalBranch, generalLabel, generalValue);
    TreeNode* selector;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_vftable_12;
        selector = storage;
    } else {
        selector = 0;
    }
    TreeBranch* branches = CombatBehaviorTree_TreeBuilder_operator_comma(&generalBranch, &largeBranch);
    branches = CombatBehaviorTree_TreeBuilder_operator_comma(branches, &navmeshBranch);
    TreeBranch selectorBranch;
    TreeBranch* root = CombatBehaviorTree_TreeBuilder_operator_index(CombatBehaviorTree_AddNode(&selectorBranch, "Find Valid Location Selector", selector), branches);
    CombatBehaviorTree_CreateTree(tree, CombatBehaviorTree_TreeBuilder_GetNode(root));
    selectorBranch.Release();
    generalBranch.Release();
    largeBranch.Release();
    navmeshBranch.Release();
}
}   // namespace ns_CombatBehaviorTreeFindValidLocation_Initialize

// @f4 0x1411803c0
namespace ns_CombatBehaviorTreeReturnToCombatArea_Initialize {
struct CombatBehaviorTreeNodeObject {
    void* vtable;
};

void BSTArrayBase_dtor(void* base);
void BSTArrayHeapAllocator_dtor(void* allocator);

struct LocalArray : BSTArrayHeapAllocator {
    BSTArrayBase items;

    void Destroy()
    {
        if (data) {
            Deallocate();
            items.size = 0;
        }
        BSTArrayBase_dtor(&items);
        BSTArrayHeapAllocator_dtor(this);
    }
};

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void* CombatBehaviorTreeNodeObject_CombatBehaviorReturnToCombatArea_vftable[];
extern const char string_966[];

void MemoryManager_UpdateInitState(uint64_t* manager, int* state);
void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNodeObject* object);
void* CombatBehaviorTree_AddNode(LocalArray* array, const char* name, CombatBehaviorTreeNodeObject* object);
void* CombatBehaviorTree_TreeBuilder_GetNode(void* element);
void CombatBehaviorTree_CreateTree(void* target, void* element);

void CombatBehaviorTreeReturnToCombatArea_Initialize(void* target)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    CombatBehaviorTreeNodeObject* object =
        (CombatBehaviorTreeNodeObject*)((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x28, 0, false);
    if (object) {
        CombatBehaviorTreeNode_ctor(object);
        object->vtable = CombatBehaviorTreeNodeObject_CombatBehaviorReturnToCombatArea_vftable;
    } else {
        object = 0;
    }

    LocalArray array;
    void* element = CombatBehaviorTree_AddNode(&array, string_966, object);
    void* result = CombatBehaviorTree_TreeBuilder_GetNode(element);
    CombatBehaviorTree_CreateTree(target, result);
    array.Destroy();
}
}   // namespace ns_CombatBehaviorTreeReturnToCombatArea_Initialize

// @f4 0x1411804a0
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatBehaviorMisc {
struct SearchPayload
{
    uint8_t unk00[8];
};

struct SearchNode
{
    uint64_t unk00;
    SearchPayload unk08;
};

struct SearchState
{
    uint8_t unk00[8];
};

struct NavSearch
{
    uint8_t pad[0x1c0];
    SearchNode* unk1C0;
    uint8_t pad2[8];
    SearchState unk1D0;
};

uint8_t CombatPathingGoalPolicyFindValidLocation_IsGoal(SearchState* state, SearchPayload* payload);
void CombatNavmeshSearch_AddWaypoint(NavSearch* self, SearchNode* node);
void AStarSearch_BuildPathStart_CombatBehaviorChargingMovement(NavSearch* self);

bool CombatNavmeshSearchT_IsGoalNode_CombatBehaviorMisc(NavSearch* self, SearchNode* node)
{
    uint32_t result = CombatPathingGoalPolicyFindValidLocation_IsGoal(&self->unk1D0, &node->unk08);
    if (result == 5) {
        CombatNavmeshSearch_AddWaypoint(self, node);
        AStarSearch_BuildPathStart_CombatBehaviorChargingMovement(self);
    } else if (result == 2) {
        self->unk1C0 = node;
    }
    return result == 1;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatBehaviorMisc

// @f4 0x141180510
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatBehaviorMisc_2 {
struct NavmeshCandidate
{
    const void* navmesh;
};

struct SearchVisit
{
    const void* dispatch;
    NavmeshCandidate candidate;
};

struct NavmeshSearch;

struct NavmeshGoalPolicy
{
    NavmeshSearch* search;
};

struct NavmeshSearch
{
    uint8_t searchState[0x1c0];
    const SearchVisit* deferredVisit;
    uintptr_t searchFlags;
    NavmeshGoalPolicy goalPolicy;

    bool CombatNavmeshSearchT_IsGoalNode_CombatBehaviorMisc_2(const SearchVisit& visit);
};

uint8_t CombatPathingGoalPolicyFindValidLocation_IsGoal(NavmeshGoalPolicy* policy, const NavmeshCandidate& candidate);
void CombatNavmeshSearch_AddWaypoint(NavmeshSearch* search, const SearchVisit& visit);
void AStarSearch_BuildPathStart_CombatBehaviorChargingMovement(NavmeshSearch* search);

bool NavmeshSearch::CombatNavmeshSearchT_IsGoalNode_CombatBehaviorMisc_2(const SearchVisit& visit)
{
    enum CandidateResult { Accepted = 1, Deferred = 2, UpdateSearch = 5 };
    const unsigned result = CombatPathingGoalPolicyFindValidLocation_IsGoal(&goalPolicy, visit.candidate);
    if (result == UpdateSearch)
    {
        CombatNavmeshSearch_AddWaypoint(this, visit);
        AStarSearch_BuildPathStart_CombatBehaviorChargingMovement(this);
    }
    else if (result == Deferred)
    {
        deferredVisit = &visit;
    }
    return result == Accepted;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatBehaviorMisc_2

// @f4 0x141180580
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatBehaviorMisc_3 {
struct SearchNode;

// Goal policy of the search (return to the combat area); classifies a node's location.
struct GoalPolicy {
    uint8_t CombatPathingGoalPolicyReturnToCombatArea_IsGoal(const void* location);
};

// Navmesh search node: the location starts at +0x08.
struct SearchNode {
    void* unk00;
    uint8_t location[0x28];
};

// Combat navmesh search: the found node at +0x1c0, the goal policy at +0x1d0.
struct Search {
    void CombatNavmeshSearch_AddWaypoint(SearchNode* node);
    void AStarSearch_BuildPathStart_CombatBehaviorChargingMovement();
    bool CombatNavmeshSearchT_IsGoalNode_CombatBehaviorMisc_3(SearchNode* node);

    uint8_t unk00[0x1c0];
    SearchNode* goalNode;
    void* unk1c8;
    GoalPolicy goal;
};

bool Search::CombatNavmeshSearchT_IsGoalNode_CombatBehaviorMisc_3(SearchNode* node)
{
    int result = goal.CombatPathingGoalPolicyReturnToCombatArea_IsGoal(node->location);
    if (result == 5) {
        CombatNavmeshSearch_AddWaypoint(node);
        AStarSearch_BuildPathStart_CombatBehaviorChargingMovement();
    } else if (result == 2) {
        goalNode = node;
    }
    return result == 1;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatBehaviorMisc_3

// @f4 0x1411805f0
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatBehaviorMisc_4 {
struct CombatPathingNodeLocation
{
    uint32_t unk00;
};

struct CombatPathingSearchNode
{
    void* unk00;
    CombatPathingNodeLocation location;
};

class CombatPathingGoalPolicyReturnToCombatArea
{
public:
    uint8_t CombatPathingGoalPolicyReturnToCombatArea_IsGoal(const CombatPathingNodeLocation* location);
};

class CombatPathingSearchPolicyStandard;

class CombatNavmeshSearch
{
public:
    void CombatNavmeshSearch_AddWaypoint(CombatPathingSearchNode* node);
    void AStarSearch_BuildPathStart_CombatBehaviorChargingMovement();
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch
{
public:
    bool IsGoalNode(CombatPathingSearchNode* node);
};

// Tests the node against the goal policy at +0x1d0: 5 finishes the search at this node, 2 records it as the goal.
template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>::IsGoalNode(
    CombatPathingSearchNode* node)
{
    CombatPathingGoalPolicyReturnToCombatArea* goalPolicy =
        reinterpret_cast<CombatPathingGoalPolicyReturnToCombatArea*>(reinterpret_cast<uint8_t*>(this) + 0x1d0);
    int result = goalPolicy->CombatPathingGoalPolicyReturnToCombatArea_IsGoal(&node->location);
    if (result == 5)
    {
        CombatNavmeshSearch_AddWaypoint(node);
        AStarSearch_BuildPathStart_CombatBehaviorChargingMovement();
    }
    else if (result == 2)
    {
        *reinterpret_cast<CombatPathingSearchNode**>(reinterpret_cast<uint8_t*>(this) + 0x1c0) = node;
    }
    return result == 1;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatBehaviorMisc_4

// @f4 0x141180660
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorMisc {
void CombatBehaviorStack_CheckBuffer(void* object, int value);
void CombatBehaviorEventSink_ctor_CombatBehaviorMisc(uint8_t* field);
void CombatFlagsT_int_LoadGame(void* destination, void* source);

struct Element
{
    uint8_t unknown000;
    uint8_t unknown001;
    uint8_t unknown002[2];
    uint32_t unknown004;
};

struct Object
{
    uint8_t* base;
    uint8_t unknown008[4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorMisc(void* context, Object* object, void* source)
{
    uint32_t nextOffset = object->unknown00c + 8;
    CombatBehaviorStack_CheckBuffer(object, nextOffset);
    uint32_t currentOffset = object->unknown00c;
    object->unknown00c = nextOffset;
    Element* element = (Element*)(object->base + currentOffset);
    if (element != nullptr)
    {
        CombatBehaviorEventSink_ctor_CombatBehaviorMisc(&element->unknown001);
        element->unknown004 = 3;
    }
    CombatFlagsT_int_LoadGame(object->base + object->unknown120 + 4, source);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorMisc

// @f4 0x1411806d0
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorMisc_2 {
struct Arg1;
struct Blob1;
struct Blob2;

struct Arg1
{
	unsigned __int64 u0;
	char pad08[0x4];
	unsigned int uc;
	char pad10[0x110];
	unsigned int u120;
};

struct Member1_Blob1
{
	char data[0x1];
};

struct Member2_Blob1
{
	char data[0x12];
};

#pragma pack(push, 1)
struct Blob1
{
	char pad00[0x1];
	Member1_Blob1 k1;
	Member2_Blob1 k2;
	unsigned __int64 u14;
	unsigned int u1c;
	char* p20;
	char pad28[0x8];
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
};
#pragma pack(pop)

extern char BSTScatterTableKernel_deadbeef_267[];
void CombatBehaviorStack_CheckBuffer(Arg1*, unsigned int);
void CombatBehaviorEventSink_ctor_CombatBehaviorMisc_3(void*);
void CombatBehaviorEventSink_ctor_CombatBehaviorMisc_2(void*);
void CombatBehaviorCheckUnreachableTarget_LoadGame(Blob2*, unsigned __int64);

void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorMisc_2(void*, Arg1* apArg1, unsigned __int64 auiArg2)
{
	unsigned int v0 = apArg1->uc + 0x50;
	CombatBehaviorStack_CheckBuffer(apArg1, v0);
	unsigned int v1 = apArg1->uc;
	apArg1->uc = v0;
	Blob1* v2 = (Blob1*)((char*)apArg1->u0 + (unsigned __int64)v1);
	if (v2)
	{
	CombatBehaviorEventSink_ctor_CombatBehaviorMisc_3(&v2->k1);
	CombatBehaviorEventSink_ctor_CombatBehaviorMisc_2(&v2->k2);
	v2->u14 = 0;
	v2->u1c = 0;
	v2->u30 = 0;
	v2->p20 = BSTScatterTableKernel_deadbeef_267;
	v2->u38 = 0;
	v2->u40 = 0xff7fffff;
	v2->u44 = 0xff7fffff;
	v2->u48 = 0;
	}
	CombatBehaviorCheckUnreachableTarget_LoadGame((Blob2*)((char*)apArg1->u0 + (unsigned __int64)apArg1->u120), auiArg2);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorMisc_2

// @f4 0x141180770
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorMisc_3 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void* CombatObjectT_Load_CombatObject(void* self);

struct Cls {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorMisc_3(Cls* self, Cls* obj, void* arg)
{
    uint32_t ebx = obj->unk0c + 8;
    CombatBehaviorStack_CheckBuffer(obj, ebx);
    uint32_t old = obj->unk0c;
    obj->unk0c = ebx;
    uint8_t* rcx = static_cast<uint8_t*>(obj->unk00) + old;
    if (rcx != nullptr) {
        *reinterpret_cast<void**>(rcx) = nullptr;
    }
    uint8_t* rbx = static_cast<uint8_t*>(obj->unk00) + obj->unk120;
    void* rax = CombatObjectT_Load_CombatObject(arg);
    void* rcx2 = *reinterpret_cast<void**>(rbx);
    if (rcx2 != rax) {
        if (rax != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted*>(rax)->refCount);
        }
        *reinterpret_cast<void**>(rbx) = rax;
        if (rcx2 != nullptr) {
            long v = _InterlockedDecrement(&reinterpret_cast<RefCounted*>(rcx2)->refCount);
            if (v == 0) {
                void** vtbl = *reinterpret_cast<void***>(rcx2);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rcx2);
            }
        }
    }
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorMisc_3

// @f4 0x1411807f0
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorMisc_4 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void* CombatObjectT_Load_CombatObject(void* self);

struct Cls {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorMisc_4(Cls* self, Cls* obj, void* arg)
{
    uint32_t ebx = obj->unk0c + 8;
    CombatBehaviorStack_CheckBuffer(obj, ebx);
    uint32_t old = obj->unk0c;
    obj->unk0c = ebx;
    uint8_t* rcx = static_cast<uint8_t*>(obj->unk00) + old;
    if (rcx != nullptr) {
        *reinterpret_cast<void**>(rcx) = nullptr;
    }
    uint8_t* rbx = static_cast<uint8_t*>(obj->unk00) + obj->unk120;
    void* rax = CombatObjectT_Load_CombatObject(arg);
    void* rcx2 = *reinterpret_cast<void**>(rbx);
    if (rcx2 != rax) {
        if (rax != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted*>(rax)->refCount);
        }
        *reinterpret_cast<void**>(rbx) = rax;
        if (rcx2 != nullptr) {
            long v = _InterlockedDecrement(&reinterpret_cast<RefCounted*>(rcx2)->refCount);
            if (v == 0) {
                void** vtbl = *reinterpret_cast<void***>(rcx2);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rcx2);
            }
        }
    }
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorMisc_4

// @f4 0x141180870
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorMisc_5 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void* CombatObjectT_Load_CombatObject(void* self);

struct Cls {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorMisc_5(Cls* self, Cls* obj, void* arg)
{
    uint32_t ebx = obj->unk0c + 8;
    CombatBehaviorStack_CheckBuffer(obj, ebx);
    uint32_t old = obj->unk0c;
    obj->unk0c = ebx;
    uint8_t* rcx = static_cast<uint8_t*>(obj->unk00) + old;
    if (rcx != nullptr) {
        *reinterpret_cast<void**>(rcx) = nullptr;
    }
    uint8_t* rbx = static_cast<uint8_t*>(obj->unk00) + obj->unk120;
    void* rax = CombatObjectT_Load_CombatObject(arg);
    void* rcx2 = *reinterpret_cast<void**>(rbx);
    if (rcx2 != rax) {
        if (rax != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted*>(rax)->refCount);
        }
        *reinterpret_cast<void**>(rbx) = rax;
        if (rcx2 != nullptr) {
            long v = _InterlockedDecrement(&reinterpret_cast<RefCounted*>(rcx2)->refCount);
            if (v == 0) {
                void** vtbl = *reinterpret_cast<void***>(rcx2);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rcx2);
            }
        }
    }
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorMisc_5

// @f4 0x141180aa0
namespace ns_CombatPathRequestGeneric_LoadGame_CombatBehaviorMisc {
uint64_t CombatPathRequest_LoadGame_CombatBehaviorMisc();
uint64_t BGSLoadGameBuffer_LoadDataEndian(uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t CombatPathingSearchPolicyStandard_LoadGame(uint64_t, uint64_t);

uint64_t CombatPathRequestGeneric_LoadGame_CombatBehaviorMisc(uint64_t arg1, uint64_t arg2)
{
    CombatPathRequest_LoadGame_CombatBehaviorMisc();
    BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0x10, static_cast<uint32_t>(static_cast<uint64_t>(4) + 0x8), 4);
    BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0x1c, 1, 1);
    return CombatPathingSearchPolicyStandard_LoadGame(arg1 + 0x20, arg2);
}
}   // namespace ns_CombatPathRequestGeneric_LoadGame_CombatBehaviorMisc

// @f4 0x141180b00
namespace ns_CombatPathRequestGeneric_LoadGame_CombatBehaviorMisc_2 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	void IncRefCount() { _InterlockedIncrement(&m_refCount); }

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	NiPointer& operator=(T* a_object)
	{
		T* old = m_object;
		if (old != a_object) {
			if (a_object) {
				a_object->IncRefCount();
			}
			m_object = a_object;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}

	T* m_object;
};

struct LoadSource;


struct SubRecordA0
{
	void* m_data;  // 00
};

NiRefObject* CombatObjectT_Load_CombatObject(LoadSource* a_source);
void BGSLoadGameBuffer_LoadDataEndian(LoadSource* a_source, void* a_buffer, unsigned int a_size, unsigned int a_elementSize);
void CombatPathingSearchPolicyStandard_LoadGame(SubRecordA0* a_record, LoadSource* a_source);

class LoadedObject;

void CombatPathRequest_LoadGame_CombatBehaviorMisc_2(LoadedObject* a_object, LoadSource* a_source);

// Loads the first part through CombatPathRequest_LoadGame_CombatBehaviorMisc_2, then the object pointer at +0x30, the point at +0x38 and the record at
// +0x48 from the source.
class LoadedObject
{
public:
	void CombatPathRequestGeneric_LoadGame_CombatBehaviorMisc_2(LoadSource* a_source);

	void*                  unk00;     // 00
	void*                  unk08;     // 08
	void*                  unk10;     // 10
	void*                  unk18;     // 18
	void*                  unk20;     // 20
	void*                  unk28;     // 28
	NiPointer<NiRefObject> m_object;  // 30
	NiPoint3               m_point;   // 38
	SubRecordA0            m_record;  // 48
};

void LoadedObject::CombatPathRequestGeneric_LoadGame_CombatBehaviorMisc_2(LoadSource* a_source)
{
	CombatPathRequest_LoadGame_CombatBehaviorMisc_2(this, a_source);
	m_object = CombatObjectT_Load_CombatObject(a_source);
	BGSLoadGameBuffer_LoadDataEndian(a_source, &m_point, 12, 4);
	CombatPathingSearchPolicyStandard_LoadGame(&m_record, a_source);
}
}   // namespace ns_CombatPathRequestGeneric_LoadGame_CombatBehaviorMisc_2

// @f4 0x141180b70
namespace ns_CombatPathT_LoadGame_CombatBehaviorMisc {
// src: symbol map (BGSLoadGameBuffer)
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

class Actor;

class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);
};

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                               // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy() { delete this; }

    volatile long m_refCount;   // 08
};

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    void BSPathingSolution_dtor();                                         // destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy()
    {
        BSPathingSolution_dtor();
        GetMemoryManager().Deallocate(this, false);
    }

    volatile long m_refCount;   // 00
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    explicit BSTSmartPointer(T* pointer) : m_pointer(pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void PathingStreamLoadGame_ctor(BGSLoadGameBuffer* buffer);                // constructor
    void PathingStreamLoadGame_dtor();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    // src: reasoned name (slot 18, the pathing request of the path)
    virtual BSPathingRequest* GetPathingRequest() const;

    // src: reasoned name (the request state of the path)
    int32_t GetState() const { return eState; }

    uint8_t pad08[0x14 - 0x08];
    int32_t eState;                 // 14
    uint8_t pad18[0x40 - 0x18];
};

// src: PC_PDB_2019 (CombatPathManager)
class CombatPathManager
{
public:
    bool SetPath(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSPathingSolution>& solution);
    bool QueueRequest(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request);
};

extern CombatPathManager* BSTSingletonSDMBase_pinstanceS_112;    // the combat path manager


// src: PC_PDB_2019 (CombatCoveredPath)
class CombatCoveredPath : public CombatPath
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (the request state of the covered path)
    int32_t GetState() const { return m_coveredState; }

    int32_t m_coveredState;         // 40
    uint8_t pad44[0x78 - 0x44];
};

// src: PC_PDB_2019 (CombatSharedPathT<T>)
template <class T>
class CombatSharedPathT : public T
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (the request state of the shared path)
    int32_t GetState() const { return m_sharedState; }

    uint8_t padShared[0x40];
    int32_t m_sharedState;          // +40
    uint8_t padShared44[0x58 - 0x44];
};

// src: PC_PDB_2019 (CombatPathingGoalPolicy)
class CombatPathingGoalPolicy
{
public:
    uint8_t pad00[0x08];
};

// src: PC_PDB_2019 (CombatPathingGoalPolicyFindValidLocation)
class CombatPathingGoalPolicyFindValidLocation : public CombatPathingGoalPolicy
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        apLoadGameBuffer->LoadDataEndian(&GoalLocation, sizeof(GoalLocation), sizeof(float));
        apLoadGameBuffer->LoadDataEndian(&ucTraversalFlags, sizeof(ucTraversalFlags), sizeof(ucTraversalFlags));
    }

    NiPoint3 GoalLocation;          // 08
    uint8_t ucTraversalFlags;       // 14
};

// src: symbol map (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CombatPathDestinationNone)
class CombatPathDestinationNone
{
public:
    void LoadGame(BGSLoadGameBuffer*) {}
};
// src: symbol map (CombatPathingRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathingRequestGeneric
{
};

// src: symbol map (CombatPathRequest<T>)
template <class T>
class CombatPathRequest
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* m_request;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >::LoadGame(apLoadGameBuffer);
        GoalPolicy.LoadGame(apLoadGameBuffer);
        SearchPolicy.LoadGame(apLoadGameBuffer);
    }

    Goal GoalPolicy;                // 08
    Search SearchPolicy;            // 20
};


// src: PC_PDB_2019 (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x141180b70
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    Destination::LoadGame(apLoadGameBuffer);
    if (this->GetState() == 8) {
        PathingStreamLoadGame stream;
        stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution> sppath;
        stream.Stream().ReadSolution(sppath);
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_112->SetPath(this, request, sppath);
        request.Release();
        sppath.Release();
        stream.PathingStreamLoadGame_dtor();
    } else if (this->GetState() == 7) {
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_112->QueueRequest(this, request);
        request.Release();
    }
}

template class CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>;
}   // namespace ns_CombatPathT_LoadGame_CombatBehaviorMisc

// @f4 0x141180d10
namespace ns_CombatPathT_LoadGame_CombatBehaviorMisc_2 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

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
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    int mode;
    uint32_t unkbc;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t sub1;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t sub2;
};

extern "C" {
void CombatSharedPathT_CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestGeneric_LoadGame_CombatBehaviorMisc_2(void* sub, void* arg);
void CombatPathDestinationLocation_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatSharedPathT_CombatCoveredPath_LoadGame(this, arg);
    CombatPathRequestGeneric_LoadGame_CombatBehaviorMisc_2(&sub1, arg);
    CombatPathDestinationLocation_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatBehaviorMisc_2

// @f4 0x141180e80
namespace ns_CombatPathT_LoadGame_CombatBehaviorMisc_3 {
// src: symbol map (BGSLoadGameBuffer)
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

class Actor;

class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);
};

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                               // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy() { delete this; }

    volatile long m_refCount;   // 08
};

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    void BSPathingSolution_dtor();                                         // destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy()
    {
        BSPathingSolution_dtor();
        GetMemoryManager().Deallocate(this, false);
    }

    volatile long m_refCount;   // 00
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    explicit BSTSmartPointer(T* pointer) : m_pointer(pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void PathingStreamLoadGame_ctor(BGSLoadGameBuffer* buffer);                // constructor
    void PathingStreamLoadGame_dtor();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    // src: reasoned name (slot 18, the pathing request of the path)
    virtual BSPathingRequest* GetPathingRequest() const;

    // src: reasoned name (the request state of the path)
    int32_t GetState() const { return eState; }

    uint8_t pad08[0x14 - 0x08];
    int32_t eState;                 // 14
    uint8_t pad18[0x40 - 0x18];
};

// src: PC_PDB_2019 (CombatPathManager)
class CombatPathManager
{
public:
    bool SetPath(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSPathingSolution>& solution);
    bool QueueRequest(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request);
};

extern CombatPathManager* BSTSingletonSDMBase_pinstanceS_112;    // the combat path manager


// src: PC_PDB_2019 (CombatSharedPathT<T>)
template <class T>
class CombatSharedPathT : public T
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (the request state of the shared path)
    int32_t GetState() const { return m_sharedState; }

    uint8_t padShared[0x40];
    int32_t m_sharedState;          // +40
    uint8_t padShared44[0x58 - 0x44];
};

// src: PC_PDB_2019 (CombatPathingGoalPolicy)
class CombatPathingGoalPolicy
{
public:
    uint8_t pad00[0x08];
};

// src: PC_PDB_2019 (CombatPathingGoalPolicyFindValidLocation)
class CombatPathingGoalPolicyFindValidLocation : public CombatPathingGoalPolicy
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        apLoadGameBuffer->LoadDataEndian(&GoalLocation, sizeof(GoalLocation), sizeof(float));
        apLoadGameBuffer->LoadDataEndian(&ucTraversalFlags, sizeof(ucTraversalFlags), sizeof(ucTraversalFlags));
    }

    NiPoint3 GoalLocation;          // 08
    uint8_t ucTraversalFlags;       // 14
};

// src: symbol map (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CombatPathDestinationNone)
class CombatPathDestinationNone
{
public:
    void LoadGame(BGSLoadGameBuffer*) {}
};
// src: symbol map (CombatPathingRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathingRequestGeneric
{
};

// src: symbol map (CombatPathRequest<T>)
template <class T>
class CombatPathRequest
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* m_request;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >::LoadGame(apLoadGameBuffer);
        GoalPolicy.LoadGame(apLoadGameBuffer);
        SearchPolicy.LoadGame(apLoadGameBuffer);
    }

    Goal GoalPolicy;                // 08
    Search SearchPolicy;            // 20
};


// src: PC_PDB_2019 (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x141180e80
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    Destination::LoadGame(apLoadGameBuffer);
    if (this->GetState() == 8) {
        PathingStreamLoadGame stream;
        stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution> sppath;
        stream.Stream().ReadSolution(sppath);
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_112->SetPath(this, request, sppath);
        request.Release();
        sppath.Release();
        stream.PathingStreamLoadGame_dtor();
    } else if (this->GetState() == 7) {
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_112->QueueRequest(this, request);
        request.Release();
    }
}

template class CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>;
}   // namespace ns_CombatPathT_LoadGame_CombatBehaviorMisc_3

// @f4 0x141181020
namespace ns_CombatPathT_LoadGame_CombatBehaviorMisc_4 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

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
    int mode;
    uint32_t unk84;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t sub1;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t sub2;
};

extern "C" {
void CombatSharedPathT_CombatPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestGeneric_LoadGame_CombatBehaviorMisc_2(void* sub, void* arg);
void CombatPathDestinationLocation_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatSharedPathT_CombatPath_LoadGame(this, arg);
    CombatPathRequestGeneric_LoadGame_CombatBehaviorMisc_2(&sub1, arg);
    CombatPathDestinationLocation_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatBehaviorMisc_4

// @f4 0x141181190
namespace ns_CombatPathT_LoadGame_CombatBehaviorMisc_5 {
// src: symbol map (BGSLoadGameBuffer)
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

class Actor;

class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);
};

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                               // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy() { delete this; }

    volatile long m_refCount;   // 08
};

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    void BSPathingSolution_dtor();                                         // destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy()
    {
        BSPathingSolution_dtor();
        GetMemoryManager().Deallocate(this, false);
    }

    volatile long m_refCount;   // 00
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    explicit BSTSmartPointer(T* pointer) : m_pointer(pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void PathingStreamLoadGame_ctor(BGSLoadGameBuffer* buffer);                // constructor
    void PathingStreamLoadGame_dtor();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    // src: reasoned name (slot 18, the pathing request of the path)
    virtual BSPathingRequest* GetPathingRequest() const;

    // src: reasoned name (the request state of the path)
    int32_t GetState() const { return eState; }

    uint8_t pad08[0x14 - 0x08];
    int32_t eState;                 // 14
    uint8_t pad18[0x40 - 0x18];
};

// src: PC_PDB_2019 (CombatPathManager)
class CombatPathManager
{
public:
    bool SetPath(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSPathingSolution>& solution);
    bool QueueRequest(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request);
};

extern CombatPathManager* BSTSingletonSDMBase_pinstanceS_112;    // the combat path manager


// src: PC_PDB_2019 (CombatCoveredPath)
class CombatCoveredPath : public CombatPath
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (the request state of the covered path)
    int32_t GetState() const { return m_coveredState; }

    int32_t m_coveredState;         // 40
    uint8_t pad44[0x78 - 0x44];
};

// src: PC_PDB_2019 (CombatPathingGoalPolicy)
class CombatPathingGoalPolicy
{
public:
    uint8_t pad00[0x08];
};

// src: PC_PDB_2019 (CombatPathingGoalPolicyFindValidLocation)
class CombatPathingGoalPolicyFindValidLocation : public CombatPathingGoalPolicy
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        apLoadGameBuffer->LoadDataEndian(&GoalLocation, sizeof(GoalLocation), sizeof(float));
        apLoadGameBuffer->LoadDataEndian(&ucTraversalFlags, sizeof(ucTraversalFlags), sizeof(ucTraversalFlags));
    }

    NiPoint3 GoalLocation;          // 08
    uint8_t ucTraversalFlags;       // 14
};

// src: symbol map (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CombatPathDestinationNone)
class CombatPathDestinationNone
{
public:
    void LoadGame(BGSLoadGameBuffer*) {}
};
// src: symbol map (CombatPathingRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathingRequestGeneric
{
};

// src: symbol map (CombatPathRequest<T>)
template <class T>
class CombatPathRequest
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* m_request;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >::LoadGame(apLoadGameBuffer);
        GoalPolicy.LoadGame(apLoadGameBuffer);
        SearchPolicy.LoadGame(apLoadGameBuffer);
    }

    Goal GoalPolicy;                // 08
    Search SearchPolicy;            // 20
};


// src: PC_PDB_2019 (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x141181190
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    Destination::LoadGame(apLoadGameBuffer);
    if (this->GetState() == 8) {
        PathingStreamLoadGame stream;
        stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution> sppath;
        stream.Stream().ReadSolution(sppath);
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_112->SetPath(this, request, sppath);
        request.Release();
        sppath.Release();
        stream.PathingStreamLoadGame_dtor();
    } else if (this->GetState() == 7) {
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_112->QueueRequest(this, request);
        request.Release();
    }
}

template class CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>;
}   // namespace ns_CombatPathT_LoadGame_CombatBehaviorMisc_5

// @f4 0x141181320
namespace ns_CombatPathT_LoadGame_CombatBehaviorMisc_6 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    int mode;
    uint32_t unk44;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t sub1;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t sub2;
};

extern "C" {
void CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestGeneric_LoadGame_CombatBehaviorMisc_2(void* sub, void* arg);
void CombatPathDestinationLocation_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatCoveredPath_LoadGame(this, arg);
    CombatPathRequestGeneric_LoadGame_CombatBehaviorMisc_2(&sub1, arg);
    CombatPathDestinationLocation_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatBehaviorMisc_6

// @f4 0x141181490
namespace ns_CombatPathT_LoadGame_CombatBehaviorMisc_7 {
// src: symbol map (BGSLoadGameBuffer)
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

class Actor;

class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);
};

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                               // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy() { delete this; }

    volatile long m_refCount;   // 08
};

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    void BSPathingSolution_dtor();                                         // destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy()
    {
        BSPathingSolution_dtor();
        GetMemoryManager().Deallocate(this, false);
    }

    volatile long m_refCount;   // 00
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    explicit BSTSmartPointer(T* pointer) : m_pointer(pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void PathingStreamLoadGame_ctor(BGSLoadGameBuffer* buffer);                // constructor
    void PathingStreamLoadGame_dtor();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    // src: reasoned name (slot 18, the pathing request of the path)
    virtual BSPathingRequest* GetPathingRequest() const;

    // src: reasoned name (the request state of the path)
    int32_t GetState() const { return eState; }

    uint8_t pad08[0x14 - 0x08];
    int32_t eState;                 // 14
    uint8_t pad18[0x40 - 0x18];
};

// src: PC_PDB_2019 (CombatPathManager)
class CombatPathManager
{
public:
    bool SetPath(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSPathingSolution>& solution);
    bool QueueRequest(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request);
};

extern CombatPathManager* BSTSingletonSDMBase_pinstanceS_112;    // the combat path manager


// src: PC_PDB_2019 (CombatPathingGoalPolicy)
class CombatPathingGoalPolicy
{
public:
    uint8_t pad00[0x08];
};

// src: PC_PDB_2019 (CombatPathingGoalPolicyFindValidLocation)
class CombatPathingGoalPolicyFindValidLocation : public CombatPathingGoalPolicy
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        apLoadGameBuffer->LoadDataEndian(&GoalLocation, sizeof(GoalLocation), sizeof(float));
        apLoadGameBuffer->LoadDataEndian(&ucTraversalFlags, sizeof(ucTraversalFlags), sizeof(ucTraversalFlags));
    }

    NiPoint3 GoalLocation;          // 08
    uint8_t ucTraversalFlags;       // 14
};

// src: symbol map (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CombatPathDestinationNone)
class CombatPathDestinationNone
{
public:
    void LoadGame(BGSLoadGameBuffer*) {}
};
// src: symbol map (CombatPathingRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathingRequestGeneric
{
};

// src: symbol map (CombatPathRequest<T>)
template <class T>
class CombatPathRequest
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* m_request;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >::LoadGame(apLoadGameBuffer);
        GoalPolicy.LoadGame(apLoadGameBuffer);
        SearchPolicy.LoadGame(apLoadGameBuffer);
    }

    Goal GoalPolicy;                // 08
    Search SearchPolicy;            // 20
};


// src: PC_PDB_2019 (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x141181490
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    Destination::LoadGame(apLoadGameBuffer);
    if (this->GetState() == 8) {
        PathingStreamLoadGame stream;
        stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution> sppath;
        stream.Stream().ReadSolution(sppath);
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_112->SetPath(this, request, sppath);
        request.Release();
        sppath.Release();
        stream.PathingStreamLoadGame_dtor();
    } else if (this->GetState() == 7) {
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_112->QueueRequest(this, request);
        request.Release();
    }
}

template class CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>;
}   // namespace ns_CombatPathT_LoadGame_CombatBehaviorMisc_7

// @f4 0x141181620
namespace ns_CombatPathT_LoadGame_CombatBehaviorMisc_8 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint32_t unk10;
    int mode;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t sub1;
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
    uint64_t unk98;
    uint64_t sub2;
};

extern "C" {
void CombatPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestGeneric_LoadGame_CombatBehaviorMisc_2(void* sub, void* arg);
void CombatPathDestinationLocation_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatPath_LoadGame(this, arg);
    CombatPathRequestGeneric_LoadGame_CombatBehaviorMisc_2(&sub1, arg);
    CombatPathDestinationLocation_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatBehaviorMisc_8

// @f4 0x141181790
namespace ns_CombatPathingRequestGeneric_LoadGame_CombatBehaviorMisc {
// CombatPathingRequestGeneric<CombatPathingGoalPolicyFindValidLocation,
// CombatPathingSearchPolicyStandard>::LoadGame  // src: PDB 1.10.155

struct BGSLoadGameBuffer;

struct CombatPathingGoal  // src: PDB 1.10.155
{
    float fLocation[3];
    uint8_t ucTraversalFlags;
    uint8_t pad[3];
};

struct CombatPathingRequestGeneric  // src: PDB 1.10.155
{
    uint8_t pad0[0x170];
    CombatPathingGoal GoalData;
    uint8_t SearchData[8];
};

extern "C" {
void CombatPathingRequest_LoadGame(CombatPathingRequestGeneric* self, BGSLoadGameBuffer* buffer);
void BGSLoadGameBuffer_LoadDataEndian(BGSLoadGameBuffer* buffer, void* data, uint32_t byteCount, uint32_t elementSize);
void CombatPathingSearchPolicyStandard_LoadGame(void* self, BGSLoadGameBuffer* buffer);
}

void CombatPathingRequestGeneric_LoadGame_CombatBehaviorMisc(CombatPathingRequestGeneric* this_, BGSLoadGameBuffer* apLoadGameBuffer)
{
    CombatPathingRequest_LoadGame(this_, apLoadGameBuffer);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &this_->GoalData.fLocation, 0xC, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &this_->GoalData.ucTraversalFlags, 1, 1);
    CombatPathingSearchPolicyStandard_LoadGame(&this_->SearchData, apLoadGameBuffer);
}
}   // namespace ns_CombatPathingRequestGeneric_LoadGame_CombatBehaviorMisc

// @f4 0x1411817f0
namespace ns_CombatPathingRequestGeneric_LoadGame_CombatBehaviorMisc_2 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* dest, unsigned int size, unsigned int elementSize);
};

class CombatObject
{
public:
    virtual void Dummy0();
    virtual void DeleteThis();
    long refCount;      // 0x08
};

// CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Load
class CombatObjectSaveLoadManager;
class BGSSaveGameBuffer;
template <class T, class M, class S, class L> class CombatObjectT
{
public:
    static T* Load(L* buffer);
};

class CombatPathingGoalPolicyReturnToCombatArea
{
public:
    char data[0x20];
};

class CombatPathingSearchPolicyStandard
{
public:
    void LoadGame(BGSLoadGameBuffer* buffer);
    char data[0x18];
};

class CombatPathingRequest
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    char pad[0x190 - 8];
};

template <class Goal, class Search>
class CombatPathingRequestGeneric : public CombatPathingRequest
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    CombatObject* object;       // 0x190
    char goalData[16];         // 0x198
    Search SearchData;          // 0x1a8
};

// src: PC_PDB_2019 0x1411817f0
template <class Goal, class Search>
void CombatPathingRequestGeneric<Goal, Search>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    CombatPathingRequest::LoadGame(apLoadGameBuffer);
    CombatObject* loaded = CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer);
    CombatObject* old = object;
    if (old != loaded)
    {
        if (loaded)
            _InterlockedIncrement(&loaded->refCount);
        object = loaded;
        if (old && AtomicDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
    apLoadGameBuffer->LoadDataEndian(goalData, 12, 4);
    SearchData.LoadGame(apLoadGameBuffer);
}

template class CombatPathingRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>;
}   // namespace ns_CombatPathingRequestGeneric_LoadGame_CombatBehaviorMisc_2

// @f4 0x141181870
namespace ns_BSTScatterTableKernel_NoOpFunctor_CombatBehaviorMisc {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_CombatBehaviorMisc()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_CombatBehaviorMisc

// @f4 0x141181880
namespace ns_CombatBehaviorWaitForEventBase_ProcessEvent {
// The combat behavior thread that runs the current actor's behavior tree.  src: PC_PDB_2019 (CombatBehaviorThread)
class CombatBehaviorThread {
public:
    void Resume();  // src: PC_PDB_2019 0x1410c7de0
};

// The behavior thread of the current OS thread.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// Combat behavior flags.  src: PC_PDB_2019 (CombatFlagsT<int>)
struct Unknown_Flags {
    bool IsSet(int flag) const { return ((static_cast<uint32_t>(value) >> flag) & 1) != 0; }
    void Clear(int flag) { value &= ~(1 << flag); }

    int value;
};

class CombatUnreachableTargetAddedEvent;

// A behavior branch that waits for an event and resumes the behavior thread when it arrives.
// src: PC_PDB_2019 (CombatBehaviorWaitForEventBase<CombatBehaviorWaitForEvent<CombatUnreachableTargetAddedEvent const>, ...>)
class Unknown {
public:
    void CombatBehaviorWaitForEventBase_ProcessEvent(const CombatUnreachableTargetAddedEvent& event);

    uint32_t unk00;
    Unknown_Flags Flags;
};

// ProcessEvent: if the branch is waiting, stops waiting and resumes the behavior thread.
// src: PC_PDB_2019 0x141181880
void Unknown::CombatBehaviorWaitForEventBase_ProcessEvent(const CombatUnreachableTargetAddedEvent&)
{
    if (Flags.IsSet(2)) {
        Flags.Clear(2);
        CombatBehaviorController_pCurrentThread->Resume();
    }
}
}   // namespace ns_CombatBehaviorWaitForEventBase_ProcessEvent

// @f4 0x1411818c0
namespace ns_CombatNavmeshSearchT_QCurrentNode_CombatBehaviorMisc {
struct Object {
    uint8_t pad0[0x118];
    void* field;
};

void* CombatNavmeshSearchT_QCurrentNode_CombatBehaviorMisc(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatNavmeshSearchT_QCurrentNode_CombatBehaviorMisc

// @f4 0x1411818d0
namespace ns_CombatNavmeshSearchT_QCurrentNode_CombatBehaviorMisc_2 {
struct Object {
    uint8_t pad0[0x118];
    void* field;
};

void* CombatNavmeshSearchT_QCurrentNode_CombatBehaviorMisc_2(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatNavmeshSearchT_QCurrentNode_CombatBehaviorMisc_2

// @f4 0x1411818e0
namespace ns_CombatNavmeshSearchT_QCurrentNode_CombatBehaviorMisc_3 {
struct Object {
    uint8_t pad0[0x118];
    void* field;
};

void* CombatNavmeshSearchT_QCurrentNode_CombatBehaviorMisc_3(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatNavmeshSearchT_QCurrentNode_CombatBehaviorMisc_3

// @f4 0x1411818f0
namespace ns_CombatNavmeshSearchT_QCurrentNode_CombatBehaviorMisc_4 {
struct Object {
    uint8_t pad0[0x118];
    void* field;
};

void* CombatNavmeshSearchT_QCurrentNode_CombatBehaviorMisc_4(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatNavmeshSearchT_QCurrentNode_CombatBehaviorMisc_4

// @f4 0x141181900
namespace ns_CombatBehaviorWaitForEventBase_QFlag {
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
};
bool CombatBehaviorWaitForEventBase_QFlag(const Record* record, unsigned int mask)
{
    return (record->unk04 & mask) != 0;
}
}   // namespace ns_CombatBehaviorWaitForEventBase_QFlag

// @f4 0x141181910
namespace ns_CombatNavmeshSearchT_QGoalPolicy_CombatBehaviorMisc {
struct Object
{
    char pad[0x1d0];
    char member;        // 0x1d0
};

void* CombatNavmeshSearchT_QGoalPolicy_CombatBehaviorMisc(Object* object)
{
    return object ? &object->member : 0;
}
}   // namespace ns_CombatNavmeshSearchT_QGoalPolicy_CombatBehaviorMisc

// @f4 0x141181920
namespace ns_CombatNavmeshSearchT_QGoalPolicy_CombatBehaviorMisc_2 {
struct Obj {
    char m_pad[1];
};
Obj* CombatNavmeshSearchT_QGoalPolicy_CombatBehaviorMisc_2(Obj* self) { return self ? (Obj*)((char*)self + 0x1d0) : 0; }
}   // namespace ns_CombatNavmeshSearchT_QGoalPolicy_CombatBehaviorMisc_2

// @f4 0x141181930
namespace ns_CombatNavmeshSearchT_QGoalPolicy_CombatBehaviorMisc_3 {
struct Obj {
    char m_pad[1];
};
Obj* CombatNavmeshSearchT_QGoalPolicy_CombatBehaviorMisc_3(Obj* self) { return self ? (Obj*)((char*)self + 0x1d0) : 0; }
}   // namespace ns_CombatNavmeshSearchT_QGoalPolicy_CombatBehaviorMisc_3

// @f4 0x141181940
namespace ns_CombatNavmeshSearchT_QGoalPolicy_CombatBehaviorMisc_4 {
struct Obj {
    char m_pad[1];
};
Obj* CombatNavmeshSearchT_QGoalPolicy_CombatBehaviorMisc_4(Obj* self) { return self ? (Obj*)((char*)self + 0x1d0) : 0; }
}   // namespace ns_CombatNavmeshSearchT_QGoalPolicy_CombatBehaviorMisc_4

// @f4 0x141181950
namespace ns_CombatPathingRequestGeneric_QGoalPolicy_CombatBehaviorMisc {
struct Obj { char m_pad[1]; };
Obj* CombatPathingRequestGeneric_QGoalPolicy_CombatBehaviorMisc(Obj* self) { return (Obj*)((char*)self + 0x168); }
}   // namespace ns_CombatPathingRequestGeneric_QGoalPolicy_CombatBehaviorMisc

// @f4 0x141181960
namespace ns_CombatPathingRequestGeneric_QGoalPolicy_CombatBehaviorMisc_2 {
struct Obj { char m_pad[1]; };
Obj* CombatPathingRequestGeneric_QGoalPolicy_CombatBehaviorMisc_2(Obj* self) { return (Obj*)((char*)self + 0x168); }
}   // namespace ns_CombatPathingRequestGeneric_QGoalPolicy_CombatBehaviorMisc_2

// @f4 0x141181970
namespace ns_HandleDetail_AsKeyStorage_QKey_CombatBehaviorMisc {
// Copies the 32-bit value pointed to by src into the 32-bit value pointed to
// by dst and returns dst.
void* HandleDetail_AsKeyStorage_QKey_CombatBehaviorMisc(const void* src, void* dst)
{
    *static_cast<int*>(dst) = *static_cast<const int*>(src);
    return dst;
}
}   // namespace ns_HandleDetail_AsKeyStorage_QKey_CombatBehaviorMisc

// @f4 0x141181980
namespace ns_BSTScatterTableEntry_QKey_CombatBehaviorMisc {
// BSTScatterTableEntry_QKey_CombatBehaviorMisc: copies the 32-bit value the first pointer refers to into the
// one the second pointer refers to, and returns the destination pointer.
int *BSTScatterTableEntry_QKey_CombatBehaviorMisc(int *pSrc, int *pDst)
{
    *pDst = *pSrc;
    return pDst;
}
}   // namespace ns_BSTScatterTableEntry_QKey_CombatBehaviorMisc

// @f4 0x141181990
namespace ns_CombatNavmeshSearchT_QSearchPolicy_CombatBehaviorMisc {
struct Obj {
    char m_pad[1];
};
Obj* CombatNavmeshSearchT_QSearchPolicy_CombatBehaviorMisc(Obj* self) { return self ? (Obj*)((char*)self + 0x1e8) : 0; }
}   // namespace ns_CombatNavmeshSearchT_QSearchPolicy_CombatBehaviorMisc

// @f4 0x1411819a0
namespace ns_CombatNavmeshSearchT_QSearchPolicy_CombatBehaviorMisc_2 {
struct Obj {
    char m_pad[1];
};
Obj* CombatNavmeshSearchT_QSearchPolicy_CombatBehaviorMisc_2(Obj* self) { return self ? (Obj*)((char*)self + 0x1e8) : 0; }
}   // namespace ns_CombatNavmeshSearchT_QSearchPolicy_CombatBehaviorMisc_2

// @f4 0x1411819b0
namespace ns_CombatNavmeshSearchT_QSearchPolicy_CombatBehaviorMisc_3 {
struct Obj {
    char m_pad[1];
};
Obj* CombatNavmeshSearchT_QSearchPolicy_CombatBehaviorMisc_3(Obj* self) { return self ? (Obj*)((char*)self + 0x210) : 0; }
}   // namespace ns_CombatNavmeshSearchT_QSearchPolicy_CombatBehaviorMisc_3

// @f4 0x1411819c0
namespace ns_CombatNavmeshSearchT_QSearchPolicy_CombatBehaviorMisc_4 {
struct Obj {
    char m_pad[1];
};
Obj* CombatNavmeshSearchT_QSearchPolicy_CombatBehaviorMisc_4(Obj* self) { return self ? (Obj*)((char*)self + 0x210) : 0; }
}   // namespace ns_CombatNavmeshSearchT_QSearchPolicy_CombatBehaviorMisc_4

// @f4 0x1411819d0
namespace ns_CombatPathingRequestGeneric_QSearchPolicy_CombatBehaviorMisc {
struct Obj { char m_pad[1]; };
Obj* CombatPathingRequestGeneric_QSearchPolicy_CombatBehaviorMisc(Obj* self) { return (Obj*)((char*)self + 0x180); }
}   // namespace ns_CombatPathingRequestGeneric_QSearchPolicy_CombatBehaviorMisc

// @f4 0x1411819e0
namespace ns_CombatPathingRequestGeneric_QSearchPolicy_CombatBehaviorMisc_2 {
struct Obj { char m_pad[1]; };
Obj* CombatPathingRequestGeneric_QSearchPolicy_CombatBehaviorMisc_2(Obj* self) { return (Obj*)((char*)self + 0x1a8); }
}   // namespace ns_CombatPathingRequestGeneric_QSearchPolicy_CombatBehaviorMisc_2

// @f4 0x1411819f0
namespace ns_BSTHashMapBase_QSize_CombatBehaviorMisc {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTHashMapBase_QSize_CombatBehaviorMisc(Obj* self) { return self->m_a - self->m_b; }
}   // namespace ns_BSTHashMapBase_QSize_CombatBehaviorMisc

// @f4 0x141181a00
namespace ns_BSTScatterTableBase_QSizeImpl_CombatBehaviorMisc {
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_CombatBehaviorMisc(const Record* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_CombatBehaviorMisc

// @f4 0x141181a10
namespace ns_BSTScatterTableKernel_QTerminatorAddr_CombatBehaviorMisc {
extern char BSTScatterTableKernel_deadbeef_267;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_CombatBehaviorMisc() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_CombatBehaviorMisc() const
{
    return &BSTScatterTableKernel_deadbeef_267;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_CombatBehaviorMisc

// @f4 0x141181a20
namespace ns_CombatState_QUnreachableTarget {
// src: reasoned layout from this function: a 40-byte array element
struct IndexedEntry40 {
    uint8_t unk00[0x28];
};

// src: reasoned layout from this function: an array (its data first)
struct IndexedEntryArray {
    IndexedEntry40* data;   // 00
};

// src: the function's name is not known. Returns the address of the element at the index.
IndexedEntry40* CombatState_QUnreachableTarget(IndexedEntryArray* array, uint32_t index)
{
    return &array->data[index];
}
}   // namespace ns_CombatState_QUnreachableTarget

// @f4 0x141181a30
namespace ns_CombatState_QUnreachableTargetCount {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
};
int CombatState_QUnreachableTargetCount(const UnknownRecord* record)
{
    return record->unk10;
}
}   // namespace ns_CombatState_QUnreachableTargetCount

// @f4 0x141181a40
namespace ns_HandleDetail_AsKeyStorage_QValue_CombatBehaviorMisc {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* HandleDetail_AsKeyStorage_QValue_CombatBehaviorMisc(UnkObject* self) {
    return &self->unk04;
}
}   // namespace ns_HandleDetail_AsKeyStorage_QValue_CombatBehaviorMisc

// @f4 0x141181a50
namespace ns_BSTScatterTableEntry_QValue_CombatBehaviorMisc {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* BSTScatterTableEntry_QValue_CombatBehaviorMisc(UnkObject* self) {
    return &self->unk04;
}
}   // namespace ns_BSTScatterTableEntry_QValue_CombatBehaviorMisc

// @f4 0x141181a60
namespace ns_CombatPathRequest_Queue_CombatBehaviorMisc {
class NiRefObject
{
public: // members
    virtual void DeleteThis(uint32_t flags); // the scalar deleting destructor

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis(1);
    }

    volatile long refCount;
};

template <class T>
class NiPointer
{
public: // members
    NiPointer(const NiPointer& other) : object(other.object)
    {
        if (object)
            object->IncRefCount();
    }

    T* object;
};

struct QueuedObjectManager;

extern QueuedObjectManager* BSTSingletonSDMBase_pinstanceS_112;
bool CombatPathManager_QueuePath(QueuedObjectManager* manager, void* key, NiPointer<NiRefObject>& object);

// src: reasoned name (hands a reference-counted copy of the object to the global manager)
bool CombatPathRequest_Queue_CombatBehaviorMisc(const NiPointer<NiRefObject>& object, void* key)
{
    NiPointer<NiRefObject> copy(object);
    bool result = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, key, copy);
    if (copy.object)
        copy.object->DecRefCount();
    return result;
}
}   // namespace ns_CombatPathRequest_Queue_CombatBehaviorMisc

// @f4 0x141181ab0
namespace ns_CombatPathRequest_Queue_CombatBehaviorMisc_2 {
class NiRefObject
{
public: // members
    virtual void DeleteThis(uint32_t flags); // the scalar deleting destructor

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis(1);
    }

    volatile long refCount;
};

template <class T>
class NiPointer
{
public: // members
    NiPointer(const NiPointer& other) : object(other.object)
    {
        if (object)
            object->IncRefCount();
    }

    T* object;
};

struct QueuedObjectManager;

extern QueuedObjectManager* BSTSingletonSDMBase_pinstanceS_112;
bool CombatPathManager_QueuePath(QueuedObjectManager* manager, void* key, NiPointer<NiRefObject>& object);

// src: reasoned name (hands a reference-counted copy of the object to the global manager)
bool CombatPathRequest_Queue_CombatBehaviorMisc_2(const NiPointer<NiRefObject>& object, void* key)
{
    NiPointer<NiRefObject> copy(object);
    bool result = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, key, copy);
    if (copy.object)
        copy.object->DecRefCount();
    return result;
}
}   // namespace ns_CombatPathRequest_Queue_CombatBehaviorMisc_2

// @f4 0x141181b00
namespace ns_CombatPathT_QueueRequest_CombatBehaviorMisc {
class RefCallManager;

// src: reasoned name. A counted object (BSIntrusiveRefCounted-style count at +8, deleted through its virtual
// destructor at zero).
class CountedCallArgument {
public:
    virtual ~CountedCallArgument();

    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }

    long refCount;  // 08
};

// src: reasoned name. An owner holding a counted reference at +0xd0.
struct CountedArgumentOwnerd0 {
    char unk00[0xd0];                // 00
    CountedCallArgument* argument;  // d0
};

extern RefCallManager* BSTSingletonSDMBase_pinstanceS_112;  // the manager the call goes to

bool CombatPathManager_QueuePath(RefCallManager* manager, void* owner, CountedCallArgument** argument);  // the call

// src: reasoned name (one instance of a template). Passes the owner and a counted copy of its reference at
// +0xd0 to 0x1411de900 on the manager, then drops the copy; returns the call's answer.
bool CombatPathT_QueueRequest_CombatBehaviorMisc(CountedArgumentOwnerd0* owner)
{
    CountedCallArgument* argument = owner->argument;
    if (argument) {
        _InterlockedIncrement(&argument->refCount);
    }
    bool result = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, owner, &argument);
    CountedCallArgument* held = argument;
    if (held) {
        held->DecRef();
    }
    return result;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatBehaviorMisc

// @f4 0x141181b60
namespace ns_CombatPathT_QueueRequest_CombatBehaviorMisc_2 {
class RefCallManager;

// src: reasoned name. A counted object (BSIntrusiveRefCounted-style count at +8, deleted through its virtual
// destructor at zero).
class CountedCallArgument {
public:
    virtual ~CountedCallArgument();

    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }

    long refCount;  // 08
};

// src: reasoned name. An owner holding a counted reference at +0xd0.
struct CountedArgumentOwnerd0 {
    char unk00[0xd0];                // 00
    CountedCallArgument* argument;  // d0
};

extern RefCallManager* BSTSingletonSDMBase_pinstanceS_112;  // the manager the call goes to

bool CombatPathManager_QueuePath(RefCallManager* manager, void* owner, CountedCallArgument** argument);  // the call

// src: reasoned name (one instance of a template). Passes the owner and a counted copy of its reference at
// +0xd0 to 0x1411de900 on the manager, then drops the copy; returns the call's answer.
bool CombatPathT_QueueRequest_CombatBehaviorMisc_2(CountedArgumentOwnerd0* owner)
{
    CountedCallArgument* argument = owner->argument;
    if (argument) {
        _InterlockedIncrement(&argument->refCount);
    }
    bool result = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, owner, &argument);
    CountedCallArgument* held = argument;
    if (held) {
        held->DecRef();
    }
    return result;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatBehaviorMisc_2

// @f4 0x141181bc0
namespace ns_CombatPathT_QueueRequest_CombatBehaviorMisc_3 {
// Reference-counted path request object.
class CombatPathRequest
{
public: // members
    virtual ~CombatPathRequest();

    long refCount;
};

// Intrusive smart pointer to a path request.
class CombatPathRequestPtr
{
public: // members
    explicit CombatPathRequestPtr(CombatPathRequest* object) : ptr(object)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
    }
    ~CombatPathRequestPtr()
    {
        CombatPathRequest* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }

    CombatPathRequest* ptr;
};

struct CombatPath {
    const void* const* vtable;
    uint8_t unknown08[0x90];
    CombatPathRequest* request;
};

extern void* BSTSingletonSDMBase_pinstanceS_112;

bool CombatPathManager_QueuePath(void* manager, CombatPath* path, CombatPathRequestPtr* request) throw();

// src: reasoned name (hands the path and its current request to the global pathing manager)
bool CombatPathT_QueueRequest_CombatBehaviorMisc_3(CombatPath* path)
{
    CombatPathRequestPtr request(path->request);
    return CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, path, &request);
}
}   // namespace ns_CombatPathT_QueueRequest_CombatBehaviorMisc_3

// @f4 0x141181c20
namespace ns_CombatPathT_QueueRequest_CombatBehaviorMisc_4 {
// Reference-counted path request object.
class CombatPathRequest
{
public: // members
    virtual ~CombatPathRequest();

    long refCount;
};

// Intrusive smart pointer to a path request.
class CombatPathRequestPtr
{
public: // members
    explicit CombatPathRequestPtr(CombatPathRequest* object) : ptr(object)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
    }
    ~CombatPathRequestPtr()
    {
        CombatPathRequest* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }

    CombatPathRequest* ptr;
};

struct CombatPath {
    const void* const* vtable;
    uint8_t unknown08[0x90];
    CombatPathRequest* request;
};

extern void* BSTSingletonSDMBase_pinstanceS_112;

bool CombatPathManager_QueuePath(void* manager, CombatPath* path, CombatPathRequestPtr* request) throw();

// src: reasoned name (hands the path and its current request to the global pathing manager)
bool CombatPathT_QueueRequest_CombatBehaviorMisc_4(CombatPath* path)
{
    CombatPathRequestPtr request(path->request);
    return CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, path, &request);
}
}   // namespace ns_CombatPathT_QueueRequest_CombatBehaviorMisc_4

// @f4 0x141181c80
namespace ns_CombatPathT_QueueRequest_CombatBehaviorMisc_5 {
class PathData
{
public:
    virtual ~PathData();

    long refCount;
};

struct PathDataPointer
{
    PathData* object;

    PathDataPointer(PathData* value) : object(value)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
    }
    void Release()
    {
        PathData* current = object;
        if (current && _InterlockedDecrement(&current->refCount) == 0)
            delete current;
    }
};

class CombatPath;

class CombatPathManager
{
public:
    bool CombatPathManager_QueuePath(CombatPath* path, const PathDataPointer& request);
};

extern CombatPathManager* BSTSingletonSDMBase_pinstanceS_112;

class CombatPath
{
public:
    const void* const* vtable;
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
    PathData* data;

    bool CombatPathT_QueueRequest_CombatBehaviorMisc_5();
};

// Passes a counted reference to the path data at +0x78 to the path manager.
bool CombatPath::CombatPathT_QueueRequest_CombatBehaviorMisc_5()
{
    PathDataPointer current(data);
    bool result = BSTSingletonSDMBase_pinstanceS_112->CombatPathManager_QueuePath(this, current);
    current.Release();
    return result;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatBehaviorMisc_5

// @f4 0x141181ce0
namespace ns_CombatPathT_QueueRequest_CombatBehaviorMisc_6 {
class RefCallManager;

// src: reasoned name. A counted object (BSIntrusiveRefCounted-style count at +8, deleted through its virtual
// destructor at zero).
class CountedCallArgument {
public:
    virtual ~CountedCallArgument();

    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }

    long refCount;  // 08
};

// src: reasoned name. An owner holding a counted reference at +0x78.
struct CountedArgumentOwner78 {
    char unk00[0x78];                // 00
    CountedCallArgument* argument;  // 78
};

extern RefCallManager* BSTSingletonSDMBase_pinstanceS_112;  // the manager the call goes to

bool CombatPathManager_QueuePath(RefCallManager* manager, void* owner, CountedCallArgument** argument);  // the call

// src: reasoned name (one instance of a template). Passes the owner and a counted copy of its reference at
// +0x78 to 0x1411de900 on the manager, then drops the copy; returns the call's answer.
bool CombatPathT_QueueRequest_CombatBehaviorMisc_6(CountedArgumentOwner78* owner)
{
    CountedCallArgument* argument = owner->argument;
    if (argument) {
        _InterlockedIncrement(&argument->refCount);
    }
    bool result = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, owner, &argument);
    CountedCallArgument* held = argument;
    if (held) {
        held->DecRef();
    }
    return result;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatBehaviorMisc_6

// @f4 0x141181d40
namespace ns_CombatPathT_QueueRequest_CombatBehaviorMisc_7 {
// A reference-counted object; slot 0 deletes it.  src: reasoned name
struct RefCounted {
    virtual void DeleteThis(uint32_t freeMemory);
    volatile long refCount;   // +0x08

    inline void IncRef() { _InterlockedIncrement(&refCount); }

    inline void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis(1);
    }
};

// The combat path that owns a counted destination record.  src: RTTI
// (?$CombatPathT@... virtual function slot 26)
struct CombatPath {
    char pad00[0x40];         // +0x00
    RefCounted* destination;  // +0x40
};

extern "C" void* BSTSingletonSDMBase_pinstanceS_112;
extern "C" bool CombatPathManager_QueuePath(void* manager, CombatPath* self, RefCounted** destination);

// Finds a valid destination and stores it in the path.  src: reasoned name
bool FindDestination(CombatPath* self)
{
    RefCounted* destination = self->destination;
    if (destination != NULL)
        destination->IncRef();

    bool found = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, self, &destination);

    if (destination != NULL)
        destination->DecRef();

    return found;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatBehaviorMisc_7

// @f4 0x141181da0
namespace ns_CombatPathT_QueueRequest_CombatBehaviorMisc_8 {
class RefCallManager;

// src: reasoned name. A counted object (BSIntrusiveRefCounted-style count at +8, deleted through its virtual
// destructor at zero).
class CountedCallArgument {
public:
    virtual ~CountedCallArgument();

    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }

    long refCount;  // 08
};

// src: reasoned name. An owner holding a counted reference at +0x40.
struct CountedArgumentOwner40 {
    char unk00[0x40];                // 00
    CountedCallArgument* argument;  // 40
};

extern RefCallManager* BSTSingletonSDMBase_pinstanceS_112;  // the manager the call goes to

bool CombatPathManager_QueuePath(RefCallManager* manager, void* owner, CountedCallArgument** argument);  // the call

// src: reasoned name (one instance of a template). Passes the owner and a counted copy of its reference at
// +0x40 to 0x1411de900 on the manager, then drops the copy; returns the call's answer.
bool CombatPathT_QueueRequest_CombatBehaviorMisc_7(CountedArgumentOwner40* owner)
{
    CountedCallArgument* argument = owner->argument;
    if (argument) {
        _InterlockedIncrement(&argument->refCount);
    }
    bool result = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, owner, &argument);
    CountedCallArgument* held = argument;
    if (held) {
        held->DecRef();
    }
    return result;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatBehaviorMisc_8

// @f4 0x141181e00
namespace ns_BSTScatterTableBase_Rehash_CombatBehaviorMisc {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_CombatBehaviorMisc
{
    unsigned int key;
    unsigned int pad04;
    Entry_BSTScatterTableBase_Rehash_CombatBehaviorMisc* next;
};

struct Table_BSTScatterTableBase_Rehash_CombatBehaviorMisc
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_CombatBehaviorMisc* entries;
};

void BSTScatterTableKernel_SetAt_CombatBehaviorMisc_2(Table_BSTScatterTableBase_Rehash_CombatBehaviorMisc* table, Entry_BSTScatterTableBase_Rehash_CombatBehaviorMisc* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_CombatBehaviorMisc* source);

void BSTScatterTableBase_Rehash_CombatBehaviorMisc(Table_BSTScatterTableBase_Rehash_CombatBehaviorMisc* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_CombatBehaviorMisc* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_CombatBehaviorMisc* entries = (Entry_BSTScatterTableBase_Rehash_CombatBehaviorMisc*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_CombatBehaviorMisc), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_CombatBehaviorMisc* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_CombatBehaviorMisc_2(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_CombatBehaviorMisc

// @f4 0x141181f50
namespace ns_CombatState_RemoveUnreachableTarget {
// A 40-byte array element.
struct ArrayEntry40
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
};

// A BSTArray of 40-byte elements: the heap block, then the count.
struct ArrayEntry40Array
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	void CombatState_RemoveUnreachableTarget(uint32_t a_index);
};

// Removes the element at a_index, moving the ones after it down.
void ArrayEntry40Array::CombatState_RemoveUnreachableTarget(uint32_t a_index)
{
	if (base.size == 1) {
		if (allocator.data)
			base.size = 0;
	} else {
		base.MoveItems(allocator.data, a_index, a_index + 1, base.size - a_index - 1, sizeof(ArrayEntry40));
		--base.size;
	}
}
}   // namespace ns_CombatState_RemoveUnreachableTarget

// @f4 0x141181fa0
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorMisc {
struct FrameValueStack {
    uint8_t* data;          // 00
    uint8_t unk08[0x118];
    uint32_t frame;         // 120
};

class FrameValueArgument;
void CombatFlagsT_int_SaveGame(void* value, FrameValueArgument* argument);   // works on the frame's value at +4

// src: the function's name is not known. Passes the current frame's +4 value and the third argument to CombatFlagsT_int_SaveGame.
void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorMisc(void* owner, FrameValueStack* stack, FrameValueArgument* argument)
{
    CombatFlagsT_int_SaveGame(stack->data + (static_cast<uint64_t>(stack->frame) + 4), argument);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorMisc

// @f4 0x141181fc0
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorMisc_2 {
// Table that holds a base pointer and a 32-bit element index at 0x120.
struct LookupSource
{
    void* unk000;   // 0x000
    void* unk008;   // 0x008
    void* unk010;   // 0x010
    void* unk018;   // 0x018
    void* unk020;   // 0x020
    void* unk028;   // 0x028
    void* unk030;   // 0x030
    void* unk038;   // 0x038
    void* unk040;   // 0x040
    void* unk048;   // 0x048
    void* unk050;   // 0x050
    void* unk058;   // 0x058
    void* unk060;   // 0x060
    void* unk068;   // 0x068
    void* unk070;   // 0x070
    void* unk078;   // 0x078
    void* unk080;   // 0x080
    void* unk088;   // 0x088
    void* unk090;   // 0x090
    void* unk098;   // 0x098
    void* unk0a0;   // 0x0a0
    void* unk0a8;   // 0x0a8
    void* unk0b0;   // 0x0b0
    void* unk0b8;   // 0x0b8
    void* unk0c0;   // 0x0c0
    void* unk0c8;   // 0x0c8
    void* unk0d0;   // 0x0d0
    void* unk0d8;   // 0x0d8
    void* unk0e0;   // 0x0e0
    void* unk0e8;   // 0x0e8
    void* unk0f0;   // 0x0f0
    void* unk0f8;   // 0x0f8
    void* unk100;   // 0x100
    void* unk108;   // 0x108
    void* unk110;   // 0x110
    void* unk118;   // 0x118
    uint32_t unk120;   // 0x120
};

// Consumes one element of the table together with the caller's argument.
void CombatBehaviorCheckUnreachableTarget_SaveGame(void* element, void* arg);

// Resolves the source's element and forwards it.
void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorMisc_2(void* unused, LookupSource* source, void* arg)
{
    CombatBehaviorCheckUnreachableTarget_SaveGame(static_cast<char*>(source->unk000) + source->unk120, arg);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorMisc_2

// @f4 0x141181fe0
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorMisc_3 {
void CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(void* apA, void* apB);

void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorMisc_3(void* apUnused, char* apThis, void* apArg)
{
	CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(apArg, *reinterpret_cast<void**>(*reinterpret_cast<char**>(apThis) + *reinterpret_cast<unsigned int*>(apThis + 0x120)));
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorMisc_3

// @f4 0x141182000
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorMisc_4 {
void CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(void* apA, void* apB);

void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorMisc_4(void* apUnused, char* apThis, void* apArg)
{
	CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(apArg, *reinterpret_cast<void**>(*reinterpret_cast<char**>(apThis) + *reinterpret_cast<unsigned int*>(apThis + 0x120)));
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorMisc_4

// @f4 0x141182020
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorMisc_5 {
struct ValueBlock
{
	char* m_data;          // 00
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
	void* unk0A0;
	void* unk0A8;
	void* unk0B0;
	void* unk0B8;
	void* unk0C0;
	void* unk0C8;
	void* unk0D0;
	void* unk0D8;
	void* unk0E0;
	void* unk0E8;
	void* unk0F0;
	void* unk0F8;
	void* unk100;
	void* unk108;
	void* unk110;
	void* unk118;
	unsigned int m_offset; // 120: byte offset of the value inside m_data
};

void* CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(void* a_target, void* a_value);

struct ValueHandler
{
	void* CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorMisc_5(ValueBlock* a_block, void* a_target);
};

void* ValueHandler::CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorMisc_5(ValueBlock* a_block, void* a_target)
{
	return CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(a_target, *reinterpret_cast<void**>(a_block->m_data + a_block->m_offset));
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorMisc_5

// @f4 0x141182040
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorMisc_6 {
struct SavedObject;
struct SaveBuffer;
struct RecordSerializer;

struct SavedObjectPair {
    SavedObject* first;
    SavedObject* second;
};

struct ObjectRecordBuffer {
    const uint8_t* data;
    uint32_t capacity;
    uint32_t used;
    std::aligned_storage<0x110, 8>::type writerState;
    uint32_t recordOffset;
};

void CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(SaveBuffer* buffer, const SavedObject* object);

void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorMisc_6(RecordSerializer*, const ObjectRecordBuffer* records, SaveBuffer* buffer)
{
    const auto* pair = reinterpret_cast<const SavedObjectPair*>(records->data + records->recordOffset);
    CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(buffer, pair->first);
    CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(buffer, pair->second);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorMisc_6

// @f4 0x141182090
namespace ns_CombatPathRequest_SaveGame_CombatBehaviorMisc {
struct RefCounted {
    virtual void* DeleteThis(uint32_t flags);
    long refCount;
};

struct Handler;

struct HandlerVtable {
    void* slots[12];
    void (*invoke)(Handler* handler, RefCounted** reference);
};

struct Handler {
    const HandlerVtable* vtable;
    uint8_t pad[8];
};

struct Holder {
    RefCounted* reference;
};

void PathingStreamSaveGame_ctor(Handler* handler);
void PathingStreamSaveGame_dtor(Handler* handler);

// Builds a handler and invokes it with a counted reference to the holder's object.
void CombatPathRequest_SaveGame_CombatBehaviorMisc(Holder* holder)
{
    Handler handler;
    PathingStreamSaveGame_ctor(&handler);
    RefCounted* reference = holder->reference;
    if (reference)
        _InterlockedIncrement(&reference->refCount);
    handler.vtable->invoke(&handler, &reference);
    RefCounted* object = reference;
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis(1);
    }
    PathingStreamSaveGame_dtor(&handler);
}
}   // namespace ns_CombatPathRequest_SaveGame_CombatBehaviorMisc

// @f4 0x1411820f0
namespace ns_CombatPathRequest_SaveGame_CombatBehaviorMisc_2 {
struct RefCounted {
    virtual void* DeleteThis(uint32_t flags);
    long refCount;
};

struct Handler;

struct HandlerVtable {
    void* slots[12];
    void (*invoke)(Handler* handler, RefCounted** reference);
};

struct Handler {
    const HandlerVtable* vtable;
    uint8_t pad[8];
};

struct Holder {
    RefCounted* reference;
};

void PathingStreamSaveGame_ctor(Handler* handler);
void PathingStreamSaveGame_dtor(Handler* handler);

// Builds a handler and invokes it with a counted reference to the holder's object.
void CombatPathRequest_SaveGame_CombatBehaviorMisc_2(Holder* holder)
{
    Handler handler;
    PathingStreamSaveGame_ctor(&handler);
    RefCounted* reference = holder->reference;
    if (reference)
        _InterlockedIncrement(&reference->refCount);
    handler.vtable->invoke(&handler, &reference);
    RefCounted* object = reference;
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis(1);
    }
    PathingStreamSaveGame_dtor(&handler);
}
}   // namespace ns_CombatPathRequest_SaveGame_CombatBehaviorMisc_2

// @f4 0x141182150
namespace ns_CombatPathRequestGeneric_SaveGame_CombatBehaviorMisc {
// Reference-counted object: vtable at +0x00, reference count at +0x08.
struct RefCounted {
    void** vtable;
    long referenceCount;
};

// Holder of one counted reference, copied in and released at scope end.
struct ReferenceHolder {
    RefCounted* object;
};

// Local scope object built from the key argument.
struct ScopeObject {
    void** vtable;
    uint8_t unk_08[0x8];
};

void PathingStreamSaveGame_ctor(ScopeObject* scope, void* key);
void PathingStreamSaveGame_dtor(ScopeObject* scope);
void CombatPathingGoalPolicyFindValidLocation_SaveGame(void* member, void* key);
int CombatPathingSearchPolicyStandard_SaveGame(void* member, void* key);

struct Owner {
    ReferenceHolder holder;      // +0x00
    uint8_t unk_08[0x18];        // +0x08
    uint8_t unk_20[0x10];        // +0x20
};

// Generic per-owner step: copies the held reference, calls the scope object's slot 12, then forwards.
int CombatPathRequestGeneric_SaveGame_CombatBehaviorMisc(Owner* owner, void* key)
{
    {
        ScopeObject scope;
        PathingStreamSaveGame_ctor(&scope, key);

        ReferenceHolder copy;
        copy.object = owner->holder.object;
        if (copy.object != 0) {
            _InterlockedIncrement(&copy.object->referenceCount);
        }

        reinterpret_cast<void (*)(ScopeObject*, ReferenceHolder*)>(scope.vtable[12])(&scope, &copy);

        RefCounted* held = copy.object;
        if (held != 0) {
            if (_InterlockedDecrement(&held->referenceCount) == 0) {
                reinterpret_cast<void (*)(RefCounted*, int)>(held->vtable[0])(held, 1);
            }
        }

        PathingStreamSaveGame_dtor(&scope);
    }
    CombatPathingGoalPolicyFindValidLocation_SaveGame(&owner->unk_08, key);
    return CombatPathingSearchPolicyStandard_SaveGame(&owner->unk_20, key);
}
}   // namespace ns_CombatPathRequestGeneric_SaveGame_CombatBehaviorMisc

// @f4 0x141182270
namespace ns_CombatPathT_SaveGame_CombatBehaviorMisc {
struct HandlerObject;

struct HandlerTable {
    void* slots[13];
    void (*slot_68)(HandlerObject* handler, void* argument);
};

struct HandlerObject {
    HandlerTable* table;
    void* field_08;
};

struct Counted {
    long refCount;
};

struct Object {
    uint8_t field_00[0xb8];
    int field_b8;
    uint8_t field_bc[0x14];
    uint8_t field_d0[8];
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void* BSTSingletonSDMBase_pinstanceS_112;

extern void CombatSharedPathT_CombatCoveredPath_SaveGame(Object* object, void* argument);
extern void CombatPathRequestGeneric_SaveGame_CombatBehaviorMisc(void* member, void* argument);
extern void PathingStreamSaveGame_ctor(HandlerObject* handler, void* argument);
extern void PathingStreamSaveGame_dtor(HandlerObject* handler);
extern void CombatPathManager_GetPath_CombatPath(void* context, Object* object, Counted** result);
extern void MemoryManager_Deallocate(void* heap, void* memory, int flags);
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void BSPathingSolution_dtor(Counted* counted);

// Runs a handler against the object, then releases the shared result.
void CombatPathT_SaveGame_CombatBehaviorMisc(Object* object, void* argument)
{
    CombatSharedPathT_CombatCoveredPath_SaveGame(object, argument);
    CombatPathRequestGeneric_SaveGame_CombatBehaviorMisc(object->field_d0, argument);
    if (object->field_b8 == 8) {
        HandlerObject handler;
        PathingStreamSaveGame_ctor(&handler, argument);
        Counted* counted = 0;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, object, &counted);
        handler.table->slot_68(&handler, &counted);
        Counted* result = counted;
        if (result != 0) {
            if (_InterlockedDecrement(&result->refCount) == 0) {
                BSPathingSolution_dtor(result);
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, result, 0);
            }
        }
        PathingStreamSaveGame_dtor(&handler);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatBehaviorMisc

// @f4 0x1411826a0
namespace ns_CombatPathT_SaveGame_CombatBehaviorMisc_6 {
class BGSSaveFormBuffer;
class CombatCoveredPath;
class CombatPathDestinationLocation;
class CombatPathingGoalPolicyReturnToCombatArea;
class CombatPathingSearchPolicyStandard;
class CombatPathManager;
class MemoryManager;

template <class Goal, class Search>
class CombatPathRequestGeneric;

template <class Base, class Request, class Destination>
class CombatPathT {
public:
    void Save(BGSSaveFormBuffer* buffer);
};

typedef CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>
    ReturnToCombatAreaRequest;
typedef CombatPathT<CombatCoveredPath, ReturnToCombatAreaRequest, CombatPathDestinationLocation>
    ReturnToCombatAreaPath;

struct SerializedPath {
    volatile long referenceCount;
};

struct PathingStreamSaveGame {
    typedef void (*WritePath)(PathingStreamSaveGame*, SerializedPath**);

    const WritePath* dispatch;
    BGSSaveFormBuffer* buffer;
};

extern CombatPathManager* BSTSingletonSDMBase_pinstanceS_112;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void CombatCoveredPath_SaveGame(ReturnToCombatAreaPath* path, BGSSaveFormBuffer* buffer);
void CombatPathRequestGeneric_SaveGame_CombatBehaviorMisc_2(ReturnToCombatAreaRequest* request, BGSSaveFormBuffer* buffer);
void CombatPathDestinationLocation_SaveGame(CombatPathDestinationLocation* destination, BGSSaveFormBuffer* buffer);
void PathingStreamSaveGame_ctor(PathingStreamSaveGame* stream, BGSSaveFormBuffer* buffer);
void PathingStreamSaveGame_dtor(PathingStreamSaveGame* stream);
void CombatPathManager_GetPath_CombatPath(CombatPathManager* manager, ReturnToCombatAreaPath* path, SerializedPath** result);
void BSPathingSolution_dtor(SerializedPath* path);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: RTTI (owning path specialization) and the PathingStreamSaveGame writer.
template <>
void ReturnToCombatAreaPath::Save(BGSSaveFormBuffer* buffer)
{
    unsigned char* path = reinterpret_cast<unsigned char*>(this);
    CombatCoveredPath_SaveGame(this, buffer);
    CombatPathRequestGeneric_SaveGame_CombatBehaviorMisc_2(reinterpret_cast<ReturnToCombatAreaRequest*>(path + 0x78), buffer);
    CombatPathDestinationLocation_SaveGame(reinterpret_cast<CombatPathDestinationLocation*>(path + 0xd8), buffer);

    const uint32_t condition = *reinterpret_cast<const uint32_t*>(path + 0x40);
    if (condition == 8) {
        PathingStreamSaveGame stream;
        PathingStreamSaveGame_ctor(&stream, buffer);

        SerializedPath* serialized = nullptr;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, this, &serialized);
        stream.dispatch[13](&stream, &serialized);

        SerializedPath* retained = serialized;
        if (retained && _InterlockedDecrement(&retained->referenceCount) == 0) {
            BSPathingSolution_dtor(retained);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, retained, false);
        }

        PathingStreamSaveGame_dtor(&stream);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatBehaviorMisc_6

// @f4 0x141182770
namespace ns_CombatPathT_SaveGame_CombatBehaviorMisc_7 {
// Owner object: the state word at +0x14 selects the lookup path.
struct Owner {
    uint64_t field_00;
    uint64_t field_08;
    uint32_t field_10;
    int32_t state;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
};

// Counted object: the count word is the first field.
struct CountedObject {
    uint32_t refCount;
};

// Lookup helper held on the stack. Its table has the resolve method at slot 13.
struct LookupTable {
    void* slot_00;
    void* slot_08;
    void* slot_10;
    void* slot_18;
    void* slot_20;
    void* slot_28;
    void* slot_30;
    void* slot_38;
    void* slot_40;
    void* slot_48;
    void* slot_50;
    void* slot_58;
    void* slot_60;
    void (*resolve)(struct Lookup* lookup, CountedObject** result);
};

struct Lookup {
    LookupTable* table;
    uint64_t field_08;
};

extern void* BSTSingletonSDMBase_pinstanceS_112;
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void CombatPath_SaveGame(Owner* owner);
void CombatPathRequestGeneric_SaveGame_CombatBehaviorMisc(void* field, void* argument);
void PathingStreamSaveGame_ctor(Lookup* lookup, void* argument);
void PathingStreamSaveGame_dtor(Lookup* lookup);
void CombatPathManager_GetPath_CombatPath(void* manager, Owner* owner, CountedObject** result);
void BSPathingSolution_dtor(CountedObject* object);
void MemoryManager_UpdateInitState(void* heap, void* guard);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

void CombatPathT_SaveGame_CombatBehaviorMisc_3(Owner* owner, void* argument)
{
    CombatPath_SaveGame(owner);
    CombatPathRequestGeneric_SaveGame_CombatBehaviorMisc(&owner->field_40, argument);
    if (owner->state == 8) {
        Lookup lookup;
        PathingStreamSaveGame_ctor(&lookup, argument);
        CountedObject* result = nullptr;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, owner, &result);
        lookup.table->resolve(&lookup, &result);
        CountedObject* object = result;
        if (object) {
            if (_InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0) {
                BSPathingSolution_dtor(object);
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
            }
        }
        PathingStreamSaveGame_dtor(&lookup);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatBehaviorMisc_7

// @f4 0x141182840
namespace ns_CombatPathT_SaveGame_CombatBehaviorMisc_8 {
class BGSSaveGameBuffer;     // src: PDB 1.10.155
class BSPathingSolution;     // src: PDB 1.10.155

// Path state of a combat path; 0x40 bytes.  src: PDB 1.10.155
struct CombatPath {
    void* vtable;                   // NiRefObject header
    unsigned char pad08[0x0C];
    int eState;                     // 0x14
    unsigned char pad18[0x28];
};

// CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea,
// CombatPathingSearchPolicyStandard> subobject; 0x60 bytes at offset 0x40.  src: PDB 1.10.155
struct CombatPathRequest {
    unsigned char pad0[0x60];
};

// Subobject at offset 0xA0.  src: PDB 1.10.155
struct CombatPathDestinationLocation {
    unsigned char pad0[0x18];
};

// CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea,
// CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>.  src: RTTI
class CombatPathT {
public:
    CombatPath base;                            // +0x00, CombatPath base class
    CombatPathRequest request;                  // +0x40
    CombatPathDestinationLocation destination;  // +0xA0
};

// Save stream over a BGSSaveGameBuffer; 0x10 bytes, PathingStream vtable pointer first.  src: PDB 1.10.155
struct PathingStreamSaveGame {
    void* pVtbl;
    unsigned char pad8[0x08];
};

// Intrusive-ref-count smart pointer holding a BSPathingSolution.  src: PDB 1.10.155
struct BSPathingSolutionPtr;

// Slot 13 of the PathingStream vtable writes a pathing solution into the stream.  src: reasoned
typedef void (*DoWritePathingSolution_t)(PathingStreamSaveGame* self, BSPathingSolution** appSolution);
struct PathingStreamVTable {
    void* slot[13];
    DoWritePathingSolution_t DoWritePathingSolution;
};

// Intrusive-ref-count smart pointer holding a BSPathingSolution.  src: PDB 1.10.155
struct BSPathingSolutionPtr {
    BSPathingSolution* pPtr;
};

extern void* BSTSingletonSDMBase_pinstanceS_112;                // CombatPathManager singleton instance pointer
extern unsigned char MemoryManager_Instance_cbuffer[];      // MemoryManager instance buffer
extern unsigned int MemoryManager_Instance_uiinitFence;         // MemoryManager initialization state

void CombatPath_SaveGame(CombatPath* self, BGSSaveGameBuffer* apSaveGameBuffer);                        // CombatPath::SaveGame
void CombatPathRequestGeneric_SaveGame_CombatBehaviorMisc_2(CombatPathRequest* self, BGSSaveGameBuffer* apSaveGameBuffer);                 // request base SaveGame
void CombatPathDestinationLocation_SaveGame(CombatPathDestinationLocation* self, BGSSaveGameBuffer* apSaveGameBuffer);     // destination SaveGame
void PathingStreamSaveGame_ctor(PathingStreamSaveGame* pStream, BGSSaveGameBuffer* apSaveGameBuffer);          // PathingStreamSaveGame ctor
void PathingStreamSaveGame_dtor(PathingStreamSaveGame* pStream);                                               // PathingStreamSaveGame dtor
void CombatPathManager_GetPath_CombatPath(void* apManager, CombatPathT* apPath, BSPathingSolutionPtr* appSolution);      // CombatPathManager::GetPath
void BSPathingSolution_dtor(BSPathingSolution* apSolution);                                                // BSPathingSolution::~BSPathingSolution
void MemoryManager_UpdateInitState(unsigned char* apMemoryManager, unsigned int* apInitFence);                    // MemoryManager::UpdateInitState
void MemoryManager_Deallocate(unsigned char* apMemoryManager, void* apMemory, bool abFree);                  // MemoryManager::Deallocate

// Saves the path and, when it is still seeking its destination, also writes the live solution.
void CombatPathT_SaveGame_CombatBehaviorMisc_4(CombatPathT* self, BGSSaveGameBuffer* apSaveGameBuffer)
{
    CombatPath_SaveGame(&self->base, apSaveGameBuffer);
    CombatPathRequestGeneric_SaveGame_CombatBehaviorMisc_2(&self->request, apSaveGameBuffer);
    CombatPathDestinationLocation_SaveGame(&self->destination, apSaveGameBuffer);

    if (self->base.eState == 8)
    {
        PathingStreamSaveGame stream;
        PathingStreamSaveGame_ctor(&stream, apSaveGameBuffer);

        BSPathingSolutionPtr spSolution;
        spSolution.pPtr = nullptr;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, self, &spSolution);

        ((PathingStreamVTable*)stream.pVtbl)->DoWritePathingSolution(&stream, &spSolution.pPtr);

        BSPathingSolution* pPtr = spSolution.pPtr;
        if (pPtr != nullptr && _InterlockedDecrement((long*)pPtr) == 0)
        {
            BSPathingSolution_dtor(pPtr);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pPtr, false);
        }

        PathingStreamSaveGame_dtor(&stream);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatBehaviorMisc_8

// @f4 0x141182910
namespace ns_CombatPathingRequestGeneric_SaveGame_CombatBehaviorMisc {
struct Object
{
    void* unk00;
};

void CombatPathingRequest_SaveGame(Object* self);
void CombatPathingGoalPolicyFindValidLocation_SaveGame(void* self, void* arg);
void CombatPathingSearchPolicyStandard_SaveGame(void* self, void* arg);

void CombatPathingRequestGeneric_SaveGame_CombatBehaviorMisc(Object* self, void* arg)
{
    CombatPathingRequest_SaveGame(self);
    CombatPathingGoalPolicyFindValidLocation_SaveGame((char*)self + 0x168, arg);
    CombatPathingSearchPolicyStandard_SaveGame((char*)self + 0x180, arg);
}
}   // namespace ns_CombatPathingRequestGeneric_SaveGame_CombatBehaviorMisc

// @f4 0x141182950
namespace ns_CombatPathingRequestGeneric_SaveGame_CombatBehaviorMisc_2 {
struct Object;

struct Member168_Object
{
	char data[0x40];
};

struct Member1a8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x168];
	Member168_Object k168;
	Member1a8_Object k1a8;
};

void CombatPathingRequest_SaveGame();
void CombatPathingGoalPolicyReturnToCombatArea_SaveGame(void*, unsigned __int64);
void CombatPathingSearchPolicyStandard_SaveGame(void*, unsigned __int64);

void CombatPathingRequestGeneric_SaveGame_CombatBehaviorMisc_2(Object* apThis, unsigned __int64 auiArg1)
{
	CombatPathingRequest_SaveGame();
	CombatPathingGoalPolicyReturnToCombatArea_SaveGame(&apThis->k168, auiArg1);
	CombatPathingSearchPolicyStandard_SaveGame(&apThis->k1a8, auiArg1);
}
}   // namespace ns_CombatPathingRequestGeneric_SaveGame_CombatBehaviorMisc_2

// @f4 0x141182990
namespace ns_CombatNavmeshSearchT_Search_CombatBehaviorMisc {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

struct BSFastNavmeshTriHandle {
    void* pNavmesh;
    uint16_t usTriangle;
    bool operator==(const BSFastNavmeshTriHandle& rhs) const {
        return pNavmesh == rhs.pNavmesh && usTriangle == rhs.usTriangle;
    }
};
struct BSFastNavmeshTriLocation {
    void* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

struct BSFastNavmeshEdgeHandle {
    uint64_t unk00;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class Node, class Edge>
class AStarNode {
public:
    uint8_t unk00[8];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach_lambda_40b3a849(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_lambda_40b3a849(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach_lambda_40b3a849(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

class CombatPathBuilder {
public:
    virtual ~CombatPathBuilder();
    virtual void vfn08();
    virtual void vfn10();
    virtual float GetActorRadius();             // +0x18
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyFindValidLocation {
public:
    uint8_t unk00[0x8];
    NiPoint3 GoalLocation;
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCharge {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyDistract {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyFlank {
public:
    uint8_t unk00[0x20];
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x141182990
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation = this->GoalLocation;
                if (NodeArray.size == 1) {
                    NodeArray.Add(NodeArray[0]);
                }
                CombatPathingRequest* req = spRequest;
                float radius = pBuilder->GetActorRadius();
                if (req->CheckSearchArea(goalLocation) &&
                    !req->CheckLocationBlocked(goalLocation, radius)) {
                    NodeArray[NodeArray.size - 1].Location = goalLocation;
                } else {
                    state = STATE_FAILED;
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace ns_CombatNavmeshSearchT_Search_CombatBehaviorMisc

// @f4 0x141182c40
namespace ns_CombatNavmeshSearchT_Search_CombatBehaviorMisc_2 {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

struct BSFastNavmeshTriHandle {
    void* pNavmesh;
    uint16_t usTriangle;
    bool operator==(const BSFastNavmeshTriHandle& rhs) const {
        return pNavmesh == rhs.pNavmesh && usTriangle == rhs.usTriangle;
    }
};
struct BSFastNavmeshTriLocation {
    void* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

struct BSFastNavmeshEdgeHandle {
    uint64_t unk00;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class Node, class Edge>
class AStarNode {
public:
    uint8_t unk00[8];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach_lambda_40b3a849(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_lambda_40b3a849(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach_lambda_40b3a849(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

class CombatPathBuilder {
public:
    virtual ~CombatPathBuilder();
    virtual void vfn08();
    virtual void vfn10();
    virtual float GetActorRadius();             // +0x18
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyFindValidLocation {
public:
    uint8_t unk00[0x8];
    NiPoint3 GoalLocation;
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCharge {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyDistract {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyFlank {
public:
    uint8_t unk00[0x20];
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x141182c40
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation = this->GoalLocation;
                if (NodeArray.size == 1) {
                    NodeArray.Add(NodeArray[0]);
                }
                CombatPathingRequest* req = spRequest;
                float radius = pBuilder->GetActorRadius();
                if (req->CheckSearchArea(goalLocation) &&
                    !req->CheckLocationBlocked(goalLocation, radius)) {
                    NodeArray[NodeArray.size - 1].Location = goalLocation;
                } else {
                    state = STATE_FAILED;
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace ns_CombatNavmeshSearchT_Search_CombatBehaviorMisc_2

// @f4 0x141182ef0
namespace ns_CombatNavmeshSearchT_Search_CombatBehaviorMisc_3 {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

struct BSFastNavmeshTriHandle {
    void* pNavmesh;
    uint16_t usTriangle;
    bool operator==(const BSFastNavmeshTriHandle& rhs) const {
        return pNavmesh == rhs.pNavmesh && usTriangle == rhs.usTriangle;
    }
};
struct BSFastNavmeshTriLocation {
    void* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

struct BSFastNavmeshEdgeHandle {
    uint64_t unk00;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class Node, class Edge>
class AStarNode {
public:
    uint8_t unk00[8];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach_lambda_40b3a849(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_lambda_40b3a849(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach_lambda_40b3a849(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

class CombatPathBuilder {
public:
    virtual ~CombatPathBuilder();
    virtual void vfn08();
    virtual void vfn10();
    virtual float GetActorRadius();             // +0x18
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyReturnToCombatArea {
public:
    uint8_t unk00[0x30];
    NiPoint3 GoalLocation;
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCharge {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyDistract {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyFlank {
public:
    uint8_t unk00[0x20];
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x141182ef0
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation = this->GoalLocation;
                if (NodeArray.size == 1) {
                    NodeArray.Add(NodeArray[0]);
                }
                CombatPathingRequest* req = spRequest;
                float radius = pBuilder->GetActorRadius();
                if (req->CheckSearchArea(goalLocation) &&
                    !req->CheckLocationBlocked(goalLocation, radius)) {
                    NodeArray[NodeArray.size - 1].Location = goalLocation;
                } else {
                    state = STATE_FAILED;
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace ns_CombatNavmeshSearchT_Search_CombatBehaviorMisc_3

// @f4 0x1411831a0
namespace ns_CombatNavmeshSearchT_Search_CombatBehaviorMisc_4 {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

struct BSFastNavmeshTriHandle {
    void* pNavmesh;
    uint16_t usTriangle;
    bool operator==(const BSFastNavmeshTriHandle& rhs) const {
        return pNavmesh == rhs.pNavmesh && usTriangle == rhs.usTriangle;
    }
};
struct BSFastNavmeshTriLocation {
    void* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

struct BSFastNavmeshEdgeHandle {
    uint64_t unk00;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class Node, class Edge>
class AStarNode {
public:
    uint8_t unk00[8];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach_lambda_40b3a849(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_lambda_40b3a849(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach_lambda_40b3a849(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

class CombatPathBuilder {
public:
    virtual ~CombatPathBuilder();
    virtual void vfn08();
    virtual void vfn10();
    virtual float GetActorRadius();             // +0x18
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyReturnToCombatArea {
public:
    uint8_t unk00[0x30];
    NiPoint3 GoalLocation;
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCharge {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyDistract {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyFlank {
public:
    uint8_t unk00[0x20];
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x1411831a0
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation = this->GoalLocation;
                if (NodeArray.size == 1) {
                    NodeArray.Add(NodeArray[0]);
                }
                CombatPathingRequest* req = spRequest;
                float radius = pBuilder->GetActorRadius();
                if (req->CheckSearchArea(goalLocation) &&
                    !req->CheckLocationBlocked(goalLocation, radius)) {
                    NodeArray[NodeArray.size - 1].Location = goalLocation;
                } else {
                    state = STATE_FAILED;
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace ns_CombatNavmeshSearchT_Search_CombatBehaviorMisc_4

// @f4 0x141183900
namespace ns_BSTScatterTableKernel_SetAt_CombatBehaviorMisc_2 {
struct SetEntry
{
    uint32_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_CombatBehaviorMisc_2(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_CombatBehaviorMisc_2

// @f4 0x141183a90
namespace ns_BSTScatterTableBase_SetAtImpl_CombatBehaviorMisc_2 {
// A hash map whose entry table sits at +0x20.
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_CombatBehaviorMisc(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_CombatBehaviorMisc(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_CombatBehaviorMisc_2(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorMisc(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorMisc(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_CombatBehaviorMisc_2

// @f4 0x141183bc0
namespace ns_CombatState_SetUnreachableTarget {
struct CombatPath;
struct PathQuery;
struct PathResult;

bool CombatState_ModifyUnreachableTargetDistance(CombatPath* path, const PathQuery* query, PathResult* result,
                  uint32_t options, bool allowPartial);

bool CombatState_SetUnreachableTarget(CombatPath* path, const PathQuery* query, PathResult* result, uint32_t options)
{
    return CombatState_ModifyUnreachableTargetDistance(path, query, result, options, false);
}
}   // namespace ns_CombatState_SetUnreachableTarget

// @f4 0x141183c00
namespace ns_CombatPathingGoalPolicyReturnToCombatArea_Setup {
uint64_t CombatPathingGoalPolicyLocation_SetupGoal(uint64_t, uint64_t);

uint64_t CombatPathingGoalPolicyReturnToCombatArea_Setup(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1) = arg2;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x170);
    CombatPathingGoalPolicyLocation_SetupGoal(arg1, value2);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4 + 0x168);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5 + 0x10);
    *reinterpret_cast<uint8_t*>(value6 + 0xad) = 1;
    return value6;
}
}   // namespace ns_CombatPathingGoalPolicyReturnToCombatArea_Setup

// @f4 0x141183c40
namespace ns_CombatPathT_SetupDestination_CombatBehaviorMisc {
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatBehaviorMisc(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 264, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatBehaviorMisc

// @f4 0x141183c50
namespace ns_CombatPathT_SetupDestination_CombatBehaviorMisc_2 {
// src: reasoned name

void* CombatPathDestinationLocation_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatBehaviorMisc_2(char* rcx)
{
    return CombatPathDestinationLocation_SetupRequest(rcx + 304, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatBehaviorMisc_2

// @f4 0x141183c60
namespace ns_CombatPathT_SetupDestination_CombatBehaviorMisc_3 {
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatBehaviorMisc_3(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatBehaviorMisc_3

// @f4 0x141183c70
namespace ns_CombatPathT_SetupDestination_CombatBehaviorMisc_4 {
// src: reasoned name

void* CombatPathDestinationLocation_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatBehaviorMisc_4(char* rcx)
{
    return CombatPathDestinationLocation_SetupRequest(rcx + 248, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatBehaviorMisc_4

// @f4 0x141183c80
namespace ns_CombatPathT_SetupDestination_CombatBehaviorMisc_5 {
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatBehaviorMisc_5(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 176, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatBehaviorMisc_5

// @f4 0x141183c90
namespace ns_CombatPathT_SetupDestination_CombatBehaviorMisc_6 {
// src: reasoned name

void* CombatPathDestinationLocation_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatBehaviorMisc_6(char* rcx)
{
    return CombatPathDestinationLocation_SetupRequest(rcx + 216, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatBehaviorMisc_6

// @f4 0x141183ca0
namespace ns_CombatPathT_SetupDestination_CombatBehaviorMisc_7 {
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatBehaviorMisc_7(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatBehaviorMisc_7

// @f4 0x141183cb0
namespace ns_CombatPathT_SetupDestination_CombatBehaviorMisc_8 {
// src: reasoned name

void* CombatPathDestinationLocation_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatBehaviorMisc_8(char* rcx)
{
    return CombatPathDestinationLocation_SetupRequest(rcx + 160, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatBehaviorMisc_8

// @f4 0x141183cc0
namespace ns_CombatPathRequest_SetupRequest_CombatBehaviorMisc {
// Does nothing (an empty override or callback).
void CombatPathRequest_SetupRequest_CombatBehaviorMisc()
{
}
}   // namespace ns_CombatPathRequest_SetupRequest_CombatBehaviorMisc

// @f4 0x141183cd0
namespace ns_CombatPathRequest_SetupRequest_CombatBehaviorMisc_2 {
// Does nothing (an empty override or callback).
void CombatPathRequest_SetupRequest_CombatBehaviorMisc_2()
{
}
}   // namespace ns_CombatPathRequest_SetupRequest_CombatBehaviorMisc_2

// @f4 0x141183ce0
namespace ns_CombatPathT_SetupRequest_CombatBehaviorMisc {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatBehaviorMisc()
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatBehaviorMisc

// @f4 0x141183cf0
namespace ns_CombatPathT_SetupRequest_CombatBehaviorMisc_2 {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatBehaviorMisc_2()
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatBehaviorMisc_2

// @f4 0x141183d00
namespace ns_CombatPathT_SetupRequest_CombatBehaviorMisc_3 {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatBehaviorMisc_3()
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatBehaviorMisc_3

// @f4 0x141183d10
namespace ns_CombatPathT_SetupRequest_CombatBehaviorMisc_4 {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatBehaviorMisc_4()
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatBehaviorMisc_4

// @f4 0x141183d20
namespace ns_CombatPathT_SetupRequest_CombatBehaviorMisc_5 {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatBehaviorMisc_5()
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatBehaviorMisc_5

// @f4 0x141183d30
namespace ns_CombatPathT_SetupRequest_CombatBehaviorMisc_6 {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatBehaviorMisc_6()
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatBehaviorMisc_6

// @f4 0x141183d40
namespace ns_CombatPathT_SetupRequest_CombatBehaviorMisc_7 {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatBehaviorMisc_7()
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatBehaviorMisc_7

// @f4 0x141183d50
namespace ns_CombatPathT_SetupRequest_CombatBehaviorMisc_8 {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatBehaviorMisc_8()
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatBehaviorMisc_8

// @f4 0x141183d60
namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatBehaviorMisc {
// src: PDB 1.10.155

class CombatNavmeshSearch;
struct NiPoint3 {
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& o) { x = o.x; y = o.y; z = o.z; return *this; }
};
struct GoalPol {
    uint64_t f00;
    NiPoint3 pos;
    bool f14;
};
struct SearchPol {
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
};

extern "C" bool CombatPathingRequest_SetupSearch(void* self, CombatNavmeshSearch* search);
extern "C" GoalPol* CombatNavmeshSearch_GetGoalPolicy_CombatBehaviorMisc(CombatNavmeshSearch* search);
extern "C" SearchPol* CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyStandard(CombatNavmeshSearch* search);

struct SetupReq {
    uint8_t unk00[0x168];
    GoalPol goal;
    SearchPol searchPol;

    bool SetupSearch(CombatNavmeshSearch* search);
};

bool SetupReq::SetupSearch(CombatNavmeshSearch* search) {
    bool ok = CombatPathingRequest_SetupSearch(this, search);
    if (ok) {
        GoalPol* dstGoal = CombatNavmeshSearch_GetGoalPolicy_CombatBehaviorMisc(search);
        if (dstGoal) {
            *dstGoal = goal;
        }
        SearchPol* dstSearch = CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyStandard(search);
        if (dstSearch) {
            *dstSearch = searchPol;
        }
    }
    return ok;
}
}   // namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatBehaviorMisc

// @f4 0x141183e10
namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatBehaviorMisc_2 {
struct Vec3 {
    uint64_t x;
    uint64_t y;
    uint64_t z;
};

struct Owner {
    uint8_t unk000[0x168];
    uint8_t unk168[0x40];
    Vec3 unk1a8;
};

bool CombatPathingRequest_SetupSearch(Owner* owner, void* target);
void* CombatNavmeshSearch_GetGoalPolicy_CombatBehaviorMisc_2(void* target);
void CombatPathingGoalPolicyReturnToCombatArea_operator_assign(void* object, void* data);
Vec3* CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyStandard(void* target);

bool CombatPathingRequestGeneric_SetupSearch_CombatBehaviorMisc(Owner* owner, void* target)
{
    bool result = CombatPathingRequest_SetupSearch(owner, target);
    if (result)
    {
        void* object = CombatNavmeshSearch_GetGoalPolicy_CombatBehaviorMisc_2(target);
        if (object)
            CombatPathingGoalPolicyReturnToCombatArea_operator_assign(object, owner->unk168);
        Vec3* destination = CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyStandard(target);
        if (destination)
            *destination = owner->unk1a8;
    }
    return result;
}
}   // namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatBehaviorMisc_2

// @f4 0x141184050
namespace ns_CombatPathT_StartRequest_CombatBehaviorMisc {
// src: reasoned name

void* CombatPathRequest_Start_CombatBehaviorMisc(void*, void*);

void* CombatPathT_StartRequest_CombatBehaviorMisc(char* rcx)
{
    return CombatPathRequest_Start_CombatBehaviorMisc(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatBehaviorMisc

// @f4 0x141184060
namespace ns_CombatPathT_StartRequest_CombatBehaviorMisc_2 {
// src: reasoned name

void* CombatPathRequest_Start_CombatBehaviorMisc_2(void*, void*);

void* CombatPathT_StartRequest_CombatBehaviorMisc_2(char* rcx)
{
    return CombatPathRequest_Start_CombatBehaviorMisc_2(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatBehaviorMisc_2

// @f4 0x141184070
namespace ns_CombatPathT_StartRequest_CombatBehaviorMisc_3 {
// Forward declarations
struct CombatPathRequestGeneric; // src: PDB 1.10.155
struct CombatPathT; // src: PDB 1.10.155

__int64 __fastcall CombatPathRequest_Start_CombatBehaviorMisc(CombatPathRequestGeneric *request, CombatPathT *path);

// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::StartRequest // src: PDB 1.10.155
__int64 __fastcall CombatPathT_StartRequest_CombatBehaviorMisc_3(CombatPathT *thisPtr)
{
    return CombatPathRequest_Start_CombatBehaviorMisc((CombatPathRequestGeneric *)((char *)thisPtr + 0x98), thisPtr);
}
}   // namespace ns_CombatPathT_StartRequest_CombatBehaviorMisc_3

// @f4 0x141184080
namespace ns_CombatPathT_StartRequest_CombatBehaviorMisc_4 {
// src: reasoned name

void* CombatPathRequest_Start_CombatBehaviorMisc_2(void*, void*);

void* CombatPathT_StartRequest_CombatBehaviorMisc_4(char* rcx)
{
    return CombatPathRequest_Start_CombatBehaviorMisc_2(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatBehaviorMisc_4

// @f4 0x141184090
namespace ns_CombatPathT_StartRequest_CombatBehaviorMisc_5 {
// src: reasoned name

void* CombatPathRequest_Start_CombatBehaviorMisc(void*, void*);

void* CombatPathT_StartRequest_CombatBehaviorMisc_5(char* rcx)
{
    return CombatPathRequest_Start_CombatBehaviorMisc(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatBehaviorMisc_5

// @f4 0x1411840a0
namespace ns_CombatPathT_StartRequest_CombatBehaviorMisc_6 {
// src: reasoned name

void* CombatPathRequest_Start_CombatBehaviorMisc_2(void*, void*);

void* CombatPathT_StartRequest_CombatBehaviorMisc_6(char* rcx)
{
    return CombatPathRequest_Start_CombatBehaviorMisc_2(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatBehaviorMisc_6

// @f4 0x1411840b0
namespace ns_CombatPathT_StartRequest_CombatBehaviorMisc_7 {
// src: reasoned name

void* CombatPathRequest_Start_CombatBehaviorMisc(void*, void*);

void* CombatPathT_StartRequest_CombatBehaviorMisc_7(char* rcx)
{
    return CombatPathRequest_Start_CombatBehaviorMisc(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatBehaviorMisc_7

// @f4 0x1411840c0
namespace ns_CombatPathT_StartRequest_CombatBehaviorMisc_8 {
// src: reasoned name

void* CombatPathRequest_Start_CombatBehaviorMisc_2(void*, void*);

void* CombatPathT_StartRequest_CombatBehaviorMisc_8(char* rcx)
{
    return CombatPathRequest_Start_CombatBehaviorMisc_2(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatBehaviorMisc_8

// @f4 0x1411840d0
namespace ns_CombatNavmeshSearchT_StartSearch_CombatBehaviorMisc {
struct Virtual10
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual bool F9(void* apArg);
};

bool CombatNavmeshSearchT_StartSearch_CombatBehaviorMisc(char* apThis)
{
	bool bResult = *reinterpret_cast<void**>(apThis + 0x118) != 0;
	if (!bResult && (*reinterpret_cast<Virtual10**>(apThis + 0x170))->F9(apThis))
		bResult = true;
	return bResult;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatBehaviorMisc

// @f4 0x141184120
namespace ns_CombatNavmeshSearchT_StartSearch_CombatBehaviorMisc_2 {
class OrCheckOwner;

// src: reasoned name. The checker asked when the owner has no target (virtual slot 9).
class OrCheckChecker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual bool Check(OrCheckOwner* owner);  // 09 (reasoned name)
};

// src: reasoned name. An owner with a target at +0x118 and a checker at +0x170.
class OrCheckOwner {
public:
    char unk000[0x118];
    void* target;              // 118
    char unk120[0x50];
    OrCheckChecker* checker;   // 170
};

// src: reasoned name (one instance of a template). Whether the owner has a target or its checker says yes.
bool CombatNavmeshSearchT_StartSearch_CombatBehaviorMisc_2(OrCheckOwner* owner)
{
    bool result = owner->target != 0;
    if (!result && owner->checker->Check(owner)) {
        result = true;
    }
    return result;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatBehaviorMisc_2

// @f4 0x141184170
namespace ns_CombatNavmeshSearchT_StartSearch_CombatBehaviorMisc_3 {
struct Virtual10
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual bool F9(void* apArg);
};

bool CombatNavmeshSearchT_StartSearch_CombatBehaviorMisc_3(char* apThis)
{
	bool bResult = *reinterpret_cast<void**>(apThis + 0x118) != 0;
	if (!bResult && (*reinterpret_cast<Virtual10**>(apThis + 0x170))->F9(apThis))
		bResult = true;
	return bResult;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatBehaviorMisc_3

// @f4 0x1411841c0
namespace ns_CombatNavmeshSearchT_StartSearch_CombatBehaviorMisc_4 {
struct Virtual10
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual bool F9(void* apArg);
};

bool CombatNavmeshSearchT_StartSearch_CombatBehaviorMisc_4(char* apThis)
{
	bool bResult = *reinterpret_cast<void**>(apThis + 0x118) != 0;
	if (!bResult && (*reinterpret_cast<Virtual10**>(apThis + 0x170))->F9(apThis))
		bResult = true;
	return bResult;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatBehaviorMisc_4

// @f4 0x141184210
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorMisc {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorWaitForEventBase_Update_CombatBehaviorMisc(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorMisc(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorMisc(BehaviorThread* thread)
{
    CombatBehaviorWaitForEventBase_Update_CombatBehaviorMisc(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorMisc

// @f4 0x141184220
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorMisc_2 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorCheckUnreachableTarget_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorMisc_2(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorMisc_2(BehaviorThread* thread)
{
    CombatBehaviorCheckUnreachableTarget_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorMisc_2

// @f4 0x141184230
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindValidLocation_Update {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorFindValidLocation_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindValidLocation_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindValidLocation_Update(BehaviorThread* thread)
{
    CombatBehaviorFindValidLocation_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindValidLocation_Update

// @f4 0x141184240
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorMisc_3 {
struct Ptr {
    unsigned __int64 m_base;
    char m_pad_0x8[0x118];
    unsigned m_off;
};

extern "C" void CombatBehaviorFindValidLocation_Update(unsigned __int64, Ptr*);
void CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorMisc_3(int, Ptr* p) { CombatBehaviorFindValidLocation_Update(p->m_off + p->m_base, p); }
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorMisc_3

// @f4 0x141184250
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorMisc_4 {
struct Ptr {
    unsigned __int64 m_base;
    char m_pad_0x8[0x118];
    unsigned m_off;
};

extern "C" void CombatBehaviorFindValidLocation_Update(unsigned __int64, Ptr*);
void CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorMisc_4(int, Ptr* p) { CombatBehaviorFindValidLocation_Update(p->m_off + p->m_base, p); }
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorMisc_4

// @f4 0x141184260
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorReturnToCombatArea_Update {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorReturnToCombatArea_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorReturnToCombatArea_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorReturnToCombatArea_Update(BehaviorThread* thread)
{
    CombatBehaviorReturnToCombatArea_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorReturnToCombatArea_Update

// @f4 0x141184270
namespace ns_CombatBehaviorWaitForEventBase_Update_CombatBehaviorMisc {
class CombatUnreachableTargetAddedEvent;

class CombatBehaviorThread {
public:
    uint8_t unk00[0x148];
    int iStatus;
    uint32_t unk14c;
    uint32_t uiFlags;
    bool GetAscendingUpdate() const;
    void Ascend();
    void Descend(unsigned int);
    void SetFailed(bool);
    bool IsSucceeded() const { return iStatus == 1; }
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

template <class T>
class CombatFlagsT {
public:
    T flags;
    bool Get0() const { return (flags & 1) != 0; }
    bool Get1() const { return ((flags >> 1) & 1) != 0; }
};

class CombatBehaviorBranch {
public:
    uint32_t unk00;
};

template <class E>
class CombatBehaviorWaitForEvent;

template <class T, class E>
class CombatBehaviorWaitForEventBase : public CombatBehaviorBranch {
public:
    CombatFlagsT<unsigned int> Flags;
    void Update();
};

// src: PC_PDB_2019 0x141184270
template <class T, class E>
void CombatBehaviorWaitForEventBase<T, E>::Update()
{
    CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
    if (pThread->GetAscendingUpdate()) {
        const bool bSucc = CombatBehaviorController_pCurrentThread->IsSucceeded(); if ((bSucc && Flags.Get1()) || (!bSucc && Flags.Get0())) {
            CombatBehaviorController_pCurrentThread->SetFailed(false);
            Flags.flags |= 4;
            pThread->uiFlags |= 1;
        } else {
            CombatBehaviorController_pCurrentThread->Ascend();
        }
    } else {
        CombatBehaviorController_pCurrentThread->Descend(0);
    }
}

template void CombatBehaviorWaitForEventBase<CombatBehaviorWaitForEvent<CombatUnreachableTargetAddedEvent const>, CombatUnreachableTargetAddedEvent const>::Update();
}   // namespace ns_CombatBehaviorWaitForEventBase_Update_CombatBehaviorMisc

// @f4 0x141184320
namespace ns_CombatPathT_UpdateDestination_CombatBehaviorMisc {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatBehaviorMisc(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatBehaviorMisc

// @f4 0x141184350
namespace ns_CombatPathT_UpdateDestination_CombatBehaviorMisc_2 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatBehaviorMisc_2(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatBehaviorMisc_2

// @f4 0x141184380
namespace ns_CombatPathT_UpdateDestination_CombatBehaviorMisc_3 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatBehaviorMisc_3(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatBehaviorMisc_3

// @f4 0x1411843b0
namespace ns_CombatPathT_UpdateDestination_CombatBehaviorMisc_4 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatBehaviorMisc_4(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatBehaviorMisc_4

// @f4 0x1411843e0
namespace ns_CombatPathT_UpdateDestination_CombatBehaviorMisc_5 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatBehaviorMisc_5(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatBehaviorMisc_5

// @f4 0x141184410
namespace ns_CombatPathT_UpdateDestination_CombatBehaviorMisc_6 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatBehaviorMisc_6(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatBehaviorMisc_6

// @f4 0x141184440
namespace ns_CombatPathT_UpdateDestination_CombatBehaviorMisc_7 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatBehaviorMisc_7(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatBehaviorMisc_7

// @f4 0x141184470
namespace ns_CombatPathT_UpdateDestination_CombatBehaviorMisc_8 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatBehaviorMisc_8(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatBehaviorMisc_8

// @f4 0x1411844a0
namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorMisc {
// CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorMisc: whether the given object's 32-bit value at +0x20 is 1 (this object is not used).
// src: reasoned (name unknown)
struct Other {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t value;  // 20
};

struct Object {
    uint64_t unk00;  // 00

    bool CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorMisc(const Other* a_other);
};

bool Object::CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorMisc(const Other* a_other)
{
    return a_other->value == 1;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorMisc

// @f4 0x1411844b0
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorMisc {
class CombatUnreachableTargetAddedEvent;

template <class T> class CombatBehaviorTreeNodeObjectBase;

template <class T> class CombatBehaviorWaitForEvent;

struct CombatBehaviorThread;

bool CombatBehaviorBranch_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 1

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForEvent<const CombatUnreachableTargetAddedEvent>>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 1.
bool CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorMisc(CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForEvent<const CombatUnreachableTargetAddedEvent>>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorBranch_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorMisc

// @f4 0x1411844c0
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorMisc_2 {
class CombatBehaviorCheckUnreachableTarget;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorCheckUnreachableTarget>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorMisc_2(CombatBehaviorTreeNodeObjectBase<CombatBehaviorCheckUnreachableTarget>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorMisc_2

// @f4 0x1411844d0
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorMisc_3 {
class CombatBehaviorFindValidLocation;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindValidLocation>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorMisc_3(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindValidLocation>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorMisc_3

// @f4 0x1411844e0
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorMisc_4 {
class CombatBehaviorFindValidLocationLargeActor;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindValidLocationLargeActor>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorMisc_4(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindValidLocationLargeActor>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorMisc_4

// @f4 0x1411844f0
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorMisc_5 {
class CombatBehaviorFindValidLocationOnNavmesh;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindValidLocationOnNavmesh>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorMisc_5(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindValidLocationOnNavmesh>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorMisc_5

// @f4 0x141184500
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorMisc_6 {
class CombatBehaviorReturnToCombatArea;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorReturnToCombatArea>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorMisc_6(CombatBehaviorTreeNodeObjectBase<CombatBehaviorReturnToCombatArea>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorMisc_6

// @f4 0x142abe7c0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMisc {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMisc();
void atexit_atonexit(void (*function)());

struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

extern Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMisc()
{
    int count = 0x1fffff;
    Entry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject;
    do
    {
        --count;
        entry->value = 0;
        ++entry;
    } while (count >= 0);
    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMisc);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMisc

// @f4 0x142abe7f0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorMisc {
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void BSReadWriteLock_ctor(void *object);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorMisc() { BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock); }
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorMisc

// @f4 0x142abe800
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMisc {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMisc();

void init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMisc()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMisc);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMisc

// @f4 0x142abe810
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMisc_2 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMisc_2();

void init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMisc_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMisc_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMisc_2

// @f4 0x142abe820
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMisc_3 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMisc_3();

void init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMisc_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMisc_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMisc_3

// @f4 0x142abe830
namespace ns_init_CombatEventT_CombatAreaChangedEvent_uiEventID_CombatBehaviorMisc {
extern "C" uint32_t CombatEvent_GenerateEventID_uiEventTypeCounter;
extern "C" uint32_t CombatEventT_CombatAreaChangedEvent_uiEventID;

extern "C" uint32_t init_CombatEventT_CombatAreaChangedEvent_uiEventID_CombatBehaviorMisc()
{
    uint32_t value = CombatEvent_GenerateEventID_uiEventTypeCounter;
    CombatEventT_CombatAreaChangedEvent_uiEventID = value;
    value++;
    CombatEvent_GenerateEventID_uiEventTypeCounter = value;

    return value;
}
}   // namespace ns_init_CombatEventT_CombatAreaChangedEvent_uiEventID_CombatBehaviorMisc

// @f4 0x142abe850
namespace ns_init_CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID_CombatBehaviorMisc {
extern "C" uint32_t CombatEvent_GenerateEventID_uiEventTypeCounter;
extern "C" uint32_t CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID;

extern "C" uint32_t init_CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID_CombatBehaviorMisc()
{
    uint32_t value = CombatEvent_GenerateEventID_uiEventTypeCounter;
    CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID = value;
    value++;
    CombatEvent_GenerateEventID_uiEventTypeCounter = value;

    return value;
}
}   // namespace ns_init_CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID_CombatBehaviorMisc

// @f4 0x142abe870
namespace ns_init_CheckUnreachableTargetTree {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeCheckUnreachableTarget {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeCheckUnreachableTarget CheckUnreachableTargetTree;
// vtable of CombatBehaviorTreeCheckUnreachableTarget (src: RTTI)
extern const void* const CombatBehaviorTreeCheckUnreachableTarget_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void atexit_CheckUnreachableTargetTree();
int atexit_atonexit(void (*func)());

// src: RTTI + STRING "CheckUnreachableTarget": dynamic initializer of the global CombatBehaviorTreeCheckUnreachableTarget
void InitCombatBehaviorTreeCheckUnreachableTarget()
{
    CombatBehaviorTree_ctor(&CheckUnreachableTargetTree, "CheckUnreachableTarget");
    CheckUnreachableTargetTree.vtable = CombatBehaviorTreeCheckUnreachableTarget_vftable;
    atexit_atonexit(atexit_CheckUnreachableTargetTree);
}
}   // namespace ns_init_CheckUnreachableTargetTree

// @f4 0x142abe8b0
namespace ns_init_DEG_15_CombatBehaviorMisc {
extern float DEG_1_CombatBehaviorMisc;
extern float DEG_15_CombatBehaviorMisc;

// Derives one global setting from another at startup.
void init_DEG_15_CombatBehaviorMisc()
{
    DEG_15_CombatBehaviorMisc = DEG_1_CombatBehaviorMisc * 15.0f;
}
}   // namespace ns_init_DEG_15_CombatBehaviorMisc

// @f4 0x142abe8d0
namespace ns_init_DEG_1_CombatBehaviorMisc {
extern float DEG_TO_RAD_CombatBehaviorMisc;
extern float DEG_1_CombatBehaviorMisc;

void init_DEG_1_CombatBehaviorMisc()
{
    DEG_1_CombatBehaviorMisc = DEG_TO_RAD_CombatBehaviorMisc;
}
}   // namespace ns_init_DEG_1_CombatBehaviorMisc

// @f4 0x142abe8f0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorMisc {
extern unsigned char EmptyIdentifierSC_CombatBehaviorMisc[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorMisc()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_CombatBehaviorMisc, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorMisc

// @f4 0x142abe900
namespace ns_init_FindValidLocationTree {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeFindValidLocation {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeFindValidLocation FindValidLocationTree;
// vtable of CombatBehaviorTreeFindValidLocation (src: RTTI)
extern const void* const CombatBehaviorTreeFindValidLocation_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void atexit_FindValidLocationTree();
int atexit_atonexit(void (*func)());

// src: RTTI + STRING "FindValidLocation": dynamic initializer of the global CombatBehaviorTreeFindValidLocation
void InitCombatBehaviorTreeFindValidLocation()
{
    CombatBehaviorTree_ctor(&FindValidLocationTree, "FindValidLocation");
    FindValidLocationTree.vtable = CombatBehaviorTreeFindValidLocation_vftable;
    atexit_atonexit(atexit_FindValidLocationTree);
}
}   // namespace ns_init_FindValidLocationTree

// @f4 0x142abe940
namespace ns_init_ReturnToCombatAreaTree {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeReturnToCombatArea {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeReturnToCombatArea ReturnToCombatAreaTree;
// vtable of CombatBehaviorTreeReturnToCombatArea (src: RTTI)
extern const void* const CombatBehaviorTreeReturnToCombatArea_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void atexit_ReturnToCombatAreaTree();
int atexit_atonexit(void (*func)());

// src: RTTI + STRING "ReturnToCombatArea": dynamic initializer of the global CombatBehaviorTreeReturnToCombatArea
void InitCombatBehaviorTreeReturnToCombatArea()
{
    CombatBehaviorTree_ctor(&ReturnToCombatAreaTree, "ReturnToCombatArea");
    ReturnToCombatAreaTree.vtable = CombatBehaviorTreeReturnToCombatArea_vftable;
    atexit_atonexit(atexit_ReturnToCombatAreaTree);
}
}   // namespace ns_init_ReturnToCombatAreaTree

// @f4 0x142abe980
namespace ns_init_autoRegisterCombatPathingRequestFindValidLocation {
struct StaticSlot {
    void* vtable;
};

int CombatPathingRequestGeneric_GetClassType_CombatBehaviorMisc();
void AutoRegisterSmartPtrDerivedPathingType_ctor_CombatBehaviorMisc(StaticSlot* slot, int value);
void AutoRegisterPathBuilderFactory_ctor_CombatBehaviorMisc(StaticSlot* slot, int value);
void AutoRegisterCombatPathingRequestGenericPath_ctor_CombatBehaviorMisc(StaticSlot* slot);
int atexit_atonexit(void (*callback)());
void atexit_autoRegisterCombatPathingRequestFindValidLocation();

extern StaticSlot autoRegisterCombatPathingRequestFindValidLocation;
extern StaticSlot autoRegisterCombatPathingRequestFindValidLocation_at_8;
extern StaticSlot autoRegisterCombatPathingRequestFindValidLocation_at_10;
extern StaticSlot autoRegisterCombatPathingRequestFindValidLocation_at_18;
extern StaticSlot autoRegisterCombatPathingRequestFindValidLocation_at_20;
extern StaticSlot autoRegisterCombatPathingRequestFindValidLocation_at_28;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_67;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_68;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_69;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_70;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_71;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_72;

// Static initialiser: sets up six registered slots and their vtables, then registers cleanup.
void init_autoRegisterCombatPathingRequestFindValidLocation() {
    AutoRegisterSmartPtrDerivedPathingType_ctor_CombatBehaviorMisc(&autoRegisterCombatPathingRequestFindValidLocation, CombatPathingRequestGeneric_GetClassType_CombatBehaviorMisc());
    AutoRegisterPathBuilderFactory_ctor_CombatBehaviorMisc(&autoRegisterCombatPathingRequestFindValidLocation_at_8, CombatPathingRequestGeneric_GetClassType_CombatBehaviorMisc());
    AutoRegisterCombatPathingRequestGenericPath_ctor_CombatBehaviorMisc(&autoRegisterCombatPathingRequestFindValidLocation_at_10);
    autoRegisterCombatPathingRequestFindValidLocation.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_67;
    autoRegisterCombatPathingRequestFindValidLocation_at_8.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_68;
    autoRegisterCombatPathingRequestFindValidLocation_at_10.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_69;
    autoRegisterCombatPathingRequestFindValidLocation_at_18.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_70;
    autoRegisterCombatPathingRequestFindValidLocation_at_20.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_71;
    autoRegisterCombatPathingRequestFindValidLocation_at_28.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_72;
    atexit_atonexit(atexit_autoRegisterCombatPathingRequestFindValidLocation);
}
}   // namespace ns_init_autoRegisterCombatPathingRequestFindValidLocation

// @f4 0x142abea20
namespace ns_init_autoRegisterCombatPathingRequestReturnToCombatArea {
struct StaticSlot {
    void* vtable;
};

int CombatPathingRequestGeneric_GetClassType_CombatBehaviorMisc_2();
void AutoRegisterSmartPtrDerivedPathingType_ctor_CombatBehaviorMisc_2(StaticSlot* slot, int value);
void AutoRegisterPathBuilderFactory_ctor_CombatBehaviorMisc_2(StaticSlot* slot, int value);
void AutoRegisterCombatPathingRequestGenericPath_ctor_CombatBehaviorMisc_2(StaticSlot* slot);
int atexit_atonexit(void (*callback)());
void atexit_autoRegisterCombatPathingRequestReturnToCombatArea();

extern StaticSlot autoRegisterCombatPathingRequestReturnToCombatArea;
extern StaticSlot autoRegisterCombatPathingRequestReturnToCombatArea_at_8;
extern StaticSlot autoRegisterCombatPathingRequestReturnToCombatArea_at_10;
extern StaticSlot autoRegisterCombatPathingRequestReturnToCombatArea_at_18;
extern StaticSlot autoRegisterCombatPathingRequestReturnToCombatArea_at_20;
extern StaticSlot autoRegisterCombatPathingRequestReturnToCombatArea_at_28;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_61;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_62;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_63;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_64;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_65;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_66;

// Static initialiser: sets up six registered slots and their vtables, then registers cleanup.
void init_autoRegisterCombatPathingRequestReturnToCombatArea() {
    AutoRegisterSmartPtrDerivedPathingType_ctor_CombatBehaviorMisc_2(&autoRegisterCombatPathingRequestReturnToCombatArea, CombatPathingRequestGeneric_GetClassType_CombatBehaviorMisc_2());
    AutoRegisterPathBuilderFactory_ctor_CombatBehaviorMisc_2(&autoRegisterCombatPathingRequestReturnToCombatArea_at_8, CombatPathingRequestGeneric_GetClassType_CombatBehaviorMisc_2());
    AutoRegisterCombatPathingRequestGenericPath_ctor_CombatBehaviorMisc_2(&autoRegisterCombatPathingRequestReturnToCombatArea_at_10);
    autoRegisterCombatPathingRequestReturnToCombatArea.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_61;
    autoRegisterCombatPathingRequestReturnToCombatArea_at_8.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_62;
    autoRegisterCombatPathingRequestReturnToCombatArea_at_10.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_63;
    autoRegisterCombatPathingRequestReturnToCombatArea_at_18.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_64;
    autoRegisterCombatPathingRequestReturnToCombatArea_at_20.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_65;
    autoRegisterCombatPathingRequestReturnToCombatArea_at_28.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_66;
    atexit_atonexit(atexit_autoRegisterCombatPathingRequestReturnToCombatArea);
}
}   // namespace ns_init_autoRegisterCombatPathingRequestReturnToCombatArea

// @f4 0x142abeac0
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorMisc {
extern float fHk2BSScaleSC_CombatBehaviorMisc;
extern float fBS2HkScaleSC_CombatBehaviorMisc;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatBehaviorMisc()
{
    fBS2HkScaleSC_CombatBehaviorMisc = 1.0f / fHk2BSScaleSC_CombatBehaviorMisc;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorMisc

// @f4 0x142abeae0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorMisc {
extern float DEG_15_CombatBehaviorMisc;
extern float fMaxAngleToConsiderForwardC_CombatBehaviorMisc;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorMisc()
{
    fMaxAngleToConsiderForwardC_CombatBehaviorMisc = DEG_15_CombatBehaviorMisc;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorMisc

// @f4 0x142abeb00
namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorMisc {
extern float DEG_1_CombatBehaviorMisc;
extern float fSmallAngleS_CombatBehaviorMisc;

void init_Movement_Constants_fSmallAngleS_CombatBehaviorMisc()
{
    fSmallAngleS_CombatBehaviorMisc = DEG_1_CombatBehaviorMisc;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorMisc

// @f4 0x142abeb20
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorMisc {
extern float DEG_1_CombatBehaviorMisc;
extern float fSmallAngleSpeedS_CombatBehaviorMisc;

void init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorMisc()
{
    fSmallAngleSpeedS_CombatBehaviorMisc = DEG_1_CombatBehaviorMisc;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorMisc

// @f4 0x142abeb40
namespace ns_init_registerCombatDisableActionController {
struct GlobalObject;
extern GlobalObject registerCombatDisableActionController;
void AutoRegisterCombatObject_CombatDisableActionController_ctor(GlobalObject* object);
void atexit_registerCombatDisableActionController();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatDisableActionController()
{
    AutoRegisterCombatObject_CombatDisableActionController_ctor(&registerCombatDisableActionController);
    return atexit_atonexit(atexit_registerCombatDisableActionController);
}
}   // namespace ns_init_registerCombatDisableActionController

// @f4 0x142abeb60
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorMisc {
extern float fBS2HkScaleSC_CombatBehaviorMisc;
extern float vBS2HkScaleSC_CombatBehaviorMisc;
extern float vBS2HkScaleSC_m128_f32_1_CombatBehaviorMisc;
extern float vBS2HkScaleSC_m128_f32_2_CombatBehaviorMisc;

void init_bhkConvert_vBS2HkScaleSC_CombatBehaviorMisc()
{
	vBS2HkScaleSC_CombatBehaviorMisc = fBS2HkScaleSC_CombatBehaviorMisc;
	vBS2HkScaleSC_m128_f32_1_CombatBehaviorMisc = fBS2HkScaleSC_CombatBehaviorMisc;
	vBS2HkScaleSC_m128_f32_2_CombatBehaviorMisc = fBS2HkScaleSC_CombatBehaviorMisc;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorMisc

// @f4 0x142abeb90
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorMisc {
extern float fHk2BSScaleSC_CombatBehaviorMisc;
extern float vHk2BSScaleSC_CombatBehaviorMisc;
extern float vHk2BSScaleSC_m128_f32_1_CombatBehaviorMisc;
extern float vHk2BSScaleSC_m128_f32_2_CombatBehaviorMisc;

void init_bhkConvert_vHk2BSScaleSC_CombatBehaviorMisc()
{
	vHk2BSScaleSC_CombatBehaviorMisc = fHk2BSScaleSC_CombatBehaviorMisc;
	vHk2BSScaleSC_m128_f32_1_CombatBehaviorMisc = fHk2BSScaleSC_CombatBehaviorMisc;
	vHk2BSScaleSC_m128_f32_2_CombatBehaviorMisc = fHk2BSScaleSC_CombatBehaviorMisc;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorMisc

// @f4 0x142becb70
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMisc {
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
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMisc()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMisc

// @f4 0x142becbd0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMisc {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMisc()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMisc

// @f4 0x142becbe0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMisc_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMisc_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMisc_2

// @f4 0x142becbf0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMisc_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMisc_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMisc_3

// @f4 0x142becc00
namespace ns_atexit_CheckUnreachableTargetTree {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CheckUnreachableTargetTree;
void CombatBehaviorTree_dtor(void *object);

void atexit_CheckUnreachableTargetTree() { CombatBehaviorTree_dtor(&CheckUnreachableTargetTree); }
}   // namespace ns_atexit_CheckUnreachableTargetTree

// @f4 0x142becc10
namespace ns_atexit_FindValidLocationTree {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FindValidLocationTree;
void CombatBehaviorTree_dtor(void *object);

void atexit_FindValidLocationTree() { CombatBehaviorTree_dtor(&FindValidLocationTree); }
}   // namespace ns_atexit_FindValidLocationTree

// @f4 0x142becc20
namespace ns_atexit_ReturnToCombatAreaTree {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ReturnToCombatAreaTree;
void CombatBehaviorTree_dtor(void *object);

void atexit_ReturnToCombatAreaTree() { CombatBehaviorTree_dtor(&ReturnToCombatAreaTree); }
}   // namespace ns_atexit_ReturnToCombatAreaTree

// @f4 0x142becc30
namespace ns_atexit_autoRegisterCombatPathingRequestFindValidLocation {
class BSPathingRequest;
class CombatObjectBase;

// Creates objects of one kind for a factory.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Creates the path builder of one kind of request.
class IPathBuilderFactoryBase
{
public:
    virtual ~IPathBuilderFactoryBase() {}
};

// Objects that register combat path and creator types while the program starts.
struct CreatorRegistrations
{
    IBSTCreator<BSPathingRequest> creator0;
    IPathBuilderFactoryBase creator1;
    IBSTCreator<CombatObjectBase> creator2;
    IBSTCreator<CombatObjectBase> creator3;
    IBSTCreator<CombatObjectBase> creator4;
    IBSTCreator<CombatObjectBase> creator5;
};
extern CreatorRegistrations autoRegisterCombatPathingRequestFindValidLocation;

// Exit-time destructor of the registrations: the last one is destroyed first.
void atexit_autoRegisterCombatPathingRequestFindValidLocation()
{
    autoRegisterCombatPathingRequestFindValidLocation.~CreatorRegistrations();
}
}   // namespace ns_atexit_autoRegisterCombatPathingRequestFindValidLocation

// @f4 0x142becc70
namespace ns_atexit_autoRegisterCombatPathingRequestReturnToCombatArea {
class BSPathingRequest;
class CombatObjectBase;

// Creates objects of one kind for a factory.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Creates the path builder of one kind of request.
class IPathBuilderFactoryBase
{
public:
    virtual ~IPathBuilderFactoryBase() {}
};

// Objects that register combat path and creator types while the program starts.
struct CreatorRegistrations
{
    IBSTCreator<BSPathingRequest> creator0;
    IPathBuilderFactoryBase creator1;
    IBSTCreator<CombatObjectBase> creator2;
    IBSTCreator<CombatObjectBase> creator3;
    IBSTCreator<CombatObjectBase> creator4;
    IBSTCreator<CombatObjectBase> creator5;
};
extern CreatorRegistrations autoRegisterCombatPathingRequestReturnToCombatArea;

// Exit-time destructor of the registrations: the last one is destroyed first.
void atexit_autoRegisterCombatPathingRequestReturnToCombatArea()
{
    autoRegisterCombatPathingRequestReturnToCombatArea.~CreatorRegistrations();
}
}   // namespace ns_atexit_autoRegisterCombatPathingRequestReturnToCombatArea

// @f4 0x142beccb0
namespace ns_atexit_registerCombatDisableActionController {
class CombatObjectBase;

// Creates objects of one kind for a factory.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Objects that register combat path and creator types while the program starts.
struct CreatorRegistrations
{
    IBSTCreator<CombatObjectBase> creator0;
};
extern CreatorRegistrations registerCombatDisableActionController;

// Exit-time destructor of the registrations: the last one is destroyed first.
void atexit_registerCombatDisableActionController()
{
    registerCombatDisableActionController.~CreatorRegistrations();
}
}   // namespace ns_atexit_registerCombatDisableActionController

// @f4 0x142beccc0
namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorMisc {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeConditionalNode_type_24;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorMisc() { BSFixedString_dtor(&CombatBehaviorTreeConditionalNode_type_24); }
}   // namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorMisc

// @f4 0x142beccd0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMisc {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_87;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMisc() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_87); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMisc

// @f4 0x142becce0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMisc_2 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_86;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMisc_2() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_86); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMisc_2

// @f4 0x142beccf0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMisc_3 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_89;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMisc_3() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_89); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMisc_3

// @f4 0x142becd00
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMisc_4 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_90;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMisc_4() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_90); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMisc_4

// @f4 0x142becd10
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMisc_5 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_91;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMisc_5() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_91); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMisc_5

// @f4 0x142becd20
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMisc_6 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_88;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMisc_6() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_88); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMisc_6
