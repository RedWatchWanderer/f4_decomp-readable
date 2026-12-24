// Functions of gamebryo/corelibs/nianimation/NiColorExtraDataController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <xmmintrin.h>
#include <type_traits>
#include <stdint.h>

// @f4 0x141c3a030
namespace ns_NiColorExtraDataController_CreatePoseInterpolator {
extern MemoryManager MemoryManager_Instance_cbuffer;extern int MemoryManager_Instance_uiinitFence;void MemoryManager_UpdateInitState(MemoryManager*,int*);typedef __m128 Value;struct Retained{void* field0;void* field8;void* field10;float x,y,z,w;Value GetValue()const{return _mm_loadu_ps(&x); }};struct Interpolator_NiColorInterpolator_ctor_NiColorA{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;Interpolator_NiColorInterpolator_ctor_NiColorA(const Value&) throw();};
struct Controller{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;Retained* retained;Interpolator_NiColorInterpolator_ctor_NiColorA* NiColorExtraDataController_CreatePoseInterpolator(unsigned short);};
Interpolator_NiColorInterpolator_ctor_NiColorA* Controller::NiColorExtraDataController_CreatePoseInterpolator(unsigned short index){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer,&MemoryManager_Instance_uiinitFence);void* memory=MemoryManager_Instance_cbuffer.Allocate(sizeof(Interpolator_NiColorInterpolator_ctor_NiColorA),0,false);if(memory)return new(memory)Interpolator_NiColorInterpolator_ctor_NiColorA(retained->GetValue());return 0;}
}   // namespace ns_NiColorExtraDataController_CreatePoseInterpolator

// @f4 0x141c3a0a0
namespace ns_NiColorExtraDataController_SynchronizePoseInterpolator {
// src: modding community (Gamebryo NiRTTI: name, then the base class's RTTI)
struct ColorControllerRTTI {
    const char* name;                  // 00
    const ColorControllerRTTI* base;   // 08
};

extern ColorControllerRTTI NiColorInterpolator_ms_RTTI;  // NiColorInterpolator::ms_RTTI (the class the interpolator must derive from)

// src: modding community (Gamebryo NiObject: GetRTTI is vtable slot 2)
class ColorControllerObject {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual const ColorControllerRTTI* GetRTTI();  // slot 2
};

// src: modding community (Gamebryo NiColorA)
struct NiColorA {
    float r;
    float g;
    float b;
    float a;
};

// src: reasoned layout: NiColorExtraData holds its color at +0x18
struct ColorExtraDataView {
    void* unk00;
    void* unk08;
    void* unk10;
    NiColorA color;  // 18
};

// src: RTTI (.?AVNiColorExtraDataController@@); fields from this function
struct ColorExtraDataControllerView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    ColorExtraDataView* extraData;  // 58
};

// src: modding community (Gamebryo NiIsKindOf, inlined)
inline bool IsKindOf(const ColorControllerRTTI* rtti, ColorControllerObject* object)
{
    if (!object) {
        return false;
    }
    for (const ColorControllerRTTI* r = object->GetRTTI(); r; r = r->base) {
        if (r == rtti) {
            return true;
        }
    }
    return false;
}

void NiColorInterpolator_SetPoseValue(ColorControllerObject* interpolator, NiColorA value);  // NiColorInterpolator::SetPoseValue (modding-community name)

// src: modding community (NiInterpController slot 59, overridden by NiColorExtraDataController) and RTTI. Gives the
// interpolator (when it is a NiColorInterpolator) the extra data's current color as its pose value.
void NiColorExtraDataController_SynchronizePoseInterpolator(ColorExtraDataControllerView* controller, ColorControllerObject* interpolator)
{
    ColorControllerObject* color;
    if (!interpolator) {
        color = 0;
    } else {
        bool kind = IsKindOf(&NiColorInterpolator_ms_RTTI, interpolator);
        color = kind ? interpolator : 0;
    }
    NiColorInterpolator_SetPoseValue(color, controller->extraData->color);
}
}   // namespace ns_NiColorExtraDataController_SynchronizePoseInterpolator

// @f4 0x141c3a120
namespace ns_NiColorExtraDataController_CreateBlendInterpolator {
struct MemoryManager;
struct ColorInterpolator;
struct ColorExtraDataController;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
ColorInterpolator* NiBlendColorInterpolator_ctor_bool_float_u_char(void* memory, bool useDefault, float time, bool initialize);

ColorInterpolator* NiColorExtraDataController_CreateBlendInterpolator(ColorExtraDataController* controller, void* target, bool useDefault,
                                void* context, float time, bool initialize)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x60, 0, false);
    return memory ? NiBlendColorInterpolator_ctor_bool_float_u_char(memory, useDefault, time, initialize) : 0;
}
}   // namespace ns_NiColorExtraDataController_CreateBlendInterpolator

// @f4 0x141c3a190
namespace ns_NiColorExtraDataController_ctor_void {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const NiColorExtraDataController_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiColorExtraDataController_ctor_void();
};
// Base class constructor.
void NiExtraDataController_ctor_void(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiColorExtraDataController_ctor_void()
{
    NiExtraDataController_ctor_void(this);
    vftable = NiColorExtraDataController_vftable;
    return this;
}
}   // namespace ns_NiColorExtraDataController_ctor_void

// @f4 0x141c3a1c0
namespace ns_NiColorExtraDataController_InterpolatorIsCorrectType {
// NiColorExtraDataController_InterpolatorIsCorrectType: calls virtual function 50 of the given object (this object is not used).
// src: reasoned (name unknown)
class Inner {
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
    virtual void Unk32();  // 190
};

struct Object {
    uint64_t unk00;  // 00

    void NiColorExtraDataController_InterpolatorIsCorrectType(Inner* a_object);
};

void Object::NiColorExtraDataController_InterpolatorIsCorrectType(Inner* a_object)
{
    a_object->Unk32();
}
}   // namespace ns_NiColorExtraDataController_InterpolatorIsCorrectType

// @f4 0x141c3a1e0
namespace ns_CreateNS_NiColorExtraDataController_Create {
void NiColorExtraDataController_CreateObject();

void CreateNS_NiColorExtraDataController_Create(void)
{
    NiColorExtraDataController_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiColorExtraDataController_Create

// @f4 0x141c3a1f0
namespace ns_NiColorExtraDataController_dtor {
void NiExtraDataController_dtor();

void NiColorExtraDataController_dtor(void)
{
    NiExtraDataController_dtor();
    return;
}
}   // namespace ns_NiColorExtraDataController_dtor

// @f4 0x141c3a200
namespace ns_NiColorExtraDataController_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiExtraDataController_dtor(void*, int);

void* NiColorExtraDataController_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiExtraDataController_dtor(apArg1, apArg2);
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
}   // namespace ns_NiColorExtraDataController_scalar_deleting_dtor

// @f4 0x141c3a260
namespace ns_NiColorExtraDataController_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiColorExtraDataController_ms_RTTI;

class NiColorExtraDataController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiColorExtraDataController::GetRTTI() const
{
    return &NiColorExtraDataController_ms_RTTI;
}
}   // namespace ns_NiColorExtraDataController_GetRTTI

// @f4 0x141c3a270
namespace ns_NiColorExtraData_GetValue {
// src: REASONED copies the observed fields in order.
uint32_t* CopyDword18To0And1CTo4And20To8And24ToC(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[6];
    dest[1] = src[7];
    dest[2] = src[8];
    dest[3] = src[9];
    return dest;
}
}   // namespace ns_NiColorExtraData_GetValue
