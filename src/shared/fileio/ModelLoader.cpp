// Functions of shared/fileio/ModelLoader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <float.h>
#include <new>
#include <Windows.h>
#include <windows.h>
#include <string.h>
#include <stdarg.h>
#include <stdio.h>
#include "BSFaceGenAnimationData.h"
#include "MemoryManager.h"
#include <atomic>
#include "BSSimpleList.h"
#include <utility>
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "BSTArray.h"

// @f4 0x1400e0d10
namespace ns_ModelLoader_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool ModelLoader_lambda_3917b636_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_ModelLoader_lambda_3917b636_operator_call

// @f4 0x1400e0d60
namespace ns_ModelLoader_lambda_1b9035d8_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool ModelLoader_lambda_1b9035d8_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, handle);
    return true;
}
}   // namespace ns_ModelLoader_lambda_1b9035d8_operator_call

// @f4 0x1400e0da0
namespace ns_ModelLoader_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ModelLoader_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_ModelLoader_lambda_4b841932_operator_call

// @f4 0x1400e0e10
namespace ns_QueuedModel_PostProcess {
struct Object;

struct Object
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
};


void QueuedModel_PostProcess(Object* apArg1)
{
    apArg1->vf23();
}
}   // namespace ns_QueuedModel_PostProcess

// @f4 0x1400e0e20
namespace ns_QueuedModel_GenerateKey {
extern volatile long IOTask_iStaticCounter;
extern volatile long IOTask_iStaticOffset;

union QueueKey {
    uint64_t value;
    struct { uint16_t sequence; uint16_t serialLow; uint16_t serialHigh; uint8_t type; uint8_t priority; } parts;
};

class QueuedModel {
public:
    virtual void GenerateKey();
    QueueKey key;
};

// src: PC_PDB_2019 0x1400e0e20
void QueuedModel::GenerateKey() {
    const unsigned int sequence = _InterlockedIncrement(&IOTask_iStaticCounter);
    const unsigned char priority = key.parts.priority;
    const unsigned int serial = _InterlockedIncrement(&IOTask_iStaticOffset);
    key.value = static_cast<unsigned short>(sequence) + ((uint64_t(2) << 48) +
        ((int64_t(serial) << 16) + (uint64_t(priority) << 56)));
}
}   // namespace ns_QueuedModel_GenerateKey

// @f4 0x1400e0e70
namespace ns_QueuedModel_ctor {
extern uint8_t BSQueuedResourceCollection_vftable_BSModelDB_QueuedFile[];
extern uint8_t BSQueuedResourceCollection_vftable_BSModelDB_IEntryDB[];
extern uint8_t QueuedModel_vftable_QueuedFile[];
extern uint8_t QueuedModel_vftable_BSResource[];
void BSQueuedResourceCollectionBase_ctor_IO_TASK_PRIORITY(uint64_t, uint64_t, uint64_t, uint8_t);
void BSTArrayBase_ctor(uint64_t);

uint64_t * QueuedModel_ctor(uint64_t *argument1,uint64_t argument2)

{
  BSQueuedResourceCollectionBase_ctor_IO_TASK_PRIORITY((uint64_t)(argument1),(uint64_t)(argument2),(uint64_t)(0),(uint8_t)(1));
  *argument1 = (uint64_t)BSQueuedResourceCollection_vftable_BSModelDB_QueuedFile;
  argument1[0xc] = (uint64_t)BSQueuedResourceCollection_vftable_BSModelDB_IEntryDB;
  *(uint32_t *)(argument1 + 0x11) = 0x80000000;
  BSTArrayBase_ctor((uint64_t)(argument1 + 0x18));
  *(uint32_t *)(argument1 + 0x19) = 0xffffffff;
  *(uint32_t *)(argument1 + 0x1a) = 0xffffffff;
  *argument1 = (uint64_t)QueuedModel_vftable_QueuedFile;
  argument1[0xc] = (uint64_t)QueuedModel_vftable_BSResource;
  return argument1;
}
}   // namespace ns_QueuedModel_ctor

// @f4 0x1400e0ef0
namespace ns_QueuedModel_RequestBaseModel {
uint64_t TESModelDB_TESQueuedHandles_AddRequest();

uint64_t QueuedModel_RequestBaseModel(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc0);
    const uint64_t callResult1 = TESModelDB_TESQueuedHandles_AddRequest();
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc0);
    if (value1 >= value3) {
        return callResult1;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0xd0) = value1;
    return callResult1;
}
}   // namespace ns_QueuedModel_RequestBaseModel

// @f4 0x1400e0f30
namespace ns_QueuedModel_DoRequestHandles {
struct Object;

struct Object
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
};


void QueuedModel_DoRequestHandles(Object* apArg1)
{
    apArg1->vf22();
}
}   // namespace ns_QueuedModel_DoRequestHandles

// @f4 0x1400e0f40
namespace ns_QueuedReference_ctor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x58u];
    void* m60; // +0x60
    uint8_t pad68[376];
    void* m1e0; // +0x1e0
    int m1e8; // +0x1e8
    uint8_t pad1ec[0x10c];
    void* m2f8; // +0x2f8
    int32_t m300; // +0x300
    uint8_t pad304[0x4];
    int m308; // +0x308
    uint8_t pad30c[0x4];
    void* m310; // +0x310
    void* m318; // +0x318
    int m320; // +0x320
    unsigned short m324; // +0x324
};

struct Object2
{
    int m0; // +0x0
};

extern unsigned char QueuedReference_vftable_QueuedFile[];
extern uint8_t QueuedReference_vftable_BSResource[];
void QueuedModel_ctor(void*, uint32_t) throw();
void* QueuedReference_ctor(Object* apArg1, Object2* apArg2, int32_t apArg3)
{
    QueuedModel_ctor(apArg1, apArg3);
    apArg1->m0 = QueuedReference_vftable_QueuedFile;
    apArg1->m60 = QueuedReference_vftable_BSResource;
    (&apArg1->m1e0)[0] = 0;
    apArg1->m1e8 = 0;
    (&apArg1->m2f8)[0] = 0;
    (&apArg1->m300)[0] = 0;
    apArg1->m308 = (&apArg2->m0)[0];
    apArg1->m310 = 0;
    apArg1->m318 = 0;
    (&apArg1->m320)[0] = 0x1;
    (&apArg1->m324)[0] = 0;
    return apArg1;
}
}   // namespace ns_QueuedReference_ctor

// @f4 0x1400e0fd0
namespace ns_QueuedReference_dtor {
struct vc0 {
    virtual void s0();
    virtual void s1();
};
struct vc1 {
    virtual void s0();
    virtual void s1();
};
struct vc2 {
    virtual void s0(int);
};
struct vc3 {
    virtual void s0();
    virtual void s1();
};

extern unsigned char TESModelDB_TESQueuedHandles_vftable_QueuedFile[];
extern unsigned char TESModelDB_TESQueuedHandles_vftable_BSResource[];
extern unsigned char QueuedReference_vftable_QueuedFile[];
extern unsigned char QueuedReference_vftable_BSResource[];
void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(__int64, __int64);
void AnimationSystemUtils_QueuedReferenceAnimationTask_ctor_uint(__int64, __int64, __int64, int, int);
unsigned char IAnimationGraphManagerHolder_HasAnimationGraphManager(__int64);
void IAnimationGraphManagerLoadingTask_dtor(__int64);
void BSModelDB_QueuedHandles_dtor(__int64);

void QueuedReference_dtor(__int64 a0)
{
    {
    struct { __int64 q[100]; } lframe;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    unsigned int v1011;
    __int64 v1012;
    int v_lh0;
    __int64 v_lh2;
    __int64 v1026;
    unsigned int v1027;
    __int64 v1028;
    unsigned char v1033;
    __int64 v1042;
    unsigned int v1043;
    __int64 v1044;
    __int64 v1045;
    __int64 v1059;
    __int64 v1060;
    unsigned int v1061;
    unsigned int v1063;
    __int64 v1064;
    __int64 v1078;
    __int64 v1092;
    unsigned int v1093;
    unsigned int v1095;
    __int64 v1096;
    __int64 v1110;
    unsigned int v1111;
    __int64 v1112;
    unsigned int v1113;
    __int64 v1127;
    __int64 v1128;
    __int64 v1142;
    __int64 t13;
    unsigned int t15;
    __int64 t20;
    unsigned int t22;
    __int64 t26;
    int t28;
    __int64 t33;
    int t35;
    v1006 = (__int64)((__int64)QueuedReference_vftable_QueuedFile);
    v1007 = (__int64)((__int64)(a0));
    v1008 = (__int64)((__int64)&v_lh2);
    *(__int64*)((char*)((__int64)(a0))) = (__int64)(v1006);
    v1009 = (__int64)((__int64)QueuedReference_vftable_BSResource);
    v1010 = (unsigned int)((unsigned int)0);
    *(__int64*)((char*)((__int64)(a0)) + 96) = (__int64)(v1009);
    v1011 = (unsigned int)(*(int*)((char*)((__int64)(a0)) + 776));
    v1012 = (__int64)((__int64)&v_lh0);
    v_lh0 = (int)(v1011);
    v_lh2 = (__int64)(v1010);
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2((__int64)(v1012), (__int64)(v1008));
    v1026 = (__int64)(v_lh2);
    v1027 = (unsigned int)((int)(-1));
    if (v1026 != (__int64)0) {
        if ((__int64)*(__int64*)((char*)(v1026) + 240) == v1010) {
            v1028 = (__int64)(v1026 + (__int64)72);
            v1033 = (unsigned char)IAnimationGraphManagerHolder_HasAnimationGraphManager((__int64)(v1028));
            if (v1033 != (unsigned char)0) {
                v1042 = (__int64)(v1007 + (__int64)216);
                v1043 = (unsigned int)((unsigned int)(v1010) + (unsigned int)2);
                v1044 = (__int64)((__int64)&v_lh2);
                v1045 = (__int64)((__int64)&lframe);
                AnimationSystemUtils_QueuedReferenceAnimationTask_ctor_uint((__int64)(v1045), (__int64)(v1044), (__int64)(v1042), (int)((int)(v1043)), (int)((int)3));
                v1059 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 792));
                if (v1059 != (__int64)0) {
                    v1060 = (__int64)(v1059 + (__int64)32);
                    v1061 = (unsigned int)(v1027);
                    t13 = (__int64)((__int64)&*(int*)((char*)(v1060) + 8));
                    v1063 = (int)_InterlockedDecrement((long*)(t13));
                    t15 = (unsigned int)(v1063 & (unsigned int)1023);
                    if (t15 == (unsigned int)0) {
                        v1064 = (__int64)(*(__int64*)((char*)(v1060)));
                        ((vc0*)(v1060))->s1();
                    }
                }
                v1078 = (__int64)((__int64)&lframe);
                IAnimationGraphManagerLoadingTask_dtor((__int64)(v1078));
            }
            v1026 = (__int64)(v_lh2);
        }
        if (v1026 != (__int64)0) {
            v1092 = (__int64)(v1026 + (__int64)32);
            v1093 = (unsigned int)(v1027);
            t20 = (__int64)((__int64)&*(int*)((char*)(v1092) + 8));
            v1095 = (int)_InterlockedDecrement((long*)(t20));
            t22 = (unsigned int)(v1095 & (unsigned int)1023);
            if (t22 == (unsigned int)0) {
                v1096 = (__int64)(*(__int64*)((char*)(v1092)));
                ((vc1*)(v1092))->s1();
            }
        }
    }
    v1110 = (__int64)(*(__int64*)((char*)(v1007) + 792));
    v1111 = (unsigned int)((int)1);
    if (v1110 != (__int64)0) {
        t26 = (__int64)((__int64)&*(int*)((char*)(v1110) + 48));
        t28 = (int)_InterlockedDecrement((long*)(t26));
        if (t28 == (int)0) {
            v1112 = (__int64)(*(__int64*)((char*)(v1110)));
            v1113 = (unsigned int)(v1111);
            ((vc2*)(v1110))->s0((int)((int)(v1113)));
        }
    }
    v1127 = (__int64)(*(__int64*)((char*)(v1007) + 784));
    if (v1127 != (__int64)0) {
        t33 = (__int64)((__int64)&*(int*)((char*)(v1127) + 8));
        t35 = (int)_InterlockedDecrement((long*)(t33));
        if (t35 == (int)0) {
            v1128 = (__int64)(*(__int64*)((char*)(v1127)));
            ((vc3*)(v1127))->s1();
        }
    }
    v1142 = (__int64)(v1007 + (__int64)1040);
    do {
        v1142 = (__int64)(v1142 + (__int64)(-280));
        if ((__int64)*(__int64*)((char*)(v1142)) != v1010) {
            *(__int64*)((char*)(v1142)) = (__int64)(v1010);
        }
        v1111 = (unsigned int)(v1111 - (unsigned int)1);
    } while ((int)(v1111) >= (int)0);
    }
    *(__int64*)((char*)(a0)) = (__int64)TESModelDB_TESQueuedHandles_vftable_QueuedFile;
    *(__int64*)((char*)(a0) + 96) = (__int64)TESModelDB_TESQueuedHandles_vftable_BSResource;
    BSModelDB_QueuedHandles_dtor(a0);
}
}   // namespace ns_QueuedReference_dtor

// @f4 0x1400e1150
namespace ns_QueuedReference_UseDistant3D {
struct FadeNode;

struct ClonedObject
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual FadeNode* AsFadeNode();

    uint64_t GetFlags() const
    {
        return *reinterpret_cast<const uint64_t*>(
            reinterpret_cast<const uint8_t*>(this) + 0x108);
    }
};

struct Node
{
    virtual void Slot0();
    virtual void DeleteThis();

    long refCount;
};

struct HandleObject
{
    virtual void Slot0();
    virtual void DeleteThis();

    volatile long refCount;
};

struct Reference
{
    TESForm* GetBaseObject() const
    {
        return reinterpret_cast<TESForm* const*>(
            reinterpret_cast<const uint8_t*>(this) + 0xe0)[0];
    }

    HandleObject* GetHandleObject()
    {
        return reinterpret_cast<HandleObject*>(
            reinterpret_cast<uint8_t*>(this) + 0x20);
    }
};

struct Handle
{
    uint32_t value;

    Handle(const Handle& other) : value((&other.value)[0]) {}
};

struct ReferencePointer
{
    Reference* pObject;

    ReferencePointer() : pObject(0) {}
};

struct NodePointer
{
    Node* pObject;

    NodePointer() : pObject(0) {}
};

struct QueuedReference
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot15();
    virtual void Slot14();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot21();
    virtual void Slot20();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void SetCloned3D(ClonedObject* object);
    virtual void UseDistant3D();
};

__declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const uint32_t*, ReferencePointer&);
void TESModel_GetDistantModelName_TESForm(char*, TESForm*);
bool BSModelDB_FindModel(const char*, NodePointer&);
ClonedObject* NiObject_Clone(Node*);
void BSFadeNode_SetLODMultType(FadeNode*, int);

void QueuedReference::UseDistant3D()
{
    const Handle& hRef = *reinterpret_cast<const Handle*>(
        reinterpret_cast<const uint8_t*>(this) + 0x308);
    Handle handle(hRef);
    ReferencePointer spref;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&handle.value, spref);

    Reference* ref = spref.pObject;
    if ((&ref)[0] != 0)
    {
        NodePointer spnode;
        {
          char pdistantFile[260];
          TESModel_GetDistantModelName_TESForm(pdistantFile, ref->GetBaseObject());

          if (BSModelDB_FindModel(pdistantFile, spnode) && (&spnode.pObject)[0] != 0)
          {
              ClonedObject* clone = NiObject_Clone((&spnode.pObject)[0]);
              if (static_cast<uint8_t>(clone->GetFlags() >> 14) & 1)
              {
                  FadeNode* fade = clone->AsFadeNode();
                  if (fade != 0)
                      BSFadeNode_SetLODMultType(fade, 6);
              }
              SetCloned3D(clone);
          }
        }

        Node* node = (&spnode.pObject)[0];
        if (node != 0)
        {
            long count = _InterlockedDecrement(&node->refCount);
            if (!count)
                node->DeleteThis();
            ref = spref.pObject;
        }

        HandleObject* object = ref->GetHandleObject();
        long count = _InterlockedDecrement(&object->refCount);
        if ((count & 0x3ff) == 0)
            object->DeleteThis();
    }
}
}   // namespace ns_QueuedReference_UseDistant3D

// @f4 0x1400e14e0
namespace ns_QueuedReference_Process {
struct Object;

struct Object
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
};


void QueuedReference_Process(Object* apArg1)
{
    apArg1->vf27();
}
}   // namespace ns_QueuedReference_Process

// @f4 0x1400e14f0
namespace ns_QueuedReference_FinishAttach {
// Does nothing (an empty override or callback).
void QueuedReference_FinishAttach()
{
}
}   // namespace ns_QueuedReference_FinishAttach

// @f4 0x1400e1f90
namespace ns_QueuedReference_DoOnCanceled {
struct QueuedReference;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct QueuedReference
{
    uint8_t pad0[0x308];
    int m308;
    uint8_t pad30c[0x4];
    Object3* m310;
    Object2* m318;
};

struct Object2
{
    uint8_t pad0[0x34];
    int m34;
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object4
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
    virtual void* vf136(int, unsigned char);
};

struct Object5
{
    uint8_t pad0[0xb8];
    void* mb8;
};

struct Object6
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object7
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

extern void* BSTSingletonSDMBase_pinstanceS_ModelLoader;
void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(void*, void*);
void* ModelLoader_RemoveReferenceFromMap(void*, void*);
void* TESObjectCELL_DecQueuedRefCount(void*);
void* TESObjectCELL_DecCriticalQueuedRefCount(void*);
void* TESObjectCELL_DecQueuedDistantRefCount(void*, void*);
unsigned char TESObjectREFR_GetVisibleDistant(void*);
unsigned char TESObjectREFR_Is3DCritical(void*);
void* TESObjectREFR_Set3DVerySimple(void*, void*);

void QueuedReference_DoOnCanceled(QueuedReference* apThis)
{
    void* tmp;
    int tmp2;
    int tmp3;
    if (apThis->m318 != 0)
    {
        apThis->m318->m34 = 6;
    }
    tmp2 = apThis->m308;
    tmp = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&tmp2, &tmp);
    Object6* value16 = (Object6*)tmp;
    if (tmp != 0)
    {
        Object5* value10 = (Object5*)tmp;
        if (apThis->m310 != 0)
        {
            void* value4 = tmp;
            TESObjectREFR_Set3DVerySimple(tmp, apThis->m310);
            Object4* value8 = (Object4*)value4;
            if (apThis->m310 != 0)
            {
                Object3* value6 = apThis->m310;
                apThis->m310 = 0;
                if (_InterlockedDecrement((long*)&value6->m8) == 0)
                {
                    value6->vf1();
                }
                value8 = (Object4*)tmp;
            }
            value8->vf136(0, 1);
            value10 = (Object5*)value8;
        }
        if (value10->mb8 != 0)
        {
            TESObjectCELL_DecQueuedRefCount(value10->mb8);
            unsigned char result6 = TESObjectREFR_Is3DCritical(value10);
            if (result6 != 0)
            {
                TESObjectCELL_DecCriticalQueuedRefCount(value10->mb8);
            }
            unsigned char result8 = TESObjectREFR_GetVisibleDistant(value10);
            if (result8 != 0)
            {
                TESObjectCELL_DecQueuedDistantRefCount(value10->mb8, value10);
            }
        }
        value16 = (Object6*)value10;
    }
    tmp3 = apThis->m308;
    ModelLoader_RemoveReferenceFromMap(BSTSingletonSDMBase_pinstanceS_ModelLoader, &tmp3);
    if (value16 != 0)
    {
        Object7* sub = (Object7*)&value16->m20;
        int value21 = -1;
        value21 = _InterlockedExchangeAdd((long*)&sub->m8, value21) - 1;
        if ((value21 & 0x3ff) == 0)
        {
            sub->vf1();
        }
    }
}
}   // namespace ns_QueuedReference_DoOnCanceled

// @f4 0x1400e25a0
namespace ns_QueuedReference_DoAttach {
extern "C" void QueuedReference_DoAttach3D(void* self);
// src: PC_PDB_2019 0x1400e25a0
void QueuedReference_DoAttach(void* self) { QueuedReference_DoAttach3D(self); }
}   // namespace ns_QueuedReference_DoAttach

// @f4 0x1400e25b0
namespace ns_QueuedReference_DoOnCollectionFinished {
class NiAVObject;
class ExtraDataList;
class BSHandleRefObject : public NiRefObject {
public:
  void Release() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0x100 - 0x30];
  ExtraDataList *pExtraList;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  void Release() {
    if (ptr)
      ptr->Release();
  }
  operator T *() const { return ptr; }
  T *operator->() const { return ptr; }
  void reset() {
    if (ptr) {
      NiPointer previous;
      previous.ptr = ptr;
      ptr = 0;
      previous.Release();
    }
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned I, unsigned A> class BSUntypedPointerHandle {
public:
  unsigned value;
  BSUntypedPointerHandle() {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other)
      : value(other.value) {}
};
template <class T, class H> class BSPointerHandle : public H {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
class HandleManager;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  // @f4-second-body 0x14000ac90
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->m_uiRefCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.reset();
    return out.ptr != 0;
  }
};

class BGSMaterialSwap;
class BGSModelMaterialSwap;
struct MaterialSwapArray {
  void *allocation;
  unsigned capacity;
  unsigned reserved;
  unsigned size;
};
class TBO_InstanceData {
public:
  struct Methods {
    void *instanceOperations[10];
    MaterialSwapArray *(*GetMaterialSwaps)(TBO_InstanceData *);
  } *methods;
  MaterialSwapArray *GetMaterialSwaps() {
    return methods->GetMaterialSwaps(this);
  }
};
class ExtraDataList {
public:
  bool HasExtra(unsigned char) const;
  TBO_InstanceData *GetInstanceData() const throw();
  BGSMaterialSwap *GetMaterialSwap() const throw();
};
class QueuedFile {
public:
  virtual ~QueuedFile();
  char taskData[7];
  unsigned char priority;
  char schedulerData[0x20];
  long referenceCount;
  unsigned state;
  char fileData[0x88 - 0x38];
  void QueueMe();
};
namespace BSTextureDB {
class QueuedHandles : public QueuedFile {};
class QueuedHandlesWithCallback : public QueuedHandles {
public:
  char textureRequests[0xd0 - sizeof(QueuedHandles)];
  void *callbackData;
  void (*callback)(void *);
};
} // namespace BSTextureDB
template <class T> class BSAutoQueuedResourceCollection {
public:
  T *handles;
  QueuedFile *parent;
  unsigned priority;
  BSAutoQueuedResourceCollection(QueuedFile *task, unsigned p)
      : handles(0), parent(task), priority(p) {}
  virtual ~BSAutoQueuedResourceCollection() throw() {
    if (handles) {
      handles->QueueMe();
      T *collection = handles;
      if (collection) {
        long count = _InterlockedDecrement(&collection->referenceCount);
        if (!count)
          delete collection;
      }
    }
  }
};
typedef BSAutoQueuedResourceCollection<BSTextureDB::QueuedHandlesWithCallback>
    SwapCollection;
extern BSTextureDB::QueuedHandlesWithCallback *const &
BSAutoQueuedResourceCollection_operator_arrow_BSTextureDB(SwapCollection *) throw();
extern BSTextureDB::QueuedHandlesWithCallback &
BSAutoQueuedResourceCollection_operator_mul(SwapCollection *) throw();
class BGSModelMaterialSwap {
public:
  static void SwapMaterials(NiAVObject *, const BGSModelMaterialSwap *,
                            const BGSMaterialSwap *, const TBO_InstanceData *,
                            BSTextureDB::QueuedHandles *) throw();
};
struct ModelResource {
  char resourceKey[12];
  volatile unsigned state;
  char resourceData[16];
  NiAVObject *object;
  bool IsLoaded() const {
    unsigned stage = state & 0x70000000;
    return stage == 0x30000000 || stage == 0x40000000;
  }
};
class QueuedModel : public QueuedFile {
public:
  struct ModelEntry {
    ModelResource *model;
    char requestData[16];
  };
  unsigned capacity;
  union {
    ModelEntry *entries;
    ModelEntry localEntries[2];
  };
  unsigned count;
  char modelSettings[12];
  unsigned uiBaseModelIndex;
  ModelEntry *GetModels() {
    return capacity & 0x80000000 ? localEntries : entries;
  }
};
class QueuedReference : public QueuedModel {
  char ProjectToLoadA[560];
  RefHandle hRef;
  NiAVObject *spCloned3D;
  QueuedFile *spAttachDistant3DTask;
  long WaitCount;
  bool bQueuedAnimations;
  bool bQueuedSwapTextures;
  bool PopulateProjectToLoadArray(const TESObjectREFR &, const NiAVObject *);
  bool NeedsToBeQueued() const;
  void QueueAnimationData(const NiPointer<TESObjectREFR> &, bool);
  static void DoTaskFinishedWork(void *);
  virtual void DoOnCollectionFinished();
};

// src: PC_PDB_2019 0x1400e25b0
void QueuedReference::DoOnCollectionFinished() {
  if (state == 6)
    return;
  NiPointer<TESObjectREFR> spref;
  BSPointerHandleManagerInterface<
      TESObjectREFR, HandleManager>::GetSmartPointer(RefHandle(hRef), spref);
  TESObjectREFR *held = spref;
  if (held) {
    if (uiBaseModelIndex != ~0u) {
      ModelEntry &entry = GetModels()[uiBaseModelIndex];
      if (entry.model) {
        if (entry.model->IsLoaded()) {
          NiAVObject *model = entry.model->object;
          held = spref;
          if (PopulateProjectToLoadArray(*held, model) && NeedsToBeQueued())
            QueueAnimationData(spref, true);
          if (!bQueuedSwapTextures) {
            TBO_InstanceData *instance;
            if (held->pExtraList->HasExtra(0xb9) ||
                ((instance = held->pExtraList->GetInstanceData()) &&
                 instance->GetMaterialSwaps() &&
                 instance->GetMaterialSwaps()->size)) {
              SwapCollection queuedswap(this, priority);
              BSTextureDB::QueuedHandlesWithCallback *task =
                  BSAutoQueuedResourceCollection_operator_arrow_BSTextureDB(&queuedswap);
              task->callbackData = this;
              task->callback = DoTaskFinishedWork;
              const TBO_InstanceData *data =
                  held->pExtraList->GetInstanceData();
              ExtraDataList *extras = held->pExtraList;
              NiAVObject *object = entry.model->object;
              BGSModelMaterialSwap::SwapMaterials(
                  object, 0, extras->GetMaterialSwap(), data,
                  &BSAutoQueuedResourceCollection_operator_mul(&queuedswap));
              bQueuedSwapTextures = true;
              _InterlockedIncrement(&WaitCount);
            } else
              goto finished;
          } else
            goto finished;
        }
        held = spref;
      }
    }
  finished:
    DoTaskFinishedWork(this);
    held->Release();
  }
}
}   // namespace ns_QueuedReference_DoOnCollectionFinished

// @f4 0x1400e29e0
namespace ns_QueuedReference_NeedsToBeQueued {
// src: reasoned name
bool HasNonemptyStringWhenEnabled(const void* object)
{
    const uint8_t* bytes = static_cast<const uint8_t*>(object);
    if (bytes[0x324] == 0) {
        uint16_t storedLength = *reinterpret_cast<const uint16_t*>(bytes + 0x1e8);
        uint32_t length;
        if (storedLength == 0xffff) {
            const char* text = *reinterpret_cast<const char* const*>(bytes + 0x1e0);
            length = static_cast<uint32_t>(strlen(text));
        } else {
            length = storedLength;
        }
        if (length != 0)
            return true;
    }
    return false;
}
}   // namespace ns_QueuedReference_NeedsToBeQueued

// @f4 0x1400e3270
namespace ns_QueuedAnimationObject_ctor {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x58];
	void** pVtable60;
	char pad68[0x70];
	unsigned __int64 ud8;
};

extern void* QueuedAnimationObject_vftable_QueuedFile[];
extern void* QueuedAnimationObject_vftable_BSResource[];
void QueuedModel_ctor(Object*, unsigned int);

Object* QueuedAnimationObject_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	QueuedModel_ctor(apThis, (unsigned int)auiArg2);
	apThis->ud8 = auiArg1;
	apThis->pVtable = QueuedAnimationObject_vftable_QueuedFile;
	apThis->pVtable60 = QueuedAnimationObject_vftable_BSResource;
	return apThis;
}
}   // namespace ns_QueuedAnimationObject_ctor

// @f4 0x1400e32c0
namespace ns_QueuedAnimationObject_GetDescription {
class QueuedAnimationResource {
public:
    virtual void UnusedSlot0();
    virtual void UnusedSlot1();
    virtual void UnusedSlot2();
    virtual void UnusedSlot3();
    virtual void UnusedSlot4();
    virtual void UnusedSlot5();
    virtual void UnusedSlot6();
    virtual const char* Name() const;
};

struct QueuedAnimationObject {
    char reserved[0xD8];
    QueuedAnimationResource* resource;
};

extern const char str_Queued_animation_object_s[];
int BSsprintf_char_uint64(char* buffer, size_t capacity, const char* format, ...);

bool QueuedAnimationObject_GetDescription(QueuedAnimationObject* animation, char* buffer, unsigned int capacity) {
    const char* name = animation->resource->Name();
    BSsprintf_char_uint64(buffer, capacity, str_Queued_animation_object_s, name);
    return true;
}
}   // namespace ns_QueuedAnimationObject_GetDescription

// @f4 0x1400e3310
namespace ns_QueuedAnimationObject_QueueModels {
extern __declspec(thread) uint32_t ModelLoader_uiTextureLoadLevel;

struct Query
{
    char pad[0x30];
    void* handler;
};

struct Source
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual Query* GetQuery();    // 0x48
};

struct Params
{
    uint32_t zeroLo;
    uint32_t zeroHi;
    uint8_t f0 : 1;
    uint8_t f1 : 1;
    uint8_t f2 : 1;
    uint8_t f3 : 1;
    uint8_t f4 : 1;
    uint8_t f5 : 1;
};

struct Queued
{
    char pad[0xc0];
    uint32_t count;
    char padc4[0xc];
    uint32_t last;
    char padd4[4];
    Source* source;

    void QueuedAnimationObject_QueueModels();
};

void TESModel_QueueChildData(Source* source, Queued* self, uint32_t tls);
void TESModelDB_TESQueuedHandles_AddRequest(Queued* self, Source* source, Params* params);

void Queued::QueuedAnimationObject_QueueModels()
{
    TESModel_QueueChildData(source, this, ModelLoader_uiTextureLoadLevel);
    Params params;
    params.zeroLo = params.zeroHi = 0;
    params.f0 = 1;
    params.f1 = 0;
    params.f2 = 1;
    params.f3 = 1;
    params.f4 = 0;
    params.f5 = 1;
    Query* query = source->GetQuery();
    if (query && query->handler)
        params.f5 = 0;
    uint32_t saved = count;
    TESModelDB_TESQueuedHandles_AddRequest(this, source, &params);
    if (saved < count)
        last = saved;
}
}   // namespace ns_QueuedAnimationObject_QueueModels

// @f4 0x1400e33c0
namespace ns_QueuedAnimationObject_DoOnCollectionFinished {
extern void* pIOManager_2;
extern void IOManager_AddPostProcessTask(void* manager, void* task);
// src: RTTI for QueuedAnimationObject, reasoned dispatch of a task without a dependency.
void DispatchUnlinkedAnimationTask(void* task)
{
    const uint8_t* data = static_cast<const uint8_t*>(task);
    if (!*reinterpret_cast<void* const*>(data + 0x48) &&
        *reinterpret_cast<const uint32_t*>(data + 0x34) != 6) {
        IOManager_AddPostProcessTask(pIOManager_2, task);
    }
}
}   // namespace ns_QueuedAnimationObject_DoOnCollectionFinished

// @f4 0x1400e33f0
namespace ns_QueuedAnimationObject_DoAttach {
extern void* TaskQueueInterface_pInstance;
void TaskQueueInterface_QueueAttachAnimationObject(void*, void*);

void QueuedAnimationObject_DoAttach(void* apArg1)
{
    TaskQueueInterface_QueueAttachAnimationObject(TaskQueueInterface_pInstance, apArg1);
}
}   // namespace ns_QueuedAnimationObject_DoAttach

// @f4 0x1400e3410
namespace ns_BackgroundProcessThread_ctor {
// src: PC_PDB_2019 0x1400e3410
// BackgroundProcessThread::BackgroundProcessThread

extern "C" __declspec(dllimport) void* __stdcall CreateEventA(void* lpEventAttributes,
                                                              int bManualReset,
                                                              int bInitialState,
                                                              const char* lpName);
extern __declspec(thread) volatile int etMemContextS;

class BSTaskThread
{
public:
    BSTaskThread();
    virtual void MovementAgentNullTracker_ctor();
};

namespace IOManager
{
    class ProcessQueue
    {
    public:
        ProcessQueue();

        unsigned char m_pad[0x1280];
    };
}

class BackgroundProcessThread : public BSTaskThread
{
public:
    BackgroundProcessThread();
    virtual void BSTArray_IMovementHandlerAgent_BSTArrayHeapAllocator_ctor();

    unsigned char m_pad08[0xF8];      // +0x0008
    IOManager::ProcessQueue m_kQueue; // +0x0100
    void* m_hEvent;                   // +0x1380
    unsigned int m_uiState;           // +0x1388
};

BackgroundProcessThread::BackgroundProcessThread()
    : BSTaskThread()
    , m_kQueue()
{
    m_hEvent = CreateEventA(0, 0, 1, 0);
    m_uiState = 0;

    etMemContextS = etMemContextS;
}
}   // namespace ns_BackgroundProcessThread_ctor

// @f4 0x1400e3490
namespace ns_BackgroundProcessThread_dtor {
extern void* BackgroundProcessThread_vftable;
extern "C" __declspec(thread) volatile int etMemContextS;
extern "C" void (*imp_CloseHandle)(void*);

extern "C" void BSTaskThread_SignalTask();
extern "C" void BSTaskThread_dtor(void* p);
extern "C" void BSThread_Close(void* p);
extern "C" void IOManager_ProcessQueue_dtor(void* queue);

class BackgroundProcessThread
{
public:
    virtual ~BackgroundProcessThread();

private:
    uint8_t pad08[0x88];
    bool field90;
    uint8_t pad91[0x36f];
    void* field400;
    uint8_t pad408[0xf78];
    void* field1380;
};

// src: PC_PDB_2019 0x1400e3490
BackgroundProcessThread::~BackgroundProcessThread()
{
    *(void**)this = &BackgroundProcessThread_vftable;
    field90 = true;
    BSTaskThread_SignalTask();
    BSThread_Close(this);
    etMemContextS = etMemContextS;
    imp_CloseHandle(field1380);
    IOManager_ProcessQueue_dtor((uint8_t*)this + 0x100);
    BSTaskThread_dtor(this);
}
}   // namespace ns_BackgroundProcessThread_dtor

// @f4 0x1400e3710
namespace ns_BackgroundProcessThread_Pause {
struct Widget
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    int unk40;
};

extern int (*imp_GetCurrentThreadId)();
extern void (*imp_WaitForSingleObjectEx)(void* target, int index, int value);

void BSTaskThread_SignalTask(void* self);

void BackgroundProcessThread_Pause(Widget* self)
{
    int saved = self->unk40;
    if (saved != imp_GetCurrentThreadId())
    {
        BSTaskThread_SignalTask(self);
        imp_WaitForSingleObjectEx(*(void**)((char*)self + 0x1380), -1, 0);
    }
}
}   // namespace ns_BackgroundProcessThread_Pause

// @f4 0x1400e3760
namespace ns_BackgroundProcessThread_Resume {
extern "C" {
__declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
__declspec(dllimport) int __stdcall SetEvent(void* eventHandle);
void BSTaskThread_SignalTask(void* object);
}

// src: reasoned name from the owning thread check and event signal.
void SignalEventFromOtherThread(void* object)
{
    const unsigned char* bytes = static_cast<const unsigned char*>(object);
    const uint32_t owningThread = *reinterpret_cast<const uint32_t*>(bytes + 0x40);
    if (owningThread != GetCurrentThreadId()) {
        BSTaskThread_SignalTask(object);
        SetEvent(*reinterpret_cast<void* const*>(bytes + 0x1380));
    }
}
}   // namespace ns_BackgroundProcessThread_Resume

// @f4 0x1400e37a0
namespace ns_BackgroundProcessThread_AddTask {
// BackgroundProcessThread_AddTask: runs IOManager_ProcessQueue_Push on its part at +0x100, then BSTaskThread_SignalTask on itself.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00

    void IOManager_ProcessQueue_Push();
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    Inner part;  // 100

    void BSTaskThread_SignalTask();
    void BackgroundProcessThread_AddTask();
};

void Object::BackgroundProcessThread_AddTask()
{
    part.IOManager_ProcessQueue_Push();
    BSTaskThread_SignalTask();
}
}   // namespace ns_BackgroundProcessThread_AddTask

// @f4 0x1400e3810
namespace ns_BackgroundProcessThread_TestPause {
// src: reasoned — polls the object's wait handle without blocking.
bool TryWaitForObjectHandle(const void* object)
{
    HANDLE handle = *reinterpret_cast<HANDLE const*>(static_cast<const uint8_t*>(object) + 0x1380);
    return WaitForSingleObject(handle, 0) == WAIT_OBJECT_0;
}
}   // namespace ns_BackgroundProcessThread_TestPause

// @f4 0x1400e3a00
namespace ns_ModelLoader_dtor {
class ModelLoader;
class NiBinaryStream;
namespace BSModelDB { void OutputCache(NiBinaryStream *, unsigned int); }
void ModelLoader_dtor(uint8_t *self);
class ModelLoader {
public:
    void Shutdown();
};

extern uint64_t BSTSingletonSDMBase_pinstanceS_ModelLoader;
extern int uiLoaderShutdown;
extern __declspec(thread) uint32_t etMemContextS;

void BSTScatterTableBase_dtor_QueuedReference(uint8_t *);

void IOManager_ProcessQueue_dtor(uint8_t *);

void ModelLoader_dtor(uint8_t *self)
{
    struct { uint32_t v; } w_v1;
    uint64_t *v2;

    w_v1.v = etMemContextS;
    etMemContextS = 0x56;
    BSModelDB::OutputCache((NiBinaryStream *)((uint8_t *)0x0), 2);
    if (uiLoaderShutdown == 0) {
        ((ModelLoader *)(self))->Shutdown();
    }
    v2 = *(uint64_t **)(self + 0x1300);
    if (v2 != (uint64_t *)0x0) {
        (*(void (**)(uint64_t *, uint64_t))*v2)(v2,1);
    }
    etMemContextS = w_v1.v;
    IOManager_ProcessQueue_dtor((uint8_t *)(self + 0x80));
    BSTScatterTableBase_dtor_QueuedReference ((uint8_t *)(self + 0x40));
    BSTScatterTableBase_dtor_QueuedReference ((uint8_t *)(self + 0x10));
    BSTSingletonSDMBase_pinstanceS_ModelLoader = 0;
    return;
}
}   // namespace ns_ModelLoader_dtor

// @f4 0x1400e3ab0
namespace ns_ModelLoader_BoundObjectInfo_ctor {
// The object reached through the extra field.
struct Sub
{
    unsigned char pad10[0x10];
    uint32_t flags;           // 0x10
    unsigned char pad14[6];
    uint8_t type;             // 0x1a
};

// The second input.
struct B
{
    unsigned char padE0[0xe0];
    Sub* extra;               // 0xe0
};

// The first input.
struct A;

// The result.
struct Result
{
    void* field0;             // 0x00
    int32_t field8;           // 0x08
};

static __forceinline bool TestFlag(Sub* sub)
{
    uint8_t bit = (uint8_t)(sub->flags >> 6);
    return (bit & 1) != 0;
}

extern "C" void* GetModelForBoundObject(A* a, B* b, uint8_t c);
extern "C" bool TESObjectREFR_GetVisibleDistant(B* b);
extern "C" bool TESObjectREFR_IsMarker(B* b);
extern "C" int32_t TES_GetLODMult(A* a);

// Classifies the inputs and stores the result.
extern "C" Result* ModelLoader_BoundObjectInfo_ctor(Result* out, A* a, B* b, uint8_t c)
{
    out->field0 = GetModelForBoundObject(a, b, c);

    if (b != 0 &&
        (TESObjectREFR_GetVisibleDistant(b) || TESObjectREFR_IsMarker(b) ||
         (b->extra != 0 && b->extra->type == 0x1b && TestFlag(b->extra))))
    {
        out->field8 = 6;
    }
    else
    {
        out->field8 = TES_GetLODMult(a);
    }

    return out;
}
}   // namespace ns_ModelLoader_BoundObjectInfo_ctor

// @f4 0x1400e3b60
namespace ns_ModelLoader_OutputModelMapContents {
void BSModelDB_OutputCache(void*, int, int);

void ModelLoader_OutputModelMapContents(void* apArg1, void* apArg2, int apArg3)
{
    BSModelDB_OutputCache(apArg2, apArg3, apArg3);
}
}   // namespace ns_ModelLoader_OutputModelMapContents

// @f4 0x1400e41f0
namespace ns_ModelLoader_CancelReference {
extern "C" {
void* TESObjectREFR_GetHandle(void* source, uint64_t* result);
void ModelLoader_CancelReferenceHelper(void* self, void* source, void* item, uint32_t flags);
}

// src: reasoned name
void ProcessFirstItem(void* self, void* source)
{
    if (source) {
        if (*reinterpret_cast<const uint32_t*>(
                static_cast<const uint8_t*>(source) + 0x28) > 0u) {
            uint64_t result;
            void* item = TESObjectREFR_GetHandle(source, &result);
            ModelLoader_CancelReferenceHelper(self, source, item, 0);
        }
    }
}
}   // namespace ns_ModelLoader_CancelReference

// @f4 0x1400e4680
namespace ns_ModelLoader_IsReferenceQueued {
struct Record
{
    unsigned __int64 field00, field08, field10, field18, field20, field28, field30, field38, field40, field48, field50, field58, field60, field68, field70, field78, field80, field88, field90, field98, fielda0, fielda8, fieldb0, fieldb8, fieldc0, fieldc8, fieldd0, fieldd8, fielde0, fielde8, fieldf0, fieldf8, field100;
    unsigned short field108;
    unsigned char state;
};

// src: reasoned - tests whether the record's state byte equals one.
bool IsStateByteOne(const void*, const Record* record)
{
    return record->state == 1;
}
}   // namespace ns_ModelLoader_IsReferenceQueued

// @f4 0x1400e46a0
namespace ns_ModelLoader_UpdateQueuedReferencePriorities {
// addr: 0x1400e46a0
// src: public symbols PC_PDB_2019 0x1400e46a0 ModelLoader::UpdateQueuedReferencePriorities

class TESObjectCELL;

class BSReadWriteLock
{
public:
    unsigned int m_owningThread;   // 0x00
    unsigned int m_count;          // 0x04
};

extern "C" void BSReadWriteLock_LockForRead(BSReadWriteLock* a1);
extern "C" void BSReadWriteLock_UnlockRead(BSReadWriteLock* a1);

class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock& arLock) : m_lock(&arLock) { BSReadWriteLock_LockForRead(m_lock); }
    ~BSAutoReadLock() { if (m_lock) BSReadWriteLock_UnlockRead(m_lock); }
    BSReadWriteLock* m_lock;
};

struct PriorityUpdater
{
    PriorityUpdater(TESObjectCELL* apCell) : apCriticalCell(apCell) {}
    TESObjectCELL* apCriticalCell;   // 0x00
};

struct ScatterTable
{
    char m_data[0x28];
};

extern "C" void BSTScatterTableBase_ForEachImpl_QueuedReference(ScatterTable* a1, PriorityUpdater* a2);

struct ReferenceMap
{
    char pad000[8];
    ScatterTable m_table;   // 0x08
    void ForEach(PriorityUpdater& arFunctor) { BSTScatterTableBase_ForEachImpl_QueuedReference(&m_table, &arFunctor); }
};

class LocalModelLoader
{
public:
    char pad000[8];
    ReferenceMap QueuedReferences;    // 0x08
    char pad038[0x30];
    BSReadWriteLock LockReferences;   // 0x68

    void ModelLoader_UpdateQueuedReferencePriorities(TESObjectCELL* apCriticalCell);
};

void LocalModelLoader::ModelLoader_UpdateQueuedReferencePriorities(TESObjectCELL* apCriticalCell)
{
    BSAutoReadLock locker(LockReferences);
    PriorityUpdater updater(apCriticalCell);
    QueuedReferences.ForEach(updater);
}
}   // namespace ns_ModelLoader_UpdateQueuedReferencePriorities

// @f4 0x1400e4700
namespace ns_ModelLoader_PauseBackgroundProcessing {
extern "C" {
__declspec(dllimport) unsigned long GetCurrentThreadId();
__declspec(dllimport) unsigned long WaitForSingleObjectEx(
    void* handle, unsigned long milliseconds, int alertable);
void BSTaskThread_SignalTask(void* worker);
}

// src: reasoned name
void SignalAndWaitForWorker(void* self)
{
    unsigned char* worker =
        *reinterpret_cast<unsigned char**>(static_cast<unsigned char*>(self) + 0x1300);
    const uint32_t workerThreadId = *reinterpret_cast<uint32_t*>(worker + 0x40);

    if (workerThreadId != GetCurrentThreadId()) {
        BSTaskThread_SignalTask(worker);
        WaitForSingleObjectEx(*reinterpret_cast<void**>(worker + 0x1380), 0xFFFFFFFFUL, 0);
    }
}
}   // namespace ns_ModelLoader_PauseBackgroundProcessing

// @f4 0x1400e4750
namespace ns_ModelLoader_ResumeBackgroundProcessing {
uint64_t BSTaskThread_SignalTask(uint64_t);

uint32_t ModelLoader_ResumeBackgroundProcessing(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x1300);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x40);
    const uint32_t callResult1 = static_cast<uint32_t>(GetCurrentThreadId());
    if (value2 == callResult1) {
        return callResult1;
    }
    BSTaskThread_SignalTask(value1);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value1 + 0x1380);
    const uint32_t callResult3 = static_cast<uint32_t>(SetEvent(reinterpret_cast<void*>(value5)));
    return callResult3;
}
}   // namespace ns_ModelLoader_ResumeBackgroundProcessing

// @f4 0x1400e47b0
namespace ns_ModelLoader_UpdateAttachDistant3DQueue {
struct ModelLoader;
struct Object2;

struct ModelLoader
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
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
};

void IOManager_ProcessQueue_Pop(void*, void*);

bool ModelLoader_UpdateAttachDistant3DQueue(ModelLoader* apThis)
{
    void* dummy;
    void** taskSlot = &dummy + 1;
    *taskSlot = 0;
    IOManager_ProcessQueue_Pop(&apThis->m80, taskSlot);
    if (*taskSlot != 0)
    {
        void* value2 = *taskSlot;
        Object2* cur = (Object2*)value2;
        do
        {
            cur->vf6();
            IOManager_ProcessQueue_Pop(&apThis->m80, taskSlot);
            cur = (Object2*)*taskSlot;
        } while (cur != 0);
    }
    return true;
}
}   // namespace ns_ModelLoader_UpdateAttachDistant3DQueue

// @f4 0x1400e4b20
namespace ns_ModelLoader_SetTextureLoadLevel {
extern __declspec(thread) uint32_t ModelLoader_uiTextureLoadLevel;
// src: reasoned — replaces a thread-local state value and returns its previous
// value.
uint32_t ExchangeThreadStateValue(void *context, uint32_t value) {
  (void)context;
  uint32_t previous = ModelLoader_uiTextureLoadLevel;
  ModelLoader_uiTextureLoadLevel = value;
  return previous;
}
}   // namespace ns_ModelLoader_SetTextureLoadLevel

// @f4 0x1400e4b50
namespace ns_ModelLoader_DisplayBackgroundLoadDebugText {
// Does nothing (an empty override or callback).
void ModelLoader_DisplayBackgroundLoadDebugText()
{
}
}   // namespace ns_ModelLoader_DisplayBackgroundLoadDebugText

// @f4 0x1400e4b60
namespace ns_ModelLoader_DisplayDebugLoadingText {
// Spin lock: owning thread id, then the recursion count.
struct SpinLock
{
    void BSReadWriteLock_LockForRead();  // lock
    void BSReadWriteLock_UnlockRead();  // unlock

    uint32_t      owningThread;  // 00
    volatile long lockCount;     // 04
};

// Holds a SpinLock for the lifetime of the scope.
struct SpinLockGuard
{
    explicit SpinLockGuard(SpinLock* held) : lock(held) { lock->BSReadWriteLock_LockForRead(); }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->BSReadWriteLock_UnlockRead();
        }
    }

    SpinLock* lock;
};

// Task counters read for the loading progress line.
struct TaskCounters
{
    uint8_t  unk0000[0x135c];
    volatile uint32_t unk135c;  // 135C: tasks in post processing
    uint8_t  unk1360[0x28];
    volatile uint32_t unk1388;  // 1388
    uint8_t  unk138c[0xa4];
    volatile uint32_t unk1430;  // 1430: tasks queued
};

// The main window (only its handle is used here).
struct MainWindow
{
    void* unk00[6];
    void* handle;  // 30
};

struct ReferenceLoader
{
    void ModelLoader_DisplayDebugLoadingText();

    uint8_t       unk00[0x14];
    uint32_t      unk14;    // 14: references queued
    uint32_t      unk18;    // 18: references finished
    uint8_t       unk1c[0x4c];
    SpinLock      lock;     // 68
    uint8_t       unk70[0x1290];
    TaskCounters* unk1300;  // 1300: background processing counters
};

extern bool            BSGraphics_gRenderer_Data_bAppFullScreen;  // set while the progress title must be left alone
extern TaskCounters*   pIOManager_2;
extern bool            bjustDisplayedDebugText;  // the window title currently shows loading progress
extern MainWindow*     appMain;
extern const char*     pAppClassName;  // the application's normal window title ("Fallout4")
__declspec(dllimport) int imp_SetWindowTextA(void* window, const char* text);  // sets a window's title text

int BSsprintf_char_uint64(char* buffer, size_t bufferSize, const char* format, ...);  // formats into buffer

// Shows how much loading work is outstanding in the main window's title, and restores the normal
// title once everything is done.
void ReferenceLoader::ModelLoader_DisplayDebugLoadingText()
{
    if (BSGraphics_gRenderer_Data_bAppFullScreen) {
        return;
    }

    uint32_t references;
    {
        SpinLockGuard guard(&lock);
        references = unk14 - unk18;
    }

    TaskCounters* counters = unk1300;
    uint32_t background = counters->unk1388 + counters->unk135c;
    uint32_t tasks = pIOManager_2->unk1430;
    uint32_t postProcessing = pIOManager_2->unk135c;
    if (tasks == 0 && background == 0 && references == 0 && postProcessing == 0) {
        if (bjustDisplayedDebugText) {
            bjustDisplayedDebugText = false;
            imp_SetWindowTextA(appMain->handle, pAppClassName);
        }
    } else {
        char title[260];
        BSsprintf_char_uint64(title, sizeof(title),
                      "Loading %u references( %u background processing ) and %u tasks( %u post processing )",
                      references, background, tasks, postProcessing);
        bjustDisplayedDebugText = true;
    }
}
}   // namespace ns_ModelLoader_DisplayDebugLoadingText

// @f4 0x1400e4c70
namespace ns_ModelLoader_Shutdown {
// Win32 imports.  src: reasoned name
extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* handle);

// The per-thread save worker.  src: reasoned name
struct SaveWorker {
    char pad00[0x40];
    uint32_t threadId;         // +0x40
    char pad44[0x90 - 0x44];
    uint8_t active;            // +0x90
    char pad91[0x1380 - 0x91];
    void* wakeEvent;           // +0x1380
};

// The engine-wide save state.  src: reasoned name
struct SaveState {
    char pad00[0x13e8];
    uint64_t field13e8;        // +0x13e8
    uint64_t field13f0;        // +0x13f0
    uint64_t field13f8;        // +0x13f8
    uint64_t field1400;        // +0x1400
    uint64_t field1408;        // +0x1408
    uint64_t field1410;        // +0x1410
    uint64_t field1418;        // +0x1418
};

// The save context that owns the worker.  src: reasoned name
struct SaveContext {
    char pad00[0x1300];
    SaveWorker* worker;        // +0x1300
};

// src: reasoned name
extern "C" SaveState* pIOManager_2;
extern "C" uint32_t uiLoaderShutdown;

extern "C" void ModelLoader_CancelAllFiles(SaveContext* self);
extern "C" void BSThread_Close(SaveWorker* worker);
extern "C" void BSTaskThread_SignalTask(SaveWorker* worker);
extern "C" void IOManager_UnregisterAllResourceDB(SaveState* state);

// Wakes the save worker and clears the pending save state.
void ModelLoader_Shutdown(SaveContext* self)
{
    ModelLoader_CancelAllFiles(self);

    self->worker->active = 1;
    SaveWorker* worker = self->worker;
    uint32_t threadId = worker->threadId;
    if (threadId != GetCurrentThreadId()) {
        BSTaskThread_SignalTask(worker);
        SetEvent(worker->wakeEvent);
    }

    BSThread_Close(self->worker);

    if (pIOManager_2 != NULL) {
        IOManager_UnregisterAllResourceDB(pIOManager_2);
        pIOManager_2->field13f0 = 0;
        pIOManager_2->field13f8 = 0;
        pIOManager_2->field1400 = 0;
        pIOManager_2->field1408 = 0;
        pIOManager_2->field13e8 = 0;
        pIOManager_2->field1410 = 0;
        pIOManager_2->field1418 = 0;
    }

    uiLoaderShutdown = 1;
}
}   // namespace ns_ModelLoader_Shutdown

// @f4 0x1400e4d60
namespace ns_ModelLoader_RemoveReferenceFromMap {
struct ModelLoader;
struct Object2;

struct ModelLoader
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x1f];
    void* m30; // +0x30
    uint8_t pad38[0x30];
    unsigned char m68; // +0x68
};

struct Object2
{
    int m0; // +0x0
};

extern __declspec(thread) unsigned char ModelLoader_bRemoveReferencesFromMap;
void BSTScatterTableKernel_ConditionalRemoveAt_ModelLoader_2(void*, void*, int, void*, void*);
void BSCRC32_GenerateCRC_2(void*, int, int);
void BSReadWriteLock_LockForWrite(void*);
void BSReadWriteLock_UnlockWrite(void*);

void ModelLoader_RemoveReferenceFromMap(ModelLoader* apThis, Object2* ahRef)
{
    int tmp;
    char tmp2;
    if (ModelLoader_bRemoveReferencesFromMap != 0)
    {
        BSReadWriteLock_LockForWrite(&apThis->m68);
        BSCRC32_GenerateCRC_2(&tmp, ahRef->m0, 0);
        BSTScatterTableKernel_ConditionalRemoveAt_ModelLoader_2(&apThis->m10, apThis->m30, tmp, ahRef, &tmp2);
        if (&apThis->m68 != 0)
        {
            BSReadWriteLock_UnlockWrite(&apThis->m68);
        }
    }
}
}   // namespace ns_ModelLoader_RemoveReferenceFromMap

// @f4 0x1400e4e00
namespace ns_ModelLoader_IsProcessing {
struct BSReadWriteLock;
void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);   // BSReadWriteLock::LockRead
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);   // BSReadWriteLock::UnlockRead

// src: modding community (BSReadWriteLock: owning thread id, then the lock count)
struct BSReadWriteLock {
    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

// src: reasoned name. Holds a read lock for its scope.
struct BSAutoReadLock {
    BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~BSAutoReadLock() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    BSReadWriteLock* lock;
};

// The two queue counters this check reads; the queue type is not identified.
struct WorkQueueCounters {
    int32_t GetQueuedTotal() const { return queuedCount + pendingCount; }

    char unknown[0x135c];
    volatile int32_t pendingCount;    // 135c
    char unknown2[0x1388 - 0x1360];
    volatile int32_t queuedCount;     // 1388
    char unknown3[0x1430 - 0x138c];
    volatile int32_t activeCount;      // 1430
};

extern WorkQueueCounters* pIOManager_2;

struct WorkOwner {
    bool HasPendingWork();

    char unknown[0x14];
    uint32_t added;                    // 14
    uint32_t finished;                 // 18
    char unknown2[0x68 - 0x1c];
    BSReadWriteLock lock;              // 68
    char unknown3[0x1300 - 0x70];
    WorkQueueCounters* queue;          // 1300
};

// src: reasoned name. True while the owner, its queue or the global queue still has work outstanding.
bool WorkOwner::HasPendingWork()
{
    uint32_t outstanding;
    {
        BSAutoReadLock guard(&lock);
        outstanding = added - finished;
    }
    if (outstanding != 0 || queue->GetQueuedTotal() != 0 || pIOManager_2->activeCount != 0 || pIOManager_2->pendingCount != 0)
        return true;
    return false;
}
}   // namespace ns_ModelLoader_IsProcessing

// @f4 0x1400e4ea0
namespace ns_ModelLoader_GetQueuedReferenceCount {
struct ReadWriteLock;
void BSReadWriteLock_LockForRead(ReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);

struct ReadWriteLock
{
    uint32_t owner;
    uint32_t state;
};

struct ReadLockScope
{
    ReadWriteLock* lock;

    void Enter(ReadWriteLock* target)
    {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }

    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

struct SlotTable
{
    void* vtable;
    void* slots;
    uint32_t capacity;
    uint32_t slotCount;
    uint32_t freeCount;
    uint32_t firstFree;
    unsigned char tableState[0x48];
    ReadWriteLock lock;

    uint32_t ModelLoader_GetQueuedReferenceCount();
};

uint32_t SlotTable::ModelLoader_GetQueuedReferenceCount()
{
    ReadLockScope scope;
    scope.Enter(&lock);
    uint32_t usedCount = slotCount - freeCount;
    scope.Leave();
    return usedCount;
}
}   // namespace ns_ModelLoader_GetQueuedReferenceCount

// @f4 0x1400e4ef0
namespace ns_ModelLoader_GetDelayedQueuedReferenceCount {
struct BSReadWriteLock
{
    void BSReadWriteLock_LockForRead() throw();     // LockForWrite
    void BSReadWriteLock_UnlockRead() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }

    BSReadWriteLock* lock;
};

struct Owner
{
    char pad00[0x44];
    int32_t total;                      // 0x44
    int32_t used;                       // 0x48
    char pad4c[0x68 - 0x4c];
    BSReadWriteLock lock;     // 0x68

    int ModelLoader_GetDelayedQueuedReferenceCount();
};

int Owner::ModelLoader_GetDelayedQueuedReferenceCount()
{
    BSAutoWriteLock guard(&lock);
    return total - used;
}
}   // namespace ns_ModelLoader_GetDelayedQueuedReferenceCount

// @f4 0x1400e4f60
namespace ns_ModelLoader_BuildNIFFileList {
int FileFinder_BuildFileList(const char* path, const char* name, int flag, int zero);

int ModelLoader_BuildNIFFileList(void* unused, const char* name)
{
    char path[260];
    strcpy_s(path, "Data\\Meshes\\");
    strcat_s(path, name);
    char* slash = strrchr(path, '\\');
    if (!slash)
        return 0;
    strcpy_s(slash, path + sizeof(path) - slash, "\\*.NIF");
    return FileFinder_BuildFileList(path, name, 1, 0);
}
}   // namespace ns_ModelLoader_BuildNIFFileList

// @f4 0x1400e51a0
namespace ns_ModelLoader_IsFileQueuedForCell {
class TESObjectCELL {
public:
    int GetCriticalQueuedRefCount() const;
};

// Noncritical queued reference count.
extern "C" int TESObjectCELL_GetQueuedRefCount(const TESObjectCELL* cell);

class ModelLoader {
public:
    bool IsFileQueuedForCell(TESObjectCELL* cell, bool criticalOnly);
};

// src: PC_PDB_2019 0x1400e51a0
bool ModelLoader::IsFileQueuedForCell(TESObjectCELL* cell, bool criticalOnly) {
    return cell && (criticalOnly ? cell->GetCriticalQueuedRefCount() > 0 : TESObjectCELL_GetQueuedRefCount(cell) > 0);
}
}   // namespace ns_ModelLoader_IsFileQueuedForCell

// @f4 0x1400e5630
namespace ns_ModelLoader_LoadAddonNodes {
uint64_t BSXFlags_Find(uint64_t);
uint64_t ModelLoader_LoadAddons(uint64_t, uint64_t);

void ModelLoader_LoadAddonNodes(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (!(arg3 == 0)) {
        if (!(arg2 == 0)) {
            const uint32_t value261 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
            if (!((static_cast<uint8_t>((value261 >> 7)) & 1) != 0)) {
                const uint64_t callResult391 = BSXFlags_Find(arg3);
                if (!(callResult391 == 0)) {
                    const uint32_t value491 = *reinterpret_cast<const uint32_t*>(callResult391 + 0x18);
                    if (!((static_cast<uint8_t>((value491 >> 4)) & 1) == 0)) {
                        ModelLoader_LoadAddons(arg1, arg3);
                    }
                }
            }
        }
    }
}
}   // namespace ns_ModelLoader_LoadAddonNodes

// @f4 0x1400e57f0
namespace ns_ModelLoader_SetThreadAffinityEnabled {
// Does nothing (an empty override or callback).
void ModelLoader_SetThreadAffinityEnabled()
{
}
}   // namespace ns_ModelLoader_SetThreadAffinityEnabled

// @f4 0x1400e5800
namespace ns_ModelLoader_DebugMessage {
extern "C" const char str_empty_12[];

// src: reasoned name; formats a message and appends a missing newline.
void FormatMessageWithNewline(void*, const char* format, ...)
{
    char message[0x104];
    va_list args;
    va_start(args, format);
    vsprintf_s(message, sizeof(message), format, args);
    va_end(args);

    if (message[strlen(message) - 1] != '\n')
        strcat_s(message, sizeof(message), str_empty_12);
}
}   // namespace ns_ModelLoader_DebugMessage

// @f4 0x1400e59e0
namespace ns_ModelLoader_lambda_ee8d9c8e_operator_call {
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* apObject);

int ModelLoader_lambda_ee8d9c8e_operator_call(void** appObject)
{
	BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*appObject);
	return 1;
}
}   // namespace ns_ModelLoader_lambda_ee8d9c8e_operator_call

// @f4 0x1400e5a10
namespace ns_ModelLoader_lambda_9d6e8a30_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apObject);

int ModelLoader_lambda_9d6e8a30_operator_call(void** appObject)
{
	BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*appObject);
	return 1;
}
}   // namespace ns_ModelLoader_lambda_9d6e8a30_operator_call

// @f4 0x1400e5a30
namespace ns_QueuedTree_ctor {
extern "C" {
void QueuedReference_ctor(void* self, uint32_t* value);
extern uint8_t QueuedTree_vftable_QueuedFile;
extern uint8_t QueuedTree_vftable_BSResource;
}

// src: QueuedTree vtable identifies the object initialized here.
void* InitializeQueuedTree(void* self, const uint32_t* value)
{
    uint32_t copy = *value;
    QueuedReference_ctor(self, &copy);
    static_cast<const void**>(self)[0] = &QueuedTree_vftable_QueuedFile;
    static_cast<const void**>(self)[0x60 / sizeof(void*)] = &QueuedTree_vftable_BSResource;
    return self;
}
}   // namespace ns_QueuedTree_ctor

// @f4 0x1400e5bd0
namespace ns_QueuedTree_BackgroundClone {
extern "C" bool QueuedReference_BackgroundClone(void* self);
// src: PC_PDB_2019 0x1400e5bd0
bool QueuedTree_BackgroundClone(void* self) { return QueuedReference_BackgroundClone(self); }
}   // namespace ns_QueuedTree_BackgroundClone

// @f4 0x1400e5cc0
namespace ns_QueuedTree_AddTreeToManager {
// QueuedTree_AddTreeToManager: 97 bytes.
// The virtual call on vtable slot 2 returns a type descriptor; the two static
// descriptors select which handler on the shared manager to dispatch to.

struct TypeDescriptor {
    uint32_t reserved;
};

extern "C" TypeDescriptor BSTreeNode_ms_RTTI;
extern "C" TypeDescriptor BSLeafAnimNode_ms_RTTI;

struct Manager;
extern "C" Manager* BSTSingletonSDMBase_pinstanceS_BSTreeManager;

struct Subject {
    virtual uint32_t unused0();
    virtual uint32_t unused1();
    virtual const TypeDescriptor* GetType() const;
};

extern "C" void BSTreeManager_AddSkinnedTree(Manager* mgr, Subject* subject);
extern "C" void BSTreeManager_AddTree(Manager* mgr, Subject* subject);

struct Dispatcher {
    void QueuedTree_AddTreeToManager(Subject* subject);
};

void Dispatcher::QueuedTree_AddTreeToManager(Subject* subject)
{
    if (!subject)
        return;
    if (subject->GetType() == &BSTreeNode_ms_RTTI)
        return BSTreeManager_AddSkinnedTree(BSTSingletonSDMBase_pinstanceS_BSTreeManager, subject);
    if (subject->GetType() == &BSLeafAnimNode_ms_RTTI)
        BSTreeManager_AddTree(BSTSingletonSDMBase_pinstanceS_BSTreeManager, subject);
}
}   // namespace ns_QueuedTree_AddTreeToManager

// @f4 0x1400e5d30
namespace ns_QueuedActor_ctor {
uint64_t QueuedReference_ctor(uint64_t, uint64_t);

extern unsigned char QueuedActor_vftable_QueuedFile[];
extern unsigned char QueuedActor_vftable_BSResource[];

uint64_t QueuedActor_ctor(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    outputValue1 = value1;
    QueuedReference_ctor(arg1, reinterpret_cast<uintptr_t>(&outputValue1));
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(QueuedActor_vftable_QueuedFile);
    *reinterpret_cast<uint64_t*>(arg1 + 0x60) = reinterpret_cast<uintptr_t>(QueuedActor_vftable_BSResource);
    return arg1;
}
}   // namespace ns_QueuedActor_ctor

// @f4 0x1400e5d70
namespace ns_QueuedActor_DoRequestHandles {
// src: PC_PDB_2019 0x1400e5d70
// QueuedActor::DoRequestHandles

struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&refCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }

    long refCount;
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : handle(0) {}
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
};

class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();

    BSPointerHandle<TESObjectREFR> GetHandle();

    uint64_t sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    BSHandleRefObject handleRef;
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
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    NiPoint3 position;
};

class Actor : public TESObjectREFR
{
public:
    bool ChangeProcessLevel(bool& deleted, bool force, bool keepCurrent);
    unsigned int CheckHighDetail();
};

namespace DeferredDeleter
{
    void Add(const BSPointerHandle<TESObjectREFR>& handle);
}

unsigned int GetDesiredDegradeLevel(const NiPoint3& position, float distanceBias);

struct HandleEntry
{
    uint32_t flags;
    BSHandleRefObject* object;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
extern Actor* TESObjectREFR_pPlayerRefr;
extern __declspec(thread) int32_t ModelLoader_uiTextureLoadLevel;

struct SmartPtr
{
    SmartPtr() : object(0) {}

    void Release()
    {
        if (object)
            object->handleRef.DecRefCount();
    }

    void Assign(TESObjectREFR* newObject)
    {
        TESObjectREFR* old = object;
        if (old != newObject)
        {
            if (newObject)
                _InterlockedIncrement(&newObject->handleRef.refCount);
            object = newObject;
            if (old)
                old->handleRef.DecRefCount();
        }
    }

    TESObjectREFR* object;
};

inline bool ResolveHandle(const unsigned int* handlePointer, SmartPtr& out)
{
    const unsigned int handle = *handlePointer;
    if (handle == 0)
    {
        out.Assign(0);
        return false;
    }
    const unsigned int index = handle & 0x1fffff;
    const unsigned int age = handle & 0x3e00000;
    HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    TESObjectREFR* object = entry.object
        ? reinterpret_cast<TESObjectREFR*>(reinterpret_cast<char*>(entry.object) - 0x20)
        : 0;
    out.Assign(object);
    if ((entry.flags & 0x3e00000) == age && (entry.flags & 0x4000000) != 0)
        return out.object != 0;
    out.Assign(0);
    return false;
}

struct QueuedActor
{
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void Unused07();
    virtual void Unused08();
    virtual void Unused09();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void RequestReferenceHandles();

    void DoRequestHandles();

    uint8_t queuedReferenceState[0x300];
    unsigned int referenceHandle;
};

void QueuedActor::DoRequestHandles()
{
    SmartPtr reference;
    unsigned int handle = referenceHandle;
    ResolveHandle(&handle, reference);
    if (reference.object)
    {
        bool deleted = false;
        Actor* actor = reference.object->formType == 0x41 ? static_cast<Actor*>(reference.object) : 0;
        if (actor)
        {
            actor->ChangeProcessLevel(deleted, false, false);
            if (deleted)
            {
                DeferredDeleter::Add(reference.object->GetHandle());
            }
            else
            {
                const int32_t savedDegradeLevel = ModelLoader_uiTextureLoadLevel;
                if (actor == TESObjectREFR_pPlayerRefr)
                    ModelLoader_uiTextureLoadLevel = 0;
                else if (!actor->CheckHighDetail())
                    ModelLoader_uiTextureLoadLevel = GetDesiredDegradeLevel(reference.object->position, 0.0f);
                RequestReferenceHandles();
                ModelLoader_uiTextureLoadLevel = savedDegradeLevel;
            }
        }
    }
    reference.Release();
}
}   // namespace ns_QueuedActor_DoRequestHandles

// @f4 0x1400e5f90
namespace ns_QueuedCharacter_ctor {
template <int32_t A, int32_t B>
class BSUntypedPointerHandle  // src: symbol registry
{
public:
	uint32_t handle;
};

class TESObjectREFR;  // src: RTTI

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle  // src: symbol registry
{
public:
	BSPointerHandle(const BSPointerHandle& a_rhs) : value(a_rhs.value) {}

	Handle value;
};

enum IO_TASK_PRIORITY
{
};

namespace BSResource
{
	class IEntryDB  // src: RTTI
	{
	public:
		class PostFlushNotify  // src: RTTI
		{
		public:
			virtual ~PostFlushNotify();
		};
	};
}

class QueuedFile  // src: RTTI
{
public:
	virtual ~QueuedFile();

	uint8_t unk08[0x58];
};

class QueuedReference :  // src: RTTI
	public QueuedFile,
	public BSResource::IEntryDB::PostFlushNotify
{
public:
	QueuedReference(BSPointerHandle<TESObjectREFR> a_handle, IO_TASK_PRIORITY a_priority);
	virtual ~QueuedReference();
	virtual void QueueChildren();  // first virtual added by QueuedReference

	uint8_t unk68[0x2C0];
};

struct CharacterLoadPtr
{
	CharacterLoadPtr() : ptr(0) {}

	void* ptr;
};

class QueuedCharacter : public QueuedReference  // src: RTTI
{
public:
	QueuedCharacter(BSPointerHandle<TESObjectREFR> a_handle, IO_TASK_PRIORITY a_priority);
	virtual ~QueuedCharacter();

	CharacterLoadPtr unk328;  // 328
};

QueuedCharacter::QueuedCharacter(BSPointerHandle<TESObjectREFR> a_handle, IO_TASK_PRIORITY a_priority) :
	QueuedReference(a_handle, a_priority)
{
}
}   // namespace ns_QueuedCharacter_ctor

// @f4 0x1400e60e0
namespace ns_QueuedCharacter_FinishAttach {
// The engine's thread-local state word at .tls offset 0x9c0.  src: data in the executable
extern "C" { extern __declspec(thread) uint32_t etMemContextS; }

// The queued-character update.  src: traced callee
extern "C" void QueuedCharacter_AttachHeadParts(void* self);

// The saved thread-local state.  src: reasoned name
struct TlsState {
    uint32_t m_uSaved;   // +0x00
};

// The queued character.  src: RTTI (QueuedCharacter)
struct QueuedCharacter {
    uint8_t m_pad000[0x40];
    uint32_t m_uField40;    // +0x40
    uint8_t m_pad044[0x2cc];
    void* m_pField310;      // +0x310
};

// Runs the update under the character's thread-local state.  src: reasoned name
void QueuedCharacter_FinishAttach(QueuedCharacter* self)
{
    TlsState state;
    state.m_uSaved = etMemContextS;
    etMemContextS = self->m_uField40;

    if (!self->m_pField310)
        QueuedCharacter_AttachHeadParts(self);

    etMemContextS = state.m_uSaved;
}
}   // namespace ns_QueuedCharacter_FinishAttach

// @f4 0x1400e6130
namespace ns_QueuedCharacter_AttachHeadParts {
typedef volatile long interlocked_long;

class NiAVObject;
class TESObjectREFR;

class BSFixedString {
public:
    const char* value;
};
extern BSFixedString FixedStrings_strRaceHeadSkinned;

struct SmartPtr {
    SmartPtr() : ptr(nullptr) {}
    TESObjectREFR* ptr;
};
bool ResolveHandle(const uint32_t* handle, SmartPtr& out);

struct RefCounted {
    void** vtable;
    uint32_t count;
};

struct REFRVTable {
    unsigned char pad[0x458];
    NiAVObject* (*get3d)(TESObjectREFR*, int);
    NiAVObject* (*getFaceRoot)(TESObjectREFR*);
};

class TESObjectREFR {
public:
    bool GetEditorDead() const;

    void** vtable;
    unsigned char pad1[0x12];
    unsigned char formType;
    unsigned char pad2[5];
    RefCounted refCounted;
};

class NiAVObject {
public:
    void* vtable;
    unsigned char pad[0x168];
    BSFaceGenAnimationData* faceGenData;
};

class BSFaceGenPendingHeadData {
public:
    void Attach(TESObjectREFR* refr);
};

class BSUtilities {
public:
    static NiAVObject* GetObjectByName(NiAVObject* parent, const BSFixedString& name, bool a, bool b);
};

class BSShaderProperty {
public:
    enum EShaderPropertyFlag { kFaceFlag = 0x1c, kDetailFlag = 0x36 };
    static bool SetFlagRecurse(NiAVObject* object, EShaderPropertyFlag flag, bool on, bool recurse, EShaderPropertyFlag other);
};

class QueuedCharacter {
public:
    void AttachHeadParts();

    unsigned char pad1[0x308];
    uint32_t handle;
    unsigned char pad2[0x1c];
    BSFaceGenPendingHeadData* spQueuedHead;
};

// src: PC_PDB_2019 0x1400e6130
void QueuedCharacter::AttachHeadParts()
{
    uint32_t handleValue = handle;
    SmartPtr spref;
    ResolveHandle(&handleValue, spref);

    TESObjectREFR* refr = spref.ptr;
    if (!refr)
        return;

    if (spQueuedHead) {
        spQueuedHead->Attach(refr);

        if (refr->GetEditorDead()) {
            REFRVTable* vt = *reinterpret_cast<REFRVTable**>(refr);
            NiAVObject* faceRoot = vt->getFaceRoot(refr);
            NiAVObject* faceNode = BSUtilities::GetObjectByName(faceRoot, FixedStrings_strRaceHeadSkinned, true, true);
            if (faceNode) {
                BSFaceGenAnimationData* animation = faceNode->faceGenData;
                if (animation)
                    animation->SetDead(true, true);
            }
        }
    }

    TESObjectREFR* npc = (refr->formType == 0x41) ? refr : nullptr;
    if (npc && !npc->GetEditorDead()) {
        REFRVTable* vt = *reinterpret_cast<REFRVTable**>(npc);
        NiAVObject* propNode = vt->get3d(npc, 0);
        BSShaderProperty::SetFlagRecurse(propNode, BSShaderProperty::kFaceFlag, true, false, BSShaderProperty::kDetailFlag);
    }

    RefCounted* ref = &refr->refCounted;
    long previous = _InterlockedExchangeAdd(reinterpret_cast<interlocked_long*>(&ref->count), -1);
    if (((previous - 1) & 0x3ff) == 0) {
        void** vt = *reinterpret_cast<void***>(ref);
        reinterpret_cast<void (*)(RefCounted*)>(vt[1])(ref);
    }
}
}   // namespace ns_QueuedCharacter_AttachHeadParts

// @f4 0x1400e64e0
namespace ns_CreateBipedAnim {
extern __declspec(thread) int32_t etMemContextS;
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = saved; }
    int32_t saved;
};

struct MemAccess;
class MemoryManager {
public:
    friend struct MemAccess;
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    void Deallocate(void* mem, bool aligned);
protected:
    static void UpdateInitState(char* mgr, unsigned int* state);
};
extern char MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
struct MemAccess {
    static void Update() { MemoryManager::UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); }
};

struct BSTSmartPointerIntrusiveRefCount {};
class TESObjectREFR;
class BipedAnim {
public:
    BipedAnim(TESObjectREFR* apRef, bool b) throw();
    ~BipedAnim() throw();
    static void* operator new(size_t size) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemAccess::Update();
        return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
    }
    static void operator delete(void* p) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemAccess::Update();
        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(p, false);
    }
    volatile long refCount;
    char pad[0x1e58 - 4];
};

template<class T, class R>
class BSTSmartPointer {
public:
    const BSTSmartPointer& operator=(T* p);
    T* pPtr;
};

class TESObjectREFR {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63();
    virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67();
    virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71();
    virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75();
    virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79();
    virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83();
    virtual void v84(); virtual void v85(); virtual void v86(); virtual void v87();
    virtual void v88(); virtual void v89(); virtual void v90(); virtual void v91();
    virtual void v92(); virtual void v93(); virtual void v94(); virtual void v95();
    virtual void v96(); virtual void v97(); virtual void v98(); virtual void v99();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103();
    virtual void v104(); virtual void v105(); virtual void v106(); virtual void v107();
    virtual void v108(); virtual void v109(); virtual void v110(); virtual void v111();
    virtual void v112(); virtual void v113(); virtual void v114(); virtual void v115();
    virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119();
    virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123();
    virtual void v124(); virtual void v125(); virtual void v126(); virtual void v127();
    virtual void v128(); virtual void v129(); virtual void v130(); virtual void v131();
    virtual void v132(); virtual void v133(); virtual void v134(); virtual void v135();
    virtual void v136(); virtual void v137(); virtual void v138(); virtual void v139();
    virtual void v140(); virtual void v141(); virtual void v142(); virtual void v143();
    virtual void v144(); virtual void v145(); virtual void v146(); virtual void v147();
    virtual void v148(); virtual void v149(); virtual void v150(); virtual void v151();
    virtual void v152(); virtual void v153(); virtual void v154(); virtual void v155();
    virtual void v156(); virtual void v157(); virtual void v158(); virtual void v159();
    virtual void v160(); virtual void v161(); virtual void v162(); virtual void v163();
    virtual void SetBiped(BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& sp);
};

namespace {
// src: PC_PDB_2019 0x1400e64e0
void CreateBipedAnim(BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& aspBipedAnim, TESObjectREFR* apRef)
{
    MemoryContextScope scope(0x65);
    BipedAnim* p = 0;
    BipedAnim* old = aspBipedAnim.pPtr;
    if (old) {
        aspBipedAnim.pPtr = 0;
        if (!_InterlockedDecrement(&old->refCount)) {
            old->~BipedAnim();
            BipedAnim::operator delete(old);
        }
    }
    if (apRef) {
        p = new BipedAnim(apRef, false);
        aspBipedAnim = p;
        apRef->SetBiped(aspBipedAnim);
    }
    scope.Restore();
}
}
}   // namespace ns_CreateBipedAnim

// @f4 0x1400e6600
namespace ns_QueuedPlayer_ctor {
// Base constructor.  src: reasoned name
extern "C" void QueuedReference_ctor(void* self, int* value, int arg);

extern "C" uint32_t hPlayer_2;
// QueuedPlayer vtables.  src: RTTI
extern "C" char QueuedPlayer_vftable_QueuedFile[];
extern "C" char QueuedPlayer_vftable_BSResource[];

// Queued player object.  src: RTTI
struct QueuedPlayer {
    void** vtable;      // +0
    char pad008[0x58];
    void* field60;      // +0x60
    char pad068[0x2c0];
    uint64_t field328;  // +0x328
    uint64_t field330;  // +0x330
};

// Constructs the queued player.  src: reasoned name
QueuedPlayer* QueuedPlayer_ctor(QueuedPlayer* self, int arg)
{
    int value = hPlayer_2;
    QueuedReference_ctor(self, &value, arg);

    self->field328 = 0;
    void**& vt = self->vtable;
    void*& v2 = self->field60;
    vt = (void**)QueuedPlayer_vftable_QueuedFile;
    v2 = QueuedPlayer_vftable_BSResource;
    self->field330 = 0;
    return self;
}
}   // namespace ns_QueuedPlayer_ctor

// @f4 0x1400e6660
namespace ns_QueuedPlayer_QueueModels {
struct ModelRequest;
struct ModelPointer;
struct ResourceScope
{
    bool permitLoading;
    bool permitMutation;
};

struct StringEntry;
struct FixedString
{
    StringEntry* entry;
};

struct ModelLoadOptions
{
    uint64_t mode;
    uint8_t loadGeometry : 1;
    uint8_t shareGeometry : 1;
    uint8_t loadTextures : 1;
    uint8_t loadMaterials : 1;
    uint8_t loadAnimation : 1;
    uint8_t loadCollision : 1;

    ModelLoadOptions()
        : mode(3), loadGeometry(1), shareGeometry(0), loadTextures(1),
          loadMaterials(1), loadAnimation(1), loadCollision(1)
    {}
};

struct ModelLoader
{
    int32_t AllocationContext() const
    {
        return *reinterpret_cast<const int32_t*>(reinterpret_cast<const char*>(this) + 0x40);
    }

    uint32_t RequestKind() const
    {
        return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(this) + 0x308);
    }

    ModelPointer& Model()
    {
        return *reinterpret_cast<ModelPointer*>(reinterpret_cast<char*>(this) + 0x330);
    }

    void QueuedPlayer_QueueModels();
};

extern __declspec(thread) int32_t etMemContextS;
extern ModelRequest* pPlayer_2;
extern uint32_t hPlayer_2;

void PlayerCharacter_ScopedInventoryChangeMessageContext_ctor(ResourceScope* scope, bool permitLoading, bool permitMutation);
void PlayerCharacter_ScopedInventoryChangeMessageContext_dtor(ResourceScope* scope);
void QueuedCharacter_QueueModels(ModelLoader* loader);
void BSFixedString_ctor(FixedString* name);
void BSFixedString_dtor(FixedString* name);
const char* BSFixedString_QString(const FixedString* name);
bool PlayerCharacter_Get1stPersonSkeletonModelName(ModelRequest* request, FixedString* path);
uint32_t BSModelDB_Request(const char* path, ModelPointer* model,
                      const ModelLoadOptions* options, uint32_t priority);

struct AllocationContextScope
{
    int32_t previous;


    void Enter(int32_t next)
    {
        previous = etMemContextS;
        etMemContextS = next;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

void ModelLoader::QueuedPlayer_QueueModels()
{
    AllocationContextScope allocation;
    allocation.Enter(AllocationContext());

    ResourceScope resources;
    PlayerCharacter_ScopedInventoryChangeMessageContext_ctor(&resources, true, false);
    QueuedCharacter_QueueModels(this);

    if (RequestKind() == hPlayer_2)
    {
        FixedString path;
        BSFixedString_ctor(&path);
        if (PlayerCharacter_Get1stPersonSkeletonModelName(pPlayer_2, &path))
        {
            ModelLoadOptions options;
            BSModelDB_Request(BSFixedString_QString(&path), &Model(), &options, 1);
        }
        BSFixedString_dtor(&path);
    }

    PlayerCharacter_ScopedInventoryChangeMessageContext_dtor(&resources);
    allocation.Leave();
}
}   // namespace ns_QueuedPlayer_QueueModels

// @f4 0x1400e6740
namespace ns_QueuedPlayer_BackgroundClone {
// The thread-local value at TLS offset 0x9c0.  src: reasoned name
extern "C" __declspec(thread) unsigned int etMemContextS;

extern "C" void QueuedCharacter_BackgroundClone(void* self);

struct Self
{
    char pad000[0x40];
    unsigned int m_u40;
};

void QueuedPlayer_BackgroundClone(Self* self)
{
    unsigned int old = etMemContextS;
    etMemContextS = self->m_u40;
    QueuedCharacter_BackgroundClone(self);
    etMemContextS = old;
}
}   // namespace ns_QueuedPlayer_BackgroundClone

// @f4 0x1400e6790
namespace ns_UpdateQueueCallback {
// Same code as 0x140043a30 (matched). Original name unknown.

void UpdateQueueCallback()
{
}
}   // namespace ns_UpdateQueueCallback

// @f4 0x1400e6820
namespace ns_LoadQueuedPriorityCallback {
extern void* BSTSingletonSDMBase_pinstanceS_BSFaceGenManager;

void* BSTSingletonImplicit_MemoryLevelManager_QInstance();
void BSFaceGenManager_UpdatePendingCustomizationTextures(void*);
void Main_CheckForExit();
void MemoryLevelManager_CheckMemoryLevel(void*, int);

void LoadQueuedPriorityCallback()
{
    Main_CheckForExit();
    MemoryLevelManager_CheckMemoryLevel(BSTSingletonImplicit_MemoryLevelManager_QInstance(), 0);
    if (BSTSingletonSDMBase_pinstanceS_BSFaceGenManager != 0) {
        BSFaceGenManager_UpdatePendingCustomizationTextures(BSTSingletonSDMBase_pinstanceS_BSFaceGenManager);
    }
}
}   // namespace ns_LoadQueuedPriorityCallback

// @f4 0x1400e6860
namespace ns_LoadQueuedPriorityStartedCallback {
extern void* BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager;

void* BSTSingletonImplicit_MemoryLevelManager_QInstance();
void BGSDynamicPersistenceManager_QueuePausedTasks(void*);
void MemoryLevelManager_CheckMemoryLevel(void*, int);

void LoadQueuedPriorityStartedCallback()
{
    BGSDynamicPersistenceManager_QueuePausedTasks(BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager);
    MemoryLevelManager_CheckMemoryLevel(BSTSingletonImplicit_MemoryLevelManager_QInstance(), 0);
}
}   // namespace ns_LoadQueuedPriorityStartedCallback

// @f4 0x1400e6890
namespace ns_GetExternalCountCallback {
struct BSReadWriteLock {
    void LockForRead();   // 0x141b10930
    void UnlockRead();    // 0x141b10bf0
};

struct ModelLoaderStats {
    char pad0[0x135c];
    volatile uint32_t countA;
    char pad1[0x28];
    volatile uint32_t countB;
};

struct ModelLoader {
    char pad0[0x44];
    uint32_t added;
    uint32_t removed;
    char pad1[0x1c];
    BSReadWriteLock lock;
    char pad2[0x1297];
    ModelLoaderStats* stats;
};

extern ModelLoader* BSTSingletonSDMBase_pinstanceS_ModelLoader;

struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* l) : pLock(l) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }
    BSReadWriteLock* pLock;
};

inline unsigned int CountLoaded()
{
    ModelLoader* loader = BSTSingletonSDMBase_pinstanceS_ModelLoader;
    BSAutoReadLock guard(&loader->lock);
    return loader->added - loader->removed;
}

inline unsigned int CountStats()
{
    ModelLoaderStats* s = BSTSingletonSDMBase_pinstanceS_ModelLoader->stats;
    return s->countB + s->countA;
}

// src: PC_PDB_2019 0x1400e6890
unsigned int GetExternalCountCallback()
{
    return CountStats() + CountLoaded();
}
}   // namespace ns_GetExternalCountCallback

// @f4 0x1400e6910
namespace ns_PauseCallback {
extern "C" {
extern uint8_t* BSTSingletonSDMBase_pinstanceS_ModelLoader;
void BSTaskThread_SignalTask(void* worker);
__declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
__declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(
    void* handle, unsigned long milliseconds, int alertable);
}

// src: reasoned name
void WaitForWorkerThread()
{
    uint8_t* worker = *reinterpret_cast<uint8_t**>(BSTSingletonSDMBase_pinstanceS_ModelLoader + 0x1300);
    uint32_t threadId = *reinterpret_cast<uint32_t*>(worker + 0x40);
    if (threadId != GetCurrentThreadId()) {
        BSTaskThread_SignalTask(worker);
        WaitForSingleObjectEx(*reinterpret_cast<void**>(worker + 0x1380), 0xffffffffUL, 0);
    }
}
}   // namespace ns_PauseCallback

// @f4 0x1400e6970
namespace ns_ResumeCallback {
extern "C" {
__declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
__declspec(dllimport) int __stdcall SetEvent(void* eventHandle);
void BSTaskThread_SignalTask(void* worker);
extern uint8_t* BSTSingletonSDMBase_pinstanceS_ModelLoader;
}

// src: reasoned name
void SignalWorkerFromOtherThread()
{
    uint8_t* worker = *reinterpret_cast<uint8_t**>(BSTSingletonSDMBase_pinstanceS_ModelLoader + 0x1300);
    uint32_t workerThreadId = *reinterpret_cast<uint32_t*>(worker + 0x40);
    if (workerThreadId != GetCurrentThreadId()) {
        BSTaskThread_SignalTask(worker);
        SetEvent(*reinterpret_cast<void**>(worker + 0x1380));
    }
}
}   // namespace ns_ResumeCallback

// @f4 0x1400e69c0
namespace ns_GetModelForBoundObject {
enum SEX { SEX_MALE = 0, SEX_FEMALE = 1 };

class TESForm
{
public:
    virtual ~TESForm();
    char pad08[0x1a - 8];
    uint8_t formType;               // 0x1a
};

class TESModel
{
public:
    virtual ~TESModel();
};

class BGSModelMaterialSwap : public TESModel
{
public:
    virtual ~BGSModelMaterialSwap();
};

class TESBipedModelForm
{
public:
    virtual ~TESBipedModelForm();
    BGSModelMaterialSwap* GetWorldTESModel(SEX aeSex);
};

class TESBoundObject : public TESForm
{
public:
    char pad20[0x2d0 - 0x20];
    TESModel* firstPersonModel;     // 0x2d0
};

class TESNPC : public TESForm
{
public:
    SEX GetSex();
};

class TESObjectREFR : public TESForm
{
public:
    TESForm* GetOwner() const;
    char pad20[0xe0 - 0x20];
    TESBoundObject* pBaseObject;    // 0xe0
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual TESModel* GetModel();       // 0x480
};

// src: PC_PDB_2019 0x1400e69c0
TESModel* GetModelForBoundObject(TESBoundObject* apBoundObject, TESObjectREFR* apQueuedForRef, bool aUse1stPersonModelIfAvailable)
{
    TESModel* result = 0;
    if (apBoundObject)
    {
        if (aUse1stPersonModelIfAvailable && apBoundObject->formType == 0x2b)
            result = apBoundObject->firstPersonModel;
        else if (apQueuedForRef && apQueuedForRef->pBaseObject == apBoundObject)
            result = apQueuedForRef->GetModel();
        if (!result)
        {
            result = dynamic_cast<TESModel*>(apBoundObject);
            if (!result)
            {
                TESBipedModelForm* biped = dynamic_cast<TESBipedModelForm*>(apBoundObject);
                if (biped)
                {
                    SEX sex = SEX_MALE;
                    if (apQueuedForRef)
                    {
                        TESForm* owner = apQueuedForRef->GetOwner();
                        if (owner && owner->formType == 0x2d)
                            sex = ((TESNPC*)owner)->GetSex();
                    }
                    result = biped->GetWorldTESModel(sex);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_GetModelForBoundObject

// @f4 0x1400e6ad0
namespace ns_ModelLoader_lambda_e7d02557_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool ModelLoader_lambda_e7d02557_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_ModelLoader_lambda_e7d02557_operator_call

// @f4 0x1400e6b50
namespace ns_ModelLoader_lambda_e01249cc_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_TRI;

void BSResource_Streamer_RescheduleEntry_BSTSmartPointer(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool ModelLoader_lambda_e01249cc_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSTSmartPointer(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_TRI) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_ModelLoader_lambda_e01249cc_operator_call

// @f4 0x1400e6bd0
namespace ns_ModelLoader_lambda_fc7c0b21_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool ModelLoader_lambda_fc7c0b21_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_ModelLoader_lambda_fc7c0b21_operator_call

// @f4 0x1400e6c50
namespace ns_ModelLoader_lambda_8ee4341f_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_ModelDB;

void BSResource_Streamer_RescheduleEntry_BGSCombinedCellGeometryDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool ModelLoader_lambda_8ee4341f_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSCombinedCellGeometryDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_ModelDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_ModelLoader_lambda_8ee4341f_operator_call

// @f4 0x1400e6ce0
namespace ns_ModelLoader_lambda_afa1dcd5_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ModelLoader_lambda_afa1dcd5_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_ModelLoader_lambda_afa1dcd5_operator_call

// @f4 0x1400e6d30
namespace ns_ModelLoader_lambda_afa1dcd5_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ModelLoader_lambda_afa1dcd5_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_ModelLoader_lambda_afa1dcd5_helper_func_cdecl

// @f4 0x1400e6db0
namespace ns_ModelLoader_lambda_99dc8adb_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_TRI;

void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ModelLoader_lambda_99dc8adb_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_TRI);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_ModelLoader_lambda_99dc8adb_operator_call

// @f4 0x1400e6e00
namespace ns_ModelLoader_lambda_99dc8adb_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_TRI;

void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ModelLoader_lambda_99dc8adb_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_TRI);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_ModelLoader_lambda_99dc8adb_helper_func_cdecl

// @f4 0x1400e6ec0
namespace ns_ModelLoader_lambda_fa7d36d4_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool ModelLoader_lambda_fa7d36d4_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_ModelLoader_lambda_fa7d36d4_operator_call

// @f4 0x1400e6ee0
namespace ns_ModelLoader_lambda_fa7d36d4_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool ModelLoader_lambda_fa7d36d4_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_ModelLoader_lambda_fa7d36d4_helper_func_cdecl

// @f4 0x1400e6f30
namespace ns_ModelLoader_lambda_aa872151_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_ModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ModelLoader_lambda_aa872151_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_ModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_ModelLoader_lambda_aa872151_operator_call

// @f4 0x1400e6f80
namespace ns_ModelLoader_lambda_aa872151_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_ModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ModelLoader_lambda_aa872151_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_ModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_ModelLoader_lambda_aa872151_helper_func_cdecl

// @f4 0x1400e7060
namespace ns_ModelLoader_lambda_14d9952c_operator_call {
class TESForm;
class FormEntryArray;

struct FormEntry {
    TESForm* form;
};

struct FormTypeCollector {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_EquippedItem_BSScrapArrayAllocator_Add(FormEntryArray* output, const FormEntry* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType(FormTypeCollector* collector, const FormEntry& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*collector->output, &entry);
    }
    return 1;
}
}   // namespace ns_ModelLoader_lambda_14d9952c_operator_call

// @f4 0x1400e70a0
namespace ns_ModelLoader_lambda_b28c90d6_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int ModelLoader_lambda_b28c90d6_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_ModelLoader_lambda_b28c90d6_operator_call

// @f4 0x1400e70e0
namespace ns_ModelLoader_lambda_b665c8dd_operator_call {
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

uint32_t ModelLoader_lambda_b665c8dd_operator_call(Functor* self, Form** form)
{
    return (*self)(form);
}
}   // namespace ns_ModelLoader_lambda_b665c8dd_operator_call

// @f4 0x1400e71c0
namespace ns_BSCRC32_CRC_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_ModelLoader {
void BSCRC32_GenerateCRC_2(int* apOut, int aiA, int aiB);

int BSCRC32_CRC_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_ModelLoader(int* apThis, int aiValue)
{
	int iResult;
	BSCRC32_GenerateCRC_2(&iResult, *apThis, aiValue);
	return iResult;
}
}   // namespace ns_BSCRC32_CRC_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_ModelLoader

// @f4 0x1400e71e0
namespace ns_BSCRC32_CRC_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSIntToType {
void BSCRC32_GenerateCRC_2(int* apOut, int aiA, int aiB);

int BSCRC32_CRC_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSIntToType(int* apThis, int aiValue, void* apUnused)
{
	int iResult;
	BSCRC32_GenerateCRC_2(&iResult, *apThis, aiValue);
	return iResult;
}
}   // namespace ns_BSCRC32_CRC_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSIntToType

// @f4 0x1400e7200
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_ModelLoader {
struct RefObj {
    virtual ~RefObj();
    uint8_t unk08[0x28];
    volatile long refCount;
};

struct NiPtr {
    RefObj* ptr;

    __forceinline ~NiPtr() {
        RefObj* p = ptr;
        if (p) {
            long c = _InterlockedDecrement(&p->refCount);
            if (c == 0) {
                delete p;
            }
        }
    }

    __forceinline NiPtr& operator=(const NiPtr& o) {
        RefObj* old = ptr;
        RefObj* np = o.ptr;
        if (old != np) {
            if (np) {
                _InterlockedIncrement(&np->refCount);
            }
            ptr = np;
            if (old) {
                long c = _InterlockedDecrement(&old->refCount);
                if (c == 0) {
                    delete old;
                }
            }
        }
        return *this;
    }
};

struct ScatterEntry {
    uint32_t key;
    NiPtr value;
    ScatterEntry* next;

    __forceinline ~ScatterEntry() {
        next = 0;
    }
};

struct ExtractFunctor {
    NiPtr* outValue;
};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool ConditionalRemoveAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, ExtractFunctor* pred);
};

// src: PC_PDB_2019 0x1400e7200
bool ScatterTable::ConditionalRemoveAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, ExtractFunctor* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry* prev = 0;
            do {
                if (cur->key == *key) {
                    *pred->outValue = cur->value;
                    ScatterEntry* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry();
                    } else {
                        cur->~ScatterEntry();
                        memcpy_s(cur, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_ModelLoader

// @f4 0x1400e7360
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_ModelLoader_2 {
struct RefObj {
    virtual ~RefObj();
    uint8_t unk08[0x28];
    volatile long refCount;
};

struct NiPtr {
    RefObj* ptr;

    __forceinline ~NiPtr() {
        RefObj* p = ptr;
        if (p) {
            long c = _InterlockedExchangeAdd(&p->refCount, -1) - 1;
            if (c == 0) {
                delete p;
            }
        }
    }

};

struct ScatterEntry {
    uint32_t key;
    NiPtr value;
    ScatterEntry* next;

    __forceinline ~ScatterEntry() {
        next = 0;
    }
};

struct AlwaysMatch {};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool ConditionalRemoveAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, AlwaysMatch* pred);
};

// src: PC_PDB_2019 0x1400e7360
bool ScatterTable::ConditionalRemoveAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, AlwaysMatch* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry* prev = 0;
            do {
                if (cur->key == *key) {
                    ScatterEntry* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry();
                    } else {
                        cur->~ScatterEntry();
                        memcpy_s(cur, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_ModelLoader_2

// @f4 0x1400e75e0
namespace ns_BSTScatterTableKernel_GetAt_ModelLoader {
// Reference-counted object whose release goes through the vtable's first slot.
struct RefObject
{
    virtual void Delete(uint32_t flags);

    uint8_t reserved08[0x28];   // 0x08 - 0x2F
    long refCount;              // +0x30
};

// One entry of the chained bucket array: key, referenced object, chain link.
struct HashEntry
{
    uint32_t key;               // +0x00
    uint32_t reserved04;        // +0x04
    RefObject* value;           // +0x08
    HashEntry* next;            // +0x10
};

// The owner of the bucket array.
struct HashTable
{
    uint32_t reserved00;        // +0x00
    uint32_t bucketCount;       // +0x04
    uint32_t reserved08;        // +0x08
    uint32_t reserved0C;        // +0x0C
    HashEntry* lastEntry;       // +0x10
};

bool BSTScatterTableKernel_GetAt_ModelLoader(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, RefObject** out)
{
    HashEntry* found = 0;
    if (entries)
    {
        uint64_t index = (uint64_t)(table->bucketCount - 1) & hash;
        HashEntry* entry = &entries[index];
        if (entry)
        {
            if (entry->next)
            {
                uint32_t id = *key;
                do
                {
                    if (entry->key == id)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != table->lastEntry);
            }
        }
    }

    bool result = found != 0;
    if (result)
    {
        RefObject* value = found->value;
        RefObject* old = *out;
        if (old != value)
        {
            if (value)
                _InterlockedIncrement(&value->refCount);
            *out = value;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->Delete(1);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_ModelLoader

// @f4 0x1400e7680
namespace ns_BSTIntrusiveRBTree_Iterate_ModelDB {
struct TreeNode
{
    uint64_t key;
    uint64_t payload;
    TreeNode* right;
    TreeNode* left;
    uint64_t subtreeState;
    uintptr_t parentAndColor;

    TreeNode* Parent() const
    {
        return reinterpret_cast<TreeNode*>(parentAndColor & ~uintptr_t(1));
    }
};

TreeNode* BSTIntrusiveRBTree_Iterate_ModelDB(TreeNode* node)
{
    TreeNode* predecessor = 0;
    if (node)
    {
        TreeNode* child = node->left;
        if (child)
        {
            TreeNode* right = child->right;
            if (right)
            {
                do
                {
                    node = right;
                    right = right->right;
                }
                while (right);
                return node;
            }
            return child;
        }

        TreeNode* parent = node->Parent();
        while (parent && !predecessor)
        {
            if (parent->right == node)
                predecessor = parent;
            else
            {
                node = parent;
                parent = parent->Parent();
            }
        }
    }
    return predecessor;
}
}   // namespace ns_BSTIntrusiveRBTree_Iterate_ModelDB

// @f4 0x1400e76f0
namespace ns_BSTIntrusiveRBTree_Iterate_TRI {
// src: reasoned name
void* GetInOrderSuccessor(void* node)
{
    unsigned char* successor = 0;
    unsigned char* current = static_cast<unsigned char*>(node);
    if (current) {
        unsigned char* right = *reinterpret_cast<unsigned char**>(current + 0x18);
        if (right) {
            unsigned char* left = *reinterpret_cast<unsigned char**>(right + 0x10);
            if (left) {
                do {
                    current = left;
                    left = *reinterpret_cast<unsigned char**>(left + 0x10);
                } while (left);
                return current;
            }
            return right;
        }

        unsigned char* parent = reinterpret_cast<unsigned char*>(
            *reinterpret_cast<uintptr_t*>(current + 0x28) & ~uintptr_t(1));
        while (parent && !successor) {
            if (*reinterpret_cast<unsigned char**>(parent + 0x10) == current) {
                successor = parent;
            } else {
                current = parent;
                parent = reinterpret_cast<unsigned char*>(
                    *reinterpret_cast<uintptr_t*>(parent + 0x28) & ~uintptr_t(1));
            }
        }
    }
    return successor;
}
}   // namespace ns_BSTIntrusiveRBTree_Iterate_TRI

// @f4 0x1400e7760
namespace ns_BSTIntrusiveRBTree_Iterate_NiTexture {
struct TreeNode
{
    uint64_t unk00;
    uint64_t unk08;
    TreeNode* left;           // 10
    TreeNode* right;          // 18
    uint64_t unk20;
    uintptr_t parentAndColor; // 28 low bit is the color
};

// In-order successor of a node in a tree whose parent pointer carries a tag bit.
TreeNode* BSTIntrusiveRBTree_Iterate_NiTexture(TreeNode* node)
{
    TreeNode* result = 0;
    if (node) {
        if (node->right) {
            TreeNode* right = node->right;
            TreeNode* next = right->left;
            if (next) {
                do {
                    node = next;
                    next = next->left;
                } while (next);
                return node;
            }
            return right;
        }
        TreeNode* parent = (TreeNode*)(node->parentAndColor & ~(uintptr_t)1);
        while (parent && !result) {
            if (parent->left == node) {
                result = parent;
            } else {
                node = parent;
                parent = (TreeNode*)(parent->parentAndColor & ~(uintptr_t)1);
            }
        }
    }
    return result;
}
}   // namespace ns_BSTIntrusiveRBTree_Iterate_NiTexture

// @f4 0x1400e77d0
namespace ns_BSTScatterTableBase_KillTable_QueuedReference {
extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);

class Shared_BSTScatterTableBase_KillTable_QueuedReference
{
public:
	virtual void Destroy(uint32_t flags);
	uint8_t unk08[0x28];
	long refCount;
};

struct Slot_BSTScatterTableBase_KillTable_QueuedReference {
	uint32_t key;
	Shared_BSTScatterTableBase_KillTable_QueuedReference* value;
	void* next;
};

struct Key_BSTScatterTableBase_KillTable_QueuedReference {
	uint32_t key;
};

typedef void (*Visit_BSTScatterTableBase_KillTable_QueuedReference)(Key_BSTScatterTableBase_KillTable_QueuedReference* key, Shared_BSTScatterTableBase_KillTable_QueuedReference** value);

struct Table_BSTScatterTableBase_KillTable_QueuedReference {
	uint32_t unk00;
	uint32_t count;
	uint32_t growSize;
	uint32_t threshold;
	uint8_t unk10[0x10];
	Slot_BSTScatterTableBase_KillTable_QueuedReference* slots;

	void BSTScatterTableBase_KillTable_QueuedReference(Visit_BSTScatterTableBase_KillTable_QueuedReference visit, bool release);
};

void Table_BSTScatterTableBase_KillTable_QueuedReference::BSTScatterTableBase_KillTable_QueuedReference(Visit_BSTScatterTableBase_KillTable_QueuedReference visit, bool release)
{
	Slot_BSTScatterTableBase_KillTable_QueuedReference* slot = slots;
	if (slot) {
		uint32_t n = count;
		if (n) {
			do {
				--n;
				if (slot->next) {
					Key_BSTScatterTableBase_KillTable_QueuedReference key;
					key.key = slot->key;
					visit(&key, &slot->value);
					slot->next = 0;
					Shared_BSTScatterTableBase_KillTable_QueuedReference* value = slot->value;
					if (value) {
						if (_InterlockedDecrement(&value->refCount) == 0)
							value->Destroy(1);
					}
				}
				++slot;
			} while (n);
		}
		if (release) {
			Slot_BSTScatterTableBase_KillTable_QueuedReference* memory = slots;
			if (MemoryManager_Instance_uiinitFence != 2)
				MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
			MemoryManager_Instance_cbuffer.Deallocate(memory, false);
			count = 0;
			slots = 0;
		}
	} else {
		count = 0;
	}
	growSize = count;
	threshold = count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_QueuedReference

// @f4 0x1400e78b0
namespace ns_BSResource_EntryBucketQueue_Process_lambda_73303f84 {
// An entry waiting to be released.  src: PDB 1.10.155
struct ReleaseEntry {
    char payload[0x18];
    ReleaseEntry* pNext;
};

// One bucket: a non-reentrant spin lock and a singly linked queue.  src: PDB 1.10.155
struct EntryQueue {
    volatile long lock;
    unsigned int reserved;
    ReleaseEntry* pHead;
    ReleaseEntry** ppTail;
};

// 512 buckets followed by the rotating step counter.  src: PDB 1.10.155
struct EntryBucketQueue {
    EntryQueue buckets[512];
    volatile long uiStep;
};

extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);
    // src: PDB 1.10.155 EntryDBBase<...>::ReleaseEntry
    void __fastcall BSResource_EntryDBBase_ReleaseEntry_BSModelDB(void* database, ReleaseEntry* entry, unsigned int step);
}

// Drains one bucket of the release queue, releasing every entry it finds.  src: PDB 1.10.155
extern "C" void __fastcall BSResource_EntryBucketQueue_Process_lambda_73303f84(EntryBucketQueue* queue, void** database)
{
    unsigned int step;
    for (;;)
    {
        step = (unsigned int)queue->uiStep;
        long previous = (long)step;
        if (_InterlockedCompareExchange(&queue->uiStep, (long)((step + 1) & 0x1FF), previous) == previous)
            break;
    }

    EntryQueue* bucket = &queue->buckets[step];
    ReleaseEntry* entry = nullptr;
    ReleaseEntry** head = &bucket->pHead;

    unsigned int spin;
    for (;;)
    {
        spin = 0;
        while (_InterlockedCompareExchange(&bucket->lock, 1L, 0L) != 0L)
        {
            if (spin < 10000)
            {
                ++spin;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        _mm_mfence();

        ReleaseEntry* current = *head;
        unsigned char tookEntry = (unsigned char)(uintptr_t)current;
        if (current != nullptr)
        {
            entry = current;
            *head = current->pNext;
            current->pNext = nullptr;
            tookEntry = 1;
            if (*head == nullptr)
                bucket->ppTail = head;
        }
        _mm_mfence();
        _InterlockedExchange(&bucket->lock, 0L);

        if (tookEntry == 0)
            break;

        BSResource_EntryDBBase_ReleaseEntry_BSModelDB(*database, entry, step);
    }
}
}   // namespace ns_BSResource_EntryBucketQueue_Process_lambda_73303f84

// @f4 0x1400e79b0
namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_1b9035d8 {
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern "C" void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* db, void* handle);

struct ResourceEntry {
    uint8_t pad00[0x0c];
    volatile uint32_t stateFlags;
};

struct QueuedNode {
    ResourceEntry* entry;
    uint64_t pad08;
    uint32_t nextIndex;
    uint32_t pad14;
};

struct QueuedResourceList {
    uint8_t pad00[0x78];
    uint32_t pendingCount;
    uint8_t pad7c[0x0c];
    uint32_t capacityAndFlags;
    uint32_t pad8c;
    union {
        QueuedNode* heapData;
        uint8_t localStorage[0x38];
    };
    uint32_t headIndex;

    __forceinline QueuedNode* Data() {
        return (capacityAndFlags & 0x80000000u) ? reinterpret_cast<QueuedNode*>(localStorage) : heapData;
    }

    uint32_t DrainPending();
};

// Drains queued resource nodes and requests loading for entries in states 1 or 2.
// src: PC_PDB_2019 0x1400e79b0
uint32_t QueuedResourceList::DrainPending() {
    uint32_t* pCur = &headIndex;
    uint32_t idx = *pCur;
    while (idx != 0xffffffffu) {
        ResourceEntry* entry = Data()[idx].entry;
        if (entry != nullptr) {
            uint32_t state = entry->stateFlags & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, &Data()[idx]);
            }
        }
        *pCur = Data()[idx].nextIndex;
        --pendingCount;
        idx = *pCur;
    }
    return pendingCount;
}
}   // namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_1b9035d8

// @f4 0x1400e7b80
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_ModelLoader {
struct TreeNode {
    void* field_00;
    void* field_08;
    TreeNode* left;
    TreeNode* right;
    TreeNode** root;
    uint64_t parentAndColor;

    TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~1ULL); }
    bool IsBlack() const { return (parentAndColor & 1) != 0; }
    bool IsRed() const { return (~parentAndColor & 1) != 0; }
    void SetBlack() { parentAndColor |= 1; }
    void SetRed() { parentAndColor &= ~1ULL; }
    void SetColor(bool black) { parentAndColor = black ? parentAndColor | 1 : parentAndColor & ~1ULL; }
    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uint64_t>(parent);
    }
};

extern void BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_ModelLoader_4(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_ModelLoader(TreeNode** root, TreeNode* node);

inline void RotateLeft(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->right;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->left;
    pivot->left = node;
    node->SetParent(pivot);
    node->right = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->left == node)
        above->left = pivot;
    else
        above->right = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a left child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_ModelLoader(TreeNode** root, TreeNode** node, TreeNode** parent)
{
    bool done = false;
    TreeNode* sibling = (*parent)->right;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateLeft(root, *parent);
        sibling = (*parent)->right;
    }
    TreeNode* outer = sibling->right;
    TreeNode* inner = sibling->left;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_ModelLoader_4(root, sibling);
            sibling = (*parent)->right;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->right)
            sibling->right->SetBlack();
        BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_ModelLoader(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_ModelLoader

// @f4 0x1400e7cc0
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_ModelLoader_2 {
struct TreeNode {
    void* field_00;
    void* field_08;
    TreeNode* left;
    TreeNode* right;
    TreeNode** root;
    uint64_t parentAndColor;

    TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~1ULL); }
    bool IsBlack() const { return (parentAndColor & 1) != 0; }
    bool IsRed() const { return (~parentAndColor & 1) != 0; }
    void SetBlack() { parentAndColor |= 1; }
    void SetRed() { parentAndColor &= ~1ULL; }
    void SetColor(bool black) { parentAndColor = black ? parentAndColor | 1 : parentAndColor & ~1ULL; }
    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uint64_t>(parent);
    }
};

extern void BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_ModelLoader_5(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_ModelLoader_2(TreeNode** root, TreeNode* node);

inline void RotateLeft(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->right;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->left;
    pivot->left = node;
    node->SetParent(pivot);
    node->right = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->left == node)
        above->left = pivot;
    else
        above->right = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a left child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_ModelLoader_2(TreeNode** root, TreeNode** node, TreeNode** parent)
{
    bool done = false;
    TreeNode* sibling = (*parent)->right;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateLeft(root, *parent);
        sibling = (*parent)->right;
    }
    TreeNode* outer = sibling->right;
    TreeNode* inner = sibling->left;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_ModelLoader_5(root, sibling);
            sibling = (*parent)->right;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->right)
            sibling->right->SetBlack();
        BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_ModelLoader_2(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_ModelLoader_2

// @f4 0x1400e7e00
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_ModelLoader_3 {
struct TreeNode {
    void* field_00;
    void* field_08;
    TreeNode* left;
    TreeNode* right;
    TreeNode** root;
    uint64_t parentAndColor;

    TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~1ULL); }
    bool IsBlack() const { return (parentAndColor & 1) != 0; }
    bool IsRed() const { return (~parentAndColor & 1) != 0; }
    void SetBlack() { parentAndColor |= 1; }
    void SetRed() { parentAndColor &= ~1ULL; }
    void SetColor(bool black) { parentAndColor = black ? parentAndColor | 1 : parentAndColor & ~1ULL; }
    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uint64_t>(parent);
    }
};

extern void BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_ModelLoader_6(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_ModelLoader_3(TreeNode** root, TreeNode* node);

inline void RotateLeft(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->right;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->left;
    pivot->left = node;
    node->SetParent(pivot);
    node->right = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->left == node)
        above->left = pivot;
    else
        above->right = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a left child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_ModelLoader_3(TreeNode** root, TreeNode** node, TreeNode** parent)
{
    bool done = false;
    TreeNode* sibling = (*parent)->right;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateLeft(root, *parent);
        sibling = (*parent)->right;
    }
    TreeNode* outer = sibling->right;
    TreeNode* inner = sibling->left;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_ModelLoader_6(root, sibling);
            sibling = (*parent)->right;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->right)
            sibling->right->SetBlack();
        BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_ModelLoader_3(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_ModelLoader_3

// @f4 0x1400e7f40
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_ModelLoader_4 {
struct TreeNode {
    void* field_00;
    void* field_08;
    TreeNode* left;
    TreeNode* right;
    TreeNode** root;
    uint64_t parentAndColor;

    TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~1ULL); }
    bool IsBlack() const { return (parentAndColor & 1) != 0; }
    bool IsRed() const { return (~parentAndColor & 1) != 0; }
    void SetBlack() { parentAndColor |= 1; }
    void SetRed() { parentAndColor &= ~1ULL; }
    void SetColor(bool black) { parentAndColor = black ? parentAndColor | 1 : parentAndColor & ~1ULL; }
    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uint64_t>(parent);
    }
};

extern void BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_ModelLoader(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_ModelLoader_4(TreeNode** root, TreeNode* node);

inline void RotateRight(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->left;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->right;
    pivot->right = node;
    node->SetParent(pivot);
    node->left = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->right == node)
        above->right = pivot;
    else
        above->left = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a right child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_ModelLoader_4(TreeNode** root, TreeNode** node, TreeNode** parent)
{
    bool done = false;
    TreeNode* sibling = (*parent)->left;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateRight(root, *parent);
        sibling = (*parent)->left;
    }
    TreeNode* outer = sibling->left;
    TreeNode* inner = sibling->right;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_ModelLoader(root, sibling);
            sibling = (*parent)->left;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->left)
            sibling->left->SetBlack();
        BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_ModelLoader_4(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_ModelLoader_4

// @f4 0x1400e8080
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_ModelLoader_5 {
struct TreeNode {
    void* field_00;
    void* field_08;
    TreeNode* left;
    TreeNode* right;
    TreeNode** root;
    uint64_t parentAndColor;

    TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~1ULL); }
    bool IsBlack() const { return (parentAndColor & 1) != 0; }
    bool IsRed() const { return (~parentAndColor & 1) != 0; }
    void SetBlack() { parentAndColor |= 1; }
    void SetRed() { parentAndColor &= ~1ULL; }
    void SetColor(bool black) { parentAndColor = black ? parentAndColor | 1 : parentAndColor & ~1ULL; }
    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uint64_t>(parent);
    }
};

extern void BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_ModelLoader_2(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_ModelLoader_5(TreeNode** root, TreeNode* node);

inline void RotateRight(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->left;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->right;
    pivot->right = node;
    node->SetParent(pivot);
    node->left = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->right == node)
        above->right = pivot;
    else
        above->left = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a right child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_ModelLoader_5(TreeNode** root, TreeNode** node, TreeNode** parent)
{
    bool done = false;
    TreeNode* sibling = (*parent)->left;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateRight(root, *parent);
        sibling = (*parent)->left;
    }
    TreeNode* outer = sibling->left;
    TreeNode* inner = sibling->right;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_ModelLoader_2(root, sibling);
            sibling = (*parent)->left;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->left)
            sibling->left->SetBlack();
        BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_ModelLoader_5(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_ModelLoader_5

// @f4 0x1400e81c0
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_ModelLoader_6 {
struct TreeNode {
    void* field_00;
    void* field_08;
    TreeNode* left;
    TreeNode* right;
    TreeNode** root;
    uint64_t parentAndColor;

    TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~1ULL); }
    bool IsBlack() const { return (parentAndColor & 1) != 0; }
    bool IsRed() const { return (~parentAndColor & 1) != 0; }
    void SetBlack() { parentAndColor |= 1; }
    void SetRed() { parentAndColor &= ~1ULL; }
    void SetColor(bool black) { parentAndColor = black ? parentAndColor | 1 : parentAndColor & ~1ULL; }
    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uint64_t>(parent);
    }
};

extern void BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_ModelLoader_3(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_ModelLoader_6(TreeNode** root, TreeNode* node);

inline void RotateRight(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->left;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->right;
    pivot->right = node;
    node->SetParent(pivot);
    node->left = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->right == node)
        above->right = pivot;
    else
        above->left = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a right child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_ModelLoader_6(TreeNode** root, TreeNode** node, TreeNode** parent)
{
    bool done = false;
    TreeNode* sibling = (*parent)->left;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateRight(root, *parent);
        sibling = (*parent)->left;
    }
    TreeNode* outer = sibling->left;
    TreeNode* inner = sibling->right;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_ModelLoader_3(root, sibling);
            sibling = (*parent)->left;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->left)
            sibling->left->SetBlack();
        BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_ModelLoader_6(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_ModelLoader_6

// @f4 0x1400e8300
namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BSResource_StreamerTraits_RHandleType_ModelLoader {
struct RbNode {
    void* m_key;            // 0x00
    void* m_value;          // 0x08
    RbNode* m_left;         // 0x10
    RbNode* m_right;        // 0x18
    void* m_extra;          // 0x20
    union {
        unsigned __int64 m_parentColor;  // 0x28, parent pointer | colour
        RbNode* m_parent;
        unsigned char m_colorByte;
        struct {
            unsigned char m_color : 1;
        };
    };
};

struct RbTree {
    RbNode* m_root;         // 0x00
};

bool BSTIntrusiveRBTree_ResolveInsertUpwards_BSResource_StreamerTraits_RHandleType_ModelLoader(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_right;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_right) {
        RbNode* y = n->m_right;
        RbNode* middle = y->m_left;
        unsigned __int64 parent = n->m_parentColor;
        y->m_left = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_right = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_left == n)
            ((RbNode*)parent)->m_left = y;
        else
            ((RbNode*)parent)->m_right = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_left;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_right;
    l->m_right = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_left = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_right == node)
        ((RbNode*)parent2)->m_right = l;
    else
        ((RbNode*)parent2)->m_left = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}
}   // namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BSResource_StreamerTraits_RHandleType_ModelLoader

// @f4 0x1400e8450
namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BSResource_StreamerTraits_RHandleType_ModelLoader_2 {
struct RbNode {
    void* m_key;            // 0x00
    void* m_value;          // 0x08
    RbNode* m_left;         // 0x10
    RbNode* m_right;        // 0x18
    void* m_extra;          // 0x20
    union {
        unsigned __int64 m_parentColor;  // 0x28, parent pointer | colour
        RbNode* m_parent;
        unsigned char m_colorByte;
        struct {
            unsigned char m_color : 1;
        };
    };
};

struct RbTree {
    RbNode* m_root;         // 0x00
};

bool BSTIntrusiveRBTree_ResolveInsertUpwards_BSResource_StreamerTraits_RHandleType_ModelLoader_2(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_right;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_right) {
        RbNode* y = n->m_right;
        RbNode* middle = y->m_left;
        unsigned __int64 parent = n->m_parentColor;
        y->m_left = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_right = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_left == n)
            ((RbNode*)parent)->m_left = y;
        else
            ((RbNode*)parent)->m_right = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_left;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_right;
    l->m_right = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_left = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_right == node)
        ((RbNode*)parent2)->m_right = l;
    else
        ((RbNode*)parent2)->m_left = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}
}   // namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BSResource_StreamerTraits_RHandleType_ModelLoader_2

// @f4 0x1400e85a0
namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BSResource_StreamerTraits_RHandleType_ModelLoader_3 {
struct RbNode {
    void* m_key;            // 0x00
    void* m_value;          // 0x08
    RbNode* m_left;         // 0x10
    RbNode* m_right;        // 0x18
    void* m_extra;          // 0x20
    union {
        unsigned __int64 m_parentColor;  // 0x28, parent pointer | colour
        RbNode* m_parent;
        unsigned char m_colorByte;
        struct {
            unsigned char m_color : 1;
        };
    };
};

struct RbTree {
    RbNode* m_root;         // 0x00
};

bool BSTIntrusiveRBTree_ResolveInsertUpwards_BSResource_StreamerTraits_RHandleType_ModelLoader_3(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_right;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_right) {
        RbNode* y = n->m_right;
        RbNode* middle = y->m_left;
        unsigned __int64 parent = n->m_parentColor;
        y->m_left = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_right = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_left == n)
            ((RbNode*)parent)->m_left = y;
        else
            ((RbNode*)parent)->m_right = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_left;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_right;
    l->m_right = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_left = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_right == node)
        ((RbNode*)parent2)->m_right = l;
    else
        ((RbNode*)parent2)->m_left = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}
}   // namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BSResource_StreamerTraits_RHandleType_ModelLoader_3

// @f4 0x1400e86f0
namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BSResource_StreamerTraits_RHandleType_ModelLoader_4 {
struct RbNode {
    void* m_key;            // 0x00
    void* m_value;          // 0x08
    RbNode* m_left;         // 0x10
    RbNode* m_right;        // 0x18
    void* m_extra;          // 0x20
    union {
        unsigned __int64 m_parentColor;  // 0x28, parent pointer | colour
        RbNode* m_parent;
        unsigned char m_colorByte;
        struct {
            unsigned char m_color : 1;
        };
    };
};

struct RbTree {
    RbNode* m_root;         // 0x00
};

bool BSTIntrusiveRBTree_ResolveInsertUpwards_BSResource_StreamerTraits_RHandleType_ModelLoader_4(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_left;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_left) {
        RbNode* y = n->m_left;
        RbNode* middle = y->m_right;
        unsigned __int64 parent = n->m_parentColor;
        y->m_right = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_left = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_right == n)
            ((RbNode*)parent)->m_right = y;
        else
            ((RbNode*)parent)->m_left = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_right;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_left;
    l->m_left = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_right = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_left == node)
        ((RbNode*)parent2)->m_left = l;
    else
        ((RbNode*)parent2)->m_right = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}
}   // namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BSResource_StreamerTraits_RHandleType_ModelLoader_4

// @f4 0x1400e8840
namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BSResource_StreamerTraits_RHandleType_ModelLoader_5 {
struct RbNode {
    void* m_key;            // 0x00
    void* m_value;          // 0x08
    RbNode* m_left;         // 0x10
    RbNode* m_right;        // 0x18
    void* m_extra;          // 0x20
    union {
        unsigned __int64 m_parentColor;  // 0x28, parent pointer | colour
        RbNode* m_parent;
        unsigned char m_colorByte;
        struct {
            unsigned char m_color : 1;
        };
    };
};

struct RbTree {
    RbNode* m_root;         // 0x00
};

bool BSTIntrusiveRBTree_ResolveInsertUpwards_BSResource_StreamerTraits_RHandleType_ModelLoader_5(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_left;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_left) {
        RbNode* y = n->m_left;
        RbNode* middle = y->m_right;
        unsigned __int64 parent = n->m_parentColor;
        y->m_right = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_left = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_right == n)
            ((RbNode*)parent)->m_right = y;
        else
            ((RbNode*)parent)->m_left = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_right;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_left;
    l->m_left = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_right = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_left == node)
        ((RbNode*)parent2)->m_left = l;
    else
        ((RbNode*)parent2)->m_right = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}
}   // namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BSResource_StreamerTraits_RHandleType_ModelLoader_5

// @f4 0x1400e8990
namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BSResource_StreamerTraits_RHandleType_ModelLoader_6 {
struct RbNode {
    void* m_key;            // 0x00
    void* m_value;          // 0x08
    RbNode* m_left;         // 0x10
    RbNode* m_right;        // 0x18
    void* m_extra;          // 0x20
    union {
        unsigned __int64 m_parentColor;  // 0x28, parent pointer | colour
        RbNode* m_parent;
        unsigned char m_colorByte;
        struct {
            unsigned char m_color : 1;
        };
    };
};

struct RbTree {
    RbNode* m_root;         // 0x00
};

bool BSTIntrusiveRBTree_ResolveInsertUpwards_BSResource_StreamerTraits_RHandleType_ModelLoader_6(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_left;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_left) {
        RbNode* y = n->m_left;
        RbNode* middle = y->m_right;
        unsigned __int64 parent = n->m_parentColor;
        y->m_right = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_left = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_right == n)
            ((RbNode*)parent)->m_right = y;
        else
            ((RbNode*)parent)->m_left = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_right;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_left;
    l->m_left = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_right = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_left == node)
        ((RbNode*)parent2)->m_left = l;
    else
        ((RbNode*)parent2)->m_right = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}
}   // namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BSResource_StreamerTraits_RHandleType_ModelLoader_6

// @f4 0x1400e8ae0
namespace ns_BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_ModelLoader {
struct TaggedTreeNode {
    uintptr_t unknown00;
    uintptr_t unknown08;
    TaggedTreeNode* left;
    TaggedTreeNode* right;
    uintptr_t unknown20;
    uintptr_t parentAndColor;
};

// src: reasoned name from rotating the right child up while preserving the parent color bit.
void RotateTaggedTreeLeft(TaggedTreeNode*& root, TaggedTreeNode* node)
{
    const uintptr_t colorMask = 1;
    TaggedTreeNode* pivot = node->right;
    TaggedTreeNode* parent = reinterpret_cast<TaggedTreeNode*>(node->parentAndColor & ~colorMask);
    TaggedTreeNode* middle = pivot->left;

    pivot->left = node;
    node->parentAndColor &= colorMask;
    node->parentAndColor |= reinterpret_cast<uintptr_t>(pivot);
    node->right = middle;
    if (middle) {
        middle->parentAndColor &= colorMask;
        middle->parentAndColor |= reinterpret_cast<uintptr_t>(node);
    }

    if (!parent) {
        root = pivot;
    } else if (parent->left == node) {
        parent->left = pivot;
    } else {
        parent->right = pivot;
    }

    pivot->parentAndColor &= colorMask;
    pivot->parentAndColor |= reinterpret_cast<uintptr_t>(parent);
}
}   // namespace ns_BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_ModelLoader

// @f4 0x1400e8b50
namespace ns_BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_ModelLoader_2 {
struct TaggedTreeNode {
    uintptr_t unknown00;
    uintptr_t unknown08;
    TaggedTreeNode* left;
    TaggedTreeNode* right;
    uintptr_t unknown20;
    uintptr_t parentAndColor;
};

// src: reasoned name from rotating the right child up while preserving the parent color bit.
void RotateTaggedTreeLeft(TaggedTreeNode*& root, TaggedTreeNode* node)
{
    const uintptr_t colorMask = 1;
    TaggedTreeNode* pivot = node->right;
    TaggedTreeNode* parent = reinterpret_cast<TaggedTreeNode*>(node->parentAndColor & ~colorMask);
    TaggedTreeNode* middle = pivot->left;

    pivot->left = node;
    node->parentAndColor &= colorMask;
    node->parentAndColor |= reinterpret_cast<uintptr_t>(pivot);
    node->right = middle;
    if (middle) {
        middle->parentAndColor &= colorMask;
        middle->parentAndColor |= reinterpret_cast<uintptr_t>(node);
    }

    if (!parent) {
        root = pivot;
    } else if (parent->left == node) {
        parent->left = pivot;
    } else {
        parent->right = pivot;
    }

    pivot->parentAndColor &= colorMask;
    pivot->parentAndColor |= reinterpret_cast<uintptr_t>(parent);
}
}   // namespace ns_BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_ModelLoader_2

// @f4 0x1400e8bc0
namespace ns_BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_ModelLoader_3 {
struct TaggedTreeNode {
    uintptr_t unknown00;
    uintptr_t unknown08;
    TaggedTreeNode* left;
    TaggedTreeNode* right;
    uintptr_t unknown20;
    uintptr_t parentAndColor;
};

// src: reasoned name from rotating the right child up while preserving the parent color bit.
void RotateTaggedTreeLeft(TaggedTreeNode*& root, TaggedTreeNode* node)
{
    const uintptr_t colorMask = 1;
    TaggedTreeNode* pivot = node->right;
    TaggedTreeNode* parent = reinterpret_cast<TaggedTreeNode*>(node->parentAndColor & ~colorMask);
    TaggedTreeNode* middle = pivot->left;

    pivot->left = node;
    node->parentAndColor &= colorMask;
    node->parentAndColor |= reinterpret_cast<uintptr_t>(pivot);
    node->right = middle;
    if (middle) {
        middle->parentAndColor &= colorMask;
        middle->parentAndColor |= reinterpret_cast<uintptr_t>(node);
    }

    if (!parent) {
        root = pivot;
    } else if (parent->left == node) {
        parent->left = pivot;
    } else {
        parent->right = pivot;
    }

    pivot->parentAndColor &= colorMask;
    pivot->parentAndColor |= reinterpret_cast<uintptr_t>(parent);
}
}   // namespace ns_BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_ModelLoader_3

// @f4 0x1400e8c30
namespace ns_BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_ModelLoader_4 {
struct TreeNode
{
    void* key;
    void* value;
    TreeNode* left;
    TreeNode* right;
    size_t subtreeSize;
    uintptr_t parentAndColor;

    TreeNode* Parent() const
    {
        return reinterpret_cast<TreeNode*>(parentAndColor & ~uintptr_t(1));
    }

    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uintptr_t>(parent);
    }
};

struct Tree
{
    TreeNode* root;
    void BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_ModelLoader_4(TreeNode* node);
};

void Tree::BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_ModelLoader_4(TreeNode* node)
{
    TreeNode* pivot = node->left;
    TreeNode* parent = node->Parent();
    TreeNode* moved = pivot->right;
    pivot->right = node;
    node->SetParent(pivot);
    node->left = moved;
    if (moved)
        moved->SetParent(node);

    if (!parent)
        root = pivot;
    else if (parent->right == node)
        parent->right = pivot;
    else
        parent->left = pivot;

    pivot->SetParent(parent);
}
}   // namespace ns_BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_ModelLoader_4

// @f4 0x1400e8ca0
namespace ns_BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_ModelLoader_5 {
struct TreeNode
{
    void* key;
    void* value;
    TreeNode* left;
    TreeNode* right;
    size_t subtreeSize;
    uintptr_t parentAndColor;

    TreeNode* Parent() const
    {
        return reinterpret_cast<TreeNode*>(parentAndColor & ~uintptr_t(1));
    }

    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uintptr_t>(parent);
    }
};

struct Tree
{
    TreeNode* root;
    void BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_ModelLoader_5(TreeNode* node);
};

void Tree::BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_ModelLoader_5(TreeNode* node)
{
    TreeNode* pivot = node->left;
    TreeNode* parent = node->Parent();
    TreeNode* moved = pivot->right;
    pivot->right = node;
    node->SetParent(pivot);
    node->left = moved;
    if (moved)
        moved->SetParent(node);

    if (!parent)
        root = pivot;
    else if (parent->right == node)
        parent->right = pivot;
    else
        parent->left = pivot;

    pivot->SetParent(parent);
}
}   // namespace ns_BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_ModelLoader_5

// @f4 0x1400e8d10
namespace ns_BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_ModelLoader_6 {
// src: reasoned name from the left child taking its parent's place.
void RotateTreeRight(uint64_t** root, uint64_t* node)
{
    uint64_t* pivot = reinterpret_cast<uint64_t*>(node[2]);
    uint64_t parentBits = node[5];
    uint64_t middle = pivot[3];

    pivot[3] = reinterpret_cast<uint64_t>(node);
    node[5] &= 1;
    node[5] |= reinterpret_cast<uint64_t>(pivot);

    parentBits &= ~uint64_t(1);
    node[2] = middle;
    if (middle) {
        uint64_t* child = reinterpret_cast<uint64_t*>(middle);
        child[5] &= 1;
        child[5] |= reinterpret_cast<uint64_t>(node);
    }

    uint64_t* parent = reinterpret_cast<uint64_t*>(parentBits);
    if (!parent) {
        *root = pivot;
    } else if (parent[3] == reinterpret_cast<uint64_t>(node)) {
        parent[3] = reinterpret_cast<uint64_t>(pivot);
    } else {
        parent[2] = reinterpret_cast<uint64_t>(pivot);
    }

    pivot[5] &= 1;
    pivot[5] |= parentBits;
}
}   // namespace ns_BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_ModelLoader_6

// @f4 0x1400e8d80
namespace ns_BSTScatterTableKernel_SetAt_ModelLoader {
struct QueuedRefObj {
    virtual ~QueuedRefObj();
    uint8_t unk08[0x28];
    volatile long refCount;
};

struct NiPtr {
    QueuedRefObj* ptr;

    __forceinline NiPtr& operator=(const NiPtr& other) {
        QueuedRefObj* old = ptr;
        QueuedRefObj* p = other.ptr;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && (_InterlockedExchangeAdd(&old->refCount, -1) - 1) == 0) {
                delete old;
            }
        }
        return *this;
    }

    NiPtr(const NiPtr& other) : ptr(other.ptr) {
        QueuedRefObj* p = other.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
};

struct ScatterEntry {
    uint32_t key;
    NiPtr value;
    ScatterEntry* next;

    ScatterEntry(const uint32_t& newKey, const NiPtr& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_QueuedReference(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const NiPtr* value);
};

// src: PC_PDB_2019 0x1400e8d80
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const NiPtr* value) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_QueuedReference(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_ModelLoader

// @f4 0x1400e8f50
namespace ns_BSTScatterTableBase_SetAtImpl_ModelLoader {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_ModelLoader(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_QueuedReference(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_ModelLoader(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_ModelLoader(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_QueuedReference(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_ModelLoader

// @f4 0x1400e9100
namespace ns_BSResource_REntryCache_TryRelease_ModelDB {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

template <class T>
class BSTAtomicValue
{
public:
    T CAS(T aNewValue, T aCompareValue)
    {
        return _InterlockedCompareExchange((long*)&Value, aNewValue, aCompareValue);
    }
    void AtomicSet(T aValue) { _InterlockedExchange((long*)&Value, aValue); }

    T Value;
};

class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}
    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

extern unsigned char BSResource_REntryCache_deadbeef_ModelDB[4];

namespace BGSCombinedCellGeometryDB
{
    namespace ModelDB
    {
        struct DBTraits;
        struct StorageType;
    }
}

namespace BSResource
{
    enum ResourceState
    {
        RS_NON_EXISTENT = 0,
        RS_SEARCHING = 0x10000000,
        RS_LOADING = 0x20000000,
        RS_AVAILABLE = 0x30000000,
        RS_RELEASING = 0x40000000,
        RS_FAILED = 0x50000000,
        RS_NOT_SEEN = 0x60000000,
        RS_DESTROYING = 0x70000000,
        RS_MASK = 0x70000000
    };

    enum EntryCacheTryReleaseResult
    {
        ECTRR_SUCCESS = 0,
        ECTRR_NO_LOCK = 1,
        ECTRR_NO_RELEASE = 2,
        ECTRR_NOT_FOUND = 3
    };

    struct FileID
    {
        unsigned int uiFile;
        unsigned int uiExt;
    };

    struct ID : public FileID
    {
        unsigned int uiDir;
    };

    struct EntryBase
    {
        unsigned int CASCtrl(unsigned int auiNewValue, unsigned int auiCompareValue)
        {
            return Ctrl.CAS(auiNewValue, auiCompareValue);
        }
        const ID& QNameID() const { return NameID; }

        ID NameID;
        BSTAtomicValue<volatile unsigned int> Ctrl;
        uint8_t unknown010[0x8];
    };

    template <class T, class Args>
    class Entry : public EntryBase
    {
    public:
        const T& QData() const { return Data; }

        Entry* pNext;
        T Data;
        unsigned int UserFlags;
    };

    struct DAP;

    template <class Traits>
    class EntryDB;

    template <class Traits, class Database>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class T, class Args, class Policy, unsigned int Count>
    struct EntryCacheTraits;

    template <class Traits>
    class REntryCache;

    typedef Entry<BGSCombinedCellGeometryDB::ModelDB::StorageType*,
                  EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits, EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> >::CArgs>
        ModelEntry;

    typedef EntryCacheTraits<BGSCombinedCellGeometryDB::ModelDB::StorageType*,
                             EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits, EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> >::CArgs,
                             DAP, 64>
        ModelCacheTraits;

    template <>
    class REntryCache<ModelCacheTraits>
    {
    public:
        static const unsigned int WRITE_MARK = 0x80000000;

        template <class IsReleasable>
        EntryCacheTryReleaseResult BSResource_REntryCache_TryRelease_BGSCombinedCellGeometryDB(ModelEntry* apEntry, IsReleasable& arIsReleasable, bool abWaitLock);

    private:
        static ModelEntry* QTombstone()
        {
            return reinterpret_cast<ModelEntry*>(BSResource_REntryCache_deadbeef_ModelDB);
        }
        void ReleaseWriteCtrl()
        {
            _mm_mfence();
            Ctrl.AtomicSet(0);
        }

        BSTAtomicValue<volatile unsigned int> Ctrl;
        ModelEntry** ppTable;
        unsigned int TableSize;
        unsigned int TombstoneCount;
        unsigned int Active;
        unsigned int MaxActive;
        unsigned int Misses;
        uint8_t unknown024[0x5C];
    };

    typedef REntryCache<ModelCacheTraits> ModelCache;

    typedef bool ModelIsReleasable(const ID& arID, BGSCombinedCellGeometryDB::ModelDB::StorageType* const& arData);
}

namespace BSResource
{
    template <>
    EntryCacheTryReleaseResult ModelCache::BSResource_REntryCache_TryRelease_BGSCombinedCellGeometryDB<ModelIsReleasable>(ModelEntry* apEntry,
                                                                              ModelIsReleasable& arIsReleasable,
                                                                              bool abWaitLock)
    {
        EntryCacheTryReleaseResult result = ECTRR_NO_LOCK;
        BSSafeSleep sleeper;
        bool retry = abWaitLock;
        do
        {
            if (Ctrl.CAS(WRITE_MARK, 0) == 0)
            {
                _mm_mfence();
                result = ECTRR_NO_RELEASE;
                if (arIsReleasable(apEntry->QNameID(), apEntry->QData()) && apEntry->CASCtrl(RS_DESTROYING, RS_RELEASING) == RS_RELEASING)
                {
                    unsigned int count = TableSize;
                    unsigned int mask = TableSize - 1;
                    unsigned int index = apEntry->QNameID().uiFile & mask;
                    result = ECTRR_NOT_FOUND;
                    do
                    {
                        ModelEntry* pEntry = ppTable[index];
                        if (pEntry == apEntry)
                        {
                            ppTable[index] = QTombstone();
                            ++TombstoneCount;
                            --Active;
                            result = ECTRR_SUCCESS;
                            break;
                        }
                        if (!pEntry)
                            count = 1;
                        else
                            index = (index * 5 + 1) & mask;
                    } while (--count != 0);
                }
                ReleaseWriteCtrl();
                retry = false;
            }
            else if (retry)
            {
                sleeper.Sleep();
            }
        } while (retry);
        return result;
    }
}
}   // namespace ns_BSResource_REntryCache_TryRelease_ModelDB

// @f4 0x1400e9220
namespace ns_BSResource_REntryCache_TryRelease_CoordData {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

template <class T>
class BSTAtomicValue
{
public:
    T CAS(T aNewValue, T aCompareValue)
    {
        return _InterlockedCompareExchange((long*)&Value, aNewValue, aCompareValue);
    }
    void AtomicSet(T aValue) { _InterlockedExchange((long*)&Value, aValue); }

    T Value;
};

class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}
    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

extern unsigned char BSResource_REntryCache_deadbeef_CoordData[4];

namespace BSFaceGenDB
{
    namespace FG
    {
        struct CoordData;
    }
}

namespace BSResource
{
    enum ResourceState
    {
        RS_NON_EXISTENT = 0,
        RS_SEARCHING = 0x10000000,
        RS_LOADING = 0x20000000,
        RS_AVAILABLE = 0x30000000,
        RS_RELEASING = 0x40000000,
        RS_FAILED = 0x50000000,
        RS_NOT_SEEN = 0x60000000,
        RS_DESTROYING = 0x70000000,
        RS_MASK = 0x70000000
    };

    enum EntryCacheTryReleaseResult
    {
        ECTRR_SUCCESS = 0,
        ECTRR_NO_LOCK = 1,
        ECTRR_NO_RELEASE = 2,
        ECTRR_NOT_FOUND = 3
    };

    struct FileID
    {
        unsigned int uiFile;
        unsigned int uiExt;
    };

    struct ID : public FileID
    {
        unsigned int uiDir;
    };

    struct EntryBase
    {
        unsigned int CASCtrl(unsigned int auiNewValue, unsigned int auiCompareValue)
        {
            return Ctrl.CAS(auiNewValue, auiCompareValue);
        }
        const ID& QNameID() const { return NameID; }

        ID NameID;
        BSTAtomicValue<volatile unsigned int> Ctrl;
        uint8_t unknown010[0x8];
    };

    template <class T, class Args>
    class Entry : public EntryBase
    {
    public:
        const T& QData() const { return Data; }

        Entry* pNext;
        T Data;
        unsigned int UserFlags;
    };

    struct DAP;

    template <class Traits>
    class EntryDB;

    template <class Traits, class Database>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class T, class Args, class Policy, unsigned int Count>
    struct EntryCacheTraits;

    template <class Traits>
    class REntryCache;

    typedef Entry<BSFaceGenDB::FG::CoordData*, void> CoordDataEntry;

    typedef EntryCacheTraits<BSFaceGenDB::FG::CoordData*, void, DAP, 64> CoordDataCacheTraits;

    typedef bool CoordDataIsReleasable(const ID& arID, BSFaceGenDB::FG::CoordData* const& arData);

    template <>
    class REntryCache<CoordDataCacheTraits>
    {
    public:
        static const unsigned int WRITE_MARK = 0x80000000;

        EntryCacheTryReleaseResult TryRelease(CoordDataEntry* apEntry, CoordDataIsReleasable& arIsReleasable, bool abWaitLock);

    private:
        static CoordDataEntry* QTombstone()
        {
            return reinterpret_cast<CoordDataEntry*>(BSResource_REntryCache_deadbeef_CoordData);
        }
        void ReleaseWriteCtrl()
        {
            _mm_mfence();
            Ctrl.AtomicSet(0);
        }

        BSTAtomicValue<volatile unsigned int> Ctrl;
        CoordDataEntry** ppTable;
        unsigned int TableSize;
        unsigned int TombstoneCount;
        unsigned int Active;
        unsigned int MaxActive;
        unsigned int Misses;
        uint8_t unknown024[0x5C];
    };

    typedef REntryCache<CoordDataCacheTraits> CoordDataCache;
}

using namespace BSResource;

EntryCacheTryReleaseResult CoordDataCache::TryRelease(CoordDataEntry* apEntry,
                                                         CoordDataIsReleasable& arIsReleasable,
                                                         bool abWaitLock)
{
    EntryCacheTryReleaseResult result = ECTRR_NO_LOCK;
    BSSafeSleep sleeper;
    bool retry = abWaitLock;
    do
    {
        if (Ctrl.CAS(WRITE_MARK, 0) == 0)
        {
            _mm_mfence();
            result = ECTRR_NO_RELEASE;
            if (arIsReleasable(apEntry->QNameID(), apEntry->QData()) && apEntry->CASCtrl(RS_DESTROYING, RS_RELEASING) == RS_RELEASING)
            {
                unsigned int count = TableSize;
                unsigned int mask = TableSize - 1;
                unsigned int index = apEntry->QNameID().uiFile & mask;
                result = ECTRR_NOT_FOUND;
                do
                {
                    CoordDataEntry* pEntry = ppTable[index];
                    if (pEntry == apEntry)
                    {
                        ppTable[index] = QTombstone();
                        ++TombstoneCount;
                        --Active;
                        result = ECTRR_SUCCESS;
                        break;
                    }
                    if (!pEntry)
                        count = 1;
                    else
                        index = (index * 5 + 1) & mask;
                } while (--count != 0);
            }
            ReleaseWriteCtrl();
            retry = false;
        }
        else if (retry)
        {
            sleeper.Sleep();
        }
    } while (retry);
    return result;
}
}   // namespace ns_BSResource_REntryCache_TryRelease_CoordData

// @f4 0x1400e9340
namespace ns_BSResource_REntryCache_TryRelease_TRI {
// src: PC_PDB_2019 0x1400e9340 (function name, parameter names)
// src: PDB 1.10.155 (class, member, method and enumerator names, layouts)

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (member, CAS, AtomicSet)
template <class T>
class BSTAtomicValue
{
public:
    T CAS(T aNewValue, T aCompareValue)
    {
        return _InterlockedCompareExchange((long*)&Value, aNewValue, aCompareValue);
    }
    void AtomicSet(T aValue) { _InterlockedExchange((long*)&Value, aValue); }

    T Value;
};

// src: PDB 1.10.155 (member, the constructor, Sleep)
class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}
    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

extern unsigned char BSResource_REntryCache_deadbeef_TRI[4];

namespace BSFaceGenDB
{
    namespace TRI { class TriData; struct DBTraits; }
}

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy>
class BSTSmartPointer { T* pointer; };
typedef BSTSmartPointer<BSFaceGenDB::TRI::TriData, BSTSmartPointerIntrusiveRefCount> TriDataPtr;

namespace BSResource
{
    // src: PDB 1.10.155 (enumerators)
    enum ResourceState
    {
        RS_NON_EXISTENT = 0,
        RS_SEARCHING = 0x10000000,
        RS_LOADING = 0x20000000,
        RS_AVAILABLE = 0x30000000,
        RS_RELEASING = 0x40000000,
        RS_FAILED = 0x50000000,
        RS_NOT_SEEN = 0x60000000,
        RS_DESTROYING = 0x70000000,
        RS_MASK = 0x70000000
    };

    // src: PDB 1.10.155 (enumerators)
    enum EntryCacheTryReleaseResult
    {
        ECTRR_SUCCESS = 0,
        ECTRR_NO_LOCK = 1,
        ECTRR_NO_RELEASE = 2,
        ECTRR_NOT_FOUND = 3
    };

    // src: PDB 1.10.155 (members)
    struct FileID
    {
        unsigned int uiFile;
        unsigned int uiExt;
    };

    // src: PDB 1.10.155 (member)
    struct ID : public FileID
    {
        unsigned int uiDir;
    };

    // src: PDB 1.10.155 (members, CASCtrl, QNameID)
    struct EntryBase
    {
        unsigned int CASCtrl(unsigned int auiNewValue, unsigned int auiCompareValue)
        {
            return Ctrl.CAS(auiNewValue, auiCompareValue);
        }
        const ID& QNameID() const { return NameID; }

        ID NameID;
        BSTAtomicValue<volatile unsigned int> Ctrl;  // 0C
        uint8_t unknown010[0x8];
    };

    // src: PDB 1.10.155 (members, QData)
    template <class T, class Args>
    class Entry : public EntryBase
    {
    public:
        const T& QData() const { return Data; }

        Entry* pNext;  // 18
        T Data;        // 20
        unsigned int UserFlags;
    };

    struct DAP;

    template <class Traits>
    class EntryDB;

    template <class Traits, class Database>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class T, class Args, class Policy, unsigned int Count>
    struct EntryCacheTraits;

    template <class Traits>
    class REntryCache;

    typedef Entry<TriDataPtr,
                  EntryDBTraits<BSFaceGenDB::TRI::DBTraits, EntryDB<BSFaceGenDB::TRI::DBTraits> >::CArgs>
        TriDataEntry;

    typedef EntryCacheTraits<TriDataPtr,
                             EntryDBTraits<BSFaceGenDB::TRI::DBTraits, EntryDB<BSFaceGenDB::TRI::DBTraits> >::CArgs,
                             DAP, 64>
        TriDataCacheTraits;

    // src: PDB 1.10.155 (WRITE_MARK, members, QTombstone, ReleaseWriteCtrl, TryRelease)
    template <>
    class REntryCache<TriDataCacheTraits>
    {
    public:
        static const unsigned int WRITE_MARK = 0x80000000;

        template <class IsReleasable>
        EntryCacheTryReleaseResult TryRelease(TriDataEntry* apEntry, IsReleasable& arIsReleasable, bool abWaitLock);

    private:
        static TriDataEntry* QTombstone()
        {
            // The function-local static deadbeef (four bytes, DE AD BE EF), read through its placeholder because the
            // checker cannot bind it. src: PDB 1.10.155 (the static's name)
            return reinterpret_cast<TriDataEntry*>(BSResource_REntryCache_deadbeef_TRI);
        }
        void ReleaseWriteCtrl()
        {
            _mm_mfence();
            Ctrl.AtomicSet(0);
        }

        BSTAtomicValue<volatile unsigned int> Ctrl;
        TriDataEntry** ppTable;
        unsigned int TableSize;
        unsigned int TombstoneCount;
        unsigned int Active;
        unsigned int MaxActive;
        unsigned int Misses;
        uint8_t unknown024[0x5C];
    };

    typedef REntryCache<TriDataCacheTraits> TriDataCache;

    typedef bool TriDataIsReleasable(const ID& arID, TriDataPtr const& arData);
}

namespace BSResource
{
    // src: PC_PDB_2019 0x1400e9340
    template <>
    EntryCacheTryReleaseResult TriDataCache::TryRelease<TriDataIsReleasable>(TriDataEntry* apEntry,
                                                                                TriDataIsReleasable& arIsReleasable,
                                                                                bool abWaitLock)
    {
        EntryCacheTryReleaseResult result = ECTRR_NO_LOCK;
        BSSafeSleep sleeper;
        bool retry = abWaitLock;
        do
        {
            if (Ctrl.CAS(WRITE_MARK, 0) == 0)
            {
                _mm_mfence();
                result = ECTRR_NO_RELEASE;
                if (arIsReleasable(apEntry->QNameID(), apEntry->QData()) && apEntry->CASCtrl(RS_DESTROYING, RS_RELEASING) == RS_RELEASING)
                {
                unsigned int count = TableSize;
                unsigned int mask = TableSize - 1;
                unsigned int index = apEntry->QNameID().uiFile & mask;
                result = ECTRR_NOT_FOUND;
                do
                {
                    TriDataEntry* pEntry = ppTable[index];
                    if (pEntry == apEntry)
                    {
                        ppTable[index] = QTombstone();
                        ++TombstoneCount;
                        --Active;
                        result = ECTRR_SUCCESS;
                        break;
                    }
                    if (!pEntry)
                        count = 1;
                    else
                        index = (index * 5 + 1) & mask;
                } while (--count != 0);
                }
                ReleaseWriteCtrl();
                retry = false;
            }
            else if (retry)
            {
                sleeper.Sleep();
            }
        } while (retry);
        return result;
    }
}
}   // namespace ns_BSResource_REntryCache_TryRelease_TRI

// @f4 0x1400e9460
namespace ns_BSResource_REntryCache_TryRelease_NiNode {
// src: PC_PDB_2019 0x1400e9460 (function name, parameter names)
// src: PDB 1.10.155 (class, member, method and enumerator names, layouts)

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (member, CAS, AtomicSet)
template <class T>
class BSTAtomicValue
{
public:
    T CAS(T aNewValue, T aCompareValue)
    {
        return _InterlockedCompareExchange((long*)&Value, aNewValue, aCompareValue);
    }
    void AtomicSet(T aValue) { _InterlockedExchange((long*)&Value, aValue); }

    T Value;
};

// src: PDB 1.10.155 (member, the constructor, Sleep)
class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}
    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

extern unsigned char BSResource_REntryCache_deadbeef_NiNode[4];

class NiNode;
template <class T> class NiPointer { T* m_pObject; };

namespace BSModelDB
{
    struct DBTraits;
}

namespace BSResource
{
    // src: PDB 1.10.155 (enumerators)
    enum ResourceState
    {
        RS_NON_EXISTENT = 0,
        RS_SEARCHING = 0x10000000,
        RS_LOADING = 0x20000000,
        RS_AVAILABLE = 0x30000000,
        RS_RELEASING = 0x40000000,
        RS_FAILED = 0x50000000,
        RS_NOT_SEEN = 0x60000000,
        RS_DESTROYING = 0x70000000,
        RS_MASK = 0x70000000
    };

    // src: PDB 1.10.155 (enumerators)
    enum EntryCacheTryReleaseResult
    {
        ECTRR_SUCCESS = 0,
        ECTRR_NO_LOCK = 1,
        ECTRR_NO_RELEASE = 2,
        ECTRR_NOT_FOUND = 3
    };

    // src: PDB 1.10.155 (members)
    struct FileID
    {
        unsigned int uiFile;
        unsigned int uiExt;
    };

    // src: PDB 1.10.155 (member)
    struct ID : public FileID
    {
        unsigned int uiDir;
    };

    // src: PDB 1.10.155 (members, CASCtrl, QNameID)
    struct EntryBase
    {
        unsigned int CASCtrl(unsigned int auiNewValue, unsigned int auiCompareValue)
        {
            return Ctrl.CAS(auiNewValue, auiCompareValue);
        }
        const ID& QNameID() const { return NameID; }

        ID NameID;
        BSTAtomicValue<volatile unsigned int> Ctrl;  // 0C
        uint8_t unknown010[0x8];
    };

    // src: PDB 1.10.155 (members, QData)
    template <class T, class Args>
    class Entry : public EntryBase
    {
    public:
        const T& QData() const { return Data; }

        Entry* pNext;  // 18
        T Data;        // 20
        unsigned int UserFlags;
    };

    struct DAP;

    template <class Traits>
    class EntryDB;

    template <class Traits, class Database>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class T, class Args, class Policy, unsigned int Count>
    struct EntryCacheTraits;

    template <class Traits>
    class REntryCache;

    typedef Entry<NiPointer<NiNode>,
                  EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> >::CArgs>
        ModelEntry;

    typedef EntryCacheTraits<NiPointer<NiNode>,
                             EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> >::CArgs,
                             DAP, 64>
        ModelCacheTraits;

    // src: PDB 1.10.155 (WRITE_MARK, members, QTombstone, ReleaseWriteCtrl, TryRelease)
    template <>
    class REntryCache<ModelCacheTraits>
    {
    public:
        static const unsigned int WRITE_MARK = 0x80000000;

        template <class IsReleasable>
        EntryCacheTryReleaseResult TryRelease(ModelEntry* apEntry, IsReleasable& arIsReleasable, bool abWaitLock);

    private:
        static ModelEntry* QTombstone()
        {
            // The function-local static deadbeef (four bytes, DE AD BE EF), read through its placeholder because the
            // checker cannot bind it. src: PDB 1.10.155 (the static's name)
            return reinterpret_cast<ModelEntry*>(BSResource_REntryCache_deadbeef_NiNode);
        }
        void ReleaseWriteCtrl()
        {
            _mm_mfence();
            Ctrl.AtomicSet(0);
        }

        BSTAtomicValue<volatile unsigned int> Ctrl;
        ModelEntry** ppTable;
        unsigned int TableSize;
        unsigned int TombstoneCount;
        unsigned int Active;
        unsigned int MaxActive;
        unsigned int Misses;
        uint8_t unknown024[0x5C];
    };

    typedef REntryCache<ModelCacheTraits> ModelCache;

    typedef bool ModelIsReleasable(const ID& arID, NiPointer<NiNode> const& arData);
}

namespace BSResource
{
    // src: PC_PDB_2019 0x1400e9460
    template <>
    EntryCacheTryReleaseResult ModelCache::TryRelease<ModelIsReleasable>(ModelEntry* apEntry,
                                                                                ModelIsReleasable& arIsReleasable,
                                                                                bool abWaitLock)
    {
        EntryCacheTryReleaseResult result = ECTRR_NO_LOCK;
        BSSafeSleep sleeper;
        bool retry = abWaitLock;
        do
        {
            if (Ctrl.CAS(WRITE_MARK, 0) == 0)
            {
                _mm_mfence();
                result = ECTRR_NO_RELEASE;
                if (arIsReleasable(apEntry->QNameID(), apEntry->QData()) && apEntry->CASCtrl(RS_DESTROYING, RS_RELEASING) == RS_RELEASING)
                {
                unsigned int count = TableSize;
                unsigned int mask = TableSize - 1;
                unsigned int index = apEntry->QNameID().uiFile & mask;
                result = ECTRR_NOT_FOUND;
                do
                {
                    ModelEntry* pEntry = ppTable[index];
                    if (pEntry == apEntry)
                    {
                        ppTable[index] = QTombstone();
                        ++TombstoneCount;
                        --Active;
                        result = ECTRR_SUCCESS;
                        break;
                    }
                    if (!pEntry)
                        count = 1;
                    else
                        index = (index * 5 + 1) & mask;
                } while (--count != 0);
                }
                ReleaseWriteCtrl();
                retry = false;
            }
            else if (retry)
            {
                sleeper.Sleep();
            }
        } while (retry);
        return result;
    }
}
}   // namespace ns_BSResource_REntryCache_TryRelease_NiNode

// @f4 0x1400e9700
namespace ns_BSTObjectArena_CancelRefData_BSTObjectArenaScrapAlloc_128_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_CancelRefData_BSTObjectArenaScrapAlloc_128_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_CancelRefData_BSTObjectArenaScrapAlloc_128_ctor

// @f4 0x1400e9740
namespace ns_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_ctor

// @f4 0x1400e9a50
namespace ns_BSFaceGenDB_TRI_DBTraits_ArgsType_ctor_ModelLoader {
// BSFaceGenDB::TRI::DBTraits::ArgsType::ArgsType — src: PC_PDB_2019 0x1400e9a50
struct ArgsType {
    void* WrinkleMapPath;
    unsigned int uiBaseVertexCount;
    bool bHair;
    bool bOverrideBaseVertexCount;
    bool bHasWrinkleData;
};

void BSFixedString_ctor(ArgsType* object);

ArgsType* BSFaceGenDB_TRI_DBTraits_ArgsType_ctor_ModelLoader(ArgsType* object) {
    BSFixedString_ctor(object);
    object->uiBaseVertexCount = 0;
    object->bHair = false;
    object->bOverrideBaseVertexCount = false;
    ArgsType* result = object;
    result->bHasWrinkleData = false;
    return result;
}
}   // namespace ns_BSFaceGenDB_TRI_DBTraits_ArgsType_ctor_ModelLoader

// @f4 0x1400e9a80
namespace ns_AttachDistant3DTask_ctor {
uint64_t IOTask_ctor(uint64_t, uint32_t, uint8_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

extern unsigned char AttachDistant3DTask_vftable[];

uint64_t AttachDistant3DTask_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    IOTask_ctor(arg1, 0, 1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x40) = arg2;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(AttachDistant3DTask_vftable);
    *reinterpret_cast<uint64_t*>(arg1 + 0x48) = arg3;
    if (arg3 == 0) {
        return arg1;
    }
    _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(arg3)->value);
    return arg1;
}
}   // namespace ns_AttachDistant3DTask_ctor

// @f4 0x1400e9ad0
namespace ns_BSEventFlag_ctor {
// src: reasoned — owns a named Windows event handle.
class WindowsEvent {
public:
    WindowsEvent(bool manualReset, bool initialState, const char* name);
    HANDLE handle;
};
WindowsEvent::WindowsEvent(bool manualReset, bool initialState, const char* name)
    : handle(CreateEventA(0, manualReset, initialState, name))
{}
}   // namespace ns_BSEventFlag_ctor

// @f4 0x1400e9b10
namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BSTextureDB_ModelLoader {
struct Member10
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned char u8;
	char pad09[0x7];
	Member10 k10;
};
void BSFixedString_ctor(void* apThis);

Object* BSResource_EntryDBTraits_CArgs_ctor_BSTextureDB_ModelLoader(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 1;
	BSFixedString_ctor(&apThis->k10);
	return apThis;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BSTextureDB_ModelLoader

// @f4 0x1400e9b40
namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BGSCombinedCellGeometryDB_ModelLoader {
extern void BGSCombinedCellGeometryDB_ModelDB_DBTraits_ArgsType_ctor(void* object);
extern void BSFixedString_ctor(void* lock);
// src: reasoned — initializes the object base and its embedded lock.
void* InitializeObjectAndEmbeddedLock(void* object)
{
    BGSCombinedCellGeometryDB_ModelDB_DBTraits_ArgsType_ctor(object);
    BSFixedString_ctor(static_cast<uint8_t*>(object) + 0x18);
    return object;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BGSCombinedCellGeometryDB_ModelLoader

// @f4 0x1400e9b60
namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BSFaceGenDB_ModelLoader {
extern "C" void BSFixedString_ctor(void* string);

struct Self
{
    uint8_t m_kString0[8]; // 0x00
    uint8_t m_b08;         // 0x08
    uint8_t m_b09;         // 0x09
    uint8_t m_b0a;         // 0x0a
    uint8_t m_b0b;         // 0x0b
    uint8_t m_b0c;         // 0x0c
    uint8_t m_b0d;         // 0x0d
    uint8_t m_b0e;         // 0x0e
    uint8_t m_auGap0f[1];
    uint8_t m_kString10[8];
};

Self* BSResource_EntryDBTraits_CArgs_ctor_BSFaceGenDB_ModelLoader(Self* self)
{
    BSFixedString_ctor(self);
    self->m_b08 = 0;
    self->m_b09 = 0;
    self->m_b0a = 0;
    self->m_b0b = 0;
    self->m_b0c = 0;
    self->m_b0d = 0;
    self->m_b0e = 0;
    BSFixedString_ctor(self->m_kString10);
    return self;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BSFaceGenDB_ModelLoader

// @f4 0x1400e9d50
namespace ns_BSTextureDB_QueuedHandlesWithCallback_ctor {
struct Object
{
	void** pVtable;
	char pad08[0x58];
	void** pVtable60;
	char pad68[0x68];
	unsigned __int64 ud0;
	unsigned __int64 ud8;
};
extern void* BSTextureDB_QueuedHandlesWithCallback_vftable_QueuedFile[];
void BSTextureDB_QueuedHandles_ctor(Object* apThis);
extern void* BSTextureDB_QueuedHandlesWithCallback_vftable_BSResource[];

Object* BSTextureDB_QueuedHandlesWithCallback_ctor(Object* apThis)
{
	BSTextureDB_QueuedHandles_ctor(apThis);
	apThis->pVtable = BSTextureDB_QueuedHandlesWithCallback_vftable_QueuedFile;
	apThis->pVtable60 = BSTextureDB_QueuedHandlesWithCallback_vftable_BSResource;
	apThis->ud0 = 0;
	apThis->ud8 = 0;
	return apThis;
}
}   // namespace ns_BSTextureDB_QueuedHandlesWithCallback_ctor

// @f4 0x1400e9d90
namespace ns_QueuedHead_ctor {
// A 32-bit object handle, copied when passed by value.
struct QueuedHead_Handle
{
    QueuedHead_Handle(const QueuedHead_Handle& other) : value(other.value) {}
    uint32_t value;
};

class QueuedHead;

// The QueuedReference-style base constructor (out of line).
void BSFaceGenPendingHeadData_ctor(QueuedHead* head, int unused, QueuedHead_Handle handle, bool a, bool b, bool c, uint32_t d, void* e);

// The intermediate base, holding the fields this class clears.
class QueuedHeadBase
{
public:
    QueuedHeadBase() {}
    virtual ~QueuedHeadBase() {}

    uint8_t  unk08[0x80];
    uint8_t  unk88; // 0x88
    uint8_t  unk89; // 0x89
};

// src: RTTI
class QueuedHead : public QueuedHeadBase
{
public:
    QueuedHead() { unk88 = 0; unk89 = 0; }
    virtual ~QueuedHead() {}

    QueuedHead* QueuedHead_ctor(const QueuedHead_Handle& handle, bool a, bool b, bool c, uint32_t d, void* e);
};

// Constructor: the base, then this class's vtable and the cleared word.
QueuedHead* QueuedHead::QueuedHead_ctor(const QueuedHead_Handle& handle, bool a, bool b, bool c, uint32_t d, void* e)
{
    BSFaceGenPendingHeadData_ctor(this, 0, handle, a, b, c, d, e);
    this->QueuedHead::QueuedHead();
    return this;
}
}   // namespace ns_QueuedHead_ctor

// @f4 0x1400e9fd0
namespace ns_Scaleform_System_ctor_MemoryHeap {
void Scaleform_System_Init_MemoryHeap(unsigned __int64, unsigned __int64);

unsigned __int64 Scaleform_System_ctor(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Scaleform_System_Init_MemoryHeap(auiArg1, auiArg2);
	return auiArg0;
}
}   // namespace ns_Scaleform_System_ctor_MemoryHeap

// @f4 0x1400e9ff0
namespace ns_Scaleform_System_ctor_ModelLoader {
extern "C" void Scaleform_System_Init_MemoryHeap(void* parameters);

// src: reasoned name
void* ConfigureMemoryDefaults(void* self)
{
    uint64_t parameters[8];
    memset(parameters, 0, sizeof(uint32_t));
    parameters[1] = 0x10;
    parameters[2] = 0x4000;
    parameters[3] = 0x4000;
    parameters[4] = 0x40000;
    parameters[5] = 0;
    parameters[6] = 1;
    parameters[7] = 0;
    Scaleform_System_Init_MemoryHeap(parameters);
    return self;
}
}   // namespace ns_Scaleform_System_ctor_ModelLoader

// @f4 0x1400ea070
namespace ns_BSAutoQueuedResourceCollection_BSTextureDB_QueuedHandles_dtor {
class DispatchInterface_3d {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t QueuedFile_QueueMe(uint64_t);

extern unsigned char BSAutoQueuedResourceCollection_BSTextureDB_QueuedHandles_vftable[];

void BSAutoQueuedResourceCollection_BSTextureDB_QueuedHandles_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(BSAutoQueuedResourceCollection_BSTextureDB_QueuedHandles_vftable);
    const uint64_t value191 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value191 == 0)) {
        QueuedFile_QueueMe(value191);
    }
    const uint64_t value331 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value331 == 0)) {
        const uint32_t atomicValue421 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value331 + 0x30)->fetch_sub(1) - 1);
        if (!(atomicValue421 != 0)) {
            const uint64_t value481 = *reinterpret_cast<const uint64_t*>(value331);
            reinterpret_cast<DispatchInterface_3d*>(value331)->Invoke(1);
        }
    }
}
}   // namespace ns_BSAutoQueuedResourceCollection_BSTextureDB_QueuedHandles_dtor

// @f4 0x1400ea0c0
namespace ns_BSAutoQueuedResourceCollection_BShkbHkxDB_QueuedHandles_dtor {
// BSAutoQueuedResourceCollection_BShkbHkxDB_QueuedHandles_dtor: ~BSAutoQueuedResourceCollection<BShkbHkxDB::QueuedHandles>.
class BShkbHkxDB {
public:
    class QueuedHandles {};
};

class ResourceObject {
public:
    virtual ~ResourceObject() throw() {}
    char pad08[0x28];
    volatile long refCount;     // 0x30
};

void QueuedFile_QueueMe(ResourceObject* object);

class ResourceRef {
public:
    ~ResourceRef() throw()
    {
        ResourceObject* p = object;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            delete p;
        }
    }
    ResourceObject* object;
};

template <class T>
class BSAutoQueuedResourceCollection {
public:
    virtual ~BSAutoQueuedResourceCollection() throw()
    {
        if (resource.object) {
            QueuedFile_QueueMe(resource.object);
        }
    }

    void BSAutoQueuedResourceCollection_BShkbHkxDB_QueuedHandles_dtor() { this->BSAutoQueuedResourceCollection::~BSAutoQueuedResourceCollection(); }

    ResourceRef resource;     // 0x08
};

template class BSAutoQueuedResourceCollection<BShkbHkxDB::QueuedHandles>;
}   // namespace ns_BSAutoQueuedResourceCollection_BShkbHkxDB_QueuedHandles_dtor

// @f4 0x1400ea110
namespace ns_BSAutoQueuedResourceCollection_dtor_BSTextureDB {
extern "C" void* BSAutoQueuedResourceCollection_vftable_BSTextureDB;

namespace BSTextureDB { struct QueuedHandlesWithCallback; }

struct Res {
    virtual ~Res() {}
    int unk08, unk0C, unk10, unk14, unk18, unk1C, unk20, unk24, unk28, unk2C;
    volatile long refCount;
};

struct Owner {
    void* vptr;
    Res* res;
};

extern "C" void QueuedFile_QueueMe(Res*);

// src: RTTI — vftable of BSAutoQueuedResourceCollection<BSTextureDB::QueuedHandlesWithCallback>
void BSAutoQueuedResourceCollection_dtor_BSTextureDB(Owner* self)
{
    self->vptr = &BSAutoQueuedResourceCollection_vftable_BSTextureDB;

    Res* r = self->res;
    if (r)
        QueuedFile_QueueMe(r);

    r = self->res;
    if (r)
    {
        if (_InterlockedDecrement(&r->refCount) == 0)
            delete r;
    }
}
}   // namespace ns_BSAutoQueuedResourceCollection_dtor_BSTextureDB

// @f4 0x1400ea410
namespace ns_BSTScatterTableBase_dtor_QueuedReference {
struct RefObject
{
    virtual void unk00(int flags) = 0;

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    long refCount;
};

struct MapEntry
{
    uint32_t key;
    uint32_t unk04;
    RefObject* value;
    uint64_t unk10;
};

struct HashMap
{
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    void* allocator;
    MapEntry* buckets;
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSTScatterTableKernel_NoOpFunctor_QueuedReference(uint32_t* key, RefObject** value);
void MemoryManager_UpdateInitState(void* global, int* flag);
void MemoryManager_Deallocate(void* global, void* block, bool mode);

void BSTScatterTableBase_dtor_QueuedReference(HashMap* map)
{
    MapEntry* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->unk10 != 0) {
                    uint32_t key = entry->key;
                    BSTScatterTableKernel_NoOpFunctor_QueuedReference(&key, &entry->value);
                    RefObject* value = entry->value;
                    entry->unk10 = 0;
                    if (value != 0 && _InterlockedDecrement(&value->refCount) == 0)
                        value->unk00(1);
                }
                ++entry;
            } while (remaining != 0);
        }
        entry = map->buckets;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, entry, false);
        map->count = 0;
        map->unk08 = 0;
        map->buckets = 0;
        map->unk0c = 0;
    } else {
        map->count = 0;
        map->unk08 = 0;
        map->unk0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_QueuedReference

// @f4 0x1400ea5a0
namespace ns_BSTSmartPointer_dtor_CoordData {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Intrusive reference count of the block released below.
struct RefCountedBlock
{
    volatile long refCount;
};

void BSFaceGenDB_FG_CoordData_dtor(RefCountedBlock* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void BSTSmartPointer_dtor_BSFaceGenDB(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    BSFaceGenDB_FG_CoordData_dtor(object);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
}
}   // namespace ns_BSTSmartPointer_dtor_CoordData

// @f4 0x1400ea640
namespace ns_BSTSmartPointer_dtor_TRI {
extern "C" {
void BSFaceGenDB_TRI_TriData_dtor(long* object);
void MemoryManager_UpdateInitState(void* heap, uint32_t* state);
void MemoryManager_Deallocate(void* heap, void* object, bool aligned);

extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

// src: reasoned name from the reference count decrement and heap release.
void ReleaseReference(long** reference)
{
    long* object = *reference;
    if (object && _InterlockedDecrement(object) == 0) {
        BSFaceGenDB_TRI_TriData_dtor(object);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
}
}   // namespace ns_BSTSmartPointer_dtor_TRI

// @f4 0x1400ea6b0
namespace ns_BSResource_Entry_dtor_BGSCombinedCellGeometryDB {
// BSResource_Entry_dtor_BGSCombinedCellGeometryDB: runs BGSCombinedCellGeometryDB_ModelDB_DBTraits_StorageType_dtor on its part at +0x20, then BSResource_EntryBase_dtor on itself.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00

    void BGSCombinedCellGeometryDB_ModelDB_DBTraits_StorageType_dtor();
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    Inner part;  // 20

    void BSResource_EntryBase_dtor();
    void BSResource_Entry_dtor_BGSCombinedCellGeometryDB();
};

void Object::BSResource_Entry_dtor_BGSCombinedCellGeometryDB()
{
    part.BGSCombinedCellGeometryDB_ModelDB_DBTraits_StorageType_dtor();
    BSResource_EntryBase_dtor();
}
}   // namespace ns_BSResource_Entry_dtor_BGSCombinedCellGeometryDB

// @f4 0x1400ea6d0
namespace ns_BSResource_Entry_dtor_CoordData {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Ref-counted block; its count word sits first and the rest is owned by the
// release helper of this unit.
struct RefCountedBlock;

// The count word itself.
struct RefCountRoot
{
    volatile long value;
};

// Object holding the block pointer at +0x20.
struct BlockHolder20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    RefCountedBlock* block20;
};

void BSFaceGenDB_FG_CoordData_dtor(RefCountedBlock* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);
void BSResource_EntryBase_dtor(void* object);

// Drops the held block, then runs the second half of the release.
void BSResource_Entry_dtor_CoordData(BlockHolder20* holder)
{
    {
        RefCountedBlock* object = holder->block20;
        if (object != nullptr && _InterlockedDecrement(&((RefCountRoot*)object)->value) == 0)
        {
            BSFaceGenDB_FG_CoordData_dtor(object);

            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
        }
    }

    void* object = holder;
    BSResource_EntryBase_dtor(object);
}
}   // namespace ns_BSResource_Entry_dtor_CoordData

// @f4 0x1400ea740
namespace ns_BSResource_Entry_dtor_TRI {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Ref-counted block; its count word sits first and the rest is owned by the
// release helper of this unit.
struct RefCountedBlock;

// The count word itself.
struct RefCountRoot
{
    volatile long value;
};

// Object holding the block pointer at +0x20.
struct BlockHolder20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    RefCountedBlock* block20;
};

void BSFaceGenDB_TRI_TriData_dtor(RefCountedBlock* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);
void BSResource_EntryBase_dtor(void* object);

// Drops the held block, then runs the second half of the release.
void BSResource_Entry_dtor_TRI(BlockHolder20* holder)
{
    {
        RefCountedBlock* object = holder->block20;
        if (object != nullptr && _InterlockedDecrement(&((RefCountRoot*)object)->value) == 0)
        {
            BSFaceGenDB_TRI_TriData_dtor(object);

            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
        }
    }

    void* object = holder;
    BSResource_EntryBase_dtor(object);
}
}   // namespace ns_BSResource_Entry_dtor_TRI

// @f4 0x1400ea7b0
namespace ns_BSResource_Entry_dtor_NiNode {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSResource_EntryBase_dtor(void* apThis);

void BSResource_Entry_dtor_NiNode(char* apThis)
{
	RefCounted* pObject = *reinterpret_cast<RefCounted**>(apThis + 0x20);
	if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
		pObject->DeleteThis();
	BSResource_EntryBase_dtor(apThis);
}
}   // namespace ns_BSResource_Entry_dtor_NiNode

// @f4 0x1400ea880
namespace ns_BSResource_RHandleType_dtor_ModelDB {
struct CountedObject;

struct ReleaseQueue
{
    void* unk00;
    void* unk08;
    void* unk10;
};

struct ReleaseQueues
{
    ReleaseQueue queues[4];
    uint32_t frame;
};

struct ReleaseManager
{
    ReleaseQueues& GetQueues() { return *reinterpret_cast<ReleaseQueues*>(reinterpret_cast<uint8_t*>(this) + 0x90700); }
};

extern ReleaseManager* BSTSingletonSDMBase_pinstanceS_ModelDB;

bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(CountedObject* object);
void BSResource_EntryQueue_Push_ModelDB(ReleaseQueue* queue, CountedObject* object);

struct DeferredPointer
{
    CountedObject* object;

    void BSResource_RHandleType_dtor_ModelDB();
};

// Releases the pointer; the object goes onto the previous frame's release queue when its count drops.
void DeferredPointer::BSResource_RHandleType_dtor_ModelDB()
{
    CountedObject* current = object;
    if (current)
    {
        ReleaseManager* manager = BSTSingletonSDMBase_pinstanceS_ModelDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(current))
        {
            ReleaseQueues& queues = manager->GetQueues();
            uint32_t previous = queues.frame + 3;
            const uint32_t* index = &previous;
            BSResource_EntryQueue_Push_ModelDB(&queues.queues[*index & 3], current);
        }
    }
}
}   // namespace ns_BSResource_RHandleType_dtor_ModelDB

// @f4 0x1400ea8e0
namespace ns_BSResource_RHandleType_dtor_TRI {
// addr: 0x1400ea8e0
// src: PC_PDB_2019 0x1400ea8e0
// src: public symbol name, PC_PDB_2019 0x1400ea8e0

// BSResource::EntryBase
struct LocalEntryBase;

// BSResource::EntryDBBaseUtil::ReleaseEntryAction
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(LocalEntryBase* apEntry) throw();

// BSResource::EntryQueue
struct LocalEntryQueue
{
    LocalEntryBase* pHead;
    LocalEntryBase* pTail;
    uint32_t uiCount;
    uint32_t uiPad;

    // Push
    void BSResource_EntryQueue_Push_TRI(LocalEntryBase* apEntry) throw();
};

// BSResource::EntryDB for face tri data
struct LocalEntryDB
{
    uint8_t pad00000[0x11700];
    LocalEntryQueue queues[32];
    uint32_t uiQueueIndex;
};

extern LocalEntryDB* BSTSingletonSDMBase_pinstanceS_TRI;

// BSResource::RHandleType
struct RHandle
{
    LocalEntryBase* pEntry;

    // destructor
    void BSResource_RHandleType_dtor_BSTSmartPointer();
};

void RHandle::BSResource_RHandleType_dtor_BSTSmartPointer()
{
    LocalEntryBase* pOld = pEntry;
    if (pOld)
    {
        LocalEntryDB* pDB = BSTSingletonSDMBase_pinstanceS_TRI;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pOld))
        {
            uint32_t uiPrev = pDB->uiQueueIndex + 31;
            uint64_t uiSlot = uiPrev ^ (uiPrev & ~31u);
            ((LocalEntryQueue*)&((void**)pDB->queues)[(uiSlot << 1) + uiSlot])->BSResource_EntryQueue_Push_TRI(pOld);
        }
    }
}
}   // namespace ns_BSResource_RHandleType_dtor_TRI

// @f4 0x1400ea940
namespace ns_BSResource_RHandleType_dtor_NiTexture {
struct QueuedObject {
    bool BSResource_EntryDBBaseUtil_ReleaseEntryAction();
};

struct ObjectQueue {
    uint32_t lock;
    uint32_t unk04;
    void* unk08;
    void* unk10;

    void BSResource_EntryQueue_Push_NiTexture(QueuedObject* object);
};

struct FrameQueues {
    ObjectQueue queues[64];
    uint32_t frame;
};

struct QueueManager {
    uint8_t unk00000[0x22700];
    FrameQueues frameQueues;  // +0x22700
};

extern QueueManager* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

struct ObjectHolder {
    QueuedObject* object;

    void BSResource_RHandleType_dtor_NiPointer();
};

void ObjectHolder::BSResource_RHandleType_dtor_NiPointer() {
    QueuedObject* current = object;
    if (current) {
        QueueManager* manager = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
        if (current->BSResource_EntryDBBaseUtil_ReleaseEntryAction()) {
            FrameQueues& frames = manager->frameQueues;
            // The previous frame's queue in the 64-entry ring.
            unsigned int previous = frames.frame + 63;
            const unsigned int* index = &previous;
            frames.queues[*index & 63].BSResource_EntryQueue_Push_NiTexture(current);
        }
    }
}
}   // namespace ns_BSResource_RHandleType_dtor_NiTexture

// @f4 0x1400ea9e0
namespace ns_AttachDistant3DTask_dtor {
extern const unsigned char AttachDistant3DTask_vftable[];

// src: PDB 1.10.155
struct IOTask
{
    void* vftable;                  // IOTask_vtbl
    unsigned __int64 iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    unsigned __int64 uiParentAndBlack;
    volatile int iRefCount;
    int eState;                     // BS_TASK_STATE
    bool bPausable;
};

struct TESObjectREFR;

// src: PDB 1.10.155 (NiRefObject, the base of NiNode)
struct NiNode
{
    virtual void dtr_NiRefObject(); // vtable slot 0
    virtual void DeleteThis();      // vtable slot 1
    volatile long m_uiRefCount;     // offset 8
};

// src: PDB 1.10.155 (NiPointer<NiNode>)
struct NiPointer_NiNode
{
    NiNode* m_pObject;
};

// src: PDB 1.10.155
struct AttachDistant3DTask : IOTask
{
    TESObjectREFR* pRef;
    NiPointer_NiNode spNode;
    ~AttachDistant3DTask();
};

extern "C" void IOTask_dtor(IOTask* task); // IOTask::~IOTask

// src: PDB 1.10.155
AttachDistant3DTask::~AttachDistant3DTask()
{
    vftable = (void*)AttachDistant3DTask_vftable;
    NiNode* node = spNode.m_pObject;
    if (node != nullptr && _InterlockedDecrement(&node->m_uiRefCount) == 0)
        node->DeleteThis();
    IOTask_dtor(this);
}
}   // namespace ns_AttachDistant3DTask_dtor

// @f4 0x1400eaa20
namespace ns_BSEventFlag_dtor {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* apHandle);

int BSEventFlag_dtor(void** apThis)
{
	return CloseHandle(*apThis);
}
}   // namespace ns_BSEventFlag_dtor

// @f4 0x1400eaae0
namespace ns_BSResource_EntryDBTraits_CArgs_dtor_BGSCombinedCellGeometryDB {
struct Object {
    uint8_t pad0[0x18];
    uintptr_t vtable;
};

void BSFixedString_dtor(Object* obj);
void BGSCombinedCellGeometryDB_ModelDB_DBTraits_ArgsType_dtor(Object* obj);

void BSResource_EntryDBTraits_CArgs_dtor_BGSCombinedCellGeometryDB(Object* obj)
{
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 0x18));
    BGSCombinedCellGeometryDB_ModelDB_DBTraits_ArgsType_dtor(obj);
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_dtor_BGSCombinedCellGeometryDB

// @f4 0x1400eab00
namespace ns_BSResource_EntryDBTraits_CArgs_dtor_BSFaceGenDB {
void BSFixedString_dtor(void* object);

struct Object
{
    uint8_t unknown000[0x10];
    uint8_t data[1];
};

void BSResource_EntryDBTraits_CArgs_dtor_BSFaceGenDB(Object* object)
{
    BSFixedString_dtor(&object->data);
    BSFixedString_dtor(object);
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_dtor_BSFaceGenDB

// @f4 0x1400eab20
namespace ns_CancelRefData_dtor {
struct CancelRefData;
struct Object2;
struct Object3;
struct Object4;

struct CancelRefData
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

void CancelRefData_dtor(CancelRefData* apThis)
{
    if (apThis->m10 != 0)
    {
        Object2* value = apThis->m10;
        long count0 = _InterlockedDecrement((long*)&apThis->m10->m30);
        if (count0 == 0)
        {
            value->vf0(-1 + 2);
        }
    }
    int value4 = -1;
    if (apThis->m8 != 0)
    {
        Object4* sub = (Object4*)&apThis->m8->m20;
        long result = _InterlockedDecrement((long*)&sub->m8);
        if (((result) & 0x3ff) == 0)
        {
            sub->vf1();
        }
        value4 = result;
    }
}
}   // namespace ns_CancelRefData_dtor

// @f4 0x1400eac10
namespace ns_MemoryLevelManager_dtor {
// Does nothing (an empty override or callback).
void MemoryLevelManager_dtor()
{
}
}   // namespace ns_MemoryLevelManager_dtor

// @f4 0x1400eac20
namespace ns_QueuedActor_dtor {
extern "C" void QueuedReference_dtor(void* self);
// src: PC_PDB_2019 0x1400eac20
void QueuedActor_dtor(void* self) { QueuedReference_dtor(self); }
}   // namespace ns_QueuedActor_dtor

// @f4 0x1400eac30
namespace ns_QueuedAnimationObject_dtor {
struct Object
{
	void** pVtable;
	char pad08[0x58];
	void** pVtable60;
};
extern void* TESModelDB_TESQueuedHandles_vftable_QueuedFile[];
extern void* TESModelDB_TESQueuedHandles_vftable_BSResource[];
void BSModelDB_QueuedHandles_dtor(Object* apThis);

void QueuedAnimationObject_dtor(Object* apThis)
{
	apThis->pVtable = TESModelDB_TESQueuedHandles_vftable_QueuedFile;
	apThis->pVtable60 = TESModelDB_TESQueuedHandles_vftable_BSResource;
	BSModelDB_QueuedHandles_dtor(apThis);
}
}   // namespace ns_QueuedAnimationObject_dtor

// @f4 0x1400eac50
namespace ns_QueuedCharacter_dtor {
uint64_t QueuedReference_dtor(uint64_t);
class DispatchInterface_23 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t QueuedCharacter_dtor(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x328);
    if (value1 == 0) {
        return QueuedReference_dtor(arg1);
    }
    const uint32_t atomicValue2 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value1 + 0x30)->fetch_sub(1) - 1);
    if (atomicValue2 != 0) {
        return QueuedReference_dtor(arg1);
    }
    reinterpret_cast<DispatchInterface_23*>(value1)->Invoke(1);
    return QueuedReference_dtor(arg1);
}
}   // namespace ns_QueuedCharacter_dtor

// @f4 0x1400eacb0
namespace ns_QueuedPlayer_dtor {
class EntryBase;

struct EntryQueue
{
    EntryBase* pHead;
    EntryBase* pTail;
    uint32_t uiCount;
    uint32_t uiPad;

    void BSResource_EntryQueue_Push_NiNode(EntryBase* apEntry) throw();
};

struct EntryDB
{
    char pad00000[558848];
    EntryQueue queues[512];
    uint32_t uiQueueIndex;

};

extern EntryDB* BSTSingletonSDMBase_pinstanceS_BSModelDB;

char BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryBase* apEntry) throw();

struct RHandle
{
    EntryBase* pEntry;

    ~RHandle() throw()
    {
        EntryBase* pOld = pEntry;
        if (pOld)
        {
            EntryDB* pDB = BSTSingletonSDMBase_pinstanceS_BSModelDB;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pOld))
            {
                uint32_t uiPrev = (&pDB->uiQueueIndex)[0] + 511;
                uint64_t uiSlot = uiPrev ^ (uiPrev & ~511u);
                ((EntryQueue*)&((void**)pDB->queues)[uiSlot + uiSlot * 2])->BSResource_EntryQueue_Push_NiNode(pOld);
            }
        }
    }
};

struct NiNode;

template <class T, class CArgs>
struct Entry
{
    uint8_t pad00[0x20];
};

struct QueuedReference
{
    uint8_t pad8[0x28];
    uint32_t uiRefCount;
    virtual ~QueuedReference() throw();
};

void QueuedReference_dtor(QueuedReference* apThis) throw();

struct QueuedPlayer : QueuedReference
{
    uint8_t pad008[0x2f0];
    QueuedReference* spQueuedObject;
    RHandle hFirstPersonSkeletonModel;

    void QueuedPlayer_dtor() throw();
};

void QueuedPlayer::QueuedPlayer_dtor() throw()
{
    hFirstPersonSkeletonModel.~RHandle();

    QueuedReference* pObject = spQueuedObject;
    if (pObject)
    {
        long lNewCount = _InterlockedDecrement((long*)&pObject->uiRefCount);
        if (lNewCount == 0)
            delete pObject;
    }

    QueuedReference_dtor(this);
}
}   // namespace ns_QueuedPlayer_dtor

// @f4 0x1400ead40
namespace ns_AnimationSystemUtils_QueuedReferenceAnimationTask_dtor {
// The refcounted object's virtual table.  src: reasoned name
struct RefVtbl
{
    char pad000[0x08];
    void (*m_pfn8)(void* aSelf);  // 0x08
};

// The refcounted object.  src: reasoned name
struct Ref
{
    RefVtbl* m_pVtbl;            // 0x00
    volatile long m_refCount;    // 0x08
};

// The owner.  src: reasoned name
struct Self
{
    char pad000[0x318];
    char* m_p318;  // 0x318
};

// Releases the owner's reference.  src: reasoned name
extern "C" void IAnimationGraphManagerLoadingTask_dtor(Self* self);

// Drops the sub-object's reference and destroys the owner.
// src: reasoned name
void AnimationSystemUtils_QueuedReferenceAnimationTask_dtor(Self* self)
{
    char* base = self->m_p318;
    if (base != NULL)
    {
        Ref* ref = (Ref*)(base + 0x20);
        if ((_InterlockedDecrement(&ref->m_refCount) & 0x3ff) == 0)
            ref->m_pVtbl->m_pfn8(ref);
    }

    IAnimationGraphManagerLoadingTask_dtor(self);
}
}   // namespace ns_AnimationSystemUtils_QueuedReferenceAnimationTask_dtor

// @f4 0x1400eae20
namespace ns_BSTaskThread_operator_new {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* BSTaskThread_operator_new(uint64_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 64, true);
}
}   // namespace ns_BSTaskThread_operator_new

// @f4 0x1400eae70
namespace ns_BSTaskThread_operator_delete {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTaskThread_operator_delete(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, true);
}
}   // namespace ns_BSTaskThread_operator_delete

// @f4 0x1400eaeb0
namespace ns_BSStaticStringT_260_operator_assign_ModelLoader {
uint64_t BSStringT_char_260_FixedLengthMemoryManagementPol_Set(uint64_t, uint64_t, uint32_t);

extern unsigned char str_empty[];

uint64_t BSStaticStringT_260_operator_assign_ModelLoader(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x108);
    BSStringT_char_260_FixedLengthMemoryManagementPol_Set(arg1, (value1 != 0) ? value1 : reinterpret_cast<uintptr_t>(str_empty), 0);
    return arg1;
}
}   // namespace ns_BSStaticStringT_260_operator_assign_ModelLoader

// @f4 0x1400eaee0
namespace ns_BSTScatterTableEntry_operator_assign_QueuedReference {
template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object with its count at +0x30 that deletes itself through its first virtual (the deleting
// destructor, flag 1 = free the memory) when the count reaches zero; DecRefCount returns the new count.
class RefObjectCountAt30
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	void*         unk08;       // 08
	void*         unk10;       // 10
	void*         unk18;       // 18
	void*         unk20;       // 20
	void*         unk28;       // 28
	volatile long m_refCount;  // 30
};

// A dword, a pointer to such an object and a word; BSTScatterTableEntry_operator_assign_QueuedReference copies another one into it (the copy assignment).
struct PointerRecordeaee0
{
	unsigned int                  m_key;     // 00
	NiPointer<RefObjectCountAt30> m_object;  // 08
	void*                         m_value;   // 10

	PointerRecordeaee0& BSTScatterTableEntry_operator_assign_QueuedReference(const PointerRecordeaee0& a_other);
};

PointerRecordeaee0& PointerRecordeaee0::BSTScatterTableEntry_operator_assign_QueuedReference(const PointerRecordeaee0& a_other)
{
	m_key = a_other.m_key;
	RefObjectCountAt30* old = m_object.m_object;
	RefObjectCountAt30* object = a_other.m_object.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_object.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	m_value = a_other.m_value;
	return *this;
}
}   // namespace ns_BSTScatterTableEntry_operator_assign_QueuedReference

// @f4 0x1400eaf40
namespace ns_BSTSmartPointer_operator_assign_BSTextureDB_QueuedHandles {
struct RefObject
{
    virtual void unknown000(uint32_t decrement) = 0;
    uint8_t unknown008[0x28];
    long refCount;
};

struct RefPointerSlot
{
    RefObject* pointer;
};

RefPointerSlot* BSTSmartPointer_operator_assign_BSTextureDB_QueuedHandles(RefPointerSlot* self, RefObject* next)
{
    RefObject* previous = self->pointer;
    if (next != previous)
    {
        if (next != NULL)
            _InterlockedIncrement(&next->refCount);
        self->pointer = next;
        if (previous != NULL)
        {
            if (_InterlockedDecrement(&previous->refCount) == 0)
                previous->unknown000(1);
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSTextureDB_QueuedHandles

// @f4 0x1400eaf80
namespace ns_BSTSmartPointer_operator_assign_QueuedHandlesWithCallback {
struct RefObject
{
    virtual void unknown000(uint32_t decrement) = 0;
    uint8_t unknown008[0x28];
    long refCount;
};

struct RefPointerSlot
{
    RefObject* pointer;
};

RefPointerSlot* BSTSmartPointer_operator_assign_QueuedHandlesWithCallback(RefPointerSlot* self, RefObject* next)
{
    RefObject* previous = self->pointer;
    if (next != previous)
    {
        if (next != NULL)
            _InterlockedIncrement(&next->refCount);
        self->pointer = next;
        if (previous != NULL)
        {
            if (_InterlockedDecrement(&previous->refCount) == 0)
                previous->unknown000(1);
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_QueuedHandlesWithCallback

// @f4 0x1400eafc0
namespace ns_NiPointer_AttachDistant3DTask_operator_assign {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

RefCounted** NiPointer_AttachDistant3DTask_operator_assign(RefCounted** apThis, RefCounted* apObject)
{
	RefCounted* pOld = *apThis;
	if (pOld != apObject)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace ns_NiPointer_AttachDistant3DTask_operator_assign

// @f4 0x1400eb000
namespace ns_NiPointer_QueuedHead_operator_assign {
struct SharedEffect
{
    virtual void Destroy(uint32_t flags);

    unsigned char effectState[0x28];
    volatile long referenceCount;
};

struct EffectPointer
{
    SharedEffect* effect;

    EffectPointer& NiPointer_QueuedHead_operator_assign(const EffectPointer& source);
};

EffectPointer& EffectPointer::NiPointer_QueuedHead_operator_assign(const EffectPointer& source)
{
    SharedEffect* replacement = source.effect;
    SharedEffect* previous = effect;
    if (previous != replacement)
    {
        if (replacement)
            _InterlockedIncrement(&replacement->referenceCount);
        effect = replacement;
        if (previous && !_InterlockedDecrement(&previous->referenceCount))
            previous->Destroy(1);
    }
    return *this;
}
}   // namespace ns_NiPointer_QueuedHead_operator_assign

// @f4 0x1400eb040
namespace ns_NiPointer_QueuedReference_operator_assign_ModelLoader {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

RefCounted** NiPointer_QueuedReference_operator_assign_ModelLoader(RefCounted** apThis, RefCounted* const* apOther)
{
	RefCounted* pNew = *apOther;
	RefCounted* pOld = *apThis;
	if (pOld != pNew)
	{
		if (pNew)
			_InterlockedIncrement(&pNew->iRefCount);
		*apThis = pNew;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace ns_NiPointer_QueuedReference_operator_assign_ModelLoader

// @f4 0x1400eb080
namespace ns_NiPointer_QueuedReference_operator_assign_ModelLoader_2 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

RefCounted** NiPointer_QueuedReference_operator_assign_ModelLoader_2(RefCounted** apThis, RefCounted* apObject)
{
	RefCounted* pOld = *apThis;
	if (pOld != apObject)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace ns_NiPointer_QueuedReference_operator_assign_ModelLoader_2

// @f4 0x1400eb0f0
namespace ns_BSFaceGenDB_TRI_DBTraits_ArgsType_operator_assign {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x8];
	unsigned int u8;
	unsigned char uc;
	unsigned char ud;
	unsigned char ue;
};

struct Object
{
	char pad00[0x8];
	unsigned int u8;
	unsigned char uc;
	unsigned char ud;
	unsigned char ue;
};

void BSFixedString_operator_assign();

Object* BSFaceGenDB_TRI_DBTraits_ArgsType_operator_assign(Object* apThis, Arg1* apArg1)
{
	apThis->uc = (unsigned char)apArg1->uc;
	apThis->u8 = apArg1->u8;
	apThis->ud = (unsigned char)apArg1->ud;
	apThis->ue = (unsigned char)apArg1->ue;
	BSFixedString_operator_assign();
	return apThis;
}
}   // namespace ns_BSFaceGenDB_TRI_DBTraits_ArgsType_operator_assign

// @f4 0x1400eb130
namespace ns_BSResource_EntryDBTraits_CArgs_operator_assign_BSTextureDB {
struct Arg1;
struct Object;

struct Member10_Arg1
{
	char data[0x8];
};

struct Arg1
{
	unsigned int u0;
	unsigned char u4;
	unsigned char u5;
	unsigned char u6;
	unsigned char u7;
	unsigned char u8;
	char pad09[0x7];
	Member10_Arg1 k10;
};

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	unsigned int u0;
	unsigned char u4;
	unsigned char u5;
	unsigned char u6;
	unsigned char u7;
	unsigned char u8;
	char pad09[0x7];
	Member10_Object k10;
};

void BSFixedString_operator_assign(void*, void*);

Object* BSResource_EntryDBTraits_CArgs_operator_assign_BSTextureDB(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	apThis->u4 = (unsigned char)apArg1->u4;
	apThis->u5 = (unsigned char)apArg1->u5;
	apThis->u6 = (unsigned char)apArg1->u6;
	apThis->u7 = (unsigned char)apArg1->u7;
	apThis->u8 = (unsigned char)apArg1->u8;
	BSFixedString_operator_assign(&apThis->k10, &apArg1->k10);
	return apThis;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_operator_assign_BSTextureDB

// @f4 0x1400eb180
namespace ns_BSResource_EntryDBTraits_CArgs_operator_assign_ModelDB {
struct Arg1;
struct Object;

struct Member18_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x18];
	Member18_Arg1 k18;
};

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x18];
	Member18_Object k18;
};

void BGSCombinedCellGeometryDB_ModelDB_DBTraits_ArgsType_operator_assign();
void BSFixedString_operator_assign(void*, void*);

Object* BSResource_EntryDBTraits_CArgs_operator_assign_ModelDB(Object* apThis, Arg1* apArg1)
{
	BGSCombinedCellGeometryDB_ModelDB_DBTraits_ArgsType_operator_assign();
	BSFixedString_operator_assign(&apThis->k18, &apArg1->k18);
	return apThis;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_operator_assign_ModelDB

// @f4 0x1400eb1b0
namespace ns_BSResource_EntryDBTraits_CArgs_operator_assign_TRI {
extern "C" void BSFixedString_operator_assign(void* destination, const void* source);

// src: reasoned name
void* CopyPairWithMetadata(void* destination, const void* source)
{
    uint8_t* dest = static_cast<uint8_t*>(destination);
    const uint8_t* src = static_cast<const uint8_t*>(source);

    dest[0xC] = src[0xC];
    *reinterpret_cast<uint32_t*>(dest + 0x8) =
        *reinterpret_cast<const uint32_t*>(src + 0x8);
    dest[0xD] = src[0xD];
    dest[0xE] = src[0xE];

    BSFixedString_operator_assign(dest, src);
    BSFixedString_operator_assign(dest + 0x10, src + 0x10);
    return destination;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_operator_assign_TRI

// @f4 0x1400eb450
namespace ns_BSAutoQueuedResourceCollection_BSTextureDB_QueuedHandles_operator_arrow {
template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object with its count at +0x30 that deletes itself through its first virtual (the deleting
// destructor, flag 1 = free the memory) when the count reaches zero; DecRefCount returns the new count.
class RefObjectCountAt30
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	void*         unk08;       // 08
	void*         unk10;       // 10
	void*         unk18;       // 18
	void*         unk20;       // 20
	void*         unk28;       // 28
	volatile long m_refCount;  // 30
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// The constructor of the object created here (0xd0 bytes): takes the owner's word at +0x18 and pointer at +0x10.
RefObjectCountAt30* BSTextureDB_QueuedHandles_ctor(void* a_memory, unsigned int a_value, void* a_pointer);

// An owner of a lazily created reference-counted object: the object pointer at +8, then the two values its
// constructor is given.
struct LazyObjectOwnereb450
{
	void*                         unk00;     // 00
	NiPointer<RefObjectCountAt30> m_object;  // 08
	void*                         m_pointer; // 10
	unsigned int                  m_value;   // 18

	NiPointer<RefObjectCountAt30>& BSAutoQueuedResourceCollection_BSTextureDB_QueuedHandles_operator_arrow();
};

// Returns the object, creating it on first use from the game's memory manager (set up first if needed).
NiPointer<RefObjectCountAt30>& LazyObjectOwnereb450::BSAutoQueuedResourceCollection_BSTextureDB_QueuedHandles_operator_arrow()
{
	if (!m_object.m_object) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		void* memory = MemoryManager_Instance_cbuffer.Allocate(0xd0, 0, false);
		RefObjectCountAt30* object = memory ? BSTextureDB_QueuedHandles_ctor(memory, m_value, m_pointer) : 0;
		RefObjectCountAt30* old = m_object.m_object;
		if (object != old) {
			if (object) {
				_InterlockedIncrement(&object->m_refCount);
			}
			m_object.m_object = object;
			if (old) {
				old->DecRefCount();
			}
		}
	}
	return m_object;
}
}   // namespace ns_BSAutoQueuedResourceCollection_BSTextureDB_QueuedHandles_operator_arrow

// @f4 0x1400eb500
namespace ns_BSAutoQueuedResourceCollection_BShkbHkxDB_QueuedHandles_operator_arrow {
template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object with its count at +0x30 that deletes itself through its first virtual (the deleting
// destructor, flag 1 = free the memory) when the count reaches zero; DecRefCount returns the new count.
class RefObjectCountAt30
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	void*         unk08;       // 08
	void*         unk10;       // 10
	void*         unk18;       // 18
	void*         unk20;       // 20
	void*         unk28;       // 28
	volatile long m_refCount;  // 30
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// The constructor of the object created here (0xe0 bytes): takes the owner's word at +0x18 and pointer at +0x10.
RefObjectCountAt30* BShkbHkxDB_QueuedHandles_ctor(void* a_memory, unsigned int a_value, void* a_pointer);

// An owner of a lazily created reference-counted object: the object pointer at +8, then the two values its
// constructor is given.
struct LazyObjectOwnereb500
{
	void*                         unk00;     // 00
	NiPointer<RefObjectCountAt30> m_object;  // 08
	void*                         m_pointer; // 10
	unsigned int                  m_value;   // 18

	NiPointer<RefObjectCountAt30>& BSAutoQueuedResourceCollection_BShkbHkxDB_QueuedHandles_operator_arrow();
};

// Returns the object, creating it on first use from the game's memory manager (set up first if needed).
NiPointer<RefObjectCountAt30>& LazyObjectOwnereb500::BSAutoQueuedResourceCollection_BShkbHkxDB_QueuedHandles_operator_arrow()
{
	if (!m_object.m_object) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		void* memory = MemoryManager_Instance_cbuffer.Allocate(0xe0, 0, false);
		RefObjectCountAt30* object = memory ? BShkbHkxDB_QueuedHandles_ctor(memory, m_value, m_pointer) : 0;
		RefObjectCountAt30* old = m_object.m_object;
		if (object != old) {
			if (object) {
				_InterlockedIncrement(&object->m_refCount);
			}
			m_object.m_object = object;
			if (old) {
				old->DecRefCount();
			}
		}
	}
	return m_object;
}
}   // namespace ns_BSAutoQueuedResourceCollection_BShkbHkxDB_QueuedHandles_operator_arrow

// @f4 0x1400eb5b0
namespace ns_BSAutoQueuedResourceCollection_operator_arrow_BSTextureDB {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
    void* m10; // +0x10
    int m18; // +0x18
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    int m30; // +0x30
    uint8_t pad34[0x2c];
    void* m60; // +0x60
    uint8_t pad68[0x68];
    void* md0; // +0xd0
    void* md8; // +0xd8
};

struct Object3
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSTextureDB_QueuedHandlesWithCallback_vftable_QueuedFile[];
extern unsigned char BSTextureDB_QueuedHandlesWithCallback_vftable_BSResource[];
extern unsigned char MemoryManager_Instance_cbuffer[];
Object2* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTextureDB_QueuedHandles_ctor(Object2*, int, void*);

void* BSAutoQueuedResourceCollection_operator_arrow_BSTextureDB(Object* apArg1)
{
    if (apArg1->m8 == 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        Object2* result2 = (Object2*)(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0xe0, 0, 0));
        Object2* value5;
        if (result2 != 0)
        {
            BSTextureDB_QueuedHandles_ctor(result2, apArg1->m18, apArg1->m10);
            result2->md0 = 0;
            result2->m0 = BSTextureDB_QueuedHandlesWithCallback_vftable_QueuedFile;
            result2->md8 = 0;
            result2->m60 = BSTextureDB_QueuedHandlesWithCallback_vftable_BSResource;
            value5 = result2;
        }
        else
        {
            value5 = 0;
        }
        if ((void*)value5 != (void*)apArg1->m8)
        {
            Object3* value7 = apArg1->m8;
            if (value5 != 0)
            {
                void* value6 = apArg1->m8;
                _InterlockedIncrement((long*)&value5->m30);
                value7 = (Object3*)value6;
            }
            apArg1->m8 = (Object3*)value5;
            if (value7 != 0)
            {
                long count0 = _InterlockedDecrement((long*)&value7->m30);
                if (count0 == 0)
                {
                    value7->vf0(1);
                }
            }
        }
    }
    return &apArg1->m8;
}
}   // namespace ns_BSAutoQueuedResourceCollection_operator_arrow_BSTextureDB

// @f4 0x1400eb710
namespace ns_BSAutoQueuedResourceCollection_BShkbHkxDB_QueuedHandles_operator_mul {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

class SharedObject
{
public:
    virtual ~SharedObject();

    uint8_t unk08[0x28];
    long refCount;

    SharedObject* BShkbHkxDB_QueuedHandles_ctor(uint32_t kind, void* owner);
};

template <class T>
class SharedPointer
{
public:
    SharedPointer& operator=(T* other)
    {
        T* old = object;
        if (other != old)
        {
            if (other)
                _InterlockedIncrement(&other->refCount);
            object = other;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                delete old;
        }
        return *this;
    }

    T* object;
};

struct LazyObject
{
    void* unk00;
    SharedPointer<SharedObject> object;
    void* owner;
    uint32_t kind;

    SharedObject* BSAutoQueuedResourceCollection_BShkbHkxDB_QueuedHandles_operator_mul();
};

SharedObject* LazyObject::BSAutoQueuedResourceCollection_BShkbHkxDB_QueuedHandles_operator_mul()
{
    if (!object.object)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Instance_cbuffer.Allocate(0xe0, 0, false);
        object = memory ? static_cast<SharedObject*>(memory)->BShkbHkxDB_QueuedHandles_ctor(kind, owner) : 0;
    }
    return object.object;
}
}   // namespace ns_BSAutoQueuedResourceCollection_BShkbHkxDB_QueuedHandles_operator_mul

// @f4 0x1400eb7c0
namespace ns_BSAutoQueuedResourceCollection_operator_mul_BSTextureDB {
struct HandleVtable {
    void (*Release)(void* object, uint32_t flags);
};

struct HandleObject {
    HandleVtable* vtbl;
    uint8_t unk08[0x28];
    long refCount;
    uint8_t unk34[0x2c];
    void* unk60;
    uint8_t unk68[0x68];
    void* unkD0;
    void* unkD8;
};

struct Holder {
    uint64_t unk00;
    HandleObject* handle;
    void* unk10;
    uint32_t unk18;
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern char BSTextureDB_QueuedHandlesWithCallback_vftable_QueuedFile[];
extern char BSTextureDB_QueuedHandlesWithCallback_vftable_BSResource[];

void MemoryManager_UpdateInitState(void* lock, int* state);
void BSTextureDB_QueuedHandles_ctor(HandleObject* object, uint32_t flags, void* source);

HandleObject* BSAutoQueuedResourceCollection_operator_mul(Holder* holder)
{
    if (holder->handle == 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(reinterpret_cast<MemoryManager*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);

        HandleObject* created = (HandleObject*)(*reinterpret_cast<MemoryManager*>(&MemoryManager_Instance_cbuffer)).Allocate(0xe0, 0, false);
        if (created != 0)
        {
            BSTextureDB_QueuedHandles_ctor(created, holder->unk18, holder->unk10);
            created->unkD0 = 0;
            created->vtbl = (HandleVtable*)BSTextureDB_QueuedHandlesWithCallback_vftable_QueuedFile;
            created->unkD8 = 0;
            created->unk60 = BSTextureDB_QueuedHandlesWithCallback_vftable_BSResource;
        }
        else
        {
            created = 0;
        }

        HandleObject* previous = holder->handle;
        if (created != previous)
        {
            if (created != 0)
                _InterlockedIncrement(&created->refCount);
            holder->handle = created;
            if (previous != 0)
            {
                long count0 = _InterlockedDecrement(&previous->refCount);
                if (count0 == 0)
                    previous->vtbl->Release(previous, 1);
            }
        }
    }

    return holder->handle;
}
}   // namespace ns_BSAutoQueuedResourceCollection_operator_mul_BSTextureDB

// @f4 0x1400ebab0
namespace ns_BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_QueuedReference {
// Reference-counted object: vtable pointer, payload, then the count.
struct RefObject
{
    virtual void Release(int flags) = 0;

    char pad08[0x28];
    long refCount;              // 0x30
};

// Replaces the object a handle points at, keeping the reference counts right.
bool BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_QueuedReference(RefObject*** handle, void* unusedTag, RefObject** source)
{
    RefObject** slot = *handle;
    RefObject* previous = *slot;
    RefObject* incoming = *source;

    if (previous != incoming)
    {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);

        *slot = incoming;

        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->Release(1);
    }

    return true;
}
}   // namespace ns_BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_QueuedReference

// @f4 0x1400ebbe0
namespace ns_Scaleform_AcquireInterface_vector_deleting_dtor {
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void* Scaleform_AcquireInterface_vftable;
void MemoryManager_UpdateInitState(void*,int*);
void MemoryManager_Deallocate(void*,void*,bool);

void* Scaleform_AcquireInterface_vector_deleting_dtor(void* object, uint8_t flags)
{
    if (flags & 2)
    {
        int count = *(int*)((char*)object - 8);
        void** element = (void**)((char*)object + (int64_t)count * 8);
        --count;
        if (count >= 0)
        {
            do
            {
                --count;
                element -= 1;
                *element = &Scaleform_AcquireInterface_vftable;
            } while (count >= 0);
        }
        if (flags & 1)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState((void*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate((void*)&MemoryManager_Instance_cbuffer, (char*)object - 8, 0);
        }
        return (char*)object - 8;
    }
    else
    {
        *(void**)object = &Scaleform_AcquireInterface_vftable;
        if (flags & 1)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState((void*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate((void*)&MemoryManager_Instance_cbuffer, object, 0);
        }
        return object;
    }
}
}   // namespace ns_Scaleform_AcquireInterface_vector_deleting_dtor

// @f4 0x1400ebd10
namespace ns_Scaleform_Event_default_ctor_closure {
namespace Scaleform {
// src: PC_PDB_2019 0x1400ebd10
class Event {
public:
    char pad0[32];
    volatile bool State;
    volatile bool Temporary;
    char pad1[54];

    Event(bool setInitially = false, bool multiConnection = false);
};
}

Scaleform::Event g_dummyEvents[2];
}   // namespace ns_Scaleform_Event_default_ctor_closure

// @f4 0x1400ebd90
namespace ns_Scaleform_Mutex_default_ctor_closure {
struct MutexStorage
{
    void* volatile fields[5];
};

MutexStorage* Scaleform_Mutex_ctor(MutexStorage* self, bool a, bool b);

void Scaleform_Mutex_default_ctor_closure(MutexStorage* self)
{
    MutexStorage local = *Scaleform_Mutex_ctor(self, true, false);
}
}   // namespace ns_Scaleform_Mutex_default_ctor_closure

// @f4 0x1400ebdd0
namespace ns_Scaleform_Semaphore_default_ctor_closure {
namespace Scaleform {
// src: PC_PDB_2019 Scaleform::Semaphore (88 bytes; only the counters are spelled out)
class Semaphore {
public:
    void* apWaitableData[4];         // +0x00 Waitable, AcquireInterface
    int MaxValue;                    // +0x20
    volatile int Value;              // +0x24
    void* apMutexAndCondition[6];    // +0x28 ValueMutex, ValueWaitCondition

    Semaphore(int maxValue = 1, bool multiWait = false);
};
}

// src: PC_PDB_2019 0x1400ebdd0 (Scaleform::Semaphore's default constructor closure, which this array makes the compiler emit)
Scaleform::Semaphore g_dummySemaphores[2];
}   // namespace ns_Scaleform_Semaphore_default_ctor_closure

// @f4 0x1400ebe50
namespace ns_Scaleform_SysAllocStatic_default_ctor_closure {
void Scaleform_SysAllocStatic_ctor_HeapPT_SysAllocStatic(unsigned __int64, unsigned int, unsigned int, unsigned int, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void Scaleform_SysAllocStatic_default_ctor_closure(unsigned __int64 auiArg0)
{
	Scaleform_SysAllocStatic_ctor_HeapPT_SysAllocStatic(auiArg0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_Scaleform_SysAllocStatic_default_ctor_closure

// @f4 0x1400ebe90
namespace ns_Scaleform_System_default_ctor_closure {
struct StackObj20
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    __int64 m8; // +0x8
    __int64 m10; // +0x10
    __int64 m18; // +0x18
    __int64 m20; // +0x20
    void* m28; // +0x28
    __int64 m30; // +0x30
    void* m38; // +0x38
};

extern int Scaleform_SysAllocBase_SingletonSupport_local_static_guard;
extern unsigned char Scaleform_SysAllocMalloc_vftable[];
extern unsigned char Container_Initialized;
extern void* Scaleform_SysAllocBase_SingletonSupport_Container;
extern void* Container_Data_1;
void Scaleform_System_Init_MemoryHeap(void*, void*);

void Scaleform_System_default_ctor_closure()
{
    StackObj20 tmp;
    if ((Scaleform_SysAllocBase_SingletonSupport_local_static_guard & 1) == 0)
    {
        Scaleform_SysAllocBase_SingletonSupport_local_static_guard = Scaleform_SysAllocBase_SingletonSupport_local_static_guard | 1;
    }
    Scaleform_SysAllocBase_SingletonSupport_Container = Scaleform_SysAllocMalloc_vftable;
    Container_Initialized = 1;
    Container_Data_1 = &Scaleform_SysAllocBase_SingletonSupport_Container;
    tmp.m8 = 0x10;
    tmp.m10 = 0x4000;
    tmp.m0 = 0;
    tmp.m28 = 0;
    tmp.m38 = 0;
    tmp.m18 = 0x4000;
    tmp.m20 = 0x40000;
    tmp.m30 = 1;
    Scaleform_System_Init_MemoryHeap(&tmp, &Scaleform_SysAllocBase_SingletonSupport_Container);
}
}   // namespace ns_Scaleform_System_default_ctor_closure

// @f4 0x1400ebf20
namespace ns_Scaleform_Thread_default_ctor_closure {
namespace Scaleform
{
    // src: PC_PDB_2019
    class Waitable
    {
    public:
        virtual bool IsSignaled() const;

    private:
        volatile long RefCount;
        struct HandlerArray;
        HandlerArray* Handlers;
    };

    // src: PC_PDB_2019
    class AcquireInterface
    {
    public:
        virtual bool CanAcquire();
    };

    // src: PC_PDB_2019 0x1400ebf20
    class Thread : public Waitable, public AcquireInterface
    {
    public:
        Thread(size_t stackSize = 128 * 1024, int processor = -1);

    private:
        typedef int (*ThreadFn)(Thread*, void*);
        enum ThreadPriority : int;

        ThreadFn ThreadFunction;
        void* UserHandle;
        volatile unsigned long ThreadFlags;
        volatile long SuspendCount;
        size_t StackSize;
        int Processor;
        ThreadPriority Priority;
        void* ThreadHandle;
        void* IdValue;
        int ExitCode;
    };
}

// src: reasoned name for an array of default-constructed threads.
template <class T>
T* CreateThreads(size_t count)
{
    return new T[count];
}

template Scaleform::Thread* CreateThreads<Scaleform::Thread>(size_t);
}   // namespace ns_Scaleform_Thread_default_ctor_closure

// @f4 0x1400ebfb0
namespace ns_BSAutoQueuedResourceCollection_scalar_deleting_dtor_BSTextureDB_QueuedHandles {
extern "C" void* BSAutoQueuedResourceCollection_BSTextureDB_QueuedHandles_vftable[];
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void MemoryManager_Deallocate(void* mgr, void* ptr, bool zero);
extern "C" void QueuedFile_QueueMe(void* handles);

// Reference-counted handle block owned by a queued resource collection.
struct HandleBlock {
    virtual void DeleteThis(uint32_t freeMem);
    uint8_t pad08[0x28];
    volatile long refCount;
};

// Queued resource collection (QueuedHandles of BSTextureDB): vtable at 0, handle block at 8.
struct QueuedCollection {
    void* vtbl;
    HandleBlock* handles;

    void* DeletingDtor(uint32_t flags);
};

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

// Releases the queued handles, drops the handle block reference and
// optionally frees the collection itself.
// src: reasoned name
void* QueuedCollection::DeletingDtor(uint32_t flags)
{
    vtbl = BSAutoQueuedResourceCollection_BSTextureDB_QueuedHandles_vftable;
    if (handles) {
        QueuedFile_QueueMe(handles);
    }
    HandleBlock* block = handles;
    if (block && _InterlockedDecrement(&block->refCount) == 0) {
        block->DeleteThis(1);
    }
    if (flags & 1) {
        MemoryManager_Deallocate(GetMemMgr(), this, false);
    }
    return this;
}
}   // namespace ns_BSAutoQueuedResourceCollection_scalar_deleting_dtor_BSTextureDB_QueuedHandles

// @f4 0x1400ec040
namespace ns_BSAutoQueuedResourceCollection_scalar_deleting_dtor_BShkbHkxDB {
extern "C" void* BSAutoQueuedResourceCollection_BShkbHkxDB_QueuedHandles_vftable[];
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void MemoryManager_Deallocate(void* mgr, void* ptr, bool zero);
extern "C" void QueuedFile_QueueMe(void* handles);

// Reference-counted handle block owned by a queued resource collection.
struct HandleBlock {
    virtual void DeleteThis(uint32_t freeMem);
    uint8_t pad08[0x28];
    volatile long refCount;
};

// Queued resource collection (QueuedHandles of BShkbHkxDB): vtable at 0, handle block at 8.
struct QueuedCollection {
    void* vtbl;
    HandleBlock* handles;

    void* DeletingDtor(uint32_t flags);
};

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

// Releases the queued handles, drops the handle block reference and
// optionally frees the collection itself.
// src: reasoned name
void* QueuedCollection::DeletingDtor(uint32_t flags)
{
    vtbl = BSAutoQueuedResourceCollection_BShkbHkxDB_QueuedHandles_vftable;
    if (handles) {
        QueuedFile_QueueMe(handles);
    }
    HandleBlock* block = handles;
    if (block && _InterlockedDecrement(&block->refCount) == 0) {
        block->DeleteThis(1);
    }
    if (flags & 1) {
        MemoryManager_Deallocate(GetMemMgr(), this, false);
    }
    return this;
}
}   // namespace ns_BSAutoQueuedResourceCollection_scalar_deleting_dtor_BShkbHkxDB

// @f4 0x1400ec0d0
namespace ns_BSAutoQueuedResourceCollection_scalar_deleting_dtor_QueuedHandlesWithCallback {
extern "C" void* BSAutoQueuedResourceCollection_vftable_BSTextureDB[];
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void MemoryManager_Deallocate(void* mgr, void* ptr, bool zero);
extern "C" void QueuedFile_QueueMe(void* handles);

// Reference-counted handle block owned by a queued resource collection.
struct HandleBlock {
    virtual void DeleteThis(uint32_t freeMem);
    uint8_t pad08[0x28];
    volatile long refCount;
};

// Queued resource collection (QueuedHandlesWithCallback of BSTextureDB): vtable at 0, handle block at 8.
struct QueuedCollection {
    void* vtbl;
    HandleBlock* handles;

    void* DeletingDtor(uint32_t flags);
};

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

// Releases the queued handles, drops the handle block reference and
// optionally frees the collection itself.
// src: reasoned name
void* QueuedCollection::DeletingDtor(uint32_t flags)
{
    vtbl = BSAutoQueuedResourceCollection_vftable_BSTextureDB;
    if (handles) {
        QueuedFile_QueueMe(handles);
    }
    HandleBlock* block = handles;
    if (block && _InterlockedDecrement(&block->refCount) == 0) {
        block->DeleteThis(1);
    }
    if (flags & 1) {
        MemoryManager_Deallocate(GetMemMgr(), this, false);
    }
    return this;
}
}   // namespace ns_BSAutoQueuedResourceCollection_scalar_deleting_dtor_QueuedHandlesWithCallback

// @f4 0x1400ec160
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_QueuedReference {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    virtual void vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableEntry_scalar_deleting_dtor_QueuedReference(Object* apArg1, int apArg2)
{
    apArg1->m10 = 0;
    if (apArg1->m8 != 0)
    {
        Object2* value = apArg1->m8;
        if (_InterlockedDecrement((long*)&apArg1->m8->m30) == 0)
        {
            value->vf0(1);
        }
    }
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_QueuedReference

// @f4 0x1400ec1e0
namespace ns_BSResource_Entry_scalar_deleting_dtor_Data {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSResource_EntryBase_dtor(void* object);

void* BSResource_Entry_scalar_deleting_dtor_Data(void* object, unsigned int flags)
{
    BSResource_EntryBase_dtor(object);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSResource_Entry_scalar_deleting_dtor_Data

// @f4 0x1400ec240
namespace ns_BSResource_Entry_scalar_deleting_dtor_ModelDB {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member20
{
	char data[0x8];
};

struct Object
{
	char pad00[0x20];
	Member20 k20;
};
void BGSCombinedCellGeometryDB_ModelDB_DBTraits_StorageType_dtor(void* apThis);
void BSResource_EntryBase_dtor(Object* apThis);

Object* BSResource_Entry_scalar_deleting_dtor_ModelDB(Object* apThis, unsigned int auiFlags)
{
	BGSCombinedCellGeometryDB_ModelDB_DBTraits_StorageType_dtor(&apThis->k20);
	BSResource_EntryBase_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_BSResource_Entry_scalar_deleting_dtor_ModelDB

// @f4 0x1400ec2b0
namespace ns_BSResource_Entry_scalar_deleting_dtor_CoordData {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    int m0; // +0x0
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BSFaceGenDB_FG_CoordData_dtor(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSResource_EntryBase_dtor(Object*);

Object* BSResource_Entry_scalar_deleting_dtor_CoordData(Object* apArg1, int apArg2)
{
    void* value5 = apArg1->m20;
    if (apArg1->m20 != 0)
    {
        void* value = apArg1->m20;
        if (_InterlockedDecrement((long*)&apArg1->m20->m0) == 0)
        {
            BSFaceGenDB_FG_CoordData_dtor(value, apArg2);
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
        }
        value5 = value;
    }
    BSResource_EntryBase_dtor(apArg1);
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
}   // namespace ns_BSResource_Entry_scalar_deleting_dtor_CoordData

// @f4 0x1400ec360
namespace ns_BSResource_Entry_scalar_deleting_dtor_TRI {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    int m0; // +0x0
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BSFaceGenDB_TRI_TriData_dtor(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSResource_EntryBase_dtor(Object*);

Object* BSResource_Entry_scalar_deleting_dtor_TRI(Object* apArg1, int apArg2)
{
    void* value5 = apArg1->m20;
    if (apArg1->m20 != 0)
    {
        void* value = apArg1->m20;
        if (_InterlockedDecrement((long*)&apArg1->m20->m0) == 0)
        {
            BSFaceGenDB_TRI_TriData_dtor(value, apArg2);
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
        }
        value5 = value;
    }
    BSResource_EntryBase_dtor(apArg1);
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
}   // namespace ns_BSResource_Entry_scalar_deleting_dtor_TRI

// @f4 0x1400ec410
namespace ns_BSResource_Entry_scalar_deleting_dtor_NiNode {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* object, bool aligned);

class RefCounted
{
public:
    uint32_t refCount;
    virtual void Unused();
    virtual void DeleteThis();
};

struct OwnerObject
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    RefCounted* held;
};

void BSResource_EntryBase_dtor(OwnerObject* object);

OwnerObject* BSResource_Entry_scalar_deleting_dtor_NiNode(OwnerObject* object, unsigned int flags)
{
    RefCounted* held = object->held;
    if (held)
    {
        if (_InterlockedDecrement((long*)&held->refCount) == 0)
            held->DeleteThis();
    }
    BSResource_EntryBase_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSResource_Entry_scalar_deleting_dtor_NiNode

// @f4 0x1400ec480
namespace ns_Scaleform_SysAllocBase_SingletonSupport_scalar_deleting_dtor {
// The event sink's virtual table.
extern const void* const Scaleform_SysAllocBase_vftable[];

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

struct TriggerEnterEventSink
{
    const void* const* vtable; // 0x00
};
void MemoryManager_UpdateInitState(void*,int*);
void MemoryManager_Deallocate(void*,void*,bool);

void* Scaleform_SysAllocBase_SingletonSupport_scalar_deleting_dtor(TriggerEnterEventSink* sink, uint32_t flags)
{
    sink->vtable = Scaleform_SysAllocBase_vftable;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState((void*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate((void*)&MemoryManager_Instance_cbuffer, (void*)sink, 0);
    }
    return sink;
}
}   // namespace ns_Scaleform_SysAllocBase_SingletonSupport_scalar_deleting_dtor

// @f4 0x1400ec4d0
namespace ns_AttachDistant3DTask_scalar_deleting_dtor {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Reference-counted scene object (NiRefObject: count at 0x08, slot 1 deletes it).
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis() throw();

    long refCount;  // 0x08
};

class IOTask;

void IOTask_dtor(IOTask* task) throw();

// Queued background task (base part destroyed by IOTask_dtor).
class IOTask
{
public:
    virtual void Run();

    uint8_t pad08[0x48 - 0x08];
};

// Task that attaches distant 3D to its object.
class AttachDistant3DTask : public IOTask
{
public:
    virtual ~AttachDistant3DTask() throw()
    {
        NiRefObject* object = node;
        if (object && !_InterlockedDecrement(&object->refCount))
            object->DeleteThis();
        IOTask_dtor(this);
    }

    AttachDistant3DTask* AttachDistant3DTask_scalar_deleting_dtor(uint32_t flags);

    NiRefObject* node;  // 0x48
};

// Deleting destructor: destroys the task and frees it when asked to.
AttachDistant3DTask* AttachDistant3DTask::AttachDistant3DTask_scalar_deleting_dtor(uint32_t flags)
{
    this->AttachDistant3DTask::~AttachDistant3DTask();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_AttachDistant3DTask_scalar_deleting_dtor

// @f4 0x1400ec550
namespace ns_BackgroundProcessThread_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BackgroundProcessThread_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);

void* BackgroundProcessThread_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BackgroundProcessThread_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}
}   // namespace ns_BackgroundProcessThread_scalar_deleting_dtor

// @f4 0x1400ec5b0
namespace ns_BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_BSTextureDB {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*);

void* BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_BSTextureDB(void* apArg1, int apArg2)
{
    BSFixedString_dtor((char*)apArg1 + 0x10);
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
}   // namespace ns_BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_BSTextureDB

// @f4 0x1400ec610
namespace ns_BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_ModelDB {
struct Object
{
    void* vtable;
    uint8_t unk08[0x10];
    void* member;
};

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSFixedString_dtor(void** member);
void BGSCombinedCellGeometryDB_ModelDB_DBTraits_ArgsType_dtor(Object* object);
void MemoryManager_UpdateInitState(void*,int*);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Scalar deleting destructor: tears the object down and frees it when bit 0 of the flags is set.
Object* BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_ModelDB(Object* object, unsigned int deleteFlags)
{
    BSFixedString_dtor(&object->member);
    BGSCombinedCellGeometryDB_ModelDB_DBTraits_ArgsType_dtor(object);
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, (int*)&MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_ModelDB

// @f4 0x1400ec680
namespace ns_BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_TRI {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

struct FixedString {
    const char* data;
};
// BSFixedString destructor.
void BSFixedString_dtor(FixedString* string);

// Stand-in for BSScript::Internal::CachedErrorMessageImpl<lambda>.
struct CachedErrorMessage {
    void* vftable;                 // 00
    char pad08[8];
    FixedString message;  // 10

    CachedErrorMessage* BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_TRI(uint32_t flags);
};
// ICachedErrorMessage destructor.
void BSFixedString_dtor(CachedErrorMessage* message);

// src: RTTI - BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual function slot 0: scalar deleting destructor.
CachedErrorMessage* CachedErrorMessage::BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_TRI(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSFixedString_dtor(this);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_TRI

// @f4 0x1400ec6f0
namespace ns_CancelRefData_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CancelRefData_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->m10 != 0)
    {
        Object2* value = apArg1->m10;
        long count0 = _InterlockedDecrement((long*)&apArg1->m10->m30);
        if (count0 == 0)
        {
            value->vf0(-1 + 2);
        }
    }
    int value4 = -1;
    if (apArg1->m8 != 0)
    {
        Object4* sub = (Object4*)&apArg1->m8->m20;
        long result = _InterlockedDecrement((long*)&sub->m8);
        if (((result) & 0x3ff) == 0)
        {
            sub->vf1();
        }
        value4 = result;
    }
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
}   // namespace ns_CancelRefData_scalar_deleting_dtor

// @f4 0x1400ec790
namespace ns_BSFaceGenDB_FG_CoordData_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSFaceGenDB_FG_CoordData_dtor(void* object);

void* BSFaceGenDB_FG_CoordData_scalar_deleting_dtor(void* object, unsigned int flags)
{
    BSFaceGenDB_FG_CoordData_dtor(object);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSFaceGenDB_FG_CoordData_scalar_deleting_dtor

// @f4 0x1400ec7f0
namespace ns_BSQueuedResourceCollection_HandleEntry_scalar_deleting_dtor_BSTextureDB_2 {
struct Bucket {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct Registry {
    uint8_t unk00[0x22700];
    Bucket buckets[64];
    volatile uint32_t nextIndex;
};

extern Registry* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

extern "C" void BSFixedString_dtor(void* apString);
extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* apObject);
extern "C" void BSResource_EntryQueue_Push_NiTexture(void* apBucket, void* apObject);
extern "C" void MemoryManager_UpdateInitState(uint64_t* apBuffer, int* apFence);
extern "C" void MemoryManager_Deallocate(uint64_t* apBuffer, void* apObject, bool abFlag);

struct NativeClosure {
    void* data;
    uint64_t name;

    void* BSQueuedResourceCollection_HandleEntry_scalar_deleting_dtor_BSTextureDB_2(uint32_t flags);
};

void* NativeClosure::BSQueuedResourceCollection_HandleEntry_scalar_deleting_dtor_BSTextureDB_2(uint32_t flags)
{
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(this) + 8);

    void* object = data;
    if (object != 0) {
        Registry* registry = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(object)) {
            uint32_t index = registry->nextIndex + 0x3f;
            index &= 0x3f;
            BSResource_EntryQueue_Push_NiTexture(&registry->buckets[index], object);
        }
    }

    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }

    return this;
}
}   // namespace ns_BSQueuedResourceCollection_HandleEntry_scalar_deleting_dtor_BSTextureDB_2

// @f4 0x1400ec8a0
namespace ns_QueuedActor_scalar_deleting_dtor {
class QueuedActor {
public:
    void* QueuedActor_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void QueuedReference_dtor(void* object);

void* QueuedActor::QueuedActor_scalar_deleting_dtor(unsigned int flags)
{
    QueuedReference_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_QueuedActor_scalar_deleting_dtor

// @f4 0x1400ec900
namespace ns_QueuedAnimationObject_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// TESModelDB_TESQueuedHandles (src: RTTI)
struct TESModelDB_TESQueuedHandles {
    const void* const* vtable;
    char unknown08[0x58];
    const void* const* vtablePostFlushNotify;
};

// src: RTTI vtable ??_7TESQueuedHandles@TESModelDB@@6B@
extern const void* const TESModelDB_TESQueuedHandles_vftable_QueuedFile[];
// src: RTTI vtable ??_7TESQueuedHandles@TESModelDB@@6BPostFlushNotify@IEntryDB@BSResource@@@
extern const void* const TESModelDB_TESQueuedHandles_vftable_BSResource[];
void BSModelDB_QueuedHandles_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the TESModelDB_TESQueuedHandles vtable)
TESModelDB_TESQueuedHandles* TESModelDB_TESQueuedHandles_ScalarDeletingDestructor(TESModelDB_TESQueuedHandles* object, uint32_t flags)
{
    object->vtable = TESModelDB_TESQueuedHandles_vftable_QueuedFile;
    object->vtablePostFlushNotify = TESModelDB_TESQueuedHandles_vftable_BSResource;
    BSModelDB_QueuedHandles_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_QueuedAnimationObject_scalar_deleting_dtor

// @f4 0x1400ec970
namespace ns_QueuedCharacter_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x328];
    Object2* m328; // +0x328
};

struct Object2
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* QueuedReference_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* QueuedCharacter_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->m328 != 0)
    {
        Object2* value = apArg1->m328;
        if (_InterlockedDecrement((long*)&apArg1->m328->m30) == 0)
        {
            value->vf0(1);
        }
    }
    QueuedReference_dtor(apArg1);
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
}   // namespace ns_QueuedCharacter_scalar_deleting_dtor

// @f4 0x1400ec9f0
namespace ns_BSTextureDB_QueuedHandlesWithCallback_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSTextureDB_QueuedHandles_dtor(void* object);

void* BSTextureDB_QueuedHandlesWithCallback_scalar_deleting_dtor(void* object, unsigned int flags)
{
    BSTextureDB_QueuedHandles_dtor(object);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTextureDB_QueuedHandlesWithCallback_scalar_deleting_dtor

// @f4 0x1400eca50
namespace ns_QueuedHead_scalar_deleting_dtor {
class QueuedHead {
public:
    void* QueuedHead_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSFaceGenPendingHeadData_dtor(void* object);

void* QueuedHead::QueuedHead_scalar_deleting_dtor(unsigned int flags)
{
    BSFaceGenPendingHeadData_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_QueuedHead_scalar_deleting_dtor

// @f4 0x1400ecab0
namespace ns_QueuedModel_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// TESModelDB_TESQueuedHandles (src: RTTI)
struct TESModelDB_TESQueuedHandles {
    const void* const* vtable;
    char unknown08[0x58];
    const void* const* vtablePostFlushNotify;
};

// src: RTTI vtable ??_7TESQueuedHandles@TESModelDB@@6B@
extern const void* const TESModelDB_TESQueuedHandles_vftable_QueuedFile[];
// src: RTTI vtable ??_7TESQueuedHandles@TESModelDB@@6BPostFlushNotify@IEntryDB@BSResource@@@
extern const void* const TESModelDB_TESQueuedHandles_vftable_BSResource[];
void BSModelDB_QueuedHandles_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the TESModelDB_TESQueuedHandles vtable)
TESModelDB_TESQueuedHandles* TESModelDB_TESQueuedHandles_ScalarDeletingDestructor(TESModelDB_TESQueuedHandles* object, uint32_t flags)
{
    object->vtable = TESModelDB_TESQueuedHandles_vftable_QueuedFile;
    object->vtablePostFlushNotify = TESModelDB_TESQueuedHandles_vftable_BSResource;
    BSModelDB_QueuedHandles_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_QueuedModel_scalar_deleting_dtor

// @f4 0x1400ecb20
namespace ns_QueuedPlayer_scalar_deleting_dtor {
struct MemoryManager;
struct ResourceObject;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void QueuedPlayer_dtor(ResourceObject* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

ResourceObject* QueuedPlayer_scalar_deleting_dtor(ResourceObject* object, uint32_t deleteFlags)
{
    QueuedPlayer_dtor(object);
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_QueuedPlayer_scalar_deleting_dtor

// @f4 0x1400ecb80
namespace ns_QueuedReference_scalar_deleting_dtor {
class QueuedReference {
public:
    void* QueuedReference_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void QueuedReference_dtor(void* object);

void* QueuedReference::QueuedReference_scalar_deleting_dtor(unsigned int flags)
{
    QueuedReference_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_QueuedReference_scalar_deleting_dtor

// @f4 0x1400ecbe0
namespace ns_QueuedTree_scalar_deleting_dtor {
class QueuedTree {
public:
    void* QueuedTree_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void QueuedReference_dtor(void* object);

void* QueuedTree::QueuedTree_scalar_deleting_dtor(unsigned int flags)
{
    QueuedReference_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_QueuedTree_scalar_deleting_dtor

// @f4 0x1400ecc40
namespace ns_Scaleform_SysAlloc_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char Scaleform_SysAllocBase_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* Scaleform_SysAlloc_scalar_deleting_dtor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_SysAllocBase_vftable;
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
}   // namespace ns_Scaleform_SysAlloc_scalar_deleting_dtor

// @f4 0x1400ecc90
namespace ns_Scaleform_SysAllocBase_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char Scaleform_SysAllocBase_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* Scaleform_SysAllocBase_scalar_deleting_dtor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_SysAllocBase_vftable;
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
}   // namespace ns_Scaleform_SysAllocBase_scalar_deleting_dtor

// @f4 0x1400ecce0
namespace ns_Scaleform_SysAllocMalloc_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char Scaleform_SysAllocBase_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* Scaleform_SysAllocMalloc_scalar_deleting_dtor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_SysAllocBase_vftable;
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
}   // namespace ns_Scaleform_SysAllocMalloc_scalar_deleting_dtor

// @f4 0x1400ecd30
namespace ns_BSFaceGenDB_TRI_TriData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSFaceGenDB_TRI_TriData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSFaceGenDB_TRI_TriData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSFaceGenDB_TRI_TriData_dtor(apArg1, apArg2);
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
}   // namespace ns_BSFaceGenDB_TRI_TriData_scalar_deleting_dtor

// @f4 0x1400ecd90
namespace ns_vector_copy_constructor_iterator {
void vector_copy_constructor_iterator(void* object, void* source, uint64_t stride, int count, void* (*allocator)(void*, void*))
{
    if (--count < 0)
        return;
    char* current = static_cast<char*>(source);
    int64_t distance = static_cast<char*>(object) - static_cast<char*>(source);
    do
    {
        char* target = current + distance;
        allocator(target, current);
        current += stride;
    } while (--count >= 0);
}
}   // namespace ns_vector_copy_constructor_iterator

// @f4 0x1400ece70
namespace ns_BSResource_Streamer_AcquireEntry_ModelDB {
extern void BGSCombinedCellGeometryDB_ModelDB_DBTraits_ArgsType_operator_assign(uint64_t, uint64_t);
extern void BSFixedString_operator_assign(uint64_t, uint64_t);

uint64_t BSResource_Streamer_AcquireEntry_ModelDB(int64_t argument1,int64_t argument2,int64_t argument3)
{
  uint64_t value1;

  value1 = *(uint64_t *)(argument2 + 0x38);
  argument1 = (((((argument2 - argument1) + -0x10000) >> 6) & 0xffffffffU) + 0x3820) * 0x20 + argument1;
  BGSCombinedCellGeometryDB_ModelDB_DBTraits_ArgsType_operator_assign((uint64_t)(argument3), (uint64_t)(argument1));
  BSFixedString_operator_assign((uint64_t)(argument3 + 0x18), (uint64_t)(argument1 + 0x18));
  *(uint64_t *)(argument2 + 0x38) = 0;
  return value1;
}
}   // namespace ns_BSResource_Streamer_AcquireEntry_ModelDB

// @f4 0x1400ecef0
namespace ns_BSResource_Streamer_AcquireEntry_TRI {
extern void BSFixedString_operator_assign(uint64_t, uint64_t);

uint64_t BSResource_Streamer_AcquireEntry_TRI(int64_t argument1,int64_t argument2,int64_t argument3)
{
  uint64_t value1;

  value1 = *(uint64_t *)(argument2 + 0x38);
  argument1 = argument1 + (((((argument2 - argument1) + -0x2000) >> 6) & 0xffffffffU) + 0x980) * 0x18;
  *(uint8_t *)(argument3 + 0xc) = *(uint8_t *)(argument1 + 0xc);
  *(uint32_t *)(argument3 + 8) = *(uint32_t *)(argument1 + 8);
  *(uint8_t *)(argument3 + 0xd) = *(uint8_t *)(argument1 + 0xd);
  *(uint8_t *)(argument3 + 0xe) = *(uint8_t *)(argument1 + 0xe);
  BSFixedString_operator_assign((uint64_t)(argument3), (uint64_t)(argument1));
  BSFixedString_operator_assign((uint64_t)(argument3 + 0x10), (uint64_t)(argument1 + 0x10));
  *(uint64_t *)(argument2 + 0x38) = 0;
  return value1;
}
}   // namespace ns_BSResource_Streamer_AcquireEntry_TRI

// @f4 0x1400ecf90
namespace ns_BSResource_Streamer_AcquireEntry_NiTexture {
// addr: 0x1400ecf90
// src: PC_PDB_2019 0x1400ecf90
// src: reasoned

void* BSFixedString_operator_assign(void* apThis, const void* apRHS);

class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& arRHS)
    {
        BSFixedString_operator_assign(this, &arRHS);
        return *this;
    }
    const char* pData;
};

struct Entry;

// texture database entry creation arguments
struct CArgs
{
    uint32_t uiFlags;
    bool bA;
    bool bB;
    bool bC;
    bool bD;
    bool bE;
    BSFixedString kName;
};

struct Request
{
    uint8_t pad00[0x38];
    Entry* pEntry;
};

// resource streamer with 1024 request slots
struct Streamer
{
    uint8_t pHeader[0x4000];
    Request kRequests[1024];
    uint8_t pQueue[0x8400];
    CArgs kArgs[1024];

    // AcquireEntry
    Entry* BSResource_Streamer_AcquireEntry_NiPointer(Request* apReq, CArgs& arArgs);
};

Entry* Streamer::BSResource_Streamer_AcquireEntry_NiPointer(Request* apReq, CArgs& arArgs)
{
    Entry* pEntry = apReq->pEntry;
    uint32_t uiIndex = (uint32_t)(apReq - kRequests);
    arArgs = kArgs[uiIndex];
    apReq->pEntry = 0;
    return pEntry;
}
}   // namespace ns_BSResource_Streamer_AcquireEntry_NiTexture

// @f4 0x1400ed020
namespace ns_BSTObjectArena_CancelRefData_BSTObjectArenaScrapAlloc_128_Add {
struct RefCounted {
    uint8_t unk00[0x28];
    long refCount28;
};

struct RefCounted2 {
    uint8_t unk00[0x30];
    long refCount30;
};

struct Source {
    uint32_t value;
    uint32_t pad04;
    RefCounted* first;
    RefCounted2* second;
};

struct Dest {
    uint32_t value;
    uint32_t pad04;
    RefCounted* first;
    RefCounted2* second;
};

struct Container {
    uint8_t unk00[0x38];
    uint32_t count;
};

Dest* BSTObjectArena_CancelRefData_BSTObjectArenaScrapAlloc_128_Reserve(Container* container);

uint32_t BSTObjectArena_CancelRefData_BSTObjectArenaScrapAlloc_128_Add(Container* container, Source* source)
{
    Dest* dest = BSTObjectArena_CancelRefData_BSTObjectArenaScrapAlloc_128_Reserve(container);
    if (dest) {
        dest->value = source->value;
        dest->first = source->first;
        RefCounted* first = source->first;
        if (first)
            _InterlockedIncrement(&first->refCount28);
        dest->first = first;
        dest->second = source->second;
        RefCounted2* second = source->second;
        if (second)
            _InterlockedIncrement(&second->refCount30);
        dest->second = second;
    }
    return container->count - 1;
}
}   // namespace ns_BSTObjectArena_CancelRefData_BSTObjectArenaScrapAlloc_128_Add

// @f4 0x1400ed090
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BGSCombinedCellGeometryDB_ModelDB_StorageType_4096 {
struct StreamRequest;

// BSTLocklessQueue::PtrMultiProdCons<StreamRequest, 8192, 0> (PC_PDB_2019): a ring of 8192 pointers with
// cache-line separated cursors.
class StreamRequestQueue {
public:
    enum {
        kSize = 8192,
        kMask = kSize - 1,
    };

    // BSTLocklessQueue::PtrMultiProdCons<...StreamRequest, 8192, 0>::Add (PC_PDB_2019)
    void BSTLocklessQueue_PtrMultiProdCons_Add_BGSCombinedCellGeometryDB_ModelDB_StorageType_4096(StreamRequest* apElement);

    StreamRequest* QueueA[kSize];
    volatile long uiQueueStart;
    uint8_t pad10004[0x80 - 4];
    volatile long uiQueueFetched;
    uint8_t pad10084[0x80 - 4];
    volatile long uiQueueEnd;
    uint8_t pad10104[0x80 - 4];
    volatile long uiQueueAlloced;
    uint8_t pad10184[0x80 - 4];
};

void StreamRequestQueue::BSTLocklessQueue_PtrMultiProdCons_Add_BGSCombinedCellGeometryDB_ModelDB_StorageType_4096(StreamRequest* apElement)
{
    // Reserve a slot; wait while the ring is full.
    unsigned int alloced = uiQueueAlloced;
    for (;;) {
        unsigned int next = alloced + 1;
        if (((uiQueueFetched ^ next) & kMask) == 0) {
            Sleep(0);
            alloced = uiQueueAlloced;
            continue;
        }
        if (static_cast<unsigned int>(_InterlockedCompareExchange(&uiQueueAlloced, next, alloced)) == alloced) {
            break;
        }
        alloced = uiQueueAlloced;
    }
    QueueA[alloced & kMask] = apElement;

    // Publish every filled slot from the current end on.
    unsigned int end = uiQueueEnd;
    while (QueueA[end & kMask]) {
        if (static_cast<unsigned int>(uiQueueEnd) == static_cast<unsigned int>(uiQueueAlloced)) {
            break;
        }
        if (static_cast<unsigned int>(_InterlockedCompareExchange(&uiQueueEnd, end + 1, end)) != end) {
            break;
        }
        end = uiQueueEnd;
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BGSCombinedCellGeometryDB_ModelDB_StorageType_4096

// @f4 0x1400ed160
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_TRI {
// src: PC_PDB_2019 0x1400ed160 (BSTLocklessQueue::PtrMultiProdCons<StreamRequest,1024,0>::Add, Shared/FileIO/ModelLoader.cpp):
// reserves a slot on a fixed ring shared by several producers and consumers (sleeping while the ring is full), stores
// the element, then moves the end index past every slot that has been filled.

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

template <class T, class RefCount>
class BSTSmartPointer;
class BSTSmartPointerIntrusiveRefCount;

namespace BSFaceGenDB
{
	namespace TRI
	{
		class TriData;
		struct DBTraits;
	}
}

namespace BSResource
{
	template <class Traits>
	class EntryDB;

	template <class Traits, class DB>
	struct EntryDBTraits
	{
		struct CArgs;
	};

	template <class T, class Args>
	class Entry;

	template <class E, class DB>
	class RHandleType;

	template <class Handle, int N>
	class StreamerTraits
	{
	public:
		struct StreamRequest;
	};
}

namespace BSTLocklessQueue
{
	// src: PC_PDB_2019 (BSTLocklessQueue::PtrMultiProdCons<T, SIZE, ...>): ring of SIZE pointers; each index has its own
	// cache line
	template <class T, int SIZE, int FLAGS>
	class PtrMultiProdCons
	{
	public:
		void Add(T* apElement);

		T* QueueA[SIZE];                                        // 0000
		__declspec(align(128)) volatile long uiQueueStart;      // 2000
		__declspec(align(128)) volatile long uiQueueFetched;    // 2080
		__declspec(align(128)) volatile long uiQueueEnd;        // 2100
		__declspec(align(128)) volatile long uiQueueAlloced;    // 2180
	};

	template <class T, int SIZE, int FLAGS>
	void PtrMultiProdCons<T, SIZE, FLAGS>::Add(T* apElement)
	{
		long alloced = uiQueueAlloced;
		for (;;)
		{
			if ((((alloced + 1) ^ uiQueueFetched) & (SIZE - 1)) == 0)
			{
				Sleep(0);
				alloced = uiQueueAlloced;
			}
			else if (_InterlockedCompareExchange(&uiQueueAlloced, alloced + 1, alloced) == alloced)
			{
				break;
			}
			else
			{
				alloced = uiQueueAlloced;
			}
		}
		QueueA[alloced & (SIZE - 1)] = apElement;

		for (long end = uiQueueEnd; QueueA[end & (SIZE - 1)] != 0; end = uiQueueEnd)
		{
			if (uiQueueEnd == uiQueueAlloced)
				break;
			if (_InterlockedCompareExchange(&uiQueueEnd, end + 1, end) != end)
				break;
		}
	}
}

typedef BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits> TriDB;
typedef BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData, BSTSmartPointerIntrusiveRefCount>,
	BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits, TriDB>::CArgs> TriEntry;
typedef BSResource::StreamerTraits<BSResource::RHandleType<TriEntry, TriDB>, 512>::StreamRequest TriStreamRequest;

template void BSTLocklessQueue::PtrMultiProdCons<TriStreamRequest, 1024, 0>::Add(TriStreamRequest* apElement);
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_TRI

// @f4 0x1400ed230
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_NiTexture {
extern "C" void (__stdcall* imp_Sleep)(unsigned long dwMilliseconds);   // __imp_Sleep

template <class T> class NiPointer { public: T* m_pObject; };
class NiTexture;
namespace BSTextureDB { struct DBTraits {}; }
namespace BSResource {
template <class T> class EntryDB {};
template <class T, class DB> struct EntryDBTraits { struct CArgs {}; };
template <class T, class Traits> class Entry {};
template <class E, class DB> class RHandleType {};
template <class H, int N> struct StreamerTraits { struct StreamRequest {}; };
}
typedef BSResource::EntryDB<BSTextureDB::DBTraits> TexDB;
typedef BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, TexDB>::CArgs>, TexDB>, 1024>::StreamRequest TexRequest;
namespace BSTLocklessQueue {
template <class T, unsigned N, int I>
class PtrMultiProdCons {
public:
    enum { kMask = N - 1 };
    void Add(T* apElement);
    T* pData[N];                   // 0000
    uint64_t unk4000;
    uint64_t unk4008;
    uint64_t unk4010;
    uint64_t unk4018;
    uint64_t unk4020;
    uint64_t unk4028;
    uint64_t unk4030;
    uint64_t unk4038;
    uint64_t unk4040;
    uint64_t unk4048;
    uint64_t unk4050;
    uint64_t unk4058;
    uint64_t unk4060;
    uint64_t unk4068;
    uint64_t unk4070;
    uint64_t unk4078;
    volatile long uiReadIndex;     // 4080
    uint32_t unk4084;
    uint64_t unk4088;
    uint64_t unk4090;
    uint64_t unk4098;
    uint64_t unk40a0;
    uint64_t unk40a8;
    uint64_t unk40b0;
    uint64_t unk40b8;
    uint64_t unk40c0;
    uint64_t unk40c8;
    uint64_t unk40d0;
    uint64_t unk40d8;
    uint64_t unk40e0;
    uint64_t unk40e8;
    uint64_t unk40f0;
    uint64_t unk40f8;
    volatile long uiCommitIndex;   // 4100
    uint32_t unk4104;
    uint64_t unk4108;
    uint64_t unk4110;
    uint64_t unk4118;
    uint64_t unk4120;
    uint64_t unk4128;
    uint64_t unk4130;
    uint64_t unk4138;
    uint64_t unk4140;
    uint64_t unk4148;
    uint64_t unk4150;
    uint64_t unk4158;
    uint64_t unk4160;
    uint64_t unk4168;
    uint64_t unk4170;
    uint64_t unk4178;
    volatile long uiWriteIndex;    // 4180
    uint32_t unk4184;
    uint64_t unk4188;
    uint64_t unk4190;
    uint64_t unk4198;
    uint64_t unk41a0;
    uint64_t unk41a8;
    uint64_t unk41b0;
    uint64_t unk41b8;
    uint64_t unk41c0;
    uint64_t unk41c8;
    uint64_t unk41d0;
    uint64_t unk41d8;
    uint64_t unk41e0;
    uint64_t unk41e8;
    uint64_t unk41f0;
    uint64_t unk41f8;
};
}

// src: PC_PDB_2019 0x1400ed230
template <>
void BSTLocklessQueue::PtrMultiProdCons<TexRequest, 2048, 0>::Add(TexRequest* apElement) {
    unsigned long uiCur = uiWriteIndex;
    for (;;) {
        unsigned long uiNext = uiCur + 1;
        if (((uiReadIndex ^ uiNext) & kMask) == 0) {
            imp_Sleep(0);
            uiCur = uiWriteIndex;
            continue;
        }
        if (static_cast<unsigned long>(_InterlockedCompareExchange(&uiWriteIndex, uiNext, uiCur)) == uiCur)
            break;
        uiCur = uiWriteIndex;
    }
    pData[uiCur & kMask] = apElement;
    unsigned long uiCommit = uiCommitIndex;
    while (pData[uiCommit & kMask]) {
        if (uiCommitIndex == uiWriteIndex)
            break;
        if (static_cast<unsigned long>(_InterlockedCompareExchange(&uiCommitIndex, uiCommit + 1, uiCommit)) != uiCommit)
            break;
        uiCommit = uiCommitIndex;
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_NiTexture

// @f4 0x1400ed300
namespace ns_ModelLoader_AddBackgroundProcessTask {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x1300];
    Object2* m1300; // +0x1300
};

struct Object2
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

void BSTaskThread_SignalTask(void*);
void IOManager_ProcessQueue_Push(void*);

void ModelLoader_AddBackgroundProcessTask(Object* apArg1)
{
    void* value = apArg1->m1300;
    IOManager_ProcessQueue_Push(&apArg1->m1300->m100);
    BSTaskThread_SignalTask(value);
}
}   // namespace ns_ModelLoader_AddBackgroundProcessTask

// @f4 0x1400ed330
namespace ns_BSSimpleList_char_AddHead {
// src: PC_PDB_2019 (MemoryManager, reduced)
class MemoryManager
{
public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(&MemoryManager_Instance_cbuffer);
    }

    static char MemoryManager_Instance_cbuffer;            // the singleton's storage (cbuffer)
    static unsigned int MemoryManager_Instance_uiinitFence;    // its init fence (uiinitFence)

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

typedef BSSimpleList<const char*> StringList;

// A list node built by new BSSimpleList<const char*>(item): the shared template has no constructor yet.
struct StringListNode : StringList
{
    StringListNode(const char* const& arItem)
    {
        m_item = arItem;
        m_pkNext = 0;
    }
};

// src: PC_PDB_2019 0x1400ed330: BSSimpleList<const char*>::AddHead(const char* const& item,
// BSSimpleList<const char*>* (*)(const char*, void*), void* apArg) (Shared/FileIO/ModelLoader.cpp), a member of the
// shared template written free. A non-empty head moves into a new second node (made by the callback when one is
// given), then the item becomes the head.
void BSSimpleList_char_AddHead(StringList* apList, const char* const& arItem, StringList* (*apCreateFn)(const char*, void*), void* apArg)
{
    if (!arItem)
        return;

    if (!apList->m_item) {
        apList->m_item = arItem;
    } else {
        StringList* pNode = apCreateFn ? apCreateFn(apList->m_item, apArg)
                                       : new (MemoryManager::GetSingleton().Allocate(sizeof(StringList), 0, false)) StringListNode(apList->m_item);
        pNode->m_pkNext = apList->m_pkNext;
        apList->m_pkNext = pNode;
        apList->m_item = arItem;
    }
}
}   // namespace ns_BSSimpleList_char_AddHead

// @f4 0x1400ed3e0
namespace ns_Scaleform_SysAllocMalloc_Alloc {
// src: PC_PDB_2019 0x1400ed3e0

namespace Scaleform
{
    class SysAllocMalloc;
}

// The process-wide memory manager. It keeps its state in a static buffer and a
// one-time initialisation fence, and records each request's size and alignment
// in a single byte each.
class MemoryManager
{
    friend class Scaleform::SysAllocMalloc;
protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);
public:
    void* Allocate(unsigned __int64 size, unsigned int align, bool irremovable);
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

namespace Scaleform
{
    class SysAllocMalloc
    {
    public:
        virtual void* Alloc(unsigned __int64 size, unsigned __int64 align);
    };

    void* SysAllocMalloc::Alloc(unsigned __int64 size, unsigned __int64 align)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ((MemoryManager*)MemoryManager_Instance_cbuffer)->Allocate((unsigned char)size, (unsigned char)align, true);
    }
}
}   // namespace ns_Scaleform_SysAllocMalloc_Alloc

// @f4 0x1400ed430
namespace ns_BSTScatterTableHeapAllocator_Allocate_QueuedReference {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, NiPointer<QueuedReference>>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerQueuedReferenceEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerQueuedReferenceEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, NiPointer<QueuedReference>>>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerQueuedReferenceEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_QueuedReference(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerQueuedReferenceEntryAllocator::BSTScatterTableHeapAllocator_Allocate_QueuedReference(uint32_t count)
{
    return GetMemoryManager().Allocate(count * sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerQueuedReferenceEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_QueuedReference

// @f4 0x1400ed510
namespace ns_BSTObjectArena_CancelRefData_BSTObjectArenaScrapAlloc_128_Begin {
struct Page
{
    unsigned char data[0xc00];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0xc00 && page->next)
            where = page->next->data;
        return where;
    }

    Position* BSTObjectArena_CancelRefData_BSTObjectArenaScrapAlloc_128_Begin(Position* result) const;

    uint8_t unknown000[0x8];
    void* owner;
    uint8_t unknown010[0x8];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position* PagedBuffer::BSTObjectArena_CancelRefData_BSTObjectArenaScrapAlloc_128_Begin(Position* result) const
{
    *result = current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
    return result;
}
}   // namespace ns_BSTObjectArena_CancelRefData_BSTObjectArenaScrapAlloc_128_Begin

// @f4 0x1400ed580
namespace ns_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_Begin {
struct Page
{
    unsigned char data[0x30];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x30 && page->next)
            where = page->next->data;
        return where;
    }

    Position* BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_Begin(Position* result) const;

    uint8_t unknown000[0x8];
    void* owner;
    uint8_t unknown010[0x8];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position* PagedBuffer::BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_Begin(Position* result) const
{
    *result = current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
    return result;
}
}   // namespace ns_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_Begin

// @f4 0x1400ed670
namespace ns_BSResource_EntryDBBase_CallFactoryCreate_BSTextureDB {
// A pointer wrapper passed by value.  src: reasoned name
struct TargetRef {
    void* m_pTarget;   // +0x00
};

// Applies the operation to the shifted target.  src: traced callee
extern "C" void BSTextureDB_DBTraits_Create(void* pTarget, void* pArg, void* pValue,
                              void* pExtra);

// Forwards the operation to the target at offset 0x20 of the last argument.
// src: reasoned name
void BSResource_EntryDBBase_CallFactoryCreate_BSTextureDB(void* unused, void* pTarget, void* pArg, void* pValue,
                   TargetRef ref)
{
    (void)unused;

    BSTextureDB_DBTraits_Create(pTarget, pArg, pValue, (char*)ref.m_pTarget + 0x20);
}
}   // namespace ns_BSResource_EntryDBBase_CallFactoryCreate_BSTextureDB

// @f4 0x1400ed6a0
namespace ns_BSResource_EntryDBBase_CallFactoryCreate_BGSCombinedCellGeometryDB {
// The target reference passed by value.  src: reasoned name
struct TargetRef
{
    void* m_pTarget;
};

// Applies the operation to the target.  src: reasoned name
extern "C" void BGSCombinedCellGeometryDB_ModelDB_DBTraits_Create(void* a1, void* a2, void* a3, void* a4);

// Forwards the operation to the target sub-object.
// src: reasoned name
void BSResource_EntryDBBase_CallFactoryCreate_BGSCombinedCellGeometryDB(void* a1, void* a2, void* a3, void* a4, TargetRef ref)
{
    BGSCombinedCellGeometryDB_ModelDB_DBTraits_Create(a2, a3, a4, (char*)ref.m_pTarget + 0x20);
}
}   // namespace ns_BSResource_EntryDBBase_CallFactoryCreate_BGSCombinedCellGeometryDB

// @f4 0x1400ed6d0
namespace ns_BSResource_EntryDBBase_CallFactoryCreate_TRI {
// The target reference passed by value.  src: reasoned name
struct TargetRef
{
    void* m_pTarget;
};

// Applies the operation to the target.  src: reasoned name
extern "C" void BSFaceGenDB_TRI_DBTraits_Create(void* a1, void* a2, void* a3, void* a4);

// Forwards the operation to the target sub-object.
// src: reasoned name
void BSResource_EntryDBBase_CallFactoryCreate_TRI(void* a1, void* a2, void* a3, void* a4, TargetRef ref)
{
    BSFaceGenDB_TRI_DBTraits_Create(a2, a3, a4, (char*)ref.m_pTarget + 0x20);
}
}   // namespace ns_BSResource_EntryDBBase_CallFactoryCreate_TRI

// @f4 0x1400ed700
namespace ns_BSPrecisionTimer_Check {
struct TimeBudget {
    int64_t startedAt;
    int64_t duration;
};
extern int64_t BSPrecisionTimer_GetTimer();
// src: reasoned — tests the signed elapsed time against a stored duration.
bool HasExceededTimeBudget(const TimeBudget* budget)
{
    return BSPrecisionTimer_GetTimer() - budget->startedAt > budget->duration;
}
}   // namespace ns_BSPrecisionTimer_Check

// @f4 0x1400ed810
namespace ns_BSTObjectArena_CancelRefData_BSTObjectArenaScrapAlloc_128_Clear {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct RefObjA {
    virtual void Destroy(uint32_t flags);
    uint8_t pad08[0x28];
    volatile long refCount;

    uint32_t DecRef() {
        uint32_t r = (uint32_t)_InterlockedDecrement(&refCount);
        if (r == 0) {
            Destroy(1);
        }
        return r;
    }
};

struct RefSubB {
    virtual void v0();
    virtual void DeleteThis();
    volatile long refCount;

    void DecRef() {
        long prev = _InterlockedExchangeAdd(&refCount, -1);
        if (((prev - 1) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};

struct RefObjB {
    uint8_t pad00[0x20];
    RefSubB sub;

    void DecRef() {
        sub.DecRef();
    }
};

struct Item {
    uint64_t f00;
    RefObjB* pB;
    RefObjA* pA;

    ~Item() {
        if (pA) {
            pA->DecRef();
        }
        if (pB) {
            pB->DecRef();
        }
    }
};

struct Page {
    Item items[128];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == tail) {
            headPtr = 0;
            curItem = 0;
            tailNext = &head;
            tail = 0;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Releases queued reference-counted entries and optionally frees active and free-list pages.
// src: PC_PDB_2019 0x1400ed810
void ChunkQueue::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[128]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != 0) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = 0;
    headPtr = 0;
    curItem = 0;
    tailNext = &head;
    if (freePages) {
        while (freeList != 0) {
            Page* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_CancelRefData_BSTObjectArenaScrapAlloc_128_Clear

// @f4 0x1400ed9a0
namespace ns_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_Clear {
class BSFixedString_dtor_
{
public:
    ~BSFixedString_dtor_();
    const char* data;
};

struct Block
{
    BSFixedString_dtor_* Items() { return (BSFixedString_dtor_*)items; }

    uint64_t items[6];              // 0x00
    Block* next;          // 0x30
};

struct StringQueue
{
    void* unk00;                                // 0x00
    Block* head;                      // 0x08
    Block** tailLink;                 // 0x10
    Block* tail;                      // 0x18
    Block* freeList;                  // 0x20
    BSFixedString_dtor_* writePtr;      // 0x28
    BSFixedString_dtor_* readPtr;       // 0x30
    uint32_t count;                             // 0x38

    void BSTObjectArenaScrapAlloc_Deallocate(Block* block);

    void PopBlock(bool freeBlock)
    {
        Block* next = head->next;
        if (head == tail)
        {
            writePtr = 0;
            readPtr = 0;
            tailLink = &head;
            tail = 0;
        }
        else
            readPtr = next->Items();
        if (freeBlock)
            BSTObjectArenaScrapAlloc_Deallocate(head);
        else
        {
            head->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_Clear(bool freeBlocks);
};

void StringQueue::BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_Clear(bool freeBlocks)
{
    while (count)
    {
        readPtr->~BSFixedString_dtor_();
        Block* block = head;
        ++readPtr;
        if (readPtr >= (BSFixedString_dtor_*)&block->next)
            PopBlock(freeBlocks);
        --count;
    }
    while (head)
        PopBlock(freeBlocks);
    tail = 0;
    writePtr = 0;
    readPtr = 0;
    tailLink = &head;
    if (freeBlocks)
    {
        while (freeList)
        {
            Block* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_Clear

// @f4 0x1400edb70
namespace ns_BSTObjectArena_CancelRefData_BSTObjectArenaScrapAlloc_128_ClearFront {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x8];
    Object6* m8; // +0x8
    uint8_t pad10[0x20];
    Object2* m30; // +0x30
    int m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x8];
    Object4* m8; // +0x8
    Object3* m10; // +0x10
};

struct Object3
{
    virtual void vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object6
{
    uint8_t pad0[0xc00];
    unsigned char mc00; // +0xc00
};


void BSTObjectArena_CancelRefData_BSTObjectArenaScrapAlloc_128_RemoveHeadPage(Object*, int);

void BSTObjectArena_CancelRefData_BSTObjectArenaScrapAlloc_128_ClearFront(Object* abFreeMemory, unsigned char apArg1)
{
    Object2* value4 = abFreeMemory->m30;
    if (abFreeMemory->m30->m10 != 0)
    {
        void* value = abFreeMemory->m30;
        Object3* value2 = abFreeMemory->m30->m10;
        long count0 = _InterlockedDecrement((long*)&abFreeMemory->m30->m10->m30);
        if (count0 == 0)
        {
            value2->vf0(-1 + 2);
        }
        value4 = (Object2*)value;
    }
    int value8 = -1;
    if (value4->m8 != 0)
    {
        Object5* sub = (Object5*)&value4->m8->m20;
        long result2 = _InterlockedDecrement((long*)&sub->m8);
        if (((result2) & 0x3ff) == 0)
        {
            sub->vf1();
        }
        value8 = result2;
    }
    Object6* value9 = abFreeMemory->m8;
    (*(__int64*)&abFreeMemory->m30) += 0x18;
    if ((void*)abFreeMemory->m30 >= (void*)&value9->mc00)
    {
        BSTObjectArena_CancelRefData_BSTObjectArenaScrapAlloc_128_RemoveHeadPage(abFreeMemory, apArg1);
    }
    --abFreeMemory->m38;
}
}   // namespace ns_BSTObjectArena_CancelRefData_BSTObjectArenaScrapAlloc_128_ClearFront

// @f4 0x1400edc10
namespace ns_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_ClearFront {
// BSFixedString_dtor is a one-instruction thunk to BSStringPool_Entry_Release in the executable.
extern "C" void BSFixedString_dtor(void* item);
extern "C" void BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_RemoveHeadPage(void* self, bool flag);

// A fixed-size window of eight-byte entries with a move-on helper.
struct Owner {
    uint64_t unk00;   // 0x00
    uint8_t* data;    // 0x08
    uint64_t unk10;   // 0x10
    uint64_t unk18;   // 0x18
    uint64_t unk20;   // 0x20
    uint64_t unk28;   // 0x28
    uint8_t* cursor;  // 0x30
    uint32_t count;   // 0x38
};

void BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_ClearFront(Owner* self, bool flag)
{
    BSFixedString_dtor(self->cursor);
    self->cursor += 8;
    if (self->cursor >= self->data + 0x30)
        BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_RemoveHeadPage(self, flag);
    --self->count;
}
}   // namespace ns_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_ClearFront

// @f4 0x1400ee160
namespace ns_BSTScatterTableHeapAllocator_Deallocate_QueuedReference {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


void BSTScatterTableHeapAllocator_Deallocate_QueuedReference(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_QueuedReference

// @f4 0x1400ee1a0
namespace ns_BSResource_REntryCache_Destroy_Data {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSResource_EntryBase_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Runs the finaliser and hands the block to the default allocator.
void BSResource_REntryCache_Destroy_Data(void* unused, void* object)
{
    if (object == nullptr)
        return;

    BSResource_EntryBase_dtor(object);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
}
}   // namespace ns_BSResource_REntryCache_Destroy_Data

// @f4 0x1400ee1f0
namespace ns_BSResource_REntryCache_Destroy_ModelDB {
// BSResource_REntryCache_Destroy_ModelDB: deleter for pooled entries. Destroys the entry's data member, then the entry
// itself, and returns the block to the pool.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

struct EntryData
{
    unsigned char pad00[0x8];
};

struct PooledEntry
{
    unsigned char pad00[0x20];
    EntryData data;
};

void BGSCombinedCellGeometryDB_ModelDB_DBTraits_StorageType_dtor(EntryData* a_data);
void BSResource_EntryBase_dtor(PooledEntry* a_entry);

struct PooledEntryDeleter
{
    void BSResource_REntryCache_Destroy_ModelDB(PooledEntry* a_entry);
};

void PooledEntryDeleter::BSResource_REntryCache_Destroy_ModelDB(PooledEntry* a_entry)
{
    if (a_entry) {
        BGSCombinedCellGeometryDB_ModelDB_DBTraits_StorageType_dtor(&a_entry->data);
        BSResource_EntryBase_dtor(a_entry);
        if (MemoryManager_Instance_uiinitFence.state != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, a_entry, 0);
    }
}
}   // namespace ns_BSResource_REntryCache_Destroy_ModelDB

// @f4 0x1400ee290
namespace ns_BSResource_REntryCache_Destroy_NiNode {
struct Arg1;
class Type1_20;

struct Arg1
{
	char pad00[0x20];
	Type1_20* p20;
};

class Type1_20
{

public:
	virtual void V0();
	virtual void V1();
	volatile long u8;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void BSResource_EntryBase_dtor(Arg1*);
void MemoryManager_UpdateInitState(void*, void*);

void BSResource_REntryCache_Destroy_NiNode(void*, Arg1* apArg1)
{
	if (apArg1)
	{
	Type1_20* v0 = apArg1->p20;
	if (v0)
	{
	if (!_InterlockedDecrement(&v0->u8))
	{
	v0->V1();
	}
	}
	BSResource_EntryBase_dtor(apArg1);
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate(apArg1, false);
	}
}
}   // namespace ns_BSResource_REntryCache_Destroy_NiNode

// @f4 0x1400ee3c0
namespace ns_BSQueuedResourceCollection_DoClearHandles_BSTextureDB_2 {
void BSTArray_Clear_BSTextureDB_48(void*, bool);

void BSQueuedResourceCollection_DoClearHandles_BSTextureDB_2(void* apArg1)
{
    BSTArray_Clear_BSTextureDB_48((uint8_t*)apArg1 + 0x88, true);
}
}   // namespace ns_BSQueuedResourceCollection_DoClearHandles_BSTextureDB_2

// @f4 0x1400ee3d0
namespace ns_BSQueuedResourceCollection_DoForceLoad_BSTextureDB_2 {
void BSQueuedResourceCollection_ProcessBusyHandles_lambda_1b9035d8(void* apThis, void* apOut);

void BSQueuedResourceCollection_DoForceLoad_BSTextureDB_2(char* apThis)
{
	char acBuffer[8];
	BSQueuedResourceCollection_ProcessBusyHandles_lambda_1b9035d8(apThis, acBuffer);
	*reinterpret_cast<int*>(apThis + 0x78) = 0;
}
}   // namespace ns_BSQueuedResourceCollection_DoForceLoad_BSTextureDB_2

// @f4 0x1400ee3f0
namespace ns_BSQueuedResourceCollection_DoGetBusyHandleCount_BSTextureDB_2 {
struct UnkTarget
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    volatile unsigned int flags;  // 0x0C, state in bits 28-30
};

struct UnkSlot
{
    UnkTarget* target;  // 0x00
    void* data;         // 0x08
    unsigned int next;  // 0x10, 0xFFFFFFFF ends the chain
};

// Small array: bit 31 of capacity set means the slots are stored in place.
struct UnkSlotArray
{
    unsigned int capacity;  // 0x00
    UnkSlot* heapSlots;     // 0x08

    UnkSlot* Slots()
    {
        return (capacity & 0x80000000) ? reinterpret_cast<UnkSlot*>(&heapSlots) : heapSlots;
    }
};

struct UnkSlotList
{
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned long long unk40;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
    unsigned long long unk60;
    unsigned long long unk68;
    unsigned long long unk70;
    int count;                // 0x78
    unsigned int unk7C;
    unsigned long long unk80;
    UnkSlotArray slots;       // 0x88
    unsigned long long unk98;
    unsigned long long unkA0;
    unsigned long long unkA8;
    unsigned long long unkB0;
    unsigned long long unkB8;
    unsigned long long unkC0;
    unsigned int head;        // 0xC8
};

// Unlinks every slot whose target is missing or not in state 1 or 2; returns the remaining count.
int BSQueuedResourceCollection_DoGetBusyHandleCount_BSTextureDB_2(UnkSlotList* list)
{
    unsigned int* link = &list->head;
    for (unsigned int index = list->head; index != 0xFFFFFFFF; index = *link)
    {
        UnkTarget* target = list->slots.Slots()[index].target;
        if (target)
        {
            unsigned int state = target->flags & 0x70000000;
            if (state == 0x10000000 || state == 0x20000000)
            {
                link = &list->slots.Slots()[index].next;
                continue;
            }
        }
        *link = list->slots.Slots()[index].next;
        --list->count;
    }
    return list->count;
}
}   // namespace ns_BSQueuedResourceCollection_DoGetBusyHandleCount_BSTextureDB_2

// @f4 0x1400ee490
namespace ns_BSTextureDB_QueuedHandlesWithCallback_DoOnCollectionFinished {
typedef void (*CompletionCallback)(void*);

extern "C" void BSQueuedResourceCollectionBase_DoOnCollectionFinished(void* self);

// src: reasoned name, performs the base operation and invokes the optional completion callback.
void CompleteOperation(void* self)
{
    BSQueuedResourceCollectionBase_DoOnCollectionFinished(self);

    unsigned char* object = static_cast<unsigned char*>(self);
    CompletionCallback callback = *reinterpret_cast<CompletionCallback*>(object + 0xd8);
    if (callback)
        callback(*reinterpret_cast<void**>(object + 0xd0));
}
}   // namespace ns_BSTextureDB_QueuedHandlesWithCallback_DoOnCollectionFinished

// @f4 0x1400ee4c0
namespace ns_QueuedHead_DoOnTaskFinished {
// Does nothing (an empty override or callback).
void QueuedHead_DoOnTaskFinished()
{
}
}   // namespace ns_QueuedHead_DoOnTaskFinished

// @f4 0x1400ee4d0
namespace ns_BSQueuedResourceCollection_DoRegisterPostFlush_BSTextureDB_2 {
struct Object {
    uint8_t unk00[0xf];
    uint8_t unk0F;
    uint8_t unk10[0x50];
    void* member60;
};

struct Manager;
extern Manager* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_IEntryDB_RegisterPostFlushNotify(Manager* manager, void** member, uint8_t value);

// Passes the object's member at +0x60 and its byte at +0xF to the global manager.
void BSQueuedResourceCollection_DoRegisterPostFlush_BSTextureDB_2(Object* object)
{
    BSResource_IEntryDB_RegisterPostFlushNotify(BSTSingletonSDMBase_pinstanceS_BSTextureDB, object ? &object->member60 : nullptr, object->unk0F);
}
}   // namespace ns_BSQueuedResourceCollection_DoRegisterPostFlush_BSTextureDB_2

// @f4 0x1400ee4f0
namespace ns_BSTHashMapBase_End_TESObjectREFR {
void** BSTHashMapBase_End_TESObjectREFR(char* apThis, void** apOut)
{
	char* pBase = *reinterpret_cast<char**>(apThis + 0x28);
	if (pBase)
	{
		char* pEnd = pBase + *reinterpret_cast<unsigned int*>(apThis + 0xc) * 24ull;
		apOut[0] = pEnd;
		apOut[1] = pEnd;
		return apOut;
	}
	apOut[0] = 0;
	apOut[1] = 0;
	return apOut;
}
}   // namespace ns_BSTHashMapBase_End_TESObjectREFR

// @f4 0x1400ee520
namespace ns_BSTObjectArena_CancelRefData_BSTObjectArenaScrapAlloc_128_End {
uint64_t BSTObjectArena_CancelRefData_BSTObjectArenaScrapAlloc_128_End(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (value1 == 0) {
        *reinterpret_cast<uint64_t*>(arg2) = value2;
        *reinterpret_cast<uint64_t*>(arg2 + 0x8) = 0;
        return arg2;
    }
    if (value2 < (value1 + 0xc00)) {
        *reinterpret_cast<uint64_t*>(arg2) = value2;
        *reinterpret_cast<uint64_t*>(arg2 + 0x8) = 0;
        return arg2;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>((value1 + 0xc00));
    *reinterpret_cast<uint64_t*>(arg2) = (value3 != 0) ? value3 : value2;
    *reinterpret_cast<uint64_t*>(arg2 + 0x8) = 0;
    return arg2;
}
}   // namespace ns_BSTObjectArena_CancelRefData_BSTObjectArenaScrapAlloc_128_End

// @f4 0x1400ee560
namespace ns_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_End {
uint64_t BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_End(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (value1 == 0) {
        *reinterpret_cast<uint64_t*>(arg2) = value2;
        *reinterpret_cast<uint64_t*>(arg2 + 0x8) = 0;
        return arg2;
    }
    if (value2 < (value1 + 0x30)) {
        *reinterpret_cast<uint64_t*>(arg2) = value2;
        *reinterpret_cast<uint64_t*>(arg2 + 0x8) = 0;
        return arg2;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>((value1 + 0x30));
    *reinterpret_cast<uint64_t*>(arg2) = (value3 != 0) ? value3 : value2;
    *reinterpret_cast<uint64_t*>(arg2 + 0x8) = 0;
    return arg2;
}
}   // namespace ns_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_End

// @f4 0x1400ee590
namespace ns_BSTScatterTableBase_EndImpl_ModelLoader {
struct E24 { uint64_t a, b, c; };
struct EntryRange24 { E24* first; E24* last; };
struct EntryTable24 { uint32_t pad; uint32_t index; uint64_t pad2[3]; E24* data; EntryRange24 GetRangeAtIndex() const; };
EntryRange24 EntryTable24::GetRangeAtIndex() const { EntryRange24 r; if (data) { E24* p = data + index; r.first = p; r.last = p; } else { r.first = 0; r.last = 0; } return r; }
}   // namespace ns_BSTScatterTableBase_EndImpl_ModelLoader

// @f4 0x1400ee5c0
namespace ns_BSTScatterTableBase_EndImpl_ModelLoader_2 {
struct E24 { uint64_t a, b, c; };
struct EntryRange24 { E24* first; E24* last; };
struct EntryTable24 { uint32_t pad; uint32_t index; uint64_t pad2[3]; E24* data; EntryRange24 GetRangeAtIndex() const; };
EntryRange24 EntryTable24::GetRangeAtIndex() const { EntryRange24 r; if (data) { E24* p = data + index; r.first = p; r.last = p; } else { r.first = 0; r.last = 0; } return r; }
}   // namespace ns_BSTScatterTableBase_EndImpl_ModelLoader_2

// @f4 0x1400ee5f0
namespace ns_BSResource_Streamer_EntryToTableIndex_BGSCombinedCellGeometryDB {
unsigned int BSResource_Streamer_EntryToTableIndex_BGSCombinedCellGeometryDB(unsigned __int64 auiArg0)
{

	return (unsigned int)(auiArg0 >> 4) & 0x1fff;
}
}   // namespace ns_BSResource_Streamer_EntryToTableIndex_BGSCombinedCellGeometryDB

// @f4 0x1400ee600
namespace ns_BSResource_Streamer_EntryToTableIndex_BSTSmartPointer {
unsigned int BSResource_Streamer_EntryToTableIndex_BSTSmartPointer(unsigned __int64 auiArg0)
{

	return (unsigned int)(auiArg0 >> 4) & 0x3ff;
}
}   // namespace ns_BSResource_Streamer_EntryToTableIndex_BSTSmartPointer

// @f4 0x1400ee610
namespace ns_BSResource_Streamer_EntryToTableIndex_NiPointer {
unsigned int BSResource_Streamer_EntryToTableIndex_NiPointer(unsigned __int64 auiArg0)
{

	return (unsigned int)(auiArg0 >> 4) & 0x7ff;
}
}   // namespace ns_BSResource_Streamer_EntryToTableIndex_NiPointer

// @f4 0x1400ee620
namespace ns_AttachDistant3DTask_Finish {
// Does nothing (an empty override or callback).
void AttachDistant3DTask_Finish()
{
}
}   // namespace ns_AttachDistant3DTask_Finish

// @f4 0x1400ee630
namespace ns_BSResource_EntryDBBase_FlushReleaseQueue_BSModelDB {
uint64_t BSResource_EntryBucketQueue_Process_lambda_73303f84(uint64_t, uint64_t);

uint64_t BSResource_EntryDBBase_FlushReleaseQueue_BSModelDB(uint64_t arg1)
{
    uint64_t outputValue1;
    outputValue1 = arg1;
    const uint64_t callResult1 = BSResource_EntryBucketQueue_Process_lambda_73303f84((arg1 + 0x88600), reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult1;
}
}   // namespace ns_BSResource_EntryDBBase_FlushReleaseQueue_BSModelDB

// @f4 0x1400ee650
namespace ns_BSResource_EntryDB_BSModelDB_DBTraits_FlushReleases_bool {
extern "C" void BSResource_EntryBucketQueue_Process_lambda_73303f84(void* destination, uint8_t** source);

// src: reasoned name
void ProcessEmbeddedRegion(uint8_t* object, bool repeat)
{
    if (repeat) {
        uint8_t* source = object + 0x100;
        uint8_t* destination = source + 0x88600;
        uint64_t remaining = 0x200;
        do {
            BSResource_EntryBucketQueue_Process_lambda_73303f84(destination, &source);
        } while (--remaining);
    } else {
        uint8_t* source = object + 0x100;
        BSResource_EntryBucketQueue_Process_lambda_73303f84(source + 0x88600, &source);
    }
}
}   // namespace ns_BSResource_EntryDB_BSModelDB_DBTraits_FlushReleases_bool

// @f4 0x1400ee780
namespace ns_BSResource_EntryDB_BGSCombinedCellGeometryDB_ModelDB_DBTraits_Force {
// Handle whose state lives in the top three bits of its word at +0x0c.
struct HandleStateWord
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t state0c;
};

void BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB(void* arena, HandleStateWord* object);

// Moves the handle out of its pending state; non-zero when it ends up free.
uint32_t BSResource_EntryDB_BGSCombinedCellGeometryDB_ModelDB_DBTraits_Force(uint8_t* arena, HandleStateWord** slot)
{
    HandleStateWord* object = *slot;
    uint32_t result = 0;

    uint32_t state = object->state0c & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB(arena + 0x100, object);

        state = object->state0c & 0x70000000;
        if (state != 0x30000000 && state != 0x40000000)
            result = 1;
    }

    return result;
}
}   // namespace ns_BSResource_EntryDB_BGSCombinedCellGeometryDB_ModelDB_DBTraits_Force

// @f4 0x1400ee7e0
namespace ns_BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits_Force {
// Handle whose state lives in the top three bits of its word at +0x0c.
struct HandleStateWord
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t state0c;
};

void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(void* arena, HandleStateWord* object);

// Moves the handle out of its pending state; non-zero when it ends up free.
uint32_t BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits_Force(uint8_t* arena, HandleStateWord** slot)
{
    HandleStateWord* object = *slot;
    uint32_t result = 0;

    uint32_t state = object->state0c & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(arena + 0x100, object);

        state = object->state0c & 0x70000000;
        if (state != 0x30000000 && state != 0x40000000)
            result = 1;
    }

    return result;
}
}   // namespace ns_BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits_Force

// @f4 0x1400ee840
namespace ns_BSQueuedResourceCollection_ForceLoad_BSTextureDB_2 {
void BSQueuedResourceCollection_ProcessBusyHandles_lambda_1b9035d8(void* apThis, void* apOut);

void BSQueuedResourceCollection_ForceLoad_BSTextureDB_2(char* apThis)
{
	char acBuffer[8];
	BSQueuedResourceCollection_ProcessBusyHandles_lambda_1b9035d8(apThis, acBuffer);
	*reinterpret_cast<int*>(apThis + 0x78) = 0;
}
}   // namespace ns_BSQueuedResourceCollection_ForceLoad_BSTextureDB_2

// @f4 0x1400ee860
namespace ns_BSResource_EntryDBBase_ForceLoadEntry_BSTextureDB {
struct LocalString
{
    uint64_t unk00;
    uint64_t unk08;
};

struct LookupOptions
{
    uint64_t unk00;
    uint8_t unk08;
};

struct OwnerObject
{
    uint8_t unk00[0x100];
    uint64_t table;
};

void BSFixedString_ctor(void* str);
void* BSResource_Streamer_PopMatchingEntry_NiTexture(void* table, void* key, LookupOptions* options);
void BSResource_EntryDBBase_LoadEntryFromQueue_BSTextureDB(OwnerObject* owner, void* key, LookupOptions* options, void* unused);
void BSFixedString_dtor(void**);

void BSResource_EntryDBBase_ForceLoadEntry_BSTextureDB(OwnerObject* owner, void* key)
{
    LocalString localString;
    LookupOptions options;
    options.unk00 = 0;
    options.unk08 = 1;

    BSFixedString_ctor(&localString);

    void* entry = BSResource_Streamer_PopMatchingEntry_NiTexture((void*)((uint8_t*)owner + 0x100), key, &options);
    if (entry != 0)
        BSResource_EntryDBBase_LoadEntryFromQueue_BSTextureDB(owner, key, &options, 0);

    BSFixedString_dtor((void**)&localString);
}
}   // namespace ns_BSResource_EntryDBBase_ForceLoadEntry_BSTextureDB

// @f4 0x1400ee8d0
namespace ns_BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB {
extern "C" {
void BGSCombinedCellGeometryDB_ModelDB_DBTraits_ArgsType_ctor(void* entry);
void BSFixedString_ctor(void* guard);
void* BSResource_Streamer_PopMatchingEntry_BGSCombinedCellGeometryDB(void* index, const void* key, void* entry);
void BSResource_EntryDBBase_LoadEntryFromQueue_BGSCombinedCellGeometryDB(void* owner, const void* key, void* entry, uint32_t flags);
void BSFixedString_dtor(void* guard);
void BGSCombinedCellGeometryDB_ModelDB_DBTraits_ArgsType_dtor(void* entry);
}

// src: reasoned name
void ProcessIndexedEntry(void* owner, const void* key)
{
    uint64_t storage[4];
    BGSCombinedCellGeometryDB_ModelDB_DBTraits_ArgsType_ctor(storage);
    BSFixedString_ctor(&storage[3]);
    if (BSResource_Streamer_PopMatchingEntry_BGSCombinedCellGeometryDB(static_cast<uint8_t*>(owner) + 0x100, key, storage)) {
        BSResource_EntryDBBase_LoadEntryFromQueue_BGSCombinedCellGeometryDB(owner, key, storage, 0);
    }
    BSFixedString_dtor(&storage[3]);
    BGSCombinedCellGeometryDB_ModelDB_DBTraits_ArgsType_dtor(storage);
}
}   // namespace ns_BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB

// @f4 0x1400ee940
namespace ns_BSResource_EntryDBBase_ForceLoadEntry_ModelLoader {
struct Object;

struct Object
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

struct StackObj20
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t mc;
    uint8_t mc_hi; // +0xc
    unsigned char me; // +0xe
};

void BSResource_EntryDBBase_LoadEntryFromQueue_BSFaceGenDB(void*, void*, void*, int);
void* BSResource_Streamer_PopMatchingEntry_BSTSmartPointer(void*, void*, void*);
void BSFixedString_ctor(void*);
void BSFixedString_dtor(void*);

void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(Object* apEntry, void* apArg1)
{
    StackObj20 tmp;
    unsigned char tmp2[16];
    BSFixedString_ctor(&tmp);
    tmp.m8 = 0;
    tmp.mc = 0x0; tmp.mc_hi = 0x0;
    tmp.me = 0;
    BSFixedString_ctor(tmp2);
    if ((BSResource_Streamer_PopMatchingEntry_BSTSmartPointer(&apEntry->m100, apArg1, &tmp)) != 0)
    {
        BSResource_EntryDBBase_LoadEntryFromQueue_BSFaceGenDB(apEntry, apArg1, &tmp, 0);
    }
    BSFixedString_dtor(tmp2);
    BSFixedString_dtor(&tmp);
}
}   // namespace ns_BSResource_EntryDBBase_ForceLoadEntry_ModelLoader

// @f4 0x1400ee9d0
namespace ns_Scaleform_SysAllocMalloc_Free {
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_Deallocate(uint64_t, uint64_t, uint8_t);
extern void MemoryManager_UpdateInitState(uint64_t, uint64_t);

void Scaleform_SysAllocMalloc_Free(uint64_t argument1,int64_t argument2)
{
  if (argument2 != 0) {
    if (MemoryManager_Instance_uiinitFence != 2) {
      MemoryManager_UpdateInitState((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(&MemoryManager_Instance_uiinitFence));
    }
    MemoryManager_Deallocate((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(argument2), (uint8_t)(1));
  }
  return;
}
}   // namespace ns_Scaleform_SysAllocMalloc_Free

// @f4 0x1400eea50
namespace ns_BSQueuedResourceCollection_GenerateKey_BSTextureDB_2 {
extern volatile long IOTask_iStaticCounter;
extern volatile long IOTask_iStaticOffset;

union QueueKey {
    uint64_t value;
    struct { uint16_t sequence; uint16_t serialLow; uint16_t serialHigh; uint8_t type; uint8_t priority; } parts;
};

namespace BSResource { template<class Traits> class EntryDB; }
namespace BSTextureDB { struct DBTraits; }
template<class Database, unsigned Capacity>
class BSQueuedResourceCollection {
public:
    virtual void GenerateKey();
    QueueKey key;
};

// src: PC_PDB_2019 0x1400eea50
template<>
void BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 2>::GenerateKey() {
    const unsigned int sequence = _InterlockedIncrement(&IOTask_iStaticCounter);
    const unsigned char priority = key.parts.priority;
    const unsigned int serial = _InterlockedIncrement(&IOTask_iStaticOffset);
    key.value = static_cast<unsigned short>(sequence) + ((uint64_t(1) << 48) + ((int64_t(serial) << 16) + (uint64_t(priority) << 56)));
}
}   // namespace ns_BSQueuedResourceCollection_GenerateKey_BSTextureDB_2

// @f4 0x1400eeaa0
namespace ns_TESObjectWEAP_Get1stPersonModel {
struct Obj {
    char m_pad_0x0[0x2d0];
    void* m_value;
};

void* TESObjectWEAP_Get1stPersonModel(Obj* self) { return self->m_value; }
}   // namespace ns_TESObjectWEAP_Get1stPersonModel

// @f4 0x1400eeab0
namespace ns_BSFaceGenNiNode_GetAnimationData {
struct Obj { char m_pad[1]; };
Obj* BSFaceGenNiNode_GetAnimationData(Obj* self) { return (Obj*)((char*)self + 0x170); }
}   // namespace ns_BSFaceGenNiNode_GetAnimationData

// @f4 0x1400eeac0
namespace ns_BSTHashMapBase_GetAt_TESObjectREFR_QueuedReference_BSTScatterTableHeapAllocator {
class QueuedReference {
public:
    virtual void Release(int deleteFlags);
    uint64_t queueData[5];
    volatile long referenceCount;
};

struct QueueEntry {
    uint32_t handle;
    QueuedReference* value;
};

struct QueueIterator {
    const QueueEntry* current;
};

struct QueueMap {
    void BSTHashMapBase_GetAt_TESObjectREFR_QueuedReference_BSTScatterTableHeapAllocator(const QueueIterator& position, uint32_t& handle, QueuedReference*& value);
};

void QueueMap::BSTHashMapBase_GetAt_TESObjectREFR_QueuedReference_BSTScatterTableHeapAllocator(const QueueIterator& position, uint32_t& handle, QueuedReference*& value)
{
    if (!position.current) {
        return;
    }

    handle = position.current->handle;
    QueuedReference* previous = value;
    QueuedReference* incoming = position.current->value;
    if (previous == incoming) {
        return;
    }

    if (incoming) {
        _InterlockedIncrement(&incoming->referenceCount);
    }
    value = incoming;
    if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
        previous->Release(1);
    }
}
}   // namespace ns_BSTHashMapBase_GetAt_TESObjectREFR_QueuedReference_BSTScatterTableHeapAllocator

// @f4 0x1400eeb00
namespace ns_BSTHashMapBase_GetAt_BSPointerHandle_TESObjectREFR_QueuedReference {
struct HashTable;

void BSCRC32_GenerateCRC_2(uint32_t& hash, uint32_t keyValue, uint32_t seed);
bool BSTScatterTableKernel_GetAt_ModelLoader(HashTable* table, void* entries, uint32_t hash, const uint32_t* key, void* value);

struct HashTable
{
    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

bool BSTHashMapBase_GetAt_BSPointerHandle_TESObjectREFR_QueuedReference(TableOwner* owner, const uint32_t* key, void* value)
{
    HashTable* table = &owner->table;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(hash, *key, 0);
    return BSTScatterTableKernel_GetAt_ModelLoader(table, table->entries, hash, key, value);
}
}   // namespace ns_BSTHashMapBase_GetAt_BSPointerHandle_TESObjectREFR_QueuedReference

// @f4 0x1400eeb60
namespace ns_BSTScatterTableKernel_GetAt_ModelLoader_2 {
// One entry of the hash map: key, value, chain link.
struct Entry {
    uint32_t key;            // 00
    void* value;             // 08
    Entry* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry* sentinel;   // 10 (end of chain)

    Entry* BSTScatterTableKernel_GetAt_ModelLoader_2(Entry* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry* ScatterTable::BSTScatterTableKernel_GetAt_ModelLoader_2(Entry* entries, uint32_t hash, const uint32_t& key)
{
    Entry* result = NULL;
    if (entries != NULL)
    {
        Entry* entry = &entries[hash & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_ModelLoader_2

// @f4 0x1400eec00
namespace ns_BSTScatterTableBase_GetAtImpl_QueuedReference {
struct Source;
struct Owner;

void BSCRC32_GenerateCRC_2(uint32_t& result, uint32_t value, uint32_t seed);
bool BSTScatterTableKernel_GetAt_ModelLoader(Owner* owner, void* field, uint32_t hash, Source* source, void* extra);

struct Source
{
    uint32_t unknown000;
};

struct Owner
{
    uint8_t unknown000[0x20];
    void* unknown020;
};

bool BSTScatterTableBase_GetAtImpl_QueuedReference(Owner* owner, Source* source, void* extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(hash, source->unknown000, 0);
    return BSTScatterTableKernel_GetAt_ModelLoader(owner, owner->unknown020, hash, source, extra);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_QueuedReference

// @f4 0x1400eed40
namespace ns_BSTScatterTableKernel_GetNewEntry_QueuedReference {
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, NiPointer<QueuedReference>>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerQueuedReferenceEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerQueuedReferenceEntry* next;
};

// BSTScatterTableKernel for keys BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>> and values NiPointer<QueuedReference>: the counts of a hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerQueuedReferenceEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerQueuedReferenceEntry* BSTScatterTableKernel_GetNewEntry_QueuedReference(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerQueuedReferenceEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerQueuedReferenceEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerQueuedReferenceEntryKernel::BSTScatterTableKernel_GetNewEntry_QueuedReference(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerQueuedReferenceEntry* entries)
{
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerQueuedReferenceEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_QueuedReference

// @f4 0x1400eeeb0
namespace ns_TESRace_GetTESModel_ModelLoader {
struct TextStorage;

struct TextHandle
{
    TextStorage* storage;
};

struct TextEntry
{
    uint64_t entryKey;
    TextHandle text;
    uint64_t metadata10;
    uint64_t metadata18;
    uint64_t metadata20;
    uint64_t metadata28;
};

uint32_t BSFixedString_QLength(const TextHandle* text);

TextEntry* TESRace_GetTESModel_ModelLoader(TextEntry* entries, int32_t index, bool alternate)
{
    const ptrdiff_t entryIndex = index;
    TextEntry* entry = entries + (alternate ? entryIndex + 6 : entryIndex + 4);
    return !BSFixedString_QLength(&entry->text) ? entries + 4 : entry;
}
}   // namespace ns_TESRace_GetTESModel_ModelLoader

// @f4 0x1400ef000
namespace ns_BSTScatterTableDefaultHashPolicy_Hash_BSPointerHandle_TESObjectREFR {
void BSCRC32_GenerateCRC_2(int* apOut, int aiA, int aiB);

int BSTScatterTableDefaultHashPolicy_Hash_BSPointerHandle_TESObjectREFR(void* apThis, int* apValue)
{
	int iResult;
	BSCRC32_GenerateCRC_2(&iResult, *apValue, 0);
	return iResult;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_Hash_BSPointerHandle_TESObjectREFR

// @f4 0x1400ef070
namespace ns_Scaleform_GFx_System_Init_ModelLoader {
void Scaleform_GFx_System_Init_MemoryHeap(void* settings, void* object);

struct Settings {
    uint32_t unknown000;
    uint8_t unknown004[0x04];
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
    uint64_t unknown030;
    uint64_t unknown038;
};

void Scaleform_GFx_System_Init_ModelLoader(void* object)
{
    Settings settings;
    settings.unknown000 = 0;
    settings.unknown008 = 0x10;
    settings.unknown010 = 0x4000;
    settings.unknown018 = 0x4000;
    settings.unknown020 = 0x40000;
    settings.unknown028 = 0;
    settings.unknown030 = 1;
    settings.unknown038 = 0;
    Scaleform_GFx_System_Init_MemoryHeap(&settings, object);
}
}   // namespace ns_Scaleform_GFx_System_Init_ModelLoader

// @f4 0x1400ef0c0
namespace ns_Scaleform_System_Init_ModelLoader {
void Scaleform_System_Init_MemoryHeap(void* settings, void* object);

struct Settings {
    uint32_t unknown000;
    uint8_t unknown004[0x04];
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
    uint64_t unknown030;
    uint64_t unknown038;
};

void Scaleform_System_Init_ModelLoader(void* object)
{
    Settings settings;
    settings.unknown000 = 0;
    settings.unknown008 = 0x10;
    settings.unknown010 = 0x4000;
    settings.unknown018 = 0x4000;
    settings.unknown020 = 0x40000;
    settings.unknown028 = 0;
    settings.unknown030 = 1;
    settings.unknown038 = 0;
    Scaleform_System_Init_MemoryHeap(&settings, object);
}
}   // namespace ns_Scaleform_System_Init_ModelLoader

// @f4 0x1400ef170
namespace ns_BSTIntrusiveRBTree_Insert_ModelDB {
namespace BGSCombinedCellGeometryDB { namespace ModelDB { struct DBTraits { struct StorageType {}; }; } }

namespace BSResource {
template <class T, class U> class Entry {};
template <class T> class EntryDB {};
template <class T, class U> struct EntryDBTraits { struct CArgs {}; };
template <class T, class U> class RHandleType {};

template <class HandleT, uint32_t N>
struct StreamerTraits {
    struct StreamRequest {
        uint64_t KeyHigh;
        uint64_t KeyLow;
        StreamRequest* pLeft;
        StreamRequest* pRight;
        StreamRequest** ppRoot;
        uint64_t ParentAndBlack;
        StreamRequest** ppTableSlot;
        void* pEntry;
    };

    struct StreamRequestKey {
        const StreamRequest* pReq;

        explicit StreamRequestKey(const StreamRequest* req) : pReq(req) {}

        bool operator<(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow < o.pReq->KeyLow)) | (pReq->KeyHigh < o.pReq->KeyHigh);
        }

        bool operator>(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow > o.pReq->KeyLow)) | (pReq->KeyHigh > o.pReq->KeyHigh);
        }
    };

    struct RBTNodeAccess {
        static StreamRequest* GetLeftChild(const StreamRequest* n) { return n->pLeft; }
        static StreamRequest* GetRightChild(const StreamRequest* n) { return n->pRight; }
        static void SetLeftChild(StreamRequest* n, StreamRequest* c) { n->pLeft = c; }
        static void SetRightChild(StreamRequest* n, StreamRequest* c) { n->pRight = c; }
        static StreamRequest* GetParent(const StreamRequest* n) {
            return reinterpret_cast<StreamRequest*>(n->ParentAndBlack & ~static_cast<uintptr_t>(1));
        }
        static bool IsRed(const StreamRequest* n) {
            return (~n->ParentAndBlack & 1) != 0;
        }
        static StreamRequestKey GetKey(const StreamRequest* n);
    };
};

}  // namespace BSResource

typedef BSResource::StreamerTraits<
    BSResource::RHandleType<
        BSResource::Entry<
            BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,
            BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits, BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> >::CArgs>,
        BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> >,
    4096> Traits;

extern "C" const Traits::StreamRequest BSResource_StreamerTraits_MaxKeyValue_ModelDB;

template <>
inline Traits::StreamRequestKey Traits::RBTNodeAccess::GetKey(const Traits::StreamRequest* n) {
    return n ? StreamRequestKey(n) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue_ModelDB);
}

template <class Node, class Key, class Access>
class BSTIntrusiveRBTree {
    struct LeftRight {};
    struct RightLeft {};

    template <class Dir>
    static bool ResolveInsertUpwards(Node*& arpTreeRoot, Node*& apCurrent, Node*& apParent, Node* apGrandParent);

public:
    static void Insert(Node*& arpTreeRoot, Node* apInsertNode, Node*& arpCurrent);
};

// src: PC_PDB_2019 0x1400ef170
template <>
void BSTIntrusiveRBTree<
    Traits::StreamRequest,
    Traits::StreamRequestKey,
    Traits::RBTNodeAccess>::Insert(
    Traits::StreamRequest*& arpTreeRoot,
    Traits::StreamRequest* apInsertNode,
    Traits::StreamRequest*& arpCurrent) {
    if (!arpTreeRoot) {
        apInsertNode->ParentAndBlack = 1;
        apInsertNode->ppRoot = &arpTreeRoot;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    Traits::StreamRequest* pparent;
    Traits::StreamRequest* pcurrent = arpTreeRoot;
    const Traits::StreamRequestKey& insertKey = Traits::RBTNodeAccess::GetKey(apInsertNode);
    bool found = false;
    do {
        pparent = pcurrent;
        const Traits::StreamRequestKey& curKey = Traits::RBTNodeAccess::GetKey(pcurrent);
        if (insertKey < curKey) {
            pcurrent = pcurrent->pLeft;
        } else if (insertKey > curKey) {
            pcurrent = pcurrent->pRight;
        } else {
            arpCurrent = pcurrent;
            found = true;
        }
    } while (pcurrent && !found);

    if (!found) {
        Traits::StreamRequest* cur = apInsertNode;
        Traits::StreamRequest* par = pparent;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->ParentAndBlack = reinterpret_cast<uintptr_t>(par) & ~static_cast<uintptr_t>(1);
        cur->ppRoot = &arpTreeRoot;
        if (insertKey < Traits::RBTNodeAccess::GetKey(par)) {
            par->pLeft = apInsertNode;
        } else {
            par->pRight = apInsertNode;
        }
        if (Traits::RBTNodeAccess::IsRed(par)) {
            for (;;) {
                Traits::StreamRequest* grandParent = Traits::RBTNodeAccess::GetParent(par);
                bool done = (par == grandParent->pLeft)
                    ? ResolveInsertUpwards<LeftRight>(arpTreeRoot, cur, pparent, grandParent)
                    : ResolveInsertUpwards<RightLeft>(arpTreeRoot, cur, pparent, grandParent);
                if (done) {
                    break;
                }
                par = pparent;
            }
        }
        arpCurrent = apInsertNode;
    }
}
}   // namespace ns_BSTIntrusiveRBTree_Insert_ModelDB

// @f4 0x1400ef360
namespace ns_BSTIntrusiveRBTree_Insert_TRI {
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class M> class BSTSmartPointer {};
namespace BSFaceGenDB { namespace TRI { class TriData; struct DBTraits {}; } }

namespace BSResource {
template <class T, class U> class Entry {};
template <class T> class EntryDB {};
template <class T, class U> struct EntryDBTraits { struct CArgs {}; };
template <class T, class U> class RHandleType {};

template <class HandleT, uint32_t N>
struct StreamerTraits {
    struct StreamRequest {
        uint64_t KeyHigh;
        uint64_t KeyLow;
        StreamRequest* pLeft;
        StreamRequest* pRight;
        StreamRequest** ppRoot;
        uint64_t ParentAndBlack;
        StreamRequest** ppTableSlot;
        void* pEntry;
    };

    struct StreamRequestKey {
        const StreamRequest* pReq;

        explicit StreamRequestKey(const StreamRequest* req) : pReq(req) {}

        bool operator<(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow < o.pReq->KeyLow)) | (pReq->KeyHigh < o.pReq->KeyHigh);
        }

        bool operator>(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow > o.pReq->KeyLow)) | (pReq->KeyHigh > o.pReq->KeyHigh);
        }
    };

    struct RBTNodeAccess {
        static StreamRequest* GetLeftChild(const StreamRequest* n) { return n->pLeft; }
        static StreamRequest* GetRightChild(const StreamRequest* n) { return n->pRight; }
        static void SetLeftChild(StreamRequest* n, StreamRequest* c) { n->pLeft = c; }
        static void SetRightChild(StreamRequest* n, StreamRequest* c) { n->pRight = c; }
        static StreamRequest* GetParent(const StreamRequest* n) {
            return reinterpret_cast<StreamRequest*>(n->ParentAndBlack & ~static_cast<uintptr_t>(1));
        }
        static bool IsRed(const StreamRequest* n) {
            return (~n->ParentAndBlack & 1) != 0;
        }
        static StreamRequestKey GetKey(const StreamRequest* n);
    };
};

}  // namespace BSResource

typedef BSResource::StreamerTraits<
    BSResource::RHandleType<
        BSResource::Entry<
            BSTSmartPointer<BSFaceGenDB::TRI::TriData, BSTSmartPointerIntrusiveRefCount>,
            BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits, BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits> >::CArgs>,
        BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits> >,
    512> Traits;

extern "C" const Traits::StreamRequest BSResource_StreamerTraits_MaxKeyValue_TRI;

template <>
inline Traits::StreamRequestKey Traits::RBTNodeAccess::GetKey(const Traits::StreamRequest* n) {
    return n ? StreamRequestKey(n) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue_TRI);
}

template <class Node, class Key, class Access>
class BSTIntrusiveRBTree {
    struct LeftRight {};
    struct RightLeft {};

    template <class Dir>
    static bool ResolveInsertUpwards(Node*& arpTreeRoot, Node*& apCurrent, Node*& apParent, Node* apGrandParent);

public:
    static void Insert(Node*& arpTreeRoot, Node* apInsertNode, Node*& arpCurrent);
};

// src: PC_PDB_2019 0x1400ef360
template <>
void BSTIntrusiveRBTree<
    Traits::StreamRequest,
    Traits::StreamRequestKey,
    Traits::RBTNodeAccess>::Insert(
    Traits::StreamRequest*& arpTreeRoot,
    Traits::StreamRequest* apInsertNode,
    Traits::StreamRequest*& arpCurrent) {
    if (!arpTreeRoot) {
        apInsertNode->ParentAndBlack = 1;
        apInsertNode->ppRoot = &arpTreeRoot;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    Traits::StreamRequest* pparent;
    Traits::StreamRequest* pcurrent = arpTreeRoot;
    const Traits::StreamRequestKey& insertKey = Traits::RBTNodeAccess::GetKey(apInsertNode);
    bool found = false;
    do {
        pparent = pcurrent;
        const Traits::StreamRequestKey& curKey = Traits::RBTNodeAccess::GetKey(pcurrent);
        if (insertKey < curKey) {
            pcurrent = pcurrent->pLeft;
        } else if (insertKey > curKey) {
            pcurrent = pcurrent->pRight;
        } else {
            arpCurrent = pcurrent;
            found = true;
        }
    } while (pcurrent && !found);

    if (!found) {
        Traits::StreamRequest* cur = apInsertNode;
        Traits::StreamRequest* par = pparent;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->ParentAndBlack = reinterpret_cast<uintptr_t>(par) & ~static_cast<uintptr_t>(1);
        cur->ppRoot = &arpTreeRoot;
        if (insertKey < Traits::RBTNodeAccess::GetKey(par)) {
            par->pLeft = apInsertNode;
        } else {
            par->pRight = apInsertNode;
        }
        if (Traits::RBTNodeAccess::IsRed(par)) {
            for (;;) {
                Traits::StreamRequest* grandParent = Traits::RBTNodeAccess::GetParent(par);
                bool done = (par == grandParent->pLeft)
                    ? ResolveInsertUpwards<LeftRight>(arpTreeRoot, cur, pparent, grandParent)
                    : ResolveInsertUpwards<RightLeft>(arpTreeRoot, cur, pparent, grandParent);
                if (done) {
                    break;
                }
                par = pparent;
            }
        }
        arpCurrent = apInsertNode;
    }
}
}   // namespace ns_BSTIntrusiveRBTree_Insert_TRI

// @f4 0x1400ef550
namespace ns_BSTIntrusiveRBTree_Insert_NiTexture {
class NiTexture;
template <class T> class NiPointer {};
namespace BSTextureDB { struct DBTraits {}; }

namespace BSResource {
template <class T, class U> class Entry {};
template <class T> class EntryDB {};
template <class T, class U> struct EntryDBTraits { struct CArgs {}; };
template <class T, class U> class RHandleType {};

template <class HandleT, uint32_t N>
struct StreamerTraits {
    struct StreamRequest {
        uint64_t KeyHigh;
        uint64_t KeyLow;
        StreamRequest* pLeft;
        StreamRequest* pRight;
        StreamRequest** ppRoot;
        uint64_t ParentAndBlack;
        StreamRequest** ppTableSlot;
        void* pEntry;
    };

    struct StreamRequestKey {
        const StreamRequest* pReq;

        explicit StreamRequestKey(const StreamRequest* req) : pReq(req) {}

        bool operator<(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow < o.pReq->KeyLow)) | (pReq->KeyHigh < o.pReq->KeyHigh);
        }

        bool operator>(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow > o.pReq->KeyLow)) | (pReq->KeyHigh > o.pReq->KeyHigh);
        }
    };

    struct RBTNodeAccess {
        static StreamRequest* GetLeftChild(const StreamRequest* n) { return n->pLeft; }
        static StreamRequest* GetRightChild(const StreamRequest* n) { return n->pRight; }
        static void SetLeftChild(StreamRequest* n, StreamRequest* c) { n->pLeft = c; }
        static void SetRightChild(StreamRequest* n, StreamRequest* c) { n->pRight = c; }
        static StreamRequest* GetParent(const StreamRequest* n) {
            return reinterpret_cast<StreamRequest*>(n->ParentAndBlack & ~static_cast<uintptr_t>(1));
        }
        static bool IsRed(const StreamRequest* n) {
            return (~n->ParentAndBlack & 1) != 0;
        }
        static StreamRequestKey GetKey(const StreamRequest* n);
    };
};

}  // namespace BSResource

typedef BSResource::StreamerTraits<
    BSResource::RHandleType<
        BSResource::Entry<
            NiPointer<NiTexture>,
            BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,
        BSResource::EntryDB<BSTextureDB::DBTraits> >,
    1024> Traits;

extern "C" const Traits::StreamRequest BSResource_StreamerTraits_MaxKeyValue_NiTexture;

template <>
inline Traits::StreamRequestKey Traits::RBTNodeAccess::GetKey(const Traits::StreamRequest* n) {
    return n ? StreamRequestKey(n) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue_NiTexture);
}

template <class Node, class Key, class Access>
class BSTIntrusiveRBTree {
    struct LeftRight {};
    struct RightLeft {};

    template <class Dir>
    static bool ResolveInsertUpwards(Node*& arpTreeRoot, Node*& apCurrent, Node*& apParent, Node* apGrandParent);

public:
    static void Insert(Node*& arpTreeRoot, Node* apInsertNode, Node*& arpCurrent);
};

// src: PC_PDB_2019 0x1400ef550
template <>
void BSTIntrusiveRBTree<
    Traits::StreamRequest,
    Traits::StreamRequestKey,
    Traits::RBTNodeAccess>::Insert(
    Traits::StreamRequest*& arpTreeRoot,
    Traits::StreamRequest* apInsertNode,
    Traits::StreamRequest*& arpCurrent) {
    if (!arpTreeRoot) {
        apInsertNode->ParentAndBlack = 1;
        apInsertNode->ppRoot = &arpTreeRoot;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    Traits::StreamRequest* pparent;
    Traits::StreamRequest* pcurrent = arpTreeRoot;
    const Traits::StreamRequestKey& insertKey = Traits::RBTNodeAccess::GetKey(apInsertNode);
    bool found = false;
    do {
        pparent = pcurrent;
        const Traits::StreamRequestKey& curKey = Traits::RBTNodeAccess::GetKey(pcurrent);
        if (insertKey < curKey) {
            pcurrent = pcurrent->pLeft;
        } else if (insertKey > curKey) {
            pcurrent = pcurrent->pRight;
        } else {
            arpCurrent = pcurrent;
            found = true;
        }
    } while (pcurrent && !found);

    if (!found) {
        Traits::StreamRequest* cur = apInsertNode;
        Traits::StreamRequest* par = pparent;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->ParentAndBlack = reinterpret_cast<uintptr_t>(par) & ~static_cast<uintptr_t>(1);
        cur->ppRoot = &arpTreeRoot;
        if (insertKey < Traits::RBTNodeAccess::GetKey(par)) {
            par->pLeft = apInsertNode;
        } else {
            par->pRight = apInsertNode;
        }
        if (Traits::RBTNodeAccess::IsRed(par)) {
            for (;;) {
                Traits::StreamRequest* grandParent = Traits::RBTNodeAccess::GetParent(par);
                bool done = (par == grandParent->pLeft)
                    ? ResolveInsertUpwards<LeftRight>(arpTreeRoot, cur, pparent, grandParent)
                    : ResolveInsertUpwards<RightLeft>(arpTreeRoot, cur, pparent, grandParent);
                if (done) {
                    break;
                }
                par = pparent;
            }
        }
        arpCurrent = apInsertNode;
    }
}
}   // namespace ns_BSTIntrusiveRBTree_Insert_NiTexture

// @f4 0x1400ef770
namespace ns_NiObject_IsExactKindOf_ModelLoader {
class DispatchInterface_c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};

bool NiObject_IsExactKindOf_ModelLoader(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_c*>(arg1)->Invoke();
    return callResult1 == arg2;
}
}   // namespace ns_NiObject_IsExactKindOf_ModelLoader

// @f4 0x1400ef790
namespace ns_NiObject_IsExactKindOf_ModelLoader_2 {
// Compares the object's identifying value with the expected one.
extern "C" bool NiObject_IsExactKindOf_ModelLoader_2(void* expected, void* object)
{
    if (object == 0)
        return false;

    void** vtable = *(void***)object;
    void* value = reinterpret_cast<void*(__fastcall*)(void*)>(vtable[2])(object);
    return value == expected;
}
}   // namespace ns_NiObject_IsExactKindOf_ModelLoader_2

// @f4 0x1400efcc0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BGSCombinedCellGeometryDB_ModelDB_StorageType_4096 {
// Lock-free bounded ring queue: claim a slot at the head index with a CAS,
// detach the entry, then advance the reclaim index while released slots are empty.
// src: reasoned name
struct RingQueue {
    void* slots[8192];
    volatile long head;
    char pad1[124];
    volatile long reclaim;
    char pad2[124];
    volatile long tail;
};

void* RingQueuePop(RingQueue* q)
{
    long head = q->head;
    long tail = q->tail;
    for (;;) {
        if (head == tail)
            return nullptr;
        if (_InterlockedCompareExchange(&q->head, head + 1, head) == head)
            break;
        head = q->head;
        tail = q->tail;
    }

    void** slot = q->slots + ((unsigned long)head & 0x1fff);
    void* item = *slot;
    *slot = nullptr;

    long n = q->reclaim;
    for (;;) {
        if (q->slots[q->reclaim & 0x1fff] != nullptr)
            break;
        if (q->reclaim == q->head)
            break;
        if (_InterlockedCompareExchange(&q->reclaim, n + 1, n) != n)
            break;
        n = q->reclaim;
    }
    return item;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BGSCombinedCellGeometryDB_ModelDB_StorageType_4096

// @f4 0x1400efd80
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_TRI {
struct QueueEntry;

struct QueueCursor
{
    __declspec(align(128)) volatile long index;
};

struct EntryQueue
{
    static const uint32_t capacity = 1024;
    static const uint32_t slotMask = capacity - 1;

    QueueEntry* slots[capacity];
    QueueCursor read;
    QueueCursor retired;
    QueueCursor published;

    QueueEntry* BSTLocklessQueue_PtrMultiProdCons_Next_TRI();
};

QueueEntry* EntryQueue::BSTLocklessQueue_PtrMultiProdCons_Next_TRI()
{
    long index = read.index;
    for (;;)
    {
        if (index == published.index)
            return 0;
        const long next = static_cast<long>(static_cast<uint32_t>(index) + 1);
        if (_InterlockedCompareExchange(&read.index, next, index) == index)
            break;
        index = read.index;
    }

    QueueEntry* entry = 0;
    std::swap(entry, slots[index & slotMask]);
    long completed = retired.index;
    while (!slots[retired.index & slotMask] && retired.index != read.index &&
           _InterlockedCompareExchange(&retired.index,
               static_cast<long>(static_cast<uint32_t>(completed) + 1), completed) == completed)
    {
        completed = retired.index;
    }
    return entry;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_TRI

// @f4 0x1400efe40
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_NiTexture {
struct RingQueueCursor {
    __declspec(align(128)) volatile long sequence;
};

struct PointerRingQueue {
    static const uint32_t capacity = 2048;
    void* slots[capacity];
    RingQueueCursor readClaimed;
    RingQueueCursor readCompleted;
    RingQueueCursor writeCompleted;
};

// src: reasoned name from claiming a readable ring slot and advancing the completed reads.
void* PopPointerRingQueue(PointerRingQueue* queue)
{
    const uint32_t slotMask = PointerRingQueue::capacity - 1;
    long claimed = queue->readClaimed.sequence;
    while (claimed != queue->writeCompleted.sequence) {
        const long next = static_cast<long>(static_cast<uint32_t>(claimed) + 1);
        if (_InterlockedCompareExchange(&queue->readClaimed.sequence, next, claimed) == claimed) {
            const uint32_t index = static_cast<uint32_t>(claimed) & slotMask;
            void*& slot = queue->slots[index];
            void* item = slot;
            slot = nullptr;

            long completed = queue->readCompleted.sequence;
            while (!queue->slots[static_cast<uint32_t>(queue->readCompleted.sequence) & slotMask]) {
                if (queue->readCompleted.sequence == queue->readClaimed.sequence) {
                    break;
                }
                const long nextCompleted = static_cast<long>(static_cast<uint32_t>(completed) + 1);
                if (_InterlockedCompareExchange(&queue->readCompleted.sequence, nextCompleted, completed) != completed) {
                    break;
                }
                completed = queue->readCompleted.sequence;
            }
            return item;
        }
        claimed = queue->readClaimed.sequence;
    }

    return nullptr;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_NiTexture

// @f4 0x1400eff00
namespace ns_BSTScatterTableKernel_NoOpFunctor_QueuedReference {
void BSTScatterTableKernel_NoOpFunctor_QueuedReference()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_QueuedReference

// @f4 0x1400eff10
namespace ns_BSTObjectArena_CancelRefData_BSTObjectArenaScrapAlloc_128_PageEnd {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_CancelRefData_BSTObjectArenaScrapAlloc_128_PageEnd(Obj* self) { return (Obj*)((char*)self + 0xc00); }
}   // namespace ns_BSTObjectArena_CancelRefData_BSTObjectArenaScrapAlloc_128_PageEnd

// @f4 0x1400eff20
namespace ns_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_PageEnd {
struct OffsetObjectB
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
};

void* BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_PageEnd(OffsetObjectB* self)
{
    return &self->unk30;
}
}   // namespace ns_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_PageEnd

// @f4 0x1400eff30
namespace ns_BSTObjectArena_CancelRefData_BSTObjectArenaScrapAlloc_128_PageEndT {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_CancelRefData_BSTObjectArenaScrapAlloc_128_PageEndT(Obj* self) { return (Obj*)((char*)self + 0xc00); }
}   // namespace ns_BSTObjectArena_CancelRefData_BSTObjectArenaScrapAlloc_128_PageEndT

// @f4 0x1400eff40
namespace ns_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_PageEndT {
struct OffsetObject
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
};

void* BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_PageEndT(OffsetObject* self)
{
    return &self->unk30;
}
}   // namespace ns_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_PageEndT

// @f4 0x1400eff50
namespace ns_BSResource_EntryQueue_Pop_NiNode {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t pad[0x18];
    QueueNode* next;
};

struct LockedQueue {
    long lock;
    uint32_t pad_04;
    QueueNode* head;
    QueueNode** tail;
};

// Pops the head of a lock-protected queue into *out; returns whether one was taken.
bool BSResource_EntryQueue_Pop_NiNode(LockedQueue* queue, QueueNode** out)
{
    unsigned int spins = 0;
    while (_InterlockedCompareExchange(&queue->lock, 1, 0) != 0) {
        if (spins < 10000) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
    bool popped;
    QueueNode* node = queue->head;
    if (node) {
        *out = node;
        queue->head = node->next;
        node->next = 0;
        popped = true;
        if (queue->head == 0)
            queue->tail = &queue->head;
    } else {
        popped = false;
    }
    _mm_mfence();
    _InterlockedExchange(&queue->lock, 0);
    return popped;
}
}   // namespace ns_BSResource_EntryQueue_Pop_NiNode

// @f4 0x1400efff0
namespace ns_BSResource_Streamer_PopMatchingEntry_BGSCombinedCellGeometryDB {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest {
    uint64_t uiKey;
    uint8_t pad08[0x10];
    StreamRequest* pNextDead;
    uint8_t pad20[0x10];
    StreamRequest** ppSlot;
    Entry* pEntry;
};

struct LightLock {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock {
    LightLock* pLock;
    explicit AutoLightLock(LightLock& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct CArgs {
    uint64_t data[2];
};

} // namespace BSResource

extern "C" {
void __fastcall BSResource_Streamer_ConsumeToSchedule_ModelDB(void* streamer, BSResource::StreamRequest** appDeadHead);
BSResource::StreamRequest* __fastcall BSResource_Streamer_TableFind_BGSCombinedCellGeometryDB(void* streamer, const BSResource::Entry* entry);
BSResource::Entry* __fastcall BSResource_Streamer_AcquireEntry_ModelDB(void* streamer, BSResource::StreamRequest* req, BSResource::CArgs* dst);
BSResource::StreamRequest* __fastcall BSTIntrusiveRBTree_Iterate_ModelDB(BSResource::StreamRequest* node);
void __fastcall BSTIntrusiveRBTree_Remove_ModelDB(BSResource::StreamRequest* node);
void __fastcall BSResource_Streamer_ReleaseRequestList_ModelDB(void* streamer, BSResource::StreamRequest*& arpDeadHead);
}

namespace BSResource {

struct Streamer {
    uint8_t pad00[0x90400];
    LightLock kLock;
    uint8_t padLock[0x8c];
    StreamRequest* pBestNode;
    StreamRequest* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry* PopMatchingEntry(const Entry* apEntry, CArgs& arArgs);
};

// Pops a matching stream request for the given entry from the streamer queue.
// src: PC_PDB_2019 0x1400efff0
Entry* Streamer::PopMatchingEntry(const Entry* apEntry, CArgs& arArgs) {
    Entry* pResult = 0;
    StreamRequest* pDeadHead = 0;
    BSResource_Streamer_ConsumeToSchedule_ModelDB(this, &pDeadHead);
    {
        AutoLightLock guard(kLock);
        StreamRequest* pReq = BSResource_Streamer_TableFind_BGSCombinedCellGeometryDB(this, apEntry);
        if (pReq) {
            pResult = BSResource_Streamer_AcquireEntry_ModelDB(this, pReq, &arArgs);
            if (pReq == pBestNode) {
                pBestNode = BSTIntrusiveRBTree_Iterate_ModelDB(pReq);
            }
            BSTIntrusiveRBTree_Remove_ModelDB(pReq);
            StreamRequest** ppSlot = pReq->ppSlot;
            *ppSlot = pSentinel;
            StreamRequest* pOld = pDeadHead;
            pReq->ppSlot = 0;
            --uiActiveCount;
            pDeadHead = pReq;
            pReq->pNextDead = pOld;
        }
    }
    BSResource_Streamer_ReleaseRequestList_ModelDB(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_PopMatchingEntry_BGSCombinedCellGeometryDB

// @f4 0x1400f0110
namespace ns_BSResource_Streamer_PopMatchingEntry_TRI {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest {
    uint64_t uiKey;
    uint8_t pad08[0x10];
    StreamRequest* pNextDead;
    uint8_t pad20[0x10];
    StreamRequest** ppSlot;
    Entry* pEntry;
};

struct LightLock {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock {
    LightLock* pLock;
    explicit AutoLightLock(LightLock& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct CArgs {
    uint64_t data[2];
};

} // namespace BSResource

extern "C" {
void __fastcall BSResource_Streamer_ConsumeToSchedule_TRI(void* streamer, BSResource::StreamRequest** appDeadHead);
BSResource::StreamRequest* __fastcall BSResource_Streamer_TableFind_TRI(void* streamer, const BSResource::Entry* entry);
BSResource::Entry* __fastcall BSResource_Streamer_AcquireEntry_TRI(void* streamer, BSResource::StreamRequest* req, BSResource::CArgs* dst);
BSResource::StreamRequest* __fastcall BSTIntrusiveRBTree_Iterate_TRI(BSResource::StreamRequest* node);
void __fastcall BSTIntrusiveRBTree_Remove_TRI(BSResource::StreamRequest* node);
void __fastcall BSResource_Streamer_ReleaseRequestList_TRI(void* streamer, BSResource::StreamRequest*& arpDeadHead);
}

namespace BSResource {

struct Streamer {
    uint8_t pad00[0x11400];
    LightLock kLock;
    uint8_t padLock[0x8c];
    StreamRequest* pBestNode;
    StreamRequest* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry* PopMatchingEntry(const Entry* apEntry, CArgs& arArgs);
};

// Pops a matching stream request for the given entry from the streamer queue.
// src: PC_PDB_2019 0x1400f0110
Entry* Streamer::PopMatchingEntry(const Entry* apEntry, CArgs& arArgs) {
    Entry* pResult = 0;
    StreamRequest* pDeadHead = 0;
    BSResource_Streamer_ConsumeToSchedule_TRI(this, &pDeadHead);
    {
        AutoLightLock guard(kLock);
        StreamRequest* pReq = BSResource_Streamer_TableFind_TRI(this, apEntry);
        if (pReq) {
            pResult = BSResource_Streamer_AcquireEntry_TRI(this, pReq, &arArgs);
            if (pReq == pBestNode) {
                pBestNode = BSTIntrusiveRBTree_Iterate_TRI(pReq);
            }
            BSTIntrusiveRBTree_Remove_TRI(pReq);
            StreamRequest** ppSlot = pReq->ppSlot;
            *ppSlot = pSentinel;
            StreamRequest* pOld = pDeadHead;
            pReq->ppSlot = 0;
            --uiActiveCount;
            pDeadHead = pReq;
            pReq->pNextDead = pOld;
        }
    }
    BSResource_Streamer_ReleaseRequestList_TRI(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_PopMatchingEntry_TRI

// @f4 0x1400f0230
namespace ns_BSResource_Streamer_PopMatchingEntry_NiTexture {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest {
    uint64_t uiKey;
    uint8_t pad08[0x10];
    StreamRequest* pNextDead;
    uint8_t pad20[0x10];
    StreamRequest** ppSlot;
    Entry* pEntry;
};

struct LightLock {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock {
    LightLock* pLock;
    explicit AutoLightLock(LightLock& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct CArgs {
    uint64_t data[2];
};

} // namespace BSResource

extern "C" {
void __fastcall BSResource_Streamer_ConsumeToSchedule_NiTexture(void* streamer, BSResource::StreamRequest** appDeadHead);
BSResource::StreamRequest* __fastcall BSResource_Streamer_TableFind_NiTexture(void* streamer, const BSResource::Entry* entry);
BSResource::Entry* __fastcall BSResource_Streamer_AcquireEntry_NiPointer(void* streamer, BSResource::StreamRequest* req, BSResource::CArgs* dst);
BSResource::StreamRequest* __fastcall BSTIntrusiveRBTree_Iterate_NiTexture(BSResource::StreamRequest* node);
void __fastcall BSTIntrusiveRBTree_Remove_NiTexture(BSResource::StreamRequest* node);
void __fastcall BSResource_Streamer_ReleaseRequestList_NiTexture(void* streamer, BSResource::StreamRequest*& arpDeadHead);
}

namespace BSResource {

struct Streamer {
    uint8_t pad00[0x22400];
    LightLock kLock;
    uint8_t padLock[0x8c];
    StreamRequest* pBestNode;
    StreamRequest* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry* PopMatchingEntry(const Entry* apEntry, CArgs& arArgs);
};

// Pops a matching stream request for the given entry from the streamer queue.
// src: PC_PDB_2019 0x1400f0230
Entry* Streamer::PopMatchingEntry(const Entry* apEntry, CArgs& arArgs) {
    Entry* pResult = 0;
    StreamRequest* pDeadHead = 0;
    BSResource_Streamer_ConsumeToSchedule_NiTexture(this, &pDeadHead);
    {
        AutoLightLock guard(kLock);
        StreamRequest* pReq = BSResource_Streamer_TableFind_NiTexture(this, apEntry);
        if (pReq) {
            pResult = BSResource_Streamer_AcquireEntry_NiPointer(this, pReq, &arArgs);
            if (pReq == pBestNode) {
                pBestNode = BSTIntrusiveRBTree_Iterate_NiTexture(pReq);
            }
            BSTIntrusiveRBTree_Remove_NiTexture(pReq);
            StreamRequest** ppSlot = pReq->ppSlot;
            *ppSlot = pSentinel;
            StreamRequest* pOld = pDeadHead;
            pReq->ppSlot = 0;
            --uiActiveCount;
            pDeadHead = pReq;
            pReq->pNextDead = pOld;
        }
    }
    BSResource_Streamer_ReleaseRequestList_NiTexture(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_PopMatchingEntry_NiTexture

// @f4 0x1400f0350
namespace ns_AttachDistant3DTask_PostProcess {
class DispatchInterface_83 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t TESObjectREFR_Get3D(uint64_t);
uint64_t TESObjectREFR_Set3DSimple(uint64_t, uint64_t, uint8_t);
uint64_t TES_AttachModel(uint64_t, uint64_t, uint64_t, uint32_t, uint8_t, uint64_t);
uint64_t TESObjectREFR_SetHasTemp3D(uint64_t, uint8_t);

extern uint64_t tes_2;

void AttachDistant3DTask_PostProcess(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
    if (!(value1 == 0)) {
        const uint64_t callResult1 = TESObjectREFR_Get3D(value1);
        if (!(callResult1 != 0)) {
            const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x48);
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
            TESObjectREFR_Set3DSimple(value4, value3, 1);
            const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
            const uint64_t value7 = tes_2;
            const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value6 + 0xb8);
            TES_AttachModel(value7, value6, value8, 0, 0, 0);
            const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
            TESObjectREFR_SetHasTemp3D(value10, 1);
            return;
        }
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x48);
        if (!(value3 == 0)) {
            *reinterpret_cast<uint64_t*>(arg1 + 0x48) = 0;
            const uint32_t atomicValue5 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value3 + 0x8)->fetch_sub(1) - 1);
            if (!(atomicValue5 != 0)) {
                const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value3);
                reinterpret_cast<DispatchInterface_83*>(value3)->Invoke();
                return;
            }
            return;
        }
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x48);
    if (!(value2 == 0)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x48) = 0;
        const uint32_t atomicValue4 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value2 + 0x8)->fetch_sub(1) - 1);
        if (!(atomicValue4 != 0)) {
            const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value2);
            reinterpret_cast<DispatchInterface_83*>(value2)->Invoke();
            return;
        }
        return;
    }
    return;
}
}   // namespace ns_AttachDistant3DTask_PostProcess

// @f4 0x1400f0440
namespace ns_BSResource_EntryQueue_Push_Data {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long millis);

// A node in the guarded link list; the slot that links the next node sits at +0x18.
struct LinkNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    LinkNode* next;         // +0x18
};

// The guarded list this function appends to (stand-in until include/ has it: Q5).
struct LinkQueue {
    BSSpinLock lock;        // +0x00 owningThread is the acquire/release word
    LinkNode* head;         // +0x08
    LinkNode** tail;        // +0x10 slot the next node is linked into
};

void BSResource_EntryQueue_Push_Data(LinkQueue* queue, LinkNode* node)
{
    if (!node) return;

    unsigned long count = 0;
    while (_InterlockedCompareExchange((long*)&queue->lock.owningThread, 1, 0) != 0) {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    _mm_mfence();
    *queue->tail = node;
    queue->tail = &node->next;
    _mm_mfence();

    _InterlockedExchange((long*)&queue->lock.owningThread, 0);
}
}   // namespace ns_BSResource_EntryQueue_Push_Data

// @f4 0x1400f04e0
namespace ns_BSResource_EntryQueue_Push_ModelDB {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueItem
{
    void* payload[3];
    QueueItem* next;
};

struct WorkQueue
{
    volatile long lockWord;
    QueueItem* head;
    QueueItem** tailLink;

    void Lock()
    {
        uint32_t attempts = 0;
        while (_InterlockedCompareExchange(&lockWord, 1, 0) != 0)
        {
            if (attempts < 10000)
            {
                ++attempts;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&lockWord, 0);
    }
};

void BSResource_EntryQueue_Push_ModelDB(WorkQueue* queue, QueueItem* item)
{
    if (item)
    {
        queue->Lock();
        *queue->tailLink = item;
        queue->tailLink = &item->next;
        queue->Unlock();
    }
}
}   // namespace ns_BSResource_EntryQueue_Push_ModelDB

// @f4 0x1400f0580
namespace ns_BSResource_EntryQueue_Push_CoordData {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long millis);

// A node in the guarded link list; the slot that links the next node sits at +0x18.
struct LinkNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    LinkNode* next;         // +0x18
};

// The guarded list this function appends to (stand-in until include/ has it: Q5).
struct LinkQueue {
    BSSpinLock lock;        // +0x00 owningThread is the acquire/release word
    LinkNode* head;         // +0x08
    LinkNode** tail;        // +0x10 slot the next node is linked into
};

void BSResource_EntryQueue_Push_CoordData(LinkQueue* queue, LinkNode* node)
{
    if (!node) return;

    unsigned long count = 0;
    while (_InterlockedCompareExchange((long*)&queue->lock.owningThread, 1, 0) != 0) {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    _mm_mfence();
    *queue->tail = node;
    queue->tail = &node->next;
    _mm_mfence();

    _InterlockedExchange((long*)&queue->lock.owningThread, 0);
}
}   // namespace ns_BSResource_EntryQueue_Push_CoordData

// @f4 0x1400f0620
namespace ns_BSResource_EntryQueue_Push_TRI {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long millis);

// A node in the guarded link list; the slot that links the next node sits at +0x18.
struct LinkNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    LinkNode* next;         // +0x18
};

// The guarded list this function appends to (stand-in until include/ has it: Q5).
struct LinkQueue {
    BSSpinLock lock;        // +0x00 owningThread is the acquire/release word
    LinkNode* head;         // +0x08
    LinkNode** tail;        // +0x10 slot the next node is linked into
};

void BSResource_EntryQueue_Push_TRI(LinkQueue* queue, LinkNode* node)
{
    if (!node) return;

    unsigned long count = 0;
    while (_InterlockedCompareExchange((long*)&queue->lock.owningThread, 1, 0) != 0) {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    _mm_mfence();
    *queue->tail = node;
    queue->tail = &node->next;
    _mm_mfence();

    _InterlockedExchange((long*)&queue->lock.owningThread, 0);
}
}   // namespace ns_BSResource_EntryQueue_Push_TRI

// @f4 0x1400f06c0
namespace ns_BSResource_EntryQueue_Push_NiTexture {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long millis);

// A node in the guarded link list; the slot that links the next node sits at +0x18.
struct LinkNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    LinkNode* next;         // +0x18
};

// The guarded list this function appends to (stand-in until include/ has it: Q5).
struct LinkQueue {
    BSSpinLock lock;        // +0x00 owningThread is the acquire/release word
    LinkNode* head;         // +0x08
    LinkNode** tail;        // +0x10 slot the next node is linked into
};

void BSResource_EntryQueue_Push_NiTexture(LinkQueue* queue, LinkNode* node)
{
    if (!node) return;

    unsigned long count = 0;
    while (_InterlockedCompareExchange((long*)&queue->lock.owningThread, 1, 0) != 0) {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    _mm_mfence();
    *queue->tail = node;
    queue->tail = &node->next;
    _mm_mfence();

    _InterlockedExchange((long*)&queue->lock.owningThread, 0);
}
}   // namespace ns_BSResource_EntryQueue_Push_NiTexture

// @f4 0x1400f08f0
namespace ns_BSTSingletonImplicit_MemoryLevelManager_QInstance {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSTSingletonImplicit_MemoryLevelManager_QInstance: returns a static object that is built on first use; a state word makes the first use thread-safe
// (0 not started, 1 being built, 2 done): the first caller marks it busy, the others wait until it is done.

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

class StaticObject;

void MemoryLevelManager_ctor(StaticObject* object);   // the object's constructor

extern uint32_t BSTSingletonImplicit_MemoryLevelManager_QInstance_initBarrier;       // the state of the first use
extern uint32_t BSTSingletonImplicit_MemoryLevelManager_QInstance_local_static_guard;       // guard bit of the object
extern StaticObject BSTSingletonImplicit_MemoryLevelManager_QInstance_instance;   // the object
void atexit_BSTSingletonImplicit_instance_MemoryLevelManager();                // the object's destructor, run at exit
int atexit_atonexit(void (*function)());          // atexit

StaticObject* BSTSingletonImplicit_MemoryLevelManager_QInstance()
{
    uint32_t state = BSTSingletonImplicit_MemoryLevelManager_QInstance_initBarrier;
    if (state != 2)
    {
        state = _InterlockedCompareExchange(reinterpret_cast<long*>(&BSTSingletonImplicit_MemoryLevelManager_QInstance_initBarrier), 1, 0);
        if (state == 1)
        {
            uint32_t spinCount = 0;
            do
            {
                uint32_t milliseconds;
                if (spinCount < 10000)
                {
                    ++spinCount;
                    milliseconds = 0;
                }
                else
                {
                    milliseconds = 1;
                }
                Sleep(milliseconds);
                state = BSTSingletonImplicit_MemoryLevelManager_QInstance_initBarrier;
            } while (state == 1);
        }
    }
    if ((BSTSingletonImplicit_MemoryLevelManager_QInstance_local_static_guard & 1) == 0)
    {
        BSTSingletonImplicit_MemoryLevelManager_QInstance_local_static_guard |= 1;
        MemoryLevelManager_ctor(&BSTSingletonImplicit_MemoryLevelManager_QInstance_instance);
        atexit_atonexit(atexit_BSTSingletonImplicit_instance_MemoryLevelManager);
    }
    if (state == 0)
    {
        _mm_mfence();
        BSTSingletonImplicit_MemoryLevelManager_QInstance_initBarrier = 2;
    }
    return &BSTSingletonImplicit_MemoryLevelManager_QInstance_instance;
}
}   // namespace ns_BSTSingletonImplicit_MemoryLevelManager_QInstance

// @f4 0x1400f1020
#pragma push_macro("LocalMemoryManager")
namespace ns_Scaleform_SysAllocMalloc_Realloc {
// addr: 0x1400f1020
// src: public symbol PC_PDB_2019 0x1400f1020, Scaleform allocator realloc

struct SysAllocMalloc;

#define LocalMemoryManager MemoryManager
class LocalMemoryManager
{
    friend void* Scaleform_SysAllocMalloc_Realloc(SysAllocMalloc* self, void* oldPtr, unsigned __int64 oldSize, unsigned __int64 newSize, unsigned __int64 align);
protected:
    static void UpdateInitState(char* a, unsigned int* b);
public:
    void* Allocate(unsigned __int64 size, unsigned int align, bool aligned);
    void Deallocate(void* p, bool aligned);
    static void* Alloc(unsigned char size, unsigned char align);
};

extern unsigned int MemoryManager_Instance_uiinitFence_address;
extern LocalMemoryManager MemoryManager_Instance_cbuffer_address;

inline void* LocalMemoryManager::Alloc(unsigned char size, unsigned char align)
{
    if (MemoryManager_Instance_uiinitFence_address != 2)
        UpdateInitState((char*)&MemoryManager_Instance_cbuffer_address, &MemoryManager_Instance_uiinitFence_address);
    return MemoryManager_Instance_cbuffer_address.Allocate(size, align, true);
}

struct SysAllocMalloc
{
    void* vtbl;
    void* pad;
};

void* Scaleform_SysAllocMalloc_Realloc(SysAllocMalloc* self, void* oldPtr, unsigned __int64 oldSize, unsigned __int64 newSize, unsigned __int64 align)
{
    if (newSize == oldSize)
        return oldPtr;
    void* p = LocalMemoryManager::Alloc((unsigned char)newSize, (unsigned char)align);
    if (p)
    {
        memcpy(p, oldPtr, oldSize < newSize ? oldSize : newSize);
        if (oldPtr)
        {
            if (MemoryManager_Instance_uiinitFence_address != 2)
                LocalMemoryManager::UpdateInitState((char*)&MemoryManager_Instance_cbuffer_address, &MemoryManager_Instance_uiinitFence_address);
            MemoryManager_Instance_cbuffer_address.Deallocate(oldPtr, true);
        }
    }
    return p;
}
}   // namespace ns_Scaleform_SysAllocMalloc_Realloc
#pragma pop_macro("LocalMemoryManager")

// @f4 0x1400f1100
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_QueuedReference {
extern unsigned char MemoryManager_Instance_cbuffer_address[];
extern uint32_t MemoryManager_Instance_uiinitFence_address;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_ModelLoader_2(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash_QueuedReference(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence_address != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer_address, &MemoryManager_Instance_uiinitFence_address);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer_address, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_ModelLoader_2(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence_address != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer_address, &MemoryManager_Instance_uiinitFence_address);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer_address, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_QueuedReference
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1400f1250
namespace ns_BSTSmartPointerIntrusiveRefCount_BSFaceGenDB_FG_CoordData_Release {
class MemoryManager;

struct ReferencedResourceStorage {
    volatile long referenceCount;
};

extern MemoryManager MemoryManager_Instance_cbuffer_address;
extern uint32_t MemoryManager_Instance_uiinitFence_address;

void BSFaceGenDB_FG_CoordData_dtor(ReferencedResourceStorage* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage(ReferencedResourceStorage* resource)
{
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0) {
        BSFaceGenDB_FG_CoordData_dtor(resource);
        if (MemoryManager_Instance_uiinitFence_address != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer_address, &MemoryManager_Instance_uiinitFence_address);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer_address, resource, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_BSFaceGenDB_FG_CoordData_Release

// @f4 0x1400f12a0
namespace ns_BSTSmartPointerIntrusiveRefCount_BSFaceGenDB_TRI_TriData_Release {
class MemoryManager;

struct ReferencedResourceStorage {
    volatile long referenceCount;
};

extern MemoryManager MemoryManager_Instance_cbuffer_address;
extern uint32_t MemoryManager_Instance_uiinitFence_address;

void BSFaceGenDB_TRI_TriData_dtor(ReferencedResourceStorage* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage(ReferencedResourceStorage* resource)
{
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0) {
        BSFaceGenDB_TRI_TriData_dtor(resource);
        if (MemoryManager_Instance_uiinitFence_address != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer_address, &MemoryManager_Instance_uiinitFence_address);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer_address, resource, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_BSFaceGenDB_TRI_TriData_Release

// @f4 0x1400f12f0
namespace ns_BSResource_EntryDBBase_Release_BSTextureDB {
class NiTexture;

template <class T>
class NiPointer
{
public:
    T* pObject;
};

namespace BSTextureDB
{
    struct DBTraits
    {
    };
}

namespace BSResource
{
    struct EntryBase
    {
        uint64_t unk00;   // 0x00
        uint64_t unk08;   // 0x08
        uint64_t unk10;   // 0x10
    };

    template <class Traits>
    class EntryDB;

    template <class Traits, class DB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    template <class T, class Args>
    class Entry : public EntryBase
    {
    public:
        Entry* pNext;        // 0x18
        T Data;              // 0x20
        uint32_t UserFlags;  // 0x28
    };

    template <class E>
    class EntryQueue
    {
    public:
        void Push(E* apEntry);

        E* pHead;       // 0x00
        E** ppTail;     // 0x08
        uint64_t unk10; // 0x10
    };

    // Queues of entries waiting to be released, one per frame slot.
    template <class E, unsigned int N>
    class EntryBucketQueue
    {
    public:
        void Push(E* apEntry)
        {
            unsigned int previous = uiCurrentBucket + (N - 1);
            const unsigned int* pPrevious = &previous;
            Buckets[*pPrevious & (N - 1)].Push(apEntry);
        }

        EntryQueue<E> Buckets[N];   // 0x000
        unsigned int uiCurrentBucket;  // N * 0x18
    };

    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);

        uint64_t unk00;   // 0x00
        uint64_t unk08;   // 0x08
    };

    template <class Traits>
    struct EntryDBBase : public EntryDBBaseUtil, public BSTextureDB::DBTraits
    {
        typedef Entry<NiPointer<NiTexture>, typename Traits::CArgs> EntryType;

        void Release(EntryType* apEntry);

        // The release queue lives at +0x22600, after the entry cache and the streamer.
        EntryBucketQueue<EntryType, 64>& GetReleaseQueue()
        {
            return *reinterpret_cast<EntryBucketQueue<EntryType, 64>*>(reinterpret_cast<uint8_t*>(this) + 0x22600);
        }
    };

    typedef EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> > TextureDBTraits;

    // Hands an entry whose last reference went away to the release queue of the previous frame slot.
    // src: PC_PDB_2019 0x1400f12f0
    template <>
    void EntryDBBase<TextureDBTraits>::Release(EntryType* apEntry)
    {
        if (EntryDBBaseUtil::ReleaseEntryAction(apEntry))
            GetReleaseQueue().Push(apEntry);
    }
}
}   // namespace ns_BSResource_EntryDBBase_Release_BSTextureDB

// @f4 0x1400f1340
namespace ns_BSResource_EntryDBBase_Release_ModelDB {
struct EntryNode {
    uint64_t fields[4];
};

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode* apEntry);
extern "C" void BSResource_EntryQueue_Push_ModelDB(void* apQueue, EntryNode* apEntry);

struct QueueSlot {
    EntryNode* pHead;
    EntryNode** ppTail;
    uint64_t uiLock;

    void Push(EntryNode* apEntry) {
        BSResource_EntryQueue_Push_ModelDB(this, apEntry);
    }
};

struct BucketQueue {
    QueueSlot Buckets[4];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode* apEntry) {
        uint32_t s = uiStep + (4U - 1U);
        Buckets[s & (4U - 1U)].Push(apEntry);
    }
};

struct EntryDBBase {
    uint64_t aHeader[73920];
    BucketQueue ReleaseQueue;

    void Release(EntryNode* apEntry);
};

// src: PC_PDB_2019 0x1400f1340
void EntryDBBase::Release(EntryNode* apEntry) {
    if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry)) {
        ReleaseQueue.Push(apEntry);
    }
}
}   // namespace ns_BSResource_EntryDBBase_Release_ModelDB

// @f4 0x1400f1390
namespace ns_BSResource_EntryDBBase_Release_TRI {
struct EntryNode {
    uint64_t fields[4];
};

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode* apEntry);
extern "C" void BSResource_EntryQueue_Push_TRI(void* apQueue, EntryNode* apEntry);

struct QueueSlot {
    EntryNode* pHead;
    EntryNode** ppTail;
    uint64_t uiLock;

    void Push(EntryNode* apEntry) {
        BSResource_EntryQueue_Push_TRI(this, apEntry);
    }
};

struct BucketQueue {
    QueueSlot Buckets[32];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode* apEntry) {
        uint32_t s = uiStep + (32U - 1U);
        Buckets[s & (32U - 1U)].Push(apEntry);
    }
};

struct EntryDBBase {
    uint64_t aHeader[8896];
    BucketQueue ReleaseQueue;

    void Release(EntryNode* apEntry);
};

// src: PC_PDB_2019 0x1400f1390
void EntryDBBase::Release(EntryNode* apEntry) {
    if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry)) {
        ReleaseQueue.Push(apEntry);
    }
}
}   // namespace ns_BSResource_EntryDBBase_Release_TRI

// @f4 0x1400f1480
namespace ns_BSResource_RHandleType_Release_ModelDB {
struct EntryNode {
    uint64_t fields[4];
};

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode* apEntry);
extern "C" void BSResource_EntryQueue_Push_ModelDB(void* apQueue, EntryNode* apEntry);

struct QueueSlot {
    EntryNode* pHead;
    EntryNode** ppTail;
    uint64_t uiLock;

    void Push(EntryNode* apEntry) {
        BSResource_EntryQueue_Push_ModelDB(this, apEntry);
    }
};

struct BucketQueue {
    QueueSlot Buckets[4];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode* apEntry) {
        uint32_t s = uiStep + (4U - 1U);
        Buckets[s & (4U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr {
    uint64_t aHeader[73952];
    BucketQueue ReleaseQueue;
};

extern "C" EntryDBMgr* BSTSingletonSDMBase_pinstanceS_ModelDB;

// src: PC_PDB_2019 0x1400f1480
void ReleaseHandle(EntryNode* apEntry) {
    if (apEntry) {
        EntryDBMgr* db = BSTSingletonSDMBase_pinstanceS_ModelDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry)) {
            db->ReleaseQueue.Push(apEntry);
        }
    }
}
}   // namespace ns_BSResource_RHandleType_Release_ModelDB

// @f4 0x1400f14e0
namespace ns_BSResource_RHandleType_Release_TRI {
struct EntryNode {
    uint64_t fields[4];
};

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode* apEntry);
extern "C" void BSResource_EntryQueue_Push_TRI(void* apQueue, EntryNode* apEntry);

struct QueueSlot {
    EntryNode* pHead;
    EntryNode** ppTail;
    uint64_t uiLock;

    void Push(EntryNode* apEntry) {
        BSResource_EntryQueue_Push_TRI(this, apEntry);
    }
};

struct BucketQueue {
    QueueSlot Buckets[32];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode* apEntry) {
        uint32_t s = uiStep + (32U - 1U);
        Buckets[s & (32U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr {
    uint64_t aHeader[8928];
    BucketQueue ReleaseQueue;
};

extern "C" EntryDBMgr* BSTSingletonSDMBase_pinstanceS_TRI;

// src: PC_PDB_2019 0x1400f14e0
void ReleaseHandle(EntryNode* apEntry) {
    if (apEntry) {
        EntryDBMgr* db = BSTSingletonSDMBase_pinstanceS_TRI;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry)) {
            db->ReleaseQueue.Push(apEntry);
        }
    }
}
}   // namespace ns_BSResource_RHandleType_Release_TRI

// @f4 0x1400f1540
namespace ns_BSResource_RHandleType_Release_NiTexture {
struct EntryNode {
    uint64_t fields[4];
};

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode* apEntry);
extern "C" void BSResource_EntryQueue_Push_NiTexture(void* apQueue, EntryNode* apEntry);

struct QueueSlot {
    EntryNode* pHead;
    EntryNode** ppTail;
    uint64_t uiLock;

    void Push(EntryNode* apEntry) {
        BSResource_EntryQueue_Push_NiTexture(this, apEntry);
    }
};

struct BucketQueue {
    QueueSlot Buckets[64];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode* apEntry) {
        uint32_t s = uiStep + (64U - 1U);
        Buckets[s & (64U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr {
    uint64_t aHeader[17632];
    BucketQueue ReleaseQueue;
};

extern "C" EntryDBMgr* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

// src: PC_PDB_2019 0x1400f1540
void ReleaseHandle(EntryNode* apEntry) {
    if (apEntry) {
        EntryDBMgr* db = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry)) {
            db->ReleaseQueue.Push(apEntry);
        }
    }
}
}   // namespace ns_BSResource_RHandleType_Release_NiTexture

// @f4 0x1400f15a0
namespace ns_BSResource_EntryDBBase_ReleaseEntry_Data {
extern "C" {
extern char BSResource_REntryCache_deadbeef_Data;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
bool __fastcall BGSCombinedCellGeometryDB_DBTraits_IsReleasable(void* entry, void* data);
void __fastcall BGSCombinedCellGeometryDB_DBTraits_Destroy(void* data);
void __fastcall BSResource_EntryBase_dtor(void* entry);
void __fastcall MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void __fastcall MemoryManager_Deallocate(void* mgr, void* ptr, bool aligned);
void __fastcall BSResource_EntryQueue_Push_Data(void* queue, void* entry);
}

namespace BSResource {

struct VolInt {
    volatile long v;
    explicit VolInt(long x) : v(x) {}
};

struct Entry {
    uint32_t uiHash;
    uint32_t pad04[2];
    VolInt uiState;
    uint8_t pad10[0x10];
    uint8_t kData[8];
};

struct Queue {
    uint8_t pad00[0x18];
};

struct EntryDBBase {
    uint8_t pad00[0x80];
    VolInt kLock;
    uint32_t pad84;
    Entry** ppTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint8_t pad9c[0x7e4];
    Queue aQueues[0x80];

    void ReleaseEntry(Entry* apEntry, uint32_t auiSlot);
};

// Releases a resource cache entry or defers it to a release queue if locked.
// src: PC_PDB_2019 0x1400f15a0
void EntryDBBase::ReleaseEntry(Entry* apEntry, uint32_t auiSlot) {
    VolInt desired((long)0x80000000);
    VolInt expected(0);
    uint32_t res = 1;
    if (_InterlockedCompareExchange(&kLock.v, desired.v, expected.v) == 0) {
        _mm_mfence();
        res = 2;
        if (BGSCombinedCellGeometryDB_DBTraits_IsReleasable(apEntry, apEntry->kData)) {
            VolInt des2((long)0x70000000);
            VolInt exp2((long)0x40000000);
            if (_InterlockedCompareExchange(&apEntry->uiState.v, des2.v, exp2.v) == 0x40000000) {
                uint32_t cap = uiCapacity;
                uint32_t mask = cap - 1;
                uint32_t idx = apEntry->uiHash & mask;
                Entry** table = ppTable;
                res = 3;
                uint32_t rem = cap;
                do {
                    Entry* cur = table[idx];
                    if (cur == apEntry) {
                        table[idx] = reinterpret_cast<Entry*>(&BSResource_REntryCache_deadbeef_Data);
                        ++uiTombstones;
                        --uiCount;
                        res = 0;
                        break;
                    }
                    if (cur == 0) {
                        rem = 1;
                    } else {
                        idx = (idx * 5 + 1) & mask;
                    }
                } while (--rem != 0);
            }
        }
        _mm_mfence();
        VolInt zero(0);
        _InterlockedExchange(&kLock.v, zero.v);
    }

    if (res == 0 || res == 3) {
        BGSCombinedCellGeometryDB_DBTraits_Destroy(apEntry->kData);
        if (apEntry) {
            BSResource_EntryBase_dtor(apEntry);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apEntry, false);
        }
    } else {
        BSResource_EntryQueue_Push_Data(&aQueues[(auiSlot - 1) & 0x7f], apEntry);
    }
}

} // namespace BSResource
}   // namespace ns_BSResource_EntryDBBase_ReleaseEntry_Data

// @f4 0x1400f1720
namespace ns_BSResource_EntryDBBase_ReleaseEntry_BSModelDB {
extern int MemoryManager_Instance_uiinitFence_address;
extern unsigned char MemoryManager_Instance_cbuffer_address[];
extern unsigned char BSResource_REntryCache_deadbeef_NiNode[];

bool BSModelDB_DBTraits_IsReleasable(void*, void*);
void BSModelDB_DBTraits_Destroy(void*);
void BSResource_EntryBase_dtor(void*);
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void BSResource_EntryQueue_Push_NiNode(void*, void*);

struct Queue
{
    uint8_t bytes[0x18];
};

struct NiRefObject
{
    virtual void vf0(int);
    virtual void vf1();
    int refCount;
};

struct REntry
{
    uint32_t hash;
    uint8_t pad04[8];
    volatile long state;
    uint8_t pad10[0x10];
    NiRefObject* node;
};

struct EntryDBBase
{
    uint8_t pad00[0x80];
    volatile long lock;
    uint8_t pad84[4];
    REntry** table;
    uint32_t size;
    uint32_t usedCount;
    uint32_t freeCount;
    uint8_t pad9c[0x88600 - 0x9c];
    Queue queues[512];
};

struct VLong
{
    volatile long v;
};

void BSResource_EntryDBBase_ReleaseEntry_BSModelDB(EntryDBBase* apDB, REntry* apEntry, uint32_t auiStep)
{
    VLong exchange;
    exchange.v = (long)0x80000000;
    VLong comparand;
    comparand.v = 0;

    long old = _InterlockedCompareExchange(&apDB->lock, exchange.v, comparand.v);
    if (old == 0)
    {
        _mm_mfence();
        int result = 2;

        if (BSModelDB_DBTraits_IsReleasable(apEntry, (uint8_t*)apEntry + 0x20))
        {
            exchange.v = 0x70000000;
            comparand.v = 0x40000000;
            if (_InterlockedCompareExchange(&apEntry->state, exchange.v, comparand.v) == 0x40000000)
            {
                uint32_t size = apDB->size;
                uint32_t idx = apEntry->hash & (size - 1);
                uint32_t mask = size - 1;
                REntry** table = apDB->table;
                result = 3;
                int remaining = (int)((uint32_t)(apDB->size));
                do
                {
                    REntry* p = table[idx];
                    if (p == apEntry)
                    {
                        table[idx] = (REntry*)BSResource_REntryCache_deadbeef_NiNode;
                        ++apDB->usedCount;
                        --apDB->freeCount;
                        result = 0;
                        break;
                    }
                    if (p == 0)
                        remaining = 1;
                    else
                        idx = (idx * 5 + 1) & mask;
                } while (--remaining != 0);
            }
        }
        _mm_mfence();
        exchange.v = 0;
        auto t1 = exchange.v;
        _InterlockedExchange(&apDB->lock, t1);
        if (result == 0 || result == 3)
        {
            BSModelDB_DBTraits_Destroy((uint8_t*)apEntry + 0x20);
            if (apEntry)
            {
                NiRefObject* node = apEntry->node;
                if (node)
                {
                    long newRef = _InterlockedDecrement((long*)&node->refCount);
                    if (newRef == 0)
                        node->vf1();
                }
                BSResource_EntryBase_dtor(apEntry);
                if (MemoryManager_Instance_uiinitFence_address != 2)
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer_address, &MemoryManager_Instance_uiinitFence_address);
                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer_address, apEntry, 0);
            }
            return;
        }
    }

    const uint32_t& queueIndex = (auiStep - 1) & 0x1ff;
    BSResource_EntryQueue_Push_NiNode(&apDB->queues[queueIndex], apEntry);
}
}   // namespace ns_BSResource_EntryDBBase_ReleaseEntry_BSModelDB

// @f4 0x1400f18b0
namespace ns_BSResource_EntryDBBase_ReleaseEntry_CoordData {
extern "C" {
extern char BSResource_REntryCache_deadbeef_CoordData;
bool __fastcall BSFaceGenDB_FG_DBTraits_IsReleasable(void* entry, void* data);
void __fastcall BSFaceGenDB_FG_DBTraits_Destroy(void* data);
void* __fastcall BSResource_Entry_scalar_deleting_dtor_CoordData(void* entry, uint32_t flags);
void __fastcall BSResource_EntryQueue_Push_CoordData(void* queue, void* entry);
}

namespace BSResource {

struct VolInt {
    volatile long v;
    explicit VolInt(long x) : v(x) {}
};

struct Entry {
    uint32_t uiHash;
    uint32_t pad04[2];
    VolInt uiState;
    uint8_t pad10[0x10];
    uint8_t kData[8];
};

struct Queue {
    uint8_t pad00[0x18];
};

struct EntryDBBase {
    uint8_t pad00[0x80];
    VolInt kLock;
    uint32_t pad84;
    Entry** ppTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint8_t pad9c[0x10564];
    Queue aQueues[0x20];

    void ReleaseEntry(Entry* apEntry, uint32_t auiSlot);
};

// Releases a resource cache entry or defers it to a release queue if locked.
// src: PC_PDB_2019 0x1400f18b0
void EntryDBBase::ReleaseEntry(Entry* apEntry, uint32_t auiSlot) {
    VolInt desired((long)0x80000000);
    VolInt expected(0);
    uint32_t res = 1;
    if (_InterlockedCompareExchange(&kLock.v, desired.v, expected.v) == 0) {
        _mm_mfence();
        res = 2;
        if (BSFaceGenDB_FG_DBTraits_IsReleasable(apEntry, apEntry->kData)) {
            VolInt des2((long)0x70000000);
            VolInt exp2((long)0x40000000);
            if (_InterlockedCompareExchange(&apEntry->uiState.v, des2.v, exp2.v) == 0x40000000) {
                uint32_t cap = uiCapacity;
                uint32_t mask = cap - 1;
                uint32_t idx = apEntry->uiHash & mask;
                Entry** table = ppTable;
                res = 3;
                uint32_t rem = cap;
                do {
                    Entry* cur = table[idx];
                    if (cur == apEntry) {
                        table[idx] = reinterpret_cast<Entry*>(&BSResource_REntryCache_deadbeef_CoordData);
                        ++uiTombstones;
                        --uiCount;
                        res = 0;
                        break;
                    }
                    if (cur == 0) {
                        rem = 1;
                    } else {
                        idx = (idx * 5 + 1) & mask;
                    }
                } while (--rem != 0);
            }
        }
        _mm_mfence();
        VolInt zero(0);
        _InterlockedExchange(&kLock.v, zero.v);
    }

    if (res == 0 || res == 3) {
        BSFaceGenDB_FG_DBTraits_Destroy(apEntry->kData);
        if (apEntry) {
            BSResource_Entry_scalar_deleting_dtor_CoordData(apEntry, 1);
        }
    } else {
        BSResource_EntryQueue_Push_CoordData(&aQueues[(auiSlot - 1) & 0x1f], apEntry);
    }
}

} // namespace BSResource
}   // namespace ns_BSResource_EntryDBBase_ReleaseEntry_CoordData

// @f4 0x1400f1a00
namespace ns_BSResource_EntryDBBase_ReleaseEntry_ModelDB {
extern "C" {
extern char BSResource_REntryCache_deadbeef_ModelDB;
extern uint8_t MemoryManager_Instance_cbuffer_address[];
extern uint32_t MemoryManager_Instance_uiinitFence_address;
bool __fastcall BGSCombinedCellGeometryDB_ModelDB_DBTraits_IsReleasable(void* entry, void* data);
void __fastcall BGSCombinedCellGeometryDB_ModelDB_DBTraits_Destroy(void* data);
void __fastcall BGSCombinedCellGeometryDB_ModelDB_DBTraits_StorageType_dtor(void* data);
void __fastcall BSResource_EntryBase_dtor(void* entry);
void __fastcall MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void __fastcall MemoryManager_Deallocate(void* mgr, void* ptr, bool aligned);
void __fastcall BSResource_EntryQueue_Push_ModelDB(void* queue, void* entry);
}

namespace BSResource {

struct VolInt {
    volatile long v;
    explicit VolInt(long x) : v(x) {}
};

struct Entry {
    uint32_t uiHash;
    uint32_t pad04[2];
    VolInt uiState;
    uint8_t pad10[0x10];
    uint8_t kData[8];
};

struct Queue {
    uint8_t pad00[0x18];
};

struct EntryDBBase {
    uint8_t pad00[0x80];
    VolInt kLock;
    uint32_t pad84;
    Entry** ppTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint8_t pad9c[0x90564];
    Queue aQueues[0x4];

    void ReleaseEntry(Entry* apEntry, uint32_t auiSlot);
};

// Releases a resource cache entry or defers it to a release queue if locked.
// src: PC_PDB_2019 0x1400f1a00
void EntryDBBase::ReleaseEntry(Entry* apEntry, uint32_t auiSlot) {
    VolInt desired((long)0x80000000);
    VolInt expected(0);
    uint32_t res = 1;
    if (_InterlockedCompareExchange(&kLock.v, desired.v, expected.v) == 0) {
        _mm_mfence();
        res = 2;
        if (BGSCombinedCellGeometryDB_ModelDB_DBTraits_IsReleasable(apEntry, apEntry->kData)) {
            VolInt des2((long)0x70000000);
            VolInt exp2((long)0x40000000);
            if (_InterlockedCompareExchange(&apEntry->uiState.v, des2.v, exp2.v) == 0x40000000) {
                uint32_t cap = uiCapacity;
                uint32_t mask = cap - 1;
                uint32_t idx = apEntry->uiHash & mask;
                Entry** table = ppTable;
                res = 3;
                uint32_t rem = cap;
                do {
                    Entry* cur = table[idx];
                    if (cur == apEntry) {
                        table[idx] = reinterpret_cast<Entry*>(&BSResource_REntryCache_deadbeef_ModelDB);
                        ++uiTombstones;
                        --uiCount;
                        res = 0;
                        break;
                    }
                    if (cur == 0) {
                        rem = 1;
                    } else {
                        idx = (idx * 5 + 1) & mask;
                    }
                } while (--rem != 0);
            }
        }
        _mm_mfence();
        VolInt zero(0);
        _InterlockedExchange(&kLock.v, zero.v);
    }

    if (res == 0 || res == 3) {
        BGSCombinedCellGeometryDB_ModelDB_DBTraits_Destroy(apEntry->kData);
        if (apEntry) {
            BGSCombinedCellGeometryDB_ModelDB_DBTraits_StorageType_dtor(apEntry->kData);
            BSResource_EntryBase_dtor(apEntry);
            if (MemoryManager_Instance_uiinitFence_address != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer_address, &MemoryManager_Instance_uiinitFence_address);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer_address, apEntry, false);
        }
    } else {
        BSResource_EntryQueue_Push_ModelDB(&aQueues[(auiSlot - 1) & 3], apEntry);
    }
}

} // namespace BSResource
}   // namespace ns_BSResource_EntryDBBase_ReleaseEntry_ModelDB

// @f4 0x1400f1b80
namespace ns_BSResource_EntryDBBase_ReleaseEntry_TRI {
extern "C" {
extern char BSResource_REntryCache_deadbeef_TRI;
bool __fastcall BSFaceGenDB_TRI_DBTraits_IsReleasable(void* entry, void* data);
void __fastcall BSFaceGenDB_TRI_DBTraits_Destroy(void* data);
void* __fastcall BSResource_Entry_scalar_deleting_dtor_TRI(void* entry, uint32_t flags);
void __fastcall BSResource_EntryQueue_Push_TRI(void* queue, void* entry);
}

namespace BSResource {

struct VolInt {
    volatile long v;
    explicit VolInt(long x) : v(x) {}
};

struct Entry {
    uint32_t uiHash;
    uint32_t pad04[2];
    VolInt uiState;
    uint8_t pad10[0x10];
    uint8_t kData[8];
};

struct Queue {
    uint8_t pad00[0x18];
};

struct EntryDBBase {
    uint8_t pad00[0x80];
    VolInt kLock;
    uint32_t pad84;
    Entry** ppTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint8_t pad9c[0x11564];
    Queue aQueues[0x20];

    void ReleaseEntry(Entry* apEntry, uint32_t auiSlot);
};

// Releases a resource cache entry or defers it to a release queue if locked.
// src: PC_PDB_2019 0x1400f1b80
void EntryDBBase::ReleaseEntry(Entry* apEntry, uint32_t auiSlot) {
    VolInt desired((long)0x80000000);
    VolInt expected(0);
    uint32_t res = 1;
    if (_InterlockedCompareExchange(&kLock.v, desired.v, expected.v) == 0) {
        _mm_mfence();
        res = 2;
        if (BSFaceGenDB_TRI_DBTraits_IsReleasable(apEntry, apEntry->kData)) {
            VolInt des2((long)0x70000000);
            VolInt exp2((long)0x40000000);
            if (_InterlockedCompareExchange(&apEntry->uiState.v, des2.v, exp2.v) == 0x40000000) {
                uint32_t cap = uiCapacity;
                uint32_t mask = cap - 1;
                uint32_t idx = apEntry->uiHash & mask;
                Entry** table = ppTable;
                res = 3;
                uint32_t rem = cap;
                do {
                    Entry* cur = table[idx];
                    if (cur == apEntry) {
                        table[idx] = reinterpret_cast<Entry*>(&BSResource_REntryCache_deadbeef_TRI);
                        ++uiTombstones;
                        --uiCount;
                        res = 0;
                        break;
                    }
                    if (cur == 0) {
                        rem = 1;
                    } else {
                        idx = (idx * 5 + 1) & mask;
                    }
                } while (--rem != 0);
            }
        }
        _mm_mfence();
        VolInt zero(0);
        _InterlockedExchange(&kLock.v, zero.v);
    }

    if (res == 0 || res == 3) {
        BSFaceGenDB_TRI_DBTraits_Destroy(apEntry->kData);
        if (apEntry) {
            BSResource_Entry_scalar_deleting_dtor_TRI(apEntry, 1);
        }
    } else {
        BSResource_EntryQueue_Push_TRI(&aQueues[(auiSlot - 1) & 0x1f], apEntry);
    }
}

} // namespace BSResource
}   // namespace ns_BSResource_EntryDBBase_ReleaseEntry_TRI

// @f4 0x1400f1f00
namespace ns_BSResource_Streamer_ReleaseRequestList_ModelDB {
// addr: 0x1400f1f00
// src: PC_PDB_2019 0x1400f1f00
// src: public symbol name, PC_PDB_2019 0x1400f1f00

// BSFixedString
struct LocalBSFixedString
{
    const char* pData;

    ~LocalBSFixedString() { BSFixedString_dtor(); }

    // release
    void BSFixedString_dtor() throw();
};

// BGSCombinedCellGeometryDB::ModelDB::DBTraits::ArgsType
struct LocalArgsType
{
    uint64_t uiData[3];

    ~LocalArgsType() { BGSCombinedCellGeometryDB_ModelDB_DBTraits_ArgsType_dtor(); }

    // destructor body
    void BGSCombinedCellGeometryDB_ModelDB_DBTraits_ArgsType_dtor() throw();
};

// BSResource::EntryBase
struct LocalEntryBase;

// BSResource::EntryDBBaseUtil::ReleaseEntryAction
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(LocalEntryBase* apEntry) throw();

// BSResource::EntryQueue
struct LocalEntryQueue
{
    LocalEntryBase* pHead;
    LocalEntryBase* pTail;
    uint32_t uiCount;
    uint32_t uiPad;

    // Push
    void BSResource_EntryQueue_Push_ModelDB(LocalEntryBase* apEntry) throw();
};

// BSResource::EntryDB for combined cell geometry models
struct LocalEntryDB
{
    uint8_t pad00000[0x90700];
    LocalEntryQueue queues[4];
    uint32_t uiQueueIndex;
};

extern LocalEntryDB* BSTSingletonSDMBase_pinstanceS_ModelDB;

// BSResource::RHandleType
struct RHandle
{
    LocalEntryBase* pEntry;

    RHandle(LocalEntryBase* apEntry) : pEntry(apEntry) {}

    ~RHandle()
    {
        LocalEntryBase* pOld = pEntry;
        if (pOld)
        {
            LocalEntryDB* pDB = BSTSingletonSDMBase_pinstanceS_ModelDB;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pOld))
            {
                uint32_t uiPrev = pDB->uiQueueIndex + 3;
                uint64_t uiSlot = uiPrev ^ (uiPrev & ~3u);
                ((LocalEntryQueue*)&((void**)pDB->queues)[uiSlot + uiSlot * 2])->BSResource_EntryQueue_Push_ModelDB(pOld);
            }
        }
    }
};

// BSResource::EntryDBTraits::CArgs
struct LocalCArgs
{
    LocalArgsType args;
    LocalBSFixedString name;
};

// BSResource::StreamerTraits::StreamRequest
struct LocalStreamRequest
{
    uint64_t uiKeyHigh;
    uint64_t uiKeyLow;
    uint64_t uiPad10;
    LocalStreamRequest* pNext;
    uint8_t pad20[0x18];
    LocalEntryBase* pEntry;
};

// BSTLocklessQueue::PtrMultiProdCons
struct LocalPtrMultiProdCons
{
    LocalStreamRequest* cells[0x2000];
    uint8_t areas[0x200];

    // Add
    void BSTLocklessQueue_PtrMultiProdCons_Add_BGSCombinedCellGeometryDB_ModelDB_StorageType_4096(LocalStreamRequest* apObject) throw();
};

// resource streamer with 4096 request slots
struct Streamer
{
    LocalStreamRequest* pTable[0x2000];
    LocalStreamRequest objects[0x1000];
    LocalPtrMultiProdCons freeList;
    LocalPtrMultiProdCons queue;
    LocalCArgs cargs[0x1000];

    // ReleaseRequest
    void ReleaseRequest(LocalStreamRequest* apReq)
    {
        RHandle kHandle(apReq->pEntry);
        apReq->pEntry = 0;

        cargs[static_cast<uint32_t>(apReq - objects)].~LocalCArgs();

        queue.BSTLocklessQueue_PtrMultiProdCons_Add_BGSCombinedCellGeometryDB_ModelDB_StorageType_4096(apReq);
    }

    // ReleaseRequestList
    void BSResource_Streamer_ReleaseRequestList_ModelDB(LocalStreamRequest*& apHead);
};

void Streamer::BSResource_Streamer_ReleaseRequestList_ModelDB(LocalStreamRequest*& apHead)
{
    LocalStreamRequest* pReq = apHead;
    while (pReq)
    {
        LocalStreamRequest* pNext = pReq->pNext;
        ReleaseRequest(pReq);
        pReq = pNext;
    }
    apHead = 0;
}
}   // namespace ns_BSResource_Streamer_ReleaseRequestList_ModelDB

// @f4 0x1400f2010
namespace ns_BSResource_Streamer_ReleaseRequestList_TRI {
// addr: 0x1400f2010
// src: PC_PDB_2019 0x1400f2010
// src: public symbol name, PC_PDB_2019 0x1400f2010

// BSFixedString
struct LocalBSFixedString
{
    const char* pData;

    ~LocalBSFixedString() { BSFixedString_dtor(); }

    // release
    void BSFixedString_dtor() throw();
};

// BSResource::EntryBase
struct LocalEntryBase;

// BSResource::EntryDBBaseUtil::ReleaseEntryAction
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(LocalEntryBase* apEntry) throw();

// BSResource::EntryQueue
struct LocalEntryQueue
{
    LocalEntryBase* pHead;
    LocalEntryBase* pTail;
    uint32_t uiCount;
    uint32_t uiPad;

    // Push
    void BSResource_EntryQueue_Push_TRI(LocalEntryBase* apEntry) throw();
};

// BSResource::EntryDB for face geometry tri data
struct LocalEntryDB
{
    uint8_t pad00000[0x11700];
    LocalEntryQueue queues[32];
    uint32_t uiQueueIndex;
};

extern LocalEntryDB* BSTSingletonSDMBase_pinstanceS_TRI;

// BSResource::RHandleType
struct RHandle
{
    LocalEntryBase* pEntry;

    RHandle(LocalEntryBase* apEntry) : pEntry(apEntry) {}

    ~RHandle()
    {
        LocalEntryBase* pOld = pEntry;
        if (pOld)
        {
            LocalEntryDB* pDB = BSTSingletonSDMBase_pinstanceS_TRI;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pOld))
            {
                uint32_t uiPrev = pDB->uiQueueIndex + 31;
                uint64_t uiSlot = uiPrev ^ (uiPrev & ~31u);
                ((LocalEntryQueue*)&((void**)pDB->queues)[(uiSlot << 1) + uiSlot])->BSResource_EntryQueue_Push_TRI(pOld);
            }
        }
    }
};

// BSResource::EntryDBTraits::CArgs
struct LocalCArgs
{
    LocalBSFixedString name;
    uint64_t uiData;
    LocalBSFixedString path;
};

// BSResource::StreamerTraits::StreamRequest
struct LocalStreamRequest
{
    uint64_t uiKeyHigh;
    uint64_t uiKeyLow;
    uint64_t uiPad10;
    LocalStreamRequest* pNext;
    uint8_t pad20[0x18];
    LocalEntryBase* pEntry;
};

// BSTLocklessQueue::PtrMultiProdCons
struct LocalPtrMultiProdCons
{
    LocalStreamRequest* cells[0x400];
    uint8_t areas[0x200];

    // Add
    void BSTLocklessQueue_PtrMultiProdCons_Add_TRI(LocalStreamRequest* apObject) throw();
};

// resource streamer with 512 request slots
struct Streamer
{
    LocalStreamRequest* pTable[0x400];
    LocalStreamRequest objects[0x200];
    LocalPtrMultiProdCons freeList;
    LocalPtrMultiProdCons queue;
    LocalCArgs cargs[0x200];

    // ReleaseRequest
    void ReleaseRequest(LocalStreamRequest* apReq)
    {
        RHandle kHandle(apReq->pEntry);
        apReq->pEntry = 0;

        cargs[static_cast<uint32_t>(apReq - objects)].~LocalCArgs();

        queue.BSTLocklessQueue_PtrMultiProdCons_Add_TRI(apReq);
    }

    // ReleaseRequestList
    void BSResource_Streamer_ReleaseRequestList_TRI(LocalStreamRequest*& apHead);
};

void Streamer::BSResource_Streamer_ReleaseRequestList_TRI(LocalStreamRequest*& apHead)
{
    LocalStreamRequest* pReq = apHead;
    while (pReq)
    {
        LocalStreamRequest* pNext = pReq->pNext;
        ReleaseRequest(pReq);
        pReq = pNext;
    }
    apHead = 0;
}
}   // namespace ns_BSResource_Streamer_ReleaseRequestList_TRI

// @f4 0x1400f22b0
namespace ns_BSTHashMapBase_Remove_QueuedReference {
struct Key {
    uint32_t value;
};

struct Object {
    void* vtable;
    void* field_08;
    uint8_t field_10[0x10];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
struct Holder {
    uint64_t field_00;
    Object inner;
};

bool BSTScatterTableKernel_ConditionalRemoveAt_ModelLoader_2(Object* object, void* data, uint32_t key, uint32_t* id, void* result);

bool BSTHashMapBase_Remove_QueuedReference(Holder* holder, uint32_t* id)
{
    Object* obj = &holder->inner;
    Key key;
    BSCRC32_GenerateCRC_2(&key, *id, 0);
    uint32_t value = key.value;
    void* data = obj->field_20;
    uint8_t result;
    return BSTScatterTableKernel_ConditionalRemoveAt_ModelLoader_2(obj, data, value, id, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_QueuedReference

// @f4 0x1400f2300
namespace ns_BSTIntrusiveRBTree_Remove_ModelDB {
struct TaggedRBNode {
    uint64_t entryField0;
    uint64_t entryField1;
    TaggedRBNode* left;
    TaggedRBNode* right;
    TaggedRBNode** rootPtr;
    uintptr_t parentAndColor;

    TaggedRBNode* GetParent() const {
        return reinterpret_cast<TaggedRBNode*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            parentAndColor |= 1;
        } else {
            parentAndColor &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_ModelLoader(TaggedRBNode** rootPtr, TaggedRBNode*& x, TaggedRBNode*& xParent);
extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_ModelLoader_4(TaggedRBNode** rootPtr, TaggedRBNode*& x, TaggedRBNode*& xParent);

// src: reasoned name (intrusive red-black tree node unlink with bit-0 color tag)
void UnlinkTaggedRBNode(TaggedRBNode* node) {
    bool isBlack = node->IsBlack();
    TaggedRBNode** rootPtr = node->rootPtr;
    TaggedRBNode* x;
    TaggedRBNode* xParent;
    TaggedRBNode* y = node;
    TaggedRBNode* cx;
    TaggedRBNode* cp;

    TaggedRBNode* left = node->left;
    TaggedRBNode* right = 0;
    if (left == 0) {
        cx = node->right;
        x = cx;
    } else {
        right = node->right;
        if (right == 0) {
            cx = left;
            x = cx;
        } else {
            y = right;
            while (y->left != 0) {
                y = y->left;
            }
            cx = y->right;
            x = cx;
        }
    }

    if (y == node) {
        cp = node->GetParent();
        xParent = cp;
        if (cx != 0) {
            cx->SetParent(cp);
        }
        if (cp != 0) {
            if (node == cp->left) {
                cp->left = cx;
            } else {
                cp->right = cx;
            }
        } else {
            *rootPtr = cx;
        }
    } else {
        left->SetParent(y);
        y->left = left;
        if (right == y) {
            cp = y;
            xParent = cp;
        } else {
            cp = y->GetParent();
            xParent = cp;
            if (cx != 0) {
                cx->SetParent(cp);
            }
            cp->left = cx;
            y->right = right;
            right->SetParent(y);
        }
        TaggedRBNode* nodeParent = node->GetParent();
        if (nodeParent != 0) {
            if (node == nodeParent->left) {
                nodeParent->left = y;
            } else {
                nodeParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->SetParent(nodeParent);
        bool yBlack = y->IsBlack();
        y->SetBlack(isBlack);
        isBlack = yBlack;
    }

    if (isBlack) {
        bool done = false;
        while (!done && cx != *rootPtr && (cx == 0 || cx->IsBlack())) {
            if (cx == cp->left) {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_ModelLoader(rootPtr, x, xParent);
            } else {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_ModelLoader_4(rootPtr, x, xParent);
            }
            if (!done) {
                cx = x;
                cp = xParent;
            } else {
                cx = x;
            }
        }
        if (cx != 0) {
            cx->SetBlack(true);
        }
    }
}
}   // namespace ns_BSTIntrusiveRBTree_Remove_ModelDB

// @f4 0x1400f24a0
namespace ns_BSTIntrusiveRBTree_Remove_TRI {
struct TaggedRBNode {
    uint64_t entryField0;
    uint64_t entryField1;
    TaggedRBNode* left;
    TaggedRBNode* right;
    TaggedRBNode** rootPtr;
    uintptr_t parentAndColor;

    TaggedRBNode* GetParent() const {
        return reinterpret_cast<TaggedRBNode*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            parentAndColor |= 1;
        } else {
            parentAndColor &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_ModelLoader_2(TaggedRBNode** rootPtr, TaggedRBNode*& x, TaggedRBNode*& xParent);
extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_ModelLoader_5(TaggedRBNode** rootPtr, TaggedRBNode*& x, TaggedRBNode*& xParent);

// src: reasoned name (intrusive red-black tree node unlink with bit-0 color tag)
void UnlinkTaggedRBNode(TaggedRBNode* node) {
    bool isBlack = node->IsBlack();
    TaggedRBNode** rootPtr = node->rootPtr;
    TaggedRBNode* x;
    TaggedRBNode* xParent;
    TaggedRBNode* y = node;
    TaggedRBNode* cx;
    TaggedRBNode* cp;

    TaggedRBNode* left = node->left;
    TaggedRBNode* right = 0;
    if (left == 0) {
        cx = node->right;
        x = cx;
    } else {
        right = node->right;
        if (right == 0) {
            cx = left;
            x = cx;
        } else {
            y = right;
            while (y->left != 0) {
                y = y->left;
            }
            cx = y->right;
            x = cx;
        }
    }

    if (y == node) {
        cp = node->GetParent();
        xParent = cp;
        if (cx != 0) {
            cx->SetParent(cp);
        }
        if (cp != 0) {
            if (node == cp->left) {
                cp->left = cx;
            } else {
                cp->right = cx;
            }
        } else {
            *rootPtr = cx;
        }
    } else {
        left->SetParent(y);
        y->left = left;
        if (right == y) {
            cp = y;
            xParent = cp;
        } else {
            cp = y->GetParent();
            xParent = cp;
            if (cx != 0) {
                cx->SetParent(cp);
            }
            cp->left = cx;
            y->right = right;
            right->SetParent(y);
        }
        TaggedRBNode* nodeParent = node->GetParent();
        if (nodeParent != 0) {
            if (node == nodeParent->left) {
                nodeParent->left = y;
            } else {
                nodeParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->SetParent(nodeParent);
        bool yBlack = y->IsBlack();
        y->SetBlack(isBlack);
        isBlack = yBlack;
    }

    if (isBlack) {
        bool done = false;
        while (!done && cx != *rootPtr && (cx == 0 || cx->IsBlack())) {
            if (cx == cp->left) {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_ModelLoader_2(rootPtr, x, xParent);
            } else {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_ModelLoader_5(rootPtr, x, xParent);
            }
            if (!done) {
                cx = x;
                cp = xParent;
            } else {
                cx = x;
            }
        }
        if (cx != 0) {
            cx->SetBlack(true);
        }
    }
}
}   // namespace ns_BSTIntrusiveRBTree_Remove_TRI

// @f4 0x1400f2640
namespace ns_BSTIntrusiveRBTree_Remove_NiTexture {
struct TaggedRBNode {
    uint64_t entryField0;
    uint64_t entryField1;
    TaggedRBNode* left;
    TaggedRBNode* right;
    TaggedRBNode** rootPtr;
    uintptr_t parentAndColor;

    TaggedRBNode* GetParent() const {
        return reinterpret_cast<TaggedRBNode*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            parentAndColor |= 1;
        } else {
            parentAndColor &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_ModelLoader_3(TaggedRBNode** rootPtr, TaggedRBNode*& x, TaggedRBNode*& xParent);
extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_ModelLoader_6(TaggedRBNode** rootPtr, TaggedRBNode*& x, TaggedRBNode*& xParent);

// src: reasoned name (intrusive red-black tree node unlink with bit-0 color tag)
void UnlinkTaggedRBNode(TaggedRBNode* node) {
    bool isBlack = node->IsBlack();
    TaggedRBNode** rootPtr = node->rootPtr;
    TaggedRBNode* x;
    TaggedRBNode* xParent;
    TaggedRBNode* y = node;
    TaggedRBNode* cx;
    TaggedRBNode* cp;

    TaggedRBNode* left = node->left;
    TaggedRBNode* right = 0;
    if (left == 0) {
        cx = node->right;
        x = cx;
    } else {
        right = node->right;
        if (right == 0) {
            cx = left;
            x = cx;
        } else {
            y = right;
            while (y->left != 0) {
                y = y->left;
            }
            cx = y->right;
            x = cx;
        }
    }

    if (y == node) {
        cp = node->GetParent();
        xParent = cp;
        if (cx != 0) {
            cx->SetParent(cp);
        }
        if (cp != 0) {
            if (node == cp->left) {
                cp->left = cx;
            } else {
                cp->right = cx;
            }
        } else {
            *rootPtr = cx;
        }
    } else {
        left->SetParent(y);
        y->left = left;
        if (right == y) {
            cp = y;
            xParent = cp;
        } else {
            cp = y->GetParent();
            xParent = cp;
            if (cx != 0) {
                cx->SetParent(cp);
            }
            cp->left = cx;
            y->right = right;
            right->SetParent(y);
        }
        TaggedRBNode* nodeParent = node->GetParent();
        if (nodeParent != 0) {
            if (node == nodeParent->left) {
                nodeParent->left = y;
            } else {
                nodeParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->SetParent(nodeParent);
        bool yBlack = y->IsBlack();
        y->SetBlack(isBlack);
        isBlack = yBlack;
    }

    if (isBlack) {
        bool done = false;
        while (!done && cx != *rootPtr && (cx == 0 || cx->IsBlack())) {
            if (cx == cp->left) {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_ModelLoader_3(rootPtr, x, xParent);
            } else {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_ModelLoader_6(rootPtr, x, xParent);
            }
            if (!done) {
                cx = x;
                cp = xParent;
            } else {
                cx = x;
            }
        }
        if (cx != 0) {
            cx->SetBlack(true);
        }
    }
}
}   // namespace ns_BSTIntrusiveRBTree_Remove_NiTexture

// @f4 0x1400f27e0
namespace ns_BSTScatterTableKernel_Remove_QueuedReference {
// The worker; its fifth argument receives a value the caller does not need.
void* BSTScatterTableKernel_ConditionalRemoveAt_ModelLoader_2(void* a, void* b, void* c, void* d, void** unused);

// Forward to BSTScatterTableKernel_ConditionalRemoveAt_ModelLoader_2, discarding its extra output.
void* BSTScatterTableKernel_Remove_QueuedReference(void* a, void* b, void* c, void* d)
{
    void* unused;
    return BSTScatterTableKernel_ConditionalRemoveAt_ModelLoader_2(a, b, c, d, &unused);
}
}   // namespace ns_BSTScatterTableKernel_Remove_QueuedReference

// @f4 0x1400f2800
namespace ns_BSTHashMapBase_RemoveAt_ModelLoader {
void BSTScatterTableBase_RemoveAtImpl_ModelLoader(void*, void*);

void* BSTHashMapBase_RemoveAt_ModelLoader(void* apArg1, void* apArg2)
{
    BSTScatterTableBase_RemoveAtImpl_ModelLoader(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 8), apArg2);
    return apArg2;
}
}   // namespace ns_BSTHashMapBase_RemoveAt_ModelLoader

// @f4 0x1400f2820
namespace ns_BSTHashMapBase_RemoveAt_ModelLoader_2 {
// BSTHashMapBase_RemoveAt_ModelLoader_2: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_ModelLoader(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_RemoveAt_ModelLoader_2(const uint32_t& a_key, void* a_value);
};
void Owner::BSTHashMapBase_RemoveAt_ModelLoader_2(const uint32_t& a_key, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_ModelLoader(t->entries, hash, a_key, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_ModelLoader_2

// @f4 0x1400f2880
namespace ns_BSTScatterTableKernel_RemoveAt_QueuedReference {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_ModelLoader(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_QueuedReference(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_ModelLoader(a, b, c, d, &value);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_QueuedReference

// @f4 0x1400f28b0
namespace ns_BSTScatterTableBase_RemoveAtImpl_ModelLoader {
extern "C" {
    void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, int seed);
    void BSTScatterTableEntry_operator_assign_QueuedReference(void* dst, const void* src);
}

struct ValObj {
    void (**vtbl)(...);
    uint8_t pad08[0x28];
    volatile long uiRefCount;
    void Destroy(uint32_t flag) {
        reinterpret_cast<void (*)(ValObj*, uint32_t)>(vtbl[0])(this, flag);
    }
};
struct Entry {
    uint32_t key;
    uint32_t pad04;
    ValObj* val;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;
};

struct Table {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    Entry* sentinel;
    uint64_t pad18;
    Entry* entries;

    Iter RemoveAtImpl(Iter pos);
};

// Erases an occupied entry from the scatter table and returns the next valid iterator.
// src: PC_PDB_2019 0x1400f28b0
Iter Table::RemoveAtImpl(Iter pos)
{
    Entry* cur = pos.cur;
    if (cur) {
        Entry* next = cur->next;
        if (next) {
            Entry* toFree;
            if (next == sentinel) {
                uint32_t h;
                BSCRC32_GenerateCRC_2(&h, cur->key, 0);
                Entry* bucket = &entries[h & (capacity - 1)];
                if (bucket != cur) {
                    if (bucket->next != cur) {
                        do {
                            bucket = bucket->next;
                        } while (bucket->next != cur);
                    }
                    bucket->next = sentinel;
                }
                toFree = cur;
                ++cur;
            } else {
                BSTScatterTableEntry_operator_assign_QueuedReference(cur, next);
                if (next < cur) {
                    ++cur;
                }
                toFree = next;
            }
            ValObj* v = toFree->val;
            toFree->next = 0;
            if (v && _InterlockedDecrement(&v->uiRefCount) == 0) {
                v->Destroy(1);
            }
            ++freeCount;
        }
        bool go = true;
        Entry* end = pos.end;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Iter ret;
    ret.cur = cur;
    ret.end = pos.end;
    return ret;
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_ModelLoader

// @f4 0x1400f29b0
namespace ns_BSTScatterTableBase_RemoveAtImpl_ModelLoader_2 {
struct BSTScatterTableBase_RemoveAtImpl_ModelLoader_2_Table {
    uint8_t base[0x20];
    void* entries;
};

struct BSTScatterTableBase_RemoveAtImpl_ModelLoader_2_Hash {
    uint32_t value;
};

void BSCRC32_GenerateCRC_2(BSTScatterTableBase_RemoveAtImpl_ModelLoader_2_Hash* result, uint32_t key, int seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_ModelLoader(BSTScatterTableBase_RemoveAtImpl_ModelLoader_2_Table* table, void* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);

// Hashes the key and inserts the key and value pair into the table's entry storage.
void* BSTScatterTableBase_RemoveAtImpl_ModelLoader_2(BSTScatterTableBase_RemoveAtImpl_ModelLoader_2_Table* table, const uint32_t* key, uint64_t value)
{
    BSTScatterTableBase_RemoveAtImpl_ModelLoader_2_Hash hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    uint64_t pending = value;
    return BSTScatterTableKernel_ConditionalRemoveAt_ModelLoader(table, table->entries, hash.value, key, &pending);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_ModelLoader_2

// @f4 0x1400f2a10
namespace ns_BSTObjectArena_CancelRefData_BSTObjectArenaScrapAlloc_128_RemoveHeadPage {
struct Block {
    uint64_t raw[0xc00 / 8];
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
    void BSTObjectArena_CancelRefData_BSTObjectArenaScrapAlloc_128_RemoveHeadPage(bool freeBlock);
};

// src: reasoned name (pop head block from queue and free or recycle)
void BlockQueue::BSTObjectArena_CancelRefData_BSTObjectArenaScrapAlloc_128_RemoveHeadPage(bool freeBlock) {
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
}   // namespace ns_BSTObjectArena_CancelRefData_BSTObjectArenaScrapAlloc_128_RemoveHeadPage

// @f4 0x1400f2a90
namespace ns_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_RemoveHeadPage {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* queue, void* page);

struct Page {
    uint8_t items[0x30];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    uint8_t* headPtr;
    uint8_t* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage(ChunkQueue* queue, bool freePages) {
    Page* cur = queue->head;
    Page* next = cur->next;
    if (cur == queue->tail) {
        queue->tailNext = &queue->head;
        queue->headPtr = 0;
        queue->curItem = 0;
        queue->tail = 0;
    } else {
        queue->curItem = next->items;
    }
    if (freePages) {
        BSTObjectArenaScrapAlloc_Deallocate(queue, cur);
    } else {
        cur->next = queue->freeList;
        queue->freeList = queue->head;
    }
    queue->head = next;
}
}   // namespace ns_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_RemoveHeadPage

// @f4 0x1400f2b00
namespace ns_BSTScatterTableBase_RemoveImpl_QueuedReference {
struct Entry;

struct FormTable
{
    uint32_t growthPolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_ModelLoader_2(FormTable* table, Entry* entries, uint32_t hash, const uint32_t& key, bool* movedEntry);

bool BSTScatterTableBase_RemoveImpl_QueuedReference(FormTable* table, const uint32_t& key)
{
    bool movedEntry;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_ModelLoader_2(table, table->entries, hash, key, &movedEntry);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_QueuedReference

// @f4 0x1400f2bb0
namespace ns_BSResource_Streamer_RescheduleEntry_BGSCombinedCellGeometryDB {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    volatile uint32_t uiState;
};

inline bool IsPending(const Entry* e) {
    if (!e) {
        return false;
    }
    uint32_t s = e->uiState & 0x70000000;
    return s != 0x30000000 && s != 0x40000000 && s != 0x50000000;
}

struct StreamRequest {
    uint64_t uiKey;
    uint8_t pad08[0x10];
    StreamRequest* pNextDead;
    uint8_t pad20[0x18];
    Entry* pEntry;
};

struct LightLock {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock {
    LightLock* pLock;
    explicit AutoLightLock(LightLock& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

} // namespace BSResource

extern "C" {
BSResource::StreamRequest* __fastcall BSResource_Streamer_TableFind_BGSCombinedCellGeometryDB(void* streamer, const BSResource::Entry* entry);
BSResource::StreamRequest* __fastcall BSTIntrusiveRBTree_Iterate_ModelDB(BSResource::StreamRequest* node);
void __fastcall BSTIntrusiveRBTree_Remove_ModelDB(BSResource::StreamRequest* node);
void __fastcall BSResource_Streamer_ScheduleRequest_ModelDB(void* streamer, BSResource::StreamRequest* req);
BSResource::StreamRequest* __fastcall BSTLocklessQueue_PtrMultiProdCons_Next_BGSCombinedCellGeometryDB_ModelDB_StorageType_4096(void* queue);
void __fastcall BSResource_Streamer_TableInsert_BGSCombinedCellGeometryDB(void* streamer, BSResource::StreamRequest* req);
void __fastcall BSResource_Streamer_ReleaseRequestList_ModelDB(void* streamer, BSResource::StreamRequest*& deadHead);
}

namespace BSResource {

struct Streamer {
    uint8_t pad0[0x50000];
    uint8_t kQueue[0x40400];
    LightLock kLock;
    uint8_t padLock[0x8c];
    StreamRequest* pCurrent;

    void RescheduleEntry(Entry* apEntry, uint32_t auiPriority);
};

// Reschedules a queued or active stream request to a higher priority.
// src: PC_PDB_2019 0x1400f2bb0
void Streamer::RescheduleEntry(Entry* apEntry, uint32_t auiPriority) {
    if (!apEntry) {
        return;
    }
    uint32_t state = apEntry->uiState & 0x70000000;
    if (state == 0x30000000 || state == 0x40000000 || state == 0x50000000) {
        return;
    }

    StreamRequest* pDeadHead = 0;
    {
        AutoLightLock guard(kLock);
        StreamRequest* pReq = BSResource_Streamer_TableFind_BGSCombinedCellGeometryDB(this, apEntry);
        if (pReq) {
            if (static_cast<uint32_t>(pReq->uiKey >> 32) > auiPriority) {
                if (pReq == pCurrent) {
                    pCurrent = BSTIntrusiveRBTree_Iterate_ModelDB(pReq);
                }
                BSTIntrusiveRBTree_Remove_ModelDB(pReq);
                pReq->uiKey = (static_cast<uint64_t>(auiPriority) << 32) | static_cast<uint32_t>(pReq->uiKey);
                BSResource_Streamer_ScheduleRequest_ModelDB(this, pReq);
            }
        } else {
            for (StreamRequest* pQReq = BSTLocklessQueue_PtrMultiProdCons_Next_BGSCombinedCellGeometryDB_ModelDB_StorageType_4096(kQueue); pQReq != 0; pQReq = BSTLocklessQueue_PtrMultiProdCons_Next_BGSCombinedCellGeometryDB_ModelDB_StorageType_4096(kQueue)) {
                _mm_mfence();
                if (IsPending(pQReq->pEntry)) {
                    if (pQReq->pEntry == apEntry) {
                        pQReq->uiKey = (pQReq->uiKey & 0xFFFFFFFFULL) | (static_cast<uint64_t>(auiPriority) << 32);
                    }
                    BSResource_Streamer_ScheduleRequest_ModelDB(this, pQReq);
                    BSResource_Streamer_TableInsert_BGSCombinedCellGeometryDB(this, pQReq);
                    continue;
                }
                StreamRequest* pOld = pDeadHead;
                pDeadHead = pQReq;
                pQReq->pNextDead = pOld;
            }
        }
    }
    BSResource_Streamer_ReleaseRequestList_ModelDB(this, pDeadHead);
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_RescheduleEntry_BGSCombinedCellGeometryDB

// @f4 0x1400f2d90
namespace ns_BSResource_Streamer_RescheduleEntry_BSTSmartPointer {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    volatile uint32_t uiState;
};

inline bool IsPending(const Entry* e) {
    if (!e) {
        return false;
    }
    uint32_t s = e->uiState & 0x70000000;
    return s != 0x30000000 && s != 0x40000000 && s != 0x50000000;
}

struct StreamRequest {
    uint64_t uiKey;
    uint8_t pad08[0x10];
    StreamRequest* pNextDead;
    uint8_t pad20[0x18];
    Entry* pEntry;
};

struct LightLock {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock {
    LightLock* pLock;
    explicit AutoLightLock(LightLock& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

} // namespace BSResource

extern "C" {
BSResource::StreamRequest* __fastcall BSResource_Streamer_TableFind_TRI(void* streamer, const BSResource::Entry* entry);
BSResource::StreamRequest* __fastcall BSTIntrusiveRBTree_Iterate_TRI(BSResource::StreamRequest* node);
void __fastcall BSTIntrusiveRBTree_Remove_TRI(BSResource::StreamRequest* node);
void __fastcall BSResource_Streamer_ScheduleRequest_TRI(void* streamer, BSResource::StreamRequest* req);
BSResource::StreamRequest* __fastcall BSTLocklessQueue_PtrMultiProdCons_Next_TRI(void* queue);
void __fastcall BSResource_Streamer_TableInsert_BSTSmartPointer(void* streamer, BSResource::StreamRequest* req);
void __fastcall BSResource_Streamer_ReleaseRequestList_TRI(void* streamer, BSResource::StreamRequest*& deadHead);
}

namespace BSResource {

struct Streamer {
    uint8_t pad0[0xa000];
    uint8_t kQueue[0x7400];
    LightLock kLock;
    uint8_t padLock[0x8c];
    StreamRequest* pCurrent;

    void RescheduleEntry(Entry* apEntry, uint32_t auiPriority);
};

// Reschedules a queued or active stream request to a higher priority.
// src: PC_PDB_2019 0x1400f2d90
void Streamer::RescheduleEntry(Entry* apEntry, uint32_t auiPriority) {
    if (!apEntry) {
        return;
    }
    uint32_t state = apEntry->uiState & 0x70000000;
    if (state == 0x30000000 || state == 0x40000000 || state == 0x50000000) {
        return;
    }

    StreamRequest* pDeadHead = 0;
    {
        AutoLightLock guard(kLock);
        StreamRequest* pReq = BSResource_Streamer_TableFind_TRI(this, apEntry);
        if (pReq) {
            if (static_cast<uint32_t>(pReq->uiKey >> 32) > auiPriority) {
                if (pReq == pCurrent) {
                    pCurrent = BSTIntrusiveRBTree_Iterate_TRI(pReq);
                }
                BSTIntrusiveRBTree_Remove_TRI(pReq);
                pReq->uiKey = (static_cast<uint64_t>(auiPriority) << 32) | static_cast<uint32_t>(pReq->uiKey);
                BSResource_Streamer_ScheduleRequest_TRI(this, pReq);
            }
        } else {
            for (StreamRequest* pQReq = BSTLocklessQueue_PtrMultiProdCons_Next_TRI(kQueue); pQReq != 0; pQReq = BSTLocklessQueue_PtrMultiProdCons_Next_TRI(kQueue)) {
                _mm_mfence();
                if (IsPending(pQReq->pEntry)) {
                    if (pQReq->pEntry == apEntry) {
                        pQReq->uiKey = (pQReq->uiKey & 0xFFFFFFFFULL) | (static_cast<uint64_t>(auiPriority) << 32);
                    }
                    BSResource_Streamer_ScheduleRequest_TRI(this, pQReq);
                    BSResource_Streamer_TableInsert_BSTSmartPointer(this, pQReq);
                    continue;
                }
                StreamRequest* pOld = pDeadHead;
                pDeadHead = pQReq;
                pQReq->pNextDead = pOld;
            }
        }
    }
    BSResource_Streamer_ReleaseRequestList_TRI(this, pDeadHead);
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_RescheduleEntry_BSTSmartPointer

// @f4 0x1400f2f70
namespace ns_BSTObjectArena_CancelRefData_BSTObjectArenaScrapAlloc_128_Reserve {
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0xc00];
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
void* BSTObjectArena_CancelRefData_BSTObjectArenaScrapAlloc_128_Reserve(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0xc00) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaScrapAlloc_Allocate(q, 0xc08);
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
    q->cur += 0x18;
    return slot;
}
}   // namespace ns_BSTObjectArena_CancelRefData_BSTObjectArenaScrapAlloc_128_Reserve

// @f4 0x1400f3000
namespace ns_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_Reserve {
void* BSTObjectArenaScrapAlloc_Allocate(void* heap, size_t size);

struct Pool {
    void* heap;
    uint64_t unk08;
    uint8_t** tail;
    uint8_t* curBlock;
    uint8_t* freeList;
    uint8_t* cursor;
    uint8_t* first;
    int32_t count;

    uint8_t* BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_Reserve();
};

uint8_t* Pool::BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_Reserve()
{
    if (!curBlock || cursor == curBlock + 0x30) {
        uint8_t* block = freeList;
        if (block) {
            freeList = *(uint8_t**)(block + 0x30);
        } else {
            block = (uint8_t*)BSTObjectArenaScrapAlloc_Allocate(this, 0x38);
        }
        if (block) {
            uint8_t** link = (uint8_t**)(block + 0x30);
            *link = 0;
            *tail = block;
            tail = link;
        }
        curBlock = block;
        cursor = block;
        if (!first) {
            first = block;
        }
    }
    uint8_t* result = cursor;
    ++count;
    cursor = result + 8;
    return result;
}
}   // namespace ns_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_Reserve

// @f4 0x1400f3080
namespace ns_BSPrecisionTimer_Reset {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

extern float BSPrecisionTimer_fFrequencyMS;
unsigned __int64 BSPrecisionTimer_GetTimer();

void BSPrecisionTimer_Reset(Object* apThis, float afArg1)
{
	unsigned __int64 r0 = BSPrecisionTimer_GetTimer();
	unsigned __int64 v0 = r0;
	apThis->u0 = v0;
	unsigned __int64 v1 = (__int64)(BSPrecisionTimer_fFrequencyMS * afArg1);
	float v2 = BSPrecisionTimer_fFrequencyMS * afArg1;
	apThis->u8 = v1;
}
}   // namespace ns_BSPrecisionTimer_Reset

// @f4 0x1400f30c0
namespace ns_AttachDistant3DTask_Run {
// Does nothing (an empty override or callback).
void AttachDistant3DTask_Run()
{
}
}   // namespace ns_AttachDistant3DTask_Run

// @f4 0x1400f30d0
namespace ns_BSResource_Streamer_ScheduleRequest_ModelDB {
// addr: 0x1400f31f0
// src: PC_PDB_2019 0x1400f31f0
// src: public symbol name, PC_PDB_2019 0x1400f31f0

struct StreamRequest
{
    uint64_t uiKeyHigh;
    uint64_t uiKeyLow;
};

// request used as the key when a null request is compared
extern StreamRequest BSResource_StreamerTraits_MaxKeyValue_ModelDB;

// key wrapper built from a request pointer
struct StreamRequestKey
{
    StreamRequest* pReq;

    StreamRequestKey(StreamRequest* apReq) : pReq(apReq) {}

    bool operator<(const StreamRequestKey& arRHS) const
    {
        return ((pReq->uiKeyLow < arRHS.pReq->uiKeyLow) & (pReq->uiKeyHigh == arRHS.pReq->uiKeyHigh)) | (pReq->uiKeyHigh < arRHS.pReq->uiKeyHigh);
    }
};

// BSTIntrusiveRBTree::Insert
void BSTIntrusiveRBTree_Insert_ModelDB(StreamRequest*& aprRoot, StreamRequest* apNode, StreamRequest*& aprCurr);

// resource streamer with 1024 request slots
struct Streamer
{
    uint8_t pad00000[0x90488];
    StreamRequest* pRoot;
    StreamRequest* pFirst;

    static const StreamRequestKey& GetKey(StreamRequest* apReq)
    {
        const StreamRequestKey& kKey = apReq ? StreamRequestKey(apReq) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue_ModelDB);
        const StreamRequestKey* pKey = &kKey;
        return *pKey;
    }

    // ScheduleRequest
    void BSResource_Streamer_ScheduleRequest_ModelDB(StreamRequest* apReq);
};

void Streamer::BSResource_Streamer_ScheduleRequest_ModelDB(StreamRequest* apReq)
{
    StreamRequest* pcurr;
    if (GetKey(apReq) < GetKey(pFirst))
        pFirst = apReq;
    BSTIntrusiveRBTree_Insert_ModelDB(pRoot, apReq, pcurr);
}
}   // namespace ns_BSResource_Streamer_ScheduleRequest_ModelDB

// @f4 0x1400f3160
namespace ns_BSResource_Streamer_ScheduleRequest_TRI {
// addr: 0x1400f3160
// src: PC_PDB_2019 0x1400f3160
// src: public symbol name, PC_PDB_2019 0x1400f3160

struct StreamRequest
{
    uint64_t uiKeyHigh;
    uint64_t uiKeyLow;
};

// request used as the key when a null request is compared
extern StreamRequest BSResource_StreamerTraits_MaxKeyValue_TRI;

// key wrapper built from a request pointer
struct StreamRequestKey
{
    StreamRequest* pReq;

    StreamRequestKey(StreamRequest* apReq) : pReq(apReq) {}

    bool operator<(const StreamRequestKey& arRHS) const
    {
        return ((pReq->uiKeyLow < arRHS.pReq->uiKeyLow) & (pReq->uiKeyHigh == arRHS.pReq->uiKeyHigh)) | (pReq->uiKeyHigh < arRHS.pReq->uiKeyHigh);
    }
};

// BSTIntrusiveRBTree::Insert
void BSTIntrusiveRBTree_Insert_TRI(StreamRequest*& aprRoot, StreamRequest* apNode, StreamRequest*& aprCurr);

// resource streamer with 512 request slots
struct Streamer
{
    uint8_t pad00000[0x11488];
    StreamRequest* pRoot;
    StreamRequest* pFirst;

    static const StreamRequestKey& GetKey(StreamRequest* apReq)
    {
        const StreamRequestKey& kKey = apReq ? StreamRequestKey(apReq) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue_TRI);
        const StreamRequestKey* pKey = &kKey;
        return *pKey;
    }

    // ScheduleRequest
    void BSResource_Streamer_ScheduleRequest_TRI(StreamRequest* apReq);
};

void Streamer::BSResource_Streamer_ScheduleRequest_TRI(StreamRequest* apReq)
{
    StreamRequest* pcurr;
    if (GetKey(apReq) < GetKey(pFirst))
        pFirst = apReq;
    BSTIntrusiveRBTree_Insert_TRI(pRoot, apReq, pcurr);
}
}   // namespace ns_BSResource_Streamer_ScheduleRequest_TRI

// @f4 0x1400f31f0
namespace ns_BSResource_Streamer_ScheduleRequest_NiTexture {
// addr: 0x1400f31f0
// src: PC_PDB_2019 0x1400f31f0
// src: public symbol name, PC_PDB_2019 0x1400f31f0

struct StreamRequest
{
    uint64_t uiKeyHigh;
    uint64_t uiKeyLow;
};

// request used as the key when a null request is compared
extern StreamRequest BSResource_StreamerTraits_MaxKeyValue_NiTexture;

// key wrapper built from a request pointer
struct StreamRequestKey
{
    StreamRequest* pReq;

    StreamRequestKey(StreamRequest* apReq) : pReq(apReq) {}

    bool operator<(const StreamRequestKey& arRHS) const
    {
        return ((pReq->uiKeyLow < arRHS.pReq->uiKeyLow) & (pReq->uiKeyHigh == arRHS.pReq->uiKeyHigh)) | (pReq->uiKeyHigh < arRHS.pReq->uiKeyHigh);
    }
};

// BSTIntrusiveRBTree::Insert
void BSTIntrusiveRBTree_Insert_NiTexture(StreamRequest*& aprRoot, StreamRequest* apNode, StreamRequest*& aprCurr);

// resource streamer with 1024 request slots
struct Streamer
{
    uint8_t pad00000[0x22488];
    StreamRequest* pRoot;
    StreamRequest* pFirst;

    static const StreamRequestKey& GetKey(StreamRequest* apReq)
    {
        const StreamRequestKey& kKey = apReq ? StreamRequestKey(apReq) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue_NiTexture);
        const StreamRequestKey* pKey = &kKey;
        return *pKey;
    }

    // ScheduleRequest
    void BSResource_Streamer_ScheduleRequest_NiTexture(StreamRequest* apReq);
};

void Streamer::BSResource_Streamer_ScheduleRequest_NiTexture(StreamRequest* apReq)
{
    StreamRequest* pcurr;
    if (GetKey(apReq) < GetKey(pFirst))
        pFirst = apReq;
    BSTIntrusiveRBTree_Insert_NiTexture(pRoot, apReq, pcurr);
}
}   // namespace ns_BSResource_Streamer_ScheduleRequest_NiTexture

// @f4 0x1400f32f0
namespace ns_BSTScatterTableKernel_SetAt_ModelLoader_2 {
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_QueuedReference(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_ModelLoader_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_QueuedReference(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_ModelLoader_2

// @f4 0x1400f3440
namespace ns_BSTScatterTableBase_SetAtImpl_ModelLoader_2 {
// A hash map whose entry table sits at +0x20.
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_ModelLoader(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_QueuedReference(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_ModelLoader_2(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_ModelLoader(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_QueuedReference(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_ModelLoader_2

// @f4 0x1400f3960
namespace ns_BSResource_Streamer_TableFind_BGSCombinedCellGeometryDB {
// Finds the entry for a key in the fixed open-addressing table (8192 slots, probing index * 5 + 1); returns null when
// the key is absent.

struct PooledEntry
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t key;    // 38
};

struct PooledEntryTable
{
	PooledEntry* BSResource_Streamer_TableFind_BGSCombinedCellGeometryDB(uint64_t a_key);

	PooledEntry* slots[0x2000];       // 00000
	PooledEntry pool[0x2000];         // 10000
	uint64_t unk90000;  // 90000
	uint64_t unk90008;  // 90008
	uint64_t unk90010;  // 90010
	uint64_t unk90018;  // 90018
	uint64_t unk90020;  // 90020
	uint64_t unk90028;  // 90028
	uint64_t unk90030;  // 90030
	uint64_t unk90038;  // 90038
	uint64_t unk90040;  // 90040
	uint64_t unk90048;  // 90048
	uint64_t unk90050;  // 90050
	uint64_t unk90058;  // 90058
	uint64_t unk90060;  // 90060
	uint64_t unk90068;  // 90068
	uint64_t unk90070;  // 90070
	uint64_t unk90078;  // 90078
	uint64_t unk90080;  // 90080
	uint64_t unk90088;  // 90088
	uint64_t unk90090;  // 90090
	uint64_t unk90098;  // 90098
	uint64_t unk900A0;  // 900A0
	uint64_t unk900A8;  // 900A8
	uint64_t unk900B0;  // 900B0
	uint64_t unk900B8;  // 900B8
	uint64_t unk900C0;  // 900C0
	uint64_t unk900C8;  // 900C8
	uint64_t unk900D0;  // 900D0
	uint64_t unk900D8;  // 900D8
	uint64_t unk900E0;  // 900E0
	uint64_t unk900E8;  // 900E8
	uint64_t unk900F0;  // 900F0
	uint64_t unk900F8;  // 900F8
	uint64_t unk90100;  // 90100
	uint64_t unk90108;  // 90108
	uint64_t unk90110;  // 90110
	uint64_t unk90118;  // 90118
	uint64_t unk90120;  // 90120
	uint64_t unk90128;  // 90128
	uint64_t unk90130;  // 90130
	uint64_t unk90138;  // 90138
	uint64_t unk90140;  // 90140
	uint64_t unk90148;  // 90148
	uint64_t unk90150;  // 90150
	uint64_t unk90158;  // 90158
	uint64_t unk90160;  // 90160
	uint64_t unk90168;  // 90168
	uint64_t unk90170;  // 90170
	uint64_t unk90178;  // 90178
	uint64_t unk90180;  // 90180
	uint64_t unk90188;  // 90188
	uint64_t unk90190;  // 90190
	uint64_t unk90198;  // 90198
	uint64_t unk901A0;  // 901A0
	uint64_t unk901A8;  // 901A8
	uint64_t unk901B0;  // 901B0
	uint64_t unk901B8;  // 901B8
	uint64_t unk901C0;  // 901C0
	uint64_t unk901C8;  // 901C8
	uint64_t unk901D0;  // 901D0
	uint64_t unk901D8;  // 901D8
	uint64_t unk901E0;  // 901E0
	uint64_t unk901E8;  // 901E8
	uint64_t unk901F0;  // 901F0
	uint64_t unk901F8;  // 901F8
	uint64_t unk90200;  // 90200
	uint64_t unk90208;  // 90208
	uint64_t unk90210;  // 90210
	uint64_t unk90218;  // 90218
	uint64_t unk90220;  // 90220
	uint64_t unk90228;  // 90228
	uint64_t unk90230;  // 90230
	uint64_t unk90238;  // 90238
	uint64_t unk90240;  // 90240
	uint64_t unk90248;  // 90248
	uint64_t unk90250;  // 90250
	uint64_t unk90258;  // 90258
	uint64_t unk90260;  // 90260
	uint64_t unk90268;  // 90268
	uint64_t unk90270;  // 90270
	uint64_t unk90278;  // 90278
	uint64_t unk90280;  // 90280
	uint64_t unk90288;  // 90288
	uint64_t unk90290;  // 90290
	uint64_t unk90298;  // 90298
	uint64_t unk902A0;  // 902A0
	uint64_t unk902A8;  // 902A8
	uint64_t unk902B0;  // 902B0
	uint64_t unk902B8;  // 902B8
	uint64_t unk902C0;  // 902C0
	uint64_t unk902C8;  // 902C8
	uint64_t unk902D0;  // 902D0
	uint64_t unk902D8;  // 902D8
	uint64_t unk902E0;  // 902E0
	uint64_t unk902E8;  // 902E8
	uint64_t unk902F0;  // 902F0
	uint64_t unk902F8;  // 902F8
	uint64_t unk90300;  // 90300
	uint64_t unk90308;  // 90308
	uint64_t unk90310;  // 90310
	uint64_t unk90318;  // 90318
	uint64_t unk90320;  // 90320
	uint64_t unk90328;  // 90328
	uint64_t unk90330;  // 90330
	uint64_t unk90338;  // 90338
	uint64_t unk90340;  // 90340
	uint64_t unk90348;  // 90348
	uint64_t unk90350;  // 90350
	uint64_t unk90358;  // 90358
	uint64_t unk90360;  // 90360
	uint64_t unk90368;  // 90368
	uint64_t unk90370;  // 90370
	uint64_t unk90378;  // 90378
	uint64_t unk90380;  // 90380
	uint64_t unk90388;  // 90388
	uint64_t unk90390;  // 90390
	uint64_t unk90398;  // 90398
	uint64_t unk903A0;  // 903A0
	uint64_t unk903A8;  // 903A8
	uint64_t unk903B0;  // 903B0
	uint64_t unk903B8;  // 903B8
	uint64_t unk903C0;  // 903C0
	uint64_t unk903C8;  // 903C8
	uint64_t unk903D0;  // 903D0
	uint64_t unk903D8;  // 903D8
	uint64_t unk903E0;  // 903E0
	uint64_t unk903E8;  // 903E8
	uint64_t unk903F0;  // 903F0
	uint64_t unk903F8;  // 903F8
	uint64_t unk90400;  // 90400
	uint64_t unk90408;  // 90408
	uint64_t unk90410;  // 90410
	uint64_t unk90418;  // 90418
	uint64_t unk90420;  // 90420
	uint64_t unk90428;  // 90428
	uint64_t unk90430;  // 90430
	uint64_t unk90438;  // 90438
	uint64_t unk90440;  // 90440
	uint64_t unk90448;  // 90448
	uint64_t unk90450;  // 90450
	uint64_t unk90458;  // 90458
	uint64_t unk90460;  // 90460
	uint64_t unk90468;  // 90468
	uint64_t unk90470;  // 90470
	uint64_t unk90478;  // 90478
	uint64_t unk90480;  // 90480
	uint64_t unk90488;  // 90488
	uint64_t unk90490;  // 90490
	PooledEntry* removed;             // 90498 (marks a freed slot)
	uint32_t count;                   // 904A0
};

PooledEntry* PooledEntryTable::BSResource_Streamer_TableFind_BGSCombinedCellGeometryDB(uint64_t a_key)
{
	uint32_t remaining = count;
	uint32_t index = (uint32_t)(a_key >> 4) & 0x1FFF;
	PooledEntry* result = 0;
	for (uint32_t tries = 0x2000; remaining != 0 && tries != 0; --tries) {
		PooledEntry* entry = slots[index];
		if (!entry) {
			remaining = 0;
		} else if (entry != removed) {
			if (entry->key == a_key) {
				result = entry;
				remaining = 0;
			} else {
				--remaining;
			}
		}
		index = (index * 5 + 1) & 0x1FFF;
	}
	return result;
}
}   // namespace ns_BSResource_Streamer_TableFind_BGSCombinedCellGeometryDB

// @f4 0x1400f39e0
namespace ns_BSResource_Streamer_TableFind_TRI {
struct AllocationRecord
{
    size_t size;
    size_t alignment;
    void* heap;
    void* owner;
    void* caller;
    AllocationRecord* previous;
    AllocationRecord* next;
    const void* address;
};

struct AllocationTableState
{
    AllocationRecord* deletedBucket;
    uint32_t count;
};

struct AllocationTable
{
    AllocationRecord* buckets[1024];

    const AllocationTableState& GetState() const
    {
        const size_t stateOffset = 0x11498;
        return *reinterpret_cast<const AllocationTableState*>(
            reinterpret_cast<const char*>(this) + stateOffset);
    }
};

AllocationRecord* BSResource_Streamer_TableFind_TRI(const AllocationTable* table, const void* address)
{
    uint32_t remaining = table->GetState().count;
    uint32_t bucket = (reinterpret_cast<uintptr_t>(address) >> 4) & 1023;
    AllocationRecord* result = 0;
    uint32_t probes = 1024;
    while (remaining)
    {
        if (!probes)
            break;
        AllocationRecord* record = table->buckets[bucket];
        if (!record)
        {
            remaining = 0;
        }
        else if (record != table->GetState().deletedBucket)
        {
            if (record->address == address)
            {
                result = record;
                remaining = 0;
            }
            else
            {
                --remaining;
            }
        }
        bucket = (bucket * 5 + 1) & 1023;
        --probes;
    }
    return result;
}
}   // namespace ns_BSResource_Streamer_TableFind_TRI

// @f4 0x1400f3a60
namespace ns_BSResource_Streamer_TableFind_NiTexture {
struct HashEntry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t key;
};

struct HashTable2048 {
    HashEntry* buckets[0x800];

    HashEntry* BSResource_Streamer_TableFind_NiTexture(uint64_t key);
};

HashEntry* HashTable2048::BSResource_Streamer_TableFind_NiTexture(uint64_t key) {
    const uint8_t* raw = reinterpret_cast<const uint8_t*>(this);
    uint32_t remaining = *reinterpret_cast<const uint32_t*>(raw + 0x224A0);
    uint32_t idx = static_cast<uint32_t>((key >> 4) & 0x7FF);
    HashEntry* result = 0;
    for (uint32_t probes = 0x800; remaining != 0 && probes != 0; --probes) {
        HashEntry* entry = buckets[idx];
        if (!entry) {
            remaining = 0;
        } else if (entry != *reinterpret_cast<HashEntry* const*>(raw + 0x22498)) {
            if (entry->key == key) {
                result = entry;
                remaining = 0;
            } else {
                --remaining;
            }
        }
        idx = (idx * 5 + 1) & 0x7FF;
    }
    return result;
}
}   // namespace ns_BSResource_Streamer_TableFind_NiTexture

// @f4 0x1400f3ae0
namespace ns_BSResource_Streamer_TableInsert_BGSCombinedCellGeometryDB {
struct Entry {
    char pad00[0x30];
    Entry** slot;  // 30 (where the table holds it)
    uint64_t key;           // 38
};

// An open-addressing table of 0x2000 entries (probe: index * 5 + 1).
struct EntryTable {
    Entry* slots[0x2000];   // 00000
    char pad10000[0x80498];
    Entry* removed;        // 90498 (tombstone)
    uint32_t count;                 // 904A0

    void BSResource_Streamer_TableInsert_BGSCombinedCellGeometryDB(Entry* entry);
};

// Insert `entry` into the first free (empty or removed) slot along its probe sequence.
void EntryTable::BSResource_Streamer_TableInsert_BGSCombinedCellGeometryDB(Entry* entry)
{
    uint32_t index = static_cast<uint32_t>((entry->key >> 4) & 0x1fff);
    uint32_t found = 0x2000;
    uint32_t tries = 0x2000;
    do
    {
        if (tries == 0)
        {
            break;
        }
        Entry* current = slots[index];
        if (current == NULL || current == removed)
        {
            found = index;
        }
        index = (index * 5 + 1) & 0x1fff;
        --tries;
    } while (found == 0x2000);
    Entry** slot = &slots[found];
    entry->slot = slot;
    *slot = entry;
    ++count;
}
}   // namespace ns_BSResource_Streamer_TableInsert_BGSCombinedCellGeometryDB

// @f4 0x1400f3b50
namespace ns_BSResource_Streamer_TableInsert_BSTSmartPointer {
struct Entry {
    char pad00[0x30];
    Entry** slot;  // 30 (where the table holds it)
    uint64_t key;           // 38
};

// An open-addressing table of 0x400 entries (probe: index * 5 + 1).
struct EntryTable {
    Entry* slots[0x400];   // 00000
    char pad02000[0xf498];
    Entry* removed;        // 11498 (tombstone)
    uint32_t count;                 // 114A0

    void BSResource_Streamer_TableInsert_BSTSmartPointer(Entry* entry);
};

// Insert `entry` into the first free (empty or removed) slot along its probe sequence.
void EntryTable::BSResource_Streamer_TableInsert_BSTSmartPointer(Entry* entry)
{
    uint32_t index = static_cast<uint32_t>((entry->key >> 4) & 0x3ff);
    uint32_t found = 0x400;
    uint32_t tries = 0x400;
    do
    {
        if (tries == 0)
        {
            break;
        }
        Entry* current = slots[index];
        if (current == NULL || current == removed)
        {
            found = index;
        }
        index = (index * 5 + 1) & 0x3ff;
        --tries;
    } while (found == 0x400);
    Entry** slot = &slots[found];
    entry->slot = slot;
    *slot = entry;
    ++count;
}
}   // namespace ns_BSResource_Streamer_TableInsert_BSTSmartPointer

// @f4 0x1400f3bc0
namespace ns_BSResource_Streamer_TableInsert_NiTexture {
struct Entry {
    char pad00[0x30];
    Entry** slot;  // 30 (where the table holds it)
    uint64_t key;           // 38
};

// An open-addressing table of 0x800 entries (probe: index * 5 + 1).
struct EntryTable {
    Entry* slots[0x800];   // 00000
    char pad04000[0x1e498];
    Entry* removed;        // 22498 (tombstone)
    uint32_t count;                 // 224A0

    void BSResource_Streamer_TableInsert_NiTexture(Entry* entry);
};

// Insert `entry` into the first free (empty or removed) slot along its probe sequence.
void EntryTable::BSResource_Streamer_TableInsert_NiTexture(Entry* entry)
{
    uint32_t index = static_cast<uint32_t>((entry->key >> 4) & 0x7ff);
    uint32_t found = 0x800;
    uint32_t tries = 0x800;
    do
    {
        if (tries == 0)
        {
            break;
        }
        Entry* current = slots[index];
        if (current == NULL || current == removed)
        {
            found = index;
        }
        index = (index * 5 + 1) & 0x7ff;
        --tries;
    } while (found == 0x800);
    Entry** slot = &slots[found];
    entry->slot = slot;
    *slot = entry;
    ++count;
}
}   // namespace ns_BSResource_Streamer_TableInsert_NiTexture

// @f4 0x1400f3c30
namespace ns_BSResource_Streamer_TableRemove_BGSCombinedCellGeometryDB {
extern "C" {
    void BSResource_Streamer_TableRemove_BGSCombinedCellGeometryDB(void* param_rcx, void* param_rdx);
}

struct ParamRDX {
    uint8_t unk00[0x30];
    uint64_t field_30;
};

struct ParamRCX {
    uint8_t unk00[0x90498];
    uint64_t field_90498;
    uint32_t unk904a0;
};

extern "C" void BSResource_Streamer_TableRemove_BGSCombinedCellGeometryDB(void* param_rcx, void* param_rdx) {
    ParamRCX* self = (ParamRCX*)param_rcx;
    ParamRDX* target = (ParamRDX*)param_rdx;

    uint64_t val_to_store = self->field_90498;
    uint64_t* dest = (uint64_t*)target->field_30;
    *dest = val_to_store;

    target->field_30 = 0;
    self->unk904a0 -= 1;
}
}   // namespace ns_BSResource_Streamer_TableRemove_BGSCombinedCellGeometryDB

// @f4 0x1400f3c50
namespace ns_BSResource_Streamer_TableRemove_BSTSmartPointer {
extern "C" {
    void BSResource_Streamer_TableRemove_BSTSmartPointer(void* param_rcx, void* param_rdx);
}

struct ParamRDX {
    uint8_t unk00[0x30];
    uint64_t field_30;
};

struct ParamRCX {
    uint8_t unk00[0x11498];
    uint64_t field_11498;
    uint32_t field_114a0;
};

extern "C" void BSResource_Streamer_TableRemove_BSTSmartPointer(void* param_rcx, void* param_rdx) {
    ParamRCX* self = (ParamRCX*)param_rcx;
    ParamRDX* target = (ParamRDX*)param_rdx;

    uint64_t val_to_store = self->field_11498;
    uint64_t* dest = (uint64_t*)target->field_30;
    *dest = val_to_store;

    target->field_30 = 0;
    self->field_114a0 -= 1;
}
}   // namespace ns_BSResource_Streamer_TableRemove_BSTSmartPointer

// @f4 0x1400f3c70
namespace ns_BSResource_Streamer_TableRemove_NiTexture {
// The engine-wide store: the pending value and the number of queued entries.
struct PendingStoreSmall
{
    uint8_t unk0000[0x22498];
    void* pending;    // 22498
    uint32_t queued;  // 224A0
};

// Queue entry whose slot at 0x30 receives the store's pending value.
struct QueuedSlotEntry
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void** slot;   // 30
};

// Hands the store's pending value to the entry's slot, clears the slot and drops
// the store's queued count.
void BSResource_Streamer_TableRemove_NiTexture(PendingStoreSmall* store, QueuedSlotEntry* entry)
{
    *entry->slot = store->pending;
    entry->slot = 0;
    --store->queued;
}
}   // namespace ns_BSResource_Streamer_TableRemove_NiTexture

// @f4 0x1400f3c90
namespace ns_BSEventFlag_Test {
extern "C" {
    typedef uint32_t (__stdcall *PFN_WaitForSingleObject)(void* hHandle, uint32_t dwMilliseconds);
    extern PFN_WaitForSingleObject imp_WaitForSingleObject;
}

bool BSEventFlag_Test(void* param_rcx)
{
    void* handle = *reinterpret_cast<void**>(param_rcx);
    uint32_t result = imp_WaitForSingleObject(handle, 0);

    return (result == 0);
}
}   // namespace ns_BSEventFlag_Test

// @f4 0x1400f3e50
namespace ns_BSResource_Streamer_UnscheduleRequest_ModelDB {
extern "C" void* BSTIntrusiveRBTree_Iterate_ModelDB(void* self);
extern "C" void BSTIntrusiveRBTree_Remove_ModelDB(void* self);

extern "C" void BSResource_Streamer_UnscheduleRequest_ModelDB(void* self, void* ptr)
{
    if (ptr == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x90490)) {
        void* result = BSTIntrusiveRBTree_Iterate_ModelDB(ptr);
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x90490) = result;
    }
    BSTIntrusiveRBTree_Remove_ModelDB(ptr);
}
}   // namespace ns_BSResource_Streamer_UnscheduleRequest_ModelDB

// @f4 0x1400f3e90
namespace ns_BSResource_Streamer_UnscheduleRequest_TRI {
extern "C" void* BSTIntrusiveRBTree_Iterate_TRI(void* self);
extern "C" void BSTIntrusiveRBTree_Remove_TRI(void* self);

extern "C" void BSResource_Streamer_UnscheduleRequest_BSFaceGenDB(void* self, void* node)
{
    if (node == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x11490)) {
        void* result = BSTIntrusiveRBTree_Iterate_TRI(node);
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x11490) = result;
    }
    BSTIntrusiveRBTree_Remove_TRI(node);
}
}   // namespace ns_BSResource_Streamer_UnscheduleRequest_TRI

// @f4 0x1400f3ed0
namespace ns_BSResource_Streamer_UnscheduleRequest_ModelLoader {
// The owner of the cached tree node: only the cache slot this wrapper touches.
// src: reasoned name
struct TreeOwner
{
    uint8_t m_auGap00[0x22490];  // 0x00
    void* m_pCachedNode;         // 0x22490
};

extern "C" void* BSTIntrusiveRBTree_Iterate_NiTexture(void* node);
extern "C" void BSTIntrusiveRBTree_Remove_NiTexture(void* node);

// Refreshes the cached node when it is the one being re-inserted, then inserts
// the node into its tree.  src: reasoned name
void BSResource_Streamer_UnscheduleRequest_ModelLoader(TreeOwner* self, void* node)
{
    if (node == self->m_pCachedNode)
        self->m_pCachedNode = BSTIntrusiveRBTree_Iterate_NiTexture(node);

    BSTIntrusiveRBTree_Remove_NiTexture(node);
}
}   // namespace ns_BSResource_Streamer_UnscheduleRequest_ModelLoader

// @f4 0x1400f3f60
namespace ns_BSTObjectArena_CancelRefData_BSTObjectArenaScrapAlloc_128_begin {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundaryC00(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0xc00) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0xc00);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace ns_BSTObjectArena_CancelRefData_BSTObjectArenaScrapAlloc_128_begin

// @f4 0x1400f3fd0
namespace ns_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_begin {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary30(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x30) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x30);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace ns_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_6_begin

// @f4 0x1400f40b0
namespace ns_Scaleform_SysAllocBase_initHeapEngine {
namespace Scaleform {
class SysAllocBase
{
public:
    virtual ~SysAllocBase();
    virtual bool initHeapEngine(const void* heapDesc);
    virtual bool shutdownHeapEngine();
};

// src: PC_PDB_2019 0x1400f40b0
bool SysAllocBase::initHeapEngine(const void* heapDesc)
{
    return false;
}
}
}   // namespace ns_Scaleform_SysAllocBase_initHeapEngine

// @f4 0x1400f40c0
namespace ns_ourMemalign {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Allocate(void*, void*, int, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);

void ourMemalign(int apArg1, void* apArg2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Allocate(MemoryManager_Instance_cbuffer, apArg2, apArg1, 1);
}
}   // namespace ns_ourMemalign

// @f4 0x1400f4110
namespace ns_ourMemalignFree {
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

void ourMemalignFree(void* object)
{
    if (object == nullptr)
        return;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, true);
}
}   // namespace ns_ourMemalignFree

// @f4 0x1400f4160
namespace ns_Scaleform_SysAllocBase_SingletonSupport_shutdownHeapEngine {
struct FunctionTable
{
    void (*callback)(void* holder, uint64_t arg);
};

struct CallbackTarget
{
    uint64_t unk00;
    uint64_t unk08;
    uint8_t flag;
};

struct CallbackHolder
{
    FunctionTable* table;
    CallbackTarget* target;
};

bool Scaleform_SysAlloc_shutdownHeapEngine();

bool Scaleform_SysAllocBase_SingletonSupport_shutdownHeapEngine(CallbackHolder* holder)
{
    bool result = Scaleform_SysAlloc_shutdownHeapEngine();
    CallbackTarget* target = holder->target;
    if (target != nullptr)
    {
        target->flag = 0;
        FunctionTable* table = holder->table;
        table->callback(holder, 0);
        holder->target = nullptr;
    }
    return result;
}
}   // namespace ns_Scaleform_SysAllocBase_SingletonSupport_shutdownHeapEngine

// @f4 0x1400f41b0
namespace ns_Scaleform_SysAllocBase_shutdownHeapEngine {
namespace Scaleform {
class SysAllocBase
{
public:
    virtual ~SysAllocBase();
    virtual bool initHeapEngine(const void* heapDesc);
    virtual bool shutdownHeapEngine();
};

// src: PC_PDB_2019 0x1400f41b0
bool SysAllocBase::shutdownHeapEngine()
{
    return true;
}
}
}   // namespace ns_Scaleform_SysAllocBase_shutdownHeapEngine

// @f4 0x1400f41c0
namespace ns_strrchr {
extern void (*imp_strrchr)(void);

void strrchr(void)
{
    imp_strrchr();
    return;
}
}   // namespace ns_strrchr

// @f4 0x1429a78b0
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_ModelLoader {
// The global 3x4 matrix, stored as three four-component rows.
struct Vec4 {
    float x;   // 0x00
    float y;   // 0x04
    float z;   // 0x08
    float w;   // 0x0c
};

extern Vec4 Scaleform_Render_Matrix3x4_float_Identity;

// Resets the global 3x4 matrix to identity.
// src: reasoned name
void init_Scaleform_Render_Matrix3x4_float_Identity_ModelLoader()
{
    float* m = (float*)&Scaleform_Render_Matrix3x4_float_Identity;
    for (int i = 0; i < 12; ++i)
        m[i] = 0.0f;
    m[0] = 1.0f;
    m[5] = 1.0f;
    m[10] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_ModelLoader

// @f4 0x1429a7900
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ModelLoader {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ModelLoader;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ModelLoader(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ModelLoader);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ModelLoader

// @f4 0x1429a7910
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ModelLoader {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ModelLoader;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ModelLoader(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ModelLoader);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ModelLoader

// @f4 0x1429a7920
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ModelLoader {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ModelLoader;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ModelLoader(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ModelLoader);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ModelLoader

// @f4 0x1429a7930
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_ModelLoader {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_ModelLoader;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_ModelLoader(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_ModelLoader);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_ModelLoader

// @f4 0x1429a7940
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ModelLoader {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ModelLoader;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ModelLoader(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ModelLoader);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ModelLoader

// @f4 0x1429a7950
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_ModelLoader {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_ModelLoader;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_ModelLoader(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_ModelLoader);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_ModelLoader

// @f4 0x1429a7960
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_ModelLoader {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_ModelLoader;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_ModelLoader(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_ModelLoader);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_ModelLoader

// @f4 0x1429a7970
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_ModelLoader {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_ModelLoader;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_ModelLoader(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_ModelLoader);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_ModelLoader

// @f4 0x1429a7980
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_ModelLoader {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_ModelLoader;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_ModelLoader(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_ModelLoader);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_ModelLoader

// @f4 0x1429a7990
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_ModelLoader {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_ModelLoader;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_ModelLoader(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_ModelLoader);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_ModelLoader

// @f4 0x1429a79a0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_ModelLoader {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_ModelLoader;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_ModelLoader(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_ModelLoader);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_ModelLoader

// @f4 0x1429a79b0
namespace ns_init_DEG_15_ModelLoader {
extern float DEG_1_ModelLoader;
extern float DEG_15_ModelLoader;

// Derives one global setting from another at startup.
void init_DEG_15_ModelLoader()
{
    DEG_15_ModelLoader = DEG_1_ModelLoader * 15.0f;
}
}   // namespace ns_init_DEG_15_ModelLoader

// @f4 0x1429a79d0
namespace ns_init_DEG_1_ModelLoader {
extern float DEG_TO_RAD_ModelLoader;
extern float DEG_1_ModelLoader;

void init_DEG_1_ModelLoader()
{
    DEG_1_ModelLoader = DEG_TO_RAD_ModelLoader;
}
}   // namespace ns_init_DEG_1_ModelLoader

// @f4 0x1429a79f0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_ModelLoader {
extern unsigned char EmptyIdentifierSC_ModelLoader[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_ModelLoader()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_ModelLoader, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_ModelLoader

// @f4 0x1429a7a00
namespace ns_init_bhkConvert_fBS2HkScaleSC_ModelLoader {
extern float fHk2BSScaleSC_ModelLoader;
extern float fBS2HkScaleSC_ModelLoader;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_ModelLoader()
{
    fBS2HkScaleSC_ModelLoader = 1.0f / fHk2BSScaleSC_ModelLoader;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_ModelLoader

// @f4 0x1429a7b00
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ModelLoader {
extern float DEG_15_ModelLoader;
extern float fMaxAngleToConsiderForwardC_ModelLoader;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_ModelLoader()
{
    fMaxAngleToConsiderForwardC_ModelLoader = DEG_15_ModelLoader;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ModelLoader

// @f4 0x1429a7b20
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ModelLoader {
extern float DEG_15_ModelLoader;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_ModelLoader;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ModelLoader()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_ModelLoader = DEG_15_ModelLoader;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ModelLoader

// @f4 0x1429a7b40
namespace ns_init_Movement_Constants_fSmallAngleS_ModelLoader {
extern float DEG_1_ModelLoader;
extern float fSmallAngleS_ModelLoader;

void init_Movement_Constants_fSmallAngleS_ModelLoader()
{
    fSmallAngleS_ModelLoader = DEG_1_ModelLoader;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_ModelLoader

// @f4 0x1429a7b60
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ModelLoader {
extern float DEG_1_ModelLoader;
extern float fSmallAngleSpeedS_ModelLoader;

void init_Movement_Constants_fSmallAngleSpeedS_ModelLoader()
{
    fSmallAngleSpeedS_ModelLoader = DEG_1_ModelLoader;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ModelLoader

// @f4 0x1429a7b80
namespace ns_init_bhkConvert_vBS2HkScaleSC_ModelLoader {
extern "C" float fBS2HkScaleSC_ModelLoader;
extern "C" float vBS2HkScaleSC_ModelLoader;
extern "C" float vBS2HkScaleSC_m128_f32_1_ModelLoader;
extern "C" float vBS2HkScaleSC_m128_f32_2_ModelLoader;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_ModelLoader()
{
    float v = fBS2HkScaleSC_ModelLoader;
    vBS2HkScaleSC_ModelLoader = v;
    vBS2HkScaleSC_m128_f32_1_ModelLoader = v;
    vBS2HkScaleSC_m128_f32_2_ModelLoader = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_ModelLoader

// @f4 0x1429a7bb0
namespace ns_init_bhkConvert_vHk2BSScaleSC_ModelLoader {
extern "C" float fHk2BSScaleSC_ModelLoader;
extern "C" float vHk2BSScaleSC_ModelLoader;
extern "C" float vHk2BSScaleSC_m128_f32_1_ModelLoader;
extern "C" float vHk2BSScaleSC_m128_f32_2_ModelLoader;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_ModelLoader()
{
    float v = fHk2BSScaleSC_ModelLoader;
    vHk2BSScaleSC_ModelLoader = v;
    vHk2BSScaleSC_m128_f32_1_ModelLoader = v;
    vHk2BSScaleSC_m128_f32_2_ModelLoader = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_ModelLoader

// @f4 0x142b55320
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ModelLoader {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot {
    BSHandleRefObject* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + objectHandleSlotCount;
    do {
        BSHandleRefObject* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ModelLoader

// @f4 0x142b55380
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ModelLoader {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ModelLoader()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ModelLoader

// @f4 0x142b55390
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ModelLoader {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ModelLoader()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ModelLoader

// @f4 0x142b553a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ModelLoader {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ModelLoader()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ModelLoader

// @f4 0x142b553b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_ModelLoader {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_ModelLoader()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_ModelLoader

// @f4 0x142b553c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ModelLoader {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ModelLoader()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ModelLoader

// @f4 0x142b553d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_ModelLoader {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_ModelLoader()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_ModelLoader

// @f4 0x142b553e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_ModelLoader {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_ModelLoader()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_ModelLoader

// @f4 0x142b553f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_ModelLoader {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_ModelLoader()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_ModelLoader

// @f4 0x142b55400
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_ModelLoader {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_ModelLoader()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_ModelLoader

// @f4 0x142b55410
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_ModelLoader {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_ModelLoader()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_ModelLoader

// @f4 0x142b55420
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_ModelLoader {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_ModelLoader()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_ModelLoader

// @f4 0x142b554b0
namespace ns_atexit_BSTSingletonImplicit_instance_MemoryLevelManager {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSTSingletonImplicit_MemoryLevelManager_QInstance_instance;
void MemoryLevelManager_dtor(void *object);

void atexit_BSTSingletonImplicit_instance_MemoryLevelManager() { MemoryLevelManager_dtor(&BSTSingletonImplicit_MemoryLevelManager_QInstance_instance); }
}   // namespace ns_atexit_BSTSingletonImplicit_instance_MemoryLevelManager
