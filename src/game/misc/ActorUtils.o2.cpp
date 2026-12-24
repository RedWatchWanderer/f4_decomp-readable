// Functions of game/misc/ActorUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <stdint.h>
#include <emmintrin.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include <string.h>
#include "MemoryManager.h"

// @f4 0x140ca63f0
namespace ns_ActorUtils_CanAlterActorValue {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x170];
    int m170; // +0x170
};

struct Object2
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
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual void vf160();
    virtual void vf161();
    virtual void vf162();
    virtual void vf163();
    virtual void vf164();
    virtual void vf165();
    virtual void vf166();
    virtual void vf167();
    virtual void vf168();
    virtual void vf169();
    virtual void vf170();
    virtual void vf171();
    virtual void vf172();
    virtual void vf173();
    virtual void vf174();
    virtual void vf175();
    virtual void vf176();
    virtual void vf177();
    virtual void vf178();
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void vf183();
    virtual void vf184();
    virtual void vf185();
    virtual void vf186();
    virtual void vf187();
    virtual void vf188();
    virtual void vf189();
    virtual void vf190();
    virtual void vf191();
    virtual unsigned char vf192(unsigned char);
};

struct Object3
{
    uint8_t pad0[0x128];
    void* m128; // +0x128
    uint8_t pad130[0xd8];
    void* m208; // +0x208
};

Object3* BSTSingletonImplicit_ActorValue_QInstance();
unsigned char ActorUtils_IsConditionDismembered(void*, void*);

bool ActorUtils_CanAlterActorValue(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m170 == 5)
    {
        if (apArg1->vf192(1) == 0)
        {
            if ((void*)apArg2 != (void*)BSTSingletonImplicit_ActorValue_QInstance()->m128 && (void*)apArg2 != (void*)BSTSingletonImplicit_ActorValue_QInstance()->m208)
            {
                return ((ActorUtils_IsConditionDismembered(apArg1, apArg2)) == 0);
            }
            if ((ActorUtils_IsConditionDismembered(apArg1, BSTSingletonImplicit_ActorValue_QInstance()->m128)) != 0 || (ActorUtils_IsConditionDismembered(apArg1, BSTSingletonImplicit_ActorValue_QInstance()->m208)) != 0)
            {
                return false;
            }
        }
    }
    return true;
}
}   // namespace ns_ActorUtils_CanAlterActorValue

// @f4 0x140ca64b0
namespace ns_ActorUtils_IsConditionDismembered {
struct ExtraDataList;

struct Owner
{
    bool (**unk00)(Owner*, bool);
    uint8_t unk08[0xf8];
    ExtraDataList* extraData;
};

struct Limb
{
    uint8_t unk00[0x24];
    uint8_t limb;
};

struct LimbData
{
    uint8_t unk00[0x20];
    Limb** limbs;
    uint8_t unk28[8];
    uint32_t count;
};

struct Match
{
    uint8_t unk00[0x100];
    const void* bound;
};

extern Owner* TESObjectREFR_pPlayerRefr;

extern "C" LimbData* ExtraDataList_GetDismembermentExtra(const ExtraDataList* list);
extern "C" bool ExtraDataList_RemoveDismembermentExtra(ExtraDataList* list);
extern "C" void* Actor_GetBodyPartData(Owner* owner);
extern "C" Match* BGSBodyPartData_GetBodyPart_BGSBodyPartDefs_LIMB_ENUM(void* source, uint8_t limb);

bool ActorUtils_IsConditionDismembered(Owner* owner, const void* tag)
{
    bool found = false;
    LimbData* limbData = ExtraDataList_GetDismembermentExtra(owner->extraData);
    if (limbData != 0)
    {
        if (owner == TESObjectREFR_pPlayerRefr && !owner->unk00[192](owner, false))
        {
            ExtraDataList_RemoveDismembermentExtra(owner->extraData);
        }
        else if (limbData->count > 0)
        {
            void* source = Actor_GetBodyPartData(owner);
            if (source != 0)
            {
                for (uint32_t i = 0; i < limbData->count && !found; ++i)
                {
                    Limb* limb = limbData->limbs[i];
                    Match* match = BGSBodyPartData_GetBodyPart_BGSBodyPartDefs_LIMB_ENUM(source, limb->limb);
                    found = match != 0 && match->bound == tag;
                }
            }
        }
    }
    return found;
}
}   // namespace ns_ActorUtils_IsConditionDismembered

// @f4 0x140ca6740
namespace ns_ActorUtils_GetDrawnWeaponWeight {
struct Object
{
    uint8_t unknown000[0x134];
    uint32_t unknown134;
    uint8_t unknown138[0x1c8];
    void* unknown300;
};

void AIProcess_ForEachEquippedItem_lambda_ee49d3d5(void* target, uint8_t index, float*** result);

float ActorUtils_GetDrawnWeaponWeight(Object* object)
{
    float result = 0.0f;
    if (object->unknown300 != 0)
    {
        int32_t state = (object->unknown134 >> 1) & 7;
        if (state >= 3)
        {
            float* value = &result;
            float** values = &value;
            AIProcess_ForEachEquippedItem_lambda_ee49d3d5(object->unknown300, 0x2b, &values);
        }
    }
    return result;
}
}   // namespace ns_ActorUtils_GetDrawnWeaponWeight

// @f4 0x140ca6aa0
namespace ns_ActorUtils_GetActorBoundLocation {
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    NiPoint3A() {}
    explicit NiPoint3A(const NiPoint3& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
    }
    void SetVector(__m128 point) { _mm_store_ps(&x, point); }
    __m128 GetVector() const { return _mm_load_ps(&x); }
};

class TESObjectREFR {
public:
    float GetScale() const;
    const NiPoint3A& GetPosition() const { return position; }

    const NiPoint3& QueryBoundMax(NiPoint3& result) const { return dispatch->getBoundMax(this, result); }
    const NiPoint3& QueryBoundMin(NiPoint3& result) const { return dispatch->getBoundMin(this, result); }

private:
    struct Dispatch {
        void* precedingBounds[0x498 / sizeof(void*)];
        const NiPoint3& (*getBoundMin)(const TESObjectREFR*, NiPoint3&);
        const NiPoint3& (*getBoundMax)(const TESObjectREFR*, NiPoint3&);
    };
    const Dispatch* dispatch;
    unsigned char precedingPosition[0xc8];
    NiPoint3A position;
};

class Actor : public TESObjectREFR {
public:
    NiPoint3& GetActorRotation(NiPoint3& rotation) const;
};

