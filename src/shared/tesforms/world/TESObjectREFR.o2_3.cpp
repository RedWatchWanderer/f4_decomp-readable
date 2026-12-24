// Functions of shared/tesforms/world/TESObjectREFR in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <math.h>
#include "BSTArray.h"
#include <stdarg.h>
#include <string.h>

// @f4 0x1404081d0
namespace ns_TESObjectREFR_UpdateReference3DStencilRef {
// Finds the object currently tied to a reference (the thread's current one when it is the same
// reference), asks it for its target and, when that target is flagged, runs an update on it.

extern __declspec(thread) void* TESObjectREFR_pBackgroundLoadingRef;
extern __declspec(thread) void* TESObjectREFR_pBackgroundLoading3D;

class Handle;

class Owner {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual Handle* GetTarget();  // +0x20
};

struct Slot {
    uint64_t unk00;
    Owner* owner;  // +0x08
};

struct Reference {
    uint8_t unk00[0xf0];
    Slot* slot;  // +0xf0
};

struct Info {
    uint8_t unk00[0x18];
    uint32_t flags;  // +0x18
};

Info* BSXFlags_Find(Owner* owner);
void BSVisit_TraverseScenegraphNodes_lambda_6afb665b(Handle* target, uint8_t** result);

void TESObjectREFR_UpdateReference3DStencilRef(Reference* ref)
{
    Owner* owner;
    if ((void*)ref == TESObjectREFR_pBackgroundLoadingRef) {
        owner = (Owner*)TESObjectREFR_pBackgroundLoading3D;
    } else {
        owner = 0;
        if (ref->slot)
            owner = ref->slot->owner;
    }
    if (owner) {
        Handle* target = owner->GetTarget();
        if (target) {
            Info* info = BSXFlags_Find(owner);
            uint32_t bit = info ? (info->flags & 2) : 0;
            if (bit) {
                uint8_t flag = 0;
                uint8_t* flagPtr = &flag;
                BSVisit_TraverseScenegraphNodes_lambda_6afb665b(target, &flagPtr);
            }
        }
    }
}
}   // namespace ns_TESObjectREFR_UpdateReference3DStencilRef

// @f4 0x140408270
namespace ns_TESObjectREFR_ReplaceModel {
extern "C" void TESNPC_ReplaceRefModel(void* a, void* b);

struct Cls {
    void** vtable;
    uint8_t unk08[0xd8];
    void* unk_e0;
};

struct Cls_e0 {
    uint8_t unk00[0x1a];
    uint8_t unk1a;
};

extern "C" bool TESObjectREFR_ReplaceModel(Cls* self)
{
    void** vtbl = self->vtable;
    void* rdi = self->unk_e0;
    void* rax = reinterpret_cast<void*(*)(void*)>(vtbl[0x510 / 8])(self);
    Cls_e0* rcx = static_cast<Cls_e0*>(self->unk_e0);
    if (rcx->unk1a == 0x2d) {
        if (*reinterpret_cast<void**>(rax) != nullptr) {
            TESNPC_ReplaceRefModel(rdi, self);
            void** vtbl2 = self->vtable;
            reinterpret_cast<void(*)(void*)>(vtbl2[0x500 / 8])(self);
        }
        return true;
    }
    void** vtbl3 = *reinterpret_cast<void***>(rcx);
    return reinterpret_cast<bool(*)(void*)>(vtbl3[0x290 / 8])(rcx);
}
}   // namespace ns_TESObjectREFR_ReplaceModel

// @f4 0x1404082e0
namespace ns_TESObjectREFR_GetHasMandatoryAnimUpdate {
class DispatchInterface_c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual void ReservedSlot26() = 0;
    virtual void ReservedSlot27() = 0;
    virtual void ReservedSlot28() = 0;
    virtual void ReservedSlot29() = 0;
    virtual void ReservedSlot30() = 0;
    virtual void ReservedSlot31() = 0;
    virtual void ReservedSlot32() = 0;
    virtual void ReservedSlot33() = 0;
    virtual void ReservedSlot34() = 0;
    virtual void ReservedSlot35() = 0;
    virtual void ReservedSlot36() = 0;
    virtual uint64_t Invoke() = 0;
};

uint8_t TESObjectREFR_GetHasMandatoryAnimUpdate(uint64_t arg1)
{
    uint8_t result;
    const uint64_t callResult121 = reinterpret_cast<DispatchInterface_c*>(arg1)->Invoke();
    if (!(static_cast<uint8_t>(callResult121) == 0)) {
        result = 1;
    } else {
        const uint64_t value301 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe0);
        const uint8_t value371 = *reinterpret_cast<const uint8_t*>(value301 + 0x1a);
        if (!(value371 != 0x20)) {
            const uint8_t value431 = *reinterpret_cast<const uint8_t*>(value301 + 0x130);
            result = ((static_cast<uint8_t>(static_cast<uint32_t>(value431)) >> 1) & 1);
        } else {
            result = 0;
        }
    }
    return result;
}
}   // namespace ns_TESObjectREFR_GetHasMandatoryAnimUpdate

// @f4 0x140408330
namespace ns_TESObjectREFR_GetModelLength {
class Object;
struct Result0;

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
	virtual Result0* V144();
};

struct Member8_Result0
{
	char data[0x8];
};

struct Result0
{
	char pad00[0x8];
	Member8_Result0 k8;
};

void BSFixedString_QLength(void*);

void TESObjectREFR_GetModelLength(Object* apThis)
{
	Result0* r0 = apThis->V144();
	Result0* v0 = r0;
	if (v0)
	{
	BSFixedString_QLength(&v0->k8);
	return;
	}
}
}   // namespace ns_TESObjectREFR_GetModelLength

// @f4 0x140408360
namespace ns_TESObjectREFR_GetModel {
struct B {
    virtual void b0();
    virtual void b1();
    virtual void b2();
    virtual void b3();
    virtual void b4();
    virtual void b5();
    virtual void b6();
    virtual void* target();
};

struct A {
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual void d8();
    virtual void d9();
    virtual void d10();
    virtual void d11();
    virtual void d12();
    virtual void d13();
    virtual void d14();
    virtual void d15();
    virtual void d16();
    virtual void d17();
    virtual void d18();
    virtual void d19();
    virtual void d20();
    virtual void d21();
    virtual void d22();
    virtual void d23();
    virtual void d24();
    virtual void d25();
    virtual void d26();
    virtual void d27();
    virtual void d28();
    virtual void d29();
    virtual void d30();
    virtual void d31();
    virtual void d32();
    virtual void d33();
    virtual void d34();
    virtual void d35();
    virtual void d36();
    virtual void d37();
    virtual void d38();
    virtual void d39();
    virtual void d40();
    virtual void d41();
    virtual void d42();
    virtual void d43();
    virtual void d44();
    virtual void d45();
    virtual void d46();
    virtual void d47();
    virtual void d48();
    virtual void d49();
    virtual void d50();
    virtual void d51();
    virtual void d52();
    virtual void d53();
    virtual void d54();
    virtual void d55();
    virtual void d56();
    virtual void d57();
    virtual void d58();
    virtual void d59();
    virtual void d60();
    virtual void d61();
    virtual void d62();
    virtual void d63();
    virtual void d64();
    virtual void d65();
    virtual void d66();
    virtual void d67();
    virtual void d68();
    virtual void d69();
    virtual void d70();
    virtual void d71();
    virtual void d72();
    virtual void d73();
    virtual void d74();
    virtual void d75();
    virtual void d76();
    virtual void d77();
    virtual void d78();
    virtual void d79();
    virtual void d80();
    virtual void d81();
    virtual void d82();
    virtual void d83();
    virtual void d84();
    virtual void d85();
    virtual void d86();
    virtual void d87();
    virtual void d88();
    virtual void d89();
    virtual void d90();
    virtual void d91();
    virtual void d92();
    virtual void d93();
    virtual void d94();
    virtual void d95();
    virtual void d96();
    virtual void d97();
    virtual void d98();
    virtual void d99();
    virtual void d100();
    virtual void d101();
    virtual void d102();
    virtual void d103();
    virtual void d104();
    virtual void d105();
    virtual void d106();
    virtual void d107();
    virtual void d108();
    virtual void d109();
    virtual void d110();
    virtual void d111();
    virtual void d112();
    virtual void d113();
    virtual void d114();
    virtual void d115();
    virtual void d116();
    virtual void d117();
    virtual void d118();
    virtual void d119();
    virtual void d120();
    virtual void d121();
    virtual void d122();
    virtual void d123();
    virtual void d124();
    virtual void d125();
    virtual void d126();
    virtual void d127();
    virtual void d128();
    virtual void d129();
    virtual void d130();
    virtual void d131();
    virtual void d132();
    virtual void d133();
    virtual void d134();
    virtual void d135();
    virtual void d136();
    virtual void d137();
    virtual void d138();
    virtual void d139();
    virtual void d140();
    virtual void d141();
    virtual void d142();
    virtual void d143();
    virtual B* getB();
};

void* TESObjectREFR_GetModel(A* self) {
    void* r = 0;
    B* p = self->getB();
    if (p) r = p->target();
    return r;
}
}   // namespace ns_TESObjectREFR_GetModel

// @f4 0x140408390
namespace ns_TESObjectREFR_GetModelBoundSize {
extern "C" float TESBoundObject_GetBoundSize(void* rcx);

extern "C" {
    extern float real_3f800000;
}

struct Obj {
    uint8_t unk00[0xe0];
    void* unk_e0;
};

extern "C" float TESObjectREFR_GetModelBoundSize(Obj* self)
{
    void* ptr = self->unk_e0;
    if (ptr != nullptr)
    {
        return TESBoundObject_GetBoundSize(ptr);
    }
    return real_3f800000;
}
}   // namespace ns_TESObjectREFR_GetModelBoundSize

// @f4 0x1404083b0
namespace ns_TESObjectREFR_GetModelBoundXYSize {
extern "C" float TESBoundObject_GetBoundXYSize(void* rcx);

extern "C" {
    extern float real_3f800000;
}

struct Obj {
    uint8_t unk00[0xe0];
    void* unkE0;
};

extern "C" float TESObjectREFR_GetModelBoundXYSize(Obj* self)
{
    void* ptr = self->unkE0;
    if (ptr != nullptr)
    {
        return TESBoundObject_GetBoundXYSize(ptr);
    }
    return real_3f800000;
}
}   // namespace ns_TESObjectREFR_GetModelBoundXYSize

// @f4 0x1404083d0
namespace ns_TESObjectREFR_GetModelBoundHeight {
class Bound
{
public:
    NiPoint3 TESBoundObject_GetBoundMax() const;     // maximum corner
    NiPoint3 TESBoundObject_GetBoundMin() const;     // minimum corner
};

extern float real_3f800000;             // 1.0

class Reference
{
public:
    float TESObjectREFR_GetModelBoundHeight() const;

    char pad000[0xE0];
    Bound* bound;             // 0xE0
};

// Height of the bound (max z - min z), 1.0 without one.
float Reference::TESObjectREFR_GetModelBoundHeight() const
{
    Bound* box = bound;
    if (box)
        return box->TESBoundObject_GetBoundMax().z - box->TESBoundObject_GetBoundMin().z;
    return real_3f800000;
}
}   // namespace ns_TESObjectREFR_GetModelBoundHeight

// @f4 0x140408430
namespace ns_TESObjectREFR_GetTESModel {
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESFileArray;

class TESForm : public BaseFormComponent {
public:
    enum FormType { kNPC = 0x2d };
    FormType GetFormType() const { return static_cast<FormType>(cFormType); }

private:
    const TESFileArray* sourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class TESBoundObject : public TESForm {};

class BSFixedString {
public:
    unsigned int QLength() const;

private:
    const char* data;
};

namespace BSResource {
struct ID;
}

class TESModel : public BaseFormComponent {
public:
    bool HasModel() const { return model.QLength() != 0; }

private:
    BSFixedString model;
    BSResource::ID* textures;
    BSResource::ID* materials;
    uint32_t* addons;
    uint8_t textureCount, alternateTextureCount, addonCount, materialCount;
    uint8_t flags;
};

class BGSMaterialSwap;
class BGSModelMaterialSwap : public TESModel {
    BGSMaterialSwap* materialSwap;
    float colorRemappingIndex;
};

enum SEX { kMale, kFemale };

class TESNPC : public TESBoundObject {
public:
    SEX GetSex();
};

class TESRace : public TESForm {
public:
    char raceComponents[0xa0];
    TESModel pSkeletonModel[2];
};

class ExtraDataList {
public:
    TESModel* GetModelSwap() const;
};

class TESBipedModelForm {
public:
    BGSModelMaterialSwap* GetWorldTESModel(SEX sex);
};

struct ArmorFormView;
void* GetArmorComponentFromForm(ArmorFormView* form);

class TESObjectREFR : public TESForm {
public:
    virtual TESModel* GetTESModel() const;
    TESForm* GetOwner() const;

private:
    TESRace* GetRace() const
    {
        struct RaceVTable {
            const void* precedingMethods[145];
            TESRace* (*getRace)(const TESObjectREFR*);
        };
        return (*reinterpret_cast<const RaceVTable* const*>(this))->getRace(this);
    }

