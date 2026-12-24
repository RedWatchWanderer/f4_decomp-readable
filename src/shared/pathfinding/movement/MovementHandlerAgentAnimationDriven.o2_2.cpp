// Functions of shared/pathfinding/movement/MovementHandlerAgentAnimationDriven in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x140280b80
namespace ns_MovementHandlerAgentAnimationDriven_ctor {
struct Member20
{
	char data[0x38];
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	void** pVtable18;
	Member20 k20;
	unsigned __int64 u58;
	unsigned int u60;
};
void MovementHandlerAgent_ctor(Object* apThis);
extern void* MovementHandlerAgentAnimationDriven_vftable[];
extern void* MovementHandlerAgentAnimationDriven_vftable_2[];
void MovementHandlerAgentAnimationDriven_StateData_ctor(void* apThis);

Object* MovementHandlerAgentAnimationDriven_ctor(Object* apThis)
{
	MovementHandlerAgent_ctor(apThis);
	apThis->pVtable = MovementHandlerAgentAnimationDriven_vftable;
	apThis->pVtable18 = MovementHandlerAgentAnimationDriven_vftable_2;
	MovementHandlerAgentAnimationDriven_StateData_ctor(&apThis->k20);
	apThis->u58 = 0;
	apThis->u60 = 0;
	return apThis;
}
}   // namespace ns_MovementHandlerAgentAnimationDriven_ctor

// @f4 0x140280c00
namespace ns_MovementHandlerAgentAnimationDriven_Activate {
// addr: 0x140280c00
// src: reasoned (form lookup by id, reference handle with invalid-handle fallback)

struct Handle
{
    uint32_t value;
};

struct RefHandle : Handle
{
    RefHandle();
};

struct Form;

struct Ref
{
    RefHandle TESObjectREFR_GetHandle();
};

struct Form
{
    virtual void V00();
    virtual void V08();
    virtual void V10();
    virtual Form* QueryInterface(void* type);
    virtual void V20();
    virtual void V28();
    virtual void V30();
    virtual void V38();
    virtual void Notify(int flags);
    virtual void V48(); virtual void V50(); virtual void V58(); virtual void V60();
    virtual void V68(); virtual void V70(); virtual void V78(); virtual void V80();
    virtual void V88(); virtual void V90(); virtual void V98(); virtual void VA0();
    virtual void VA8(); virtual void VB0(); virtual void VB8(); virtual void VC0();
    virtual void VC8(); virtual void VD0(); virtual void VD8(); virtual void VE0();
    virtual void VE8(); virtual void VF0(); virtual void VF8(); virtual void V100();
    virtual void V108(); virtual void V110(); virtual void V118(); virtual void V120();
    virtual void V128(); virtual void V130(); virtual void V138(); virtual void V140();
    virtual void V148(); virtual void V150(); virtual void V158(); virtual void V160();
    virtual void V168(); virtual void V170(); virtual void V178(); virtual void V180();
    virtual void V188(); virtual void V190();
    virtual Ref* AsReference();
};

struct Source
{
    virtual void V00();
    virtual uint32_t GetFormID();
};

struct Holder
{
    char pad00[0x10];
    Source* source;       // 0x10
    char pad18[0x08];
    uint32_t state;                 // 0x20
    char pad24[0x34];
    Form* provider;       // 0x58
    Handle handle;        // 0x60
};

extern char IMovementMotionDrivenControl_TypeString;
extern Handle BSUntypedPointerHandle_21_5_hNull;

Form* TESForm_GetFormByNumericID(uint32_t id);

void MovementHandlerAgentAnimationDriven_Activate(Holder* holder)
{
    holder->state = 0;
    if (holder->provider)
    {
        Form* found = holder->provider->QueryInterface(&IMovementMotionDrivenControl_TypeString);
        if (found)
        {
            found->Notify(0);
            holder->state = 1;
        }
    }
    Form* form = TESForm_GetFormByNumericID(holder->source->GetFormID());
    Ref* ref = form ? form->AsReference() : 0;
    holder->handle = ref ? ref->TESObjectREFR_GetHandle() : BSUntypedPointerHandle_21_5_hNull;
}
}   // namespace ns_MovementHandlerAgentAnimationDriven_Activate

