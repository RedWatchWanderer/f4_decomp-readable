// Functions of game/ai/combat/CombatBehaviorRangedGun in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <new>
#include <float.h>
#include "BSTArray.h"
#include <windows.h>
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x140898020
namespace ns_CombatBehaviorContext_CombatBehaviorContextGun_GetContext {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

// src: reasoned name. One entry of a script frame: the data offset at +8.
struct ScriptFrameEntry {
    uint32_t unk00;   // 00
    uint32_t unk04;   // 04
    uint32_t offset;  // 08
    uint32_t unk0C;   // 0C
};

// src: reasoned name. A script frame: its data block, then a small array of entries (inline when the top bit of
// the capacity word is set).
struct ScriptFrame {
    char* data;                  // 00
    char unk08[8];               // 08
    uint32_t capacityAndFlag;    // 10
    uint32_t pad14;              // 14
    union {
        ScriptFrameEntry* heapEntries;    // 18
        ScriptFrameEntry inlineEntries[1];  // 18
    };
};

// src: reasoned name. The part of the state object that tracks the current frame and entry.
struct ThreadStateFrame {
    char unk000[0x128];
    ScriptFrame* frame;   // 128
    uint64_t index;       // 130
};

// src: reasoned name (one instance of a template). The address of the current entry's data in the current frame.
char* CombatBehaviorContext_CombatBehaviorContextGun_GetContext()
{
    ThreadStateFrame* state = reinterpret_cast<ThreadStateFrame*>(CombatBehaviorController_pCurrentThread);
    ScriptFrame* frame = state->frame;
    uint64_t index = state->index;
    ScriptFrameEntry* entries = (frame->capacityAndFlag & 0x80000000) ? frame->inlineEntries : frame->heapEntries;
    return frame->data + entries[static_cast<uint32_t>(index)].offset;
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextGun_GetContext

// @f4 0x140898070
namespace ns_CombatBehaviorContextChild_GetContext_CombatBehaviorRangedGun {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

// src: reasoned name. One entry of a script frame: the data offset at +8.
struct ScriptFrameEntry {
    uint32_t unk00;   // 00
    uint32_t unk04;   // 04
    uint32_t offset;  // 08
    uint32_t unk0C;   // 0C
};

// src: reasoned name. A script frame: its data block, then a small array of entries (inline when the top bit of
// the capacity word is set).
struct ScriptFrame {
    char* data;                  // 00
    char unk08[8];               // 08
    uint32_t capacityAndFlag;    // 10
    uint32_t pad14;              // 14
    union {
        ScriptFrameEntry* heapEntries;    // 18
        ScriptFrameEntry inlineEntries[1];  // 18
    };
};

// src: reasoned name. The part of the state object that tracks the current frame and entry.
struct ThreadStateFrame {
    char unk000[0x128];
    ScriptFrame* frame;   // 128
    uint64_t index;       // 130
};

// src: reasoned name (one instance of a template). The address of the current entry's data in the current frame.
char* CombatBehaviorContextChild_GetContext_CombatBehaviorRangedGun()
{
    ThreadStateFrame* state = reinterpret_cast<ThreadStateFrame*>(CombatBehaviorController_pCurrentThread);
    ScriptFrame* frame = state->frame;
    uint64_t index = state->index;
    ScriptFrameEntry* entries = (frame->capacityAndFlag & 0x80000000) ? frame->inlineEntries : frame->heapEntries;
    return frame->data + entries[static_cast<uint32_t>(index)].offset;
}
}   // namespace ns_CombatBehaviorContextChild_GetContext_CombatBehaviorRangedGun

// @f4 0x1408980c0
namespace ns_BSTArray_GetLast_CombatBehaviorRangedGun {
// src: reasoned name. A 16-byte item.
struct Item16 {
    char bytes[0x10];
};

// src: reasoned name. An array of 16-byte items (block at +0, count at +0x10).
struct Item16Array {
    Item16* data;       // 00
    uint32_t capacity;  // 08
    uint32_t pad0C;     // 0C
    uint32_t size;      // 10
};

// src: reasoned name (BSTArray<T>::back, one instance of the template). Returns the last item.
Item16* BSTArray_GetLast_CombatBehaviorRangedGun(Item16Array* array)
{
    return &array->data[array->size - 1];
}
}   // namespace ns_BSTArray_GetLast_CombatBehaviorRangedGun

// @f4 0x1408980d0
namespace ns_CombatState_GetLastAttackTimeStamp {
// CombatState_GetLastAttackTimeStamp: returns the 32-bit handle at +0x58 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle {
    Handle(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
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
    uint32_t handle;  // 58

    Handle CombatState_GetLastAttackTimeStamp();
};

Handle Object::CombatState_GetLastAttackTimeStamp()
{
    return Handle(handle);
}
}   // namespace ns_CombatState_GetLastAttackTimeStamp

// @f4 0x1408980e0
namespace ns_CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorRangedGun {
struct Object
{
    uint8_t pad0[0x18];
    int field;
};

Object* BSTSingletonImplicit_QInstance_CombatBehaviorRangedGun();

int CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorRangedGun()
{
    Object* obj = BSTSingletonImplicit_QInstance_CombatBehaviorRangedGun();
    return obj->field;
}
}   // namespace ns_CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorRangedGun

// @f4 0x140898100
namespace ns_CombatBehaviorContext_CombatBehaviorContextGun_GetObjectExtraSize {
class SizedSource;

// src: reasoned name. A description whose 32-bit size is at +0x18.
struct SizedInfo {
    char unk00[0x18];
    uint32_t size;  // 18
};

SizedInfo* BSTSingletonImplicit_QInstance_CombatBehaviorRangedGun(SizedSource* source);  // the description of the source

// src: reasoned name (one instance of a size getter template). Returns the source's size rounded up to a multiple
// of 4.
uint32_t CombatBehaviorContext_CombatBehaviorContextGun_GetObjectExtraSize(SizedSource* source)
{
    return (BSTSingletonImplicit_QInstance_CombatBehaviorRangedGun(source)->size + 3) & ~3u;
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextGun_GetObjectExtraSize

// @f4 0x140898120
namespace ns_CombatAimController_GetTarget {
class Actor;
class TESObjectREFR;

extern unsigned int BSUntypedPointerHandle_21_5_hNull;

template <unsigned int IDBits = 21, unsigned int AgeBits = 5>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}

    operator bool() const { return uiHandle != 0; }

    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy()
    {
        pCached = 0;
        hHandle.uiHandle = 0;
    }

    CombatHandlePtrProxy(BSPointerHandle<T> aHandle)
        : hHandle(aHandle)
    {
        pCached = 0;
    }

    CombatHandlePtrProxy(T* apCached, const BSPointerHandle<T>& arHandle)
        : pCached(apCached)
        , hHandle(apCached ? *reinterpret_cast<const BSPointerHandle<T>*>(&BSUntypedPointerHandle_21_5_hNull) : arHandle)
    {
    }

    T* pCached;
    BSPointerHandle<T> hHandle;
};

class CombatTargetPtrProxy
    : public CombatHandlePtrProxy<Actor>
    , public CombatHandlePtrProxy<TESObjectREFR>
{
public:
    CombatTargetPtrProxy()
        : CombatHandlePtrProxy<Actor>()
        , CombatHandlePtrProxy<TESObjectREFR>()
    {
    }

    CombatTargetPtrProxy(BSPointerHandle<TESObjectREFR> aHandle)
        : CombatHandlePtrProxy<Actor>()
        , CombatHandlePtrProxy<TESObjectREFR>(aHandle)
    {
    }

    CombatTargetPtrProxy(Actor* apActor, const BSPointerHandle<Actor>& arHandle)
        : CombatHandlePtrProxy<Actor>(apActor, arHandle)
        , CombatHandlePtrProxy<TESObjectREFR>()
    {
    }
};

class CombatController
{
public:
    void* pVtbl;
    void* pReserved08;
    void* pReserved10;
    void* pReserved18;
    void* pReserved20;
    void* pReserved28;
    void* pReserved30;
    void* pReserved38;
    void* pReserved40;
    void* pReserved48;
    void* pReserved50;
    void* pReserved58;
    void* pReserved60;
    unsigned int uiReserved68;
    BSPointerHandle<Actor> hTarget;
    void* pReserved70;
    void* pReserved78;
    void* pReserved80;
    void* pReserved88;
    void* pReserved90;
    void* pReserved98;
    void* pReservedA0;
    void* pReservedA8;
    void* pReservedB0;
    void* pReservedB8;
    void* pReservedC0;
    void* pReservedC8;
    void* pReservedD0;
    void* pReservedD8;
    void* pReservedE0;
    void* pReservedE8;
    void* pReservedF0;
    void* pReservedF8;
    void* pReserved100;
    void* pReserved108;
    void* pReserved110;
    void* pReserved118;
    void* pReserved120;
    void* pReserved128;
    void* pReserved130;
    void* pReserved138;
    void* pReserved140;
    void* pReserved148;
    void* pReserved150;
    void* pReserved158;
    void* pReserved160;
    void* pReserved168;
    void* pReserved170;
    void* pReserved178;
    Actor* pCachedTarget;

    BSPointerHandle<Actor> GetTargetHandle() const { return hTarget; }
    CombatTargetPtrProxy GetTarget() const
    {
        return CombatTargetPtrProxy(pCachedTarget, GetTargetHandle());
    }
};

class CombatAimControllerBase
{
public:
    void* pVtbl;
    unsigned __int64 uiRefCount;
};

class CombatAimController : public CombatAimControllerBase
{
public:
    CombatController* pCombatController;
    NiPoint3 AimLocation;
    BSPointerHandle<TESObjectREFR> hTarget;
    int ePriority;
    int eCurrentPriority;
    unsigned int uiOwnerID;
    int Flags;
    unsigned __int64 UpdateTimer;

    CombatTargetPtrProxy GetTarget() const;
};

// src: PC_PDB_2019 0x140898120
CombatTargetPtrProxy CombatAimController::GetTarget() const
{
    return hTarget
        ? CombatTargetPtrProxy(hTarget)
        : (pCombatController ? pCombatController->GetTarget() : CombatTargetPtrProxy());
}
}   // namespace ns_CombatAimController_GetTarget

// @f4 0x1408981e0
namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorRangedGun {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_8;
extern unsigned char CombatBehaviorTreeConditionalNode_type_8[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorRangedGun();

void* CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorRangedGun()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_8 & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_8 = CombatBehaviorTreeConditionalNode_local_static_guard_8 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_8, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorRangedGun);
    }
    return CombatBehaviorTreeConditionalNode_type_8;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorRangedGun

// @f4 0x140898240
namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorRangedGun_2 {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_9;
extern unsigned char CombatBehaviorTreeConditionalNode_type_9[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorRangedGun_2();

void* CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorRangedGun_2()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_9 & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_9 = CombatBehaviorTreeConditionalNode_local_static_guard_9 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_9, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorRangedGun_2);
    }
    return CombatBehaviorTreeConditionalNode_type_9;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorRangedGun_2

// @f4 0x1408982a0
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorRangedGun {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_28;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_22[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRangedGun();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorRangedGun()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_28 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_28 = CombatBehaviorTreeNodeObjectBase_local_static_guard_28 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_22, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRangedGun);
    }
    return CombatBehaviorTreeNodeObjectBase_type_22;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorRangedGun

// @f4 0x140898300
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorRangedGun_2 {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_29;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_23[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRangedGun_2();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorRangedGun_2()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_29 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_29 = CombatBehaviorTreeNodeObjectBase_local_static_guard_29 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_23, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRangedGun_2);
    }
    return CombatBehaviorTreeNodeObjectBase_type_23;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorRangedGun_2

// @f4 0x140898360
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunBurstFire_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_32;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_25[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRangedGun_3();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunBurstFire_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_32 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_32 = CombatBehaviorTreeNodeObjectBase_local_static_guard_32 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_25, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRangedGun_3);
    }
    return CombatBehaviorTreeNodeObjectBase_type_25;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunBurstFire_GetType

// @f4 0x1408983c0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFire_GetType {
struct NodeName
{
    uint64_t storage;
};

extern NodeName CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFire_GetClassType_type;
extern uint32_t CombatBehaviorTreeNodeObjectBase_local_static_guard_30; // initialisation flags of the function-local name object

void BSFixedString_ctor_char(NodeName* name, const char* text);
int atexit_atonexit(void (*function)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRangedGun_4();

NodeName* CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFire_GetType()
{
    if (!(CombatBehaviorTreeNodeObjectBase_local_static_guard_30 & 1))
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_30 |= 1;
        BSFixedString_ctor_char(&CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFire_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRangedGun_4);
    }
    return &CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFire_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFire_GetType

// @f4 0x140898420
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFireCharge_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_34;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_27[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRangedGun_5();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFireCharge_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_34 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_34 = CombatBehaviorTreeNodeObjectBase_local_static_guard_34 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_27, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRangedGun_5);
    }
    return CombatBehaviorTreeNodeObjectBase_type_27;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFireCharge_GetType

// @f4 0x140898480
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunReload_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_37;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_30[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRangedGun_6();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunReload_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_37 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_37 = CombatBehaviorTreeNodeObjectBase_local_static_guard_37 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_30, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRangedGun_6);
    }
    return CombatBehaviorTreeNodeObjectBase_type_30;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunReload_GetType

