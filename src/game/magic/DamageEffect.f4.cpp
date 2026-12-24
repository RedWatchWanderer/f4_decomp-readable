// Functions of game/magic/DamageEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140c59c40
namespace ns_DamageEffect_AdjustForPerks {
class TESForm {
public:
  char header[0x1a];
  unsigned char cFormType;
};
class TBO_InstanceData;
class MagicItem;
class MagicTarget;
class TESObjectREFR;
class Actor;
class BSIntrusiveRefCounted {
public:
  long refCount;
  long DecRef() {
    return _InterlockedDecrement(&refCount);
  }
};
class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
  virtual ~TBO_InstanceData();
};
struct BSTSmartPointerIntrusiveRefCount {
  template <class T> static void Release(T *ptr) {
    if (!ptr->DecRef())
      delete ptr;
  }
};
template <class T, class Policy> class BSTSmartPointer {
public:
  T *pointer;
  ~BSTSmartPointer() {
    T *old = pointer;
    if (old)
      Policy::Release(old);
  }
  operator T *() const { return pointer; }
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount>
      spInstanceData;
  BGSObjectInstance(TESForm *, TBO_InstanceData *);
};

class DamageTypeForm : public TESForm {
public:
  char pad[0x28 - sizeof(TESForm)];
  MagicItem *spell;
};
class EffectSetting {
public:
  char pad[0x78];
  TESForm *damageType;
  TESForm *QDamageType() const { return damageType; }
};
class MagicCaster {
public:
  virtual void Unk_00();
  virtual void Unk_01();
  virtual void CastSpellImmediate(MagicItem *, bool, TESObjectREFR *, float,
                                  bool, float, Actor *);
};
class Actor {
public:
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
  virtual void Unk_33();
  virtual void Unk_34();
  virtual void Unk_35();
  virtual void Unk_36();
  virtual void Unk_37();
  virtual void Unk_38();
  virtual void Unk_39();
  virtual void Unk_3A();
  virtual void Unk_3B();
  virtual void Unk_3C();
  virtual void Unk_3D();
  virtual void Unk_3E();
  virtual void Unk_3F();
  virtual void Unk_40();
  virtual void Unk_41();
  virtual void Unk_42();
  virtual void Unk_43();
  virtual void Unk_44();
  virtual void Unk_45();
  virtual void Unk_46();
  virtual void Unk_47();
  virtual void Unk_48();
  virtual void Unk_49();
  virtual void Unk_4A();
  virtual void Unk_4B();
  virtual void Unk_4C();
  virtual void Unk_4D();
  virtual void Unk_4E();
  virtual void Unk_4F();
  virtual void Unk_50();
  virtual void Unk_51();
  virtual void Unk_52();
  virtual void Unk_53();
  virtual void Unk_54();
  virtual void Unk_55();
  virtual void Unk_56();
  virtual void Unk_57();
  virtual void Unk_58();
  virtual void Unk_59();
  virtual void Unk_5A();
  virtual void Unk_5B();
  virtual void Unk_5C();
  virtual void Unk_5D();
  virtual void Unk_5E();
  virtual void Unk_5F();
  virtual void Unk_60();
  virtual void Unk_61();
  virtual void Unk_62();
  virtual void Unk_63();
  virtual void Unk_64();
  virtual void Unk_65();
  virtual void Unk_66();
  virtual void Unk_67();
  virtual void Unk_68();
  virtual void Unk_69();
  virtual void Unk_6A();
  virtual void Unk_6B();
  virtual void Unk_6C();
  virtual void Unk_6D();
  virtual void Unk_6E();
  virtual void Unk_6F();
  virtual void Unk_70();
  virtual void Unk_71();
  virtual void Unk_72();
  virtual void Unk_73();
  virtual void Unk_74();
  virtual void Unk_75();
  virtual void Unk_76();
  virtual void Unk_77();
  virtual void Unk_78();
  virtual void Unk_79();
  virtual void Unk_7A();
  virtual void Unk_7B();
  virtual MagicCaster *GetMagicCaster(int aSource);
};
class MagicTarget {
public:
  Actor *GetTargetAsActor();
};
extern bool BGSEntryPoint_HandleEntryPoint(int arg0, Actor *arg1, ...);
extern const float real_3f800000;

