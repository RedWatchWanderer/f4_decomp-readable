// Functions of gamebryo/corelibs/nianimation/NiControllerManager in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include <new>
#include <string.h>
#include "NiPoint3.h"
#include <cstdint>
#include <float.h>
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x141c0c090
namespace ns_NiControllerManager_CreateClone {
// The per-thread scratch flag at TLS offset 0x9c0.  src: reasoned name (TLS family)
extern "C" __declspec(thread) int32_t etMemContextS;

extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" int32_t MemoryManager_Instance_uiinitFence;

// Finishes the manager's one-time initialisation.  src: traced callee
extern "C" void MemoryManager_UpdateInitState(void* heap, int32_t* state);

// Constructs the controller manager in the given storage and returns it.  src: RTTI
// (the constructor stores ??_7NiControllerManager@@6B@)
extern "C" void* NiControllerManager_ctor(void* memory);

// Binds the new manager to the owner.  src: traced callee
extern "C" void NiControllerManager_CopyMembers(void* self, void* manager, void* arg);

// Holds the thread flag while the manager is built.  src: reasoned name
struct ThreadFlagGuard {
    int32_t saved;
};

// Creates a controller manager under the thread's busy flag and hands it to the
// owner.  src: reasoned name
void* NiControllerManager_CreateClone(void* self, void* arg)
{
    ThreadFlagGuard guard;
    guard.saved = etMemContextS;
    etMemContextS = 0x74;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* memory = reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Allocate(0xc8, 0, false);
    void* manager = memory ? NiControllerManager_ctor(memory) : NULL;

    NiControllerManager_CopyMembers(self, manager, arg);

    etMemContextS = guard.saved;
    return manager;
}
}   // namespace ns_NiControllerManager_CreateClone

// @f4 0x141c0c150
namespace ns_NiControllerManager_CopyMembers {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
    uint8_t pad58[0x2];
    unsigned short m5a; // +0x5a
    uint8_t pad5c[0x4c];
    unsigned char ma8; // +0xa8
    uint8_t pada9[0x17];
    Object4* mc0; // +0xc0
};

struct Object2
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
    uint8_t pada9[0x17];
    Object6* mc0; // +0xc0
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void* vf26(void*);
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual Object5* vf26(void*);
};

struct Object5
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char str_empty[];
extern unsigned char BSFixedString_QEmptyString_empty[];
void* BSFixedString_ctor_char(void*, void*);
void* NiTimeController_CopyMembers(void*, void*, void*);
void* NiControllerManager_AddSequence(void*, void*, void*, int);
void* atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

void NiControllerManager_CopyMembers(Object* apArg1, Object2* apArg2, void* apArg3)
{
    NiTimeController_CopyMembers(apArg1, apArg2, apArg3);
    apArg2->ma8 = apArg1->ma8;
    int value9 = 0;
    if (0 < apArg1->m5a)
    {
        int cur = 0;
        do
        {
            if ((((void**)apArg1->m50)[(unsigned int)cur]) != 0)
            {
                Object3* sub = (Object3*)(((void**)apArg1->m50)[(unsigned int)cur]);
                void* result2 = sub->vf26(apArg3);
                if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
                {
                    BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
                    BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, str_empty);
                    atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
                }
                NiControllerManager_AddSequence(apArg2, result2, BSFixedString_QEmptyString_empty, 0);
            }
            cur = cur + 1;
        } while (((unsigned int)(cur)) < (unsigned int)apArg1->m5a);
        value9 = cur;
    }
    if (apArg1->mc0 != 0)
    {
        Object5* result6 = (Object5*)apArg1->mc0->vf26(apArg3);
        if ((void*)apArg2->mc0 != (void*)result6)
        {
            Object6* value12 = apArg2->mc0;
            if (result6 != 0)
            {
                void* value11 = apArg2->mc0;
                _InterlockedIncrement((long*)&result6->m8);
                value12 = (Object6*)value11;
            }
            apArg2->mc0 = (Object6*)result6;
            if (value12 != 0)
            {
                long count0 = _InterlockedDecrement((long*)&value12->m8);
                if (count0 == 0)
                {
                    value12->vf1();
                    return;
                }
            }
        }
    }
}
}   // namespace ns_NiControllerManager_CopyMembers

// @f4 0x141c0c270
namespace ns_NiControllerManager_LoadBinary {
uint64_t NiTimeController_LoadBinary();
class DispatchInterface_32 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
uint64_t NiStream_ReadMultipleLinkIDs(uint64_t);
uint64_t NiStream_ResolveLinkID(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_81 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t NiControllerManager_LoadBinary(uint64_t arg1, uint64_t arg2)
{
    uint8_t outputValue1;
    NiTimeController_LoadBinary();
    const uint64_t value261 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult501 = reinterpret_cast<DispatchInterface_32*>(value261)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1), 1);
    *reinterpret_cast<uint64_t*>(value261 + 0x8) = (*reinterpret_cast<const uint64_t*>(value261 + 0x8) + callResult501);
    const uint8_t value601 = outputValue1;
    *reinterpret_cast<uint8_t*>(arg1 + 0xa8) = static_cast<uint8_t>(value601 != 0);
    NiStream_ReadMultipleLinkIDs(arg2);
    const uint64_t callResult821 = NiStream_ResolveLinkID(arg2);
    const uint64_t value871 = *reinterpret_cast<const uint64_t*>(arg1 + 0xc0);
    if (!(value871 == callResult821)) {
        if (!(callResult821 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult821)->value);
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0xc0) = callResult821;
        if (!(value871 == 0)) {
            const uint32_t atomicValue1201 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value871)->value));
            if (!(atomicValue1201 != 0)) {
                const uint64_t value1261 = *reinterpret_cast<const uint64_t*>(value871);
                const uint64_t callResult1291 = reinterpret_cast<DispatchInterface_81*>(value871)->Invoke();
                return callResult1291;
            } else {
                return callResult821;
            }
        } else {
            return callResult821;
        }
    } else {
        return callResult821;
    }
}
}   // namespace ns_NiControllerManager_LoadBinary

// @f4 0x141c0c310
namespace ns_NiControllerManager_LinkObject {
struct Object;

struct Object
{
    uint8_t pad0[0x48];
    unsigned char m48; // +0x48
};

extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char str_empty[];
extern unsigned char BSFixedString_QEmptyString_empty[];
void* BSFixedString_ctor_char(void*, void*);
void* NiTimeController_LinkObject(void*, void*);
void* NiStream_GetObjectFromLinkID(void*);
int NiStream_GetNumberOfLinkIDs(void*);
void* NiControllerManager_AddSequence(void*, void*, void*, int);
void* NiTArray_SetSize_NiControllerSequence(void*, int);
void* atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

void NiControllerManager_LinkObject(Object* apArg1, void* apArg2)
{
    NiTimeController_LinkObject(apArg1, apArg2);
    int result2 = NiStream_GetNumberOfLinkIDs(apArg2);
    NiTArray_SetSize_NiControllerSequence(&apArg1->m48, result2);
    unsigned __int64 value9 = result2;
    if (result2 != 0)
    {
        unsigned __int64 cur = (unsigned int)result2;
        void* result4;
        do
        {
            result4 = NiStream_GetObjectFromLinkID(apArg2);
            if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
            {
                BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
                BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, str_empty);
                atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
            }
            NiControllerManager_AddSequence(apArg1, result4, BSFixedString_QEmptyString_empty, 0);
            cur = cur - 1;
        } while ((cur) != 0);
        value9 = cur;
    }
}
}   // namespace ns_NiControllerManager_LinkObject

// @f4 0x141c0c590
namespace ns_NiControllerManager_SaveBinary {
// Binary output stream; the position advances by what each write reports.
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual uint64_t DoWrite(const void* buffer, uint32_t bytes);

    void Write(const void* buffer, uint32_t bytes) { position += DoWrite(buffer, bytes); }

    uint64_t position;  // 0x08
};

class NiObject;

// Serialisation stream.
class NiStream
{
public:
    virtual ~NiStream();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void SaveLinkID(NiObject* object);

    uint8_t pad008[0x398];
    NiBinaryStream* output;  // 0x3a0
};

// Controller that runs animation sequences.
class NiControllerManager
{
public:
    void SaveBinary(NiStream& stream);

    uint8_t pad00[0x50];
    NiObject** sequences;     // 0x50
    uint8_t pad58[2];
    uint16_t sequenceCount;   // 0x5a
    uint8_t pad5c[0x4c];
    bool cumulative;          // 0xa8
    uint8_t pada9[0x17];
    NiObject* objectPalette;  // 0xc0
};

void NiTimeController_SaveBinary(NiControllerManager* manager, NiStream& stream);

// Saves the base controller, the cumulative flag, the sequence links and the object palette link.
void NiControllerManager::SaveBinary(NiStream& stream)
{
    NiTimeController_SaveBinary(this, stream);
    bool saveCumulative = cumulative;
    stream.output->Write(&saveCumulative, 1);
    uint32_t count = sequenceCount;
    stream.output->Write(&count, 4);
    for (uint32_t i = 0; i < count; ++i)
    {
        if (sequences[i])
            stream.SaveLinkID(sequences[i]);
    }
    stream.SaveLinkID(objectPalette);
}
}   // namespace ns_NiControllerManager_SaveBinary

// @f4 0x141c0c860
namespace ns_NiControllerManager_CreateObject {
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* NiControllerManager_ctor(void* obj);
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);

struct AutoTag {
    uint32_t prev;

    AutoTag(uint32_t v)
    {
        prev = etMemContextS;
        etMemContextS = v;
    }

    ~AutoTag()
    {
        etMemContextS = prev;
    }
};

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

// Allocates and constructs a 0xc8-byte object under TLS tag 0x74.
// src: reasoned name
void* AllocWithTag()
{
    AutoTag guard(0x74);
    void* obj = MemoryManager_Allocate(GetMemMgr(), 0xc8, 0, false);
    if (obj) {
        return NiControllerManager_ctor(obj);
    }
    return 0;
}
}   // namespace ns_NiControllerManager_CreateObject

// @f4 0x141c0cc40
namespace ns_NiControllerManager_Update {
// src: PC_PDB_2019 0x141c0cc40 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)
class NiCamera;

// src: PDB 1.10.155 (members)
class NiUpdateData
{
public:
    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

// src: PDB 1.10.155 (member, GetBit)
template <class T, class Owner>
class NiTFlags
{
public:
    bool GetBit(T uMask) const { return (Flags & uMask) != 0; }

    T Flags;
};

// src: PDB 1.10.155 (members, GetSize, GetAt, RemoveAt): an unordered set, removal moves the last item into the gap
template <class T>
class NiTPrimitiveSet
{
public:
    unsigned int GetSize() const { return m_uiUsed; }
    T GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }
    void RemoveAt(unsigned int uiIndex) { m_pBase[uiIndex] = m_pBase[--m_uiUsed]; }

private:
    T* m_pBase;
    unsigned int m_uiAlloced;
    unsigned int m_uiUsed;
};

// src: PDB 1.10.155 (members, the virtual destructor, Update, GetActive)
class NiTimeController
{
public:
    virtual ~NiTimeController();
    virtual void Update(NiUpdateData& UpdateData);

    // 0x0008: the flag for an active controller
    bool GetActive() const { return m_uFlags.GetBit(0x0008); }

protected:
    uint8_t unknown008[0x8];
    NiTFlags<unsigned short, NiTimeController> m_uFlags;
    uint8_t unknown012[0x4E];
};

// src: PDB 1.10.155 (members, the animation states with their literal values, GetState, Update)
class NiControllerSequence
{
public:
    enum AnimState
    {
        INACTIVE = 0,
        ANIMATING = 1,
        EASEIN = 2,
        EASEOUT = 3,
        TRANSSOURCE = 4,
        TRANSDEST = 5,
        MORPHSOURCE = 6
    };

    AnimState GetState() const { return m_eState; }
    void Update(float fTime, bool bUpdateInterpolators);

private:
    uint8_t unknown000[0x68];
    AnimState m_eState;
};

// src: PDB 1.10.155 (base, member, Update and its parameter)
class NiControllerManager : public NiTimeController
{
public:
    virtual void Update(NiUpdateData& UpdateData);

private:
    NiTPrimitiveSet<NiControllerSequence*> m_kActiveSequences;
};

// Updates every active sequence at the frame's time and drops the ones that have finished. Nothing while the manager
// itself is inactive.
void NiControllerManager::Update(NiUpdateData& UpdateData)
{
    if (!GetActive())
    {
        return;
    }

    for (unsigned int i = 0; i < m_kActiveSequences.GetSize(); i++)
    {
        NiControllerSequence* sequence = m_kActiveSequences.GetAt(i);
        sequence->Update(UpdateData.fTime, true);

        if (sequence->GetState() == NiControllerSequence::INACTIVE)
        {
            // the last sequence moves into this slot: look at it again
            m_kActiveSequences.RemoveAt(i);
            i--;
        }
    }
}
}   // namespace ns_NiControllerManager_Update

// @f4 0x141c0d570
namespace ns_NiControllerManager_RemoveSequence_BSFixedString {
struct Arg1;
struct Object;
struct Arg2;
class Type3_0;

void BSCRC32_GenerateCRC_uint64(unsigned int*, unsigned __int64, unsigned int);

struct HashEntry0
{
	unsigned __int64 key;
	unsigned __int64 value;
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

__forceinline HashIter0 Find(HashTable0& aTable, const unsigned __int64& arKey)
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

__forceinline bool Get(HashTable0& aTable, const unsigned __int64& arKey, unsigned __int64& arValue)
{
	HashIter0 it = Find(aTable, arKey);
	HashIter0 end = { 0 };
	const bool found = it != end;
	if (found)
		arValue = it->value;
	return found;
}

struct Arg1
{
	unsigned __int64 u0;
};

#pragma pack(push, 1)
struct Object
{
	char pad00[0x70];
	HashTable0 k70;
};
#pragma pack(pop)

struct Arg2
{
	Type3_0* p0;
};

class Type3_0
{

public:
	virtual void V0();
	virtual void V1();
	volatile long u8;
};

void NiControllerManager_RemoveSequence_NiPointer(Object*, unsigned __int64, Arg2*);

void NiControllerManager_RemoveSequence_BSFixedString(Object* apThis, Arg1* apArg1, Arg2* apArg2)
{
	unsigned __int64 hv0;
	bool r0 = Get(apThis->k70, apArg1->u0, hv0);
	if (r0)
	{
	NiControllerManager_RemoveSequence_NiPointer(apThis, hv0, apArg2);
	return;
	}
	Type3_0* v0 = (Type3_0*)apArg2->p0;
	if (v0)
	{
	apArg2->p0 = 0;
	if (!_InterlockedDecrement(&v0->u8))
	{
	v0->V1();
	}
	}
}
}   // namespace ns_NiControllerManager_RemoveSequence_BSFixedString

// @f4 0x141c0d640
namespace ns_NiControllerManager_RemoveSequence {
struct NiControllerSequence;

struct NiPointer
{
    NiControllerSequence* m_pObject;
};

struct NiControllerSequence
{
    virtual void vf0();
    virtual void vf1();
    volatile long m_uiRefCount;
};

__declspec(noalias) void NiControllerManager_RemoveSequence_NiPointer(void*, NiControllerSequence*, NiPointer*);

void NiControllerManager_RemoveSequence(void* a1, NiControllerSequence* pkSequence, void* a3)
{
    NiPointer spsequence;
    spsequence.m_pObject = 0;
    NiControllerManager_RemoveSequence_NiPointer(a1, pkSequence, &spsequence);
    if (spsequence.m_pObject)
    {
        if (_InterlockedDecrement(&spsequence.m_pObject->m_uiRefCount) == 0)
        {
            return spsequence.m_pObject->vf1();
        }
    }
}
}   // namespace ns_NiControllerManager_RemoveSequence

// @f4 0x141c0d9a0
namespace ns_NiControllerManager_RemoveAllSequences {
class BSFixedString {
public:
    ~BSFixedString();

