// Functions of bshavok/BSClothUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "hkPlanarPrelude.h"
#include <string.h>
#include <stdint.h>
#include "BSSpinLock.h"

// @f4 0x141db0200
namespace ns_lambda_43578cf2_operator_call {
extern unsigned char CachedNameExtraDataNameSC[];

void* NiObjectNET_GetExtraData(void*, void*);
void NiObjectNET_RemoveExtraData(void*, void*);

int lambda_43578cf2_operator_call(void*, void* object)
{
    if (NiObjectNET_GetExtraData(object, CachedNameExtraDataNameSC) != 0) {
        NiObjectNET_RemoveExtraData(object, CachedNameExtraDataNameSC);
    }
    return 0;
}
}   // namespace ns_lambda_43578cf2_operator_call

// @f4 0x141db0240
namespace ns_lambda_43578cf2_helper_func_cdecl {
extern unsigned char CachedNameExtraDataNameSC[];

void* NiObjectNET_GetExtraData(void*, void*);
void NiObjectNET_RemoveExtraData(void*, void*);

int lambda_43578cf2_helper_func_cdecl(void* object)
{
    if (NiObjectNET_GetExtraData(object, CachedNameExtraDataNameSC) != 0) {
        NiObjectNET_RemoveExtraData(object, CachedNameExtraDataNameSC);
    }
    return 0;
}
}   // namespace ns_lambda_43578cf2_helper_func_cdecl

// @f4 0x141db02a0
namespace ns_lambda_a1d1e4a7_operator_call {
extern char BSClothExtraData_ExtraDataStr;  // the property key

void* NiObjectNET_GetExtraData(void* object, void* key);
void BSClothExtraData_SetWorld(void* property, int mode);

// Looks the property BSClothExtraData_ExtraDataStr up on the object (NiObjectNET_GetExtraData); when found, flags the holder's byte and runs
// BSClothExtraData_SetWorld on it. Returns 0.
int lambda_a1d1e4a7_operator_call(uint8_t** holder, void* object)
{
    void* property = NiObjectNET_GetExtraData(object, &BSClothExtraData_ExtraDataStr);
    if (property) {
        **holder = 1;
        BSClothExtraData_SetWorld(property, 0);
    }
    return 0;
}
}   // namespace ns_lambda_a1d1e4a7_operator_call

// @f4 0x141db0300
namespace ns_lambda_fbc51225_operator_call {
struct Arg1;
struct Object;
struct Type2_0;

struct Arg1
{
	char pad00[0x10];
	unsigned __int64 u10;
};

struct Object
{
	Type2_0* p0;
	unsigned __int64 u8;
};

struct Type2_0
{
	Arg1* p0;
};

unsigned int hkStringPtr_getLength(void*);
extern "C" __declspec(dllimport) int __cdecl strncmp(const char*, const char*, size_t);

unsigned int lambda_fbc51225_operator_call(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 v0 = apArg1->u10 & 0xfffffffffffffffe;
	unsigned int r0 = hkStringPtr_getLength(&apArg1->u10);
	unsigned int r1 = (unsigned int)strncmp((const char*)apThis->u8, (const char*)v0, (int)((unsigned int)r0));
	Type2_0* v2;
	v2 = (Type2_0*)r1;
	if (!(unsigned int)r1)
	{
	Type2_0* v1 = (Type2_0*)apThis->p0;
	apThis->p0->p0 = apArg1;
	v2 = (Type2_0*)v1;
	}
	return !apThis->p0->p0;
}
}   // namespace ns_lambda_fbc51225_operator_call

// @f4 0x141db0390
namespace ns_lambda_0e919126_operator_call {
struct Object;
struct Type1_8;
struct Arg1;
struct Type3_0;

struct Object
{
	Type3_0* p0;
	Type1_8* p8;
};

struct Type1_8
{
	char pad00[0x10];
	unsigned __int64 u10;
};

struct Arg1
{
	unsigned __int64 u0;
};

struct Type3_0
{
	Arg1* p0;
};

unsigned int hkStringPtr_getLength(void*);
extern "C" __declspec(dllimport) int __cdecl strncmp(const char*, const char*, size_t);

unsigned int lambda_0e919126_operator_call(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 v0 = apThis->p8->u10 & 0xfffffffffffffffe;
	unsigned int r0 = hkStringPtr_getLength(&apThis->p8->u10);
	unsigned int r1 = (unsigned int)strncmp((const char*)apArg1->u0, (const char*)v0, (int)((unsigned int)r0));
	Type3_0* v2;
	v2 = (Type3_0*)r1;
	if (!(unsigned int)r1)
	{
	Type3_0* v1 = (Type3_0*)apThis->p0;
	apThis->p0->p0 = apArg1;
	v2 = (Type3_0*)v1;
	}
	return !apThis->p0->p0;
}
}   // namespace ns_lambda_0e919126_operator_call

