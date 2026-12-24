// Functions of game/ai/combat/CombatPath in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include "Actor.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSPointerHandle.h"
#include "BSPathingLocation.h"
#include "BSFixedString.h"
#include "IMovementInterface.h"
#include "TESObjectREFR.h"
#include "MagicTarget.h"
#include "Setting.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <emmintrin.h>
#include "TESForm.h"
#include "BSIntrusiveRefCounted.h"
#include "BSReadWriteLock.h"
#include "BSTSingletonSDM.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include <new>
#include <stddef.h>
#include <string.h>
#include <float.h>

// @f4 0x1411d8d40
namespace ns_CombatPath_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* CombatPath_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_CombatPath_lambda_3763db3e_ctor

// @f4 0x1411d8d60
namespace ns_CombatPath_lambda_3763db3e_operator_call {
void BSTSmartPointerPrivate_IfHelperDummy();

typedef void (*BoolType)();

static inline BoolType ToBool(void* const* handle)
{
    return *handle == 0 ? 0 : &BSTSmartPointerPrivate_IfHelperDummy;
}

bool CombatPath_lambda_3763db3e_operator_call(void*** self, void** other)
{
    if (ToBool(other) == ToBool(self[0])) {
        *self[1] = other;
    }
    return *self[1] == 0;
}
}   // namespace ns_CombatPath_lambda_3763db3e_operator_call

// @f4 0x1411d8da0
namespace ns_CombatPath_lambda_3917b636_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* CombatPath_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_CombatPath_lambda_3917b636_ctor

// @f4 0x1411d8db0
namespace ns_CombatPath_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CombatPath_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_CombatPath_lambda_3917b636_operator_call

// @f4 0x1411d8e00
namespace ns_CombatPath_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatPath_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_CombatPath_lambda_4b841932_operator_call

// @f4 0x1411d8e50
namespace ns_CombatPath_ctor {
class ObjectRefHandle
{
public:
    ObjectRefHandle(const ObjectRefHandle& other) : handle(other.handle) {}

    uint32_t handle;
};

class TESObjectREFR
{
public:
    ObjectRefHandle Actor_GetActorHandle();
};

struct CombatPathParams
{
    uint32_t flags;
    uint32_t unk04;
};

extern const void* const NiRefObject_vftable[];
extern const void* const CombatPath_vftable[];
extern long NiRefObject_ms_uiObjects;

struct PathTarget
{
    ObjectRefHandle target;
    uint32_t unk04;
    void* unk08;

    void Init()
    {
        target.handle = 0;
        unk04 = 0;
        unk08 = 0;
    }
};

struct FloatPair
{
    float first;
    float second;

    void Init()
    {
        first = -3.402823466e+38f;
        second = -3.402823466e+38f;
    }
};

class CombatPath
{
public:
    const void* const* vtable;
    long refCount;
    uint32_t unk0C;
    PathTarget target;
    FloatPair unk20;
    FloatPair unk28;
    void* unk30;
    uint32_t flags;

    CombatPath* CombatPath_ctor(TESObjectREFR* ref, CombatPathParams params);
};

// Constructs the path for ref (NiRefObject base, then the CombatPath fields).
CombatPath* CombatPath::CombatPath_ctor(TESObjectREFR* ref, CombatPathParams params)
{
    vtable = NiRefObject_vftable;
    refCount = 0;
    _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    vtable = CombatPath_vftable;
    target.Init();
    unk20.Init();
    unk30 = 0;
    unk28.Init();
    flags = params.flags & 0xFFF8;
    target.target = ref->Actor_GetActorHandle();
    return this;
}
}   // namespace ns_CombatPath_ctor

// @f4 0x1411d8f80
namespace ns_CombatPath_Update {
class CombatPath;

// Told about a combat path's progress; the listeners of a path form a list (names assumed).
class CombatPathListener
{
public:
    virtual ~CombatPathListener();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void HandlePathUpdate(CombatPath* apPath);   // slot 7

    void* pUnknown08;
    CombatPathListener* pNext;   // 0x10
};

// src: PC_PDB_2019 (CombatPath: its state at 0x14, the previous state at 0x18, the listeners at 0x30; state values
// named from their use)
class CombatPath
{
public:
    enum STATE
    {
        STATE_NONE = 0,
        STATE_MOVING_FIRST = 1,
        STATE_WAITING = 4,
        STATE_RETRY = 6,
        STATE_PATHING = 7,
        STATE_FAILED = 9,
    };

    virtual ~CombatPath();
    virtual void Unknown008();
    virtual void Unknown010();
    virtual void Unknown018();
    virtual void Unknown020();
    virtual void Unknown028();
    virtual void Unknown030();
    virtual void Unknown038();
    virtual void Unknown040();
    virtual void Unknown048();
    virtual void Unknown050();
    virtual void Unknown058();
    virtual void Unknown060();
    virtual void Unknown068();
    virtual void Unknown070();
    virtual void Unknown078();
    virtual void Unknown080();
    virtual void Unknown088();
    virtual void Unknown090();
    virtual void Unknown098();
    virtual void Unknown0a0();
    virtual void Unknown0a8();
    virtual void UpdateMovement();   // slot 22 (+0xb0, name assumed)

    virtual void Update();

protected:
    void UpdatePathState();
    void StopMoving(float afTime);
    void SetState(STATE aeState);
    void RetryPath();

    bool IsMoving() const { return eState >= 1 && eState <= 4; }

    // Lets every listener know the path was updated.
    void NotifyListeners()
    {
        CombatPathListener* pListener = pListeners;
        while (pListener)
        {
            CombatPathListener* pNext = pListener->pNext;
            pListener->HandlePathUpdate(this);
            pListener = pNext;
        }
    }

    char cPathData08[0x14 - 0x8];
    STATE eState;                       // 0x14
    STATE ePreviousState;               // 0x18
    char cPathData1c[0x30 - 0x1c];
    CombatPathListener* pListeners;     // 0x30
};

// src: PC_PDB_2019 (CombatPathManager)
class CombatPathManager
{
public:
    CombatPath::STATE UpdatePath(const CombatPath* apPath);
};

extern CombatPathManager* BSTSingletonSDMBase_pinstanceS_CombatPathManager;   // the combat path manager
extern const float real_bf800000;          // the time to stop over

// Moves the path on by its state.
// src: PC_PDB_2019 0x1411d8f80
void CombatPath::Update()
{
    const STATE eCurrentState = eState;
    ePreviousState = eCurrentState;
    if (IsMoving() & (eCurrentState != STATE_WAITING))
    {
        UpdatePathState();
        if (IsMoving())
        {
            UpdateMovement();
            NotifyListeners();
        }
        else
        {
            StopMoving(real_bf800000);
        }
    }
    else if (eCurrentState == STATE_WAITING)
    {
        NotifyListeners();
    }
    else if (eCurrentState == STATE_PATHING)
    {
        const STATE eNewState = BSTSingletonSDMBase_pinstanceS_CombatPathManager->UpdatePath(this);
        if (eNewState == STATE_RETRY)
            RetryPath();
        else
            SetState(eNewState);
    }
    else if (eCurrentState == STATE_FAILED)
    {
        RetryPath();
    }
}
}   // namespace ns_CombatPath_Update

// @f4 0x1411d9090
namespace ns_CombatPath_QBuildingFailed {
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
	virtual Result0* V17();
	char pad08[0xc];
	unsigned int u14;
};

struct Result0
{
	char pad00[0x144];
	unsigned int u144;
};

unsigned char CombatPath_QBuildingFailed(Object* apThis)
{
	Result0* r0 = apThis->V17();
	if (apThis->u14 == 6)
	{
	unsigned int v0 = r0->u144 >> 1;
	if (!r0 || !((unsigned char)(v0) & 1))
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_CombatPath_QBuildingFailed

// @f4 0x1411d90d0
namespace ns_CombatPath_Queue {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
};
typedef void (*Callback)(void);

int BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(__int64, __int64);
int CombatEventSource_NotifyInternal_CombatPathStateChangeEvent(__int64, __int64);

void CombatPath_Queue(__int64 obj)
{
    struct Locals {
        __int64 first;
        __int64 unused;
        __int64 second;
        __int64 third;
        int fourth;
        int fifth;
    } locals;
    unsigned int value2;
    __int64 value3;
    __int64 value4;
    int value5;
    unsigned int value6;
    __int64 ptr;
    __int64 value7;
    unsigned int value8;
    __int64 value9;
    __int64 ptr2;
    if ((unsigned int)*(int*)((char*)obj + 0x14) - 5 > 3) {
        ((Callback)*(__int64*)((char*)*(__int64*)obj + 0xd0))();
    }
    unsigned int value = *(int*)((char*)obj + 0x14);
    if (value != 7) {
        value2 = *(int*)((char*)obj + 0x10);
        value3 = (__int64)&locals;
        value4 = (__int64)&value5;
        *(int*)((char*)obj + 0x14) = 7;
        locals.first = 0;
        value5 = value2;
        value6 = BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(value4, value3);
        ptr = locals.first;
        if (ptr != 0) {
            value7 = *(__int64*)((char*)ptr + 0x328);
            if (value7 != 0) {
                value6 = (unsigned int)*(int*)((char*)obj + 0x38) >> 4;
                if (((unsigned char)value6 & 1) == 0) {
                    value8 = *(int*)((char*)obj + 0x14);
                    value9 = (__int64)&locals.second;
                    locals.second = ptr;
                    locals.third = obj;
                    locals.fourth = value;
                    locals.fifth = value8;
                    value6 = CombatEventSource_NotifyInternal_CombatPathStateChangeEvent(value7, value9);
                }
            }
            ptr2 = ptr + 32;
            if (((unsigned int)(int)_InterlockedDecrement((long*)((char*)ptr2 + 8)) & 1023) == 0) {
                *(__int64*)ptr2;
                ((VObject*)ptr2)->Unk_01();
            }
        }
    }
}
}   // namespace ns_CombatPath_Queue

// @f4 0x1411d91a0
namespace ns_CombatPath_Start {
struct vc0 {
    virtual void s0();
    virtual void s1();
};

int BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(__int64, __int64);
void CombatPath_StartPath(__int64);
unsigned char CombatPath_StartQueuedPath();
void CombatPath_SetState(__int64, int);
int CombatEventSource_NotifyInternal_CombatPathStateChangeEvent(__int64, __int64);

void CombatPath_Start(__int64 a0)
{
    unsigned int v1004;
    __int64 v1005;
    unsigned int v1006;
    __int64 v1007;
    unsigned char v1012;
    __int64 v1021;
    unsigned int v1035;
    unsigned int v1036;
    __int64 v1037;
    __int64 v1038;
    unsigned int v1043;
    __int64 v1052;
    __int64 v1053;
    unsigned int v1054;
    unsigned int v1055;
    __int64 v1056;
    __int64 v1069;
    unsigned int v1072;
    unsigned char v1094;
    unsigned int v1103;
    unsigned int v1104;
    unsigned int v1105;
    __int64 v1106;
    unsigned char t10;
    __int64 t14;
    unsigned int t16;
    v1004 = (unsigned int)(*(int*)((char*)((__int64)(a0)) + 20));
    v1005 = (__int64)((__int64)(a0));
    if (v1004 != (unsigned int)8) {
        struct { __int64 q[5]; } lframe;
        int v_lh0;
        v1006 = (unsigned int)(v1004 + (unsigned int)(-5));
        if (v1006 > (unsigned int)1) {
            v1007 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
            v1012 = (unsigned char)((unsigned char (*)(void))(*(__int64*)((char*)(v1007) + 200)))();
            if (v1012 != (unsigned char)0) {
                v1021 = (__int64)(v1005);
                CombatPath_StartPath((__int64)(v1021));
            }
        }
        v1035 = (unsigned int)(*(int*)((char*)(v1005) + 20));
        if (v1035 != (unsigned int)1) {
            v1036 = (unsigned int)(*(int*)((char*)(v1005) + 16));
            v1037 = (__int64)((__int64)&lframe);
            v1038 = (__int64)((__int64)&v_lh0);
            *(int*)((char*)(v1005) + 20) = (int)((int)1);
            *(__int64*)((char*)((__int64)&lframe)) = (__int64)((__int64)0);
            v_lh0 = (int)(v1036);
            v1043 = (int)BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange((__int64)(v1038), (__int64)(v1037));
            v1052 = (__int64)(*(__int64*)((char*)((__int64)&lframe)));
            if (v1052 != (__int64)0) {
                v1053 = (__int64)(*(__int64*)((char*)(v1052) + 808));
                if (v1053 != (__int64)0) {
                    v1054 = (unsigned int)(*(int*)((char*)(v1005) + 56));
                    v1043 = (unsigned int)(v1054 >> (unsigned char)4);
                    t10 = (unsigned char)((unsigned char)(v1043) & (unsigned char)1);
                    if (t10 == (unsigned char)0) {
                        v1055 = (unsigned int)(*(int*)((char*)(v1005) + 20));
                        v1056 = (__int64)((__int64)&lframe + (__int64)16);
                        *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1052);
                        *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1005);
                        *(int*)((char*)((__int64)&lframe) + 32) = (int)(v1035);
                        *(int*)((char*)((__int64)&lframe) + 36) = (int)(v1055);
                        v1043 = (int)CombatEventSource_NotifyInternal_CombatPathStateChangeEvent((__int64)(v1053), (__int64)(v1056));
                    }
                }
                v1069 = (__int64)(v1052 + (__int64)32);
                t14 = (__int64)((__int64)&*(int*)((char*)(v1069) + 8));
                v1072 = (int)_InterlockedDecrement((long*)(t14));
                t16 = (unsigned int)(v1072 & (unsigned int)1023);
                if (t16 == (unsigned int)0) {
                    (*(__int64*)((char*)(v1069)));
                    ((vc0*)(v1069))->s1();
                }
            }
        }
        return;
    }
    *(int*)((char*)((__int64)(a0)) + 24) = (int)((int)8);
    v1094 = (unsigned char)CombatPath_StartQueuedPath();
    v1103 = (unsigned int)((int)6);
    v1104 = (unsigned int)((int)2);
    v1105 = (unsigned int)((v1094 != (unsigned char)0) ? v1104 : v1103);
    v1106 = (__int64)(v1005);
    CombatPath_SetState((__int64)(v1106), (int)((int)(v1105)));
    return;
}
}   // namespace ns_CombatPath_Start

// @f4 0x1411d92b0
namespace ns_CombatPath_Build {
class DispatchInterface_17 {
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
    virtual uint64_t Invoke() = 0;
};
uint64_t CombatPath_SetState(uint64_t, uint32_t);

void CombatPath_Build(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x14);
    if ((value1 - 5) <= 1) {
        return;
    }
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_17*>(arg1)->Invoke();
    CombatPath_SetState(arg1, (static_cast<uint8_t>(callResult1) != 0) ? 8 : 6);
    return;
}
}   // namespace ns_CombatPath_Build

// @f4 0x1411d9300
namespace ns_CombatPath_Stop {
struct CombatPathController;
struct RefCounted;
struct CombatPath;

bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(void*, void*);
void CombatPath_StopMoving(CombatPath*, float);
bool CombatEventSource_NotifyInternal_CombatPathStateChangeEvent(void*, void*);

struct CombatPathController
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void* vf8(CombatPath*);
    uint8_t pad8[0x8];
    CombatPathController* next;
};

struct RefCounted
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct CombatPath
{
    uint8_t pad0[0x10];
    int hActor;
    int eState;
    uint8_t pad18[0x18];
    CombatPathController* spPathController;
    unsigned int Flags;

    void Stop();
};

struct __declspec(align(16)) NiPointerActor
{
    Actor* ptr;
    NiPointerActor() : ptr(0) {}
};

struct CombatPathStateChangeEvent
{
    Actor* m0;
    CombatPath* m8;
    int m10;
    int m14;
};

extern float real_bf800000;

void CombatPath::Stop()
{
    if (((unsigned int)(this->eState - 1)) <= 3)
    {
        CombatPath_StopMoving(this, real_bf800000);
    }
    int eLastState = this->eState;
    if (eLastState != 5)
    {
        CombatPathController* controller = this->spPathController;
        this->eState = 5;
        while (controller != 0)
        {
            CombatPathController* next = controller->next;
            controller->vf8(this);
            controller = next;
        }
        int hpref = this->hActor;
        NiPointerActor spref;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&hpref, &spref);
        Actor* raw = spref.ptr;
        if (raw != 0)
        {
            if (raw->pCombatController != 0)
            {
                if ((((uint8_t)(this->Flags >> 4) & 1)) == 0)
                {
                    CombatPathStateChangeEvent ev;
                    ev.m0 = raw;
                    ev.m8 = this;
                    ev.m10 = eLastState;
                    ev.m14 = this->eState;
                    CombatEventSource_NotifyInternal_CombatPathStateChangeEvent(raw->pCombatController, &ev);
                }
            }
            RefCounted* sub = (RefCounted*)((uint8_t*)raw + 0x20);
            long result5 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
            if (((result5 - 1) & 0x3ff) == 0)
            {
                sub->vf1();
            }
        }
    }
}
}   // namespace ns_CombatPath_Stop

// @f4 0x1411d9400
namespace ns_CombatPath_StopImmediate {
extern float fCombatPathingStopImmediateDecelerationMult_uValue_str;
extern float fCombatPathingStopDecelerationMult_uValue_str;

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long refCount;
    void DecRef() {
        if (((_InterlockedExchangeAdd(&refCount, -1) - 1) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

class MovementControllerNPC {
public:
    void SetSprinting(bool);
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class R> class BSTSmartPointer {
public:
    T* p;
};

class CombatEventSource;
class CombatPath;

class Actor {
public:
    uint8_t pad0[0x20];
    BSHandleRefObject ref;
    uint8_t pad1[0x328 - 0x20 - sizeof(BSHandleRefObject)];
    CombatEventSource* pCombatEventSource;
    void StopMoving(float);
    const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& QMovementControllerNPC() const;
};

template <class T> class NiPointer {
public:
    T* p;
    unsigned char pad_8[8];
    NiPointer() : p(0) {}
};

template <unsigned A, unsigned B> class BSUntypedPointerHandle { public: uint32_t h; };
template <class T, class U> class BSPointerHandle { public: uint32_t h; };
class HandleManager;
template <class T, class M> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21,5>>& h, NiPointer<T>& out);
};

class CombatPathStateChangeEvent {
public:
    Actor* pActor;
    CombatPath* pPath;
    int eOldState;
    int eNewState;
};

class CombatPath;
class CombatEventSource {
    friend class CombatPath;
protected:
    template <class E> bool NotifyInternal(const E& e);
};

class CombatPathController {
public:
    virtual void v0() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual void v4() {}
    virtual void v5() {}
    virtual void v6() {}
    virtual void v7() {}
    virtual void stop(void* path);
    unsigned char pad_[8];
    CombatPathController* spNextController;
};
class CombatPathController;
class CombatPath {
public:
    uint8_t base[0x10];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21,5>> hActor;
    int eState;
    int eLastState;
    int eSpeed;
    uint32_t RetryTimer[2];
    uint32_t WaitTimer[2];
    CombatPathController* spPathController;
    uint32_t Flags;
    void StopImmediate();
};

// src: PC_PDB_2019 0x1411d9400
void CombatPath::StopImmediate()
{
    if ((unsigned)(eState - 1) <= 3) {
        float fTime = fCombatPathingStopImmediateDecelerationMult_uValue_str;
        NiPointer<Actor> pActor;
        BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > hTemp = hActor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hTemp, pActor);
        Actor* pOwner = pActor.p;
        if (pOwner) {
            if (!(fTime > 0.0f)) {
                fTime = fCombatPathingStopDecelerationMult_uValue_str;
            }
            pOwner->StopMoving(fTime);
            pOwner->QMovementControllerNPC().p->SetSprinting(false);
            pOwner->ref.DecRef();
        }
    }
    int eOld = eState;
    if (eOld != 5) {
        eState = 5;
        CombatPathController* controller = spPathController;
        while (controller)
        {
            CombatPathController* next = controller->spNextController;
            controller->stop(this);
            controller = next;
        }
        NiPointer<Actor> pActor;
        BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > hTemp = hActor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hTemp, pActor);
        Actor* pOwner = pActor.p;
        if (pOwner) {
            CombatEventSource* pSource = pOwner->pCombatEventSource;
            if (pSource && !(((unsigned char)(Flags >> 4)) & 1)) {
                CombatPathStateChangeEvent e;
                e.pActor = pOwner;
                e.pPath = this;
                e.eOldState = eOld;
                e.eNewState = eState;
                pSource->NotifyInternal<const CombatPathStateChangeEvent>(e);
            }
            pOwner->ref.DecRef();
        }
    }
}
}   // namespace ns_CombatPath_StopImmediate

// @f4 0x1411d9570
namespace ns_CombatPath_Pause {
extern float fCombatPathingStopImmediateDecelerationMult_uValue_str;
extern float fCombatPathingStopDecelerationMult_uValue_str;

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long refCount;
    void DecRef() {
        if (((_InterlockedExchangeAdd(&refCount, -1) - 1) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

class MovementControllerNPC {
public:
    void SetSprinting(bool);
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class R> class BSTSmartPointer {
public:
    T* p;
};

class CombatEventSource;
class CombatPath;

class Actor {
public:
    uint8_t pad0[0x20];
    BSHandleRefObject ref;
    uint8_t pad1[0x328 - 0x20 - sizeof(BSHandleRefObject)];
    CombatEventSource* pCombatEventSource;
    void StopMoving(float);
    const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& QMovementControllerNPC() const;
};

template <class T> class NiPointer {
public:
    T* p;
    unsigned char pad_8[8];
    NiPointer() : p(0) {}
};

template <unsigned A, unsigned B> class BSUntypedPointerHandle { public: uint32_t h; };
template <class T, class U> class BSPointerHandle { public: uint32_t h; };
class HandleManager;
template <class T, class M> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21,5>>& h, NiPointer<T>& out);
};

class CombatPathStateChangeEvent {
public:
    Actor* pActor;
    CombatPath* pPath;
    int eOldState;
    int eNewState;
};

class CombatPath;
class CombatEventSource {
    friend class CombatPath;
protected:
    template <class E> bool NotifyInternal(const E& e);
};

class CombatPathController;
class CombatPath {
public:
    uint8_t base[0x10];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21,5>> hActor;
    int eState;
    int eLastState;
    int eSpeed;
    uint32_t RetryTimer[2];
    uint32_t WaitTimer[2];
    void* spPathController;
    uint32_t Flags;
    void Pause();
};

// src: PC_PDB_2019 0x1411d9570
void CombatPath::Pause()
{
    if ((unsigned)(eState - 1) <= 3) {
        float fTime = fCombatPathingStopImmediateDecelerationMult_uValue_str;
        NiPointer<Actor> pActor;
        BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > hTemp = hActor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hTemp, pActor);
        Actor* pOwner = pActor.p;
        if (pOwner) {
            if (!(fTime > 0.0f)) {
                fTime = fCombatPathingStopDecelerationMult_uValue_str;
            }
            pOwner->StopMoving(fTime);
            pOwner->QMovementControllerNPC().p->SetSprinting(false);
            pOwner->ref.DecRef();
        }
    }
    int eOld = eState;
    if (eOld != 4) {
        eState = 4;
        NiPointer<Actor> pActor;
        BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > hTemp = hActor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hTemp, pActor);
        Actor* pOwner = pActor.p;
        if (pOwner) {
            CombatEventSource* pSource = pOwner->pCombatEventSource;
            if (pSource && !(((unsigned char)(Flags >> 4)) & 1)) {
                CombatPathStateChangeEvent e;
                e.pActor = pOwner;
                e.pPath = this;
                e.eOldState = eOld;
                e.eNewState = eState;
                pSource->NotifyInternal<const CombatPathStateChangeEvent>(e);
            }
            pOwner->ref.DecRef();
        }
    }
}
}   // namespace ns_CombatPath_Pause

// @f4 0x1411d96c0
namespace ns_CombatPath_Suspend {
class BSHandleRefObject
{
public:
	virtual void Unk00();
	virtual void DeleteThis();  // 08

	void DecRefCount()
	{
		if (((_InterlockedExchangeAdd(&refCount, -1) - 1) & 0x3FF) == 0)
			DeleteThis();
	}

	long refCount;  // 08 (low 10 bits)
};

struct StateListener;

class TESObjectREFR
{
public:
	uint64_t          unk00;      // 00
	uint64_t          unk08;      // 08
	uint64_t          unk10;      // 10
	uint64_t          unk18;      // 18
	BSHandleRefObject handleRef;  // 20
	uint8_t           unk30[0x2F8];
	StateListener*    listener;   // 328
};

void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(uint32_t* a_handle, TESObjectREFR** a_result);  // handle -> reference (adds a reference)

struct StateChangeEvent
{
	TESObjectREFR*        ref;       // 00
	struct TrackedState*  source;    // 08
	uint32_t              oldState;  // 10
	uint32_t              newState;  // 14
};

struct StateListener
{
	void CombatEventSource_NotifyInternal_CombatPathStateChangeEvent(StateChangeEvent& a_event);
};

// The looked-up reference and a second slot kept beside it.
struct RefPair
{
	TESObjectREFR* looked;  // 00
	TESObjectREFR* held;    // 08
};

// src: reasoned - moves the state to 4 (done) and tells the target reference's listener.
struct TrackedState
{
	bool IsSilent() const { return ((flags >> 4) & 1) != 0; }

	void CombatPath_Suspend();

	uint64_t unk00;   // 00
	uint64_t unk08;   // 08
	uint32_t target;  // 10 (reference handle)
	uint32_t state;   // 14
	uint64_t unk18;   // 18
	uint64_t unk20;   // 20
	uint64_t unk28;   // 28
	uint64_t unk30;   // 30
	uint32_t flags;   // 38
};

void TrackedState::CombatPath_Suspend()
{
	uint32_t oldState = state;
	if (oldState == 4)
		return;
	uint32_t handle = target;
	state = 4;
	RefPair refs;
	refs.looked = 0;
	BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&handle, &refs.looked);
	TESObjectREFR* ref = refs.looked;
	if (ref) {
		if (ref->listener && !IsSilent()) {
			StateChangeEvent event = { ref, this, oldState, state };
			ref->listener->CombatEventSource_NotifyInternal_CombatPathStateChangeEvent(event);
		}
		ref->handleRef.DecRefCount();
	}
}
}   // namespace ns_CombatPath_Suspend

// @f4 0x1411d9780
namespace ns_CombatPath_Resume {
class Actor;
class CombatObject;
class CombatEventSource;

struct CombatPathStateChangeEvent
{
    Actor* actor;
    CombatObject* combatObject;
    int oldState;
    int newState;
};

struct NiRef
{
    void** vtable;
    long count;
};

inline void ReleaseActor(Actor* p)
{
    if (p)
    {
        NiRef* ref = (NiRef*)((char*)p + 0x20);
        if ((_InterlockedDecrement(&ref->count) & 0x3ff) == 0)
            ((void (__fastcall *)(NiRef*))ref->vtable[1])(ref);
    }
}

class CombatPath
{
public:
    void Resume();

    char pad00[0x10];
    int hActor;
    int eState;
    int eLastState;
    int eSpeed;
    char pad20[0x10];
    void* spPathController;
    unsigned int Flags;
    char pad3c[4];
};

struct NiPointerActor { Actor* ptr; };

struct Locals
{
    NiPointerActor actor;
    char pad[8];
    CombatPathStateChangeEvent event;
};

extern "C" bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(void* handle, NiPointerActor* actor);
extern "C" bool CombatEventSource_NotifyInternal_CombatPathStateChangeEvent(CombatEventSource* source, const CombatPathStateChangeEvent& event);

// src: PC_PDB_2019 0x1411d9780
void CombatPath::Resume()
{
    const int oldState = eState;
    if (oldState == 2)
        return;

    int handle = hActor;
    eState = 2;
    *(int*)((char*)this + 0x20) = 0xff7fffff;

    Locals loc;
    loc.actor.ptr = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&handle, &loc.actor);
    Actor* p = loc.actor.ptr;
    if (p)
    {
        CombatEventSource* src = *(CombatEventSource**)((char*)p + 0x328);
        if (src)
        {
            unsigned char low = (unsigned char)(Flags >> 4);
            if (!(low & 1))
            {
                loc.event.actor = p;
                loc.event.combatObject = (CombatObject*)this;
                loc.event.oldState = oldState;
                loc.event.newState = eState;
                CombatEventSource_NotifyInternal_CombatPathStateChangeEvent(src, loc.event);
            }
        }
    }
    ReleaseActor(p);
}
}   // namespace ns_CombatPath_Resume

// @f4 0x1411d9840
namespace ns_CombatPath_Fail {
struct HandleObject {
  virtual void Reserved();
  virtual void Destroy();
  volatile long count;
};
struct Actor {
  char object[0x20];
  HandleObject reference;
  char pad30[0x328 - 0x30];
  void *listener;             // 0x328
};
struct OwnerRef {
  Actor *ptr;
  void *extra;
  OwnerRef() throw() : ptr(0) {}
};

inline void ReleaseActor(Actor *actor) {
  HandleObject &ref = actor->reference;
  long count = _InterlockedExchangeAdd(&ref.count, -1) - 1;
  if ((count & 0x3ff) == 0)
    ref.Destroy();
}

struct Obj;

struct Node {
  virtual void v00();
  virtual void v01();
  virtual void v02();
  virtual void v03();
  virtual void v04();
  virtual void v05();
  virtual void v06();
  virtual void v07();
  virtual void v08();
  virtual void Notify(Obj *obj);   // slot 9
  char pad08[8];
  Node *next;       // 0x10
};

struct Event {
  Actor *actor;
  Obj *obj;
  uint32_t oldState;
  uint32_t newState;
};

struct Obj {
  char pad00[0x10];
  uint32_t handle;            // 0x10
  uint32_t state;             // 0x14
  char pad18[0x30 - 0x18];
  Node *listeners;  // 0x30
  uint32_t flags;             // 0x38
  bool IsBit4() const { return (flags >> 4) & 1; }
  void CombatPath_Fail();
};

extern "C" bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const unsigned *, OwnerRef *) throw();
void CombatPath_StopMoving(Obj *obj, float value);
void CombatEventSource_NotifyInternal_CombatPathStateChangeEvent(void *listener, Event *event);
extern float real_bf800000;

void Obj::CombatPath_Fail() {
  if (state - 1 <= 3)
    CombatPath_StopMoving(this, real_bf800000);
  uint32_t oldState = state;
  if (oldState != 6) {
    state = 6;
    for (Node *node = listeners; node;) {
      Node *next = node->next;
      node->Notify(this);
      node = next;
    }
    OwnerRef found;
    Event event;
    uint32_t id = handle;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&id, &found);
    Actor *actor = found.ptr;
    if (actor) {
      void *listener = actor->listener;
      if (listener && !IsBit4()) {
        event.actor = actor;
        event.obj = this;
        event.oldState = oldState;
        event.newState = state;
        CombatEventSource_NotifyInternal_CombatPathStateChangeEvent(listener, &event);
      }
      ReleaseActor(actor);
    }
  }
}
}   // namespace ns_CombatPath_Fail

// @f4 0x1411d9940
namespace ns_CombatPath_Restart {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object3* m0;
    uint8_t pad8[0xc];
    uint32_t m14;
    uint8_t pad18[0x20];
    uint32_t m38;
};

struct Object2
{
    uint8_t pad0[0x144];
    uint32_t m144;
};

struct Object3
{
    uint8_t pad0[0x30];
    void* m30;
    void* m38;
    uint8_t pad40[0x48];
    Object2* m88;
    uint8_t pad90[0x28];
    void* mB8;
};

void CombatPath_UpdateRequest(Object*);
void CombatPath_SetState(Object*, int);

void CombatPath_Restart(Object* apArg1)
{
    CombatPath_UpdateRequest(apArg1);
    uint32_t* flags = &apArg1->m38;
    *flags &= 0xfffffffe;
    Object2* value2 = ((Object2* (*)(Object*))((void**)apArg1->m0)[0x88 / 8])(apArg1);
    value2->m144 &= 0xfffffffe;
    int value3 = apArg1->m14;
    uint32_t value4 = (uint32_t)(value3 - 5);
    if ((value4 & 0xfffffffc) != 0 || value3 == 7)
    {
        CombatPath_SetState(apArg1, value3);
    }
    else
    {
        CombatPath_SetState(apArg1, 0);
    }
    ((void (*)(Object*))((void**)apArg1->m0)[0xb8 / 8])(apArg1);
    if (apArg1->m14 == 9)
    {
        ((void (*)(Object*))((void**)apArg1->m0)[0x30 / 8])(apArg1);
    }
    else
    {
        ((void (*)(Object*))((void**)apArg1->m0)[0x38 / 8])(apArg1);
    }
}
}   // namespace ns_CombatPath_Restart

