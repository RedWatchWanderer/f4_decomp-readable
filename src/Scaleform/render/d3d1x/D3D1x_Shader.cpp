// Functions of Scaleform/render/d3d1x/D3D1x_Shader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <string.h>

// @f4 0x14233a030
namespace ns_Scaleform_HashSetBase_GetAlt_Scaleform_Render_SourceFormatHash {
// Finds the record for the argument.  src: reasoned name
extern "C" long long Scaleform_HashSetBase_findIndexAlt_Scaleform_Render_SourceFormatHash(void* aSelf, void* a2);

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
Entry* Scaleform_HashSetBase_GetAlt_Scaleform_Render_SourceFormatHash(Self* self, void* a2)
{
    long long index = Scaleform_HashSetBase_findIndexAlt_Scaleform_Render_SourceFormatHash(self, a2);
    if (index >= 0)
        return (Entry*)((char*)self->m_pArray + 0x20 + index * 0x38);
    return NULL;
}
}   // namespace ns_Scaleform_HashSetBase_GetAlt_Scaleform_Render_SourceFormatHash

// @f4 0x14233a070
namespace ns_Scaleform_HashSetBase_Set_D3D1x_Shader {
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
int64_t Scaleform_HashSetBase_findIndexCore_D3D1x_Shader(void** containerPtr, KeyData** keyPtr, uint64_t index);
extern void Scaleform_HashSetBase_add_D3D1x_Shader_2(Map* map, void* context, Source* source, uint64_t hash);

void Scaleform_HashSetBase_Set_D3D1x_Shader(Map* map, void* context, Source* source, Tag)
{
    uint64_t index = 16;
    Key* key = (&source->key)[0];
    uint64_t hash = 0x1505;
    do {
        hash = hash * 0x1003f + key->bytes[--index];
    } while (0 != index);

    Table* table = (&map->table)[0];
    if (table != 0) {
        int64_t slot = Scaleform_HashSetBase_findIndexCore_D3D1x_Shader((void**)map, (KeyData**)source, hash & table->mask);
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
    Scaleform_HashSetBase_add_D3D1x_Shader_2(map, context, source, hash);
}
}   // namespace ns_Scaleform_HashSetBase_Set_D3D1x_Shader

// @f4 0x14233a140
namespace ns_Scaleform_HashSetBase_add_D3D1x_Shader {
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

void Scaleform_HashSetBase_CheckExpand_D3D1x_Shader(HashTable* table);

void Scaleform_HashSetBase_add_D3D1x_Shader(HashTable* table, void* unused, const HashValue* value, uint64_t index)
{
    Scaleform_HashSetBase_CheckExpand_D3D1x_Shader(table);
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
}   // namespace ns_Scaleform_HashSetBase_add_D3D1x_Shader

// @f4 0x14233a300
namespace ns_Scaleform_HashSetBase_add_D3D1x_Shader_2 {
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

void Scaleform_HashSetBase_setRawCapacity_D3D1x_Shader(ChainTable* map, void* context, uint64_t size);

void Scaleform_HashSetBase_add_D3D1x_Shader_2(ChainTable* map, void* context, const InsertArgs* args, uint64_t hash)
{
    SlotTable* t = map->table;
    if (!t)
        Scaleform_HashSetBase_setRawCapacity_D3D1x_Shader(map, context, 8);
    else if (t->count * 5 > t->mask * 4 + 4)
        Scaleform_HashSetBase_setRawCapacity_D3D1x_Shader(map, context, t->mask * 2 + 2);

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
}   // namespace ns_Scaleform_HashSetBase_add_D3D1x_Shader_2

// @f4 0x14233a510
namespace ns_Scaleform_HashSetBase_findIndexAlt_Scaleform_Render_SourceFormatHash {
struct Key
{
    bool operator==(const Key& other) const { return other.a == a && other.c == c && other.b == b; }

    uint32_t a;         // 0x00
    uint32_t b;         // 0x04
    uint64_t c;         // 0x08
};

// Scaleform FixedSizeHash<C>: sdbm hash over the key's bytes.
struct FixedSizeHash_14233a510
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