namespace ActorUtils {
void ApplyActorRotation(const NiPoint3& rotation, NiPoint3& position);

// src: PC_PDB_2019 0x140ca6aa0
float GetActorBoundLocation(const Actor& actor, NiPoint3& position)
{
    NiPoint3 bound;
    const NiPoint3A maximum(actor.QueryBoundMax(bound));
    const NiPoint3A minimum(actor.QueryBoundMin(bound));
    NiPoint3A center;
    const float scale = actor.GetScale();
    const __m128 bottom = minimum.GetVector();
    const __m128 top = maximum.GetVector();
    const __m128 dimensions = _mm_sub_ps(top, bottom);
    const float width = _mm_cvtss_f32(dimensions);
    const float length = _mm_cvtss_f32(_mm_shuffle_ps(dimensions, dimensions, _MM_SHUFFLE(1, 1, 1, 1)));
    const float diameter = width > length ? width : length;
    center.SetVector(_mm_mul_ps(_mm_mul_ps(_mm_add_ps(top, bottom), _mm_set1_ps(0.5f)),
                               _mm_set1_ps(scale)));
    NiPoint3 rotation;
    ApplyActorRotation(actor.GetActorRotation(rotation), center);
    center.z = 0.0f;
    const __m128 location = _mm_add_ps(actor.GetPosition().GetVector(), center.GetVector());
    position.x = _mm_cvtss_f32(location);
    position.y = _mm_cvtss_f32(_mm_shuffle_ps(location, location, _MM_SHUFFLE(1, 1, 1, 1)));
    position.z = _mm_cvtss_f32(_mm_shuffle_ps(location, location, _MM_SHUFFLE(2, 2, 2, 2)));
    return diameter * 0.5f * scale;
}
}
}   // namespace ns_ActorUtils_GetActorBoundLocation

// @f4 0x140ca6d90
namespace ns_ActorUtils_ShouldRedressForObject {
struct InventoryForm
{
    void* vtable;
    uint64_t formState;
    uint32_t flags;
    uint32_t formId;
    uint16_t formVersion;
    uint8_t formType;
};

struct InventoryRules
{
    uint8_t ruleState[0x1c0];
    uint32_t keywordId;
};

struct InventoryMenu
{
    uint8_t menuState[0x418];
    InventoryRules* rules;
};

bool Actor_IsInActiveCombat(InventoryMenu* menu);
bool TESObjectARMO_GetShield(InventoryForm* form, uint32_t keywordId);

bool ActorUtils_ShouldRedressForObject(InventoryMenu* menu, InventoryForm* form)
{
    if (Actor_IsInActiveCombat(menu))
    {
        if (form->formType == 0x1d && !TESObjectARMO_GetShield(form, menu->rules->keywordId))
            return true;
    }
    else
    {
        const uint32_t formType = form->formType;
        if (formType == 29 || formType == 34 || formType == 43 || formType == 44)
            return true;
    }
    return false;
}
}   // namespace ns_ActorUtils_ShouldRedressForObject

// @f4 0x140ca7020
namespace ns_ActorUtils_FixupCollisionForLandedFlyingActor {
// ActorUtils_FixupCollisionForLandedFlyingActor: when the character is eligible and has a free controller, tries to move it to
// its current position scaled into world units; on failure flags it (0x20000) and returns
// false. Returns true in every other case.

extern __m128 vHk2BSScaleSC_ActorUtils;

struct MoveFlags
{
    unsigned char a;
    unsigned char b;
    unsigned char c;
    unsigned char d;
    unsigned char e;
};

struct MoveController
{
    int hknpCharacterContext_getState();
};

class MovableCharacter
{
public:
    bool ActorUtils_FixupCollisionForLandedFlyingActor();
    bool Actor_DoesFly();
    MovableCharacter* Actor_GetCharController();
    bool bhkCharacterController_CheckGoodPos(__m128* a_position, MoveFlags* a_flags, int a_unk);

    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual __m128* GetPosition(__m128* a_out, bool a_world);

    unsigned char pad08[0x298];
    MoveController controller;
    unsigned char pad2a1[0x5f];
    unsigned int flags;
};

bool MovableCharacter::ActorUtils_FixupCollisionForLandedFlyingActor()
{
    if (Actor_DoesFly()) {
        MovableCharacter* actor = Actor_GetCharController();
        if (actor && actor->controller.hknpCharacterContext_getState() == 0) {
            MoveFlags moveFlags;
            moveFlags.a = 0;
            moveFlags.b = 0;
            moveFlags.c = 1;
            moveFlags.d = 1;
            moveFlags.e = 0;
            __m128 position;
            actor->GetPosition(&position, true);
            __m128 scaled = _mm_mul_ps(vHk2BSScaleSC_ActorUtils, position);
            if (!actor->bhkCharacterController_CheckGoodPos(&scaled, &moveFlags, 0)) {
                actor->flags |= 0x20000;
                return false;
            }
        }
    }
    return true;
}
}   // namespace ns_ActorUtils_FixupCollisionForLandedFlyingActor

// @f4 0x140ca7130
namespace ns_ActorUtils_ArmorRatingVisitorBase_operator_call {
class TESForm;
class Actor;
class ExtraDataList;

class TBO_InstanceData {
public:
  virtual void DeleteThis(unsigned int auiFlags) throw();
  volatile long uiRefCount;
  char cData[0x48];
  unsigned short usRating;
};

class TESObjectARMO {
public:
  void *vtbl;
  char cFormData[0x12];
  unsigned char cFormType;
  char cArmorData[0x289];
  unsigned short usRating;
};

class BGSInventoryItem {
public:
  class Stack {
  public:
    char cRefCount[0x10];
    Stack *spNextStack;
    ExtraDataList *spExtra;
    unsigned int uiCount;
    unsigned short usFlags;
    ExtraDataList *GetExtra() const { return spExtra; }
    bool IsEquipped() const { return (usFlags & 7) != 0; }
  };
  TESObjectARMO *pObject;
  Stack *spStackData;
  template <class Visitor> void VisitStacks(Visitor &arVisitor) const {
    const Stack *pStack = spStackData;
    bool bMore;
    do {
      if (!pStack)
        break;
      bMore = arVisitor(pStack);
      pStack = pStack->spNextStack;
    } while (bMore);
  }
};

class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  BGSObjectInstance(TESForm *apObject, TBO_InstanceData *apInstanceData) throw();
  ~BGSObjectInstance() throw() {
    TBO_InstanceData *pData = spInstanceData;
    if (pData && _InterlockedDecrement(&pData->uiRefCount) == 0)
      pData->DeleteThis(1);
  }
};