// @f4 0x141db0590
namespace ns_hkBitFieldImpl_inplaceBitwiseOp_BSClothUtils {
struct hkBitFieldWords
{
    uint32_t* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkBitFieldStorage
{
    hkBitFieldWords m_words;
    int m_numBits;
};

// Applies op to each word of ret and the matching word of a, storing the result in ret.
void hkBitFieldImpl_inplaceBitwiseOp_BSClothUtils(hkBitFieldStorage& ret, const hkBitFieldStorage& a, uint32_t (*op)(uint32_t, uint32_t))
{
    int64_t numWords = a.m_words.m_size;
    uint32_t* dst = ret.m_words.m_data;
    const uint32_t* src = a.m_words.m_data;
    while (numWords--)
        dst[numWords] = op(dst[numWords], src[numWords]);
}
}   // namespace ns_hkBitFieldImpl_inplaceBitwiseOp_BSClothUtils

// @f4 0x141db05f0
namespace ns_BSTObjectArena_Add_BSClothUtils {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object4* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x38];
    int m38; // +0x38
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


Object2* BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_Reserve(void*, void*);

int BSTObjectArena_Add_BSClothUtils(Object3* aP0, Object* apArg1)
{
    Object2* result = (Object2*)(BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_Reserve(aP0, apArg1));
    if (0 != result)
    {
        result->m0 = apArg1->m0;
    }
    int value5 = aP0->m38 - 1;
    if (apArg1->m0 != 0)
    {
        int value2 = aP0->m38 - 1;
        Object4* value3 = apArg1->m0;
        long count0 = _InterlockedDecrement((long*)&apArg1->m0->m8);
        if (count0 == 0)
        {
            value3->vf1();
            value5 = value2;
        }
    }
    return value5;
}
}   // namespace ns_BSTObjectArena_Add_BSClothUtils

// @f4 0x141db0640
namespace ns_BSTArray_NiPoint3A_BSTArrayHeapAllocator_Add_NiPoint3 {
class NiPoint3
{
public:
    float x, y, z;
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(NiPoint3 p) : NiPoint3(p.x, p.y, p.z) {}
};
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template<class A> unsigned int Add(A aP0);
};
// src: PC_PDB_2019 0x141db0640
template<> template<>
unsigned int BSTArray<NiPoint3A, BSTArrayHeapAllocator>::Add<NiPoint3>(NiPoint3 aP0)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    const unsigned int index = AddUninitialized(allocator, capacity, sizeof(NiPoint3A));
    if (index != ~0u)
    {
        NiPoint3 point(aP0);
        new (static_cast<NiPoint3A*>(data) + index) NiPoint3A(point);
    }
    return index;
}
}   // namespace ns_BSTArray_NiPoint3A_BSTArrayHeapAllocator_Add_NiPoint3

// @f4 0x141db06b0
namespace ns_BSTArray_NiPoint3A_BSTArrayHeapAllocator_ConstructItems_NiPoint3 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
};

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    NiPoint3A(const NiPoint3& point) : NiPoint3(point) {}
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
    template <class P>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

// src: PC_PDB_2019 0x141db06b0
template <> template <>
void BSTArray<NiPoint3A, BSTArrayHeapAllocator>::ConstructItems<NiPoint3>(unsigned aiStartIndex, unsigned aiCount, NiPoint3 aP0)
{
    NiPoint3A* next = static_cast<NiPoint3A*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) NiPoint3A(aP0);
}
}   // namespace ns_BSTArray_NiPoint3A_BSTArrayHeapAllocator_ConstructItems_NiPoint3

// @f4 0x141db07a0
namespace ns_BSTObjectArena_ForEach_lambda_0e919126 {
namespace BSContainer
{
    enum ForEachResult
    {
        ForEachResult_Stop = 0,
        ForEachResult_Continue = 1
    };
}

struct Mesh
{
    const char* m_name;
    uint8_t m_pad[0x20];
};

struct Page
{
    Mesh m_meshes[0x20];
    Page* m_next;
};

struct NameHolder
{
    uint8_t m_pad[0x10];
    const char* m_string;
};

struct Functor
{
    Mesh** m_ppResult;
    NameHolder* m_holder;
};

class Arena
{
public:
    uint8_t m_base[8];
    Page* pHead;
    void* ppTail;
    void* pCurr;
    void* pAvail;
    void* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;