    char referenceFields[0xc0];
    TESBoundObject* objectReference;
    char beforeExtraList[0x18];
    ExtraDataList* spExtraList;
};

// src: PC_PDB_2019 0x140408430
TESModel* TESObjectREFR::GetTESModel() const
{
    TESModel* model = spExtraList->GetModelSwap();
    if (model)
        return model;

    TESBoundObject* base = objectReference;
    SEX sex = kMale;
    if (base) {
        if (base->GetFormType() != TESForm::kNPC) {
            model = dynamic_cast<TESModel*>(base);
        } else if (TESRace* race = GetRace()) {
            model = &race->pSkeletonModel[static_cast<TESNPC*>(base)->GetSex()];
            if (!model->HasModel())
                model = &race->pSkeletonModel[kMale];
        } else {
            model = nullptr;
        }
        if (model)
            return model;
    }
    TESBipedModelForm* armorModel = static_cast<TESBipedModelForm*>(
        GetArmorComponentFromForm(reinterpret_cast<ArmorFormView*>(objectReference)));
    if (armorModel) {
        TESForm* owner = GetOwner();
        if (owner && owner->GetFormType() == TESForm::kNPC)
            sex = static_cast<TESNPC*>(owner)->GetSex();
        return armorModel->GetWorldTESModel(sex);
    }
    return model;
}
}   // namespace ns_TESObjectREFR_GetTESModel

// @f4 0x140408550
namespace ns_TESObjectREFR_GetVisualsRace {
uint64_t TESObjectREFR_GetVisualsRace(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe0);
    if (!(value1 == 0)) {
        const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + 0x1a);
        if (!(value2 != 0x2d)) {
            const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1 + 0x1b8);
            return value3;
        }
        return static_cast<uint64_t>(0);
    }
    return static_cast<uint64_t>(0);
}
}   // namespace ns_TESObjectREFR_GetVisualsRace

// @f4 0x140408580
namespace ns_TESObjectREFR_FindReferenceFor3D {
struct TESObjectREFR;
struct ProcessLists;

class ProcessListsVT {
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00a();
    virtual void Unk00b();
    virtual void Unk00c();
    virtual void Unk00d();
    virtual void Unk00e();
    virtual void Unk00f();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01a();
    virtual void Unk01b();
    virtual void Unk01c();
    virtual void Unk01d();
    virtual void Unk01e();
    virtual void Unk01f();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02a();
    virtual void Unk02b();
    virtual void Unk02c();
    virtual void Unk02d();
    virtual void Unk02e();
    virtual void Unk02f();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk03a();
    virtual void Unk03b();
    virtual void Unk03c();
    virtual void Unk03d();
    virtual void Unk03e();
    virtual void Unk03f();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk04a();
    virtual void Unk04b();
    virtual void Unk04c();
    virtual void Unk04d();
    virtual void Unk04e();
    virtual void Unk04f();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk05a();
    virtual void Unk05b();
    virtual void Unk05c();
    virtual void Unk05d();
    virtual void Unk05e();
    virtual void Unk05f();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk06a();
    virtual void Unk06b();
    virtual void Unk06c();
    virtual void Unk06d();
    virtual void Unk06e();
    virtual void Unk06f();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk07a();
    virtual void Unk07b();
    virtual void Unk07c();
    virtual void Unk07d();
    virtual void Unk07e();
    virtual void Unk07f();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk08a();
    virtual TESObjectREFR* GetPlayer(bool full);
};

extern ProcessListsVT* pPlayer_2;

struct TESForm {
    uint8_t unk00[0x1a];
    uint8_t formType;
};

struct OwnerData {
    uint8_t unk000[0xe0];
    TESForm* baseForm;
};

struct OwnerInfo {
    uint8_t unk000[0x110];
    OwnerData* owner;
};

class SceneNode {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual OwnerInfo* GetOwnerInfo();

    bool HasOwner() const { return (flags >> 14) & 1; }

    uint8_t unk008[0x20];
    SceneNode* parent;
    uint8_t unk030[0xd8];
    uint64_t flags;
};

// Finds the owner of the node's branch (the outermost one of type 0x2c).
OwnerData* TESObjectREFR_FindReferenceFor3D(SceneNode* node) {
    OwnerData* result = 0;
    TESObjectREFR* player = 0;
    if (pPlayer_2) {
        player = pPlayer_2->GetPlayer(true);
    }
    for (; node && !result; node = node->parent) {
        if (reinterpret_cast<TESObjectREFR*>(node) == player) {
            return reinterpret_cast<OwnerData*>(pPlayer_2);
        }
        if (node->HasOwner()) {
            OwnerInfo* info = node->GetOwnerInfo();
            if (info) {
                result = info->owner;
                if (result) {
                    if (result->baseForm && result->baseForm->formType == 0x2c) {
                        OwnerData* outer = TESObjectREFR_FindReferenceFor3D(node->parent);
                        if (outer) {
                            result = outer;
                        }
                    }
                    return result;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_TESObjectREFR_FindReferenceFor3D

// @f4 0x140408660
namespace ns_TESObjectREFR_ShouldAttachLightsFor3D {
extern "C" void* TESObjectREFR_FindReferenceFor3D();
extern "C" bool TES_IsCellLoaded(void* a, void* b, bool c);
extern "C" void* tes_2;

struct Cls {
    uint8_t unk00[0x20];
    uint8_t unk20[8];
    volatile long refCount;
    uint8_t unk2c[0x8c];
    void* unk_b8;
    uint8_t unk_c0[0x30];
    void* unk_f0;
};

struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" bool TESObjectREFR_ShouldAttachLightsFor3D()
{
    bool result = false;
    void* ptr = TESObjectREFR_FindReferenceFor3D();
    if (ptr != nullptr) {
        Cls* obj = static_cast<Cls*>(ptr);
        _InterlockedIncrement(&obj->refCount);
        void** vtbl = *reinterpret_cast<void***>(obj);
        void* r = reinterpret_cast<void*(*)(void*)>(vtbl[0x8c])(obj);
        if (r != nullptr) {
            void* rdx = obj->unk_b8;
            if (rdx != nullptr) {
                if (TES_IsCellLoaded(tes_2, rdx, true)) {
                    result = true;
                } else {
                    void* rax = obj->unk_f0;
                    if (rax != nullptr) {
                        *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(rax) + 0x20) |= 0x4000;
                    }
                }
            } else {
                void* rax = obj->unk_f0;
                if (rax != nullptr) {
                    *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(rax) + 0x20) |= 0x4000;
                }
            }
        }
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(obj) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl2 = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl2[1])(rc);
        }
    }
    return result;
}
}   // namespace ns_TESObjectREFR_ShouldAttachLightsFor3D

// @f4 0x140408700
namespace ns_TESObjectREFR_SetOrientation {
struct NiMatrix3
{
    void ToEulerAnglesZXY(float& z, float& x, float& y) const;
    void ToEulerAnglesXYZ(float& x, float& y, float& z) const;
};

// Reference with its rotation angles at +0xC0; actors (form type 0x41) use the ZXY order.
struct TESObjectREFR
{
    uint8_t unk00[0x1a];
    uint8_t formType;
    uint8_t unk1b[0xc0 - 0x1b];
    NiPoint3 angle;

    TESObjectREFR* AsActor() { return formType == 0x41 ? this : 0; }
    void SetOrientation(const NiMatrix3& rotation);
};

void TESObjectREFR::SetOrientation(const NiMatrix3& rotation)
{
    if (AsActor())
        rotation.ToEulerAnglesZXY(angle.z, angle.x, angle.y);
    else
        rotation.ToEulerAnglesXYZ(angle.x, angle.y, angle.z);
}
}   // namespace ns_TESObjectREFR_SetOrientation

// @f4 0x140408760
namespace ns_TESObjectREFR_SetOrientationSlow {
class NiMatrix3;

struct RefrAngle {
    float x, y, z;
};

// The reference fields used here: the form type byte and the rotation angles.
struct RotatedReference {
    char formHeader[0x1a];
    uint8_t formType;
    char refrData[0xc0 - 0x1b];
    RefrAngle angle;
};

// Matrix to Euler angles, in the actor's rotation order and in the general one.
void NiMatrix3_SlowToEulerAngleZXY(const NiMatrix3* rotation, RefrAngle* angle);
void NiMatrix3_SlowToEulerAngleXYZ(const NiMatrix3* rotation, RefrAngle* angle);

// src: reasoned name (actors, form type 0x41, convert the rotation in their own axis order)
void RotatedReference_SetAngleFromMatrix(RotatedReference* ref, const NiMatrix3* rotation)
{
    RotatedReference* actor = ref->formType == 0x41 ? ref : 0;
    if (actor) {
        NiMatrix3_SlowToEulerAngleZXY(rotation, &ref->angle);
    } else {
        NiMatrix3_SlowToEulerAngleXYZ(rotation, &ref->angle);
    }
}
}   // namespace ns_TESObjectREFR_SetOrientationSlow

// @f4 0x140408790
namespace ns_TESObjectREFR_GetOrientation {
struct NiPoint4
{
    float x;
    float y;
    float z;
    float w;
};

// src: PC_PDB_2019 (NiMatrix3)
class NiMatrix3
{
public:
    void FromEulerAnglesXYZ(float fXAngle, float fYAngle, float fZAngle);
    void FromEulerAnglesZXY(float fZAngle, float fXAngle, float fYAngle);

    NiPoint4 m_pEntry[3];
};

struct OBJ_REFR
{
    NiPoint3 angle;
    NiPoint3 location;
    void* pObjectReference;
    uint64_t unk20;
    uint64_t unk28;
};

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm
{
public:
    virtual ~TESForm();

    uint32_t unk08;
    uint32_t unk0C;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t unk18;
    uint8_t formType;
    uint8_t unk1B;
    uint32_t unk1C;

    bool IsDead() const { return (formFlags >> 9) & 1; }
};

class Actor;

// src: PC_PDB_2019 (TESObjectREFR, reduced)
class TESObjectREFR : public TESForm
{
public:
    NiMatrix3& GetOrientation(NiMatrix3& arRot) const;

    const Actor* AsActor() const
    {
        return (formType == 0x41) ? reinterpret_cast<const Actor*>(this) : 0;
    }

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
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    OBJ_REFR data;
};

namespace ActorUtils
{
bool IsImmobile(const TESObjectREFR& arRef);
}

// src: PC_PDB_2019 0x140408790
NiMatrix3& TESObjectREFR::GetOrientation(NiMatrix3& arRot) const
{
    if (AsActor())
    {
        bool bUseFull = ActorUtils::IsImmobile(*this);
        if (!bUseFull)
        {
            const Actor* pActor = AsActor();
            if (pActor)
                bUseFull = IsDead();
        }
        if (bUseFull)
        {
            arRot.FromEulerAnglesZXY(data.angle.z, data.angle.x, data.angle.y);
        }
        else
        {
            arRot.FromEulerAnglesZXY(data.angle.z, 0.0f, 0.0f);
        }
    }
    else
    {
        arRot.FromEulerAnglesXYZ(data.angle.x, data.angle.y, data.angle.z);
    }
    return arRot;
}
}   // namespace ns_TESObjectREFR_GetOrientation

// @f4 0x140408850
namespace ns_TESObjectREFR_GetTransform {
uint64_t TESObjectREFR_GetOrientation();
float TESObjectREFR_GetScale(uint64_t);

float TESObjectREFR_GetTransform(uint64_t arg1, uint64_t arg2)
{
    TESObjectREFR_GetOrientation();
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0xd0);
    *reinterpret_cast<uint32_t*>(arg2 + 0x30) = value2;
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg1 + 0xd4);
    *reinterpret_cast<uint32_t*>(arg2 + 0x34) = value4;
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg1 + 0xd8);
    *reinterpret_cast<uint32_t*>(arg2 + 0x38) = value6;
    const float callResult2 = TESObjectREFR_GetScale(arg1);
    *reinterpret_cast<float*>(arg2 + 0x3c) = callResult2;
    return callResult2;
}
}   // namespace ns_TESObjectREFR_GetTransform

// @f4 0x1404088a0
namespace ns_TESObjectREFR_GetPhysicsTransform {
extern "C" void TESObjectREFR_GetOrientation(void* self);
extern "C" float TESObjectREFR_GetScale(void* self);

struct Target {
    uint8_t unk00[0x30];
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    float unk3c;
};

struct Source {
    uint8_t unk00[0xd0];
    uint32_t unkD0;
    uint32_t unkD4;
    uint32_t unkD8;
};

extern "C" void TESObjectREFR_GetPhysicsTransform(Source* self, Target* out)
{
    TESObjectREFR_GetOrientation(self);
    out->unk30 = self->unkD0;
    out->unk34 = self->unkD4;
    out->unk38 = self->unkD8;
    out->unk3c = TESObjectREFR_GetScale(self);
}
}   // namespace ns_TESObjectREFR_GetPhysicsTransform