// @f4 0x140280cb0
namespace ns_MovementHandlerAgentAnimationDriven_Deactivate {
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
    char reserved[0x34];
    MovementAnimationGraph* graph;
};

void MovementHandlerAgentAnimationDriven_Deactivate(AnimationMovementHandler* handler)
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
}   // namespace ns_MovementHandlerAgentAnimationDriven_Deactivate

// @f4 0x140280d10
namespace ns_MovementHandlerAgentAnimationDriven_RegisterWithController {
struct UnkObject {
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
    void* unk58;
};

void MovementHandlerAgentAnimationDriven_RegisterWithController(UnkObject* self, void* value) {
    self->unk58 = value;
}
}   // namespace ns_MovementHandlerAgentAnimationDriven_RegisterWithController

// @f4 0x140280d20
namespace ns_MovementHandlerAgentAnimationDriven_UnregisterWithController {
struct Obj {
    char m_pad_0x0[0x58];
    void* m_value;
};

void MovementHandlerAgentAnimationDriven_UnregisterWithController(Obj* self) { if (self->m_value) self->m_value = 0; }
}   // namespace ns_MovementHandlerAgentAnimationDriven_UnregisterWithController

// @f4 0x140280d40
namespace ns_MovementHandlerAgentAnimationDriven_GetAgentType {
extern int S2_MovementHandlerAgentAnimationDriven;
extern unsigned char typeString_MovementHandlerAgentAnimationDriven[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementHandlerAgentAnimationDriven_QClassAgentType_typeString();

void* MovementHandlerAgentAnimationDriven_GetAgentType()
{
    if ((S2_MovementHandlerAgentAnimationDriven & 1) == 0)
    {
        S2_MovementHandlerAgentAnimationDriven = S2_MovementHandlerAgentAnimationDriven | 1;
        BSFixedString_ctor_char(typeString_MovementHandlerAgentAnimationDriven, "Animation Driven Handler Agent");
        atexit_atonexit(atexit_MovementHandlerAgentAnimationDriven_QClassAgentType_typeString);
    }
    return typeString_MovementHandlerAgentAnimationDriven;
}
}   // namespace ns_MovementHandlerAgentAnimationDriven_GetAgentType

// @f4 0x140280da0
namespace ns_MovementHandlerAgentAnimationDriven_QClassAgentType {
extern int S2_MovementHandlerAgentAnimationDriven;
extern unsigned char typeString_MovementHandlerAgentAnimationDriven[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementHandlerAgentAnimationDriven_QClassAgentType_typeString();

void* MovementHandlerAgentAnimationDriven_QClassAgentType()
{
    if ((S2_MovementHandlerAgentAnimationDriven & 1) == 0)
    {
        S2_MovementHandlerAgentAnimationDriven = S2_MovementHandlerAgentAnimationDriven | 1;
        BSFixedString_ctor_char(typeString_MovementHandlerAgentAnimationDriven, "Animation Driven Handler Agent");
        atexit_atonexit(atexit_MovementHandlerAgentAnimationDriven_QClassAgentType_typeString);
    }
    return typeString_MovementHandlerAgentAnimationDriven;
}
}   // namespace ns_MovementHandlerAgentAnimationDriven_QClassAgentType

// @f4 0x140280e00
namespace ns_MovementHandlerAgentAnimationDriven_GetAgentSaveType {
// Returns a fixed byte-sized constant.
unsigned char MovementHandlerAgentAnimationDriven_GetAgentSaveType() { return 0x82; }
}   // namespace ns_MovementHandlerAgentAnimationDriven_GetAgentSaveType

// @f4 0x140280e10
namespace ns_MovementHandlerAgentAnimationDriven_QClassAgentSaveType {
// Returns a fixed flag byte.
unsigned char MovementHandlerAgentAnimationDriven_QClassAgentSaveType()
{
    return 0x82;
}
}   // namespace ns_MovementHandlerAgentAnimationDriven_QClassAgentSaveType
