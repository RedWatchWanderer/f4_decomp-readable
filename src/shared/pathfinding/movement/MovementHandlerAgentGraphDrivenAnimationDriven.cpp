// Functions of shared/pathfinding/movement/MovementHandlerAgentGraphDrivenAnimationDriven in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include "NiPoint3.h"
#include <math.h>
#include <xmmintrin.h>
#include "MemoryManager.h"
#include <emmintrin.h>
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x140282b10
namespace ns_MovementHandlerAgentGraphDrivenAnimationDriven_ctor {
struct Object
{
	void** pVtable;
	char pad08[0x10];
	void** pVtable18;
	unsigned int u20;
	char pad24[0x4];
	unsigned __int64 u28;
	unsigned int u30;
};
extern void* MovementHandlerAgentGraphDrivenAnimationDriven_vftable[];
void MovementHandlerAgent_ctor(Object* apThis);
extern void* MovementHandlerAgentGraphDrivenAnimationDriven_vftable_2[];

Object* MovementHandlerAgentGraphDrivenAnimationDriven_ctor(Object* apThis)
{
	MovementHandlerAgent_ctor(apThis);
	apThis->pVtable = MovementHandlerAgentGraphDrivenAnimationDriven_vftable;
	apThis->pVtable18 = MovementHandlerAgentGraphDrivenAnimationDriven_vftable_2;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	return apThis;
}
}   // namespace ns_MovementHandlerAgentGraphDrivenAnimationDriven_ctor

// @f4 0x140282b80
namespace ns_MovementHandlerAgentGraphDrivenAnimationDriven_Activate {
template <uint32_t A, uint32_t B>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& o) : handle(o.handle) {}
};

template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const Handle& o) : Handle(o) {}
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> GetHandle();
};

class TESForm {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43();
    virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49(); virtual void V50();
    virtual TESObjectREFR* AsReference();

    static TESForm* GetFormByNumericID(uint32_t id);
};

class SubObj {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void Reset(uint32_t arg);
};

class Container {
public:
    virtual void V0(); virtual void V1(); virtual void V2();
    virtual SubObj* Find(void* key);
};

class IdProvider {
public:
    virtual void V0();
    virtual uint32_t GetFormID();
};

extern "C" char IMovementMotionDrivenControl_TypeString[];
extern "C" BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;

struct Target {
    uint8_t pad00[0x10];
    IdProvider* provider;
    uint8_t pad18[8];
    uint32_t state20;
    uint32_t pad24;
    Container* container28;
    BSUntypedPointerHandle<21, 5> handle30;
};

void MovementHandlerAgentGraphDrivenAnimationDriven_Activate(Target* self) {
    self->state20 = 0;
    if (self->container28) {
        SubObj* sub = self->container28->Find(IMovementMotionDrivenControl_TypeString);
        if (sub) {
            sub->Reset(0);
            self->state20 = 1;
        }
    }
    uint32_t formId = self->provider->GetFormID();
    TESForm* form = TESForm::GetFormByNumericID(formId);
    TESObjectREFR* refr = nullptr;
    self->handle30 = (form && (refr = form->AsReference()) != nullptr)
                         ? static_cast<BSUntypedPointerHandle<21, 5>>(refr->GetHandle())
                         : BSUntypedPointerHandle_21_5_hNull;
}
}   // namespace ns_MovementHandlerAgentGraphDrivenAnimationDriven_Activate

// @f4 0x140282c30
namespace ns_MovementHandlerAgentGraphDrivenAnimationDriven_Deactivate {
struct AnimationEventName;
extern AnimationEventName IMovementMotionDrivenControl_TypeString;

class MovementAnimationControl {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void SetActive(bool active);
};

class MovementAnimationGraph {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual MovementAnimationControl* FindControl(const AnimationEventName* name);
};

struct AnimationMovementHandler {
    char base[0x20];
    unsigned int mode;
    MovementAnimationGraph* graph;
};

void MovementHandlerAgentGraphDrivenAnimationDriven_Deactivate(AnimationMovementHandler* handler)
{
    if (handler->mode == 1) {
        if (handler->graph) {
            MovementAnimationControl* control = handler->graph->FindControl(&IMovementMotionDrivenControl_TypeString);
            if (control)
                control->SetActive(true);
        }
    }
    handler->mode = 0;
}
}   // namespace ns_MovementHandlerAgentGraphDrivenAnimationDriven_Deactivate

