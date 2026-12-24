// Functions of Havok/behavior/utilities/utils/hkbBehaviorLinkingUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418b2450
namespace ns_hkbBehaviorLinkingUtils_linkBehaviorVariables {
// A reference-counted object: the low 16 bits of the counter word count references.
struct Referenced
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void Destroy(); // slot 3

    void RemoveReference()
    {
        if (memSize != 0)
        {
            uint32_t oldValue;
            uint32_t newValue;
            do
            {
                oldValue = counter;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(&counter, newValue, oldValue)) != oldValue);
            if ((newValue & 0xFFFF) == 0)
            {
                Destroy();
            }
        }
    }

    union
    {
        volatile long counter; // 0x08
        struct
        {
            uint16_t references; // 0x08
            uint16_t memSize;    // 0x0A, zero for objects that are never freed
        };
    };
};

struct Source;

Referenced* hkbSymbolLinker_link(Source* source, void* items, uint32_t count);

struct Layout
{
    uint8_t  unk00[0x30];
    void*    items; // 0x30
    uint32_t count; // 0x38
};

struct Setup
{
    uint8_t           unk00[0x68];
    Layout* layout; // 0x68
};

struct Owner
{
    void hkbBehaviorGraph_setVariableIdMap(Referenced* object);
    void hkbBehaviorLinkingUtils_linkBehaviorVariables(Source* source);

    uint8_t          unk00[0xC8];
    Setup* setup; // 0xC8
};

// Builds an object from the source for this owner's layout, hands it over and drops the local reference.
void Owner::hkbBehaviorLinkingUtils_linkBehaviorVariables(Source* source)
{
    const Layout& layout = *setup->layout;
    uint32_t count = layout.count;
    void* items = layout.items;
    Referenced* object = hkbSymbolLinker_link(source, items, count);
    hkbBehaviorGraph_setVariableIdMap(object);
    if (object)
    {
        object->RemoveReference();
    }
}
}   // namespace ns_hkbBehaviorLinkingUtils_linkBehaviorVariables

// @f4 0x1418b24e0
namespace ns_hkbBehaviorLinkingUtils_linkBehaviorEvents {
extern "C" void* hkbSymbolLinker_link(void* self, void* a, uint32_t b);
extern "C" void hkbBehaviorGraph_setEventIdMap(void* self, void* p);

struct Cls {
    uint8_t unk00[0xc8];
    void* f0c8;
};

struct Cls_ref {
    void* vtable;
    volatile long refCount;
    uint16_t unk0c;
    uint16_t unk0e;
};

extern "C" void hkbBehaviorLinkingUtils_linkBehaviorEvents(Cls* self, void* a)
{
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->f0c8) + 0x68);
    uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x18);
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x10);
    void* result = hkbSymbolLinker_link(a, data, count);
    hkbBehaviorGraph_setEventIdMap(self, result);
    Cls_ref* obj = static_cast<Cls_ref*>(result);
    if (obj != nullptr && *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(obj) + 0xa) != 0) {
        long old;
        long val;
        do {
            old = obj->refCount;
            val = (old - 1) ^ old;
            val = (val & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&obj->refCount, val, old) != old);
        if ((val & 0xFFFF) == 0) {
            void** vt = *reinterpret_cast<void***>(obj);
            typedef void (*DtorFn)(void*);
            DtorFn dtor = reinterpret_cast<DtorFn>(vt[3]);
            dtor(obj);
        }
    }
}
}   // namespace ns_hkbBehaviorLinkingUtils_linkBehaviorEvents

// @f4 0x1418b2570
namespace ns_hkbBehaviorLinkingUtils_linkSequenceVariables {
// src: PC_PDB_2019 0x1418b2570
union PackedReferenceCount{long bits;struct{unsigned short references,size;}words;struct{unsigned references:16;unsigned size:16;}fields;};
class HavokReference{public:virtual void slot0();virtual void slot1();virtual void slot2();virtual void DeleteThis();PackedReferenceCount count;void Add(){if(count.words.size){long before,after;do{before=count.bits;PackedReferenceCount next;next.bits=before;++next.fields.references;after=next.bits;}while(_InterlockedCompareExchange(&count.bits,after,before)!=before);}}void Drop(){if(count.words.size){long before,after;do{before=count.bits;PackedReferenceCount next;next.bits=before;--next.fields.references;after=next.bits;}while(_InterlockedCompareExchange(&count.bits,after,before)!=before);if((unsigned short)after==0)DeleteThis();}}};
struct MapStorage{void*data;int count,capacity;};void*hkMapBase_findKey_u_int64(MapStorage*,uint64_t);void hkMapBase_remove_hkMap(MapStorage*,void*);
class hkbSymbolIdMap:public HavokReference{public:virtual void slot4();virtual int GetGlobalId(int);int*ids;void*field18;MapStorage map;};
class hkbSymbolLinker{public:void*names;int size,capacity;hkbSymbolIdMap*hkbSymbolLinker_link(const char**,int);};
class hkbSequenceStringData{public:void*f0;void*f8;void*f10;void*f18;const char**names;int size;};
template<class T>class hkRefPtr{public:T*p;void Assign(const hkRefPtr&other){if(other.p)other.p->Add();if(p)p->Drop();p=other.p;}};
class hkbSequence{public:void*f0;void*f8;void*f10;void*f18;void*f20;void*f28;void*f30;void*f38;void*f40;void*f48;void*f50;void*f58;void*f60;void*f68;void*f70;void*f78;void*f80;void*f88;void*f90;void*f98; hkbSequenceStringData*stringData;hkRefPtr<hkbSymbolIdMap>variableIdMap;};
class hkbBehaviorLinkingUtils{public:static void linkSequenceVariables(hkbSequence&,hkbSymbolLinker&);};
void hkbBehaviorLinkingUtils::linkSequenceVariables(hkbSequence&sequence,hkbSymbolLinker&linker){hkbSequenceStringData*strings=sequence.stringData;int originalSize=linker.size;hkRefPtr<hkbSymbolIdMap>result;result.p=linker.hkbSymbolLinker_link(strings->names,strings->size);int newSize=linker.size;if(newSize>originalSize){for(int i=originalSize;i<newSize;++i){result.p->ids[result.p->GetGlobalId(originalSize)]=-1;hkMapBase_remove_hkMap(&result.p->map,hkMapBase_findKey_u_int64(&result.p->map,(uint64_t)originalSize));}}sequence.variableIdMap.Assign(result);result.p->Drop();}
}   // namespace ns_hkbBehaviorLinkingUtils_linkSequenceVariables

