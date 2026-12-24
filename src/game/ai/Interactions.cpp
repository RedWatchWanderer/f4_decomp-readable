// Functions of game/ai/Interactions in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <new>

// @f4 0x140e93870
namespace ns_lambda_3917b636_operator_call_Interactions {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_operator_call_Interactions(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_3917b636_operator_call_Interactions

// @f4 0x140e938c0
namespace ns_lambda_4b841932_operator_call_Interactions {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_Interactions(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_Interactions

// @f4 0x140e93910
namespace ns_MountInteraction_ctor_void {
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
void RefrInteraction_ctor_void(void*);
void BSTArrayBase_ctor(void*);
void BSTArrayBase_InitialReserve(void*, void*, int, int);
void BSTArrayHeapAllocator_ctor(void*);

void* MountInteraction_ctor_void(Object* apArg1)
{
    StackObj20 tmp;
    RefrInteraction_ctor_void(apArg1);
    apArg1->m0 = MountInteraction_vftable;
    BSTArrayHeapAllocator_ctor(&apArg1->m20);
    Object2* sub = (Object2*)&apArg1->m20;
    BSTArrayBase_ctor(&sub->m10);
    tmp.m0 = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    tmp.m8 = sub;
    BSTArrayBase_InitialReserve(&sub->m10, &tmp, 8 - 6, 8);
    return apArg1;
}
}   // namespace ns_MountInteraction_ctor_void

// @f4 0x140e93990
namespace ns_MountInteraction_ctor_Actor_TESObjectREFR {
// The vtable of MountInteraction.  src: symbol map
extern "C" char MountInteraction_vftable[];

// Constructs the base interaction from its two handles.  src: reasoned name
extern "C" void RefrInteraction_ctor_Actor_TESObjectREFR(void* aSelf, void* aHandle, void* aOther);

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
void* MountInteraction_ctor_Actor_TESObjectREFR(MountInteraction* self, void* aHandle, void* aOther)
{
    RefrInteraction_ctor_Actor_TESObjectREFR(self, aHandle, aOther);
    self->m_pVtable = MountInteraction_vftable;

    ElementArray* array = &self->m_array;
    BSTArrayHeapAllocator_ctor(&array->alloc);
    BSTArrayBase_ctor(&array->base);

    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->alloc);
    BSTArrayBase_InitialReserve(&array->base, &functor, 2, 8);

    return self;
}
}   // namespace ns_MountInteraction_ctor_Actor_TESObjectREFR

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
extern RequestQueue* BSTSingletonSDMBase_pinstanceS_15;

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
                ProcessLists_AddToSyncQueue(BSTSingletonSDMBase_pinstanceS_15, &queued);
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
extern BGSDynamicPersistenceManager *BSTSingletonExplicit_pInstanceS;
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
extern PlayerCamera *BSTSingletonSDMBase_pinstanceS_6;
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
          BGSDynamicPersistenceManager_DemoteReference(BSTSingletonExplicit_pInstanceS, pprev.ptr, pPlayer_2, false);
        BGSDynamicPersistenceManager_PromoteReference(BSTSingletonExplicit_pInstanceS, spmount.ptr, pPlayer_2);
      }
      PlayerCharacter *player = pPlayer_2;
      (player->*player->methods->SetLastRiddenMount)(
          spmount.ptr->GetActorHandle());
    }
    PlayerCamera *camera = BSTSingletonSDMBase_pinstanceS_6;
    if (pPlayer_2->Actor_GetActorHandle().value == camera->hCameraTarget.value)
      BSTSingletonSDMBase_pinstanceS_6->StartMountMode(spmount);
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
namespace ns_lambda_378f78f5_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_378f78f5_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_lambda_378f78f5_operator_call

// @f4 0x140e94b70
namespace ns_lambda_087166ea_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_087166ea_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_lambda_087166ea_operator_call

// @f4 0x140e94ba0
namespace ns_lambda_2b82992e_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* apList, void* apObject, unsigned int auiValue);

bool lambda_2b82992e_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_2b82992e_operator_call

// @f4 0x140e94c20
namespace ns_lambda_1e21093c_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_1e21093c_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_1e21093c_operator_call

// @f4 0x140e94cb0
namespace ns_lambda_687f6c1d_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_687f6c1d_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_687f6c1d_operator_call

