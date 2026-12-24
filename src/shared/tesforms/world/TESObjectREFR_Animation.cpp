// Functions of shared/tesforms/world/TESObjectREFR_Animation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <atomic>
#include <new>
#include <emmintrin.h>
#include <stdlib.h>
#include "MemoryManager.h"

// @f4 0x140430510
namespace ns_TESObjectREFR_PopulateGraphProjectsToLoad {
struct Localm128;
struct Object;
struct Type2_e0;

struct Localm128
{
	char pad00[0x108];
	unsigned __int64 u108;
	unsigned int u110;
	char pad114[0xc];
};

struct Object
{
	char pad00[0x10];
	unsigned int u10;
	char pad14[0xcc];
	Type2_e0* pe0;
};

struct Type2_e0
{
	char pad00[0x1a];
	unsigned char u1a;
};

unsigned char TESObjectREFR_GetAnimationGraphPath(Object*, unsigned __int64, void*);
void BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_Add(unsigned __int64, void*);

unsigned char TESObjectREFR_PopulateGraphProjectsToLoad(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Localm128 kLocalm128;
	kLocalm128.u108 = 0;
	kLocalm128.u110 = 0;
	Type2_e0* v0 = apThis->pe0;
	if (v0)
	{
	if (v0->u1a != 0x2b)
	{
	if (!((unsigned char)(apThis->u10 >> 0xe) & 1))
	{
	if (auiArg1)
	{
	unsigned char r0 = TESObjectREFR_GetAnimationGraphPath(apThis, auiArg1, &kLocalm128);
	if ((unsigned char)r0)
	{
	BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_Add(auiArg2, &kLocalm128);
	return 1;
	}
	}
	}
	}
	}
	return 0;
}
}   // namespace ns_TESObjectREFR_PopulateGraphProjectsToLoad

// @f4 0x140430580
namespace ns_TESObjectREFR_SetupAnimationUpdateDataForReference {
struct Arg1;
class Object;

struct Arg1
{
	char pad00[0x1a];
	unsigned char u1a;
};

class Object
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
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual void V140();
	virtual void V141();
	virtual void V142();
	virtual void V143();
	virtual void V144();
	virtual void V145();
	virtual void V146();
	virtual void V147();
	virtual void V148();
	virtual void V149();
	virtual void V150();
	virtual void V151();
	virtual void V152();
	virtual void V153();
	virtual void V154();
	virtual void V155(Arg1*);
};

unsigned char TESObjectREFR_GetHasMandatoryAnimUpdate();

Arg1* TESObjectREFR_SetupAnimationUpdateDataForReference(Object* apThis, Arg1* apArg1)
{
	unsigned char r0 = TESObjectREFR_GetHasMandatoryAnimUpdate();
	apArg1->u1a = (unsigned char)r0;
	apThis->V155(apArg1);
	return apArg1;
}
}   // namespace ns_TESObjectREFR_SetupAnimationUpdateDataForReference

// @f4 0x1404305c0
namespace ns_TESObjectREFR_ProcessEvent_TESObjectREFR_Animation {
// The part of the sub-object's vtable this function uses.  src: reasoned name
struct SubObject;

struct SubObjectVtable
{
    void* m_pUnused[0x10 / 8];
    void (*m_pRelease)(SubObject* aSelf);
};

// The sub-object the call is made on.  src: reasoned name
struct SubObject
{
    SubObjectVtable* m_pVtable;  // +0x00
};

// The holder of the sub-object.  src: reasoned name
struct SubHolder
{
    char pad0[0x18];
    SubObject m_sub;  // +0x18
};

// Releases the sub-object.  src: reasoned name
int TESObjectREFR_ProcessEvent_TESObjectREFR_Animation(SubHolder* self)
{
    self->m_sub.m_pVtable->m_pRelease(&self->m_sub);
    return 0;
}
}   // namespace ns_TESObjectREFR_ProcessEvent_TESObjectREFR_Animation

// @f4 0x1404305e0
namespace ns_TESObjectREFR_ProcessEvent_BSAnimationGraphEvent_BSTEventSource_BSAnimationGraphEvent {
class NiAVObject;
class TESForm;

class BSFixedString;
extern BSFixedString *BSFixedString_ctor_void(BSFixedString *) throw();
extern BSFixedString *BSFixedString_ctor_BSFixedString(BSFixedString *, const BSFixedString &) throw();
extern void BSFixedString_dtor(BSFixedString *) throw();
class BSFixedString {
public:
  const char *data;
  BSFixedString() throw() { BSFixedString_ctor_void(this); }
  BSFixedString(const BSFixedString &o) throw() { BSFixedString_ctor_BSFixedString(this, o); }
  ~BSFixedString() throw() { BSFixedString_dtor(this); }
  unsigned int QLength() const throw();
  bool operator==(const BSFixedString &rhs) const { return data == rhs.data; }
};

template <int A, int B> class BSUntypedPointerHandle {
public:
  unsigned int uiHandle;
};
template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle {
public:
  H handle;
  BSPointerHandle() throw();
};

enum BSEventNotifyControl { BSEventNotifyControl_Continue };
template <class E> class BSTEventSource;
template <class E> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const E &arEvtC, BSTEventSource<E> *apSource) = 0;
};

class TESObjectREFR;
struct BSAnimationGraphEvent {
  const TESObjectREFR *pHolder;
  BSFixedString tag;
  BSFixedString payload;
};
struct BSActiveGraphIfInactiveEvent;

struct BGSAnimSoundEvent {
  unsigned __int64 uiRefHandle;
  BSFixedString tag;
  BSFixedString sound;
  BSFixedString payload;
  BSPointerHandle<TESObjectREFR> hTarget;
  BGSAnimSoundEvent(const BSPointerHandle<TESObjectREFR> &ahRef, const BSFixedString &arTag, const BSFixedString &arPayload)
      : uiRefHandle(ahRef.handle.uiHandle), tag(arTag), payload(arPayload), hTarget(ahRef) {}
};

namespace BGSAnimSoundStateManager {
bool IsAnimSoundTag(const BSFixedString &arTag, unsigned int aPayloadLen) throw();
BSEventNotifyControl ProcessEvent(const BGSAnimSoundEvent &arEvtC) throw();
}

class BSUtilities {
public:
  static NiAVObject *GetObjectByName(NiAVObject *apScene, const BSFixedString &aName, bool bTestScenegraph, bool abDefer) throw();
};

namespace hknpMotionPropertiesId {
enum Preset { STATIC, DYNAMIC };
}
class TaskQueueInterface {
public:
  void QueueHavokMotionChange(NiAVObject *__restrict ap3D, hknpMotionPropertiesId::Preset aeType, bool abForce) throw();
};
extern TaskQueueInterface *TaskQueueInterface_pInstance;

class BGSOpenCloseForm {
public:
  static bool IsOpenCloseEvent(const BSFixedString &arEvent, bool &arbOpen) throw();
  static bool IsOpenCloseForm(TESForm *apForm) throw();
  static void HandleAnimEnd(TESObjectREFR *apAnimRef, bool abOpen) throw();
};

extern BSFixedString FixedStrings_strGraphDeleting, FixedStrings_strObjectActivated, FixedStrings_strHavokDynamicEvent, FixedStrings_strCullBoneEvent;

class TESForm {
public:
  virtual ~TESForm();
  void *pSourceFiles;
  unsigned int flags, formID;
  unsigned short inGameFormFlags;
  unsigned char cFormType;
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  long refs;
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent> {
public:
  char otherBases[0x78];
  class TESObjectCELL *pParentCell;
  struct {
    char anglesAndLocation[32];
    TESForm *pObjectReference;
  } data;

  virtual NiAVObject *Get3D() const throw();
  BSPointerHandle<TESObjectREFR> GetHandle() throw();
  void InitChildActivates(TESObjectREFR *apActionRef) throw();
  bool SetBoneCulled(const BSFixedString &arBoneNameC, bool abCull) throw();
  virtual BSEventNotifyControl ProcessEvent(const BSAnimationGraphEvent &arEvtC, BSTEventSource<BSAnimationGraphEvent> *);

protected:
  void ReleaseAllAnimSounds() throw();
};

// src: PC_PDB_2019 0x1404305e0
BSEventNotifyControl TESObjectREFR::ProcessEvent(const BSAnimationGraphEvent &arEvtC, BSTEventSource<BSAnimationGraphEvent> *) {
  if (BGSAnimSoundStateManager::IsAnimSoundTag(arEvtC.tag, arEvtC.payload.QLength())) {
    BGSAnimSoundStateManager::ProcessEvent(BGSAnimSoundEvent(GetHandle(), arEvtC.tag, arEvtC.payload));
    return BSEventNotifyControl_Continue;
  }
  if (arEvtC.tag == FixedStrings_strGraphDeleting) {
    ReleaseAllAnimSounds();
    return BSEventNotifyControl_Continue;
  }
  if (arEvtC.tag == FixedStrings_strObjectActivated) {
    InitChildActivates(0);
    return BSEventNotifyControl_Continue;
  }
  if (arEvtC.tag == FixedStrings_strHavokDynamicEvent) {
    if (arEvtC.payload.QLength()) {
      BSFixedString nodeToGet(arEvtC.payload);
      NiAVObject *pNode = BSUtilities::GetObjectByName(TESObjectREFR::Get3D(), nodeToGet, true, true);
      if (pNode)
        TaskQueueInterface_pInstance->QueueHavokMotionChange(pNode, hknpMotionPropertiesId::DYNAMIC, true);
      return BSEventNotifyControl_Continue;
    }
  } else if (arEvtC.tag == FixedStrings_strCullBoneEvent && arEvtC.payload.QLength()) {
    SetBoneCulled(arEvtC.payload, true);
    return BSEventNotifyControl_Continue;
  } else {
    bool bopen = false;
    if (BGSOpenCloseForm::IsOpenCloseEvent(arEvtC.tag, bopen) && BGSOpenCloseForm::IsOpenCloseForm(data.pObjectReference))
      BGSOpenCloseForm::HandleAnimEnd(this, bopen);
  }
  return BSEventNotifyControl_Continue;
}
}   // namespace ns_TESObjectREFR_ProcessEvent_BSAnimationGraphEvent_BSTEventSource_BSAnimationGraphEvent

// @f4 0x1404307e0
namespace ns_TESObjectREFR_GetBehaviorRootNameOverrides {
class TESObjectREFR;

bool TESObjectREFR_GetBehaviorRootNameOverrides(const TESObjectREFR*)
{
    return false;
}
}   // namespace ns_TESObjectREFR_GetBehaviorRootNameOverrides

// @f4 0x1404307f0
namespace ns_TESObjectREFR_GetBehaviorRootNameReplacement {
class TESObjectREFR;

bool TESObjectREFR_GetBehaviorRootNameReplacement(const TESObjectREFR*)
{
    return false;
}
}   // namespace ns_TESObjectREFR_GetBehaviorRootNameReplacement

// @f4 0x140430ad0
namespace ns_TESObjectREFR_OnHeadInitialized {
// Does nothing (an empty override or callback).
void TESObjectREFR_OnHeadInitialized()
{
}
}   // namespace ns_TESObjectREFR_OnHeadInitialized

