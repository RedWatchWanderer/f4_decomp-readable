// Functions of game/magic/ModelReferenceEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include <utility>
#include <stddef.h>
#include "BSHandleRefObject.h"
#include "Actor.h"
#include "MemoryManager.h"
#include "NiObject.h"
#include "BSPointerHandle.h"
#include "IAnimationGraphManagerHolder.h"

// @f4 0x140c747f0
namespace ns_ModelReferenceEffect_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool ModelReferenceEffect_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_ModelReferenceEffect_lambda_3917b636_operator_call

// @f4 0x140c74840
namespace ns_ModelReferenceEffect_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ModelReferenceEffect_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_ModelReferenceEffect_lambda_4b841932_operator_call

// @f4 0x140c74890
namespace ns_ModelReferenceEffect_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x40];
    void* m48; // +0x48
    uint8_t pad50[0x10];
    void* m60; // +0x60
    void* m68; // +0x68
    void* m70; // +0x70
    void* m78; // +0x78
    int m80; // +0x80
    uint8_t pad84[0x4];
    void* m88; // +0x88
    void* m90; // +0x90
    void* m98; // +0x98
    int ma0; // +0xa0
    uint8_t pada4[0x4];
    unsigned char ma8; // +0xa8
    uint8_t pada9[0x7];
    void* mb0; // +0xb0
    void* mb8; // +0xb8
    void* mc0; // +0xc0
    void* mc8; // +0xc8
    int md0; // +0xd0
};

extern unsigned char RefAttachTechniqueInput_vftable[];
extern unsigned char ModelReferenceEffect_vftable_ReferenceEffect[];
extern unsigned char ModelReferenceEffect_vftable_SimpleAnimationGraphManagerHolder[];
extern unsigned char ModelReferenceEffect_vftable_BSTEventSink[];
void SimpleAnimationGraphManagerHolder_ctor(void*);
void ReferenceEffect_ctor(void*);
void BSFixedString_ctor(void*);

void* ModelReferenceEffect_ctor(Object* apArg1)
{
    ReferenceEffect_ctor(apArg1);
    SimpleAnimationGraphManagerHolder_ctor(&apArg1->m48);
    apArg1->m0 = ModelReferenceEffect_vftable_ReferenceEffect;
    apArg1->m48 = ModelReferenceEffect_vftable_SimpleAnimationGraphManagerHolder;
    apArg1->m60 = ModelReferenceEffect_vftable_BSTEventSink;
    (&apArg1->m70)[0] = 0;
    (&apArg1->m78)[0] = 0;
    apArg1->m80 = 0;
    apArg1->m88 = 0;
    apArg1->m90 = 0;
    apArg1->m98 = 0;
    apArg1->ma0 = 0;
    apArg1->m68 = RefAttachTechniqueInput_vftable;
    BSFixedString_ctor(&apArg1->ma8);
    apArg1->mb0 = 0;
    apArg1->mb8 = 0;
    apArg1->mc0 = 0;
    apArg1->mc8 = 0;
    apArg1->md0 = 0;
    return apArg1;
}
}   // namespace ns_ModelReferenceEffect_ctor

// @f4 0x140c74950
namespace ns_ModelReferenceEffect_ctor_ReferenceEffectController {
// addr: 0x140c74950
// src: PC_PDB_2019 0x140c74950
// src: public symbol ModelReferenceEffect::ModelReferenceEffect(arController)

class BGSArtObject;

void ReferenceEffect_ctor_ReferenceEffectController(void* self, void* arController);   // ReferenceEffect::ReferenceEffect
void SimpleAnimationGraphManagerHolder_ctor(void* self);                       // SimpleAnimationGraphManagerHolder::SimpleAnimationGraphManagerHolder
void BSFixedString_ctor(void* self);                       // BSFixedString::BSFixedString
extern void* ModelReferenceEffect_vftable_ReferenceEffect[];   // ModelReferenceEffect vftable (ReferenceEffect)
extern void* ModelReferenceEffect_vftable_SimpleAnimationGraphManagerHolder[];   // ModelReferenceEffect vftable (SimpleAnimationGraphManagerHolder)
extern void* ModelReferenceEffect_vftable_BSTEventSink[];   // ModelReferenceEffect vftable (BSTEventSink<BSAnimationGraphEvent>)
extern void* RefAttachTechniqueInput_vftable[];   // RefAttachTechniqueInput vftable

class ReferenceEffectController
{
public:
    virtual ~ReferenceEffectController();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual BGSArtObject* GetArtObject();
};

struct LocalBSFixedString
{
    LocalBSFixedString() { BSFixedString_ctor(this); }

    const char* data;
};

template <class T>
struct NiPointer
{
    NiPointer() : object(0) {}

    T* object;
};

struct AttachTechniqueInput
{
    AttachTechniqueInput() : techniqueFlags(0) {}

    void** vftable;
    NiPointer<void> spAttachRoot;    // 08
    NiPointer<void> spLightTarget;   // 10
    uint32_t techniqueFlags;                   // 18
};

struct RefAttachTechniqueData : AttachTechniqueInput
{
    RefAttachTechniqueData() : pActor(0), pTarget(0), pAttachFX(0), attachFlags(0)
    {
        vftable = RefAttachTechniqueInput_vftable;
    }

    void* pActor;            // 20
    void* pTarget;           // 28
    void* pAttachFX;         // 30
    uint32_t attachFlags;    // 38
};

struct LocalRefAttachTechniqueInput : RefAttachTechniqueData
{
    LocalBSFixedString attachName;    // 40
};

struct BGSLoadGameSubBuffer
{
    BGSLoadGameSubBuffer() : buffer(0) {}

    char* buffer;
};

struct LocalReferenceEffect
{
    LocalReferenceEffect(ReferenceEffectController& arController) { ReferenceEffect_ctor_ReferenceEffectController(this, &arController); }

    void** vftable;                       // 00
    uint8_t referenceEffectData[0x40];    // 08
};

struct LocalSimpleAnimationGraphManagerHolder
{
    LocalSimpleAnimationGraphManagerHolder() { SimpleAnimationGraphManagerHolder_ctor(this); }

    void** vftable;          // 00
    void* graphManager;      // 08
    void* loadingGraph;      // 10
};

struct LocalBSTEventSink
{
    void** vftable;
};

struct ModelReferenceEffectBases : LocalReferenceEffect, LocalSimpleAnimationGraphManagerHolder, LocalBSTEventSink
{
    ModelReferenceEffectBases(ReferenceEffectController& arController) : LocalReferenceEffect(arController)
    {
        LocalReferenceEffect::vftable = ModelReferenceEffect_vftable_ReferenceEffect;
        LocalSimpleAnimationGraphManagerHolder::vftable = ModelReferenceEffect_vftable_SimpleAnimationGraphManagerHolder;
        LocalBSTEventSink::vftable = ModelReferenceEffect_vftable_BSTEventSink;
    }
};

struct LocalModelReferenceEffect : ModelReferenceEffectBases
{
    LocalModelReferenceEffect(ReferenceEffectController& arController);

    LocalRefAttachTechniqueInput HitEffectArtData; // 68
    BGSLoadGameSubBuffer LoadedDataSubBuffer; // B0
    BGSArtObject* pArtObject;                 // B8
    NiPointer<void> spCloneTask;              // C0
    NiPointer<void> spArtObject3D;            // C8
    unsigned int uiFlags;                               // D0
};

LocalModelReferenceEffect::LocalModelReferenceEffect(ReferenceEffectController& arController) : ModelReferenceEffectBases(arController), uiFlags(0)
{
    pArtObject = arController.GetArtObject();
}
}   // namespace ns_ModelReferenceEffect_ctor_ReferenceEffectController

// @f4 0x140c74ae0
namespace ns_ModelReferenceEffect_Get3D {
struct Obj {
    char m_pad_0x0[0xc8];
    void* m_value;
};

void* ModelReferenceEffect_Get3D(Obj* self) { return self->m_value; }
}   // namespace ns_ModelReferenceEffect_Get3D

// @f4 0x140c74c00
#pragma push_macro("RESERVED_VIRTUAL")
namespace ns_ModelReferenceEffect_Update {
// src: PC_PDB_2019 for symbol names, with reasoned names for the partial layouts.
class BSFixedString {
public:
    explicit BSFixedString(const char* text) throw();
    ~BSFixedString() throw();

private:
    const char* text;
};

class NiObjectNET {};
class NiAVObject : public NiObjectNET {};
class TESFile;
class TESObjectCELL;
class BSAnimationGraphManager;
struct BSAnimationGraphEvent;
class BGSArtObject;
class BGSArtObjectCloneTask;

// src: RTTI class names. Unused virtual slots are reserved in these partial declarations.
#define RESERVED_VIRTUAL(slot) virtual void ReservedVirtual##slot();

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

private:
    long refCount;
};