// @f4 0x1404088f0
namespace ns_TESObjectREFR_GetBoundMin {
class BSFixedString;
class NiExtraData;

class NiPoint3_1404089d0
{
public:
    NiPoint3_1404089d0() {}
    NiPoint3_1404089d0(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3_1404089d0(const NiPoint3_1404089d0& kPt) : x(kPt.x), y(kPt.y), z(kPt.z) {}

    NiPoint3_1404089d0 operator-(const NiPoint3_1404089d0& kPt) const
    {
        NiPoint3_1404089d0 kDiff(*this);
        kDiff.x -= kPt.x;
        kDiff.y -= kPt.y;
        kDiff.z -= kPt.z;
        return kDiff;
    }

    float x;
    float y;
    float z;
};

class NiObjectNET_1404089d0
{
public:
    virtual ~NiObjectNET_1404089d0();
    virtual void DeleteThis();

    NiExtraData* NiObjectNET_GetExtraData(const BSFixedString& kKey) const;

    long m_uiRefCount;
};

class NiAVObject : public NiObjectNET_1404089d0
{
};

class BSBound
{
public:
    char pad00[0x18];
    NiPoint3_1404089d0 kCenter;
    NiPoint3_1404089d0 kExtents;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }
    ~NiPointer()
    {
        if (m_pObject) {
            long lCount = _InterlockedDecrement(&m_pObject->m_uiRefCount);
            if (lCount == 0)
                m_pObject->DeleteThis();
        }
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class TESBoundObject
{
public:
    NiPoint3_1404089d0 TESBoundObject_GetBoundMin() const;
};

class TESObjectREFR_1404089d0;

struct LOADED_REF_DATA
{
    char pad00[0x8];
    NiAVObject* data3D;
};

extern __declspec(thread) NiAVObject* TESObjectREFR_pBackgroundLoading3D;
extern __declspec(thread) TESObjectREFR_1404089d0* TESObjectREFR_pBackgroundLoadingRef;

extern BSFixedString BSBound_TagS;

class TESObjectREFR_1404089d0
{
public:
    virtual NiPoint3_1404089d0 TESObjectREFR_GetBoundMin() const throw();

    NiAVObject* Get3D() const
    {
        NiAVObject* p3D = 0;
        if (this == TESObjectREFR_pBackgroundLoadingRef)
            p3D = TESObjectREFR_pBackgroundLoading3D;
        else if (loadedData)
            p3D = loadedData->data3D;
        return p3D;
    }

    char pad008[0xd8];
    TESBoundObject* pObjectReference;
    char pad0E8[0x8];
    LOADED_REF_DATA* loadedData;
};

NiPoint3_1404089d0 TESObjectREFR_1404089d0::TESObjectREFR_GetBoundMin() const throw()
{
    NiPointer<NiAVObject> sp3D(Get3D());
    if (sp3D) {
        BSBound* pBound = (BSBound*)sp3D->NiObjectNET_GetExtraData(BSBound_TagS);
        if (pBound) {
            NiPoint3_1404089d0 kMin = pBound->kCenter - pBound->kExtents;
            return kMin;
        }
    }
    return pObjectReference->TESBoundObject_GetBoundMin();
}
}   // namespace ns_TESObjectREFR_GetBoundMin

// @f4 0x1404089d0
namespace ns_TESObjectREFR_GetBoundMax_void {
// addr: 0x1404089d0
// src: PC_PDB_2019 0x1404089d0
// src: reasoned from the reference layout and bound extra data
// TESObjectREFR::GetBoundMax: the maximum corner of the reference's bounds, from the loaded 3D's bound extra data
// (center + extents) when there is one, else from the base object.

class BSFixedString;
class NiExtraData;

// src: PC_PDB_2019 (NiPoint3_1404089d0)
class NiPoint3_1404089d0
{
public:
    NiPoint3_1404089d0() {}
    NiPoint3_1404089d0(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}

    NiPoint3_1404089d0 operator+(const NiPoint3_1404089d0& kPt) const
    {
        NiPoint3_1404089d0 kSum(*this);
        kSum.x += kPt.x;
        kSum.y += kPt.y;
        kSum.z += kPt.z;
        return kSum;
    }
    NiPoint3_1404089d0(const NiPoint3_1404089d0& kPt) : x(kPt.x), y(kPt.y), z(kPt.z) {}

    float x;
    float y;
    float z;
};

// src: PC_PDB_2019 (NiRefObject + NiObjectNET_1404089d0, only what this function uses)
class NiObjectNET_1404089d0
{
public:
    virtual ~NiObjectNET_1404089d0();
    virtual void DeleteThis();

    // NiObjectNET::GetExtraData
    NiExtraData* NiObjectNET_GetExtraData(const BSFixedString& kKey) const;

    long m_uiRefCount;  // 08
};

class NiAVObject : public NiObjectNET_1404089d0
{
};

// src: PC_PDB_2019 (BSBound extra data: a box as center + half extents)
class BSBound
{
public:
    char pad00[0x18];
    NiPoint3_1404089d0 kCenter;   // 18
    NiPoint3_1404089d0 kExtents;  // 24
};

// src: Gamebryo NiPointer
template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }
    ~NiPointer()
    {
        if (m_pObject) {
            long lCount = _InterlockedDecrement(&m_pObject->m_uiRefCount);
            if (lCount == 0)
                m_pObject->DeleteThis();
        }
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};


// src: PC_PDB_2019
class TESBoundObject
{
public:
    NiPoint3_1404089d0 TESBoundObject_GetBoundMax() const;  // TESBoundObject::GetBoundMax (not in the symbol map yet)
};

class TESObjectREFR_1404089d0;

// src: PC_PDB_2019 (TESObjectREFR_1404089d0::LoadedData, only what this function uses)
struct LOADED_REF_DATA
{
    char pad00[0x8];
    NiAVObject* data3D;  // 08
};

extern __declspec(thread) TESObjectREFR_1404089d0* TESObjectREFR_pBackgroundLoadingRef;  // this thread's player-in-first-person reference
extern __declspec(thread) NiAVObject* TESObjectREFR_pBackgroundLoading3D;     // its first-person 3D
extern BSFixedString BSBound_TagS;                      // "BBX" (the bound extra data's name)

// src: PC_PDB_2019 (TESObjectREFR_1404089d0, only what this function uses)
class TESObjectREFR_1404089d0
{
public:
    virtual NiPoint3_1404089d0 TESObjectREFR_GetBoundMax_void() const throw();

    NiAVObject* Get3D() const
    {
        NiAVObject* p3D = 0;
        if (this == TESObjectREFR_pBackgroundLoadingRef)
            p3D = TESObjectREFR_pBackgroundLoading3D;
        else if (loadedData)
            p3D = loadedData->data3D;
        return p3D;
    }

    char pad008[0xd8];
    TESBoundObject* pObjectReference;  // 0e0
    char pad0E8[0x8];
    LOADED_REF_DATA* loadedData;       // 0f0
};

NiPoint3_1404089d0 TESObjectREFR_1404089d0::TESObjectREFR_GetBoundMax_void() const throw()
{
    NiPointer<NiAVObject> sp3D(Get3D());
    if (sp3D) {
        BSBound* pBound = (BSBound*)sp3D->NiObjectNET_GetExtraData(BSBound_TagS);
        if (pBound) {
            NiPoint3_1404089d0 kMax = pBound->kCenter + pBound->kExtents;
            return kMax;
        }
    }
    return pObjectReference->TESBoundObject_GetBoundMax();
}
}   // namespace ns_TESObjectREFR_GetBoundMax_void

// @f4 0x140408ab0
namespace ns_TESObjectREFR_GetBoundMax_NiAVObject {
// Type descriptor passed to the cast/lookup NiObjectNET_GetExtraData.
extern char BSBound_TagS;
// Default position (three consecutive floats), also used by MovementPlannerAgentReturnDataSmallDelta_ctor.
extern const float NiPoint3_ZERO_2;
extern const float NiPoint3_ZERO_y;
extern const float NiPoint3_ZERO_z;

struct Vec3
{
    float x, y, z;

    Vec3() {}
    Vec3(float px, float py, float pz) : x(px), y(py), z(pz) {}

    Vec3 operator+(const Vec3& other) const
    {
        Vec3 sum;
        sum.x = x + other.x;
        sum.y = y + other.y;
        sum.z = z + other.z;
        return sum;
    }
};

struct Bound
{
    char pad00[0x18];
    Vec3 origin;   // 0x18
    Vec3 offset;   // 0x24
};

Bound* NiObjectNET_GetExtraData(void* object, void* type) throw();

// Returns origin + offset of the object's bound, or the default position when the object has none.
Vec3 TESObjectREFR_GetBoundMax_NiAVObject(void* object)
{
    Bound* bound = object ? NiObjectNET_GetExtraData(object, &BSBound_TagS) : 0;
    if (bound)
    {
        Vec3 origin = bound->origin;
        return origin + bound->offset;
    }
    return Vec3(NiPoint3_ZERO_2, NiPoint3_ZERO_y, NiPoint3_ZERO_z);
}
}   // namespace ns_TESObjectREFR_GetBoundMax_NiAVObject

// @f4 0x140408b40
namespace ns_TESObjectREFR_GetBoundCenter {
struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& o) { y = o.y; z = o.z; x = o.x; return *this; }
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator+(const NiPoint3& o) const { return NiPoint3(x + o.x, y + o.y, z + o.z); }
    NiPoint3 operator*(float s) const { return NiPoint3(x * s, y * s, z * s); }
};

class TESObjectREFR {
public:
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void vfn6();
    virtual void vfn7();
    virtual void vfn8();
    virtual void vfn9();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16();
    virtual void vfn17();
    virtual void vfn18();
    virtual void vfn19();
    virtual void vfn20();
    virtual void vfn21();
    virtual void vfn22();
    virtual void vfn23();
    virtual void vfn24();
    virtual void vfn25();
    virtual void vfn26();
    virtual void vfn27();
    virtual void vfn28();
    virtual void vfn29();
    virtual void vfn30();
    virtual void vfn31();
    virtual void vfn32();
    virtual void vfn33();
    virtual void vfn34();
    virtual void vfn35();
    virtual void vfn36();
    virtual void vfn37();
    virtual void vfn38();
    virtual void vfn39();
    virtual void vfn40();
    virtual void vfn41();
    virtual void vfn42();
    virtual void vfn43();
    virtual void vfn44();
    virtual void vfn45();
    virtual void vfn46();
    virtual void vfn47();
    virtual void vfn48();
    virtual void vfn49();
    virtual void vfn50();
    virtual void vfn51();
    virtual void vfn52();
    virtual void vfn53();
    virtual void vfn54();
    virtual void vfn55();
    virtual void vfn56();
    virtual void vfn57();
    virtual void vfn58();
    virtual void vfn59();
    virtual void vfn60();
    virtual void vfn61();
    virtual void vfn62();
    virtual void vfn63();
    virtual void vfn64();
    virtual void vfn65();
    virtual void vfn66();
    virtual void vfn67();
    virtual void vfn68();
    virtual void vfn69();
    virtual void vfn70();
    virtual void vfn71();
    virtual void vfn72();
    virtual void vfn73();
    virtual void vfn74();
    virtual void vfn75();
    virtual void vfn76();
    virtual void vfn77();
    virtual void vfn78();
    virtual void vfn79();
    virtual void vfn80();
    virtual void vfn81();
    virtual void vfn82();
    virtual void vfn83();
    virtual void vfn84();
    virtual void vfn85();
    virtual void vfn86();
    virtual void vfn87();
    virtual void vfn88();
    virtual void vfn89();
    virtual void vfn90();
    virtual void vfn91();
    virtual void vfn92();
    virtual void vfn93();
    virtual void vfn94();
    virtual void vfn95();
    virtual void vfn96();
    virtual void vfn97();
    virtual void vfn98();
    virtual void vfn99();
    virtual void vfn100();
    virtual void vfn101();
    virtual void vfn102();
    virtual void vfn103();
    virtual void vfn104();
    virtual void vfn105();
    virtual void vfn106();
    virtual void vfn107();
    virtual void vfn108();
    virtual void vfn109();
    virtual void vfn110();
    virtual void vfn111();
    virtual void vfn112();
    virtual void vfn113();
    virtual void vfn114();
    virtual void vfn115();
    virtual void vfn116();
    virtual void vfn117();
    virtual void vfn118();
    virtual void vfn119();
    virtual void vfn120();
    virtual void vfn121();
    virtual void vfn122();
    virtual void vfn123();
    virtual void vfn124();
    virtual void vfn125();
    virtual void vfn126();
    virtual void vfn127();
    virtual void vfn128();
    virtual void vfn129();
    virtual void vfn130();
    virtual void vfn131();
    virtual void vfn132();
    virtual void vfn133();
    virtual void vfn134();
    virtual void vfn135();
    virtual void vfn136();
    virtual void vfn137();
    virtual void vfn138();
    virtual void vfn139();
    virtual void vfn140();
    virtual void vfn141();
    virtual void vfn142();
    virtual void vfn143();
    virtual void vfn144();
    virtual void vfn145();
    virtual void vfn146();
    virtual NiPoint3& GetBoundMax(NiPoint3& r) const;
    virtual NiPoint3& GetBoundMin(NiPoint3& r) const;
    NiPoint3& GetBoundCenter(NiPoint3& arBoundCenter) const;
};

