// Functions of bsmenu/BSScaleformImageLoader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <new>
#include <intrin.h>
#include <stdint.h>

// @f4 0x1422e60b0
namespace ns_BSTScatterTableKernel_GetAt_BSScaleformImageLoader {
namespace Scaleform { namespace Render { class Texture; } }
class NiTexture;

void Scaleform_RefCountImpl_AddRef(Scaleform::Render::Texture* p);
void Scaleform_RefCountImpl_Release(Scaleform::Render::Texture* p);

namespace Scaleform
{
    template <class T>
    class Ptr
    {
    public:
        Ptr& operator=(const Ptr& other)
        {
            if (other.pObject)
                Scaleform_RefCountImpl_AddRef(other.pObject);
            if (pObject)
                Scaleform_RefCountImpl_Release(pObject);
            pObject = other.pObject;
            return *this;
        }

        T* pObject;
    };
}

namespace BSScaleformImageLoader
{
    class TextureEntry
    {
    public:
        Scaleform::Ptr<Scaleform::Render::Texture> spScaleformTexture;  // 0x00
        NiTexture* pGamebryoTexture;                                    // 0x08
        unsigned int uiUseCount;                                        // 0x10
    };
}

struct BSTScatterTableDefaultKVStorage {};

template <class K>
struct BSTScatterTableDefaultHashPolicy {};

template <class K, class V, class Storage>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* next;
};

template <class E>
struct BSTScatterTableHeapAllocator {};

template <class K, class V, class Storage, class Hash, class Alloc, unsigned int N>
struct BSTScatterTableTraits {};

template <class Traits>
class BSTScatterTableKernel;

template <class K, class V, class Storage, class Hash, class Alloc, unsigned int N>
class BSTScatterTableKernel<BSTScatterTableTraits<K, V, Storage, Hash, Alloc, N> >
{
public:
    template <class Value>
    bool GetAt(const BSTScatterTableEntry<K, V, Storage>* apTable, unsigned int auiHashValue, const K& aKey, Value& aValue) const;

    uint32_t pad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry<K, V, Storage>* pTerminator;
};

typedef BSTScatterTableEntry<unsigned int, BSScaleformImageLoader::TextureEntry, BSTScatterTableDefaultKVStorage> TextureEntrySlot;
typedef BSTScatterTableTraits<unsigned int, BSScaleformImageLoader::TextureEntry, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<TextureEntrySlot>, 8> TextureTraits;

// src: PC_PDB_2019 0x1422e60b0
template <>
template <>
bool BSTScatterTableKernel<TextureTraits>::GetAt<BSScaleformImageLoader::TextureEntry>(const TextureEntrySlot* apTable, unsigned int auiHashValue, const unsigned int& aKey, BSScaleformImageLoader::TextureEntry& aValue) const
{
    const TextureEntrySlot* found = 0;
    if (apTable)
    {
        const TextureEntrySlot* entry = &apTable[auiHashValue & (uiSize - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == aKey)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != pTerminator);
        }
    }
    bool result = found != 0;
    if (result)
        aValue = found->value;
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSScaleformImageLoader

// @f4 0x1422e6160
namespace ns_BSTScatterTableBase_KillTable_void_u_int_BSScaleformImageLoader_TextureEntry_bool {
struct Entry {
    unsigned int key;       // +0
    void* value;            // +8
    uint64_t reserved10;    // +0x10
    uint64_t reserved18;    // +0x18
    void* link;             // +0x20
};

struct Table {
    unsigned int reserved0; // +0
    unsigned int count;     // +4
    unsigned int field8;    // +8
    unsigned int fieldC;    // +0xc
    uint64_t reserved10;    // +0x10
    uint64_t reserved18;    // +0x18
    Entry* table;           // +0x20
};

extern char MemoryManager_Instance_cbuffer;
extern char MemoryManager_Instance_uiinitFence;

extern "C" void Scaleform_RefCountImpl_Release(void* obj);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* a, void* b, bool c);