// @f4 0x1418b27c0
namespace ns_hkbBehaviorLinkingUtils_linkCharacterProperties {
class hkStringPtr;
class hkbSymbolLinker;
class hkbSymbolIdMap : public hkReferencedObject {};
class hkbCharacterStringData { public: char pad[0x50]; const hkStringPtr* names; int numNames; int getSize() const { return numNames; } const hkStringPtr* begin() const { return names; } };
class hkbCharacterData { public: char pad[0xb0]; hkbCharacterStringData* stringData; };

class hkbCharacterSetup;
extern hkbSymbolIdMap* hkbSymbolLinker_link(hkbSymbolLinker* self, const hkStringPtr* symbolNames, int numSymbolNames);
extern void hkbCharacterSetup_setCharacterPropertyIdMap(hkbCharacterSetup* self, hkbSymbolIdMap* map);

class hkbCharacterSetup { public: char pad[0x40]; hkbCharacterData* data; };
struct hkbBehaviorLinkingUtils {
    static void linkCharacterProperties(hkbCharacterSetup& characterSetup, hkbSymbolLinker& characterPropertyLinker);
};

// src: PC_PDB_2019 0x1418b27c0
void hkbBehaviorLinkingUtils::linkCharacterProperties(hkbCharacterSetup& characterSetup, hkbSymbolLinker& characterPropertyLinker)
{
    hkbCharacterStringData* sd = characterSetup.data->stringData;
    hkbSymbolIdMap* map = hkbSymbolLinker_link(&characterPropertyLinker, sd->begin(), sd->getSize());
    hkbCharacterSetup_setCharacterPropertyIdMap(&characterSetup, map);
    if (map) map->removeReference();
}
}   // namespace ns_hkbBehaviorLinkingUtils_linkCharacterProperties

// @f4 0x1418b2850
namespace ns_hkbBehaviorLinkingUtils_linkBehaviorCharacterProperties {
class hkReferencedObject {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void DeleteThis();
    uint16_t memSizeAndFlags;
    uint16_t referenceCount;
};

struct SourceInfo {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
    void* field38;
    void* data;
    uint32_t count;
};

struct SourceHolder {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
    void* field38;
    void* field40;
    void* field48;
    void* field50;
    void* field58;
    void* field60;
    SourceInfo* info;
};

struct Builder {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
    void* field38;
    void* field40;
    void* field48;
    void* field50;
    void* field58;
    void* field60;
    void* field68;
    void* field70;
    void* field78;
    void* field80;
    void* field88;
    void* field90;
    void* field98;
    void* fielda0;
    void* fielda8;
    void* fieldb0;
    void* fieldb8;
    void* fieldc0;
    SourceHolder* holder;
};

hkReferencedObject* hkbSymbolLinker_link(void* arg, void* data, uint32_t count);
void hkbBehaviorGraph_setCharacterPropertyIdMap(Builder* self, hkReferencedObject* object);

// hkbBehaviorLinkingUtils_linkBehaviorCharacterProperties: builds the shared object from the source data, hands it over and drops the local reference.
void hkbBehaviorLinkingUtils_linkBehaviorCharacterProperties(Builder* self, void* arg)
{
    SourceInfo* info = self->holder->info;
    uint32_t count = info->count;
    void* data = info->data;
    hkReferencedObject* object = hkbSymbolLinker_link(arg, data, count);
    hkbBehaviorGraph_setCharacterPropertyIdMap(self, object);
    if (object && object->referenceCount != 0) {
        long old;
        long updated;
        do {
            old = *(long*)&object->memSizeAndFlags;
            updated = (old & 0xffff0000) | ((old - 1) & 0xffff);
        } while (_InterlockedCompareExchange((long*)&object->memSizeAndFlags, updated, old) != old);
        if ((uint16_t)updated == 0)
            object->DeleteThis();
    }
}
}   // namespace ns_hkbBehaviorLinkingUtils_linkBehaviorCharacterProperties