class TESForm {
    RESERVED_VIRTUAL(000) RESERVED_VIRTUAL(001) RESERVED_VIRTUAL(002) RESERVED_VIRTUAL(003) RESERVED_VIRTUAL(004)
    RESERVED_VIRTUAL(005) RESERVED_VIRTUAL(006) RESERVED_VIRTUAL(007) RESERVED_VIRTUAL(008) RESERVED_VIRTUAL(009)
    RESERVED_VIRTUAL(010) RESERVED_VIRTUAL(011) RESERVED_VIRTUAL(012) RESERVED_VIRTUAL(013) RESERVED_VIRTUAL(014)
    RESERVED_VIRTUAL(015) RESERVED_VIRTUAL(016) RESERVED_VIRTUAL(017) RESERVED_VIRTUAL(018) RESERVED_VIRTUAL(019)
    RESERVED_VIRTUAL(020) RESERVED_VIRTUAL(021) RESERVED_VIRTUAL(022) RESERVED_VIRTUAL(023) RESERVED_VIRTUAL(024)
    RESERVED_VIRTUAL(025) RESERVED_VIRTUAL(026) RESERVED_VIRTUAL(027) RESERVED_VIRTUAL(028) RESERVED_VIRTUAL(029)
    RESERVED_VIRTUAL(030) RESERVED_VIRTUAL(031) RESERVED_VIRTUAL(032) RESERVED_VIRTUAL(033) RESERVED_VIRTUAL(034)
    RESERVED_VIRTUAL(035) RESERVED_VIRTUAL(036) RESERVED_VIRTUAL(037) RESERVED_VIRTUAL(038) RESERVED_VIRTUAL(039)
    RESERVED_VIRTUAL(040) RESERVED_VIRTUAL(041) RESERVED_VIRTUAL(042) RESERVED_VIRTUAL(043) RESERVED_VIRTUAL(044)
    RESERVED_VIRTUAL(045) RESERVED_VIRTUAL(046) RESERVED_VIRTUAL(047) RESERVED_VIRTUAL(048) RESERVED_VIRTUAL(049)
    RESERVED_VIRTUAL(050) RESERVED_VIRTUAL(051) RESERVED_VIRTUAL(052) RESERVED_VIRTUAL(053) RESERVED_VIRTUAL(054)
    RESERVED_VIRTUAL(055) RESERVED_VIRTUAL(056) RESERVED_VIRTUAL(057) RESERVED_VIRTUAL(058) RESERVED_VIRTUAL(059)
    RESERVED_VIRTUAL(060) RESERVED_VIRTUAL(061) RESERVED_VIRTUAL(062) RESERVED_VIRTUAL(063) RESERVED_VIRTUAL(064)
    RESERVED_VIRTUAL(065) RESERVED_VIRTUAL(066) RESERVED_VIRTUAL(067) RESERVED_VIRTUAL(068) RESERVED_VIRTUAL(069)
    RESERVED_VIRTUAL(070) RESERVED_VIRTUAL(071) RESERVED_VIRTUAL(072) RESERVED_VIRTUAL(073) RESERVED_VIRTUAL(074)
    RESERVED_VIRTUAL(075) RESERVED_VIRTUAL(076) RESERVED_VIRTUAL(077) RESERVED_VIRTUAL(078) RESERVED_VIRTUAL(079)
    RESERVED_VIRTUAL(080) RESERVED_VIRTUAL(081) RESERVED_VIRTUAL(082) RESERVED_VIRTUAL(083)

private:
    void* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
    RESERVED_VIRTUAL(084) RESERVED_VIRTUAL(085) RESERVED_VIRTUAL(086) RESERVED_VIRTUAL(087) RESERVED_VIRTUAL(088)
    RESERVED_VIRTUAL(089) RESERVED_VIRTUAL(090) RESERVED_VIRTUAL(091) RESERVED_VIRTUAL(092) RESERVED_VIRTUAL(093)
    RESERVED_VIRTUAL(094) RESERVED_VIRTUAL(095) RESERVED_VIRTUAL(096) RESERVED_VIRTUAL(097) RESERVED_VIRTUAL(098)
    RESERVED_VIRTUAL(099) RESERVED_VIRTUAL(100) RESERVED_VIRTUAL(101) RESERVED_VIRTUAL(102) RESERVED_VIRTUAL(103)
    RESERVED_VIRTUAL(104) RESERVED_VIRTUAL(105) RESERVED_VIRTUAL(106) RESERVED_VIRTUAL(107) RESERVED_VIRTUAL(108)
    RESERVED_VIRTUAL(109) RESERVED_VIRTUAL(110) RESERVED_VIRTUAL(111) RESERVED_VIRTUAL(112) RESERVED_VIRTUAL(113)
    RESERVED_VIRTUAL(114) RESERVED_VIRTUAL(115) RESERVED_VIRTUAL(116) RESERVED_VIRTUAL(117) RESERVED_VIRTUAL(118)
    RESERVED_VIRTUAL(119) RESERVED_VIRTUAL(120) RESERVED_VIRTUAL(121) RESERVED_VIRTUAL(122) RESERVED_VIRTUAL(123)
    RESERVED_VIRTUAL(124) RESERVED_VIRTUAL(125) RESERVED_VIRTUAL(126) RESERVED_VIRTUAL(127) RESERVED_VIRTUAL(128)
    RESERVED_VIRTUAL(129) RESERVED_VIRTUAL(130) RESERVED_VIRTUAL(131) RESERVED_VIRTUAL(132) RESERVED_VIRTUAL(133)
    RESERVED_VIRTUAL(134) RESERVED_VIRTUAL(135) RESERVED_VIRTUAL(136) RESERVED_VIRTUAL(137) RESERVED_VIRTUAL(138)
    RESERVED_VIRTUAL(139)

public:
    virtual NiAVObject* Get3D() const throw();
};

template <class T>
class NiPointer {
public:
    NiPointer() : object(nullptr) {}
    NiPointer& operator=(NiPointer&& source)
    {
        std::swap(object, source.object);
        return *this;
    }
    ~NiPointer()
    {
        if (object)
            object->DecRefCount();
    }

    T* get() const { return object; }
    T* operator->() const { return object; }

private:
    T* object;
};

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
    unsigned int handle;
};

template <class T, class Handle>
class BSPointerHandle {
    Handle handle;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > Handle;
    static bool GetSmartPointer(Handle& handle, NiPointer<T>& pointer) throw();
};

class ReferenceEffectController {
    RESERVED_VIRTUAL(000) RESERVED_VIRTUAL(001) RESERVED_VIRTUAL(002) RESERVED_VIRTUAL(003) RESERVED_VIRTUAL(004)
    RESERVED_VIRTUAL(005) RESERVED_VIRTUAL(006) RESERVED_VIRTUAL(007) RESERVED_VIRTUAL(008) RESERVED_VIRTUAL(009)
    RESERVED_VIRTUAL(010) RESERVED_VIRTUAL(011) RESERVED_VIRTUAL(012) RESERVED_VIRTUAL(013) RESERVED_VIRTUAL(014)

public:
    virtual NiAVObject* GetAttachRoot() const throw();
};

struct BSAnimationUpdateData {
    float timeDelta;
    void* updateContext;
    void* eventContext;
    unsigned char updateMode;
    bool forceUpdate;
    bool pauseAnimation;
    bool updateGraph;
    bool updateNodes;
    bool dispatchEvents;

    explicit BSAnimationUpdateData(float delta)
        : timeDelta(delta), updateContext(nullptr), eventContext(nullptr), updateMode(0),
          forceUpdate(false), pauseAnimation(false), updateGraph(true),
          updateNodes(true), dispatchEvents(true)
    {}
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& eventName) throw();
    bool UpdateAnimationGraphManager(const BSAnimationUpdateData& data) throw();
};

class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder {
    BSAnimationGraphManager* animationGraphManager;
    BSSpinLock animationGraphManagerLock;
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

class NiControllerSequence {
    RESERVED_VIRTUAL(000) RESERVED_VIRTUAL(001) RESERVED_VIRTUAL(002) RESERVED_VIRTUAL(003) RESERVED_VIRTUAL(004)
    RESERVED_VIRTUAL(005) RESERVED_VIRTUAL(006) RESERVED_VIRTUAL(007) RESERVED_VIRTUAL(008) RESERVED_VIRTUAL(009)
    RESERVED_VIRTUAL(010) RESERVED_VIRTUAL(011) RESERVED_VIRTUAL(012) RESERVED_VIRTUAL(013) RESERVED_VIRTUAL(014)
    RESERVED_VIRTUAL(015) RESERVED_VIRTUAL(016) RESERVED_VIRTUAL(017) RESERVED_VIRTUAL(018) RESERVED_VIRTUAL(019)
    RESERVED_VIRTUAL(020) RESERVED_VIRTUAL(021) RESERVED_VIRTUAL(022) RESERVED_VIRTUAL(023) RESERVED_VIRTUAL(024)
    RESERVED_VIRTUAL(025) RESERVED_VIRTUAL(026) RESERVED_VIRTUAL(027) RESERVED_VIRTUAL(028) RESERVED_VIRTUAL(029)
    RESERVED_VIRTUAL(030) RESERVED_VIRTUAL(031) RESERVED_VIRTUAL(032) RESERVED_VIRTUAL(033) RESERVED_VIRTUAL(034)
    RESERVED_VIRTUAL(035) RESERVED_VIRTUAL(036) RESERVED_VIRTUAL(037) RESERVED_VIRTUAL(038) RESERVED_VIRTUAL(039)

public:
    enum CycleType {
        kLoop,
        kReverse,
        kClamp
    };

    enum AnimState {
        kInactive
    };

    virtual bool Deactivate(float easeOutTime, bool transition) throw();