class ActiveEffect {
public:
  virtual void Unk_00();
  virtual void AdjustForPerks(Actor *apCaster, MagicTarget *apTarget);
  EffectSetting *QEffectSetting() const;
  char pad[0x48 - 8];
  TESForm *spell;
  char pad2[0x80 - 0x50];
  float fMagnitude;
};
class DamageEffect : public ActiveEffect {
public:
  virtual void AdjustForPerks(Actor *apCaster, MagicTarget *apTarget);
  TESForm *GetDamageType() const {
    return (QEffectSetting() && QEffectSetting()->QDamageType() &&
            QEffectSetting()->QDamageType()->cFormType == 0xC)
               ? QEffectSetting()->QDamageType()
               : 0;
  }
};

// src: PC_PDB_2019 0x140c59c40
void DamageEffect::AdjustForPerks(Actor *apCaster, MagicTarget *apTarget) {
  ActiveEffect::AdjustForPerks(apCaster, apTarget);
  TESForm *damageType = GetDamageType();
  if (damageType) {
    Actor *apTargetActor = apTarget ? apTarget->GetTargetAsActor() : 0;
    BGSObjectInstance spellInstance(spell, 0);
    BGSObjectInstance targetInstance(apTargetActor ? (TESForm *)apTargetActor : 0, 0);
    BGSObjectInstance damageTypeInstance(damageType, 0);
    BGSObjectInstance casterInstance((TESForm *)apCaster, 0);
    float fmagnitude = fMagnitude;
    if (apCaster)
      BGSEntryPoint_HandleEntryPoint(0x70, apCaster, &targetInstance, &spellInstance,
                    &damageTypeInstance, &fmagnitude);
    if (apTargetActor)
      BGSEntryPoint_HandleEntryPoint(0x71, apTargetActor, &casterInstance, &spellInstance,
                    &damageTypeInstance, &fmagnitude);
    fMagnitude = fmagnitude;
    if (apCaster && ((DamageTypeForm *)damageType)->spell)
      apCaster->GetMagicCaster(3)->CastSpellImmediate(
          ((DamageTypeForm *)damageType)->spell, false, (TESObjectREFR *)apTargetActor,
          real_3f800000, false, 0.0f, 0);
  }
}
}   // namespace ns_DamageEffect_AdjustForPerks

// @f4 0x140c59e60
namespace ns_DamageEffect_Instantiate {
extern __declspec(thread) int32_t etMemContextS_2;

struct AllocContext
{
	AllocContext(int32_t a_context) : saved(etMemContextS_2) { etMemContextS_2 = a_context; }
	void Restore() { etMemContextS_2 = saved; }

	int32_t saved;
};

class MemoryManager  // src: RTTI
{
public:
	void MemoryManager_UpdateInitState(int32_t* a_state);  // initialize
	void* Allocate(size_t a_size, uint32_t a_alignment, bool a_aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

struct GameData
{
	uint8_t unk00[0xD8];
	void*   unkD8;  // D8
};

GameData* BSTSingletonImplicit_ActorValue_QInstance();

class __declspec(novtable) ActiveEffectBase
{
public:
	ActiveEffectBase(void* a_caster, void* a_target, void* a_effect, void* a_source) { ValueModifierEffect_ctor_Actor_MagicItem_EffectItem_ActorValueInfo(a_caster, a_target, a_effect, a_source); }

	void ValueModifierEffect_ctor_Actor_MagicItem_EffectItem_ActorValueInfo(void* a_caster, void* a_target, void* a_effect, void* a_source) throw();  // initialize

	virtual void Unk00();

	static void* operator new(size_t a_size)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
		return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
	}
	static void operator delete(void* a_memory);

	uint8_t unk08[0xA0];
};

class DamageEffect : public ActiveEffectBase  // src: RTTI
{
public:
	DamageEffect(void* a_caster, void* a_target, void* a_effect, void* a_source) : ActiveEffectBase(a_caster, a_target, a_effect, a_source) {}

	virtual void Unk00();
};

DamageEffect* DamageEffect_Instantiate(void* a_caster, void* a_target, void* a_effect)
{
	AllocContext context(0x5C);
	DamageEffect* effect = new DamageEffect(a_caster, a_target, a_effect, BSTSingletonImplicit_ActorValue_QInstance()->unkD8);
	context.Restore();
	return effect;
}
}   // namespace ns_DamageEffect_Instantiate