// @f4 0x140430ae0
namespace ns_TESObjectREFR_InitAnimation {
extern "C" {
extern __declspec(thread) int etMemContextS_2;
}

extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

struct NiNode;

struct NiAVObjectVtable {
    void* slot00[4];
    NiNode* (*getNode)(void* object);
};

struct NiAVObject {
    NiAVObjectVtable* vtable;
};

struct NiNode {
    NiAVObjectVtable* vtable;
};

struct IAnimationGraphManagerHolder {
    void* reserved;
};

struct TESObjectREFR;

struct TESObjectREFRVtable {
    void* slot00[143];
    bool (*populateGraphProjectsToLoad)(TESObjectREFR* object, NiNode* node, void* updateData);
    void* slot80[18];
    void** (*getBiped)(TESObjectREFR* object);
};

struct TESObjectREFR {
    TESObjectREFRVtable* vtable;
    unsigned char gap08[8];
    uint32_t iFormFlags;
    unsigned char gap14[6];
    uint8_t cFormType;
    unsigned char gap1b[0x2d];
    IAnimationGraphManagerHolder graphManagerHolder;

protected:
    void InitAnimation(); // src: PC_PDB_2019 0x140430ae0
};

struct NiUpdateData {
    float fTime;
    uint32_t gap04;
    void* pCamera;
    uint32_t flags;
    uint32_t renderObjects;
    BSTArrayBase fadeNodeDepth;
};

struct AllocFunctor {
    void* vftable;
    void* allocator;
};

struct AllocationContext {
    uint32_t previous;
};

NiAVObject* TESObjectREFR_Get3D_void(TESObjectREFR* object);
bool TESObjectREFR_GetEditorDead(TESObjectREFR* object);
bool IAnimationGraphManagerHolder_HasAnimationGraphManager(IAnimationGraphManagerHolder* holder);
void BSTArrayBase_ctor(BSTArrayBase* array);
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, void* functor, uint32_t count, uint32_t itemSize);
bool IAnimationGraphManagerHolder_CreateAnimationGraphManager_BSScrapArray_BSStaticStringT_260(IAnimationGraphManagerHolder* holder, void* updateData);
void BSScrapArrayAllocator_Deallocate(void* allocatorContext);
void BSTArrayBase_dtor(BSTArrayBase* array);
void IAnimationGraphManagerHolder_SetAnimationGraphTargets_bool(IAnimationGraphManagerHolder* holder, bool enable);
bool TESObjectREFR_InitKFAnimation(TESObjectREFR* object, NiNode* node);
void NiAVObject_Update(NiNode* node, NiUpdateData* updateData);
void TESForm_ForceChange(TESObjectREFR* object, uint32_t changeFlags);
bool TESObjectREFR_IsEditorMarker(TESObjectREFR* object);
void TESObjectREFR_ReplaceModel(TESObjectREFR* object);

void TESObjectREFR::InitAnimation()
{
    AllocationContext context;
    uint32_t flags = iFormFlags;
    TESObjectREFR* self = this;
    if (((unsigned char)(flags >> 5) & 1) != 0)
        return;

    NiAVObject* object3D = TESObjectREFR_Get3D_void(self);
    if (object3D != nullptr)
    {
        NiNode* node = object3D->vtable->getNode(object3D);
        if (node != nullptr && !TESObjectREFR_GetEditorDead(self))
        {
            bool hasGraph = IAnimationGraphManagerHolder_HasAnimationGraphManager(&self->graphManagerHolder);
            NiUpdateData updateData;
            if (!hasGraph)
            {
                context.previous = etMemContextS_2;
                etMemContextS_2 = 115;

                *(uint64_t*)&updateData = 0;
                *((uint64_t*)&updateData + 1) = 0;
                *(uint32_t*)((unsigned char*)&updateData + 0x10) = 0;
                BSTArrayBase_ctor(&updateData.fadeNodeDepth);

                AllocFunctor functor;
                functor.vftable = (void*)BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
                functor.allocator = &updateData;
                BSTArrayBase_InitialReserve(&updateData.fadeNodeDepth, &functor, 2, 0x118);

                if (self->vtable->populateGraphProjectsToLoad(self, node, &updateData))
                    hasGraph = IAnimationGraphManagerHolder_CreateAnimationGraphManager_BSScrapArray_BSStaticStringT_260(&self->graphManagerHolder, &updateData);

                if (updateData.pCamera != nullptr)
                {
                    size_t count = updateData.fadeNodeDepth.size;
                    if ((uint32_t)count != 0)
                    {
                        uint64_t* targetFlags = (uint64_t*)((unsigned char*)updateData.pCamera + 0x108);
                        do
                        {
                            if (*targetFlags != 0)
                                *targetFlags = 0;
                            targetFlags += 35;
                            --count;
                        } while (count != 0);
                    }
                    BSScrapArrayAllocator_Deallocate(&updateData);
                    updateData.fadeNodeDepth.size = 0;
                }
                BSTArrayBase_dtor(&updateData.fadeNodeDepth);
                etMemContextS_2 = context.previous;
            }

            if (hasGraph)
                IAnimationGraphManagerHolder_SetAnimationGraphTargets_bool(&self->graphManagerHolder, true);

            if (!hasGraph)
            {
                if (TESObjectREFR_InitKFAnimation(self, node))
                    goto forceChange;
            }
            else
            {
                TESObjectREFR* actor = (self->cFormType == 0x41) ? self : nullptr;
                if (actor == nullptr)
                {
                    updateData.pCamera = nullptr;
                    updateData.flags = 0x200;
                    updateData.renderObjects = 0;
                    updateData.fadeNodeDepth.size = 0;
                    updateData.fTime = 0.0f;
                    NiAVObject_Update(node, &updateData);
                }
            }

            if (hasGraph)
            {
        forceChange:
                TESForm_ForceChange(self, 0x10000000);
            }
        }
    }

    void** biped = self->vtable->getBiped(self);
    if (*biped != nullptr && !TESObjectREFR_IsEditorMarker(self))
        TESObjectREFR_ReplaceModel(self);
}
}   // namespace ns_TESObjectREFR_InitAnimation

// @f4 0x140430ee0
namespace ns_TESObjectREFR_InitKFAnimation {
extern "C" void TESObjectREFR_SetLightState(void* self, void* a, uint32_t b);

struct Cls {
    uint8_t unk00[0xe0];
    uint8_t* p0e0;
};

extern "C" void TESObjectREFR_InitKFAnimation(Cls* self, void* a)
{
    uint8_t* p = self->p0e0;
    if (p[0x1a] == 0x2b) {
        uint8_t v = p[0x2cf];
        if (static_cast<uint8_t>(v - 0xa) <= 1) {
            TESObjectREFR_SetLightState(self, a, 0);
        }
    }
    void** vt = *reinterpret_cast<void***>(self);
    void (*fn)(void*, void*) = reinterpret_cast<void (*)(void*, void*)>(vt[0x4c8 / 8]);
    fn(self, a);
}
}   // namespace ns_TESObjectREFR_InitKFAnimation

// @f4 0x140430f40
namespace ns_TESObjectREFR_UpdateWeaponAnimations {
// Iterator state handed to the per-element worker.
struct Iter { void* value; };

// Element of the fixed array at +0x10 (stride 0x58); opaque here.
struct Element { char data[0x58]; };

// Owner of the array of 0x2c elements starting at offset 0x10.
struct Container { char pad[0x10]; Element arr[0x2c]; };

// Stores the iterator's initial value and returns the iterator.
Iter* UpdateAnimationBIPObjectVisitor_ctor(Iter* it, void* value);

// Runs the worker over one element; returns whether iteration should continue.
bool UpdateAnimationBIPObjectVisitor_operator_call(Iter* it, int* index, Element* element);

bool TESObjectREFR_UpdateWeaponAnimations(void* unused, Container** pp, void* arg3)
{
    if (*pp != 0)
    {
        Iter it;
        UpdateAnimationBIPObjectVisitor_ctor(&it, arg3);

        Container* c = *pp;
        bool alive = true;
        unsigned int i = 0;
        while (alive)
        {
            int index = (int)i;
            alive = UpdateAnimationBIPObjectVisitor_operator_call(&it, &index, &c->arr[i]);
            ++i;
            if (i < 0x2c)
                continue;
            break;
        }
    }
    return true;
}
}   // namespace ns_TESObjectREFR_UpdateWeaponAnimations

// @f4 0x140430fb0
namespace ns_TESObjectREFR_ReleaseAllAnimSounds {
struct String
{
    const char* data;
};

struct Context
{
    uint64_t unk00;
};

struct Node
{
    uint32_t code;
};

struct Out
{
    uint64_t unk00;
};

struct Payload
{
    uint64_t code64;
    String source;
    String derived;
    String label;
    uint32_t code32;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern String BSFixedString_QEmptyString_empty;
extern const char string_2[];
extern uint8_t atexit_BSFixedString_QEmptyString_empty;

void BSFixedString_ctor_char(String* str, const char* text);
void BSFixedString_ctor_BSFixedString(String* dst, const String* src);
void BSFixedString_dtor(String* str);
void atexit_atonexit(void* target);
Node* TESObjectREFR_GetHandle(Context* context, Out* out);
String* BGSAnimSoundStateManager_QReleaseAllTag();
void BSFixedString_ctor_void(String* out);
void BGSAnimSoundStateManager_ProcessEvent(Payload* payload);

void TESObjectREFR_ReleaseAllAnimSounds(Context* context)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, string_2);
        atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty);
    }

    Out out;
    Node* node = TESObjectREFR_GetHandle(context, &out);
    String* source = BGSAnimSoundStateManager_QReleaseAllTag();

    Payload payload;
    payload.code64 = node->code;
    BSFixedString_ctor_BSFixedString(&payload.source, source);
    BSFixedString_ctor_void(&payload.derived);
    BSFixedString_ctor_BSFixedString(&payload.label, &BSFixedString_QEmptyString_empty);
    payload.code32 = node->code;
    BGSAnimSoundStateManager_ProcessEvent(&payload);
    BSFixedString_dtor(&payload.label);
    BSFixedString_dtor(&payload.derived);
    BSFixedString_dtor(&payload.source);
}
}   // namespace ns_TESObjectREFR_ReleaseAllAnimSounds

// @f4 0x140431070
namespace ns_TESObjectREFR_PopulateGraphNodesToTarget {
// Vtable of BSTArrayAllocatorFunctor<BSScrapArrayAllocator>.  // src: PDB 1.10.155
extern const unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

struct NiAVObject;      // src: PDB 1.10.155
struct ScrapHeap;       // src: PDB 1.10.155
struct TESObjectREFR;   // src: PDB 1.10.155

// BSScrapArrayAllocator  // src: PDB 1.10.155
struct BSScrapArrayAllocator
{
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ScrapAllocatorFunctor
{
    const void* vftable;
    BSScrapArrayAllocator* pAllocator;
};

// BSTArray<NiAVObject *,BSScrapArrayAllocator>  // src: PDB 1.10.155
struct NodeArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// TESObjectREFR::Get3D  // src: PDB 1.10.155
NiAVObject* TESObjectREFR_Get3D_void(TESObjectREFR* apReference);

// BSTArrayBase::AddUninitialized  // src: PDB 1.10.155
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* apBase, ScrapAllocatorFunctor* arFunctor,
                       uint32_t auiCapacity, uint32_t auiItemSize);

// TESObjectREFR::PopulateGraphNodesToTarget  // src: PDB 1.10.155
bool TESObjectREFR_PopulateGraphNodesToTarget(char* thisSubobject, NodeArray* arNodesToAnimate)
{
    NiAVObject* p3D = TESObjectREFR_Get3D_void((TESObjectREFR*)(thisSubobject - 0x48));
    if (p3D != nullptr)
    {
        ScrapAllocatorFunctor functor;
        functor.vftable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.pAllocator = &arNodesToAnimate->allocator;
        uint32_t index = BSTArrayBase_AddUninitialized(&arNodesToAnimate->base, &functor,
                                       arNodesToAnimate->allocator.uiAllocSize, 8u);
        if (index != 0xFFFFFFFFu)
        {
            NiAVObject** dest = (NiAVObject**)arNodesToAnimate->allocator.pBuffer + index;
            if (dest != nullptr)
                *dest = p3D;
        }
        return true;
    }
    return false;
}
}   // namespace ns_TESObjectREFR_PopulateGraphNodesToTarget

