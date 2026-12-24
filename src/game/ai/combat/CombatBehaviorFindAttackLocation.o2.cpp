// Functions of game/ai/combat/CombatBehaviorFindAttackLocation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <windows.h>
#include <emmintrin.h>
#include <cstdint>

// @f4 0x1411150b0
namespace ns_CombatPathT_LoadGame_CombatBehaviorFindAttackLocation_4 {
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
void CombatPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestGeneric_LoadGame_CombatBehaviorFindAttackLocation(void* sub, void* arg);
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
    CombatPathRequestGeneric_LoadGame_CombatBehaviorFindAttackLocation(&sub1, arg);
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
}   // namespace ns_CombatPathT_LoadGame_CombatBehaviorFindAttackLocation_4

// @f4 0x141115220
namespace ns_CombatPathingRequestGeneric_LoadGame_CombatBehaviorFindAttackLocation {
// Reference-counted object: the count at +8, deletion through the second virtual.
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

struct SubRecord198
{
	void* m_data;  // 00
};

struct SubRecord200
{
	void* m_data;  // 00
};

void CombatRange_LoadGame(SubRecord198* a_record, LoadSource* a_source);
NiRefObject* CombatObjectT_Load_CombatObject(LoadSource* a_source);

class LoadedObjectBase
{
public:
	void CombatPathingRequest_LoadGame(LoadSource* a_source);

	void* unk000;  // 000
	void* unk008;  // 008
	void* unk010;  // 010
	void* unk018;  // 018
	void* unk020;  // 020
	void* unk028;  // 028
	void* unk030;  // 030
	void* unk038;  // 038
	void* unk040;  // 040
	void* unk048;  // 048
	void* unk050;  // 050
	void* unk058;  // 058
	void* unk060;  // 060
	void* unk068;  // 068
	void* unk070;  // 070
	void* unk078;  // 078
	void* unk080;  // 080
	void* unk088;  // 088
	void* unk090;  // 090
	void* unk098;  // 098
	void* unk0A0;  // 0A0
	void* unk0A8;  // 0A8
	void* unk0B0;  // 0B0
	void* unk0B8;  // 0B8
	void* unk0C0;  // 0C0
	void* unk0C8;  // 0C8
	void* unk0D0;  // 0D0
	void* unk0D8;  // 0D8
	void* unk0E0;  // 0E0
	void* unk0E8;  // 0E8
	void* unk0F0;  // 0F0
	void* unk0F8;  // 0F8
	void* unk100;  // 100
	void* unk108;  // 108
	void* unk110;  // 110
	void* unk118;  // 118
	void* unk120;  // 120
	void* unk128;  // 128
	void* unk130;  // 130
	void* unk138;  // 138
	unsigned int unk140;  // 140
	unsigned int unk144;  // 144
	unsigned int unk148;  // 148
	unsigned int unk14C;  // 14C
	unsigned int unk150;  // 150
	unsigned int unk154;  // 154
	NiPointer<NiRefObject> unk158;  // 158
	void* unk160;  // 160
	void* unk168;  // 168
	void* unk170;  // 170
	void* unk178;  // 178
	void* unk180;  // 180
	void* unk188;  // 188
};

void CombatPathingSearchPolicyStandard_LoadGame(SubRecord200* a_record, LoadSource* a_source);

class LoadedObject : public LoadedObjectBase
{
public:
	void CombatPathingRequestGeneric_LoadGame_CombatBehaviorFindAttackLocation(LoadSource* a_source);

	NiPointer<NiRefObject>  m_object;    // 190
	SubRecord198            m_record198; // 198
	SubRecord198            m_record1A0; // 1A0
	void*                   unk1A8;    // 1A8
	void*                   unk1B0;    // 1B0
	void*                   unk1B8;    // 1B8
	void*                   unk1C0;    // 1C0
	void*                   unk1C8;    // 1C8
	void*                   unk1D0;    // 1D0
	void*                   unk1D8;    // 1D8
	void*                   unk1E0;    // 1E0
	void*                   unk1E8;    // 1E8
	void*                   unk1F0;    // 1F0
	void*                   unk1F8;    // 1F8
	SubRecord200            m_record200; // 200
};

void LoadedObject::CombatPathingRequestGeneric_LoadGame_CombatBehaviorFindAttackLocation(LoadSource* a_source)
{
	LoadedObjectBase::CombatPathingRequest_LoadGame(a_source);
	m_object = CombatObjectT_Load_CombatObject(a_source);
	CombatRange_LoadGame(&m_record198, a_source);
	CombatRange_LoadGame(&m_record1A0, a_source);
	CombatPathingSearchPolicyStandard_LoadGame(&m_record200, a_source);
}
}   // namespace ns_CombatPathingRequestGeneric_LoadGame_CombatBehaviorFindAttackLocation