// @f4 0x1411d99c0
namespace ns_CombatPath_Repath {
extern "C" void CombatPath_UpdateRequest(void* self);
extern "C" void CombatPath_SetState(void* self, uint32_t mode);

struct Cls {
    void** vtable;
    uint8_t unk08[0xc];
    uint32_t state;
};

extern "C" void CombatPath_Repath(Cls* self)
{
    CombatPath_UpdateRequest(self);
    uint32_t mode = self->state;
    if (mode == 8) {
        mode = 0;
    }
    CombatPath_SetState(self, mode);
    if (self->state == 9) {
        void** vt = self->vtable;
        reinterpret_cast<void(*)(Cls*)>(vt[6])(self);
    } else {
        void** vt = self->vtable;
        reinterpret_cast<void(*)(Cls*)>(vt[7])(self);
    }
}
}   // namespace ns_CombatPath_Repath

// @f4 0x1411d9b70
namespace ns_CombatPath_GetPathDestination {
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSPathingNode;
class BSVirtualPathingNode;
class BSPathingSolution;
class CombatPathManager;
class CombatPathingRequest;
struct IMovementQueryPathingState;
class MovementControllerNPC;
class MovementMessage;
template <class T>
struct CombatFlagsT;

// src: PDB 1.10.155
struct BSIntrusiveRefCounted
{
    // src: reasoned (intrusive reference count)
    unsigned int DecRef()
    {
        return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
    }

    unsigned int uiRefCount;   // 0x0
};

// src: PDB 1.10.155
template <class T>
class NiPointer
{
public:
    T* m_pObject;   // 0x0
};

// src: PDB 1.10.155
template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// src: PDB 1.10.155
template <class T, template <class> class TRefCountPolicy>
class BSTSmartPointer
{
public:
    T* pPtr;   // 0x0
};

// src: PDB 1.10.155
class BSPathingStart
{
public:
    BSPathingLocation Location;   // 0x0
    float Tangent;                // 0x30
};

// src: PDB 1.10.155
class BSPathingGoal
{
public:
    NiPoint3 TargetPoint;           // 0x0
    float fTargetAngleTolerance;    // 0xc
    BSPathingLocation Location;     // 0x10
    float fZDelta;                  // 0x40
    float fGoalRadius;              // 0x44
    float fNormalizedSpeedAtGoal;   // 0x48
};

// src: PDB 1.10.155
class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    // src: reasoned (bit zero requests deallocation)
    enum DestructionFlags
    {
        FreeStorage = 1
    };

    // src: reasoned (the request vtable's scalar deleting destructor)
    virtual void* ScalarDeletingDestructor(DestructionFlags aeFlags);

    BSPathingStart Start;   // 0x10
    BSPathingGoal Goal;     // 0x48
};

// src: PDB 1.10.155
class CombatPathingRequest : public BSPathingRequest
{
};

// src: PDB 1.10.155
class BSPathingNode
{
public:
    BSPathingLocation Location;   // 0x0
    BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount> spActionAtNode;   // 0x30
    NiPoint3 Tangent;             // 0x38
};

// src: PDB 1.10.155
class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    ~BSPathingSolution();
    static void operator delete(void* apMemory)
    {
        MemoryManager::Instance().Deallocate(apMemory, false);
    }

    BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> > VirtualPathingNodes;   // 0x08
    int iFirstLoadedVirtualNodeIndex;                                                // 0x88
    int iLastLoadedVirtualNodeIndex;                                                 // 0x8c
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;               // 0x90
    float fGoalRadius;                                                               // 0xb8
    bool bIncompletePath;                                                            // 0xbc
    bool bRequestGoalUnused;                                                         // 0xbd
};

// src: PDB 1.10.155 (IMovementQueryPathingState vtable)
struct IMovementQueryPathingState : public IMovementInterface
{
    virtual bool GetCurrentRequest(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arRequest);
    virtual bool GetCurrentPath(BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& arPath);
};

// src: PDB 1.10.155 (vtable)
class MovementControllerNPC
{
public:
    virtual ~MovementControllerNPC();
    virtual bool RegisterInterface(const BSFixedString& arName, IMovementInterface* apInterface);
    virtual IMovementInterface* GetInterface(const BSFixedString& arName);
    virtual const IMovementInterface* GetInterface(const BSFixedString& arName) const;
};

// src: PDB 1.10.155 (CombatPath vtable, 30 slots) and class layout
class CombatPath : public NiRefObject
{
public:
    // src: PDB 1.10.155
    enum STATE
    {
        BUILDING = 1,    // src: PDB 1.10.155
        FOLLOWING = 2,
        QUEUED = 7,
        DONE = 8,        // src: reasoned (the finished state's enumerator is unnamed in the PDB facts)
        REQUEUING = 9
    };

    enum SPEED
    {
        WALK = 0,
        RUN = 1
    };

    virtual unsigned int GetObjectType();                                           // 2 (+0x10)
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer);                             // 3 (+0x18)
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);                             // 4 (+0x20)
    virtual void Update();                                                          // 5 (+0x28)
    virtual void Queue();                                                           // 6 (+0x30)
    virtual void Start();                                                           // 7 (+0x38)
    virtual void* GetPathDestination(unsigned int aeDestination);                    // 8 (+0x40)
    virtual bool GetPathDestination(BSPathingLocation& arDestination) const;        // 9 (+0x48)
    virtual bool GetPathDistance(float* arfDistance);                                // 10 (+0x50)
    virtual bool CheckFinalPathSegment();                                           // 11 (+0x58)
    virtual bool CalculatePathLocation(float afDistance, NiPoint3* apLocation);      // 12 (+0x60)
    virtual void SetSpeed(float afSpeed);                                           // 13 (+0x68)
    virtual void SetSpeed(SPEED aeSpeed);                                           // 14 (+0x70)
    virtual void SetAccelerationDecelerationMult(float afAccel, float afDecel);       // 15 (+0x78)
    virtual void* GetPathRequest(unsigned int aeType);                              // 16 (+0x80)
    virtual CombatPathingRequest* GetRequest() const;                               // 17 (+0x88)
    virtual BSPathingRequest* GetPathingRequest() const;                            // 18 (+0x90)
    virtual unsigned int GetPathType() const;                                       // 19 (+0x98)
    virtual unsigned int GetRequestType() const;                                    // 20 (+0xa0)
    virtual void BuildRequest(CombatFlagsT<__int64> aFlags);                        // 21 (+0xa8)
    virtual void UpdateDestination();                                               // 22 (+0xb0)
    virtual void SetupDestination();                                                // 23 (+0xb8)
    virtual void SetupRequest();                                                    // 24 (+0xc0)
    virtual bool StartRequest();                                                    // 25 (+0xc8)
    virtual bool QueueRequest();                                                    // 26 (+0xd0)
    virtual bool BuildPath();                                                       // 27 (+0xd8)
    virtual CombatPathingRequest* CreateRequest();                                  // 28 (+0xe0)
    virtual CombatPathingRequest* CloneRequest();                                   // 29 (+0xe8)

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;                   // 0x10
    STATE eState;                                                                   // 0x14
    STATE eLastState;                                                               // 0x18
    SPEED eSpeed;                                                                   // 0x1c
};

// src: PC_PDB_2019 0x1411ded10
class CombatPathManager
{
public:
    bool GetPath(const CombatPath* apPath,
                 BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arRequest,
                 BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& arPath);

    bool GetPath(const CombatPath* apPath,
                 BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& arPath)
    {
        BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
        spRequest.pPtr = nullptr;
        const bool bHasPath = GetPath(apPath, spRequest, arPath);
        if (spRequest.pPtr != nullptr && spRequest.pPtr->DecRef() == 0)
            spRequest.pPtr->ScalarDeletingDestructor(BSPathingRequest::FreeStorage);
        return bHasPath;
    }
};

extern CombatPathManager* BSTSingletonSDMBase_pinstanceS_CombatPathManager;   // CombatPathManager::pinstanceS  // src: PDB 1.10.155
extern BSFixedString IMovementQueryPathingState_TypeString;        // IMovementQueryPathingState::TypeString  // src: PDB 1.10.155

class HandleManager;

// src: PC_PDB_2019 0x140023740
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
                                NiPointer<T>& arActor);
};
BSTSmartPointer<MovementControllerNPC, ::BSTSmartPointerIntrusiveRefCount>* Actor_QMovementControllerNPC(const Actor* apActor);   // Actor::QMovementControllerNPC
BSPathingLocation* BSPathingLocation_operator_assign(BSPathingLocation* apThis, const BSPathingLocation* arOther);   // BSPathingLocation::operator=

// src: PC_PDB_2019 0x1411d9b70
bool CombatPath::GetPathDestination(BSPathingLocation& arDestination) const
{
    bool bResult = false;
    if (eState == DONE)
    {
        BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> sppath;
        sppath.pPtr = nullptr;
        const bool bHasPath = BSTSingletonSDMBase_pinstanceS_CombatPathManager->GetPath(this, sppath);
        BSPathingSolution* pPath = sppath.pPtr;
        if (bHasPath && pPath->CurrentPathingNodes.size != 0)
        {
            BSPathingLocation_operator_assign(&arDestination,
                          &static_cast<BSPathingNode*>(pPath->CurrentPathingNodes.data)[pPath->CurrentPathingNodes.size - 1].Location);
            bResult = true;
        }
        if (pPath != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(&pPath->uiRefCount)) == 0)
        {
            BSPathingSolution* pReleasedPath = sppath.pPtr;
            pReleasedPath->~BSPathingSolution();
            MemoryManager::Instance().Deallocate(pReleasedPath, false);
        }
    }
    else
    {
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor = this->hActor;
        NiPointer<Actor> spactor;
        spactor.m_pObject = nullptr;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spactor);

        BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spPathRequest;
        spPathRequest.pPtr = GetRequest();
        if (spPathRequest.pPtr != nullptr)
            _InterlockedIncrement(reinterpret_cast<long*>(&spPathRequest.pPtr->uiRefCount));

        if (spactor.m_pObject != nullptr && spPathRequest.pPtr != nullptr)
        {
            BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spcurrentRequest = { nullptr };
            BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spcurrentPath = { nullptr };
            IMovementQueryPathingState* pPathingState = static_cast<IMovementQueryPathingState*>(
                Actor_QMovementControllerNPC(spactor.m_pObject)->pPtr->GetInterface(IMovementQueryPathingState_TypeString));
            const BSPathingLocation* pDestination;
            if (pPathingState != nullptr
                && pPathingState->GetCurrentRequest(spcurrentRequest)
                && spcurrentRequest.pPtr == GetPathingRequest()
                && pPathingState->GetCurrentPath(spcurrentPath)
                && spcurrentPath.pPtr->CurrentPathingNodes.size > 0)
            {
                pDestination = &static_cast<BSPathingNode*>(spcurrentPath.pPtr->CurrentPathingNodes.data)[spcurrentPath.pPtr->CurrentPathingNodes.size - 1].Location;
            }
            else
            {
                pDestination = &spPathRequest.pPtr->Goal.Location;
            }
            BSPathingLocation_operator_assign(&arDestination, pDestination);
            bResult = true;
            BSPathingSolution* pCurrentPath = spcurrentPath.pPtr;
            if (pCurrentPath != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(&pCurrentPath->uiRefCount)) == 0)
                delete pCurrentPath;
            BSPathingRequest* pCurrentRequest = spcurrentRequest.pPtr;
            if (pCurrentRequest != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(&pCurrentRequest->uiRefCount)) == 0)
                pCurrentRequest->ScalarDeletingDestructor(BSPathingRequest::FreeStorage);
        }
        BSPathingRequest* pRequest = spPathRequest.pPtr;
        if (pRequest != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(&pRequest->uiRefCount)) == 0)
            pRequest->ScalarDeletingDestructor(BSPathingRequest::FreeStorage);
        if (spactor.m_pObject != nullptr)
            spactor.m_pObject->DecRefCount();
    }
    return bResult;
}
}   // namespace ns_CombatPath_GetPathDestination

// @f4 0x1411da540
namespace ns_CombatPath_AddAvoidNode {
extern "C" void CombatPathingRequest_AddAvoidNode(void* self, void* arg);

struct Cls {
    void* vtable;
};

struct RefObj {
    void* vtable;
    volatile long refCount;
};

extern "C" void CombatPath_AddAvoidNode(Cls* self, void* arg)
{
    void* obj = reinterpret_cast<void* (*)(Cls*)>(
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->vtable) + 0x88))(self);
    RefObj* p = static_cast<RefObj*>(obj);
    if (p != nullptr) {
        _InterlockedIncrement(&p->refCount);
        CombatPathingRequest_AddAvoidNode(p, arg);
        if (_InterlockedDecrement(&p->refCount) == 0) {
            void** vt = static_cast<void**>(p->vtable);
            reinterpret_cast<void (*)(RefObj*, int)>(vt[0])(p, 1);
        }
    }
}
}   // namespace ns_CombatPath_AddAvoidNode

// @f4 0x1411da5a0
namespace ns_CombatPath_GetPathController {
class KeyedNode
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual uint32_t unk10();

    KeyedNode* field08;
    KeyedNode* next;
};

struct KeyedOwner
{
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    KeyedNode* head;
};

KeyedNode* CombatPath_GetPathController(KeyedOwner* owner, uint32_t key)
{
    KeyedNode* node = owner->head;
    while (node != 0) {
        if (node->unk10() == key)
            break;
        node = node->next;
    }
    return node;
}
}   // namespace ns_CombatPath_GetPathController

// @f4 0x1411da5e0
namespace ns_CombatPath_AddPathController {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) == 0)
            DeleteThis();
    }

    uint32_t m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* pObject) {
        T* pOld = m_pObject;
        if (pOld != pObject) {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class CombatObject : public NiRefObject {
};

class CombatPath;

class AITimer {
public:
    float fStartTime;
    float fTargetTime;
};

class CombatPathController : public CombatObject {
public:
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void SetCombatPath(CombatPath* apCombatPath);
    virtual void OnStateChanged(CombatPath* apCombatPath);

    NiPointer<CombatPathController> spNextController;
};

// src: PC_PDB_2019 (layout from pack)
class CombatPath : public CombatObject {
public:
    enum STATE { STATE_0, STATE_1, STATE_2, STATE_3, STATE_4 };
    enum SPEED {};

    void AddPathController(CombatPathController* apPathController);

    uint32_t hActor;
    STATE eState;
    STATE eLastState;
    SPEED eSpeed;
    AITimer RetryTimer;
    AITimer WaitTimer;
    NiPointer<CombatPathController> spPathController;
    int Flags;
};

// src: PC_PDB_2019 0x1411da5e0
void CombatPath::AddPathController(CombatPathController* apPathController) {
    if (apPathController) {
        if (!spPathController) {
            spPathController = apPathController;
        } else {
            CombatPathController* pController = spPathController;
            while (pController->spNextController)
                pController = pController->spNextController;
            pController->spNextController = apPathController;
        }
        apPathController->SetCombatPath(this);
        if (eState >= STATE_1 && eState <= STATE_4)
            apPathController->OnStateChanged(this);
    }
}
}   // namespace ns_CombatPath_AddPathController

// @f4 0x1411da690
namespace ns_CombatPath_RemovePathController {
// src: RTTI NiRefObject. Reference operations inferred from controller ownership.
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long IncRefCount() { return _InterlockedIncrement(&refCount); }

    long DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0)
            DeleteThis();
        return count;
    }

private:
    long refCount;
};

// src: PC_PDB_2019 0x1411da690. Pointer operations inferred from link replacement.
template <class T>
class NiPointer
{
public:
    explicit NiPointer(T* object = nullptr) : ptr(object)
    {
        if (ptr)
            ptr->IncRefCount();
    }

    NiPointer(const NiPointer& other) : ptr(other.ptr)
    {
        if (ptr)
            ptr->IncRefCount();
    }

    ~NiPointer()
    {
        if (ptr)
            ptr->DecRefCount();
    }

    NiPointer& operator=(T* object)
    {
        T* previous = ptr;
        if (previous != object)
        {
            if (object)
                object->IncRefCount();
            ptr = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& other) { return *this = other.ptr; }

    operator T*() const { return ptr; }
    T* operator->() const { return ptr; }

private:
    T* ptr;
};

class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
class CombatPath;
class Actor;

// src: RTTI CombatObject. Virtual declarations inferred from the combat controller interface.
class CombatObject : public NiRefObject
{
public:
    virtual unsigned int GetClassType() const;
    virtual void SaveGame(BGSSaveGameBuffer*) const;
    virtual void LoadGame(BGSLoadGameBuffer*);
    virtual void FinishLoadGame();
};

// src: PC_PDB_2019 0x1411da690
class CombatPathController : public CombatObject
{
public:
    void SaveGame(BGSSaveGameBuffer*) const override;
    void LoadGame(BGSLoadGameBuffer*) override;

    virtual void Init(CombatPath*);
    virtual void Start(CombatPath*);
    virtual void Update(CombatPath*);
    virtual void Fail(CombatPath*);
    virtual void Finish(CombatPath*); // src: PC_PDB_2019 0x141012880. Slot inferred from the removal callback.

    NiPointer<CombatPathController> spNextController;
};

// src: PC_PDB_2019 0x1411da690. The following data types use the storage implied by the path layout.
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
    uint32_t value;
};

template <class T, class Handle>
class BSPointerHandle : public Handle
{
};

class AITimer
{
    float startTime;
    float duration;
};

template <class T>
class CombatFlagsT
{
    T bits;
};

// src: PC_PDB_2019 0x1411da690
class CombatPath : public CombatObject
{
public:
    void RemovePathController(CombatPathController* apPathController);

private:
    enum STATE : int;
    enum SPEED : int;

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    STATE eState;
    STATE eLastState;
    SPEED eSpeed;
    AITimer RetryTimer;
    AITimer WaitTimer;
    NiPointer<CombatPathController> spPathController;
    CombatFlagsT<int> Flags;
};

// src: PC_PDB_2019 0x1411da690
void CombatPath::RemovePathController(CombatPathController* apPathController)
{
    if (!apPathController)
        return;

    // Keep the controller alive while its incoming link is replaced.
    apPathController->IncRefCount();
    CombatPathController* previous = spPathController;
    if (previous == apPathController)
    {
        spPathController = previous->spNextController;
    }
    else
    {
        while (previous && previous->spNextController != apPathController)
            previous = previous->spNextController;

        if (previous)
            previous->spNextController = apPathController->spNextController;
    }
    apPathController->spNextController = nullptr;
    apPathController->Finish(this);
    apPathController->DecRefCount();
}
}   // namespace ns_CombatPath_RemovePathController

// @f4 0x1411da780
namespace ns_CombatPath_StartPathControllers {
struct Node {
    void* vtable;
    uint64_t unk08;
    Node* next;
};

struct List {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Node* head;
};

extern "C" void CombatPath_StartPathControllers(List* self)
{
    Node* node = self->head;
    if (node != nullptr) {
        do {
            void** vtable = *reinterpret_cast<void***>(node);
            Node* next = node->next;
            typedef void (*Func)(Node*, List*);
            reinterpret_cast<Func>(vtable[6])(node, self);
            node = next;
        } while (node != nullptr);
    }
}
}   // namespace ns_CombatPath_StartPathControllers

// @f4 0x1411da7d0
namespace ns_CombatPath_UpdatePathControllers {
struct Node {
    void** vtable;
    uint64_t unk08;
    Node* next;
};

struct Cls {
    uint8_t unk00[0x30];
    Node* head;
};

extern "C" void CombatPath_UpdatePathControllers(Cls* self)
{
    Node* node = self->head;
    if (node != nullptr) {
        do {
            void** vtable = node->vtable;
            Node* next = node->next;
            typedef void (*Fn)(Node*, Cls*);
            Fn fn = reinterpret_cast<Fn>(vtable[7]);
            fn(node, self);
            node = next;
        } while (node != nullptr);
    }
}
}   // namespace ns_CombatPath_UpdatePathControllers

// @f4 0x1411da820
namespace ns_CombatPath_CalculateSpeed {
extern "C" void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(unsigned int* handle, void** object);

// One entry of the combat speed value table.  src: reasoned name
struct SpeedValueEntry
{
    char gap00[8];
    float value;  // 0x08
};

// src: PDB 1.10.155
struct CombatPath
{
    char gap00[0x10];
    unsigned int actorHandle;  // 0x10
    float CalculateSpeed(int speed);
};

// The reference-counted base embedded in the resolved actor.  src: PDB 1.10.155
struct RefObject
{
    void* vtable;            // 0x00
    volatile long refCount;  // 0x08

    void release()
    {
        long remaining = _InterlockedDecrement(&refCount);
        if ((remaining & 0x3ff) == 0)
            ((void (**)(RefObject*))vtable)[1](this);
    }
};

// src: PDB 1.10.155
struct MovementState
{
    float IMovementState_DenormalizeSpeed(float speed);
};

// src: PDB 1.10.155
struct Actor
{
    char gap00[0x20];
    RefObject refObject;  // 0x20
    char gap30[0xf8];
    MovementState movementState;  // 0x128
};

// src: reasoned name
struct CombatHandlePtr
{
    void* object;             // 0x00
    unsigned __int64 spare;   // 0x08
};

extern "C" SpeedValueEntry* pCombatPathSpeedValues[];

// src: PDB 1.10.155
float CombatPath::CalculateSpeed(int speed)
{
    unsigned int handle = actorHandle;
    CombatHandlePtr resolved;
    resolved.object = nullptr;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&handle, &resolved.object);
    Actor* actor = (Actor*)resolved.object;
    if (actor != nullptr)
    {
        float value = pCombatPathSpeedValues[speed]->value;
        float result = actor->movementState.IMovementState_DenormalizeSpeed(value);
        actor->refObject.release();
        return result;
    }
    return 0.0f;
}
}   // namespace ns_CombatPath_CalculateSpeed

// @f4 0x1411da8c0
namespace ns_CombatPath_SetSpeed_SPEED {
struct Entry {
    uint8_t pad0[0x8];
    float scale;
};

struct Owner {
    uint8_t pad0[0x1c];
    int32_t index;
};

extern Entry* pCombatPathSpeedValues[];

void CombatPath_SetNormalizedSpeed(Owner* owner, float scale);

void CombatPath_SetSpeed_SPEED(Owner* owner, int32_t value)
{
    if (owner->index == value)
    {
        return;
    }
    owner->index = value;
    CombatPath_SetNormalizedSpeed(owner, pCombatPathSpeedValues[value]->scale);
}
}   // namespace ns_CombatPath_SetSpeed_SPEED

// @f4 0x1411da8f0
namespace ns_CombatPath_SetSpeed_float {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long refCount;
};

struct TESObjectREFR {
    uint8_t unk00[0x20];
    BSHandleRefObject handleRef;
    uint8_t unk30[0xf8];
    uint8_t animation[8];
};

void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(uint32_t* handle, TESObjectREFR** result);
float IMovementState_NormalizeSpeed(void* animation, float time);
extern const float fCombatPathingSpeedValueFastRun_uValue_str;

struct AnimationDriver {
    void CombatPath_SetSpeed_float(float time, void* a, void* b);
    void CombatPath_SetNormalizedSpeed(float progress);

    uint8_t unk00[0x10];
    uint32_t targetHandle;
};

// Feeds the target's clamped animation progress.
void AnimationDriver::CombatPath_SetSpeed_float(float time, void* a, void* b) {
    uint32_t handle = targetHandle;
    TESObjectREFR* target = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&handle, &target);
    TESObjectREFR* object = target;
    if (object) {
        float limit = fCombatPathingSpeedValueFastRun_uValue_str;
        float progress = IMovementState_NormalizeSpeed(object->animation, time);
        float clamped = limit;
        if (!(progress > limit)) {
            clamped = 0.0f;
            if (progress >= 0.0f) {
                clamped = progress;
            }
        }
        CombatPath_SetNormalizedSpeed(clamped);
        BSHandleRefObject* ref = &object->handleRef;
        if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0) {
            ref->DeleteThis();
        }
    }
}
}   // namespace ns_CombatPath_SetSpeed_float

// @f4 0x1411da9a0
namespace ns_CombatPath_ResetSpeed {
// Computes the value for the owner's field.  src: reasoned name
extern "C" float CombatPath_CalculateSpeed(void* aSelf, int aValue);

// The part of the owner's virtual table this routine reaches.  src: reasoned name
struct OwnerVtbl
{
    char pad000[0x68];
    void (*m_pfn68)(void* aSelf, float aValue);  // 0x68
};

// The owner object.  src: reasoned name
struct Owner
{
    OwnerVtbl* m_pVtbl;  // 0x00
    char pad008[0x14];
    int m_i1C;           // 0x1C
};

// Passes the computed value to the owner's virtual function.
// src: reasoned name
void CombatPath_ResetSpeed(Owner* self)
{
    float value = CombatPath_CalculateSpeed(self, self->m_i1C);
    self->m_pVtbl->m_pfn68(self, value);
}
}   // namespace ns_CombatPath_ResetSpeed

// @f4 0x1411dac00
namespace ns_CombatPath_CalculateSpeed_Actor {
// Target name from PDB 1.10.155: CombatPath::CalculateSpeed.

struct IMovementState
{
    float DenormalizeSpeed(float value) const;
};

struct CombatPath
{
    uint8_t unk_00[0x128];
    IMovementState movementState;
};

struct SpeedEntry
{
    uint8_t unk_00[8];
    float speed;
};

extern SpeedEntry* pCombatPathSpeedValues[];

float CombatPath_CalculateSpeed_Actor(CombatPath* self, int index)
{
    float value = pCombatPathSpeedValues[index]->speed;
    return self->movementState.DenormalizeSpeed(value);
}
}   // namespace ns_CombatPath_CalculateSpeed_Actor

// @f4 0x1411dac30
namespace ns_CombatPath_CalculateSpeed_DIRECTION {
// CombatPath::CalculateSpeed(Actor*, SPEED, DIRECTION): the actor's speed for a combat path speed and direction.
// Source: disassembly of 0x1411dac30; PDB function facts (names of params and local); PDB class layouts of
// Movement::MaxSpeeds and CombatPath; shared TESObjectREFR.h / MagicTarget.h / IMovementInterface.h / Setting.h.

namespace Movement {
// src: PC_PDB_2019 Movement::MaxSpeeds (bspathfinding/movementdefines.h:85, 112 bytes: float[7][4])
struct MaxSpeeds
{
    // Q14: element loop chosen because it gives the game's 28-dword zero fill (a memset or {} gives a memset call)
    MaxSpeeds()   // src: reasoned (every caller zero-fills its local the same way)
    {
        for (int i = 0; i < 7; ++i)
            for (int j = 0; j < 4; ++j)
                Speeds[i][j] = 0.0f;
    }
    float Speeds[7][4];   // 0x0
};

// src: PC_PDB_2019 Movement::SPEED_DIRECTION (named in MovementUtils::DenormalizeSpeedForDirection)
enum SPEED_DIRECTION : int;
}

namespace MovementUtils {
bool CanStrafe(const Movement::MaxSpeeds& arSpeeds);   // src: PC_PDB_2019 0x1424ea5a0
}

// src: map name ?Interpolate@CombatAIFormulas@@SAMMMMMMMM@Z (static, seven floats)
class CombatAIFormulas
{
public:
    static float Interpolate(float afValue, float afIn0, float afIn1, float afIn2, float afOut0, float afOut1, float afOut2);   // src: reasoned (seven floats from the decorated name; roles from the call)
};

// IMovementState.h layout (Q5: copy of the layout-only header), slot 10 named from Actor's override in the vftable
struct IMovementState : public IMovementInterface
{
    virtual ~IMovementState();   // slot 0
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual bool DoGetCurrentMaxSpeeds(Movement::MaxSpeeds& arSpeeds) const;   // slot 10 (+0x50): src: PC_PDB_2019 0x140dc32c0 Actor::DoGetCurrentMaxSpeeds (access not in the facts)
};

// ActorState.h layout (Q5 copy), only the base this function needs
class ActorState : public IMovementState
{
};

// Actor.h layout (Q5 copy), bases up to ActorState (at 0x128)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
};

// src: PC_PDB_2019 CombatPath (game/ai/combat/combatpath.h:77)
class CombatPath
{
public:
    enum SPEED : int;       // src: PC_PDB_2019 CombatPath::SPEED
    enum DIRECTION : int;   // src: PC_PDB_2019 CombatPath::DIRECTION (enumerator names not in the facts; 2 and 3 are the strafe directions)
    static float CalculateSpeed(Actor* apActor, SPEED aeSpeed, DIRECTION aeDirection);
    static float GetNormalizedSpeed(SPEED aeSpeed);
};

// src: PC_PDB_2019 0x1437efc40 pCombatPathSpeedValues (file static of CombatPath.cpp; placeholder name for the map)
extern "C" SettingT<GameSettingCollection>* pCombatPathSpeedValues[];
// src: PC_PDB_2019 0x1437efcc0 eMovementDirectionArray (file static of CombatPath.cpp; placeholder name for the map)
extern "C" Movement::SPEED_DIRECTION eMovementDirectionArray[];

// @f4-second-body 0x1411dad10
// src: PC_PDB_2019 0x1411dad10
float CombatPath::GetNormalizedSpeed(SPEED aeSpeed)
{
    return pCombatPathSpeedValues[aeSpeed]->uValue.f;
}

// src: PC_PDB_2019 0x1411dac30
float CombatPath::CalculateSpeed(Actor* apActor, SPEED aeSpeed, DIRECTION aeDirection)
{
    Movement::MaxSpeeds maxSpeeds;
    float fSpeed = 100.0f;   // Q14: one result local, which gives the game's argument load order
    if (apActor->DoGetCurrentMaxSpeeds(maxSpeeds)) {
        if ((aeDirection == 2 || aeDirection == 3) && !MovementUtils::CanStrafe(maxSpeeds))
            aeDirection = static_cast<DIRECTION>(0);
        const Movement::SPEED_DIRECTION eDir = eMovementDirectionArray[aeDirection];
        // Q14: the normalized speed read through the same-unit helper, as the game inlines it
        fSpeed = CombatAIFormulas::Interpolate(GetNormalizedSpeed(aeSpeed), 0.0f, 1.0f, 2.0f, 0.0f, maxSpeeds.Speeds[eDir][1], maxSpeeds.Speeds[eDir][2]);
    }
    return fSpeed;
}

}   // namespace ns_CombatPath_CalculateSpeed_DIRECTION

// @f4 0x1411dad10
namespace ns_CombatPath_GetNormalizedSpeed {
extern "C" {
    extern void* pCombatPathSpeedValues[];
}

float CombatPath_GetNormalizedSpeed(int32_t index) {
    void* ptr = pCombatPathSpeedValues[index];
    struct Target {
        uint64_t unk00;
        float val;
    };
    Target* target = (Target*)ptr;
    return target->val;
}
}   // namespace ns_CombatPath_GetNormalizedSpeed

// @f4 0x1411dad30
namespace ns_CombatPath_SetSearchRadius {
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
	virtual Result0* V17();
};

struct Result0
{
	char pad00[0x14c];
	float f14c;
};

void CombatPath_SetSearchRadius(Object* apThis, float afArg1)
{
	Result0* r0 = apThis->V17();
	Result0* v0 = r0;
	r0->f14c = afArg1;
}
}   // namespace ns_CombatPath_SetSearchRadius

// @f4 0x1411dad60
namespace ns_CombatPath_SetSearchDistance {
struct CombatSettings;
struct CombatController;

struct CombatControllerOperations
{
    void (*reserved[17])();
    CombatSettings* (*getSettings)(CombatController*);
};

struct CombatSettings
{
    float tuningValues[84];
    float responseTime;
};

struct CombatController
{
    const CombatControllerOperations* operations;

    void CombatPath_SetSearchDistance(float responseTime);
};

void CombatController::CombatPath_SetSearchDistance(float responseTime)
{
    operations->getSettings(this)->responseTime = responseTime;
}
}   // namespace ns_CombatPath_SetSearchDistance

// @f4 0x1411dae90
namespace ns_CombatPath_LoadGame {
uint64_t CombatObjectT_LoadGame_CombatObject();
uint64_t BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(uint64_t, uint64_t);
uint64_t BGSLoadGameBuffer_LoadDataEndian(uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t AITimer_LoadGame(uint64_t, uint64_t);
uint64_t CombatFlagsT_int_LoadGame(uint64_t, uint64_t);
uint64_t CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_b0 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t CombatPath_LoadGame(uint64_t arg1, uint64_t arg2)
{
    CombatObjectT_LoadGame_CombatObject();
    BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(arg2, arg1 + 0x10);
    BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0x14, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0x18, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0x1c, 4, 4);
    AITimer_LoadGame(arg1 + 0x28, arg2);
    AITimer_LoadGame(arg1 + 0x20, arg2);
    CombatFlagsT_int_LoadGame(arg1 + 0x38, arg2);
    const uint64_t callResult1351 = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(arg2);
    const uint64_t value1401 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    if (!(value1401 == callResult1351)) {
        if (!(callResult1351 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult1351)->value);
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0x30) = callResult1351;
        if (!(value1401 == 0)) {
            const uint32_t atomicValue1671 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value1401)->value));
            if (!(atomicValue1671 != 0)) {
                const uint64_t value1731 = *reinterpret_cast<const uint64_t*>(value1401);
                const uint64_t callResult1761 = reinterpret_cast<DispatchInterface_b0*>(value1401)->Invoke();
                return callResult1761;
            } else {
                return callResult1351;
            }
        } else {
            return callResult1351;
        }
    } else {
        return callResult1351;
    }
}
}   // namespace ns_CombatPath_LoadGame