    unsigned int refCount;
    BSFixedString name;
    unsigned int arraySize;
    unsigned int arrayGrowBy;
    void* interpolators;
    void* interpolatorIDs;
    float weight;
    void* textKeys;
    CycleType cycleType;
    float frequency;
    float lastTime;
    float startTime;
    float stopTime;
    float lastWeightedTime;
    float lastScaledTime;
    void* owner;
    AnimState state;
};

class NiControllerManager {
public:
    static NiControllerManager* GetNiControllerManager(const NiObjectNET* object) throw();
    NiControllerSequence* GetSequenceByName(const BSFixedString& name) throw();
};

class BSTempEffect : public NiRefObject {
    RESERVED_VIRTUAL(002) RESERVED_VIRTUAL(003) RESERVED_VIRTUAL(004)
    RESERVED_VIRTUAL(005) RESERVED_VIRTUAL(006) RESERVED_VIRTUAL(007) RESERVED_VIRTUAL(008) RESERVED_VIRTUAL(009)
    RESERVED_VIRTUAL(010) RESERVED_VIRTUAL(011) RESERVED_VIRTUAL(012) RESERVED_VIRTUAL(013) RESERVED_VIRTUAL(014)
    RESERVED_VIRTUAL(015) RESERVED_VIRTUAL(016) RESERVED_VIRTUAL(017) RESERVED_VIRTUAL(018) RESERVED_VIRTUAL(019)
    RESERVED_VIRTUAL(020) RESERVED_VIRTUAL(021) RESERVED_VIRTUAL(022) RESERVED_VIRTUAL(023) RESERVED_VIRTUAL(024)
    RESERVED_VIRTUAL(025) RESERVED_VIRTUAL(026) RESERVED_VIRTUAL(027) RESERVED_VIRTUAL(028) RESERVED_VIRTUAL(029)
    RESERVED_VIRTUAL(030) RESERVED_VIRTUAL(031) RESERVED_VIRTUAL(032) RESERVED_VIRTUAL(033) RESERVED_VIRTUAL(034)
    RESERVED_VIRTUAL(035) RESERVED_VIRTUAL(036) RESERVED_VIRTUAL(037) RESERVED_VIRTUAL(038) RESERVED_VIRTUAL(039)
    RESERVED_VIRTUAL(040) RESERVED_VIRTUAL(041) RESERVED_VIRTUAL(042)

public:
    virtual bool Update(float timeDelta) throw();

private:
    RESERVED_VIRTUAL(044) RESERVED_VIRTUAL(045) RESERVED_VIRTUAL(046) RESERVED_VIRTUAL(047) RESERVED_VIRTUAL(048)
    RESERVED_VIRTUAL(049) RESERVED_VIRTUAL(050) RESERVED_VIRTUAL(051)

protected:
    float lifetime;
    TESObjectCELL* cell;
    float age;
    bool initialized;
    unsigned int effectID;
};

class ReferenceEffect : public BSTempEffect {
    RESERVED_VIRTUAL(052) RESERVED_VIRTUAL(053) RESERVED_VIRTUAL(054) RESERVED_VIRTUAL(055) RESERVED_VIRTUAL(056)
    RESERVED_VIRTUAL(057) RESERVED_VIRTUAL(058) RESERVED_VIRTUAL(059) RESERVED_VIRTUAL(060) RESERVED_VIRTUAL(061)
    RESERVED_VIRTUAL(062) RESERVED_VIRTUAL(063)

public:
    bool Update(float timeDelta) throw() override;
    bool CheckAge() const throw();
    virtual void UpdatePosition() throw();

protected:
    ReferenceEffectController* controller;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::Handle target;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::Handle aimAtTarget;
    bool finished;
};

struct NiMatrix3 {
    NiPoint3 xAxis;
    NiPoint3 yAxis;
    NiPoint3 zAxis;
};

struct RefAttachTechniqueInput {
    virtual ~RefAttachTechniqueInput();

    NiMatrix3 rotation;
    NiPoint3 translation;
    NiAVObject* attachRoot;
    NiAVObject* attachObject;
};

class BGSSaveFormBuffer;

class BGSLoadGameSubBuffer {
    BGSSaveFormBuffer* buffer;
};

// src: PC_PDB_2019 0x140c74c00
class ModelReferenceEffect : public ReferenceEffect,
                             public SimpleAnimationGraphManagerHolder,
                             public BSTEventSink<BSAnimationGraphEvent> {
public:
    virtual ~ModelReferenceEffect();
    bool Update(float afTimeDelta) throw() override;

protected:
    bool CheckArtReady() throw();

private:
    RefAttachTechniqueInput HitEffectArtData;
    BGSLoadGameSubBuffer LoadedDataSubBuffer;
    BGSArtObject* pArtObject;
    NiPointer<BGSArtObjectCloneTask> spCloneTask;
    NiPointer<NiAVObject> spArtObject3D;
    enum FlagBit {
        kSentStopEvent = 2,
        kArtFinished
    };

    bool IsFlagSet(FlagBit bit) const { return (uiFlags >> bit) & 1u; }
    void SetFlag(FlagBit bit) { uiFlags |= 1u << bit; }

    unsigned int uiFlags;
};

#undef RESERVED_VIRTUAL

extern SettingT<GameSettingCollection> fModelReferenceEffectMaxWaitTime;
extern const BSFixedString FixedStrings_strStopEffect;

// The hit-effect sequence name is initialized on its first use.
extern BSFixedString name_ModelReferenceEffect_2;
extern unsigned int S20_ModelReferenceEffect;
void atexit_ModelReferenceEffect_Update_name();

// src: PC_PDB_2019 0x140c74c00
bool ModelReferenceEffect::Update(float afTimeDelta) throw()
{
    NiPointer<TESObjectREFR> sptarget;
    {
        NiPointer<TESObjectREFR> resolvedTarget;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(target, resolvedTarget);
        sptarget = std::move(resolvedTarget);
    }
    const bool hasAttachRoot = (sptarget.get() && sptarget->Get3D()) ||
                               (controller && controller->GetAttachRoot());

    if (uiFlags &&
        (!sptarget.get() || !hasAttachRoot))
        return false;

    if (!CheckArtReady())
        return true;

    if (!ReferenceEffect::Update(afTimeDelta))
        return false;

    finished = CheckAge() || !controller;
    bool keepUpdating = true;

    if (spArtObject3D.get()) {
        UpdatePosition();
        BSAnimationUpdateData updateData(afTimeDelta);
        if (!UpdateAnimationGraphManager(updateData)) {
            NiControllerManager* manager =
                NiControllerManager::GetNiControllerManager(spArtObject3D.get());
            if (manager) {
                const unsigned int nameInitialized = 1;
                if (!(S20_ModelReferenceEffect & nameInitialized)) {
                    const char* sequenceName = "SpecialIdle_HitEffect";
                    S20_ModelReferenceEffect |= nameInitialized;
                    new (&name_ModelReferenceEffect_2) BSFixedString(sequenceName);
                    atexit(atexit_ModelReferenceEffect_Update_name);
                }

                NiControllerSequence* sequence = manager->GetSequenceByName(name_ModelReferenceEffect_2);
                if (sequence && !(sequence->startTime >= sequence->stopTime) &&
                    sequence->state != NiControllerSequence::kInactive &&
                    (sequence->cycleType == NiControllerSequence::kClamp || finished)) {
                    finished = true;
                    sequence->Deactivate(0.0f, false);
                    lifetime = age;
                }
            }
        }
    }

    if (finished && (CheckAge() || !controller)) {
        if (!IsFlagSet(kSentStopEvent)) {
            if (NotifyAnimationGraphImpl(FixedStrings_strStopEffect)) {
                const float stopTime = age;
                SetFlag(kSentStopEvent);
                lifetime = stopTime;
            } else {
                SetFlag(kArtFinished);
            }
        } else if (!(fModelReferenceEffectMaxWaitTime.uValue.f + lifetime >= age)) {
            SetFlag(kArtFinished);
        }

        if (IsFlagSet(kArtFinished))
            keepUpdating = false;
    }
    return keepUpdating;
}
}   // namespace ns_ModelReferenceEffect_Update
#pragma pop_macro("RESERVED_VIRTUAL")

// @f4 0x140c757c0
namespace ns_ModelReferenceEffect_UpdateParentCell {
// Updates the parent cell as any reference effect does, unless bit 0 of the byte at +0xD0 is set.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (NiAVObject)
class NiAVObject;

// src: RTTI (NiObject)
// src: RTTI (ReferenceEffect; base BSTempEffect)
class ReferenceEffect : public NiObject
{
public:
    void UpdateParentCell(NiAVObject* root);   // the reference effect's own update
};

// src: RTTI (ModelReferenceEffect)
class ModelReferenceEffect : public ReferenceEffect
{
public:
    void UpdateParentCell(NiAVObject* root);

    unsigned char unknown010[0xC0];
    uint8_t unknown0D0;   // 0D0
};

void ModelReferenceEffect::UpdateParentCell(NiAVObject* root)
{
    if (!(unknown0D0 & 1))
        ReferenceEffect::UpdateParentCell(root);
}
}   // namespace ns_ModelReferenceEffect_UpdateParentCell

// @f4 0x140c757e0
namespace ns_ModelReferenceEffect_GetAttachRoot {
// The root to attach to: the object at +0x78 when there is one, otherwise the reference effect's own.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (NiAVObject)
class NiAVObject;

// src: RTTI (NiObject)
// src: RTTI (ReferenceEffect; base BSTempEffect)
class ReferenceEffect : public NiObject
{
public:
    NiAVObject* GetAttachRoot();   // the reference effect's own root
};

// src: RTTI (ModelReferenceEffect)
class ModelReferenceEffect : public ReferenceEffect
{
public:
    NiAVObject* GetAttachRoot();

    unsigned char unknown010[0x68];
    NiAVObject* unknown078;   // 078
};

NiAVObject* ModelReferenceEffect::GetAttachRoot()
{
    if (unknown078)
        return unknown078;
    return ReferenceEffect::GetAttachRoot();
}
}   // namespace ns_ModelReferenceEffect_GetAttachRoot

// @f4 0x140c75800
namespace ns_ModelReferenceEffect_SaveGame {
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: PC_PDB_2019
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// src: PC_PDB_2019
class NiControllerManager;
class BGSSaveGameBuffer;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    static void SaveControllerManager(NiControllerManager* apManager, BGSSaveGameBuffer* apSaveGameBuffer, float afTime);
};

class HandleManager;

// src: PC_PDB_2019 (NiPointer<T>; released explicitly here)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: symbol map (BSPointerHandleManagerInterface<T, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPointer);
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: reasoned name (a looked-up pointer that holds one handle reference)
template <class T>
struct HandlePointer
{
    T* m_pointer;
};

// src: reasoned name (resolves a handle to a counted pointer)
template <class T>
inline HandlePointer<T> LookupHandle(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle)
{
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > handle = arHandle;
    NiPointer<T> sppointer;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, sppointer);
    HandlePointer<T> result;
    result.m_pointer = sppointer.m_pObject;
    return result;
}