extern const BGSInventoryItem::Stack *BGSInventoryItem_GetStackAt(const BGSInventoryItem *self, unsigned int auiIndex) throw();
extern TBO_InstanceData *ExtraDataList_GetInstanceData(const ExtraDataList *self) throw();
extern float ExtraDataList_GetHealthPerc(const ExtraDataList *self) throw();
extern float GamePlayFormulas_CalculateItemHealthArmorBonus(float afItemHealth, const TESObjectARMO *apArmor, const TBO_InstanceData *apData) throw();
extern bool BGSEntryPoint_HandleEntryPoint(int aeEntryPoint, Actor *apActor, ...) throw();

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

namespace ActorUtils {
class ArmorRatingVisitorBase {
public:
  virtual bool ShouldVisit(const TESObjectARMO *apArmor);
  virtual void PostVisit(const TESObjectARMO *apArmor);
  bool CallShouldVisit(const TESObjectARMO *apArmor) throw() { return ShouldVisit(apArmor); }
  void CallPostVisit(const TESObjectARMO *apArmor) throw() { PostVisit(apArmor); }
  BSContainer::ForEachResult operator()(const BGSInventoryItem &arItem, unsigned int auiStackID);

  const Actor &rActor;
  float fRating;
  float fArmorPerks;
  bool bCheckEquipped;
};

// src: PC_PDB_2019 0x140ca7130
BSContainer::ForEachResult ArmorRatingVisitorBase::operator()(const BGSInventoryItem &arItem,
                                                              unsigned int auiStackID) {
  TESObjectARMO *pArmor = arItem.pObject;
  if (pArmor && pArmor->cFormType == 0x1d && CallShouldVisit(pArmor)) {
    const BGSInventoryItem::Stack *pcurrentStack = 0;
    if (auiStackID == 0xFFFFFFFF) {
      auto kFindStack = [&](const BGSInventoryItem::Stack *apStack) -> bool {
        pcurrentStack = (!bCheckEquipped || apStack->IsEquipped()) ? apStack : 0;
        return pcurrentStack == 0;
      };
      arItem.VisitStacks(kFindStack);
    } else {
      pcurrentStack = BGSInventoryItem_GetStackAt(&arItem, auiStackID);
    }
    TBO_InstanceData *pData = pcurrentStack ? ExtraDataList_GetInstanceData(pcurrentStack->spExtra) : 0;
    float fvalue = -1.0f;
    ExtraDataList *pExtra = arItem.spStackData->spExtra;
    float fHealth = ExtraDataList_GetHealthPerc(pExtra);
    float fBonus = GamePlayFormulas_CalculateItemHealthArmorBonus(fHealth > 1.0f ? fHealth : 1.0f, pArmor, ExtraDataList_GetInstanceData(pExtra));
    float fRaw = ((pData ? pData->usRating : pArmor->usRating) + fBonus) * fArmorPerks;
    float fRounded = (float)(int)fRaw;
    fvalue = fRounded - fRaw >= 0.0f ? fRounded : fRounded + 1.0f;
    Actor *pActor = const_cast<Actor *>(&rActor);
    BGSObjectInstance instance((TESForm *)pArmor, ExtraDataList_GetInstanceData(arItem.spStackData->GetExtra()));
    BGSEntryPoint_HandleEntryPoint(0x55, pActor, &instance, &fvalue);
    fRating += fvalue;
    CallPostVisit(pArmor);
  }
  return BSContainer::kContinue;
}
}
}   // namespace ns_ActorUtils_ArmorRatingVisitorBase_operator_call

// @f4 0x140ca7340
namespace ns_lambda_a3416aed_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_a3416aed_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_lambda_a3416aed_operator_call

// @f4 0x140ca7370
namespace ns_lambda_fb3c1545_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_fb3c1545_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_lambda_fb3c1545_operator_call

// @f4 0x140ca73b0
namespace ns_lambda_006c0694_operator_call {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_006c0694_operator_call(char* arg0, char* arg1)
{
    if (arg1 != 0) {
        char* value1 = *reinterpret_cast<char**>(arg1);
        char* result2 = (*reinterpret_cast<char* (***)(char*)>(arg1))[58](arg1);
        if (result2 != 0) {
            char* value3 = *reinterpret_cast<char**>(arg0);
            char* value4 = *reinterpret_cast<char**>((value3 + 0x50));
            uint8_t result5 = (*reinterpret_cast<uint8_t (***)(char*, char*, uint32_t)>((value3 + 0x50)))[1]((value3 + 0x50), arg1, 0);
            if (result5 != 0) {
                char* value6 = *reinterpret_cast<char**>((arg0 + 0x8));
                *reinterpret_cast<char**>(value6) = arg1;
            }
        }
    }
    char* value9 = *reinterpret_cast<char**>((arg0 + 0x8));
    char* value10 = *reinterpret_cast<char**>(value9);
    bool value11 = value10 == 0;
    return value11;
}
}   // namespace ns_lambda_006c0694_operator_call

// @f4 0x140ca7560
namespace ns_lambda_5dbedc48_operator_call {
class Handler
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void Apply(void* target, float amount);
};

struct Source
{
    char pad00[0x20];
    void* target; // +0x20

    void* QTarget() const;
};

inline void* Source::QTarget() const
{
    return target;
}

struct Manager
{
    char pad00[0x58];
    Handler handler; // +0x58
};

struct Owner
{
    Manager* manager; // +0x0

    int operator()(Source* apDamageType, int aiValue);
};

// src: PC_PDB_2019 0x140ca7560
int Owner::operator()(Source* apDamageType, int aiValue)
{
    void* target = apDamageType ? apDamageType->QTarget() : NULL;
    if (target && aiValue)
        manager->handler.Apply(target, (float)aiValue);
    return true;
}
}   // namespace ns_lambda_5dbedc48_operator_call

// @f4 0x140ca75b0
namespace ns_lambda_27bc849b_operator_call {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_27bc849b_operator_call(char* arg0, char* arg1, void* arg2, void* arg3)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    float value2 = *reinterpret_cast<float*>((arg1 + 0x8));
    char* value3 = *reinterpret_cast<char**>(arg1);
    char* value4 = *reinterpret_cast<char**>((value1 + 0x58));
    (*reinterpret_cast<void (***)(char*, char*, float, void*)>((value1 + 0x58)))[5]((value1 + 0x58), value3, value2, arg3);
    return 1;
}
}   // namespace ns_lambda_27bc849b_operator_call