// src: PC_PDB_2019 0x1422e6160
void BSTScatterTableBase_KillTable_void_u_int_BSScaleformImageLoader_TextureEntry_bool(Table* self, void (*functor)(unsigned int&, void*&), unsigned char freeMemory)
{
    Entry* p = self->table;
    unsigned int zero = 0;
    unsigned char doFree = freeMemory;
    if (p) {
        unsigned int n = self->count;
        if (n) {
            do {
                --n;
                if (p->link) {
                    functor(p->key, p->value);
                    void** pl = &p->link;
                    void** pv = &p->value;
                    *pl = 0;
                    if (*pv)
                        Scaleform_RefCountImpl_Release(*pv);
                }
                p = (Entry*)((char*)p + 0x28);
            } while (n);
        }
        if (doFree) {
            Entry* table = self->table;
            if (*(unsigned int*)&MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, table, false);
            self->count = zero;
            self->table = 0;
        }
    } else {
        self->count = zero;
    }
    unsigned int v = self->count;
    self->field8 = v;
    self->fieldC = v;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_u_int_BSScaleformImageLoader_TextureEntry_bool

// @f4 0x1422e6240
namespace ns_BSTScatterTableKernel_SetAt_BSScaleformImageLoader {
extern "C" {
void Scaleform_RefCountImpl_AddRef(void* obj);
void Scaleform_RefCountImpl_Release(void* obj);
}
struct TexEntry {
    void* obj;
    uint64_t b;
    uint32_t c;
    __forceinline void InitFrom(const TexEntry& o) {
        if (o.obj) { Scaleform_RefCountImpl_AddRef(o.obj); }
        obj = o.obj;
        b = o.b;
        c = o.c;
    }
    __forceinline void Assign(const TexEntry& o) {
        if (o.obj) { Scaleform_RefCountImpl_AddRef(o.obj); }
        if (obj) { Scaleform_RefCountImpl_Release(obj); }
        obj = o.obj;
        b = o.b;
        c = o.c;
    }
};
struct ScatterEntry;
struct ScatterTable;

extern "C" {
void BSTScatterTableKernel_ConstructEntry_BSScaleformImageLoader(ScatterEntry* dst, ScatterEntry* next, const uint32_t* key, const TexEntry* value);
}
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSScaleformImageLoader(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterEntry {
    uint32_t key;
    TexEntry value;
    ScatterEntry* next;

    __forceinline ScatterEntry(ScatterEntry* nextEntry, const uint32_t& newKey, const TexEntry& newValue) {
        key = newKey; value.InitFrom(newValue); next = nextEntry;
    }
};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const TexEntry* value);
};

// src: PC_PDB_2019 0x1422e6240
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const TexEntry* value) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value.Assign(*value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSScaleformImageLoader(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int_u_int(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_BSScaleformImageLoader(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_BSScaleformImageLoader(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSScaleformImageLoader

// @f4 0x1422e63e0
namespace ns_BSTScatterTableBase_SetAtImpl_BSScaleformImageLoader {
struct Context {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct Request {
    uint32_t unk00;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t value, uint32_t flags);
bool BSTScatterTableKernel_SetAt_BSScaleformImageLoader(Context* context, void* table, uint32_t hash, Request* request, void* extra1, void* extra2);
void BSTScatterTableBase_Rehash_BSScaleformImageLoader(Context* context);

void BSTScatterTableBase_SetAtImpl_BSScaleformImageLoader(Context* context, Request* request, void* extra1, void* extra2)
{
    uint32_t scratch;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&scratch, request->unk00, 0);
    uint32_t hash = scratch;

    while (!BSTScatterTableKernel_SetAt_BSScaleformImageLoader(context, context->unk20, hash, request, extra1, extra2))
        BSTScatterTableBase_Rehash_BSScaleformImageLoader(context);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSScaleformImageLoader

// @f4 0x1422e6510
namespace ns_BSTScatterTableDefaultKVStorage_ctor_u_int_BSScaleformImageLoader_TextureEntry {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    int m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    void* m10; // +0x10
    int m18; // +0x18
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
};

void Scaleform_RefCountImpl_AddRef(void*, Object*, Object3*);

void* BSTScatterTableDefaultKVStorage_ctor_u_int_BSScaleformImageLoader_TextureEntry(Object2* apArg1, Object* apArg2, Object3* apArg3)
{
    apArg1->m0 = apArg2->m0;
    if (apArg3->m0 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg3->m0, apArg2, apArg3);
    }
    apArg1->m8 = apArg3->m0;
    apArg1->m10 = apArg3->m8;
    apArg1->m18 = apArg3->m10;
    return apArg1;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_u_int_BSScaleformImageLoader_TextureEntry

// @f4 0x1422e6560
namespace ns_BSTScatterTableEntry_ctor_BSScaleformImageLoader {
// src: PC_PDB_2019 0x1422e6560
// BSTScatterTableEntry<unsigned int, BSScaleformImageLoader::TextureEntry,
//                      BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry
// The instantiation is a COMDAT, so it is emitted through an explicit instantiation of the
// template with the shared arguments. TextureEntry's own copy constructor is bound to its own
// address in the shared symbols, so the stand-in that gets inlined here carries a local name and
// is written inline.

namespace Scaleform
{
	namespace Render
	{
		class Texture;
	}
}

// The shared symbols do not bind Scaleform::RefCountVImpl::AddRef, so it is called through its
// placeholder, as the shared header convention allows.
extern "C" void Scaleform_RefCountImpl_AddRef(void* pTexture);

class TextureEntry
{
public:
	TextureEntry(const TextureEntry& aCopy)
	{
		if (aCopy.spScaleformTexture) {
			Scaleform_RefCountImpl_AddRef(aCopy.spScaleformTexture);
		}
		spScaleformTexture = aCopy.spScaleformTexture;
		pGamebryoTexture = aCopy.pGamebryoTexture;
		uiUseCount = aCopy.uiUseCount;
	}

	Scaleform::Render::Texture* spScaleformTexture;
	void*                       pGamebryoTexture;
	unsigned int                uiUseCount;
};

struct BSTScatterTableDefaultKVStorage
{
	unsigned int key;
	TextureEntry value;
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
	Key   key;
	Value value;

	BSTScatterTableEntry* pNext;

	BSTScatterTableEntry(BSTScatterTableEntry* apNext, const Key& aKey, const Value& aValue);
};

template <class Key, class Value, class Storage>
BSTScatterTableEntry<Key, Value, Storage>::BSTScatterTableEntry(BSTScatterTableEntry* apNext, const Key& aKey, const Value& aValue)
	: key(aKey), value(aValue), pNext(apNext)
{
}

template BSTScatterTableEntry<unsigned int, TextureEntry, BSTScatterTableDefaultKVStorage>::
	BSTScatterTableEntry(BSTScatterTableEntry<unsigned int, TextureEntry, BSTScatterTableDefaultKVStorage>*,
	                     const unsigned int&, const TextureEntry&);
}   // namespace ns_BSTScatterTableEntry_ctor_BSScaleformImageLoader

// @f4 0x1422e65f0
namespace ns_Scaleform_Ptr_Scaleform_Render_Texture_ctor {
extern void Scaleform_RefCountImpl_AddRef(void* obj);

namespace Scaleform {
namespace Render {

class Texture {
};

}  // namespace Render

template <typename T>
class Ptr {
public:
    T* pObject;

    Ptr(const Ptr<T>& src);
};

// src: PC_PDB_2019 0x1422e65f0
template <typename T>
Ptr<T>::Ptr(const Ptr<T>& src) {
    if (src.pObject) {
        Scaleform_RefCountImpl_AddRef(src.pObject);
    }
    pObject = src.pObject;
}

template Ptr<Render::Texture>::Ptr(const Ptr<Render::Texture>& src);

}  // namespace Scaleform
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Texture_ctor

// @f4 0x1422e6640
namespace ns_BSScaleformImageLoader_TextureEntry_ctor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
};

void Scaleform_RefCountImpl_AddRef(void*, Object*);

void* BSScaleformImageLoader_TextureEntry_ctor(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2->m0, apArg2);
    }
    apArg1->m0 = apArg2->m0;
    apArg1->m8 = apArg2->m8;
    apArg1->m10 = apArg2->m10;
    return apArg1;
}
}   // namespace ns_BSScaleformImageLoader_TextureEntry_ctor

// @f4 0x1422e66c0
namespace ns_BSTScatterTableBase_dtor_BSScaleformImageLoader {
extern char MemoryManager_Instance_cbuffer[];      // cbuffer
extern uint32_t MemoryManager_Instance_uiinitFence;    // uiinitFence

class MemoryManager {
public:
    void Deallocate(void*, bool) throw();
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }
protected:
    static void UpdateInitState(char*, uint32_t*) throw();
};

void Scaleform_RefCountImpl_Release(void* p) throw();

namespace BSScaleformImageLoader
{
    class TextureEntry
    {
    public:
        ~TextureEntry() throw()
        {
            if (pImage)
                Scaleform_RefCountImpl_Release(pImage);
        }
        void* pImage;
        char pad08[0x10];
    };
}

struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class S> struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* next;
};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class S, class H, class A, int N> struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, S> entry_type;
};

template <class Traits> class BSTScatterTableKernel
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;
    static void NoOpFunctor(const key_type&, const mapped_type&);
    uint32_t pad00;
    uint32_t uiCapacity;     // 0x04
    uint32_t uiFreeCount;    // 0x08
    uint32_t uiLastFree;     // 0x0c
    entry_type* pSentinel;   // 0x10
    char pad18[8];
};

template <class Traits> class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
    typedef typename Traits::entry_type entry_type;
    entry_type* pTable;      // 0x20
protected:
    ~BSTScatterTableBase();
};

typedef BSTScatterTableTraits<unsigned int, BSScaleformImageLoader::TextureEntry, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSScaleformImageLoader::TextureEntry, BSTScatterTableDefaultKVStorage> >, 8> TextureEntryTraits;

// src: PC_PDB_2019 0x1422e66c0
template <>
BSTScatterTableBase<TextureEntryTraits>::~BSTScatterTableBase()
{
    entry_type* e = pTable;
    if (e)
    {
        uint32_t n = this->uiCapacity;
        while (n)
        {
            --n;
            if (e->next)
            {
                BSTScatterTableKernel<TextureEntryTraits>::NoOpFunctor(e->key, e->value);
                e->next = 0;
                e->value.~TextureEntry();
            }
            ++e;
        }
        entry_type* table = pTable;
        MemoryManager::GetSingleton().Deallocate(table, false);
        this->uiCapacity = 0;
        this->uiFreeCount = 0;
        pTable = 0;
        this->uiLastFree = 0;
    }
    else
    {
        this->uiCapacity = 0;
        this->uiFreeCount = 0;
        this->uiLastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSScaleformImageLoader

// @f4 0x1422e67f0
namespace ns_Scaleform_Ptr_Scaleform_Render_Texture_operator_assign_Scaleform_Ptr_Scaleform_Render_Texture {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, Object*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_Render_Texture_operator_assign_Scaleform_Ptr_Scaleform_Render_Texture(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2->m0, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = apArg2->m0;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Texture_operator_assign_Scaleform_Ptr_Scaleform_Render_Texture

// @f4 0x1422e6830
namespace ns_Scaleform_Ptr_Scaleform_Render_Texture_operator_assign_Scaleform_Render_Texture {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_Render_Texture_operator_assign_Scaleform_Render_Texture(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Texture_operator_assign_Scaleform_Render_Texture

// @f4 0x1422e6880
namespace ns_BSScaleformImageLoader_TextureEntry_operator_assign {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
};

void Scaleform_RefCountImpl_AddRef(void*, Object*);
void Scaleform_RefCountImpl_Release(void*);

void* BSScaleformImageLoader_TextureEntry_operator_assign(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2->m0, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = apArg2->m0;
    apArg1->m8 = apArg2->m8;
    apArg1->m10 = apArg2->m10;
    return apArg1;
}
}   // namespace ns_BSScaleformImageLoader_TextureEntry_operator_assign

// @f4 0x1422e68e0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSScaleformImageLoader {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x10];
    void* m20; // +0x20
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void Scaleform_RefCountImpl_Release(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSScaleformImageLoader(Object* apArg1, int apArg2)
{
    apArg1->m20 = 0;
    if (apArg1->m8 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m8, apArg2);
    }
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSScaleformImageLoader

// @f4 0x1422e6950
namespace ns_BSScaleformImageLoader_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    uint8_t pad20[0x8];
    unsigned char m28; // +0x28
};

struct Object2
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
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_State_vftable[];
extern unsigned char BSScaleformImageLoader_vftable[];
void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_RefCountImpl_Release(void*);
void BSTScatterTableBase_dtor_BSScaleformImageLoader(void*, int);

void* BSScaleformImageLoader_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = BSScaleformImageLoader_vftable;
    BSTScatterTableBase_dtor_BSScaleformImageLoader(&apArg1->m28, apArg2);
    if (apArg1->m18 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m18);
    }
    apArg1->m0 = Scaleform_GFx_State_vftable;
    Scaleform_RefCountImplCore_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_BSScaleformImageLoader_scalar_deleting_dtor

// @f4 0x1422e69c0
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSScaleformImageLoader {
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_Allocate(uint64_t, uint64_t, uint64_t, uint64_t);
extern void MemoryManager_UpdateInitState(uint64_t, uint64_t);

void BSTScatterTableHeapAllocator_Allocate_BSScaleformImageLoader(uint64_t argument1,uint32_t argument2)
{
  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(&MemoryManager_Instance_uiinitFence));
  }
  MemoryManager_Allocate((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)((uint64_t)argument2 * 0x28), (uint64_t)(0), (uint64_t)(0));
  return;
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSScaleformImageLoader

// @f4 0x1422e6a10
namespace ns_BSTScatterTableKernel_ConstructEntry_BSScaleformImageLoader {
struct RefCounted;

struct TextureEntry
{
    RefCounted* pTexture;
    void* pData;
    volatile uint32_t uiFlags;
};

struct Entry
{
    uint32_t Key;
    TextureEntry Value;
    Entry* volatile pNext;
};

void Scaleform_RefCountImpl_AddRef(RefCounted*);

void BSTScatterTableKernel_ConstructEntry_BSScaleformImageLoader(Entry* apEntry, Entry* apNext, const uint32_t& aKey, const TextureEntry& aValue)
{
    if (apEntry == 0)
        return;
    apEntry->Key = aKey;
    if (aValue.pTexture != 0)
        Scaleform_RefCountImpl_AddRef(aValue.pTexture);
    apEntry->Value.pTexture = aValue.pTexture;
    apEntry->Value.pData = aValue.pData;
    apEntry->Value.uiFlags = aValue.uiFlags;
    apEntry->pNext = apNext;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BSScaleformImageLoader

// @f4 0x1422e6a70
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSScaleformImageLoader {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTScatterTableHeapAllocator_Deallocate_BSScaleformImageLoader(void* apArg1, void* apArg2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg2, 0);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSScaleformImageLoader

// @f4 0x1422e6ad0
namespace ns_BSTHashMapBase_GetAt_u_int_BSScaleformImageLoader_TextureEntry {
// bool BSTHashMapBase<BSTHashMapTraits<unsigned int, BSScaleformImageLoader::TextureEntry, BSTDefaultScatterTable<...> > >::GetAt(
//     unsigned int const& aKey, BSScaleformImageLoader::TextureEntry& aValue) const
// src: PC_PDB_2019 0x1422e6ad0
namespace BSCRC32 { void GenerateCRC(unsigned int& result, unsigned int data, unsigned int seed); }

namespace BSScaleformImageLoader { struct TextureEntry; }

// BSTScatterTableKernel<...>
struct Kernel
{
    char pad[0x20];
    void* pTable;
    bool BSTScatterTableKernel_GetAt_BSScaleformImageLoader(void* table, unsigned int hash, const unsigned int& key, BSScaleformImageLoader::TextureEntry& value) const; // GetAt<TextureEntry>
};

struct HashMap
{
    void* vtable;
    Kernel kernel;
    bool BSTHashMapBase_GetAt_u_int_BSScaleformImageLoader_TextureEntry(const unsigned int& aKey, BSScaleformImageLoader::TextureEntry& aValue) const;
};

bool HashMap::BSTHashMapBase_GetAt_u_int_BSScaleformImageLoader_TextureEntry(const unsigned int& aKey, BSScaleformImageLoader::TextureEntry& aValue) const
{
    const Kernel& k = kernel;
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, aKey, 0);
    return k.BSTScatterTableKernel_GetAt_BSScaleformImageLoader(k.pTable, hash, aKey, aValue);
}
}   // namespace ns_BSTHashMapBase_GetAt_u_int_BSScaleformImageLoader_TextureEntry

// @f4 0x1422e6b30
namespace ns_BSTScatterTableKernel_GetAt_BSScaleformImageLoader_2 {
class BSScaleformImageLoader
{
public:
	struct TextureEntry { uint8_t raw[0x18]; };
};

struct BSTScatterTableDefaultKVStorage;

template <class K, class V, class S>
struct BSTScatterTableEntry
{
	K key;
	V value;
	BSTScatterTableEntry* next;
};

template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class E> struct BSTScatterTableHeapAllocator {};

template <class K, class V, class S, class H, class A, int N>
struct BSTScatterTableTraits
{
	typedef K KeyType;
	typedef BSTScatterTableEntry<K, V, S> EntryType;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
	typedef typename Traits::KeyType K;
	typedef typename Traits::EntryType Entry;

	const Entry* GetAt(const Entry* apTable, unsigned int aHashValue, const K& aKey) const;

	uint32_t pad00;
	uint32_t uiCapacity;    // 04
	uint32_t uiFree;        // 08
	uint32_t uiLastFree;    // 0C
	Entry* pSentinel;       // 10
};

typedef BSTScatterTableTraits<unsigned int, BSScaleformImageLoader::TextureEntry, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSScaleformImageLoader::TextureEntry, BSTScatterTableDefaultKVStorage> >, 8> TexTraits;

// src: PC_PDB_2019 0x1422e6b30
template <>
const BSTScatterTableKernel<TexTraits>::Entry* BSTScatterTableKernel<TexTraits>::GetAt(const Entry* apTable, unsigned int aHashValue, const unsigned int& aKey) const
{
	const Entry* pResult = 0;
	if (apTable) {
		const Entry* pEntry = apTable + ((uiCapacity - 1) & aHashValue);
		if (pEntry && pEntry->next) {
			do {
				if (pEntry->key == aKey) {
					pResult = pEntry;
					break;
				}
				pEntry = pEntry->next;
			} while (pEntry && pEntry != pSentinel);
		}
	}
	return pResult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSScaleformImageLoader_2

// @f4 0x1422e6b90
namespace ns_BSTScatterTableBase_GetAtImpl_u_int_BSScaleformImageLoader_TextureEntry {
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint64_t, uint64_t, uint64_t);
extern void BSTScatterTableKernel_GetAt_BSScaleformImageLoader(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void BSTScatterTableBase_GetAtImpl_u_int_BSScaleformImageLoader_TextureEntry(int64_t argument1,uint32_t *argument2,uint64_t argument3)
{
  uint32_t buffer8 [2];

  BSCRC32_GenerateCRC_u_int_u_int_u_int((uint64_t)(buffer8), (uint64_t)(*argument2), (uint64_t)(0));
  BSTScatterTableKernel_GetAt_BSScaleformImageLoader((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument1 + 0x20)), (uint64_t)(buffer8[0]), (uint64_t)(argument2), (uint64_t)(argument3));
  return;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_u_int_BSScaleformImageLoader_TextureEntry

// @f4 0x1422e6be0
namespace ns_Scaleform_GFx_ImageCreator_GetBindKey {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_ImageCreator_GetBindKey();
};

int BGSActionData::Scaleform_GFx_ImageCreator_GetBindKey() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_ImageCreator_GetBindKey

// @f4 0x1422e6bf0
namespace ns_BSTScatterTableKernel_GetNewEntry_BSScaleformImageLoader {
class ScatterTable
{
public:
    struct Entry
    {
        unsigned char unknown000[0x20];
        Entry* next;
    };

    Entry* BSTScatterTableKernel_GetNewEntry_BSScaleformImageLoader(Entry* entries);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
};

ScatterTable::Entry* ScatterTable::BSTScatterTableKernel_GetNewEntry_BSScaleformImageLoader(Entry* entries)
{
    Entry* entry = 0;
    if (freeCount != 0)
    {
        uint32_t mask = capacity - 1;
        do
        {
            freeIndex = (freeIndex - 1) & mask;
            Entry* candidate = &entries[freeIndex];
            if (candidate->next == 0)
                entry = candidate;
        } while (entry == 0);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSScaleformImageLoader

// @f4 0x1422e6cd0
namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int_BSScaleformImageLoader_TextureEntry {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_u_int_BSScaleformImageLoader_TextureEntry()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int_BSScaleformImageLoader_TextureEntry

// @f4 0x1422e6ce0
namespace ns_BSTScatterTableDefaultKVStorage_QKey_BSScaleformImageLoader {
// Returns its argument unchanged.
void* BSTScatterTableDefaultKVStorage_QKey_BSScaleformImageLoader(void* object)
{
    return object;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QKey_BSScaleformImageLoader

// @f4 0x1422e6cf0
namespace ns_BSTScatterTableEntry_QKey_BSScaleformImageLoader {
// Returns its argument unchanged.
void* BSTScatterTableEntry_QKey_BSScaleformImageLoader(void* object)
{
    return object;
}
}   // namespace ns_BSTScatterTableEntry_QKey_BSScaleformImageLoader

// @f4 0x1422e6d00
namespace ns_BSScaleformExternalTexture_QRenderTarget {
struct Object
{
    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Returns the 32-bit field at offset 0x8.
uint32_t BSScaleformExternalTexture_QRenderTarget(const Object* object)
{
    return object->value;
}
}   // namespace ns_BSScaleformExternalTexture_QRenderTarget

// @f4 0x1422e6d10
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSScaleformImageLoader {
extern char BSTScatterTableKernel_deadbeef_381;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BSScaleformImageLoader() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BSScaleformImageLoader() const
{
    return &BSTScatterTableKernel_deadbeef_381;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSScaleformImageLoader

// @f4 0x1422e6d20
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BSScaleformImageLoader {
// lea rax, [rcx + 8]. // src: reasoned name

void* BSTScatterTableDefaultKVStorage_QValue_BSScaleformImageLoader(void* self)
{
    return (char*)self + 8;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BSScaleformImageLoader

// @f4 0x1422e6d30
namespace ns_BSTScatterTableEntry_QValue_BSScaleformImageLoader {
// lea rax, [rcx + 8]. // src: reasoned name

void* BSTScatterTableEntry_QValue_BSScaleformImageLoader(void* self)
{
    return (char*)self + 8;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BSScaleformImageLoader

// @f4 0x1422e6d40
namespace ns_BSTScatterTableBase_Rehash_BSScaleformImageLoader {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_BSScaleformImageLoader
{
    unsigned int key;
    unsigned int pad04;
    void* value[3];
    Entry_BSTScatterTableBase_Rehash_BSScaleformImageLoader* next;
};

struct Table_BSTScatterTableBase_Rehash_BSScaleformImageLoader
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_BSScaleformImageLoader* entries;
};

void BSTScatterTableKernel_SetAt_BSScaleformImageLoader_2(Table_BSTScatterTableBase_Rehash_BSScaleformImageLoader* table, Entry_BSTScatterTableBase_Rehash_BSScaleformImageLoader* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_BSScaleformImageLoader* source);

void BSTScatterTableBase_Rehash_BSScaleformImageLoader(Table_BSTScatterTableBase_Rehash_BSScaleformImageLoader* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_BSScaleformImageLoader* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_BSScaleformImageLoader* entries = (Entry_BSTScatterTableBase_Rehash_BSScaleformImageLoader*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_BSScaleformImageLoader), 0, false);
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
        Entry_BSTScatterTableBase_Rehash_BSScaleformImageLoader* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_BSScaleformImageLoader_2(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSScaleformImageLoader

// @f4 0x1422e6e50
namespace ns_BSTHashMapBase_Remove_BSScaleformImageLoader {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BSScaleformImageLoader(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_BSScaleformImageLoader(UnkOwner* a_this, const uint32_t* a_key)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_BSScaleformImageLoader(map, map->entries, hash, a_key, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BSScaleformImageLoader

// @f4 0x1422e6ea0
namespace ns_BSTScatterTableKernel_Remove_BSScaleformImageLoader {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BSScaleformImageLoader(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BSScaleformImageLoader(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BSScaleformImageLoader(self, a, b, c, scratch);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BSScaleformImageLoader

// @f4 0x1422e6ec0
namespace ns_BSTScatterTableBase_RemoveImpl_BSScaleformImageLoader {
struct TableEntry;
struct KeyTable {
    unsigned char state[0x20];
    TableEntry* entries;

    bool BSTScatterTableBase_RemoveImpl_BSScaleformImageLoader(const uint32_t& key);
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BSScaleformImageLoader(KeyTable* table, TableEntry* entries, uint32_t hash,
                   const uint32_t& key, bool* removed);

bool KeyTable::BSTScatterTableBase_RemoveImpl_BSScaleformImageLoader(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    bool removed;
    return BSTScatterTableKernel_ConditionalRemoveAt_BSScaleformImageLoader(this, entries, hash, key, &removed);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BSScaleformImageLoader

// @f4 0x1422e6f20
namespace ns_BSTScatterTableKernel_SetAt_BSScaleformImageLoader_2 {
struct ScatterEntry {
    uint32_t key;
    uint8_t valueBytes[0x1c];
    ScatterEntry* next;
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSScaleformImageLoader(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    // src: reasoned name (insert pre-packed scatter table entry without growing)
    bool InsertEntry(ScatterEntry* entries, uint32_t hash, const ScatterEntry* entry);
};

bool ScatterTable::InsertEntry(ScatterEntry* entries, uint32_t hash, const ScatterEntry* entry) {
    bool result = false;
    if (entries) {
        ScatterEntry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            ScatterEntry* freeSlot = BSTScatterTableKernel_GetNewEntry_BSScaleformImageLoader(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_u_int_u_int_u_int(&existingHash, bucket->key, 0);
            ScatterEntry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(ScatterEntry), bucket, sizeof(ScatterEntry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSScaleformImageLoader_2

// @f4 0x1422e7070
namespace ns_BSTScatterTableBase_SetAtImpl_u_int_BSScaleformImageLoader_TextureEntry {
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
bool BSTScatterTableKernel_SetAt_BSScaleformImageLoader(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_BSScaleformImageLoader(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_u_int_BSScaleformImageLoader_TextureEntry(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BSScaleformImageLoader(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_BSScaleformImageLoader(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_u_int_BSScaleformImageLoader_TextureEntry

// @f4 0x1422e7110
namespace ns_BSTScatterTableDefaultKVStorage_SetValue_BSScaleformImageLoader_TextureEntry {
extern "C" void Scaleform_RefCountImpl_AddRef(void* p);
extern "C" void Scaleform_RefCountImpl_Release(void* p);

struct Cls {
    uint8_t unk00[8];
    void* ptr08;
    void* ptr10;
    uint32_t val18;
};

struct Src {
    void* ptr00;
    void* ptr08;
    uint32_t val10;
};

extern "C" void BSTScatterTableDefaultKVStorage_SetValue_BSScaleformImageLoader_TextureEntry(Cls* self, Src* src)
{
    void* p = src->ptr00;
    if (p != nullptr) {
        Scaleform_RefCountImpl_AddRef(p);
    }
    void* q = self->ptr08;
    if (q != nullptr) {
        Scaleform_RefCountImpl_Release(q);
    }
    self->ptr08 = src->ptr00;
    self->ptr10 = src->ptr08;
    self->val18 = src->val10;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_SetValue_BSScaleformImageLoader_TextureEntry

// @f4 0x1422e7160
namespace ns_BSTScatterTableEntry_SetValue_BSScaleformImageLoader_TextureEntry {
extern "C" void Scaleform_RefCountImpl_AddRef(void* p);
extern "C" void Scaleform_RefCountImpl_Release(void* p);

struct Cls {
    uint8_t unk00[8];
    void* ptr08;
    void* ptr10;
    uint32_t val18;
};

struct Src {
    void* ptr00;
    void* ptr08;
    uint32_t val10;
};

extern "C" void BSTScatterTableEntry_SetValue_BSScaleformImageLoader_TextureEntry(Cls* self, Src* src)
{
    void* p = src->ptr00;
    if (p != nullptr) {
        Scaleform_RefCountImpl_AddRef(p);
    }
    void* q = self->ptr08;
    if (q != nullptr) {
        Scaleform_RefCountImpl_Release(q);
    }
    self->ptr08 = src->ptr00;
    self->ptr10 = src->ptr08;
    self->val18 = src->val10;
}
}   // namespace ns_BSTScatterTableEntry_SetValue_BSScaleformImageLoader_TextureEntry