// @f4 0x1404310f0
namespace ns_TESObjectREFR_ConstructAnimationGraph {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();

struct RefObj
{
    virtual ~RefObj() throw();
    long refCount;      // 0x8
};

RefObj* BShkbAnimationGraph_ctor(void* memory, void* source, int arg) throw();

bool TESObjectREFR_ConstructAnimationGraph(char* self, RefObj** out)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x3d0, 0x10, true);
    RefObj* obj = memory ? BShkbAnimationGraph_ctor(memory, self - 0x48, 0) : 0;
    RefObj* old = *out;
    if (obj != old)
    {
        if (obj)
            _InterlockedIncrement(&obj->refCount);
        *out = obj;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return *out != 0;
}
}   // namespace ns_TESObjectREFR_ConstructAnimationGraph

// @f4 0x1404311a0
namespace ns_TESObjectREFR_PostChangeAnimationManager {
extern uint64_t BSTSingletonSDMBase_pinstanceS_72;
extern uint64_t BSTSingletonSDMBase_pinstanceS_73;
void BGSFootIkRaycastInterfaceDB_ReleaseFootIKData(uint64_t, uint64_t);
uint64_t TESObjectREFR_GetHandle(uint64_t, uint64_t);
void BGSSynchronizedAnimationManager_RemoveScenesContainingReference(uint64_t, uint64_t);
void BSAnimationGraphManager_ForEachAnimationGraph_lambda_89ccc007(uint64_t, uint64_t);
void BGSFootIkRaycastInterfaceDB_RegisterFootIKData(uint64_t, uint64_t);

void TESObjectREFR_PostChangeAnimationManager(int64_t argument1,int64_t *argument2,int64_t *argument3)

{

  uint64_t value1;

  uint64_t value2;

  int64_t lStackX_10;

  if (*argument2 == 0) {

    BGSFootIkRaycastInterfaceDB_ReleaseFootIKData((uint64_t)(BSTSingletonSDMBase_pinstanceS_72),(uint64_t)(argument3));

    value1 = BSTSingletonSDMBase_pinstanceS_73;

    value2 = TESObjectREFR_GetHandle((uint64_t)(argument1 + -0x48),(uint64_t)(&lStackX_10));

    BGSSynchronizedAnimationManager_RemoveScenesContainingReference((uint64_t)(value1),(uint64_t)(value2));

    if (*argument3 != 0) {

      lStackX_10 = argument1 + -0x48;

      BSAnimationGraphManager_ForEachAnimationGraph_lambda_89ccc007((uint64_t)(*argument3),(uint64_t)(&lStackX_10));

      return;

    }

  }

  else {

    BGSFootIkRaycastInterfaceDB_RegisterFootIKData((uint64_t)(BSTSingletonSDMBase_pinstanceS_72),(uint64_t)(argument1 + -0x48));

  }

  return;

}
}   // namespace ns_TESObjectREFR_PostChangeAnimationManager

// @f4 0x140431300
namespace ns_TESObjectREFR_ModifyInitialAnimationStateImpl {
// Global state whose flag word at 0x360 carries a "suspended" bit (bit 1).
struct GameState
{
    uint8_t pad000[0x360];
    uint32_t flags;  // 0x360

    bool Suspended() const { return (flags >> 1) & 1; }
};

extern GameState* pSaveLoadGame_2;

// The reference's leading bases (0x48 bytes).
class ReferenceBase
{
public:
    virtual ~ReferenceBase();

    uint8_t pad08[0x40];
};

// Secondary base receiving update notifications.
class UpdateListener
{
public:
    virtual ~UpdateListener();
    virtual void Unk01();
    virtual void Unk02();
    virtual void ModifyInitialAnimationStateImpl();
};

class TESObjectREFR;

bool TESForm_IsCreated(TESObjectREFR* ref);
bool Workshop_IsWorkshopItem(TESObjectREFR* ref);
bool PowerUtils_ItemCanBePowered(TESObjectREFR* ref);
bool PowerUtils_ItemGeneratesPower(TESObjectREFR* ref);
bool Workshop_IsOnPowerGrid(TESObjectREFR* ref);
bool Workshop_IsPowered(TESObjectREFR* ref);
void PowerUtils_SetInitialState_TESObjectREFR_bool(TESObjectREFR* ref, bool value);
void PowerUtils_SetInitialState_TESObjectREFR(TESObjectREFR* ref);

// Reference to a placed object.  src: RTTI
class TESObjectREFR : public ReferenceBase, public UpdateListener
{
public:
    virtual void ModifyInitialAnimationStateImpl();
};

// Update notification: refreshes the reference's state unless the game is suspended or the reference is gone.
void TESObjectREFR::ModifyInitialAnimationStateImpl()
{
    if (pSaveLoadGame_2->Suspended())
        return;
    if (TESForm_IsCreated(this) || !Workshop_IsWorkshopItem(this))
        return;
    if (PowerUtils_ItemCanBePowered(this) || PowerUtils_ItemGeneratesPower(this))
    {
        if (!PowerUtils_ItemGeneratesPower(this) && Workshop_IsOnPowerGrid(this))
        {
            bool value = Workshop_IsPowered(this);
            if (value)
                PowerUtils_SetInitialState_TESObjectREFR_bool(this, value);
        }
        else
        {
            PowerUtils_SetInitialState_TESObjectREFR(this);
        }
    }
}
}   // namespace ns_TESObjectREFR_ModifyInitialAnimationStateImpl

// @f4 0x1404313b0
namespace ns_TESObjectREFR_SetAnimationGraphManagerImpl {
struct AnimationGraphManager;
struct ExtraAnimGraphManager;
struct ExtraData;

struct GraphManagerPointer
{
    AnimationGraphManager* manager;
};

struct WriteLock
{
    uint32_t owner;
    uint32_t depth;
};

struct ExtraDataList
{
    uint64_t listState;
    struct Records
    {
        ExtraData* head;
        ExtraData** tailLink;
        uint8_t* typePresence;
    } records;
    WriteLock lock;
};

struct AnimationGraphHolder
{
    void* vtable;
    uintptr_t referenceData08;
    uintptr_t referenceData10;
    uintptr_t referenceData18;
    uintptr_t referenceData20;
    uintptr_t referenceData28;
    uintptr_t referenceData30;
    uintptr_t referenceData38;
    uintptr_t referenceData40;
    uintptr_t referenceData48;
    uintptr_t referenceData50;
    uintptr_t referenceData58;
    uintptr_t referenceData60;
    uintptr_t referenceData68;
    uintptr_t referenceData70;
    uintptr_t referenceData78;
    uintptr_t referenceData80;
    uintptr_t referenceData88;
    uintptr_t referenceData90;
    uintptr_t referenceData98;
    uintptr_t referenceDataA0;
    uintptr_t referenceDataA8;
    uintptr_t referenceDataB0;
    ExtraDataList* extraData;
};

void BSReadWriteLock_LockForWrite(WriteLock* lock);
void BSReadWriteLock_UnlockWrite(WriteLock* lock);
bool BaseExtraList_RemoveExtra_u_char(ExtraDataList::Records* records, uint8_t type);
ExtraAnimGraphManager* ExtraDataList_SetAnimationGraphManager(ExtraDataList* extras, const GraphManagerPointer& manager);

struct ExtraDataWriteAccess
{
    WriteLock* lock;

    void Enter(WriteLock& target)
    {
        lock = &target;
        BSReadWriteLock_LockForWrite(lock);
    }

    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockWrite(lock);
    }
};

bool TESObjectREFR_SetAnimationGraphManagerImpl(AnimationGraphHolder* holder, const GraphManagerPointer& manager)
{
    if (!manager.manager)
    {
        ExtraDataList* extras = holder->extraData;
        ExtraDataWriteAccess access;
        access.Enter(extras->lock);
        BaseExtraList_RemoveExtra_u_char(&extras->records, 0x10);
        access.Leave();
        return true;
    }

    return ExtraDataList_SetAnimationGraphManager(holder->extraData, manager) != 0;
}
}   // namespace ns_TESObjectREFR_SetAnimationGraphManagerImpl

// @f4 0x140431420
namespace ns_TESObjectREFR_GetAnimationGraphManagerImpl {
void ExtraDataList_GetAnimationGraphManager(void *object);

bool TESObjectREFR_GetAnimationGraphManagerImpl(void *object, void *const *value) {
  void *nested = *reinterpret_cast<void **>(static_cast<char *>(object) + 0xb8);
  ExtraDataList_GetAnimationGraphManager(nested);
  return *value != nullptr;
}
}   // namespace ns_TESObjectREFR_GetAnimationGraphManagerImpl

// @f4 0x140431450
namespace ns_TESObjectREFR_SetupAnimEventSinks {
struct Graph
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x57];
    unsigned char m68; // +0x68
};

struct SmartPtr
{
    Graph* m0; // +0x0
};

struct Object
{
    bool TESObjectREFR_SetupAnimEventSinks(SmartPtr* apArg2);
};

void BSTEventSource_BSActiveGraphIfInactiveEvent_RegisterSink(void*, void*);
void BSTEventSource_BSAnimationGraphEvent_RegisterSink(void*, void*);

__forceinline static bool Setup(Object* self, SmartPtr* apArg2)
{
    Graph* graph = apArg2->m0;
    if (graph)
    {
        void* sink1 = (uint8_t*)self - 0x48;
        void* sink2 = 0;
        BSTEventSource_BSActiveGraphIfInactiveEvent_RegisterSink(&graph->m10, sink1 ? (uint8_t*)self - 0x18 : sink2);
        BSTEventSource_BSAnimationGraphEvent_RegisterSink(&apArg2->m0->m68, sink1 ? (uint8_t*)self - 0x10 : sink2);
        return true;
    }
    return false;
}

bool Object::TESObjectREFR_SetupAnimEventSinks(SmartPtr* apArg2)
{
    return Setup(this, apArg2);
}
}   // namespace ns_TESObjectREFR_SetupAnimEventSinks

// @f4 0x1404314e0
namespace ns_TESObjectREFR_DoFailedToLoadGraph {
// Does nothing (an empty override or callback).
void TESObjectREFR_DoFailedToLoadGraph()
{
}
}   // namespace ns_TESObjectREFR_DoFailedToLoadGraph

// @f4 0x1404314f0
namespace ns_TESObjectREFR_ModifyAnimationUpdateData {
// Does nothing (an empty override or callback).
void TESObjectREFR_ModifyAnimationUpdateData()
{
}
}   // namespace ns_TESObjectREFR_ModifyAnimationUpdateData

// @f4 0x140431500
namespace ns_TESObjectREFR_ShouldSaveAnimationOnUnloading {
// ShouldSaveAnimationOnUnloading: TESObjectREFR, virtual function slot 156. Queries three state flags and
// reports true when the first is set without the second, or when the third is set.

class TESObjectREFR
{
public:
    virtual void Unk_00();

    bool ShouldSaveAnimationOnUnloading();
    void GetAnimationSaveDetails_TESObjectREFR_bool_bool_bool(bool* a_first, bool* a_second, bool* a_third);
};

bool TESObjectREFR::ShouldSaveAnimationOnUnloading()
{
    bool first = false;
    bool second = false;
    bool third = false;
    GetAnimationSaveDetails_TESObjectREFR_bool_bool_bool(&first, &second, &third);
    return (first && !second) || third;
}
}   // namespace ns_TESObjectREFR_ShouldSaveAnimationOnUnloading