    const char* pData;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() {
        long lCount = _InterlockedDecrement(&m_uiRefCount);
        if (lCount == 0) {
            DeleteThis();
        }
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* pObject) {
        T* pOld = m_pObject;
        if (pOld != pObject) {
            if (pObject) {
                pObject->IncRefCount();
            }
            m_pObject = pObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();

    unsigned short GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    void RemoveAll() {
        for (unsigned short i = 0; i < m_usSize; i++) {
            m_pBase[i] = 0;
        }
        m_usSize = 0;
        m_usESize = 0;
    }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTPrimitiveSet {
public:
    T* m_pBase;
    unsigned int m_uiAlloced;
    unsigned int m_uiUsed;
};

struct BSTScatterTableDefaultKVStorage {
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy {
};

template <class Entry>
struct BSTScatterTableHeapAllocator {
    void* pUnknown00;
    Entry* pEntries;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int MinSize>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    // Called on each entry's key and value as it is cleared.
    static void NoOpFunctor(const key_type& aKey, const mapped_type& aValue);

    void Clear() {
        if (Allocator.pEntries) {
            entry_type* pEntry = Allocator.pEntries;
            unsigned int uiCount = uiCapacity;
            while (uiCount--) {
                if (pEntry->pNext) {
                    NoOpFunctor(pEntry->key, pEntry->value);
                    pEntry->pNext = nullptr;
                    pEntry->key.~key_type();
                }
                ++pEntry;
            }
        } else {
            uiCapacity = 0;
        }
        uiFree = uiCapacity;
        uiLastFree = uiCapacity;
    }

    void* pUnknown00;
    unsigned int uiUnknown08;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pSentinel;
    typename Traits::allocator_type Allocator;
};

class NiControllerSequence;
class NiControllerManager;
class BSAnimNoteListener;

typedef BSTScatterTableTraits<BSFixedString, NiControllerSequence*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiControllerSequence*, BSTScatterTableDefaultKVStorage> >,
                              8>
    SequenceMapTraits;

class NiControllerSequence : public NiObject {
public:
    void ClearTargets();
    void SetOwner(NiControllerManager* pkOwner) { m_pkOwner = pkOwner; }

    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    NiControllerManager* m_pkOwner;    // +0x60
};

class NiTimeController : public NiObject {
public:
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
};

class NiControllerManager : public NiTimeController {
public:
    void RemoveAllSequences();

    NiTObjectArray<NiPointer<NiControllerSequence> > m_kSequenceArray;      // +0x48
    NiTPrimitiveSet<NiControllerSequence*> m_kActiveSequences;             // +0x60
    BSTScatterTableKernel<SequenceMapTraits> m_kStringMap;                  // +0x70
    BSAnimNoteListener* pListener;                                         // +0xa0
    bool m_bCumulative;                                                    // +0xa8
};

// src: PC_PDB_2019 0x141c0d9a0
void NiControllerManager::RemoveAllSequences()
{
    for (unsigned int ui = 0; ui < m_kSequenceArray.GetSize(); ui++) {
        NiControllerSequence* pkSequence = m_kSequenceArray.GetAt(ui);
        if (pkSequence) {
            pkSequence->ClearTargets();
            pkSequence->SetOwner(nullptr);
        }
    }
    m_kSequenceArray.RemoveAll();
    m_kStringMap.Clear();
}
}   // namespace ns_NiControllerManager_RemoveAllSequences

// @f4 0x141c0da90
namespace ns_NiControllerManager_DeactivateSequenceAndRemoveFromActive {
class NiControllerSequence
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual bool Deactivate(float afEaseOutTime, bool abTransition);
};

template <class T>
class NiTPrimitiveSet
{
public:
    T* m_pBase;
    unsigned int m_uiAlloced;
    unsigned int m_uiUsed;
    unsigned int m_uiGrowBy;

    unsigned int GetSize() const { return m_uiUsed; }
    T GetAt(unsigned int i) const { return m_pBase[i]; }
    void SetAt(unsigned int i, const T& e) { m_pBase[i] = e; }
    void RemoveAtAndFill(unsigned int i)
    {
        --m_uiUsed;
        m_pBase[i] = m_pBase[m_uiUsed];
    }
};

class NiControllerManager
{
public:
    char pad00[0x60];
    NiTPrimitiveSet<NiControllerSequence*> m_kActiveSequences;     // 0x60

    bool DeactivateSequenceAndRemoveFromActive(NiControllerSequence* apSequence);
};

// src: PC_PDB_2019 0x141c0da90
bool NiControllerManager::DeactivateSequenceAndRemoveFromActive(NiControllerSequence* apSequence)
{
    bool bRemoved = false;
    if (apSequence->Deactivate(0.0f, false))
    {
        for (unsigned int i = 0; i < m_kActiveSequences.GetSize() && !bRemoved; i++)
        {
            if (m_kActiveSequences.GetAt(i) == apSequence)
            {
                m_kActiveSequences.RemoveAtAndFill(i);
                bRemoved = true;
            }
        }
    }
    return bRemoved;
}
}   // namespace ns_NiControllerManager_DeactivateSequenceAndRemoveFromActive

// @f4 0x141c0db10
namespace ns_NiControllerManager_CrossFade_BSFixedString {
class BSFixedString {
public:
    const char* QString() const;
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    void* pData;
};

namespace BSCRC32 {
void GenerateCRC(uint32_t& aruiCRC, unsigned __int64 auiData, uint32_t auiSeed);
}

class NiObjectNET;
class NiControllerSequence;

class NiTimeController : public NiObject {
public:
    unsigned short m_uFlags;
    float m_fFrequency;
    float m_fPhase;
    float m_fLoKeyTime;
    float m_fHiKeyTime;
    float m_fStartTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fScaledTime;
    NiObjectNET* m_pkTarget;
    void* m_spNext;
};

// Q14: layout stand-in for NiTObjectArray<NiPointer<NiControllerSequence> > (not used by this function)
struct NiControllerSequenceArray {
    void* vtbl;
    NiControllerSequence** m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

struct BSTScatterTableDefaultKVStorage;
template <class K>
struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    K kKey;
    V kValue;
    BSTScatterTableEntry* pNext;
};
template <class Entry>
struct BSTScatterTableHeapAllocator;
template <class K, class V, class Storage, class Hash, class Allocator, int N>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, Storage> entry_type;
};

// Q14: stand-in for the table's hash policy. It reads the key object itself as a 64-bit value (not the string's
// member): only this form gives the original's stack slots for the three hash temporaries
inline uint32_t HashKey(const BSFixedString& arKey)
{
    uint32_t uiCRC;
    BSCRC32::GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&arKey), 0);
    return uiCRC;
}

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    entry_type* GetAt(entry_type* apEntries, uint32_t auiHash, const key_type& arKey) const
    {
        entry_type* pFound = 0;
        if (apEntries) {
            entry_type* pEntry = &apEntries[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->kKey == arKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    const entry_type* pSentinel;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    bool GetAtImpl(const key_type& arKey, mapped_type& arValue) const
    {
        const entry_type* pEntry = this->GetAt(pEntries, HashKey(arKey), arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->kValue;
        return bFound;
    }

    void* unk18;
    entry_type* pEntries;
};

// Q14: stand-in for BSTHashMap, with only the call this function has inline
template <class K, class V>
class BSTHashMap {
public:
    typedef BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> >
        table_type;

    bool GetAt(const K& arKey, V& arValue) const { return kTable.GetAtImpl(arKey, arValue); }

    void* unk00;
    table_type kTable;
};

class NiControllerManager : public NiTimeController {
public:
    bool CrossFade(const BSFixedString& kSourceSequenceName, const BSFixedString& kDestSequenceName, float fDuration, int iPriority,
        bool bStartOver, float fWeight, const BSFixedString& kTimeSyncSeqName);
    bool CrossFade(NiControllerSequence* pkSourceSequence, NiControllerSequence* pkDestSequence, float fDuration, int iPriority,
        bool bStartOver, float fWeight, NiControllerSequence* pkTimeSyncSeq);

    NiControllerSequenceArray m_kSequenceArray;
    void* m_kActiveSequencesBase;
    unsigned int m_kActiveSequencesAlloced;
    unsigned int m_kActiveSequencesUsed;
    BSTHashMap<BSFixedString, NiControllerSequence*> m_kStringMap;
};

// src: PC_PDB_2019 0x141c0db10
bool NiControllerManager::CrossFade(const BSFixedString& kSourceSequenceName, const BSFixedString& kDestSequenceName, float fDuration, int iPriority,
    bool bStartOver, float fWeight, const BSFixedString& kTimeSyncSeqName)
{
    NiControllerSequence* pkSourceSequence;
    if (m_kStringMap.GetAt(kSourceSequenceName, pkSourceSequence)) {
        NiControllerSequence* pkDestSequence;
        if (m_kStringMap.GetAt(kDestSequenceName, pkDestSequence)) {
            if (kTimeSyncSeqName.QString()) {
                NiControllerSequence* pkTimeSyncSeq;
                if (!m_kStringMap.GetAt(kTimeSyncSeqName, pkTimeSyncSeq))
                    return false;
                return CrossFade(pkSourceSequence, pkDestSequence, fDuration, iPriority, bStartOver, fWeight, pkTimeSyncSeq);
            }
            return CrossFade(pkSourceSequence, pkDestSequence, fDuration, iPriority, bStartOver, fWeight, 0);
        }
    }
    return false;
}
}   // namespace ns_NiControllerManager_CrossFade_BSFixedString

// @f4 0x141c0dd10
namespace ns_NiControllerManager_CrossFade_NiControllerSequence {
struct NiControllerSequence;
struct Entry;
struct NiControllerManager;

struct NiControllerSequence
{
    virtual void unknown000();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknownVirtual068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140(float, int);

    uint8_t unknown008[0x60];
    int unknown068;
};

struct Entry
{
    uint8_t unknown000[0x68];
    int unknown068;
};

struct NiControllerManager
{
    bool CrossFade(NiControllerSequence*, Entry*, float, int, bool, float, void*);

};

bool NiControllerSequence_Activate(Entry*, char, bool, float, float, void*, bool);  // NiControllerSequence::Activate (src: PDB 1.10.155)

// src: PDB 1.10.155 (function name, parameter names, class names)
bool NiControllerManager::CrossFade(NiControllerSequence* sourceSequence, Entry* destSequence, float duration, int priority, bool startOver, float weight, void* timeSyncSeq)
{
    bool flag;

    if (sourceSequence->unknown068 != 0 && destSequence->unknown068 == 0)
    {
        sourceSequence->unknown140(duration, 0);
        flag = NiControllerSequence_Activate(destSequence, (char)priority, startOver, weight, duration, timeSyncSeq, false);
        return flag;
    }
    return false;
}
}   // namespace ns_NiControllerManager_CrossFade_NiControllerSequence

// @f4 0x141c0dda0
namespace ns_NiControllerManager_BlendFromSequence {
// src: PC_PDB_2019 0x141c0dda0 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts; the hash map's types and members)

// src: PDB 1.10.155 (member, QString)
struct BSStringPool
{
    struct Entry;
};

class BSFixedString
{
public:
    const char* QString() const;
    bool operator==(const BSFixedString& aOther) const { return pData == aOther.pData; }

    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (function and parameter names)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

// src: PDB 1.10.155 (the scatter table's types, members, methods and their parameters): a string's hash is the CRC of
// the string object's eight bytes (its pool entry's address) read as one integer. Read this way, through the
// key's address, the policy is exact at the game's own copy of this function (0x140004470); read through the
// member it is not (the checksum then lands in the key's home slot).
template <class KeyType>
struct BSTScatterTableDefaultHashPolicy;

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int Hash(const BSFixedString& aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aKey), 0);
        return uiCRC;
    }
};

template <class KeyType, class StoredType>
struct BSTScatterTableEntry
{
    const KeyType& QKey() const { return key; }
    const StoredType& QValue() const { return value; }

    KeyType key;
    StoredType value;
    BSTScatterTableEntry* pNext;
};

template <class KeyType, class StoredType>
class BSTScatterTableKernel : public BSTScatterTableDefaultHashPolicy<KeyType>
{
public:
    typedef BSTScatterTableEntry<KeyType, StoredType> Entry;

    unsigned int HashToIndex(unsigned int auiHashValue) const { return auiHashValue & (uiSize - 1); }
    const Entry* HashToEntry(const Entry* apTable, unsigned int auiHashValue) const
    {
        return &apTable[HashToIndex(auiHashValue)];
    }

    // the entry of aKey: its slot's chain is walked to the terminator; an empty slot has no next entry
    const Entry* GetAt(const Entry* apTable, unsigned int aHashValue, const KeyType& aKey) const
    {
        const Entry* presult = 0;
        if (apTable) {
            const Entry* pentry = HashToEntry(apTable, aHashValue);
            if (pentry && pentry->pNext) {
                do {
                    if (pentry->QKey() == aKey) {
                        presult = pentry;
                        break;
                    }
                    pentry = pentry->pNext;
                } while (pentry && pentry != pTerminator);
            }
        }
        return presult;
    }

    uint8_t unknown000[0x4];
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
};

template <class KeyType, class StoredType>
class BSTScatterTableBase : public BSTScatterTableKernel<KeyType, StoredType>
{
public:
    bool GetAtImpl(const KeyType& aKey, StoredType& aValue) const
    {
        const typename BSTScatterTableKernel<KeyType, StoredType>::Entry* pentry = this->GetAt(pTable, this->Hash(aKey), aKey);
        bool bfound = pentry != 0;
        if (bfound)
            aValue = pentry->QValue();
        return bfound;
    }

    uint8_t unknown018[0x8];
    typename BSTScatterTableKernel<KeyType, StoredType>::Entry* pTable;
};

template <class KeyType, class StoredType>
struct BSTDefaultScatterTable : public BSTScatterTableBase<KeyType, StoredType>
{
};

template <class KeyType, class StoredType, class Table>
struct BSTHashMapTraits
{
};

template <class Traits, class KeyType, class StoredType, class Table>
class BSTHashMapBase : public Traits, private Table
{
public:
    bool GetAt(const KeyType& aKey, StoredType& aValue) const { return this->GetAtImpl(aKey, aValue); }
};

template <class KeyType, class StoredType, template <class, class> class Table>
class BSTHashMap
    : public BSTHashMapBase<BSTHashMapTraits<KeyType, StoredType, Table<KeyType, StoredType> >, KeyType, StoredType, Table<KeyType, StoredType> >
{
};

class NiControllerSequence;

// src: PDB 1.10.155 (member, both BlendFromSequence overloads and their parameters)
class NiControllerManager
{
public:
    bool BlendFromSequence(const BSFixedString& kSourceSequenceName, const BSFixedString& kDestSequenceName,
        float fDuration, const BSFixedString& kDestTextKey, int iPriority, float fSourceWeight, float fDestWeight,
        const BSFixedString& kTimeSyncSeqName);
    bool BlendFromSequence(NiControllerSequence* pkSourceSequence, NiControllerSequence* pkDestSequence,
        float fDuration, const BSFixedString& kDestTextKey, int iPriority, float fSourceWeight, float fDestWeight,
        NiControllerSequence* pkTimeSyncSeq);

    uint8_t unknown000[0x70];
    BSTHashMap<BSFixedString, NiControllerSequence*, BSTDefaultScatterTable> m_kStringMap;
};

// Blends from one sequence to another, both named; the sequence to keep time with is optional (an empty name).
// Fails when a named sequence is not in the manager.
bool NiControllerManager::BlendFromSequence(const BSFixedString& kSourceSequenceName,
    const BSFixedString& kDestSequenceName, float fDuration, const BSFixedString& kDestTextKey, int iPriority,
    float fSourceWeight, float fDestWeight, const BSFixedString& kTimeSyncSeqName)
{
    NiControllerSequence* pkSourceSequence;
    NiControllerSequence* pkDestSequence;
    if (!m_kStringMap.GetAt(kSourceSequenceName, pkSourceSequence) ||
        !m_kStringMap.GetAt(kDestSequenceName, pkDestSequence))
        return false;

    NiControllerSequence* pkTimeSyncSeq = 0;
    if (kTimeSyncSeqName.QString() && !m_kStringMap.GetAt(kTimeSyncSeqName, pkTimeSyncSeq))
        return false;

    return BlendFromSequence(pkSourceSequence, pkDestSequence, fDuration, kDestTextKey, iPriority, fSourceWeight,
        fDestWeight, pkTimeSyncSeq);
}
}   // namespace ns_NiControllerManager_BlendFromSequence

// @f4 0x141c0e1e0
namespace ns_NiControllerManager_StopBlendFromSequence_BSFixedString {
class NiControllerSequence;
struct SequenceVTable {
    void* reserved[40];
    bool (*Deactivate)(NiControllerSequence*, float, bool);
};
class NiControllerSequence {
public:
    SequenceVTable* vtable;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

struct StringMapEntry
{
    BSFixedString Key;           // +0x00
    NiControllerSequence* Value; // +0x08
    StringMapEntry* pNext;       // +0x10
};

struct StringMap
{
    unsigned int uiPad0;        // +0x00
    unsigned int uiSize;        // +0x04
    unsigned int uiPad8;        // +0x08
    unsigned int uiCapacity;    // +0x0c
    unsigned int uiFree;        // +0x10
    unsigned int uiLastFree;    // +0x14
    StringMapEntry* pSentinel;  // +0x18
    void* pAllocPad;            // +0x20
    StringMapEntry* pEntries;   // +0x28

    bool GetAt(const BSFixedString& kKey, NiControllerSequence*& kValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return GetAtImpl(uiHash, kKey, kValue);
    }

    bool GetAtImpl(unsigned int uiHash, const BSFixedString& kKey,
                   NiControllerSequence*& kValue) const
    {
        StringMapEntry* pFound = nullptr;
        if (pEntries != nullptr)
        {
            StringMapEntry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry != nullptr && pEntry->pNext != nullptr)
            {
                do
                {
                    if (pEntry->Key.pData == kKey.pData)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry != nullptr && pEntry != pSentinel);
            }
        }
        const bool bFound = pFound != nullptr;
        if (bFound)
            kValue = pFound->Value;
        return bFound;
    }

    bool GetAtAligned(const BSFixedString& kKey, NiControllerSequence*& kValue) const
    {
        __declspec(align(16)) unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return GetAtImpl(uiHash, kKey, kValue);
    }
};

class NiControllerManager // src: PC_PDB_2019 0x141c0e1e0
{
public:
    char m_base[0x70];
    StringMap m_kStringMap; // +0x70

    bool StopBlendFromSequence(const BSFixedString& kSourceSequenceName,
                               const BSFixedString& kDestSequenceName, float fEaseOutTime);
};

// src: PC_PDB_2019 0x141c0e1e0
bool NiControllerManager::StopBlendFromSequence(const BSFixedString& kSourceSequenceName,
                                                const BSFixedString& kDestSequenceName,
                                                float fEaseOutTime)
{
    NiControllerSequence* pkSourceSequence;
    if (!m_kStringMap.GetAt(kSourceSequenceName, pkSourceSequence))
        return false;

    NiControllerSequence* pkDestSequence;
    if (!m_kStringMap.GetAtAligned(kDestSequenceName, pkDestSequence))
        return false;

    pkSourceSequence->vtable->Deactivate(pkSourceSequence, fEaseOutTime, true);
    pkDestSequence->vtable->Deactivate(pkDestSequence, fEaseOutTime, true);
    return true;
}
}   // namespace ns_NiControllerManager_StopBlendFromSequence_BSFixedString

// @f4 0x141c0e340
namespace ns_NiControllerManager_StopBlendFromSequence_NiControllerSequence {
class Arg1;
class Arg2;

class Arg1
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40(float, unsigned char);
};

class Arg2
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40(float, unsigned char);
};

unsigned char NiControllerManager_StopBlendFromSequence(void*, Arg1* apArg1, Arg2* apArg2, float afArg3)
{
	apArg1->V40(afArg3, 1);
	apArg2->V40(afArg3, 1);
	return 1;
}
}   // namespace ns_NiControllerManager_StopBlendFromSequence_NiControllerSequence

// @f4 0x141c0e390
namespace ns_NiControllerManager_Morph {
class NiControllerSequence
{
public:
    bool StartMorph(NiControllerSequence* pkDestSequence, float fDuration, int iPriority,
                    float fSourceWeight, float fDestWeight);
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

struct StringMapEntry
{
    BSFixedString Key;           // +0x00
    NiControllerSequence* Value; // +0x08
    StringMapEntry* pNext;       // +0x10
};

// BSTHashMap<BSFixedString, NiControllerSequence *, BSTDefaultScatterTable>
struct StringMap
{
    unsigned int uiPad0;        // +0x00
    unsigned int uiSize;        // +0x04
    unsigned int uiPad8;        // +0x08
    unsigned int uiCapacity;    // +0x0c
    unsigned int uiFree;        // +0x10
    unsigned int uiLastFree;    // +0x14
    StringMapEntry* pSentinel;  // +0x18
    void* pAllocPad;            // +0x20
    StringMapEntry* pEntries;   // +0x28