// @f4 0x1411152b0
namespace ns_CombatStaticBlackboard_LoadGame_CombatBehaviorFindAttackLocation {
// addr: 0x140886780
// src: reasoned name

extern "C" {
void* BSTSingletonImplicit_QInstance_CombatBehaviorFindAttackLocation(void*);
uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void*);
void BSFixedString_ctor_void(void*);
void BGSLoadGameBuffer_LoadStringA_BSFixedString(void*, void*);
bool FindCombatBlackboardMember(void*, void*);
void BSFixedString_dtor(void*);
}

static inline bool cmpslot(void** data, uint64_t off, void* local) { return FindCombatBlackboardMember(*(void**)((char*)data+off), local); }
struct ShapeList {
    void** data;
    char pad[8];
    uint32_t count;
};

struct ShapeOwner {
    char pad[0x24];
    uint32_t value;
};

struct Context {
    void CombatStaticBlackboard_LoadGame_CombatBehaviorFindAttackLocation(void* arg2);
};

void Context::CombatStaticBlackboard_LoadGame_CombatBehaviorFindAttackLocation(void* arg2)
{
    void* arg1 = this;
    uint64_t local;
    ShapeList* list = (ShapeList*)BSTSingletonImplicit_QInstance_CombatBehaviorFindAttackLocation(arg1);
    uint32_t num = BGSLoadGameBuffer_LoadVariableSizedValue(arg2);
    if (num == 0) return;

    uint64_t count = num;
    do {
        BSFixedString_ctor_void(&local);
        BGSLoadGameBuffer_LoadStringA_BSFixedString(arg2, &local);

        uint32_t n = list->count;
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < n && index == 0xffffffff; ++i) {
            if (cmpslot(list->data, (uint64_t)i*8, &local))
                index = i;
        }

        void* item;
        if (index != 0xffffffff)
            item = *(void**)((char*)list->data + (uint64_t)index*8);
        else
            item = nullptr;

        uint32_t newVal = BGSLoadGameBuffer_LoadVariableSizedValue(arg2);
        uint32_t oldVal = ((ShapeOwner*)arg2)->value;
        if (item) {
            void** vt = *(void***)item;
            uintptr_t off = *(uint32_t*)((char*)item + 0x10) + (uintptr_t)arg1;
            ((void(*)(void*, void*, uintptr_t))vt[7])(item, arg2, off);
        }
        uint32_t total = oldVal + newVal;
        if (((ShapeOwner*)arg2)->value < total)
            ((ShapeOwner*)arg2)->value = total;

        BSFixedString_dtor(&local);
    } while (--count != 0);
}
}   // namespace ns_CombatStaticBlackboard_LoadGame_CombatBehaviorFindAttackLocation