// src: PC_PDB_2019 0x140408b40
NiPoint3& TESObjectREFR::GetBoundCenter(NiPoint3& arBoundCenter) const
{
    NiPoint3 pts[2];
    arBoundCenter = (GetBoundMin(pts[1]) + GetBoundMax(pts[0])) * 0.5f;
    return arBoundCenter;
}
}   // namespace ns_TESObjectREFR_GetBoundCenter

// @f4 0x140408bd0
namespace ns_TESObjectREFR_GetObjectCenter {
// src: PC_PDB_2019 0x140408bd0 (function name, parameter name, local name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts; NiPoint3A and NiMatrix3::operator* as brief
//      023's proven forms have them)


// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (members, constructors, assignment, operator+, operator*)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    NiPoint3 operator+(const NiPoint3& pt) const { return NiPoint3(x + pt.x, y + pt.y, z + pt.z); }
    NiPoint3 operator*(float fScalar) const { return NiPoint3(x * fScalar, y * fScalar, z * fScalar); }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (base, constructors, the conversion to __m128, operator+); a point held in one SSE
// register, 16-byte aligned, as its size and the game's aligned copies show
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(float fX, float fY, float fZ) : NiPoint3(fX, fY, fZ) {}
    NiPoint3A(const NiPoint3& arRhs) : NiPoint3(arRhs) {}
    NiPoint3A(const __m128& aRhs) { _mm_store_ps(&x, aRhs); }

    operator __m128() const { return _mm_load_ps(&x); }

    NiPoint3A operator+(const NiPoint3A& pt) const { return NiPoint3A(_mm_add_ps(pt, *this)); }
};

// src: PDB 1.10.155 (members)
class NiPoint4
{
public:
    float m_pt[4];
};

// src: PDB 1.10.155 (member, operator*); column i is entry i
class NiMatrix3
{
public:
    NiPoint3A operator*(const NiPoint3& pt) const
    {
        return NiPoint3A(m_pEntry[0].m_pt[0] * pt.x + m_pEntry[1].m_pt[0] * pt.y + m_pEntry[2].m_pt[0] * pt.z,
                         m_pEntry[0].m_pt[1] * pt.x + m_pEntry[1].m_pt[1] * pt.y + m_pEntry[2].m_pt[1] * pt.z,
                         m_pEntry[0].m_pt[2] * pt.x + m_pEntry[1].m_pt[2] * pt.y + m_pEntry[2].m_pt[2] * pt.z);
    }

    NiPoint4 m_pEntry[3];
};

// src: PDB 1.10.155 (members)
struct OBJ_REFR
{
    NiPoint3A Angle;     // 00
    NiPoint3A Location;  // 10
    uint8_t unknown020[0x10];
};

// src: PDB 1.10.155 (the destructor in slot 0, GetBoundMin / GetBoundMax in slots 147 / 148, GetOrientation,
// GetObjectCenter, member); the other slots by their offset
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();
    virtual void unknown3c0();
    virtual void unknown3c8();
    virtual void unknown3d0();
    virtual void unknown3d8();
    virtual void unknown3e0();
    virtual void unknown3e8();
    virtual void unknown3f0();
    virtual void unknown3f8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual void unknown460();
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual NiPoint3 GetBoundMin() const;
    virtual NiPoint3 GetBoundMax() const;

    NiMatrix3& GetOrientation(NiMatrix3& arRot) const;
    NiPoint3& GetObjectCenter(NiPoint3& arObjectCenter) const;

    uint8_t unknown008[0xB8];
    OBJ_REFR data;  // C0
};

// The centre of the reference's bound box in the world: the box's middle, turned by the reference's orientation and
// moved to its location.
NiPoint3& TESObjectREFR::GetObjectCenter(NiPoint3& arObjectCenter) const
{
    NiMatrix3 orientation;
    arObjectCenter = data.Location + GetOrientation(orientation) * ((GetBoundMax() + GetBoundMin()) * 0.5f);
    return arObjectCenter;
}
}   // namespace ns_TESObjectREFR_GetObjectCenter

// @f4 0x140408d20
namespace ns_TESObjectREFR_ProcessEvent_TESObjectREFR {
// An inventory object as far as this handler looks at it.
struct BoundObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
    uint8_t unk1B;
    uint32_t unk1C;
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
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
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
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    void* unk2E0;
};

// What changed in an inventory: the kind of change and the object it affected.
struct InventoryEvent {
    uint16_t changeType;
    BoundObject* object;
};

struct Biped;

// The part of a reference that comes before its inventory event sink.
class ReferenceBase {
public:
    virtual void Unknown000();
    virtual void Unknown001();
    virtual void Unknown002();
    virtual void Unknown003();
    virtual void Unknown004();
    virtual void Unknown005();
    virtual void Unknown006();
    virtual void Unknown007();
    virtual void Unknown008();
    virtual void Unknown009();
    virtual void Unknown010();
    virtual void Unknown011();
    virtual void Unknown012();
    virtual void Unknown013();
    virtual void Unknown014();
    virtual void Unknown015();
    virtual void Unknown016();
    virtual void Unknown017();
    virtual void Unknown018();
    virtual void Unknown019();
    virtual void Unknown020();
    virtual void Unknown021();
    virtual void Unknown022();
    virtual void Unknown023();
    virtual void Unknown024();
    virtual void Unknown025();
    virtual void Unknown026();
    virtual void Unknown027();
    virtual void Unknown028();
    virtual void Unknown029();
    virtual void Unknown030();
    virtual void Unknown031();
    virtual void Unknown032();
    virtual void Unknown033();
    virtual void Unknown034();
    virtual void Unknown035();
    virtual void Unknown036();
    virtual void Unknown037();
    virtual void Unknown038();
    virtual void Unknown039();
    virtual void Unknown040();
    virtual void Unknown041();
    virtual void Unknown042();
    virtual void Unknown043();
    virtual void Unknown044();
    virtual void Unknown045();
    virtual void Unknown046();
    virtual void Unknown047();
    virtual void Unknown048();
    virtual void Unknown049();
    virtual void Unknown050();
    virtual void Unknown051();
    virtual void Unknown052();
    virtual void Unknown053();
    virtual void Unknown054();
    virtual void Unknown055();
    virtual void Unknown056();
    virtual void Unknown057();
    virtual void Unknown058();
    virtual void Unknown059();
    virtual void Unknown060();
    virtual void Unknown061();
    virtual void Unknown062();
    virtual void Unknown063();
    virtual void Unknown064();
    virtual void Unknown065();
    virtual void Unknown066();
    virtual void Unknown067();
    virtual void Unknown068();
    virtual void Unknown069();
    virtual void Unknown070();
    virtual void Unknown071();
    virtual void Unknown072();
    virtual void Unknown073();
    virtual void Unknown074();
    virtual void Unknown075();
    virtual void Unknown076();
    virtual void Unknown077();
    virtual void Unknown078();
    virtual void Unknown079();
    virtual void Unknown080();
    virtual void Unknown081();
    virtual void Unknown082();
    virtual void Unknown083();
    virtual void Unknown084();
    virtual void Unknown085();
    virtual void Unknown086();
    virtual void Unknown087();
    virtual void Unknown088();
    virtual void Unknown089();
    virtual void Unknown090();
    virtual void Unknown091();
    virtual void Unknown092();
    virtual void Unknown093();
    virtual void Unknown094();
    virtual void Unknown095();
    virtual void Unknown096();
    virtual void Unknown097();
    virtual void Unknown098();
    virtual void Unknown099();
    virtual void Unknown100();
    virtual void Unknown101();
    virtual void Unknown102();
    virtual void Unknown103();
    virtual void Unknown104();
    virtual void Unknown105();
    virtual void Unknown106();
    virtual void Unknown107();
    virtual void Unknown108();
    virtual void Unknown109();
    virtual void Unknown110();
    virtual void Unknown111();
    virtual void Unknown112();
    virtual void Unknown113();
    virtual void Unknown114();
    virtual void Unknown115();
    virtual void Unknown116();
    virtual void Unknown117();
    virtual void Unknown118();
    virtual void Unknown119();
    virtual void Unknown120();
    virtual void Unknown121();
    virtual void Unknown122();
    virtual void Unknown123();
    virtual void Unknown124();
    virtual void Unknown125();
    virtual void Unknown126();
    virtual void Unknown127();
    virtual void Unknown128();
    virtual void Unknown129();
    virtual void Unknown130();
    virtual void Unknown131();
    virtual void Unknown132();
    virtual void Unknown133();
    virtual void Unknown134();
    virtual void Unknown135();
    virtual void Unknown136();
    virtual void Unknown137();
    virtual void Unknown138();
    virtual void Unknown139();
    virtual Biped* GetBiped();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

// Receives inventory events.  src: modding community (BSTEventSink, ProcessEvent in slot 1)
class InventoryEventSink {
public:
    virtual void Unknown0();
    virtual uint32_t ProcessEvent(const InventoryEvent& event, void* source);
};

class TESObjectREFR;
void TESObjectREFR_AttachEmbeddedWeapon(TESObjectREFR* reference, BoundObject* object, Biped* biped);
void TESObjectREFR_DetachEmbeddedWeapon(TESObjectREFR* reference, BoundObject* object, Biped* biped);

// A placed object in the world.  src: RTTI (the class owning this virtual function)
class TESObjectREFR : public ReferenceBase, public InventoryEventSink {
public:
    virtual uint32_t ProcessEvent(const InventoryEvent& event, void* source);

    // Reacts to a change of kind 2 to an object.
    void OnObjectChange2(BoundObject* object)
    {
        if (ShowsObject(object)) {
            TESObjectREFR_AttachEmbeddedWeapon(this, object, GetBiped());
        }
    }

    // Reacts to a change of kind 3 to an object.
    void OnObjectChange3(BoundObject* object)
    {
        if (ShowsObject(object)) {
            TESObjectREFR_DetachEmbeddedWeapon(this, object, GetBiped());
        }
    }

    // Whether a change to the object concerns what this reference shows: a weapon (form type 0x2B) with data at
    // 0x2E0, while the reference has data at 0xF0.
    bool ShowsObject(const BoundObject* object) const { return object->formType == 0x2B && object->unk2E0 && unkF0; }

    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    void* unkF0;
};

// Handles an inventory event: changes of kind 2 and 3 to a shown weapon update the reference through the two
// routines. Always lets the event continue (0).
// src: modding community (BSTEventSink virtual function 1, ProcessEvent)
uint32_t TESObjectREFR::ProcessEvent(const InventoryEvent& event, void* source)
{
    if (event.changeType == 2) {
        OnObjectChange2(event.object);
    } else if (event.changeType == 3) {
        OnObjectChange3(event.object);
    }
    return 0;
}
}   // namespace ns_TESObjectREFR_ProcessEvent_TESObjectREFR

// @f4 0x14040f1d0
namespace ns_TESObjectREFR_GetSpace {
uint64_t ExtraDataList_GetPersistentCell(uint64_t);

int64_t TESObjectREFR_GetSpace(int64_t argument1)

{

  int64_t value1;

  int64_t value2;

  value1 = *(int64_t *)(argument1 + 0xb8);

  if (value1 != 0) {

    if (((*(uint8_t *)(value1 + 0x40) & 1) != 0) ||

       (value2 = *(int64_t *)(value1 + 200), *(int64_t *)(value1 + 200) == 0)) {

      value2 = value1;

    }

    return value2;

  }

  value1 = ExtraDataList_GetPersistentCell((uint64_t)(*(uint64_t *)(argument1 + 0x100)));

  if ((value1 != 0) && ((*(uint8_t *)(value1 + 0x40) & 1) == 0)) {

    return *(int64_t *)(value1 + 200);

  }

  return 0;

}
}   // namespace ns_TESObjectREFR_GetSpace