    bool GetAt(const BSFixedString& kKey, NiControllerSequence*& kValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return GetAtImpl(uiHash, kKey, kValue);
    }

    bool GetAtImpl(unsigned int uiHash, const BSFixedString& kKey,
                   NiControllerSequence*& kValue) const
    {
        StringMapEntry* pFound = nullptr;
        if (pEntries != nullptr)
        {
            StringMapEntry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry != nullptr && pEntry->pNext != nullptr)
            {
                do
                {
                    if (pEntry->Key.pData == kKey.pData)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry != nullptr && pEntry != pSentinel);
            }
        }

        const bool bFound = pFound != nullptr;
        if (bFound)
            kValue = pFound->Value;
        return bFound;
    }

    bool GetAtAligned(const BSFixedString& kKey, NiControllerSequence*& kValue) const
    {
        __declspec(align(16)) unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return GetAtImpl(uiHash, kKey, kValue);
    }
};

class NiControllerManager // src: PC_PDB_2019 0x141c0e390
{
public:
    char m_base[0x70];
    StringMap m_kStringMap; // +0x70

    bool Morph(const BSFixedString& kSourceSequenceName, const BSFixedString& kDestSequenceName,
               float fDuration, int iPriority, float fSourceWeight, float fDestWeight);
};

// src: PC_PDB_2019 0x141c0e390
bool NiControllerManager::Morph(const BSFixedString& kSourceSequenceName,
                                const BSFixedString& kDestSequenceName, float fDuration, int iPriority,
                                float fSourceWeight, float fDestWeight)
{
    NiControllerSequence* pkSourceSequence;
    if (!m_kStringMap.GetAt(kSourceSequenceName, pkSourceSequence))
        return false;

    NiControllerSequence* pkDestSequence;
    if (!m_kStringMap.GetAtAligned(kDestSequenceName, pkDestSequence))
        return false;

    return pkSourceSequence->StartMorph(pkDestSequence, fDuration, iPriority,
                                        fSourceWeight, fDestWeight);
}
}   // namespace ns_NiControllerManager_Morph

// @f4 0x141c0e530
namespace ns_NiControllerManager_StopMorph_BSFixedString {
class NiControllerSequence;
struct SequenceVTable {
    void* reserved[40];
    bool (*Deactivate)(NiControllerSequence*, float, bool);
};
class NiControllerSequence {
public:
    SequenceVTable* vtable;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

struct StringMapEntry
{
    BSFixedString Key;           // +0x00
    NiControllerSequence* Value; // +0x08
    StringMapEntry* pNext;       // +0x10
};

struct StringMap
{
    unsigned int uiPad0;        // +0x00
    unsigned int uiSize;        // +0x04
    unsigned int uiPad8;        // +0x08
    unsigned int uiCapacity;    // +0x0c
    unsigned int uiFree;        // +0x10
    unsigned int uiLastFree;    // +0x14
    StringMapEntry* pSentinel;  // +0x18
    void* pAllocPad;            // +0x20
    StringMapEntry* pEntries;   // +0x28

    bool GetAt(const BSFixedString& kKey, NiControllerSequence*& kValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return GetAtImpl(uiHash, kKey, kValue);
    }

    bool GetAtImpl(unsigned int uiHash, const BSFixedString& kKey,
                   NiControllerSequence*& kValue) const
    {
        StringMapEntry* pFound = nullptr;
        if (pEntries != nullptr)
        {
            StringMapEntry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry != nullptr && pEntry->pNext != nullptr)
            {
                do
                {
                    if (pEntry->Key.pData == kKey.pData)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry != nullptr && pEntry != pSentinel);
            }
        }
        const bool bFound = pFound != nullptr;
        if (bFound)
            kValue = pFound->Value;
        return bFound;
    }

    bool GetAtAligned(const BSFixedString& kKey, NiControllerSequence*& kValue) const
    {
        __declspec(align(16)) unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return GetAtImpl(uiHash, kKey, kValue);
    }
};

class NiControllerManager // src: PC_PDB_2019 0x141c0e1e0
{
public:
    char m_base[0x70];
    StringMap m_kStringMap; // +0x70

    bool StopMorph(const BSFixedString& kSourceSequenceName,
                               const BSFixedString& kDestSequenceName, float fEaseOutTime);
};

// src: PC_PDB_2019 0x141c0e1e0
bool NiControllerManager::StopMorph(const BSFixedString& kSourceSequenceName,
                                                const BSFixedString& kDestSequenceName,
                                                float fEaseOutTime)
{
    NiControllerSequence* pkSourceSequence;
    if (!m_kStringMap.GetAt(kSourceSequenceName, pkSourceSequence))
        return false;

    NiControllerSequence* pkDestSequence;
    if (!m_kStringMap.GetAtAligned(kDestSequenceName, pkDestSequence))
        return false;

    pkSourceSequence->vtable->Deactivate(pkSourceSequence, fEaseOutTime, true);
    pkDestSequence->vtable->Deactivate(pkDestSequence, fEaseOutTime, true);
    return true;
}
}   // namespace ns_NiControllerManager_StopMorph_BSFixedString

// @f4 0x141c0e690
namespace ns_NiControllerManager_StopMorph_NiControllerSequence {
struct Cls {
    void* vtable;
};

extern "C" bool NiControllerManager_StopMorph_NiControllerSequence(Cls* self, Cls* a, Cls* b, float f)
{
    void** vtA = *reinterpret_cast<void***>(a);
    typedef void (*Fn)(Cls*, float, bool);
    Fn fnA = reinterpret_cast<Fn>(vtA[0x140 / 8]);
    fnA(a, f, true);
    void** vtB = *reinterpret_cast<void***>(b);
    Fn fnB = reinterpret_cast<Fn>(vtB[0x140 / 8]);
    fnB(b, f, true);
    return true;
}
}   // namespace ns_NiControllerManager_StopMorph_NiControllerSequence

// @f4 0x141c0e6e0
namespace ns_NiControllerManager_ClearCumulativeAnimations {
// src: PC_PDB_2019 0x141c0e6e0 (Gamebryo/CoreLibs/NiAnimation/NiControllerManager.cpp)

// src: PC_PDB_2019 (NiRTTI)
class NiRTTI
{
public:
    const NiRTTI* GetBaseRTTI() const { return m_pkBaseRTTI; }

    const char* m_pcName;          // 00
    const NiRTTI* m_pkBaseRTTI;    // 08
};

// src: PC_PDB_2019 (NiObject, reduced: the RTTI vslot)
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;

    bool IsKindOf(const NiRTTI* pkRTTI) const
    {
        for (const NiRTTI* pkIter = GetRTTI(); pkIter; pkIter = pkIter->GetBaseRTTI())
        {
            if (pkIter == pkRTTI)
                return true;
        }
        return false;
    }
};

class NiInterpolator : public NiObject
{
};

// src: PC_PDB_2019 (NiBlendAccumTransformInterpolator)
class NiBlendAccumTransformInterpolator : public NiInterpolator
{
public:
    void ClearAccumulatedTransform();
};

extern NiRTTI NiBlendAccumTransformInterpolator_ms_RTTI;   // NiBlendAccumTransformInterpolator::ms_RTTI
extern NiRTTI NiTransformController_ms_RTTI;   // NiTransformController::ms_RTTI

class NiTimeController;

// src: PC_PDB_2019 (NiObjectNET)
class NiObjectNET
{
public:
    NiTimeController* GetController(const NiRTTI* pkRTTI) const;
};

class NiAVObject : public NiObjectNET
{
};

// src: PC_PDB_2019 (NiTimeController, reduced: the interpolator vslot 54)
class NiTimeController
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual NiInterpolator* GetInterpolator(unsigned short usIndex) const;
};

// src: PC_PDB_2019 (NiControllerSequence, reduced)
class NiControllerSequence
{
public:
    NiAVObject* GetAccumRoot() const { return m_pkAccumRoot; }

    char m_base[0x90];             // 00
    NiAVObject* m_pkAccumRoot;     // 90
};

// src: PC_PDB_2019 (NiTObjectArray<NiPointer<NiControllerSequence> >, reduced)
class NiSequenceArray
{
public:
    unsigned int GetSize() const { return m_usSize; }
    NiControllerSequence* GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    void* pVtable;                      // 00
    NiControllerSequence** m_pBase;     // 08
    unsigned short m_usMaxSize;         // 10
    unsigned short m_usSize;            // 12
};

// src: PC_PDB_2019 (NiControllerManager)
class NiControllerManager
{
public:
    void ClearCumulativeAnimations();

    char m_base[0x48];                     // 00 NiTimeController
    NiSequenceArray m_kSequenceArray;      // 48
    char m_pad60[0xA8 - 0x60];
    bool m_bCumulative;                    // A8
};

void NiControllerManager::ClearCumulativeAnimations()
{
    if (m_bCumulative)
    {
        for (unsigned int ui = 0; ui < m_kSequenceArray.GetSize(); ui++)
        {
            if (m_kSequenceArray.GetAt(ui))
            {
                NiControllerSequence* pkSequence = m_kSequenceArray.GetAt(ui);
                NiAVObject* pkAccumRoot = pkSequence->GetAccumRoot();
                if (pkAccumRoot)
                {
                    NiTimeController* pkCtlr = pkAccumRoot->GetController(&NiTransformController_ms_RTTI);
                    if (pkCtlr)
                    {
                        NiInterpolator* pkInterp = pkCtlr->GetInterpolator(0);
                        if (pkInterp)
                        {
                            NiBlendAccumTransformInterpolator* pkBlendInterp = (NiBlendAccumTransformInterpolator*)(pkInterp->IsKindOf(&NiBlendAccumTransformInterpolator_ms_RTTI) ? pkInterp : 0);
                            if (pkBlendInterp)
                                pkBlendInterp->ClearAccumulatedTransform();
                        }
                    }
                }
                break;
            }
        }
    }
}
}   // namespace ns_NiControllerManager_ClearCumulativeAnimations

// @f4 0x141c0e7c0
namespace ns_NiControllerManager_GetAccumulatedTransform {
class NiRTTI {
public:
    const NiRTTI* GetBaseRTTI() const { return m_pkBaseRTTI; }

    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

class NiObject {
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();

    bool IsKindOf(const NiRTTI* pkRTTI) const {
        for (const NiRTTI* pkTmp = GetRTTI(); pkTmp; pkTmp = pkTmp->GetBaseRTTI()) {
            if (pkTmp == pkRTTI) {
                return true;
            }
        }
        return false;
    }

    unsigned int m_uiRefCount;
};

inline bool NiIsKindOf(const NiRTTI* pkRTTI, const NiObject* pkObject)
{
    if (!pkObject) {
        return false;
    }
    return pkObject->IsKindOf(pkRTTI);
}

template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class NiTimeController;
class NiQuatTransform;

class NiObjectNET : public NiObject {
public:
    NiTimeController* GetController(const NiRTTI* pkRTTI) const;

    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
};

class NiAVObject : public NiObjectNET {
};

class NiInterpolator : public NiObject {
public:
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual bool GetValue(NiQuatTransform& kValue) const;
};

class NiBlendInterpolator : public NiInterpolator {
};

class NiBlendTransformInterpolator : public NiBlendInterpolator {
};

// NiBlendAccumTransformInterpolator::ms_RTTI (bss, filled in by a static initializer).
extern NiRTTI NiBlendAccumTransformInterpolator_ms_RTTI;

class NiBlendAccumTransformInterpolator : public NiBlendTransformInterpolator {
};

class NiTimeController : public NiObject {
public:
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();

    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
};

class NiInterpController : public NiTimeController {
public:
    virtual NiInterpolator* GetInterpolator(unsigned short usIndex = 0) const;
};

class NiSingleInterpController : public NiInterpController {
};

// NiTransformController::ms_RTTI (bss, filled in by a static initializer).
extern NiRTTI NiTransformController_ms_RTTI;

class NiTransformController : public NiSingleInterpController {
};

class NiControllerSequence : public NiObject {
public:
    NiAVObject* GetAccumRoot() const { return m_pkAccumRoot; }

    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    NiAVObject* m_pkAccumRoot;    // +0x90
};

template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();

    unsigned short GetSize() const { return m_usSize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTPrimitiveSet {
public:
    T* m_pBase;
    unsigned int m_uiAlloced;
    unsigned int m_uiUsed;
};

class BSAnimNoteListener;
class NiAVObjectPalette;

class NiControllerManager : public NiTimeController {
public:
    bool GetAccumulatedTransform(NiQuatTransform& kTransform) const;

    NiTObjectArray<NiPointer<NiControllerSequence> > m_kSequenceArray;      // +0x48
    NiTPrimitiveSet<NiControllerSequence*> m_kActiveSequences;             // +0x60
    void* pUnknown70;                                                        // m_kStringMap (BSTHashMap) at +0x70
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    BSAnimNoteListener* pListener;                                         // +0xa0
    bool m_bCumulative;                                                    // +0xa8
};

// src: PC_PDB_2019 0x141c0e7c0
bool NiControllerManager::GetAccumulatedTransform(NiQuatTransform& kTransform) const
{
    if (!m_bCumulative) {
        return false;
    }

    for (unsigned int ui = 0; ui < m_kSequenceArray.GetSize(); ui++) {
        if (m_kSequenceArray.GetAt(ui)) {
            NiControllerSequence* pkSequence = m_kSequenceArray.GetAt(ui);
            NiAVObject* pkAccumRoot = pkSequence->GetAccumRoot();
            if (pkAccumRoot) {
                NiTransformController* pkCtlr = static_cast<NiTransformController*>(pkAccumRoot->GetController(&NiTransformController_ms_RTTI));
                if (pkCtlr) {
                    NiInterpolator* pkInterp = pkCtlr->GetInterpolator();
                    if (pkInterp) {
                        NiBlendAccumTransformInterpolator* pkAccumInterp = static_cast<NiBlendAccumTransformInterpolator*>(
                            NiIsKindOf(&NiBlendAccumTransformInterpolator_ms_RTTI, pkInterp) ? pkInterp : nullptr);
                        if (pkAccumInterp) {
                            return pkAccumInterp->GetValue(kTransform);
                        }
                    }
                }
            }
            break;
        }
    }
    return false;
}
}   // namespace ns_NiControllerManager_GetAccumulatedTransform

// @f4 0x141c0e8b0
namespace ns_NiControllerManager_SetAccumulatedTransform {
// When enabled, takes the first child of the node, looks up its named extra object, asks that for its controller and,
// when the controller is of the expected NiRTTI type, passes it the argument.

struct NiRTTI
{
	const char* name;        // 00
	const NiRTTI* baseRTTI;  // 08
};

extern const NiRTTI NiBlendAccumTransformInterpolator_ms_RTTI;  // RTTI of the controller type
extern const char NiTransformController_ms_RTTI;    // name of the extra object

class NiObject
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual const NiRTTI* GetRTTI();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void Unk0E();
	virtual void Unk0F();
	virtual void Unk10();
	virtual void Unk11();
	virtual void Unk12();
	virtual void Unk13();
	virtual void Unk14();
	virtual void Unk15();
	virtual void Unk16();
	virtual void Unk17();
	virtual void Unk18();
	virtual void Unk19();
	virtual void Unk1A();
	virtual void Unk1B();
	virtual void Unk1C();
	virtual void Unk1D();
	virtual void Unk1E();
	virtual void Unk1F();
	virtual void Unk20();
	virtual void Unk21();
	virtual void Unk22();
	virtual void Unk23();
	virtual void Unk24();
	virtual void Unk25();
	virtual void Unk26();
	virtual void Unk27();
	virtual void Unk28();
	virtual void Unk29();
	virtual void Unk2A();
	virtual void Unk2B();
	virtual void Unk2C();
	virtual void Unk2D();
	virtual void Unk2E();
	virtual void Unk2F();
	virtual void Unk30();
	virtual void Unk31();
	virtual void Unk32();
	virtual void Unk33();
	virtual void Unk34();
	virtual void Unk35();
	virtual NiObject* GetController(uint32_t a_index);  // slot 54

	bool IsKindOf(const NiRTTI& a_rtti)
	{
		for (const NiRTTI* rtti = GetRTTI(); rtti; rtti = rtti->baseRTTI) {
			if (rtti == &a_rtti)
				return true;
		}
		return false;
	}

	void NiBlendAccumTransformInterpolator_SetAccumulatedTransform(void* a_argument);
};

NiObject* NiObjectNET_GetController(NiObject* a_object, const char* a_name);

struct ChildNode
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	uint64_t unk40;  // 40
	uint64_t unk48;  // 48
	uint64_t unk50;  // 50
	uint64_t unk58;  // 58
	uint64_t unk60;  // 60
	uint64_t unk68;  // 68
	uint64_t unk70;  // 70
	uint64_t unk78;  // 78
	uint64_t unk80;  // 80
	uint64_t unk88;  // 88
	NiObject* extraOwner;  // 90
};

struct ParentNode
{
	void NiControllerManager_SetAccumulatedTransform(void* a_argument);

	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	uint64_t unk40;  // 40
	uint64_t unk48;  // 48
	ChildNode** children;   // 50
	uint16_t unk58;         // 58
	uint16_t childCount;    // 5A
	uint32_t unk5C;         // 5C
	uint64_t unk60;  // 60
	uint64_t unk68;  // 68
	uint64_t unk70;  // 70
	uint64_t unk78;  // 78
	uint64_t unk80;  // 80
	uint64_t unk88;  // 88
	uint64_t unk90;  // 90
	uint64_t unk98;  // 98
	uint64_t unkA0;  // A0
	bool enabled;           // A8
};

void ParentNode::NiControllerManager_SetAccumulatedTransform(void* a_argument)
{
	if (!enabled)
		return;
	for (uint32_t i = 0; i < childCount; ++i) {
		if (children[i]) {
			NiObject* owner = children[i]->extraOwner;
			if (!owner)
				return;
			NiObject* extra = NiObjectNET_GetController(owner, &NiTransformController_ms_RTTI);
			if (!extra)
				return;
			NiObject* controller = extra->GetController(0);
			if (!controller)
				return;
			NiObject* cast = controller->IsKindOf(NiBlendAccumTransformInterpolator_ms_RTTI) ? controller : 0;
			if (cast)
				cast->NiBlendAccumTransformInterpolator_SetAccumulatedTransform(a_argument);
			return;
		}
	}
}
}   // namespace ns_NiControllerManager_SetAccumulatedTransform