// src: PC_PDB_2019
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* apForm, uint32_t auiFlags);
    uint8_t GetVersion() const;
    uint32_t StartVariableSizedValue();
    void SaveVariableSizedValue(uint32_t auiSize, uint32_t auiPosition);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiFlags);

    // writes count copies of a value; values wider than 8 bytes go through SaveDataEndian
    template <class T>
    void Write(const T& aValue, uint32_t auiCount = 1)
    {
        for (uint32_t i = 0; i < auiCount; ++i) {
            if (sizeof(T) > 8) {
                SaveDataEndian(&aValue, sizeof(T), sizeof(T), 0);
            } else {
                const T copy = aValue;
                const uint32_t uiSize = m_size + sizeof(T);
                if (uiSize > m_capacity)
                    ExpandBuffer(uiSize);
                *(T*)(m_buffer + m_size) = copy;
                m_size = uiSize;
            }
        }
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

class NiAVObject;
class NiObjectNET;
class BGSArtObject;

// src: PC_PDB_2019
class NiControllerManager
{
public:
    static NiControllerManager* GetNiControllerManager(const NiObjectNET* apObject);
};

// src: PC_PDB_2019 (NiPointer<NiAVObject>)
struct NiAVObjectPointer
{
    NiAVObject* m_pObject;
};

// src: PC_PDB_2019
class BGSSaveLoadGame
{
public:
    // src: reasoned name (flag bit 2 of the save/load manager)
    bool GetSaveAnimationGraphs() const { return (m_flags >> 2) & 1; }

    uint8_t pad000[0x360];
    uint32_t m_flags;       // 360
};

extern BGSSaveLoadGame* pSaveLoadGame;  // the save/load manager

// src: PC_PDB_2019
class IAnimationStreamWrite
{
public:
    virtual ~IAnimationStreamWrite() {}
};

// src: PC_PDB_2019
class AnimationStreamSaveGame : public IAnimationStreamWrite
{
public:
    AnimationStreamSaveGame(BGSSaveGameBuffer* apSaveGameBuffer) : pSaveGameBuffer(apSaveGameBuffer) {}
    virtual ~AnimationStreamSaveGame();

    BGSSaveGameBuffer* pSaveGameBuffer;     // 08
};

// src: PC_PDB_2019
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();

    bool SaveAnimationGraphManager(IAnimationStreamWrite& arStream, bool abSaveAll) const;
};

// src: PC_PDB_2019
class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder
{
public:
    uint8_t pad08[0x18 - 0x08];
};

// src: PC_PDB_2019 (BSTEventSink<BSAnimationGraphEvent>)
class AnimationGraphEventSink
{
public:
    virtual ~AnimationGraphEventSink();
};

// src: PC_PDB_2019 (vtable slots from the code)
class BSTempEffect
{
public:
    virtual ~BSTempEffect();
    virtual void vt01();
    virtual void vt02();
    virtual void vt03();
    virtual void vt04();
    virtual void vt05();
    virtual void vt06();
    virtual void vt07();
    virtual void vt08();
    virtual void vt09();
    virtual void vt10();
    virtual void vt11();
    virtual void vt12();
    virtual void vt13();
    virtual void vt14();
    virtual void vt15();
    virtual void vt16();
    virtual void vt17();
    virtual void vt18();
    virtual void vt19();
    virtual void vt20();
    virtual void vt21();
    virtual void vt22();
    virtual void vt23();
    virtual void vt24();
    virtual void vt25();
    virtual void vt26();
    virtual void vt27();
    virtual void vt28();
    virtual void vt29();
    virtual void vt30();
    virtual void vt31();
    virtual void vt32();
    virtual void vt33();
    virtual void vt34();
    virtual void vt35();
    virtual void vt36();
    virtual void vt37();
    virtual void vt38();
    virtual void vt39();
    virtual void vt40();
    virtual void vt41();
    virtual void vt42();
    virtual void vt43();
    virtual void vt44();
    virtual void vt45();
    virtual void vt46();
    virtual void vt47();
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);    // slot 48

    uint8_t pad08[0x30 - 0x08];
};

// src: PC_PDB_2019
class ReferenceEffect : public BSTempEffect
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);

    uint8_t pad30[0x48 - 0x30];
};

// src: PC_PDB_2019
class ModelReferenceEffect : public ReferenceEffect, public SimpleAnimationGraphManagerHolder, public AnimationGraphEventSink
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);

    uint8_t HitEffectArtData[0xb0 - 0x68];      // 68 RefAttachTechniqueInput
    void* LoadedDataSubBuffer;                  // b0 BGSLoadGameSubBuffer
    BGSArtObject* pArtObject;                   // b8
    void* spCloneTask;                          // c0 NiPointer<BGSArtObjectCloneTask>
    NiAVObjectPointer spArtObject3D;            // c8
    uint32_t uiFlags;                           // d0
};

// src: PC_PDB_2019 0x140c75800
void ModelReferenceEffect::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    ReferenceEffect::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveFormID((const TESForm*)pArtObject, 0);
    NiControllerManager* pmanager = NiControllerManager::GetNiControllerManager((const NiObjectNET*)spArtObject3D.m_pObject);
    if (apSaveGameBuffer) {
        __declspec(align(8)) char saveStreamStorage[sizeof(AnimationStreamSaveGame)];
        AnimationStreamSaveGame* saveStream = new (saveStreamStorage) AnimationStreamSaveGame(apSaveGameBuffer);
        const uint8_t ucversion = apSaveGameBuffer->GetVersion();
        apSaveGameBuffer->Write(ucversion);
        const uint32_t uistart = apSaveGameBuffer->StartVariableSizedValue();
        const uint32_t uiposition = apSaveGameBuffer->m_size;
        if (!SaveAnimationGraphManager(*saveStream, pSaveLoadGame->GetSaveAnimationGraphs()))
            TESObjectREFR::SaveControllerManager(pmanager, apSaveGameBuffer, -1.0f);
        apSaveGameBuffer->SaveVariableSizedValue(apSaveGameBuffer->m_size - uiposition, uistart);
        saveStream->AnimationStreamSaveGame::~AnimationStreamSaveGame();
    }
    const uint32_t uisaveFlags = uiFlags & ~0x10;
    apSaveGameBuffer->Write(uisaveFlags);
}
}   // namespace ns_ModelReferenceEffect_SaveGame

// @f4 0x140c75a80
namespace ns_ModelReferenceEffect_ProcessEvent {
extern "C" void* FixedStrings_strEndAnim;

struct ModelReferenceEffect_ProcessEvent_Sub {
    void** vtable;
};

struct ModelReferenceEffect_ProcessEvent_Obj {
    uint8_t unk00[0x70];
    uint32_t flags;
};

extern "C" int32_t ModelReferenceEffect_ProcessEvent(ModelReferenceEffect_ProcessEvent_Obj* self, uint8_t* param)
{
    ModelReferenceEffect_ProcessEvent_Sub* sub = *reinterpret_cast<ModelReferenceEffect_ProcessEvent_Sub**>(reinterpret_cast<uint8_t*>(self) - 0x30);
    if (sub != nullptr) {
        void** vtable = sub->vtable;
        typedef void (*Fn)(ModelReferenceEffect_ProcessEvent_Sub*, uint8_t*);
        Fn fn = reinterpret_cast<Fn>(vtable[1]);
        fn(sub, param + 8);
    }
    if (*reinterpret_cast<void**>(param + 8) == FixedStrings_strEndAnim) {
        self->flags |= 8;
    }
    return 0;
}
}   // namespace ns_ModelReferenceEffect_ProcessEvent

// @f4 0x140c75ad0
namespace ns_ModelReferenceEffect_GetAttached {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskDwordAtD0By1(const uint32_t* fields) {
    return static_cast<uint32_t>(fields[52]) & 0x1;
}
}   // namespace ns_ModelReferenceEffect_GetAttached

// @f4 0x140c75ae0
namespace ns_ModelReferenceEffect_DetachImpl {
class NiNode;

class NiAVObject : public NiRefObject
{
public:
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void DetachChild(NiAVObject* apChild);

    void* pad10[3];
    NiNode* m_pkParent;   // 0x28
};

class NiNode : public NiAVObject
{
};

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

class IOTask
{
public:
    virtual ~IOTask();

    void IncRefCount() { _InterlockedIncrement(&iRefCount); }
    unsigned int DecRefCount()
    {
        unsigned int uiCount = _InterlockedDecrement(&iRefCount);
        if (!uiCount)
            delete this;
        return uiCount;
    }

    void* pad08[5];
    long iRefCount;   // 0x30
};

class BGSArtObjectCloneTask : public IOTask
{
};

class IOManager
{
public:
    bool TryCancelTask(IOTask* apTask, void* apUserData);
};

extern IOManager* pIOManager_2;

class Actor
{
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
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk4A();
    virtual void Unk4B();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void Unk4E();
    virtual void Unk4F();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk5A();
    virtual void Unk5B();
    virtual void Unk5C();
    virtual void Unk5D();
    virtual void Unk5E();
    virtual void Unk5F();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    virtual void Unk69();
    virtual void Unk6A();
    virtual void Unk6B();
    virtual void Unk6C();
    virtual void Unk6D();
    virtual void Unk6E();
    virtual void Unk6F();
    virtual void Unk70();
    virtual void Unk71();
    virtual void Unk72();
    virtual void Unk73();
    virtual void Unk74();
    virtual void Unk75();
    virtual void Unk76();
    virtual void Unk77();
    virtual void Unk78();
    virtual void Unk79();
    virtual void Unk7A();
    virtual void Unk7B();
    virtual void Unk7C();
    virtual void Unk7D();
    virtual void Unk7E();
    virtual void Unk7F();
    virtual void Unk80();
    virtual void Unk81();
    virtual void Unk82();
    virtual void Unk83();
    virtual void Unk84();
    virtual void Unk85();
    virtual void Unk86();
    virtual void Unk87();
    virtual void Unk88();
    virtual void Unk89();
    virtual void Unk8A();
    virtual void Unk8B();
    virtual void Unk8C();
    virtual void Unk8D();
    virtual void Unk8E();
    virtual void Unk8F();
    virtual void Unk90();
    virtual void Unk91();
    virtual void Unk92();
    virtual void Unk93();
    virtual void Unk94();
    virtual void Unk95();
    virtual void Unk96();
    virtual void Unk97();
    virtual void Unk98();
    virtual void Unk99();
    virtual void Unk9A();
    virtual void Unk9B();
    virtual void Unk9C();
    virtual void Unk9D();
    virtual void Unk9E();
    virtual void Unk9F();
    virtual void Unk_A0();
};

struct RefAttachTechniqueInput
{
    virtual ~RefAttachTechniqueInput();
    virtual void Clear();

