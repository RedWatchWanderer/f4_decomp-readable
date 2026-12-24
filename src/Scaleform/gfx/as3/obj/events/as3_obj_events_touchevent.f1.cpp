// Functions of Scaleform/gfx/as3/obj/events/as3_obj_events_touchevent in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14221f0a0
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_EventDispatcher_CreateEventObject {
struct ReleaseRecord14221F0A0
{
    uint32_t flags;
    uint32_t unk04;
    uint64_t unk08;
    uint8_t unk10[0x10];
};

struct TargetObject14221F0A0
{
    uint8_t unk000[0x308];
    void* target;
};

struct OwnerObject14221F0A0
{
    uint8_t unk000[0x80];
    TargetObject14221F0A0* target;
};

struct FunctionContext14221F0A0
{
    uint8_t unk000[0x28];
    OwnerObject14221F0A0* owner;
};

void Scaleform_GFx_AS3_Value_ctor_Scaleform_GFx_ASString(ReleaseRecord14221F0A0* records, void* source);
void Scaleform_GFx_AS3_ASVM_constructInstance(void* object, uint64_t* result, void* target, uint32_t count, ReleaseRecord14221F0A0* records);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(ReleaseRecord14221F0A0* record);
void Scaleform_GFx_AS3_Value_ReleaseInternal(ReleaseRecord14221F0A0* record);

uint64_t* Scaleform_GFx_AS3_Classes_fl_events_EventDispatcher_CreateEventObject(FunctionContext14221F0A0* context, uint64_t* result, void* source, bool flag, bool extra)
{
    *result = 0;

    ReleaseRecord14221F0A0 records[3];
    Scaleform_GFx_AS3_Value_ctor_Scaleform_GFx_ASString(records, source);

    uint8_t extraByte = extra;
    records[1].flags = 1;
    records[2].unk10[0] = extraByte;
    OwnerObject14221F0A0* owner = context->owner;
    records[1].unk08 = 0;
    records[1].unk10[0] = flag;
    records[2].flags = 1;
    records[2].unk08 = 0;

    TargetObject14221F0A0* targetObject = owner->target;
    Scaleform_GFx_AS3_ASVM_constructInstance(targetObject, result, targetObject->target, 3, records);

    ReleaseRecord14221F0A0* record = records + 3;
    for (int index = 2; index >= 0; --index)
    {
        --record;
        uint32_t flags = record->flags;
        if ((int32_t)(flags & 0x1f) > 9)
        {
            uint8_t shifted = (uint8_t)(flags >> 9);
            if ((shifted & 1) != 0)
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(record);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(record);
        }
    }

    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_EventDispatcher_CreateEventObject

// @f4 0x14221fe80
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_EventDispatcher_CreateProgressEventObject {
struct VM;
struct Traits;
struct EventDispatcher;

void Scaleform_GFx_AS3_Value_ctor_Scaleform_GFx_ASString(void*, void*) throw();
void Scaleform_GFx_AS3_Value_ReleaseInternal(void*) throw();
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(void*) throw();

struct Value
{
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    uint8_t VBool;
    uint8_t pad11[7];
    void* Obj;

    Value(void* type) throw()
    {
        Scaleform_GFx_AS3_Value_ctor_Scaleform_GFx_ASString(this, type);
    }
    Value(bool v) throw()
    {
        Flags = 1;
        Bonus = 0;
        VBool = v;
    }
    inline void Release()
    {
        if ((int)(Flags & 0x1f) > 9)
        {
            if (((uint8_t)(Flags >> 9) & 1) != 0)
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
};

bool Scaleform_GFx_AS3_ASVM_constructInstance(void*, void*, void*, uint32_t, const Value*) throw();

struct VM
{
    uint8_t pad0[0x360];
    void* ProgressEventTraits;
};

struct Traits
{
    uint8_t pad0[0x80];
    VM* pVM;
};

struct EventDispatcher
{
    uint8_t pad0[0x28];
    Traits* pTraits;
    void* CreateProgressEventObject(void** result, void* type);
};

void* EventDispatcher::CreateProgressEventObject(void** result, void* type)
{
    VM* vm = pTraits->pVM;
    *result = 0;
    Value params[3] = {
        Value(type),
        Value(false),
        Value(false)
    };
    Scaleform_GFx_AS3_ASVM_constructInstance(vm, result, vm->ProgressEventTraits, 3, params);
    Value* p = params + 3;
    int i = 2;
    do
    {
        --p;
        p->Release();
        --i;
    } while (i >= 0);
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_EventDispatcher_CreateProgressEventObject

// @f4 0x1422213c0
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_DoDispatchEvent {
namespace Scaleform {
namespace GFx {

struct DisplayObject {
    unsigned char pad0[8];
    unsigned int RefCount;
    unsigned char pad1[0x7c];
    unsigned short Flags;
};

namespace AS3 {
namespace Instances {
namespace fl_events {

struct Event {
    unsigned char pad0[0x58];
    unsigned int Phase;
    unsigned char Flags;
    unsigned char pad1[3];
};

struct EventDispatcher {
    unsigned char pad0[0x20];
    unsigned int RefCount;
    unsigned char pad1[4];
    void* pTraitsObj;
protected:
    void DoDispatchEvent(Event* evt, DisplayObject* dispObject);  // src: PC_PDB_2019 0x1422213c0
};

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

namespace {

struct SPtr {
    void* pObject;
};

struct StaticBuff {
    void* pHeap;
    unsigned __int64 Size;
    unsigned __int64 Reserved;
    SPtr Static[32];
    SPtr* Data;
};

struct TraitsObj {
    unsigned char pad0[0x80];
    void* pVM;
};

struct VmObj {
    unsigned char pad0[0x30];
    void* MHeap;
};

struct RefCounted {
    unsigned char pad0[0x20];
    unsigned int RefCount;
};

struct DispObjHolder {
    unsigned char pad0[0x60];
    SPtr pDispObj;
};

} // namespace

extern "C" {
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* p);
void Scaleform_RefCountNTSImpl_Release(void* p);
void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_CaptureEventFlow(void* pThis, Scaleform::GFx::DisplayObject* pObj, StaticBuff* pBuff);
void Scaleform_ArrayStaticBuff_Clear(StaticBuff* pBuff);
bool Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_DispatchSingleEvent(void* pTarget, Scaleform::GFx::AS3::Instances::fl_events::Event* pEvent, bool bCapture);
bool Scaleform_GFx_AS3_Instances_fl_events_Event_IsPropagationStopped(Scaleform::GFx::AS3::Instances::fl_events::Event* pEvent);

__forceinline void MarkDirty(DispObjHolder* obj)
{
    Scaleform::GFx::DisplayObject* po = (Scaleform::GFx::DisplayObject*)obj->pDispObj.pObject;
    if (po != nullptr)
        po->Flags |= 0x20;
}
}

void Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::DoDispatchEvent(Event* evt, DisplayObject* dispObject)
{
    evt->Flags |= 0x20;
    if (dispObject != nullptr) {
    if (this != nullptr)
        this->RefCount = (this->RefCount + 1) & 0x8fbfffff;
    ++dispObject->RefCount;

    TraitsObj* traitsObj = (TraitsObj*)this->pTraitsObj;
    VmObj* vm = (VmObj*)traitsObj->pVM;
    void* mheap = vm->MHeap;

    StaticBuff cap;
    cap.Size = 0;
    cap.Reserved = 32;
    cap.pHeap = mheap;
    for (unsigned n = 0; n < 32; ++n)
        cap.Static[n].pObject = nullptr;
    cap.Data = cap.Static;

    Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_CaptureEventFlow(this, dispObject, &cap);

    unsigned __int64 size = cap.Size;
    evt->Phase = 1;
    __int64 i = (__int64)size - 1;
    if (i >= 0) {
        do {
            void* target = cap.Data[i].pObject;
            if (Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_DispatchSingleEvent(target, evt, true) == 0) {
                MarkDirty((DispObjHolder*)cap.Data[i].pObject);
                goto done;
            }
            if (Scaleform_GFx_AS3_Instances_fl_events_Event_IsPropagationStopped(evt) != 0)
                goto done;
        } while (--i >= 0);
    }
    evt->Phase = 2;
    if (Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_DispatchSingleEvent(this, evt, false) == 0) {
        dispObject->Flags |= 0x20;
        goto done;
    }
    if ((evt->Flags & 8) == 0 && (evt->Flags & 0x10) == 0 && (evt->Flags & 1) != 0) {
        unsigned __int64 count = cap.Size;
        evt->Phase = 3;
        if (count != 0) {
            unsigned __int64 j = 0;
            do {
                void* target = cap.Data[j].pObject;
                if (Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_DispatchSingleEvent(target, evt, false) == 0) {
                    MarkDirty((DispObjHolder*)cap.Data[j].pObject);
                    goto done;
                }
                if (Scaleform_GFx_AS3_Instances_fl_events_Event_IsPropagationStopped(evt) != 0)
                    goto done;
            } while (++j < count);
        }
    }
    goto done;
done:
    Scaleform_ArrayStaticBuff_Clear(&cap);
    SPtr* slot = (SPtr*)&cap.Data;
    for (int k = 31; k >= 0; --k) {
        SPtr* item = --slot;
        void* obj = item->pObject;
        if (obj == nullptr)
            continue;
        if (((uintptr_t)obj & 1) != 0) {
            item->pObject = (void*)((char*)obj - 1);
        } else {
            RefCounted* rc = (RefCounted*)obj;
            unsigned int ref = rc->RefCount;
            if (ref & 0x3fffff) {
                rc->RefCount = ref - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
    Scaleform_RefCountNTSImpl_Release(dispObject);
    if (((uintptr_t)this & 1) == 0) {
        RefCounted* rc = (RefCounted*)this;
        unsigned int ref = rc->RefCount;
        if (ref & 0x3fffff) {
            rc->RefCount = ref - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(this);
        }
    }
    } else {
        Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_DispatchSingleEvent(this, evt, false);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_DoDispatchEvent