    BSContainer::ForEachResult ForEach(const Functor& aFunctor) const;
};

int hkStringPtr_getLength(const void*);

extern "C" __declspec(dllimport) int __cdecl strncmp(const char*, const char*, uint64_t);

BSContainer::ForEachResult Arena::ForEach(const Functor& aFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::ForEachResult_Continue;
    Page* page = pHead;
    uint32_t count = Size;
    Mesh* curr = (Mesh*)pCurrHeadPos;
    char* end = (char*)page + 0x500;
    while (count != 0)
    {
        --count;
        if (result != BSContainer::ForEachResult_Continue)
            break;
        NameHolder* holder = aFunctor.m_holder;
        const char* raw = holder->m_string;
        const char* str = (const char*)((uintptr_t)raw & ~(uintptr_t)1);
        int len = hkStringPtr_getLength((const void*)((char*)holder + 0x10));
        if (strncmp(curr->m_name, str, len) == 0)
            *aFunctor.m_ppResult = curr;
        result = (*aFunctor.m_ppResult == 0) ? BSContainer::ForEachResult_Continue
                                            : BSContainer::ForEachResult_Stop;
        curr = (Mesh*)((char*)curr + 0x28);
        if ((char*)curr >= end)
        {
            page = page->m_next;
            if (page != 0)
            {
                curr = (Mesh*)page;
                end = (char*)page + 0x500;
            }
        }
    }
    return result;
}
}   // namespace ns_BSTObjectArena_ForEach_lambda_0e919126