// @f4 0x1411153c0
namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int_CombatNavmeshSearchNode {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_u_int_CombatNavmeshSearchNode()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int_CombatNavmeshSearchNode

// @f4 0x1411153d0
namespace ns_CombatSharedPath_Parameters {
struct Flags {
    uint64_t value;
    void Set(uint64_t mask) { value |= mask; }
};

extern "C" uint64_t* CombatSharedPath_Parameters(uint64_t* self, Flags a, float b)
{
    uint64_t r8 = static_cast<uint64_t>(static_cast<uint32_t>(static_cast<int64_t>(b)));
    a.Set(0x8000ULL);
    uint64_t rdx = a.value & 0xffffffffffffULL;
    r8 = (r8 << 0x30) | rdx;
    *self = r8;
    return self;
}
}   // namespace ns_CombatSharedPath_Parameters

// @f4 0x141115420
namespace ns_BSTHashMapBase_QContainsKey_CombatBehaviorFindAttackLocation {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl_CombatBehaviorFindAttackLocation(void*);

void BSTHashMapBase_QContainsKey_CombatBehaviorFindAttackLocation(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl_CombatBehaviorFindAttackLocation(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_QContainsKey_CombatBehaviorFindAttackLocation

// @f4 0x141115430
namespace ns_BSTScatterTableKernel_QContainsKey_CombatBehaviorFindAttackLocation {
struct Entry { uint32_t key; char pad[0x2c]; Entry* next; };

struct Table {
    uint8_t pad0[4];
    uint32_t capacity;
    uint8_t pad8[8];
    Entry* sentinel;

    __forceinline Entry* find(const Entry* entries, uint32_t hash, const uint32_t& key) const
    {
        Entry* result = 0;
        if (entries) {
            Entry* entry = (Entry*)&entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) { result = entry; break; }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }
};

bool BSTScatterTableKernel_QContainsKey_CombatBehaviorFindAttackLocation(Table* table, const Entry* entries, uint32_t hash, const uint32_t& key) { return table->find(entries, hash, key) ? true : false; }
}   // namespace ns_BSTScatterTableKernel_QContainsKey_CombatBehaviorFindAttackLocation

// @f4 0x141115480
namespace ns_BSTScatterTableBase_QContainsKeyImpl_CombatBehaviorFindAttackLocation {
struct HashEntry
{
    uint32_t key;                     // 0x00
    char pad04[0x2c];
    HashEntry* next;        // 0x30: null when the slot is empty
};

struct HashTable
{
    uint32_t pad00;
    uint32_t capacity;                // 0x04: power of two
    char pad08[0x8];
    HashEntry* sentinel;    // 0x10: end of a chain
    char pad18[0x8];
    HashEntry* entries;     // 0x20
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);

static inline HashEntry* Find(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key)
{
    HashEntry* result = 0;
    if (entries)
    {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

// True when the table holds an entry for the key.
bool BSTScatterTableBase_QContainsKeyImpl_CombatBehaviorFindAttackLocation(HashTable* table, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *key, 0);
    HashEntry* entry = Find(table, table->entries, hash, key);
    return entry ? true : false;
}
}   // namespace ns_BSTScatterTableBase_QContainsKeyImpl_CombatBehaviorFindAttackLocation

// @f4 0x141115550
namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorFindAttackLocation {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSTSingletonImplicit_instance_CombatBehaviorFindAttackLocation();

// BSTArray<T> with the heap allocator.  src: shared header layout
struct SingletonArray {
    SingletonArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// one-time initialization state: 0 = not started, 1 = in progress, 2 = done; shared between threads.  src: reasoned
extern volatile long BSTSingletonImplicit_initBarrier_34;
extern uint32_t BSTSingletonImplicit_local_static_guard_40;
extern SingletonArray BSTSingletonImplicit_instance_34;

// src: reasoned name (thread-safe accessor of a function-static BSTArray singleton)
SingletonArray* GetSingletonArray()
{
    long state = BSTSingletonImplicit_initBarrier_34;
    if (state != 2) {
        state = _InterlockedCompareExchange(&BSTSingletonImplicit_initBarrier_34, 1, 0);
        if (state == 1) {
            uint32_t spins = 0;
            do {
                Sleep(spins < 10000 ? (++spins, 0) : 1);
                state = BSTSingletonImplicit_initBarrier_34;
            } while (state == 1);
        }
    }
    if (!(BSTSingletonImplicit_local_static_guard_40 & 1)) {
        BSTSingletonImplicit_local_static_guard_40 |= 1;
        BSTSingletonImplicit_instance_34.SingletonArray::SingletonArray();
        atexit_atonexit(atexit_BSTSingletonImplicit_instance_CombatBehaviorFindAttackLocation);
    }
    if (state == 0) {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_34 = 2;
    }
    return &BSTSingletonImplicit_instance_34;
}
}   // namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorFindAttackLocation

// @f4 0x1411156d0
namespace ns_CombatPathRequest_Queue_CombatBehaviorFindAttackLocation {
struct Ref {
    virtual void Destroy(int);
    volatile long refCount;
};
struct SmartPtr {
    Ref* ptr;
    SmartPtr(Ref* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~SmartPtr() {
        Ref* r = ptr;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            r->Destroy(1);
        }
    }
};
extern "C" void* BSTSingletonSDMBase_pinstanceS_112;
extern "C" bool CombatPathManager_QueuePath(void*, void*, const SmartPtr& p);
bool CombatPathRequest_Queue_CombatBehaviorFindAttackLocation(Ref** self, void* arg2) {
    return CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, arg2, SmartPtr(*self));
}
}   // namespace ns_CombatPathRequest_Queue_CombatBehaviorFindAttackLocation

// @f4 0x141115720
namespace ns_CombatPathT_QueueRequest_CombatBehaviorFindAttackLocation {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_112;
}

uint8_t CombatPathT_QueueRequest_CombatBehaviorFindAttackLocation(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 208);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatBehaviorFindAttackLocation

// @f4 0x141115780
namespace ns_CombatPathT_QueueRequest_CombatBehaviorFindAttackLocation_2 {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_112;
}

uint8_t CombatPathT_QueueRequest_CombatBehaviorFindAttackLocation_2(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 152);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatBehaviorFindAttackLocation_2

// @f4 0x1411157e0
namespace ns_CombatPathT_QueueRequest_CombatBehaviorFindAttackLocation_3 {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_112;
}

uint8_t CombatPathT_QueueRequest_CombatBehaviorFindAttackLocation_3(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 120);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatBehaviorFindAttackLocation_3

// @f4 0x141115840
namespace ns_CombatPathT_QueueRequest_CombatBehaviorFindAttackLocation_4 {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_112;
}

uint8_t CombatPathT_QueueRequest_CombatBehaviorFindAttackLocation_4(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 64);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatBehaviorFindAttackLocation_4

// @f4 0x1411158a0
namespace ns_BSTScatterTableBase_Rehash_CombatBehaviorFindAttackLocation {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_CombatBehaviorFindAttackLocation
{
    unsigned int key;
    unsigned int pad04;
    void* value[5];
    Entry_BSTScatterTableBase_Rehash_CombatBehaviorFindAttackLocation* next;
};

struct Table_BSTScatterTableBase_Rehash_CombatBehaviorFindAttackLocation
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_CombatBehaviorFindAttackLocation* entries;
};

void BSTScatterTableKernel_SetAt_CombatBehaviorFindAttackLocation_2(Table_BSTScatterTableBase_Rehash_CombatBehaviorFindAttackLocation* table, Entry_BSTScatterTableBase_Rehash_CombatBehaviorFindAttackLocation* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_CombatBehaviorFindAttackLocation* source);

void BSTScatterTableBase_Rehash_CombatBehaviorFindAttackLocation(Table_BSTScatterTableBase_Rehash_CombatBehaviorFindAttackLocation* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_CombatBehaviorFindAttackLocation* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_CombatBehaviorFindAttackLocation* entries = (Entry_BSTScatterTableBase_Rehash_CombatBehaviorFindAttackLocation*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_CombatBehaviorFindAttackLocation), 0, false);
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
        Entry_BSTScatterTableBase_Rehash_CombatBehaviorFindAttackLocation* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_CombatBehaviorFindAttackLocation_2(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_CombatBehaviorFindAttackLocation

// @f4 0x141115a10
namespace ns_CombatBehaviorTreeCreateContextNode_SaveGame_CombatBehaviorFindAttackLocation {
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
void CombatStaticBlackboard_SaveGame_CombatBehaviorFindAttackLocation(void* element, void* arg);

// Resolves the source's element and forwards it.
void CombatBehaviorTreeCreateContextNode_SaveGame_CombatBehaviorFindAttackLocation(void* unused, LookupSource* source, void* arg)
{
    CombatStaticBlackboard_SaveGame_CombatBehaviorFindAttackLocation(static_cast<char*>(source->unk000) + source->unk120, arg);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_SaveGame_CombatBehaviorFindAttackLocation

// @f4 0x141115a30
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorFindAttackLocation {
// src: RTTI (class key)
class BGSSaveGameBuffer {
};

// A save buffer for one form.  src: RTTI
class BGSSaveFormBuffer : public BGSSaveGameBuffer {
};

// src: RTTI (class key)
class BGSLoadGameBuffer;

// class key unknown (no RTTI)
class AITimer {
public:
    // AITimer::SaveGame  // src: modding community (Buffout 4 PDB)
    void AITimer_SaveGame(BGSSaveGameBuffer* buffer);

    uint8_t data[0x8];  // src: reasoned (the gap to the next field)
};

// src: RTTI (class key)
class CombatObject;
// class key unknown (no RTTI)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by id.  src: modding community (Buffout 4 PDB)
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT;

template <>
class CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
public:
    // CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Save  // src: modding community (Buffout 4 PDB)
    static void CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(BGSSaveGameBuffer* buffer, CombatObject* object);
};

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// class key unknown (no RTTI)
class CombatBehaviorFindAllyAttackLocation {
public:
    CombatObject* combatObject00;
    AITimer aiTimer08;
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer);
};

// Saves the current CombatBehaviorFindAllyAttackLocation's state.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAllyAttackLocation>::SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer)
{
    CombatBehaviorFindAllyAttackLocation* object = thread->GetObject<CombatBehaviorFindAllyAttackLocation>();
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(buffer, object->combatObject00);
    object->aiTimer08.AITimer_SaveGame(buffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorFindAttackLocation

// @f4 0x141115a70
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorFindAttackLocation_2 {
extern "C" void CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(void* self, void* value);
extern "C" void AITimer_SaveGame(void* self, void* value);

extern "C" void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorFindAttackLocation(uint8_t* param_rcx, uint8_t* param_rdx, void* param_r8)
{
    uint64_t offset = *reinterpret_cast<uint32_t*>(param_rdx + 0x120);
    uint8_t* base = reinterpret_cast<uint8_t*>(offset + *reinterpret_cast<uint64_t*>(param_rdx));
    void* value = *reinterpret_cast<void**>(base);
    CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(param_r8, value);
    void* value2 = *reinterpret_cast<void**>(base + 8);
    CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(param_r8, value2);
    AITimer_SaveGame(base + 0x10, param_r8);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorFindAttackLocation_2

// @f4 0x141115ac0
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorFindAttackLocation_3 {
// src: RTTI (class key)
class BGSSaveGameBuffer {
};

// A save buffer for one form.  src: RTTI
class BGSSaveFormBuffer : public BGSSaveGameBuffer {
};

// src: RTTI (class key)
class BGSLoadGameBuffer;

// class key unknown (no RTTI)
class AITimer {
public:
    // AITimer::SaveGame  // src: modding community (Buffout 4 PDB)
    void AITimer_SaveGame(BGSSaveGameBuffer* buffer);

    uint8_t data[0x8];  // src: reasoned (the gap to the next field)
};

// src: RTTI (class key)
class CombatObject;
// class key unknown (no RTTI)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by id.  src: modding community (Buffout 4 PDB)
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT;

template <>
class CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
public:
    // CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Save  // src: modding community (Buffout 4 PDB)
    static void CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(BGSSaveGameBuffer* buffer, CombatObject* object);
};

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// class key unknown (no RTTI)
class CombatBehaviorFindHoldPositionAttackLocation {
public:
    CombatObject* combatObject00;
    AITimer aiTimer08;
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer);
};

// Saves the current CombatBehaviorFindHoldPositionAttackLocation's state.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindHoldPositionAttackLocation>::SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer)
{
    CombatBehaviorFindHoldPositionAttackLocation* object = thread->GetObject<CombatBehaviorFindHoldPositionAttackLocation>();
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(buffer, object->combatObject00);
    object->aiTimer08.AITimer_SaveGame(buffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorFindAttackLocation_3

// @f4 0x141115b00
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorFindAttackLocation_4 {
// Serialization helpers used by combat behavior tree nodes.
void CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(void* writer, void* object);
void AITimer_SaveGame(float* value, void* writer);

// The three fields of a find-lateral-attack-location result that the tree reports.
struct LateralAttackLocationRecord {
    void* first;
    void* second;
    float lateral[2];
};

// A behavior node's data table: the base address of its records and the offset of
// the active record.
struct BehaviorNodeData {
    void* records;
    uint8_t padding[0x118];
    uint32_t activeOffset;
};

// src: RTTI (virtual slot 6 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindLateralAttackLocation>).
// Reports the two linked objects and the lateral offset of the chosen attack location.
void CombatBehaviorFindLateralAttackLocation_ReportLocation(void* self, BehaviorNodeData* data, void* writer)
{
    LateralAttackLocationRecord* record = (LateralAttackLocationRecord*)((char*)data->records + data->activeOffset);
    CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(writer, record->first);
    CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(writer, record->second);
    AITimer_SaveGame(record->lateral, writer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorFindAttackLocation_4

// @f4 0x141115b50
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorFindAttackLocation_5 {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorFindAttackLocation_2()
{
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorFindAttackLocation_5

// @f4 0x141115b60
namespace ns_CombatPathRequest_SaveGame_CombatBehaviorFindAttackLocation {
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
void CombatPathRequest_SaveGame_CombatBehaviorFindAttackLocation(Holder* holder)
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
}   // namespace ns_CombatPathRequest_SaveGame_CombatBehaviorFindAttackLocation

// @f4 0x141115c60
namespace ns_CombatPathT_SaveGame_CombatBehaviorFindAttackLocation {
// External engine routines, named by their addresses in the executable.
extern "C" {
void CombatSharedPathT_CombatCoveredPath_SaveGame(void* self, void* request);
void CombatPathRequestGeneric_SaveGame_CombatBehaviorFindAttackLocation(void* sharedPath, void* request);
void CombatPathDestinationLocation_SaveGame(void* coveredData, void* request);
void PathingStreamSaveGame_ctor(void* stream, void* request);
void PathingStreamSaveGame_dtor(void* stream);
bool CombatPathManager_GetPath_CombatPath(void* manager, void* path, void* out);
void BSPathingSolution_dtor(void* object);
void MemoryManager_UpdateInitState(void* tracker, void* node);
void MemoryManager_Deallocate(void* tracker, void* object, void* tag);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern int MemoryManager_Instance_uiinitFence;
extern void* MemoryManager_Instance_cbuffer;
}

// A reference-counted path object. The counter lives in the object itself.
struct PathObject {
    volatile long refCount;
};

// A stream that serializes a path. The vtable is installed by PathingStreamSaveGame_ctor;
// slot 13 (offset 0x68) writes a path handle into the stream.
struct PathingStreamSaveGame {
    virtual void slot00() = 0;
    virtual void slot01() = 0;
    virtual void slot02() = 0;
    virtual void slot03() = 0;
    virtual void slot04() = 0;
    virtual void slot05() = 0;
    virtual void slot06() = 0;
    virtual void slot07() = 0;
    virtual void slot08() = 0;
    virtual void slot09() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void slot12() = 0;
    virtual void Write(void* out) = 0;

    void* request;
};

struct StreamStorage {
    void* vtable;
    void* request;
};

// Combat path object (RTTI owner of this virtual slot). Stand-in fields keep
// the layout of the members this method touches.
struct CombatPath {
    int unk000;
    int unk004;
    int unk008;
    int unk00C;
    int unk010;
    int unk014;
    int unk018;
    int unk01C;
    int unk020;
    int unk024;
    int unk028;
    int unk02C;
    int unk030;
    int unk034;
    int unk038;
    int unk03C;
    int unk040;
    int unk044;
    int unk048;
    int unk04C;
    int unk050;
    int unk054;
    int unk058;
    int unk05C;
    int unk060;
    int unk064;
    int unk068;
    int unk06C;
    int unk070;
    int unk074;
    int unk078;
    int unk07C;
    int unk080;
    int unk084;
    int unk088;
    int unk08C;
    int unk090;
    int unk094;
    int unk098;
    int unk09C;
    int unk0A0;
    int unk0A4;
    int unk0A8;
    int unk0AC;
    int unk0B0;
    int unk0B4;
    int m_state;                 // 0xb8
    int unk0BC;
    int unk0C0;
    int unk0C4;
    int unk0C8;
    int unk0CC;
    void* m_sharedPath;          // 0xd0
    int unk0D8;
    int unk0DC;
    int unk0E0;
    int unk0E4;
    int unk0E8;
    int unk0EC;
    int unk0F0;
    int unk0F4;
    int unk0F8;
    int unk0FC;
    int unk100;
    int unk104;
    int unk108;
    int unk10C;
    int unk110;
    int unk114;
    int unk118;
    int unk11C;
    int unk120;
    int unk124;
    int unk128;
    int unk12C;
    int unk130;
    int unk134;
    int unk138;
    int unk13C;
    int unk140;
    int unk144;
    int unk148;
    int unk14C;
    int unk150;
    int unk154;
    int unk158;
    int unk15C;
    int unk160;
    int unk164;
    int unk168;
    int unk16C;
    int unk170;
    int unk174;
    int unk178;
    int unk17C;
    int unk180;
    int unk184;
    void* m_coveredData;         // 0x188

    void WritePath(void* request);
};

// src: RTTI (CombatPathT owner, virtual slot 3); reasoned name.
void CombatPath::WritePath(void* request) {
    CombatSharedPathT_CombatCoveredPath_SaveGame(this, request);
    CombatPathRequestGeneric_SaveGame_CombatBehaviorFindAttackLocation(&m_sharedPath, request);
    CombatPathDestinationLocation_SaveGame(&m_coveredData, request);

    if (m_state == 8) {
        StreamStorage storage;
        PathingStreamSaveGame_ctor(&storage, request);

        PathObject* out = 0;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, this, &out);

        PathingStreamSaveGame& stream = *reinterpret_cast<PathingStreamSaveGame*>(&storage);
        stream.Write(&out);

        PathObject* p = out;
        if (p != 0 && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, 0);
        }
        PathingStreamSaveGame_dtor(&storage);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatBehaviorFindAttackLocation

// @f4 0x141115d40
namespace ns_CombatPathT_SaveGame_CombatBehaviorFindAttackLocation_2 {
extern "C" {
void CombatSharedPathT_CombatPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatBehaviorFindAttackLocation(void* p, void* arg);
void CombatPathDestinationLocation_SaveGame(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatBehaviorFindAttackLocation(uint8_t* self, void* arg)
{
    CombatSharedPathT_CombatPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame_CombatBehaviorFindAttackLocation(self + 152, arg);
    CombatPathDestinationLocation_SaveGame(self + 336, arg);
    if (*reinterpret_cast<uint32_t*>(self + 128) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatBehaviorFindAttackLocation_2

// @f4 0x141115e20
namespace ns_CombatPathT_SaveGame_CombatBehaviorFindAttackLocation_3 {
extern "C" {
void CombatCoveredPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatBehaviorFindAttackLocation(void* p, void* arg);
void CombatPathDestinationLocation_SaveGame(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatBehaviorFindAttackLocation_2(uint8_t* self, void* arg)
{
    CombatCoveredPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame_CombatBehaviorFindAttackLocation(self + 120, arg);
    CombatPathDestinationLocation_SaveGame(self + 304, arg);
    if (*reinterpret_cast<uint32_t*>(self + 64) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatBehaviorFindAttackLocation_3

// @f4 0x141115ef0
namespace ns_CombatPathT_SaveGame_CombatBehaviorFindAttackLocation_4 {
extern "C" {
void CombatPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatBehaviorFindAttackLocation(void* p, void* arg);
void CombatPathDestinationLocation_SaveGame(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatBehaviorFindAttackLocation_3(uint8_t* self, void* arg)
{
    CombatPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame_CombatBehaviorFindAttackLocation(self + 64, arg);
    CombatPathDestinationLocation_SaveGame(self + 248, arg);
    if (*reinterpret_cast<uint32_t*>(self + 20) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatBehaviorFindAttackLocation_4

// @f4 0x141115fc0
namespace ns_CombatPathingRequestGeneric_SaveGame_CombatBehaviorFindAttackLocation {
struct Object;

struct Member198_Object
{
	char data[0x8];
};

struct Member1a0_Object
{
	char data[0x60];
};

struct Member200_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x190];
	unsigned __int64 u190;
	Member198_Object k198;
	Member1a0_Object k1a0;
	Member200_Object k200;
};

void CombatPathingRequest_SaveGame();
void CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(unsigned __int64, unsigned __int64);
void CombatRange_SaveGame(void*, unsigned __int64);
void CombatPathingSearchPolicyStandard_SaveGame(void*, unsigned __int64);

void CombatPathingRequestGeneric_SaveGame_CombatBehaviorFindAttackLocation(Object* apThis, unsigned __int64 auiArg1)
{
	CombatPathingRequest_SaveGame();
	CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(auiArg1, apThis->u190);
	CombatRange_SaveGame(&apThis->k198, auiArg1);
	CombatRange_SaveGame(&apThis->k1a0, auiArg1);
	CombatPathingSearchPolicyStandard_SaveGame(&apThis->k200, auiArg1);
}
}   // namespace ns_CombatPathingRequestGeneric_SaveGame_CombatBehaviorFindAttackLocation
