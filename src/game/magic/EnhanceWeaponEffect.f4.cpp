// Functions of game/magic/EnhanceWeaponEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x140d23cd0
namespace ns_EnhanceWeaponEffect_Instantiate {
extern __declspec(thread) unsigned etMemContextS_2;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS_2){etMemContextS_2=v;}~Tag(){etMemContextS_2=old;}};extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;
// src: PC_PDB_2019 0x140d23cd0
class Actor;class MagicItem;class EffectItem;class ActorValueInfo;struct ActorInventoryEvent;class ActiveEffect{public:virtual ~ActiveEffect();void*f8;void*f10;void*f18;void*f20;void*f28;void*f30;void*f38;void*f40;void*f48;void*f50;void*f58;void*f60;void*f68;void*f70;void*f78;void*f80;void*f88;void*f90;};class DualValueModifierEffect:public ActiveEffect{public:void*f98;void*fA0;void*fA8;void*fB0;DualValueModifierEffect(Actor*,MagicItem*,EffectItem*);};template<class T>class BSTEventSink{public:virtual ~BSTEventSink(){}virtual void ProcessEvent(const T*);};class EnhanceWeaponEffect:public DualValueModifierEffect,public BSTEventSink<ActorInventoryEvent>{public:const ActorValueInfo*pSecondaryActorValue;EnhanceWeaponEffect(Actor*c,MagicItem*s,EffectItem*e):DualValueModifierEffect(c,s,e),pSecondaryActorValue(0){}virtual ~EnhanceWeaponEffect();static ActiveEffect*Instantiate(Actor*,MagicItem*,EffectItem*);};
ActiveEffect* EnhanceWeaponEffect::Instantiate(Actor*apCaster,MagicItem*apSpell,EffectItem*apEffect){Tag tag(0x5c);if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);void*memory=MemoryManager_Instance_cbuffer.MemoryManager_Allocate(sizeof(EnhanceWeaponEffect),0,false);return memory?new(memory)EnhanceWeaponEffect(apCaster,apSpell,apEffect):0;}
}   // namespace ns_EnhanceWeaponEffect_Instantiate