// @f4 0x1411dbe20
namespace ns_CombatPath_CanRetryPath {
class Obj
{
public:
    virtual ~Obj();
    volatile long refCount;
    char pad0c[4];
    char sub[0x48];             // 0x10
    char key[8];                // 0x58
};

class Self
{
public:
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18();
    virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38();
    virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58();
    virtual void v60(); virtual void v68(); virtual void v70(); virtual void v78();
    virtual void v80(); virtual void v88();
    virtual Obj* GetObj();
    bool CombatPath_CanRetryPath();
};

extern void* BSTSingletonSDMBase_pinstanceS_StaticAvoidNodeManager;
bool BSPathingLocation_HasNavMeshData(void* sub);
bool StaticAvoidNodeManager_IsLocationInAvoidNode(void* global, void* key);

bool Self::CombatPath_CanRetryPath()
{
    Obj* obj = GetObj();
    if (obj)
        _InterlockedIncrement(&obj->refCount);
    bool result;
    if (BSPathingLocation_HasNavMeshData(obj->sub) && !StaticAvoidNodeManager_IsLocationInAvoidNode(BSTSingletonSDMBase_pinstanceS_StaticAvoidNodeManager, obj->key))
        result = true;
    else
        result = false;
    if (obj && _InterlockedDecrement(&obj->refCount) == 0)
        delete obj;
    return result;
}
}   // namespace ns_CombatPath_CanRetryPath

// @f4 0x1411dbea0
namespace ns_CombatPath_StartRetryWaitTimer {
class CombatObjectBase : public NiRefObject {};
class CombatObjectSaveLoadManager;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
template <class T, class Manager, class Save, class Load> class CombatObjectT : public CombatObjectBase {};
class CombatObject
    : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {};

extern float AITimer_fTimer;
extern const float real_ff7fffff;
extern const float fCombatPathingRetryWaitTime_uValue_str;

class AITimer {
public:
    bool IsRunning() const { return startTime > real_ff7fffff; }
    bool IsExpired() const { return AITimer_fTimer - startTime >= duration; }
    void Start() { startTime = AITimer_fTimer; }
    void Start(float interval) {
        Start();
        duration = interval;
    }

    float startTime;
    float duration;
};

class CombatPath : public CombatObject {
    uint32_t actorHandle;
    int state;
    int lastState;
    int speed;
    AITimer retryTimer;
    AITimer retryWaitTimer;

protected:
    bool StartRetryWaitTimer();
};

// src: PC_PDB_2019 0x1411dbea0
bool CombatPath::StartRetryWaitTimer() {
    if (retryTimer.duration <= real_ff7fffff || (retryTimer.IsRunning() && retryTimer.IsExpired()))
        return false;
    if (!retryTimer.IsRunning())
        retryTimer.Start();
    retryWaitTimer.Start(fCombatPathingRetryWaitTime_uValue_str);
    return true;
}
}   // namespace ns_CombatPath_StartRetryWaitTimer

// @f4 0x1411dc0d0
namespace ns_CombatPath_RestartInterruptedPath {
union NiPoint3
{
	struct
	{
		float x;
		float y;
		float z;
	};
};

struct BSPathingLocation
{
	NiPoint3 location;
	const void* navMesh;
	const void* navMeshes;
	void* cell;
	unsigned short triangle;
	unsigned char flags;
	unsigned char clientData;
};

static_assert(sizeof(BSPathingLocation) == 0x30, "BSPathingLocation layout");

extern "C" BSPathingLocation* BSPathingLocation_operator_assign(BSPathingLocation*, const BSPathingLocation*);

struct BSPathingStart
{
	BSPathingLocation location;
	float tangent;

	void CopyLocationFrom(const BSPathingLocation* source)
	{
		const unsigned char clientData = location.clientData;
		BSPathingLocation_operator_assign(&location, source);
		location.clientData = clientData;
	}
};

struct BSIntrusiveRefCounted
{
	volatile long uiRefCount;
};

struct BSPathingRequest : BSIntrusiveRefCounted
{
	virtual void DeleteThis(int flags);
	BSPathingStart start;
};

class CombatPathingRequest : public BSPathingRequest
{
};

struct CombatPathController;

template <class T>
struct NiPointer
{
	T* m_pObject;
};

struct CombatEventSource;

struct BSHandleRefObject
{
	virtual ~BSHandleRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;

	void DecRef()
	{
		const long refCount = _InterlockedDecrement(&m_uiRefCount);
		if ((refCount & 0x3ff) == 0)
			DeleteThis();
	}
};

struct ActorBase
{
	virtual ~ActorBase();
	unsigned char objectData[0x18];
};

struct Actor : ActorBase, BSHandleRefObject
{
	unsigned char actorData[0x328 - 0x30];
	CombatEventSource* pCombatController;
};

class CombatPath;
class CombatPathingRequest;

struct CombatPathStateChangeEvent
{
	Actor* pAttacker;
	CombatPath* pPath;
	unsigned int uiOldState;
	unsigned int uiNewState;
};

struct PathRestartLocals
{
	NiPointer<Actor> actor;
	unsigned char eventPadding[8];
	CombatPathStateChangeEvent event;
	BSPathingLocation location;
};

struct CombatObject
{
	virtual ~CombatObject();
	virtual void DeleteThis();
	virtual unsigned int GetObjectType();
	virtual void SaveGame(void*);
	virtual void LoadGame(void*);
	unsigned char objectData[8];
};

struct BSPathingRequest;

// src: PDB 1.10.155
template <class T>
struct CombatFlagsT
{
	int flags;
};

class CombatPath : public CombatObject
{
public:
	struct Handle
	{
		unsigned int bits;
	};

	enum STATE
	{
		kStateInterrupted = 6
	};

	enum SPEED
	{
		kSpeedNormal = 0
	};

	struct AITimer
	{
		unsigned int time;
		unsigned int flags;
	};

	Handle hActor;
	STATE eState;
	STATE eLastState;
	SPEED eSpeed;
	AITimer retryTimer;
	AITimer waitTimer;
	NiPointer<CombatPathController> spPathController;
	CombatFlagsT<int> pathFlags;

protected:
	void RestartInterruptedPath();  // src: PC_PDB_2019 0x1411dc0d0
	void UpdateRequest();           // src: PDB 1.10.155

private:
	virtual void Update();
	virtual void Queue();
	virtual void Start();
	virtual void* GetPathDestination(unsigned int);
	virtual bool GetPathDestination2(BSPathingLocation*);
	virtual bool GetPathDistance(float*);
	virtual bool CheckFinalPathSegment();
	virtual bool CalculatePathLocation(float, NiPoint3*);
	virtual void SetSpeed(float);
	virtual void SetSpeed2(SPEED);
	virtual void SetAccelerationDecelerationMult(float, float);
	virtual void* GetPathRequest(unsigned int);
	virtual CombatPathingRequest* GetRequest();
	virtual BSPathingRequest* GetPathingRequest();
	virtual unsigned int GetPathType();
	virtual unsigned int GetRequestType();
	virtual void BuildRequest(CombatFlagsT<int>);
	virtual void UpdateDestination();
	virtual void SetupDestination();
	virtual void SetupRequest();
	virtual bool StartRequest();
	virtual bool QueueRequest();
	virtual bool BuildPath();
	virtual CombatPathingRequest* CreateRequest();
	virtual CombatPathingRequest* CloneRequest();
};

struct CombatPathController : CombatObject
{
	NiPointer<CombatPathController> spNextController;

	virtual void Init(CombatPath*);
	virtual void Start(CombatPath*);
	virtual void Update(CombatPath*);
	virtual void Finish(CombatPath*);
	virtual void Fail(CombatPath*);
	virtual void Shutdown(CombatPath*);
};

struct CombatEventSource
{
	void* eventVtable;
	bool NotifyInternal(const CombatPathStateChangeEvent&);
};

extern "C" bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(CombatPath::Handle*, NiPointer<Actor>*);
extern "C" bool CombatEventSource_NotifyInternal_CombatPathStateChangeEvent(CombatEventSource*, const CombatPathStateChangeEvent&);
extern "C" BSPathingLocation* BSPathingLocation_ctor_NiPoint3(BSPathingLocation*, const NiPoint3&, const NiPoint3&);
extern "C" void BSPathingLocation_dtor(BSPathingLocation*);

static_assert(sizeof(CombatPath) == 0x40, "CombatPath layout");

// src: PC_PDB_2019 0x1411dc0d0
void CombatPath::RestartInterruptedPath()
{
	PathRestartLocals locals;
	CombatPath::Handle actorHandle;
	BSPathingRequest* pathingRequest = GetPathingRequest();
	if (pathingRequest != nullptr
		&& (_InterlockedIncrement(&pathingRequest->uiRefCount), (pathingRequest->start.location.flags & 2) > 0))
	{
		UpdateRequest();
		CombatPathingRequest* request = GetRequest();
		const BSPathingLocation* sourceLocation = BSPathingLocation_ctor_NiPoint3(
			&locals.location, pathingRequest->start.location.location, request->start.location.location);
		request = GetRequest();
		request->start.CopyLocationFrom(sourceLocation);
		BSPathingLocation_dtor(&locals.location);
		Start();
	}
	else
	{
		const STATE oldState = eState;
		if (oldState != kStateInterrupted)
		{
			eState = kStateInterrupted;
			if (spPathController.m_pObject != nullptr)
			{
				CombatPathController* controller = spPathController.m_pObject;
				do
				{
					CombatPathController* nextController = controller->spNextController.m_pObject;
					controller->Fail(this);
					controller = nextController;
				} while (controller != nullptr);
			}

			actorHandle = hActor;
			locals.actor.m_pObject = nullptr;
			BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&actorHandle, &locals.actor);
			Actor* actor = locals.actor.m_pObject;
			if (actor)
			{
				CombatEventSource* combatController = actor->pCombatController;
				const unsigned int flags = pathFlags.flags;
				if (combatController && ((unsigned char)(flags >> 4) & 1) == 0)
				{
					CombatPathStateChangeEvent* stateEvent = &locals.event;
					stateEvent->pAttacker = actor;
					stateEvent->pPath = this;
					stateEvent->uiOldState = oldState;
					stateEvent->uiNewState = eState;
					CombatEventSource_NotifyInternal_CombatPathStateChangeEvent(combatController, *stateEvent);
				}

				actor->DecRef();
			}
		}
	}

	if (pathingRequest && _InterlockedDecrement(&pathingRequest->uiRefCount) == 0)
		pathingRequest->DeleteThis(1);
}
}   // namespace ns_CombatPath_RestartInterruptedPath

// @f4 0x1411dc280
namespace ns_CombatPath_StartPath {
class CombatPath;
class MovementControllerNPC;
class CombatPath {
protected:
    void StartPath();
};
class MovementControllerNPC {
public:
    void SetSprinting(bool);
};

bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(uint8_t *, uint8_t *);
uint8_t * Actor_QMovementControllerNPC(uint8_t *);

inline bool bit_5(uint32_t f) { return (f >> 5) & 1; }

// Drops one reference of a reference-counted object and deletes it when none are left.
static __forceinline void DecRefCount(uint8_t *obj)
{
    if ((_InterlockedExchangeAdd((long *)(obj + 8), -1) - 1U & 0x3ff) == 0) {
        (*(void (**)(uint8_t *))(*(int64_t *)obj + 8))(obj);
    }
}

// src: PC_PDB_2019 0x1411dc280
void CombatPath::StartPath()
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *v2;
    int64_t *v4;
    int64_t *v5;
    uint8_t *v6;
    uint32_t home_8;
    uint8_t *s18 [2];

    home_8 = *(uint32_t *)(self + 0x10);
    s18[0] = (uint8_t *)0x0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange((uint8_t *)&home_8, (uint8_t *)s18);
    v2 = s18[0];
    if (s18[0] != (uint8_t *)0x0) {
        if (!bit_5(*(uint32_t *)(self + 0x38))) {
            v6 = Actor_QMovementControllerNPC(s18[0]);
            ((MovementControllerNPC *)(*(uint8_t **)v6))->SetSprinting(*(int *)(self + 0x1c) == 7);
            v5 = *(int64_t **)(self + 0x30);
            while (v5 != (int64_t *)0x0) {
                v4 = (int64_t *)v5[2];
                (*(void (**)(int64_t *, uint8_t *))(*v5 + 0x30))(v5,self);
                v5 = v4;
            }
            *(uint32_t *)(self + 0x38) = *(uint32_t *)(self + 0x38) | 0x20;
        }
        DecRefCount(v2 + 0x20);
    }
    return;
}
}   // namespace ns_CombatPath_StartPath

// @f4 0x1411dc490
namespace ns_CombatPath_StopMoving {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x10];
    int m10;
};

struct Object2
{
    void* m0;
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8;
};

extern float fCombatPathingStopDecelerationMult_uValue_str;
extern "C" void* BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(void*, void*);
extern "C" Object2* Actor_QMovementControllerNPC(void*);
extern "C" void Actor_StopMoving(void*, float);
extern "C" void MovementControllerNPC_SetSprinting(void*, bool);

struct __declspec(align(16)) NiPointerActor
{
    Object3* ptr;
    NiPointerActor() : ptr(0) {}
};

void CombatPath_StopMoving(Object* apArg1, float apArg2)
{
    int hpref = apArg1->m10;
    NiPointerActor spactor;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&hpref, &spactor);
    void* value12 = spactor.ptr;
    if (spactor.ptr != 0)
    {
        Object3* value4 = spactor.ptr;
        float value3 = apArg2;
        if (!(0.0f < value3))
        {
            value3 = fCombatPathingStopDecelerationMult_uValue_str;
        }
        Actor_StopMoving(value4, value3);
        Object2* result3 = Actor_QMovementControllerNPC(value4);
        auto t1 = result3->m0;
        MovementControllerNPC_SetSprinting(t1, false);
        Object4* sub = (Object4*)((uint8_t*)value4 + 0x20);
        long result5 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result5 - 1) & 0x3ffu) == 0)
        {
            sub->vf1();
        }
        value12 = value4;
    }
}
}   // namespace ns_CombatPath_StopMoving

// @f4 0x1411dc520
namespace ns_CombatPath_SetState {
// src: PC_PDB_2019 0x1411dc520

class CombatPath;
struct Actor;

extern "C" bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(void* pHandle, void** ppOut);
extern "C" void CombatEventSource_NotifyInternal_CombatPathStateChangeEvent(void* pSource, const void* pEvent);

// Engine object base with an intrusive reference count (0x18 bytes).
struct RefObj {
    virtual void Unknown0();
    virtual void DeleteThis();
    volatile long m_uiRefCount;   // +0x08
};

// Receives combat events for an actor.
struct CombatEventSource;

struct Actor {
    void* m_pUnk00;               // +0x00
    void* m_pUnk08;               // +0x08
    void* m_pUnk10;               // +0x10
    void* m_pUnk18;               // +0x18
    RefObj m_refObject;           // +0x20
};

// The controller that owns the path while it is running. The two virtual slots this
// function reaches are the ones that register and unregister a path.
class CombatPathController {
public:
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void Unused07();
    virtual void RemovePath(CombatPath* pPath);   // +0x40
    virtual void AddPath(CombatPath* pPath);      // +0x48
    void* m_pUnk08;                               // +0x08
    CombatPathController* m_pNext;                // +0x10
};

struct AITimer {
    float fTime;
    unsigned int uFlags;
};

struct CombatFlagBits {
    unsigned int b0 : 1;
    unsigned int b1 : 1;
    unsigned int b2 : 1;
    unsigned int b3 : 1;
    unsigned int bNotifyStateChange : 1;   // bit 4
    unsigned int uRest : 27;
};

union CombatFlagsT {
    unsigned int uValue;
    CombatFlagBits bits;
};

// The engine smart pointer the handle manager hands out: the tracked object plus the
// manager's companion word.
class NiPointerActor {
public:
    Actor* m_pPointer;    // +0x00
    void* m_pUnk08;       // +0x08
};

struct CombatPathStateChangeEvent {
    Actor* pActor;
    CombatPath* pPath;
    int eLastState;
    int eState;
};

class CombatObject {
public:
    void* m_pUnk00;               // +0x00
    void* m_pUnk08;               // +0x08
};

class CombatPath : public CombatObject {
public:
    enum STATE {
        STATE_NONE = 0,
        STATE_INITIALIZING = 1,
        STATE_WAITING = 2,
        STATE_PATHING = 3,
        STATE_COMPLETE = 4,
        STATE_STOPPED = 5,
        STATE_ACTIVE = 6
    };

    void SetState(STATE aeState);

    unsigned int hActor;                     // +0x10
    STATE eState;                            // +0x14
    STATE eLastState;                        // +0x18
    int eSpeed;                              // +0x1c
    AITimer RetryTimer;                      // +0x20
    AITimer WaitTimer;                       // +0x28
    CombatPathController* spPathController;  // +0x30
    CombatFlagsT Flags;                      // +0x38
};

void CombatPath::SetState(STATE aeState)
{
    const STATE eOldState = eState;
    if (eOldState == aeState)
        return;

    eState = aeState;

    switch (aeState) {
    case STATE_WAITING:
        RetryTimer.fTime = -3.402823466e+38F;
        break;
    case STATE_STOPPED:
        {
            CombatPathController* pController = spPathController;
            while (pController) {
                CombatPathController* pNext = pController->m_pNext;
                pController->RemovePath(this);
                pController = pNext;
            }
        }
        break;
    case STATE_ACTIVE:
        {
            CombatPathController* pController = spPathController;
            while (pController) {
                CombatPathController* pNext = pController->m_pNext;
                pController->AddPath(this);
                pController = pNext;
            }
        }
        break;
    }

    unsigned int hActorCopy = hActor;
    NiPointerActor spactor;
    spactor.m_pPointer = NULL;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&hActorCopy, (void**)&spactor.m_pPointer);

    Actor* pActor = spactor.m_pPointer;
    if (pActor) {
        CombatEventSource* pSource = *(CombatEventSource**)((char*)pActor + 0x328);
        const bool bSuppressEvent = ((Flags.uValue >> 4) & 1) != 0;
        if (pSource && !bSuppressEvent) {
            CombatPathStateChangeEvent event;
            event.pActor = pActor;
            event.pPath = this;
            event.eLastState = eOldState;
            event.eState = eState;
            CombatEventSource_NotifyInternal_CombatPathStateChangeEvent(pSource, &event);
        }

        RefObj* pRef = &pActor->m_refObject;
        if ((_InterlockedDecrement(&pRef->m_uiRefCount) & 0x3FF) == 0)
            pRef->DeleteThis();
    }
}
}   // namespace ns_CombatPath_SetState

// @f4 0x1411dc630
namespace ns_CombatPath_SetLastState {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
};
void CombatPath_SetLastState(UnknownRecord* record, int value)
{
    record->unk18 = value;
}
}   // namespace ns_CombatPath_SetLastState

// @f4 0x1411dc640
namespace ns_CombatPathRequestWeightedMultiGoal_ctor {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A combat path request with several weighted goals.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class CombatPathRequestWeightedMultiGoal {
public:
    CombatPathRequestWeightedMultiGoal();

    void* actor;
    BSTArray goals;
};

// src: modding community (Buffout 4 PDB)
CombatPathRequestWeightedMultiGoal::CombatPathRequestWeightedMultiGoal() : actor(0)
{
}
}   // namespace ns_CombatPathRequestWeightedMultiGoal_ctor

// @f4 0x1411dc680
namespace ns_CombatPathRequestWeightedMultiGoal_ctor_BSScrapArray {
extern "C" {
    void BSTArray_float_BSTArrayHeapAllocator_ctor_BSScrapArrayAllocator(void* param1);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_1;
};

TargetObject* CombatPathRequestWeightedMultiGoal_ctor_BSScrapArray(TargetObject* self) {
    self->unk_field_0 = 0;
    BSTArray_float_BSTArrayHeapAllocator_ctor_BSScrapArrayAllocator(&self->unk_field_1);
    return self;
}
}   // namespace ns_CombatPathRequestWeightedMultiGoal_ctor_BSScrapArray

// @f4 0x1411dc6b0
namespace ns_CombatPathRequestWeightedMultiGoal_SetupRequest {
class CombatPath;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned int index) { return static_cast<T*>(Allocator::data)[index]; }
    const T& operator[](unsigned int index) const { return static_cast<const T*>(Allocator::data)[index]; }
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }

private:
    T* pPtr;
};

class BSNavmeshInfo;
class BSPathingCell;

class BSPathingLocation {
    NiPoint3 location;
    const BSNavmeshInfo* navMesh;
    const BSTArray<const BSNavmeshInfo*>* navMeshes;
    BSTSmartPointer<BSPathingCell> cell;
    uint16_t triangle;
    uint8_t flags;
    uint8_t clientData;
};

class CombatPathingLocationWeightedGoal {
    BSPathingLocation location;
    float goalRadius;

public:
    __declspec(align(8)) float weight;
};

static_assert(sizeof(CombatPathingLocationWeightedGoal) == 0x40, "Weighted goal size");

class CombatPathingRequestMultiGoal {
public:
    void SetGoalWeight(unsigned int index, float weight)
    {
        typedef BSTArray<CombatPathingLocationWeightedGoal> GoalArray;
        GoalArray& goals = *reinterpret_cast<GoalArray*>(reinterpret_cast<char*>(this) + 0x168);
        goals[index].weight = weight;
    }
};

template <class Request>
class CombatPathRequest {
protected:
    BSTSmartPointer<Request> spRequest;
};

class CombatPathRequestWeightedMultiGoal : public CombatPathRequest<CombatPathingRequestMultiGoal> {
public:
    void SetupRequest(CombatPath* path);

private:
    BSTArray<float> goalWeights;
};

// src: PC_PDB_2019 0x1411dc6b0
void CombatPathRequestWeightedMultiGoal::SetupRequest(CombatPath*)
{
    CombatPathingRequestMultiGoal* request = spRequest.operator->();
    for (unsigned int index = 0; index < goalWeights.size; ++index)
        request->SetGoalWeight(index, goalWeights[index]);
}
}   // namespace ns_CombatPathRequestWeightedMultiGoal_SetupRequest

// @f4 0x1411dc7e0
namespace ns_CombatPathRequestWeightedMultiGoal_LoadGame {
struct RecordReader;
struct IDArray
{
    uint32_t* entries;
};
struct SavedIDs
{
    void* vtable;
    IDArray ids;
};

void CombatPathRequest_CombatPathingRequestMultiGoal_LoadGame(SavedIDs* saved);
uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(RecordReader* reader);
void BSTArray_float_BSTArrayHeapAllocator_SetSize(IDArray* ids, uint32_t count);
void BGSLoadGameBuffer_LoadDataEndian(RecordReader* reader, uint32_t* entry, uint32_t size, uint32_t chunkSize);

void CombatPathRequestWeightedMultiGoal_LoadGame(SavedIDs* saved, RecordReader* reader)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_LoadGame(saved);
    const uint32_t count = BGSLoadGameBuffer_LoadVariableSizedValue(reader);
    BSTArray_float_BSTArrayHeapAllocator_SetSize(&saved->ids, count);
    for (uint32_t index = 0; index < count; ++index)
    {
        BGSLoadGameBuffer_LoadDataEndian(reader, &saved->ids.entries[index], sizeof(uint32_t), sizeof(uint32_t));
    }
}
}   // namespace ns_CombatPathRequestWeightedMultiGoal_LoadGame

// @f4 0x1411dc9d0
namespace ns_CombatPathRequestStraightPath_Build {
struct BSPathingSolution
{
    volatile long refCount;
};

struct BSPathingRequest
{
    virtual void vf0(int);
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
    virtual void vf11(BSPathingSolution**);
    virtual void vf12();
    virtual void vf13(int);
    long refCount;
    uint32_t unk_c;
    uint8_t loc1[0x48];
    uint8_t loc2[0x48];
};

struct BSActorPathingMessageQueue
{
    long refCount;
};

struct QueuedPathData
{
    BSActorPathingMessageQueue* m0;
    BSPathingRequest* m8;
    BSPathingSolution* m10;
};

struct CombatPath;

struct CombatPathRequestStraightPath
{
    BSPathingRequest* request;

    bool Build(CombatPath* apPath);
};

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;

extern "C" void* BSActorPathingMessageQueue_scalar_deleting_dtor(void*, int);
extern "C" void* CombatPathManager_SetPathData(void*, void*, void*);
BSPathingSolution* CombatPathUtilities_BuildStraightPath_BSPathingLocation(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
extern "C" void BSPathingSolution_dtor(void*);

static inline void FreePathingSolution(BSPathingSolution* p)
{
    if (p)
    {
        if (_InterlockedDecrement((long*)&p->refCount) == 0)
        {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, p, 0);
        }
    }
}

bool CombatPathRequestStraightPath::Build(CombatPath* apPath)
{
    BSPathingRequest* r0 = this->request;
    BSPathingSolution* sppath = CombatPathUtilities_BuildStraightPath_BSPathingLocation(r0->loc1, r0->loc2);
    if (sppath)
    {
        _InterlockedIncrement((long*)&sppath->refCount);
    }
    this->request->vf11(&sppath);
    this->request->vf13(0);
    BSPathingRequest* req = this->request;
    if (req)
    {
        _InterlockedIncrement(&req->refCount);
    }
    void* mgr = BSTSingletonSDMBase_pinstanceS_CombatPathManager;
    QueuedPathData queued;
    queued.m0 = 0;
    queued.m8 = 0;
    queued.m10 = 0;
    if (req)
    {
        _InterlockedIncrement(&req->refCount);
        queued.m8 = req;
    }
    BSPathingSolution* sol = sppath;
    if (sol)
    {
        _InterlockedIncrement((long*)&sol->refCount);
        queued.m10 = sol;
    }
    CombatPathManager_SetPathData(mgr, apPath, &queued);
    if (queued.m10)
    {
        if (_InterlockedDecrement((long*)&queued.m10->refCount) == 0)
        {
            BSPathingSolution_dtor(queued.m10);
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, queued.m10, 0);
        }
    }
    if (queued.m8)
    {
        if (_InterlockedDecrement(&queued.m8->refCount) == 0)
        {
            queued.m8->vf0(1);
        }
    }
    if (queued.m0)
    {
        if (_InterlockedDecrement(&queued.m0->refCount) == 0)
        {
            BSActorPathingMessageQueue_scalar_deleting_dtor(queued.m0, 1);
        }
    }
    if (req)
    {
        if (_InterlockedDecrement(&req->refCount) == 0)
        {
            req->vf0(1);
        }
    }
    FreePathingSolution(sppath);
    return true;
}
}   // namespace ns_CombatPathRequestStraightPath_Build

// @f4 0x1411dcb80
namespace ns_CombatPathRequestFlight_ctor {
struct Pointer {
    void* ptr;
};

Pointer* CombatPathRequestFlight_ctor(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_CombatPathRequestFlight_ctor

// @f4 0x1411dcba0
namespace ns_CombatPathRequestFlight_SetupRequest {
struct RefCounted
{
    virtual void unknown000(int value);
    long refCount;
    uint8_t unknown00c[0x134];
    uint32_t unknown140;
};

struct Inner
{
    uint8_t unknown000[0x168];
    RefCounted* unknown168;
};

struct Outer
{
    Inner* unknown000;
};

struct Source
{
    uint8_t unknown000[0x10];
    uint32_t unknown010;
};

void CombatPathRequestFlight_SetupRequest(Outer* object, const Source* source)
{
    RefCounted* target = object->unknown000->unknown168;
    if (target != 0)
        _InterlockedIncrement(&target->refCount);
    uint32_t value = source->unknown010;
    target->unknown140 = value;
    if (_InterlockedDecrement(&target->refCount) == 0)
        target->unknown000(1);
}
}   // namespace ns_CombatPathRequestFlight_SetupRequest

// @f4 0x1411dcbe0
namespace ns_CombatPathRequestOrbit_ctor {
struct Pointer {
    void* ptr;
};

Pointer* CombatPathRequestOrbit_ctor(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_CombatPathRequestOrbit_ctor

// @f4 0x1411dcc00
namespace ns_CombatPathRequestOrbit_ctor_float {
extern "C" void* CombatPathRequestOrbit_ctor_float(void* dest, float val)
{
    struct Target {
        uint64_t unk00;
        float val;
    };

    Target* target = reinterpret_cast<Target*>(dest);
    target->val = val;
    target->unk00 = 0;

    return dest;
}
}   // namespace ns_CombatPathRequestOrbit_ctor_float

// @f4 0x1411dcc20
namespace ns_CombatPathRequestOrbit_SetupRequest {
extern "C" void CombatPathRequestOrbit_SetupRequest(void* self, void* param_rdx)
{
    uint8_t* obj = reinterpret_cast<uint8_t*>(self);
    void** vtable = *reinterpret_cast<void***>(obj);
    uint8_t* ref = *reinterpret_cast<uint8_t**>(reinterpret_cast<uint8_t*>(vtable) + 0x168);
    if (ref != nullptr) {
        _InterlockedIncrement(reinterpret_cast<long*>(ref + 8));
    }
    *reinterpret_cast<uint32_t*>(ref + 0x160) = *reinterpret_cast<uint32_t*>(obj + 8);
    *reinterpret_cast<uint32_t*>(ref + 0x140) = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(param_rdx) + 0x10);
    if (_InterlockedDecrement(reinterpret_cast<long*>(ref + 8)) == 0) {
        void** vt = *reinterpret_cast<void***>(ref);
        typedef void (*ReleaseFunc)(void*, int);
        ReleaseFunc func = reinterpret_cast<ReleaseFunc>(vt[0]);
        func(ref, 1);
    }
}
}   // namespace ns_CombatPathRequestOrbit_SetupRequest

// @f4 0x1411dcd20
namespace ns_CombatPathRequestOrbit_LoadGame {
struct Object;

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
};

void CombatPathRequest_CombatPathingRequestAdapter_LoadGame();
void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);

void CombatPathRequestOrbit_LoadGame(Object* apThis, unsigned __int64 auiArg1)
{
	CombatPathRequest_CombatPathingRequestAdapter_LoadGame();
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k8, 4, 4);
}
}   // namespace ns_CombatPathRequestOrbit_LoadGame

// @f4 0x1411dcd60
namespace ns_CombatPathRequestLanding_ctor {
void** CombatPathRequestLanding_ctor(void** apThis)
{
	apThis[0] = 0;
	*reinterpret_cast<int*>(apThis + 1) = 0;
	return apThis;
}
}   // namespace ns_CombatPathRequestLanding_ctor

// @f4 0x1411dcd80
namespace ns_CombatPathRequestLanding_ctor_TESObjectREFR {
extern "C" void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(void* self);
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;

struct Cls {
    void* unk00;
    uint32_t unk08;
    float f0c;
    uint32_t unk10;
    float f14;
};

extern "C" Cls* CombatPathRequestLanding_ctor_TESObjectREFR(Cls* self, void* a2, float a3, uint32_t a4, float a5)
{
    self->unk00 = nullptr;
    (&self->unk08)[0] = 0;
    self->f0c = a3;
    self->f14 = a5;
    self->unk10 = a4;
    if (a2 != nullptr && (*reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(a2) + 0x28) & 0x3FF) == 0) {
        (&self->unk08)[0] = BSUntypedPointerHandle_21_5_hNull;
        return self;
    }
    BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&a5);
    (&self->unk08)[0] = *reinterpret_cast<uint32_t*>(&a5);
    return self;
}
}   // namespace ns_CombatPathRequestLanding_ctor_TESObjectREFR

// @f4 0x1411dd000
namespace ns_CombatPathRequestLanding_LoadGame {
struct Object;

struct Member8_Object
{
	char data[0x4];
};

struct Memberc_Object
{
	char data[0x4];
};

struct Member10_Object
{
	char data[0x4];
};

struct Member14_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	Memberc_Object kc;
	Member10_Object k10;
	Member14_Object k14;
};

void CombatPathRequest_CombatPathingRequestAdapter_LoadGame();
void BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(unsigned __int64, void*);
void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);

void CombatPathRequestLanding_LoadGame(Object* apThis, unsigned __int64 auiArg1)
{
	CombatPathRequest_CombatPathingRequestAdapter_LoadGame();
	BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(auiArg1, &apThis->k8);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->kc, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k10, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k14, 4, 4);
}
}   // namespace ns_CombatPathRequestLanding_LoadGame

// @f4 0x1411dd070
namespace ns_CombatPathRequestHover_ctor {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A combat path request for an actor that hovers.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class CombatPathRequestHover {
public:
    CombatPathRequestHover();