// @f4 0x141c0e9a0
namespace ns_NiControllerManager_BlendFromPose_BSFixedString {
// src: PC_PDB_2019 0x141c0e9a0 (function name, parameter names)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts; the hash map's types and members)

// src: PDB 1.10.155 (member, QString)
struct BSStringPool
{
    struct Entry;
};

class BSFixedString
{
public:
    const char* QString() const;
    bool operator==(const BSFixedString& aOther) const { return pData == aOther.pData; }

    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (function and parameter names)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

// src: PDB 1.10.155 (the scatter table's types, members, methods and their parameters): a string's hash is the CRC of
// the string object's eight bytes (its pool entry's address) read as one integer. Read this way, through the
// key's address, the policy is exact at the game's own copy of this function (0x140004470); read through the
// member it is not (the checksum then lands in the key's home slot).
template <class KeyType>
struct BSTScatterTableDefaultHashPolicy;

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int Hash(const BSFixedString& aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aKey), 0);
        return uiCRC;
    }
};

template <class KeyType, class StoredType>
struct BSTScatterTableEntry
{
    const KeyType& QKey() const { return key; }
    const StoredType& QValue() const { return value; }

    KeyType key;
    StoredType value;
    BSTScatterTableEntry* pNext;
};

template <class KeyType, class StoredType>
class BSTScatterTableKernel : public BSTScatterTableDefaultHashPolicy<KeyType>
{
public:
    typedef BSTScatterTableEntry<KeyType, StoredType> Entry;

    unsigned int HashToIndex(unsigned int auiHashValue) const { return auiHashValue & (uiSize - 1); }
    const Entry* HashToEntry(const Entry* apTable, unsigned int auiHashValue) const
    {
        return &apTable[HashToIndex(auiHashValue)];
    }

    // the entry of aKey: its slot's chain is walked to the terminator; an empty slot has no next entry
    const Entry* GetAt(const Entry* apTable, unsigned int aHashValue, const KeyType& aKey) const
    {
        const Entry* presult = 0;
        if (apTable) {
            const Entry* pentry = HashToEntry(apTable, aHashValue);
            if (pentry && pentry->pNext) {
                do {
                    if (pentry->QKey() == aKey) {
                        presult = pentry;
                        break;
                    }
                    pentry = pentry->pNext;
                } while (pentry && pentry != pTerminator);
            }
        }
        return presult;
    }

    uint8_t unknown000[0x4];
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
};

template <class KeyType, class StoredType>
class BSTScatterTableBase : public BSTScatterTableKernel<KeyType, StoredType>
{
public:
    bool GetAtImpl(const KeyType& aKey, StoredType& aValue) const
    {
        const typename BSTScatterTableKernel<KeyType, StoredType>::Entry* pentry = this->GetAt(pTable, this->Hash(aKey), aKey);
        bool bfound = pentry != 0;
        if (bfound)
            aValue = pentry->QValue();
        return bfound;
    }

    uint8_t unknown018[0x8];
    typename BSTScatterTableKernel<KeyType, StoredType>::Entry* pTable;
};

template <class KeyType, class StoredType>
struct BSTDefaultScatterTable : public BSTScatterTableBase<KeyType, StoredType>
{
};

template <class KeyType, class StoredType, class Table>
struct BSTHashMapTraits
{
};

template <class Traits, class KeyType, class StoredType, class Table>
class BSTHashMapBase : public Traits, private Table
{
public:
    bool GetAt(const KeyType& aKey, StoredType& aValue) const { return this->GetAtImpl(aKey, aValue); }
};

template <class KeyType, class StoredType, template <class, class> class Table>
class BSTHashMap
    : public BSTHashMapBase<BSTHashMapTraits<KeyType, StoredType, Table<KeyType, StoredType> >, KeyType, StoredType, Table<KeyType, StoredType> >
{
};

class NiControllerSequence;

// src: PDB 1.10.155 (member, both BlendFromPose overloads named here and their parameters)
class NiControllerManager
{
public:
    bool BlendFromPose(const BSFixedString& kSequenceName, const BSFixedString& kDestTextKey, float fDuration,
        int iPriority, const BSFixedString& kSequenceToSynchronize);
    bool BlendFromPose(NiControllerSequence* pkSequence, const BSFixedString& kDestTextKey, float fDuration,
        int iPriority, NiControllerSequence* pkSequenceToSynchronize);

    uint8_t unknown000[0x70];
    BSTHashMap<BSFixedString, NiControllerSequence*, BSTDefaultScatterTable> m_kStringMap;
};

// Blends from the current pose into a named sequence; the sequence to synchronize with is optional (an empty name).
// Fails when a named sequence is not in the manager.
bool NiControllerManager::BlendFromPose(const BSFixedString& kSequenceName, const BSFixedString& kDestTextKey,
    float fDuration, int iPriority, const BSFixedString& kSequenceToSynchronize)
{
    NiControllerSequence* pkSequence;
    if (!m_kStringMap.GetAt(kSequenceName, pkSequence))
        return false;

    NiControllerSequence* pkSequenceToSynchronize = 0;
    if (kSequenceToSynchronize.QString() && !m_kStringMap.GetAt(kSequenceToSynchronize, pkSequenceToSynchronize))
        return false;

    return BlendFromPose(pkSequence, kDestTextKey, fDuration, iPriority, pkSequenceToSynchronize);
}
}   // namespace ns_NiControllerManager_BlendFromPose_BSFixedString

// @f4 0x141c0eb00
namespace ns_NiControllerManager_BlendFromPose_BSFixedString_2 {
namespace BSCRC32
{
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);

template <class T>
unsigned int CRC(const T& value, unsigned int seed)
{
    unsigned int crc;
    GenerateCRC(crc, reinterpret_cast<const unsigned __int64&>(value), seed);
    return crc;
}
}

namespace BSStringPool
{
class Entry;
}

// src: PC_PDB_2019 0x141c0eb00
class BSFixedString
{
public:
    const char* QString() const;

    BSStringPool::Entry* pData;

    bool operator==(const BSFixedString& other) const { return pData == other.pData; }
};

// src: reasoned from the scatter-table entry layout
template <class Key, class Value>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

// src: reasoned from the scatter-table allocator layout
template <class Entry>
struct BSTScatterTableHeapAllocator
{
    void* heap;
    Entry* entries;

    const Entry* GetEntries() const { return entries; }
};

// src: reasoned from the scatter-table lookup
template <class Key, class Value>
class BSTScatterTableKernel
{
    typedef BSTScatterTableEntry<Key, Value> Entry;

    unsigned int size;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeOffset;
    Entry* sentinel;

    const Entry* HashToEntry(const Entry* entries, unsigned int hash) const
    {
        return &entries[(capacity - 1) & hash];
    }

    __forceinline const Entry* FindEntry(const Entry* entries, unsigned int hash, const Key& key) const
    {
        const Entry* found = nullptr;
        if (entries)
        {
            const Entry* entry = HashToEntry(entries, hash);
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }

        return found;
    }

public:
    template <class Output>
    __forceinline bool GetAt(const Entry* entries, unsigned int hash, const Key& key, Output& value) const
    {
        const Entry* entry = FindEntry(entries, hash, key);
        bool found = entry != nullptr;
        if (found)
            value = entry->value;
        return found;
    }
};

// src: reasoned from the map and scatter-table layouts
template <class Key, class Value>
class BSTScatterTableBase
{
    void* storage;
    BSTScatterTableKernel<Key, Value> kernel;
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value> > allocator;

protected:
    bool GetAtImpl(const Key& key, Value& value) const
    {
        return kernel.GetAt(allocator.GetEntries(), BSCRC32::CRC(key, 0), key, value);
    }
};

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableBase<Key, Value>
{
public:
    bool GetAt(const Key& key, Value& value) const { return this->GetAtImpl(key, value); }
};

class NiControllerSequence;
class NiAVObject;
class NiAVObjectPalette;
class BSAnimNoteListener;

// src: reasoned from the controller base and sequence container layouts
class NiObject
{
    virtual void DeleteThis();
    unsigned int refCount;
};

class NiTimeController : public NiObject
{
    unsigned short flags;
    float frequency;
    float phase;
    float lowKeyTime;
    float highKeyTime;
    float startTime;
    float lastTime;
    float weightedLastTime;
    float scaledTime;
    NiAVObject* target;
    NiTimeController* nextController;
};

template <class T>
class NiPointer
{
    T* pointer;
};

template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();
private:
    T* data;
    unsigned short capacity;
    unsigned short size;
    unsigned short count;
    unsigned short growBy;
};

template <class T>
class NiTPrimitiveSet
{
    T* data;
    unsigned int capacity;
    unsigned int size;
};

template <class T>
class NiTObjectSet
{
    T* data;
    unsigned int capacity;
    unsigned int size;
};

// src: PC_PDB_2019 0x141c0eb00
class NiControllerManager : public NiTimeController
{
    NiTObjectArray<NiPointer<NiControllerSequence> > m_kSequenceArray;
    NiTPrimitiveSet<NiControllerSequence*> m_kActiveSequences;
    BSTHashMap<BSFixedString, NiControllerSequence*> m_kStringMap;
    BSAnimNoteListener* pListener;
    bool m_bCumulative;
    NiTObjectSet<NiPointer<NiControllerSequence> > m_kTempBlendSeqs;
    NiPointer<NiAVObjectPalette> m_spObjectPalette;

public:
    bool BlendFromPose(NiControllerSequence* pkSequence, float fDestFrame, float fDuration, int iPriority,
        NiControllerSequence* pkSequenceToSynchronize);
    bool BlendFromPose(const BSFixedString& kSequenceName, float fDestFrame, float fDuration, int iPriority,
        const BSFixedString& kSequenceToSynchronize);
};

// src: PC_PDB_2019 0x141c0eb00
bool NiControllerManager::BlendFromPose(const BSFixedString& kSequenceName, float fDestFrame, float fDuration,
    int iPriority, const BSFixedString& kSequenceToSynchronize)
{
    NiControllerSequence* pkSequence;
    if (!m_kStringMap.GetAt(kSequenceName, pkSequence))
        return false;

    NiControllerSequence* pkSequenceToSynchronize = 0;
    if (kSequenceToSynchronize.QString())
    {
        if (!m_kStringMap.GetAt(kSequenceToSynchronize, pkSequenceToSynchronize))
            return false;
    }

    return BlendFromPose(pkSequence, fDestFrame, fDuration, iPriority, pkSequenceToSynchronize);
}
}   // namespace ns_NiControllerManager_BlendFromPose_BSFixedString_2

// @f4 0x141c0ec70
namespace ns_NiControllerManager_BlendFromPose_NiControllerSequence_BSFixedString {
void* BSFixedString_QString(void*);  // BSFixedString::QString (src: PDB 1.10.155)
void* NiControllerManager_CreateTempBlendSequence(void*, void*, void*);  // NiControllerManager::CreateTempBlendSequence (src: PDB 1.10.155)
bool NiControllerSequence_StartBlend_char(void*, void*, float, void*, int, float, float, void*);  // NiControllerSequence::StartBlend (src: PDB 1.10.155)

bool NiControllerManager_BlendFromPose_BSFixedString(void* object, void* entry, void* node, float amount, int value, void* item)
{
    bool flag;
    void* record;
    void* element;

    record = NiControllerManager_CreateTempBlendSequence(object, entry, item);
    element = BSFixedString_QString(node);
    flag = NiControllerSequence_StartBlend_char(record, entry, amount, element, value, 1.0, 1.0, NULL);
    return flag;
}
}   // namespace ns_NiControllerManager_BlendFromPose_NiControllerSequence_BSFixedString

// @f4 0x141c0ed00
namespace ns_NiControllerManager_BlendFromPose_NiControllerSequence {
struct Object;

struct Object
{
    uint8_t unknown000[0x68];
    int unknown068;
};

void* NiControllerManager_CreateTempBlendSequence(void*, Object*, void*);  // NiControllerManager::CreateTempBlendSequence (src: PDB 1.10.155)
bool NiControllerSequence_StartBlend(void*, Object*, float, float, int, float, float, void*);  // NiControllerSequence::StartBlend (src: PDB 1.10.155)

bool NiControllerManager_BlendFromPose(void* object, Object* object2, float amount, float scale, int value, void* entry)
{
    bool flag;
    void* node;

    if (object2->unknown068 != 0)
    {
        return false;
    }
    node = NiControllerManager_CreateTempBlendSequence(object, object2, entry);
    flag = NiControllerSequence_StartBlend(node, object2, scale, amount, value, 1.0, 1.0, NULL);
    return flag;
}
}   // namespace ns_NiControllerManager_BlendFromPose_NiControllerSequence

// @f4 0x141c0ed90
namespace ns_NiControllerManager_StopBlendFromPose {
uint64_t BSCRC32_GenerateCRC_uint64(uint64_t, uint64_t, uint64_t);

uint8_t NiControllerManager_StopBlendFromPose(int64_t argument1,int64_t *argument2)

{

  int64_t *destination1;

  uint32_t auStackX_8 [2];

  destination1 = (int64_t *)BSCRC32_GenerateCRC_uint64((uint64_t)(auStackX_8),(uint64_t)(*argument2),(uint64_t)(0));

  if (((*(int64_t *)(argument1 + 0x98) != 0) &&

      (destination1 = (int64_t *)

                (*(int64_t *)(argument1 + 0x98) +

                (uint64_t)(*(int *)(argument1 + 0x7c) - 1U & auStackX_8[0]) * 0x18),

      destination1 != (int64_t *)0x0)) && (destination1[2] != 0)) {

    do {

      if ((*destination1 == *argument2) || (destination1 = (int64_t *)destination1[2], destination1 == (int64_t *)0x0))

      break;

    } while (destination1 != *(int64_t **)(argument1 + 0x88));

  }

  return static_cast<uint8_t>((uint64_t)destination1 & 0xffffffffffffff00);

}
}   // namespace ns_NiControllerManager_StopBlendFromPose

// @f4 0x141c0ee20
namespace ns_NiControllerManager_Sum_BSFixedString {
class NiControllerSequence;
struct SequenceVTable {
    void* reserved[40];
    bool (*Deactivate)(NiControllerSequence*, float, bool);
};
class NiControllerSequence {
public:
    SequenceVTable* vtable;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

struct StringMapEntry
{
    BSFixedString Key;           // +0x00
    NiControllerSequence* Value; // +0x08
    StringMapEntry* pNext;       // +0x10
};

struct StringMap
{
    unsigned int uiPad0;        // +0x00
    unsigned int uiSize;        // +0x04
    unsigned int uiPad8;        // +0x08
    unsigned int uiCapacity;    // +0x0c
    unsigned int uiFree;        // +0x10
    unsigned int uiLastFree;    // +0x14
    StringMapEntry* pSentinel;  // +0x18
    void* pAllocPad;            // +0x20
    StringMapEntry* pEntries;   // +0x28

    bool GetAt(const BSFixedString& kKey, NiControllerSequence*& kValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return GetAtImpl(uiHash, kKey, kValue);
    }

    bool GetAtImpl(unsigned int uiHash, const BSFixedString& kKey,
                   NiControllerSequence*& kValue) const
    {
        StringMapEntry* pFound = nullptr;
        if (pEntries != nullptr)
        {
            StringMapEntry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry != nullptr && pEntry->pNext != nullptr)
            {
                do
                {
                    if (pEntry->Key.pData == kKey.pData)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry != nullptr && pEntry != pSentinel);
            }
        }
        const bool bFound = pFound != nullptr;
        if (bFound)
            kValue = pFound->Value;
        return bFound;
    }

    bool GetAtAligned(const BSFixedString& kKey, NiControllerSequence*& kValue) const
    {
        __declspec(align(16)) unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return GetAtImpl(uiHash, kKey, kValue);
    }
};

class NiControllerManager // src: PC_PDB_2019 0x141c0ee20
{
public:
    char m_base[0x70];
    StringMap m_kStringMap; // +0x70

    bool Sum(const BSFixedString& kSourceSequenceName, const BSFixedString& kDestSequenceName,
             float fWeight, int iPriority, float fEaseInTime);
    bool Sum(NiControllerSequence*, NiControllerSequence*, float, int, float);
};

// src: PC_PDB_2019 0x141c0ee20
bool NiControllerManager::Sum(const BSFixedString& kSourceSequenceName, const BSFixedString& kDestSequenceName, float fWeight, int iPriority, float fEaseInTime)
{
    NiControllerSequence* pkSourceSequence;
    if (!m_kStringMap.GetAt(kSourceSequenceName, pkSourceSequence))
        return false;

    NiControllerSequence* pkDestSequence;
    if (!m_kStringMap.GetAtAligned(kDestSequenceName, pkDestSequence))
        return false;

    return Sum(pkSourceSequence, pkDestSequence, fWeight, iPriority, fEaseInTime);
}
}   // namespace ns_NiControllerManager_Sum_BSFixedString

// @f4 0x141c0ef80
namespace ns_NiControllerManager_Sum_NiControllerSequence {
extern float real_3f800000;

bool NiControllerSequence_Activate(void* object, uint8_t flag, bool second, float weight, float scale, void* other, bool extra);

bool NiControllerManager_Sum(void* unused, void* first, void* second, float weight, uint8_t flag, float scale)
{
    if (NiControllerSequence_Activate(first, flag, false, weight, scale, second, false)
        && NiControllerSequence_Activate(second, flag, true, real_3f800000 - weight, scale, 0, false))
        return true;
    return false;
}
}   // namespace ns_NiControllerManager_Sum_NiControllerSequence

// @f4 0x141c0f1c0
namespace ns_NiControllerManager_StopSum_BSFixedString {
class NiControllerSequence;
struct SequenceVTable {
    void* reserved[40];
    bool (*Deactivate)(NiControllerSequence*, float, bool);
};
class NiControllerSequence {
public:
    SequenceVTable* vtable;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

struct StringMapEntry
{
    BSFixedString Key;           // +0x00
    NiControllerSequence* Value; // +0x08
    StringMapEntry* pNext;       // +0x10
};

struct StringMap
{
    unsigned int uiPad0;        // +0x00
    unsigned int uiSize;        // +0x04
    unsigned int uiPad8;        // +0x08
    unsigned int uiCapacity;    // +0x0c
    unsigned int uiFree;        // +0x10
    unsigned int uiLastFree;    // +0x14
    StringMapEntry* pSentinel;  // +0x18
    void* pAllocPad;            // +0x20
    StringMapEntry* pEntries;   // +0x28

