// Functions of shared/tesforms/world/TESObjectREFR_ExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include "NiPoint3.h"

// @f4 0x14047e410
namespace ns_TESObjectREFR_GetCurrentCharge {
// The host holds the object that supplies a displayed numeric value and the
// source from which the current value is read.
struct ValueHost {
    char pad0[0xe0];
    void* valueSource;   // +0xe0
    char pad1[0x18];
    void* readSource;    // +0x100
};

extern "C" float real_bf800000;

extern "C" float ExtraDataList_GetCurrentCharge(void* source);
extern "C" uint16_t TESEnchantableForm_GetFormBaseCharge(void* valueSource, void* readSource);

float TESObjectREFR_GetCurrentCharge(ValueHost* self)
{
    float value = ExtraDataList_GetCurrentCharge(self->readSource);
    if (value == real_bf800000)
        return static_cast<float>(TESEnchantableForm_GetFormBaseCharge(self->valueSource, self->readSource));
    return value;
}
}   // namespace ns_TESObjectREFR_GetCurrentCharge

// @f4 0x14047e460
namespace ns_TESObjectREFR_SetCurrentCharge {
class TESBoundObject : public TESForm {
public:
    virtual ~TESBoundObject();
};

class TESEnchantableForm {
public:
    virtual ~TESEnchantableForm();
};

struct BSReadWriteLock {
    uint64_t pad;
};

struct BSExtraData {
    uint8_t pad0[0x18];
    float fCharge;
};

struct BaseExtraList {
    uint8_t pad0[0x18];
};

struct ExtraDataList;

extern void ExtraDataList_RemoveExtra_BSExtraData_bool(ExtraDataList* list, BSExtraData* extra, bool freeMem);
extern BSExtraData* BaseExtraList_GetExtraData(const BaseExtraList* base, uint8_t type);
extern void ExtraDataList_SetCurrentCharge(ExtraDataList* list, float val);
extern uint16_t TESEnchantableForm_GetFormBaseCharge(TESForm* form, const ExtraDataList* list);
extern void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);

struct AutoReadLock {
    BSReadWriteLock* lock;
    void Enter(BSReadWriteLock& l) {
        lock = &l;
        BSReadWriteLock_LockForRead(lock);
    }
    void Leave() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

struct ExtraDataList {
    uint64_t pad0;
    BaseExtraList base;
    BSReadWriteLock lock;

    BSExtraData* GetByType(uint8_t type) {
        AutoReadLock guard;
        guard.Enter(lock);
        BSExtraData* extra = BaseExtraList_GetExtraData(&base, type);
        guard.Leave();
        return extra;
    }
};

class TESObjectREFR {
public:
    uint8_t pad0[0xe0];
    TESBoundObject* pObjectReference;
    uint8_t padE8[0x18];
    ExtraDataList* spExtraList;

    // src: PC_PDB_2019 0x14047e460
    void SetCurrentCharge(float afVal);
};

void TESObjectREFR::SetCurrentCharge(float afVal) {
    if (dynamic_cast<TESEnchantableForm*>(pObjectReference)) {
        float baseCharge = static_cast<float>(TESEnchantableForm_GetFormBaseCharge(pObjectReference, spExtraList));
        BSExtraData* extra = spExtraList->GetByType(0x28);
        if (extra) {
            if (afVal == baseCharge) {
                ExtraDataList_RemoveExtra_BSExtraData_bool(spExtraList, extra, true);
            } else {
                extra->fCharge = afVal;
            }
        } else if (afVal != baseCharge) {
            ExtraDataList_SetCurrentCharge(spExtraList, afVal);
        }
    }
}
}   // namespace ns_TESObjectREFR_SetCurrentCharge

// @f4 0x14047e610
namespace ns_TESObjectREFR_GetRadius {
class TESObjectLIGH;

// src: RTTI
class ExtraDataList {
public:
    float GetRadius() const;
};

// src: RTTI
class TESForm {
public:
    enum FormType {
        kFormType_LIGH = 0x22,   // src: modding community
        kFormType_STAT = 0x24,
        kFormType_PROJ = 0x33,
    };

    FormType GetFormType() const { return static_cast<FormType>(formType); }

    void* vtable;
    uint8_t unk08[0x10 - 0x08];
    uint32_t formFlags;
    uint32_t formID;
    uint8_t unk18[0x1a - 0x18];
    uint8_t formType;
    uint8_t unk1B[0x20 - 0x1b];
};

class TESBoundObject : public TESForm {
};

// src: RTTI
class TESObjectLIGH : public TESBoundObject {
public:
    uint8_t unk20[0x14c - 0x20];
    uint32_t radius;
};

// src: RTTI
class BGSProjectile : public TESBoundObject {
public:
    uint8_t unk20[0xd0 - 0x20];
    TESObjectLIGH* light;
};

// src: PC_PDB_2019
struct LOADED_REF_DATA {
    uint8_t unk00[0x1c];
    float fRadius;   // cached radius; negative until computed
};

// src: PC_PDB_2019
struct OBJ_REFR {
    uint8_t unk00[0x20];
    TESBoundObject* objectReference;
    uint8_t unk28[0x30 - 0x28];
};

inline bool IsNearZero(float value, float epsilon)
{
    if (value > 0.0f) {
        return value < epsilon;
    }
    return -value < epsilon;
}

extern TESBoundObject* pMapMarker_2;
extern int iMapMarkerRevealDistance_uValue_str;

// src: PC_PDB_2019 (layout)
class TESObjectREFR : public TESForm {
public:
    bool HasRadiusOverride() const { return (formFlags >> 13) & 1; }