// @f4 0x140ca7600
namespace ns_lambda_f91bca49_operator_call {
extern "C" bool BGSEquipSlot_ConditionRequired(void* self, void* arg);
extern "C" void ActorEquipManager_UnequipSlot(void* a, void* b, void* c, bool d, bool e);
extern "C" void* BSTSingletonSDMBase_pinstanceS_71;

struct Cls {
    void* unk00;
    void* unk08;
};

extern "C" uint32_t lambda_f91bca49_operator_call(Cls* self, void* arg)
{
    void* rdi = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(arg) + 0x10);
    void* rdx = self->unk00;
    if (BGSEquipSlot_ConditionRequired(rdi, rdx)) {
        ActorEquipManager_UnequipSlot(BSTSingletonSDMBase_pinstanceS_71, self->unk08, rdi, true, false);
        return 0;
    }
    return 1;
}
}   // namespace ns_lambda_f91bca49_operator_call

// @f4 0x140ca7670
namespace ns_lambda_1d0727b0_operator_call {
struct Resolver;

struct Node
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual Resolver* unk2b8();

    uint8_t unk08Bytes[0x12];
    uint8_t kind;
};

struct Context
{
    Node* node;
};

struct Source
{
    void* unk00;
};

struct Info
{
    void* unk00;
    union {
        uint16_t unk08;
        void* unk08Ptr;
    };
    Node* unk10;
    void* unk18;
};

struct Resolver
{
    uint64_t unk00[7];
    void* unk38;
    uint64_t unk40[0xf];
    void* unkB8;
};

void BGSInventoryItem_ForEachStack_BGSInventoryItem_GetEquippedStackFunctor(Context* context, Info* info);
Resolver* BGSInventoryItem_GetInstanceData(Context* context, uint16_t index);
void BGSTypedFormValuePair_ForEachPair_lambda_a2a3701d(Info* info, void* target);
void BGSTypedFormValuePair_ForEachPair_lambda_acc8e3ff(Info* info, void* target);

int lambda_1d0727b0_operator_call(Source* source, Context* context)
{
    Node* node = context->node;
    if (node == 0)
        return 1;

    Info info;
    bool flag;

    uint8_t kind = node->kind;
    if (kind == 0x1d)
    {
        info.unk00 = 0;
        info.unk08 = 0;
        info.unk10 = node;
        info.unk18 = 0;
        BGSInventoryItem_ForEachStack_BGSInventoryItem_GetEquippedStackFunctor(context, &info);

        Resolver* __restrict resolved = BGSInventoryItem_GetInstanceData(context, info.unk08);
        if (resolved == 0)
            resolved = node->unk2b8();

        flag = true;
        if (resolved != 0)
        {
            info.unk00 = source->unk00;
            info.unk08Ptr = &flag;
            BGSTypedFormValuePair_ForEachPair_lambda_a2a3701d(&info, resolved->unk38);
        }
    }
    else if (kind == 0x2b)
    {
        info.unk00 = 0;
        info.unk08 = 0;
        info.unk10 = node;
        info.unk18 = 0;
        BGSInventoryItem_ForEachStack_BGSInventoryItem_GetEquippedStackFunctor(context, &info);

        Resolver* __restrict resolved = BGSInventoryItem_GetInstanceData(context, info.unk08);
        if (resolved == 0)
            resolved = node->unk2b8();

        flag = true;
        if (resolved != 0)
        {
            info.unk00 = source->unk00;
            info.unk08Ptr = &flag;
            BGSTypedFormValuePair_ForEachPair_lambda_acc8e3ff(&info, resolved->unkB8);
        }
    }

    return 1;
}
}   // namespace ns_lambda_1d0727b0_operator_call

// @f4 0x140ca7860
namespace ns_lambda_8a2e8a6b_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_8a2e8a6b_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_8a2e8a6b_operator_call

// @f4 0x140ca78e0
namespace ns_lambda_e7c4731d_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* apList, void* apObject, unsigned int auiValue);

bool lambda_e7c4731d_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_e7c4731d_operator_call

// @f4 0x140ca7990
namespace ns_lambda_8e5e8c47_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_8e5e8c47_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_8e5e8c47_operator_call

// @f4 0x140ca79e0
namespace ns_lambda_8e5e8c47_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_8e5e8c47_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_8e5e8c47_helper_func_cdecl

// @f4 0x140ca7a60
namespace ns_lambda_3790b1fb_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_3790b1fb_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_3790b1fb_operator_call

// @f4 0x140ca7a80
namespace ns_lambda_3790b1fb_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool lambda_3790b1fb_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, apArg);
	return true;
}
}   // namespace ns_lambda_3790b1fb_helper_func_cdecl

// @f4 0x140ca7b20
namespace ns_lambda_44f92950_operator_call {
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
int lambda_44f92950_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, slot);
    return 1;
}
}   // namespace ns_lambda_44f92950_operator_call

// @f4 0x140ca7b60
namespace ns_lambda_f26f4973_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int lambda_f26f4973_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_lambda_f26f4973_operator_call

// @f4 0x140ca7b90
namespace ns_lambda_b7a29f16_operator_call {
uint64_t BGSInventoryItem_IsEquipped_u_int(uint64_t, uint32_t);
uint64_t BGSInventoryItem_GetInstanceData(uint64_t, uint32_t);
uint64_t BGSTypedFormValuePair_ForEachPair_ResistanceCollection(uint64_t, uint64_t);
typedef uint64_t (*MemberCallback_49)(uint64_t);

uint32_t lambda_b7a29f16_operator_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult211 = BGSInventoryItem_IsEquipped_u_int(arg2, 0);
    if (!(static_cast<uint8_t>(callResult211) == 0)) {
        const uint64_t value301 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t value381 = *reinterpret_cast<const uint64_t*>(arg2);
        if (!(value381 == 0)) {
            const uint8_t value461 = *reinterpret_cast<const uint8_t*>(value381 + 0x1a);
            if (!(value461 != 0x1d)) {
                const uint64_t callResult571 = BGSInventoryItem_GetInstanceData(arg2, 0);
                if (callResult571 != 0) {
                    const uint64_t value841 = *reinterpret_cast<const uint64_t*>(callResult571 + 0x30);
                    const uint64_t callResult911 = BGSTypedFormValuePair_ForEachPair_ResistanceCollection(value301, value841);
                } else {
                    const uint64_t value671 = *reinterpret_cast<const uint64_t*>(value381);
                    const uint64_t callResult731 = (*reinterpret_cast<const MemberCallback_49*>(value671 + 0x2b8))(value381);
                    if (!(callResult731 == 0)) {
                        const uint64_t value841 = *reinterpret_cast<const uint64_t*>(callResult731 + 0x30);
                        const uint64_t callResult911 = BGSTypedFormValuePair_ForEachPair_ResistanceCollection(value301, value841);
                    }
                }
            }
        }
    }
    return 1;
}
}   // namespace ns_lambda_b7a29f16_operator_call

