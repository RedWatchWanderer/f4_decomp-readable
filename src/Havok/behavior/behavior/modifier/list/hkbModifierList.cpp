// Functions of Havok/behavior/behavior/modifier/list/hkbModifierList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>
#include <stdint.h>

// @f4 0x141ef0470
namespace ns_hkbModifierList_dtor {
extern const unsigned char hkbModifierList_vftable[];
extern "C" void hkbNode_dtor(void* self);

struct AllocatorVTable
{
    void (*unknown00)();
    void (*unknown08)();
    void (*unknown10)();
    void (*unknown18)();
    void (*bufFree)(void* allocator, void* block, uint32_t byteCount);
};

struct HeapAllocator
{
    AllocatorVTable* vtable;
};

extern HeapAllocator hkContainerHeapAllocator_s_alloc;

struct hkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void DeleteThisReferencedObject();
    uint16_t m_refCount;
    uint16_t m_memSize;
};

struct ModifierArray
{
    hkReferencedObject** m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkbModifierList
{
    virtual ~hkbModifierList();
    uint8_t pad08[0x50];
    ModifierArray m_modifiers;
};

// src: PC_PDB_2019 0x141ef0470
hkbModifierList::~hkbModifierList()
{
    int count = m_modifiers.m_size;
    *(const unsigned char**)this = hkbModifierList_vftable;
    for (int index = 0; index < count; ++index)
    {
        hkReferencedObject* modifier = m_modifiers.m_data[index];
        if (modifier != nullptr && modifier->m_memSize != 0)
        {
            long* word = (long*)&modifier->m_refCount;
            long oldVal, newVal;
            do
            {
                oldVal = *word;
                newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if ((uint16_t)newVal == 0)
            {
                modifier->DeleteThisReferencedObject();
            }
        }
    }

    int capacity = m_modifiers.m_capacityAndFlags;
    m_modifiers.m_size = 0;
    if (capacity >= 0)
    {
        uint32_t byteCount = (uint32_t)capacity & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.vtable->bufFree(&hkContainerHeapAllocator_s_alloc, m_modifiers.m_data, byteCount * 8);
    }
    m_modifiers.m_data = nullptr;
    m_modifiers.m_capacityAndFlags = 0x80000000;
    hkbNode_dtor(this);
}
}   // namespace ns_hkbModifierList_dtor

// @f4 0x141ef0550
namespace ns_hkbModifierList_getMaxNumChildren {
uint32_t hkbModifierList_getMaxNumChildren(int64_t argument1,uint8_t argument2)
{
  if (((argument2 & 4) == 0) && (*(char *)(argument1 + 0x50) != '\0')) {
    return *(uint32_t *)(argument1 + 0x60);
  }
  return 0;
}
}   // namespace ns_hkbModifierList_getMaxNumChildren

// @f4 0x141ef0570
namespace ns_hkbModifierList_getChildren {
class hkbNode;
struct hkbNodeChildInfo {
  hkbNode *m_node;
  hkbNode *m_nodeClone;
  hkBool m_ignoreEvents, m_reset, m_syncToParent, m_stopped;
  hkbNodeChildInfo()
      : m_node(0), m_nodeClone(0), m_ignoreEvents(false), m_reset(false), m_syncToParent(false),
        m_stopped(false) {}
};
class hkbNode : public hkReferencedObject {
public:
  struct ChildrenInfo {
    hkArray<hkbNodeChildInfo> &m_childInfos;
  };
  char m_nodePad[0x40];
};
class hkbModifier : public hkbNode {
public:
  hkBool m_enable;
};
class hkbModifierList : public hkbModifier {
public:
  hkArray<hkbModifier *> m_modifiers;
  virtual void getChildren(int flags, ChildrenInfo &childrenInfo);
};

// src: PC_PDB_2019 0x141ef0570
void hkbModifierList::getChildren(int flags, ChildrenInfo &childrenInfo) {
  if (flags & 4) {
    return;
  }
  if (!m_enable && (flags & 1)) {
    return;
  }
  int count = 0;
  for (int i = 0, n = m_modifiers.getSize(); i < n; ++i) {
    if (m_modifiers[i]) {
      childrenInfo.m_childInfos.setSize(count + 1);
      childrenInfo.m_childInfos[count++].m_node = m_modifiers[i];
    }
  }
}
}   // namespace ns_hkbModifierList_getChildren

// @f4 0x141ef06b0
namespace ns_hkbModifierList_isValid {
struct ModifierList {
    uint8_t unk00[0x58];
    void** modifiers;
    int count;
};

void hkStringPtr_operator_assign_char(void* log, const char* message);

bool hkbModifierList_isValid(ModifierList* list, void* unused, void* log)
{
    int64_t count = list->count;
    int64_t i = 0;
    if (count > 0) {
        void** modifier = list->modifiers;
        do {
            if (*modifier == 0) {
                hkStringPtr_operator_assign_char(log, "There is a null modifier in a modifier list.");
                return false;
            }
            ++i;
            modifier = modifier + 1;
        } while (i < count);
    }
    return true;
}
}   // namespace ns_hkbModifierList_isValid

// @f4 0x141ef0700
namespace ns_hkbModifierList_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbModifierList_ctor_hkbModifierList(uint64_t, uint64_t);

void hkbModifierList_cloneNode(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x68));
  if (value1 == 0) {
    return;
  }
  hkbModifierList_ctor_hkbModifierList((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace ns_hkbModifierList_cloneNode

// @f4 0x141ef0750
namespace ns_hkbModifierList_modify {
struct Item {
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
    void** items;
    int itemCount;
};

void hkbModifierUtils_modify(void* target, void* item, void* arg, float zero);

void hkbModifierList_modify(Item* container, void* target, void* arg)
{
    int count = container->itemCount;
    for (int i = 0; i < count; ++i) {
        void* item = container->items[i];
        hkbModifierUtils_modify(target, item, arg, 0.0f);
    }
}
}   // namespace ns_hkbModifierList_modify

// @f4 0x141ef07c0
namespace ns_hkbModifierList_predictiveModify {
struct Object {
    uint64_t unk00;
};

struct Container {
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
    Object** entries;
    int32_t count;
};
void hkbModifierUtils_modify(void*,void*,void*,float);

void hkbModifierList_predictiveModify(Container* container, void* target, void* arg, float value)
{
    int64_t count = container->count;
    for (int64_t i = 0; i < count; ++i) {
        hkbModifierUtils_modify(target, (void*)(container->entries[i]), arg, value);
    }
}
}   // namespace ns_hkbModifierList_predictiveModify

// @f4 0x141ef0850
namespace ns_hkbModifierList_modifySyncInfo {
struct Local
{
    uint64_t unk00;
};

struct Context
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint16_t unk1a8;
    uint8_t unk1aa;
    uint8_t unk1ab;
    uint16_t unk1ac;
    uint8_t flag1ae;
};

struct Arg2Inner
{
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
    uint64_t unk78;
    Context* context;
};

struct Arg2
{
    Arg2Inner* inner;
    Context* directContext;
};

struct Arg1
{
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
    void** entries;
    int count;
};

struct Object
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
    virtual void unk60() = 0;
    virtual bool unk68(Arg2Inner* inner, Local* local) = 0;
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
    virtual void unkc8(Arg2* arg2, void* third) = 0;

    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint8_t flag50;
};

Object* hkbBehaviorGraph_getNodeClone(Context* context, void* element);
void hkStringPtr_ctor_void(void*);
void hkStringPtr_dtor(void*);

void hkbModifierList_modifySyncInfo(Arg1* arg1, Arg2* arg2, void* third)
{
    int count = arg1->count;
    for (int index = 0; index < count; ++index)
    {
        void** slot = &arg1->entries[index];

        Context* context = arg2->directContext;
        if (!context)
            context = arg2->inner->context;
        Object* object = hkbBehaviorGraph_getNodeClone(context, *slot);

        if (object->flag50 == 0)
            continue;

        Local local;
        hkStringPtr_ctor_void((void*)&local);

        Context* checkContext = arg2->directContext ? arg2->directContext : arg2->inner->context;
        if (checkContext->flag1ae == 0 || object->unk68(arg2->inner, &local))
            object->unkc8(arg2, third);

        hkStringPtr_dtor((void*)&local);
    }
}
}   // namespace ns_hkbModifierList_modifySyncInfo