    void* pad08[8];
};

class BGSAttachTechniques
{
public:
    static bool DetachItem(RefAttachTechniqueInput& arInput);
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();

protected:
    void ClearAnimationGraphManager();
};

class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder
{
protected:
    void ClearAnimationLoadingTask();

    void* pad08[2];
};

class BGSLoadGameSubBuffer
{
public:
    char* pBuffer;
};

class BGSArtObject;

class ReferenceEffect
{
public:
    virtual ~ReferenceEffect();

    Actor* GetTargetActor();

    void* pad08[8];
};

class ModelReferenceEffect : public ReferenceEffect, public SimpleAnimationGraphManagerHolder
{
protected:
    virtual void DetachImpl();

    void* pad60;
    RefAttachTechniqueInput HitEffectArtData;           // 0x68
    BGSLoadGameSubBuffer LoadedDataSubBuffer;           // 0xb0
    BGSArtObject* pArtObject;                           // 0xb8
    NiPointer<BGSArtObjectCloneTask> spCloneTask;       // 0xc0
    NiPointer<NiAVObject> spArtObject3D;                // 0xc8
    unsigned int uiFlags;                               // 0xd0
};

// src: PC_PDB_2019 0x140c75ae0
void ModelReferenceEffect::DetachImpl()
{
    ClearAnimationLoadingTask();
    ClearAnimationGraphManager();

    if (spCloneTask)
        pIOManager_2->TryCancelTask(spCloneTask, 0);
    spCloneTask = 0;

    if (spArtObject3D)
    {
        if (uiFlags & 1)
        {
            BGSAttachTechniques::DetachItem(HitEffectArtData);
            HitEffectArtData.Clear();
            Actor* pActor = GetTargetActor();
            if (pActor)
                pActor->Unk_A0();
        }
        else if (spArtObject3D->m_pkParent)
        {
            spArtObject3D->m_pkParent->DetachChild(spArtObject3D);
        }
        spArtObject3D = 0;
    }

    char* pBuffer = LoadedDataSubBuffer.pBuffer;
    MemoryManager::Instance().Deallocate(pBuffer, false);
    LoadedDataSubBuffer.pBuffer = 0;
}
}   // namespace ns_ModelReferenceEffect_DetachImpl

// @f4 0x140c75e30
namespace ns_ModelReferenceEffect_DetachHitEffectArt {
extern "C" void BGSAttachTechniques_DetachItem(void* self);
extern "C" void* ReferenceEffect_GetTargetActor(void* self);

struct Sub {
    void* vtable;
};

struct Obj {
    uint8_t unk00[0x68];
    Sub sub68;
};

extern "C" void ModelReferenceEffect_DetachHitEffectArt(Obj* self)
{
    BGSAttachTechniques_DetachItem(&self->sub68);
    Sub* sub = &self->sub68;
    void** vtbl = reinterpret_cast<void**>(sub->vtable);
    reinterpret_cast<void(*)(Sub*)>(vtbl[1])(sub);
    void* result = ReferenceEffect_GetTargetActor(self);
    if (result != nullptr) {
        void** rvtbl = *reinterpret_cast<void***>(result);
        reinterpret_cast<void(*)(void*)>(rvtbl[0xA0])(result);
    }
}
}   // namespace ns_ModelReferenceEffect_DetachHitEffectArt

// @f4 0x140c75e80
namespace ns_ModelReferenceEffect_SwitchFirstThirdPerson {
class TargetItem;

// Object returned by the actor's slot 178 query.
class TargetSource
{
public:
    virtual ~TargetSource();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual TargetItem* GetItem();
};

// Actor stand-in: only slot 178 is used here.
class Actor
{
public:
    virtual ~Actor();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk4A();
    virtual void Unk4B();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void Unk4E();
    virtual void Unk4F();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk5A();
    virtual void Unk5B();
    virtual void Unk5C();
    virtual void Unk5D();
    virtual void Unk5E();
    virtual void Unk5F();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    virtual void Unk69();
    virtual void Unk6A();
    virtual void Unk6B();
    virtual void Unk6C();
    virtual void Unk6D();
    virtual void Unk6E();
    virtual void Unk6F();
    virtual void Unk70();
    virtual void Unk71();
    virtual void Unk72();
    virtual void Unk73();
    virtual void Unk74();
    virtual void Unk75();
    virtual void Unk76();
    virtual void Unk77();
    virtual void Unk78();
    virtual void Unk79();
    virtual void Unk7A();
    virtual void Unk7B();
    virtual void Unk7C();
    virtual void Unk7D();
    virtual void Unk7E();
    virtual void Unk7F();
    virtual void Unk80();
    virtual void Unk81();
    virtual void Unk82();
    virtual void Unk83();
    virtual void Unk84();
    virtual void Unk85();
    virtual void Unk86();
    virtual void Unk87();
    virtual void Unk88();
    virtual void Unk89();
    virtual void Unk8A();
    virtual void Unk8B();
    virtual void Unk8C();
    virtual void Unk8D();
    virtual void Unk8E();
    virtual void Unk8F();
    virtual void Unk90();
    virtual void Unk91();
    virtual void Unk92();
    virtual void Unk93();
    virtual void Unk94();
    virtual void Unk95();
    virtual void Unk96();
    virtual void Unk97();
    virtual void Unk98();
    virtual void Unk99();
    virtual void Unk9A();
    virtual void Unk9B();
    virtual void Unk9C();
    virtual void Unk9D();
    virtual void Unk9E();
    virtual void Unk9F();
    virtual void UnkA0();
    virtual void UnkA1();
    virtual void UnkA2();
    virtual void UnkA3();
    virtual void UnkA4();
    virtual void UnkA5();
    virtual void UnkA6();
    virtual void UnkA7();
    virtual void UnkA8();
    virtual void UnkA9();
    virtual void UnkAA();
    virtual void UnkAB();
    virtual void UnkAC();
    virtual void UnkAD();
    virtual void UnkAE();
    virtual void UnkAF();
    virtual void UnkB0();
    virtual void UnkB1();
    virtual TargetSource* Unk178();
};

// Listener notified with the stored data and the new item.
class TargetListener
{
public:
    virtual ~TargetListener();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Notify(void* data, TargetItem* item);
};

struct TargetSlot
{
    const void* const* vtable;
    void* data;

    void BSAttachTechniques_AttachTechniqueInput_SetRoot(TargetItem* item);
};

extern Actor* TESObjectREFR_pPlayerRefr;

struct TargetTracker
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    TargetListener* listener;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    TargetSlot slot;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    uint8_t flags;

    Actor* ReferenceEffect_GetTargetActor();
    void ModelReferenceEffect_DetachHitEffectArt();
    void ModelReferenceEffect_AttachHitEffectArt();
    void ModelReferenceEffect_SwitchFirstThirdPerson();
};

// Refreshes the tracked item when the owner actor is the global actor and tells the listener.
void TargetTracker::ModelReferenceEffect_SwitchFirstThirdPerson()
{
    if ((flags & 1) && listener)
    {
        Actor* actor = ReferenceEffect_GetTargetActor();
        if (actor && actor == TESObjectREFR_pPlayerRefr)
        {
            void* data = slot.data;
            ModelReferenceEffect_DetachHitEffectArt();
            TargetItem* item = actor->Unk178()->GetItem();
            slot.BSAttachTechniques_AttachTechniqueInput_SetRoot(item);
            ModelReferenceEffect_AttachHitEffectArt();
            listener->Notify(data, item);
        }
    }
}
}   // namespace ns_ModelReferenceEffect_SwitchFirstThirdPerson

// @f4 0x140c76270
namespace ns_ModelReferenceEffect_PostChangeAnimationManager {
// src: modding community (NiRefObject-style reference count at +8; slot 0 the scalar deleting destructor)
class ModelReferenceNode {
public:
    virtual void DeletingDestructor(uint32_t flags);  // slot 0 (1 frees the memory)

    volatile long refCount;  // 08
};

// src: modding community (an NiPointer to a node, released by hand)
struct ModelReferenceNodePointer {
    ModelReferenceNode* object;

    void Release() throw()
    {
        ModelReferenceNode* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeletingDestructor(1);
        }
    }
};

// src: reasoned layout from this function: the model's interface at +0x48 (slot 4 fills the node)
class ModelReferenceInterface {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual bool v04(ModelReferenceNodePointer* node);
};

// src: reasoned layout from this function: the model the effect refers to
struct ModelReferenceModel {
    uint8_t unk00[0x48];
    ModelReferenceInterface node;   // 48
};

class ModelReferenceEffectBase;
ModelReferenceModel* ReferenceEffect_GetTargetActor(ModelReferenceEffectBase* effect) throw();               // the effect's model
void BSAnimationGraphManager_AddDependentManager(ModelReferenceNode* node, void** first, bool flag) throw();              // applies the first value
void BSAnimationGraphManager_RemoveDependentManager(ModelReferenceNode* node, void** second) throw();                        // applies the second value

// src: RTTI (slot 13 of ModelReferenceEffect's vtable for its base at +0x48); the function's name is not known. Gets
// the model's node and applies each value that is set to it.
void ModelReferenceEffect_PostChangeAnimationManager(void* base, void** first, void** second)
{
    ModelReferenceNodePointer node;
    node.object = 0;
    ModelReferenceModel* model = ReferenceEffect_GetTargetActor(reinterpret_cast<ModelReferenceEffectBase*>(reinterpret_cast<char*>(base) - 0x48));
    if (model && model->node.v04(&node)) {
        if (*first) {
            BSAnimationGraphManager_AddDependentManager(node.object, first, true);
        }
        if (*second) {
            BSAnimationGraphManager_RemoveDependentManager(node.object, second);
        }
    }
    node.Release();
}
}   // namespace ns_ModelReferenceEffect_PostChangeAnimationManager