// @f4 0x140ca7c30
namespace ns_lambda_bfa7a2eb_operator_call {
extern "C" bool BGSInventoryItem_IsEquipped_u_int(void*, int);
extern "C" int DamageResistanceCollector_operator_call(void*, void*);
int lambda_bfa7a2eb_operator_call(void** self, void* arg2) {
    if (BGSInventoryItem_IsEquipped_u_int(arg2, 0)) {
        return DamageResistanceCollector_operator_call(*self, arg2);
    }
    return 1;
}
}   // namespace ns_lambda_bfa7a2eb_operator_call

// @f4 0x140ca7ca0
namespace ns_lambda_a2a3701d_operator_call {
extern "C" {
    extern float real_3f800000;
    extern float real_bf800000;
}

struct lambda_a2a3701d_operator_call_Inner {
    uint8_t unk00[0x58];
};

struct lambda_a2a3701d_operator_call_Outer {
    lambda_a2a3701d_operator_call_Inner* inner;
    uint8_t* flag;
};

struct lambda_a2a3701d_operator_call_Target {
    uint8_t unk00[0x1a];
    uint8_t type;
};

typedef void (*lambda_a2a3701d_operator_call_VFunc)(void*, int, lambda_a2a3701d_operator_call_Target*, float);

extern "C" int32_t lambda_a2a3701d_operator_call(lambda_a2a3701d_operator_call_Outer* self, lambda_a2a3701d_operator_call_Target* target, uint32_t count)
{
    if (target != nullptr && target->type == 0x62 && count != 0) {
        float scale;
        if (*self->flag != 0) {
            scale = real_3f800000;
        } else {
            scale = real_bf800000;
        }
        lambda_a2a3701d_operator_call_Inner* inner = self->inner;
        void** vtable = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(inner) + 0x58);
        lambda_a2a3701d_operator_call_VFunc func = reinterpret_cast<lambda_a2a3701d_operator_call_VFunc>(vtable[6]);
        float value = static_cast<float>(static_cast<int64_t>(count)) * scale;
        func(reinterpret_cast<uint8_t*>(inner) + 0x58, 1, target, value);
    }
    return 1;
}
}   // namespace ns_lambda_a2a3701d_operator_call

// @f4 0x140ca7d30
namespace ns_lambda_acc8e3ff_operator_call {
extern "C" {
    extern float real_3f800000;
    extern float real_bf800000;
}

struct lambda_a2a3701d_operator_call_Inner {
    uint8_t unk00[0x58];
};

struct lambda_a2a3701d_operator_call_Outer {
    lambda_a2a3701d_operator_call_Inner* inner;
    uint8_t* flag;
};

struct lambda_a2a3701d_operator_call_Target {
    uint8_t unk00[0x1a];
    uint8_t type;
};

typedef void (*lambda_a2a3701d_operator_call_VFunc)(void*, int, lambda_a2a3701d_operator_call_Target*, float);

extern "C" int32_t lambda_acc8e3ff_operator_call(lambda_a2a3701d_operator_call_Outer* self, lambda_a2a3701d_operator_call_Target* target, uint32_t count)
{
    if (target != nullptr && target->type == 0x62 && count != 0) {
        float scale;
        if (*self->flag != 0) {
            scale = real_3f800000;
        } else {
            scale = real_bf800000;
        }
        lambda_a2a3701d_operator_call_Inner* inner = self->inner;
        void** vtable = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(inner) + 0x58);
        lambda_a2a3701d_operator_call_VFunc func = reinterpret_cast<lambda_a2a3701d_operator_call_VFunc>(vtable[6]);
        float value = static_cast<float>(static_cast<int64_t>(count)) * scale;
        func(reinterpret_cast<uint8_t*>(inner) + 0x58, 1, target, value);
    }
    return 1;
}
}   // namespace ns_lambda_acc8e3ff_operator_call

// @f4 0x140ca7db0
namespace ns_lambda_ba723688_operator_call {
extern "C" bool BGSInventoryItem_IsEquipped_u_int(void*, int);
extern "C" int lambda_1d0727b0_operator_call(void*, void*);
int lambda_ba723688_operator_call(void** self, void* arg2) {
    if (BGSInventoryItem_IsEquipped_u_int(arg2, 0)) {
        return lambda_1d0727b0_operator_call(*self, arg2);
    }
    return 1;
}
}   // namespace ns_lambda_ba723688_operator_call

// @f4 0x140ca7ea0
namespace ns_lambda_cc3b6c6f_operator_call {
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

uint32_t lambda_cc3b6c6f_operator_call(Functor* self, Form** form)
{
    return (*self)(form);
}
}   // namespace ns_lambda_cc3b6c6f_operator_call

// @f4 0x140ca7f30
namespace ns_BSTObjectArena_Add_ActorValueInfo_float {
extern "C" void* BSTObjectArena_Reserve_ActorUtils(void* self);

struct Node {
    void* unk00;
    float unk08;
};

extern "C" uint32_t BSTObjectArena_Add_ActorValueInfo_float(void* self, void* arg, float value)
{
    Node* node = static_cast<Node*>(BSTObjectArena_Reserve_ActorUtils(self));
    if (node != nullptr) {
        node->unk08 = value;
        node->unk00 = arg;
    }
    return *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x38) - 1;
}
}   // namespace ns_BSTObjectArena_Add_ActorValueInfo_float

// @f4 0x140ca7f70
namespace ns_BSCRC32_CRC_BGSDamageType_BGSDamageType_u_int {
extern "C" {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_BGSDamageType_BGSDamageType_u_int: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_BGSDamageType_BGSDamageType_u_int(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *value, seed);
    return hash;
}
}   // namespace ns_BSCRC32_CRC_BGSDamageType_BGSDamageType_u_int

// @f4 0x140ca7f90
namespace ns_BSCRC32_CRC_BGSDamageType_BGSDamageType_u_int_BSIntToType_8 {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t*, uint64_t, uint32_t);

// Hashes the value the source points at and returns the result.
uint32_t BSCRC32_CRC_BGSDamageType_BGSDamageType_u_int_BSIntToType_8(uint64_t* source, uint32_t seed, uint32_t count)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *source, seed);
    return hash;
}
}   // namespace ns_BSCRC32_CRC_BGSDamageType_BGSDamageType_u_int_BSIntToType_8