    void* actor;
    BSTArray goals;
};

// src: modding community (Buffout 4 PDB)
CombatPathRequestHover::CombatPathRequestHover() : actor(0)
{
}
}   // namespace ns_CombatPathRequestHover_ctor

// @f4 0x1411dd0b0
namespace ns_CombatPathRequestHover_ctor_BSScrapArray {
extern "C" {
    void BSTArray_BSPathingGoal_BSTArrayHeapAllocator_ctor_BSScrapArrayAllocator(void* param1);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_1;
};

TargetObject* CombatPathRequestHover_ctor_BSScrapArray(TargetObject* self) {
    self->unk_field_0 = 0;
    BSTArray_BSPathingGoal_BSTArrayHeapAllocator_ctor_BSScrapArrayAllocator(&self->unk_field_1);
    return self;
}
}   // namespace ns_CombatPathRequestHover_ctor_BSScrapArray

// @f4 0x1411dd0e0
namespace ns_CombatPathRequestHover_SetupRequest {
struct RefObject {
    virtual void unk00(int flags) = 0;
    long refCount;
    uint8_t unk0c[0x134];
    uint32_t value;
    uint8_t unk144[0x2c];
    uint8_t unk170;
};

struct Inner {
    uint8_t unk00[0x168];
    RefObject* object;
};

struct Item {
    uint8_t unk00[0x50];
};

struct Self {
    Inner* inner;
    Item* items;
    uint8_t unk10[8];
    uint32_t count;
};

struct Source {
    uint8_t unk00[0x10];
    uint32_t value;
};

void BSTArray_BSPathingGoal_BSTArrayHeapAllocator_Add(void* target, void* item);

void CombatPathRequestHover_SetupRequest(Self* self, Source* source)
{
    RefObject* obj = self->inner->object;
    if (obj)
        _InterlockedIncrement(&obj->refCount);

    obj->value = source->value;

    for (uint32_t i = 0; i < self->count; i++)
        BSTArray_BSPathingGoal_BSTArrayHeapAllocator_Add(&obj->unk170, &self->items[i]);

    if (_InterlockedDecrement(&obj->refCount) == 0)
        obj->unk00(1);
}
}   // namespace ns_CombatPathRequestHover_SetupRequest

// @f4 0x1411dd180
namespace ns_CombatPathRequestHover_SaveGame {
struct PathBuffer;
struct PathingStream;
struct PathRoot;
struct PathRootRef;

struct PathRootDispatch
{
    void (*destroy)(PathRoot* root, uint32_t flags);
};

struct PathRoot
{
    const PathRootDispatch* dispatchTable;
    volatile long references;
};

struct PathRootRef
{
    PathRoot* root;

    void Attach(const PathRootRef& source)
    {
        root = source.root;
        if (root)
            _InterlockedIncrement(&root->references);
    }

    void Release()
    {
        PathRoot* value = root;
        if (value && !_InterlockedDecrement(&value->references))
            value->dispatchTable->destroy(value, 1);
    }
};

struct PathingStreamDispatch
{
    void* priorSlots[12];
    void (*writeRoot)(PathingStream* stream, PathRootRef* root);
};

struct PathingStream
{
    const PathingStreamDispatch* dispatchTable;
    PathBuffer* buffer;
};

struct PathEntry
{
    uint8_t pathData[0x50];
};

struct PathEntries
{
    PathEntry* entries;
    uint64_t capacity;
    uint32_t count;
};

struct PathSnapshot
{
    PathRootRef root;
    PathEntries entries;
};

PathingStream* PathingStreamSaveGame_ctor(PathingStream* stream, PathBuffer* buffer);
void PathingStreamSaveGame_dtor(PathingStream* stream);
void BGSSaveGameBuffer_SaveVariableSizedValue(PathBuffer* buffer, uint32_t count);
void BSPathingGoal_Write(const PathEntry* entry, PathingStream* stream);

void CombatPathRequestHover_SaveGame(const PathSnapshot* snapshot, PathBuffer* buffer)
{
    {
        PathingStream stream;
        PathingStreamSaveGame_ctor(&stream, buffer);
        PathRootRef root;
        root.Attach(snapshot->root);
        stream.dispatchTable->writeRoot(&stream, &root);
        root.Release();
        PathingStreamSaveGame_dtor(&stream);
    }

    PathingStream stream;
    PathingStreamSaveGame_ctor(&stream, buffer);
    const PathEntries* entries = &snapshot->entries;
    const uint32_t count = entries ? snapshot->entries.count : 0;
    BGSSaveGameBuffer_SaveVariableSizedValue(buffer, count);
    if (count)
    {
        size_t index = 0;
        size_t remaining = count;
        do
        {
            BSPathingGoal_Write(&entries->entries[index++], &stream);
        } while (--remaining);
    }
    PathingStreamSaveGame_dtor(&stream);
}
}   // namespace ns_CombatPathRequestHover_SaveGame

// @f4 0x1411dd260
namespace ns_CombatPathRequestHover_LoadGame {
// CombatPathRequestHover::LoadGame  // src: PDB 1.10.155

struct BGSLoadGameBuffer;

// Pathing stream reader over a load-game buffer  // src: PDB 1.10.155
struct PathingStreamLoadGame {
    void* _vftable;
    BGSLoadGameBuffer* pLoadGameBuffer;
};

// One goal of a pathing solution  // src: PDB 1.10.155
struct BSPathingGoal {
    char pad[0x50];
};

// The dynamic array of goals  // src: PDB 1.10.155
struct DestinationArray_t : BSTArrayHeapAllocator, BSTArrayBase {
};

struct CombatPathRequestHover {
    void* spRequest;
    DestinationArray_t DestinationArray;
};

extern void CombatPathRequest_CombatPathingRequestAdapter_LoadGame(CombatPathRequestHover* aThis, BGSLoadGameBuffer* apLoadGameBuffer);
extern void PathingStreamLoadGame_ctor(PathingStreamLoadGame* aStream, BGSLoadGameBuffer* apLoadGameBuffer);
extern unsigned int BGSLoadGameBuffer_LoadVariableSizedValue(BGSLoadGameBuffer* apLoadGameBuffer);
extern void BSTArray_BSPathingGoal_BSTArrayHeapAllocator_SetSize(DestinationArray_t* aArray, unsigned int aCount);
extern void BSPathingGoal_Read(BSPathingGoal* aGoal, PathingStreamLoadGame* aStream);
extern void PathingStreamLoadGame_dtor(PathingStreamLoadGame* aStream);

void CombatPathRequestHover_LoadGame(CombatPathRequestHover* aThis, BGSLoadGameBuffer* apLoadGameBuffer)
{
    CombatPathRequest_CombatPathingRequestAdapter_LoadGame(aThis, apLoadGameBuffer);
    PathingStreamLoadGame stream;
    PathingStreamLoadGame_ctor(&stream, apLoadGameBuffer);
    unsigned int count = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    BSTArray_BSPathingGoal_BSTArrayHeapAllocator_SetSize(&aThis->DestinationArray, count);
    if (count != 0) {
        __int64 offset = 0;
        __int64 i = count;
        do {
            BSPathingGoal_Read((BSPathingGoal*)((char*)aThis->DestinationArray.data + offset), &stream);
            offset += 0x50;
        } while (--i != 0);
    }
    PathingStreamLoadGame_dtor(&stream);
}
}   // namespace ns_CombatPathRequestHover_LoadGame

// @f4 0x1411dd2f0
namespace ns_CombatPathRequestFlyingAttack_ctor {
void** CombatPathRequestFlyingAttack_ctor(void** apThis)
{
	apThis[0] = 0;
	*reinterpret_cast<int*>(apThis + 1) = 0;
	return apThis;
}
}   // namespace ns_CombatPathRequestFlyingAttack_ctor

// @f4 0x1411dd310
namespace ns_CombatPathRequestFlyingAttack_ctor_BSPointerHandle {
// A pair of a pointer and a 32-bit value copied from another record.
// src: reasoned name
struct Slot {
    void* object;    // +0x00
    uint32_t value;  // +0x08
};

// Clears the pointer and copies the value from the source.  src: reasoned name
extern "C" Slot* CombatPathRequestFlyingAttack_ctor_BSPointerHandle(Slot* self, const uint32_t* source)
{
    self->object = NULL;
    self->value = *source;
    return self;
}
}   // namespace ns_CombatPathRequestFlyingAttack_ctor_BSPointerHandle

// @f4 0x1411dd330
namespace ns_CombatPathRequestFlyingAttack_SetupRequest {
struct ActionEvent
{
    void* source;
    void* context;
    uint32_t value;
};

struct ActionState
{
    virtual ~ActionState();

    long references;

    void SetEventValue(const uint32_t& value)
    {
        const size_t eventValueOffset = 0x140;
        uint8_t* fields = reinterpret_cast<uint8_t*>(this);
        *reinterpret_cast<uint32_t*>(fields + eventValueOffset) = value;
    }
    void SetEventTag(const uint32_t& sourceId)
    {
        struct Tag
        {
            uint32_t type;
            uint32_t sourceId;

            void Set(const uint32_t& id)
            {
                type = 0x3b;
                sourceId = id;
            }
        };
        const size_t tagOffset = 0x160;
        reinterpret_cast<Tag*>(reinterpret_cast<uint8_t*>(this) + tagOffset)->Set(sourceId);
    }

};

struct ActionOwner
{
    ActionState* GetState() const
    {
        const size_t stateOffset = 0x168;
        const uint8_t* fields = reinterpret_cast<const uint8_t*>(this);
        return *reinterpret_cast<ActionState* const*>(fields + stateOffset);
    }
};

struct ActionHandler
{
    ActionOwner* owner;
    uint32_t sourceId;

    void CombatPathRequestFlyingAttack_SetupRequest(const ActionEvent& event);
};

void ActionHandler::CombatPathRequestFlyingAttack_SetupRequest(const ActionEvent& event)
{
    ActionState* state = owner->GetState();
    if (state)
    {
        _InterlockedIncrement(&state->references);
    }
    state->SetEventValue(event.value);
    state->SetEventTag(sourceId);
    if (_InterlockedDecrement(&state->references) == 0)
    {
        delete state;
    }
}
}   // namespace ns_CombatPathRequestFlyingAttack_SetupRequest

// @f4 0x1411dd440
namespace ns_CombatPathRequestFlyingAttack_LoadGame {
struct Reference;
struct ReferenceSource;
struct ReferencePtr
{
    Reference* value;
};

struct ReferenceSelection
{
    ReferencePtr reference;
    uint32_t handle;
};

void CombatPathRequest_CombatPathingRequestAdapter_LoadGame(ReferencePtr* reference);
bool BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(ReferenceSource* source, uint32_t* handle);

bool CombatPathRequestFlyingAttack_LoadGame(ReferenceSelection* selection, ReferenceSource* source)
{
    CombatPathRequest_CombatPathingRequestAdapter_LoadGame(&selection->reference);
    return BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(source, &selection->handle);
}
}   // namespace ns_CombatPathRequestFlyingAttack_LoadGame

// @f4 0x1411dd480
namespace ns_CombatPathDestinationNone_SetupRequest {
class DispatchInterface_a {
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
    virtual uint64_t Invoke() = 0;
};

uint64_t CombatPathDestinationNone_SetupRequest(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_a*>(arg2)->Invoke();
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x144);
    if ((static_cast<uint8_t>((value3 >> 1)) & 1) != 0) {
        return callResult1;
    }
    *reinterpret_cast<uint8_t*>(callResult1 + 0x82) = (*reinterpret_cast<const uint8_t*>(callResult1 + 0x82) | 2);
    return callResult1;
}
}   // namespace ns_CombatPathDestinationNone_SetupRequest

// @f4 0x1411dd4b0
namespace ns_CombatPathDestinationLocation_SetupRequest {
// CombatPathDestinationLocation_SetupRequest: applies this package's data to the actor's process: rebuilds the actor's
// data block from the template (keeping its flag byte), then sets the radius: this one when
// non-negative (else the current one), replaced by the maximum float when not positive.

extern void* BSTSingletonSDMBase_pinstanceS_Pathing;
extern float real_7f7fffff;

struct ProcessBlock
{
    void BSPathingLocation_operator_assign(const ProcessBlock* a_other) throw();
    void BSPathingLocation_dtor() throw();

    unsigned char data[0x2b];
};

struct ActorProcess
{
    unsigned char pad00[0x58];
    ProcessBlock block;
    unsigned char blockFlags;
    unsigned char pad84[0x8];
    float radius;
};

class ProcessOwner
{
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
    virtual ActorProcess* GetProcess();
};

struct ProcessTemplateData;

ProcessBlock* Pathing_MakePathingLocation_BGSWorldLocation(void* a_manager, ProcessBlock* a_out, ProcessTemplateData* a_template) throw();

struct ProcessTemplateData
{
    void CombatPathDestinationLocation_SetupRequest(ProcessOwner* a_owner);

    unsigned char pad00[0x18];
    float radius;
};

void ProcessTemplateData::CombatPathDestinationLocation_SetupRequest(ProcessOwner* a_owner)
{
    ActorProcess* process = a_owner->GetProcess();
    ProcessBlock built;
    ProcessBlock* source = Pathing_MakePathingLocation_BGSWorldLocation(BSTSingletonSDMBase_pinstanceS_Pathing, &built, this);
    unsigned char flags = process->blockFlags;
    process->block.BSPathingLocation_operator_assign(source);
    process->blockFlags = flags;
    built.BSPathingLocation_dtor();
    float value = radius;
    if (!(value >= 0.0f)) {
        value = process->radius;
    }
    if (!(value > 0.0f)) {
        value = real_7f7fffff;
    }
    process->radius = value;
}
}   // namespace ns_CombatPathDestinationLocation_SetupRequest

// @f4 0x1411dd550
namespace ns_CombatPathDestinationLocation_SaveGame {
extern "C" void BGSWorldLocation_SaveGame(void* self);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);

struct BSSimpleList {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

struct Target {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    float unk18;
};

extern "C" void CombatPathDestinationLocation_SaveGame(Target* self, BSSimpleList* list)
{
    BGSWorldLocation_SaveGame(self);
    float value = self->unk18;
    uint32_t newSize = list->unk14 + 4;
    if (newSize > list->unk10) {
        BGSSaveGameBuffer_ExpandBuffer(list, newSize);
    }
    uint32_t index = list->unk14;
    uint8_t* data = reinterpret_cast<uint8_t*>(list->unk08);
    *reinterpret_cast<float*>(data + index) = value;
    list->unk14 = newSize;
}
}   // namespace ns_CombatPathDestinationLocation_SaveGame

// @f4 0x1411dd5b0
namespace ns_CombatPathDestinationLocation_LoadGame {
struct RecordReader;
struct TESForm;

struct FormReference
{
    uint32_t formId;
    uint32_t flags;
    uint32_t revision;
    TESForm* form;
};

struct IndexedFormReference : FormReference
{
    uint32_t index;
};

void BGSWorldLocation_LoadGame(FormReference* reference, RecordReader* reader);
void BGSLoadGameBuffer_LoadDataEndian(RecordReader* reader, void* destination, uint32_t size, uint32_t chunkSize);

void CombatPathDestinationLocation_LoadGame(IndexedFormReference* reference, RecordReader* reader)
{
    BGSWorldLocation_LoadGame(reference, reader);
    return BGSLoadGameBuffer_LoadDataEndian(reader, &reference->index, sizeof(reference->index), sizeof(uint32_t));
}
}   // namespace ns_CombatPathDestinationLocation_LoadGame

// @f4 0x1411dd5f0
namespace ns_CombatPathDestinationLocations_SetupRequest {
struct Object;
struct Object2;
struct Object3;
struct Object4;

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
    virtual void vf12();
    virtual void vf11();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual Object2* vf17();
};

struct Object2
{
    bool pad0[0x82];
    unsigned char m82;
    uint8_t pad83[0xc1];
    unsigned int m144;
    uint8_t pad148[32];
    unsigned char m168;
};

struct Object3
{
    void* m0;
    char pad8[0x8];
    int m10;
};

struct Object4
{
    uint8_t pad0[0x18];
    float m18;
};

extern void* BSTSingletonSDMBase_pinstanceS_Pathing;
void* Pathing_MakePathingLocation_BGSWorldLocation(void*, void*, void*);
void* BSTArray_Add_CombatPathingLocationWeightedGoal(void*, void*, float, float) throw();
void* BSPathingLocation_ctor_2(void*, void*);
void* BSPathingLocation_dtor(void*);

void CombatPathDestinationLocations_SetupRequest(Object3* apArg1, Object* apArg2)
{
    unsigned char tmp[48];
    unsigned char tmp2[48];
    Object2* result = (Object2*)apArg2->vf17();
    if ((((uint8_t)(result->m144 >> 1) & 1)) == 0)
    {
        void* value3 = 0;
        void* value2 = 0;
        if (apArg1->m10 != 0)
        {
            value2 = apArg1->m0;
            value3 = (uint8_t*)value2 + (((unsigned __int64)(uint32_t)apArg1->m10) << 5);
        }
        Object4* cur = (Object4*)value2;
        if ((void*)value2 != (void*)value3)
        {
            do
            {
                float weight;
                weight = cur->m18;
                BSTArray_Add_CombatPathingLocationWeightedGoal(&result->m168, (BSPathingLocation_ctor_2(tmp2, (Pathing_MakePathingLocation_BGSWorldLocation(BSTSingletonSDMBase_pinstanceS_Pathing, tmp, cur)))), weight, 0.0f);
                BSPathingLocation_dtor(tmp);
                auto t1 = (uint8_t*)cur;
                cur = (Object4*)(t1 + 0x20);
            } while ((void*)value3 != ((void*)cur));
        }
        (&result->m82)[0] |= 2;
    }
}
}   // namespace ns_CombatPathDestinationLocations_SetupRequest

// @f4 0x1411dd6f0
namespace ns_CombatPathDestinationLocations_SaveGame {
class BGSSaveGameBuffer;
class BGSWorldLocation;
class CombatPathDestinationLocations;
class BGSSaveGameBuffer {
    friend class CombatPathDestinationLocations;
public:
    void SaveVariableSizedValue(unsigned int);
protected:
    void ExpandBuffer(unsigned int);
};
class BGSWorldLocation {
public:
    void SaveGame(BGSSaveGameBuffer *) const;
};
class CombatPathDestinationLocations {
public:
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
};

// src: PC_PDB_2019 0x1411dd6f0
void CombatPathDestinationLocations::SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apSaveGameBuffer;
    float v1;
    int64_t v2;
    uint32_t v3;
    uint64_t v4;
    int64_t v5;

    v5 = 0;
    if (self != (uint8_t *)0x0) {
        v3 = *(uint32_t *)(self + 0x10);
    }
    else {
        v3 = 0;
    }
    ((BGSSaveGameBuffer *)(a1))->SaveVariableSizedValue(v3);
    if (v3 != 0) {
        v4 = (uint64_t)v3;
        do {
            v2 = *(int64_t *)self;
            ((BGSWorldLocation *)((uint8_t *)(v2 + v5)))->SaveGame((BGSSaveGameBuffer *)(a1));
            v1 = *(float *)((uint8_t *)(v2 + v5) + 0x18);
            v3 = *(int *)(a1 + 0x14) + 4;
            if (v3 > *(uint32_t *)(a1 + 0x10)) {
                ((BGSSaveGameBuffer *)(a1))->ExpandBuffer(v3);
            }
            v5 = v5 + 0x20;
            *(float *)((uint64_t)*(uint32_t *)(a1 + 0x14) + *(int64_t *)(a1 + 8)) = v1;
            *(uint32_t *)(a1 + 0x14) = v3;
            v4 = v4 - 1;
        } while (v4 != 0);
    }
    return;
}
}   // namespace ns_CombatPathDestinationLocations_SaveGame

// @f4 0x1411dd7a0
namespace ns_CombatPathDestinationLocations_LoadGame {
class BGSLoadGameBuffer;

struct BGSWorldLocation {
    void LoadGame(BGSLoadGameBuffer* buffer);

    uint64_t world;
    uint64_t cell;
    uint64_t position;
};

class BGSLoadGameBuffer {
public:
    unsigned int LoadVariableSizedValue();
    void LoadDataEndian(void* data, unsigned int size, unsigned int count);
};

struct BSTTupleBGSWorldLocationFloatArray {
    struct Element {
        BGSWorldLocation location;
        float value;
    };

    bool SetSize(unsigned int count);

    Element* data;
};

struct CombatPathDestinationLocations : BSTTupleBGSWorldLocationFloatArray {
    void LoadGame(BGSLoadGameBuffer* buffer);
};

// src: PC_PDB_2019 1411dd7a0
void CombatPathDestinationLocations::LoadGame(BGSLoadGameBuffer* buffer)
{
    unsigned int count = buffer->LoadVariableSizedValue();
    SetSize(count);
    for (unsigned int i = 0; i < count; ++i) {
        Element& element = data[i];
        element.location.LoadGame(buffer);
        buffer->LoadDataEndian(&element.value, 4, 4);
    }
}
}   // namespace ns_CombatPathDestinationLocations_LoadGame

// @f4 0x1411dd830
namespace ns_CombatPathDestinationRef_ctor {
class NiPoint3
{
public:
    NiPoint3() throw() {}
    NiPoint3(const NiPoint3& pt) throw() : x(pt.x), y(pt.y), z(pt.z) {}
    float x;
    float y;
    float z;
};

class TESWorldSpace;

class BGSWorldLocation
{
public:
    NiPoint3 Location;
    TESWorldSpace* pWorldSpace;
};

template <class T, class U> class BSPointerHandle
{
public:
    BSPointerHandle() throw() : handle(0) {}
    uint32_t handle;
};
template <int A, int B> class BSUntypedPointerHandle {};

class TESObjectREFR
{
public:
    BGSWorldLocation GetWorldLocation() const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

class AITimer
{
public:
    AITimer() throw() : t0(-3.402823466e+38f), t1(-3.402823466e+38f) {}
    float t0;
    float t1;
};

class CombatPathDestinationLocation
{
public:
    CombatPathDestinationLocation(const BGSWorldLocation& aLocation, float afRadius) throw() : Location(aLocation), fRadius(afRadius) {}
    BGSWorldLocation Location;
    float fRadius;
};

class CombatPathDestinationRef : public CombatPathDestinationLocation
{
public:
    CombatPathDestinationRef(TESObjectREFR* apRef, float afRadius) throw();
    virtual ~CombatPathDestinationRef();
    RefHandle hRef;
    AITimer UpdateRefTimer;
};

// src: PC_PDB_2019 0x1411dd830
CombatPathDestinationRef::CombatPathDestinationRef(TESObjectREFR* apRef, float afRadius) throw()
    : CombatPathDestinationLocation(apRef->GetWorldLocation(), afRadius)
{
    hRef = apRef->GetHandle();
}
}   // namespace ns_CombatPathDestinationRef_ctor

// @f4 0x1411ddaf0
namespace ns_CombatPathDestinationRef_SaveGame {
class BGSSaveGameBuffer;
class TESObjectREFR;
void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* buffer, uint32_t newSize);

struct BGSWorldLocation {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct AITimer {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    volatile long refCount;
};

class TESObjectREFR {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    BSHandleRefObject handleRef;
};

struct RefHolder {
    TESObjectREFR* ptr;
    void Release() {
        if (ptr) {
            BSHandleRefObject* handleObj = &ptr->handleRef;
            if ((_InterlockedDecrement(&handleObj->refCount) & 0x3FF) == 0) {
                handleObj->DeleteThis();
            }
        }
    }
};

class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();
    uint8_t* buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;

    void SaveFloat(float value) {
        uint32_t newPosition = iBufferPosition + 4;
        if (newPosition > iBufferSize) {
            BGSSaveGameBuffer_ExpandBuffer(this, newPosition);
        }
        *reinterpret_cast<float*>(buffer + iBufferPosition) = value;
        iBufferPosition = newPosition;
    }
};

void BGSWorldLocation_SaveGame(const BGSWorldLocation* location, BGSSaveGameBuffer* buffer);
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(uint32_t* handle, TESObjectREFR** outRef);
void BGSSaveGameBuffer_SaveFormID_TESForm(BGSSaveGameBuffer* buffer, const TESObjectREFR* form, uint32_t flags);
void AITimer_SaveGame(const AITimer* timer, BGSSaveGameBuffer* buffer);


inline void GetRef(uint32_t handle, TESObjectREFR*& outRef) {
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&handle, &outRef);
}


class CombatPathDestinationRef {
public:
    virtual ~CombatPathDestinationRef();
    BGSWorldLocation location;
    float radius;
    uint32_t pad24;
    uint32_t hRef;
    AITimer updateRefTimer;

    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
};

// src: PC_PDB_2019 0x1411ddaf0
void CombatPathDestinationRef::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const {

    BGSWorldLocation_SaveGame(&location, apSaveGameBuffer);
    apSaveGameBuffer->SaveFloat(radius);
    {
        __declspec(align(16)) TESObjectREFR* refPtr = 0;
        GetRef(hRef, refPtr);
        RefHolder holder = { refPtr };
        BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, holder.ptr, 0);
        holder.Release();
    }
    AITimer_SaveGame(&updateRefTimer, apSaveGameBuffer);

}
}   // namespace ns_CombatPathDestinationRef_SaveGame

// @f4 0x1411ddbc0
namespace ns_CombatPathDestinationRef_LoadGame {
// Minimal stand-ins for engine classes not yet provided by include/.
class BGSLoadGameBuffer;
extern "C" void BGSWorldLocation_LoadGame(void* self, BGSLoadGameBuffer* buffer);
extern "C" void BGSLoadGameBuffer_LoadDataEndian(BGSLoadGameBuffer* buffer, void* data, unsigned int size, unsigned int count);
extern "C" bool BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(BGSLoadGameBuffer* buffer, void* handle);
extern "C" void AITimer_LoadGame(void* timer, BGSLoadGameBuffer* buffer);

class BGSWorldLocation {
public:
    uint32_t fields[6];          // +0x00 .. +0x18
    uint32_t serializedData;     // +0x18
    uint32_t reserved;           // +0x1c
};

struct CombatPathDestinationLocation : BGSWorldLocation {};

struct AITimer {
    uint32_t fields[3];          // +0x00 .. +0x0c
};

struct BSPointerHandleST {
    uint32_t handle;             // +0x00
};

struct CombatPathDestinationRef {
    void* vtable;                             // +0x00
    CombatPathDestinationLocation location;   // +0x08
    BSPointerHandleST hRef;                   // +0x28
    AITimer UpdateRefTimer;                   // +0x2c
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

void CombatPathDestinationRef::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer) // src: PC_PDB_2019 0x1411ddbc0
{
    CombatPathDestinationLocation* loc = &this->location;
    BGSWorldLocation_LoadGame(loc, apLoadGameBuffer);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &loc->serializedData, 4, 4);
    BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(apLoadGameBuffer, &this->hRef);
    AITimer_LoadGame(&this->UpdateRefTimer, apLoadGameBuffer);
}
}   // namespace ns_CombatPathDestinationRef_LoadGame

// @f4 0x1411ddc20
namespace ns_CombatPathDestinationRef_CalculateRefLocation {
extern "C" float fCombatAnticipateTime_uValue_str;
extern "C" void CombatUtilities_CalculateAnticipatedLocation(void* self, float scale, void* out);
extern "C" uint64_t TESObjectREFR_GetSpace(void* self);

struct Out {
    float x;
    float y;
    float z;
    uint32_t pad0c;
    uint64_t unk10;
};

extern "C" void CombatPathDestinationRef_CalculateRefLocation(void* a, float b, void* c, Out* out)
{
    float tmp[3];
    CombatUtilities_CalculateAnticipatedLocation(c, fCombatAnticipateTime_uValue_str, tmp);
    uint64_t v = TESObjectREFR_GetSpace(c);
    out->x = tmp[0];
    out->y = tmp[1];
    out->z = tmp[2];
    out->unk10 = v;
}
}   // namespace ns_CombatPathDestinationRef_CalculateRefLocation

// @f4 0x1411dddd0
namespace ns_CombatPathDestinationRefs_SetupRequest {
// src: modding community
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: modding community
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: modding community
template <class T>
class NiPointer
{
public:
    NiPointer() : object(0) {}
    operator T*() const { return object; }

private:
    T* object;
};

// src: PC_PDB_2019 0x1411dddd0
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t handle; // src: reasoned name for the encoded handle
};

template <class T, class Storage = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Storage
{
};

// src: PC_PDB_2019 0x14000ac90
class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& reference) throw();
};

// src: PC_PDB_2019 0x1411dddd0
template <class First, class Second>
struct BSTTuple
{
    First first;
    Second second;
};

// src: reasoned name for the array iterator
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* entry) : entry(entry) {}
    BSTArrayIterator(const BSTArrayIterator& rhs) : entry(rhs.entry) {}

    bool operator!=(const BSTArrayIterator& rhs) const { return entry != rhs.entry; }
    BSTArrayIterator& operator++() { ++entry; return *this; }
    T* operator->() const { return entry; }

private:
    T* entry;
};

// src: PC_PDB_2019 0x1411dfdf0
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin()
    {
        T* first = 0;
        if (size)
            first = static_cast<T*>(this->data);
        return iterator(first);
    }
    iterator end()
    {
        T* last;
        if (!size)
            last = 0;
        else
            last = static_cast<T*>(this->data) + size;
        return iterator(last);
    }

    template <class A1, class A2, class A3>
    uint32_t Add(A1 first, A2 second, A3 third) throw();
};

class BSNavmeshInfo;
class BSPathingCell;

// src: PC_PDB_2019 0x142488da0
class BSPathingLocation
{
public:
    BSPathingLocation() throw();
    BSPathingLocation(const BSPathingLocation& location) throw();
    ~BSPathingLocation() throw();

    // src: reasoned names for position, navmesh data, and location flags
    NiPoint3 position;
    const BSNavmeshInfo* navmesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* navmeshes;
    BSPathingCell* cell;
    uint16_t triangle;
    uint8_t flags;
};

// src: PC_PDB_2019 0x1425035e0
class BSPathingGoal
{
public:
    // src: reasoned names for the facing parameters and goal location
    NiPoint3 pointToFace;
    float angleToFace;
    BSPathingLocation location;
};

class CombatPathingLocationWeightedGoal;

// src: PC_PDB_2019 0x1411ed6e0
class CombatPathingRequest
{
public:
    // Unresolved request fields precede the primary goal.
    uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64;
    BSPathingGoal goal; // src: reasoned name for the primary goal
    // Unresolved request fields between the goal and request flags.
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint32_t : 32;
    // src: reasoned name for the flag that selects the base destination request
    uint32_t flags;

    bool UsesSingleDestination() const
    {
        enum { SingleDestinationBit = 1 };
        return static_cast<uint8_t>(flags >> SingleDestinationBit) & 1;
    }
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;

    // src: reasoned name for the weighted locations
    BSTArray<CombatPathingLocationWeightedGoal, BSTArrayHeapAllocator> weightedGoals;

    // src: reasoned name for adding a weighted goal
    void AddGoal(const BSPathingLocation& location, float weight)
    {
        weightedGoals.Add(location, weight, 0.0f);
    }
};

// src: PC_PDB_2019 0x1411dddd0
class CombatPath
{
public:
    // Unresolved virtual slots preceding the pathing request accessor.
    virtual void Unresolved00(), Unresolved01(), Unresolved02(), Unresolved03(), Unresolved04();
    virtual void Unresolved05(), Unresolved06(), Unresolved07(), Unresolved08(), Unresolved09();
    virtual void Unresolved10(), Unresolved11(), Unresolved12(), Unresolved13(), Unresolved14();
    virtual void Unresolved15(), Unresolved16();
    virtual CombatPathingRequest* GetRequest(); // src: reasoned name for the request accessor
};

// src: PC_PDB_2019 0x140768620
class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const TESObjectREFR* reference) throw();
};

extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;

// src: PC_PDB_2019 0x1411dd8d0
class CombatPathDestinationRef
{
public:
    void SetupRequest(CombatPath* apPath);

private:
    // Unresolved members of the single-reference destination.
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64;
};

// src: PC_PDB_2019 0x1411dddd0
class CombatPathDestinationRefs : public CombatPathDestinationRef
{
public:
    void SetupRequest(CombatPath* apPath);

private:
    typedef BSTTuple<BSPointerHandle<TESObjectREFR>, float> WeightedReference;
    typedef BSTArray<WeightedReference, BSTArrayHeapAllocator> References;
    References ReferenceArray;
};

// src: PC_PDB_2019 0x1411dddd0
void CombatPathDestinationRefs::SetupRequest(CombatPath* apPath)
{
    CombatPathingRequest* request = apPath->GetRequest();
    if (!request->UsesSingleDestination())
    {
        References::iterator&& entry = ReferenceArray.begin();
        const References::iterator end = ReferenceArray.end();
        for (; entry != end; ++entry)
        {
            NiPointer<TESObjectREFR> spref;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(entry->first, spref);
            if (TESObjectREFR* reference = spref)
            {
                const float weight = entry->second;
                request->AddGoal(BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(reference), weight);
                reference->DecRefCount();
            }
            else
            {
                request->AddGoal(BSPathingLocation(), -1.0f);
            }
        }
        request->goal.location.flags |= 2;
    }
    else
    {
        CombatPathDestinationRef::SetupRequest(apPath);
    }
}
}   // namespace ns_CombatPathDestinationRefs_SetupRequest

