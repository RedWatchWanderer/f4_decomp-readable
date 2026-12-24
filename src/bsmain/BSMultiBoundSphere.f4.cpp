// Functions of bsmain/BSMultiBoundSphere in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiPoint3.h"

// @f4 0x141cc7270
namespace ns_BSMultiBoundSphere_CreateClone {
extern MemoryManager MemoryManager_Instance_cbuffer;extern int MemoryManager_Instance_uiinitFence;void MemoryManager_UpdateInitState(MemoryManager*,int*);
struct Clone;struct Vector {float x,y,z;};
struct __declspec(novtable) Base_BSMultiBoundShape_ctor {
virtual void slot0();
virtual void slot1();
virtual void slot2();
virtual void slot3();
virtual void slot4();
virtual void slot5();
virtual void slot6();
virtual void slot7();
virtual void slot8();
virtual void slot9();
virtual void slot10();
virtual void slot11();
virtual void slot12();
virtual void slot13();
virtual void slot14();
virtual void slot15();
virtual void slot16();
virtual void slot17();
virtual void slot18();
virtual void slot19();
virtual void slot20();
virtual void slot21();
virtual void slot22();
virtual void slot23();
virtual void slot24();
virtual void slot25();
virtual void slot26();
virtual void slot27();
virtual void slot28();
virtual void slot29();
virtual void slot30();
virtual void slot31();
virtual void slot32();
virtual void slot33();
virtual void slot34();
virtual void slot35();
virtual void slot36();
virtual void slot37();
virtual void slot38();
virtual void slot39();
virtual void slot40();
virtual void slot41();
virtual void slot42();
virtual void slot43();
virtual void slot44();
virtual void slot45();
virtual void slot46();
virtual void slot47();
virtual void SetCenter(const Vector*);void* field8;void* field10;Base_BSMultiBoundShape_ctor();};
// src: RTTI BSMultiBoundSphere in original vtable installation.
struct BSMultiBoundSphere:Base_BSMultiBoundShape_ctor {Vector center;unsigned radius;BSMultiBoundSphere(){};void BSMultiBoundShape_CopyMembers(BSMultiBoundSphere*,Clone*);BSMultiBoundSphere* CreateClone(Clone*);};
BSMultiBoundSphere* BSMultiBoundSphere::CreateClone(Clone* clone){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer,&MemoryManager_Instance_uiinitFence);void* storage=MemoryManager_Instance_cbuffer.Allocate(sizeof(BSMultiBoundSphere),0,false);BSMultiBoundSphere* result=storage?new(storage)BSMultiBoundSphere:0;BSMultiBoundShape_CopyMembers(result,clone);result->SetCenter(&center);result->radius=radius;return result;}
}   // namespace ns_BSMultiBoundSphere_CreateClone