// @f4 0x140431550
namespace ns_TESObjectREFR_ShouldSaveAnimationOnSaving {
void GetAnimationSaveDetails_TESObjectREFR_bool_bool_bool(uint64_t, uint64_t, uint64_t, uint64_t);

uint8_t TESObjectREFR_ShouldSaveAnimationOnSaving(int64_t argument1)

{

  char acStackX_10 [8];

  char acStackX_18 [8];

  char acStackX_20 [8];

  acStackX_10[0] = '\0';

  acStackX_18[0] = '\0';

  acStackX_20[0] = '\0';

  GetAnimationSaveDetails_TESObjectREFR_bool_bool_bool((uint64_t)(argument1),(uint64_t)(acStackX_10),(uint64_t)(acStackX_18),(uint64_t)(acStackX_20));

  if (((acStackX_10[0] == '\0') ||

      ((acStackX_18[0] != '\0' &&

       ((*(int64_t *)(argument1 + 0xb8) == 0 ||

        (*(char *)(*(int64_t *)(argument1 + 0xb8) + 0x44) != '\b')))))) && (acStackX_20[0] == '\0'))

  {

    return static_cast<uint8_t>(0);

  }

  return static_cast<uint8_t>(1);

}
}   // namespace ns_TESObjectREFR_ShouldSaveAnimationOnSaving

// @f4 0x1404315c0
namespace ns_TESObjectREFR_ShouldPerformRevert {
class TESObjectREFR;

bool TESObjectREFR_ShouldPerformRevert(const TESObjectREFR*)
{
    return true;
}
}   // namespace ns_TESObjectREFR_ShouldPerformRevert

// @f4 0x1404315d0
namespace ns_TESObjectREFR_GetAnimationGraphPath {
// Checks whether a reference's base object is one of a few kinds, looks up a string for it and, when the lookup
// succeeds, hands the string to a second call; returns whether the lookup succeeded.

class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* data;
};

struct BaseObject
{
    char    unknown_00[0x1a];
    uint8_t type;                   // 0x1a
};

struct Reference
{
    char        unknown_00[0xe0];
    BaseObject* base;               // 0xe0
};

void BSFixedString_ctor_void(BSFixedString* str) throw();
void* TESObjectREFR_GetModel(Reference* ref) throw();
bool AnimationSystemUtils_RetrieveBehaviorGraphDataFrom3D(void* a, void* b, BSFixedString* str) throw();
const char* BSFixedString_QString(BSFixedString* str) throw();
void BSStringT_char_260_FixedLengthMemoryManagementPol_Set(void* dest, const char* text, uint32_t flags) throw();

bool TESObjectREFR_GetAnimationGraphPath(Reference* self, void* a, void* b)
{
    bool matches;
    BaseObject* base = self->base;
    uint32_t t;
    if (base && (t = base->type, t == 27 || t == 31 || t == 32 || t == 38 || t == 51 || t == 52))
        matches = true;
    else
        matches = false;
    void* storage[1];
    BSFixedString* str = (BSFixedString*)storage;
    BSFixedString_ctor_void(str);
    bool result = false;
    void* target = matches ? TESObjectREFR_GetModel(self) : 0;
    if (AnimationSystemUtils_RetrieveBehaviorGraphDataFrom3D(a, target, str))
    {
        result = true;
        BSStringT_char_260_FixedLengthMemoryManagementPol_Set(b, BSFixedString_QString(str), 0);
    }
    str->~BSFixedString();
    return result;
}
}   // namespace ns_TESObjectREFR_GetAnimationGraphPath

// @f4 0x140431710
namespace ns_TESObjectREFR_UpdateAnimation_float {
class TESObjectREFR;
class TESObjectCELL {
public:
    static void QueueAnimatedRefOperation(TESObjectREFR* reference, bool add);
};

class NiNode;
class NiSwitchNode;
class BSFadeNode;
struct NiRTTI;

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* AsNode();
    virtual const NiNode* AsNode() const;
    virtual NiSwitchNode* AsSwitchNode();
    virtual BSFadeNode* AsFadeNode();
};

class NiAVObject : public NiObject {
public:
    bool IsFadeNode() const { return (flags >> 14) & 1; }
    BSFadeNode* GetFadeNode() { return IsFadeNode() ? AsFadeNode() : nullptr; }
    void RequestTransformUpdate() { flags |= kForceUpdate; }

private:
    enum : uint64_t { kForceUpdate = 0x2000000 };
    uint8_t precedingFlags[0xf8];
    uint64_t flags;
};

class NiNode : public NiAVObject {};
class BSFadeNode : public NiNode {};

struct BSExtraData {
    virtual ~BSExtraData();
    BSExtraData* next;
    uint8_t type;
};

class BSAnimationGraphManager;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
    T* ptr;
};

class ExtraAnimGraphManager : public BSExtraData {
public:
    enum { kType = 0x10 };

    BSTSmartPointer<BSAnimationGraphManager> manager;
    float timeUntilInactiveCheck;
    bool removeFromAnimatedRefs;
};

class ExtraDataList {
public:
    BSExtraData* GetByType(unsigned char type);
};

class LoadedRefData {
public:
    bool IsInAnimatedRefs() const { return flags.inAnimatedRefs; }
    bool IsQueuedForRemoval() const { return flags.queuedForRemoval; }
    void MarkQueuedForRemoval() { flags.queuedForRemoval = 1; }

private:
    struct Flags {
        uint16_t precedingFlags : 9;
        uint16_t queuedForRemoval : 1;
        uint16_t inAnimatedRefs : 1;
    };
    uint8_t precedingFlags[0x20];
    Flags flags;
};

class TESForm {
public:
    virtual ~TESForm();
    bool IsDeleted() const { return (formFlags >> 5) & 1; }
    bool IsDisabled() const { return (formFlags >> 11) & 1; }

private:
    uint8_t sourceFiles[8];
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class TESObjectREFR : public TESForm {
public:
    virtual void UpdateAnimation(float deltaTime);
    virtual NiAVObject* Get3D() const;
    void UpdateAnimation_Controllers(float deltaTime);
    void UpdateAnimation_GraphManager(float deltaTime);
    void UpdateChildMarkerPositions();

private:
    bool IsAnimationGraphInactive();

    struct ReferenceDispatch {
        const void* precedingEntries[140];
        NiAVObject* (*get3D)(const TESObjectREFR*);
    };

    NiAVObject* GetCurrent3D() const {
        return (*reinterpret_cast<const ReferenceDispatch* const*>(this))->get3D(this);
    }

    uint8_t precedingLoadedData[0xd0];
    LoadedRefData* loadedData;
    void* inventoryList;
    ExtraDataList* extraList;
};

// src: PC_PDB_2019 0x140431710
void TESObjectREFR::UpdateAnimation(float deltaTime) {
    if (IsDeleted() || IsDisabled()) {
        return;
    }
    if (TESObjectREFR::Get3D()) {
        UpdateAnimation_Controllers(deltaTime);
    }
    UpdateAnimation_GraphManager(deltaTime);
    UpdateChildMarkerPositions();

    const bool animated = loadedData ? loadedData->IsInAnimatedRefs() : false;
    if (animated && !loadedData->IsQueuedForRemoval()) {
        ExtraAnimGraphManager* extra = static_cast<ExtraAnimGraphManager*>(extraList->GetByType(ExtraAnimGraphManager::kType));
        if (extra) {
            if (extra->removeFromAnimatedRefs) {
                TESObjectCELL::QueueAnimatedRefOperation(this, false);
                if (loadedData) {
                    loadedData->MarkQueuedForRemoval();
                }
                extra->removeFromAnimatedRefs = false;
            } else {
                extra->timeUntilInactiveCheck -= deltaTime;
                if (!(extra->timeUntilInactiveCheck >= 0.0f)) {
                    if (IsAnimationGraphInactive()) {
                        extra->removeFromAnimatedRefs = true;
                        extra->timeUntilInactiveCheck = 0.0f;
                        NiAVObject* object = GetCurrent3D();
                        if (object) {
                            if (BSFadeNode* fadeNode = object->GetFadeNode()) {
                                fadeNode->RequestTransformUpdate();
                            }
                        }
                    } else {
                        extra->timeUntilInactiveCheck = 2.0f;
                    }
                }
            }
        }
    }
}
}   // namespace ns_TESObjectREFR_UpdateAnimation_float

// @f4 0x140431890
namespace ns_TESObjectREFR_UpdateAnimation_void {
struct Actor;
struct ActorValueOwner;
extern ActorValueOwner* BSTSingletonSDMBase_pinstanceS_57;
extern float appTimer_fDelta;
float VATS_GetUpdateMult(ActorValueOwner* owner, Actor* actor);

struct ActorDispatch {
    typedef void (*ApplyScaledValue)(Actor*, float);

    ApplyScaledValue ScaledValueHandler() const
    {
        return reinterpret_cast<const ApplyScaledValue*>(this)[159];
    }
};

struct Actor {
    const ActorDispatch* dispatch;
    void TESObjectREFR_UpdateAnimation();
};

void Actor::TESObjectREFR_UpdateAnimation()
{
    float scale = appTimer_fDelta;
    float value = VATS_GetUpdateMult(BSTSingletonSDMBase_pinstanceS_57, this);
    return dispatch->ScaledValueHandler()(this, value * scale);
}
}   // namespace ns_TESObjectREFR_UpdateAnimation_void

// @f4 0x140431b60
namespace ns_BGSBehaviorRootData_ctor_void {
// Initialises a fixed string to the empty string.  src: traced callee
extern "C" void BSFixedString_ctor_void(void* pString);
// Initialises a smart pointer to null.  src: traced callee
extern "C" void SubgraphIdentifier_ctor_void(void* pPointer);

// The object with two fixed strings, a pointer and a flag.  src: reasoned name
struct Object {
    uint8_t m_kField00[0x08];   // +0x00
    uint8_t m_kField08[0x08];   // +0x08
    uint8_t m_kField10[0x08];   // +0x10
    uint8_t m_ucField18;        // +0x18
};

// Constructs the object's members.  src: reasoned name
Object* BGSBehaviorRootData_ctor_void(Object* self)
{
    BSFixedString_ctor_void(self->m_kField00);
    BSFixedString_ctor_void(self->m_kField08);
    SubgraphIdentifier_ctor_void(self->m_kField10);

    self->m_ucField18 = 0;

    return self;
}
}   // namespace ns_BGSBehaviorRootData_ctor_void