// @f4 0x140282c90
namespace ns_MovementHandlerAgentGraphDrivenAnimationDriven_RegisterWithController {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void MovementHandlerAgentGraphDrivenAnimationDriven_RegisterWithController(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace ns_MovementHandlerAgentGraphDrivenAnimationDriven_RegisterWithController

// @f4 0x140282ca0
namespace ns_MovementHandlerAgentGraphDrivenAnimationDriven_UnregisterWithController {
struct Obj {
    char m_pad_0x0[0x28];
    void* m_value;
};

void MovementHandlerAgentGraphDrivenAnimationDriven_UnregisterWithController(Obj* self) { self->m_value = 0; }
}   // namespace ns_MovementHandlerAgentGraphDrivenAnimationDriven_UnregisterWithController

// @f4 0x140282cb0
namespace ns_MovementHandlerAgentGraphDrivenAnimationDriven_GetAgentType {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

extern uint32_t S2_MovementHandlerAgentGraphDrivenAnimation;
extern FixedString typeString_MovementHandlerAgentGraphDrivenAnimation;

void BSFixedString_ctor_char(FixedString* string, const char* text);
int atexit_atonexit(void (*function)());
void atexit_MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType_typeString();

// The handler agent name, built on first use and released at exit.
const FixedString* MovementHandlerAgentGraphDrivenAnimationDriven_GetAgentType()
{
    if (!(S2_MovementHandlerAgentGraphDrivenAnimation & 1))
    {
        S2_MovementHandlerAgentGraphDrivenAnimation |= 1;
        BSFixedString_ctor_char(&typeString_MovementHandlerAgentGraphDrivenAnimation, "Graph Driven Animation Driven Handler Agent");
        atexit_atonexit(atexit_MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType_typeString);
    }
    return &typeString_MovementHandlerAgentGraphDrivenAnimation;
}
}   // namespace ns_MovementHandlerAgentGraphDrivenAnimationDriven_GetAgentType

// @f4 0x140282d10
namespace ns_MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType {
struct StringEntry;
struct FixedString
{
    StringEntry* entry;
};

extern FixedString typeString_MovementHandlerAgentGraphDrivenAnimation;
extern uint32_t S2_MovementHandlerAgentGraphDrivenAnimation;

void BSFixedString_ctor_char(FixedString* name, const char* text);
int atexit_atonexit(void (*cleanup)());
void atexit_MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType_typeString();

FixedString* MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType()
{
    if (!(S2_MovementHandlerAgentGraphDrivenAnimation & 1))
    {
        S2_MovementHandlerAgentGraphDrivenAnimation |= 1;
        BSFixedString_ctor_char(&typeString_MovementHandlerAgentGraphDrivenAnimation, "Graph Driven Animation Driven Handler Agent");
        atexit_atonexit(atexit_MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType_typeString);
    }
    return &typeString_MovementHandlerAgentGraphDrivenAnimation;
}
}   // namespace ns_MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType

// @f4 0x140282d70
namespace ns_MovementHandlerAgentGraphDrivenAnimationDriven_GetAgentSaveType {
// Graph-driven, animation-driven movement agent handler (RTTI).
class MovementHandlerAgentGraphDrivenAnimationDriven
{
public:
    virtual unsigned char GetAgentSaveType();
};

// Movement agent type code reported by this handler.
unsigned char MovementHandlerAgentGraphDrivenAnimationDriven::GetAgentSaveType()
{
    return 0x83;
}
}   // namespace ns_MovementHandlerAgentGraphDrivenAnimationDriven_GetAgentSaveType

// @f4 0x140282d80
namespace ns_MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentSaveType {
// Returns a fixed byte value.
unsigned char MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentSaveType() { return 0x83; }
}   // namespace ns_MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentSaveType

// @f4 0x140282ea0
namespace ns_MovementHandlerAgentGraphDrivenAnimationDriven_UpdateLargeDelta {
// Does nothing (an empty override or callback).
void MovementHandlerAgentGraphDrivenAnimationDriven_UpdateLargeDelta()
{
}
}   // namespace ns_MovementHandlerAgentGraphDrivenAnimationDriven_UpdateLargeDelta

// @f4 0x140282eb0
namespace ns_MovementHandlerAgentGraphDrivenAnimationDriven_SaveGame {
struct SourceObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

struct TargetObject
{
    void** vtable;
};

void MovementHandlerAgentGraphDrivenAnimationDriven_SaveGame(SourceObject* source, TargetObject* target)
{
    ((void (*)(TargetObject*, uint32_t))target->vtable[4])(target, source->unk20);
}
}   // namespace ns_MovementHandlerAgentGraphDrivenAnimationDriven_SaveGame

// @f4 0x140282ed0
namespace ns_MovementHandlerAgentGraphDrivenAnimationDriven_LoadGame {
// A stream a pathing object is read from.  src: RTTI (BSPathingStreamRead), f4decomp_symbols.json (BSPathingStream::Trait<float>::Read)
class BSPathingStreamRead {
public:
    virtual ~BSPathingStreamRead();
    virtual bool ReadFloat(float& arValue);
    virtual bool Unknown10();
    virtual bool Unknown18();
    virtual bool ReadUInt32(uint32_t& arValue);
};

// The key of the movement interface the handler switches.
class Unknown_InterfaceID;
extern const Unknown_InterfaceID IMovementMotionDrivenControl_TypeString;

// A movement interface that can be turned on and off.
class Unknown_Interface {
public:
    virtual ~Unknown_Interface();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void Unknown38();
    virtual void SetEnabled(bool abEnabled);
};

// Where a movement agent registers with its controller.  src: RTTI (IMovementControllerRegisterInterface)
class IMovementControllerRegisterInterface {
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual Unknown_Interface* QueryInterface(const Unknown_InterfaceID& arID);
};

// A reference count kept in the object.  src: PC_PDB_2019 BSIntrusiveRefCounted
class BSIntrusiveRefCounted {
public:
    uint32_t uiRefCount;
};

class IMovementState;
class TESObjectREFR;

// A part of a movement controller.  src: PC_PDB_2019 MovementAgent
class MovementAgent : public BSIntrusiveRefCounted {
public:
    virtual ~MovementAgent();

    const IMovementState* pMovementState;
};

// The interface of a movement handler.  src: RTTI (IMovementHandlerAgent)
class IMovementHandlerAgent {
public:
    virtual ~IMovementHandlerAgent();
};

// A movement agent that handles movement.  src: PC_PDB_2019 MovementHandlerAgent
class MovementHandlerAgent : public MovementAgent, public IMovementHandlerAgent {
};

// A handle to a reference.  src: PC_PDB_2019 BSPointerHandle
template <class T>
class BSPointerHandle {
public:
    uint32_t uiHandle;
};

// A movement handler driven by the animation graph.  src: PC_PDB_2019 MovementHandlerAgentGraphDrivenAnimationDriven
class MovementHandlerAgentGraphDrivenAnimationDriven : public MovementHandlerAgent {
public:
    // src: PC_PDB_2019 MovementHandlerAgentGraphDrivenAnimationDriven::StateData
    struct StateData {
        enum TRANSITION_STATE {
        };

        void Read(BSPathingStreamRead& arStream)
        {
            uint32_t uiState;
            arStream.ReadUInt32(uiState);
            eTransitionState = static_cast<TRANSITION_STATE>(uiState);
        }

        TRANSITION_STATE eTransitionState;
    };

    virtual void LoadGame(BSPathingStreamRead& arStream);

    StateData State;
    IMovementControllerRegisterInterface* pRegisterInterface;
    BSPointerHandle<TESObjectREFR> hRefr;
};

// Reads the transition state; outside state 1 the switched interface is turned on again.  src: PC_PDB_2019 0x140282ed0
void MovementHandlerAgentGraphDrivenAnimationDriven::LoadGame(BSPathingStreamRead& arStream)
{
    State.Read(arStream);
    if (State.eTransitionState != 1 && pRegisterInterface) {
        Unknown_Interface* pInterface = pRegisterInterface->QueryInterface(IMovementMotionDrivenControl_TypeString);
        if (pInterface) {
            pInterface->SetEnabled(true);
        }
    }
}
}   // namespace ns_MovementHandlerAgentGraphDrivenAnimationDriven_LoadGame

// @f4 0x140282f40
namespace ns_lambda_d759a514_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_d759a514_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(static_cast<char*>(BSTSingletonSDMBase_pinstanceS) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_d759a514_operator_call

// @f4 0x140282fc0
namespace ns_lambda_a654efd8_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_a654efd8_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_2) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_a654efd8_operator_call

// @f4 0x140283050
namespace ns_lambda_f54a845f_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f54a845f_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_f54a845f_operator_call

// @f4 0x1402830a0
namespace ns_lambda_f54a845f_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f54a845f_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_f54a845f_helper_func_cdecl

// @f4 0x140283120
namespace ns_lambda_5edcf983_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool lambda_5edcf983_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_5edcf983_operator_call

// @f4 0x140283140
namespace ns_lambda_5edcf983_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_5edcf983_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_5edcf983_helper_func_cdecl

// @f4 0x140283170
namespace ns_BSPathingStreamRead_ReadEnum_MovementHandlerAgentGraphDrivenAnimation {
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* BSPathingStreamRead_ReadEnum_MovementHandlerAgentGraphDrivenAnimation(Source* source, uint32_t* value)
{
    uint32_t result;
    void* status = source->GetValue(&result);
    *value = result;
    return status;
}
}   // namespace ns_BSPathingStreamRead_ReadEnum_MovementHandlerAgentGraphDrivenAnimation

// @f4 0x1402831a0
namespace ns_AutoRegisterCreator_ctor_MovementHandlerAgentGraphDrivenAnimation {
class BSFixedString;
class MovementAgent;
class MovementHandlerAgentGraphDrivenAnimationDriven;

template <class Product, class Base>
struct BSTDerivedCreator {};

template <class Key, class Product, int Buckets>
class BSTCreateFactoryManager
{
public:
    class FactoryMap
    {
    public:
        void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementAgent(const Key& key, void* const& factory);
    };

    static BSTCreateFactoryManager* BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven();

    void* vtable;
    FactoryMap factories;
};

template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual ~AutoRegisterFactory() {}

    AutoRegisterFactory(const BSFixedString& key)
    {
        void* factory = this;
        Manager::BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven()->factories.BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementAgent(key, factory);
    }
};

template <class Product, class Manager>
class AutoRegisterCreator : public AutoRegisterFactory<BSTDerivedCreator<Product, MovementAgent>, Manager>
{
public:
    AutoRegisterCreator(const BSFixedString& key)
        : AutoRegisterFactory<BSTDerivedCreator<Product, MovementAgent>, Manager>(key)
    {
    }

    AutoRegisterCreator* AutoRegisterCreator_ctor_MovementHandlerAgentGraphDrivenAnimation(const BSFixedString& key);
};

typedef AutoRegisterCreator<MovementHandlerAgentGraphDrivenAnimationDriven,
    BSTCreateFactoryManager<BSFixedString, MovementAgent, 64> > GraphDrivenMovementCreator;

template <>
GraphDrivenMovementCreator* GraphDrivenMovementCreator::AutoRegisterCreator_ctor_MovementHandlerAgentGraphDrivenAnimation(const BSFixedString& key)
{
    this->AutoRegisterCreator::AutoRegisterCreator(key);
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementHandlerAgentGraphDrivenAnimation

// @f4 0x1402831f0
namespace ns_AutoRegisterFactory_ctor_MovementHandlerAgentGraphDrivenAnimation {
// vtable of AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentGraphDrivenAnimationDriven, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
extern const void* const AutoRegisterFactory_vftable_8;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven();
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementAgent(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentGraphDrivenAnimationDriven, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// (constructor): registers the creator under its key with the MovementAgent factory manager.
const void** AutoRegisterFactory_MovementHandlerAgentGraphDrivenAnimationDriven(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_8;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementAgent(static_cast<char*>(BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven()) + 8, key, &self);
    return creator;
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementHandlerAgentGraphDrivenAnimation

// @f4 0x140283240
namespace ns_AutoRegisterMovementAgentCreator_ctor_MovementHandlerAgentGraphDrivenAnimation {
struct BSFixedString;   // src: PDB 1.10.155

// BSTCreateFactoryManager<BSFixedString,MovementAgent,64> // src: PDB 1.10.155
struct FactoryManager
{
    void* singletonData;     // +0
    char factories[1];       // +8 scatter table
};

// AutoRegisterMovementAgentCreator<MovementHandlerAgentGraphDrivenAnimationDriven> // src: PDB 1.10.155
struct Creator
{
    void* vftable;           // +0
};

// vftables of the base and derived AutoRegisterCreator specializations.
extern char AutoRegisterFactory_vftable_8[];    // src: PDB 1.10.155 — AutoRegisterFactory vftable
extern char AutoRegisterMovementAgentCreator_vftable_2[];    // src: PDB 1.10.155 — AutoRegisterMovementAgentCreator vftable

extern "C" FactoryManager* BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven();                                   // src: PDB 1.10.155 — QInstance
extern "C" void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementAgent(void* table, const BSFixedString* id, Creator** outCreator); // src: PDB 1.10.155 — SetAtImpl
extern "C" void MovementAgent_RegisterSaveType(unsigned char saveType, const BSFixedString* id); // src: PDB 1.10.155 — RegisterSaveType

// AutoRegisterMovementAgentCreator<...>::AutoRegisterMovementAgentCreator // src: PDB 1.10.155
Creator* AutoRegisterMovementAgentCreator_ctor_MovementHandlerAgentGraphDrivenAnimation(Creator* thisObj, const BSFixedString* arIdentifier, unsigned char aucSaveType)
{
    Creator* registeredCreator = thisObj;
    thisObj->vftable = &AutoRegisterFactory_vftable_8;

    FactoryManager* instance = BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven();
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementAgent(&instance->factories, arIdentifier, &registeredCreator);

    thisObj->vftable = &AutoRegisterMovementAgentCreator_vftable_2;
    MovementAgent_RegisterSaveType(aucSaveType, arIdentifier);
    return thisObj;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_ctor_MovementHandlerAgentGraphDrivenAnimation

// @f4 0x140283320
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementHandlerAgentGraphDrivenAnimation {
class MovementAgent;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<MovementHandlerAgentGraphDrivenAnimationDriven, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterCreator_MovementHandlerAgentGraphDrivenAnimationDriven_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementHandlerAgentGraphDrivenAnimation

// @f4 0x140283370
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentGraphDrivenAnimation {
class MovementAgent;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI (AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentGraphDrivenAnimationDriven, MovementAgent>> vtable slot 0,
// the scalar deleting destructor)
IBSTCreator<MovementAgent>* MovementHandlerAgentGraphDrivenAnimationDrivenCreator_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentGraphDrivenAnimation

// @f4 0x1402833c0
namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentGraphDrivenAnimation {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_MovementAgent_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentGraphDrivenAnimation(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_MovementAgent_vftable;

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
}   // namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentGraphDrivenAnimation

// @f4 0x140283410
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementHandlerAgentGraphDrivenAnimation {
class MovementAgent;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options);

inline void ReleaseMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

template <class Product>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}

    IBSTCreator* BSTDerivedCreator_scalar_deleting_dtor_MovementHandlerAgentGraphDrivenAnimation(uint8_t deleteFlags)
    {
        this->IBSTCreator::~IBSTCreator();
        if (deleteFlags & 1)
        {
            ReleaseMemory(this);
        }
        return this;
    }
};

template class IBSTCreator<MovementAgent>;
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementHandlerAgentGraphDrivenAnimation

// @f4 0x140283460
namespace ns_MovementHandlerAgentGraphDrivenAnimationDriven_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Object
{
	void** pVtable;
	char pad08[0x10];
	void** pVtable18;
	char pad20[0x8];
	unsigned __int64 u28;
};
extern void* MovementHandlerAgentGraphDrivenAnimationDriven_vftable[];
extern void* MovementHandlerAgentGraphDrivenAnimationDriven_vftable_2[];
void MovementHandlerAgent_dtor(Object* apThis);

Object* MovementHandlerAgentGraphDrivenAnimationDriven_scalar_deleting_dtor(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = MovementHandlerAgentGraphDrivenAnimationDriven_vftable;
	apThis->u28 = 0;
	apThis->pVtable18 = MovementHandlerAgentGraphDrivenAnimationDriven_vftable_2;
	MovementHandlerAgent_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_MovementHandlerAgentGraphDrivenAnimationDriven_scalar_deleting_dtor

// @f4 0x1402834e0
namespace ns_BSTDerivedCreator_Create_MovementHandlerAgentGraphDrivenAnimation {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// src: RTTI vtable ??_7MovementHandlerAgentGraphDrivenAnimationDriven@@6B@
extern const void* const MovementHandlerAgentGraphDrivenAnimationDriven_vftable[];
// src: RTTI vtable ??_7MovementHandlerAgentGraphDrivenAnimationDriven@@6BIMovementHandlerAgent@@@
extern const void* const MovementHandlerAgentGraphDrivenAnimationDriven_vftable_2[];

// MovementHandlerAgentGraphDrivenAnimationDriven (src: RTTI), 0x38 bytes
struct MovementHandlerAgentGraphDrivenAnimationDriven {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableIMovementHandlerAgent;
    uint32_t field20;
    char unknown24[0x04];
    uint64_t field28;
    uint32_t field30;
    char unknown34[0x04];
};

// base class constructor
void MovementHandlerAgent_ctor(MovementHandlerAgentGraphDrivenAnimationDriven* object);

// src: RTTI (allocates and constructs a MovementHandlerAgentGraphDrivenAnimationDriven)
MovementHandlerAgentGraphDrivenAnimationDriven* CreateMovementHandlerAgentGraphDrivenAnimationDriven()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MovementHandlerAgentGraphDrivenAnimationDriven* object = static_cast<MovementHandlerAgentGraphDrivenAnimationDriven*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(MovementHandlerAgentGraphDrivenAnimationDriven), 0, false));
    if (object) {
        MovementHandlerAgent_ctor(object);
        object->vtable = MovementHandlerAgentGraphDrivenAnimationDriven_vftable;
        object->vtableIMovementHandlerAgent = MovementHandlerAgentGraphDrivenAnimationDriven_vftable_2;
        object->field20 = 0;
        object->field28 = 0;
        object->field30 = 0;
        return object;
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_MovementHandlerAgentGraphDrivenAnimation

// @f4 0x140283560
namespace ns_BSTDerivedCreator_Destroy_MovementHandlerAgentGraphDrivenAnimation {
class MovementHandlerAgentGraphDrivenAnimationDriven
{
public:
    virtual ~MovementHandlerAgentGraphDrivenAnimationDriven();
};

class MovementHandlerAgentGraphDrivenAnimationDrivenCreator
{
public:
    void BSTDerivedCreator_Destroy_MovementHandlerAgentGraphDrivenAnimation(MovementHandlerAgentGraphDrivenAnimationDriven* agent);
};

void MovementHandlerAgentGraphDrivenAnimationDrivenCreator::BSTDerivedCreator_Destroy_MovementHandlerAgentGraphDrivenAnimation(MovementHandlerAgentGraphDrivenAnimationDriven* agent)
{
    delete agent;
}
}   // namespace ns_BSTDerivedCreator_Destroy_MovementHandlerAgentGraphDrivenAnimation

// @f4 0x140283580
namespace ns_IMovementState_GetMovementRotation {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
};


void IMovementState_GetMovementRotation(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s9();
    return;
}
}   // namespace ns_IMovementState_GetMovementRotation

// @f4 0x140283590
namespace ns_IMovementState_GetRotationSpeed {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
};


void IMovementState_GetRotationSpeed(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s8();
    return;
}
}   // namespace ns_IMovementState_GetRotationSpeed
