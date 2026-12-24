// Functions of gamebryo/corelibs/nianimation/NiOldAnimationConverter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "NiRefObject.h"

// @f4 0x141c30190
namespace ns_NiOldAnimationConverter_Convert {
// Same code as 0x140043a30 (matched). Original name unknown.

void NiOldAnimationConverter_Convert()
{
}
}   // namespace ns_NiOldAnimationConverter_Convert

// @f4 0x141c301a0
namespace ns_NiOldAnimationConverter_RecurseScene {
struct Type { const char* name; Type* parent; };
extern Type NiAVObject_ms_RTTI, NiRollController_ms_RTTI, NiLookAtController_ms_RTTI, NiPathController_ms_RTTI;
struct Object;
struct Root { virtual void v0(); virtual void v1(); virtual Type* GetType(); virtual void v3(); virtual Object* GetNode(); };
struct Controller:Root { void* fields[7]; Controller* next; void NiOldAnimationConverter_ConvertRollController(); void NiOldAnimationConverter_ConvertLookAtController(); void NiOldAnimationConverter_ConvertPathController(); };
struct Object:Root { void* p8; void* p10; Controller* controller; void* fields[33]; Object** children; unsigned short capacity,end,count,grow; };
inline bool IsKind(Root* object,Type* wanted) { Type* type=object->GetType(); while(type) { if(type==wanted)return true; type=type->parent; } return false; }
struct Context { void NiOldAnimationConverter_RecurseScene(Object* object); };
void Context::NiOldAnimationConverter_RecurseScene(Object* object) {
 if(object && IsKind(object,&NiAVObject_ms_RTTI)) {
  Controller* controller=object->controller;
  while(controller) {
   Controller* next=controller->next;
   if(IsKind(controller,&NiRollController_ms_RTTI))controller->NiOldAnimationConverter_ConvertRollController();
   else if(IsKind(controller,&NiLookAtController_ms_RTTI))controller->NiOldAnimationConverter_ConvertLookAtController();
   else if(IsKind(controller,&NiPathController_ms_RTTI))controller->NiOldAnimationConverter_ConvertPathController();
   controller=next;
  }
  if(object->GetNode())for(unsigned i=0;i<object->end;++i)NiOldAnimationConverter_RecurseScene(object->children[i]);
 }
}
}   // namespace ns_NiOldAnimationConverter_RecurseScene

// @f4 0x141c30b60
namespace ns_NiOldAnimationConverter_SynchronizeTimeControllers {
class Ctl424
{
  public:
    enum AnimType
    {
        APP_TIME,
        APP_INIT
    };
    enum CycleType
    {
        LOOP,
        REVERSE,
        CLAMP
    };

    void SetField(unsigned short uVal, unsigned short uMask, unsigned short uPos)
    {
        m_uiObjectFlags = (m_uiObjectFlags & ~uMask) | (uVal << uPos);
    }
    unsigned short GetField(unsigned short uMask, unsigned short uPos) const
    {
        return (m_uiObjectFlags & uMask) >> uPos;
    }
    void SetBit(bool bVal, unsigned short uMask)
    {
        if (bVal)
            m_uiObjectFlags |= uMask;
        else
            m_uiObjectFlags &= ~uMask;
    }
    bool GetBit(unsigned short uMask) const
    {
        return (m_uiObjectFlags & uMask) != 0;
    }

    AnimType GetAnimType() const
    {
        return (AnimType)GetField(1, 0);
    }
    void SetAnimType(AnimType eType)
    {
        SetField((unsigned short)eType, 1, 0);
        SetActive(eType == APP_TIME);
    }
    CycleType GetCycleType() const
    {
        return (CycleType)GetField(6, 1);
    }
    void SetCycleType(CycleType eType)
    {
        SetField((unsigned short)eType, 6, 1);
    }
    bool GetActive() const
    {
        return GetBit(8);
    }
    void SetActive(bool b)
    {
        SetBit(b, 8);
    }
    bool GetPlayBackwards() const
    {
        return GetBit(0x10);
    }
    void SetPlayBackwards(bool b)
    {
        SetBit(b, 0x10);
    }

    void* field00;void* field08;
    unsigned short m_uiObjectFlags;
    unsigned short field12;
    float m_fFrequency;
    float m_fPhase;
    float m_fLoKeyTime;
    float m_fHiKeyTime;
};

// Copies animation type, cycle type, playback direction, frequency, key times and active flag from pkSrc to pkDest.
// @fnv 0x00a424e0
void __cdecl NiOldAnimationConverter_SynchronizeTimeControllers(Ctl424* pkSrc, Ctl424* pkDest)
{
    pkDest->SetAnimType(pkSrc->GetAnimType());
    pkDest->SetCycleType(pkSrc->GetCycleType());
    pkDest->SetPlayBackwards(pkSrc->GetPlayBackwards());
    pkDest->m_fFrequency = pkSrc->m_fFrequency;
    pkDest->m_fLoKeyTime = pkSrc->m_fLoKeyTime;
    pkDest->m_fHiKeyTime = pkSrc->m_fHiKeyTime;
    pkDest->SetActive(pkSrc->GetActive());
}
}   // namespace ns_NiOldAnimationConverter_SynchronizeTimeControllers

// @f4 0x141c30c00
namespace ns_NiPointer_NiTransformController_ctor {
struct RefObject
{
    void* m_vtable;
    long m_refCount;
};

RefObject** NiPointer_NiTransformController_ctor(RefObject** slot, RefObject* object)
{
    *slot = object;
    if (object)
        _InterlockedIncrement(&object->m_refCount);
    return slot;
}
}   // namespace ns_NiPointer_NiTransformController_ctor

// @f4 0x141c30c20
namespace ns_NiPointer_NiTransformController_dtor {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void NiPointer_NiTransformController_dtor(RefCounted** apObject)
{
	RefCounted* pObject = *apObject;
	if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
		pObject->DeleteThis();
}
}   // namespace ns_NiPointer_NiTransformController_dtor

// @f4 0x141c30c40
namespace ns_NiPointer_NiTransformController_operator_assign_NiOldAnimationConverter {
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
RefCell42a* NiPointer_NiTransformController_operator_assign_NiOldAnimationConverter(RefCell42a* self, RefCounted42a* next)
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
}   // namespace ns_NiPointer_NiTransformController_operator_assign_NiOldAnimationConverter

// @f4 0x141c30f30
namespace ns_NiFloatInterpolator_SetKeys {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x20];
    Object3* m20; // +0x20
    int m28; // +0x28
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    int m10; // +0x10
    uint8_t pad14[0x4];
    void* m18; // +0x18
    int m20; // +0x20
    unsigned char m24; // +0x24
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char NiFloatData_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
Object2* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*, int, int);
void* NiObject_ctor(Object2*);
void* NiFloatData_SetAnim(void*, void*, int, int);

void NiFloatInterpolator_SetKeys(Object* apArg1, void* apArg2, int apArg3, int apArg4)
{
    if (apArg3 != 0)
    {
        if (apArg1->m20 == 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence, apArg3, apArg4);
            }
            Object2* result2 = (Object2*)(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x28, 0, 0));
            Object2* value5;
            if (result2 != 0)
            {
                NiObject_ctor(result2);
                result2->m10 = 0;
                result2->m0 = NiFloatData_vftable;
                result2->m18 = 0;
                result2->m20 = 0;
                result2->m24 = 0;
                value5 = result2;
            }
            else
            {
                value5 = 0;
            }
            if ((void*)apArg1->m20 != (void*)value5)
            {
                Object3* value7 = apArg1->m20;
                if (value5 != 0)
                {
                    void* value6 = apArg1->m20;
                    _InterlockedIncrement((long*)&value5->m8);
                    value7 = (Object3*)value6;
                }
                apArg1->m20 = (Object3*)value5;
                if (value7 != 0)
                {
                    long count0 = _InterlockedDecrement((long*)&value7->m8);
                    if (count0 == 0)
                    {
                        value7->vf1();
                    }
                }
            }
        }
        NiFloatData_SetAnim(apArg1->m20, apArg2, apArg3, apArg4);
        apArg1->m28 = 0;
        return;
    }
    if (apArg1->m20 != 0)
    {
        NiFloatData_SetAnim(apArg1->m20, 0, 0, 0);
    }
}
}   // namespace ns_NiFloatInterpolator_SetKeys

// @f4 0x141c31050
namespace ns_NiPoint3Interpolator_SetKeys {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    Object3* m28; // +0x28
    int m30; // +0x30
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    int m10; // +0x10
    uint8_t pad14[0x4];
    void* m18; // +0x18
    int m20; // +0x20
    unsigned char m24; // +0x24
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char NiPosData_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
Object2* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*, int, int);
void* NiObject_ctor(Object2*);
void* NiPosData_SetAnim(void*, void*, int, int);

void NiPoint3Interpolator_SetKeys(Object* apArg1, void* apArg2, int apArg3, int apArg4)
{
    if (apArg3 != 0)
    {
        if (apArg1->m28 == 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence, apArg3, apArg4);
            }
            Object2* result2 = (Object2*)(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x28, 0, 0));
            Object2* value5;
            if (result2 != 0)
            {
                NiObject_ctor(result2);
                result2->m10 = 0;
                result2->m0 = NiPosData_vftable;
                result2->m18 = 0;
                result2->m20 = 0;
                result2->m24 = 0;
                value5 = result2;
            }
            else
            {
                value5 = 0;
            }
            if ((void*)apArg1->m28 != (void*)value5)
            {
                Object3* value7 = apArg1->m28;
                if (value5 != 0)
                {
                    void* value6 = apArg1->m28;
                    _InterlockedIncrement((long*)&value5->m8);
                    value7 = (Object3*)value6;
                }
                apArg1->m28 = (Object3*)value5;
                if (value7 != 0)
                {
                    long count0 = _InterlockedDecrement((long*)&value7->m8);
                    if (count0 == 0)
                    {
                        value7->vf1();
                    }
                }
            }
        }
        NiPosData_SetAnim(apArg1->m28, apArg2, apArg3, apArg4);
        apArg1->m30 = 0;
        return;
    }
    if (apArg1->m28 != 0)
    {
        NiPosData_SetAnim(apArg1->m28, 0, 0, 0);
    }
}
}   // namespace ns_NiPoint3Interpolator_SetKeys

// @f4 0x141c31170
namespace ns_NiLookAtInterpolator_SetLookAt {
extern "C" void BSFixedString_ctor_char(void* a, void* b);
extern "C" void atexit_atonexit(void* a);
extern "C" void NiLookAtInterpolator_SetLookAtName(void* self, void* b);
extern "C" uint32_t BSFixedString_QEmptyString_local_static_guard;
extern "C" char BSFixedString_QEmptyString_empty;
extern "C" char str_empty;
extern "C" char atexit_BSFixedString_QEmptyString_empty;

struct Cls_141c31170 {
    uint8_t unk00[0x20];
    void* ptr20;
};

extern "C" void NiLookAtInterpolator_SetLookAt(Cls_141c31170* self, void* arg)
{
    self->ptr20 = arg;
    uint32_t flags = BSFixedString_QEmptyString_local_static_guard;
    if ((flags & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard = flags | 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty);
    }
    NiLookAtInterpolator_SetLookAtName(self, &BSFixedString_QEmptyString_empty);
}
}   // namespace ns_NiLookAtInterpolator_SetLookAt