// @f4 0x140431ba0
namespace ns_BGSBehaviorRootData_ctor_BGSBehaviorRootData {
extern "C" void BSFixedString_ctor_BSFixedString(void* dst, void* src);

struct Cls {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

extern "C" Cls* BGSBehaviorRootData_ctor_BGSBehaviorRootData(Cls* self, Cls* src)
{
    BSFixedString_ctor_BSFixedString(self, src);
    BSFixedString_ctor_BSFixedString(&self->unk08, &src->unk08);
    self->unk10 = src->unk10;
    self->unk18 = src->unk18;
    return self;
}
}   // namespace ns_BGSBehaviorRootData_ctor_BGSBehaviorRootData

// @f4 0x140431bf0
namespace ns_BGSBehaviorRootData_ctor_BSFixedString_BSFixedString_SubgraphIdentifier_bool {
extern "C" void BSFixedString_ctor_BSFixedString(void* self, void* src);

struct Cls {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

extern "C" Cls* BGSBehaviorRootData_ctor_BSFixedString_BSFixedString_SubgraphIdentifier_bool(Cls* self, void* a2, void* a3, uint64_t* a4, uint8_t a5)
{
    BSFixedString_ctor_BSFixedString(self, a2);
    BSFixedString_ctor_BSFixedString(reinterpret_cast<uint8_t*>(self) + 8, a3);
    self->unk10 = *a4;
    self->unk18 = a5;
    return self;
}
}   // namespace ns_BGSBehaviorRootData_ctor_BSFixedString_BSFixedString_SubgraphIdentifier_bool

// @f4 0x140431c90
namespace ns_lambda_12e39f4b_operator_call {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
typedef void (*StoredCallback2)(uint64_t, uint64_t, uint64_t);

uint64_t lambda_12e39f4b_operator_call(uint64_t *argument1,int64_t *argument2)

{

  if ((*argument2 != 0) && (*argument2 != *(int64_t *)*argument1)) {

    (*reinterpret_cast<const StoredCallback1*>((*(int64_t *)argument1[1] + 0x1f8)))((uint64_t)((int64_t *)argument1[1]), (uint64_t)(*(uint32_t *)argument1[2]))

    ;

    (*reinterpret_cast<const StoredCallback2*>((*(int64_t *)argument1[1] + 0x1d0)))((uint64_t)((int64_t *)argument1[1]), (uint64_t)(*(uint64_t *)*argument1), (uint64_t)(0))

    ;

    *(uint8_t *)argument1[3] = 1;

    return 0;

  }

  return 1;

}
}   // namespace ns_lambda_12e39f4b_operator_call

// @f4 0x140432170
namespace ns_lambda_d895dbed_operator_call {
extern "C" void* InactiveGraphCheckVisitor_vftable;
extern "C" void BShkbAnimationGraph_VisitGraph(void* self, void* visitor);
extern "C" void BSAnimGraphVisit_BShkbVisitor_dtor(void* self);

struct Visitor {
    void* vtable;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint8_t unk18;
};

extern "C" uint32_t lambda_d895dbed_operator_call(void** self, void* arg)
{
    Visitor visitor;
    visitor.vtable = &InactiveGraphCheckVisitor_vftable;
    visitor.unk08 = nullptr;
    visitor.unk10 = 1;
    visitor.unk18 = 1;
    BShkbAnimationGraph_VisitGraph(arg, &visitor);
    uint8_t* p = static_cast<uint8_t*>(*self);
    *p = *p & visitor.unk18;
    uint32_t result = *static_cast<uint8_t*>(*self) != 0 ? 1U : 0U;
    BSAnimGraphVisit_BShkbVisitor_dtor(&visitor);
    return result;
}
}   // namespace ns_lambda_d895dbed_operator_call

// @f4 0x1404321f0
namespace ns_lambda_89ccc007_operator_call {
extern "C" void BSTEventSource_BSActiveGraphIfInactiveEvent_UnregisterSink(void* self, void* a);
extern "C" void BSTEventSource_BSAnimationGraphEvent_UnregisterSink(void* self, void* a);

struct Cls {
    uint8_t unk00[0x30];
    uint8_t unk30[8];
    uint8_t unk38[0x30];
};

extern "C" int lambda_89ccc007_operator_call(Cls* self, void** other)
{
    void* rcx = *other;
    if (rcx != nullptr) {
        Cls* rax = *reinterpret_cast<Cls**>(self);
        void* rdx;
        if (rax != nullptr) {
            rdx = rax->unk30;
        } else {
            rdx = nullptr;
        }
        BSTEventSource_BSActiveGraphIfInactiveEvent_UnregisterSink(reinterpret_cast<uint8_t*>(rcx) + 0x10, rdx);
        Cls* rax2 = *reinterpret_cast<Cls**>(self);
        void* rbx;
        if (rax2 != nullptr) {
            rbx = rax2->unk38;
        } else {
            rbx = nullptr;
        }
        void* rcx2 = *other;
        BSTEventSource_BSAnimationGraphEvent_UnregisterSink(reinterpret_cast<uint8_t*>(rcx2) + 0x68, rbx);
        void* rcx3 = *other;
        void** vtbl = *reinterpret_cast<void***>(rcx3);
        reinterpret_cast<void(*)(void*)>(vtbl[0x14])(rcx3);
    }
    return 1;
}
}   // namespace ns_lambda_89ccc007_operator_call

// @f4 0x140432270
namespace ns_GetAnimationSaveDetails {
class TESObjectREFR;
class TESObjectCELL;
class TESBoundObject;
class TESFile;
class BGSInventoryList;
struct LOADED_REF_DATA;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent
{
struct Event;
}
namespace ActorValueEvents
{
struct ActorValueChangedEvent;
}

class ExtraDataList
{
public:
    const char* GetLastFinishedSequence() const;  // src: PC_PDB_2019 0x14008b890
};

class DoorTeleportData
{
public:
    TESObjectREFR* linkedDoor;  // src: reasoned name, destination reference
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    bool HasAnimationGraphManager() const;  // src: PC_PDB_2019 0x14081cdb0
};

// src: PC_PDB_2019, reference base classes
class BSHandleRefObject : public NiRefObject
{
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class Event>
class BSTEventSource
{
    BSTArray<BSTEventSink<Event>*> sinks;
    BSTArray<BSTEventSink<Event>*> pendingRegisters;
    BSTArray<BSTEventSink<Event>*> pendingUnregisters;
    BSSpinLock lock;
    bool notifying;
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

// src: PC_PDB_2019, reference placement and base object
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

struct OBJ_REFR
{
    NiPoint3A angle;
    NiPoint3A location;
    TESBoundObject* objectReference;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* object;
};

class NiObjectNET : public NiObject
{
};

class NiAVObject : public NiObjectNET
{
};

// src: reasoned name, form layout and virtual dispatch for the reference's 3D root
class TESForm
{
public:
    typedef NiAVObject* (*Get3DEntry)(const TESObjectREFR*);

    Get3DEntry const* vtable;
    TESFile** sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// src: PC_PDB_2019, reference base offsets and member layout
class TESObjectREFR
{
public:
    bool IsFurniture() const;  // src: PC_PDB_2019 0x14047c9a0
    bool HasUsedMarker() const;  // src: PC_PDB_2019 0x14047bbd0
    DoorTeleportData* GetTeleport() const;  // src: PC_PDB_2019 0x14047fc20

    NiAVObject* Get3D() const
    {
        // The form's primary virtual table supplies the reference's 3D root.
        enum { Get3DSlot = 140 };
        return form.vtable[Get3DSlot](this);
    }

    TESForm form;
    BSHandleRefObject handleRefObject;
    BSTEventSink<BSActiveGraphIfInactiveEvent> activeGraphSink;
    BSTEventSink<BSAnimationGraphEvent> animationGraphSink;
    BSTEventSink<BGSInventoryListEvent::Event> inventoryListSink;
    IAnimationGraphManagerHolder animationGraphHolder;
    IKeywordFormBase keywordForm;
    ActorValueOwner actorValueOwner;
    BSTEventSource<ActorValueEvents::ActorValueChangedEvent> actorValueEvents;
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    uint16_t usRefScale;
    uint8_t eModelState;
    bool bPredestroyed;
};

class BSFixedString
{
public:
    const char* QString() const;  // src: PC_PDB_2019 0x141b41fe0

private:
    const char* data;
};

class NiTextKeyExtraData;
class NiControllerManager;

// src: modding community, Gamebryo controller sequence layout
class NiControllerSequence : public NiRefObject
{
public:
    struct ControlledBlock;
    struct IDTag;

    enum CycleType : uint32_t { Loop, Reverse, Clamp };
    enum State : uint32_t { Inactive };

    BSFixedString name;
    unsigned int arraySize;
    unsigned int arrayGrowBy;
    ControlledBlock* controlledBlocks;
    IDTag* idTags;
    float weight;
    NiTextKeyExtraData* textKeys;
    CycleType cycleType;
    float frequency;
    float beginKeyTime;
    float endKeyTime;
    float lastTime;
    float weightedLastTime;
    float lastScaledTime;
    NiControllerManager* owner;
    State state;
};

// src: modding community, Gamebryo time controller layout
class NiTimeController : public NiObject
{
public:
    enum { ActiveBit = 3 };
    unsigned short flags;
    float frequency;
    float phase;
    float lowKeyTime;
    float highKeyTime;
    float startTime;
    float lastTime;
    float weightedLastTime;
    float scaledTime;
    float lastScaledTime;
    NiObjectNET* target;
    NiTimeController* next;
};

// src: modding community, Gamebryo object array layout
template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    T* entries;
    unsigned short capacity;
    unsigned short size;
    unsigned short count;
    unsigned short growBy;
};

class NiControllerManager : public NiTimeController
{
public:
    static NiControllerManager* GetNiControllerManager(const NiObjectNET* object);  // src: PC_PDB_2019 0x141c0f840

