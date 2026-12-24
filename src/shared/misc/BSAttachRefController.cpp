// Functions of shared/misc/BSAttachRefController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <stdint.h>
#include "BSSpinLock.h"

// @f4 0x1401c8f80
namespace ns_BSAttachRefController_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BSAttachRefController_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_BSAttachRefController_lambda_3763db3e_ctor

// @f4 0x1401c8fa0
namespace ns_BSAttachRefController_lambda_3763db3e_operator_call {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool BSAttachRefController_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::BSAttachRefController_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_BSAttachRefController_lambda_3763db3e_operator_call

// @f4 0x1401c8fe0
namespace ns_BSAttachRefController_ctor {
extern "C" void NiTimeController_ctor(void* self);
extern "C" void NiTransform_MakeIdentity(void* self);
extern "C" void* BSAttachRefController_vftable;

struct BSAttachRefController {
    void* vtable;
    uint64_t unk08;
    uint16_t flags10;
    uint8_t unk12[0x36];
    uint16_t field48;
    uint8_t unk4a[0x42];
    float field8c;
    void* field90;
    void* field98;
};

extern "C" BSAttachRefController* BSAttachRefController_ctor(BSAttachRefController* self)
{
    void* vtable = &BSAttachRefController_vftable;
    uint16_t zero = 0;
    NiTimeController_ctor(self);
    uint16_t* pfield48 = &self->field48;
    void** pfield90 = &self->field90;
    void** pfield98 = &self->field98;
    float* pfield8c = &self->field8c;
    self->vtable = vtable;
    *pfield48 = zero;
    *pfield90 = nullptr;
    *pfield98 = nullptr;
    *pfield8c = 1.0f;
    NiTransform_MakeIdentity(&self->field48 + 4);
    self->field48 = zero;
    self->flags10 &= 0xffbf;
    return self;
}
}   // namespace ns_BSAttachRefController_ctor

// @f4 0x1401c9050
namespace ns_BSAttachRefController_Update {
class NiCamera;
class NiCollisionObject;
class NiExtraDataContainer;
class NiNode;
class NiTimeController;
class TESObjectREFR;

template <class T>
class NiPointer
{
public:
    T* ptr;
};

template <class T, class Owner>
class NiTFlags
{
public:
    T flags;
};

struct __declspec(align(16)) NiMatrix3
{
    float entry[3][4];
};

class NiTransform
{
public:
    void MakeIdentity();
    NiTransform operator*(const NiTransform& rhs) const;

    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};

struct NiBound
{
    NiPoint3 center;
    float radius;
};

class NiUpdateData
{
public:
    bool RecomputeWorldTransform() const { return ((Flags >> 1) & 1) != 0; }

    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

class NiObject
{
public:
    virtual ~NiObject();

private:
    unsigned int refCount;
};

class NiObjectNET : public NiObject
{
private:
    const char* name;
    NiPointer<NiTimeController> controllers;
    NiExtraDataContainer* extra;
};

class NiAVObject : public NiObjectNET
{
public:
    bool GetSelectiveUpdateTransforms() const
    {
        return ((flags.flags >> 2) & 1) != 0;
    }
    void SetLocalTransform(const NiTransform& transform);