// @f4 0x140ca7fb0
namespace ns_BSTArray_CopyTo_BSTArray_EquippedItem_BSScrapArrayAllocator {
class TESForm;
class TBO_InstanceData;
class BGSEquipSlot;

// src: PC_PDB_2019 (BGSObjectInstance; operator= is out of line, BGSObjectInstance_operator_assign)
class BGSObjectInstance
{
public:
    BGSObjectInstance& operator=(const BGSObjectInstance& arOther);

    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

// src: RTTI (EquippedItemData)
class EquippedItemData : public NiRefObject
{
};

// src: PC_PDB_2019 (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(const NiPointer& arPointer)
    {
        if (m_pObject != arPointer.m_pObject)
        {
            T* pOld = m_pObject;
            T* pNew = arPointer.m_pObject;
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (EquippedItem)
class EquippedItem
{
public:
    BGSObjectInstance item;
    const BGSEquipSlot* equipSlot;
    uint32_t equipIndex;
    NiPointer<EquippedItemData> data;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(const T* apItem) : pItem(apItem) {}
        const T& operator*() const { return *pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pItem != arOther.pItem; }

        const T* pItem;
    };

    T* GetData() const { return static_cast<T*>(this->data); }
    const_iterator begin() const { return const_iterator(size == 0 ? 0 : GetData()); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : GetData() + size); }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiCount);

    // Grows the buffer to hold auiCount items.
    bool Reserve(uint32_t auiCount)
    {
        const uint32_t uiCapacity = this->capacity;
        return uiCapacity >= auiCount || BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), uiCapacity, auiCount, sizeof(T));
    }

    // Copies the items into arDestArray, assigning over the items it already has.
    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const
    {
        bool bResult = false;
        if (arDestArray.size >= size)
        {
            uint32_t uiIndex = 0;
            for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
                arDestArray.GetData()[uiIndex++] = *it;
            arDestArray.SetSize(size);
            bResult = true;
        }
        else if (arDestArray.Reserve(size))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
            {
                if (uiIndex < uiDestSize)
                    arDestArray.GetData()[uiIndex++] = *it;
                else
                    arDestArray.Add(*it);
            }
            bResult = true;
        }
        return bResult;
    }
};

// src: PC_PDB_2019 0x140ca7fb0
template bool BSTArray<EquippedItem, BSTArrayHeapAllocator>::CopyTo<EquippedItem, BSScrapArrayAllocator>(BSTArray<EquippedItem, BSScrapArrayAllocator>&) const;
}   // namespace ns_BSTArray_CopyTo_BSTArray_EquippedItem_BSScrapArrayAllocator

// @f4 0x140caa040
namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_ConstructDefaultItems {
void BGSObjectInstance_ctor_TESForm_TBO_InstanceData(void* member, uint32_t zero, uint32_t unused);

struct Slot
{
    void* unk00;
    void* unk08;
    void* unk10;
    uint32_t unk18;
    uint32_t pad1c;
    void* unk20;
};

struct SlotTable
{
    void* unk00;
    Slot* slots;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_ConstructDefaultItems(SlotTable* table, uint32_t index, uint32_t count)
{
    Slot* slot = table->slots + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (slot != 0)
        {
            BGSObjectInstance_ctor_TESForm_TBO_InstanceData(slot, 0, 0);
            slot->unk10 = 0;
            slot->unk18 = 0xffffffff;
            slot->unk20 = 0;
        }
        ++slot;
    }
}
}   // namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_ConstructDefaultItems

// @f4 0x140caa180
namespace ns_BSTScatterTableKernel_GetAt_ActorUtils_2 {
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