    NiTObjectArray<NiControllerSequence*> sequences;  // src: reasoned name, controller sequences indexed for saving
};

// src: reasoned name, excluded sequence names referenced by the comparisons
extern "C" const char* animGroupInfo;
extern "C" const char* animGroupInfo_2_pName;

static_assert(sizeof(TESObjectREFR) == 0x110, "Reference layout");
static_assert(sizeof(TESForm) == 0x20, "Form layout");
static_assert(sizeof(BSTEventSource<ActorValueEvents::ActorValueChangedEvent>) == 0x58, "Event source layout");
static_assert(sizeof(OBJ_REFR) == 0x30, "Reference placement layout");
static_assert(offsetof(TESObjectREFR, animationGraphHolder) == 0x48, "Animation graph holder offset");
static_assert(offsetof(TESObjectREFR, spExtraList) == 0x100, "Extra list offset");
static_assert(offsetof(NiControllerSequence, state) == 0x68, "Controller sequence state offset");
static_assert(offsetof(NiControllerManager, sequences) == 0x48, "Controller sequence array offset");

namespace
{

// src: PC_PDB_2019 0x140432270
void GetAnimationSaveDetails(const TESObjectREFR& arRefr, bool& arbHasGraph, bool& arbIsUsedFurniture,
    bool& arbShouldSaveControllers)
{
    arbHasGraph = arRefr.animationGraphHolder.HasAnimationGraphManager();
    arbIsUsedFurniture = arRefr.IsFurniture() && arRefr.HasUsedMarker();
    arbShouldSaveControllers = false;

    if (!arbHasGraph && (!arRefr.GetTeleport() || arRefr.GetTeleport()->linkedDoor))
    {
        if (!arRefr.spExtraList.object->GetLastFinishedSequence())
        {
            // Q14: Keep the count branches and extract the active flag before testing it.
            unsigned int count;
            const NiControllerManager* manager = NiControllerManager::GetNiControllerManager(arRefr.Get3D());
            if (manager)
            {
                const unsigned char shiftedFlags = static_cast<unsigned char>(manager->flags >> NiTimeController::ActiveBit);
                count = (shiftedFlags & 1) != 0 ? manager->sequences.size : 0;
            }
            else
            {
                count = 0;
            }
            for (unsigned int index = 0; index < count && !arbShouldSaveControllers; ++index)
            {
                const NiControllerSequence* sequence = manager->sequences.entries[index];
                if (sequence && sequence->state != NiControllerSequence::Inactive)
                {
                    const BSFixedString& name = sequence->name;
                    const char* sequenceName = name.QString();
                    if (_stricmp(sequenceName, animGroupInfo) != 0)
                    {
                        sequenceName = name.QString();
                        if (_stricmp(sequenceName, animGroupInfo_2_pName) != 0)
                            arbShouldSaveControllers = true;
                    }
                }
            }
        }
        else
        {
            arbShouldSaveControllers = true;
        }
    }
}

}
}   // namespace ns_GetAnimationSaveDetails

// @f4 0x1404323d0
namespace ns_lambda_bf65c19c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_bf65c19c_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(static_cast<char*>(BSTSingletonSDMBase_pinstanceS) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_bf65c19c_operator_call

// @f4 0x140432450
namespace ns_lambda_c5b81a7e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_c5b81a7e_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_2) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_c5b81a7e_operator_call

// @f4 0x1404324d0
namespace ns_lambda_f4fade95_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_f4fade95_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_f4fade95_operator_call

// @f4 0x140432560
namespace ns_lambda_d6d81cc1_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(DispatchSink* sink, Record* record);

bool lambda_d6d81cc1_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_lambda_d6d81cc1_operator_call

// @f4 0x1404325b0
namespace ns_lambda_d6d81cc1_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d6d81cc1_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_d6d81cc1_helper_func_cdecl

// @f4 0x140432630
namespace ns_lambda_3a911663_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool lambda_3a911663_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_3a911663_operator_call

// @f4 0x140432650
namespace ns_lambda_3a911663_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_3a911663_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, item);
    return true;
}
}   // namespace ns_lambda_3a911663_helper_func_cdecl

// @f4 0x1404326a0
namespace ns_lambda_0c23e58a_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(DispatchSink* sink, Record* record);

bool lambda_0c23e58a_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_4;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_lambda_0c23e58a_operator_call

// @f4 0x1404326f0
namespace ns_lambda_0c23e58a_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_0c23e58a_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_0c23e58a_helper_func_cdecl

// @f4 0x140432860
namespace ns_Find_TESObjectREFR_Animation {
struct BSTEventSinkBSActiveGraphIfInactiveEvent;  // BSTEventSink<BSActiveGraphIfInactiveEvent>

// BSTArray<BSTEventSink<BSActiveGraphIfInactiveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSActiveGraphIfInactiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSActiveGraphIfInactiveEvent>*, BSTEventSink<BSActiveGraphIfInactiveEvent>*>: tells whether two items are the same.
struct BSTEventSinkBSActiveGraphIfInactiveEventEqualFunctor {
    bool operator()(const BSTEventSinkBSActiveGraphIfInactiveEvent* a, const BSTEventSinkBSActiveGraphIfInactiveEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESObjectREFR_Animation(BSTEventSinkBSActiveGraphIfInactiveEventPtrArray& array, BSTEventSinkBSActiveGraphIfInactiveEvent*& key, uint32_t start, BSTEventSinkBSActiveGraphIfInactiveEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSActiveGraphIfInactiveEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESObjectREFR_Animation

// @f4 0x1404328b0
namespace ns_Find_TESObjectREFR_Animation_2 {
struct BSTEventSinkBSActiveGraphIfInactiveEvent;  // BSTEventSink<BSActiveGraphIfInactiveEvent>

// BSTArray<BSTEventSink<BSActiveGraphIfInactiveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSActiveGraphIfInactiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_TESObjectREFR_Animation_2(BSTEventSinkBSActiveGraphIfInactiveEventPtrArray& array, BSTEventSinkBSActiveGraphIfInactiveEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSActiveGraphIfInactiveEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESObjectREFR_Animation_2

// @f4 0x140432900
namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_12e39f4b {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
    int BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_12e39f4b(Object3* apArg2);
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    Object4* m0; // +0x0
    Object5* m8; // +0x8
    Object6* m10; // +0x10
    Object7* m18; // +0x18
};

struct Object4
{
    void* m0; // +0x0
};

struct Object5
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58(void*, int);
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63(int);
};

struct Object6
{
    int m0; // +0x0
};

struct Object7
{
    unsigned char m0; // +0x0
};


int Object::BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_12e39f4b(Object3* apArg2)
{
    int ret_p2;
    int value3;
    Object2* cur;
    void* value5;
    void* value;
    if (this->m10 == 0)
    {
        value = 0;
    }
    else
    {
        value = this->m0;
    }
    void* value2;
    if (this->m10 == 0)
    {
        value2 = 0;
    }
    else
    {
        value2 = (uint8_t*)this->m0 + ((unsigned __int64)(unsigned int)this->m10) * 8;
    }
    if ((void*)value != (void*)value2)
    {
        value3 = this->m10;
        cur = (Object2*)value;
        do
        {
            if (!(cur->m0 == 0 || (void*)cur->m0 == (void*)apArg2->m0->m0))
            {
                goto L_54;
            }
            cur = (Object2*)((uint8_t*)cur + 0x8);
        } while (((void*)(cur)) != (void*)value2);
    }
    { ret_p2 = 1; goto exit_p2; }
    L_54: ;
    apArg2->m8->vf63(apArg2->m10->m0);
    apArg2->m8->vf58(apArg2->m0->m0, 0);
    value5 = apArg2->m18;
    (&apArg2->m18->m0)[0] = 1;
    ret_p2 = 0;
    exit_p2:
    return ret_p2;
}
}   // namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_12e39f4b

// @f4 0x140432990
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_AnimationSystemUtils_VisithkbGraphFunctor_lambda_d895dbed {
// Under memory context 0x73 and the owner's lock: walks the owner's small
// array and hands each element whose object has the wanted exact type to the
// visitor, stopping once the visitor asks to stop.

extern __declspec(thread) uint32_t etMemContextS_2;
extern void* BShkbAnimationGraph_GraphTypeName;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void** BShkbAnimationGraph_GetGraphTypeImpl(void* element);
int lambda_d895dbed_operator_call(void* visitor, void* element);

struct ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_AnimationSystemUtils_VisithkbGraphFunctor_lambda_d895dbed
{
    explicit ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_AnimationSystemUtils_VisithkbGraphFunctor_lambda_d895dbed(uint32_t context) : old(etMemContextS_2) { etMemContextS_2 = context; }
    void Restore() { etMemContextS_2 = old; }
    uint32_t old;
};

struct LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_AnimationSystemUtils_VisithkbGraphFunctor_lambda_d895dbed
{
    explicit LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_AnimationSystemUtils_VisithkbGraphFunctor_lambda_d895dbed(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    void Release()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct Owner_BSAnimationGraphManager_ForEachAnimationGraph_AnimationSystemUtils_VisithkbGraphFunctor_lambda_d895dbed
{
    char pad00[0x40];
    uint32_t arrayFlags;   // 40: high bit set = elements stored inline
    void* arrayData;       // 48: inline storage or heap pointer
    uint32_t arraySize;    // 50
    char pad54[0xc8 - 0x54];
    BSSpinLock lock;       // c8
};

void BSAnimationGraphManager_ForEachAnimationGraph_AnimationSystemUtils_VisithkbGraphFunctor_lambda_d895dbed(Owner_BSAnimationGraphManager_ForEachAnimationGraph_AnimationSystemUtils_VisithkbGraphFunctor_lambda_d895dbed* owner, void** visitor)
{
    ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_AnimationSystemUtils_VisithkbGraphFunctor_lambda_d895dbed save(0x73);
    LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_AnimationSystemUtils_VisithkbGraphFunctor_lambda_d895dbed guard(&owner->lock);
    int result = 1;
    for (uint32_t i = 0; i < owner->arraySize; ++i)
    {
        if (result != 1)
            break;
        void** data = (owner->arrayFlags & 0x80000000) ? (void**)&owner->arrayData : (void**)owner->arrayData;
        void** slot = &data[i];
        result = 1;
        if (*slot && *BShkbAnimationGraph_GetGraphTypeImpl(*slot) == BShkbAnimationGraph_GraphTypeName)
            result = lambda_d895dbed_operator_call(*visitor, *slot);
    }
    guard.Release();
    save.Restore();
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_AnimationSystemUtils_VisithkbGraphFunctor_lambda_d895dbed

// @f4 0x140432d00
namespace ns_BipedAnim_ForEachBipedObject_UpdateAnimationBIPObjectVisitor {
// BipedAnim_ForEachBipedObject_UpdateAnimationBIPObjectVisitor
struct Item {
    char data[0x58];
};

struct Container {
    char pad[0x10];
    Item items[0x2c];
};

bool UpdateAnimationBIPObjectVisitor_operator_call(void* dest, uint32_t* index, Item* item);

bool BipedAnim_ForEachBipedObject_UpdateAnimationBIPObjectVisitor(Container* self, void* dest)
{
    bool ok = true;
    uint32_t i = 0;
    do {
        if (!ok)
            break;
        uint32_t index = i;
        ok = UpdateAnimationBIPObjectVisitor_operator_call(dest, &index, &self->items[i]);
        ++i;
    } while (i < 0x2c);
    return ok;
}
}   // namespace ns_BipedAnim_ForEachBipedObject_UpdateAnimationBIPObjectVisitor

// @f4 0x140432d70
namespace ns_IsInArray_TESObjectREFR_Animation {
struct BSTEventSinkBSActiveGraphIfInactiveEvent;  // BSTEventSink<BSActiveGraphIfInactiveEvent>

// BSTArray<BSTEventSink<BSActiveGraphIfInactiveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSActiveGraphIfInactiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSActiveGraphIfInactiveEvent>*, BSTEventSink<BSActiveGraphIfInactiveEvent>*>: tells whether two items are the same.
struct BSTEventSinkBSActiveGraphIfInactiveEventEqualFunctor {
    bool operator()(const BSTEventSinkBSActiveGraphIfInactiveEvent* a, const BSTEventSinkBSActiveGraphIfInactiveEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_Animation(BSTEventSinkBSActiveGraphIfInactiveEventPtrArray& array, BSTEventSinkBSActiveGraphIfInactiveEvent*& key, BSTEventSinkBSActiveGraphIfInactiveEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSActiveGraphIfInactiveEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Animation

// @f4 0x140432dd0
namespace ns_IsInArray_TESObjectREFR_Animation_2 {
struct BSTEventSinkBSActiveGraphIfInactiveEvent;  // BSTEventSink<BSActiveGraphIfInactiveEvent>

// BSTArray<BSTEventSink<BSActiveGraphIfInactiveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSActiveGraphIfInactiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_Animation_2(BSTEventSinkBSActiveGraphIfInactiveEventPtrArray& array, BSTEventSinkBSActiveGraphIfInactiveEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSActiveGraphIfInactiveEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_Animation_2

// @f4 0x140432e50
namespace ns_BSScrapArray_BSStaticStringT_260_ctor_void {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_BSStaticStringT_260_ctor_void();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_BSStaticStringT_260_ctor_void()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_BSStaticStringT_260_ctor_void

// @f4 0x140432e80
namespace ns_BSStaticStringT_260_ctor_BSStaticStringT_260 {
extern "C" void BSStringT_char_260_FixedLengthMemoryManagementPol_Set(void* self, const char* name, uint32_t flags);
extern "C" const char string_2;

extern "C" void* BSStaticStringT_260_ctor_BSStaticStringT_260(void* self, void* other)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<uint64_t*>(p + 0x108) = 0;
    *reinterpret_cast<uint32_t*>(p + 0x110) = 0;
    const char* name = *reinterpret_cast<const char**>(reinterpret_cast<uint8_t*>(other) + 0x108);
    if (name == nullptr) {
        name = &string_2;
    }
    BSStringT_char_260_FixedLengthMemoryManagementPol_Set(self, name, 0);
    return self;
}
}   // namespace ns_BSStaticStringT_260_ctor_BSStaticStringT_260

// @f4 0x140432ec0
namespace ns_BSStringT_char_260_FixedLengthMemoryManagementPol_ctor_BSStringT_char_260_FixedLengthMemoryManagementPol {
extern "C" void BSStringT_char_260_FixedLengthMemoryManagementPol_Set(void* self, const char* name, uint32_t flags);
extern "C" const char string_2;

extern "C" void* BSStringT_char_260_FixedLengthMemoryManagementPol_ctor_BSStringT_char_260_FixedLengthMemoryManagementPol(void* self, void* other)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<uint64_t*>(p + 0x108) = 0;
    *reinterpret_cast<uint32_t*>(p + 0x110) = 0;
    const char* name = *reinterpret_cast<const char**>(reinterpret_cast<uint8_t*>(other) + 0x108);
    if (name == nullptr) {
        name = &string_2;
    }
    BSStringT_char_260_FixedLengthMemoryManagementPol_Set(self, name, 0);
    return self;
}
}   // namespace ns_BSStringT_char_260_FixedLengthMemoryManagementPol_ctor_BSStringT_char_260_FixedLengthMemoryManagementPol

// @f4 0x140432f00
namespace ns_BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_ctor_void {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_ctor_void();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_ctor_void()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_ctor_void

// @f4 0x140432fa0
namespace ns_BGSAnimSoundEvent_ctor {
struct FixedString
{
    const char* text;
};

struct NamedEntry
{
    uint64_t key;
    FixedString name;
    FixedString description;
    FixedString label;
    uint32_t id;
};

FixedString* BSFixedString_ctor_BSFixedString(FixedString* destination, const FixedString& source);
FixedString* BSFixedString_ctor_void(FixedString* destination);

NamedEntry* BGSAnimSoundEvent_ctor(NamedEntry* entry, const FixedString& name, const FixedString& label,
                          const uint32_t& id)
{
    entry->key = id;
    BSFixedString_ctor_BSFixedString(&entry->name, name);
    BSFixedString_ctor_void(&entry->description);
    BSFixedString_ctor_BSFixedString(&entry->label, label);
    entry->id = id;
    return entry;
}
}   // namespace ns_BGSAnimSoundEvent_ctor

// @f4 0x1404330c0
namespace ns_BGSAnimSoundEvent_dtor {
uint64_t BSFixedString_dtor(uint64_t);

uint64_t BGSAnimSoundEvent_dtor(uint64_t arg1)
{
    BSFixedString_dtor((arg1 + 0x18));
    BSFixedString_dtor(arg1 + 0x10);
    return BSFixedString_dtor(arg1 + 0x8);
}
}   // namespace ns_BGSAnimSoundEvent_dtor

// @f4 0x1404331b0
namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_lambda_d895dbed_operator_call {
struct Info
{
    void* type;                 // 0x00
};

extern void* BShkbAnimationGraph_GraphTypeName;

Info* BShkbAnimationGraph_GetGraphTypeImpl(void* object);
int lambda_d895dbed_operator_call(void* context, void* object, Info* info);

// Visitor step: objects whose info has type BShkbAnimationGraph_GraphTypeName are handled by lambda_d895dbed_operator_call; the walk continues otherwise.
int AnimationSystemUtils_VisithkbGraphFunctor_lambda_d895dbed_operator_call(void** context, void** object)
{
    int result = 1;
    if (*object) {
        Info* info = BShkbAnimationGraph_GetGraphTypeImpl(*object);
        if (info->type == BShkbAnimationGraph_GraphTypeName)
            result = lambda_d895dbed_operator_call(*context, *object, info);
    }
    return result;
}
}   // namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_lambda_d895dbed_operator_call

// @f4 0x140433210
namespace ns_LoadBipedObjectsFunctor_operator_call {
uint64_t IAnimationGraphManagerHolder_LoadAnimationGraphManager_IAnimationGraphManagerHolder(uint64_t, uint64_t);
class DispatchInterface_51 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface_23 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint8_t LoadBipedObjectsFunctor_operator_call(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint64_t outputValue1;
    const uint64_t value91 = *reinterpret_cast<const uint64_t*>(arg3 + 0x40);
    outputValue1 = 0;
    if (!(value91 == 0)) {
        const uint64_t value271 = *reinterpret_cast<const uint64_t*>(value91);
        reinterpret_cast<DispatchInterface_23*>(value91)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
    }
    const uint64_t value381 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t callResult461 = IAnimationGraphManagerHolder_LoadAnimationGraphManager_IAnimationGraphManagerHolder(value381, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value511 = outputValue1;
    if (!(value511 == 0)) {
        const uint32_t atomicValue641 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value511 + 0x8)->fetch_add((static_cast<uint32_t>(callResult461) | 0xffffffffu)));
        if (!((atomicValue641 - 1) != 0)) {
            const uint64_t value731 = *reinterpret_cast<const uint64_t*>(value511);
            reinterpret_cast<DispatchInterface_51*>(value511)->Invoke(1);
        }
    }
    return 1;
}
}   // namespace ns_LoadBipedObjectsFunctor_operator_call

// @f4 0x140433270
namespace ns_SaveBipedObjectsFunctor_operator_call {
uint64_t IAnimationGraphManagerHolder_SaveAnimationGraphManager_IAnimationGraphManagerHolder(uint64_t, uint64_t, uint8_t);
class DispatchInterface_54 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface_23 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint8_t SaveBipedObjectsFunctor_operator_call(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint64_t outputValue1;
    const uint64_t value91 = *reinterpret_cast<const uint64_t*>(arg3 + 0x40);
    outputValue1 = 0;
    if (!(value91 == 0)) {
        const uint64_t value271 = *reinterpret_cast<const uint64_t*>(value91);
        reinterpret_cast<DispatchInterface_23*>(value91)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
    }
    const uint64_t value381 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t callResult491 = IAnimationGraphManagerHolder_SaveAnimationGraphManager_IAnimationGraphManagerHolder(value381, reinterpret_cast<uintptr_t>(&outputValue1), 1);
    const uint64_t value541 = outputValue1;
    if (!(value541 == 0)) {
        const uint32_t atomicValue671 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value541 + 0x8)->fetch_add((static_cast<uint32_t>(callResult491) | 0xffffffffu)));
        if (!((atomicValue671 - 1) != 0)) {
            const uint64_t value761 = *reinterpret_cast<const uint64_t*>(value541);
            reinterpret_cast<DispatchInterface_54*>(value541)->Invoke(1);
        }
    }
    return 1;
}
}   // namespace ns_SaveBipedObjectsFunctor_operator_call

// @f4 0x1404332d0
namespace ns_AnimationStreamLoadGame_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void AnimationStreamLoadGame_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* AnimationStreamLoadGame_scalar_deleting_dtor(void* object, uint32_t flags)
{
    AnimationStreamLoadGame_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AnimationStreamLoadGame_scalar_deleting_dtor

// @f4 0x140433330
namespace ns_AnimationStreamSaveGame_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void AnimationStreamSaveGame_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* AnimationStreamSaveGame_scalar_deleting_dtor(void* object, uint32_t flags)
{
    AnimationStreamSaveGame_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AnimationStreamSaveGame_scalar_deleting_dtor

// @f4 0x140433390
namespace ns_BSAnimGraphVisit_BShkbVisitor_scalar_deleting_dtor {
struct BShkbVisitor;
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSAnimGraphVisit_BShkbVisitor_dtor(BShkbVisitor* visitor);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

BShkbVisitor* BSAnimGraphVisit_BShkbVisitor_scalar_deleting_dtor(BShkbVisitor* visitor, uint32_t deletionFlags)
{
    BSAnimGraphVisit_BShkbVisitor_dtor(visitor);
    const uint32_t freeStorage = 1;
    if (deletionFlags & freeStorage)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, visitor, false);
    }
    return visitor;
}
}   // namespace ns_BSAnimGraphVisit_BShkbVisitor_scalar_deleting_dtor

// @f4 0x1404333f0
namespace ns_IAnimationStreamRead_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IAnimationStreamRead_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* IAnimationStreamRead_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IAnimationStreamRead_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_IAnimationStreamRead_scalar_deleting_dtor

// @f4 0x140433440
namespace ns_IAnimationStreamWrite_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IAnimationStreamWrite_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* IAnimationStreamWrite_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IAnimationStreamWrite_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_IAnimationStreamWrite_scalar_deleting_dtor

// @f4 0x140433490
namespace ns_InactiveGraphCheckVisitor_scalar_deleting_dtor {
struct BShkbVisitor;
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSAnimGraphVisit_BShkbVisitor_dtor(BShkbVisitor* visitor);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

BShkbVisitor* InactiveGraphCheckVisitor_scalar_deleting_dtor(BShkbVisitor* visitor, uint32_t deletionFlags)
{
    BSAnimGraphVisit_BShkbVisitor_dtor(visitor);
    const uint32_t freeStorage = 1;
    if (deletionFlags & freeStorage)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, visitor, false);
    }
    return visitor;
}
}   // namespace ns_InactiveGraphCheckVisitor_scalar_deleting_dtor

// @f4 0x1404334f0
namespace ns_BSTArray_Add_BSTEventSink_BSActiveGraphIfInactiveEvent {
struct BSTEventSinkBSActiveGraphIfInactiveEvent;  // BSTEventSink<BSActiveGraphIfInactiveEvent>

// BSTArray<BSTEventSink<BSActiveGraphIfInactiveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSActiveGraphIfInactiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_BSTEventSink_BSActiveGraphIfInactiveEvent(BSTEventSinkBSActiveGraphIfInactiveEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBSActiveGraphIfInactiveEventPtrArray::BSTArray_Add_BSTEventSink_BSActiveGraphIfInactiveEvent(BSTEventSinkBSActiveGraphIfInactiveEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBSActiveGraphIfInactiveEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBSActiveGraphIfInactiveEvent**>(data)[index]) BSTEventSinkBSActiveGraphIfInactiveEvent*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTEventSink_BSActiveGraphIfInactiveEvent

// @f4 0x140433550
namespace ns_BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_Add {
extern void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern const char string_2;

extern uint32_t BSTArrayBase_AddUninitialized(void* pBase, void* pFunctor, uint32_t uiAlloc, uint32_t uiElemSize);
extern void BSStringT_char_260_FixedLengthMemoryManagementPol_Set(void* pDst, const char* pStr, uint32_t uArg3);

struct BSTArrayAllocatorFunctor {
    void* vftable;
    void* m_pArray;
};

struct Elem {
    uint8_t m_o0[0x108];
    const char* m_o108;
    uint32_t m_o110;
    uint8_t m_o114[0x4];
};

struct Array {
    uint8_t m_o0[0x8];
    void* m_o8;
    uint32_t m_o10;
    uint8_t m_o14[0x4];
    uint8_t m_o18[0x8];
};

uint32_t BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_Add(Array* pThis, const Elem* pSrc) {
    BSTArrayAllocatorFunctor functor;
    functor.vftable = &BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.m_pArray = pThis;

    uint32_t idx = BSTArrayBase_AddUninitialized(&pThis->m_o18, &functor, pThis->m_o10, 0x118);
    functor.vftable = &BSTArrayBase_IAllocatorFunctor_vftable;

    if (idx != 0xFFFFFFFFu) {
        Elem* pElem = reinterpret_cast<Elem*>(
            reinterpret_cast<uint8_t*>(pThis->m_o8) + static_cast<size_t>(idx) * 0x118);
        if (pElem != nullptr) {
            pElem->m_o108 = nullptr;
            pElem->m_o110 = 0;
            const char* pStr = pSrc->m_o108 != nullptr ? pSrc->m_o108 : &string_2;
            BSStringT_char_260_FixedLengthMemoryManagementPol_Set(pElem, pStr, 0);
        }
    }

    return idx;
}
}   // namespace ns_BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_Add

// @f4 0x1404335f0
namespace ns_BSTArray_AddUninitialized_TESObjectREFR_Animation {
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_AddUninitialized_TESObjectREFR_Animation(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESObjectREFR_Animation

// @f4 0x140433660
namespace ns_BSTArray_MoveItems_TESObjectREFR_Animation {
struct BSTEventSinkBSActiveGraphIfInactiveEvent;  // BSTEventSink<BSActiveGraphIfInactiveEvent>

// BSTArray<BSTEventSink<BSActiveGraphIfInactiveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSActiveGraphIfInactiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSActiveGraphIfInactiveEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSActiveGraphIfInactiveEvent*));
}
}   // namespace ns_BSTArray_MoveItems_TESObjectREFR_Animation

// @f4 0x140433740
namespace ns_BSTEventSource_BSActiveGraphIfInactiveEvent_RegisterSink {
struct Listener;
struct ListenerArray
{
    Listener** entries;
    uint32_t capacity;
    uint32_t count;
    uint32_t size;

    uint32_t Find(Listener* listener) const
    {
        uint32_t found = uint32_t(-1);
        for (uint32_t index = 0; index < size && found == uint32_t(-1); ++index)
            if (entries[index] == listener)
                found = index;
        return found;
    }
};

struct AllocatorFunctor
{
    const void* virtualTable;
    ListenerArray* array;
};

struct EventLock
{
    uint32_t ownerThread;
    volatile long depth;

    void Release(uint32_t noOwner)
    {
        const long previous = depth;
        const long remaining = previous - 1;
        if (remaining == 0)
        {
            ownerThread = noOwner;
            _mm_mfence();
            _InterlockedCompareExchange(&depth, noOwner, previous);
        }
        else
            _InterlockedDecrement(&depth);
    }
};

struct EventSource
{
    EventLock lock;
    ListenerArray listeners;
    ListenerArray pendingAdditions;
    ListenerArray pendingRemovals;
    uint8_t dispatching;
};

extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

void BSSpinLock_Lock(EventLock* lock, uint32_t delay);
void BSTArrayBase_MoveItems(uint32_t* size, Listener** entries, uint32_t index, uint32_t moveFrom,
                   uint32_t moveCount, uint32_t stride);
uint32_t BSTArrayBase_AddUninitialized(uint32_t* size, AllocatorFunctor* allocator, uint32_t capacity, uint32_t stride);

__forceinline void AddListener(ListenerArray& listeners, Listener* listener)
{
    if (listeners.Find(listener) == uint32_t(-1))
    {
        AllocatorFunctor allocator;
        allocator.array = &listeners;
        allocator.virtualTable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        const uint32_t index = BSTArrayBase_AddUninitialized(&listeners.size, &allocator, listeners.capacity, sizeof(Listener*));
        if (index != uint32_t(-1))
        {
            Listener** slot = &listeners.entries[index];
            if (slot)
                *slot = listener;
        }
    }
}

void BSTEventSource_BSActiveGraphIfInactiveEvent_RegisterSink(EventSource* source, Listener* listener)
{
    if (listener)
    {
        BSSpinLock_Lock(&source->lock, 0);
        const uint32_t noOwner = 0;
        if (source->dispatching > noOwner)
            AddListener(source->pendingAdditions, listener);
        else
            AddListener(source->listeners, listener);

        ListenerArray& removals = source->pendingRemovals;
        uint32_t index = uint32_t(-1);
        uint32_t candidate = 0;
        if (removals.size != 0)
        {
            size_t offset = 0;
            do
            {
                if (index != uint32_t(-1))
                    break;
                const char* storage = reinterpret_cast<const char*>(removals.entries);
                if (*reinterpret_cast<Listener* const*>(storage + offset) == listener)
                    index = candidate;
                ++candidate;
                offset += sizeof(Listener*);
            } while (candidate < removals.size);
        }
        if (index != uint32_t(-1))
        {
            const uint32_t following = removals.size - index - 1;
            const uint32_t moveCount = following < 1 ? following : 1;
            BSTArrayBase_MoveItems(&removals.size, removals.entries, index, removals.size - moveCount, moveCount, sizeof(Listener*));
            --removals.size;
        }
        source->lock.Release(noOwner);
    }
}
}   // namespace ns_BSTEventSource_BSActiveGraphIfInactiveEvent_RegisterSink

// @f4 0x1404338f0
namespace ns_BSTEventSource_BSAnimationGraphEvent_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_BSAnimationGraphEvent_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSAnimationGraphEvent_RegisterSink

// @f4 0x140433af0
namespace ns_BSTArray_RemoveFast_TESObjectREFR_Animation {
struct BSTEventSinkBSActiveGraphIfInactiveEvent;  // BSTEventSink<BSActiveGraphIfInactiveEvent>

// BSTArray<BSTEventSink<BSActiveGraphIfInactiveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSActiveGraphIfInactiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_TESObjectREFR_Animation(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkBSActiveGraphIfInactiveEventPtrArray::BSTArray_RemoveFast_TESObjectREFR_Animation(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkBSActiveGraphIfInactiveEvent*));
    size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_TESObjectREFR_Animation

// @f4 0x140433b90
namespace ns_BSTEventSource_BSActiveGraphIfInactiveEvent_UnregisterSink {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_TESObjectREFR_Animation(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_BSActiveGraphIfInactiveEvent_UnregisterSink(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_TESObjectREFR_Animation(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_BSActiveGraphIfInactiveEvent_UnregisterSink

// @f4 0x140433d30
namespace ns_BSTEventSource_BSAnimationGraphEvent_UnregisterSink {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_TESObjectREFR_2(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_BSAnimationGraphEvent_UnregisterSink(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_TESObjectREFR_2(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_BSAnimationGraphEvent_UnregisterSink

// @f4 0x140433ed0
namespace ns_InactiveGraphCheckVisitor_Visit {
// src: PC_PDB_2019 0x140433ed0

class hkbNode
{
public:
    unsigned char unk00[0x42];
    unsigned char m_cloneState;
    unsigned char m_type;
    unsigned char unk44[0x7A];
    unsigned char m_byteBE;
    unsigned char unkBF;
};

class InactiveGraphCheckVisitor
{
public:
    void* mVtable;
    unsigned char unk08[0x10];
    bool m_bInactive;
};

namespace BSAnimGraphVisit
{
    enum BSVisitControl
    {
        kContinue = 0,
        kSkip = 1
    };
}

BSAnimGraphVisit::BSVisitControl InactiveGraphCheckVisitor_Visit(InactiveGraphCheckVisitor* self, hkbNode* apNode)
{
    if (apNode)
    {
        unsigned char ucType = apNode->m_type;
        if ((unsigned char)(ucType - 0x30) <= 0xf)
        {
            self->m_bInactive = false;
        }
        else
        {
            int iType = ucType;
            switch (iType)
            {
            case 0xf:
                self->m_bInactive = false;
                break;
            case 4:
                self->m_bInactive = apNode->m_byteBE == 2;
                break;
            }
        }
    }
    return self->m_bInactive ? BSAnimGraphVisit::kContinue : BSAnimGraphVisit::kSkip;
}
}   // namespace ns_InactiveGraphCheckVisitor_Visit

// @f4 0x140433f20
namespace ns_BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_begin {
struct SourceStruct
{
    uint8_t unk00[24];
};

extern "C" uint64_t* BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_begin(SourceStruct* self, uint64_t* dest)
{
    SourceStruct* pSelf = self;
    uint32_t* pUnk18 = (uint32_t*)((uint8_t*)pSelf + 0x18);

    if (*pUnk18 == 0)
    {
        *dest = 0;
    }
    else
    {
        uint64_t* pUnk08 = (uint64_t*)((uint8_t*)pSelf + 0x8);
        uint64_t val = *pUnk08;
        *dest = val;
    }
    return dest;
}
}   // namespace ns_BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_begin

// @f4 0x140433f40
namespace ns_BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_end {
// BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_end: end() of an array of 0x118-byte entries (null when empty).

struct Entry118
{
    unsigned char data[0x118];
};

struct Entry118Iterator
{
    Entry118* ptr;
};

struct Entry118Array
{
    Entry118Iterator BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_end() const;

    void* unk00;
    Entry118* data;
    unsigned char pad10[0x8];
    unsigned int size;
};

Entry118Iterator Entry118Array::BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_end() const
{
    Entry118Iterator it;
    unsigned int count = size;
    if (!count) {
        it.ptr = 0;
        return it;
    }
    it.ptr = data + count;
    return it;
}
}   // namespace ns_BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_end

// @f4 0x140433f70
namespace ns_hkbNode_getType {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint16_t unk40;
    uint8_t unk42;
    uint8_t unk43;
};

unsigned int hkbNode_getType(UnkObject* self) {
    return self->unk43;
}
}   // namespace ns_hkbNode_getType

// @f4 0x140433f80
namespace ns_hkbNode_isTransitionEffect {
// Reasoned: whether the type byte at 0x43 is in 0x30..0x3F.
struct hkbNode_isTransitionEffect_Object
{
    bool hkbNode_isTransitionEffect() const;

    uint8_t unk00[0x43];
    uint8_t type; // 0x43
};

bool hkbNode_isTransitionEffect_Object::hkbNode_isTransitionEffect() const
{
    return type >= 0x30 && type <= 0x3F;
}
}   // namespace ns_hkbNode_isTransitionEffect

// @f4 0x1429ce060
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectREFR_Animation {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectREFR_Animation();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectREFR_Animation() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectREFR_Animation);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectREFR_Animation

// @f4 0x1429ce090
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESObjectREFR_Animation {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESObjectREFR_Animation()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESObjectREFR_Animation

// @f4 0x1429ce0a0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Animation {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Animation();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Animation()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Animation);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Animation

// @f4 0x1429ce0b0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Animation_2 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Animation_2();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Animation_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Animation_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Animation_2

// @f4 0x1429ce0c0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Animation_3 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Animation_3();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Animation_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Animation_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Animation_3

// @f4 0x1429ce0d0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Animation_4 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Animation_4();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Animation_4()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Animation_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Animation_4

// @f4 0x1429ce0e0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Animation_5 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Animation_5();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Animation_5()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Animation_5);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Animation_5

// @f4 0x1429ce0f0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Animation_6 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Animation_6();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Animation_6()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Animation_6);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Animation_6

// @f4 0x1429ce100
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESObjectREFR_Animation {
extern unsigned char EmptyIdentifierSC_TESObjectREFR_Animation[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESObjectREFR_Animation()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_TESObjectREFR_Animation, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESObjectREFR_Animation

// @f4 0x1429ce170
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESObjectREFR_Animation {
extern float fHk2BSScaleSC_TESObjectREFR_Animation;
extern float fBS2HkScaleSC_TESObjectREFR_Animation;

float init_bhkConvert_fBS2HkScaleSC_TESObjectREFR_Animation()
{
    fBS2HkScaleSC_TESObjectREFR_Animation = 1.0f / fHk2BSScaleSC_TESObjectREFR_Animation;
    return 1.0f / fHk2BSScaleSC_TESObjectREFR_Animation;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESObjectREFR_Animation

// @f4 0x1429ce190
namespace ns_init_bhkConvert_vBS2HkScaleSC_TESObjectREFR_Animation {
extern "C" float fBS2HkScaleSC_TESObjectREFR_Animation;
extern "C" float vBS2HkScaleSC_TESObjectREFR_Animation;
extern "C" float vBS2HkScaleSC_m128_f32_1_TESObjectREFR_Animation;
extern "C" float vBS2HkScaleSC_m128_f32_2_TESObjectREFR_Animation;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_TESObjectREFR_Animation()
{
    float v = fBS2HkScaleSC_TESObjectREFR_Animation;
    vBS2HkScaleSC_TESObjectREFR_Animation = v;
    vBS2HkScaleSC_m128_f32_1_TESObjectREFR_Animation = v;
    vBS2HkScaleSC_m128_f32_2_TESObjectREFR_Animation = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TESObjectREFR_Animation

// @f4 0x1429ce1c0
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESObjectREFR_Animation {
extern "C" float fHk2BSScaleSC_TESObjectREFR_Animation;
extern "C" float vHk2BSScaleSC_TESObjectREFR_Animation;
extern "C" float vHk2BSScaleSC_m128_f32_1_TESObjectREFR_Animation;
extern "C" float vHk2BSScaleSC_m128_f32_2_TESObjectREFR_Animation;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_TESObjectREFR_Animation()
{
    float v = fHk2BSScaleSC_TESObjectREFR_Animation;
    vHk2BSScaleSC_TESObjectREFR_Animation = v;
    vHk2BSScaleSC_m128_f32_1_TESObjectREFR_Animation = v;
    vHk2BSScaleSC_m128_f32_2_TESObjectREFR_Animation = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESObjectREFR_Animation

// @f4 0x142b6a340
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectREFR_Animation {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_3[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_3;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectREFR_Animation

// @f4 0x142b6a3a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Animation {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Animation()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Animation

// @f4 0x142b6a3b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Animation_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Animation_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Animation_2

// @f4 0x142b6a3c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Animation_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Animation_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Animation_3

// @f4 0x142b6a3d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Animation_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Animation_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Animation_4

// @f4 0x142b6a3e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Animation_5 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Animation_5()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Animation_5

// @f4 0x142b6a3f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Animation_6 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Animation_6()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Animation_6