// @f4 0x141db0870
namespace ns_BSTSetBase_ForEach_lambda_fbc51225 {
void BSTScatterTableBase_ForEachImpl_BSClothUtils(void* self, void** value);

void BSTSetBase_ForEach_lambda_fbc51225(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl_BSClothUtils((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_lambda_fbc51225

// @f4 0x141db0890
namespace ns_BSTScatterTableBase_ForEachImpl_BSClothUtils {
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
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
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

// A set stores only the key.
struct BSTSetKeyValuePolicy
{
};
template <class Key, class Value>
struct BSTScatterTableEntry<Key, Value, BSTSetKeyValuePolicy>
{
    Key kKey;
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
    __forceinline void ForEachImpl(const F& aFunctor) const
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
    __forceinline void ForEach(const F& arFunctor) const
    {
        SetForEachConstShimFunctor<F> kShim = {&arFunctor};
        this->ForEachImpl(kShim);
    }
};


// src: Havok SDK (hkaSkeleton: the name follows hkReferencedObject)
class hkaSkeleton : public hkReferencedObject
{
public:
    hkStringPtr m_name;
};

// The lambda passed to ForEach (captures the result by reference and the name): find the skeleton with that name.
struct FindSkeletonFunctor
{
    BSContainer::ForEachResult operator()(const hkRefPtr<hkaSkeleton>& arSkeleton) const
    {
        hkaSkeleton* pSkeleton = arSkeleton;
        if (!strncmp(pName, pSkeleton->m_name.cString(), pSkeleton->m_name.getLength()))
            rpFound = pSkeleton;
        return rpFound ? BSContainer::kStop : BSContainer::kContinue;
    }
    hkaSkeleton*& rpFound;
    const char* pName;
};

typedef BSTSetBase<BSTSetTraits<hkRefPtr<hkaSkeleton>, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator> > SkeletonSet;

// BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<...>::SetForEachConstShimFunctor<lambda> >; a lambda type cannot be
// named in a matching symbol, so the instantiation is written out here.
// src: PC_PDB_2019 0x141db0890
void BSTScatterTableBase_ForEachImpl_BSClothUtils(const SkeletonSet::table_type* apTable, const SkeletonSet::SetForEachConstShimFunctor<FindSkeletonFunctor>& aFunctor)
{
    apTable->ForEachImpl(aFunctor);
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BSClothUtils

// @f4 0x141db0980
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_a1d1e4a7 {
struct Node;

class Object {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Node* unk20();
};

struct Node {
    uint8_t unk00[0x128];
    Object** children;
    uint16_t capacity;
    uint16_t count;
};

extern uint8_t BSClothExtraData_ExtraDataStr;

void* NiObjectNET_GetExtraData(Object* object, void* type);
void BSClothExtraData_SetWorld(void* target, int arg);

int BSVisit_TraverseScenegraphAVObjects_lambda_a1d1e4a7(Object* object, uint8_t** flag)
{
    int result = 0;
    if (object) {
        void* found = NiObjectNET_GetExtraData(object, &BSClothExtraData_ExtraDataStr);
        if (found) {
            **flag = 1;
            BSClothExtraData_SetWorld(found, 0);
        }
        if (Node* node = object->unk20()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object* child = node->children[i];
                result = BSVisit_TraverseScenegraphAVObjects_lambda_a1d1e4a7(child, flag);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_a1d1e4a7

// @f4 0x141db0a40
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_ab125ee5 {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf* AsLeaf();
};

struct Node {
    uint8_t unk00[0x128];
    Object** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int lambda_ab125ee5_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_ab125ee5(Object* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf* leaf = object->AsLeaf()) {
            result = lambda_ab125ee5_operator_call(visitor, leaf);
        } else if (Node* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_lambda_ab125ee5(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_ab125ee5

// @f4 0x141db0b00
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_43578cf2 {
struct RttiKey;
extern uint8_t CachedNameExtraDataNameSC;
void* NiObjectNET_GetExtraData(void* object, const void* key);
void  NiObjectNET_RemoveExtraData(void* object, const void* key);

struct Node;
struct Container {
    char      pad[0x128];
    Node**    children;  // 0x128
    char      pad2[0x132 - 0x130];
    uint16_t  childCount;  // 0x132
    Node* GetChild(uint32_t index) const { return children[index]; }
};

struct Node {
    virtual void Vfunc0();
    virtual void Vfunc1();
    virtual void Vfunc2();
    virtual void Vfunc3();
    virtual Container* GetContainer();
    virtual void Vfunc5();
    virtual void Vfunc6();
    virtual void Vfunc7();
    virtual void* GetSpecial();
};

uint32_t BSVisit_TraverseScenegraphGeometries_lambda_43578cf2(Node* node, void* arg)
{
    uint32_t result = 0;
    if (node) {
        void* special = node->GetSpecial();
        if (special) {
            if (NiObjectNET_GetExtraData(special, &CachedNameExtraDataNameSC)) {
                NiObjectNET_RemoveExtraData(special, &CachedNameExtraDataNameSC);
            }
        } else {
            Container* container = node->GetContainer();
            if (container) {
                uint32_t count = container->childCount;
                for (uint32_t i = 0; i < count && result != 1; i++) {
                    result = BSVisit_TraverseScenegraphGeometries_lambda_43578cf2(container->GetChild(i), arg);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_43578cf2

// @f4 0x141db0be0
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_ce4fe95d {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf* AsLeaf();
};

struct Node {
    uint8_t unk00[0x128];
    Object** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int lambda_ce4fe95d_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_ce4fe95d(Object* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf* leaf = object->AsLeaf()) {
            result = lambda_ce4fe95d_operator_call(visitor, leaf);
        } else if (Node* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_lambda_ce4fe95d(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_ce4fe95d

// @f4 0x141db0ca0
namespace ns_BSVisit_TraverseScenegraphNodes_lambda_2fc68331 {
// BSVisit_TraverseScenegraphNodes_lambda_2fc68331: walks a scene graph depth first. Each node is handed to lambda_2fc68331_operator_call with the visitor; its result 0
// goes on, 1 stops the whole walk and 2 skips the node's children. Objects that are not nodes are passed over.
// NiObject's slots follow CommonLibF4 NiObject.h (overloads declared in reverse); NiNode and its child array are
// private stand-ins with CommonLibF4's field names (NiNode.h, NiTArray.h); the visitor is opaque.

class NiRTTI;
class NiNode;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiAVObject : public NiObject
{
};

struct NiTObjectArray
{
    uint8_t unknown000[0x8];
    NiAVObject** _data;
    uint8_t unknown010[0x2];
    uint16_t _freeIdx;
};

class NiNode : public NiAVObject
{
public:
    uint8_t unknown008[0x118];
    NiTObjectArray children;
};

class Visitor;

uint32_t lambda_2fc68331_operator_call(Visitor* visitor, NiNode* node);

uint32_t BSVisit_TraverseScenegraphNodes_lambda_2fc68331(NiAVObject* object, Visitor* visitor)
{
    uint32_t result = 0;
    if (object)
    {
        NiNode* node = object->IsNode();
        if (node)
        {
            result = lambda_2fc68331_operator_call(visitor, node);
            if (result == 2)
            {
                result = 0;
            }
            else
            {
                uint32_t count = node->children._freeIdx;
                for (uint32_t i = 0; i < count && result != 1; ++i)
                {
                    NiAVObject* child = node->children._data[i];
                    if (child)
                        result = BSVisit_TraverseScenegraphNodes_lambda_2fc68331(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNodes_lambda_2fc68331

// @f4 0x141db1170
namespace ns_hkArrayUtil_destruct_hclTransformSetUsage_TransformTracker {
// Type traits Havok's array code selects on.  src: modding community (Buffout 4 PDB)
namespace hkTrait {
template <int VALUE>
struct TraitBool {
};
}

// class key unknown (no RTTI)
class hclTransformSetUsage {
public:
    // class key unknown (no RTTI)
    struct TransformTracker {
    public:
        // hclTransformSetUsage::TransformTracker::~TransformTracker  // src: modding community (Buffout 4 PDB)
        void hclTransformSetUsage_TransformTracker_dtor();

        uint8_t data[0x48];  // src: reasoned (the loop step)
    };
};

// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    template <class T>
    static void destruct(T* elements, int count, hkTrait::TraitBool<0> hasTrivialDestructor);
};

// Destroys count items, the last first.  src: modding community (Buffout 4 PDB)
template <>
void hkArrayUtil::destruct<hclTransformSetUsage::TransformTracker>(hclTransformSetUsage::TransformTracker* elements, int count, hkTrait::TraitBool<0> hasTrivialDestructor)
{
    for (int i = count - 1; i >= 0; i--) {
        elements[i].hclTransformSetUsage_TransformTracker_dtor();
    }
}
}   // namespace ns_hkArrayUtil_destruct_hclTransformSetUsage_TransformTracker

// @f4 0x141db11f0
namespace ns_hkAlgorithm_quickSort_unsigned_short_hkAlgorithm_less_unsigned_short {
// src: reasoned; a one-byte functor passed by value (like an STL predicate)
struct Predicate {
    bool flag;
};

void hkAlgorithm_quickSortRecursive_u_short_int_int_hkAlgorithm_less_u_short(void* items, int low, int high, Predicate predicate);

// src: reasoned; runs hkAlgorithm_quickSortRecursive_u_short_int_int_hkAlgorithm_less_u_short over [0, count - 1] when there are at least two items (a sort entry point). Name unknown.
void hkAlgorithm_quickSort_unsigned_short_hkAlgorithm_less_unsigned_short(void* items, int count, Predicate predicate)
{
    if (count > 1) {
        hkAlgorithm_quickSortRecursive_u_short_int_int_hkAlgorithm_less_u_short(items, 0, count - 1, predicate);
    }
}
}   // namespace ns_hkAlgorithm_quickSort_unsigned_short_hkAlgorithm_less_unsigned_short

// @f4 0x141db1210
namespace ns_hkAlgorithm_quickSortRecursive_u_short_int_int_hkAlgorithm_less_u_short {
namespace hkAlgorithm
{
    template<typename T>
    inline void swap(T& x, T& y)
    {
        T t(x);
        x = y;
        y = t;
    }

    template<typename T>
    class less
    {
    public:
        bool operator()(const T& a, const T& b) { return a < b; }
    };

    // Sorts pArr[d..h] (inclusive): partition around the middle element, recurse left, loop right.
    // src: PC_PDB_2019 0x141db1210
    template<typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess)
    {
        int i;
        int j;
        T str;
    begin:
        i = d;
        j = h;
        str = pArr[(d + h) >> 1];
        do
        {
            while (cmpLess(pArr[i], str))
            {
                i++;
            }
            while (cmpLess(str, pArr[j]))
            {
                j--;
            }
            if (j >= i)
            {
                if (j != i)
                {
                    swap(pArr[j], pArr[i]);
                }
                j--;
                i++;
            }
        } while (i <= j);

        if (d < j)
        {
            quickSortRecursive(pArr, d, j, cmpLess);
        }
        if (i < h)
        {
            d = i;
            goto begin;
        }
    }

    template void quickSortRecursive<unsigned short, less<unsigned short> >(unsigned short* pArr, int d, int h, less<unsigned short> cmpLess);
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_u_short_int_int_hkAlgorithm_less_u_short

// @f4 0x141db1380
namespace ns_BSScrapArray_BSDynamicTriShape_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_BSDynamicTriShape_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_BSDynamicTriShape_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_BSDynamicTriShape_ctor

// @f4 0x141db13b0
namespace ns_BSTArray_BSDynamicTriShape_BSScrapArrayAllocator_ctor {
void BSTArrayBase_ctor(void* apThis);

void** BSTArray_BSDynamicTriShape_BSScrapArrayAllocator_ctor(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	BSTArrayBase_ctor(apThis + 3);
	return apThis;
}
}   // namespace ns_BSTArray_BSDynamicTriShape_BSScrapArrayAllocator_ctor

// @f4 0x141db13e0
namespace ns_BSTArray_ctor_BSClothUtils {
// Constructs a BSTArray of 64-byte elements with room reserved for a_capacity of them.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);
void BSTArrayBase_ctor(BSTArrayBase* a_base);
void BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_capacity, uint32_t a_itemSize);

struct Array64
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	Array64* BSTArray_ctor_BSClothUtils(uint32_t a_capacity);
};

Array64* Array64::BSTArray_ctor_BSClothUtils(uint32_t a_capacity)
{
	BSTArrayHeapAllocator_ctor(&allocator);
	BSTArrayBase_ctor(&base);
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
	BSTArrayBase_InitialReserve(&base, functor, a_capacity, 0x40);
	return this;
}
}   // namespace ns_BSTArray_ctor_BSClothUtils

// @f4 0x141db1440
namespace ns_BSTArray_NiPoint3A_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_NiPoint3A_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_NiPoint3A_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_NiPoint3A_BSTArrayHeapAllocator_ctor

// @f4 0x141db1490
namespace ns_BSTObjectArena_ctor_BSClothUtils {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_BSClothUtils(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_BSClothUtils

// @f4 0x141db1640
namespace ns_BSClothUtils_BSTriShapeBuffer_ctor {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* __restrict m0;
    uint8_t pad8[0x8];
    int8_t m10;
    uint8_t pad11[0x17];
    void* m28;
    int m30;
    uint8_t m34;
    unsigned char m35;
    bool pad36[0x2];
    unsigned char m38;
    uint8_t pad39[0x17];
    unsigned char m50;
    uint8_t pad51[0x17];
    unsigned char m68;
    char pad69[0xa7];
    Object4* __restrict m110;
    bool m118;
    uint8_t pad119[0x7];
    void* m120;
    void* m128;
    void* m130;
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8;
};

struct Object3
{
    void* m0;
};

struct Object4
{
    uint8_t pad0[0x160];
    int m160;
    uint16_t m164;
};

struct Object5
{
    uint8_t pad0[0x2c];
    unsigned char m2c;
    uint8_t pad2d[0x3];
    unsigned char m30;
    uint8_t pad31[0x3];
    unsigned char m34;
};

extern unsigned char BSClothUtils_BSTriShapeBuffer_vftable[];
uint64_t BSGeometry_GetVertexDesc(Object4*);
void BSClothUtils_BSTriShapeBuffer_fillInitialBuffers(Object*);
void BSClothUtils_BSTriShapeBuffer_setupTempBuffer(Object*, void*, uint16_t, void*);
void hclBuffer_ctor(Object*);

void* BSClothUtils_BSTriShapeBuffer_ctor(Object* apArg1, Object2* apArg2, Object5* apArg3)
{
    int64_t mask;
    mask = 0;
    hclBuffer_ctor(apArg1);
    int64_t mask2;
    *(void**)apArg1 = (void*)BSClothUtils_BSTriShapeBuffer_vftable;
    (&apArg1->m110)[0] = (Object4*)(apArg2);
    if (0 != apArg2)
    {
        _InterlockedIncrement((long*)&apArg2->m8);
    }
    Object4* ts;
    ts = apArg1->m110;
    Object3* sub = (Object3*)&apArg1->m118;
    apArg1->m120 = (void*)mask;
    (&apArg1->m128)[0] = (void*)mask;
    apArg1->m130 = (void*)mask;
    sub->m0 = (void*)mask;
    BSClothUtils_BSTriShapeBuffer_setupTempBuffer(apArg1, &apArg1->m10, ((ts->m164)), sub);
    Object4* ts2;
    ts2 = (&apArg1->m110)[0];
    int32_t value3;
    value3 = ts2->m160;
    apArg1->m28 = (void*)mask;
    (&apArg1->m34)[0] = 0x2;
    apArg1->m35 = 0x1;
    apArg1->m30 = value3;
    mask = 0x200800000000000;
    if (apArg3->m2c != 0xfa && (BSGeometry_GetVertexDesc(apArg1->m110) & mask) != 0)
    {
        BSClothUtils_BSTriShapeBuffer_setupTempBuffer(apArg1, &apArg1->m38, apArg1->m110->m164, &apArg1->m120);
    }
    mask2 = 0x401000000000000;
    if ((&apArg3->m34)[0] != 0xfa && (mask2 & BSGeometry_GetVertexDesc((&apArg1->m110)[0])) != 0)
    {
        auto t1 = apArg1->m110->m164;
        BSClothUtils_BSTriShapeBuffer_setupTempBuffer(apArg1, &apArg1->m68, ((t1)), &apArg1->m128);
    }
    if (0xfa != apArg3->m30 && (mask & BSGeometry_GetVertexDesc(apArg1->m110)) != 0 && (BSGeometry_GetVertexDesc(apArg1->m110) & mask2) != 0)
    {
        BSClothUtils_BSTriShapeBuffer_setupTempBuffer(apArg1, &apArg1->m50, (apArg1->m110->m164), &apArg1->m130);
    }
    BSClothUtils_BSTriShapeBuffer_fillInitialBuffers(apArg1);
    return apArg1;
}
}   // namespace ns_BSClothUtils_BSTriShapeBuffer_ctor

// @f4 0x141db1820
namespace ns_BSClothUtils_BSInstantiationUtil_Mesh_ctor {
struct Object;

struct Member20_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
	char pad1c[0x4];
	Member20_Object k20;
};

void BSTArrayBase_ctor(void*);

Object* BSClothUtils_BSInstantiationUtil_Mesh_ctor(Object* apThis)
{
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	BSTArrayBase_ctor(&apThis->k20);
	return apThis;
}
}   // namespace ns_BSClothUtils_BSInstantiationUtil_Mesh_ctor

// @f4 0x141db1bd0
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hclTransformSetUsage_ctor {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdPlanarGeometryPredicates

struct hclTransformSetUsage
{
    struct TransformTracker
    {
        hkArray<unsigned int, hkContainerHeapAllocator> m_a;
        int m_aUsed;
        hkArray<unsigned int, hkContainerHeapAllocator> m_b;
        int m_bUsed;
        hkArray<unsigned int, hkContainerHeapAllocator> m_c;
        int m_cUsed;
        TransformTracker() throw() : m_aUsed(0), m_bUsed(0), m_cUsed(0) {}
        ~TransformTracker();
    };

    hkUint8 m_perComponentFlags[2];
    hkArray<TransformTracker, hkContainerHeapAllocator> m_perComponentTransformTrackers;

    hclTransformSetUsage() throw();
};

// src: PC_PDB_2019 0x141db1bd0
hclTransformSetUsage::hclTransformSetUsage() throw()
{
    m_perComponentFlags[0] = 0;
    m_perComponentFlags[1] = 0;
    for (int i = 0; i < m_perComponentTransformTrackers.getSize(); ++i)
    {
        hkString::memSet4(m_perComponentTransformTrackers[i].m_a.begin(), 0, m_perComponentTransformTrackers[i].m_a.getSize());
        hkString::memSet4(m_perComponentTransformTrackers[i].m_c.begin(), 0, m_perComponentTransformTrackers[i].m_c.getSize());
        hkString::memSet4(m_perComponentTransformTrackers[i].m_b.begin(), 0, m_perComponentTransformTrackers[i].m_b.getSize());
    }
    m_perComponentTransformTrackers.setSize(2);
}
}   // namespace ns_hclTransformSetUsage_ctor
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141db1d50
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkBitField_ctor_hkBitField {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufAlloc is slot 3)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
// The result of a Havok operation.  src: modding community (Buffout 4 PDB)
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // src: PC_PDB_2019 (bound name)
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    HK_FORCE_INLINE hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }
    // Takes a buffer without checks.  src: reasoned
    HK_FORCE_INLINE void _setDataUnchecked(T* ptr, int size, int capacityAndFlags)
    {
        m_data = ptr;
        m_size = size;
        m_capacityAndFlags = capacityAndFlags;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {
public:
    // Makes an array of n elements.  src: reasoned
    HK_FORCE_INLINE explicit hkArray(int capacity)
    {
        const int n = capacity;
        T* p = 0;
        if (n) {
            int numBytes = n * (int)sizeof(T);
            p = static_cast<T*>(Allocator::get().bufAlloc(numBytes));
            capacity = numBytes / (int)sizeof(T);
        }
        this->_setDataUnchecked(p, n, capacity ? capacity : hkArrayBase<T>::DONT_DEALLOCATE_FLAG);
    }
    // Copies n elements.  src: reasoned
    static HK_FORCE_INLINE void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            *dst++ = *src++;
    }
    // Resizes the array.  src: reasoned
    HK_FORCE_INLINE void setSize(int n)
    {
        if (this->getCapacity() < n) {
            int capacity = 2 * this->getCapacity();
            hkArrayUtil::_reserve(Allocator::get(), &this->m_data, n < capacity ? capacity : n, sizeof(T));
        }
        this->m_size = n;
    }
};

// The words of a bit field and its bit count.  src: PC_PDB_2019 (class name)
template <class ArrayType>
class hkBitFieldStorage {
public:
    static HK_FORCE_INLINE int getNumWords(int numBits) { return (numBits + 31) >> 5; }

    HK_FORCE_INLINE explicit hkBitFieldStorage(int numBits)
        : m_words(getNumWords(numBits)), m_numBits(numBits)
    {
        m_words.setSize(getNumWords(numBits));
    }

    ArrayType m_words;
    int m_numBits;
};

// The operations of a bit field over its storage.  src: PC_PDB_2019 (class name)
template <class Storage>
class hkBitFieldBase {
public:
    HK_FORCE_INLINE explicit hkBitFieldBase(int numBits) : m_storage(numBits) {}

    Storage m_storage;
};

// A resizable set of bits stored in 32-bit words.  src: PC_PDB_2019 (class name and base of 0x141db1d50)
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > > {
public:
    hkBitField(const hkBitField& other);
};

// src: PC_PDB_2019 0x141db1d50
hkBitField::hkBitField(const hkBitField& other)
    : hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > >(other.m_storage.m_numBits)
{
    const int n = m_storage.m_words.getSize() < other.m_storage.m_words.getSize() ? m_storage.m_words.getSize()
                                                                                    : other.m_storage.m_words.getSize();
    hkArray<unsigned int, hkContainerHeapAllocator>::copy(m_storage.m_words.m_data, other.m_storage.m_words.m_data, n);
}
}   // namespace ns_hkBitField_ctor_hkBitField
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141db1e80
namespace ns_BSTArray_dtor_BSClothUtils {
struct BSClothUtils_BSTransformSet_DeformationBone;  // BSClothUtils::BSTransformSet::DeformationBone
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSClothUtils::BSTransformSet::DeformationBone, BSTArrayHeapAllocator>
struct BSClothUtils_BSTransformSet_DeformationBoneArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSClothUtils();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSClothUtils_BSTransformSet_DeformationBoneArray::BSTArray_dtor_BSClothUtils()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSClothUtils

// @f4 0x141db1ec0
namespace ns_BSTArray_NiPoint3A_BSTArrayHeapAllocator_dtor {
struct NiPoint3A;  // NiPoint3A
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<NiPoint3A, BSTArrayHeapAllocator>
struct NiPoint3AArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_NiPoint3A_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NiPoint3AArray::BSTArray_NiPoint3A_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_NiPoint3A_BSTArrayHeapAllocator_dtor

// @f4 0x141db1f30
namespace ns_hkArray_unsigned_short_hkContainerTempAllocator_dtor {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

struct hkArrayBase {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

const int CAPACITY_MASK = 0x3FFFFFFF;
const int DONT_DEALLOCATE_FLAG = (int)0x80000000;

void hkArray_unsigned_short_hkContainerTempAllocator_dtor(hkArrayBase* array)
{
    int capacityAndFlags = array->m_capacityAndFlags;
    array->m_size = 0;

    if (capacityAndFlags >= 0)
    {
        int numBytes = (capacityAndFlags & CAPACITY_MASK) * 2;
        hkMemoryAllocator* allocator = &hkContainerTempAllocator_s_alloc;
        allocator->bufFree(array->m_data, numBytes);
    }

    array->m_data = 0;
    array->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArray_unsigned_short_hkContainerTempAllocator_dtor

// @f4 0x141db1f90
namespace ns_hkArray_dtor_BSClothUtils {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut) = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct hkContainerHeapAllocatorImpl : hkMemoryAllocator {
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkContainerHeapAllocatorImpl hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {
    hkMemoryAllocator& get(const void*) {
        return hkContainerHeapAllocator_s_alloc;
    }
};

struct hclTransformSetUsage {
    struct TransformTracker {
        ~TransformTracker();
        uint8_t data[0x48];
    };
};

template <class T>
class hkArrayBase {
public:
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray();
};

// src: PC_PDB_2019 0x141db1f90
template <>
hkArray<hclTransformSetUsage::TransformTracker, hkContainerHeapAllocator>::~hkArray() {
    hclTransformSetUsage::TransformTracker* p = m_data;
    for (int32_t i = m_size - 1; i >= 0; --i) {
        p[i].~TransformTracker();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        hkContainerHeapAllocator alloc;
        alloc.get(this).bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(hclTransformSetUsage::TransformTracker)));
    }
    m_data = 0;
    m_capacityAndFlags = static_cast<int32_t>(0x80000000);
}
}   // namespace ns_hkArray_dtor_BSClothUtils