// @f4 0x14040f230
namespace ns_TESObjectREFR_GetInterior {
struct ReferenceState
{
    uint8_t stateHeader[0x40];
    uint8_t flags;
    uint8_t stateData[0x87];
    void* attachment;
};

struct ObjectReference;

struct ReferenceDispatch
{
    void* earlierMethods[190];
    ReferenceState* (*GetFallbackState)(ObjectReference* reference);
};

struct ObjectReference
{
    ReferenceDispatch* dispatch;
    uint8_t referenceData[0xb0];
    ReferenceState* state;

    uint8_t TESObjectREFR_GetInterior();
};

uint8_t ObjectReference::TESObjectREFR_GetInterior()
{
    uint8_t allowed = 1;
    if (state)
    {
        allowed &= state->flags;
    }
    else
    {
        ReferenceState* fallback = dispatch->GetFallbackState(this);
        if (fallback && !(fallback->flags & 1))
            allowed = fallback->attachment ? 0 : allowed;
    }
    return allowed;
}
}   // namespace ns_TESObjectREFR_GetInterior

// @f4 0x14040f290
namespace ns_TESObjectREFR_GetWorldSpace {
class TESObjectREFR;
class TESWorldSpace;

// A cell: bit 0 of its flags marks an interior, and an exterior cell knows its worldspace.  src: F4SE 0.6.23 (GameForms.h)
class TESObjectCELL {
public:
    char unk00[0x40];
    uint32_t flags;
    char unk44[0xc8 - 0x44];
    TESWorldSpace* worldSpace;
};

struct TESObjectREFR_vtbl {
    void* unk000[190];
    TESObjectCELL* (*GetSaveParentCell)(TESObjectREFR* self);
};

class TESObjectREFR {
public:
    TESObjectREFR_vtbl* vtbl;
    char unk08[0xb8 - 0x08];
    TESObjectCELL* parentCell;

    TESWorldSpace* GetWorldspace();
};

// The worldspace the reference stands in; none in an interior.  src: F4SE 0.6.23 (GameReferences.h)
TESWorldSpace* TESObjectREFR::GetWorldspace()
{
    TESObjectCELL* cell = parentCell;
    if (!cell) {
        cell = vtbl->GetSaveParentCell(this);
        if (!cell)
            return nullptr;
    }
    return (cell->flags & 1) ? nullptr : cell->worldSpace;
}
}   // namespace ns_TESObjectREFR_GetWorldSpace

// @f4 0x14040f2d0
namespace ns_TESObjectREFR_GetSaveParentCell {
uint64_t ExtraDataList_GetPersistentCell(uint64_t, uint32_t, uint32_t, uint64_t);

uint64_t TESObjectREFR_GetSaveParentCell(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0xb8);
    if ((static_cast<uint8_t>((value1 >> 10)) & 1) != 0) {
        if (value2 == 0) {
            const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x100);
            return ExtraDataList_GetPersistentCell(value3, (value1 >> 10), value1, arg4);
        }
        const uint8_t value3 = *reinterpret_cast<const uint8_t*>(value2 + 0x40);
        if ((value3 & 1) != 0) {
            return value2;
        }
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x100);
        return ExtraDataList_GetPersistentCell(value4, (value1 >> 10), value1, arg4);
    }
    if ((static_cast<uint8_t>((value1 >> 14)) & 1) == 0) {
        return value2;
    }
    if (value2 == 0) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x100);
        return ExtraDataList_GetPersistentCell(value3, (value1 >> 10), (value1 >> 14), arg4);
    }
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(value2 + 0x40);
    if ((value3 & 1) != 0) {
        return value2;
    }
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x100);
    return ExtraDataList_GetPersistentCell(value4, (value1 >> 10), (value1 >> 14), arg4);
}
}   // namespace ns_TESObjectREFR_GetSaveParentCell

// @f4 0x14040f310
namespace ns_TESObjectREFR_SetParentCell {
class NiNode;
class TESObjectREFR;
class TESBoundObject;
class TESFileArray;
class ModelLoader {
public:
    bool IsReferenceQueued(const TESObjectREFR* reference) const;
};
extern const ModelLoader* BSTSingletonSDMBase_pinstanceS_14;
extern const float real_ff7fffff;

class TESForm {
public:
    virtual ~TESForm();

    enum { kVisibleWhenDistant = 0x8000, kActorReference = 0x41 };

    bool IsVisibleWhenDistant() const { return (formFlags >> 15) & 1; }

    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class TESObjectCELL : public TESForm {
public:
    NiNode* Get3D() const;
    void DecQueuedRefCount();
    void DecCriticalQueuedRefCount();
    void DecQueuedDistantRefCount(TESObjectREFR* reference);
    void IncQueuedRefCount();
    void IncCriticalQueuedRefCount();
    void IncQueuedDistantRefCount(TESObjectREFR* reference);
    float GetExteriorWaterHeight();
    bool HasWater() const { return (cellFlags >> 1) & 1; }

    char cellComponents[0x20];
    uint16_t cellFlags;
};

class TESBoundObject : public TESForm {};
class Actor;

struct LoadedRefData {
    char precedingData[0x18];
    float waterHeight;
    char waterReferences[6];
    uint16_t waterRefCount;
};

class TESObjectREFR : public TESForm {
public:
    virtual void SetParentCell(TESObjectCELL* cell);

private:
    Actor* AsActor() { return formType == kActorReference ? reinterpret_cast<Actor*>(this) : nullptr; }
    bool UsesDistant3D() const
    {
        return (formFlags & kVisibleWhenDistant) || (baseObject && baseObject->IsVisibleWhenDistant());
    }

    char referenceComponents[0x98];
    TESObjectCELL* parentCell;
    char rotationAndPosition[0x20];
    TESBoundObject* baseObject;
    void* referenceRuntime;
    LoadedRefData* loadedData;
};

// src: PC_PDB_2019 0x14040f310
void TESObjectREFR::SetParentCell(TESObjectCELL* cell)
{
    if (BSTSingletonSDMBase_pinstanceS_14->IsReferenceQueued(this)) {
        if (parentCell && parentCell->Get3D()) {
            parentCell->DecQueuedRefCount();
            if (!AsActor()) {
                parentCell->DecCriticalQueuedRefCount();
            }
            if (UsesDistant3D()) {
                parentCell->DecQueuedDistantRefCount(this);
            }
        }
        if (!cell) {
            goto setParentCell;
        }
        if (cell->Get3D()) {
            cell->IncQueuedRefCount();
            if (!AsActor()) {
                cell->IncCriticalQueuedRefCount();
            }
            if (UsesDistant3D()) {
                cell->IncQueuedDistantRefCount(this);
            }
        }
    }

    if (cell && loadedData && loadedData->waterRefCount == 0) {
        float waterHeight;
        if (cell->HasWater()) {
            waterHeight = cell->GetExteriorWaterHeight();
        } else {
            waterHeight = real_ff7fffff;
        }
        loadedData->waterHeight = waterHeight;
    }
setParentCell:
    parentCell = cell;
}
}   // namespace ns_TESObjectREFR_SetParentCell

// @f4 0x14040f470
namespace ns_TESObjectREFR_UpdateParentCell {
extern "C" void* TESDataHandler_SelectCell(void* a, float* pos, void* out, uint32_t flags);
extern "C" void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(void* out, void* self);
extern "C" void TESObjectCELL_AddReference_TESObjectCELL_Reference(void* self, void* handle, uint32_t flags);
extern "C" void* BSTSingletonSDMBase_pinstanceS_17;
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;

struct Cls {
    uint8_t unk00[0x28];
    uint32_t unk28;
    uint8_t unk2c[0x8c];
    void* unk_b8;
    uint8_t unk_c0[0x10];
    float unk_d0;
    float unk_d4;
    float unk_d8;
};

extern "C" void TESObjectREFR_UpdateParentCell(Cls* self)
{
    float pos[3];
    pos[0] = self->unk_d0;
    pos[1] = self->unk_d4;
    pos[2] = self->unk_d8;
    uint8_t out = 0;
    void* handle = TESDataHandler_SelectCell(BSTSingletonSDMBase_pinstanceS_17, pos, &out, 0);
    if (handle != nullptr && handle != self->unk_b8) {
        uint32_t token;
        if ((self->unk28 & 0x3ff) == 0) {
            token = BSUntypedPointerHandle_21_5_hNull;
        } else {
            BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&token, self);
        }
        TESObjectCELL_AddReference_TESObjectCELL_Reference(handle, &token, 0);
    }
}
}   // namespace ns_TESObjectREFR_UpdateParentCell

// @f4 0x14040f520
namespace ns_TESObjectREFR_IsDead {
class TESForm {
public:
    virtual ~TESForm();
    void* sourceFiles;
    struct {
        uint32_t : 9;
        uint32_t editorDead : 1;
        uint32_t : 13;
        uint32_t destroyed : 1;
    } flags;
    bool IsDestroyed() const { return flags.destroyed != 0; }
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};
class TESObjectREFR : public TESForm {
public:
    virtual bool IsDead(bool notEssential) const;
};
class Actor : public TESObjectREFR {};

// src: PC_PDB_2019 0x14040f520
bool TESObjectREFR::IsDead(bool) const
{
    bool dead = false;
    const Actor* actor = formType == 0x41 ? static_cast<const Actor*>(this) : 0;
    if (actor && formID != 7)
        dead = flags.editorDead != 0;
    else if (IsDestroyed())
        dead = true;
    return dead;
}
}   // namespace ns_TESObjectREFR_IsDead

// @f4 0x14040f5b0
namespace ns_TESObjectREFR_GetDistanceSqFromPoint {
union Vec4
{
    __m128 m;
    float f[4];
};

class TESObjectREFR
{
public:
    float GetDistanceSqFromPoint(const NiPoint3& aPt) const;

    char pad0[0xd0];
    NiPoint3 kPosition;
};

// src: PC_PDB_2019 0x14040f5b0
float TESObjectREFR::GetDistanceSqFromPoint(const NiPoint3& aPt) const
{
    Vec4 kDiff;
    kDiff.f[0] = aPt.x - kPosition.x;
    kDiff.f[1] = aPt.y - kPosition.y;
    kDiff.f[2] = aPt.z - kPosition.z;
    __m128 sq = _mm_mul_ps(kDiff.m, kDiff.m);
    __m128 t = _mm_shuffle_ps(sq, sq, 0x99);
    sq = _mm_add_ss(sq, t);
    t = _mm_shuffle_ps(t, t, 0x55);
    sq = _mm_add_ss(sq, t);
    return _mm_cvtss_f32(sq);
}
}   // namespace ns_TESObjectREFR_GetDistanceSqFromPoint

// @f4 0x14040f6f0
namespace ns_TESObjectREFR_GetDistanceSqFromReference {
// addr: 0x14040f6f0
// src: public symbol name, PC_PDB_2019 0x14040f6f0
// TESObjectREFR::GetDistanceSqFromReference(apRef, abDisabled, abSameSpace, abDiffZHeight)

extern const float real_7f7fffff;

struct TESObjectREFR_14040f6f0
{
    char padFlags[0x10];
    unsigned int formFlags;
    char padPosition[0xd0 - 0x14];
    __m128 position;
    char padTail[272 - 0xe0];
};

// TESObjectREFR_Util::ExistInSameSpace
bool TESObjectREFR_Util_ExistInSameSpace(const TESObjectREFR_14040f6f0* apA, const TESObjectREFR_14040f6f0* apB, bool aCheckSpace);

float TESObjectREFR_GetDistanceSqFromReference(const TESObjectREFR_14040f6f0* self, const TESObjectREFR_14040f6f0* apRef,
                    bool abDisabled, bool abSameSpace, bool abDiffZHeight)
{
    float result = real_7f7fffff;

    if (apRef != 0) {
        do {
            unsigned int flags = apRef->formFlags;
            bool bDisabled = (flags >> 11) & 1;
            if (bDisabled && !abDisabled)
                break;
            {
                unsigned int flags2 = apRef->formFlags;
                bool bDeleted = (flags2 >> 5) & 1;
                if (bDeleted)
                    break;
            }
            if (!abSameSpace && !TESObjectREFR_Util_ExistInSameSpace(self, apRef, true))
                break;

            __m128 vDot;
            __m128 vTemp;
            __m128 vDiff;
            __m128 vSq;
            result = abDiffZHeight
                ? (vDot = _mm_sub_ps(apRef->position, self->position),
                   vDot = _mm_mul_ps(vDot, vDot),
                   vTemp = _mm_shuffle_ps(vDot, vDot, _MM_SHUFFLE(2, 1, 2, 1)),
                   vDot = _mm_add_ss(vDot, vTemp),
                   vTemp = _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(1, 1, 1, 1)),
                   vDot = _mm_add_ss(vDot, vTemp),
                   _mm_cvtss_f32(_mm_shuffle_ps(vDot, vDot, _MM_SHUFFLE(0, 0, 0, 0))))
                : (vDiff = _mm_sub_ps(apRef->position, self->position),
                   vSq = _mm_mul_ss(vDiff, vDiff),
                   vDiff = _mm_shuffle_ps(vDiff, vDiff, _MM_SHUFFLE(1, 1, 1, 1)),
                   _mm_cvtss_f32(_mm_add_ss(vSq, _mm_mul_ss(vDiff, vDiff))));
        } while (0);
    }
    return result;
}
}   // namespace ns_TESObjectREFR_GetDistanceSqFromReference