// @f4 0x1418b2b40
namespace ns_hkbBehaviorLinkingUtils_SplitAnnotationToEventAndPayload {
class hkbBehaviorLinkingUtils {
public:
    static unsigned int SplitAnnotationToEventAndPayload(const char *apAnnotation, hkStringBuf &arEventName, hkStringBuf &arPayload);
};

// src: PC_PDB_2019 0x1418b2b40
unsigned int hkbBehaviorLinkingUtils::SplitAnnotationToEventAndPayload(const char *apAnnotation, hkStringBuf &arEventName, hkStringBuf &arPayload)
{
    arEventName = apAnnotation;
    unsigned int result = 0;
    int dot = arEventName.indexOf(0x2e);
    if (dot != -1) {
        int start = dot + 1;
        if (start != arEventName.getLength()) {
            arPayload = arEventName.cString();
            arPayload.chompStart(start);
            arEventName.chompEnd(arEventName.getLength() - dot);
            result = 1;
        }
    }
    return result;
}
}   // namespace ns_hkbBehaviorLinkingUtils_SplitAnnotationToEventAndPayload

// @f4 0x1418b4180
namespace ns_hkbBehaviorLinkingUtils_connectAllReferenceBehaviors {
class hkbBehaviorGraph;
class hkbNode { public:
  char m_pad[0x88];
  hkStringPtr m_name;
};
class hkbGenerator : public hkbNode {};
class hkbBehaviorReferenceGenerator : public hkbGenerator { public:
  void setBehavior(hkbBehaviorGraph *behavior) throw();
};
class hkbBehaviorGraph : public hkbGenerator {};

extern hkContainerTempAllocator::Allocator hkContainerTempAllocator_s_alloc;
struct BehaviorTempAllocator {
  hkMemoryAllocator &get(const void *) const { return hkContainerTempAllocator_s_alloc; }
};
template <class V, class A> class hkStorageStringMap { public: char m_pad[0x20]; };
extern const hkClass hkbBehaviorReferenceGeneratorClass_2;
extern void hkbUtils_collectNodesByClass(const hkClass &, hkbNode *, const hkbBehaviorGraph *, int, void *) throw();
class NameBuf;
extern void hkStringBuf_ctor_char(NameBuf *self, const char *s) throw();
extern int hkStringBuf_lastIndexOf(const NameBuf *self, char c, int start, int end) throw();
extern void hkStringBuf_slice(NameBuf *self, int startOffset, int length) throw();
inline hkMemoryAllocator &getTempAllocator() { return hkContainerTempAllocator_s_alloc; }
class NameBuf {
public:
  NameBuf(const char *s) throw() { hkStringBuf_ctor_char(this, s); }
  ~NameBuf() throw() {
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
      getTempAllocator().bufFree(m_data, m_capacityAndFlags & 0x3fffffff);
    }
  }
  int lastIndexOf(char c) const throw() { return hkStringBuf_lastIndexOf(this, c, 0, 0x7fffffff); }
  void slice(int start, int length) throw() { hkStringBuf_slice(this, start, length); }
  const char *cString() const throw() { return m_data; }
  char *m_data;
  int m_size;
  int m_capacityAndFlags;
  char m_inplace[128];
};
extern unsigned __int64 hkCachedHashMap_getWithDefault_hkStringMap(void *self, unsigned __int64 key, unsigned __int64 def) throw();

class hkbBehaviorLinkingUtils {
public:
  static void connectAllReferenceBehaviors(hkbGenerator *node, const hkStorageStringMap<hkbBehaviorGraph *, hkContainerHeapAllocator> &referenceBehaviors) throw();
};

// src: PC_PDB_2019 0x1418b4180
void hkbBehaviorLinkingUtils::connectAllReferenceBehaviors(hkbGenerator *node, const hkStorageStringMap<hkbBehaviorGraph *, hkContainerHeapAllocator> &referenceBehaviors) throw()
{
  hkArray<hkbBehaviorReferenceGenerator *, BehaviorTempAllocator> behaviorReferenceInstances;
  hkbUtils_collectNodesByClass(hkbBehaviorReferenceGeneratorClass_2, node, 0, 12, &behaviorReferenceInstances);
  for (int i = 0; i < behaviorReferenceInstances.getSize(); ++i) {
    hkbBehaviorReferenceGenerator *ref = behaviorReferenceInstances[i];
    const char *s = ref->m_name.cString();
    if (!s) {
      ref->setBehavior(0);
    } else {
      NameBuf name(s);
      int dot = name.lastIndexOf(0x2e);
      if (dot != -1) name.slice(0, dot);
      hkbBehaviorGraph *behavior = (hkbBehaviorGraph *)hkCachedHashMap_getWithDefault_hkStringMap((void *)&referenceBehaviors, (unsigned __int64)name.cString(), 0);
      ref->setBehavior(behavior);
      if (behavior) connectAllReferenceBehaviors(behavior, referenceBehaviors);
    }
  }
}
}   // namespace ns_hkbBehaviorLinkingUtils_connectAllReferenceBehaviors