// @f4 0x1411de1e0
namespace ns_CombatPathDestinationRefs_LoadGame {
class TESForm;
class TESObjectREFR;

// An untyped handle to a reference: an index and an age.  src: PC_PDB_2019 BSUntypedPointerHandle
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t iHandle;
};

// A handle to a reference of type T.  src: PC_PDB_2019 BSPointerHandle
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
public:
    uint32_t LoadVariableSizedValue();
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiEndianSize);

    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& arHandle);
};

// A point in a cell or worldspace.  src: PC_PDB_2019 BGSWorldLocation
class BGSWorldLocation {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    NiPoint3 Point;
    TESForm* pSpace;
};

// A timer on the combat AI clock.  src: PC_PDB_2019 AITimer
class AITimer {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    float fStartTime;
    float fTargetTime;
};

// A pair of values.  src: PC_PDB_2019 BSTTuple
template <class T1, class T2>
class BSTTuple {
public:
    T1 first;
    T2 second;
};

typedef BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, float> Unknown_RefEntry;

// A BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR>, float>, BSTArrayHeapAllocator>.  src: PC_PDB_2019 BSTArray
class Unknown_RefArray {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The array's SetSize.  src: f4decomp_symbols.json (Array::Resize), PC_PDB_2019 0x1411e2470 (BSTArray::SetSize)
class Array : public Unknown_RefArray {
public:
    bool Resize(uint32_t aiNewSize);
};

// The destination of a combat path.  src: PC_PDB_2019 CombatPathDestination
class CombatPathDestination {
};

// A destination at a location.  src: PC_PDB_2019 CombatPathDestinationLocation
class CombatPathDestinationLocation : public CombatPathDestination {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        Destination.LoadGame(apLoadGameBuffer);
        apLoadGameBuffer->LoadDataEndian(&fRadius, sizeof(fRadius), sizeof(fRadius));
    }

    BGSWorldLocation Destination;
    float fRadius;
};

// A destination at a reference.  src: PC_PDB_2019 CombatPathDestinationRef
class CombatPathDestinationRef : public CombatPathDestinationLocation {
public:
    virtual ~CombatPathDestinationRef();

    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathDestinationLocation::LoadGame(apLoadGameBuffer);
        apLoadGameBuffer->LoadFormID(hRef);
        UpdateRefTimer.LoadGame(apLoadGameBuffer);
    }

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
    AITimer UpdateRefTimer;
};

// A destination at any of several references.  src: PC_PDB_2019 CombatPathDestinationRefs
class CombatPathDestinationRefs : public CombatPathDestinationRef {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    Unknown_RefArray ReferenceArray;
};

// Reads the base destination, then the references and their weights, from a save game.  src: PC_PDB_2019 0x1411de1e0
void CombatPathDestinationRefs::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    CombatPathDestinationRef::LoadGame(apLoadGameBuffer);
    uint32_t uiCount = apLoadGameBuffer->LoadVariableSizedValue();
    static_cast<Array&>(ReferenceArray).Resize(uiCount);
    for (uint32_t i = 0; i < uiCount; ++i) {
        Unknown_RefEntry& entry = static_cast<Unknown_RefEntry*>(ReferenceArray.allocator.data)[i];
        apLoadGameBuffer->LoadFormID(entry.first);
        apLoadGameBuffer->LoadDataEndian(&entry.second, sizeof(entry.second), sizeof(entry.second));
    }
}
}   // namespace ns_CombatPathDestinationRefs_LoadGame

// @f4 0x1411de2b0
namespace ns_CombatPathDestinationActor_ctor {
extern "C" void CombatPathDestinationRef_ctor(void* self, void* arg);
extern "C" float Actor_GetHeight(void* self);
extern "C" void* CombatPathDestinationActor_vftable;

struct CombatPathDestinationActor {
    void* vtable;
    uint64_t unk08[6];
    float unk38;
};

extern "C" CombatPathDestinationActor* CombatPathDestinationActor_ctor(CombatPathDestinationActor* self, void* arg)
{
    CombatPathDestinationRef_ctor(self, arg);
    self->vtable = &CombatPathDestinationActor_vftable;
    float value = Actor_GetHeight(arg);
    self->unk38 = value;
    return self;
}
}   // namespace ns_CombatPathDestinationActor_ctor

// @f4 0x1411de2f0
namespace ns_CombatPathDestinationActor_SetupRequest {
extern "C" void CombatPathDestinationRef_SetupRequest(void* self);

extern "C" void CombatPathDestinationActor_SetupRequest(void* self, void* obj)
{
    CombatPathDestinationRef_SetupRequest(self);
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void* (__fastcall *Fn)(void*);
    void* result = reinterpret_cast<Fn>(vtable[0x88 / 8])(obj);
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(result) + 0x148) = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x38);
}
}   // namespace ns_CombatPathDestinationActor_SetupRequest

// @f4 0x1411de330
namespace ns_CombatPathDestinationActor_SaveGame {
void CombatPathDestinationRef_SaveGame(void*);
void BGSSaveGameBuffer_ExpandBuffer(void*, uint32_t);

struct FloatBuffer {
    uint64_t unk00;
    char* data;
    uint32_t capacity;
    uint32_t size;
};

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    float value;
};

void CombatPathDestinationActor_SaveGame(Owner* self, FloatBuffer* arr)
{
    CombatPathDestinationRef_SaveGame(self);
    float value = self->value;
    uint32_t need = arr->size + 4;
    if (need > arr->capacity)
        BGSSaveGameBuffer_ExpandBuffer(arr, need);
    *(float*)(arr->data + arr->size) = value;
    arr->size = need;
}
}   // namespace ns_CombatPathDestinationActor_SaveGame

// @f4 0x1411de390
namespace ns_CombatPathDestinationActor_LoadGame {
struct Stream;

void BGSWorldLocation_LoadGame(void* self, Stream* stream);
void BGSLoadGameBuffer_LoadDataEndian(Stream* stream, void* data, uint32_t size, uint32_t count);
void BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(Stream* stream, void* data);
void AITimer_LoadGame(void* self, Stream* stream);

struct Part1
{
    char base[0x18];            // 0x08
    uint32_t a;                 // 0x20
    void Load(Stream* stream)
    {
        BGSWorldLocation_LoadGame(base, stream);
        BGSLoadGameBuffer_LoadDataEndian(stream, &a, 4, 4);
    }
};

struct Part2
{
    char b[4];                  // 0x28
    char c[0xc];                // 0x2c
    uint32_t d;                 // 0x38
    void Load(Stream* stream)
    {
        BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(stream, b);
        AITimer_LoadGame(c, stream);
        BGSLoadGameBuffer_LoadDataEndian(stream, &d, 4, 4);
    }
};

struct Record
{
    char pad00[8];
    Part1 p1;                   // 0x08
    uint32_t pad24;
    Part2 p2;                   // 0x28

    void CombatPathDestinationActor_LoadGame(Stream* stream);
};

void Record::CombatPathDestinationActor_LoadGame(Stream* stream)
{
    p1.Load(stream);
    p2.Load(stream);
}
}   // namespace ns_CombatPathDestinationActor_LoadGame

// @f4 0x1411de410
namespace ns_CombatPathDestinationActor_CalculateRefLocation {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x1a];
    unsigned char m1a; // +0x1a
};

struct Object2
{
    uint8_t pad0[0x328];
    Object4* m328; // +0x328
    uint8_t pad330[0x50];
    int m380; // +0x380
};

struct Object3
{
    int m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
    Object5* m48; // +0x48
};

struct Object5
{
    uint8_t pad0[0x22];
    unsigned char m22; // +0x22
};

Object3* Actor_GetActorHandle(Object*, void*, Object*);
unsigned char CombatGroup_GetTargetLastKnownLocation(void*, Object*, void*, float);
void CombatPathDestinationActor_CalculateActorLocation(void*, Object*, void*);

void CombatPathDestinationActor_CalculateRefLocation(void* apArg1, Object2* apArg2, Object* apArg3, void* apArg4)
{
    __int64 tmp;
    Object* value3 = (Object*)(apArg3->m1a == 0x41 ? apArg3 : 0);
    if ((apArg3->m1a == 0x41 ? apArg3 : 0) != 0)
    {
        Object* value = (Object*)(apArg3->m1a == 0x41 ? apArg3 : 0);
        int value2 = apArg2->m380;
        if (((Actor_GetActorHandle((apArg3->m1a == 0x41 ? apArg3 : 0), &tmp, apArg3))->m0) == value2 && apArg2->m328->m48->m22 == 0)
        {
            if ((CombatGroup_GetTargetLastKnownLocation(apArg2->m328->m40, value, apArg4, 3.402823466e+38f)) != 0)
            {
                return;
            }
        }
        CombatPathDestinationActor_CalculateActorLocation(apArg1, value, apArg4);
        value3 = value;
    }
}
}   // namespace ns_CombatPathDestinationActor_CalculateRefLocation

// @f4 0x1411de4b0
namespace ns_CombatPathDestinationActor_CalculateActorLocation {
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& pt) : x(pt.x), y(pt.y), z(pt.z) {}
    NiPoint3& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }
    NiPoint3 operator-(const NiPoint3& pt) const { return NiPoint3(x - pt.x, y - pt.y, z - pt.z); }

    float x, y, z;
};

class TESForm;
class Actor;
class CombatPath;

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class TESObjectREFR
{
public:
    TESForm* GetSpace() const;
};

class Actor : public TESObjectREFR
{
public:
    float GetFloatHeight() const;
    bool IsOnCeiling() const;
};

class BGSWorldLocation
{
public:
    NiPoint3 Point;
    TESForm* pSpace;
};

class CombatUtilities
{
public:
    static void CalculateAnticipatedLocation(TESObjectREFR* apRef, float afTime, NiPoint3& arLocation);
};

extern SettingT<GameSettingCollection> fCombatAnticipateTime;
extern SettingT<GameSettingCollection> fCombatPathingFloatHeightOffset;
extern const NiPoint3 NiPoint3_ZERO;   // a zero NiPoint3 (likely NiPoint3::ZERO)

class CombatPathDestinationLocation
{
public:
    BGSWorldLocation Location;   // name is a guess
    uint64_t uiUnknown18;        // meaning unknown
};

class AITimer
{
public:
    float fStartTime;   // name is a guess
    float fDuration;    // name is a guess
};

class CombatPathDestinationRef : public CombatPathDestinationLocation
{
protected:
    virtual void CalculateRefLocation(const Actor& arActor, TESObjectREFR& arRef, BGSWorldLocation& arLocation);
    virtual bool UpdateRef(CombatPath* apPath, TESObjectREFR& arRef);

public:
    BSPointerHandle<TESObjectREFR> hRef;   // +0x28
    AITimer UpdateRefTimer;                // +0x2C
};

class CombatPathDestinationActor : public CombatPathDestinationRef
{
protected:
    void CalculateActorLocation(Actor& arActor, BGSWorldLocation& arActorWorldLoc);

    float fHeight;   // +0x38
};

// src: PC_PDB_2019 0x1411de4b0
void CombatPathDestinationActor::CalculateActorLocation(Actor& arActor, BGSWorldLocation& arActorWorldLoc)
{
    NiPoint3 anticipatedLocation;
    CombatUtilities::CalculateAnticipatedLocation(&arActor, fCombatAnticipateTime.uValue.f, anticipatedLocation);
    NiPoint3 location = anticipatedLocation - (arActor.GetFloatHeight() > 0.0f
        ? NiPoint3(0.0f, 0.0f, fCombatPathingFloatHeightOffset.uValue.f)
        : (arActor.IsOnCeiling() ? NiPoint3(0.0f, 0.0f, fHeight) : NiPoint3_ZERO));
    arActorWorldLoc.pSpace = arActor.GetSpace();
    arActorWorldLoc.Point = location;
}
}   // namespace ns_CombatPathDestinationActor_CalculateActorLocation

// @f4 0x1411de600
namespace ns_CombatPathDestinationFollowActor_ctor_Actor {
extern "C" void CombatPathDestinationRef_ctor(void* self, void* arg);
extern "C" float Actor_GetHeight(void* self);
extern "C" float Actor_GetAimHeading(void* self);
extern "C" void* CombatPathDestinationActor_vftable;
extern "C" void* CombatPathDestinationFollowActor_vftable;

struct CombatPathDestinationFollowActor {
    void* vtable;
    uint8_t unk08[0x30];
    float f38;
    uint8_t unk3c[0x4];
    float f40;
};

extern "C" CombatPathDestinationFollowActor* CombatPathDestinationFollowActor_ctor_Actor(CombatPathDestinationFollowActor* self, void* arg)
{
    CombatPathDestinationRef_ctor(self, arg);
    self->vtable = &CombatPathDestinationActor_vftable;
    float a = Actor_GetHeight(arg);
    self->vtable = &CombatPathDestinationFollowActor_vftable;
    self->f38 = a;
    float b = Actor_GetAimHeading(arg);
    self->f40 = b;
    return self;
}
}   // namespace ns_CombatPathDestinationFollowActor_ctor_Actor

// @f4 0x1411de660
namespace ns_CombatPathDestinationFollowActor_SaveGame {
// src: reasoned layout from these functions: the save buffer (data at +8, capacity at +0x10, size at +0x14)
struct TwoFloatSaveBuffer {
    void* vtable;
    char* data;         // 08
    uint32_t capacity;  // 10
    uint32_t size;      // 14
};

void BGSSaveGameBuffer_ExpandBuffer(TwoFloatSaveBuffer* buffer, uint32_t size);  // grows the buffer to at least the size

// src: reasoned name: appends one value to the buffer, growing it first when needed
template <class T>
inline void TwoFloatSaveWrite(TwoFloatSaveBuffer* buffer, T value)
{
    uint32_t size = buffer->size + sizeof(T);
    if (size > buffer->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(buffer, size);
    }
    *reinterpret_cast<T*>(buffer->data + buffer->size) = value;
    buffer->size = size;
}

// src: reasoned layout from this function: the saved object (two floats at +0x38 and +0x40)
struct TwoFloatSaveView {
    uint8_t unk000[0x38];
    float unk038;  // 38
    uint32_t unk03C;  // 3C
    float unk040;  // 40
};

void CombatPathDestinationRef_SaveGame(TwoFloatSaveView* object, TwoFloatSaveBuffer* buffer);  // the base object's save

// src: the function's name is not known (vtable slot; the owner's RTTI is not known). Saves the base object, then
// its two floats at +0x38 and +0x40.
void CombatPathDestinationFollowActor_SaveGame(TwoFloatSaveView* object, TwoFloatSaveBuffer* buffer)
{
    CombatPathDestinationRef_SaveGame(object, buffer);
    TwoFloatSaveWrite(buffer, object->unk038);
    TwoFloatSaveWrite(buffer, object->unk040);
}
}   // namespace ns_CombatPathDestinationFollowActor_SaveGame

// @f4 0x1411de6f0
namespace ns_CombatPathDestinationFollowActor_LoadGame {
struct Object;

struct Member40_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x40];
	Member40_Object k40;
};

void CombatPathDestinationActor_LoadGame();
void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);

void CombatPathDestinationFollowActor_LoadGame(Object* apThis, unsigned __int64 auiArg1)
{
	CombatPathDestinationActor_LoadGame();
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k40, 4, 4);
}
}   // namespace ns_CombatPathDestinationFollowActor_LoadGame

// @f4 0x1411de730
namespace ns_CombatPathDestinationFollowActor_CalculateRefLocation {
class Object;

void CombatPathDestinationActor_CalculateActorLocation(void* context, Object* target, void* extra);

class Object {
public:
    uint8_t pad0[0x1a];
    uint8_t type;
};

void CombatPathDestinationFollowActor_CalculateRefLocation(void* context, void* owner, Object* obj, void* extra)
{
    Object* target = (obj->type == 0x41) ? obj : nullptr;
    if (target) {
        CombatPathDestinationActor_CalculateActorLocation(context, target, extra);
    }
}
}   // namespace ns_CombatPathDestinationFollowActor_CalculateRefLocation

// @f4 0x1411de750
namespace ns_CombatPathDestinationFollowActor_UpdateRef {
extern float DEG_5_CombatPath;

float GetAngleDelta_BGSProcedureActivate(float a, float b);
float Actor_GetAimHeading(void* form);

struct Form
{
    char pad00[0x1a];
    uint8_t type;               // 0x1a
};

class CombatPathDestinationFollowActor
{
public:
    virtual void v00();
    virtual bool CombatPathDestinationFollowActor_UpdateRef(void* unused, Form* form);    // slot 1

    bool CombatPathDestinationRef_UpdateRef();

    char pad08[0x38];
    float value;                // 0x40
};

bool CombatPathDestinationFollowActor::CombatPathDestinationFollowActor_UpdateRef(void* unused, Form* form)
{
    float previous = value;
    bool result = CombatPathDestinationRef_UpdateRef();
    Form* actor = form->type == 0x41 ? form : 0;
    value = actor ? Actor_GetAimHeading(actor) : 0.0f;
    if (!result)
    {
        float delta = GetAngleDelta_BGSProcedureActivate(value, previous);
        float absDelta = delta < 0.0f ? -delta : delta;
        if (absDelta > DEG_5_CombatPath)
            result = true;
    }
    return result;
}
}   // namespace ns_CombatPathDestinationFollowActor_UpdateRef

// @f4 0x1411de7e0
namespace ns_CombatPathController_SaveGame {
extern "C" {
    void CombatObjectT_SaveGame_CombatObject(void* param);
    void CombatObjectT_Save_CombatObject(void* param1, void* param2);
}

void CombatPathController_SaveGame(void* param_rcx, void* param_rdx) {
    CombatObjectT_SaveGame_CombatObject(param_rcx);
    void* arg_rdx = *(void**)((uint8_t*)param_rcx + 0x10);
    CombatObjectT_Save_CombatObject(param_rdx, arg_rdx);
}
}   // namespace ns_CombatPathController_SaveGame

// @f4 0x1411de820
namespace ns_CombatPathController_LoadGame {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	void IncRefCount() { _InterlockedIncrement(&m_refCount); }

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	NiPointer& operator=(T* a_object)
	{
		T* old = m_object;
		if (old != a_object) {
			if (a_object) {
				a_object->IncRefCount();
			}
			m_object = a_object;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}

	T* m_object;
};

struct LoadSource;

NiRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(LoadSource* a_source);

class LoadedObject;

void CombatObjectT_LoadGame_CombatObject(LoadedObject* a_object, LoadSource* a_source);

// Loads the first part through CombatObjectT_LoadGame_CombatObject, then the object pointer at +0x10 from the source.
class LoadedObject
{
public:
	void CombatPathController_LoadGame(LoadSource* a_source);

	void*                  unk00;     // 00
	void*                  unk08;     // 08
	NiPointer<NiRefObject> m_object;  // 10
};

void LoadedObject::CombatPathController_LoadGame(LoadSource* a_source)
{
	CombatObjectT_LoadGame_CombatObject(this, a_source);
	m_object = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(a_source);
}
}   // namespace ns_CombatPathController_LoadGame

// @f4 0x1411de880
namespace ns_CombatPathManager_ctor {
class CombatPath;
class CombatPathManager;
extern "C" CombatPathManager* BSTSingletonSDMBase_pinstanceS_CombatPathManager;

template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Policy> struct BSTSDMTraits { typedef Policy Storage; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Storage {};
template <class T> class BSTSingletonSDM
    : BSTSingletonSDMBase<BSTSDMTraits<T, BSTSingletonSDMOpStaticBuffer<T>>> {
protected:
    BSTSingletonSDM() { Instance() = static_cast<T*>(this); }

private:
    static T*& Instance();
};

template <> inline CombatPathManager*& BSTSingletonSDM<CombatPathManager>::Instance()
{
    return BSTSingletonSDMBase_pinstanceS_CombatPathManager;
}

class BSReadWriteLock {
    uint32_t writerThread;
    volatile uint32_t lockState;

public:
    BSReadWriteLock();
};

template <class Key, class Value> struct BSTScatterTableEntry;
template <class Key, class Value> struct BSTScatterTableTraits {};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class Key, class Value> class BSTScatterTableKernel
    : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key> {
    typedef BSTScatterTableEntry<Key, Value> Entry;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    const Entry* terminator;

protected:
    explicit BSTScatterTableKernel(const Entry* endEntry)
        : uiSize(0), uiFree(0), uiLastFree(0), terminator(endEntry) {}
};

template <class Key, class Value> class BSTDefaultScatterTable : BSTScatterTableKernel<Key, Value> {
    typedef BSTScatterTableEntry<Key, Value> Entry;
    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* entries;

protected:
    explicit BSTDefaultScatterTable(const Entry* endEntry)
        : BSTScatterTableKernel<Key, Value>(endEntry), entries(nullptr) {}
};

template <class Key, class Value> struct BSTHashMapTraits {};
template <class Key, class Value> class BSTHashMap
    : BSTHashMapTraits<Key, Value>, BSTDefaultScatterTable<Key, Value> {
public:
    explicit BSTHashMap(const BSTScatterTableEntry<Key, Value>* terminator)
        : BSTDefaultScatterTable<Key, Value>(terminator) {}
};

class CombatPathManager : public BSTSingletonSDM<CombatPathManager> {
public:
    struct QueuedPathData;
    CombatPathManager();

private:
    BSTHashMap<const CombatPath*, QueuedPathData> paths;
    BSReadWriteLock lock;
};

extern "C" const BSTScatterTableEntry<const CombatPath*, CombatPathManager::QueuedPathData> BSTScatterTableKernel_deadbeef_CombatPath;

// src: PC_PDB_2019 0x1411de880
CombatPathManager::CombatPathManager()
    : paths(&BSTScatterTableKernel_deadbeef_CombatPath), lock(BSReadWriteLock())
{
    static_assert(offsetof(CombatPathManager, lock) == 0x38, "path manager lock layout");
}
}   // namespace ns_CombatPathManager_ctor

// @f4 0x1411de8d0
namespace ns_CombatPathManager_dtor {
extern "C" {
    void BSTScatterTableBase_dtor_CombatPath(void* param_rcx);
    extern uint64_t BSTSingletonSDMBase_pinstanceS_CombatPathManager;
}

void CombatPathManager_dtor(void* param_rcx)
{
    void* param_rcx_adj = (void*)((uint8_t*)param_rcx + 0x10);
    BSTScatterTableBase_dtor_CombatPath(param_rcx_adj);
    BSTSingletonSDMBase_pinstanceS_CombatPathManager = 0;
}
}   // namespace ns_CombatPathManager_dtor

// @f4 0x1411de900
namespace ns_CombatPathManager_QueuePath {
class BSPathingRequest;
namespace BSPathingAvoidNode {
enum AVOID_NODE_TYPE {};
}
bool CombatPathManager_QueuePath(uint8_t *self,uint8_t *a1, uint8_t *a2);
class BSPathingRequest {
public:
    void RemoveAvoidNodes(BSPathingAvoidNode::AVOID_NODE_TYPE);
};

extern uint8_t IMovementSetGoal_TypeString;
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(uint8_t *, uint8_t *);
uint8_t * Actor_QMovementControllerNPC(uint8_t *);
bool CombatPathManager_QueueRequest(uint8_t *, uint8_t *, uint8_t *);

// Drops one reference of a reference-counted object and deletes it when none are left.
static __forceinline void DecRefCount(uint8_t *obj)
{
    if ((_InterlockedExchangeAdd((long *)(obj + 8), -1) - 1U & 0x3ff) == 0) {
        (*(void (**)(uint8_t *))(*(int64_t *)obj + 8))(obj);
    }
}

bool CombatPathManager_QueuePath(uint8_t *self,uint8_t *a1, uint8_t *a2)
{
    uint8_t *v2;
    bool v5;
    uint8_t *v6;
    int64_t *v7;
    uint32_t home_10;
    uint8_t *s28 [2];

    home_10 = *(uint32_t *)(a1 + 0x10);
    v5 = false;
    s28[0] = (uint8_t *)0x0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange((uint8_t *)&home_10, (uint8_t *)s28);
    v2 = s28[0];
    if (s28[0] != (uint8_t *)0x0) {
        v6 = Actor_QMovementControllerNPC(s28[0]);
        v7 = (int64_t *)(*(uint64_t (**)(int64_t *, uint8_t *))(**(int64_t **)v6 + 0x18))(*(int64_t **)v6,&IMovementSetGoal_TypeString);
        if (v7 != (int64_t *)0x0) {
            ((BSPathingRequest *)(*(uint8_t **)a2))->RemoveAvoidNodes((BSPathingAvoidNode::AVOID_NODE_TYPE)(2));
            (*(void (**)(int64_t *, uint8_t *))(*v7 + 0x10))(v7,a2);
            v5 = CombatPathManager_QueueRequest(self,a1,a2);
        }
        DecRefCount(v2 + 0x20);
    }
    return v5;
}
}   // namespace ns_CombatPathManager_QueuePath

// @f4 0x1411de9e0
namespace ns_CombatPathManager_QueueRequest {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct VolQword;

struct Object
{
    volatile int m0;
    uint8_t pad4[0x4];
    unsigned int m8;
    uint8_t padc[0x1c];
    unsigned char m28;
    uint8_t pad29[0x7];
    volatile unsigned int m30; // +0x30
    volatile unsigned int m34; // +0x34
};

struct VolQword
{
    volatile uint64_t value; // +0x0
};

struct Object2
{
    int m0;
};

struct Object3
{
    Object4* m0;
};

struct Object4
{
    uint8_t pad0[0x8];
    int m8;
};

struct Object5
{
    int m0;
};

struct Object6
{
    virtual void* vf0(int);
    int m8;
};

struct Object7
{
    int m0;
};

struct StackObj20
{
    Object7* m0;
    Object6* m8;
    Object5* m10;
};

extern int MemoryManager_Instance_uiinitFence;
extern int BSPathManager_QInstance_local_static_guard;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char BSPathManager_QInstance_instance[];
extern unsigned char atexit_BSPathManager_QInstance_instance[];

extern "C" void* BSActorPathingMessageQueue_scalar_deleting_dtor(void*, int);
extern "C" void* CombatPathManager_SetPathData(void*, void*, void*);
extern "C" Object* MemoryManager_Allocate(void*, int, int, int);
extern "C" void MemoryManager_Deallocate(void*, void*, int);
extern "C" void MemoryManager_UpdateInitState(void*, void*);
extern "C" void BSTArrayBase_ctor(void*);
extern "C" void BSPathingSolution_dtor(void*);
extern "C" void* BSPathManager_ctor(void*);
extern "C" bool BSPathManager_BuildPath(void*, void*, void*, bool);

bool CombatPathManager_QueueRequest(void* apArg1, void* apArg2, Object3* apArg3)
{
    Object2* tmp;
    StackObj20 tmp2;
    bool result = false;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Object* result2 = (Object*)(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x38, 0, 0));
    Object* value5;
    if (result2 != 0)
    {
        (&result2->m0)[0] = 0;
        (&result2->m8)[0] = 0x80000000;
        BSTArrayBase_ctor(&result2->m28);
        (&result2->m30)[0] = 0;
        (&result2->m34)[0] = 0;
        (*(VolQword*)((uint8_t*)result2 + 0x30)).value;
        value5 = result2;
    }
    else
    {
        value5 = 0;
    }
    tmp = (Object2*)value5;
    if (value5 != 0)
    {
        _InterlockedIncrement((long*)&value5->m0);
    }
    if ((BSPathManager_QInstance_local_static_guard & 1) == 0)
    {
        BSPathManager_QInstance_local_static_guard = BSPathManager_QInstance_local_static_guard | 1;
        BSPathManager_ctor((void*)((uint64_t)BSPathManager_QInstance_instance));
        atexit((void (__cdecl *)(void))(void*)atexit_BSPathManager_QInstance_instance);
    }
    bool buildResult = BSPathManager_BuildPath(BSPathManager_QInstance_instance, apArg3, &tmp, true);
    if (buildResult)
    {
        tmp2.m0 = 0;
        tmp2.m8 = 0;
        tmp2.m10 = 0;
        Object2* queue = tmp;
        if (queue != 0)
        {
            _InterlockedIncrement((long*)&queue->m0);
            tmp2.m0 = (Object7*)queue;
        }
        if (apArg3->m0 != 0)
        {
            Object4* value9 = apArg3->m0;
            _InterlockedIncrement((long*)&value9->m8);
            tmp2.m8 = (Object6*)value9;
        }
        CombatPathManager_SetPathData(apArg1, apArg2, &tmp2);
        result = true;
        if (tmp2.m10 != 0)
        {
            long old = _InterlockedExchangeAdd((long*)&tmp2.m10->m0, -1);
            if ((old - 1) == 0)
            {
                Object5* value12 = tmp2.m10;
                BSPathingSolution_dtor(value12);
                if (MemoryManager_Instance_uiinitFence != 2)
                {
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value12, 0);
            }
        }
        if (tmp2.m8 != 0)
        {
            long old = _InterlockedExchangeAdd((long*)&tmp2.m8->m8, -1);
            if ((old - 1) == 0)
            {
                tmp2.m8->vf0(1);
            }
        }
        if (tmp2.m0 != 0)
        {
            long old = _InterlockedExchangeAdd((long*)&tmp2.m0->m0, -1);
            if ((old - 1) == 0)
            {
                BSActorPathingMessageQueue_scalar_deleting_dtor(tmp2.m0, 1);
            }
        }
    }
    Object2* last = tmp;
    if (last != 0)
    {
        if (_InterlockedDecrement((long*)&last->m0) == 0)
        {
            BSActorPathingMessageQueue_scalar_deleting_dtor(last, 1);
        }
    }
    return result;
}
}   // namespace ns_CombatPathManager_QueueRequest

// @f4 0x1411debe0
namespace ns_CombatPathManager_SetPath {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    int m0; // +0x0
};

struct Object5
{
    int m0; // +0x0
};

struct Object6
{
    virtual void* vf0(int);
    int m8; // +0x8
};

struct Object7
{
    int m0; // +0x0
};

struct StackObj20
{
    Object7* m0; // +0x0
    Object6* m8; // +0x8
    Object5* m10; // +0x10
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BSActorPathingMessageQueue_scalar_deleting_dtor(void*, int);
void* CombatPathManager_SetPathData(void*, void*, void*, Object3*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSPathingSolution_dtor(void*);

struct CombatPathManager
{
    bool SetPath(void* apPath, Object* arspRequest, Object3* arspPath);
};

// src: PC_PDB_2019 0x1411debe0
bool CombatPathManager::SetPath(void* apPath, Object* arspRequest, Object3* arspPath)
{
    StackObj20 tmp;
    tmp.m0 = 0;
    tmp.m8 = 0;
    tmp.m10 = 0;
    if (arspRequest->m0 != 0)
    {
        void* value = arspRequest->m0;
        _InterlockedIncrement((long*)&arspRequest->m0->m8);
        tmp.m8 = (Object6*)value;
    }
    if (arspPath->m0 != 0)
    {
        void* value2 = arspPath->m0;
        _InterlockedIncrement((long*)&arspPath->m0->m0);
        tmp.m10 = (Object5*)value2;
    }
    CombatPathManager_SetPathData(this, apPath, &tmp, arspPath);
    if (tmp.m10 != 0)
    {
        if (_InterlockedDecrement((long*)&tmp.m10->m0) == 0)
        {
            BSPathingSolution_dtor(tmp.m10);
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, tmp.m10, 0);
        }
    }
    if (tmp.m8 != 0)
    {
        if (_InterlockedDecrement((long*)&tmp.m8->m8) == 0)
        {
            tmp.m8->vf0(1);
        }
    }
    if (tmp.m0 != 0)
    {
        if (_InterlockedDecrement((long*)&tmp.m0->m0) == 0)
        {
            BSActorPathingMessageQueue_scalar_deleting_dtor(tmp.m0, 1);
        }
    }
    return true;
}
}   // namespace ns_CombatPathManager_SetPath