// @f4 0x140c76440
namespace ns_ModelReferenceEffect_SetupAnimEventSinks {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object3* m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x24];
    unsigned char m28; // +0x28
};

struct Object3
{
    uint8_t pad0[0x68];
    unsigned char m68; // +0x68
};

struct Object4
{
    uint8_t pad0[0x38];
    unsigned char m38; // +0x38
};

struct Object5
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(void*, void*);
void* BSTEventSource_BSAnimationGraphEvent_RegisterSink(void*, void*);

bool ModelReferenceEffect_SetupAnimEventSinks(Object2* apArg1, Object* apArg2)
{
    Object4* tmp;
    int tmp2;
    if (apArg2->m0 != 0)
    {
        void* value;
        if (((uint8_t*)apArg1 - 0x48) != 0)
        {
            value = &((Object2*)((uint8_t*)apArg1 - 0x10))->m28;
        }
        else
        {
            value = 0;
        }
        BSTEventSource_BSAnimationGraphEvent_RegisterSink(&apArg2->m0->m68, value);
        tmp2 = ((Object2*)((uint8_t*)apArg1 - 0x10))->m0;
        tmp = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&tmp2, &tmp);
        void* value10 = tmp;
        if (tmp != 0)
        {
            Object5* value5 = (Object5*)tmp;
            BSTEventSource_BSAnimationGraphEvent_RegisterSink(&apArg2->m0->m68, &tmp->m38);
            Object6* sub = (Object6*)&value5->m20;
            long result4 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
            if (((result4 - 1) & 0x3ff) == 0)
            {
                sub->vf1();
            }
            value10 = value5;
        }
        return true;
    }
    return false;
}
}   // namespace ns_ModelReferenceEffect_SetupAnimEventSinks

// @f4 0x140c764f0
namespace ns_ModelReferenceEffect_RestoreLoadedAnimationData {
struct LoadBuffer {
    void** vtbl;
    uint8_t unk08[0x20];
};

struct SubObject {
    uint8_t unk00[0x28];
};

struct StreamObject {
    void** vtbl;
    LoadBuffer* buffer;
};

struct Locals {
    StreamObject stream;
    LoadBuffer buffer;
    SubObject sub;
};

struct Owner {
    uint8_t unk00[0x48];
    void* stream;
    uint8_t unk50[0x60];
    void* buffer;
    uint8_t unkb8[0x10];
    void* fallback;
};

extern "C" {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern float real_bf800000;
extern void* BGSLoadFormBuffer_vftable[];
extern void* AnimationStreamLoadGame_vftable[];
}

void MemoryManager_UpdateInitState(void* allocator, void* state);
void BGSLoadGameBuffer_ctor(LoadBuffer* buffer);
void BGSLoadFormData_ctor(SubObject* sub);
void BGSLoadGameSubBuffer_CreateLoadFormData(void** slot, LoadBuffer* buffer, int flags);
bool IAnimationGraphManagerHolder_LoadAnimationGraphManager(void* stream, StreamObject* source);
void* NiControllerManager_GetNiControllerManager(void* handle);
void TESObjectREFR_LoadControllerManager(void* obj, LoadBuffer* buffer, float value);
void AnimationStreamLoadGame_dtor(StreamObject* stream);
void BGSLoadGameBuffer_dtor(LoadBuffer* buffer);

void ModelReferenceEffect_RestoreLoadedAnimationData(Owner* owner)
{
    void** bufferSlot = &owner->buffer;

    if (*bufferSlot != 0) {
        Locals locals;
        BGSLoadGameBuffer_ctor(&locals.buffer);
        BGSLoadFormData_ctor(&locals.sub);
        locals.buffer.vtbl = BGSLoadFormBuffer_vftable;
        BGSLoadGameSubBuffer_CreateLoadFormData(bufferSlot, &locals.buffer, 0);

        locals.stream.vtbl = AnimationStreamLoadGame_vftable;
        locals.stream.buffer = &locals.buffer;
        if (!IAnimationGraphManagerHolder_LoadAnimationGraphManager(&owner->stream, &locals.stream)) {
            void* obj = NiControllerManager_GetNiControllerManager(owner->fallback);
            if (obj != 0)
                TESObjectREFR_LoadControllerManager(obj, &locals.buffer, real_bf800000);
        }

        AnimationStreamLoadGame_dtor(&locals.stream);
        BGSLoadGameBuffer_dtor(&locals.buffer);
    }

    void* oldBuffer = *bufferSlot;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(oldBuffer, false);
    *bufferSlot = 0;
}
}   // namespace ns_ModelReferenceEffect_RestoreLoadedAnimationData

// @f4 0x140c76600
namespace ns_ModelReferenceEffect_FinishArtReady {
uint8_t ModelReferenceEffect_AttachHitEffectArt();
void ModelReferenceEffect_RestoreLoadedAnimationData(char*);
void SimpleAnimationGraphManagerHolder_ClearAnimationLoadingTask(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ModelReferenceEffect_FinishArtReady(char* arg0)
{
    uint8_t result1 = ModelReferenceEffect_AttachHitEffectArt();
    if (result1 != 0) {
        *reinterpret_cast<uint32_t*>((arg0 + 0xD0)) |= 0x1;
    } else {
        *reinterpret_cast<uint32_t*>((arg0 + 0xD0)) &= 0xFFFFFFFE;
    }
    uint8_t value2 = *reinterpret_cast<uint8_t*>((arg0 + 0xD0));
    if ((value2 & 1) == 0) {
        char* value3 = *reinterpret_cast<char**>(arg0);
        (*reinterpret_cast<void (***)(char*)>(arg0))[64](arg0);
    }
    ModelReferenceEffect_RestoreLoadedAnimationData(arg0);
    SimpleAnimationGraphManagerHolder_ClearAnimationLoadingTask((arg0 + 0x48));
    *reinterpret_cast<uint32_t*>((arg0 + 0xD0)) |= 0x10;
}
}   // namespace ns_ModelReferenceEffect_FinishArtReady

// @f4 0x140c76670
namespace ns_ModelReferenceEffect_lambda_4f218f1b_operator_call {
struct Manager
{
    char pad000[0x200];
    char registry[0x8];         // 0x200
};

extern Manager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* registry, void* object, uint32_t id);

// Registers the object under the id with the manager's registry; always returns false.
bool ModelReferenceEffect_lambda_4f218f1b_operator_call(const uint32_t* id, void** object)
{
    if (*object)
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->registry, *object, *id);
    return false;
}
}   // namespace ns_ModelReferenceEffect_lambda_4f218f1b_operator_call

// @f4 0x140c766f0
namespace ns_ModelReferenceEffect_lambda_a3e298d1_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool ModelReferenceEffect_lambda_a3e298d1_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_ModelReferenceEffect_lambda_a3e298d1_operator_call

// @f4 0x140c76770
namespace ns_ModelReferenceEffect_lambda_7c4543fe_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool ModelReferenceEffect_lambda_7c4543fe_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_ModelReferenceEffect_lambda_7c4543fe_operator_call

// @f4 0x140c76800
namespace ns_ModelReferenceEffect_lambda_0ce778e0_operator_call {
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
bool ModelReferenceEffect_lambda_0ce778e0_operator_call(void* context, Entry** item)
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
}   // namespace ns_ModelReferenceEffect_lambda_0ce778e0_operator_call

// @f4 0x140c76850
namespace ns_ModelReferenceEffect_lambda_0ce778e0_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ModelReferenceEffect_lambda_0ce778e0_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_ModelReferenceEffect_lambda_0ce778e0_helper_func_cdecl

// @f4 0x140c768d0
namespace ns_ModelReferenceEffect_lambda_ecf1c6c7_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool ModelReferenceEffect_lambda_ecf1c6c7_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_ModelReferenceEffect_lambda_ecf1c6c7_operator_call

// @f4 0x140c768f0
namespace ns_ModelReferenceEffect_lambda_ecf1c6c7_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool ModelReferenceEffect_lambda_ecf1c6c7_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, sink);
    return true;
}
}   // namespace ns_ModelReferenceEffect_lambda_ecf1c6c7_helper_func_cdecl

// @f4 0x140c76920
namespace ns_ModelReferenceEffect_lambda_c1ca08a1_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool ModelReferenceEffect_lambda_c1ca08a1_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_ModelReferenceEffect_lambda_c1ca08a1_operator_call

// @f4 0x140c76970
namespace ns_ModelReferenceEffect_lambda_c1ca08a1_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ModelReferenceEffect_lambda_c1ca08a1_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_ModelReferenceEffect_lambda_c1ca08a1_helper_func_cdecl