// @f4 0x1418b4340
namespace ns_hkbBehaviorLinkingUtils_copyIdMappersAndAnimationBindings {
extern "C" void hkbBehaviorLinkingUtils_copyIdMappersAndAnimationBindingsInternal(void* self, void* a2, void* a3);
extern "C" void hkMapBase_clearAndDeallocate_hkMap(void* self, const float* value);
extern "C" void hkMapBase_dtor_hkMap(void* self);
extern "C" float hkContainerHeapAllocator_s_alloc;

struct Local {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

extern "C" void hkbBehaviorLinkingUtils_copyIdMappersAndAnimationBindings(void* a1, void* a2)
{
    Local local;
    local.unk00 = nullptr;
    local.unk08 = 0;
    local.unk0c = 0xFFFFFFFF;
    hkbBehaviorLinkingUtils_copyIdMappersAndAnimationBindingsInternal(a1, a2, &local);
    hkMapBase_clearAndDeallocate_hkMap(&local, &hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_hkMap(&local);
}
}   // namespace ns_hkbBehaviorLinkingUtils_copyIdMappersAndAnimationBindings

// @f4 0x1418b4390
namespace ns_hkbBehaviorLinkingUtils_compileExpressions {
// Layouts this function needs; include/ does not declare these types yet.
// Field names are offsets, not meanings: only what this function reads is known.

struct Owner {
    char unknown_00[0xc0];
    void* field_c0;
};

// One result of the enumeration: a record, and a value kept beside it.
struct RefEntry {
    void* field_00;
    void* field_08;
};

// The list the enumeration returns. A negative capacity means the block is not ours to free.
struct RefList {
    RefEntry* entries;
    int count;
    int capacity;
};

struct Record;

struct RecordVtbl {
    char unknown_00[0x70];
    void (*field_70)(Record* self, struct Collector* out);
};

struct Record {
    RecordVtbl* vftable;
    char unknown_08[0x3b];
    unsigned char field_43;
    char unknown_44[0x8c];
    void** field_d0;
    int field_d8;
    char unknown_dc[4];
    struct RefBlock* field_e0;
};

// A block whose elements start after a 0x10-byte header.
struct RefBlock {
    char header[0x10];
};

struct Item {
    char unknown_00[0x50];
    RefBlock* field_50;
};

struct Collector {
    char unknown_00[0x10];
    void* field_10;
    char unknown_18[0x48];
};

struct PoolVtbl {
    char unknown_00[0x20];
    void (*field_20)(struct Pool* self, void* block, unsigned int size);
};

struct Pool {
    PoolVtbl* vftable;
};

extern Pool hkContainerTempAllocator_s_alloc;

extern void hkbUtils_collectNodesLeafFirst(void* source, void* owner, unsigned int mode, RefList* out);
extern void hkbContext_ctor_hkbCharacter_hkbPhysicsInterface_hkbAttachmentManager(Collector* self, unsigned int a, unsigned int b, unsigned int c);
extern void hkbContext_dtor(Collector* self);
extern void hkbBehaviorLinkingUtils_compileExpressionConditions(Collector* self, void* block);

void hkbBehaviorLinkingUtils_compileExpressions(Owner* owner, bool copyAll)
{
    RefList list;
    list.entries = 0;
    list.count = 0;
    list.capacity = (int)0x80000000;

    hkbUtils_collectNodesLeafFirst(owner->field_c0, owner, copyAll ? 0u : 8u, &list);

    Collector collector;
    hkbContext_ctor_hkbCharacter_hkbPhysicsInterface_hkbAttachmentManager(&collector, 0u, 0u, 0u);

    __int64 remaining = list.count;
    if (remaining > 0) {
        unsigned __int64 index = 0;
        do {
            collector.field_10 = list.entries[index].field_08;
            Record* record = (Record*)list.entries[index].field_00;
            unsigned int kind = record->field_43;

            if (kind == 0x49) {
                record->vftable->field_70(record, &collector);
            } else if (kind == 8) {
                int total = record->field_d8;
                for (int i = 0; i < total; ++i) {
                    Item* item = (Item*)record->field_d0[i];
                    if (item->field_50 != 0)
                        hkbBehaviorLinkingUtils_compileExpressionConditions(&collector, item->field_50 + 1);
                }

                if (record->field_e0 != 0) {
                    RefBlock* tail = record->field_e0 + 1;
                    if (tail != 0)
                        hkbBehaviorLinkingUtils_compileExpressionConditions(&collector, tail);
                }
            }

            ++index;
        } while (--remaining != 0);
    }

    hkbContext_dtor(&collector);

    list.count = 0;
    if (list.capacity >= 0) {
        unsigned int blocks = (unsigned int)list.capacity & 0x3fffffff;
        hkContainerTempAllocator_s_alloc.vftable->field_20(&hkContainerTempAllocator_s_alloc, list.entries, blocks * 0x10);
    }
}
}   // namespace ns_hkbBehaviorLinkingUtils_compileExpressions

// @f4 0x1418b4530
namespace ns_hkbBehaviorLinkingUtils_precomputeNodeTemplates {
extern "C" void hkbUtils_collectNodesLeafFirst(void* field, void* arg, uint32_t zero, void* array);
extern "C" uint8_t hkContainerTempAllocator_s_alloc[];

// One entry of the temporary list.  src: reasoned name
struct Entry
{
    void* m_pObject;  // 0x00
    void* m_pValue;   // 0x08
};

// src: reasoned name
struct Array
{
    Entry*   m_pData;      // 0x00
    uint32_t m_uSize;      // 0x08
    uint32_t m_uCapacity;  // 0x0c
};

// src: reasoned name
struct Self
{
    uint8_t m_auGap00[0x10];
    void*   m_pField10;  // 0x10
};

// src: reasoned name
struct Arg
{
    uint8_t m_auGap000[0xc0];
    void*   m_pFieldC0;  // 0xc0
};

// The object's vtable slot 0x70.  src: reasoned name
typedef void (*EntryMethod)(void* object, void* self);

// The global allocator's virtual Deallocate.  src: reasoned name
typedef void (*DeallocateFn)(void* allocator, void* data, uint32_t size);

// src: reasoned name — forwards each entry to its object.
void hkbBehaviorLinkingUtils_precomputeNodeTemplates(Self* self, Arg* arg)
{
    Array array;
    array.m_pData = NULL;
    array.m_uSize = 0;
    array.m_uCapacity = 0x80000000;

    hkbUtils_collectNodesLeafFirst(arg->m_pFieldC0, arg, 0, &array);

    void* saved = self->m_pField10;
    for (int i = 0; i < (int)array.m_uSize; ++i)
    {
        self->m_pField10 = array.m_pData[i].m_pValue;
        void* object = array.m_pData[i].m_pObject;
        ((EntryMethod*)*(void***)object)[14](object, self);
    }
    self->m_pField10 = saved;

    array.m_uSize = 0;
    if ((int)array.m_uCapacity >= 0)
        ((DeallocateFn*)*(void***)hkContainerTempAllocator_s_alloc)[4](hkContainerTempAllocator_s_alloc, array.m_pData, (array.m_uCapacity & 0x3fffffff) * 16);
}
}   // namespace ns_hkbBehaviorLinkingUtils_precomputeNodeTemplates

// @f4 0x1418b52f0
namespace ns_hkbBehaviorLinkingUtils_compileExpressionConditions {
class HkB_hkbBehaviorLinkingUtils_compileExpressionConditions
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void* Get(void* arg);
};

class HkA_hkbBehaviorLinkingUtils_compileExpressionConditions
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual HkB_hkbBehaviorLinkingUtils_compileExpressionConditions* Get();
};

extern HkA_hkbBehaviorLinkingUtils_compileExpressionConditions* hkSingleton_hkBuiltinTypeRegistry_s_instance;
extern char hkbExpressionConditionClass;

char* hkClass_isSuperClass(void* table, void* out, void* key);
void hkbExpressionCondition_compile(void* item, void* ctx);

struct Elem_hkbBehaviorLinkingUtils_compileExpressionConditions
{
    char pad[0x28];
    void* ref;
    char pad2[0x48 - 0x30];
};

struct List_hkbBehaviorLinkingUtils_compileExpressionConditions
{
    Elem_hkbBehaviorLinkingUtils_compileExpressionConditions* data;
    int size;
};

void hkbBehaviorLinkingUtils_compileExpressionConditions(void* ctx, List_hkbBehaviorLinkingUtils_compileExpressionConditions* list)
{
    int n = list->size;
    for (int i = 0; i < n; ++i)
    {
        Elem_hkbBehaviorLinkingUtils_compileExpressionConditions* e = &list->data[i];
        if (e->ref)
        {
            char tmp[8];
            HkB_hkbBehaviorLinkingUtils_compileExpressionConditions* a = hkSingleton_hkBuiltinTypeRegistry_s_instance->Get();
            void* b = a->Get(e->ref);
            if (*hkClass_isSuperClass(&hkbExpressionConditionClass, tmp, b))
                hkbExpressionCondition_compile(e->ref, ctx);
        }
    }
}
}   // namespace ns_hkbBehaviorLinkingUtils_compileExpressionConditions