// @f4 0x141ef0930
namespace ns_hkbModifierList_addModifier {
class hkMemoryAllocator;
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkArrayUtil {
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

struct hkContainerHeapAllocator {};

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void pushBack(const T& val) {
        if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
        }
        m_data[m_size++] = val;
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual ~hkReferencedObject() {}

    union {
        struct {
            mutable uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        mutable uint32_t m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags == 0) return;
        uint32_t oldVal, newVal;
        do {
            oldVal = m_memSizeAndRefCount;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while ((uint32_t)_InterlockedCompareExchange((long*)&m_memSizeAndRefCount, (long)newVal, (long)oldVal) != oldVal);
    }
};

class hkbModifier : public hkReferencedObject {
public:
    char m_padModifier[88 - sizeof(hkReferencedObject)];
};

class hkbModifierList : public hkbModifier {
public:
    hkArray<hkbModifier*, hkContainerHeapAllocator> m_modifiers;

    void addModifier(hkbModifier* modifier);
};

// src: PC_PDB_2019 0x141ef0930
void hkbModifierList::addModifier(hkbModifier* modifier)
{
    m_modifiers.pushBack(modifier);
    modifier->addReference();
}
}   // namespace ns_hkbModifierList_addModifier

// @f4 0x141ef09b0
namespace ns_hkbModifierList_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x141ef09b0

// Passed by value to constructors of Havok objects that are being read from a
// file, so that they can tell loading from ordinary construction.
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

// Tells the behavior graph which kind of node this is.
enum hkbNodeType : unsigned char
{
    HKB_NODE_TYPE_MODIFIER_LIST = 0x52
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag flag);

    void* m_data;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void getClassType();

    unsigned int m_referenceCount;    // 0x08
    unsigned int m_memSizeAndFlags;   // 0x0c
};

class hkbBindable : public hkReferencedObject
{
public:
    void* m_variableBindingSet;        // 0x10
    void* m_bindingData;               // 0x18
    int m_numBindings;                 // 0x20
    int m_bindingCapacityAndFlags;     // 0x24
    bool m_areBindingsFinalized;       // 0x28
};

class hkbNode : public hkbBindable
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);

    unsigned __int64 m_userData;       // 0x30
    hkStringPtr m_name;                // 0x38
    unsigned short m_id;               // 0x40
    signed char m_cloneState;          // 0x42
    hkbNodeType m_type;                // 0x43
    void* m_nodeInfo;                  // 0x48
};

class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkFinishLoadedObjectFlag flag) : hkbNode(flag) {}
};

class hkbModifierList : public hkbModifier
{
public:
    hkbModifierList(hkFinishLoadedObjectFlag flag);

    void* m_modifiers;                 // 0x58
    int m_numModifiers;                // 0x60
    int m_modifiersCapacityAndFlags;   // 0x64
};

hkbModifierList::hkbModifierList(hkFinishLoadedObjectFlag flag)
    : hkbModifier(flag)
{
    // A loaded modifier has to be tagged with its type again.
    if (flag.m_finishing)
        m_type = HKB_NODE_TYPE_MODIFIER_LIST;
}
}   // namespace ns_hkbModifierList_ctor_hkFinishLoadedObjectFlag

// @f4 0x141ef09e0
namespace ns_hkMemoryAllocator_bufAlloc_hkbModifier {
struct Allocator {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* allocate(uint32_t* size);
};

void* hkMemoryAllocator_bufAlloc_hkbModifier(Allocator* allocator, uint32_t* size)
{
    uint32_t bytes = *size << 3;
    void* result = allocator->allocate(&bytes);
    *size = (int)bytes / 8;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkbModifier

// @f4 0x141ef0ad0
namespace ns_hkArray_hkbModifier_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141ef0ad0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkbModifier_hkContainerHeapAllocator_dtor

// @f4 0x141ef0b40
namespace ns_hkbModifierList_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkbModifierList_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbModifierList_operator_new

// @f4 0x141ef0b70
namespace ns_hkbModifierList_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbModifierList_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbModifierList_operator_delete

// @f4 0x141ef0bc0
namespace ns_hkArray_hkbModifier_hkContainerHeapAllocator_operator_assign {
struct hkMemoryAllocator {
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" {
    extern char hkContainerHeapAllocator_s_alloc[];
}

struct hkArray {
    void** m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x141ef0bc0
hkArray& hkArray::operator=(const hkArray& a) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < a.m_size) {
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(m_data, cap * (int)sizeof(void*));
        }
        int req = a.m_size * (int)sizeof(void*);
        m_data = (void**)((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufAlloc(req);
        m_capacityAndFlags = req / (int)sizeof(void*);
    }
    int n = a.m_size;
    m_size = n;
    void** dst = m_data;
    void** src = a.m_data;
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return *this;
}
}   // namespace ns_hkArray_hkbModifier_hkContainerHeapAllocator_operator_assign

// @f4 0x141ef0c90
namespace ns_hkbModifierList_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbModifierList_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkbModifierList_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x68 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbModifierList_scalar_deleting_dtor

// @f4 0x141ef0cf0
namespace ns_hkArrayBase_hkbModifier_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_hkbModifier_clearAndDeallocate(ValueBuffer* buffer, Allocator* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkbModifier_clearAndDeallocate

// @f4 0x141ef0d50
namespace ns_hkArrayBase_hkbModifier_pushBack {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hkbModifier;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141ef0d50
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkbModifier*>::_pushBack(hkMemoryAllocator& alloc, hkbModifier* const& t);
}   // namespace ns_hkArrayBase_hkbModifier_pushBack

// @f4 0x141ef0db0
namespace ns_hkArray_hkbModifier_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x141ef0db0

extern char hkContainerHeapAllocator_s_alloc[];

class HeapAllocator {
public:
    virtual void Method0();
    virtual void Method1();
    virtual void Method2();
    virtual void Method3();
    virtual void Free(void* p, int size);
};

class ModifierArray {
public:
    void** m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArray_hkbModifier_hkContainerHeapAllocator_clearAndDeallocate(ModifierArray* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        HeapAllocator* allocator = reinterpret_cast<HeapAllocator*>(hkContainerHeapAllocator_s_alloc);
        allocator->Free(self->m_data,
            (self->m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(void*)));
        self->m_data = 0;
        self->m_capacityAndFlags = 0x80000000;
        return;
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_hkbModifier_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141ef0e40
namespace ns_hkArrayBase_hkbModifier_copyFromArray {
// src: PC_PDB_2019 0x141ef0e40

struct hkMemoryAllocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void* bufAlloc(int32_t& reqNumBytesInOut);
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void** m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

hkArrayBase* target(hkArrayBase* self, hkMemoryAllocator& alloc, const hkArrayBase& other) {
    uint32_t capFlags = self->m_capacityAndFlags;
    int32_t cap = static_cast<int32_t>(capFlags & 0x3FFFFFFFu);
    if (cap < other.m_size) {
        if (static_cast<int32_t>(capFlags) >= 0) {
            alloc.blockFree(self->m_data, cap * 8);
        }
        int32_t req = other.m_size * 8;
        self->m_data = static_cast<void**>(alloc.bufAlloc(req));
        self->m_capacityAndFlags = static_cast<uint32_t>(req / 8);
    }
    int32_t n = other.m_size;
    self->m_size = n;
    void** dst = self->m_data;
    void* const* src = other.m_data;
    for (int32_t i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return self;
}
}   // namespace ns_hkArrayBase_hkbModifier_copyFromArray

// @f4 0x141ef0f20
namespace ns_hkArray_hkbModifier_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hkbModifier_hkContainerHeapAllocator_pushBack