    float GetRadius() const;
    bool IsMarker() const;

    uint8_t unk20[0xb8 - 0x20];
    void* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    void* pInventoryList;
    ExtraDataList* spExtraList;
    uint16_t usRefScale;
    uint8_t eModelState;
    bool bPredestroyed;
};

// src: PC_PDB_2019 0x14047e610
float TESObjectREFR::GetRadius() const
{
    if (pLoadedData && pLoadedData->fRadius >= 0.0f) {
        return pLoadedData->fRadius;
    }
    float radius = 0.0f;
    if (IsMarker() && HasRadiusOverride()) {
        radius = spExtraList->GetRadius();
    }
    TESBoundObject* base = data.objectReference;
    switch (base->GetFormType()) {
    case kFormType_LIGH: {
        uint32_t lightRadius = static_cast<TESObjectLIGH*>(base)->radius;
        radius = spExtraList->GetRadius() + static_cast<float>(lightRadius);
        break;
    }
    case kFormType_STAT:
        if (base == pMapMarker_2) {
            radius = spExtraList->GetRadius();
            if (IsNearZero(radius, 0.001f)) {
                radius = static_cast<float>(iMapMarkerRevealDistance_uValue_str);
            }
        }
        break;
    case kFormType_PROJ: {
        TESObjectLIGH* light = static_cast<BGSProjectile*>(base)->light;
        if (light) {
            radius = static_cast<float>(light->radius);
        } else {
            radius = 0.0f;
        }
        radius += spExtraList->GetRadius();
        break;
    }
    }
    if (pLoadedData) {
        pLoadedData->fRadius = radius;
    }
    return radius;
}
}   // namespace ns_TESObjectREFR_GetRadius

// @f4 0x14047e920
namespace ns_TESObjectREFR_GetFade {
extern float real_7f7fffff; // the "no value" marker

float ExtraDataList_GetLightFade(void* value);

// src: reasoned
struct Form
{
    uint8_t unk00[0x1A];
    uint8_t formType; // 0x1A
};

// src: reasoned
struct Owner
{
    float TESObjectREFR_GetFade(float base);

    uint8_t         unk000[0xE0];
    Form* form;   // 0xE0
    uint8_t         unk0E8[0x18];
    void*           value;  // 0x100
};

// For form type 0x22, adds the owner's value to the base (keeping the "no value" marker); otherwise the base.
float Owner::TESObjectREFR_GetFade(float base)
{
    if (form->formType == 0x22)
    {
        float v = ExtraDataList_GetLightFade(value);
        if (v == real_7f7fffff)
            return real_7f7fffff;
        return v + base;
    }
    return base;
}
}   // namespace ns_TESObjectREFR_GetFade

// @f4 0x14047e9e0
namespace ns_TESObjectREFR_GetEndDistanceCap {
// src: PDB 1.10.155
struct TESForm
{
    uint8_t pad00[0x1a];
    uint8_t cFormType;
};

// src: PDB 1.10.155
struct __declspec(align(16)) OBJ_REFR
{
    uint8_t pad00[0x20];        // Angle, Location
    TESForm* pObjectReference;
};

struct ExtraDataList
{
    float GetLightEndDistanceCap() const;
};

// src: PDB 1.10.155
struct TESObjectREFR
{
    uint8_t pad00[0xb8];
    void* pParentCell;
    OBJ_REFR data;
    uint8_t padF0[0x10];        // pLoadedData, pInventoryList
    ExtraDataList* spExtraList;

    float GetRadius() const;
    float GetEndDistanceCap() const;
};

// src: PC_PDB_2019 0x14047e9e0
float TESObjectREFR::GetEndDistanceCap() const
{
    float result = 0.0f;
    if (data.pObjectReference->cFormType == 34)
    {
        result = spExtraList->GetLightEndDistanceCap();
        if (result == 0.0f)
            result = GetRadius();
    }
    return result;
}
}   // namespace ns_TESObjectREFR_GetEndDistanceCap

// @f4 0x14047ead0
namespace ns_TESObjectREFR_GetLightSpotNearClip {
float ExtraDataList_GetLightSpotNearClip(void* source);

// The data the value is read from.
struct Item
{
    uint8_t unk00[0x1a];
    uint8_t kind;    // 0x1a: only kind 0x22 carries a value
    uint8_t unk1b[0x160 - 0x1b];
    float value;     // 0x160
};

// The actor that owns the item and the value source.
struct Holder
{
    uint8_t unk00[0xe0];
    Item* item;      // 0xe0
    uint8_t unkE8[0x100 - 0xe8];
    void* source;    // 0x100
};

// The value of an item of the expected kind, 0.0f for any other kind and when
// the source reports none.
float TESObjectREFR_GetLightSpotNearClip(Holder* self)
{
    float result = 0.0f;
    if (self->item->kind == 0x22)
    {
        result = ExtraDataList_GetLightSpotNearClip(self->source);
        if (result == 0.0f)
            result = self->item->value;
    }
    return result;
}
}   // namespace ns_TESObjectREFR_GetLightSpotNearClip

// @f4 0x14047ec50
namespace ns_TESObjectREFR_SetTimeLeft {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);  // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

// An extra-data entry holding one float.
struct FloatExtraData {
    void* vftable;   // 00
    void* next;      // 08
    uint8_t type;    // 10
    char pad11[7];
    float value;     // 18
};

struct ExtraDataEntries {
    void* head;
};

// The extra-data list of a reference: entries, then their lock.
struct ExtraDataList {
    void* vftable;              // 00
    ExtraDataEntries entries;   // 08
    char pad10[0x10];
    ReadWriteLock lock;         // 20

    inline FloatExtraData* GetByType(uint8_t type);
};
// Find the entry of a type.
FloatExtraData* BaseExtraList_GetExtraData(ExtraDataEntries* entries, uint8_t type) throw();

// Find the entry of a type under the read lock.
inline FloatExtraData* ExtraDataList::GetByType(uint8_t type)
{
    ReadLockGuard guard(&lock);
    return BaseExtraList_GetExtraData(&entries, type);
}
// Remove an entry (and free it).
void ExtraDataList_RemoveExtra_BSExtraData_bool(ExtraDataList* list, FloatExtraData* entry, bool free);
// Add a float entry of type 0x27.
void ExtraDataList_SetTimeLeft(ExtraDataList* list, float value);

// The base object of a reference; form type 0x22 carries a default for the value.
struct BaseObject {
    char pad00[0x1a];
    uint8_t formType;  // 1A
    char pad1b[0x12d];
    int32_t defaultValue;  // 148
};

struct ObjectReference {
    char pad00[0xe0];
    BaseObject* baseObject;  // E0
    char padE8[0x18];
    ExtraDataList* extraList;  // 100

    void TESObjectREFR_SetTimeLeft(float value);
};


// Store `value` in the reference's type-0x27 extra data; drop the entry when it equals the base object's default.
void ObjectReference::TESObjectREFR_SetTimeLeft(float value)
{
    BaseObject* base = baseObject->formType == 0x22 ? baseObject : NULL;
    if (base == NULL)
    {
        return;
    }
    FloatExtraData* extra = extraList->GetByType(0x27);
    if (extra != NULL)
    {
        if (value == static_cast<float>(base->defaultValue))
        {
            ExtraDataList_RemoveExtra_BSExtraData_bool(extraList, extra, true);
        }
        else
        {
            extra->value = value;
        }
    }
    else if (value != static_cast<float>(base->defaultValue))
    {
        ExtraDataList_SetTimeLeft(extraList, value);
    }
}
}   // namespace ns_TESObjectREFR_SetTimeLeft

// @f4 0x1404807a0
namespace ns_TESObjectREFR_GetMultiBoundHalfExtent {
class TESBoundObject;
class MultiBoundMarkerData {
public:
    NiPoint3 halfExtent;
};

class BGSPrimitive {
public:
    void* vtable;
    unsigned int type;
    NiPoint3 halfExtent;
};

class ExtraDataList {
public:
    MultiBoundMarkerData* GetMultiBoundData() const;
    BGSPrimitive* GetPrimitive() const;
};

extern TESBoundObject* pBoundMarker_2;
extern TESBoundObject* pRoomMarker_2;
extern const NiPoint3 MultiBoundMarkerData_DefHalfExtents;

class TESObjectREFR {
public:
    const NiPoint3& GetMultiBoundHalfExtent();

    char pad00[0xe0];
    TESBoundObject* baseObject;
    char padE8[0x18];
    ExtraDataList* spExtraList;
};

// src: PC_PDB_2019 0x1404807a0
const NiPoint3& TESObjectREFR::GetMultiBoundHalfExtent()
{
    MultiBoundMarkerData* marker = nullptr;
    if (baseObject == pBoundMarker_2 || baseObject == pRoomMarker_2)
        marker = spExtraList->GetMultiBoundData();

    if (BGSPrimitive* primitive = spExtraList->GetPrimitive()) {
        if (marker) {
            // Q14: Snapshot the marker extent before the primitive extent.
            const NiPoint3 oldExtent = marker->halfExtent;
            const NiPoint3 extent = primitive->halfExtent;
            if (extent.x != oldExtent.x || extent.y != oldExtent.y || extent.z != oldExtent.z)
                marker->halfExtent = extent;
        }
        return primitive->halfExtent;
    }

    if (marker)
        return marker->halfExtent;
    return MultiBoundMarkerData_DefHalfExtents;
}
}   // namespace ns_TESObjectREFR_GetMultiBoundHalfExtent