// @f4 0x1418b5390
namespace ns_hkbBehaviorLinkingUtils_buildClipNameDataToBundleNameData {
class Dummy;
struct hkStringMapOperations {};
extern const char *BSConvertStringData_char(const char *apAnimationName) throw();

template <class Ops, class A> class hkCachedHashMap {
public:
  hkCachedHashMap(Ops ops) throw();
  hkResult get(hkUlong key, hkUlong *out) const throw();
  void insert(hkUlong key, hkUlong val) throw();
  Dummy *findOrInsertKey(hkUlong key, hkUlong val) throw();
  hkUlong m_pad[3];
};

template <class V, class A> class hkStringMap {
public:
  hkStringMap() : m_map(hkStringMapOperations()) {}
  void insert(const char *key, V val) { m_map.insert((hkUlong)key, (hkUlong)val); }
  void findOrInsertKey(const char *key, V val) { m_map.findOrInsertKey((hkUlong)key, (hkUlong)val); }
  hkResult get(const char *key, V *out) const { hkUlong tmp; if (m_map.get((hkUlong)key, &tmp) == HK_SUCCESS) { *out = (V)tmp; return HK_SUCCESS; } return HK_FAILURE; }
  hkCachedHashMap<hkStringMapOperations, A> m_map;
};

struct hkbBundleStrings {
  hkStringPtr m_bundleName;
  hkArray<hkStringPtr> m_animationNames;
};
class hkbCharacterStringData {
public:
  char m_pad[0x30];
  hkArray<hkbBundleStrings> m_bundleNames;
};

class hkbBehaviorLinkingUtils {
public:
  struct BundleBindingInfo {
    int m_startingIndex;
    hkStringMap<int, hkContainerHeapAllocator> m_animationNameToIndex;
  };
  static void buildClipNameDataToBundleNameData(const hkbCharacterStringData *stringData,
      hkStringMap<BundleBindingInfo *, hkContainerHeapAllocator> &bundleNameToInfoMap,
      hkArray<BundleBindingInfo> &bundleInfoMapStorage,
      hkStringMap<int, hkContainerHeapAllocator> &looseAnimationNameToIdxMap);
};

// src: PC_PDB_2019 0x1418b5390
void hkbBehaviorLinkingUtils::buildClipNameDataToBundleNameData(const hkbCharacterStringData *stringData,
    hkStringMap<BundleBindingInfo *, hkContainerHeapAllocator> &bundleNameToInfoMap,
    hkArray<BundleBindingInfo> &bundleInfoMapStorage,
    hkStringMap<int, hkContainerHeapAllocator> &looseAnimationNameToIdxMap)
{
  int animIndex = 0;
  for (int i = 0; i < stringData->m_bundleNames.getSize(); ++i) {
    const hkbBundleStrings &bundle = stringData->m_bundleNames[i];
    BundleBindingInfo *info = 0;
    if (bundle.m_bundleName.cString()) {
      if (bundleNameToInfoMap.get(bundle.m_bundleName.cString(), &info) != HK_SUCCESS) {
        info = &bundleInfoMapStorage.expandOne();
        bundleNameToInfoMap.insert(BSConvertStringData_char(bundle.m_bundleName.cString()), info);
      }
      info->m_startingIndex = animIndex;
    }
    for (int j = 0; j < bundle.m_animationNames.getSize(); ++j) {
      const char *animName = BSConvertStringData_char(bundle.m_animationNames[j].cString());
      if (info) info->m_animationNameToIndex.insert(animName, j);
      looseAnimationNameToIdxMap.findOrInsertKey(animName, animIndex + j);
    }
    animIndex += bundle.m_animationNames.getSize();
  }
}
}   // namespace ns_hkbBehaviorLinkingUtils_buildClipNameDataToBundleNameData