// @f4 0x140c76a10
namespace ns_BSVisit_TraverseScenegraphAVObjects_SetAlwaysDrawFunctor {
struct Node;
struct Object;

struct Vtable {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    Node* (*unk20)(Object*);
};

struct Object {
    Vtable* vtable;
    uint8_t unk08[0xb4];
    float unkbc;
    uint8_t unkc0[0x48];
    uint64_t unk108;
};

struct Node {
    uint8_t unk00[0x128];
    Object** children;
    uint16_t capacity;
    uint16_t count;
};

int BSVisit_TraverseScenegraphAVObjects_SetAlwaysDrawFunctor(Object* object, void* visitor)
{
    int result = 0;
    if (object) {
        object->unk108 |= 0x800;
        Vtable* vtable = (&object->vtable)[0];
        object->unkbc = 1.0f;
        Node* node = vtable->unk20(object);
        if (node) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object* child = node->children[i];
                result = BSVisit_TraverseScenegraphAVObjects_SetAlwaysDrawFunctor(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_SetAlwaysDrawFunctor

// @f4 0x140c76ae0
namespace ns_ConcreteTempEffectFactory_ModelReferenceEffect_9_ctor {
void ITempEffectFactory_RegisterFactory(uint8_t kind, void* object);
extern char ConcreteTempEffectFactory_ModelReferenceEffect_9_vftable[];

// src: reasoned name (a constructor body written out: stores the vtable ConcreteTempEffectFactory_ModelReferenceEffect_9_vftable, then registers the object with
// ITempEffectFactory_RegisterFactory under kind 9).
void** ConcreteTempEffectFactory_ModelReferenceEffect_9_ctor(void** object)
{
    object[0] = ConcreteTempEffectFactory_ModelReferenceEffect_9_vftable;
    ITempEffectFactory_RegisterFactory(9, object);
    return object;
}
}   // namespace ns_ConcreteTempEffectFactory_ModelReferenceEffect_9_ctor

// @f4 0x140c76b10
namespace ns_ConcreteTempEffectFactory_ModelReferenceEffect_9_dtor {
uint64_t ITempEffectFactory_UnregisterFactory(uint8_t);

extern unsigned char ConcreteTempEffectFactory_ModelReferenceEffect_9_vftable[];
extern unsigned char ITempEffectFactory_vftable[];

uint64_t ConcreteTempEffectFactory_ModelReferenceEffect_9_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(ConcreteTempEffectFactory_ModelReferenceEffect_9_vftable);
    ITempEffectFactory_UnregisterFactory(9);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(ITempEffectFactory_vftable);
    return reinterpret_cast<uintptr_t>(ITempEffectFactory_vftable);
}
}   // namespace ns_ConcreteTempEffectFactory_ModelReferenceEffect_9_dtor

// @f4 0x140c76b68
namespace ns_ModelReferenceEffect_vector_deleting_dtor {
class TESObjectCELL;
class TESObjectREFR;
class ReferenceEffectController;

// src: modding community, temporary effect base layout
class BSTempEffect : public NiRefObject
{
public:
    float lifetime;
    TESObjectCELL* cell;
    float age;
    bool initialized;
    uint32_t effectID;
};

// src: PC_PDB_2019 0x140c76b68
class ReferenceEffect : public BSTempEffect
{
public:
    ReferenceEffect();
    ReferenceEffectController* pController;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hAimAtTarget;
    bool bFinished;
    bool bOwnController;
};

static_assert(sizeof(ReferenceEffect) == 72, "ReferenceEffect size");

// src: RTTI
class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder
{
public:
    SimpleAnimationGraphManagerHolder();
};

// src: RTTI ModelReferenceEffect
class ModelReferenceEffect : public ReferenceEffect, public SimpleAnimationGraphManagerHolder
{
public:
    ModelReferenceEffect();
    virtual ~ModelReferenceEffect();
};

// Construction emits the secondary destructor thunk for the graph holder.
ModelReferenceEffect::ModelReferenceEffect()
{
}
}   // namespace ns_ModelReferenceEffect_vector_deleting_dtor

// @f4 0x140c76b74
namespace ns_ModelReferenceEffect_vector_deleting_dtor_2 {
struct ModelReferenceEffectPrimaryBase {
    virtual ~ModelReferenceEffectPrimaryBase();
    char pad[0x58];
};

struct ModelReferenceEffectSecondaryBase {
    virtual ~ModelReferenceEffectSecondaryBase();
};

class ModelReferenceEffect : public ModelReferenceEffectPrimaryBase, public ModelReferenceEffectSecondaryBase {
public:
    // src: RTTI 0x140c76b74
    virtual ~ModelReferenceEffect();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<ModelReferenceEffect>();
}   // namespace ns_ModelReferenceEffect_vector_deleting_dtor_2

// @f4 0x140c76b80
namespace ns_ConcreteTempEffectFactory_ModelReferenceEffect_9_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char ITempEffectFactory_vftable[];
extern unsigned char ConcreteTempEffectFactory_ModelReferenceEffect_9_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* ITempEffectFactory_UnregisterFactory(unsigned char, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* ConcreteTempEffectFactory_ModelReferenceEffect_9_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = ConcreteTempEffectFactory_ModelReferenceEffect_9_vftable;
    ITempEffectFactory_UnregisterFactory(9, apArg2);
    apArg1->m0 = ITempEffectFactory_vftable;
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
}   // namespace ns_ConcreteTempEffectFactory_ModelReferenceEffect_9_scalar_deleting_dtor

// @f4 0x140c76bf0
namespace ns_ModelReferenceEffect_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class ModelReferenceEffect;

void ModelReferenceEffect_dtor(ModelReferenceEffect* object);  // ModelReferenceEffect's destructor

// src: RTTI (slot 0 of ModelReferenceEffect's vtable, .?AVModelReferenceEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ModelReferenceEffect* object, unsigned int flags)
{
    ModelReferenceEffect_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_ModelReferenceEffect_scalar_deleting_dtor

// @f4 0x140c76c50
namespace ns_ConcreteTempEffectFactory_ModelReferenceEffect_9_Create {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void ModelReferenceEffect_ctor(void*);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);

void ConcreteTempEffectFactory_ModelReferenceEffect_9_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 216, 0, 0);
    if (result != 0) {
        ModelReferenceEffect_ctor(result);
    }
}
}   // namespace ns_ConcreteTempEffectFactory_ModelReferenceEffect_9_Create

// @f4 0x140c76cb0
namespace ns_ReferenceEffect_GetClearWhenCellIsUnloaded {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool ReferenceEffect_GetClearWhenCellIsUnloaded(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x30));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        return (*reinterpret_cast<bool (***)(char*)>(value1))[22](value1);
    }
    return true;
}
}   // namespace ns_ReferenceEffect_GetClearWhenCellIsUnloaded

// @f4 0x140c76cd0
namespace ns_ReferenceEffect_GetManagerHandlesSaveLoad {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool ReferenceEffect_GetManagerHandlesSaveLoad(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x30));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        return (*reinterpret_cast<bool (***)(char*)>(value1))[14](value1);
    }
    return true;
}
}   // namespace ns_ReferenceEffect_GetManagerHandlesSaveLoad

// @f4 0x140c76cf0
namespace ns_ModelReferenceEffect_GetRTTI {
struct NiRTTI;
extern const NiRTTI ModelReferenceEffect_ms_RTTI;

class ModelReferenceEffect {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* ModelReferenceEffect::GetRTTI() const
{
    return &ModelReferenceEffect_ms_RTTI;
}
}   // namespace ns_ModelReferenceEffect_GetRTTI

// @f4 0x140c76d00
namespace ns_ModelReferenceEffect_GetType {
class ModelReferenceEffect;

unsigned int ModelReferenceEffect_GetType(const ModelReferenceEffect*)
{
    return 0x9u;
}
}   // namespace ns_ModelReferenceEffect_GetType

// @f4 0x140c76d10
namespace ns_ModelReferenceEffect_IsFlagSet {
// src: REASONED tests whether any selected bits of the field are set.
bool DwordAtD0HasMaskBits(const uint32_t* fields, uint32_t mask) {
    return (fields[52] & mask) != 0;
}
}   // namespace ns_ModelReferenceEffect_IsFlagSet

// @f4 0x140c76d20
namespace ns_FixedStrings_QEndAnim {
extern char FixedStrings_strEndAnim;

class BGSProcedureRangeExecState
{
public:
    const void* FixedStrings_QEndAnim() const;
};

const void* BGSProcedureRangeExecState::FixedStrings_QEndAnim() const
{
    return &FixedStrings_strEndAnim;
}
}   // namespace ns_FixedStrings_QEndAnim

// @f4 0x140c76d30
namespace ns_FixedStrings_QStopEffect {
extern char FixedStrings_strStopEffect;

class BGSProcedureRangeExecState
{
public:
    const void* FixedStrings_QStopEffect() const;
};

const void* BGSProcedureRangeExecState::FixedStrings_QStopEffect() const
{
    return &FixedStrings_strStopEffect;
}
}   // namespace ns_FixedStrings_QStopEffect

// @f4 0x140c76d40
namespace ns_ReferenceEffect_QTarget {
// ReferenceEffect_QTarget: returns the 32-bit handle at +0x38 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle {
    Handle(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint32_t handle;  // 38

    Handle ReferenceEffect_QTarget();
};

Handle Object::ReferenceEffect_QTarget()
{
    return Handle(handle);
}
}   // namespace ns_ReferenceEffect_QTarget

// @f4 0x140c76d50
namespace ns_BGSArtObjectCloneTask_SetFlag {
// An object with 32-bit flags at +0xc8.  src: reasoned name
struct Flags {
    char unknown000[0xc8];
    uint32_t bits;

    void BGSArtObjectCloneTask_SetFlag(uint32_t mask, bool on);
};

// Sets or clears the masked flags.
void Flags::BGSArtObjectCloneTask_SetFlag(uint32_t mask, bool on)
{
    if (on)
        bits |= mask;
    else
        bits &= ~mask;
}
}   // namespace ns_BGSArtObjectCloneTask_SetFlag

// @f4 0x140c76d70
namespace ns_ModelReferenceEffect_SetFlag {
// An object with 32-bit flags at +0xd0.  src: reasoned name
struct Flags {
    char unknown000[0xd0];
    uint32_t bits;

    void ModelReferenceEffect_SetFlag(uint32_t mask, bool on);
};

// Sets or clears the masked flags.
void Flags::ModelReferenceEffect_SetFlag(uint32_t mask, bool on)
{
    if (on)
        bits |= mask;
    else
        bits &= ~mask;
}
}   // namespace ns_ModelReferenceEffect_SetFlag

// @f4 0x142a97110
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ModelReferenceEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ModelReferenceEffect();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ModelReferenceEffect() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ModelReferenceEffect);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ModelReferenceEffect

// @f4 0x142a97140
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ModelReferenceEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ModelReferenceEffect()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ModelReferenceEffect

// @f4 0x142a97150
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ModelReferenceEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ModelReferenceEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ModelReferenceEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ModelReferenceEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ModelReferenceEffect