    bool GetAt(const BSFixedString& kKey, NiControllerSequence*& kValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return GetAtImpl(uiHash, kKey, kValue);
    }

    bool GetAtImpl(unsigned int uiHash, const BSFixedString& kKey,
                   NiControllerSequence*& kValue) const
    {
        StringMapEntry* pFound = nullptr;
        if (pEntries != nullptr)
        {
            StringMapEntry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry != nullptr && pEntry->pNext != nullptr)
            {
                do
                {
                    if (pEntry->Key.pData == kKey.pData)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry != nullptr && pEntry != pSentinel);
            }
        }
        const bool bFound = pFound != nullptr;
        if (bFound)
            kValue = pFound->Value;
        return bFound;
    }

    bool GetAtAligned(const BSFixedString& kKey, NiControllerSequence*& kValue) const
    {
        __declspec(align(16)) unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return GetAtImpl(uiHash, kKey, kValue);
    }
};

class NiControllerManager // src: PC_PDB_2019 0x141c0f1c0
{
public:
    char m_base[0x70];
    StringMap m_kStringMap; // +0x70

    bool StopSum(const BSFixedString& kSourceSequenceName,
                const BSFixedString& kDestSequenceName, float fEaseOutTime);
};

// src: PC_PDB_2019 0x141c0f1c0
bool NiControllerManager::StopSum(const BSFixedString& kSourceSequenceName, const BSFixedString& kDestSequenceName, float fEaseOutTime)
{
    NiControllerSequence* pkSourceSequence;
    if (!m_kStringMap.GetAt(kSourceSequenceName, pkSourceSequence))
        return false;

    NiControllerSequence* pkDestSequence;
    if (!m_kStringMap.GetAtAligned(kDestSequenceName, pkDestSequence))
        return false;

    pkSourceSequence->vtable->Deactivate(pkSourceSequence, fEaseOutTime, false);
    pkDestSequence->vtable->Deactivate(pkDestSequence, fEaseOutTime, false);
    return true;
}
}   // namespace ns_NiControllerManager_StopSum_BSFixedString

// @f4 0x141c0f320
namespace ns_NiControllerManager_StopSum_NiControllerSequence {
class Arg1;
class Arg2;

class Arg1
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40(float, unsigned int);
};

class Arg2
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40(float, unsigned int);
};

unsigned char NiControllerManager_StopSum(void*, Arg1* apArg1, Arg2* apArg2, float afArg3)
{
	apArg1->V40(afArg3, 0);
	apArg2->V40(afArg3, 0);
	return 1;
}
}   // namespace ns_NiControllerManager_StopSum_NiControllerSequence

// @f4 0x141c0f600
namespace ns_NiControllerManager_PostLinkObject {
extern "C" void NiObject_PostLinkObject(void* self);
extern "C" void NiControllerSequence_StoreTargets(void* item, void* arg);

struct Cls {
    uint8_t unk00[0x38];
    void* f38;
    uint8_t unk40[0x10];
    void** f50;
    uint8_t unk58[0x2];
    uint16_t f5a;
};

extern "C" void NiControllerManager_PostLinkObject(Cls* self)
{
    NiObject_PostLinkObject(self);
    void* rsi = self->f38;
    uint32_t i = 0;
    if (i < self->f5a) {
        do {
            void* item = self->f50[i];
            if (item != nullptr) {
                NiControllerSequence_StoreTargets(item, rsi);
            }
            i = i + 1;
        } while (i < self->f5a);
    }
}
}   // namespace ns_NiControllerManager_PostLinkObject

// @f4 0x141c0f660
namespace ns_NiControllerManager_FindControllerSequence {
struct Cls {
    uint8_t unk00[0x50];
    void** unk50;
    uint8_t unk58[2];
    uint16_t unk5a;
};

struct RefCounted {
    volatile long refCount;
};

struct Inner {
    uint8_t unk00[0x18];
    uint32_t unk18;
    uint8_t unk1c[4];
    uint8_t* unk20;
    uint8_t unk28[0x40];
    uint32_t unk68;
};

extern "C" void* NiControllerManager_FindControllerSequence(Cls* self, void* target, uint8_t flag)
{
    uint32_t i = 0;
    if (i < self->unk5a) {
        do {
            void** arr = self->unk50;
            void* rbx = arr[i];
            if (rbx != nullptr) {
                RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(rbx) + 8);
                _InterlockedIncrement(&rc->refCount);
                bool skip = false;
                if (flag != 0) {
                    Inner* inner = reinterpret_cast<Inner*>(rbx);
                    if (inner->unk68 == 0) {
                        skip = true;
                    }
                }
                if (!skip) {
                    Inner* inner = reinterpret_cast<Inner*>(rbx);
                    uint32_t count = inner->unk18;
                    uint32_t ecx = 0;
                    if (count != 0) {
                        uint8_t* rax = inner->unk20;
                        do {
                            void* rdx = *reinterpret_cast<void**>(rax);
                            if (rdx != nullptr) {
                                if (rdx == target) {
                                    long old = _InterlockedDecrement(&rc->refCount);
                                    if (old == 0) {
                                        void** vtbl = *reinterpret_cast<void***>(rbx);
                                        reinterpret_cast<void(*)(void*)>(vtbl[1])(rbx);
                                    }
                                    return rbx;
                                }
                            }
                            ++ecx;
                            rax += 0x20;
                        } while (ecx < count);
                    }
                }
                long old = _InterlockedDecrement(&rc->refCount);
                if (old == 0) {
                    void** vtbl = *reinterpret_cast<void***>(rbx);
                    reinterpret_cast<void(*)(void*)>(vtbl[1])(rbx);
                }
            }
            ++i;
        } while (i < self->unk5a);
    }
    return nullptr;
}
}   // namespace ns_NiControllerManager_FindControllerSequence

// @f4 0x141c0f730
namespace ns_NiControllerManager_StopTransSourceSequence {
struct Cls {
    uint8_t unk00[0x60];
    void** items;
    uint8_t unk68[0x4];
    uint32_t count;
};

struct Elem {
    void* vtable;
    uint8_t unk08[0x60];
    uint32_t field68;
};

extern "C" bool NiControllerManager_StopTransSourceSequence(Cls* self, float arg)
{
    uint32_t i = 0;
    if (self->count > 0) {
        do {
            Elem* elem = static_cast<Elem*>(self->items[i]);
            if (elem->field68 == 4) {
                void** vt = static_cast<void**>(elem->vtable);
                typedef void (*Fn)(Elem*, float, int);
                Fn fn = reinterpret_cast<Fn>(vt[0x140 / 8]);
                fn(elem, arg, 0);
            }
            ++i;
        } while (i < self->count);
    }
    return false;
}
}   // namespace ns_NiControllerManager_StopTransSourceSequence

// @f4 0x141c0f790
namespace ns_NiControllerManager_RemoveTempBlendSequences {
struct NiControllerSequence;
struct NiPointer;

struct NiControllerSequence
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40(float, int);
    volatile long m_uiRefCount;
    uint8_t padc[0x5c];
    int m68;
};

struct NiPointer
{
    NiControllerSequence* m_pObject;
    NiPointer()
    {
        m_pObject = 0;
    }
    operator bool() const
    {
        return m_pObject != 0;
    }
    NiControllerSequence* operator->() const
    {
        return m_pObject;
    }
};

struct NiControllerManager
{
    uint8_t pad0[0xb0];
    NiControllerSequence** m_pBase;
    uint8_t padb8[0x4];
    uint32_t m_uiUsed;
};

void NiControllerManager_RemoveSequence_NiPointer(void*, NiControllerSequence*, NiPointer*);

void NiControllerManager_RemoveTempBlendSequences(NiControllerManager* manager)
{
    uint32_t i = 0;
    if (i < manager->m_uiUsed)
    {
        do
        {
            NiControllerSequence* sequence = manager->m_pBase[i];
            if (sequence->m68 != 0)
            {
                sequence->vf40(0.0f, 0);
            }
            NiPointer removed;
            NiControllerManager_RemoveSequence_NiPointer(manager, sequence, &removed);
            if (removed)
            {
                long count0 = _InterlockedDecrement(&removed.m_pObject->m_uiRefCount);
                if (count0 == 0)
                {
                    NiControllerSequence* obj = removed.m_pObject;
                    void** vt = *(void***)obj;
                    ((void (__stdcall *)(NiControllerSequence*))vt[1])(obj);
                }
            }
            ++i;
        } while (i < manager->m_uiUsed);
    }
    manager->m_uiUsed = 0;
}
}   // namespace ns_NiControllerManager_RemoveTempBlendSequences

// @f4 0x141c0f840
namespace ns_NiControllerManager_GetNiControllerManager {
class NiControllerManager;

struct NiTimeController {
    virtual void VFunc00();
    virtual void VFunc08();
    virtual void VFunc10();
    virtual void VFunc18();
    virtual void VFunc20();
    virtual void VFunc28();
    virtual void VFunc30();
    virtual void VFunc38();
    virtual void VFunc40();
    virtual void VFunc48();
    virtual void VFunc50();
    virtual void VFunc58();
    virtual void VFunc60();
    virtual void VFunc68();
    virtual void VFunc70();
    virtual void VFunc78();
    virtual void VFunc80();
    virtual void VFunc88();
    virtual void VFunc90();
    virtual void VFunc98();
    virtual void VFuncA0();
    virtual void VFuncA8();
    virtual void VFuncB0();
    virtual void VFuncB8();
    virtual void VFuncC0();
    virtual void VFuncC8();
    virtual void VFuncD0();
    virtual void VFuncD8();
    virtual void VFuncE0();
    virtual void VFuncE8();
    virtual void VFuncF0();
    virtual void VFuncF8();
    virtual void VFunc100();
    virtual void VFunc108();
    virtual void VFunc110();
    virtual void VFunc118();
    virtual void VFunc120();
    virtual void VFunc128();
    virtual void VFunc130();
    virtual NiControllerManager* IsNiControllerManager();

    uint8_t baseData[0x38];
    NiTimeController* next;
};

struct NiObjectNET {
    uint8_t baseData[0x18];
    NiTimeController* controllers;
};

class NiControllerManager {
public:
    static NiControllerManager* GetNiControllerManager(const NiObjectNET* apObject);
};

// src: PC_PDB_2019 0x141c0f840
NiControllerManager* NiControllerManager::GetNiControllerManager(const NiObjectNET* apObject)
{
    NiControllerManager* result = 0;
    if (apObject) {
        NiTimeController* controller = apObject->controllers;
        while (controller) {
            result = controller->IsNiControllerManager();
            if (result) {
                break;
            }
            controller = controller->next;
        }
    }
    return result;
}
}   // namespace ns_NiControllerManager_GetNiControllerManager

// @f4 0x141c0f8a0
namespace ns_NiControllerManager_ctor {
// NiControllerManager's own vtable and the vtable of its sequence array.
extern const unsigned char NiControllerManager_vftable[];
extern const unsigned char NiTObjectArray_NiPointer_NiControllerSequence_vftable[];

// Shared empty-scatter-table sentinel entry. // src: PDB 1.10.155
extern unsigned char BSTScatterTableKernel_deadbeef_NiControllerSequence[];

extern unsigned char MemoryManager_Instance_cbuffer[]; // MemoryManager allocation buffer
extern unsigned MemoryManager_Instance_uiinitFence;        // MemoryManager init fence

void MemoryManager_UpdateInitState(void* buffer, unsigned* fence);                                 // MemoryManager::UpdateInitState // src: PDB 1.10.155
void* MemoryManager_Allocate(void* buffer, size_t size, unsigned int align, bool zeroed);   // MemoryManager::Allocate // src: PDB 1.10.155
void NiTimeController_ctor(void* self);                                                    // NiTimeController::NiTimeController // src: PDB 1.10.155

struct BSAnimNoteListener; // src: PDB 1.10.155
BSAnimNoteListener* BSAnimNoteListener_ctor(BSAnimNoteListener* self); // BSAnimNoteListener::BSAnimNoteListener // src: PDB 1.10.155

// Object array of sequence pointers; it carries its own vtable. // src: PDB 1.10.155 NiTObjectArray<NiPointer<NiControllerSequence>>
struct NiSequenceArray
{
    const unsigned char* vftable; // 0x00
    void* m_pBase;                // 0x08
    uint16_t m_usMaxSize;         // 0x10
    uint16_t m_usSize;            // 0x12
    uint16_t m_usESize;           // 0x14
    uint16_t m_usGrowBy;          // 0x16

    // Default state of the array. // src: PDB 1.10.155 NiTArray
    void Construct()
    {
        m_usMaxSize = 0;
        m_usSize = 0;
        m_usESize = 0;
        m_usGrowBy = 0xAu;
        m_pBase = nullptr;
        vftable = NiTObjectArray_NiPointer_NiControllerSequence_vftable;
    }
};

// Plain set of sequence pointers. // src: PDB 1.10.155 NiTPrimitiveSet<NiControllerSequence *>
struct NiSequenceSet
{
    void* m_pBase;        // 0x00
    uint32_t m_uiAlloced; // 0x08
    uint32_t m_uiUsed;    // 0x0c

    void Construct()
    {
        m_pBase = nullptr;
        m_uiAlloced = 0;
        m_uiUsed = 0;
    }
};

// Scatter table keyed by sequence name; the empty policy bases leave the two
// gaps the compiler gives them. // src: PDB 1.10.155 BSTScatterTable<BSFixedString, NiControllerSequence *>
struct NiSequenceNameMap
{
    unsigned char gapTraits[8];    // empty BSTHashMapTraits base
    unsigned char gapPolicy[4];    // empty traits and hash-policy bases
    uint32_t uiSize;               // 0x0c
    uint32_t uiFree;               // 0x10
    uint32_t uiLastFree;           // 0x14
    void* pTerminator;             // 0x18
    unsigned char gapAllocator[8]; // empty heap-allocator base
    void* pTable;                  // 0x28

    void Construct()
    {
        uiSize = 0;
        uiFree = 0;
        uiLastFree = 0;
        pTable = nullptr;
        pTerminator = BSTScatterTableKernel_deadbeef_NiControllerSequence;
    }
};

// The animation controller manager. // src: PDB 1.10.155 NiControllerManager : NiTimeController
struct NiControllerManager
{
    const unsigned char* vftable;      // 0x00
    unsigned char gapBase[0x40];       // NiTimeController part, laid out by its constructor
    NiSequenceArray m_kSequenceArray;  // 0x48
    NiSequenceSet m_kActiveSequences;  // 0x60
    NiSequenceNameMap m_kStringMap;    // 0x70
    BSAnimNoteListener* pListener;     // 0xa0
    bool m_bCumulative;                // 0xa8
    unsigned char gapCumulative[7];    // 0xa9
    NiSequenceSet m_kTempBlendSeqs;    // 0xb0
    void* m_spObjectPalette;           // 0xc0
};

// NiControllerManager::NiControllerManager // src: PDB 1.10.155
NiControllerManager* __fastcall NiControllerManager_ctor(NiControllerManager* thisObj)
{
    NiTimeController_ctor(thisObj);
    thisObj->vftable = NiControllerManager_vftable;

    thisObj->m_kSequenceArray.Construct();
    thisObj->m_kActiveSequences.Construct();
    thisObj->m_kStringMap.Construct();

    thisObj->m_bCumulative = false;
    thisObj->m_kTempBlendSeqs.Construct();
    thisObj->m_spObjectPalette = nullptr;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    BSAnimNoteListener* listener = (BSAnimNoteListener*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x18, 0, false);
    if (listener != nullptr)
        thisObj->pListener = BSAnimNoteListener_ctor(listener);
    else
        thisObj->pListener = nullptr;

    return thisObj;
}
}   // namespace ns_NiControllerManager_ctor

// @f4 0x141c0f990
namespace ns_NiControllerManager_TargetIsRequiredType {
struct Node;

struct Child
{
    virtual void unknown000();
    virtual void unknown008();
    virtual Node* unknown010();
};

struct Object
{
    uint8_t unknown000[0x38];
    Child* unknown038;
};

struct Node
{
    uint8_t unknown000[0x08];
    Node* unknown008;
};

extern Node NiAVObject_ms_RTTI;

bool NiControllerManager_TargetIsRequiredType(Object* object)
{
    Child* child = object->unknown038;
    if (child == nullptr)
        return false;
    Node* node = child->unknown010();
    if (node == nullptr)
        return false;
    do
    {
        if (node == &NiAVObject_ms_RTTI)
            return true;
        node = node->unknown008;
    } while (node != nullptr);
    return false;
}
}   // namespace ns_NiControllerManager_TargetIsRequiredType