// @f4 0x1418b5550
namespace ns_BSConvertStringData {
char* hkString_strRchr(char* string, int ch);
int hkString_strLen(char* string);
int hkString_toLower(int ch);

char* BSConvertStringData_char(char* string)
{
    char* found = hkString_strRchr(string, 0x5c);
    if (!found)
        return string;
    int length = hkString_strLen(found);
    for (int i = 0; i < length; ++i)
        found[i] = (char)hkString_toLower((unsigned char)found[i]);
    return found;
}
}   // namespace ns_BSConvertStringData

// @f4 0x1418b55d0
namespace ns_reactivateClip {
extern "C" void hkStringPtr_ctor_void(void* self);
extern "C" void hkStringPtr_dtor(void* self);

struct Cls {
    uint8_t unk00[0x42];
    uint8_t unk42;
};

struct Arg {
    uint8_t unk00[8];
    void* unk08;
};

struct Obj {
    uint8_t unk00[0x1ae];
    uint8_t unk1ae;
};

extern "C" void reactivateClip(Arg* self, Cls* obj)
{
    if (obj == nullptr) {
        return;
    }
    if (*(void**)((uint8_t*)obj + 0xe8) == nullptr) {
        return;
    }
    void** vtbl = *reinterpret_cast<void***>(obj);
    reinterpret_cast<void(*)(void*, Arg*)>(vtbl[0x0a])(obj, self);
    void** vtbl2 = *reinterpret_cast<void***>(obj);
    reinterpret_cast<void(*)(void*, Arg*)>(vtbl2[0x07])(obj, self);

    uint8_t local[8];
    hkStringPtr_ctor_void(local);

    if (obj->unk42 != 1) {
        void* rax = self->unk08;
        if (rax == nullptr) {
            void* p = *reinterpret_cast<void**>(self);
            rax = *reinterpret_cast<void**>((uint8_t*)p + 0x80);
        }
        if (reinterpret_cast<Obj*>(rax)->unk1ae != 0) {
            void** vtbl3 = *reinterpret_cast<void***>(obj);
            void* p2 = *reinterpret_cast<void**>(self);
            bool r = reinterpret_cast<bool(*)(void*, void*, void*)>(vtbl3[0x0d])(obj, p2, local);
            if (!r) {
                hkStringPtr_dtor(local);
                return;
            }
        }
        void* rdx = *reinterpret_cast<void**>((uint8_t*)obj + 0x48);
        void** vtbl4 = *reinterpret_cast<void***>(obj);
        rdx = (uint8_t*)rdx + 0x28;
        reinterpret_cast<void(*)(void*, void*, Arg*)>(vtbl4[0x1d])(obj, rdx, self);
    }

    hkStringPtr_dtor(local);
}
}   // namespace ns_reactivateClip

