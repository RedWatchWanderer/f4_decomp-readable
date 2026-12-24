// Functions of game/ai/Interactions in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <new>
#include <stdint.h>
#include <time.h>
#include <xmmintrin.h>

// @f4 0x140e93870
namespace ns_Interactions_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool Interactions_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_Interactions_lambda_3917b636_operator_call

// @f4 0x140e938c0
namespace ns_Interactions_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Interactions_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_Interactions_lambda_4b841932_operator_call

// @f4 0x140e93910
namespace ns_MountInteraction_ctor_Interactions {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    unsigned char m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern unsigned char MountInteraction_vftable[];
void RefrInteraction_ctor(void*);
void BSTArrayBase_ctor(void*);
void BSTArrayBase_InitialReserve(void*, void*, int, int);
void BSTArrayHeapAllocator_ctor(void*);

void* MountInteraction_ctor_Interactions(Object* apArg1)
{
    StackObj20 tmp;
    RefrInteraction_ctor(apArg1);
    apArg1->m0 = MountInteraction_vftable;
    BSTArrayHeapAllocator_ctor(&apArg1->m20);
    Object2* sub = (Object2*)&apArg1->m20;
    BSTArrayBase_ctor(&sub->m10);
    tmp.m0 = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    tmp.m8 = sub;
    BSTArrayBase_InitialReserve(&sub->m10, &tmp, 8 - 6, 8);
    return apArg1;
}
}   // namespace ns_MountInteraction_ctor_Interactions

// @f4 0x140e93990
namespace ns_MountInteraction_ctor_Actor {
// The vtable of MountInteraction.  src: symbol map
extern "C" char MountInteraction_vftable[];

// Constructs the base interaction from its two handles.  src: reasoned name
extern "C" void RefrInteraction_ctor_Actor(void* aSelf, void* aHandle, void* aOther);

// Constructs the array's allocator.  src: reasoned name
extern "C" void* BSTArrayHeapAllocator_ctor(void* aAllocator);

// Constructs the array's base.  src: reasoned name
extern "C" void* BSTArrayBase_ctor(void* aBase);

// Allocates the array's initial capacity.  src: reasoned name
extern "C" bool BSTArrayBase_InitialReserve(void* aBase, void* aFunctor, unsigned int aCount, unsigned int aItemSize);

// The interaction's element array.  src: reasoned name
struct ElementArray
{
    BSTArrayHeapAllocator alloc;  // 0x00
    BSTArrayBase base;            // 0x10
};

// The interaction object.  src: reasoned name
struct MountInteraction
{
    void* m_pVtable;         // 0x00
    char pad008[0x18];
    ElementArray m_array;    // 0x20
};

// Constructs a mount interaction.
// src: reasoned name
void* MountInteraction_ctor_Actor(MountInteraction* self, void* aHandle, void* aOther)
{
    RefrInteraction_ctor_Actor(self, aHandle, aOther);
    self->m_pVtable = MountInteraction_vftable;

    ElementArray* array = &self->m_array;
    BSTArrayHeapAllocator_ctor(&array->alloc);
    BSTArrayBase_ctor(&array->base);

    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->alloc);
    BSTArrayBase_InitialReserve(&array->base, &functor, 2, 8);

    return self;
}
}   // namespace ns_MountInteraction_ctor_Actor

// @f4 0x140e93a10
namespace ns_MountInteraction_QInteractMethod {
class MountInteraction;

int MountInteraction_QInteractMethod(const MountInteraction*)
{
    return 0;
}
}   // namespace ns_MountInteraction_QInteractMethod

// @f4 0x140e93a20
namespace ns_MountInteraction_CanInteractionTeleport {
class MountInteraction;

// src: RTTI (slot 4 of MountInteraction's vtable); the function's name is not known. It returns true.
bool MountInteraction_CanInteractionTeleport(MountInteraction* object)
{
    return true;
}
}   // namespace ns_MountInteraction_CanInteractionTeleport

// @f4 0x140e93a30
namespace ns_MountInteraction_QExpectedSitSleepState {
class MountInteraction;

unsigned int MountInteraction_QExpectedSitSleepState(const MountInteraction*)
{
    return 0x2u;
}
}   // namespace ns_MountInteraction_QExpectedSitSleepState

// @f4 0x140e93a40
namespace ns_MountInteraction_GetTargetActorHandle {
struct Self {
    void* f00;
    void* f08;
    int f10;
    int value;
};

// src: reasoned — copies the field at 0x14 through an out pointer
int* MountInteraction_GetTargetActorHandle(Self* self, int* out)
{
    *out = self->value;
    return out;
}
}   // namespace ns_MountInteraction_GetTargetActorHandle

