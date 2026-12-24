// Functions of bsmain/BSStream in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>

// @f4 0x141cdfb40
namespace ns_BSStream_ObjectRefRec {
namespace BSCRC32 {
    enum ForceCaseMode { kNoForceCase };
    unsigned int GenerateCRC(unsigned int& result, const char* __restrict text,
                             ForceCaseMode mode, unsigned int seed);
}

struct NiRTTI {
    const char* name;
    const NiRTTI* base;
};

extern "C" const NiRTTI NiAVObject_ms_RTTI; // NiAVObject

class NiNode;
class NiAVObject;

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiAVObject* AsAVObject();
    virtual NiNode* AsNode();

    static NiObject* DynamicCast(const NiRTTI* type, const NiObject* object)
    {
        if (!object)
            return 0;
        return object->IsKindOf(type) ? const_cast<NiObject*>(object) : 0;
    }

    bool IsKindOf(const NiRTTI* type) const
    {
        for (const NiRTTI* current = GetRTTI(); current; current = current->base) {
            if (current == type)
                return true;
        }
        return false;
    }
};

class NiTimeController;
class NiExtraDataContainer;

class NiObjectNET : public NiObject {
public:
    const BSFixedString& GetName() const { return m_kName; }
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};

class NiAVObject : public NiObjectNET {
public:
    unsigned char pad_0028[0x128 - sizeof(NiObjectNET)];
};

class NiNode : public NiAVObject {
public:
    NiPointer<NiAVObject>* children;
    unsigned short capacity;
    unsigned short childCount;
};

template <class Key, class Value, class Policy>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {
    static unsigned int Hash(const Key& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, BSCRC32::kNoForceCase, 0);
        return hash;
    }
};

template <class Entry>
struct BSTScatterTableHeapAllocator {
    Entry* entries;
};

template <class Key, class Value, class Policy, class HashPolicy, class Allocator, unsigned int InitialSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Policy> Entry;
    typedef HashPolicy Hasher;
    typedef Allocator Storage;
};

template <class Traits>
struct BSTScatterTableKernel {
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {};

    template <class Functor>
    bool SetAt(Entry* entries, unsigned int hash, const Key& key, const Value& value, Functor& onPrevious);