    int64_t Scaleform_HashSetBase_findIndexAlt_Scaleform_Render_SourceFormatHash(const Key& key) const;

    TableType* pTable;
};

int64_t HashSet::Scaleform_HashSetBase_findIndexAlt_Scaleform_Render_SourceFormatHash(const Key& key) const
{
    if (pTable == 0)
        return -1;
    uint64_t hashValue = FixedSizeHash_14233a510()(key) & pTable->sizeMask;
    return findIndexCore(key, hashValue);
}
}   // namespace ns_Scaleform_HashSetBase_findIndexAlt_Scaleform_Render_SourceFormatHash

// @f4 0x14233a5c0
namespace ns_Scaleform_HashSetBase_findIndexCore_D3D1x_Shader {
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

int64_t Scaleform_HashSetBase_findIndexCore_D3D1x_Shader(void** containerPtr, KeyData** keyPtr, uint64_t index)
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
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_D3D1x_Shader

// @f4 0x14233a630
namespace ns_Scaleform_HashSetBase_findIndexCore_Scaleform_Render_SourceFormatHash_u_int64 {
int64_t Scaleform_HashSetBase_findIndexCore_Scaleform_Render_SourceFormatHash_u_int64(int64_t *argument1,int *argument2,int64_t argument3)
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
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_Scaleform_Render_SourceFormatHash_u_int64

// @f4 0x14233a6a0
namespace ns_Scaleform_Hash_ctor_D3D1x_Shader {
struct Pointer {
    void* ptr;
};

Pointer* Scaleform_Hash_ctor_D3D1x_Shader(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_Scaleform_Hash_ctor_D3D1x_Shader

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
namespace ns_Scaleform_HashNode_ctor_D3D1x_Shader_2 {
uint64_t Scaleform_HashNode_ctor_D3D1x_Shader_2(uint64_t arg1, uint64_t arg2)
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
}   // namespace ns_Scaleform_HashNode_ctor_D3D1x_Shader_2

// @f4 0x14233a720
namespace ns_Scaleform_HashSet_ctor_D3D1x_Shader {
struct Pointer {
    void* ptr;
};

Pointer* Scaleform_HashSet_ctor_D3D1x_Shader(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_Scaleform_HashSet_ctor_D3D1x_Shader

// @f4 0x14233a730
namespace ns_Scaleform_HashSetBase_ctor_D3D1x_Shader {
struct Pointer {
    void* ptr;
};

Pointer* Scaleform_HashSetBase_ctor_D3D1x_Shader(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_Scaleform_HashSetBase_ctor_D3D1x_Shader

// @f4 0x14233a740
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_D3D1x_Shader {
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

Object* Scaleform_HashsetCachedNodeEntry_ctor_D3D1x_Shader(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2)
{
	apThis->u0 = auiArg2;
	apThis->u10 = apArg1->u0;
	apThis->u18 = apArg1->u8;
	apThis->u20 = apArg1->u10;
	apThis->u28 = apArg1->u18;
	apThis->u30 = apArg1->u20;
	return apThis;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_D3D1x_Shader

// @f4 0x14233a770
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_D3D1x_Shader_2 {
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

extern "C" Src* Scaleform_HashsetCachedNodeEntry_ctor_D3D1x_Shader_2(Src* self, Arg* arg, uint64_t value)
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
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_D3D1x_Shader_2

// @f4 0x14233a7b0
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_D3D1x_Shader_3 {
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

Object* Scaleform_HashsetCachedNodeEntry_ctor_D3D1x_Shader_3(Object* apThis, Arg1* apArg1)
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
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_D3D1x_Shader_3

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

// @f4 0x14233a970
namespace ns_Scaleform_Render_D3D1x_ShaderManager_ctor {
struct PoolOwner;

extern const void* Scaleform_Render_D3D1x_ShaderManager_vftable[];

// Slot links of a pooled entry.
struct PoolSlot {
    void* first;
    void* last;
    uint8_t payload[0x68];

    PoolSlot() : first(0), last(0) {}
};

struct SequencedPoolSlot {
    uint64_t sequence;
    PoolSlot slot;
};

struct PoolList {
    void* head;
    void* tail;
    PoolList() : head(0), tail(0) {}
};
struct PoolLink {
    void* next;
    PoolLink() : next(0) {}
};
struct PoolHeader {
    const void* const* dispatch;
    PoolList pending;
    PoolList active;
    PoolOwner* owner;
    PoolLink recycled;

    PoolHeader(PoolOwner* poolOwner) : owner(poolOwner) { dispatch = Scaleform_Render_D3D1x_ShaderManager_vftable; }
};

struct SlotPool : PoolHeader {
    SequencedPoolSlot large[0x507];
    PoolSlot small[0x1fb];
    void* current;
    uint32_t activeCount;

    SlotPool(PoolOwner* poolOwner);
};

SlotPool::SlotPool(PoolOwner* poolOwner) : PoolHeader(poolOwner) {
    current = 0;
    activeCount = 0;
    memset(small, 0, sizeof(small));
    memset(large, 0, sizeof(large));
}
}   // namespace ns_Scaleform_Render_D3D1x_ShaderManager_ctor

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
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_D3D1x_Shader {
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

void* Scaleform_RefCountBase_scalar_deleting_dtor_D3D1x_Shader(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_D3D1x_Shader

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
namespace ns_Scaleform_Hash_Set_D3D1x_Shader {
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

    void Scaleform_HashSetBase_Set_D3D1x_Shader(void* memAddr, const HashNodeRef& node);
};

// Hash map wrapper around the node set.
struct HashMap16
{
    HashNodeSet nodes;

    void Scaleform_Hash_Set_D3D1x_Shader(const HashKey16& key, const HashValue24& value);
};

// Adds the pair or replaces the value stored for the key.
void HashMap16::Scaleform_Hash_Set_D3D1x_Shader(const HashKey16& key, const HashValue24& value)
{
    HashNodeRef node = {&key, &value};
    nodes.Scaleform_HashSetBase_Set_D3D1x_Shader(&nodes, node);
}
}   // namespace ns_Scaleform_Hash_Set_D3D1x_Shader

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
namespace ns_Scaleform_Render_PagedItemBuffer_ensureCountAvailable_D3D1x_Shader {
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

void Scaleform_Render_PagedItemBuffer_ensureCountAvailable_D3D1x_Shader(uint64_t arg1, uint64_t arg2)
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
}   // namespace ns_Scaleform_Render_PagedItemBuffer_ensureCountAvailable_D3D1x_Shader

// @f4 0x14233c9c0
namespace ns_Scaleform_Render_PagedItemBuffer_ensureCountAvailable_D3D1x_Shader_2 {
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
    void Scaleform_Render_PagedItemBuffer_ensureCountAvailable_D3D1x_Shader_2(uint32_t count);

    Block* first; // 0x00
    Block* last;  // 0x08
};

// Makes sure the last block has room for count more items, starting a new block when it does not.
void BlockList::Scaleform_Render_PagedItemBuffer_ensureCountAvailable_D3D1x_Shader_2(uint32_t count)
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
}   // namespace ns_Scaleform_Render_PagedItemBuffer_ensureCountAvailable_D3D1x_Shader_2

// @f4 0x14233ca40
namespace ns_Scaleform_HashSetBase_setRawCapacity_D3D1x_Shader {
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

extern void Scaleform_HashSetBase_Clear_D3D1x_Shader(HashSetBase* self);
extern void Scaleform_HashSetBase_add_D3D1x_Shader(HashSetBase* self, void* pmemAddr, const Val& key, uintptr_t hashValue);

// src: PC_PDB_2019 0x14233ca40
void HashSetBase::setRawCapacity(void* pmemAddr, uintptr_t newSize) {
    if (newSize == 0) {
        Scaleform_HashSetBase_Clear_D3D1x_Shader(this);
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
                Scaleform_HashSetBase_add_D3D1x_Shader(&newHash, pmemAddr, e->Value, hashValue);
                e->Clear();
            }
        }
        Scaleform_Memory_pGlobalHeap->Free(pTable);
    }
    pTable = newHash.pTable;
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_D3D1x_Shader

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