// @f4 0x14040f7e0
namespace ns_TESObjectREFR_GetDeltaForAngle {
namespace DirectX {
    typedef __m128 XMVECTOR;
    // Left out of line by the game build.
    void XMScalarSinCos(float* pSin, float* pCos, float Value);

    struct XMMATRIX {
        XMVECTOR r[4];
    };

    struct XMVECTORF32 {
        union {
            float f[4];
            XMVECTOR v;
        };
        operator XMVECTOR() const { return v; }
    };

    extern const XMVECTORF32 DirectX_g_XMNegateX;     // DirectX_g_XMNegateX (-1, 1, 1, 1)
    extern const XMVECTORF32 DirectX_g_XMIdentityR2;  // DirectX_g_XMIdentityR2 (0, 0, 1, 0)
    extern const XMVECTORF32 DirectX_g_XMInfinity;    // DirectX_g_XMInfinity

    inline XMMATRIX XMMatrixRotationZ(float Angle)
    {
        float fSinAngle;
        float fCosAngle;
        XMScalarSinCos(&fSinAngle, &fCosAngle, Angle);

        XMVECTOR vSin = _mm_set_ss(fSinAngle);
        XMVECTOR vCos = _mm_set_ss(fCosAngle);
        vCos = _mm_unpacklo_ps(vCos, vSin);
        XMMATRIX M;
        M.r[0] = vCos;
        vCos = _mm_shuffle_ps(vCos, vCos, _MM_SHUFFLE(3, 2, 0, 1));
        vCos = _mm_mul_ps(vCos, DirectX_g_XMNegateX);
        M.r[1] = vCos;
        M.r[2] = DirectX_g_XMIdentityR2;
        return M;
    }

    inline XMVECTOR XMVector3TransformNormal(XMVECTOR V, const XMMATRIX& M)
    {
        XMVECTOR vX = _mm_shuffle_ps(V, V, _MM_SHUFFLE(0, 0, 0, 0));
        XMVECTOR vY = _mm_shuffle_ps(V, V, _MM_SHUFFLE(1, 1, 1, 1));
        XMVECTOR vZ = _mm_shuffle_ps(V, V, _MM_SHUFFLE(2, 2, 2, 2));
        XMVECTOR vResult = _mm_add_ps(_mm_add_ps(_mm_mul_ps(vX, M.r[0]), _mm_mul_ps(vY, M.r[1])), _mm_mul_ps(vZ, M.r[2]));
        return vResult;
    }

    inline XMVECTOR XMVector3Normalize(XMVECTOR V)
    {
        XMVECTOR vLengthSq = _mm_mul_ps(V, V);
        XMVECTOR vTemp = _mm_shuffle_ps(vLengthSq, vLengthSq, _MM_SHUFFLE(2, 1, 2, 1));
        vLengthSq = _mm_add_ss(vLengthSq, vTemp);
        vTemp = _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(1, 1, 1, 1));
        vLengthSq = _mm_add_ss(vLengthSq, vTemp);
        vLengthSq = _mm_shuffle_ps(vLengthSq, vLengthSq, _MM_SHUFFLE(0, 0, 0, 0));
        XMVECTOR vResult = _mm_sqrt_ps(vLengthSq);
        XMVECTOR vZeroMask = _mm_setzero_ps();
        vZeroMask = _mm_cmpneq_ps(vResult, vZeroMask);
        XMVECTOR vInfMask = _mm_cmpneq_ps(vResult, DirectX_g_XMInfinity);
        vResult = _mm_div_ps(V, vResult);
        vResult = _mm_and_ps(vResult, vZeroMask);
        vResult = _mm_and_ps(vResult, vInfMask);
        return vResult;
    }
}

class NiPoint3A : public NiPoint3 {
public:
    float fPad;
};

struct OBJ_REFR {
    NiPoint3A Angle;       // +0x00
    NiPoint3A Location;    // +0x10
    void* pObjectReference;
};

// DEG_360: 360 degrees (bss, runtime-initialized).
extern const float DEG_360_TESObjectREFR;

class TESObjectREFR {
public:
    NiPoint3 GetDeltaForAngle(float afAngle);

    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    OBJ_REFR data;    // +0xc0
};

// src: PC_PDB_2019 0x14040f7e0
NiPoint3 TESObjectREFR::GetDeltaForAngle(float afAngle)
{
    float fAngle = fmodf(afAngle + data.Angle.z, DEG_360_TESObjectREFR);
    if (!(fAngle >= 0.0f)) {
        fAngle += DEG_360_TESObjectREFR;
    }
    DirectX::XMVECTORF32 kForward;
    kForward.f[0] = 0.0f;
    kForward.f[1] = 1.0f;
    kForward.f[2] = 0.0f;
    DirectX::XMVECTOR delta = DirectX::XMVector3Normalize(
        DirectX::XMVector3TransformNormal(kForward, DirectX::XMMatrixRotationZ(-fAngle)));
    NiPoint3 kResult;
    kResult.x = delta.m128_f32[0];
    kResult.y = delta.m128_f32[1];
    kResult.z = delta.m128_f32[2];
    return kResult;
}
}   // namespace ns_TESObjectREFR_GetDeltaForAngle

// @f4 0x14040f910
namespace ns_TESObjectREFR_BeginDeferredTransChangeCallback {
extern __declspec(thread) uint64_t DeferTransChange_pCallbackCmdA;

void TESObjectREFR_BeginDeferredTransChangeCallback(uint64_t arg1)
{
    DeferTransChange_pCallbackCmdA = arg1;
}
}   // namespace ns_TESObjectREFR_BeginDeferredTransChangeCallback

// @f4 0x14040f940
namespace ns_TESObjectREFR_FinishDeferredTransChangeCallback {
struct PendingCall
{
    void* object;                   // 0x00
    uint32_t value;                 // 0x08
};

struct PendingList
{
    void* unknown00;                // 0x00
    PendingCall* data;    // 0x08
    uint32_t capacity;              // 0x10
    uint32_t pad14;
    uint32_t size;                  // 0x18

    PendingCall* begin() { return size == 0 ? 0 : data; }
    PendingCall* end() { return size == 0 ? 0 : data + size; }
};

extern __declspec(thread) PendingList* DeferTransChange_pCallbackCmdA;

void TESObjectREFR_TransChangeCallback(void* object, uint32_t value);

// Takes the thread's pending list and runs TESObjectREFR_TransChangeCallback for each entry.
void TESObjectREFR_FinishDeferredTransChangeCallback()
{
    PendingList* list = DeferTransChange_pCallbackCmdA;
    DeferTransChange_pCallbackCmdA = 0;
    for (PendingCall* it = list->begin(), *last = list->end(); it != last; ++it)
        TESObjectREFR_TransChangeCallback(it->object, it->value);
}
}   // namespace ns_TESObjectREFR_FinishDeferredTransChangeCallback

// @f4 0x14042e040
namespace ns_BSTScatterTableBase_RemoveAtImpl_TESObjectREFR {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    HashEntry* field_18;
    HashEntry* entries;
};

static bool IsEmptySlot(const HashEntry* current, const HashEntry* end) { return current < end && current->next == 0; }

struct HashIterator
{
    HashEntry* current;
    HashEntry* end;
};

extern void BSTScatterTableEntry_operator_assign_TESObjectREFR(HashEntry* destination, HashEntry* source);
extern void BSTScatterTableKernel_DestructEntry_TESObjectREFR(HashEntry* entry);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

HashIterator* BSTScatterTableBase_RemoveAtImpl_TESObjectREFR(HashTable* table, HashIterator* result, HashIterator* position)
{
    HashEntry* current = position->current;
    if (current) {
        HashEntry* next = current->next;
        if (next) {
            if (next == table->chainEnd) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, current->key, 0);
                HashEntry* home = &table->entries[size_t(hash) & (table->capacity - 1)];
                if (home != current) {
                    HashEntry* previous = home;
                    while (previous->next != current)
                        previous = previous->next;
                    previous->next = table->chainEnd;
                }
                next = current;
                ++current;
            } else {
                BSTScatterTableEntry_operator_assign_TESObjectREFR(current, next);
                if (next < current)
                    ++current;
            }
            BSTScatterTableKernel_DestructEntry_TESObjectREFR(next);
            ++table->freeCount;
        }
        while (IsEmptySlot(current, position->end))
            ++current;
    }
    result->end = position->end;
    result->current = current;
    return result;
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_TESObjectREFR

// @f4 0x14042e150
namespace ns_BSTArray_RemoveFast_TESObjectREFR {
struct BSTEventSinkActorValueEvents_ActorValueChangedEvent;  // BSTEventSink<ActorValueEvents::ActorValueChangedEvent>

// BSTArray<BSTEventSink<ActorValueEvents::ActorValueChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorValueEvents_ActorValueChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_TESObjectREFR(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkActorValueEvents_ActorValueChangedEventPtrArray::BSTArray_RemoveFast_TESObjectREFR(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkActorValueEvents_ActorValueChangedEvent*));
    size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_TESObjectREFR

// @f4 0x14042e1b0
namespace ns_BSTArray_RemoveFast_TESObjectREFR_2 {
struct BSTEventSinkBSAnimationGraphEvent;  // BSTEventSink<BSAnimationGraphEvent>

// BSTArray<BSTEventSink<BSAnimationGraphEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAnimationGraphEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_TESObjectREFR_2(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkBSAnimationGraphEventPtrArray::BSTArray_RemoveFast_TESObjectREFR_2(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkBSAnimationGraphEvent*));
    size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_TESObjectREFR_2

// @f4 0x14042e210
namespace ns_BSTArray_RemoveFast_TESObjectREFR_3 {
struct BSTEventSinkInventoryInterface_CountChangedEvent;  // BSTEventSink<InventoryInterface::CountChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_CountChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_TESObjectREFR_3(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkInventoryInterface_CountChangedEventPtrArray::BSTArray_RemoveFast_TESObjectREFR_3(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkInventoryInterface_CountChangedEvent*));
    size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_TESObjectREFR_3

// @f4 0x14042e270
namespace ns_BSTArray_BSTEventSink_Activation_Event_BSTArrayHeapAllocator_RemoveFast {
struct BSTEventSinkActivation_Event;  // BSTEventSink<Activation::Event>

// BSTArray<BSTEventSink<Activation::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActivation_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_Activation_Event_BSTArrayHeapAllocator_RemoveFast(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkActivation_EventPtrArray::BSTArray_BSTEventSink_Activation_Event_BSTArrayHeapAllocator_RemoveFast(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkActivation_Event*));
    size -= count;
}
}   // namespace ns_BSTArray_BSTEventSink_Activation_Event_BSTArrayHeapAllocator_RemoveFast

// @f4 0x14042e2d0
namespace ns_NiTPointerListBase_RemoveHead_TESObjectREFR {
struct ListNode
{
    ListNode* next;
    uint64_t unknown008;
    uint64_t unknown010;
};

struct Object
{
    ListNode* first;
    uint64_t unknown008;
    uint32_t unknown010;
};

void BSPointerAllocator_Deallocate(uint32_t* value, ListNode* node);

uint64_t NiTPointerListBase_RemoveHead_TESObjectREFR(Object* object)
{
    ListNode* node = object->first;
    ListNode* nextNode = node->next;
    object->first = nextNode;
    if (nextNode != NULL)
        nextNode->unknown008 = 0;
    else
        object->unknown008 = 0;
    uint64_t result = node->unknown010;
    node->unknown010 = 0;
    BSPointerAllocator_Deallocate(&object->unknown010, node);
    --object->unknown010;
    return result;
}
}   // namespace ns_NiTPointerListBase_RemoveHead_TESObjectREFR

// @f4 0x14042e320
namespace ns_BSTObjectArena_RemoveHeadPage_TESObjectREFR {
struct Block {
    uint64_t raw[0x700 / 8];
    Block* next;
};

struct BlockQueue {
    uint64_t unk00;
    Block* head;
    Block** tailPtr;
    Block* tail;
    Block* freeList;
    uint64_t unk28;
    Block* cur;