// @f4 0x1411decc0
namespace ns_CombatPathManager_GetPath {
// A reference-counted object; slot 0 is its deleting destructor.
struct LocalRefCounted {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer<RefCounted>.
struct Pointer {
    void Release()
    {
        if (object != NULL && _InterlockedDecrement(&object->refCount) == 0)
        {
            object->DeleteThis(1);
        }
    }
    LocalRefCounted* object;
};

// Build the result for (first, second, context) into `*result` (a smart pointer).
bool CombatPathManager_GetPath_BSPathingRequest(void* first, void* second, Pointer* result, void* context);

// Whether CombatPathManager_GetPath_BSPathingRequest succeeds; the object it produces is released again.
bool CombatPathManager_GetPath(void* first, void* second, void* context)
{
    Pointer result;
    result.object = NULL;
    bool succeeded = CombatPathManager_GetPath_BSPathingRequest(first, second, &result, context);
    result.Release();
    return succeeded;
}
}   // namespace ns_CombatPathManager_GetPath

// @f4 0x1411def60
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
namespace ns_CombatPathManager_UpdatePath {
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1411def60, path update results
class CombatPath
{
public:
    enum STATE
    {
        kPathUnavailable = 6,
        kPathPending = 7,
        kPathReady = 8
    };
};

// src: PC_PDB_2019 0x1424c2110
class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual void* Delete(unsigned int flags); // src: reasoned name for the deleting destructor slot
};

// src: PC_PDB_2019 0x14249c4f0
class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    ~BSPathingSolution();
};


// src: PC_PDB_2019 0x1424a4760
class BSActorPathingMessage;
class BSActorPathingMessageQueue : public BSIntrusiveRefCounted
{
public:
    bool TryPop(BSActorPathingMessage& message) throw(); // Q14: The queue read leaves the message eligible for scoped cleanup.
};

void* BSActorPathingMessageQueue_scalar_deleting_dtor(BSActorPathingMessageQueue* queue, unsigned int flags) throw(); // Q14: Queue deletion is nonthrowing.

// src: PC_PDB_2019 0x14000d7d0, intrusive ownership policy
template<class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* object)
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&object->uiRefCount));
    }

    static void Release(T* object)
    {
        delete object;
    }
};

template<>
inline void BSTSmartPointerIntrusiveRefCount<BSPathingRequest>::Release(BSPathingRequest* object)
{
    object->Delete(1);
}

template<>
inline void BSTSmartPointerIntrusiveRefCount<BSActorPathingMessageQueue>::Release(BSActorPathingMessageQueue* object)
{
    BSActorPathingMessageQueue_scalar_deleting_dtor(object, 1);
}

template<>
inline void BSTSmartPointerIntrusiveRefCount<BSPathingSolution>::Release(BSPathingSolution* object)
{
    object->~BSPathingSolution();
    MemoryManager::Instance().Deallocate(object, false);
}

// src: PC_PDB_2019 0x14000d7d0
template<class T, template<class> class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(nullptr) {}
    explicit BSTSmartPointer(T* object) : pPtr(object) {}
    void Release()
    {
        if (pPtr && pPtr->DecRef() == 0)
            RefCount<T>::Release(pPtr);
    }

    const BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        return operator=(other.pPtr);
    }

    BSTSmartPointer& operator=(T* object)
    {
        if (pPtr != object)
        {
            T* previous = pPtr;
            if (object)
                RefCount<T>::Acquire(object);
            pPtr = object;
            if (previous && previous->DecRef() == 0)
                RefCount<T>::Release(previous);
        }
        return *this;
    }

    T* get() const { return pPtr; }

    void Attach(T* object)
    {
        if (object)
        {
            RefCount<T>::Acquire(object);
            pPtr = object;
        }
    }

    void Release(T* object)
    {
        if (object && object->DecRef() == 0)
            RefCount<T>::Release(pPtr);
    }

    void Reset(T* previous)
    {
        pPtr = nullptr;
        if (reinterpret_cast<uintptr_t>(previous) > 0 && previous->DecRef() == 0)
            RefCount<T>::Release(previous);
    }

private:
    T* pPtr;
};

template<>
inline void BSTSmartPointer<BSPathingSolution>::Release()
{
    if (pPtr && pPtr->DecRef() == 0)
    {
        BSPathingSolution* solution = pPtr;
        solution->~BSPathingSolution();
        MemoryManager::Instance().Deallocate(solution, false);
    }
}

template<>
const BSTSmartPointer<BSPathingSolution>& BSTSmartPointer<BSPathingSolution>::operator=(
    const BSTSmartPointer<BSPathingSolution>& other);

// src: PC_PDB_2019 0x1424a4430, message carries the result of a request
class BSActorPathingMessage
{
public:
    enum Result
    {
        kSuccess
    };

    BSActorPathingMessage();
    ~BSActorPathingMessage() throw();

    Result result;
    BSTSmartPointer<BSPathingRequest> spRequest;
    BSTSmartPointer<BSPathingSolution> spSolution;
};

// src: PC_PDB_2019 0x141b10830
namespace BSCRC32
{
    void GenerateCRC(unsigned int& crc, uint64_t key, unsigned int seed);
}

// src: reasoned name, retains a read lock for a scoped lookup
class PathMapReadGuard
{
public:
    explicit PathMapReadGuard(BSReadWriteLock* lock) : lock(lock)
    {
        lock->LockForRead();
    }

    ~PathMapReadGuard()
    {
        if (lock)
            lock->UnlockRead();
    }

private:
    BSReadWriteLock* lock;
};

// src: PC_PDB_2019 0x1411def60
class CombatPathManager : public BSTSingletonSDM<CombatPathManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    struct QueuedPathData
    {
        explicit QueuedPathData(BSPathingSolution*& solution) : spSolution(solution = nullptr) {}

        BSTSmartPointer<BSActorPathingMessageQueue> spQueue;
        BSTSmartPointer<BSPathingRequest> spRequest;
        BSTSmartPointer<BSPathingSolution> spSolution;
    };

    CombatPath::STATE UpdatePath(const CombatPath* apPath);

protected:
    void SetPathData(const CombatPath* path, const QueuedPathData& pathData) throw(); // Q14: Path publication is nonthrowing.

private:
    // src: PC_PDB_2019 0x1411e01b0, scatter table entry and collision link
    struct PathEntry
    {
        const CombatPath* key;
        QueuedPathData value;
        PathEntry* next;
    };

    // src: reasoned names, scatter table storage and lookup
    struct PathTable
    {
        const PathEntry* Find(const CombatPath* path, unsigned int hash) const
        {
            const PathEntry* match = nullptr;
            if (entries)
            {
                const PathEntry* entry = &entries[hash & (capacity - 1)];
                if (entry && entry->next)
                {
                    do
                    {
                        if (entry->key == path)
                        {
                            match = entry;
                            break;
                        }
                        entry = entry->next;
                    } while (entry && entry != sentinel);
                }
            }
            return match;
        }

        bool GetAt(const CombatPath* path, QueuedPathData& value, BSPathingSolution*& solution) const
        {
            unsigned int hash;
            BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(path), 0);
            const PathEntry* entry = Find(path, hash);
            bool found = entry != nullptr;
            if (found)
            {
                value.spQueue.Attach(entry->value.spQueue.get());
                value.spRequest.Attach(entry->value.spRequest.get());
                value.spSolution = entry->value.spSolution;
                solution = value.spSolution.get();
            }
            return found;
        }

        uint64_t tableState;
        unsigned int minimumCapacity;
        unsigned int capacity;
        unsigned int freeCount;
        unsigned int freeOffset;
        const PathEntry* sentinel;
        uint64_t allocatorState;
        PathEntry* entries;
    };

    PathTable PathMap;
    BSReadWriteLock Lock;


};

// src: PC_PDB_2019 0x1411def60
CombatPath::STATE CombatPathManager::UpdatePath(const CombatPath* apPath)
{
    CombatPath::STATE state = CombatPath::kPathUnavailable;
    BSPathingSolution* solution;
    QueuedPathData pathData(solution);
    // Q14: The lookup lock and the message queue occupy disjoint phases.
    union
    {
        BSReadWriteLock* readLock;
        BSActorPathingMessageQueue* queue;
    };
    readLock = &Lock;
    readLock->LockForRead();
    bool found = PathMap.GetAt(apPath, pathData, solution);
    if (readLock)
        readLock->UnlockRead();

    if (found)
    {
        if (solution)
        {
            state = CombatPath::kPathReady;
        }
        else if ((queue = pathData.spQueue.get()) != nullptr)
        {
            state = CombatPath::kPathPending;
            BSActorPathingMessage pathMsg;
            if (queue->TryPop(pathMsg))
            {
                pathData.spQueue.Reset(queue);
                if (pathMsg.result == BSActorPathingMessage::kSuccess)
                {
                    pathData.spSolution.Attach(pathMsg.spSolution.get());
                    state = CombatPath::kPathReady;
                }
                else
                {
                    state = CombatPath::kPathUnavailable;
                }
                SetPathData(apPath, pathData);
                solution = pathData.spSolution.get();
            }
        }
    }
    pathData.spSolution.Release(solution);
    pathData.spRequest.Release();
    pathData.spQueue.Release();
    return state;
}
}   // namespace ns_CombatPathManager_UpdatePath
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")

// @f4 0x1411df200
namespace ns_CombatPathManager_SetPathData {
// src: PC_PDB_2019 0x1411df200
class BSReadWriteLock {};

extern "C" {
    void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);
    void BSReadWriteLock_UnlockWrite(BSReadWriteLock* lock);
    void BSCRC32_GenerateCRC_uint64(unsigned int* out, uint64_t val, unsigned int seed);
    bool BSTScatterTableKernel_SetAt_CombatPath_CombatPathManager_QueuedPathData_NoOpPreviousValueFunctor(void* table, void* entries, unsigned int hash, const void* key, const void* value, void* functor);
    void BSTScatterTableBase_Rehash_CombatPath(void* table);
}

template<class T>
struct WritePolicy {
    static void Lock(T& lock) { BSReadWriteLock_LockForWrite(&lock); }
    static void Unlock(T& lock) { BSReadWriteLock_UnlockWrite(&lock); }
};

class CombatPath;

class CombatPathManager {
public:
    struct QueuedPathData;

    struct Table {
        struct NoOpPreviousValueFunctor {};
        char pad00[0x20];
        void* entries;
    };

    char pad00[0x10];
    Table paths;
    BSReadWriteLock lock;

    void SetPathData(const CombatPath* apPath, const QueuedPathData& arPathData);
};

void CombatPathManager::SetPathData(const CombatPath* apPath, const QueuedPathData& arPathData) {
    uint64_t key = (uint64_t)apPath;
    BSAutoLock<BSReadWriteLock, WritePolicy> guard(lock);

    Table* table = &paths;
    unsigned int hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);

    unsigned int savedHash = hash;
    Table::NoOpPreviousValueFunctor previous;

    while (!BSTScatterTableKernel_SetAt_CombatPath_CombatPathManager_QueuedPathData_NoOpPreviousValueFunctor(table, table->entries, savedHash, &apPath, &arPathData, &previous)) {
        BSTScatterTableBase_Rehash_CombatPath(table);
    }
}
}   // namespace ns_CombatPathManager_SetPathData

// @f4 0x1411df2c0
namespace ns_CombatPathManager_GetPathData {
// Reader/writer lock: owning writer thread id, then the reader count.
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockValue;

    void BSReadWriteLock_LockForRead();
    void BSReadWriteLock_UnlockRead();
};

// Holds a read lock until Unlock is called.
struct ReadLockScope {
    ReadWriteLock* lock;

    ReadLockScope(ReadWriteLock* target) : lock(target) { lock->BSReadWriteLock_LockForRead(); }
    void Unlock() {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }
};

struct Value;

struct LookupMap {
    bool BSTScatterTableBase_GetAtImpl_CombatPath(const uint64_t& key, Value& out);
};

struct LockedMapOwner {
    uint64_t unk00;
    uint64_t unk08;
    LookupMap map;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    ReadWriteLock lock;

    bool CombatPathManager_GetPathData(uint64_t key, Value& out);
};

bool LockedMapOwner::CombatPathManager_GetPathData(uint64_t key, Value& out) {
    ReadLockScope scope(&lock);
    bool found = map.BSTScatterTableBase_GetAtImpl_CombatPath(key, out);
    scope.Unlock();
    return found;
}
}   // namespace ns_CombatPathManager_GetPathData

// @f4 0x1411df330
namespace ns_CombatAnimatedPath_ctor {
extern "C" void CombatPath_ctor(void* self, void* a2, void* a3);
extern "C" void* CombatAnimatedPath_vftable;

struct CombatAnimatedPath {
    void* vtable;
    uint64_t unk08[7];
    uint32_t unk40;
    uint32_t unk44;
    uint32_t unk48;
};

extern "C" CombatAnimatedPath* CombatAnimatedPath_ctor(CombatAnimatedPath* self, void* a2, uint32_t* a3, void* a4)
{
    CombatPath_ctor(self, a2, a4);
    self->vtable = &CombatAnimatedPath_vftable;
    self->unk40 = a3[0];
    self->unk44 = a3[1];
    self->unk48 = a3[2];
    return self;
}
}   // namespace ns_CombatAnimatedPath_ctor

// @f4 0x1411df380
namespace ns_CombatAnimatedPath_Update {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8(__int64);
};
struct vc1 {
    virtual void s0();
    virtual __int64 s1();
};
struct vc2 {
    virtual void s0();
    virtual __int64 s1();
};

extern unsigned char real_bf800000[];
__int64 BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(__int64, __int64);
__int64 Actor_IsMovementAnimationDriven(__int64);
__int64 CombatPath_StopMoving(__int64, float);
void CombatEventSource_NotifyInternal_CombatPathStateChangeEvent(__int64, __int64);

__int64 CombatAnimatedPath_Update(__int64 a0)
{
    struct { __int64 q[12]; } lframe;
    unsigned int v1008;
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    int v_lh0;
    unsigned __int64 v1016;
    unsigned int v1025;
    float v1026;
    __int64 v1027;
    unsigned int v1040;
    unsigned int v1041;
    __int64 v1042;
    __int64 v1043;
    int v_lh1;
    __int64 v1056;
    __int64 v1057;
    unsigned int v1058;
    unsigned int v1059;
    unsigned int v1060;
    __int64 v1061;
    __int64 v1062;
    __int64 v1063;
    unsigned int v1076;
    __int64 v1077;
    __int64 v1078;
    __int64 v1079;
    __int64 v1080;
    unsigned int v1094;
    __int64 v1095;
    __int64 v1096;
    int v_lh2;
    unsigned int v1109;
    unsigned int v1110;
    unsigned int v1111;
    __int64 v1125;
    unsigned int v1126;
    __int64 v1128;
    __int64 v1141;
    unsigned int v1143;
    __int64 v1144;
    unsigned char t11;
    unsigned char t25;
    __int64 t29;
    unsigned int t31;
    __int64 t35;
    unsigned int t37;
    v1008 = (unsigned int)(*(int*)((char*)((__int64)(a0)) + 16));
    v1009 = (__int64)((__int64)(a0));
    v1010 = (__int64)((__int64)&lframe);
    v1011 = (__int64)((__int64)&v_lh0);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)((__int64)0);
    v_lh0 = (int)(v1008);
    v1016 = (__int64)BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange((__int64)(v1011), (__int64)(v1010));
    v1025 = (unsigned int)((int)(-1));
    if ((int)*(int*)((char*)(v1009) + 20) == (int)0) {
        v1026 = (float)((float)(*(float*)real_bf800000));
        v1027 = (__int64)(v1009);
        v1016 = (__int64)CombatPath_StopMoving((__int64)(v1027), (float)(v1026));
        v1040 = (unsigned int)(*(int*)((char*)(v1009) + 20));
        if (v1040 == (unsigned int)2) goto LCopy;
        v1041 = (unsigned int)(*(int*)((char*)(v1009) + 16));
        v1042 = (__int64)((__int64)&lframe + (__int64)16);
        v1043 = (__int64)((__int64)&v_lh1);
        *(int*)((char*)(v1009) + 20) = (int)((int)2);
        *(int*)((char*)(v1009) + 32) = (int)((int)(-8388609));
        *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)((__int64)0);
        v_lh1 = (int)(v1041);
        v1016 = (__int64)BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange((__int64)(v1043), (__int64)(v1042));
        v1056 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 16));
        if (v1056 == (__int64)0) goto LCopy;
        v1057 = (__int64)(*(__int64*)((char*)(v1056) + 808));
        if (v1057 == (__int64)0) goto LocalL;
        v1058 = (unsigned int)(*(int*)((char*)(v1009) + 56));
        v1059 = (unsigned int)(v1058 >> (unsigned char)4);
        t11 = (unsigned char)((unsigned char)(v1059) & (unsigned char)1);
        if (t11 != (unsigned char)0) goto LocalL;
        v1060 = (unsigned int)(*(int*)((char*)(v1009) + 20));
        *(__int64*)((char*)((__int64)&lframe) + 48) = (__int64)(v1056);
        *(__int64*)((char*)((__int64)&lframe) + 56) = (__int64)(v1009);
        *(int*)((char*)((__int64)&lframe) + 64) = (int)(v1040);
        v1061 = (__int64)((__int64)&lframe + (__int64)48);
        *(int*)((char*)((__int64)&lframe) + 68) = (int)(v1060);
    } else {
        v1062 = (__int64)(*(__int64*)((char*)((__int64)&lframe)));
        if (v1062 == (__int64)0) goto L1411df53a;
        v1063 = (__int64)(v1062);
        v1016 = (__int64)Actor_IsMovementAnimationDriven((__int64)(v1063));
        if ((unsigned char)(v1016) != (unsigned char)0) goto LType;
        v1076 = (unsigned int)(*(int*)((char*)(v1009) + 20));
        if (v1076 == (unsigned int)5) goto LType;
        v1077 = (__int64)(*(__int64*)((char*)(v1009) + 48));
        *(int*)((char*)(v1009) + 20) = (int)((int)5);
        if (v1077 != (__int64)0) {
            do {
                v1078 = (__int64)(*(__int64*)((char*)(v1077)));
                v1079 = (__int64)(*(__int64*)((char*)(v1077) + 16));
                v1080 = (__int64)(v1009);
                ((vc0*)(v1077))->s8((__int64)(v1080));
                v1077 = (__int64)(v1079);
            } while (v1079 != (__int64)0);
        }
        v1094 = (unsigned int)(*(int*)((char*)(v1009) + 16));
        v1095 = (__int64)((__int64)&lframe + (__int64)32);
        v1096 = (__int64)((__int64)&v_lh2);
        v_lh2 = (int)(v1094);
        *(__int64*)((char*)((__int64)&lframe) + 32) = (__int64)((__int64)0);
        v1016 = (__int64)BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange((__int64)(v1096), (__int64)(v1095));
        v1056 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 32));
        if (v1056 == (__int64)0) goto LType;
        v1057 = (__int64)(*(__int64*)((char*)(v1056) + 808));
        if (v1057 == (__int64)0) goto LocalL;
        v1109 = (unsigned int)(*(int*)((char*)(v1009) + 56));
        v1110 = (unsigned int)(v1109 >> (unsigned char)4);
        t25 = (unsigned char)((unsigned char)(v1110) & (unsigned char)1);
        if (t25 != (unsigned char)0) goto LocalL;
        v1111 = (unsigned int)(*(int*)((char*)(v1009) + 20));
        *(__int64*)((char*)((__int64)&lframe) + 72) = (__int64)(v1056);
        *(__int64*)((char*)((__int64)&lframe) + 80) = (__int64)(v1009);
        *(int*)((char*)((__int64)&lframe) + 88) = (int)(v1076);
        v1061 = (__int64)((__int64)&lframe + (__int64)72);
        *(int*)((char*)((__int64)&lframe) + 92) = (int)(v1111);
    }
    CombatEventSource_NotifyInternal_CombatPathStateChangeEvent((__int64)(v1057), (__int64)(v1061));
    LocalL:;
    v1125 = (__int64)(v1056 + (__int64)32);
    v1126 = (unsigned int)(v1025);
    t29 = (__int64)((__int64)&*(int*)((char*)(v1125) + 8));
    v1016 = (unsigned int)_InterlockedDecrement((long*)(t29));
    t31 = (unsigned int)((unsigned int)(v1016) & (unsigned int)1023);
    if (t31 == (unsigned int)0) {
        v1128 = (__int64)(*(__int64*)((char*)(v1125)));
        v1016 = (__int64)((vc1*)(v1125))->s1();
    }
    LCopy:;
    v1062 = (__int64)(*(__int64*)((char*)((__int64)&lframe)));
    LType:;
    if (v1062 != (__int64)0) {
        v1141 = (__int64)(v1062 + (__int64)32);
        t35 = (__int64)((__int64)&*(int*)((char*)(v1141) + 8));
        v1143 = (int)_InterlockedDecrement((long*)(t35));
        t37 = (unsigned int)(v1143 & (unsigned int)1023);
        if (t37 == (unsigned int)0) {
            v1144 = (__int64)(*(__int64*)((char*)(v1141)));
            v1016 = (__int64)((vc2*)(v1141))->s1();
        }
    }
    L1411df53a:;
    return (__int64)(v1016);
}
}   // namespace ns_CombatAnimatedPath_Update

// @f4 0x1411df680
namespace ns_CombatAnimatedPath_SaveGame {
struct CombatAnimatedPath;

struct PathSaveBuffer
{
    void* vtable;
    uint8_t* bytes;
    uint32_t capacity;
    uint32_t length;

    void WritePosition(float x, float y, float z);
};

void BGSSaveGameBuffer_ExpandBuffer(PathSaveBuffer* buffer, uint32_t requiredCapacity);
void CombatPath_SaveGame(CombatAnimatedPath* path, PathSaveBuffer* buffer);

inline void PathSaveBuffer::WritePosition(float x, float y, float z)
{
    const uint32_t end = length + 3 * sizeof(float);
    if (end > capacity)
        BGSSaveGameBuffer_ExpandBuffer(this, end);

    float* position = reinterpret_cast<float*>(bytes + length);
    position[0] = x;
    position[1] = y;
    position[2] = z;
    length = end;
}

struct CombatAnimatedPath
{
    void* vtable;
    uint32_t referenceCount;
    uint32_t pathFlags;
    void* path;
    void* pathingRequest;
    void* movementController;
    void* animation;
    void* animationState;
    void* target;
    float positionX;
    float positionY;
    float positionZ;

    void SaveGame(PathSaveBuffer* buffer);
};

void CombatAnimatedPath::SaveGame(PathSaveBuffer* buffer)
{
    CombatPath_SaveGame(this, buffer);
    const float x = positionX;
    const float y = positionY;
    const float z = positionZ;
    buffer->WritePosition(x, y, z);
}
}   // namespace ns_CombatAnimatedPath_SaveGame

// @f4 0x1411df710
namespace ns_CombatAnimatedPath_LoadGame {
extern "C" void CombatPath_LoadGame(void* self);
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* dst, void* src, uint32_t size, uint32_t count);

extern "C" void CombatAnimatedPath_LoadGame(void* self, void* dst)
{
    CombatPath_LoadGame(self);
    BGSLoadGameBuffer_LoadDataEndian(dst, reinterpret_cast<uint8_t*>(self) + 0x40, 0xC, 4);
}
}   // namespace ns_CombatAnimatedPath_LoadGame