    TableEntry* BSTScatterTableKernel_GetAt_ActorUtils_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_ActorUtils_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_ActorUtils_2

// @f4 0x140caa200
namespace ns_BSTScatterTableBase_GetAtImpl_BGSDamageType_int {
extern "C" {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTableBase_GetAtImpl_BGSDamageType_int(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSDamageType_int

// @f4 0x140caa2a0
namespace ns_AIProcess_GetEquippedItems_BSScrapArray_EquippedItem {
struct AIProcess_GetEquippedItems_BSScrapArray_EquippedItem_Owner;
struct AIProcess_GetEquippedItems_BSScrapArray_EquippedItem_Target;

BSSpinLock* AIProcess_GetEquippedItemArrayLock(AIProcess_GetEquippedItems_BSScrapArray_EquippedItem_Owner* owner);
AIProcess_GetEquippedItems_BSScrapArray_EquippedItem_Target* AIProcess_GetEquippedItemArray(AIProcess_GetEquippedItems_BSScrapArray_EquippedItem_Owner* owner);
void BSSpinLock_Lock(BSSpinLock* lock, int spins);
void BSTArray_CopyTo_BSTArray_EquippedItem_BSScrapArrayAllocator(AIProcess_GetEquippedItems_BSScrapArray_EquippedItem_Target* target, void* argument);

// Forwards the argument to the owner's target while holding the owner's lock, when it has one.
void AIProcess_GetEquippedItems_BSScrapArray_EquippedItem(AIProcess_GetEquippedItems_BSScrapArray_EquippedItem_Owner* owner, void* argument)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(owner);
    if (lock) {
        BSSpinLock_Lock(lock, 0);
    }
    AIProcess_GetEquippedItems_BSScrapArray_EquippedItem_Target* target = AIProcess_GetEquippedItemArray(owner);
    if (target) {
        BSTArray_CopyTo_BSTArray_EquippedItem_BSScrapArrayAllocator(target, argument);
    }
    if (lock) {
        lock->Unlock();
    }
}
}   // namespace ns_AIProcess_GetEquippedItems_BSScrapArray_EquippedItem

// @f4 0x140caa330
namespace ns_BSTScatterTableKernel_GetNewEntry_ActorUtils {
struct HashEntry
{
    uint32_t key;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

HashEntry* BSTScatterTableKernel_GetNewEntry_ActorUtils(HashTable* table, HashEntry* entries)
{
    HashEntry* freeEntry = nullptr;
    const uint32_t freeCount = table->freeCount;
    if (freeCount != 0)
    {
        const uint32_t mask = table->capacity - 1;
        size_t cursor = table->freeCursor;
        do
        {
            const uint32_t index = static_cast<uint32_t>(cursor - 1) & mask;
            cursor = index;
            table->freeCursor = static_cast<uint32_t>(cursor);
            HashEntry* entry = &entries[index];
            freeEntry = entry->next == nullptr ? entry : freeEntry;
        }
        while (freeEntry == nullptr);
        table->freeCount = freeCount - 1;
    }
    return freeEntry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_ActorUtils

// @f4 0x140caa3b0
namespace ns_bhkCharacterController_GetPosition_NiPoint3A {
extern __m128 vHk2BSScaleSC_ActorUtils;

struct Object
{
    virtual void unknown000() {}
    virtual void unknown008() {}
    virtual void unknown010() {}
    virtual void unknown018() {}
    virtual void unknown020() {}
    virtual void unknown028() {}
    virtual void unknown030() {}
    virtual void unknown038() {}
    virtual void unknown040() {}
    virtual void unknown048() {}
    virtual void unknown050() {}
    virtual void unknown058() {}
    virtual void unknown060() {}
    virtual void unknown068() {}
    virtual void unknown070() {}
    virtual void unknown078() {}
    virtual void unknown080() {}
    virtual void unknown088() {}
    virtual void unknown090() {}
    virtual void unknown098() {}
    virtual void unknown0a0() {}
    virtual void unknown0a8() {}
    virtual void unknown0b0() {}
    virtual void unknown0b8() {}
    virtual void unknown0c0() {}
    virtual void unknown0c8() {}
    virtual void unknown0d0() {}
    virtual void unknown0d8() {}
    virtual void unknown0e0() {}
    virtual void unknown0e8() {}
    virtual void unknown0f0() {}
    virtual void unknown0f8() {}
    virtual void unknown100() {}
    virtual void unknown108() {}
    virtual void unknown110() {}
    virtual void unknown118() {}
    virtual void unknown120() {}
    virtual void unknown128() {}
    virtual void unknown130() {}
    virtual void unknown138() {}
    virtual void unknown140() {}
    virtual void unknown148() {}
    virtual void unknown150() {}
    virtual void unknown158() {}
    virtual void unknown160() {}
    virtual void unknown168() {}
    virtual void unknown170() {}
    virtual void unknown178() {}
    virtual void unknown180() {}
    virtual void unknown188() {}
    virtual void unknown190() {}
    virtual void unknown198(__m128* values, uint8_t flag) {}
};

void bhkCharacterController_GetPosition_NiPoint3A(Object* object, __m128* result)
{
    __m128 values;
    object->unknown198(&values, 1);
    *result = _mm_mul_ps(vHk2BSScaleSC_ActorUtils, values);
}
}   // namespace ns_bhkCharacterController_GetPosition_NiPoint3A

// @f4 0x140caa3e0
namespace ns_BSTScatterTableDefaultHashPolicy_BGSDamageType_Hash {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_BGSDamageType_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *value, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_BGSDamageType_Hash

// @f4 0x140caa4a0
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSDamageType_int {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSDamageType_int()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSDamageType_int

// @f4 0x140caa4b0
namespace ns_BSTObjectArena_PageEnd_ActorUtils {
void* BSTObjectArena_PageEnd_ActorUtils(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x200);
}
}   // namespace ns_BSTObjectArena_PageEnd_ActorUtils

// @f4 0x140caa4c0
namespace ns_BSTObjectArena_PageEndT_ActorUtils {
void* BSTObjectArena_PageEndT_ActorUtils(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x200);
}
}   // namespace ns_BSTObjectArena_PageEndT_ActorUtils

// @f4 0x140caa4d0
namespace ns_ActorUtils_ArmorRatingVisitorBase_PostProcess {
namespace ActorUtils {
    class ArmorRatingVisitorBase;
}

// src: RTTI (slot 1 of ActorUtils::ArmorRatingVisitorBase's vtable); the function's name is not known. It does nothing (an empty virtual function).
void ActorUtils_ArmorRatingVisitorBase_PostProcess(ActorUtils::ArmorRatingVisitorBase* object)
{
}
}   // namespace ns_ActorUtils_ArmorRatingVisitorBase_PostProcess

// @f4 0x140caa4e0
namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_QAllocSize {
// The object this getter reads.
struct UnkObject {
    int32_t unk00;  // +0x00
    int32_t unk04;  // +0x04
    int32_t unk08;  // +0x08
    int32_t unk0c;  // +0x0c
    int32_t unk10;  // +0x10
};

int32_t BSTArray_EquippedItem_BSScrapArrayAllocator_QAllocSize(UnkObject *object)
{
    return object->unk10;
}
}   // namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_QAllocSize

// @f4 0x140caa4f0
namespace ns_BSTObjectArena_QEmpty_ActorUtils {
class NiAVObject {
public:
    bool BSTObjectArena_QEmpty_ActorUtils();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::BSTObjectArena_QEmpty_ActorUtils()
{
    return flags == 0;
}
}   // namespace ns_BSTObjectArena_QEmpty_ActorUtils

// @f4 0x140caa500
namespace ns_ActorValue_QIGNORE_PLAYER_WHILE_FRENZIED {
extern const uint64_t* BSTSingletonImplicit_ActorValue_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot418() {
    return BSTSingletonImplicit_ActorValue_QInstance()[131];
}
}   // namespace ns_ActorValue_QIGNORE_PLAYER_WHILE_FRENZIED

// @f4 0x140caa590
namespace ns_BSTScatterTableBase_Rehash_ActorUtils {
// Element of the hashed array (0x18 bytes).
struct Node {
    void* key;
    void* f08;
    void* f10;
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    uint32_t unk00;         // +0x00
    uint32_t f04;           // +0x04 count
    uint32_t f08;           // +0x08
    uint32_t f0c;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* f18;              // +0x18 allocator context
    Node* f20;     // +0x20 data

    void BSTScatterTableBase_Rehash_ActorUtils();
};

extern void* ScrapHeap_Allocate_u_int64_u_int64(void*, uint64_t, int);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(int*, void*, int);
extern void BSTScatterTableKernel_SetAt_ActorUtils_2(Cls*, Node*, int, Node*);
extern void ScrapHeap_Deallocate(void*, void*);

void Cls::BSTScatterTableBase_Rehash_ActorUtils()
{
    uint32_t count = f04;
    Node* old = f20;
    uint32_t cap = count ? count * 2 : 8;
    Node* data = (Node*)ScrapHeap_Allocate_u_int64_u_int64(f18, (uint64_t)cap * sizeof(Node), 16);
    f04 = cap;
    f08 = cap;
    f20 = data;
    f0c = cap;
    if (data) {
        Node* q = data;
        for (uint32_t i = cap; i != 0; --i) {
            q->f10 = 0;
            ++q;
        }
    }
    if (old) {
        Node* p = old;
        uint32_t i = count;
        while (i != 0) {
            --i;
            if (p->f10) {
                int h;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&h, p->key, 0);
                BSTScatterTableKernel_SetAt_ActorUtils_2(this, f20, h, p);
            }
            ++p;
        }
        ScrapHeap_Deallocate(f18, old);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_ActorUtils

// @f4 0x140caa660
namespace ns_BSTObjectArena_RemoveHeadPage_ActorUtils {
struct Node
{
    uint8_t unknown000[0x200];
    Node* unknown200;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* unknown008;
    Node** unknown010;
    Node* unknown018;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage_ActorUtils(Object* object, bool flag)
{
    Node* node = object->unknown008;
    Node* next = node->unknown200;
    if (node == object->unknown018)
    {
        object->unknown010 = &object->unknown008;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->unknown018 = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (flag)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, node);
        object->unknown008 = next;
    }
    else
    {
        node->unknown200 = object->unknown020;
        Node* previousHead = object->unknown008;
        object->unknown008 = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_ActorUtils

// @f4 0x140caa6e0
namespace ns_BSTObjectArena_Reserve_ActorUtils {
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x200];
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
void* BSTObjectArena_Reserve_ActorUtils(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x200) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaScrapAlloc_Allocate(q, 0x208);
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
    q->cur += 0x10;
    return slot;
}
}   // namespace ns_BSTObjectArena_Reserve_ActorUtils

// @f4 0x140caa770
namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_SetAllocSize {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_EquippedItem_BSScrapArrayAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_EquippedItem_BSScrapArrayAllocator_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 40);
}
}   // namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_SetAllocSize

// @f4 0x140caa7c0
namespace ns_BSTScatterTableKernel_SetAt_ActorUtils_2 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_ActorUtils_2(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_ActorUtils(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_ActorUtils_2(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry_ActorUtils(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_ActorUtils_2

// @f4 0x140caa910
namespace ns_BSTScatterTableBase_SetAtImpl_BGSDamageType_int {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_ActorUtils(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_ActorUtils(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BGSDamageType_int(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_ActorUtils(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_ActorUtils(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSDamageType_int

// @f4 0x140caa9a0
namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_SetSize {
void* BSTArray_EquippedItem_BSScrapArrayAllocator_ConstructDefaultItems(void* self, uint32_t auiStart, uint32_t auiCount);
void BSTArray_EquippedItem_BSScrapArrayAllocator_DestructItems(void* self, uint32_t auiStart, uint32_t auiCount);
bool BSScrapArrayAllocator_Allocate(void* self, uint32_t auiCount, uint32_t auiItemSize);
extern "C" bool BSScrapArrayAllocator_Reallocate(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);

class EquipCountedObject
{
public:
    virtual ~EquipCountedObject();

    long lRefCount;
};

class EquipInstanceObject
{
public:
    virtual void Unused00();
    virtual void DeleteThis();

    long lRefCount;
};

class EquipOwningPointer
{
public:
    void DecRefCount()
    {
        EquipCountedObject* pObject = m_pObject;
        if (pObject != NULL)
        {
            long lNewCount = _InterlockedDecrement(&pObject->lRefCount);
            if (lNewCount == 0)
                delete pObject;
        }
    }

    EquipCountedObject* m_pObject;
};

class EquipInstancePointer
{
public:
    void DecRefCount()
    {
        EquipInstanceObject* pObject = m_pObject;
        if (pObject != NULL)
        {
            long lNewCount = _InterlockedDecrement(&pObject->lRefCount);
            if (!lNewCount)
                pObject->DeleteThis();
        }
    }

    EquipInstanceObject* m_pObject;
};

class EquippedItem
{
public:
    void Destroy()
    {
        pInstance.DecRefCount();
        pOwner.DecRefCount();
    }

    uint32_t uiUnk00;
    uint32_t uiUnk04;
    EquipOwningPointer pOwner;
    uint32_t uiUnk10;
    uint32_t uiUnk14;
    uint32_t uiUnk18;
    uint32_t uiUnk1C;
    EquipInstancePointer pInstance;
};

class EquippedArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    bool BSTArray_EquippedItem_BSScrapArrayAllocator_SetSize(uint32_t aiNewSize);

    __forceinline void DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
    {
        EquippedItem* pItem = static_cast<EquippedItem*>(data) + aiStartIndex;
        if (aiCount == 0)
            return;
        size_t uiLeft = aiCount;
        do
        {
            pItem->Destroy();
            ++pItem;
        } while (--uiLeft);
    }
};

bool EquippedArray::BSTArray_EquippedItem_BSScrapArrayAllocator_SetSize(uint32_t aiNewSize)
{
    bool bResult = true;

    if (aiNewSize == 0)
    {
        if (data != NULL)
        {
            DestructItems(0, size);
            size = 0;
        }
    }
    else if (aiNewSize == size)
    {
        bResult = true;
    }
    else
    {
        if (aiNewSize > capacity)
        {
            if (!capacity)
                bResult = BSScrapArrayAllocator_Allocate(this, aiNewSize, sizeof(EquippedItem));
            else
                bResult = BSScrapArrayAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(EquippedItem));

            if (bResult)
                BSTArray_EquippedItem_BSScrapArrayAllocator_ConstructDefaultItems(this, size, aiNewSize - size);
        }
        else if (aiNewSize < size)
        {
            BSTArray_EquippedItem_BSScrapArrayAllocator_DestructItems(this, aiNewSize, size - aiNewSize);
        }
        else
        {
            BSTArray_EquippedItem_BSScrapArrayAllocator_ConstructDefaultItems(this, size, aiNewSize - size);
        }
    }

    if (bResult)
        size = aiNewSize;
    return bResult;
}
}   // namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_SetSize

// @f4 0x140caaaf0
namespace ns_ActorUtils_ArmorRatingVisitorBase_ShouldProcess {
namespace ActorUtils {
class ArmorRatingVisitorBase {
public:
    virtual bool ShouldProcess() const;
};

bool ArmorRatingVisitorBase::ShouldProcess() const
{
    return true;
}
}
}   // namespace ns_ActorUtils_ArmorRatingVisitorBase_ShouldProcess

// @f4 0x140caab00
namespace ns_BSTArray_BGSKeyword_BSTArrayHeapAllocator_begin {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_BGSKeyword_BSTArrayHeapAllocator_begin(Owner* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace ns_BSTArray_BGSKeyword_BSTArrayHeapAllocator_begin

// @f4 0x140caab20
namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_begin {
struct SourceStruct
{
    uint8_t unk00[24];
};

extern "C" uint64_t* BSTArray_EquippedItem_BSScrapArrayAllocator_begin(SourceStruct* self, uint64_t* dest)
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
}   // namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_begin

// @f4 0x140caab40
namespace ns_BSTArray_BGSKeyword_BSTArrayHeapAllocator_end {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_BGSKeyword_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_BGSKeyword_BSTArrayHeapAllocator_end

// @f4 0x140caab70
namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_end {
struct SourceStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

extern "C" uint64_t* BSTArray_EquippedItem_BSScrapArrayAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk18;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t base = self->unk08;
        uint64_t multiplier = static_cast<uint64_t>(count) * 5;
        *dest = base + (multiplier << 3);
    }

    return dest;
}
}   // namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_end