    void BSTObjectArenaScrapAlloc_Deallocate(Block* blk);
    void BSTObjectArena_RemoveHeadPage_TESObjectREFR(bool freeBlock);
};

// src: reasoned name (pop head block from queue and free or recycle)
void BlockQueue::BSTObjectArena_RemoveHeadPage_TESObjectREFR(bool freeBlock) {
    Block* blk = head;
    Block* next = blk->next;
    if (blk == tail) {
        tailPtr = &head;
        unk28 = 0;
        cur = 0;
        tail = 0;
    } else {
        cur = next;
    }
    if (freeBlock) {
        BSTObjectArenaScrapAlloc_Deallocate(blk);
        head = next;
        return;
    }
    blk->next = freeList;
    freeList = head;
    head = next;
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_TESObjectREFR

// @f4 0x14042e3a0
namespace ns_BSTScatterTableBase_RemoveImpl_TESObjectREFR_2 {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_TESObjectREFR(UnkMap* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_TESObjectREFR(UnkMap* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_TESObjectREFR(map, map->entries, hash, key, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_TESObjectREFR_2

// @f4 0x14042e3f0
namespace ns_NiTPointerListBase_NiTPointerAllocator_unsigned_int64_BSPortal_RemovePos {
class BSPortal;

typedef void* NiTListIterator;

class BSPointerAllocator
{
public:
    void Deallocate(void* apMemory);

    uint32_t m_uiCount;     // 0x00 (list count lives in the allocator base)
};

template <class T>
class NiTPointerAllocator : public BSPointerAllocator
{
};

template <class T>
class NiTListItem
{
public:
    NiTListItem* m_pkNext;      // 0x00
    NiTListItem* m_pkPrev;      // 0x08
    T m_element;                // 0x10
};

template <class TheAllocator, class T>
class NiTPointerListBase
{
public:
    T RemovePos(NiTListIterator& kPos);

    NiTListItem<T>* m_pkHead;       // 0x00
    NiTListItem<T>* m_pkTail;       // 0x08
    TheAllocator m_kAllocator;      // 0x10

    void FreeNode(NiTListItem<T>* pkNode)
    {
        pkNode->m_element = 0;
        m_kAllocator.Deallocate(pkNode);
        --m_kAllocator.m_uiCount;
    }

    T RemoveHead()
    {
        NiTListItem<T>* pkNode = m_pkHead;
        m_pkHead = pkNode->m_pkNext;
        if (m_pkHead)
            m_pkHead->m_pkPrev = 0;
        else
            m_pkTail = 0;
        T element = pkNode->m_element;
        FreeNode(pkNode);
        return element;
    }

    T RemoveTail()
    {
        NiTListItem<T>* pkNode = m_pkTail;
        m_pkTail = pkNode->m_pkPrev;
        if (m_pkTail)
            m_pkTail->m_pkNext = 0;
        else
            m_pkHead = 0;
        T element = pkNode->m_element;
        FreeNode(pkNode);
        return element;
    }
};

// src: PC_PDB_2019 0x14042e3f0
template <>
BSPortal* NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, BSPortal*>::RemovePos(NiTListIterator& kPos)
{
    NiTListItem<BSPortal*>* pkPos = (NiTListItem<BSPortal*>*)kPos;
    if (pkPos == m_pkHead)
    {
        kPos = pkPos->m_pkNext;
        return RemoveHead();
    }
    if (pkPos == m_pkTail)
    {
        kPos = 0;
        return RemoveTail();
    }
    NiTListItem<BSPortal*>* pkPrev = pkPos->m_pkPrev;
    NiTListItem<BSPortal*>* pkNext = pkPos->m_pkNext;
    kPos = pkNext;
    if (pkPrev)
        pkPrev->m_pkNext = pkNext;
    if (pkNext)
        pkNext->m_pkPrev = pkPrev;
    BSPortal* element = pkPos->m_element;
    FreeNode(pkPos);
    return element;
}
}   // namespace ns_NiTPointerListBase_NiTPointerAllocator_unsigned_int64_BSPortal_RemovePos

// @f4 0x14042e4c0
namespace ns_NiTPointerListBase_RemoveTail_TESObjectREFR {
extern "C" {
void BSPointerAllocator_Deallocate(void* counter, void* node);
}

struct Node {
    void* prev;
    Node* next;
    void* payload;
};

struct List {
    void* first;
    Node* current;
    uint32_t count;
};

// NiTPointerListBase_RemoveTail_TESObjectREFR: unlink the current node and return its payload.
void* NiTPointerListBase_RemoveTail_TESObjectREFR(List* self)
{
    void* zero = nullptr;
    Node* node = self->current;
    Node* next = node->next;
    self->current = next;
    if (next) {
        next->prev = zero;
    } else {
        self->first = zero;
    }
    void* payload = node->payload;
    node->payload = zero;
    BSPointerAllocator_Deallocate(&self->count, node);
    --self->count;
    return payload;
}
}   // namespace ns_NiTPointerListBase_RemoveTail_TESObjectREFR

// @f4 0x14042e540
namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32_Reserve {
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x700];
    Block* next;
};
struct Queue {
    uint64_t u0;
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32_Reserve(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x700) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaScrapAlloc_Allocate(q, 0x708);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x38;
    return slot;
}
}   // namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32_Reserve

// @f4 0x14042e5d0
namespace ns_ActorValueOwner_RestoreActorValue {
// Does nothing (an empty override or callback).
void ActorValueOwner_RestoreActorValue()
{
}
}   // namespace ns_ActorValueOwner_RestoreActorValue

// @f4 0x14042e5e0
namespace ns_CurrentPlaneCollector_Run {
struct Object;

struct Object
{
	char pad00[0x20];
	unsigned __int64 u20;
};

void BSVisit_TraverseScenegraphAVObjects_CurrentPlaneCollector(unsigned __int64, Object*);

void CurrentPlaneCollector_Run(Object* apThis)
{
	BSVisit_TraverseScenegraphAVObjects_CurrentPlaneCollector(apThis->u20, apThis);
}
}   // namespace ns_CurrentPlaneCollector_Run

// @f4 0x14042e5f0
namespace ns_BSStringT_char_256_FixedLengthMemoryManagementPol_SPrintF {
class FixedStringBuffer256;
int BSStringT_char_256_FixedLengthMemoryManagementPol_VSPrintF(FixedStringBuffer256* output, const char* format, va_list args);

// src: the formatting helper assigns the formatted text to a 256-byte inline buffer.
int FormatFixedString256(FixedStringBuffer256* output, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    int length = BSStringT_char_256_FixedLengthMemoryManagementPol_VSPrintF(output, format, args);
    va_end(args);
    return length;
}
}   // namespace ns_BSStringT_char_256_FixedLengthMemoryManagementPol_SPrintF

// @f4 0x14042e620
namespace ns_BGSSaveGameBuffer_SaveData_NiQuaternion_u_int_u_int {
struct __declspec(align(16)) Block16 { float v[4]; };

struct Buffer
{
    char pad00[8];
    char* data;             // 0x08
    uint32_t capacity;      // 0x10
    uint32_t used;          // 0x14

    void BGSSaveGameBuffer_SaveData_NiQuaternion_u_int_u_int(const void* src, uint32_t size, uint32_t extra);
};

void BGSSaveGameBuffer_ExpandBuffer(Buffer* buf, uint32_t newSize);
void BGSSaveGameBuffer_SaveDataEndian(Buffer* buf, const void* src, uint32_t size, uint32_t align, uint32_t extra);

void Buffer::BGSSaveGameBuffer_SaveData_NiQuaternion_u_int_u_int(const void* src, uint32_t size, uint32_t extra)
{
    if (size == 16)
    {
        Block16 value;
        memcpy(&value, src, 16);
        uint32_t newUsed = used + size;
        if (newUsed > capacity)
            BGSSaveGameBuffer_ExpandBuffer(this, newUsed);
        memcpy(data + used, &value, 16);
        used = newUsed;
    }
    else
    {
        BGSSaveGameBuffer_SaveDataEndian(this, src, size, 4, extra);
    }
}
}   // namespace ns_BGSSaveGameBuffer_SaveData_NiQuaternion_u_int_u_int

// @f4 0x14042e690
namespace ns_HandleDetail_AsKeyStorage_Set {
// src: PC_PDB_2019 0x14042e690 (declaration types; members are read and written at byte offsets)

extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t MemoryManager_Instance_uiinitFence[];
void MemoryManager_Deallocate(uint8_t*, uint8_t*, bool);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);

void HandleDetail_AsKeyStorage_Set(uint8_t* self, uint8_t* a1)
{
    uint64_t v0;
    uint64_t t0;
    uint64_t t1;
    int32_t r2;
    *(uint32_t*)(self) = *(uint32_t*)(a1);
    t0 = *(uint64_t*)(a1 + 0x8);
    t1 = ((uint64_t*)(self + 0x8))[0];
    if ((t0 != t1)) {
        if ((t0 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(uint8_t*)t0);
            v0 = t0;
        } else {
            v0 = (uint64_t)0;
        }
        *(uint64_t*)(self + 0x8) = v0;
        if ((t1 != (uint64_t)0)) {
            r2 = _InterlockedDecrement((long*)(uint8_t*)t1);
            if ((r2 == 0)) {
                if ((*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)) {
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, (uint8_t*)t1, false);
                return;
            } else {
                return;
            }
        } else {
            return;
        }
    } else {
        return;
    }
}
}   // namespace ns_HandleDetail_AsKeyStorage_Set

// @f4 0x14042e700
namespace ns_BSStringT_char_256_FixedLengthMemoryManagementPol_Set {
struct _14042e700_StaticString {
    char buf[0x100];
    char* data;
    uint16_t len;
    uint16_t cap;

    // Copies up to maxLen characters into fixed inline buffer storage.
    // src: reasoned name
    bool Set(const char* src, size_t maxLen);
};


bool _14042e700_StaticString::Set(const char* src, size_t maxLen) {
    size_t slen = src ? strlen(src) : 0;
    if (!maxLen) {
        maxLen = slen + 1;
    } else {
        ++maxLen;
    }
    if (maxLen > cap) {
        data = buf;
        cap = 0x100;
        if (maxLen > 0x100) {
            maxLen = 0x100;
        }
    }
    if (maxLen <= slen) {
        slen = maxLen - 1;
    }
    if (data) {
        if (src) {
            if (cap >= 1) {
                size_t copyCap = (cap < slen) ? cap : slen;
                if (src + slen > data && data + copyCap > src) {
                    memmove_s(data, copyCap, src, slen);
                } else {
                    memcpy_s(data, copyCap, src, slen);
                }
                data[slen] = '\0';
                len = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
            } else {
                len = 0;
            }
        } else if (maxLen) {
            *data = '\0';
            len = 0;
        } else {
            data = 0;
            len = 0;
            cap = 0;
        }
    }
    return slen != 0;
}
}   // namespace ns_BSStringT_char_256_FixedLengthMemoryManagementPol_Set

// @f4 0x14042e820
namespace ns_TESObjectREFR_SetActionComplete {
// Does nothing (an empty override or callback).
void TESObjectREFR_SetActionComplete()
{
}
}   // namespace ns_TESObjectREFR_SetActionComplete

// @f4 0x14042e830
namespace ns_bhkPhysicsSystem_SetActivateOnAdd {
// Stand-in for the owner class until include/ defines it.
struct Owner {
    uint8_t unknown0[32];
    bool value;
};

// Stores the incoming value into the object's field.
void bhkPhysicsSystem_SetActivateOnAdd(Owner* p, bool value) { p->value = value; }
}   // namespace ns_bhkPhysicsSystem_SetActivateOnAdd

// @f4 0x14042e850
namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_SetAllocSize {
// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<uint, BSTSmallArrayHeapAllocator<16>>
struct UintArraySmall16 : BSTSmallArrayHeapAllocator<16>, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void UintArraySmall16::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16>> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, 4  /* sizeof(uint) */);
}
}   // namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_SetAllocSize

// @f4 0x14042e890
namespace ns_BSTArray_TESObjectCELL_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_TESObjectCELL_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_TESObjectCELL_BSTArrayHeapAllocator_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace ns_BSTArray_TESObjectCELL_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x14042e950
namespace ns_BSTScatterTableKernel_SetAt_TESObjectREFR_3 {
struct SetEntry
{
    uint16_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_TESObjectREFR_3(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESObjectREFR_3

// @f4 0x14042eaf0
namespace ns_BSTScatterTableKernel_SetAt_TESObjectREFR_4 {
struct ScatterEntry
{
    uint32_t key;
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_TESObjectREFR_2(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_TESObjectREFR_4(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESObjectREFR_2(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_TESObjectREFR_4

// @f4 0x14042ec40
namespace ns_BSTScatterTableBase_SetAtImpl_u_short_bool {
// BSTScatterTableBase_SetAtImpl_u_short_bool: inserts a_value under a 16-bit key, growing the table until the insert
// succeeds.

struct HashCode
{
    unsigned int value;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(HashCode* a_out, unsigned int a_key, int a_unk);

struct ShortKeyMap
{
    unsigned char pad00[0x20];
    void* entries;
};

bool BSTScatterTableKernel_SetAt_TESObjectREFR(ShortKeyMap* a_map, void* a_entries, unsigned int a_hash, unsigned short* a_key,
                   void* a_value, bool* a_inserted);
void BSTScatterTableBase_Rehash_TESObjectREFR(ShortKeyMap* a_map);

void BSTScatterTableBase_SetAtImpl_u_short_bool(ShortKeyMap* a_map, unsigned short* a_key, void* a_value)
{
    HashCode hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *a_key, 0);
    unsigned int hashValue = hash.value;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt_TESObjectREFR(a_map, a_map->entries, hashValue, a_key, a_value, &inserted)) {
        BSTScatterTableBase_Rehash_TESObjectREFR(a_map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_u_short_bool

// @f4 0x14042ecd0
namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectREFR_3 {
// A hash map whose entry table sits at +0x20.
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESObjectREFR_2(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_TESObjectREFR_2(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_TESObjectREFR_3(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_TESObjectREFR_2(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_TESObjectREFR_2(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectREFR_3

// @f4 0x14042ed60
namespace ns_ActorValueOwner_SetBaseActorValue {
class ActorValueInfo;
class ActorValueOwner;

// src: RTTI and CommonLibF4, ActorValueOwner::SetBaseActorValue, slot 0x04.
extern "C" void ActorValueOwner_SetBaseActorValue(ActorValueOwner*, const ActorValueInfo&, float)
{
}
}   // namespace ns_ActorValueOwner_SetBaseActorValue

// @f4 0x14042ed70
namespace ns_NiTFlags_unsigned_char_BSValueNode_SetBit {
// src: REASONED sets or clears the bits selected by the caller.
void UpdateByteBitsAt0(uint8_t* fields, bool enabled, uint8_t mask) {
    if (enabled) {
        fields[0] |= mask;
    } else {
        fields[0] &= ~mask;
    }
}
}   // namespace ns_NiTFlags_unsigned_char_BSValueNode_SetBit

// @f4 0x14042ed80
namespace ns_BSValueNode_SetBit {
// src: REASONED sets or clears the bits selected by the caller.
void UpdateByteBitsAt140(uint8_t* fields, bool enabled, uint8_t mask) {
    if (enabled) {
        fields[320] |= mask;
    } else {
        fields[320] &= ~mask;
    }
}
}   // namespace ns_BSValueNode_SetBit

// @f4 0x14042eda0
namespace ns_DialogueItem_SetCanSkip {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
    uint8_t unk3C;
    uint8_t unk3D;
};

void DialogueItem_SetCanSkip(UnkObject* self) {
    self->unk3D = 1;
}
}   // namespace ns_DialogueItem_SetCanSkip

// @f4 0x14042edb0
namespace ns_ExtraDismemberedLimbs_SetCauseofDeath {
// Stand-in for the owner class until include/ defines it.
struct Owner {
    uint8_t unknown0[64];
    int value;
};

// Stores the incoming value into the object's field.
void ExtraDismemberedLimbs_SetCauseofDeath(Owner* p, int value) { p->value = value; }
}   // namespace ns_ExtraDismemberedLimbs_SetCauseofDeath

// @f4 0x14042edc0
namespace ns_ExtraDismemberedLimbs_SetDeathObject {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
};

void ExtraDismemberedLimbs_SetDeathObject(UnkObject* self, void* value) {
    self->unk38 = value;
}
}   // namespace ns_ExtraDismemberedLimbs_SetDeathObject

// @f4 0x14042edd0
namespace ns_MenuTopicManager_SetDialogueMenuOpen {
// Stand-in for the owner class until include/ defines it.
struct Owner {
    uint8_t unknown0[76];
    bool value;
};

// Stores the incoming value into the object's field.
void MenuTopicManager_SetDialogueMenuOpen(Owner* p, bool value) { p->value = value; }
}   // namespace ns_MenuTopicManager_SetDialogueMenuOpen

// @f4 0x14042ede0
namespace ns_MenuTopicManager_SetDialogueMenuSlow {
// Stand-in for the owner class until include/ defines it.
struct Owner {
    uint8_t unknown0[80];
    bool value;
};

// Stores the incoming value into the object's field.
void MenuTopicManager_SetDialogueMenuSlow(Owner* p, bool value) { p->value = value; }
}   // namespace ns_MenuTopicManager_SetDialogueMenuSlow

// @f4 0x14042edf0
namespace ns_Actor_SetDisableQueued {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt440Mask400(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[272] |= 0x400;
    } else {
        fields[272] &= ~0x400;
    }
}
}   // namespace ns_Actor_SetDisableQueued

// @f4 0x14042ee10
namespace ns_TESObjectREFR_SetDisplayGeometry {
class TESObjectREFR;

// src: RTTI and CommonLibF4, TESObjectREFR::SetDisplayGeometry, slot 0xBB.
extern "C" void TESObjectREFR_SetDisplayGeometry(TESObjectREFR*, bool)
{
}
}   // namespace ns_TESObjectREFR_SetDisplayGeometry

// @f4 0x14042ee20
namespace ns_Actor_SetFlag {
extern "C" void Actor_SetFlag(void* rcx, uint32_t edx, uint8_t r8b)
{
    struct TargetStruct {
        uint8_t unk00[0x43c];
        uint32_t value;
    };

    TargetStruct* target = (TargetStruct*)rcx;
    uint32_t mask = 1 << edx;

    if (r8b != 0)
    {
        target->value |= mask;
    }
    else
    {
        target->value &= ~mask;
    }
}
}   // namespace ns_Actor_SetFlag

// @f4 0x14042ee50
namespace ns_bhkCharacterController_SetGravFrictDampSpeed {
extern "C" float bhkCharacterController_fGravFrictionDampSpeed;
void bhkCharacterController_SetGravFrictDampSpeed(float v) {
    if (v > 0.0f) bhkCharacterController_fGravFrictionDampSpeed = v;
}
}   // namespace ns_bhkCharacterController_SetGravFrictDampSpeed

// @f4 0x14042ee70
namespace ns_MultiBoundMarkerData_SetHalfExtents {
struct S { uint32_t a, b, c; };
void MultiBoundMarkerData_SetHalfExtents(S* dst, S* src) {
    dst->a = src->a; dst->b = src->b; dst->c = src->c;
}
}   // namespace ns_MultiBoundMarkerData_SetHalfExtents

// @f4 0x14042ee90
namespace ns_PlayerCharacter_SetHolotape {
struct Obj {
    char m_pad_0x0[0xa40];
    void* m_value;
};

void PlayerCharacter_SetHolotape(Obj* self, void* v) { self->m_value = v; }
}   // namespace ns_PlayerCharacter_SetHolotape

// @f4 0x14042eea0
namespace ns_bhkPickData_SetIncrementPickTime {
struct Obj {
    char m_pad[0xdc];
    unsigned char m_value;
};

void bhkPickData_SetIncrementPickTime(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace ns_bhkPickData_SetIncrementPickTime

// @f4 0x14042eeb0
namespace ns_ExtraDismemberedLimbs_SetLastHitLimb {
// Stand-in for the owner class until include/ defines it.
struct Owner {
    uint8_t unknown0[68];
    int value;
};

// Stores the incoming value into the object's field.
void ExtraDismemberedLimbs_SetLastHitLimb(Owner* p, int value) { p->value = value; }
}   // namespace ns_ExtraDismemberedLimbs_SetLastHitLimb

// @f4 0x14042eec0
namespace ns_BSStringT_char_256_FixedLengthMemoryManagementPol_SetLength {
struct S { char pad[0x108]; uint16_t f; };
void BSStringT_char_256_FixedLengthMemoryManagementPol_SetLength(S* self, uint64_t v) {
    uint16_t x = 0xffff;
    if (v <= 0xffff) x = (uint16_t)v;
    self->f = x;
}
}   // namespace ns_BSStringT_char_256_FixedLengthMemoryManagementPol_SetLength

// @f4 0x14042eee0
namespace ns_BSFadeNode_SetMandatoryUpdate {
struct S { char pad[0x108]; uint64_t flags; };
void BSFadeNode_SetMandatoryUpdate(S* self, bool set) {
    if (set) self->flags |= 0x10000000ull;
    else self->flags &= ~0x10000000ull;
}
}   // namespace ns_BSFadeNode_SetMandatoryUpdate

// @f4 0x14042ef00
namespace ns_BSStringT_char_256_FixedLengthMemoryManagementPol_SetMaxLength {
struct S { char pad[0x10a]; uint16_t f; };
void BSStringT_char_256_FixedLengthMemoryManagementPol_SetMaxLength(S* self, uint64_t v) {
    uint16_t x = 0xffff;
    if (v <= 0xffff) x = (uint16_t)v;
    self->f = x;
}
}   // namespace ns_BSStringT_char_256_FixedLengthMemoryManagementPol_SetMaxLength

// @f4 0x14042ef20
namespace ns_TESObjectREFR_SetMovementComplete {
class TESObjectREFR;

// src: RTTI and CommonLibF4, TESObjectREFR::SetMovementComplete, slot 0xAF.
extern "C" void TESObjectREFR_SetMovementComplete(TESObjectREFR*, bool)
{
}
}   // namespace ns_TESObjectREFR_SetMovementComplete

// @f4 0x14042ef30
namespace ns_BSLight_SetOccluded {
struct Obj {
    char m_pad[0x17c];
    unsigned char m_value;
};

void BSLight_SetOccluded(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace ns_BSLight_SetOccluded

// @f4 0x14042ef40
namespace ns_TESObjectREFR_AddOutfitFunctor_SetOutfit {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void TESObjectREFR_AddOutfitFunctor_SetOutfit(UnkObject* self, void* value) {
    self->unk08 = value;
}
}   // namespace ns_TESObjectREFR_AddOutfitFunctor_SetOutfit

// @f4 0x14042ef50
namespace ns_bhkCharacterController_SetPitchAngle {
void bhkCharacterController_SetPitchAngle(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x334) = value;
}
}   // namespace ns_bhkCharacterController_SetPitchAngle

// @f4 0x14042ef60
namespace ns_BSFadeNode_SetPreviousMaxAlpha {
void BSFadeNode_SetPreviousMaxAlpha(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x1b4) = value;
}
}   // namespace ns_BSFadeNode_SetPreviousMaxAlpha

// @f4 0x14042ef70
namespace ns_TESObjectREFR_SetRefPermanentlyDeleted {
// Sets or clears one of the object's active flags.  src: reasoned name
void TESForm_SetInGameFormFlags(void* self, uint32_t mask, bool on);

// Sets the "hidden" flag on the object.  src: reasoned name
void TESObjectREFR_SetRefPermanentlyDeleted(void* self, bool on)
{
    TESForm_SetInGameFormFlags(self, 0x80, on);
}
}   // namespace ns_TESObjectREFR_SetRefPermanentlyDeleted

// @f4 0x14042ef80
namespace ns_bhkCharacterController_SetRollAngle {
void bhkCharacterController_SetRollAngle(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x338) = value;
}
}   // namespace ns_bhkCharacterController_SetRollAngle

// @f4 0x14042ef90
namespace ns_TESObjectREFR_SetRunsInLow {
class TESObjectREFR;

// src: RTTI and CommonLibF4, TESObjectREFR::SetRunsInLow, slot 0xA9.
extern "C" void TESObjectREFR_SetRunsInLow(TESObjectREFR*, bool)
{
}
}   // namespace ns_TESObjectREFR_SetRunsInLow

// @f4 0x14042efa0
namespace ns_TESObjectREFR_HandleOutfitItemsFunctor_SetSecondDataAsStackIndex {
// Stand-in for the owner class until include/ defines it.
struct Owner {
    int value;
};

// Stores the incoming value into the object's field.
void TESObjectREFR_HandleOutfitItemsFunctor_SetSecondDataAsStackIndex(void*, int value, Owner* p) { p->value = value; }
}   // namespace ns_TESObjectREFR_HandleOutfitItemsFunctor_SetSecondDataAsStackIndex

// @f4 0x14042efb0
namespace ns_NiAVObject_SetSelectiveUpdate {
struct S { char pad[0x108]; uint64_t flags; };
void NiAVObject_SetSelectiveUpdate(S* self, bool set) {
    if (set) self->flags |= 2;
    else self->flags &= ~2ull;
}
}   // namespace ns_NiAVObject_SetSelectiveUpdate

// @f4 0x14042efd0
namespace ns_NiAVObject_SetSelectiveUpdateRigid {
struct S { char pad[0x108]; uint64_t flags; };
void NiAVObject_SetSelectiveUpdateRigid(S* self, bool set) {
    if (set) self->flags |= 0x10;
    else self->flags &= ~0x10ull;
}
}   // namespace ns_NiAVObject_SetSelectiveUpdateRigid

// @f4 0x14042eff0
namespace ns_NiAVObject_SetSelectiveUpdateTransforms {
struct S { char pad[0x108]; uint64_t flags; };
void NiAVObject_SetSelectiveUpdateTransforms(S* self, bool set) {
    if (set) self->flags |= 4;
    else self->flags &= ~4ull;
}
}   // namespace ns_NiAVObject_SetSelectiveUpdateTransforms