// @f4 0x142a97160
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ModelReferenceEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ModelReferenceEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ModelReferenceEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ModelReferenceEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ModelReferenceEffect

// @f4 0x142a97170
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ModelReferenceEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ModelReferenceEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ModelReferenceEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ModelReferenceEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ModelReferenceEffect

// @f4 0x142a97180
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ModelReferenceEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ModelReferenceEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ModelReferenceEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ModelReferenceEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ModelReferenceEffect

// @f4 0x142a97190
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ModelReferenceEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ModelReferenceEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ModelReferenceEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ModelReferenceEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ModelReferenceEffect

// @f4 0x142a971a0
namespace ns_init_ModelReferenceEffect_ms_RTTI {
extern "C" {
void NiRTTI_ctor(void* a, const char* name, void* c);
extern uint8_t ModelReferenceEffect_ms_RTTI;
extern uint8_t ReferenceEffect_ms_RTTI;
}

// src: string ModelReferenceEffect; registers this Gamebryo type.
void RegisterType_ModelReferenceEffect()
{
    NiRTTI_ctor(&ModelReferenceEffect_ms_RTTI, "ModelReferenceEffect", &ReferenceEffect_ms_RTTI);
}
}   // namespace ns_init_ModelReferenceEffect_ms_RTTI

// @f4 0x142a971c0
namespace ns_init_BSAttachTechniques_AttachTechniqueM_ModelReferenceEffect {
void atexit_BSAttachTechniques_AttachTechniqueM_ModelReferenceEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSAttachTechniques_AttachTechniqueM_ModelReferenceEffect()
{
    atexit_atonexit(atexit_BSAttachTechniques_AttachTechniqueM_ModelReferenceEffect);
}
}   // namespace ns_init_BSAttachTechniques_AttachTechniqueM_ModelReferenceEffect

// @f4 0x142a971d0
namespace ns_init_DEG_15_ModelReferenceEffect {
extern float DEG_1_ModelReferenceEffect;
extern float real_41700000;
extern float DEG_15_ModelReferenceEffect;

void init_DEG_15_ModelReferenceEffect()
{
	DEG_15_ModelReferenceEffect = real_41700000 * DEG_1_ModelReferenceEffect;
}
}   // namespace ns_init_DEG_15_ModelReferenceEffect

// @f4 0x142a971f0
namespace ns_init_DEG_1_ModelReferenceEffect {
extern float DEG_TO_RAD_ModelReferenceEffect;
extern float DEG_1_ModelReferenceEffect;

void init_DEG_1_ModelReferenceEffect()
{
    DEG_1_ModelReferenceEffect = DEG_TO_RAD_ModelReferenceEffect;
}
}   // namespace ns_init_DEG_1_ModelReferenceEffect

// @f4 0x142a97210
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_ModelReferenceEffect {
extern unsigned char EmptyIdentifierSC_ModelReferenceEffect[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_ModelReferenceEffect()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_ModelReferenceEffect, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_ModelReferenceEffect

// @f4 0x142a97220
namespace ns_init_bhkConvert_fBS2HkScaleSC_ModelReferenceEffect {
extern float fHk2BSScaleSC_ModelReferenceEffect;
extern float fBS2HkScaleSC_ModelReferenceEffect;

void init_bhkConvert_fBS2HkScaleSC_ModelReferenceEffect()
{
    fBS2HkScaleSC_ModelReferenceEffect = 1.0f / fHk2BSScaleSC_ModelReferenceEffect;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_ModelReferenceEffect

// @f4 0x142a97240
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ModelReferenceEffect {
extern float DEG_15_ModelReferenceEffect;
extern float fMaxAngleToConsiderForwardC_ModelReferenceEffect;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_ModelReferenceEffect()
{
    fMaxAngleToConsiderForwardC_ModelReferenceEffect = DEG_15_ModelReferenceEffect;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ModelReferenceEffect

// @f4 0x142a97260
namespace ns_init_Movement_Constants_fSmallAngleS_ModelReferenceEffect {
extern float DEG_1_ModelReferenceEffect;
extern float fSmallAngleS_ModelReferenceEffect;

void init_Movement_Constants_fSmallAngleS_ModelReferenceEffect()
{
    fSmallAngleS_ModelReferenceEffect = DEG_1_ModelReferenceEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_ModelReferenceEffect

// @f4 0x142a97280
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ModelReferenceEffect {
extern float DEG_1_ModelReferenceEffect;
extern float fSmallAngleSpeedS_ModelReferenceEffect;

void init_Movement_Constants_fSmallAngleSpeedS_ModelReferenceEffect()
{
    fSmallAngleSpeedS_ModelReferenceEffect = DEG_1_ModelReferenceEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ModelReferenceEffect

// @f4 0x142a972a0
namespace ns_init_sDefaultMagicModelEffectFactory {
extern unsigned char sDefaultMagicModelEffectFactory[];
void ITempEffectFactory_RegisterFactory(unsigned char, void*);
void atexit_atonexit(void (*)());
void atexit_sDefaultMagicModelEffectFactory();

void init_sDefaultMagicModelEffectFactory()
{
    ITempEffectFactory_RegisterFactory(9, sDefaultMagicModelEffectFactory);
    atexit_atonexit(atexit_sDefaultMagicModelEffectFactory);
}
}   // namespace ns_init_sDefaultMagicModelEffectFactory

// @f4 0x142a972d0
namespace ns_init_bhkConvert_vBS2HkScaleSC_ModelReferenceEffect {
extern float fBS2HkScaleSC_ModelReferenceEffect;
extern float vBS2HkScaleSC_ModelReferenceEffect;
extern float vBS2HkScaleSC_m128_f32_1_ModelReferenceEffect;
extern float vBS2HkScaleSC_m128_f32_2_ModelReferenceEffect;

void init_bhkConvert_vBS2HkScaleSC_ModelReferenceEffect()
{
	vBS2HkScaleSC_ModelReferenceEffect = fBS2HkScaleSC_ModelReferenceEffect;
	vBS2HkScaleSC_m128_f32_1_ModelReferenceEffect = fBS2HkScaleSC_ModelReferenceEffect;
	vBS2HkScaleSC_m128_f32_2_ModelReferenceEffect = fBS2HkScaleSC_ModelReferenceEffect;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_ModelReferenceEffect

// @f4 0x142a97300
namespace ns_init_bhkConvert_vHk2BSScaleSC_ModelReferenceEffect {
extern float fHk2BSScaleSC_ModelReferenceEffect;
extern float vHk2BSScaleSC_ModelReferenceEffect;
extern float vHk2BSScaleSC_m128_f32_1_ModelReferenceEffect;
extern float vHk2BSScaleSC_m128_f32_2_ModelReferenceEffect;

void init_bhkConvert_vHk2BSScaleSC_ModelReferenceEffect()
{
	vHk2BSScaleSC_ModelReferenceEffect = fHk2BSScaleSC_ModelReferenceEffect;
	vHk2BSScaleSC_m128_f32_1_ModelReferenceEffect = fHk2BSScaleSC_ModelReferenceEffect;
	vHk2BSScaleSC_m128_f32_2_ModelReferenceEffect = fHk2BSScaleSC_ModelReferenceEffect;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_ModelReferenceEffect

// @f4 0x142bd57c0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ModelReferenceEffect {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ModelReferenceEffect

// @f4 0x142bd5820
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ModelReferenceEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ModelReferenceEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ModelReferenceEffect

// @f4 0x142bd5830
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ModelReferenceEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ModelReferenceEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ModelReferenceEffect

// @f4 0x142bd5840
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ModelReferenceEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ModelReferenceEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ModelReferenceEffect

// @f4 0x142bd5850
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ModelReferenceEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ModelReferenceEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ModelReferenceEffect

// @f4 0x142bd5860
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ModelReferenceEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ModelReferenceEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ModelReferenceEffect

// @f4 0x142bd5870
namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_ModelReferenceEffect {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AttachTechniqueM_at_8_ModelReferenceEffect;
void BSTScatterTableBase_dtor_BSAttachTechniques(void *object);

void atexit_BSAttachTechniques_AttachTechniqueM_ModelReferenceEffect() { BSTScatterTableBase_dtor_BSAttachTechniques(&AttachTechniqueM_at_8_ModelReferenceEffect); }
}   // namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_ModelReferenceEffect

// @f4 0x142bd5880
namespace ns_atexit_ModelReferenceEffect_Update_name {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char name_ModelReferenceEffect_2;
void BSFixedString_dtor(void *object);

void atexit_ModelReferenceEffect_Update_name() { BSFixedString_dtor(&name_ModelReferenceEffect_2); }
}   // namespace ns_atexit_ModelReferenceEffect_Update_name

// @f4 0x142bd5890
namespace ns_atexit_ModelReferenceEffect_CheckArtReady_name {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char name_ModelReferenceEffect;
void BSFixedString_dtor(void *object);

void atexit_ModelReferenceEffect_CheckArtReady_name() { BSFixedString_dtor(&name_ModelReferenceEffect); }
}   // namespace ns_atexit_ModelReferenceEffect_CheckArtReady_name

// @f4 0x142bd58a0
namespace ns_atexit_sDefaultMagicModelEffectFactory {
extern unsigned char ITempEffectFactory_vftable[];
extern unsigned char ConcreteTempEffectFactory_ModelReferenceEffect_9_vftable[];
extern void* sDefaultMagicModelEffectFactory;
void ITempEffectFactory_UnregisterFactory(unsigned char);

void* atexit_sDefaultMagicModelEffectFactory()
{
    sDefaultMagicModelEffectFactory = ConcreteTempEffectFactory_ModelReferenceEffect_9_vftable;
    ITempEffectFactory_UnregisterFactory(9);
    sDefaultMagicModelEffectFactory = ITempEffectFactory_vftable;
    return ITempEffectFactory_vftable;
}
}   // namespace ns_atexit_sDefaultMagicModelEffectFactory