// @f4 0x140e93a50
namespace ns_MountInteraction_CanBeginInteractionImpl {
// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class MountHandleRefObject {
public:
    virtual ~MountHandleRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (Actor, a TESObjectREFR: its BSHandleRefObject base at +0x20, flags at +0x43C; slot 192 used here)
class MountActor {
public:
    virtual void Slot000();
    virtual void Slot001();
    virtual void Slot002();
    virtual void Slot003();
    virtual void Slot004();
    virtual void Slot005();
    virtual void Slot006();
    virtual void Slot007();
    virtual void Slot008();
    virtual void Slot009();
    virtual void Slot010();
    virtual void Slot011();
    virtual void Slot012();
    virtual void Slot013();
    virtual void Slot014();
    virtual void Slot015();
    virtual void Slot016();
    virtual void Slot017();
    virtual void Slot018();
    virtual void Slot019();
    virtual void Slot020();
    virtual void Slot021();
    virtual void Slot022();
    virtual void Slot023();
    virtual void Slot024();
    virtual void Slot025();
    virtual void Slot026();
    virtual void Slot027();
    virtual void Slot028();
    virtual void Slot029();
    virtual void Slot030();
    virtual void Slot031();
    virtual void Slot032();
    virtual void Slot033();
    virtual void Slot034();
    virtual void Slot035();
    virtual void Slot036();
    virtual void Slot037();
    virtual void Slot038();
    virtual void Slot039();
    virtual void Slot040();
    virtual void Slot041();
    virtual void Slot042();
    virtual void Slot043();
    virtual void Slot044();
    virtual void Slot045();
    virtual void Slot046();
    virtual void Slot047();
    virtual void Slot048();
    virtual void Slot049();
    virtual void Slot050();
    virtual void Slot051();
    virtual void Slot052();
    virtual void Slot053();
    virtual void Slot054();
    virtual void Slot055();
    virtual void Slot056();
    virtual void Slot057();
    virtual void Slot058();
    virtual void Slot059();
    virtual void Slot060();
    virtual void Slot061();
    virtual void Slot062();
    virtual void Slot063();
    virtual void Slot064();
    virtual void Slot065();
    virtual void Slot066();
    virtual void Slot067();
    virtual void Slot068();
    virtual void Slot069();
    virtual void Slot070();
    virtual void Slot071();
    virtual void Slot072();
    virtual void Slot073();
    virtual void Slot074();
    virtual void Slot075();
    virtual void Slot076();
    virtual void Slot077();
    virtual void Slot078();
    virtual void Slot079();
    virtual void Slot080();
    virtual void Slot081();
    virtual void Slot082();
    virtual void Slot083();
    virtual void Slot084();
    virtual void Slot085();
    virtual void Slot086();
    virtual void Slot087();
    virtual void Slot088();
    virtual void Slot089();
    virtual void Slot090();
    virtual void Slot091();
    virtual void Slot092();
    virtual void Slot093();
    virtual void Slot094();
    virtual void Slot095();
    virtual void Slot096();
    virtual void Slot097();
    virtual void Slot098();
    virtual void Slot099();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Slot136();
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual void Slot140();
    virtual void Slot141();
    virtual void Slot142();
    virtual void Slot143();
    virtual void Slot144();
    virtual void Slot145();
    virtual void Slot146();
    virtual void Slot147();
    virtual void Slot148();
    virtual void Slot149();
    virtual void Slot150();
    virtual void Slot151();
    virtual void Slot152();
    virtual void Slot153();
    virtual void Slot154();
    virtual void Slot155();
    virtual void Slot156();
    virtual void Slot157();
    virtual void Slot158();
    virtual void Slot159();
    virtual void Slot160();
    virtual void Slot161();
    virtual void Slot162();
    virtual void Slot163();
    virtual void Slot164();
    virtual void Slot165();
    virtual void Slot166();
    virtual void Slot167();
    virtual void Slot168();
    virtual void Slot169();
    virtual void Slot170();
    virtual void Slot171();
    virtual void Slot172();
    virtual void Slot173();
    virtual void Slot174();
    virtual void Slot175();
    virtual void Slot176();
    virtual void Slot177();
    virtual void Slot178();
    virtual void Slot179();
    virtual void Slot180();
    virtual void Slot181();
    virtual void Slot182();
    virtual void Slot183();
    virtual void Slot184();
    virtual void Slot185();
    virtual void Slot186();
    virtual void Slot187();
    virtual void Slot188();
    virtual void Slot189();
    virtual void Slot190();
    virtual void Slot191();
    virtual bool Slot192(int unk);  // slot 192

    uint8_t unk008[0x18];
    MountHandleRefObject handleRef;  // 20
    uint8_t unk030[0x43c - 0x30];
    uint32_t flags43C;               // 43C

    bool IsFlag2() const
    {
        return ((flags43C >> 1) & 1) != 0;
    }
};

// src: modding community (an NiPointer to the actor: releasing it drops the handle reference count)
struct MountActorPointer {
    MountActor* object;

