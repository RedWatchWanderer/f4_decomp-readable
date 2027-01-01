// Functions of Scaleform/gfx/ime/GFx_IMEManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <new>
#include "shared/ObjectSlot.h"
#include "shared/RefCounted.h"
#include "types/Scaleform_GFx_ASIMEManager.h"

namespace Scaleform { namespace GFx { class IMECandidateListStyle; } }

// @f4 0x1422e1f00  Scaleform/kernel/sf_hash.h:664
namespace ns_Scaleform_HashSetBase_FindAlt_Movie {
struct Scaleform_HashSetBase_Iterator;

struct Scaleform_HashSetBase_Iterator
{
    void* pHash; // +0x0
    void* Index; // +0x8
};

void* Scaleform_HashSetBase_findIndexAlt_Movie(void*, void*, void*);

void* Scaleform_HashSetBase_FindAlt_Movie(void* apArg1, Scaleform_HashSetBase_Iterator* apArg2, void* key)
{
    void* result = Scaleform_HashSetBase_findIndexAlt_Movie(apArg1, key, key);
    if ((__int64)result >= 0)
    {
        apArg2->Index = result;
        apArg2->pHash = apArg1;
        return apArg2;
    }
    apArg2->pHash = 0;
    apArg2->Index = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_HashSetBase_FindAlt_Movie

// @f4 0x1422e23c0  Scaleform/kernel/sf_hash.h:690
namespace ns_Scaleform_HashSetBase_findIndexAlt_Movie {
struct Entry { __int64 next; unsigned __int64 hash; void* key; void* value; };
struct Table { __int64 count; unsigned __int64 mask; Entry e[1]; };
inline unsigned __int64 HashBytes(const void* data, unsigned __int64 size) {
    const unsigned char* b = (const unsigned char*)data;
    unsigned __int64 h = 5381;
    while (size > 0) { --size; h = h * 65599 + b[size]; }
    return h;
}
struct Scaleform_HashSetBase {
    Table* pTable;
    __int64 FindCore(void* const& key, unsigned __int64 hashValue) {
        __int64 index = (__int64)hashValue;
        Entry* e = &pTable->e[index];
        if (e->next == -2 || e->hash != hashValue) return -1;
        for (;;) {
            if (e->hash == hashValue && e->key == key) break;
            index = e->next;
            if (index == -1) return -1;
            e = &pTable->e[index];
        }
        return index;
    }
    __int64 Scaleform_HashSetBase_findIndexAlt_Movie(void* const& key);
};
__int64 Scaleform_HashSetBase::Scaleform_HashSetBase_findIndexAlt_Movie(void* const& key) {
    if (!pTable) return -1;
    return FindCore(key, HashBytes(&key, sizeof(key)) & pTable->mask);
}
}   // namespace ns_Scaleform_HashSetBase_findIndexAlt_Movie

// @f4 0x1422e2450  Scaleform/kernel/sf_hash.h:700
namespace ns_Scaleform_HashSetBase_findIndexCore_Movie {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct ShapeMeshProvider;

struct HashNode
{
    intptr_t next;
    uintptr_t hash;
    ShapeMeshProvider* value;
    uint8_t unknown018[0x8];
};

struct HashTable
{
    uint8_t unknown000[0x10];
    HashNode entries[1];
};

class HashSetBase
{
public:
    int64_t findIndexCore(ShapeMeshProvider* const& key, uintptr_t hash) const;
    HashTable* pTable;
};

int64_t HashSetBase::findIndexCore(ShapeMeshProvider* const& key, uintptr_t hashValue) const
{
    HashTable* table = this->pTable;
    HashNode* entry = &table->entries[hashValue];
    uintptr_t index = hashValue;
    if (entry->next == -2 || entry->hash != hashValue)
        return -1;
    while (true)
    {
        if (entry->hash == hashValue && entry->value == key)
            return index;
        index = entry->next;
        if (index == -1)
            return -1;
        entry = &table->entries[index];
    }
}
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_Movie

// @f4 0x1422e24b0  Scaleform/kernel/sf_hash.h:1279
namespace ns_Scaleform_Hash_ctor_GFx {
struct Scaleform_Hash;

struct Scaleform_Hash
{
    void* mHash; // +0x0
};


Scaleform_Hash* Scaleform_Hash_ctor_GFx(Scaleform_Hash* apArg1)
{
    apArg1->mHash = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_Hash_ctor_GFx

// @f4 0x1422e24c0  Scaleform/kernel/sf_hash.h:1147
namespace ns_Scaleform_HashNode_ctor_GFx_IMEManager {
namespace Scaleform {
class RefCountVImpl { public: virtual ~RefCountVImpl(); };
void Scaleform_RefCountImpl_AddRef(RefCountVImpl*);
namespace GFx { class Movie; class ASIMEManager : public RefCountVImpl { }; }
template <class C> class Ptr
{
public:
    C* pObject;
    Ptr(const Ptr& o) : pObject(o.pObject) {  }
};
struct HashNodeX
{
    GFx::Movie* First;
    Ptr<GFx::ASIMEManager> Second;
    HashNodeX* Scaleform_HashNode_ctor_Movie(const HashNodeX& src)
    {
        First = src.First;
        if (src.Second.pObject) Scaleform_RefCountImpl_AddRef(src.Second.pObject);
        Second.pObject = src.Second.pObject;
        return this;
    }
};
HashNodeX* f(HashNodeX* a, const HashNodeX& b) { return a->Scaleform_HashNode_ctor_Movie(b); }
}
}   // namespace ns_Scaleform_HashNode_ctor_GFx_IMEManager

// @f4 0x1422e2500  Scaleform/kernel/sf_hash.h:1148
namespace ns_Scaleform_HashNode_ctor_GFx_Movie_Ptr_ASIMEManager_FixedSizeHash_NodeRef {
// src: PC_PDB_2019 0x1422e2500
namespace Scaleform
{
class RefCountVImpl
{
};

// AddRef of the reference-counted object: this pointer in the first argument.
void Scaleform_RefCountImpl_AddRef(RefCountVImpl* pObject);

namespace GFx
{
class Movie;

class ASIMEManager : public RefCountVImpl
{
};

template<class T>
class Ptr
{
public:
    T* pObject;   // 0x00

    Ptr() : pObject(0) {}

    Ptr(const Ptr& src)
    {
        if (src.pObject)
            Scaleform_RefCountImpl_AddRef(src.pObject);
        pObject = src.pObject;
    }
};
}

template<class T>
class FixedSizeHash
{
public:
    uint32_t Value;
};

template<class Key, class Value, class HashFnc>
class HashNode
{
public:
    typedef Key KeyType;
    typedef Value ValueType;

    struct NodeRef
    {
        const KeyType* pFirst;      // 0x00
        const ValueType* pSecond;  // 0x08
    };

    KeyType First;      // 0x00
    ValueType Second;  // 0x08

    HashNode(const NodeRef& src);
};

template<class Key, class Value, class HashFnc>
HashNode<Key, Value, HashFnc>::HashNode(const NodeRef& src)
    : First(*src.pFirst), Second(*src.pSecond)
{
}

template class HashNode<GFx::Movie*, GFx::Ptr<GFx::ASIMEManager>, FixedSizeHash<GFx::Movie*> >;
}
}   // namespace ns_Scaleform_HashNode_ctor_GFx_Movie_Ptr_ASIMEManager_FixedSizeHash_NodeRef

// @f4 0x1422e2560  Scaleform/kernel/sf_hash.h:1234
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_HashNode_GFx_Movie_Ptr_ASIMEManager_FixedSizeHash_int64 {
struct Scaleform_HashsetCachedNodeEntry;
struct Scaleform_HashNode;

struct Scaleform_HashsetCachedNodeEntry
{
    void* NextInChain; // +0x0
    uint8_t pad8[0x8];
    void* Value_First; // +0x10
    void* Value_Second; // +0x18
};

struct Scaleform_HashNode
{
    void* First; // +0x0
    void* Second; // +0x8
};

void Scaleform_RefCountImpl_AddRef(void*, Scaleform_HashNode*, void*);

Scaleform_HashsetCachedNodeEntry* Scaleform_HashsetCachedNodeEntry_ctor_Movie_Ptr_ASIMEManager_int64(Scaleform_HashsetCachedNodeEntry* apArg1, Scaleform_HashNode* key, void* next)
{
    apArg1->NextInChain = next;
    apArg1->Value_First = key->First;
    if (key->Second != 0)
    {
        Scaleform_RefCountImpl_AddRef(key->Second, key, next);
    }
    apArg1->Value_Second = key->Second;
    return apArg1;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_HashNode_GFx_Movie_Ptr_ASIMEManager_FixedSizeHash_int64

// @f4 0x1422e25a0  Scaleform/kernel/sf_hash.h:1236
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_Movie_Ptr_ASIMEManager_NodeRef {
void Scaleform_RefCountImpl_AddRef(void* object);

struct Scaleform_HashNode_NodeRef
{
    void** pFirst;
    void** pSecond;
};

struct Scaleform_HashsetCachedNodeEntry
{
    void* NextInChain;
    uint64_t HashValue;
    void* Value_First;
    void* Value_Second;
};

Scaleform_HashsetCachedNodeEntry* Scaleform_HashsetCachedNodeEntry_ctor_Movie_Ptr_ASIMEManager_NodeRef(Scaleform_HashsetCachedNodeEntry* result, Scaleform_HashNode_NodeRef* keyRef, void* next)
{
    result->NextInChain = next;
    result->Value_First = *keyRef->pFirst;

    void** slot = keyRef->pSecond;
    if (*slot != nullptr)
        Scaleform_RefCountImpl_AddRef(*slot);

    result->Value_Second = *slot;
    return result;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_Movie_Ptr_ASIMEManager_NodeRef

// @f4 0x1422e25e0  Scaleform/kernel/sf_hash.h:1232
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_GFx_IMEManager {
void Scaleform_RefCountImpl_AddRef(void* object);

struct Scaleform_HashsetCachedNodeEntry
{
    uint64_t NextInChain;
    uint64_t HashValue;
    uint64_t Value_First;
    void* Value_Second;
};

Scaleform_HashsetCachedNodeEntry* Scaleform_HashsetCachedNodeEntry_ctor_GFx_Movie_Ptr_ASIMEManager(Scaleform_HashsetCachedNodeEntry* destination, Scaleform_HashsetCachedNodeEntry* e)
{
    destination->NextInChain = e->NextInChain;
    destination->HashValue = e->HashValue;
    destination->Value_First = e->Value_First;

    if (e->Value_Second != nullptr)
        Scaleform_RefCountImpl_AddRef(e->Value_Second);

    destination->Value_Second = e->Value_Second;
    return destination;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_GFx_IMEManager

// @f4 0x1422e2630  Scaleform/kernel/SF_RefCount.h:402
void Scaleform_RefCountImpl_AddRef(void* object);

ObjectSlot* Scaleform_Ptr_Scaleform_GFx_ASIMEManager_ctor_GFx_IMEManager(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        Scaleform_RefCountImpl_AddRef(object);
    destination->object = source->object;
    return destination;
}

// @f4 0x1422e27c0  Scaleform/kernel/sf_hash.h:202
namespace ns_Scaleform_HashSetBase_dtor_Movie {
class MemoryManager {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void Free(void* block);
};

namespace Scaleform { class MemoryHeap; }
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct Slot {
    int64_t key;
    uint64_t unk08;
    uint64_t unk10;
    void* obj;
};

struct Table {
    uint64_t unk00;
    uint64_t lastIndex;
    Slot slots[1];
};
void* Scaleform_RefCountImpl_Release(void*);

void Scaleform_HashSetBase_dtor_Movie(Table** self)
{
    Table* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            Slot& slot = (*self)->slots[index];
            if (slot.key != -2) {
                void* obj = slot.obj;
                if (obj)
                    Scaleform_RefCountImpl_Release(obj);
                slot.key = -2;
            }
        }
        Table* block = *self;
        if (block)
            ((MemoryManager*)Scaleform_Memory_pGlobalHeap)->Free(block);
        *self = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_Movie

// @f4 0x1422e2880  Scaleform/gfx/ime/GFx_IMEManager.cpp:19
namespace ns_Scaleform_GFx_IMEManagerBase_dtor {
namespace Scaleform {

class MemoryHeap {
public:
    virtual ~MemoryHeap();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Free(void* p);
};

// The global heap.
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

class RefCountNTSImpl {
public:
    void Release() const;
};

// Thread-safe virtual reference count (Release out of line).
class RefCountVImpl {
public:
    void Scaleform_RefCountImpl_Release();
};

// Destructor of the state's reference-count base.
void Scaleform_RefCountImplCore_dtor(void* apObject);

namespace GFx {

class ASIMEManager : public RefCountVImpl {
};

class TextField : public RefCountNTSImpl {
};

class Movie;
class Loader;
class Log;

struct StringData {
    uint64_t Size;
    long RefCount;
};

// Movie to IME manager hash (its destructor is out of line).
struct MovieIMEManagerHash {
    void* pTable;

    void Scaleform_HashSetBase_dtor_Movie();
};

// Vtables of IMEManagerBase and State.
extern const void* Scaleform_GFx_IMEManagerBase_vftable[];
extern const void* Scaleform_GFx_State_vftable[];

class IMEManagerBase {
public:
    const void* const* vtable;
    uint8_t unk08[0x10];
    ASIMEManager* pASIMEManager;          // 18
    Movie* pMovie;                        // 20
    Loader* pLoader;                      // 28
    TextField* pTextField;                // 30
    int64_t CursorPosition;               // 38
    uintptr_t CandidateSwfPath;           // 40
    bool IMEDisabled;                     // 48
    MovieIMEManagerHash MovieASIMEManagerHash;  // 50
    bool bCheckIMEExists;                 // 58
    Log* pLog;                            // 60

    void Scaleform_GFx_IMEManagerBase_dtor();
};

// Destructor: drops the active IME manager, destroys the members, then runs the State destructor.
void IMEManagerBase::Scaleform_GFx_IMEManagerBase_dtor()
{
    vtable = Scaleform_GFx_IMEManagerBase_vftable;
    if (pASIMEManager)
        pASIMEManager->Scaleform_RefCountImpl_Release();
    pASIMEManager = 0;

    MovieASIMEManagerHash.Scaleform_HashSetBase_dtor_Movie();

    StringData* data = reinterpret_cast<StringData*>(CandidateSwfPath & ~static_cast<uintptr_t>(3));
    if (_InterlockedDecrement(&data->RefCount) == 0)
        Scaleform_Memory_pGlobalHeap->Free(data);

    if (pTextField)
        pTextField->Release();
    if (pASIMEManager)
        pASIMEManager->Scaleform_RefCountImpl_Release();

    vtable = Scaleform_GFx_State_vftable;
    Scaleform_RefCountImplCore_dtor(this);
}

}
}
}   // namespace ns_Scaleform_GFx_IMEManagerBase_dtor

// @f4 0x1422e2900
namespace ns_Scaleform_HashNode_operator_assign_GFx_IMEManager {
struct Scaleform_HashNode;
struct Object2;

struct Scaleform_HashNode
{
    void* First; // +0x0
    void* Second; // +0x8
};

struct Object2
{
    void* First; // +0x0
    void* Second; // +0x8
};

void Scaleform_RefCountImpl_AddRef(void*, Scaleform_HashNode*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_HashNode_operator_assign_GFx_IMEManager(Object2* apArg1, Scaleform_HashNode* apArg2)
{
    apArg1->First = apArg2->First;
    if (apArg2->Second != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2->Second, apArg2);
    }
    if (apArg1->Second != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->Second);
    }
    apArg1->Second = apArg2->Second;
    return apArg1;
}
}   // namespace ns_Scaleform_HashNode_operator_assign_GFx_IMEManager

// @f4 0x1422e2950  Scaleform/kernel/sf_hash.h:1149
namespace ns_Scaleform_HashNode_operator_assign_GFx_Movie_Ptr_ASIMEManager_FixedSizeHash_NodeRef {
void Scaleform_RefCountImpl_AddRef(void* object);
void* Scaleform_RefCountImpl_Release(void*);

struct RefSlot {
    void* object;
};

struct Scaleform_HashNode_NodeRef {
    RefSlot* pFirst;
    RefSlot* pSecond;
};

struct Scaleform_HashNode {
    void* First;
    void* Second;
};

void* Scaleform_HashNode_operator_assign_GFx_Movie_Ptr_ASIMEManager_FixedSizeHash_NodeRef(Scaleform_HashNode* self, const Scaleform_HashNode_NodeRef* src)
{
    self->First = src->pFirst->object;
    RefSlot* second = src->pSecond;
    if (second->object)
        Scaleform_RefCountImpl_AddRef(second->object);
    if (self->Second)
        Scaleform_RefCountImpl_Release(self->Second);
    return self->Second = second->object;
}
}   // namespace ns_Scaleform_HashNode_operator_assign_GFx_Movie_Ptr_ASIMEManager_FixedSizeHash_NodeRef

// @f4 0x1422e29a0  Scaleform/kernel/SF_RefCount.h:447
namespace ns_Scaleform_Ptr_Scaleform_GFx_ASIMEManager_operator_assign_GFx_IMEManager {
struct Scaleform_Ptr_Scaleform_GFx_ASIMEManager;
struct Object2;

struct Scaleform_Ptr_Scaleform_GFx_ASIMEManager
{
    void* pObject; // +0x0
};

struct Object2
{
    void* pObject; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, Scaleform_Ptr_Scaleform_GFx_ASIMEManager*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_GFx_ASIMEManager_operator_assign_GFx_IMEManager(Object2* apArg1, Scaleform_Ptr_Scaleform_GFx_ASIMEManager* src)
{
    if (src->pObject != 0)
    {
        Scaleform_RefCountImpl_AddRef(src->pObject, src);
    }
    if (apArg1->pObject != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->pObject);
    }
    apArg1->pObject = src->pObject;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_ASIMEManager_operator_assign_GFx_IMEManager

// @f4 0x1422e29e0  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_GFx_ASIMEManager_operator_assign_GFx_IMEManager_2 {
struct Scaleform_Ptr_Scaleform_GFx_ASIMEManager;

struct Scaleform_Ptr_Scaleform_GFx_ASIMEManager
{
    void* pObject; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_GFx_ASIMEManager_operator_assign_GFx_IMEManager_2(Scaleform_Ptr_Scaleform_GFx_ASIMEManager* apArg1, void* psrc)
{
    if (psrc != 0)
    {
        Scaleform_RefCountImpl_AddRef(psrc, psrc);
    }
    if (apArg1->pObject != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->pObject);
    }
    apArg1->pObject = psrc;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_ASIMEManager_operator_assign_GFx_IMEManager_2

// @f4 0x1422e2a20  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_GFx_ASIMEManager_IMEFuncHandler_operator_assign {
// src: PC_PDB_2019 0x1422e2a20
namespace Scaleform
{
	namespace GFx
	{
		namespace ASIMEManager
		{
			class IMEFuncHandler;
		}
	}
	void Scaleform_RefCountImpl_Release(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			Scaleform_RefCountImpl_Release(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<GFx::ASIMEManager::IMEFuncHandler>;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_ASIMEManager_IMEFuncHandler_operator_assign

// @f4 0x1422e2a60  Scaleform/kernel/SF_RefCount.h:447
namespace ns_Scaleform_Ptr_Scaleform_GFx_TextField_operator_assign_GFx_IMEManager {

struct Scaleform_Ptr_Scaleform_GFx_TextField
{
    RefCounted* pObject;
};

void Scaleform_RefCountNTSImpl_Release(RefCounted* object);

Scaleform_Ptr_Scaleform_GFx_TextField* Scaleform_Ptr_Scaleform_GFx_TextField_operator_assign_GFx_IMEManager(Scaleform_Ptr_Scaleform_GFx_TextField* destination, Scaleform_Ptr_Scaleform_GFx_TextField* src)
{
    RefCounted* replacement = src->pObject;
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = destination->pObject;
    if (previous != NULL)
        Scaleform_RefCountNTSImpl_Release(previous);

    destination->pObject = src->pObject;
    return destination;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_TextField_operator_assign_GFx_IMEManager

// @f4 0x1422e2aa0  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_GFx_TextField_operator_assign_GFx_IMEManager_2 {

struct Scaleform_Ptr_Scaleform_GFx_TextField
{
    RefCounted* pObject;
};

void Scaleform_RefCountNTSImpl_Release(RefCounted* object);

Scaleform_Ptr_Scaleform_GFx_TextField* Scaleform_Ptr_Scaleform_GFx_TextField_operator_assign_GFx_IMEManager_2(Scaleform_Ptr_Scaleform_GFx_TextField* holder, RefCounted* psrc)
{
    if (psrc != NULL)
        ++psrc->refCount;

    RefCounted* previous = holder->pObject;
    if (previous != NULL)
        Scaleform_RefCountNTSImpl_Release(previous);

    holder->pObject = psrc;
    return holder;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_TextField_operator_assign_GFx_IMEManager_2

// @f4 0x1422e2c30
namespace ns_Scaleform_HashNode_scalar_deleting_dtor_Movie {
struct Scaleform_HashNode;

struct Scaleform_HashNode
{
    uint8_t pad0[0x8];
    void* Second; // +0x8
};

void operator_delete_BGSAIWorldLocation(void*);
void Scaleform_RefCountImpl_Release(void*, int);

void* Scaleform_HashNode_scalar_deleting_dtor_Movie(Scaleform_HashNode* apArg1, int apArg2)
{
    if (apArg1->Second != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->Second, apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_HashNode_scalar_deleting_dtor_Movie

// @f4 0x1422e2c70
namespace ns_Scaleform_GFx_ASIMEManager_IMEFuncHandler_scalar_deleting_dtor {
struct IMEFuncHandler;
struct MemoryHeap;

struct IMEFuncHandler
{
    void* m0; // +0x0
};

struct MemoryHeap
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
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_FunctionHandler_vftable[];
void Scaleform_RefCountImplCore_dtor(IMEFuncHandler*, int);

void* Scaleform_GFx_ASIMEManager_IMEFuncHandler_scalar_deleting_dtor(IMEFuncHandler* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_GFx_FunctionHandler_vftable;
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_ASIMEManager_IMEFuncHandler_scalar_deleting_dtor

// @f4 0x1422e2cc0
namespace ns_Scaleform_GFx_IMEManagerBase_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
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
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_IMEManagerBase_dtor(void*, int);

void* Scaleform_GFx_IMEManagerBase_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_IMEManagerBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_IMEManagerBase_scalar_deleting_dtor

// @f4 0x1422e2d00  Scaleform/kernel/sf_hash.h:1300
namespace ns_Scaleform_Hash_Add_Movie {
// Scaleform::Hash<...>::Add(const C& key, const U& value), key size 8
// src: PC_PDB_2019 0x1422e2d00
struct Key { char bytes[8]; };
struct Value { void* pObject; };

// HashNode<C, U, HashF>::NodeRef
struct Scaleform_HashNode_NodeRef
{
    const Key* pFirst;
    const Value* pSecond;
    Scaleform_HashNode_NodeRef(const Key& f, const Value& s) : pFirst(&f), pSecond(&s) {}
};

// Scaleform::FixedSizeHash<C>: SDBM hash of the key's bytes
inline unsigned __int64 SDBM_Hash(const void* dataIn, unsigned __int64 size)
{
    const unsigned char* data = (const unsigned char*)dataIn;
    unsigned __int64 h = 5381;
    while (size > 0)
    {
        size--;
        h = (h << 16) + (h << 6) - h + (unsigned __int64)data[size];
    }
    return h;
}

struct HashSet
{
    void* pTable;
    void Scaleform_HashSetBase_add_Movie(void* pheapAddr, const Scaleform_HashNode_NodeRef& key, unsigned __int64 hashValue); // HashSetBase::add<NodeRef>
};

struct Scaleform_Hash
{
    HashSet mHash;
    void Scaleform_Hash_Add_Movie(const Key& key, const Value& value);
};

void Scaleform_Hash::Scaleform_Hash_Add_Movie(const Key& key, const Value& value)
{
    Scaleform_HashNode_NodeRef e(key, value);
    mHash.Scaleform_HashSetBase_add_Movie(this, e, SDBM_Hash(&key, sizeof(Key)));
}
}   // namespace ns_Scaleform_Hash_Add_Movie

// @f4 0x1422e2d50  Scaleform/gfx/ime/GFx_IMEManager.h:368
namespace ns_Scaleform_GFx_IMEManagerBase_BroadcastDisplayStatusWindow {

void Scaleform_GFx_IMEManagerBase_BroadcastDisplayStatusWindow(int64_t self)
{
  int64_t *value1;

  value1 = *(int64_t **)(self + 0x18);
  if (value1 == (int64_t *)0x0) {
    return;
  }
                     ((Scaleform::GFx::ASIMEManager *)value1)->BroadcastDisplayStatusWindow("");
  return;
}
}   // namespace ns_Scaleform_GFx_IMEManagerBase_BroadcastDisplayStatusWindow

// @f4 0x1422e2d70  Scaleform/gfx/ime/GFx_IMEManager.h:287
namespace ns_Scaleform_GFx_IMEManagerBase_BroadcastIMEConversion {
// src: PC_PDB_2019 0x1422e2d70

namespace Scaleform
{
namespace GFx
{
// The platform IME manager the base class forwards to. Its full virtual order is
// not described by the shared headers; only the slot this forwarder reaches is
// named.
class IMEManagerImpl
{
public:
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual void reserved3();

    virtual void BroadcastIMEConversion(const wchar_t* pString);
};

class IMEManagerBase
{
public:
    virtual void BroadcastIMEConversion(const wchar_t* pString);

private:
    unsigned char m_state[0x10];
    IMEManagerImpl* pASIMEManager;
};
}
}

void Scaleform::GFx::IMEManagerBase::BroadcastIMEConversion(const wchar_t* pString)
{
    if (pASIMEManager)
    {
        pASIMEManager->BroadcastIMEConversion(pString);
    }
}
}   // namespace ns_Scaleform_GFx_IMEManagerBase_BroadcastIMEConversion

// @f4 0x1422e2d90  Scaleform/gfx/ime/GFx_IMEManager.h:358
namespace ns_Scaleform_GFx_IMEManagerBase_BroadcastRemoveStatusWindow {

void Scaleform_GFx_IMEManagerBase_BroadcastRemoveStatusWindow(int64_t self)
{
  int64_t *value1;

  value1 = *(int64_t **)(self + 0x18);
  if (value1 == (int64_t *)0x0) {
    return;
  }
                     ((Scaleform::GFx::ASIMEManager *)value1)->BroadcastRemoveStatusWindow("");
  return;
}
}   // namespace ns_Scaleform_GFx_IMEManagerBase_BroadcastRemoveStatusWindow

// @f4 0x1422e2db0  Scaleform/gfx/ime/GFx_IMEManager.h:348
namespace ns_Scaleform_GFx_IMEManagerBase_BroadcastSetConversionStatus {
namespace Scaleform {
namespace GFx {

class ASIMEManager {
public:
    virtual void BroadcastIMEComposition() {}
    virtual void OnCandidateListLoaded(char const* pString) {}
    virtual void SetActiveMovie(void* pMovie) {}
    virtual void ClearActiveMovie() {}
    virtual void StartComposition() {}
    virtual void FinalizeComposition() {}
    virtual void OnEnableIME(bool bEnable) {}
    virtual void SetConversionMode(unsigned int mode) {}
    virtual void SetWideCursor(bool bWide) {}
    virtual void OnShutdown() {}
    virtual void BroadcastSetConversionStatus(char const* pString) {}
};

class IMEManagerBase {
public:
    virtual void BroadcastSetCurrentInputLanguage(char const* pString); // src: PC_PDB_2019 0x1422e2db0

    __int64 unk08;
    __int64 unk10;
    ASIMEManager* pASIMEManager;
};

void IMEManagerBase::BroadcastSetCurrentInputLanguage(char const* pString)
{
    if (pASIMEManager)
        pASIMEManager->BroadcastSetConversionStatus(pString);
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_IMEManagerBase_BroadcastSetConversionStatus

// @f4 0x1422e2dd0  Scaleform/gfx/ime/GFx_IMEManager.h:328
namespace ns_Scaleform_GFx_IMEManagerBase_BroadcastSetCurrentInputLanguage {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class ASIMEManager
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void BroadcastSetCurrentInputLanguage(const char* pString);
};

struct IMEManagerBase
{
    uint8_t unknown000[0x18];
    ASIMEManager* pASIMEManager;
};

void Scaleform_GFx_IMEManagerBase_BroadcastSetCurrentInputLanguage(IMEManagerBase* object, const char* pString)
{
    ASIMEManager* manager = object->pASIMEManager;
    if (manager != nullptr)
        manager->BroadcastSetCurrentInputLanguage(pString);
}
}   // namespace ns_Scaleform_GFx_IMEManagerBase_BroadcastSetCurrentInputLanguage

// @f4 0x1422e2df0  Scaleform/gfx/ime/GFx_IMEManager.h:338
namespace ns_Scaleform_GFx_IMEManagerBase_BroadcastSetIMEName {
namespace Scaleform { namespace GFx {
class Movie {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void BroadcastSetIMEName(const char* pString);   // 48
};
class IMEManagerBase {
public:
    virtual ~IMEManagerBase();
    virtual void BroadcastSetSupportedIMEs(const char* pString);
    uint64_t unk08, unk10;
    Movie* pMovie;   // 18
};
}}

// src: PC_PDB_2019 0x1422e2df0
void Scaleform::GFx::IMEManagerBase::BroadcastSetSupportedIMEs(const char* pString) {
    if (pMovie)
        pMovie->BroadcastSetIMEName(pString);
}
}   // namespace ns_Scaleform_GFx_IMEManagerBase_BroadcastSetIMEName

// @f4 0x1422e2e10  Scaleform/gfx/ime/GFx_IMEManager.h:317
namespace ns_Scaleform_GFx_IMEManagerBase_BroadcastSetSupportedIMEs {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct ASIMEManager
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void BroadcastSetSupportedIMEs(const char* pString);
};

struct IMEManagerBase
{
    uint8_t unknown000[0x18];
    ASIMEManager* pASIMEManager;
};

void Scaleform_GFx_IMEManagerBase_BroadcastSetSupportedIMEs(IMEManagerBase* object, const char* pString)
{
    ASIMEManager* manager = object->pASIMEManager;
    if (manager != NULL)
        manager->BroadcastSetSupportedIMEs(pString);
}
}   // namespace ns_Scaleform_GFx_IMEManagerBase_BroadcastSetSupportedIMEs

// @f4 0x1422e2e30  Scaleform/gfx/ime/GFx_IMEManager.h:307
namespace ns_Scaleform_GFx_IMEManagerBase_BroadcastSetSupportedLanguages {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform
{
namespace GFx
{

class ASIMEManager
{
public:
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void BroadcastSetSupportedLanguages(const char* pString) = 0;
};

struct IMEManagerBase
{
    uint8_t unknown000[0x18];
    ASIMEManager* pASIMEManager;
};

}
}

void Scaleform_GFx_IMEManagerBase_BroadcastSetSupportedLanguages(Scaleform::GFx::IMEManagerBase* object, const char* pString)
{
    Scaleform::GFx::ASIMEManager* manager = object->pASIMEManager;
    if (manager != nullptr)
        manager->BroadcastSetSupportedLanguages(pString);
}
}   // namespace ns_Scaleform_GFx_IMEManagerBase_BroadcastSetSupportedLanguages

// @f4 0x1422e2e50  Scaleform/gfx/ime/GFx_IMEManager.h:297
namespace ns_Scaleform_GFx_IMEManagerBase_BroadcastSwitchLanguage {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace GFx {

struct IMEState
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void BroadcastSwitchLanguage();
};

struct IMEManagerBase
{
    uint8_t unknown000[0x18];
    IMEState* pASIMEManager;
};

}
}

void Scaleform_GFx_IMEManagerBase_BroadcastSwitchLanguage(Scaleform::GFx::IMEManagerBase* const object, const char* pString)
{
    Scaleform::GFx::IMEState* imeManager = object->pASIMEManager;
    if (imeManager != NULL)
        imeManager->BroadcastSwitchLanguage();
}
}   // namespace ns_Scaleform_GFx_IMEManagerBase_BroadcastSwitchLanguage

// @f4 0x1422e2e70  Scaleform/gfx/ime/GFx_IMEManager.cpp:347
namespace ns_Scaleform_GFx_ASIMEManager_IMEFuncHandler_Call {
struct IMEFuncHandler;
struct IMEManagerBase;

struct IMEFuncHandler
{
    uint8_t pad0[0x10];
    IMEManagerBase* pimeManager; // +0x10
};

struct IMEManagerBase
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
};


void Scaleform_GFx_ASIMEManager_IMEFuncHandler_Call(IMEFuncHandler* apArg1)
{
    apArg1->pimeManager->vf3();
}
}   // namespace ns_Scaleform_GFx_ASIMEManager_IMEFuncHandler_Call

// @f4 0x1422e2e80  Scaleform/kernel/sf_hash.h:414
namespace ns_Scaleform_HashSetBase_CheckExpand_Movie {
struct Scaleform_HashSetBase_TableType
{
    uint64_t EntryCount;
    uint64_t SizeMask;
};

struct Scaleform_HashSetBase
{
    Scaleform_HashSetBase_TableType* pTable;
};

void Scaleform_HashSetBase_setRawCapacity_Movie(Scaleform_HashSetBase* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand_Movie(Scaleform_HashSetBase* object, void* pmemAddr)
{
    Scaleform_HashSetBase_TableType* data = object->pTable;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity_Movie(object, pmemAddr, 8);
        return;
    }
    uint64_t capacity = data->SizeMask;
    uint64_t count = data->EntryCount;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity_Movie(object, pmemAddr, capacity * 2 + 2);
}
}   // namespace ns_Scaleform_HashSetBase_CheckExpand_Movie

// @f4 0x1422e2ed0  Scaleform/kernel/sf_hash.h:236
namespace ns_Scaleform_HashSetBase_Clear_Movie {
class MemoryManager {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void Free(void* block);
};

namespace Scaleform { class MemoryHeap; }
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct Slot {
    int64_t key;
    uint64_t unk08;
    uint64_t unk10;
    void* obj;
};

struct Table {
    uint64_t unk00;
    uint64_t lastIndex;
    Slot slots[1];
};
void* Scaleform_RefCountImpl_Release(void*);

void Scaleform_HashSetBase_Clear_Movie(Table** self)
{
    Table* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            Slot& slot = (*self)->slots[index];
            if (slot.key != -2) {
                void* obj = slot.obj;
                if (obj)
                    Scaleform_RefCountImpl_Release(obj);
                slot.key = -2;
            }
        }
        Table* block = *self;
        if (block)
            ((MemoryManager*)Scaleform_Memory_pGlobalHeap)->Free(block);
        *self = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_Clear_Movie

// @f4 0x1422e2f60  Scaleform/kernel/sf_hash.h:1244
namespace ns_Scaleform_HashsetCachedNodeEntry_Clear_Movie {
struct Scaleform_HashsetCachedNodeEntry;

struct Scaleform_HashsetCachedNodeEntry
{
    __int64 NextInChain; // +0x0
    uint8_t pad8[0x10];
    void* Value_Second; // +0x18
};

void Scaleform_RefCountImpl_Release(void*);

void Scaleform_HashsetCachedNodeEntry_Clear_Movie(Scaleform_HashsetCachedNodeEntry* apArg1)
{
    if (apArg1->Value_Second != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->Value_Second);
    }
    apArg1->NextInChain = -2;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_Clear_Movie

// @f4 0x1422e2f90  Scaleform/gfx/ime/GFx_IMEManager.cpp:239
namespace ns_Scaleform_GFx_IMEManagerBase_ClearActiveMovie {
struct IMEManagerBase
{
    void** vtable;
    uint64_t unk08;
    uint64_t unk10;
    void* pASIMEManager;
    void* pMovie;
    uint64_t pLoader;
    void* pTextField;
};

void Scaleform_HashSetBase_RemoveAlt_Movie(void* owner, void* list);
void Scaleform_RefCountNTSImpl_Release(void* object);

namespace Scaleform {
namespace GFx {
struct ASIMEManager {
    virtual void Unk00();
    virtual void ShutDown();
};
}
}

void Scaleform_GFx_IMEManagerBase_ClearActiveMovie(IMEManagerBase* holder)
{
    if (holder->pMovie != 0)
    {
        Scaleform_HashSetBase_RemoveAlt_Movie((uint8_t*)holder + 0x50, &holder->pMovie);

        void* callback = holder->pASIMEManager;
        if (callback != 0)
        {
            void** vtable = *(void***)callback;
            reinterpret_cast<Scaleform::GFx::ASIMEManager*>(callback)->ShutDown();
        }

        void* allocated = holder->pTextField;
        if (allocated != 0)
            Scaleform_RefCountNTSImpl_Release(allocated);

        holder->pTextField = 0;
        holder->pMovie = 0;
        void** vtable = holder->vtable;
        ((void (*)(IMEManagerBase*))vtable[0x17])(holder);
    }
}
}   // namespace ns_Scaleform_GFx_IMEManagerBase_ClearActiveMovie

// @f4 0x1422e2ff0  Scaleform/gfx/ime/GFx_IMEManager.h:211
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_IMEManagerBase_ClearCandidateListPath() {
}

// @f4 0x1422e3000  Scaleform/gfx/ime/GFx_IMEManager.cpp:92
namespace ns_Scaleform_GFx_IMEManagerBase_ClearComposition {
struct IMEManagerBase {
    char pad00[0x30];
    void* pTextField;
    void ClearComposition();
};

void Scaleform_GFx_TextField_ClearCompositionString(void* target);

void IMEManagerBase::ClearComposition()
{
    void* target = pTextField;
    if (target != 0)
        Scaleform_GFx_TextField_ClearCompositionString(target);
}
}   // namespace ns_Scaleform_GFx_IMEManagerBase_ClearComposition

// @f4 0x1422e3010  Scaleform/gfx/ime/GFx_IMEManager.cpp:329
namespace ns_Scaleform_GFx_IMEManagerBase_DoFinalize {
struct IMEManagerBase;

struct IMEManagerBase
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
    uint8_t pad8[0x28];
    void* pTextField; // +0x30
    void DoFinalize();
};

void Scaleform_RefCountNTSImpl_Release(void*);

void IMEManagerBase::DoFinalize()
{
    vf24();
    if (pTextField != 0)
    {
        Scaleform_RefCountNTSImpl_Release(pTextField);
    }
    pTextField = 0;
}
}   // namespace ns_Scaleform_GFx_IMEManagerBase_DoFinalize

// @f4 0x1422e3060  Scaleform/gfx/ime/GFx_IMEManager.cpp:338
typedef void (*Callback0V)(void);

void Scaleform_GFx_IMEManagerBase_EnableIME(int64_t *self,char enable)
{
  if ((char)self[9] == enable) {
    *(bool *)(self + 9) = (char)self[9] == '\0';
                     ((Callback0V)(*(uint64_t *)(*self + 0xe0)))();
    return;
  }
  return;
}

// @f4 0x1422e3080  Scaleform/kernel/sf_hash.h:1382
namespace ns_Scaleform_Hash_End {
struct Scaleform_HashSetBase_Iterator;

struct Scaleform_HashSetBase_Iterator
{
    void* pHash; // +0x0
    void* Index; // +0x8
};


Scaleform_HashSetBase_Iterator* Scaleform_Hash_End(void* apArg1, Scaleform_HashSetBase_Iterator* apArg2)
{
    apArg2->pHash = 0;
    apArg2->Index = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_Hash_End

// @f4 0x1422e3090  Scaleform/kernel/sf_hash.h:649
namespace ns_Scaleform_HashSetBase_End {
struct Scaleform_HashSetBase_Iterator;

struct Scaleform_HashSetBase_Iterator
{
    void* pHash; // +0x0
    void* Index; // +0x8
};


Scaleform_HashSetBase_Iterator* Scaleform_HashSetBase_End(void* apArg1, Scaleform_HashSetBase_Iterator* apArg2)
{
    apArg2->pHash = 0;
    apArg2->Index = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_HashSetBase_End

// @f4 0x1422e30a0  Scaleform/gfx/ime/GFx_IMEManager.cpp:64
namespace ns_Scaleform_GFx_IMEManagerBase_FinalizeComposition {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Scaleform_GFx_TextField;
struct MemoryHeap;

struct Object3
{
    Object4* m0;
    uint8_t pad8[0x58];
};

struct Object2
{
    uint8_t pad0[0x2978];
    Object3 m2978[1];
    uint8_t pad29d8[0x57c];
    uint8_t m2f54;
};

struct Object4
{
    int m0;
    uint8_t pad4[0x4];
    Scaleform_GFx_TextField* m8;
};

struct Scaleform_GFx_TextField
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf7();
    virtual void vf6();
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
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual int vf81();
    int RefCount;
};

struct MemoryHeap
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
    virtual void Free(void*);
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountNTSImpl_Release(void*);
void Scaleform_GFx_TextField_CommitCompositionString(void*, const wchar_t*, uint64_t);
uint64_t Scaleform_GFx_TextField_GetBeginIndex(void*);
uint64_t Scaleform_GFx_TextField_GetEndIndex(void*);
void Scaleform_GFx_TextField_ReplaceTextA(void*, const wchar_t*, uint64_t, uint64_t, uint64_t);

struct IMEManagerBase
{
    uint8_t pad0[0x20];
    Object2* pMovie;
    uint8_t pad28[0x8];
    void* pTextField;

    void FinalizeComposition(const wchar_t* pstr, uint64_t len);
};

void IMEManagerBase::FinalizeComposition(const wchar_t* pstr, uint64_t len)
{
    if (pTextField != 0)
    {
        Scaleform_GFx_TextField_CommitCompositionString(pTextField, pstr, len);
        return;
    }
    Object2* movie = pMovie;
    if (movie != 0)
    {
        Object3* sub = &movie->m2978[movie->m2f54];
        Object4* hoist0 = sub->m0;
        if (hoist0 != 0)
        {
            if (hoist0->m8 != 0)
            {
                if (hoist0->m8->RefCount == 0)
                {
                    return;
                }
                Scaleform_GFx_TextField* value3 = hoist0->m8;
                hoist0->m8->RefCount = hoist0->m8->RefCount + 1;
                ++value3->RefCount;
                Scaleform_RefCountNTSImpl_Release(value3);
                if (value3->vf81() == 4)
                {
                    uint64_t endIdx = Scaleform_GFx_TextField_GetEndIndex(value3);
                    uint64_t beginIdx = Scaleform_GFx_TextField_GetBeginIndex(value3);
                    Scaleform_GFx_TextField_ReplaceTextA(value3, pstr, beginIdx, endIdx, len);
                }
                Scaleform_RefCountNTSImpl_Release(value3);
            }
            else
            {
                if (--hoist0->m0 == 0)
                {
                    Scaleform_Memory_pGlobalHeap->Free(hoist0);
                }
                sub->m0 = 0;
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_IMEManagerBase_FinalizeComposition

// @f4 0x1422e31a0  Scaleform/kernel/sf_hash.h:1386
namespace ns_Scaleform_Hash_Find_Movie {
struct Scaleform_HashSetBase_Iterator;

struct Scaleform_HashSetBase_Iterator
{
    void* pHash; // +0x0
    void* Index; // +0x8
};

void* Scaleform_HashSetBase_findIndexAlt_Movie(void*, void*, void*);

void* Scaleform_Hash_Find_Movie(void* apArg1, Scaleform_HashSetBase_Iterator* apArg2, void* key)
{
    void* result = Scaleform_HashSetBase_findIndexAlt_Movie(apArg1, key, key);
    if ((__int64)result >= 0)
    {
        apArg2->Index = result;
        apArg2->pHash = apArg1;
        return apArg2;
    }
    apArg2->pHash = 0;
    apArg2->Index = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_Hash_Find_Movie

// @f4 0x1422e31f0  Scaleform/kernel/sf_hash.h:1250
namespace ns_Scaleform_HashsetCachedNodeEntry_Free_Movie {
struct Scaleform_HashsetCachedNodeEntry;

struct Scaleform_HashsetCachedNodeEntry
{
    __int64 NextInChain; // +0x0
    uint8_t pad8[0x10];
    void* Value_Second; // +0x18
};

void Scaleform_RefCountImpl_Release(void*);

void Scaleform_HashsetCachedNodeEntry_Free_Movie(Scaleform_HashsetCachedNodeEntry* apArg1)
{
    if (apArg1->Value_Second != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->Value_Second);
    }
    apArg1->NextInChain = -2;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_Free_Movie

// @f4 0x1422e3220  Scaleform/gfx/ime/GFx_IMEManager.cpp:259
// Stand-in for the object whose layout is not yet in the shared headers:
// the only known member is a pointer at offset 0x20.
class Object20
{
public:
    char unk00;
    char unk01;
    char unk02;
    char unk03;
    char unk04;
    char unk05;
    char unk06;
    char unk07;
    char unk08;
    char unk09;
    char unk0A;
    char unk0B;
    char unk0C;
    char unk0D;
    char unk0E;
    char unk0F;
    char unk10;
    char unk11;
    char unk12;
    char unk13;
    char unk14;
    char unk15;
    char unk16;
    char unk17;
    char unk18;
    char unk19;
    char unk1A;
    char unk1B;
    char unk1C;
    char unk1D;
    char unk1E;
    char unk1F;
    void * unk20;

    void * Scaleform_GFx_IMEManagerBase_GetActiveMovie();
};

// Scaleform_GFx_IMEManagerBase_GetActiveMovie: returns the pointer stored at offset 0x20 of the object.
void * Object20::Scaleform_GFx_IMEManagerBase_GetActiveMovie()
{
    return this->unk20;
}

// @f4 0x1422e3230  Scaleform/kernel/sf_hash.h:1240
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_HashsetCachedNodeEntry_GetCachedHash_Movie(unsigned __int64 maskValue);

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_HashsetCachedNodeEntry_GetCachedHash_Movie(unsigned __int64 maskValue)
{
    return form;
}

// @f4 0x1422e3240  Scaleform/gfx/ime/GFx_IMEManager.cpp:322
extern void Scaleform_String_operator_assign_SF_String(uint64_t, uint64_t);
extern uint64_t Scaleform_String_GetLength(uint64_t);

bool Scaleform_GFx_IMEManagerBase_GetCandidateListErrorMsg(int64_t self,int64_t pdest)
{
  int64_t length;

  if (pdest != 0) {
    Scaleform_String_operator_assign_SF_String((uint64_t)(pdest), (uint64_t)(*(int64_t *)(self + 0x18) + 0x18));
  }
  length = Scaleform_String_GetLength((uint64_t)(*(int64_t *)(self + 0x18) + 0x18));
  return length != 0;
}

// @f4 0x1422e3280  Scaleform/gfx/ime/GFx_IMEManager.cpp:310
namespace ns_Scaleform_GFx_IMEManagerBase_GetCandidateListStyle {
struct IMEManagerBase
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
    bool GetCandidateListStyle(Scaleform::GFx::IMECandidateListStyle* pst);
};

void Scaleform_GFx_MovieImpl_GetIMECandidateListStyle(void* object, Scaleform::GFx::IMECandidateListStyle*);

bool IMEManagerBase::GetCandidateListStyle(Scaleform::GFx::IMECandidateListStyle* pst)
{
    void* object = unk20;
    if (object != 0)
    {
        Scaleform_GFx_MovieImpl_GetIMECandidateListStyle(object, pst);
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_GFx_IMEManagerBase_GetCandidateListStyle

// @f4 0x1422e32a0  Scaleform/gfx/ime/GFx_IMEManager.cpp:24
namespace ns_Scaleform_GFx_IMEManagerBase_GetCompositionString {
struct IMEManagerBase;
struct Object2;
struct Object3;
struct Object4;
struct Scaleform_GFx_TextField;
struct MemoryHeap;

struct IMEManagerBase
{
    uint8_t pad0[0x20];
    Object2* pMovie; // +0x20
};

struct Object2
{
    uint8_t pad0[0x2f54];
    unsigned char m2f54; // +0x2f54
};

struct Object3
{
    uint8_t pad0[0x2978];
    Object4* m2978; // +0x2978
};

struct Object4
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    Scaleform_GFx_TextField* m8; // +0x8
};

struct Scaleform_GFx_TextField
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
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual int vf81();
    int RefCount; // +0x8
};

struct MemoryHeap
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
    virtual void* Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void* Scaleform_RefCountNTSImpl_Release(void*);
void* Scaleform_GFx_TextField_GetCompositionString(void*);

void* Scaleform_GFx_IMEManagerBase_GetCompositionString(IMEManagerBase* apArg1)
{
    if (apArg1->pMovie != 0)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->pMovie + ((((unsigned __int64)(unsigned int)apArg1->pMovie->m2f54) * 3) << 5));
        if (sub->m2978 != 0)
        {
            if (sub->m2978->m8 != 0)
            {
                if (sub->m2978->m8->RefCount == 0)
                {
                    return 0;
                }
                Scaleform_GFx_TextField* value3 = sub->m2978->m8;
                sub->m2978->m8->RefCount = sub->m2978->m8->RefCount + 1;
                ++value3->RefCount;
                Scaleform_RefCountNTSImpl_Release(value3);
                int result2 = value3->vf81();
                if (result2 == 4)
                {
                    ++value3->RefCount;
                    void* result3 = Scaleform_GFx_TextField_GetCompositionString(value3);
                    Scaleform_RefCountNTSImpl_Release(value3);
                    Scaleform_RefCountNTSImpl_Release(value3);
                    return result3;
                }
                Scaleform_RefCountNTSImpl_Release(value3);
                return 0;
            }
            void* value11 = sub->m2978;
            if (--sub->m2978->m0 == 0)
            {
                Scaleform_Memory_pGlobalHeap->Free(value11);
            }
            sub->m2978 = 0;
        }
    }
    return 0;
}
}   // namespace ns_Scaleform_GFx_IMEManagerBase_GetCompositionString

// @f4 0x1422e3380  Scaleform/gfx/ime/GFx_IMEManager.h:274
const char* Scaleform_GFx_IMEManagerBase_GetConversionMode()
{
    return "UNKNOWN";
}

// @f4 0x1422e3390  Scaleform/gfx/ime/GFx_IMEManager.h:280
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_GFx_IMEManagerBase_GetEnabled()
{
    return false;
}

// @f4 0x1422e33a0  Scaleform/kernel/sf_hash.h:1160
int64_t Scaleform_HashNode_GetHash_Movie(int64_t self)
{
  int64_t value1;
  int64_t value2;
  int64_t value3;

  value2 = 0x1505;
  value3 = 8;
  do {
    value1 = value3 + -1;
    value3 = value3 + -1;
    value2 = value2 * 0x1003f + (uint64_t)*(uint8_t *)(value1 + self);
  } while (value3 != 0);
  return value2;
}

// @f4 0x1422e33d0  Scaleform/kernel/sf_hash.h:1141
namespace ns_Scaleform_HashNode_NodeRef_GetHash_Movie {
namespace Scaleform
{
    template <class T> class FixedSizeHash;
    template <class T> class Ptr;

    namespace GFx
    {
        class Movie;
        class ASIMEManager;
    }

    // Hash table node holding a key, its value and the hash policy. The reference
    // wrapper exposes the hash of the referenced key.
    template <class Key, class Value, class Hash>
    class HashNode
    {
    public:
        class NodeRef
        {
        public:
            Key pFirst;

            unsigned __int64 GetHash() const;
        };
    };

    template <class Key, class Value, class Hash>
    unsigned __int64 HashNode<Key, Value, Hash>::NodeRef::GetHash() const
    {
        size_t n = 8;
        unsigned __int64 h = 0x1505;
        do
        {
            --n;
            h = h * 0x1003f + reinterpret_cast<const unsigned char*>(pFirst)[n];
        } while (n != 0);
        return h;
    }

    // src: PC_PDB_2019 0x1422e33d0
    template unsigned __int64 HashNode<GFx::Movie*, Ptr<GFx::ASIMEManager>, FixedSizeHash<GFx::Movie*> >::NodeRef::GetHash() const;
}
}   // namespace ns_Scaleform_HashNode_NodeRef_GetHash_Movie

// @f4 0x1422e3400  Scaleform/gfx/ime/GFx_IMEManager.h:283
void Scaleform_String_ctor_char_SF_String_2(void*, const char*);

void* Scaleform_GFx_IMEManagerBase_GetInputLanguage(void* apArg1, void* apArg2)
{
    Scaleform_String_ctor_char_SF_String_2(apArg2, "UNKNOWN");
    return apArg2;
}

// @f4 0x1422e35c0  Scaleform/gfx/ime/GFx_IMEManager.h:453
void Scaleform_String_ctor_char_SF_String_2(void*, const char*);

void* Scaleform_GFx_IMEManagerBase_GetWindowsVersion(void* apArg1, void* apArg2)
{
    Scaleform_String_ctor_char_SF_String_2(apArg2, "Unknown");
    return apArg2;
}

// @f4 0x1422e35f0  Scaleform/gfx/ime/GFx_IMEManager.cpp:284
namespace ns_Scaleform_GFx_IMEManagerBase_HandleIMEEvent {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_IMEManagerBase_HandleIMEEvent();
};

int BGSActionData::Scaleform_GFx_IMEManagerBase_HandleIMEEvent() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_IMEManagerBase_HandleIMEEvent

// @f4 0x1422e3600  Scaleform/gfx/ime/GFx_IMEManager.cpp:171
namespace ns_Scaleform_GFx_IMEManagerBase_HighlightText {
// src: PC_PDB_2019 0x1422e3600
namespace Scaleform { namespace GFx {

namespace Text { class IMEStyle { public: enum Category { V0, V1, V2, V3, V4 }; }; }

class TextField
{
public:
    void HighlightCompositionStringText(unsigned __int64 pos, unsigned __int64 len, Text::IMEStyle::Category hcategory);
};

class IMEManagerBase
{
public:
    enum TextHighlightStyle { V0, V1, V2, V3, V4 };
    void HighlightText(unsigned __int64 pos, unsigned __int64 len, TextHighlightStyle style, bool clause);
    char pad[0x30];
    TextField* pTextField;
};

void IMEManagerBase::HighlightText(unsigned __int64 pos, unsigned __int64 len, TextHighlightStyle style, bool clause)
{
    if (pTextField)
    {
        Text::IMEStyle::Category cat;
        switch (style)
        {
        case V0: cat = Text::IMEStyle::V0; break;
        case V1: cat = Text::IMEStyle::V1; break;
        case V2: cat = Text::IMEStyle::V2; break;
        case V3: cat = Text::IMEStyle::V3; break;
        case V4: cat = Text::IMEStyle::V4; break;
        default: cat = Text::IMEStyle::V0; break;
        }
        pTextField->HighlightCompositionStringText(pos, len, cat);
    }
}

} }
}   // namespace ns_Scaleform_GFx_IMEManagerBase_HighlightText

// @f4 0x1422e3660  Scaleform/gfx/ime/GFx_IMEManager.h:190
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_IMEManagerBase_IMECommand() {
}

// @f4 0x1422e3670  Scaleform/gfx/ime/GFx_IMEManager.h:177
namespace ns_Scaleform_GFx_IMEManagerBase_Init {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
class Log;

namespace GFx {
class FileOpenerBase;

class IMEManagerBase
{
public:
    virtual void unknown000();
    virtual unsigned long Init(Log* plog, FileOpenerBase* fileOpener, const char* xmlFileName, bool bcheckIMEExists);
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
    virtual void unknown068();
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

    uint8_t unknown008[0x50];
    bool bCheckIMEExists;
    uint8_t unknown059[0x7];
    Log* pLog;
};

}
}

unsigned long Scaleform_GFx_IMEManagerBase_Init(Scaleform::GFx::IMEManagerBase* object, Scaleform::Log* plog, Scaleform::GFx::FileOpenerBase* fileOpener, const char* xmlFileName, bool bcheckIMEExists)
{
    object->bCheckIMEExists = bcheckIMEExists;
    return 1;
}
}   // namespace ns_Scaleform_GFx_IMEManagerBase_Init

// @f4 0x1422e3680  Scaleform/gfx/ime/GFx_IMEManager.h:429
namespace ns_Scaleform_GFx_IMEManagerBase_IsCandidateListLoaded {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct ASIMEManager
{
    virtual void unknown000();
    virtual void unknown008();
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
    virtual bool IsCandidateListLoaded();
};

struct IMEManagerBase
{
    uint8_t unknown000[0x18];
    ASIMEManager* pASIMEManager;
    bool IsCandidateListLoaded();
};

bool IMEManagerBase::IsCandidateListLoaded()
{
    ASIMEManager* candidateList = this->pASIMEManager;
    if (candidateList != nullptr)
        return candidateList->IsCandidateListLoaded();
    return false;
}
}   // namespace ns_Scaleform_GFx_IMEManagerBase_IsCandidateListLoaded

// @f4 0x1422e36a0  Scaleform/kernel/sf_hash.h:1238
namespace ns_Scaleform_HashsetCachedNodeEntry_IsEmpty_Movie {
struct Object;

struct Object
{
    void* NextInChain; // +0x0
};


bool Scaleform_HashsetCachedNodeEntry_IsEmpty_Movie(Object* apArg1)
{
    return ((unsigned __int64)apArg1->NextInChain == -2);
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_IsEmpty_Movie

// @f4 0x1422e36b0  Scaleform/kernel/sf_hash.h:505
struct Inner
{
    uint8_t unknown000[8];
    int64_t SizeMask;
};

struct Middle
{
    Inner* pTable;
};

struct Outer
{
    Middle* pHash;
    int64_t Index;
};

bool Scaleform_HashSetBase_ConstIterator_IsEnd_Movie(Outer* object)
{
    Middle* middle = object->pHash;
    return middle == nullptr ||
           middle->pTable == nullptr ||
           object->Index > middle->pTable->SizeMask;
}

// @f4 0x1422e36d0  Scaleform/kernel/sf_hash.h:1239
namespace ns_Scaleform_HashsetCachedNodeEntry_IsEndOfChain_Movie {
struct Object;

struct Object
{
    void* NextInChain; // +0x0
};


bool Scaleform_HashsetCachedNodeEntry_IsEndOfChain_Movie(Object* apArg1)
{
    return ((unsigned __int64)apArg1->NextInChain == -1);
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_IsEndOfChain_Movie

// @f4 0x1422e36e0  Scaleform/gfx/GFx_TextField.h:252
namespace Scaleform {
namespace GFx {
struct TextField {
    uint8_t unk00[0xfc];
    uint32_t Flags;
};
}
}

uint32_t Scaleform_GFx_TextField_IsIMEDisabledFlag(Scaleform::GFx::TextField* obj)
{
    return (obj->Flags >> 11) & 1;
}

// @f4 0x1422e36f0  Scaleform/gfx/GFx_TextField.h:648
namespace ns_Scaleform_GFx_TextField_IsIMEEnabled {
namespace Scaleform { namespace GFx {
class TextField {
public:
    bool IsIMEEnabled() const;
    bool IsReadOnly() const;
    bool IsIMEDisabledFlag() const { return ((Flags >> 11) & 1) != 0; }
    bool IsPassword() const { return ((Flags >> 2) & 1) != 0; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pWeakProxy;
    uint64_t unk18;
    uint64_t pASRoot;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t pRenNode;
    uint64_t pGeomData;
    uint64_t pPerspectiveData;
    uint64_t pIndXFormData;
    uint64_t unk68;
    uint64_t pNameHandle;
    uint64_t unk78;
    uint64_t pScrollRect;
    uint64_t unk88;
    uint64_t pPlayNext;
    uint64_t pPlayPrev;
    uint64_t unka0;
    uint64_t pPlayPrevOpt;
    uint64_t pDefImpl;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t pDisplayCallback;
    uint64_t DisplayCallbackUserPtr;
    uint64_t pDef;
    uint64_t pDocument;
    uint64_t pBinding;
    uint64_t pFilters;
    uint32_t Alignment;
    uint32_t Flags;   // fc
};
}}

// src: PC_PDB_2019 0x1422e36f0
bool Scaleform::GFx::TextField::IsIMEEnabled() const {
    return !IsIMEDisabledFlag() && !IsReadOnly() && !IsPassword();
}
}   // namespace ns_Scaleform_GFx_TextField_IsIMEEnabled

// @f4 0x1422e3730  Scaleform/gfx/ime/GFx_IMEManager.cpp:254
namespace ns_Scaleform_GFx_IMEManagerBase_IsMovieActive {
struct IMEManagerBase;

struct IMEManagerBase
{
    uint8_t pad0[0x20];
    void* pMovie; // +0x20
};


bool Scaleform_GFx_IMEManagerBase_IsMovieActive(IMEManagerBase* apArg1, void* pmovie)
{
    return (apArg1->pMovie == pmovie);
}
}   // namespace ns_Scaleform_GFx_IMEManagerBase_IsMovieActive

// @f4 0x1422e3740  Scaleform/gfx/ime/GFx_IMEManager.h:422
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_IMEManagerBase_OnCandidateListLoaded() {
}

// @f4 0x1422e3750  Scaleform/gfx/ime/GFx_IMEManager.h:419
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_IMEManagerBase_OnCandidateListStyleChanged() {
}

// @f4 0x1422e3760  Scaleform/gfx/ime/GFx_IMEManager.cpp:290
namespace ns_Scaleform_GFx_IMEManagerBase_OnCandidateListStyleRequest {
struct IMEManagerBase {
    char pad00[0x20];
    void* pTarget;
};

void Scaleform_GFx_MovieImpl_GetIMECandidateListStyle(void* target);

void Scaleform_GFx_IMEManagerBase_OnCandidateListStyleRequest(IMEManagerBase* object)
{
    void* target = object->pTarget;
    if (target != 0)
        Scaleform_GFx_MovieImpl_GetIMECandidateListStyle(target);
}
}   // namespace ns_Scaleform_GFx_IMEManagerBase_OnCandidateListStyleRequest

// @f4 0x1422e3770  Scaleform/gfx/ime/GFx_IMEManager.h:441
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_IMEManagerBase_OnEnableIME() {
}

// @f4 0x1422e3780  Scaleform/gfx/ime/GFx_IMEManager.h:408
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_IMEManagerBase_OnFinalize() {
}

// @f4 0x1422e3790  Scaleform/gfx/ime/GFx_IMEManager.cpp:268
namespace ns_Scaleform_GFx_IMEManagerBase_OnMouseDown {
struct IMEManagerBase;

struct IMEManagerBase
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
    virtual unsigned char vf30(void*, void*, void*);
    uint8_t pad8[0x28];
    void* pTextField; // +0x30
    void OnMouseDown(void* apArg2, void* apArg3, void* apArg4);
};

void Scaleform_RefCountNTSImpl_Release(void*);

void IMEManagerBase::OnMouseDown(void* pmovie, void* buttonsState, void* pitemUnderMousePtr)
{
    if ((vf30(pmovie, buttonsState, pitemUnderMousePtr)) != 0)
    {
        if (pTextField != 0)
        {
            if (pitemUnderMousePtr == pTextField)
            {
                vf24();
                if (pTextField != 0)
                {
                    Scaleform_RefCountNTSImpl_Release(pTextField);
                }
                pTextField = 0;
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_IMEManagerBase_OnMouseDown

// @f4 0x1422e37f0  Scaleform/gfx/ime/GFx_IMEManager.cpp:279
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_IMEManagerBase_OnMouseUp() {
}

// @f4 0x1422e3800  Scaleform/gfx/ime/GFx_IMEManager.h:389
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_IMEManagerBase_OnShutdown() {
}

// @f4 0x1422e3810  Scaleform/gfx/ime/GFx_IMEManager.h:193
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_IMEManagerBase_ProcessIMEMessage() {
}

// @f4 0x1422e3820  Scaleform/gfx/ime/GFx_IMEManager.cpp:101
namespace ns_Scaleform_GFx_IMEManagerBase_ReleaseComposition {
struct IMEManagerBase {
    char pad00[0x30];
    void* pTextField;
    void ReleaseComposition();
};

void Scaleform_GFx_TextField_ReleaseCompositionString(void* target);

void IMEManagerBase::ReleaseComposition()
{
    void* target = pTextField;
    if (target != 0)
        Scaleform_GFx_TextField_ReleaseCompositionString(target);
}
}   // namespace ns_Scaleform_GFx_IMEManagerBase_ReleaseComposition

// @f4 0x1422e3830  Scaleform/kernel/sf_hash.h:1307
void Scaleform_HashSetBase_RemoveAlt_Movie();

void Scaleform_Hash_Remove_GFx(void)
{
    Scaleform_HashSetBase_RemoveAlt_Movie();
    return;
}

// @f4 0x1422e3840  Scaleform/gfx/ime/GFx_IMEManager.h:387
namespace ns_Scaleform_GFx_IMEManagerBase_Reset {
struct IMEManagerBase;

struct IMEManagerBase
{
    uint8_t pad0[0x20];
    void* pMovie; // +0x20
    uint8_t pad28[0x8];
    void* pTextField; // +0x30
    int Reset();
};

void Scaleform_RefCountNTSImpl_Release(void*);

int IMEManagerBase::Reset()
{
    if (pTextField != 0)
    {
        Scaleform_RefCountNTSImpl_Release(pTextField);
    }
    pTextField = 0;
    pMovie = 0;
    return 0;
}
}   // namespace ns_Scaleform_GFx_IMEManagerBase_Reset

// @f4 0x1422e38a0  Scaleform/gfx/ime/GFx_IMEManager.h:377
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_IMEManagerBase_SendLangBarMessage() {
}

// @f4 0x1422e38b0  Scaleform/gfx/ime/GFx_IMEManager.cpp:199
namespace ns_Scaleform_GFx_IMEManagerBase_SetActiveMovie {
namespace Scaleform
{
class Log;

// src: PC_PDB_2019, reference count implementation symbols
class RefCountImplCore
{
public:
    RefCountImplCore() : RefCount(1) {}
    virtual ~RefCountImplCore();

private:
    int RefCount;
};

class RefCountVImpl : public RefCountImplCore
{
public:
    void AddRef() throw();
    void Release() throw();
};

class RefCountNTSImpl : public RefCountImplCore
{
public:
    void Release() const;
};

// src: PC_PDB_2019, reference-counted pointer instantiations
template <class T>
class Ptr
{
public:
    T* pObject;

    ~Ptr() throw()
    {
        if (pObject)
            pObject->Release();
    }

    Ptr& operator=(const Ptr& other) throw()
    {
        if (other.pObject)
            other.pObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = other.pObject;
        return *this;
    }

    T* GetPtr() const { return pObject; }
    T* operator->() const { return pObject; }

};

// src: reasoned names for the tagged string descriptor and its character data
class String
{
public:
    const char* ToCStr() const
    {
        return reinterpret_cast<const DataDesc*>(Descriptor & ~uintptr_t(3))->Data;
    }

private:
    struct DataDesc
    {
        size_t Size;
        int RefCount;
        char Data[1];
    };

    uintptr_t Descriptor;
};

// src: reasoned reconstruction of the global heap's allocation interface
class MemoryHeap
{
public:
    virtual void HeapSlot00() = 0;
    virtual void HeapSlot01() = 0;
    virtual void HeapSlot02() = 0;
    virtual void HeapSlot03() = 0;
    virtual void HeapSlot04() = 0;
    virtual void HeapSlot05() = 0;
    virtual void HeapSlot06() = 0;
    virtual void HeapSlot07() = 0;
    virtual void HeapSlot08() = 0;
    virtual void HeapSlot09() = 0;
    virtual void* Alloc(size_t size, const void* info) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern const uintptr_t Scaleform_RefCountImplCore_vftable;
extern const uintptr_t Scaleform_GFx_ASIMEManager_IMEFuncHandler_vftable;

namespace GFx
{

class ASIMEManager;
class IMEManagerBase;
class Loader;
class Movie;
class TextField;

// src: PC_PDB_2019, CreateASIMEManager and ASMovieRootBase symbols
class ASSupport
{
public:
    virtual ~ASSupport();
    virtual void SupportSlot01() = 0;
    virtual Ptr<ASIMEManager> CreateASIMEManager() = 0;
};

class ASMovieRootBase : public RefCountVImpl
{
public:
    // src: reasoned names for the movie root's movie and script support
    Movie* pMovieImpl;
    ASSupport* pASSupport;
};

class StateBag
{
public:
    virtual ~StateBag();
};

// src: PC_PDB_2019, Movie and State layouts
class Movie : public RefCountVImpl, public StateBag
{
public:
    Ptr<ASMovieRootBase> pASMovieRoot;
};

class State : public RefCountVImpl
{
private:
    unsigned StateType;
};

class TextField : public RefCountNTSImpl
{
};

// src: reasoned placement of the virtual hooks and callback ownership slots
class ASIMEManager : public RefCountVImpl
{
public:
    struct IMEFuncHandler
    {
        const uintptr_t* VTable;
        mutable volatile int RefCount;
        IMEManagerBase* pimeManager;

        explicit IMEFuncHandler(IMEManagerBase* manager)
        {
            VTable = &Scaleform_RefCountImplCore_vftable;
            pimeManager = manager;
            RefCount = 1;
            VTable = &Scaleform_GFx_ASIMEManager_IMEFuncHandler_vftable;
        }

        static void* operator new(size_t size) throw()
        {
            return Scaleform_Memory_pGlobalHeap->Alloc(size, 0);
        }

        void Release() { reinterpret_cast<RefCountVImpl*>(this)->Release(); }
    };

    virtual void ScriptSlot01() = 0;
    virtual void ScriptSlot02() = 0;
    virtual void ScriptSlot03() = 0;
    virtual void ScriptSlot04() = 0;
    virtual void ScriptSlot05() = 0;
    virtual void ScriptSlot06() = 0;
    virtual void ScriptSlot07() = 0;
    virtual void ScriptSlot08() = 0;
    virtual void ScriptSlot09() = 0;
    virtual void ScriptSlot10() = 0;
    virtual void ScriptSlot11() = 0;
    virtual void ScriptSlot12() = 0;
    virtual void ScriptSlot13() = 0;
    virtual void ScriptSlot14() = 0;
    virtual void ScriptSlot15() = 0;
    virtual void ScriptSlot16() = 0;
    virtual void ScriptSlot17() = 0;
    virtual void ScriptSlot18() = 0;
    virtual void SetIMEMoviePath(const char* path) = 0;
    virtual void SetActiveMovie(Movie* movie) = 0;
    virtual void SetIMEManager(IMEManagerBase* manager) = 0;

private:
    uintptr_t ScriptState00;
    uintptr_t ScriptState01;
    uintptr_t ScriptState02;
    uintptr_t ScriptState03;
    uintptr_t ScriptState04;
    uintptr_t ScriptState05;
    uintptr_t ScriptState06;
    uintptr_t ScriptState07;
    uintptr_t ScriptState08;
    uintptr_t ScriptState09;
    uintptr_t ScriptState10;
    uintptr_t ScriptState11;
    uintptr_t ScriptState12;
    uintptr_t ScriptState13;
    uintptr_t ScriptState14;

public:
    Ptr<IMEFuncHandler> CandidateListFuncHandler;
    Ptr<IMEFuncHandler> LanguageBarFuncHandler;
};

// src: reasoned reconstruction of the movie-to-manager hash and its node reference
struct MovieManagerHash
{
    struct Entry
    {
        intptr_t NextInChain;
        size_t HashValue;
        Movie* Key;
        Ptr<ASIMEManager> Value;
    };

    struct Table
    {
        size_t EntryCount;
        intptr_t SizeMask;
        Entry Entries[1];
    };

    struct NodeRef
    {
        Movie* const& pFirst;
        const Ptr<ASIMEManager>& pSecond;
    };

    Table* pTable;
};

intptr_t Scaleform_HashSetBase_findIndexAlt_Movie(const MovieManagerHash* hash, Movie* const& key);
void Scaleform_HashSetBase_add_Movie(MovieManagerHash* hash, void* allocator, const MovieManagerHash::NodeRef& node, size_t hashValue);

// src: PC_PDB_2019 0x1422e38b0, with reasoned names for unresolved virtual hooks
class __declspec(novtable) IMEManagerBase : public State
{
public:
    virtual void IMESlot01() = 0;
    virtual void IMESlot02() = 0;
    virtual void IMESlot03() = 0;
    virtual void IMESlot04() = 0;
    virtual void ResetMovieState() = 0;
    virtual void IMESlot06() = 0;
    virtual void IMESlot07() = 0;
    virtual void IMESlot08() = 0;
    virtual void IMESlot09() = 0;
    virtual void IMESlot10() = 0;
    virtual void IMESlot11() = 0;
    virtual void IMESlot12() = 0;
    virtual void IMESlot13() = 0;
    virtual void IMESlot14() = 0;
    virtual void IMESlot15() = 0;
    virtual void IMESlot16() = 0;
    virtual void IMESlot17() = 0;
    virtual void IMESlot18() = 0;
    virtual void IMESlot19() = 0;
    virtual void IMESlot20() = 0;
    virtual void IMESlot21() = 0;
    virtual void IMESlot22() = 0;
    virtual void IMESlot23() = 0;
    virtual void OnFinalize() = 0;
    virtual void IMESlot25() = 0;
    virtual void IMESlot26() = 0;
    virtual void IMESlot27() = 0;
    virtual void IMESlot28() = 0;
    virtual void IMESlot29() = 0;
    virtual void IMESlot30() = 0;
    virtual void IMESlot31() = 0;
    virtual void OnSetActiveMovie(Movie* movie) = 0;
    virtual void SetActiveMovie(Movie* pmovie);

private:
    Ptr<ASIMEManager> pASIMEManager;
    Movie* pMovie;
    Loader* pLoader;
    Ptr<TextField> pTextField;
    int64_t CursorPosition;
    String CandidateSwfPath;
    bool IMEDisabled;
    MovieManagerHash MovieASIMEManagerHash;
    bool bCheckIMEExists;
    Log* pLog;
};

// src: PC_PDB_2019 0x1422e38b0
void IMEManagerBase::SetActiveMovie(Movie* pmovie)
{
    if (pmovie == pMovie)
        return;

    OnSetActiveMovie(pmovie);
    OnFinalize();
    if (pTextField.pObject)
        pTextField.pObject->Release();
    pTextField.pObject = 0;
    if (pmovie)
    {
        MovieManagerHash* managers = &MovieASIMEManagerHash;
        intptr_t index = Scaleform_HashSetBase_findIndexAlt_Movie(managers, pmovie);
        if (index >= 0 && managers && managers->pTable && index <= managers->pTable->SizeMask)
        {
            const MovieManagerHash::Entry& entry = managers->pTable->Entries[index];
            if (entry.Value.pObject)
                entry.Value.pObject->AddRef();
            if (pASIMEManager.pObject)
                pASIMEManager.pObject->Release();
            pASIMEManager.pObject = entry.Value.pObject;
        }
        else
        {
            ResetMovieState();
            ASSupport* support = pmovie->pASMovieRoot->pASSupport;
            if (support)
            {
                pASIMEManager = support->CreateASIMEManager();
                if (pASIMEManager.GetPtr())
                {
                    pASIMEManager->SetIMEManager(this);
                    pASIMEManager->SetIMEMoviePath(CandidateSwfPath.ToCStr());

                    ASIMEManager::IMEFuncHandler* candidateHandler = new ASIMEManager::IMEFuncHandler(this);
                    ASIMEManager::IMEFuncHandler*& candidateSlot = pASIMEManager->CandidateListFuncHandler.pObject;
                    if (candidateSlot)
                        candidateSlot->Release();
                    candidateSlot = candidateHandler;

                    ASIMEManager::IMEFuncHandler* languageHandler = new ASIMEManager::IMEFuncHandler(this);
                    ASIMEManager::IMEFuncHandler*& languageSlot = pASIMEManager->LanguageBarFuncHandler.pObject;
                    if (languageSlot)
                        languageSlot->Release();
                    languageSlot = languageHandler;

                    pASIMEManager->SetActiveMovie(pmovie);
                    MovieManagerHash::NodeRef node = {pmovie, pASIMEManager};
                    const unsigned char* bytes = reinterpret_cast<const unsigned char*>(&pmovie);
                    size_t hash = 5381;
                    size_t remaining = sizeof(pmovie);
                    do
                    {
                        hash = hash * 65599 + bytes[--remaining];
                    } while (remaining);
                    Scaleform_HashSetBase_add_Movie(managers, managers, node, hash);
                }
            }
        }
    }
    if (pTextField.pObject)
        pTextField.pObject->Release();
    pTextField.pObject = 0;
    pMovie = pmovie;
}

}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_IMEManagerBase_SetActiveMovie

// @f4 0x1422e3b60  Scaleform/gfx/ime/GFx_IMEManager.cpp:298
namespace ns_Scaleform_GFx_IMEManagerBase_SetCandidateListStyle {
// Scaleform GFx IME support. The shared headers do not declare these GFx classes yet, so the
// members and the virtual-function slots this function uses are declared here.

namespace Scaleform {
namespace GFx {

// The colours, font sizes and flags a movie applies to its IME candidate list.
class IMECandidateListStyle;

// The reference-counted pointer the engine keeps its managers in.
template <class T>
class Ptr
{
public:
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

private:
    T* pObject;                     // 0x00
};

// The movie side of the IME: the style is pushed into the movie's own IME state.
class MovieImpl
{
public:
    void SetIMECandidateListStyle(const IMECandidateListStyle& style);
};

// The platform side of the IME. Only the last virtual below is called by this function; the ones
// before it are declared for their slots, which the class's vtable fixes (the shared map names
// some of them, the rest are unnamed code).
class ASIMEManager
{
public:
    virtual ~ASIMEManager();                        // 0x00
    virtual void Scaleform_GFx_ASIMEManager_ShutDown();                   // 0x08
    virtual void Scaleform_GFx_ASIMEManager_ASRootMovieCreated();                   // 0x10
    virtual void Scaleform_GFx_ASIMEManager_IMECommand();                   // 0x18
    virtual void Scaleform_GFx_ASIMEManager_BroadcastIMEConversion();                   // 0x20
    virtual void Scaleform_GFx_ASIMEManager_BroadcastSwitchLanguage();                   // 0x28
    virtual void Scaleform_GFx_ASIMEManager_BroadcastSetSupportedLanguages();                   // 0x30
    virtual void Scaleform_GFx_ASIMEManager_BroadcastSetSupportedIMEs();                   // 0x38
    virtual void Scaleform_GFx_ASIMEManager_BroadcastSetCurrentInputLanguage();                   // 0x40
    virtual void Scaleform_GFx_ASIMEManager_BroadcastSetIMEName();                   // 0x48
    virtual void Scaleform_GFx_ASIMEManager_BroadcastSetConversionStatus();                   // 0x50
    virtual void Scaleform_GFx_ASIMEManager_BroadcastRemoveStatusWindow();                   // 0x58
    virtual void Scaleform_GFx_ASIMEManager_BroadcastDisplayStatusWindow();                   // 0x60
    virtual bool IsCandidateListLoaded();            // 0x68 false until a platform manager overrides it
};

// The base of every engine state; its only virtual is the destructor.
class State
{
public:
    virtual ~State();

private:
    uint8_t StateStorage[0x10];     // 0x08 engine bookkeeping, not touched here
};

// The movie-independent base of the IME manager: it owns the platform manager and the movie, and
// hands the candidate list style to both.
class IMEManagerBase : public State
{
public:
    bool SetCandidateListStyle(const IMECandidateListStyle& style);

    virtual ~IMEManagerBase();                      // 0x00
    virtual void Scaleform_GFx_IMEManagerBase_Init();                   // 0x08 Init
    virtual void Scaleform_GFx_IMEManagerBase_IMECommand();                   // 0x10 IMECommand
    virtual void Scaleform_GFx_IMEManagerBase_ProcessIMEMessage();                   // 0x18
    virtual void Scaleform_GFx_IMEManagerBase_HandleIMEEvent();                   // 0x20 HandleIMEEvent
    virtual void Scaleform_GFx_IMEManagerBase_ClearCandidateListPath();                   // 0x28 ClearCandidateListPath
    virtual void Scaleform_GFx_IMEManagerBase_SetConversionMode();                   // 0x30
    virtual void Scaleform_GFx_IMEManagerBase_GetConversionMode();                   // 0x38 GetConversionMode
    virtual void Scaleform_GFx_IMEManagerBase_SetEnabled();                   // 0x40
    virtual void Scaleform_GFx_IMEManagerBase_GetEnabled();                   // 0x48 GetEnabled
    virtual void Scaleform_GFx_IMEManagerBase_GetInputLanguage();                   // 0x50 GetInputLanguage
    virtual void Scaleform_GFx_IMEManagerBase_BroadcastIMEConversion();                   // 0x58 BroadcastIMEConversion
    virtual void Scaleform_GFx_IMEManagerBase_BroadcastSwitchLanguage();                   // 0x60
    virtual void Scaleform_GFx_IMEManagerBase_BroadcastSetSupportedLanguages();                   // 0x68
    virtual void Scaleform_GFx_IMEManagerBase_BroadcastSetSupportedIMEs();                   // 0x70
    virtual void Scaleform_GFx_IMEManagerBase_BroadcastSetCurrentInputLanguage();                   // 0x78
    virtual void Scaleform_GFx_IMEManagerBase_BroadcastSetIMEName();                   // 0x80
    virtual void Scaleform_GFx_IMEManagerBase_BroadcastSetConversionStatus();                   // 0x88
    virtual void Scaleform_GFx_IMEManagerBase_BroadcastRemoveStatusWindow();                   // 0x90
    virtual void Scaleform_GFx_IMEManagerBase_BroadcastDisplayStatusWindow();                   // 0x98
    virtual void Scaleform_GFx_IMEManagerBase_SendLangBarMessage();                   // 0xa0 SendLangBarMessage
    virtual void Scaleform_GFx_IMEManagerBase_SetCompositionString();                   // 0xa8 SetConversionMode
    virtual void Scaleform_GFx_IMEManagerBase_GetCompositionString();                   // 0xb0 GetCompositionString
    virtual void Scaleform_GFx_IMEManagerBase_OnShutdown();                   // 0xb8 OnShutdown
    virtual void Scaleform_GFx_IMEManagerBase_OnFinalize();                   // 0xc0
    virtual void OnCandidateListStyleRequest(const IMECandidateListStyle& style);   // 0xc8

private:
    Ptr<ASIMEManager> pASIMEManager;    // 0x18
    MovieImpl* pMovie;                  // 0x20
};

} // namespace GFx
} // namespace Scaleform

// Pushes the candidate list style to the movie and to the platform IME manager; false when there is
// no platform manager that can show a candidate list.
// src: PC_PDB_2019 0x1422e3b60
bool Scaleform::GFx::IMEManagerBase::SetCandidateListStyle(const Scaleform::GFx::IMECandidateListStyle& st)
{
    if (pMovie)
        pMovie->SetIMECandidateListStyle(st);

    if (pASIMEManager && pASIMEManager->IsCandidateListLoaded())
    {
        OnCandidateListStyleRequest(st);
        return true;
    }

    return false;
}
}   // namespace ns_Scaleform_GFx_IMEManagerBase_SetCandidateListStyle

// @f4 0x1422e3bc0  Scaleform/gfx/ime/GFx_IMEManager.cpp:118
namespace ns_Scaleform_GFx_IMEManagerBase_SetCompositionPosition {
// src: PC_PDB_2019 0x1422e3bc0

namespace Scaleform {
namespace GFx {

class TextField
{
public:
    __int64 GetCaretIndex() const;
    void SetCompositionStringPosition(unsigned __int64 pos);
};

class State
{
public:
    virtual ~State();

private:
    void* m_unk08;
    void* m_unk10;
};

class IMEManagerBase : public State
{
public:
    void SetCompositionPosition();

private:
    void* pASIMEManager; // 0x18
    void* pMovie;        // 0x20
    void* pLoader;       // 0x28
    TextField* pTextField; // 0x30
};

void IMEManagerBase::SetCompositionPosition()
{
    if (pTextField)
        pTextField->SetCompositionStringPosition(pTextField->GetCaretIndex());
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_IMEManagerBase_SetCompositionPosition

// @f4 0x1422e3bf0  Scaleform/gfx/ime/GFx_IMEManager.h:382
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_GFx_IMEManagerBase_SetCompositionString()
{
    return false;
}

// @f4 0x1422e3c00  Scaleform/gfx/ime/GFx_IMEManager.cpp:110
namespace ns_Scaleform_GFx_IMEManagerBase_SetCompositionText {
// src: PC_PDB_2019 0x1422e3c00

class TextField;

extern void Scaleform_GFx_TextField_SetCompositionStringText(void* pTextField, wchar_t const* pstr, unsigned __int64 len);

namespace Scaleform { namespace GFx {

class IMEManagerBase
{
public:
    char pad0[0x30];
    TextField* pTextField;

    void SetCompositionText(wchar_t const* pstr, unsigned __int64 len);
};

void IMEManagerBase::SetCompositionText(wchar_t const* pstr, unsigned __int64 len)
{
    if (pTextField)
        Scaleform_GFx_TextField_SetCompositionStringText(pTextField, pstr, len);
}

}}
}   // namespace ns_Scaleform_GFx_IMEManagerBase_SetCompositionText

// @f4 0x1422e3c10  Scaleform/gfx/ime/GFx_IMEManager.h:271
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_GFx_IMEManagerBase_SetConversionMode()
{
    return false;
}

// @f4 0x1422e3c20  Scaleform/gfx/ime/GFx_IMEManager.cpp:127
namespace ns_Scaleform_GFx_IMEManagerBase_SetCursorInComposition {
struct IMEManagerBase {
    char pad00[0x30];
    void* pTextField;
    void SetCursorInComposition();
};

void Scaleform_GFx_TextField_SetCursorInCompositionString(void* target);

void IMEManagerBase::SetCursorInComposition()
{
    void* target = pTextField;
    if (target != 0)
        Scaleform_GFx_TextField_SetCursorInCompositionString(target);
}
}   // namespace ns_Scaleform_GFx_IMEManagerBase_SetCursorInComposition

// @f4 0x1422e3c30  Scaleform/gfx/ime/GFx_IMEManager.h:277
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_GFx_IMEManagerBase_SetEnabled()
{
    return false;
}

// @f4 0x1422e3c40  Scaleform/gfx/gfx_asimemanager.h:145
namespace ns_Scaleform_GFx_ASIMEManager_SetTextFieldPtr {
struct ASIMEManager;

struct ASIMEManager
{
    uint8_t pad0[0x80];
    void* pTextField; // +0x80
    void SetTextFieldPtr(void* apArg2);
};


void ASIMEManager::SetTextFieldPtr(void* ptextfield)
{
    pTextField = ptextfield;
}
}   // namespace ns_Scaleform_GFx_ASIMEManager_SetTextFieldPtr

// @f4 0x1422e3c50  Scaleform/gfx/ime/GFx_IMEManager.cpp:135
namespace ns_Scaleform_GFx_IMEManagerBase_SetWideCursor {
struct IMEManagerBase {
    char pad00[0x30];
    void* pTextField;
    void SetWideCursor();
};

void Scaleform_GFx_TextField_SetWideCursor(void* target);

void IMEManagerBase::SetWideCursor()
{
    void* target = pTextField;
    if (target != 0)
        Scaleform_GFx_TextField_SetWideCursor(target);
}
}   // namespace ns_Scaleform_GFx_IMEManagerBase_SetWideCursor

// @f4 0x1422e3db0  Scaleform/kernel/sf_hash.h:829
namespace ns_Scaleform_HashSetBase_setRawCapacity_Movie {
// src: PC_PDB_2019 0x1422e3db0

extern "C" void Scaleform_RefCountImpl_Release(void* p);

namespace Scaleform {
namespace Alg {
uint8_t UpperBit(size_t val);
}

struct AllocInfo {
    uint32_t StatId;
    __forceinline AllocInfo(uint32_t id) : StatId(id) {}
};

class MemoryHeap {
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void vfn06();
    virtual void vfn07();
    virtual void vfn08();
    virtual void vfn09();
    virtual void* Alloc(size_t size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, size_t newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAutoHeapAlign(const void* pthis, size_t size, size_t align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* pthis, size_t size, const AllocInfo* info = 0);
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

template <class T, int SID>
struct AllocatorLH {
    __forceinline static void* Alloc(const void* pheapAddr, size_t size) {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    __forceinline static void Free(void* ptr) {
        Scaleform_Memory_pGlobalHeap->Free(ptr);
    }
};

template <class T, int SID>
struct AllocatorGH {
    __forceinline static void* Alloc(void*, size_t size) {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    __forceinline static void Free(void* ptr) {
        if (ptr) {
            Scaleform_Memory_pGlobalHeap->Free(ptr);
        }
    }
};

template <class T, int SID>
struct AllocatorDH {
    __forceinline static void* Alloc(void* pheapAddr, size_t size) {
        AllocInfo info(SID);
        return pheapAddr->Alloc(size, &info);
    }
    __forceinline static void Free(void* ptr) {
        Scaleform_Memory_pGlobalHeap->Free(ptr);
    }
};

template <class C>
class Ptr {
public:
    C* pObject;
    __forceinline ~Ptr() {
        if (pObject) {
            Scaleform_RefCountImpl_Release(pObject);
        }
    }
};

template <class T>
class FixedSizeHash {
public:
    __forceinline size_t operator()(const T& data) const {
        size_t size = sizeof(T);
        const uint8_t* p = reinterpret_cast<const uint8_t*>(&data);
        size_t hash = 5381;
        while (size > 0) {
            --size;
            hash = hash * 65599 + p[size];
        }
        return hash;
    }
};

template <class T>
class IdentityHash {
public:
    __forceinline size_t operator()(const T& data) const {
        return (size_t)data;
    }
};

template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;

    struct NodeHashF {
        __forceinline size_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class C, class HashF>
class HashsetCachedNodeEntry {
public:
    ptrdiff_t NextInChain;
    size_t HashValue;
    C Value;

    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline void Free() {
        Value.~C();
        NextInChain = -2;
    }
};

template <class C, class HashF>
class HashsetCachedEntry {
public:
    ptrdiff_t NextInChain;
    size_t HashValue;
    C Value;

    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline void Free() {
        Value.~C();
        NextInChain = -2;
    }
};

template <class C, class HashF>
class HashsetNodeEntry {
public:
    ptrdiff_t NextInChain;
    C Value;

    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline void Free() {
        Value.~C();
        NextInChain = -2;
    }
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    enum { HashMinSize = 8 };
    struct TableType {
        size_t EntryCount;
        size_t SizeMask;
    };

    TableType* pTable;

    __forceinline HashSetBase() : pTable(0) {}

    __forceinline Entry& E(size_t index) {
        return *(reinterpret_cast<Entry*>(pTable + 1) + index);
    }

    void Clear();

private:
    template <class CRef>
    void add(void* pheapAddr, const CRef& key, size_t hashValue);
    void setRawCapacity(void* pheapAddr, size_t newSize);
};
}

namespace Scaleform { namespace GFx {
class Movie;
class ASIMEManager;
}}

typedef Scaleform::HashNode<
    Scaleform::GFx::Movie*,
    Scaleform::Ptr<Scaleform::GFx::ASIMEManager>,
    Scaleform::FixedSizeHash<Scaleform::GFx::Movie*> > NodeT;
typedef NodeT::NodeHashF HashFT;
typedef Scaleform::AllocatorGH<Scaleform::GFx::Movie*, 2> AllocT;
typedef Scaleform::HashsetCachedNodeEntry<NodeT, HashFT> EntryT;
typedef Scaleform::HashSetBase<NodeT, HashFT, NodeT::NodeAltHashF, AllocT, EntryT> SelfSet;

template <>
void SelfSet::setRawCapacity(void* pheapAddr, size_t newSize) {

    if (newSize == 0) {
        Clear();
        return;
    }
    if (newSize < HashMinSize) {
        newSize = HashMinSize;
    } else {
        newSize = size_t(1) << (Scaleform::Alg::UpperBit(newSize - 1) + 1);
    }
    SelfSet newHash;
    newHash.pTable = static_cast<TableType*>(
        AllocT::Alloc(pheapAddr, sizeof(TableType) + sizeof(EntryT) * newSize));
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    for (size_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }
    if (pTable) {
        for (size_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            EntryT* e = &E(i);
            if (!e->IsEmpty()) {
                size_t hv = HashFT()(e->Value);
                newHash.add<NodeT>(pheapAddr, e->Value, hv);
                e->Free();
            }
        }
        AllocT::Free(pTable);
    }
    pTable = newHash.pTable;
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_Movie

// @f4 0x142b24200  Scaleform/kernel/sf_array.h:100
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Scaleform_Render_Matrix3x4_float_Identity;

// Sets the global matrix to identity.
void init_Scaleform_Render_Matrix3x4_float_Identity_GFx_IMEManager()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}