// @f4 0x1408984e0
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorRangedGun_3 {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_36;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_29[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRangedGun_7();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorRangedGun_3()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_36 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_36 = CombatBehaviorTreeNodeObjectBase_local_static_guard_36 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_29, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRangedGun_7);
    }
    return CombatBehaviorTreeNodeObjectBase_type_29;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorRangedGun_3

// @f4 0x140898540
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorRangedGun_4 {
extern uint32_t CombatBehaviorTreeNodeObjectBase_local_static_guard_33;
extern void* CombatBehaviorTreeNodeObjectBase_type_26;
extern void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRangedGun_8();
void BSFixedString_ctor_char(void** str, const char* text);
int atexit_atonexit(void (*func)());

// src: STRING "CombatBehaviorTreeNodeObject": returns the lazily constructed cached string.
void** GetCombatBehaviorTreeNodeObjectString()
{
    if (!(CombatBehaviorTreeNodeObjectBase_local_static_guard_33 & 1)) {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_33 |= 1;
        BSFixedString_ctor_char(&CombatBehaviorTreeNodeObjectBase_type_26, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRangedGun_8);
    }
    return &CombatBehaviorTreeNodeObjectBase_type_26;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorRangedGun_4

// @f4 0x1408985a0
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorRangedGun_5 {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_31;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_24[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRangedGun_9();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorRangedGun_4()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_31 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_31 = CombatBehaviorTreeNodeObjectBase_local_static_guard_31 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_24, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRangedGun_9);
    }
    return CombatBehaviorTreeNodeObjectBase_type_24;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorRangedGun_5

// @f4 0x140898600
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorRangedGun_6 {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_35;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_28[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRangedGun_10();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorRangedGun_5()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_35 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_35 = CombatBehaviorTreeNodeObjectBase_local_static_guard_35 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_28, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRangedGun_10);
    }
    return CombatBehaviorTreeNodeObjectBase_type_28;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorRangedGun_6

// @f4 0x140898660
namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorRangedGun {
struct CombatBehaviorTreeNode;
struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned int uiBufferSize, uiSize;
};
struct BehaviorFrame {
    const CombatBehaviorTreeNode* node;
    unsigned int offset;
};
struct BehaviorFrames {
    unsigned int capacity;
    union { BehaviorFrame* heap; BehaviorFrame local[16]; } storage;
    unsigned int size;
    const BehaviorFrame* data() const {
        return (capacity & 0x80000000) ? storage.local : storage.heap;
    }
};
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return CombatBehaviorController_pCurrentThread;}
struct CombatBehaviorContextGun { public: enum ATTACK_TYPE { kTYPE }; };
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
    template<class T> operator T() const;
};
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
    template<class T> operator T() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