    NiNode* parent;
    NiTransform local;
    NiTransform world;
    NiBound worldBound;
    NiTransform previousWorld;
    NiPointer<NiCollisionObject> collisionObject;
    NiTFlags<unsigned __int64, NiAVObject> flags;
};

class NiTimeController : public NiObject
{
public:
    virtual void Update(NiUpdateData& UpdateData) = 0;

protected:
    NiTFlags<unsigned short, NiTimeController> flags;
    float frequency;
    float phase;
    float loKeyTime;
    float hiKeyTime;
    float startTime;
    float lastTime;
    float weightedLastTime;
    float scaledTime;
    NiObjectNET* target;
    NiPointer<NiTimeController> next;
};

class BSAttachRefController : public NiTimeController
{
public:
    virtual void Update(NiUpdateData& UpdateData);

protected:
    void ComputeWorldTransform(NiAVObject* node, NiTransform& transform);

private:
    NiTFlags<unsigned short, BSAttachRefController> m_uFlags;
    NiTransform Offset;
    NiPointer<TESObjectREFR> spParentRef;
    NiPointer<NiAVObject> spParentNode;
};

// src: PC_PDB_2019 0x1401c9050
void BSAttachRefController::Update(NiUpdateData& UpdateData)
{
    NiAVObject* object = static_cast<NiAVObject*>(target);
    if (object && spParentNode.ptr && object->GetSelectiveUpdateTransforms())
    {
        NiTransform transform;
        const NiTransform* parentWorld;
        if (UpdateData.RecomputeWorldTransform())
        {
            transform.scale = 1.0f;
            transform.MakeIdentity();
            ComputeWorldTransform(spParentNode.ptr, transform);
            parentWorld = &transform;
        }
        else
        {
            parentWorld = &spParentNode.ptr->world;
        }
        object->SetLocalTransform(*parentWorld * Offset);
    }
}
}   // namespace ns_BSAttachRefController_Update

// @f4 0x1401c9100
namespace ns_BSAttachRefController_SetParent {
struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
};

struct RefCounted2 {
    uint8_t unk00[0x28];
    volatile long refCount;
};

struct Cls {
    uint8_t unk00[0x90];
    RefCounted2* unk90;
    RefCounted* unk98;
};

extern "C" void BSAttachRefController_SetParent(Cls* self, RefCounted2* a, RefCounted* b)
{
    RefCounted* rcx = self->unk98;
    if (rcx != b) {
        if (b != nullptr) {
            _InterlockedIncrement(&b->refCount);
        }
        self->unk98 = b;
        if (rcx != nullptr) {
            long count28 = _InterlockedDecrement(&rcx->refCount);
            if (count28 == 0) {
                void** vtbl = *reinterpret_cast<void***>(rcx);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rcx);
            }
        }
    }
    RefCounted2* rcx2 = self->unk90;
    if (rcx2 != a) {
        if (a != nullptr) {
            _InterlockedIncrement(&a->refCount);
        }
        self->unk90 = a;
        if (rcx2 != nullptr) {
            RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(rcx2) + 0x20);
            long old = _InterlockedDecrement(&rc->refCount);
            long val = old;
            if ((val & 0x3ff) == 0) {
                void** vtbl = *reinterpret_cast<void***>(rc);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
            }
        }
    }
}
}   // namespace ns_BSAttachRefController_SetParent

// @f4 0x1401c91a0
namespace ns_BSAttachRefController_SetOffset {
// addr: 0x1401c91a0
// src: reasoned name

struct LocalG { int a; float b,c,d; };
struct LocalS { LocalG g[3]; int m,n,o,p; };

struct LocalD {
    char pad[0x50];
    LocalG g[3];
    int m,n,o,p;
    void BSAttachRefController_SetOffset(const LocalS* src);
};

static inline void SetG(LocalG* dst, int a, float b, float c, float dd) { dst->a=a; dst->b=b; dst->c=c; dst->d=dd; }

void LocalD::BSAttachRefController_SetOffset(const LocalS* src)
{
    for(int i=0;i<3;++i){ const LocalG& s=src->g[i]; LocalG& d=g[i]; SetG(&d,s.a,s.b,s.c,s.d); }

    m = src->m; n = src->n; o = src->o; p = src->p;
}
}   // namespace ns_BSAttachRefController_SetOffset

// @f4 0x1401c9240
namespace ns_BSAttachRefController_TargetIsRequiredType {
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

bool BSAttachRefController_TargetIsRequiredType(Object* object)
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
}   // namespace ns_BSAttachRefController_TargetIsRequiredType

// @f4 0x1401c9290
namespace ns_BSAttachRefController_ComputeWorldTransform {
struct NiPoint4 {
  float x, y, z, w;
  void Set(float a, float b, float c, float d) {
    x = a;
    y = b;
    z = c;
    w = d;
  }
  NiPoint4 &operator=(const NiPoint4 &rhs) {
    Set(rhs.x, rhs.y, rhs.z, rhs.w);
    return *this;
  }
};
struct __declspec(align(16)) NiMatrix3 {
  NiPoint4 entry[3];
};
struct NiTransform {
  NiMatrix3 rotate;
  NiPoint3 translate;
  float scale;
  NiTransform NiTransform_operator_mul_BGSInteractionUtils(const NiTransform &arxform) const;
};

extern const NiTransform NiTransform_IDENTITY;

struct NiNode;
struct BSFadeNode;
struct NiAVObject {
  virtual ~NiAVObject();
  virtual void DeleteThis();
  virtual const void *GetRTTI() const;
  virtual NiNode *IsNode();
  virtual const NiNode *IsNode() const;
  virtual void *IsSwitchNode();
  virtual BSFadeNode *IsFadeNode();
  char objectData[0x20];
  NiNode *parent;
  NiTransform local;
  char rest[0x108 - 0x70];
  unsigned long long flags;
  bool GetFlag(unsigned int uiBit) const { return ((flags >> uiBit) & 1) != 0; }
};

class TESObjectREFR;
class BSAttachRefController {
public:
  void *vtable;
  char timeController[0x40];
  unsigned short m_uFlags;
  NiTransform Offset;
  TESObjectREFR *spParentRef;
  NiAVObject *spParentNode;

protected:
  void ComputeWorldTransform(NiAVObject *apNode, NiTransform &arTransform);
};

// src: PC_PDB_2019 0x1401c9290
void BSAttachRefController::ComputeWorldTransform(NiAVObject *apNode,
                                                  NiTransform &arTransform) {
  if (apNode) {
    if (!apNode->GetFlag(14) || !apNode->IsFadeNode())
      ComputeWorldTransform((NiAVObject *)apNode->parent, arTransform);
    if (!apNode->GetFlag(45))
      arTransform = arTransform.NiTransform_operator_mul_BGSInteractionUtils(apNode->local);
  } else {
    arTransform = NiTransform_IDENTITY;
  }
}
}   // namespace ns_BSAttachRefController_ComputeWorldTransform

// @f4 0x1401c94a0
namespace ns_BSAttachRefController_lambda_3317954f_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BSAttachRefController_lambda_3317954f_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BSAttachRefController_lambda_3317954f_operator_call

// @f4 0x1401c9520
namespace ns_BSAttachRefController_lambda_ffe574b2_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BSAttachRefController_lambda_ffe574b2_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BSAttachRefController_lambda_ffe574b2_operator_call

// @f4 0x1401c95b0
namespace ns_BSAttachRefController_lambda_d0e237ef_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSAttachRefController_lambda_d0e237ef_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BSAttachRefController_lambda_d0e237ef_operator_call

// @f4 0x1401c9600
namespace ns_BSAttachRefController_lambda_d0e237ef_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSAttachRefController_lambda_d0e237ef_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BSAttachRefController_lambda_d0e237ef_helper_func_cdecl

// @f4 0x1401c9680
namespace ns_BSAttachRefController_lambda_04756931_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BSAttachRefController_lambda_04756931_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_BSAttachRefController_lambda_04756931_operator_call

// @f4 0x1401c96a0
namespace ns_BSAttachRefController_lambda_04756931_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BSAttachRefController_lambda_04756931_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_BSAttachRefController_lambda_04756931_helper_func_cdecl

// @f4 0x1401c96e0
namespace ns_BSAttachRefController_dtor {
// A reference-counted engine object: vtable pointer at offset 0, count at offset 8.
struct RefCounted {
    virtual void deconstruct() = 0;   // vtable slot 0
    virtual void release() = 0;       // vtable slot 1
    long refCount;                    // offset 8
};

struct Owner {
    char before[0x90];
    RefCounted* weakRef;              // offset 0x90
    RefCounted* strongRef;            // offset 0x98
};

extern "C" void NiTimeController_dtor(Owner* self);

// Small wrappers around the interlocked primitives, as used by the engine's
// refcount helpers.
inline long decRefCount(volatile long* count) {
    long result = _InterlockedDecrement(count);
    return result;
}

inline long addRefCount(volatile long* count, long amount) {
    long previous = amount;
    return _InterlockedExchangeAdd(count, previous);
}

void BSAttachRefController_dtor(Owner* self) {
    long adjustment = -1;
    RefCounted* strong = self->strongRef;
    if (strong) {
        if (decRefCount(&strong->refCount) == 0)
            strong->release();
    }
    RefCounted* weak = self->weakRef;
    if (weak) {
        RefCounted* object = (RefCounted*)((char*)weak + 0x20);
        if (((addRefCount(&object->refCount, adjustment) - 1) & 0x3ff) == 0)
            object->release();
    }
    NiTimeController_dtor(self);
}
}   // namespace ns_BSAttachRefController_dtor