// @f4 0x141c0f9e0
namespace ns_NiControllerManager_CreateTempBlendSequence {
struct vc0 {
    virtual void s0();
    virtual void s1(__int64);
};
struct IntHolder {
    volatile int value;
};

extern unsigned char atexit_BSFixedString_QEmptyString_empty[];
extern unsigned char str_empty[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char MemoryManager_Instance_uiinitFence[];
extern unsigned char BSFixedString_QEmptyString_empty[];
extern unsigned char BSFixedString_QEmptyString_local_static_guard[];
extern "C" int atexit(void (*)(void));
__int64 MemoryManager_Allocate(__int64, int, int, int);
void MemoryManager_UpdateInitState(__int64, __int64);
__int64 BSFixedString_ctor_char(__int64, const char*);
void BSFixedString_dtor(__int64);
void BSFixedString_operator_assign(__int64, __int64);
void NiControllerManager_AddSequence(__int64, __int64, __int64, int);
void NiTSet_Realloc_NiPointer(__int64, int);
__int64 NiControllerSequence_ctor_BSFixedString(__int64, __int64, int, int);
void NiControllerSequence_ClearTargets(__int64);
void NiControllerSequence_PopulatePoseSequence(__int64, __int64, int, __int64, unsigned char);

__int64 NiControllerManager_CreateTempBlendSequence(__int64 a0, __int64 a1, __int64 a2)
{
    unsigned int v1009;
    unsigned int v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1013;
    __int64 v1014;
    IntHolder v_lh0;
    __int64 v1015;
    unsigned int v1016;
    __int64 v1017;
    __int64 v1018;
    unsigned char v1019;
    __int64 v1020;
    __int64 v1021;
    __int64 v1035;
    unsigned int v1036;
    unsigned int v1037;
    unsigned int v1038;
    __int64 v1043;
    unsigned int v1052;
    __int64 v1053;
    __int64 v1054;
    __int64 v1055;
    __int64 v1060;
    unsigned int v1069;
    unsigned int v1070;
    __int64 v1071;
    __int64 v1072;
    __int64 v1077;
    __int64 v1086;
    __int64 v1100;
    unsigned int v1101;
    unsigned int v1102;
    __int64 v1103;
    __int64 v1117;
    __int64 v1118;
    __int64 v1120;
    unsigned int v1121;
    __int64 v1122;
    __int64 v1123;
    __int64 v1137;
    __int64 v1138;
    unsigned int v1152;
    unsigned int v1153;
    __int64 v1154;
    __int64 v1155;
    __int64 v1169;
    __int64 v1183;
    unsigned int v1184;
    __int64 v1185;
    __int64 v1186;
    __int64 v1200;
    __int64 v1214;
    __int64 v1215;
    __int64 v1216;
    __int64 v1230;
    unsigned int v1231;
    __int64 v1232;
    __int64 v1233;
    __int64 v1247;
    __int64 v_lh1;
    unsigned char t21;
    __int64 t25;
    int t27;
    __int64 t32;
    __int64 t35;
    int t37;
    __int64 t39;
    int t41;
    __int64 t46;
    int t48;
    unsigned char t51;
    v1009 = (unsigned int)(*(int*)((char*)((__int64)(a0)) + 188));
    v1010 = (unsigned int)(*(int*)((char*)((__int64)(a1)) + 24));
    v1011 = (unsigned int)((unsigned int)0);
    v1012 = (__int64)((__int64)(a2));
    v1013 = (__int64)((__int64)(a1));
    v1014 = (__int64)((__int64)(a0));
    v_lh0.value = (int)((unsigned int)(v1011));
    v1015 = (unsigned int)((unsigned int)(v1011));
    v1016 = (unsigned int)((unsigned int)(v1011));
    if (v1009 != (unsigned int)0) {
        v1017 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 176));
        LocalL:;
        v1018 = (__int64)(*(__int64*)((char*)(v1017)));
        if ((int)*(int*)((char*)(v1018) + 104) != (int)((unsigned int)(v1015))) {
            v1016 = (unsigned int)(v1016 + (unsigned int)1);
            v1017 = (__int64)(v1017 + (__int64)8);
            if (v1016 < v1009) goto LocalL;
            goto LCopy;
        }
        v1015 = (__int64)(v1018);
    }
    LCopy:;
    v1019 = (unsigned char)((unsigned char)0);
    if (v1015 == (__int64)0) {
        if ((int)(*(int*)MemoryManager_Instance_uiinitFence) != (int)2) {
            v1020 = (__int64)((__int64)MemoryManager_Instance_uiinitFence);
            v1021 = (__int64)((__int64)MemoryManager_Instance_cbuffer);
            MemoryManager_UpdateInitState((__int64)(v1021), (__int64)(v1020));
        }
        v1035 = (__int64)((__int64)MemoryManager_Instance_cbuffer);
        v1036 = (unsigned int)((unsigned int)0);
        v1037 = (unsigned int)((unsigned int)0);
        v1038 = (unsigned int)((int)184);
        v1043 = (__int64)MemoryManager_Allocate((__int64)(v1035), (int)((int)(v1038)), (int)((int)(v1037)), (int)((int)(v1036)));
        v1052 = (unsigned int)((int)1);
        v1053 = (__int64)(v1043);
        if (v1043 != (__int64)0) {
            v1054 = (__int64)(const char*)"__TempBlendSequence__";
            v1055 = (__int64)((__int64)&v_lh1);
            v1011 = (unsigned int)(v1052);
            v1060 = (__int64)BSFixedString_ctor_char((__int64)(v1055), (const char*)v1054);
            v1069 = (unsigned int)(v1052 + (unsigned int)11);
            v1070 = (unsigned int)(v1010);
            v1071 = (__int64)(v1060);
            v1072 = (__int64)(v1053);
            v1077 = (__int64)NiControllerSequence_ctor_BSFixedString((__int64)(v1072), (__int64)(v1071), (int)((int)(v1070)), (int)((int)(v1069)));
            v1015 = (__int64)(v1077);
        } else {
            v1015 = (__int64)(v1011);
        }
        t21 = (unsigned char)((unsigned char)(v1052) & (unsigned char)(v1011));
        if (t21 != (unsigned char)0) {
            v1086 = (__int64)((__int64)&v_lh1);
            BSFixedString_dtor((__int64)(v1086));
        }
        if (v1015 != (__int64)0) {
            t25 = (__int64)((__int64)&*(int*)((char*)(v1015) + 8));
            t27 = (int)_InterlockedIncrement((long*)(t25));
        }
        v1100 = (__int64)(v1014 + (__int64)176);
        v1101 = (unsigned int)(*(int*)((char*)(v1100) + 8));
        if ((int)*(int*)((char*)(v1100) + 12) == (int)(v1101)) {
            if (v1101 != (unsigned int)0) {
                v1052 = (unsigned int)(v1101 + v1101);
            }
            v1102 = (unsigned int)(v1052);
            v1103 = (__int64)(v1100);
            NiTSet_Realloc_NiPointer((__int64)(v1103), (int)((int)(v1102)));
        }
        v1117 = (unsigned int)(*(int*)((char*)(v1100) + 12));
        v1118 = (__int64)(*(__int64*)((char*)(v1100)));
        t32 = (__int64)(v1117 << (int)3);
        v1120 = (__int64)(v1118 + t32);
        v1121 = (unsigned int)((unsigned int)(v1117) + (unsigned int)1);
        *(int*)((char*)(v1100) + 12) = (int)(v1121);
        v1122 = (__int64)(*(__int64*)((char*)(v1120)));
        if (v1122 != v1015) {
            if (v1015 != (__int64)0) {
                t35 = (__int64)((__int64)&*(int*)((char*)(v1015) + 8));
                t37 = (int)_InterlockedIncrement((long*)(t35));
            }
            *(__int64*)((char*)(v1120)) = (__int64)(v1015);
            if (v1122 != (__int64)0) {
                t39 = (__int64)((__int64)&*(int*)((char*)(v1122) + 8));
                t41 = (int)_InterlockedDecrement((long*)(t39));
                if (t41 == (int)0) {
                    v1123 = (__int64)(*(__int64*)((char*)(v1122)));
                    ((vc0*)(v1122))->s1((__int64)(v1120));
                }
            }
        }
        if (v1015 != (__int64)0) {
            t46 = (__int64)((__int64)&*(int*)((char*)(v1015) + 8));
            t48 = (int)_InterlockedDecrement((long*)(t46));
            if (t48 == (int)0) {
                v1137 = (__int64)(*(__int64*)((char*)(v1015)));
                v1138 = (__int64)(v1015);
                ((void (*)(__int64))(*(__int64*)((char*)(v1137) + 8)))((__int64)(v1138));
            }
        }
        v1152 = (unsigned int)((int)(*(int*)BSFixedString_QEmptyString_local_static_guard));
        t51 = (unsigned char)((unsigned char)(v1152) & (unsigned char)1);
        if (t51 == (unsigned char)0) {
            v1153 = (unsigned int)(v1152 | (unsigned int)1);
            v1154 = (__int64)(const char*)str_empty;
            v1155 = (__int64)((__int64)BSFixedString_QEmptyString_empty);
            *(int*)BSFixedString_QEmptyString_local_static_guard = (int)(v1153);
            BSFixedString_ctor_char((__int64)(v1155), (const char*)v1154);
            v1169 = (__int64)((__int64)atexit_BSFixedString_QEmptyString_empty);
            atexit((void (*)(void))v1169);
        }
        v1183 = (__int64)((__int64)BSFixedString_QEmptyString_empty);
        v1184 = (unsigned int)((unsigned int)0);
        v1185 = (__int64)(v1015);
        v1186 = (__int64)(v1014);
        NiControllerManager_AddSequence((__int64)(v1186), (__int64)(v1185), (__int64)(v1183), (int)((int)(v1184)));
    } else {
        v1200 = (__int64)(v1015);
        NiControllerSequence_ClearTargets((__int64)(v1200));
        if ((__int64)*(__int64*)((char*)(v1015) + 96) == v1011) {
            *(__int64*)((char*)(v1015) + 96) = (__int64)(v1014);
        }
        v1214 = (__int64)(*(__int64*)((char*)(v1014) + 56));
        v1215 = (__int64)(v1015 + (__int64)136);
        v1216 = (__int64)(v1214 + (__int64)16);
        BSFixedString_operator_assign((__int64)(v1215), (__int64)(v1216));
        v1019 = (unsigned char)((unsigned char)1);
    }
    v1230 = (__int64)(v1012);
    v1231 = (unsigned int)(v1010);
    v1232 = (__int64)(v1015);
    v1233 = (__int64)(v1013);
    NiControllerSequence_PopulatePoseSequence((__int64)(v1233), (__int64)(v1232), (int)((int)(v1231)), (__int64)(v1230), (unsigned char)(v1019));
    v1247 = (__int64)(v1015);
    return (__int64)(v1247);
}
}   // namespace ns_NiControllerManager_CreateTempBlendSequence

// @f4 0x141c0fbf0
namespace ns_CreateNS_NiControllerManager_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiControllerManager_CreateObject();