// @f4 0x1411df790
namespace ns_CombatPath_lambda_f5fbdbd8_operator_call {
struct Node
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node* a_node, Node* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef
{
    Node* node;
};

uint32_t CombatPath_lambda_f5fbdbd8_operator_call(NodeRef* a_this, Node* a_node)
{
    if ((a_node->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace ns_CombatPath_lambda_f5fbdbd8_operator_call

// @f4 0x1411df800
namespace ns_CombatPath_lambda_acc77f5c_operator_call {
struct Node
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node* a_node, Node* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef
{
    Node* node;
};

uint32_t CombatPath_lambda_acc77f5c_operator_call(NodeRef* a_this, Node* a_node)
{
    if ((a_node->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace ns_CombatPath_lambda_acc77f5c_operator_call

// @f4 0x1411df870
namespace ns_CombatPath_lambda_93a52d46_operator_call {
struct Node {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*PredFn)(Node*, Node*);
extern PredFn** CombatMathUtilities_pCheckIntersectionFunctionArray;

// src: reasoned name (evaluate node predicate via 2D dispatch table)
int CombatPath_lambda_93a52d46_operator_call(Node** a, Node* b) {
    if ((b->flags & 0x80) != 0) {
        Node* n = *a;
        if (CombatMathUtilities_pCheckIntersectionFunctionArray[b->type][n->type](b, n) != ((b->flags & 1) != 0)) {
            return false;
        }
    }
    return true;
}
}   // namespace ns_CombatPath_lambda_93a52d46_operator_call

// @f4 0x1411df8e0
namespace ns_CombatPath_lambda_46fd67cf_operator_call {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040(void* value);
};

int CombatPath_lambda_46fd67cf_operator_call(void* const& value, Object* object)
{
    object->unknown040(value);
    return 1;
}
}   // namespace ns_CombatPath_lambda_46fd67cf_operator_call

// @f4 0x1411df920
namespace ns_CombatPath_lambda_fedd8e83_operator_call {
// The value the caller wants forwarded.  src: reasoned name
struct Source
{
    void* m_pValue;   // 0x00
};

// The polymorphic target whose ninth virtual receives the value.
// src: reasoned name
struct Target
{
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void Method(void* value);   // slot 9
};

// src: reasoned name — forwards the source value to the target and reports
// success.
int32_t CombatPath_lambda_fedd8e83_operator_call(Source* source, Target* target)
{
    target->Method(source->m_pValue);
    return 1;
}
}   // namespace ns_CombatPath_lambda_fedd8e83_operator_call

// @f4 0x1411df960
namespace ns_CombatPath_lambda_5bf1a0fa_operator_call {
struct Caller
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030(void* value);
};

int CombatPath_lambda_5bf1a0fa_operator_call(void* const& value, Caller* source)
{
    source->unknown030(value);
    return 1;
}
}   // namespace ns_CombatPath_lambda_5bf1a0fa_operator_call

// @f4 0x1411df9a0
namespace ns_CombatPath_lambda_dbde230e_operator_call {
struct Callback
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038(void* value);
};

int CombatPath_lambda_dbde230e_operator_call(void* const& source, Callback* callback)
{
    callback->unknown038(source);
    return 1;
}
}   // namespace ns_CombatPath_lambda_dbde230e_operator_call

// @f4 0x1411df9e0
namespace ns_CombatPath_lambda_a03e4fea_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool CombatPath_lambda_a03e4fea_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_CombatPath_lambda_a03e4fea_operator_call

// @f4 0x1411dfa60
namespace ns_CombatPath_lambda_3d2f3ff2_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CombatPath_lambda_3d2f3ff2_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_CombatPath_lambda_3d2f3ff2_operator_call

// @f4 0x1411dfaf0
namespace ns_CombatPath_lambda_ec1db0d2_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CombatPath_lambda_ec1db0d2_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_CombatPath_lambda_ec1db0d2_operator_call

// @f4 0x1411dfb10
namespace ns_CombatPath_lambda_ec1db0d2_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool CombatPath_lambda_ec1db0d2_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_CombatPath_lambda_ec1db0d2_helper_func_cdecl

// @f4 0x1411dfb60
namespace ns_CombatPath_lambda_a1cd91e7_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatPath_lambda_a1cd91e7_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_CombatPath_lambda_a1cd91e7_operator_call

// @f4 0x1411dfbb0
namespace ns_CombatPath_lambda_a1cd91e7_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatPath_lambda_a1cd91e7_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_CombatPath_lambda_a1cd91e7_helper_func_cdecl

// @f4 0x1411dfc60
namespace ns_BSTArray_float_BSTArrayHeapAllocator_ctor_BSScrapArrayAllocator {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class ScrapHeap;

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase and BSTArrayBase::InitialReserve.
// src: f4decomp_symbols.json
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

// A BSTArray<float, BSScrapArrayAllocator>.  src: PC_PDB_2019 0x1411dfc60
class Unknown_Source {
public:
    const float* begin() const
    {
        const float* first = nullptr;
        if (base.size) {
            first = static_cast<const float*>(allocator.data);
        }
        return first;
    }
    const float* end() const
    {
        const float* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const float*>(allocator.data) + base.size;
        }
        return last;
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// A BSTArray<float> on the heap allocator.  src: PC_PDB_2019 0x1411dfc60
class Unknown {
public:
    // The copy constructor from a scrap array.  src: PC_PDB_2019 0x1411dfc60
    Unknown* BSTArray_float_BSTArrayHeapAllocator_ctor_BSScrapArrayAllocator(const Unknown_Source& aCopy);

    void InitialReserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(float));
    }

    void Add(const float& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(float));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<float*>(allocator.data) + index) float(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Unknown* Unknown::BSTArray_float_BSTArrayHeapAllocator_ctor_BSScrapArrayAllocator(const Unknown_Source& aCopy)
{
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&base);
    InitialReserve(aCopy.base.size);
    const float* item = aCopy.begin();
    const float* last = aCopy.end();
    for (; item != last; ++item) {
        Add(*item);
    }
    return this;
}
}   // namespace ns_BSTArray_float_BSTArrayHeapAllocator_ctor_BSScrapArrayAllocator

// @f4 0x1411dfd50
namespace ns_BSTArray_BSPathingGoal_BSTArrayHeapAllocator_ctor_BSScrapArrayAllocator {
void BSTArrayHeapAllocator_ctor(void* self) throw();
void BSTArrayBase_ctor(void* self) throw();
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

struct Entry { char data[0x50]; };

struct EntryArray
{
	uint64_t header;           // 0x00
	Entry* entries;  // 0x08
	uint32_t capacity;         // 0x10
	uint32_t pad;
	uint32_t size;             // 0x18

	Entry* begin() { return size == 0 ? 0 : entries; }
	Entry* end() { return size == 0 ? 0 : entries + size; }
};

class Copy
{
public:
	Copy* BSTArray_BSPathingGoal_BSTArrayHeapAllocator_ctor_BSScrapArrayAllocator(EntryArray* other);
	void BSTArray_BSPathingGoal_BSTArrayHeapAllocator_Add(Entry* e);

	BSTArrayHeapAllocator allocator;   // 0x00
	BSTArrayBase base;                 // 0x10
};

Copy* Copy::BSTArray_BSPathingGoal_BSTArrayHeapAllocator_ctor_BSScrapArrayAllocator(EntryArray* other)
{
	BSTArrayHeapAllocator_ctor(&allocator);
	BSTArrayBase_ctor(&base);
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
	BSTArrayBase_InitialReserve(&base, functor, other->size, 0x50);
	Entry* it = other->begin();
	Entry* last = other->end();
	for (; it != last; ++it)
		BSTArray_BSPathingGoal_BSTArrayHeapAllocator_Add(it);
	return this;
}
}   // namespace ns_BSTArray_BSPathingGoal_BSTArrayHeapAllocator_ctor_BSScrapArrayAllocator

// @f4 0x1411dfee0
namespace ns_BSCRC32_CRC_CombatPath {
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_CombatPath: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_CombatPath(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}
}   // namespace ns_BSCRC32_CRC_CombatPath

// @f4 0x1411dff00
namespace ns_BSCRC32_CRC_CombatPath_BSIntToType {
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_CombatPath_BSIntToType(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC_uint64(&value, *source, scale);
    return value;
}
}   // namespace ns_BSCRC32_CRC_CombatPath_BSIntToType

// @f4 0x1411dff20
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_CombatPath {
extern "C" {
void __fastcall CombatPathManager_QueuedPathData_dtor(void*);
}

struct RmEntry {
    uint64_t key;
    uint8_t val[24];
    RmEntry* next;
    __forceinline void DestroyEntry() {
        next = 0;
        CombatPathManager_QueuedPathData_dtor(val);
    }
};

struct RmScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    RmEntry* sentinel;

    // src: PC_PDB_2019 0x1411dff20
    bool BSTScatterTableKernel_ConditionalRemoveAt_CombatPath(RmEntry* entries, uint32_t hash, const uint64_t& key, void* matchFn);
};

bool RmScatterTable::BSTScatterTableKernel_ConditionalRemoveAt_CombatPath(RmEntry* entries, uint32_t hash, const uint64_t& key, void* matchFn) {
    (void)matchFn;
    bool removed = false;
    if (entries) {
        RmEntry* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            uint64_t k = key;
            RmEntry* prev = 0;
            do {
                if (cur->key == k) {
                    removed = true;
                    RmEntry* next = cur->next;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->DestroyEntry();
                    } else {
                        cur->DestroyEntry();
                        memcpy_s(cur, sizeof(RmEntry), next, sizeof(RmEntry));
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
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_CombatPath

// @f4 0x1411e0020
namespace ns_BSTArray_ConstructItems_CombatPathingLocationWeightedGoal_BSPathingLocation {
extern "C" void BSPathingLocation_ctor_2(void* self, void* src);
extern "C" void BSPathingLocation_dtor(void* self);

struct Cls {
    uint8_t unk00[0x30];
    float unk30;
    uint8_t unk34[4];
    float unk38;
};

extern "C" void BSTArray_ConstructItems_CombatPathingLocationWeightedGoal_BSPathingLocation(void* self, uint32_t index, uint32_t count, void* src, float a, float b)
{
    Cls* rbx = reinterpret_cast<Cls*>(
        reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(self)) + (static_cast<uint64_t>(index) << 6));
    if (count != 0) {
        uint64_t edi = count;
        do {
            if (rbx != nullptr) {
                BSPathingLocation_ctor_2(rbx, src);
                rbx->unk30 = a;
                rbx->unk38 = b;
            }
            rbx = reinterpret_cast<Cls*>(reinterpret_cast<uint8_t*>(rbx) + 0x40);
            --edi;
        } while (edi != 0);
    }
    BSPathingLocation_dtor(src);
}
}   // namespace ns_BSTArray_ConstructItems_CombatPathingLocationWeightedGoal_BSPathingLocation

// @f4 0x1411e00b0
namespace ns_CombatPath_ForEachPathController_lambda_46fd67cf {
class Node;

struct Container
{
    uint8_t field00[0x30];
    Node* head;
};

class Node
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40(void* arg);

    uint8_t field08[0x8];
    Node* next;
};

void CombatPath_ForEachPathController_lambda_46fd67cf(Container* container, void** arg)
{
    Node* current = container->head;
    if (current == 0)
        return;
    Node* next;
    do
    {
        next = current->next;
        current->unk40(*arg);
        current = next;
    } while (current != 0);
}
}   // namespace ns_CombatPath_ForEachPathController_lambda_46fd67cf

// @f4 0x1411e00f0
namespace ns_CombatPath_ForEachPathController_lambda_5bf1a0fa {
struct Event;
struct EventListener;

struct ListenerDispatch
{
    void* otherCallbacks[6];
    void (*notify)(EventListener* listener, Event* event);
};

struct EventListener
{
    ListenerDispatch* dispatch;
    EventListener* previous;
    EventListener* next;
};

struct EventSource
{
    char sourceState[0x30];
    EventListener* listeners;

    void CombatPath_ForEachPathController_lambda_5bf1a0fa(Event* const& event);
};

void EventSource::CombatPath_ForEachPathController_lambda_5bf1a0fa(Event* const& event)
{
    EventListener* listener = listeners;
    while (listener)
    {
        EventListener* next = listener->next;
        listener->dispatch->notify(listener, event);
        listener = next;
    }
}
}   // namespace ns_CombatPath_ForEachPathController_lambda_5bf1a0fa

// @f4 0x1411e0130
namespace ns_CombatPath_ForEachPathController_lambda_dbde230e {
class DispatchInterface_2a {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

void CombatPath_ForEachPathController_lambda_dbde230e(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    if (value61 == 0) {
        return;
    } else {
        uint64_t loopValue1 = value61;
        for (;;) {
            const uint64_t value321 = *reinterpret_cast<const uint64_t*>(loopValue1);
            const uint64_t value351 = *reinterpret_cast<const uint64_t*>(arg2);
            const uint64_t value381 = *reinterpret_cast<const uint64_t*>(loopValue1 + 0x10);
            reinterpret_cast<DispatchInterface_2a*>(loopValue1)->Invoke(value351);
            loopValue1 = value381;
            if (value381 != 0) {
                continue;
            } else {
                return;
            }
        }
    }
}
}   // namespace ns_CombatPath_ForEachPathController_lambda_dbde230e

// @f4 0x1411e0170
namespace ns_CombatPath_ForEachPathController_lambda_fedd8e83 {
// The owner's child list head lives at +0x30; each node has a vtable, a link at +0x10.  src: reasoned name
struct Node;

struct NodeVTable {
    void* pad000[0x48 / 8];
    void (*visit)(Node* node, void* value);  // +0x48
};

struct Node {
    NodeVTable* vtable;  // +0x00
    void* pad008;
    Node* next;          // +0x10
};

struct Owner {
    char pad000[0x30];
    Node* head;  // +0x30
};

// Visits every node of the owner's list with the value held by the argument.  src: reasoned name
void CombatPath_ForEachPathController_lambda_fedd8e83(Owner* self, void** value)
{
    Node* node = self->head;
    if (node != NULL) {
        do {
            Node* next = node->next;
            node->vtable->visit(node, *value);
            node = next;
        } while (node != NULL);
    }
}
}   // namespace ns_CombatPath_ForEachPathController_lambda_fedd8e83

// @f4 0x1411e01b0
namespace ns_BSTScatterTableKernel_GetAt_CombatPath {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct CombatPath;

namespace CombatPathManager
{
    struct QueuedPathData
    {
        uint8_t unknown000[0x18];
        QueuedPathData& operator=(const QueuedPathData& source);
    };
}

struct ScatterEntry
{
    const CombatPath* key;
    CombatPathManager::QueuedPathData value;
    ScatterEntry* next;
};

struct ScatterKernel
{
    uint8_t unknown000[4];
    uint32_t uiSize;
    uint8_t unknown008[8];
    ScatterEntry* pTerminator;
};

bool BSTScatterTableKernel_GetAt_CombatPath(const ScatterKernel* table, const ScatterEntry* entries, unsigned int hash, const CombatPath* const& key, CombatPathManager::QueuedPathData& value)
{
    const ScatterEntry* found = NULL;
    if (entries != NULL)
    {
        unsigned int index = (table->uiSize - 1) & hash;
        const ScatterEntry* entry = &entries[index];
        if (entry != NULL && entry->next != NULL)
        {
            const CombatPath* wanted = key;
            do
            {
                if (entry->key == wanted)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != table->pTerminator);
        }
    }

    bool matched = (found != NULL);
    if (matched)
        value = found->value;
    return matched;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_CombatPath

// @f4 0x1411e0330
namespace ns_BSTScatterTableBase_KillTable_CombatPath {
struct MapEntry
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct HashMap
{
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    MapEntry* buckets;
};

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void CombatPathManager_QueuedPathData_dtor(void* entry);
void MemoryManager_UpdateInitState(uint64_t* global, int* flag);
struct OwnedObject;
void MemoryManager_Deallocate(uint64_t* global, OwnedObject* block, int mode);

void BSTScatterTableBase_KillTable_CombatPath(HashMap* map, void (*callback)(MapEntry*, MapEntry*), bool freeBuckets)
{
    MapEntry* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            MapEntry* sub = (MapEntry*)((uint8_t*)entry + 8);
            do {
                --remaining;
                if (sub->unk18 != 0) {
                    callback(entry, sub);
                    sub->unk18 = 0;
                    CombatPathManager_QueuedPathData_dtor(sub);
                }
                entry = (MapEntry*)((uint8_t*)entry + 0x28);
                sub = (MapEntry*)((uint8_t*)sub + 0x28);
            } while (remaining != 0);
        }
        if (freeBuckets) {
            entry = map->buckets;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, (OwnedObject*)entry, false);
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_CombatPath

// @f4 0x1411e0410
namespace ns_CombatObjectT_Load_CombatPathController {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

RefCounted* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* apThis);

void CombatObjectT_Load_CombatPathController(void* apThis, RefCounted** apOut)
{
	RefCounted* pNew = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apThis);
	RefCounted* pOld = *apOut;
	if (pOld != pNew)
	{
		if (pNew)
			_InterlockedIncrement(&pNew->iRefCount);
		*apOut = pNew;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->DeleteThis();
	}
}
}   // namespace ns_CombatObjectT_Load_CombatPathController

// @f4 0x1411e0650
namespace ns_BSPathingStreamRead_Read_BSPathingGoal {
// src: reasoned name

void BSPathingGoal_Read(void*, void*);

bool BSPathingStreamRead_Read_BSPathingGoal(char* rcx, char* rdx)
{
    BSPathingGoal_Read(rdx, rcx);
    return 1;
}
}   // namespace ns_BSPathingStreamRead_Read_BSPathingGoal

// @f4 0x1411e0670
namespace ns_BSTScatterTableKernel_SetAt_CombatPath_CombatPathManager_QueuedPathData_NoOpPreviousValueFunctor {
struct Ref0 { volatile long refCount; };
struct Ref8 { void* vt; volatile long refCount; };
struct Ptr0 {
    Ref0* ptr;
    __forceinline Ptr0(const Ptr0& o) {
        ptr = o.ptr;
        if (o.ptr) { _InterlockedIncrement(&o.ptr->refCount); }
    }
};
struct Ptr8 {
    Ref8* ptr;
    __forceinline Ptr8(const Ptr8& o) {
        ptr = o.ptr;
        if (o.ptr) { _InterlockedIncrement(&o.ptr->refCount); }
    }
};
struct ScatterVal {
    Ptr0 p0;
    Ptr8 p1;
    Ptr0 p2;
    __forceinline ScatterVal(const ScatterVal& o) : p0(o.p0), p1(o.p1), p2(o.p2) {}
};
typedef uint64_t ScatterKey;
struct ScatterEntry {
    ScatterKey key;
    ScatterVal val;
    ScatterEntry* next;
    __forceinline ScatterEntry(ScatterKey k, const ScatterVal& v, ScatterEntry* n)
        : key(k), val(v), next(n) {}
};

extern "C" {
ScatterEntry* __fastcall BSTScatterTableKernel_GetNewEntry_CombatPath(void* table, ScatterEntry* entries);
void __fastcall BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
void __fastcall BSTScatterTableKernel_ConstructEntry_CombatPath(ScatterEntry* dst, ScatterEntry* next, const ScatterKey& key, const ScatterVal& val);
ScatterVal* __fastcall CombatPathManager_QueuedPathData_operator_assign(ScatterVal* dst, const ScatterVal& src);
}

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry* sentinel;

    // src: PC_PDB_2019 0x1411e0670
    bool SetAt(ScatterEntry* entries, uint32_t hash, const ScatterKey& key, const ScatterVal& val, void* functor);
};

bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const ScatterKey& key, const ScatterVal& val, void* functor) {
    (void)functor;
    bool inserted = false;
    if (entries) {
        ScatterEntry* slot = &entries[(capacity - 1) & hash];
        ScatterKey k = key;
        if (!slot->next) {
            new (slot) ScatterEntry(k, val, sentinel);
            --freeCount;
            inserted = true;
        } else {
            ScatterEntry* cur = slot;
            bool found = false;
            do {
                if (cur->key == k) {
                    CombatPathManager_QueuedPathData_operator_assign(&cur->val, val);
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                inserted = true;
            } else {
                ScatterEntry* spare = BSTScatterTableKernel_GetNewEntry_CombatPath(this, entries);
                if (spare) {
                    uint32_t homeHash;
                    BSCRC32_GenerateCRC_uint64(&homeHash, slot->key, 0);
                    ScatterEntry* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        BSTScatterTableKernel_ConstructEntry_CombatPath(spare, slot->next, key, val);
                        slot->next = spare;
                    } else {
                        ScatterEntry* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(ScatterEntry), slot, sizeof(ScatterEntry));
                        prev->next = spare;
                        BSTScatterTableKernel_ConstructEntry_CombatPath(slot, sentinel, key, val);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_CombatPath_CombatPathManager_QueuedPathData_NoOpPreviousValueFunctor

// @f4 0x1411e0810
namespace ns_BSTScatterTableBase_SetAtImpl_CombatPath_CombatPathManager_QueuedPathData_BSTScatterTableKernel {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_CombatPath(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_CombatPath_CombatPathManager_QueuedPathData_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_CombatPath_CombatPathManager_QueuedPathData_BSTScatterTableKernel(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_CombatPath_CombatPathManager_QueuedPathData_NoOpPreviousValueFunctor(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_CombatPath(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_CombatPath_CombatPathManager_QueuedPathData_BSTScatterTableKernel

// @f4 0x1411e08a0
namespace ns_BSPathingStreamWrite_Write_BSPathingGoal {
// src: reasoned name

void BSPathingGoal_Write(void*, void*);

bool BSPathingStreamWrite_Write_BSPathingGoal(char* rcx, char* rdx)
{
    BSPathingGoal_Write(rdx, rcx);
    return 1;
}
}   // namespace ns_BSPathingStreamWrite_Write_BSPathingGoal

// @f4 0x1411e08c0
namespace ns_AutoRegisterCombatObject_CombatAnimatedPath_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char AutoRegisterFactory_vftable_CombatAnimatedPath;
extern char AutoRegisterCombatObject_CombatAnimatedPath_vftable;
extern unsigned int CombatAnimatedPath_GetClassType_uiclassType;
extern unsigned int CombatAnimatedPath_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatAnimatedPath_ctor(Registrant* object)
{
    if ((CombatAnimatedPath_GetClassType_local_static_guard & 1) == 0) {
        CombatAnimatedPath_GetClassType_local_static_guard |= 1;
        CombatAnimatedPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatAnimatedPath");
    }
    unsigned int handle;
    unsigned int id = CombatAnimatedPath_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatAnimatedPath;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatAnimatedPath_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatAnimatedPath_ctor

// @f4 0x1411e09b0
namespace ns_AutoRegisterCreator_ctor_CombatAnimatedPath {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatAnimatedPath;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatAnimatedPath, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatAnimatedPath, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatAnimatedPath, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatAnimatedPath, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatAnimatedPath, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatAnimatedPath, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatAnimatedPath

// @f4 0x1411e0a00
namespace ns_AutoRegisterFactory_ctor_CombatAnimatedPath {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatAnimatedPath;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatAnimatedPath, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatAnimatedPath

// @f4 0x1411e0d80
namespace ns_CombatPathingLocationGoal_ctor_BSPathingLocation {
struct Object;

struct Object
{
	char pad00[0x30];
	float f30;
};

void BSPathingLocation_ctor_2();

Object* CombatPathingLocationGoal_ctor_BSPathingLocation(Object* apThis, void*, float afArg2)
{
	BSPathingLocation_ctor_2();
	apThis->f30 = afArg2;
	return apThis;
}
}   // namespace ns_CombatPathingLocationGoal_ctor_BSPathingLocation

// @f4 0x1411e0db0
namespace ns_CombatPathingLocationWeightedGoal_ctor_BSPathingLocation {
struct Object;

struct Object
{
	char pad00[0x30];
	float f30;
	char pad34[0x4];
	float f38;
};

void BSPathingLocation_ctor_2();

Object* CombatPathingLocationWeightedGoal_ctor_BSPathingLocation(Object* apThis, void*, float afArg2, float afArg3)
{
	BSPathingLocation_ctor_2();
	apThis->f30 = afArg2;
	apThis->f38 = afArg3;
	return apThis;
}
}   // namespace ns_CombatPathingLocationWeightedGoal_ctor_BSPathingLocation

// @f4 0x1411e0ee0
namespace ns_BSTScatterTableBase_dtor_CombatPath {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

// Returns the memory manager, initialising it on first use.
inline MemoryManager* GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct EntryData {
    uint8_t unk00[0x18];
    void* object;
};

struct Entry {
    uint64_t key;
    EntryData data;
};

void BSTScatterTableKernel_NoOpFunctor_CombatPath(Entry* entry, EntryData* data);
void CombatPathManager_QueuedPathData_dtor(EntryData* data);

struct EntryTable {
    void BSTScatterTableBase_dtor_CombatPath();

    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t capacity;
    uint64_t unk10;
    uint64_t unk18;
    Entry* entries;
};

// Releases every entry and frees the table.
void EntryTable::BSTScatterTableBase_dtor_CombatPath() {
    Entry* entry = entries;
    if (entry) {
        for (uint32_t remaining = count; remaining; ++entry) {
            --remaining;
            if (entry->data.object) {
                BSTScatterTableKernel_NoOpFunctor_CombatPath(entry, &entry->data);
                entry->data.object = 0;
                CombatPathManager_QueuedPathData_dtor(&entry->data);
            }
        }
        void* memory = entries;
        GetMemoryManager()->Deallocate(memory, false);
        count = 0;
        unk08 = 0;
        entries = 0;
        capacity = 0;
    } else {
        count = 0;
        unk08 = 0;
        capacity = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_CombatPath

// @f4 0x1411e1130
namespace ns_CombatAnimatedPath_dtor {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0xc];
	unsigned int u14;
};

extern void* CombatAnimatedPath_vftable[];
void CombatPath_Fail();
void CombatPath_dtor(Object*);

void CombatAnimatedPath_dtor(Object* apThis)
{
	apThis->pVtable = CombatAnimatedPath_vftable;
	if ((apThis->u14 - 1) <= 3)
	{
	CombatPath_Fail();
	}
	CombatPath_dtor(apThis);
}
}   // namespace ns_CombatAnimatedPath_dtor

// @f4 0x1411e1190
namespace ns_CombatPathManager_QueuedPathData_dtor {
extern "C" void BSPathingSolution_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void BSActorPathingMessageQueue_scalar_deleting_dtor(void* self, int flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct Cls {
    void* unk00;
    void* unk08;
    void* unk10;
};

struct RefCounted {
    volatile long refCount;
};

struct RefCounted8 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void CombatPathManager_QueuedPathData_dtor(Cls* self)
{
    void* rdi = self->unk10;
    if (rdi != nullptr) {
        if (_InterlockedDecrement(&reinterpret_cast<RefCounted*>(rdi)->refCount) == 0) {
            BSPathingSolution_dtor(rdi);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rdi, false);
        }
    }
    void* rcx = self->unk08;
    if (rcx != nullptr) {
        if (_InterlockedDecrement(&reinterpret_cast<RefCounted8*>(rcx)->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rcx);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rcx, 1);
        }
    }
    void* rcx2 = self->unk00;
    if (rcx2 != nullptr) {
        if (_InterlockedDecrement(&reinterpret_cast<RefCounted*>(rcx2)->refCount) == 0) {
            BSActorPathingMessageQueue_scalar_deleting_dtor(rcx2, 1);
        }
    }
}
}   // namespace ns_CombatPathManager_QueuedPathData_dtor

// @f4 0x1411e1230
namespace ns_BSTSmartPointer_operator_assign_CombatPath {
struct Shared
{
    void* BSActorPathingMessageQueue_scalar_deleting_dtor(uint32_t flags); // deleting destructor

    volatile long refCount; // 0x00
};

// A counted pointer whose target keeps its count at offset 0.
struct SharedPtr
{
    SharedPtr& BSTSmartPointer_operator_assign_CombatPath(const SharedPtr& other);

    Shared* object; // 0x00
};

// Assignment.
SharedPtr& SharedPtr::BSTSmartPointer_operator_assign_CombatPath(const SharedPtr& other)
{
    Shared* incoming = other.object;
    Shared* previous = object;
    if (incoming != previous)
    {
        if (incoming)
        {
            _InterlockedIncrement(&incoming->refCount);
        }
        object = incoming;
        if (previous && _InterlockedDecrement(&previous->refCount) == 0)
        {
            previous->BSActorPathingMessageQueue_scalar_deleting_dtor(1);
        }
    }
    return *this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_CombatPath

// @f4 0x1411e1270
namespace ns_NiPointer_CombatPathController_operator_assign {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_CombatPathController_operator_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_CombatPathController_operator_assign

// @f4 0x1411e12c0
namespace ns_CombatPathManager_QueuedPathData_operator_assign {
extern "C" void BSActorPathingMessageQueue_scalar_deleting_dtor(void* self, int a);
extern "C" void BSTSmartPointer_operator_assign_BSPathingSolution_BGSDeferredPathHelper(void* dst, void* src);

struct RefCounted {
    volatile long refCount;
};

struct RefCounted8 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Cls {
    RefCounted* unk00;
    RefCounted8* unk08;
    uint8_t unk10[0x10];
};

extern "C" Cls* CombatPathManager_QueuedPathData_operator_assign(Cls* self, Cls* other)
{
    RefCounted* rax = other->unk00;
    RefCounted* rcx = self->unk00;
    if (rax != rcx) {
        if (rax != nullptr) {
            _InterlockedIncrement(&rax->refCount);
        }
        self->unk00 = rax;
        if (rcx != nullptr) {
            if (_InterlockedDecrement(&rcx->refCount) == 0) {
                BSActorPathingMessageQueue_scalar_deleting_dtor(rcx, 1);
            }
        }
    }
    RefCounted8* rax2 = other->unk08;
    RefCounted8* rcx2 = self->unk08;
    if (rax2 != rcx2) {
        if (rax2 != nullptr) {
            _InterlockedIncrement(&rax2->refCount);
        }
        self->unk08 = rax2;
        if (rcx2 != nullptr) {
            if (_InterlockedDecrement(&rcx2->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(rcx2);
                reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rcx2, 1);
            }
        }
    }
    BSTSmartPointer_operator_assign_BSPathingSolution_BGSDeferredPathHelper(reinterpret_cast<uint8_t*>(self) + 0x10, reinterpret_cast<uint8_t*>(other) + 0x10);
    return self;
}
}   // namespace ns_CombatPathManager_QueuedPathData_operator_assign

// @f4 0x1411e1410
namespace ns_AutoRegisterCombatObject_CombatAnimatedPath_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCombatObject_CombatAnimatedPath_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCombatObject_CombatAnimatedPath_scalar_deleting_dtor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCombatObject_CombatAnimatedPath_scalar_deleting_dtor

// @f4 0x1411e1460
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatAnimatedPath {
class CombatObjectBase;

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
//   AutoRegisterCreator<CombatAnimatedPath, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatAnimatedPath_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatAnimatedPath

// @f4 0x1411e14b0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatAnimatedPath {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatAnimatedPath(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatAnimatedPath(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatAnimatedPath

// @f4 0x1411e1500
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatAnimatedPath {
class CombatObjectBase;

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
//   BSTDerivedCreator<CombatAnimatedPath, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatAnimatedPath_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatAnimatedPath

// @f4 0x1411e1550
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_CombatPath {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member8
{
	char data[0x18];
};

struct Object
{
	char pad00[0x8];
	Member8 k8;
	unsigned __int64 u20;
};
void CombatPathManager_QueuedPathData_dtor(void* apThis);

Object* BSTScatterTableEntry_scalar_deleting_dtor_CombatPath(Object* apThis, unsigned int auiFlags)
{
	apThis->u20 = 0;
	CombatPathManager_QueuedPathData_dtor(&apThis->k8);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_CombatPath

// @f4 0x1411e15c0
namespace ns_CombatAnimatedPath_scalar_deleting_dtor {
struct MemoryManager;

struct CombatAnimatedPath
{
    const void* dispatch;
    uint32_t referenceCount;
    uint32_t pathFlags;
    uint32_t requestId;
    uint32_t state;
};

extern const void* CombatAnimatedPath_vftable[];
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void CombatPath_Fail(CombatAnimatedPath* path);
void CombatPath_dtor(CombatAnimatedPath* path);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

CombatAnimatedPath* CombatAnimatedPath_scalar_deleting_dtor(CombatAnimatedPath* path, uint32_t deletionFlags)
{
    path->dispatch = CombatAnimatedPath_vftable;
    if (path->state - 1u <= 3u) {
        CombatPath_Fail(path);
    }
    CombatPath_dtor(path);
    if (deletionFlags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, path, false);
    }
    return path;
}
}   // namespace ns_CombatAnimatedPath_scalar_deleting_dtor

// @f4 0x1411e1650
namespace ns_CombatPathingRequestMultiGoal_AddGoal {
struct Localm58;
struct Object;

struct Localm58
{
	char pad00[0x30];
};

struct Member168_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x168];
	Member168_Object k168;
};

unsigned __int64 BSPathingLocation_ctor_2(void*);
void BSTArray_Add_CombatPathingLocationWeightedGoal(void*, unsigned __int64, float, float);

void CombatPathingRequestMultiGoal_AddGoal(Object* apThis, void*, float afArg2, float afArg3)
{
	Localm58 kLocalm58;
	unsigned __int64 r0 = BSPathingLocation_ctor_2(&kLocalm58);
	BSTArray_Add_CombatPathingLocationWeightedGoal(&apThis->k168, r0, afArg2, afArg3);
}
}   // namespace ns_CombatPathingRequestMultiGoal_AddGoal

// @f4 0x1411e16b0
namespace ns_BSTArray_AddUninitialized_CombatPathingLocationWeightedGoal {
struct CombatPathingLocationWeightedGoal;  // CombatPathingLocationWeightedGoal

// BSTArray<CombatPathingLocationWeightedGoal, BSTArrayHeapAllocator>
struct CombatPathingLocationWeightedGoalArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatPathingLocationWeightedGoalArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 64  /* sizeof(CombatPathingLocationWeightedGoal) */);
}
}   // namespace ns_BSTArray_AddUninitialized_CombatPathingLocationWeightedGoal

// @f4 0x1411e16f0
namespace ns_BSTScatterTableHeapAllocator_Allocate_CombatPath {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_CombatPath(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 40;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_CombatPath

// @f4 0x1411e1740
namespace ns_CombatAnimatedPath_BuildPath {
class CombatAnimatedPath;

bool CombatAnimatedPath_BuildPath(const CombatAnimatedPath*)
{
    return false;
}
}   // namespace ns_CombatAnimatedPath_BuildPath

// @f4 0x1411e1750
namespace ns_BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_Clear {
struct BSTTupleBGSWorldLocationFloat;  // BSTTuple<BGSWorldLocation,float>

// BSTArray<BSTTuple<BGSWorldLocation,float>, BSTArrayHeapAllocator>
struct BSTTupleBGSWorldLocationFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleBGSWorldLocationFloatArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_Clear

// @f4 0x1411e1780
namespace ns_CombatAnimatedPath_CloneRequest {
class CombatAnimatedPath;

int CombatAnimatedPath_CloneRequest(const CombatAnimatedPath*)
{
    return 0;
}
}   // namespace ns_CombatAnimatedPath_CloneRequest

// @f4 0x1411e1790
namespace ns_BSTArray_ConstructDefaultItems_BSPointerHandle_TESObjectREFR {
// An 8-byte item whose first word starts at zero.
struct Item {
    Item() : value(0) {}
    uint32_t value;
    uint32_t unk04;
};

struct ItemArray {
    Item* items;
};

// Constructs count items in place from index on.
void BSTArray_ConstructDefaultItems_BSPointerHandle(ItemArray* array, uint32_t index, uint32_t count) {
    Item* item = &array->items[index];
    for (uint32_t i = 0; i < count; ++i) {
        new (item) Item;
        ++item;
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_BSPointerHandle_TESObjectREFR

// @f4 0x1411e17c0
namespace ns_BSTArray_ConstructDefaultItems_BGSWorldLocation {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

// One 32-byte element of the table.
struct ResetEntry {
    float x;
    float y;
    float z;
    uint32_t field_0c;
    void* link;
    uint64_t field_18;
};

struct ResetTable {
    ResetEntry* entries;
};

// Resets a run of entries to the zero point and clears their links.
void BSTArray_ConstructDefaultItems_BGSWorldLocation(ResetTable* table, uint32_t index, uint32_t count)
{
    ResetEntry* entry = table->entries + index;
    for (uint32_t i = 0; i < count; ++i) {
        if (entry) {
            entry->x = NiPoint3_ZERO;
            entry->y = NiPoint3_ZERO_y;
            float z = NiPoint3_ZERO_z;
            entry->link = nullptr;
            entry->z = z;
        }
        ++entry;
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_BGSWorldLocation

// @f4 0x1411e1810
namespace ns_BSTScatterTableKernel_ConstructEntry_CombatPath {
// src: PDB 1.10.155
struct BSIntrusiveRefCounted {
    int32_t refCount;
};

// src: PDB 1.10.155
template <class T>
struct BSStrongPointer {
    T* pPtr;
};

// src: PDB 1.10.155 — has vtable, refCount at offset 8
struct BSPathingRequest {
    void* pVtbl;
    BSIntrusiveRefCounted refCounted;
};

// src: PDB 1.10.155
struct BSPathingSolution : BSIntrusiveRefCounted {
};

// src: PDB 1.10.155
struct QueuedPathData {
    BSStrongPointer<BSPathingRequest> spQueue;
    BSStrongPointer<BSPathingRequest> spRequest;
    BSStrongPointer<BSPathingSolution> spPath;
};

// src: PDB 1.10.155
struct BSTScatterTableEntry_CombatPath {
    const void* Key;
    QueuedPathData Value;
    void* pNext;
};

void BSTScatterTableKernel_ConstructEntry_CombatPath(
        BSTScatterTableEntry_CombatPath* apEntry,
        BSTScatterTableEntry_CombatPath* apNext,
        const void** aKey,
        const QueuedPathData* aValue)
{
    if (apEntry != nullptr) {
        apEntry->Key = *aKey;
        apEntry->Value.spQueue.pPtr = aValue->spQueue.pPtr;
        if (aValue->spQueue.pPtr != nullptr) {
            _InterlockedIncrement((long*)aValue->spQueue.pPtr);
        }
        apEntry->Value.spRequest.pPtr = aValue->spRequest.pPtr;
        BSPathingRequest* pPtr = aValue->spRequest.pPtr;
        if (pPtr != nullptr) {
            _InterlockedIncrement((long*)&pPtr->refCounted.refCount);
        }
        apEntry->Value.spPath.pPtr = aValue->spPath.pPtr;
        BSPathingSolution* v5 = aValue->spPath.pPtr;
        if (v5 != nullptr) {
            _InterlockedIncrement((long*)v5);
        }
        apEntry->pNext = apNext;
    }
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_CombatPath

// @f4 0x1411e1860
namespace ns_BSTDerivedCreator_CombatAnimatedPath_CombatObjectBase_Create {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

extern long NiRefObject_ms_uiObjects;

class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    virtual void DeleteThis();
    unsigned refCount;
};

class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

class CombatObjectSaveLoadManager;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
template<class T, class Manager, class Save, class Load>
class CombatObjectT : public CombatObjectBase {};
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {};

template<class T> class NiPointer {
    T* ptr;
public:
    NiPointer() : ptr(0) {}
};

class CombatPathController;

struct AITimer {
    float fStartTime;
    float fTargetTime;

    AITimer() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) {}
};

class CombatPath : public CombatObject {
    unsigned hActor;
    int eState;
    int eLastState;
    int eSpeed;
    AITimer RetryTimer;
    AITimer WaitTimer;
    NiPointer<CombatPathController> spPathController;
    int Flags;
public:
    CombatPath() : hActor(0), Flags(0) {}
};

class CombatAnimatedPath : public CombatPath {
    NiPoint3 Destination;
public:
    virtual ~CombatAnimatedPath();
};

template<class Base>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<class Derived, class Base>
// src: PC_PDB_2019 0x1411e1860
Base* BSTDerivedCreator<Derived, Base>::Create() const {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(Derived), 0, false);
    return new (storage) Derived;
}

template CombatObjectBase* BSTDerivedCreator<CombatAnimatedPath, CombatObjectBase>::Create() const;
}   // namespace ns_BSTDerivedCreator_CombatAnimatedPath_CombatObjectBase_Create

// @f4 0x1411e18f0
namespace ns_CombatAnimatedPath_CreateRequest {
class CombatAnimatedPath;

int CombatAnimatedPath_CreateRequest(const CombatAnimatedPath*)
{
    return 0;
}
}   // namespace ns_CombatAnimatedPath_CreateRequest

// @f4 0x1411e1900
namespace ns_BSTScatterTableHeapAllocator_Deallocate_CombatPath {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_CombatPath(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_CombatPath

// @f4 0x1411e1940
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_CombatAnimatedPath_CombatObjectBase_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_CombatAnimatedPath_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_CombatAnimatedPath_CombatObjectBase_Destroy
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1411e1960
namespace ns_BSTScatterTableKernel_DestructEntry_CombatPath {
struct Object;

struct Member8_Object
{
	char data[0x18];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	unsigned __int64 u20;
};

void CombatPathManager_QueuedPathData_dtor(void*);

void BSTScatterTableKernel_DestructEntry_CombatPath(Object* apThis)
{
	apThis->u20 = 0;
	CombatPathManager_QueuedPathData_dtor(&apThis->k8);
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_CombatPath

// @f4 0x1411e1980
namespace ns_BSTArray_DestructItems_BSTTuple_BGSWorldLocation {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_BSTTuple_BGSWorldLocation()
{
}
}   // namespace ns_BSTArray_DestructItems_BSTTuple_BGSWorldLocation

// @f4 0x1411e1990
namespace ns_CombatPathRequestAdapter_PathingRequestFly_GetAdaptedRequest {
void* CombatPathRequestAdapter_PathingRequestFly_GetAdaptedRequest(char** apThis)
{
	return *reinterpret_cast<void**>(*apThis + 0x168);
}
}   // namespace ns_CombatPathRequestAdapter_PathingRequestFly_GetAdaptedRequest

// @f4 0x1411e19a0
namespace ns_CombatPathRequestAdapter_PathingRequestFlyAction_GetAdaptedRequest {
void* CombatPathRequestAdapter_PathingRequestFlyAction_GetAdaptedRequest(char** apThis)
{
	return *reinterpret_cast<void**>(*apThis + 0x168);
}
}   // namespace ns_CombatPathRequestAdapter_PathingRequestFlyAction_GetAdaptedRequest

// @f4 0x1411e19b0
namespace ns_CombatPathRequestAdapter_PathingRequestFlyHover_GetAdaptedRequest {
void* CombatPathRequestAdapter_PathingRequestFlyHover_GetAdaptedRequest(char** apThis)
{
	return *reinterpret_cast<void**>(*apThis + 0x168);
}
}   // namespace ns_CombatPathRequestAdapter_PathingRequestFlyHover_GetAdaptedRequest

// @f4 0x1411e19c0
namespace ns_CombatPathRequestAdapter_PathingRequestFlyLand_GetAdaptedRequest {
void* CombatPathRequestAdapter_PathingRequestFlyLand_GetAdaptedRequest(char** apThis)
{
	return *reinterpret_cast<void**>(*apThis + 0x168);
}
}   // namespace ns_CombatPathRequestAdapter_PathingRequestFlyLand_GetAdaptedRequest

// @f4 0x1411e19d0
namespace ns_CombatPathRequestAdapter_PathingRequestFlyOrbit_GetAdaptedRequest {
void* CombatPathRequestAdapter_PathingRequestFlyOrbit_GetAdaptedRequest(char** apThis)
{
	return *reinterpret_cast<void**>(*apThis + 0x168);
}
}   // namespace ns_CombatPathRequestAdapter_PathingRequestFlyOrbit_GetAdaptedRequest

// @f4 0x1411e19e0
namespace ns_CombatPathingRequestAdapter_GetAdaptedRequest {
struct Obj {
    char m_pad_0x0[0x168];
    void* m_value;
};

void* CombatPathingRequestAdapter_GetAdaptedRequest(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathingRequestAdapter_GetAdaptedRequest

// @f4 0x1411e19f0
namespace ns_BSTHashMapBase_GetAt_CombatPath {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_CombatPath(void*);

void BSTHashMapBase_GetAt_CombatPath(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_CombatPath(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_CombatPath

// @f4 0x1411e1a00
namespace ns_BSTScatterTableKernel_GetAt_CombatPath_2 {
struct Entry
{
    void* key;
    uint8_t unknown008[0x18];
    Entry* next;
};

struct Table
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    void* endMarker;
};

struct KeyReference
{
    void* pointer;
};

Entry* BSTScatterTableKernel_GetAt_CombatPath_2(Table* table, Entry* buckets, uint32_t hash, KeyReference* key)
{
    Entry* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        Entry* entry = &buckets[bucket];
        if (entry != NULL && entry->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (entry->key == target)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != table->endMarker);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_CombatPath_2

// @f4 0x1411e1a60
namespace ns_BSTScatterTableBase_GetAtImpl_CombatPath {
class CombatPath;

void BSCRC32_GenerateCRC_uint64(uint32_t& crc, uint64_t data, uint32_t seed) throw();    // BSCRC32::GenerateCRC

struct QueuedPathData
{
    void* spQueue;      // 0x00
    void* spRequest;    // 0x08
    void* spPath;       // 0x10

    QueuedPathData& CombatPathManager_QueuedPathData_operator_assign(const QueuedPathData& other);     // operator=
};

struct Entry
{
    const CombatPath* key;          // 0x00
    QueuedPathData value;           // 0x08
    Entry* next;          // 0x20: null when the slot is empty
};

struct Table
{
    uint32_t pad00;
    uint32_t capacity;              // 0x04
    char pad08[0x8];
    Entry* sentinel;      // 0x10
    char pad18[0x8];
    Entry* entries;       // 0x20

    bool BSTScatterTableBase_GetAtImpl_CombatPath(const CombatPath* const& aKey, QueuedPathData& aValue) const;
};

// src: PC_PDB_2019 0x1411e1a60
bool Table::BSTScatterTableBase_GetAtImpl_CombatPath(const CombatPath* const& aKey, QueuedPathData& aValue) const
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(hash, (uint64_t)aKey, 0);
    Entry* result = 0;
    if (entries)
    {
        Entry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == aKey)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    bool found = result != 0;
    if (found)
        aValue.CombatPathManager_QueuedPathData_operator_assign(result->value);
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_CombatPath

// @f4 0x1411e1b10
namespace ns_BSTScatterTableKernel_GetNewEntry_CombatPath {
class ScatterTable
{
public:
    struct Entry
    {
        unsigned char unknown000[0x20];
        Entry* next;
    };

    Entry* BSTScatterTableKernel_GetNewEntry_CombatPath(Entry* entries);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
};

ScatterTable::Entry* ScatterTable::BSTScatterTableKernel_GetNewEntry_CombatPath(Entry* entries)
{
    Entry* entry = 0;
    if (freeCount != 0)
    {
        uint32_t mask = capacity - 1;
        do
        {
            freeIndex = (freeIndex - 1) & mask;
            Entry* candidate = &entries[freeIndex];
            if (candidate->next == 0)
                entry = candidate;
        } while (entry == 0);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_CombatPath

// @f4 0x1411e1b70
namespace ns_CombatAnimatedPath_GetObjectType {
extern uint32_t CombatAnimatedPath_GetClassType_local_static_guard, CombatAnimatedPath_GetClassType_uiclassType;
extern const char str_CombatAnimatedPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatAnimatedPath; caches the registered type ID.
uint32_t CombatAnimatedPath_GetObjectType() {
    if (!(CombatAnimatedPath_GetClassType_local_static_guard & 1)) {
        CombatAnimatedPath_GetClassType_local_static_guard |= 1;
        return CombatAnimatedPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatAnimatedPath);
    }
    return CombatAnimatedPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatAnimatedPath_GetObjectType

// @f4 0x1411e1bb0
namespace ns_CombatAnimatedPath_GetPathDestination_uint {
class CombatAnimatedPath;

int CombatAnimatedPath_GetPathDestination(const CombatAnimatedPath*)
{
    return 0;
}
}   // namespace ns_CombatAnimatedPath_GetPathDestination_uint

// @f4 0x1411e1bc0
namespace ns_CombatAnimatedPath_GetPathRequest {
class CombatAnimatedPath;

int CombatAnimatedPath_GetPathRequest(const CombatAnimatedPath*)
{
    return 0;
}
}   // namespace ns_CombatAnimatedPath_GetPathRequest

// @f4 0x1411e1bd0
namespace ns_CombatAnimatedPath_GetPathType {
extern uint32_t CombatAnimatedPath_GetClassType_local_static_guard, CombatAnimatedPath_GetClassType_uiclassType;
extern const char str_CombatAnimatedPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatAnimatedPath; caches the registered type ID.
uint32_t CombatAnimatedPath_GetPathType() {
    if (!(CombatAnimatedPath_GetClassType_local_static_guard & 1)) {
        CombatAnimatedPath_GetClassType_local_static_guard |= 1;
        return CombatAnimatedPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatAnimatedPath);
    }
    return CombatAnimatedPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatAnimatedPath_GetPathType

// @f4 0x1411e1c10
namespace ns_CombatAnimatedPath_GetPathingRequest {
class CombatAnimatedPath;

int CombatAnimatedPath_GetPathingRequest(const CombatAnimatedPath*)
{
    return 0;
}
}   // namespace ns_CombatAnimatedPath_GetPathingRequest

// @f4 0x1411e1c20
namespace ns_CombatPathRequest_CombatPathingRequestAdapter_GetRequest {
__int64 CombatPathRequest_CombatPathingRequestAdapter_GetRequest(const __int64* value)
{
    return *value;
}
}   // namespace ns_CombatPathRequest_CombatPathingRequestAdapter_GetRequest

// @f4 0x1411e1c30
namespace ns_CombatPathRequest_CombatPathingRequestMultiGoal_GetRequest {
__int64 CombatPathRequest_CombatPathingRequestMultiGoal_GetRequest(const __int64* value)
{
    return *value;
}
}   // namespace ns_CombatPathRequest_CombatPathingRequestMultiGoal_GetRequest

// @f4 0x1411e1c40
namespace ns_CombatAnimatedPath_GetRequest {
class CombatAnimatedPath;

int CombatAnimatedPath_GetRequest(const CombatAnimatedPath*)
{
    return 0;
}
}   // namespace ns_CombatAnimatedPath_GetRequest

// @f4 0x1411e1c50
namespace ns_CombatAnimatedPath_GetRequestType {
extern uint32_t CombatAnimatedPath_GetClassType_local_static_guard, CombatAnimatedPath_GetClassType_uiclassType;
extern const char str_CombatAnimatedPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatAnimatedPath; caches the registered type ID.
uint32_t CombatAnimatedPath_GetRequestType() {
    if (!(CombatAnimatedPath_GetClassType_local_static_guard & 1)) {
        CombatAnimatedPath_GetClassType_local_static_guard |= 1;
        return CombatAnimatedPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatAnimatedPath);
    }
    return CombatAnimatedPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatAnimatedPath_GetRequestType

// @f4 0x1411e1c90
namespace ns_BSTScatterTableDefaultHashPolicy_CombatPath_Hash {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_CombatPath_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_CombatPath_Hash

// @f4 0x1411e1e70
namespace ns_BSTScatterTableKernel_NoOpFunctor_CombatPath {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_CombatPath()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_CombatPath

// @f4 0x1411e1e80
namespace ns_CombatPathingRequestMultiGoal_QChosenGoal {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    long long unkc0;
    long long unkc8;
    long long unkd0;
    long long unkd8;
    long long unke0;
    long long unke8;
    long long unkf0;
    long long unkf8;
    long long unk100;
    long long unk108;
    long long unk110;
    long long unk118;
    long long unk120;
    long long unk128;
    long long unk130;
    long long unk138;
    long long unk140;
    long long unk148;
    long long unk150;
    long long unk158;
    long long unk160;
    long long unk168;
    long long unk170;
    long long unk178;
    long long unk180;
    long long unk188;
    long long unk190;
    unsigned int unk198;
};

unsigned int CombatPathingRequestMultiGoal_QChosenGoal(C* self)
{
    return self->unk198;
}
}   // namespace ns_CombatPathingRequestMultiGoal_QChosenGoal

// @f4 0x1411e1e90
namespace ns_BSTScatterTableDefaultKVStorage_QKey_CombatPath {
void* BSTScatterTableDefaultKVStorage_QKey_CombatPath(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QKey_CombatPath

// @f4 0x1411e1ea0
namespace ns_BSTScatterTableEntry_QKey_CombatPath {
void* BSTScatterTableEntry_QKey_CombatPath(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableEntry_QKey_CombatPath

// @f4 0x1411e1eb0
namespace ns_CombatPathController_QNextController {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* CombatPathController_QNextController(UnkObject* self) {
    return self->unk10;
}
}   // namespace ns_CombatPathController_QNextController

// @f4 0x1411e1ec0
namespace ns_CombatPath_QRequeuing {
// Object whose state value at offset 0x14 is queried; earlier fields are unknown.
struct Unk_Obj {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
};

// True when the state value at offset 0x14 equals 9.
bool CombatPath_QRequeuing(Unk_Obj* obj) {
    return obj->unk14 == 9;
}
}   // namespace ns_CombatPath_QRequeuing

// @f4 0x1411e1ed0
namespace ns_CombatPath_QRetrying {
// Stand-in for the class this predicate belongs to; only the field it tests is
// known, the preceding members are placeholders at their offsets.
class Unknown {
public:
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;

    bool CombatPath_QRetrying();
};

// True when the object's state field equals 3.
bool Unknown::CombatPath_QRetrying() {
    return unk14 == 3;
}
}   // namespace ns_CombatPath_QRetrying

// @f4 0x1411e1ee0
namespace ns_CombatPath_QStarted {
struct Self {
    void* f00;
    void* f08;
    int f10;
    int value;
};

// src: reasoned - true when the dword field at 0x14 is non-zero
bool CombatPath_QStarted(Self* self)
{
    return self->value != 0;
}
}   // namespace ns_CombatPath_QStarted

// @f4 0x1411e1ef0
namespace ns_BSTScatterTableKernel_QTerminatorAddr_CombatPath {
extern char BSTScatterTableKernel_deadbeef_CombatPath;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_CombatPath() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_CombatPath() const
{
    return &BSTScatterTableKernel_deadbeef_CombatPath;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_CombatPath

// @f4 0x1411e1f00
namespace ns_BSTScatterTableDefaultKVStorage_QValue_CombatPath {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_CombatPath(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_CombatPath

// @f4 0x1411e1f10
namespace ns_BSTScatterTableEntry_QValue_CombatPath {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_CombatPath(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_CombatPath

// @f4 0x1411e1f20
namespace ns_CombatAnimatedPath_QueueRequest {
class CombatAnimatedPath;

bool CombatAnimatedPath_QueueRequest(const CombatAnimatedPath*)
{
    return false;
}
}   // namespace ns_CombatAnimatedPath_QueueRequest

// @f4 0x1411e1f30
namespace ns_BSTScatterTableBase_Rehash_CombatPath {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_CombatPath
{
    unsigned __int64 key;
    void* value[3];
    Entry_BSTScatterTableBase_Rehash_CombatPath* next;
};

struct Table_BSTScatterTableBase_Rehash_CombatPath
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_CombatPath* entries;
};

void BSTScatterTableKernel_SetAt_CombatPath_CombatPathManager_QueuedPathData_BSTScatterTableHeapAllocator(Table_BSTScatterTableBase_Rehash_CombatPath* table, Entry_BSTScatterTableBase_Rehash_CombatPath* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_CombatPath* source);

void BSTScatterTableBase_Rehash_CombatPath(Table_BSTScatterTableBase_Rehash_CombatPath* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_CombatPath* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_CombatPath* entries = (Entry_BSTScatterTableBase_Rehash_CombatPath*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_CombatPath), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_CombatPath* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_uint64(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_CombatPath_CombatPathManager_QueuedPathData_BSTScatterTableHeapAllocator(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_CombatPath

// @f4 0x1411e2040
namespace ns_BSTHashMapBase_Remove_CombatPath {
// src: reasoned name for the bucket table behind HashTableOwner::table (no RTTI or string binds this address).
//
// A hash table whose bucket array holds the first node of every chain at a 0x28
// stride: the key at +0, the value at +8 and the next node pointer at +0x20.
struct HashTable {
    uint32_t field00;
    uint32_t capacity;
    uint32_t count;
    uint32_t field0C;
    void* chainEnd;
    void* field18;
    void* entries;
};

struct HashTableOwner {
    void* field00;
    HashTable table;
};

// One machine word of scratch: the hasher fills the low half with the bucket hash.
union HashWord {
    uint64_t word;
    uint32_t hash;
};

void BSCRC32_GenerateCRC_uint64(uint32_t& hash, uint64_t key, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_CombatPath(HashTable* table, void* entries, uint32_t hash, uint64_t* key, uint32_t* slot);

bool BSTHashMapBase_Remove_CombatPath(HashTableOwner* self, uint64_t* key)
{
    HashTable* table = &self->table;
    HashWord hashWord;
    BSCRC32_GenerateCRC_uint64(hashWord.hash, *key, 0);
    uint32_t slot;
    return BSTScatterTableKernel_ConditionalRemoveAt_CombatPath(table, table->entries, hashWord.hash, key, &slot);
}
}   // namespace ns_BSTHashMapBase_Remove_CombatPath

// @f4 0x1411e2090
namespace ns_BSTScatterTableKernel_Remove_CombatPath {
// Removes a key from the chain of its bucket in a scatter table, for callers that do not want the removed key and
// value back; returns whether the key was there.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

// A BSTScatterTable keyed by 32-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Pair
    {
        uint32_t key;
        uint64_t value;
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    // The last argument receives the removed key and value (this callee does not fill it).
    bool BSTScatterTableKernel_ConditionalRemoveAt_CombatPath(Entry* table, uint32_t hash, const uint32_t& key, Pair& removed);
    bool BSTScatterTableKernel_Remove_CombatPath(Entry* table, uint32_t hash, const uint32_t& key);
};

bool ScatterTable::BSTScatterTableKernel_Remove_CombatPath(Entry* table, uint32_t hash, const uint32_t& key)
{
    Pair removed;
    return BSTScatterTableKernel_ConditionalRemoveAt_CombatPath(table, hash, key, removed);
}
}   // namespace ns_BSTScatterTableKernel_Remove_CombatPath

// @f4 0x1411e20b0
namespace ns_BSTScatterTableBase_RemoveImpl_CombatPath {
struct HashMap
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_CombatPath(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_CombatPath(HashMap* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_CombatPath(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_CombatPath

// @f4 0x1411e2110
namespace ns_CombatPathRequest_CombatPathingRequestAdapter_SaveGame {
struct PathBuffer;
struct PathingStream;
struct PathRoot;
struct PathRootRef;

struct PathRootDispatch
{
    void (*destroy)(PathRoot* root, uint32_t flags);
};

struct PathRoot
{
    const PathRootDispatch* dispatchTable;
    volatile long references;
};

struct PathRootRef
{
    PathRoot* root;

    void Attach(const PathRootRef& source)
    {
        root = source.root;
        if (root)
            _InterlockedIncrement(&root->references);
    }

    void Release()
    {
        PathRoot* value = root;
        if (value && !_InterlockedDecrement(&value->references))
            value->dispatchTable->destroy(value, 1);
    }
};

struct PathingStreamDispatch
{
    void* priorSlots[12];
    void (*writeRoot)(PathingStream* stream, PathRootRef* root);
};

struct PathingStream
{
    const PathingStreamDispatch* dispatchTable;
    PathBuffer* buffer;
};


PathingStream* PathingStreamSaveGame_ctor(PathingStream* stream, PathBuffer* buffer);
void PathingStreamSaveGame_dtor(PathingStream* stream);

void CombatPathRequest_CombatPathingRequestAdapter_SaveGame(const PathRootRef& source, PathBuffer* buffer)
{
    PathingStream stream;
    PathingStreamSaveGame_ctor(&stream, buffer);
    PathRootRef root;
    root.Attach(source);
    stream.dispatchTable->writeRoot(&stream, &root);
    root.Release();
    PathingStreamSaveGame_dtor(&stream);
}
}   // namespace ns_CombatPathRequest_CombatPathingRequestAdapter_SaveGame

// @f4 0x1411e2170
namespace ns_CombatPathRequest_CombatPathingRequestMultiGoal_SaveGame {
struct RefCounted {
    virtual void* DeleteThis(uint32_t flags);
    long refCount;
};

struct Handler;

struct HandlerVtable {
    void* slots[12];
    void (*invoke)(Handler* handler, RefCounted** reference);
};

struct Handler {
    const HandlerVtable* vtable;
    uint8_t pad[8];
};

struct Holder {
    RefCounted* reference;
};

void PathingStreamSaveGame_ctor(Handler* handler);
void PathingStreamSaveGame_dtor(Handler* handler);

// Builds a handler and invokes it with a counted reference to the holder's object.
void CombatPathRequest_CombatPathingRequestMultiGoal_SaveGame(Holder* holder)
{
    Handler handler;
    PathingStreamSaveGame_ctor(&handler);
    RefCounted* reference = holder->reference;
    if (reference)
        _InterlockedIncrement(&reference->refCount);
    handler.vtable->invoke(&handler, &reference);
    RefCounted* object = reference;
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis(1);
    }
    PathingStreamSaveGame_dtor(&handler);
}
}   // namespace ns_CombatPathRequest_CombatPathingRequestMultiGoal_SaveGame

// @f4 0x1411e21f0
namespace ns_BSTScatterTableKernel_SetAt_CombatPath_CombatPathManager_QueuedPathData_BSTScatterTableHeapAllocator {
struct HashEntry
{
    uint64_t key;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_CombatPath(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts an entry into a chained scatter table, moving the resident entry when it is not in its home bucket.
bool BSTScatterTableKernel_SetAt_CombatPath_CombatPathManager_QueuedPathData_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_CombatPath(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_CombatPath_CombatPathManager_QueuedPathData_BSTScatterTableHeapAllocator

// @f4 0x1411e2340
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_CombatPath {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_CombatPath_CombatPathManager_QueuedPathData_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_CombatPath(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_CombatPath(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_CombatPath_CombatPathManager_QueuedPathData_NoOpPreviousValueFunctor(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_CombatPath(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_CombatPath

// @f4 0x1411e2470
namespace ns_BSTArray_SetSize_TESObjectREFR_float {
struct Elem {
    uint32_t first;
    uint32_t second;
    Elem() : first(0) {}
};

struct Array : BSTArrayHeapAllocator, BSTArrayBase {
    void clear() {
        if (data) {
            size = 0;
        }
    }

    // src: reasoned name
    bool __fastcall Resize(uint32_t a_newSize);
};

extern "C" {
    bool __fastcall BSTArrayHeapAllocator_Allocate(void* a_alloc, uint32_t a_cap, uint32_t a_elemSz);
    bool __fastcall BSTArrayHeapAllocator_Reallocate(void* a_alloc, uint32_t a_cap, uint32_t a_oldSize, uint32_t a_copyIdx, uint32_t a_zero, uint32_t a_elemSz);
}

static __forceinline void ConstructRange(Elem* a_start, uint32_t a_count) {
    if (a_count != 0) {
        size_t i = a_count;
        do {
            new (a_start) Elem();
            ++a_start;
        } while (--i);
    }
}

bool __fastcall Array::Resize(uint32_t a_newSize) {
    bool ok = true;
    if (a_newSize == 0) {
        clear();
    } else if (a_newSize == size) {
        ok = true;
    } else if (a_newSize > capacity) {
        if (capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(this, a_newSize, sizeof(Elem));
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(this, a_newSize, size, 0, 0, sizeof(Elem));
        }
        if (ok) {
            ConstructRange(reinterpret_cast<Elem*>(data) + size, a_newSize - size);
        }
    } else if (a_newSize >= size) {
        ConstructRange(reinterpret_cast<Elem*>(data) + size, a_newSize - size);
    }
    if (ok) {
        size = a_newSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_SetSize_TESObjectREFR_float

// @f4 0x1411e2560
namespace ns_BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_SetSize {
struct BSTTupleBGSWorldLocationFloat;  // BSTTuple<BGSWorldLocation,float>
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSTTuple<BGSWorldLocation,float>, BSTArrayHeapAllocator>
struct BSTTupleBGSWorldLocationFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void BSTArray_ConstructDefaultItems_BGSWorldLocation(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool BSTTupleBGSWorldLocationFloatArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 32  /* sizeof(BSTTuple<BGSWorldLocation,float>) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 32  /* sizeof(BSTTuple<BGSWorldLocation,float>) */);
        }
        if (result) {
            BSTArray_ConstructDefaultItems_BGSWorldLocation(size, newSize - size);
        }
    } else if (newSize >= size) {
        BSTArray_ConstructDefaultItems_BGSWorldLocation(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace ns_BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_SetSize

// @f4 0x1411e2640
namespace ns_CombatAnimatedPath_SetupDestination {
class CombatAnimatedPath;

void CombatAnimatedPath_SetupDestination(CombatAnimatedPath*)
{
}
}   // namespace ns_CombatAnimatedPath_SetupDestination

// @f4 0x1411e2650
namespace ns_CombatAnimatedPath_SetupRequest {
class CombatAnimatedPath;

void CombatAnimatedPath_SetupRequest(CombatAnimatedPath*)
{
}
}   // namespace ns_CombatAnimatedPath_SetupRequest

// @f4 0x1411e2760
namespace ns_CombatAnimatedPath_StartRequest {
class CombatAnimatedPath;

bool CombatAnimatedPath_StartRequest(const CombatAnimatedPath*)
{
    return false;
}
}   // namespace ns_CombatAnimatedPath_StartRequest

// @f4 0x1411e2770
namespace ns_CombatAnimatedPath_UpdateDestination {
class CombatAnimatedPath;

void CombatAnimatedPath_UpdateDestination(CombatAnimatedPath*)
{
}
}   // namespace ns_CombatAnimatedPath_UpdateDestination

// @f4 0x1411e2780
namespace ns_IMovementState_UpdatePathingRequest {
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
};


void IMovementState_UpdatePathingRequest(Object* apArg1)
{
    apArg1->vf25();
}
}   // namespace ns_IMovementState_UpdatePathingRequest

// @f4 0x1411e2790
namespace ns_BSTArray_float_BSScrapArrayAllocator_begin {
struct Object
{
    uint8_t unknown000[0x8];
    uint64_t unknown008;
    uint8_t unknown010[0x8];
    uint32_t unknown018;
};

uint64_t* BSTArray_float_BSScrapArrayAllocator_begin(Object* object, uint64_t* result)
{
    if (object->unknown018 == 0)
    {
        *result = 0;
    }
    else
    {
        *result = object->unknown008;
    }
    return result;
}
}   // namespace ns_BSTArray_float_BSScrapArrayAllocator_begin

// @f4 0x1411e27b0
namespace ns_BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_begin(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_begin

// @f4 0x1411e27d0
namespace ns_BSTArray_BSPathingGoal_BSScrapArrayAllocator_begin {
struct Object
{
    uint8_t unknown000[0x8];
    uint64_t unknown008;
    uint8_t unknown010[0x8];
    uint32_t unknown018;
};

uint64_t* BSTArray_BSPathingGoal_BSScrapArrayAllocator_begin(Object* object, uint64_t* result)
{
    if (object->unknown018 == 0)
    {
        *result = 0;
    }
    else
    {
        *result = object->unknown008;
    }
    return result;
}
}   // namespace ns_BSTArray_BSPathingGoal_BSScrapArrayAllocator_begin

// @f4 0x1411e27f0
namespace ns_BSTArray_float_BSScrapArrayAllocator_end {
struct Object
{
    uint8_t unknown000[0x8];
    uint32_t* entries;
    uint8_t unknown010[0x8];
    uint32_t count;

    uint32_t** BSTArray_float_BSScrapArrayAllocator_end(uint32_t** result);
};

uint32_t** Object::BSTArray_float_BSScrapArrayAllocator_end(uint32_t** result)
{
    if (count == 0)
    {
        *result = 0;
        return result;
    }
    *result = entries + count;
    return result;
}
}   // namespace ns_BSTArray_float_BSScrapArrayAllocator_end

// @f4 0x1411e2820
namespace ns_BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_end {
uint64_t BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_end(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if (!(value1 != 0)) {
        *reinterpret_cast<uint64_t*>(arg2) = 0;
        return arg2;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint64_t*>(arg2) = ((static_cast<uint64_t>(value1) << 5) + value2);
    return arg2;
}
}   // namespace ns_BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_end

// @f4 0x1411e2840
namespace ns_BSTArray_BSPathingGoal_BSScrapArrayAllocator_end {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	char pad10[0x8];
	unsigned int u18;
};

struct Arg1
{
	unsigned __int64 u0;
};

Arg1* BSTArray_BSPathingGoal_BSScrapArrayAllocator_end(Object* apThis, Arg1* apArg1)
{
	if (!apThis->u18)
	{
	apArg1->u0 = 0;
	return apArg1;
	}
	apArg1->u0 = (((unsigned __int64)apThis->u18 * 5) << 4) + apThis->u8;
	return apArg1;
}
}   // namespace ns_BSTArray_BSPathingGoal_BSScrapArrayAllocator_end

// @f4 0x142ac0150
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatPath {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatPath();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatPath() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatPath);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatPath

// @f4 0x142ac0180
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatPath {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatPath()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatPath

// @f4 0x142ac0190
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatPath {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatPath();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatPath()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatPath);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatPath

// @f4 0x142ac01a0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatPath {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatPath();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatPath()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatPath);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatPath

// @f4 0x142ac01b0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatPath {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatPath();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatPath()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatPath);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatPath

// @f4 0x142ac01c0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatPath {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatPath();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatPath()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatPath);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatPath

// @f4 0x142ac01d0
namespace ns_init_CombatEventT_CombatPathStateChangeEvent_uiEventID {
extern uint32_t CombatEvent_GenerateEventID_uiEventTypeCounter;
extern uint32_t CombatEventT_CombatPathStateChangeEvent_uiEventID;

void init_CombatEventT_CombatPathStateChangeEvent_uiEventID()
{
    uint32_t value = CombatEvent_GenerateEventID_uiEventTypeCounter;
    CombatEventT_CombatPathStateChangeEvent_uiEventID = value;
    CombatEvent_GenerateEventID_uiEventTypeCounter = value + 1;
}
}   // namespace ns_init_CombatEventT_CombatPathStateChangeEvent_uiEventID

// @f4 0x142ac01f0
namespace ns_init_DEG_15_CombatPath {
extern float DEG_1_CombatPath;
extern float real_41700000;
extern float DEG_15_CombatPath;

void init_DEG_15_CombatPath()
{
	DEG_15_CombatPath = real_41700000 * DEG_1_CombatPath;
}
}   // namespace ns_init_DEG_15_CombatPath

// @f4 0x142ac0210
namespace ns_init_DEG_1_CombatPath {
extern float DEG_TO_RAD_CombatPath;
extern float DEG_1_CombatPath;

void init_DEG_1_CombatPath()
{
    DEG_1_CombatPath = DEG_TO_RAD_CombatPath;
}
}   // namespace ns_init_DEG_1_CombatPath

// @f4 0x142ac0230
namespace ns_init_DEG_5_CombatPath {
extern float DEG_1_CombatPath;
extern float real_40a00000;
extern float DEG_5_CombatPath;

void init_DEG_5_CombatPath()
{
	DEG_5_CombatPath = real_40a00000 * DEG_1_CombatPath;
}
}   // namespace ns_init_DEG_5_CombatPath

// @f4 0x142ac0250
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatPath {
extern unsigned char EmptyIdentifierSC_CombatPath[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatPath()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatPath, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatPath

// @f4 0x142ac0260
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatPath {
extern float fHk2BSScaleSC_CombatPath;
extern float fBS2HkScaleSC_CombatPath;

float init_bhkConvert_fBS2HkScaleSC_CombatPath()
{
    fBS2HkScaleSC_CombatPath = 1.0f / fHk2BSScaleSC_CombatPath;
    return 1.0f / fHk2BSScaleSC_CombatPath;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatPath

// @f4 0x142ac0280
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatPath {
extern float DEG_15_CombatPath;
extern float fMaxAngleToConsiderForwardC_CombatPath;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatPath()
{
    fMaxAngleToConsiderForwardC_CombatPath = DEG_15_CombatPath;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatPath

// @f4 0x142ac02a0
namespace ns_init_Movement_Constants_fSmallAngleS_CombatPath {
extern float DEG_1_CombatPath;
extern float fSmallAngleS_CombatPath;

void init_Movement_Constants_fSmallAngleS_CombatPath()
{
    fSmallAngleS_CombatPath = DEG_1_CombatPath;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatPath

// @f4 0x142ac02c0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatPath {
extern float DEG_1_CombatPath;
extern float fSmallAngleSpeedS_CombatPath;

void init_Movement_Constants_fSmallAngleSpeedS_CombatPath()
{
    fSmallAngleSpeedS_CombatPath = DEG_1_CombatPath;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatPath

// @f4 0x142ac02e0
namespace ns_init_registerCombatAnimatedPath {
struct RuntimeRegistry;

extern RuntimeRegistry registerCombatAnimatedPath;
extern void AutoRegisterCombatObject_CombatAnimatedPath_ctor(RuntimeRegistry* registry);
extern void atexit_registerCombatAnimatedPath();
extern int atexit_atonexit(void (*cleanup)());

int init_registerCombatAnimatedPath() {
    AutoRegisterCombatObject_CombatAnimatedPath_ctor(&registerCombatAnimatedPath);
    return atexit_atonexit(atexit_registerCombatAnimatedPath);
}
}   // namespace ns_init_registerCombatAnimatedPath

// @f4 0x142ac0300
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatPath {
extern float fBS2HkScaleSC_CombatPath;
extern float vBS2HkScaleSC_CombatPath;
extern float vBS2HkScaleSC_m128_f32_1_CombatPath;
extern float vBS2HkScaleSC_m128_f32_2_CombatPath;

void init_bhkConvert_vBS2HkScaleSC_CombatPath()
{
	vBS2HkScaleSC_CombatPath = fBS2HkScaleSC_CombatPath;
	vBS2HkScaleSC_m128_f32_1_CombatPath = fBS2HkScaleSC_CombatPath;
	vBS2HkScaleSC_m128_f32_2_CombatPath = fBS2HkScaleSC_CombatPath;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatPath

// @f4 0x142ac0330
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatPath {
extern float fHk2BSScaleSC_CombatPath;
extern float vHk2BSScaleSC_CombatPath;
extern float vHk2BSScaleSC_m128_f32_1_CombatPath;
extern float vHk2BSScaleSC_m128_f32_2_CombatPath;

void init_bhkConvert_vHk2BSScaleSC_CombatPath()
{
	vHk2BSScaleSC_CombatPath = fHk2BSScaleSC_CombatPath;
	vHk2BSScaleSC_m128_f32_1_CombatPath = fHk2BSScaleSC_CombatPath;
	vHk2BSScaleSC_m128_f32_2_CombatPath = fHk2BSScaleSC_CombatPath;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatPath

// @f4 0x142bed790
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatPath {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatPath

// @f4 0x142bed7f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatPath {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatPath()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatPath

// @f4 0x142bed800
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatPath {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatPath()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatPath

// @f4 0x142bed810
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatPath {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatPath()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatPath

// @f4 0x142bed820
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatPath {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatPath()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatPath

// @f4 0x142bed830
namespace ns_atexit_registerCombatAnimatedPath {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatAnimatedPath;

void atexit_registerCombatAnimatedPath()
{
    registerCombatAnimatedPath = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatAnimatedPath
