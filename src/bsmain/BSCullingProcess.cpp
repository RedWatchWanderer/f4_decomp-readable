// Functions of bsmain/BSCullingProcess in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"

// @f4 0x141cce2e0
namespace ns_BSCullingProcess_ProcessNonRecurse_NiAVObject {
struct Event
{
    char pad000[0xb0];
    char key[0x0c];             // 0xb0
    uint32_t pending;           // 0xbc
    char pad0c0[0x108 - 0xc0];
    uint64_t flags;             // 0x108

    bool IsForced() const { return (flags >> 11) & 1; }
    bool IsPriority() const { return (flags >> 26) & 1; }
    bool IsSuppressed() const { return (flags >> 39) & 1; }
};

struct Filter
{
    char pad000[0xc4];
    uint32_t active;            // 0xc4
    char pad0c8[0xcc - 0xc8];
    uint8_t passAll;            // 0xcc
};

bool BSCompoundFrustum_Process_NiAVObject(Filter* filter, Event* evt);
void BSCompoundFrustum_GetActivePlaneState(Filter* filter, uint32_t* state, uint32_t count);
void BSCompoundFrustum_SetActivePlaneState(Filter* filter, uint32_t* state, uint32_t count);

class Handler
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void Dispatch(Event* evt);    // 0xe0
    virtual void v29();
    virtual void v30();
    virtual bool Accepts(char* key);                // 0xf8

    void BSCullingProcess_ProcessNonRecurse_NiAVObject(Event* evt);

    char pad008[0x9c - 0x08];
    uint32_t mode;              // 0x9c
    char pad0a0[0x11e - 0xa0];
    uint8_t locked;             // 0x11e
    char pad11f[0x158 - 0x11f];
    uint32_t state;             // 0x158
    char pad15c[0x188 - 0x15c];
    Filter* filter;   // 0x188
};

void Handler::BSCullingProcess_ProcessNonRecurse_NiAVObject(Event* evt)
{
    if (evt->pending == 0 && !evt->IsForced())
        return;
    uint32_t current = state;
    if (current - 1 > 1)
    {
        if (evt->IsPriority() && !locked && current != 4)
        {
            if (!evt->IsSuppressed())
                Dispatch(evt);
        }
        else if (filter && filter->active && current != 3)
        {
            if (evt->IsForced())
            {
                Dispatch(evt);
                return;
            }
            uint32_t saved[0x100];
            BSCompoundFrustum_GetActivePlaneState(filter, saved, 0x100);
            uint32_t savedMode = mode;
            if ((filter->passAll || Accepts(evt->key)) && BSCompoundFrustum_Process_NiAVObject(filter, evt))
                Dispatch(evt);
            BSCompoundFrustum_SetActivePlaneState(filter, saved, 0x100);
            mode = savedMode;
        }
        else if (evt->IsForced() || mode == 0 || Accepts(evt->key))
        {
            Dispatch(evt);
        }
    }
    else if (current == 1)
    {
        Dispatch(evt);
    }
}
}   // namespace ns_BSCullingProcess_ProcessNonRecurse_NiAVObject

// @f4 0x141cce490
namespace ns_BSCullingProcess_ProcessNonRecurse_NiCamera_NiAVObject {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct NiCamera {
    unsigned char pad[0x160];
    unsigned char bounds[0x20];     // 0x160
};

class Accumulator {
public:
    virtual void slot0();
    virtual void DeleteThis();
    volatile long refCount;         // 0x08
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void slot40(NiCamera* node);
};

void NiCullingProcess_SetFrustum(void* self, void* bounds);
void NiFrustumPlanes_operator_assign(void* dest, void* src);
class NiAVObject;

class BSCullingProcess {
public:
    virtual void c0();
    virtual void c1();
    virtual void c2();
    virtual void c3();
    virtual void c4();
    virtual void c5();
    virtual void c6();
    virtual void c7();
    virtual void c8();
    virtual void c9();
    virtual void c10();
    virtual void c11();
    virtual void c12();
    virtual void c13();
    virtual void c14();
    virtual void c15();
    virtual void c16();
    virtual void c17();
    virtual void c18();
    virtual void c19();
    virtual void c20();
    virtual void c21();
    virtual void c22();
    virtual void c23();
    virtual void c24();
    virtual void c25();
    void ProcessNonRecurse(const NiCamera* apCamera, NiAVObject* apScene);
    void ProcessNonRecurse(NiAVObject* apScene);

    unsigned char pad08[8];
    void* current;                  // 0x10
    NiCamera* node;       // 0x18
    unsigned char pad20[0x3c - 0x20];
    unsigned char block3c[0x70];    // 0x3c
    unsigned char blockac[0x11f - 0xac];
    unsigned char flag11f;          // 0x11f
    unsigned char pad120[0x190 - 0x120];
    Accumulator* notified;   // 0x190
};

// src: PC_PDB_2019 0x141cce490
void BSCullingProcess::ProcessNonRecurse(const NiCamera* apCamera, NiAVObject* apScene)
{
    if (apCamera && apScene) {
        node = const_cast<NiCamera*>(apCamera);
        NiCullingProcess_SetFrustum(this, const_cast<unsigned char*>(apCamera->bounds));
        if (flag11f)
            NiFrustumPlanes_operator_assign(block3c, blockac);
        Accumulator* ref = notified;
        if (ref) {
            _InterlockedIncrement(&ref->refCount);
            ref->slot40(const_cast<NiCamera*>(apCamera));
        }
        ProcessNonRecurse(apScene);
        if (ref && AtomicDecrement(&ref->refCount) == 0)
            ref->DeleteThis();
    }
}
}   // namespace ns_BSCullingProcess_ProcessNonRecurse_NiCamera_NiAVObject

// @f4 0x141cce540
namespace ns_BSCullingProcess_AppendVirtual {
struct Arg;
// Takes the forwarded argument.  src: reasoned name
struct Part {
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
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Unknown26();
    virtual void Unknown27();
    virtual void Unknown28();
    virtual void Unknown29();
    virtual void Unknown30();
    virtual void Unknown31();
    virtual void Unknown32();
    virtual void Unknown33();
    virtual void Unknown34();
    virtual void Unknown35();
    virtual void Unknown36();
    virtual void Unknown37();
    virtual void Unknown38();
    virtual void Unknown39();
    virtual void Unknown40();
    virtual void Unknown41();
    virtual void Unknown42();
    virtual void Unknown43();
    virtual void Unknown44();
    virtual void Handle(Arg* arg) = 0;  // vtable +0x168
};

// An object with an optional part at +0x190.  src: reasoned name
struct Owner {
    char unknown000[0x190];
    Part* part;

    void BSCullingProcess_AppendVirtual(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void Owner::BSCullingProcess_AppendVirtual(Arg* arg)
{
    if (part)
        part->Handle(arg);
}
}   // namespace ns_BSCullingProcess_AppendVirtual

// @f4 0x141cce560
namespace ns_BSCullingProcess_AppendNonAccum {
class BSCullingProcess;

void BSCullingProcess_AppendNonAccum(BSCullingProcess*)
{
}
}   // namespace ns_BSCullingProcess_AppendNonAccum

// @f4 0x141cce570
namespace ns_BSCullingProcess_PushCullMode {
uint32_t BSCullingProcess_PushCullMode(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x184);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x158);
    *reinterpret_cast<uint32_t*>(arg1 + (static_cast<uint64_t>(value1) * 4) + 0x15c) = value2;
    *reinterpret_cast<uint32_t*>(arg1 + 0x184) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x184) + 1);
    *reinterpret_cast<uint32_t*>(arg1 + 0x158) = static_cast<uint32_t>(arg2);
    return value2;
}
}   // namespace ns_BSCullingProcess_PushCullMode

// @f4 0x141cce5a0
namespace ns_BSCullingProcess_PopCullMode {
struct Stack {
    char unk000[0x158];
    unsigned int current;     // 158
    unsigned int saved[10];   // 15c
    unsigned int depth;       // 184
};

// src: reasoned; pops one level and restores the saved value of the level below. Name unknown.
void BSCullingProcess_PopCullMode(Stack* stack)
{
    --stack->depth;
    stack->current = stack->saved[stack->depth];
}
}   // namespace ns_BSCullingProcess_PopCullMode

// @f4 0x141cce710
namespace ns_BSCullingProcess_ClearSharedMap {
struct ClearEntry {
    void* key;
    void* value;
    void* next;
};

struct ClearableTable {
    uint8_t unk000[0x12c];
    uint32_t count;
    uint32_t unk130;
    uint32_t unk134;
    uint8_t unk138[0x10];
    ClearEntry* buckets;
};

void BSTScatterTableKernel_NoOpFunctor_NiAVObject_bool(ClearEntry* entry, void** value);

void BSCullingProcess_ClearSharedMap(ClearableTable* table)
{
    ClearEntry* entry = table->buckets;
    uint32_t remaining;
    if (entry != 0) {
        remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    BSTScatterTableKernel_NoOpFunctor_NiAVObject_bool(entry, &entry->value);
                    entry->next = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
    } else {
        remaining = 0;
        table->count = 0;
    }
    table->unk130 = table->count;
    table->unk134 = table->count;
}
}   // namespace ns_BSCullingProcess_ClearSharedMap

// @f4 0x141cce850
namespace ns_BSCullingProcess_TestBaseVisibility_BSOcclusionPlane {
struct Object;

struct Member3c_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
	char pad20[0x1c];
	Member3c_Object k3c;
};

void BSOcclusionPlane_WithinFrustumDistFirst(unsigned __int64, void*, unsigned __int64);

void BSCullingProcess_TestBaseVisibility_BSOcclusionPlane(Object* apThis, unsigned __int64 auiArg1)
{
	BSOcclusionPlane_WithinFrustumDistFirst(auiArg1, &apThis->k3c, apThis->u18 + 0xa0);
}
}   // namespace ns_BSCullingProcess_TestBaseVisibility_BSOcclusionPlane

// @f4 0x141cce870
namespace ns_BSCullingProcess_TestBaseVisibility_BSMultiBound {
struct Arg1;
class Type1_18;
struct Object;

struct Arg1
{
	char pad00[0x18];
	Type1_18* p18;
};

class Type1_18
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
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44(void*, Object*);
};

struct Member3c_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x3c];
	Member3c_Object k3c;
};

void BSCullingProcess_TestBaseVisibility_BSMultiBound(Object* apThis, Arg1* apArg1)
{
	apArg1->p18->V44(&apThis->k3c, apThis);
}
}   // namespace ns_BSCullingProcess_TestBaseVisibility_BSMultiBound

// @f4 0x141cce890
namespace ns_BSCullingProcess_TestBaseVisibility_BSMultiBoundShape {
struct Object {
    char unk00[0x3c];
    char part[4];  // 3c
};

class Target {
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
    virtual void* Slot44(void* part);
};

// src: reasoned; slot 44 of the target with this object +0x3c part. Name unknown.
void* BSCullingProcess_TestBaseVisibility_BSMultiBoundShape(Object* object, Target* target)
{
    return target->Slot44(object->part);
}
}   // namespace ns_BSCullingProcess_TestBaseVisibility_BSMultiBoundShape

// @f4 0x141cce8b0
namespace ns_lambda_b7c0f22d_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_b7c0f22d_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_lambda_b7c0f22d_ctor

// @f4 0x141cce8d0
namespace ns_lambda_b7c0f22d_operator_call {
uint64_t BSCullingGroup_AddP1(uint64_t, uint64_t, uint64_t, uint8_t, uint8_t, uint8_t, uint64_t);

uint8_t lambda_b7c0f22d_operator_call(uint64_t arg1, uint64_t arg2)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg2 + 0x18);
    if (!((value1 & 1) != 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2 + 0x18);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value3);
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
        BSCullingGroup_AddP1(value4, value6, arg2, (static_cast<uint8_t>((value2 >> 2)) & 1), (static_cast<uint8_t>((value2 >> 4)) & 1), (static_cast<uint8_t>((value2 >> 3)) & 1), value5);
        return 1;
    }
    return 1;
}
}   // namespace ns_lambda_b7c0f22d_operator_call

// @f4 0x141cce930
namespace ns_CullingJob_InitSDM {
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context

extern void* BSTSingletonSDMBase_pinstanceS_347;
extern void* BSTSingletonSDMBase_pinstanceS_348;
extern void* BSTSingletonSDMBase_pinstanceS_346;
extern char BSTSingletonSDMOpStaticBuffer_CullingJob_BatchCull_QBuffer_cBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_217;
extern char cBuffer_8_BSCullingProcess_2;
extern uint32_t cBuffer_152_BSCullingProcess_2;
extern char BSTSingletonSDMOpStaticBuffer_CullerArenaScrapHeap_QBuffer_cBuffer;
extern char cBuffer_8_BSCullingProcess;
extern uint32_t cBuffer_152_BSCullingProcess;

void* CullingJob_BatchCull_ctor(void* arg) throw();
uint32_t ScrapHeap_QMaxMemory() throw();
void ScrapHeap_ctor(void* self, uint32_t a, uint32_t b) throw();

struct Scoped
{
    explicit Scoped(uint32_t c) throw() : saved(etMemContextS_2) { etMemContextS_2 = c; }
    ~Scoped() throw() { etMemContextS_2 = saved; }
    uint32_t saved;
};

void CullingJob_InitSDM()
{
    Scoped scope(0x18);
    if (!BSTSingletonSDMBase_pinstanceS_347)
        BSTSingletonSDMBase_pinstanceS_347 = CullingJob_BatchCull_ctor(&BSTSingletonSDMOpStaticBuffer_CullingJob_BatchCull_QBuffer_cBuffer);
    if (!BSTSingletonSDMBase_pinstanceS_348)
    {
        BSTSingletonSDMBase_pinstanceS_348 = &BSTSingletonSDMOpStaticBuffer_cBuffer_217;
        ScrapHeap_ctor(&cBuffer_8_BSCullingProcess_2, ScrapHeap_QMaxMemory(), 0x10000);
        cBuffer_152_BSCullingProcess_2 = 0;
        BSTSingletonSDMBase_pinstanceS_348 = &BSTSingletonSDMOpStaticBuffer_cBuffer_217;
    }
    if (!BSTSingletonSDMBase_pinstanceS_346)
    {
        BSTSingletonSDMBase_pinstanceS_346 = &BSTSingletonSDMOpStaticBuffer_CullerArenaScrapHeap_QBuffer_cBuffer;
        ScrapHeap_ctor(&cBuffer_8_BSCullingProcess, ScrapHeap_QMaxMemory(), 0x40000);
        cBuffer_152_BSCullingProcess = 0;
        BSTSingletonSDMBase_pinstanceS_346 = &BSTSingletonSDMOpStaticBuffer_CullerArenaScrapHeap_QBuffer_cBuffer;
    }
}
}   // namespace ns_CullingJob_InitSDM

// @f4 0x141ccea20
namespace ns_CullingJob_KillSDM {
uint64_t ScrapHeap_dtor(uint64_t);
uint64_t CullingJob_BatchCull_dtor(uint64_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_347;
extern uint64_t BSTSingletonSDMBase_pinstanceS_348;
extern uint64_t BSTSingletonSDMBase_pinstanceS_346;

void CullingJob_KillSDM()
{
    const uint64_t value41 = BSTSingletonSDMBase_pinstanceS_347;
    if (!(value41 == 0)) {
        CullingJob_BatchCull_dtor(value41);
        BSTSingletonSDMBase_pinstanceS_347 = 0;
    }
    const uint64_t value321 = BSTSingletonSDMBase_pinstanceS_348;
    if (!(value321 == 0)) {
        ScrapHeap_dtor((value321 + 8));
        BSTSingletonSDMBase_pinstanceS_348 = 0;
    }
    const uint64_t value641 = BSTSingletonSDMBase_pinstanceS_346;
    if (!(value641 == 0)) {
        ScrapHeap_dtor((value641 + 8));
        BSTSingletonSDMBase_pinstanceS_346 = 0;
    }
}
}   // namespace ns_CullingJob_KillSDM

// @f4 0x141ccebf0
namespace ns_AccumulatePassesFromArena_BSCullingProcess {
struct RenderObject;
struct Visibility {
  unsigned char result, flagged, start, finish, marked;
};
struct PlaneSet {
  float planes[6][4];
};
struct CullingWork {
  PlaneSet frustum;
  float bounds[2048];
  RenderObject *objects[512];
  Visibility visible[512];
  void *context;
  unsigned count;
  unsigned char mode[3];
  bool skipOverride;
};
struct Bound {
  float center[3], radius;
};
struct SceneParent {
  unsigned char transform[0xb0];
  Bound worldBound;
};
struct RenderObject {
  virtual ~RenderObject();
  virtual void DeleteThis();
  virtual const void *GetRTTI() const;
  unsigned char niObject[0x20];
  SceneParent *parent;
  unsigned char geometryState[0x128];
  unsigned char kind;
  unsigned char groupState[0x77];
  unsigned instanceCount;
};
struct CullingProcess;
struct CullingMethods {
  void *operations[43];
  void (*setBound)(CullingProcess *, const Bound *, bool);
  void (*resetBound)(CullingProcess *);
  void (*append)(CullingProcess *, RenderObject *);
};
struct CullingProcess {
  CullingMethods *methods;
  void *camera;
  void *test;
};
template <class T, unsigned Capacity> struct BlockQueue {
  struct Block {
    T items[Capacity];
    Block *next;
  };
  struct Iterator {
    T *item;
    Block *block;
    Iterator(const Iterator &source) : item(source.item), block(source.block) {}
    Iterator(T *value, Block *owner) : item(value), block(owner) {}
    Iterator &operator++() {
      ++item;
      if (item >= block->items + Capacity) {
        block = block->next;
        if (block)
          item = block->items;
      }
      return *this;
    }
    T &operator*() const { return *item; }
    bool operator!=(const Iterator &other) const { return item != other.item; }
  };
  Block *first;
  Block **appendLink;
  Block *last;
  Block *freeBlocks;
  T *write;
  T *read;
  unsigned count;

  Iterator end() const {
    T *value = write;
    if (last && value >= last->items + Capacity && last->next)
      value = last->next->items;
    return Iterator(value, nullptr);
  }
  Iterator begin() const {
    return read == write ? end() : Iterator(first ? read : nullptr, first);
  }
};

typedef BlockQueue<CullingWork, 1> WorkQueue;
extern bool BSShaderAccumulator_IsGroupingAlphas(CullingProcess *);
extern bool BSPreCulledObjects_QEnabled();
extern int anonymous_namespace_AccumulatePassesFromArena_idothis;
extern char NVFlex_DebrisInstanceGroup_ms_RTTI;
extern bool BSMultiStreamInstanceTriShape_CullGroups(RenderObject *, CullingWork *, void *);
extern bool NVFlex_DebrisInstanceGroup_CullInstances_BSCuller(RenderObject *, CullingWork *);
extern bool BSInstanceGroup_CullInstances(RenderObject *, CullingWork *);

void AccumulatePassesFromArena_BSCullingProcess(WorkQueue *queue, CullingProcess *process) {
  int instanceIndex = -1;
  RenderObject *group = nullptr;
  bool appended = true;
  for (CullingWork &item : *queue) {
    CullingWork *work = &item;
    for (unsigned i = 0; i < work->count; ++i) {
      RenderObject *object = work->objects[i];

      if (work->visible[i].finish)
        process->methods->resetBound(process);
      if (work->visible[i].start) {
        if (BSShaderAccumulator_IsGroupingAlphas(process))
          process->methods->resetBound(process);
        if (object->parent)
          process->methods->setBound(process, &object->parent->worldBound,
                                     false);
      }
      if ((!BSPreCulledObjects_QEnabled() || work->skipOverride) &&
          (group || object->kind == 15)) {
        unsigned scanIndex = 0;
        if (!group) {
          group = object;
          appended = false;
          scanIndex = 1;
        } else if (appended) {
          const unsigned remaining = group->instanceCount - instanceIndex;
          if (i + remaining > work->count) {
            instanceIndex += work->count - i;
            i = work->count;
          } else {
            i = i + remaining - 1;
            appended = false;
            instanceIndex = -1;
            group = nullptr;
          }
        }
        if (group && !appended) {
          unsigned count = group->instanceCount;
          unsigned start = instanceIndex < 0 ? 0 : instanceIndex;
          unsigned remaining = count - start;
          unsigned char visible = 0;
          scanIndex += i;
          unsigned instance = start;
          while (!visible && instance < count && scanIndex < work->count) {
            visible = work->visible[scanIndex].result |
                      work->visible[scanIndex].flagged;
            ++instance;
            ++scanIndex;
          }
          if (visible) {
            appended = true;
            process->methods->append(process, group);
          }
          if (i + remaining + (instanceIndex < 0) <= work->count) {
            i += group->instanceCount -
                 (instanceIndex + 1 < 0 ? 0 : instanceIndex + 1);
            instanceIndex = -1;
            appended = false;
            group = nullptr;
          } else {
            instanceIndex += work->count - i;
            i = work->count - 1;
          }
        }
      } else if (work->visible[i].result | work->visible[i].flagged) {
        if (anonymous_namespace_AccumulatePassesFromArena_idothis && object->kind == 10) {
          if (!process->test || BSMultiStreamInstanceTriShape_CullGroups(object, work, process->test)) {
            process->methods->append(process, object);
          }
        } else if (object->kind == 14) {
          if (object->GetRTTI() == &NVFlex_DebrisInstanceGroup_ms_RTTI) {
            if (NVFlex_DebrisInstanceGroup_CullInstances_BSCuller(object, work)) {
              process->methods->append(process, object);
            }
          } else if (object->kind == 14) {
            if (BSInstanceGroup_CullInstances(object, work)) {
              process->methods->append(process, object);
            }
          } else {
            process->methods->append(process, object);
          }
        } else {
          process->methods->append(process, object);
        }
      }
    }
  }
}
}   // namespace ns_AccumulatePassesFromArena_BSCullingProcess

// @f4 0x141ccefb0
namespace ns_AccumulatePassesFromArena_BSCullingProcess_2 {
struct RenderObject;
struct Visibility {
  unsigned char result, flagged, start, finish, marked;
};
struct PlaneSet {
  float planes[6][4];
};
struct CullingWork {
  PlaneSet frustum;
  float bounds[2048];
  RenderObject *objects[512];
  Visibility visible[512];
  void *context;
  unsigned count;
  unsigned char mode[3];
  bool skipOverride;
};
struct Bound {
  float center[3], radius;
};
struct SceneParent {
  unsigned char transform[0xb0];
  Bound worldBound;
};
struct RenderObject {
  virtual ~RenderObject();
  virtual void DeleteThis();
  virtual const void *GetRTTI() const;
  unsigned char niObject[0x20];
  SceneParent *parent;
  unsigned char geometryState[0x128];
  unsigned char kind;
  unsigned char groupState[0x77];
  unsigned instanceCount;
};
struct CullingProcess;
struct CullingMethods {
  void *operations[43];
  void (*setBound)(CullingProcess *, const Bound *, bool);
  void (*resetBound)(CullingProcess *);
  void (*append)(CullingProcess *, RenderObject *);
};
struct CullingProcess {
  CullingMethods *methods;
  void *camera;
  void *test;
};
template <class T, unsigned Capacity> struct BlockQueue {
  struct Block {
    T items[Capacity];
    Block *next;
  };
  struct Iterator {
    T *item;
    Block *block;
    Iterator(const Iterator &source) : item(source.item), block(source.block) {}
    Iterator(T *value, Block *owner) : item(value), block(owner) {}
    Iterator &operator++() {
      ++item;
      if (item >= block->items + Capacity) {
        block = block->next;
        if (block)
          item = block->items;
      }
      return *this;
    }
    T &operator*() const { return *item; }
    bool operator!=(const Iterator &other) const { return item != other.item; }
  };
  Block *first;
  Block **appendLink;
  Block *last;
  Block *freeBlocks;
  T *write;
  T *read;
  unsigned count;

  Iterator end() const {
    T *value = write;
    if (last && value >= last->items + Capacity && last->next)
      value = last->next->items;
    return Iterator(value, nullptr);
  }
  Iterator begin() const {
    return read == write ? end() : Iterator(first ? read : nullptr, first);
  }
};

typedef BlockQueue<CullingWork, 1> WorkQueue;
extern bool BSShaderAccumulator_IsGroupingAlphas(CullingProcess *);
extern bool BSPreCulledObjects_QEnabled();
extern int anonymous_namespace_AccumulatePassesFromArena_idothis_2;
extern char NVFlex_DebrisInstanceGroup_ms_RTTI;
extern bool BSMultiStreamInstanceTriShape_CullGroups(RenderObject *, CullingWork *, void *);
extern bool NVFlex_DebrisInstanceGroup_CullInstances_BSCuller(RenderObject *, CullingWork *);
extern bool BSInstanceGroup_CullInstances(RenderObject *, CullingWork *);

void AccumulatePassesFromArena_BSCullingProcess_2(WorkQueue *queue, CullingProcess *process) {
  int instanceIndex = -1;
  RenderObject *group = nullptr;
  bool appended = true;
  for (CullingWork &item : *queue) {
    CullingWork *work = &item;
    for (unsigned i = 0; i < work->count; ++i) {
      RenderObject *object = work->objects[i];

      if (work->visible[i].finish)
        process->methods->resetBound(process);
      if (work->visible[i].start) {
        if (BSShaderAccumulator_IsGroupingAlphas(process))
          process->methods->resetBound(process);
        if (object->parent)
          process->methods->setBound(process, &object->parent->worldBound,
                                     false);
      }
      if ((!BSPreCulledObjects_QEnabled() || work->skipOverride) &&
          (group || object->kind == 15)) {
        unsigned scanIndex = 0;
        if (!group) {
          group = object;
          appended = false;
          scanIndex = 1;
        } else if (appended) {
          const unsigned remaining = group->instanceCount - instanceIndex;
          if (i + remaining > work->count) {
            instanceIndex += work->count - i;
            i = work->count;
          } else {
            i = i + remaining - 1;
            appended = false;
            instanceIndex = -1;
            group = nullptr;
          }
        }
        if (group && !appended) {
          unsigned count = group->instanceCount;
          unsigned start = instanceIndex < 0 ? 0 : instanceIndex;
          unsigned remaining = count - start;
          unsigned char visible = 0;
          scanIndex += i;
          unsigned instance = start;
          while (!visible && instance < count && scanIndex < work->count) {
            visible = work->visible[scanIndex].result |
                      work->visible[scanIndex].flagged;
            ++instance;
            ++scanIndex;
          }
          if (visible) {
            appended = true;
            process->methods->append(process, group);
          }
          if (i + remaining + (instanceIndex < 0) <= work->count) {
            i += group->instanceCount -
                 (instanceIndex + 1 < 0 ? 0 : instanceIndex + 1);
            instanceIndex = -1;
            appended = false;
            group = nullptr;
          } else {
            instanceIndex += work->count - i;
            i = work->count - 1;
          }
        }
      } else if (work->visible[i].result | work->visible[i].flagged) {
        if (anonymous_namespace_AccumulatePassesFromArena_idothis_2 && object->kind == 10) {
          if (!process->test || BSMultiStreamInstanceTriShape_CullGroups(object, work, process->test)) {
            process->methods->append(process, object);
          }
        } else if (object->kind == 14) {
          if (object->GetRTTI() == &NVFlex_DebrisInstanceGroup_ms_RTTI) {
            if (NVFlex_DebrisInstanceGroup_CullInstances_BSCuller(object, work)) {
              process->methods->append(process, object);
            }
          } else if (object->kind == 14) {
            if (BSInstanceGroup_CullInstances(object, work)) {
              process->methods->append(process, object);
            }
          } else {
            process->methods->append(process, object);
          }
        } else {
          process->methods->append(process, object);
        }
      }
    }
  }
}
}   // namespace ns_AccumulatePassesFromArena_BSCullingProcess_2

// @f4 0x141ccf510
namespace ns_BSFadeNode_ForEachGeomArrayItem_lambda_b7c0f22d {
struct Entry
{
    char data[0x10];        // 0x00
    void* value;            // 0x10
    uint32_t flags;         // 0x18
    char pad1c[4];

    bool IsSkipped() const { return (flags & 1) != 0; }
    bool Bit2() const { return (flags >> 2) & 1; }
    bool Bit3() const { return (flags >> 3) & 1; }
    bool Bit4() const { return (flags >> 4) & 1; }
};

struct Owner
{
    char pad[0x168];
    Entry* entries;   // 0x168
    char pad170[8];
    uint32_t count;             // 0x178

    Entry* begin() { return count == 0 ? 0 : entries; }
    Entry* end() { return count == 0 ? 0 : entries + count; }
};

struct Context
{
    void* first;
    void** second;
};

void BSCullingGroup_AddP1(void* first, void* value, Entry* entry, bool bit2, bool bit4, bool bit3, void* extra);

void BSFadeNode_ForEachGeomArrayItem_lambda_b7c0f22d(Owner* owner, Context* ctx)
{
    Entry* it = owner->begin();
    Entry* last = owner->end();
    for (; it != last; ++it)
    {
        if (!it->IsSkipped())
            BSCullingGroup_AddP1(ctx->first, it->value, it, it->Bit2(), it->Bit4(), it->Bit3(), *ctx->second);
    }
}
}   // namespace ns_BSFadeNode_ForEachGeomArrayItem_lambda_b7c0f22d

// @f4 0x141ccf5c0
namespace ns_BSTScatterTableKernel_GetAt_BSCullingProcess {
// Scatter-table lookup: finds the entry for a key in a bucket chain and copies out its byte value.

struct ScatterEntry
{
    unsigned long long key;
    unsigned char value;
    ScatterEntry* next;
};

struct ScatterTable
{
    unsigned int unk00;
    unsigned int capacity;
    unsigned int free;
    unsigned int unk0C;
    ScatterEntry* sentinel;

    ScatterEntry* FindEntry(ScatterEntry* entries, unsigned int hash, const unsigned long long& key) const
    {
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                    if (!entry)
                        break;
                } while (entry != sentinel);
            }
        }
        return result;
    }
};

bool BSTScatterTableKernel_GetAt_BSCullingProcess(ScatterTable* table, ScatterEntry* entries, unsigned int hash, const unsigned long long* key, unsigned char* out)
{
    ScatterEntry* entry = table->FindEntry(entries, hash, *key);
    bool found = entry != 0;
    if (found)
        *out = entry->value;
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSCullingProcess

// @f4 0x141ccf630
namespace ns_BSTScatterTableBase_KillTable_void_NiAVObject_bool_bool {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];

extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* a, void* b, int c);

// One 0x18-byte entry in the owner's array.
struct Entry {
    uint64_t unk00;
    void* unk08;
    void* handle;   // +0x10
};

// The owning container.
struct Owner {
    uint32_t unk00;
    int count;      // +4
    int lastA;      // +8
    int lastB;      // +0xc
    uint64_t unk10;
    uint64_t unk18;
    Entry* entries; // +0x20
};

typedef void (*EntryCallback)(Entry*, void*);

void BSTScatterTableBase_KillTable_void_NiAVObject_bool_bool(Owner* self, EntryCallback cb, bool flag)
{
    Entry* e = self->entries;
    if (e)
    {
        int n = self->count;
        while (n--)
        {
            if (e->handle)
            {
                cb(e, &e->unk08);
                e->handle = 0;
            }
            ++e;
        }
        if (flag)
        {
            Entry* pending = self->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, pending, 0);
            self->count = 0;
            self->entries = 0;
        }
    }
    else
    {
        self->count = 0;
    }
    int v = self->count;
    self->lastA = v;
    self->lastB = v;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_NiAVObject_bool_bool

// @f4 0x141ccf6f0
namespace ns_BSTScatterTableKernel_SetAt_BSCullingProcess {
struct HashEntry
{
    uint64_t key;
    uint8_t value;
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BSCullingProcess(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint64_t* key, const uint8_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BSCullingProcess(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint8_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSCullingProcess(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSCullingProcess

// @f4 0x141ccf860
namespace ns_BSTScatterTableBase_SetAtImpl_BSCullingProcess {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_BSCullingProcess(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSCullingProcess(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSCullingProcess(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSCullingProcess(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BSCullingProcess(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSCullingProcess

// @f4 0x141ccf8f0
namespace ns_BSTArray_CullingJob_BatchCull_BatchParam_BSTArrayHeapAllocator_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor68ByteEntries(uint8_t* fields, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayHeapAllocator_ctor(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase_InitialReserve(entries, &callback, count, 0x68);
    return fields;
}
}   // namespace ns_BSTArray_CullingJob_BatchCull_BatchParam_BSTArrayHeapAllocator_ctor

// @f4 0x141ccf950
namespace ns_BSTArray_CullingJob_BatchCull_CullParam_BSTArrayHeapAllocator_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor28ByteEntries(uint8_t* fields, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayHeapAllocator_ctor(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase_InitialReserve(entries, &callback, count, 0x28);
    return fields;
}
}   // namespace ns_BSTArray_CullingJob_BatchCull_CullParam_BSTArrayHeapAllocator_ctor

// @f4 0x141ccfbe0
namespace ns_CullingJob_BatchCull_ctor {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x17];
    unsigned char m20; // +0x20
    uint8_t pad21[0x17];
    unsigned char m38; // +0x38
    uint8_t pad39[0x7];
    unsigned char m40; // +0x40
    uint8_t pad41[0x7];
    int m48; // +0x48
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object4
{
    void* m0; // +0x0
};

struct StackObj50
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_347;
extern "C" __declspec(dllimport) void* __stdcall CreateEventA(int, int, int, int);
void* BSTArrayBase_ctor(void*);
void* BSTArrayBase_InitialReserve(void*, void*, int, int);
void* BSTArrayHeapAllocator_ctor(void*);
void* BSFixedString_ctor_char(void*, const char*);
void* BSFixedString_dtor(void*);
void* BSJobs_JobList_ctor(void*, void*, int, int, int, int, unsigned char, Object4*, unsigned char);

Object* CullingJob_BatchCull_ctor(Object* apArg1)
{
    StackObj50 tmp;
    __int64 tmp2;
    BSTSingletonSDMBase_pinstanceS_347 = apArg1;
    BSTArrayHeapAllocator_ctor(&apArg1->m8);
    Object2* sub = (Object2*)&apArg1->m8;
    BSTArrayBase_ctor(&sub->m10);
    tmp.m0 = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    tmp.m8 = sub;
    BSTArrayBase_InitialReserve(&sub->m10, &tmp, 0x100, 0x68);
    BSTArrayHeapAllocator_ctor(&apArg1->m20);
    Object3* sub2 = (Object3*)&apArg1->m20;
    BSTArrayBase_ctor(&sub2->m10);
    tmp.m0 = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    tmp.m8 = sub2;
    BSTArrayBase_InitialReserve(&sub2->m10, &tmp, 0x100, 0x28);
    void* result7 = CreateEventA(0, 0 + 1, 0, 0);
    Object4* sub3 = (Object4*)&apArg1->m38;
    sub3->m0 = result7;
    void* result8 = BSFixedString_ctor_char(&tmp2, "BatchCull");
    BSJobs_JobList_ctor(&apArg1->m40, result8, 0, 4, 0x4000, 0x800, 0, sub3, 1);
    BSFixedString_dtor(&tmp2);
    apArg1->m48 = 0;
    return apArg1;
}
}   // namespace ns_CullingJob_BatchCull_ctor

// @f4 0x141ccfd40
namespace ns_CullerArenaScrapHeap_ctor {
extern "C" void* BSTSingletonSDMBase_pinstanceS_346;
extern "C" uint32_t ScrapHeap_QMaxMemory(void);
extern "C" void ScrapHeap_ctor(void* self, uint32_t count, uint32_t size);

struct Obj {
    uint64_t unk00;
    uint8_t unk08[0x90];
    uint32_t unk98;
};

extern "C" Obj* CullerArenaScrapHeap_ctor(Obj* self)
{
    BSTSingletonSDMBase_pinstanceS_346 = self;
    uint32_t count = ScrapHeap_QMaxMemory();
    ScrapHeap_ctor(reinterpret_cast<uint8_t*>(self) + 8, count, 0x40000);
    self->unk98 = 0;
    return self;
}
}   // namespace ns_CullerArenaScrapHeap_ctor

// @f4 0x141ccfe70
namespace ns_CullingJob_SubGroupScrapHeap_ctor {
extern "C" void* BSTSingletonSDMBase_pinstanceS_348;
extern "C" uint32_t ScrapHeap_QMaxMemory(void* self);
extern "C" void ScrapHeap_ctor(void* self, uint32_t count, uint32_t itemSize);

struct Cls {
    uint8_t unk00[8];
    uint8_t unk08[0x90];
    uint32_t unk98;
};

extern "C" Cls* CullingJob_SubGroupScrapHeap_ctor(Cls* self)
{
    BSTSingletonSDMBase_pinstanceS_348 = self;
    uint32_t count = ScrapHeap_QMaxMemory(self);
    ScrapHeap_ctor(&self->unk08, count, 0x10000);
    self->unk98 = 0;
    return self;
}
}   // namespace ns_CullingJob_SubGroupScrapHeap_ctor

// @f4 0x141ccfeb0
namespace ns_BSTArray_CullingJob_BatchCull_BatchParam_BSTArrayHeapAllocator_dtor {
// The base of the engine's reference-counted objects.  src: PC_PDB_2019 (class name)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

class CullingJob
{
public:
    class BatchCull
    {
    public:
        // An element of the array; its fields are not identified yet.
        struct BatchParam
        {
            uint64_t unk00;
            uint64_t unk08;
            uint64_t unk10;
            NiPointer<NiRefObject> unk18;
            uint64_t unk20;
            uint64_t unk28;
            uint64_t unk30;
            uint64_t unk38;
            uint64_t unk40;
            uint64_t unk48;
            uint64_t unk50;
            uint64_t unk58;
            uint64_t unk60;
        };
    };
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();

    void Clear(bool freeMemory)
    {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            if (freeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }
};

// Destroys every element, frees the block, and destroys the bases.
// src: PC_PDB_2019 0x141ccfeb0
template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
    Clear(true);
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}

template BSTArray<CullingJob::BatchCull::BatchParam, BSTArrayHeapAllocator>::~BSTArray();
}   // namespace ns_BSTArray_CullingJob_BatchCull_BatchParam_BSTArrayHeapAllocator_dtor

// @f4 0x141ccff30
namespace ns_BSTArray_CullingJob_BatchCull_CullParam_BSTArrayHeapAllocator_dtor {
struct CullingJob_BatchCull_CullParam;  // CullingJob::BatchCull::CullParam
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<CullingJob::BatchCull::CullParam, BSTArrayHeapAllocator>
struct CullingJob_BatchCull_CullParamArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_CullingJob_BatchCull_CullParam_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CullingJob_BatchCull_CullParamArray::BSTArray_CullingJob_BatchCull_CullParam_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_CullingJob_BatchCull_CullParam_BSTArrayHeapAllocator_dtor

// @f4 0x141ccffe0
namespace ns_BSTScatterTableBase_dtor_BSCullingProcess {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_NiAVObject_bool(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BSCullingProcess(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_NiAVObject_bool(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BSCullingProcess

// @f4 0x141cd2540
namespace ns_BSTScatterTableKernel_GetAt_BSCullingProcess_2 {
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

    TableEntry* BSTScatterTableKernel_GetAt_BSCullingProcess_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSCullingProcess_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSCullingProcess_2

// @f4 0x141cd25a0
namespace ns_BSTScatterTableBase_GetAtImpl_NiAVObject_bool {
struct Node {
    uint64_t key;
    uint8_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;
    uint64_t unk18;
    Node* buckets;

    bool BSTScatterTableBase_GetAtImpl_NiAVObject_bool(const uint64_t* key, uint8_t* outVal);
};

extern "C" {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool Map::BSTScatterTableBase_GetAtImpl_NiAVObject_bool(const uint64_t* key, uint8_t* outVal) {
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_NiAVObject_bool

// @f4 0x141cd2660
namespace ns_BSTScatterTableKernel_GetNewEntry_BSCullingProcess {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t entryCount;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;

    ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSCullingProcess(ScatterEntry* entries);
};

ScatterEntry* ScatterTable::BSTScatterTableKernel_GetNewEntry_BSCullingProcess(ScatterEntry* entries)
{
    ScatterEntry* entry = 0;
    if (freeCount)
    {
        const uint32_t mask = capacity - 1;
        do
        {
            freeHint = (freeHint - 1) & mask;
            ScatterEntry* candidate = &entries[freeHint];
            if (candidate->next == 0)
                entry = candidate;
        }
        while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSCullingProcess

// @f4 0x141cd26c0
namespace ns_BSCullingProcess_GetRTTI {
extern char BSCullingProcess_ms_RTTI;

class BGSProcedureRangeExecState
{
public:
    const void* BSCullingProcess_GetRTTI() const;
};

const void* BGSProcedureRangeExecState::BSCullingProcess_GetRTTI() const
{
    return &BSCullingProcess_ms_RTTI;
}
}   // namespace ns_BSCullingProcess_GetRTTI

// @f4 0x141cd26d0
namespace ns_BSTScatterTableKernel_HashToEntry_BSCullingProcess {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSCullingProcess(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSCullingProcess

// @f4 0x141cd26f0
namespace ns_BSTScatterTableKernel_HashToEntry_BSCullingProcess_2 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSCullingProcess_2(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSCullingProcess_2

// @f4 0x141cd2710
namespace ns_BSTScatterTableKernel_HashToIndex_BSCullingProcess {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_BSCullingProcess(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_BSCullingProcess

// @f4 0x141cd2720
namespace ns_BSTSingletonSDM_InitSDM_BSCullingProcess {
extern unsigned char BSTSingletonSDMOpStaticBuffer_CullingJob_BatchCull_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_347;
void* CullingJob_BatchCull_ctor(void*);

void BSTSingletonSDM_InitSDM_BSCullingProcess()
{
    if (BSTSingletonSDMBase_pinstanceS_347 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_347 = CullingJob_BatchCull_ctor(BSTSingletonSDMOpStaticBuffer_CullingJob_BatchCull_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSCullingProcess

// @f4 0x141cd2750
namespace ns_BSTSingletonSDM_InitSDM_BSCullingProcess_2 {
extern void* BSTSingletonSDMBase_pinstanceS_346;
extern unsigned char BSTSingletonSDMOpStaticBuffer_CullerArenaScrapHeap_QBuffer_cBuffer[];
extern unsigned char cBuffer_8_BSCullingProcess[];
extern uint32_t cBuffer_152_BSCullingProcess;

uint32_t ScrapHeap_QMaxMemory();
void ScrapHeap_ctor(void*, uint32_t, uint32_t);

void BSTSingletonSDM_InitSDM_BSCullingProcess_2()
{
    if (BSTSingletonSDMBase_pinstanceS_346 == 0) {
        BSTSingletonSDMBase_pinstanceS_346 = BSTSingletonSDMOpStaticBuffer_CullerArenaScrapHeap_QBuffer_cBuffer;
        ScrapHeap_ctor(cBuffer_8_BSCullingProcess, ScrapHeap_QMaxMemory(), 0x40000);
        BSTSingletonSDMBase_pinstanceS_346 = BSTSingletonSDMOpStaticBuffer_CullerArenaScrapHeap_QBuffer_cBuffer;
        cBuffer_152_BSCullingProcess = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSCullingProcess_2

// @f4 0x141cd27b0
namespace ns_BSTSingletonSDM_InitSDM_BSCullingProcess_3 {
extern void* BSTSingletonSDMBase_pinstanceS_348;
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_217[];
extern unsigned char cBuffer_8_BSCullingProcess_2[];
extern uint32_t cBuffer_152_BSCullingProcess_2;

uint32_t ScrapHeap_QMaxMemory();
void ScrapHeap_ctor(void*, uint32_t, uint32_t);

void BSTSingletonSDM_InitSDM_BSCullingProcess_3()
{
    if (BSTSingletonSDMBase_pinstanceS_348 == 0) {
        BSTSingletonSDMBase_pinstanceS_348 = BSTSingletonSDMOpStaticBuffer_cBuffer_217;
        ScrapHeap_ctor(cBuffer_8_BSCullingProcess_2, ScrapHeap_QMaxMemory(), 0x10000);
        BSTSingletonSDMBase_pinstanceS_348 = BSTSingletonSDMOpStaticBuffer_cBuffer_217;
        cBuffer_152_BSCullingProcess_2 = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSCullingProcess_3

// @f4 0x141cd2810
namespace ns_BSTSingletonSDMBase_InitSDM_BSCullingProcess {
extern unsigned char BSTSingletonSDMOpStaticBuffer_CullingJob_BatchCull_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_347;
void* CullingJob_BatchCull_ctor(void*);

void BSTSingletonSDMBase_InitSDM_BSCullingProcess()
{
    if (BSTSingletonSDMBase_pinstanceS_347 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_347 = CullingJob_BatchCull_ctor(BSTSingletonSDMOpStaticBuffer_CullingJob_BatchCull_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSCullingProcess

// @f4 0x141cd2840
namespace ns_BSTSingletonSDMBase_InitSDM_BSCullingProcess_2 {
extern void* BSTSingletonSDMBase_pinstanceS_346;
extern unsigned char BSTSingletonSDMOpStaticBuffer_CullerArenaScrapHeap_QBuffer_cBuffer[];
extern unsigned char cBuffer_8_BSCullingProcess[];
extern uint32_t cBuffer_152_BSCullingProcess;

uint32_t ScrapHeap_QMaxMemory();
void ScrapHeap_ctor(void*, uint32_t, uint32_t);

void BSTSingletonSDMBase_InitSDM_BSCullingProcess_2()
{
    if (BSTSingletonSDMBase_pinstanceS_346 == 0) {
        BSTSingletonSDMBase_pinstanceS_346 = BSTSingletonSDMOpStaticBuffer_CullerArenaScrapHeap_QBuffer_cBuffer;
        ScrapHeap_ctor(cBuffer_8_BSCullingProcess, ScrapHeap_QMaxMemory(), 0x40000);
        BSTSingletonSDMBase_pinstanceS_346 = BSTSingletonSDMOpStaticBuffer_CullerArenaScrapHeap_QBuffer_cBuffer;
        cBuffer_152_BSCullingProcess = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSCullingProcess_2

// @f4 0x141cd28a0
namespace ns_BSTSingletonSDMBase_InitSDM_BSCullingProcess_3 {
extern void* BSTSingletonSDMBase_pinstanceS_348;
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_217[];
extern unsigned char cBuffer_8_BSCullingProcess_2[];
extern uint32_t cBuffer_152_BSCullingProcess_2;

uint32_t ScrapHeap_QMaxMemory();
void ScrapHeap_ctor(void*, uint32_t, uint32_t);

void BSTSingletonSDMBase_InitSDM_BSCullingProcess_3()
{
    if (BSTSingletonSDMBase_pinstanceS_348 == 0) {
        BSTSingletonSDMBase_pinstanceS_348 = BSTSingletonSDMOpStaticBuffer_cBuffer_217;
        ScrapHeap_ctor(cBuffer_8_BSCullingProcess_2, ScrapHeap_QMaxMemory(), 0x10000);
        BSTSingletonSDMBase_pinstanceS_348 = BSTSingletonSDMOpStaticBuffer_cBuffer_217;
        cBuffer_152_BSCullingProcess_2 = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSCullingProcess_3

// @f4 0x141cd2900
namespace ns_BSTArray_InitialReserve_BSCullingProcess {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_BSCullingProcess(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_BSCullingProcess(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 104);
}
}   // namespace ns_BSTArray_InitialReserve_BSCullingProcess

// @f4 0x141cd2940
namespace ns_BSTArray_InitialReserve_BSCullingProcess_2 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_BSCullingProcess_2(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_BSCullingProcess_2(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 40);
}
}   // namespace ns_BSTArray_InitialReserve_BSCullingProcess_2

// @f4 0x141cd29d0
namespace ns_BSTSingletonSDM_KillSDM_BSCullingProcess {
extern void* BSTSingletonSDMBase_pinstanceS_347;
void CullingJob_BatchCull_dtor(void*);

void BSTSingletonSDM_KillSDM_BSCullingProcess()
{
    if (BSTSingletonSDMBase_pinstanceS_347 != 0)
    {
        CullingJob_BatchCull_dtor(BSTSingletonSDMBase_pinstanceS_347);
        BSTSingletonSDMBase_pinstanceS_347 = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSCullingProcess

// @f4 0x141cd2a00
namespace ns_BSTSingletonSDM_KillSDM_BSCullingProcess_2 {
extern "C" {
    void ScrapHeap_dtor(void* arg1);
}

extern "C" {
    extern uint64_t BSTSingletonSDMBase_pinstanceS_346;
}

void BSTSingletonSDM_KillSDM_BSCullingProcess_2()
{
    uint64_t val = BSTSingletonSDMBase_pinstanceS_346;

    if (val != 0)
    {
        ScrapHeap_dtor((void*)((uint8_t*)val + 8));
        BSTSingletonSDMBase_pinstanceS_346 = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSCullingProcess_2

// @f4 0x141cd2a30
namespace ns_BSTSingletonSDM_KillSDM_BSCullingProcess_3 {
extern "C" {
    void ScrapHeap_dtor(void* arg1);
}

extern "C" {
    extern uint64_t BSTSingletonSDMBase_pinstanceS_348;
}

void BSTSingletonSDM_KillSDM_BSCullingProcess_3()
{
    uint64_t val = BSTSingletonSDMBase_pinstanceS_348;

    if (val != 0)
    {
        ScrapHeap_dtor((void*)((uint8_t*)val + 8));
        BSTSingletonSDMBase_pinstanceS_348 = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSCullingProcess_3

// @f4 0x141cd2a60
namespace ns_BSTSingletonSDMBase_KillSDM_BSCullingProcess {
extern void* BSTSingletonSDMBase_pinstanceS_347;
void CullingJob_BatchCull_dtor(void*);

void BSTSingletonSDMBase_KillSDM_BSCullingProcess()
{
    if (BSTSingletonSDMBase_pinstanceS_347 != 0)
    {
        CullingJob_BatchCull_dtor(BSTSingletonSDMBase_pinstanceS_347);
        BSTSingletonSDMBase_pinstanceS_347 = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSCullingProcess

// @f4 0x141cd2a90
namespace ns_BSTSingletonSDMBase_KillSDM_BSCullingProcess_2 {
extern "C" {
    void ScrapHeap_dtor(void* arg1);
}

extern "C" {
    extern uint64_t BSTSingletonSDMBase_pinstanceS_346;
}

void BSTSingletonSDMBase_KillSDM_BSCullingProcess_2()
{
    uint64_t val = BSTSingletonSDMBase_pinstanceS_346;

    if (val != 0)
    {
        ScrapHeap_dtor((void*)((uint8_t*)val + 8));
        BSTSingletonSDMBase_pinstanceS_346 = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSCullingProcess_2

// @f4 0x141cd2ac0
namespace ns_BSTSingletonSDMBase_KillSDM_BSCullingProcess_3 {
extern "C" {
    void ScrapHeap_dtor(void* arg1);
}

extern "C" {
    extern uint64_t BSTSingletonSDMBase_pinstanceS_348;
}

void BSTSingletonSDMBase_KillSDM_BSCullingProcess_3()
{
    uint64_t val = BSTSingletonSDMBase_pinstanceS_348;

    if (val != 0)
    {
        ScrapHeap_dtor((void*)((uint8_t*)val + 8));
        BSTSingletonSDMBase_pinstanceS_348 = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSCullingProcess_3

// @f4 0x141cd2af0
namespace ns_BSTScatterTableKernel_NoOpFunctor_NiAVObject_bool {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_NiAVObject_bool()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_NiAVObject_bool

// @f4 0x141cd2b00
namespace ns_BSTObjectArena_PageEnd_BSCullingProcess {
void* BSTObjectArena_PageEnd_BSCullingProcess(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}
}   // namespace ns_BSTObjectArena_PageEnd_BSCullingProcess

// @f4 0x141cd2b10
namespace ns_BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_PageEnd {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_PageEnd(Obj* self) { return (Obj*)((char*)self + 0x3a70); }
}   // namespace ns_BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_PageEnd

// @f4 0x141cd2b20
namespace ns_BSTObjectArena_PageEndT_BSCullingProcess {
void* BSTObjectArena_PageEndT_BSCullingProcess(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}
}   // namespace ns_BSTObjectArena_PageEndT_BSCullingProcess

// @f4 0x141cd2b30
namespace ns_BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_PageEndT {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_PageEndT(Obj* self) { return (Obj*)((char*)self + 0x3a70); }
}   // namespace ns_BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_PageEndT

// @f4 0x141cd2b40
namespace ns_BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_PageEndT {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_PageEndT(Obj* self) { return (Obj*)((char*)self + 0x3a70); }
}   // namespace ns_BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_PageEndT

// @f4 0x141cd2b50
namespace ns_BSTArray_QAllocSize_BSCullingProcess {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int BSTArray_QAllocSize_BSCullingProcess(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_BSTArray_QAllocSize_BSCullingProcess

// @f4 0x141cd2b60
namespace ns_BSCuller_QBeginGroupingAlphas {
// src: reasoned; a 5-byte entry
struct Entry {
    unsigned char a;
    unsigned char b;
    unsigned char c;
    unsigned char d;
    unsigned char e;
};

struct Table {
    char unk0000[0x3062];
    Entry entries[1];  // 3062
};

// src: reasoned; the first byte of entry i. Name unknown.
unsigned char BSCuller_QBeginGroupingAlphas(const Table* table, unsigned int i)
{
    return table->entries[i].a;
}
}   // namespace ns_BSCuller_QBeginGroupingAlphas

// @f4 0x141cd2b70
namespace ns_BSFadeNode_FlattenedGeometryData_QBound {
// Returns the pointer it was given unchanged.
void* BSFadeNode_FlattenedGeometryData_QBound(void* p)
{
    return p;
}
}   // namespace ns_BSFadeNode_FlattenedGeometryData_QBound

// @f4 0x141cd2b80
namespace ns_BSTSingletonSDMOpStaticBuffer_CullingJob_BatchCull_QBuffer {
extern char BSTSingletonSDMOpStaticBuffer_CullingJob_BatchCull_QBuffer_cBuffer;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMOpStaticBuffer_CullingJob_BatchCull_QBuffer() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMOpStaticBuffer_CullingJob_BatchCull_QBuffer() const
{
    return &BSTSingletonSDMOpStaticBuffer_CullingJob_BatchCull_QBuffer_cBuffer;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_CullingJob_BatchCull_QBuffer

// @f4 0x141cd2b90
namespace ns_BSTSingletonSDMOpStaticBuffer_CullerArenaScrapHeap_QBuffer {
extern char BSTSingletonSDMOpStaticBuffer_CullerArenaScrapHeap_QBuffer_cBuffer;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMOpStaticBuffer_CullerArenaScrapHeap_QBuffer() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMOpStaticBuffer_CullerArenaScrapHeap_QBuffer() const
{
    return &BSTSingletonSDMOpStaticBuffer_CullerArenaScrapHeap_QBuffer_cBuffer;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_CullerArenaScrapHeap_QBuffer

// @f4 0x141cd2ba0
namespace ns_BSTSingletonSDMOpStaticBuffer_CullingJob_SubGroupScrapHeap_QBuffer {
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_217;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMOpStaticBuffer_CullingJob_SubGroupScrapHeap_QBuffer() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMOpStaticBuffer_CullingJob_SubGroupScrapHeap_QBuffer() const
{
    return &BSTSingletonSDMOpStaticBuffer_cBuffer_217;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_CullingJob_SubGroupScrapHeap_QBuffer

// @f4 0x141cd2bb0
namespace ns_BSCullingGroup_QCallFadeNodeOnVisible {
// movzx eax, byte ptr [rcx + 0x169]. // src: reasoned name

unsigned char BSCullingGroup_QCallFadeNodeOnVisible(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x169);
}
}   // namespace ns_BSCullingGroup_QCallFadeNodeOnVisible

// @f4 0x141cd2bc0
namespace ns_BSCullingGroup_QCamera {
struct Obj {
    char m_pad_0x0[0x160];
    void* m_value;
};

void* BSCullingGroup_QCamera(Obj* self) { return self->m_value; }
}   // namespace ns_BSCullingGroup_QCamera

// @f4 0x141cd2bd0
namespace ns_NiCullingProcess_QCustomCullPlanes_BSCullingProcess {
struct Obj { char m_pad[1]; };
Obj* NiCullingProcess_QCustomCullPlanes_BSCullingProcess(Obj* self) { return (Obj*)((char*)self + 0xac); }
}   // namespace ns_NiCullingProcess_QCustomCullPlanes_BSCullingProcess

// @f4 0x141cd2be0
namespace ns_BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_QEmpty {
struct Object
{
    bool BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_QEmpty() const;

    uint8_t unk00[0x30];
    uint32_t value; // 0x30
};

// Compares the field with zero.
bool Object::BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_QEmpty() const
{
    return value == 0;
}
}   // namespace ns_BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_QEmpty

// @f4 0x141cd2bf0
namespace ns_BSCompoundFrustum_QEmpty {
// BSCompoundFrustum_QEmpty: whether the 32-bit value at +0xC4 is zero.
// src: reasoned (name unknown)
struct Object {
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
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint32_t unkC0;  // C0
    uint32_t value;  // C4

    bool BSCompoundFrustum_QEmpty();
};

bool Object::BSCompoundFrustum_QEmpty()
{
    return value == 0;
}
}   // namespace ns_BSCompoundFrustum_QEmpty

// @f4 0x141cd2c00
namespace ns_BSCuller_QEndGroupingAlphas {
// The table indexed here has five bytes per element.  src: reasoned name
struct FiveByteEntry {
    uint8_t bytes[5];
};

// The object holding the table at +0x3063.  src: reasoned name
struct TableOwner {
    char pad00[0x3063];
    FiveByteEntry entries[1];  // +0x3063
};

// Returns the first byte of the indexed table entry.  src: reasoned name
uint8_t BSCuller_QEndGroupingAlphas(TableOwner* self, uint32_t index)
{
    return (&self->entries[0])[index].bytes[0];
}
}   // namespace ns_BSCuller_QEndGroupingAlphas

// @f4 0x141cd2c10
namespace ns_BSCuller_QIgnorePrecull {
// src: reasoned name; reads the object's byte-valued state flag.
unsigned int GetObjectByteStateFlag(void* object)
{
    return *(static_cast<unsigned char*>(object) + 0x3a6f);
}
}   // namespace ns_BSCuller_QIgnorePrecull

// @f4 0x141cd2c20
namespace ns_BSTSingletonSDM_QInstance_BSCullingProcess {
extern void* BSTSingletonSDMBase_pinstanceS_347;

void* BSTSingletonSDM_QInstance_BSCullingProcess()
{
    return BSTSingletonSDMBase_pinstanceS_347;
}
}   // namespace ns_BSTSingletonSDM_QInstance_BSCullingProcess

// @f4 0x141cd2c30
namespace ns_BSTSingletonSDM_QInstance_BSCullingProcess_2 {
extern void* BSTSingletonSDMBase_pinstanceS_346;

void* BSTSingletonSDM_QInstance_BSCullingProcess_2()
{
    return BSTSingletonSDMBase_pinstanceS_346;
}
}   // namespace ns_BSTSingletonSDM_QInstance_BSCullingProcess_2

// @f4 0x141cd2c40
namespace ns_BSTSingletonSDM_QInstance_BSCullingProcess_3 {
extern void* BSTSingletonSDMBase_pinstanceS_348;

void* BSTSingletonSDM_QInstance_BSCullingProcess_3()
{
    return BSTSingletonSDMBase_pinstanceS_348;
}
}   // namespace ns_BSTSingletonSDM_QInstance_BSCullingProcess_3

// @f4 0x141cd2c50
namespace ns_BSTSingletonSDMBase_QInstance_BSCullingProcess {
extern void* BSTSingletonSDMBase_pinstanceS_347;

void* BSTSingletonSDMBase_QInstance_BSCullingProcess()
{
    return BSTSingletonSDMBase_pinstanceS_347;
}
}   // namespace ns_BSTSingletonSDMBase_QInstance_BSCullingProcess

// @f4 0x141cd2c60
namespace ns_BSTSingletonSDMBase_QInstance_BSCullingProcess_2 {
extern void* BSTSingletonSDMBase_pinstanceS_346;

void* BSTSingletonSDMBase_QInstance_BSCullingProcess_2()
{
    return BSTSingletonSDMBase_pinstanceS_346;
}
}   // namespace ns_BSTSingletonSDMBase_QInstance_BSCullingProcess_2

// @f4 0x141cd2c70
namespace ns_BSTSingletonSDMBase_QInstance_BSCullingProcess_3 {
extern void* BSTSingletonSDMBase_pinstanceS_348;

void* BSTSingletonSDMBase_QInstance_BSCullingProcess_3()
{
    return BSTSingletonSDMBase_pinstanceS_348;
}
}   // namespace ns_BSTSingletonSDMBase_QInstance_BSCullingProcess_3

// @f4 0x141cd2c80
namespace ns_BSTSingletonSDMBase_QInstancePtr_BSCullingProcess {
extern char BSTSingletonSDMBase_pinstanceS_347;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMBase_QInstancePtr_BSCullingProcess() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMBase_QInstancePtr_BSCullingProcess() const
{
    return &BSTSingletonSDMBase_pinstanceS_347;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_BSCullingProcess

// @f4 0x141cd2c90
namespace ns_BSTSingletonSDMBase_QInstancePtr_BSCullingProcess_2 {
extern char BSTSingletonSDMBase_pinstanceS_346;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMBase_QInstancePtr_BSCullingProcess_2() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMBase_QInstancePtr_BSCullingProcess_2() const
{
    return &BSTSingletonSDMBase_pinstanceS_346;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_BSCullingProcess_2

// @f4 0x141cd2ca0
namespace ns_BSTSingletonSDMBase_QInstancePtr_BSCullingProcess_3 {
extern char BSTSingletonSDMBase_pinstanceS_348;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMBase_QInstancePtr_BSCullingProcess_3() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMBase_QInstancePtr_BSCullingProcess_3() const
{
    return &BSTSingletonSDMBase_pinstanceS_348;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_BSCullingProcess_3

// @f4 0x141cd2cb0
namespace ns_BSTScatterTableDefaultKVStorage_NiAVObject_bool_QKey {
void* BSTScatterTableDefaultKVStorage_NiAVObject_bool_QKey(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_NiAVObject_bool_QKey

// @f4 0x141cd2cc0
namespace ns_BSTScatterTableEntry_QKey_BSCullingProcess {
void* BSTScatterTableEntry_QKey_BSCullingProcess(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableEntry_QKey_BSCullingProcess

// @f4 0x141cd2cd0
namespace ns_BSCuller_QObj {
struct Object
{
    void* BSCuller_QObj(uint32_t index) const;

    uint8_t unk00[0x2060];
    void* items[1]; // 0x2060
};

// Returns the item at the index.
void* Object::BSCuller_QObj(uint32_t index) const
{
    return items[index];
}
}   // namespace ns_BSCuller_QObj

// @f4 0x141cd2ce0
namespace ns_BSCuller_QPlanes {
// Returns its argument unchanged.
void* BSCuller_QPlanes(void* object)
{
    return object;
}
}   // namespace ns_BSCuller_QPlanes

// @f4 0x141cd2cf0
namespace ns_BSTObjectArena_QSize_BSCullingProcess {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
};
int BSTObjectArena_QSize_BSCullingProcess(const UnknownRecord* record)
{
    return record->unk30;
}
}   // namespace ns_BSTObjectArena_QSize_BSCullingProcess

// @f4 0x141cd2d00
namespace ns_BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_QSize {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
};
int BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_QSize(const UnknownRecord* record)
{
    return record->unk30;
}
}   // namespace ns_BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_QSize

// @f4 0x141cd2d10
namespace ns_BSCuller_QSize {
struct Obj {
    char m_pad[0x3a68];
    int m_value;
};

int BSCuller_QSize(Obj* self) { return self->m_value; }
}   // namespace ns_BSCuller_QSize

// @f4 0x141cd2d20
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSCullingProcess {
extern char BSTScatterTableKernel_deadbeef_369;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BSCullingProcess() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BSCullingProcess() const
{
    return &BSTScatterTableKernel_deadbeef_369;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSCullingProcess

// @f4 0x141cd2d30
namespace ns_NiCullingProcess_QUseCustomCullPlanes {
// movzx eax, byte ptr [rcx + 0x11f]. // src: reasoned name

unsigned char NiCullingProcess_QUseCustomCullPlanes(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x11f);
}
}   // namespace ns_NiCullingProcess_QUseCustomCullPlanes

// @f4 0x141cd2d40
namespace ns_BSTScatterTableDefaultKVStorage_NiAVObject_bool_QValue {
// lea rax, [rcx + 8]. // src: reasoned name

void* BSTScatterTableDefaultKVStorage_NiAVObject_bool_QValue(void* self)
{
    return (char*)self + 8;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_NiAVObject_bool_QValue

// @f4 0x141cd2d50
namespace ns_BSTScatterTableEntry_QValue_BSCullingProcess {
// lea rax, [rcx + 8]. // src: reasoned name

void* BSTScatterTableEntry_QValue_BSCullingProcess(void* self)
{
    return (char*)self + 8;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BSCullingProcess

// @f4 0x141cd2d60
namespace ns_BSCuller_QVis {
struct FlagBits
{
    uint8_t low;
    uint8_t high;
    uint8_t unknown002[3];
};

struct FlagTable
{
    uint8_t unknown000[0x3060];
    FlagBits entries[1];
};

uint8_t BSCuller_QVis(FlagTable* object, uint32_t index)
{
    return object->entries[index].high | object->entries[index].low;
}
}   // namespace ns_BSCuller_QVis

// @f4 0x141cd2d80
namespace ns_BSCombinedTriShape_QWorldDatas {
struct Obj { char m_pad[1]; };
Obj* BSCombinedTriShape_QWorldDatas(Obj* self) { return (Obj*)((char*)self + 0x1c0); }
}   // namespace ns_BSCombinedTriShape_QWorldDatas

// @f4 0x141cd2d90
namespace ns_BSTScatterTableBase_Rehash_BSCullingProcess {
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
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BSCullingProcess_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_BSCullingProcess(ScatterTable* table)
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
			BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_BSCullingProcess_2(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSCullingProcess

// @f4 0x141cd2ec0
namespace ns_BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_RemoveHeadPage {
uint64_t CullingJob_SubGroupScrapHeap_Deallocate(uint64_t, uint64_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_348;

uint64_t BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_RemoveHeadPage(uint64_t arg1, uint64_t arg2)
{
    uint64_t result;
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value161 = *reinterpret_cast<const uint64_t*>(value131 + 0x3a70);
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(value131 != value231)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg1;
        *reinterpret_cast<uint64_t*>(arg1 + 0x20) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x28) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
    } else {
        *reinterpret_cast<uint64_t*>(arg1 + 0x28) = value161;
    }
    if (!(static_cast<uint8_t>(arg2) == 0)) {
        const uint64_t value601 = BSTSingletonSDMBase_pinstanceS_348;
        const uint64_t callResult671 = CullingJob_SubGroupScrapHeap_Deallocate(value601, value131);
        *reinterpret_cast<uint64_t*>(arg1) = value161;
        result = callResult671;
    } else {
        const uint64_t value861 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
        *reinterpret_cast<uint64_t*>(value131 + 0x3a70) = value861;
        const uint64_t value971 = *reinterpret_cast<const uint64_t*>(arg1);
        *reinterpret_cast<uint64_t*>(arg1) = value161;
        *reinterpret_cast<uint64_t*>(arg1 + 0x18) = value971;
        result = value971;
    }
    return result;
}
}   // namespace ns_BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_RemoveHeadPage

// @f4 0x141cd2f40
namespace ns_BSTObjectArena_Reserve_BSCullingProcess {
extern "C" unsigned __int64 BSTSingletonSDMBase_pinstanceS_346;
extern "C" void* CullerArenaScrapHeap_Allocate(unsigned __int64 a1, int a2);

// Page of a subgroup arena; its allocation holds 0x400 bytes of objects.
struct SubGroupPage // src: PDB 1.10.155
{
    char objects[0x400];
    SubGroupPage* pNext;
};

// BSTObjectArena<CullingJob::SubGroup,BSCullingGroup::CullerArenaAlloc,16>
struct SubGroupArena // src: PDB 1.10.155
{
    char pad0[8];
    SubGroupPage** ppTail;
    SubGroupPage* pCurr;
    SubGroupPage* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    int Size;
};

// BSTObjectArena<CullingJob::SubGroup,BSCullingGroup::CullerArenaAlloc,16>::Reserve // src: PDB 1.10.155
char* BSTObjectArena_Reserve_BSCullingProcess(SubGroupArena* arena)
{
    SubGroupPage* pCurr = arena->pCurr;
    if (pCurr == nullptr || (SubGroupPage**)arena->pCurrAddPos == &pCurr->pNext)
    {
        SubGroupPage* pAvail = arena->pAvail;
        if (pAvail != nullptr)
        {
            arena->pAvail = pAvail->pNext;
        }
        else
        {
            pAvail = (SubGroupPage*)CullerArenaScrapHeap_Allocate(BSTSingletonSDMBase_pinstanceS_346, 0x408);
        }
        if (pAvail != nullptr)
        {
            pAvail->pNext = nullptr;
            *arena->ppTail = pAvail;
            arena->ppTail = &pAvail->pNext;
        }
        bool wasEmpty = arena->pCurrHeadPos == nullptr;
        arena->pCurr = pAvail;
        arena->pCurrAddPos = (char*)pAvail;
        if (wasEmpty)
        {
            arena->pCurrHeadPos = (char*)pAvail;
        }
    }
    char* result = arena->pCurrAddPos;
    ++arena->Size;
    arena->pCurrAddPos = result + 0x40;
    return result;
}
}   // namespace ns_BSTObjectArena_Reserve_BSCullingProcess

// @f4 0x141cd2fd0
namespace ns_BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_Reserve {
// src: PC_PDB_2019 0x141cd2fd0
// BSTObjectArena<BSCuller,CullingJob::SubGroupAlloc,1>::Reserve

extern "C" void* CullingJob_SubGroupScrapHeap_Allocate(void* container, unsigned int size);
extern "C" void* BSTSingletonSDMBase_pinstanceS_348;

struct Page
{
    char  data[0x3a70];
    void* next;   // +0x3a70
};

struct Arena
{
    void*          pHead;     // +0x00
    void**         ppTail;    // +0x08
    Page*          pCurr;     // +0x10
    Page*          pAvail;    // +0x18
    Page*          field20;   // +0x20
    Page*          field28;   // +0x28
    unsigned int   Size;      // +0x30
    char           pad[20];   // +0x34
};

void* BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_Reserve(Arena* self)
{
    Page* curr = self->pCurr;

    if (!curr || (char*)self->field20 == (char*)curr + 0x3a70)
    {
        Page* avail = self->pAvail;

        if (avail)
            self->pAvail = (Page*)avail->next;
        else
            avail = (Page*)CullingJob_SubGroupScrapHeap_Allocate((void*)BSTSingletonSDMBase_pinstanceS_348, 0x3a78);

        if (avail)
        {
            avail->next = 0;
            *self->ppTail = avail;
            self->ppTail = &avail->next;
        }

        self->pCurr = avail;
        self->field20 = avail;
        if (!self->field28)
            self->field28 = avail;
    }

    Page* result = self->field20;
    ++self->Size;
    self->field20 = (Page*)((char*)result + 0x3a70);
    return result;
}
}   // namespace ns_BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_Reserve

// @f4 0x141cd3080
namespace ns_BSTScatterTableKernel_SetAt_BSCullingProcess_2 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSCullingProcess(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSCullingProcess_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSCullingProcess(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSCullingProcess_2

// @f4 0x141cd31d0
namespace ns_BSTScatterTableBase_SetAtImpl_NiAVObject_bool {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSCullingProcess(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSCullingProcess(HashMap* map);

void BSTScatterTableBase_SetAtImpl_NiAVObject_bool(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSCullingProcess(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BSCullingProcess(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_NiAVObject_bool

// @f4 0x141cd3300
namespace ns_CullingJob_BatchCull_WaitBatch {
extern "C" __declspec(dllimport) uint32_t __stdcall WaitForSingleObjectEx(void* handle, uint32_t milliseconds, int alertable);
struct QueueObject { virtual void unused0(); virtual void Release(); uint32_t refCount; uint32_t pad0; };
struct QueueEntry { QueueObject* object; char payload[0x60]; };
struct QueueBlock { char header[0x18]; QueueEntry entries[1]; };
struct QueueOwner {
    char pad0[0x08];
    QueueBlock* block;
    char pad1[0x08];
    uint32_t count;
    uint32_t pad2;
    void* workerState;
    char pad3[0x08];
    uint32_t pendingCount;
    uint32_t pad4;
    void* doneEvent;
};
void CullingJob_BatchCull_WaitBatch(QueueOwner* owner)
{
    if (owner->count != 0) {
        WaitForSingleObjectEx(owner->doneEvent, 0xFFFFFFFF, 0);
        QueueBlock* block = owner->block;
        if (block) {
            uint32_t n = owner->count;
            if (n != 0) {
                uint64_t remaining = n;
                QueueEntry* entry = &block->entries[0];
                do {
                    QueueObject* object = entry->object;
                    if (object) {
                        long left = _InterlockedDecrement((long*)&object->refCount);
                        if (left == 0)
                            object->Release();
                    }
                    entry = (QueueEntry*)((char*)entry + 0x68);
                } while (--remaining);
            }
            owner->count = 0;
        }
        if (owner->workerState)
            owner->pendingCount = 0;
    }
}
}   // namespace ns_CullingJob_BatchCull_WaitBatch

// @f4 0x141cd3420
namespace ns_BSTObjectArena_begin_void_BSCullingProcess {
struct Page
{
    unsigned char data[0x400];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x400 && page->next)
            where = page->next->data;
        return where;
    }

    Position BSTObjectArena_begin_void_BSCullingProcess() const;

    void* owner;
    uint8_t unknown008[0x8];
    Page* page;
    uint8_t unknown018[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::BSTObjectArena_begin_void_BSCullingProcess() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace ns_BSTObjectArena_begin_void_BSCullingProcess

// @f4 0x141cd3490
namespace ns_BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_begin_BSCullingProcess {
struct Page
{
    unsigned char data[0x3a70];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x3a70 && page->next)
            where = page->next->data;
        return where;
    }

    Position BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_begin_BSCullingProcess() const;

    void* owner;
    uint8_t unknown008[0x8];
    Page* page;
    uint8_t unknown018[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_begin_BSCullingProcess() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace ns_BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_begin_BSCullingProcess

// @f4 0x141cd3500
namespace ns_BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_begin_BSCullingProcess {
struct Page
{
    unsigned char data[0x3a70];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x3a70 && page->next)
            where = page->next->data;
        return where;
    }

    Position BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_begin_BSCullingProcess() const;

    void* owner;
    uint8_t unknown008[0x8];
    Page* page;
    uint8_t unknown018[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_begin_BSCullingProcess() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace ns_BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_begin_BSCullingProcess

// @f4 0x142af4c60
namespace ns_init_BSCullingProcess_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSCullingProcess_ms_RTTI;
extern TypeInfo NiCullingProcess_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSCullingProcess type by name.  src: STRING "BSCullingProcess"
void init_BSCullingProcess_ms_RTTI()
{
    NiRTTI_ctor(&BSCullingProcess_ms_RTTI, "BSCullingProcess", &NiCullingProcess_ms_RTTI);
}
}   // namespace ns_init_BSCullingProcess_ms_RTTI

// @f4 0x142af4c80
namespace ns_init_CullingJob_INI_bBatchEnabled {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting CullingJob_INI_bBatchEnabled;   // INISetting "bCullingBatch:General"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_CullingJob_INI_bBatchEnabled();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bCullingBatch:General": registers it with the INISettingCollection.
// src: STRING "bCullingBatch:General" (the key of the setting at CullingJob_INI_bBatchEnabled)
void InitINISetting_bCullingBatch_General()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&CullingJob_INI_bBatchEnabled);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_CullingJob_INI_bBatchEnabled);
}
}   // namespace ns_init_CullingJob_INI_bBatchEnabled

// @f4 0x142bfe6b0
namespace ns_atexit_CullingJob_INI_bBatchEnabled {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* CullingJob_INI_bBatchEnabled;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bCullingBatch:General" (the key of the setting at CullingJob_INI_bBatchEnabled)
void DestroyINISetting_bCullingBatch_General()
{
	CullingJob_INI_bBatchEnabled = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&CullingJob_INI_bBatchEnabled));
	Setting_dtor(&CullingJob_INI_bBatchEnabled);
}
}   // namespace ns_atexit_CullingJob_INI_bBatchEnabled