// @f4 0x1418b5760
namespace ns_hkbVariableValueSet_addWord_int {
struct IntArray {
    int32_t* data;
    uint32_t unk08;
    uint32_t unk0c;
};

struct IntArrayOwner {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, IntArray* array, uint32_t allocatorTag);

uint32_t hkbVariableValueSet_addWord_int(IntArrayOwner* owner, int32_t value)
{
    uint32_t previous = owner->unk18;
    IntArray* array = (IntArray*)&owner->unk10;

    if (array->unk08 == (array->unk0c & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 4);

    array->data[(int64_t)(int32_t)array->unk08] = value;
    array->unk08++;
    return previous;
}
}   // namespace ns_hkbVariableValueSet_addWord_int

// @f4 0x1418b57d0
namespace ns_hkArrayUtil_construct_hkbBehaviorLinkingUtils_BundleBindingInfo {
struct hkStringMapOperations {};

extern void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(uint64_t, hkStringMapOperations);

void hkArrayUtil_construct_hkbBehaviorLinkingUtils_BundleBindingInfo(int64_t argument1,uint32_t argument2)
{
  uint64_t value1;

  if (0 < (int)argument2) {
    value1 = (uint64_t)argument2;
    do {
      if (argument1 != 0) {
        hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor((uint64_t)(argument1 + 8), hkStringMapOperations());
      }
      argument1 = argument1 + 0x20;
      value1 = value1 - 1;
    } while (value1 != 0);
  }
  return;
}
}   // namespace ns_hkArrayUtil_construct_hkbBehaviorLinkingUtils_BundleBindingInfo

// @f4 0x1418b5930
namespace ns_hkArrayUtil_destruct_hkbBehaviorLinkingUtils_BundleBindingInfo {
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(void* entry);

struct Entry {
    char unk00[0x20];
};

struct Table {
    uint64_t unk00;
    Entry entries[1];
};

void hkArrayUtil_destruct_hkbBehaviorLinkingUtils_BundleBindingInfo(Table* table, int count)
{
    for (int index = count - 1; index >= 0; --index)
    {
        hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(&table->entries[index]);
    }
}
}   // namespace ns_hkArrayUtil_destruct_hkbBehaviorLinkingUtils_BundleBindingInfo

// @f4 0x1418b5990
namespace ns_hkAllocateStack_hkbBehaviorLinkingUtils_BundleBindingInfo {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

struct Elem { uint64_t d[4]; };

Elem* hkAllocateStack_hkbBehaviorLinkingUtils_BundleBindingInfo(int numElems) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = ((numElems * (int)sizeof(Elem)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (Elem*)cur;
    }
    return (Elem*)hkLifoAllocator_allocateFromNewSlab(&r->m_stack, bytes);
}
}   // namespace ns_hkAllocateStack_hkbBehaviorLinkingUtils_BundleBindingInfo

// @f4 0x1418b59e0
namespace ns_hkDeallocateStack_hkbBehaviorLinkingUtils_BundleBindingInfo {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// The TLS slot holding this thread's scrap heap.  src: reasoned name
extern unsigned long hkMemoryRouter_s_memoryRouter;

// A per-thread bump allocator: blocks grow up from base; top is the next free byte.  src: reasoned name
struct ScrapHeap {
    char pad0[0x10];
    int limit;
    char pad14[0x4];
    char* top;
    char pad20[0x8];
    char* base;
};

void hkLifoAllocator_slowBlockFree(ScrapHeap* heap, void* block, int size);

// An entry of 0x20 bytes.  src: reasoned name
struct Entry20 {
    char data[0x20];
};

// Frees a block of count entries: pops it off the scrap heap when it is the last block, else hands it back.
void hkDeallocateStack_hkbBehaviorLinkingUtils_BundleBindingInfo(Entry20* block, int count)
{
    int size = (count * (int)sizeof(Entry20) + 0x7f) & ~0x7f;
    ScrapHeap* heap = (ScrapHeap*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int aligned = (size + 0xf) & ~0xf;
    if (size <= heap->limit && (char*)block + aligned == heap->top && heap->base != (char*)block)
        heap->top = (char*)block;
    else
        hkLifoAllocator_slowBlockFree(heap, block, aligned);
}
}   // namespace ns_hkDeallocateStack_hkbBehaviorLinkingUtils_BundleBindingInfo

// @f4 0x1418b5b10
namespace ns_hkLocalArray_hkbBehaviorLinkingUtils_BundleBindingInfo_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
inline T* hkAllocateStack(int numElements)
{
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// class key unknown (no RTTI)
class hkbBehaviorLinkingUtils {
public:
    // class key unknown (no RTTI)
    struct BundleBindingInfo {
        uint8_t data[0x20];  // src: reasoned (the size the code uses)
    };
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// Reserves room for capacity items on the thread's Havok stack.  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hkbBehaviorLinkingUtils::BundleBindingInfo>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hkbBehaviorLinkingUtils::BundleBindingInfo>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkLocalArray_hkbBehaviorLinkingUtils_BundleBindingInfo_ctor

// @f4 0x1418b5bc0
namespace ns_hkStringMap_ctor_hkbBehaviorLinkingUtils {
// src: reasoned; a one-byte tag value passed by value (value-initialized, so false)
struct Tag {
    bool value;
};

void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(void* object, Tag tag);

// src: reasoned; hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor with a value-initialized tag argument, returning the object. Name unknown.
void* hkStringMap_ctor_hkbBehaviorLinkingUtils(void* object)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(object, Tag());
    return object;
}
}   // namespace ns_hkStringMap_ctor_hkbBehaviorLinkingUtils

// @f4 0x1418b5be0
namespace ns_hkbBehaviorLinkingUtils_BundleBindingInfo_ctor {
// src: reasoned; a one-byte tag value passed by value (value-initialized, so false)
struct Tag {
    bool value;
};

void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(void* object, Tag tag);

struct Object {
    void* unk00;     // 00
    char member[8];  // 08
};

// src: reasoned; hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor on the +8 member with a value-initialized tag, returning the object. Name unknown.
Object* hkbBehaviorLinkingUtils_BundleBindingInfo_ctor(Object* object)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(object->member, Tag());
    return object;
}
}   // namespace ns_hkbBehaviorLinkingUtils_BundleBindingInfo_ctor

// @f4 0x1418b5c50
namespace ns_hkArray_hkbBehaviorGraph_hkContainerHeapAllocator_dtor {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_hkbBehaviorGraph_hkContainerHeapAllocator_dtor();
};

void BufferStub::hkArray_hkbBehaviorGraph_hkContainerHeapAllocator_dtor()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace ns_hkArray_hkbBehaviorGraph_hkContainerHeapAllocator_dtor

// @f4 0x1418b5cb0
namespace ns_hkArray_hkbNode_hkContainerTempAllocator_dtor {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerTempAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_hkbNode_hkContainerTempAllocator_dtor();
};

void BufferStub::hkArray_hkbNode_hkContainerTempAllocator_dtor()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerTempAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace ns_hkArray_hkbNode_hkContainerTempAllocator_dtor

// @f4 0x1418b5d10
namespace ns_hkArray_dtor_hkbBehaviorLinkingUtils {
struct HavokAllocator;

struct HavokAllocatorDispatch
{
    void* allocateBlock;
    void* freeBlock;
    void* allocateBuffer;
    void* reallocateBuffer;
    void (*freeBuffer)(HavokAllocator* allocator, void* buffer, int32_t bytes);
};

struct HavokAllocator
{
    const HavokAllocatorDispatch* dispatch;
};

extern HavokAllocator hkContainerHeapAllocator_s_alloc;

struct EntryStorage
{
    void* buffer;
    int32_t count;
    int32_t capacityAndFlags;
};

struct Entry
{
    void* key;
    EntryStorage storage;
    void* metadata;
};

void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(EntryStorage* storage);

struct EntryArray
{
    Entry* entries;
    int32_t count;
    int32_t capacityAndFlags;