void CreateNS_NiControllerManager_Create(void)
{
    NiControllerManager_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiControllerManager_Create

// @f4 0x141c0fc00
namespace ns_BSTScatterTableBase_KillTable_NiControllerSequence {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void BSFixedString_dtor(Slot* slot);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void BSTScatterTableBase_KillTable_NiControllerSequence(Container* container, void (*callback)(Slot*, void**), bool release)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    callback(slot, &slot->field_08);
                    slot->field_10 = 0;
                    BSFixedString_dtor(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (release) {
            void* memory = container->data;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_NiControllerSequence

// @f4 0x141c0fcc0
namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_NiControllerSequence_NoOpPreviousValueFunctor {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry* m_next;     // 10

	ScatterEntry(const BSFixedString& a_key, void* const& a_value, ScatterEntry* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC_uint64(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_NiControllerSequence(ScatterEntry* a_entry, ScatterEntry* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry* m_eolPtr;   // 10

	ScatterEntry* BSTScatterTableKernel_GetNewEntry_NiControllerSequence(ScatterEntry* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry* Find(ScatterEntry* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_BSFixedString_NiControllerSequence_NoOpPreviousValueFunctor(ScatterEntry* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable::BSTScatterTableKernel_SetAt_BSFixedString_NiControllerSequence_NoOpPreviousValueFunctor(ScatterEntry* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_NiControllerSequence(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC_uint64(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_NiControllerSequence(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry_NiControllerSequence(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_NiControllerSequence_NoOpPreviousValueFunctor

// @f4 0x141c0fe30
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_NiControllerSequence_BSTScatterTableKernel {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_NiControllerSequence(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSFixedString_NiControllerSequence_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSFixedString_NiControllerSequence_BSTScatterTableKernel(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSFixedString_NiControllerSequence_NoOpPreviousValueFunctor(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_NiControllerSequence(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_NiControllerSequence_BSTScatterTableKernel

// @f4 0x141c0ff60
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_NiControllerSequence_ctor {
void BSFixedString_ctor_2(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_BSFixedString_NiControllerSequence_ctor(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor_2(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_NiControllerSequence_ctor

// @f4 0x141c0ff90
namespace ns_BSTScatterTableEntry_ctor_NiControllerSequence {
extern "C" {
void BSFixedString_ctor_2(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor_NiControllerSequence(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor_NiControllerSequence(uint64_t a, const void* s, const uint64_t& v) {
    BSFixedString_ctor_2(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace ns_BSTScatterTableEntry_ctor_NiControllerSequence

// @f4 0x141c10060
namespace ns_NiTArray_ctor_NiControllerSequence {
// NiTArray<NiPointer<NiControllerSequence>, NiTNewInterface<NiPointer<NiControllerSequence>>> (Gamebryo array: base, max size, size, used size, grow-by).  src: RTTI
struct NiTArray_NiPointer_NiControllerSequence {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtable of NiTArray<NiPointer<NiControllerSequence>, NiTNewInterface<NiPointer<NiControllerSequence>>> (src: RTTI)
extern const void* const NiTArray_vftable_NiControllerSequence[];
// NiTNewInterface allocation (count elements)
void* NiTNewInterface_NiPointer_NiControllerSequence_Allocate(size_t count);

// src: RTTI: constructor of NiTArray<NiPointer<NiControllerSequence>, NiTNewInterface<NiPointer<NiControllerSequence>>>(maxSize, growBy)
NiTArray_NiPointer_NiControllerSequence* ConstructNiTArray_NiPointer_NiControllerSequence(NiTArray_NiPointer_NiControllerSequence* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = NiTArray_vftable_NiControllerSequence;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)NiTNewInterface_NiPointer_NiControllerSequence_Allocate(maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    return array;
}
}   // namespace ns_NiTArray_ctor_NiControllerSequence

// @f4 0x141c100b0
namespace ns_NiTObjectArray_NiPointer_NiControllerSequence_ctor {
// NiTObjectArray<NiPointer<NiControllerSequence>>::NiTObjectArray(maxSize, growBy)
// src: RTTI (vtables of NiTArray / NiTObjectArray for NiPointer<NiControllerSequence>)

class NiControllerSequence;

template <class T> class NiPointer
{
public:
    T* m_pObject;
};

template <class T> class NiTNewInterface
{
public:
    // Allocate(uiNumElements): new T[uiNumElements], one out-of-line copy per element type
    static T* NiTNewInterface_NiPointer_NiControllerSequence_Allocate(unsigned int uiNumElements);
};

template <class T, class TAlloc> class NiTArray
{
public:
    NiTArray(unsigned short maxSize, unsigned short growBy)
    {
        m_usMaxSize = maxSize;
        m_usGrowBy = growBy;
        m_usSize = 0;
        m_usESize = 0;
        if (m_usMaxSize > 0)
            m_pBase = TAlloc::NiTNewInterface_NiPointer_NiControllerSequence_Allocate(m_usMaxSize);
        else
            m_pBase = 0;
    }
    virtual ~NiTArray() {}

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T> class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> >
{
public:
    NiTObjectArray(unsigned short maxSize, unsigned short growBy)
        : NiTArray<T, NiTNewInterface<T> >(maxSize, growBy)
    {
    }
    virtual ~NiTObjectArray() {}
};

template NiTObjectArray<NiPointer<NiControllerSequence> >::NiTObjectArray(unsigned short, unsigned short);
}   // namespace ns_NiTObjectArray_NiPointer_NiControllerSequence_ctor

// @f4 0x141c10110
namespace ns_NiTObjectSet_NiPointer_NiControllerSequence_ctor {
void* NiTNewInterface_NiPointer_NiControllerSequence_Allocate(uint32_t count);

// A buffer of count slots, allocated up front.  src: reasoned name
class SlotBuffer {
public:
    SlotBuffer(uint32_t count);

    void* data;
    uint32_t capacity;
    uint32_t size;
};

SlotBuffer::SlotBuffer(uint32_t count) {
    if (count) {
        data = NiTNewInterface_NiPointer_NiControllerSequence_Allocate(count);
    } else {
        data = 0;
    }
    capacity = count;
    size = 0;
}
}   // namespace ns_NiTObjectSet_NiPointer_NiControllerSequence_ctor

// @f4 0x141c10150
namespace ns_NiTPrimitiveSet_NiControllerSequence_ctor {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
	unsigned int uc;
};

unsigned __int64 NiMalloc_uint64(unsigned __int64);

Object* NiTPrimitiveSet_NiControllerSequence_ctor(Object* apThis, unsigned int auiArg1)
{
	if ((unsigned int)auiArg1)
	{
	unsigned __int64 r0 = NiMalloc_uint64((unsigned __int64)((unsigned int)auiArg1) << 3);
	apThis->u0 = r0;
	}
	else
	{
	apThis->u0 = 0;
	}
	apThis->u8 = (unsigned int)auiArg1;
	apThis->uc = 0;
	return apThis;
}
}   // namespace ns_NiTPrimitiveSet_NiControllerSequence_ctor

// @f4 0x141c101a0
namespace ns_NiTSet_NiControllerSequence_NiTMallocInterface_NiControllerSequence_ctor {
// Allocates a raw byte block; returns its base address.
extern "C" void* NiMalloc_uint64(uint64_t byteCount);

// A dynamically sized array: a pointer to its storage followed by its capacity and element count.
struct ArrayStorage {
    void* data;          // +0x00
    uint32_t capacity;   // +0x08
    uint32_t size;       // +0x0c
};

// Initialises an array with room for count eight-byte elements.  src: layout shared with BSTArray.
ArrayStorage* NiTSet_NiControllerSequence_NiTMallocInterface_NiControllerSequence_ctor(ArrayStorage* self, uint32_t count) {
    if (count)
        self->data = NiMalloc_uint64((uint64_t)count * 8);
    else
        self->data = 0;
    self->capacity = count;
    self->size = 0;
    return self;
}
}   // namespace ns_NiTSet_NiControllerSequence_NiTMallocInterface_NiControllerSequence_ctor

// @f4 0x141c101f0
namespace ns_NiTSet_ctor {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
	unsigned int uc;
};

unsigned __int64 NiTNewInterface_NiPointer_NiControllerSequence_Allocate(unsigned int);

Object* NiTSet_ctor(Object* apThis, unsigned int auiArg1)
{
	if ((unsigned int)auiArg1)
	{
	unsigned __int64 r0 = NiTNewInterface_NiPointer_NiControllerSequence_Allocate((unsigned int)auiArg1);
	unsigned __int64 v0 = r0;
	apThis->u0 = v0;
	}
	else
	{
	apThis->u0 = 0;
	}
	apThis->u8 = (unsigned int)auiArg1;
	apThis->uc = 0;
	return apThis;
}
}   // namespace ns_NiTSet_ctor

// @f4 0x141c102b0
namespace ns_BSTScatterTableBase_dtor_NiControllerSequence {
// One chained hash-table slot.
struct HashEntry
{
    void* key;        // 00
    void* value;      // 08
    HashEntry* next;  // 10
};

// The table: bucket array at 0x20.
struct HashTable
{
    int unk00;
    uint32_t count;    // 04
    uint32_t limit;    // 08
    uint32_t unk0C;    // 0C
    void* end;         // 10
    int unk18;
    HashEntry* buckets;  // 20
};

extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void BSTScatterTableKernel_NoOpFunctor_NiControllerSequence(HashEntry* entry, void** value);
void BSFixedString_dtor(HashEntry* entry);
void MemoryManager_UpdateInitState(void* global, void* flag);
void MemoryManager_Deallocate(void* global, void* block, int mode);

// Releases every node of the table and frees its bucket array.
void BSTScatterTableBase_dtor_NiControllerSequence(HashTable* table)
{
    HashEntry* entry = table->buckets;
    if (entry != 0)
    {
        uint32_t remaining = table->count;
        while (remaining != 0)
        {
            --remaining;
            if (entry->next != 0)
            {
                BSTScatterTableKernel_NoOpFunctor_NiControllerSequence(entry, &entry->value);
                entry->next = 0;
                BSFixedString_dtor(entry);
            }
            ++entry;
        }
        entry = table->buckets;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, entry, 0);
        table->count = 0;
        table->limit = 0;
        table->buckets = 0;
        table->unk0C = 0;
    }
    else
    {
        table->count = 0;
        table->limit = 0;
        table->unk0C = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_NiControllerSequence

// @f4 0x141c10480
namespace ns_BSTScatterTableEntry_operator_assign_NiControllerSequence {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned __int64 u10;
};

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned __int64 u10;
};

void BSFixedString_operator_assign();

Object* BSTScatterTableEntry_operator_assign_NiControllerSequence(Object* apThis, Arg1* apArg1)
{
	BSFixedString_operator_assign();
	apThis->u8 = apArg1->u8;
	apThis->u10 = apArg1->u10;
	return apThis;
}
}   // namespace ns_BSTScatterTableEntry_operator_assign_NiControllerSequence

// @f4 0x141c104c0
namespace ns_NiPointer_NiControllerSequence_operator_assign_NiControllerManager {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_NiControllerSequence_operator_assign_NiControllerManager(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace ns_NiPointer_NiControllerSequence_operator_assign_NiControllerManager

// @f4 0x141c10500
namespace ns_NiPointer_NiControllerSequence_operator_assign_NiControllerManager_2 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_NiControllerSequence_operator_assign_NiControllerManager_2(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_NiControllerSequence_operator_assign_NiControllerManager_2

// @f4 0x141c10640
namespace ns_NiPointer_NiControllerSequence_vector_deleting_dtor {
// src: PC_PDB_2019 0x14282c700

extern "C" char MemoryManager_Instance_cbuffer[];        // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;      // uiinitFence

struct NiTexture
{
    void** vtbl;
    volatile long m_uiRefCount;
};

struct NiPointer
{
    NiTexture* m_pObject;
};

class MemoryManager
{
protected:
    static void UpdateInitState(char* buf, unsigned int* fence);

public:
    void Deallocate(void* p, bool b);

    static void FreeBlock(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)MemoryManager_Instance_cbuffer)->Deallocate(block, false);
    }
};

static inline void Release(NiTexture* o)
{
    if (o)
    {
        long r = _InterlockedDecrement(&o->m_uiRefCount);
        if (!r)
        {
            void** vt = o->vtbl;
            ((void (*)(NiTexture*))vt[1])(o);
        }
    }
}

void* NiPointer_NiControllerSequence_vector_deleting_dtor(NiPointer* self, unsigned int flags)
{
    if (flags & 2)
    {
        char* header = (char*)self - 8;
        int count = *(int*)header;
        NiPointer* p = self + count;
        while (--count >= 0)
            Release((--p)->m_pObject);
        if (flags & 1)
            MemoryManager::FreeBlock(header);
        return header;
    }
    Release(self->m_pObject);
    if (flags & 1)
        MemoryManager::FreeBlock(self);
    return self;
}
}   // namespace ns_NiPointer_NiControllerSequence_vector_deleting_dtor

// @f4 0x141c10730
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_NiControllerSequence {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_NiControllerSequence(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_NiControllerSequence

// @f4 0x141c10790
namespace ns_NiTArray_scalar_deleting_dtor_NiControllerSequence {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char NiTArray_vftable_NiControllerSequence;

struct ArrayObject {
    void* vtable;
    void* items;
};

void NiTNewInterface_NiPointer_NiControllerSequence_Deallocate(void* memory);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* NiTArray_scalar_deleting_dtor_NiControllerSequence(ArrayObject* self, uint32_t flags)
{
    self->vtable = &NiTArray_vftable_NiControllerSequence;
    NiTNewInterface_NiPointer_NiControllerSequence_Deallocate(self->items);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }

    return self;
}
}   // namespace ns_NiTArray_scalar_deleting_dtor_NiControllerSequence

// @f4 0x141c10800
namespace ns_NiTObjectArray_NiPointer_NiControllerSequence_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char NiTArray_vftable_NiControllerSequence;

struct ArrayObject {
    void* vtable;
    void* items;
};

void NiTNewInterface_NiPointer_NiControllerSequence_Deallocate(void* memory);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* NiTObjectArray_NiPointer_NiControllerSequence_scalar_deleting_dtor(ArrayObject* self, uint32_t flags)
{
    self->vtable = &NiTArray_vftable_NiControllerSequence;
    NiTNewInterface_NiPointer_NiControllerSequence_Deallocate(self->items);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }

    return self;
}
}   // namespace ns_NiTObjectArray_NiPointer_NiControllerSequence_scalar_deleting_dtor

// @f4 0x141c10870
namespace ns_BSAnimNoteListener_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSAnimNoteListener_dtor(void*, int);

void* BSAnimNoteListener_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSAnimNoteListener_dtor(apArg1, apArg2);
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
}   // namespace ns_BSAnimNoteListener_scalar_deleting_dtor

// @f4 0x141c108d0
namespace ns_NiControllerManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiControllerManager_dtor(void*, int);

void* NiControllerManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiControllerManager_dtor(apArg1, apArg2);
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
}   // namespace ns_NiControllerManager_scalar_deleting_dtor

// @f4 0x141c10940
namespace ns_NiTSet_Add {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    Object5* m0; // +0x0
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void vf1(void*);
    int m8; // +0x8
};


void NiTSet_Realloc_NiPointer(Object*, int);

void NiTSet_Add(Object* apArg1, Object3* apArg2)
{
    if (apArg1->mc == apArg1->m8)
    {
        NiTSet_Realloc_NiPointer(apArg1, apArg1->m8 ? apArg1->m8 + apArg1->m8 : 1);
    }
    Object2* value4 = (Object2*)((int8_t*)apArg1->m0 + ((unsigned __int64)(unsigned int)apArg1->mc) * 8);
    auto t1 = apArg1->mc;
    apArg1->mc = t1 + 1;
    if ((void*)value4->m0 != (void*)apArg2->m0)
    {
        Object5* value8;
        void* value7 = (&apArg2->m0)[0];

        value8 = value4->m0;
        if (apArg2->m0 != 0)
        {
            void* value5 = value4->m0;
            void* value6 = apArg2->m0;
            _InterlockedIncrement((long*)&apArg2->m0->m8);
            value7 = value6;
            value8 = (Object5*)value5;
        }
        value4->m0 = (Object5*)value7;
        if (0 != value8)
        {
            unsigned long count0 = _InterlockedDecrement((long*)&value8->m8);
            if (count0 == 0)
            {
                value8->vf1(value4);
            }
        }
    }
}
}   // namespace ns_NiTSet_Add

// @f4 0x141c109b0
namespace ns_NiTArray_AddLastEmpty {
class NiControllerSequence {
public:
    virtual void Unk0();
    virtual void Delete();

    volatile long m_uiRefCount;
};

template <class T> class NiPointer {
public:
    T* m_pObject;
};

template <class T> class NiTNewInterface {};

// src: PC_PDB_2019 0x141c109b0
template <class T, class Alloc>
class NiTArray {
public:
    virtual void Unk00() {}

    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;

    unsigned int AddLastEmpty(const T& element);
    void SetAt(unsigned int index, const T& element);
    void SetSize(unsigned int size);
};

// src: PC_PDB_2019 0x141c109b0
template <class T, class Alloc>
unsigned int NiTArray<T, Alloc>::AddLastEmpty(const T& element)
{
    bool bNull = element.m_pObject == 0;
    if (bNull & bNull)
        return (unsigned int)-1;

    if (m_usESize < m_usSize)
    {
        short index = (short)m_usSize;
        for (short i = (short)m_usSize - 1; i >= 0; i--)
        {
            bool bEmpty = m_pBase[i].m_pObject == 0;
            if (bEmpty & bEmpty)
                index = i;
            else if (index != m_usSize)
                break;
        }

        if (index != m_usSize)
        {
            NiControllerSequence** slot = &m_pBase[index].m_pObject;
            NiControllerSequence* oldObject = *slot;
            NiControllerSequence* newObject = element.m_pObject;
            if (oldObject != newObject)
            {
                if (newObject)
                    _InterlockedIncrement(&newObject->m_uiRefCount);
                *slot = newObject;
                if (oldObject)
                {
                    long count0 = _InterlockedDecrement(&oldObject->m_uiRefCount);
                    if (count0 == 0)
                        oldObject->Delete();
                }
            }
            ++m_usESize;
            return (unsigned int)index;
        }
    }

    unsigned int result = (unsigned int)m_usSize;
    if (result >= (unsigned int)m_usMaxSize)
        SetSize(result + m_usGrowBy);
    SetAt(result, element);
    return result;
}

template unsigned int NiTArray<NiPointer<NiControllerSequence>, NiTNewInterface<NiPointer<NiControllerSequence> > >::AddLastEmpty(const NiPointer<NiControllerSequence>& element);
}   // namespace ns_NiTArray_AddLastEmpty

// @f4 0x141c10ad0
namespace ns_BSTScatterTableHeapAllocator_Allocate_NiControllerSequence {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_NiControllerSequence(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_NiControllerSequence

// @f4 0x141c10c50
namespace ns_NiControllerManager_BlendFromSequence_NiControllerSequence {
// Resolve the name argument.
void* BSFixedString_QString(void* name);
// The worker.
void NiControllerSequence_StartBlend_char(void* first, void* second, float scale, void* resolved, int32_t mode, float a, float b, void* extra);

// Forward to NiControllerSequence_StartBlend_char, resolving the name first (the first argument is unused).
void NiControllerManager_BlendFromSequence(void* unused, void* first, void* second, float scale, void* name, int32_t mode, float a, float b, void* extra)
{
    void* resolved = BSFixedString_QString(name);
    NiControllerSequence_StartBlend_char(first, second, scale, resolved, mode, a, b, extra);
}
}   // namespace ns_NiControllerManager_BlendFromSequence_NiControllerSequence

// @f4 0x141c10d40
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NiBlendAccumTransformInterpolator_ClearAccumulatedTransform {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

struct NiQuaternion {
    float components[4];
};

extern "C" const NiPoint3 NiQuatTransform_INVALID_TRANSLATE;
extern "C" const NiQuaternion NiQuatTransform_INVALID_ROTATE;
extern "C" const NiPoint3 NiPoint3_ZERO;
extern "C" const NiQuaternion NiQuaternion_IDENTITY;
extern "C" const float NiQuatTransform_INVALID_SCALE;

class NiQuatTransform {
public:
    NiQuatTransform() : translation(NiQuatTransform_INVALID_TRANSLATE), rotation(NiQuatTransform_INVALID_ROTATE), scale(NiQuatTransform_INVALID_SCALE) {}

    NiPoint3 translation;
    NiQuaternion rotation;
    float scale;
};

class NiBlendInterpolator {
protected:
    unsigned char interpolatorState[0x1a];
    unsigned char m_ucInterpCount;
    unsigned char interpolatorData[0x2d];
};

class NiBlendAccumTransformInterpolator : public NiBlendInterpolator {
public:
    void ClearAccumulatedTransform();

private:
    struct AccumArrayItem;
    NiQuatTransform m_kAccumulatedTransformValue;
    AccumArrayItem* m_pkAccumArray;
    bool m_bReset;
};

static_assert(sizeof(NiBlendAccumTransformInterpolator) == 120, "accumulation layout");

// src: PC_PDB_2019 0x141c10d40
void NiBlendAccumTransformInterpolator::ClearAccumulatedTransform()
{
    if (m_ucInterpCount == 1) {
        NiQuatTransform invalidPose;
        m_kAccumulatedTransformValue = invalidPose;
    } else {
        NiQuatTransform& pose = m_kAccumulatedTransformValue;
        pose.translation = NiPoint3_ZERO;
        for (unsigned int index = 0; index < 4; ++index)
            memcpy(&pose.rotation.components[index], &NiQuaternion_IDENTITY.components[index], sizeof(float));
        pose.scale = 1.0f;
    }
    m_bReset = true;
}
}   // namespace ns_NiBlendAccumTransformInterpolator_ClearAccumulatedTransform
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141c10e40
namespace ns_BSTScatterTableKernel_ConstructEntry_NiControllerSequence {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void BSFixedString_ctor_2(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry_NiControllerSequence(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    BSFixedString_ctor_2(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_NiControllerSequence

// @f4 0x141c10e90
namespace ns_BSTScatterTableHeapAllocator_Deallocate_NiControllerSequence {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_NiControllerSequence(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_NiControllerSequence

// @f4 0x141c10ee0
namespace ns_NiTNewInterface_NiPointer_NiControllerSequence_Deallocate {
struct RefCounted {
    virtual void Slot0();
    virtual void DeleteThis();
    uint32_t field_08;
};

struct ArrayHeader {
    int count;
    int field_04;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Releases every reference held in a counted array of objects and frees the array block.
void NiTNewInterface_NiPointer_NiControllerSequence_Deallocate(RefCounted** items)
{
    if (items) {
        ArrayHeader* header = reinterpret_cast<ArrayHeader*>(items) - 1;
        int count = header->count;
        RefCounted** cursor = items + count;
        while (--count >= 0) {
            RefCounted* object = *--cursor;
            if (object) {
                uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&object->field_08));
                if (newRefCount == 0)
                    object->DeleteThis();
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, header, false);
    }
}
}   // namespace ns_NiTNewInterface_NiPointer_NiControllerSequence_Deallocate

// @f4 0x141c11060
namespace ns_BSTHashMapBase_GetAt_NiControllerSequence_BSTScatterTableHeapAllocator {
void BSFixedString_operator_assign(void* source, void* target);

struct TargetData
{
    uint8_t unknown000[8];
    void* unknown008;
};

struct HandleData
{
    TargetData* target;
};

void BSTHashMapBase_GetAt_NiControllerSequence_BSTScatterTableHeapAllocator(void* object, HandleData* handle, void* source, void** result)
{
    if (handle->target != NULL)
    {
        BSFixedString_operator_assign(source, handle->target);
        *result = handle->target->unknown008;
    }
}
}   // namespace ns_BSTHashMapBase_GetAt_NiControllerSequence_BSTScatterTableHeapAllocator

// @f4 0x141c110b0
namespace ns_BSTScatterTableBase_GetAtImpl_NiControllerSequence_ConstIterator {
void BSFixedString_operator_assign(void* source, void* target);

struct TargetData
{
    uint8_t unknown000[8];
    void* unknown008;
};

struct HandleData
{
    TargetData* target;
};

void BSTScatterTableBase_GetAtImpl_NiControllerSequence_ConstIterator(void* object, HandleData* handle, void* source, void** result)
{
    if (handle->target != NULL)
    {
        BSFixedString_operator_assign(source, handle->target);
        *result = handle->target->unknown008;
    }
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_NiControllerSequence_ConstIterator

// @f4 0x141c11100
namespace ns_BSTScatterTableKernel_GetNewEntry_NiControllerSequence {
// BSTScatterTableEntry<BSFixedString, NiControllerSequence*>: one slot of the hash table.
struct BSFixedStringNiControllerSequenceEntry {
    void* key;
    void* value;
    BSFixedStringNiControllerSequenceEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values NiControllerSequence*: the counts of a hash table.
struct BSFixedStringNiControllerSequenceEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringNiControllerSequenceEntry* GetNewEntry(BSFixedStringNiControllerSequenceEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringNiControllerSequenceEntry* BSFixedStringNiControllerSequenceEntryKernel::GetNewEntry(BSFixedStringNiControllerSequenceEntry* entries)
{
    BSFixedStringNiControllerSequenceEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_NiControllerSequence

// @f4 0x141c11180
namespace ns_NiControllerManager_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiControllerManager_ms_RTTI;

class NiControllerManager {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiControllerManager::GetRTTI() const
{
    return &NiControllerManager_ms_RTTI;
}
}   // namespace ns_NiControllerManager_GetRTTI

// @f4 0x141c11190
namespace ns_NiTSet_GetSize_NiPointer {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
};
int NiTSet_GetSize_NiPointer(const UnknownRecord* record)
{
    return record->unk0c;
}
}   // namespace ns_NiTSet_GetSize_NiPointer

// @f4 0x141c111a0
namespace ns_NiTimeController_GetTarget {
// Object whose pointer field at 0x38 is read below; earlier fields are unknown.
class Unk {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;

    void* NiTimeController_GetTarget();
};

static_assert(offsetof(Unk, unk38) == 0x38, "field offset");

// Returns the pointer stored at offset 0x38.
void* Unk::NiTimeController_GetTarget()
{
    return unk38;
}
}   // namespace ns_NiTimeController_GetTarget

// @f4 0x141c111b0
namespace ns_BSTHashMapBase_GetValue_NiControllerSequence {
struct StandInStruct {
    uint64_t field0;
    uint64_t field8;
};

void BSTHashMapBase_GetValue_NiControllerSequence(uint64_t* a, StandInStruct* b, uint64_t* c)
{
    uint64_t* ptr = (uint64_t*)b->field0;
    if (ptr != 0)
    {
        *c = ptr[1];
    }
}
}   // namespace ns_BSTHashMapBase_GetValue_NiControllerSequence

// @f4 0x141c111d0
namespace ns_BSTScatterTableBase_GetValueImpl_NiControllerSequence {
struct StandInStruct {
    uint64_t field0;
    uint64_t field8;
};

void BSTScatterTableBase_GetValueImpl_NiControllerSequence(uint64_t* a, StandInStruct* b, uint64_t* c)
{
    uint64_t* ptr = (uint64_t*)b->field0;
    if (ptr != 0)
    {
        *c = ptr[1];
    }
}
}   // namespace ns_BSTScatterTableBase_GetValueImpl_NiControllerSequence

// @f4 0x141c111f0
namespace ns_BSTScatterTableKernel_HashToEntry_NiControllerSequence {
struct Entry18
{
	void* pA;
	void* pB;
	void* pC;
};

Entry18* BSTScatterTableKernel_HashToEntry_NiControllerSequence(char* apThis, Entry18* apBase, unsigned int auiIndex)
{
	return &apBase[auiIndex & (*reinterpret_cast<unsigned int*>(apThis + 4) - 1)];
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_NiControllerSequence

// @f4 0x141c11210
namespace ns_BSTScatterTableKernel_InitializeTable_NiControllerSequence {
struct ArrayObject
{
    int32_t unk0;
    int32_t count;
};

void BSTScatterTableKernel_InitializeTable_NiControllerSequence(ArrayObject* obj, void** data)
{
    if (!data)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)data + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_NiControllerSequence

// @f4 0x141c11230
namespace ns_NiControllerManager_IsNiControllerManager {
void* NiControllerManager_IsNiControllerManager(void* value)
{
    return value;
}
}   // namespace ns_NiControllerManager_IsNiControllerManager

// @f4 0x141c11240
namespace ns_BSTScatterTableKernel_NoOpFunctor_NiControllerSequence {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_NiControllerSequence()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_NiControllerSequence

// @f4 0x141c11250
namespace ns_BSTScatterTableKernel_QTerminatorAddr_NiControllerSequence {
extern char BSTScatterTableKernel_deadbeef_NiControllerSequence;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_NiControllerSequence() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_NiControllerSequence() const
{
    return &BSTScatterTableKernel_deadbeef_NiControllerSequence;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_NiControllerSequence

// @f4 0x141c11260
namespace ns_NiTSet_Realloc_NiPointer {
template <class T>
class NiPointer {
public:
    NiPointer& operator=(const NiPointer& ptr) {
        if (m_pObject != ptr.m_pObject) {
            T* pOld = m_pObject;
            T* pNew = ptr.m_pObject;
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* m_pObject;
};

class NiControllerSequence : public NiRefObject {
};

template <class T>
class NiTNewInterface {
public:
    static T* Allocate(unsigned int uiNumElements);
    static void Deallocate(T* pArray);
};

template <class T, class TAlloc>
class NiTSet {
protected:
    void Realloc(unsigned int uiNewSize);
public:
    T* m_pBase;
    unsigned int m_uiAlloced;
    unsigned int m_uiUsed;
};

// src: PC_PDB_2019 0x141c11260
template <>
void NiTSet<NiPointer<NiControllerSequence>, NiTNewInterface<NiPointer<NiControllerSequence> > >::Realloc(unsigned int uiNewSize) {
    if (uiNewSize != m_uiAlloced) {
        NiPointer<NiControllerSequence>* pNewBase;
        if (uiNewSize) {
            pNewBase = NiTNewInterface<NiPointer<NiControllerSequence> >::Allocate(uiNewSize);
            for (unsigned int i = 0; i < m_uiUsed; i++)
                pNewBase[i] = m_pBase[i];
        } else {
            pNewBase = 0;
        }
        NiTNewInterface<NiPointer<NiControllerSequence> >::Deallocate(m_pBase);
        m_pBase = pNewBase;
        m_uiAlloced = uiNewSize;
    }
}
}   // namespace ns_NiTSet_Realloc_NiPointer

// @f4 0x141c11300
namespace ns_BSTScatterTableBase_Rehash_NiControllerSequence {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BSFixedString_NiControllerSequence_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_NiControllerSequence(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_BSFixedString_NiControllerSequence_BSTScatterTableHeapAllocator(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_NiControllerSequence

// @f4 0x141c11430
namespace ns_NiTArray_RemoveAll_NiControllerSequence {
// Reference-counted base object; slot 1 of its vtable is the self-delete entry.
struct UnkRefObject {
    virtual void Unk00();
    virtual void DeleteThis();
    long refCount;      // 0x08

    bool DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        return count == 0;
    }
};

// Pointer array with a 16-bit element count.
struct UnkPointerArray {
    uint64_t unk00;         // 0x00
    UnkRefObject** data;    // 0x08
    uint16_t capacity;      // 0x10
    uint16_t size;          // 0x12
    uint16_t growBy;        // 0x14
};

// NiTArray_RemoveAll_NiControllerSequence: releases every element, then marks the array empty.
void NiTArray_RemoveAll_NiControllerSequence(UnkPointerArray* self) {
    for (uint16_t i = 0; i < self->size; ++i) {
        UnkRefObject* item = self->data[i];
        if (item) {
            self->data[i] = 0;
            if (item->DecRefCount())
                item->DeleteThis();
        }
    }
    self->size = 0;
    self->growBy = 0;
}
}   // namespace ns_NiTArray_RemoveAll_NiControllerSequence

// @f4 0x141c114a0
namespace ns_BSTHashMapBase_RemoveAt_NiControllerSequence {
void BSTScatterTableBase_RemoveAtImpl_NiControllerSequence(void*, void*);

void* BSTHashMapBase_RemoveAt_NiControllerSequence(void* apArg1, void* apArg2)
{
    BSTScatterTableBase_RemoveAtImpl_NiControllerSequence(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 8), apArg2);
    return apArg2;
}
}   // namespace ns_BSTHashMapBase_RemoveAt_NiControllerSequence

// @f4 0x141c114c0
namespace ns_NiTArray_RemoveAt_NiControllerSequence {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        unsigned int newRefCount = (unsigned int)_InterlockedDecrement(&refCount);
        if (newRefCount == 0)
            DeleteThis();
    }

    long refCount; // 0x08
};

class NiAVObject : public NiRefObject
{
};

class NiPointer
{
public:
    NiPointer() throw() : object(0) {}

    NiPointer(NiAVObject* p) throw() : object(p)
    {
        if (p)
            _InterlockedIncrement(&p->refCount);
    }

    NiPointer(const NiPointer& other) throw()
    {
        object = other.object;
        NiAVObject* p = other.object;
        if (p)
            _InterlockedIncrement(&p->refCount);
        object = p;
    }

    ~NiPointer() throw()
    {
        if (object)
            object->DecRefCount();
    }

    NiPointer& operator=(const NiPointer& other) throw()
    {
        object = other.object;
        if (object)
            _InterlockedIncrement(&object->refCount);
        return *this;
    }

    void Reset() throw()
    {
        NiAVObject* p = object;
        if (p)
        {
            object = 0;
            p->DecRefCount();
        }
    }

    NiAVObject* object;
};

class NiTArrayAV
{
public:
    NiPointer NiTArray_RemoveAt_NiControllerSequence(uint32_t index) throw();

    void* vtable;        // 0x00
    NiPointer* base;     // 0x08
    uint16_t maxSize;    // 0x10
    uint16_t size;       // 0x12
    uint16_t usedSize;   // 0x14
    uint16_t growBy;     // 0x16
};

NiPointer NiTArrayAV::NiTArray_RemoveAt_NiControllerSequence(uint32_t index) throw()
{
    if (index >= size)
        return NiPointer();

    NiPointer element = base[index];
    base[index].Reset();
    if (element.object)
        --usedSize;

    uint32_t last = (uint16_t)(size - 1);
    if (index == last)
        size = (uint16_t)last;

    return element;
}
}   // namespace ns_NiTArray_RemoveAt_NiControllerSequence

// @f4 0x141c115b0
namespace ns_BSTScatterTableBase_RemoveAtImpl_NiControllerSequence {
namespace BSCRC32 {
void GenerateCRC(unsigned int& hash, uint64_t value, unsigned int seed);
}

class BSFixedString {
public:
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& rhs);
    const char* data;
};

class NiControllerSequence;
struct BSTScatterTableDefaultKVStorage;
template <class Key> struct BSTScatterTableDefaultHashPolicy;
template <> struct BSTScatterTableDefaultHashPolicy<BSFixedString> {
    static size_t Hash(const BSFixedString& key) {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key.data), 0);
        return hash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

template <class Entry> struct BSTScatterTableHeapAllocator;
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int InitialSize>
struct BSTScatterTableTraits {
    typedef BSTScatterTableEntry<Key, Value, Storage> Entry;
    typedef HashPolicy Hash;
};

template <class Traits> class BSTScatterTableBase {
    typedef typename Traits::Entry Entry;
public:
    struct Iterator {
        Entry* current;
        Entry* end;

        // Q14: keep the bounded empty-slot test as a single iterator predicate.
        static bool IsEmptySlot(const Entry* slot, const Entry* end) {
            return slot < end && !slot->next;
        }
    };

protected:
    Iterator RemoveAtImpl(const Iterator& aWhere);
    unsigned int pad;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    Entry* sentinel;
    void* allocatorState;
    Entry* entries;
};

typedef BSTScatterTableEntry<BSFixedString, NiControllerSequence*, BSTScatterTableDefaultKVStorage> SequenceEntry;
typedef BSTScatterTableTraits<BSFixedString, NiControllerSequence*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<SequenceEntry>, 8> SequenceTraits;

// src: PC_PDB_2019 0x141c115b0
template <>
BSTScatterTableBase<SequenceTraits>::Iterator BSTScatterTableBase<SequenceTraits>::RemoveAtImpl(const Iterator& aWhere)
{
    Entry* current = aWhere.current;
    if (current) {
        Entry* removed = current->next;
        if (removed) {
            if (removed == sentinel) {
                Entry* bucket = &entries[(capacity - 1) & SequenceTraits::Hash::Hash(current->key)];
                if (bucket != current) {
                    while (bucket->next != current)
                        bucket = bucket->next;
                    bucket->next = sentinel;
                }
                removed = current++;
            } else {
                *current = *removed;
                if (removed < current)
                    ++current;
            }
            removed->next = 0;
            removed->key.~BSFixedString();
            ++freeCount;
        }
        while (Iterator::IsEmptySlot(current, aWhere.end))
            ++current;
    }
    Iterator result = { current, aWhere.end };
    return result;
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_NiControllerSequence

// @f4 0x141c116b0
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_NiControllerSequence_Set_NiControllerManager {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x8];
	unsigned __int64 u8;
};

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
};

void BSFixedString_operator_assign();

void BSTScatterTableDefaultKVStorage_BSFixedString_NiControllerSequence_Set_NiControllerManager(Object* apThis, Arg1* apArg1)
{
	BSFixedString_operator_assign();
	unsigned __int64 v0 = apArg1->u8;
	apThis->u8 = v0;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_NiControllerSequence_Set_NiControllerManager

// @f4 0x141c116e0
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_NiControllerSequence_Set_NiControllerManager_2 {
struct Arg2;
struct Object;

struct Arg2
{
	unsigned __int64 u0;
};

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
};

void BSFixedString_operator_assign();

void BSTScatterTableDefaultKVStorage_BSFixedString_NiControllerSequence_Set_NiControllerManager_2(Object* apThis, void*, Arg2* apArg2)
{
	BSFixedString_operator_assign();
	unsigned __int64 v0 = apArg2->u0;
	apThis->u8 = v0;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_NiControllerSequence_Set_NiControllerManager_2

// @f4 0x141c11780
namespace ns_BSTHashMapBase_SetAt_NiControllerSequence {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_SetAtImpl_BSFixedString_NiControllerSequence_BSTScatterTableHeapAllocator(void*);

void BSTHashMapBase_SetAt_NiControllerSequence(Object* apArg1)
{
    BSTScatterTableBase_SetAtImpl_BSFixedString_NiControllerSequence_BSTScatterTableHeapAllocator(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_SetAt_NiControllerSequence

// @f4 0x141c11790
namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_NiControllerSequence_BSTScatterTableHeapAllocator {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_NiControllerSequence(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BSFixedString_NiControllerSequence_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_NiControllerSequence(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_NiControllerSequence_BSTScatterTableHeapAllocator

// @f4 0x141c118e0
namespace ns_NiTArray_SetAt_NiControllerSequence {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long DecRefCount() { long c = _InterlockedDecrement(&m_uiRefCount); if (c == 0) DeleteThis(); return c; }
    volatile long m_uiRefCount;  // 08
};

class NiControllerSequence : public NiRefObject
{
};

template <class T> class NiPointer
{
public:
    T* m_pObject;

    bool operator==(const NiPointer& p) const { return m_pObject == p.m_pObject; }
    bool operator!=(const NiPointer& p) const { return m_pObject != p.m_pObject; }
    NiPointer& operator=(const NiPointer& p)
    {
        T* old = m_pObject;
        T* next = p.m_pObject;
        if (old != next) {
            if (next)
                _InterlockedIncrement(&next->m_uiRefCount);
            m_pObject = next;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
};

extern "C" {
    extern unsigned int NiTArray_local_static_guard_NiControllerSequence;
    extern NiPointer<NiControllerSequence> NiTArray_tcmp_NiControllerSequence;
    void atexit_NiTArray_tcmp_NiControllerSequence();
    int atexit_atonexit(void (*)());
}

template <class Element> class NiTNewInterface;
template <class Element, class Allocator> class NiTArray;

template <>
class NiTArray<NiPointer<NiControllerSequence>, NiTNewInterface<NiPointer<NiControllerSequence> > >
{
public:
    virtual ~NiTArray();
    NiPointer<NiControllerSequence>* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;

    void SetAt(unsigned int uiIndex, const NiPointer<NiControllerSequence>& element);
};

// src: PC_PDB_2019 0x141c118e0
void NiTArray<NiPointer<NiControllerSequence>, NiTNewInterface<NiPointer<NiControllerSequence> > >::SetAt(unsigned int uiIndex, const NiPointer<NiControllerSequence>& element)
{
    if (!(NiTArray_local_static_guard_NiControllerSequence & 1)) {
        NiTArray_local_static_guard_NiControllerSequence |= 1;
        NiTArray_tcmp_NiControllerSequence.m_pObject = 0;
        atexit_atonexit(atexit_NiTArray_tcmp_NiControllerSequence);
    }
    if (uiIndex >= m_usSize) {
        m_usSize = (unsigned short)(uiIndex + 1);
        if (element != NiTArray_tcmp_NiControllerSequence)
            ++m_usESize;
    } else if (element != NiTArray_tcmp_NiControllerSequence) {
        if (m_pBase[uiIndex] == NiTArray_tcmp_NiControllerSequence)
            ++m_usESize;
    } else if (m_pBase[uiIndex] != NiTArray_tcmp_NiControllerSequence) {
        --m_usESize;
    }
    m_pBase[uiIndex] = element;
}
}   // namespace ns_NiTArray_SetAt_NiControllerSequence

// @f4 0x141c119b0
namespace ns_NiTArray_SetAtGrow_NiControllerSequence {
struct Object
{
    uint8_t unknown000[0x10];
    uint16_t count;
    uint8_t unknown012[0x4];
    uint16_t offset;
};

void NiTArray_SetSize_NiControllerSequence(Object* object, uint32_t index);
void NiTArray_SetAt_NiControllerSequence(Object* object, uint32_t index, void* context);

uint32_t NiTArray_SetAtGrow_NiControllerSequence(Object* object, uint32_t index, void* context)
{
    if (index >= object->count)
    {
        NiTArray_SetSize_NiControllerSequence(object, object->offset + index);
    }
    NiTArray_SetAt_NiControllerSequence(object, index, context);
    return index;
}
}   // namespace ns_NiTArray_SetAtGrow_NiControllerSequence

// @f4 0x141c11a00
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_NiControllerSequence_BSTScatterTableHeapAllocator {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSFixedString_NiControllerSequence_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_NiControllerSequence(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSFixedString_NiControllerSequence_BSTScatterTableHeapAllocator(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSFixedString_NiControllerSequence_NoOpPreviousValueFunctor(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_NiControllerSequence(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_NiControllerSequence_BSTScatterTableHeapAllocator

// @f4 0x141c11c70
namespace ns_NiControllerManager_SetTarget {
// Does nothing (an empty override or callback).
void NiControllerManager_SetTarget()
{
}
}   // namespace ns_NiControllerManager_SetTarget

// @f4 0x141c11c80
namespace ns_NiQuatTransform_SetTranslate {
struct Value
{
    uint32_t elements[3];
};

void NiQuatTransform_SetTranslate(Value* destination, const Value* source)
{
    *destination = *source;
}
}   // namespace ns_NiQuatTransform_SetTranslate

// @f4 0x141c11ca0
namespace ns_NiQuatTransform_SetTranslateValid {
// src: reasoned - initializes the float to its lowest finite value unless preservation is requested.
void InitializeLowestFloat(float* value, bool preserve)
{
    if (!preserve)
        *value = -FLT_MAX;
}
}   // namespace ns_NiQuatTransform_SetTranslateValid

// @f4 0x141c11cb0
namespace ns_BSTScatterTableDefaultKVStorage_SetValue_NiControllerSequence {
struct Object {
    uint8_t pad0[0x8];
    void* ptr;
};

void BSTScatterTableDefaultKVStorage_SetValue_NiControllerSequence(Object* obj, void** ptr)
{
    obj->ptr = *ptr;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_SetValue_NiControllerSequence

// @f4 0x141c11cc0
namespace ns_BSTScatterTableEntry_SetValue_NiControllerSequence {
struct Object {
    uint8_t pad0[0x8];
    void* ptr;
};

void BSTScatterTableEntry_SetValue_NiControllerSequence(Object* obj, void** ptr)
{
    obj->ptr = *ptr;
}
}   // namespace ns_BSTScatterTableEntry_SetValue_NiControllerSequence

// @f4 0x141c11cd0
namespace ns_NiControllerManager_Start_float {
// Does nothing (an empty override or callback).
void NiControllerManager_Start_float()
{
}
}   // namespace ns_NiControllerManager_Start_float

// @f4 0x141c11ce0
namespace ns_NiControllerManager_Start {
// Does nothing (an empty override or callback).
void NiControllerManager_Start()
{
}
}   // namespace ns_NiControllerManager_Start

// @f4 0x141c11cf0
namespace ns_NiControllerManager_Stop {
// Does nothing (an empty override or callback).
void NiControllerManager_Stop()
{
}
}   // namespace ns_NiControllerManager_Stop

// @f4 0x142af0770
namespace ns_init_NiControllerManager_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiControllerManager_ms_RTTI;
extern TypeInfo NiTimeController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiControllerManager type by name.  src: STRING "NiControllerManager"
void init_NiControllerManager_ms_RTTI()
{
    NiRTTI_ctor(&NiControllerManager_ms_RTTI, "NiControllerManager", &NiTimeController_ms_RTTI);
}
}   // namespace ns_init_NiControllerManager_ms_RTTI

// @f4 0x142bfe1c0
namespace ns_atexit_NiTArray_tcmp_NiControllerSequence {
struct RefObject
{
    virtual ~RefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject* NiTArray_tcmp_NiControllerSequence;

void atexit_NiTArray_tcmp_NiControllerSequence()
{
    RefObject* object = NiTArray_tcmp_NiControllerSequence;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_NiTArray_tcmp_NiControllerSequence