    unsigned int pad_0000;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    Entry* sentinel;
    unsigned char pad_0018[8];
    typename Traits::Storage storage;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::Entry Entry;
    typedef typename Traits::Hasher Hasher;
public:
    bool Contains(const Key& key) const
    {
        unsigned int hash = Hasher::Hash(key);
        Entry* entries = storage.entries;
        if (entries) {
            Entry* entry = &entries[(capacity - 1) & hash];
            if (entry && entry->next) {
                do {
                    if (entry->key == key)
                        return true;
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return false;
    }

    void Insert(const Key& key, const Value& value)
    {
        typename Kernel::NoOpPreviousValueFunctor onPrevious;
        unsigned int hash = Hasher::Hash(key);
        while (!SetAt(storage.entries, hash, key, value, onPrevious))
            Rehash();
    }

    // Q14: Keep the removal path inline with the name lookup.
    __forceinline void Remove(const Key& key)
    {
        unsigned int hash = Hasher::Hash(key);
        Entry* entries = storage.entries;
        if (!entries)
            return;
        Entry* entry = &entries[(capacity - 1) & hash];
        if (!entry->next)
            return;

        Entry* previous = 0;
        do {
            if (entry->key == key) {
                Entry* next = entry->next;
                if (next == sentinel) {
                    if (previous)
                        previous->next = sentinel;
                    entry->next = 0;
                } else {
                    entry->next = 0;
                    memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
                    unsigned char* p=(unsigned char*)&next->next; *p++=0; *p++=0; *p++=0; *p++=0; *p++=0; *p++=0; *p++=0; *p++=0;
                }
                ++freeCount;
                return;
            }
            previous = entry;
            entry = entry->next;
        } while (entry != sentinel);
    }

private:
    void Rehash();
};

class BSStreamObjectRefMap {
public:
    struct KVSPol {};
    typedef BSTScatterTableEntry<const char*, NiObjectNET*, KVSPol> Entry;
    typedef BSTScatterTableTraits<const char*, NiObjectNET*, KVSPol,
            BSTScatterTableDefaultHashPolicy<const char*>,
            BSTScatterTableHeapAllocator<Entry>, 8> Traits;

    virtual ~BSStreamObjectRefMap();
    BSTScatterTableBase<Traits> objects;
};

class BSNodeReferences;
class BSStream {
public:
    void ObjectRefRec(NiObjectNET* apObject, unsigned int aiLevels);
    unsigned char pad_0000[0x6f8];
    BSStreamObjectRefMap* pObjectRefMap;
    NiPointer<BSNodeReferences> spNodeReferences;
};

// src: PC_PDB_2019 0x141cdfb40
void BSStream::ObjectRefRec(NiObjectNET* apObject, unsigned int aiLevels)
{
    // Q14: Keep the node pointer separate from the value passed to the table by reference.
    NiObjectNET* original = apObject;
    if (!pObjectRefMap)
        return;

    if (original->GetName().QString()) {
        if (aiLevels & 0x80) {
            if (!pObjectRefMap->objects.Contains(original->GetName().QString()))
                pObjectRefMap->objects.Insert(original->GetName().QString(), apObject);
        } else {
            pObjectRefMap->objects.Remove(original->GetName().QString());
        }
    }

    // Only scene nodes can contribute child references.
    if (aiLevels & 0x1f) {
        NiAVObject* avObject = static_cast<NiAVObject*>(NiObject::DynamicCast(&NiAVObject_ms_RTTI, original));
        if (avObject) {
            NiNode* node = original->AsNode();
            if (node && (aiLevels & 1)) {
                unsigned int i = node->childCount;
                while (i) {
                    NiAVObject* child = node->children[--i];
                    if (child && (!(aiLevels & 3) || child->AsNode()))
                        ObjectRefRec(child, aiLevels);
                }
            }
        }
    }
}
}   // namespace ns_BSStream_ObjectRefRec

// @f4 0x141cdfdf0
namespace ns_BSStream_FreeAllObjects {
// The object being reset; its spin lock sits at +0x3a8.
struct Self
{
    unsigned char pad3a8[0x3a8];
    BSSpinLock field3a8;      // 0x3a8
};

extern "C" void NiStream_RemoveAllObjects(void* self);
extern "C" void NiStream_FreeLoadData(void* self);

// Resets the sub-object, clears the lock and tears the rest down.
extern "C" void BSStream_FreeAllObjects(Self* self)
{
    NiStream_RemoveAllObjects(self);
    memset(&self->field3a8, 0, sizeof(self->field3a8));
    NiStream_FreeLoadData(self);
}
}   // namespace ns_BSStream_FreeAllObjects

// @f4 0x141cdfe20
namespace ns_BSStream_Load_char_NiBinaryStream {
struct NiBinaryStream {
    virtual ~NiBinaryStream() throw();
};

NiBinaryStream* NiFile_GetFile(const char* apName, int aeMode, uint32_t auiFlags) throw();
void NiStandardizeFilePath_char(char* apPath) throw();

struct NiStream {
    virtual bool Load(NiBinaryStream* apStream) throw();
    uint8_t pad8[0x200];
    char m_acFileName[0x104];
};

struct BSStream : NiStream {
    bool BSStream_Load_char_NiBinaryStream(const char* apFileName, NiBinaryStream* apStream);
};

struct OwnedStream {
    NiBinaryStream* p;
    OwnedStream() : p(0) {}
    ~OwnedStream() throw() {
        if (p) {
            delete p;
        }
    }
};

bool BSStream::BSStream_Load_char_NiBinaryStream(const char* apFileName, NiBinaryStream* apStream)
{
    OwnedStream pOwnedStream;
    if (!apStream)
    {
        apStream = NiFile_GetFile(apFileName, 0, 0x2800);
        if (apStream)
        {
            pOwnedStream.p = apStream;
        }
    }
    bool result = false;
    if (apStream)
    {
        if (apFileName)
        {
            strcpy_s(m_acFileName, 0x104, apFileName);
            NiStandardizeFilePath_char(m_acFileName);
        }
        result = NiStream::Load(apStream);
    }
    return result;
}
}   // namespace ns_BSStream_Load_char_NiBinaryStream

// @f4 0x141cdfee0
namespace ns_BSStream_Load_char {
void BSStream_Load_char_NiBinaryStream(void*, void*, int);

void BSStream_Load_char(void* apArg1, void* apArg2)
{
    BSStream_Load_char_NiBinaryStream(apArg1, apArg2, 0);
}
}   // namespace ns_BSStream_Load_char

// @f4 0x141cdfef0
namespace ns_BSStream_Save_char {
// A data source that can be deleted through its virtual destructor.
class Source {
public:
    virtual ~Source() throw();
};

Source* NiFile_GetFile(const char* name, int mode, int flags) throw();

// Owns a source and deletes it when it goes out of scope.
struct SourceHolder {
    SourceHolder(Source* source) throw() : source(source) {}
    ~SourceHolder() throw() { delete source; }

    Source* source;
};

// src: RTTI
class BSStream {
public:
    virtual void Unk00() throw();
    virtual void Unk01() throw();
    virtual void Unk02() throw();
    virtual void Unk03() throw();
    virtual void Unk04() throw();
    virtual void Unk05() throw();
    virtual bool Save(const char* name) throw();

    bool NiStream_Save_NiBinaryStream(Source* source) throw();
};

// Opens the named source and reads from it; the source is closed on the way out.
bool BSStream::Save(const char* name) throw()
{
    SourceHolder holder(NiFile_GetFile(name, 1, 0x2800));
    if (holder.source) {
        return NiStream_Save_NiBinaryStream(holder.source);
    }
    return false;
}
}   // namespace ns_BSStream_Save_char

// @f4 0x141ce1060
namespace ns_BSTScatterTableBase_SetAtImpl_BSStream {
struct Owner {
    uint8_t unk00[0x20];
    void* unk20;
};

void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* out, void* source, uint32_t zero1, uint32_t zero2);
bool BSTScatterTableKernel_SetAt_BSStream(Owner* owner, void* unk20, uint32_t count, void* source, void* arg1, void* arg2);
void BSTScatterTableBase_Rehash_BSStream(Owner* owner);

void BSTScatterTableBase_SetAtImpl_BSStream(Owner* owner, void* source, void* arg1, void* arg2)
{
    uint32_t count;
    uint32_t* out = &count;
    BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(out, *(void**)source, 0, 0);

    const uint32_t total = count;
    void* unk = owner->unk20;
    bool ok = BSTScatterTableKernel_SetAt_BSStream(owner, unk, total, source, arg1, arg2);

    for (;;)
    {
        if (ok)
            return;

        BSTScatterTableBase_Rehash_BSStream(owner);
        ok = BSTScatterTableKernel_SetAt_BSStream(owner, owner->unk20, total, source, arg1, arg2);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSStream

// @f4 0x141ce1100
namespace ns_BSTScatterTableEntry_char_NiObjectNET_BSStreamObjectRefMap_KVSPol_ctor {
struct Source
{
    uint8_t unk00[0x10];
    uint8_t name[8]; // 0x10
};

void* BSFixedString_QString(const void* name);

struct Entry
{
    Entry* BSTScatterTableEntry_char_NiObjectNET_BSStreamObjectRefMap_KVSPol_ctor(void* owner, void* unused, Source* source); // constructor

    void*             name;   // 0x00
    Source* source; // 0x08
    void*             owner;  // 0x10
};

Entry* Entry::BSTScatterTableEntry_char_NiObjectNET_BSStreamObjectRefMap_KVSPol_ctor(void* o, void* unused, Source* s)
{
    name = BSFixedString_QString(s->name);
    source = s;
    owner = o;
    return this;
}
}   // namespace ns_BSTScatterTableEntry_char_NiObjectNET_BSStreamObjectRefMap_KVSPol_ctor

// @f4 0x141ce1150
namespace ns_BSStreamObjectRefMap_KVSPol_char_NiObjectNET_ctor {
// Resolves the value stored in the sub-object.  src: reasoned name
extern "C" void* BSFixedString_QString(void* aSub);

// The owner of the sub-object.  src: reasoned name
struct Owner
{
    char pad000[0x10];
    char m_sub[0x10];  // 0x10
};

// The two-word result.  src: reasoned name
struct Result
{
    void* m_p0;  // 0x00
    void* m_p8;  // 0x08
};

// Resolves the value and fills the result.
// src: reasoned name
Result* BSStreamObjectRefMap_KVSPol_char_NiObjectNET_ctor(Result* result, void* a2, Owner* a3)
{
    void* value = BSFixedString_QString(a3->m_sub);
    result->m_p0 = value;
    result->m_p8 = a3;
    return result;
}
}   // namespace ns_BSStreamObjectRefMap_KVSPol_char_NiObjectNET_ctor

// @f4 0x141ce1190
namespace ns_NiTArray_NiAVObject_NiTMallocInterface_NiAVObject_ctor {
// NiTArray<NiAVObject*, NiTMallocInterface<NiAVObject*>> (Gamebryo array of 8-byte NiAVObject* elements: base, max size, size, used size, grow-by).  src: RTTI
struct NiTArray_NiAVObject {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtable of NiTArray<NiAVObject*, NiTMallocInterface<NiAVObject*>> (src: RTTI)
extern const void* const NiTArray_NiAVObject_NiTMallocInterface_NiAVObject_vftable[];
// NiTMallocInterface allocation
void* NiMalloc_u_int64(size_t bytes);

// src: RTTI: constructor of NiTArray<NiAVObject*, NiTMallocInterface<NiAVObject*>>(maxSize, growBy)
NiTArray_NiAVObject* ConstructNiTArray_NiAVObject(NiTArray_NiAVObject* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = NiTArray_NiAVObject_NiTMallocInterface_NiAVObject_vftable;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)NiMalloc_u_int64(sizeof(void*) * maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    return array;
}
}   // namespace ns_NiTArray_NiAVObject_NiTMallocInterface_NiAVObject_ctor

// @f4 0x141ce11e0
namespace ns_NiTPrimitiveArray_NiAVObject_ctor {
// NiTPrimitiveArray<NiAVObject*>, a NiTArray<NiAVObject*, NiTMallocInterface<NiAVObject*>> (Gamebryo array of 8-byte elements: base, max size, size, used size,
// grow-by).  src: RTTI
struct NiTPrimitiveArray_NiAVObject {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtables of the NiTArray<NiAVObject*, NiTMallocInterface<NiAVObject*>> base and of NiTPrimitiveArray<NiAVObject*> (src: RTTI)
extern const void* const NiTArray_NiAVObject_NiTMallocInterface_NiAVObject_vftable[];
extern const void* const NiTPrimitiveArray_NiAVObject_vftable[];
// NiTMallocInterface allocation
void* NiMalloc_u_int64(size_t bytes);

// src: RTTI: constructor of NiTPrimitiveArray<NiAVObject*>(maxSize, growBy) (base constructor inlined)
NiTPrimitiveArray_NiAVObject* ConstructNiTPrimitiveArray_NiAVObject(NiTPrimitiveArray_NiAVObject* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = NiTArray_NiAVObject_NiTMallocInterface_NiAVObject_vftable;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)NiMalloc_u_int64(sizeof(void*) * maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    array->vtable = NiTPrimitiveArray_NiAVObject_vftable;
    return array;
}
}   // namespace ns_NiTPrimitiveArray_NiAVObject_ctor

// @f4 0x141ce1250
namespace ns_BSNodeReferences_ctor {
struct NiAVObject;
struct NodeReferences;

extern const void* const BSNodeReferences_vftable[];
extern const void* const NiTPrimitiveArray_NiAVObject_vftable[];
void NiObject_ctor(NodeReferences* references);

struct NodeArray
{
    const void* dispatch;
    NiAVObject** nodes;
    uint16_t capacity;
    uint16_t endIndex;
    uint16_t count;
    uint16_t growth;

    void Initialize()
    {
        dispatch = NiTPrimitiveArray_NiAVObject_vftable;
        capacity = 0;
        endIndex = 0;
        count = 0;
        growth = 1;
        nodes = 0;
    }
};

struct NodeReferences
{
    const void* dispatch;
    uint32_t referenceCount;
    NodeArray array;

    NodeReferences* BSNodeReferences_ctor();
};

NodeReferences* NodeReferences::BSNodeReferences_ctor()
{
    NiObject_ctor(this);
    dispatch = BSNodeReferences_vftable;
    array.Initialize();
    return this;
}
}   // namespace ns_BSNodeReferences_ctor

// @f4 0x141ce1290
namespace ns_BSReference_ctor_char {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned __int64 u10;
};

extern void* BSReference_vftable[];
void NiObject_ctor();
void BSReference_SetName(Object*, unsigned __int64);

Object* BSReference_ctor_char(Object* apThis, unsigned __int64 auiArg1)
{
	NiObject_ctor();
	apThis->pVtable = BSReference_vftable;
	apThis->u10 = 0;
	BSReference_SetName(apThis, auiArg1);
	return apThis;
}
}   // namespace ns_BSReference_ctor_char

// @f4 0x141ce1330
namespace ns_BSNodeReferences_dtor {
extern void NiFree_void(void* memory);
extern long NiRefObject_ms_uiObjects;

extern void* BSNodeReferences_vftable;
extern void* NiTArray_NiAVObject_NiTMallocInterface_NiAVObject_vftable;
extern void* NiRefObject_vftable;

struct NodeReferences {
    void* vtable;
    uint8_t unk08[0x8];
    void* arrayVtable;
    void** array;
    uint16_t unk20;
    uint16_t count;
    uint16_t unk24;
};

void BSNodeReferences_dtor(NodeReferences* object)
{
    object->vtable = &BSNodeReferences_vftable;

    uint16_t index = 0;
    while (index < object->count) {
        object->array[index] = 0;
        ++index;
    }

    (&object->count)[0] = 0;
    object->unk24 = 0;

    void** array = object->array;
    object->arrayVtable = &NiTArray_NiAVObject_NiTMallocInterface_NiAVObject_vftable;
    NiFree_void(array);

    object->vtable = &NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
}
}   // namespace ns_BSNodeReferences_dtor

// @f4 0x141ce13a0
namespace ns_BSReference_dtor {
extern "C" void* BSReference_vftable;
extern "C" void* NiRefObject_vftable;
extern "C" void BSReference_SetName(void* self, int32_t arg);
extern "C" volatile long NiRefObject_ms_uiObjects;

extern "C" void BSReference_dtor(void* self)
{
    *reinterpret_cast<void**>(self) = &BSReference_vftable;
    BSReference_SetName(self, 0);
    *reinterpret_cast<void**>(self) = &NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
}
}   // namespace ns_BSReference_dtor

// @f4 0x141ce13e0
namespace ns_BSTSmartPointer_NiBinaryStream_BSTSmartPointerAutoPtr_operator_assign {
class DispatchInterface_21 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t BSTSmartPointer_NiBinaryStream_BSTSmartPointerAutoPtr_operator_assign(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    if (arg2 == value1) {
        return arg1;
    }
    *reinterpret_cast<uint64_t*>(arg1) = arg2;
    if (value1 == 0) {
        return arg1;
    }
    reinterpret_cast<DispatchInterface_21*>(value1)->Invoke(1);
    return arg1;
}
}   // namespace ns_BSTSmartPointer_NiBinaryStream_BSTSmartPointerAutoPtr_operator_assign

// @f4 0x141ce1410
namespace ns_NiPointer_BSNodeReferences_operator_assign {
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
RefCell42a* NiPointer_BSNodeReferences_operator_assign(RefCell42a* self, RefCounted42a* next)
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
}   // namespace ns_NiPointer_BSNodeReferences_operator_assign

// @f4 0x141ce1450
namespace ns_NiPointer_BSReference_operator_assign {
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
RefCell42a* NiPointer_BSReference_operator_assign(RefCell42a* self, RefCounted42a* next)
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
}   // namespace ns_NiPointer_BSReference_operator_assign

// @f4 0x141ce1500
namespace ns_NiTArray_NiAVObject_NiTMallocInterface_NiAVObject_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t NiTArray_NiAVObject_NiTMallocInterface_NiAVObject_vftable[];
void NiFree_void(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* NiTArray_NiAVObject_NiTMallocInterface_NiAVObject_scalar_deleting_dtor(void** self, uint32_t flags) {
    self[0] = NiTArray_NiAVObject_NiTMallocInterface_NiAVObject_vftable;
    NiFree_void(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_NiTArray_NiAVObject_NiTMallocInterface_NiAVObject_scalar_deleting_dtor

// @f4 0x141ce1570
namespace ns_NiTPrimitiveArray_NiAVObject_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t NiTArray_NiAVObject_NiTMallocInterface_NiAVObject_vftable[];
void NiFree_void(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* NiTPrimitiveArray_NiAVObject_scalar_deleting_dtor(void** self, uint32_t flags) {
    self[0] = NiTArray_NiAVObject_NiTMallocInterface_NiAVObject_vftable;
    NiFree_void(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_NiTPrimitiveArray_NiAVObject_scalar_deleting_dtor

// @f4 0x141ce15e0
namespace ns_BSNodeReferences_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSNodeReferences_dtor(void*, int);

void* BSNodeReferences_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSNodeReferences_dtor(apArg1, apArg2);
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
}   // namespace ns_BSNodeReferences_scalar_deleting_dtor

// @f4 0x141ce1640
namespace ns_BSReference_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};


extern int MemoryManager_Instance_uiinitFence;
extern int NiRefObject_ms_uiObjects;
extern unsigned char NiRefObject_vftable[];
extern unsigned char BSReference_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, Object*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSReference_SetName(Object*, int);

Object* BSReference_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = BSReference_vftable;
    BSReference_SetName(apArg1, 0);
    apArg1->m0 = NiRefObject_vftable;
    _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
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
}   // namespace ns_BSReference_scalar_deleting_dtor

// @f4 0x141ce16f0
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSStream {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSStream(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSStream

// @f4 0x141ce1760
namespace ns_BSTScatterTableKernel_ConstructEntry_BSStream {
void* BSFixedString_QString(void* object);

struct PairHolder
{
    void* unk00;
    void* unk08;
    void* unk10;
};

void BSTScatterTableKernel_ConstructEntry_BSStream(PairHolder* holder, void* first, void* unused, void** source)
{
    if (holder == 0)
        return;
    void* object = *source;
    void* result = BSFixedString_QString((char*)object + 0x10);
    holder->unk08 = object;
    holder->unk10 = first;
    holder->unk00 = result;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BSStream

// @f4 0x141ce17d0
namespace ns_BSTScatterTableKernel_GetAt_BSStream_2 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSStream_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSStream_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSStream_2

// @f4 0x141ce1830
namespace ns_BSTScatterTableBase_GetAtImpl_char_NiObjectNET {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket
{
    uint64_t key;       // 0x00
    uint64_t value;     // 0x08
    TableBucket* next;  // 0x10
};

struct HashTable
{
    uint32_t unk00;        // 0x00
    uint32_t mask;         // 0x04
    uint64_t unk08;        // 0x08
    TableBucket* end;      // 0x10
    uint64_t unk18;        // 0x18
    TableBucket* buckets;  // 0x20
};

// Hashes a key into the table's bucket index space.
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* hash, uint64_t key, uint32_t seed, uint32_t flags);

// Looks a key up in the hash table and reports its stored value.
bool BSTScatterTableBase_GetAtImpl_char_NiObjectNET(HashTable* table, const uint64_t* key, uint64_t* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&hash, *key, 0, 0);

    TableBucket* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *key)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *out = found->value;
    return any;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_char_NiObjectNET

// @f4 0x141ce18d0
namespace ns_BSTScatterTableKernel_GetNewEntry_BSStream {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIProcedureEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorIProcedureEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry_BSStream(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::BSTScatterTableKernel_GetNewEntry_BSStream(BSFixedStringIBSTCreatorIProcedureEntry* entries)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSStream

// @f4 0x141ce1930
namespace ns_BSStream_GetObjectReference {
struct Entry
{
    const char* key;                  // 0x00
    void* value;                      // 0x08
    Entry* next;            // 0x10: null when the slot is empty
};

struct Table
{
    uint32_t pad00;
    uint32_t pad04;
    uint32_t pad08;
    uint32_t capacity;                // 0x0c
    uint64_t pad10;
    Entry* sentinel;        // 0x18
    uint64_t pad20;
    Entry* entries;         // 0x28
};

struct Owner
{
    char pad[0x6f8];
    Table* table;           // 0x6f8

    void* BSStream_GetObjectReference(const char* key);
};

void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* out, const char* text, uint32_t a, uint32_t b) throw();

static Entry* Find(Table* table, uint32_t hash, const char* key)
{
    Entry* result = 0;
    if (table->entries)
    {
        Entry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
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

void* Owner::BSStream_GetObjectReference(const char* key)
{
    void* result = 0;
    Table* t = table;
    if (t && key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&hash, key, 0, 0);
        Entry* found = Find(t, hash, key);
        if (found)
            result = found->value;
    }
    return result;
}
}   // namespace ns_BSStream_GetObjectReference

// @f4 0x141ce19e0
namespace ns_BSNodeReferences_GetRTTI {
class NiRTTI;
class BSNodeReferences;
extern const NiRTTI BSNodeReferences_ms_RTTI;

// src: RTTI identifies the receiver of BSNodeReferences_GetRTTI_void. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSNodeReferences_GetRTTI(const BSNodeReferences*)
{
    return &BSNodeReferences_ms_RTTI;
}
}   // namespace ns_BSNodeReferences_GetRTTI

// @f4 0x141ce19f0
namespace ns_BSReference_GetRTTI {
class NiRTTI;
class BSReference;
extern const NiRTTI BSReference_ms_RTTI;

// src: RTTI identifies the receiver of BSReference_GetRTTI_void. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSReference_GetRTTI(const BSReference*)
{
    return &BSReference_ms_RTTI;
}
}   // namespace ns_BSReference_GetRTTI

// @f4 0x141ce1a00
namespace ns_BSTScatterTableDefaultHashPolicy_char_Hash {
uint64_t BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint64_t, uint64_t, uint32_t, uint32_t);

uint32_t BSTScatterTableDefaultHashPolicy_char_Hash(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(reinterpret_cast<uintptr_t>(&outputValue1), value1, 0, 0);
    const uint32_t value3 = outputValue1;
    return value3;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_char_Hash

// @f4 0x141ce1a90
namespace ns_BSTScatterTableBase_Rehash_BSStream {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(unsigned int* hash, unsigned __int64 key, unsigned int seed, unsigned int flags);

struct Entry_BSTScatterTableBase_Rehash_BSStream
{
    unsigned __int64 key;
    void* value[1];
    Entry_BSTScatterTableBase_Rehash_BSStream* next;
};

struct Table_BSTScatterTableBase_Rehash_BSStream
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_BSStream* entries;
};

void BSTScatterTableKernel_SetAt_BSStream_2(Table_BSTScatterTableBase_Rehash_BSStream* table, Entry_BSTScatterTableBase_Rehash_BSStream* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_BSStream* source);

void BSTScatterTableBase_Rehash_BSStream(Table_BSTScatterTableBase_Rehash_BSStream* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_BSStream* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_BSStream* entries = (Entry_BSTScatterTableBase_Rehash_BSStream*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_BSStream), 0, false);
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
        Entry_BSTScatterTableBase_Rehash_BSStream* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&hash, e->key, 0, 0);
                BSTScatterTableKernel_SetAt_BSStream_2(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSStream

// @f4 0x141ce1c00
namespace ns_BSTHashMapBase_RemoveAt_char_NiObjectNET {
struct ScatterTableEntry;
unsigned int BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(unsigned int* hash, const char* name, unsigned int mode, unsigned int seed);
struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;                      // 0x04
    uint32_t free;                          // 0x08
    uint32_t pad0c;
    void* sentinel;                         // 0x10
    void* pad18;
    ScatterTableEntry* entries;    // 0x20
};

struct ExtractFunctor
{
    ExtractFunctor(unsigned long long* v) : pValue(v) {}
    unsigned long long* pValue;
};
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* entries,
                                   unsigned int hash, const unsigned long long* key, unsigned long long** extract);
// The table's default hash policy: CRC32 of the key string.
inline unsigned int HashKey(const char* key)
{
    unsigned int hash;
    BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&hash, key, 0, 0);
    return hash;
}

class NiObjectNET;

struct StreamObjectRefMap
{
    uint64_t pad00;
    ScatterTable table;            // 0x08

    bool RemoveAt(const char* const& aKey, NiObjectNET*& aValue);
};

// src: PC_PDB_2019 0x141ce1c00
bool StreamObjectRefMap::RemoveAt(const char* const& aKey, NiObjectNET*& aValue)
{
    ScatterTable* t = &table;
    unsigned int hash = HashKey(aKey);
    unsigned long long* extract = (unsigned long long*)&aValue;
    return ScatterTable_Remove(t, t->entries, hash, (const unsigned long long*)&aKey, &extract);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_char_NiObjectNET

// @f4 0x141ce1c60
namespace ns_BSTScatterTableKernel_RemoveAt_BSStream {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_BSStream(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_BSStream(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_BSStream(a, b, c, d, &value);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_BSStream

// @f4 0x141ce1c90
namespace ns_BSTScatterTableBase_RemoveAtImpl_char_NiObjectNET {
uint64_t BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t BSTScatterTableKernel_ConditionalRemoveAt_BSStream(uint64_t, uint64_t, uint32_t, uint64_t, uint64_t);

uint64_t BSTScatterTableBase_RemoveAtImpl_char_NiObjectNET(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint32_t outputValue1;
    uint64_t outputValue2;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(reinterpret_cast<uintptr_t>(&outputValue1), value1, 0, 0);
    const uint32_t value3 = outputValue1;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    outputValue2 = arg3;
    const uint64_t callResult2 = BSTScatterTableKernel_ConditionalRemoveAt_BSStream(arg1, value4, value3, arg2, reinterpret_cast<uintptr_t>(&outputValue2));
    return callResult2;
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_char_NiObjectNET

// @f4 0x141ce1d00
namespace ns_BSTScatterTableKernel_SetAt_BSStream_2 {
struct ScatterEntry {
    const char* key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSStream(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* outHash, const char* key, uint32_t len, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    // src: reasoned name (insert pre-packed string-key scatter table entry without growing)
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
            ScatterEntry* freeSlot = BSTScatterTableKernel_GetNewEntry_BSStream(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&existingHash, bucket->key, 0, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSStream_2

// @f4 0x141ce1e60
namespace ns_BSTScatterTableBase_SetAtImpl_char_NiObjectNET {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(void*, void*, int, int);
unsigned char BSTScatterTableKernel_SetAt_BSStream(void*, void*, int, void*, void*, void*);
void BSTScatterTableBase_Rehash_BSStream(void*);

void BSTScatterTableBase_SetAtImpl_char_NiObjectNET(Object2* apArg1, Object* apArg2, void* apArg3)
{
    int tmp;
    char tmp2;
    BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&tmp, apArg2->m0, 0, 0);
    int value = tmp;
    if ((BSTScatterTableKernel_SetAt_BSStream(apArg1, apArg1->m20, tmp, apArg2, apArg3, &tmp2)) == 0)
    {
        do
        {
            BSTScatterTableBase_Rehash_BSStream(apArg1);
        } while ((BSTScatterTableKernel_SetAt_BSStream(apArg1, apArg1->m20, value, apArg2, apArg3, &tmp2)) == 0);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_char_NiObjectNET