    void hkArray_dtor_hkbBehaviorLinkingUtils();
};

void EntryArray::hkArray_dtor_hkbBehaviorLinkingUtils()
{
    Entry* data = entries;
    for (int32_t index = count - 1; index >= 0; --index)
        hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(&data[index].storage);

    const int32_t capacity = capacityAndFlags;
    count = 0;
    if (capacity >= 0)
    {
        HavokAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->dispatch->freeBuffer(allocator, entries,
            (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Entry)));
    }
    entries = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_dtor_hkbBehaviorLinkingUtils

// @f4 0x1418b5da0
namespace ns_hkArray_hkbUtils_NodeBehaviorPair_hkContainerHeapAllocator_dtor {
// The Havok container heap allocator; slot 4 frees a buffer.
struct HeapAllocator {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char hkContainerHeapAllocator_s_alloc[];

// A 16-byte element.
struct Item1418b5da0 {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray {
    Item1418b5da0* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void hkArray_hkbUtils_NodeBehaviorPair_hkContainerHeapAllocator_dtor();
};

// hkArray::clearAndDeallocate.
void HavokArray::hkArray_hkbUtils_NodeBehaviorPair_hkContainerHeapAllocator_dtor()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<HeapAllocator*>(hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Item1418b5da0)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace ns_hkArray_hkbUtils_NodeBehaviorPair_hkContainerHeapAllocator_dtor

// @f4 0x1418b5f30
namespace ns_hkPointerMap_hkbBehaviorGraph_int_hkContainerHeapAllocator_dtor {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_hkMap(void*);
void hkMapBase_clearAndDeallocate_hkMap(void*, void*);

void hkPointerMap_hkbBehaviorGraph_int_hkContainerHeapAllocator_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate_hkMap(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_hkMap(apArg1);
}
}   // namespace ns_hkPointerMap_hkbBehaviorGraph_int_hkContainerHeapAllocator_dtor