template<class Context, class FunctionType> template<class T> inline CombatBehaviorMemberFunc<Context,FunctionType>::operator T() const {
    return (CurrentBehaviorContext<Context>()->*Function)();
}
struct CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeNode();
    char pad08[0x28];
};
template<class T, class E> class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeNode {
public:
    E Value;
    virtual T GetValue() const;
};
// src: PC_PDB_2019 0x140898660
template<>
unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGun, CombatBehaviorContextGun::ATTACK_TYPE (CombatBehaviorContextGun::*)() const> > >::GetValue() const {
    return (CurrentBehaviorContext<CombatBehaviorContextGun>()->*Value.Expression.Function)();
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorRangedGun

// @f4 0x1408986b0
namespace ns_CombatAimController_IsCombatTarget {
// src: reasoned name. The fields this function touches.
struct Record {
    char unk0[0x10];
    void* target;  // 10
    char unk18[0xc];
    uint32_t id;  // 24
};

// src: reasoned name. The target compared by id (+0x6c).
struct IdTarget {
    char unk00[0x6c];
    uint32_t id;  // 6C
};

// src: reasoned name. True unless the record names an id that its target does not have.
bool CombatAimController_IsCombatTarget(const Record* record)
{
    uint32_t id = record->id;
    if (id) {
        const IdTarget* target = static_cast<const IdTarget*>(record->target);
        if (!target || target->id != id) {
            return false;
        }
    }
    return true;
}
}   // namespace ns_CombatAimController_IsCombatTarget

// @f4 0x1408986d0
namespace ns_ActorState_IsHidingBehindCover {
// ActorState_IsHidingBehindCover: reads a packed bitfield and tests two sub-fields.
struct ActorState_IsHidingBehindCover_obj
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t field0c;
};

bool ActorState_IsHidingBehindCover(ActorState_IsHidingBehindCover_obj *p)
{
    uint32_t v = p->field0c;
    uint32_t a = (v >> 11) & 7u;
    uint32_t b = ((v >> 14) & 0xfu) - 6u;
    return (a - 2u <= 3u) && ((b & ~2u) != 0u);
}
}   // namespace ns_ActorState_IsHidingBehindCover

// @f4 0x140898700
namespace ns_CombatBehaviorChildSelector_IndexChildSelector_LoadGame {
// Does nothing (an empty override or callback).
void CombatBehaviorChildSelector_IndexChildSelector_LoadGame()
{
}
}   // namespace ns_CombatBehaviorChildSelector_IndexChildSelector_LoadGame

// @f4 0x140898710
namespace ns_CombatBehaviorContext_CombatBehaviorContextGun_LoadGame {
void CombatStaticBlackboard_LoadGame_CombatBehaviorRangedGun();

void CombatBehaviorContext_CombatBehaviorContextGun_LoadGame(void)
{
    CombatStaticBlackboard_LoadGame_CombatBehaviorRangedGun();
    return;
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextGun_LoadGame

// @f4 0x140898830
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorRangedGun {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorRangedGun(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorRangedGun

// @f4 0x140898860
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorRangedGun_2 {
void CombatBehaviorStack_CheckBuffer(void* object, int value);
void BGSLoadGameBuffer_LoadDataEndian(void* object, void* pointer, uint32_t count, uint32_t size);

struct Element
{
    uint32_t unknown000;
    uint32_t unknown004;
};

struct Object
{
    uint8_t* base;
    uint8_t unknown008[4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorRangedGun_2(void* context, Object* object, void* destination)
{
    uint32_t nextOffset = object->unknown00c + 8;
    CombatBehaviorStack_CheckBuffer(object, nextOffset);
    uint32_t currentOffset = object->unknown00c;
    object->unknown00c = nextOffset;
    Element* element = (Element*)(object->base + currentOffset);
    if (element != nullptr)
    {
        element->unknown004 = 0xffffffff;
    }
    BGSLoadGameBuffer_LoadDataEndian(destination, object->base + object->unknown120 + 4, 4, 4);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorRangedGun_2

// @f4 0x1408988d0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunBurstFire_LoadGame {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void AITimer_LoadGame(void* dst, void* src);

struct Cls {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t offset120;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunBurstFire_LoadGame(Cls* self, Cls* obj, void* src)
{
    uint32_t newSize = obj->size + 0x18;
    CombatBehaviorStack_CheckBuffer(obj, newSize);
    uint32_t oldSize = obj->size;
    obj->size = newSize;
    uint8_t* p = obj->data + oldSize;
    if (p != nullptr) {
        *reinterpret_cast<uint32_t*>(p + 0x00) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x04) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x08) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x0c) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x10) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x14) = 0xff7fffff;
    }
    uint8_t* q = obj->data + obj->offset120;
    AITimer_LoadGame(q, src);
    AITimer_LoadGame(q + 8, src);
    AITimer_LoadGame(q + 0x10, src);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunBurstFire_LoadGame

// @f4 0x140898970
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFire_LoadGame {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void AITimer_LoadGame(void* dst, void* src);

struct Buffer {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFire_LoadGame(void* self, Buffer* buf, void* src)
{
    uint32_t newSize = buf->size + 8;
    CombatBehaviorStack_CheckBuffer(buf, newSize);
    uint32_t oldSize = buf->size;
    buf->size = newSize;
    uint8_t* p = buf->data + oldSize;
    if (p != nullptr) {
        *(uint32_t*)p = 0xff7fffff;
        *(uint32_t*)(p + 4) = 0xff7fffff;
    }
    void* dst = buf->data + buf->unk120;
    AITimer_LoadGame(dst, src);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFire_LoadGame

// @f4 0x1408989d0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFireCharge_LoadGame {
void CombatBehaviorStack_CheckBuffer(void* object, int value);
void AITimer_LoadGame(uint8_t* destination, void* source);

struct Element
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
    uint32_t unknown00c;
};

struct Object
{
    uint8_t* base;
    uint8_t unknown008[4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFireCharge_LoadGame(void* context, Object* object, void* source)
{
    uint32_t nextOffset = object->unknown00c + 0x10;
    CombatBehaviorStack_CheckBuffer(object, nextOffset);
    uint32_t currentOffset = object->unknown00c;
    object->unknown00c = nextOffset;
    Element* element = (Element*)(object->base + currentOffset);
    if (element != nullptr)
    {
        element->unknown000 = 0xff7fffff;
        element->unknown004 = 0xff7fffff;
        element->unknown008 = 0xff7fffff;
        element->unknown00c = 0xff7fffff;
    }
    uint32_t finalOffset = object->unknown120;
    uint8_t* destination = object->base + finalOffset;
    AITimer_LoadGame(destination, source);
    AITimer_LoadGame(destination + 8, source);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFireCharge_LoadGame

// @f4 0x140898a50
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunReload_LoadGame {
// src: reasoned name. A byte stack: the block at +0 and the used size in bytes at +0xc.
struct ByteStack {
    char* block;     // 00
    uint32_t unk08;  // 08
    uint32_t used;   // 0c
};

// src: reasoned name. The part at +1 of the pushed entry.
struct EntryPart3 {
    char unk[3];
};

void CombatBehaviorEventSink_ctor_CombatBehaviorRangedGun(EntryPart3* part) throw();  // builds the part

// src: reasoned name. The 4-byte entry pushed here: its part is built in place.
struct PushedPartEntry {
    PushedPartEntry() { CombatBehaviorEventSink_ctor_CombatBehaviorRangedGun(&part); }

    char unk00;       // 00
    EntryPart3 part;  // 01
};

void CombatBehaviorStack_CheckBuffer(ByteStack* stack, uint32_t size);  // makes room for the given byte size

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Pushes a 4-byte entry
// whose part is built in place.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunReload_LoadGame(void* owner, ByteStack* stack)
{
    uint32_t used = stack->used + 4;
    CombatBehaviorStack_CheckBuffer(stack, used);
    uint32_t offset = stack->used;
    stack->used = used;
    new (stack->block + offset) PushedPartEntry;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunReload_LoadGame

// @f4 0x140898b60
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorRangedGun_4 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void AITimer_LoadGame(void* dst, void* src);

struct Cls {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t offset120;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorRangedGun_4(Cls* self, Cls* obj, void* src)
{
    uint32_t newSize = obj->size + 0x18;
    CombatBehaviorStack_CheckBuffer(obj, newSize);
    uint32_t oldSize = obj->size;
    obj->size = newSize;
    uint8_t* p = obj->data + oldSize;
    if (p != nullptr) {
        *reinterpret_cast<uint32_t*>(p + 0x00) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x04) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x08) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x0c) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x10) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x14) = 0xff7fffff;
    }
    uint8_t* q = obj->data + obj->offset120;
    AITimer_LoadGame(q, src);
    AITimer_LoadGame(q + 8, src);
    AITimer_LoadGame(q + 0x10, src);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorRangedGun_4

// @f4 0x140898c00
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorRangedGun_5 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void AITimer_LoadGame(void* dst, void* src);

struct Buffer {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorRangedGun_5(void* self, Buffer* buf, void* src)
{
    uint32_t newSize = buf->size + 8;
    CombatBehaviorStack_CheckBuffer(buf, newSize);
    uint32_t oldSize = buf->size;
    buf->size = newSize;
    uint8_t* p = buf->data + oldSize;
    if (p != nullptr) {
        *(uint32_t*)p = 0xff7fffff;
        *(uint32_t*)(p + 4) = 0xff7fffff;
    }
    void* dst = buf->data + buf->unk120;
    AITimer_LoadGame(dst, src);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorRangedGun_5

// @f4 0x140898c60
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorRangedGun_6 {
// src: PDB 1.10.155
struct AITimer
{
    float fStartTime;
    float fTargetTime;
};

// src: PDB 1.10.155
struct CombatBehaviorStack
{
    unsigned char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiSize;
};

// src: PDB 1.10.155
struct CombatBehaviorThread
{
    CombatBehaviorStack Stack;
    unsigned char StackFrameArray[0x110];
    unsigned int uiStackPosition;
};

void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack* stack, unsigned int newSize);
void AITimer_LoadGame(AITimer* timer, void* buffer);

// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveFireCharge>::LoadGame  // src: PDB 1.10.155
void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorRangedGun_6(void* aThis, CombatBehaviorThread* apThread, void* apLoadGameBuffer)
{
    unsigned int v5 = apThread->Stack.uiSize + 16;
    CombatBehaviorStack_CheckBuffer(&apThread->Stack, v5);
    unsigned int uiSize = apThread->Stack.uiSize;
    apThread->Stack.uiSize = v5;
    unsigned char* v7 = apThread->Stack.pBuffer + uiSize;
    if (v7 != nullptr)
    {
        AITimer* timers = (AITimer*)v7;
        timers[0].fStartTime = -FLT_MAX;
        timers[0].fTargetTime = -FLT_MAX;
        timers[1].fStartTime = -FLT_MAX;
        timers[1].fTargetTime = -FLT_MAX;
    }
    AITimer* v8 = (AITimer*)(apThread->Stack.pBuffer + apThread->uiStackPosition);
    AITimer_LoadGame(v8, apLoadGameBuffer);
    AITimer_LoadGame(v8 + 1, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorRangedGun_6

// @f4 0x140898ce0
namespace ns_CombatStaticBlackboard_LoadGame_CombatBehaviorRangedGun {
// addr: 0x140886780
// src: reasoned name

extern "C" {
void* BSTSingletonImplicit_QInstance_CombatBehaviorRangedGun(void*);
uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void*);
void BSFixedString_ctor_void(void*);
void BGSLoadGameBuffer_LoadStringA_BSFixedString(void*, void*);
bool FindCombatBlackboardMember(void*, void*);
void BSFixedString_dtor(void*);
}

static inline bool cmpslot(void** data, uint64_t off, void* local) { return FindCombatBlackboardMember(*(void**)((char*)data+off), local); }
struct ShapeList {
    void** data;
    char pad[8];
    uint32_t count;
};

struct ShapeOwner {
    char pad[0x24];
    uint32_t value;
};

struct Context {
    void CombatStaticBlackboard_LoadGame_CombatBehaviorRangedGun(void* arg2);
};

void Context::CombatStaticBlackboard_LoadGame_CombatBehaviorRangedGun(void* arg2)
{
    void* arg1 = this;
    uint64_t local;
    ShapeList* list = (ShapeList*)BSTSingletonImplicit_QInstance_CombatBehaviorRangedGun(arg1);
    uint32_t num = BGSLoadGameBuffer_LoadVariableSizedValue(arg2);
    if (num == 0) return;

    uint64_t count = num;
    do {
        BSFixedString_ctor_void(&local);
        BGSLoadGameBuffer_LoadStringA_BSFixedString(arg2, &local);

        uint32_t n = list->count;
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < n && index == 0xffffffff; ++i) {
            if (cmpslot(list->data, (uint64_t)i*8, &local))
                index = i;
        }

        void* item;
        if (index != 0xffffffff)
            item = *(void**)((char*)list->data + (uint64_t)index*8);
        else
            item = nullptr;

        uint32_t newVal = BGSLoadGameBuffer_LoadVariableSizedValue(arg2);
        uint32_t oldVal = ((ShapeOwner*)arg2)->value;
        if (item) {
            void** vt = *(void***)item;
            uintptr_t off = *(uint32_t*)((char*)item + 0x10) + (uintptr_t)arg1;
            ((void(*)(void*, void*, uintptr_t))vt[7])(item, arg2, off);
        }
        uint32_t total = oldVal + newVal;
        if (((ShapeOwner*)arg2)->value < total)
            ((ShapeOwner*)arg2)->value = total;

        BSFixedString_dtor(&local);
    } while (--count != 0);
}
}   // namespace ns_CombatStaticBlackboard_LoadGame_CombatBehaviorRangedGun

// @f4 0x140898ec0
namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorRangedGun {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSTSingletonImplicit_instance_CombatBehaviorRangedGun();

// BSTArray<T> with the heap allocator.  src: shared header layout
struct SingletonArray {
    SingletonArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// one-time initialization state: 0 = not started, 1 = in progress, 2 = done; shared between threads.  src: reasoned
extern volatile long BSTSingletonImplicit_initBarrier_22;
extern uint32_t BSTSingletonImplicit_local_static_guard_27;
extern SingletonArray BSTSingletonImplicit_instance_22;

// src: reasoned name (thread-safe accessor of a function-static BSTArray singleton)
SingletonArray* GetSingletonArray()
{
    long state = BSTSingletonImplicit_initBarrier_22;
    if (state != 2) {
        state = _InterlockedCompareExchange(&BSTSingletonImplicit_initBarrier_22, 1, 0);
        if (state == 1) {
            uint32_t spins = 0;
            do {
                Sleep(spins < 10000 ? (++spins, 0) : 1);
                state = BSTSingletonImplicit_initBarrier_22;
            } while (state == 1);
        }
    }
    if (!(BSTSingletonImplicit_local_static_guard_27 & 1)) {
        BSTSingletonImplicit_local_static_guard_27 |= 1;
        BSTSingletonImplicit_instance_22.SingletonArray::SingletonArray();
        atexit_atonexit(atexit_BSTSingletonImplicit_instance_CombatBehaviorRangedGun);
    }
    if (state == 0) {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_22 = 2;
    }
    return &BSTSingletonImplicit_instance_22;
}
}   // namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorRangedGun
