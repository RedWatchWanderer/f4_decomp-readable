// Functions of Scaleform/render/d3d1x/D3D1x_Shader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <string.h>
#include <d3d11.h>

// @f4 0x14233a030
namespace ns_Scaleform_HashSetBase_GetAlt_SourceFormatHash {
// Finds the record for the argument.  src: reasoned name
extern "C" long long Scaleform_HashSetBase_findIndexAlt_SourceFormatHash(void* aSelf, void* a2);

// The array entry.  src: reasoned name
struct Entry
{
    char m_auData[0x38];
};

// The object that owns the array.  src: reasoned name
struct Self
{
    Entry* m_pArray;  // 0x00
};

// Returns the record for the argument, or null when there is none.
// src: reasoned name
Entry* Scaleform_HashSetBase_GetAlt_SourceFormatHash(Self* self, void* a2)
{
    long long index = Scaleform_HashSetBase_findIndexAlt_SourceFormatHash(self, a2);
    if (index >= 0)
        return (Entry*)((char*)self->m_pArray + 0x20 + index * 0x38);
    return NULL;
}
}   // namespace ns_Scaleform_HashSetBase_GetAlt_SourceFormatHash

// @f4 0x14233a070
namespace ns_Scaleform_HashSetBase_Set_SourceFormatHash {
struct Tag {};

struct Key
{
    union
    {
        uint64_t words[2];
        uint8_t bytes[16];
    };
};

struct Extra
{
    uint64_t value0;
    uint64_t value1;
    uint64_t value2;
};

struct Source
{
    Key* key;
    Extra* extra;
};

struct Entry
{
    uint64_t key0;
    uint64_t key1;
    uint64_t value0;
    uint64_t value1;
    uint64_t value2;
    uint64_t unk28;
    uint64_t unk30;
};

struct Table
{
    uint64_t unk00;
    uint64_t mask;
    uint64_t unk10;
    uint64_t unk18;
    Entry entries[1];
};

struct Map
{
    Table* table;
};

struct KeyData;
int64_t Scaleform_HashSetBase_findIndexCore_SourceFormatHash_ResultFormat_NodeRef(void** containerPtr, KeyData** keyPtr, uint64_t index);
extern void Scaleform_HashSetBase_add_HashNode_Render_SourceFormatHash_D3D1x_Shader_2(Map* map, void* context, Source* source, uint64_t hash);

void Scaleform_HashSetBase_Set_SourceFormatHash(Map* map, void* context, Source* source, Tag)
{
    uint64_t index = 16;
    Key* key = (&source->key)[0];
    uint64_t hash = 0x1505;
    do {
        hash = hash * 0x1003f + key->bytes[--index];
    } while (0 != index);

    Table* table = (&map->table)[0];
    if (table != 0) {
        int64_t slot = Scaleform_HashSetBase_findIndexCore_SourceFormatHash_ResultFormat_NodeRef((void**)map, (KeyData**)source, hash & table->mask);
        if (slot >= 0) {
            table->entries[slot].key0 = key->words[0];
            table->entries[slot].key1 = key->words[1];
            Extra* extra = source->extra;
            table->entries[slot].value0 = extra->value0;
            table->entries[slot].value1 = (&extra->value1)[0];
            table->entries[slot].value2 = extra->value2;
            return;
        }
    }
    Scaleform_HashSetBase_add_HashNode_Render_SourceFormatHash_D3D1x_Shader_2(map, context, source, hash);
}
}   // namespace ns_Scaleform_HashSetBase_Set_SourceFormatHash

// @f4 0x14233a140
namespace ns_Scaleform_HashSetBase_add_HashNode_Render_SourceFormatHash_D3D1x_Shader {
struct HashValue {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
};

struct HashEntry {
    int64_t next;
    uint64_t key;
    HashValue value;

    HashEntry() {}
    HashEntry(int64_t nextIndex, const HashEntry& source)
        : next(nextIndex)
        , key(source.key)
        , value(source.value)
    {
    }
};

struct HashStorage {
    uint64_t count;
    uint64_t mask;
    HashEntry entries[1];
};

struct HashTable {
    HashStorage* storage;
};

void Scaleform_HashSetBase_CheckExpand_SourceFormatHash(HashTable* table);

void Scaleform_HashSetBase_add_HashNode_Render_SourceFormatHash_D3D1x_Shader(HashTable* table, void* unused, const HashValue* value, uint64_t index)
{
    Scaleform_HashSetBase_CheckExpand_SourceFormatHash(table);
    index &= table->storage->mask;
    table->storage->count++;
    HashStorage* storage = table->storage;
    int64_t next = storage->entries[index].next;
    HashEntry* entry = &storage->entries[index];
    if (next == -2) {
        entry->next = -1;
        entry->value = *value;
        entry->key = index;
    } else {
        uint64_t mask = storage->mask;
        uint64_t freeIndex = index;
        do {
            freeIndex = (freeIndex + 1) & mask;
        } while (storage->entries[freeIndex].next != -2);
        HashEntry* freeEntry = &storage->entries[freeIndex];
        if (entry->key == index) {
            new (freeEntry) HashEntry(next, *entry);
            entry->value = *value;
            entry->next = freeIndex;
            entry->key = index;
        } else {
            HashEntry* previous = &storage->entries[entry->key];
            while (previous->next != index) {
                previous = &storage->entries[previous->next];
            }
            new (freeEntry) HashEntry(next, *entry);
            previous->next = freeIndex;
            entry->value = *value;
            entry->next = -1;
            entry->key = index;
        }
    }
}
}   // namespace ns_Scaleform_HashSetBase_add_HashNode_Render_SourceFormatHash_D3D1x_Shader

// @f4 0x14233a300
namespace ns_Scaleform_HashSetBase_add_HashNode_Render_SourceFormatHash_D3D1x_Shader_2 {
// Inserts a key and value into an open-addressed hash table whose slots chain by index:
// grows the table when it is more than 80% full, then places the entry in its home slot,
// moving an entry that does not belong there to a free slot first.

struct KeyPart
{
    uint64_t a;
    uint64_t b;
};

struct ValuePart
{
    uint64_t a;
    uint64_t b;
    uint64_t c;
};

struct InsertArgs
{
    const KeyPart*   key;
    const ValuePart* value;
};

struct SlotData
{
    void Set(const InsertArgs* args)
    {
        key = *args->key;
        value = *args->value;
    }

    KeyPart   key;
    ValuePart value;
};

struct Slot
{
    int64_t   next;             // -2 = free, -1 = end of chain
    uint64_t  home;
    SlotData  data;
};

struct SlotTable
{
    uint64_t count;
    uint64_t mask;
    Slot     slots[1];
};

struct ChainTable
{
    SlotTable* table;
};

void Scaleform_HashSetBase_setRawCapacity_SourceFormatHash(ChainTable* map, void* context, uint64_t size);

void Scaleform_HashSetBase_add_HashNode_Render_SourceFormatHash_D3D1x_Shader_2(ChainTable* map, void* context, const InsertArgs* args, uint64_t hash)
{
    SlotTable* t = map->table;
    if (!t)
        Scaleform_HashSetBase_setRawCapacity_SourceFormatHash(map, context, 8);
    else if (t->count * 5 > t->mask * 4 + 4)
        Scaleform_HashSetBase_setRawCapacity_SourceFormatHash(map, context, t->mask * 2 + 2);

    hash &= map->table->mask;
    map->table->count++;
    t = map->table;
    Slot* s = &t->slots[hash];
    int64_t next = s->next;
    if (next == -2) {
        s->next = -1;
        s->data.Set(args);

    } else {
        uint64_t free = hash;
        do
            free = (free + 1) & t->mask;
        while (t->slots[free].next != -2);
        Slot* target = &t->slots[free];
        if (s->home == hash) {
            if (target) {
                target->next = next;
                target->home = s->home;
                target->data = s->data;

            }
            s->data.Set(args);

            s->next = free;
        } else {
            Slot* prev = &t->slots[s->home];
            while (prev->next != (int64_t)hash)
                prev = &t->slots[prev->next];
            if (target) {
                target->next = next;
                target->home = s->home;
                target->data = s->data;

            }
            prev->next = free;
            s->data.Set(args);

            s->next = -1;
        }
    }
    s->home = hash;
}
}   // namespace ns_Scaleform_HashSetBase_add_HashNode_Render_SourceFormatHash_D3D1x_Shader_2

// @f4 0x14233a510
namespace ns_Scaleform_HashSetBase_findIndexAlt_SourceFormatHash {
struct Key
{
    bool operator==(const Key& other) const { return other.a == a && other.c == c && other.b == b; }

    uint32_t a;         // 0x00
    uint32_t b;         // 0x04
    uint64_t c;         // 0x08
};

// Scaleform FixedSizeHash<C>: sdbm hash over the key's bytes.
struct LocalFixedSizeHash
{
    static uint64_t SDBM_Hash(const void* dataIn, uint64_t size, uint64_t seed = 5381)
    {
        const uint8_t* data = (const uint8_t*)dataIn;
        uint64_t h = seed;
        while (size > 0)
        {
            size--;
            h = (h << 16) + (h << 6) - h + (uint64_t)data[size];
        }
        return h;
    }

    uint64_t operator()(const Key& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        int size = sizeof(Key);
        return SDBM_Hash(p, size);
    }
};

struct Node
{
    bool operator==(const Key& key) const { return first == key; }

    Key first;    // 0x00
    char second[0x18];      // 0x10
};

struct Entry
{
    bool IsEmpty() const { return nextInChain == -2; }
    uint64_t GetCachedHash(uint64_t) const { return hashValue; }

    int64_t nextInChain;    // 0x00: -2 empty, -1 end of chain
    uint64_t hashValue;     // 0x08
    Node value;   // 0x10
};

struct TableType
{
    uint64_t entryCount;            // 0x00
    uint64_t sizeMask;              // 0x08
    Entry entries[1];     // 0x10
};

// Scaleform HashSetBase::findIndex.
struct HashSet
{
    const Entry& E(uint64_t index) const { return pTable->entries[index]; }

    int64_t findIndexCore(const Key& key, uint64_t hashValue) const
    {
        uint64_t index = hashValue;
        const Entry* e = &E(index);
        if (e->IsEmpty() || e->GetCachedHash(pTable->sizeMask) != index)
            return -1;
        for (;;)
        {
            if (e->GetCachedHash(pTable->sizeMask) == hashValue && e->value == key)
                return index;
            index = e->nextInChain;
            if (index == (uint64_t)-1)
                break;
            e = &E(index);
        }
        return -1;
    }

    int64_t Scaleform_HashSetBase_findIndexAlt_SourceFormatHash(const Key& key) const;

    TableType* pTable;
};

int64_t HashSet::Scaleform_HashSetBase_findIndexAlt_SourceFormatHash(const Key& key) const
{
    if (pTable == 0)
        return -1;
    uint64_t hashValue = LocalFixedSizeHash()(key) & pTable->sizeMask;
    return findIndexCore(key, hashValue);
}
}   // namespace ns_Scaleform_HashSetBase_findIndexAlt_SourceFormatHash

// @f4 0x14233a5c0
namespace ns_Scaleform_HashSetBase_findIndexCore_SourceFormatHash_ResultFormat_FixedSizeHash_NodeRef {
struct KeyData {
    uint32_t unk00;
    uint32_t unk04;
    uint64_t unk08;
};

struct Node {
    int64_t next;
    uint64_t key;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

int64_t Scaleform_HashSetBase_findIndexCore_SourceFormatHash_ResultFormat_NodeRef(void** containerPtr, KeyData** keyPtr, uint64_t index)
{
    Node* nodes = (Node*)*containerPtr;
    int64_t result = index;

    Node* node = (Node*)((uint8_t*)nodes + result * 0x38 + 0x10);
    if (node->next != -2 && node->key == index)
    {
        for (;;)
        {
            if (node->key == index)
            {
                KeyData* key = *keyPtr;
                if (key->unk00 == node->unk10 &&
                    key->unk08 == node->unk18 &&
                    key->unk04 == node->unk14)
                {
                    return result;
                }
            }

            int64_t next = node->next;
            if (next == -1)
                break;

            result = next;
            node = (Node*)((uint8_t*)nodes + result * 0x38 + 0x10);
        }
    }

    return -1;
}
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_SourceFormatHash_ResultFormat_FixedSizeHash_NodeRef

// @f4 0x14233a630
namespace ns_Scaleform_HashSetBase_findIndexCore_Render_SourceFormatHash_ResultFormat_FixedSizeHash {
int64_t Scaleform_HashSetBase_findIndexCore_SourceFormatHash_ResultFormat_FixedSizeHash(int64_t *argument1,int *argument2,int64_t argument3)
{
  int64_t *value1;
  int64_t value2 = argument3;

  value1 = (int64_t *)(argument3 * 0x38 + 0x10 + *argument1);
  if ((*value1 != -2) && (value1[1] == argument3)) {
    while( true ) {
      if ((value1[1] == argument3) &&
         (((*argument2 == (int)value1[2] && (*(int64_t *)(argument2 + 2) == value1[3])) &&
          (argument2[1] == *(int *)((int64_t)value1 + 0x14))))) {
        return value2;
      }
      value2 = *value1;
      if (value2 == -1) break;
      value1 = (int64_t *)(value2 * 0x38 + 0x10 + *argument1);
    }
  }
  return -1;
}
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_Render_SourceFormatHash_ResultFormat_FixedSizeHash

// @f4 0x14233a6a0
namespace ns_Scaleform_Hash_ctor_Render {
struct Pointer {
    void* ptr;
};

Pointer* Scaleform_Hash_ctor_Render(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_Scaleform_Hash_ctor_Render

// @f4 0x14233a6b0
namespace ns_Scaleform_HashLH_ctor {
struct Pointer {
    void* ptr;
};

Pointer* Scaleform_HashLH_ctor(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_Scaleform_HashLH_ctor

// @f4 0x14233a6c0
namespace ns_Scaleform_HashNode_ctor_D3D1x_Shader {
struct Block40_Scaleform_HashNode_ctor_D3D1x_Shader
{
    uint64_t a, b, c, d, e;

    Block40_Scaleform_HashNode_ctor_D3D1x_Shader* Scaleform_HashNode_ctor_D3D1x_Shader(const Block40_Scaleform_HashNode_ctor_D3D1x_Shader* o);
};

Block40_Scaleform_HashNode_ctor_D3D1x_Shader* Block40_Scaleform_HashNode_ctor_D3D1x_Shader::Scaleform_HashNode_ctor_D3D1x_Shader(const Block40_Scaleform_HashNode_ctor_D3D1x_Shader* o)
{
    a = o->a;
    b = o->b;
    c = o->c;
    d = o->d;
    e = o->e;
    return this;
}
}   // namespace ns_Scaleform_HashNode_ctor_D3D1x_Shader

// @f4 0x14233a6f0
namespace ns_Scaleform_HashNode_ctor_Render_SourceFormatHash_ResultFormat_FixedSizeHash_NodeRef {
uint64_t Scaleform_HashNode_ctor_Render_SourceFormatHash_ResultFormat_FixedSizeHash_NodeRef(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1);
    *reinterpret_cast<uint64_t*>(arg1) = value2;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value1 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value4;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value6);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value7;
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(value6 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = value9;
    const uint64_t value11 = *reinterpret_cast<const uint64_t*>(value6 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = value11;
    return arg1;
}
}   // namespace ns_Scaleform_HashNode_ctor_Render_SourceFormatHash_ResultFormat_FixedSizeHash_NodeRef

// @f4 0x14233a720
namespace ns_Scaleform_HashSet_ctor_SourceFormatHash {
struct Pointer {
    void* ptr;
};

Pointer* Scaleform_HashSet_ctor_SourceFormatHash(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_Scaleform_HashSet_ctor_SourceFormatHash

// @f4 0x14233a730
namespace ns_Scaleform_HashSetBase_ctor_SourceFormatHash {
struct Pointer {
    void* ptr;
};

Pointer* Scaleform_HashSetBase_ctor_SourceFormatHash(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_Scaleform_HashSetBase_ctor_SourceFormatHash

// @f4 0x14233a740
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_HashNode_Render_SourceFormatHash_ResultFormat_FixedSizeHash_int64 {
struct Object;
struct Arg1;

struct Object
{
	unsigned __int64 u0;
	char pad08[0x8];
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
};

Object* Scaleform_HashsetCachedNodeEntry_ctor_Render_SourceFormatHash_ResultFormat_int64(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2)
{
	apThis->u0 = auiArg2;
	apThis->u10 = apArg1->u0;
	apThis->u18 = apArg1->u8;
	apThis->u20 = apArg1->u10;
	apThis->u28 = apArg1->u18;
	apThis->u30 = apArg1->u20;
	return apThis;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_HashNode_Render_SourceFormatHash_ResultFormat_FixedSizeHash_int64

// @f4 0x14233a770
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_Render_SourceFormatHash_ResultFormat_NodeRef {
struct Src {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

struct Inner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct Arg {
    Inner* first;
    Inner* second;
};

extern "C" Src* Scaleform_HashsetCachedNodeEntry_ctor_Render_SourceFormatHash_ResultFormat_NodeRef(Src* self, Arg* arg, uint64_t value)
{
    self->unk00 = value;
    Inner* first = arg->first;
    self->unk10 = first->unk00;
    self->unk18 = first->unk08;
    Inner* second = arg->second;
    self->unk20 = second->unk00;
    self->unk28 = second->unk08;
    self->unk30 = second->unk10;
    return self;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_Render_SourceFormatHash_ResultFormat_NodeRef

// @f4 0x14233a7b0
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_D3D1x_Shader {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
};

Object* Scaleform_HashsetCachedNodeEntry_ctor_Render_SourceFormatHash_ResultFormat_FixedSizeHash(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	apThis->u8 = apArg1->u8;
	apThis->u10 = apArg1->u10;
	apThis->u18 = apArg1->u18;
	apThis->u20 = apArg1->u20;
	apThis->u28 = apArg1->u28;
	apThis->u30 = apArg1->u30;
	return apThis;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_D3D1x_Shader

// @f4 0x14233a7f0
namespace ns_Scaleform_Render_MultiKeyCollection_ctor {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" TargetStruct* Scaleform_Render_MultiKeyCollection_ctor(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    self->unk18 = 0;

    return self;
}
}   // namespace ns_Scaleform_Render_MultiKeyCollection_ctor

// @f4 0x14233a810
namespace ns_Scaleform_Render_PagedItemBuffer_ctor {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* Scaleform_Render_PagedItemBuffer_ctor(TwoPointers* ptr)
{
    ptr->first = nullptr;
    ptr->second = nullptr;
    return ptr;
}
}   // namespace ns_Scaleform_Render_PagedItemBuffer_ctor

// @f4 0x14233a820
namespace ns_Scaleform_Render_PagedItemBuffer_Scaleform_Render_VertexElement_32_ctor {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* Scaleform_Render_PagedItemBuffer_Scaleform_Render_VertexElement_32_ctor(TwoPointers* ptr)
{
    ptr->first = nullptr;
    ptr->second = nullptr;
    return ptr;
}
}   // namespace ns_Scaleform_Render_PagedItemBuffer_Scaleform_Render_VertexElement_32_ctor

// @f4 0x14233a830
namespace ns_Scaleform_Ptr_ID3D11InputLayout_ctor {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
};

struct ObjectSlot
{
    Object* object;
};

ObjectSlot* Scaleform_Ptr_ID3D11InputLayout_ctor(ObjectSlot* slot, Object* object)
{
    if (object)
        object->unknown008();
    slot->object = object;
    return slot;
}
}   // namespace ns_Scaleform_Ptr_ID3D11InputLayout_ctor

// @f4 0x14233a880
namespace ns_Scaleform_Ptr_ID3D11VertexShader_ctor {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
};

struct ObjectSlot
{
    Object* object;
};

ObjectSlot* Scaleform_Ptr_ID3D11VertexShader_ctor(ObjectSlot* slot, Object* object)
{
    if (object)
        object->unknown008();
    slot->object = object;
    return slot;
}
}   // namespace ns_Scaleform_Ptr_ID3D11VertexShader_ctor

// @f4 0x14233aca0
namespace ns_Scaleform_Render_D3D1x_SysVertexFormat_dtor {
extern "C" {
    typedef void (*FUN_VTABLE_CALL_14206C1D0)(void*);
    void Scaleform_Render_SystemVertexFormat_dtor(void* param);
}

void Scaleform_Render_D3D1x_SysVertexFormat_dtor(void* self) {
    void* target = *(void**)((uint8_t*)self + 0x10);
    if (target != nullptr) {
        void** vtable = (void**)(*(void**)target);
        FUN_VTABLE_CALL_14206C1D0 func = (FUN_VTABLE_CALL_14206C1D0)(*(void**)((uint8_t*)vtable + 0x10));
        func(target);
    }
    Scaleform_Render_SystemVertexFormat_dtor(self);
}
}   // namespace ns_Scaleform_Render_D3D1x_SysVertexFormat_dtor

// @f4 0x14233ad00
namespace ns_Scaleform_Ptr_ID3D11InputLayout_operator_assign {
struct ManagedObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
};

struct ObjectSlot
{
    ManagedObject* object;
};

ObjectSlot* Scaleform_Ptr_ID3D11InputLayout_operator_assign(ObjectSlot* slot, ManagedObject* object)
{
    if (object)
        object->unknown008();
    ManagedObject* previous = slot->object;
    if (previous)
        previous->unknown010();
    slot->object = object;
    return slot;
}
}   // namespace ns_Scaleform_Ptr_ID3D11InputLayout_operator_assign

// @f4 0x14233ad40
namespace ns_Scaleform_Ptr_ID3D11PixelShader_operator_assign {
struct ManagedObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
};

struct ObjectSlot
{
    ManagedObject* object;
};

ObjectSlot* Scaleform_Ptr_ID3D11PixelShader_operator_assign(ObjectSlot* slot, ManagedObject* object)
{
    if (object)
        object->unknown008();
    ManagedObject* previous = slot->object;
    if (previous)
        previous->unknown010();
    slot->object = object;
    return slot;
}
}   // namespace ns_Scaleform_Ptr_ID3D11PixelShader_operator_assign

// @f4 0x14233ad80
namespace ns_Scaleform_Ptr_ID3D11VertexShader_operator_assign {
struct ManagedObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
};

struct ObjectSlot
{
    ManagedObject* object;
};

ObjectSlot* Scaleform_Ptr_ID3D11VertexShader_operator_assign(ObjectSlot* slot, ManagedObject* object)
{
    if (object)
        object->unknown008();
    ManagedObject* previous = slot->object;
    if (previous)
        previous->unknown010();
    slot->object = object;
    return slot;
}
}   // namespace ns_Scaleform_Ptr_ID3D11VertexShader_operator_assign

// @f4 0x14233adc0
namespace ns_Scaleform_Ptr_Scaleform_Render_SystemVertexFormat_operator_assign_D3D1x_Shader {
struct Object;
void Scaleform_RefCountImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_SystemVertexFormat_operator_assign_D3D1x_Shader(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_SystemVertexFormat_operator_assign_D3D1x_Shader(Object* other)
{
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = other;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_SystemVertexFormat_operator_assign_D3D1x_Shader

// @f4 0x14233ae80
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_SystemVertexFormat {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void* apThis);

void* Scaleform_RefCountBase_scalar_deleting_dtor_SystemVertexFormat(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_SystemVertexFormat

// @f4 0x14233aec0
namespace ns_Scaleform_Render_D3D1x_ShaderManager_scalar_deleting_dtor {
void Scaleform_Render_D3D1x_ShaderManager_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* Scaleform_Render_D3D1x_ShaderManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_Render_D3D1x_ShaderManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_D3D1x_ShaderManager_scalar_deleting_dtor

// @f4 0x14233aef0
namespace ns_Scaleform_Render_D3D1x_SysVertexFormat_scalar_deleting_dtor {
class Heap
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void Unknown38();
    virtual void Unknown40();
    virtual void Unknown48();
    virtual void Unknown50();
    virtual void Unknown58();
    virtual void Free(void* memory);   // 0x60
};

extern Heap* Scaleform_Memory_pGlobalHeap;

class Releasable
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Release();            // 0x10
};

struct ReleasePtr
{
    Releasable* object;
};

// Stand-in for the base class; its destructor is Scaleform_Render_SystemVertexFormat_dtor.
class Base_Scaleform_Render_SystemVertexFormat_dtor
{
public:
    virtual ~Base_Scaleform_Render_SystemVertexFormat_dtor();

    static void operator delete(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }

    char pad08[0x8];
};

class Derived : public Base_Scaleform_Render_SystemVertexFormat_dtor
{
public:
    void* Scaleform_Render_D3D1x_SysVertexFormat_scalar_deleting_dtor(uint32_t flags);

    ReleasePtr resource;     // 0x10
};

// Deleting destructor: releases the resource, runs the base destructor, and frees the object when bit 0 is set.
void* Derived::Scaleform_Render_D3D1x_SysVertexFormat_scalar_deleting_dtor(uint32_t flags)
{
    if (resource.object)
        resource.object->Release();
    this->Base_Scaleform_Render_SystemVertexFormat_dtor::~Base_Scaleform_Render_SystemVertexFormat_dtor();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_Scaleform_Render_D3D1x_SysVertexFormat_scalar_deleting_dtor

// @f4 0x14233af40
namespace ns_Scaleform_Render_SystemVertexFormat_scalar_deleting_dtor {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_Render_SystemVertexFormat_dtor(void* apThis);

void* Scaleform_Render_SystemVertexFormat_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_Render_SystemVertexFormat_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_SystemVertexFormat_scalar_deleting_dtor

// @f4 0x14233af80
namespace ns_Scaleform_Render_MultiKeyCollection_Add {
// src: PC_PDB_2019 0x14233af80
namespace Scaleform { namespace Render {

struct VertexElement { unsigned int Offset; unsigned int Attribute; };
struct VertexFormat
{
    unsigned int Size;
    const VertexElement* pElements;
    void* pSysFormat;
    VertexFormat() : pSysFormat(0) {}
};

template <class T, int PageSize> class PagedItemBuffer
{
public:
    struct Page
    {
        Page* pNext;
        unsigned int Count;
        T Items[PageSize];
    };
    Page* pPages;
    Page* pLast;

    T* AddItems(T* pitems, unsigned int count);
    T* AddItem()
    {
        ensureCountAvailable(1);
        T* p = new (&pLast->Items[pLast->Count]) T();
        pLast->Count++;
        return p;
    }
private:
    void ensureCountAvailable(unsigned int count);
};

template <class K, class V, int KeyPageSize, int ValuePageSize> class MultiKeyCollection
{
public:
    struct ValueItem
    {
        K* pKeys;
        unsigned int KeyCount;
        V Value;
    };
    PagedItemBuffer<K, KeyPageSize> Keys;
    PagedItemBuffer<ValueItem, ValuePageSize> Values;

    V* Add(K** ppnewKeys, K* keys, unsigned int count)
    {
        *ppnewKeys = Keys.AddItems(keys, count);
        ValueItem* pitem = Values.AddItem();
        if (*ppnewKeys && pitem)
        {
            pitem->pKeys = *ppnewKeys;
            pitem->KeyCount = count;
            return &pitem->Value;
        }
        return 0;
    }
};

template VertexFormat* MultiKeyCollection<VertexElement, VertexFormat, 32, 8>::Add(VertexElement**, VertexElement*, unsigned int);

} }
}   // namespace ns_Scaleform_Render_MultiKeyCollection_Add

// @f4 0x14233b060
namespace ns_Scaleform_Render_PagedItemBuffer_AddItem_MultiKeyCollection {
extern void Scaleform_Render_PagedItemBuffer_ensureCountAvailable_MultiKeyCollection(uint64_t, uint64_t);

int64_t Scaleform_Render_PagedItemBuffer_AddItem(int64_t argument1)
{
  int *value1;
  int64_t value2;

  Scaleform_Render_PagedItemBuffer_ensureCountAvailable_MultiKeyCollection((uint64_t)(argument1), (uint64_t)(1));
  value2 = *(int64_t *)(argument1 + 8) +
           ((uint64_t)*(uint32_t *)(*(int64_t *)(argument1 + 8) + 8) * 5 + 2) * 8;
  if (value2 != 0) {
    *(uint64_t *)(value2 + 0x20) = 0;
  }
  value1 = (int *)(*(int64_t *)(argument1 + 8) + 8);
  *value1 = *value1 + 1;
  return value2;
}
}   // namespace ns_Scaleform_Render_PagedItemBuffer_AddItem_MultiKeyCollection

// @f4 0x14233b0b0
namespace ns_Scaleform_Render_PagedItemBuffer_AddItems {
// src: PC_PDB_2019 0x14233b0b0 (Scaleform::Render, PagedItemBuffer and VertexElement: names in the decorated names)
// src: PDB 1.10.155 (the layout of PagedItemBuffer and its Page)
namespace Scaleform
{
namespace Render
{

struct VertexElement
{
    uint8_t unknown000[0x8];
};

template <class T, unsigned int N>
class PagedItemBuffer
{
public:
    struct Page
    {
        uint8_t unknown000[0x8];
        unsigned int Count;
        T Items[N];
    };

    // src: PC_PDB_2019 0x14233b0b0
    T* AddItems(T* source, unsigned int count);

private:
    // src: PC_PDB_2019 0x14233c9c0
    void ensureCountAvailable(unsigned int count);

    uint8_t unknown000[0x8];
    Page* pLast;
};

template <>
VertexElement* PagedItemBuffer<VertexElement, 32>::AddItems(VertexElement* source, unsigned int count)
{
    ensureCountAvailable(count);
    VertexElement* start = pLast->Items + pLast->Count;
    if (count != 0)
    {
        VertexElement* dest = start;
        for (unsigned int i = 0; i < count; ++i)
        {
            new (dest) VertexElement(*source);
            ++dest;
            ++source;
        }
    }
    pLast->Count += count;
    return start;
}

}
}
}   // namespace ns_Scaleform_Render_PagedItemBuffer_AddItems

// @f4 0x14233b120
namespace ns_Scaleform_Render_D3D1x_ShaderInterface_BeginScene {
// Object whose virtual slots are reset below.  src: reasoned name
struct ResetTarget;

// Virtual table prefix of the reset target.  src: reasoned name
struct ResetTargetVtbl {
    void* pad000[23];                                  // +0x00 .. +0xb7
    void (*slot0b8)(ResetTarget*, int, int, int);      // +0xb8
    void* pad0c0[36];                                  // +0xc0 .. +0x1df
    void (*slot1e0)(ResetTarget*, int, int, int);      // +0x1e0
    void* pad1e8[3];                                   // +0x1e8 .. +0x1ff
    void (*slot200)(ResetTarget*, int, int, int);      // +0x200
    void* pad208[4];                                   // +0x208 .. +0x227
    void (*slot228)(ResetTarget*, int, int, int);      // +0x228
};

struct ResetTarget {
    ResetTargetVtbl* vtable;
};

// Owner of the reset target.  src: reasoned name
struct ResetOwner;

// Subsystem that holds the reset target.  src: reasoned name
struct ResetSubsystem {
    char pad000[0x38690];
    ResetTarget* target;
};

// Owner of the subsystem.  src: reasoned name
struct ResetOwner {
    char pad000[0x1148];
    ResetSubsystem* subsystem;
    char pad1150[0x28];
    void* handle1178;   // +0x1178
    void* handle1180;   // +0x1180
    void* handle1188;   // +0x1188
};

// Clears the target's virtual state and the owner's handles.  src: reasoned name
void Scaleform_Render_D3D1x_ShaderInterface_BeginScene(ResetOwner* self)
{
    ResetSubsystem* subsystem = *(ResetSubsystem**)((char*)self + 0x1148);
    ResetTarget* target = subsystem->target;

    target->vtable->slot228(target, 0, 0, 0);
    target->vtable->slot200(target, 0, 0, 0);
    target->vtable->slot0b8(target, 0, 0, 0);
    target->vtable->slot1e0(target, 0, 0, 0);

    self->handle1178 = 0;
    self->handle1188 = 0;
    self->handle1180 = 0;
}
}   // namespace ns_Scaleform_Render_D3D1x_ShaderInterface_BeginScene

// @f4 0x14233b1b0
namespace ns_Scaleform_Render_D3D1x_ShaderManager_BeginScene {
// Does nothing (an empty override or callback).
void Scaleform_Render_D3D1x_ShaderManager_BeginScene()
{
}
}   // namespace ns_Scaleform_Render_D3D1x_ShaderManager_BeginScene

// @f4 0x14233b1c0
namespace ns_Scaleform_HashSetBase_CheckExpand_SourceFormatHash {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity_SourceFormatHash(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand_SourceFormatHash(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity_SourceFormatHash(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity_SourceFormatHash(object, context, capacity * 2 + 2);
}
}   // namespace ns_Scaleform_HashSetBase_CheckExpand_SourceFormatHash

// @f4 0x14233b210
namespace ns_Scaleform_HashSetBase_Clear_SourceFormatHash {
struct Entry
{
    uint8_t unknown000[8];
    uint64_t count;
    int64_t unknown010;
    uint8_t unknown018[0x20];
};

struct Object
{
    Entry* buffer;
};

struct Allocator
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Entry* buffer) = 0;
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashSetBase_Clear_SourceFormatHash(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer[i].unknown010 != -2)
                object->buffer[i].unknown010 = -2;
        }
        Scaleform_Memory_pGlobalHeap->unknown060(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace ns_Scaleform_HashSetBase_Clear_SourceFormatHash

// @f4 0x14233b270
namespace ns_Scaleform_Render_MultiKeyCollection_Clear {
// The global memory manager singleton used to release list nodes.
extern void* Scaleform_Memory_pGlobalHeap;

// Clears the sub-object that follows the two list links.
extern void Scaleform_Render_PagedItemBuffer_freePages(void* subObject, uint32_t value);

// Virtual interface of the global memory manager; block release is the thirteenth slot.
struct MemoryManager {
    virtual void reserve00() = 0;
    virtual void reserve01() = 0;
    virtual void reserve02() = 0;
    virtual void reserve03() = 0;
    virtual void reserve04() = 0;
    virtual void reserve05() = 0;
    virtual void reserve06() = 0;
    virtual void reserve07() = 0;
    virtual void reserve08() = 0;
    virtual void reserve09() = 0;
    virtual void reserve10() = 0;
    virtual void reserve11() = 0;
    virtual void releaseBlock(void* block) = 0;
};

// A singly linked node: the next link is the first member.
struct ListNode {
    ListNode* next;
};

// A list holder: head and tail links followed by the sub-object to clear.
struct ListNodeHolder {
    ListNode* head;
    ListNode* tail;
    void* subObject;
};

// Scaleform_Render_MultiKeyCollection_Clear: releases every node of the linked list and clears the holder.
void Scaleform_Render_MultiKeyCollection_Clear(ListNodeHolder* self)
{
    ListNode* current = self->head;
    ListNode* previous = NULL;

    while (current != NULL) {
        if (previous != NULL) {
            ((MemoryManager*)Scaleform_Memory_pGlobalHeap)->releaseBlock(previous);
        }
        previous = current;
        current = current->next;
    }
    if (previous != NULL) {
        ((MemoryManager*)Scaleform_Memory_pGlobalHeap)->releaseBlock(previous);
        previous = NULL;
    }

    self->head = previous;
    self->tail = previous;
    Scaleform_Render_PagedItemBuffer_freePages(&self->subObject, 0);
}
}   // namespace ns_Scaleform_Render_MultiKeyCollection_Clear

// @f4 0x14233b330
namespace ns_Scaleform_Render_D3D1x_ShaderManager_EndScene {
// Does nothing (an empty override or callback).
void Scaleform_Render_D3D1x_ShaderManager_EndScene()
{
}
}   // namespace ns_Scaleform_Render_D3D1x_ShaderManager_EndScene

// @f4 0x14233b340
namespace ns_Scaleform_Render_MultiKeyCollection_Find {
namespace Scaleform {

// src: Scaleform SDK (Ptr<C>)
template <class C> class Ptr
{
public:
    C* pObject;
};

namespace Render {

class SystemVertexFormat;

// src: PC_PDB_2019 (Scaleform::Render::VertexElement)
struct VertexElement
{
    bool operator==(const VertexElement& other) const { return Offset == other.Offset && Attribute == other.Attribute; }

    unsigned int Offset;      // 00
    unsigned int Attribute;   // 04
};

// src: PC_PDB_2019 (Scaleform::Render::VertexFormat)
struct VertexFormat
{
    unsigned int Size;                   // 00
    VertexElement* pElements;            // 08
    Ptr<SystemVertexFormat> pSysFormat;  // 10
};

// src: PC_PDB_2019 (Scaleform::Render::PagedItemBuffer)
template <class T, int PageSize> class PagedItemBuffer
{
public:
    struct Page
    {
        Page* pNext;              // 00
        unsigned int Count;       // 08
        T Items[PageSize];        // 10
    };

    Page* pPages;   // 00
    Page* pLast;    // 08
};

// src: PC_PDB_2019 (Scaleform::Render::MultiKeyCollection)
template <class K, class V, int KeyPageSize, int ValuePageSize> class MultiKeyCollection
{
public:
    struct ValueItem
    {
        K* pKeys;               // 00
        unsigned int KeyCount;  // 08
        V Value;                // 10
    };

    V* Find(K* keys, unsigned int count);

    PagedItemBuffer<K, KeyPageSize> KeyBuffer;              // 00
    PagedItemBuffer<ValueItem, ValuePageSize> ValueBuffer;  // 10
};

// src: PC_PDB_2019 0x14233b340
template <class K, class V, int KeyPageSize, int ValuePageSize>
V* MultiKeyCollection<K, V, KeyPageSize, ValuePageSize>::Find(K* keys, unsigned int count)
{
    typename PagedItemBuffer<ValueItem, ValuePageSize>::Page* p = ValueBuffer.pPages;
    while (p)
    {
        for (unsigned int i = 0; i < p->Count; i++)
        {
            ValueItem& item = p->Items[i];
            if (item.KeyCount == count)
            {
                unsigned int j;
                for (j = 0; j < count; j++)
                {
                    if (!(item.pKeys[j] == keys[j]))
                        break;
                }
                if (j == count)
                    return &item.Value;
            }
        }
        p = p->pNext;
    }
    return 0;
}

template class MultiKeyCollection<VertexElement, VertexFormat, 32, 8>;

}  // namespace Render
}  // namespace Scaleform
}   // namespace ns_Scaleform_Render_MultiKeyCollection_Find

// @f4 0x14233b400
namespace ns_Scaleform_Render_D3D1x_ShaderConstantRange_Finish {
class Manager
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038(int zero, int one, void** entry);
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078(void* entry, int zero);
    virtual void unknown080(int zero, int one, void** entry);
};

struct Inner
{
    uint8_t unknown000[0x38690];
    Manager* unknown38690;
};

struct Object
{
    uint8_t unknown000[0x18];
    void* unknown018;
    Inner* unknown020;
};

void Scaleform_Render_D3D1x_ShaderConstantRange_Finish(Object* object, bool release)
{
    void* entry = object->unknown018;
    if (entry != NULL)
    {
        object->unknown020->unknown38690->unknown078(entry, 0);
        if (release)
            object->unknown020->unknown38690->unknown080(0, 1, &object->unknown018);
        else
            object->unknown020->unknown38690->unknown038(0, 1, &object->unknown018);
    }
}
}   // namespace ns_Scaleform_Render_D3D1x_ShaderConstantRange_Finish

// @f4 0x14233b480
namespace ns_Scaleform_Render_D3D1x_ShaderInterface_Finish {
// src: PC_PDB_2019 0x14233b480 (function name, parameter names)
// src: PDB 1.10.155 (class, struct and member names, template arguments and layouts of the stand-in types; the gaps are named by offset)
// Written after the Scaleform GFx 4.3 source (ShaderInterface::Finish and its local ShaderConstantRange), in our own words.
namespace Scaleform
{
    namespace Render
    {
        struct VertexFormat;

        // src: PDB 1.10.155 (class: the platform part of a vertex format)
        class SystemVertexFormat
        {
        public:
            virtual ~SystemVertexFormat();

            unsigned char unknownField008[8];
        };

        // src: PDB 1.10.155 (struct)
        struct VertexFormat
        {
            unsigned Size;
            void* pElements;
            SystemVertexFormat* pSysFormat;
        };

        namespace D3D1x
        {
            // src: PDB 1.10.155 (class: the input layout the vertex format maps to)
            class SysVertexFormat : public SystemVertexFormat
            {
            public:
                ID3D11InputLayout* pVDecl;              // +0x10
            };

            // src: PDB 1.10.155 (struct UniformVar, written after the Scaleform GFx 4.3 source)
            struct UniformVar
            {
                short Location;
                short ShadowOffset;
                unsigned char ElementSize;
                short Size;
                unsigned char ElementCount;
                unsigned char BatchSize;
            };

            // src: PDB 1.10.155 (struct, the shader descriptions: only the uniform table is used here)
            struct VertexShaderDesc
            {
                unsigned char unknownField000[0x20];
                const UniformVar* Uniforms;             // +0x20
            };
            struct FragShaderDesc
            {
                unsigned char unknownField000[0x20];
                const UniformVar* Uniforms;             // +0x20
            };

            // src: PDB 1.10.155 (struct)
            struct VertexShader
            {
                const VertexShaderDesc* pDesc;          // +0x0
                ID3D11VertexShader* pProg;              // +0x8
                int UniformOffset[25];                  // +0x10
            };

            // src: PDB 1.10.155 (struct)
            struct FragShader
            {
                const FragShaderDesc* pDesc;            // +0x0
                ID3D11PixelShader* pProg;               // +0x8
                unsigned __int64 Offset;                // +0x10
                int UniformOffset[25];                  // +0x18
            };

            // src: PDB 1.10.155 (struct, the pair of current shaders)
            struct ShaderPair
            {
                const VertexShader* pVS;
                const VertexShaderDesc* pVDesc;
                const FragShader* pFS;
                const FragShaderDesc* pFDesc;
                const VertexFormat* pVFormat;
            };

            // src: PDB 1.10.155 (class; the context is the only member used here)
            class HAL
            {
            public:
                ID3D11Buffer* getNextConstantBuffer();

                unsigned char unknownField000[0x38690];
                ID3D11DeviceContext* pDeviceContext;    // +0x38690
            };

            // src: PDB 1.10.155 (struct: one stage's window into the mapped constant buffer)
            struct ShaderConstantRange
            {
                ShaderConstantRange(HAL* phal, float* data) : UniformData(data), pConstantBuffer(0), pHal(phal) {}

                void Update(int offset, int size, int shadowLocation)
                {
                    if (offset < 0)
                        return;

                    if (pConstantBuffer == 0)
                    {
                        pConstantBuffer = pHal->getNextConstantBuffer();
                        pHal->pDeviceContext->Map(pConstantBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &MappedBuffer);
                    }
                    memcpy((float*)MappedBuffer.pData + (offset / sizeof(float)), UniformData + shadowLocation,
                           size * sizeof(float));
                }

                void Finish(bool bfragment)
                {
                    if (pConstantBuffer)
                    {
                        pHal->pDeviceContext->Unmap(pConstantBuffer, 0);
                        if (bfragment)
                            pHal->pDeviceContext->PSSetConstantBuffers(0, 1, &pConstantBuffer);
                        else
                            pHal->pDeviceContext->VSSetConstantBuffers(0, 1, &pConstantBuffer);
                    }
                }

                float* UniformData;                     // +0x0
                D3D11_MAPPED_SUBRESOURCE MappedBuffer;  // +0x8
                ID3D11Buffer* pConstantBuffer;          // +0x18
                HAL* pHal;                              // +0x20
            };

            // src: PDB 1.10.155 (class template ShaderInterfaceBase: the uniform shadow data and the set flags)
            class ShaderInterfaceBase
            {
            public:
                void Finish(unsigned meshCount) { PrimitiveOpen = false; }

                float UniformData[1088];                // +0x0
                bool UniformSet[25];                    // +0x1100
                unsigned char unknownField1119[0x1140 - 0x1119];
                bool PrimitiveOpen;                     // +0x1140
                unsigned char unknownField1141[0x1148 - 0x1141];
            };

            // src: PDB 1.10.155 (class)
            class ShaderInterface : public ShaderInterfaceBase
            {
            public:
                void Finish(unsigned meshCount);

                HAL* pHal;                              // +0x1148
                ShaderPair CurShaders;                  // +0x1150
                ID3D11VertexShader* pLastVS;            // +0x1178
                ID3D11PixelShader* pLastFS;             // +0x1180
                ID3D11InputLayout* pLastDecl;           // +0x1188
            };

            void ShaderInterface::Finish(unsigned meshCount)
            {
                ShaderInterfaceBase::Finish(meshCount);

                ShaderConstantRange shaderConstantRangeFS(pHal, UniformData);
                ShaderConstantRange shaderConstantRangeVS(pHal, UniformData);
                for (int i = 0; i < 25; i++)
                {
                    if (UniformSet[i])
                    {
                        if (CurShaders.pFS->UniformOffset[i] >= 0)
                        {
                            shaderConstantRangeFS.Update(CurShaders.pFS->UniformOffset[i],
                                                         CurShaders.pFDesc->Uniforms[i].Size,
                                                         CurShaders.pFDesc->Uniforms[i].ShadowOffset);
                        }
                        else if (CurShaders.pVS->UniformOffset[i] >= 0)
                        {
                            shaderConstantRangeVS.Update(CurShaders.pVS->UniformOffset[i],
                                                         CurShaders.pVDesc->Uniforms[i].Size,
                                                         CurShaders.pVDesc->Uniforms[i].ShadowOffset);
                        }
                    }
                }

                shaderConstantRangeVS.Finish(false);
                shaderConstantRangeFS.Finish(true);
                memset(UniformSet, 0, sizeof(UniformSet));

                ID3D11DeviceContext* pdevice = pHal->pDeviceContext;
                if (pLastVS != CurShaders.pVS->pProg)
                {
                    pdevice->VSSetShader(CurShaders.pVS->pProg, 0, 0);
                    pLastVS = CurShaders.pVS->pProg;
                }

                ID3D11InputLayout* pdecl = ((SysVertexFormat*)CurShaders.pVFormat->pSysFormat)->pVDecl;
                if (pLastDecl != pdecl)
                {
                    pdevice->IASetInputLayout(pdecl);
                    pLastDecl = pdecl;
                }

                if (pLastFS != CurShaders.pFS->pProg)
                {
                    pdevice->PSSetShader(CurShaders.pFS->pProg, 0, 0);
                    pLastFS = CurShaders.pFS->pProg;
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_D3D1x_ShaderInterface_Finish

// @f4 0x14233b780
namespace ns_Scaleform_Hash_Get_SourceFormatHash {
struct Entry
{
    char pad000[0x10];
    uint64_t first;     // 0x10
    uint64_t second;    // 0x18
    uint64_t third;     // 0x20
    char pad028[0x38 - 0x28];
};

struct Value
{
    uint64_t first;
    uint64_t second;
    uint64_t third;
};

struct Table
{
    char* data;         // 0x00
    int64_t Scaleform_HashSetBase_findIndexAlt_SourceFormatHash(void* key, Value* out);
    bool Scaleform_Hash_Get_SourceFormatHash(void* key, Value* out);
};

bool Table::Scaleform_Hash_Get_SourceFormatHash(void* key, Value* out)
{
    int64_t index = Scaleform_HashSetBase_findIndexAlt_SourceFormatHash(key, out);
    if (index >= 0)
    {
        Entry* entry = (Entry*)(data + 0x20 + index * sizeof(Entry));
        if (entry)
        {
            if (out)
            {
                out->first = entry->first;
                out->second = entry->second;
                out->third = entry->third;
            }
            return true;
        }
    }
    return false;
}
}   // namespace ns_Scaleform_Hash_Get_SourceFormatHash

// @f4 0x14233b8d0
namespace ns_Scaleform_Render_D3D1x_ShaderManager_GetShaderVersion {
struct Obj {
    char m_pad[0x37168];
    int m_value;
};

int Scaleform_Render_D3D1x_ShaderManager_GetShaderVersion(Obj* self) { return self->m_value; }
}   // namespace ns_Scaleform_Render_D3D1x_ShaderManager_GetShaderVersion

// @f4 0x14233b8e0
namespace ns_Scaleform_Render_PagedItemBuffer_Page_GetSize_MultiKeyCollection {
struct Object
{
    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Returns the 32-bit field at offset 0x8.
uint32_t Scaleform_Render_PagedItemBuffer_Page_GetSize_MultiKeyCollection(const Object* object)
{
    return object->value;
}
}   // namespace ns_Scaleform_Render_PagedItemBuffer_Page_GetSize_MultiKeyCollection

// @f4 0x14233b8f0
namespace ns_Scaleform_Render_StaticShaderManager_GetVertexFormat {
namespace Scaleform
{
    namespace Render
    {
        struct VertexElement;
        class SystemVertexFormat;
        class ProfileViews;

        template <class C>
        class VFPtr
        {
        public:
            C* pObject;
        };

        struct VertexFormat
        {
            unsigned Size;
            VertexElement* pElements;
            VFPtr<SystemVertexFormat> pSysFormat;
        };

        template <class K, class V, int InitArraySize, int PageSize>
        class MultiKeyCollection
        {
        public:
            V* Find(K* pkeys, unsigned count);
            V* Add(K** pkeysCopy, K* pkeys, unsigned count);

            void* unk00;
            void* unk08;
            void* unk10;
            void* unk18;
        };

        inline unsigned AlignUp(unsigned v, unsigned a) { return (v + a - 1) & ~(a - 1); }

        namespace D3D1x
        {
            struct ShaderDesc;
            struct VertexShaderDesc;
            struct Uniform;
            class ShaderInterface;
            class Texture;
        }

        template <class ShaderDesc, class VShaderDesc, class Uniform, class ShaderInterface, class NativeTexture>
        class StaticShaderManager
        {
        public:
            virtual ~StaticShaderManager();

            const VertexFormat* GetVertexFormat(VertexElement* pelements, unsigned count, unsigned size, unsigned align);

            MultiKeyCollection<VertexElement, VertexFormat, 32, 8> VFormats;
            ProfileViews* Profiler;
            void* VertexFormatComputedHash;
        };

        // src: PC_PDB_2019 0x14233b8f0
        template <class ShaderDesc, class VShaderDesc, class Uniform, class ShaderInterface, class NativeTexture>
        const VertexFormat* StaticShaderManager<ShaderDesc, VShaderDesc, Uniform, ShaderInterface, NativeTexture>::GetVertexFormat(VertexElement* pelements, unsigned count, unsigned size, unsigned align)
        {
            VertexElement* pkeys = pelements;
            VertexFormat* pformat = VFormats.Find(pkeys, count);
            if (pformat)
                return pformat;
            pformat = VFormats.Add(&pelements, pkeys, count);
            if (!pformat)
                return 0;
            VertexFormat* __restrict pf = pformat;
            pf->Size = (size + align - 1) & ~(align - 1);
            pf->pElements = pelements;
            return pformat;
        }

        template const VertexFormat* StaticShaderManager<D3D1x::ShaderDesc, D3D1x::VertexShaderDesc, D3D1x::Uniform, D3D1x::ShaderInterface, D3D1x::Texture>::GetVertexFormat(VertexElement*, unsigned, unsigned, unsigned);
    }
}
}   // namespace ns_Scaleform_Render_StaticShaderManager_GetVertexFormat

// @f4 0x14233b970
namespace ns_Scaleform_Render_D3D1x_ShaderManager_HasInstancingSupport {
// Reasoned: whether the stage counter at 0x37168 has reached 2.
struct Scaleform_Render_D3D1x_ShaderManager_HasInstancingSupport_Object
{
    bool Scaleform_Render_D3D1x_ShaderManager_HasInstancingSupport() const;

    uint8_t unk00000[0x37168];
    int32_t stage; // 0x37168
};

bool Scaleform_Render_D3D1x_ShaderManager_HasInstancingSupport_Object::Scaleform_Render_D3D1x_ShaderManager_HasInstancingSupport() const
{
    return stage >= 2;
}
}   // namespace ns_Scaleform_Render_D3D1x_ShaderManager_HasInstancingSupport

// @f4 0x14233b980
namespace ns_Scaleform_Render_D3D1x_FragShader_Init {
// src: PC_PDB_2019 0x14233b980 (function name, parameter names)
// src: PDB 1.10.155 (class, struct and member names, layouts and virtual slots of the stand-in types; the gaps are named by offset)
class ID3D11PixelShader;

class ID3D11Device
{
public:
        virtual void unknown000() = 0;
        virtual void unknown008() = 0;
        virtual void unknown010() = 0;
        virtual void unknown018() = 0;
        virtual void unknown020() = 0;
        virtual void unknown028() = 0;
        virtual void unknown030() = 0;
        virtual void unknown038() = 0;
        virtual void unknown040() = 0;
        virtual void unknown048() = 0;
        virtual void unknown050() = 0;
        virtual void unknown058() = 0;
        virtual void unknown060() = 0;
        virtual void unknown068() = 0;
        virtual void unknown070() = 0;
        virtual long CreatePixelShader(const void* byteCode, size_t length, void* classLinkage, ID3D11PixelShader** shader) = 0;
};

namespace Scaleform
{
    namespace Render
    {
        namespace D3D1x
        {
            // src: PDB 1.10.155 (struct, the uniform's location in the constant buffer)
            struct UniformVar
            {
                short Location;
                short ShadowOffset;
                unsigned char ElementSize;
                short Size;
                unsigned char ElementCount;
                unsigned char BatchSize;
            };

            // src: PDB 1.10.155 (struct, the binary, its size and the uniform table; the other members are not used here)
            struct FragShaderDesc
            {
                unsigned char unknown000[0x10];
                const unsigned char* pBinary;
                int BinarySize;
                const UniformVar* Uniforms;
                unsigned char unknown028[8];
            };

            enum { SU_Count = 25 };

            // src: PDB 1.10.155 (struct, the pixel shader and the uniform offsets)
            struct FragShader
            {
                const FragShaderDesc* pDesc;
                ID3D11PixelShader* pProg;
                size_t Offset;
                int UniformOffset[SU_Count];

                bool Init(ID3D11Device* pdevice, const FragShaderDesc* pd);
            };

            bool FragShader::Init(ID3D11Device* pdevice, const FragShaderDesc* pd)
            {
                pDesc = pd;
                if (!(pdevice->CreatePixelShader(pDesc->pBinary, pDesc->BinarySize, 0, &pProg) >= 0))
                    return false;

                for (unsigned uniform = 0; uniform < SU_Count; ++uniform)
                {
                    UniformOffset[uniform] = pd->Uniforms[uniform].Location * 16;
                }
                return true;
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_D3D1x_FragShader_Init

// @f4 0x14233ba40
namespace ns_Scaleform_Render_D3D1x_VertexShader_Init {
namespace Scaleform
{
// src: PC_PDB_2019 0x14233ba40
template <class T>
class Ptr
{
public:
    T*& GetRawRef() { return pObject; } // src: reasoned from the writable object reference

private:
    T* pObject; // src: reasoned from the stored object pointer
};

namespace Render
{
namespace D3D1x
{
// src: PC_PDB_2019 0x14233ba40
struct ShaderDesc
{
    enum ShaderType : int;
    enum ShaderVersion : int;
};

// src: PC_PDB_2019 0x14233ba40
struct UniformVar
{
    short Location; // src: reasoned from the shader register index
    short ShadowOffset; // src: reasoned from the uniform descriptor layout
    unsigned char ElementSize;
    short Size;
    unsigned char ElementCount;
    unsigned char BatchSize;
};

// src: PC_PDB_2019 0x14233ba40
struct BatchVar;

// src: PC_PDB_2019 0x14233ba40
struct VertexShaderDesc
{
    struct VertexAttrDesc
    {
        const char* Name; // src: reasoned from the input semantic name
        unsigned int Index; // src: reasoned from the input semantic index
    };

    ShaderDesc::ShaderType Type;
    ShaderDesc::ShaderVersion Version;
    unsigned int Flags;
    const unsigned char* pBinary;
    int BinarySize;
    const UniformVar* Uniforms;
    const BatchVar* BatchUniforms;
    char NumAttribs;
    VertexAttrDesc Attributes[8];
};

// src: reasoned from the number of shader uniform offsets
struct Uniform
{
    enum UniformType
    {
        SU_Count = 25
    };
};

// src: PC_PDB_2019 0x14233ba40
struct VertexShader
{
    const VertexShaderDesc* pDesc;
    Ptr<ID3D11VertexShader> pProg;
    int UniformOffset[Uniform::SU_Count];

    bool Init(ID3D11Device* pdevice, const VertexShaderDesc* pd);
};

// src: PC_PDB_2019 0x14233ba40
bool VertexShader::Init(ID3D11Device* pdevice, const VertexShaderDesc* pd)
{
    pDesc = pd;
    if (FAILED(pdevice->CreateVertexShader(pDesc->pBinary, pDesc->BinarySize, nullptr,
                                          &pProg.GetRawRef())))
        return false;

    const int BytesPerRegister = 16; // src: reasoned from the shader register width
    for (unsigned int uniform = 0; uniform < Uniform::SU_Count; ++uniform)
        UniformOffset[uniform] = pd->Uniforms[uniform].Location * BytesPerRegister;
    return true;
}
}
}
}
}   // namespace ns_Scaleform_Render_D3D1x_VertexShader_Init

// @f4 0x14233bb00
namespace ns_Scaleform_Render_D3D1x_ShaderManager_Initialize {
struct Device
{
    virtual void LocalUnk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0() = 0;
    virtual void unkc8() = 0;
    virtual void unkd0() = 0;
    virtual void unkd8() = 0;
    virtual void unke0() = 0;
    virtual void unke8() = 0;
    virtual void unkf0() = 0;
    virtual void unkf8() = 0;
    virtual void unk100() = 0;
    virtual void unk108() = 0;
    virtual void unk110() = 0;
    virtual void unk118() = 0;
    virtual void unk120() = 0;
    virtual uint32_t unk128() = 0;
};

struct HAL
{
    uint8_t unk00[0x38688];
    Device* device;
};

struct ShaderDesc
{
    uint8_t unk00[4];
    uint32_t level;
    uint8_t unk08[8];
    void* code;
};

struct VertexShader
{
    uint8_t unk00[0x78];
};

struct FragShader
{
    uint8_t unk00[0x80];
};

struct ShaderManager
{
    uint8_t unk00[0x38];
    FragShader fragShaders[0x507];
    VertexShader vertexShaders[0x1fb];
    Device* device;
    uint32_t level;
};

extern "C" ShaderDesc* Scaleform_Render_D3D1x_VertexShaderDesc_Descs[0x1fb];
extern "C" ShaderDesc* Scaleform_Render_D3D1x_FragShaderDesc_Descs[0x507];

bool Scaleform_Render_D3D1x_ShaderDesc_IsShaderVersionSupported(uint32_t level);
bool Scaleform_Render_D3D1x_VertexShader_Init(VertexShader* shader, Device* device, const ShaderDesc* desc);
bool Scaleform_Render_D3D1x_FragShader_Init(FragShader* shader, Device* device, const ShaderDesc* desc);

bool Scaleform_Render_D3D1x_ShaderManager_Initialize(ShaderManager* manager, HAL* hal)
{
    Device* device = hal->device;
    if (device)
        device->unk08();

    Device* oldDevice = manager->device;
    if (oldDevice)
        oldDevice->unk10();

    manager->device = device;
    manager->level = 3;

    switch (device->unk128())
    {
    case 0x9100:
    case 0x9200:
        manager->level = 0;
        break;
    case 0x9300:
        manager->level = 1;
        break;
    case 0xa000:
    case 0xa100:
        manager->level = 2;
        break;
    }

    if (manager->level == 3 && !Scaleform_Render_D3D1x_ShaderDesc_IsShaderVersionSupported(3))
        manager->level = 2;
    if (manager->level == 2 && !Scaleform_Render_D3D1x_ShaderDesc_IsShaderVersionSupported(2))
        manager->level = 1;
    if (manager->level == 1 && !Scaleform_Render_D3D1x_ShaderDesc_IsShaderVersionSupported(1))
        manager->level = 0;
    if (manager->level == 0 && !Scaleform_Render_D3D1x_ShaderDesc_IsShaderVersionSupported(0))
        return false;

    for (uint32_t vertexIndex = 0; vertexIndex < 0x1fb; ++vertexIndex)
    {
        ShaderDesc* desc = Scaleform_Render_D3D1x_VertexShaderDesc_Descs[vertexIndex];
        if (!desc)
            continue;
        if (desc->level != manager->level)
            continue;
        if (!desc->code)
            continue;
        if (!Scaleform_Render_D3D1x_VertexShader_Init(&manager->vertexShaders[vertexIndex], manager->device, desc))
            return false;
    }

    for (uint32_t fragIndex = 0; fragIndex < 0x507; ++fragIndex)
    {
        ShaderDesc* desc = Scaleform_Render_D3D1x_FragShaderDesc_Descs[fragIndex];
        if (!desc)
            continue;
        if (desc->level != manager->level)
            continue;
        if (!desc->code)
            continue;
        if (!Scaleform_Render_D3D1x_FragShader_Init(&manager->fragShaders[fragIndex], manager->device, desc))
            return false;
    }

    return true;
}
}   // namespace ns_Scaleform_Render_D3D1x_ShaderManager_Initialize

// @f4 0x14233c4b0
namespace ns_Scaleform_Render_D3D1x_ShaderManager_Reset {
struct Resource
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void Release() = 0;
};

struct Registration
{
    uint8_t unk00[0x10];
    void* unk10;
};

struct Slot120
{
    Resource* resource;
    uint8_t unk08[0x70];
};

struct Slot128
{
    Resource* resource;
    uint8_t unk08[0x78];
};

struct Allocator
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void Deallocate(void* object) = 0;
};

struct ListNode
{
    ListNode* next;
};

struct Item
{
    void* object;
    uint8_t unk08[0x20];
};

struct Node2
{
    Node2* next;
    uint32_t count;
    uint8_t unk0c[0x24];
    Item items[1];
};

template <class T>
struct Ptr
{
    T* pObject;
    Ptr& operator=(T* p)
    {
        if (pObject)
            pObject->Release();
        pObject = p;
        return *this;
    }
};

struct Holder
{
    void* unk00;
    ListNode* list1Head;
    ListNode* list1Tail;
    Node2* list2Head;
    Node2* list2Tail;
    uint8_t unk28[0x18];
    Slot128 slots2[0x507];
    union
    {
        Slot120 slots1[0x1fb];
        struct
        {
            uint8_t unk283c0[0xeda0];
            Ptr<Resource> special;
        } tail;
    };
};

extern Registration* Scaleform_Render_D3D1x_VertexShaderDesc_Descs[0x1fb];
extern Registration* Scaleform_Render_D3D1x_FragShaderDesc_Descs[0x507];
extern Allocator* Scaleform_Memory_pGlobalHeap;

extern "C" void Scaleform_RefCountImpl_Release(void* item);

namespace Scaleform { namespace Render { namespace D3D1x {

class ShaderManager
{
public:
    void Reset();
};

// src: PC_PDB_2019 0x14233c4b0
void ShaderManager::Reset()
{
    Holder* holder = (Holder*)this;

    for (uint32_t i = 0; i < 0x1fb; ++i)
    {
        Registration* registration = Scaleform_Render_D3D1x_VertexShaderDesc_Descs[i];
        if (registration && registration->unk10)
        {
            Resource* resource = holder->slots1[i].resource;
            if (resource)
                resource->Release();
            holder->slots1[i].resource = 0;
        }
    }

    for (uint32_t i = 0; i < 0x507; ++i)
    {
        Registration* registration = Scaleform_Render_D3D1x_FragShaderDesc_Descs[i];
        if (registration && registration->unk10)
        {
            Resource* resource = holder->slots2[i].resource;
            if (resource)
                resource->Release();
            holder->slots2[i].resource = 0;
        }
    }

    holder->tail.special = 0;

    ListNode* node = holder->list1Head;
    ListNode* previous = 0;
    while (node)
    {
        if (previous)
            Scaleform_Memory_pGlobalHeap->Deallocate(previous);
        previous = node;
        node = node->next;
    }
    if (previous)
    {
        Scaleform_Memory_pGlobalHeap->Deallocate(previous);
        previous = 0;
    }
    ListNode** ppHead = &holder->list1Head;
    ppHead[0] = previous;
    ppHead[1] = previous;

    Node2* current = holder->list2Head;
    Node2* last = 0;
    while (current)
    {
        for (uint32_t index = 0; index < current->count; ++index)
        {
            void* item = current->items[index].object;
            if (item)
                Scaleform_RefCountImpl_Release(item);
        }
        if (last)
            Scaleform_Memory_pGlobalHeap->Deallocate(last);
        last = current;
        current = current->next;
    }
    if (last)
    {
        Scaleform_Memory_pGlobalHeap->Deallocate(last);
        last = 0;
    }
    holder->list2Head = last;
    holder->list2Tail = last;
}

}}}
}   // namespace ns_Scaleform_Render_D3D1x_ShaderManager_Reset

// @f4 0x14233c670
namespace ns_Scaleform_Hash_Set_SourceFormatHash {
// 16-byte key hashed byte by byte.
struct HashKey16
{
    uint64_t low;
    uint64_t high;
};

// 24-byte mapped value.
struct HashValue24
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

// Key/value reference pair handed to the set.
struct HashNodeRef
{
    const HashKey16* first;
    const HashValue24* second;
};

// Open-addressing set of key/value nodes.
struct HashNodeSet
{
    void* table;

    void Scaleform_HashSetBase_Set_SourceFormatHash(void* memAddr, const HashNodeRef& node);
};

// Hash map wrapper around the node set.
struct HashMap16
{
    HashNodeSet nodes;

    void Scaleform_Hash_Set_SourceFormatHash(const HashKey16& key, const HashValue24& value);
};

// Adds the pair or replaces the value stored for the key.
void HashMap16::Scaleform_Hash_Set_SourceFormatHash(const HashKey16& key, const HashValue24& value)
{
    HashNodeRef node = {&key, &value};
    nodes.Scaleform_HashSetBase_Set_SourceFormatHash(&nodes, node);
}
}   // namespace ns_Scaleform_Hash_Set_SourceFormatHash

// @f4 0x14233c6a0
namespace ns_Scaleform_Render_D3D1x_ShaderInterface_SetStaticShader {
#pragma warning(disable:4800)

struct Element1
{
    void* value;
    void* unk08;
    uint8_t unk10[0x68];
};

struct Element2
{
    void* value;
    void* unk08;
    uint8_t unk10[0x70];
};

struct State
{
    uint8_t unk000[0x390];
    Element2 arr390[1];
    uint8_t unk410[0x28710 - 0x410];
    Element1 arr28710[1];
    uint8_t unk28788[0x374c0 - 0x28788];
    uint32_t count;
    uint8_t unk374c4[0x38688 - 0x374c4];
    void* unk38688;
};

struct Thing
{
    uint8_t unk00[0x10];
    void* ptr;
};

struct Self
{
    uint8_t unk000[0x1148];
    State* state;
    Element1* elem1;
    void* value1;
    Element2* elem2;
    void* value2;
    Thing* thing;
};

struct Allocator
{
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
    virtual void* unk50(uint32_t size, uint32_t flags);
};

extern "C" Allocator* Scaleform_Memory_pGlobalHeap;

extern "C" int Scaleform_Render_D3D1x_VertexShaderDesc_GetShaderIndex(uint32_t index, uint32_t count);
extern "C" int Scaleform_Render_D3D1x_FragShaderDesc_GetShaderIndex(uint32_t index, uint32_t count);
extern "C" void* Scaleform_Render_D3D1x_SysVertexFormat_ctor(void* allocator, void* source, Thing* thing, void* value);
extern "C" void Scaleform_RefCountImpl_Release(void* ptr);

bool Scaleform_Render_D3D1x_ShaderInterface_SetStaticShader(Self* self, uint32_t index, Thing* thing)
{
    State* state = self->state;
    self->thing = thing;

    int first = Scaleform_Render_D3D1x_VertexShaderDesc_GetShaderIndex(index, state->count);
    Element1* elem1 = &state->arr28710[first];
    self->elem1 = elem1;
    self->value1 = elem1->value;

    int second = Scaleform_Render_D3D1x_FragShaderDesc_GetShaderIndex(index, state->count);
    Element2* elem2 = &self->state->arr390[second];
    self->elem2 = elem2;
    self->value2 = elem2->value;

    if (thing != 0 && thing->ptr == 0)
    {
        Allocator* allocator = Scaleform_Memory_pGlobalHeap;
        void* block = allocator->unk50(0x120, 0);
        void* newValue;
        if (block != 0)
        {
            State* currentState = self->state;
            void* src = currentState->unk38688;
            newValue = Scaleform_Render_D3D1x_SysVertexFormat_ctor(block, src, thing, self->elem1->value);
        }
        else
        {
            newValue = 0;
        }
        void* oldValue = thing->ptr;
        if (oldValue != 0)
            Scaleform_RefCountImpl_Release(oldValue);
        thing->ptr = newValue;
    }

    struct E1R { Element1* p; } e1 = { self->elem1 };
    if ((bool)e1.p && (bool)self->elem2 && (bool)e1.p->unk08 && (bool)self->elem2->unk08 && (bool)self->thing) {
        return true;
    } else {
        return false;
    }
}
}   // namespace ns_Scaleform_Render_D3D1x_ShaderInterface_SetStaticShader

// @f4 0x14233c7e0
namespace ns_Scaleform_Render_D3D1x_ShaderInterface_SetTexture {
struct Object;
class Arg3;
struct Type2_1168;
struct Type3_20;

struct Object
{
	char pad00[0x1168];
	Type2_1168* p1168;
};

class Arg3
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
	virtual void V12(unsigned int, unsigned __int64);
};

struct Type2_1168
{
	char pad00[0x20];
	Type3_20* p20;
};

struct Type3_20
{
	short a0[1];
};

void Scaleform_Render_D3D1x_ShaderInterface_SetTexture(Object* apThis, void*, unsigned int auiArg2, Arg3* apArg3, unsigned __int64 auiArg4, unsigned int auiArg5)
{
	apArg3->V12(apThis->p1168->p20->a0[(unsigned __int64)((unsigned int)auiArg2) * 5] + (unsigned int)auiArg5, auiArg4);
}
}   // namespace ns_Scaleform_Render_D3D1x_ShaderInterface_SetTexture

// @f4 0x14233c810
namespace ns_Scaleform_Render_D3D1x_FragShader_Shutdown {
struct Allocator {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
};

struct Array {
    uint32_t size;
    Allocator* allocator;
};

void Scaleform_Render_D3D1x_FragShader_Shutdown(Array* array)
{
    if (array->allocator != 0)
        array->allocator->unk10();
    array->allocator = 0;
}
}   // namespace ns_Scaleform_Render_D3D1x_FragShader_Shutdown

// @f4 0x14233c840
namespace ns_Scaleform_Render_D3D1x_VertexShader_Shutdown {
class DispatchInterface_15 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};

void Scaleform_Render_D3D1x_VertexShader_Shutdown(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (value1 == 0) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = 0;
        return;
    }
    reinterpret_cast<DispatchInterface_15*>(value1)->Invoke();
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = 0;
    return;
}
}   // namespace ns_Scaleform_Render_D3D1x_VertexShader_Shutdown

// @f4 0x14233c890
namespace ns_Scaleform_Render_D3D1x_ShaderConstantRange_Update {
class DeviceContext {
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
    virtual void Unk09();
    virtual void Unk0a();
    virtual void Unk0b();
    virtual void Unk0c();
    virtual void Unk0d();
    virtual int32_t Map(void* resource, uint32_t subresource, uint32_t mapType, uint32_t flags, void* mapped);
};

struct Renderer {
    uint8_t unk00000[0x38690];
    DeviceContext* context;
};

void* Scaleform_Render_D3D1x_HAL_getNextConstantBuffer(Renderer* renderer);

struct MappedResource {
    void* data;
    uint32_t rowPitch;
    uint32_t depthPitch;
};

struct DynamicBuffer {
    void Scaleform_Render_D3D1x_ShaderConstantRange_Update(int32_t offset, int32_t count, int32_t firstSource);

    uint32_t* source;
    MappedResource mapped;
    void* resource;
    Renderer* renderer;
};

// Copies source values into the mapped buffer, mapping it on first use.
void DynamicBuffer::Scaleform_Render_D3D1x_ShaderConstantRange_Update(int32_t offset, int32_t count, int32_t firstSource) {
    if (offset < 0) {
        return;
    }
    if (!resource) {
        resource = Scaleform_Render_D3D1x_HAL_getNextConstantBuffer(renderer);
        renderer->context->Map(resource, 0, 4, 0, &mapped);
    }
    memcpy(static_cast<uint32_t*>(mapped.data) + static_cast<size_t>(offset) / 4, source + firstSource, count * sizeof(uint32_t));
}
}   // namespace ns_Scaleform_Render_D3D1x_ShaderConstantRange_Update

// @f4 0x14233c940
namespace ns_Scaleform_Render_PagedItemBuffer_ensureCountAvailable_MultiKeyCollection {
class DispatchInterface_58 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t, uint32_t) = 0;
};
class DispatchInterface_2c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t, uint32_t) = 0;
};

extern uint64_t Scaleform_Memory_pGlobalHeap;

void Scaleform_Render_PagedItemBuffer_ensureCountAvailable_MultiKeyCollection(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value1 != 0)) {
        const uint64_t value2 = Scaleform_Memory_pGlobalHeap;
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2);
        const uint64_t callResult1 = reinterpret_cast<DispatchInterface_2c*>(value2)->Invoke(arg1, 0x150, 0);
        *reinterpret_cast<uint64_t*>(arg1) = callResult1;
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult1;
        *reinterpret_cast<uint64_t*>(callResult1) = static_cast<uint64_t>(0);
        const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        *reinterpret_cast<uint32_t*>(value8 + 0x8) = 0;
        return;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x8);
    if (!((value2 + static_cast<uint32_t>(arg2)) <= 8)) {
        const uint64_t value3 = Scaleform_Memory_pGlobalHeap;
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3);
        const uint64_t callResult1 = reinterpret_cast<DispatchInterface_58*>(value3)->Invoke(arg1, 0x150, 0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult1;
        *reinterpret_cast<uint64_t*>(value1) = callResult1;
        const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        *reinterpret_cast<uint64_t*>(value8) = static_cast<uint64_t>(0);
        const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        *reinterpret_cast<uint32_t*>(value10 + 0x8) = 0;
        return;
    }
    return;
}
}   // namespace ns_Scaleform_Render_PagedItemBuffer_ensureCountAvailable_MultiKeyCollection

// @f4 0x14233c9c0
namespace ns_Scaleform_Render_PagedItemBuffer_ensureCountAvailable_VertexElement_32 {
struct Allocator
{
    virtual void  unk00();
    virtual void  unk01();
    virtual void  unk02();
    virtual void  unk03();
    virtual void  unk04();
    virtual void  unk05();
    virtual void  unk06();
    virtual void  unk07();
    virtual void  unk08();
    virtual void  unk09();
    virtual void  unk0A();
    virtual void  unk0B();
    virtual void  unk0C();
    virtual void  unk0D();
    virtual void* Allocate(void* owner, uint32_t size, uint32_t flags); // slot 14
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

// One block of the list: room for 0x20 items.
struct Block
{
    Block* next;  // 0x00
    uint32_t         count; // 0x08
    uint8_t          items[0x100];
};

struct BlockList
{
    void Scaleform_Render_PagedItemBuffer_ensureCountAvailable_VertexElement_32(uint32_t count);

    Block* first; // 0x00
    Block* last;  // 0x08
};

// Makes sure the last block has room for count more items, starting a new block when it does not.
void BlockList::Scaleform_Render_PagedItemBuffer_ensureCountAvailable_VertexElement_32(uint32_t count)
{
    Block* block = last;
    if (!block)
    {
        first = static_cast<Block*>(Scaleform_Memory_pGlobalHeap->Allocate(this, sizeof(Block), 0));
        last = first;
        last->next = NULL;
        last->count = 0;
        return;
    }
    else
    {
        if (block->count + count <= 0x20)
        {
            return;
        }
        last = static_cast<Block*>(Scaleform_Memory_pGlobalHeap->Allocate(this, sizeof(Block), 0));
        block->next = last;
    }
    last->next = NULL;
    last->count = 0;
}
}   // namespace ns_Scaleform_Render_PagedItemBuffer_ensureCountAvailable_VertexElement_32

// @f4 0x14233ca40
namespace ns_Scaleform_HashSetBase_setRawCapacity_SourceFormatHash {
struct AllocInfo {
    uint32_t StatId;
};

struct MemoryHeap {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void* Alloc(uintptr_t size, const AllocInfo* info);
    virtual void v11();
    virtual void Free(void* ptr);
    virtual void v13();
    virtual void* AllocAutoHeap(const void* thisPtr, uintptr_t size, const AllocInfo* info);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern uint8_t Scaleform_Alg_UpperBit(uintptr_t v);

struct Val { uint8_t First[0x10]; uint8_t Second[0x18]; };
__forceinline uintptr_t SdbmHash(const uint8_t* p) {
    uintptr_t h = 5381;
    uintptr_t sz = 16;
    while (sz) {
        sz--;
        h = (h * 65599) + p[sz];
    }
    return h;
}

struct Entry {
    intptr_t NextInChain;
    uintptr_t CachedHash;
    Val Value;

    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline void Clear() {

        NextInChain = -2;
    }
};

struct TableType {
    uintptr_t EntryCount;
    uintptr_t SizeMask;
};

struct HashSetBase {
    TableType* pTable;

    __forceinline Entry& E(uintptr_t index) {
        return *(((Entry*)(pTable + 1)) + index);
    }
    void setRawCapacity(void* pmemAddr, uintptr_t newSize);
};

extern void Scaleform_HashSetBase_Clear_SourceFormatHash(HashSetBase* self);
extern void Scaleform_HashSetBase_add_HashNode_Render_SourceFormatHash_D3D1x_Shader(HashSetBase* self, void* pmemAddr, const Val& key, uintptr_t hashValue);

// src: PC_PDB_2019 0x14233ca40
void HashSetBase::setRawCapacity(void* pmemAddr, uintptr_t newSize) {
    if (newSize == 0) {
        Scaleform_HashSetBase_Clear_SourceFormatHash(this);
        return;
    }
    if (newSize < 8) {
        newSize = 8;
    } else {
        newSize = ((uintptr_t)1) << (Scaleform_Alg_UpperBit(newSize - 1) + 1);
    }

    HashSetBase newHash;
    newHash.pTable = 0;
    AllocInfo info;
    info.StatId = 2u;
    newHash.pTable = (TableType*)Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pmemAddr, sizeof(TableType) + sizeof(Entry) * newSize, &info);
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    for (uintptr_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }

    if (pTable) {
        for (uintptr_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            Entry* e = &E(i);
            if (!e->IsEmpty()) {
                uintptr_t hashValue = SdbmHash(e->Value.First);
                Scaleform_HashSetBase_add_HashNode_Render_SourceFormatHash_D3D1x_Shader(&newHash, pmemAddr, e->Value, hashValue);
                e->Clear();
            }
        }
        Scaleform_Memory_pGlobalHeap->Free(pTable);
    }
    pTable = newHash.pTable;
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_SourceFormatHash

// @f4 0x142b24a90
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_D3D1x_Shader {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Scaleform_Render_Matrix3x4_float_Identity;

// Sets the global matrix to identity.
void init_Scaleform_Render_Matrix3x4_float_Identity_D3D1x_Shader()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_D3D1x_Shader