// @f4 0x1401c9750
namespace ns_BSAttachRefController_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x90];
    Object3* m90; // +0x90
    Object2* m98; // +0x98
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1(int);
    int m8; // +0x8
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* NiTimeController_dtor(void*);

void* BSAttachRefController_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->m98 != 0)
    {
        Object2* value = apArg1->m98;
        long count0 = _InterlockedDecrement((long*)&apArg1->m98->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    int value6 = -1;
    if (apArg1->m90 != 0)
    {
        Object4* sub = (Object4*)&apArg1->m90->m20;
        long result2 = _InterlockedDecrement((long*)&sub->m8);
        if (((result2) & 0x3ff) == 0)
        {
            sub->vf1();
        }
        value6 = result2;
    }
    NiTimeController_dtor(apArg1);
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
}   // namespace ns_BSAttachRefController_scalar_deleting_dtor

// @f4 0x1401c9810
namespace ns_BSAttachRefController_GetRTTI {
class NiRTTI;
extern const NiRTTI BSAttachRefController_ms_RTTI;

class BSAttachRefController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

const NiRTTI* BSAttachRefController::GetRTTI() const
{
    return &BSAttachRefController_ms_RTTI;
}
}   // namespace ns_BSAttachRefController_GetRTTI

// @f4 0x1401c9820
namespace ns_NiAVObject_GetSelectiveUpdateTransforms {
// An object with packed flags at +0x108.  src: reasoned name
struct Flags {
    char unknown000[0x108];
    uint64_t bits;

    uint32_t NiAVObject_GetSelectiveUpdateTransforms() const;
};

// The 1-bit field at bit 2.
uint32_t Flags::NiAVObject_GetSelectiveUpdateTransforms() const
{
    return (bits >> 2) & 1;
}
}   // namespace ns_NiAVObject_GetSelectiveUpdateTransforms

// @f4 0x1401c9830
namespace ns_NiAVObject_GetTransIsIdentity {
struct Flags
{
	char pad00[0x108];
	unsigned __int64 uiFlags;
};

unsigned int NiAVObject_GetTransIsIdentity(const Flags* apThis)
{
	return static_cast<unsigned int>((apThis->uiFlags >> 45) & 0x1);
}
}   // namespace ns_NiAVObject_GetTransIsIdentity

// @f4 0x1401c9840
namespace ns_NiTimeController_SetComputeScaledTime {
// An object with 16-bit flags at +0x10.  src: reasoned name
struct Flags {
    char unknown000[0x10];
    uint16_t bits;

    void NiTimeController_SetComputeScaledTime(bool on);
};

// Turns flag 0x40 on or off.
void Flags::NiTimeController_SetComputeScaledTime(bool on)
{
    if (on)
        bits |= 0x40;
    else
        bits &= ~0x40;
}
}   // namespace ns_NiTimeController_SetComputeScaledTime

// @f4 0x1429af8e0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSAttachRefController {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSAttachRefController;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSAttachRefController(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSAttachRefController);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSAttachRefController

// @f4 0x1429af8f0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSAttachRefController {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSAttachRefController;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSAttachRefController(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSAttachRefController);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSAttachRefController

// @f4 0x1429af900
namespace ns_init_BSAttachRefController_ms_RTTI {
extern "C" {
void NiRTTI_ctor(void* a, const char* name, void* c);
extern uint8_t BSAttachRefController_ms_RTTI;
extern uint8_t NiTimeController_ms_RTTI;
}

// src: string BSAttachRefController; registers this Gamebryo type.
void RegisterType_BSAttachRefController()
{
    NiRTTI_ctor(&BSAttachRefController_ms_RTTI, "BSAttachRefController", &NiTimeController_ms_RTTI);
}
}   // namespace ns_init_BSAttachRefController_ms_RTTI

// @f4 0x1429af920
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BSAttachRefController {
extern unsigned char EmptyIdentifierSC_BSAttachRefController[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BSAttachRefController()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BSAttachRefController, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BSAttachRefController

// @f4 0x142b59b60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSAttachRefController {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSAttachRefController()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSAttachRefController

// @f4 0x142b59b70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSAttachRefController {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSAttachRefController()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSAttachRefController
