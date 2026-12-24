// Functions of shared/misc/Workshop in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include "BSSpinLock.h"

// @f4 0x140227de0
namespace ns_TESObjectCELL_ForEachReference_lambda_d1f6400f {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct ActorValueInfo;
struct ActorValue;

extern "C" ActorValue* BSTSingletonImplicit_ActorValue_QInstance();

struct ActorValue {
    uint64_t unk00[0x400 / 8];
    ActorValueInfo* avInfo400;

    static ActorValue* QInstance() {
        return BSTSingletonImplicit_ActorValue_QInstance();
    }
};

struct TESBoundObject;

struct ActorValueOwner {
    virtual ~ActorValueOwner();
    virtual float GetActorValue(ActorValueInfo* a_info);
};

struct ExtraDataList {
    virtual ~ExtraDataList();
    virtual bool HasType(void* a_type, uint32_t a_unk);
};

struct TESObjectREFR {
    virtual ~TESObjectREFR();
    uint8_t unk08[0x50 - 0x08];
    ExtraDataList extraList;
    ActorValueOwner avOwner;

    TESBoundObject* GetBaseObject() {
        typedef TESBoundObject* (*Fn)(TESObjectREFR*);
        void** vtbl = *reinterpret_cast<void***>(this);
        return reinterpret_cast<Fn>(vtbl[0x460 / 8])(this);
    }
};

struct RefArray {
    TESObjectREFR** data;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;
};

struct RefHolder {
    TESObjectREFR* ref;
};

extern "C" bool Workshop_CheckSplineConnectionDistance(TESObjectREFR* a_other, TESObjectREFR* a_ref);
extern "C" void SetHightlightedItem_NiAVObject(TESBoundObject* a_obj);
extern "C" void* PowerUtils_PowerConnectionKeyword_pForm;

inline bool CheckRef(TESObjectREFR* a_other, TESObjectREFR* a_ref) {
    return Workshop_CheckSplineConnectionDistance(a_other, a_ref);
}

inline void DoSomething(TESBoundObject* a_obj) {
    SetHightlightedItem_NiAVObject(a_obj);
}

inline void* GetMagicType() {
    return PowerUtils_PowerConnectionKeyword_pForm;
}

struct WorkshopData {
    uint64_t unk00[0x70 / 8];
    RefArray refs;
    uint64_t unk88[(0xC0 - 0x84) / 8];
    BSSpinLock m_lock;

    uint32_t ProcessRefs(RefHolder** a_holder);
};

uint32_t WorkshopData::ProcessRefs(RefHolder** a_holder) {
    LockGuard guard(&m_lock);
    for (int64_t i = static_cast<int32_t>(refs.size) - 1; i >= 0; --i) {
        TESObjectREFR* ref = refs.data[i];
        if (!ref) {
            continue;
        }
        ActorValue* av = ActorValue::QInstance();
        if (ref->avOwner.GetActorValue(av->avInfo400) == 0.0f &&
            !ref->extraList.HasType(GetMagicType(), 0)) {
            continue;
        }
        TESBoundObject* base = ref->GetBaseObject();
        if (!base) {
            continue;
        }
        TESObjectREFR* other = (*a_holder)->ref;
        if (other == ref) {
            continue;
        }
        if (other && !CheckRef(other, ref)) {
            continue;
        }
        DoSomething(ref->GetBaseObject());
    }
    return 1;
}
}   // namespace ns_TESObjectCELL_ForEachReference_lambda_d1f6400f