    void Release()
    {
        if (object) {
            MountHandleRefObject* ref = &object->handleRef;
            if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

class MountInteraction;
bool RefrInteraction_GetTargetAsActor(MountInteraction* interaction, MountActorPointer& actor) throw();  // the interaction's actor

// src: RTTI (slot 8 of MountInteraction's vtable); the function's name is not known. True when the interaction has an
// actor whose flag bit 1 (+0x43C) is set and whose slot 192 (with 0) answers false.
bool MountInteraction_CanBeginInteractionImpl(MountInteraction* interaction, void* unused)
{
    MountActorPointer actor;
    actor.object = 0;
    bool result = RefrInteraction_GetTargetAsActor(interaction, actor) && actor.object->IsFlag2() && !actor.object->Slot192(0);
    actor.Release();
    return result;
}
}   // namespace ns_MountInteraction_CanBeginInteractionImpl

// @f4 0x140e93e90
namespace ns_MountInteraction_EndInteractionFinalizeImpl {
void MountInteraction_EndMountState();

void MountInteraction_EndInteractionFinalizeImpl(void)
{
    MountInteraction_EndMountState();
    return;
}
}   // namespace ns_MountInteraction_EndInteractionFinalizeImpl

// @f4 0x140e93ea0
namespace ns_MountInteraction_SyncImpl {
struct PackedReference
{
    virtual void Destroy(unsigned flags);
    virtual void DeleteThis();
    long references;

    void Release()
    {
        if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct SceneObject
{
    void* vtable;
    void* owner;
    void* baseObject;
    void* state;
    PackedReference reference;
};

struct ScenePointer
{
    SceneObject* object;

    ScenePointer() : object(0) {}
    bool IsPresent() const { return object ? true : false; }

    void Release()
    {
        if (object)
            object->reference.Release();
    }
};

struct Request;
struct RequestPointer
{
    Request* request;
    explicit RequestPointer(Request* value);
    void Release(unsigned flags);
};

struct Request
{
    virtual void Destroy(unsigned flags);
    long references;
    uint32_t state;
    void* subject;

    unsigned MountInteraction_SyncImpl();
};

RequestPointer::RequestPointer(Request* value) : request(value)
{
    if (request)
        _InterlockedIncrement(&request->references);
}

void RequestPointer::Release(unsigned flags)
{
    Request* value = request;
    if (value && _InterlockedDecrement(&value->references) == 0)
        value->Destroy(flags);
}

struct RequestQueue;
extern RequestQueue* BSTSingletonSDMBase_pinstanceS_ProcessLists;

void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(void** subject, ScenePointer* output);
bool RefrInteraction_GetTargetAsActor(Request* request, ScenePointer* output);
bool RefrInteraction_GetTargetHas3D(Request* request);
void ProcessLists_AddToSyncQueue(RequestQueue* queue, RequestPointer* request);
unsigned MountInteraction_SyncWithMount(Request* request, const ScenePointer* subject, const ScenePointer* target);

// src: PC_PDB_2019 0x140e93ea0
unsigned Request::MountInteraction_SyncImpl()
{
    unsigned result = 2;
    ScenePointer subjectReference;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&subject, &subjectReference);
    ScenePointer targetReference;
    if (subjectReference.IsPresent())
    {
        if (RefrInteraction_GetTargetAsActor(this, &targetReference))
        {
            if (!RefrInteraction_GetTargetHas3D(this))
            {
                RequestPointer queued(this);
                ProcessLists_AddToSyncQueue(BSTSingletonSDMBase_pinstanceS_ProcessLists, &queued);
                result = 1;
                queued.Release(result);
            }
            else
            {
                result = MountInteraction_SyncWithMount(this, &subjectReference, &targetReference);
            }
        }
        targetReference.Release();
        subjectReference.object->reference.Release();
    }
    return result;
}
}   // namespace ns_MountInteraction_SyncImpl

// @f4 0x140e94150
namespace ns_MountInteraction_AssignInteractionImpl {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(void* self, void** out);
extern "C" void ExtraDataList_SetInteraction(void* self, void* arg);

struct Cls {
    uint8_t unk00[0x14];
    uint8_t unk14[0xec];
    void* unk100;
};

struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void MountInteraction_AssignInteractionImpl(Cls* self, void* arg)
{
    void* result = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(self->unk14, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        ExtraDataList_SetInteraction(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(ptr) + 0x100), arg);
        void** vtbl = *reinterpret_cast<void***>(ptr);
        reinterpret_cast<void(*)(void*, uint32_t)>(vtbl[0x68 / 8])(ptr, 0x80000000U);
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl2 = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl2[1])(rc);
        }
    }
}
}   // namespace ns_MountInteraction_AssignInteractionImpl

// @f4 0x140e946d0
namespace ns_MountInteraction_BeginMountState {
class Actor;
class BSHandleRefObject : public NiRefObject {
public:
  virtual void DeleteThis() throw();
  void Release() throw() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
class ExtraDataList;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceComponents[0xe0 - 0x30];
  TESForm *pObjectReference;
  char referenceData[0x18];
  ExtraDataList *spExtraList;
  bool IsAnOwner(const Actor *, bool, bool) const throw();
  TESForm *GetOwner() const throw();
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  template <class H> explicit NiPointer(const H &handle) throw();
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned I, unsigned A> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class H> class BSPointerHandle : public H {
public:
  BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &rhs) throw() { value = rhs.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;
class HandleManager;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class M> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> H;
  static bool GetSmartPointer(const H &handle, NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (out.ptr->m_uiRefCount >> 11) != index) {

        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
  static bool GetSmartPointer(H &handle, NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (out.ptr->m_uiRefCount >> 11) != index) {

        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};

class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData() throw();
  volatile long refCount;
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  BGSObjectInstance(TESForm *, TBO_InstanceData *) throw();
  ~BGSObjectInstance() throw() {
    TBO_InstanceData *data = spInstanceData;
    if (data && !_InterlockedDecrement(&data->refCount))
      delete data;
  }
};
class ExtraDataList {
public:
  bool GetOwnedNoCrime() const throw();
  TBO_InstanceData *GetInstanceData() const throw();
};
class MovementControl {
public:
  virtual ~MovementControl();
  virtual void SetSpeed(float) throw();
};
class MovementControllerNPC {
public:
  virtual ~MovementControllerNPC();
  virtual void Initialize();
  virtual void Shutdown();
  virtual MovementControl *GetInterface(const void *);
  void SetControlsDriven() throw();
  void SetAIDriven() throw();
};
class Actor : public TESObjectREFR {
public:
  float GetLooking() const throw();
  void SetLooking(float) throw();
  void StealAlarm(TESObjectREFR *, BGSObjectInstance *, int, int, TESForm *,
                  bool) throw();
  ActorHandle GetActorHandle() throw();
  bool QSupportsMountDirectControl() const throw();
};
extern MovementControllerNPC *const &Actor_QMovementControllerNPC(const Actor *) throw();
class PlayerCharacter {
public:
  struct Methods {
    void *actorMethods[284];
    void (PlayerCharacter::*SetLastRiddenMount)(ActorHandle) throw();
    ActorHandle (PlayerCharacter::*QLastRiddenMount)() const throw();
  } *methods;
  ActorHandle Actor_GetActorHandle() throw();
};
extern PlayerCharacter *pPlayer_2;
extern Actor *TESObjectREFR_pPlayerRefr;
extern float fHorseControlsDampenTimeMultiplierS_uValue_str;
extern const char IMovementSetPlayerControls_TypeString;
class BGSDynamicPersistenceManager;
extern BGSDynamicPersistenceManager *BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager;
extern bool BGSDynamicPersistenceManager_DemoteReference(BGSDynamicPersistenceManager *, TESObjectREFR *,
                          PlayerCharacter *, bool) throw();
extern bool BGSDynamicPersistenceManager_PromoteReference(BGSDynamicPersistenceManager *, TESObjectREFR *,
                          PlayerCharacter *) throw();
class PlayerCamera {
public:
  char cameraState[0x64];
  ActorHandle hCameraTarget;
  void StartMountMode(const NiPointer<Actor> &) throw();
};
extern PlayerCamera *BSTSingletonSDMBase_pinstanceS_PlayerCamera;
class RefrInteraction {
public:
  char syncState[0x10];
  ActorHandle hActor;
  bool GetTargetAsActor(NiPointer<Actor> &) const throw();
};
class MountInteraction : public RefrInteraction {
  void BeginMountState() throw();
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorHandles;
template <class T>
template <class H>
NiPointer<T>::NiPointer(const H &handle) throw() : ptr(0) {
  BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle,
                                                                     *this);
}
// src: PC_PDB_2019 0x140e946d0
void MountInteraction::BeginMountState() throw() {
  NiPointer<Actor> spactor;
  ActorHandles::GetSmartPointer(hActor, spactor);
  NiPointer<Actor> spmount;
  if (!spactor.ptr || !GetTargetAsActor(spmount))
    return;
  ExtraDataList *extra = spmount.ptr->spExtraList;
  TESForm *base = spmount.ptr->pObjectReference;
  BGSObjectInstance objInstance(base, extra->GetInstanceData());
  bool owned = spmount.ptr->IsAnOwner(spactor.ptr, true, false);
  if (!owned && !spmount.ptr->spExtraList->GetOwnedNoCrime()) {
    Actor *mount = spmount.ptr;
    spactor.ptr->StealAlarm(mount, &objInstance, 1, 0, mount->GetOwner(),
                            false);
  }
  if (spactor.ptr == TESObjectREFR_pPlayerRefr) {
    if (owned) {
      NiPointer<Actor> pprev(
          (pPlayer_2->*pPlayer_2->methods->QLastRiddenMount)());
      if (pprev.ptr != spmount.ptr) {
        if (pprev.ptr)
          BGSDynamicPersistenceManager_DemoteReference(BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager, pprev.ptr, pPlayer_2, false);
        BGSDynamicPersistenceManager_PromoteReference(BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager, spmount.ptr, pPlayer_2);
      }
      PlayerCharacter *player = pPlayer_2;
      (player->*player->methods->SetLastRiddenMount)(
          spmount.ptr->GetActorHandle());
    }
    PlayerCamera *camera = BSTSingletonSDMBase_pinstanceS_PlayerCamera;
    if (pPlayer_2->Actor_GetActorHandle().value == camera->hCameraTarget.value)
      BSTSingletonSDMBase_pinstanceS_PlayerCamera->StartMountMode(spmount);
    if (Actor_QMovementControllerNPC(spmount.ptr) &&
        spmount.ptr->QSupportsMountDirectControl()) {
      Actor_QMovementControllerNPC(spmount.ptr)->SetControlsDriven();
      MovementControl *control =
          Actor_QMovementControllerNPC(spmount.ptr)->GetInterface(&IMovementSetPlayerControls_TypeString);
      if (control)
        control->SetSpeed(fHorseControlsDampenTimeMultiplierS_uValue_str);
    }
  } else
    Actor_QMovementControllerNPC(spactor.ptr)->SetAIDriven();
  Actor *mount = spmount.ptr;
  mount->SetLooking(spactor.ptr->GetLooking());
}
}   // namespace ns_MountInteraction_BeginMountState

// @f4 0x140e94b40
namespace ns_Interactions_lambda_378f78f5_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int Interactions_lambda_378f78f5_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_Interactions_lambda_378f78f5_operator_call

// @f4 0x140e94b70
namespace ns_Interactions_lambda_087166ea_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int Interactions_lambda_087166ea_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_Interactions_lambda_087166ea_operator_call

// @f4 0x140e94ba0
namespace ns_Interactions_lambda_2b82992e_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool Interactions_lambda_2b82992e_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_Interactions_lambda_2b82992e_operator_call

// @f4 0x140e94c20
namespace ns_Interactions_lambda_1e21093c_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool Interactions_lambda_1e21093c_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_Interactions_lambda_1e21093c_operator_call

// @f4 0x140e94cb0
namespace ns_Interactions_lambda_687f6c1d_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool Interactions_lambda_687f6c1d_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_Interactions_lambda_687f6c1d_operator_call

// @f4 0x140e94cd0
namespace ns_Interactions_lambda_687f6c1d_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool Interactions_lambda_687f6c1d_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, apArg);
	return true;
}
}   // namespace ns_Interactions_lambda_687f6c1d_helper_func_cdecl

// @f4 0x140e94d20
namespace ns_Interactions_lambda_01417fc1_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool Interactions_lambda_01417fc1_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_Interactions_lambda_01417fc1_operator_call

// @f4 0x140e94d70
namespace ns_Interactions_lambda_01417fc1_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Interactions_lambda_01417fc1_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_Interactions_lambda_01417fc1_helper_func_cdecl

// @f4 0x140e94e10
namespace ns_Interactions_lambda_fda10884_operator_call {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int Interactions_lambda_fda10884_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, slot);
    return 1;
}
}   // namespace ns_Interactions_lambda_fda10884_operator_call

// @f4 0x140e94e50
namespace ns_Interactions_lambda_aa9c08e9_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int Interactions_lambda_aa9c08e9_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_Interactions_lambda_aa9c08e9_operator_call

// @f4 0x140e94e90
namespace ns_Interactions_lambda_6a542c0e_operator_call {
struct Form
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector
{
    void* unk00;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t Interactions_lambda_6a542c0e_operator_call(Functor* self, Form** form)
{
    return (*self)(form);
}
}   // namespace ns_Interactions_lambda_6a542c0e_operator_call

// @f4 0x140e94f40
namespace ns_BSTArray_Add_int_ActorCopyGraphVariableChannel {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_Add_int_ActorCopyGraphVariableChannel(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_int_ActorCopyGraphVariableChannel

// @f4 0x140e94fb0
namespace ns_BSTArray_Add_BSTAnimationGraphDataChannel_ActorCopyGraphVariableChannel {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_Add_BSTAnimationGraphDataChannel_ActorCopyGraphVariableChannel(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTAnimationGraphDataChannel_ActorCopyGraphVariableChannel

// @f4 0x140e950a0
namespace ns_AutoRegisterCreator_ctor_MountInteraction {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_MountInteraction[];
extern const void* const AutoRegisterCreator_vftable_MountInteraction[];

struct FixedString {
    const char* data;
};

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_RefrInteraction();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_PassengerInteraction_2(void* factories, const FixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct LocalAutoRegisterCreator {
    const void* const* vftable;

    LocalAutoRegisterCreator* AutoRegisterCreator_ctor_MountInteraction(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
LocalAutoRegisterCreator* LocalAutoRegisterCreator::AutoRegisterCreator_ctor_MountInteraction(const FixedString& name)
{
    vftable = AutoRegisterFactory_vftable_MountInteraction;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_PassengerInteraction_2(BSTSingletonImplicit_QInstance_RefrInteraction()->factories, name, self);
    vftable = AutoRegisterCreator_vftable_MountInteraction;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_MountInteraction

// @f4 0x140e950f0
namespace ns_AutoRegisterFactory_ctor_MountInteraction {
// The factory vtable this constructor installs; src: RTTI vtable symbol
// ??_7?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterCloak@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@6B@
extern void *AutoRegisterFactory_vftable_MountInteraction;

// The object being registered.
struct RegisterObject {
    void **vtable;   // +0x00
};

// The registration manager the object registers itself with.
struct RegisterManager {
    uint64_t unk000;
    uint64_t unk008;
};

RegisterManager *BSTSingletonImplicit_QInstance_RefrInteraction();
void BSTScatterTableBase_SetAtImpl_PassengerInteraction_2(void *manager, void *creator, RegisterObject **registered);

void *AutoRegisterFactory_ctor_MountInteraction(RegisterObject *self, void *creator)
{
    self->vtable = &AutoRegisterFactory_vftable_MountInteraction;

    RegisterObject *registered = self;
    BSTScatterTableBase_SetAtImpl_PassengerInteraction_2(&BSTSingletonImplicit_QInstance_RefrInteraction()->unk008, creator, &registered);

    return self;
}
}   // namespace ns_AutoRegisterFactory_ctor_MountInteraction

// @f4 0x140e95140
namespace ns_BSTAnimationGraphDataChannel_ctor_int {
// BSFixedString: one pooled string pointer.  src: symbol map (copy constructor name)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};

class Actor;
class ActorCopyGraphVariableChannel;

// Intrusive reference count base.  src: reasoned (zeroed before the vtable store, i.e. by a base constructor)
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

// src: RTTI (BSAnimationGraphChannel): a named, reference-counted channel feeding a value into an animation graph
class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    // Copies the name; the count is zeroed by the base.
    BSAnimationGraphChannel(const BSFixedString& name) : name(name) {}
    virtual ~BSAnimationGraphChannel();

    BSFixedString name;
};

// src: RTTI (BSTAnimationGraphDataChannel<Ref, T, Channel>): the channel's value and the object it reads it from
template <class Ref, class T, class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel {
public:
    // Zeroes the value before copying the initial one.
    BSTAnimationGraphDataChannel(const BSFixedString& name, Ref* ref, const T& initial)
        : BSAnimationGraphChannel(name), value(0), ref(ref)
    {
        value = initial;
    }
    virtual ~BSTAnimationGraphDataChannel();

    T value;
    Ref* ref;
};

// src: RTTI (constructor of the BSTAnimationGraphDataChannel whose vtable it stores)
template BSTAnimationGraphDataChannel<Actor, int, ActorCopyGraphVariableChannel>::BSTAnimationGraphDataChannel(
    const BSFixedString& name, Actor* ref, const int& initial);
}   // namespace ns_BSTAnimationGraphDataChannel_ctor_int

// @f4 0x140e951a0
namespace ns_BSTAnimationGraphDataChannel_ctor_float_ActorCopyGraphVariableChannel {
// BSFixedString: one pooled string pointer.  src: symbol map (copy constructor name)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};

class Actor;
class ActorCopyGraphVariableChannel;

// Intrusive reference count base.  src: reasoned (zeroed before the vtable store, i.e. by a base constructor)
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

// src: RTTI (BSAnimationGraphChannel): a named, reference-counted channel feeding a value into an animation graph
class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    // Copies the name; the count is zeroed by the base.
    BSAnimationGraphChannel(const BSFixedString& name) : name(name) {}
    virtual ~BSAnimationGraphChannel();

    BSFixedString name;
};

// src: RTTI (BSTAnimationGraphDataChannel<Ref, T, Channel>): the channel's value and the object it reads it from
template <class Ref, class T, class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel {
public:
    // Zeroes the value before copying the initial one.
    BSTAnimationGraphDataChannel(const BSFixedString& name, Ref* ref, const T& initial)
        : BSAnimationGraphChannel(name), value(0), ref(ref)
    {
        value = initial;
    }
    virtual ~BSTAnimationGraphDataChannel();

    T value;
    Ref* ref;
};

// src: RTTI (constructor of the BSTAnimationGraphDataChannel whose vtable it stores)
template BSTAnimationGraphDataChannel<Actor, float, ActorCopyGraphVariableChannel>::BSTAnimationGraphDataChannel(
    const BSFixedString& name, Actor* ref, const float& initial);
}   // namespace ns_BSTAnimationGraphDataChannel_ctor_float_ActorCopyGraphVariableChannel

// @f4 0x140e95200
namespace ns_BSTArray_ctor_BSTSmartPointer_BSAnimationGraphChannel_BSTSmartPointerIntrusiveRefCount_uint {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry
{
    void* value;
};

// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTArray_ctor_BSTSmartPointer_BSAnimationGraphChannel_BSTSmartPointerIntrusiveRefCount_uint(PointerEntryArray* array, uint32_t capacity)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace ns_BSTArray_ctor_BSTSmartPointer_BSAnimationGraphChannel_BSTSmartPointerIntrusiveRefCount_uint

// @f4 0x140e952d0
namespace ns_BSTArray_dtor_Interactions {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// An object kept alive by an intrusive reference count.
struct RefCountedItem {
    virtual ~RefCountedItem();

    long refCount;  // 08
};

// A BSTArray of reference-counted pointers.
struct RefCountedItemArray {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

void BSTArray_dtor_Interactions(RefCountedItemArray* array)
{
    RefCountedItem** items = static_cast<RefCountedItem**>(array->allocator.data);
    if (items) {
        uint32_t count = array->base.size;
        if (count) {
            for (uint64_t i = count; i != 0; --i) {
                RefCountedItem* item = *items;
                if (item && _InterlockedDecrement(&item->refCount) == 0) {
                    delete item;
                }
                ++items;
            }
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}
}   // namespace ns_BSTArray_dtor_Interactions

// @f4 0x140e95360
namespace ns_MountInteraction_dtor {
// MountInteraction_dtor: runs BSTArray_dtor_Interactions on its part at +0x20, then RefrInteraction_dtor on itself.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00

    void BSTArray_dtor_Interactions();
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    Inner part;  // 20

    void RefrInteraction_dtor();
    void MountInteraction_dtor();
};

void Object::MountInteraction_dtor()
{
    part.BSTArray_dtor_Interactions();
    RefrInteraction_dtor();
}
}   // namespace ns_MountInteraction_dtor

// @f4 0x140e95380
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MountInteraction {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class RefrInteraction;

// src: RTTI (IBSTCreator<RefrInteraction>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_dtor_MountInteraction(unsigned int flags);
};

template <>
void* IBSTCreator<RefrInteraction>::AutoRegisterCreator_scalar_deleting_dtor_MountInteraction(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MountInteraction

// @f4 0x140e953d0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MountInteraction {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class RefrInteraction;

// src: RTTI (IBSTCreator<RefrInteraction>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_MountInteraction(unsigned int flags);
};

template <>
void* IBSTCreator<RefrInteraction>::AutoRegisterFactory_scalar_deleting_dtor_MountInteraction(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MountInteraction

// @f4 0x140e95420
namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_int_ActorCopyGraphVariableChannel {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSAnimationGraphChannel_vftable[];
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTAnimationGraphDataChannel_scalar_deleting_dtor_int(void** self, uint32_t flags) {
    self[0] = BSAnimationGraphChannel_vftable;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_int_ActorCopyGraphVariableChannel

// @f4 0x140e95490
namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_float_ActorCopyGraphVariableChannel {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSAnimationGraphChannel_vftable[];
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTAnimationGraphDataChannel_scalar_deleting_dtor_float_ActorCopyGraphVariableChannel(void** self, uint32_t flags) {
    self[0] = BSAnimationGraphChannel_vftable;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_float_ActorCopyGraphVariableChannel

// @f4 0x140e95500
namespace ns_BSTDerivedCreator_MountInteraction_RefrInteraction_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class MountInteraction;

class RefrInteraction;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VRefrInteraction@@@@)
template <>
struct IBSTCreator<RefrInteraction> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMountInteraction@@VRefrInteraction@@@@)
template <>
struct BSTDerivedCreator<MountInteraction, RefrInteraction> : public IBSTCreator<RefrInteraction> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<MountInteraction, RefrInteraction>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<MountInteraction, RefrInteraction>* object, unsigned int flags)
{
    object->BSTDerivedCreator<MountInteraction, RefrInteraction>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_MountInteraction_RefrInteraction_scalar_deleting_dtor

// @f4 0x140e95550
namespace ns_MountInteraction_scalar_deleting_dtor {
// MountInteraction_scalar_deleting_dtor: MountInteraction, virtual function slot 0 (deleting destructor): tears down
// the member at +0x20 and the base interaction, then returns the object to the small-block
// pool when bit 0 of a_flags asks for it.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

struct MountInteractionData
{
    void BSTArray_dtor_Interactions();
};

struct MountInteraction
{
    MountInteraction* MountInteraction_scalar_deleting_dtor(unsigned int a_flags);
    void RefrInteraction_dtor();

    unsigned char pad00[0x20];
    MountInteractionData data;
};

MountInteraction* MountInteraction::MountInteraction_scalar_deleting_dtor(unsigned int a_flags)
{
    data.BSTArray_dtor_Interactions();
    RefrInteraction_dtor();
    if (a_flags & 1) {
        if (MemoryManager_Instance_uiinitFence.state != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_MountInteraction_scalar_deleting_dtor

// @f4 0x140e955f0
namespace ns_BSTArray_AddUninitialized_Interactions {
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_AddUninitialized_BSAnimationGraphChannel(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace ns_BSTArray_AddUninitialized_Interactions

// @f4 0x140e95630
namespace ns_BSTArray_Clear_Interactions {
struct RefCountedObject {
    virtual void DeleteThis(uint32_t flags);
    uint32_t refCount;
};

struct RefCountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_Clear_Interactions(RefCountedArray* array, bool freeMemory)
{
    if (array->allocator.data) {
        uint32_t count = array->base.size;
        if (count != 0) {
            size_t remaining = count;
            RefCountedObject** entry = static_cast<RefCountedObject**>(array->allocator.data);
            do {
                RefCountedObject* object = *entry;
                if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0) {
                    object->DeleteThis(1);
                }
                ++entry;
            } while (--remaining != 0);
        }
        if (freeMemory) {
            array->allocator.Deallocate();
        }
        array->base.size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_Interactions

// @f4 0x140e956b0
namespace ns_BSTDerivedCreator_MountInteraction_RefrInteraction_Create {
class MemoryManager;
class MountInteraction;
class RefrInteraction;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern MountInteraction* MountInteraction_ctor_Interactions(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<MountInteraction, RefrInteraction> {
public:
    virtual ~BSTDerivedCreator();
    virtual MountInteraction* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
MountInteraction* BSTDerivedCreator<MountInteraction, RefrInteraction>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x38;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return MountInteraction_ctor_Interactions(storage);
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_MountInteraction_RefrInteraction_Create

// @f4 0x140e95700
namespace ns_BSTDerivedCreator_MountInteraction_RefrInteraction_Destroy {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class MountInteraction;

template <class TDerived, class TBase> struct BSTDerivedCreator;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVSyncQueueObj@@)
class SyncQueueObj : public BSIntrusiveRefCounted {
public:
    virtual ~SyncQueueObj() {}
};

// src: RTTI (.?AVRefrInteraction@@)
class RefrInteraction : public SyncQueueObj {
public:
    virtual ~RefrInteraction() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<MountInteraction, RefrInteraction>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<MountInteraction, RefrInteraction>* creator, RefrInteraction* object)
{
    delete object;
}
}   // namespace ns_BSTDerivedCreator_MountInteraction_RefrInteraction_Destroy

// @f4 0x140e95720
namespace ns_BSTArray_DestructItems_Interactions {
class NiRefObject
{
public:
    virtual ~NiRefObject();

    volatile long refCount;  // 08

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }
};

struct RefObjectPtrArray
{
    NiRefObject** data;  // 00
};

void BSTArray_DestructItems_Interactions(RefObjectPtrArray* a_array, uint32_t a_start, uint32_t a_count)
{
    NiRefObject** iter = a_array->data + a_start;
    for (uint32_t i = 0; i < a_count; ++i) {
        NiRefObject* object = iter[i];
        if (object) {
            object->DecRefCount();
        }
    }
}
}   // namespace ns_BSTArray_DestructItems_Interactions

// @f4 0x140e95770
namespace ns_BSTArray_InitialReserve_Interactions {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_Interactions(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_Interactions(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 8);
}
}   // namespace ns_BSTArray_InitialReserve_Interactions

// @f4 0x140e957b0
namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_int_ActorCopyGraphVariableChannel {
uint64_t ActorCopyGraphVariableChannel_Actor_int_operator_call(uint64_t, uint64_t, uint32_t, uint64_t, uint64_t);

uint32_t BSTAnimationGraphDataChannel_PollChannelUpdateImpl_int_ActorCopyGraphVariableChannel(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    ActorCopyGraphVariableChannel_Actor_int_operator_call((arg1 + 0x20), arg1 + 0x10, static_cast<uint32_t>(static_cast<uint8_t>(arg2)), value1, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value3 = outputValue1;
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = value3;
    return value3;
}
}   // namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_int_ActorCopyGraphVariableChannel

// @f4 0x140e957f0
namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_float_ActorCopyGraphVariableChannel {
extern "C" void ActorCopyGraphVariableChannel_Actor_float_operator_call(void* self, void* out, uint8_t flag, void* arg, void* stackPtr);

struct BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorCCNormDotUpChannel_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint64_t unk20;
};

extern "C" void BSTAnimationGraphDataChannel_PollChannelUpdateImpl_float_ActorCopyGraphVariableChannel(BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorCCNormDotUpChannel_Struct* self, uint8_t flag)
{
    uint64_t unk20 = self->unk20;
    float result;
    ActorCopyGraphVariableChannel_Actor_float_operator_call(&self->unk20, &self->unk10, flag, (void*)unk20, &result);
    float copy = result;
    self->unk18 = *reinterpret_cast<uint32_t*>(&copy);
}
}   // namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_float_ActorCopyGraphVariableChannel

// @f4 0x140e95880
namespace ns_BSTAnimationGraphDataChannel_ResetImpl_int {
class Actor;

class ActorCopyGraphVariableChannel;

template <class T0, class T1, class T2> class BSTAnimationGraphDataChannel;

// src: RTTI (slot 2 of BSTAnimationGraphDataChannel<Actor, int, ActorCopyGraphVariableChannel>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void BSTAnimationGraphDataChannel_ResetImpl_int(BSTAnimationGraphDataChannel<Actor, int, ActorCopyGraphVariableChannel>* object)
{
}
}   // namespace ns_BSTAnimationGraphDataChannel_ResetImpl_int

// @f4 0x140e95890
namespace ns_BSTAnimationGraphDataChannel_ResetImpl_float_ActorCopyGraphVariableChannel {
class Actor;

class ActorCopyGraphVariableChannel;

template <class T0, class T1, class T2> class BSTAnimationGraphDataChannel;

// src: RTTI (slot 2 of BSTAnimationGraphDataChannel<Actor, float, ActorCopyGraphVariableChannel>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void BSTAnimationGraphDataChannel_ResetImpl_float_ActorCopyGraphVariableChannel(BSTAnimationGraphDataChannel<Actor, float, ActorCopyGraphVariableChannel>* object)
{
}
}   // namespace ns_BSTAnimationGraphDataChannel_ResetImpl_float_ActorCopyGraphVariableChannel

// @f4 0x142aa9840
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Interactions {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Interactions();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Interactions() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Interactions);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Interactions

// @f4 0x142aa9870
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Interactions {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Interactions()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Interactions

// @f4 0x142aa9880
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Interactions {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Interactions();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Interactions()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Interactions);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Interactions

// @f4 0x142aa9890
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Interactions {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Interactions();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Interactions()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Interactions);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Interactions

// @f4 0x142aa98a0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Interactions {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Interactions();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Interactions()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Interactions);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Interactions

// @f4 0x142aa98b0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Interactions {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Interactions();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Interactions()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Interactions);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Interactions

// @f4 0x142aa98c0
namespace ns_init_DEG_15_Interactions {
extern float DEG_1_Interactions;
extern float real_41700000;
extern float DEG_15_Interactions;

void init_DEG_15_Interactions()
{
	DEG_15_Interactions = real_41700000 * DEG_1_Interactions;
}
}   // namespace ns_init_DEG_15_Interactions

// @f4 0x142aa98e0
namespace ns_init_DEG_1_Interactions {
extern float DEG_TO_RAD_Interactions;
extern float DEG_1_Interactions;

void init_DEG_1_Interactions()
{
    DEG_1_Interactions = DEG_TO_RAD_Interactions;
}
}   // namespace ns_init_DEG_1_Interactions

// @f4 0x142aa9900
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_Interactions {
extern unsigned char EmptyIdentifierSC_Interactions[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_Interactions()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_Interactions, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_Interactions

// @f4 0x142aa9910
namespace ns_init_bhkConvert_fBS2HkScaleSC_Interactions {
extern float fHk2BSScaleSC_Interactions;
extern float fBS2HkScaleSC_Interactions;

float init_bhkConvert_fBS2HkScaleSC_Interactions()
{
    fBS2HkScaleSC_Interactions = 1.0f / fHk2BSScaleSC_Interactions;
    return 1.0f / fHk2BSScaleSC_Interactions;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_Interactions

// @f4 0x142aa99a0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_Interactions {
extern float DEG_15_Interactions;
extern float fMaxAngleToConsiderForwardC_Interactions;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_Interactions()
{
    fMaxAngleToConsiderForwardC_Interactions = DEG_15_Interactions;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_Interactions

// @f4 0x142aa99c0
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_Interactions {
extern float DEG_15_Interactions;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_Interactions;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_Interactions()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_Interactions = DEG_15_Interactions;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_Interactions

// @f4 0x142aa99e0
namespace ns_init_Movement_Constants_fSmallAngleS_Interactions {
extern float DEG_1_Interactions;
extern float fSmallAngleS_Interactions;

void init_Movement_Constants_fSmallAngleS_Interactions()
{
    fSmallAngleS_Interactions = DEG_1_Interactions;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_Interactions

// @f4 0x142aa9a00
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_Interactions {
extern float DEG_1_Interactions;
extern float fSmallAngleSpeedS_Interactions;

void init_Movement_Constants_fSmallAngleSpeedS_Interactions()
{
    fSmallAngleSpeedS_Interactions = DEG_1_Interactions;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_Interactions

// @f4 0x142aa9a20
namespace ns_init_registerMountInteraction {
struct BSTScatterTable {
    uint8_t pad[0xd8];
    void* entries;
};

struct LocalBSTFactoryManager {
    uint64_t pad;
    BSTScatterTable table;
};

struct NoOpPreviousValueFunctor {};

extern "C" {
    extern void* registerMountInteraction;

    extern const void* AutoRegisterCreator_vftable_MountInteraction[];
    void atexit_registerMountInteraction();
    int atexit(void (*func)(void));
    LocalBSTFactoryManager& BSTSingletonImplicit_QInstance_RefrInteraction();
    void BSCRC32_GenerateCRC_2(uint32_t& outHash, uint32_t key, uint32_t seed);
    bool BSTScatterTableKernel_SetAt_PassengerInteraction(BSTScatterTable* tbl, void* entries, uint32_t hash, const uint32_t& key, void* const& val, NoOpPreviousValueFunctor& functor);
    void BSTScatterTableBase_Rehash_RefrInteraction(BSTScatterTable* tbl);
}

static inline void InsertEntry(BSTScatterTable* table, const uint32_t& key, void* const& value) {
    uint32_t hash;
    BSCRC32_GenerateCRC_2(hash, key, 0);
    uint32_t hh = hash;
    NoOpPreviousValueFunctor functor;
    if (!BSTScatterTableKernel_SetAt_PassengerInteraction(table, table->entries, hh, key, value, functor)) {
        do {
            BSTScatterTableBase_Rehash_RefrInteraction(table);
        } while (!BSTScatterTableKernel_SetAt_PassengerInteraction(table, table->entries, hh, key, value, functor));
    }
}

// Dynamic initializer registering an AutoRegisterCreator into BSTFactoryManager.
// src: PC_PDB_2019 0x142aa9a20
int InitCreator() {
    {
        uint32_t key = 0;
        void* creator = &registerMountInteraction;
        LocalBSTFactoryManager& mgr = BSTSingletonImplicit_QInstance_RefrInteraction();
        InsertEntry(&mgr.table, key, creator);
        registerMountInteraction = const_cast<void*>(static_cast<const void*>(AutoRegisterCreator_vftable_MountInteraction));
    }
    return atexit(atexit_registerMountInteraction);
}
}   // namespace ns_init_registerMountInteraction

// @f4 0x142aa9ae0
namespace ns_init_bhkConvert_vBS2HkScaleSC_Interactions {
extern float fBS2HkScaleSC_Interactions;
extern float vBS2HkScaleSC_Interactions;
extern float vBS2HkScaleSC_m128_f32_1_Interactions;
extern float vBS2HkScaleSC_m128_f32_2_Interactions;

void init_bhkConvert_vBS2HkScaleSC_Interactions()
{
	vBS2HkScaleSC_Interactions = fBS2HkScaleSC_Interactions;
	vBS2HkScaleSC_m128_f32_1_Interactions = fBS2HkScaleSC_Interactions;
	vBS2HkScaleSC_m128_f32_2_Interactions = fBS2HkScaleSC_Interactions;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_Interactions

// @f4 0x142aa9b10
namespace ns_init_bhkConvert_vHk2BSScaleSC_Interactions {
extern float fHk2BSScaleSC_Interactions;
extern float vHk2BSScaleSC_Interactions;
extern float vHk2BSScaleSC_m128_f32_1_Interactions;
extern float vHk2BSScaleSC_m128_f32_2_Interactions;

void init_bhkConvert_vHk2BSScaleSC_Interactions()
{
	vHk2BSScaleSC_Interactions = fHk2BSScaleSC_Interactions;
	vHk2BSScaleSC_m128_f32_1_Interactions = fHk2BSScaleSC_Interactions;
	vHk2BSScaleSC_m128_f32_2_Interactions = fHk2BSScaleSC_Interactions;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_Interactions

// @f4 0x142be0120
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Interactions {
// An object held by the handle table: the reference count sits just past its vtable pointer.
class BSHandleRefObject
{
public:
    virtual void Unknown00();
    virtual void DeleteThis();

    volatile long refCount;  // 0x08
};

// One slot of the handle table: the object pointer and the handle value.
struct HandleTableEntry
{
    BSHandleRefObject* object;  // 0x00
    uint64_t handleData;        // 0x08
};

extern HandleTableEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// Drops the table's reference to every object, last slot first, deleting those that reach zero.
// src: reasoned name (exit-time release of every reference held by the handle table)
void ReleaseHandleTableObjects()
{
    int slot = 0x1fffff;
    HandleTableEntry* entry = &BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];
    for (; slot >= 0; --slot)
    {
        --entry;
        BSHandleRefObject* object = entry->object;
        if (object)
        {
            if ((_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
                object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Interactions

// @f4 0x142be0180
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Interactions {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Interactions()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Interactions

// @f4 0x142be0190
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Interactions {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Interactions()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Interactions

// @f4 0x142be01a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Interactions {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Interactions()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Interactions

// @f4 0x142be01b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Interactions {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Interactions()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Interactions

// @f4 0x142be0200
namespace ns_atexit_registerMountInteraction {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_RefrInteraction_vftable;
extern void* registerMountInteraction;

void atexit_registerMountInteraction()
{
    registerMountInteraction = &IBSTCreator_RefrInteraction_vftable;
}
}   // namespace ns_atexit_registerMountInteraction