// @f4 0x140e94cd0
namespace ns_lambda_687f6c1d_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool lambda_687f6c1d_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, apArg);
	return true;
}
}   // namespace ns_lambda_687f6c1d_helper_func_cdecl

// @f4 0x140e94d20
namespace ns_lambda_01417fc1_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_01417fc1_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_lambda_01417fc1_operator_call

// @f4 0x140e94d70
namespace ns_lambda_01417fc1_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_01417fc1_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_01417fc1_helper_func_cdecl

// @f4 0x140e94e10
namespace ns_lambda_fda10884_operator_call {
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
int lambda_fda10884_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, slot);
    return 1;
}
}   // namespace ns_lambda_fda10884_operator_call

// @f4 0x140e94e50
namespace ns_lambda_aa9c08e9_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int lambda_aa9c08e9_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_lambda_aa9c08e9_operator_call

// @f4 0x140e94e90
namespace ns_lambda_6a542c0e_operator_call {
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

uint32_t lambda_6a542c0e_operator_call(Functor* self, Form** form)
{
    return (*self)(form);
}
}   // namespace ns_lambda_6a542c0e_operator_call

// @f4 0x140e94f40
namespace ns_BSTArray_Add_Interactions {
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
unsigned int BSTArray_Add_Interactions(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_Interactions

// @f4 0x140e94fb0
namespace ns_BSTArray_Add_Interactions_2 {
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
unsigned int BSTArray_Add_Interactions_2(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_Interactions_2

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
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Interactions {
void atexit_BSResource_StreamerTraits_MaxKeyValue_Interactions();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_Interactions()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_Interactions);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Interactions

// @f4 0x142aa9890
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Interactions_2 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_Interactions_2();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_Interactions_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_Interactions_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Interactions_2

// @f4 0x142aa98a0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Interactions_3 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_Interactions_3();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_Interactions_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_Interactions_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Interactions_3

// @f4 0x142aa98b0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Interactions_4 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_Interactions_4();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_Interactions_4()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_Interactions_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Interactions_4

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
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_Interactions()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_Interactions, 0);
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

struct BSTFactoryManager_142aa9a20 {
    uint64_t pad;
    BSTScatterTable table;
};

struct NoOpPreviousValueFunctor {};

extern "C" {
    extern void* registerMountInteraction;

    extern const void* AutoRegisterCreator_vftable_93[];
    void atexit_registerMountInteraction();
    int atexit(void (*func)(void));
    BSTFactoryManager_142aa9a20& BSTSingletonImplicit_QInstance_PassengerInteraction();
    void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t& outHash, uint32_t key, uint32_t seed);
    bool BSTScatterTableKernel_SetAt_PassengerInteraction(BSTScatterTable* tbl, void* entries, uint32_t hash, const uint32_t& key, void* const& val, NoOpPreviousValueFunctor& functor);
    void BSTScatterTableBase_Rehash_PassengerInteraction(BSTScatterTable* tbl);
}

static inline void InsertEntry(BSTScatterTable* table, const uint32_t& key, void* const& value) {
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(hash, key, 0);
    uint32_t hh = hash;
    NoOpPreviousValueFunctor functor;
    if (!BSTScatterTableKernel_SetAt_PassengerInteraction(table, table->entries, hh, key, value, functor)) {
        do {
            BSTScatterTableBase_Rehash_PassengerInteraction(table);
        } while (!BSTScatterTableKernel_SetAt_PassengerInteraction(table, table->entries, hh, key, value, functor));
    }
}

// Dynamic initializer registering an AutoRegisterCreator into BSTFactoryManager.
// src: PC_PDB_2019 0x142aa9a20
int InitCreator() {
    {
        uint32_t key = 0;
        void* creator = &registerMountInteraction;
        BSTFactoryManager_142aa9a20& mgr = BSTSingletonImplicit_QInstance_PassengerInteraction();
        InsertEntry(&mgr.table, key, creator);
        registerMountInteraction = const_cast<void*>(static_cast<const void*>(AutoRegisterCreator_vftable_93));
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
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Interactions {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_Interactions()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Interactions

// @f4 0x142be0190
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Interactions_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_Interactions_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Interactions_2

// @f4 0x142be01a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Interactions_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_Interactions_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Interactions_3

// @f4 0x142be01b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Interactions_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_Interactions_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Interactions_4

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
